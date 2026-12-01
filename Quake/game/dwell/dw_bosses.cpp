// dw_bosses.cpp -- the game code of QuakeC's dwell/dw_bosses.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/dwell.h"
#include "decls/base.h"
#include "decls/combat.h"
#include "decls/frikbot.h"
#include "decls/honey.h"
#include "decls/player.h"
#include "decls/vr.h"
#include "decls/weapons.h"
#include "gview/dwell/dw_bosses.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace g
{
constexpr int DW_HELL_ = 50558;
} // namespace g
namespace fld
{
constexpr int avelocity = 22;
constexpr int nextthink = 46;
constexpr int attack_finished = 475;
constexpr int targetname = 91;
constexpr int classname = 28;
constexpr int avelocity_y = 23;
constexpr int avelocity_z = 24;
constexpr int angles = 19;
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int dw_d1_missile = 24589;
constexpr int dw_d1_strafe = 24590;
constexpr int dw_d1_run = 24591;
constexpr int dw_d1_bigev = 24592;
constexpr int dw_d1_sideev = 24593;
constexpr int dw_d1_sidenext = 24594;
constexpr int dw_d1_side = 24595;
constexpr int dw_d1_attack = 24596;
constexpr int dw_d1_check = 24597;
constexpr int dw_d1_channel = 24598;
constexpr int dw_d1_wake = 24599;
constexpr int dw_d1_survive = 24600;
constexpr int dw_d1_deathev = 24601;
constexpr int dw_d1_die = 24602;
constexpr int dw_d1_pain = 24603;
constexpr int dw_d1_walk = 24604;
constexpr int dw_monster_d1boss = 24605;
constexpr int dw_d2_head = 24606;
constexpr int dw_d2_nextcorner = 24607;
constexpr int dw_d2_turn = 24608;
constexpr int DW_SwarmShot = 24609;
constexpr int dw_d2_swarm = 24610;
constexpr int dw_d2_fly = 24611;
constexpr int dw_d2_pushout = 24612;
constexpr int dw_d2_freeplayers = 24613;
constexpr int dw_d2_think = 24614;
constexpr int DW_D2_FightBox = 24615;
constexpr int dw_d2_wake = 24616;
constexpr int dw_d2_intro = 24617;
constexpr int dw_d2_survive = 24618;
constexpr int dw_d2_deathev = 24619;
constexpr int dw_d2_dead = 24620;
constexpr int dw_d2_die = 24621;
constexpr int dw_monster_d2boss = 24622;
constexpr int dw_killboss_use = 24623;
constexpr int dw_trigger_killboss = 24624;
constexpr int DW_HellHit = 24625;
constexpr int dw_hb_fade = 24626;
constexpr int dw_hb_resume = 24627;
constexpr int dw_hb_touch = 24628;
constexpr int DW_HellShot = 24629;
constexpr int DW_HellPiece = 24630;
constexpr int DW_HellRing = 24631;
constexpr int DW_PulseRadius = 24632;
constexpr int dw_hell_wheelshot = 24633;
constexpr int dw_hell_tick = 24634;
constexpr int DW_HellStart = 24635;
constexpr int dw_bullethell_use = 24636;
constexpr int dw_target_bullethell = 24637;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm bounds_check_failed_0_g_g {76598}; // "bounds check failed (0 <= %g < %g is false)\n"
constexpr game::StrImm d1boss_aggro_wav {76240}; // "d1boss/aggro.wav"
constexpr game::StrImm d1boss_atk_wav {76234}; // "d1boss/atk.wav"
constexpr game::StrImm d1boss_pain1_wav {76238}; // "d1boss/pain1.wav"
constexpr game::StrImm d1boss_pain2_wav {76239}; // "d1boss/pain2.wav"
constexpr game::StrImm d1boss_phasechange_wav {76236}; // "d1boss/phasechange.wav"
constexpr game::StrImm d1boss_proj_wav {76233}; // "d1boss/proj.wav"
constexpr game::StrImm d2boss_death_wav {76269}; // "d2boss/death.wav"
constexpr game::StrImm dw_d2_shield {76271}; // "dw_d2_shield"
constexpr game::StrImm dw_hellmark {76249}; // "dw_hellmark"
constexpr game::StrImm dw_hellshot {76274}; // "dw_hellshot"
constexpr game::StrImm dw_helltask {76275}; // "dw_helltask"
constexpr game::StrImm dwboss_d1boss_died_nl {76237}; // "dwboss: d1boss died\n"
constexpr game::StrImm dwboss_d1boss_phase_g_over_nl {76235}; // "dwboss: d1boss phase %g over\n"
constexpr game::StrImm dwboss_d2boss_died_nl {76268}; // "dwboss: d2boss died\n"
constexpr game::StrImm dwboss_d2boss_fight_nl {76259}; // "dwboss: d2boss fight\n"
constexpr game::StrImm dwboss_d2boss_marked_nl {76273}; // "dwboss: d2boss marked\n"
constexpr game::StrImm dwboss_d2boss_phase_over_nl {76267}; // "dwboss: d2boss phase over\n"
constexpr game::StrImm dwboss_d2boss_pushed_s_out_of {76252}; // "dwboss: d2boss pushed %s out of its box to %v\n"
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm monster_d1boss {55782}; // "monster_d1boss"
constexpr game::StrImm monster_d2boss {55783}; // "monster_d2boss"
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm progs_e2_hell_rocket_mdl {76248}; // "progs/e2/hell_rocket.mdl"
constexpr game::StrImm progs_e2_marker_mdl {76250}; // "progs/e2/marker.mdl"
constexpr game::StrImm progs_gib1_mdl {53702}; // "progs/gib1.mdl"
constexpr game::StrImm progs_gib3_mdl {53704}; // "progs/gib3.mdl"
constexpr game::StrImm progs_gib_d2bosscrystala_mdl {76261}; // "progs/gib_d2bosscrystala.mdl"
constexpr game::StrImm progs_gib_d2bosscrystalb_mdl {76262}; // "progs/gib_d2bosscrystalb.mdl"
constexpr game::StrImm progs_gib_d2bosscrystalc_mdl {76264}; // "progs/gib_d2bosscrystalc.mdl"
constexpr game::StrImm progs_gib_d2bossstonec_mdl {76265}; // "progs/gib_d2bossstonec.mdl"
constexpr game::StrImm progs_gib_d2bossstoned_mdl {76266}; // "progs/gib_d2bossstoned.mdl"
constexpr game::StrImm progs_mon_d1boss_mdl {56471}; // "progs/mon_d1boss.mdl"
constexpr game::StrImm progs_mon_d2boss_mdl {76270}; // "progs/mon_d2boss.mdl"
constexpr game::StrImm progs_mon_d2bossb_mdl {76260}; // "progs/mon_d2bossb.mdl"
constexpr game::StrImm progs_proj_d1boss_mdl {76232}; // "progs/proj_d1boss.mdl"
constexpr game::StrImm was_killed_by_the_sculptor {76272}; // " was killed by the Sculptor"
constexpr game::StrImm was_put_to_sleep_by_the {76241}; // " was put to sleep by The Awoken"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// dwell/dw_bosses.qc:638
void ArrayGet_DW_HELL (float __indexg)
{
	QCPP_ENTERF (25211);
	// {
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 155.0f)
		{
			if (__indexg < 78.0f)
			{
				if (__indexg < 39.0f)
				{
					if (__indexg < 20.0f)
					{
						if (__indexg < 10.0f)
						{
							if (__indexg < 5.0f)
							{
								if (__indexg < 1.0f)
								{
									QCPP_RETURNG (g::DW_HELL_);
									return;
								}
								if (__indexg < 2.0f)
								{
									QCPP_RETURNG (g::DW_HELL_ + 1);
									return;
								}
								if (__indexg < 3.0f)
								{
									QCPP_RETURNG (g::DW_HELL_ + 2);
									return;
								}
								if (__indexg < 4.0f)
								{
									QCPP_RETURNG (g::DW_HELL_ + 3);
									return;
								}
							}
							if (__indexg < 7.0f)
							{
								if (__indexg < 5.0f)
								{
									QCPP_RETURNG (g::DW_HELL_ + 4);
									return;
								}
								if (__indexg < 6.0f)
								{
									QCPP_RETURNG (g::DW_HELL_ + 5);
									return;
								}
							}
							if (__indexg < 7.0f)
							{
								QCPP_RETURNG (g::DW_HELL_ + 6);
								return;
							}
							if (__indexg < 8.0f)
							{
								QCPP_RETURNG (g::DW_HELL_ + 7);
								return;
							}
							if (__indexg < 9.0f)
							{
								QCPP_RETURNG (g::DW_HELL_ + 8);
								return;
							}
						}
						if (__indexg < 15.0f)
						{
							if (__indexg < 12.0f)
							{
								if (__indexg < 10.0f)
								{
									QCPP_RETURNG (g::DW_HELL_ + 9);
									return;
								}
								if (__indexg < 11.0f)
								{
									QCPP_RETURNG (g::DW_HELL_ + 10);
									return;
								}
							}
							if (__indexg < 12.0f)
							{
								QCPP_RETURNG (g::DW_HELL_ + 11);
								return;
							}
							if (__indexg < 13.0f)
							{
								QCPP_RETURNG (g::DW_HELL_ + 12);
								return;
							}
							if (__indexg < 14.0f)
							{
								QCPP_RETURNG (g::DW_HELL_ + 13);
								return;
							}
						}
						if (__indexg < 17.0f)
						{
							if (__indexg < 15.0f)
							{
								QCPP_RETURNG (g::DW_HELL_ + 14);
								return;
							}
							if (__indexg < 16.0f)
							{
								QCPP_RETURNG (g::DW_HELL_ + 15);
								return;
							}
						}
						if (__indexg < 17.0f)
						{
							QCPP_RETURNG (g::DW_HELL_ + 16);
							return;
						}
						if (__indexg < 18.0f)
						{
							QCPP_RETURNG (g::DW_HELL_ + 17);
							return;
						}
						if (__indexg < 19.0f)
						{
							QCPP_RETURNG (g::DW_HELL_ + 18);
							return;
						}
					}
					if (__indexg < 29.0f)
					{
						if (__indexg < 24.0f)
						{
							if (__indexg < 20.0f)
							{
								QCPP_RETURNG (g::DW_HELL_ + 19);
								return;
							}
							if (__indexg < 21.0f)
							{
								QCPP_RETURNG (g::DW_HELL_ + 20);
								return;
							}
							if (__indexg < 22.0f)
							{
								QCPP_RETURNG (g::DW_HELL_ + 21);
								return;
							}
							if (__indexg < 23.0f)
							{
								QCPP_RETURNG (g::DW_HELL_ + 22);
								return;
							}
						}
						if (__indexg < 26.0f)
						{
							if (__indexg < 24.0f)
							{
								QCPP_RETURNG (g::DW_HELL_ + 23);
								return;
							}
							if (__indexg < 25.0f)
							{
								QCPP_RETURNG (g::DW_HELL_ + 24);
								return;
							}
						}
						if (__indexg < 26.0f)
						{
							QCPP_RETURNG (g::DW_HELL_ + 25);
							return;
						}
						if (__indexg < 27.0f)
						{
							QCPP_RETURNG (g::DW_HELL_ + 26);
							return;
						}
						if (__indexg < 28.0f)
						{
							QCPP_RETURNG (g::DW_HELL_ + 27);
							return;
						}
					}
					if (__indexg < 34.0f)
					{
						if (__indexg < 31.0f)
						{
							if (__indexg < 29.0f)
							{
								QCPP_RETURNG (g::DW_HELL_ + 28);
								return;
							}
							if (__indexg < 30.0f)
							{
								QCPP_RETURNG (g::DW_HELL_ + 29);
								return;
							}
						}
						if (__indexg < 31.0f)
						{
							QCPP_RETURNG (g::DW_HELL_ + 30);
							return;
						}
						if (__indexg < 32.0f)
						{
							QCPP_RETURNG (g::DW_HELL_ + 31);
							return;
						}
						if (__indexg < 33.0f)
						{
							QCPP_RETURNG (g::DW_HELL_ + 32);
							return;
						}
					}
					if (__indexg < 36.0f)
					{
						if (__indexg < 34.0f)
						{
							QCPP_RETURNG (g::DW_HELL_ + 33);
							return;
						}
						if (__indexg < 35.0f)
						{
							QCPP_RETURNG (g::DW_HELL_ + 34);
							return;
						}
					}
					if (__indexg < 36.0f)
					{
						QCPP_RETURNG (g::DW_HELL_ + 35);
						return;
					}
					if (__indexg < 37.0f)
					{
						QCPP_RETURNG (g::DW_HELL_ + 36);
						return;
					}
					if (__indexg < 38.0f)
					{
						QCPP_RETURNG (g::DW_HELL_ + 37);
						return;
					}
				}
				if (__indexg < 58.0f)
				{
					if (__indexg < 48.0f)
					{
						if (__indexg < 43.0f)
						{
							if (__indexg < 39.0f)
							{
								QCPP_RETURNG (g::DW_HELL_ + 38);
								return;
							}
							if (__indexg < 40.0f)
							{
								QCPP_RETURNG (g::DW_HELL_ + 39);
								return;
							}
							if (__indexg < 41.0f)
							{
								QCPP_RETURNG (g::DW_HELL_ + 40);
								return;
							}
							if (__indexg < 42.0f)
							{
								QCPP_RETURNG (g::DW_HELL_ + 41);
								return;
							}
						}
						if (__indexg < 45.0f)
						{
							if (__indexg < 43.0f)
							{
								QCPP_RETURNG (g::DW_HELL_ + 42);
								return;
							}
							if (__indexg < 44.0f)
							{
								QCPP_RETURNG (g::DW_HELL_ + 43);
								return;
							}
						}
						if (__indexg < 45.0f)
						{
							QCPP_RETURNG (g::DW_HELL_ + 44);
							return;
						}
						if (__indexg < 46.0f)
						{
							QCPP_RETURNG (g::DW_HELL_ + 45);
							return;
						}
						if (__indexg < 47.0f)
						{
							QCPP_RETURNG (g::DW_HELL_ + 46);
							return;
						}
					}
					if (__indexg < 53.0f)
					{
						if (__indexg < 50.0f)
						{
							if (__indexg < 48.0f)
							{
								QCPP_RETURNG (g::DW_HELL_ + 47);
								return;
							}
							if (__indexg < 49.0f)
							{
								QCPP_RETURNG (g::DW_HELL_ + 48);
								return;
							}
						}
						if (__indexg < 50.0f)
						{
							QCPP_RETURNG (g::DW_HELL_ + 49);
							return;
						}
						if (__indexg < 51.0f)
						{
							QCPP_RETURNG (g::DW_HELL_ + 50);
							return;
						}
						if (__indexg < 52.0f)
						{
							QCPP_RETURNG (g::DW_HELL_ + 51);
							return;
						}
					}
					if (__indexg < 55.0f)
					{
						if (__indexg < 53.0f)
						{
							QCPP_RETURNG (g::DW_HELL_ + 52);
							return;
						}
						if (__indexg < 54.0f)
						{
							QCPP_RETURNG (g::DW_HELL_ + 53);
							return;
						}
					}
					if (__indexg < 55.0f)
					{
						QCPP_RETURNG (g::DW_HELL_ + 54);
						return;
					}
					if (__indexg < 56.0f)
					{
						QCPP_RETURNG (g::DW_HELL_ + 55);
						return;
					}
					if (__indexg < 57.0f)
					{
						QCPP_RETURNG (g::DW_HELL_ + 56);
						return;
					}
				}
				if (__indexg < 68.0f)
				{
					if (__indexg < 63.0f)
					{
						if (__indexg < 60.0f)
						{
							if (__indexg < 58.0f)
							{
								QCPP_RETURNG (g::DW_HELL_ + 57);
								return;
							}
							if (__indexg < 59.0f)
							{
								QCPP_RETURNG (g::DW_HELL_ + 58);
								return;
							}
						}
						if (__indexg < 60.0f)
						{
							QCPP_RETURNG (g::DW_HELL_ + 59);
							return;
						}
						if (__indexg < 61.0f)
						{
							QCPP_RETURNG (g::DW_HELL_ + 60);
							return;
						}
						if (__indexg < 62.0f)
						{
							QCPP_RETURNG (g::DW_HELL_ + 61);
							return;
						}
					}
					if (__indexg < 65.0f)
					{
						if (__indexg < 63.0f)
						{
							QCPP_RETURNG (g::DW_HELL_ + 62);
							return;
						}
						if (__indexg < 64.0f)
						{
							QCPP_RETURNG (g::DW_HELL_ + 63);
							return;
						}
					}
					if (__indexg < 65.0f)
					{
						QCPP_RETURNG (g::DW_HELL_ + 64);
						return;
					}
					if (__indexg < 66.0f)
					{
						QCPP_RETURNG (g::DW_HELL_ + 65);
						return;
					}
					if (__indexg < 67.0f)
					{
						QCPP_RETURNG (g::DW_HELL_ + 66);
						return;
					}
				}
				if (__indexg < 73.0f)
				{
					if (__indexg < 70.0f)
					{
						if (__indexg < 68.0f)
						{
							QCPP_RETURNG (g::DW_HELL_ + 67);
							return;
						}
						if (__indexg < 69.0f)
						{
							QCPP_RETURNG (g::DW_HELL_ + 68);
							return;
						}
					}
					if (__indexg < 70.0f)
					{
						QCPP_RETURNG (g::DW_HELL_ + 69);
						return;
					}
					if (__indexg < 71.0f)
					{
						QCPP_RETURNG (g::DW_HELL_ + 70);
						return;
					}
					if (__indexg < 72.0f)
					{
						QCPP_RETURNG (g::DW_HELL_ + 71);
						return;
					}
				}
				if (__indexg < 75.0f)
				{
					if (__indexg < 73.0f)
					{
						QCPP_RETURNG (g::DW_HELL_ + 72);
						return;
					}
					if (__indexg < 74.0f)
					{
						QCPP_RETURNG (g::DW_HELL_ + 73);
						return;
					}
				}
				if (__indexg < 75.0f)
				{
					QCPP_RETURNG (g::DW_HELL_ + 74);
					return;
				}
				if (__indexg < 76.0f)
				{
					QCPP_RETURNG (g::DW_HELL_ + 75);
					return;
				}
				if (__indexg < 77.0f)
				{
					QCPP_RETURNG (g::DW_HELL_ + 76);
					return;
				}
			}
			if (__indexg < 116.0f)
			{
				if (__indexg < 97.0f)
				{
					if (__indexg < 87.0f)
					{
						if (__indexg < 82.0f)
						{
							if (__indexg < 78.0f)
							{
								QCPP_RETURNG (g::DW_HELL_ + 77);
								return;
							}
							if (__indexg < 79.0f)
							{
								QCPP_RETURNG (g::DW_HELL_ + 78);
								return;
							}
							if (__indexg < 80.0f)
							{
								QCPP_RETURNG (g::DW_HELL_ + 79);
								return;
							}
							if (__indexg < 81.0f)
							{
								QCPP_RETURNG (g::DW_HELL_ + 80);
								return;
							}
						}
						if (__indexg < 84.0f)
						{
							if (__indexg < 82.0f)
							{
								QCPP_RETURNG (g::DW_HELL_ + 81);
								return;
							}
							if (__indexg < 83.0f)
							{
								QCPP_RETURNG (g::DW_HELL_ + 82);
								return;
							}
						}
						if (__indexg < 84.0f)
						{
							QCPP_RETURNG (g::DW_HELL_ + 83);
							return;
						}
						if (__indexg < 85.0f)
						{
							QCPP_RETURNG (g::DW_HELL_ + 84);
							return;
						}
						if (__indexg < 86.0f)
						{
							QCPP_RETURNG (g::DW_HELL_ + 85);
							return;
						}
					}
					if (__indexg < 92.0f)
					{
						if (__indexg < 89.0f)
						{
							if (__indexg < 87.0f)
							{
								QCPP_RETURNG (g::DW_HELL_ + 86);
								return;
							}
							if (__indexg < 88.0f)
							{
								QCPP_RETURNG (g::DW_HELL_ + 87);
								return;
							}
						}
						if (__indexg < 89.0f)
						{
							QCPP_RETURNG (g::DW_HELL_ + 88);
							return;
						}
						if (__indexg < 90.0f)
						{
							QCPP_RETURNG (g::DW_HELL_ + 89);
							return;
						}
						if (__indexg < 91.0f)
						{
							QCPP_RETURNG (g::DW_HELL_ + 90);
							return;
						}
					}
					if (__indexg < 94.0f)
					{
						if (__indexg < 92.0f)
						{
							QCPP_RETURNG (g::DW_HELL_ + 91);
							return;
						}
						if (__indexg < 93.0f)
						{
							QCPP_RETURNG (g::DW_HELL_ + 92);
							return;
						}
					}
					if (__indexg < 94.0f)
					{
						QCPP_RETURNG (g::DW_HELL_ + 93);
						return;
					}
					if (__indexg < 95.0f)
					{
						QCPP_RETURNG (g::DW_HELL_ + 94);
						return;
					}
					if (__indexg < 96.0f)
					{
						QCPP_RETURNG (g::DW_HELL_ + 95);
						return;
					}
				}
				if (__indexg < 106.0f)
				{
					if (__indexg < 101.0f)
					{
						if (__indexg < 97.0f)
						{
							QCPP_RETURNG (g::DW_HELL_ + 96);
							return;
						}
						if (__indexg < 98.0f)
						{
							QCPP_RETURNG (g::DW_HELL_ + 97);
							return;
						}
						if (__indexg < 99.0f)
						{
							QCPP_RETURNG (g::DW_HELL_ + 98);
							return;
						}
						if (__indexg < 100.0f)
						{
							QCPP_RETURNG (g::DW_HELL_ + 99);
							return;
						}
					}
					if (__indexg < 103.0f)
					{
						if (__indexg < 101.0f)
						{
							QCPP_RETURNG (g::DW_HELL_ + 100);
							return;
						}
						if (__indexg < 102.0f)
						{
							QCPP_RETURNG (g::DW_HELL_ + 101);
							return;
						}
					}
					if (__indexg < 103.0f)
					{
						QCPP_RETURNG (g::DW_HELL_ + 102);
						return;
					}
					if (__indexg < 104.0f)
					{
						QCPP_RETURNG (g::DW_HELL_ + 103);
						return;
					}
					if (__indexg < 105.0f)
					{
						QCPP_RETURNG (g::DW_HELL_ + 104);
						return;
					}
				}
				if (__indexg < 111.0f)
				{
					if (__indexg < 108.0f)
					{
						if (__indexg < 106.0f)
						{
							QCPP_RETURNG (g::DW_HELL_ + 105);
							return;
						}
						if (__indexg < 107.0f)
						{
							QCPP_RETURNG (g::DW_HELL_ + 106);
							return;
						}
					}
					if (__indexg < 108.0f)
					{
						QCPP_RETURNG (g::DW_HELL_ + 107);
						return;
					}
					if (__indexg < 109.0f)
					{
						QCPP_RETURNG (g::DW_HELL_ + 108);
						return;
					}
					if (__indexg < 110.0f)
					{
						QCPP_RETURNG (g::DW_HELL_ + 109);
						return;
					}
				}
				if (__indexg < 113.0f)
				{
					if (__indexg < 111.0f)
					{
						QCPP_RETURNG (g::DW_HELL_ + 110);
						return;
					}
					if (__indexg < 112.0f)
					{
						QCPP_RETURNG (g::DW_HELL_ + 111);
						return;
					}
				}
				if (__indexg < 113.0f)
				{
					QCPP_RETURNG (g::DW_HELL_ + 112);
					return;
				}
				if (__indexg < 114.0f)
				{
					QCPP_RETURNG (g::DW_HELL_ + 113);
					return;
				}
				if (__indexg < 115.0f)
				{
					QCPP_RETURNG (g::DW_HELL_ + 114);
					return;
				}
			}
			if (__indexg < 135.0f)
			{
				if (__indexg < 125.0f)
				{
					if (__indexg < 120.0f)
					{
						if (__indexg < 116.0f)
						{
							QCPP_RETURNG (g::DW_HELL_ + 115);
							return;
						}
						if (__indexg < 117.0f)
						{
							QCPP_RETURNG (g::DW_HELL_ + 116);
							return;
						}
						if (__indexg < 118.0f)
						{
							QCPP_RETURNG (g::DW_HELL_ + 117);
							return;
						}
						if (__indexg < 119.0f)
						{
							QCPP_RETURNG (g::DW_HELL_ + 118);
							return;
						}
					}
					if (__indexg < 122.0f)
					{
						if (__indexg < 120.0f)
						{
							QCPP_RETURNG (g::DW_HELL_ + 119);
							return;
						}
						if (__indexg < 121.0f)
						{
							QCPP_RETURNG (g::DW_HELL_ + 120);
							return;
						}
					}
					if (__indexg < 122.0f)
					{
						QCPP_RETURNG (g::DW_HELL_ + 121);
						return;
					}
					if (__indexg < 123.0f)
					{
						QCPP_RETURNG (g::DW_HELL_ + 122);
						return;
					}
					if (__indexg < 124.0f)
					{
						QCPP_RETURNG (g::DW_HELL_ + 123);
						return;
					}
				}
				if (__indexg < 130.0f)
				{
					if (__indexg < 127.0f)
					{
						if (__indexg < 125.0f)
						{
							QCPP_RETURNG (g::DW_HELL_ + 124);
							return;
						}
						if (__indexg < 126.0f)
						{
							QCPP_RETURNG (g::DW_HELL_ + 125);
							return;
						}
					}
					if (__indexg < 127.0f)
					{
						QCPP_RETURNG (g::DW_HELL_ + 126);
						return;
					}
					if (__indexg < 128.0f)
					{
						QCPP_RETURNG (g::DW_HELL_ + 127);
						return;
					}
					if (__indexg < 129.0f)
					{
						QCPP_RETURNG (g::DW_HELL_ + 128);
						return;
					}
				}
				if (__indexg < 132.0f)
				{
					if (__indexg < 130.0f)
					{
						QCPP_RETURNG (g::DW_HELL_ + 129);
						return;
					}
					if (__indexg < 131.0f)
					{
						QCPP_RETURNG (g::DW_HELL_ + 130);
						return;
					}
				}
				if (__indexg < 132.0f)
				{
					QCPP_RETURNG (g::DW_HELL_ + 131);
					return;
				}
				if (__indexg < 133.0f)
				{
					QCPP_RETURNG (g::DW_HELL_ + 132);
					return;
				}
				if (__indexg < 134.0f)
				{
					QCPP_RETURNG (g::DW_HELL_ + 133);
					return;
				}
			}
			if (__indexg < 145.0f)
			{
				if (__indexg < 140.0f)
				{
					if (__indexg < 137.0f)
					{
						if (__indexg < 135.0f)
						{
							QCPP_RETURNG (g::DW_HELL_ + 134);
							return;
						}
						if (__indexg < 136.0f)
						{
							QCPP_RETURNG (g::DW_HELL_ + 135);
							return;
						}
					}
					if (__indexg < 137.0f)
					{
						QCPP_RETURNG (g::DW_HELL_ + 136);
						return;
					}
					if (__indexg < 138.0f)
					{
						QCPP_RETURNG (g::DW_HELL_ + 137);
						return;
					}
					if (__indexg < 139.0f)
					{
						QCPP_RETURNG (g::DW_HELL_ + 138);
						return;
					}
				}
				if (__indexg < 142.0f)
				{
					if (__indexg < 140.0f)
					{
						QCPP_RETURNG (g::DW_HELL_ + 139);
						return;
					}
					if (__indexg < 141.0f)
					{
						QCPP_RETURNG (g::DW_HELL_ + 140);
						return;
					}
				}
				if (__indexg < 142.0f)
				{
					QCPP_RETURNG (g::DW_HELL_ + 141);
					return;
				}
				if (__indexg < 143.0f)
				{
					QCPP_RETURNG (g::DW_HELL_ + 142);
					return;
				}
				if (__indexg < 144.0f)
				{
					QCPP_RETURNG (g::DW_HELL_ + 143);
					return;
				}
			}
			if (__indexg < 150.0f)
			{
				if (__indexg < 147.0f)
				{
					if (__indexg < 145.0f)
					{
						QCPP_RETURNG (g::DW_HELL_ + 144);
						return;
					}
					if (__indexg < 146.0f)
					{
						QCPP_RETURNG (g::DW_HELL_ + 145);
						return;
					}
				}
				if (__indexg < 147.0f)
				{
					QCPP_RETURNG (g::DW_HELL_ + 146);
					return;
				}
				if (__indexg < 148.0f)
				{
					QCPP_RETURNG (g::DW_HELL_ + 147);
					return;
				}
				if (__indexg < 149.0f)
				{
					QCPP_RETURNG (g::DW_HELL_ + 148);
					return;
				}
			}
			if (__indexg < 152.0f)
			{
				if (__indexg < 150.0f)
				{
					QCPP_RETURNG (g::DW_HELL_ + 149);
					return;
				}
				if (__indexg < 151.0f)
				{
					QCPP_RETURNG (g::DW_HELL_ + 150);
					return;
				}
			}
			if (__indexg < 152.0f)
			{
				QCPP_RETURNG (g::DW_HELL_ + 151);
				return;
			}
			if (__indexg < 153.0f)
			{
				QCPP_RETURNG (g::DW_HELL_ + 152);
				return;
			}
			if (__indexg < 154.0f)
			{
				QCPP_RETURNG (g::DW_HELL_ + 153);
				return;
			}
		}
		if (__indexg < 232.0f)
		{
			if (__indexg < 193.0f)
			{
				if (__indexg < 174.0f)
				{
					if (__indexg < 164.0f)
					{
						if (__indexg < 159.0f)
						{
							if (__indexg < 155.0f)
							{
								QCPP_RETURNG (g::DW_HELL_ + 154);
								return;
							}
							if (__indexg < 156.0f)
							{
								QCPP_RETURNG (g::DW_HELL_ + 155);
								return;
							}
							if (__indexg < 157.0f)
							{
								QCPP_RETURNG (g::DW_HELL_ + 156);
								return;
							}
							if (__indexg < 158.0f)
							{
								QCPP_RETURNG (g::DW_HELL_ + 157);
								return;
							}
						}
						if (__indexg < 161.0f)
						{
							if (__indexg < 159.0f)
							{
								QCPP_RETURNG (g::DW_HELL_ + 158);
								return;
							}
							if (__indexg < 160.0f)
							{
								QCPP_RETURNG (g::DW_HELL_ + 159);
								return;
							}
						}
						if (__indexg < 161.0f)
						{
							QCPP_RETURNG (g::DW_HELL_ + 160);
							return;
						}
						if (__indexg < 162.0f)
						{
							QCPP_RETURNG (g::DW_HELL_ + 161);
							return;
						}
						if (__indexg < 163.0f)
						{
							QCPP_RETURNG (g::DW_HELL_ + 162);
							return;
						}
					}
					if (__indexg < 169.0f)
					{
						if (__indexg < 166.0f)
						{
							if (__indexg < 164.0f)
							{
								QCPP_RETURNG (g::DW_HELL_ + 163);
								return;
							}
							if (__indexg < 165.0f)
							{
								QCPP_RETURNG (g::DW_HELL_ + 164);
								return;
							}
						}
						if (__indexg < 166.0f)
						{
							QCPP_RETURNG (g::DW_HELL_ + 165);
							return;
						}
						if (__indexg < 167.0f)
						{
							QCPP_RETURNG (g::DW_HELL_ + 166);
							return;
						}
						if (__indexg < 168.0f)
						{
							QCPP_RETURNG (g::DW_HELL_ + 167);
							return;
						}
					}
					if (__indexg < 171.0f)
					{
						if (__indexg < 169.0f)
						{
							QCPP_RETURNG (g::DW_HELL_ + 168);
							return;
						}
						if (__indexg < 170.0f)
						{
							QCPP_RETURNG (g::DW_HELL_ + 169);
							return;
						}
					}
					if (__indexg < 171.0f)
					{
						QCPP_RETURNG (g::DW_HELL_ + 170);
						return;
					}
					if (__indexg < 172.0f)
					{
						QCPP_RETURNG (g::DW_HELL_ + 171);
						return;
					}
					if (__indexg < 173.0f)
					{
						QCPP_RETURNG (g::DW_HELL_ + 172);
						return;
					}
				}
				if (__indexg < 183.0f)
				{
					if (__indexg < 178.0f)
					{
						if (__indexg < 174.0f)
						{
							QCPP_RETURNG (g::DW_HELL_ + 173);
							return;
						}
						if (__indexg < 175.0f)
						{
							QCPP_RETURNG (g::DW_HELL_ + 174);
							return;
						}
						if (__indexg < 176.0f)
						{
							QCPP_RETURNG (g::DW_HELL_ + 175);
							return;
						}
						if (__indexg < 177.0f)
						{
							QCPP_RETURNG (g::DW_HELL_ + 176);
							return;
						}
					}
					if (__indexg < 180.0f)
					{
						if (__indexg < 178.0f)
						{
							QCPP_RETURNG (g::DW_HELL_ + 177);
							return;
						}
						if (__indexg < 179.0f)
						{
							QCPP_RETURNG (g::DW_HELL_ + 178);
							return;
						}
					}
					if (__indexg < 180.0f)
					{
						QCPP_RETURNG (g::DW_HELL_ + 179);
						return;
					}
					if (__indexg < 181.0f)
					{
						QCPP_RETURNG (g::DW_HELL_ + 180);
						return;
					}
					if (__indexg < 182.0f)
					{
						QCPP_RETURNG (g::DW_HELL_ + 181);
						return;
					}
				}
				if (__indexg < 188.0f)
				{
					if (__indexg < 185.0f)
					{
						if (__indexg < 183.0f)
						{
							QCPP_RETURNG (g::DW_HELL_ + 182);
							return;
						}
						if (__indexg < 184.0f)
						{
							QCPP_RETURNG (g::DW_HELL_ + 183);
							return;
						}
					}
					if (__indexg < 185.0f)
					{
						QCPP_RETURNG (g::DW_HELL_ + 184);
						return;
					}
					if (__indexg < 186.0f)
					{
						QCPP_RETURNG (g::DW_HELL_ + 185);
						return;
					}
					if (__indexg < 187.0f)
					{
						QCPP_RETURNG (g::DW_HELL_ + 186);
						return;
					}
				}
				if (__indexg < 190.0f)
				{
					if (__indexg < 188.0f)
					{
						QCPP_RETURNG (g::DW_HELL_ + 187);
						return;
					}
					if (__indexg < 189.0f)
					{
						QCPP_RETURNG (g::DW_HELL_ + 188);
						return;
					}
				}
				if (__indexg < 190.0f)
				{
					QCPP_RETURNG (g::DW_HELL_ + 189);
					return;
				}
				if (__indexg < 191.0f)
				{
					QCPP_RETURNG (g::DW_HELL_ + 190);
					return;
				}
				if (__indexg < 192.0f)
				{
					QCPP_RETURNG (g::DW_HELL_ + 191);
					return;
				}
			}
			if (__indexg < 212.0f)
			{
				if (__indexg < 202.0f)
				{
					if (__indexg < 197.0f)
					{
						if (__indexg < 193.0f)
						{
							QCPP_RETURNG (g::DW_HELL_ + 192);
							return;
						}
						if (__indexg < 194.0f)
						{
							QCPP_RETURNG (g::DW_HELL_ + 193);
							return;
						}
						if (__indexg < 195.0f)
						{
							QCPP_RETURNG (g::DW_HELL_ + 194);
							return;
						}
						if (__indexg < 196.0f)
						{
							QCPP_RETURNG (g::DW_HELL_ + 195);
							return;
						}
					}
					if (__indexg < 199.0f)
					{
						if (__indexg < 197.0f)
						{
							QCPP_RETURNG (g::DW_HELL_ + 196);
							return;
						}
						if (__indexg < 198.0f)
						{
							QCPP_RETURNG (g::DW_HELL_ + 197);
							return;
						}
					}
					if (__indexg < 199.0f)
					{
						QCPP_RETURNG (g::DW_HELL_ + 198);
						return;
					}
					if (__indexg < 200.0f)
					{
						QCPP_RETURNG (g::DW_HELL_ + 199);
						return;
					}
					if (__indexg < 201.0f)
					{
						QCPP_RETURNG (g::DW_HELL_ + 200);
						return;
					}
				}
				if (__indexg < 207.0f)
				{
					if (__indexg < 204.0f)
					{
						if (__indexg < 202.0f)
						{
							QCPP_RETURNG (g::DW_HELL_ + 201);
							return;
						}
						if (__indexg < 203.0f)
						{
							QCPP_RETURNG (g::DW_HELL_ + 202);
							return;
						}
					}
					if (__indexg < 204.0f)
					{
						QCPP_RETURNG (g::DW_HELL_ + 203);
						return;
					}
					if (__indexg < 205.0f)
					{
						QCPP_RETURNG (g::DW_HELL_ + 204);
						return;
					}
					if (__indexg < 206.0f)
					{
						QCPP_RETURNG (g::DW_HELL_ + 205);
						return;
					}
				}
				if (__indexg < 209.0f)
				{
					if (__indexg < 207.0f)
					{
						QCPP_RETURNG (g::DW_HELL_ + 206);
						return;
					}
					if (__indexg < 208.0f)
					{
						QCPP_RETURNG (g::DW_HELL_ + 207);
						return;
					}
				}
				if (__indexg < 209.0f)
				{
					QCPP_RETURNG (g::DW_HELL_ + 208);
					return;
				}
				if (__indexg < 210.0f)
				{
					QCPP_RETURNG (g::DW_HELL_ + 209);
					return;
				}
				if (__indexg < 211.0f)
				{
					QCPP_RETURNG (g::DW_HELL_ + 210);
					return;
				}
			}
			if (__indexg < 222.0f)
			{
				if (__indexg < 217.0f)
				{
					if (__indexg < 214.0f)
					{
						if (__indexg < 212.0f)
						{
							QCPP_RETURNG (g::DW_HELL_ + 211);
							return;
						}
						if (__indexg < 213.0f)
						{
							QCPP_RETURNG (g::DW_HELL_ + 212);
							return;
						}
					}
					if (__indexg < 214.0f)
					{
						QCPP_RETURNG (g::DW_HELL_ + 213);
						return;
					}
					if (__indexg < 215.0f)
					{
						QCPP_RETURNG (g::DW_HELL_ + 214);
						return;
					}
					if (__indexg < 216.0f)
					{
						QCPP_RETURNG (g::DW_HELL_ + 215);
						return;
					}
				}
				if (__indexg < 219.0f)
				{
					if (__indexg < 217.0f)
					{
						QCPP_RETURNG (g::DW_HELL_ + 216);
						return;
					}
					if (__indexg < 218.0f)
					{
						QCPP_RETURNG (g::DW_HELL_ + 217);
						return;
					}
				}
				if (__indexg < 219.0f)
				{
					QCPP_RETURNG (g::DW_HELL_ + 218);
					return;
				}
				if (__indexg < 220.0f)
				{
					QCPP_RETURNG (g::DW_HELL_ + 219);
					return;
				}
				if (__indexg < 221.0f)
				{
					QCPP_RETURNG (g::DW_HELL_ + 220);
					return;
				}
			}
			if (__indexg < 227.0f)
			{
				if (__indexg < 224.0f)
				{
					if (__indexg < 222.0f)
					{
						QCPP_RETURNG (g::DW_HELL_ + 221);
						return;
					}
					if (__indexg < 223.0f)
					{
						QCPP_RETURNG (g::DW_HELL_ + 222);
						return;
					}
				}
				if (__indexg < 224.0f)
				{
					QCPP_RETURNG (g::DW_HELL_ + 223);
					return;
				}
				if (__indexg < 225.0f)
				{
					QCPP_RETURNG (g::DW_HELL_ + 224);
					return;
				}
				if (__indexg < 226.0f)
				{
					QCPP_RETURNG (g::DW_HELL_ + 225);
					return;
				}
			}
			if (__indexg < 229.0f)
			{
				if (__indexg < 227.0f)
				{
					QCPP_RETURNG (g::DW_HELL_ + 226);
					return;
				}
				if (__indexg < 228.0f)
				{
					QCPP_RETURNG (g::DW_HELL_ + 227);
					return;
				}
			}
			if (__indexg < 229.0f)
			{
				QCPP_RETURNG (g::DW_HELL_ + 228);
				return;
			}
			if (__indexg < 230.0f)
			{
				QCPP_RETURNG (g::DW_HELL_ + 229);
				return;
			}
			if (__indexg < 231.0f)
			{
				QCPP_RETURNG (g::DW_HELL_ + 230);
				return;
			}
		}
		if (__indexg < 270.0f)
		{
			if (__indexg < 251.0f)
			{
				if (__indexg < 241.0f)
				{
					if (__indexg < 236.0f)
					{
						if (__indexg < 232.0f)
						{
							QCPP_RETURNG (g::DW_HELL_ + 231);
							return;
						}
						if (__indexg < 233.0f)
						{
							QCPP_RETURNG (g::DW_HELL_ + 232);
							return;
						}
						if (__indexg < 234.0f)
						{
							QCPP_RETURNG (g::DW_HELL_ + 233);
							return;
						}
						if (__indexg < 235.0f)
						{
							QCPP_RETURNG (g::DW_HELL_ + 234);
							return;
						}
					}
					if (__indexg < 238.0f)
					{
						if (__indexg < 236.0f)
						{
							QCPP_RETURNG (g::DW_HELL_ + 235);
							return;
						}
						if (__indexg < 237.0f)
						{
							QCPP_RETURNG (g::DW_HELL_ + 236);
							return;
						}
					}
					if (__indexg < 238.0f)
					{
						QCPP_RETURNG (g::DW_HELL_ + 237);
						return;
					}
					if (__indexg < 239.0f)
					{
						QCPP_RETURNG (g::DW_HELL_ + 238);
						return;
					}
					if (__indexg < 240.0f)
					{
						QCPP_RETURNG (g::DW_HELL_ + 239);
						return;
					}
				}
				if (__indexg < 246.0f)
				{
					if (__indexg < 243.0f)
					{
						if (__indexg < 241.0f)
						{
							QCPP_RETURNG (g::DW_HELL_ + 240);
							return;
						}
						if (__indexg < 242.0f)
						{
							QCPP_RETURNG (g::DW_HELL_ + 241);
							return;
						}
					}
					if (__indexg < 243.0f)
					{
						QCPP_RETURNG (g::DW_HELL_ + 242);
						return;
					}
					if (__indexg < 244.0f)
					{
						QCPP_RETURNG (g::DW_HELL_ + 243);
						return;
					}
					if (__indexg < 245.0f)
					{
						QCPP_RETURNG (g::DW_HELL_ + 244);
						return;
					}
				}
				if (__indexg < 248.0f)
				{
					if (__indexg < 246.0f)
					{
						QCPP_RETURNG (g::DW_HELL_ + 245);
						return;
					}
					if (__indexg < 247.0f)
					{
						QCPP_RETURNG (g::DW_HELL_ + 246);
						return;
					}
				}
				if (__indexg < 248.0f)
				{
					QCPP_RETURNG (g::DW_HELL_ + 247);
					return;
				}
				if (__indexg < 249.0f)
				{
					QCPP_RETURNG (g::DW_HELL_ + 248);
					return;
				}
				if (__indexg < 250.0f)
				{
					QCPP_RETURNG (g::DW_HELL_ + 249);
					return;
				}
			}
			if (__indexg < 260.0f)
			{
				if (__indexg < 255.0f)
				{
					if (__indexg < 251.0f)
					{
						QCPP_RETURNG (g::DW_HELL_ + 250);
						return;
					}
					if (__indexg < 252.0f)
					{
						QCPP_RETURNG (g::DW_HELL_ + 251);
						return;
					}
					if (__indexg < 253.0f)
					{
						QCPP_RETURNG (g::DW_HELL_ + 252);
						return;
					}
					if (__indexg < 254.0f)
					{
						QCPP_RETURNG (g::DW_HELL_ + 253);
						return;
					}
				}
				if (__indexg < 257.0f)
				{
					if (__indexg < 255.0f)
					{
						QCPP_RETURNG (g::DW_HELL_ + 254);
						return;
					}
					if (__indexg < 256.0f)
					{
						QCPP_RETURNG (g::DW_HELL_ + 255);
						return;
					}
				}
				if (__indexg < 257.0f)
				{
					QCPP_RETURNG (g::DW_HELL_ + 256);
					return;
				}
				if (__indexg < 258.0f)
				{
					QCPP_RETURNG (g::DW_HELL_ + 257);
					return;
				}
				if (__indexg < 259.0f)
				{
					QCPP_RETURNG (g::DW_HELL_ + 258);
					return;
				}
			}
			if (__indexg < 265.0f)
			{
				if (__indexg < 262.0f)
				{
					if (__indexg < 260.0f)
					{
						QCPP_RETURNG (g::DW_HELL_ + 259);
						return;
					}
					if (__indexg < 261.0f)
					{
						QCPP_RETURNG (g::DW_HELL_ + 260);
						return;
					}
				}
				if (__indexg < 262.0f)
				{
					QCPP_RETURNG (g::DW_HELL_ + 261);
					return;
				}
				if (__indexg < 263.0f)
				{
					QCPP_RETURNG (g::DW_HELL_ + 262);
					return;
				}
				if (__indexg < 264.0f)
				{
					QCPP_RETURNG (g::DW_HELL_ + 263);
					return;
				}
			}
			if (__indexg < 267.0f)
			{
				if (__indexg < 265.0f)
				{
					QCPP_RETURNG (g::DW_HELL_ + 264);
					return;
				}
				if (__indexg < 266.0f)
				{
					QCPP_RETURNG (g::DW_HELL_ + 265);
					return;
				}
			}
			if (__indexg < 267.0f)
			{
				QCPP_RETURNG (g::DW_HELL_ + 266);
				return;
			}
			if (__indexg < 268.0f)
			{
				QCPP_RETURNG (g::DW_HELL_ + 267);
				return;
			}
			if (__indexg < 269.0f)
			{
				QCPP_RETURNG (g::DW_HELL_ + 268);
				return;
			}
		}
		if (__indexg < 289.0f)
		{
			if (__indexg < 279.0f)
			{
				if (__indexg < 274.0f)
				{
					if (__indexg < 270.0f)
					{
						QCPP_RETURNG (g::DW_HELL_ + 269);
						return;
					}
					if (__indexg < 271.0f)
					{
						QCPP_RETURNG (g::DW_HELL_ + 270);
						return;
					}
					if (__indexg < 272.0f)
					{
						QCPP_RETURNG (g::DW_HELL_ + 271);
						return;
					}
					if (__indexg < 273.0f)
					{
						QCPP_RETURNG (g::DW_HELL_ + 272);
						return;
					}
				}
				if (__indexg < 276.0f)
				{
					if (__indexg < 274.0f)
					{
						QCPP_RETURNG (g::DW_HELL_ + 273);
						return;
					}
					if (__indexg < 275.0f)
					{
						QCPP_RETURNG (g::DW_HELL_ + 274);
						return;
					}
				}
				if (__indexg < 276.0f)
				{
					QCPP_RETURNG (g::DW_HELL_ + 275);
					return;
				}
				if (__indexg < 277.0f)
				{
					QCPP_RETURNG (g::DW_HELL_ + 276);
					return;
				}
				if (__indexg < 278.0f)
				{
					QCPP_RETURNG (g::DW_HELL_ + 277);
					return;
				}
			}
			if (__indexg < 284.0f)
			{
				if (__indexg < 281.0f)
				{
					if (__indexg < 279.0f)
					{
						QCPP_RETURNG (g::DW_HELL_ + 278);
						return;
					}
					if (__indexg < 280.0f)
					{
						QCPP_RETURNG (g::DW_HELL_ + 279);
						return;
					}
				}
				if (__indexg < 281.0f)
				{
					QCPP_RETURNG (g::DW_HELL_ + 280);
					return;
				}
				if (__indexg < 282.0f)
				{
					QCPP_RETURNG (g::DW_HELL_ + 281);
					return;
				}
				if (__indexg < 283.0f)
				{
					QCPP_RETURNG (g::DW_HELL_ + 282);
					return;
				}
			}
			if (__indexg < 286.0f)
			{
				if (__indexg < 284.0f)
				{
					QCPP_RETURNG (g::DW_HELL_ + 283);
					return;
				}
				if (__indexg < 285.0f)
				{
					QCPP_RETURNG (g::DW_HELL_ + 284);
					return;
				}
			}
			if (__indexg < 286.0f)
			{
				QCPP_RETURNG (g::DW_HELL_ + 285);
				return;
			}
			if (__indexg < 287.0f)
			{
				QCPP_RETURNG (g::DW_HELL_ + 286);
				return;
			}
			if (__indexg < 288.0f)
			{
				QCPP_RETURNG (g::DW_HELL_ + 287);
				return;
			}
		}
		if (__indexg < 299.0f)
		{
			if (__indexg < 294.0f)
			{
				if (__indexg < 291.0f)
				{
					if (__indexg < 289.0f)
					{
						QCPP_RETURNG (g::DW_HELL_ + 288);
						return;
					}
					if (__indexg < 290.0f)
					{
						QCPP_RETURNG (g::DW_HELL_ + 289);
						return;
					}
				}
				if (__indexg < 291.0f)
				{
					QCPP_RETURNG (g::DW_HELL_ + 290);
					return;
				}
				if (__indexg < 292.0f)
				{
					QCPP_RETURNG (g::DW_HELL_ + 291);
					return;
				}
				if (__indexg < 293.0f)
				{
					QCPP_RETURNG (g::DW_HELL_ + 292);
					return;
				}
			}
			if (__indexg < 296.0f)
			{
				if (__indexg < 294.0f)
				{
					QCPP_RETURNG (g::DW_HELL_ + 293);
					return;
				}
				if (__indexg < 295.0f)
				{
					QCPP_RETURNG (g::DW_HELL_ + 294);
					return;
				}
			}
			if (__indexg < 296.0f)
			{
				QCPP_RETURNG (g::DW_HELL_ + 295);
				return;
			}
			if (__indexg < 297.0f)
			{
				QCPP_RETURNG (g::DW_HELL_ + 296);
				return;
			}
			if (__indexg < 298.0f)
			{
				QCPP_RETURNG (g::DW_HELL_ + 297);
				return;
			}
		}
		if (__indexg < 304.0f)
		{
			if (__indexg < 301.0f)
			{
				if (__indexg < 299.0f)
				{
					QCPP_RETURNG (g::DW_HELL_ + 298);
					return;
				}
				if (__indexg < 300.0f)
				{
					QCPP_RETURNG (g::DW_HELL_ + 299);
					return;
				}
			}
			if (__indexg < 301.0f)
			{
				QCPP_RETURNG (g::DW_HELL_ + 300);
				return;
			}
			if (__indexg < 302.0f)
			{
				QCPP_RETURNG (g::DW_HELL_ + 301);
				return;
			}
			if (__indexg < 303.0f)
			{
				QCPP_RETURNG (g::DW_HELL_ + 302);
				return;
			}
		}
		if (__indexg < 306.0f)
		{
			if (__indexg < 304.0f)
			{
				QCPP_RETURNG (g::DW_HELL_ + 303);
				return;
			}
			if (__indexg < 305.0f)
			{
				QCPP_RETURNG (g::DW_HELL_ + 304);
				return;
			}
		}
		if (__indexg < 306.0f)
		{
			QCPP_RETURNG (g::DW_HELL_ + 305);
			return;
		}
		if (__indexg < 307.0f)
		{
			QCPP_RETURNG (g::DW_HELL_ + 306);
			return;
		}
		if (__indexg < 308.0f)
		{
			QCPP_RETURNG (g::DW_HELL_ + 307);
			return;
		}
	}
	bi::error (bi::sprintf (qstr::bounds_check_failed_0_g_g, __indexg, 308.0f));
	QCPP_RETURNG (g::DW_HELL_ + 307);
	return;
}


// dwell/dw_bosses.qc:17
float dw_d1_missile (Ent self, float offSide, float isDash)
{
	QCPP_VM ();
	const FnFrame frame (fnum::dw_d1_missile);
	float d, spread, ternary, delay, ternary_77511, ternary_77512, dmg, ternary_77514, ternary_77515;
	int m;
	glm::vec3 org, dir, v0;
	// if(!self.enemy) { return FALSE; }
	if (!self->enemy)
	{
		return 0.0f;
	}
	// makevectors(self.angles);
	bi::makevectors (self->angles);
	// vector org = self.origin + v_forward * 16 + v_up * 12 + v_right * offSide + '0 0 72';
	v0 = self->origin + (G->v_forward * 16.0f);
	v0 = v0 + (G->v_up * 12.0f);
	org = (v0 + (G->v_right * offSide)) + glm::vec3 (0.0f, 0.0f, 72.0f);
	// vector dir = normalize(VR_AI_Origin(self.enemy) - org);
	dir = qbi::normalize (qc::VR_AI_Origin (self, self->enemy) - org);
	// float d = vlen(self.enemy.origin - self.origin);
	d = qbi::vlen (E (self->enemy)->origin - self->origin);
	// float spread = isDash ? 0.4 : 0.1;
	if (isDash != 0.0f)
	{
		ternary = 0.400000006f;
	}
	else
	{
		ternary = 0.100000001f;
	}
	spread = ternary;
	// float delay = 0.5;
	delay = 0.5f;
	// if(d <= 720) { spread = spread * 0.5; delay = d > 320 ? 0.25 : 0.01; }
	if (d <= 720.0f)
	{
		spread = spread * 0.5f;
		if (d > 320.0f)
		{
			ternary_77511 = 0.25f;
		}
		else
		{
			ternary_77511 = 0.00999999978f;
		}
		delay = ternary_77511;
	}
	// if(d <= 320) { spread = 0; }
	if (d <= 320.0f)
	{
		spread = 0.0f;
	}
	// if(!offSide) { dir = dir + v_up * 0.3; }
	if (!QI (offSide))
	{
		dir = dir + (G->v_up * 0.300000012f);
		// else { dir = dir + v_right * (offSide > 0 ? spread : -spread); }
	}
	else
	{
		if (offSide > 0.0f)
		{
			ternary_77512 = spread;
		}
		else
		{
			ternary_77512 = 0.0f - spread;
		}
		dir = dir + (G->v_right * ternary_77512);
		// float dmg = (skill >= 2 || coop) ? 55 : (skill == 1 ? 35 : 25);
	}
	if ((G->skill >= 2.0f) || G->coop)
	{
		ternary_77514 = 55.0f;
	}
	else
	{
		if (G->skill == 1.0f)
		{
			ternary_77515 = 35.0f;
		}
		else
		{
			ternary_77515 = 25.0f;
		}
		ternary_77514 = ternary_77515;
	}
	dmg = ternary_77514;
	// entity m = DW_Missile(org, normalize(dir) * 750, "progs/proj_d1boss.mdl", 0, dmg, 5);
	v0 = qbi::normalize (dir) * 750.0f;
	m = qc::DW_Missile (self, org, v0, qstr::progs_proj_d1boss_mdl, 0.0f, dmg, 5.0f).ofs ();
	// m.avelocity = '300 300 300';
	Ent (m).set (&qfields::avelocity, glm::vec3 (300.0f, 300.0f, 300.0f));
	// m.lip = 750;
	Ent (m).set (&qfields::lip, 750.0f);
	// m.pain_finished = time + 1.25;
	Ent (m).set (&qfields::pain_finished, G->time + 1.25f);
	// m.think = DW_MissileHome;
	Ent (m).set (&qfields::think, G->DW_MissileHome);
	// m.nextthink = time + delay;
	Ent (m).set (&qfields::nextthink, G->time + delay);
	// sound(self, CHAN_WEAPON, "d1boss/proj.wav", 1, ATTN_NORM);
	qc::sound (self, G->TRUE_, qstr::d1boss_proj_wav, 1.0f, G->TRUE_);
	// return TRUE;
	return G->TRUE_;
}

// dwell/dw_bosses.qc:42
void dw_d1_strafe (Ent self, float dist, float toLeft)
{
	QCPP_VM ();
	const FnFrame frame (fnum::dw_d1_strafe);
	float ofs, ternary;
	int t0;
	// self.ideal_yaw = vectoyaw(self.enemy.origin - self.origin);
	self.set (&qfields::ideal_yaw, bi::vectoyaw (E (self->enemy)->origin - self->origin));
	// ChangeYaw();
	bi::ChangeYaw ();
	// float ofs = toLeft ? 90 : -90;
	if (toLeft != 0.0f)
	{
		ternary = 90.0f;
	}
	else
	{
		ternary = -90.0f;
	}
	ofs = ternary;
	// if(!walkmove(self.ideal_yaw + ofs, dist)) { walkmove(self.ideal_yaw - ofs, dist); }
	t0 = QI (bi::walkmove (self->ideal_yaw + ofs, dist));
	if (!t0)
	{
		bi::walkmove (self->ideal_yaw - ofs, dist);
	}
	// };
}

// dwell/dw_bosses.qc:50
void dw_d1_run ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::dw_d1_run);
	// if(!self.takedamage) { self.takedamage = DAMAGE_AIM; }
	if (!QI (E (G->self)->takedamage))
	{
		game::self ().set (&qfields::takedamage, G->VR_ATT_DAGGER_);
	}
	// DW_Seq(0, 7, DW_AI_RUN, 24, __NULL__, __NULL__);
	qc::DW_Seq (0.0f, 7.0f, G->QVR_HS_LEFT_SHOULDER_HOLSTER_, 24.0f, game::Fn (QI (0.0f)), game::Fn (QI (0.0f)));
	// };
}

// dwell/dw_bosses.qc:56
void dw_d1_bigev (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::dw_d1_bigev);
	// if(self.frame == 41) { sound(self, CHAN_VOICE, "d1boss/atk.wav", 1, ATTN_NORM); self.cnt = TRUE; }
	if (self->frame == 41.0f)
	{
		qc::sound (self, G->VR_ATT_DAGGER_, qstr::d1boss_atk_wav, 1.0f, G->TRUE_);
		self.set (&qfields::cnt, G->TRUE_);
		// };
		return;
	}
	// else if(self.frame == 58) { dw_d1_missile(-16, TRUE); }
	if (self->frame == 58.0f)
	{
		qc::dw_d1_missile (self, -16.0f, G->TRUE_);
		// };
		return;
	}
	// else if(self.frame == 59) { dw_d1_missile(0, FALSE); }
	if (self->frame == 59.0f)
	{
		qc::dw_d1_missile (self, 0.0f, G->cVR_OffHand);
		// };
		return;
	}
	// else if(self.frame == 60) { dw_d1_missile(16, TRUE); self.attack_finished = time + 1.5; }
	if (self->frame == 60.0f)
	{
		qc::dw_d1_missile (self, 16.0f, G->TRUE_);
		self.set (&qfields::attack_finished, G->time + 1.5f);
	}
	// };
}

// dwell/dw_bosses.qc:64
void dw_d1_sideev (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::dw_d1_sideev);
	float left, k, ternary, dash, step, ternary_77504, ternary_77505, ternary_77506, ternary_77507, ternary_77508,
	    ternary_77509, ternary_77510, ternary_77511, t0;
	// float left = self.dw_dist; // (1: to its left)
	left = self->dw_dist;
	// float k = self.frame - (left ? 32 : 23);
	t0 = self->frame;
	if (left != 0.0f)
	{
		ternary = 32.0f;
	}
	else
	{
		ternary = 23.0f;
	}
	k = t0 - ternary;
	// if(k == 0) { sound(self, CHAN_VOICE, "d1boss/atk.wav", 1, ATTN_NORM); self.lip = self.lip - 1; return; }
	if (k == 0.0f)
	{
		qc::sound (self, G->VR_ATT_DAGGER_, qstr::d1boss_atk_wav, 1.0f, G->TRUE_);
		self.set (&qfields::lip, self->lip - 1.0f);
		return;
	}
	// float dash = self.state & 16;
	dash = (float)((int)self->state & (int)16.0f);
	// float step = dash ? (k == 1 ? 64 : k == 2 ? 50 : k == 3 ? 48 : k == 4 ? 32 : k == 8 ? 2 : 8) : (k < 4 ? 26 - k * 2 : 16);
	if (dash != 0.0f)
	{
		if (k == 1.0f)
		{
			ternary_77504 = 64.0f;
		}
		else
		{
			if (k == 2.0f)
			{
				ternary_77505 = 50.0f;
			}
			else
			{
				if (k == 3.0f)
				{
					ternary_77506 = 48.0f;
				}
				else
				{
					if (k == 4.0f)
					{
						ternary_77507 = 32.0f;
					}
					else
					{
						if (k == 8.0f)
						{
							ternary_77508 = 2.0f;
						}
						else
						{
							ternary_77508 = 8.0f;
						}
						ternary_77507 = ternary_77508;
					}
					ternary_77506 = ternary_77507;
				}
				ternary_77505 = ternary_77506;
			}
			ternary_77504 = ternary_77505;
		}
		ternary_77509 = ternary_77504;
	}
	else
	{
		if (k < 4.0f)
		{
			ternary_77510 = 26.0f - (k * 2.0f);
		}
		else
		{
			ternary_77510 = 16.0f;
		}
		ternary_77509 = ternary_77510;
	}
	step = ternary_77509;
	// if(self.enemy) { dw_d1_strafe(step, left); }
	if (self->enemy)
	{
		qc::dw_d1_strafe (self, step, left);
	}
	// if(k == 5) { dw_d1_missile(left ? -64 : 64, dash); if(!dash) { self.attack_finished = time + 2; } }
	if (k == 5.0f)
	{
		if (left != 0.0f)
		{
			ternary_77511 = -64.0f;
		}
		else
		{
			ternary_77511 = 64.0f;
		}
		qc::dw_d1_missile (self, ternary_77511, dash);
		if (!QI (dash))
		{
			self.set (&qfields::attack_finished, G->time + 2.0f);
		}
		// };
	}
}

// dwell/dw_bosses.qc:75
void dw_d1_sidenext ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::dw_d1_sidenext);
	float t0;
	int t1;
	// if(self.lip > 0 && self.enemy && self.enemy.health > 0) { dw_d1_side(); return; }
	t1 = E (G->self)->enemy.ofs ();
	t0 = (E (G->self)->lip > 0.0f) && QF (t1);
	if (QI (t0))
	{
		t1 = QI (E (E (G->self)->enemy)->health > 0.0f);
	}
	if (t0 && QF (t1))
	{
		qc::dw_d1_side ();
		return;
	}
	// self.state = self.state - (self.state & 16);
	t0 = E (G->self)->state - (float)((int)E (G->self)->state & (int)16.0f);
	game::self ().set (&qfields::state, t0);
	// self.th_run();
	QCALLD (E (G->self)->th_run);
	// };
}

// dwell/dw_bosses.qc:81
void dw_d1_side ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::dw_d1_side);
	float left;
	// float left = random() < 0.5;
	left = qbi::random () < 0.5f;
	// if(left) { DW_Seq(32, 40, DW_AI_NONE, 1, dw_d1_sideev, dw_d1_sidenext); }
	if (left != 0.0f)
	{
		qc::DW_Seq (32.0f, 40.0f, G->cVR_OffHand, 1.0f, G->dw_d1_sideev, G->dw_d1_sidenext);
		// };
		return;
	}
	// else { DW_Seq(23, 31, DW_AI_NONE, 0, dw_d1_sideev, dw_d1_sidenext); }
	qc::DW_Seq (23.0f, 31.0f, G->cVR_OffHand, 0.0f, G->dw_d1_sideev, G->dw_d1_sidenext);
	// };
}

// dwell/dw_bosses.qc:88
void dw_d1_attack ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::dw_d1_attack);
	float t0;
	// if(random() > 0.8 && !self.cnt)
	if (qbi::random () > 0.800000012f && !E (G->self)->cnt)
	{
		// DW_Seq(41, 64, DW_AI_FACE, 0, dw_d1_bigev, DW_Run);
		qc::DW_Seq (41.0f, 64.0f, G->AID_LAVA_NAILS_, 0.0f, G->dw_d1_bigev, G->DW_Run);
		// return;
		return;
	}
	// self.cnt = FALSE;
	game::self ().set (&qfields::cnt, 0.0f);
	// if(random() > 0.5) { self.lip = 3; self.state = self.state | 16; }
	t0 = qbi::random () > 0.5f;
	if (QI (t0))
	{
		game::self ().set (&qfields::lip, 3.0f);
		game::self ().set (&qfields::state, (float)((int)E (G->self)->state | (int)16.0f));
		// else { self.lip = 2; self.state = self.state - (self.state & 16); }
	}
	else
	{
		game::self ().set (&qfields::lip, 2.0f);
		t0 = E (G->self)->state - (float)((int)E (G->self)->state & (int)16.0f);
		game::self ().set (&qfields::state, t0);
		// dw_d1_side();
	}
	qc::dw_d1_side ();
	// };
}

// dwell/dw_bosses.qc:101
float dw_d1_check (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::dw_d1_check);
	// if(time > self.attack_finished && enemy_vis)
	if ((G->time > self->attack_finished) && G->enemy_vis)
	{
		// self.attack_state = AS_MISSILE;
		self.set (&qfields::attack_state, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// return TRUE;
		return G->TRUE_;
	}
	// return FALSE;
	return 0.0f;
}

// dwell/dw_bosses.qc:110
void dw_d1_channel ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::dw_d1_channel);
	// void() dw_d1_channel = { self.takedamage = DAMAGE_NO; DW_Seq(65, 87, DW_AI_STAND, 0, __NULL__, __NULL__); };
	game::self ().set (&qfields::takedamage, 0.0f);
	qc::DW_Seq (65.0f, 87.0f, G->TRUE_, 0.0f, game::Fn (QI (0.0f)), game::Fn (QI (0.0f)));
}

// dwell/dw_bosses.qc:114
void dw_d1_wake ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::dw_d1_wake);
	int dest;
	// self.takedamage = DAMAGE_AIM;
	game::self ().set (&qfields::takedamage, G->VR_ATT_DAGGER_);
	// self.health = 1400;
	game::self ().set (&qfields::health, 1400.0f);
	// entity dest = find(world, targetname, self.cu_include);
	dest = bi::find (G->world, fld::targetname, E (G->self)->wad).ofs ();
	// if(dest)
	if (dest)
	{
		// setorigin(self, dest.origin);
		bi::setorigin (G->self, E (dest)->origin);
		// self.ideal_yaw = vectoyaw(dest.origin - self.origin);
		game::self ().set (&qfields::ideal_yaw, bi::vectoyaw (E (dest)->origin - E (G->self)->origin));
	}
	// self.dw_mon = DW_MON_D1BOSS;
	game::self ().set (&qfields::dw_mon, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// dw_d1_channel();
	qc::dw_d1_channel ();
	// };
}

// dwell/dw_bosses.qc:129
float dw_d1_survive ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::dw_d1_survive);
	float phase;
	int ternary;
	// float phase = self.state & 15;
	phase = (float)((int)E (G->self)->state & (int)15.0f);
	// if(!phase) { return FALSE; }
	if (!QI (phase))
	{
		return 0.0f;
	}
	// activator = self.enemy.classname == "player" ? self.enemy : activator;
	if (QCPP_SEQ (E (E (G->self)->enemy)->classname, qstr::player))
	{
		ternary = E (G->self)->enemy.ofs ();
	}
	else
	{
		ternary = G->activator.ofs ();
	}
	G->activator = Ent (ternary);
	// if(phase == 3) { DW_UseNamed(self.target); }
	if (phase == 3.0f)
	{
		qc::DW_UseNamed (Str (QI (E (G->self)->target.bits ())));
		// else if(phase == 2) { DW_UseNamed(self.cu_target2); }
	}
	else if (phase == 2.0f)
	{
		qc::DW_UseNamed (Str (QI (E (G->self)->cu_target2.bits ())));
		// else { DW_UseNamed(self.cu_target3); }
	}
	else
	{
		qc::DW_UseNamed (Str (QI (E (G->self)->cu_target3.bits ())));
		// dprint(sprintf("dwboss: d1boss phase %g over\n", phase));
	}
	bi::dprint (bi::sprintf (qstr::dwboss_d1boss_phase_g_over_nl, phase));
	// self.state = self.state - 1;
	game::self ().set (&qfields::state, E (G->self)->state - 1.0f);
	// self.health = 1;
	game::self ().set (&qfields::health, 1.0f);
	// self.takedamage = DAMAGE_NO;
	game::self ().set (&qfields::takedamage, 0.0f);
	// self.enemy = self.goalentity = world;
	game::self ().set (&qfields::goalentity, G->world);
	game::self ().set (&qfields::enemy, G->world);
	// sound(self, CHAN_VOICE, "d1boss/phasechange.wav", 1, ATTN_NONE);
	qc::sound (G->self, G->VR_ATT_DAGGER_, qstr::d1boss_phasechange_wav, 1.0f, G->cVR_OffHand);
	// DW_Seq(89, 123, DW_AI_NONE, 0, __NULL__, dw_d1_wake);
	qc::DW_Seq (89.0f, 123.0f, G->cVR_OffHand, 0.0f, game::Fn (QI (0.0f)), G->dw_d1_wake);
	// return TRUE;
	return G->TRUE_;
}

// dwell/dw_bosses.qc:147
void dw_d1_deathev (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::dw_d1_deathev);
	float i, t0;
	// if(self.frame != 112) { return; }
	if (self->frame != 112.0f)
	{
		return;
	}
	// for(i = 0; i < 6; i++)
	i = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(i < 6.0f))
			break;
		// ThrowGib("progs/gib1.mdl", -50 - random() * 50);
		t0 = qbi::random () * 50.0f;
		qc::ThrowGib (self, qstr::progs_gib1_mdl, -50.0f - t0);
		// ThrowGib("progs/gib3.mdl", -50 - random() * 50);
		t0 = qbi::random () * 50.0f;
		qc::ThrowGib (self, qstr::progs_gib3_mdl, -50.0f - t0);
		// }
		i = i + 1.0f;
	}
	// };
}

// dwell/dw_bosses.qc:157
void dw_d1_die ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::dw_d1_die);
	// dprint("dwboss: d1boss died\n");
	bi::dprint (qstr::dwboss_d1boss_died_nl);
	// self.solid = SOLID_NOT;
	game::self ().set (&qfields::solid, 0.0f);
	// sound(self, CHAN_VOICE, "d1boss/phasechange.wav", 1, ATTN_NONE);
	qc::sound (G->self, G->VR_ATT_DAGGER_, qstr::d1boss_phasechange_wav, 1.0f, G->cVR_OffHand);
	// DW_UseNamed(self.cu_target4);
	qc::DW_UseNamed (Str (QI (E (G->self)->cu_target4.bits ())));
	// DW_Seq(89, 123, DW_AI_NONE, 0, dw_d1_deathev, SUB_Remove);
	qc::DW_Seq (89.0f, 123.0f, G->cVR_OffHand, 0.0f, G->dw_d1_deathev, G->SUB_Remove);
	// };
}

// dwell/dw_bosses.qc:166
void dw_d1_pain (Ent self, Ent, float damage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::dw_d1_pain);
	float t1 = F (87952); // (read before written on a path: the VM's slot)
	float t0;
	// if(self.health <= 0 || random() * 70 + 20 > damage) { return; }
	t0 = self->health <= 0.0f;
	if (!QI (t0))
	{
		t1 = qbi::random () * 70.0f;
		t1 = (t1 + 20.0f) > damage;
	}
	if (t0 || t1)
	{
		return;
	}
	// if(random() > 0.5) { sound(self, CHAN_VOICE, "d1boss/pain1.wav", 1, ATTN_NORM); }
	t0 = qbi::random () > 0.5f;
	if (QI (t0))
	{
		qc::sound (self, G->VR_ATT_DAGGER_, qstr::d1boss_pain1_wav, 1.0f, G->TRUE_);
		// };
		return;
	}
	// else if(random() > 0.75) { sound(self, CHAN_VOICE, "d1boss/pain2.wav", 1, ATTN_NORM); }
	t0 = qbi::random () > 0.75f;
	if (QI (t0))
	{
		qc::sound (self, G->VR_ATT_DAGGER_, qstr::d1boss_pain2_wav, 1.0f, G->TRUE_);
	}
	// };
}

// dwell/dw_bosses.qc:172
void dw_d1_walk ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::dw_d1_walk);
	// void() dw_d1_walk = { DW_Seq(0, 22, DW_AI_WALK, 16, __NULL__, __NULL__); };
	qc::DW_Seq (0.0f, 22.0f, G->VR_ATT_DAGGER_, 16.0f, game::Fn (QI (0.0f)), game::Fn (QI (0.0f)));
}

/*dw:QUAKED monster_d1boss (1 0 0) (-32 -32 -96) (32 32 96)
Dwell's first boss, the Awoken: 1400 health, three phases.
target, target2, target3: fired as each phase ends
target4: fired at its death
include: where it wakes after a phase
*/
// dwell/dw_bosses.qc:181
void dw_monster_d1boss ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::dw_monster_d1boss);
	const Ent self = game::self ();
	float t0;
	// if(!DW_SpawnOk()) { return; }
	t0 = qc::DW_SpawnOk (self);
	if (!QI (t0))
	{
		return;
	}
	// if(deathmatch) { remove(self); return; }
	if (G->deathmatch != 0.0f)
	{
		bi::remove (G->self);
		return;
	}
	// precache_model("progs/mon_d1boss.mdl");
	bi::precache_model (qstr::progs_mon_d1boss_mdl);
	// precache_model("progs/proj_d1boss.mdl");
	bi::precache_model (qstr::progs_proj_d1boss_mdl);
	// precache_sound("d1boss/aggro.wav");
	bi::precache_sound (qstr::d1boss_aggro_wav);
	// precache_sound("d1boss/atk.wav");
	bi::precache_sound (qstr::d1boss_atk_wav);
	// precache_sound("d1boss/phasechange.wav");
	bi::precache_sound (qstr::d1boss_phasechange_wav);
	// precache_sound("d1boss/pain1.wav");
	bi::precache_sound (qstr::d1boss_pain1_wav);
	// precache_sound("d1boss/pain2.wav");
	bi::precache_sound (qstr::d1boss_pain2_wav);
	// precache_sound("d1boss/proj.wav");
	bi::precache_sound (qstr::d1boss_proj_wav);
	// self.classname = "monster_d1boss";
	self.set (&qfields::classname, qstr::monster_d1boss);
	// self.dw_mon = DW_MON_D1BOSS;
	self.set (&qfields::dw_mon, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// self.health = 1400;
	self.set (&qfields::health, 1400.0f);
	// self.state = 3; // (phases left; 16: a dash)
	self.set (&qfields::state, 3.0f);
	// self.yaw_speed = 30;
	self.set (&qfields::yaw_speed, 30.0f);
	// self.th_stand = dw_d1_channel;
	self.set (&qfields::th_stand, G->dw_d1_channel);
	// self.th_walk = dw_d1_walk;
	self.set (&qfields::th_walk, G->dw_d1_walk);
	// self.th_run = dw_d1_run;
	self.set (&qfields::th_run, G->dw_d1_run);
	// self.th_missile = dw_d1_attack;
	self.set (&qfields::th_missile, G->dw_d1_attack);
	// self.th_melee = dw_d1_run;
	self.set (&qfields::th_melee, G->dw_d1_run);
	// self.th_pain = dw_d1_pain;
	self.set (&qfields::th_pain, G->dw_d1_pain);
	// self.th_die = dw_d1_die;
	self.set (&qfields::th_die, G->dw_d1_die);
	// self.th_survive = dw_d1_survive;
	self.set (&qfields::th_survive, G->dw_d1_survive);
	// self.vr_th_checkattack = dw_d1_check;
	self.set (&qfields::vr_th_checkattack, G->dw_d1_check);
	// if(self.deathtype == "") { self.deathtype = " was put to sleep by The Awoken"; }
	if (QCPP_SEQ (self->deathtype, qstr::empty))
	{
		self.set (&qfields::deathtype, qstr::was_put_to_sleep_by_the);
	}
	// monster_add_to_counter();
	qc::monster_add_to_counter (self);
	// self.solid = SOLID_SLIDEBOX;
	self.set (&qfields::solid, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// self.movetype = MOVETYPE_STEP;
	self.set (&qfields::movetype, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// setmodel(self, "progs/mon_d1boss.mdl");
	bi::setmodel (G->self, qstr::progs_mon_d1boss_mdl);
	// setsize(self, '-32 -32 -96', '32 32 140'); // (P2b: up to its head, 125 up: shots at it hit the box)
	bi::setsize (G->self, glm::vec3 (-32.0f, -32.0f, -96.0f), glm::vec3 (32.0f, 32.0f, 140.0f));
	// DW_MonsterRow();
	qc::DW_MonsterRow ();
	// flymonster_start();
	qc::flymonster_start (self);
	// };
}

// dwell/dw_bosses.qc:243
void dw_d2_head (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::dw_d2_head);
	int t0;
	glm::vec3 d, v0;
	// if(!self.goalentity)
	if (!self->goalentity)
	{
		// self.velocity = '0 0 0';
		self.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
		// return;
		return;
	}
	// vector d = self.goalentity.origin - self.origin;
	d = E (self->goalentity)->origin - self->origin;
	// self.velocity = normalize(d) * self.speed;
	v0 = qbi::normalize (d) * self->speed;
	self.set (&qfields::velocity, v0);
	// self.attack_state = time + max(vlen(d) / max(self.speed, 1), 0.05); // (when it is there)
	t0 = QI (qbi::vlen (d));
	self.set (&qfields::attack_state, G->time + qbi::max_ (QF (t0) / qbi::max_ (self->speed, 1.0f), 0.0500000007f));
	// };
}

// dwell/dw_bosses.qc:256
void dw_d2_nextcorner (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::dw_d2_nextcorner);
	int ternary, t0;
	// self.goalentity = self.goalentity ? find(world, targetname, self.goalentity.target) : find(world, targetname, self.cu_include);
	if (self->goalentity)
	{
		t0 = QI (bi::find (G->world, fld::targetname, E (self->goalentity)->target).bits ());
		ternary = t0;
	}
	else
	{
		ternary = bi::find (G->world, fld::targetname, self->wad).ofs ();
	}
	self.set (&qfields::goalentity, Ent (ternary));
	// dw_d2_head();
	qc::dw_d2_head (self);
	// };
}

// dwell/dw_bosses.qc:264
void dw_d2_turn (Ent self, float want)
{
	QCPP_VM ();
	const FnFrame frame (fnum::dw_d2_turn);
	float d, y, t0;
	// float d = want - self.angles_x;
	d = want - self->angles.x;
	// d = d - 360 * floor((d + 180) / 360);
	t0 = 360.0f * qbi::floor ((d + 180.0f) / 360.0f);
	d = d - t0;
	// float y = -self.angles_y;
	y = 0.0f - self->angles.y;
	// y = y - 360 * floor((y + 180) / 360);
	t0 = 360.0f * qbi::floor ((y + 180.0f) / 360.0f);
	y = y - t0;
	// self.avelocity_x = d * 5;
	QSETF (self, fld::avelocity, 831238, d * 5.0f);
	// self.avelocity_y = y * 5;
	QSETF (self, fld::avelocity_y, 831241, y * 5.0f);
	// };
}

// dwell/dw_bosses.qc:276
Ent DW_SwarmShot (Ent self, glm::vec3 from, glm::vec3 spot, float dmg, float spd)
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_SwarmShot);
	int m, mk;
	// entity m = DW_Missile(from, '0 0 400', "progs/e2/hell_rocket.mdl", 0, dmg, 8);
	m = qc::DW_Missile (self, from, glm::vec3 (0.0f, 0.0f, 400.0f), qstr::progs_e2_hell_rocket_mdl, 0.0f, dmg, 8.0f).ofs ();
	// m.vr_foeshot = TRUE; // (an enemy's shot whatever fired it: a swing bats it back, vr_deflect)
	Ent (m).set (&qfields::vr_foeshot, G->TRUE_);
	// m.lip = spd;
	Ent (m).set (&qfields::lip, spd);
	// m.think = DW_MissileHome;
	Ent (m).set (&qfields::think, G->DW_MissileHome);
	// m.nextthink = time + 0.1;
	Ent (m).set (&qfields::nextthink, G->time + 0.100000001f);
	// entity mk = spawn();
	mk = bi::spawn ().ofs ();
	// mk.classname = "dw_hellmark";
	Ent (mk).set (&qfields::classname, qstr::dw_hellmark);
	// setmodel(mk, "progs/e2/marker.mdl");
	bi::setmodel (Ent (mk), qstr::progs_e2_marker_mdl);
	// setorigin(mk, spot);
	bi::setorigin (Ent (mk), spot);
	// mk.think = SUB_Remove;
	Ent (mk).set (&qfields::think, G->SUB_Remove);
	// mk.nextthink = time + 5;
	Ent (mk).set (&qfields::nextthink, G->time + 5.0f);
	// mk.health = 1;
	Ent (mk).set (&qfields::health, 1.0f);
	// m.enemy = mk;
	Ent (m).set (&qfields::enemy, Ent (mk));
	// m.pain_finished = time + 4;
	Ent (m).set (&qfields::pain_finished, G->time + 4.0f);
	// return m;
	return Ent (m);
}

// dwell/dw_bosses.qc:296
void dw_d2_swarm (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::dw_d2_swarm);
	float a, dmg, ternary_77514, ternary_77515, i, ternary_77520;
	int centre;
	glm::vec3 mid, ternary, ternary_77506, aim, spot, v0;
	// entity centre = find(world, targetname, self.cu_target2);
	centre = bi::find (G->world, fld::targetname, self->cu_target2).ofs ();
	// vector mid = centre ? centre.origin : (self.enemy ? self.enemy.origin : self.origin);
	if (centre)
	{
		ternary = E (centre)->origin;
	}
	else
	{
		if (self->enemy)
		{
			ternary_77506 = E (self->enemy)->origin;
		}
		else
		{
			ternary_77506 = self->origin;
		}
		ternary = ternary_77506;
	}
	mid = ternary;
	// float a = random() * 360;
	a = qbi::random () * 360.0f;
	// vector aim = mid + DW_Yaw(a) * 320 * random() - '0 0 160';
	v0 = qc::DW_Yaw (a) * 320.0f;
	v0 = v0 * qbi::random ();
	aim = (mid + v0) - glm::vec3 (0.0f, 0.0f, 160.0f);
	// float dmg = (skill >= 2 || coop) ? 80 : (skill == 1 ? 60 : 20);
	if ((G->skill >= 2.0f) || G->coop)
	{
		ternary_77514 = 80.0f;
	}
	else
	{
		if (G->skill == 1.0f)
		{
			ternary_77515 = 60.0f;
		}
		else
		{
			ternary_77515 = 20.0f;
		}
		ternary_77514 = ternary_77515;
	}
	dmg = ternary_77514;
	// for(i = 0; i < 7; i++)
	i = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(i < 7.0f))
			break;
		// vector spot = aim + DW_Yaw(i * 51.4) * (i ? 192 : 0);
		v0 = qc::DW_Yaw (i * 51.4000015f);
		if (i != 0.0f)
		{
			ternary_77520 = 192.0f;
		}
		else
		{
			ternary_77520 = 0.0f;
		}
		spot = aim + (v0 * ternary_77520);
		// traceline(spot + '0 0 256', spot - '0 0 1024', TRUE, self);
		bi::traceline (spot + glm::vec3 (0.0f, 0.0f, 256.0f), spot - glm::vec3 (0.0f, 0.0f, 1024.0f), G->TRUE_, self);
		// DW_SwarmShot(self.origin + '0 0 160', trace_endpos, dmg, 400 + 50 * i); // (the swarm lands spread out)
		qc::DW_SwarmShot (self, self->origin + glm::vec3 (0.0f, 0.0f, 160.0f), G->trace_endpos, dmg, 400.0f + (50.0f * i));
		// }
		i = i + 1.0f;
	}
	// };
}

// dwell/dw_bosses.qc:313
void dw_d2_fly (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::dw_d2_fly);
	// setmodel(self.dw_child, "");
	bi::setmodel (self->dw_child, qstr::empty);
	// self.dw_child.avelocity = '0 0 0';
	self->dw_child.set (&qfields::avelocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	// self.frame = 0;
	self.set (&qfields::frame, 0.0f);
	// self.state = DW_D2_FLYING;
	self.set (&qfields::state, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// self.takedamage = DAMAGE_AIM;
	self.set (&qfields::takedamage, G->VR_ATT_DAGGER_);
	// self.avelocity_z = self.yaw_speed;
	QSETF (self, fld::avelocity_z, 831366, self->yaw_speed);
	// self.goalentity = world;
	self.set (&qfields::goalentity, G->world);
	// dw_d2_nextcorner();
	qc::dw_d2_nextcorner (self);
	// };
}

// dwell/dw_bosses.qc:329
float dw_d2_pushout (Ent self, Ent p, glm::vec3 xDir)
{
	QCPP_VM ();
	const FnFrame frame (fnum::dw_d2_pushout);
	float hx, hy, t, t6;
	glm::vec3 c, at, to;
	// vector c = self.origin, at = p.origin;
	c = self->origin;
	at = E (p)->origin;
	// float hx = self.maxs_x - p.mins_x + 3, hy = self.maxs_y - p.mins_y + 3; // (the boxes' half sizes together, past the
	hx = (self->maxs.x - E (p)->mins.x) + 3.0f;
	hy = (self->maxs.y - E (p)->mins.y) + 3.0f;
	// float t = 1000000;
	t = 1000000.0f;
	// if(xDir_x > 0.01) { t = min(t, (c_x + hx - at_x) / xDir_x); }
	if (xDir.x > 0.00999999978f)
	{
		t = qbi::min_ (t, ((c.x + hx) - at.x) / xDir.x);
		// else if(xDir_x < -0.01) { t = min(t, (c_x - hx - at_x) / xDir_x); }
	}
	else if (xDir.x < -0.00999999978f)
	{
		t = qbi::min_ (t, ((c.x - hx) - at.x) / xDir.x);
	}
	// if(xDir_y > 0.01) { t = min(t, (c_y + hy - at_y) / xDir_y); }
	if (xDir.y > 0.00999999978f)
	{
		t = qbi::min_ (t, ((c.y + hy) - at.y) / xDir.y);
		// else if(xDir_y < -0.01) { t = min(t, (c_y - hy - at_y) / xDir_y); }
	}
	else if (xDir.y < -0.00999999978f)
	{
		t = qbi::min_ (t, ((c.y - hy) - at.y) / xDir.y);
	}
	// if(xDir_z > 0.5) { t = (c_z + self.maxs_z - p.mins_z + 3 - at_z) / xDir_z; }
	if (xDir.z > 0.5f)
	{
		t = ((((c.z + self->maxs.z) - E (p)->mins.z) + 3.0f) - at.z) / xDir.z;
	}
	// if(t >= 1000000 || t < 0) { return FALSE; }
	if ((t >= 1000000.0f) || (t < 0.0f))
	{
		return 0.0f;
	}
	// vector to = at + xDir * t;
	to = at + (xDir * t);
	// tracebox(to, p.mins, p.maxs, to, FALSE, self); // (room there: nothing but the Sculptor)
	bi::tracebox (to, E (p)->mins, E (p)->maxs, to, G->cVR_OffHand, self);
	// if(trace_startsolid || trace_allsolid) { return FALSE; }
	if (G->trace_startsolid || G->trace_allsolid)
	{
		return 0.0f;
	}
	// tracebox(at, p.mins, p.maxs, to, TRUE, self); // (and the way there through the world: no wall crossed)
	bi::tracebox (at, E (p)->mins, E (p)->maxs, to, G->TRUE_, self);
	// if(trace_fraction < 1) { return FALSE; }
	if (G->trace_fraction < 1.0f)
	{
		return 0.0f;
	}
	// setorigin(p, to);
	bi::setorigin (p, to);
	// p.velocity = '0 0 0';
	p.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	// p.flags = p.flags - (p.flags & FL_ONGROUND);
	t6 = E (p)->flags - (float)((int)E (p)->flags & (int)G->FL_ONGROUND_);
	p.set (&qfields::flags, t6);
	// dprint(sprintf("dwboss: d2boss pushed %s out of its box to %v\n", p.netname, to));
	bi::dprint (bi::sprintf (qstr::dwboss_d2boss_pushed_s_out_of, E (p)->netname.bits (), to));
	// return TRUE;
	return G->TRUE_;
}

// dwell/dw_bosses.qc:353
void dw_d2_freeplayers (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::dw_d2_freeplayers);
	float t2 = F (87952); // (read before written on a path: the VM's slot)
	float yaw, ternary, k, done, a, ternary_77508, t1;
	int p;
	glm::vec3 away, ternary_77509, v0;
	// if(self.solid != SOLID_BBOX) { return; }
	if (self->solid != G->VR_ATT_DAGGER_)
	{
		return;
	}
	// entity p = find(world, classname, "player");
	p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	// while(p)
	for (;;)
	{
		frame.loop ();
		if (!p)
			break;
		// if(p.health > 0 && p.solid == SOLID_SLIDEBOX && p.absmin_x < self.absmax_x && p.absmax_x > self.absmin_x &&
		t1 = E (p)->health > 0.0f;
		if (QI (t1))
		{
			t2 = E (p)->solid == G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
		}
		t1 = t1 && t2;
		if (QI (t1))
		{
			t2 = E (p)->absmin.x < self->absmax.x;
		}
		t1 = t1 && t2;
		if (QI (t1))
		{
			t2 = E (p)->absmax.x > self->absmin.x;
		}
		t1 = t1 && t2;
		if (QI (t1))
		{
			// p.absmin_y < self.absmax_y && p.absmax_y > self.absmin_y && p.absmin_z < self.absmax_z &&
			t2 = E (p)->absmin.y < self->absmax.y;
		}
		t1 = t1 && t2;
		if (QI (t1))
		{
			t2 = E (p)->absmax.y > self->absmin.y;
		}
		t1 = t1 && t2;
		if (QI (t1))
		{
			t2 = E (p)->absmin.z < self->absmax.z;
		}
		t1 = t1 && t2;
		if (QI (t1))
		{
			// p.absmax_z > self.absmin_z)
			t2 = E (p)->absmax.z > self->absmin.z;
		}
		if (t1 && t2)
		{
			// vector away = p.origin - self.origin;
			away = E (p)->origin - self->origin;
			// away_z = 0;
			away.z = 0.0f;
			// float yaw = vlen(away) > 1 ? vectoyaw(away) : p.angles_y;
			t1 = qbi::vlen (away) > 1.0f;
			if (QI (t1))
			{
				t1 = bi::vectoyaw (away);
				ternary = t1;
			}
			else
			{
				ternary = E (p)->angles.y;
			}
			yaw = ternary;
			// float k, done = FALSE;
			done = 0.0f;
			// for(k = 0; k < 9 && !done; k++)
			k = 0.0f;
			for (;;)
			{
				frame.loop ();
				t2 = !done;
				if (!((k < 9.0f) && t2))
					break;
				// float a = yaw + 45 * ceil(k / 2) * ((k & 1) ? 1 : -1);
				t1 = 45.0f * qbi::ceil (k / 2.0f);
				if ((float)((int)k & (int)1.0f) != 0.0f)
				{
					ternary_77508 = 1.0f;
				}
				else
				{
					ternary_77508 = -1.0f;
				}
				a = yaw + (t1 * ternary_77508);
				// done = dw_d2_pushout(p, k < 8 ? DW_Yaw(a) : '0 0 1');
				if (k < 8.0f)
				{
					v0 = qc::DW_Yaw (a);
					ternary_77509 = v0;
				}
				else
				{
					ternary_77509 = glm::vec3 (0.0f, 0.0f, 1.0f);
				}
				done = qc::dw_d2_pushout (self, Ent (p), ternary_77509);
				// }
				k = k + 1.0f;
			}
		}
		// p = find(p, classname, "player");
		p = bi::find (Ent (p), fld::classname, qstr::player).ofs ();
	}
	// }
	// };
}

// dwell/dw_bosses.qc:380
void dw_d2_think (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::dw_d2_think);
	float e, ternary, t1;
	int sh, dest, t2;
	glm::vec3 look;
	// self.nextthink = time + 0.1;
	t2 = QCPP_ADDRESS (self, fld::nextthink, 831577);
	QCPP_STOREP (t2, QI (G->time + 0.100000001f));
	// dw_d2_freeplayers();
	qc::dw_d2_freeplayers (self);
	// entity sh = self.dw_child;
	sh = self->dw_child.ofs ();
	// float e = time - self.dw_r0;
	e = G->time - self->dw_r0;
	// if(self.state == DW_D2_FLYING)
	if (self->state == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
	{
		// if(time >= self.attack_state)
		if (G->time >= self->attack_state)
		{
			// if(self.goalentity) { setorigin(self, self.goalentity.origin); }
			if (self->goalentity)
			{
				bi::setorigin (self, E (self->goalentity)->origin);
			}
			// dw_d2_nextcorner();
			qc::dw_d2_nextcorner (self);
			// else { dw_d2_head(); }
		}
		else
		{
			qc::dw_d2_head (self);
			// if(self.attack_state > time) { self.nextthink = min(self.nextthink, self.attack_state); }
		}
		if (self->attack_state > G->time)
		{
			self.set (&qfields::nextthink, qbi::min_ (self->nextthink, self->attack_state));
		}
		// if(time >= self.attack_finished && self.enemy)
		t2 = self->enemy.ofs ();
		if ((G->time >= self->attack_finished) && QF (t2))
		{
			// dw_d2_swarm();
			qc::dw_d2_swarm (self);
			// self.attack_finished = time + 2 + 2 * random();
			t1 = G->time + 2.0f;
			t2 = QI (2.0f * qbi::random ());
			t1 = t1 + QF (t2);
			t2 = QCPP_ADDRESS (self, fld::attack_finished, 831616);
			QCPP_STOREP (t2, QI (t1));
		}
		// if(!self.enemy || self.enemy.health <= 0) { self.enemy = checkclient(); }
		t1 = QCPP_ENOT (self->enemy);
		if (!QI (t1))
		{
			t2 = QI (E (self->enemy)->health <= 0.0f);
		}
		if (t1 || QF (t2))
		{
			self.set (&qfields::enemy, bi::checkclient ());
		}
		// vector look = vectoangles(self.enemy.origin - self.origin);
		look = bi::vectoangles (E (self->enemy)->origin - self->origin);
		// dw_d2_turn(self.enemy ? look_x : -90);
		if (self->enemy)
		{
			ternary = look.x;
		}
		else
		{
			ternary = -90.0f;
		}
		qc::dw_d2_turn (self, ternary);
		// else { self.velocity = '0 0 0'; } // (still: nothing pushes it)
	}
	else
	{
		self.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
		// if(self.state == DW_D2_SHIELD)
	}
	if (self->state == G->VR_ATT_DAGGER_)
	{
		// dw_d2_turn(-90);
		qc::dw_d2_turn (self, -90.0f);
		// if(e >= 0.5)
		if (e >= 0.5f)
		{
			// if(sh.model == "")
			if (QCPP_SEQ (E (sh)->model, qstr::empty))
			{
				// setmodel(sh, DW_D2_SHIELD_MDL);
				bi::setmodel (Ent (sh), Str (G->DW_D2_SHIELD_MDL_));
				// setorigin(sh, self.origin);
				bi::setorigin (Ent (sh), self->origin);
			}
			// sh.angles = self.angles;
			Ent (sh).set (&qfields::angles, self->angles);
			// sh.frame = 16 + min(5, floor((e - 0.5) * 10));
			t1 = 16.0f + qbi::min_ (5.0f, qbi::floor ((e - 0.5f) * 10.0f));
			Ent (sh).set (&qfields::frame, t1);
			// sh.alpha = 0.1 * (sh.frame - 15);
			Ent (sh).set (&qfields::alpha, 0.100000001f * (E (sh)->frame - 15.0f));
		}
		// if(e >= 1.1)
		if (!(e >= 1.10000002f))
		{
			return;
		}
		// self.avelocity = '0 0 0';
		self.set (&qfields::avelocity, glm::vec3 (0.0f, 0.0f, 0.0f));
		// self.state = DW_D2_TELEPORT;
		self.set (&qfields::state, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// self.dw_r0 = time;
		self.set (&qfields::dw_r0, G->time);
		// };
		return;
	}
	// else if(self.state == DW_D2_TELEPORT)
	if (self->state == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		// self.frame = min(15, 1 + floor(e * 10));
		t1 = 1.0f + qbi::floor (e * 10.0f);
		self.set (&qfields::frame, qbi::min_ (15.0f, t1));
		// entity dest = find(world, targetname, self.cu_target2);
		dest = bi::find (G->world, fld::targetname, self->cu_target2).ofs ();
		// if(self.frame >= 9 && dest && self.origin != dest.origin) // (out: to its arena's centre, coming in)
		t1 = (self->frame >= 9.0f) && QF (dest);
		if (QI (t1))
		{
			t2 = QI (qvne (self->origin, E (dest)->origin));
		}
		if (t1 && QF (t2))
		{
			// setorigin(self, dest.origin);
			bi::setorigin (self, E (dest)->origin);
			// setorigin(sh, self.origin);
			bi::setorigin (Ent (sh), self->origin);
		}
		// sh.frame = self.frame;
		Ent (sh).set (&qfields::frame, self->frame);
		// if(e >= 1.5)
		if (!(e >= 1.5f))
		{
			return;
		}
		// self.frame = 0;
		self.set (&qfields::frame, 0.0f);
		// sh.frame = 0;
		Ent (sh).set (&qfields::frame, 0.0f);
		// self.state = DW_D2_REST;
		self.set (&qfields::state, G->AID_LAVA_NAILS_);
		// self.avelocity_z = self.yaw_speed * -0.5;
		QSETF (self, fld::avelocity_z, 831731, self->yaw_speed * -0.5f);
		// sh.avelocity_z = self.avelocity_z;
		QSETF (sh, fld::avelocity_z, 831734, self->avelocity.z);
		// self.pain_finished = time + self.wait;
		self.set (&qfields::pain_finished, G->time + self->wait);
		// };
		return;
	}
	// else if(self.state == DW_D2_REST && time >= self.pain_finished)
	t1 = self->state == G->AID_LAVA_NAILS_;
	if (QI (t1))
	{
		t2 = QI (G->time >= self->pain_finished);
	}
	if (t1 && QF (t2))
	{
		// dw_d2_fly();
		qc::dw_d2_fly (self);
	}
	// };
}

// dwell/dw_bosses.qc:456
void DW_D2_FightBox (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_D2_FightBox);
	// e.solid = SOLID_BBOX;
	e.set (&qfields::solid, G->VR_ATT_DAGGER_);
	// setsize(e, '-144 -144 -144', '144 144 144');
	bi::setsize (e, glm::vec3 (-144.0f, -144.0f, -144.0f), glm::vec3 (144.0f, 144.0f, 144.0f));
	// };
}

// dwell/dw_bosses.qc:462
void dw_d2_wake (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::dw_d2_wake);
	// dprint("dwboss: d2boss fight\n");
	bi::dprint (qstr::dwboss_d2boss_fight_nl);
	// DW_D2_FightBox(self);
	qc::DW_D2_FightBox (self);
	// self.attack_finished = time + 3;
	self.set (&qfields::attack_finished, G->time + 3.0f);
	// self.enemy = checkclient();
	self.set (&qfields::enemy, bi::checkclient ());
	// dw_d2_fly();
	qc::dw_d2_fly (self);
	// self.think = dw_d2_think;
	self.set (&qfields::think, G->dw_d2_think);
	// self.nextthink = time + 0.1;
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	// };
}

// dwell/dw_bosses.qc:473
void dw_d2_intro (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::dw_d2_intro);
	// if(self.state != DW_D2_DORMANT) { return; }
	if (self->state != G->cVR_OffHand)
	{
		return;
	}
	// self.enemy = activator;
	self.set (&qfields::enemy, G->activator);
	// setmodel(self, "progs/mon_d2bossb.mdl");
	bi::setmodel (self, qstr::progs_mon_d2bossb_mdl);
	// ThrowGib("progs/gib_d2bosscrystala.mdl", -50);
	qc::ThrowGib (self, qstr::progs_gib_d2bosscrystala_mdl, -50.0f);
	// ThrowGib("progs/gib_d2bosscrystalb.mdl", -65);
	qc::ThrowGib (self, qstr::progs_gib_d2bosscrystalb_mdl, -65.0f);
	// ThrowGib("progs/gib_d2bosscrystalc.mdl", -55);
	qc::ThrowGib (self, qstr::progs_gib_d2bosscrystalc_mdl, -55.0f);
	// ThrowGib("progs/gib_d2bossstonec.mdl", -25);
	qc::ThrowGib (self, qstr::progs_gib_d2bossstonec_mdl, -25.0f);
	// ThrowGib("progs/gib_d2bossstoned.mdl", -25);
	qc::ThrowGib (self, qstr::progs_gib_d2bossstoned_mdl, -25.0f);
	// DW_Boom(self.origin);
	qc::DW_Boom (self->origin);
	// self.state = DW_D2_INTRO;
	self.set (&qfields::state, G->TRUE_);
	// self.think = dw_d2_wake;
	self.set (&qfields::think, G->dw_d2_wake);
	// self.nextthink = time + 2;
	self.set (&qfields::nextthink, G->time + 2.0f);
	// };
}

// dwell/dw_bosses.qc:491
float dw_d2_survive ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::dw_d2_survive);
	const Ent self = game::self ();
	int ternary;
	// if(self.dw_marked) { return FALSE; } // (trigger_killboss's mark)
	if (self->dw_marked != 0.0f)
	{
		return 0.0f;
	}
	// activator = self.enemy.classname == "player" ? self.enemy : activator;
	if (QCPP_SEQ (E (self->enemy)->classname, qstr::player))
	{
		ternary = self->enemy.ofs ();
	}
	else
	{
		ternary = G->activator.ofs ();
	}
	G->activator = Ent (ternary);
	// dprint("dwboss: d2boss phase over\n");
	bi::dprint (qstr::dwboss_d2boss_phase_over_nl);
	// DW_UseNamed(self.target);
	qc::DW_UseNamed (self->target);
	// self.health = self.max_health;
	self.set (&qfields::health, self->max_health);
	// self.takedamage = DAMAGE_NO;
	self.set (&qfields::takedamage, 0.0f);
	// self.velocity = '0 0 0';
	self.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	// self.avelocity = '0 0 0';
	self.set (&qfields::avelocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	// self.state = DW_D2_SHIELD;
	self.set (&qfields::state, G->VR_ATT_DAGGER_);
	// self.dw_r0 = time;
	self.set (&qfields::dw_r0, G->time);
	// self.nextthink = time + 0.1;
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	// return TRUE;
	return G->TRUE_;
}

// dwell/dw_bosses.qc:508
void dw_d2_deathev (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::dw_d2_deathev);
	float t0;
	glm::vec3 v0, v1;
	// self.avelocity_z = self.avelocity_z * 0.85;
	QSETF (self, fld::avelocity_z, 831843, self->avelocity.z * 0.850000024f);
	// if(random() < 0.4) { DW_Boom(self.origin + '128 0 0' * crandom() + '0 128 0' * crandom() + '0 0 128' * crandom()); }
	t0 = qbi::random () < 0.400000006f;
	if (QI (t0))
	{
		v0 = self->origin;
		v1 = glm::vec3 (128.0f, 0.0f, 0.0f) * qc::crandom ();
		v0 = v0 + v1;
		v1 = glm::vec3 (0.0f, 128.0f, 0.0f) * qc::crandom ();
		v0 = v0 + v1;
		v1 = glm::vec3 (0.0f, 0.0f, 128.0f) * qc::crandom ();
		qc::DW_Boom (v0 + v1);
	}
	// };
}

// dwell/dw_bosses.qc:513
void dw_d2_dead ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::dw_d2_dead);
	const Ent self = game::self ();
	int ternary;
	// activator = self.enemy.classname == "player" ? self.enemy : activator;
	if (QCPP_SEQ (E (self->enemy)->classname, qstr::player))
	{
		ternary = self->enemy.ofs ();
	}
	else
	{
		ternary = G->activator.ofs ();
	}
	G->activator = Ent (ternary);
	// DW_UseNamed(self.cu_target4);
	qc::DW_UseNamed (self->cu_target4);
	// if(self.dw_child) { remove(self.dw_child); }
	if (self->dw_child)
	{
		bi::remove (self->dw_child);
	}
	// remove(self);
	bi::remove (G->self);
	// };
}

// dwell/dw_bosses.qc:520
void dw_d2_die ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::dw_d2_die);
	// dprint("dwboss: d2boss died\n");
	bi::dprint (qstr::dwboss_d2boss_died_nl);
	// sound(self, CHAN_VOICE, "d2boss/death.wav", 1, ATTN_NONE);
	qc::sound (G->self, G->VR_ATT_DAGGER_, qstr::d2boss_death_wav, 1.0f, G->cVR_OffHand);
	// self.state = DW_D2_DYING;
	game::self ().set (&qfields::state, G->VR_GRAB_GRENADE_POUCH_);
	// self.solid = SOLID_NOT;
	game::self ().set (&qfields::solid, 0.0f);
	// self.velocity = '0 0 0';
	game::self ().set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	// self.avelocity_x = 0;
	QSETF (G->self, fld::avelocity, 831891, 0.0f);
	// self.avelocity_y = 0;
	QSETF (G->self, fld::avelocity_y, 831893, 0.0f);
	// setmodel(self.dw_child, "");
	bi::setmodel (E (G->self)->dw_child, qstr::empty);
	// DW_Seq(16, 80, DW_AI_NONE, 0, dw_d2_deathev, dw_d2_dead);
	qc::DW_Seq (16.0f, 80.0f, G->cVR_OffHand, 0.0f, G->dw_d2_deathev, G->dw_d2_dead);
	// };
}

/*dw:QUAKED monster_d2boss (1 0 0) (-48 -48 -48) (48 48 48)
Dwell's second boss, the Sculptor: dormant until used.
strength: health (1000)
speed: flight speed (300)
wait: rest after a phase (40)
include: its first path corner
target: fired as each phase ends
target2: its arena's centre
target4: fired at its death
*/
// dwell/dw_bosses.qc:543
void dw_monster_d2boss (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::dw_monster_d2boss);
	float ternary, ternary_77501, t0;
	int sh;
	// if(!DW_SpawnOk()) { return; }
	t0 = qc::DW_SpawnOk (self);
	if (!QI (t0))
	{
		return;
	}
	// if(deathmatch) { remove(self); return; }
	if (G->deathmatch != 0.0f)
	{
		bi::remove (self);
		return;
	}
	// precache_model("progs/mon_d2boss.mdl");
	bi::precache_model (qstr::progs_mon_d2boss_mdl);
	// precache_model("progs/mon_d2bossb.mdl");
	bi::precache_model (qstr::progs_mon_d2bossb_mdl);
	// precache_model("progs/gib_d2bosscrystala.mdl");
	bi::precache_model (qstr::progs_gib_d2bosscrystala_mdl);
	// precache_model("progs/gib_d2bosscrystalb.mdl");
	bi::precache_model (qstr::progs_gib_d2bosscrystalb_mdl);
	// precache_model("progs/gib_d2bosscrystalc.mdl");
	bi::precache_model (qstr::progs_gib_d2bosscrystalc_mdl);
	// precache_model("progs/gib_d2bossstonec.mdl");
	bi::precache_model (qstr::progs_gib_d2bossstonec_mdl);
	// precache_model("progs/gib_d2bossstoned.mdl");
	bi::precache_model (qstr::progs_gib_d2bossstoned_mdl);
	// precache_model("progs/e2/marker.mdl");
	bi::precache_model (qstr::progs_e2_marker_mdl);
	// precache_model("progs/e2/hell_rocket.mdl");
	bi::precache_model (qstr::progs_e2_hell_rocket_mdl);
	// precache_model(DW_D2_SHIELD_MDL);
	bi::precache_model (Str (G->DW_D2_SHIELD_MDL_));
	// precache_sound("d2boss/death.wav");
	bi::precache_sound (qstr::d2boss_death_wav);
	// entity sh = spawn();
	sh = bi::spawn ().ofs ();
	// sh.classname = "dw_d2_shield";
	Ent (sh).set (&qfields::classname, qstr::dw_d2_shield);
	// sh.movetype = MOVETYPE_NOCLIP;
	Ent (sh).set (&qfields::movetype, G->FL_CLIENT_);
	// sh.owner = self;
	Ent (sh).set (&qfields::owner, self);
	// setorigin(sh, self.origin);
	bi::setorigin (Ent (sh), self->origin);
	// self.dw_child = sh;
	self.set (&qfields::dw_child, Ent (sh));
	// self.classname = "monster_d2boss";
	self.set (&qfields::classname, qstr::monster_d2boss);
	// self.dw_mon = DW_MON_D2BOSS;
	self.set (&qfields::dw_mon, G->AID_LAVA_NAILS_);
	// self.health = self.cu_strength > 0 ? self.cu_strength : 1000;
	if (self->cu_strength > 0.0f)
	{
		ternary = self->cu_strength;
	}
	else
	{
		ternary = 1000.0f;
	}
	self.set (&qfields::health, ternary);
	// self.max_health = self.health;
	self.set (&qfields::max_health, self->health);
	// if(!self.speed) { self.speed = 300; }
	if (!QI (self->speed))
	{
		self.set (&qfields::speed, 300.0f);
	}
	// if(!self.wait) { self.wait = 40; }
	if (!QI (self->wait))
	{
		self.set (&qfields::wait, 40.0f);
	}
	// self.yaw_speed = self.fixangle ? self.fixangle : 180;
	if (self->fixangle != 0.0f)
	{
		ternary_77501 = self->fixangle;
	}
	else
	{
		ternary_77501 = 180.0f;
	}
	self.set (&qfields::yaw_speed, ternary_77501);
	// self.fixangle = 0;
	self.set (&qfields::fixangle, 0.0f);
	// self.flags = self.flags | FL_MONSTER;
	self.set (&qfields::flags, (float)((int)self->flags | (int)G->FL_MONSTER_));
	// total_monsters = total_monsters + 1;
	G->total_monsters = G->total_monsters + 1.0f;
	// monster_add_to_counter();
	qc::monster_add_to_counter (self);
	// self.solid = SOLID_NOT;
	self.set (&qfields::solid, 0.0f);
	// self.takedamage = DAMAGE_NO;
	self.set (&qfields::takedamage, 0.0f);
	// self.movetype = MOVETYPE_NOCLIP;
	self.set (&qfields::movetype, G->FL_CLIENT_);
	// setmodel(self, "progs/mon_d2boss.mdl");
	bi::setmodel (self, qstr::progs_mon_d2boss_mdl);
	// setsize(self, '0 0 0', '0 0 0');
	bi::setsize (self, glm::vec3 (0.0f, 0.0f, 0.0f), glm::vec3 (0.0f, 0.0f, 0.0f));
	// self.angles_x = -90;
	QSETF (self, fld::angles, 832002, -90.0f);
	// self.state = DW_D2_DORMANT;
	self.set (&qfields::state, 0.0f);
	// self.th_die = dw_d2_die;
	self.set (&qfields::th_die, G->dw_d2_die);
	// self.th_survive = dw_d2_survive;
	self.set (&qfields::th_survive, G->dw_d2_survive);
	// self.use = dw_d2_intro;
	self.set (&qfields::use, G->dw_d2_intro);
	// if(self.deathtype == "") { self.deathtype = " was killed by the Sculptor"; }
	if (QCPP_SEQ (self->deathtype, qstr::empty))
	{
		self.set (&qfields::deathtype, qstr::was_killed_by_the_sculptor);
	}
	// if(self.targetname == "") // (the toolgun's: no map to wake it)
	if (QCPP_SEQ (self->targetname, qstr::empty))
	{
		// self.think = dw_d2_intro;
		self.set (&qfields::think, G->dw_d2_intro);
		// self.nextthink = time + 1;
		self.set (&qfields::nextthink, G->time + 1.0f);
	}
	// };
}

// dwell/dw_bosses.qc:595
void dw_killboss_use (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::dw_killboss_use);
	int b;
	// entity b = find(world, targetname, self.target);
	b = bi::find (G->world, fld::targetname, self->target).ofs ();
	// if(!b) { return; }
	if (!b)
	{
		return;
	}
	// dprint("dwboss: d2boss marked\n");
	bi::dprint (qstr::dwboss_d2boss_marked_nl);
	// b.dw_marked = TRUE;
	Ent (b).set (&qfields::dw_marked, G->TRUE_);
	// b.health = 666;
	Ent (b).set (&qfields::health, 666.0f);
	// };
}

/*dw:QUAKED trigger_killboss (.5 .5 .5) (-8 -8 -8) (8 8 8)
Dwell: used, marks the boss its target names to die next time (666 health left).
*/
// dwell/dw_bosses.qc:606
void dw_trigger_killboss (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::dw_trigger_killboss);
	float t0;
	// if(!DW_Data()) { remove(self); return; }
	t0 = qc::DW_Data ();
	if (!QI (t0))
	{
		bi::remove (self);
		return;
	}
	// self.use = dw_killboss_use;
	self.set (&qfields::use, G->dw_killboss_use);
	// };
}

// dwell/dw_bosses.qc:678
void DW_HellHit (Ent victim, Ent inflictor, Ent attacker, float dmg)
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_HellHit);
	glm::vec3 keep;
	// dw_hell_hits = dw_hell_hits + 1;
	G->dw_hell_hits = G->dw_hell_hits + 1.0f;
	// vector keep = victim.velocity;
	keep = E (victim)->velocity;
	// T_Damage(victim, inflictor, attacker, dmg);
	qc::T_Damage (victim, inflictor, attacker, dmg);
	// if(victim.flags & FL_CLIENT) { victim.velocity = keep; }
	if ((float)((int)E (victim)->flags & (int)G->FL_CLIENT_) != 0.0f)
	{
		victim.set (&qfields::velocity, keep);
	}
	// };
}

// dwell/dw_bosses.qc:687
void dw_hb_fade (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::dw_hb_fade);
	float t0;
	// self.alpha = 0.9 - 0.3 * floor((time - self.pain_finished) * 10 + 0.01);
	t0 = 0.300000012f * qbi::floor (((G->time - self->pain_finished) * 10.0f) + 0.00999999978f);
	self.set (&qfields::alpha, 0.899999976f - t0);
	// if(self.alpha < 0.1)
	if (self->alpha < 0.100000001f)
	{
		// remove(self);
		bi::remove (self);
		// return;
		return;
	}
	// self.think = dw_hb_fade;
	self.set (&qfields::think, G->dw_hb_fade);
	// self.nextthink = time + 0.1;
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	// };
}

// dwell/dw_bosses.qc:700
void dw_hb_resume (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::dw_hb_resume);
	int t0;
	// self.velocity = self.dw_vel;
	self.set (&qfields::velocity, self->dw_vel);
	// self.flags = self.flags - (self.flags & FL_ONGROUND);
	t0 = QI (self->flags - (float)((int)self->flags & (int)G->FL_ONGROUND_));
	self.set (&qfields::flags, QF (t0));
	// self.think = dw_hb_fade;
	self.set (&qfields::think, G->dw_hb_fade);
	// self.nextthink = max(time, self.pain_finished);
	self.set (&qfields::nextthink, qbi::max_ (G->time, self->pain_finished));
	// };
}

// dwell/dw_bosses.qc:710
void dw_hb_touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::dw_hb_touch);
	float t1 = F (87952); // (read before written on a path: the VM's slot)
	float batted, t0;
	int ternary = I (77500); // (read before written on a path: the VM's slot)
	int ternary_77501;
	// if(pointcontents(self.origin) == CONTENT_SKY)
	if (bi::pointcontents (E (G->self)->origin) == G->CONTENT_SKY_)
	{
		// remove(self);
		bi::remove (G->self);
		// return;
		return;
	}
	// if(other.solid == SOLID_TRIGGER || other.solid == SOLID_NOT) { return; } // (another shot overlapping it: a trigger)
	if (E (G->other)->solid == G->TRUE_ || E (G->other)->solid == G->cVR_OffHand)
	{
		return;
	}
	// float batted = self.owner.flags & FL_CLIENT;    if(other.takedamage && (batted ? other != self.owner : other.flags & FL_CLIENT))
	batted = (float)((int)E (E (G->self)->owner)->flags & (int)G->FL_CLIENT_);
	t0 = E (G->other)->takedamage;
	t1 = t0 != 0.0f;
	if (QI (t1))
	{
		if (batted != 0.0f)
		{
			t1 = E (G->self)->owner.bits ();
			ternary = QI (G->other.ofs () != QI (t1));
		}
		else
		{
			t1 = E (G->other)->flags;
			ternary = QI ((float)((int)t1 & (int)G->FL_CLIENT_));
		}
	}
	if (t0 && QF (ternary))
	{
		// DW_HellHit(other, self, batted ? self.owner : self.dw_shooter, self.dmg);
		if (batted != 0.0f)
		{
			ternary_77501 = E (G->self)->owner.ofs ();
		}
		else
		{
			ternary_77501 = E (G->self)->dw_shooter.ofs ();
		}
		qc::DW_HellHit (G->other, G->self, Ent (ternary_77501), E (G->self)->dmg);
		// remove(self);
		bi::remove (G->self);
		// return;
		return;
	}
	// if(!batted && (other.flags & FL_MONSTER))
	if (!batted && (float)((int)E (G->other)->flags & (int)G->FL_MONSTER_))
	{
		// self.owner = other;
		game::self ().set (&qfields::owner, G->other);
		// self.think = dw_hb_resume;
		game::self ().set (&qfields::think, G->dw_hb_resume);
		// self.nextthink = time;
		game::self ().set (&qfields::nextthink, G->time);
		// return;
		return;
	}
	// remove(self);
	bi::remove (G->self);
	// };
}

// dwell/dw_bosses.qc:735
Ent DW_HellShot (Ent self, glm::vec3 org, glm::vec3 dir, float spd, float hurt, float life)
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_HellShot);
	int b;
	glm::vec3 v0;
	// entity b = spawn();
	b = bi::spawn ().ofs ();
	// b.classname = "dw_hellshot";
	Ent (b).set (&qfields::classname, qstr::dw_hellshot);
	// b.owner = self.owner;
	Ent (b).set (&qfields::owner, self->owner);
	// b.dw_shooter = self.owner;
	Ent (b).set (&qfields::dw_shooter, self->owner);
	// b.vr_foeshot = TRUE;
	Ent (b).set (&qfields::vr_foeshot, G->TRUE_);
	// b.movetype = MOVETYPE_FLYMISSILE;
	Ent (b).set (&qfields::movetype, G->QVR_HS_RIGHT_UPPER_HOLSTER_);
	// b.solid = SOLID_TRIGGER; // (it hits what it flies into, never another of its kind: they start together)
	Ent (b).set (&qfields::solid, G->TRUE_);
	// setmodel(b, DW_HELL_MDL);
	bi::setmodel (Ent (b), Str (G->DW_HELL_MDL_));
	// setsize(b, '0 0 0', '0 0 0');
	bi::setsize (Ent (b), glm::vec3 (0.0f, 0.0f, 0.0f), glm::vec3 (0.0f, 0.0f, 0.0f));
	// setorigin(b, org);
	bi::setorigin (Ent (b), org);
	// b.velocity = normalize(dir) * spd;
	v0 = qbi::normalize (dir) * spd;
	Ent (b).set (&qfields::velocity, v0);
	// b.dw_vel = b.velocity;
	Ent (b).set (&qfields::dw_vel, E (b)->velocity);
	// b.angles = vectoangles(b.velocity);
	Ent (b).set (&qfields::angles, bi::vectoangles (E (b)->velocity));
	// b.dmg = hurt;
	Ent (b).set (&qfields::dmg, hurt);
	// b.touch = dw_hb_touch;
	Ent (b).set (&qfields::touch, G->dw_hb_touch);
	// b.pain_finished = time + life;
	Ent (b).set (&qfields::pain_finished, G->time + life);
	// b.think = dw_hb_fade;
	Ent (b).set (&qfields::think, G->dw_hb_fade);
	// b.nextthink = b.pain_finished;
	Ent (b).set (&qfields::nextthink, E (b)->pain_finished);
	// dw_hell_shots = dw_hell_shots + 1;
	G->dw_hell_shots = G->dw_hell_shots + 1.0f;
	// return b;
	return Ent (b);
}

// dwell/dw_bosses.qc:760
Ent DW_HellPiece (Ent self, glm::vec3 org)
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_HellPiece);
	int b;
	// entity b = spawn();
	b = bi::spawn ().ofs ();
	// b.classname = "dw_hellshot";
	Ent (b).set (&qfields::classname, qstr::dw_hellshot);
	// b.owner = self;
	Ent (b).set (&qfields::owner, self);
	// b.movetype = MOVETYPE_NOCLIP;
	Ent (b).set (&qfields::movetype, G->FL_CLIENT_);
	// setmodel(b, DW_HELL_MDL);
	bi::setmodel (Ent (b), Str (G->DW_HELL_MDL_));
	// setsize(b, '0 0 0', '0 0 0');
	bi::setsize (Ent (b), glm::vec3 (0.0f, 0.0f, 0.0f), glm::vec3 (0.0f, 0.0f, 0.0f));
	// setorigin(b, org);
	bi::setorigin (Ent (b), org);
	// dw_hell_shots = dw_hell_shots + 1;
	G->dw_hell_shots = G->dw_hell_shots + 1.0f;
	// return b;
	return Ent (b);
}

// dwell/dw_bosses.qc:774
void DW_HellRing (glm::vec3 c, float lo, float hi, float dmg)
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_HellRing);
	float t0, t2;
	int p;
	glm::vec3 d;
	// entity p = find(world, classname, "player");
	p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	// while(p)
	for (;;)
	{
		frame.loop ();
		if (!p)
			break;
		// if(p.health > 0 && p.takedamage && c_z > p.absmin_z && c_z < p.absmax_z)
		t2 = E (p)->takedamage;
		t0 = (E (p)->health > 0.0f) && t2;
		if (QI (t0))
		{
			t2 = c.z > E (p)->absmin.z;
		}
		t0 = t0 && t2;
		if (QI (t0))
		{
			t2 = c.z < E (p)->absmax.z;
		}
		if (t0 && t2)
		{
			// vector d = p.origin - c;
			d = E (p)->origin - c;
			// d_z = 0;
			d.z = 0.0f;
			// if(vlen(d) >= lo && vlen(d) <= hi) { DW_HellHit(p, self, self.owner, dmg); }
			t0 = qbi::vlen (d) >= lo;
			if (QI (t0))
			{
				t2 = qbi::vlen (d) <= hi;
			}
			if (t0 && t2)
			{
				qc::DW_HellHit (Ent (p), G->self, Ent (QI (E (G->self)->owner.bits ())), dmg);
			}
			// p = find(p, classname, "player");
		}
		p = bi::find (Ent (p), fld::classname, qstr::player).ofs ();
	}
	// }
	// };
}

// dwell/dw_bosses.qc:791
float DW_PulseRadius (float e, float lo, float hi, float idle, float spd, float n)
{
	const FnFrame frame (fnum::DW_PulseRadius);
	float d, per, t0, t1;
	// e = e - 0.4;
	e = e - 0.400000006f;
	// float d = (hi - lo) / spd;
	d = (hi - lo) / spd;
	// float per = 2 * idle + 2 * d;
	t1 = 2.0f * d;
	per = (2.0f * idle) + t1;
	// if(e < 0 || e >= n * per) { return lo; }
	if (e < 0.0f || e >= (n * per))
	{
		return lo;
	}
	// e = e - per * floor(e / per);
	t0 = per * qbi::floor (e / per);
	e = e - t0;
	// if(e < idle) { return lo; }
	if (e < idle)
	{
		return lo;
	}
	// e = e - idle;
	e = e - idle;
	// if(e < d) { return lo + e * spd; }
	if (e < d)
	{
		return lo + (e * spd);
	}
	// e = e - d;
	e = e - d;
	// if(e < idle) { return hi; }
	if (e < idle)
	{
		return hi;
	}
	// return hi - min(e - idle, d) * spd;
	t0 = qbi::min_ (e - idle, d) * spd;
	return hi - t0;
}

// dwell/dw_bosses.qc:808
void dw_hell_wheelshot (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::dw_hell_wheelshot);
	float t1 = F (87952); // (read before written on a path: the VM's slot)
	float rad, e, r, ang;
	int w, t0;
	glm::vec3 want, v0, v1;
	// entity w = self.owner;
	w = self->owner.ofs ();
	// if(w.classname != "dw_helltask" || time >= self.pain_finished)
	t0 = QI (QCPP_SNE (E (w)->classname, qstr::dw_helltask));
	if (!t0)
	{
		t1 = G->time >= self->pain_finished;
	}
	if (QF (t0) || t1)
	{
		// dw_hb_fade();
		qc::dw_hb_fade (self);
		// return;
		return;
	}
	// float rad = w.lip;
	rad = E (w)->lip;
	// float e = time + 0.1 - self.dw_r0;
	e = (G->time + 0.100000001f) - self->dw_r0;
	// float r = min(rad, 100 * e);
	r = qbi::min_ (rad, 100.0f * e);
	// float ang = self.cnt + 225 * max(0, e - rad / 100);
	t0 = QI (self->cnt);
	t1 = 225.0f * qbi::max_ (0.0f, e - (rad / 100.0f));
	ang = QF (t0) + t1;
	// vector want = w.origin + w.velocity * 0.1 + DW_Yaw(ang) * r;
	v0 = E (w)->origin + (E (w)->velocity * 0.100000001f);
	v1 = qc::DW_Yaw (ang) * r;
	want = v0 + v1;
	// self.velocity = (want - self.origin) * 10;
	self.set (&qfields::velocity, (want - self->origin) * 10.0f);
	// self.angles = vectoangles(self.velocity);
	self.set (&qfields::angles, bi::vectoangles (self->velocity));
	// self.think = dw_hell_wheelshot;
	self.set (&qfields::think, G->dw_hell_wheelshot);
	// self.nextthink = time + 0.1;
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	// };
}

// dwell/dw_bosses.qc:828
void dw_hell_tick ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::dw_hell_tick);
	float r_dmg, r_flag, i, steps, half, ternary_77523, ternary_77524, e, total, now, next, seen, ternary_77532, t0, t1, t2;
	int m, s, sct, nx, t3;
	glm::vec3 v0, v1, v2, at, ternary, spot, v3, v4, v5, v6, v7;
	// dw_hell_row r = DW_HELL[self.dw_row];
	t0 = E (G->self)->dw_row * 11.0f;
	v4.x = (qc::ArrayGet_DW_HELL (t0), F (OFS_RETURN));
	v4.y = (qc::ArrayGet_DW_HELL (t0 + 1.0f), F (OFS_RETURN));
	v4.z = (qc::ArrayGet_DW_HELL (t0 + 2.0f), F (OFS_RETURN));
	v5.x = (qc::ArrayGet_DW_HELL (t0 + 3.0f), F (OFS_RETURN));
	v5.y = (qc::ArrayGet_DW_HELL (t0 + 4.0f), F (OFS_RETURN));
	v5.z = (qc::ArrayGet_DW_HELL (t0 + 5.0f), F (OFS_RETURN));
	v6.x = (qc::ArrayGet_DW_HELL (t0 + 6.0f), F (OFS_RETURN));
	v6.y = (qc::ArrayGet_DW_HELL (t0 + 7.0f), F (OFS_RETURN));
	v6.z = (qc::ArrayGet_DW_HELL (t0 + 8.0f), F (OFS_RETURN));
	t1 = (qc::ArrayGet_DW_HELL (t0 + 9.0f), F (OFS_RETURN));
	t2 = (qc::ArrayGet_DW_HELL (t0 + 10.0f), F (OFS_RETURN));
	v0 = v4;
	v1 = v5;
	v2 = v6;
	r_dmg = t1;
	r_flag = t2;
	// self.nextthink = time + max(r.cycle, 0.05);
	game::self ().set (&qfields::nextthink, G->time + qbi::max_ (v1.z, 0.0500000007f));
	// if(r.kind == DW_HK_LINE || r.kind == DW_HK_TWOLINES || r.kind == DW_HK_BARRAGE)
	t0 = (v0.y == G->TRUE_) || (v0.y == G->VR_ATT_DAGGER_);
	t3 = QI (v0.y == G->QVR_HS_RIGHT_HIP_HOLSTER_);
	if (t0 || QF (t3))
	{
		// if(self.cnt < 1 || self.enemy.health <= 0)
		t0 = E (G->self)->cnt < 1.0f;
		if (!QI (t0))
		{
			t3 = QI (E (E (G->self)->enemy)->health <= 0.0f);
		}
		if (t0 || QF (t3))
		{
			// remove(self);
			bi::remove (G->self);
			// return;
			return;
		}
		// at = r.a ? self.enemy.origin : self.oldorigin;
		if (v0.z != 0.0f)
		{
			ternary = E (E (G->self)->enemy)->origin;
		}
		else
		{
			ternary = E (G->self)->oldorigin;
		}
		at = ternary;
		// if(r.kind == DW_HK_LINE) { DW_HellShot(self.origin, at - self.origin, r.speed, r.dmg, r.life); }
		if (v0.y == G->TRUE_)
		{
			qc::DW_HellShot (game::self (), E (G->self)->origin, at - E (G->self)->origin, v2.z, r_dmg, v2.x);
			// else if(r.kind == DW_HK_TWOLINES)
		}
		else if (v0.y == G->VR_ATT_DAGGER_)
		{
			// makevectors('0 1 0' * vectoyaw(at - self.origin));
			bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * bi::vectoyaw (at - E (G->self)->origin));
			// DW_HellShot(self.origin, v_forward * 100 + v_right * r.b, r.speed, r.dmg, r.life);
			qc::DW_HellShot (game::self (), E (G->self)->origin, (G->v_forward * 100.0f) + (G->v_right * v1.x), v2.z, r_dmg, v2.x);
			// DW_HellShot(self.origin, v_forward * 100 - v_right * r.b, r.speed, r.dmg, r.life);
			qc::DW_HellShot (game::self (), E (G->self)->origin, (G->v_forward * 100.0f) - (G->v_right * v1.x), v2.z, r_dmg, v2.x);
			// else
			// vector spot = at + DW_Yaw(random() * 360) * random() * r.a;
		}
		else
		{
			v3 = qc::DW_Yaw (qbi::random () * 360.0f);
			v3 = v3 * qbi::random ();
			spot = at + (v3 * v0.z);
			// traceline(spot + '0 0 64', spot - '0 0 1024', TRUE, self.enemy);
			bi::traceline (spot + glm::vec3 (0.0f, 0.0f, 64.0f),
			               spot - glm::vec3 (0.0f, 0.0f, 1024.0f),
			               G->TRUE_,
			               E (G->self)->enemy);
			// entity m = DW_SwarmShot(self.origin, trace_endpos, r.dmg, r.speed);
			m = qc::DW_SwarmShot (game::self (), E (G->self)->origin, G->trace_endpos, r_dmg, v2.z).ofs ();
			// m.owner = self.owner;
			Ent (m).set (&qfields::owner, E (G->self)->owner);
			// m.classname = "dw_hellshot"; // (its siblings pass each other: DW_MissileTouch)
			Ent (m).set (&qfields::classname, qstr::dw_hellshot);
			// dw_hell_shots = dw_hell_shots + 1;
			G->dw_hell_shots = G->dw_hell_shots + 1.0f;
			// self.cnt = self.cnt - 1;
		}
		game::self ().set (&qfields::cnt, E (G->self)->cnt - 1.0f);
		// return;
		return;
	}
	// if(r.kind == DW_HK_CIRCLE)
	if (v0.y == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		// if(self.cnt < 1)
		if (E (G->self)->cnt < 1.0f)
		{
			// remove(self);
			bi::remove (G->self);
			// return;
			return;
		}
		// float steps = r.b - r.a;
		steps = v1.x - v0.z;
		// if(steps <= 0) { steps = steps + 24; }
		if (steps <= 0.0f)
		{
			steps = steps + 24.0f;
		}
		// float half = self.owner.cnt ? 0.5 : 0;
		if (E (E (G->self)->owner)->cnt != 0.0f)
		{
			ternary_77523 = 0.5f;
		}
		else
		{
			ternary_77523 = 0.0f;
		}
		half = ternary_77523;
		// for(i = 0; i < steps; i++) { DW_HellShot(self.origin, DW_Yaw((r.a + i + half) * 15), r.speed, r.dmg, r.life); }
		i = 0.0f;
		for (;;)
		{
			frame.loop ();
			if (!(i < steps))
				break;
			QSETV (OFS_RETURN, qc::DW_Yaw (((v0.z + i) + half) * 15.0f));
			qc::DW_HellShot (game::self (), E (G->self)->origin, QV (OFS_RETURN), v2.z, r_dmg, v2.x);
			i = i + 1.0f;
		}
		// if(r.flag) { self.owner.cnt = !self.owner.cnt; }
		if (r_flag != 0.0f)
		{
			Ent (E (G->self)->owner).set (&qfields::cnt, !E (E (G->self)->owner)->cnt);
		}
		// self.cnt = self.cnt - 1;
		game::self ().set (&qfields::cnt, E (G->self)->cnt - 1.0f);
		// return;
		return;
	}
	// if(r.kind == DW_HK_SPIRAL)
	if (v0.y == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
	{
		// if(self.cnt < 1)
		if (E (G->self)->cnt < 1.0f)
		{
			// remove(self);
			bi::remove (G->self);
			// return;
			return;
		}
		// DW_HellShot(self.origin, DW_Yaw(self.count * 7.5), r.speed, r.dmg, r.life);
		QSETV (OFS_RETURN, qc::DW_Yaw (E (G->self)->count * 7.5f));
		qc::DW_HellShot (game::self (), E (G->self)->origin, QV (OFS_RETURN), v2.z, r_dmg, v2.x);
		// self.count = self.count + (r.flag ? 1 : -1);
		t0 = E (G->self)->count;
		if (r_flag != 0.0f)
		{
			ternary_77524 = 1.0f;
		}
		else
		{
			ternary_77524 = -1.0f;
		}
		game::self ().set (&qfields::count, t0 + ternary_77524);
		// self.count = self.count - 48 * floor(self.count / 48);
		t0 = E (G->self)->count;
		t3 = QI (48.0f * qbi::floor (E (G->self)->count / 48.0f));
		t0 = t0 - QF (t3);
		game::self ().set (&qfields::count, t0);
		// self.cnt = self.cnt - 1;
		game::self ().set (&qfields::cnt, E (G->self)->cnt - 1.0f);
		// return;
		return;
	}
	// self.nextthink = time + 0.1;
	game::self ().set (&qfields::nextthink, G->time + 0.100000001f);
	// float e = time - self.dw_r0;
	e = G->time - E (G->self)->dw_r0;
	// if(r.kind == DW_HK_WHEEL)
	if (v0.y == G->AID_LAVA_NAILS_)
	{
		// if(!self.lip) // (its start: drifting off, its shots out)
		if (!QI (E (G->self)->lip))
		{
			// self.lip = r.a * 100;
			game::self ().set (&qfields::lip, v0.z * 100.0f);
			// self.movetype = MOVETYPE_NOCLIP;
			game::self ().set (&qfields::movetype, G->FL_CLIENT_);
			// self.velocity = DW_Yaw(random() * 360) * r.speed;
			v3 = qc::DW_Yaw (qbi::random () * 360.0f) * v2.z;
			game::self ().set (&qfields::velocity, v3);
			// for(i = 0; i < r.n; i++)
			i = 0.0f;
			for (;;)
			{
				frame.loop ();
				if (!(i < v1.y))
					break;
				// entity s = DW_HellPiece(self.origin);
				s = qc::DW_HellPiece (game::self (), E (G->self)->origin).ofs ();
				// s.cnt = i * 360 / r.n;
				Ent (s).set (&qfields::cnt, (i * 360.0f) / v1.y);
				// s.dw_r0 = time;
				Ent (s).set (&qfields::dw_r0, G->time);
				// s.pain_finished = time + r.life - 1;
				Ent (s).set (&qfields::pain_finished, (G->time + v2.x) - 1.0f);
				// s.think = dw_hell_wheelshot;
				Ent (s).set (&qfields::think, G->dw_hell_wheelshot);
				// s.nextthink = time;
				Ent (s).set (&qfields::nextthink, G->time);
				// }
				i = i + 1.0f;
			}
			// return;
			return;
		}
		// if(e >= r.life)
		if (e >= v2.x)
		{
			// remove(self);
			bi::remove (G->self);
			// return;
			return;
		}
		// if(e >= r.a) { DW_HellRing(self.origin, self.lip - 9, self.lip + 9, r.dmg); }
		if (e >= v0.z)
		{
			qc::DW_HellRing (E (G->self)->origin, E (G->self)->lip - 9.0f, E (G->self)->lip + 9.0f, r_dmg);
		}
		// return;
		return;
	}
	// if(!self.lip)
	if (!QI (E (G->self)->lip))
	{
		// self.lip = 1;
		game::self ().set (&qfields::lip, 1.0f);
		// self.count = r.a;
		game::self ().set (&qfields::count, v0.z);
		// for(i = 23; i >= 0; i--)
		i = 23.0f;
		for (;;)
		{
			frame.loop ();
			if (!(i >= 0.0f))
				break;
			// sct = DW_HellPiece(self.origin + DW_Yaw(i * 15) * r.a);
			v3 = E (G->self)->origin;
			v7 = qc::DW_Yaw (i * 15.0f) * v0.z;
			sct = qc::DW_HellPiece (game::self (), v3 + v7).ofs ();
			// sct.angles = '0 1 0' * (i * 15);
			v3 = glm::vec3 (0.0f, 1.0f, 0.0f) * (i * 15.0f);
			Ent (sct).set (&qfields::angles, v3);
			// sct.alpha = 0.3;
			Ent (sct).set (&qfields::alpha, 0.300000012f);
			// sct.enemy = self.enemy;
			Ent (sct).set (&qfields::enemy, E (G->self)->enemy);
			// self.enemy = sct;
			game::self ().set (&qfields::enemy, Ent (sct));
			// }
			i = i + -1.0f;
		}
		// return;
		return;
	}
	// float total = 0.4 + r.n * (2 * r.cycle + 2 * (r.b - r.a) / r.speed);
	total = 0.400000006f + (v1.y * ((2.0f * v1.z) + ((2.0f * (v1.x - v0.z)) / v2.z)));
	// float now = DW_PulseRadius(e, r.a, r.b, r.cycle, r.speed, r.n);
	now = qc::DW_PulseRadius (e, v0.z, v1.x, v1.z, v2.z, v1.y);
	// float next = DW_PulseRadius(e + 0.1, r.a, r.b, r.cycle, r.speed, r.n);
	next = qc::DW_PulseRadius (e + 0.100000001f, v0.z, v1.x, v1.z, v2.z, v1.y);
	// float seen = e < 0.4 ? min(1, 0.3 + e * 1.75) : 1;
	if (e < 0.400000006f)
	{
		t0 = qbi::min_ (1.0f, 0.300000012f + (e * 1.75f));
		ternary_77532 = t0;
	}
	else
	{
		ternary_77532 = 1.0f;
	}
	seen = ternary_77532;
	// if(e >= total) { seen = 0.9 - 3 * (e - total); }
	if (e >= total)
	{
		seen = 0.899999976f - (3.0f * (e - total));
	}
	// sct = self.enemy;
	sct = E (G->self)->enemy.ofs ();
	// i = 0;
	i = 0.0f;
	// while(sct)
	for (;;)
	{
		frame.loop ();
		if (!sct)
			break;
		// entity nx = sct.enemy;
		nx = E (sct)->enemy.ofs ();
		// if(seen < 0.1) { remove(sct); }
		if (seen < 0.100000001f)
		{
			bi::remove (Ent (sct));
			// else
			// sct.velocity = (self.origin + DW_Yaw(i * 15) * next - sct.origin) * 10;
		}
		else
		{
			v3 = E (G->self)->origin;
			v7 = qc::DW_Yaw (i * 15.0f) * next;
			v3 = v3 + v7;
			Ent (sct).set (&qfields::velocity, (v3 - E (sct)->origin) * 10.0f);
			// sct.alpha = seen;
			Ent (sct).set (&qfields::alpha, seen);
			// sct = nx;
		}
		sct = nx;
		// i = i + 1;
		i = i + 1.0f;
	}
	// }
	// if(seen < 0.1)
	if (seen < 0.100000001f)
	{
		// remove(self);
		bi::remove (G->self);
		// return;
		return;
	}
	// if(e >= 0.3 && e < total) { DW_HellRing(self.origin, min(self.count, now) - 17, max(self.count, now) + 17, r.dmg); }
	if ((e >= 0.300000012f) && (e < total))
	{
		t0 = qbi::min_ (E (G->self)->count, now) - 17.0f;
		t3 = QI (qbi::max_ (E (G->self)->count, now) + 17.0f);
		qc::DW_HellRing (E (G->self)->origin, t0, QF (t3), r_dmg);
	}
	// self.count = now;
	game::self ().set (&qfields::count, now);
	// };
}

// dwell/dw_bosses.qc:962
void DW_HellStart (Ent self, float row)
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_HellStart);
	[[maybe_unused]] float r_dmg;
	float r_flag, each, ternary_77515, ternary_77516, ternary_77517, t0, t1, t2, t3;
	int p, ternary, t;
	glm::vec3 v0, v1, v2, v3, v4, v5;
	// dw_hell_row r = DW_HELL[row];
	t0 = row * 11.0f;
	v3.x = (qc::ArrayGet_DW_HELL (t0), F (OFS_RETURN));
	v3.y = (qc::ArrayGet_DW_HELL (t0 + 1.0f), F (OFS_RETURN));
	v3.z = (qc::ArrayGet_DW_HELL (t0 + 2.0f), F (OFS_RETURN));
	v4.x = (qc::ArrayGet_DW_HELL (t0 + 3.0f), F (OFS_RETURN));
	v4.y = (qc::ArrayGet_DW_HELL (t0 + 4.0f), F (OFS_RETURN));
	v4.z = (qc::ArrayGet_DW_HELL (t0 + 5.0f), F (OFS_RETURN));
	v5.x = (qc::ArrayGet_DW_HELL (t0 + 6.0f), F (OFS_RETURN));
	v5.y = (qc::ArrayGet_DW_HELL (t0 + 7.0f), F (OFS_RETURN));
	v5.z = (qc::ArrayGet_DW_HELL (t0 + 8.0f), F (OFS_RETURN));
	t1 = (qc::ArrayGet_DW_HELL (t0 + 9.0f), F (OFS_RETURN));
	t2 = (qc::ArrayGet_DW_HELL (t0 + 10.0f), F (OFS_RETURN));
	v0 = v3;
	v1 = v4;
	v2 = v5;
	r_dmg = t1;
	r_flag = t2;
	// float each = r.kind == DW_HK_LINE || r.kind == DW_HK_TWOLINES || r.kind == DW_HK_BARRAGE;
	t0 = (v0.y == G->TRUE_) || (v0.y == G->VR_ATT_DAGGER_);
	t3 = v0.y == G->QVR_HS_RIGHT_HIP_HOLSTER_;
	each = t0 || t3;
	// entity p = each ? find(world, classname, "player") : world;
	if (each != 0.0f)
	{
		t0 = bi::find (G->world, fld::classname, qstr::player).bits ();
		ternary = QI (t0);
	}
	else
	{
		ternary = G->world.ofs ();
	}
	p = ternary;
	// if(!each || (p.health > 0 && p.deadflag == DEAD_NO))
	do
	{
		frame.loop ();
		t0 = !each;
		if (!QI (t0))
		{
			t3 = E (p)->health > 0.0f && E (p)->deadflag == G->cVR_OffHand;
		}
		if (t0 || t3)
		{
			// entity t = spawn();
			t = bi::spawn ().ofs ();
			// t.classname = "dw_helltask";
			Ent (t).set (&qfields::classname, qstr::dw_helltask);
			// t.owner = self;
			Ent (t).set (&qfields::owner, self);
			// t.dw_row = row;
			Ent (t).set (&qfields::dw_row, row);
			// setorigin(t, self.origin);
			bi::setorigin (Ent (t), self->origin);
			// t.enemy = p;
			Ent (t).set (&qfields::enemy, Ent (p));
			// t.oldorigin = p.origin;
			Ent (t).set (&qfields::oldorigin, E (p)->origin);
			// t.cnt = r.n;
			Ent (t).set (&qfields::cnt, v1.y);
			// t.count = r.a;
			Ent (t).set (&qfields::count, v0.z);
			// if(r.kind == DW_HK_SPIRAL) // (its steps round from a to b, Dwell's count)
			if (v0.y == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
			{
				// t.cnt = r.flag ? (r.b > r.a ? r.b - r.a : 48 - r.a + r.b) : (r.a < r.b ? r.a + 48 - r.b : r.a - r.b);
				if (r_flag != 0.0f)
				{
					if (v1.x > v0.z)
					{
						ternary_77515 = v1.x - v0.z;
					}
					else
					{
						ternary_77515 = (48.0f - v0.z) + v1.x;
					}
					ternary_77516 = ternary_77515;
				}
				else
				{
					if (v0.z < v1.x)
					{
						ternary_77517 = (v0.z + 48.0f) - v1.x;
					}
					else
					{
						ternary_77517 = v0.z - v1.x;
					}
					ternary_77516 = ternary_77517;
				}
				Ent (t).set (&qfields::cnt, ternary_77516);
			}
			// t.dw_r0 = time + r.delay;
			Ent (t).set (&qfields::dw_r0, G->time + v2.y);
			// t.think = dw_hell_tick;
			Ent (t).set (&qfields::think, G->dw_hell_tick);
			// t.nextthink = time + r.delay;
			t3 = QF (QCPP_ADDRESS (t, fld::nextthink, 832878));
			QCPP_STOREP (QI (t3), QI (G->time + v2.y));
		}
		// if(!each) { return; }
		if (!QI (each))
		{
			return;
		}
		// p = find(p, classname, "player");
		p = bi::find (Ent (p), fld::classname, qstr::player).ofs ();
		// if(!p) { return; }
	} while (p);
}

// dwell/dw_bosses.qc:994
void dw_bullethell_use (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::dw_bullethell_use);
	[[maybe_unused]] float r_dmg;
	[[maybe_unused]] float r_flag;
	float s, ternary, i, t0, t1, t2;
	[[maybe_unused]] glm::vec3 v4;
	[[maybe_unused]] glm::vec3 v5;
	glm::vec3 v0, v3;
	// float s = self.style ? self.style : 1 + floor(random() * 6.99);
	if (self->style != 0.0f)
	{
		ternary = self->style;
	}
	else
	{
		ternary = 1.0f + qbi::floor (qbi::random () * 6.98999977f);
	}
	s = ternary;
	// for(i = 0; i < DW_HELL_N; i++)
	i = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(i < G->SVC_FOUNDSECRET_))
			break;
		// dw_hell_row r = DW_HELL[i];
		t0 = i * 11.0f;
		v3.x = (qc::ArrayGet_DW_HELL (t0), F (OFS_RETURN));
		v3.y = (qc::ArrayGet_DW_HELL (t0 + 1.0f), F (OFS_RETURN));
		v3.z = (qc::ArrayGet_DW_HELL (t0 + 2.0f), F (OFS_RETURN));
		v4.x = (qc::ArrayGet_DW_HELL (t0 + 3.0f), F (OFS_RETURN));
		v4.y = (qc::ArrayGet_DW_HELL (t0 + 4.0f), F (OFS_RETURN));
		v4.z = (qc::ArrayGet_DW_HELL (t0 + 5.0f), F (OFS_RETURN));
		v5.x = (qc::ArrayGet_DW_HELL (t0 + 6.0f), F (OFS_RETURN));
		v5.y = (qc::ArrayGet_DW_HELL (t0 + 7.0f), F (OFS_RETURN));
		v5.z = (qc::ArrayGet_DW_HELL (t0 + 8.0f), F (OFS_RETURN));
		t1 = (qc::ArrayGet_DW_HELL (t0 + 9.0f), F (OFS_RETURN));
		t2 = (qc::ArrayGet_DW_HELL (t0 + 10.0f), F (OFS_RETURN));
		v0 = v3;
		r_dmg = t1;
		r_flag = t2;
		// if(r.style == s) { DW_HellStart(i); }
		if (v0.x == s)
		{
			qc::DW_HellStart (self, i);
		}
		// }
		i = i + 1.0f;
	}
	// };
}

/*dw:QUAKED target_bullethell (.5 .5 .5) (-8 -8 -8) (8 8 8)
Dwell: used, a bullet-hell pattern out from it.
style: 0 random (1-7), 1 a line at each player, 2 two lines, 3 ring, 4 two spirals, 5 moving wheel, 6 rocket barrage, 7 pulse, 8 Dwell's program A
*/
// dwell/dw_bosses.qc:1009
void dw_target_bullethell (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::dw_target_bullethell);
	float t0;
	// if(!DW_Data()) { remove(self); return; }
	t0 = qc::DW_Data ();
	if (!QI (t0))
	{
		bi::remove (self);
		return;
	}
	// precache_model(DW_HELL_MDL);
	bi::precache_model (Str (G->DW_HELL_MDL_));
	// precache_model("progs/e2/hell_rocket.mdl");
	bi::precache_model (qstr::progs_e2_hell_rocket_mdl);
	// precache_model("progs/e2/marker.mdl");
	bi::precache_model (qstr::progs_e2_marker_mdl);
	// self.use = dw_bullethell_use;
	self.set (&qfields::use, G->dw_bullethell_use);
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ArrayGet_DW_HELL ()
{
	float* const qg = qcvm->globals;
	qc::ArrayGet_DW_HELL (F (OFS_PARM0));
}
void dw_d1_missile ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::dw_d1_missile (game::self (), F (OFS_PARM0), F (OFS_PARM1));
}
void dw_d1_strafe ()
{
	float* const qg = qcvm->globals;
	qc::dw_d1_strafe (game::self (), F (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void dw_d1_run ()
{
	float* const qg = qcvm->globals;
	qc::dw_d1_run ();
	QCPP_DONEG ();
}
void dw_d1_bigev ()
{
	float* const qg = qcvm->globals;
	qc::dw_d1_bigev (game::self ());
	QCPP_DONEG ();
}
void dw_d1_sideev ()
{
	float* const qg = qcvm->globals;
	qc::dw_d1_sideev (game::self ());
	QCPP_DONEG ();
}
void dw_d1_sidenext ()
{
	float* const qg = qcvm->globals;
	qc::dw_d1_sidenext ();
	QCPP_DONEG ();
}
void dw_d1_side ()
{
	float* const qg = qcvm->globals;
	qc::dw_d1_side ();
	QCPP_DONEG ();
}
void dw_d1_attack ()
{
	float* const qg = qcvm->globals;
	qc::dw_d1_attack ();
	QCPP_DONEG ();
}
void dw_d1_check ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::dw_d1_check (game::self ());
}
void dw_d1_channel ()
{
	float* const qg = qcvm->globals;
	qc::dw_d1_channel ();
	QCPP_DONEG ();
}
void dw_d1_wake ()
{
	float* const qg = qcvm->globals;
	qc::dw_d1_wake ();
	QCPP_DONEG ();
}
void dw_d1_survive ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::dw_d1_survive ();
}
void dw_d1_deathev ()
{
	float* const qg = qcvm->globals;
	qc::dw_d1_deathev (game::self ());
	QCPP_DONEG ();
}
void dw_d1_die ()
{
	float* const qg = qcvm->globals;
	qc::dw_d1_die ();
	QCPP_DONEG ();
}
void dw_d1_pain ()
{
	float* const qg = qcvm->globals;
	qc::dw_d1_pain (game::self (), Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void dw_d1_walk ()
{
	float* const qg = qcvm->globals;
	qc::dw_d1_walk ();
	QCPP_DONEG ();
}
void dw_monster_d1boss ()
{
	float* const qg = qcvm->globals;
	qc::dw_monster_d1boss ();
	QCPP_DONEG ();
}
void dw_d2_head ()
{
	float* const qg = qcvm->globals;
	qc::dw_d2_head (game::self ());
	QCPP_DONEG ();
}
void dw_d2_nextcorner ()
{
	float* const qg = qcvm->globals;
	qc::dw_d2_nextcorner (game::self ());
	QCPP_DONEG ();
}
void dw_d2_turn ()
{
	float* const qg = qcvm->globals;
	qc::dw_d2_turn (game::self (), F (OFS_PARM0));
	QCPP_DONEG ();
}
void DW_SwarmShot ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::DW_SwarmShot (game::self (), QV (OFS_PARM0), QV (OFS_PARM1), F (OFS_PARM2), F (OFS_PARM3)).ofs ();
}
void dw_d2_swarm ()
{
	float* const qg = qcvm->globals;
	qc::dw_d2_swarm (game::self ());
	QCPP_DONEG ();
}
void dw_d2_fly ()
{
	float* const qg = qcvm->globals;
	qc::dw_d2_fly (game::self ());
	QCPP_DONEG ();
}
void dw_d2_pushout ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::dw_d2_pushout (game::self (), Ent (I (OFS_PARM0)), QV (OFS_PARM1));
}
void dw_d2_freeplayers ()
{
	float* const qg = qcvm->globals;
	qc::dw_d2_freeplayers (game::self ());
	QCPP_DONEG ();
}
void dw_d2_think ()
{
	float* const qg = qcvm->globals;
	qc::dw_d2_think (game::self ());
	QCPP_DONEG ();
}
void DW_D2_FightBox ()
{
	float* const qg = qcvm->globals;
	qc::DW_D2_FightBox (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void dw_d2_wake ()
{
	float* const qg = qcvm->globals;
	qc::dw_d2_wake (game::self ());
	QCPP_DONEG ();
}
void dw_d2_intro ()
{
	float* const qg = qcvm->globals;
	qc::dw_d2_intro (game::self ());
	QCPP_DONEG ();
}
void dw_d2_survive ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::dw_d2_survive ();
}
void dw_d2_deathev ()
{
	float* const qg = qcvm->globals;
	qc::dw_d2_deathev (game::self ());
	QCPP_DONEG ();
}
void dw_d2_dead ()
{
	float* const qg = qcvm->globals;
	qc::dw_d2_dead ();
	QCPP_DONEG ();
}
void dw_d2_die ()
{
	float* const qg = qcvm->globals;
	qc::dw_d2_die ();
	QCPP_DONEG ();
}
void dw_monster_d2boss ()
{
	float* const qg = qcvm->globals;
	qc::dw_monster_d2boss (game::self ());
	QCPP_DONEG ();
}
void dw_killboss_use ()
{
	float* const qg = qcvm->globals;
	qc::dw_killboss_use (game::self ());
	QCPP_DONEG ();
}
void dw_trigger_killboss ()
{
	float* const qg = qcvm->globals;
	qc::dw_trigger_killboss (game::self ());
	QCPP_DONEG ();
}
void DW_HellHit ()
{
	float* const qg = qcvm->globals;
	qc::DW_HellHit (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), Ent (I (OFS_PARM2)), F (OFS_PARM3));
	QCPP_DONEG ();
}
void dw_hb_fade ()
{
	float* const qg = qcvm->globals;
	qc::dw_hb_fade (game::self ());
	QCPP_DONEG ();
}
void dw_hb_resume ()
{
	float* const qg = qcvm->globals;
	qc::dw_hb_resume (game::self ());
	QCPP_DONEG ();
}
void dw_hb_touch ()
{
	float* const qg = qcvm->globals;
	qc::dw_hb_touch ();
	QCPP_DONEG ();
}
void DW_HellShot ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::DW_HellShot (game::self (), QV (OFS_PARM0), QV (OFS_PARM1), F (OFS_PARM2), F (OFS_PARM3), F (OFS_PARM4))
	                     .ofs ();
}
void DW_HellPiece ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::DW_HellPiece (game::self (), QV (OFS_PARM0)).ofs ();
}
void DW_HellRing ()
{
	float* const qg = qcvm->globals;
	qc::DW_HellRing (QV (OFS_PARM0), F (OFS_PARM1), F (OFS_PARM2), F (OFS_PARM3));
	QCPP_DONEG ();
}
void DW_PulseRadius ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::DW_PulseRadius (F (OFS_PARM0), F (OFS_PARM1), F (OFS_PARM2), F (OFS_PARM3), F (OFS_PARM4), F (OFS_PARM5));
}
void dw_hell_wheelshot ()
{
	float* const qg = qcvm->globals;
	qc::dw_hell_wheelshot (game::self ());
	QCPP_DONEG ();
}
void dw_hell_tick ()
{
	float* const qg = qcvm->globals;
	qc::dw_hell_tick ();
	QCPP_DONEG ();
}
void DW_HellStart ()
{
	float* const qg = qcvm->globals;
	qc::DW_HellStart (game::self (), F (OFS_PARM0));
	QCPP_DONEG ();
}
void dw_bullethell_use ()
{
	float* const qg = qcvm->globals;
	qc::dw_bullethell_use (game::self ());
	QCPP_DONEG ();
}
void dw_target_bullethell ()
{
	float* const qg = qcvm->globals;
	qc::dw_target_bullethell (game::self ());
	QCPP_DONEG ();
}
} // namespace qct
