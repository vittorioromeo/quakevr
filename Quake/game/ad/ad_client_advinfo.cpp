// ad_client_advinfo.cpp -- the game code of QuakeC's ad/ad_client_advinfo.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/ad_client.h"
#include "decls/ad.h"
#include "decls/frikbot.h"
#include "gview/ad/ad_client_advinfo.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace g
{
constexpr int self = 28;
constexpr int ad_as_finalmonhp = 26919;
constexpr int ad_as_monlist = 26891;
constexpr int ad_as_monqty = 26890;
constexpr int ad_as_backammo = 26909;
constexpr int ad_as_cooponly = 26908;
constexpr int ad_as_nightonly = 26907;
constexpr int ad_as_monnocount = 26912;
constexpr int ad_as_mondelay = 26911;
constexpr int ad_as_zombiehp = 26918;
constexpr int ad_as_monzombie = 26910;
constexpr int ad_FALSE = 616;
constexpr int parm0 = 4;
constexpr int world = 30;
constexpr int ad_FL_MONSTER = 622;
constexpr int ad_TRUE = 617;
constexpr int ad_skill = 23898;
constexpr int ad_SKILL_NIGHTMARE = 633;
constexpr int coop = 36;
constexpr int ad_shellqty = 26848;
constexpr int ad_nailqty = 26858;
constexpr int ad_rockqty = 26868;
constexpr int ad_cellqty = 26878;
constexpr int ad_CG_ZOMBIE = 25099;
constexpr int ad_MON_CRUCIFIED = 618;
constexpr int ad_MON_SPAWN_DELAY = 623;
constexpr int parm1 = 7;
constexpr int ad_MAX_MONARRAY = 714;
constexpr int parm2 = 10;
constexpr int parm3 = 13;
constexpr int parm4 = 16;
constexpr int parm5 = 19;
constexpr int parm6 = 22;
constexpr int return_ = 1;
} // namespace g
namespace fld
{
constexpr int impulse = 68;
constexpr int flags = 76;
constexpr int ad_nightmare = 3193;
constexpr int ad_cooponly = 3194;
constexpr int ammo_shells = 54;
constexpr int ammo_nails = 55;
constexpr int ammo_rockets = 56;
constexpr int ammo_cells = 57;
constexpr int ad_classgroup = 3227;
constexpr int spawnflags = 89;
constexpr int max_health = 79;
constexpr int ad_nomonstercount = 3531;
constexpr int ad_delaymonstercount = 3532;
constexpr int ad_bossflag = 3374;
constexpr int ad_reset_health = 3124;
constexpr int ad_classtype = 3226;
constexpr int classname = 28;
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int ad_zerofill_number = 10456;
constexpr int ad_display_ammostats = 10457;
constexpr int ad_ammostats_phase1 = 10458;
constexpr int ad_ammostats_phase2 = 10459;
constexpr int ad_ammostats_monsummary = 10460;
constexpr int ad_ammostats_artsummary = 10461;
constexpr int ad_ammostats_phase3 = 10462;
constexpr int ad_ammostats_phase4 = 10463;
constexpr int ad_ammostats_phase5 = 10464;
constexpr int ad_display_monsleft = 10465;
constexpr int ad_display_secrets = 10467;
constexpr int ad_FinishSecretCamera = 10468;
constexpr int ad_SaveSecretCamera = 10469;
constexpr int ad_NextSecretCamera = 10470;
constexpr int ad_CheckSecretCamera = 10471;
constexpr int ad_display_secretlocs = 10472;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm alive {67989}; // ") Alive ("
constexpr game::StrImm all_monsters {67979}; // "All Monsters "
constexpr game::StrImm alt_weapons_exist_to_kill_zombies {67940}; // " * Alt weapons exist to kill zombies!\n"
constexpr game::StrImm ammo_boxes {67963}; // "Ammo Boxes     "
constexpr game::StrImm backp_s {67946}; // " BACKP S="
constexpr game::StrImm backpacks {67967}; // "Backpacks      "
constexpr game::StrImm backpck {67960}; // "BackPck          "
constexpr game::StrImm bounds_check_failed_0_g_g {76598}; // "bounds check failed (0 <= %g < %g is false)\n"
constexpr game::StrImm bounds_check_failed_nl {76599}; // "bounds check failed\n"
constexpr game::StrImm c {67600}; // " C="
constexpr game::StrImm can_only_list {67986}; // " * Can only list "
constexpr game::StrImm cannot_create_ammo_monster_stats_nl {67948}; // " * Cannot create Ammo & Monster Stats!\n\n"
constexpr game::StrImm cannot_work_active_nl {68011}; // "] cannot work, .......... active!\n"
constexpr game::StrImm cell {67933}; // " CELL  "
constexpr game::StrImm cell_2 {67974}; // "Cell   "
constexpr game::StrImm dead {67990}; // ") Dead ("
constexpr game::StrImm disabled {68019}; // "[Disabled]"
constexpr game::StrImm disabled_nl {68022}; // ") Disabled\n"
constexpr game::StrImm dot_dot_dot_dot_dot_dot {67977}; // "......."
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm err {68017}; // " [Err]"
constexpr game::StrImm found {67937}; // " * Found ("
constexpr game::StrImm impulse {67110}; // "[Impulse "
constexpr game::StrImm list_of_secret_locations_nl_nl {68013}; // "List of secret locations:\n\n"
constexpr game::StrImm lp {68015}; // "("
constexpr game::StrImm missing_any_monsters_nl {67957}; // "....... Missing any MONSTERS!\n"
constexpr game::StrImm monster_drops {67968}; // "Monster Drops  "
constexpr game::StrImm monster_total {67988}; // "Monster Total ("
constexpr game::StrImm monsters_nl {67987}; // "monsters!\n"
constexpr game::StrImm n {67598}; // " N="
constexpr game::StrImm n0 {53525}; // "0"
constexpr game::StrImm n0_2 {45497}; // "0"
constexpr game::StrImm nail {67931}; // " NAIL  "
constexpr game::StrImm nail_2 {67972}; // "Nail   "
constexpr game::StrImm nl {67928}; // ".....................................\n"
constexpr game::StrImm nl_10 {67961}; // "......................................\n"
constexpr game::StrImm nl_11 {67970}; // "......................................\n"
constexpr game::StrImm nl_12 {67092}; // " \n"
constexpr game::StrImm nl_13 {67978}; // "..............................\n"
constexpr game::StrImm nl_14 {67983}; // "..................................\n"
constexpr game::StrImm nl_15 {62831}; // ")\n"
constexpr game::StrImm nl_16 {11808}; // "\n"
constexpr game::StrImm nl_2 {67122}; // "--------------------------------------\n"
constexpr game::StrImm nl_3 {67929}; // "........................\n"
constexpr game::StrImm nl_4 {53510}; // "\n"
constexpr game::StrImm nl_5 {67941}; // ".............................\n"
constexpr game::StrImm nl_6 {67950}; // "======================================\n"
constexpr game::StrImm nl_7 {67951}; // "......................................\n"
constexpr game::StrImm nl_8 {67953}; // "......................................\n"
constexpr game::StrImm nl_9 {67958}; // "......................................\n"
constexpr game::StrImm nl_nl {55727}; // "\n\n"
constexpr game::StrImm nl_nl_2 {68012}; // "\n--------------------------------------\n"
constexpr game::StrImm nl_nl_3 {66973}; // ")\n\n"
constexpr game::StrImm no_ammo_items_found_nl {67947}; // "....... No Ammo ITEMS found!\n"
constexpr game::StrImm no_backpacks {67981}; // "No Backpacks "
constexpr game::StrImm no_hp_d_classname_xyz_location {67984}; // " No   HP D Classname + XYZ location\n"
constexpr game::StrImm no_secrets_found_nl {68014}; // "No secrets found!\n"
constexpr game::StrImm no_weapon_pickups_found_nl {67936}; // "NO weapon pickups found!\n"
constexpr game::StrImm no_zombies {67980}; // "No Zombies   "
constexpr game::StrImm off {68018}; // " [Off]"
constexpr game::StrImm only_nl {67939}; // ") only!\n"
constexpr game::StrImm only_nl_2 {67949}; // ") only\n"
constexpr game::StrImm pickup {67959}; // "Pickup  "
constexpr game::StrImm player_inv {67962}; // "Player Inv     "
constexpr game::StrImm player_location {67991}; // "Player location "
constexpr game::StrImm r {67599}; // " R="
constexpr game::StrImm respawn_ammo {67964}; // "Respawn Ammo   "
constexpr game::StrImm rock {67932}; // " ROCK  "
constexpr game::StrImm rocket {67973}; // "Rocket "
constexpr game::StrImm rocket_quantity_less_than_zombies_nl {67969}; // " * Rocket quantity less than zombies!\n"
constexpr game::StrImm rockt {67945}; // " ROCKT "
constexpr game::StrImm rp_space_eq_space {68016}; // ") = "
constexpr game::StrImm secret {68021}; // "Secret ("
constexpr game::StrImm shadow_axe_nl {67934}; // "   --   -- Shadow Axe\n"
constexpr game::StrImm shel {67930}; // " SHEL  "
constexpr game::StrImm shell {67942}; // " SHELL "
constexpr game::StrImm shell_2 {67971}; // "Shell  "
constexpr game::StrImm shotgun_strt {67982}; // "Shotgun Strt "
constexpr game::StrImm showing {67938}; // ") showing ("
constexpr game::StrImm space {53739}; // " "
constexpr game::StrImm space_dash {67068}; // " -"
constexpr game::StrImm space_dash_space {67773}; // " - "
constexpr game::StrImm space_space {67955}; // "  "
constexpr game::StrImm space_space_space {67956}; // "   "
constexpr game::StrImm space_space_space_space_space_space {67976}; // "                  "
constexpr game::StrImm total {67952}; // "Total   "
constexpr game::StrImm total_2 {67975}; // "Total  "
constexpr game::StrImm total_secrets_found {68020}; // "Total secrets found ("
constexpr game::StrImm totals {67954}; // "Totals   "
constexpr game::StrImm trigger_secret {55125}; // "trigger_secret"
constexpr game::StrImm unknown_weapon_nl {67935}; // "   --   -- Unknown Weapon\n"
constexpr game::StrImm weapon_pickups {67965}; // "Weapon Pickups "
constexpr game::StrImm worldspawn {67966}; // "Worldspawn     "
constexpr game::StrImm y {67943}; // " Y"
constexpr game::StrImm y_2 {67944}; // " Y "
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// ad/ad_client_advinfo.qc:43
void ArraySet_ad_nailqty (float indexs___, float value___)
{
	QCPP_ENTERF (24967);
	// float ad_shellqty[10], ad_nailqty[10];
	if (!(indexs___ < 0.0f))
	{
		if (!(indexs___ >= 10.0f))
		{
			if (indexs___ < 6.0f)
			{
				if (indexs___ < 3.0f)
				{
					if (indexs___ < 1.0f)
					{
						G->ad_nailqty[0] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 2.0f)
					{
						G->ad_nailqty[1] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 3.0f)
				{
					G->ad_nailqty[2] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 4.0f)
				{
					G->ad_nailqty[3] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 5.0f)
				{
					G->ad_nailqty[4] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 8.0f)
			{
				if (indexs___ < 6.0f)
				{
					G->ad_nailqty[5] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 7.0f)
				{
					G->ad_nailqty[6] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 8.0f)
			{
				G->ad_nailqty[7] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 9.0f)
			{
				G->ad_nailqty[8] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 10.0f)
			{
				G->ad_nailqty[9] = value___;
				QCPP_LEAVE ();
				return;
			}
		}
	}
	bi::error (qstr::bounds_check_failed_nl);
	QCPP_LEAVE ();
	return;
}

// ad/ad_client_advinfo.qc:43
void ArraySet_ad_shellqty (float indexs___, float value___)
{
	QCPP_ENTERF (24968);
	// float ad_shellqty[10], ad_nailqty[10];
	if (!(indexs___ < 0.0f))
	{
		if (!(indexs___ >= 10.0f))
		{
			if (indexs___ < 6.0f)
			{
				if (indexs___ < 3.0f)
				{
					if (indexs___ < 1.0f)
					{
						G->ad_shellqty[0] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 2.0f)
					{
						G->ad_shellqty[1] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 3.0f)
				{
					G->ad_shellqty[2] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 4.0f)
				{
					G->ad_shellqty[3] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 5.0f)
				{
					G->ad_shellqty[4] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 8.0f)
			{
				if (indexs___ < 6.0f)
				{
					G->ad_shellqty[5] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 7.0f)
				{
					G->ad_shellqty[6] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 8.0f)
			{
				G->ad_shellqty[7] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 9.0f)
			{
				G->ad_shellqty[8] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 10.0f)
			{
				G->ad_shellqty[9] = value___;
				QCPP_LEAVE ();
				return;
			}
		}
	}
	bi::error (qstr::bounds_check_failed_nl);
	QCPP_LEAVE ();
	return;
}

// ad/ad_client_advinfo.qc:44
void ArraySet_ad_cellqty (float indexs___, float value___)
{
	QCPP_ENTERF (24969);
	// float ad_rockqty[10], ad_cellqty[10];
	if (!(indexs___ < 0.0f))
	{
		if (!(indexs___ >= 10.0f))
		{
			if (indexs___ < 6.0f)
			{
				if (indexs___ < 3.0f)
				{
					if (indexs___ < 1.0f)
					{
						G->ad_cellqty[0] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 2.0f)
					{
						G->ad_cellqty[1] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 3.0f)
				{
					G->ad_cellqty[2] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 4.0f)
				{
					G->ad_cellqty[3] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 5.0f)
				{
					G->ad_cellqty[4] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 8.0f)
			{
				if (indexs___ < 6.0f)
				{
					G->ad_cellqty[5] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 7.0f)
				{
					G->ad_cellqty[6] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 8.0f)
			{
				G->ad_cellqty[7] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 9.0f)
			{
				G->ad_cellqty[8] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 10.0f)
			{
				G->ad_cellqty[9] = value___;
				QCPP_LEAVE ();
				return;
			}
		}
	}
	bi::error (qstr::bounds_check_failed_nl);
	QCPP_LEAVE ();
	return;
}

// ad/ad_client_advinfo.qc:44
void ArraySet_ad_rockqty (float indexs___, float value___)
{
	QCPP_ENTERF (24970);
	// float ad_rockqty[10], ad_cellqty[10];
	if (!(indexs___ < 0.0f))
	{
		if (!(indexs___ >= 10.0f))
		{
			if (indexs___ < 6.0f)
			{
				if (indexs___ < 3.0f)
				{
					if (indexs___ < 1.0f)
					{
						G->ad_rockqty[0] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 2.0f)
					{
						G->ad_rockqty[1] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 3.0f)
				{
					G->ad_rockqty[2] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 4.0f)
				{
					G->ad_rockqty[3] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 5.0f)
				{
					G->ad_rockqty[4] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 8.0f)
			{
				if (indexs___ < 6.0f)
				{
					G->ad_rockqty[5] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 7.0f)
				{
					G->ad_rockqty[6] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 8.0f)
			{
				G->ad_rockqty[7] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 9.0f)
			{
				G->ad_rockqty[8] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 10.0f)
			{
				G->ad_rockqty[9] = value___;
				QCPP_LEAVE ();
				return;
			}
		}
	}
	bi::error (qstr::bounds_check_failed_nl);
	QCPP_LEAVE ();
	return;
}

// ad/ad_client_advinfo.qc:1034
void ArraySet_ad_asmonent (float indexs___, int value___)
{
	QCPP_ENTERF (24971);
	constexpr int l_ad_asmonent = 77499;
	// local entity ad_asmonent[ad_MAX_MONARRAY];
	if (!(indexs___ < 0.0f))
	{
		if (!(indexs___ >= 50.0f))
		{
			if (indexs___ < 26.0f)
			{
				if (indexs___ < 13.0f)
				{
					if (indexs___ < 7.0f)
					{
						if (indexs___ < 4.0f)
						{
							if (indexs___ < 1.0f)
							{
								indexs___ = QF (value___);
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 2.0f)
							{
								// (a copy to itself)
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 3.0f)
							{
								I (l_ad_asmonent + 2) = value___;
								QCPP_LEAVE ();
								return;
							}
						}
						if (indexs___ < 4.0f)
						{
							I (l_ad_asmonent + 3) = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 5.0f)
						{
							I (l_ad_asmonent + 4) = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 6.0f)
						{
							I (l_ad_asmonent + 5) = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 10.0f)
					{
						if (indexs___ < 7.0f)
						{
							I (l_ad_asmonent + 6) = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 8.0f)
						{
							I (l_ad_asmonent + 7) = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 9.0f)
						{
							I (l_ad_asmonent + 8) = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 10.0f)
					{
						I (l_ad_asmonent + 9) = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 11.0f)
					{
						I (l_ad_asmonent + 10) = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 12.0f)
					{
						I (l_ad_asmonent + 11) = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 19.0f)
				{
					if (indexs___ < 16.0f)
					{
						if (indexs___ < 13.0f)
						{
							I (l_ad_asmonent + 12) = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 14.0f)
						{
							I (l_ad_asmonent + 13) = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 15.0f)
						{
							I (l_ad_asmonent + 14) = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 16.0f)
					{
						I (l_ad_asmonent + 15) = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 17.0f)
					{
						I (l_ad_asmonent + 16) = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 18.0f)
					{
						I (l_ad_asmonent + 17) = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 22.0f)
				{
					if (indexs___ < 19.0f)
					{
						I (l_ad_asmonent + 18) = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 20.0f)
					{
						I (l_ad_asmonent + 19) = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 21.0f)
					{
						I (l_ad_asmonent + 20) = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 22.0f)
				{
					I (l_ad_asmonent + 21) = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 23.0f)
				{
					I (l_ad_asmonent + 22) = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 24.0f)
				{
					I (l_ad_asmonent + 23) = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 25.0f)
				{
					I (l_ad_asmonent + 24) = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 38.0f)
			{
				if (indexs___ < 32.0f)
				{
					if (indexs___ < 29.0f)
					{
						if (indexs___ < 26.0f)
						{
							I (l_ad_asmonent + 25) = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 27.0f)
						{
							I (l_ad_asmonent + 26) = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 28.0f)
						{
							I (l_ad_asmonent + 27) = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 29.0f)
					{
						I (l_ad_asmonent + 28) = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 30.0f)
					{
						I (l_ad_asmonent + 29) = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 31.0f)
					{
						I (l_ad_asmonent + 30) = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 35.0f)
				{
					if (indexs___ < 32.0f)
					{
						I (l_ad_asmonent + 31) = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 33.0f)
					{
						I (l_ad_asmonent + 32) = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 34.0f)
					{
						I (l_ad_asmonent + 33) = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 35.0f)
				{
					I (l_ad_asmonent + 34) = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 36.0f)
				{
					I (l_ad_asmonent + 35) = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 37.0f)
				{
					I (l_ad_asmonent + 36) = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 44.0f)
			{
				if (indexs___ < 41.0f)
				{
					if (indexs___ < 38.0f)
					{
						I (l_ad_asmonent + 37) = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 39.0f)
					{
						I (l_ad_asmonent + 38) = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 40.0f)
					{
						I (l_ad_asmonent + 39) = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 41.0f)
				{
					I (l_ad_asmonent + 40) = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 42.0f)
				{
					I (l_ad_asmonent + 41) = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 43.0f)
				{
					I (l_ad_asmonent + 42) = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 47.0f)
			{
				if (indexs___ < 44.0f)
				{
					I (l_ad_asmonent + 43) = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 45.0f)
				{
					I (l_ad_asmonent + 44) = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 46.0f)
				{
					I (l_ad_asmonent + 45) = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 47.0f)
			{
				I (l_ad_asmonent + 46) = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 48.0f)
			{
				I (l_ad_asmonent + 47) = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 49.0f)
			{
				I (l_ad_asmonent + 48) = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 50.0f)
			{
				I (l_ad_asmonent + 49) = value___;
				QCPP_LEAVE ();
				return;
			}
		}
	}
	bi::error (qstr::bounds_check_failed_nl);
	QCPP_LEAVE ();
	return;
}

// ad/ad_client_advinfo.qc:1035
void ArraySet_ad_asmonqty (float indexs___, float value___)
{
	QCPP_ENTERF (24972);
	constexpr int l_ad_asmonqty = 77549;
	// local float ad_asmonqty[ad_MAX_MONARRAY], ad_asmonhp[ad_MAX_MONARRAY];
	if (!(indexs___ < 0.0f))
	{
		if (!(indexs___ >= 50.0f))
		{
			if (indexs___ < 26.0f)
			{
				if (indexs___ < 13.0f)
				{
					if (indexs___ < 7.0f)
					{
						if (indexs___ < 4.0f)
						{
							if (indexs___ < 1.0f)
							{
								F (l_ad_asmonqty) = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 2.0f)
							{
								F (l_ad_asmonqty + 1) = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 3.0f)
							{
								F (l_ad_asmonqty + 2) = value___;
								QCPP_LEAVE ();
								return;
							}
						}
						if (indexs___ < 4.0f)
						{
							F (l_ad_asmonqty + 3) = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 5.0f)
						{
							F (l_ad_asmonqty + 4) = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 6.0f)
						{
							F (l_ad_asmonqty + 5) = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 10.0f)
					{
						if (indexs___ < 7.0f)
						{
							F (l_ad_asmonqty + 6) = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 8.0f)
						{
							F (l_ad_asmonqty + 7) = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 9.0f)
						{
							F (l_ad_asmonqty + 8) = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 10.0f)
					{
						F (l_ad_asmonqty + 9) = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 11.0f)
					{
						F (l_ad_asmonqty + 10) = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 12.0f)
					{
						F (l_ad_asmonqty + 11) = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 19.0f)
				{
					if (indexs___ < 16.0f)
					{
						if (indexs___ < 13.0f)
						{
							F (l_ad_asmonqty + 12) = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 14.0f)
						{
							F (l_ad_asmonqty + 13) = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 15.0f)
						{
							F (l_ad_asmonqty + 14) = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 16.0f)
					{
						F (l_ad_asmonqty + 15) = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 17.0f)
					{
						F (l_ad_asmonqty + 16) = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 18.0f)
					{
						F (l_ad_asmonqty + 17) = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 22.0f)
				{
					if (indexs___ < 19.0f)
					{
						F (l_ad_asmonqty + 18) = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 20.0f)
					{
						F (l_ad_asmonqty + 19) = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 21.0f)
					{
						F (l_ad_asmonqty + 20) = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 22.0f)
				{
					F (l_ad_asmonqty + 21) = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 23.0f)
				{
					F (l_ad_asmonqty + 22) = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 24.0f)
				{
					F (l_ad_asmonqty + 23) = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 25.0f)
				{
					F (l_ad_asmonqty + 24) = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 38.0f)
			{
				if (indexs___ < 32.0f)
				{
					if (indexs___ < 29.0f)
					{
						if (indexs___ < 26.0f)
						{
							F (l_ad_asmonqty + 25) = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 27.0f)
						{
							F (l_ad_asmonqty + 26) = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 28.0f)
						{
							F (l_ad_asmonqty + 27) = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 29.0f)
					{
						F (l_ad_asmonqty + 28) = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 30.0f)
					{
						F (l_ad_asmonqty + 29) = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 31.0f)
					{
						F (l_ad_asmonqty + 30) = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 35.0f)
				{
					if (indexs___ < 32.0f)
					{
						F (l_ad_asmonqty + 31) = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 33.0f)
					{
						F (l_ad_asmonqty + 32) = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 34.0f)
					{
						F (l_ad_asmonqty + 33) = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 35.0f)
				{
					F (l_ad_asmonqty + 34) = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 36.0f)
				{
					F (l_ad_asmonqty + 35) = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 37.0f)
				{
					F (l_ad_asmonqty + 36) = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 44.0f)
			{
				if (indexs___ < 41.0f)
				{
					if (indexs___ < 38.0f)
					{
						F (l_ad_asmonqty + 37) = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 39.0f)
					{
						F (l_ad_asmonqty + 38) = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 40.0f)
					{
						F (l_ad_asmonqty + 39) = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 41.0f)
				{
					F (l_ad_asmonqty + 40) = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 42.0f)
				{
					F (l_ad_asmonqty + 41) = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 43.0f)
				{
					F (l_ad_asmonqty + 42) = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 47.0f)
			{
				if (indexs___ < 44.0f)
				{
					F (l_ad_asmonqty + 43) = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 45.0f)
				{
					F (l_ad_asmonqty + 44) = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 46.0f)
				{
					F (l_ad_asmonqty + 45) = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 47.0f)
			{
				F (l_ad_asmonqty + 46) = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 48.0f)
			{
				F (l_ad_asmonqty + 47) = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 49.0f)
			{
				F (l_ad_asmonqty + 48) = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 50.0f)
			{
				F (l_ad_asmonqty + 49) = value___;
				QCPP_LEAVE ();
				return;
			}
		}
	}
	bi::error (qstr::bounds_check_failed_nl);
	QCPP_LEAVE ();
	return;
}

// ad/ad_client_advinfo.qc:1035
void ArraySet_ad_asmonhp (float indexs___, float value___)
{
	QCPP_ENTERF (24973);
	constexpr int l_ad_asmonhp = 77599;
	// local float ad_asmonqty[ad_MAX_MONARRAY], ad_asmonhp[ad_MAX_MONARRAY];
	if (!(indexs___ < 0.0f))
	{
		if (!(indexs___ >= 50.0f))
		{
			if (indexs___ < 26.0f)
			{
				if (indexs___ < 13.0f)
				{
					if (indexs___ < 7.0f)
					{
						if (indexs___ < 4.0f)
						{
							if (indexs___ < 1.0f)
							{
								F (l_ad_asmonhp) = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 2.0f)
							{
								F (l_ad_asmonhp + 1) = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 3.0f)
							{
								F (l_ad_asmonhp + 2) = value___;
								QCPP_LEAVE ();
								return;
							}
						}
						if (indexs___ < 4.0f)
						{
							F (l_ad_asmonhp + 3) = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 5.0f)
						{
							F (l_ad_asmonhp + 4) = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 6.0f)
						{
							F (l_ad_asmonhp + 5) = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 10.0f)
					{
						if (indexs___ < 7.0f)
						{
							F (l_ad_asmonhp + 6) = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 8.0f)
						{
							F (l_ad_asmonhp + 7) = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 9.0f)
						{
							F (l_ad_asmonhp + 8) = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 10.0f)
					{
						F (l_ad_asmonhp + 9) = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 11.0f)
					{
						F (l_ad_asmonhp + 10) = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 12.0f)
					{
						F (l_ad_asmonhp + 11) = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 19.0f)
				{
					if (indexs___ < 16.0f)
					{
						if (indexs___ < 13.0f)
						{
							F (l_ad_asmonhp + 12) = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 14.0f)
						{
							F (l_ad_asmonhp + 13) = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 15.0f)
						{
							F (l_ad_asmonhp + 14) = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 16.0f)
					{
						F (l_ad_asmonhp + 15) = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 17.0f)
					{
						F (l_ad_asmonhp + 16) = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 18.0f)
					{
						F (l_ad_asmonhp + 17) = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 22.0f)
				{
					if (indexs___ < 19.0f)
					{
						F (l_ad_asmonhp + 18) = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 20.0f)
					{
						F (l_ad_asmonhp + 19) = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 21.0f)
					{
						F (l_ad_asmonhp + 20) = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 22.0f)
				{
					F (l_ad_asmonhp + 21) = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 23.0f)
				{
					F (l_ad_asmonhp + 22) = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 24.0f)
				{
					F (l_ad_asmonhp + 23) = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 25.0f)
				{
					F (l_ad_asmonhp + 24) = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 38.0f)
			{
				if (indexs___ < 32.0f)
				{
					if (indexs___ < 29.0f)
					{
						if (indexs___ < 26.0f)
						{
							F (l_ad_asmonhp + 25) = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 27.0f)
						{
							F (l_ad_asmonhp + 26) = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 28.0f)
						{
							F (l_ad_asmonhp + 27) = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 29.0f)
					{
						F (l_ad_asmonhp + 28) = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 30.0f)
					{
						F (l_ad_asmonhp + 29) = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 31.0f)
					{
						F (l_ad_asmonhp + 30) = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 35.0f)
				{
					if (indexs___ < 32.0f)
					{
						F (l_ad_asmonhp + 31) = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 33.0f)
					{
						F (l_ad_asmonhp + 32) = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 34.0f)
					{
						F (l_ad_asmonhp + 33) = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 35.0f)
				{
					F (l_ad_asmonhp + 34) = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 36.0f)
				{
					F (l_ad_asmonhp + 35) = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 37.0f)
				{
					F (l_ad_asmonhp + 36) = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 44.0f)
			{
				if (indexs___ < 41.0f)
				{
					if (indexs___ < 38.0f)
					{
						F (l_ad_asmonhp + 37) = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 39.0f)
					{
						F (l_ad_asmonhp + 38) = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 40.0f)
					{
						F (l_ad_asmonhp + 39) = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 41.0f)
				{
					F (l_ad_asmonhp + 40) = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 42.0f)
				{
					F (l_ad_asmonhp + 41) = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 43.0f)
				{
					F (l_ad_asmonhp + 42) = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 47.0f)
			{
				if (indexs___ < 44.0f)
				{
					F (l_ad_asmonhp + 43) = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 45.0f)
				{
					F (l_ad_asmonhp + 44) = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 46.0f)
				{
					F (l_ad_asmonhp + 45) = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 47.0f)
			{
				F (l_ad_asmonhp + 46) = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 48.0f)
			{
				F (l_ad_asmonhp + 47) = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 49.0f)
			{
				F (l_ad_asmonhp + 48) = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 50.0f)
			{
				F (l_ad_asmonhp + 49) = value___;
				QCPP_LEAVE ();
				return;
			}
		}
	}
	bi::error (qstr::bounds_check_failed_nl);
	QCPP_LEAVE ();
	return;
}

// ad/ad_client_advinfo.qc:1034
void ArrayGet_ad_asmonent (float __indexg)
{
	QCPP_ENTERF (24974);
	constexpr int l_ad_asmonent = 77499;
	// local entity ad_asmonent[ad_MAX_MONARRAY];
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 26.0f)
		{
			if (__indexg < 13.0f)
			{
				if (__indexg < 7.0f)
				{
					if (__indexg < 4.0f)
					{
						if (__indexg < 1.0f)
						{
							F (OFS_RETURN) = __indexg;
							QCPP_LEAVE ();
							return;
						}
						if (__indexg < 2.0f)
						{
							QCPP_RETURNG (l_ad_asmonent + 1);
							return;
						}
						if (__indexg < 3.0f)
						{
							QCPP_RETURNG (l_ad_asmonent + 2);
							return;
						}
					}
					if (__indexg < 4.0f)
					{
						QCPP_RETURNG (l_ad_asmonent + 3);
						return;
					}
					if (__indexg < 5.0f)
					{
						QCPP_RETURNG (l_ad_asmonent + 4);
						return;
					}
					if (__indexg < 6.0f)
					{
						QCPP_RETURNG (l_ad_asmonent + 5);
						return;
					}
				}
				if (__indexg < 10.0f)
				{
					if (__indexg < 7.0f)
					{
						QCPP_RETURNG (l_ad_asmonent + 6);
						return;
					}
					if (__indexg < 8.0f)
					{
						QCPP_RETURNG (l_ad_asmonent + 7);
						return;
					}
					if (__indexg < 9.0f)
					{
						QCPP_RETURNG (l_ad_asmonent + 8);
						return;
					}
				}
				if (__indexg < 10.0f)
				{
					QCPP_RETURNG (l_ad_asmonent + 9);
					return;
				}
				if (__indexg < 11.0f)
				{
					QCPP_RETURNG (l_ad_asmonent + 10);
					return;
				}
				if (__indexg < 12.0f)
				{
					QCPP_RETURNG (l_ad_asmonent + 11);
					return;
				}
			}
			if (__indexg < 19.0f)
			{
				if (__indexg < 16.0f)
				{
					if (__indexg < 13.0f)
					{
						QCPP_RETURNG (l_ad_asmonent + 12);
						return;
					}
					if (__indexg < 14.0f)
					{
						QCPP_RETURNG (l_ad_asmonent + 13);
						return;
					}
					if (__indexg < 15.0f)
					{
						QCPP_RETURNG (l_ad_asmonent + 14);
						return;
					}
				}
				if (__indexg < 16.0f)
				{
					QCPP_RETURNG (l_ad_asmonent + 15);
					return;
				}
				if (__indexg < 17.0f)
				{
					QCPP_RETURNG (l_ad_asmonent + 16);
					return;
				}
				if (__indexg < 18.0f)
				{
					QCPP_RETURNG (l_ad_asmonent + 17);
					return;
				}
			}
			if (__indexg < 22.0f)
			{
				if (__indexg < 19.0f)
				{
					QCPP_RETURNG (l_ad_asmonent + 18);
					return;
				}
				if (__indexg < 20.0f)
				{
					QCPP_RETURNG (l_ad_asmonent + 19);
					return;
				}
				if (__indexg < 21.0f)
				{
					QCPP_RETURNG (l_ad_asmonent + 20);
					return;
				}
			}
			if (__indexg < 22.0f)
			{
				QCPP_RETURNG (l_ad_asmonent + 21);
				return;
			}
			if (__indexg < 23.0f)
			{
				QCPP_RETURNG (l_ad_asmonent + 22);
				return;
			}
			if (__indexg < 24.0f)
			{
				QCPP_RETURNG (l_ad_asmonent + 23);
				return;
			}
			if (__indexg < 25.0f)
			{
				QCPP_RETURNG (l_ad_asmonent + 24);
				return;
			}
		}
		if (__indexg < 38.0f)
		{
			if (__indexg < 32.0f)
			{
				if (__indexg < 29.0f)
				{
					if (__indexg < 26.0f)
					{
						QCPP_RETURNG (l_ad_asmonent + 25);
						return;
					}
					if (__indexg < 27.0f)
					{
						QCPP_RETURNG (l_ad_asmonent + 26);
						return;
					}
					if (__indexg < 28.0f)
					{
						QCPP_RETURNG (l_ad_asmonent + 27);
						return;
					}
				}
				if (__indexg < 29.0f)
				{
					QCPP_RETURNG (l_ad_asmonent + 28);
					return;
				}
				if (__indexg < 30.0f)
				{
					QCPP_RETURNG (l_ad_asmonent + 29);
					return;
				}
				if (__indexg < 31.0f)
				{
					QCPP_RETURNG (l_ad_asmonent + 30);
					return;
				}
			}
			if (__indexg < 35.0f)
			{
				if (__indexg < 32.0f)
				{
					QCPP_RETURNG (l_ad_asmonent + 31);
					return;
				}
				if (__indexg < 33.0f)
				{
					QCPP_RETURNG (l_ad_asmonent + 32);
					return;
				}
				if (__indexg < 34.0f)
				{
					QCPP_RETURNG (l_ad_asmonent + 33);
					return;
				}
			}
			if (__indexg < 35.0f)
			{
				QCPP_RETURNG (l_ad_asmonent + 34);
				return;
			}
			if (__indexg < 36.0f)
			{
				QCPP_RETURNG (l_ad_asmonent + 35);
				return;
			}
			if (__indexg < 37.0f)
			{
				QCPP_RETURNG (l_ad_asmonent + 36);
				return;
			}
		}
		if (__indexg < 44.0f)
		{
			if (__indexg < 41.0f)
			{
				if (__indexg < 38.0f)
				{
					QCPP_RETURNG (l_ad_asmonent + 37);
					return;
				}
				if (__indexg < 39.0f)
				{
					QCPP_RETURNG (l_ad_asmonent + 38);
					return;
				}
				if (__indexg < 40.0f)
				{
					QCPP_RETURNG (l_ad_asmonent + 39);
					return;
				}
			}
			if (__indexg < 41.0f)
			{
				QCPP_RETURNG (l_ad_asmonent + 40);
				return;
			}
			if (__indexg < 42.0f)
			{
				QCPP_RETURNG (l_ad_asmonent + 41);
				return;
			}
			if (__indexg < 43.0f)
			{
				QCPP_RETURNG (l_ad_asmonent + 42);
				return;
			}
		}
		if (__indexg < 47.0f)
		{
			if (__indexg < 44.0f)
			{
				QCPP_RETURNG (l_ad_asmonent + 43);
				return;
			}
			if (__indexg < 45.0f)
			{
				QCPP_RETURNG (l_ad_asmonent + 44);
				return;
			}
			if (__indexg < 46.0f)
			{
				QCPP_RETURNG (l_ad_asmonent + 45);
				return;
			}
		}
		if (__indexg < 47.0f)
		{
			QCPP_RETURNG (l_ad_asmonent + 46);
			return;
		}
		if (__indexg < 48.0f)
		{
			QCPP_RETURNG (l_ad_asmonent + 47);
			return;
		}
		if (__indexg < 49.0f)
		{
			QCPP_RETURNG (l_ad_asmonent + 48);
			return;
		}
		if (__indexg < 50.0f)
		{
			QCPP_RETURNG (l_ad_asmonent + 49);
			return;
		}
	}
	bi::error (bi::sprintf (qstr::bounds_check_failed_0_g_g, __indexg, 50.0f));
	QCPP_RETURNG (l_ad_asmonent + 49);
	return;
}

// ad/ad_client_advinfo.qc:1035
void ArrayGet_ad_asmonhp (float __indexg)
{
	QCPP_ENTERF (24975);
	constexpr int l_ad_asmonhp = 77599;
	// local float ad_asmonqty[ad_MAX_MONARRAY], ad_asmonhp[ad_MAX_MONARRAY];
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 26.0f)
		{
			if (__indexg < 13.0f)
			{
				if (__indexg < 7.0f)
				{
					if (__indexg < 4.0f)
					{
						if (__indexg < 1.0f)
						{
							QCPP_RETURNG (l_ad_asmonhp);
							return;
						}
						if (__indexg < 2.0f)
						{
							QCPP_RETURNG (l_ad_asmonhp + 1);
							return;
						}
						if (__indexg < 3.0f)
						{
							QCPP_RETURNG (l_ad_asmonhp + 2);
							return;
						}
					}
					if (__indexg < 4.0f)
					{
						QCPP_RETURNG (l_ad_asmonhp + 3);
						return;
					}
					if (__indexg < 5.0f)
					{
						QCPP_RETURNG (l_ad_asmonhp + 4);
						return;
					}
					if (__indexg < 6.0f)
					{
						QCPP_RETURNG (l_ad_asmonhp + 5);
						return;
					}
				}
				if (__indexg < 10.0f)
				{
					if (__indexg < 7.0f)
					{
						QCPP_RETURNG (l_ad_asmonhp + 6);
						return;
					}
					if (__indexg < 8.0f)
					{
						QCPP_RETURNG (l_ad_asmonhp + 7);
						return;
					}
					if (__indexg < 9.0f)
					{
						QCPP_RETURNG (l_ad_asmonhp + 8);
						return;
					}
				}
				if (__indexg < 10.0f)
				{
					QCPP_RETURNG (l_ad_asmonhp + 9);
					return;
				}
				if (__indexg < 11.0f)
				{
					QCPP_RETURNG (l_ad_asmonhp + 10);
					return;
				}
				if (__indexg < 12.0f)
				{
					QCPP_RETURNG (l_ad_asmonhp + 11);
					return;
				}
			}
			if (__indexg < 19.0f)
			{
				if (__indexg < 16.0f)
				{
					if (__indexg < 13.0f)
					{
						QCPP_RETURNG (l_ad_asmonhp + 12);
						return;
					}
					if (__indexg < 14.0f)
					{
						QCPP_RETURNG (l_ad_asmonhp + 13);
						return;
					}
					if (__indexg < 15.0f)
					{
						QCPP_RETURNG (l_ad_asmonhp + 14);
						return;
					}
				}
				if (__indexg < 16.0f)
				{
					QCPP_RETURNG (l_ad_asmonhp + 15);
					return;
				}
				if (__indexg < 17.0f)
				{
					QCPP_RETURNG (l_ad_asmonhp + 16);
					return;
				}
				if (__indexg < 18.0f)
				{
					QCPP_RETURNG (l_ad_asmonhp + 17);
					return;
				}
			}
			if (__indexg < 22.0f)
			{
				if (__indexg < 19.0f)
				{
					QCPP_RETURNG (l_ad_asmonhp + 18);
					return;
				}
				if (__indexg < 20.0f)
				{
					QCPP_RETURNG (l_ad_asmonhp + 19);
					return;
				}
				if (__indexg < 21.0f)
				{
					QCPP_RETURNG (l_ad_asmonhp + 20);
					return;
				}
			}
			if (__indexg < 22.0f)
			{
				QCPP_RETURNG (l_ad_asmonhp + 21);
				return;
			}
			if (__indexg < 23.0f)
			{
				QCPP_RETURNG (l_ad_asmonhp + 22);
				return;
			}
			if (__indexg < 24.0f)
			{
				QCPP_RETURNG (l_ad_asmonhp + 23);
				return;
			}
			if (__indexg < 25.0f)
			{
				QCPP_RETURNG (l_ad_asmonhp + 24);
				return;
			}
		}
		if (__indexg < 38.0f)
		{
			if (__indexg < 32.0f)
			{
				if (__indexg < 29.0f)
				{
					if (__indexg < 26.0f)
					{
						QCPP_RETURNG (l_ad_asmonhp + 25);
						return;
					}
					if (__indexg < 27.0f)
					{
						QCPP_RETURNG (l_ad_asmonhp + 26);
						return;
					}
					if (__indexg < 28.0f)
					{
						QCPP_RETURNG (l_ad_asmonhp + 27);
						return;
					}
				}
				if (__indexg < 29.0f)
				{
					QCPP_RETURNG (l_ad_asmonhp + 28);
					return;
				}
				if (__indexg < 30.0f)
				{
					QCPP_RETURNG (l_ad_asmonhp + 29);
					return;
				}
				if (__indexg < 31.0f)
				{
					QCPP_RETURNG (l_ad_asmonhp + 30);
					return;
				}
			}
			if (__indexg < 35.0f)
			{
				if (__indexg < 32.0f)
				{
					QCPP_RETURNG (l_ad_asmonhp + 31);
					return;
				}
				if (__indexg < 33.0f)
				{
					QCPP_RETURNG (l_ad_asmonhp + 32);
					return;
				}
				if (__indexg < 34.0f)
				{
					QCPP_RETURNG (l_ad_asmonhp + 33);
					return;
				}
			}
			if (__indexg < 35.0f)
			{
				QCPP_RETURNG (l_ad_asmonhp + 34);
				return;
			}
			if (__indexg < 36.0f)
			{
				QCPP_RETURNG (l_ad_asmonhp + 35);
				return;
			}
			if (__indexg < 37.0f)
			{
				QCPP_RETURNG (l_ad_asmonhp + 36);
				return;
			}
		}
		if (__indexg < 44.0f)
		{
			if (__indexg < 41.0f)
			{
				if (__indexg < 38.0f)
				{
					QCPP_RETURNG (l_ad_asmonhp + 37);
					return;
				}
				if (__indexg < 39.0f)
				{
					QCPP_RETURNG (l_ad_asmonhp + 38);
					return;
				}
				if (__indexg < 40.0f)
				{
					QCPP_RETURNG (l_ad_asmonhp + 39);
					return;
				}
			}
			if (__indexg < 41.0f)
			{
				QCPP_RETURNG (l_ad_asmonhp + 40);
				return;
			}
			if (__indexg < 42.0f)
			{
				QCPP_RETURNG (l_ad_asmonhp + 41);
				return;
			}
			if (__indexg < 43.0f)
			{
				QCPP_RETURNG (l_ad_asmonhp + 42);
				return;
			}
		}
		if (__indexg < 47.0f)
		{
			if (__indexg < 44.0f)
			{
				QCPP_RETURNG (l_ad_asmonhp + 43);
				return;
			}
			if (__indexg < 45.0f)
			{
				QCPP_RETURNG (l_ad_asmonhp + 44);
				return;
			}
			if (__indexg < 46.0f)
			{
				QCPP_RETURNG (l_ad_asmonhp + 45);
				return;
			}
		}
		if (__indexg < 47.0f)
		{
			QCPP_RETURNG (l_ad_asmonhp + 46);
			return;
		}
		if (__indexg < 48.0f)
		{
			QCPP_RETURNG (l_ad_asmonhp + 47);
			return;
		}
		if (__indexg < 49.0f)
		{
			QCPP_RETURNG (l_ad_asmonhp + 48);
			return;
		}
		if (__indexg < 50.0f)
		{
			QCPP_RETURNG (l_ad_asmonhp + 49);
			return;
		}
	}
	bi::error (bi::sprintf (qstr::bounds_check_failed_0_g_g, __indexg, 50.0f));
	QCPP_RETURNG (l_ad_asmonhp + 49);
	return;
}

// ad/ad_client_advinfo.qc:1035
void ArrayGet_ad_asmonqty (float __indexg)
{
	QCPP_ENTERF (24976);
	constexpr int l_ad_asmonqty = 77549;
	// local float ad_asmonqty[ad_MAX_MONARRAY], ad_asmonhp[ad_MAX_MONARRAY];
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 26.0f)
		{
			if (__indexg < 13.0f)
			{
				if (__indexg < 7.0f)
				{
					if (__indexg < 4.0f)
					{
						if (__indexg < 1.0f)
						{
							QCPP_RETURNG (l_ad_asmonqty);
							return;
						}
						if (__indexg < 2.0f)
						{
							QCPP_RETURNG (l_ad_asmonqty + 1);
							return;
						}
						if (__indexg < 3.0f)
						{
							QCPP_RETURNG (l_ad_asmonqty + 2);
							return;
						}
					}
					if (__indexg < 4.0f)
					{
						QCPP_RETURNG (l_ad_asmonqty + 3);
						return;
					}
					if (__indexg < 5.0f)
					{
						QCPP_RETURNG (l_ad_asmonqty + 4);
						return;
					}
					if (__indexg < 6.0f)
					{
						QCPP_RETURNG (l_ad_asmonqty + 5);
						return;
					}
				}
				if (__indexg < 10.0f)
				{
					if (__indexg < 7.0f)
					{
						QCPP_RETURNG (l_ad_asmonqty + 6);
						return;
					}
					if (__indexg < 8.0f)
					{
						QCPP_RETURNG (l_ad_asmonqty + 7);
						return;
					}
					if (__indexg < 9.0f)
					{
						QCPP_RETURNG (l_ad_asmonqty + 8);
						return;
					}
				}
				if (__indexg < 10.0f)
				{
					QCPP_RETURNG (l_ad_asmonqty + 9);
					return;
				}
				if (__indexg < 11.0f)
				{
					QCPP_RETURNG (l_ad_asmonqty + 10);
					return;
				}
				if (__indexg < 12.0f)
				{
					QCPP_RETURNG (l_ad_asmonqty + 11);
					return;
				}
			}
			if (__indexg < 19.0f)
			{
				if (__indexg < 16.0f)
				{
					if (__indexg < 13.0f)
					{
						QCPP_RETURNG (l_ad_asmonqty + 12);
						return;
					}
					if (__indexg < 14.0f)
					{
						QCPP_RETURNG (l_ad_asmonqty + 13);
						return;
					}
					if (__indexg < 15.0f)
					{
						QCPP_RETURNG (l_ad_asmonqty + 14);
						return;
					}
				}
				if (__indexg < 16.0f)
				{
					QCPP_RETURNG (l_ad_asmonqty + 15);
					return;
				}
				if (__indexg < 17.0f)
				{
					QCPP_RETURNG (l_ad_asmonqty + 16);
					return;
				}
				if (__indexg < 18.0f)
				{
					QCPP_RETURNG (l_ad_asmonqty + 17);
					return;
				}
			}
			if (__indexg < 22.0f)
			{
				if (__indexg < 19.0f)
				{
					QCPP_RETURNG (l_ad_asmonqty + 18);
					return;
				}
				if (__indexg < 20.0f)
				{
					QCPP_RETURNG (l_ad_asmonqty + 19);
					return;
				}
				if (__indexg < 21.0f)
				{
					QCPP_RETURNG (l_ad_asmonqty + 20);
					return;
				}
			}
			if (__indexg < 22.0f)
			{
				QCPP_RETURNG (l_ad_asmonqty + 21);
				return;
			}
			if (__indexg < 23.0f)
			{
				QCPP_RETURNG (l_ad_asmonqty + 22);
				return;
			}
			if (__indexg < 24.0f)
			{
				QCPP_RETURNG (l_ad_asmonqty + 23);
				return;
			}
			if (__indexg < 25.0f)
			{
				QCPP_RETURNG (l_ad_asmonqty + 24);
				return;
			}
		}
		if (__indexg < 38.0f)
		{
			if (__indexg < 32.0f)
			{
				if (__indexg < 29.0f)
				{
					if (__indexg < 26.0f)
					{
						QCPP_RETURNG (l_ad_asmonqty + 25);
						return;
					}
					if (__indexg < 27.0f)
					{
						QCPP_RETURNG (l_ad_asmonqty + 26);
						return;
					}
					if (__indexg < 28.0f)
					{
						QCPP_RETURNG (l_ad_asmonqty + 27);
						return;
					}
				}
				if (__indexg < 29.0f)
				{
					QCPP_RETURNG (l_ad_asmonqty + 28);
					return;
				}
				if (__indexg < 30.0f)
				{
					QCPP_RETURNG (l_ad_asmonqty + 29);
					return;
				}
				if (__indexg < 31.0f)
				{
					QCPP_RETURNG (l_ad_asmonqty + 30);
					return;
				}
			}
			if (__indexg < 35.0f)
			{
				if (__indexg < 32.0f)
				{
					QCPP_RETURNG (l_ad_asmonqty + 31);
					return;
				}
				if (__indexg < 33.0f)
				{
					QCPP_RETURNG (l_ad_asmonqty + 32);
					return;
				}
				if (__indexg < 34.0f)
				{
					QCPP_RETURNG (l_ad_asmonqty + 33);
					return;
				}
			}
			if (__indexg < 35.0f)
			{
				QCPP_RETURNG (l_ad_asmonqty + 34);
				return;
			}
			if (__indexg < 36.0f)
			{
				QCPP_RETURNG (l_ad_asmonqty + 35);
				return;
			}
			if (__indexg < 37.0f)
			{
				QCPP_RETURNG (l_ad_asmonqty + 36);
				return;
			}
		}
		if (__indexg < 44.0f)
		{
			if (__indexg < 41.0f)
			{
				if (__indexg < 38.0f)
				{
					QCPP_RETURNG (l_ad_asmonqty + 37);
					return;
				}
				if (__indexg < 39.0f)
				{
					QCPP_RETURNG (l_ad_asmonqty + 38);
					return;
				}
				if (__indexg < 40.0f)
				{
					QCPP_RETURNG (l_ad_asmonqty + 39);
					return;
				}
			}
			if (__indexg < 41.0f)
			{
				QCPP_RETURNG (l_ad_asmonqty + 40);
				return;
			}
			if (__indexg < 42.0f)
			{
				QCPP_RETURNG (l_ad_asmonqty + 41);
				return;
			}
			if (__indexg < 43.0f)
			{
				QCPP_RETURNG (l_ad_asmonqty + 42);
				return;
			}
		}
		if (__indexg < 47.0f)
		{
			if (__indexg < 44.0f)
			{
				QCPP_RETURNG (l_ad_asmonqty + 43);
				return;
			}
			if (__indexg < 45.0f)
			{
				QCPP_RETURNG (l_ad_asmonqty + 44);
				return;
			}
			if (__indexg < 46.0f)
			{
				QCPP_RETURNG (l_ad_asmonqty + 45);
				return;
			}
		}
		if (__indexg < 47.0f)
		{
			QCPP_RETURNG (l_ad_asmonqty + 46);
			return;
		}
		if (__indexg < 48.0f)
		{
			QCPP_RETURNG (l_ad_asmonqty + 47);
			return;
		}
		if (__indexg < 49.0f)
		{
			QCPP_RETURNG (l_ad_asmonqty + 48);
			return;
		}
		if (__indexg < 50.0f)
		{
			QCPP_RETURNG (l_ad_asmonqty + 49);
			return;
		}
	}
	bi::error (bi::sprintf (qstr::bounds_check_failed_0_g_g, __indexg, 50.0f));
	QCPP_RETURNG (l_ad_asmonqty + 49);
	return;
}

// ad/ad_client_advinfo.qc:1035
void ArraySet_ad_asmonqty_24977 (float indexs___, float value___)
{
	QCPP_ENTERF (24977);
	constexpr int l_ad_asmonqty = 77549;
	// local float ad_asmonqty[ad_MAX_MONARRAY], ad_asmonhp[ad_MAX_MONARRAY];
	if (!(indexs___ < 0.0f))
	{
		if (!(indexs___ >= 50.0f))
		{
			if (indexs___ < 26.0f)
			{
				if (indexs___ < 13.0f)
				{
					if (indexs___ < 7.0f)
					{
						if (indexs___ < 4.0f)
						{
							if (indexs___ < 1.0f)
							{
								F (l_ad_asmonqty) = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 2.0f)
							{
								F (l_ad_asmonqty + 1) = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 3.0f)
							{
								F (l_ad_asmonqty + 2) = value___;
								QCPP_LEAVE ();
								return;
							}
						}
						if (indexs___ < 4.0f)
						{
							F (l_ad_asmonqty + 3) = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 5.0f)
						{
							F (l_ad_asmonqty + 4) = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 6.0f)
						{
							F (l_ad_asmonqty + 5) = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 10.0f)
					{
						if (indexs___ < 7.0f)
						{
							F (l_ad_asmonqty + 6) = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 8.0f)
						{
							F (l_ad_asmonqty + 7) = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 9.0f)
						{
							F (l_ad_asmonqty + 8) = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 10.0f)
					{
						F (l_ad_asmonqty + 9) = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 11.0f)
					{
						F (l_ad_asmonqty + 10) = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 12.0f)
					{
						F (l_ad_asmonqty + 11) = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 19.0f)
				{
					if (indexs___ < 16.0f)
					{
						if (indexs___ < 13.0f)
						{
							F (l_ad_asmonqty + 12) = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 14.0f)
						{
							F (l_ad_asmonqty + 13) = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 15.0f)
						{
							F (l_ad_asmonqty + 14) = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 16.0f)
					{
						F (l_ad_asmonqty + 15) = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 17.0f)
					{
						F (l_ad_asmonqty + 16) = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 18.0f)
					{
						F (l_ad_asmonqty + 17) = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 22.0f)
				{
					if (indexs___ < 19.0f)
					{
						F (l_ad_asmonqty + 18) = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 20.0f)
					{
						F (l_ad_asmonqty + 19) = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 21.0f)
					{
						F (l_ad_asmonqty + 20) = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 22.0f)
				{
					F (l_ad_asmonqty + 21) = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 23.0f)
				{
					F (l_ad_asmonqty + 22) = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 24.0f)
				{
					F (l_ad_asmonqty + 23) = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 25.0f)
				{
					F (l_ad_asmonqty + 24) = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 38.0f)
			{
				if (indexs___ < 32.0f)
				{
					if (indexs___ < 29.0f)
					{
						if (indexs___ < 26.0f)
						{
							F (l_ad_asmonqty + 25) = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 27.0f)
						{
							F (l_ad_asmonqty + 26) = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 28.0f)
						{
							F (l_ad_asmonqty + 27) = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 29.0f)
					{
						F (l_ad_asmonqty + 28) = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 30.0f)
					{
						F (l_ad_asmonqty + 29) = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 31.0f)
					{
						F (l_ad_asmonqty + 30) = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 35.0f)
				{
					if (indexs___ < 32.0f)
					{
						F (l_ad_asmonqty + 31) = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 33.0f)
					{
						F (l_ad_asmonqty + 32) = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 34.0f)
					{
						F (l_ad_asmonqty + 33) = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 35.0f)
				{
					F (l_ad_asmonqty + 34) = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 36.0f)
				{
					F (l_ad_asmonqty + 35) = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 37.0f)
				{
					F (l_ad_asmonqty + 36) = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 44.0f)
			{
				if (indexs___ < 41.0f)
				{
					if (indexs___ < 38.0f)
					{
						F (l_ad_asmonqty + 37) = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 39.0f)
					{
						F (l_ad_asmonqty + 38) = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 40.0f)
					{
						F (l_ad_asmonqty + 39) = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 41.0f)
				{
					F (l_ad_asmonqty + 40) = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 42.0f)
				{
					F (l_ad_asmonqty + 41) = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 43.0f)
				{
					F (l_ad_asmonqty + 42) = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 47.0f)
			{
				if (indexs___ < 44.0f)
				{
					F (l_ad_asmonqty + 43) = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 45.0f)
				{
					F (l_ad_asmonqty + 44) = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 46.0f)
				{
					F (l_ad_asmonqty + 45) = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 47.0f)
			{
				F (l_ad_asmonqty + 46) = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 48.0f)
			{
				F (l_ad_asmonqty + 47) = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 49.0f)
			{
				F (l_ad_asmonqty + 48) = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 50.0f)
			{
				F (l_ad_asmonqty + 49) = value___;
				QCPP_LEAVE ();
				return;
			}
		}
	}
	bi::error (qstr::bounds_check_failed_nl);
	QCPP_LEAVE ();
	return;
}

// ad/ad_client_advinfo.qc:1034
void ArraySet_ad_asmonent_24978 (float indexs___, int value___)
{
	QCPP_ENTERF (24978);
	constexpr int l_ad_asmonent = 77499;
	// local entity ad_asmonent[ad_MAX_MONARRAY];
	if (!(indexs___ < 0.0f))
	{
		if (!(indexs___ >= 50.0f))
		{
			if (indexs___ < 26.0f)
			{
				if (indexs___ < 13.0f)
				{
					if (indexs___ < 7.0f)
					{
						if (indexs___ < 4.0f)
						{
							if (indexs___ < 1.0f)
							{
								indexs___ = QF (value___);
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 2.0f)
							{
								// (a copy to itself)
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 3.0f)
							{
								I (l_ad_asmonent + 2) = value___;
								QCPP_LEAVE ();
								return;
							}
						}
						if (indexs___ < 4.0f)
						{
							I (l_ad_asmonent + 3) = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 5.0f)
						{
							I (l_ad_asmonent + 4) = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 6.0f)
						{
							I (l_ad_asmonent + 5) = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 10.0f)
					{
						if (indexs___ < 7.0f)
						{
							I (l_ad_asmonent + 6) = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 8.0f)
						{
							I (l_ad_asmonent + 7) = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 9.0f)
						{
							I (l_ad_asmonent + 8) = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 10.0f)
					{
						I (l_ad_asmonent + 9) = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 11.0f)
					{
						I (l_ad_asmonent + 10) = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 12.0f)
					{
						I (l_ad_asmonent + 11) = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 19.0f)
				{
					if (indexs___ < 16.0f)
					{
						if (indexs___ < 13.0f)
						{
							I (l_ad_asmonent + 12) = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 14.0f)
						{
							I (l_ad_asmonent + 13) = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 15.0f)
						{
							I (l_ad_asmonent + 14) = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 16.0f)
					{
						I (l_ad_asmonent + 15) = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 17.0f)
					{
						I (l_ad_asmonent + 16) = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 18.0f)
					{
						I (l_ad_asmonent + 17) = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 22.0f)
				{
					if (indexs___ < 19.0f)
					{
						I (l_ad_asmonent + 18) = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 20.0f)
					{
						I (l_ad_asmonent + 19) = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 21.0f)
					{
						I (l_ad_asmonent + 20) = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 22.0f)
				{
					I (l_ad_asmonent + 21) = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 23.0f)
				{
					I (l_ad_asmonent + 22) = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 24.0f)
				{
					I (l_ad_asmonent + 23) = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 25.0f)
				{
					I (l_ad_asmonent + 24) = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 38.0f)
			{
				if (indexs___ < 32.0f)
				{
					if (indexs___ < 29.0f)
					{
						if (indexs___ < 26.0f)
						{
							I (l_ad_asmonent + 25) = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 27.0f)
						{
							I (l_ad_asmonent + 26) = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 28.0f)
						{
							I (l_ad_asmonent + 27) = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 29.0f)
					{
						I (l_ad_asmonent + 28) = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 30.0f)
					{
						I (l_ad_asmonent + 29) = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 31.0f)
					{
						I (l_ad_asmonent + 30) = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 35.0f)
				{
					if (indexs___ < 32.0f)
					{
						I (l_ad_asmonent + 31) = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 33.0f)
					{
						I (l_ad_asmonent + 32) = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 34.0f)
					{
						I (l_ad_asmonent + 33) = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 35.0f)
				{
					I (l_ad_asmonent + 34) = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 36.0f)
				{
					I (l_ad_asmonent + 35) = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 37.0f)
				{
					I (l_ad_asmonent + 36) = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 44.0f)
			{
				if (indexs___ < 41.0f)
				{
					if (indexs___ < 38.0f)
					{
						I (l_ad_asmonent + 37) = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 39.0f)
					{
						I (l_ad_asmonent + 38) = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 40.0f)
					{
						I (l_ad_asmonent + 39) = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 41.0f)
				{
					I (l_ad_asmonent + 40) = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 42.0f)
				{
					I (l_ad_asmonent + 41) = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 43.0f)
				{
					I (l_ad_asmonent + 42) = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 47.0f)
			{
				if (indexs___ < 44.0f)
				{
					I (l_ad_asmonent + 43) = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 45.0f)
				{
					I (l_ad_asmonent + 44) = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 46.0f)
				{
					I (l_ad_asmonent + 45) = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 47.0f)
			{
				I (l_ad_asmonent + 46) = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 48.0f)
			{
				I (l_ad_asmonent + 47) = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 49.0f)
			{
				I (l_ad_asmonent + 48) = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 50.0f)
			{
				I (l_ad_asmonent + 49) = value___;
				QCPP_LEAVE ();
				return;
			}
		}
	}
	bi::error (qstr::bounds_check_failed_nl);
	QCPP_LEAVE ();
	return;
}

// ad/ad_client_advinfo.qc:1035
void ArraySet_ad_asmonqty_24979 (float indexs___, float value___)
{
	QCPP_ENTERF (24979);
	constexpr int l_ad_asmonqty = 77549;
	// local float ad_asmonqty[ad_MAX_MONARRAY], ad_asmonhp[ad_MAX_MONARRAY];
	if (!(indexs___ < 0.0f))
	{
		if (!(indexs___ >= 50.0f))
		{
			if (indexs___ < 26.0f)
			{
				if (indexs___ < 13.0f)
				{
					if (indexs___ < 7.0f)
					{
						if (indexs___ < 4.0f)
						{
							if (indexs___ < 1.0f)
							{
								F (l_ad_asmonqty) = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 2.0f)
							{
								F (l_ad_asmonqty + 1) = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 3.0f)
							{
								F (l_ad_asmonqty + 2) = value___;
								QCPP_LEAVE ();
								return;
							}
						}
						if (indexs___ < 4.0f)
						{
							F (l_ad_asmonqty + 3) = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 5.0f)
						{
							F (l_ad_asmonqty + 4) = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 6.0f)
						{
							F (l_ad_asmonqty + 5) = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 10.0f)
					{
						if (indexs___ < 7.0f)
						{
							F (l_ad_asmonqty + 6) = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 8.0f)
						{
							F (l_ad_asmonqty + 7) = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 9.0f)
						{
							F (l_ad_asmonqty + 8) = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 10.0f)
					{
						F (l_ad_asmonqty + 9) = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 11.0f)
					{
						F (l_ad_asmonqty + 10) = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 12.0f)
					{
						F (l_ad_asmonqty + 11) = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 19.0f)
				{
					if (indexs___ < 16.0f)
					{
						if (indexs___ < 13.0f)
						{
							F (l_ad_asmonqty + 12) = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 14.0f)
						{
							F (l_ad_asmonqty + 13) = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 15.0f)
						{
							F (l_ad_asmonqty + 14) = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 16.0f)
					{
						F (l_ad_asmonqty + 15) = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 17.0f)
					{
						F (l_ad_asmonqty + 16) = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 18.0f)
					{
						F (l_ad_asmonqty + 17) = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 22.0f)
				{
					if (indexs___ < 19.0f)
					{
						F (l_ad_asmonqty + 18) = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 20.0f)
					{
						F (l_ad_asmonqty + 19) = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 21.0f)
					{
						F (l_ad_asmonqty + 20) = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 22.0f)
				{
					F (l_ad_asmonqty + 21) = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 23.0f)
				{
					F (l_ad_asmonqty + 22) = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 24.0f)
				{
					F (l_ad_asmonqty + 23) = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 25.0f)
				{
					F (l_ad_asmonqty + 24) = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 38.0f)
			{
				if (indexs___ < 32.0f)
				{
					if (indexs___ < 29.0f)
					{
						if (indexs___ < 26.0f)
						{
							F (l_ad_asmonqty + 25) = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 27.0f)
						{
							F (l_ad_asmonqty + 26) = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 28.0f)
						{
							F (l_ad_asmonqty + 27) = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 29.0f)
					{
						F (l_ad_asmonqty + 28) = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 30.0f)
					{
						F (l_ad_asmonqty + 29) = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 31.0f)
					{
						F (l_ad_asmonqty + 30) = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 35.0f)
				{
					if (indexs___ < 32.0f)
					{
						F (l_ad_asmonqty + 31) = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 33.0f)
					{
						F (l_ad_asmonqty + 32) = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 34.0f)
					{
						F (l_ad_asmonqty + 33) = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 35.0f)
				{
					F (l_ad_asmonqty + 34) = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 36.0f)
				{
					F (l_ad_asmonqty + 35) = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 37.0f)
				{
					F (l_ad_asmonqty + 36) = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 44.0f)
			{
				if (indexs___ < 41.0f)
				{
					if (indexs___ < 38.0f)
					{
						F (l_ad_asmonqty + 37) = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 39.0f)
					{
						F (l_ad_asmonqty + 38) = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 40.0f)
					{
						F (l_ad_asmonqty + 39) = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 41.0f)
				{
					F (l_ad_asmonqty + 40) = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 42.0f)
				{
					F (l_ad_asmonqty + 41) = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 43.0f)
				{
					F (l_ad_asmonqty + 42) = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 47.0f)
			{
				if (indexs___ < 44.0f)
				{
					F (l_ad_asmonqty + 43) = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 45.0f)
				{
					F (l_ad_asmonqty + 44) = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 46.0f)
				{
					F (l_ad_asmonqty + 45) = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 47.0f)
			{
				F (l_ad_asmonqty + 46) = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 48.0f)
			{
				F (l_ad_asmonqty + 47) = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 49.0f)
			{
				F (l_ad_asmonqty + 48) = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 50.0f)
			{
				F (l_ad_asmonqty + 49) = value___;
				QCPP_LEAVE ();
				return;
			}
		}
	}
	bi::error (qstr::bounds_check_failed_nl);
	QCPP_LEAVE ();
	return;
}

// ad/ad_client_advinfo.qc:1035
void ArraySet_ad_asmonhp_24980 (float indexs___, float value___)
{
	QCPP_ENTERF (24980);
	constexpr int l_ad_asmonhp = 77599;
	// local float ad_asmonqty[ad_MAX_MONARRAY], ad_asmonhp[ad_MAX_MONARRAY];
	if (!(indexs___ < 0.0f))
	{
		if (!(indexs___ >= 50.0f))
		{
			if (indexs___ < 26.0f)
			{
				if (indexs___ < 13.0f)
				{
					if (indexs___ < 7.0f)
					{
						if (indexs___ < 4.0f)
						{
							if (indexs___ < 1.0f)
							{
								F (l_ad_asmonhp) = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 2.0f)
							{
								F (l_ad_asmonhp + 1) = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 3.0f)
							{
								F (l_ad_asmonhp + 2) = value___;
								QCPP_LEAVE ();
								return;
							}
						}
						if (indexs___ < 4.0f)
						{
							F (l_ad_asmonhp + 3) = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 5.0f)
						{
							F (l_ad_asmonhp + 4) = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 6.0f)
						{
							F (l_ad_asmonhp + 5) = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 10.0f)
					{
						if (indexs___ < 7.0f)
						{
							F (l_ad_asmonhp + 6) = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 8.0f)
						{
							F (l_ad_asmonhp + 7) = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 9.0f)
						{
							F (l_ad_asmonhp + 8) = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 10.0f)
					{
						F (l_ad_asmonhp + 9) = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 11.0f)
					{
						F (l_ad_asmonhp + 10) = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 12.0f)
					{
						F (l_ad_asmonhp + 11) = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 19.0f)
				{
					if (indexs___ < 16.0f)
					{
						if (indexs___ < 13.0f)
						{
							F (l_ad_asmonhp + 12) = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 14.0f)
						{
							F (l_ad_asmonhp + 13) = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 15.0f)
						{
							F (l_ad_asmonhp + 14) = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 16.0f)
					{
						F (l_ad_asmonhp + 15) = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 17.0f)
					{
						F (l_ad_asmonhp + 16) = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 18.0f)
					{
						F (l_ad_asmonhp + 17) = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 22.0f)
				{
					if (indexs___ < 19.0f)
					{
						F (l_ad_asmonhp + 18) = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 20.0f)
					{
						F (l_ad_asmonhp + 19) = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 21.0f)
					{
						F (l_ad_asmonhp + 20) = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 22.0f)
				{
					F (l_ad_asmonhp + 21) = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 23.0f)
				{
					F (l_ad_asmonhp + 22) = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 24.0f)
				{
					F (l_ad_asmonhp + 23) = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 25.0f)
				{
					F (l_ad_asmonhp + 24) = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 38.0f)
			{
				if (indexs___ < 32.0f)
				{
					if (indexs___ < 29.0f)
					{
						if (indexs___ < 26.0f)
						{
							F (l_ad_asmonhp + 25) = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 27.0f)
						{
							F (l_ad_asmonhp + 26) = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 28.0f)
						{
							F (l_ad_asmonhp + 27) = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 29.0f)
					{
						F (l_ad_asmonhp + 28) = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 30.0f)
					{
						F (l_ad_asmonhp + 29) = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 31.0f)
					{
						F (l_ad_asmonhp + 30) = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 35.0f)
				{
					if (indexs___ < 32.0f)
					{
						F (l_ad_asmonhp + 31) = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 33.0f)
					{
						F (l_ad_asmonhp + 32) = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 34.0f)
					{
						F (l_ad_asmonhp + 33) = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 35.0f)
				{
					F (l_ad_asmonhp + 34) = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 36.0f)
				{
					F (l_ad_asmonhp + 35) = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 37.0f)
				{
					F (l_ad_asmonhp + 36) = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 44.0f)
			{
				if (indexs___ < 41.0f)
				{
					if (indexs___ < 38.0f)
					{
						F (l_ad_asmonhp + 37) = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 39.0f)
					{
						F (l_ad_asmonhp + 38) = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 40.0f)
					{
						F (l_ad_asmonhp + 39) = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 41.0f)
				{
					F (l_ad_asmonhp + 40) = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 42.0f)
				{
					F (l_ad_asmonhp + 41) = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 43.0f)
				{
					F (l_ad_asmonhp + 42) = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 47.0f)
			{
				if (indexs___ < 44.0f)
				{
					F (l_ad_asmonhp + 43) = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 45.0f)
				{
					F (l_ad_asmonhp + 44) = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 46.0f)
				{
					F (l_ad_asmonhp + 45) = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 47.0f)
			{
				F (l_ad_asmonhp + 46) = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 48.0f)
			{
				F (l_ad_asmonhp + 47) = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 49.0f)
			{
				F (l_ad_asmonhp + 48) = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 50.0f)
			{
				F (l_ad_asmonhp + 49) = value___;
				QCPP_LEAVE ();
				return;
			}
		}
	}
	bi::error (qstr::bounds_check_failed_nl);
	QCPP_LEAVE ();
	return;
}

// ad/ad_client_advinfo.qc:1034
void ArrayGet_ad_asmonent_24981 (float __indexg)
{
	QCPP_ENTERF (24981);
	constexpr int l_ad_asmonent = 77499;
	// local entity ad_asmonent[ad_MAX_MONARRAY];
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 26.0f)
		{
			if (__indexg < 13.0f)
			{
				if (__indexg < 7.0f)
				{
					if (__indexg < 4.0f)
					{
						if (__indexg < 1.0f)
						{
							F (OFS_RETURN) = __indexg;
							QCPP_LEAVE ();
							return;
						}
						if (__indexg < 2.0f)
						{
							QCPP_RETURNG (l_ad_asmonent + 1);
							return;
						}
						if (__indexg < 3.0f)
						{
							QCPP_RETURNG (l_ad_asmonent + 2);
							return;
						}
					}
					if (__indexg < 4.0f)
					{
						QCPP_RETURNG (l_ad_asmonent + 3);
						return;
					}
					if (__indexg < 5.0f)
					{
						QCPP_RETURNG (l_ad_asmonent + 4);
						return;
					}
					if (__indexg < 6.0f)
					{
						QCPP_RETURNG (l_ad_asmonent + 5);
						return;
					}
				}
				if (__indexg < 10.0f)
				{
					if (__indexg < 7.0f)
					{
						QCPP_RETURNG (l_ad_asmonent + 6);
						return;
					}
					if (__indexg < 8.0f)
					{
						QCPP_RETURNG (l_ad_asmonent + 7);
						return;
					}
					if (__indexg < 9.0f)
					{
						QCPP_RETURNG (l_ad_asmonent + 8);
						return;
					}
				}
				if (__indexg < 10.0f)
				{
					QCPP_RETURNG (l_ad_asmonent + 9);
					return;
				}
				if (__indexg < 11.0f)
				{
					QCPP_RETURNG (l_ad_asmonent + 10);
					return;
				}
				if (__indexg < 12.0f)
				{
					QCPP_RETURNG (l_ad_asmonent + 11);
					return;
				}
			}
			if (__indexg < 19.0f)
			{
				if (__indexg < 16.0f)
				{
					if (__indexg < 13.0f)
					{
						QCPP_RETURNG (l_ad_asmonent + 12);
						return;
					}
					if (__indexg < 14.0f)
					{
						QCPP_RETURNG (l_ad_asmonent + 13);
						return;
					}
					if (__indexg < 15.0f)
					{
						QCPP_RETURNG (l_ad_asmonent + 14);
						return;
					}
				}
				if (__indexg < 16.0f)
				{
					QCPP_RETURNG (l_ad_asmonent + 15);
					return;
				}
				if (__indexg < 17.0f)
				{
					QCPP_RETURNG (l_ad_asmonent + 16);
					return;
				}
				if (__indexg < 18.0f)
				{
					QCPP_RETURNG (l_ad_asmonent + 17);
					return;
				}
			}
			if (__indexg < 22.0f)
			{
				if (__indexg < 19.0f)
				{
					QCPP_RETURNG (l_ad_asmonent + 18);
					return;
				}
				if (__indexg < 20.0f)
				{
					QCPP_RETURNG (l_ad_asmonent + 19);
					return;
				}
				if (__indexg < 21.0f)
				{
					QCPP_RETURNG (l_ad_asmonent + 20);
					return;
				}
			}
			if (__indexg < 22.0f)
			{
				QCPP_RETURNG (l_ad_asmonent + 21);
				return;
			}
			if (__indexg < 23.0f)
			{
				QCPP_RETURNG (l_ad_asmonent + 22);
				return;
			}
			if (__indexg < 24.0f)
			{
				QCPP_RETURNG (l_ad_asmonent + 23);
				return;
			}
			if (__indexg < 25.0f)
			{
				QCPP_RETURNG (l_ad_asmonent + 24);
				return;
			}
		}
		if (__indexg < 38.0f)
		{
			if (__indexg < 32.0f)
			{
				if (__indexg < 29.0f)
				{
					if (__indexg < 26.0f)
					{
						QCPP_RETURNG (l_ad_asmonent + 25);
						return;
					}
					if (__indexg < 27.0f)
					{
						QCPP_RETURNG (l_ad_asmonent + 26);
						return;
					}
					if (__indexg < 28.0f)
					{
						QCPP_RETURNG (l_ad_asmonent + 27);
						return;
					}
				}
				if (__indexg < 29.0f)
				{
					QCPP_RETURNG (l_ad_asmonent + 28);
					return;
				}
				if (__indexg < 30.0f)
				{
					QCPP_RETURNG (l_ad_asmonent + 29);
					return;
				}
				if (__indexg < 31.0f)
				{
					QCPP_RETURNG (l_ad_asmonent + 30);
					return;
				}
			}
			if (__indexg < 35.0f)
			{
				if (__indexg < 32.0f)
				{
					QCPP_RETURNG (l_ad_asmonent + 31);
					return;
				}
				if (__indexg < 33.0f)
				{
					QCPP_RETURNG (l_ad_asmonent + 32);
					return;
				}
				if (__indexg < 34.0f)
				{
					QCPP_RETURNG (l_ad_asmonent + 33);
					return;
				}
			}
			if (__indexg < 35.0f)
			{
				QCPP_RETURNG (l_ad_asmonent + 34);
				return;
			}
			if (__indexg < 36.0f)
			{
				QCPP_RETURNG (l_ad_asmonent + 35);
				return;
			}
			if (__indexg < 37.0f)
			{
				QCPP_RETURNG (l_ad_asmonent + 36);
				return;
			}
		}
		if (__indexg < 44.0f)
		{
			if (__indexg < 41.0f)
			{
				if (__indexg < 38.0f)
				{
					QCPP_RETURNG (l_ad_asmonent + 37);
					return;
				}
				if (__indexg < 39.0f)
				{
					QCPP_RETURNG (l_ad_asmonent + 38);
					return;
				}
				if (__indexg < 40.0f)
				{
					QCPP_RETURNG (l_ad_asmonent + 39);
					return;
				}
			}
			if (__indexg < 41.0f)
			{
				QCPP_RETURNG (l_ad_asmonent + 40);
				return;
			}
			if (__indexg < 42.0f)
			{
				QCPP_RETURNG (l_ad_asmonent + 41);
				return;
			}
			if (__indexg < 43.0f)
			{
				QCPP_RETURNG (l_ad_asmonent + 42);
				return;
			}
		}
		if (__indexg < 47.0f)
		{
			if (__indexg < 44.0f)
			{
				QCPP_RETURNG (l_ad_asmonent + 43);
				return;
			}
			if (__indexg < 45.0f)
			{
				QCPP_RETURNG (l_ad_asmonent + 44);
				return;
			}
			if (__indexg < 46.0f)
			{
				QCPP_RETURNG (l_ad_asmonent + 45);
				return;
			}
		}
		if (__indexg < 47.0f)
		{
			QCPP_RETURNG (l_ad_asmonent + 46);
			return;
		}
		if (__indexg < 48.0f)
		{
			QCPP_RETURNG (l_ad_asmonent + 47);
			return;
		}
		if (__indexg < 49.0f)
		{
			QCPP_RETURNG (l_ad_asmonent + 48);
			return;
		}
		if (__indexg < 50.0f)
		{
			QCPP_RETURNG (l_ad_asmonent + 49);
			return;
		}
	}
	bi::error (bi::sprintf (qstr::bounds_check_failed_0_g_g, __indexg, 50.0f));
	QCPP_RETURNG (l_ad_asmonent + 49);
	return;
}

// ad/ad_client_advinfo.qc:1035
void ArraySet_ad_asmonhp_24982 (float indexs___, float value___)
{
	QCPP_ENTERF (24982);
	constexpr int l_ad_asmonhp = 77599;
	// local float ad_asmonqty[ad_MAX_MONARRAY], ad_asmonhp[ad_MAX_MONARRAY];
	if (!(indexs___ < 0.0f))
	{
		if (!(indexs___ >= 50.0f))
		{
			if (indexs___ < 26.0f)
			{
				if (indexs___ < 13.0f)
				{
					if (indexs___ < 7.0f)
					{
						if (indexs___ < 4.0f)
						{
							if (indexs___ < 1.0f)
							{
								F (l_ad_asmonhp) = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 2.0f)
							{
								F (l_ad_asmonhp + 1) = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 3.0f)
							{
								F (l_ad_asmonhp + 2) = value___;
								QCPP_LEAVE ();
								return;
							}
						}
						if (indexs___ < 4.0f)
						{
							F (l_ad_asmonhp + 3) = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 5.0f)
						{
							F (l_ad_asmonhp + 4) = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 6.0f)
						{
							F (l_ad_asmonhp + 5) = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 10.0f)
					{
						if (indexs___ < 7.0f)
						{
							F (l_ad_asmonhp + 6) = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 8.0f)
						{
							F (l_ad_asmonhp + 7) = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 9.0f)
						{
							F (l_ad_asmonhp + 8) = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 10.0f)
					{
						F (l_ad_asmonhp + 9) = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 11.0f)
					{
						F (l_ad_asmonhp + 10) = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 12.0f)
					{
						F (l_ad_asmonhp + 11) = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 19.0f)
				{
					if (indexs___ < 16.0f)
					{
						if (indexs___ < 13.0f)
						{
							F (l_ad_asmonhp + 12) = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 14.0f)
						{
							F (l_ad_asmonhp + 13) = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 15.0f)
						{
							F (l_ad_asmonhp + 14) = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 16.0f)
					{
						F (l_ad_asmonhp + 15) = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 17.0f)
					{
						F (l_ad_asmonhp + 16) = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 18.0f)
					{
						F (l_ad_asmonhp + 17) = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 22.0f)
				{
					if (indexs___ < 19.0f)
					{
						F (l_ad_asmonhp + 18) = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 20.0f)
					{
						F (l_ad_asmonhp + 19) = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 21.0f)
					{
						F (l_ad_asmonhp + 20) = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 22.0f)
				{
					F (l_ad_asmonhp + 21) = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 23.0f)
				{
					F (l_ad_asmonhp + 22) = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 24.0f)
				{
					F (l_ad_asmonhp + 23) = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 25.0f)
				{
					F (l_ad_asmonhp + 24) = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 38.0f)
			{
				if (indexs___ < 32.0f)
				{
					if (indexs___ < 29.0f)
					{
						if (indexs___ < 26.0f)
						{
							F (l_ad_asmonhp + 25) = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 27.0f)
						{
							F (l_ad_asmonhp + 26) = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 28.0f)
						{
							F (l_ad_asmonhp + 27) = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 29.0f)
					{
						F (l_ad_asmonhp + 28) = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 30.0f)
					{
						F (l_ad_asmonhp + 29) = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 31.0f)
					{
						F (l_ad_asmonhp + 30) = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 35.0f)
				{
					if (indexs___ < 32.0f)
					{
						F (l_ad_asmonhp + 31) = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 33.0f)
					{
						F (l_ad_asmonhp + 32) = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 34.0f)
					{
						F (l_ad_asmonhp + 33) = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 35.0f)
				{
					F (l_ad_asmonhp + 34) = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 36.0f)
				{
					F (l_ad_asmonhp + 35) = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 37.0f)
				{
					F (l_ad_asmonhp + 36) = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 44.0f)
			{
				if (indexs___ < 41.0f)
				{
					if (indexs___ < 38.0f)
					{
						F (l_ad_asmonhp + 37) = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 39.0f)
					{
						F (l_ad_asmonhp + 38) = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 40.0f)
					{
						F (l_ad_asmonhp + 39) = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 41.0f)
				{
					F (l_ad_asmonhp + 40) = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 42.0f)
				{
					F (l_ad_asmonhp + 41) = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 43.0f)
				{
					F (l_ad_asmonhp + 42) = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 47.0f)
			{
				if (indexs___ < 44.0f)
				{
					F (l_ad_asmonhp + 43) = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 45.0f)
				{
					F (l_ad_asmonhp + 44) = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 46.0f)
				{
					F (l_ad_asmonhp + 45) = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 47.0f)
			{
				F (l_ad_asmonhp + 46) = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 48.0f)
			{
				F (l_ad_asmonhp + 47) = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 49.0f)
			{
				F (l_ad_asmonhp + 48) = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 50.0f)
			{
				F (l_ad_asmonhp + 49) = value___;
				QCPP_LEAVE ();
				return;
			}
		}
	}
	bi::error (qstr::bounds_check_failed_nl);
	QCPP_LEAVE ();
	return;
}

// ad/ad_client_advinfo.qc:1035
void ArrayGet_ad_asmonqty_24983 (float __indexg)
{
	QCPP_ENTERF (24983);
	constexpr int l_ad_asmonqty = 77549;
	// local float ad_asmonqty[ad_MAX_MONARRAY], ad_asmonhp[ad_MAX_MONARRAY];
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 26.0f)
		{
			if (__indexg < 13.0f)
			{
				if (__indexg < 7.0f)
				{
					if (__indexg < 4.0f)
					{
						if (__indexg < 1.0f)
						{
							QCPP_RETURNG (l_ad_asmonqty);
							return;
						}
						if (__indexg < 2.0f)
						{
							QCPP_RETURNG (l_ad_asmonqty + 1);
							return;
						}
						if (__indexg < 3.0f)
						{
							QCPP_RETURNG (l_ad_asmonqty + 2);
							return;
						}
					}
					if (__indexg < 4.0f)
					{
						QCPP_RETURNG (l_ad_asmonqty + 3);
						return;
					}
					if (__indexg < 5.0f)
					{
						QCPP_RETURNG (l_ad_asmonqty + 4);
						return;
					}
					if (__indexg < 6.0f)
					{
						QCPP_RETURNG (l_ad_asmonqty + 5);
						return;
					}
				}
				if (__indexg < 10.0f)
				{
					if (__indexg < 7.0f)
					{
						QCPP_RETURNG (l_ad_asmonqty + 6);
						return;
					}
					if (__indexg < 8.0f)
					{
						QCPP_RETURNG (l_ad_asmonqty + 7);
						return;
					}
					if (__indexg < 9.0f)
					{
						QCPP_RETURNG (l_ad_asmonqty + 8);
						return;
					}
				}
				if (__indexg < 10.0f)
				{
					QCPP_RETURNG (l_ad_asmonqty + 9);
					return;
				}
				if (__indexg < 11.0f)
				{
					QCPP_RETURNG (l_ad_asmonqty + 10);
					return;
				}
				if (__indexg < 12.0f)
				{
					QCPP_RETURNG (l_ad_asmonqty + 11);
					return;
				}
			}
			if (__indexg < 19.0f)
			{
				if (__indexg < 16.0f)
				{
					if (__indexg < 13.0f)
					{
						QCPP_RETURNG (l_ad_asmonqty + 12);
						return;
					}
					if (__indexg < 14.0f)
					{
						QCPP_RETURNG (l_ad_asmonqty + 13);
						return;
					}
					if (__indexg < 15.0f)
					{
						QCPP_RETURNG (l_ad_asmonqty + 14);
						return;
					}
				}
				if (__indexg < 16.0f)
				{
					QCPP_RETURNG (l_ad_asmonqty + 15);
					return;
				}
				if (__indexg < 17.0f)
				{
					QCPP_RETURNG (l_ad_asmonqty + 16);
					return;
				}
				if (__indexg < 18.0f)
				{
					QCPP_RETURNG (l_ad_asmonqty + 17);
					return;
				}
			}
			if (__indexg < 22.0f)
			{
				if (__indexg < 19.0f)
				{
					QCPP_RETURNG (l_ad_asmonqty + 18);
					return;
				}
				if (__indexg < 20.0f)
				{
					QCPP_RETURNG (l_ad_asmonqty + 19);
					return;
				}
				if (__indexg < 21.0f)
				{
					QCPP_RETURNG (l_ad_asmonqty + 20);
					return;
				}
			}
			if (__indexg < 22.0f)
			{
				QCPP_RETURNG (l_ad_asmonqty + 21);
				return;
			}
			if (__indexg < 23.0f)
			{
				QCPP_RETURNG (l_ad_asmonqty + 22);
				return;
			}
			if (__indexg < 24.0f)
			{
				QCPP_RETURNG (l_ad_asmonqty + 23);
				return;
			}
			if (__indexg < 25.0f)
			{
				QCPP_RETURNG (l_ad_asmonqty + 24);
				return;
			}
		}
		if (__indexg < 38.0f)
		{
			if (__indexg < 32.0f)
			{
				if (__indexg < 29.0f)
				{
					if (__indexg < 26.0f)
					{
						QCPP_RETURNG (l_ad_asmonqty + 25);
						return;
					}
					if (__indexg < 27.0f)
					{
						QCPP_RETURNG (l_ad_asmonqty + 26);
						return;
					}
					if (__indexg < 28.0f)
					{
						QCPP_RETURNG (l_ad_asmonqty + 27);
						return;
					}
				}
				if (__indexg < 29.0f)
				{
					QCPP_RETURNG (l_ad_asmonqty + 28);
					return;
				}
				if (__indexg < 30.0f)
				{
					QCPP_RETURNG (l_ad_asmonqty + 29);
					return;
				}
				if (__indexg < 31.0f)
				{
					QCPP_RETURNG (l_ad_asmonqty + 30);
					return;
				}
			}
			if (__indexg < 35.0f)
			{
				if (__indexg < 32.0f)
				{
					QCPP_RETURNG (l_ad_asmonqty + 31);
					return;
				}
				if (__indexg < 33.0f)
				{
					QCPP_RETURNG (l_ad_asmonqty + 32);
					return;
				}
				if (__indexg < 34.0f)
				{
					QCPP_RETURNG (l_ad_asmonqty + 33);
					return;
				}
			}
			if (__indexg < 35.0f)
			{
				QCPP_RETURNG (l_ad_asmonqty + 34);
				return;
			}
			if (__indexg < 36.0f)
			{
				QCPP_RETURNG (l_ad_asmonqty + 35);
				return;
			}
			if (__indexg < 37.0f)
			{
				QCPP_RETURNG (l_ad_asmonqty + 36);
				return;
			}
		}
		if (__indexg < 44.0f)
		{
			if (__indexg < 41.0f)
			{
				if (__indexg < 38.0f)
				{
					QCPP_RETURNG (l_ad_asmonqty + 37);
					return;
				}
				if (__indexg < 39.0f)
				{
					QCPP_RETURNG (l_ad_asmonqty + 38);
					return;
				}
				if (__indexg < 40.0f)
				{
					QCPP_RETURNG (l_ad_asmonqty + 39);
					return;
				}
			}
			if (__indexg < 41.0f)
			{
				QCPP_RETURNG (l_ad_asmonqty + 40);
				return;
			}
			if (__indexg < 42.0f)
			{
				QCPP_RETURNG (l_ad_asmonqty + 41);
				return;
			}
			if (__indexg < 43.0f)
			{
				QCPP_RETURNG (l_ad_asmonqty + 42);
				return;
			}
		}
		if (__indexg < 47.0f)
		{
			if (__indexg < 44.0f)
			{
				QCPP_RETURNG (l_ad_asmonqty + 43);
				return;
			}
			if (__indexg < 45.0f)
			{
				QCPP_RETURNG (l_ad_asmonqty + 44);
				return;
			}
			if (__indexg < 46.0f)
			{
				QCPP_RETURNG (l_ad_asmonqty + 45);
				return;
			}
		}
		if (__indexg < 47.0f)
		{
			QCPP_RETURNG (l_ad_asmonqty + 46);
			return;
		}
		if (__indexg < 48.0f)
		{
			QCPP_RETURNG (l_ad_asmonqty + 47);
			return;
		}
		if (__indexg < 49.0f)
		{
			QCPP_RETURNG (l_ad_asmonqty + 48);
			return;
		}
		if (__indexg < 50.0f)
		{
			QCPP_RETURNG (l_ad_asmonqty + 49);
			return;
		}
	}
	bi::error (bi::sprintf (qstr::bounds_check_failed_0_g_g, __indexg, 50.0f));
	QCPP_RETURNG (l_ad_asmonqty + 49);
	return;
}

// ad/ad_client_advinfo.qc:1035
void ArrayGet_ad_asmonhp_24984 (float __indexg)
{
	QCPP_ENTERF (24984);
	constexpr int l_ad_asmonhp = 77599;
	// local float ad_asmonqty[ad_MAX_MONARRAY], ad_asmonhp[ad_MAX_MONARRAY];
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 26.0f)
		{
			if (__indexg < 13.0f)
			{
				if (__indexg < 7.0f)
				{
					if (__indexg < 4.0f)
					{
						if (__indexg < 1.0f)
						{
							QCPP_RETURNG (l_ad_asmonhp);
							return;
						}
						if (__indexg < 2.0f)
						{
							QCPP_RETURNG (l_ad_asmonhp + 1);
							return;
						}
						if (__indexg < 3.0f)
						{
							QCPP_RETURNG (l_ad_asmonhp + 2);
							return;
						}
					}
					if (__indexg < 4.0f)
					{
						QCPP_RETURNG (l_ad_asmonhp + 3);
						return;
					}
					if (__indexg < 5.0f)
					{
						QCPP_RETURNG (l_ad_asmonhp + 4);
						return;
					}
					if (__indexg < 6.0f)
					{
						QCPP_RETURNG (l_ad_asmonhp + 5);
						return;
					}
				}
				if (__indexg < 10.0f)
				{
					if (__indexg < 7.0f)
					{
						QCPP_RETURNG (l_ad_asmonhp + 6);
						return;
					}
					if (__indexg < 8.0f)
					{
						QCPP_RETURNG (l_ad_asmonhp + 7);
						return;
					}
					if (__indexg < 9.0f)
					{
						QCPP_RETURNG (l_ad_asmonhp + 8);
						return;
					}
				}
				if (__indexg < 10.0f)
				{
					QCPP_RETURNG (l_ad_asmonhp + 9);
					return;
				}
				if (__indexg < 11.0f)
				{
					QCPP_RETURNG (l_ad_asmonhp + 10);
					return;
				}
				if (__indexg < 12.0f)
				{
					QCPP_RETURNG (l_ad_asmonhp + 11);
					return;
				}
			}
			if (__indexg < 19.0f)
			{
				if (__indexg < 16.0f)
				{
					if (__indexg < 13.0f)
					{
						QCPP_RETURNG (l_ad_asmonhp + 12);
						return;
					}
					if (__indexg < 14.0f)
					{
						QCPP_RETURNG (l_ad_asmonhp + 13);
						return;
					}
					if (__indexg < 15.0f)
					{
						QCPP_RETURNG (l_ad_asmonhp + 14);
						return;
					}
				}
				if (__indexg < 16.0f)
				{
					QCPP_RETURNG (l_ad_asmonhp + 15);
					return;
				}
				if (__indexg < 17.0f)
				{
					QCPP_RETURNG (l_ad_asmonhp + 16);
					return;
				}
				if (__indexg < 18.0f)
				{
					QCPP_RETURNG (l_ad_asmonhp + 17);
					return;
				}
			}
			if (__indexg < 22.0f)
			{
				if (__indexg < 19.0f)
				{
					QCPP_RETURNG (l_ad_asmonhp + 18);
					return;
				}
				if (__indexg < 20.0f)
				{
					QCPP_RETURNG (l_ad_asmonhp + 19);
					return;
				}
				if (__indexg < 21.0f)
				{
					QCPP_RETURNG (l_ad_asmonhp + 20);
					return;
				}
			}
			if (__indexg < 22.0f)
			{
				QCPP_RETURNG (l_ad_asmonhp + 21);
				return;
			}
			if (__indexg < 23.0f)
			{
				QCPP_RETURNG (l_ad_asmonhp + 22);
				return;
			}
			if (__indexg < 24.0f)
			{
				QCPP_RETURNG (l_ad_asmonhp + 23);
				return;
			}
			if (__indexg < 25.0f)
			{
				QCPP_RETURNG (l_ad_asmonhp + 24);
				return;
			}
		}
		if (__indexg < 38.0f)
		{
			if (__indexg < 32.0f)
			{
				if (__indexg < 29.0f)
				{
					if (__indexg < 26.0f)
					{
						QCPP_RETURNG (l_ad_asmonhp + 25);
						return;
					}
					if (__indexg < 27.0f)
					{
						QCPP_RETURNG (l_ad_asmonhp + 26);
						return;
					}
					if (__indexg < 28.0f)
					{
						QCPP_RETURNG (l_ad_asmonhp + 27);
						return;
					}
				}
				if (__indexg < 29.0f)
				{
					QCPP_RETURNG (l_ad_asmonhp + 28);
					return;
				}
				if (__indexg < 30.0f)
				{
					QCPP_RETURNG (l_ad_asmonhp + 29);
					return;
				}
				if (__indexg < 31.0f)
				{
					QCPP_RETURNG (l_ad_asmonhp + 30);
					return;
				}
			}
			if (__indexg < 35.0f)
			{
				if (__indexg < 32.0f)
				{
					QCPP_RETURNG (l_ad_asmonhp + 31);
					return;
				}
				if (__indexg < 33.0f)
				{
					QCPP_RETURNG (l_ad_asmonhp + 32);
					return;
				}
				if (__indexg < 34.0f)
				{
					QCPP_RETURNG (l_ad_asmonhp + 33);
					return;
				}
			}
			if (__indexg < 35.0f)
			{
				QCPP_RETURNG (l_ad_asmonhp + 34);
				return;
			}
			if (__indexg < 36.0f)
			{
				QCPP_RETURNG (l_ad_asmonhp + 35);
				return;
			}
			if (__indexg < 37.0f)
			{
				QCPP_RETURNG (l_ad_asmonhp + 36);
				return;
			}
		}
		if (__indexg < 44.0f)
		{
			if (__indexg < 41.0f)
			{
				if (__indexg < 38.0f)
				{
					QCPP_RETURNG (l_ad_asmonhp + 37);
					return;
				}
				if (__indexg < 39.0f)
				{
					QCPP_RETURNG (l_ad_asmonhp + 38);
					return;
				}
				if (__indexg < 40.0f)
				{
					QCPP_RETURNG (l_ad_asmonhp + 39);
					return;
				}
			}
			if (__indexg < 41.0f)
			{
				QCPP_RETURNG (l_ad_asmonhp + 40);
				return;
			}
			if (__indexg < 42.0f)
			{
				QCPP_RETURNG (l_ad_asmonhp + 41);
				return;
			}
			if (__indexg < 43.0f)
			{
				QCPP_RETURNG (l_ad_asmonhp + 42);
				return;
			}
		}
		if (__indexg < 47.0f)
		{
			if (__indexg < 44.0f)
			{
				QCPP_RETURNG (l_ad_asmonhp + 43);
				return;
			}
			if (__indexg < 45.0f)
			{
				QCPP_RETURNG (l_ad_asmonhp + 44);
				return;
			}
			if (__indexg < 46.0f)
			{
				QCPP_RETURNG (l_ad_asmonhp + 45);
				return;
			}
		}
		if (__indexg < 47.0f)
		{
			QCPP_RETURNG (l_ad_asmonhp + 46);
			return;
		}
		if (__indexg < 48.0f)
		{
			QCPP_RETURNG (l_ad_asmonhp + 47);
			return;
		}
		if (__indexg < 49.0f)
		{
			QCPP_RETURNG (l_ad_asmonhp + 48);
			return;
		}
		if (__indexg < 50.0f)
		{
			QCPP_RETURNG (l_ad_asmonhp + 49);
			return;
		}
	}
	bi::error (bi::sprintf (qstr::bounds_check_failed_0_g_g, __indexg, 50.0f));
	QCPP_RETURNG (l_ad_asmonhp + 49);
	return;
}

// ad/ad_client_advinfo.qc:1035
void ArrayGet_ad_asmonqty_24985 (float __indexg)
{
	QCPP_ENTERF (24985);
	constexpr int l_ad_asmonqty = 77549;
	// local float ad_asmonqty[ad_MAX_MONARRAY], ad_asmonhp[ad_MAX_MONARRAY];
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 26.0f)
		{
			if (__indexg < 13.0f)
			{
				if (__indexg < 7.0f)
				{
					if (__indexg < 4.0f)
					{
						if (__indexg < 1.0f)
						{
							QCPP_RETURNG (l_ad_asmonqty);
							return;
						}
						if (__indexg < 2.0f)
						{
							QCPP_RETURNG (l_ad_asmonqty + 1);
							return;
						}
						if (__indexg < 3.0f)
						{
							QCPP_RETURNG (l_ad_asmonqty + 2);
							return;
						}
					}
					if (__indexg < 4.0f)
					{
						QCPP_RETURNG (l_ad_asmonqty + 3);
						return;
					}
					if (__indexg < 5.0f)
					{
						QCPP_RETURNG (l_ad_asmonqty + 4);
						return;
					}
					if (__indexg < 6.0f)
					{
						QCPP_RETURNG (l_ad_asmonqty + 5);
						return;
					}
				}
				if (__indexg < 10.0f)
				{
					if (__indexg < 7.0f)
					{
						QCPP_RETURNG (l_ad_asmonqty + 6);
						return;
					}
					if (__indexg < 8.0f)
					{
						QCPP_RETURNG (l_ad_asmonqty + 7);
						return;
					}
					if (__indexg < 9.0f)
					{
						QCPP_RETURNG (l_ad_asmonqty + 8);
						return;
					}
				}
				if (__indexg < 10.0f)
				{
					QCPP_RETURNG (l_ad_asmonqty + 9);
					return;
				}
				if (__indexg < 11.0f)
				{
					QCPP_RETURNG (l_ad_asmonqty + 10);
					return;
				}
				if (__indexg < 12.0f)
				{
					QCPP_RETURNG (l_ad_asmonqty + 11);
					return;
				}
			}
			if (__indexg < 19.0f)
			{
				if (__indexg < 16.0f)
				{
					if (__indexg < 13.0f)
					{
						QCPP_RETURNG (l_ad_asmonqty + 12);
						return;
					}
					if (__indexg < 14.0f)
					{
						QCPP_RETURNG (l_ad_asmonqty + 13);
						return;
					}
					if (__indexg < 15.0f)
					{
						QCPP_RETURNG (l_ad_asmonqty + 14);
						return;
					}
				}
				if (__indexg < 16.0f)
				{
					QCPP_RETURNG (l_ad_asmonqty + 15);
					return;
				}
				if (__indexg < 17.0f)
				{
					QCPP_RETURNG (l_ad_asmonqty + 16);
					return;
				}
				if (__indexg < 18.0f)
				{
					QCPP_RETURNG (l_ad_asmonqty + 17);
					return;
				}
			}
			if (__indexg < 22.0f)
			{
				if (__indexg < 19.0f)
				{
					QCPP_RETURNG (l_ad_asmonqty + 18);
					return;
				}
				if (__indexg < 20.0f)
				{
					QCPP_RETURNG (l_ad_asmonqty + 19);
					return;
				}
				if (__indexg < 21.0f)
				{
					QCPP_RETURNG (l_ad_asmonqty + 20);
					return;
				}
			}
			if (__indexg < 22.0f)
			{
				QCPP_RETURNG (l_ad_asmonqty + 21);
				return;
			}
			if (__indexg < 23.0f)
			{
				QCPP_RETURNG (l_ad_asmonqty + 22);
				return;
			}
			if (__indexg < 24.0f)
			{
				QCPP_RETURNG (l_ad_asmonqty + 23);
				return;
			}
			if (__indexg < 25.0f)
			{
				QCPP_RETURNG (l_ad_asmonqty + 24);
				return;
			}
		}
		if (__indexg < 38.0f)
		{
			if (__indexg < 32.0f)
			{
				if (__indexg < 29.0f)
				{
					if (__indexg < 26.0f)
					{
						QCPP_RETURNG (l_ad_asmonqty + 25);
						return;
					}
					if (__indexg < 27.0f)
					{
						QCPP_RETURNG (l_ad_asmonqty + 26);
						return;
					}
					if (__indexg < 28.0f)
					{
						QCPP_RETURNG (l_ad_asmonqty + 27);
						return;
					}
				}
				if (__indexg < 29.0f)
				{
					QCPP_RETURNG (l_ad_asmonqty + 28);
					return;
				}
				if (__indexg < 30.0f)
				{
					QCPP_RETURNG (l_ad_asmonqty + 29);
					return;
				}
				if (__indexg < 31.0f)
				{
					QCPP_RETURNG (l_ad_asmonqty + 30);
					return;
				}
			}
			if (__indexg < 35.0f)
			{
				if (__indexg < 32.0f)
				{
					QCPP_RETURNG (l_ad_asmonqty + 31);
					return;
				}
				if (__indexg < 33.0f)
				{
					QCPP_RETURNG (l_ad_asmonqty + 32);
					return;
				}
				if (__indexg < 34.0f)
				{
					QCPP_RETURNG (l_ad_asmonqty + 33);
					return;
				}
			}
			if (__indexg < 35.0f)
			{
				QCPP_RETURNG (l_ad_asmonqty + 34);
				return;
			}
			if (__indexg < 36.0f)
			{
				QCPP_RETURNG (l_ad_asmonqty + 35);
				return;
			}
			if (__indexg < 37.0f)
			{
				QCPP_RETURNG (l_ad_asmonqty + 36);
				return;
			}
		}
		if (__indexg < 44.0f)
		{
			if (__indexg < 41.0f)
			{
				if (__indexg < 38.0f)
				{
					QCPP_RETURNG (l_ad_asmonqty + 37);
					return;
				}
				if (__indexg < 39.0f)
				{
					QCPP_RETURNG (l_ad_asmonqty + 38);
					return;
				}
				if (__indexg < 40.0f)
				{
					QCPP_RETURNG (l_ad_asmonqty + 39);
					return;
				}
			}
			if (__indexg < 41.0f)
			{
				QCPP_RETURNG (l_ad_asmonqty + 40);
				return;
			}
			if (__indexg < 42.0f)
			{
				QCPP_RETURNG (l_ad_asmonqty + 41);
				return;
			}
			if (__indexg < 43.0f)
			{
				QCPP_RETURNG (l_ad_asmonqty + 42);
				return;
			}
		}
		if (__indexg < 47.0f)
		{
			if (__indexg < 44.0f)
			{
				QCPP_RETURNG (l_ad_asmonqty + 43);
				return;
			}
			if (__indexg < 45.0f)
			{
				QCPP_RETURNG (l_ad_asmonqty + 44);
				return;
			}
			if (__indexg < 46.0f)
			{
				QCPP_RETURNG (l_ad_asmonqty + 45);
				return;
			}
		}
		if (__indexg < 47.0f)
		{
			QCPP_RETURNG (l_ad_asmonqty + 46);
			return;
		}
		if (__indexg < 48.0f)
		{
			QCPP_RETURNG (l_ad_asmonqty + 47);
			return;
		}
		if (__indexg < 49.0f)
		{
			QCPP_RETURNG (l_ad_asmonqty + 48);
			return;
		}
		if (__indexg < 50.0f)
		{
			QCPP_RETURNG (l_ad_asmonqty + 49);
			return;
		}
	}
	bi::error (bi::sprintf (qstr::bounds_check_failed_0_g_g, __indexg, 50.0f));
	QCPP_RETURNG (l_ad_asmonqty + 49);
	return;
}


// ad/ad_client_advinfo.qc:65
void ad_zerofill_number (Ent ad_targ, float ad_ammoqty, Str ad_zero10, Str ad_zero100, Str ad_zero1000, Str ad_zero10000, Str ad_zero100000)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_zerofill_number);
	// if (ad_ammoqty > 99999 && ad_zero100000 == "") ad_ammoqty = 99999;
	if ((ad_ammoqty > 99999.0f) && QCPP_SEQ (ad_zero100000, qstr::empty))
	{
		ad_ammoqty = 99999.0f;
	}
	// if (ad_ammoqty > 9999 && ad_zero10000 == "") ad_ammoqty = 9999;
	if ((ad_ammoqty > 9999.0f) && QCPP_SEQ (ad_zero10000, qstr::empty))
	{
		ad_ammoqty = 9999.0f;
	}
	// if (ad_ammoqty > 999 && ad_zero1000 == "") ad_ammoqty = 999;
	if ((ad_ammoqty > 999.0f) && QCPP_SEQ (ad_zero1000, qstr::empty))
	{
		ad_ammoqty = 999.0f;
	}
	// if (ad_ammoqty > 99 && ad_zero100 == "") ad_ammoqty = 99;
	if ((ad_ammoqty > 99.0f) && QCPP_SEQ (ad_zero100, qstr::empty))
	{
		ad_ammoqty = 99.0f;
	}
	// if (ad_ammoqty < 100000 && ad_zero100000 != "") sprint(ad_targ, ad_zero100000);
	if ((ad_ammoqty < 100000.0f) && QCPP_SNE (ad_zero100000, qstr::empty))
	{
		qc::sprint (ad_targ, ad_zero100000);
	}
	// if (ad_ammoqty < 10000 && ad_zero10000 != "") sprint(ad_targ, ad_zero10000);
	if ((ad_ammoqty < 10000.0f) && QCPP_SNE (ad_zero10000, qstr::empty))
	{
		qc::sprint (ad_targ, ad_zero10000);
	}
	// if (ad_ammoqty < 1000 && ad_zero1000 != "") sprint(ad_targ, ad_zero1000);
	if ((ad_ammoqty < 1000.0f) && QCPP_SNE (ad_zero1000, qstr::empty))
	{
		qc::sprint (ad_targ, ad_zero1000);
	}
	// if (ad_ammoqty < 100 && ad_zero100 != "") sprint(ad_targ, ad_zero100);
	if ((ad_ammoqty < 100.0f) && QCPP_SNE (ad_zero100, qstr::empty))
	{
		qc::sprint (ad_targ, ad_zero100);
	}
	// if (ad_ammoqty < 10 && ad_zero10 != "") sprint(ad_targ, ad_zero10);
	if ((ad_ammoqty < 10.0f) && QCPP_SNE (ad_zero10, qstr::empty))
	{
		qc::sprint (ad_targ, ad_zero10);
	}
	// sprint(ad_targ, ftos(ad_ammoqty));
	qc::sprint (ad_targ, Str (QI (bi::ftos (ad_ammoqty).bits ())));
	// };
}

// ad/ad_client_advinfo.qc:82
void ad_display_ammostats (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_display_ammostats);
	float ad_statloop, t0;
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
	// if (!ad_ammocontrol) ad_ammocontrol = spawn();
	if (!G->ad_ammocontrol)
	{
		G->ad_ammocontrol = Ent (bi::spawn ().ofs ());
	}
	// if (ad_ammocontrol.state == ad_AC_PHASE0) {
	if (E (G->ad_ammocontrol)->state == G->cVR_OffHand)
	{
		// ad_statloop = 0;
		ad_statloop = 0.0f;
		// while(ad_statloop < ad_MAX_AMMOARRAY) {
		for (;;)
		{
			frame.loop ();
			if (!(ad_statloop < G->MOVETYPE_BOUNCE_))
				break;
			// ad_shellqty[ad_statloop] = ad_nailqty[ad_statloop] = 0;
			qc::ArraySet_ad_nailqty (ad_statloop, 0.0f);
			qc::ArraySet_ad_shellqty (ad_statloop, 0.0f);
			// ad_rockqty[ad_statloop] = ad_cellqty[ad_statloop] = 0;
			qc::ArraySet_ad_cellqty (ad_statloop, 0.0f);
			qc::ArraySet_ad_rockqty (ad_statloop, 0.0f);
			// ad_statloop = ad_statloop + 1;
			ad_statloop = ad_statloop + 1.0f;
		}
		// }
		// if (world.ammo_shells > ad_AMMO_MAXSHELLS) ad_shellqty[ad_AC_WORLDSPN] = ad_AMMO_MAXSHELLS;
		if (E (G->world)->ammo_shells > G->MAX_CHARMER_DISTANCE_)
		{
			G->ad_shellqty[7] = G->MAX_CHARMER_DISTANCE_;
			// else ad_shellqty[ad_AC_WORLDSPN] = world.ammo_shells;
		}
		else
		{
			G->ad_shellqty[7] = E (G->world)->ammo_shells;
			// if (world.ammo_nails > ad_AMMO_MAXNAILS) ad_nailqty[ad_AC_WORLDSPN] = ad_AMMO_MAXNAILS;
		}
		if (E (G->world)->ammo_nails > G->MAX_CHARMER_DISTANCE_)
		{
			G->ad_nailqty[7] = G->MAX_CHARMER_DISTANCE_;
			// else ad_nailqty[ad_AC_WORLDSPN] = world.ammo_nails;
		}
		else
		{
			G->ad_nailqty[7] = E (G->world)->ammo_nails;
			// if (world.ammo_rockets > ad_AMMO_MAXROCKETS) ad_rockqty[ad_AC_WORLDSPN] = ad_AMMO_MAXROCKETS;
		}
		if (E (G->world)->ammo_rockets > G->VR_SHOVE_MINSPEED_)
		{
			G->ad_rockqty[7] = G->VR_SHOVE_MINSPEED_;
			// else ad_rockqty[ad_AC_WORLDSPN] = world.ammo_rockets;
		}
		else
		{
			G->ad_rockqty[7] = E (G->world)->ammo_rockets;
			// if (world.ammo_cells > ad_AMMO_MAXCELLS) ad_cellqty[ad_AC_WORLDSPN] = ad_AMMO_MAXCELLS;
		}
		if (E (G->world)->ammo_cells > G->VR_SHOVE_MINSPEED_)
		{
			G->ad_cellqty[7] = G->VR_SHOVE_MINSPEED_;
			// else ad_cellqty[ad_AC_WORLDSPN] = world.ammo_cells;
		}
		else
		{
			G->ad_cellqty[7] = E (G->world)->ammo_cells;
			// ad_ammocontrol.owner = self;
		}
		G->ad_ammocontrol.set (&qfields::owner, self);
		// ad_ammocontrol.state = ad_AC_PHASE1;
		G->ad_ammocontrol.set (&qfields::state, G->TRUE_);
		// ad_ammocontrol.think = ad_ammostats_phase1;
		G->ad_ammocontrol.set (&qfields::think, G->ad_ammostats_phase1);
		// ad_ammocontrol.nextthink = time + 0.1;
		G->ad_ammocontrol.set (&qfields::nextthink, G->time + 0.100000001f);
	}
	// };
}

// ad/ad_client_advinfo.qc:126
void ad_ammostats_phase1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ammostats_phase1);
	float ad_as_shadaxe, ad_as_windowmaker, ad_as_plasmagun, t0, t1;
	int ad_entlist;
	// ad_as_wpnqty = ad_as_shadaxe = ad_as_plasmagun = ad_as_windowmaker = 0;
	ad_as_windowmaker = 0.0f;
	ad_as_plasmagun = 0.0f;
	ad_as_shadaxe = 0.0f;
	G->ad_as_wpnqty = 0.0f;
	// ad_as_artsuit = ad_as_artpent = ad_as_artinv = ad_as_artquad = 0;
	G->ad_as_artquad = 0.0f;
	G->ad_as_artinv = 0.0f;
	G->ad_as_artpent = 0.0f;
	G->ad_as_artsuit = 0.0f;
	// sprint(self.owner, "\b[--  Ammo and Monster Statistics  --]\b\n");
	qc::sprint (self->owner, qstr::nl);
	// sprint(self.owner,   "--------------------------------------\n");
	qc::sprint (self->owner, qstr::nl_2);
	// sprint(self.owner, "\bNo Type Ammo Weapon Name\b\n");
	qc::sprint (self->owner, qstr::nl_3);
	// ad_entlist = nextent(world);
	ad_entlist = bi::nextent (G->world).ofs ();
	// while (ad_entlist) {
	for (;;)
	{
		frame.loop ();
		if (!ad_entlist)
			break;
		// if (ad_entlist.flags & ad_FL_ITEM && ad_entlist.ad_classgroup == ad_CG_WEAPON) {
		t0 = (float)((int)E (ad_entlist)->flags & (int)G->QVR_VRBITS0_MAINHAND_RELOADING_);
		t1 = t0 != 0.0f;
		if (QI (t1))
		{
			t1 = E (ad_entlist)->ad_classgroup == G->VR_THROW_MISSILE_SPEED_;
		}
		if (t0 && t1)
		{
			// ad_as_wpnqty = ad_as_wpnqty + 1;
			G->ad_as_wpnqty = G->ad_as_wpnqty + 1.0f;
			// if (ad_entlist.ad_classtype == ad_CT_SHOTGUN || ad_entlist.ad_classtype == ad_CT_SUPER_SHOTGUN
			t0 = E (ad_entlist)->ad_classtype == G->ad_CT_SHOTGUN;
			if (!QI (t0))
			{
				t1 = E (ad_entlist)->ad_classtype == G->ad_CT_SUPER_SHOTGUN;
			}
			t0 = t0 || t1;
			// || ad_entlist.ad_classtype == ad_CT_UPGRADE_SSG) {
			if (!QI (t0))
			{
				t1 = E (ad_entlist)->ad_classtype == G->ad_CT_UPGRADE_SSG;
			}
			if (t0 || t1)
			{
				// ad_shellqty[ad_AC_WEAPON] = ad_shellqty[ad_AC_WEAPON] + ad_entlist.aflag;
				G->ad_shellqty[5] = G->ad_shellqty[5] + E (ad_entlist)->aflag;
				// ad_shellqty[ad_AC_SHOTSTART] = ad_TRUE;
				G->ad_shellqty[8] = G->TRUE_;
				// if (ad_as_wpnqty <= ad_MAX_WPNDISP) {
				if (G->ad_as_wpnqty <= G->IID_ROCKETS_)
				{
					// ad_zerofill_number(self.owner, ad_as_wpnqty, "0", "", "", "", "");
					qc::ad_zerofill_number (self->owner, G->ad_as_wpnqty, qstr::n0, qstr::empty, qstr::empty, qstr::empty, qstr::empty);
					// sprint(self.owner, " SHEL  ");
					qc::sprint (self->owner, qstr::shel);
					// ad_zerofill_number(self.owner, ad_entlist.aflag, "0", " ", "", "", "");
					qc::ad_zerofill_number (self->owner,
					                        E (ad_entlist)->aflag,
					                        qstr::n0,
					                        qstr::space,
					                        qstr::empty,
					                        qstr::empty,
					                        qstr::empty);
					// sprint(self.owner, " "); sprint(self.owner, ad_entlist.netname);
					qc::sprint (self->owner, qstr::space);
					qc::sprint (self->owner, E (ad_entlist)->netname);
					// sprint(self.owner, "\n");
					qc::sprint (self->owner, qstr::nl_4);
					// if (ad_entlist.ad_classtype == ad_CT_UPGRADE_SSG) ad_as_windowmaker = ad_TRUE;
					if (E (ad_entlist)->ad_classtype == G->ad_CT_UPGRADE_SSG)
					{
						ad_as_windowmaker = G->TRUE_;
					}
					// else if (ad_entlist.ad_classtype == ad_CT_NAILGUN || ad_entlist.ad_classtype == ad_CT_SUPER_NAILGUN) {
				}
			}
			else
			{
				if (E (ad_entlist)->ad_classtype == G->ad_CT_NAILGUN ||
				    E (ad_entlist)->ad_classtype == G->ad_CT_SUPER_NAILGUN)
				{
					// ad_nailqty[ad_AC_WEAPON] = ad_nailqty[ad_AC_WEAPON] + ad_entlist.aflag;
					G->ad_nailqty[5] = G->ad_nailqty[5] + E (ad_entlist)->aflag;
					// ad_nailqty[ad_AC_SHOTSTART] = ad_TRUE;
					G->ad_nailqty[8] = G->TRUE_;
					// if (ad_as_wpnqty <= ad_MAX_WPNDISP) {
					if (G->ad_as_wpnqty <= G->IID_ROCKETS_)
					{
						// ad_zerofill_number(self.owner, ad_as_wpnqty, "0", "", "", "", "");
						qc::ad_zerofill_number (self->owner,
						                        G->ad_as_wpnqty,
						                        qstr::n0,
						                        qstr::empty,
						                        qstr::empty,
						                        qstr::empty,
						                        qstr::empty);
						// sprint(self.owner, " NAIL  ");
						qc::sprint (self->owner, qstr::nail);
						// ad_zerofill_number(self.owner, ad_entlist.aflag, "0", " ", "", "", "");
						qc::ad_zerofill_number (self->owner,
						                        E (ad_entlist)->aflag,
						                        qstr::n0,
						                        qstr::space,
						                        qstr::empty,
						                        qstr::empty,
						                        qstr::empty);
						// sprint(self.owner, " "); sprint(self.owner, ad_entlist.netname);
						qc::sprint (self->owner, qstr::space);
						qc::sprint (self->owner, E (ad_entlist)->netname);
						// sprint(self.owner, "\n");
						qc::sprint (self->owner, qstr::nl_4);
					}
					// else if (ad_entlist.ad_classtype == ad_CT_GRENADE_LAUNCHER || ad_entlist.ad_classtype == ad_CT_ROCKET_LAUNCHER) {
				}
				else
				{
					if (E (ad_entlist)->ad_classtype == G->ad_CT_GRENADE_LAUNCHER ||
					    E (ad_entlist)->ad_classtype == G->ad_CT_ROCKET_LAUNCHER)
					{
						// ad_rockqty[ad_AC_WEAPON] = ad_rockqty[ad_AC_WEAPON] + ad_entlist.aflag;
						G->ad_rockqty[5] = G->ad_rockqty[5] + E (ad_entlist)->aflag;
						// ad_rockqty[ad_AC_SHOTSTART] = ad_TRUE;
						G->ad_rockqty[8] = G->TRUE_;
						// if (ad_as_wpnqty <= ad_MAX_WPNDISP) {
						if (G->ad_as_wpnqty <= G->IID_ROCKETS_)
						{
							// ad_zerofill_number(self.owner, ad_as_wpnqty, "0", "", "", "", "");
							qc::ad_zerofill_number (self->owner,
							                        G->ad_as_wpnqty,
							                        qstr::n0,
							                        qstr::empty,
							                        qstr::empty,
							                        qstr::empty,
							                        qstr::empty);
							// sprint(self.owner, " ROCK  ");
							qc::sprint (self->owner, qstr::rock);
							// ad_zerofill_number(self.owner, ad_entlist.aflag, "0", " ", "", "", "");
							qc::ad_zerofill_number (self->owner,
							                        E (ad_entlist)->aflag,
							                        qstr::n0,
							                        qstr::space,
							                        qstr::empty,
							                        qstr::empty,
							                        qstr::empty);
							// sprint(self.owner, " "); sprint(self.owner, ad_entlist.netname);
							qc::sprint (self->owner, qstr::space);
							qc::sprint (self->owner, E (ad_entlist)->netname);
							// sprint(self.owner, "\n");
							qc::sprint (self->owner, qstr::nl_4);
						}
						// else if (ad_entlist.ad_classtype == ad_CT_LIGHTNING || ad_entlist.ad_classtype == ad_CT_UPGRADE_LG) {
					}
					else
					{
						if (E (ad_entlist)->ad_classtype == G->ad_CT_LIGHTNING ||
						    E (ad_entlist)->ad_classtype == G->ad_CT_UPGRADE_LG)
						{
							// ad_cellqty[ad_AC_WEAPON] = ad_cellqty[ad_AC_WEAPON] + ad_entlist.aflag;
							G->ad_cellqty[5] = G->ad_cellqty[5] + E (ad_entlist)->aflag;
							// ad_cellqty[ad_AC_SHOTSTART] = ad_TRUE;
							G->ad_cellqty[8] = G->TRUE_;
							// if (ad_as_wpnqty <= ad_MAX_WPNDISP) {
							if (G->ad_as_wpnqty <= G->IID_ROCKETS_)
							{
								// ad_zerofill_number(self.owner, ad_as_wpnqty, "0", "", "", "", "");
								qc::ad_zerofill_number (self->owner,
								                        G->ad_as_wpnqty,
								                        qstr::n0,
								                        qstr::empty,
								                        qstr::empty,
								                        qstr::empty,
								                        qstr::empty);
								// sprint(self.owner, " CELL  ");
								qc::sprint (self->owner, qstr::cell);
								// ad_zerofill_number(self.owner, ad_entlist.aflag, "0", " ", "", "", "");
								qc::ad_zerofill_number (self->owner,
								                        E (ad_entlist)->aflag,
								                        qstr::n0,
								                        qstr::space,
								                        qstr::empty,
								                        qstr::empty,
								                        qstr::empty);
								// sprint(self.owner, " "); sprint(self.owner, ad_entlist.netname);
								qc::sprint (self->owner, qstr::space);
								qc::sprint (self->owner, E (ad_entlist)->netname);
								// sprint(self.owner, "\n");
								qc::sprint (self->owner, qstr::nl_4);
								// if (ad_entlist.ad_classtype == ad_CT_UPGRADE_LG) ad_as_plasmagun = ad_TRUE;
								if (E (ad_entlist)->ad_classtype == G->ad_CT_UPGRADE_LG)
								{
									ad_as_plasmagun = G->TRUE_;
								}
								// else if (ad_entlist.ad_classtype == ad_CT_UPGRADE_AXE && ad_as_wpnqty <= ad_MAX_WPNDISP) {
							}
						}
						else if ((E (ad_entlist)->ad_classtype == G->ad_CT_UPGRADE_AXE) &&
						         (G->ad_as_wpnqty <= G->IID_ROCKETS_))
						{
							// ad_zerofill_number(self.owner, ad_as_wpnqty, "0", "", "", "", "");
							qc::ad_zerofill_number (self->owner,
							                        G->ad_as_wpnqty,
							                        qstr::n0,
							                        qstr::empty,
							                        qstr::empty,
							                        qstr::empty,
							                        qstr::empty);
							// sprint(self.owner, "   --   -- Shadow Axe\n");
							qc::sprint (self->owner, qstr::shadow_axe_nl);
							// ad_as_shadaxe = ad_TRUE;
							ad_as_shadaxe = G->TRUE_;
							// else {
							// if (ad_as_wpnqty <= ad_MAX_WPNDISP)
						}
						else
						{
							if (G->ad_as_wpnqty <= G->IID_ROCKETS_)
							{
								// ad_zerofill_number(self.owner, ad_as_wpnqty, "0", "", "", "", "");
								qc::ad_zerofill_number (self->owner,
								                        G->ad_as_wpnqty,
								                        qstr::n0,
								                        qstr::empty,
								                        qstr::empty,
								                        qstr::empty,
								                        qstr::empty);
							}
							// sprint(self.owner, "   --   -- Unknown Weapon\n");
							qc::sprint (self->owner, qstr::unknown_weapon_nl);
							// if (ad_entlist.flags & ad_FL_ITEM && ad_entlist.ad_classgroup == ad_CG_ARTIFACT) {
						}
					}
				}
			}
		}
		t0 = (float)((int)E (ad_entlist)->flags & (int)G->QVR_VRBITS0_MAINHAND_RELOADING_);
		t1 = t0 != 0.0f;
		if (QI (t1))
		{
			t1 = E (ad_entlist)->ad_classgroup == G->VR_BUZZ_FLING_;
		}
		if (t0 && t1)
		{
			// if (ad_entlist.ad_classtype == ad_CT_ARTSUIT)
			if (E (ad_entlist)->ad_classtype == G->ad_CT_ARTSUIT)
			{
				// ad_as_artsuit = ad_as_artsuit + 1;
				G->ad_as_artsuit = G->ad_as_artsuit + 1.0f;
				// else if (ad_entlist.ad_classtype == ad_CT_ARTPENT)
			}
			else if (E (ad_entlist)->ad_classtype == G->ad_CT_ARTPENT)
			{
				// ad_as_artpent = ad_as_artpent + 1;
				G->ad_as_artpent = G->ad_as_artpent + 1.0f;
				// else if (ad_entlist.ad_classtype == ad_CT_ARTINVS)
			}
			else if (E (ad_entlist)->ad_classtype == G->ad_CT_ARTINVS)
			{
				// ad_as_artinv = ad_as_artinv + 1;
				G->ad_as_artinv = G->ad_as_artinv + 1.0f;
				// else if (ad_entlist.ad_classtype == ad_CT_ARTQUAD)
			}
			else if (E (ad_entlist)->ad_classtype == G->ad_CT_ARTQUAD)
			{
				// ad_as_artquad = ad_as_artquad + 1;
				G->ad_as_artquad = G->ad_as_artquad + 1.0f;
			}
			// ad_entlist = nextent(ad_entlist);
		}
		ad_entlist = bi::nextent (Ent (ad_entlist)).ofs ();
	}
	// }
	// if (ad_as_wpnqty == 0) sprint(self.owner, "NO weapon pickups found!\n");
	if (G->ad_as_wpnqty == 0.0f)
	{
		qc::sprint (self->owner, qstr::no_weapon_pickups_found_nl);
	}
	// if (ad_as_wpnqty > ad_MAX_WPNDISP) {
	if (G->ad_as_wpnqty > G->IID_ROCKETS_)
	{
		// sprint(self.owner, " * Found ("); sprint(self.owner, ftos(ad_as_wpnqty));
		qc::sprint (self->owner, qstr::found);
		qc::sprint (self->owner, Str (QI (bi::ftos (G->ad_as_wpnqty).bits ())));
		// sprint(self.owner, ") showing ("); sprint(self.owner, ftos(ad_MAX_WPNDISP));
		qc::sprint (self->owner, qstr::showing);
		qc::sprint (self->owner, Str (QI (bi::ftos (G->IID_ROCKETS_).bits ())));
		// sprint(self.owner, ") only!\n");
		qc::sprint (self->owner, qstr::only_nl);
	}
	// if (ad_as_shadaxe || ad_as_plasmagun || ad_as_windowmaker)
	if ((ad_as_shadaxe || ad_as_plasmagun) || ad_as_windowmaker)
	{
		// sprint(self.owner, " * Alt weapons exist to kill zombies!\n");
		qc::sprint (self->owner, qstr::alt_weapons_exist_to_kill_zombies);
	}
	// ad_ammocontrol.state = ad_AC_PHASE2;
	G->ad_ammocontrol.set (&qfields::state, G->VR_ATT_DAGGER_);
	// ad_ammocontrol.think = ad_ammostats_phase2;
	G->ad_ammocontrol.set (&qfields::think, G->ad_ammostats_phase2);
	// ad_ammocontrol.nextthink = time + 0.1;
	G->ad_ammocontrol.set (&qfields::nextthink, G->time + 0.100000001f);
	// };
}

// ad/ad_client_advinfo.qc:259
void ad_ammostats_phase2 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ammostats_phase2);
	float ad_mixedval, t0, t1;
	int ad_entlist;
	// ad_as_wpnqty = ad_as_backammo = 0;
	G->ad_as_backammo = 0.0f;
	G->ad_as_wpnqty = 0.0f;
	// sprint(self.owner,   "--------------------------------------\n");
	qc::sprint (self->owner, qstr::nl_2);
	// sprint(self.owner, "\b No Type  Qty L X R Ammo Name\b\n");
	qc::sprint (self->owner, qstr::nl_5);
	// ad_entlist = nextent(world);
	ad_entlist = bi::nextent (G->world).ofs ();
	// while (ad_entlist) {
	for (;;)
	{
		frame.loop ();
		if (!ad_entlist)
			break;
		// if (ad_entlist.flags & ad_FL_ITEM && ad_entlist.ad_classgroup == ad_CG_AMMOITEM) {
		t0 = (float)((int)E (ad_entlist)->flags & (int)G->QVR_VRBITS0_MAINHAND_RELOADING_);
		t1 = t0 != 0.0f;
		if (QI (t1))
		{
			t1 = E (ad_entlist)->ad_classgroup == G->MAX_CHARMER_DISTANCE_;
		}
		if (t0 && t1)
		{
			// if (ad_entlist.ad_classtype == ad_CT_AMMOSHELLS) {
			if (E (ad_entlist)->ad_classtype == G->ad_CT_AMMOSHELLS)
			{
				// ad_as_ammoqty = ad_as_ammoqty + 1;
				G->ad_as_ammoqty = G->ad_as_ammoqty + 1.0f;
				// ad_shellqty[ad_AC_AMMOQTY] = ad_shellqty[ad_AC_AMMOQTY] + ad_entlist.aflag;
				G->ad_shellqty[0] = G->ad_shellqty[0] + E (ad_entlist)->aflag;
				// if (ad_entlist.spawnflags & ad_A_LARGE) ad_shellqty[ad_AC_LARGEBOX] = ad_shellqty[ad_AC_LARGEBOX] + 1;
				if ((float)((int)E (ad_entlist)->spawnflags & (int)G->TRUE_) != 0.0f)
				{
					G->ad_shellqty[2] = G->ad_shellqty[2] + 1.0f;
					// else ad_shellqty[ad_AC_SMALLBOX] = ad_shellqty[ad_AC_SMALLBOX] + 1;
				}
				else
				{
					G->ad_shellqty[1] = G->ad_shellqty[1] + 1.0f;
					// if (ad_entlist.spawnflags & ad_ITEM_RESPAWN || ad_entlist.use == ad_SUB_regen)
				}
				t0 = (float)((int)E (ad_entlist)->spawnflags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_);
				t1 = t0 != 0.0f;
				if (!QI (t1))
				{
					t1 = E (ad_entlist)->use == G->ad_SUB_regen;
				}
				if (t0 || t1)
				{
					// ad_shellqty[ad_AC_RESPAWN] = ad_shellqty[ad_AC_RESPAWN] + ad_entlist.aflag;
					G->ad_shellqty[3] = G->ad_shellqty[3] + E (ad_entlist)->aflag;
				}
				// if (ad_as_ammoqty <= ad_MAX_AMMODISP) {
				if (G->ad_as_ammoqty <= G->GH_HOLD_SPEED_)
				{
					// ad_zerofill_number(self.owner, ad_as_ammoqty, "0", "0", "", "", "");
					qc::ad_zerofill_number (self->owner, G->ad_as_ammoqty, qstr::n0, qstr::n0, qstr::empty, qstr::empty, qstr::empty);
					// sprint(self.owner, " SHELL ");
					qc::sprint (self->owner, qstr::shell);
					// ad_zerofill_number(self.owner, ad_entlist.aflag, "0", " ", "", "", "");
					qc::ad_zerofill_number (self->owner,
					                        E (ad_entlist)->aflag,
					                        qstr::n0,
					                        qstr::space,
					                        qstr::empty,
					                        qstr::empty,
					                        qstr::empty);
					// if (ad_entlist.spawnflags & ad_A_LARGE) sprint(self.owner, " Y");
					if ((float)((int)E (ad_entlist)->spawnflags & (int)G->TRUE_) != 0.0f)
					{
						qc::sprint (self->owner, qstr::y);
						// else sprint(self.owner, " -");
					}
					else
					{
						qc::sprint (self->owner, qstr::space_dash);
						// if (ad_entlist.spawnflags & ad_A_LID) sprint(self.owner, " Y");
					}
					if ((float)((int)E (ad_entlist)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
					{
						qc::sprint (self->owner, qstr::y);
						// else sprint(self.owner, " -");
					}
					else
					{
						qc::sprint (self->owner, qstr::space_dash);
						// if (ad_entlist.spawnflags & ad_ITEM_RESPAWN) sprint(self.owner, " Y ");
					}
					if ((float)((int)E (ad_entlist)->spawnflags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_) != 0.0f)
					{
						qc::sprint (self->owner, qstr::y_2);
						// else sprint(self.owner, " - ");
					}
					else
					{
						qc::sprint (self->owner, qstr::space_dash_space);
						// sprint(self.owner, ad_entlist.netname);
					}
					qc::sprint (self->owner, E (ad_entlist)->netname);
					// sprint(self.owner, "\n");
					qc::sprint (self->owner, qstr::nl_4);
				}
				// else if (ad_entlist.ad_classtype == ad_CT_AMMONAILS) {
			}
			else if (E (ad_entlist)->ad_classtype == G->ad_CT_AMMONAILS)
			{
				// ad_as_ammoqty = ad_as_ammoqty + 1;
				G->ad_as_ammoqty = G->ad_as_ammoqty + 1.0f;
				// ad_nailqty[ad_AC_AMMOQTY] = ad_nailqty[ad_AC_AMMOQTY] + ad_entlist.aflag;
				G->ad_nailqty[0] = G->ad_nailqty[0] + E (ad_entlist)->aflag;
				// if (ad_entlist.spawnflags & ad_A_LARGE) ad_nailqty[ad_AC_LARGEBOX] = ad_nailqty[ad_AC_LARGEBOX] + 1;
				if ((float)((int)E (ad_entlist)->spawnflags & (int)G->TRUE_) != 0.0f)
				{
					G->ad_nailqty[2] = G->ad_nailqty[2] + 1.0f;
					// else ad_nailqty[ad_AC_SMALLBOX] = ad_nailqty[ad_AC_SMALLBOX] + 1;
				}
				else
				{
					G->ad_nailqty[1] = G->ad_nailqty[1] + 1.0f;
					// if (ad_entlist.spawnflags & ad_ITEM_RESPAWN || ad_entlist.use == ad_SUB_regen)
				}
				t0 = (float)((int)E (ad_entlist)->spawnflags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_);
				t1 = t0 != 0.0f;
				if (!QI (t1))
				{
					t1 = E (ad_entlist)->use == G->ad_SUB_regen;
				}
				if (t0 || t1)
				{
					// ad_nailqty[ad_AC_RESPAWN] = ad_nailqty[ad_AC_RESPAWN] + ad_entlist.aflag;
					G->ad_nailqty[3] = G->ad_nailqty[3] + E (ad_entlist)->aflag;
				}
				// if (ad_as_ammoqty <= ad_MAX_AMMODISP) {
				if (G->ad_as_ammoqty <= G->GH_HOLD_SPEED_)
				{
					// ad_zerofill_number(self.owner, ad_as_ammoqty, "0", "0", "", "", "");
					qc::ad_zerofill_number (self->owner, G->ad_as_ammoqty, qstr::n0, qstr::n0, qstr::empty, qstr::empty, qstr::empty);
					// sprint(self.owner, " NAIL  ");
					qc::sprint (self->owner, qstr::nail);
					// ad_zerofill_number(self.owner, ad_entlist.aflag, "0", " ", "", "", "");
					qc::ad_zerofill_number (self->owner,
					                        E (ad_entlist)->aflag,
					                        qstr::n0,
					                        qstr::space,
					                        qstr::empty,
					                        qstr::empty,
					                        qstr::empty);
					// if (ad_entlist.spawnflags & ad_A_LARGE) sprint(self.owner, " Y");
					if ((float)((int)E (ad_entlist)->spawnflags & (int)G->TRUE_) != 0.0f)
					{
						qc::sprint (self->owner, qstr::y);
						// else sprint(self.owner, " -");
					}
					else
					{
						qc::sprint (self->owner, qstr::space_dash);
						// if (ad_entlist.spawnflags & ad_A_LID) sprint(self.owner, " Y");
					}
					if ((float)((int)E (ad_entlist)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
					{
						qc::sprint (self->owner, qstr::y);
						// else sprint(self.owner, " -");
					}
					else
					{
						qc::sprint (self->owner, qstr::space_dash);
						// if (ad_entlist.spawnflags & ad_ITEM_RESPAWN) sprint(self.owner, " Y ");
					}
					if ((float)((int)E (ad_entlist)->spawnflags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_) != 0.0f)
					{
						qc::sprint (self->owner, qstr::y_2);
						// else sprint(self.owner, " - ");
					}
					else
					{
						qc::sprint (self->owner, qstr::space_dash_space);
						// sprint(self.owner, ad_entlist.netname);
					}
					qc::sprint (self->owner, E (ad_entlist)->netname);
					// sprint(self.owner, "\n");
					qc::sprint (self->owner, qstr::nl_4);
				}
				// else if (ad_entlist.ad_classtype == ad_CT_AMMOROCKETS) {
			}
			else if (E (ad_entlist)->ad_classtype == G->ad_CT_AMMOROCKETS)
			{
				// ad_as_ammoqty = ad_as_ammoqty + 1;
				G->ad_as_ammoqty = G->ad_as_ammoqty + 1.0f;
				// ad_rockqty[ad_AC_AMMOQTY] = ad_rockqty[ad_AC_AMMOQTY] + ad_entlist.aflag;
				G->ad_rockqty[0] = G->ad_rockqty[0] + E (ad_entlist)->aflag;
				// if (ad_entlist.spawnflags & ad_A_LARGE) ad_rockqty[ad_AC_LARGEBOX] = ad_rockqty[ad_AC_LARGEBOX] + 1;
				if ((float)((int)E (ad_entlist)->spawnflags & (int)G->TRUE_) != 0.0f)
				{
					G->ad_rockqty[2] = G->ad_rockqty[2] + 1.0f;
					// else ad_rockqty[ad_AC_SMALLBOX] = ad_rockqty[ad_AC_SMALLBOX] + 1;
				}
				else
				{
					G->ad_rockqty[1] = G->ad_rockqty[1] + 1.0f;
					// if (ad_entlist.spawnflags & ad_ITEM_RESPAWN || ad_entlist.use == ad_SUB_regen)
				}
				t0 = (float)((int)E (ad_entlist)->spawnflags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_);
				t1 = t0 != 0.0f;
				if (!QI (t1))
				{
					t1 = E (ad_entlist)->use == G->ad_SUB_regen;
				}
				if (t0 || t1)
				{
					// ad_rockqty[ad_AC_RESPAWN] = ad_rockqty[ad_AC_RESPAWN] + ad_entlist.aflag;
					G->ad_rockqty[3] = G->ad_rockqty[3] + E (ad_entlist)->aflag;
				}
				// if (ad_as_ammoqty <= ad_MAX_AMMODISP) {
				if (G->ad_as_ammoqty <= G->GH_HOLD_SPEED_)
				{
					// ad_zerofill_number(self.owner, ad_as_ammoqty, "0", "0", "", "", "");
					qc::ad_zerofill_number (self->owner, G->ad_as_ammoqty, qstr::n0, qstr::n0, qstr::empty, qstr::empty, qstr::empty);
					// sprint(self.owner, " ROCKT ");
					qc::sprint (self->owner, qstr::rockt);
					// ad_zerofill_number(self.owner, ad_entlist.aflag, "0", " ", "", "", "");
					qc::ad_zerofill_number (self->owner,
					                        E (ad_entlist)->aflag,
					                        qstr::n0,
					                        qstr::space,
					                        qstr::empty,
					                        qstr::empty,
					                        qstr::empty);
					// if (ad_entlist.spawnflags & ad_A_LARGE) sprint(self.owner, " Y");
					if ((float)((int)E (ad_entlist)->spawnflags & (int)G->TRUE_) != 0.0f)
					{
						qc::sprint (self->owner, qstr::y);
						// else sprint(self.owner, " -");
					}
					else
					{
						qc::sprint (self->owner, qstr::space_dash);
						// if (ad_entlist.ad_frame_box != 0) sprint(self.owner, " Y");
					}
					if (E (ad_entlist)->ad_frame_box != 0.0f)
					{
						qc::sprint (self->owner, qstr::y);
						// else sprint(self.owner, " -");
					}
					else
					{
						qc::sprint (self->owner, qstr::space_dash);
						// if (ad_entlist.spawnflags & ad_ITEM_RESPAWN) sprint(self.owner, " Y ");
					}
					if ((float)((int)E (ad_entlist)->spawnflags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_) != 0.0f)
					{
						qc::sprint (self->owner, qstr::y_2);
						// else sprint(self.owner, " - ");
					}
					else
					{
						qc::sprint (self->owner, qstr::space_dash_space);
						// sprint(self.owner, ad_entlist.netname);
					}
					qc::sprint (self->owner, E (ad_entlist)->netname);
					// sprint(self.owner, "\n");
					qc::sprint (self->owner, qstr::nl_4);
				}
				// else if (ad_entlist.ad_classtype == ad_CT_AMMOCELLS) {
			}
			else if (E (ad_entlist)->ad_classtype == G->ad_CT_AMMOCELLS)
			{
				// ad_as_ammoqty = ad_as_ammoqty + 1;
				G->ad_as_ammoqty = G->ad_as_ammoqty + 1.0f;
				// ad_cellqty[ad_AC_AMMOQTY] = ad_cellqty[ad_AC_AMMOQTY] + ad_entlist.aflag;
				G->ad_cellqty[0] = G->ad_cellqty[0] + E (ad_entlist)->aflag;
				// if (ad_entlist.spawnflags & ad_A_LARGE) ad_cellqty[ad_AC_LARGEBOX] = ad_cellqty[ad_AC_LARGEBOX] + 1;
				if ((float)((int)E (ad_entlist)->spawnflags & (int)G->TRUE_) != 0.0f)
				{
					G->ad_cellqty[2] = G->ad_cellqty[2] + 1.0f;
					// else ad_cellqty[ad_AC_SMALLBOX] = ad_cellqty[ad_AC_SMALLBOX] + 1;
				}
				else
				{
					G->ad_cellqty[1] = G->ad_cellqty[1] + 1.0f;
					// if (ad_entlist.spawnflags & ad_ITEM_RESPAWN || ad_entlist.use == ad_SUB_regen)
				}
				t0 = (float)((int)E (ad_entlist)->spawnflags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_);
				t1 = t0 != 0.0f;
				if (!QI (t1))
				{
					t1 = E (ad_entlist)->use == G->ad_SUB_regen;
				}
				if (t0 || t1)
				{
					// ad_cellqty[ad_AC_RESPAWN] = ad_cellqty[ad_AC_RESPAWN] + ad_entlist.aflag;
					G->ad_cellqty[3] = G->ad_cellqty[3] + E (ad_entlist)->aflag;
				}
				// if (ad_as_ammoqty <= ad_MAX_AMMODISP) {
				if (G->ad_as_ammoqty <= G->GH_HOLD_SPEED_)
				{
					// ad_zerofill_number(self.owner, ad_as_ammoqty, "0", "0", "", "", "");
					qc::ad_zerofill_number (self->owner, G->ad_as_ammoqty, qstr::n0, qstr::n0, qstr::empty, qstr::empty, qstr::empty);
					// sprint(self.owner, " CELL  ");
					qc::sprint (self->owner, qstr::cell);
					// ad_zerofill_number(self.owner, ad_entlist.aflag, "0", " ", "", "", "");
					qc::ad_zerofill_number (self->owner,
					                        E (ad_entlist)->aflag,
					                        qstr::n0,
					                        qstr::space,
					                        qstr::empty,
					                        qstr::empty,
					                        qstr::empty);
					// if (ad_entlist.spawnflags & ad_A_LARGE) sprint(self.owner, " Y");
					if ((float)((int)E (ad_entlist)->spawnflags & (int)G->TRUE_) != 0.0f)
					{
						qc::sprint (self->owner, qstr::y);
						// else sprint(self.owner, " -");
					}
					else
					{
						qc::sprint (self->owner, qstr::space_dash);
						// if (ad_entlist.ad_frame_box != 0) sprint(self.owner, " Y");
					}
					if (E (ad_entlist)->ad_frame_box != 0.0f)
					{
						qc::sprint (self->owner, qstr::y);
						// else sprint(self.owner, " -");
					}
					else
					{
						qc::sprint (self->owner, qstr::space_dash);
						// if (ad_entlist.spawnflags & ad_ITEM_RESPAWN) sprint(self.owner, " Y ");
					}
					if ((float)((int)E (ad_entlist)->spawnflags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_) != 0.0f)
					{
						qc::sprint (self->owner, qstr::y_2);
						// else sprint(self.owner, " - ");
					}
					else
					{
						qc::sprint (self->owner, qstr::space_dash_space);
						// sprint(self.owner, ad_entlist.netname);
					}
					qc::sprint (self->owner, E (ad_entlist)->netname);
					// sprint(self.owner, "\n");
					qc::sprint (self->owner, qstr::nl_4);
				}
				// else if (ad_entlist.ad_classtype == ad_CT_AMMOITEMPACK && ad_entlist.count == 0) {
			}
			else
			{
				t0 = E (ad_entlist)->ad_classtype == G->ad_CT_AMMOITEMPACK;
				if (QI (t0))
				{
					t1 = E (ad_entlist)->count == 0.0f;
				}
				if (t0 && t1)
				{
					// ad_mixedval = 0;
					ad_mixedval = 0.0f;
					// if (ad_entlist.ammo_shells > 0) ad_mixedval = ad_mixedval + 1;
					if (E (ad_entlist)->ammo_shells > 0.0f)
					{
						ad_mixedval = ad_mixedval + 1.0f;
					}
					// if (ad_entlist.ammo_nails > 0) ad_mixedval = ad_mixedval + 1;
					if (E (ad_entlist)->ammo_nails > 0.0f)
					{
						ad_mixedval = ad_mixedval + 1.0f;
					}
					// if (ad_entlist.ammo_rockets > 0) ad_mixedval = ad_mixedval + 1;
					if (E (ad_entlist)->ammo_rockets > 0.0f)
					{
						ad_mixedval = ad_mixedval + 1.0f;
					}
					// if (ad_entlist.ammo_cells > 0) ad_mixedval = ad_mixedval + 1;
					if (E (ad_entlist)->ammo_cells > 0.0f)
					{
						ad_mixedval = ad_mixedval + 1.0f;
					}
					// if (ad_mixedval > 0) {
					if (ad_mixedval > 0.0f)
					{
						// ad_as_ammoqty = ad_as_ammoqty + 1;
						G->ad_as_ammoqty = G->ad_as_ammoqty + 1.0f;
						// ad_as_backammo = ad_TRUE;
						G->ad_as_backammo = G->TRUE_;
						// ad_shellqty[ad_AC_BACKPACK]= ad_shellqty[ad_AC_BACKPACK]+ ad_entlist.ammo_shells;
						G->ad_shellqty[4] = G->ad_shellqty[4] + E (ad_entlist)->ammo_shells;
						// ad_nailqty[ad_AC_BACKPACK] = ad_nailqty[ad_AC_BACKPACK] + ad_entlist.ammo_nails;
						G->ad_nailqty[4] = G->ad_nailqty[4] + E (ad_entlist)->ammo_nails;
						// ad_rockqty[ad_AC_BACKPACK] = ad_rockqty[ad_AC_BACKPACK] + ad_entlist.ammo_rockets;
						G->ad_rockqty[4] = G->ad_rockqty[4] + E (ad_entlist)->ammo_rockets;
						// ad_cellqty[ad_AC_BACKPACK] = ad_cellqty[ad_AC_BACKPACK] + ad_entlist.ammo_cells;
						G->ad_cellqty[4] = G->ad_cellqty[4] + E (ad_entlist)->ammo_cells;
						// if (ad_as_ammoqty <= ad_MAX_AMMODISP) {
						if (G->ad_as_ammoqty <= G->GH_HOLD_SPEED_)
						{
							// ad_zerofill_number(self.owner, ad_as_ammoqty, "0", "0", "", "", "");
							qc::ad_zerofill_number (self->owner,
							                        G->ad_as_ammoqty,
							                        qstr::n0,
							                        qstr::n0,
							                        qstr::empty,
							                        qstr::empty,
							                        qstr::empty);
							// sprint(self.owner, " BACKP S=");
							qc::sprint (self->owner, qstr::backp_s);
							// ad_zerofill_number(self.owner, ad_entlist.ammo_shells, "0", "0", "", "", "");
							qc::ad_zerofill_number (self->owner,
							                        E (ad_entlist)->ammo_shells,
							                        qstr::n0,
							                        qstr::n0,
							                        qstr::empty,
							                        qstr::empty,
							                        qstr::empty);
							// sprint(self.owner, " N=");
							qc::sprint (self->owner, qstr::n);
							// ad_zerofill_number(self.owner, ad_entlist.ammo_nails, "0", "0", "", "", "");
							qc::ad_zerofill_number (self->owner,
							                        E (ad_entlist)->ammo_nails,
							                        qstr::n0,
							                        qstr::n0,
							                        qstr::empty,
							                        qstr::empty,
							                        qstr::empty);
							// sprint(self.owner, " R=");
							qc::sprint (self->owner, qstr::r);
							// ad_zerofill_number(self.owner, ad_entlist.ammo_rockets, "0", "0", "", "", "");
							qc::ad_zerofill_number (self->owner,
							                        E (ad_entlist)->ammo_rockets,
							                        qstr::n0,
							                        qstr::n0,
							                        qstr::empty,
							                        qstr::empty,
							                        qstr::empty);
							// sprint(self.owner, " C=");
							qc::sprint (self->owner, qstr::c);
							// ad_zerofill_number(self.owner, ad_entlist.ammo_cells, "0", "0", "", "", "");
							qc::ad_zerofill_number (self->owner,
							                        E (ad_entlist)->ammo_cells,
							                        qstr::n0,
							                        qstr::n0,
							                        qstr::empty,
							                        qstr::empty,
							                        qstr::empty);
							// sprint(self.owner, "\n");
							qc::sprint (self->owner, qstr::nl_4);
						}
						// ad_entlist = nextent(ad_entlist);
					}
				}
			}
		}
		ad_entlist = bi::nextent (Ent (ad_entlist)).ofs ();
	}
	// }
	// if (ad_as_ammoqty == 0) {
	if (G->ad_as_ammoqty == 0.0f)
	{
		// sprint(self.owner, "--------------------------------------\n");
		qc::sprint (self->owner, qstr::nl_2);
		// sprint(self.owner, "\b[ERROR]\b No Ammo ITEMS found!\n");
		qc::sprint (self->owner, qstr::no_ammo_items_found_nl);
		// sprint(self.owner, " * Cannot create Ammo & Monster Stats!\n\n");
		qc::sprint (self->owner, qstr::cannot_create_ammo_monster_stats_nl);
		// ad_ammocontrol.state = ad_AC_PHASE0;
		G->ad_ammocontrol.set (&qfields::state, 0.0f);
		// return;
		return;
	}
	// if (ad_as_ammoqty > ad_MAX_AMMODISP) {
	if (G->ad_as_ammoqty > G->GH_HOLD_SPEED_)
	{
		// sprint(self.owner, " * Found ("); sprint(self.owner, ftos(ad_as_ammoqty));
		qc::sprint (self->owner, qstr::found);
		qc::sprint (self->owner, Str (QI (bi::ftos (G->ad_as_ammoqty).bits ())));
		// sprint(self.owner, ") showing ("); sprint(self.owner, ftos(ad_MAX_AMMODISP));
		qc::sprint (self->owner, qstr::showing);
		qc::sprint (self->owner, Str (QI (bi::ftos (G->GH_HOLD_SPEED_).bits ())));
		// sprint(self.owner, ") only\n");
		qc::sprint (self->owner, qstr::only_nl_2);
	}
	// ad_ammocontrol.state = ad_AC_PHASE3;
	G->ad_ammocontrol.set (&qfields::state, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// ad_ammocontrol.think = ad_ammostats_phase3;
	G->ad_ammocontrol.set (&qfields::think, G->ad_ammostats_phase3);
	// ad_ammocontrol.nextthink = time + 0.1;
	G->ad_ammocontrol.set (&qfields::nextthink, G->time + 0.100000001f);
	// };
}

// ad/ad_client_advinfo.qc:452
void ad_ammostats_monsummary (Ent ad_targ)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ammostats_monsummary);
	// sprint(ad_targ,   "======================================\n");
	qc::sprint (ad_targ, qstr::nl_6);
	// sprint(ad_targ, "\bMonstrs Qty NoC Dly +NM +CO Zomb    HP\b\n");
	qc::sprint (ad_targ, qstr::nl_7);
	// sprint(ad_targ, "Total   ");
	qc::sprint (ad_targ, qstr::total);
	// ad_zerofill_number(ad_targ, ad_as_monqty, " ", " ", "", "", "");
	qc::ad_zerofill_number (ad_targ, G->ad_as_monqty, qstr::space, qstr::space, qstr::empty, qstr::empty, qstr::empty);
	// sprint(ad_targ, " ");
	qc::sprint (ad_targ, qstr::space);
	// ad_zerofill_number(ad_targ, ad_as_monnocount, " ", " ", "", "", "");
	qc::ad_zerofill_number (ad_targ, G->ad_as_monnocount, qstr::space, qstr::space, qstr::empty, qstr::empty, qstr::empty);
	// sprint(ad_targ, " ");
	qc::sprint (ad_targ, qstr::space);
	// ad_zerofill_number(ad_targ, ad_as_mondelay, " ", " ", "", "", "");
	qc::ad_zerofill_number (ad_targ, G->ad_as_mondelay, qstr::space, qstr::space, qstr::empty, qstr::empty, qstr::empty);
	// sprint(ad_targ, " ");
	qc::sprint (ad_targ, qstr::space);
	// ad_zerofill_number(ad_targ, ad_as_nightonly, " ", " ", "", "", "");
	qc::ad_zerofill_number (ad_targ, G->ad_as_nightonly, qstr::space, qstr::space, qstr::empty, qstr::empty, qstr::empty);
	// sprint(ad_targ, " ");
	qc::sprint (ad_targ, qstr::space);
	// ad_zerofill_number(ad_targ, ad_as_cooponly, " ", " ", "", "", "");
	qc::ad_zerofill_number (ad_targ, G->ad_as_cooponly, qstr::space, qstr::space, qstr::empty, qstr::empty, qstr::empty);
	// sprint(ad_targ, " ");
	qc::sprint (ad_targ, qstr::space);
	// ad_zerofill_number(ad_targ, ad_as_monzombie, " ", " ", "", "", "");
	qc::ad_zerofill_number (ad_targ, G->ad_as_monzombie, qstr::space, qstr::space, qstr::empty, qstr::empty, qstr::empty);
	// sprint(ad_targ, " ");
	qc::sprint (ad_targ, qstr::space);
	// ad_zerofill_number(ad_targ, ad_as_finalmonhp, "0", "0", " ", " ", " ");
	qc::ad_zerofill_number (ad_targ, G->ad_as_finalmonhp, qstr::n0, qstr::n0, qstr::space, qstr::space, qstr::space);
	// sprint(ad_targ, "\n");
	qc::sprint (ad_targ, qstr::nl_4);
	// };
}

// ad/ad_client_advinfo.qc:479
void ad_ammostats_artsummary (Ent ad_targ)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ammostats_artsummary);
	float ad_artqty;
	// sprint(ad_targ,   "--------------------------------------\n");
	qc::sprint (ad_targ, qstr::nl_2);
	// sprint(ad_targ, "\bArtifact Suit  Pent  InvR  Quad  Total\b\n");
	qc::sprint (ad_targ, qstr::nl_8);
	// ad_artqty = ad_as_artsuit + ad_as_artpent + ad_as_artinv + ad_as_artquad;
	ad_artqty = ((G->ad_as_artsuit + G->ad_as_artpent) + G->ad_as_artinv) + G->ad_as_artquad;
	// sprint(ad_targ, "Totals   ");
	qc::sprint (ad_targ, qstr::totals);
	// ad_zerofill_number(ad_targ, ad_as_artsuit, " ", " ", " ", "", "");
	qc::ad_zerofill_number (ad_targ, G->ad_as_artsuit, qstr::space, qstr::space, qstr::space, qstr::empty, qstr::empty);
	// sprint(ad_targ, "  ");
	qc::sprint (ad_targ, qstr::space_space);
	// ad_zerofill_number(ad_targ, ad_as_artpent, " ", " ", " ", "", "");
	qc::ad_zerofill_number (ad_targ, G->ad_as_artpent, qstr::space, qstr::space, qstr::space, qstr::empty, qstr::empty);
	// sprint(ad_targ, "  ");
	qc::sprint (ad_targ, qstr::space_space);
	// ad_zerofill_number(ad_targ, ad_as_artinv, " ", " ", " ", "", "");
	qc::ad_zerofill_number (ad_targ, G->ad_as_artinv, qstr::space, qstr::space, qstr::space, qstr::empty, qstr::empty);
	// sprint(ad_targ, "  ");
	qc::sprint (ad_targ, qstr::space_space);
	// ad_zerofill_number(ad_targ, ad_as_artquad, " ", " ", " ", "", "");
	qc::ad_zerofill_number (ad_targ, G->ad_as_artquad, qstr::space, qstr::space, qstr::space, qstr::empty, qstr::empty);
	// sprint(ad_targ, "   ");
	qc::sprint (ad_targ, qstr::space_space_space);
	// ad_zerofill_number(ad_targ, ad_artqty, " ", " ", " ", "", "");
	qc::ad_zerofill_number (ad_targ, ad_artqty, qstr::space, qstr::space, qstr::space, qstr::empty, qstr::empty);
	// sprint(ad_targ, "\n");
	qc::sprint (ad_targ, qstr::nl_4);
	// };
}

// ad/ad_client_advinfo.qc:504
void ad_ammostats_phase3 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ammostats_phase3);
	float t0, t1;
	int ad_entlist;
	// ad_as_monqty = ad_as_monlist = ad_as_finalmonhp = ad_as_zombiehp = 0;
	G->ad_as_zombiehp = 0.0f;
	G->ad_as_finalmonhp = 0.0f;
	G->ad_as_monlist = 0.0f;
	G->ad_as_monqty = 0.0f;
	// ad_as_nightonly = ad_as_cooponly = 0;
	G->ad_as_cooponly = 0.0f;
	G->ad_as_nightonly = 0.0f;
	// ad_as_monzombie = ad_as_mondelay = ad_as_monnocount = 0;
	G->ad_as_monnocount = 0.0f;
	G->ad_as_mondelay = 0.0f;
	G->ad_as_monzombie = 0.0f;
	// ad_entlist = nextent(world);
	ad_entlist = bi::nextent (G->world).ofs ();
	// while (ad_entlist) {
	for (;;)
	{
		frame.loop ();
		if (!ad_entlist)
			break;
		// if (ad_entlist.flags & ad_FL_MONSTER) {
		if ((float)((int)E (ad_entlist)->flags & (int)G->FL_MONSTER_) != 0.0f)
		{
			// if (ad_entlist.ad_nightmare == ad_TRUE)
			if (E (ad_entlist)->ad_nightmare == G->TRUE_)
			{
				// ad_as_nightonly = ad_as_nightonly + 1;
				G->ad_as_nightonly = G->ad_as_nightonly + 1.0f;
			}
			// if (ad_entlist.ad_cooponly == ad_TRUE)
			if (E (ad_entlist)->ad_cooponly == G->TRUE_)
			{
				// ad_as_cooponly = ad_as_cooponly + 1;
				G->ad_as_cooponly = G->ad_as_cooponly + 1.0f;
			}
			// if (ad_entlist.ad_nightmare && ad_skill != ad_SKILL_NIGHTMARE) {
			t0 = E (ad_entlist)->ad_nightmare;
			if (t0 && (G->ad_skill != G->QVR_HS_LEFT_SHOULDER_HOLSTER_))
			{
				// else if (ad_entlist.ad_cooponly && coop == ad_FALSE) {
			}
			else
			{
				t0 = E (ad_entlist)->ad_cooponly;
				t1 = G->coop == G->cVR_OffHand;
				if (t0 && t1)
				{
					// else {
					// ad_as_monqty = ad_as_monqty + 1;
				}
				else
				{
					G->ad_as_monqty = G->ad_as_monqty + 1.0f;
					// ad_shellqty[ad_AC_MONSTER]= ad_shellqty[ad_AC_MONSTER]+ ad_entlist.ammo_shells;
					G->ad_shellqty[6] = G->ad_shellqty[6] + E (ad_entlist)->ammo_shells;
					// ad_nailqty[ad_AC_MONSTER] = ad_nailqty[ad_AC_MONSTER] + ad_entlist.ammo_nails;
					G->ad_nailqty[6] = G->ad_nailqty[6] + E (ad_entlist)->ammo_nails;
					// ad_rockqty[ad_AC_MONSTER] = ad_rockqty[ad_AC_MONSTER] + ad_entlist.ammo_rockets;
					G->ad_rockqty[6] = G->ad_rockqty[6] + E (ad_entlist)->ammo_rockets;
					// ad_cellqty[ad_AC_MONSTER] = ad_cellqty[ad_AC_MONSTER] + ad_entlist.ammo_cells;
					G->ad_cellqty[6] = G->ad_cellqty[6] + E (ad_entlist)->ammo_cells;
					// if (ad_entlist.ad_classgroup == ad_CG_ZOMBIE) {
					if (E (ad_entlist)->ad_classgroup == G->ad_CG_ZOMBIE)
					{
						// if (!(ad_entlist.spawnflags & ad_MON_CRUCIFIED)) {
						if (!QI ((float)((int)E (ad_entlist)->spawnflags & (int)G->VR_ATT_DAGGER_)))
						{
							// ad_as_monzombie = ad_as_monzombie + 1;
							G->ad_as_monzombie = G->ad_as_monzombie + 1.0f;
							// ad_as_zombiehp = ad_as_zombiehp + ad_entlist.max_health;
							G->ad_as_zombiehp = G->ad_as_zombiehp + E (ad_entlist)->max_health;
						}
						// if (ad_entlist.spawnflags & ad_MON_SPAWN_DELAY)
					}
					if ((float)((int)E (ad_entlist)->spawnflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_) != 0.0f)
					{
						// ad_as_mondelay = ad_as_mondelay + 1;
						G->ad_as_mondelay = G->ad_as_mondelay + 1.0f;
					}
					// if (ad_entlist.ad_nomonstercount > 0 || ad_entlist.ad_delaymonstercount > 0)
					t0 = E (ad_entlist)->ad_nomonstercount > 0.0f;
					if (!QI (t0))
					{
						t1 = E (ad_entlist)->ad_delaymonstercount > 0.0f;
					}
					if (t0 || t1)
					{
						// ad_as_monnocount = ad_as_monnocount + 1;
						G->ad_as_monnocount = G->ad_as_monnocount + 1.0f;
					}
					// if (ad_entlist.max_health > 0 && !ad_entlist.ad_bossflag) {
					t0 = E (ad_entlist)->max_health > 0.0f;
					if (QI (t0))
					{
						t1 = !E (ad_entlist)->ad_bossflag;
					}
					if (t0 && t1)
					{
						// if (ad_entlist.ad_reset_health > 0)
						if (E (ad_entlist)->ad_reset_health > 0.0f)
						{
							// ad_as_finalmonhp = ad_as_finalmonhp + ad_entlist.ad_reset_health;
							G->ad_as_finalmonhp = G->ad_as_finalmonhp + E (ad_entlist)->ad_reset_health;
							// else if (ad_entlist.max_health < 9999) {
						}
						else if (E (ad_entlist)->max_health < 9999.0f)
						{
							// ad_as_finalmonhp = ad_as_finalmonhp + ad_entlist.max_health;
							G->ad_as_finalmonhp = G->ad_as_finalmonhp + E (ad_entlist)->max_health;
						}
						// ad_entlist = nextent(ad_entlist);
					}
				}
			}
		}
		ad_entlist = bi::nextent (Ent (ad_entlist)).ofs ();
	}
	// }
	// if (ad_as_monqty == 0) {
	if (G->ad_as_monqty == 0.0f)
	{
		// sprint(self.owner, "--------------------------------------\n");
		qc::sprint (self->owner, qstr::nl_2);
		// sprint(self.owner, "\b[ERROR]\b Missing any MONSTERS!\n");
		qc::sprint (self->owner, qstr::missing_any_monsters_nl);
		// sprint(self.owner, " * Cannot create Ammo & Monster Stats!\n\n");
		qc::sprint (self->owner, qstr::cannot_create_ammo_monster_stats_nl);
		// ad_ammocontrol.state = ad_AC_PHASE0;
		G->ad_ammocontrol.set (&qfields::state, 0.0f);
		// return;
		return;
	}
	// ad_ammostats_monsummary(self.owner);
	qc::ad_ammostats_monsummary (self->owner);
	// ad_ammostats_artsummary(self.owner);
	qc::ad_ammostats_artsummary (self->owner);
	// ad_ammocontrol.state = ad_AC_PHASE4;
	G->ad_ammocontrol.set (&qfields::state, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// ad_ammocontrol.think = ad_ammostats_phase4;
	G->ad_ammocontrol.set (&qfields::think, G->ad_ammostats_phase4);
	// ad_ammocontrol.nextthink = time + 0.1;
	G->ad_ammocontrol.set (&qfields::nextthink, G->time + 0.100000001f);
	// };
}

// ad/ad_client_advinfo.qc:597
void ad_ammostats_phase4 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ammostats_phase4);
	float t0, t1;
	int ad_entlist;
	// ad_as_armgrnqty = ad_as_armyelqty = ad_as_armredqty = ad_as_armhpqty = 0;
	G->ad_as_armhpqty = 0.0f;
	G->ad_as_armredqty = 0.0f;
	G->ad_as_armyelqty = 0.0f;
	G->ad_as_armgrnqty = 0.0f;
	// ad_as_hp15qty = ad_as_hp25qty = ad_as_hp100qty = ad_as_hpqty = ad_as_hpsec = 0;
	G->ad_as_hpsec = 0.0f;
	G->ad_as_hpqty = 0.0f;
	G->ad_as_hp100qty = 0.0f;
	G->ad_as_hp25qty = 0.0f;
	G->ad_as_hp15qty = 0.0f;
	// ad_as_backgrnqty = ad_as_backyelqty = ad_as_backredqty = 0;
	G->ad_as_backredqty = 0.0f;
	G->ad_as_backyelqty = 0.0f;
	G->ad_as_backgrnqty = 0.0f;
	// ad_as_backarmqty = ad_as_backarmsec = ad_as_hpfinal = 0;
	G->ad_as_hpfinal = 0.0f;
	G->ad_as_backarmsec = 0.0f;
	G->ad_as_backarmqty = 0.0f;
	// ad_entlist = nextent(world);
	ad_entlist = bi::nextent (G->world).ofs ();
	// while (ad_entlist) {
	for (;;)
	{
		frame.loop ();
		if (!ad_entlist)
			break;
		// if (ad_entlist.flags & ad_FL_ITEM && ad_entlist.ad_classgroup == ad_CG_HEALTH) {
		t0 = (float)((int)E (ad_entlist)->flags & (int)G->QVR_VRBITS0_MAINHAND_RELOADING_);
		t1 = t0 != 0.0f;
		if (QI (t1))
		{
			t1 = E (ad_entlist)->ad_classgroup == G->VR_SHOVE_MINSPEED_;
		}
		if (t0 && t1)
		{
			// ad_as_hpqty = ad_as_hpqty + ad_entlist.healamount;
			G->ad_as_hpqty = G->ad_as_hpqty + E (ad_entlist)->healamount;
			// if (ad_entlist.ad_classtype == ad_CT_HEALROT)
			if (E (ad_entlist)->ad_classtype == G->ad_CT_HEALROT)
			{
				// ad_as_hp15qty = ad_as_hp15qty + 1;
				G->ad_as_hp15qty = G->ad_as_hp15qty + 1.0f;
				// else if (ad_entlist.ad_classtype == ad_CT_HEALNORM)
			}
			else if (E (ad_entlist)->ad_classtype == G->ad_CT_HEALNORM)
			{
				// ad_as_hp25qty = ad_as_hp25qty + 1;
				G->ad_as_hp25qty = G->ad_as_hp25qty + 1.0f;
				// else if (ad_entlist.ad_classtype == ad_CT_HEALMEGA)
			}
			else if (E (ad_entlist)->ad_classtype == G->ad_CT_HEALMEGA)
			{
				// ad_as_hp100qty = ad_as_hp100qty + 1;
				G->ad_as_hp100qty = G->ad_as_hp100qty + 1.0f;
			}
			// if (ad_entlist.flags & ad_FL_ITEM && ad_entlist.ad_classgroup == ad_CG_ARMOR) {
		}
		t0 = (float)((int)E (ad_entlist)->flags & (int)G->QVR_VRBITS0_MAINHAND_RELOADING_);
		t1 = t0 != 0.0f;
		if (QI (t1))
		{
			t1 = E (ad_entlist)->ad_classgroup == G->ad_CG_ARMOR;
		}
		if (t0 && t1)
		{
			// ad_as_armhpqty = ad_as_armhpqty + ad_entlist.armorvalue;
			G->ad_as_armhpqty = G->ad_as_armhpqty + E (ad_entlist)->armorvalue;
			// if (ad_entlist.ad_classtype == ad_CT_ARMOR1)
			if (E (ad_entlist)->ad_classtype == G->ad_CT_ARMOR1)
			{
				// ad_as_armgrnqty = ad_as_armgrnqty + 1;
				G->ad_as_armgrnqty = G->ad_as_armgrnqty + 1.0f;
				// else if (ad_entlist.ad_classtype == ad_CT_ARMOR2)
			}
			else if (E (ad_entlist)->ad_classtype == G->ad_CT_ARMOR2)
			{
				// ad_as_armyelqty = ad_as_armyelqty + 1;
				G->ad_as_armyelqty = G->ad_as_armyelqty + 1.0f;
				// else if (ad_entlist.ad_classtype == ad_CT_ARMORINV)
			}
			else if (E (ad_entlist)->ad_classtype == G->ad_CT_ARMORINV)
			{
				// ad_as_armredqty = ad_as_armredqty + 1;
				G->ad_as_armredqty = G->ad_as_armredqty + 1.0f;
			}
			// if (ad_entlist.flags & ad_FL_ITEM && ad_entlist.ad_classtype == ad_CT_ARMORITEMPACK) {
		}
		t0 = (float)((int)E (ad_entlist)->flags & (int)G->QVR_VRBITS0_MAINHAND_RELOADING_);
		t1 = t0 != 0.0f;
		if (QI (t1))
		{
			t1 = E (ad_entlist)->ad_classtype == G->ad_CT_ARMORITEMPACK;
		}
		if (t0 && t1)
		{
			// if (ad_entlist.armorvalue > 0) {
			if (E (ad_entlist)->armorvalue > 0.0f)
			{
				// ad_as_backarmqty = ad_as_backarmqty + ad_entlist.armorvalue;
				G->ad_as_backarmqty = G->ad_as_backarmqty + E (ad_entlist)->armorvalue;
				// if (ad_entlist.armortype == ad_ARMOR_GRN_TYPE || ad_entlist.armortype == 0)
				t0 = E (ad_entlist)->armortype == G->VR_BLADE_FROM_CLUB_;
				if (!QI (t0))
				{
					t1 = E (ad_entlist)->armortype == 0.0f;
				}
				if (t0 || t1)
				{
					// ad_as_backgrnqty = ad_as_backgrnqty + 1;
					G->ad_as_backgrnqty = G->ad_as_backgrnqty + 1.0f;
					// else if (ad_entlist.armortype == ad_ARMOR_YEL_TYPE)
				}
				else if (E (ad_entlist)->armortype == G->VR_MELEE_POMMEL_SWORD_)
				{
					// ad_as_backyelqty = ad_as_backyelqty + 1;
					G->ad_as_backyelqty = G->ad_as_backyelqty + 1.0f;
					// else if (ad_entlist.armortype == ad_ARMOR_RED_TYPE)
				}
				else if (E (ad_entlist)->armortype == G->VR_MELEE_RELOAD_DOWN_)
				{
					// ad_as_backredqty = ad_as_backredqty + 1;
					G->ad_as_backredqty = G->ad_as_backredqty + 1.0f;
				}
				// if (ad_entlist.armortype != ad_ARMOR_YEL_TYPE && ad_entlist.armortype != ad_ARMOR_RED_TYPE)
				t0 = E (ad_entlist)->armortype != G->VR_MELEE_POMMEL_SWORD_;
				if (QI (t0))
				{
					t1 = E (ad_entlist)->armortype != G->VR_MELEE_RELOAD_DOWN_;
				}
				if (t0 && t1)
				{
					// ad_as_backarmsec = ad_as_backarmsec + ad_entlist.armorvalue;
					G->ad_as_backarmsec = G->ad_as_backarmsec + E (ad_entlist)->armorvalue;
				}
				// ad_entlist = nextent(ad_entlist);
			}
		}
		ad_entlist = bi::nextent (Ent (ad_entlist)).ofs ();
	}
	// }
	// ad_as_hpsec = (ad_as_hp15qty*ad_HEAL_ROT) + (ad_as_hp25qty*ad_HEAL_NORM);
	G->ad_as_hpsec = (G->ad_as_hp15qty * G->VR_GRAB_AMMO_POUCH_) + (G->ad_as_hp25qty * G->IID_ROCKETS_);
	// ad_as_hpsec = ad_as_hpsec + (ad_as_armgrnqty*ad_ARMOR_GRN_VALUE) + (ad_as_armyelqty*ad_ARMOR_YEL_VALUE);
	G->ad_as_hpsec = (G->ad_as_hpsec + (G->ad_as_armgrnqty * G->VR_SHOVE_MINSPEED_)) +
	                 (G->ad_as_armyelqty * G->MIN_CHARMER_DISTANCE_);
	// ad_as_hpfinal = ad_as_hpsec + ad_as_backarmsec;
	G->ad_as_hpfinal = G->ad_as_hpsec + G->ad_as_backarmsec;
	// sprint(self.owner,   "--------------------------------------\n");
	qc::sprint (self->owner, qstr::nl_2);
	// sprint(self.owner, "\bHEALTH  15 25 MH GA YA RA Total  -MHRA\b\n");
	qc::sprint (self->owner, qstr::nl_9);
	// sprint(self.owner, "Pickup  ");
	qc::sprint (self->owner, qstr::pickup);
	// ad_zerofill_number(self.owner, ad_as_hp15qty, " ", "", "", "", "");
	qc::ad_zerofill_number (self->owner, G->ad_as_hp15qty, qstr::space, qstr::empty, qstr::empty, qstr::empty, qstr::empty);
	// sprint(self.owner, " ");
	qc::sprint (self->owner, qstr::space);
	// ad_zerofill_number(self.owner, ad_as_hp25qty, " ", "", "", "", "");
	qc::ad_zerofill_number (self->owner, G->ad_as_hp25qty, qstr::space, qstr::empty, qstr::empty, qstr::empty, qstr::empty);
	// sprint(self.owner, " ");
	qc::sprint (self->owner, qstr::space);
	// ad_zerofill_number(self.owner, ad_as_hp100qty, " ", "", "", "", "");
	qc::ad_zerofill_number (self->owner, G->ad_as_hp100qty, qstr::space, qstr::empty, qstr::empty, qstr::empty, qstr::empty);
	// sprint(self.owner, " ");
	qc::sprint (self->owner, qstr::space);
	// ad_zerofill_number(self.owner, ad_as_armgrnqty, " ", "", "", "", "");
	qc::ad_zerofill_number (self->owner, G->ad_as_armgrnqty, qstr::space, qstr::empty, qstr::empty, qstr::empty, qstr::empty);
	// sprint(self.owner, " ");
	qc::sprint (self->owner, qstr::space);
	// ad_zerofill_number(self.owner, ad_as_armyelqty, " ", "", "", "", "");
	qc::ad_zerofill_number (self->owner, G->ad_as_armyelqty, qstr::space, qstr::empty, qstr::empty, qstr::empty, qstr::empty);
	// sprint(self.owner, " ");
	qc::sprint (self->owner, qstr::space);
	// ad_zerofill_number(self.owner, ad_as_armredqty, " ", "", "", "", "");
	qc::ad_zerofill_number (self->owner, G->ad_as_armredqty, qstr::space, qstr::empty, qstr::empty, qstr::empty, qstr::empty);
	// sprint(self.owner, " ");
	qc::sprint (self->owner, qstr::space);
	// ad_zerofill_number(self.owner, ad_as_hpqty+ad_as_armhpqty, "0", " ", " ", " ", "");
	qc::ad_zerofill_number (self->owner,
	                        G->ad_as_hpqty + G->ad_as_armhpqty,
	                        qstr::n0,
	                        qstr::space,
	                        qstr::space,
	                        qstr::space,
	                        qstr::empty);
	// sprint(self.owner, "  ");
	qc::sprint (self->owner, qstr::space_space);
	// ad_zerofill_number(self.owner, ad_as_hpsec, "0", " ", " ", " ", "");
	qc::ad_zerofill_number (self->owner, G->ad_as_hpsec, qstr::n0, qstr::space, qstr::space, qstr::space, qstr::empty);
	// sprint(self.owner, "\n");
	qc::sprint (self->owner, qstr::nl_4);
	// if (ad_as_backarmqty > 0) {
	if (G->ad_as_backarmqty > 0.0f)
	{
		// sprint(self.owner, "BackPck          ");
		qc::sprint (self->owner, qstr::backpck);
		// ad_zerofill_number(self.owner, ad_as_backgrnqty, " ", "", "", "", "");
		qc::ad_zerofill_number (self->owner, G->ad_as_backgrnqty, qstr::space, qstr::empty, qstr::empty, qstr::empty, qstr::empty);
		// sprint(self.owner, " ");
		qc::sprint (self->owner, qstr::space);
		// ad_zerofill_number(self.owner, ad_as_backyelqty, " ", "", "", "", "");
		qc::ad_zerofill_number (self->owner, G->ad_as_backyelqty, qstr::space, qstr::empty, qstr::empty, qstr::empty, qstr::empty);
		// sprint(self.owner, " ");
		qc::sprint (self->owner, qstr::space);
		// ad_zerofill_number(self.owner, ad_as_backredqty, " ", "", "", "", "");
		qc::ad_zerofill_number (self->owner, G->ad_as_backredqty, qstr::space, qstr::empty, qstr::empty, qstr::empty, qstr::empty);
		// sprint(self.owner, " ");
		qc::sprint (self->owner, qstr::space);
		// ad_zerofill_number(self.owner, ad_as_backarmqty, "0", " ", " ", " ", "");
		qc::ad_zerofill_number (self->owner, G->ad_as_backarmqty, qstr::n0, qstr::space, qstr::space, qstr::space, qstr::empty);
		// sprint(self.owner, "  ");
		qc::sprint (self->owner, qstr::space_space);
		// ad_zerofill_number(self.owner, ad_as_backarmsec, "0", " ", " ", " ", "");
		qc::ad_zerofill_number (self->owner, G->ad_as_backarmsec, qstr::n0, qstr::space, qstr::space, qstr::space, qstr::empty);
		// sprint(self.owner, "\n");
		qc::sprint (self->owner, qstr::nl_4);
	}
	// ad_ammocontrol.state = ad_AC_PHASE5;
	G->ad_ammocontrol.set (&qfields::state, G->AID_LAVA_NAILS_);
	// ad_ammocontrol.think = ad_ammostats_phase5;
	G->ad_ammocontrol.set (&qfields::think, G->ad_ammostats_phase5);
	// ad_ammocontrol.nextthink = time + 0.1;
	G->ad_ammocontrol.set (&qfields::nextthink, G->time + 0.100000001f);
	// };
}

// ad/ad_client_advinfo.qc:703
void ad_ammostats_phase5 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ammostats_phase5);
	float ad_subtwbm, ad_subtsml, ad_subtlrg, ad_totalrock, ad_hpmon_ammo_ratio, ad_hparm_hpmon_ratio, ad_nozombammo,
	    ad_nozombmonhp, ad_nobackammo, ad_shotgunstart, ad_nobackshell, ad_nobacknail, ad_nobackrock, ad_nobackcell;
	int t0;
	// sprint(self.owner,   "--------------------------------------\n");
	qc::sprint (self->owner, qstr::nl_2);
	// sprint(self.owner, "\bSource        Shell  Nail  Rock   Cell\b\n");
	qc::sprint (self->owner, qstr::nl_10);
	// if (self.owner.ammo_shells != 25) {
	if (E (self->owner)->ammo_shells != 25.0f)
	{
		// sprint(self.owner, "Player Inv     ");
		qc::sprint (self->owner, qstr::player_inv);
		// ad_zerofill_number(self.owner, self.owner.ammo_shells, " ", " ", " ", "", "");
		qc::ad_zerofill_number (self->owner,
		                        E (self->owner)->ammo_shells,
		                        qstr::space,
		                        qstr::space,
		                        qstr::space,
		                        qstr::empty,
		                        qstr::empty);
		// sprint(self.owner, "  "); ad_zerofill_number(self.owner, self.owner.ammo_nails, " ", " ", " ", "", "");
		qc::sprint (self->owner, qstr::space_space);
		qc::ad_zerofill_number (self->owner,
		                        E (self->owner)->ammo_nails,
		                        qstr::space,
		                        qstr::space,
		                        qstr::space,
		                        qstr::empty,
		                        qstr::empty);
		// sprint(self.owner, "  "); ad_zerofill_number(self.owner, self.owner.ammo_rockets, " ", " ", " ", "", "");
		qc::sprint (self->owner, qstr::space_space);
		qc::ad_zerofill_number (self->owner,
		                        E (self->owner)->ammo_rockets,
		                        qstr::space,
		                        qstr::space,
		                        qstr::space,
		                        qstr::empty,
		                        qstr::empty);
		// sprint(self.owner, "   "); ad_zerofill_number(self.owner, self.owner.ammo_cells, " ", " ", " ", "", "");
		qc::sprint (self->owner, qstr::space_space_space);
		qc::ad_zerofill_number (self->owner,
		                        E (self->owner)->ammo_cells,
		                        qstr::space,
		                        qstr::space,
		                        qstr::space,
		                        qstr::empty,
		                        qstr::empty);
		// sprint(self.owner, "\n");
		qc::sprint (self->owner, qstr::nl_4);
	}
	// sprint(self.owner, "Ammo Boxes     ");
	qc::sprint (self->owner, qstr::ammo_boxes);
	// ad_zerofill_number(self.owner, ad_shellqty[ad_AC_AMMOQTY], " ", " ", " ", "", "");
	qc::ad_zerofill_number (self->owner, G->ad_shellqty[0], qstr::space, qstr::space, qstr::space, qstr::empty, qstr::empty);
	// sprint(self.owner, "  "); ad_zerofill_number(self.owner, ad_nailqty[ad_AC_AMMOQTY], " ", " ", " ", "", "");
	qc::sprint (self->owner, qstr::space_space);
	qc::ad_zerofill_number (self->owner, G->ad_nailqty[0], qstr::space, qstr::space, qstr::space, qstr::empty, qstr::empty);
	// sprint(self.owner, "  "); ad_zerofill_number(self.owner, ad_rockqty[ad_AC_AMMOQTY], " ", " ", " ", "", "");
	qc::sprint (self->owner, qstr::space_space);
	qc::ad_zerofill_number (self->owner, G->ad_rockqty[0], qstr::space, qstr::space, qstr::space, qstr::empty, qstr::empty);
	// sprint(self.owner, "   "); ad_zerofill_number(self.owner, ad_cellqty[ad_AC_AMMOQTY], " ", " ", " ", "", "");
	qc::sprint (self->owner, qstr::space_space_space);
	qc::ad_zerofill_number (self->owner, G->ad_cellqty[0], qstr::space, qstr::space, qstr::space, qstr::empty, qstr::empty);
	// sprint(self.owner,"\n");
	qc::sprint (self->owner, qstr::nl_4);
	// ad_subtwbm = ad_shellqty[ad_AC_RESPAWN] + ad_nailqty[ad_AC_RESPAWN] + ad_rockqty[ad_AC_RESPAWN] + ad_cellqty[ad_AC_RESPAWN];
	ad_subtwbm = ((G->ad_shellqty[3] + G->ad_nailqty[3]) + G->ad_rockqty[3]) + G->ad_cellqty[3];
	// if (ad_subtwbm > 0) {
	if (ad_subtwbm > 0.0f)
	{
		// sprint(self.owner, "Respawn Ammo   ");
		qc::sprint (self->owner, qstr::respawn_ammo);
		// ad_zerofill_number(self.owner, ad_shellqty[ad_AC_RESPAWN], " ", " ", " ", "", "");
		qc::ad_zerofill_number (self->owner, G->ad_shellqty[3], qstr::space, qstr::space, qstr::space, qstr::empty, qstr::empty);
		// sprint(self.owner, "  "); ad_zerofill_number(self.owner, ad_nailqty[ad_AC_RESPAWN], " ", " ", " ", "", "");
		qc::sprint (self->owner, qstr::space_space);
		qc::ad_zerofill_number (self->owner, G->ad_nailqty[3], qstr::space, qstr::space, qstr::space, qstr::empty, qstr::empty);
		// sprint(self.owner, "  "); ad_zerofill_number(self.owner, ad_rockqty[ad_AC_RESPAWN], " ", " ", " ", "", "");
		qc::sprint (self->owner, qstr::space_space);
		qc::ad_zerofill_number (self->owner, G->ad_rockqty[3], qstr::space, qstr::space, qstr::space, qstr::empty, qstr::empty);
		// sprint(self.owner, "   "); ad_zerofill_number(self.owner, ad_cellqty[ad_AC_RESPAWN], " ", " ", " ", "", "");
		qc::sprint (self->owner, qstr::space_space_space);
		qc::ad_zerofill_number (self->owner, G->ad_cellqty[3], qstr::space, qstr::space, qstr::space, qstr::empty, qstr::empty);
		// sprint(self.owner,"\n");
		qc::sprint (self->owner, qstr::nl_4);
	}
	// sprint(self.owner, "Weapon Pickups ");
	qc::sprint (self->owner, qstr::weapon_pickups);
	// ad_zerofill_number(self.owner, ad_shellqty[ad_AC_WEAPON], " ", " ", " ", "", "");
	qc::ad_zerofill_number (self->owner, G->ad_shellqty[5], qstr::space, qstr::space, qstr::space, qstr::empty, qstr::empty);
	// sprint(self.owner, "  "); ad_zerofill_number(self.owner, ad_nailqty[ad_AC_WEAPON], " ", " ", " ", "", "");
	qc::sprint (self->owner, qstr::space_space);
	qc::ad_zerofill_number (self->owner, G->ad_nailqty[5], qstr::space, qstr::space, qstr::space, qstr::empty, qstr::empty);
	// sprint(self.owner, "  "); ad_zerofill_number(self.owner, ad_rockqty[ad_AC_WEAPON], " ", " ", " ", "", "");
	qc::sprint (self->owner, qstr::space_space);
	qc::ad_zerofill_number (self->owner, G->ad_rockqty[5], qstr::space, qstr::space, qstr::space, qstr::empty, qstr::empty);
	// sprint(self.owner, "   "); ad_zerofill_number(self.owner, ad_cellqty[ad_AC_WEAPON], " ", " ", " ", "", "");
	qc::sprint (self->owner, qstr::space_space_space);
	qc::ad_zerofill_number (self->owner, G->ad_cellqty[5], qstr::space, qstr::space, qstr::space, qstr::empty, qstr::empty);
	// sprint(self.owner,"\n");
	qc::sprint (self->owner, qstr::nl_4);
	// ad_subtwbm = world.ammo_shells + world.ammo_nails + world.ammo_rockets + world.ammo_cells;
	t0 = QI (E (G->world)->ammo_shells + E (G->world)->ammo_nails);
	t0 = QI (QF (t0) + E (G->world)->ammo_rockets);
	ad_subtwbm = QF (t0) + E (G->world)->ammo_cells;
	// if (ad_subtwbm > 0) {
	if (ad_subtwbm > 0.0f)
	{
		// sprint(self.owner, "Worldspawn     ");
		qc::sprint (self->owner, qstr::worldspawn);
		// ad_zerofill_number(self.owner, world.ammo_shells, " ", " ", " ", "", "");
		qc::ad_zerofill_number (self->owner, E (G->world)->ammo_shells, qstr::space, qstr::space, qstr::space, qstr::empty, qstr::empty);
		// sprint(self.owner, "  "); ad_zerofill_number(self.owner, world.ammo_nails, " ", " ", " ", "", "");
		qc::sprint (self->owner, qstr::space_space);
		qc::ad_zerofill_number (self->owner, E (G->world)->ammo_nails, qstr::space, qstr::space, qstr::space, qstr::empty, qstr::empty);
		// sprint(self.owner, "  "); ad_zerofill_number(self.owner, world.ammo_rockets, " ", " ", " ", "", "");
		qc::sprint (self->owner, qstr::space_space);
		qc::ad_zerofill_number (self->owner, E (G->world)->ammo_rockets, qstr::space, qstr::space, qstr::space, qstr::empty, qstr::empty);
		// sprint(self.owner, "   "); ad_zerofill_number(self.owner, world.ammo_cells, " ", " ", " ", "", "");
		qc::sprint (self->owner, qstr::space_space_space);
		qc::ad_zerofill_number (self->owner, E (G->world)->ammo_cells, qstr::space, qstr::space, qstr::space, qstr::empty, qstr::empty);
		// sprint(self.owner, "\n");
		qc::sprint (self->owner, qstr::nl_4);
	}
	// if (ad_as_backammo == ad_TRUE) {
	if (G->ad_as_backammo == G->TRUE_)
	{
		// sprint(self.owner, "Backpacks      ");
		qc::sprint (self->owner, qstr::backpacks);
		// ad_zerofill_number(self.owner, ad_shellqty[ad_AC_BACKPACK], " ", " ", " ", "", "");
		qc::ad_zerofill_number (self->owner, G->ad_shellqty[4], qstr::space, qstr::space, qstr::space, qstr::empty, qstr::empty);
		// sprint(self.owner, "  "); ad_zerofill_number(self.owner, ad_nailqty[ad_AC_BACKPACK], " ", " ", " ", "", "");
		qc::sprint (self->owner, qstr::space_space);
		qc::ad_zerofill_number (self->owner, G->ad_nailqty[4], qstr::space, qstr::space, qstr::space, qstr::empty, qstr::empty);
		// sprint(self.owner, "  "); ad_zerofill_number(self.owner, ad_rockqty[ad_AC_BACKPACK], " ", " ", " ", "", "");
		qc::sprint (self->owner, qstr::space_space);
		qc::ad_zerofill_number (self->owner, G->ad_rockqty[4], qstr::space, qstr::space, qstr::space, qstr::empty, qstr::empty);
		// sprint(self.owner, "   "); ad_zerofill_number(self.owner, ad_cellqty[ad_AC_BACKPACK], " ", " ", " ", "", "");
		qc::sprint (self->owner, qstr::space_space_space);
		qc::ad_zerofill_number (self->owner, G->ad_cellqty[4], qstr::space, qstr::space, qstr::space, qstr::empty, qstr::empty);
		// sprint(self.owner,"\n");
		qc::sprint (self->owner, qstr::nl_4);
	}
	// sprint(self.owner, "Monster Drops  ");
	qc::sprint (self->owner, qstr::monster_drops);
	// ad_zerofill_number(self.owner, ad_shellqty[ad_AC_MONSTER], " ", " ", " ", "", "");
	qc::ad_zerofill_number (self->owner, G->ad_shellqty[6], qstr::space, qstr::space, qstr::space, qstr::empty, qstr::empty);
	// sprint(self.owner, "  "); ad_zerofill_number(self.owner, ad_nailqty[ad_AC_MONSTER], " ", " ", " ", "", "");
	qc::sprint (self->owner, qstr::space_space);
	qc::ad_zerofill_number (self->owner, G->ad_nailqty[6], qstr::space, qstr::space, qstr::space, qstr::empty, qstr::empty);
	// sprint(self.owner, "  "); ad_zerofill_number(self.owner, ad_rockqty[ad_AC_MONSTER], " ", " ", " ", "", "");
	qc::sprint (self->owner, qstr::space_space);
	qc::ad_zerofill_number (self->owner, G->ad_rockqty[6], qstr::space, qstr::space, qstr::space, qstr::empty, qstr::empty);
	// sprint(self.owner, "   "); ad_zerofill_number(self.owner, ad_cellqty[ad_AC_MONSTER], " ", " ", " ", "", "");
	qc::sprint (self->owner, qstr::space_space_space);
	qc::ad_zerofill_number (self->owner, G->ad_cellqty[6], qstr::space, qstr::space, qstr::space, qstr::empty, qstr::empty);
	// sprint(self.owner,"\n");
	qc::sprint (self->owner, qstr::nl_4);
	// ad_totalrock = ad_rockqty[ad_AC_AMMOQTY] + ad_rockqty[ad_AC_BACKPACK] + ad_rockqty[ad_AC_WORLDSPN] + ad_rockqty[ad_AC_WEAPON] + ad_rockqty[ad_AC_MONSTER];
	ad_totalrock = (((G->ad_rockqty[0] + G->ad_rockqty[4]) + G->ad_rockqty[7]) + G->ad_rockqty[5]) + G->ad_rockqty[6];
	// if (ad_totalrock < ad_as_monzombie)
	if (ad_totalrock < G->ad_as_monzombie)
	{
		// sprint(self.owner, " * Rocket quantity less than zombies!\n");
		qc::sprint (self->owner, qstr::rocket_quantity_less_than_zombies_nl);
	}
	// sprint(self.owner,   "--------------------------------------\n");
	qc::sprint (self->owner, qstr::nl_2);
	// sprint(self.owner, "\bAmmo   Sml Lrg  Qty Wpn WBM Dmg  Total\b\n");
	qc::sprint (self->owner, qstr::nl_11);
	// ad_subtwbm = ad_shellqty[ad_AC_WORLDSPN] + ad_shellqty[ad_AC_BACKPACK] + ad_shellqty[ad_AC_MONSTER];
	ad_subtwbm = (G->ad_shellqty[7] + G->ad_shellqty[4]) + G->ad_shellqty[6];
	// ad_shellqty[ad_AC_AMMOFINAL] = ( ad_shellqty[ad_AC_AMMOQTY] + ad_shellqty[ad_AC_WEAPON] + ad_subtwbm ) * ad_DAMAGE_SHELL;
	G->ad_shellqty[9] = ((G->ad_shellqty[0] + G->ad_shellqty[5]) + ad_subtwbm) * G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
	// ad_as_finalammo = ad_shellqty[ad_AC_AMMOFINAL];
	G->ad_as_finalammo = G->ad_shellqty[9];
	// sprint(self.owner, "Shell  "); ad_zerofill_number(self.owner, ad_shellqty[ad_AC_SMALLBOX], " ", " ", "", "", "");
	qc::sprint (self->owner, qstr::shell_2);
	qc::ad_zerofill_number (self->owner, G->ad_shellqty[1], qstr::space, qstr::space, qstr::empty, qstr::empty, qstr::empty);
	// sprint(self.owner, " "); ad_zerofill_number(self.owner, ad_shellqty[ad_AC_LARGEBOX], " ", " ", "", "", "");
	qc::sprint (self->owner, qstr::space);
	qc::ad_zerofill_number (self->owner, G->ad_shellqty[2], qstr::space, qstr::space, qstr::empty, qstr::empty, qstr::empty);
	// sprint(self.owner, " "); ad_zerofill_number(self.owner, ad_shellqty[ad_AC_AMMOQTY], " ", " ", " ", "", "");
	qc::sprint (self->owner, qstr::space);
	qc::ad_zerofill_number (self->owner, G->ad_shellqty[0], qstr::space, qstr::space, qstr::space, qstr::empty, qstr::empty);
	// sprint(self.owner, " "); ad_zerofill_number(self.owner, ad_shellqty[ad_AC_WEAPON], " ", " ", "", "", "");
	qc::sprint (self->owner, qstr::space);
	qc::ad_zerofill_number (self->owner, G->ad_shellqty[5], qstr::space, qstr::space, qstr::empty, qstr::empty, qstr::empty);
	// sprint(self.owner, " "); ad_zerofill_number(self.owner, ad_subtwbm, " ", " ", "", "", "");
	qc::sprint (self->owner, qstr::space);
	qc::ad_zerofill_number (self->owner, ad_subtwbm, qstr::space, qstr::space, qstr::empty, qstr::empty, qstr::empty);
	// sprint(self.owner, " "); ad_zerofill_number(self.owner, ad_DAMAGE_SHELL, " ", " ", "", "", "");
	qc::sprint (self->owner, qstr::space);
	qc::ad_zerofill_number (self->owner,
	                        G->QVR_HS_RIGHT_SHOULDER_HOLSTER_,
	                        qstr::space,
	                        qstr::space,
	                        qstr::empty,
	                        qstr::empty,
	                        qstr::empty);
	// sprint(self.owner, "  "); ad_zerofill_number(self.owner, ad_shellqty[ad_AC_AMMOFINAL], "0", "0", "0", " ", "");
	qc::sprint (self->owner, qstr::space_space);
	qc::ad_zerofill_number (self->owner, G->ad_shellqty[9], qstr::n0, qstr::n0, qstr::n0, qstr::space, qstr::empty);
	// sprint(self.owner, " \n");
	qc::sprint (self->owner, qstr::nl_12);
	// ad_subtwbm = ad_nailqty[ad_AC_WORLDSPN] + ad_nailqty[ad_AC_BACKPACK] + ad_nailqty[ad_AC_MONSTER];
	ad_subtwbm = (G->ad_nailqty[7] + G->ad_nailqty[4]) + G->ad_nailqty[6];
	// ad_nailqty[ad_AC_AMMOFINAL] = (ad_nailqty[ad_AC_AMMOQTY] + ad_nailqty[ad_AC_WEAPON] + ad_subtwbm) * ad_DAMAGE_NGSPIKE;
	G->ad_nailqty[9] = ((G->ad_nailqty[0] + G->ad_nailqty[5]) + ad_subtwbm) * G->QVR_HS_RIGHT_UPPER_HOLSTER_;
	// ad_as_finalammo = ad_as_finalammo + ad_nailqty[ad_AC_AMMOFINAL];
	G->ad_as_finalammo = G->ad_as_finalammo + G->ad_nailqty[9];
	// sprint(self.owner, "Nail   "); ad_zerofill_number(self.owner, ad_nailqty[ad_AC_SMALLBOX], " ", " ", "", "", "");
	qc::sprint (self->owner, qstr::nail_2);
	qc::ad_zerofill_number (self->owner, G->ad_nailqty[1], qstr::space, qstr::space, qstr::empty, qstr::empty, qstr::empty);
	// sprint(self.owner, " "); ad_zerofill_number(self.owner, ad_nailqty[ad_AC_LARGEBOX], " ", " ", "", "", "");
	qc::sprint (self->owner, qstr::space);
	qc::ad_zerofill_number (self->owner, G->ad_nailqty[2], qstr::space, qstr::space, qstr::empty, qstr::empty, qstr::empty);
	// sprint(self.owner, " "); ad_zerofill_number(self.owner, ad_nailqty[ad_AC_AMMOQTY], " ", " ", " ", "", "");
	qc::sprint (self->owner, qstr::space);
	qc::ad_zerofill_number (self->owner, G->ad_nailqty[0], qstr::space, qstr::space, qstr::space, qstr::empty, qstr::empty);
	// sprint(self.owner, " "); ad_zerofill_number(self.owner, ad_nailqty[ad_AC_WEAPON], " ", " ", "", "", "");
	qc::sprint (self->owner, qstr::space);
	qc::ad_zerofill_number (self->owner, G->ad_nailqty[5], qstr::space, qstr::space, qstr::empty, qstr::empty, qstr::empty);
	// sprint(self.owner, " "); ad_zerofill_number(self.owner, ad_subtwbm, " ", " ", "", "", "");
	qc::sprint (self->owner, qstr::space);
	qc::ad_zerofill_number (self->owner, ad_subtwbm, qstr::space, qstr::space, qstr::empty, qstr::empty, qstr::empty);
	// sprint(self.owner, " "); ad_zerofill_number(self.owner, ad_DAMAGE_NGSPIKE, " ", " ", "", "", "");
	qc::sprint (self->owner, qstr::space);
	qc::ad_zerofill_number (self->owner, G->QVR_HS_RIGHT_UPPER_HOLSTER_, qstr::space, qstr::space, qstr::empty, qstr::empty, qstr::empty);
	// sprint(self.owner, "  "); ad_zerofill_number(self.owner, ad_nailqty[ad_AC_AMMOFINAL], "0", "0", "0", " ", "");
	qc::sprint (self->owner, qstr::space_space);
	qc::ad_zerofill_number (self->owner, G->ad_nailqty[9], qstr::n0, qstr::n0, qstr::n0, qstr::space, qstr::empty);
	// sprint(self.owner, " \n");
	qc::sprint (self->owner, qstr::nl_12);
	// ad_subtwbm = ad_rockqty[ad_AC_WORLDSPN] + ad_rockqty[ad_AC_BACKPACK] + ad_rockqty[ad_AC_MONSTER];
	ad_subtwbm = (G->ad_rockqty[7] + G->ad_rockqty[4]) + G->ad_rockqty[6];
	// ad_rockqty[ad_AC_AMMOFINAL] = (ad_rockqty[ad_AC_AMMOQTY] + ad_rockqty[ad_AC_WEAPON] + ad_subtwbm) * ad_DAMAGE_PLAYGRENADE;
	G->ad_rockqty[9] = ((G->ad_rockqty[0] + G->ad_rockqty[5]) + ad_subtwbm) * G->TOOCLOSE_CHARMER_DISTANCE_;
	// ad_as_finalammo = ad_as_finalammo + ad_rockqty[ad_AC_AMMOFINAL];
	G->ad_as_finalammo = G->ad_as_finalammo + G->ad_rockqty[9];
	// sprint(self.owner, "Rocket "); ad_zerofill_number(self.owner, ad_rockqty[ad_AC_SMALLBOX], " ", " ", "", "", "");
	qc::sprint (self->owner, qstr::rocket);
	qc::ad_zerofill_number (self->owner, G->ad_rockqty[1], qstr::space, qstr::space, qstr::empty, qstr::empty, qstr::empty);
	// sprint(self.owner, " "); ad_zerofill_number(self.owner, ad_rockqty[ad_AC_LARGEBOX], " ", " ", "", "", "");
	qc::sprint (self->owner, qstr::space);
	qc::ad_zerofill_number (self->owner, G->ad_rockqty[2], qstr::space, qstr::space, qstr::empty, qstr::empty, qstr::empty);
	// sprint(self.owner, " "); ad_zerofill_number(self.owner, ad_rockqty[ad_AC_AMMOQTY], " ", " ", " ", "", "");
	qc::sprint (self->owner, qstr::space);
	qc::ad_zerofill_number (self->owner, G->ad_rockqty[0], qstr::space, qstr::space, qstr::space, qstr::empty, qstr::empty);
	// sprint(self.owner, " "); ad_zerofill_number(self.owner, ad_rockqty[ad_AC_WEAPON], " ", " ", "", "", "");
	qc::sprint (self->owner, qstr::space);
	qc::ad_zerofill_number (self->owner, G->ad_rockqty[5], qstr::space, qstr::space, qstr::empty, qstr::empty, qstr::empty);
	// sprint(self.owner, " "); ad_zerofill_number(self.owner, ad_subtwbm, " ", " ", "", "", "");
	qc::sprint (self->owner, qstr::space);
	qc::ad_zerofill_number (self->owner, ad_subtwbm, qstr::space, qstr::space, qstr::empty, qstr::empty, qstr::empty);
	// sprint(self.owner, " "); ad_zerofill_number(self.owner, ad_DAMAGE_PLAYGRENADE, " ", " ", "", "", "");
	qc::sprint (self->owner, qstr::space);
	qc::ad_zerofill_number (self->owner, G->TOOCLOSE_CHARMER_DISTANCE_, qstr::space, qstr::space, qstr::empty, qstr::empty, qstr::empty);
	// sprint(self.owner, "  "); ad_zerofill_number(self.owner, ad_rockqty[ad_AC_AMMOFINAL], "0", "0", "0", " ", "");
	qc::sprint (self->owner, qstr::space_space);
	qc::ad_zerofill_number (self->owner, G->ad_rockqty[9], qstr::n0, qstr::n0, qstr::n0, qstr::space, qstr::empty);
	// sprint(self.owner, " \n");
	qc::sprint (self->owner, qstr::nl_12);
	// ad_subtwbm = ad_cellqty[ad_AC_WORLDSPN] + ad_cellqty[ad_AC_BACKPACK] + ad_cellqty[ad_AC_MONSTER];
	ad_subtwbm = (G->ad_cellqty[7] + G->ad_cellqty[4]) + G->ad_cellqty[6];
	// ad_cellqty[ad_AC_AMMOFINAL] = (ad_cellqty[ad_AC_AMMOQTY] + ad_cellqty[ad_AC_WEAPON] + ad_subtwbm) * ad_DAMAGE_LGPLAYER;
	G->ad_cellqty[9] = ((G->ad_cellqty[0] + G->ad_cellqty[5]) + ad_subtwbm) * G->IID_LAVA_NAILGUN_;
	// ad_as_finalammo = ad_as_finalammo + ad_cellqty[ad_AC_AMMOFINAL];
	G->ad_as_finalammo = G->ad_as_finalammo + G->ad_cellqty[9];
	// sprint(self.owner, "Cell   "); ad_zerofill_number(self.owner, ad_cellqty[ad_AC_SMALLBOX], " ", " ", "", "", "");
	qc::sprint (self->owner, qstr::cell_2);
	qc::ad_zerofill_number (self->owner, G->ad_cellqty[1], qstr::space, qstr::space, qstr::empty, qstr::empty, qstr::empty);
	// sprint(self.owner, " "); ad_zerofill_number(self.owner, ad_cellqty[ad_AC_LARGEBOX], " ", " ", "", "", "");
	qc::sprint (self->owner, qstr::space);
	qc::ad_zerofill_number (self->owner, G->ad_cellqty[2], qstr::space, qstr::space, qstr::empty, qstr::empty, qstr::empty);
	// sprint(self.owner, " "); ad_zerofill_number(self.owner, ad_cellqty[ad_AC_AMMOQTY], " ", " ", " ", "", "");
	qc::sprint (self->owner, qstr::space);
	qc::ad_zerofill_number (self->owner, G->ad_cellqty[0], qstr::space, qstr::space, qstr::space, qstr::empty, qstr::empty);
	// sprint(self.owner, " "); ad_zerofill_number(self.owner, ad_cellqty[ad_AC_WEAPON], " ", " ", "", "", "");
	qc::sprint (self->owner, qstr::space);
	qc::ad_zerofill_number (self->owner, G->ad_cellqty[5], qstr::space, qstr::space, qstr::empty, qstr::empty, qstr::empty);
	// sprint(self.owner, " "); ad_zerofill_number(self.owner, ad_subtwbm, " ", " ", "", "", "");
	qc::sprint (self->owner, qstr::space);
	qc::ad_zerofill_number (self->owner, ad_subtwbm, qstr::space, qstr::space, qstr::empty, qstr::empty, qstr::empty);
	// sprint(self.owner, " "); ad_zerofill_number(self.owner, ad_DAMAGE_LGPLAYER, " ", " ", "", "", "");
	qc::sprint (self->owner, qstr::space);
	qc::ad_zerofill_number (self->owner, G->IID_LAVA_NAILGUN_, qstr::space, qstr::space, qstr::empty, qstr::empty, qstr::empty);
	// sprint(self.owner, "  "); ad_zerofill_number(self.owner, ad_cellqty[ad_AC_AMMOFINAL], "0", "0", "0", " ", "");
	qc::sprint (self->owner, qstr::space_space);
	qc::ad_zerofill_number (self->owner, G->ad_cellqty[9], qstr::n0, qstr::n0, qstr::n0, qstr::space, qstr::empty);
	// sprint(self.owner, " \n");
	qc::sprint (self->owner, qstr::nl_12);
	// ad_subtsml = ad_shellqty[ad_AC_SMALLBOX] + ad_nailqty[ad_AC_SMALLBOX] + ad_rockqty[ad_AC_SMALLBOX] + ad_cellqty[ad_AC_SMALLBOX];
	ad_subtsml = ((G->ad_shellqty[1] + G->ad_nailqty[1]) + G->ad_rockqty[1]) + G->ad_cellqty[1];
	// ad_subtlrg = ad_shellqty[ad_AC_LARGEBOX] + ad_nailqty[ad_AC_LARGEBOX] + ad_rockqty[ad_AC_LARGEBOX] + ad_cellqty[ad_AC_LARGEBOX];
	ad_subtlrg = ((G->ad_shellqty[2] + G->ad_nailqty[2]) + G->ad_rockqty[2]) + G->ad_cellqty[2];
	// sprint(self.owner, "Total  ");
	qc::sprint (self->owner, qstr::total_2);
	// ad_zerofill_number(self.owner, ad_subtsml, " ", " ", "", "", "");
	qc::ad_zerofill_number (self->owner, ad_subtsml, qstr::space, qstr::space, qstr::empty, qstr::empty, qstr::empty);
	// sprint(self.owner, " ");
	qc::sprint (self->owner, qstr::space);
	// ad_zerofill_number(self.owner, ad_subtlrg, " ", " ", "", "", "");
	qc::ad_zerofill_number (self->owner, ad_subtlrg, qstr::space, qstr::space, qstr::empty, qstr::empty, qstr::empty);
	// sprint(self.owner, "                  ");
	qc::sprint (self->owner, qstr::space_space_space_space_space_space);
	// ad_zerofill_number(self.owner, ad_as_finalammo, "0", " ", " ", " ", " ");
	qc::ad_zerofill_number (self->owner, G->ad_as_finalammo, qstr::n0, qstr::space, qstr::space, qstr::space, qstr::space);
	// sprint(self.owner, " \n");
	qc::sprint (self->owner, qstr::nl_12);
	// sprint(self.owner,   "======================================\n");
	qc::sprint (self->owner, qstr::nl_6);
	// sprint(self.owner, "\bSkill (\b"); sprint(self.owner, ftos(ad_skill));
	qc::sprint (self->owner, qstr::dot_dot_dot_dot_dot_dot);
	qc::sprint (self->owner, Str (QI (bi::ftos (G->ad_skill).bits ())));
	// sprint(self.owner, "\b)    HPvMo  MonHP   Ammo Ratio\b\n");
	qc::sprint (self->owner, qstr::nl_13);
	// ad_hpmon_ammo_ratio = ad_as_finalammo / ad_as_finalmonhp;
	ad_hpmon_ammo_ratio = G->ad_as_finalammo / G->ad_as_finalmonhp;
	// ad_hparm_hpmon_ratio = (ad_as_hpfinal / ad_as_finalmonhp)*1000;
	ad_hparm_hpmon_ratio = (G->ad_as_hpfinal / G->ad_as_finalmonhp) * 1000.0f;
	// sprint(self.owner, "All Monsters ");
	qc::sprint (self->owner, qstr::all_monsters);
	// ad_lftos(self.owner, ad_hparm_hpmon_ratio, 2, 2, ad_BUFFER_SPRINT);
	qc::ad_lftos (self->owner, ad_hparm_hpmon_ratio, 2.0f, 2.0f, G->VR_ATT_DAGGER_);
	// sprint(self.owner, " ");
	qc::sprint (self->owner, qstr::space);
	// ad_zerofill_number(self.owner, ad_as_finalmonhp, "0", " ", " ", " ", " ");
	qc::ad_zerofill_number (self->owner, G->ad_as_finalmonhp, qstr::n0, qstr::space, qstr::space, qstr::space, qstr::space);
	// sprint(self.owner, " ");
	qc::sprint (self->owner, qstr::space);
	// ad_zerofill_number(self.owner, ad_as_finalammo, "0", " ", " ", " ", " ");
	qc::ad_zerofill_number (self->owner, G->ad_as_finalammo, qstr::n0, qstr::space, qstr::space, qstr::space, qstr::space);
	// sprint(self.owner, " ");
	qc::sprint (self->owner, qstr::space);
	// ad_lftos(self.owner, ad_hpmon_ammo_ratio, 2, 2, ad_BUFFER_SPRINT);
	qc::ad_lftos (self->owner, ad_hpmon_ammo_ratio, 2.0f, 2.0f, G->VR_ATT_DAGGER_);
	// sprint(self.owner, "\n");
	qc::sprint (self->owner, qstr::nl_4);
	// if (ad_as_monzombie > 0) {
	if (G->ad_as_monzombie > 0.0f)
	{
		// ad_nozombmonhp = ad_as_finalmonhp-ad_as_zombiehp;
		ad_nozombmonhp = G->ad_as_finalmonhp - G->ad_as_zombiehp;
		// ad_nozombammo = ad_as_finalammo - (ad_as_monzombie * ad_DAMAGE_PLAYGRENADE);
		ad_nozombammo = G->ad_as_finalammo - (G->ad_as_monzombie * G->TOOCLOSE_CHARMER_DISTANCE_);
		// ad_hpmon_ammo_ratio = ad_nozombammo / ad_nozombmonhp;
		ad_hpmon_ammo_ratio = ad_nozombammo / ad_nozombmonhp;
		// ad_hparm_hpmon_ratio = (ad_as_hpfinal / ad_nozombmonhp)*1000;
		ad_hparm_hpmon_ratio = (G->ad_as_hpfinal / ad_nozombmonhp) * 1000.0f;
		// sprint(self.owner, "No Zombies   ");
		qc::sprint (self->owner, qstr::no_zombies);
		// ad_lftos(self.owner, ad_hparm_hpmon_ratio, 2, 2, ad_BUFFER_SPRINT);
		qc::ad_lftos (self->owner, ad_hparm_hpmon_ratio, 2.0f, 2.0f, G->VR_ATT_DAGGER_);
		// sprint(self.owner, " ");
		qc::sprint (self->owner, qstr::space);
		// ad_zerofill_number(self.owner, ad_nozombmonhp, "0", " ", " ", " ", " ");
		qc::ad_zerofill_number (self->owner, ad_nozombmonhp, qstr::n0, qstr::space, qstr::space, qstr::space, qstr::space);
		// sprint(self.owner, " ");
		qc::sprint (self->owner, qstr::space);
		// ad_zerofill_number(self.owner, ad_nozombammo, "0", " ", " ", " ", " ");
		qc::ad_zerofill_number (self->owner, ad_nozombammo, qstr::n0, qstr::space, qstr::space, qstr::space, qstr::space);
		// sprint(self.owner, " ");
		qc::sprint (self->owner, qstr::space);
		// ad_lftos(self.owner, ad_hpmon_ammo_ratio, 2, 2, ad_BUFFER_SPRINT);
		qc::ad_lftos (self->owner, ad_hpmon_ammo_ratio, 2.0f, 2.0f, G->VR_ATT_DAGGER_);
		// sprint(self.owner, "\n");
		qc::sprint (self->owner, qstr::nl_4);
	}
	// if (ad_as_backammo == ad_TRUE) {
	if (G->ad_as_backammo == G->TRUE_)
	{
		// ad_nobackshell = ad_shellqty[ad_AC_BACKPACK] * ad_DAMAGE_SHELL;
		ad_nobackshell = G->ad_shellqty[4] * G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
		// ad_nobacknail = ad_nailqty[ad_AC_BACKPACK] * ad_DAMAGE_NGSPIKE;
		ad_nobacknail = G->ad_nailqty[4] * G->QVR_HS_RIGHT_UPPER_HOLSTER_;
		// ad_nobackrock = ad_rockqty[ad_AC_BACKPACK] * ad_DAMAGE_PLAYGRENADE;
		ad_nobackrock = G->ad_rockqty[4] * G->TOOCLOSE_CHARMER_DISTANCE_;
		// ad_nobackcell = ad_cellqty[ad_AC_BACKPACK] * ad_DAMAGE_LGPLAYER;
		ad_nobackcell = G->ad_cellqty[4] * G->IID_LAVA_NAILGUN_;
		// ad_nobackammo = ad_nobackshell + ad_nobacknail + ad_nobackrock + ad_nobackcell;
		ad_nobackammo = ((ad_nobackshell + ad_nobacknail) + ad_nobackrock) + ad_nobackcell;
		// ad_hpmon_ammo_ratio = (ad_as_finalammo - ad_nobackammo) / ad_as_finalmonhp;
		ad_hpmon_ammo_ratio = (G->ad_as_finalammo - ad_nobackammo) / G->ad_as_finalmonhp;
		// ad_hparm_hpmon_ratio = (ad_as_hpfinal / ad_as_finalmonhp)*1000;
		ad_hparm_hpmon_ratio = (G->ad_as_hpfinal / G->ad_as_finalmonhp) * 1000.0f;
		// sprint(self.owner, "No Backpacks ");
		qc::sprint (self->owner, qstr::no_backpacks);
		// ad_lftos(self.owner, ad_hparm_hpmon_ratio, 2, 2, ad_BUFFER_SPRINT);
		qc::ad_lftos (self->owner, ad_hparm_hpmon_ratio, 2.0f, 2.0f, G->VR_ATT_DAGGER_);
		// sprint(self.owner, " ");
		qc::sprint (self->owner, qstr::space);
		// ad_zerofill_number(self.owner, ad_as_finalmonhp, "0", " ", " ", " ", " ");
		qc::ad_zerofill_number (self->owner, G->ad_as_finalmonhp, qstr::n0, qstr::space, qstr::space, qstr::space, qstr::space);
		// sprint(self.owner, " ");
		qc::sprint (self->owner, qstr::space);
		// ad_zerofill_number(self.owner, ad_as_finalammo - ad_nobackammo, "0", " ", " ", " ", " ");
		qc::ad_zerofill_number (self->owner,
		                        G->ad_as_finalammo - ad_nobackammo,
		                        qstr::n0,
		                        qstr::space,
		                        qstr::space,
		                        qstr::space,
		                        qstr::space);
		// sprint(self.owner, " ");
		qc::sprint (self->owner, qstr::space);
		// ad_lftos(self.owner, ad_hpmon_ammo_ratio, 2, 2, ad_BUFFER_SPRINT);
		qc::ad_lftos (self->owner, ad_hpmon_ammo_ratio, 2.0f, 2.0f, G->VR_ATT_DAGGER_);
		// sprint(self.owner, "\n");
		qc::sprint (self->owner, qstr::nl_4);
	}
	// ad_shotgunstart = ad_FALSE;
	ad_shotgunstart = G->cVR_OffHand;
	// if (ad_shellqty[ad_AC_SHOTSTART] == ad_FALSE && ad_shellqty[ad_AC_AMMOFINAL] > 0)
	if ((G->ad_shellqty[8] == G->cVR_OffHand) && (G->ad_shellqty[9] > 0.0f))
	{
		// ad_shotgunstart = ad_TRUE;
		ad_shotgunstart = G->TRUE_;
	}
	// if (ad_nailqty[ad_AC_SHOTSTART] == ad_FALSE && ad_nailqty[ad_AC_AMMOFINAL] > 0)
	if ((G->ad_nailqty[8] == G->cVR_OffHand) && (G->ad_nailqty[9] > 0.0f))
	{
		// ad_shotgunstart = ad_TRUE;
		ad_shotgunstart = G->TRUE_;
	}
	// if (ad_rockqty[ad_AC_SHOTSTART] == ad_FALSE && ad_rockqty[ad_AC_AMMOFINAL] > 0)
	if ((G->ad_rockqty[8] == G->cVR_OffHand) && (G->ad_rockqty[9] > 0.0f))
	{
		// ad_shotgunstart = ad_TRUE;
		ad_shotgunstart = G->TRUE_;
	}
	// if (ad_cellqty[ad_AC_SHOTSTART] == ad_FALSE && ad_rockqty[ad_AC_AMMOFINAL] > 0)
	if ((G->ad_cellqty[8] == G->cVR_OffHand) && (G->ad_rockqty[9] > 0.0f))
	{
		// ad_shotgunstart = ad_TRUE;
		ad_shotgunstart = G->TRUE_;
	}
	// if (ad_shotgunstart == ad_TRUE) {
	if (ad_shotgunstart == G->TRUE_)
	{
		// ad_as_finalammo = 0;
		G->ad_as_finalammo = 0.0f;
		// if (ad_shellqty[ad_AC_SHOTSTART] == ad_TRUE)
		if (G->ad_shellqty[8] == G->TRUE_)
		{
			// ad_as_finalammo = ad_as_finalammo + ad_shellqty[ad_AC_AMMOFINAL];
			G->ad_as_finalammo = G->ad_as_finalammo + G->ad_shellqty[9];
		}
		// if (ad_nailqty[ad_AC_SHOTSTART] == ad_TRUE)
		if (G->ad_nailqty[8] == G->TRUE_)
		{
			// ad_as_finalammo = ad_as_finalammo + ad_nailqty[ad_AC_AMMOFINAL];
			G->ad_as_finalammo = G->ad_as_finalammo + G->ad_nailqty[9];
		}
		// if (ad_rockqty[ad_AC_SHOTSTART] == ad_TRUE)
		if (G->ad_rockqty[8] == G->TRUE_)
		{
			// ad_as_finalammo = ad_as_finalammo + ad_rockqty[ad_AC_AMMOFINAL];
			G->ad_as_finalammo = G->ad_as_finalammo + G->ad_rockqty[9];
		}
		// if (ad_cellqty[ad_AC_SHOTSTART] == ad_TRUE)
		if (G->ad_cellqty[8] == G->TRUE_)
		{
			// ad_as_finalammo = ad_as_finalammo + ad_cellqty[ad_AC_AMMOFINAL];
			G->ad_as_finalammo = G->ad_as_finalammo + G->ad_cellqty[9];
		}
		// ad_hpmon_ammo_ratio = ad_as_finalammo / ad_as_finalmonhp;
		ad_hpmon_ammo_ratio = G->ad_as_finalammo / G->ad_as_finalmonhp;
		// ad_hparm_hpmon_ratio = (ad_as_hpfinal / ad_as_finalmonhp)*1000;
		ad_hparm_hpmon_ratio = (G->ad_as_hpfinal / G->ad_as_finalmonhp) * 1000.0f;
		// sprint(self.owner, "Shotgun Strt ");
		qc::sprint (self->owner, qstr::shotgun_strt);
		// ad_lftos(self.owner, ad_hparm_hpmon_ratio, 2, 2, ad_BUFFER_SPRINT);
		qc::ad_lftos (self->owner, ad_hparm_hpmon_ratio, 2.0f, 2.0f, G->VR_ATT_DAGGER_);
		// sprint(self.owner, " ");
		qc::sprint (self->owner, qstr::space);
		// ad_zerofill_number(self.owner, ad_as_finalmonhp, "0", " ", " ", " ", " ");
		qc::ad_zerofill_number (self->owner, G->ad_as_finalmonhp, qstr::n0, qstr::space, qstr::space, qstr::space, qstr::space);
		// sprint(self.owner, " ");
		qc::sprint (self->owner, qstr::space);
		// ad_zerofill_number(self.owner, ad_as_finalammo, "0", " ", " ", " ", " ");
		qc::ad_zerofill_number (self->owner, G->ad_as_finalammo, qstr::n0, qstr::space, qstr::space, qstr::space, qstr::space);
		// sprint(self.owner, " ");
		qc::sprint (self->owner, qstr::space);
		// ad_lftos(self.owner, ad_hpmon_ammo_ratio, 2, 2, ad_BUFFER_SPRINT);
		qc::ad_lftos (self->owner, ad_hpmon_ammo_ratio, 2.0f, 2.0f, G->VR_ATT_DAGGER_);
		// sprint(self.owner, "\n");
		qc::sprint (self->owner, qstr::nl_4);
	}
	// ad_ammocontrol.state = ad_AC_PHASE0;
	G->ad_ammocontrol.set (&qfields::state, 0.0f);
	// };
}

// ad/ad_client_advinfo.qc:963
void ad_display_monsleft (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_display_monsleft);
	float ad_entcount, ad_montotal, ad_monalive, ad_mondead, t0;
	int ad_entlist;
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
	// ad_entcount = ad_montotal = ad_monalive = ad_mondead = 0;
	ad_mondead = 0.0f;
	ad_monalive = 0.0f;
	ad_montotal = 0.0f;
	ad_entcount = 0.0f;
	// sprint(self, "\b[-- Monsters Alive and Kicking --]\b\n");
	qc::sprint (self, qstr::nl_14);
	// sprint(self, "--------------------------------------\n");
	qc::sprint (self, qstr::nl_2);
	// sprint(self, " No   HP D Classname + XYZ location\n");
	qc::sprint (self, qstr::no_hp_d_classname_xyz_location);
	// ad_entlist = nextent(world);
	ad_entlist = bi::nextent (G->world).ofs ();
	// while (ad_entlist) {
	for (;;)
	{
		frame.loop ();
		if (!ad_entlist)
			break;
		// ad_entcount = ad_entcount + 1;
		ad_entcount = ad_entcount + 1.0f;
		// if (ad_entlist.flags & ad_FL_MONSTER || ad_entlist.ad_bossflag) {
		t0 = (float)((int)E (ad_entlist)->flags & (int)G->FL_MONSTER_);
		if (t0 || E (ad_entlist)->ad_bossflag)
		{
			// ad_montotal = ad_montotal + 1;
			ad_montotal = ad_montotal + 1.0f;
			// if (ad_entlist.health > 0) {
			if (E (ad_entlist)->health > 0.0f)
			{
				// ad_monalive = ad_monalive + 1;
				ad_monalive = ad_monalive + 1.0f;
				// if (ad_monalive <= ad_MAX_MONCOUNT) {
				if (ad_monalive <= G->GH_HOLD_SPEED_)
				{
					// ad_zerofill_number(self, ad_monalive, "0", "0", "", "", "");
					qc::ad_zerofill_number (self, ad_monalive, qstr::n0, qstr::n0, qstr::empty, qstr::empty, qstr::empty);
					// sprint(self, " ");
					qc::sprint (self, qstr::space);
					// ad_zerofill_number(self, ad_entlist.health, " ", " ", " ", "", "");
					qc::ad_zerofill_number (self,
					                        E (ad_entlist)->health,
					                        qstr::space,
					                        qstr::space,
					                        qstr::space,
					                        qstr::empty,
					                        qstr::empty);
					// if (ad_entlist.spawnflags & ad_MON_SPAWN_DELAY) sprint(self, " Y ");
					if ((float)((int)E (ad_entlist)->spawnflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_) != 0.0f)
					{
						qc::sprint (self, qstr::y_2);
						// else sprint(self, " - ");
					}
					else
					{
						qc::sprint (self, qstr::space_dash_space);
						// sprint(self, ad_entlist.classname); sprint(self, " ");
					}
					qc::sprint (self, E (ad_entlist)->classname);
					qc::sprint (self, qstr::space);
					// sprint(self, vtos(ad_entlist.origin)); sprint(self, "\n");
					qc::sprint (self, Str (QI (bi::vtos (E (ad_entlist)->origin).bits ())));
					qc::sprint (self, qstr::nl_4);
				}
				// if (ad_monalive == (ad_MAX_MONCOUNT+1)) {
				if (ad_monalive == 401.0f)
				{
					// sprint(self, " * Can only list ");
					qc::sprint (self, qstr::can_only_list);
					// sprint(self, ftos(ad_MAX_MONCOUNT));
					qc::sprint (self, Str (QI (bi::ftos (G->GH_HOLD_SPEED_).bits ())));
					// sprint(self, "monsters!\n");
					qc::sprint (self, qstr::monsters_nl);
				}
				// else ad_mondead = ad_mondead + 1;
			}
			else
			{
				ad_mondead = ad_mondead + 1.0f;
				// ad_entlist = nextent(ad_entlist);
			}
		}
		ad_entlist = bi::nextent (Ent (ad_entlist)).ofs ();
	}
	// }
	// sprint(self, "--------------------------------------\n");
	qc::sprint (self, qstr::nl_2);
	// sprint(self, "Monster Total ("); sprint(self, ftos(ad_montotal));
	qc::sprint (self, qstr::monster_total);
	qc::sprint (self, Str (QI (bi::ftos (ad_montotal).bits ())));
	// sprint(self, ") Alive ("); sprint(self, ftos(ad_monalive));
	qc::sprint (self, qstr::alive);
	qc::sprint (self, Str (QI (bi::ftos (ad_monalive).bits ())));
	// sprint(self, ") Dead ("); sprint(self, ftos(ad_mondead));
	qc::sprint (self, qstr::dead);
	qc::sprint (self, Str (QI (bi::ftos (ad_mondead).bits ())));
	// sprint(self, ")\n");
	qc::sprint (self, qstr::nl_15);
	// sprint(self, "Player location "); sprint(self, vtos(self.origin));
	qc::sprint (self, qstr::player_location);
	qc::sprint (self, Str (QI (bi::vtos (self->origin).bits ())));
	// sprint(self, "\n\n");
	qc::sprint (self, qstr::nl_nl);
	// };
}

// ad/ad_client_advinfo.qc:1032
void ad_display_monsqty ()
{
	qcvm_t* const vm = qcvm;
	float* const qg = vm->globals;
	QCCpp_EnterFn (vm, 10466);
	constexpr int l_locked_8609 = 77654;
	constexpr int l_return = 1;
	constexpr int l_ad_monarrayfull = 77651;
	constexpr int l_ad_entlist = 77653;
	constexpr int l_locked_8610 = 77655;
	constexpr int l_ad_monloop = 77649;
	constexpr int l_ad_monfound = 77650;
	constexpr int l_ad_subtmonhp = 77652;
	// if (ad_impulse_activecameras()) return; // Are cameras active
	QCPP_CALL (494850, 0, qct::ad_impulse_activecameras);
	F (l_locked_8609) = F (l_return) != 0.0f;
	if (I (l_locked_8609))
	{
		QCPP_RETURN (0, 494853);
		return;
	}
	// if (ad_impulse_playeronly()) return;  // Player only
	QCPP_CALL (494854, 0, qct::ad_impulse_playeronly);
	F (l_locked_8609) = F (l_return) != 0.0f;
	if (I (l_locked_8609))
	{
		QCPP_RETURN (0, 494857);
		return;
	}
	// self.impulse = 0;
	I (l_locked_8609) = QCPP_ADDRESS (I (g::self), fld::impulse, 494858);
	QCPP_STOREP (I (l_locked_8609), I (616));
	// ad_as_monqty = ad_as_monlist = ad_as_finalmonhp = 0;
	F (g::ad_as_finalmonhp) = 0.0f;
	F (g::ad_as_monlist) = 0.0f;
	F (g::ad_as_monqty) = 0.0f;
	// ad_as_nightonly = ad_as_cooponly = ad_as_backammo = 0;
	F (g::ad_as_backammo) = 0.0f;
	F (g::ad_as_cooponly) = 0.0f;
	F (g::ad_as_nightonly) = 0.0f;
	// ad_as_monzombie = ad_as_zombiehp = ad_as_mondelay = ad_as_monnocount = 0;
	F (g::ad_as_monnocount) = 0.0f;
	F (g::ad_as_mondelay) = 0.0f;
	F (g::ad_as_zombiehp) = 0.0f;
	F (g::ad_as_monzombie) = 0.0f;
	// ad_monarrayfull = ad_FALSE;
	I (l_ad_monarrayfull) = I (g::ad_FALSE);
	// ad_entlist = nextent(world);
	I (g::parm0) = I (g::world);
	QCPP_BUILTIN (494872, 1, 41); // nextent
	I (l_ad_entlist) = I (l_return);
	// while (ad_entlist) {
	for (;;)
	{
		if (!I (l_ad_entlist))
			break;
		// if (ad_entlist.flags & ad_FL_MONSTER) {
		I (l_locked_8609) = QCPP_LOAD (I (l_ad_entlist), fld::flags);
		F (l_locked_8609) = (float)((int)F (l_locked_8609) & (int)F (g::ad_FL_MONSTER));
		F (l_locked_8609) = F (l_locked_8609) != 0.0f;
		if (I (l_locked_8609))
		{
			// if (ad_entlist.ad_nightmare == ad_TRUE)
			I (l_locked_8609) = QCPP_LOAD (I (l_ad_entlist), fld::ad_nightmare);
			F (l_locked_8609) = F (l_locked_8609) == F (g::ad_TRUE);
			if (I (l_locked_8609))
			{
				// ad_as_nightonly = ad_as_nightonly + 1;
				F (g::ad_as_nightonly) = F (g::ad_as_nightonly) + 1.0f;
			}
			// if (ad_entlist.ad_cooponly == ad_TRUE)
			I (l_locked_8609) = QCPP_LOAD (I (l_ad_entlist), fld::ad_cooponly);
			F (l_locked_8609) = F (l_locked_8609) == F (g::ad_TRUE);
			if (I (l_locked_8609))
			{
				// ad_as_cooponly = ad_as_cooponly + 1;
				F (g::ad_as_cooponly) = F (g::ad_as_cooponly) + 1.0f;
			}
			// if (ad_entlist.ad_nightmare && ad_skill != ad_SKILL_NIGHTMARE) {
			I (l_locked_8609) = QCPP_LOAD (I (l_ad_entlist), fld::ad_nightmare);
			F (l_locked_8610) = F (l_locked_8609) != 0.0f;
			F (l_locked_8610) = F (g::ad_skill) != F (g::ad_SKILL_NIGHTMARE);
			F (l_locked_8609) = F (l_locked_8609) && F (l_locked_8610);
			if (I (l_locked_8609))
			{
				// else if (ad_entlist.ad_cooponly && coop == ad_FALSE) {
			}
			else
			{
				I (l_locked_8609) = QCPP_LOAD (I (l_ad_entlist), fld::ad_cooponly);
				F (l_locked_8610) = F (l_locked_8609) != 0.0f;
				F (l_locked_8610) = F (g::coop) == F (g::ad_FALSE);
				F (l_locked_8609) = F (l_locked_8609) && F (l_locked_8610);
				if (I (l_locked_8609))
				{
					// else {
					// ad_as_monqty = ad_as_monqty + 1;
				}
				else
				{
					F (g::ad_as_monqty) = F (g::ad_as_monqty) + 1.0f;
					// ad_shellqty[ad_AC_MONSTER]= ad_shellqty[ad_AC_MONSTER]+ ad_entlist.ammo_shells;
					I (l_locked_8609) = QCPP_LOAD (I (l_ad_entlist), fld::ammo_shells);
					F (g::ad_shellqty + 6) = F (g::ad_shellqty + 6) + F (l_locked_8609);
					// ad_nailqty[ad_AC_MONSTER] = ad_nailqty[ad_AC_MONSTER] + ad_entlist.ammo_nails;
					I (l_locked_8609) = QCPP_LOAD (I (l_ad_entlist), fld::ammo_nails);
					F (g::ad_nailqty + 6) = F (g::ad_nailqty + 6) + F (l_locked_8609);
					// ad_rockqty[ad_AC_MONSTER] = ad_rockqty[ad_AC_MONSTER] + ad_entlist.ammo_rockets;
					I (l_locked_8609) = QCPP_LOAD (I (l_ad_entlist), fld::ammo_rockets);
					F (g::ad_rockqty + 6) = F (g::ad_rockqty + 6) + F (l_locked_8609);
					// ad_cellqty[ad_AC_MONSTER] = ad_cellqty[ad_AC_MONSTER] + ad_entlist.ammo_cells;
					I (l_locked_8609) = QCPP_LOAD (I (l_ad_entlist), fld::ammo_cells);
					F (g::ad_cellqty + 6) = F (g::ad_cellqty + 6) + F (l_locked_8609);
					// if (ad_entlist.ad_classgroup == ad_CG_ZOMBIE) {
					I (l_locked_8609) = QCPP_LOAD (I (l_ad_entlist), fld::ad_classgroup);
					F (l_locked_8609) = F (l_locked_8609) == F (g::ad_CG_ZOMBIE);
					if (I (l_locked_8609))
					{
						// if (!(ad_entlist.spawnflags & ad_MON_CRUCIFIED)) {
						I (l_locked_8609) = QCPP_LOAD (I (l_ad_entlist), fld::spawnflags);
						F (l_locked_8609) = (float)((int)F (l_locked_8609) & (int)F (g::ad_MON_CRUCIFIED));
						if (!I (l_locked_8609))
						{
							// ad_as_monzombie = ad_as_monzombie + 1;
							F (g::ad_as_monzombie) = F (g::ad_as_monzombie) + 1.0f;
							// ad_as_zombiehp = ad_as_zombiehp + ad_entlist.max_health;
							I (l_locked_8609) = QCPP_LOAD (I (l_ad_entlist), fld::max_health);
							F (g::ad_as_zombiehp) = F (g::ad_as_zombiehp) + F (l_locked_8609);
						}
						// if (ad_entlist.spawnflags & ad_MON_SPAWN_DELAY)
					}
					I (l_locked_8609) = QCPP_LOAD (I (l_ad_entlist), fld::spawnflags);
					F (l_locked_8609) = (float)((int)F (l_locked_8609) & (int)F (g::ad_MON_SPAWN_DELAY));
					F (l_locked_8609) = F (l_locked_8609) != 0.0f;
					if (I (l_locked_8609))
					{
						// ad_as_mondelay = ad_as_mondelay + 1;
						F (g::ad_as_mondelay) = F (g::ad_as_mondelay) + 1.0f;
					}
					// if (ad_entlist.ad_nomonstercount > 0 || ad_entlist.ad_delaymonstercount > 0)
					I (l_locked_8609) = QCPP_LOAD (I (l_ad_entlist), fld::ad_nomonstercount);
					F (l_locked_8609) = F (l_locked_8609) > 0.0f;
					if (!I (l_locked_8609))
					{
						I (l_locked_8610) = QCPP_LOAD (I (l_ad_entlist), fld::ad_delaymonstercount);
						F (l_locked_8610) = F (l_locked_8610) > 0.0f;
					}
					F (l_locked_8609) = F (l_locked_8609) || F (l_locked_8610);
					if (I (l_locked_8609))
					{
						// ad_as_monnocount = ad_as_monnocount + 1;
						F (g::ad_as_monnocount) = F (g::ad_as_monnocount) + 1.0f;
					}
					// if (ad_entlist.max_health > 0 && !ad_entlist.ad_bossflag) {
					I (l_locked_8609) = QCPP_LOAD (I (l_ad_entlist), fld::max_health);
					F (l_locked_8609) = F (l_locked_8609) > 0.0f;
					if (I (l_locked_8609))
					{
						I (l_locked_8610) = QCPP_LOAD (I (l_ad_entlist), fld::ad_bossflag);
						F (l_locked_8610) = !F (l_locked_8610);
					}
					F (l_locked_8609) = F (l_locked_8609) && F (l_locked_8610);
					if (I (l_locked_8609))
					{
						// if (ad_entlist.ad_reset_health > 0)
						I (l_locked_8609) = QCPP_LOAD (I (l_ad_entlist), fld::ad_reset_health);
						F (l_locked_8609) = F (l_locked_8609) > 0.0f;
						if (I (l_locked_8609))
						{
							// ad_as_finalmonhp = ad_as_finalmonhp + ad_entlist.ad_reset_health;
							I (l_locked_8609) = QCPP_LOAD (I (l_ad_entlist), fld::ad_reset_health);
							F (g::ad_as_finalmonhp) = F (g::ad_as_finalmonhp) + F (l_locked_8609);
							// else if (ad_entlist.max_health < 9999) {
						}
						else
						{
							I (l_locked_8609) = QCPP_LOAD (I (l_ad_entlist), fld::max_health);
							F (l_locked_8609) = F (l_locked_8609) < 9999.0f;
							if (I (l_locked_8609))
							{
								// ad_as_finalmonhp = ad_as_finalmonhp + ad_entlist.max_health;
								I (l_locked_8609) = QCPP_LOAD (I (l_ad_entlist), fld::max_health);
								F (g::ad_as_finalmonhp) = F (g::ad_as_finalmonhp) + F (l_locked_8609);
							}
							// if (ad_as_monlist == 0) {
						}
					}
					F (l_locked_8609) = F (g::ad_as_monlist) == 0.0f;
					if (I (l_locked_8609))
					{
						// ad_asmonent[ad_as_monlist] = ad_entlist;
						I (g::parm0) = I (g::ad_as_monlist);
						I (g::parm1) = I (l_ad_entlist);
						QCPP_CALL (494952, 2, qct::ArraySet_ad_asmonent);
						// ad_asmonqty[ad_as_monlist] = 1;
						I (g::parm0) = I (g::ad_as_monlist);
						F (g::parm1) = 1.0f;
						QCPP_CALL (494955, 2, qct::ArraySet_ad_asmonqty);
						// if (ad_entlist.ad_bossflag) ad_asmonhp[ad_as_monlist] = ad_NOHP_MONARRAY;
						I (l_locked_8609) = QCPP_LOAD (I (l_ad_entlist), fld::ad_bossflag);
						F (l_locked_8609) = F (l_locked_8609) != 0.0f;
						if (I (l_locked_8609))
						{
							I (g::parm0) = I (g::ad_as_monlist);
							F (g::parm1) = 0.0f;
							QCPP_CALL (494961, 2, qct::ArraySet_ad_asmonhp);
							// else ad_asmonhp[ad_as_monlist] = ad_entlist.max_health;
						}
						else
						{
							I (l_locked_8609) = QCPP_LOAD (I (l_ad_entlist), fld::max_health);
							I (g::parm0) = I (g::ad_as_monlist);
							I (g::parm1) = I (l_locked_8609);
							QCPP_CALL (494966, 2, qct::ArraySet_ad_asmonhp);
							// ad_as_monlist = 1;
						}
						F (g::ad_as_monlist) = 1.0f;
						// else {
						// ad_monloop = 0;
					}
					else
					{
						F (l_ad_monloop) = 0.0f;
						// ad_monfound = ad_FALSE;
						I (l_ad_monfound) = I (g::ad_FALSE);
						// while (ad_monloop < ad_as_monlist) {
						for (;;)
						{
							F (l_locked_8609) = F (l_ad_monloop) < F (g::ad_as_monlist);
							if (!I (l_locked_8609))
								break;
							// if (ad_entlist.ad_classtype == ad_asmonent[ad_monloop].ad_classtype
							I (l_locked_8609) = QCPP_LOAD (I (l_ad_entlist), fld::ad_classtype);
							I (g::parm0) = I (l_ad_monloop);
							QCPP_CALL (494975, 1, qct::ArrayGet_ad_asmonent);
							I (l_locked_8610) = QCPP_LOAD (I (l_return), fld::ad_classtype);
							F (l_locked_8609) = F (l_locked_8609) == F (l_locked_8610);
							// && ad_entlist.max_health == ad_asmonhp[ad_monloop]) {
							if (I (l_locked_8609))
							{
								I (l_locked_8610) = QCPP_LOAD (I (l_ad_entlist), fld::max_health);
								I (g::parm0) = I (l_ad_monloop);
								QCPP_CALL (494981, 1, qct::ArrayGet_ad_asmonhp);
								F (l_locked_8610) = F (l_locked_8610) == F (l_return);
							}
							F (l_locked_8609) = F (l_locked_8609) && F (l_locked_8610);
							if (I (l_locked_8609))
							{
								// ad_asmonqty[ad_monloop] = ad_asmonqty[ad_monloop] + 1;
								I (g::parm0) = I (l_ad_monloop);
								QCPP_CALL (494986, 1, qct::ArrayGet_ad_asmonqty);
								F (l_locked_8609) = F (l_return) + 1.0f;
								I (g::parm0) = I (l_ad_monloop);
								I (g::parm1) = I (l_locked_8609);
								QCPP_CALL (494990, 2, qct::ArraySet_ad_asmonqty_24977);
								// ad_monfound = ad_TRUE;
								I (l_ad_monfound) = I (g::ad_TRUE);
							}
							// ad_monloop = ad_monloop + 1;
							F (l_ad_monloop) = F (l_ad_monloop) + 1.0f;
						}
						// }
						// if (ad_monfound == ad_FALSE) {
						F (l_locked_8609) = F (l_ad_monfound) == F (g::ad_FALSE);
						if (I (l_locked_8609))
						{
							// if (ad_as_monlist < ad_MAX_MONARRAY) {
							F (l_locked_8609) = F (g::ad_as_monlist) < F (g::ad_MAX_MONARRAY);
							if (I (l_locked_8609))
							{
								// ad_asmonent[ad_as_monlist] = ad_entlist;
								I (g::parm0) = I (g::ad_as_monlist);
								I (g::parm1) = I (l_ad_entlist);
								QCPP_CALL (495000, 2, qct::ArraySet_ad_asmonent_24978);
								// ad_asmonqty[ad_as_monlist] = 1;
								I (g::parm0) = I (g::ad_as_monlist);
								F (g::parm1) = 1.0f;
								QCPP_CALL (495003, 2, qct::ArraySet_ad_asmonqty_24979);
								// if (ad_entlist.ad_bossflag) ad_asmonhp[ad_as_monlist] = ad_NOHP_MONARRAY;
								I (l_locked_8609) = QCPP_LOAD (I (l_ad_entlist), fld::ad_bossflag);
								F (l_locked_8609) = F (l_locked_8609) != 0.0f;
								if (I (l_locked_8609))
								{
									I (g::parm0) = I (g::ad_as_monlist);
									F (g::parm1) = 0.0f;
									QCPP_CALL (495009, 2, qct::ArraySet_ad_asmonhp_24980);
									// else ad_asmonhp[ad_as_monlist] = ad_entlist.max_health;
								}
								else
								{
									I (l_locked_8609) = QCPP_LOAD (I (l_ad_entlist), fld::max_health);
									I (g::parm0) = I (g::ad_as_monlist);
									I (g::parm1) = I (l_locked_8609);
									QCPP_CALL (495014, 2, qct::ArraySet_ad_asmonhp_24980);
									// ad_as_monlist = ad_as_monlist + 1;
								}
								F (g::ad_as_monlist) = F (g::ad_as_monlist) + 1.0f;
								// else ad_monarrayfull = ad_TRUE;
							}
							else
							{
								I (l_ad_monarrayfull) = I (g::ad_TRUE);
								// ad_entlist = nextent(ad_entlist);
							}
						}
					}
				}
			}
		}
		I (g::parm0) = I (l_ad_entlist);
		QCPP_BUILTIN (495019, 1, 41); // nextent
		I (l_ad_entlist) = I (l_return);
	}
	// }
	// if (ad_as_monqty == 0) {
	F (l_locked_8609) = F (g::ad_as_monqty) == 0.0f;
	if (I (l_locked_8609))
	{
		// sprint(self, "--------------------------------------\n");
		I (g::parm0) = I (g::self);
		I (g::parm1) = qstr::nl_2.id ();
		QCPP_CALL (495026, 2, qct::sprint);
		// sprint(self, "\b[ERROR]\b Missing any MONSTERS!\n");
		I (g::parm0) = I (g::self);
		I (g::parm1) = qstr::missing_any_monsters_nl.id ();
		QCPP_CALL (495029, 2, qct::sprint);
		// sprint(self, " * Cannot create Monster Stats!\n\n");
		I (g::parm0) = I (g::self);
		I (g::parm1) = PR_SetEngineString (" * Cannot create Monster Stats!\n\n");
		QCPP_CALL (495032, 2, qct::sprint);
		// return;
		QCPP_RETURN (0, 495033);
		return;
	}
	// ad_monloop = 0;
	F (l_ad_monloop) = 0.0f;
	// sprint(self, "\b[-- Advanced Monsters Statistics --]\b\n");
	I (g::parm0) = I (g::self);
	I (g::parm1) = PR_SetEngineString (
	    "\333\255\255\240\301\344\366\341\356\343\345\344\240\315\357\356\363\364\345\362\363\240\323\364\341\364\351\363\364\351\343\363\240\255\255\335\n");
	QCPP_CALL (495037, 2, qct::sprint);
	// sprint(self, "--------------------------------------\n");
	I (g::parm0) = I (g::self);
	I (g::parm1) = qstr::nl_2.id ();
	QCPP_CALL (495040, 2, qct::sprint);
	// sprint(self, "\bNo  Qty   HP  Total Classname\b\n");
	I (g::parm0) = I (g::self);
	I (g::parm1) = PR_SetEngineString (
	    "\316\357\240\240\321\364\371\240\240\240\310\320\240\240\324\357\364\341\354\240\303\354\341\363\363\356\341\355\345\n");
	QCPP_CALL (495043, 2, qct::sprint);
	// while (ad_monloop < ad_as_monlist) {
	for (;;)
	{
		F (l_locked_8609) = F (l_ad_monloop) < F (g::ad_as_monlist);
		if (!I (l_locked_8609))
			break;
		// ad_zerofill_number(self, ad_monloop+1, "0", "", "", "", "");
		F (l_locked_8609) = F (l_ad_monloop) + 1.0f;
		I (g::parm0) = I (g::self);
		I (g::parm1) = I (l_locked_8609);
		I (g::parm2) = qstr::n0_2.id ();
		I (g::parm3) = 1; // "" (the string table's empty string)
		I (g::parm4) = 1; // "" (the string table's empty string)
		I (g::parm5) = 1; // "" (the string table's empty string)
		I (g::parm6) = 1; // "" (the string table's empty string)
		QCPP_CALL (495054, 7, qct::ad_zerofill_number);
		// sprint(self, " ");
		I (g::parm0) = I (g::self);
		I (g::parm1) = qstr::space.id ();
		QCPP_CALL (495057, 2, qct::sprint);
		// if (ad_asmonent[ad_monloop].ad_reset_health > 0) {
		I (g::parm0) = I (l_ad_monloop);
		QCPP_CALL (495059, 1, qct::ArrayGet_ad_asmonent_24981);
		I (l_locked_8609) = QCPP_LOAD (I (l_return), fld::ad_reset_health);
		F (l_locked_8609) = F (l_locked_8609) > 0.0f;
		if (I (l_locked_8609))
		{
			// ad_asmonhp[ad_monloop] = ad_asmonent[ad_monloop].ad_reset_health;
			I (g::parm0) = I (l_ad_monloop);
			QCPP_CALL (495064, 1, qct::ArrayGet_ad_asmonent_24981);
			I (l_locked_8609) = QCPP_LOAD (I (l_return), fld::ad_reset_health);
			I (g::parm0) = I (l_ad_monloop);
			I (g::parm1) = I (l_locked_8609);
			QCPP_CALL (495068, 2, qct::ArraySet_ad_asmonhp_24982);
		}
		// if (ad_asmonent[ad_monloop].ad_bossflag == ad_FALSE) {
		I (g::parm0) = I (l_ad_monloop);
		QCPP_CALL (495070, 1, qct::ArrayGet_ad_asmonent_24981);
		I (l_locked_8609) = QCPP_LOAD (I (l_return), fld::ad_bossflag);
		F (l_locked_8609) = F (l_locked_8609) == F (g::ad_FALSE);
		if (I (l_locked_8609))
		{
			// ad_zerofill_number(self, ad_asmonqty[ad_monloop], "0", " ", " ", "", "");
			I (g::parm0) = I (l_ad_monloop);
			QCPP_CALL (495075, 1, qct::ArrayGet_ad_asmonqty_24983);
			I (g::parm0) = I (g::self);
			I (g::parm1) = I (l_return);
			I (g::parm2) = qstr::n0_2.id ();
			I (g::parm3) = qstr::space.id ();
			I (g::parm4) = qstr::space.id ();
			I (g::parm5) = 1; // "" (the string table's empty string)
			I (g::parm6) = 1; // "" (the string table's empty string)
			QCPP_CALL (495083, 7, qct::ad_zerofill_number);
			// sprint(self, " ");
			I (g::parm0) = I (g::self);
			I (g::parm1) = qstr::space.id ();
			QCPP_CALL (495086, 2, qct::sprint);
			// ad_zerofill_number(self, ad_asmonhp[ad_monloop], "0", " ", " ", "", "");
			I (g::parm0) = I (l_ad_monloop);
			QCPP_CALL (495088, 1, qct::ArrayGet_ad_asmonhp_24984);
			I (g::parm0) = I (g::self);
			I (g::parm1) = I (l_return);
			I (g::parm2) = qstr::n0_2.id ();
			I (g::parm3) = qstr::space.id ();
			I (g::parm4) = qstr::space.id ();
			I (g::parm5) = 1; // "" (the string table's empty string)
			I (g::parm6) = 1; // "" (the string table's empty string)
			QCPP_CALL (495096, 7, qct::ad_zerofill_number);
			// sprint(self, " ");
			I (g::parm0) = I (g::self);
			I (g::parm1) = qstr::space.id ();
			QCPP_CALL (495099, 2, qct::sprint);
			// ad_subtmonhp = ad_asmonhp[ad_monloop] * ad_asmonqty[ad_monloop];
			I (g::parm0) = I (l_ad_monloop);
			QCPP_CALL (495101, 1, qct::ArrayGet_ad_asmonhp_24984);
			I (g::parm0) = I (l_ad_monloop);
			I (l_locked_8609) = I (g::return_);
			QCPP_CALL (495104, 1, qct::ArrayGet_ad_asmonqty_24983);
			F (l_ad_subtmonhp) = F (l_locked_8609) * F (l_return);
			// ad_zerofill_number(self, ad_subtmonhp, "0", " ", " ", " ", " ");
			I (g::parm0) = I (g::self);
			I (g::parm1) = I (l_ad_subtmonhp);
			I (g::parm2) = qstr::n0_2.id ();
			I (g::parm3) = qstr::space.id ();
			I (g::parm4) = qstr::space.id ();
			I (g::parm5) = qstr::space.id ();
			I (g::parm6) = qstr::space.id ();
			QCPP_CALL (495113, 7, qct::ad_zerofill_number);
			// else {
			// ad_zerofill_number(self, ad_asmonqty[ad_monloop], "0", " ", " ", "", "");
		}
		else
		{
			I (g::parm0) = I (l_ad_monloop);
			QCPP_CALL (495116, 1, qct::ArrayGet_ad_asmonqty_24985);
			I (g::parm0) = I (g::self);
			I (g::parm1) = I (l_return);
			I (g::parm2) = qstr::n0_2.id ();
			I (g::parm3) = qstr::space.id ();
			I (g::parm4) = qstr::space.id ();
			I (g::parm5) = 1; // "" (the string table's empty string)
			I (g::parm6) = 1; // "" (the string table's empty string)
			QCPP_CALL (495124, 7, qct::ad_zerofill_number);
			// sprint(self, " ");
			I (g::parm0) = I (g::self);
			I (g::parm1) = qstr::space.id ();
			QCPP_CALL (495127, 2, qct::sprint);
			// ad_zerofill_number(self, 0, " ", " ", " ", "", "");
			I (g::parm0) = I (g::self);
			F (g::parm1) = 0.0f;
			I (g::parm2) = qstr::space.id ();
			I (g::parm3) = qstr::space.id ();
			I (g::parm4) = qstr::space.id ();
			I (g::parm5) = 1; // "" (the string table's empty string)
			I (g::parm6) = 1; // "" (the string table's empty string)
			QCPP_CALL (495135, 7, qct::ad_zerofill_number);
			// sprint(self, " ");
			I (g::parm0) = I (g::self);
			I (g::parm1) = qstr::space.id ();
			QCPP_CALL (495138, 2, qct::sprint);
			// ad_zerofill_number(self, 0, " ", " ", " ", " ", " ");
			I (g::parm0) = I (g::self);
			F (g::parm1) = 0.0f;
			I (g::parm2) = qstr::space.id ();
			I (g::parm3) = qstr::space.id ();
			I (g::parm4) = qstr::space.id ();
			I (g::parm5) = qstr::space.id ();
			I (g::parm6) = qstr::space.id ();
			QCPP_CALL (495146, 7, qct::ad_zerofill_number);
			// sprint(self, " ");
		}
		I (g::parm0) = I (g::self);
		I (g::parm1) = qstr::space.id ();
		QCPP_CALL (495149, 2, qct::sprint);
		// sprint(self, ad_asmonent[ad_monloop].classname);
		I (g::parm0) = I (l_ad_monloop);
		QCPP_CALL (495151, 1, qct::ArrayGet_ad_asmonent_24981);
		I (g::parm1) = QCPP_LOAD (I (l_return), fld::classname);
		I (g::parm0) = I (g::self);
		QCPP_CALL (495154, 2, qct::sprint);
		// sprint(self, "\n");
		I (g::parm0) = I (g::self);
		I (g::parm1) = qstr::nl_16.id ();
		QCPP_CALL (495157, 2, qct::sprint);
		// ad_monloop = ad_monloop + 1;
		F (l_ad_monloop) = F (l_ad_monloop) + 1.0f;
	}
	// }
	// if (ad_monarrayfull == ad_TRUE) {
	F (l_locked_8609) = F (l_ad_monarrayfull) == F (g::ad_TRUE);
	if (I (l_locked_8609))
	{
		// sprint(self, " * Monster Array table is incomplete\n");
		I (g::parm0) = I (g::self);
		I (g::parm1) = PR_SetEngineString (" * Monster Array table is incomplete\n");
		QCPP_CALL (495164, 2, qct::sprint);
	}
	// ad_ammostats_monsummary(self);
	I (g::parm0) = I (g::self);
	QCPP_CALL (495166, 1, qct::ad_ammostats_monsummary);
	// };
	QCPP_RETURN (0, 495167);
	return;
}

// ad/ad_client_advinfo.qc:1227
void ad_display_secrets (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_display_secrets);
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
	// if (ad_secloc_running) {
	if (G->ad_secloc_running != 0.0f)
	{
		// sprint(self, "[Impulse ");
		qc::sprint (self, qstr::impulse);
		// sprint(self, ftos(self.impulse));
		qc::sprint (self, Str (QI (bi::ftos (self->impulse).bits ())));
		// sprint(self, "] cannot work, \bSecret Cam\b active!\n");
		qc::sprint (self, qstr::cannot_work_active_nl);
		// return;
		return;
	}
	// self.impulse = 0;
	self.set (&qfields::impulse, 0.0f);
	// if (!ad_secloc_cam) ad_secloc_cam = spawn();
	if (!G->ad_secloc_cam)
	{
		G->ad_secloc_cam = Ent (bi::spawn ().ofs ());
	}
	// ad_secloc_cam.count = 0;
	G->ad_secloc_cam.set (&qfields::count, 0.0f);
	// sprint(self, "\n--------------------------------------\n");
	qc::sprint (self, qstr::nl_nl_2);
	// sprint(self, "List of secret locations:\n\n");
	qc::sprint (self, qstr::list_of_secret_locations_nl_nl);
	// ad_secloc_cam.enemy = find(world, classname, "trigger_secret");
	bi::find (G->world, fld::classname, qstr::trigger_secret);
	G->ad_secloc_cam.set (&qfields::enemy, Ent (I (OFS_RETURN)));
	// if (!ad_secloc_cam.enemy) { sprint(self, "No secrets found!\n"); return; }
	if (!E (G->ad_secloc_cam)->enemy)
	{
		qc::sprint (self, qstr::no_secrets_found_nl);
		return;
	}
	// while (ad_secloc_cam.enemy) {
	for (;;)
	{
		frame.loop ();
		if (!E (G->ad_secloc_cam)->enemy)
			break;
		// ad_secloc_cam.count = ad_secloc_cam.count + 1;
		G->ad_secloc_cam.set (&qfields::count, E (G->ad_secloc_cam)->count + 1.0f);
		// ad_secloc_cam.enemy.cnt = ad_secloc_cam.count;
		Ent (E (G->ad_secloc_cam)->enemy).set (&qfields::cnt, E (G->ad_secloc_cam)->count);
		// sprint(self, "(");
		qc::sprint (self, qstr::lp);
		// if (ad_secloc_cam.enemy.cnt < 10) sprint(self, "0");
		if (E (E (G->ad_secloc_cam)->enemy)->cnt < 10.0f)
		{
			qc::sprint (self, qstr::n0);
		}
		// sprint(self, ftos(ad_secloc_cam.enemy.cnt));
		qc::sprint (self, Str (QI (bi::ftos (E (E (G->ad_secloc_cam)->enemy)->cnt).bits ())));
		// sprint(self, ") = ");
		qc::sprint (self, qstr::rp_space_eq_space);
		// sprint(self, vtos(ad_secloc_cam.enemy.oldorigin));
		qc::sprint (self, Str (QI (bi::vtos (E (E (G->ad_secloc_cam)->enemy)->oldorigin).bits ())));
		// if (ad_CheckZeroVector(ad_secloc_cam.enemy.oldorigin)) sprint(self, " [Err]");
		t0 = qc::ad_CheckZeroVector (E (E (G->ad_secloc_cam)->enemy)->oldorigin) != 0.0f;
		if (QI (t0))
		{
			qc::sprint (self, qstr::err);
		}
		// if (ad_secloc_cam.enemy.ad_estate & ad_ESTATE_OFF) sprint(self, " [Off]");
		if ((float)((int)E (E (G->ad_secloc_cam)->enemy)->ad_estate & (int)G->VR_ATT_DAGGER_) != 0.0f)
		{
			qc::sprint (self, qstr::off);
			// else if (ad_secloc_cam.enemy.ad_estate & ad_ESTATE_DISABLE) sprint(self, "[Disabled]");
		}
		else if ((float)((int)E (E (G->ad_secloc_cam)->enemy)->ad_estate & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
		{
			qc::sprint (self, qstr::disabled);
		}
		// sprint(self, "\n");
		qc::sprint (self, qstr::nl_4);
		// ad_secloc_cam.enemy = find(ad_secloc_cam.enemy, classname, "trigger_secret");
		bi::find (E (G->ad_secloc_cam)->enemy, fld::classname, qstr::trigger_secret);
		G->ad_secloc_cam.set (&qfields::enemy, Ent (I (OFS_RETURN)));
	}
	// }
	// sprint(self, "--------------------------------------\n");
	qc::sprint (self, qstr::nl_2);
	// sprint(self, "Total secrets found (");
	qc::sprint (self, qstr::total_secrets_found);
	// sprint(self, ftos(ad_secloc_cam.count));
	qc::sprint (self, Str (QI (bi::ftos (E (G->ad_secloc_cam)->count).bits ())));
	// sprint(self, ")\n\n");
	qc::sprint (self, qstr::nl_nl_3);
	// };
}

// ad/ad_client_advinfo.qc:1280
void ad_FinishSecretCamera (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_FinishSecretCamera);
	// setmodel (self, ad_MODEL_PLAYER);
	bi::setmodel (self, Str (G->ad_MODEL_PLAYER));
	// ad_modelindex_player = self.modelindex;
	G->ad_modelindex_player = self->modelindex;
	// setsize (self, self.ad_bbmins, self.ad_bbmaxs);
	bi::setsize (self, self->ad_bbmins, self->ad_bbmaxs);
	// self.solid = ad_SOLID_SLIDEBOX;
	self.set (&qfields::solid, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// self.movetype = ad_MOVETYPE_WALK;
	self.set (&qfields::movetype, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// self.takedamage = ad_DAMAGE_AIM;
	self.set (&qfields::takedamage, G->VR_ATT_DAGGER_);
	// self.velocity = self.avelocity = '0 0 0';
	self.set (&qfields::avelocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	self.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	// self.flags = ad_secloc_cam.flags;
	self.set (&qfields::flags, E (G->ad_secloc_cam)->flags);
	// setorigin(self, ad_secloc_cam.origin);
	bi::setorigin (self, E (G->ad_secloc_cam)->origin);
	// self.view_ofs = ad_secloc_cam.view_ofs;
	self.set (&qfields::view_ofs, E (G->ad_secloc_cam)->view_ofs);
	// self.angles = ad_secloc_cam.angles;
	self.set (&qfields::angles, E (G->ad_secloc_cam)->angles);
	// self.v_angle = ad_secloc_cam.v_angle;
	self.set (&qfields::v_angle, E (G->ad_secloc_cam)->v_angle);
	// self.fixangle = ad_TRUE;
	self.set (&qfields::fixangle, G->TRUE_);
	// self.teleport_time = time + 0.2;
	self.set (&qfields::teleport_time, G->time + 0.200000003f);
	// self.weapon = ad_secloc_cam.weapon;
	self.set (&qfields::weapon, E (G->ad_secloc_cam)->weapon);
	// self.currentammo = ad_secloc_cam.currentammo;
	self.set (&qfields::currentammo, E (G->ad_secloc_cam)->currentammo);
	// self.weaponmodel = ad_secloc_cam.weaponmodel;
	self.set (&qfields::weaponmodel, E (G->ad_secloc_cam)->weaponmodel);
	// self.weaponframe = ad_secloc_cam.weaponframe;
	self.set (&qfields::weaponframe, E (G->ad_secloc_cam)->weaponframe);
	// ad_secloc_cam.flags = 0;
	G->ad_secloc_cam.set (&qfields::flags, 0.0f);
	// ad_secloc_cam.view_ofs = '0 0 0';
	G->ad_secloc_cam.set (&qfields::view_ofs, glm::vec3 (0.0f, 0.0f, 0.0f));
	// ad_secloc_cam.angles = ad_secloc_cam.v_angle = '0 0 0';
	G->ad_secloc_cam.set (&qfields::v_angle, glm::vec3 (0.0f, 0.0f, 0.0f));
	G->ad_secloc_cam.set (&qfields::angles, glm::vec3 (0.0f, 0.0f, 0.0f));
	// ad_secloc_cam.weaponmodel = ad_string_null;
	G->ad_secloc_cam.set (&qfields::weaponmodel, G->ad_string_null);
	// ad_secloc_cam.weaponframe = 0;
	G->ad_secloc_cam.set (&qfields::weaponframe, 0.0f);
	// ad_secloc_running = ad_FALSE;
	G->ad_secloc_running = G->cVR_OffHand;
	// self.impulse = 0;
	self.set (&qfields::impulse, 0.0f);
	// self.button0 = self.button1 = self.button2 = 0;
	self.set (&qfields::button2, 0.0f);
	self.set (&qfields::button1, 0.0f);
	self.set (&qfields::button0, 0.0f);
	// };
}

// ad/ad_client_advinfo.qc:1323
void ad_SaveSecretCamera (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_SaveSecretCamera);
	// ad_secloc_running = ad_TRUE;
	G->ad_secloc_running = G->TRUE_;
	// ad_secloc_cam.flags = self.flags;
	G->ad_secloc_cam.set (&qfields::flags, self->flags);
	// ad_secloc_cam.origin = self.origin;
	G->ad_secloc_cam.set (&qfields::origin, self->origin);
	// ad_secloc_cam.view_ofs = self.view_ofs;
	G->ad_secloc_cam.set (&qfields::view_ofs, self->view_ofs);
	// ad_secloc_cam.angles = self.angles;
	G->ad_secloc_cam.set (&qfields::angles, self->angles);
	// ad_secloc_cam.v_angle = self.v_angle;
	G->ad_secloc_cam.set (&qfields::v_angle, self->v_angle);
	// ad_secloc_cam.weapon = self.weapon;
	G->ad_secloc_cam.set (&qfields::weapon, self->weapon);
	// ad_secloc_cam.currentammo = self.currentammo;
	G->ad_secloc_cam.set (&qfields::currentammo, self->currentammo);
	// ad_secloc_cam.weaponmodel = self.weaponmodel;
	G->ad_secloc_cam.set (&qfields::weaponmodel, self->weaponmodel);
	// ad_secloc_cam.weaponframe = self.weaponframe;
	G->ad_secloc_cam.set (&qfields::weaponframe, self->weaponframe);
	// };
}

// ad/ad_client_advinfo.qc:1341
void ad_NextSecretCamera (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_NextSecretCamera);
	// if (!ad_secloc_cam.enemy) { ad_FinishSecretCamera(); return; }
	if (!E (G->ad_secloc_cam)->enemy)
	{
		qc::ad_FinishSecretCamera (self);
		return;
	}
	// ad_secloc_cam.count = ad_secloc_cam.count + 1;
	G->ad_secloc_cam.set (&qfields::count, E (G->ad_secloc_cam)->count + 1.0f);
	// ad_secloc_cam.enemy.cnt = ad_secloc_cam.count;
	Ent (E (G->ad_secloc_cam)->enemy).set (&qfields::cnt, E (G->ad_secloc_cam)->count);
	// if (ad_secloc_cam.enemy.ad_estate & ad_ESTATE_BLOCK)
	if ((float)((int)E (E (G->ad_secloc_cam)->enemy)->ad_estate & (int)G->QVR_HS_RIGHT_HIP_HOLSTER_) != 0.0f)
	{
		// ad_centerprint_msg3(self, "Secret (", ftos(ad_secloc_cam.enemy.cnt), ") Disabled\n");
		bi::ftos (E (E (G->ad_secloc_cam)->enemy)->cnt);
		bi::ad_centerprint_msg3 (self, qstr::secret, Str (QI (F (OFS_RETURN))), qstr::disabled_nl);
		// else
		// ad_centerprint_msg3(self, "Secret (", ftos(ad_secloc_cam.enemy.cnt), ")\n");
	}
	else
	{
		bi::ftos (E (E (G->ad_secloc_cam)->enemy)->cnt);
		bi::ad_centerprint_msg3 (self, qstr::secret, Str (QI (F (OFS_RETURN))), qstr::nl_15);
		// setorigin(self, ad_secloc_cam.enemy.oldorigin);
	}
	bi::setorigin (self, E (E (G->ad_secloc_cam)->enemy)->oldorigin);
	// ad_secloc_cam.enemy = find(ad_secloc_cam.enemy, classname, "trigger_secret");
	bi::find (E (G->ad_secloc_cam)->enemy, fld::classname, qstr::trigger_secret);
	G->ad_secloc_cam.set (&qfields::enemy, Ent (I (OFS_RETURN)));
	// };
}

// ad/ad_client_advinfo.qc:1360
void ad_CheckSecretCamera (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_CheckSecretCamera);
	float t0;
	// if (ad_impulse_playeronly()) return;  // Player only
	t0 = qc::ad_impulse_playeronly (self) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// if (!ad_secloc_running) return;
	if (!QI (G->ad_secloc_running))
	{
		return;
	}
	// if (self.waitmin > time) return;  // delay input
	if (self->waitmin > G->time)
	{
		return;
	}
	// if (self.button1 || self.button2) {
	t0 = self->button1;
	if (t0 || self->button2)
	{
		// ad_FinishSecretCamera();
		qc::ad_FinishSecretCamera (self);
		// };
		return;
	}
	// else if (self.button0) {
	if (self->button0 != 0.0f)
	{
		// self.button0 = self.button1 = self.button2 = 0;
		self.set (&qfields::button2, 0.0f);
		self.set (&qfields::button1, 0.0f);
		self.set (&qfields::button0, 0.0f);
		// self.waitmin = time + 0.5;
		self.set (&qfields::waitmin, G->time + 0.5f);
		// ad_NextSecretCamera();
		qc::ad_NextSecretCamera (self);
	}
	// };
}

// ad/ad_client_advinfo.qc:1381
void ad_display_secretlocs (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_display_secretlocs);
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
	// if (ad_secloc_running) return;
	if (G->ad_secloc_running != 0.0f)
	{
		return;
	}
	// self.impulse = 0;
	self.set (&qfields::impulse, 0.0f);
	// if (!ad_secloc_cam) ad_secloc_cam = spawn();
	if (!G->ad_secloc_cam)
	{
		G->ad_secloc_cam = Ent (bi::spawn ().ofs ());
	}
	// ad_secloc_cam.count = 0;
	G->ad_secloc_cam.set (&qfields::count, 0.0f);
	// ad_secloc_cam.enemy = find(world, classname, "trigger_secret");
	bi::find (G->world, fld::classname, qstr::trigger_secret);
	G->ad_secloc_cam.set (&qfields::enemy, Ent (I (OFS_RETURN)));
	// if (!ad_secloc_cam.enemy) { sprint(self, "No secrets found!\n"); return; }
	if (!E (G->ad_secloc_cam)->enemy)
	{
		qc::sprint (self, qstr::no_secrets_found_nl);
		return;
	}
	// ad_SaveSecretCamera();
	qc::ad_SaveSecretCamera (self);
	// self.flags = self.flags + (ad_FL_NOTARGET || ad_FL_GODMODE);
	self.set (&qfields::flags, self->flags + 1.0f);
	// self.flags = self.flags - (self.flags & ad_FL_ONGROUND);
	t0 = self->flags - (float)((int)self->flags & (int)G->FL_ONGROUND_);
	self.set (&qfields::flags, t0);
	// self.view_ofs = self.velocity = self.avelocity = '0 0 0';
	self.set (&qfields::avelocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	self.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	self.set (&qfields::view_ofs, glm::vec3 (0.0f, 0.0f, 0.0f));
	// self.solid = ad_SOLID_NOT;
	self.set (&qfields::solid, 0.0f);
	// self.movetype = ad_MOVETYPE_NONE;  // no more movement
	self.set (&qfields::movetype, 0.0f);
	// self.takedamage = ad_DAMAGE_NO;  // no more damage
	self.set (&qfields::takedamage, 0.0f);
	// setmodel(self, ad_MODEL_EMPTY);  // Hide player model
	bi::setmodel (self, Str (G->ad_MODEL_EMPTY));
	// setsize(self, ad_VEC_ORIGIN, ad_VEC_ORIGIN);
	bi::setsize (self, G->VEC_ORIGIN_, G->VEC_ORIGIN_);
	// self.weaponmodel = ad_string_null;  // No vmodel updates
	self.set (&qfields::weaponmodel, G->ad_string_null);
	// self.frame = self.weaponframe = 0; // reset all frames
	self.set (&qfields::weaponframe, 0.0f);
	self.set (&qfields::frame, 0.0f);
	// ad_NextSecretCamera();
	qc::ad_NextSecretCamera (self);
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ArraySet_ad_nailqty ()
{
	float* const qg = qcvm->globals;
	qc::ArraySet_ad_nailqty (F (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void ArraySet_ad_shellqty ()
{
	float* const qg = qcvm->globals;
	qc::ArraySet_ad_shellqty (F (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void ArraySet_ad_cellqty ()
{
	float* const qg = qcvm->globals;
	qc::ArraySet_ad_cellqty (F (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void ArraySet_ad_rockqty ()
{
	float* const qg = qcvm->globals;
	qc::ArraySet_ad_rockqty (F (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void ArraySet_ad_asmonent ()
{
	float* const qg = qcvm->globals;
	qc::ArraySet_ad_asmonent (F (OFS_PARM0), I (OFS_PARM1));
	QCPP_DONEG ();
}
void ArraySet_ad_asmonqty ()
{
	float* const qg = qcvm->globals;
	qc::ArraySet_ad_asmonqty (F (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void ArraySet_ad_asmonhp ()
{
	float* const qg = qcvm->globals;
	qc::ArraySet_ad_asmonhp (F (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void ArrayGet_ad_asmonent ()
{
	float* const qg = qcvm->globals;
	qc::ArrayGet_ad_asmonent (F (OFS_PARM0));
}
void ArrayGet_ad_asmonhp ()
{
	float* const qg = qcvm->globals;
	qc::ArrayGet_ad_asmonhp (F (OFS_PARM0));
}
void ArrayGet_ad_asmonqty ()
{
	float* const qg = qcvm->globals;
	qc::ArrayGet_ad_asmonqty (F (OFS_PARM0));
}
void ArraySet_ad_asmonqty_24977 ()
{
	float* const qg = qcvm->globals;
	qc::ArraySet_ad_asmonqty_24977 (F (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void ArraySet_ad_asmonent_24978 ()
{
	float* const qg = qcvm->globals;
	qc::ArraySet_ad_asmonent_24978 (F (OFS_PARM0), I (OFS_PARM1));
	QCPP_DONEG ();
}
void ArraySet_ad_asmonqty_24979 ()
{
	float* const qg = qcvm->globals;
	qc::ArraySet_ad_asmonqty_24979 (F (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void ArraySet_ad_asmonhp_24980 ()
{
	float* const qg = qcvm->globals;
	qc::ArraySet_ad_asmonhp_24980 (F (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void ArrayGet_ad_asmonent_24981 ()
{
	float* const qg = qcvm->globals;
	qc::ArrayGet_ad_asmonent_24981 (F (OFS_PARM0));
}
void ArraySet_ad_asmonhp_24982 ()
{
	float* const qg = qcvm->globals;
	qc::ArraySet_ad_asmonhp_24982 (F (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void ArrayGet_ad_asmonqty_24983 ()
{
	float* const qg = qcvm->globals;
	qc::ArrayGet_ad_asmonqty_24983 (F (OFS_PARM0));
}
void ArrayGet_ad_asmonhp_24984 ()
{
	float* const qg = qcvm->globals;
	qc::ArrayGet_ad_asmonhp_24984 (F (OFS_PARM0));
}
void ArrayGet_ad_asmonqty_24985 ()
{
	float* const qg = qcvm->globals;
	qc::ArrayGet_ad_asmonqty_24985 (F (OFS_PARM0));
}
void ad_zerofill_number ()
{
	float* const qg = qcvm->globals;
	qc::ad_zerofill_number (Ent (I (OFS_PARM0)),
	                        F (OFS_PARM1),
	                        Str (I (OFS_PARM2)),
	                        Str (I (OFS_PARM3)),
	                        Str (I (OFS_PARM4)),
	                        Str (I (OFS_PARM5)),
	                        Str (I (OFS_PARM6)));
	QCPP_DONEG ();
}
void ad_display_ammostats ()
{
	float* const qg = qcvm->globals;
	qc::ad_display_ammostats (game::self ());
	QCPP_DONEG ();
}
void ad_ammostats_phase1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_ammostats_phase1 (game::self ());
	QCPP_DONEG ();
}
void ad_ammostats_phase2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_ammostats_phase2 (game::self ());
	QCPP_DONEG ();
}
void ad_ammostats_monsummary ()
{
	float* const qg = qcvm->globals;
	qc::ad_ammostats_monsummary (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void ad_ammostats_artsummary ()
{
	float* const qg = qcvm->globals;
	qc::ad_ammostats_artsummary (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void ad_ammostats_phase3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_ammostats_phase3 (game::self ());
	QCPP_DONEG ();
}
void ad_ammostats_phase4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_ammostats_phase4 (game::self ());
	QCPP_DONEG ();
}
void ad_ammostats_phase5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_ammostats_phase5 (game::self ());
	QCPP_DONEG ();
}
void ad_display_monsleft ()
{
	float* const qg = qcvm->globals;
	qc::ad_display_monsleft (game::self ());
	QCPP_DONEG ();
}
void ad_display_monsqty ()
{
	float* const qg = qcvm->globals;
	qc::ad_display_monsqty ();
	QCPP_DONEG ();
}
void ad_display_secrets ()
{
	float* const qg = qcvm->globals;
	qc::ad_display_secrets (game::self ());
	QCPP_DONEG ();
}
void ad_FinishSecretCamera ()
{
	float* const qg = qcvm->globals;
	qc::ad_FinishSecretCamera (game::self ());
	QCPP_DONEG ();
}
void ad_SaveSecretCamera ()
{
	float* const qg = qcvm->globals;
	qc::ad_SaveSecretCamera (game::self ());
	QCPP_DONEG ();
}
void ad_NextSecretCamera ()
{
	float* const qg = qcvm->globals;
	qc::ad_NextSecretCamera (game::self ());
	QCPP_DONEG ();
}
void ad_CheckSecretCamera ()
{
	float* const qg = qcvm->globals;
	qc::ad_CheckSecretCamera (game::self ());
	QCPP_DONEG ();
}
void ad_display_secretlocs ()
{
	float* const qg = qcvm->globals;
	qc::ad_display_secretlocs (game::self ());
	QCPP_DONEG ();
}
} // namespace qct
