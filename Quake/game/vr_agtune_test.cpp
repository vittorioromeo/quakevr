// vr_agtune_test.cpp -- the game code of QuakeC's vr_agtune_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "decls/vr.h"
#include "decls/base.h"
#include "decls/orig_mon_hknight.h"
#include "decls/vr_agarmor.h"
#include "decls/vr_armedgrunt.h"
#include "decls/vr_armedgrunt_pose.h"
#include "gview/vr_agtune_test.h"
#include "game_fields.h"
#include "game_ent.h"

#ifdef QVR_TESTS

namespace
{
namespace g
{
constexpr int vr_agtt_ref = 42102;
constexpr int vr_agtt_refu = 43638;
} // namespace g
namespace fld
{
constexpr int angles_y = 20;
constexpr int flags = 76;
constexpr int classname = 28;
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_AGTT_Spawn = 21295;
constexpr int VR_AGTT_Remove = 21296;
constexpr int VR_AGTT_Hold = 21297;
constexpr int VR_AGTT_Hunt = 21298;
constexpr int VR_AGTT_Next = 21299;
constexpr int VR_AGTT_End = 21300;
constexpr int VR_AGTT_Fire = 21301;
constexpr int VR_AGTT_Reload = 21302;
constexpr int VR_AGTT_Step = 21303;
constexpr int VR_AGTT_SpeedSet = 21304;
constexpr int VR_AGTT_SwingBegin = 21305;
constexpr int VR_AGTT_Off = 21306;
constexpr int VR_AGTune_TestFrame = 21307;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm ad_plasma_gun {74022}; // "AD Plasma Gun"
constexpr game::StrImm agtune {74020}; // "agtune"
constexpr game::StrImm agtune_dkcool_0f_s_0f_from {74030}; // "agtune: dkcool: %.0f s: %.0f from you, enemy %s, attack_f..."
constexpr game::StrImm agtune_dkcool_cooldown_g_s_over {74031}; // "agtune: dkcool: cooldown %g s, over the %.0f s to his las..."
constexpr game::StrImm agtune_dkcool_g_gun_attacks_0f {74032}; // "agtune: dkcool: %g gun attacks (%.0f%% of his ranged atta..."
constexpr game::StrImm armour_s_on_skill_g_g {74021}; // "armour: %s on skill %g: %g of its %g armed humanoids wear..."
constexpr game::StrImm bounds_check_failed_0_g_g {76598}; // "bounds check failed (0 <= %g < %g is false)\n"
constexpr game::StrImm bounds_check_failed_nl {76599}; // "bounds check failed\n"
constexpr game::StrImm cast_a_death_knight_s_gun {74028}; // "cast: a death knight's gun thrust: %g fireballs over %.2f..."
constexpr game::StrImm cast_no_armed_death_knight_with {74027}; // "cast: no armed death knight with a gun"
constexpr game::StrImm dkcool_he_attacks_until_his_gun {74033}; // "dkcool: he attacks until his gun is spent, a cast at leas..."
constexpr game::StrImm dkcool_his_spawn_finished_timed_out {74029}; // "dkcool: his spawn finished (timed out)"
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm fire_s_g_shots_the_least {74012}; // "fire: %s: %g shots, the least gap %.3f s (want %.3f)%s"
constexpr game::StrImm fire_s_not_here_no_ad {74011}; // "fire: %s: not here (no AD data): skipped"
constexpr game::StrImm knightspike {55222}; // "knightspike"
constexpr game::StrImm monster_hell_knight {53638}; // "monster_hell_knight"
constexpr game::StrImm n0 {53525}; // "0"
constexpr game::StrImm n0_3 {73060}; // "0.3"
constexpr game::StrImm n1 {54853}; // "1"
constexpr game::StrImm nailgun {58998}; // "nailgun"
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm reload_the_shotgun_s_3f_s {74023}; // "reload: the shotgun's %.3f s, the double-barrelled shotgu..."
constexpr game::StrImm speed_sliders_g_g_g_forward {74013}; // "speed: sliders %g/%g/%g: forward %.2f, back %.2f, sideway..."
constexpr game::StrImm swing_at_enemy_melee_speed_0 {74026}; // "swing: at Enemy Melee Speed 0.3, its parry raised as its ..."
constexpr game::StrImm timed_out {61011}; // " (timed out)"
constexpr game::StrImm vr_ag_caster {71540}; // "vr_ag_caster"
constexpr game::StrImm vr_agdknight {51213}; // "vr_agdknight"
constexpr game::StrImm vr_agrunt_melee_speed {51296}; // "vr_agrunt_melee_speed"
constexpr game::StrImm vr_agrunt_speed {51425}; // "vr_agrunt_speed"
constexpr game::StrImm vr_agrunt_speed_back {51426}; // "vr_agrunt_speed_back"
constexpr game::StrImm vr_agrunt_speed_strafe {51427}; // "vr_agrunt_speed_strafe"
constexpr game::StrImm vr_agtune_test {51539}; // "vr_agtune_test"
constexpr game::StrImm want_2f_2f_2f {74014}; // " (want %.2f, %.2f, %.2f)"
} // namespace qstr
using game::Ent;
using game::FnFrame;
using game::SelfScope;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// vr_agtune_test.qc:50
void ArrayGet_vr_agtt_ref (float __indexg)
{
	QCPP_ENTERF (25149);
	// vector vr_agtt_ref[512]; // swing: the reference swing's weapon forward, each frame
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 257.0f)
		{
			if (__indexg < 129.0f)
			{
				if (__indexg < 65.0f)
				{
					if (__indexg < 33.0f)
					{
						if (__indexg < 17.0f)
						{
							if (__indexg < 9.0f)
							{
								if (__indexg < 5.0f)
								{
									if (__indexg < 1.0f)
									{
										QCPP_RETURNG (g::vr_agtt_ref);
										return;
									}
									if (__indexg < 2.0f)
									{
										QCPP_RETURNG (g::vr_agtt_ref + 3);
										return;
									}
									if (__indexg < 3.0f)
									{
										QCPP_RETURNG (g::vr_agtt_ref + 6);
										return;
									}
									if (__indexg < 4.0f)
									{
										QCPP_RETURNG (g::vr_agtt_ref + 9);
										return;
									}
								}
								if (__indexg < 5.0f)
								{
									QCPP_RETURNG (g::vr_agtt_ref + 12);
									return;
								}
								if (__indexg < 6.0f)
								{
									QCPP_RETURNG (g::vr_agtt_ref + 15);
									return;
								}
								if (__indexg < 7.0f)
								{
									QCPP_RETURNG (g::vr_agtt_ref + 18);
									return;
								}
								if (__indexg < 8.0f)
								{
									QCPP_RETURNG (g::vr_agtt_ref + 21);
									return;
								}
							}
							if (__indexg < 13.0f)
							{
								if (__indexg < 9.0f)
								{
									QCPP_RETURNG (g::vr_agtt_ref + 24);
									return;
								}
								if (__indexg < 10.0f)
								{
									QCPP_RETURNG (g::vr_agtt_ref + 27);
									return;
								}
								if (__indexg < 11.0f)
								{
									QCPP_RETURNG (g::vr_agtt_ref + 30);
									return;
								}
								if (__indexg < 12.0f)
								{
									QCPP_RETURNG (g::vr_agtt_ref + 33);
									return;
								}
							}
							if (__indexg < 13.0f)
							{
								QCPP_RETURNG (g::vr_agtt_ref + 36);
								return;
							}
							if (__indexg < 14.0f)
							{
								QCPP_RETURNG (g::vr_agtt_ref + 39);
								return;
							}
							if (__indexg < 15.0f)
							{
								QCPP_RETURNG (g::vr_agtt_ref + 42);
								return;
							}
							if (__indexg < 16.0f)
							{
								QCPP_RETURNG (g::vr_agtt_ref + 45);
								return;
							}
						}
						if (__indexg < 25.0f)
						{
							if (__indexg < 21.0f)
							{
								if (__indexg < 17.0f)
								{
									QCPP_RETURNG (g::vr_agtt_ref + 48);
									return;
								}
								if (__indexg < 18.0f)
								{
									QCPP_RETURNG (g::vr_agtt_ref + 51);
									return;
								}
								if (__indexg < 19.0f)
								{
									QCPP_RETURNG (g::vr_agtt_ref + 54);
									return;
								}
								if (__indexg < 20.0f)
								{
									QCPP_RETURNG (g::vr_agtt_ref + 57);
									return;
								}
							}
							if (__indexg < 21.0f)
							{
								QCPP_RETURNG (g::vr_agtt_ref + 60);
								return;
							}
							if (__indexg < 22.0f)
							{
								QCPP_RETURNG (g::vr_agtt_ref + 63);
								return;
							}
							if (__indexg < 23.0f)
							{
								QCPP_RETURNG (g::vr_agtt_ref + 66);
								return;
							}
							if (__indexg < 24.0f)
							{
								QCPP_RETURNG (g::vr_agtt_ref + 69);
								return;
							}
						}
						if (__indexg < 29.0f)
						{
							if (__indexg < 25.0f)
							{
								QCPP_RETURNG (g::vr_agtt_ref + 72);
								return;
							}
							if (__indexg < 26.0f)
							{
								QCPP_RETURNG (g::vr_agtt_ref + 75);
								return;
							}
							if (__indexg < 27.0f)
							{
								QCPP_RETURNG (g::vr_agtt_ref + 78);
								return;
							}
							if (__indexg < 28.0f)
							{
								QCPP_RETURNG (g::vr_agtt_ref + 81);
								return;
							}
						}
						if (__indexg < 29.0f)
						{
							QCPP_RETURNG (g::vr_agtt_ref + 84);
							return;
						}
						if (__indexg < 30.0f)
						{
							QCPP_RETURNG (g::vr_agtt_ref + 87);
							return;
						}
						if (__indexg < 31.0f)
						{
							QCPP_RETURNG (g::vr_agtt_ref + 90);
							return;
						}
						if (__indexg < 32.0f)
						{
							QCPP_RETURNG (g::vr_agtt_ref + 93);
							return;
						}
					}
					if (__indexg < 49.0f)
					{
						if (__indexg < 41.0f)
						{
							if (__indexg < 37.0f)
							{
								if (__indexg < 33.0f)
								{
									QCPP_RETURNG (g::vr_agtt_ref + 96);
									return;
								}
								if (__indexg < 34.0f)
								{
									QCPP_RETURNG (g::vr_agtt_ref + 99);
									return;
								}
								if (__indexg < 35.0f)
								{
									QCPP_RETURNG (g::vr_agtt_ref + 102);
									return;
								}
								if (__indexg < 36.0f)
								{
									QCPP_RETURNG (g::vr_agtt_ref + 105);
									return;
								}
							}
							if (__indexg < 37.0f)
							{
								QCPP_RETURNG (g::vr_agtt_ref + 108);
								return;
							}
							if (__indexg < 38.0f)
							{
								QCPP_RETURNG (g::vr_agtt_ref + 111);
								return;
							}
							if (__indexg < 39.0f)
							{
								QCPP_RETURNG (g::vr_agtt_ref + 114);
								return;
							}
							if (__indexg < 40.0f)
							{
								QCPP_RETURNG (g::vr_agtt_ref + 117);
								return;
							}
						}
						if (__indexg < 45.0f)
						{
							if (__indexg < 41.0f)
							{
								QCPP_RETURNG (g::vr_agtt_ref + 120);
								return;
							}
							if (__indexg < 42.0f)
							{
								QCPP_RETURNG (g::vr_agtt_ref + 123);
								return;
							}
							if (__indexg < 43.0f)
							{
								QCPP_RETURNG (g::vr_agtt_ref + 126);
								return;
							}
							if (__indexg < 44.0f)
							{
								QCPP_RETURNG (g::vr_agtt_ref + 129);
								return;
							}
						}
						if (__indexg < 45.0f)
						{
							QCPP_RETURNG (g::vr_agtt_ref + 132);
							return;
						}
						if (__indexg < 46.0f)
						{
							QCPP_RETURNG (g::vr_agtt_ref + 135);
							return;
						}
						if (__indexg < 47.0f)
						{
							QCPP_RETURNG (g::vr_agtt_ref + 138);
							return;
						}
						if (__indexg < 48.0f)
						{
							QCPP_RETURNG (g::vr_agtt_ref + 141);
							return;
						}
					}
					if (__indexg < 57.0f)
					{
						if (__indexg < 53.0f)
						{
							if (__indexg < 49.0f)
							{
								QCPP_RETURNG (g::vr_agtt_ref + 144);
								return;
							}
							if (__indexg < 50.0f)
							{
								QCPP_RETURNG (g::vr_agtt_ref + 147);
								return;
							}
							if (__indexg < 51.0f)
							{
								QCPP_RETURNG (g::vr_agtt_ref + 150);
								return;
							}
							if (__indexg < 52.0f)
							{
								QCPP_RETURNG (g::vr_agtt_ref + 153);
								return;
							}
						}
						if (__indexg < 53.0f)
						{
							QCPP_RETURNG (g::vr_agtt_ref + 156);
							return;
						}
						if (__indexg < 54.0f)
						{
							QCPP_RETURNG (g::vr_agtt_ref + 159);
							return;
						}
						if (__indexg < 55.0f)
						{
							QCPP_RETURNG (g::vr_agtt_ref + 162);
							return;
						}
						if (__indexg < 56.0f)
						{
							QCPP_RETURNG (g::vr_agtt_ref + 165);
							return;
						}
					}
					if (__indexg < 61.0f)
					{
						if (__indexg < 57.0f)
						{
							QCPP_RETURNG (g::vr_agtt_ref + 168);
							return;
						}
						if (__indexg < 58.0f)
						{
							QCPP_RETURNG (g::vr_agtt_ref + 171);
							return;
						}
						if (__indexg < 59.0f)
						{
							QCPP_RETURNG (g::vr_agtt_ref + 174);
							return;
						}
						if (__indexg < 60.0f)
						{
							QCPP_RETURNG (g::vr_agtt_ref + 177);
							return;
						}
					}
					if (__indexg < 61.0f)
					{
						QCPP_RETURNG (g::vr_agtt_ref + 180);
						return;
					}
					if (__indexg < 62.0f)
					{
						QCPP_RETURNG (g::vr_agtt_ref + 183);
						return;
					}
					if (__indexg < 63.0f)
					{
						QCPP_RETURNG (g::vr_agtt_ref + 186);
						return;
					}
					if (__indexg < 64.0f)
					{
						QCPP_RETURNG (g::vr_agtt_ref + 189);
						return;
					}
				}
				if (__indexg < 97.0f)
				{
					if (__indexg < 81.0f)
					{
						if (__indexg < 73.0f)
						{
							if (__indexg < 69.0f)
							{
								if (__indexg < 65.0f)
								{
									QCPP_RETURNG (g::vr_agtt_ref + 192);
									return;
								}
								if (__indexg < 66.0f)
								{
									QCPP_RETURNG (g::vr_agtt_ref + 195);
									return;
								}
								if (__indexg < 67.0f)
								{
									QCPP_RETURNG (g::vr_agtt_ref + 198);
									return;
								}
								if (__indexg < 68.0f)
								{
									QCPP_RETURNG (g::vr_agtt_ref + 201);
									return;
								}
							}
							if (__indexg < 69.0f)
							{
								QCPP_RETURNG (g::vr_agtt_ref + 204);
								return;
							}
							if (__indexg < 70.0f)
							{
								QCPP_RETURNG (g::vr_agtt_ref + 207);
								return;
							}
							if (__indexg < 71.0f)
							{
								QCPP_RETURNG (g::vr_agtt_ref + 210);
								return;
							}
							if (__indexg < 72.0f)
							{
								QCPP_RETURNG (g::vr_agtt_ref + 213);
								return;
							}
						}
						if (__indexg < 77.0f)
						{
							if (__indexg < 73.0f)
							{
								QCPP_RETURNG (g::vr_agtt_ref + 216);
								return;
							}
							if (__indexg < 74.0f)
							{
								QCPP_RETURNG (g::vr_agtt_ref + 219);
								return;
							}
							if (__indexg < 75.0f)
							{
								QCPP_RETURNG (g::vr_agtt_ref + 222);
								return;
							}
							if (__indexg < 76.0f)
							{
								QCPP_RETURNG (g::vr_agtt_ref + 225);
								return;
							}
						}
						if (__indexg < 77.0f)
						{
							QCPP_RETURNG (g::vr_agtt_ref + 228);
							return;
						}
						if (__indexg < 78.0f)
						{
							QCPP_RETURNG (g::vr_agtt_ref + 231);
							return;
						}
						if (__indexg < 79.0f)
						{
							QCPP_RETURNG (g::vr_agtt_ref + 234);
							return;
						}
						if (__indexg < 80.0f)
						{
							QCPP_RETURNG (g::vr_agtt_ref + 237);
							return;
						}
					}
					if (__indexg < 89.0f)
					{
						if (__indexg < 85.0f)
						{
							if (__indexg < 81.0f)
							{
								QCPP_RETURNG (g::vr_agtt_ref + 240);
								return;
							}
							if (__indexg < 82.0f)
							{
								QCPP_RETURNG (g::vr_agtt_ref + 243);
								return;
							}
							if (__indexg < 83.0f)
							{
								QCPP_RETURNG (g::vr_agtt_ref + 246);
								return;
							}
							if (__indexg < 84.0f)
							{
								QCPP_RETURNG (g::vr_agtt_ref + 249);
								return;
							}
						}
						if (__indexg < 85.0f)
						{
							QCPP_RETURNG (g::vr_agtt_ref + 252);
							return;
						}
						if (__indexg < 86.0f)
						{
							QCPP_RETURNG (g::vr_agtt_ref + 255);
							return;
						}
						if (__indexg < 87.0f)
						{
							QCPP_RETURNG (g::vr_agtt_ref + 258);
							return;
						}
						if (__indexg < 88.0f)
						{
							QCPP_RETURNG (g::vr_agtt_ref + 261);
							return;
						}
					}
					if (__indexg < 93.0f)
					{
						if (__indexg < 89.0f)
						{
							QCPP_RETURNG (g::vr_agtt_ref + 264);
							return;
						}
						if (__indexg < 90.0f)
						{
							QCPP_RETURNG (g::vr_agtt_ref + 267);
							return;
						}
						if (__indexg < 91.0f)
						{
							QCPP_RETURNG (g::vr_agtt_ref + 270);
							return;
						}
						if (__indexg < 92.0f)
						{
							QCPP_RETURNG (g::vr_agtt_ref + 273);
							return;
						}
					}
					if (__indexg < 93.0f)
					{
						QCPP_RETURNG (g::vr_agtt_ref + 276);
						return;
					}
					if (__indexg < 94.0f)
					{
						QCPP_RETURNG (g::vr_agtt_ref + 279);
						return;
					}
					if (__indexg < 95.0f)
					{
						QCPP_RETURNG (g::vr_agtt_ref + 282);
						return;
					}
					if (__indexg < 96.0f)
					{
						QCPP_RETURNG (g::vr_agtt_ref + 285);
						return;
					}
				}
				if (__indexg < 113.0f)
				{
					if (__indexg < 105.0f)
					{
						if (__indexg < 101.0f)
						{
							if (__indexg < 97.0f)
							{
								QCPP_RETURNG (g::vr_agtt_ref + 288);
								return;
							}
							if (__indexg < 98.0f)
							{
								QCPP_RETURNG (g::vr_agtt_ref + 291);
								return;
							}
							if (__indexg < 99.0f)
							{
								QCPP_RETURNG (g::vr_agtt_ref + 294);
								return;
							}
							if (__indexg < 100.0f)
							{
								QCPP_RETURNG (g::vr_agtt_ref + 297);
								return;
							}
						}
						if (__indexg < 101.0f)
						{
							QCPP_RETURNG (g::vr_agtt_ref + 300);
							return;
						}
						if (__indexg < 102.0f)
						{
							QCPP_RETURNG (g::vr_agtt_ref + 303);
							return;
						}
						if (__indexg < 103.0f)
						{
							QCPP_RETURNG (g::vr_agtt_ref + 306);
							return;
						}
						if (__indexg < 104.0f)
						{
							QCPP_RETURNG (g::vr_agtt_ref + 309);
							return;
						}
					}
					if (__indexg < 109.0f)
					{
						if (__indexg < 105.0f)
						{
							QCPP_RETURNG (g::vr_agtt_ref + 312);
							return;
						}
						if (__indexg < 106.0f)
						{
							QCPP_RETURNG (g::vr_agtt_ref + 315);
							return;
						}
						if (__indexg < 107.0f)
						{
							QCPP_RETURNG (g::vr_agtt_ref + 318);
							return;
						}
						if (__indexg < 108.0f)
						{
							QCPP_RETURNG (g::vr_agtt_ref + 321);
							return;
						}
					}
					if (__indexg < 109.0f)
					{
						QCPP_RETURNG (g::vr_agtt_ref + 324);
						return;
					}
					if (__indexg < 110.0f)
					{
						QCPP_RETURNG (g::vr_agtt_ref + 327);
						return;
					}
					if (__indexg < 111.0f)
					{
						QCPP_RETURNG (g::vr_agtt_ref + 330);
						return;
					}
					if (__indexg < 112.0f)
					{
						QCPP_RETURNG (g::vr_agtt_ref + 333);
						return;
					}
				}
				if (__indexg < 121.0f)
				{
					if (__indexg < 117.0f)
					{
						if (__indexg < 113.0f)
						{
							QCPP_RETURNG (g::vr_agtt_ref + 336);
							return;
						}
						if (__indexg < 114.0f)
						{
							QCPP_RETURNG (g::vr_agtt_ref + 339);
							return;
						}
						if (__indexg < 115.0f)
						{
							QCPP_RETURNG (g::vr_agtt_ref + 342);
							return;
						}
						if (__indexg < 116.0f)
						{
							QCPP_RETURNG (g::vr_agtt_ref + 345);
							return;
						}
					}
					if (__indexg < 117.0f)
					{
						QCPP_RETURNG (g::vr_agtt_ref + 348);
						return;
					}
					if (__indexg < 118.0f)
					{
						QCPP_RETURNG (g::vr_agtt_ref + 351);
						return;
					}
					if (__indexg < 119.0f)
					{
						QCPP_RETURNG (g::vr_agtt_ref + 354);
						return;
					}
					if (__indexg < 120.0f)
					{
						QCPP_RETURNG (g::vr_agtt_ref + 357);
						return;
					}
				}
				if (__indexg < 125.0f)
				{
					if (__indexg < 121.0f)
					{
						QCPP_RETURNG (g::vr_agtt_ref + 360);
						return;
					}
					if (__indexg < 122.0f)
					{
						QCPP_RETURNG (g::vr_agtt_ref + 363);
						return;
					}
					if (__indexg < 123.0f)
					{
						QCPP_RETURNG (g::vr_agtt_ref + 366);
						return;
					}
					if (__indexg < 124.0f)
					{
						QCPP_RETURNG (g::vr_agtt_ref + 369);
						return;
					}
				}
				if (__indexg < 125.0f)
				{
					QCPP_RETURNG (g::vr_agtt_ref + 372);
					return;
				}
				if (__indexg < 126.0f)
				{
					QCPP_RETURNG (g::vr_agtt_ref + 375);
					return;
				}
				if (__indexg < 127.0f)
				{
					QCPP_RETURNG (g::vr_agtt_ref + 378);
					return;
				}
				if (__indexg < 128.0f)
				{
					QCPP_RETURNG (g::vr_agtt_ref + 381);
					return;
				}
			}
			if (__indexg < 193.0f)
			{
				if (__indexg < 161.0f)
				{
					if (__indexg < 145.0f)
					{
						if (__indexg < 137.0f)
						{
							if (__indexg < 133.0f)
							{
								if (__indexg < 129.0f)
								{
									QCPP_RETURNG (g::vr_agtt_ref + 384);
									return;
								}
								if (__indexg < 130.0f)
								{
									QCPP_RETURNG (g::vr_agtt_ref + 387);
									return;
								}
								if (__indexg < 131.0f)
								{
									QCPP_RETURNG (g::vr_agtt_ref + 390);
									return;
								}
								if (__indexg < 132.0f)
								{
									QCPP_RETURNG (g::vr_agtt_ref + 393);
									return;
								}
							}
							if (__indexg < 133.0f)
							{
								QCPP_RETURNG (g::vr_agtt_ref + 396);
								return;
							}
							if (__indexg < 134.0f)
							{
								QCPP_RETURNG (g::vr_agtt_ref + 399);
								return;
							}
							if (__indexg < 135.0f)
							{
								QCPP_RETURNG (g::vr_agtt_ref + 402);
								return;
							}
							if (__indexg < 136.0f)
							{
								QCPP_RETURNG (g::vr_agtt_ref + 405);
								return;
							}
						}
						if (__indexg < 141.0f)
						{
							if (__indexg < 137.0f)
							{
								QCPP_RETURNG (g::vr_agtt_ref + 408);
								return;
							}
							if (__indexg < 138.0f)
							{
								QCPP_RETURNG (g::vr_agtt_ref + 411);
								return;
							}
							if (__indexg < 139.0f)
							{
								QCPP_RETURNG (g::vr_agtt_ref + 414);
								return;
							}
							if (__indexg < 140.0f)
							{
								QCPP_RETURNG (g::vr_agtt_ref + 417);
								return;
							}
						}
						if (__indexg < 141.0f)
						{
							QCPP_RETURNG (g::vr_agtt_ref + 420);
							return;
						}
						if (__indexg < 142.0f)
						{
							QCPP_RETURNG (g::vr_agtt_ref + 423);
							return;
						}
						if (__indexg < 143.0f)
						{
							QCPP_RETURNG (g::vr_agtt_ref + 426);
							return;
						}
						if (__indexg < 144.0f)
						{
							QCPP_RETURNG (g::vr_agtt_ref + 429);
							return;
						}
					}
					if (__indexg < 153.0f)
					{
						if (__indexg < 149.0f)
						{
							if (__indexg < 145.0f)
							{
								QCPP_RETURNG (g::vr_agtt_ref + 432);
								return;
							}
							if (__indexg < 146.0f)
							{
								QCPP_RETURNG (g::vr_agtt_ref + 435);
								return;
							}
							if (__indexg < 147.0f)
							{
								QCPP_RETURNG (g::vr_agtt_ref + 438);
								return;
							}
							if (__indexg < 148.0f)
							{
								QCPP_RETURNG (g::vr_agtt_ref + 441);
								return;
							}
						}
						if (__indexg < 149.0f)
						{
							QCPP_RETURNG (g::vr_agtt_ref + 444);
							return;
						}
						if (__indexg < 150.0f)
						{
							QCPP_RETURNG (g::vr_agtt_ref + 447);
							return;
						}
						if (__indexg < 151.0f)
						{
							QCPP_RETURNG (g::vr_agtt_ref + 450);
							return;
						}
						if (__indexg < 152.0f)
						{
							QCPP_RETURNG (g::vr_agtt_ref + 453);
							return;
						}
					}
					if (__indexg < 157.0f)
					{
						if (__indexg < 153.0f)
						{
							QCPP_RETURNG (g::vr_agtt_ref + 456);
							return;
						}
						if (__indexg < 154.0f)
						{
							QCPP_RETURNG (g::vr_agtt_ref + 459);
							return;
						}
						if (__indexg < 155.0f)
						{
							QCPP_RETURNG (g::vr_agtt_ref + 462);
							return;
						}
						if (__indexg < 156.0f)
						{
							QCPP_RETURNG (g::vr_agtt_ref + 465);
							return;
						}
					}
					if (__indexg < 157.0f)
					{
						QCPP_RETURNG (g::vr_agtt_ref + 468);
						return;
					}
					if (__indexg < 158.0f)
					{
						QCPP_RETURNG (g::vr_agtt_ref + 471);
						return;
					}
					if (__indexg < 159.0f)
					{
						QCPP_RETURNG (g::vr_agtt_ref + 474);
						return;
					}
					if (__indexg < 160.0f)
					{
						QCPP_RETURNG (g::vr_agtt_ref + 477);
						return;
					}
				}
				if (__indexg < 177.0f)
				{
					if (__indexg < 169.0f)
					{
						if (__indexg < 165.0f)
						{
							if (__indexg < 161.0f)
							{
								QCPP_RETURNG (g::vr_agtt_ref + 480);
								return;
							}
							if (__indexg < 162.0f)
							{
								QCPP_RETURNG (g::vr_agtt_ref + 483);
								return;
							}
							if (__indexg < 163.0f)
							{
								QCPP_RETURNG (g::vr_agtt_ref + 486);
								return;
							}
							if (__indexg < 164.0f)
							{
								QCPP_RETURNG (g::vr_agtt_ref + 489);
								return;
							}
						}
						if (__indexg < 165.0f)
						{
							QCPP_RETURNG (g::vr_agtt_ref + 492);
							return;
						}
						if (__indexg < 166.0f)
						{
							QCPP_RETURNG (g::vr_agtt_ref + 495);
							return;
						}
						if (__indexg < 167.0f)
						{
							QCPP_RETURNG (g::vr_agtt_ref + 498);
							return;
						}
						if (__indexg < 168.0f)
						{
							QCPP_RETURNG (g::vr_agtt_ref + 501);
							return;
						}
					}
					if (__indexg < 173.0f)
					{
						if (__indexg < 169.0f)
						{
							QCPP_RETURNG (g::vr_agtt_ref + 504);
							return;
						}
						if (__indexg < 170.0f)
						{
							QCPP_RETURNG (g::vr_agtt_ref + 507);
							return;
						}
						if (__indexg < 171.0f)
						{
							QCPP_RETURNG (g::vr_agtt_ref + 510);
							return;
						}
						if (__indexg < 172.0f)
						{
							QCPP_RETURNG (g::vr_agtt_ref + 513);
							return;
						}
					}
					if (__indexg < 173.0f)
					{
						QCPP_RETURNG (g::vr_agtt_ref + 516);
						return;
					}
					if (__indexg < 174.0f)
					{
						QCPP_RETURNG (g::vr_agtt_ref + 519);
						return;
					}
					if (__indexg < 175.0f)
					{
						QCPP_RETURNG (g::vr_agtt_ref + 522);
						return;
					}
					if (__indexg < 176.0f)
					{
						QCPP_RETURNG (g::vr_agtt_ref + 525);
						return;
					}
				}
				if (__indexg < 185.0f)
				{
					if (__indexg < 181.0f)
					{
						if (__indexg < 177.0f)
						{
							QCPP_RETURNG (g::vr_agtt_ref + 528);
							return;
						}
						if (__indexg < 178.0f)
						{
							QCPP_RETURNG (g::vr_agtt_ref + 531);
							return;
						}
						if (__indexg < 179.0f)
						{
							QCPP_RETURNG (g::vr_agtt_ref + 534);
							return;
						}
						if (__indexg < 180.0f)
						{
							QCPP_RETURNG (g::vr_agtt_ref + 537);
							return;
						}
					}
					if (__indexg < 181.0f)
					{
						QCPP_RETURNG (g::vr_agtt_ref + 540);
						return;
					}
					if (__indexg < 182.0f)
					{
						QCPP_RETURNG (g::vr_agtt_ref + 543);
						return;
					}
					if (__indexg < 183.0f)
					{
						QCPP_RETURNG (g::vr_agtt_ref + 546);
						return;
					}
					if (__indexg < 184.0f)
					{
						QCPP_RETURNG (g::vr_agtt_ref + 549);
						return;
					}
				}
				if (__indexg < 189.0f)
				{
					if (__indexg < 185.0f)
					{
						QCPP_RETURNG (g::vr_agtt_ref + 552);
						return;
					}
					if (__indexg < 186.0f)
					{
						QCPP_RETURNG (g::vr_agtt_ref + 555);
						return;
					}
					if (__indexg < 187.0f)
					{
						QCPP_RETURNG (g::vr_agtt_ref + 558);
						return;
					}
					if (__indexg < 188.0f)
					{
						QCPP_RETURNG (g::vr_agtt_ref + 561);
						return;
					}
				}
				if (__indexg < 189.0f)
				{
					QCPP_RETURNG (g::vr_agtt_ref + 564);
					return;
				}
				if (__indexg < 190.0f)
				{
					QCPP_RETURNG (g::vr_agtt_ref + 567);
					return;
				}
				if (__indexg < 191.0f)
				{
					QCPP_RETURNG (g::vr_agtt_ref + 570);
					return;
				}
				if (__indexg < 192.0f)
				{
					QCPP_RETURNG (g::vr_agtt_ref + 573);
					return;
				}
			}
			if (__indexg < 225.0f)
			{
				if (__indexg < 209.0f)
				{
					if (__indexg < 201.0f)
					{
						if (__indexg < 197.0f)
						{
							if (__indexg < 193.0f)
							{
								QCPP_RETURNG (g::vr_agtt_ref + 576);
								return;
							}
							if (__indexg < 194.0f)
							{
								QCPP_RETURNG (g::vr_agtt_ref + 579);
								return;
							}
							if (__indexg < 195.0f)
							{
								QCPP_RETURNG (g::vr_agtt_ref + 582);
								return;
							}
							if (__indexg < 196.0f)
							{
								QCPP_RETURNG (g::vr_agtt_ref + 585);
								return;
							}
						}
						if (__indexg < 197.0f)
						{
							QCPP_RETURNG (g::vr_agtt_ref + 588);
							return;
						}
						if (__indexg < 198.0f)
						{
							QCPP_RETURNG (g::vr_agtt_ref + 591);
							return;
						}
						if (__indexg < 199.0f)
						{
							QCPP_RETURNG (g::vr_agtt_ref + 594);
							return;
						}
						if (__indexg < 200.0f)
						{
							QCPP_RETURNG (g::vr_agtt_ref + 597);
							return;
						}
					}
					if (__indexg < 205.0f)
					{
						if (__indexg < 201.0f)
						{
							QCPP_RETURNG (g::vr_agtt_ref + 600);
							return;
						}
						if (__indexg < 202.0f)
						{
							QCPP_RETURNG (g::vr_agtt_ref + 603);
							return;
						}
						if (__indexg < 203.0f)
						{
							QCPP_RETURNG (g::vr_agtt_ref + 606);
							return;
						}
						if (__indexg < 204.0f)
						{
							QCPP_RETURNG (g::vr_agtt_ref + 609);
							return;
						}
					}
					if (__indexg < 205.0f)
					{
						QCPP_RETURNG (g::vr_agtt_ref + 612);
						return;
					}
					if (__indexg < 206.0f)
					{
						QCPP_RETURNG (g::vr_agtt_ref + 615);
						return;
					}
					if (__indexg < 207.0f)
					{
						QCPP_RETURNG (g::vr_agtt_ref + 618);
						return;
					}
					if (__indexg < 208.0f)
					{
						QCPP_RETURNG (g::vr_agtt_ref + 621);
						return;
					}
				}
				if (__indexg < 217.0f)
				{
					if (__indexg < 213.0f)
					{
						if (__indexg < 209.0f)
						{
							QCPP_RETURNG (g::vr_agtt_ref + 624);
							return;
						}
						if (__indexg < 210.0f)
						{
							QCPP_RETURNG (g::vr_agtt_ref + 627);
							return;
						}
						if (__indexg < 211.0f)
						{
							QCPP_RETURNG (g::vr_agtt_ref + 630);
							return;
						}
						if (__indexg < 212.0f)
						{
							QCPP_RETURNG (g::vr_agtt_ref + 633);
							return;
						}
					}
					if (__indexg < 213.0f)
					{
						QCPP_RETURNG (g::vr_agtt_ref + 636);
						return;
					}
					if (__indexg < 214.0f)
					{
						QCPP_RETURNG (g::vr_agtt_ref + 639);
						return;
					}
					if (__indexg < 215.0f)
					{
						QCPP_RETURNG (g::vr_agtt_ref + 642);
						return;
					}
					if (__indexg < 216.0f)
					{
						QCPP_RETURNG (g::vr_agtt_ref + 645);
						return;
					}
				}
				if (__indexg < 221.0f)
				{
					if (__indexg < 217.0f)
					{
						QCPP_RETURNG (g::vr_agtt_ref + 648);
						return;
					}
					if (__indexg < 218.0f)
					{
						QCPP_RETURNG (g::vr_agtt_ref + 651);
						return;
					}
					if (__indexg < 219.0f)
					{
						QCPP_RETURNG (g::vr_agtt_ref + 654);
						return;
					}
					if (__indexg < 220.0f)
					{
						QCPP_RETURNG (g::vr_agtt_ref + 657);
						return;
					}
				}
				if (__indexg < 221.0f)
				{
					QCPP_RETURNG (g::vr_agtt_ref + 660);
					return;
				}
				if (__indexg < 222.0f)
				{
					QCPP_RETURNG (g::vr_agtt_ref + 663);
					return;
				}
				if (__indexg < 223.0f)
				{
					QCPP_RETURNG (g::vr_agtt_ref + 666);
					return;
				}
				if (__indexg < 224.0f)
				{
					QCPP_RETURNG (g::vr_agtt_ref + 669);
					return;
				}
			}
			if (__indexg < 241.0f)
			{
				if (__indexg < 233.0f)
				{
					if (__indexg < 229.0f)
					{
						if (__indexg < 225.0f)
						{
							QCPP_RETURNG (g::vr_agtt_ref + 672);
							return;
						}
						if (__indexg < 226.0f)
						{
							QCPP_RETURNG (g::vr_agtt_ref + 675);
							return;
						}
						if (__indexg < 227.0f)
						{
							QCPP_RETURNG (g::vr_agtt_ref + 678);
							return;
						}
						if (__indexg < 228.0f)
						{
							QCPP_RETURNG (g::vr_agtt_ref + 681);
							return;
						}
					}
					if (__indexg < 229.0f)
					{
						QCPP_RETURNG (g::vr_agtt_ref + 684);
						return;
					}
					if (__indexg < 230.0f)
					{
						QCPP_RETURNG (g::vr_agtt_ref + 687);
						return;
					}
					if (__indexg < 231.0f)
					{
						QCPP_RETURNG (g::vr_agtt_ref + 690);
						return;
					}
					if (__indexg < 232.0f)
					{
						QCPP_RETURNG (g::vr_agtt_ref + 693);
						return;
					}
				}
				if (__indexg < 237.0f)
				{
					if (__indexg < 233.0f)
					{
						QCPP_RETURNG (g::vr_agtt_ref + 696);
						return;
					}
					if (__indexg < 234.0f)
					{
						QCPP_RETURNG (g::vr_agtt_ref + 699);
						return;
					}
					if (__indexg < 235.0f)
					{
						QCPP_RETURNG (g::vr_agtt_ref + 702);
						return;
					}
					if (__indexg < 236.0f)
					{
						QCPP_RETURNG (g::vr_agtt_ref + 705);
						return;
					}
				}
				if (__indexg < 237.0f)
				{
					QCPP_RETURNG (g::vr_agtt_ref + 708);
					return;
				}
				if (__indexg < 238.0f)
				{
					QCPP_RETURNG (g::vr_agtt_ref + 711);
					return;
				}
				if (__indexg < 239.0f)
				{
					QCPP_RETURNG (g::vr_agtt_ref + 714);
					return;
				}
				if (__indexg < 240.0f)
				{
					QCPP_RETURNG (g::vr_agtt_ref + 717);
					return;
				}
			}
			if (__indexg < 249.0f)
			{
				if (__indexg < 245.0f)
				{
					if (__indexg < 241.0f)
					{
						QCPP_RETURNG (g::vr_agtt_ref + 720);
						return;
					}
					if (__indexg < 242.0f)
					{
						QCPP_RETURNG (g::vr_agtt_ref + 723);
						return;
					}
					if (__indexg < 243.0f)
					{
						QCPP_RETURNG (g::vr_agtt_ref + 726);
						return;
					}
					if (__indexg < 244.0f)
					{
						QCPP_RETURNG (g::vr_agtt_ref + 729);
						return;
					}
				}
				if (__indexg < 245.0f)
				{
					QCPP_RETURNG (g::vr_agtt_ref + 732);
					return;
				}
				if (__indexg < 246.0f)
				{
					QCPP_RETURNG (g::vr_agtt_ref + 735);
					return;
				}
				if (__indexg < 247.0f)
				{
					QCPP_RETURNG (g::vr_agtt_ref + 738);
					return;
				}
				if (__indexg < 248.0f)
				{
					QCPP_RETURNG (g::vr_agtt_ref + 741);
					return;
				}
			}
			if (__indexg < 253.0f)
			{
				if (__indexg < 249.0f)
				{
					QCPP_RETURNG (g::vr_agtt_ref + 744);
					return;
				}
				if (__indexg < 250.0f)
				{
					QCPP_RETURNG (g::vr_agtt_ref + 747);
					return;
				}
				if (__indexg < 251.0f)
				{
					QCPP_RETURNG (g::vr_agtt_ref + 750);
					return;
				}
				if (__indexg < 252.0f)
				{
					QCPP_RETURNG (g::vr_agtt_ref + 753);
					return;
				}
			}
			if (__indexg < 253.0f)
			{
				QCPP_RETURNG (g::vr_agtt_ref + 756);
				return;
			}
			if (__indexg < 254.0f)
			{
				QCPP_RETURNG (g::vr_agtt_ref + 759);
				return;
			}
			if (__indexg < 255.0f)
			{
				QCPP_RETURNG (g::vr_agtt_ref + 762);
				return;
			}
			if (__indexg < 256.0f)
			{
				QCPP_RETURNG (g::vr_agtt_ref + 765);
				return;
			}
		}
		if (__indexg < 385.0f)
		{
			if (__indexg < 321.0f)
			{
				if (__indexg < 289.0f)
				{
					if (__indexg < 273.0f)
					{
						if (__indexg < 265.0f)
						{
							if (__indexg < 261.0f)
							{
								if (__indexg < 257.0f)
								{
									QCPP_RETURNG (g::vr_agtt_ref + 768);
									return;
								}
								if (__indexg < 258.0f)
								{
									QCPP_RETURNG (g::vr_agtt_ref + 771);
									return;
								}
								if (__indexg < 259.0f)
								{
									QCPP_RETURNG (g::vr_agtt_ref + 774);
									return;
								}
								if (__indexg < 260.0f)
								{
									QCPP_RETURNG (g::vr_agtt_ref + 777);
									return;
								}
							}
							if (__indexg < 261.0f)
							{
								QCPP_RETURNG (g::vr_agtt_ref + 780);
								return;
							}
							if (__indexg < 262.0f)
							{
								QCPP_RETURNG (g::vr_agtt_ref + 783);
								return;
							}
							if (__indexg < 263.0f)
							{
								QCPP_RETURNG (g::vr_agtt_ref + 786);
								return;
							}
							if (__indexg < 264.0f)
							{
								QCPP_RETURNG (g::vr_agtt_ref + 789);
								return;
							}
						}
						if (__indexg < 269.0f)
						{
							if (__indexg < 265.0f)
							{
								QCPP_RETURNG (g::vr_agtt_ref + 792);
								return;
							}
							if (__indexg < 266.0f)
							{
								QCPP_RETURNG (g::vr_agtt_ref + 795);
								return;
							}
							if (__indexg < 267.0f)
							{
								QCPP_RETURNG (g::vr_agtt_ref + 798);
								return;
							}
							if (__indexg < 268.0f)
							{
								QCPP_RETURNG (g::vr_agtt_ref + 801);
								return;
							}
						}
						if (__indexg < 269.0f)
						{
							QCPP_RETURNG (g::vr_agtt_ref + 804);
							return;
						}
						if (__indexg < 270.0f)
						{
							QCPP_RETURNG (g::vr_agtt_ref + 807);
							return;
						}
						if (__indexg < 271.0f)
						{
							QCPP_RETURNG (g::vr_agtt_ref + 810);
							return;
						}
						if (__indexg < 272.0f)
						{
							QCPP_RETURNG (g::vr_agtt_ref + 813);
							return;
						}
					}
					if (__indexg < 281.0f)
					{
						if (__indexg < 277.0f)
						{
							if (__indexg < 273.0f)
							{
								QCPP_RETURNG (g::vr_agtt_ref + 816);
								return;
							}
							if (__indexg < 274.0f)
							{
								QCPP_RETURNG (g::vr_agtt_ref + 819);
								return;
							}
							if (__indexg < 275.0f)
							{
								QCPP_RETURNG (g::vr_agtt_ref + 822);
								return;
							}
							if (__indexg < 276.0f)
							{
								QCPP_RETURNG (g::vr_agtt_ref + 825);
								return;
							}
						}
						if (__indexg < 277.0f)
						{
							QCPP_RETURNG (g::vr_agtt_ref + 828);
							return;
						}
						if (__indexg < 278.0f)
						{
							QCPP_RETURNG (g::vr_agtt_ref + 831);
							return;
						}
						if (__indexg < 279.0f)
						{
							QCPP_RETURNG (g::vr_agtt_ref + 834);
							return;
						}
						if (__indexg < 280.0f)
						{
							QCPP_RETURNG (g::vr_agtt_ref + 837);
							return;
						}
					}
					if (__indexg < 285.0f)
					{
						if (__indexg < 281.0f)
						{
							QCPP_RETURNG (g::vr_agtt_ref + 840);
							return;
						}
						if (__indexg < 282.0f)
						{
							QCPP_RETURNG (g::vr_agtt_ref + 843);
							return;
						}
						if (__indexg < 283.0f)
						{
							QCPP_RETURNG (g::vr_agtt_ref + 846);
							return;
						}
						if (__indexg < 284.0f)
						{
							QCPP_RETURNG (g::vr_agtt_ref + 849);
							return;
						}
					}
					if (__indexg < 285.0f)
					{
						QCPP_RETURNG (g::vr_agtt_ref + 852);
						return;
					}
					if (__indexg < 286.0f)
					{
						QCPP_RETURNG (g::vr_agtt_ref + 855);
						return;
					}
					if (__indexg < 287.0f)
					{
						QCPP_RETURNG (g::vr_agtt_ref + 858);
						return;
					}
					if (__indexg < 288.0f)
					{
						QCPP_RETURNG (g::vr_agtt_ref + 861);
						return;
					}
				}
				if (__indexg < 305.0f)
				{
					if (__indexg < 297.0f)
					{
						if (__indexg < 293.0f)
						{
							if (__indexg < 289.0f)
							{
								QCPP_RETURNG (g::vr_agtt_ref + 864);
								return;
							}
							if (__indexg < 290.0f)
							{
								QCPP_RETURNG (g::vr_agtt_ref + 867);
								return;
							}
							if (__indexg < 291.0f)
							{
								QCPP_RETURNG (g::vr_agtt_ref + 870);
								return;
							}
							if (__indexg < 292.0f)
							{
								QCPP_RETURNG (g::vr_agtt_ref + 873);
								return;
							}
						}
						if (__indexg < 293.0f)
						{
							QCPP_RETURNG (g::vr_agtt_ref + 876);
							return;
						}
						if (__indexg < 294.0f)
						{
							QCPP_RETURNG (g::vr_agtt_ref + 879);
							return;
						}
						if (__indexg < 295.0f)
						{
							QCPP_RETURNG (g::vr_agtt_ref + 882);
							return;
						}
						if (__indexg < 296.0f)
						{
							QCPP_RETURNG (g::vr_agtt_ref + 885);
							return;
						}
					}
					if (__indexg < 301.0f)
					{
						if (__indexg < 297.0f)
						{
							QCPP_RETURNG (g::vr_agtt_ref + 888);
							return;
						}
						if (__indexg < 298.0f)
						{
							QCPP_RETURNG (g::vr_agtt_ref + 891);
							return;
						}
						if (__indexg < 299.0f)
						{
							QCPP_RETURNG (g::vr_agtt_ref + 894);
							return;
						}
						if (__indexg < 300.0f)
						{
							QCPP_RETURNG (g::vr_agtt_ref + 897);
							return;
						}
					}
					if (__indexg < 301.0f)
					{
						QCPP_RETURNG (g::vr_agtt_ref + 900);
						return;
					}
					if (__indexg < 302.0f)
					{
						QCPP_RETURNG (g::vr_agtt_ref + 903);
						return;
					}
					if (__indexg < 303.0f)
					{
						QCPP_RETURNG (g::vr_agtt_ref + 906);
						return;
					}
					if (__indexg < 304.0f)
					{
						QCPP_RETURNG (g::vr_agtt_ref + 909);
						return;
					}
				}
				if (__indexg < 313.0f)
				{
					if (__indexg < 309.0f)
					{
						if (__indexg < 305.0f)
						{
							QCPP_RETURNG (g::vr_agtt_ref + 912);
							return;
						}
						if (__indexg < 306.0f)
						{
							QCPP_RETURNG (g::vr_agtt_ref + 915);
							return;
						}
						if (__indexg < 307.0f)
						{
							QCPP_RETURNG (g::vr_agtt_ref + 918);
							return;
						}
						if (__indexg < 308.0f)
						{
							QCPP_RETURNG (g::vr_agtt_ref + 921);
							return;
						}
					}
					if (__indexg < 309.0f)
					{
						QCPP_RETURNG (g::vr_agtt_ref + 924);
						return;
					}
					if (__indexg < 310.0f)
					{
						QCPP_RETURNG (g::vr_agtt_ref + 927);
						return;
					}
					if (__indexg < 311.0f)
					{
						QCPP_RETURNG (g::vr_agtt_ref + 930);
						return;
					}
					if (__indexg < 312.0f)
					{
						QCPP_RETURNG (g::vr_agtt_ref + 933);
						return;
					}
				}
				if (__indexg < 317.0f)
				{
					if (__indexg < 313.0f)
					{
						QCPP_RETURNG (g::vr_agtt_ref + 936);
						return;
					}
					if (__indexg < 314.0f)
					{
						QCPP_RETURNG (g::vr_agtt_ref + 939);
						return;
					}
					if (__indexg < 315.0f)
					{
						QCPP_RETURNG (g::vr_agtt_ref + 942);
						return;
					}
					if (__indexg < 316.0f)
					{
						QCPP_RETURNG (g::vr_agtt_ref + 945);
						return;
					}
				}
				if (__indexg < 317.0f)
				{
					QCPP_RETURNG (g::vr_agtt_ref + 948);
					return;
				}
				if (__indexg < 318.0f)
				{
					QCPP_RETURNG (g::vr_agtt_ref + 951);
					return;
				}
				if (__indexg < 319.0f)
				{
					QCPP_RETURNG (g::vr_agtt_ref + 954);
					return;
				}
				if (__indexg < 320.0f)
				{
					QCPP_RETURNG (g::vr_agtt_ref + 957);
					return;
				}
			}
			if (__indexg < 353.0f)
			{
				if (__indexg < 337.0f)
				{
					if (__indexg < 329.0f)
					{
						if (__indexg < 325.0f)
						{
							if (__indexg < 321.0f)
							{
								QCPP_RETURNG (g::vr_agtt_ref + 960);
								return;
							}
							if (__indexg < 322.0f)
							{
								QCPP_RETURNG (g::vr_agtt_ref + 963);
								return;
							}
							if (__indexg < 323.0f)
							{
								QCPP_RETURNG (g::vr_agtt_ref + 966);
								return;
							}
							if (__indexg < 324.0f)
							{
								QCPP_RETURNG (g::vr_agtt_ref + 969);
								return;
							}
						}
						if (__indexg < 325.0f)
						{
							QCPP_RETURNG (g::vr_agtt_ref + 972);
							return;
						}
						if (__indexg < 326.0f)
						{
							QCPP_RETURNG (g::vr_agtt_ref + 975);
							return;
						}
						if (__indexg < 327.0f)
						{
							QCPP_RETURNG (g::vr_agtt_ref + 978);
							return;
						}
						if (__indexg < 328.0f)
						{
							QCPP_RETURNG (g::vr_agtt_ref + 981);
							return;
						}
					}
					if (__indexg < 333.0f)
					{
						if (__indexg < 329.0f)
						{
							QCPP_RETURNG (g::vr_agtt_ref + 984);
							return;
						}
						if (__indexg < 330.0f)
						{
							QCPP_RETURNG (g::vr_agtt_ref + 987);
							return;
						}
						if (__indexg < 331.0f)
						{
							QCPP_RETURNG (g::vr_agtt_ref + 990);
							return;
						}
						if (__indexg < 332.0f)
						{
							QCPP_RETURNG (g::vr_agtt_ref + 993);
							return;
						}
					}
					if (__indexg < 333.0f)
					{
						QCPP_RETURNG (g::vr_agtt_ref + 996);
						return;
					}
					if (__indexg < 334.0f)
					{
						QCPP_RETURNG (g::vr_agtt_ref + 999);
						return;
					}
					if (__indexg < 335.0f)
					{
						QCPP_RETURNG (g::vr_agtt_ref + 1002);
						return;
					}
					if (__indexg < 336.0f)
					{
						QCPP_RETURNG (g::vr_agtt_ref + 1005);
						return;
					}
				}
				if (__indexg < 345.0f)
				{
					if (__indexg < 341.0f)
					{
						if (__indexg < 337.0f)
						{
							QCPP_RETURNG (g::vr_agtt_ref + 1008);
							return;
						}
						if (__indexg < 338.0f)
						{
							QCPP_RETURNG (g::vr_agtt_ref + 1011);
							return;
						}
						if (__indexg < 339.0f)
						{
							QCPP_RETURNG (g::vr_agtt_ref + 1014);
							return;
						}
						if (__indexg < 340.0f)
						{
							QCPP_RETURNG (g::vr_agtt_ref + 1017);
							return;
						}
					}
					if (__indexg < 341.0f)
					{
						QCPP_RETURNG (g::vr_agtt_ref + 1020);
						return;
					}
					if (__indexg < 342.0f)
					{
						QCPP_RETURNG (g::vr_agtt_ref + 1023);
						return;
					}
					if (__indexg < 343.0f)
					{
						QCPP_RETURNG (g::vr_agtt_ref + 1026);
						return;
					}
					if (__indexg < 344.0f)
					{
						QCPP_RETURNG (g::vr_agtt_ref + 1029);
						return;
					}
				}
				if (__indexg < 349.0f)
				{
					if (__indexg < 345.0f)
					{
						QCPP_RETURNG (g::vr_agtt_ref + 1032);
						return;
					}
					if (__indexg < 346.0f)
					{
						QCPP_RETURNG (g::vr_agtt_ref + 1035);
						return;
					}
					if (__indexg < 347.0f)
					{
						QCPP_RETURNG (g::vr_agtt_ref + 1038);
						return;
					}
					if (__indexg < 348.0f)
					{
						QCPP_RETURNG (g::vr_agtt_ref + 1041);
						return;
					}
				}
				if (__indexg < 349.0f)
				{
					QCPP_RETURNG (g::vr_agtt_ref + 1044);
					return;
				}
				if (__indexg < 350.0f)
				{
					QCPP_RETURNG (g::vr_agtt_ref + 1047);
					return;
				}
				if (__indexg < 351.0f)
				{
					QCPP_RETURNG (g::vr_agtt_ref + 1050);
					return;
				}
				if (__indexg < 352.0f)
				{
					QCPP_RETURNG (g::vr_agtt_ref + 1053);
					return;
				}
			}
			if (__indexg < 369.0f)
			{
				if (__indexg < 361.0f)
				{
					if (__indexg < 357.0f)
					{
						if (__indexg < 353.0f)
						{
							QCPP_RETURNG (g::vr_agtt_ref + 1056);
							return;
						}
						if (__indexg < 354.0f)
						{
							QCPP_RETURNG (g::vr_agtt_ref + 1059);
							return;
						}
						if (__indexg < 355.0f)
						{
							QCPP_RETURNG (g::vr_agtt_ref + 1062);
							return;
						}
						if (__indexg < 356.0f)
						{
							QCPP_RETURNG (g::vr_agtt_ref + 1065);
							return;
						}
					}
					if (__indexg < 357.0f)
					{
						QCPP_RETURNG (g::vr_agtt_ref + 1068);
						return;
					}
					if (__indexg < 358.0f)
					{
						QCPP_RETURNG (g::vr_agtt_ref + 1071);
						return;
					}
					if (__indexg < 359.0f)
					{
						QCPP_RETURNG (g::vr_agtt_ref + 1074);
						return;
					}
					if (__indexg < 360.0f)
					{
						QCPP_RETURNG (g::vr_agtt_ref + 1077);
						return;
					}
				}
				if (__indexg < 365.0f)
				{
					if (__indexg < 361.0f)
					{
						QCPP_RETURNG (g::vr_agtt_ref + 1080);
						return;
					}
					if (__indexg < 362.0f)
					{
						QCPP_RETURNG (g::vr_agtt_ref + 1083);
						return;
					}
					if (__indexg < 363.0f)
					{
						QCPP_RETURNG (g::vr_agtt_ref + 1086);
						return;
					}
					if (__indexg < 364.0f)
					{
						QCPP_RETURNG (g::vr_agtt_ref + 1089);
						return;
					}
				}
				if (__indexg < 365.0f)
				{
					QCPP_RETURNG (g::vr_agtt_ref + 1092);
					return;
				}
				if (__indexg < 366.0f)
				{
					QCPP_RETURNG (g::vr_agtt_ref + 1095);
					return;
				}
				if (__indexg < 367.0f)
				{
					QCPP_RETURNG (g::vr_agtt_ref + 1098);
					return;
				}
				if (__indexg < 368.0f)
				{
					QCPP_RETURNG (g::vr_agtt_ref + 1101);
					return;
				}
			}
			if (__indexg < 377.0f)
			{
				if (__indexg < 373.0f)
				{
					if (__indexg < 369.0f)
					{
						QCPP_RETURNG (g::vr_agtt_ref + 1104);
						return;
					}
					if (__indexg < 370.0f)
					{
						QCPP_RETURNG (g::vr_agtt_ref + 1107);
						return;
					}
					if (__indexg < 371.0f)
					{
						QCPP_RETURNG (g::vr_agtt_ref + 1110);
						return;
					}
					if (__indexg < 372.0f)
					{
						QCPP_RETURNG (g::vr_agtt_ref + 1113);
						return;
					}
				}
				if (__indexg < 373.0f)
				{
					QCPP_RETURNG (g::vr_agtt_ref + 1116);
					return;
				}
				if (__indexg < 374.0f)
				{
					QCPP_RETURNG (g::vr_agtt_ref + 1119);
					return;
				}
				if (__indexg < 375.0f)
				{
					QCPP_RETURNG (g::vr_agtt_ref + 1122);
					return;
				}
				if (__indexg < 376.0f)
				{
					QCPP_RETURNG (g::vr_agtt_ref + 1125);
					return;
				}
			}
			if (__indexg < 381.0f)
			{
				if (__indexg < 377.0f)
				{
					QCPP_RETURNG (g::vr_agtt_ref + 1128);
					return;
				}
				if (__indexg < 378.0f)
				{
					QCPP_RETURNG (g::vr_agtt_ref + 1131);
					return;
				}
				if (__indexg < 379.0f)
				{
					QCPP_RETURNG (g::vr_agtt_ref + 1134);
					return;
				}
				if (__indexg < 380.0f)
				{
					QCPP_RETURNG (g::vr_agtt_ref + 1137);
					return;
				}
			}
			if (__indexg < 381.0f)
			{
				QCPP_RETURNG (g::vr_agtt_ref + 1140);
				return;
			}
			if (__indexg < 382.0f)
			{
				QCPP_RETURNG (g::vr_agtt_ref + 1143);
				return;
			}
			if (__indexg < 383.0f)
			{
				QCPP_RETURNG (g::vr_agtt_ref + 1146);
				return;
			}
			if (__indexg < 384.0f)
			{
				QCPP_RETURNG (g::vr_agtt_ref + 1149);
				return;
			}
		}
		if (__indexg < 449.0f)
		{
			if (__indexg < 417.0f)
			{
				if (__indexg < 401.0f)
				{
					if (__indexg < 393.0f)
					{
						if (__indexg < 389.0f)
						{
							if (__indexg < 385.0f)
							{
								QCPP_RETURNG (g::vr_agtt_ref + 1152);
								return;
							}
							if (__indexg < 386.0f)
							{
								QCPP_RETURNG (g::vr_agtt_ref + 1155);
								return;
							}
							if (__indexg < 387.0f)
							{
								QCPP_RETURNG (g::vr_agtt_ref + 1158);
								return;
							}
							if (__indexg < 388.0f)
							{
								QCPP_RETURNG (g::vr_agtt_ref + 1161);
								return;
							}
						}
						if (__indexg < 389.0f)
						{
							QCPP_RETURNG (g::vr_agtt_ref + 1164);
							return;
						}
						if (__indexg < 390.0f)
						{
							QCPP_RETURNG (g::vr_agtt_ref + 1167);
							return;
						}
						if (__indexg < 391.0f)
						{
							QCPP_RETURNG (g::vr_agtt_ref + 1170);
							return;
						}
						if (__indexg < 392.0f)
						{
							QCPP_RETURNG (g::vr_agtt_ref + 1173);
							return;
						}
					}
					if (__indexg < 397.0f)
					{
						if (__indexg < 393.0f)
						{
							QCPP_RETURNG (g::vr_agtt_ref + 1176);
							return;
						}
						if (__indexg < 394.0f)
						{
							QCPP_RETURNG (g::vr_agtt_ref + 1179);
							return;
						}
						if (__indexg < 395.0f)
						{
							QCPP_RETURNG (g::vr_agtt_ref + 1182);
							return;
						}
						if (__indexg < 396.0f)
						{
							QCPP_RETURNG (g::vr_agtt_ref + 1185);
							return;
						}
					}
					if (__indexg < 397.0f)
					{
						QCPP_RETURNG (g::vr_agtt_ref + 1188);
						return;
					}
					if (__indexg < 398.0f)
					{
						QCPP_RETURNG (g::vr_agtt_ref + 1191);
						return;
					}
					if (__indexg < 399.0f)
					{
						QCPP_RETURNG (g::vr_agtt_ref + 1194);
						return;
					}
					if (__indexg < 400.0f)
					{
						QCPP_RETURNG (g::vr_agtt_ref + 1197);
						return;
					}
				}
				if (__indexg < 409.0f)
				{
					if (__indexg < 405.0f)
					{
						if (__indexg < 401.0f)
						{
							QCPP_RETURNG (g::vr_agtt_ref + 1200);
							return;
						}
						if (__indexg < 402.0f)
						{
							QCPP_RETURNG (g::vr_agtt_ref + 1203);
							return;
						}
						if (__indexg < 403.0f)
						{
							QCPP_RETURNG (g::vr_agtt_ref + 1206);
							return;
						}
						if (__indexg < 404.0f)
						{
							QCPP_RETURNG (g::vr_agtt_ref + 1209);
							return;
						}
					}
					if (__indexg < 405.0f)
					{
						QCPP_RETURNG (g::vr_agtt_ref + 1212);
						return;
					}
					if (__indexg < 406.0f)
					{
						QCPP_RETURNG (g::vr_agtt_ref + 1215);
						return;
					}
					if (__indexg < 407.0f)
					{
						QCPP_RETURNG (g::vr_agtt_ref + 1218);
						return;
					}
					if (__indexg < 408.0f)
					{
						QCPP_RETURNG (g::vr_agtt_ref + 1221);
						return;
					}
				}
				if (__indexg < 413.0f)
				{
					if (__indexg < 409.0f)
					{
						QCPP_RETURNG (g::vr_agtt_ref + 1224);
						return;
					}
					if (__indexg < 410.0f)
					{
						QCPP_RETURNG (g::vr_agtt_ref + 1227);
						return;
					}
					if (__indexg < 411.0f)
					{
						QCPP_RETURNG (g::vr_agtt_ref + 1230);
						return;
					}
					if (__indexg < 412.0f)
					{
						QCPP_RETURNG (g::vr_agtt_ref + 1233);
						return;
					}
				}
				if (__indexg < 413.0f)
				{
					QCPP_RETURNG (g::vr_agtt_ref + 1236);
					return;
				}
				if (__indexg < 414.0f)
				{
					QCPP_RETURNG (g::vr_agtt_ref + 1239);
					return;
				}
				if (__indexg < 415.0f)
				{
					QCPP_RETURNG (g::vr_agtt_ref + 1242);
					return;
				}
				if (__indexg < 416.0f)
				{
					QCPP_RETURNG (g::vr_agtt_ref + 1245);
					return;
				}
			}
			if (__indexg < 433.0f)
			{
				if (__indexg < 425.0f)
				{
					if (__indexg < 421.0f)
					{
						if (__indexg < 417.0f)
						{
							QCPP_RETURNG (g::vr_agtt_ref + 1248);
							return;
						}
						if (__indexg < 418.0f)
						{
							QCPP_RETURNG (g::vr_agtt_ref + 1251);
							return;
						}
						if (__indexg < 419.0f)
						{
							QCPP_RETURNG (g::vr_agtt_ref + 1254);
							return;
						}
						if (__indexg < 420.0f)
						{
							QCPP_RETURNG (g::vr_agtt_ref + 1257);
							return;
						}
					}
					if (__indexg < 421.0f)
					{
						QCPP_RETURNG (g::vr_agtt_ref + 1260);
						return;
					}
					if (__indexg < 422.0f)
					{
						QCPP_RETURNG (g::vr_agtt_ref + 1263);
						return;
					}
					if (__indexg < 423.0f)
					{
						QCPP_RETURNG (g::vr_agtt_ref + 1266);
						return;
					}
					if (__indexg < 424.0f)
					{
						QCPP_RETURNG (g::vr_agtt_ref + 1269);
						return;
					}
				}
				if (__indexg < 429.0f)
				{
					if (__indexg < 425.0f)
					{
						QCPP_RETURNG (g::vr_agtt_ref + 1272);
						return;
					}
					if (__indexg < 426.0f)
					{
						QCPP_RETURNG (g::vr_agtt_ref + 1275);
						return;
					}
					if (__indexg < 427.0f)
					{
						QCPP_RETURNG (g::vr_agtt_ref + 1278);
						return;
					}
					if (__indexg < 428.0f)
					{
						QCPP_RETURNG (g::vr_agtt_ref + 1281);
						return;
					}
				}
				if (__indexg < 429.0f)
				{
					QCPP_RETURNG (g::vr_agtt_ref + 1284);
					return;
				}
				if (__indexg < 430.0f)
				{
					QCPP_RETURNG (g::vr_agtt_ref + 1287);
					return;
				}
				if (__indexg < 431.0f)
				{
					QCPP_RETURNG (g::vr_agtt_ref + 1290);
					return;
				}
				if (__indexg < 432.0f)
				{
					QCPP_RETURNG (g::vr_agtt_ref + 1293);
					return;
				}
			}
			if (__indexg < 441.0f)
			{
				if (__indexg < 437.0f)
				{
					if (__indexg < 433.0f)
					{
						QCPP_RETURNG (g::vr_agtt_ref + 1296);
						return;
					}
					if (__indexg < 434.0f)
					{
						QCPP_RETURNG (g::vr_agtt_ref + 1299);
						return;
					}
					if (__indexg < 435.0f)
					{
						QCPP_RETURNG (g::vr_agtt_ref + 1302);
						return;
					}
					if (__indexg < 436.0f)
					{
						QCPP_RETURNG (g::vr_agtt_ref + 1305);
						return;
					}
				}
				if (__indexg < 437.0f)
				{
					QCPP_RETURNG (g::vr_agtt_ref + 1308);
					return;
				}
				if (__indexg < 438.0f)
				{
					QCPP_RETURNG (g::vr_agtt_ref + 1311);
					return;
				}
				if (__indexg < 439.0f)
				{
					QCPP_RETURNG (g::vr_agtt_ref + 1314);
					return;
				}
				if (__indexg < 440.0f)
				{
					QCPP_RETURNG (g::vr_agtt_ref + 1317);
					return;
				}
			}
			if (__indexg < 445.0f)
			{
				if (__indexg < 441.0f)
				{
					QCPP_RETURNG (g::vr_agtt_ref + 1320);
					return;
				}
				if (__indexg < 442.0f)
				{
					QCPP_RETURNG (g::vr_agtt_ref + 1323);
					return;
				}
				if (__indexg < 443.0f)
				{
					QCPP_RETURNG (g::vr_agtt_ref + 1326);
					return;
				}
				if (__indexg < 444.0f)
				{
					QCPP_RETURNG (g::vr_agtt_ref + 1329);
					return;
				}
			}
			if (__indexg < 445.0f)
			{
				QCPP_RETURNG (g::vr_agtt_ref + 1332);
				return;
			}
			if (__indexg < 446.0f)
			{
				QCPP_RETURNG (g::vr_agtt_ref + 1335);
				return;
			}
			if (__indexg < 447.0f)
			{
				QCPP_RETURNG (g::vr_agtt_ref + 1338);
				return;
			}
			if (__indexg < 448.0f)
			{
				QCPP_RETURNG (g::vr_agtt_ref + 1341);
				return;
			}
		}
		if (__indexg < 481.0f)
		{
			if (__indexg < 465.0f)
			{
				if (__indexg < 457.0f)
				{
					if (__indexg < 453.0f)
					{
						if (__indexg < 449.0f)
						{
							QCPP_RETURNG (g::vr_agtt_ref + 1344);
							return;
						}
						if (__indexg < 450.0f)
						{
							QCPP_RETURNG (g::vr_agtt_ref + 1347);
							return;
						}
						if (__indexg < 451.0f)
						{
							QCPP_RETURNG (g::vr_agtt_ref + 1350);
							return;
						}
						if (__indexg < 452.0f)
						{
							QCPP_RETURNG (g::vr_agtt_ref + 1353);
							return;
						}
					}
					if (__indexg < 453.0f)
					{
						QCPP_RETURNG (g::vr_agtt_ref + 1356);
						return;
					}
					if (__indexg < 454.0f)
					{
						QCPP_RETURNG (g::vr_agtt_ref + 1359);
						return;
					}
					if (__indexg < 455.0f)
					{
						QCPP_RETURNG (g::vr_agtt_ref + 1362);
						return;
					}
					if (__indexg < 456.0f)
					{
						QCPP_RETURNG (g::vr_agtt_ref + 1365);
						return;
					}
				}
				if (__indexg < 461.0f)
				{
					if (__indexg < 457.0f)
					{
						QCPP_RETURNG (g::vr_agtt_ref + 1368);
						return;
					}
					if (__indexg < 458.0f)
					{
						QCPP_RETURNG (g::vr_agtt_ref + 1371);
						return;
					}
					if (__indexg < 459.0f)
					{
						QCPP_RETURNG (g::vr_agtt_ref + 1374);
						return;
					}
					if (__indexg < 460.0f)
					{
						QCPP_RETURNG (g::vr_agtt_ref + 1377);
						return;
					}
				}
				if (__indexg < 461.0f)
				{
					QCPP_RETURNG (g::vr_agtt_ref + 1380);
					return;
				}
				if (__indexg < 462.0f)
				{
					QCPP_RETURNG (g::vr_agtt_ref + 1383);
					return;
				}
				if (__indexg < 463.0f)
				{
					QCPP_RETURNG (g::vr_agtt_ref + 1386);
					return;
				}
				if (__indexg < 464.0f)
				{
					QCPP_RETURNG (g::vr_agtt_ref + 1389);
					return;
				}
			}
			if (__indexg < 473.0f)
			{
				if (__indexg < 469.0f)
				{
					if (__indexg < 465.0f)
					{
						QCPP_RETURNG (g::vr_agtt_ref + 1392);
						return;
					}
					if (__indexg < 466.0f)
					{
						QCPP_RETURNG (g::vr_agtt_ref + 1395);
						return;
					}
					if (__indexg < 467.0f)
					{
						QCPP_RETURNG (g::vr_agtt_ref + 1398);
						return;
					}
					if (__indexg < 468.0f)
					{
						QCPP_RETURNG (g::vr_agtt_ref + 1401);
						return;
					}
				}
				if (__indexg < 469.0f)
				{
					QCPP_RETURNG (g::vr_agtt_ref + 1404);
					return;
				}
				if (__indexg < 470.0f)
				{
					QCPP_RETURNG (g::vr_agtt_ref + 1407);
					return;
				}
				if (__indexg < 471.0f)
				{
					QCPP_RETURNG (g::vr_agtt_ref + 1410);
					return;
				}
				if (__indexg < 472.0f)
				{
					QCPP_RETURNG (g::vr_agtt_ref + 1413);
					return;
				}
			}
			if (__indexg < 477.0f)
			{
				if (__indexg < 473.0f)
				{
					QCPP_RETURNG (g::vr_agtt_ref + 1416);
					return;
				}
				if (__indexg < 474.0f)
				{
					QCPP_RETURNG (g::vr_agtt_ref + 1419);
					return;
				}
				if (__indexg < 475.0f)
				{
					QCPP_RETURNG (g::vr_agtt_ref + 1422);
					return;
				}
				if (__indexg < 476.0f)
				{
					QCPP_RETURNG (g::vr_agtt_ref + 1425);
					return;
				}
			}
			if (__indexg < 477.0f)
			{
				QCPP_RETURNG (g::vr_agtt_ref + 1428);
				return;
			}
			if (__indexg < 478.0f)
			{
				QCPP_RETURNG (g::vr_agtt_ref + 1431);
				return;
			}
			if (__indexg < 479.0f)
			{
				QCPP_RETURNG (g::vr_agtt_ref + 1434);
				return;
			}
			if (__indexg < 480.0f)
			{
				QCPP_RETURNG (g::vr_agtt_ref + 1437);
				return;
			}
		}
		if (__indexg < 497.0f)
		{
			if (__indexg < 489.0f)
			{
				if (__indexg < 485.0f)
				{
					if (__indexg < 481.0f)
					{
						QCPP_RETURNG (g::vr_agtt_ref + 1440);
						return;
					}
					if (__indexg < 482.0f)
					{
						QCPP_RETURNG (g::vr_agtt_ref + 1443);
						return;
					}
					if (__indexg < 483.0f)
					{
						QCPP_RETURNG (g::vr_agtt_ref + 1446);
						return;
					}
					if (__indexg < 484.0f)
					{
						QCPP_RETURNG (g::vr_agtt_ref + 1449);
						return;
					}
				}
				if (__indexg < 485.0f)
				{
					QCPP_RETURNG (g::vr_agtt_ref + 1452);
					return;
				}
				if (__indexg < 486.0f)
				{
					QCPP_RETURNG (g::vr_agtt_ref + 1455);
					return;
				}
				if (__indexg < 487.0f)
				{
					QCPP_RETURNG (g::vr_agtt_ref + 1458);
					return;
				}
				if (__indexg < 488.0f)
				{
					QCPP_RETURNG (g::vr_agtt_ref + 1461);
					return;
				}
			}
			if (__indexg < 493.0f)
			{
				if (__indexg < 489.0f)
				{
					QCPP_RETURNG (g::vr_agtt_ref + 1464);
					return;
				}
				if (__indexg < 490.0f)
				{
					QCPP_RETURNG (g::vr_agtt_ref + 1467);
					return;
				}
				if (__indexg < 491.0f)
				{
					QCPP_RETURNG (g::vr_agtt_ref + 1470);
					return;
				}
				if (__indexg < 492.0f)
				{
					QCPP_RETURNG (g::vr_agtt_ref + 1473);
					return;
				}
			}
			if (__indexg < 493.0f)
			{
				QCPP_RETURNG (g::vr_agtt_ref + 1476);
				return;
			}
			if (__indexg < 494.0f)
			{
				QCPP_RETURNG (g::vr_agtt_ref + 1479);
				return;
			}
			if (__indexg < 495.0f)
			{
				QCPP_RETURNG (g::vr_agtt_ref + 1482);
				return;
			}
			if (__indexg < 496.0f)
			{
				QCPP_RETURNG (g::vr_agtt_ref + 1485);
				return;
			}
		}
		if (__indexg < 505.0f)
		{
			if (__indexg < 501.0f)
			{
				if (__indexg < 497.0f)
				{
					QCPP_RETURNG (g::vr_agtt_ref + 1488);
					return;
				}
				if (__indexg < 498.0f)
				{
					QCPP_RETURNG (g::vr_agtt_ref + 1491);
					return;
				}
				if (__indexg < 499.0f)
				{
					QCPP_RETURNG (g::vr_agtt_ref + 1494);
					return;
				}
				if (__indexg < 500.0f)
				{
					QCPP_RETURNG (g::vr_agtt_ref + 1497);
					return;
				}
			}
			if (__indexg < 501.0f)
			{
				QCPP_RETURNG (g::vr_agtt_ref + 1500);
				return;
			}
			if (__indexg < 502.0f)
			{
				QCPP_RETURNG (g::vr_agtt_ref + 1503);
				return;
			}
			if (__indexg < 503.0f)
			{
				QCPP_RETURNG (g::vr_agtt_ref + 1506);
				return;
			}
			if (__indexg < 504.0f)
			{
				QCPP_RETURNG (g::vr_agtt_ref + 1509);
				return;
			}
		}
		if (__indexg < 509.0f)
		{
			if (__indexg < 505.0f)
			{
				QCPP_RETURNG (g::vr_agtt_ref + 1512);
				return;
			}
			if (__indexg < 506.0f)
			{
				QCPP_RETURNG (g::vr_agtt_ref + 1515);
				return;
			}
			if (__indexg < 507.0f)
			{
				QCPP_RETURNG (g::vr_agtt_ref + 1518);
				return;
			}
			if (__indexg < 508.0f)
			{
				QCPP_RETURNG (g::vr_agtt_ref + 1521);
				return;
			}
		}
		if (__indexg < 509.0f)
		{
			QCPP_RETURNG (g::vr_agtt_ref + 1524);
			return;
		}
		if (__indexg < 510.0f)
		{
			QCPP_RETURNG (g::vr_agtt_ref + 1527);
			return;
		}
		if (__indexg < 511.0f)
		{
			QCPP_RETURNG (g::vr_agtt_ref + 1530);
			return;
		}
		if (__indexg < 512.0f)
		{
			QCPP_RETURNG (g::vr_agtt_ref + 1533);
			return;
		}
	}
	bi::error (bi::sprintf (qstr::bounds_check_failed_0_g_g, __indexg, 512.0f));
	QCPP_RETURNG (g::vr_agtt_ref + 1533);
	return;
}

// vr_agtune_test.qc:51
void ArrayGet_vr_agtt_refu (float __indexg)
{
	QCPP_ENTERF (25150);
	// vector vr_agtt_refu[512];
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 257.0f)
		{
			if (__indexg < 129.0f)
			{
				if (__indexg < 65.0f)
				{
					if (__indexg < 33.0f)
					{
						if (__indexg < 17.0f)
						{
							if (__indexg < 9.0f)
							{
								if (__indexg < 5.0f)
								{
									if (__indexg < 1.0f)
									{
										QCPP_RETURNG (g::vr_agtt_refu);
										return;
									}
									if (__indexg < 2.0f)
									{
										QCPP_RETURNG (g::vr_agtt_refu + 3);
										return;
									}
									if (__indexg < 3.0f)
									{
										QCPP_RETURNG (g::vr_agtt_refu + 6);
										return;
									}
									if (__indexg < 4.0f)
									{
										QCPP_RETURNG (g::vr_agtt_refu + 9);
										return;
									}
								}
								if (__indexg < 5.0f)
								{
									QCPP_RETURNG (g::vr_agtt_refu + 12);
									return;
								}
								if (__indexg < 6.0f)
								{
									QCPP_RETURNG (g::vr_agtt_refu + 15);
									return;
								}
								if (__indexg < 7.0f)
								{
									QCPP_RETURNG (g::vr_agtt_refu + 18);
									return;
								}
								if (__indexg < 8.0f)
								{
									QCPP_RETURNG (g::vr_agtt_refu + 21);
									return;
								}
							}
							if (__indexg < 13.0f)
							{
								if (__indexg < 9.0f)
								{
									QCPP_RETURNG (g::vr_agtt_refu + 24);
									return;
								}
								if (__indexg < 10.0f)
								{
									QCPP_RETURNG (g::vr_agtt_refu + 27);
									return;
								}
								if (__indexg < 11.0f)
								{
									QCPP_RETURNG (g::vr_agtt_refu + 30);
									return;
								}
								if (__indexg < 12.0f)
								{
									QCPP_RETURNG (g::vr_agtt_refu + 33);
									return;
								}
							}
							if (__indexg < 13.0f)
							{
								QCPP_RETURNG (g::vr_agtt_refu + 36);
								return;
							}
							if (__indexg < 14.0f)
							{
								QCPP_RETURNG (g::vr_agtt_refu + 39);
								return;
							}
							if (__indexg < 15.0f)
							{
								QCPP_RETURNG (g::vr_agtt_refu + 42);
								return;
							}
							if (__indexg < 16.0f)
							{
								QCPP_RETURNG (g::vr_agtt_refu + 45);
								return;
							}
						}
						if (__indexg < 25.0f)
						{
							if (__indexg < 21.0f)
							{
								if (__indexg < 17.0f)
								{
									QCPP_RETURNG (g::vr_agtt_refu + 48);
									return;
								}
								if (__indexg < 18.0f)
								{
									QCPP_RETURNG (g::vr_agtt_refu + 51);
									return;
								}
								if (__indexg < 19.0f)
								{
									QCPP_RETURNG (g::vr_agtt_refu + 54);
									return;
								}
								if (__indexg < 20.0f)
								{
									QCPP_RETURNG (g::vr_agtt_refu + 57);
									return;
								}
							}
							if (__indexg < 21.0f)
							{
								QCPP_RETURNG (g::vr_agtt_refu + 60);
								return;
							}
							if (__indexg < 22.0f)
							{
								QCPP_RETURNG (g::vr_agtt_refu + 63);
								return;
							}
							if (__indexg < 23.0f)
							{
								QCPP_RETURNG (g::vr_agtt_refu + 66);
								return;
							}
							if (__indexg < 24.0f)
							{
								QCPP_RETURNG (g::vr_agtt_refu + 69);
								return;
							}
						}
						if (__indexg < 29.0f)
						{
							if (__indexg < 25.0f)
							{
								QCPP_RETURNG (g::vr_agtt_refu + 72);
								return;
							}
							if (__indexg < 26.0f)
							{
								QCPP_RETURNG (g::vr_agtt_refu + 75);
								return;
							}
							if (__indexg < 27.0f)
							{
								QCPP_RETURNG (g::vr_agtt_refu + 78);
								return;
							}
							if (__indexg < 28.0f)
							{
								QCPP_RETURNG (g::vr_agtt_refu + 81);
								return;
							}
						}
						if (__indexg < 29.0f)
						{
							QCPP_RETURNG (g::vr_agtt_refu + 84);
							return;
						}
						if (__indexg < 30.0f)
						{
							QCPP_RETURNG (g::vr_agtt_refu + 87);
							return;
						}
						if (__indexg < 31.0f)
						{
							QCPP_RETURNG (g::vr_agtt_refu + 90);
							return;
						}
						if (__indexg < 32.0f)
						{
							QCPP_RETURNG (g::vr_agtt_refu + 93);
							return;
						}
					}
					if (__indexg < 49.0f)
					{
						if (__indexg < 41.0f)
						{
							if (__indexg < 37.0f)
							{
								if (__indexg < 33.0f)
								{
									QCPP_RETURNG (g::vr_agtt_refu + 96);
									return;
								}
								if (__indexg < 34.0f)
								{
									QCPP_RETURNG (g::vr_agtt_refu + 99);
									return;
								}
								if (__indexg < 35.0f)
								{
									QCPP_RETURNG (g::vr_agtt_refu + 102);
									return;
								}
								if (__indexg < 36.0f)
								{
									QCPP_RETURNG (g::vr_agtt_refu + 105);
									return;
								}
							}
							if (__indexg < 37.0f)
							{
								QCPP_RETURNG (g::vr_agtt_refu + 108);
								return;
							}
							if (__indexg < 38.0f)
							{
								QCPP_RETURNG (g::vr_agtt_refu + 111);
								return;
							}
							if (__indexg < 39.0f)
							{
								QCPP_RETURNG (g::vr_agtt_refu + 114);
								return;
							}
							if (__indexg < 40.0f)
							{
								QCPP_RETURNG (g::vr_agtt_refu + 117);
								return;
							}
						}
						if (__indexg < 45.0f)
						{
							if (__indexg < 41.0f)
							{
								QCPP_RETURNG (g::vr_agtt_refu + 120);
								return;
							}
							if (__indexg < 42.0f)
							{
								QCPP_RETURNG (g::vr_agtt_refu + 123);
								return;
							}
							if (__indexg < 43.0f)
							{
								QCPP_RETURNG (g::vr_agtt_refu + 126);
								return;
							}
							if (__indexg < 44.0f)
							{
								QCPP_RETURNG (g::vr_agtt_refu + 129);
								return;
							}
						}
						if (__indexg < 45.0f)
						{
							QCPP_RETURNG (g::vr_agtt_refu + 132);
							return;
						}
						if (__indexg < 46.0f)
						{
							QCPP_RETURNG (g::vr_agtt_refu + 135);
							return;
						}
						if (__indexg < 47.0f)
						{
							QCPP_RETURNG (g::vr_agtt_refu + 138);
							return;
						}
						if (__indexg < 48.0f)
						{
							QCPP_RETURNG (g::vr_agtt_refu + 141);
							return;
						}
					}
					if (__indexg < 57.0f)
					{
						if (__indexg < 53.0f)
						{
							if (__indexg < 49.0f)
							{
								QCPP_RETURNG (g::vr_agtt_refu + 144);
								return;
							}
							if (__indexg < 50.0f)
							{
								QCPP_RETURNG (g::vr_agtt_refu + 147);
								return;
							}
							if (__indexg < 51.0f)
							{
								QCPP_RETURNG (g::vr_agtt_refu + 150);
								return;
							}
							if (__indexg < 52.0f)
							{
								QCPP_RETURNG (g::vr_agtt_refu + 153);
								return;
							}
						}
						if (__indexg < 53.0f)
						{
							QCPP_RETURNG (g::vr_agtt_refu + 156);
							return;
						}
						if (__indexg < 54.0f)
						{
							QCPP_RETURNG (g::vr_agtt_refu + 159);
							return;
						}
						if (__indexg < 55.0f)
						{
							QCPP_RETURNG (g::vr_agtt_refu + 162);
							return;
						}
						if (__indexg < 56.0f)
						{
							QCPP_RETURNG (g::vr_agtt_refu + 165);
							return;
						}
					}
					if (__indexg < 61.0f)
					{
						if (__indexg < 57.0f)
						{
							QCPP_RETURNG (g::vr_agtt_refu + 168);
							return;
						}
						if (__indexg < 58.0f)
						{
							QCPP_RETURNG (g::vr_agtt_refu + 171);
							return;
						}
						if (__indexg < 59.0f)
						{
							QCPP_RETURNG (g::vr_agtt_refu + 174);
							return;
						}
						if (__indexg < 60.0f)
						{
							QCPP_RETURNG (g::vr_agtt_refu + 177);
							return;
						}
					}
					if (__indexg < 61.0f)
					{
						QCPP_RETURNG (g::vr_agtt_refu + 180);
						return;
					}
					if (__indexg < 62.0f)
					{
						QCPP_RETURNG (g::vr_agtt_refu + 183);
						return;
					}
					if (__indexg < 63.0f)
					{
						QCPP_RETURNG (g::vr_agtt_refu + 186);
						return;
					}
					if (__indexg < 64.0f)
					{
						QCPP_RETURNG (g::vr_agtt_refu + 189);
						return;
					}
				}
				if (__indexg < 97.0f)
				{
					if (__indexg < 81.0f)
					{
						if (__indexg < 73.0f)
						{
							if (__indexg < 69.0f)
							{
								if (__indexg < 65.0f)
								{
									QCPP_RETURNG (g::vr_agtt_refu + 192);
									return;
								}
								if (__indexg < 66.0f)
								{
									QCPP_RETURNG (g::vr_agtt_refu + 195);
									return;
								}
								if (__indexg < 67.0f)
								{
									QCPP_RETURNG (g::vr_agtt_refu + 198);
									return;
								}
								if (__indexg < 68.0f)
								{
									QCPP_RETURNG (g::vr_agtt_refu + 201);
									return;
								}
							}
							if (__indexg < 69.0f)
							{
								QCPP_RETURNG (g::vr_agtt_refu + 204);
								return;
							}
							if (__indexg < 70.0f)
							{
								QCPP_RETURNG (g::vr_agtt_refu + 207);
								return;
							}
							if (__indexg < 71.0f)
							{
								QCPP_RETURNG (g::vr_agtt_refu + 210);
								return;
							}
							if (__indexg < 72.0f)
							{
								QCPP_RETURNG (g::vr_agtt_refu + 213);
								return;
							}
						}
						if (__indexg < 77.0f)
						{
							if (__indexg < 73.0f)
							{
								QCPP_RETURNG (g::vr_agtt_refu + 216);
								return;
							}
							if (__indexg < 74.0f)
							{
								QCPP_RETURNG (g::vr_agtt_refu + 219);
								return;
							}
							if (__indexg < 75.0f)
							{
								QCPP_RETURNG (g::vr_agtt_refu + 222);
								return;
							}
							if (__indexg < 76.0f)
							{
								QCPP_RETURNG (g::vr_agtt_refu + 225);
								return;
							}
						}
						if (__indexg < 77.0f)
						{
							QCPP_RETURNG (g::vr_agtt_refu + 228);
							return;
						}
						if (__indexg < 78.0f)
						{
							QCPP_RETURNG (g::vr_agtt_refu + 231);
							return;
						}
						if (__indexg < 79.0f)
						{
							QCPP_RETURNG (g::vr_agtt_refu + 234);
							return;
						}
						if (__indexg < 80.0f)
						{
							QCPP_RETURNG (g::vr_agtt_refu + 237);
							return;
						}
					}
					if (__indexg < 89.0f)
					{
						if (__indexg < 85.0f)
						{
							if (__indexg < 81.0f)
							{
								QCPP_RETURNG (g::vr_agtt_refu + 240);
								return;
							}
							if (__indexg < 82.0f)
							{
								QCPP_RETURNG (g::vr_agtt_refu + 243);
								return;
							}
							if (__indexg < 83.0f)
							{
								QCPP_RETURNG (g::vr_agtt_refu + 246);
								return;
							}
							if (__indexg < 84.0f)
							{
								QCPP_RETURNG (g::vr_agtt_refu + 249);
								return;
							}
						}
						if (__indexg < 85.0f)
						{
							QCPP_RETURNG (g::vr_agtt_refu + 252);
							return;
						}
						if (__indexg < 86.0f)
						{
							QCPP_RETURNG (g::vr_agtt_refu + 255);
							return;
						}
						if (__indexg < 87.0f)
						{
							QCPP_RETURNG (g::vr_agtt_refu + 258);
							return;
						}
						if (__indexg < 88.0f)
						{
							QCPP_RETURNG (g::vr_agtt_refu + 261);
							return;
						}
					}
					if (__indexg < 93.0f)
					{
						if (__indexg < 89.0f)
						{
							QCPP_RETURNG (g::vr_agtt_refu + 264);
							return;
						}
						if (__indexg < 90.0f)
						{
							QCPP_RETURNG (g::vr_agtt_refu + 267);
							return;
						}
						if (__indexg < 91.0f)
						{
							QCPP_RETURNG (g::vr_agtt_refu + 270);
							return;
						}
						if (__indexg < 92.0f)
						{
							QCPP_RETURNG (g::vr_agtt_refu + 273);
							return;
						}
					}
					if (__indexg < 93.0f)
					{
						QCPP_RETURNG (g::vr_agtt_refu + 276);
						return;
					}
					if (__indexg < 94.0f)
					{
						QCPP_RETURNG (g::vr_agtt_refu + 279);
						return;
					}
					if (__indexg < 95.0f)
					{
						QCPP_RETURNG (g::vr_agtt_refu + 282);
						return;
					}
					if (__indexg < 96.0f)
					{
						QCPP_RETURNG (g::vr_agtt_refu + 285);
						return;
					}
				}
				if (__indexg < 113.0f)
				{
					if (__indexg < 105.0f)
					{
						if (__indexg < 101.0f)
						{
							if (__indexg < 97.0f)
							{
								QCPP_RETURNG (g::vr_agtt_refu + 288);
								return;
							}
							if (__indexg < 98.0f)
							{
								QCPP_RETURNG (g::vr_agtt_refu + 291);
								return;
							}
							if (__indexg < 99.0f)
							{
								QCPP_RETURNG (g::vr_agtt_refu + 294);
								return;
							}
							if (__indexg < 100.0f)
							{
								QCPP_RETURNG (g::vr_agtt_refu + 297);
								return;
							}
						}
						if (__indexg < 101.0f)
						{
							QCPP_RETURNG (g::vr_agtt_refu + 300);
							return;
						}
						if (__indexg < 102.0f)
						{
							QCPP_RETURNG (g::vr_agtt_refu + 303);
							return;
						}
						if (__indexg < 103.0f)
						{
							QCPP_RETURNG (g::vr_agtt_refu + 306);
							return;
						}
						if (__indexg < 104.0f)
						{
							QCPP_RETURNG (g::vr_agtt_refu + 309);
							return;
						}
					}
					if (__indexg < 109.0f)
					{
						if (__indexg < 105.0f)
						{
							QCPP_RETURNG (g::vr_agtt_refu + 312);
							return;
						}
						if (__indexg < 106.0f)
						{
							QCPP_RETURNG (g::vr_agtt_refu + 315);
							return;
						}
						if (__indexg < 107.0f)
						{
							QCPP_RETURNG (g::vr_agtt_refu + 318);
							return;
						}
						if (__indexg < 108.0f)
						{
							QCPP_RETURNG (g::vr_agtt_refu + 321);
							return;
						}
					}
					if (__indexg < 109.0f)
					{
						QCPP_RETURNG (g::vr_agtt_refu + 324);
						return;
					}
					if (__indexg < 110.0f)
					{
						QCPP_RETURNG (g::vr_agtt_refu + 327);
						return;
					}
					if (__indexg < 111.0f)
					{
						QCPP_RETURNG (g::vr_agtt_refu + 330);
						return;
					}
					if (__indexg < 112.0f)
					{
						QCPP_RETURNG (g::vr_agtt_refu + 333);
						return;
					}
				}
				if (__indexg < 121.0f)
				{
					if (__indexg < 117.0f)
					{
						if (__indexg < 113.0f)
						{
							QCPP_RETURNG (g::vr_agtt_refu + 336);
							return;
						}
						if (__indexg < 114.0f)
						{
							QCPP_RETURNG (g::vr_agtt_refu + 339);
							return;
						}
						if (__indexg < 115.0f)
						{
							QCPP_RETURNG (g::vr_agtt_refu + 342);
							return;
						}
						if (__indexg < 116.0f)
						{
							QCPP_RETURNG (g::vr_agtt_refu + 345);
							return;
						}
					}
					if (__indexg < 117.0f)
					{
						QCPP_RETURNG (g::vr_agtt_refu + 348);
						return;
					}
					if (__indexg < 118.0f)
					{
						QCPP_RETURNG (g::vr_agtt_refu + 351);
						return;
					}
					if (__indexg < 119.0f)
					{
						QCPP_RETURNG (g::vr_agtt_refu + 354);
						return;
					}
					if (__indexg < 120.0f)
					{
						QCPP_RETURNG (g::vr_agtt_refu + 357);
						return;
					}
				}
				if (__indexg < 125.0f)
				{
					if (__indexg < 121.0f)
					{
						QCPP_RETURNG (g::vr_agtt_refu + 360);
						return;
					}
					if (__indexg < 122.0f)
					{
						QCPP_RETURNG (g::vr_agtt_refu + 363);
						return;
					}
					if (__indexg < 123.0f)
					{
						QCPP_RETURNG (g::vr_agtt_refu + 366);
						return;
					}
					if (__indexg < 124.0f)
					{
						QCPP_RETURNG (g::vr_agtt_refu + 369);
						return;
					}
				}
				if (__indexg < 125.0f)
				{
					QCPP_RETURNG (g::vr_agtt_refu + 372);
					return;
				}
				if (__indexg < 126.0f)
				{
					QCPP_RETURNG (g::vr_agtt_refu + 375);
					return;
				}
				if (__indexg < 127.0f)
				{
					QCPP_RETURNG (g::vr_agtt_refu + 378);
					return;
				}
				if (__indexg < 128.0f)
				{
					QCPP_RETURNG (g::vr_agtt_refu + 381);
					return;
				}
			}
			if (__indexg < 193.0f)
			{
				if (__indexg < 161.0f)
				{
					if (__indexg < 145.0f)
					{
						if (__indexg < 137.0f)
						{
							if (__indexg < 133.0f)
							{
								if (__indexg < 129.0f)
								{
									QCPP_RETURNG (g::vr_agtt_refu + 384);
									return;
								}
								if (__indexg < 130.0f)
								{
									QCPP_RETURNG (g::vr_agtt_refu + 387);
									return;
								}
								if (__indexg < 131.0f)
								{
									QCPP_RETURNG (g::vr_agtt_refu + 390);
									return;
								}
								if (__indexg < 132.0f)
								{
									QCPP_RETURNG (g::vr_agtt_refu + 393);
									return;
								}
							}
							if (__indexg < 133.0f)
							{
								QCPP_RETURNG (g::vr_agtt_refu + 396);
								return;
							}
							if (__indexg < 134.0f)
							{
								QCPP_RETURNG (g::vr_agtt_refu + 399);
								return;
							}
							if (__indexg < 135.0f)
							{
								QCPP_RETURNG (g::vr_agtt_refu + 402);
								return;
							}
							if (__indexg < 136.0f)
							{
								QCPP_RETURNG (g::vr_agtt_refu + 405);
								return;
							}
						}
						if (__indexg < 141.0f)
						{
							if (__indexg < 137.0f)
							{
								QCPP_RETURNG (g::vr_agtt_refu + 408);
								return;
							}
							if (__indexg < 138.0f)
							{
								QCPP_RETURNG (g::vr_agtt_refu + 411);
								return;
							}
							if (__indexg < 139.0f)
							{
								QCPP_RETURNG (g::vr_agtt_refu + 414);
								return;
							}
							if (__indexg < 140.0f)
							{
								QCPP_RETURNG (g::vr_agtt_refu + 417);
								return;
							}
						}
						if (__indexg < 141.0f)
						{
							QCPP_RETURNG (g::vr_agtt_refu + 420);
							return;
						}
						if (__indexg < 142.0f)
						{
							QCPP_RETURNG (g::vr_agtt_refu + 423);
							return;
						}
						if (__indexg < 143.0f)
						{
							QCPP_RETURNG (g::vr_agtt_refu + 426);
							return;
						}
						if (__indexg < 144.0f)
						{
							QCPP_RETURNG (g::vr_agtt_refu + 429);
							return;
						}
					}
					if (__indexg < 153.0f)
					{
						if (__indexg < 149.0f)
						{
							if (__indexg < 145.0f)
							{
								QCPP_RETURNG (g::vr_agtt_refu + 432);
								return;
							}
							if (__indexg < 146.0f)
							{
								QCPP_RETURNG (g::vr_agtt_refu + 435);
								return;
							}
							if (__indexg < 147.0f)
							{
								QCPP_RETURNG (g::vr_agtt_refu + 438);
								return;
							}
							if (__indexg < 148.0f)
							{
								QCPP_RETURNG (g::vr_agtt_refu + 441);
								return;
							}
						}
						if (__indexg < 149.0f)
						{
							QCPP_RETURNG (g::vr_agtt_refu + 444);
							return;
						}
						if (__indexg < 150.0f)
						{
							QCPP_RETURNG (g::vr_agtt_refu + 447);
							return;
						}
						if (__indexg < 151.0f)
						{
							QCPP_RETURNG (g::vr_agtt_refu + 450);
							return;
						}
						if (__indexg < 152.0f)
						{
							QCPP_RETURNG (g::vr_agtt_refu + 453);
							return;
						}
					}
					if (__indexg < 157.0f)
					{
						if (__indexg < 153.0f)
						{
							QCPP_RETURNG (g::vr_agtt_refu + 456);
							return;
						}
						if (__indexg < 154.0f)
						{
							QCPP_RETURNG (g::vr_agtt_refu + 459);
							return;
						}
						if (__indexg < 155.0f)
						{
							QCPP_RETURNG (g::vr_agtt_refu + 462);
							return;
						}
						if (__indexg < 156.0f)
						{
							QCPP_RETURNG (g::vr_agtt_refu + 465);
							return;
						}
					}
					if (__indexg < 157.0f)
					{
						QCPP_RETURNG (g::vr_agtt_refu + 468);
						return;
					}
					if (__indexg < 158.0f)
					{
						QCPP_RETURNG (g::vr_agtt_refu + 471);
						return;
					}
					if (__indexg < 159.0f)
					{
						QCPP_RETURNG (g::vr_agtt_refu + 474);
						return;
					}
					if (__indexg < 160.0f)
					{
						QCPP_RETURNG (g::vr_agtt_refu + 477);
						return;
					}
				}
				if (__indexg < 177.0f)
				{
					if (__indexg < 169.0f)
					{
						if (__indexg < 165.0f)
						{
							if (__indexg < 161.0f)
							{
								QCPP_RETURNG (g::vr_agtt_refu + 480);
								return;
							}
							if (__indexg < 162.0f)
							{
								QCPP_RETURNG (g::vr_agtt_refu + 483);
								return;
							}
							if (__indexg < 163.0f)
							{
								QCPP_RETURNG (g::vr_agtt_refu + 486);
								return;
							}
							if (__indexg < 164.0f)
							{
								QCPP_RETURNG (g::vr_agtt_refu + 489);
								return;
							}
						}
						if (__indexg < 165.0f)
						{
							QCPP_RETURNG (g::vr_agtt_refu + 492);
							return;
						}
						if (__indexg < 166.0f)
						{
							QCPP_RETURNG (g::vr_agtt_refu + 495);
							return;
						}
						if (__indexg < 167.0f)
						{
							QCPP_RETURNG (g::vr_agtt_refu + 498);
							return;
						}
						if (__indexg < 168.0f)
						{
							QCPP_RETURNG (g::vr_agtt_refu + 501);
							return;
						}
					}
					if (__indexg < 173.0f)
					{
						if (__indexg < 169.0f)
						{
							QCPP_RETURNG (g::vr_agtt_refu + 504);
							return;
						}
						if (__indexg < 170.0f)
						{
							QCPP_RETURNG (g::vr_agtt_refu + 507);
							return;
						}
						if (__indexg < 171.0f)
						{
							QCPP_RETURNG (g::vr_agtt_refu + 510);
							return;
						}
						if (__indexg < 172.0f)
						{
							QCPP_RETURNG (g::vr_agtt_refu + 513);
							return;
						}
					}
					if (__indexg < 173.0f)
					{
						QCPP_RETURNG (g::vr_agtt_refu + 516);
						return;
					}
					if (__indexg < 174.0f)
					{
						QCPP_RETURNG (g::vr_agtt_refu + 519);
						return;
					}
					if (__indexg < 175.0f)
					{
						QCPP_RETURNG (g::vr_agtt_refu + 522);
						return;
					}
					if (__indexg < 176.0f)
					{
						QCPP_RETURNG (g::vr_agtt_refu + 525);
						return;
					}
				}
				if (__indexg < 185.0f)
				{
					if (__indexg < 181.0f)
					{
						if (__indexg < 177.0f)
						{
							QCPP_RETURNG (g::vr_agtt_refu + 528);
							return;
						}
						if (__indexg < 178.0f)
						{
							QCPP_RETURNG (g::vr_agtt_refu + 531);
							return;
						}
						if (__indexg < 179.0f)
						{
							QCPP_RETURNG (g::vr_agtt_refu + 534);
							return;
						}
						if (__indexg < 180.0f)
						{
							QCPP_RETURNG (g::vr_agtt_refu + 537);
							return;
						}
					}
					if (__indexg < 181.0f)
					{
						QCPP_RETURNG (g::vr_agtt_refu + 540);
						return;
					}
					if (__indexg < 182.0f)
					{
						QCPP_RETURNG (g::vr_agtt_refu + 543);
						return;
					}
					if (__indexg < 183.0f)
					{
						QCPP_RETURNG (g::vr_agtt_refu + 546);
						return;
					}
					if (__indexg < 184.0f)
					{
						QCPP_RETURNG (g::vr_agtt_refu + 549);
						return;
					}
				}
				if (__indexg < 189.0f)
				{
					if (__indexg < 185.0f)
					{
						QCPP_RETURNG (g::vr_agtt_refu + 552);
						return;
					}
					if (__indexg < 186.0f)
					{
						QCPP_RETURNG (g::vr_agtt_refu + 555);
						return;
					}
					if (__indexg < 187.0f)
					{
						QCPP_RETURNG (g::vr_agtt_refu + 558);
						return;
					}
					if (__indexg < 188.0f)
					{
						QCPP_RETURNG (g::vr_agtt_refu + 561);
						return;
					}
				}
				if (__indexg < 189.0f)
				{
					QCPP_RETURNG (g::vr_agtt_refu + 564);
					return;
				}
				if (__indexg < 190.0f)
				{
					QCPP_RETURNG (g::vr_agtt_refu + 567);
					return;
				}
				if (__indexg < 191.0f)
				{
					QCPP_RETURNG (g::vr_agtt_refu + 570);
					return;
				}
				if (__indexg < 192.0f)
				{
					QCPP_RETURNG (g::vr_agtt_refu + 573);
					return;
				}
			}
			if (__indexg < 225.0f)
			{
				if (__indexg < 209.0f)
				{
					if (__indexg < 201.0f)
					{
						if (__indexg < 197.0f)
						{
							if (__indexg < 193.0f)
							{
								QCPP_RETURNG (g::vr_agtt_refu + 576);
								return;
							}
							if (__indexg < 194.0f)
							{
								QCPP_RETURNG (g::vr_agtt_refu + 579);
								return;
							}
							if (__indexg < 195.0f)
							{
								QCPP_RETURNG (g::vr_agtt_refu + 582);
								return;
							}
							if (__indexg < 196.0f)
							{
								QCPP_RETURNG (g::vr_agtt_refu + 585);
								return;
							}
						}
						if (__indexg < 197.0f)
						{
							QCPP_RETURNG (g::vr_agtt_refu + 588);
							return;
						}
						if (__indexg < 198.0f)
						{
							QCPP_RETURNG (g::vr_agtt_refu + 591);
							return;
						}
						if (__indexg < 199.0f)
						{
							QCPP_RETURNG (g::vr_agtt_refu + 594);
							return;
						}
						if (__indexg < 200.0f)
						{
							QCPP_RETURNG (g::vr_agtt_refu + 597);
							return;
						}
					}
					if (__indexg < 205.0f)
					{
						if (__indexg < 201.0f)
						{
							QCPP_RETURNG (g::vr_agtt_refu + 600);
							return;
						}
						if (__indexg < 202.0f)
						{
							QCPP_RETURNG (g::vr_agtt_refu + 603);
							return;
						}
						if (__indexg < 203.0f)
						{
							QCPP_RETURNG (g::vr_agtt_refu + 606);
							return;
						}
						if (__indexg < 204.0f)
						{
							QCPP_RETURNG (g::vr_agtt_refu + 609);
							return;
						}
					}
					if (__indexg < 205.0f)
					{
						QCPP_RETURNG (g::vr_agtt_refu + 612);
						return;
					}
					if (__indexg < 206.0f)
					{
						QCPP_RETURNG (g::vr_agtt_refu + 615);
						return;
					}
					if (__indexg < 207.0f)
					{
						QCPP_RETURNG (g::vr_agtt_refu + 618);
						return;
					}
					if (__indexg < 208.0f)
					{
						QCPP_RETURNG (g::vr_agtt_refu + 621);
						return;
					}
				}
				if (__indexg < 217.0f)
				{
					if (__indexg < 213.0f)
					{
						if (__indexg < 209.0f)
						{
							QCPP_RETURNG (g::vr_agtt_refu + 624);
							return;
						}
						if (__indexg < 210.0f)
						{
							QCPP_RETURNG (g::vr_agtt_refu + 627);
							return;
						}
						if (__indexg < 211.0f)
						{
							QCPP_RETURNG (g::vr_agtt_refu + 630);
							return;
						}
						if (__indexg < 212.0f)
						{
							QCPP_RETURNG (g::vr_agtt_refu + 633);
							return;
						}
					}
					if (__indexg < 213.0f)
					{
						QCPP_RETURNG (g::vr_agtt_refu + 636);
						return;
					}
					if (__indexg < 214.0f)
					{
						QCPP_RETURNG (g::vr_agtt_refu + 639);
						return;
					}
					if (__indexg < 215.0f)
					{
						QCPP_RETURNG (g::vr_agtt_refu + 642);
						return;
					}
					if (__indexg < 216.0f)
					{
						QCPP_RETURNG (g::vr_agtt_refu + 645);
						return;
					}
				}
				if (__indexg < 221.0f)
				{
					if (__indexg < 217.0f)
					{
						QCPP_RETURNG (g::vr_agtt_refu + 648);
						return;
					}
					if (__indexg < 218.0f)
					{
						QCPP_RETURNG (g::vr_agtt_refu + 651);
						return;
					}
					if (__indexg < 219.0f)
					{
						QCPP_RETURNG (g::vr_agtt_refu + 654);
						return;
					}
					if (__indexg < 220.0f)
					{
						QCPP_RETURNG (g::vr_agtt_refu + 657);
						return;
					}
				}
				if (__indexg < 221.0f)
				{
					QCPP_RETURNG (g::vr_agtt_refu + 660);
					return;
				}
				if (__indexg < 222.0f)
				{
					QCPP_RETURNG (g::vr_agtt_refu + 663);
					return;
				}
				if (__indexg < 223.0f)
				{
					QCPP_RETURNG (g::vr_agtt_refu + 666);
					return;
				}
				if (__indexg < 224.0f)
				{
					QCPP_RETURNG (g::vr_agtt_refu + 669);
					return;
				}
			}
			if (__indexg < 241.0f)
			{
				if (__indexg < 233.0f)
				{
					if (__indexg < 229.0f)
					{
						if (__indexg < 225.0f)
						{
							QCPP_RETURNG (g::vr_agtt_refu + 672);
							return;
						}
						if (__indexg < 226.0f)
						{
							QCPP_RETURNG (g::vr_agtt_refu + 675);
							return;
						}
						if (__indexg < 227.0f)
						{
							QCPP_RETURNG (g::vr_agtt_refu + 678);
							return;
						}
						if (__indexg < 228.0f)
						{
							QCPP_RETURNG (g::vr_agtt_refu + 681);
							return;
						}
					}
					if (__indexg < 229.0f)
					{
						QCPP_RETURNG (g::vr_agtt_refu + 684);
						return;
					}
					if (__indexg < 230.0f)
					{
						QCPP_RETURNG (g::vr_agtt_refu + 687);
						return;
					}
					if (__indexg < 231.0f)
					{
						QCPP_RETURNG (g::vr_agtt_refu + 690);
						return;
					}
					if (__indexg < 232.0f)
					{
						QCPP_RETURNG (g::vr_agtt_refu + 693);
						return;
					}
				}
				if (__indexg < 237.0f)
				{
					if (__indexg < 233.0f)
					{
						QCPP_RETURNG (g::vr_agtt_refu + 696);
						return;
					}
					if (__indexg < 234.0f)
					{
						QCPP_RETURNG (g::vr_agtt_refu + 699);
						return;
					}
					if (__indexg < 235.0f)
					{
						QCPP_RETURNG (g::vr_agtt_refu + 702);
						return;
					}
					if (__indexg < 236.0f)
					{
						QCPP_RETURNG (g::vr_agtt_refu + 705);
						return;
					}
				}
				if (__indexg < 237.0f)
				{
					QCPP_RETURNG (g::vr_agtt_refu + 708);
					return;
				}
				if (__indexg < 238.0f)
				{
					QCPP_RETURNG (g::vr_agtt_refu + 711);
					return;
				}
				if (__indexg < 239.0f)
				{
					QCPP_RETURNG (g::vr_agtt_refu + 714);
					return;
				}
				if (__indexg < 240.0f)
				{
					QCPP_RETURNG (g::vr_agtt_refu + 717);
					return;
				}
			}
			if (__indexg < 249.0f)
			{
				if (__indexg < 245.0f)
				{
					if (__indexg < 241.0f)
					{
						QCPP_RETURNG (g::vr_agtt_refu + 720);
						return;
					}
					if (__indexg < 242.0f)
					{
						QCPP_RETURNG (g::vr_agtt_refu + 723);
						return;
					}
					if (__indexg < 243.0f)
					{
						QCPP_RETURNG (g::vr_agtt_refu + 726);
						return;
					}
					if (__indexg < 244.0f)
					{
						QCPP_RETURNG (g::vr_agtt_refu + 729);
						return;
					}
				}
				if (__indexg < 245.0f)
				{
					QCPP_RETURNG (g::vr_agtt_refu + 732);
					return;
				}
				if (__indexg < 246.0f)
				{
					QCPP_RETURNG (g::vr_agtt_refu + 735);
					return;
				}
				if (__indexg < 247.0f)
				{
					QCPP_RETURNG (g::vr_agtt_refu + 738);
					return;
				}
				if (__indexg < 248.0f)
				{
					QCPP_RETURNG (g::vr_agtt_refu + 741);
					return;
				}
			}
			if (__indexg < 253.0f)
			{
				if (__indexg < 249.0f)
				{
					QCPP_RETURNG (g::vr_agtt_refu + 744);
					return;
				}
				if (__indexg < 250.0f)
				{
					QCPP_RETURNG (g::vr_agtt_refu + 747);
					return;
				}
				if (__indexg < 251.0f)
				{
					QCPP_RETURNG (g::vr_agtt_refu + 750);
					return;
				}
				if (__indexg < 252.0f)
				{
					QCPP_RETURNG (g::vr_agtt_refu + 753);
					return;
				}
			}
			if (__indexg < 253.0f)
			{
				QCPP_RETURNG (g::vr_agtt_refu + 756);
				return;
			}
			if (__indexg < 254.0f)
			{
				QCPP_RETURNG (g::vr_agtt_refu + 759);
				return;
			}
			if (__indexg < 255.0f)
			{
				QCPP_RETURNG (g::vr_agtt_refu + 762);
				return;
			}
			if (__indexg < 256.0f)
			{
				QCPP_RETURNG (g::vr_agtt_refu + 765);
				return;
			}
		}
		if (__indexg < 385.0f)
		{
			if (__indexg < 321.0f)
			{
				if (__indexg < 289.0f)
				{
					if (__indexg < 273.0f)
					{
						if (__indexg < 265.0f)
						{
							if (__indexg < 261.0f)
							{
								if (__indexg < 257.0f)
								{
									QCPP_RETURNG (g::vr_agtt_refu + 768);
									return;
								}
								if (__indexg < 258.0f)
								{
									QCPP_RETURNG (g::vr_agtt_refu + 771);
									return;
								}
								if (__indexg < 259.0f)
								{
									QCPP_RETURNG (g::vr_agtt_refu + 774);
									return;
								}
								if (__indexg < 260.0f)
								{
									QCPP_RETURNG (g::vr_agtt_refu + 777);
									return;
								}
							}
							if (__indexg < 261.0f)
							{
								QCPP_RETURNG (g::vr_agtt_refu + 780);
								return;
							}
							if (__indexg < 262.0f)
							{
								QCPP_RETURNG (g::vr_agtt_refu + 783);
								return;
							}
							if (__indexg < 263.0f)
							{
								QCPP_RETURNG (g::vr_agtt_refu + 786);
								return;
							}
							if (__indexg < 264.0f)
							{
								QCPP_RETURNG (g::vr_agtt_refu + 789);
								return;
							}
						}
						if (__indexg < 269.0f)
						{
							if (__indexg < 265.0f)
							{
								QCPP_RETURNG (g::vr_agtt_refu + 792);
								return;
							}
							if (__indexg < 266.0f)
							{
								QCPP_RETURNG (g::vr_agtt_refu + 795);
								return;
							}
							if (__indexg < 267.0f)
							{
								QCPP_RETURNG (g::vr_agtt_refu + 798);
								return;
							}
							if (__indexg < 268.0f)
							{
								QCPP_RETURNG (g::vr_agtt_refu + 801);
								return;
							}
						}
						if (__indexg < 269.0f)
						{
							QCPP_RETURNG (g::vr_agtt_refu + 804);
							return;
						}
						if (__indexg < 270.0f)
						{
							QCPP_RETURNG (g::vr_agtt_refu + 807);
							return;
						}
						if (__indexg < 271.0f)
						{
							QCPP_RETURNG (g::vr_agtt_refu + 810);
							return;
						}
						if (__indexg < 272.0f)
						{
							QCPP_RETURNG (g::vr_agtt_refu + 813);
							return;
						}
					}
					if (__indexg < 281.0f)
					{
						if (__indexg < 277.0f)
						{
							if (__indexg < 273.0f)
							{
								QCPP_RETURNG (g::vr_agtt_refu + 816);
								return;
							}
							if (__indexg < 274.0f)
							{
								QCPP_RETURNG (g::vr_agtt_refu + 819);
								return;
							}
							if (__indexg < 275.0f)
							{
								QCPP_RETURNG (g::vr_agtt_refu + 822);
								return;
							}
							if (__indexg < 276.0f)
							{
								QCPP_RETURNG (g::vr_agtt_refu + 825);
								return;
							}
						}
						if (__indexg < 277.0f)
						{
							QCPP_RETURNG (g::vr_agtt_refu + 828);
							return;
						}
						if (__indexg < 278.0f)
						{
							QCPP_RETURNG (g::vr_agtt_refu + 831);
							return;
						}
						if (__indexg < 279.0f)
						{
							QCPP_RETURNG (g::vr_agtt_refu + 834);
							return;
						}
						if (__indexg < 280.0f)
						{
							QCPP_RETURNG (g::vr_agtt_refu + 837);
							return;
						}
					}
					if (__indexg < 285.0f)
					{
						if (__indexg < 281.0f)
						{
							QCPP_RETURNG (g::vr_agtt_refu + 840);
							return;
						}
						if (__indexg < 282.0f)
						{
							QCPP_RETURNG (g::vr_agtt_refu + 843);
							return;
						}
						if (__indexg < 283.0f)
						{
							QCPP_RETURNG (g::vr_agtt_refu + 846);
							return;
						}
						if (__indexg < 284.0f)
						{
							QCPP_RETURNG (g::vr_agtt_refu + 849);
							return;
						}
					}
					if (__indexg < 285.0f)
					{
						QCPP_RETURNG (g::vr_agtt_refu + 852);
						return;
					}
					if (__indexg < 286.0f)
					{
						QCPP_RETURNG (g::vr_agtt_refu + 855);
						return;
					}
					if (__indexg < 287.0f)
					{
						QCPP_RETURNG (g::vr_agtt_refu + 858);
						return;
					}
					if (__indexg < 288.0f)
					{
						QCPP_RETURNG (g::vr_agtt_refu + 861);
						return;
					}
				}
				if (__indexg < 305.0f)
				{
					if (__indexg < 297.0f)
					{
						if (__indexg < 293.0f)
						{
							if (__indexg < 289.0f)
							{
								QCPP_RETURNG (g::vr_agtt_refu + 864);
								return;
							}
							if (__indexg < 290.0f)
							{
								QCPP_RETURNG (g::vr_agtt_refu + 867);
								return;
							}
							if (__indexg < 291.0f)
							{
								QCPP_RETURNG (g::vr_agtt_refu + 870);
								return;
							}
							if (__indexg < 292.0f)
							{
								QCPP_RETURNG (g::vr_agtt_refu + 873);
								return;
							}
						}
						if (__indexg < 293.0f)
						{
							QCPP_RETURNG (g::vr_agtt_refu + 876);
							return;
						}
						if (__indexg < 294.0f)
						{
							QCPP_RETURNG (g::vr_agtt_refu + 879);
							return;
						}
						if (__indexg < 295.0f)
						{
							QCPP_RETURNG (g::vr_agtt_refu + 882);
							return;
						}
						if (__indexg < 296.0f)
						{
							QCPP_RETURNG (g::vr_agtt_refu + 885);
							return;
						}
					}
					if (__indexg < 301.0f)
					{
						if (__indexg < 297.0f)
						{
							QCPP_RETURNG (g::vr_agtt_refu + 888);
							return;
						}
						if (__indexg < 298.0f)
						{
							QCPP_RETURNG (g::vr_agtt_refu + 891);
							return;
						}
						if (__indexg < 299.0f)
						{
							QCPP_RETURNG (g::vr_agtt_refu + 894);
							return;
						}
						if (__indexg < 300.0f)
						{
							QCPP_RETURNG (g::vr_agtt_refu + 897);
							return;
						}
					}
					if (__indexg < 301.0f)
					{
						QCPP_RETURNG (g::vr_agtt_refu + 900);
						return;
					}
					if (__indexg < 302.0f)
					{
						QCPP_RETURNG (g::vr_agtt_refu + 903);
						return;
					}
					if (__indexg < 303.0f)
					{
						QCPP_RETURNG (g::vr_agtt_refu + 906);
						return;
					}
					if (__indexg < 304.0f)
					{
						QCPP_RETURNG (g::vr_agtt_refu + 909);
						return;
					}
				}
				if (__indexg < 313.0f)
				{
					if (__indexg < 309.0f)
					{
						if (__indexg < 305.0f)
						{
							QCPP_RETURNG (g::vr_agtt_refu + 912);
							return;
						}
						if (__indexg < 306.0f)
						{
							QCPP_RETURNG (g::vr_agtt_refu + 915);
							return;
						}
						if (__indexg < 307.0f)
						{
							QCPP_RETURNG (g::vr_agtt_refu + 918);
							return;
						}
						if (__indexg < 308.0f)
						{
							QCPP_RETURNG (g::vr_agtt_refu + 921);
							return;
						}
					}
					if (__indexg < 309.0f)
					{
						QCPP_RETURNG (g::vr_agtt_refu + 924);
						return;
					}
					if (__indexg < 310.0f)
					{
						QCPP_RETURNG (g::vr_agtt_refu + 927);
						return;
					}
					if (__indexg < 311.0f)
					{
						QCPP_RETURNG (g::vr_agtt_refu + 930);
						return;
					}
					if (__indexg < 312.0f)
					{
						QCPP_RETURNG (g::vr_agtt_refu + 933);
						return;
					}
				}
				if (__indexg < 317.0f)
				{
					if (__indexg < 313.0f)
					{
						QCPP_RETURNG (g::vr_agtt_refu + 936);
						return;
					}
					if (__indexg < 314.0f)
					{
						QCPP_RETURNG (g::vr_agtt_refu + 939);
						return;
					}
					if (__indexg < 315.0f)
					{
						QCPP_RETURNG (g::vr_agtt_refu + 942);
						return;
					}
					if (__indexg < 316.0f)
					{
						QCPP_RETURNG (g::vr_agtt_refu + 945);
						return;
					}
				}
				if (__indexg < 317.0f)
				{
					QCPP_RETURNG (g::vr_agtt_refu + 948);
					return;
				}
				if (__indexg < 318.0f)
				{
					QCPP_RETURNG (g::vr_agtt_refu + 951);
					return;
				}
				if (__indexg < 319.0f)
				{
					QCPP_RETURNG (g::vr_agtt_refu + 954);
					return;
				}
				if (__indexg < 320.0f)
				{
					QCPP_RETURNG (g::vr_agtt_refu + 957);
					return;
				}
			}
			if (__indexg < 353.0f)
			{
				if (__indexg < 337.0f)
				{
					if (__indexg < 329.0f)
					{
						if (__indexg < 325.0f)
						{
							if (__indexg < 321.0f)
							{
								QCPP_RETURNG (g::vr_agtt_refu + 960);
								return;
							}
							if (__indexg < 322.0f)
							{
								QCPP_RETURNG (g::vr_agtt_refu + 963);
								return;
							}
							if (__indexg < 323.0f)
							{
								QCPP_RETURNG (g::vr_agtt_refu + 966);
								return;
							}
							if (__indexg < 324.0f)
							{
								QCPP_RETURNG (g::vr_agtt_refu + 969);
								return;
							}
						}
						if (__indexg < 325.0f)
						{
							QCPP_RETURNG (g::vr_agtt_refu + 972);
							return;
						}
						if (__indexg < 326.0f)
						{
							QCPP_RETURNG (g::vr_agtt_refu + 975);
							return;
						}
						if (__indexg < 327.0f)
						{
							QCPP_RETURNG (g::vr_agtt_refu + 978);
							return;
						}
						if (__indexg < 328.0f)
						{
							QCPP_RETURNG (g::vr_agtt_refu + 981);
							return;
						}
					}
					if (__indexg < 333.0f)
					{
						if (__indexg < 329.0f)
						{
							QCPP_RETURNG (g::vr_agtt_refu + 984);
							return;
						}
						if (__indexg < 330.0f)
						{
							QCPP_RETURNG (g::vr_agtt_refu + 987);
							return;
						}
						if (__indexg < 331.0f)
						{
							QCPP_RETURNG (g::vr_agtt_refu + 990);
							return;
						}
						if (__indexg < 332.0f)
						{
							QCPP_RETURNG (g::vr_agtt_refu + 993);
							return;
						}
					}
					if (__indexg < 333.0f)
					{
						QCPP_RETURNG (g::vr_agtt_refu + 996);
						return;
					}
					if (__indexg < 334.0f)
					{
						QCPP_RETURNG (g::vr_agtt_refu + 999);
						return;
					}
					if (__indexg < 335.0f)
					{
						QCPP_RETURNG (g::vr_agtt_refu + 1002);
						return;
					}
					if (__indexg < 336.0f)
					{
						QCPP_RETURNG (g::vr_agtt_refu + 1005);
						return;
					}
				}
				if (__indexg < 345.0f)
				{
					if (__indexg < 341.0f)
					{
						if (__indexg < 337.0f)
						{
							QCPP_RETURNG (g::vr_agtt_refu + 1008);
							return;
						}
						if (__indexg < 338.0f)
						{
							QCPP_RETURNG (g::vr_agtt_refu + 1011);
							return;
						}
						if (__indexg < 339.0f)
						{
							QCPP_RETURNG (g::vr_agtt_refu + 1014);
							return;
						}
						if (__indexg < 340.0f)
						{
							QCPP_RETURNG (g::vr_agtt_refu + 1017);
							return;
						}
					}
					if (__indexg < 341.0f)
					{
						QCPP_RETURNG (g::vr_agtt_refu + 1020);
						return;
					}
					if (__indexg < 342.0f)
					{
						QCPP_RETURNG (g::vr_agtt_refu + 1023);
						return;
					}
					if (__indexg < 343.0f)
					{
						QCPP_RETURNG (g::vr_agtt_refu + 1026);
						return;
					}
					if (__indexg < 344.0f)
					{
						QCPP_RETURNG (g::vr_agtt_refu + 1029);
						return;
					}
				}
				if (__indexg < 349.0f)
				{
					if (__indexg < 345.0f)
					{
						QCPP_RETURNG (g::vr_agtt_refu + 1032);
						return;
					}
					if (__indexg < 346.0f)
					{
						QCPP_RETURNG (g::vr_agtt_refu + 1035);
						return;
					}
					if (__indexg < 347.0f)
					{
						QCPP_RETURNG (g::vr_agtt_refu + 1038);
						return;
					}
					if (__indexg < 348.0f)
					{
						QCPP_RETURNG (g::vr_agtt_refu + 1041);
						return;
					}
				}
				if (__indexg < 349.0f)
				{
					QCPP_RETURNG (g::vr_agtt_refu + 1044);
					return;
				}
				if (__indexg < 350.0f)
				{
					QCPP_RETURNG (g::vr_agtt_refu + 1047);
					return;
				}
				if (__indexg < 351.0f)
				{
					QCPP_RETURNG (g::vr_agtt_refu + 1050);
					return;
				}
				if (__indexg < 352.0f)
				{
					QCPP_RETURNG (g::vr_agtt_refu + 1053);
					return;
				}
			}
			if (__indexg < 369.0f)
			{
				if (__indexg < 361.0f)
				{
					if (__indexg < 357.0f)
					{
						if (__indexg < 353.0f)
						{
							QCPP_RETURNG (g::vr_agtt_refu + 1056);
							return;
						}
						if (__indexg < 354.0f)
						{
							QCPP_RETURNG (g::vr_agtt_refu + 1059);
							return;
						}
						if (__indexg < 355.0f)
						{
							QCPP_RETURNG (g::vr_agtt_refu + 1062);
							return;
						}
						if (__indexg < 356.0f)
						{
							QCPP_RETURNG (g::vr_agtt_refu + 1065);
							return;
						}
					}
					if (__indexg < 357.0f)
					{
						QCPP_RETURNG (g::vr_agtt_refu + 1068);
						return;
					}
					if (__indexg < 358.0f)
					{
						QCPP_RETURNG (g::vr_agtt_refu + 1071);
						return;
					}
					if (__indexg < 359.0f)
					{
						QCPP_RETURNG (g::vr_agtt_refu + 1074);
						return;
					}
					if (__indexg < 360.0f)
					{
						QCPP_RETURNG (g::vr_agtt_refu + 1077);
						return;
					}
				}
				if (__indexg < 365.0f)
				{
					if (__indexg < 361.0f)
					{
						QCPP_RETURNG (g::vr_agtt_refu + 1080);
						return;
					}
					if (__indexg < 362.0f)
					{
						QCPP_RETURNG (g::vr_agtt_refu + 1083);
						return;
					}
					if (__indexg < 363.0f)
					{
						QCPP_RETURNG (g::vr_agtt_refu + 1086);
						return;
					}
					if (__indexg < 364.0f)
					{
						QCPP_RETURNG (g::vr_agtt_refu + 1089);
						return;
					}
				}
				if (__indexg < 365.0f)
				{
					QCPP_RETURNG (g::vr_agtt_refu + 1092);
					return;
				}
				if (__indexg < 366.0f)
				{
					QCPP_RETURNG (g::vr_agtt_refu + 1095);
					return;
				}
				if (__indexg < 367.0f)
				{
					QCPP_RETURNG (g::vr_agtt_refu + 1098);
					return;
				}
				if (__indexg < 368.0f)
				{
					QCPP_RETURNG (g::vr_agtt_refu + 1101);
					return;
				}
			}
			if (__indexg < 377.0f)
			{
				if (__indexg < 373.0f)
				{
					if (__indexg < 369.0f)
					{
						QCPP_RETURNG (g::vr_agtt_refu + 1104);
						return;
					}
					if (__indexg < 370.0f)
					{
						QCPP_RETURNG (g::vr_agtt_refu + 1107);
						return;
					}
					if (__indexg < 371.0f)
					{
						QCPP_RETURNG (g::vr_agtt_refu + 1110);
						return;
					}
					if (__indexg < 372.0f)
					{
						QCPP_RETURNG (g::vr_agtt_refu + 1113);
						return;
					}
				}
				if (__indexg < 373.0f)
				{
					QCPP_RETURNG (g::vr_agtt_refu + 1116);
					return;
				}
				if (__indexg < 374.0f)
				{
					QCPP_RETURNG (g::vr_agtt_refu + 1119);
					return;
				}
				if (__indexg < 375.0f)
				{
					QCPP_RETURNG (g::vr_agtt_refu + 1122);
					return;
				}
				if (__indexg < 376.0f)
				{
					QCPP_RETURNG (g::vr_agtt_refu + 1125);
					return;
				}
			}
			if (__indexg < 381.0f)
			{
				if (__indexg < 377.0f)
				{
					QCPP_RETURNG (g::vr_agtt_refu + 1128);
					return;
				}
				if (__indexg < 378.0f)
				{
					QCPP_RETURNG (g::vr_agtt_refu + 1131);
					return;
				}
				if (__indexg < 379.0f)
				{
					QCPP_RETURNG (g::vr_agtt_refu + 1134);
					return;
				}
				if (__indexg < 380.0f)
				{
					QCPP_RETURNG (g::vr_agtt_refu + 1137);
					return;
				}
			}
			if (__indexg < 381.0f)
			{
				QCPP_RETURNG (g::vr_agtt_refu + 1140);
				return;
			}
			if (__indexg < 382.0f)
			{
				QCPP_RETURNG (g::vr_agtt_refu + 1143);
				return;
			}
			if (__indexg < 383.0f)
			{
				QCPP_RETURNG (g::vr_agtt_refu + 1146);
				return;
			}
			if (__indexg < 384.0f)
			{
				QCPP_RETURNG (g::vr_agtt_refu + 1149);
				return;
			}
		}
		if (__indexg < 449.0f)
		{
			if (__indexg < 417.0f)
			{
				if (__indexg < 401.0f)
				{
					if (__indexg < 393.0f)
					{
						if (__indexg < 389.0f)
						{
							if (__indexg < 385.0f)
							{
								QCPP_RETURNG (g::vr_agtt_refu + 1152);
								return;
							}
							if (__indexg < 386.0f)
							{
								QCPP_RETURNG (g::vr_agtt_refu + 1155);
								return;
							}
							if (__indexg < 387.0f)
							{
								QCPP_RETURNG (g::vr_agtt_refu + 1158);
								return;
							}
							if (__indexg < 388.0f)
							{
								QCPP_RETURNG (g::vr_agtt_refu + 1161);
								return;
							}
						}
						if (__indexg < 389.0f)
						{
							QCPP_RETURNG (g::vr_agtt_refu + 1164);
							return;
						}
						if (__indexg < 390.0f)
						{
							QCPP_RETURNG (g::vr_agtt_refu + 1167);
							return;
						}
						if (__indexg < 391.0f)
						{
							QCPP_RETURNG (g::vr_agtt_refu + 1170);
							return;
						}
						if (__indexg < 392.0f)
						{
							QCPP_RETURNG (g::vr_agtt_refu + 1173);
							return;
						}
					}
					if (__indexg < 397.0f)
					{
						if (__indexg < 393.0f)
						{
							QCPP_RETURNG (g::vr_agtt_refu + 1176);
							return;
						}
						if (__indexg < 394.0f)
						{
							QCPP_RETURNG (g::vr_agtt_refu + 1179);
							return;
						}
						if (__indexg < 395.0f)
						{
							QCPP_RETURNG (g::vr_agtt_refu + 1182);
							return;
						}
						if (__indexg < 396.0f)
						{
							QCPP_RETURNG (g::vr_agtt_refu + 1185);
							return;
						}
					}
					if (__indexg < 397.0f)
					{
						QCPP_RETURNG (g::vr_agtt_refu + 1188);
						return;
					}
					if (__indexg < 398.0f)
					{
						QCPP_RETURNG (g::vr_agtt_refu + 1191);
						return;
					}
					if (__indexg < 399.0f)
					{
						QCPP_RETURNG (g::vr_agtt_refu + 1194);
						return;
					}
					if (__indexg < 400.0f)
					{
						QCPP_RETURNG (g::vr_agtt_refu + 1197);
						return;
					}
				}
				if (__indexg < 409.0f)
				{
					if (__indexg < 405.0f)
					{
						if (__indexg < 401.0f)
						{
							QCPP_RETURNG (g::vr_agtt_refu + 1200);
							return;
						}
						if (__indexg < 402.0f)
						{
							QCPP_RETURNG (g::vr_agtt_refu + 1203);
							return;
						}
						if (__indexg < 403.0f)
						{
							QCPP_RETURNG (g::vr_agtt_refu + 1206);
							return;
						}
						if (__indexg < 404.0f)
						{
							QCPP_RETURNG (g::vr_agtt_refu + 1209);
							return;
						}
					}
					if (__indexg < 405.0f)
					{
						QCPP_RETURNG (g::vr_agtt_refu + 1212);
						return;
					}
					if (__indexg < 406.0f)
					{
						QCPP_RETURNG (g::vr_agtt_refu + 1215);
						return;
					}
					if (__indexg < 407.0f)
					{
						QCPP_RETURNG (g::vr_agtt_refu + 1218);
						return;
					}
					if (__indexg < 408.0f)
					{
						QCPP_RETURNG (g::vr_agtt_refu + 1221);
						return;
					}
				}
				if (__indexg < 413.0f)
				{
					if (__indexg < 409.0f)
					{
						QCPP_RETURNG (g::vr_agtt_refu + 1224);
						return;
					}
					if (__indexg < 410.0f)
					{
						QCPP_RETURNG (g::vr_agtt_refu + 1227);
						return;
					}
					if (__indexg < 411.0f)
					{
						QCPP_RETURNG (g::vr_agtt_refu + 1230);
						return;
					}
					if (__indexg < 412.0f)
					{
						QCPP_RETURNG (g::vr_agtt_refu + 1233);
						return;
					}
				}
				if (__indexg < 413.0f)
				{
					QCPP_RETURNG (g::vr_agtt_refu + 1236);
					return;
				}
				if (__indexg < 414.0f)
				{
					QCPP_RETURNG (g::vr_agtt_refu + 1239);
					return;
				}
				if (__indexg < 415.0f)
				{
					QCPP_RETURNG (g::vr_agtt_refu + 1242);
					return;
				}
				if (__indexg < 416.0f)
				{
					QCPP_RETURNG (g::vr_agtt_refu + 1245);
					return;
				}
			}
			if (__indexg < 433.0f)
			{
				if (__indexg < 425.0f)
				{
					if (__indexg < 421.0f)
					{
						if (__indexg < 417.0f)
						{
							QCPP_RETURNG (g::vr_agtt_refu + 1248);
							return;
						}
						if (__indexg < 418.0f)
						{
							QCPP_RETURNG (g::vr_agtt_refu + 1251);
							return;
						}
						if (__indexg < 419.0f)
						{
							QCPP_RETURNG (g::vr_agtt_refu + 1254);
							return;
						}
						if (__indexg < 420.0f)
						{
							QCPP_RETURNG (g::vr_agtt_refu + 1257);
							return;
						}
					}
					if (__indexg < 421.0f)
					{
						QCPP_RETURNG (g::vr_agtt_refu + 1260);
						return;
					}
					if (__indexg < 422.0f)
					{
						QCPP_RETURNG (g::vr_agtt_refu + 1263);
						return;
					}
					if (__indexg < 423.0f)
					{
						QCPP_RETURNG (g::vr_agtt_refu + 1266);
						return;
					}
					if (__indexg < 424.0f)
					{
						QCPP_RETURNG (g::vr_agtt_refu + 1269);
						return;
					}
				}
				if (__indexg < 429.0f)
				{
					if (__indexg < 425.0f)
					{
						QCPP_RETURNG (g::vr_agtt_refu + 1272);
						return;
					}
					if (__indexg < 426.0f)
					{
						QCPP_RETURNG (g::vr_agtt_refu + 1275);
						return;
					}
					if (__indexg < 427.0f)
					{
						QCPP_RETURNG (g::vr_agtt_refu + 1278);
						return;
					}
					if (__indexg < 428.0f)
					{
						QCPP_RETURNG (g::vr_agtt_refu + 1281);
						return;
					}
				}
				if (__indexg < 429.0f)
				{
					QCPP_RETURNG (g::vr_agtt_refu + 1284);
					return;
				}
				if (__indexg < 430.0f)
				{
					QCPP_RETURNG (g::vr_agtt_refu + 1287);
					return;
				}
				if (__indexg < 431.0f)
				{
					QCPP_RETURNG (g::vr_agtt_refu + 1290);
					return;
				}
				if (__indexg < 432.0f)
				{
					QCPP_RETURNG (g::vr_agtt_refu + 1293);
					return;
				}
			}
			if (__indexg < 441.0f)
			{
				if (__indexg < 437.0f)
				{
					if (__indexg < 433.0f)
					{
						QCPP_RETURNG (g::vr_agtt_refu + 1296);
						return;
					}
					if (__indexg < 434.0f)
					{
						QCPP_RETURNG (g::vr_agtt_refu + 1299);
						return;
					}
					if (__indexg < 435.0f)
					{
						QCPP_RETURNG (g::vr_agtt_refu + 1302);
						return;
					}
					if (__indexg < 436.0f)
					{
						QCPP_RETURNG (g::vr_agtt_refu + 1305);
						return;
					}
				}
				if (__indexg < 437.0f)
				{
					QCPP_RETURNG (g::vr_agtt_refu + 1308);
					return;
				}
				if (__indexg < 438.0f)
				{
					QCPP_RETURNG (g::vr_agtt_refu + 1311);
					return;
				}
				if (__indexg < 439.0f)
				{
					QCPP_RETURNG (g::vr_agtt_refu + 1314);
					return;
				}
				if (__indexg < 440.0f)
				{
					QCPP_RETURNG (g::vr_agtt_refu + 1317);
					return;
				}
			}
			if (__indexg < 445.0f)
			{
				if (__indexg < 441.0f)
				{
					QCPP_RETURNG (g::vr_agtt_refu + 1320);
					return;
				}
				if (__indexg < 442.0f)
				{
					QCPP_RETURNG (g::vr_agtt_refu + 1323);
					return;
				}
				if (__indexg < 443.0f)
				{
					QCPP_RETURNG (g::vr_agtt_refu + 1326);
					return;
				}
				if (__indexg < 444.0f)
				{
					QCPP_RETURNG (g::vr_agtt_refu + 1329);
					return;
				}
			}
			if (__indexg < 445.0f)
			{
				QCPP_RETURNG (g::vr_agtt_refu + 1332);
				return;
			}
			if (__indexg < 446.0f)
			{
				QCPP_RETURNG (g::vr_agtt_refu + 1335);
				return;
			}
			if (__indexg < 447.0f)
			{
				QCPP_RETURNG (g::vr_agtt_refu + 1338);
				return;
			}
			if (__indexg < 448.0f)
			{
				QCPP_RETURNG (g::vr_agtt_refu + 1341);
				return;
			}
		}
		if (__indexg < 481.0f)
		{
			if (__indexg < 465.0f)
			{
				if (__indexg < 457.0f)
				{
					if (__indexg < 453.0f)
					{
						if (__indexg < 449.0f)
						{
							QCPP_RETURNG (g::vr_agtt_refu + 1344);
							return;
						}
						if (__indexg < 450.0f)
						{
							QCPP_RETURNG (g::vr_agtt_refu + 1347);
							return;
						}
						if (__indexg < 451.0f)
						{
							QCPP_RETURNG (g::vr_agtt_refu + 1350);
							return;
						}
						if (__indexg < 452.0f)
						{
							QCPP_RETURNG (g::vr_agtt_refu + 1353);
							return;
						}
					}
					if (__indexg < 453.0f)
					{
						QCPP_RETURNG (g::vr_agtt_refu + 1356);
						return;
					}
					if (__indexg < 454.0f)
					{
						QCPP_RETURNG (g::vr_agtt_refu + 1359);
						return;
					}
					if (__indexg < 455.0f)
					{
						QCPP_RETURNG (g::vr_agtt_refu + 1362);
						return;
					}
					if (__indexg < 456.0f)
					{
						QCPP_RETURNG (g::vr_agtt_refu + 1365);
						return;
					}
				}
				if (__indexg < 461.0f)
				{
					if (__indexg < 457.0f)
					{
						QCPP_RETURNG (g::vr_agtt_refu + 1368);
						return;
					}
					if (__indexg < 458.0f)
					{
						QCPP_RETURNG (g::vr_agtt_refu + 1371);
						return;
					}
					if (__indexg < 459.0f)
					{
						QCPP_RETURNG (g::vr_agtt_refu + 1374);
						return;
					}
					if (__indexg < 460.0f)
					{
						QCPP_RETURNG (g::vr_agtt_refu + 1377);
						return;
					}
				}
				if (__indexg < 461.0f)
				{
					QCPP_RETURNG (g::vr_agtt_refu + 1380);
					return;
				}
				if (__indexg < 462.0f)
				{
					QCPP_RETURNG (g::vr_agtt_refu + 1383);
					return;
				}
				if (__indexg < 463.0f)
				{
					QCPP_RETURNG (g::vr_agtt_refu + 1386);
					return;
				}
				if (__indexg < 464.0f)
				{
					QCPP_RETURNG (g::vr_agtt_refu + 1389);
					return;
				}
			}
			if (__indexg < 473.0f)
			{
				if (__indexg < 469.0f)
				{
					if (__indexg < 465.0f)
					{
						QCPP_RETURNG (g::vr_agtt_refu + 1392);
						return;
					}
					if (__indexg < 466.0f)
					{
						QCPP_RETURNG (g::vr_agtt_refu + 1395);
						return;
					}
					if (__indexg < 467.0f)
					{
						QCPP_RETURNG (g::vr_agtt_refu + 1398);
						return;
					}
					if (__indexg < 468.0f)
					{
						QCPP_RETURNG (g::vr_agtt_refu + 1401);
						return;
					}
				}
				if (__indexg < 469.0f)
				{
					QCPP_RETURNG (g::vr_agtt_refu + 1404);
					return;
				}
				if (__indexg < 470.0f)
				{
					QCPP_RETURNG (g::vr_agtt_refu + 1407);
					return;
				}
				if (__indexg < 471.0f)
				{
					QCPP_RETURNG (g::vr_agtt_refu + 1410);
					return;
				}
				if (__indexg < 472.0f)
				{
					QCPP_RETURNG (g::vr_agtt_refu + 1413);
					return;
				}
			}
			if (__indexg < 477.0f)
			{
				if (__indexg < 473.0f)
				{
					QCPP_RETURNG (g::vr_agtt_refu + 1416);
					return;
				}
				if (__indexg < 474.0f)
				{
					QCPP_RETURNG (g::vr_agtt_refu + 1419);
					return;
				}
				if (__indexg < 475.0f)
				{
					QCPP_RETURNG (g::vr_agtt_refu + 1422);
					return;
				}
				if (__indexg < 476.0f)
				{
					QCPP_RETURNG (g::vr_agtt_refu + 1425);
					return;
				}
			}
			if (__indexg < 477.0f)
			{
				QCPP_RETURNG (g::vr_agtt_refu + 1428);
				return;
			}
			if (__indexg < 478.0f)
			{
				QCPP_RETURNG (g::vr_agtt_refu + 1431);
				return;
			}
			if (__indexg < 479.0f)
			{
				QCPP_RETURNG (g::vr_agtt_refu + 1434);
				return;
			}
			if (__indexg < 480.0f)
			{
				QCPP_RETURNG (g::vr_agtt_refu + 1437);
				return;
			}
		}
		if (__indexg < 497.0f)
		{
			if (__indexg < 489.0f)
			{
				if (__indexg < 485.0f)
				{
					if (__indexg < 481.0f)
					{
						QCPP_RETURNG (g::vr_agtt_refu + 1440);
						return;
					}
					if (__indexg < 482.0f)
					{
						QCPP_RETURNG (g::vr_agtt_refu + 1443);
						return;
					}
					if (__indexg < 483.0f)
					{
						QCPP_RETURNG (g::vr_agtt_refu + 1446);
						return;
					}
					if (__indexg < 484.0f)
					{
						QCPP_RETURNG (g::vr_agtt_refu + 1449);
						return;
					}
				}
				if (__indexg < 485.0f)
				{
					QCPP_RETURNG (g::vr_agtt_refu + 1452);
					return;
				}
				if (__indexg < 486.0f)
				{
					QCPP_RETURNG (g::vr_agtt_refu + 1455);
					return;
				}
				if (__indexg < 487.0f)
				{
					QCPP_RETURNG (g::vr_agtt_refu + 1458);
					return;
				}
				if (__indexg < 488.0f)
				{
					QCPP_RETURNG (g::vr_agtt_refu + 1461);
					return;
				}
			}
			if (__indexg < 493.0f)
			{
				if (__indexg < 489.0f)
				{
					QCPP_RETURNG (g::vr_agtt_refu + 1464);
					return;
				}
				if (__indexg < 490.0f)
				{
					QCPP_RETURNG (g::vr_agtt_refu + 1467);
					return;
				}
				if (__indexg < 491.0f)
				{
					QCPP_RETURNG (g::vr_agtt_refu + 1470);
					return;
				}
				if (__indexg < 492.0f)
				{
					QCPP_RETURNG (g::vr_agtt_refu + 1473);
					return;
				}
			}
			if (__indexg < 493.0f)
			{
				QCPP_RETURNG (g::vr_agtt_refu + 1476);
				return;
			}
			if (__indexg < 494.0f)
			{
				QCPP_RETURNG (g::vr_agtt_refu + 1479);
				return;
			}
			if (__indexg < 495.0f)
			{
				QCPP_RETURNG (g::vr_agtt_refu + 1482);
				return;
			}
			if (__indexg < 496.0f)
			{
				QCPP_RETURNG (g::vr_agtt_refu + 1485);
				return;
			}
		}
		if (__indexg < 505.0f)
		{
			if (__indexg < 501.0f)
			{
				if (__indexg < 497.0f)
				{
					QCPP_RETURNG (g::vr_agtt_refu + 1488);
					return;
				}
				if (__indexg < 498.0f)
				{
					QCPP_RETURNG (g::vr_agtt_refu + 1491);
					return;
				}
				if (__indexg < 499.0f)
				{
					QCPP_RETURNG (g::vr_agtt_refu + 1494);
					return;
				}
				if (__indexg < 500.0f)
				{
					QCPP_RETURNG (g::vr_agtt_refu + 1497);
					return;
				}
			}
			if (__indexg < 501.0f)
			{
				QCPP_RETURNG (g::vr_agtt_refu + 1500);
				return;
			}
			if (__indexg < 502.0f)
			{
				QCPP_RETURNG (g::vr_agtt_refu + 1503);
				return;
			}
			if (__indexg < 503.0f)
			{
				QCPP_RETURNG (g::vr_agtt_refu + 1506);
				return;
			}
			if (__indexg < 504.0f)
			{
				QCPP_RETURNG (g::vr_agtt_refu + 1509);
				return;
			}
		}
		if (__indexg < 509.0f)
		{
			if (__indexg < 505.0f)
			{
				QCPP_RETURNG (g::vr_agtt_refu + 1512);
				return;
			}
			if (__indexg < 506.0f)
			{
				QCPP_RETURNG (g::vr_agtt_refu + 1515);
				return;
			}
			if (__indexg < 507.0f)
			{
				QCPP_RETURNG (g::vr_agtt_refu + 1518);
				return;
			}
			if (__indexg < 508.0f)
			{
				QCPP_RETURNG (g::vr_agtt_refu + 1521);
				return;
			}
		}
		if (__indexg < 509.0f)
		{
			QCPP_RETURNG (g::vr_agtt_refu + 1524);
			return;
		}
		if (__indexg < 510.0f)
		{
			QCPP_RETURNG (g::vr_agtt_refu + 1527);
			return;
		}
		if (__indexg < 511.0f)
		{
			QCPP_RETURNG (g::vr_agtt_refu + 1530);
			return;
		}
		if (__indexg < 512.0f)
		{
			QCPP_RETURNG (g::vr_agtt_refu + 1533);
			return;
		}
	}
	bi::error (bi::sprintf (qstr::bounds_check_failed_0_g_g, __indexg, 512.0f));
	QCPP_RETURNG (g::vr_agtt_refu + 1533);
	return;
}

// vr_agtune_test.qc:50
void ArraySet_vr_agtt_ref (float indexs___, glm::vec3 value___)
{
	QCPP_ENTERF (25151);
	// vector vr_agtt_ref[512]; // swing: the reference swing's weapon forward, each frame
	if (!(indexs___ < 0.0f))
	{
		if (!(indexs___ >= 512.0f))
		{
			if (indexs___ < 257.0f)
			{
				if (indexs___ < 129.0f)
				{
					if (indexs___ < 65.0f)
					{
						if (indexs___ < 33.0f)
						{
							if (indexs___ < 17.0f)
							{
								if (indexs___ < 9.0f)
								{
									if (indexs___ < 5.0f)
									{
										if (indexs___ < 1.0f)
										{
											G->vr_agtt_ref[0] = value___;
											QCPP_LEAVE ();
											return;
										}
										if (indexs___ < 2.0f)
										{
											G->vr_agtt_ref[1] = value___;
											QCPP_LEAVE ();
											return;
										}
										if (indexs___ < 3.0f)
										{
											G->vr_agtt_ref[2] = value___;
											QCPP_LEAVE ();
											return;
										}
										if (indexs___ < 4.0f)
										{
											G->vr_agtt_ref[3] = value___;
											QCPP_LEAVE ();
											return;
										}
									}
									if (indexs___ < 5.0f)
									{
										G->vr_agtt_ref[4] = value___;
										QCPP_LEAVE ();
										return;
									}
									if (indexs___ < 6.0f)
									{
										G->vr_agtt_ref[5] = value___;
										QCPP_LEAVE ();
										return;
									}
									if (indexs___ < 7.0f)
									{
										G->vr_agtt_ref[6] = value___;
										QCPP_LEAVE ();
										return;
									}
									if (indexs___ < 8.0f)
									{
										G->vr_agtt_ref[7] = value___;
										QCPP_LEAVE ();
										return;
									}
								}
								if (indexs___ < 13.0f)
								{
									if (indexs___ < 9.0f)
									{
										G->vr_agtt_ref[8] = value___;
										QCPP_LEAVE ();
										return;
									}
									if (indexs___ < 10.0f)
									{
										G->vr_agtt_ref[9] = value___;
										QCPP_LEAVE ();
										return;
									}
									if (indexs___ < 11.0f)
									{
										G->vr_agtt_ref[10] = value___;
										QCPP_LEAVE ();
										return;
									}
									if (indexs___ < 12.0f)
									{
										G->vr_agtt_ref[11] = value___;
										QCPP_LEAVE ();
										return;
									}
								}
								if (indexs___ < 13.0f)
								{
									G->vr_agtt_ref[12] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 14.0f)
								{
									G->vr_agtt_ref[13] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 15.0f)
								{
									G->vr_agtt_ref[14] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 16.0f)
								{
									G->vr_agtt_ref[15] = value___;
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
										G->vr_agtt_ref[16] = value___;
										QCPP_LEAVE ();
										return;
									}
									if (indexs___ < 18.0f)
									{
										G->vr_agtt_ref[17] = value___;
										QCPP_LEAVE ();
										return;
									}
									if (indexs___ < 19.0f)
									{
										G->vr_agtt_ref[18] = value___;
										QCPP_LEAVE ();
										return;
									}
									if (indexs___ < 20.0f)
									{
										G->vr_agtt_ref[19] = value___;
										QCPP_LEAVE ();
										return;
									}
								}
								if (indexs___ < 21.0f)
								{
									G->vr_agtt_ref[20] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 22.0f)
								{
									G->vr_agtt_ref[21] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 23.0f)
								{
									G->vr_agtt_ref[22] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 24.0f)
								{
									G->vr_agtt_ref[23] = value___;
									QCPP_LEAVE ();
									return;
								}
							}
							if (indexs___ < 29.0f)
							{
								if (indexs___ < 25.0f)
								{
									G->vr_agtt_ref[24] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 26.0f)
								{
									G->vr_agtt_ref[25] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 27.0f)
								{
									G->vr_agtt_ref[26] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 28.0f)
								{
									G->vr_agtt_ref[27] = value___;
									QCPP_LEAVE ();
									return;
								}
							}
							if (indexs___ < 29.0f)
							{
								G->vr_agtt_ref[28] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 30.0f)
							{
								G->vr_agtt_ref[29] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 31.0f)
							{
								G->vr_agtt_ref[30] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 32.0f)
							{
								G->vr_agtt_ref[31] = value___;
								QCPP_LEAVE ();
								return;
							}
						}
						if (indexs___ < 49.0f)
						{
							if (indexs___ < 41.0f)
							{
								if (indexs___ < 37.0f)
								{
									if (indexs___ < 33.0f)
									{
										G->vr_agtt_ref[32] = value___;
										QCPP_LEAVE ();
										return;
									}
									if (indexs___ < 34.0f)
									{
										G->vr_agtt_ref[33] = value___;
										QCPP_LEAVE ();
										return;
									}
									if (indexs___ < 35.0f)
									{
										G->vr_agtt_ref[34] = value___;
										QCPP_LEAVE ();
										return;
									}
									if (indexs___ < 36.0f)
									{
										G->vr_agtt_ref[35] = value___;
										QCPP_LEAVE ();
										return;
									}
								}
								if (indexs___ < 37.0f)
								{
									G->vr_agtt_ref[36] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 38.0f)
								{
									G->vr_agtt_ref[37] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 39.0f)
								{
									G->vr_agtt_ref[38] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 40.0f)
								{
									G->vr_agtt_ref[39] = value___;
									QCPP_LEAVE ();
									return;
								}
							}
							if (indexs___ < 45.0f)
							{
								if (indexs___ < 41.0f)
								{
									G->vr_agtt_ref[40] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 42.0f)
								{
									G->vr_agtt_ref[41] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 43.0f)
								{
									G->vr_agtt_ref[42] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 44.0f)
								{
									G->vr_agtt_ref[43] = value___;
									QCPP_LEAVE ();
									return;
								}
							}
							if (indexs___ < 45.0f)
							{
								G->vr_agtt_ref[44] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 46.0f)
							{
								G->vr_agtt_ref[45] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 47.0f)
							{
								G->vr_agtt_ref[46] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 48.0f)
							{
								G->vr_agtt_ref[47] = value___;
								QCPP_LEAVE ();
								return;
							}
						}
						if (indexs___ < 57.0f)
						{
							if (indexs___ < 53.0f)
							{
								if (indexs___ < 49.0f)
								{
									G->vr_agtt_ref[48] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 50.0f)
								{
									G->vr_agtt_ref[49] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 51.0f)
								{
									G->vr_agtt_ref[50] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 52.0f)
								{
									G->vr_agtt_ref[51] = value___;
									QCPP_LEAVE ();
									return;
								}
							}
							if (indexs___ < 53.0f)
							{
								G->vr_agtt_ref[52] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 54.0f)
							{
								G->vr_agtt_ref[53] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 55.0f)
							{
								G->vr_agtt_ref[54] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 56.0f)
							{
								G->vr_agtt_ref[55] = value___;
								QCPP_LEAVE ();
								return;
							}
						}
						if (indexs___ < 61.0f)
						{
							if (indexs___ < 57.0f)
							{
								G->vr_agtt_ref[56] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 58.0f)
							{
								G->vr_agtt_ref[57] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 59.0f)
							{
								G->vr_agtt_ref[58] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 60.0f)
							{
								G->vr_agtt_ref[59] = value___;
								QCPP_LEAVE ();
								return;
							}
						}
						if (indexs___ < 61.0f)
						{
							G->vr_agtt_ref[60] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 62.0f)
						{
							G->vr_agtt_ref[61] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 63.0f)
						{
							G->vr_agtt_ref[62] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 64.0f)
						{
							G->vr_agtt_ref[63] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 97.0f)
					{
						if (indexs___ < 81.0f)
						{
							if (indexs___ < 73.0f)
							{
								if (indexs___ < 69.0f)
								{
									if (indexs___ < 65.0f)
									{
										G->vr_agtt_ref[64] = value___;
										QCPP_LEAVE ();
										return;
									}
									if (indexs___ < 66.0f)
									{
										G->vr_agtt_ref[65] = value___;
										QCPP_LEAVE ();
										return;
									}
									if (indexs___ < 67.0f)
									{
										G->vr_agtt_ref[66] = value___;
										QCPP_LEAVE ();
										return;
									}
									if (indexs___ < 68.0f)
									{
										G->vr_agtt_ref[67] = value___;
										QCPP_LEAVE ();
										return;
									}
								}
								if (indexs___ < 69.0f)
								{
									G->vr_agtt_ref[68] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 70.0f)
								{
									G->vr_agtt_ref[69] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 71.0f)
								{
									G->vr_agtt_ref[70] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 72.0f)
								{
									G->vr_agtt_ref[71] = value___;
									QCPP_LEAVE ();
									return;
								}
							}
							if (indexs___ < 77.0f)
							{
								if (indexs___ < 73.0f)
								{
									G->vr_agtt_ref[72] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 74.0f)
								{
									G->vr_agtt_ref[73] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 75.0f)
								{
									G->vr_agtt_ref[74] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 76.0f)
								{
									G->vr_agtt_ref[75] = value___;
									QCPP_LEAVE ();
									return;
								}
							}
							if (indexs___ < 77.0f)
							{
								G->vr_agtt_ref[76] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 78.0f)
							{
								G->vr_agtt_ref[77] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 79.0f)
							{
								G->vr_agtt_ref[78] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 80.0f)
							{
								G->vr_agtt_ref[79] = value___;
								QCPP_LEAVE ();
								return;
							}
						}
						if (indexs___ < 89.0f)
						{
							if (indexs___ < 85.0f)
							{
								if (indexs___ < 81.0f)
								{
									G->vr_agtt_ref[80] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 82.0f)
								{
									G->vr_agtt_ref[81] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 83.0f)
								{
									G->vr_agtt_ref[82] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 84.0f)
								{
									G->vr_agtt_ref[83] = value___;
									QCPP_LEAVE ();
									return;
								}
							}
							if (indexs___ < 85.0f)
							{
								G->vr_agtt_ref[84] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 86.0f)
							{
								G->vr_agtt_ref[85] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 87.0f)
							{
								G->vr_agtt_ref[86] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 88.0f)
							{
								G->vr_agtt_ref[87] = value___;
								QCPP_LEAVE ();
								return;
							}
						}
						if (indexs___ < 93.0f)
						{
							if (indexs___ < 89.0f)
							{
								G->vr_agtt_ref[88] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 90.0f)
							{
								G->vr_agtt_ref[89] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 91.0f)
							{
								G->vr_agtt_ref[90] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 92.0f)
							{
								G->vr_agtt_ref[91] = value___;
								QCPP_LEAVE ();
								return;
							}
						}
						if (indexs___ < 93.0f)
						{
							G->vr_agtt_ref[92] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 94.0f)
						{
							G->vr_agtt_ref[93] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 95.0f)
						{
							G->vr_agtt_ref[94] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 96.0f)
						{
							G->vr_agtt_ref[95] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 113.0f)
					{
						if (indexs___ < 105.0f)
						{
							if (indexs___ < 101.0f)
							{
								if (indexs___ < 97.0f)
								{
									G->vr_agtt_ref[96] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 98.0f)
								{
									G->vr_agtt_ref[97] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 99.0f)
								{
									G->vr_agtt_ref[98] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 100.0f)
								{
									G->vr_agtt_ref[99] = value___;
									QCPP_LEAVE ();
									return;
								}
							}
							if (indexs___ < 101.0f)
							{
								G->vr_agtt_ref[100] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 102.0f)
							{
								G->vr_agtt_ref[101] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 103.0f)
							{
								G->vr_agtt_ref[102] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 104.0f)
							{
								G->vr_agtt_ref[103] = value___;
								QCPP_LEAVE ();
								return;
							}
						}
						if (indexs___ < 109.0f)
						{
							if (indexs___ < 105.0f)
							{
								G->vr_agtt_ref[104] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 106.0f)
							{
								G->vr_agtt_ref[105] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 107.0f)
							{
								G->vr_agtt_ref[106] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 108.0f)
							{
								G->vr_agtt_ref[107] = value___;
								QCPP_LEAVE ();
								return;
							}
						}
						if (indexs___ < 109.0f)
						{
							G->vr_agtt_ref[108] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 110.0f)
						{
							G->vr_agtt_ref[109] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 111.0f)
						{
							G->vr_agtt_ref[110] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 112.0f)
						{
							G->vr_agtt_ref[111] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 121.0f)
					{
						if (indexs___ < 117.0f)
						{
							if (indexs___ < 113.0f)
							{
								G->vr_agtt_ref[112] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 114.0f)
							{
								G->vr_agtt_ref[113] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 115.0f)
							{
								G->vr_agtt_ref[114] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 116.0f)
							{
								G->vr_agtt_ref[115] = value___;
								QCPP_LEAVE ();
								return;
							}
						}
						if (indexs___ < 117.0f)
						{
							G->vr_agtt_ref[116] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 118.0f)
						{
							G->vr_agtt_ref[117] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 119.0f)
						{
							G->vr_agtt_ref[118] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 120.0f)
						{
							G->vr_agtt_ref[119] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 125.0f)
					{
						if (indexs___ < 121.0f)
						{
							G->vr_agtt_ref[120] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 122.0f)
						{
							G->vr_agtt_ref[121] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 123.0f)
						{
							G->vr_agtt_ref[122] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 124.0f)
						{
							G->vr_agtt_ref[123] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 125.0f)
					{
						G->vr_agtt_ref[124] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 126.0f)
					{
						G->vr_agtt_ref[125] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 127.0f)
					{
						G->vr_agtt_ref[126] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 128.0f)
					{
						G->vr_agtt_ref[127] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 193.0f)
				{
					if (indexs___ < 161.0f)
					{
						if (indexs___ < 145.0f)
						{
							if (indexs___ < 137.0f)
							{
								if (indexs___ < 133.0f)
								{
									if (indexs___ < 129.0f)
									{
										G->vr_agtt_ref[128] = value___;
										QCPP_LEAVE ();
										return;
									}
									if (indexs___ < 130.0f)
									{
										G->vr_agtt_ref[129] = value___;
										QCPP_LEAVE ();
										return;
									}
									if (indexs___ < 131.0f)
									{
										G->vr_agtt_ref[130] = value___;
										QCPP_LEAVE ();
										return;
									}
									if (indexs___ < 132.0f)
									{
										G->vr_agtt_ref[131] = value___;
										QCPP_LEAVE ();
										return;
									}
								}
								if (indexs___ < 133.0f)
								{
									G->vr_agtt_ref[132] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 134.0f)
								{
									G->vr_agtt_ref[133] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 135.0f)
								{
									G->vr_agtt_ref[134] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 136.0f)
								{
									G->vr_agtt_ref[135] = value___;
									QCPP_LEAVE ();
									return;
								}
							}
							if (indexs___ < 141.0f)
							{
								if (indexs___ < 137.0f)
								{
									G->vr_agtt_ref[136] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 138.0f)
								{
									G->vr_agtt_ref[137] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 139.0f)
								{
									G->vr_agtt_ref[138] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 140.0f)
								{
									G->vr_agtt_ref[139] = value___;
									QCPP_LEAVE ();
									return;
								}
							}
							if (indexs___ < 141.0f)
							{
								G->vr_agtt_ref[140] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 142.0f)
							{
								G->vr_agtt_ref[141] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 143.0f)
							{
								G->vr_agtt_ref[142] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 144.0f)
							{
								G->vr_agtt_ref[143] = value___;
								QCPP_LEAVE ();
								return;
							}
						}
						if (indexs___ < 153.0f)
						{
							if (indexs___ < 149.0f)
							{
								if (indexs___ < 145.0f)
								{
									G->vr_agtt_ref[144] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 146.0f)
								{
									G->vr_agtt_ref[145] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 147.0f)
								{
									G->vr_agtt_ref[146] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 148.0f)
								{
									G->vr_agtt_ref[147] = value___;
									QCPP_LEAVE ();
									return;
								}
							}
							if (indexs___ < 149.0f)
							{
								G->vr_agtt_ref[148] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 150.0f)
							{
								G->vr_agtt_ref[149] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 151.0f)
							{
								G->vr_agtt_ref[150] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 152.0f)
							{
								G->vr_agtt_ref[151] = value___;
								QCPP_LEAVE ();
								return;
							}
						}
						if (indexs___ < 157.0f)
						{
							if (indexs___ < 153.0f)
							{
								G->vr_agtt_ref[152] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 154.0f)
							{
								G->vr_agtt_ref[153] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 155.0f)
							{
								G->vr_agtt_ref[154] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 156.0f)
							{
								G->vr_agtt_ref[155] = value___;
								QCPP_LEAVE ();
								return;
							}
						}
						if (indexs___ < 157.0f)
						{
							G->vr_agtt_ref[156] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 158.0f)
						{
							G->vr_agtt_ref[157] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 159.0f)
						{
							G->vr_agtt_ref[158] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 160.0f)
						{
							G->vr_agtt_ref[159] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 177.0f)
					{
						if (indexs___ < 169.0f)
						{
							if (indexs___ < 165.0f)
							{
								if (indexs___ < 161.0f)
								{
									G->vr_agtt_ref[160] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 162.0f)
								{
									G->vr_agtt_ref[161] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 163.0f)
								{
									G->vr_agtt_ref[162] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 164.0f)
								{
									G->vr_agtt_ref[163] = value___;
									QCPP_LEAVE ();
									return;
								}
							}
							if (indexs___ < 165.0f)
							{
								G->vr_agtt_ref[164] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 166.0f)
							{
								G->vr_agtt_ref[165] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 167.0f)
							{
								G->vr_agtt_ref[166] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 168.0f)
							{
								G->vr_agtt_ref[167] = value___;
								QCPP_LEAVE ();
								return;
							}
						}
						if (indexs___ < 173.0f)
						{
							if (indexs___ < 169.0f)
							{
								G->vr_agtt_ref[168] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 170.0f)
							{
								G->vr_agtt_ref[169] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 171.0f)
							{
								G->vr_agtt_ref[170] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 172.0f)
							{
								G->vr_agtt_ref[171] = value___;
								QCPP_LEAVE ();
								return;
							}
						}
						if (indexs___ < 173.0f)
						{
							G->vr_agtt_ref[172] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 174.0f)
						{
							G->vr_agtt_ref[173] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 175.0f)
						{
							G->vr_agtt_ref[174] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 176.0f)
						{
							G->vr_agtt_ref[175] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 185.0f)
					{
						if (indexs___ < 181.0f)
						{
							if (indexs___ < 177.0f)
							{
								G->vr_agtt_ref[176] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 178.0f)
							{
								G->vr_agtt_ref[177] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 179.0f)
							{
								G->vr_agtt_ref[178] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 180.0f)
							{
								G->vr_agtt_ref[179] = value___;
								QCPP_LEAVE ();
								return;
							}
						}
						if (indexs___ < 181.0f)
						{
							G->vr_agtt_ref[180] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 182.0f)
						{
							G->vr_agtt_ref[181] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 183.0f)
						{
							G->vr_agtt_ref[182] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 184.0f)
						{
							G->vr_agtt_ref[183] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 189.0f)
					{
						if (indexs___ < 185.0f)
						{
							G->vr_agtt_ref[184] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 186.0f)
						{
							G->vr_agtt_ref[185] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 187.0f)
						{
							G->vr_agtt_ref[186] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 188.0f)
						{
							G->vr_agtt_ref[187] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 189.0f)
					{
						G->vr_agtt_ref[188] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 190.0f)
					{
						G->vr_agtt_ref[189] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 191.0f)
					{
						G->vr_agtt_ref[190] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 192.0f)
					{
						G->vr_agtt_ref[191] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 225.0f)
				{
					if (indexs___ < 209.0f)
					{
						if (indexs___ < 201.0f)
						{
							if (indexs___ < 197.0f)
							{
								if (indexs___ < 193.0f)
								{
									G->vr_agtt_ref[192] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 194.0f)
								{
									G->vr_agtt_ref[193] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 195.0f)
								{
									G->vr_agtt_ref[194] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 196.0f)
								{
									G->vr_agtt_ref[195] = value___;
									QCPP_LEAVE ();
									return;
								}
							}
							if (indexs___ < 197.0f)
							{
								G->vr_agtt_ref[196] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 198.0f)
							{
								G->vr_agtt_ref[197] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 199.0f)
							{
								G->vr_agtt_ref[198] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 200.0f)
							{
								G->vr_agtt_ref[199] = value___;
								QCPP_LEAVE ();
								return;
							}
						}
						if (indexs___ < 205.0f)
						{
							if (indexs___ < 201.0f)
							{
								G->vr_agtt_ref[200] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 202.0f)
							{
								G->vr_agtt_ref[201] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 203.0f)
							{
								G->vr_agtt_ref[202] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 204.0f)
							{
								G->vr_agtt_ref[203] = value___;
								QCPP_LEAVE ();
								return;
							}
						}
						if (indexs___ < 205.0f)
						{
							G->vr_agtt_ref[204] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 206.0f)
						{
							G->vr_agtt_ref[205] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 207.0f)
						{
							G->vr_agtt_ref[206] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 208.0f)
						{
							G->vr_agtt_ref[207] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 217.0f)
					{
						if (indexs___ < 213.0f)
						{
							if (indexs___ < 209.0f)
							{
								G->vr_agtt_ref[208] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 210.0f)
							{
								G->vr_agtt_ref[209] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 211.0f)
							{
								G->vr_agtt_ref[210] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 212.0f)
							{
								G->vr_agtt_ref[211] = value___;
								QCPP_LEAVE ();
								return;
							}
						}
						if (indexs___ < 213.0f)
						{
							G->vr_agtt_ref[212] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 214.0f)
						{
							G->vr_agtt_ref[213] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 215.0f)
						{
							G->vr_agtt_ref[214] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 216.0f)
						{
							G->vr_agtt_ref[215] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 221.0f)
					{
						if (indexs___ < 217.0f)
						{
							G->vr_agtt_ref[216] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 218.0f)
						{
							G->vr_agtt_ref[217] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 219.0f)
						{
							G->vr_agtt_ref[218] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 220.0f)
						{
							G->vr_agtt_ref[219] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 221.0f)
					{
						G->vr_agtt_ref[220] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 222.0f)
					{
						G->vr_agtt_ref[221] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 223.0f)
					{
						G->vr_agtt_ref[222] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 224.0f)
					{
						G->vr_agtt_ref[223] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 241.0f)
				{
					if (indexs___ < 233.0f)
					{
						if (indexs___ < 229.0f)
						{
							if (indexs___ < 225.0f)
							{
								G->vr_agtt_ref[224] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 226.0f)
							{
								G->vr_agtt_ref[225] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 227.0f)
							{
								G->vr_agtt_ref[226] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 228.0f)
							{
								G->vr_agtt_ref[227] = value___;
								QCPP_LEAVE ();
								return;
							}
						}
						if (indexs___ < 229.0f)
						{
							G->vr_agtt_ref[228] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 230.0f)
						{
							G->vr_agtt_ref[229] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 231.0f)
						{
							G->vr_agtt_ref[230] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 232.0f)
						{
							G->vr_agtt_ref[231] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 237.0f)
					{
						if (indexs___ < 233.0f)
						{
							G->vr_agtt_ref[232] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 234.0f)
						{
							G->vr_agtt_ref[233] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 235.0f)
						{
							G->vr_agtt_ref[234] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 236.0f)
						{
							G->vr_agtt_ref[235] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 237.0f)
					{
						G->vr_agtt_ref[236] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 238.0f)
					{
						G->vr_agtt_ref[237] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 239.0f)
					{
						G->vr_agtt_ref[238] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 240.0f)
					{
						G->vr_agtt_ref[239] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 249.0f)
				{
					if (indexs___ < 245.0f)
					{
						if (indexs___ < 241.0f)
						{
							G->vr_agtt_ref[240] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 242.0f)
						{
							G->vr_agtt_ref[241] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 243.0f)
						{
							G->vr_agtt_ref[242] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 244.0f)
						{
							G->vr_agtt_ref[243] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 245.0f)
					{
						G->vr_agtt_ref[244] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 246.0f)
					{
						G->vr_agtt_ref[245] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 247.0f)
					{
						G->vr_agtt_ref[246] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 248.0f)
					{
						G->vr_agtt_ref[247] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 253.0f)
				{
					if (indexs___ < 249.0f)
					{
						G->vr_agtt_ref[248] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 250.0f)
					{
						G->vr_agtt_ref[249] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 251.0f)
					{
						G->vr_agtt_ref[250] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 252.0f)
					{
						G->vr_agtt_ref[251] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 253.0f)
				{
					G->vr_agtt_ref[252] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 254.0f)
				{
					G->vr_agtt_ref[253] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 255.0f)
				{
					G->vr_agtt_ref[254] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 256.0f)
				{
					G->vr_agtt_ref[255] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 385.0f)
			{
				if (indexs___ < 321.0f)
				{
					if (indexs___ < 289.0f)
					{
						if (indexs___ < 273.0f)
						{
							if (indexs___ < 265.0f)
							{
								if (indexs___ < 261.0f)
								{
									if (indexs___ < 257.0f)
									{
										G->vr_agtt_ref[256] = value___;
										QCPP_LEAVE ();
										return;
									}
									if (indexs___ < 258.0f)
									{
										G->vr_agtt_ref[257] = value___;
										QCPP_LEAVE ();
										return;
									}
									if (indexs___ < 259.0f)
									{
										G->vr_agtt_ref[258] = value___;
										QCPP_LEAVE ();
										return;
									}
									if (indexs___ < 260.0f)
									{
										G->vr_agtt_ref[259] = value___;
										QCPP_LEAVE ();
										return;
									}
								}
								if (indexs___ < 261.0f)
								{
									G->vr_agtt_ref[260] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 262.0f)
								{
									G->vr_agtt_ref[261] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 263.0f)
								{
									G->vr_agtt_ref[262] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 264.0f)
								{
									G->vr_agtt_ref[263] = value___;
									QCPP_LEAVE ();
									return;
								}
							}
							if (indexs___ < 269.0f)
							{
								if (indexs___ < 265.0f)
								{
									G->vr_agtt_ref[264] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 266.0f)
								{
									G->vr_agtt_ref[265] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 267.0f)
								{
									G->vr_agtt_ref[266] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 268.0f)
								{
									G->vr_agtt_ref[267] = value___;
									QCPP_LEAVE ();
									return;
								}
							}
							if (indexs___ < 269.0f)
							{
								G->vr_agtt_ref[268] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 270.0f)
							{
								G->vr_agtt_ref[269] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 271.0f)
							{
								G->vr_agtt_ref[270] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 272.0f)
							{
								G->vr_agtt_ref[271] = value___;
								QCPP_LEAVE ();
								return;
							}
						}
						if (indexs___ < 281.0f)
						{
							if (indexs___ < 277.0f)
							{
								if (indexs___ < 273.0f)
								{
									G->vr_agtt_ref[272] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 274.0f)
								{
									G->vr_agtt_ref[273] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 275.0f)
								{
									G->vr_agtt_ref[274] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 276.0f)
								{
									G->vr_agtt_ref[275] = value___;
									QCPP_LEAVE ();
									return;
								}
							}
							if (indexs___ < 277.0f)
							{
								G->vr_agtt_ref[276] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 278.0f)
							{
								G->vr_agtt_ref[277] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 279.0f)
							{
								G->vr_agtt_ref[278] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 280.0f)
							{
								G->vr_agtt_ref[279] = value___;
								QCPP_LEAVE ();
								return;
							}
						}
						if (indexs___ < 285.0f)
						{
							if (indexs___ < 281.0f)
							{
								G->vr_agtt_ref[280] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 282.0f)
							{
								G->vr_agtt_ref[281] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 283.0f)
							{
								G->vr_agtt_ref[282] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 284.0f)
							{
								G->vr_agtt_ref[283] = value___;
								QCPP_LEAVE ();
								return;
							}
						}
						if (indexs___ < 285.0f)
						{
							G->vr_agtt_ref[284] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 286.0f)
						{
							G->vr_agtt_ref[285] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 287.0f)
						{
							G->vr_agtt_ref[286] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 288.0f)
						{
							G->vr_agtt_ref[287] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 305.0f)
					{
						if (indexs___ < 297.0f)
						{
							if (indexs___ < 293.0f)
							{
								if (indexs___ < 289.0f)
								{
									G->vr_agtt_ref[288] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 290.0f)
								{
									G->vr_agtt_ref[289] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 291.0f)
								{
									G->vr_agtt_ref[290] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 292.0f)
								{
									G->vr_agtt_ref[291] = value___;
									QCPP_LEAVE ();
									return;
								}
							}
							if (indexs___ < 293.0f)
							{
								G->vr_agtt_ref[292] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 294.0f)
							{
								G->vr_agtt_ref[293] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 295.0f)
							{
								G->vr_agtt_ref[294] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 296.0f)
							{
								G->vr_agtt_ref[295] = value___;
								QCPP_LEAVE ();
								return;
							}
						}
						if (indexs___ < 301.0f)
						{
							if (indexs___ < 297.0f)
							{
								G->vr_agtt_ref[296] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 298.0f)
							{
								G->vr_agtt_ref[297] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 299.0f)
							{
								G->vr_agtt_ref[298] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 300.0f)
							{
								G->vr_agtt_ref[299] = value___;
								QCPP_LEAVE ();
								return;
							}
						}
						if (indexs___ < 301.0f)
						{
							G->vr_agtt_ref[300] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 302.0f)
						{
							G->vr_agtt_ref[301] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 303.0f)
						{
							G->vr_agtt_ref[302] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 304.0f)
						{
							G->vr_agtt_ref[303] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 313.0f)
					{
						if (indexs___ < 309.0f)
						{
							if (indexs___ < 305.0f)
							{
								G->vr_agtt_ref[304] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 306.0f)
							{
								G->vr_agtt_ref[305] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 307.0f)
							{
								G->vr_agtt_ref[306] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 308.0f)
							{
								G->vr_agtt_ref[307] = value___;
								QCPP_LEAVE ();
								return;
							}
						}
						if (indexs___ < 309.0f)
						{
							G->vr_agtt_ref[308] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 310.0f)
						{
							G->vr_agtt_ref[309] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 311.0f)
						{
							G->vr_agtt_ref[310] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 312.0f)
						{
							G->vr_agtt_ref[311] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 317.0f)
					{
						if (indexs___ < 313.0f)
						{
							G->vr_agtt_ref[312] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 314.0f)
						{
							G->vr_agtt_ref[313] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 315.0f)
						{
							G->vr_agtt_ref[314] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 316.0f)
						{
							G->vr_agtt_ref[315] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 317.0f)
					{
						G->vr_agtt_ref[316] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 318.0f)
					{
						G->vr_agtt_ref[317] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 319.0f)
					{
						G->vr_agtt_ref[318] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 320.0f)
					{
						G->vr_agtt_ref[319] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 353.0f)
				{
					if (indexs___ < 337.0f)
					{
						if (indexs___ < 329.0f)
						{
							if (indexs___ < 325.0f)
							{
								if (indexs___ < 321.0f)
								{
									G->vr_agtt_ref[320] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 322.0f)
								{
									G->vr_agtt_ref[321] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 323.0f)
								{
									G->vr_agtt_ref[322] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 324.0f)
								{
									G->vr_agtt_ref[323] = value___;
									QCPP_LEAVE ();
									return;
								}
							}
							if (indexs___ < 325.0f)
							{
								G->vr_agtt_ref[324] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 326.0f)
							{
								G->vr_agtt_ref[325] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 327.0f)
							{
								G->vr_agtt_ref[326] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 328.0f)
							{
								G->vr_agtt_ref[327] = value___;
								QCPP_LEAVE ();
								return;
							}
						}
						if (indexs___ < 333.0f)
						{
							if (indexs___ < 329.0f)
							{
								G->vr_agtt_ref[328] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 330.0f)
							{
								G->vr_agtt_ref[329] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 331.0f)
							{
								G->vr_agtt_ref[330] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 332.0f)
							{
								G->vr_agtt_ref[331] = value___;
								QCPP_LEAVE ();
								return;
							}
						}
						if (indexs___ < 333.0f)
						{
							G->vr_agtt_ref[332] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 334.0f)
						{
							G->vr_agtt_ref[333] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 335.0f)
						{
							G->vr_agtt_ref[334] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 336.0f)
						{
							G->vr_agtt_ref[335] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 345.0f)
					{
						if (indexs___ < 341.0f)
						{
							if (indexs___ < 337.0f)
							{
								G->vr_agtt_ref[336] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 338.0f)
							{
								G->vr_agtt_ref[337] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 339.0f)
							{
								G->vr_agtt_ref[338] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 340.0f)
							{
								G->vr_agtt_ref[339] = value___;
								QCPP_LEAVE ();
								return;
							}
						}
						if (indexs___ < 341.0f)
						{
							G->vr_agtt_ref[340] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 342.0f)
						{
							G->vr_agtt_ref[341] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 343.0f)
						{
							G->vr_agtt_ref[342] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 344.0f)
						{
							G->vr_agtt_ref[343] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 349.0f)
					{
						if (indexs___ < 345.0f)
						{
							G->vr_agtt_ref[344] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 346.0f)
						{
							G->vr_agtt_ref[345] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 347.0f)
						{
							G->vr_agtt_ref[346] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 348.0f)
						{
							G->vr_agtt_ref[347] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 349.0f)
					{
						G->vr_agtt_ref[348] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 350.0f)
					{
						G->vr_agtt_ref[349] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 351.0f)
					{
						G->vr_agtt_ref[350] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 352.0f)
					{
						G->vr_agtt_ref[351] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 369.0f)
				{
					if (indexs___ < 361.0f)
					{
						if (indexs___ < 357.0f)
						{
							if (indexs___ < 353.0f)
							{
								G->vr_agtt_ref[352] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 354.0f)
							{
								G->vr_agtt_ref[353] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 355.0f)
							{
								G->vr_agtt_ref[354] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 356.0f)
							{
								G->vr_agtt_ref[355] = value___;
								QCPP_LEAVE ();
								return;
							}
						}
						if (indexs___ < 357.0f)
						{
							G->vr_agtt_ref[356] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 358.0f)
						{
							G->vr_agtt_ref[357] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 359.0f)
						{
							G->vr_agtt_ref[358] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 360.0f)
						{
							G->vr_agtt_ref[359] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 365.0f)
					{
						if (indexs___ < 361.0f)
						{
							G->vr_agtt_ref[360] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 362.0f)
						{
							G->vr_agtt_ref[361] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 363.0f)
						{
							G->vr_agtt_ref[362] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 364.0f)
						{
							G->vr_agtt_ref[363] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 365.0f)
					{
						G->vr_agtt_ref[364] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 366.0f)
					{
						G->vr_agtt_ref[365] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 367.0f)
					{
						G->vr_agtt_ref[366] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 368.0f)
					{
						G->vr_agtt_ref[367] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 377.0f)
				{
					if (indexs___ < 373.0f)
					{
						if (indexs___ < 369.0f)
						{
							G->vr_agtt_ref[368] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 370.0f)
						{
							G->vr_agtt_ref[369] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 371.0f)
						{
							G->vr_agtt_ref[370] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 372.0f)
						{
							G->vr_agtt_ref[371] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 373.0f)
					{
						G->vr_agtt_ref[372] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 374.0f)
					{
						G->vr_agtt_ref[373] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 375.0f)
					{
						G->vr_agtt_ref[374] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 376.0f)
					{
						G->vr_agtt_ref[375] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 381.0f)
				{
					if (indexs___ < 377.0f)
					{
						G->vr_agtt_ref[376] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 378.0f)
					{
						G->vr_agtt_ref[377] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 379.0f)
					{
						G->vr_agtt_ref[378] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 380.0f)
					{
						G->vr_agtt_ref[379] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 381.0f)
				{
					G->vr_agtt_ref[380] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 382.0f)
				{
					G->vr_agtt_ref[381] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 383.0f)
				{
					G->vr_agtt_ref[382] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 384.0f)
				{
					G->vr_agtt_ref[383] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 449.0f)
			{
				if (indexs___ < 417.0f)
				{
					if (indexs___ < 401.0f)
					{
						if (indexs___ < 393.0f)
						{
							if (indexs___ < 389.0f)
							{
								if (indexs___ < 385.0f)
								{
									G->vr_agtt_ref[384] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 386.0f)
								{
									G->vr_agtt_ref[385] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 387.0f)
								{
									G->vr_agtt_ref[386] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 388.0f)
								{
									G->vr_agtt_ref[387] = value___;
									QCPP_LEAVE ();
									return;
								}
							}
							if (indexs___ < 389.0f)
							{
								G->vr_agtt_ref[388] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 390.0f)
							{
								G->vr_agtt_ref[389] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 391.0f)
							{
								G->vr_agtt_ref[390] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 392.0f)
							{
								G->vr_agtt_ref[391] = value___;
								QCPP_LEAVE ();
								return;
							}
						}
						if (indexs___ < 397.0f)
						{
							if (indexs___ < 393.0f)
							{
								G->vr_agtt_ref[392] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 394.0f)
							{
								G->vr_agtt_ref[393] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 395.0f)
							{
								G->vr_agtt_ref[394] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 396.0f)
							{
								G->vr_agtt_ref[395] = value___;
								QCPP_LEAVE ();
								return;
							}
						}
						if (indexs___ < 397.0f)
						{
							G->vr_agtt_ref[396] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 398.0f)
						{
							G->vr_agtt_ref[397] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 399.0f)
						{
							G->vr_agtt_ref[398] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 400.0f)
						{
							G->vr_agtt_ref[399] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 409.0f)
					{
						if (indexs___ < 405.0f)
						{
							if (indexs___ < 401.0f)
							{
								G->vr_agtt_ref[400] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 402.0f)
							{
								G->vr_agtt_ref[401] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 403.0f)
							{
								G->vr_agtt_ref[402] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 404.0f)
							{
								G->vr_agtt_ref[403] = value___;
								QCPP_LEAVE ();
								return;
							}
						}
						if (indexs___ < 405.0f)
						{
							G->vr_agtt_ref[404] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 406.0f)
						{
							G->vr_agtt_ref[405] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 407.0f)
						{
							G->vr_agtt_ref[406] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 408.0f)
						{
							G->vr_agtt_ref[407] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 413.0f)
					{
						if (indexs___ < 409.0f)
						{
							G->vr_agtt_ref[408] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 410.0f)
						{
							G->vr_agtt_ref[409] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 411.0f)
						{
							G->vr_agtt_ref[410] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 412.0f)
						{
							G->vr_agtt_ref[411] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 413.0f)
					{
						G->vr_agtt_ref[412] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 414.0f)
					{
						G->vr_agtt_ref[413] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 415.0f)
					{
						G->vr_agtt_ref[414] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 416.0f)
					{
						G->vr_agtt_ref[415] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 433.0f)
				{
					if (indexs___ < 425.0f)
					{
						if (indexs___ < 421.0f)
						{
							if (indexs___ < 417.0f)
							{
								G->vr_agtt_ref[416] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 418.0f)
							{
								G->vr_agtt_ref[417] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 419.0f)
							{
								G->vr_agtt_ref[418] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 420.0f)
							{
								G->vr_agtt_ref[419] = value___;
								QCPP_LEAVE ();
								return;
							}
						}
						if (indexs___ < 421.0f)
						{
							G->vr_agtt_ref[420] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 422.0f)
						{
							G->vr_agtt_ref[421] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 423.0f)
						{
							G->vr_agtt_ref[422] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 424.0f)
						{
							G->vr_agtt_ref[423] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 429.0f)
					{
						if (indexs___ < 425.0f)
						{
							G->vr_agtt_ref[424] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 426.0f)
						{
							G->vr_agtt_ref[425] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 427.0f)
						{
							G->vr_agtt_ref[426] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 428.0f)
						{
							G->vr_agtt_ref[427] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 429.0f)
					{
						G->vr_agtt_ref[428] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 430.0f)
					{
						G->vr_agtt_ref[429] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 431.0f)
					{
						G->vr_agtt_ref[430] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 432.0f)
					{
						G->vr_agtt_ref[431] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 441.0f)
				{
					if (indexs___ < 437.0f)
					{
						if (indexs___ < 433.0f)
						{
							G->vr_agtt_ref[432] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 434.0f)
						{
							G->vr_agtt_ref[433] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 435.0f)
						{
							G->vr_agtt_ref[434] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 436.0f)
						{
							G->vr_agtt_ref[435] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 437.0f)
					{
						G->vr_agtt_ref[436] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 438.0f)
					{
						G->vr_agtt_ref[437] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 439.0f)
					{
						G->vr_agtt_ref[438] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 440.0f)
					{
						G->vr_agtt_ref[439] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 445.0f)
				{
					if (indexs___ < 441.0f)
					{
						G->vr_agtt_ref[440] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 442.0f)
					{
						G->vr_agtt_ref[441] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 443.0f)
					{
						G->vr_agtt_ref[442] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 444.0f)
					{
						G->vr_agtt_ref[443] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 445.0f)
				{
					G->vr_agtt_ref[444] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 446.0f)
				{
					G->vr_agtt_ref[445] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 447.0f)
				{
					G->vr_agtt_ref[446] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 448.0f)
				{
					G->vr_agtt_ref[447] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 481.0f)
			{
				if (indexs___ < 465.0f)
				{
					if (indexs___ < 457.0f)
					{
						if (indexs___ < 453.0f)
						{
							if (indexs___ < 449.0f)
							{
								G->vr_agtt_ref[448] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 450.0f)
							{
								G->vr_agtt_ref[449] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 451.0f)
							{
								G->vr_agtt_ref[450] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 452.0f)
							{
								G->vr_agtt_ref[451] = value___;
								QCPP_LEAVE ();
								return;
							}
						}
						if (indexs___ < 453.0f)
						{
							G->vr_agtt_ref[452] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 454.0f)
						{
							G->vr_agtt_ref[453] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 455.0f)
						{
							G->vr_agtt_ref[454] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 456.0f)
						{
							G->vr_agtt_ref[455] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 461.0f)
					{
						if (indexs___ < 457.0f)
						{
							G->vr_agtt_ref[456] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 458.0f)
						{
							G->vr_agtt_ref[457] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 459.0f)
						{
							G->vr_agtt_ref[458] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 460.0f)
						{
							G->vr_agtt_ref[459] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 461.0f)
					{
						G->vr_agtt_ref[460] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 462.0f)
					{
						G->vr_agtt_ref[461] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 463.0f)
					{
						G->vr_agtt_ref[462] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 464.0f)
					{
						G->vr_agtt_ref[463] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 473.0f)
				{
					if (indexs___ < 469.0f)
					{
						if (indexs___ < 465.0f)
						{
							G->vr_agtt_ref[464] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 466.0f)
						{
							G->vr_agtt_ref[465] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 467.0f)
						{
							G->vr_agtt_ref[466] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 468.0f)
						{
							G->vr_agtt_ref[467] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 469.0f)
					{
						G->vr_agtt_ref[468] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 470.0f)
					{
						G->vr_agtt_ref[469] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 471.0f)
					{
						G->vr_agtt_ref[470] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 472.0f)
					{
						G->vr_agtt_ref[471] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 477.0f)
				{
					if (indexs___ < 473.0f)
					{
						G->vr_agtt_ref[472] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 474.0f)
					{
						G->vr_agtt_ref[473] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 475.0f)
					{
						G->vr_agtt_ref[474] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 476.0f)
					{
						G->vr_agtt_ref[475] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 477.0f)
				{
					G->vr_agtt_ref[476] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 478.0f)
				{
					G->vr_agtt_ref[477] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 479.0f)
				{
					G->vr_agtt_ref[478] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 480.0f)
				{
					G->vr_agtt_ref[479] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 497.0f)
			{
				if (indexs___ < 489.0f)
				{
					if (indexs___ < 485.0f)
					{
						if (indexs___ < 481.0f)
						{
							G->vr_agtt_ref[480] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 482.0f)
						{
							G->vr_agtt_ref[481] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 483.0f)
						{
							G->vr_agtt_ref[482] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 484.0f)
						{
							G->vr_agtt_ref[483] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 485.0f)
					{
						G->vr_agtt_ref[484] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 486.0f)
					{
						G->vr_agtt_ref[485] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 487.0f)
					{
						G->vr_agtt_ref[486] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 488.0f)
					{
						G->vr_agtt_ref[487] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 493.0f)
				{
					if (indexs___ < 489.0f)
					{
						G->vr_agtt_ref[488] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 490.0f)
					{
						G->vr_agtt_ref[489] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 491.0f)
					{
						G->vr_agtt_ref[490] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 492.0f)
					{
						G->vr_agtt_ref[491] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 493.0f)
				{
					G->vr_agtt_ref[492] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 494.0f)
				{
					G->vr_agtt_ref[493] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 495.0f)
				{
					G->vr_agtt_ref[494] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 496.0f)
				{
					G->vr_agtt_ref[495] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 505.0f)
			{
				if (indexs___ < 501.0f)
				{
					if (indexs___ < 497.0f)
					{
						G->vr_agtt_ref[496] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 498.0f)
					{
						G->vr_agtt_ref[497] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 499.0f)
					{
						G->vr_agtt_ref[498] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 500.0f)
					{
						G->vr_agtt_ref[499] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 501.0f)
				{
					G->vr_agtt_ref[500] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 502.0f)
				{
					G->vr_agtt_ref[501] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 503.0f)
				{
					G->vr_agtt_ref[502] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 504.0f)
				{
					G->vr_agtt_ref[503] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 509.0f)
			{
				if (indexs___ < 505.0f)
				{
					G->vr_agtt_ref[504] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 506.0f)
				{
					G->vr_agtt_ref[505] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 507.0f)
				{
					G->vr_agtt_ref[506] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 508.0f)
				{
					G->vr_agtt_ref[507] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 509.0f)
			{
				G->vr_agtt_ref[508] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 510.0f)
			{
				G->vr_agtt_ref[509] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 511.0f)
			{
				G->vr_agtt_ref[510] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 512.0f)
			{
				G->vr_agtt_ref[511] = value___;
				QCPP_LEAVE ();
				return;
			}
		}
	}
	bi::error (qstr::bounds_check_failed_nl);
	QCPP_LEAVE ();
	return;
}

// vr_agtune_test.qc:51
void ArraySet_vr_agtt_refu (float indexs___, glm::vec3 value___)
{
	QCPP_ENTERF (25152);
	// vector vr_agtt_refu[512];
	if (!(indexs___ < 0.0f))
	{
		if (!(indexs___ >= 512.0f))
		{
			if (indexs___ < 257.0f)
			{
				if (indexs___ < 129.0f)
				{
					if (indexs___ < 65.0f)
					{
						if (indexs___ < 33.0f)
						{
							if (indexs___ < 17.0f)
							{
								if (indexs___ < 9.0f)
								{
									if (indexs___ < 5.0f)
									{
										if (indexs___ < 1.0f)
										{
											G->vr_agtt_refu[0] = value___;
											QCPP_LEAVE ();
											return;
										}
										if (indexs___ < 2.0f)
										{
											G->vr_agtt_refu[1] = value___;
											QCPP_LEAVE ();
											return;
										}
										if (indexs___ < 3.0f)
										{
											G->vr_agtt_refu[2] = value___;
											QCPP_LEAVE ();
											return;
										}
										if (indexs___ < 4.0f)
										{
											G->vr_agtt_refu[3] = value___;
											QCPP_LEAVE ();
											return;
										}
									}
									if (indexs___ < 5.0f)
									{
										G->vr_agtt_refu[4] = value___;
										QCPP_LEAVE ();
										return;
									}
									if (indexs___ < 6.0f)
									{
										G->vr_agtt_refu[5] = value___;
										QCPP_LEAVE ();
										return;
									}
									if (indexs___ < 7.0f)
									{
										G->vr_agtt_refu[6] = value___;
										QCPP_LEAVE ();
										return;
									}
									if (indexs___ < 8.0f)
									{
										G->vr_agtt_refu[7] = value___;
										QCPP_LEAVE ();
										return;
									}
								}
								if (indexs___ < 13.0f)
								{
									if (indexs___ < 9.0f)
									{
										G->vr_agtt_refu[8] = value___;
										QCPP_LEAVE ();
										return;
									}
									if (indexs___ < 10.0f)
									{
										G->vr_agtt_refu[9] = value___;
										QCPP_LEAVE ();
										return;
									}
									if (indexs___ < 11.0f)
									{
										G->vr_agtt_refu[10] = value___;
										QCPP_LEAVE ();
										return;
									}
									if (indexs___ < 12.0f)
									{
										G->vr_agtt_refu[11] = value___;
										QCPP_LEAVE ();
										return;
									}
								}
								if (indexs___ < 13.0f)
								{
									G->vr_agtt_refu[12] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 14.0f)
								{
									G->vr_agtt_refu[13] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 15.0f)
								{
									G->vr_agtt_refu[14] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 16.0f)
								{
									G->vr_agtt_refu[15] = value___;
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
										G->vr_agtt_refu[16] = value___;
										QCPP_LEAVE ();
										return;
									}
									if (indexs___ < 18.0f)
									{
										G->vr_agtt_refu[17] = value___;
										QCPP_LEAVE ();
										return;
									}
									if (indexs___ < 19.0f)
									{
										G->vr_agtt_refu[18] = value___;
										QCPP_LEAVE ();
										return;
									}
									if (indexs___ < 20.0f)
									{
										G->vr_agtt_refu[19] = value___;
										QCPP_LEAVE ();
										return;
									}
								}
								if (indexs___ < 21.0f)
								{
									G->vr_agtt_refu[20] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 22.0f)
								{
									G->vr_agtt_refu[21] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 23.0f)
								{
									G->vr_agtt_refu[22] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 24.0f)
								{
									G->vr_agtt_refu[23] = value___;
									QCPP_LEAVE ();
									return;
								}
							}
							if (indexs___ < 29.0f)
							{
								if (indexs___ < 25.0f)
								{
									G->vr_agtt_refu[24] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 26.0f)
								{
									G->vr_agtt_refu[25] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 27.0f)
								{
									G->vr_agtt_refu[26] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 28.0f)
								{
									G->vr_agtt_refu[27] = value___;
									QCPP_LEAVE ();
									return;
								}
							}
							if (indexs___ < 29.0f)
							{
								G->vr_agtt_refu[28] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 30.0f)
							{
								G->vr_agtt_refu[29] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 31.0f)
							{
								G->vr_agtt_refu[30] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 32.0f)
							{
								G->vr_agtt_refu[31] = value___;
								QCPP_LEAVE ();
								return;
							}
						}
						if (indexs___ < 49.0f)
						{
							if (indexs___ < 41.0f)
							{
								if (indexs___ < 37.0f)
								{
									if (indexs___ < 33.0f)
									{
										G->vr_agtt_refu[32] = value___;
										QCPP_LEAVE ();
										return;
									}
									if (indexs___ < 34.0f)
									{
										G->vr_agtt_refu[33] = value___;
										QCPP_LEAVE ();
										return;
									}
									if (indexs___ < 35.0f)
									{
										G->vr_agtt_refu[34] = value___;
										QCPP_LEAVE ();
										return;
									}
									if (indexs___ < 36.0f)
									{
										G->vr_agtt_refu[35] = value___;
										QCPP_LEAVE ();
										return;
									}
								}
								if (indexs___ < 37.0f)
								{
									G->vr_agtt_refu[36] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 38.0f)
								{
									G->vr_agtt_refu[37] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 39.0f)
								{
									G->vr_agtt_refu[38] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 40.0f)
								{
									G->vr_agtt_refu[39] = value___;
									QCPP_LEAVE ();
									return;
								}
							}
							if (indexs___ < 45.0f)
							{
								if (indexs___ < 41.0f)
								{
									G->vr_agtt_refu[40] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 42.0f)
								{
									G->vr_agtt_refu[41] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 43.0f)
								{
									G->vr_agtt_refu[42] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 44.0f)
								{
									G->vr_agtt_refu[43] = value___;
									QCPP_LEAVE ();
									return;
								}
							}
							if (indexs___ < 45.0f)
							{
								G->vr_agtt_refu[44] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 46.0f)
							{
								G->vr_agtt_refu[45] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 47.0f)
							{
								G->vr_agtt_refu[46] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 48.0f)
							{
								G->vr_agtt_refu[47] = value___;
								QCPP_LEAVE ();
								return;
							}
						}
						if (indexs___ < 57.0f)
						{
							if (indexs___ < 53.0f)
							{
								if (indexs___ < 49.0f)
								{
									G->vr_agtt_refu[48] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 50.0f)
								{
									G->vr_agtt_refu[49] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 51.0f)
								{
									G->vr_agtt_refu[50] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 52.0f)
								{
									G->vr_agtt_refu[51] = value___;
									QCPP_LEAVE ();
									return;
								}
							}
							if (indexs___ < 53.0f)
							{
								G->vr_agtt_refu[52] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 54.0f)
							{
								G->vr_agtt_refu[53] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 55.0f)
							{
								G->vr_agtt_refu[54] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 56.0f)
							{
								G->vr_agtt_refu[55] = value___;
								QCPP_LEAVE ();
								return;
							}
						}
						if (indexs___ < 61.0f)
						{
							if (indexs___ < 57.0f)
							{
								G->vr_agtt_refu[56] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 58.0f)
							{
								G->vr_agtt_refu[57] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 59.0f)
							{
								G->vr_agtt_refu[58] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 60.0f)
							{
								G->vr_agtt_refu[59] = value___;
								QCPP_LEAVE ();
								return;
							}
						}
						if (indexs___ < 61.0f)
						{
							G->vr_agtt_refu[60] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 62.0f)
						{
							G->vr_agtt_refu[61] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 63.0f)
						{
							G->vr_agtt_refu[62] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 64.0f)
						{
							G->vr_agtt_refu[63] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 97.0f)
					{
						if (indexs___ < 81.0f)
						{
							if (indexs___ < 73.0f)
							{
								if (indexs___ < 69.0f)
								{
									if (indexs___ < 65.0f)
									{
										G->vr_agtt_refu[64] = value___;
										QCPP_LEAVE ();
										return;
									}
									if (indexs___ < 66.0f)
									{
										G->vr_agtt_refu[65] = value___;
										QCPP_LEAVE ();
										return;
									}
									if (indexs___ < 67.0f)
									{
										G->vr_agtt_refu[66] = value___;
										QCPP_LEAVE ();
										return;
									}
									if (indexs___ < 68.0f)
									{
										G->vr_agtt_refu[67] = value___;
										QCPP_LEAVE ();
										return;
									}
								}
								if (indexs___ < 69.0f)
								{
									G->vr_agtt_refu[68] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 70.0f)
								{
									G->vr_agtt_refu[69] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 71.0f)
								{
									G->vr_agtt_refu[70] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 72.0f)
								{
									G->vr_agtt_refu[71] = value___;
									QCPP_LEAVE ();
									return;
								}
							}
							if (indexs___ < 77.0f)
							{
								if (indexs___ < 73.0f)
								{
									G->vr_agtt_refu[72] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 74.0f)
								{
									G->vr_agtt_refu[73] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 75.0f)
								{
									G->vr_agtt_refu[74] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 76.0f)
								{
									G->vr_agtt_refu[75] = value___;
									QCPP_LEAVE ();
									return;
								}
							}
							if (indexs___ < 77.0f)
							{
								G->vr_agtt_refu[76] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 78.0f)
							{
								G->vr_agtt_refu[77] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 79.0f)
							{
								G->vr_agtt_refu[78] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 80.0f)
							{
								G->vr_agtt_refu[79] = value___;
								QCPP_LEAVE ();
								return;
							}
						}
						if (indexs___ < 89.0f)
						{
							if (indexs___ < 85.0f)
							{
								if (indexs___ < 81.0f)
								{
									G->vr_agtt_refu[80] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 82.0f)
								{
									G->vr_agtt_refu[81] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 83.0f)
								{
									G->vr_agtt_refu[82] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 84.0f)
								{
									G->vr_agtt_refu[83] = value___;
									QCPP_LEAVE ();
									return;
								}
							}
							if (indexs___ < 85.0f)
							{
								G->vr_agtt_refu[84] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 86.0f)
							{
								G->vr_agtt_refu[85] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 87.0f)
							{
								G->vr_agtt_refu[86] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 88.0f)
							{
								G->vr_agtt_refu[87] = value___;
								QCPP_LEAVE ();
								return;
							}
						}
						if (indexs___ < 93.0f)
						{
							if (indexs___ < 89.0f)
							{
								G->vr_agtt_refu[88] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 90.0f)
							{
								G->vr_agtt_refu[89] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 91.0f)
							{
								G->vr_agtt_refu[90] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 92.0f)
							{
								G->vr_agtt_refu[91] = value___;
								QCPP_LEAVE ();
								return;
							}
						}
						if (indexs___ < 93.0f)
						{
							G->vr_agtt_refu[92] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 94.0f)
						{
							G->vr_agtt_refu[93] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 95.0f)
						{
							G->vr_agtt_refu[94] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 96.0f)
						{
							G->vr_agtt_refu[95] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 113.0f)
					{
						if (indexs___ < 105.0f)
						{
							if (indexs___ < 101.0f)
							{
								if (indexs___ < 97.0f)
								{
									G->vr_agtt_refu[96] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 98.0f)
								{
									G->vr_agtt_refu[97] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 99.0f)
								{
									G->vr_agtt_refu[98] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 100.0f)
								{
									G->vr_agtt_refu[99] = value___;
									QCPP_LEAVE ();
									return;
								}
							}
							if (indexs___ < 101.0f)
							{
								G->vr_agtt_refu[100] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 102.0f)
							{
								G->vr_agtt_refu[101] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 103.0f)
							{
								G->vr_agtt_refu[102] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 104.0f)
							{
								G->vr_agtt_refu[103] = value___;
								QCPP_LEAVE ();
								return;
							}
						}
						if (indexs___ < 109.0f)
						{
							if (indexs___ < 105.0f)
							{
								G->vr_agtt_refu[104] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 106.0f)
							{
								G->vr_agtt_refu[105] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 107.0f)
							{
								G->vr_agtt_refu[106] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 108.0f)
							{
								G->vr_agtt_refu[107] = value___;
								QCPP_LEAVE ();
								return;
							}
						}
						if (indexs___ < 109.0f)
						{
							G->vr_agtt_refu[108] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 110.0f)
						{
							G->vr_agtt_refu[109] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 111.0f)
						{
							G->vr_agtt_refu[110] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 112.0f)
						{
							G->vr_agtt_refu[111] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 121.0f)
					{
						if (indexs___ < 117.0f)
						{
							if (indexs___ < 113.0f)
							{
								G->vr_agtt_refu[112] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 114.0f)
							{
								G->vr_agtt_refu[113] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 115.0f)
							{
								G->vr_agtt_refu[114] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 116.0f)
							{
								G->vr_agtt_refu[115] = value___;
								QCPP_LEAVE ();
								return;
							}
						}
						if (indexs___ < 117.0f)
						{
							G->vr_agtt_refu[116] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 118.0f)
						{
							G->vr_agtt_refu[117] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 119.0f)
						{
							G->vr_agtt_refu[118] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 120.0f)
						{
							G->vr_agtt_refu[119] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 125.0f)
					{
						if (indexs___ < 121.0f)
						{
							G->vr_agtt_refu[120] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 122.0f)
						{
							G->vr_agtt_refu[121] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 123.0f)
						{
							G->vr_agtt_refu[122] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 124.0f)
						{
							G->vr_agtt_refu[123] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 125.0f)
					{
						G->vr_agtt_refu[124] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 126.0f)
					{
						G->vr_agtt_refu[125] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 127.0f)
					{
						G->vr_agtt_refu[126] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 128.0f)
					{
						G->vr_agtt_refu[127] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 193.0f)
				{
					if (indexs___ < 161.0f)
					{
						if (indexs___ < 145.0f)
						{
							if (indexs___ < 137.0f)
							{
								if (indexs___ < 133.0f)
								{
									if (indexs___ < 129.0f)
									{
										G->vr_agtt_refu[128] = value___;
										QCPP_LEAVE ();
										return;
									}
									if (indexs___ < 130.0f)
									{
										G->vr_agtt_refu[129] = value___;
										QCPP_LEAVE ();
										return;
									}
									if (indexs___ < 131.0f)
									{
										G->vr_agtt_refu[130] = value___;
										QCPP_LEAVE ();
										return;
									}
									if (indexs___ < 132.0f)
									{
										G->vr_agtt_refu[131] = value___;
										QCPP_LEAVE ();
										return;
									}
								}
								if (indexs___ < 133.0f)
								{
									G->vr_agtt_refu[132] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 134.0f)
								{
									G->vr_agtt_refu[133] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 135.0f)
								{
									G->vr_agtt_refu[134] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 136.0f)
								{
									G->vr_agtt_refu[135] = value___;
									QCPP_LEAVE ();
									return;
								}
							}
							if (indexs___ < 141.0f)
							{
								if (indexs___ < 137.0f)
								{
									G->vr_agtt_refu[136] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 138.0f)
								{
									G->vr_agtt_refu[137] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 139.0f)
								{
									G->vr_agtt_refu[138] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 140.0f)
								{
									G->vr_agtt_refu[139] = value___;
									QCPP_LEAVE ();
									return;
								}
							}
							if (indexs___ < 141.0f)
							{
								G->vr_agtt_refu[140] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 142.0f)
							{
								G->vr_agtt_refu[141] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 143.0f)
							{
								G->vr_agtt_refu[142] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 144.0f)
							{
								G->vr_agtt_refu[143] = value___;
								QCPP_LEAVE ();
								return;
							}
						}
						if (indexs___ < 153.0f)
						{
							if (indexs___ < 149.0f)
							{
								if (indexs___ < 145.0f)
								{
									G->vr_agtt_refu[144] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 146.0f)
								{
									G->vr_agtt_refu[145] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 147.0f)
								{
									G->vr_agtt_refu[146] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 148.0f)
								{
									G->vr_agtt_refu[147] = value___;
									QCPP_LEAVE ();
									return;
								}
							}
							if (indexs___ < 149.0f)
							{
								G->vr_agtt_refu[148] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 150.0f)
							{
								G->vr_agtt_refu[149] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 151.0f)
							{
								G->vr_agtt_refu[150] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 152.0f)
							{
								G->vr_agtt_refu[151] = value___;
								QCPP_LEAVE ();
								return;
							}
						}
						if (indexs___ < 157.0f)
						{
							if (indexs___ < 153.0f)
							{
								G->vr_agtt_refu[152] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 154.0f)
							{
								G->vr_agtt_refu[153] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 155.0f)
							{
								G->vr_agtt_refu[154] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 156.0f)
							{
								G->vr_agtt_refu[155] = value___;
								QCPP_LEAVE ();
								return;
							}
						}
						if (indexs___ < 157.0f)
						{
							G->vr_agtt_refu[156] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 158.0f)
						{
							G->vr_agtt_refu[157] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 159.0f)
						{
							G->vr_agtt_refu[158] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 160.0f)
						{
							G->vr_agtt_refu[159] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 177.0f)
					{
						if (indexs___ < 169.0f)
						{
							if (indexs___ < 165.0f)
							{
								if (indexs___ < 161.0f)
								{
									G->vr_agtt_refu[160] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 162.0f)
								{
									G->vr_agtt_refu[161] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 163.0f)
								{
									G->vr_agtt_refu[162] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 164.0f)
								{
									G->vr_agtt_refu[163] = value___;
									QCPP_LEAVE ();
									return;
								}
							}
							if (indexs___ < 165.0f)
							{
								G->vr_agtt_refu[164] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 166.0f)
							{
								G->vr_agtt_refu[165] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 167.0f)
							{
								G->vr_agtt_refu[166] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 168.0f)
							{
								G->vr_agtt_refu[167] = value___;
								QCPP_LEAVE ();
								return;
							}
						}
						if (indexs___ < 173.0f)
						{
							if (indexs___ < 169.0f)
							{
								G->vr_agtt_refu[168] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 170.0f)
							{
								G->vr_agtt_refu[169] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 171.0f)
							{
								G->vr_agtt_refu[170] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 172.0f)
							{
								G->vr_agtt_refu[171] = value___;
								QCPP_LEAVE ();
								return;
							}
						}
						if (indexs___ < 173.0f)
						{
							G->vr_agtt_refu[172] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 174.0f)
						{
							G->vr_agtt_refu[173] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 175.0f)
						{
							G->vr_agtt_refu[174] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 176.0f)
						{
							G->vr_agtt_refu[175] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 185.0f)
					{
						if (indexs___ < 181.0f)
						{
							if (indexs___ < 177.0f)
							{
								G->vr_agtt_refu[176] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 178.0f)
							{
								G->vr_agtt_refu[177] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 179.0f)
							{
								G->vr_agtt_refu[178] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 180.0f)
							{
								G->vr_agtt_refu[179] = value___;
								QCPP_LEAVE ();
								return;
							}
						}
						if (indexs___ < 181.0f)
						{
							G->vr_agtt_refu[180] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 182.0f)
						{
							G->vr_agtt_refu[181] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 183.0f)
						{
							G->vr_agtt_refu[182] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 184.0f)
						{
							G->vr_agtt_refu[183] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 189.0f)
					{
						if (indexs___ < 185.0f)
						{
							G->vr_agtt_refu[184] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 186.0f)
						{
							G->vr_agtt_refu[185] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 187.0f)
						{
							G->vr_agtt_refu[186] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 188.0f)
						{
							G->vr_agtt_refu[187] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 189.0f)
					{
						G->vr_agtt_refu[188] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 190.0f)
					{
						G->vr_agtt_refu[189] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 191.0f)
					{
						G->vr_agtt_refu[190] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 192.0f)
					{
						G->vr_agtt_refu[191] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 225.0f)
				{
					if (indexs___ < 209.0f)
					{
						if (indexs___ < 201.0f)
						{
							if (indexs___ < 197.0f)
							{
								if (indexs___ < 193.0f)
								{
									G->vr_agtt_refu[192] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 194.0f)
								{
									G->vr_agtt_refu[193] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 195.0f)
								{
									G->vr_agtt_refu[194] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 196.0f)
								{
									G->vr_agtt_refu[195] = value___;
									QCPP_LEAVE ();
									return;
								}
							}
							if (indexs___ < 197.0f)
							{
								G->vr_agtt_refu[196] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 198.0f)
							{
								G->vr_agtt_refu[197] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 199.0f)
							{
								G->vr_agtt_refu[198] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 200.0f)
							{
								G->vr_agtt_refu[199] = value___;
								QCPP_LEAVE ();
								return;
							}
						}
						if (indexs___ < 205.0f)
						{
							if (indexs___ < 201.0f)
							{
								G->vr_agtt_refu[200] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 202.0f)
							{
								G->vr_agtt_refu[201] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 203.0f)
							{
								G->vr_agtt_refu[202] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 204.0f)
							{
								G->vr_agtt_refu[203] = value___;
								QCPP_LEAVE ();
								return;
							}
						}
						if (indexs___ < 205.0f)
						{
							G->vr_agtt_refu[204] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 206.0f)
						{
							G->vr_agtt_refu[205] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 207.0f)
						{
							G->vr_agtt_refu[206] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 208.0f)
						{
							G->vr_agtt_refu[207] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 217.0f)
					{
						if (indexs___ < 213.0f)
						{
							if (indexs___ < 209.0f)
							{
								G->vr_agtt_refu[208] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 210.0f)
							{
								G->vr_agtt_refu[209] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 211.0f)
							{
								G->vr_agtt_refu[210] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 212.0f)
							{
								G->vr_agtt_refu[211] = value___;
								QCPP_LEAVE ();
								return;
							}
						}
						if (indexs___ < 213.0f)
						{
							G->vr_agtt_refu[212] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 214.0f)
						{
							G->vr_agtt_refu[213] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 215.0f)
						{
							G->vr_agtt_refu[214] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 216.0f)
						{
							G->vr_agtt_refu[215] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 221.0f)
					{
						if (indexs___ < 217.0f)
						{
							G->vr_agtt_refu[216] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 218.0f)
						{
							G->vr_agtt_refu[217] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 219.0f)
						{
							G->vr_agtt_refu[218] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 220.0f)
						{
							G->vr_agtt_refu[219] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 221.0f)
					{
						G->vr_agtt_refu[220] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 222.0f)
					{
						G->vr_agtt_refu[221] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 223.0f)
					{
						G->vr_agtt_refu[222] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 224.0f)
					{
						G->vr_agtt_refu[223] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 241.0f)
				{
					if (indexs___ < 233.0f)
					{
						if (indexs___ < 229.0f)
						{
							if (indexs___ < 225.0f)
							{
								G->vr_agtt_refu[224] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 226.0f)
							{
								G->vr_agtt_refu[225] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 227.0f)
							{
								G->vr_agtt_refu[226] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 228.0f)
							{
								G->vr_agtt_refu[227] = value___;
								QCPP_LEAVE ();
								return;
							}
						}
						if (indexs___ < 229.0f)
						{
							G->vr_agtt_refu[228] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 230.0f)
						{
							G->vr_agtt_refu[229] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 231.0f)
						{
							G->vr_agtt_refu[230] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 232.0f)
						{
							G->vr_agtt_refu[231] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 237.0f)
					{
						if (indexs___ < 233.0f)
						{
							G->vr_agtt_refu[232] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 234.0f)
						{
							G->vr_agtt_refu[233] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 235.0f)
						{
							G->vr_agtt_refu[234] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 236.0f)
						{
							G->vr_agtt_refu[235] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 237.0f)
					{
						G->vr_agtt_refu[236] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 238.0f)
					{
						G->vr_agtt_refu[237] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 239.0f)
					{
						G->vr_agtt_refu[238] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 240.0f)
					{
						G->vr_agtt_refu[239] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 249.0f)
				{
					if (indexs___ < 245.0f)
					{
						if (indexs___ < 241.0f)
						{
							G->vr_agtt_refu[240] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 242.0f)
						{
							G->vr_agtt_refu[241] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 243.0f)
						{
							G->vr_agtt_refu[242] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 244.0f)
						{
							G->vr_agtt_refu[243] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 245.0f)
					{
						G->vr_agtt_refu[244] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 246.0f)
					{
						G->vr_agtt_refu[245] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 247.0f)
					{
						G->vr_agtt_refu[246] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 248.0f)
					{
						G->vr_agtt_refu[247] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 253.0f)
				{
					if (indexs___ < 249.0f)
					{
						G->vr_agtt_refu[248] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 250.0f)
					{
						G->vr_agtt_refu[249] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 251.0f)
					{
						G->vr_agtt_refu[250] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 252.0f)
					{
						G->vr_agtt_refu[251] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 253.0f)
				{
					G->vr_agtt_refu[252] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 254.0f)
				{
					G->vr_agtt_refu[253] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 255.0f)
				{
					G->vr_agtt_refu[254] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 256.0f)
				{
					G->vr_agtt_refu[255] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 385.0f)
			{
				if (indexs___ < 321.0f)
				{
					if (indexs___ < 289.0f)
					{
						if (indexs___ < 273.0f)
						{
							if (indexs___ < 265.0f)
							{
								if (indexs___ < 261.0f)
								{
									if (indexs___ < 257.0f)
									{
										G->vr_agtt_refu[256] = value___;
										QCPP_LEAVE ();
										return;
									}
									if (indexs___ < 258.0f)
									{
										G->vr_agtt_refu[257] = value___;
										QCPP_LEAVE ();
										return;
									}
									if (indexs___ < 259.0f)
									{
										G->vr_agtt_refu[258] = value___;
										QCPP_LEAVE ();
										return;
									}
									if (indexs___ < 260.0f)
									{
										G->vr_agtt_refu[259] = value___;
										QCPP_LEAVE ();
										return;
									}
								}
								if (indexs___ < 261.0f)
								{
									G->vr_agtt_refu[260] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 262.0f)
								{
									G->vr_agtt_refu[261] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 263.0f)
								{
									G->vr_agtt_refu[262] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 264.0f)
								{
									G->vr_agtt_refu[263] = value___;
									QCPP_LEAVE ();
									return;
								}
							}
							if (indexs___ < 269.0f)
							{
								if (indexs___ < 265.0f)
								{
									G->vr_agtt_refu[264] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 266.0f)
								{
									G->vr_agtt_refu[265] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 267.0f)
								{
									G->vr_agtt_refu[266] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 268.0f)
								{
									G->vr_agtt_refu[267] = value___;
									QCPP_LEAVE ();
									return;
								}
							}
							if (indexs___ < 269.0f)
							{
								G->vr_agtt_refu[268] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 270.0f)
							{
								G->vr_agtt_refu[269] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 271.0f)
							{
								G->vr_agtt_refu[270] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 272.0f)
							{
								G->vr_agtt_refu[271] = value___;
								QCPP_LEAVE ();
								return;
							}
						}
						if (indexs___ < 281.0f)
						{
							if (indexs___ < 277.0f)
							{
								if (indexs___ < 273.0f)
								{
									G->vr_agtt_refu[272] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 274.0f)
								{
									G->vr_agtt_refu[273] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 275.0f)
								{
									G->vr_agtt_refu[274] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 276.0f)
								{
									G->vr_agtt_refu[275] = value___;
									QCPP_LEAVE ();
									return;
								}
							}
							if (indexs___ < 277.0f)
							{
								G->vr_agtt_refu[276] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 278.0f)
							{
								G->vr_agtt_refu[277] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 279.0f)
							{
								G->vr_agtt_refu[278] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 280.0f)
							{
								G->vr_agtt_refu[279] = value___;
								QCPP_LEAVE ();
								return;
							}
						}
						if (indexs___ < 285.0f)
						{
							if (indexs___ < 281.0f)
							{
								G->vr_agtt_refu[280] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 282.0f)
							{
								G->vr_agtt_refu[281] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 283.0f)
							{
								G->vr_agtt_refu[282] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 284.0f)
							{
								G->vr_agtt_refu[283] = value___;
								QCPP_LEAVE ();
								return;
							}
						}
						if (indexs___ < 285.0f)
						{
							G->vr_agtt_refu[284] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 286.0f)
						{
							G->vr_agtt_refu[285] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 287.0f)
						{
							G->vr_agtt_refu[286] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 288.0f)
						{
							G->vr_agtt_refu[287] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 305.0f)
					{
						if (indexs___ < 297.0f)
						{
							if (indexs___ < 293.0f)
							{
								if (indexs___ < 289.0f)
								{
									G->vr_agtt_refu[288] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 290.0f)
								{
									G->vr_agtt_refu[289] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 291.0f)
								{
									G->vr_agtt_refu[290] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 292.0f)
								{
									G->vr_agtt_refu[291] = value___;
									QCPP_LEAVE ();
									return;
								}
							}
							if (indexs___ < 293.0f)
							{
								G->vr_agtt_refu[292] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 294.0f)
							{
								G->vr_agtt_refu[293] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 295.0f)
							{
								G->vr_agtt_refu[294] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 296.0f)
							{
								G->vr_agtt_refu[295] = value___;
								QCPP_LEAVE ();
								return;
							}
						}
						if (indexs___ < 301.0f)
						{
							if (indexs___ < 297.0f)
							{
								G->vr_agtt_refu[296] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 298.0f)
							{
								G->vr_agtt_refu[297] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 299.0f)
							{
								G->vr_agtt_refu[298] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 300.0f)
							{
								G->vr_agtt_refu[299] = value___;
								QCPP_LEAVE ();
								return;
							}
						}
						if (indexs___ < 301.0f)
						{
							G->vr_agtt_refu[300] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 302.0f)
						{
							G->vr_agtt_refu[301] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 303.0f)
						{
							G->vr_agtt_refu[302] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 304.0f)
						{
							G->vr_agtt_refu[303] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 313.0f)
					{
						if (indexs___ < 309.0f)
						{
							if (indexs___ < 305.0f)
							{
								G->vr_agtt_refu[304] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 306.0f)
							{
								G->vr_agtt_refu[305] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 307.0f)
							{
								G->vr_agtt_refu[306] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 308.0f)
							{
								G->vr_agtt_refu[307] = value___;
								QCPP_LEAVE ();
								return;
							}
						}
						if (indexs___ < 309.0f)
						{
							G->vr_agtt_refu[308] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 310.0f)
						{
							G->vr_agtt_refu[309] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 311.0f)
						{
							G->vr_agtt_refu[310] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 312.0f)
						{
							G->vr_agtt_refu[311] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 317.0f)
					{
						if (indexs___ < 313.0f)
						{
							G->vr_agtt_refu[312] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 314.0f)
						{
							G->vr_agtt_refu[313] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 315.0f)
						{
							G->vr_agtt_refu[314] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 316.0f)
						{
							G->vr_agtt_refu[315] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 317.0f)
					{
						G->vr_agtt_refu[316] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 318.0f)
					{
						G->vr_agtt_refu[317] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 319.0f)
					{
						G->vr_agtt_refu[318] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 320.0f)
					{
						G->vr_agtt_refu[319] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 353.0f)
				{
					if (indexs___ < 337.0f)
					{
						if (indexs___ < 329.0f)
						{
							if (indexs___ < 325.0f)
							{
								if (indexs___ < 321.0f)
								{
									G->vr_agtt_refu[320] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 322.0f)
								{
									G->vr_agtt_refu[321] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 323.0f)
								{
									G->vr_agtt_refu[322] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 324.0f)
								{
									G->vr_agtt_refu[323] = value___;
									QCPP_LEAVE ();
									return;
								}
							}
							if (indexs___ < 325.0f)
							{
								G->vr_agtt_refu[324] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 326.0f)
							{
								G->vr_agtt_refu[325] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 327.0f)
							{
								G->vr_agtt_refu[326] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 328.0f)
							{
								G->vr_agtt_refu[327] = value___;
								QCPP_LEAVE ();
								return;
							}
						}
						if (indexs___ < 333.0f)
						{
							if (indexs___ < 329.0f)
							{
								G->vr_agtt_refu[328] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 330.0f)
							{
								G->vr_agtt_refu[329] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 331.0f)
							{
								G->vr_agtt_refu[330] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 332.0f)
							{
								G->vr_agtt_refu[331] = value___;
								QCPP_LEAVE ();
								return;
							}
						}
						if (indexs___ < 333.0f)
						{
							G->vr_agtt_refu[332] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 334.0f)
						{
							G->vr_agtt_refu[333] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 335.0f)
						{
							G->vr_agtt_refu[334] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 336.0f)
						{
							G->vr_agtt_refu[335] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 345.0f)
					{
						if (indexs___ < 341.0f)
						{
							if (indexs___ < 337.0f)
							{
								G->vr_agtt_refu[336] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 338.0f)
							{
								G->vr_agtt_refu[337] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 339.0f)
							{
								G->vr_agtt_refu[338] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 340.0f)
							{
								G->vr_agtt_refu[339] = value___;
								QCPP_LEAVE ();
								return;
							}
						}
						if (indexs___ < 341.0f)
						{
							G->vr_agtt_refu[340] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 342.0f)
						{
							G->vr_agtt_refu[341] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 343.0f)
						{
							G->vr_agtt_refu[342] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 344.0f)
						{
							G->vr_agtt_refu[343] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 349.0f)
					{
						if (indexs___ < 345.0f)
						{
							G->vr_agtt_refu[344] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 346.0f)
						{
							G->vr_agtt_refu[345] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 347.0f)
						{
							G->vr_agtt_refu[346] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 348.0f)
						{
							G->vr_agtt_refu[347] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 349.0f)
					{
						G->vr_agtt_refu[348] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 350.0f)
					{
						G->vr_agtt_refu[349] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 351.0f)
					{
						G->vr_agtt_refu[350] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 352.0f)
					{
						G->vr_agtt_refu[351] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 369.0f)
				{
					if (indexs___ < 361.0f)
					{
						if (indexs___ < 357.0f)
						{
							if (indexs___ < 353.0f)
							{
								G->vr_agtt_refu[352] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 354.0f)
							{
								G->vr_agtt_refu[353] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 355.0f)
							{
								G->vr_agtt_refu[354] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 356.0f)
							{
								G->vr_agtt_refu[355] = value___;
								QCPP_LEAVE ();
								return;
							}
						}
						if (indexs___ < 357.0f)
						{
							G->vr_agtt_refu[356] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 358.0f)
						{
							G->vr_agtt_refu[357] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 359.0f)
						{
							G->vr_agtt_refu[358] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 360.0f)
						{
							G->vr_agtt_refu[359] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 365.0f)
					{
						if (indexs___ < 361.0f)
						{
							G->vr_agtt_refu[360] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 362.0f)
						{
							G->vr_agtt_refu[361] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 363.0f)
						{
							G->vr_agtt_refu[362] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 364.0f)
						{
							G->vr_agtt_refu[363] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 365.0f)
					{
						G->vr_agtt_refu[364] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 366.0f)
					{
						G->vr_agtt_refu[365] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 367.0f)
					{
						G->vr_agtt_refu[366] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 368.0f)
					{
						G->vr_agtt_refu[367] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 377.0f)
				{
					if (indexs___ < 373.0f)
					{
						if (indexs___ < 369.0f)
						{
							G->vr_agtt_refu[368] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 370.0f)
						{
							G->vr_agtt_refu[369] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 371.0f)
						{
							G->vr_agtt_refu[370] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 372.0f)
						{
							G->vr_agtt_refu[371] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 373.0f)
					{
						G->vr_agtt_refu[372] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 374.0f)
					{
						G->vr_agtt_refu[373] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 375.0f)
					{
						G->vr_agtt_refu[374] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 376.0f)
					{
						G->vr_agtt_refu[375] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 381.0f)
				{
					if (indexs___ < 377.0f)
					{
						G->vr_agtt_refu[376] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 378.0f)
					{
						G->vr_agtt_refu[377] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 379.0f)
					{
						G->vr_agtt_refu[378] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 380.0f)
					{
						G->vr_agtt_refu[379] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 381.0f)
				{
					G->vr_agtt_refu[380] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 382.0f)
				{
					G->vr_agtt_refu[381] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 383.0f)
				{
					G->vr_agtt_refu[382] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 384.0f)
				{
					G->vr_agtt_refu[383] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 449.0f)
			{
				if (indexs___ < 417.0f)
				{
					if (indexs___ < 401.0f)
					{
						if (indexs___ < 393.0f)
						{
							if (indexs___ < 389.0f)
							{
								if (indexs___ < 385.0f)
								{
									G->vr_agtt_refu[384] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 386.0f)
								{
									G->vr_agtt_refu[385] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 387.0f)
								{
									G->vr_agtt_refu[386] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 388.0f)
								{
									G->vr_agtt_refu[387] = value___;
									QCPP_LEAVE ();
									return;
								}
							}
							if (indexs___ < 389.0f)
							{
								G->vr_agtt_refu[388] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 390.0f)
							{
								G->vr_agtt_refu[389] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 391.0f)
							{
								G->vr_agtt_refu[390] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 392.0f)
							{
								G->vr_agtt_refu[391] = value___;
								QCPP_LEAVE ();
								return;
							}
						}
						if (indexs___ < 397.0f)
						{
							if (indexs___ < 393.0f)
							{
								G->vr_agtt_refu[392] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 394.0f)
							{
								G->vr_agtt_refu[393] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 395.0f)
							{
								G->vr_agtt_refu[394] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 396.0f)
							{
								G->vr_agtt_refu[395] = value___;
								QCPP_LEAVE ();
								return;
							}
						}
						if (indexs___ < 397.0f)
						{
							G->vr_agtt_refu[396] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 398.0f)
						{
							G->vr_agtt_refu[397] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 399.0f)
						{
							G->vr_agtt_refu[398] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 400.0f)
						{
							G->vr_agtt_refu[399] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 409.0f)
					{
						if (indexs___ < 405.0f)
						{
							if (indexs___ < 401.0f)
							{
								G->vr_agtt_refu[400] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 402.0f)
							{
								G->vr_agtt_refu[401] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 403.0f)
							{
								G->vr_agtt_refu[402] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 404.0f)
							{
								G->vr_agtt_refu[403] = value___;
								QCPP_LEAVE ();
								return;
							}
						}
						if (indexs___ < 405.0f)
						{
							G->vr_agtt_refu[404] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 406.0f)
						{
							G->vr_agtt_refu[405] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 407.0f)
						{
							G->vr_agtt_refu[406] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 408.0f)
						{
							G->vr_agtt_refu[407] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 413.0f)
					{
						if (indexs___ < 409.0f)
						{
							G->vr_agtt_refu[408] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 410.0f)
						{
							G->vr_agtt_refu[409] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 411.0f)
						{
							G->vr_agtt_refu[410] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 412.0f)
						{
							G->vr_agtt_refu[411] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 413.0f)
					{
						G->vr_agtt_refu[412] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 414.0f)
					{
						G->vr_agtt_refu[413] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 415.0f)
					{
						G->vr_agtt_refu[414] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 416.0f)
					{
						G->vr_agtt_refu[415] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 433.0f)
				{
					if (indexs___ < 425.0f)
					{
						if (indexs___ < 421.0f)
						{
							if (indexs___ < 417.0f)
							{
								G->vr_agtt_refu[416] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 418.0f)
							{
								G->vr_agtt_refu[417] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 419.0f)
							{
								G->vr_agtt_refu[418] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 420.0f)
							{
								G->vr_agtt_refu[419] = value___;
								QCPP_LEAVE ();
								return;
							}
						}
						if (indexs___ < 421.0f)
						{
							G->vr_agtt_refu[420] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 422.0f)
						{
							G->vr_agtt_refu[421] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 423.0f)
						{
							G->vr_agtt_refu[422] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 424.0f)
						{
							G->vr_agtt_refu[423] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 429.0f)
					{
						if (indexs___ < 425.0f)
						{
							G->vr_agtt_refu[424] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 426.0f)
						{
							G->vr_agtt_refu[425] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 427.0f)
						{
							G->vr_agtt_refu[426] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 428.0f)
						{
							G->vr_agtt_refu[427] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 429.0f)
					{
						G->vr_agtt_refu[428] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 430.0f)
					{
						G->vr_agtt_refu[429] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 431.0f)
					{
						G->vr_agtt_refu[430] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 432.0f)
					{
						G->vr_agtt_refu[431] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 441.0f)
				{
					if (indexs___ < 437.0f)
					{
						if (indexs___ < 433.0f)
						{
							G->vr_agtt_refu[432] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 434.0f)
						{
							G->vr_agtt_refu[433] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 435.0f)
						{
							G->vr_agtt_refu[434] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 436.0f)
						{
							G->vr_agtt_refu[435] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 437.0f)
					{
						G->vr_agtt_refu[436] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 438.0f)
					{
						G->vr_agtt_refu[437] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 439.0f)
					{
						G->vr_agtt_refu[438] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 440.0f)
					{
						G->vr_agtt_refu[439] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 445.0f)
				{
					if (indexs___ < 441.0f)
					{
						G->vr_agtt_refu[440] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 442.0f)
					{
						G->vr_agtt_refu[441] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 443.0f)
					{
						G->vr_agtt_refu[442] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 444.0f)
					{
						G->vr_agtt_refu[443] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 445.0f)
				{
					G->vr_agtt_refu[444] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 446.0f)
				{
					G->vr_agtt_refu[445] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 447.0f)
				{
					G->vr_agtt_refu[446] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 448.0f)
				{
					G->vr_agtt_refu[447] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 481.0f)
			{
				if (indexs___ < 465.0f)
				{
					if (indexs___ < 457.0f)
					{
						if (indexs___ < 453.0f)
						{
							if (indexs___ < 449.0f)
							{
								G->vr_agtt_refu[448] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 450.0f)
							{
								G->vr_agtt_refu[449] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 451.0f)
							{
								G->vr_agtt_refu[450] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 452.0f)
							{
								G->vr_agtt_refu[451] = value___;
								QCPP_LEAVE ();
								return;
							}
						}
						if (indexs___ < 453.0f)
						{
							G->vr_agtt_refu[452] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 454.0f)
						{
							G->vr_agtt_refu[453] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 455.0f)
						{
							G->vr_agtt_refu[454] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 456.0f)
						{
							G->vr_agtt_refu[455] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 461.0f)
					{
						if (indexs___ < 457.0f)
						{
							G->vr_agtt_refu[456] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 458.0f)
						{
							G->vr_agtt_refu[457] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 459.0f)
						{
							G->vr_agtt_refu[458] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 460.0f)
						{
							G->vr_agtt_refu[459] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 461.0f)
					{
						G->vr_agtt_refu[460] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 462.0f)
					{
						G->vr_agtt_refu[461] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 463.0f)
					{
						G->vr_agtt_refu[462] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 464.0f)
					{
						G->vr_agtt_refu[463] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 473.0f)
				{
					if (indexs___ < 469.0f)
					{
						if (indexs___ < 465.0f)
						{
							G->vr_agtt_refu[464] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 466.0f)
						{
							G->vr_agtt_refu[465] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 467.0f)
						{
							G->vr_agtt_refu[466] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 468.0f)
						{
							G->vr_agtt_refu[467] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 469.0f)
					{
						G->vr_agtt_refu[468] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 470.0f)
					{
						G->vr_agtt_refu[469] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 471.0f)
					{
						G->vr_agtt_refu[470] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 472.0f)
					{
						G->vr_agtt_refu[471] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 477.0f)
				{
					if (indexs___ < 473.0f)
					{
						G->vr_agtt_refu[472] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 474.0f)
					{
						G->vr_agtt_refu[473] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 475.0f)
					{
						G->vr_agtt_refu[474] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 476.0f)
					{
						G->vr_agtt_refu[475] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 477.0f)
				{
					G->vr_agtt_refu[476] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 478.0f)
				{
					G->vr_agtt_refu[477] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 479.0f)
				{
					G->vr_agtt_refu[478] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 480.0f)
				{
					G->vr_agtt_refu[479] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 497.0f)
			{
				if (indexs___ < 489.0f)
				{
					if (indexs___ < 485.0f)
					{
						if (indexs___ < 481.0f)
						{
							G->vr_agtt_refu[480] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 482.0f)
						{
							G->vr_agtt_refu[481] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 483.0f)
						{
							G->vr_agtt_refu[482] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 484.0f)
						{
							G->vr_agtt_refu[483] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 485.0f)
					{
						G->vr_agtt_refu[484] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 486.0f)
					{
						G->vr_agtt_refu[485] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 487.0f)
					{
						G->vr_agtt_refu[486] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 488.0f)
					{
						G->vr_agtt_refu[487] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 493.0f)
				{
					if (indexs___ < 489.0f)
					{
						G->vr_agtt_refu[488] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 490.0f)
					{
						G->vr_agtt_refu[489] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 491.0f)
					{
						G->vr_agtt_refu[490] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 492.0f)
					{
						G->vr_agtt_refu[491] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 493.0f)
				{
					G->vr_agtt_refu[492] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 494.0f)
				{
					G->vr_agtt_refu[493] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 495.0f)
				{
					G->vr_agtt_refu[494] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 496.0f)
				{
					G->vr_agtt_refu[495] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 505.0f)
			{
				if (indexs___ < 501.0f)
				{
					if (indexs___ < 497.0f)
					{
						G->vr_agtt_refu[496] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 498.0f)
					{
						G->vr_agtt_refu[497] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 499.0f)
					{
						G->vr_agtt_refu[498] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 500.0f)
					{
						G->vr_agtt_refu[499] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 501.0f)
				{
					G->vr_agtt_refu[500] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 502.0f)
				{
					G->vr_agtt_refu[501] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 503.0f)
				{
					G->vr_agtt_refu[502] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 504.0f)
				{
					G->vr_agtt_refu[503] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 509.0f)
			{
				if (indexs___ < 505.0f)
				{
					G->vr_agtt_refu[504] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 506.0f)
				{
					G->vr_agtt_refu[505] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 507.0f)
				{
					G->vr_agtt_refu[506] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 508.0f)
				{
					G->vr_agtt_refu[507] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 509.0f)
			{
				G->vr_agtt_refu[508] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 510.0f)
			{
				G->vr_agtt_refu[509] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 511.0f)
			{
				G->vr_agtt_refu[510] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 512.0f)
			{
				G->vr_agtt_refu[511] = value___;
				QCPP_LEAVE ();
				return;
			}
		}
	}
	bi::error (qstr::bounds_check_failed_nl);
	QCPP_LEAVE ();
	return;
}


// vr_agtune_test.qc:57
Ent VR_AGTT_Spawn (float kind, float code, float dist)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGTT_Spawn);
	int p, oldself, g_;
	glm::vec3 at;
	// entity p = vr_agtt_pl;
	p = G->vr_agtt_pl.ofs ();
	// makevectors([0, p.angles_y, 0]);
	bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (p)->angles.y);
	// traceline(p.origin, p.origin + v_forward * dist, TRUE, p);
	bi::traceline (E (p)->origin, E (p)->origin + (G->v_forward * dist), G->TRUE_, Ent (p));
	// vector at = trace_endpos - v_forward * 24;
	at = G->trace_endpos - (G->v_forward * 24.0f);
	// entity oldself = self;
	oldself = G->self.ofs ();
	// self = spawn();
	G->self = Ent (bi::spawn ().ofs ());
	// setorigin(self, at);
	bi::setorigin (G->self, at);
	// self.angles_y = vectoyaw(p.origin - at);
	bi::vectoyaw (E (p)->origin - at);
	QSETF (G->self, fld::angles_y, 746690, F (OFS_RETURN));
	// self.weapon = code;
	game::self ().set (&qfields::weapon, code);
	// VR_AM_Spawn(kind);
	qc::VR_AM_Spawn (kind);
	// entity g = self;
	g_ = G->self.ofs ();
	// self = oldself;
	G->self = Ent (oldself);
	// return g;
	return Ent (g_);
}

// vr_agtune_test.qc:74
void VR_AGTT_Remove (Ent g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGTT_Remove);
	// if(!g)
	if (!g_)
	{
		// return;
		return;
	}
	// if(g.vr_ag_prop)
	if (E (g_)->vr_ag_prop)
	{
		// g.vr_ag_prop.weaponinst = world;
		E (g_)->vr_ag_prop.set (&qfields::weaponinst, G->world);
		// remove(g.vr_ag_prop);
		bi::remove (E (g_)->vr_ag_prop);
	}
	// g.vr_ag_prop = world;
	g_.set (&qfields::vr_ag_prop, G->world);
	// remove(g);
	bi::remove (g_);
	// };
}

// vr_agtune_test.qc:90
void VR_AGTT_Hold (Ent g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGTT_Hold);
	// g.think = SUB_Null;
	g_.set (&qfields::think, G->SUB_Null);
	// g.nextthink = -1;
	g_.set (&qfields::nextthink, -1.0f);
	// g.enemy = vr_agtt_pl;
	g_.set (&qfields::enemy, G->vr_agtt_pl);
	// g.health = 1000;
	g_.set (&qfields::health, 1000.0f);
	// g.attack_finished = time + 100;
	g_.set (&qfields::attack_finished, G->time + 100.0f);
	// };
}

// vr_agtune_test.qc:99
void VR_AGTT_Hunt (Ent g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGTT_Hunt);
	// entity oldself = self;
	// self = g;
	const SelfScope selfScope (g_);
	// self.enemy = vr_agtt_pl;
	game::self ().set (&qfields::enemy, G->vr_agtt_pl);
	// FoundTarget();
	qc::FoundTarget (game::self ());
	// self = oldself;
	// };
}

// vr_agtune_test.qc:108
void VR_AGTT_Next (float c)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGTT_Next);
	// VR_AGTT_Remove(vr_agtt_g);
	qc::VR_AGTT_Remove (G->vr_agtt_g);
	// vr_agtt_g = world;
	G->vr_agtt_g = G->world;
	// vr_agtt_case = c;
	G->vr_agtt_case = c;
	// vr_agtt_phase = 0;
	G->vr_agtt_phase = 0.0f;
	// vr_agtt_t0 = time;
	G->vr_agtt_t0 = G->time;
	// vr_agtt_until = time + 20;
	G->vr_agtt_until = G->time + 20.0f;
	// };
}

// vr_agtune_test.qc:118
void VR_AGTT_End ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGTT_End);
	float t0;
	// VR_AGTT_Remove(vr_agtt_g);
	qc::VR_AGTT_Remove (G->vr_agtt_g);
	// vr_agtt_g = world;
	G->vr_agtt_g = G->world;
	// cvar_set("vr_agrunt_melee_speed", ftos(vr_agtt_keep[0]));
	bi::cvar_set (qstr::vr_agrunt_melee_speed, Str (QI (bi::ftos (G->vr_agtt_keep[0]).bits ())));
	// cvar_set("vr_agdknight", ftos(vr_agtt_keep[1]));
	bi::cvar_set (qstr::vr_agdknight, Str (QI (bi::ftos (G->vr_agtt_keep[1]).bits ())));
	// cvar_set("vr_agrunt_speed", "1");
	bi::cvar_set (qstr::vr_agrunt_speed, qstr::n1);
	// cvar_set("vr_agrunt_speed_back", "1");
	bi::cvar_set (qstr::vr_agrunt_speed_back, qstr::n1);
	// cvar_set("vr_agrunt_speed_strafe", "1");
	bi::cvar_set (qstr::vr_agrunt_speed_strafe, qstr::n1);
	// vr_agtt_pl.flags = vr_agtt_pl.flags - (vr_agtt_pl.flags & FL_NOTARGET);
	t0 = E (G->vr_agtt_pl)->flags - (float)((int)E (G->vr_agtt_pl)->flags & (int)G->VR_HANDGUARD_MAIN_);
	G->vr_agtt_pl.set (&qfields::flags, t0);
	// vr_agtt_case = 0;
	G->vr_agtt_case = 0.0f;
	// VR_Test_Verdict();
	qc::VR_Test_Verdict ();
	// cvar_set("vr_agtune_test", "0");
	bi::cvar_set (qstr::vr_agtune_test, qstr::n0);
	// };
}

// vr_agtune_test.qc:134
void VR_AGTT_Fire (float code, float want, Str name)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGTT_Fire);
	float t0;
	int p, ternary, t1;
	// if(vr_agtt_phase == 0)
	t0 = G->vr_agtt_phase == 0.0f;
	if (QI (t0))
	{
		// if(!VR_AG_Decode(code))
		t0 = qc::VR_AG_Decode (code);
		if (!QI (t0))
		{
			// VR_Test_Check(TRUE, sprintf("fire: %s: not here (no AD data): skipped", name));
			bi::sprintf (qstr::fire_s_not_here_no_ad, name);
			qc::VR_Test_Check (G->TRUE_, Str (QI (F (OFS_RETURN))));
			// vr_agtt_phase = 9;
			G->vr_agtt_phase = 9.0f;
			// return;
			return;
		}
		// vr_agtt_g = VR_AGTT_Spawn(VR_AM_GRUNT, code, 300);
		G->vr_agtt_g = qc::VR_AGTT_Spawn (G->cVR_OffHand, code, 300.0f);
		// vr_agtt_g.health = 1000;
		G->vr_agtt_g.set (&qfields::health, 1000.0f);
		// VR_AGTT_Hunt(vr_agtt_g);
		qc::VR_AGTT_Hunt (G->vr_agtt_g);
		// vr_agtt_shots = 0;
		G->vr_agtt_shots = 0.0f;
		// vr_agtt_last = -1;
		G->vr_agtt_last = -1.0f;
		// vr_agtt_gap = 100;
		G->vr_agtt_gap = 100.0f;
		// vr_agtt_phase = 1;
		G->vr_agtt_phase = 1.0f;
		// return;
		return;
	}
	// entity p = vr_agtt_g.vr_ag_prop;
	p = E (G->vr_agtt_g)->vr_ag_prop.ofs ();
	// if(p && p.vr_ag_total_shots > vr_agtt_shots)
	if (p)
	{
		t0 = E (p)->vr_ag_total_shots > G->vr_agtt_shots;
	}
	if (QF (p) && t0)
	{
		// if(vr_agtt_last >= 0)
		if (G->vr_agtt_last >= 0.0f)
		{
			// vr_agtt_gap = min(vr_agtt_gap, time - vr_agtt_last);
			G->vr_agtt_gap = qbi::min_ (G->vr_agtt_gap, G->time - G->vr_agtt_last);
		}
		// vr_agtt_shots = p.vr_ag_total_shots;
		G->vr_agtt_shots = E (p)->vr_ag_total_shots;
		// vr_agtt_last = time;
		G->vr_agtt_last = G->time;
		// p.weaponinst.wi_clip = max(p.weaponinst.wi_clip, 10); // (never a reload between)
		t0 = E (p)->weaponinst.bits ();
		F (OFS_RETURN) = qbi::max_ (E (E (p)->weaponinst)->wi_clip, 10.0f);
		Ent (QI (t0)).set (&qfields::wi_clip, F (OFS_RETURN));
	}
	// if(vr_agtt_shots >= 8 || time > vr_agtt_until)
	t1 = QI (G->time > G->vr_agtt_until);
	if ((G->vr_agtt_shots >= 8.0f) || QF (t1))
	{
		// VR_Test_Check(vr_agtt_shots >= 8 && fabs(vr_agtt_gap - want) < 0.02,
		t0 = G->vr_agtt_shots >= 8.0f;
		if (QI (t0))
		{
			t1 = QI (qbi::fabs (G->vr_agtt_gap - want) < 0.0199999996f);
		}
		t0 = t0 && QF (t1);
		// time > vr_agtt_until ? " (timed out)" : ""));
		if (G->time > G->vr_agtt_until)
		{
			ternary = qstr::timed_out.id ();
		}
		else
		{
			ternary = qstr::empty.id ();
		}
		bi::sprintf (qstr::fire_s_g_shots_the_least, name, G->vr_agtt_shots, G->vr_agtt_gap, want, ternary);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// vr_agtt_phase = 9;
		G->vr_agtt_phase = 9.0f;
	}
	// };
}

// vr_agtune_test.qc:174
float VR_AGTT_Reload (float wid)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGTT_Reload);
	float t, ternary;
	// if(vr_agtt_phase == 0)
	if (G->vr_agtt_phase == 0.0f)
	{
		// vr_agtt_g = VR_AGTT_Spawn(VR_AM_GRUNT, wid, 200);
		G->vr_agtt_g = qc::VR_AGTT_Spawn (G->cVR_OffHand, wid, 200.0f);
		// VR_AGTT_Hold(vr_agtt_g);
		qc::VR_AGTT_Hold (G->vr_agtt_g);
		// vr_agtt_g.vr_ag_prop.weaponinst.wi_clip = 0;
		Ent (E (E (G->vr_agtt_g)->vr_ag_prop)->weaponinst).set (&qfields::wi_clip, 0.0f);
		// vr_agtt_g.vr_ag_reserve = 50;
		G->vr_agtt_g.set (&qfields::vr_ag_reserve, 50.0f);
		// vr_agtt_shots = vr_agtt_g.vr_ag_reloads;
		G->vr_agtt_shots = E (G->vr_agtt_g)->vr_ag_reloads;
		// entity oldself = self;
		// self = vr_agtt_g;
		{
			const SelfScope selfScope (G->vr_agtt_g);
			// vr_ag_reload1();
			qc::vr_ag_reload1 (game::self ());
			// self = oldself;
		}
		// vr_agtt_t0 = time;
		G->vr_agtt_t0 = G->time;
		// vr_agtt_phase = 1;
		G->vr_agtt_phase = 1.0f;
		// return -1;
		return -1.0f;
	}
	// if(vr_agtt_g.vr_ag_reloads > vr_agtt_shots)
	if (E (G->vr_agtt_g)->vr_ag_reloads > G->vr_agtt_shots)
	{
		// float t = time - vr_agtt_t0;
		t = G->time - G->vr_agtt_t0;
		// VR_AGTT_Remove(vr_agtt_g);
		qc::VR_AGTT_Remove (G->vr_agtt_g);
		// vr_agtt_g = world;
		G->vr_agtt_g = G->world;
		// vr_agtt_phase = 0;
		G->vr_agtt_phase = 0.0f;
		// return t;
		return t;
	}
	// return time > vr_agtt_until ? 0 : -1;
	if (G->time > G->vr_agtt_until)
	{
		ternary = 0.0f;
		return ternary;
	}
	ternary = -1.0f;
	return ternary;
}

// vr_agtune_test.qc:203
float VR_AGTT_Step (Ent g_, float rel)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGTT_Step);
	float d;
	glm::vec3 o;
	// vector o = g.origin;
	o = E (g_)->origin;
	// entity oldself = self;
	// self = g;
	{
		const SelfScope selfScope (g_);
		// VR_AG_Walk(g.angles_y + rel, 10);
		qc::VR_AG_Walk (game::self (), E (g_)->angles.y + rel, 10.0f);
		// self = oldself;
	}
	// float d = vlen(g.origin - o);
	d = qbi::vlen (E (g_)->origin - o);
	// setorigin(g, o);
	bi::setorigin (g_, o);
	// return d;
	return d;
}

// vr_agtune_test.qc:215
void VR_AGTT_SpeedSet (float s, float b, float st)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGTT_SpeedSet);
	float t1 = F (77507); // (read before written on a path: the VM's slot)
	float f, bk, sd, t0;
	int g_;
	// cvar_set("vr_agrunt_speed", ftos(s));
	bi::cvar_set (qstr::vr_agrunt_speed, Str (QI (bi::ftos (s).bits ())));
	// cvar_set("vr_agrunt_speed_back", ftos(b));
	bi::cvar_set (qstr::vr_agrunt_speed_back, Str (QI (bi::ftos (b).bits ())));
	// cvar_set("vr_agrunt_speed_strafe", ftos(st));
	bi::cvar_set (qstr::vr_agrunt_speed_strafe, Str (QI (bi::ftos (st).bits ())));
	// entity g = vr_agtt_g;
	g_ = G->vr_agtt_g.ofs ();
	// float f = VR_AGTT_Step(g, 0);
	f = qc::VR_AGTT_Step (Ent (g_), 0.0f);
	// float bk = VR_AGTT_Step(g, 180);
	bk = qc::VR_AGTT_Step (Ent (g_), 180.0f);
	// float sd = VR_AGTT_Step(g, 90);
	sd = qc::VR_AGTT_Step (Ent (g_), 90.0f);
	// VR_Test_Check(fabs(f - 10 * s) < 0.05 && fabs(bk - 10 * s * b) < 0.05 && fabs(sd - 10 * s * st) < 0.05,
	t0 = qbi::fabs (f - (10.0f * s)) < 0.0500000007f;
	if (QI (t0))
	{
		t1 = qbi::fabs (bk - ((10.0f * s) * b)) < 0.0500000007f;
	}
	t0 = (t0 && t1) && qbi::fabs (sd - ((10.0f * s) * st)) < 0.0500000007f;
	// strcat(sprintf("speed: sliders %g/%g/%g: forward %.2f, back %.2f, sideways %.2f", s, b, st, f, bk, sd),
	bi::sprintf (qstr::speed_sliders_g_g_g_forward, s, b, st, f, bk, sd);
	// sprintf(" (want %.2f, %.2f, %.2f)", 10 * s, 10 * s * b, 10 * s * st)));
	I (OFS_PARM0) = qstr::want_2f_2f_2f.id ();
	F (OFS_PARM1) = 10.0f * s;
	F (OFS_PARM2) = (10.0f * s) * b;
	F (OFS_PARM3) = (10.0f * s) * st;
	t1 = F (OFS_RETURN);
	QCPP_BUILTIN (746969, 4, 65); // sprintf
	qc::VR_Test_Check (t0, Str (QI (bi::strcat (Str (QI (t1)), Str (QI (F (OFS_RETURN)))).bits ())));
	// };
}

// vr_agtune_test.qc:230
void VR_AGTT_SwingBegin (Ent g_, float raised)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGTT_SwingBegin);
	glm::vec3 v0;
	// entity oldself = self;
	// self = g;
	{
		const SelfScope selfScope (g_);
		// VR_AGP_Begin(VR_AGP_SWING);
		qc::VR_AGP_Begin (G->VR_ATT_DAGGER_);
		// self = oldself;
	}
	// g.vr_ag_act_kind = 0;
	g_.set (&qfields::vr_ag_act_kind, 0.0f);
	// g.vr_ag_act_var = 0.5;
	g_.set (&qfields::vr_ag_act_var, 0.5f);
	// if(raised)
	if (raised != 0.0f)
	{
		// g.vr_agpar_w = 1;
		g_.set (&qfields::vr_agpar_w, 1.0f);
		// g.vr_agpar_t = VR_AGPar_Chest(g) + '17 10 4'; // (a blow coming at its chest from its left)
		v0 = qc::VR_AGPar_Chest (g_) + glm::vec3 (17.0f, 10.0f, 4.0f);
		g_.set (&qfields::vr_agpar_t, v0);
		// g.vr_agpar_seen = time;
		g_.set (&qfields::vr_agpar_seen, G->time);
		// g.vr_agpar_ready = -1; // (no new parry: the one raised going out)
		g_.set (&qfields::vr_agpar_ready, -1.0f);
	}
	// vr_agtt_k = 0;
	G->vr_agtt_k = 0.0f;
	// };
}

// vr_agtune_test.qc:249
float VR_AGTT_Off (glm::vec3 f, glm::vec3 u, float k)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGTT_Off);
	float t0;
	// return max(vlen(f - vr_agtt_ref[k]), vlen(u - vr_agtt_refu[k])) * 57.29578;
	F (OFS_RETURN) = qbi::vlen (f - (qc::ArrayGet_vr_agtt_ref ((k * 3.0f) / 3.0f), QV (OFS_RETURN)));
	F (OFS_PARM0) = (k * 3.0f) / 3.0f;
	t0 = F (OFS_RETURN);
	QCPP_CALL (747009, 1, qct::ArrayGet_vr_agtt_refu);
	t0 = qbi::max_ (t0, qbi::vlen (u - QV (OFS_RETURN))) * 57.2957802f;
	return t0;
}

// vr_agtune_test.qc:255
void VR_AGTune_TestFrame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGTune_TestFrame);
	float req, sk, want, n, worn, c, t, ternary, ssg, k, shots, flying, seen, armed, cd, gun, span, t0, t1;
	int e, pl, g_, oldself, p, e2, ternary_77517;
	// float req = cvar_hget(cvarh_vr_agtune_test);
	req = qbi::cvar_hget (G->cvarh_vr_agtune_test);
	// if(!req)
	if (!QI (req))
	{
		// return;
		return;
	}
	// if(!vr_agtt_case && vr_agtt_phase != -1)
	t1 = G->vr_agtt_phase != -1.0f;
	if ((!G->vr_agtt_case) && t1)
	{
		// vr_agtt_pl = VR_Player();
		G->vr_agtt_pl = Ent (bi::find (G->world, fld::classname, qstr::player).ofs ());
		// if(!vr_agtt_pl)
		if (!G->vr_agtt_pl)
		{
			// return;
			return;
		}
		// VR_Test_BeginFlags("agtune", VR_TEST_LOUD);
		qc::VR_Test_BeginFlags (qstr::agtune, G->TRUE_);
		// vr_agtt_keep[0] = cvar_hget(cvarh_vr_agrunt_melee_speed);
		G->vr_agtt_keep[0] = qbi::cvar_hget (G->cvarh_vr_agrunt_melee_speed);
		// vr_agtt_keep[1] = cvar_hget(cvarh_vr_agdknight);
		G->vr_agtt_keep[1] = qbi::cvar_hget (G->cvarh_vr_agdknight);
		// if(req == 2)
		if (req == 2.0f)
		{
			// float sk = cvar_hget(cvarh_skill);
			sk = qbi::cvar_hget (G->cvarh_skill);
			// float want = VR_AgArmor_SkillValue(min(3, max(0, rint(sk))), 0);
			F (OFS_RETURN) = qbi::rint (sk);
			F (OFS_RETURN) = qbi::max_ (0.0f, F (OFS_RETURN));
			want = qc::VR_AgArmor_SkillValue (qbi::min_ (3.0f, F (OFS_RETURN)), 0.0f);
			// float n = 0;
			n = 0.0f;
			// float worn = 0;
			worn = 0.0f;
			// entity e = nextent(world);
			e = bi::nextent (G->world).ofs ();
			// while(e)
			for (;;)
			{
				frame.loop ();
				if (!e)
					break;
				// if(e.vr_ag && e.vr_ag_kind <= 3)
				t0 = E (e)->vr_ag;
				t1 = t0 != 0.0f;
				if (QI (t1))
				{
					t1 = E (e)->vr_ag_kind <= 3.0f;
				}
				if (t0 && t1)
				{
					// n = n + 1;
					n = n + 1.0f;
					// worn = worn + (e.vr_ar_type > 0);
					worn = worn + (E (e)->vr_ar_type > 0.0f);
				}
				// e = nextent(e);
				e = bi::nextent (Ent (e)).ofs ();
			}
			// }
			// VR_Test_Check(n >= 5 && fabs(worn / max(1, n) - want) <= 0.2,
			t0 = n >= 5.0f;
			if (QI (t0))
			{
				t1 = worn / qbi::max_ (1.0f, n);
				t1 = qbi::fabs (t1 - want) <= 0.200000003f;
			}
			t0 = t0 && t1;
			// mapname, sk, worn, n, worn / max(1, n), rint(sk), want));
			t1 = worn / qbi::max_ (1.0f, n);
			F (OFS_RETURN) = qbi::rint (sk);
			bi::sprintf (qstr::armour_s_on_skill_g_g, G->mapname, sk, worn, n, t1, F (OFS_RETURN), want);
			qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
			// VR_Test_Verdict();
			qc::VR_Test_Verdict ();
			// cvar_set("vr_agtune_test", "0");
			bi::cvar_set (qstr::vr_agtune_test, qstr::n0);
			// return;
			return;
		}
		// vr_agtt_pl.flags = vr_agtt_pl.flags | FL_NOTARGET;
		t1 = QF (QCPP_ADDRESS (G->vr_agtt_pl, fld::flags, 747115));
		QCPP_STOREP (QI (t1), QI ((float)((int)E (G->vr_agtt_pl)->flags | (int)G->VR_HANDGUARD_MAIN_)));
		// vr_agtt_k = 0;
		G->vr_agtt_k = 0.0f;
		// vr_agtt_rl0 = 0;
		G->vr_agtt_rl0 = 0.0f;
		// if(req == 3)
		if (req == 3.0f)
		{
			// VR_AGTT_Next(6); // (dkcool, on its own)
			qc::VR_AGTT_Next (6.0f);
			// return;
			return;
		}
		// VR_AGTT_Next(1);
		qc::VR_AGTT_Next (1.0f);
	}
	// entity pl = vr_agtt_pl;
	pl = G->vr_agtt_pl.ofs ();
	// pl.health = max(pl.health, 1000);
	F (OFS_RETURN) = qbi::max_ (E (pl)->health, 1000.0f);
	Ent (pl).set (&qfields::health, F (OFS_RETURN));
	// float c = vr_agtt_case;
	c = G->vr_agtt_case;
	// entity g = vr_agtt_g;
	g_ = G->vr_agtt_g.ofs ();
	// entity oldself = self;
	oldself = G->self.ofs ();
	// if(c == 1)
	if (c == 1.0f)
	{
		// pl.flags = pl.flags - (pl.flags & FL_NOTARGET);
		t0 = E (pl)->flags - (float)((int)E (pl)->flags & (int)G->VR_HANDGUARD_MAIN_);
		Ent (pl).set (&qfields::flags, t0);
		// if(vr_agtt_k == 0)
		if (G->vr_agtt_k == 0.0f)
		{
			// VR_AGTT_Fire(VR_AG_CODE_PLASMAGUN, AD_PLASMAGUN_REFIRE, "AD Plasma Gun");
			qc::VR_AGTT_Fire (G->VR_AG_CODE_PLASMAGUN_, G->VR_CARRY_GRIP_WINDOW_, qstr::ad_plasma_gun);
			// if(vr_agtt_phase == 9)
			if (G->vr_agtt_phase == 9.0f)
			{
				// VR_AGTT_Next(1);
				qc::VR_AGTT_Next (1.0f);
				// vr_agtt_k = 1;
				G->vr_agtt_k = 1.0f;
			}
			// return;
			return;
		}
		// VR_AGTT_Fire(WID_NAILGUN, 0.1, "nailgun");
		qc::VR_AGTT_Fire (6.0f, 0.100000001f, qstr::nailgun);
		// if(vr_agtt_phase == 9)
		if (G->vr_agtt_phase == 9.0f)
		{
			// vr_agtt_k = 0;
			G->vr_agtt_k = 0.0f;
			// pl.flags = pl.flags | FL_NOTARGET;
			Ent (pl).set (&qfields::flags, (float)((int)E (pl)->flags | (int)G->VR_HANDGUARD_MAIN_));
			// VR_AGTT_Next(2);
			qc::VR_AGTT_Next (2.0f);
		}
		// return;
		return;
	}
	// if(c == 2)
	if (c == 2.0f)
	{
		// float t = VR_AGTT_Reload(vr_agtt_rl0 > 0 ? WID_SUPER_SHOTGUN : WID_SHOTGUN);
		if (G->vr_agtt_rl0 > 0.0f)
		{
			ternary = 5.0f;
		}
		else
		{
			ternary = 4.0f;
		}
		t = qc::VR_AGTT_Reload (ternary);
		// if(t < 0)
		if (t < 0.0f)
		{
			// return;
			return;
		}
		// if(vr_agtt_rl0 <= 0)
		if (G->vr_agtt_rl0 <= 0.0f)
		{
			// vr_agtt_rl0 = max(0.001, t);
			G->vr_agtt_rl0 = qbi::max_ (0.00100000005f, t);
			// vr_agtt_until = time + 20;
			G->vr_agtt_until = G->time + 20.0f;
			// return;
			return;
		}
		// float ssg = cvar_hget(cvarh_vr_agrunt_reload_ssg);
		ssg = qbi::cvar_hget (G->cvarh_vr_agrunt_reload_ssg);
		// VR_Test_Check(t > 0 && fabs(t / vr_agtt_rl0 - ssg) < 0.03,
		t0 = t > 0.0f;
		if (QI (t0))
		{
			t1 = qbi::fabs ((t / G->vr_agtt_rl0) - ssg) < 0.0299999993f;
		}
		t0 = t0 && t1;
		// vr_agtt_rl0, t, t / vr_agtt_rl0, ssg));
		bi::sprintf (qstr::reload_the_shotgun_s_3f_s, G->vr_agtt_rl0, t, t / G->vr_agtt_rl0, ssg);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// vr_agtt_rl0 = 0;
		G->vr_agtt_rl0 = 0.0f;
		// VR_AGTT_Next(3);
		qc::VR_AGTT_Next (3.0f);
		// return;
		return;
	}
	// if(c == 3)
	if (c == 3.0f)
	{
		// if(vr_agtt_phase == 0)
		if (G->vr_agtt_phase == 0.0f)
		{
			// vr_agtt_g = VR_AGTT_Spawn(VR_AM_GRUNT, WID_SHOTGUN, 200);
			G->vr_agtt_g = qc::VR_AGTT_Spawn (G->cVR_OffHand, 4.0f, 200.0f);
			// VR_AGTT_Hold(vr_agtt_g);
			qc::VR_AGTT_Hold (G->vr_agtt_g);
			// vr_agtt_phase = 1;
			G->vr_agtt_phase = 1.0f;
			// return;
			return;
		}
		// if(!(vr_agtt_g.flags & FL_ONGROUND) && time < vr_agtt_until)
		if ((!(float)((int)E (G->vr_agtt_g)->flags & (int)G->FL_ONGROUND_)) && (G->time < G->vr_agtt_until))
		{
			// return; // (on its feet first: walkmove's)
			return;
		}
		// VR_AGTT_SpeedSet(1, 1, 1);
		qc::VR_AGTT_SpeedSet (1.0f, 1.0f, 1.0f);
		// VR_AGTT_SpeedSet(0.5, 1, 1);
		qc::VR_AGTT_SpeedSet (0.5f, 1.0f, 1.0f);
		// VR_AGTT_SpeedSet(1, 0.5, 1);
		qc::VR_AGTT_SpeedSet (1.0f, 0.5f, 1.0f);
		// VR_AGTT_SpeedSet(1, 1, 0.5);
		qc::VR_AGTT_SpeedSet (1.0f, 1.0f, 0.5f);
		// cvar_set("vr_agrunt_speed", "1");
		bi::cvar_set (qstr::vr_agrunt_speed, qstr::n1);
		// cvar_set("vr_agrunt_speed_back", "1");
		bi::cvar_set (qstr::vr_agrunt_speed_back, qstr::n1);
		// cvar_set("vr_agrunt_speed_strafe", "1");
		bi::cvar_set (qstr::vr_agrunt_speed_strafe, qstr::n1);
		// VR_AGTT_Next(4);
		qc::VR_AGTT_Next (4.0f);
		// return;
		return;
	}
	// if(c == 4)
	if (c == 4.0f)
	{
		// if(vr_agtt_phase == 0)
		if (G->vr_agtt_phase == 0.0f)
		{
			// cvar_set("vr_agrunt_melee_speed", "0.3");
			bi::cvar_set (qstr::vr_agrunt_melee_speed, qstr::n0_3);
			// vr_agtt_g = VR_AGTT_Spawn(VR_AM_GRUNT, WID_SWORD, 60);
			G->vr_agtt_g = qc::VR_AGTT_Spawn (G->cVR_OffHand, 13.0f, 60.0f);
			// VR_AGTT_Hold(vr_agtt_g);
			qc::VR_AGTT_Hold (G->vr_agtt_g);
			// vr_agtt_phase = 0.5;
			G->vr_agtt_phase = 0.5f;
			// vr_agtt_dev = 0;
			G->vr_agtt_dev = 0.0f;
			// vr_agtt_wmax = 0;
			G->vr_agtt_wmax = 0.0f;
			// vr_agtt_dev0 = 0;
			G->vr_agtt_dev0 = 0.0f;
			// return;
			return;
		}
		// if(vr_agtt_phase == 0.5)
		if (G->vr_agtt_phase == 0.5f)
		{
			// if(time - vr_agtt_t0 > 0.3) // (settled, its weapon posed a while)
			if ((G->time - G->vr_agtt_t0) > 0.300000012f)
			{
				// vr_agtt_home = g.origin;
				G->vr_agtt_home = E (g_)->origin;
				// vr_agtt_yaw = g.angles_y;
				G->vr_agtt_yaw = E (g_)->angles.y;
				// VR_AGTT_SwingBegin(g, FALSE);
				qc::VR_AGTT_SwingBegin (Ent (g_), G->cVR_OffHand);
				// vr_agtt_phase = 1;
				G->vr_agtt_phase = 1.0f;
			}
			// return;
			return;
		}
		// g.health = 1000;
		Ent (g_).set (&qfields::health, 1000.0f);
		// g.attack_finished = time + 100; // (its act's think its own: VR_AGP_Begin set it)
		Ent (g_).set (&qfields::attack_finished, G->time + 100.0f);
		// entity p = g.vr_ag_prop;
		p = E (g_)->vr_ag_prop.ofs ();
		// makevectors(p.angles);
		bi::makevectors (E (p)->angles);
		// float k = vr_agtt_k;
		k = G->vr_agtt_k;
		// vr_agtt_k = vr_agtt_k + 1;
		G->vr_agtt_k = G->vr_agtt_k + 1.0f;
		// if(g.vr_ag_act && k < 512)
		t0 = E (g_)->vr_ag_act;
		if (t0 && (k < 512.0f))
		{
			// if(vr_agtt_phase == 1)
			if (G->vr_agtt_phase == 1.0f)
			{
				// vr_agtt_ref[k] = v_forward;
				qc::ArraySet_vr_agtt_ref ((k * 3.0f) / 3.0f, G->v_forward);
				// vr_agtt_refu[k] = v_up;
				qc::ArraySet_vr_agtt_refu ((k * 3.0f) / 3.0f, G->v_up);
				// return;
				return;
			}
			// else if(time - vr_agtt_t0 >= 0.2)
			if ((G->time - G->vr_agtt_t0) >= 0.200000003f)
			{
				// vr_agtt_dev = max(vr_agtt_dev, VR_AGTT_Off(v_forward, v_up, k));
				F (OFS_RETURN) = qc::VR_AGTT_Off (G->v_forward, G->v_up, k);
				G->vr_agtt_dev = qbi::max_ (G->vr_agtt_dev, F (OFS_RETURN));
				// vr_agtt_wmax = max(vr_agtt_wmax, g.vr_agpar_w);
				G->vr_agtt_wmax = qbi::max_ (G->vr_agtt_wmax, E (g_)->vr_agpar_w);
				// return;
				return;
			}
			// vr_agtt_dev0 = max(vr_agtt_dev0, VR_AGTT_Off(v_forward, v_up, k)); // (the parry going out: it was in)
			F (OFS_RETURN) = qc::VR_AGTT_Off (G->v_forward, G->v_up, k);
			G->vr_agtt_dev0 = qbi::max_ (G->vr_agtt_dev0, F (OFS_RETURN));
			// return;
			return;
		}
		// if(vr_agtt_phase == 1)
		if (G->vr_agtt_phase == 1.0f)
		{
			// vr_agtt_phase = 2;
			G->vr_agtt_phase = 2.0f;
			// vr_agtt_t0 = time;
			G->vr_agtt_t0 = G->time;
			// setorigin(g, vr_agtt_home); // (as the reference began: its step in undone)
			bi::setorigin (Ent (g_), G->vr_agtt_home);
			// g.angles_y = vr_agtt_yaw;
			QSETF (g_, fld::angles_y, 747351, G->vr_agtt_yaw);
			// VR_AGTT_SwingBegin(g, TRUE);
			qc::VR_AGTT_SwingBegin (Ent (g_), G->TRUE_);
			// return;
			return;
		}
		// VR_Test_Check(vr_agtt_dev < 1 && vr_agtt_wmax < 0.01 && vr_agtt_dev0 > 5 && k > 30,
		t0 = (G->vr_agtt_dev < 1.0f) && (G->vr_agtt_wmax < 0.00999999978f);
		t0 = t0 && (G->vr_agtt_dev0 > 5.0f);
		t0 = t0 && (k > 30.0f);
		// vr_agtt_dev0, vr_agtt_dev, vr_agtt_wmax, k));
		bi::sprintf (qstr::swing_at_enemy_melee_speed_0, G->vr_agtt_dev0, G->vr_agtt_dev, G->vr_agtt_wmax, k);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// cvar_set("vr_agrunt_melee_speed", ftos(vr_agtt_keep[0]));
		bi::cvar_set (qstr::vr_agrunt_melee_speed, Str (QI (bi::ftos (G->vr_agtt_keep[0]).bits ())));
		// VR_AGTT_Next(5);
		qc::VR_AGTT_Next (5.0f);
		// return;
		return;
	}
	// if(c == 5)
	if (c == 5.0f)
	{
		// if(vr_agtt_phase == 0)
		if (G->vr_agtt_phase == 0.0f)
		{
			// cvar_set("vr_agdknight", "1");
			bi::cvar_set (qstr::vr_agdknight, qstr::n1);
			// makevectors([0, pl.angles_y, 0]);
			bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (pl)->angles.y);
			// self = spawn();
			G->self = Ent (bi::spawn ().ofs ());
			// self.classname = "monster_hell_knight";
			game::self ().set (&qfields::classname, qstr::monster_hell_knight);
			// setorigin(self, pl.origin + v_forward * 380);
			bi::setorigin (G->self, E (pl)->origin + (G->v_forward * 380.0f));
			// self.angles_y = pl.angles_y + 180;
			QSETF (G->self, fld::angles_y, 747403, E (pl)->angles.y + 180.0f);
			// self.weapon = WID_SHOTGUN;
			game::self ().set (&qfields::weapon, 4.0f);
			// monster_hell_knight();
			qc::monster_hell_knight ();
			// vr_agtt_g = self;
			G->vr_agtt_g = G->self;
			// self = oldself;
			G->self = Ent (oldself);
			// vr_agtt_phase = 1;
			G->vr_agtt_phase = 1.0f;
			// return;
			return;
		}
		// if(vr_agtt_phase == 1)
		if (G->vr_agtt_phase == 1.0f)
		{
			// if(!g.vr_ag || !g.vr_ag_prop)
			t0 = !E (g_)->vr_ag;
			if (!QI (t0))
			{
				t1 = QCPP_ENOT (E (g_)->vr_ag_prop);
			}
			if (t0 || t1)
			{
				// VR_Test_Check(FALSE, "cast: no armed death knight with a gun");
				qc::VR_Test_Check (G->cVR_OffHand, qstr::cast_no_armed_death_knight_with);
				// VR_AGTT_End();
				qc::VR_AGTT_End ();
				// return;
				return;
			}
			// pl.flags = pl.flags - (pl.flags & FL_NOTARGET);
			t0 = E (pl)->flags - (float)((int)E (pl)->flags & (int)G->VR_HANDGUARD_MAIN_);
			Ent (pl).set (&qfields::flags, t0);
			// g.enemy = pl;
			Ent (g_).set (&qfields::enemy, Ent (pl));
			// g.health = 1000;
			Ent (g_).set (&qfields::health, 1000.0f);
			// vr_agtt_shots0 = vr_am_cast_shots;
			G->vr_agtt_shots0 = G->vr_am_cast_shots;
			// vr_agtt_casts0 = vr_am_casts;
			G->vr_agtt_casts0 = G->vr_am_casts;
			// oldself = self;
			oldself = G->self.ofs ();
			// self = g;
			G->self = Ent (g_);
			// VR_AGP_Cast();
			qc::VR_AGP_Cast ();
			// self = oldself;
			G->self = Ent (oldself);
			// g.attack_finished = time + 100;
			Ent (g_).set (&qfields::attack_finished, G->time + 100.0f);
			// vr_agtt_phase = 2;
			G->vr_agtt_phase = 2.0f;
			// vr_agtt_gap = -1;
			G->vr_agtt_gap = -1.0f;
			// return;
			return;
		}
		// g.attack_finished = time + 100;
		Ent (g_).set (&qfields::attack_finished, G->time + 100.0f);
		// float shots = vr_am_cast_shots - vr_agtt_shots0;
		shots = G->vr_am_cast_shots - G->vr_agtt_shots0;
		// float flying = 0;
		flying = 0.0f;
		// entity e2 = find(world, classname, "knightspike");
		e2 = bi::find (G->world, fld::classname, qstr::knightspike).ofs ();
		// while(e2)
		for (;;)
		{
			frame.loop ();
			if (!e2)
				break;
			// flying = flying + (e2.owner == g);
			flying = flying + (E (e2)->owner.ofs () == g_);
			// e2 = find(e2, classname, "knightspike");
			e2 = bi::find (Ent (e2), fld::classname, qstr::knightspike).ofs ();
		}
		// }
		// if(vr_agtt_phase == 2 && shots >= 1)
		if ((G->vr_agtt_phase == 2.0f) && (shots >= 1.0f))
		{
			// vr_agtt_phase = 3;
			G->vr_agtt_phase = 3.0f;
			// vr_agtt_last = time;
			G->vr_agtt_last = G->time;
		}
		// if(vr_agtt_phase == 3 && shots >= 6 && vr_agtt_gap < 0)
		t0 = (G->vr_agtt_phase == 3.0f) && (shots >= 6.0f);
		t1 = G->vr_agtt_gap < 0.0f;
		if (t0 && t1)
		{
			// vr_agtt_gap = time - vr_agtt_last; // (the sweep's span, first to last)
			G->vr_agtt_gap = G->time - G->vr_agtt_last;
			// vr_agtt_dev = flying;              // (in flight as the last leaves)
			G->vr_agtt_dev = flying;
		}
		// if((vr_agtt_gap >= 0 && !find(world, classname, "vr_ag_caster")) || time > vr_agtt_until)
		t0 = G->vr_agtt_gap >= 0.0f;
		if (QI (t0))
		{
			t1 = QCPP_ENOT (bi::find (G->world, fld::classname, qstr::vr_ag_caster).ofs ());
		}
		t0 = t0 && t1;
		if (t0 || (G->time > G->vr_agtt_until))
		{
			// VR_Test_Check(shots == 6 && vr_agtt_dev == 6 && vr_am_casts - vr_agtt_casts0 == 1 && fabs(vr_agtt_gap - 0.5) < 0.03,
			t1 = G->vr_agtt_dev == 6.0f;
			t0 = (shots == 6.0f) && t1;
			if (QI (t0))
			{
				t1 = (G->vr_am_casts - G->vr_agtt_casts0) == 1.0f;
			}
			t0 = t0 && t1;
			if (QI (t0))
			{
				t1 = qbi::fabs (G->vr_agtt_gap - 0.5f) < 0.0299999993f;
			}
			t0 = t0 && t1;
			// shots, vr_agtt_gap, vr_agtt_dev, time > vr_agtt_until ? " (timed out)" : ""));
			if (G->time > G->vr_agtt_until)
			{
				ternary_77517 = qstr::timed_out.id ();
			}
			else
			{
				ternary_77517 = qstr::empty.id ();
			}
			bi::sprintf (qstr::cast_a_death_knight_s_gun, shots, G->vr_agtt_gap, G->vr_agtt_dev, ternary_77517);
			qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
			// VR_AGTT_End();
			qc::VR_AGTT_End ();
		}
		// return;
		return;
	}
	// if(c == 6)
	if (c == 6.0f)
	{
		// if(vr_agtt_phase == 0)
		if (G->vr_agtt_phase == 0.0f)
		{
			// cvar_set("vr_agdknight", "1");
			bi::cvar_set (qstr::vr_agdknight, qstr::n1);
			// makevectors([0, pl.angles_y, 0]);
			bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (pl)->angles.y);
			// self = spawn();
			G->self = Ent (bi::spawn ().ofs ());
			// self.classname = "monster_hell_knight";
			game::self ().set (&qfields::classname, qstr::monster_hell_knight);
			// setorigin(self, pl.origin + v_forward * 380);
			bi::setorigin (G->self, E (pl)->origin + (G->v_forward * 380.0f));
			// self.angles_y = pl.angles_y + 180;
			QSETF (G->self, fld::angles_y, 747543, E (pl)->angles.y + 180.0f);
			// self.weapon = WID_SHOTGUN;
			game::self ().set (&qfields::weapon, 4.0f);
			// monster_hell_knight();
			qc::monster_hell_knight ();
			// vr_agtt_g = self;
			G->vr_agtt_g = G->self;
			// self = oldself;
			G->self = Ent (oldself);
			// vr_agtt_t0 = time;
			G->vr_agtt_t0 = G->time;
			// vr_agtt_phase = 1;
			G->vr_agtt_phase = 1.0f;
			// return;
			return;
		}
		// if(vr_agtt_phase == 1)
		if (G->vr_agtt_phase == 1.0f)
		{
			// if(g.view_ofs_z <= 0)
			if (E (g_)->view_ofs.z <= 0.0f)
			{
				// if(time - vr_agtt_t0 > 2)
				if ((G->time - G->vr_agtt_t0) > 2.0f)
				{
					// VR_Test_Check(FALSE, "dkcool: his spawn finished (timed out)");
					qc::VR_Test_Check (G->cVR_OffHand, qstr::dkcool_his_spawn_finished_timed_out);
					// VR_AGTT_End();
					qc::VR_AGTT_End ();
				}
				// return;
				return;
			}
			// pl.flags = pl.flags - (pl.flags & FL_NOTARGET);
			t0 = E (pl)->flags - (float)((int)E (pl)->flags & (int)G->VR_HANDGUARD_MAIN_);
			Ent (pl).set (&qfields::flags, t0);
			// VR_AGTT_Hunt(vr_agtt_g);
			qc::VR_AGTT_Hunt (G->vr_agtt_g);
			// vr_agtt_rolls0 = vr_am_gun_rolls;
			G->vr_agtt_rolls0 = G->vr_am_gun_rolls;
			// vr_agtt_casts0 = vr_am_gun_casts;
			G->vr_agtt_casts0 = G->vr_am_gun_casts;
			// vr_agtt_t0 = time;
			G->vr_agtt_t0 = G->time;
			// vr_agtt_last = -1;
			G->vr_agtt_last = -1.0f;
			// vr_agtt_gap = 999999;
			G->vr_agtt_gap = 999999.0f;
			// vr_agtt_dev = 0;
			G->vr_agtt_dev = 0.0f;
			// vr_agtt_seen = 0;
			G->vr_agtt_seen = 0.0f;
			// vr_agtt_rolls = 0;
			G->vr_agtt_rolls = 0.0f;
			// vr_agtt_lastatk = time;
			G->vr_agtt_lastatk = G->time;
			// vr_agtt_phase = 2;
			G->vr_agtt_phase = 2.0f;
			// return;
			return;
		}
		// g.health = 1000;
		Ent (g_).set (&qfields::health, 1000.0f);
		// if(time >= vr_agtt_until)
		if (G->time >= G->vr_agtt_until)
		{
			// vr_agtt_until = time + 15; // (its log, for a reader: where he has got to)
			G->vr_agtt_until = G->time + 15.0f;
			// time - vr_agtt_t0, vlen(g.origin - pl.origin), g.enemy.classname, g.attack_finished - time, g.vr_ag_act));
			t0 = G->time - G->vr_agtt_t0;
			F (OFS_RETURN) = qbi::vlen (E (g_)->origin - E (pl)->origin);
			t1 = E (g_)->enemy.bits ();
			bi::dprint (bi::sprintf (qstr::agtune_dkcool_0f_s_0f_from,
			                         t0,
			                         F (OFS_RETURN),
			                         E (QI (t1))->classname.bits (),
			                         E (g_)->attack_finished - G->time,
			                         E (g_)->vr_ag_act));
		}
		// float seen = vr_am_gun_casts - vr_agtt_casts0;
		seen = G->vr_am_gun_casts - G->vr_agtt_casts0;
		// if(vr_am_gun_rolls - vr_agtt_rolls0 > vr_agtt_rolls)
		if ((G->vr_am_gun_rolls - G->vr_agtt_rolls0) > G->vr_agtt_rolls)
		{
			// vr_agtt_rolls = vr_am_gun_rolls - vr_agtt_rolls0;
			G->vr_agtt_rolls = G->vr_am_gun_rolls - G->vr_agtt_rolls0;
			// vr_agtt_lastatk = time;
			G->vr_agtt_lastatk = G->time;
		}
		// if(seen > vr_agtt_seen)
		if (seen > G->vr_agtt_seen)
		{
			// if(vr_agtt_last >= 0)
			if (G->vr_agtt_last >= 0.0f)
			{
				// vr_agtt_gap = min(vr_agtt_gap, time - vr_agtt_last);
				G->vr_agtt_gap = qbi::min_ (G->vr_agtt_gap, G->time - G->vr_agtt_last);
				// else
				// vr_agtt_dev = time - vr_agtt_t0; // (his first)
			}
			else
			{
				G->vr_agtt_dev = G->time - G->vr_agtt_t0;
				// vr_agtt_last = time;
			}
			G->vr_agtt_last = G->time;
			// vr_agtt_seen = seen;
			G->vr_agtt_seen = seen;
		}
		// float armed = g.vr_ag_prop && VR_AG_Class(g.vr_ag_wid) != VR_AG_CLASS_MELEE;
		t0 = E (g_)->vr_ag_prop.bits ();
		if (QI (t0))
		{
			t1 = qc::VR_AG_Class (E (g_)->vr_ag_wid) != 1.0f;
		}
		armed = t0 && t1;
		// if(!armed || time - vr_agtt_t0 >= VR_AGTT_DKCOOL_S)
		t0 = !armed;
		if (!QI (t0))
		{
			t1 = (G->time - G->vr_agtt_t0) >= G->TOOCLOSE_CHARMER_DISTANCE_;
		}
		if (t0 || t1)
		{
			// float cd = cvar_hget(cvarh_vr_agdknight_cast_cooldown);
			cd = qbi::cvar_hget (G->cvarh_vr_agdknight_cast_cooldown);
			// float gun = vr_am_gun_rolls - vr_agtt_rolls0 - seen;
			gun = (G->vr_am_gun_rolls - G->vr_agtt_rolls0) - seen;
			// float span = max(1, vr_agtt_lastatk - vr_agtt_t0); // (to his last attack)
			span = qbi::max_ (1.0f, G->vr_agtt_lastatk - G->vr_agtt_t0);
			// cd, span, seen, span / max(1, seen), vr_agtt_gap, vr_agtt_dev));
			t0 = span / qbi::max_ (1.0f, seen);
			bi::dprint (
			    bi::sprintf (qstr::agtune_dkcool_cooldown_g_s_over, cd, span, seen, t0, G->vr_agtt_gap, G->vr_agtt_dev));
			// gun, 100 * seen / max(1, seen + gun), g.vr_ag_wid, VR_AG_Class(g.vr_ag_wid), g.health));
			t0 = 100.0f * seen;
			t1 = seen + gun;
			t0 = t0 / qbi::max_ (1.0f, t1);
			F (OFS_RETURN) = qc::VR_AG_Class (E (g_)->vr_ag_wid);
			bi::dprint (
			    bi::sprintf (qstr::agtune_dkcool_g_gun_attacks_0f, gun, t0, E (g_)->vr_ag_wid, F (OFS_RETURN), E (g_)->health));
			// VR_Test_Check(span >= 30 && seen >= span / (2 * cd) && gun >= seen * 0.5 && vr_agtt_gap >= cd - 0.02,
			t0 = span >= 30.0f;
			if (QI (t0))
			{
				t1 = seen >= (span / (2.0f * cd));
			}
			t0 = t0 && t1;
			if (QI (t0))
			{
				t1 = gun >= (seen * 0.5f);
			}
			t0 = t0 && t1;
			if (QI (t0))
			{
				t1 = G->vr_agtt_gap >= (cd - 0.0199999996f);
			}
			// "dkcool: he attacks until his gun is spent, a cast at least every two cooldowns, none closer than one, firing between");
			qc::VR_Test_Check (float (t0 && t1), qstr::dkcool_he_attacks_until_his_gun);
			// VR_AGTT_End();
			qc::VR_AGTT_End ();
		}
		// return;
		return;
	}
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ArrayGet_vr_agtt_ref ()
{
	float* const qg = qcvm->globals;
	qc::ArrayGet_vr_agtt_ref (F (OFS_PARM0));
}
void ArrayGet_vr_agtt_refu ()
{
	float* const qg = qcvm->globals;
	qc::ArrayGet_vr_agtt_refu (F (OFS_PARM0));
}
void ArraySet_vr_agtt_ref ()
{
	float* const qg = qcvm->globals;
	qc::ArraySet_vr_agtt_ref (F (OFS_PARM0), QV (OFS_PARM1));
	QCPP_DONEG ();
}
void ArraySet_vr_agtt_refu ()
{
	float* const qg = qcvm->globals;
	qc::ArraySet_vr_agtt_refu (F (OFS_PARM0), QV (OFS_PARM1));
	QCPP_DONEG ();
}
void VR_AGTT_Spawn ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_AGTT_Spawn (F (OFS_PARM0), F (OFS_PARM1), F (OFS_PARM2)).ofs ();
}
void VR_AGTT_Remove ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGTT_Remove (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_AGTT_Hold ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGTT_Hold (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_AGTT_Hunt ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGTT_Hunt (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_AGTT_Next ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGTT_Next (F (OFS_PARM0));
	QCPP_DONEG ();
}
void VR_AGTT_End ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGTT_End ();
	QCPP_DONEG ();
}
void VR_AGTT_Fire ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGTT_Fire (F (OFS_PARM0), F (OFS_PARM1), Str (I (OFS_PARM2)));
	QCPP_DONEG ();
}
void VR_AGTT_Reload ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AGTT_Reload (F (OFS_PARM0));
}
void VR_AGTT_Step ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AGTT_Step (Ent (I (OFS_PARM0)), F (OFS_PARM1));
}
void VR_AGTT_SpeedSet ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGTT_SpeedSet (F (OFS_PARM0), F (OFS_PARM1), F (OFS_PARM2));
	QCPP_DONEG ();
}
void VR_AGTT_SwingBegin ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGTT_SwingBegin (Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void VR_AGTT_Off ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AGTT_Off (QV (OFS_PARM0), QV (OFS_PARM1), F (OFS_PARM2));
}
void VR_AGTune_TestFrame ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGTune_TestFrame ();
	QCPP_DONEG ();
}
} // namespace qct

#endif // QVR_TESTS
