// vr_run_enemyrandom.cpp -- the game code of QuakeC's vr_run_enemyrandom.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/vr_run.h"
#include "decls/vr.h"
#include "decls/vr_ad.h"
#include "gview/vr_run_enemyrandom.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace g
{
constexpr int vr_run_er_bad = 14020;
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
constexpr int VR_RunEnemyRandom_Mins = 2987;
constexpr int VR_RunEnemyRandom_Maxs = 2988;
constexpr int VR_RunEnemyRandom_ADHere = 2989;
constexpr int VR_RunEnemyRandom_Crucified = 2990;
constexpr int VR_RunEnemyRandom_Seed = 2991;
constexpr int VR_RunEnemyRandom_Roll = 2992;
constexpr int VR_RunEnemyRandom_Headroom = 2993;
constexpr int VR_RunEnemyRandom_Allowed = 2994;
constexpr int VR_RunEnemyRandom_Swap = 2995;
constexpr int VR_RunEnemyRandom_Become = 2996;
constexpr int VR_RunEnemyRandom_Check = 2997;
constexpr int VR_Run_KindRefused = 2998;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm bounds_check_failed_0_g_g {76598}; // "bounds check failed (0 <= %g < %g is false)\n"
constexpr game::StrImm bounds_check_failed_nl {76599}; // "bounds check failed\n"
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm monster_spider {57080}; // "monster_spider"
constexpr game::StrImm monster_zombie {53635}; // "monster_zombie"
constexpr game::StrImm randomized_enemies_s_refused_on_this {57211}; // "Randomized enemies: %s refused on this map (its spawn fun..."
constexpr game::StrImm vr_run_enemies_check_g_monsters {57210}; // "vr_run_enemies_check: %g monsters looked at, %g swapped (..."
constexpr game::StrImm vr_run_enemies_check_none_of {57209}; // "vr_run_enemies_check: none of %g monsters swapped (mode %..."
constexpr game::StrImm vr_run_enemies_check_s_at {57208}; // "vr_run_enemies_check: %s at %v swapped for %s (mode %g)\n"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// vr_run_enemyrandom.qc:95
void ArrayGet_vr_run_er_bad (float __indexg)
{
	QCPP_ENTERF (24864);
	// nosave float vr_run_er_bad[VR_MONSTER_KINDS_MAX];
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 81.0f)
		{
			if (__indexg < 41.0f)
			{
				if (__indexg < 21.0f)
				{
					if (__indexg < 11.0f)
					{
						if (__indexg < 6.0f)
						{
							if (__indexg < 3.0f)
							{
								if (__indexg < 1.0f)
								{
									QCPP_RETURNG (g::vr_run_er_bad);
									return;
								}
								if (__indexg < 2.0f)
								{
									QCPP_RETURNG (g::vr_run_er_bad + 1);
									return;
								}
							}
							if (__indexg < 3.0f)
							{
								QCPP_RETURNG (g::vr_run_er_bad + 2);
								return;
							}
							if (__indexg < 4.0f)
							{
								QCPP_RETURNG (g::vr_run_er_bad + 3);
								return;
							}
							if (__indexg < 5.0f)
							{
								QCPP_RETURNG (g::vr_run_er_bad + 4);
								return;
							}
						}
						if (__indexg < 8.0f)
						{
							if (__indexg < 6.0f)
							{
								QCPP_RETURNG (g::vr_run_er_bad + 5);
								return;
							}
							if (__indexg < 7.0f)
							{
								QCPP_RETURNG (g::vr_run_er_bad + 6);
								return;
							}
						}
						if (__indexg < 8.0f)
						{
							QCPP_RETURNG (g::vr_run_er_bad + 7);
							return;
						}
						if (__indexg < 9.0f)
						{
							QCPP_RETURNG (g::vr_run_er_bad + 8);
							return;
						}
						if (__indexg < 10.0f)
						{
							QCPP_RETURNG (g::vr_run_er_bad + 9);
							return;
						}
					}
					if (__indexg < 16.0f)
					{
						if (__indexg < 13.0f)
						{
							if (__indexg < 11.0f)
							{
								QCPP_RETURNG (g::vr_run_er_bad + 10);
								return;
							}
							if (__indexg < 12.0f)
							{
								QCPP_RETURNG (g::vr_run_er_bad + 11);
								return;
							}
						}
						if (__indexg < 13.0f)
						{
							QCPP_RETURNG (g::vr_run_er_bad + 12);
							return;
						}
						if (__indexg < 14.0f)
						{
							QCPP_RETURNG (g::vr_run_er_bad + 13);
							return;
						}
						if (__indexg < 15.0f)
						{
							QCPP_RETURNG (g::vr_run_er_bad + 14);
							return;
						}
					}
					if (__indexg < 18.0f)
					{
						if (__indexg < 16.0f)
						{
							QCPP_RETURNG (g::vr_run_er_bad + 15);
							return;
						}
						if (__indexg < 17.0f)
						{
							QCPP_RETURNG (g::vr_run_er_bad + 16);
							return;
						}
					}
					if (__indexg < 18.0f)
					{
						QCPP_RETURNG (g::vr_run_er_bad + 17);
						return;
					}
					if (__indexg < 19.0f)
					{
						QCPP_RETURNG (g::vr_run_er_bad + 18);
						return;
					}
					if (__indexg < 20.0f)
					{
						QCPP_RETURNG (g::vr_run_er_bad + 19);
						return;
					}
				}
				if (__indexg < 31.0f)
				{
					if (__indexg < 26.0f)
					{
						if (__indexg < 23.0f)
						{
							if (__indexg < 21.0f)
							{
								QCPP_RETURNG (g::vr_run_er_bad + 20);
								return;
							}
							if (__indexg < 22.0f)
							{
								QCPP_RETURNG (g::vr_run_er_bad + 21);
								return;
							}
						}
						if (__indexg < 23.0f)
						{
							QCPP_RETURNG (g::vr_run_er_bad + 22);
							return;
						}
						if (__indexg < 24.0f)
						{
							QCPP_RETURNG (g::vr_run_er_bad + 23);
							return;
						}
						if (__indexg < 25.0f)
						{
							QCPP_RETURNG (g::vr_run_er_bad + 24);
							return;
						}
					}
					if (__indexg < 28.0f)
					{
						if (__indexg < 26.0f)
						{
							QCPP_RETURNG (g::vr_run_er_bad + 25);
							return;
						}
						if (__indexg < 27.0f)
						{
							QCPP_RETURNG (g::vr_run_er_bad + 26);
							return;
						}
					}
					if (__indexg < 28.0f)
					{
						QCPP_RETURNG (g::vr_run_er_bad + 27);
						return;
					}
					if (__indexg < 29.0f)
					{
						QCPP_RETURNG (g::vr_run_er_bad + 28);
						return;
					}
					if (__indexg < 30.0f)
					{
						QCPP_RETURNG (g::vr_run_er_bad + 29);
						return;
					}
				}
				if (__indexg < 36.0f)
				{
					if (__indexg < 33.0f)
					{
						if (__indexg < 31.0f)
						{
							QCPP_RETURNG (g::vr_run_er_bad + 30);
							return;
						}
						if (__indexg < 32.0f)
						{
							QCPP_RETURNG (g::vr_run_er_bad + 31);
							return;
						}
					}
					if (__indexg < 33.0f)
					{
						QCPP_RETURNG (g::vr_run_er_bad + 32);
						return;
					}
					if (__indexg < 34.0f)
					{
						QCPP_RETURNG (g::vr_run_er_bad + 33);
						return;
					}
					if (__indexg < 35.0f)
					{
						QCPP_RETURNG (g::vr_run_er_bad + 34);
						return;
					}
				}
				if (__indexg < 38.0f)
				{
					if (__indexg < 36.0f)
					{
						QCPP_RETURNG (g::vr_run_er_bad + 35);
						return;
					}
					if (__indexg < 37.0f)
					{
						QCPP_RETURNG (g::vr_run_er_bad + 36);
						return;
					}
				}
				if (__indexg < 38.0f)
				{
					QCPP_RETURNG (g::vr_run_er_bad + 37);
					return;
				}
				if (__indexg < 39.0f)
				{
					QCPP_RETURNG (g::vr_run_er_bad + 38);
					return;
				}
				if (__indexg < 40.0f)
				{
					QCPP_RETURNG (g::vr_run_er_bad + 39);
					return;
				}
			}
			if (__indexg < 61.0f)
			{
				if (__indexg < 51.0f)
				{
					if (__indexg < 46.0f)
					{
						if (__indexg < 43.0f)
						{
							if (__indexg < 41.0f)
							{
								QCPP_RETURNG (g::vr_run_er_bad + 40);
								return;
							}
							if (__indexg < 42.0f)
							{
								QCPP_RETURNG (g::vr_run_er_bad + 41);
								return;
							}
						}
						if (__indexg < 43.0f)
						{
							QCPP_RETURNG (g::vr_run_er_bad + 42);
							return;
						}
						if (__indexg < 44.0f)
						{
							QCPP_RETURNG (g::vr_run_er_bad + 43);
							return;
						}
						if (__indexg < 45.0f)
						{
							QCPP_RETURNG (g::vr_run_er_bad + 44);
							return;
						}
					}
					if (__indexg < 48.0f)
					{
						if (__indexg < 46.0f)
						{
							QCPP_RETURNG (g::vr_run_er_bad + 45);
							return;
						}
						if (__indexg < 47.0f)
						{
							QCPP_RETURNG (g::vr_run_er_bad + 46);
							return;
						}
					}
					if (__indexg < 48.0f)
					{
						QCPP_RETURNG (g::vr_run_er_bad + 47);
						return;
					}
					if (__indexg < 49.0f)
					{
						QCPP_RETURNG (g::vr_run_er_bad + 48);
						return;
					}
					if (__indexg < 50.0f)
					{
						QCPP_RETURNG (g::vr_run_er_bad + 49);
						return;
					}
				}
				if (__indexg < 56.0f)
				{
					if (__indexg < 53.0f)
					{
						if (__indexg < 51.0f)
						{
							QCPP_RETURNG (g::vr_run_er_bad + 50);
							return;
						}
						if (__indexg < 52.0f)
						{
							QCPP_RETURNG (g::vr_run_er_bad + 51);
							return;
						}
					}
					if (__indexg < 53.0f)
					{
						QCPP_RETURNG (g::vr_run_er_bad + 52);
						return;
					}
					if (__indexg < 54.0f)
					{
						QCPP_RETURNG (g::vr_run_er_bad + 53);
						return;
					}
					if (__indexg < 55.0f)
					{
						QCPP_RETURNG (g::vr_run_er_bad + 54);
						return;
					}
				}
				if (__indexg < 58.0f)
				{
					if (__indexg < 56.0f)
					{
						QCPP_RETURNG (g::vr_run_er_bad + 55);
						return;
					}
					if (__indexg < 57.0f)
					{
						QCPP_RETURNG (g::vr_run_er_bad + 56);
						return;
					}
				}
				if (__indexg < 58.0f)
				{
					QCPP_RETURNG (g::vr_run_er_bad + 57);
					return;
				}
				if (__indexg < 59.0f)
				{
					QCPP_RETURNG (g::vr_run_er_bad + 58);
					return;
				}
				if (__indexg < 60.0f)
				{
					QCPP_RETURNG (g::vr_run_er_bad + 59);
					return;
				}
			}
			if (__indexg < 71.0f)
			{
				if (__indexg < 66.0f)
				{
					if (__indexg < 63.0f)
					{
						if (__indexg < 61.0f)
						{
							QCPP_RETURNG (g::vr_run_er_bad + 60);
							return;
						}
						if (__indexg < 62.0f)
						{
							QCPP_RETURNG (g::vr_run_er_bad + 61);
							return;
						}
					}
					if (__indexg < 63.0f)
					{
						QCPP_RETURNG (g::vr_run_er_bad + 62);
						return;
					}
					if (__indexg < 64.0f)
					{
						QCPP_RETURNG (g::vr_run_er_bad + 63);
						return;
					}
					if (__indexg < 65.0f)
					{
						QCPP_RETURNG (g::vr_run_er_bad + 64);
						return;
					}
				}
				if (__indexg < 68.0f)
				{
					if (__indexg < 66.0f)
					{
						QCPP_RETURNG (g::vr_run_er_bad + 65);
						return;
					}
					if (__indexg < 67.0f)
					{
						QCPP_RETURNG (g::vr_run_er_bad + 66);
						return;
					}
				}
				if (__indexg < 68.0f)
				{
					QCPP_RETURNG (g::vr_run_er_bad + 67);
					return;
				}
				if (__indexg < 69.0f)
				{
					QCPP_RETURNG (g::vr_run_er_bad + 68);
					return;
				}
				if (__indexg < 70.0f)
				{
					QCPP_RETURNG (g::vr_run_er_bad + 69);
					return;
				}
			}
			if (__indexg < 76.0f)
			{
				if (__indexg < 73.0f)
				{
					if (__indexg < 71.0f)
					{
						QCPP_RETURNG (g::vr_run_er_bad + 70);
						return;
					}
					if (__indexg < 72.0f)
					{
						QCPP_RETURNG (g::vr_run_er_bad + 71);
						return;
					}
				}
				if (__indexg < 73.0f)
				{
					QCPP_RETURNG (g::vr_run_er_bad + 72);
					return;
				}
				if (__indexg < 74.0f)
				{
					QCPP_RETURNG (g::vr_run_er_bad + 73);
					return;
				}
				if (__indexg < 75.0f)
				{
					QCPP_RETURNG (g::vr_run_er_bad + 74);
					return;
				}
			}
			if (__indexg < 78.0f)
			{
				if (__indexg < 76.0f)
				{
					QCPP_RETURNG (g::vr_run_er_bad + 75);
					return;
				}
				if (__indexg < 77.0f)
				{
					QCPP_RETURNG (g::vr_run_er_bad + 76);
					return;
				}
			}
			if (__indexg < 78.0f)
			{
				QCPP_RETURNG (g::vr_run_er_bad + 77);
				return;
			}
			if (__indexg < 79.0f)
			{
				QCPP_RETURNG (g::vr_run_er_bad + 78);
				return;
			}
			if (__indexg < 80.0f)
			{
				QCPP_RETURNG (g::vr_run_er_bad + 79);
				return;
			}
		}
		if (__indexg < 121.0f)
		{
			if (__indexg < 101.0f)
			{
				if (__indexg < 91.0f)
				{
					if (__indexg < 86.0f)
					{
						if (__indexg < 83.0f)
						{
							if (__indexg < 81.0f)
							{
								QCPP_RETURNG (g::vr_run_er_bad + 80);
								return;
							}
							if (__indexg < 82.0f)
							{
								QCPP_RETURNG (g::vr_run_er_bad + 81);
								return;
							}
						}
						if (__indexg < 83.0f)
						{
							QCPP_RETURNG (g::vr_run_er_bad + 82);
							return;
						}
						if (__indexg < 84.0f)
						{
							QCPP_RETURNG (g::vr_run_er_bad + 83);
							return;
						}
						if (__indexg < 85.0f)
						{
							QCPP_RETURNG (g::vr_run_er_bad + 84);
							return;
						}
					}
					if (__indexg < 88.0f)
					{
						if (__indexg < 86.0f)
						{
							QCPP_RETURNG (g::vr_run_er_bad + 85);
							return;
						}
						if (__indexg < 87.0f)
						{
							QCPP_RETURNG (g::vr_run_er_bad + 86);
							return;
						}
					}
					if (__indexg < 88.0f)
					{
						QCPP_RETURNG (g::vr_run_er_bad + 87);
						return;
					}
					if (__indexg < 89.0f)
					{
						QCPP_RETURNG (g::vr_run_er_bad + 88);
						return;
					}
					if (__indexg < 90.0f)
					{
						QCPP_RETURNG (g::vr_run_er_bad + 89);
						return;
					}
				}
				if (__indexg < 96.0f)
				{
					if (__indexg < 93.0f)
					{
						if (__indexg < 91.0f)
						{
							QCPP_RETURNG (g::vr_run_er_bad + 90);
							return;
						}
						if (__indexg < 92.0f)
						{
							QCPP_RETURNG (g::vr_run_er_bad + 91);
							return;
						}
					}
					if (__indexg < 93.0f)
					{
						QCPP_RETURNG (g::vr_run_er_bad + 92);
						return;
					}
					if (__indexg < 94.0f)
					{
						QCPP_RETURNG (g::vr_run_er_bad + 93);
						return;
					}
					if (__indexg < 95.0f)
					{
						QCPP_RETURNG (g::vr_run_er_bad + 94);
						return;
					}
				}
				if (__indexg < 98.0f)
				{
					if (__indexg < 96.0f)
					{
						QCPP_RETURNG (g::vr_run_er_bad + 95);
						return;
					}
					if (__indexg < 97.0f)
					{
						QCPP_RETURNG (g::vr_run_er_bad + 96);
						return;
					}
				}
				if (__indexg < 98.0f)
				{
					QCPP_RETURNG (g::vr_run_er_bad + 97);
					return;
				}
				if (__indexg < 99.0f)
				{
					QCPP_RETURNG (g::vr_run_er_bad + 98);
					return;
				}
				if (__indexg < 100.0f)
				{
					QCPP_RETURNG (g::vr_run_er_bad + 99);
					return;
				}
			}
			if (__indexg < 111.0f)
			{
				if (__indexg < 106.0f)
				{
					if (__indexg < 103.0f)
					{
						if (__indexg < 101.0f)
						{
							QCPP_RETURNG (g::vr_run_er_bad + 100);
							return;
						}
						if (__indexg < 102.0f)
						{
							QCPP_RETURNG (g::vr_run_er_bad + 101);
							return;
						}
					}
					if (__indexg < 103.0f)
					{
						QCPP_RETURNG (g::vr_run_er_bad + 102);
						return;
					}
					if (__indexg < 104.0f)
					{
						QCPP_RETURNG (g::vr_run_er_bad + 103);
						return;
					}
					if (__indexg < 105.0f)
					{
						QCPP_RETURNG (g::vr_run_er_bad + 104);
						return;
					}
				}
				if (__indexg < 108.0f)
				{
					if (__indexg < 106.0f)
					{
						QCPP_RETURNG (g::vr_run_er_bad + 105);
						return;
					}
					if (__indexg < 107.0f)
					{
						QCPP_RETURNG (g::vr_run_er_bad + 106);
						return;
					}
				}
				if (__indexg < 108.0f)
				{
					QCPP_RETURNG (g::vr_run_er_bad + 107);
					return;
				}
				if (__indexg < 109.0f)
				{
					QCPP_RETURNG (g::vr_run_er_bad + 108);
					return;
				}
				if (__indexg < 110.0f)
				{
					QCPP_RETURNG (g::vr_run_er_bad + 109);
					return;
				}
			}
			if (__indexg < 116.0f)
			{
				if (__indexg < 113.0f)
				{
					if (__indexg < 111.0f)
					{
						QCPP_RETURNG (g::vr_run_er_bad + 110);
						return;
					}
					if (__indexg < 112.0f)
					{
						QCPP_RETURNG (g::vr_run_er_bad + 111);
						return;
					}
				}
				if (__indexg < 113.0f)
				{
					QCPP_RETURNG (g::vr_run_er_bad + 112);
					return;
				}
				if (__indexg < 114.0f)
				{
					QCPP_RETURNG (g::vr_run_er_bad + 113);
					return;
				}
				if (__indexg < 115.0f)
				{
					QCPP_RETURNG (g::vr_run_er_bad + 114);
					return;
				}
			}
			if (__indexg < 118.0f)
			{
				if (__indexg < 116.0f)
				{
					QCPP_RETURNG (g::vr_run_er_bad + 115);
					return;
				}
				if (__indexg < 117.0f)
				{
					QCPP_RETURNG (g::vr_run_er_bad + 116);
					return;
				}
			}
			if (__indexg < 118.0f)
			{
				QCPP_RETURNG (g::vr_run_er_bad + 117);
				return;
			}
			if (__indexg < 119.0f)
			{
				QCPP_RETURNG (g::vr_run_er_bad + 118);
				return;
			}
			if (__indexg < 120.0f)
			{
				QCPP_RETURNG (g::vr_run_er_bad + 119);
				return;
			}
		}
		if (__indexg < 141.0f)
		{
			if (__indexg < 131.0f)
			{
				if (__indexg < 126.0f)
				{
					if (__indexg < 123.0f)
					{
						if (__indexg < 121.0f)
						{
							QCPP_RETURNG (g::vr_run_er_bad + 120);
							return;
						}
						if (__indexg < 122.0f)
						{
							QCPP_RETURNG (g::vr_run_er_bad + 121);
							return;
						}
					}
					if (__indexg < 123.0f)
					{
						QCPP_RETURNG (g::vr_run_er_bad + 122);
						return;
					}
					if (__indexg < 124.0f)
					{
						QCPP_RETURNG (g::vr_run_er_bad + 123);
						return;
					}
					if (__indexg < 125.0f)
					{
						QCPP_RETURNG (g::vr_run_er_bad + 124);
						return;
					}
				}
				if (__indexg < 128.0f)
				{
					if (__indexg < 126.0f)
					{
						QCPP_RETURNG (g::vr_run_er_bad + 125);
						return;
					}
					if (__indexg < 127.0f)
					{
						QCPP_RETURNG (g::vr_run_er_bad + 126);
						return;
					}
				}
				if (__indexg < 128.0f)
				{
					QCPP_RETURNG (g::vr_run_er_bad + 127);
					return;
				}
				if (__indexg < 129.0f)
				{
					QCPP_RETURNG (g::vr_run_er_bad + 128);
					return;
				}
				if (__indexg < 130.0f)
				{
					QCPP_RETURNG (g::vr_run_er_bad + 129);
					return;
				}
			}
			if (__indexg < 136.0f)
			{
				if (__indexg < 133.0f)
				{
					if (__indexg < 131.0f)
					{
						QCPP_RETURNG (g::vr_run_er_bad + 130);
						return;
					}
					if (__indexg < 132.0f)
					{
						QCPP_RETURNG (g::vr_run_er_bad + 131);
						return;
					}
				}
				if (__indexg < 133.0f)
				{
					QCPP_RETURNG (g::vr_run_er_bad + 132);
					return;
				}
				if (__indexg < 134.0f)
				{
					QCPP_RETURNG (g::vr_run_er_bad + 133);
					return;
				}
				if (__indexg < 135.0f)
				{
					QCPP_RETURNG (g::vr_run_er_bad + 134);
					return;
				}
			}
			if (__indexg < 138.0f)
			{
				if (__indexg < 136.0f)
				{
					QCPP_RETURNG (g::vr_run_er_bad + 135);
					return;
				}
				if (__indexg < 137.0f)
				{
					QCPP_RETURNG (g::vr_run_er_bad + 136);
					return;
				}
			}
			if (__indexg < 138.0f)
			{
				QCPP_RETURNG (g::vr_run_er_bad + 137);
				return;
			}
			if (__indexg < 139.0f)
			{
				QCPP_RETURNG (g::vr_run_er_bad + 138);
				return;
			}
			if (__indexg < 140.0f)
			{
				QCPP_RETURNG (g::vr_run_er_bad + 139);
				return;
			}
		}
		if (__indexg < 151.0f)
		{
			if (__indexg < 146.0f)
			{
				if (__indexg < 143.0f)
				{
					if (__indexg < 141.0f)
					{
						QCPP_RETURNG (g::vr_run_er_bad + 140);
						return;
					}
					if (__indexg < 142.0f)
					{
						QCPP_RETURNG (g::vr_run_er_bad + 141);
						return;
					}
				}
				if (__indexg < 143.0f)
				{
					QCPP_RETURNG (g::vr_run_er_bad + 142);
					return;
				}
				if (__indexg < 144.0f)
				{
					QCPP_RETURNG (g::vr_run_er_bad + 143);
					return;
				}
				if (__indexg < 145.0f)
				{
					QCPP_RETURNG (g::vr_run_er_bad + 144);
					return;
				}
			}
			if (__indexg < 148.0f)
			{
				if (__indexg < 146.0f)
				{
					QCPP_RETURNG (g::vr_run_er_bad + 145);
					return;
				}
				if (__indexg < 147.0f)
				{
					QCPP_RETURNG (g::vr_run_er_bad + 146);
					return;
				}
			}
			if (__indexg < 148.0f)
			{
				QCPP_RETURNG (g::vr_run_er_bad + 147);
				return;
			}
			if (__indexg < 149.0f)
			{
				QCPP_RETURNG (g::vr_run_er_bad + 148);
				return;
			}
			if (__indexg < 150.0f)
			{
				QCPP_RETURNG (g::vr_run_er_bad + 149);
				return;
			}
		}
		if (__indexg < 156.0f)
		{
			if (__indexg < 153.0f)
			{
				if (__indexg < 151.0f)
				{
					QCPP_RETURNG (g::vr_run_er_bad + 150);
					return;
				}
				if (__indexg < 152.0f)
				{
					QCPP_RETURNG (g::vr_run_er_bad + 151);
					return;
				}
			}
			if (__indexg < 153.0f)
			{
				QCPP_RETURNG (g::vr_run_er_bad + 152);
				return;
			}
			if (__indexg < 154.0f)
			{
				QCPP_RETURNG (g::vr_run_er_bad + 153);
				return;
			}
			if (__indexg < 155.0f)
			{
				QCPP_RETURNG (g::vr_run_er_bad + 154);
				return;
			}
		}
		if (__indexg < 158.0f)
		{
			if (__indexg < 156.0f)
			{
				QCPP_RETURNG (g::vr_run_er_bad + 155);
				return;
			}
			if (__indexg < 157.0f)
			{
				QCPP_RETURNG (g::vr_run_er_bad + 156);
				return;
			}
		}
		if (__indexg < 158.0f)
		{
			QCPP_RETURNG (g::vr_run_er_bad + 157);
			return;
		}
		if (__indexg < 159.0f)
		{
			QCPP_RETURNG (g::vr_run_er_bad + 158);
			return;
		}
		if (__indexg < 160.0f)
		{
			QCPP_RETURNG (g::vr_run_er_bad + 159);
			return;
		}
	}
	bi::error (bi::sprintf (qstr::bounds_check_failed_0_g_g, __indexg, 160.0f));
	QCPP_RETURNG (g::vr_run_er_bad + 159);
	return;
}

// vr_run_enemyrandom.qc:95
void ArraySet_vr_run_er_bad (float indexs___, float value___)
{
	QCPP_ENTERF (24865);
	// nosave float vr_run_er_bad[VR_MONSTER_KINDS_MAX];
	if (!(indexs___ < 0.0f))
	{
		if (!(indexs___ >= 160.0f))
		{
			if (indexs___ < 81.0f)
			{
				if (indexs___ < 41.0f)
				{
					if (indexs___ < 21.0f)
					{
						if (indexs___ < 11.0f)
						{
							if (indexs___ < 6.0f)
							{
								if (indexs___ < 3.0f)
								{
									if (indexs___ < 1.0f)
									{
										G->vr_run_er_bad[0] = value___;
										QCPP_LEAVE ();
										return;
									}
									if (indexs___ < 2.0f)
									{
										G->vr_run_er_bad[1] = value___;
										QCPP_LEAVE ();
										return;
									}
								}
								if (indexs___ < 3.0f)
								{
									G->vr_run_er_bad[2] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 4.0f)
								{
									G->vr_run_er_bad[3] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 5.0f)
								{
									G->vr_run_er_bad[4] = value___;
									QCPP_LEAVE ();
									return;
								}
							}
							if (indexs___ < 8.0f)
							{
								if (indexs___ < 6.0f)
								{
									G->vr_run_er_bad[5] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 7.0f)
								{
									G->vr_run_er_bad[6] = value___;
									QCPP_LEAVE ();
									return;
								}
							}
							if (indexs___ < 8.0f)
							{
								G->vr_run_er_bad[7] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 9.0f)
							{
								G->vr_run_er_bad[8] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 10.0f)
							{
								G->vr_run_er_bad[9] = value___;
								QCPP_LEAVE ();
								return;
							}
						}
						if (indexs___ < 16.0f)
						{
							if (indexs___ < 13.0f)
							{
								if (indexs___ < 11.0f)
								{
									G->vr_run_er_bad[10] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 12.0f)
								{
									G->vr_run_er_bad[11] = value___;
									QCPP_LEAVE ();
									return;
								}
							}
							if (indexs___ < 13.0f)
							{
								G->vr_run_er_bad[12] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 14.0f)
							{
								G->vr_run_er_bad[13] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 15.0f)
							{
								G->vr_run_er_bad[14] = value___;
								QCPP_LEAVE ();
								return;
							}
						}
						if (indexs___ < 18.0f)
						{
							if (indexs___ < 16.0f)
							{
								G->vr_run_er_bad[15] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 17.0f)
							{
								G->vr_run_er_bad[16] = value___;
								QCPP_LEAVE ();
								return;
							}
						}
						if (indexs___ < 18.0f)
						{
							G->vr_run_er_bad[17] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 19.0f)
						{
							G->vr_run_er_bad[18] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 20.0f)
						{
							G->vr_run_er_bad[19] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 31.0f)
					{
						if (indexs___ < 26.0f)
						{
							if (indexs___ < 23.0f)
							{
								if (indexs___ < 21.0f)
								{
									G->vr_run_er_bad[20] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 22.0f)
								{
									G->vr_run_er_bad[21] = value___;
									QCPP_LEAVE ();
									return;
								}
							}
							if (indexs___ < 23.0f)
							{
								G->vr_run_er_bad[22] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 24.0f)
							{
								G->vr_run_er_bad[23] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 25.0f)
							{
								G->vr_run_er_bad[24] = value___;
								QCPP_LEAVE ();
								return;
							}
						}
						if (indexs___ < 28.0f)
						{
							if (indexs___ < 26.0f)
							{
								G->vr_run_er_bad[25] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 27.0f)
							{
								G->vr_run_er_bad[26] = value___;
								QCPP_LEAVE ();
								return;
							}
						}
						if (indexs___ < 28.0f)
						{
							G->vr_run_er_bad[27] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 29.0f)
						{
							G->vr_run_er_bad[28] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 30.0f)
						{
							G->vr_run_er_bad[29] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 36.0f)
					{
						if (indexs___ < 33.0f)
						{
							if (indexs___ < 31.0f)
							{
								G->vr_run_er_bad[30] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 32.0f)
							{
								G->vr_run_er_bad[31] = value___;
								QCPP_LEAVE ();
								return;
							}
						}
						if (indexs___ < 33.0f)
						{
							G->vr_run_er_bad[32] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 34.0f)
						{
							G->vr_run_er_bad[33] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 35.0f)
						{
							G->vr_run_er_bad[34] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 38.0f)
					{
						if (indexs___ < 36.0f)
						{
							G->vr_run_er_bad[35] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 37.0f)
						{
							G->vr_run_er_bad[36] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 38.0f)
					{
						G->vr_run_er_bad[37] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 39.0f)
					{
						G->vr_run_er_bad[38] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 40.0f)
					{
						G->vr_run_er_bad[39] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 61.0f)
				{
					if (indexs___ < 51.0f)
					{
						if (indexs___ < 46.0f)
						{
							if (indexs___ < 43.0f)
							{
								if (indexs___ < 41.0f)
								{
									G->vr_run_er_bad[40] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 42.0f)
								{
									G->vr_run_er_bad[41] = value___;
									QCPP_LEAVE ();
									return;
								}
							}
							if (indexs___ < 43.0f)
							{
								G->vr_run_er_bad[42] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 44.0f)
							{
								G->vr_run_er_bad[43] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 45.0f)
							{
								G->vr_run_er_bad[44] = value___;
								QCPP_LEAVE ();
								return;
							}
						}
						if (indexs___ < 48.0f)
						{
							if (indexs___ < 46.0f)
							{
								G->vr_run_er_bad[45] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 47.0f)
							{
								G->vr_run_er_bad[46] = value___;
								QCPP_LEAVE ();
								return;
							}
						}
						if (indexs___ < 48.0f)
						{
							G->vr_run_er_bad[47] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 49.0f)
						{
							G->vr_run_er_bad[48] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 50.0f)
						{
							G->vr_run_er_bad[49] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 56.0f)
					{
						if (indexs___ < 53.0f)
						{
							if (indexs___ < 51.0f)
							{
								G->vr_run_er_bad[50] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 52.0f)
							{
								G->vr_run_er_bad[51] = value___;
								QCPP_LEAVE ();
								return;
							}
						}
						if (indexs___ < 53.0f)
						{
							G->vr_run_er_bad[52] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 54.0f)
						{
							G->vr_run_er_bad[53] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 55.0f)
						{
							G->vr_run_er_bad[54] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 58.0f)
					{
						if (indexs___ < 56.0f)
						{
							G->vr_run_er_bad[55] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 57.0f)
						{
							G->vr_run_er_bad[56] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 58.0f)
					{
						G->vr_run_er_bad[57] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 59.0f)
					{
						G->vr_run_er_bad[58] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 60.0f)
					{
						G->vr_run_er_bad[59] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 71.0f)
				{
					if (indexs___ < 66.0f)
					{
						if (indexs___ < 63.0f)
						{
							if (indexs___ < 61.0f)
							{
								G->vr_run_er_bad[60] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 62.0f)
							{
								G->vr_run_er_bad[61] = value___;
								QCPP_LEAVE ();
								return;
							}
						}
						if (indexs___ < 63.0f)
						{
							G->vr_run_er_bad[62] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 64.0f)
						{
							G->vr_run_er_bad[63] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 65.0f)
						{
							G->vr_run_er_bad[64] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 68.0f)
					{
						if (indexs___ < 66.0f)
						{
							G->vr_run_er_bad[65] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 67.0f)
						{
							G->vr_run_er_bad[66] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 68.0f)
					{
						G->vr_run_er_bad[67] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 69.0f)
					{
						G->vr_run_er_bad[68] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 70.0f)
					{
						G->vr_run_er_bad[69] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 76.0f)
				{
					if (indexs___ < 73.0f)
					{
						if (indexs___ < 71.0f)
						{
							G->vr_run_er_bad[70] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 72.0f)
						{
							G->vr_run_er_bad[71] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 73.0f)
					{
						G->vr_run_er_bad[72] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 74.0f)
					{
						G->vr_run_er_bad[73] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 75.0f)
					{
						G->vr_run_er_bad[74] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 78.0f)
				{
					if (indexs___ < 76.0f)
					{
						G->vr_run_er_bad[75] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 77.0f)
					{
						G->vr_run_er_bad[76] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 78.0f)
				{
					G->vr_run_er_bad[77] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 79.0f)
				{
					G->vr_run_er_bad[78] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 80.0f)
				{
					G->vr_run_er_bad[79] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 121.0f)
			{
				if (indexs___ < 101.0f)
				{
					if (indexs___ < 91.0f)
					{
						if (indexs___ < 86.0f)
						{
							if (indexs___ < 83.0f)
							{
								if (indexs___ < 81.0f)
								{
									G->vr_run_er_bad[80] = value___;
									QCPP_LEAVE ();
									return;
								}
								if (indexs___ < 82.0f)
								{
									G->vr_run_er_bad[81] = value___;
									QCPP_LEAVE ();
									return;
								}
							}
							if (indexs___ < 83.0f)
							{
								G->vr_run_er_bad[82] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 84.0f)
							{
								G->vr_run_er_bad[83] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 85.0f)
							{
								G->vr_run_er_bad[84] = value___;
								QCPP_LEAVE ();
								return;
							}
						}
						if (indexs___ < 88.0f)
						{
							if (indexs___ < 86.0f)
							{
								G->vr_run_er_bad[85] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 87.0f)
							{
								G->vr_run_er_bad[86] = value___;
								QCPP_LEAVE ();
								return;
							}
						}
						if (indexs___ < 88.0f)
						{
							G->vr_run_er_bad[87] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 89.0f)
						{
							G->vr_run_er_bad[88] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 90.0f)
						{
							G->vr_run_er_bad[89] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 96.0f)
					{
						if (indexs___ < 93.0f)
						{
							if (indexs___ < 91.0f)
							{
								G->vr_run_er_bad[90] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 92.0f)
							{
								G->vr_run_er_bad[91] = value___;
								QCPP_LEAVE ();
								return;
							}
						}
						if (indexs___ < 93.0f)
						{
							G->vr_run_er_bad[92] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 94.0f)
						{
							G->vr_run_er_bad[93] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 95.0f)
						{
							G->vr_run_er_bad[94] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 98.0f)
					{
						if (indexs___ < 96.0f)
						{
							G->vr_run_er_bad[95] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 97.0f)
						{
							G->vr_run_er_bad[96] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 98.0f)
					{
						G->vr_run_er_bad[97] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 99.0f)
					{
						G->vr_run_er_bad[98] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 100.0f)
					{
						G->vr_run_er_bad[99] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 111.0f)
				{
					if (indexs___ < 106.0f)
					{
						if (indexs___ < 103.0f)
						{
							if (indexs___ < 101.0f)
							{
								G->vr_run_er_bad[100] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 102.0f)
							{
								G->vr_run_er_bad[101] = value___;
								QCPP_LEAVE ();
								return;
							}
						}
						if (indexs___ < 103.0f)
						{
							G->vr_run_er_bad[102] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 104.0f)
						{
							G->vr_run_er_bad[103] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 105.0f)
						{
							G->vr_run_er_bad[104] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 108.0f)
					{
						if (indexs___ < 106.0f)
						{
							G->vr_run_er_bad[105] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 107.0f)
						{
							G->vr_run_er_bad[106] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 108.0f)
					{
						G->vr_run_er_bad[107] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 109.0f)
					{
						G->vr_run_er_bad[108] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 110.0f)
					{
						G->vr_run_er_bad[109] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 116.0f)
				{
					if (indexs___ < 113.0f)
					{
						if (indexs___ < 111.0f)
						{
							G->vr_run_er_bad[110] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 112.0f)
						{
							G->vr_run_er_bad[111] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 113.0f)
					{
						G->vr_run_er_bad[112] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 114.0f)
					{
						G->vr_run_er_bad[113] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 115.0f)
					{
						G->vr_run_er_bad[114] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 118.0f)
				{
					if (indexs___ < 116.0f)
					{
						G->vr_run_er_bad[115] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 117.0f)
					{
						G->vr_run_er_bad[116] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 118.0f)
				{
					G->vr_run_er_bad[117] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 119.0f)
				{
					G->vr_run_er_bad[118] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 120.0f)
				{
					G->vr_run_er_bad[119] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 141.0f)
			{
				if (indexs___ < 131.0f)
				{
					if (indexs___ < 126.0f)
					{
						if (indexs___ < 123.0f)
						{
							if (indexs___ < 121.0f)
							{
								G->vr_run_er_bad[120] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 122.0f)
							{
								G->vr_run_er_bad[121] = value___;
								QCPP_LEAVE ();
								return;
							}
						}
						if (indexs___ < 123.0f)
						{
							G->vr_run_er_bad[122] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 124.0f)
						{
							G->vr_run_er_bad[123] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 125.0f)
						{
							G->vr_run_er_bad[124] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 128.0f)
					{
						if (indexs___ < 126.0f)
						{
							G->vr_run_er_bad[125] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 127.0f)
						{
							G->vr_run_er_bad[126] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 128.0f)
					{
						G->vr_run_er_bad[127] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 129.0f)
					{
						G->vr_run_er_bad[128] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 130.0f)
					{
						G->vr_run_er_bad[129] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 136.0f)
				{
					if (indexs___ < 133.0f)
					{
						if (indexs___ < 131.0f)
						{
							G->vr_run_er_bad[130] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 132.0f)
						{
							G->vr_run_er_bad[131] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 133.0f)
					{
						G->vr_run_er_bad[132] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 134.0f)
					{
						G->vr_run_er_bad[133] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 135.0f)
					{
						G->vr_run_er_bad[134] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 138.0f)
				{
					if (indexs___ < 136.0f)
					{
						G->vr_run_er_bad[135] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 137.0f)
					{
						G->vr_run_er_bad[136] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 138.0f)
				{
					G->vr_run_er_bad[137] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 139.0f)
				{
					G->vr_run_er_bad[138] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 140.0f)
				{
					G->vr_run_er_bad[139] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 151.0f)
			{
				if (indexs___ < 146.0f)
				{
					if (indexs___ < 143.0f)
					{
						if (indexs___ < 141.0f)
						{
							G->vr_run_er_bad[140] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 142.0f)
						{
							G->vr_run_er_bad[141] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 143.0f)
					{
						G->vr_run_er_bad[142] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 144.0f)
					{
						G->vr_run_er_bad[143] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 145.0f)
					{
						G->vr_run_er_bad[144] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 148.0f)
				{
					if (indexs___ < 146.0f)
					{
						G->vr_run_er_bad[145] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 147.0f)
					{
						G->vr_run_er_bad[146] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 148.0f)
				{
					G->vr_run_er_bad[147] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 149.0f)
				{
					G->vr_run_er_bad[148] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 150.0f)
				{
					G->vr_run_er_bad[149] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 156.0f)
			{
				if (indexs___ < 153.0f)
				{
					if (indexs___ < 151.0f)
					{
						G->vr_run_er_bad[150] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 152.0f)
					{
						G->vr_run_er_bad[151] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 153.0f)
				{
					G->vr_run_er_bad[152] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 154.0f)
				{
					G->vr_run_er_bad[153] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 155.0f)
				{
					G->vr_run_er_bad[154] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 158.0f)
			{
				if (indexs___ < 156.0f)
				{
					G->vr_run_er_bad[155] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 157.0f)
				{
					G->vr_run_er_bad[156] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 158.0f)
			{
				G->vr_run_er_bad[157] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 159.0f)
			{
				G->vr_run_er_bad[158] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 160.0f)
			{
				G->vr_run_er_bad[159] = value___;
				QCPP_LEAVE ();
				return;
			}
		}
	}
	bi::error (qstr::bounds_check_failed_nl);
	QCPP_LEAVE ();
	return;
}


// vr_run_enemyrandom.qc:30
glm::vec3 VR_RunEnemyRandom_Mins (float xRow)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RunEnemyRandom_Mins);
	float t0;
	glm::vec3 ternary;
	// vector(float xRow) VR_RunEnemyRandom_Mins = { return VR_MONSTER_KINDS[xRow].size == 2 ? VEC_HULL2_MIN : VEC_HULL_MIN; };
	t0 = (qc::ArrayGet_VR_MONSTER_KINDS ((xRow * 7.0f) + 2.0f), F (OFS_RETURN)) == 2.0f;
	if (QI (t0))
	{
		ternary = G->VEC_HULL2_MIN_;
		return ternary;
	}
	ternary = G->VEC_HULL_MIN_;
	return ternary;
}

// vr_run_enemyrandom.qc:31
glm::vec3 VR_RunEnemyRandom_Maxs (float xRow)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RunEnemyRandom_Maxs);
	float t0;
	glm::vec3 ternary;
	// vector(float xRow) VR_RunEnemyRandom_Maxs = { return VR_MONSTER_KINDS[xRow].size == 2 ? VEC_HULL2_MAX : '16 16 40'; };
	t0 = (qc::ArrayGet_VR_MONSTER_KINDS ((xRow * 7.0f) + 2.0f), F (OFS_RETURN)) == 2.0f;
	if (QI (t0))
	{
		ternary = G->VEC_HULL2_MAX_;
		return ternary;
	}
	ternary = glm::vec3 (16.0f, 16.0f, 40.0f);
	return ternary;
}

// vr_run_enemyrandom.qc:36
float VR_RunEnemyRandom_ADHere ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RunEnemyRandom_ADHere);
	float t0;
	// if(!cvar_hget(cvarh_vr_ad_mounted)) return FALSE;
	t0 = qbi::cvar_hget (G->cvarh_vr_ad_mounted);
	if (!QI (t0))
	{
		return 0.0f;
	}
	// return AD_Rules() || cvar_hget(cvarh_vr_ad_everywhere);
	t0 = qc::AD_Rules ();
	if (!(t0 != 0.0f))
	{
		F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_ad_everywhere);
	}
	return t0 || F (OFS_RETURN);
}

// vr_run_enemyrandom.qc:44
float VR_RunEnemyRandom_Crucified (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RunEnemyRandom_Crucified);
	float t1 = F (77501); // (read before written on a path: the VM's slot)
	int t0;
	// return (e.classname == "monster_zombie" && (e.spawnflags & 1)) ||
	t0 = QI (QCPP_SEQ (E (e)->classname, qstr::monster_zombie));
	if (t0)
	{
		t1 = (float)((int)E (e)->spawnflags & (int)1.0f);
	}
	t0 = QI (QF (t0) && t1);
	if (!t0)
	{
		// (e.classname == "monster_spider" && AD_Rules() && (e.spawnflags & 4));
		t1 = (QCPP_SEQ (E (e)->classname, qstr::monster_spider) && qc::AD_Rules ()) &&
		     (float)((int)E (e)->spawnflags & (int)4.0f);
	}
	return QF (t0) || t1;
}

// vr_run_enemyrandom.qc:53
void VR_RunEnemyRandom_Seed (Ent e, float salt)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RunEnemyRandom_Seed);
	float c, t3;
	glm::vec3 s;
	// vector s = VR_AGR_SeedOf(e, salt);
	s = qc::VR_AGR_SeedOf (e, salt);
	// float c = VR_AGR_Mod(fabs(rint(vr_map_content_seed)), 30011);
	c = qc::VR_AGR_Mod (qbi::fabs (qbi::rint (G->vr_map_content_seed)), 30011.0f);
	// vr_run_er_state = 1 + VR_AGR_Mod(s_x * 7 + s_y * 13 + s_z * 101 + c * 17, 30260);
	t3 = (s.x * 7.0f) + (s.y * 13.0f);
	t3 = t3 + (s.z * 101.0f);
	G->vr_run_er_state = 1.0f + qc::VR_AGR_Mod (t3 + (c * 17.0f), 30260.0f);
	// };
}

// vr_run_enemyrandom.qc:60
float VR_RunEnemyRandom_Roll ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RunEnemyRandom_Roll);
	// vr_run_er_state = VR_AGR_Mod(vr_run_er_state * 171, 30269);
	G->vr_run_er_state = qc::VR_AGR_Mod (G->vr_run_er_state * 171.0f, 30269.0f);
	// return vr_run_er_state / 30269;
	return G->vr_run_er_state / 30269.0f;
}

// vr_run_enemyrandom.qc:69
float VR_RunEnemyRandom_Headroom (Ent e, float xTop, float to)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RunEnemyRandom_Headroom);
	float top, r, k, t2;
	glm::vec3 at;
	// float top = VR_MONSTER_KINDS[to].top;
	top = (qc::ArrayGet_VR_MONSTER_KINDS ((to * 7.0f) + 5.0f), F (OFS_RETURN));
	// if(top <= xTop) return TRUE;
	if (top <= xTop)
	{
		return G->TRUE_;
	}
	// float r = 15;
	r = 15.0f;
	// if(VR_MONSTER_KINDS[to].size == 2) { r = 31; }
	t2 = (qc::ArrayGet_VR_MONSTER_KINDS ((to * 7.0f) + 2.0f), F (OFS_RETURN)) == 2.0f;
	if (QI (t2))
	{
		r = 31.0f;
	}
	// for(float k = 0; k < 5; k++)
	k = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(k < 5.0f))
			break;
		// vector at = e.origin;
		at = E (e)->origin;
		// if(k == 1 || k == 2) { at_x = at_x + r; }
		if ((k == 1.0f) || (k == 2.0f))
		{
			at.x = at.x + r;
		}
		// if(k == 3 || k == 4) { at_x = at_x - r; }
		if ((k == 3.0f) || (k == 4.0f))
		{
			at.x = at.x - r;
		}
		// if(k == 1 || k == 3) { at_y = at_y + r; }
		if ((k == 1.0f) || (k == 3.0f))
		{
			at.y = at.y + r;
		}
		// if(k == 2 || k == 4) { at_y = at_y - r; }
		if ((k == 2.0f) || (k == 4.0f))
		{
			at.y = at.y - r;
		}
		// traceline(at, at + '0 0 1' * top, TRUE, e);
		bi::traceline (at, at + (glm::vec3 (0.0f, 0.0f, 1.0f) * top), G->TRUE_, e);
		// if(trace_startsolid || trace_allsolid)
		if (G->trace_startsolid || G->trace_allsolid)
		{
			// if(k == 0) return FALSE; // (its origin in solid: no room known)
			if (!(k == 0.0f))
				goto s204476;
			return 0.0f;
		}
		// if(trace_fraction < 1) return FALSE;
		if (G->trace_fraction < 1.0f)
		{
			return 0.0f;
		}
		// }
	s204476:
		k = k + 1.0f;
	}
	// return TRUE;
	return G->TRUE_;
}

// vr_run_enemyrandom.qc:102
float VR_RunEnemyRandom_Allowed (Ent e, float from, float to, float mode)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RunEnemyRandom_Allowed);
	float src, fmove, tmove, t0, t1;
	// if(to != from && vr_run_er_bad[to]) return FALSE;
	t0 = to != from;
	if (QI (t0))
	{
		qc::ArrayGet_vr_run_er_bad (to);
	}
	if (t0 && F (OFS_RETURN))
	{
		return 0.0f;
	}
	// float src = VR_MONSTER_KINDS[to].src;
	src = (qc::ArrayGet_VR_MONSTER_KINDS ((to * 7.0f) + 4.0f), F (OFS_RETURN));
	// float fmove = VR_MONSTER_KINDS[from].move;
	fmove = (qc::ArrayGet_VR_MONSTER_KINDS ((from * 7.0f) + 1.0f), F (OFS_RETURN));
	// float tmove = VR_MONSTER_KINDS[to].move;
	tmove = (qc::ArrayGet_VR_MONSTER_KINDS ((to * 7.0f) + 1.0f), F (OFS_RETURN));
	// if(VR_MONSTER_KINDS[to].tier <= 0 || src == RUN_ER_PACK) return FALSE;
	t0 = (qc::ArrayGet_VR_MONSTER_KINDS ((to * 7.0f) + 3.0f), F (OFS_RETURN)) <= 0.0f;
	t1 = src == G->VR_ATT_DAGGER_;
	if (t0 || t1)
	{
		return 0.0f;
	}
	// if(src == RUN_ER_AD && !VR_RunEnemyRandom_ADHere()) return FALSE;
	t0 = src == G->TRUE_;
	if (QI (t0))
	{
		t1 = !qc::VR_RunEnemyRandom_ADHere ();
	}
	if (t0 && t1)
	{
		return 0.0f;
	}
	// if(src == RUN_ER_EXP && !VR_MonsterKind_DataHere(to)) return FALSE;
	t0 = src == G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
	if (QI (t0))
	{
		t1 = !qc::VR_MonsterKind_DataHere (to);
	}
	if (t0 && t1)
	{
		return 0.0f;
	}
	// if(mode == 1)
	if (mode == 1.0f)
	{
		// if(tmove != fmove || VR_MONSTER_KINDS[to].tier != VR_MONSTER_KINDS[from].tier) return FALSE;
		t0 = tmove != fmove;
		if (!QI (t0))
		{
			qc::ArrayGet_VR_MONSTER_KINDS ((to * 7.0f) + 3.0f);
			F (OFS_PARM0) = (from * 7.0f) + 3.0f;
			t1 = F (OFS_RETURN);
			QCPP_CALL (204531, 1, qct::ArrayGet_VR_MONSTER_KINDS);
			t1 = t1 != F (OFS_RETURN);
		}
		if (!(t0 || t1))
			goto s204546;
		return 0.0f;
	}
	// else if(tmove != fmove && !(fmove == RUN_ER_WALK && tmove == RUN_ER_FLY))
	t0 = tmove != fmove;
	if (QI (t0))
	{
		t1 = !((fmove == G->TRUE_) && (tmove == G->VR_ATT_DAGGER_));
	}
	if (t0 && t1)
	{
		// return FALSE; // (a flyer's spot may be over a drop, a swimmer's is water)
		return 0.0f;
	}
	// if(VR_MONSTER_KINDS[to].cls == "monster_zombie" && (e.spawnflags & 1)) return FALSE; // (1: a zombie's crucifixion)
s204546:
	if (QCPP_SEQ ((qc::ArrayGet_VR_MONSTER_KINDS (to * 7.0f), I (OFS_RETURN)), qstr::monster_zombie) &&
	    (float)((int)E (e)->spawnflags & (int)1.0f))
	{
		return 0.0f;
	}
	// if(VR_MONSTER_KINDS[to].size > VR_MONSTER_KINDS[from].size) return FALSE;
	qc::ArrayGet_VR_MONSTER_KINDS ((to * 7.0f) + 2.0f);
	F (OFS_PARM0) = (from * 7.0f) + 2.0f;
	t0 = F (OFS_RETURN);
	QCPP_CALL (204561, 1, qct::ArrayGet_VR_MONSTER_KINDS);
	if (t0 > F (OFS_RETURN))
	{
		return 0.0f;
	}
	// return VR_RunEnemyRandom_Headroom(e, VR_MONSTER_KINDS[from].top, to);
	qc::ArrayGet_VR_MONSTER_KINDS ((from * 7.0f) + 5.0f);
	return qc::VR_RunEnemyRandom_Headroom (e, F (OFS_RETURN), to);
}

// vr_run_enemyrandom.qc:132
void VR_RunEnemyRandom_Swap (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RunEnemyRandom_Swap);
	float t1 = F (77510); // (read before written on a path: the VM's slot)
	float t2 = F (81445); // (read before written on a path: the VM's slot)
	float mode, b, from, n, i, pick, ambush, flags, ternary, ternary_77508, t0;
	// float mode = cvar_hget(cvarh_vr_run_enemyrandom);
	mode = qbi::cvar_hget (G->cvarh_vr_run_enemyrandom);
	// vr_run_er_lastrow = -1;
	G->vr_run_er_lastrow = -1.0f;
	// vr_run_er_tm = total_monsters;
	G->vr_run_er_tm = G->total_monsters;
	// if(vr_run_er_badmap != mapname)
	if (QI (QCPP_SNE (G->vr_run_er_badmap, G->mapname)))
	{
		// for(float b = 0; b < VR_MONSTER_KINDS_MAX; b++) vr_run_er_bad[b] = FALSE;
		b = 0.0f;
		for (;;)
		{
			frame.loop ();
			if (!(b < 160.0f))
				break;
			qc::ArraySet_vr_run_er_bad (b, 0.0f);
			b = b + 1.0f;
		}
		// vr_run_er_badmap = mapname;
		G->vr_run_er_badmap = G->mapname;
	}
	// if(mode <= 0) return;
	if (mode <= 0.0f)
	{
		return;
	}
	// float from = VR_MonsterKind_Row(self.classname);
	from = qc::VR_MonsterKind_Row (self->classname);
	// if(from < 0 || VR_MONSTER_KINDS[from].src == RUN_ER_PACK || VR_RunEnemyRandom_Crucified(self)) return;
	t0 = from < 0.0f;
	if (!QI (t0))
	{
		qc::ArrayGet_VR_MONSTER_KINDS ((from * 7.0f) + 4.0f);
		t1 = F (OFS_RETURN) == G->VR_ATT_DAGGER_;
	}
	if ((t0 || t1) || qc::VR_RunEnemyRandom_Crucified (self))
	{
		return;
	}
	// if(AD_Rules() && (self.spawnflags & 6)) return; // (AD's placed it for its kind's own: a lying zombie, a ceiling spider)
	t0 = qc::AD_Rules ();
	t1 = t0 != 0.0f;
	if (QI (t1))
	{
		t1 = (float)((int)self->spawnflags & (int)6.0f);
	}
	if (t0 && t1)
	{
		return;
	}
	// float n = 0;
	n = 0.0f;
	// for(i = 0; i < VR_MONSTER_KINDS_N; i++)
	i = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(i < 129.0f))
			break;
		// if(VR_RunEnemyRandom_Allowed(self, from, i, mode)) { n = n + 1; }
		t0 = qc::VR_RunEnemyRandom_Allowed (self, from, i, mode) != 0.0f;
		if (QI (t0))
		{
			n = n + 1.0f;
		}
		// }
		i = i + 1.0f;
	}
	// if(n <= 1) return;
	if (n <= 1.0f)
	{
		return;
	}
	// VR_RunEnemyRandom_Seed(self, 31);
	qc::VR_RunEnemyRandom_Seed (self, 31.0f);
	// float pick = floor(VR_RunEnemyRandom_Roll() * n);
	pick = qbi::floor (qc::VR_RunEnemyRandom_Roll () * n);
	// for(i = 0; i < VR_MONSTER_KINDS_N; i++)
	i = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(i < 129.0f))
			break;
		// if(!VR_RunEnemyRandom_Allowed(self, from, i, mode)) continue;
		t0 = qc::VR_RunEnemyRandom_Allowed (self, from, i, mode);
		if (!QI (t0))
		{
			// if(pick > 0) { pick = pick - 1; continue; }
		}
		else if (pick > 0.0f)
		{
			pick = pick - 1.0f;
			// if(i == from) return; // (it stays what it was: a kind has its own chance too)
		}
		else
		{
			if (i == from)
			{
				return;
			}
			// float ambush = (self.spawnflags & 1) || (self.classname == "monster_zombie" && (self.spawnflags & 2));
			t0 = (float)((int)self->spawnflags & (int)1.0f);
			t1 = t0 != 0.0f;
			if (!QI (t1))
			{
				t1 = QCPP_SEQ (self->classname, qstr::monster_zombie) && (float)((int)self->spawnflags & (int)2.0f);
			}
			ambush = t0 || t1;
			// float flags = self.spawnflags - (self.spawnflags & (AD_Rules() ? 7 : 3));
			t0 = self->spawnflags;
			t1 = self->spawnflags;
			t2 = qc::AD_Rules () != 0.0f;
			if (QI (t2))
			{
				ternary = 7.0f;
			}
			else
			{
				ternary = 3.0f;
			}
			flags = t0 - (float)((int)t1 & (int)ternary);
			// if(ambush)
			if (ambush != 0.0f)
			{
				// flags = flags | (VR_MONSTER_KINDS[i].cls == "monster_zombie" ? 2 : 1);
				t0 = QCPP_SEQ ((qc::ArrayGet_VR_MONSTER_KINDS (i * 7.0f), I (OFS_RETURN)), qstr::monster_zombie);
				if (QI (t0))
				{
					ternary_77508 = 2.0f;
				}
				else
				{
					ternary_77508 = 1.0f;
				}
				flags = (float)((int)flags | (int)ternary_77508);
			}
			// vr_run_er_lastrow = i;
			G->vr_run_er_lastrow = i;
			// VR_RunEnemyRandom_Become(VR_MONSTER_KINDS[i].cls, flags);
			qc::VR_RunEnemyRandom_Become (self,
			                              game::Str (QI ((qc::ArrayGet_VR_MONSTER_KINDS (i * 7.0f), F (OFS_RETURN)))),
			                              flags);
			// return;
			return;
			// }
		}
		i = i + 1.0f;
	}
	// };
}

// vr_run_enemyrandom.qc:173
void VR_RunEnemyRandom_Become (Ent self, game::Str xCls, float xFlags)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RunEnemyRandom_Become);
	// self.classname = xCls;
	self.set (&qfields::classname, xCls);
	// self.spawnflags = xFlags;
	self.set (&qfields::spawnflags, xFlags);
	// self.health = 0;
	self.set (&qfields::health, 0.0f);
	// self.skin = 0;
	self.set (&qfields::skin, 0.0f);
	// AD_ForgetKindKeys(self);
	qc::AD_ForgetKindKeys (self);
	// };
}

// vr_run_enemyrandom.qc:184
float VR_RunEnemyRandom_Check (float mode)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RunEnemyRandom_Check);
	float t1 = F (77511); // (read before written on a path: the VM's slot)
	float t3 = F (77513); // (read before written on a path: the VM's slot)
	float ok, swapped, adin, expin, looked, hash, kl, f, t, t2;
	int e, t0;
	// float ok = TRUE;
	ok = G->TRUE_;
	// float swapped = 0;
	swapped = 0.0f;
	// float adin = 0;
	adin = 0.0f;
	// float expin = 0;
	expin = 0.0f;
	// float looked = 0;
	looked = 0.0f;
	// float hash = 0; // (the outcome: each map monster's kind and place, compared across changes of the kinds' data)
	hash = 0.0f;
	// entity e = nextent(world);
	e = bi::nextent (G->world).ofs ();
	// while(e)
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		// if(e.vr_run_mapclass != "" && !e.vr_run_copy)
		t0 = QI (QCPP_SNE (E (e)->vr_run_mapclass, qstr::empty));
		if (t0)
		{
			t1 = !E (e)->vr_run_copy;
		}
		if (QF (t0) && t1)
		{
			// looked = looked + 1;
			looked = looked + 1.0f;
			// float kl = strlen(e.vr_run_kind);
			kl = bi::strlen (E (e)->vr_run_kind);
			// hash = VR_AGR_Mod(hash * 31 + kl * 7 + str2chr(e.vr_run_kind, 8) * 13 + str2chr(e.vr_run_kind, kl - 1) * 3 +
			t0 = QI ((hash * 31.0f) + (kl * 7.0f));
			t1 = bi::str2chr (E (e)->vr_run_kind, 8.0f) * 13.0f;
			t0 = QI (QF (t0) + t1);
			t1 = bi::str2chr (E (e)->vr_run_kind, kl - 1.0f) * 3.0f;
			t0 = QI (QF (t0) + t1);
			// VR_AGR_Mod(fabs(rint(e.origin_x + e.origin_y * 3)), 1009), 1000003);
			t2 = E (e)->origin.y * 3.0f;
			hash = qc::VR_AGR_Mod (QF (t0) + qc::VR_AGR_Mod (qbi::fabs (qbi::rint (E (e)->origin.x + t2)), 1009.0f),
			                       1000003.0f);
			// if(e.vr_run_mapclass != e.vr_run_kind)
			t1 = E (e)->vr_run_kind.bits ();
			if (QI (QCPP_SNE (E (e)->vr_run_mapclass, QI (t1))))
			{
				// swapped = swapped + 1;
				swapped = swapped + 1.0f;
				// float f = VR_MonsterKind_Row(e.vr_run_mapclass);
				f = qc::VR_MonsterKind_Row (E (e)->vr_run_mapclass);
				// float t = VR_MonsterKind_Row(e.vr_run_kind);
				t = qc::VR_MonsterKind_Row (E (e)->vr_run_kind);
				// if(t >= 0 && VR_MONSTER_KINDS[t].src == RUN_ER_AD) { adin = adin + 1; }
				t0 = QI (t >= 0.0f);
				if (t0)
				{
					qc::ArrayGet_VR_MONSTER_KINDS ((t * 7.0f) + 4.0f);
					t1 = F (OFS_RETURN) == G->TRUE_;
				}
				if (QF (t0) && t1)
				{
					adin = adin + 1.0f;
				}
				// if(t >= 0 && VR_MONSTER_KINDS[t].src == RUN_ER_EXP) { expin = expin + 1; }
				t0 = QI (t >= 0.0f);
				if (t0)
				{
					qc::ArrayGet_VR_MONSTER_KINDS ((t * 7.0f) + 4.0f);
					t1 = F (OFS_RETURN) == G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
				}
				if (QF (t0) && t1)
				{
					expin = expin + 1.0f;
				}
				// if(mode <= 0 || f < 0 || t < 0 || VR_MONSTER_KINDS[t].src == RUN_ER_PACK ||
				t0 = QI ((mode <= 0.0f) || (f < 0.0f));
				t1 = t < 0.0f;
				t0 = QI (QF (t0) || t1);
				if (!t0)
				{
					qc::ArrayGet_VR_MONSTER_KINDS ((t * 7.0f) + 4.0f);
					t1 = F (OFS_RETURN) == G->VR_ATT_DAGGER_;
				}
				t0 = QI (QF (t0) || t1);
				if (!t0)
				{
					// (VR_MONSTER_KINDS[t].src == RUN_ER_AD && !VR_RunEnemyRandom_ADHere()) ||
					qc::ArrayGet_VR_MONSTER_KINDS ((t * 7.0f) + 4.0f);
					t1 = F (OFS_RETURN) == G->TRUE_;
					if (QI (t1))
					{
						t2 = !qc::VR_RunEnemyRandom_ADHere ();
					}
					t1 = t1 && t2;
				}
				t0 = QI (QF (t0) || t1);
				if (!t0)
				{
					// (VR_MONSTER_KINDS[t].src == RUN_ER_EXP && !VR_MonsterKind_DataHere(t)) ||
					qc::ArrayGet_VR_MONSTER_KINDS ((t * 7.0f) + 4.0f);
					t1 = F (OFS_RETURN) == G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
					if (QI (t1))
					{
						t2 = !qc::VR_MonsterKind_DataHere (t);
					}
					t1 = t1 && t2;
				}
				t0 = QI (QF (t0) || t1);
				if (!t0)
				{
					// (mode == 1 && (VR_MONSTER_KINDS[t].move != VR_MONSTER_KINDS[f].move ||
					t1 = mode == 1.0f;
					if (QI (t1))
					{
						qc::ArrayGet_VR_MONSTER_KINDS ((t * 7.0f) + 1.0f);
						F (OFS_PARM0) = (f * 7.0f) + 1.0f;
						t2 = F (OFS_RETURN);
						QCPP_CALL (204830, 1, qct::ArrayGet_VR_MONSTER_KINDS);
						t2 = t2 != F (OFS_RETURN);
						if (!QI (t2))
						{
							// VR_MONSTER_KINDS[t].tier != VR_MONSTER_KINDS[f].tier)))
							qc::ArrayGet_VR_MONSTER_KINDS ((t * 7.0f) + 3.0f);
							F (OFS_PARM0) = (f * 7.0f) + 3.0f;
							t3 = F (OFS_RETURN);
							QCPP_CALL (204839, 1, qct::ArrayGet_VR_MONSTER_KINDS);
							t3 = t3 != F (OFS_RETURN);
						}
						t2 = t2 || t3;
					}
					t1 = t1 && t2;
				}
				if (QF (t0) || t1)
				{
					// ok = FALSE;
					ok = G->cVR_OffHand;
					// e.origin, e.vr_run_kind, mode));
					bi::dprint (bi::sprintf (qstr::vr_run_enemies_check_s_at,
					                         E (e)->vr_run_mapclass.bits (),
					                         E (e)->origin,
					                         E (e)->vr_run_kind.bits (),
					                         mode));
				}
				// e = nextent(e);
			}
		}
		e = bi::nextent (Ent (e)).ofs ();
	}
	// }
	// if(mode > 0 && looked >= 8 && !swapped)
	t0 = QI ((mode > 0.0f) && (looked >= 8.0f));
	if (QF (t0) && (!swapped))
	{
		// ok = FALSE;
		ok = G->cVR_OffHand;
		// dprint(sprintf("vr_run_enemies_check: none of %g monsters swapped (mode %g)\n", looked, mode));
		bi::dprint (bi::sprintf (qstr::vr_run_enemies_check_none_of, looked, mode));
	}
	// looked, swapped, adin, expin, VR_MONSTER_KINDS_N, hash));
	bi::dprint (bi::sprintf (qstr::vr_run_enemies_check_g_monsters, looked, swapped, adin, expin, 129.0f, hash));
	// return ok;
	return ok;
}

// vr_run_enemyrandom.qc:235
void VR_Run_KindRefused ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Run_KindRefused);
	// if(vr_run_er_lastrow < 0) return;
	if (G->vr_run_er_lastrow < 0.0f)
	{
		return;
	}
	// vr_run_er_bad[vr_run_er_lastrow] = TRUE;
	qc::ArraySet_vr_run_er_bad (G->vr_run_er_lastrow, G->TRUE_);
	// total_monsters = vr_run_er_tm;
	G->total_monsters = G->vr_run_er_tm;
	// VR_MONSTER_KINDS[vr_run_er_lastrow].cls));
	qc::ArrayGet_VR_MONSTER_KINDS (G->vr_run_er_lastrow * 7.0f);
	bi::dprint (bi::sprintf (qstr::randomized_enemies_s_refused_on_this, F (OFS_RETURN)));
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ArrayGet_vr_run_er_bad ()
{
	float* const qg = qcvm->globals;
	qc::ArrayGet_vr_run_er_bad (F (OFS_PARM0));
}
void ArraySet_vr_run_er_bad ()
{
	float* const qg = qcvm->globals;
	qc::ArraySet_vr_run_er_bad (F (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void VR_RunEnemyRandom_Mins ()
{
	float* const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_RunEnemyRandom_Mins (F (OFS_PARM0));
	QSETV (OFS_RETURN, r);
}
void VR_RunEnemyRandom_Maxs ()
{
	float* const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_RunEnemyRandom_Maxs (F (OFS_PARM0));
	QSETV (OFS_RETURN, r);
}
void VR_RunEnemyRandom_ADHere ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_RunEnemyRandom_ADHere ();
}
void VR_RunEnemyRandom_Crucified ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_RunEnemyRandom_Crucified (Ent (I (OFS_PARM0)));
}
void VR_RunEnemyRandom_Seed ()
{
	float* const qg = qcvm->globals;
	qc::VR_RunEnemyRandom_Seed (Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void VR_RunEnemyRandom_Roll ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_RunEnemyRandom_Roll ();
}
void VR_RunEnemyRandom_Headroom ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_RunEnemyRandom_Headroom (Ent (I (OFS_PARM0)), F (OFS_PARM1), F (OFS_PARM2));
}
void VR_RunEnemyRandom_Allowed ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_RunEnemyRandom_Allowed (Ent (I (OFS_PARM0)), F (OFS_PARM1), F (OFS_PARM2), F (OFS_PARM3));
}
void VR_RunEnemyRandom_Swap ()
{
	float* const qg = qcvm->globals;
	qc::VR_RunEnemyRandom_Swap (game::self ());
	QCPP_DONEG ();
}
void VR_RunEnemyRandom_Become ()
{
	float* const qg = qcvm->globals;
	qc::VR_RunEnemyRandom_Become (game::self (), game::Str (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void VR_RunEnemyRandom_Check ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_RunEnemyRandom_Check (F (OFS_PARM0));
}
void VR_Run_KindRefused ()
{
	float* const qg = qcvm->globals;
	qc::VR_Run_KindRefused ();
	QCPP_DONEG ();
}
} // namespace qct
