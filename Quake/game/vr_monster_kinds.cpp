// vr_monster_kinds.cpp -- the game code of QuakeC's vr_monster_kinds.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/vr.h"
#include "gview/vr_monster_kinds.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace g
{
constexpr int VR_MONSTER_KINDS_ = 12481;
} // namespace g
namespace fld
{
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_MonsterKind_Row = 2962;
constexpr int VR_MonsterKind_DataHere = 2963;
constexpr int VR_MonsterKinds_Helper = 2964;
constexpr int VR_MonsterKinds_Unclassified = 2965;
constexpr int VR_MonsterKinds_AllClassified = 2966;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm ad {57158}; // "ad_"
constexpr game::StrImm bounds_check_failed_0_g_g {76598}; // "bounds check failed (0 <= %g < %g is false)\n"
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm monster {57159}; // "monster_"
constexpr game::StrImm monster_add_to_counter {57136}; // "monster_add_to_counter"
constexpr game::StrImm monster_base_enforcer {57157}; // "monster_base_enforcer"
constexpr game::StrImm monster_bbox {57142}; // "monster_bbox"
constexpr game::StrImm monster_check_gib {57143}; // "monster_check_gib"
constexpr game::StrImm monster_check_remove_corpse {57138}; // "monster_check_remove_corpse"
constexpr game::StrImm monster_deadbody_check {57144}; // "monster_deadbody_check"
constexpr game::StrImm monster_death_postcheck {57145}; // "monster_death_postcheck"
constexpr game::StrImm monster_death_precheck {57146}; // "monster_death_precheck"
constexpr game::StrImm monster_death_use {57139}; // "monster_death_use"
constexpr game::StrImm monster_eidolon_wavetrig {57154}; // "monster_eidolon_wavetrig"
constexpr game::StrImm monster_gibrandomizer {57156}; // "monster_gibrandomizer"
constexpr game::StrImm monster_icegolem_wavetrig {57155}; // "monster_icegolem_wavetrig"
constexpr game::StrImm monster_idle_sound {57147}; // "monster_idle_sound"
constexpr game::StrImm monster_kinds_s_is_not_classified {57160}; // "monster kinds: %s is not classified: a kind row of vr_mon..."
constexpr game::StrImm monster_liquid_check {57148}; // "monster_liquid_check"
constexpr game::StrImm monster_ogre_real {57140}; // "monster_ogre_real"
constexpr game::StrImm monster_sightsound {57149}; // "monster_sightsound"
constexpr game::StrImm monster_spawn {57150}; // "monster_spawn"
constexpr game::StrImm monster_spawndelay {57151}; // "monster_spawndelay"
constexpr game::StrImm monster_spawnflag_remove_corpse {57135}; // "monster_SPAWNFLAG_REMOVE_CORPSE"
constexpr game::StrImm monster_start {57152}; // "monster_start"
constexpr game::StrImm monster_targets {57153}; // "monster_targets"
constexpr game::StrImm monster_throwgib {57141}; // "monster_ThrowGib"
constexpr game::StrImm monster_use {57137}; // "monster_use"
constexpr game::StrImm precache {57134}; // "_precache"
} // namespace qstr
using game::FnFrame;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// vr_monster_kinds.qc:39
void ArrayGet_VR_MONSTER_KINDS (float __indexg)
{
	QCPP_ENTERF (24844);
	// {
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 452.0f)
		{
			if (__indexg < 226.0f)
			{
				if (__indexg < 113.0f)
				{
					if (__indexg < 57.0f)
					{
						if (__indexg < 29.0f)
						{
							if (__indexg < 15.0f)
							{
								if (__indexg < 8.0f)
								{
									if (__indexg < 4.0f)
									{
										if (__indexg < 1.0f)
										{
											QCPP_RETURNG (g::VR_MONSTER_KINDS_);
											return;
										}
										if (__indexg < 2.0f)
										{
											QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 1);
											return;
										}
										if (__indexg < 3.0f)
										{
											QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 2);
											return;
										}
									}
									if (__indexg < 4.0f)
									{
										QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 3);
										return;
									}
									if (__indexg < 5.0f)
									{
										QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 4);
										return;
									}
									if (__indexg < 6.0f)
									{
										QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 5);
										return;
									}
									if (__indexg < 7.0f)
									{
										QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 6);
										return;
									}
								}
								if (__indexg < 11.0f)
								{
									if (__indexg < 8.0f)
									{
										QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 7);
										return;
									}
									if (__indexg < 9.0f)
									{
										QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 8);
										return;
									}
									if (__indexg < 10.0f)
									{
										QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 9);
										return;
									}
								}
								if (__indexg < 11.0f)
								{
									QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 10);
									return;
								}
								if (__indexg < 12.0f)
								{
									QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 11);
									return;
								}
								if (__indexg < 13.0f)
								{
									QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 12);
									return;
								}
								if (__indexg < 14.0f)
								{
									QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 13);
									return;
								}
							}
							if (__indexg < 22.0f)
							{
								if (__indexg < 18.0f)
								{
									if (__indexg < 15.0f)
									{
										QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 14);
										return;
									}
									if (__indexg < 16.0f)
									{
										QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 15);
										return;
									}
									if (__indexg < 17.0f)
									{
										QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 16);
										return;
									}
								}
								if (__indexg < 18.0f)
								{
									QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 17);
									return;
								}
								if (__indexg < 19.0f)
								{
									QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 18);
									return;
								}
								if (__indexg < 20.0f)
								{
									QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 19);
									return;
								}
								if (__indexg < 21.0f)
								{
									QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 20);
									return;
								}
							}
							if (__indexg < 25.0f)
							{
								if (__indexg < 22.0f)
								{
									QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 21);
									return;
								}
								if (__indexg < 23.0f)
								{
									QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 22);
									return;
								}
								if (__indexg < 24.0f)
								{
									QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 23);
									return;
								}
							}
							if (__indexg < 25.0f)
							{
								QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 24);
								return;
							}
							if (__indexg < 26.0f)
							{
								QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 25);
								return;
							}
							if (__indexg < 27.0f)
							{
								QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 26);
								return;
							}
							if (__indexg < 28.0f)
							{
								QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 27);
								return;
							}
						}
						if (__indexg < 43.0f)
						{
							if (__indexg < 36.0f)
							{
								if (__indexg < 32.0f)
								{
									if (__indexg < 29.0f)
									{
										QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 28);
										return;
									}
									if (__indexg < 30.0f)
									{
										QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 29);
										return;
									}
									if (__indexg < 31.0f)
									{
										QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 30);
										return;
									}
								}
								if (__indexg < 32.0f)
								{
									QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 31);
									return;
								}
								if (__indexg < 33.0f)
								{
									QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 32);
									return;
								}
								if (__indexg < 34.0f)
								{
									QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 33);
									return;
								}
								if (__indexg < 35.0f)
								{
									QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 34);
									return;
								}
							}
							if (__indexg < 39.0f)
							{
								if (__indexg < 36.0f)
								{
									QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 35);
									return;
								}
								if (__indexg < 37.0f)
								{
									QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 36);
									return;
								}
								if (__indexg < 38.0f)
								{
									QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 37);
									return;
								}
							}
							if (__indexg < 39.0f)
							{
								QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 38);
								return;
							}
							if (__indexg < 40.0f)
							{
								QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 39);
								return;
							}
							if (__indexg < 41.0f)
							{
								QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 40);
								return;
							}
							if (__indexg < 42.0f)
							{
								QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 41);
								return;
							}
						}
						if (__indexg < 50.0f)
						{
							if (__indexg < 46.0f)
							{
								if (__indexg < 43.0f)
								{
									QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 42);
									return;
								}
								if (__indexg < 44.0f)
								{
									QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 43);
									return;
								}
								if (__indexg < 45.0f)
								{
									QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 44);
									return;
								}
							}
							if (__indexg < 46.0f)
							{
								QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 45);
								return;
							}
							if (__indexg < 47.0f)
							{
								QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 46);
								return;
							}
							if (__indexg < 48.0f)
							{
								QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 47);
								return;
							}
							if (__indexg < 49.0f)
							{
								QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 48);
								return;
							}
						}
						if (__indexg < 53.0f)
						{
							if (__indexg < 50.0f)
							{
								QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 49);
								return;
							}
							if (__indexg < 51.0f)
							{
								QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 50);
								return;
							}
							if (__indexg < 52.0f)
							{
								QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 51);
								return;
							}
						}
						if (__indexg < 53.0f)
						{
							QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 52);
							return;
						}
						if (__indexg < 54.0f)
						{
							QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 53);
							return;
						}
						if (__indexg < 55.0f)
						{
							QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 54);
							return;
						}
						if (__indexg < 56.0f)
						{
							QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 55);
							return;
						}
					}
					if (__indexg < 85.0f)
					{
						if (__indexg < 71.0f)
						{
							if (__indexg < 64.0f)
							{
								if (__indexg < 60.0f)
								{
									if (__indexg < 57.0f)
									{
										QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 56);
										return;
									}
									if (__indexg < 58.0f)
									{
										QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 57);
										return;
									}
									if (__indexg < 59.0f)
									{
										QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 58);
										return;
									}
								}
								if (__indexg < 60.0f)
								{
									QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 59);
									return;
								}
								if (__indexg < 61.0f)
								{
									QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 60);
									return;
								}
								if (__indexg < 62.0f)
								{
									QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 61);
									return;
								}
								if (__indexg < 63.0f)
								{
									QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 62);
									return;
								}
							}
							if (__indexg < 67.0f)
							{
								if (__indexg < 64.0f)
								{
									QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 63);
									return;
								}
								if (__indexg < 65.0f)
								{
									QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 64);
									return;
								}
								if (__indexg < 66.0f)
								{
									QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 65);
									return;
								}
							}
							if (__indexg < 67.0f)
							{
								QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 66);
								return;
							}
							if (__indexg < 68.0f)
							{
								QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 67);
								return;
							}
							if (__indexg < 69.0f)
							{
								QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 68);
								return;
							}
							if (__indexg < 70.0f)
							{
								QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 69);
								return;
							}
						}
						if (__indexg < 78.0f)
						{
							if (__indexg < 74.0f)
							{
								if (__indexg < 71.0f)
								{
									QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 70);
									return;
								}
								if (__indexg < 72.0f)
								{
									QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 71);
									return;
								}
								if (__indexg < 73.0f)
								{
									QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 72);
									return;
								}
							}
							if (__indexg < 74.0f)
							{
								QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 73);
								return;
							}
							if (__indexg < 75.0f)
							{
								QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 74);
								return;
							}
							if (__indexg < 76.0f)
							{
								QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 75);
								return;
							}
							if (__indexg < 77.0f)
							{
								QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 76);
								return;
							}
						}
						if (__indexg < 81.0f)
						{
							if (__indexg < 78.0f)
							{
								QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 77);
								return;
							}
							if (__indexg < 79.0f)
							{
								QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 78);
								return;
							}
							if (__indexg < 80.0f)
							{
								QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 79);
								return;
							}
						}
						if (__indexg < 81.0f)
						{
							QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 80);
							return;
						}
						if (__indexg < 82.0f)
						{
							QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 81);
							return;
						}
						if (__indexg < 83.0f)
						{
							QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 82);
							return;
						}
						if (__indexg < 84.0f)
						{
							QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 83);
							return;
						}
					}
					if (__indexg < 99.0f)
					{
						if (__indexg < 92.0f)
						{
							if (__indexg < 88.0f)
							{
								if (__indexg < 85.0f)
								{
									QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 84);
									return;
								}
								if (__indexg < 86.0f)
								{
									QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 85);
									return;
								}
								if (__indexg < 87.0f)
								{
									QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 86);
									return;
								}
							}
							if (__indexg < 88.0f)
							{
								QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 87);
								return;
							}
							if (__indexg < 89.0f)
							{
								QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 88);
								return;
							}
							if (__indexg < 90.0f)
							{
								QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 89);
								return;
							}
							if (__indexg < 91.0f)
							{
								QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 90);
								return;
							}
						}
						if (__indexg < 95.0f)
						{
							if (__indexg < 92.0f)
							{
								QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 91);
								return;
							}
							if (__indexg < 93.0f)
							{
								QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 92);
								return;
							}
							if (__indexg < 94.0f)
							{
								QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 93);
								return;
							}
						}
						if (__indexg < 95.0f)
						{
							QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 94);
							return;
						}
						if (__indexg < 96.0f)
						{
							QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 95);
							return;
						}
						if (__indexg < 97.0f)
						{
							QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 96);
							return;
						}
						if (__indexg < 98.0f)
						{
							QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 97);
							return;
						}
					}
					if (__indexg < 106.0f)
					{
						if (__indexg < 102.0f)
						{
							if (__indexg < 99.0f)
							{
								QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 98);
								return;
							}
							if (__indexg < 100.0f)
							{
								QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 99);
								return;
							}
							if (__indexg < 101.0f)
							{
								QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 100);
								return;
							}
						}
						if (__indexg < 102.0f)
						{
							QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 101);
							return;
						}
						if (__indexg < 103.0f)
						{
							QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 102);
							return;
						}
						if (__indexg < 104.0f)
						{
							QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 103);
							return;
						}
						if (__indexg < 105.0f)
						{
							QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 104);
							return;
						}
					}
					if (__indexg < 109.0f)
					{
						if (__indexg < 106.0f)
						{
							QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 105);
							return;
						}
						if (__indexg < 107.0f)
						{
							QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 106);
							return;
						}
						if (__indexg < 108.0f)
						{
							QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 107);
							return;
						}
					}
					if (__indexg < 109.0f)
					{
						QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 108);
						return;
					}
					if (__indexg < 110.0f)
					{
						QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 109);
						return;
					}
					if (__indexg < 111.0f)
					{
						QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 110);
						return;
					}
					if (__indexg < 112.0f)
					{
						QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 111);
						return;
					}
				}
				if (__indexg < 169.0f)
				{
					if (__indexg < 141.0f)
					{
						if (__indexg < 127.0f)
						{
							if (__indexg < 120.0f)
							{
								if (__indexg < 116.0f)
								{
									if (__indexg < 113.0f)
									{
										QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 112);
										return;
									}
									if (__indexg < 114.0f)
									{
										QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 113);
										return;
									}
									if (__indexg < 115.0f)
									{
										QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 114);
										return;
									}
								}
								if (__indexg < 116.0f)
								{
									QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 115);
									return;
								}
								if (__indexg < 117.0f)
								{
									QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 116);
									return;
								}
								if (__indexg < 118.0f)
								{
									QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 117);
									return;
								}
								if (__indexg < 119.0f)
								{
									QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 118);
									return;
								}
							}
							if (__indexg < 123.0f)
							{
								if (__indexg < 120.0f)
								{
									QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 119);
									return;
								}
								if (__indexg < 121.0f)
								{
									QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 120);
									return;
								}
								if (__indexg < 122.0f)
								{
									QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 121);
									return;
								}
							}
							if (__indexg < 123.0f)
							{
								QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 122);
								return;
							}
							if (__indexg < 124.0f)
							{
								QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 123);
								return;
							}
							if (__indexg < 125.0f)
							{
								QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 124);
								return;
							}
							if (__indexg < 126.0f)
							{
								QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 125);
								return;
							}
						}
						if (__indexg < 134.0f)
						{
							if (__indexg < 130.0f)
							{
								if (__indexg < 127.0f)
								{
									QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 126);
									return;
								}
								if (__indexg < 128.0f)
								{
									QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 127);
									return;
								}
								if (__indexg < 129.0f)
								{
									QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 128);
									return;
								}
							}
							if (__indexg < 130.0f)
							{
								QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 129);
								return;
							}
							if (__indexg < 131.0f)
							{
								QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 130);
								return;
							}
							if (__indexg < 132.0f)
							{
								QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 131);
								return;
							}
							if (__indexg < 133.0f)
							{
								QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 132);
								return;
							}
						}
						if (__indexg < 137.0f)
						{
							if (__indexg < 134.0f)
							{
								QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 133);
								return;
							}
							if (__indexg < 135.0f)
							{
								QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 134);
								return;
							}
							if (__indexg < 136.0f)
							{
								QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 135);
								return;
							}
						}
						if (__indexg < 137.0f)
						{
							QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 136);
							return;
						}
						if (__indexg < 138.0f)
						{
							QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 137);
							return;
						}
						if (__indexg < 139.0f)
						{
							QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 138);
							return;
						}
						if (__indexg < 140.0f)
						{
							QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 139);
							return;
						}
					}
					if (__indexg < 155.0f)
					{
						if (__indexg < 148.0f)
						{
							if (__indexg < 144.0f)
							{
								if (__indexg < 141.0f)
								{
									QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 140);
									return;
								}
								if (__indexg < 142.0f)
								{
									QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 141);
									return;
								}
								if (__indexg < 143.0f)
								{
									QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 142);
									return;
								}
							}
							if (__indexg < 144.0f)
							{
								QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 143);
								return;
							}
							if (__indexg < 145.0f)
							{
								QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 144);
								return;
							}
							if (__indexg < 146.0f)
							{
								QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 145);
								return;
							}
							if (__indexg < 147.0f)
							{
								QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 146);
								return;
							}
						}
						if (__indexg < 151.0f)
						{
							if (__indexg < 148.0f)
							{
								QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 147);
								return;
							}
							if (__indexg < 149.0f)
							{
								QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 148);
								return;
							}
							if (__indexg < 150.0f)
							{
								QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 149);
								return;
							}
						}
						if (__indexg < 151.0f)
						{
							QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 150);
							return;
						}
						if (__indexg < 152.0f)
						{
							QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 151);
							return;
						}
						if (__indexg < 153.0f)
						{
							QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 152);
							return;
						}
						if (__indexg < 154.0f)
						{
							QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 153);
							return;
						}
					}
					if (__indexg < 162.0f)
					{
						if (__indexg < 158.0f)
						{
							if (__indexg < 155.0f)
							{
								QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 154);
								return;
							}
							if (__indexg < 156.0f)
							{
								QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 155);
								return;
							}
							if (__indexg < 157.0f)
							{
								QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 156);
								return;
							}
						}
						if (__indexg < 158.0f)
						{
							QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 157);
							return;
						}
						if (__indexg < 159.0f)
						{
							QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 158);
							return;
						}
						if (__indexg < 160.0f)
						{
							QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 159);
							return;
						}
						if (__indexg < 161.0f)
						{
							QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 160);
							return;
						}
					}
					if (__indexg < 165.0f)
					{
						if (__indexg < 162.0f)
						{
							QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 161);
							return;
						}
						if (__indexg < 163.0f)
						{
							QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 162);
							return;
						}
						if (__indexg < 164.0f)
						{
							QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 163);
							return;
						}
					}
					if (__indexg < 165.0f)
					{
						QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 164);
						return;
					}
					if (__indexg < 166.0f)
					{
						QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 165);
						return;
					}
					if (__indexg < 167.0f)
					{
						QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 166);
						return;
					}
					if (__indexg < 168.0f)
					{
						QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 167);
						return;
					}
				}
				if (__indexg < 197.0f)
				{
					if (__indexg < 183.0f)
					{
						if (__indexg < 176.0f)
						{
							if (__indexg < 172.0f)
							{
								if (__indexg < 169.0f)
								{
									QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 168);
									return;
								}
								if (__indexg < 170.0f)
								{
									QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 169);
									return;
								}
								if (__indexg < 171.0f)
								{
									QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 170);
									return;
								}
							}
							if (__indexg < 172.0f)
							{
								QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 171);
								return;
							}
							if (__indexg < 173.0f)
							{
								QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 172);
								return;
							}
							if (__indexg < 174.0f)
							{
								QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 173);
								return;
							}
							if (__indexg < 175.0f)
							{
								QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 174);
								return;
							}
						}
						if (__indexg < 179.0f)
						{
							if (__indexg < 176.0f)
							{
								QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 175);
								return;
							}
							if (__indexg < 177.0f)
							{
								QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 176);
								return;
							}
							if (__indexg < 178.0f)
							{
								QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 177);
								return;
							}
						}
						if (__indexg < 179.0f)
						{
							QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 178);
							return;
						}
						if (__indexg < 180.0f)
						{
							QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 179);
							return;
						}
						if (__indexg < 181.0f)
						{
							QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 180);
							return;
						}
						if (__indexg < 182.0f)
						{
							QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 181);
							return;
						}
					}
					if (__indexg < 190.0f)
					{
						if (__indexg < 186.0f)
						{
							if (__indexg < 183.0f)
							{
								QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 182);
								return;
							}
							if (__indexg < 184.0f)
							{
								QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 183);
								return;
							}
							if (__indexg < 185.0f)
							{
								QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 184);
								return;
							}
						}
						if (__indexg < 186.0f)
						{
							QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 185);
							return;
						}
						if (__indexg < 187.0f)
						{
							QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 186);
							return;
						}
						if (__indexg < 188.0f)
						{
							QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 187);
							return;
						}
						if (__indexg < 189.0f)
						{
							QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 188);
							return;
						}
					}
					if (__indexg < 193.0f)
					{
						if (__indexg < 190.0f)
						{
							QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 189);
							return;
						}
						if (__indexg < 191.0f)
						{
							QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 190);
							return;
						}
						if (__indexg < 192.0f)
						{
							QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 191);
							return;
						}
					}
					if (__indexg < 193.0f)
					{
						QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 192);
						return;
					}
					if (__indexg < 194.0f)
					{
						QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 193);
						return;
					}
					if (__indexg < 195.0f)
					{
						QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 194);
						return;
					}
					if (__indexg < 196.0f)
					{
						QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 195);
						return;
					}
				}
				if (__indexg < 211.0f)
				{
					if (__indexg < 204.0f)
					{
						if (__indexg < 200.0f)
						{
							if (__indexg < 197.0f)
							{
								QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 196);
								return;
							}
							if (__indexg < 198.0f)
							{
								QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 197);
								return;
							}
							if (__indexg < 199.0f)
							{
								QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 198);
								return;
							}
						}
						if (__indexg < 200.0f)
						{
							QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 199);
							return;
						}
						if (__indexg < 201.0f)
						{
							QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 200);
							return;
						}
						if (__indexg < 202.0f)
						{
							QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 201);
							return;
						}
						if (__indexg < 203.0f)
						{
							QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 202);
							return;
						}
					}
					if (__indexg < 207.0f)
					{
						if (__indexg < 204.0f)
						{
							QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 203);
							return;
						}
						if (__indexg < 205.0f)
						{
							QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 204);
							return;
						}
						if (__indexg < 206.0f)
						{
							QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 205);
							return;
						}
					}
					if (__indexg < 207.0f)
					{
						QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 206);
						return;
					}
					if (__indexg < 208.0f)
					{
						QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 207);
						return;
					}
					if (__indexg < 209.0f)
					{
						QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 208);
						return;
					}
					if (__indexg < 210.0f)
					{
						QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 209);
						return;
					}
				}
				if (__indexg < 218.0f)
				{
					if (__indexg < 214.0f)
					{
						if (__indexg < 211.0f)
						{
							QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 210);
							return;
						}
						if (__indexg < 212.0f)
						{
							QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 211);
							return;
						}
						if (__indexg < 213.0f)
						{
							QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 212);
							return;
						}
					}
					if (__indexg < 214.0f)
					{
						QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 213);
						return;
					}
					if (__indexg < 215.0f)
					{
						QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 214);
						return;
					}
					if (__indexg < 216.0f)
					{
						QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 215);
						return;
					}
					if (__indexg < 217.0f)
					{
						QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 216);
						return;
					}
				}
				if (__indexg < 222.0f)
				{
					if (__indexg < 218.0f)
					{
						QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 217);
						return;
					}
					if (__indexg < 219.0f)
					{
						QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 218);
						return;
					}
					if (__indexg < 220.0f)
					{
						QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 219);
						return;
					}
					if (__indexg < 221.0f)
					{
						QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 220);
						return;
					}
				}
				if (__indexg < 222.0f)
				{
					QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 221);
					return;
				}
				if (__indexg < 223.0f)
				{
					QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 222);
					return;
				}
				if (__indexg < 224.0f)
				{
					QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 223);
					return;
				}
				if (__indexg < 225.0f)
				{
					QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 224);
					return;
				}
			}
			if (__indexg < 339.0f)
			{
				if (__indexg < 282.0f)
				{
					if (__indexg < 254.0f)
					{
						if (__indexg < 240.0f)
						{
							if (__indexg < 233.0f)
							{
								if (__indexg < 229.0f)
								{
									if (__indexg < 226.0f)
									{
										QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 225);
										return;
									}
									if (__indexg < 227.0f)
									{
										QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 226);
										return;
									}
									if (__indexg < 228.0f)
									{
										QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 227);
										return;
									}
								}
								if (__indexg < 229.0f)
								{
									QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 228);
									return;
								}
								if (__indexg < 230.0f)
								{
									QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 229);
									return;
								}
								if (__indexg < 231.0f)
								{
									QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 230);
									return;
								}
								if (__indexg < 232.0f)
								{
									QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 231);
									return;
								}
							}
							if (__indexg < 236.0f)
							{
								if (__indexg < 233.0f)
								{
									QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 232);
									return;
								}
								if (__indexg < 234.0f)
								{
									QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 233);
									return;
								}
								if (__indexg < 235.0f)
								{
									QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 234);
									return;
								}
							}
							if (__indexg < 236.0f)
							{
								QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 235);
								return;
							}
							if (__indexg < 237.0f)
							{
								QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 236);
								return;
							}
							if (__indexg < 238.0f)
							{
								QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 237);
								return;
							}
							if (__indexg < 239.0f)
							{
								QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 238);
								return;
							}
						}
						if (__indexg < 247.0f)
						{
							if (__indexg < 243.0f)
							{
								if (__indexg < 240.0f)
								{
									QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 239);
									return;
								}
								if (__indexg < 241.0f)
								{
									QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 240);
									return;
								}
								if (__indexg < 242.0f)
								{
									QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 241);
									return;
								}
							}
							if (__indexg < 243.0f)
							{
								QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 242);
								return;
							}
							if (__indexg < 244.0f)
							{
								QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 243);
								return;
							}
							if (__indexg < 245.0f)
							{
								QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 244);
								return;
							}
							if (__indexg < 246.0f)
							{
								QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 245);
								return;
							}
						}
						if (__indexg < 250.0f)
						{
							if (__indexg < 247.0f)
							{
								QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 246);
								return;
							}
							if (__indexg < 248.0f)
							{
								QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 247);
								return;
							}
							if (__indexg < 249.0f)
							{
								QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 248);
								return;
							}
						}
						if (__indexg < 250.0f)
						{
							QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 249);
							return;
						}
						if (__indexg < 251.0f)
						{
							QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 250);
							return;
						}
						if (__indexg < 252.0f)
						{
							QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 251);
							return;
						}
						if (__indexg < 253.0f)
						{
							QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 252);
							return;
						}
					}
					if (__indexg < 268.0f)
					{
						if (__indexg < 261.0f)
						{
							if (__indexg < 257.0f)
							{
								if (__indexg < 254.0f)
								{
									QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 253);
									return;
								}
								if (__indexg < 255.0f)
								{
									QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 254);
									return;
								}
								if (__indexg < 256.0f)
								{
									QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 255);
									return;
								}
							}
							if (__indexg < 257.0f)
							{
								QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 256);
								return;
							}
							if (__indexg < 258.0f)
							{
								QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 257);
								return;
							}
							if (__indexg < 259.0f)
							{
								QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 258);
								return;
							}
							if (__indexg < 260.0f)
							{
								QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 259);
								return;
							}
						}
						if (__indexg < 264.0f)
						{
							if (__indexg < 261.0f)
							{
								QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 260);
								return;
							}
							if (__indexg < 262.0f)
							{
								QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 261);
								return;
							}
							if (__indexg < 263.0f)
							{
								QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 262);
								return;
							}
						}
						if (__indexg < 264.0f)
						{
							QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 263);
							return;
						}
						if (__indexg < 265.0f)
						{
							QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 264);
							return;
						}
						if (__indexg < 266.0f)
						{
							QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 265);
							return;
						}
						if (__indexg < 267.0f)
						{
							QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 266);
							return;
						}
					}
					if (__indexg < 275.0f)
					{
						if (__indexg < 271.0f)
						{
							if (__indexg < 268.0f)
							{
								QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 267);
								return;
							}
							if (__indexg < 269.0f)
							{
								QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 268);
								return;
							}
							if (__indexg < 270.0f)
							{
								QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 269);
								return;
							}
						}
						if (__indexg < 271.0f)
						{
							QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 270);
							return;
						}
						if (__indexg < 272.0f)
						{
							QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 271);
							return;
						}
						if (__indexg < 273.0f)
						{
							QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 272);
							return;
						}
						if (__indexg < 274.0f)
						{
							QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 273);
							return;
						}
					}
					if (__indexg < 278.0f)
					{
						if (__indexg < 275.0f)
						{
							QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 274);
							return;
						}
						if (__indexg < 276.0f)
						{
							QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 275);
							return;
						}
						if (__indexg < 277.0f)
						{
							QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 276);
							return;
						}
					}
					if (__indexg < 278.0f)
					{
						QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 277);
						return;
					}
					if (__indexg < 279.0f)
					{
						QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 278);
						return;
					}
					if (__indexg < 280.0f)
					{
						QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 279);
						return;
					}
					if (__indexg < 281.0f)
					{
						QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 280);
						return;
					}
				}
				if (__indexg < 310.0f)
				{
					if (__indexg < 296.0f)
					{
						if (__indexg < 289.0f)
						{
							if (__indexg < 285.0f)
							{
								if (__indexg < 282.0f)
								{
									QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 281);
									return;
								}
								if (__indexg < 283.0f)
								{
									QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 282);
									return;
								}
								if (__indexg < 284.0f)
								{
									QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 283);
									return;
								}
							}
							if (__indexg < 285.0f)
							{
								QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 284);
								return;
							}
							if (__indexg < 286.0f)
							{
								QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 285);
								return;
							}
							if (__indexg < 287.0f)
							{
								QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 286);
								return;
							}
							if (__indexg < 288.0f)
							{
								QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 287);
								return;
							}
						}
						if (__indexg < 292.0f)
						{
							if (__indexg < 289.0f)
							{
								QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 288);
								return;
							}
							if (__indexg < 290.0f)
							{
								QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 289);
								return;
							}
							if (__indexg < 291.0f)
							{
								QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 290);
								return;
							}
						}
						if (__indexg < 292.0f)
						{
							QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 291);
							return;
						}
						if (__indexg < 293.0f)
						{
							QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 292);
							return;
						}
						if (__indexg < 294.0f)
						{
							QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 293);
							return;
						}
						if (__indexg < 295.0f)
						{
							QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 294);
							return;
						}
					}
					if (__indexg < 303.0f)
					{
						if (__indexg < 299.0f)
						{
							if (__indexg < 296.0f)
							{
								QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 295);
								return;
							}
							if (__indexg < 297.0f)
							{
								QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 296);
								return;
							}
							if (__indexg < 298.0f)
							{
								QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 297);
								return;
							}
						}
						if (__indexg < 299.0f)
						{
							QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 298);
							return;
						}
						if (__indexg < 300.0f)
						{
							QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 299);
							return;
						}
						if (__indexg < 301.0f)
						{
							QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 300);
							return;
						}
						if (__indexg < 302.0f)
						{
							QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 301);
							return;
						}
					}
					if (__indexg < 306.0f)
					{
						if (__indexg < 303.0f)
						{
							QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 302);
							return;
						}
						if (__indexg < 304.0f)
						{
							QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 303);
							return;
						}
						if (__indexg < 305.0f)
						{
							QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 304);
							return;
						}
					}
					if (__indexg < 306.0f)
					{
						QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 305);
						return;
					}
					if (__indexg < 307.0f)
					{
						QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 306);
						return;
					}
					if (__indexg < 308.0f)
					{
						QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 307);
						return;
					}
					if (__indexg < 309.0f)
					{
						QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 308);
						return;
					}
				}
				if (__indexg < 324.0f)
				{
					if (__indexg < 317.0f)
					{
						if (__indexg < 313.0f)
						{
							if (__indexg < 310.0f)
							{
								QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 309);
								return;
							}
							if (__indexg < 311.0f)
							{
								QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 310);
								return;
							}
							if (__indexg < 312.0f)
							{
								QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 311);
								return;
							}
						}
						if (__indexg < 313.0f)
						{
							QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 312);
							return;
						}
						if (__indexg < 314.0f)
						{
							QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 313);
							return;
						}
						if (__indexg < 315.0f)
						{
							QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 314);
							return;
						}
						if (__indexg < 316.0f)
						{
							QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 315);
							return;
						}
					}
					if (__indexg < 320.0f)
					{
						if (__indexg < 317.0f)
						{
							QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 316);
							return;
						}
						if (__indexg < 318.0f)
						{
							QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 317);
							return;
						}
						if (__indexg < 319.0f)
						{
							QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 318);
							return;
						}
					}
					if (__indexg < 320.0f)
					{
						QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 319);
						return;
					}
					if (__indexg < 321.0f)
					{
						QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 320);
						return;
					}
					if (__indexg < 322.0f)
					{
						QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 321);
						return;
					}
					if (__indexg < 323.0f)
					{
						QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 322);
						return;
					}
				}
				if (__indexg < 331.0f)
				{
					if (__indexg < 327.0f)
					{
						if (__indexg < 324.0f)
						{
							QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 323);
							return;
						}
						if (__indexg < 325.0f)
						{
							QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 324);
							return;
						}
						if (__indexg < 326.0f)
						{
							QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 325);
							return;
						}
					}
					if (__indexg < 327.0f)
					{
						QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 326);
						return;
					}
					if (__indexg < 328.0f)
					{
						QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 327);
						return;
					}
					if (__indexg < 329.0f)
					{
						QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 328);
						return;
					}
					if (__indexg < 330.0f)
					{
						QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 329);
						return;
					}
				}
				if (__indexg < 335.0f)
				{
					if (__indexg < 331.0f)
					{
						QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 330);
						return;
					}
					if (__indexg < 332.0f)
					{
						QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 331);
						return;
					}
					if (__indexg < 333.0f)
					{
						QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 332);
						return;
					}
					if (__indexg < 334.0f)
					{
						QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 333);
						return;
					}
				}
				if (__indexg < 335.0f)
				{
					QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 334);
					return;
				}
				if (__indexg < 336.0f)
				{
					QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 335);
					return;
				}
				if (__indexg < 337.0f)
				{
					QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 336);
					return;
				}
				if (__indexg < 338.0f)
				{
					QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 337);
					return;
				}
			}
			if (__indexg < 395.0f)
			{
				if (__indexg < 367.0f)
				{
					if (__indexg < 353.0f)
					{
						if (__indexg < 346.0f)
						{
							if (__indexg < 342.0f)
							{
								if (__indexg < 339.0f)
								{
									QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 338);
									return;
								}
								if (__indexg < 340.0f)
								{
									QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 339);
									return;
								}
								if (__indexg < 341.0f)
								{
									QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 340);
									return;
								}
							}
							if (__indexg < 342.0f)
							{
								QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 341);
								return;
							}
							if (__indexg < 343.0f)
							{
								QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 342);
								return;
							}
							if (__indexg < 344.0f)
							{
								QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 343);
								return;
							}
							if (__indexg < 345.0f)
							{
								QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 344);
								return;
							}
						}
						if (__indexg < 349.0f)
						{
							if (__indexg < 346.0f)
							{
								QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 345);
								return;
							}
							if (__indexg < 347.0f)
							{
								QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 346);
								return;
							}
							if (__indexg < 348.0f)
							{
								QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 347);
								return;
							}
						}
						if (__indexg < 349.0f)
						{
							QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 348);
							return;
						}
						if (__indexg < 350.0f)
						{
							QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 349);
							return;
						}
						if (__indexg < 351.0f)
						{
							QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 350);
							return;
						}
						if (__indexg < 352.0f)
						{
							QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 351);
							return;
						}
					}
					if (__indexg < 360.0f)
					{
						if (__indexg < 356.0f)
						{
							if (__indexg < 353.0f)
							{
								QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 352);
								return;
							}
							if (__indexg < 354.0f)
							{
								QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 353);
								return;
							}
							if (__indexg < 355.0f)
							{
								QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 354);
								return;
							}
						}
						if (__indexg < 356.0f)
						{
							QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 355);
							return;
						}
						if (__indexg < 357.0f)
						{
							QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 356);
							return;
						}
						if (__indexg < 358.0f)
						{
							QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 357);
							return;
						}
						if (__indexg < 359.0f)
						{
							QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 358);
							return;
						}
					}
					if (__indexg < 363.0f)
					{
						if (__indexg < 360.0f)
						{
							QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 359);
							return;
						}
						if (__indexg < 361.0f)
						{
							QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 360);
							return;
						}
						if (__indexg < 362.0f)
						{
							QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 361);
							return;
						}
					}
					if (__indexg < 363.0f)
					{
						QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 362);
						return;
					}
					if (__indexg < 364.0f)
					{
						QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 363);
						return;
					}
					if (__indexg < 365.0f)
					{
						QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 364);
						return;
					}
					if (__indexg < 366.0f)
					{
						QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 365);
						return;
					}
				}
				if (__indexg < 381.0f)
				{
					if (__indexg < 374.0f)
					{
						if (__indexg < 370.0f)
						{
							if (__indexg < 367.0f)
							{
								QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 366);
								return;
							}
							if (__indexg < 368.0f)
							{
								QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 367);
								return;
							}
							if (__indexg < 369.0f)
							{
								QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 368);
								return;
							}
						}
						if (__indexg < 370.0f)
						{
							QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 369);
							return;
						}
						if (__indexg < 371.0f)
						{
							QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 370);
							return;
						}
						if (__indexg < 372.0f)
						{
							QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 371);
							return;
						}
						if (__indexg < 373.0f)
						{
							QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 372);
							return;
						}
					}
					if (__indexg < 377.0f)
					{
						if (__indexg < 374.0f)
						{
							QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 373);
							return;
						}
						if (__indexg < 375.0f)
						{
							QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 374);
							return;
						}
						if (__indexg < 376.0f)
						{
							QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 375);
							return;
						}
					}
					if (__indexg < 377.0f)
					{
						QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 376);
						return;
					}
					if (__indexg < 378.0f)
					{
						QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 377);
						return;
					}
					if (__indexg < 379.0f)
					{
						QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 378);
						return;
					}
					if (__indexg < 380.0f)
					{
						QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 379);
						return;
					}
				}
				if (__indexg < 388.0f)
				{
					if (__indexg < 384.0f)
					{
						if (__indexg < 381.0f)
						{
							QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 380);
							return;
						}
						if (__indexg < 382.0f)
						{
							QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 381);
							return;
						}
						if (__indexg < 383.0f)
						{
							QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 382);
							return;
						}
					}
					if (__indexg < 384.0f)
					{
						QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 383);
						return;
					}
					if (__indexg < 385.0f)
					{
						QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 384);
						return;
					}
					if (__indexg < 386.0f)
					{
						QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 385);
						return;
					}
					if (__indexg < 387.0f)
					{
						QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 386);
						return;
					}
				}
				if (__indexg < 391.0f)
				{
					if (__indexg < 388.0f)
					{
						QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 387);
						return;
					}
					if (__indexg < 389.0f)
					{
						QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 388);
						return;
					}
					if (__indexg < 390.0f)
					{
						QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 389);
						return;
					}
				}
				if (__indexg < 391.0f)
				{
					QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 390);
					return;
				}
				if (__indexg < 392.0f)
				{
					QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 391);
					return;
				}
				if (__indexg < 393.0f)
				{
					QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 392);
					return;
				}
				if (__indexg < 394.0f)
				{
					QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 393);
					return;
				}
			}
			if (__indexg < 423.0f)
			{
				if (__indexg < 409.0f)
				{
					if (__indexg < 402.0f)
					{
						if (__indexg < 398.0f)
						{
							if (__indexg < 395.0f)
							{
								QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 394);
								return;
							}
							if (__indexg < 396.0f)
							{
								QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 395);
								return;
							}
							if (__indexg < 397.0f)
							{
								QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 396);
								return;
							}
						}
						if (__indexg < 398.0f)
						{
							QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 397);
							return;
						}
						if (__indexg < 399.0f)
						{
							QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 398);
							return;
						}
						if (__indexg < 400.0f)
						{
							QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 399);
							return;
						}
						if (__indexg < 401.0f)
						{
							QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 400);
							return;
						}
					}
					if (__indexg < 405.0f)
					{
						if (__indexg < 402.0f)
						{
							QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 401);
							return;
						}
						if (__indexg < 403.0f)
						{
							QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 402);
							return;
						}
						if (__indexg < 404.0f)
						{
							QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 403);
							return;
						}
					}
					if (__indexg < 405.0f)
					{
						QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 404);
						return;
					}
					if (__indexg < 406.0f)
					{
						QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 405);
						return;
					}
					if (__indexg < 407.0f)
					{
						QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 406);
						return;
					}
					if (__indexg < 408.0f)
					{
						QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 407);
						return;
					}
				}
				if (__indexg < 416.0f)
				{
					if (__indexg < 412.0f)
					{
						if (__indexg < 409.0f)
						{
							QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 408);
							return;
						}
						if (__indexg < 410.0f)
						{
							QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 409);
							return;
						}
						if (__indexg < 411.0f)
						{
							QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 410);
							return;
						}
					}
					if (__indexg < 412.0f)
					{
						QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 411);
						return;
					}
					if (__indexg < 413.0f)
					{
						QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 412);
						return;
					}
					if (__indexg < 414.0f)
					{
						QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 413);
						return;
					}
					if (__indexg < 415.0f)
					{
						QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 414);
						return;
					}
				}
				if (__indexg < 419.0f)
				{
					if (__indexg < 416.0f)
					{
						QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 415);
						return;
					}
					if (__indexg < 417.0f)
					{
						QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 416);
						return;
					}
					if (__indexg < 418.0f)
					{
						QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 417);
						return;
					}
				}
				if (__indexg < 419.0f)
				{
					QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 418);
					return;
				}
				if (__indexg < 420.0f)
				{
					QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 419);
					return;
				}
				if (__indexg < 421.0f)
				{
					QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 420);
					return;
				}
				if (__indexg < 422.0f)
				{
					QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 421);
					return;
				}
			}
			if (__indexg < 437.0f)
			{
				if (__indexg < 430.0f)
				{
					if (__indexg < 426.0f)
					{
						if (__indexg < 423.0f)
						{
							QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 422);
							return;
						}
						if (__indexg < 424.0f)
						{
							QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 423);
							return;
						}
						if (__indexg < 425.0f)
						{
							QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 424);
							return;
						}
					}
					if (__indexg < 426.0f)
					{
						QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 425);
						return;
					}
					if (__indexg < 427.0f)
					{
						QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 426);
						return;
					}
					if (__indexg < 428.0f)
					{
						QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 427);
						return;
					}
					if (__indexg < 429.0f)
					{
						QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 428);
						return;
					}
				}
				if (__indexg < 433.0f)
				{
					if (__indexg < 430.0f)
					{
						QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 429);
						return;
					}
					if (__indexg < 431.0f)
					{
						QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 430);
						return;
					}
					if (__indexg < 432.0f)
					{
						QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 431);
						return;
					}
				}
				if (__indexg < 433.0f)
				{
					QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 432);
					return;
				}
				if (__indexg < 434.0f)
				{
					QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 433);
					return;
				}
				if (__indexg < 435.0f)
				{
					QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 434);
					return;
				}
				if (__indexg < 436.0f)
				{
					QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 435);
					return;
				}
			}
			if (__indexg < 444.0f)
			{
				if (__indexg < 440.0f)
				{
					if (__indexg < 437.0f)
					{
						QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 436);
						return;
					}
					if (__indexg < 438.0f)
					{
						QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 437);
						return;
					}
					if (__indexg < 439.0f)
					{
						QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 438);
						return;
					}
				}
				if (__indexg < 440.0f)
				{
					QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 439);
					return;
				}
				if (__indexg < 441.0f)
				{
					QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 440);
					return;
				}
				if (__indexg < 442.0f)
				{
					QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 441);
					return;
				}
				if (__indexg < 443.0f)
				{
					QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 442);
					return;
				}
			}
			if (__indexg < 448.0f)
			{
				if (__indexg < 444.0f)
				{
					QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 443);
					return;
				}
				if (__indexg < 445.0f)
				{
					QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 444);
					return;
				}
				if (__indexg < 446.0f)
				{
					QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 445);
					return;
				}
				if (__indexg < 447.0f)
				{
					QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 446);
					return;
				}
			}
			if (__indexg < 448.0f)
			{
				QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 447);
				return;
			}
			if (__indexg < 449.0f)
			{
				QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 448);
				return;
			}
			if (__indexg < 450.0f)
			{
				QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 449);
				return;
			}
			if (__indexg < 451.0f)
			{
				QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 450);
				return;
			}
		}
		if (__indexg < 678.0f)
		{
			if (__indexg < 565.0f)
			{
				if (__indexg < 508.0f)
				{
					if (__indexg < 480.0f)
					{
						if (__indexg < 466.0f)
						{
							if (__indexg < 459.0f)
							{
								if (__indexg < 455.0f)
								{
									if (__indexg < 452.0f)
									{
										QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 451);
										return;
									}
									if (__indexg < 453.0f)
									{
										QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 452);
										return;
									}
									if (__indexg < 454.0f)
									{
										QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 453);
										return;
									}
								}
								if (__indexg < 455.0f)
								{
									QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 454);
									return;
								}
								if (__indexg < 456.0f)
								{
									QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 455);
									return;
								}
								if (__indexg < 457.0f)
								{
									QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 456);
									return;
								}
								if (__indexg < 458.0f)
								{
									QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 457);
									return;
								}
							}
							if (__indexg < 462.0f)
							{
								if (__indexg < 459.0f)
								{
									QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 458);
									return;
								}
								if (__indexg < 460.0f)
								{
									QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 459);
									return;
								}
								if (__indexg < 461.0f)
								{
									QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 460);
									return;
								}
							}
							if (__indexg < 462.0f)
							{
								QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 461);
								return;
							}
							if (__indexg < 463.0f)
							{
								QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 462);
								return;
							}
							if (__indexg < 464.0f)
							{
								QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 463);
								return;
							}
							if (__indexg < 465.0f)
							{
								QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 464);
								return;
							}
						}
						if (__indexg < 473.0f)
						{
							if (__indexg < 469.0f)
							{
								if (__indexg < 466.0f)
								{
									QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 465);
									return;
								}
								if (__indexg < 467.0f)
								{
									QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 466);
									return;
								}
								if (__indexg < 468.0f)
								{
									QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 467);
									return;
								}
							}
							if (__indexg < 469.0f)
							{
								QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 468);
								return;
							}
							if (__indexg < 470.0f)
							{
								QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 469);
								return;
							}
							if (__indexg < 471.0f)
							{
								QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 470);
								return;
							}
							if (__indexg < 472.0f)
							{
								QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 471);
								return;
							}
						}
						if (__indexg < 476.0f)
						{
							if (__indexg < 473.0f)
							{
								QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 472);
								return;
							}
							if (__indexg < 474.0f)
							{
								QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 473);
								return;
							}
							if (__indexg < 475.0f)
							{
								QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 474);
								return;
							}
						}
						if (__indexg < 476.0f)
						{
							QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 475);
							return;
						}
						if (__indexg < 477.0f)
						{
							QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 476);
							return;
						}
						if (__indexg < 478.0f)
						{
							QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 477);
							return;
						}
						if (__indexg < 479.0f)
						{
							QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 478);
							return;
						}
					}
					if (__indexg < 494.0f)
					{
						if (__indexg < 487.0f)
						{
							if (__indexg < 483.0f)
							{
								if (__indexg < 480.0f)
								{
									QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 479);
									return;
								}
								if (__indexg < 481.0f)
								{
									QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 480);
									return;
								}
								if (__indexg < 482.0f)
								{
									QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 481);
									return;
								}
							}
							if (__indexg < 483.0f)
							{
								QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 482);
								return;
							}
							if (__indexg < 484.0f)
							{
								QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 483);
								return;
							}
							if (__indexg < 485.0f)
							{
								QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 484);
								return;
							}
							if (__indexg < 486.0f)
							{
								QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 485);
								return;
							}
						}
						if (__indexg < 490.0f)
						{
							if (__indexg < 487.0f)
							{
								QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 486);
								return;
							}
							if (__indexg < 488.0f)
							{
								QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 487);
								return;
							}
							if (__indexg < 489.0f)
							{
								QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 488);
								return;
							}
						}
						if (__indexg < 490.0f)
						{
							QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 489);
							return;
						}
						if (__indexg < 491.0f)
						{
							QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 490);
							return;
						}
						if (__indexg < 492.0f)
						{
							QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 491);
							return;
						}
						if (__indexg < 493.0f)
						{
							QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 492);
							return;
						}
					}
					if (__indexg < 501.0f)
					{
						if (__indexg < 497.0f)
						{
							if (__indexg < 494.0f)
							{
								QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 493);
								return;
							}
							if (__indexg < 495.0f)
							{
								QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 494);
								return;
							}
							if (__indexg < 496.0f)
							{
								QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 495);
								return;
							}
						}
						if (__indexg < 497.0f)
						{
							QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 496);
							return;
						}
						if (__indexg < 498.0f)
						{
							QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 497);
							return;
						}
						if (__indexg < 499.0f)
						{
							QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 498);
							return;
						}
						if (__indexg < 500.0f)
						{
							QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 499);
							return;
						}
					}
					if (__indexg < 504.0f)
					{
						if (__indexg < 501.0f)
						{
							QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 500);
							return;
						}
						if (__indexg < 502.0f)
						{
							QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 501);
							return;
						}
						if (__indexg < 503.0f)
						{
							QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 502);
							return;
						}
					}
					if (__indexg < 504.0f)
					{
						QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 503);
						return;
					}
					if (__indexg < 505.0f)
					{
						QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 504);
						return;
					}
					if (__indexg < 506.0f)
					{
						QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 505);
						return;
					}
					if (__indexg < 507.0f)
					{
						QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 506);
						return;
					}
				}
				if (__indexg < 536.0f)
				{
					if (__indexg < 522.0f)
					{
						if (__indexg < 515.0f)
						{
							if (__indexg < 511.0f)
							{
								if (__indexg < 508.0f)
								{
									QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 507);
									return;
								}
								if (__indexg < 509.0f)
								{
									QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 508);
									return;
								}
								if (__indexg < 510.0f)
								{
									QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 509);
									return;
								}
							}
							if (__indexg < 511.0f)
							{
								QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 510);
								return;
							}
							if (__indexg < 512.0f)
							{
								QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 511);
								return;
							}
							if (__indexg < 513.0f)
							{
								QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 512);
								return;
							}
							if (__indexg < 514.0f)
							{
								QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 513);
								return;
							}
						}
						if (__indexg < 518.0f)
						{
							if (__indexg < 515.0f)
							{
								QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 514);
								return;
							}
							if (__indexg < 516.0f)
							{
								QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 515);
								return;
							}
							if (__indexg < 517.0f)
							{
								QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 516);
								return;
							}
						}
						if (__indexg < 518.0f)
						{
							QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 517);
							return;
						}
						if (__indexg < 519.0f)
						{
							QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 518);
							return;
						}
						if (__indexg < 520.0f)
						{
							QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 519);
							return;
						}
						if (__indexg < 521.0f)
						{
							QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 520);
							return;
						}
					}
					if (__indexg < 529.0f)
					{
						if (__indexg < 525.0f)
						{
							if (__indexg < 522.0f)
							{
								QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 521);
								return;
							}
							if (__indexg < 523.0f)
							{
								QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 522);
								return;
							}
							if (__indexg < 524.0f)
							{
								QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 523);
								return;
							}
						}
						if (__indexg < 525.0f)
						{
							QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 524);
							return;
						}
						if (__indexg < 526.0f)
						{
							QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 525);
							return;
						}
						if (__indexg < 527.0f)
						{
							QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 526);
							return;
						}
						if (__indexg < 528.0f)
						{
							QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 527);
							return;
						}
					}
					if (__indexg < 532.0f)
					{
						if (__indexg < 529.0f)
						{
							QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 528);
							return;
						}
						if (__indexg < 530.0f)
						{
							QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 529);
							return;
						}
						if (__indexg < 531.0f)
						{
							QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 530);
							return;
						}
					}
					if (__indexg < 532.0f)
					{
						QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 531);
						return;
					}
					if (__indexg < 533.0f)
					{
						QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 532);
						return;
					}
					if (__indexg < 534.0f)
					{
						QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 533);
						return;
					}
					if (__indexg < 535.0f)
					{
						QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 534);
						return;
					}
				}
				if (__indexg < 550.0f)
				{
					if (__indexg < 543.0f)
					{
						if (__indexg < 539.0f)
						{
							if (__indexg < 536.0f)
							{
								QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 535);
								return;
							}
							if (__indexg < 537.0f)
							{
								QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 536);
								return;
							}
							if (__indexg < 538.0f)
							{
								QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 537);
								return;
							}
						}
						if (__indexg < 539.0f)
						{
							QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 538);
							return;
						}
						if (__indexg < 540.0f)
						{
							QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 539);
							return;
						}
						if (__indexg < 541.0f)
						{
							QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 540);
							return;
						}
						if (__indexg < 542.0f)
						{
							QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 541);
							return;
						}
					}
					if (__indexg < 546.0f)
					{
						if (__indexg < 543.0f)
						{
							QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 542);
							return;
						}
						if (__indexg < 544.0f)
						{
							QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 543);
							return;
						}
						if (__indexg < 545.0f)
						{
							QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 544);
							return;
						}
					}
					if (__indexg < 546.0f)
					{
						QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 545);
						return;
					}
					if (__indexg < 547.0f)
					{
						QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 546);
						return;
					}
					if (__indexg < 548.0f)
					{
						QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 547);
						return;
					}
					if (__indexg < 549.0f)
					{
						QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 548);
						return;
					}
				}
				if (__indexg < 557.0f)
				{
					if (__indexg < 553.0f)
					{
						if (__indexg < 550.0f)
						{
							QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 549);
							return;
						}
						if (__indexg < 551.0f)
						{
							QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 550);
							return;
						}
						if (__indexg < 552.0f)
						{
							QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 551);
							return;
						}
					}
					if (__indexg < 553.0f)
					{
						QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 552);
						return;
					}
					if (__indexg < 554.0f)
					{
						QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 553);
						return;
					}
					if (__indexg < 555.0f)
					{
						QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 554);
						return;
					}
					if (__indexg < 556.0f)
					{
						QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 555);
						return;
					}
				}
				if (__indexg < 561.0f)
				{
					if (__indexg < 557.0f)
					{
						QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 556);
						return;
					}
					if (__indexg < 558.0f)
					{
						QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 557);
						return;
					}
					if (__indexg < 559.0f)
					{
						QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 558);
						return;
					}
					if (__indexg < 560.0f)
					{
						QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 559);
						return;
					}
				}
				if (__indexg < 561.0f)
				{
					QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 560);
					return;
				}
				if (__indexg < 562.0f)
				{
					QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 561);
					return;
				}
				if (__indexg < 563.0f)
				{
					QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 562);
					return;
				}
				if (__indexg < 564.0f)
				{
					QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 563);
					return;
				}
			}
			if (__indexg < 621.0f)
			{
				if (__indexg < 593.0f)
				{
					if (__indexg < 579.0f)
					{
						if (__indexg < 572.0f)
						{
							if (__indexg < 568.0f)
							{
								if (__indexg < 565.0f)
								{
									QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 564);
									return;
								}
								if (__indexg < 566.0f)
								{
									QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 565);
									return;
								}
								if (__indexg < 567.0f)
								{
									QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 566);
									return;
								}
							}
							if (__indexg < 568.0f)
							{
								QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 567);
								return;
							}
							if (__indexg < 569.0f)
							{
								QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 568);
								return;
							}
							if (__indexg < 570.0f)
							{
								QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 569);
								return;
							}
							if (__indexg < 571.0f)
							{
								QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 570);
								return;
							}
						}
						if (__indexg < 575.0f)
						{
							if (__indexg < 572.0f)
							{
								QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 571);
								return;
							}
							if (__indexg < 573.0f)
							{
								QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 572);
								return;
							}
							if (__indexg < 574.0f)
							{
								QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 573);
								return;
							}
						}
						if (__indexg < 575.0f)
						{
							QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 574);
							return;
						}
						if (__indexg < 576.0f)
						{
							QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 575);
							return;
						}
						if (__indexg < 577.0f)
						{
							QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 576);
							return;
						}
						if (__indexg < 578.0f)
						{
							QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 577);
							return;
						}
					}
					if (__indexg < 586.0f)
					{
						if (__indexg < 582.0f)
						{
							if (__indexg < 579.0f)
							{
								QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 578);
								return;
							}
							if (__indexg < 580.0f)
							{
								QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 579);
								return;
							}
							if (__indexg < 581.0f)
							{
								QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 580);
								return;
							}
						}
						if (__indexg < 582.0f)
						{
							QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 581);
							return;
						}
						if (__indexg < 583.0f)
						{
							QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 582);
							return;
						}
						if (__indexg < 584.0f)
						{
							QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 583);
							return;
						}
						if (__indexg < 585.0f)
						{
							QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 584);
							return;
						}
					}
					if (__indexg < 589.0f)
					{
						if (__indexg < 586.0f)
						{
							QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 585);
							return;
						}
						if (__indexg < 587.0f)
						{
							QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 586);
							return;
						}
						if (__indexg < 588.0f)
						{
							QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 587);
							return;
						}
					}
					if (__indexg < 589.0f)
					{
						QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 588);
						return;
					}
					if (__indexg < 590.0f)
					{
						QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 589);
						return;
					}
					if (__indexg < 591.0f)
					{
						QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 590);
						return;
					}
					if (__indexg < 592.0f)
					{
						QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 591);
						return;
					}
				}
				if (__indexg < 607.0f)
				{
					if (__indexg < 600.0f)
					{
						if (__indexg < 596.0f)
						{
							if (__indexg < 593.0f)
							{
								QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 592);
								return;
							}
							if (__indexg < 594.0f)
							{
								QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 593);
								return;
							}
							if (__indexg < 595.0f)
							{
								QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 594);
								return;
							}
						}
						if (__indexg < 596.0f)
						{
							QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 595);
							return;
						}
						if (__indexg < 597.0f)
						{
							QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 596);
							return;
						}
						if (__indexg < 598.0f)
						{
							QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 597);
							return;
						}
						if (__indexg < 599.0f)
						{
							QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 598);
							return;
						}
					}
					if (__indexg < 603.0f)
					{
						if (__indexg < 600.0f)
						{
							QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 599);
							return;
						}
						if (__indexg < 601.0f)
						{
							QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 600);
							return;
						}
						if (__indexg < 602.0f)
						{
							QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 601);
							return;
						}
					}
					if (__indexg < 603.0f)
					{
						QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 602);
						return;
					}
					if (__indexg < 604.0f)
					{
						QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 603);
						return;
					}
					if (__indexg < 605.0f)
					{
						QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 604);
						return;
					}
					if (__indexg < 606.0f)
					{
						QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 605);
						return;
					}
				}
				if (__indexg < 614.0f)
				{
					if (__indexg < 610.0f)
					{
						if (__indexg < 607.0f)
						{
							QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 606);
							return;
						}
						if (__indexg < 608.0f)
						{
							QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 607);
							return;
						}
						if (__indexg < 609.0f)
						{
							QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 608);
							return;
						}
					}
					if (__indexg < 610.0f)
					{
						QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 609);
						return;
					}
					if (__indexg < 611.0f)
					{
						QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 610);
						return;
					}
					if (__indexg < 612.0f)
					{
						QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 611);
						return;
					}
					if (__indexg < 613.0f)
					{
						QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 612);
						return;
					}
				}
				if (__indexg < 617.0f)
				{
					if (__indexg < 614.0f)
					{
						QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 613);
						return;
					}
					if (__indexg < 615.0f)
					{
						QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 614);
						return;
					}
					if (__indexg < 616.0f)
					{
						QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 615);
						return;
					}
				}
				if (__indexg < 617.0f)
				{
					QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 616);
					return;
				}
				if (__indexg < 618.0f)
				{
					QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 617);
					return;
				}
				if (__indexg < 619.0f)
				{
					QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 618);
					return;
				}
				if (__indexg < 620.0f)
				{
					QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 619);
					return;
				}
			}
			if (__indexg < 649.0f)
			{
				if (__indexg < 635.0f)
				{
					if (__indexg < 628.0f)
					{
						if (__indexg < 624.0f)
						{
							if (__indexg < 621.0f)
							{
								QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 620);
								return;
							}
							if (__indexg < 622.0f)
							{
								QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 621);
								return;
							}
							if (__indexg < 623.0f)
							{
								QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 622);
								return;
							}
						}
						if (__indexg < 624.0f)
						{
							QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 623);
							return;
						}
						if (__indexg < 625.0f)
						{
							QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 624);
							return;
						}
						if (__indexg < 626.0f)
						{
							QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 625);
							return;
						}
						if (__indexg < 627.0f)
						{
							QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 626);
							return;
						}
					}
					if (__indexg < 631.0f)
					{
						if (__indexg < 628.0f)
						{
							QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 627);
							return;
						}
						if (__indexg < 629.0f)
						{
							QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 628);
							return;
						}
						if (__indexg < 630.0f)
						{
							QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 629);
							return;
						}
					}
					if (__indexg < 631.0f)
					{
						QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 630);
						return;
					}
					if (__indexg < 632.0f)
					{
						QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 631);
						return;
					}
					if (__indexg < 633.0f)
					{
						QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 632);
						return;
					}
					if (__indexg < 634.0f)
					{
						QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 633);
						return;
					}
				}
				if (__indexg < 642.0f)
				{
					if (__indexg < 638.0f)
					{
						if (__indexg < 635.0f)
						{
							QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 634);
							return;
						}
						if (__indexg < 636.0f)
						{
							QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 635);
							return;
						}
						if (__indexg < 637.0f)
						{
							QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 636);
							return;
						}
					}
					if (__indexg < 638.0f)
					{
						QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 637);
						return;
					}
					if (__indexg < 639.0f)
					{
						QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 638);
						return;
					}
					if (__indexg < 640.0f)
					{
						QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 639);
						return;
					}
					if (__indexg < 641.0f)
					{
						QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 640);
						return;
					}
				}
				if (__indexg < 645.0f)
				{
					if (__indexg < 642.0f)
					{
						QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 641);
						return;
					}
					if (__indexg < 643.0f)
					{
						QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 642);
						return;
					}
					if (__indexg < 644.0f)
					{
						QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 643);
						return;
					}
				}
				if (__indexg < 645.0f)
				{
					QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 644);
					return;
				}
				if (__indexg < 646.0f)
				{
					QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 645);
					return;
				}
				if (__indexg < 647.0f)
				{
					QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 646);
					return;
				}
				if (__indexg < 648.0f)
				{
					QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 647);
					return;
				}
			}
			if (__indexg < 663.0f)
			{
				if (__indexg < 656.0f)
				{
					if (__indexg < 652.0f)
					{
						if (__indexg < 649.0f)
						{
							QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 648);
							return;
						}
						if (__indexg < 650.0f)
						{
							QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 649);
							return;
						}
						if (__indexg < 651.0f)
						{
							QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 650);
							return;
						}
					}
					if (__indexg < 652.0f)
					{
						QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 651);
						return;
					}
					if (__indexg < 653.0f)
					{
						QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 652);
						return;
					}
					if (__indexg < 654.0f)
					{
						QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 653);
						return;
					}
					if (__indexg < 655.0f)
					{
						QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 654);
						return;
					}
				}
				if (__indexg < 659.0f)
				{
					if (__indexg < 656.0f)
					{
						QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 655);
						return;
					}
					if (__indexg < 657.0f)
					{
						QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 656);
						return;
					}
					if (__indexg < 658.0f)
					{
						QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 657);
						return;
					}
				}
				if (__indexg < 659.0f)
				{
					QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 658);
					return;
				}
				if (__indexg < 660.0f)
				{
					QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 659);
					return;
				}
				if (__indexg < 661.0f)
				{
					QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 660);
					return;
				}
				if (__indexg < 662.0f)
				{
					QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 661);
					return;
				}
			}
			if (__indexg < 670.0f)
			{
				if (__indexg < 666.0f)
				{
					if (__indexg < 663.0f)
					{
						QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 662);
						return;
					}
					if (__indexg < 664.0f)
					{
						QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 663);
						return;
					}
					if (__indexg < 665.0f)
					{
						QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 664);
						return;
					}
				}
				if (__indexg < 666.0f)
				{
					QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 665);
					return;
				}
				if (__indexg < 667.0f)
				{
					QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 666);
					return;
				}
				if (__indexg < 668.0f)
				{
					QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 667);
					return;
				}
				if (__indexg < 669.0f)
				{
					QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 668);
					return;
				}
			}
			if (__indexg < 674.0f)
			{
				if (__indexg < 670.0f)
				{
					QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 669);
					return;
				}
				if (__indexg < 671.0f)
				{
					QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 670);
					return;
				}
				if (__indexg < 672.0f)
				{
					QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 671);
					return;
				}
				if (__indexg < 673.0f)
				{
					QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 672);
					return;
				}
			}
			if (__indexg < 674.0f)
			{
				QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 673);
				return;
			}
			if (__indexg < 675.0f)
			{
				QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 674);
				return;
			}
			if (__indexg < 676.0f)
			{
				QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 675);
				return;
			}
			if (__indexg < 677.0f)
			{
				QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 676);
				return;
			}
		}
		if (__indexg < 791.0f)
		{
			if (__indexg < 734.0f)
			{
				if (__indexg < 706.0f)
				{
					if (__indexg < 692.0f)
					{
						if (__indexg < 685.0f)
						{
							if (__indexg < 681.0f)
							{
								if (__indexg < 678.0f)
								{
									QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 677);
									return;
								}
								if (__indexg < 679.0f)
								{
									QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 678);
									return;
								}
								if (__indexg < 680.0f)
								{
									QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 679);
									return;
								}
							}
							if (__indexg < 681.0f)
							{
								QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 680);
								return;
							}
							if (__indexg < 682.0f)
							{
								QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 681);
								return;
							}
							if (__indexg < 683.0f)
							{
								QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 682);
								return;
							}
							if (__indexg < 684.0f)
							{
								QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 683);
								return;
							}
						}
						if (__indexg < 688.0f)
						{
							if (__indexg < 685.0f)
							{
								QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 684);
								return;
							}
							if (__indexg < 686.0f)
							{
								QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 685);
								return;
							}
							if (__indexg < 687.0f)
							{
								QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 686);
								return;
							}
						}
						if (__indexg < 688.0f)
						{
							QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 687);
							return;
						}
						if (__indexg < 689.0f)
						{
							QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 688);
							return;
						}
						if (__indexg < 690.0f)
						{
							QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 689);
							return;
						}
						if (__indexg < 691.0f)
						{
							QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 690);
							return;
						}
					}
					if (__indexg < 699.0f)
					{
						if (__indexg < 695.0f)
						{
							if (__indexg < 692.0f)
							{
								QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 691);
								return;
							}
							if (__indexg < 693.0f)
							{
								QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 692);
								return;
							}
							if (__indexg < 694.0f)
							{
								QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 693);
								return;
							}
						}
						if (__indexg < 695.0f)
						{
							QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 694);
							return;
						}
						if (__indexg < 696.0f)
						{
							QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 695);
							return;
						}
						if (__indexg < 697.0f)
						{
							QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 696);
							return;
						}
						if (__indexg < 698.0f)
						{
							QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 697);
							return;
						}
					}
					if (__indexg < 702.0f)
					{
						if (__indexg < 699.0f)
						{
							QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 698);
							return;
						}
						if (__indexg < 700.0f)
						{
							QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 699);
							return;
						}
						if (__indexg < 701.0f)
						{
							QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 700);
							return;
						}
					}
					if (__indexg < 702.0f)
					{
						QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 701);
						return;
					}
					if (__indexg < 703.0f)
					{
						QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 702);
						return;
					}
					if (__indexg < 704.0f)
					{
						QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 703);
						return;
					}
					if (__indexg < 705.0f)
					{
						QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 704);
						return;
					}
				}
				if (__indexg < 720.0f)
				{
					if (__indexg < 713.0f)
					{
						if (__indexg < 709.0f)
						{
							if (__indexg < 706.0f)
							{
								QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 705);
								return;
							}
							if (__indexg < 707.0f)
							{
								QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 706);
								return;
							}
							if (__indexg < 708.0f)
							{
								QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 707);
								return;
							}
						}
						if (__indexg < 709.0f)
						{
							QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 708);
							return;
						}
						if (__indexg < 710.0f)
						{
							QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 709);
							return;
						}
						if (__indexg < 711.0f)
						{
							QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 710);
							return;
						}
						if (__indexg < 712.0f)
						{
							QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 711);
							return;
						}
					}
					if (__indexg < 716.0f)
					{
						if (__indexg < 713.0f)
						{
							QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 712);
							return;
						}
						if (__indexg < 714.0f)
						{
							QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 713);
							return;
						}
						if (__indexg < 715.0f)
						{
							QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 714);
							return;
						}
					}
					if (__indexg < 716.0f)
					{
						QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 715);
						return;
					}
					if (__indexg < 717.0f)
					{
						QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 716);
						return;
					}
					if (__indexg < 718.0f)
					{
						QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 717);
						return;
					}
					if (__indexg < 719.0f)
					{
						QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 718);
						return;
					}
				}
				if (__indexg < 727.0f)
				{
					if (__indexg < 723.0f)
					{
						if (__indexg < 720.0f)
						{
							QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 719);
							return;
						}
						if (__indexg < 721.0f)
						{
							QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 720);
							return;
						}
						if (__indexg < 722.0f)
						{
							QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 721);
							return;
						}
					}
					if (__indexg < 723.0f)
					{
						QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 722);
						return;
					}
					if (__indexg < 724.0f)
					{
						QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 723);
						return;
					}
					if (__indexg < 725.0f)
					{
						QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 724);
						return;
					}
					if (__indexg < 726.0f)
					{
						QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 725);
						return;
					}
				}
				if (__indexg < 730.0f)
				{
					if (__indexg < 727.0f)
					{
						QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 726);
						return;
					}
					if (__indexg < 728.0f)
					{
						QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 727);
						return;
					}
					if (__indexg < 729.0f)
					{
						QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 728);
						return;
					}
				}
				if (__indexg < 730.0f)
				{
					QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 729);
					return;
				}
				if (__indexg < 731.0f)
				{
					QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 730);
					return;
				}
				if (__indexg < 732.0f)
				{
					QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 731);
					return;
				}
				if (__indexg < 733.0f)
				{
					QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 732);
					return;
				}
			}
			if (__indexg < 762.0f)
			{
				if (__indexg < 748.0f)
				{
					if (__indexg < 741.0f)
					{
						if (__indexg < 737.0f)
						{
							if (__indexg < 734.0f)
							{
								QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 733);
								return;
							}
							if (__indexg < 735.0f)
							{
								QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 734);
								return;
							}
							if (__indexg < 736.0f)
							{
								QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 735);
								return;
							}
						}
						if (__indexg < 737.0f)
						{
							QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 736);
							return;
						}
						if (__indexg < 738.0f)
						{
							QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 737);
							return;
						}
						if (__indexg < 739.0f)
						{
							QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 738);
							return;
						}
						if (__indexg < 740.0f)
						{
							QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 739);
							return;
						}
					}
					if (__indexg < 744.0f)
					{
						if (__indexg < 741.0f)
						{
							QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 740);
							return;
						}
						if (__indexg < 742.0f)
						{
							QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 741);
							return;
						}
						if (__indexg < 743.0f)
						{
							QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 742);
							return;
						}
					}
					if (__indexg < 744.0f)
					{
						QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 743);
						return;
					}
					if (__indexg < 745.0f)
					{
						QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 744);
						return;
					}
					if (__indexg < 746.0f)
					{
						QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 745);
						return;
					}
					if (__indexg < 747.0f)
					{
						QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 746);
						return;
					}
				}
				if (__indexg < 755.0f)
				{
					if (__indexg < 751.0f)
					{
						if (__indexg < 748.0f)
						{
							QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 747);
							return;
						}
						if (__indexg < 749.0f)
						{
							QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 748);
							return;
						}
						if (__indexg < 750.0f)
						{
							QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 749);
							return;
						}
					}
					if (__indexg < 751.0f)
					{
						QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 750);
						return;
					}
					if (__indexg < 752.0f)
					{
						QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 751);
						return;
					}
					if (__indexg < 753.0f)
					{
						QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 752);
						return;
					}
					if (__indexg < 754.0f)
					{
						QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 753);
						return;
					}
				}
				if (__indexg < 758.0f)
				{
					if (__indexg < 755.0f)
					{
						QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 754);
						return;
					}
					if (__indexg < 756.0f)
					{
						QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 755);
						return;
					}
					if (__indexg < 757.0f)
					{
						QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 756);
						return;
					}
				}
				if (__indexg < 758.0f)
				{
					QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 757);
					return;
				}
				if (__indexg < 759.0f)
				{
					QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 758);
					return;
				}
				if (__indexg < 760.0f)
				{
					QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 759);
					return;
				}
				if (__indexg < 761.0f)
				{
					QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 760);
					return;
				}
			}
			if (__indexg < 776.0f)
			{
				if (__indexg < 769.0f)
				{
					if (__indexg < 765.0f)
					{
						if (__indexg < 762.0f)
						{
							QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 761);
							return;
						}
						if (__indexg < 763.0f)
						{
							QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 762);
							return;
						}
						if (__indexg < 764.0f)
						{
							QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 763);
							return;
						}
					}
					if (__indexg < 765.0f)
					{
						QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 764);
						return;
					}
					if (__indexg < 766.0f)
					{
						QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 765);
						return;
					}
					if (__indexg < 767.0f)
					{
						QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 766);
						return;
					}
					if (__indexg < 768.0f)
					{
						QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 767);
						return;
					}
				}
				if (__indexg < 772.0f)
				{
					if (__indexg < 769.0f)
					{
						QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 768);
						return;
					}
					if (__indexg < 770.0f)
					{
						QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 769);
						return;
					}
					if (__indexg < 771.0f)
					{
						QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 770);
						return;
					}
				}
				if (__indexg < 772.0f)
				{
					QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 771);
					return;
				}
				if (__indexg < 773.0f)
				{
					QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 772);
					return;
				}
				if (__indexg < 774.0f)
				{
					QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 773);
					return;
				}
				if (__indexg < 775.0f)
				{
					QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 774);
					return;
				}
			}
			if (__indexg < 783.0f)
			{
				if (__indexg < 779.0f)
				{
					if (__indexg < 776.0f)
					{
						QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 775);
						return;
					}
					if (__indexg < 777.0f)
					{
						QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 776);
						return;
					}
					if (__indexg < 778.0f)
					{
						QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 777);
						return;
					}
				}
				if (__indexg < 779.0f)
				{
					QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 778);
					return;
				}
				if (__indexg < 780.0f)
				{
					QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 779);
					return;
				}
				if (__indexg < 781.0f)
				{
					QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 780);
					return;
				}
				if (__indexg < 782.0f)
				{
					QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 781);
					return;
				}
			}
			if (__indexg < 787.0f)
			{
				if (__indexg < 783.0f)
				{
					QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 782);
					return;
				}
				if (__indexg < 784.0f)
				{
					QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 783);
					return;
				}
				if (__indexg < 785.0f)
				{
					QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 784);
					return;
				}
				if (__indexg < 786.0f)
				{
					QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 785);
					return;
				}
			}
			if (__indexg < 787.0f)
			{
				QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 786);
				return;
			}
			if (__indexg < 788.0f)
			{
				QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 787);
				return;
			}
			if (__indexg < 789.0f)
			{
				QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 788);
				return;
			}
			if (__indexg < 790.0f)
			{
				QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 789);
				return;
			}
		}
		if (__indexg < 847.0f)
		{
			if (__indexg < 819.0f)
			{
				if (__indexg < 805.0f)
				{
					if (__indexg < 798.0f)
					{
						if (__indexg < 794.0f)
						{
							if (__indexg < 791.0f)
							{
								QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 790);
								return;
							}
							if (__indexg < 792.0f)
							{
								QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 791);
								return;
							}
							if (__indexg < 793.0f)
							{
								QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 792);
								return;
							}
						}
						if (__indexg < 794.0f)
						{
							QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 793);
							return;
						}
						if (__indexg < 795.0f)
						{
							QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 794);
							return;
						}
						if (__indexg < 796.0f)
						{
							QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 795);
							return;
						}
						if (__indexg < 797.0f)
						{
							QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 796);
							return;
						}
					}
					if (__indexg < 801.0f)
					{
						if (__indexg < 798.0f)
						{
							QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 797);
							return;
						}
						if (__indexg < 799.0f)
						{
							QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 798);
							return;
						}
						if (__indexg < 800.0f)
						{
							QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 799);
							return;
						}
					}
					if (__indexg < 801.0f)
					{
						QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 800);
						return;
					}
					if (__indexg < 802.0f)
					{
						QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 801);
						return;
					}
					if (__indexg < 803.0f)
					{
						QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 802);
						return;
					}
					if (__indexg < 804.0f)
					{
						QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 803);
						return;
					}
				}
				if (__indexg < 812.0f)
				{
					if (__indexg < 808.0f)
					{
						if (__indexg < 805.0f)
						{
							QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 804);
							return;
						}
						if (__indexg < 806.0f)
						{
							QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 805);
							return;
						}
						if (__indexg < 807.0f)
						{
							QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 806);
							return;
						}
					}
					if (__indexg < 808.0f)
					{
						QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 807);
						return;
					}
					if (__indexg < 809.0f)
					{
						QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 808);
						return;
					}
					if (__indexg < 810.0f)
					{
						QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 809);
						return;
					}
					if (__indexg < 811.0f)
					{
						QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 810);
						return;
					}
				}
				if (__indexg < 815.0f)
				{
					if (__indexg < 812.0f)
					{
						QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 811);
						return;
					}
					if (__indexg < 813.0f)
					{
						QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 812);
						return;
					}
					if (__indexg < 814.0f)
					{
						QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 813);
						return;
					}
				}
				if (__indexg < 815.0f)
				{
					QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 814);
					return;
				}
				if (__indexg < 816.0f)
				{
					QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 815);
					return;
				}
				if (__indexg < 817.0f)
				{
					QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 816);
					return;
				}
				if (__indexg < 818.0f)
				{
					QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 817);
					return;
				}
			}
			if (__indexg < 833.0f)
			{
				if (__indexg < 826.0f)
				{
					if (__indexg < 822.0f)
					{
						if (__indexg < 819.0f)
						{
							QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 818);
							return;
						}
						if (__indexg < 820.0f)
						{
							QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 819);
							return;
						}
						if (__indexg < 821.0f)
						{
							QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 820);
							return;
						}
					}
					if (__indexg < 822.0f)
					{
						QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 821);
						return;
					}
					if (__indexg < 823.0f)
					{
						QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 822);
						return;
					}
					if (__indexg < 824.0f)
					{
						QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 823);
						return;
					}
					if (__indexg < 825.0f)
					{
						QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 824);
						return;
					}
				}
				if (__indexg < 829.0f)
				{
					if (__indexg < 826.0f)
					{
						QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 825);
						return;
					}
					if (__indexg < 827.0f)
					{
						QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 826);
						return;
					}
					if (__indexg < 828.0f)
					{
						QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 827);
						return;
					}
				}
				if (__indexg < 829.0f)
				{
					QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 828);
					return;
				}
				if (__indexg < 830.0f)
				{
					QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 829);
					return;
				}
				if (__indexg < 831.0f)
				{
					QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 830);
					return;
				}
				if (__indexg < 832.0f)
				{
					QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 831);
					return;
				}
			}
			if (__indexg < 840.0f)
			{
				if (__indexg < 836.0f)
				{
					if (__indexg < 833.0f)
					{
						QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 832);
						return;
					}
					if (__indexg < 834.0f)
					{
						QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 833);
						return;
					}
					if (__indexg < 835.0f)
					{
						QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 834);
						return;
					}
				}
				if (__indexg < 836.0f)
				{
					QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 835);
					return;
				}
				if (__indexg < 837.0f)
				{
					QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 836);
					return;
				}
				if (__indexg < 838.0f)
				{
					QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 837);
					return;
				}
				if (__indexg < 839.0f)
				{
					QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 838);
					return;
				}
			}
			if (__indexg < 843.0f)
			{
				if (__indexg < 840.0f)
				{
					QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 839);
					return;
				}
				if (__indexg < 841.0f)
				{
					QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 840);
					return;
				}
				if (__indexg < 842.0f)
				{
					QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 841);
					return;
				}
			}
			if (__indexg < 843.0f)
			{
				QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 842);
				return;
			}
			if (__indexg < 844.0f)
			{
				QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 843);
				return;
			}
			if (__indexg < 845.0f)
			{
				QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 844);
				return;
			}
			if (__indexg < 846.0f)
			{
				QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 845);
				return;
			}
		}
		if (__indexg < 875.0f)
		{
			if (__indexg < 861.0f)
			{
				if (__indexg < 854.0f)
				{
					if (__indexg < 850.0f)
					{
						if (__indexg < 847.0f)
						{
							QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 846);
							return;
						}
						if (__indexg < 848.0f)
						{
							QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 847);
							return;
						}
						if (__indexg < 849.0f)
						{
							QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 848);
							return;
						}
					}
					if (__indexg < 850.0f)
					{
						QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 849);
						return;
					}
					if (__indexg < 851.0f)
					{
						QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 850);
						return;
					}
					if (__indexg < 852.0f)
					{
						QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 851);
						return;
					}
					if (__indexg < 853.0f)
					{
						QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 852);
						return;
					}
				}
				if (__indexg < 857.0f)
				{
					if (__indexg < 854.0f)
					{
						QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 853);
						return;
					}
					if (__indexg < 855.0f)
					{
						QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 854);
						return;
					}
					if (__indexg < 856.0f)
					{
						QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 855);
						return;
					}
				}
				if (__indexg < 857.0f)
				{
					QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 856);
					return;
				}
				if (__indexg < 858.0f)
				{
					QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 857);
					return;
				}
				if (__indexg < 859.0f)
				{
					QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 858);
					return;
				}
				if (__indexg < 860.0f)
				{
					QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 859);
					return;
				}
			}
			if (__indexg < 868.0f)
			{
				if (__indexg < 864.0f)
				{
					if (__indexg < 861.0f)
					{
						QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 860);
						return;
					}
					if (__indexg < 862.0f)
					{
						QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 861);
						return;
					}
					if (__indexg < 863.0f)
					{
						QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 862);
						return;
					}
				}
				if (__indexg < 864.0f)
				{
					QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 863);
					return;
				}
				if (__indexg < 865.0f)
				{
					QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 864);
					return;
				}
				if (__indexg < 866.0f)
				{
					QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 865);
					return;
				}
				if (__indexg < 867.0f)
				{
					QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 866);
					return;
				}
			}
			if (__indexg < 871.0f)
			{
				if (__indexg < 868.0f)
				{
					QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 867);
					return;
				}
				if (__indexg < 869.0f)
				{
					QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 868);
					return;
				}
				if (__indexg < 870.0f)
				{
					QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 869);
					return;
				}
			}
			if (__indexg < 871.0f)
			{
				QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 870);
				return;
			}
			if (__indexg < 872.0f)
			{
				QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 871);
				return;
			}
			if (__indexg < 873.0f)
			{
				QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 872);
				return;
			}
			if (__indexg < 874.0f)
			{
				QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 873);
				return;
			}
		}
		if (__indexg < 889.0f)
		{
			if (__indexg < 882.0f)
			{
				if (__indexg < 878.0f)
				{
					if (__indexg < 875.0f)
					{
						QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 874);
						return;
					}
					if (__indexg < 876.0f)
					{
						QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 875);
						return;
					}
					if (__indexg < 877.0f)
					{
						QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 876);
						return;
					}
				}
				if (__indexg < 878.0f)
				{
					QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 877);
					return;
				}
				if (__indexg < 879.0f)
				{
					QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 878);
					return;
				}
				if (__indexg < 880.0f)
				{
					QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 879);
					return;
				}
				if (__indexg < 881.0f)
				{
					QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 880);
					return;
				}
			}
			if (__indexg < 885.0f)
			{
				if (__indexg < 882.0f)
				{
					QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 881);
					return;
				}
				if (__indexg < 883.0f)
				{
					QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 882);
					return;
				}
				if (__indexg < 884.0f)
				{
					QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 883);
					return;
				}
			}
			if (__indexg < 885.0f)
			{
				QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 884);
				return;
			}
			if (__indexg < 886.0f)
			{
				QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 885);
				return;
			}
			if (__indexg < 887.0f)
			{
				QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 886);
				return;
			}
			if (__indexg < 888.0f)
			{
				QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 887);
				return;
			}
		}
		if (__indexg < 896.0f)
		{
			if (__indexg < 892.0f)
			{
				if (__indexg < 889.0f)
				{
					QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 888);
					return;
				}
				if (__indexg < 890.0f)
				{
					QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 889);
					return;
				}
				if (__indexg < 891.0f)
				{
					QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 890);
					return;
				}
			}
			if (__indexg < 892.0f)
			{
				QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 891);
				return;
			}
			if (__indexg < 893.0f)
			{
				QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 892);
				return;
			}
			if (__indexg < 894.0f)
			{
				QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 893);
				return;
			}
			if (__indexg < 895.0f)
			{
				QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 894);
				return;
			}
		}
		if (__indexg < 900.0f)
		{
			if (__indexg < 896.0f)
			{
				QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 895);
				return;
			}
			if (__indexg < 897.0f)
			{
				QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 896);
				return;
			}
			if (__indexg < 898.0f)
			{
				QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 897);
				return;
			}
			if (__indexg < 899.0f)
			{
				QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 898);
				return;
			}
		}
		if (__indexg < 900.0f)
		{
			QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 899);
			return;
		}
		if (__indexg < 901.0f)
		{
			QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 900);
			return;
		}
		if (__indexg < 902.0f)
		{
			QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 901);
			return;
		}
		if (__indexg < 903.0f)
		{
			QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 902);
			return;
		}
	}
	bi::error (bi::sprintf (qstr::bounds_check_failed_0_g_g, __indexg, 903.0f));
	QCPP_RETURNG (g::VR_MONSTER_KINDS_ + 902);
	return;
}


// vr_monster_kinds.qc:153
float VR_MonsterKind_Row (Str xCls)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_MonsterKind_Row);
	float i, ternary, t0;
	// for(float i = 0; i < VR_MONSTER_KINDS_N; i++)
	i = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(i < 129.0f))
			break;
		// if(VR_MONSTER_KINDS[i].cls == xCls) { return VR_MONSTER_KINDS[i].tier > 0 ? i : -1; }
		t0 = QCPP_SEQ ((qc::ArrayGet_VR_MONSTER_KINDS (i * 7.0f), I (OFS_RETURN)), xCls);
		if (QI (t0))
		{
			t0 = (qc::ArrayGet_VR_MONSTER_KINDS ((i * 7.0f) + 3.0f), F (OFS_RETURN)) > 0.0f;
			if (QI (t0))
			{
				ternary = i;
				return ternary;
			}
			ternary = -1.0f;
			return ternary;
		}
		// }
		i = i + 1.0f;
	}
	// return -1;
	return -1.0f;
}

// vr_monster_kinds.qc:164
float VR_MonsterKind_DataHere (float xRow)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_MonsterKind_DataHere);
	// return VR_Has(VR_MONSTER_KINDS[xRow].probe);
	return qc::VR_Has (Str (QI ((qc::ArrayGet_VR_MONSTER_KINDS ((xRow * 7.0f) + 6.0f), F (OFS_RETURN)))));
}

// vr_monster_kinds.qc:170
float VR_MonsterKinds_Helper (Str xName)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_MonsterKinds_Helper);
	float n, t0;
	// float n = strlen(xName);
	n = bi::strlen (xName);
	// if(n > 9 && substring(xName, n - 9, 9) == "_precache") return TRUE;
	if (n > 9.0f && QCPP_SEQ (bi::substring (xName, n - 9.0f, 9.0f).id (), qstr::precache))
	{
		return G->TRUE_;
	}
	// return xName == "monster_SPAWNFLAG_REMOVE_CORPSE" || xName == "monster_add_to_counter" || xName == "monster_use" ||
	t0 = QCPP_SEQ (xName, qstr::monster_spawnflag_remove_corpse) || QCPP_SEQ (xName, qstr::monster_add_to_counter);
	t0 = t0 || QCPP_SEQ (xName, qstr::monster_use);
	// xName == "monster_check_remove_corpse" || xName == "monster_death_use" || xName == "monster_ogre_real" ||
	t0 = t0 || QCPP_SEQ (xName, qstr::monster_check_remove_corpse);
	t0 = t0 || QCPP_SEQ (xName, qstr::monster_death_use);
	t0 = t0 || QCPP_SEQ (xName, qstr::monster_ogre_real);
	// xName == "monster_ThrowGib" || xName == "monster_bbox" || xName == "monster_check_gib" ||
	t0 = t0 || QCPP_SEQ (xName, qstr::monster_throwgib);
	t0 = t0 || QCPP_SEQ (xName, qstr::monster_bbox);
	t0 = t0 || QCPP_SEQ (xName, qstr::monster_check_gib);
	// xName == "monster_deadbody_check" || xName == "monster_death_postcheck" || xName == "monster_death_precheck" ||
	t0 = t0 || QCPP_SEQ (xName, qstr::monster_deadbody_check);
	t0 = t0 || QCPP_SEQ (xName, qstr::monster_death_postcheck);
	t0 = t0 || QCPP_SEQ (xName, qstr::monster_death_precheck);
	// xName == "monster_idle_sound" || xName == "monster_liquid_check" || xName == "monster_sightsound" ||
	t0 = t0 || QCPP_SEQ (xName, qstr::monster_idle_sound);
	t0 = t0 || QCPP_SEQ (xName, qstr::monster_liquid_check);
	t0 = t0 || QCPP_SEQ (xName, qstr::monster_sightsound);
	// xName == "monster_spawn" || xName == "monster_spawndelay" || xName == "monster_start" ||
	t0 = t0 || QCPP_SEQ (xName, qstr::monster_spawn);
	t0 = t0 || QCPP_SEQ (xName, qstr::monster_spawndelay);
	t0 = t0 || QCPP_SEQ (xName, qstr::monster_start);
	// xName == "monster_targets" || xName == "monster_eidolon_wavetrig" || xName == "monster_icegolem_wavetrig" ||
	t0 = t0 || QCPP_SEQ (xName, qstr::monster_targets);
	t0 = t0 || QCPP_SEQ (xName, qstr::monster_eidolon_wavetrig);
	t0 = t0 || QCPP_SEQ (xName, qstr::monster_icegolem_wavetrig);
	// xName == "monster_gibrandomizer" || xName == "monster_base_enforcer";
	t0 = t0 || QCPP_SEQ (xName, qstr::monster_gibrandomizer);
	return t0 || QCPP_SEQ (xName, qstr::monster_base_enforcer);
}

// vr_monster_kinds.qc:186
float VR_MonsterKinds_Unclassified ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_MonsterKinds_Unclassified);
	float n, f, found, i, t0;
	int name;
	// float n = 0;
	n = 0.0f;
	// for(float f = 1; f < 1000000; f++)
	f = 1.0f;
	for (;;)
	{
		frame.loop ();
		if (!(f < 1000000.0f))
			break;
		// string name = functionname(f);
		name = bi::functionname (f).id ();
		// if(name == "") break;
		if (QCPP_SEQ (name, qstr::empty))
		{
			// return n;
			return n;
		}
		// if(substring(name, 0, 3) == "ad_") name = substring(name, 3, -1);
		t0 = QCPP_SEQ (bi::substring (Str (name), 0.0f, 3.0f).id (), qstr::ad);
		if (QI (t0))
		{
			name = bi::substring (Str (name), 3.0f, -1.0f).id ();
		}
		// if(substring(name, 0, 8) != "monster_" || VR_MonsterKinds_Helper(name)) continue;
		t0 = QCPP_SNE (bi::substring (Str (name), 0.0f, 8.0f).id (), qstr::monster);
		if (!QI (t0))
		{
			F (OFS_RETURN) = qc::VR_MonsterKinds_Helper (Str (name));
		}
		if (t0 || F (OFS_RETURN))
		{
			// float found = FALSE;
		}
		else
		{
			found = 0.0f;
			// for(float i = 0; i < VR_MONSTER_KINDS_N && !found; i++) { found = VR_MONSTER_KINDS[i].cls == name; }
			i = 0.0f;
			for (;;)
			{
				frame.loop ();
				if (!((i < 129.0f) && (!found)))
					break;
				found = QCPP_SEQ ((qc::ArrayGet_VR_MONSTER_KINDS (i * 7.0f), I (OFS_RETURN)), name);
				i = i + 1.0f;
			}
			// if(!found)
			if (!QI (found))
			{
				// n++;
				n = n + 1.0f;
				// name));
				bi::dprint (bi::sprintf (qstr::monster_kinds_s_is_not_classified, name));
			}
			// }
		}
		f = f + 1.0f;
	}
	// return n;
	return n;
}

// vr_monster_kinds.qc:207
float VR_MonsterKinds_AllClassified ()
{
	const FnFrame frame (fnum::VR_MonsterKinds_AllClassified);
	float t0;
	// float() VR_MonsterKinds_AllClassified = { return !VR_MonsterKinds_Unclassified(); };
	t0 = !qc::VR_MonsterKinds_Unclassified ();
	return t0;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ArrayGet_VR_MONSTER_KINDS ()
{
	float* const qg = qcvm->globals;
	qc::ArrayGet_VR_MONSTER_KINDS (F (OFS_PARM0));
}
void VR_MonsterKind_Row ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_MonsterKind_Row (Str (I (OFS_PARM0)));
}
void VR_MonsterKind_DataHere ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_MonsterKind_DataHere (F (OFS_PARM0));
}
void VR_MonsterKinds_Helper ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_MonsterKinds_Helper (Str (I (OFS_PARM0)));
}
void VR_MonsterKinds_Unclassified ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_MonsterKinds_Unclassified ();
}
void VR_MonsterKinds_AllClassified ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_MonsterKinds_AllClassified ();
}
} // namespace qct
