// vr_smallgibs_test.cpp -- the game code of QuakeC's vr_smallgibs_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "decls/vr_smallgibs.h"
#include "decls/base.h"
#include "decls/combat.h"
#include "decls/frikbot.h"
#include "decls/items.h"
#include "decls/player.h"
#include "decls/vr.h"
#include "decls/vr_ad.h"
#include "decls/vr_carry.h"
#include "decls/vr_melee.h"
#include "decls/vr_util.h"
#include "decls/vr_wpnholster.h"
#include "decls/weapons.h"
#include "gview/vr_smallgibs_test.h"
#include "game_fields.h"
#include "game_ent.h"

#ifdef QVR_TESTS

namespace
{
namespace g
{
constexpr int vr_gst_speed = 16381;
constexpr int vr_gst_g = 16267;
constexpr int vr_gst_stuck = 16273;
constexpr int vr_gst_burst = 16327;
} // namespace g
namespace fld
{
constexpr int classname = 28;
constexpr int angles_y = 20;
constexpr int vr_sgib_tstep = 1934;
} // namespace fld
namespace qb
{
constexpr int error = 9;
constexpr int sprintf = 65;
constexpr int findradius = 20;
constexpr int bprint = 21;
constexpr int spawn = 13;
constexpr int setorigin = 3;
constexpr int makevectors = 2;
constexpr int remove = 14;
constexpr int find = 17;
constexpr int cvar_set = 49;
constexpr int ftos = 23;
constexpr int setmodel = 4;
constexpr int propvalue = 118;
constexpr int throwvelocity = 131;
constexpr int strcat = 9630;
constexpr int traceline = 15;
constexpr int cvar = 38;
constexpr int strstrofs = 9680;
constexpr int tracebox = 208;
constexpr int nextent = 41;
constexpr int vectoangles = 44;
constexpr int localcmd = 39;
constexpr int WriteVec3 = 273;
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_SmallGib_TestTarget = 4042;
constexpr int VR_SmallGib_TestGoreMark = 4043;
constexpr int VR_SmallGib_TestGorePrint = 4044;
constexpr int VR_SmallGib_TestBlasts = 4045;
constexpr int VR_SmallGib_TestBlows = 4046;
constexpr int VR_SmallGib_TestSpeedSit = 4047;
constexpr int VR_SmallGib_TestSpeedName = 4048;
constexpr int VR_SmallGib_TestSpeedLaunch = 4049;
constexpr int VR_SmallGib_TestSpeedLanded = 4050;
constexpr int VR_SmallGib_TestNearHealth = 4051;
constexpr int VR_SmallGib_StickName = 4052;
constexpr int VR_SmallGib_StickThrow = 4053;
constexpr int VR_SmallGib_StickRound = 4054;
constexpr int VR_SmallGib_StickFrame = 4055;
constexpr int VR_SmallGib_TestBloodless = 4056;
constexpr int VR_SmallGib_TestHead = 4057;
constexpr int VR_SmallGib_TestImpact = 4058;
constexpr int VR_SmallGib_TestMultOne = 4059;
constexpr int VR_SmallGib_TestMultName = 4060;
constexpr int VR_SmallGib_TestMults = 4061;
constexpr int VR_SmallGib_TestStrstrofsCheck = 4062;
constexpr int VR_SmallGib_TestStrstrofs = 4063;
constexpr int VR_SmallGib_TestStart = 4064;
constexpr int VR_SmallGib_TraceAge = 4065;
constexpr int VR_SmallGib_TraceFrame = 4066;
constexpr int VR_SmallGib_TestUnderfoot = 4067;
constexpr int VR_SmallGib_TestFrame = 4068;
} // namespace fnum
using game::FnFrame;
using game::Ent;
} // namespace

namespace qc
{

// vr_smallgibs_test.qc:380
void ArraySet_vr_gst_g (float indexs___, int value___)
{
	QCPP_ENTERF(24888, 2);
	// entity vr_gst_g[6];
	if (!(indexs___ < 0.0f))
	{
		if (!(indexs___ >= 6.0f))
		{
			if (indexs___ < 4.0f)
			{
				if (indexs___ < 1.0f)
				{
					G->vr_gst_g[0] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 2.0f)
				{
					G->vr_gst_g[1] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 3.0f)
				{
					G->vr_gst_g[2] = value___;
					QCPP_LEAVE(); return;
				}
			}
			if (indexs___ < 4.0f)
			{
				G->vr_gst_g[3] = value___;
				QCPP_LEAVE(); return;
			}
			if (indexs___ < 5.0f)
			{
				G->vr_gst_g[4] = value___;
				QCPP_LEAVE(); return;
			}
			if (indexs___ < 6.0f)
			{
				G->vr_gst_g[5] = value___;
				QCPP_LEAVE(); return;
			}
		}
	}
	QBUILTIN(qb::error, QSTR(76599, "bounds check failed\n"));
	QCPP_LEAVE(); return;
}

// vr_smallgibs_test.qc:383
void ArrayGet_vr_gst_speed (float __indexg)
{
	QCPP_ENTERF(24889, 2);
	// float vr_gst_speed[54];
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 28.0f)
		{
			if (__indexg < 14.0f)
			{
				if (__indexg < 7.0f)
				{
					if (__indexg < 4.0f)
					{
						if (__indexg < 1.0f)
						{
							QCPP_RETURNG(g::vr_gst_speed); return;
						}
						if (__indexg < 2.0f)
						{
							QCPP_RETURNG(g::vr_gst_speed + 1); return;
						}
						if (__indexg < 3.0f)
						{
							QCPP_RETURNG(g::vr_gst_speed + 2); return;
						}
					}
					if (__indexg < 4.0f)
					{
						QCPP_RETURNG(g::vr_gst_speed + 3); return;
					}
					if (__indexg < 5.0f)
					{
						QCPP_RETURNG(g::vr_gst_speed + 4); return;
					}
					if (__indexg < 6.0f)
					{
						QCPP_RETURNG(g::vr_gst_speed + 5); return;
					}
				}
				if (__indexg < 10.0f)
				{
					if (__indexg < 7.0f)
					{
						QCPP_RETURNG(g::vr_gst_speed + 6); return;
					}
					if (__indexg < 8.0f)
					{
						QCPP_RETURNG(g::vr_gst_speed + 7); return;
					}
					if (__indexg < 9.0f)
					{
						QCPP_RETURNG(g::vr_gst_speed + 8); return;
					}
				}
				if (__indexg < 10.0f)
				{
					QCPP_RETURNG(g::vr_gst_speed + 9); return;
				}
				if (__indexg < 11.0f)
				{
					QCPP_RETURNG(g::vr_gst_speed + 10); return;
				}
				if (__indexg < 12.0f)
				{
					QCPP_RETURNG(g::vr_gst_speed + 11); return;
				}
				if (__indexg < 13.0f)
				{
					QCPP_RETURNG(g::vr_gst_speed + 12); return;
				}
			}
			if (__indexg < 21.0f)
			{
				if (__indexg < 17.0f)
				{
					if (__indexg < 14.0f)
					{
						QCPP_RETURNG(g::vr_gst_speed + 13); return;
					}
					if (__indexg < 15.0f)
					{
						QCPP_RETURNG(g::vr_gst_speed + 14); return;
					}
					if (__indexg < 16.0f)
					{
						QCPP_RETURNG(g::vr_gst_speed + 15); return;
					}
				}
				if (__indexg < 17.0f)
				{
					QCPP_RETURNG(g::vr_gst_speed + 16); return;
				}
				if (__indexg < 18.0f)
				{
					QCPP_RETURNG(g::vr_gst_speed + 17); return;
				}
				if (__indexg < 19.0f)
				{
					QCPP_RETURNG(g::vr_gst_speed + 18); return;
				}
				if (__indexg < 20.0f)
				{
					QCPP_RETURNG(g::vr_gst_speed + 19); return;
				}
			}
			if (__indexg < 24.0f)
			{
				if (__indexg < 21.0f)
				{
					QCPP_RETURNG(g::vr_gst_speed + 20); return;
				}
				if (__indexg < 22.0f)
				{
					QCPP_RETURNG(g::vr_gst_speed + 21); return;
				}
				if (__indexg < 23.0f)
				{
					QCPP_RETURNG(g::vr_gst_speed + 22); return;
				}
			}
			if (__indexg < 24.0f)
			{
				QCPP_RETURNG(g::vr_gst_speed + 23); return;
			}
			if (__indexg < 25.0f)
			{
				QCPP_RETURNG(g::vr_gst_speed + 24); return;
			}
			if (__indexg < 26.0f)
			{
				QCPP_RETURNG(g::vr_gst_speed + 25); return;
			}
			if (__indexg < 27.0f)
			{
				QCPP_RETURNG(g::vr_gst_speed + 26); return;
			}
		}
		if (__indexg < 41.0f)
		{
			if (__indexg < 34.0f)
			{
				if (__indexg < 31.0f)
				{
					if (__indexg < 28.0f)
					{
						QCPP_RETURNG(g::vr_gst_speed + 27); return;
					}
					if (__indexg < 29.0f)
					{
						QCPP_RETURNG(g::vr_gst_speed + 28); return;
					}
					if (__indexg < 30.0f)
					{
						QCPP_RETURNG(g::vr_gst_speed + 29); return;
					}
				}
				if (__indexg < 31.0f)
				{
					QCPP_RETURNG(g::vr_gst_speed + 30); return;
				}
				if (__indexg < 32.0f)
				{
					QCPP_RETURNG(g::vr_gst_speed + 31); return;
				}
				if (__indexg < 33.0f)
				{
					QCPP_RETURNG(g::vr_gst_speed + 32); return;
				}
			}
			if (__indexg < 37.0f)
			{
				if (__indexg < 34.0f)
				{
					QCPP_RETURNG(g::vr_gst_speed + 33); return;
				}
				if (__indexg < 35.0f)
				{
					QCPP_RETURNG(g::vr_gst_speed + 34); return;
				}
				if (__indexg < 36.0f)
				{
					QCPP_RETURNG(g::vr_gst_speed + 35); return;
				}
			}
			if (__indexg < 37.0f)
			{
				QCPP_RETURNG(g::vr_gst_speed + 36); return;
			}
			if (__indexg < 38.0f)
			{
				QCPP_RETURNG(g::vr_gst_speed + 37); return;
			}
			if (__indexg < 39.0f)
			{
				QCPP_RETURNG(g::vr_gst_speed + 38); return;
			}
			if (__indexg < 40.0f)
			{
				QCPP_RETURNG(g::vr_gst_speed + 39); return;
			}
		}
		if (__indexg < 48.0f)
		{
			if (__indexg < 44.0f)
			{
				if (__indexg < 41.0f)
				{
					QCPP_RETURNG(g::vr_gst_speed + 40); return;
				}
				if (__indexg < 42.0f)
				{
					QCPP_RETURNG(g::vr_gst_speed + 41); return;
				}
				if (__indexg < 43.0f)
				{
					QCPP_RETURNG(g::vr_gst_speed + 42); return;
				}
			}
			if (__indexg < 44.0f)
			{
				QCPP_RETURNG(g::vr_gst_speed + 43); return;
			}
			if (__indexg < 45.0f)
			{
				QCPP_RETURNG(g::vr_gst_speed + 44); return;
			}
			if (__indexg < 46.0f)
			{
				QCPP_RETURNG(g::vr_gst_speed + 45); return;
			}
			if (__indexg < 47.0f)
			{
				QCPP_RETURNG(g::vr_gst_speed + 46); return;
			}
		}
		if (__indexg < 51.0f)
		{
			if (__indexg < 48.0f)
			{
				QCPP_RETURNG(g::vr_gst_speed + 47); return;
			}
			if (__indexg < 49.0f)
			{
				QCPP_RETURNG(g::vr_gst_speed + 48); return;
			}
			if (__indexg < 50.0f)
			{
				QCPP_RETURNG(g::vr_gst_speed + 49); return;
			}
		}
		if (__indexg < 51.0f)
		{
			QCPP_RETURNG(g::vr_gst_speed + 50); return;
		}
		if (__indexg < 52.0f)
		{
			QCPP_RETURNG(g::vr_gst_speed + 51); return;
		}
		if (__indexg < 53.0f)
		{
			QCPP_RETURNG(g::vr_gst_speed + 52); return;
		}
		if (__indexg < 54.0f)
		{
			QCPP_RETURNG(g::vr_gst_speed + 53); return;
		}
	}
	QBUILTIN(qb::error, QBUILTINF(qb::sprintf, QSTR(76598, "bounds check failed (0 <= %g < %g is false)\n"), __indexg, 54.0f));
	QCPP_RETURNG(g::vr_gst_speed + 53); return;
}

// vr_smallgibs_test.qc:383
void ArraySet_vr_gst_speed (float indexs___, float value___)
{
	QCPP_ENTERF(24890, 2);
	// float vr_gst_speed[54];
	if (!(indexs___ < 0.0f))
	{
		if (!(indexs___ >= 54.0f))
		{
			if (indexs___ < 28.0f)
			{
				if (indexs___ < 14.0f)
				{
					if (indexs___ < 7.0f)
					{
						if (indexs___ < 4.0f)
						{
							if (indexs___ < 1.0f)
							{
								G->vr_gst_speed[0] = value___;
								QCPP_LEAVE(); return;
							}
							if (indexs___ < 2.0f)
							{
								G->vr_gst_speed[1] = value___;
								QCPP_LEAVE(); return;
							}
							if (indexs___ < 3.0f)
							{
								G->vr_gst_speed[2] = value___;
								QCPP_LEAVE(); return;
							}
						}
						if (indexs___ < 4.0f)
						{
							G->vr_gst_speed[3] = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 5.0f)
						{
							G->vr_gst_speed[4] = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 6.0f)
						{
							G->vr_gst_speed[5] = value___;
							QCPP_LEAVE(); return;
						}
					}
					if (indexs___ < 10.0f)
					{
						if (indexs___ < 7.0f)
						{
							G->vr_gst_speed[6] = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 8.0f)
						{
							G->vr_gst_speed[7] = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 9.0f)
						{
							G->vr_gst_speed[8] = value___;
							QCPP_LEAVE(); return;
						}
					}
					if (indexs___ < 10.0f)
					{
						G->vr_gst_speed[9] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 11.0f)
					{
						G->vr_gst_speed[10] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 12.0f)
					{
						G->vr_gst_speed[11] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 13.0f)
					{
						G->vr_gst_speed[12] = value___;
						QCPP_LEAVE(); return;
					}
				}
				if (indexs___ < 21.0f)
				{
					if (indexs___ < 17.0f)
					{
						if (indexs___ < 14.0f)
						{
							G->vr_gst_speed[13] = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 15.0f)
						{
							G->vr_gst_speed[14] = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 16.0f)
						{
							G->vr_gst_speed[15] = value___;
							QCPP_LEAVE(); return;
						}
					}
					if (indexs___ < 17.0f)
					{
						G->vr_gst_speed[16] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 18.0f)
					{
						G->vr_gst_speed[17] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 19.0f)
					{
						G->vr_gst_speed[18] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 20.0f)
					{
						G->vr_gst_speed[19] = value___;
						QCPP_LEAVE(); return;
					}
				}
				if (indexs___ < 24.0f)
				{
					if (indexs___ < 21.0f)
					{
						G->vr_gst_speed[20] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 22.0f)
					{
						G->vr_gst_speed[21] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 23.0f)
					{
						G->vr_gst_speed[22] = value___;
						QCPP_LEAVE(); return;
					}
				}
				if (indexs___ < 24.0f)
				{
					G->vr_gst_speed[23] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 25.0f)
				{
					G->vr_gst_speed[24] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 26.0f)
				{
					G->vr_gst_speed[25] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 27.0f)
				{
					G->vr_gst_speed[26] = value___;
					QCPP_LEAVE(); return;
				}
			}
			if (indexs___ < 41.0f)
			{
				if (indexs___ < 34.0f)
				{
					if (indexs___ < 31.0f)
					{
						if (indexs___ < 28.0f)
						{
							G->vr_gst_speed[27] = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 29.0f)
						{
							G->vr_gst_speed[28] = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 30.0f)
						{
							G->vr_gst_speed[29] = value___;
							QCPP_LEAVE(); return;
						}
					}
					if (indexs___ < 31.0f)
					{
						G->vr_gst_speed[30] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 32.0f)
					{
						G->vr_gst_speed[31] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 33.0f)
					{
						G->vr_gst_speed[32] = value___;
						QCPP_LEAVE(); return;
					}
				}
				if (indexs___ < 37.0f)
				{
					if (indexs___ < 34.0f)
					{
						G->vr_gst_speed[33] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 35.0f)
					{
						G->vr_gst_speed[34] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 36.0f)
					{
						G->vr_gst_speed[35] = value___;
						QCPP_LEAVE(); return;
					}
				}
				if (indexs___ < 37.0f)
				{
					G->vr_gst_speed[36] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 38.0f)
				{
					G->vr_gst_speed[37] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 39.0f)
				{
					G->vr_gst_speed[38] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 40.0f)
				{
					G->vr_gst_speed[39] = value___;
					QCPP_LEAVE(); return;
				}
			}
			if (indexs___ < 48.0f)
			{
				if (indexs___ < 44.0f)
				{
					if (indexs___ < 41.0f)
					{
						G->vr_gst_speed[40] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 42.0f)
					{
						G->vr_gst_speed[41] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 43.0f)
					{
						G->vr_gst_speed[42] = value___;
						QCPP_LEAVE(); return;
					}
				}
				if (indexs___ < 44.0f)
				{
					G->vr_gst_speed[43] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 45.0f)
				{
					G->vr_gst_speed[44] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 46.0f)
				{
					G->vr_gst_speed[45] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 47.0f)
				{
					G->vr_gst_speed[46] = value___;
					QCPP_LEAVE(); return;
				}
			}
			if (indexs___ < 51.0f)
			{
				if (indexs___ < 48.0f)
				{
					G->vr_gst_speed[47] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 49.0f)
				{
					G->vr_gst_speed[48] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 50.0f)
				{
					G->vr_gst_speed[49] = value___;
					QCPP_LEAVE(); return;
				}
			}
			if (indexs___ < 51.0f)
			{
				G->vr_gst_speed[50] = value___;
				QCPP_LEAVE(); return;
			}
			if (indexs___ < 52.0f)
			{
				G->vr_gst_speed[51] = value___;
				QCPP_LEAVE(); return;
			}
			if (indexs___ < 53.0f)
			{
				G->vr_gst_speed[52] = value___;
				QCPP_LEAVE(); return;
			}
			if (indexs___ < 54.0f)
			{
				G->vr_gst_speed[53] = value___;
				QCPP_LEAVE(); return;
			}
		}
	}
	QBUILTIN(qb::error, QSTR(76599, "bounds check failed\n"));
	QCPP_LEAVE(); return;
}

// vr_smallgibs_test.qc:380
void ArrayGet_vr_gst_g (float __indexg)
{
	QCPP_ENTERF(24891, 2);
	// entity vr_gst_g[6];
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 4.0f)
		{
			if (__indexg < 1.0f)
			{
				QCPP_RETURNG(g::vr_gst_g); return;
			}
			if (__indexg < 2.0f)
			{
				QCPP_RETURNG(g::vr_gst_g + 1); return;
			}
			if (__indexg < 3.0f)
			{
				QCPP_RETURNG(g::vr_gst_g + 2); return;
			}
		}
		if (__indexg < 4.0f)
		{
			QCPP_RETURNG(g::vr_gst_g + 3); return;
		}
		if (__indexg < 5.0f)
		{
			QCPP_RETURNG(g::vr_gst_g + 4); return;
		}
		if (__indexg < 6.0f)
		{
			QCPP_RETURNG(g::vr_gst_g + 5); return;
		}
	}
	QBUILTIN(qb::error, QBUILTINF(qb::sprintf, QSTR(76598, "bounds check failed (0 <= %g < %g is false)\n"), __indexg, 6.0f));
	QCPP_RETURNG(g::vr_gst_g + 5); return;
}

// vr_smallgibs_test.qc:381
void ArrayGet_vr_gst_stuck (float __indexg)
{
	QCPP_ENTERF(24892, 2);
	// float vr_gst_stuck[54];
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 28.0f)
		{
			if (__indexg < 14.0f)
			{
				if (__indexg < 7.0f)
				{
					if (__indexg < 4.0f)
					{
						if (__indexg < 1.0f)
						{
							QCPP_RETURNG(g::vr_gst_stuck); return;
						}
						if (__indexg < 2.0f)
						{
							QCPP_RETURNG(g::vr_gst_stuck + 1); return;
						}
						if (__indexg < 3.0f)
						{
							QCPP_RETURNG(g::vr_gst_stuck + 2); return;
						}
					}
					if (__indexg < 4.0f)
					{
						QCPP_RETURNG(g::vr_gst_stuck + 3); return;
					}
					if (__indexg < 5.0f)
					{
						QCPP_RETURNG(g::vr_gst_stuck + 4); return;
					}
					if (__indexg < 6.0f)
					{
						QCPP_RETURNG(g::vr_gst_stuck + 5); return;
					}
				}
				if (__indexg < 10.0f)
				{
					if (__indexg < 7.0f)
					{
						QCPP_RETURNG(g::vr_gst_stuck + 6); return;
					}
					if (__indexg < 8.0f)
					{
						QCPP_RETURNG(g::vr_gst_stuck + 7); return;
					}
					if (__indexg < 9.0f)
					{
						QCPP_RETURNG(g::vr_gst_stuck + 8); return;
					}
				}
				if (__indexg < 10.0f)
				{
					QCPP_RETURNG(g::vr_gst_stuck + 9); return;
				}
				if (__indexg < 11.0f)
				{
					QCPP_RETURNG(g::vr_gst_stuck + 10); return;
				}
				if (__indexg < 12.0f)
				{
					QCPP_RETURNG(g::vr_gst_stuck + 11); return;
				}
				if (__indexg < 13.0f)
				{
					QCPP_RETURNG(g::vr_gst_stuck + 12); return;
				}
			}
			if (__indexg < 21.0f)
			{
				if (__indexg < 17.0f)
				{
					if (__indexg < 14.0f)
					{
						QCPP_RETURNG(g::vr_gst_stuck + 13); return;
					}
					if (__indexg < 15.0f)
					{
						QCPP_RETURNG(g::vr_gst_stuck + 14); return;
					}
					if (__indexg < 16.0f)
					{
						QCPP_RETURNG(g::vr_gst_stuck + 15); return;
					}
				}
				if (__indexg < 17.0f)
				{
					QCPP_RETURNG(g::vr_gst_stuck + 16); return;
				}
				if (__indexg < 18.0f)
				{
					QCPP_RETURNG(g::vr_gst_stuck + 17); return;
				}
				if (__indexg < 19.0f)
				{
					QCPP_RETURNG(g::vr_gst_stuck + 18); return;
				}
				if (__indexg < 20.0f)
				{
					QCPP_RETURNG(g::vr_gst_stuck + 19); return;
				}
			}
			if (__indexg < 24.0f)
			{
				if (__indexg < 21.0f)
				{
					QCPP_RETURNG(g::vr_gst_stuck + 20); return;
				}
				if (__indexg < 22.0f)
				{
					QCPP_RETURNG(g::vr_gst_stuck + 21); return;
				}
				if (__indexg < 23.0f)
				{
					QCPP_RETURNG(g::vr_gst_stuck + 22); return;
				}
			}
			if (__indexg < 24.0f)
			{
				QCPP_RETURNG(g::vr_gst_stuck + 23); return;
			}
			if (__indexg < 25.0f)
			{
				QCPP_RETURNG(g::vr_gst_stuck + 24); return;
			}
			if (__indexg < 26.0f)
			{
				QCPP_RETURNG(g::vr_gst_stuck + 25); return;
			}
			if (__indexg < 27.0f)
			{
				QCPP_RETURNG(g::vr_gst_stuck + 26); return;
			}
		}
		if (__indexg < 41.0f)
		{
			if (__indexg < 34.0f)
			{
				if (__indexg < 31.0f)
				{
					if (__indexg < 28.0f)
					{
						QCPP_RETURNG(g::vr_gst_stuck + 27); return;
					}
					if (__indexg < 29.0f)
					{
						QCPP_RETURNG(g::vr_gst_stuck + 28); return;
					}
					if (__indexg < 30.0f)
					{
						QCPP_RETURNG(g::vr_gst_stuck + 29); return;
					}
				}
				if (__indexg < 31.0f)
				{
					QCPP_RETURNG(g::vr_gst_stuck + 30); return;
				}
				if (__indexg < 32.0f)
				{
					QCPP_RETURNG(g::vr_gst_stuck + 31); return;
				}
				if (__indexg < 33.0f)
				{
					QCPP_RETURNG(g::vr_gst_stuck + 32); return;
				}
			}
			if (__indexg < 37.0f)
			{
				if (__indexg < 34.0f)
				{
					QCPP_RETURNG(g::vr_gst_stuck + 33); return;
				}
				if (__indexg < 35.0f)
				{
					QCPP_RETURNG(g::vr_gst_stuck + 34); return;
				}
				if (__indexg < 36.0f)
				{
					QCPP_RETURNG(g::vr_gst_stuck + 35); return;
				}
			}
			if (__indexg < 37.0f)
			{
				QCPP_RETURNG(g::vr_gst_stuck + 36); return;
			}
			if (__indexg < 38.0f)
			{
				QCPP_RETURNG(g::vr_gst_stuck + 37); return;
			}
			if (__indexg < 39.0f)
			{
				QCPP_RETURNG(g::vr_gst_stuck + 38); return;
			}
			if (__indexg < 40.0f)
			{
				QCPP_RETURNG(g::vr_gst_stuck + 39); return;
			}
		}
		if (__indexg < 48.0f)
		{
			if (__indexg < 44.0f)
			{
				if (__indexg < 41.0f)
				{
					QCPP_RETURNG(g::vr_gst_stuck + 40); return;
				}
				if (__indexg < 42.0f)
				{
					QCPP_RETURNG(g::vr_gst_stuck + 41); return;
				}
				if (__indexg < 43.0f)
				{
					QCPP_RETURNG(g::vr_gst_stuck + 42); return;
				}
			}
			if (__indexg < 44.0f)
			{
				QCPP_RETURNG(g::vr_gst_stuck + 43); return;
			}
			if (__indexg < 45.0f)
			{
				QCPP_RETURNG(g::vr_gst_stuck + 44); return;
			}
			if (__indexg < 46.0f)
			{
				QCPP_RETURNG(g::vr_gst_stuck + 45); return;
			}
			if (__indexg < 47.0f)
			{
				QCPP_RETURNG(g::vr_gst_stuck + 46); return;
			}
		}
		if (__indexg < 51.0f)
		{
			if (__indexg < 48.0f)
			{
				QCPP_RETURNG(g::vr_gst_stuck + 47); return;
			}
			if (__indexg < 49.0f)
			{
				QCPP_RETURNG(g::vr_gst_stuck + 48); return;
			}
			if (__indexg < 50.0f)
			{
				QCPP_RETURNG(g::vr_gst_stuck + 49); return;
			}
		}
		if (__indexg < 51.0f)
		{
			QCPP_RETURNG(g::vr_gst_stuck + 50); return;
		}
		if (__indexg < 52.0f)
		{
			QCPP_RETURNG(g::vr_gst_stuck + 51); return;
		}
		if (__indexg < 53.0f)
		{
			QCPP_RETURNG(g::vr_gst_stuck + 52); return;
		}
		if (__indexg < 54.0f)
		{
			QCPP_RETURNG(g::vr_gst_stuck + 53); return;
		}
	}
	QBUILTIN(qb::error, QBUILTINF(qb::sprintf, QSTR(76598, "bounds check failed (0 <= %g < %g is false)\n"), __indexg, 54.0f));
	QCPP_RETURNG(g::vr_gst_stuck + 53); return;
}

// vr_smallgibs_test.qc:381
void ArraySet_vr_gst_stuck (float indexs___, float value___)
{
	QCPP_ENTERF(24893, 2);
	// float vr_gst_stuck[54];
	if (!(indexs___ < 0.0f))
	{
		if (!(indexs___ >= 54.0f))
		{
			if (indexs___ < 28.0f)
			{
				if (indexs___ < 14.0f)
				{
					if (indexs___ < 7.0f)
					{
						if (indexs___ < 4.0f)
						{
							if (indexs___ < 1.0f)
							{
								G->vr_gst_stuck[0] = value___;
								QCPP_LEAVE(); return;
							}
							if (indexs___ < 2.0f)
							{
								G->vr_gst_stuck[1] = value___;
								QCPP_LEAVE(); return;
							}
							if (indexs___ < 3.0f)
							{
								G->vr_gst_stuck[2] = value___;
								QCPP_LEAVE(); return;
							}
						}
						if (indexs___ < 4.0f)
						{
							G->vr_gst_stuck[3] = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 5.0f)
						{
							G->vr_gst_stuck[4] = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 6.0f)
						{
							G->vr_gst_stuck[5] = value___;
							QCPP_LEAVE(); return;
						}
					}
					if (indexs___ < 10.0f)
					{
						if (indexs___ < 7.0f)
						{
							G->vr_gst_stuck[6] = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 8.0f)
						{
							G->vr_gst_stuck[7] = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 9.0f)
						{
							G->vr_gst_stuck[8] = value___;
							QCPP_LEAVE(); return;
						}
					}
					if (indexs___ < 10.0f)
					{
						G->vr_gst_stuck[9] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 11.0f)
					{
						G->vr_gst_stuck[10] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 12.0f)
					{
						G->vr_gst_stuck[11] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 13.0f)
					{
						G->vr_gst_stuck[12] = value___;
						QCPP_LEAVE(); return;
					}
				}
				if (indexs___ < 21.0f)
				{
					if (indexs___ < 17.0f)
					{
						if (indexs___ < 14.0f)
						{
							G->vr_gst_stuck[13] = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 15.0f)
						{
							G->vr_gst_stuck[14] = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 16.0f)
						{
							G->vr_gst_stuck[15] = value___;
							QCPP_LEAVE(); return;
						}
					}
					if (indexs___ < 17.0f)
					{
						G->vr_gst_stuck[16] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 18.0f)
					{
						G->vr_gst_stuck[17] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 19.0f)
					{
						G->vr_gst_stuck[18] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 20.0f)
					{
						G->vr_gst_stuck[19] = value___;
						QCPP_LEAVE(); return;
					}
				}
				if (indexs___ < 24.0f)
				{
					if (indexs___ < 21.0f)
					{
						G->vr_gst_stuck[20] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 22.0f)
					{
						G->vr_gst_stuck[21] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 23.0f)
					{
						G->vr_gst_stuck[22] = value___;
						QCPP_LEAVE(); return;
					}
				}
				if (indexs___ < 24.0f)
				{
					G->vr_gst_stuck[23] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 25.0f)
				{
					G->vr_gst_stuck[24] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 26.0f)
				{
					G->vr_gst_stuck[25] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 27.0f)
				{
					G->vr_gst_stuck[26] = value___;
					QCPP_LEAVE(); return;
				}
			}
			if (indexs___ < 41.0f)
			{
				if (indexs___ < 34.0f)
				{
					if (indexs___ < 31.0f)
					{
						if (indexs___ < 28.0f)
						{
							G->vr_gst_stuck[27] = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 29.0f)
						{
							G->vr_gst_stuck[28] = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 30.0f)
						{
							G->vr_gst_stuck[29] = value___;
							QCPP_LEAVE(); return;
						}
					}
					if (indexs___ < 31.0f)
					{
						G->vr_gst_stuck[30] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 32.0f)
					{
						G->vr_gst_stuck[31] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 33.0f)
					{
						G->vr_gst_stuck[32] = value___;
						QCPP_LEAVE(); return;
					}
				}
				if (indexs___ < 37.0f)
				{
					if (indexs___ < 34.0f)
					{
						G->vr_gst_stuck[33] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 35.0f)
					{
						G->vr_gst_stuck[34] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 36.0f)
					{
						G->vr_gst_stuck[35] = value___;
						QCPP_LEAVE(); return;
					}
				}
				if (indexs___ < 37.0f)
				{
					G->vr_gst_stuck[36] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 38.0f)
				{
					G->vr_gst_stuck[37] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 39.0f)
				{
					G->vr_gst_stuck[38] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 40.0f)
				{
					G->vr_gst_stuck[39] = value___;
					QCPP_LEAVE(); return;
				}
			}
			if (indexs___ < 48.0f)
			{
				if (indexs___ < 44.0f)
				{
					if (indexs___ < 41.0f)
					{
						G->vr_gst_stuck[40] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 42.0f)
					{
						G->vr_gst_stuck[41] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 43.0f)
					{
						G->vr_gst_stuck[42] = value___;
						QCPP_LEAVE(); return;
					}
				}
				if (indexs___ < 44.0f)
				{
					G->vr_gst_stuck[43] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 45.0f)
				{
					G->vr_gst_stuck[44] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 46.0f)
				{
					G->vr_gst_stuck[45] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 47.0f)
				{
					G->vr_gst_stuck[46] = value___;
					QCPP_LEAVE(); return;
				}
			}
			if (indexs___ < 51.0f)
			{
				if (indexs___ < 48.0f)
				{
					G->vr_gst_stuck[47] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 49.0f)
				{
					G->vr_gst_stuck[48] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 50.0f)
				{
					G->vr_gst_stuck[49] = value___;
					QCPP_LEAVE(); return;
				}
			}
			if (indexs___ < 51.0f)
			{
				G->vr_gst_stuck[50] = value___;
				QCPP_LEAVE(); return;
			}
			if (indexs___ < 52.0f)
			{
				G->vr_gst_stuck[51] = value___;
				QCPP_LEAVE(); return;
			}
			if (indexs___ < 53.0f)
			{
				G->vr_gst_stuck[52] = value___;
				QCPP_LEAVE(); return;
			}
			if (indexs___ < 54.0f)
			{
				G->vr_gst_stuck[53] = value___;
				QCPP_LEAVE(); return;
			}
		}
	}
	QBUILTIN(qb::error, QSTR(76599, "bounds check failed\n"));
	QCPP_LEAVE(); return;
}

// vr_smallgibs_test.qc:382
void ArrayGet_vr_gst_burst (float __indexg)
{
	QCPP_ENTERF(24894, 2);
	// float vr_gst_burst[54];
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 28.0f)
		{
			if (__indexg < 14.0f)
			{
				if (__indexg < 7.0f)
				{
					if (__indexg < 4.0f)
					{
						if (__indexg < 1.0f)
						{
							QCPP_RETURNG(g::vr_gst_burst); return;
						}
						if (__indexg < 2.0f)
						{
							QCPP_RETURNG(g::vr_gst_burst + 1); return;
						}
						if (__indexg < 3.0f)
						{
							QCPP_RETURNG(g::vr_gst_burst + 2); return;
						}
					}
					if (__indexg < 4.0f)
					{
						QCPP_RETURNG(g::vr_gst_burst + 3); return;
					}
					if (__indexg < 5.0f)
					{
						QCPP_RETURNG(g::vr_gst_burst + 4); return;
					}
					if (__indexg < 6.0f)
					{
						QCPP_RETURNG(g::vr_gst_burst + 5); return;
					}
				}
				if (__indexg < 10.0f)
				{
					if (__indexg < 7.0f)
					{
						QCPP_RETURNG(g::vr_gst_burst + 6); return;
					}
					if (__indexg < 8.0f)
					{
						QCPP_RETURNG(g::vr_gst_burst + 7); return;
					}
					if (__indexg < 9.0f)
					{
						QCPP_RETURNG(g::vr_gst_burst + 8); return;
					}
				}
				if (__indexg < 10.0f)
				{
					QCPP_RETURNG(g::vr_gst_burst + 9); return;
				}
				if (__indexg < 11.0f)
				{
					QCPP_RETURNG(g::vr_gst_burst + 10); return;
				}
				if (__indexg < 12.0f)
				{
					QCPP_RETURNG(g::vr_gst_burst + 11); return;
				}
				if (__indexg < 13.0f)
				{
					QCPP_RETURNG(g::vr_gst_burst + 12); return;
				}
			}
			if (__indexg < 21.0f)
			{
				if (__indexg < 17.0f)
				{
					if (__indexg < 14.0f)
					{
						QCPP_RETURNG(g::vr_gst_burst + 13); return;
					}
					if (__indexg < 15.0f)
					{
						QCPP_RETURNG(g::vr_gst_burst + 14); return;
					}
					if (__indexg < 16.0f)
					{
						QCPP_RETURNG(g::vr_gst_burst + 15); return;
					}
				}
				if (__indexg < 17.0f)
				{
					QCPP_RETURNG(g::vr_gst_burst + 16); return;
				}
				if (__indexg < 18.0f)
				{
					QCPP_RETURNG(g::vr_gst_burst + 17); return;
				}
				if (__indexg < 19.0f)
				{
					QCPP_RETURNG(g::vr_gst_burst + 18); return;
				}
				if (__indexg < 20.0f)
				{
					QCPP_RETURNG(g::vr_gst_burst + 19); return;
				}
			}
			if (__indexg < 24.0f)
			{
				if (__indexg < 21.0f)
				{
					QCPP_RETURNG(g::vr_gst_burst + 20); return;
				}
				if (__indexg < 22.0f)
				{
					QCPP_RETURNG(g::vr_gst_burst + 21); return;
				}
				if (__indexg < 23.0f)
				{
					QCPP_RETURNG(g::vr_gst_burst + 22); return;
				}
			}
			if (__indexg < 24.0f)
			{
				QCPP_RETURNG(g::vr_gst_burst + 23); return;
			}
			if (__indexg < 25.0f)
			{
				QCPP_RETURNG(g::vr_gst_burst + 24); return;
			}
			if (__indexg < 26.0f)
			{
				QCPP_RETURNG(g::vr_gst_burst + 25); return;
			}
			if (__indexg < 27.0f)
			{
				QCPP_RETURNG(g::vr_gst_burst + 26); return;
			}
		}
		if (__indexg < 41.0f)
		{
			if (__indexg < 34.0f)
			{
				if (__indexg < 31.0f)
				{
					if (__indexg < 28.0f)
					{
						QCPP_RETURNG(g::vr_gst_burst + 27); return;
					}
					if (__indexg < 29.0f)
					{
						QCPP_RETURNG(g::vr_gst_burst + 28); return;
					}
					if (__indexg < 30.0f)
					{
						QCPP_RETURNG(g::vr_gst_burst + 29); return;
					}
				}
				if (__indexg < 31.0f)
				{
					QCPP_RETURNG(g::vr_gst_burst + 30); return;
				}
				if (__indexg < 32.0f)
				{
					QCPP_RETURNG(g::vr_gst_burst + 31); return;
				}
				if (__indexg < 33.0f)
				{
					QCPP_RETURNG(g::vr_gst_burst + 32); return;
				}
			}
			if (__indexg < 37.0f)
			{
				if (__indexg < 34.0f)
				{
					QCPP_RETURNG(g::vr_gst_burst + 33); return;
				}
				if (__indexg < 35.0f)
				{
					QCPP_RETURNG(g::vr_gst_burst + 34); return;
				}
				if (__indexg < 36.0f)
				{
					QCPP_RETURNG(g::vr_gst_burst + 35); return;
				}
			}
			if (__indexg < 37.0f)
			{
				QCPP_RETURNG(g::vr_gst_burst + 36); return;
			}
			if (__indexg < 38.0f)
			{
				QCPP_RETURNG(g::vr_gst_burst + 37); return;
			}
			if (__indexg < 39.0f)
			{
				QCPP_RETURNG(g::vr_gst_burst + 38); return;
			}
			if (__indexg < 40.0f)
			{
				QCPP_RETURNG(g::vr_gst_burst + 39); return;
			}
		}
		if (__indexg < 48.0f)
		{
			if (__indexg < 44.0f)
			{
				if (__indexg < 41.0f)
				{
					QCPP_RETURNG(g::vr_gst_burst + 40); return;
				}
				if (__indexg < 42.0f)
				{
					QCPP_RETURNG(g::vr_gst_burst + 41); return;
				}
				if (__indexg < 43.0f)
				{
					QCPP_RETURNG(g::vr_gst_burst + 42); return;
				}
			}
			if (__indexg < 44.0f)
			{
				QCPP_RETURNG(g::vr_gst_burst + 43); return;
			}
			if (__indexg < 45.0f)
			{
				QCPP_RETURNG(g::vr_gst_burst + 44); return;
			}
			if (__indexg < 46.0f)
			{
				QCPP_RETURNG(g::vr_gst_burst + 45); return;
			}
			if (__indexg < 47.0f)
			{
				QCPP_RETURNG(g::vr_gst_burst + 46); return;
			}
		}
		if (__indexg < 51.0f)
		{
			if (__indexg < 48.0f)
			{
				QCPP_RETURNG(g::vr_gst_burst + 47); return;
			}
			if (__indexg < 49.0f)
			{
				QCPP_RETURNG(g::vr_gst_burst + 48); return;
			}
			if (__indexg < 50.0f)
			{
				QCPP_RETURNG(g::vr_gst_burst + 49); return;
			}
		}
		if (__indexg < 51.0f)
		{
			QCPP_RETURNG(g::vr_gst_burst + 50); return;
		}
		if (__indexg < 52.0f)
		{
			QCPP_RETURNG(g::vr_gst_burst + 51); return;
		}
		if (__indexg < 53.0f)
		{
			QCPP_RETURNG(g::vr_gst_burst + 52); return;
		}
		if (__indexg < 54.0f)
		{
			QCPP_RETURNG(g::vr_gst_burst + 53); return;
		}
	}
	QBUILTIN(qb::error, QBUILTINF(qb::sprintf, QSTR(76598, "bounds check failed (0 <= %g < %g is false)\n"), __indexg, 54.0f));
	QCPP_RETURNG(g::vr_gst_burst + 53); return;
}

// vr_smallgibs_test.qc:382
void ArraySet_vr_gst_burst (float indexs___, float value___)
{
	QCPP_ENTERF(24895, 2);
	// float vr_gst_burst[54];
	if (!(indexs___ < 0.0f))
	{
		if (!(indexs___ >= 54.0f))
		{
			if (indexs___ < 28.0f)
			{
				if (indexs___ < 14.0f)
				{
					if (indexs___ < 7.0f)
					{
						if (indexs___ < 4.0f)
						{
							if (indexs___ < 1.0f)
							{
								G->vr_gst_burst[0] = value___;
								QCPP_LEAVE(); return;
							}
							if (indexs___ < 2.0f)
							{
								G->vr_gst_burst[1] = value___;
								QCPP_LEAVE(); return;
							}
							if (indexs___ < 3.0f)
							{
								G->vr_gst_burst[2] = value___;
								QCPP_LEAVE(); return;
							}
						}
						if (indexs___ < 4.0f)
						{
							G->vr_gst_burst[3] = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 5.0f)
						{
							G->vr_gst_burst[4] = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 6.0f)
						{
							G->vr_gst_burst[5] = value___;
							QCPP_LEAVE(); return;
						}
					}
					if (indexs___ < 10.0f)
					{
						if (indexs___ < 7.0f)
						{
							G->vr_gst_burst[6] = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 8.0f)
						{
							G->vr_gst_burst[7] = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 9.0f)
						{
							G->vr_gst_burst[8] = value___;
							QCPP_LEAVE(); return;
						}
					}
					if (indexs___ < 10.0f)
					{
						G->vr_gst_burst[9] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 11.0f)
					{
						G->vr_gst_burst[10] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 12.0f)
					{
						G->vr_gst_burst[11] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 13.0f)
					{
						G->vr_gst_burst[12] = value___;
						QCPP_LEAVE(); return;
					}
				}
				if (indexs___ < 21.0f)
				{
					if (indexs___ < 17.0f)
					{
						if (indexs___ < 14.0f)
						{
							G->vr_gst_burst[13] = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 15.0f)
						{
							G->vr_gst_burst[14] = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 16.0f)
						{
							G->vr_gst_burst[15] = value___;
							QCPP_LEAVE(); return;
						}
					}
					if (indexs___ < 17.0f)
					{
						G->vr_gst_burst[16] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 18.0f)
					{
						G->vr_gst_burst[17] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 19.0f)
					{
						G->vr_gst_burst[18] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 20.0f)
					{
						G->vr_gst_burst[19] = value___;
						QCPP_LEAVE(); return;
					}
				}
				if (indexs___ < 24.0f)
				{
					if (indexs___ < 21.0f)
					{
						G->vr_gst_burst[20] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 22.0f)
					{
						G->vr_gst_burst[21] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 23.0f)
					{
						G->vr_gst_burst[22] = value___;
						QCPP_LEAVE(); return;
					}
				}
				if (indexs___ < 24.0f)
				{
					G->vr_gst_burst[23] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 25.0f)
				{
					G->vr_gst_burst[24] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 26.0f)
				{
					G->vr_gst_burst[25] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 27.0f)
				{
					G->vr_gst_burst[26] = value___;
					QCPP_LEAVE(); return;
				}
			}
			if (indexs___ < 41.0f)
			{
				if (indexs___ < 34.0f)
				{
					if (indexs___ < 31.0f)
					{
						if (indexs___ < 28.0f)
						{
							G->vr_gst_burst[27] = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 29.0f)
						{
							G->vr_gst_burst[28] = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 30.0f)
						{
							G->vr_gst_burst[29] = value___;
							QCPP_LEAVE(); return;
						}
					}
					if (indexs___ < 31.0f)
					{
						G->vr_gst_burst[30] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 32.0f)
					{
						G->vr_gst_burst[31] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 33.0f)
					{
						G->vr_gst_burst[32] = value___;
						QCPP_LEAVE(); return;
					}
				}
				if (indexs___ < 37.0f)
				{
					if (indexs___ < 34.0f)
					{
						G->vr_gst_burst[33] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 35.0f)
					{
						G->vr_gst_burst[34] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 36.0f)
					{
						G->vr_gst_burst[35] = value___;
						QCPP_LEAVE(); return;
					}
				}
				if (indexs___ < 37.0f)
				{
					G->vr_gst_burst[36] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 38.0f)
				{
					G->vr_gst_burst[37] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 39.0f)
				{
					G->vr_gst_burst[38] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 40.0f)
				{
					G->vr_gst_burst[39] = value___;
					QCPP_LEAVE(); return;
				}
			}
			if (indexs___ < 48.0f)
			{
				if (indexs___ < 44.0f)
				{
					if (indexs___ < 41.0f)
					{
						G->vr_gst_burst[40] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 42.0f)
					{
						G->vr_gst_burst[41] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 43.0f)
					{
						G->vr_gst_burst[42] = value___;
						QCPP_LEAVE(); return;
					}
				}
				if (indexs___ < 44.0f)
				{
					G->vr_gst_burst[43] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 45.0f)
				{
					G->vr_gst_burst[44] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 46.0f)
				{
					G->vr_gst_burst[45] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 47.0f)
				{
					G->vr_gst_burst[46] = value___;
					QCPP_LEAVE(); return;
				}
			}
			if (indexs___ < 51.0f)
			{
				if (indexs___ < 48.0f)
				{
					G->vr_gst_burst[47] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 49.0f)
				{
					G->vr_gst_burst[48] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 50.0f)
				{
					G->vr_gst_burst[49] = value___;
					QCPP_LEAVE(); return;
				}
			}
			if (indexs___ < 51.0f)
			{
				G->vr_gst_burst[50] = value___;
				QCPP_LEAVE(); return;
			}
			if (indexs___ < 52.0f)
			{
				G->vr_gst_burst[51] = value___;
				QCPP_LEAVE(); return;
			}
			if (indexs___ < 53.0f)
			{
				G->vr_gst_burst[52] = value___;
				QCPP_LEAVE(); return;
			}
			if (indexs___ < 54.0f)
			{
				G->vr_gst_burst[53] = value___;
				QCPP_LEAVE(); return;
			}
		}
	}
	QBUILTIN(qb::error, QSTR(76599, "bounds check failed\n"));
	QCPP_LEAVE(); return;
}


// vr_smallgibs_test.qc:65
int VR_SmallGib_TestTarget (int p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_SmallGib_TestTarget, 5);
	float t1 = F(83987); // (read before written on a path: the VM's slot)
	float bestd, ok, ternary, d, t0, t2;
	int best, e;
	// entity best = world;
	best = G->world.ofs ();
	// float bestd = 0;
	bestd = 0.0f;
	// entity e = findradius(p.origin, 800);
	e = QBUILTINI(qb::findradius, E(p)->origin, 800.0f);
	// while(e)
	for (;;)
	{
		frame.loop (1);
		if (!e) break;
		// float ok = cvar_hget(cvarh_vr_smallgibs_test_dummy) ? VR_IsDummy(e) :
		t0 = qbi::cvar_hget(G->cvarh_vr_smallgibs_test_dummy) != 0.0f;
		if (QI(t0))
		{
			t0 = qc::VR_IsDummy(e);
			ternary = t0;
			// (!VR_IsDummy(e) && ((e.flags & FL_MONSTER) || e.vr_corpse == 2));
		}
		else
		{
			t0 = !qc::VR_IsDummy(e);
			if (QI(t0))
			{
				t1 = (float)((int)E(e)->flags & (int)G->FL_MONSTER_);
				t2 = t1 != 0.0f;
				if (!QI(t2))
				{
					t2 = E(e)->vr_corpse == 2.0f;
				}
				t1 = t1 || t2;
			}
			ternary = t0 && t1;
		}
		ok = ternary;
		// if(e != p && ok && !e.vr_gib)
		t0 = (e != p) && ok;
		if (QI(t0))
		{
			t1 = !E(e)->vr_gib;
		}
		if (t0 && t1)
		{
			// float d = vlen(e.origin - p.origin);
			d = qbi::vlen(E(e)->origin - E(p)->origin);
			// if(best == world || d < bestd)
			t1 = d < bestd;
			if ((best == G->world.ofs ()) || t1)
			{
				// best = e;
				best = e;
				// bestd = d;
				bestd = d;
			}
			// e = e.chain;
		}
		e = E(e)->chain.ofs ();
	}
	// }
	// return best;
	return best;
}

// vr_smallgibs_test.qc:93
void VR_SmallGib_TestGoreMark ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_SmallGib_TestGoreMark, 4);
	// vr_sgib_test_gore = vr_gore_sent;
	G->vr_sgib_test_gore = G->vr_gore_sent;
	// vr_sgib_test_wound = vr_wound_sent;
	G->vr_sgib_test_wound = G->vr_wound_sent;
	// vr_sgib_test_blood = vr_blood_sent;
	G->vr_sgib_test_blood = G->vr_blood_sent;
	// };
}

// vr_smallgibs_test.qc:100
void VR_SmallGib_TestGorePrint (int xName)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_SmallGib_TestGorePrint, 9);
	// bprint(sprintf("sgibtest: %s: gore hits %d, wound events %d, blood particles %d\n", xName, vr_gore_sent - vr_sgib_test_gore,
	// vr_wound_sent - vr_sgib_test_wound, vr_blood_sent - vr_sgib_test_blood));
	QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(58779, "sgibtest: %s: gore hits %d, wound events %d, blood particles..."), xName, G->vr_gore_sent - G->vr_sgib_test_gore, G->vr_wound_sent - G->vr_sgib_test_wound, G->vr_blood_sent - G->vr_sgib_test_blood));
	// };
}

// vr_smallgibs_test.qc:107
void VR_SmallGib_TestBlasts (int m, float xPellets, float xDmg, glm::vec3 xSpread, float n, int xName)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_SmallGib_TestBlasts, 9);
	float withGibs, made, i, before;
	int t0;
	glm::vec3 src, dir;
	// float withGibs = 0;
	withGibs = 0.0f;
	// float made = vr_sgib_made;
	made = G->vr_sgib_made;
	// vector src = self.origin + '0 0 22';
	src = E(G->self)->origin + glm::vec3(0.0f, 0.0f, 22.0f);
	// m.health = 100000;
	Ent (m).set (&qfields::health, 100000.0f);
	// vr_sgib_rolls = 0;
	G->vr_sgib_rolls = 0.0f;
	// vr_sgib_rolldmg = 0;
	G->vr_sgib_rolldmg = 0.0f;
	// VR_SmallGib_TestGoreMark();
	qc::VR_SmallGib_TestGoreMark();
	// for(float i = 0; i < n; i++)
	i = 0.0f;
	for (;;)
	{
		frame.loop (2);
		if (!(i < n)) break;
		// vector dir = normalize((m.absmin + m.absmax) * 0.5 - src);
		dir = qbi::normalize(((E(m)->absmin + E(m)->absmax) * 0.5f) - src);
		// float before = vr_sgib_made;
		before = G->vr_sgib_made;
		// VR_Hit_Begin(QVR_HITKIND_SHOT, cVR_MainHand, '0 0 0', dir);
		qc::VR_Hit_Begin(G->AID_LAVA_NAILS_, G->TRUE_, glm::vec3(0.0f, 0.0f, 0.0f), dir);
		// vr_pellet_damage = xDmg;
		G->vr_pellet_damage = xDmg;
		// FireBulletsImpl(xPellets, dir, xSpread, src, 2048, TRUE);
		qc::FireBulletsImpl(xPellets, dir, xSpread, src, 2048.0f, G->TRUE_);
		// vr_pellet_damage = 0;
		G->vr_pellet_damage = 0.0f;
		// VR_Hit_End();
		qc::VR_Hit_End();
		// if(vr_sgib_made > before)
		if (G->vr_sgib_made > before)
		{
			// withGibs++;
			withGibs = withGibs + 1.0f;
		}
		// }
		i = i + 1.0f;
	}
	// vlen(m.origin - self.origin), vr_sgib_rolls, vr_sgib_rolldmg / max(1, vr_sgib_rolls)));
	t0 = QI(qbi::vlen(E(m)->origin - E(G->self)->origin));
	F(OFS_RETURN) = qbi::max_(1.0f, G->vr_sgib_rolls);
	QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(58780, "sgibtest: %s: %d blasts at %s %.0f units away: %d hits weigh..."), xName, n, E(m)->classname.bits (), t0, G->vr_sgib_rolls, G->vr_sgib_rolldmg / F(OFS_RETURN)));
	// 100 * withGibs / max(1, n), vr_sgib_made - made));
	t0 = QI(100.0f * withGibs);
	t0 = QI(QF(t0) / qbi::max_(1.0f, n));
	QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(58781, "sgibtest: %s: %d tore small gibs out (%.0f%%), %d small gibs..."), xName, withGibs, t0, G->vr_sgib_made - made));
	// VR_SmallGib_TestGorePrint(xName);
	qc::VR_SmallGib_TestGorePrint(xName);
	// };
}

// vr_smallgibs_test.qc:139
void VR_SmallGib_TestBlows (int m, int inflictor, float xKind, float xWeapon, float xBlunt, float xDmg, float n, int xName)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_SmallGib_TestBlows, 10);
	float withGibs, made, oldWeapon, i, before, ternary, t0;
	glm::vec3 mid;
	// float withGibs = 0;
	withGibs = 0.0f;
	// float made = vr_sgib_made;
	made = G->vr_sgib_made;
	// float oldWeapon = self.weapon;
	oldWeapon = E(G->self)->weapon;
	// vector mid = (m.absmin + m.absmax) * 0.5;
	mid = (E(m)->absmin + E(m)->absmax) * 0.5f;
	// if(m.vr_corpse == 2)
	if (E(m)->vr_corpse == 2.0f)
	{
		// m.vr_corpse_hp = 100000; // (a corpse stays dead: a ragdoll stays one)
		Ent (m).set (&qfields::vr_corpse_hp, 100000.0f);
		// else
		// m.health = 100000;
	}
	else
	{
		Ent (m).set (&qfields::health, 100000.0f);
		// VR_SmallGib_TestGoreMark();
	}
	qc::VR_SmallGib_TestGoreMark();
	// for(float i = 0; i < n; i++)
	i = 0.0f;
	for (;;)
	{
		frame.loop (2);
		if (!(i < n)) break;
		// float before = vr_sgib_made;
		before = G->vr_sgib_made;
		// self.weapon = xWeapon;
		game::self ().set (&qfields::weapon, xWeapon);
		// VR_Hit_Begin(xKind, xKind == QVR_HITKIND_MELEE ? cVR_MainHand : -1, mid, normalize(mid - self.origin));
		if (xKind == G->TRUE_)
		{
			ternary = G->TRUE_;
		}
		else
		{
			ternary = -1.0f;
		}
		QSETV(OFS_RETURN, qbi::normalize(mid - E(G->self)->origin));
		qc::VR_Hit_Begin(xKind, ternary, mid, QV(OFS_RETURN));
		// vr_melee_blunt = xBlunt;
		G->vr_melee_blunt = xBlunt;
		// T_Damage(m, inflictor, self, xDmg);
		qc::T_Damage(m, inflictor, G->self.ofs (), xDmg);
		// vr_melee_blunt = FALSE;
		G->vr_melee_blunt = G->cVR_OffHand;
		// VR_Hit_End();
		qc::VR_Hit_End();
		// self.weapon = oldWeapon;
		game::self ().set (&qfields::weapon, oldWeapon);
		// if(vr_sgib_made > before)
		if (G->vr_sgib_made > before)
		{
			// withGibs++;
			withGibs = withGibs + 1.0f;
		}
		// }
		i = i + 1.0f;
	}
	// m.classname, withGibs, 100 * withGibs / max(1, n), vr_sgib_made - made));
	t0 = 100.0f * withGibs;
	t0 = t0 / qbi::max_(1.0f, n);
	QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(58782, "sgibtest: %s: %d of %.0f on %s, %d tore small gibs out (%.0f..."), xName, n, xDmg, E(m)->classname.bits (), withGibs, t0, G->vr_sgib_made - made));
	// VR_SmallGib_TestGorePrint(xName);
	qc::VR_SmallGib_TestGorePrint(xName);
	// };
}

// vr_smallgibs_test.qc:175
float VR_SmallGib_TestSpeedSit (int m, float xStep)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_SmallGib_TestSpeedSit, 2);
	float ternary;
	// if(xStep == 1) { return QVR_SGIB_SIT_MELEE; }
	if (xStep == 1.0f)
	{
		return G->TRUE_;
	}
	// if(xStep == 2) { return QVR_SGIB_SIT_SAW; }
	if (xStep == 2.0f)
	{
		return G->VR_ATT_DAGGER_;
	}
	// if(xStep == 3) { return QVR_SGIB_SIT_GUNS; }
	if (xStep == 3.0f)
	{
		return G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
	}
	// if(xStep == 4) { return QVR_SGIB_SIT_EXPLOSIONS; }
	if (xStep == 4.0f)
	{
		return G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
	}
	// if(xStep == 5) { return QVR_SGIB_SIT_THROWN; }
	if (xStep == 5.0f)
	{
		return G->AID_LAVA_NAILS_;
	}
	// if(xStep == 6) { return QVR_SGIB_SIT_OTHER; }
	if (xStep == 6.0f)
	{
		return G->QVR_HS_RIGHT_HIP_HOLSTER_;
	}
	// if(xStep == 9) { return QVR_SGIB_SIT_BURST; }
	if (xStep == 9.0f)
	{
		return G->QVR_HS_RIGHT_UPPER_HOLSTER_;
	}
	// return m.vr_corpse == 2 ? QVR_SGIB_SIT_CORPSE : QVR_SGIB_SIT_GIBBED;
	if (E(m)->vr_corpse == 2.0f)
	{
		ternary = G->FL_CLIENT_;
		return ternary;
	}
	ternary = G->AID_PLASMA_;
	return ternary;
}

// vr_smallgibs_test.qc:187
int VR_SmallGib_TestSpeedName (float xStep)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_SmallGib_TestSpeedName, 2);
	// if(xStep == 1) { return "melee (a sword's blade, 35)"; }
	if (xStep == 1.0f)
	{
		return QSTR(58783, "melee (a sword's blade, 35)");
	}
	// if(xStep == 2) { return "chainsaw"; }
	if (xStep == 2.0f)
	{
		return QSTR(55232, "chainsaw");
	}
	// if(xStep == 3) { return "guns (a super shotgun blast, 42)"; }
	if (xStep == 3.0f)
	{
		return QSTR(58784, "guns (a super shotgun blast, 42)");
	}
	// if(xStep == 4) { return "explosions (a rocket's blast, 60)"; }
	if (xStep == 4.0f)
	{
		return QSTR(58785, "explosions (a rocket's blast, 60)");
	}
	// if(xStep == 5) { return "thrown (an axe, 40)"; }
	if (xStep == 5.0f)
	{
		return QSTR(58786, "thrown (an axe, 40)");
	}
	// if(xStep == 6) { return "other (a monster's blow, 20)"; }
	if (xStep == 6.0f)
	{
		return QSTR(58787, "other (a monster's blow, 20)");
	}
	// if(xStep == 7) { return "gibbed by a blow"; }
	if (xStep == 7.0f)
	{
		return QSTR(58788, "gibbed by a blow");
	}
	// if(xStep == 8) { return "gibbed by a rocket"; }
	if (xStep == 8.0f)
	{
		return QSTR(58789, "gibbed by a rocket");
	}
	// return "a large gib burst";
	return QSTR(58790, "a large gib burst");
}

// vr_smallgibs_test.qc:201
void VR_SmallGib_TestSpeedLaunch (int m, float xStep)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_SmallGib_TestSpeedLaunch, 3);
	float sit, oldWeapon, oldQuad, dm, ternary_77517, oldGibSpeed, ternary_77519, oh, ov, j, k, b, i, ternary_77531, t0;
	int e, ternary, ternary_77515, ternary_77520, p;
	glm::vec3 mid, fwd, side, ovel, v3, v6, v7;
	// float sit = VR_SmallGib_TestSpeedSit(m, xStep);
	sit = qc::VR_SmallGib_TestSpeedSit(m, xStep);
	// vr_sgib_st_n[sit] = 0;
	qc::ArraySet_vr_sgib_st_n(sit, 0.0f);
	// vr_sgib_st_h[sit] = 0;
	qc::ArraySet_vr_sgib_st_h(sit, 0.0f);
	// vr_sgib_st_v[sit] = 0;
	qc::ArraySet_vr_sgib_st_v(sit, 0.0f);
	// vector mid = (m.absmin + m.absmax) * 0.5;
	mid = (E(m)->absmin + E(m)->absmax) * 0.5f;
	// vector fwd = normalize(mid - self.origin);
	fwd = qbi::normalize(mid - E(G->self)->origin);
	// fwd_z = 0;
	fwd.z = 0.0f;
	// fwd = normalize(fwd);
	fwd = qbi::normalize(fwd);
	// vector side = '1 0 0' * fwd_y - '0 1 0' * fwd_x; // to the side: a blow from there flings them back
	side = (glm::vec3(1.0f, 0.0f, 0.0f) * fwd.y) - (glm::vec3(0.0f, 1.0f, 0.0f) * fwd.x);
	// if(m.vr_corpse == 2)
	if (E(m)->vr_corpse == 2.0f)
	{
		// m.vr_corpse_hp = 100000; // (a corpse stays dead: a ragdoll stays one)
		Ent (m).set (&qfields::vr_corpse_hp, 100000.0f);
		// else
		// m.health = 100000;
	}
	else
	{
		Ent (m).set (&qfields::health, 100000.0f);
		// float oldWeapon = self.weapon;
	}
	oldWeapon = E(G->self)->weapon;
	// float oldQuad = self.super_damage_finished;
	oldQuad = E(G->self)->super_damage_finished;
	// self.super_damage_finished = time + 30; // every hit tears them out
	game::self ().set (&qfields::super_damage_finished, G->time + 30.0f);
	// if(xStep == 1 && cvar_hget(cvarh_vr_smallgibs_test_hand))
	if (xStep == 1.0f && qbi::cvar_hget(G->cvarh_vr_smallgibs_test_hand))
	{
		// bprint(sprintf("sgibtest: speeds: the main hand %.0f units from its middle\n", vlen(VRGetHandPos(cVR_MainHand) - mid)));
		F(OFS_RETURN) = qbi::vlen(((E(G->self)->handpos * 1.0f) + (E(G->self)->offhandpos * 0.0f)) - mid);
		QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(58791, "sgibtest: speeds: the main hand %.0f units from its middle\n"), F(OFS_RETURN)));
	}
	// entity e = world;
	e = G->world.ofs ();
	// if(xStep == 4 || xStep == 5 || xStep == 6 || xStep == 8)
	t0 = (xStep == 4.0f) || (xStep == 5.0f);
	t0 = t0 || (xStep == 6.0f);
	if (t0 || (xStep == 8.0f))
	{
		// e = spawn();
		e = QBUILTINI(qb::spawn);
		// e.classname = (xStep == 4 || xStep == 8) ? "missile" : (xStep == 5 ? "thrown_weapon" : "monster_test");
		if ((xStep == 4.0f) || (xStep == 8.0f))
		{
			ternary = QSTR(55215, "missile");
		}
		else
		{
			if (xStep == 5.0f)
			{
				ternary_77515 = QSTR(53762, "thrown_weapon");
			}
			else
			{
				ternary_77515 = QSTR(58792, "monster_test");
			}
			ternary = ternary_77515;
		}
		Ent (e).set (&qfields::classname, game::Str (ternary));
		// e.weapon = WID_AXE;
		Ent (e).set (&qfields::weapon, 2.0f);
		// e.super_damage_finished = time + 30;
		Ent (e).set (&qfields::super_damage_finished, G->time + 30.0f);
		// setorigin(e, mid + side * (m.maxs_x + 8));
		QBUILTIN(qb::setorigin, e, mid + (side * (E(m)->maxs.x + 8.0f)));
		// e.velocity = side * -1000;
		Ent (e).set (&qfields::velocity, side * -1000.0f);
	}
	// if(xStep == 7 || xStep == 8)
	if ((xStep == 7.0f) || (xStep == 8.0f))
	{
		// float dm = xStep == 7 ? -40 : -100;
		if (xStep == 7.0f)
		{
			ternary_77517 = -40.0f;
		}
		else
		{
			ternary_77517 = -100.0f;
		}
		dm = ternary_77517;
		// float oldGibSpeed = vr_gib_speed;
		oldGibSpeed = G->vr_gib_speed;
		// vr_gib_speed = cvar_hget(xStep == 7 ? cvarh_vr_gib_speed_melee : cvarh_vr_gib_speed_heavy);
		if (xStep == 7.0f)
		{
			ternary_77519 = G->cvarh_vr_gib_speed_melee;
		}
		else
		{
			ternary_77519 = G->cvarh_vr_gib_speed_heavy;
		}
		G->vr_gib_speed = qbi::cvar_hget(ternary_77519);
		// damage_inflictor = xStep == 7 ? self : e;
		if (xStep == 7.0f)
		{
			ternary_77520 = G->self.ofs ();
		}
		else
		{
			ternary_77520 = e;
		}
		G->damage_inflictor = Ent (ternary_77520);
		// float oh = 0, ov = 0;
		oh = 0.0f;
		ov = 0.0f;
		// entity p = self;
		p = G->self.ofs ();
		// self = m;
		G->self = Ent (m);
		// for(float j = 0; j < 100; j++)
		j = 0.0f;
		for (;;)
		{
			frame.loop (2);
			if (!(j < 100.0f)) break;
			// vector ovel = VR_Gore_Fling(VelocityForDamage(dm)) * 0.6;
			ovel = qc::VR_Gore_Fling(qc::VelocityForDamage(dm)) * 0.600000024f;
			// ov = ov + ovel_z;
			ov = ov + ovel.z;
			// ovel_z = 0;
			ovel.z = 0.0f;
			// oh = oh + vlen(ovel);
			oh = oh + qbi::vlen(ovel);
			// }
			j = j + 1.0f;
		}
		// vr_sgib_corpsegib = m.vr_corpse == 2;
		G->vr_sgib_corpsegib = E(m)->vr_corpse == 2.0f;
		// for(float k = 0; k < 3; k++)
		k = 0.0f;
		for (;;)
		{
			frame.loop (2);
			if (!(k < 3.0f)) break;
			// VR_SmallGib_Gibbed(dm);
			qc::VR_SmallGib_Gibbed(dm);
			// }
			k = k + 1.0f;
		}
		// vr_sgib_corpsegib = FALSE;
		G->vr_sgib_corpsegib = G->cVR_OffHand;
		// self = p;
		G->self = Ent (p);
		// vr_gib_speed = oldGibSpeed;
		G->vr_gib_speed = oldGibSpeed;
		// VR_SmallGib_TestSpeedName(xStep), oh / 100, ov / 100));
		I(OFS_RETURN) = qc::VR_SmallGib_TestSpeedName(xStep);
		QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(58793, "sgibtest: speeds: %s: old: out %.0f u/s, up %.0f u/s\n"), F(OFS_RETURN), oh / 100.0f, ov / 100.0f));
		// else if(xStep == 9)
	}
	else
	{
		if (xStep == 9.0f)
		{
			// makevectors('0 1 0' * self.v_viewangle_y);
			QBUILTIN(qb::makevectors, glm::vec3(0.0f, 1.0f, 0.0f) * E(G->self)->v_viewangle.y);
			// for(float b = 0; b < 4; b++)
			b = 0.0f;
			for (;;)
			{
				frame.loop (2);
				if (!(b < 4.0f)) goto s274432;
				// VR_SmallGib_Burst(self.origin + v_forward * 48 + side * (b * 8 - 12) - '0 0 16', side, 1, world);
				v3 = E(G->self)->origin + (G->v_forward * 48.0f);
				qc::VR_SmallGib_Burst((v3 + (side * ((b * 8.0f) - 12.0f))) - glm::vec3(0.0f, 0.0f, 16.0f), side, 1.0f, G->world.ofs ());
				// }
				b = b + 1.0f;
			}
		}
		// for(float i = 0; i < 8; i++)
		i = 0.0f;
		for (;;)
		{
			frame.loop (2);
			if (!(i < 8.0f)) break;
			// m.vr_sgib_sawtime = -100;
			Ent (m).set (&qfields::vr_sgib_sawtime, -100.0f);
			// VR_Hit_End();
			qc::VR_Hit_End();
			// if(xStep == 1 || xStep == 2)
			if ((xStep == 1.0f) || (xStep == 2.0f))
			{
				// self.weapon = xStep == 1 ? WID_SWORD : WID_CHAINSAW;
				if (xStep == 1.0f)
				{
					ternary_77531 = 13.0f;
				}
				else
				{
					ternary_77531 = 14.0f;
				}
				game::self ().set (&qfields::weapon, ternary_77531);
				// VR_Hit_Begin(QVR_HITKIND_MELEE, cVR_MainHand, mid, -side);
				qc::VR_Hit_Begin(G->TRUE_, G->TRUE_, mid, glm::vec3(0.0f, 0.0f, 0.0f) - side);
				// if(cvar_hget(cvarh_vr_smallgibs_test_hand))
				t0 = qbi::cvar_hget(G->cvarh_vr_smallgibs_test_hand) != 0.0f;
				if (QI(t0))
				{
					// VR_SmallGib_Tear(m, VRGetHandPos(cVR_MainHand), -side, 1, VR_SmallGib_TestSpeedSit(m, xStep));
					v7 = (E(G->self)->handpos * 1.0f) + (E(G->self)->offhandpos * 0.0f);
					v6 = glm::vec3(0.0f, 0.0f, 0.0f) - side;
					F(OFS_RETURN) = qc::VR_SmallGib_TestSpeedSit(m, xStep);
					qc::VR_SmallGib_Tear(m, v7, v6, 1.0f, F(OFS_RETURN));
					// else
					// VR_SmallGib_Hit(m, self, self, 35);
				}
				else
				{
					qc::VR_SmallGib_Hit(m, G->self.ofs (), G->self.ofs (), 35.0f);
					// else if(xStep == 3)
				}
			}
			else if (xStep == 3.0f)
			{
				// VR_Hit_Begin(QVR_HITKIND_SHOT, cVR_MainHand, mid, -side);
				qc::VR_Hit_Begin(G->AID_LAVA_NAILS_, G->TRUE_, mid, glm::vec3(0.0f, 0.0f, 0.0f) - side);
				// VR_SmallGib_Hit(m, self, self, 42);
				qc::VR_SmallGib_Hit(m, G->self.ofs (), G->self.ofs (), 42.0f);
				// else if(xStep == 4)
			}
			else if (xStep == 4.0f)
			{
				// VR_Hit_Begin(QVR_HITKIND_SPLASH, -1, '0 0 0', -side);
				qc::VR_Hit_Begin(G->QVR_HS_RIGHT_HIP_HOLSTER_, -1.0f, glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(0.0f, 0.0f, 0.0f) - side);
				// VR_SmallGib_Hit(m, e, self, 60);
				qc::VR_SmallGib_Hit(m, e, G->self.ofs (), 60.0f);
				// else if(xStep == 5)
			}
			else if (xStep == 5.0f)
			{
				// VR_SmallGib_Hit(m, e, self, 40);
				qc::VR_SmallGib_Hit(m, e, G->self.ofs (), 40.0f);
				// else
				// VR_SmallGib_Hit(m, e, e, 20);
			}
			else
			{
				qc::VR_SmallGib_Hit(m, e, e, 20.0f);
				// VR_Hit_End();
			}
			qc::VR_Hit_End();
			// }
			i = i + 1.0f;
		}
		// if(e != world)
	}
s274432:
	if (e != G->world.ofs ())
	{
		// remove(e);
		QBUILTIN(qb::remove, e);
	}
	// self.weapon = oldWeapon;
	game::self ().set (&qfields::weapon, oldWeapon);
	// self.super_damage_finished = oldQuad;
	game::self ().set (&qfields::super_damage_finished, oldQuad);
	// };
}

// vr_smallgibs_test.qc:324
void VR_SmallGib_TestSpeedLanded (int m, float xStep)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_SmallGib_TestSpeedLanded, 3);
	float sit, m2u, n, h, v, cnt, dist, most, pk, pkt, pkmost, t0, t1, t2, t4;
	int g_, next;
	glm::vec3 d;
	// float sit = VR_SmallGib_TestSpeedSit(m, xStep);
	sit = qc::VR_SmallGib_TestSpeedSit(m, xStep);
	// float m2u = VRMetersToUnits();
	m2u = qc::VRMetersToUnits();
	// float n = max(1, vr_sgib_st_n[sit]);
	qc::ArrayGet_vr_sgib_st_n(sit);
	n = qbi::max_(1.0f, F(OFS_RETURN));
	// float h = vr_sgib_st_h[sit] / n;
	h = (qc::ArrayGet_vr_sgib_st_h(sit), F(OFS_RETURN)) / n;
	// float v = vr_sgib_st_v[sit] / n;
	v = (qc::ArrayGet_vr_sgib_st_v(sit), F(OFS_RETURN)) / n;
	// float cnt = 0, dist = 0, most = 0, pk = 0, pkt = 0, pkmost = 0;
	cnt = 0.0f;
	dist = 0.0f;
	most = 0.0f;
	pk = 0.0f;
	pkt = 0.0f;
	pkmost = 0.0f;
	// entity g = find(world, classname, "vr_smallgib");
	g_ = QBUILTINI(qb::find, G->world, fld::classname, QSTR(55205, "vr_smallgib"));
	// while(g)
	for (;;)
	{
		frame.loop (1);
		if (!g_) break;
		// entity next = find(g, classname, "vr_smallgib");
		next = QBUILTINI(qb::find, g_, fld::classname, QSTR(55205, "vr_smallgib"));
		// if(g.vr_sgib_sit == sit && g.vr_sgib_id)
		if ((E(g_)->vr_sgib_sit == sit) && E(g_)->vr_sgib_id)
		{
			// vector d = g.origin - g.vr_sgib_org;
			d = E(g_)->origin - E(g_)->vr_sgib_org;
			// d_z = 0;
			d.z = 0.0f;
			// cnt++;
			cnt = cnt + 1.0f;
			// dist = dist + vlen(d);
			dist = dist + qbi::vlen(d);
			// most = max(most, vlen(d));
			most = qbi::max_(most, qbi::vlen(d));
			// pk = pk + g.vr_sgib_peak;
			pk = pk + E(g_)->vr_sgib_peak;
			// pkt = pkt + g.vr_sgib_peakt;
			pkt = pkt + E(g_)->vr_sgib_peakt;
			// pkmost = max(pkmost, g.vr_sgib_peak);
			pkmost = qbi::max_(pkmost, E(g_)->vr_sgib_peak);
			// VR_SmallGib_Remove(g);
			qc::VR_SmallGib_Remove(g_);
		}
		// g = next;
		g_ = next;
	}
	// }
	// bprint(sprintf("sgibtest: speeds: %s [%s %.2fx, up %.2fx]\n", VR_SmallGib_TestSpeedName(xStep),
	I(OFS_RETURN) = qc::VR_SmallGib_TestSpeedName(xStep);
	// VR_SmallGib_SitName(sit), VR_SmallGib_SitMult(sit, FALSE), VR_SmallGib_SitMult(sit, TRUE)));
	t0 = F(OFS_RETURN);
	I(OFS_RETURN) = qc::VR_SmallGib_SitName(sit);
	t1 = F(OFS_RETURN);
	F(OFS_RETURN) = qc::VR_SmallGib_SitMult(sit, G->cVR_OffHand);
	t2 = F(OFS_RETURN);
	F(OFS_RETURN) = qc::VR_SmallGib_SitMult(sit, G->TRUE_);
	QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(58794, "sgibtest: speeds: %s [%s %.2fx, up %.2fx]\n"), t0, t1, t2, F(OFS_RETURN)));
	// vr_sgib_st_n[sit], h, h / m2u, v, v / m2u, dist / max(1, cnt) / m2u, most / m2u));
	qc::ArrayGet_vr_sgib_st_n(sit);
	t0 = h / m2u;
	t1 = v / m2u;
	t2 = F(OFS_RETURN);
	t4 = dist / qbi::max_(1.0f, cnt);
	QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(58795, "sgibtest: speeds:   %d: out %.0f u/s %.1f m/s, up %.0f u/s %..."), t2, h, t0, v, t1, t4 / m2u, most / m2u));
	// pk / max(1, cnt), pkmost, pkt / max(1, cnt)));
	t0 = pk / qbi::max_(1.0f, cnt);
	t1 = pkt / qbi::max_(1.0f, cnt);
	QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(58796, "sgibtest: speeds:   flew across at %.0f u/s (most %.0f), fas..."), t0, pkmost, t1));
	// };
}

// vr_smallgibs_test.qc:359
float VR_SmallGib_TestNearHealth (int p, int m)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_SmallGib_TestNearHealth, 4);
	float sum, t0, t1;
	int e;
	// float sum = 0;
	sum = 0.0f;
	// entity e = findradius(p.origin, 160);
	e = QBUILTINI(qb::findradius, E(p)->origin, 160.0f);
	// while(e)
	for (;;)
	{
		frame.loop (1);
		if (!e) break;
		// if(e != m && e != p && (e.flags & FL_MONSTER) && e.health > 0)
		t1 = e != p;
		t0 = (e != m) && t1;
		if (QI(t0))
		{
			t1 = (float)((int)E(e)->flags & (int)G->FL_MONSTER_);
		}
		t0 = t0 && t1;
		if (QI(t0))
		{
			t1 = E(e)->health > 0.0f;
		}
		if (t0 && t1)
		{
			// sum = sum + e.health;
			sum = sum + E(e)->health;
		}
		// e = e.chain;
		e = E(e)->chain.ofs ();
	}
	// }
	// return sum;
	return sum;
}

// vr_smallgibs_test.qc:386
int VR_SmallGib_StickName (float i)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_SmallGib_StickName, 2);
	// if(i == 0) { return "progs/gib1.mdl"; }
	if (i == 0.0f)
	{
		return QSTR(53702, "progs/gib1.mdl");
	}
	// if(i == 1) { return "progs/gib3.mdl"; }
	if (i == 1.0f)
	{
		return QSTR(53704, "progs/gib3.mdl");
	}
	// if(i == 2) { return "progs/gib2.mdl"; }
	if (i == 2.0f)
	{
		return QSTR(53703, "progs/gib2.mdl");
	}
	// if(i == 3) { return "progs/h_guard.mdl"; }
	if (i == 3.0f)
	{
		return QSTR(53705, "progs/h_guard.mdl");
	}
	// if(i == 4) { return "progs/h_ogre.mdl"; }
	if (i == 4.0f)
	{
		return QSTR(53709, "progs/h_ogre.mdl");
	}
	// return "small gib";
	return QSTR(58797, "small gib");
}

// vr_smallgibs_test.qc:397
void VR_SmallGib_StickThrow (float xCell)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_SmallGib_StickThrow, 2);
	const Ent self = game::self ();
	float i, hand, up, grace, ternary, t0, t1;
	int g_;
	glm::vec3 from, dir, v, v0, v1;
	// float i = xCell - floor(xCell / VR_GST_MODELS) * VR_GST_MODELS;
	i = xCell - (qbi::floor(xCell / G->QVR_HS_RIGHT_HIP_HOLSTER_) * G->QVR_HS_RIGHT_HIP_HOLSTER_);
	// float hand = 2 + floor(xCell / VR_GST_MODELS);
	hand = 2.0f + qbi::floor(xCell / G->QVR_HS_RIGHT_HIP_HOLSTER_);
	// makevectors('0 1 0' * (self.v_viewangle_y + crandom() * 3));
	t0 = self->v_viewangle.y;
	t1 = qc::crandom() * 3.0f;
	QBUILTIN(qb::makevectors, glm::vec3(0.0f, 1.0f, 0.0f) * (t0 + t1));
	// vector from = self.origin + '0 0 10' + v_forward * 20 + v_right * ((i - 2.5) * 36); // (side by side: a round at once)
	v0 = (self->origin + glm::vec3(0.0f, 0.0f, 10.0f)) + (G->v_forward * 20.0f);
	from = v0 + (G->v_right * ((i - 2.5f) * 36.0f));
	// float up = (5 + random() * 20) * (3.14159265 / 180);
	t0 = qbi::random() * 20.0f;
	up = (5.0f + t0) * 0.0174532924f;
	// vector dir = v_forward * cos(up) + '0 0 1' * sin(up);
	v0 = G->v_forward * qbi::cos(up);
	v1 = glm::vec3(0.0f, 0.0f, 1.0f) * qbi::sin(up);
	dir = v0 + v1;
	// if(i == 5)
	if (i == 5.0f)
	{
		// float grace = cvar_hget(cvarh_vr_smallgibs_grace);
		grace = qbi::cvar_hget(G->cvarh_vr_smallgibs_grace);
		// cvar_set("vr_smallgibs_grace", "0");
		QBUILTIN(qb::cvar_set, QSTR(53137, "vr_smallgibs_grace"), QSTR(53525, "0"));
		// g = VR_SmallGib_Spawn(from, '0 0 0', world);
		g_ = qc::VR_SmallGib_Spawn(from, glm::vec3(0.0f, 0.0f, 0.0f), G->world.ofs ());
		// cvar_set("vr_smallgibs_grace", ftos(grace));
		QBUILTIN(qb::ftos, grace);
		QBUILTIN(qb::cvar_set, QSTR(53137, "vr_smallgibs_grace"), F(OFS_RETURN));
		// else
		// g = spawn();
	}
	else
	{
		g_ = QBUILTINI(qb::spawn);
		// setmodel(g, VR_SmallGib_StickName(i));
		I(OFS_RETURN) = qc::VR_SmallGib_StickName(i);
		QBUILTIN(qb::setmodel, g_, F(OFS_RETURN));
		// setorigin(g, from);
		QBUILTIN(qb::setorigin, g_, from);
		// g.think = SUB_Remove;
		Ent (g_).set (&qfields::think, G->SUB_Remove);
		// g.nextthink = time + 30;
		Ent (g_).set (&qfields::nextthink, G->time + 30.0f);
		// VR_MakeGibGrabbable(g);
		qc::VR_MakeGibGrabbable(g_);
		// VR_Gib_MakeDestroyable(g, i >= 3 ? 1.5 : 1);
		if (i >= 3.0f)
		{
			ternary = 1.5f;
		}
		else
		{
			ternary = 1.0f;
		}
		qc::VR_Gib_MakeDestroyable(g_, ternary);
		// g.vr_gib_armtime = time;
		Ent (g_).set (&qfields::vr_gib_armtime, G->time);
		// g.vr_rigid = 1;
	}
	Ent (g_).set (&qfields::vr_rigid, 1.0f);
	// g.movetype = MOVETYPE_TOSS;
	Ent (g_).set (&qfields::movetype, G->QVR_HS_RIGHT_HIP_HOLSTER_);
	// g.flags = g.flags - (g.flags & FL_ONGROUND);
	t0 = E(g_)->flags - (float)((int)E(g_)->flags & (int)G->FL_ONGROUND_);
	Ent (g_).set (&qfields::flags, t0);
	// g.carry_letgo = self;
	Ent (g_).set (&qfields::carry_letgo, G->self);
	// g.carry_letgo_time = time;
	Ent (g_).set (&qfields::carry_letgo_time, G->time);
	// g.avelocity = '0 0 0';
	Ent (g_).set (&qfields::avelocity, glm::vec3(0.0f, 0.0f, 0.0f));
	// g.vr_spin = randomVec(1) * 4;
	v0 = qc::randomVec(1.0f) * 4.0f;
	Ent (g_).set (&qfields::vr_spin, v0);
	// vector v = throwvelocity(dir * hand, '0 0 0', propvalue(g, "mass"), 1) * VRMetersToUnits() *
	v0 = dir * hand;
	QBUILTIN(qb::propvalue, g_, QSTR(54238, "mass"));
	v0 = QBUILTINV(qb::throwvelocity, v0, glm::vec3(0.0f, 0.0f, 0.0f), F(OFS_RETURN), 1.0f);
	v0 = v0 * qc::VRMetersToUnits();
	// cvar_hget(cvarh_vr_carry_throw_mult) * propvalue(g, "throw");
	v0 = v0 * qbi::cvar_hget(G->cvarh_vr_carry_throw_mult);
	v = v0 * QBUILTINF(qb::propvalue, g_, QSTR(54258, "throw"));
	// VR_Carry_Throw(g, v);
	qc::VR_Carry_Throw(g_, v);
	// g.vr_gib_handspeed = hand;
	Ent (g_).set (&qfields::vr_gib_handspeed, hand);
	// VR_Gib_Released(g, vlen(v), cVR_MainHand);
	F(OFS_RETURN) = qbi::vlen(v);
	qc::VR_Gib_Released(g_, F(OFS_RETURN), G->TRUE_);
	// g.vr_gibstick_test = 1;
	Ent (g_).set (&qfields::vr_gibstick_test, 1.0f);
	// vr_gst_g[i] = g;
	qc::ArraySet_vr_gst_g(i, g_);
	// vr_gst_speed[xCell] += vlen(v);
	F(OFS_RETURN) = qbi::vlen(v);
	t0 = F(OFS_RETURN);
	t0 = (qc::ArrayGet_vr_gst_speed(xCell), F(OFS_RETURN)) + t0;
	qc::ArraySet_vr_gst_speed(xCell, t0);
	// };
}

// vr_smallgibs_test.qc:442
void VR_SmallGib_StickRound (float xRound)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_SmallGib_StickRound, 2);
	float speed, m;
	// float speed = xRound - floor(xRound / VR_GST_SPEEDS) * VR_GST_SPEEDS;
	speed = xRound - (qbi::floor(xRound / G->QVR_HS_RIGHT_UPPER_HOLSTER_) * G->QVR_HS_RIGHT_UPPER_HOLSTER_);
	// for(float m = 0; m < VR_GST_MODELS; m++)
	m = 0.0f;
	for (;;)
	{
		frame.loop (2);
		if (!(m < G->QVR_HS_RIGHT_HIP_HOLSTER_)) break;
		// VR_SmallGib_StickThrow(speed * VR_GST_MODELS + m);
		qc::VR_SmallGib_StickThrow((speed * G->QVR_HS_RIGHT_HIP_HOLSTER_) + m);
		// }
		m = m + 1.0f;
	}
	// };
}

// vr_smallgibs_test.qc:452
void VR_SmallGib_StickFrame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_SmallGib_StickFrame, 3);
	float speed, m, cell, gi, gj, gc, ns, nb, sp, t0, t1, t2;
	int g_, row;
	// if(time - vr_sgib_test_t < 1.5)
	if ((G->time - G->vr_sgib_test_t) < 1.5f)
	{
		// return;
		return;
	}
	// float speed = vr_gst_k - floor(vr_gst_k / VR_GST_SPEEDS) * VR_GST_SPEEDS;
	F(OFS_RETURN) = qbi::floor(G->vr_gst_k / G->QVR_HS_RIGHT_UPPER_HOLSTER_);
	speed = G->vr_gst_k - (F(OFS_RETURN) * G->QVR_HS_RIGHT_UPPER_HOLSTER_);
	// for(float m = 0; m < VR_GST_MODELS; m++)
	m = 0.0f;
	for (;;)
	{
		frame.loop (2);
		if (!(m < G->QVR_HS_RIGHT_HIP_HOLSTER_)) break;
		// entity g = vr_gst_g[m];
		g_ = (qc::ArrayGet_vr_gst_g(m), I(OFS_RETURN));
		// float cell = speed * VR_GST_MODELS + m;
		cell = (speed * G->QVR_HS_RIGHT_HIP_HOLSTER_) + m;
		// if(g.vr_gibstick_test && g.vr_gib)
		t0 = E(g_)->vr_gibstick_test;
		if (t0 && E(g_)->vr_gib)
		{
			// vr_gst_stuck[cell] += (g.vr_gib_stuck != 0);
			t0 = E(g_)->vr_gib_stuck != 0.0f;
			t0 = (qc::ArrayGet_vr_gst_stuck(cell), F(OFS_RETURN)) + t0;
			qc::ArraySet_vr_gst_stuck(cell, t0);
			// if(g.vr_sgib)
			if (E(g_)->vr_sgib != 0.0f)
			{
				// VR_SmallGib_Remove(g);
				qc::VR_SmallGib_Remove(g_);
				// else
				// remove(g);
			}
			else
			{
				QBUILTIN(qb::remove, g_);
				// else
				// vr_gst_burst[cell] += 1;
			}
		}
		else
		{
			t0 = (qc::ArrayGet_vr_gst_burst(cell), F(OFS_RETURN)) + 1.0f;
			qc::ArraySet_vr_gst_burst(cell, t0);
			// }
		}
		m = m + 1.0f;
	}
	// vr_gst_k++;
	G->vr_gst_k = G->vr_gst_k + 1.0f;
	// vr_sgib_test_t = time;
	G->vr_sgib_test_t = G->time;
	// if(vr_gst_k < vr_gst_n * VR_GST_SPEEDS)
	if (G->vr_gst_k < (G->vr_gst_n * G->QVR_HS_RIGHT_UPPER_HOLSTER_))
	{
		// VR_SmallGib_StickRound(vr_gst_k);
		qc::VR_SmallGib_StickRound(G->vr_gst_k);
		// return;
		return;
	}
	// cvar_hget(cvarh_vr_gore_stick_speed), cvar_hget(cvarh_vr_gore_stick_thrown), cvar_hget(cvarh_vr_gib_splat_speed),
	t0 = qbi::cvar_hget(G->cvarh_vr_gore_stick_speed);
	t1 = qbi::cvar_hget(G->cvarh_vr_gore_stick_thrown);
	F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_gib_splat_speed);
	// cvar_hget(cvarh_vr_gib_splat_throw), vr_gst_n));
	t2 = F(OFS_RETURN);
	F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_gib_splat_throw);
	QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(58806, "gibstick: Speed to Stick %g, Thrown Gibs Stick %g, Gib Splat..."), t0, t1, t2, F(OFS_RETURN), G->vr_gst_n));
	// for(gi = 0; gi < VR_GST_MODELS; gi++)
	gi = 0.0f;
	for (;;)
	{
		frame.loop (2);
		if (!(gi < G->QVR_HS_RIGHT_HIP_HOLSTER_)) break;
		// row = strcat("gibstick: ", VR_SmallGib_StickName(gi));
		I(OFS_RETURN) = qc::VR_SmallGib_StickName(gi);
		row = QBUILTINI(qb::strcat, QSTR(58807, "gibstick: "), F(OFS_RETURN));
		// for(gj = 0; gj < VR_GST_SPEEDS; gj++)
		gj = 0.0f;
		for (;;)
		{
			frame.loop (2);
			if (!(gj < G->QVR_HS_RIGHT_UPPER_HOLSTER_)) break;
			// gc = gj * VR_GST_MODELS + gi;
			gc = (gj * G->QVR_HS_RIGHT_HIP_HOLSTER_) + gi;
			// float ns = vr_gst_stuck[gc];
			ns = (qc::ArrayGet_vr_gst_stuck(gc), F(OFS_RETURN));
			// float nb = vr_gst_burst[gc];
			nb = (qc::ArrayGet_vr_gst_burst(gc), F(OFS_RETURN));
			// float sp = vr_gst_speed[gc] / vr_gst_n;
			qc::ArrayGet_vr_gst_speed(gc);
			sp = F(OFS_RETURN) / G->vr_gst_n;
			// row = strcat(row, sprintf(" | %g m/s %g/%g (%g) %.0f", 2 + gj, ns, vr_gst_n, nb, sp));
			QBUILTIN(qb::sprintf, QSTR(58808, " | %g m/s %g/%g (%g) %.0f"), 2.0f + gj, ns, G->vr_gst_n, nb, sp);
			row = QBUILTINI(qb::strcat, row, F(OFS_RETURN));
			// }
			gj = gj + 1.0f;
		}
		// bprint(strcat(row, "\n"));
		QBUILTIN(qb::bprint, QBUILTINF(qb::strcat, row, QSTR(53510, "\n")));
		// }
		gi = gi + 1.0f;
	}
	// vr_sgib_test = 0;
	G->vr_sgib_test = 0.0f;
	// };
}

// vr_smallgibs_test.qc:511
void VR_SmallGib_TestBloodless (int m, float n)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_SmallGib_TestBloodless, 9);
	float kind, made, hurt, i, ternary_77515;
	int name, ternary, ternary_77510, ternary_77511;
	glm::vec3 mid, fwd;
	// vector mid = (m.absmin + m.absmax) * 0.5;
	mid = (E(m)->absmin + E(m)->absmax) * 0.5f;
	// vector fwd = mid - self.origin;
	fwd = mid - E(G->self)->origin;
	// fwd_z = 0;
	fwd.z = 0.0f;
	// fwd = normalize(fwd);
	fwd = qbi::normalize(fwd);
	// for(float kind = 0; kind < 4; kind++)
	kind = 0.0f;
	for (;;)
	{
		frame.loop (2);
		if (!(kind < 4.0f)) break;
		// string name = kind == 0 ? "shove" : (kind == 1 ? "bash" : (kind == 2 ? "slap" : "punch"));
		if (kind == 0.0f)
		{
			ternary = QSTR(54550, "shove");
		}
		else
		{
			if (kind == 1.0f)
			{
				ternary_77510 = QSTR(54549, "bash");
			}
			else
			{
				if (kind == 2.0f)
				{
					ternary_77511 = QSTR(54496, "slap");
				}
				else
				{
					ternary_77511 = QSTR(54495, "punch");
				}
				ternary_77510 = ternary_77511;
			}
			ternary = ternary_77510;
		}
		name = ternary;
		// float made = vr_sgib_made;
		made = G->vr_sgib_made;
		// float hurt = 0;
		hurt = 0.0f;
		// VR_SmallGib_TestGoreMark();
		qc::VR_SmallGib_TestGoreMark();
		// for(float i = 0; i < n; i++)
		i = 0.0f;
		for (;;)
		{
			frame.loop (2);
			if (!(i < n)) break;
			// m.health = 100000;
			Ent (m).set (&qfields::health, 100000.0f);
			// if(kind < 2)
			if (kind < 2.0f)
			{
				// VR_Bash_Hit(m, mid, fwd, kind == 0 ? QVR_HITKIND_SHOVE : QVR_HITKIND_BASH, -1, 1, 1);
				if (kind == 0.0f)
				{
					ternary_77515 = G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
				}
				else
				{
					ternary_77515 = G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
				}
				qc::VR_Bash_Hit(m, mid, fwd, ternary_77515, -1.0f, 1.0f, 1.0f);
				// else
				// VR_Hit_Begin(QVR_HITKIND_MELEE, cVR_MainHand, mid, fwd);
			}
			else
			{
				qc::VR_Hit_Begin(G->TRUE_, G->TRUE_, mid, fwd);
				// vr_melee_slap = (kind == 2);
				G->vr_melee_slap = kind == 2.0f;
				// if(!vr_melee_slap)
				if (!QI(G->vr_melee_slap))
				{
					// VR_HitBloodSplash(m, mid, 25);
					qc::VR_HitBloodSplash(m, mid, 25.0f);
				}
				// T_Damage_VRMelee(m, self, self, 25);
				qc::T_Damage_VRMelee(m, G->self.ofs (), G->self.ofs (), 25.0f);
				// vr_melee_slap = FALSE;
				G->vr_melee_slap = G->cVR_OffHand;
				// VR_Hit_End();
				qc::VR_Hit_End();
				// hurt = hurt + (100000 - m.health);
			}
			hurt = hurt + (100000.0f - E(m)->health);
			// }
			i = i + 1.0f;
		}
		// vr_sgib_made - made));
		QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(58809, "sgibtest: bloodless %s: %d on %s, %.0f damage, %d small gibs..."), name, n, E(m)->classname.bits (), hurt, G->vr_sgib_made - made));
		// VR_SmallGib_TestGorePrint(strcat("bloodless ", name));
		qc::VR_SmallGib_TestGorePrint(QI(QBUILTINF(qb::strcat, QSTR(58810, "bloodless "), name)));
		// }
		kind = kind + 1.0f;
	}
	// };
}

// vr_smallgibs_test.qc:551
int VR_SmallGib_TestHead (glm::vec3 at)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_SmallGib_TestHead, 1);
	int h;
	// entity h = spawn();
	h = QBUILTINI(qb::spawn);
	// setmodel(h, "progs/h_player.mdl");
	QBUILTIN(qb::setmodel, h, QSTR(53722, "progs/h_player.mdl"));
	// setorigin(h, at);
	QBUILTIN(qb::setorigin, h, at);
	// h.think = SUB_Remove;
	Ent (h).set (&qfields::think, G->SUB_Remove);
	// h.nextthink = time + 10;
	Ent (h).set (&qfields::nextthink, G->time + 10.0f);
	// VR_MakeGibGrabbable(h);
	qc::VR_MakeGibGrabbable(h);
	// VR_Gib_MakeDestroyable(h, 1.5);
	qc::VR_Gib_MakeDestroyable(h, 1.5f);
	// h.vr_gib_armtime = time;
	Ent (h).set (&qfields::vr_gib_armtime, G->time);
	// h.takedamage = DAMAGE_YES;
	Ent (h).set (&qfields::takedamage, G->TRUE_);
	// h.movetype = MOVETYPE_TOSS;
	Ent (h).set (&qfields::movetype, G->QVR_HS_RIGHT_HIP_HOLSTER_);
	// return h;
	return h;
}

// vr_smallgibs_test.qc:571
void VR_SmallGib_TestImpact ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_SmallGib_TestImpact, 1);
	float t2 = F(83987); // (read before written on a path: the VM's slot)
	float m2u, bs, bestFrac, yaw, k, spd, ternary, held, j, hit, ternary_77524, speed, t0;
	int probe, h, ternary_77521, t, ternary_77530, ternary_77531;
	glm::vec3 oldVel, wallDir, eye, wall, before, v0;
	// float m2u = VRMetersToUnits();
	m2u = qc::VRMetersToUnits();
	// entity probe = VR_SmallGib_TestHead(self.origin + '0 0 200');
	probe = qc::VR_SmallGib_TestHead(E(G->self)->origin + glm::vec3(0.0f, 0.0f, 200.0f));
	// float bs = VR_Gib_BurstSpeed(probe);
	bs = qc::VR_Gib_BurstSpeed(probe);
	// remove(probe);
	QBUILTIN(qb::remove, probe);
	// vector oldVel = self.offhandvel;
	oldVel = E(G->self)->offhandvel;
	// float bestFrac = 2;
	bestFrac = 2.0f;
	// vector wallDir = '0 0 0';
	wallDir = glm::vec3(0.0f, 0.0f, 0.0f);
	// vector eye = self.origin + '0 0 16';
	eye = E(G->self)->origin + glm::vec3(0.0f, 0.0f, 16.0f);
	// for(float yaw = 0; yaw < 360; yaw = yaw + 90)
	yaw = 0.0f;
	for (;;)
	{
		frame.loop (2);
		if (!(yaw < 360.0f)) break;
		// makevectors('0 1 0' * yaw);
		QBUILTIN(qb::makevectors, glm::vec3(0.0f, 1.0f, 0.0f) * yaw);
		// traceline(eye, eye + v_forward * 400, TRUE, self);
		QBUILTIN(qb::traceline, eye, eye + (G->v_forward * 400.0f), G->TRUE_, G->self);
		// if(trace_fraction < bestFrac && !trace_startsolid)
		t2 = !G->trace_startsolid;
		if ((G->trace_fraction < bestFrac) && t2)
		{
			// bestFrac = trace_fraction;
			bestFrac = G->trace_fraction;
			// wallDir = v_forward;
			wallDir = G->v_forward;
		}
		// }
		yaw = yaw + 90.0f;
	}
	// if(bestFrac >= 1 || !VRIsHandEmpty(self, cVR_OffHand))
	t0 = bestFrac >= 1.0f;
	if (!QI(t0))
	{
		t2 = !qc::VRIsHandEmpty(G->self.ofs (), G->cVR_OffHand);
	}
	if (t0 || t2)
	{
		// bprint(sprintf("sgibtest: impact: no wall within 400 units, or the off hand is full (%.2f)\n", bestFrac));
		QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(58811, "sgibtest: impact: no wall within 400 units, or the off hand ..."), bestFrac));
		// else
		// vector wall = eye + wallDir * (400 * bestFrac);
	}
	else
	{
		wall = eye + (wallDir * (400.0f * bestFrac));
		// for(float k = 0; k < 2; k++)
		k = 0.0f;
		for (;;)
		{
			frame.loop (2);
			if (!(k < 2.0f)) break;
			// float spd = k == 0 ? bs * 2 : bs / 3;
			if (k == 0.0f)
			{
				ternary = bs * 2.0f;
			}
			else
			{
				ternary = bs / 3.0f;
			}
			spd = ternary;
			// entity h = VR_SmallGib_TestHead(wall - wallDir * 20);
			h = qc::VR_SmallGib_TestHead(wall - (wallDir * 20.0f));
			// VR_Carry_Start(self, cVR_OffHand, h);
			qc::VR_Carry_Start(G->self.ofs (), G->cVR_OffHand, h);
			// setorigin(h, wall - wallDir * 20);
			QBUILTIN(qb::setorigin, h, wall - (wallDir * 20.0f));
			// h.velocity = wallDir * (spd * m2u);
			v0 = wallDir * (spd * m2u);
			Ent (h).set (&qfields::velocity, v0);
			// self.offhandvel = wallDir * spd;
			game::self ().set (&qfields::offhandvel, wallDir * spd);
			// float held = h.carry_player == self;
			held = E(h)->carry_player == G->self;
			// VR_Carry_Follow(h, wall + wallDir * 6);
			qc::VR_Carry_Follow(h, wall + (wallDir * 6.0f));
			// self.offhandvel = oldVel;
			game::self ().set (&qfields::offhandvel, oldVel);
			// spd, bs, h.vr_gib ? "not burst" : "burst"));
			if (E(h)->vr_gib != 0.0f)
			{
				ternary_77521 = QSTR(54219, "not burst");
			}
			else
			{
				ternary_77521 = QSTR(54220, "burst");
			}
			QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(58812, "sgibtest: impact: held %d, smashed into the wall at %.2f m/s..."), held, spd, bs, ternary_77521));
			// if(h.vr_gib)
			if (E(h)->vr_gib != 0.0f)
			{
				// VR_Gib_KnockOut(self, h);
				qc::VR_Gib_KnockOut(G->self.ofs (), h);
				// h.nextthink = time + 0.1;
				Ent (h).set (&qfields::nextthink, G->time + 0.100000001f);
			}
			// }
			k = k + 1.0f;
		}
		// makevectors('0 1 0' * self.v_viewangle_y);
	}
	QBUILTIN(qb::makevectors, glm::vec3(0.0f, 1.0f, 0.0f) * E(G->self)->v_viewangle.y);
	// for(float j = 0; j < 4; j++)
	j = 0.0f;
	for (;;)
	{
		frame.loop (2);
		if (!(j < 4.0f)) break;
		// float hit = (j == 0 || j == 2) ? 0.6 : 1.5;
		if ((j == 0.0f) || (j == 2.0f))
		{
			ternary_77524 = 0.600000024f;
		}
		else
		{
			ternary_77524 = 1.5f;
		}
		hit = ternary_77524;
		// float speed = bs * hit;
		speed = bs * hit;
		// entity t = VR_SmallGib_TestHead(self.origin + v_forward * 40 + v_right * (j * 20 - 30) + '0 0 40');
		v0 = E(G->self)->origin + (G->v_forward * 40.0f);
		t = qc::VR_SmallGib_TestHead((v0 + (G->v_right * ((j * 20.0f) - 30.0f))) + glm::vec3(0.0f, 0.0f, 40.0f));
		// t.velocity = '0 0 -120';
		Ent (t).set (&qfields::velocity, glm::vec3(0.0f, 0.0f, -120.0f));
		// vector before = t.velocity;
		before = E(t)->velocity;
		// self.offhandvel = '0 0 1' * speed;
		game::self ().set (&qfields::offhandvel, glm::vec3(0.0f, 0.0f, 1.0f) * speed);
		// if(j < 2)
		if (j < 2.0f)
		{
			// VR_Gib_Struck(self, cVR_OffHand, t);
			qc::VR_Gib_Struck(G->self.ofs (), G->cVR_OffHand, t);
			// else
			// VR_Gib_Blow(cVR_OffHand, t, speed, t.origin, '0 0 1');
		}
		else
		{
			qc::VR_Gib_Blow(G->cVR_OffHand, t, speed, E(t)->origin, glm::vec3(0.0f, 0.0f, 1.0f));
			// self.offhandvel = oldVel;
		}
		game::self ().set (&qfields::offhandvel, oldVel);
		// bprint(sprintf("sgibtest: impact: tossed, %s from below at %.2f m/s (%.1fx): %s, ", j < 2 ? "touched" : "a blow",
		if (j < 2.0f)
		{
			ternary_77530 = QSTR(54656, "touched");
		}
		else
		{
			ternary_77530 = QSTR(54339, "a blow");
			// speed, hit, t.vr_gib ? "not burst" : "burst"));
		}
		if (E(t)->vr_gib != 0.0f)
		{
			ternary_77531 = QSTR(54219, "not burst");
		}
		else
		{
			ternary_77531 = QSTR(54220, "burst");
		}
		QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(58816, "sgibtest: impact: tossed, %s from below at %.2f m/s (%.1fx):..."), ternary_77530, speed, hit, ternary_77531));
		// bprint(sprintf("velocity %v to %v (up %+.0f), %.1f health left\n", before, t.velocity, t.velocity_z - before_z,
		// t.vr_gib_hp));
		QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(58817, "velocity %v to %v (up %+.0f), %.1f health left\n"), before, E(t)->velocity, E(t)->velocity.z - before.z, E(t)->vr_gib_hp));
		// }
		j = j + 1.0f;
	}
	// };
}

// vr_smallgibs_test.qc:653
void VR_SmallGib_TestMultOne (int xE, int xName, float xBrains, float xWant)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_SmallGib_TestMultOne, 3);
	float got, ok;
	int ternary;
	// float got = VR_SmallGib_Mult(xE, xBrains);
	got = qc::VR_SmallGib_Mult(xE, xBrains);
	// float ok = fabs(got - xWant) < 0.001;
	ok = qbi::fabs(got - xWant) < 0.00100000005f;
	// vr_sgib_mtest_pass += ok;
	G->vr_sgib_mtest_pass = G->vr_sgib_mtest_pass + ok;
	// vr_sgib_mtest_fail += !ok;
	G->vr_sgib_mtest_fail = G->vr_sgib_mtest_fail + (!ok);
	// bprint(sprintf("sgibtest: mults: %s %s: %g (want %g; by name %g)\n", xName, ok ? "PASS" : "FAIL", got, xWant,
	if (ok != 0.0f)
	{
		ternary = QSTR(53506, "PASS");
	}
	else
	{
		ternary = QSTR(53507, "FAIL");
		// cvar(xName)));
	}
	QBUILTIN(qb::cvar, xName);
	QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(58818, "sgibtest: mults: %s %s: %g (want %g; by name %g)\n"), xName, ternary, got, xWant, F(OFS_RETURN)));
	// }
}

// vr_smallgibs_test.qc:663
void VR_SmallGib_TestMultName (int xE, int xName, float xBrains, float xDefault)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_SmallGib_TestMultName, 5);
	// VR_SmallGib_TestMultOne(xE, xName, xBrains, xDefault); // (monsters.txt's)
	qc::VR_SmallGib_TestMultOne(xE, xName, xBrains, xDefault);
	// cvar_set(xName, "2.5");
	QBUILTIN(qb::cvar_set, xName, QSTR(58819, "2.5"));
	// VR_SmallGib_TestMultOne(xE, xName, xBrains, 2.5);
	qc::VR_SmallGib_TestMultOne(xE, xName, xBrains, 2.5f);
	// cvar_set(xName, sprintf("%g", xDefault));
	QBUILTIN(qb::sprintf, QSTR(54991, "%g"), xDefault);
	QBUILTIN(qb::cvar_set, xName, F(OFS_RETURN));
	// VR_SmallGib_TestMultOne(xE, xName, xBrains, xDefault);
	qc::VR_SmallGib_TestMultOne(xE, xName, xBrains, xDefault);
	// }
}

// vr_smallgibs_test.qc:672
void VR_SmallGib_TestMults ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_SmallGib_TestMults, 3);
	int e;
	// vr_sgib_mtest_pass = vr_sgib_mtest_fail = 0;
	G->vr_sgib_mtest_fail = 0.0f;
	G->vr_sgib_mtest_pass = 0.0f;
	// entity e = spawn();
	e = QBUILTINI(qb::spawn);
	// e.th_die = army_die;
	Ent (e).set (&qfields::th_die, G->army_die);
	// VR_SmallGib_TestMultName(e, "vr_smallgibs_mult_grunt", FALSE, 1);
	qc::VR_SmallGib_TestMultName(e, QSTR(53147, "vr_smallgibs_mult_grunt"), G->cVR_OffHand, 1.0f);
	// e.th_die = enf_die;
	Ent (e).set (&qfields::th_die, G->enf_die);
	// VR_SmallGib_TestMultName(e, "vr_smallgibs_brains_mult_enforcer", TRUE, 1.25);
	qc::VR_SmallGib_TestMultName(e, QSTR(53112, "vr_smallgibs_brains_mult_enforcer"), G->TRUE_, 1.25f);
	// e.th_die = sham_die;
	Ent (e).set (&qfields::th_die, G->sham_die);
	// VR_SmallGib_TestMultName(e, "vr_smallgibs_brains_mult_shambler", TRUE, 2);
	qc::VR_SmallGib_TestMultName(e, QSTR(53123, "vr_smallgibs_brains_mult_shambler"), G->TRUE_, 2.0f);
	// e.th_die = ogre_die;
	Ent (e).set (&qfields::th_die, G->ogre_die);
	// VR_SmallGib_TestMultName(e, "vr_smallgibs_mult_ogre", FALSE, 1.5);
	qc::VR_SmallGib_TestMultName(e, QSTR(53151, "vr_smallgibs_mult_ogre"), G->cVR_OffHand, 1.5f);
	// remove(e);
	QBUILTIN(qb::remove, e);
	// bprint(sprintf("sgibtest: mults: %d passed, %d failed\n", vr_sgib_mtest_pass, vr_sgib_mtest_fail));
	QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(58820, "sgibtest: mults: %d passed, %d failed\n"), G->vr_sgib_mtest_pass, G->vr_sgib_mtest_fail));
	// }
}

// vr_smallgibs_test.qc:691
void VR_SmallGib_TestStrstrofsCheck (int xWhat, float xGot, float xWant)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_SmallGib_TestStrstrofsCheck, 3);
	float ok;
	int ternary;
	// float ok = xGot == xWant;
	ok = xGot == xWant;
	// if(ok) vr_sgib_sso_pass = vr_sgib_sso_pass + 1;
	if (ok != 0.0f)
	{
		G->vr_sgib_sso_pass = G->vr_sgib_sso_pass + 1.0f;
		// else vr_sgib_sso_fail = vr_sgib_sso_fail + 1;
	}
	else
	{
		G->vr_sgib_sso_fail = G->vr_sgib_sso_fail + 1.0f;
		// bprint(sprintf("strstrofs: %s %s: %g (want %g)\n", ok ? "PASS" : "FAIL", xWhat, xGot, xWant));
	}
	if (ok != 0.0f)
	{
		ternary = QSTR(53506, "PASS");
	}
	else
	{
		ternary = QSTR(53507, "FAIL");
	}
	QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(58821, "strstrofs: %s %s: %g (want %g)\n"), ternary, xWhat, xGot, xWant));
	// };
}

// vr_smallgibs_test.qc:699
void VR_SmallGib_TestStrstrofs ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_SmallGib_TestStrstrofs, 6);
	float t0;
	int a, b;
	// vr_sgib_sso_pass = vr_sgib_sso_fail = 0;
	G->vr_sgib_sso_fail = 0.0f;
	G->vr_sgib_sso_pass = 0.0f;
	// VR_SmallGib_TestStrstrofsCheck("found at 0", strstrofs("_brains_mult", "_brains_", 0), 0);
	QBUILTIN(qb::strstrofs, QSTR(58823, "_brains_mult"), QSTR(58824, "_brains_"), 0.0f);
	qc::VR_SmallGib_TestStrstrofsCheck(QSTR(58822, "found at 0"), F(OFS_RETURN), 0.0f);
	// VR_SmallGib_TestStrstrofsCheck("found later", strstrofs("vr_smallgibs_brains_mult_dog", "_brains_", 0), 12);
	QBUILTIN(qb::strstrofs, QSTR(53110, "vr_smallgibs_brains_mult_dog"), QSTR(58824, "_brains_"), 0.0f);
	qc::VR_SmallGib_TestStrstrofsCheck(QSTR(58825, "found later"), F(OFS_RETURN), 12.0f);
	// VR_SmallGib_TestStrstrofsCheck("not found", strstrofs("vr_smallgibs_mult_dog", "_brains_", 0), -1);
	QBUILTIN(qb::strstrofs, QSTR(53141, "vr_smallgibs_mult_dog"), QSTR(58824, "_brains_"), 0.0f);
	qc::VR_SmallGib_TestStrstrofsCheck(QSTR(58826, "not found"), F(OFS_RETURN), -1.0f);
	// VR_SmallGib_TestStrstrofsCheck("not found, >= 0 false", strstrofs("vr_smallgibs_mult_grunt", "_brains_", 0) >= 0, FALSE);
	t0 = QBUILTINF(qb::strstrofs, QSTR(53147, "vr_smallgibs_mult_grunt"), QSTR(58824, "_brains_"), 0.0f) >= 0.0f;
	qc::VR_SmallGib_TestStrstrofsCheck(QSTR(58827, "not found, >= 0 false"), t0, G->cVR_OffHand);
	// VR_SmallGib_TestStrstrofsCheck("found, >= 0 true", strstrofs("vr_smallgibs_brains_mult_grunt", "_brains_", 0) >= 0, TRUE);
	t0 = QBUILTINF(qb::strstrofs, QSTR(53116, "vr_smallgibs_brains_mult_grunt"), QSTR(58824, "_brains_"), 0.0f) >= 0.0f;
	qc::VR_SmallGib_TestStrstrofsCheck(QSTR(58828, "found, >= 0 true"), t0, G->TRUE_);
	// VR_SmallGib_TestStrstrofsCheck("offset at the match", strstrofs("abcabc", "abc", 3), 3);
	QBUILTIN(qb::strstrofs, QSTR(58830, "abcabc"), QSTR(55054, "abc"), 3.0f);
	qc::VR_SmallGib_TestStrstrofsCheck(QSTR(58829, "offset at the match"), F(OFS_RETURN), 3.0f);
	// VR_SmallGib_TestStrstrofsCheck("offset past the first match", strstrofs("abcabc", "abc", 1), 3);
	QBUILTIN(qb::strstrofs, QSTR(58830, "abcabc"), QSTR(55054, "abc"), 1.0f);
	qc::VR_SmallGib_TestStrstrofsCheck(QSTR(58831, "offset past the first match"), F(OFS_RETURN), 3.0f);
	// VR_SmallGib_TestStrstrofsCheck("offset past every match", strstrofs("abcabc", "abc", 4), -1);
	QBUILTIN(qb::strstrofs, QSTR(58830, "abcabc"), QSTR(55054, "abc"), 4.0f);
	qc::VR_SmallGib_TestStrstrofsCheck(QSTR(58832, "offset past every match"), F(OFS_RETURN), -1.0f);
	// VR_SmallGib_TestStrstrofsCheck("offset past the end", strstrofs("abc", "a", 10), -1);
	QBUILTIN(qb::strstrofs, QSTR(55054, "abc"), QSTR(55407, "a"), 10.0f);
	qc::VR_SmallGib_TestStrstrofsCheck(QSTR(58833, "offset past the end"), F(OFS_RETURN), -1.0f);
	// VR_SmallGib_TestStrstrofsCheck("negative offset", strstrofs("abc", "a", -1), -1);
	QBUILTIN(qb::strstrofs, QSTR(55054, "abc"), QSTR(55407, "a"), -1.0f);
	qc::VR_SmallGib_TestStrstrofsCheck(QSTR(58834, "negative offset"), F(OFS_RETURN), -1.0f);
	// VR_SmallGib_TestStrstrofsCheck("empty in empty", strstrofs("", "", 0), 0);
	QBUILTIN(qb::strstrofs, QSTR(53425, ""), QSTR(53425, ""), 0.0f);
	qc::VR_SmallGib_TestStrstrofsCheck(QSTR(58835, "empty in empty"), F(OFS_RETURN), 0.0f);
	// VR_SmallGib_TestStrstrofsCheck("empty sub", strstrofs("abc", "", 0), 0);
	QBUILTIN(qb::strstrofs, QSTR(55054, "abc"), QSTR(53425, ""), 0.0f);
	qc::VR_SmallGib_TestStrstrofsCheck(QSTR(58836, "empty sub"), F(OFS_RETURN), 0.0f);
	// VR_SmallGib_TestStrstrofsCheck("empty sub at the end", strstrofs("abc", "", 3), 3);
	QBUILTIN(qb::strstrofs, QSTR(55054, "abc"), QSTR(53425, ""), 3.0f);
	qc::VR_SmallGib_TestStrstrofsCheck(QSTR(58837, "empty sub at the end"), F(OFS_RETURN), 3.0f);
	// VR_SmallGib_TestStrstrofsCheck("sub in empty", strstrofs("", "a", 0), -1);
	QBUILTIN(qb::strstrofs, QSTR(53425, ""), QSTR(55407, "a"), 0.0f);
	qc::VR_SmallGib_TestStrstrofsCheck(QSTR(58838, "sub in empty"), F(OFS_RETURN), -1.0f);
	// VR_SmallGib_TestStrstrofsCheck("sub longer than str", strstrofs("ab", "abc", 0), -1);
	QBUILTIN(qb::strstrofs, QSTR(58840, "ab"), QSTR(55054, "abc"), 0.0f);
	qc::VR_SmallGib_TestStrstrofsCheck(QSTR(58839, "sub longer than str"), F(OFS_RETURN), -1.0f);
	// VR_SmallGib_TestStrstrofsCheck("strcat temp, not found", strstrofs(strcat("vr_smallgibs", "_mult_dog"), "_brains_", 0), -1);
	QBUILTIN(qb::strstrofs, QBUILTINF(qb::strcat, QSTR(53102, "vr_smallgibs"), QSTR(58842, "_mult_dog")), QSTR(58824, "_brains_"), 0.0f);
	qc::VR_SmallGib_TestStrstrofsCheck(QSTR(58841, "strcat temp, not found"), F(OFS_RETURN), -1.0f);
	// VR_SmallGib_TestStrstrofsCheck("strcat temp, found", strstrofs(strcat("vr_smallgibs", "_brains_mult_dog"), "_brains_", 0), 12);
	QBUILTIN(qb::strstrofs, QBUILTINF(qb::strcat, QSTR(53102, "vr_smallgibs"), QSTR(58844, "_brains_mult_dog")), QSTR(58824, "_brains_"), 0.0f);
	qc::VR_SmallGib_TestStrstrofsCheck(QSTR(58843, "strcat temp, found"), F(OFS_RETURN), 12.0f);
	// VR_SmallGib_TestStrstrofsCheck("ftos temp", strstrofs(ftos(123.5), ".", 0), 3);
	QBUILTIN(qb::strstrofs, QBUILTINF(qb::ftos, 123.5f), QSTR(58847, "."), 0.0f);
	qc::VR_SmallGib_TestStrstrofsCheck(QSTR(58845, "ftos temp"), F(OFS_RETURN), 3.0f);
	// VR_SmallGib_TestStrstrofsCheck("sprintf temps both", strstrofs(sprintf("x%sy", "ab"), sprintf("%s", "by"), 0), 2);
	QBUILTIN(qb::sprintf, QSTR(58849, "x%sy"), QSTR(58840, "ab"));
	t0 = F(OFS_RETURN);
	QBUILTIN(qb::sprintf, QSTR(58850, "%s"), QSTR(58851, "by"));
	QBUILTIN(qb::strstrofs, t0, F(OFS_RETURN), 0.0f);
	qc::VR_SmallGib_TestStrstrofsCheck(QSTR(58848, "sprintf temps both"), F(OFS_RETURN), 2.0f);
	// string a = ftos(7); // two temps alive at once: the first must survive the second
	a = QBUILTINI(qb::ftos, 7.0f);
	// string b = strcat("q", "7");
	b = QBUILTINI(qb::strcat, QSTR(55420, "q"), QSTR(58852, "7"));
	// VR_SmallGib_TestStrstrofsCheck("older temp", strstrofs(a, "7", 0), 0);
	QBUILTIN(qb::strstrofs, a, QSTR(58852, "7"), 0.0f);
	qc::VR_SmallGib_TestStrstrofsCheck(QSTR(58853, "older temp"), F(OFS_RETURN), 0.0f);
	// VR_SmallGib_TestStrstrofsCheck("newer temp", strstrofs(b, "7", 0), 1);
	QBUILTIN(qb::strstrofs, b, QSTR(58852, "7"), 0.0f);
	qc::VR_SmallGib_TestStrstrofsCheck(QSTR(58854, "newer temp"), F(OFS_RETURN), 1.0f);
	// bprint(sprintf("strstrofs: %d passed, %d failed\n", vr_sgib_sso_pass, vr_sgib_sso_fail));
	QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(58855, "strstrofs: %d passed, %d failed\n"), G->vr_sgib_sso_pass, G->vr_sgib_sso_fail));
	// };
}

// vr_smallgibs_test.qc:728
void VR_SmallGib_TestStart (float xCase)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_SmallGib_TestStart, 2);
	float n, ternary, dmg, ternary_77503, wd, ternary_77506, wfrac, ternary_77525, k, lowest, firstFive, s, bestFrac, yaw, w, ternary_77554, cnt, rigid, asleep, stuck, held, brains, sz, szMin, szMax, last, r, qs, ternary_77571, b0, bd, ternary_77574, gc, uf, crowd, ternary_77584, i, ring, ang, t0, t4;
	int m, mon, oself20, spot, oself18, lg, spk, ternary_77527, ternary_77528, oself, g_, tg, q, p, made;
	glm::vec3 weye, wto, feet, from, at, wallDir, eye, wall, from_77550, qd, feet_77576, ufd, c, at_77592, v0, v1, v3, v4;
	// if(xCase == 29)
	if (xCase == 29.0f)
	{
		// AD_BuiltinsTest(self); // the other builtins AD imports by name (vr_ad_test.qc; any map)
		qc::AD_BuiltinsTest(G->self.ofs ());
		// return;
		return;
	}
	// if(xCase == 28)
	if (xCase == 28.0f)
	{
		// VR_SmallGib_TestStrstrofs(); // (any map; test 27's name matching once used it)
		qc::VR_SmallGib_TestStrstrofs();
		// return;
		return;
	}
	// if(xCase == 27)
	if (xCase == 27.0f)
	{
		// VR_SmallGib_TestMults();
		qc::VR_SmallGib_TestMults();
		// return;
		return;
	}
	// vr_sgib_test = xCase;
	G->vr_sgib_test = xCase;
	// vr_sgib_test_step = 0;
	G->vr_sgib_test_step = 0.0f;
	// vr_sgib_test_t = time;
	G->vr_sgib_test_t = G->time;
	// vr_sgib_test_m = VR_SmallGib_TestTarget(self);
	G->vr_sgib_test_m = Ent (qc::VR_SmallGib_TestTarget(G->self.ofs ()));
	// float n = cvar_hget(cvarh_vr_smallgibs_test_n);
	n = qbi::cvar_hget(G->cvarh_vr_smallgibs_test_n);
	// n = n > 0 ? n : 200;
	if (n > 0.0f)
	{
		ternary = n;
	}
	else
	{
		ternary = 200.0f;
	}
	n = ternary;
	// float dmg = cvar_hget(cvarh_vr_smallgibs_test_dmg);
	dmg = qbi::cvar_hget(G->cvarh_vr_smallgibs_test_dmg);
	// dmg = dmg > 0 ? dmg : 35;
	if (dmg > 0.0f)
	{
		ternary_77503 = dmg;
	}
	else
	{
		ternary_77503 = 35.0f;
	}
	dmg = ternary_77503;
	// entity m = vr_sgib_test_m;
	m = G->vr_sgib_test_m.ofs ();
	// if(xCase == 15)
	if (xCase == 15.0f)
	{
		// float wd = cvar_hget(cvarh_vr_smallgibs_test_dist);
		wd = qbi::cvar_hget(G->cvarh_vr_smallgibs_test_dist);
		// wd = wd > 0 ? wd : 64;
		if (wd > 0.0f)
		{
			ternary_77506 = wd;
		}
		else
		{
			ternary_77506 = 64.0f;
		}
		wd = ternary_77506;
		// makevectors('0 1 0' * self.v_viewangle_y);
		QBUILTIN(qb::makevectors, glm::vec3(0.0f, 1.0f, 0.0f) * E(G->self)->v_viewangle.y);
		// vector weye = self.origin + '0 0 16';
		weye = E(G->self)->origin + glm::vec3(0.0f, 0.0f, 16.0f);
		// traceline(weye, weye + v_forward * 2048, TRUE, self);
		QBUILTIN(qb::traceline, weye, weye + (G->v_forward * 2048.0f), G->TRUE_, G->self);
		// float wfrac = trace_fraction;
		wfrac = G->trace_fraction;
		// vector wto = self.origin + v_forward * max(0, 2048 * trace_fraction - wd - 16);
		v0 = E(G->self)->origin;
		wto = v0 + (G->v_forward * qbi::max_(0.0f, ((2048.0f * G->trace_fraction) - wd) - 16.0f));
		// tracebox(self.origin + '0 0 2', self.mins, self.maxs, wto + '0 0 2', TRUE, self); // (off the floor)
		QBUILTIN(qb::tracebox, E(G->self)->origin + glm::vec3(0.0f, 0.0f, 2.0f), E(G->self)->mins, E(G->self)->maxs, wto + glm::vec3(0.0f, 0.0f, 2.0f), G->TRUE_, G->self);
		// if(wfrac >= 1 || trace_startsolid)
		if ((wfrac >= 1.0f) || G->trace_startsolid)
		{
			// bprint(sprintf("sgibtest: no wall ahead within 2048 units (%.2f %d, yaw %.0f)\n", wfrac, trace_startsolid, self.v_viewangle_y));
			QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(58856, "sgibtest: no wall ahead within 2048 units (%.2f %d, yaw %.0f..."), wfrac, G->trace_startsolid, E(G->self)->v_viewangle.y));
			// else
			// setorigin(self, trace_endpos);
		}
		else
		{
			QBUILTIN(qb::setorigin, G->self, G->trace_endpos);
			// self.velocity = '0 0 0';
			game::self ().set (&qfields::velocity, glm::vec3(0.0f, 0.0f, 0.0f));
			// traceline(self.origin + '0 0 16', self.origin + '0 0 16' + v_forward * 2048, TRUE, self);
			QBUILTIN(qb::traceline, E(G->self)->origin + glm::vec3(0.0f, 0.0f, 16.0f), (E(G->self)->origin + glm::vec3(0.0f, 0.0f, 16.0f)) + (G->v_forward * 2048.0f), G->TRUE_, G->self);
			// 2048 * trace_fraction, trace_plane_normal));
			QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(58857, "sgibtest: at %v, the wall ahead %.0f units away (normal %v)\n"), E(G->self)->origin, 2048.0f * G->trace_fraction, G->trace_plane_normal));
			// vr_sgib_test = 0;
		}
		G->vr_sgib_test = 0.0f;
		// return;
		return;
	}
	// if(xCase == 20)
	if (xCase == 20.0f)
	{
		// entity mon = spawn();
		mon = QBUILTINI(qb::spawn);
		// setorigin(mon, self.origin + '0 0 1' * cvar_hget(cvarh_vr_smallgibs_test_dist) * 2);
		v0 = E(G->self)->origin;
		v1 = glm::vec3(0.0f, 0.0f, 1.0f) * qbi::cvar_hget(G->cvarh_vr_smallgibs_test_dist);
		QBUILTIN(qb::setorigin, mon, v0 + (v1 * 2.0f));
		// mon.flags = FL_MONSTER;
		Ent (mon).set (&qfields::flags, G->FL_MONSTER_);
		// mon.ammo_shells = 5;
		Ent (mon).set (&qfields::ammo_shells, 5.0f);
		// entity oself20 = self;
		oself20 = G->self.ofs ();
		// self = mon;
		G->self = Ent (mon);
		// DropBackpack();
		qc::DropBackpack();
		// self = oself20;
		G->self = Ent (oself20);
		// remove(mon);
		QBUILTIN(qb::remove, mon);
		// vr_sgib_test_a = self.health;
		G->vr_sgib_test_a = E(G->self)->health;
		// vr_fling_drophits = 0;
		G->vr_fling_drophits = 0.0f;
		// vr_fling_dropspared = 0;
		G->vr_fling_dropspared = 0.0f;
		// bprint(sprintf("sgibtest: a monster's backpack dropped %.0f units over you\n", cvar_hget(cvarh_vr_smallgibs_test_dist) * 2));
		t0 = qbi::cvar_hget(G->cvarh_vr_smallgibs_test_dist) * 2.0f;
		QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(58858, "sgibtest: a monster's backpack dropped %.0f units over you\n"), t0));
		// return;
		return;
	}
	// if(xCase == 18 && m == world)
	if ((xCase == 18.0f) && (m == G->world.ofs ()))
	{
		// bprint("sgibtest: no monster near\n");
		QBUILTIN(qb::bprint, QSTR(58859, "sgibtest: no monster near\n"));
		// vr_sgib_test = 0;
		G->vr_sgib_test = 0.0f;
		// return;
		return;
	}
	// if(xCase == 18)
	if (xCase == 18.0f)
	{
		// entity spot = spawn();
		spot = QBUILTINI(qb::spawn);
		// setorigin(spot, self.origin);
		QBUILTIN(qb::setorigin, spot, E(G->self)->origin);
		// entity oself18 = self;
		oself18 = G->self.ofs ();
		// self = spot;
		G->self = Ent (spot);
		// ThrowGib("progs/gib1.mdl", -10);
		qc::ThrowGib(QSTR(53702, "progs/gib1.mdl"), -10.0f);
		// self = oself18;
		G->self = Ent (oself18);
		// vr_sgib_test_g = world;
		G->vr_sgib_test_g = G->world;
		// for(entity lg = nextent(world); lg != world; lg = nextent(lg))
		lg = QBUILTINI(qb::nextent, G->world);
		for (;;)
		{
			frame.loop (2);
			if (!(lg != G->world.ofs ())) break;
			// if(lg.vr_gib && lg.vr_gib_made == time && lg.carry_player == world)
			t0 = E(lg)->vr_gib;
			t4 = t0 != 0.0f;
			if (QI(t4))
			{
				t4 = E(lg)->vr_gib_made == G->time;
			}
			t0 = t0 && t4;
			if (QI(t0))
			{
				t4 = E(lg)->carry_player == G->world;
			}
			if (t0 && t4)
			{
				// vr_sgib_test_g = lg;
				G->vr_sgib_test_g = Ent (lg);
			}
			// }
			lg = QBUILTINI(qb::nextent, lg);
		}
		// remove(spot);
		QBUILTIN(qb::remove, spot);
		// vr_sgib_test_a = m.health;
		G->vr_sgib_test_a = E(m)->health;
		// bprint(sprintf("sgibtest: a gib made at your feet: %d\n", vr_sgib_test_g != world));
		QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(58860, "sgibtest: a gib made at your feet: %d\n"), float(G->vr_sgib_test_g != G->world)));
		// return;
		return;
	}
	// if(m == world && xCase != 8 && xCase != 9 && xCase != 11 && xCase != 12 && xCase != 14 && xCase != 21 && xCase != 22 &&
	t0 = (m == G->world.ofs ()) && (xCase != 8.0f);
	t0 = t0 && (xCase != 9.0f);
	t0 = t0 && (xCase != 11.0f);
	t0 = t0 && (xCase != 12.0f);
	t0 = t0 && (xCase != 14.0f);
	t0 = t0 && (xCase != 21.0f);
	t0 = t0 && (xCase != 22.0f);
	// xCase != 25 && xCase != 26)
	t0 = t0 && (xCase != 25.0f);
	if (t0 && (xCase != 26.0f))
	{
		// bprint("sgibtest: no monster or corpse near\n");
		QBUILTIN(qb::bprint, QSTR(58861, "sgibtest: no monster or corpse near\n"));
		// vr_sgib_test = 0;
		G->vr_sgib_test = 0.0f;
		// return;
		return;
	}
	// bprint(sprintf("sgibtest: test %d on %s (corpse %d)\n", xCase, m.classname, m.vr_corpse));
	QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(58862, "sgibtest: test %d on %s (corpse %d)\n"), xCase, E(m)->classname.bits (), E(m)->vr_corpse));
	// if(xCase == 16 || xCase == 17 || xCase == 19)
	t0 = (xCase == 16.0f) || (xCase == 17.0f);
	t4 = xCase == 19.0f;
	if (t0 || t4)
	{
		// traceline(self.origin, self.origin - '0 0 256', TRUE, self);
		QBUILTIN(qb::traceline, E(G->self)->origin, E(G->self)->origin - glm::vec3(0.0f, 0.0f, 256.0f), G->TRUE_, G->self);
		// setorigin(m, trace_endpos - '0 0 1' * m.mins_z + '0 0 1');
		QBUILTIN(qb::setorigin, m, (G->trace_endpos - (glm::vec3(0.0f, 0.0f, 1.0f) * E(m)->mins.z)) + glm::vec3(0.0f, 0.0f, 1.0f));
		// m.velocity = '0 0 0';
		Ent (m).set (&qfields::velocity, glm::vec3(0.0f, 0.0f, 0.0f));
		// vr_sgib_test_a = self.health;
		G->vr_sgib_test_a = E(G->self)->health;
		// vr_sgib_test_b = VR_SmallGib_TestNearHealth(self, m);
		G->vr_sgib_test_b = qc::VR_SmallGib_TestNearHealth(G->self.ofs (), m);
		// vr_fling_gibhits = 0;
		G->vr_fling_gibhits = 0.0f;
		// vr_fling_gibspared = 0;
		G->vr_fling_gibspared = 0.0f;
		// vr_fling_drophits = 0;
		G->vr_fling_drophits = 0.0f;
		// vr_fling_dropspared = 0;
		G->vr_fling_dropspared = 0.0f;
		// vector feet = (m.absmin + m.absmax) * 0.5;
		feet = (E(m)->absmin + E(m)->absmax) * 0.5f;
		// vector from = self.origin + '0 0 22';
		from = E(G->self)->origin + glm::vec3(0.0f, 0.0f, 22.0f);
		// if(xCase == 16 || xCase == 19)
		if ((xCase == 16.0f) || (xCase == 19.0f))
		{
			// VR_Hit_Begin(QVR_HITKIND_MELEE, cVR_MainHand, feet, normalize(feet - from));
			QSETV(OFS_RETURN, qbi::normalize(feet - from));
			qc::VR_Hit_Begin(G->TRUE_, G->TRUE_, feet, QV(OFS_RETURN));
			// T_Damage(m, self, self, xCase == 19 ? max(1, m.health) : max(m.health, m.vr_corpse_hp) + 100);
			if (xCase == 19.0f)
			{
				t0 = qbi::max_(1.0f, E(m)->health);
				ternary_77525 = t0;
			}
			else
			{
				ternary_77525 = qbi::max_(E(m)->health, E(m)->vr_corpse_hp) + 100.0f;
			}
			qc::T_Damage(m, G->self.ofs (), G->self.ofs (), ternary_77525);
			// VR_Hit_End();
			qc::VR_Hit_End();
			// else
			// VR_Hit_Begin(QVR_HITKIND_SHOT, cVR_MainHand, feet, normalize(feet - from));
		}
		else
		{
			QSETV(OFS_RETURN, qbi::normalize(feet - from));
			qc::VR_Hit_Begin(G->AID_LAVA_NAILS_, G->TRUE_, feet, QV(OFS_RETURN));
			// T_Damage(m, self, self, max(m.health, m.vr_corpse_hp) + 100);
			t0 = qbi::max_(E(m)->health, E(m)->vr_corpse_hp) + 100.0f;
			qc::T_Damage(m, G->self.ofs (), G->self.ofs (), t0);
			// VR_Hit_End();
			qc::VR_Hit_End();
			// bprint(sprintf("sgibtest: underfoot: gibbed %d, %d small gibs\n", m.vr_gib != 0, vr_sgib_made));
		}
		QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(58863, "sgibtest: underfoot: gibbed %d, %d small gibs\n"), float(E(m)->vr_gib != 0.0f), G->vr_sgib_made));
		// return;
		return;
	}
	// if(VR_IsDummy(m))
	t0 = qc::VR_IsDummy(m) != 0.0f;
	if (QI(t0))
	{
		// m.frame = 0; // (as a grunt's below; its think, which goes on, stands it again)
		Ent (m).set (&qfields::frame, 0.0f);
		// else if(m != world && m.vr_corpse != 2 && (m.flags & FL_MONSTER))
	}
	else
	{
		t0 = m != G->world.ofs ();
		if (QI(t0))
		{
			t4 = E(m)->vr_corpse != 2.0f;
		}
		t0 = t0 && t4;
		if (QI(t0))
		{
			t4 = (float)((int)E(m)->flags & (int)G->FL_MONSTER_);
		}
		if (t0 && t4)
		{
			// m.think = SUB_Null;
			Ent (m).set (&qfields::think, G->SUB_Null);
			// m.nextthink = -1;
			Ent (m).set (&qfields::nextthink, -1.0f);
			// m.frame = 0;
			Ent (m).set (&qfields::frame, 0.0f);
			// m.velocity = '0 0 0';
			Ent (m).set (&qfields::velocity, glm::vec3(0.0f, 0.0f, 0.0f));
		}
		// if(xCase == 1)
	}
	if (xCase == 1.0f)
	{
		// VR_SmallGib_TestBlasts(m, 6, cvar_hget(cvarh_vr_dmg_shotgun), '0.01 0.01 0', n, "shotgun");
		F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_dmg_shotgun);
		qc::VR_SmallGib_TestBlasts(m, 6.0f, F(OFS_RETURN), glm::vec3(0.00999999978f, 0.00999999978f, 0.0f), n, QSTR(58864, "shotgun"));
		// else if(xCase == 2)
	}
	else if (xCase == 2.0f)
	{
		// VR_SmallGib_TestBlasts(m, 14, cvar_hget(cvarh_vr_dmg_super_shotgun), '0.035 0.025 0', n, "super shotgun");
		F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_dmg_super_shotgun);
		qc::VR_SmallGib_TestBlasts(m, 14.0f, F(OFS_RETURN), glm::vec3(0.0350000001f, 0.0250000004f, 0.0f), n, QSTR(58865, "super shotgun"));
		// else if(xCase == 3 || xCase == 5)
	}
	else
	{
		t4 = xCase == 5.0f;
		if ((xCase == 3.0f) || t4)
		{
			// if(xCase == 5)
			if (xCase == 5.0f)
			{
				// n = ceil(n / 4); // (each makes 1 to 4: one frame's work)
				n = qbi::ceil(n / 4.0f);
			}
			// entity spk = spawn();
			spk = QBUILTINI(qb::spawn);
			// spk.classname = "spike";
			Ent (spk).set (&qfields::classname, game::Str (QSTR(55218, "spike")));
			// setorigin(spk, (m.absmin + m.absmax) * 0.5 + normalize(self.origin - m.origin) * 16);
			v0 = (E(m)->absmin + E(m)->absmax) * 0.5f;
			v1 = qbi::normalize(E(G->self)->origin - E(m)->origin) * 16.0f;
			QBUILTIN(qb::setorigin, spk, v0 + v1);
			// if(xCase == 5)
			if (xCase == 5.0f)
			{
				// self.super_damage_finished = time + 30;
				game::self ().set (&qfields::super_damage_finished, G->time + 30.0f);
			}
			// VR_SmallGib_TestBlows(m, spk, QVR_HITKIND_NONE, self.weapon, FALSE, cvar_hget(cvarh_vr_dmg_nail), n, xCase == 5 ? "nails, quad" : "nails");
			t4 = qbi::cvar_hget(G->cvarh_vr_dmg_nail);
			if (xCase == 5.0f)
			{
				ternary_77527 = QSTR(58866, "nails, quad");
			}
			else
			{
				ternary_77527 = QSTR(54057, "nails");
			}
			qc::VR_SmallGib_TestBlows(m, spk, G->cVR_OffHand, E(G->self)->weapon, G->cVR_OffHand, t4, n, ternary_77527);
			// VR_SmallGib_TestBlows(m, spk, QVR_HITKIND_NONE, self.weapon, FALSE, cvar_hget(cvarh_vr_dmg_super_nail), n,
			F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_dmg_super_nail);
			// xCase == 5 ? "super nails, quad" : "super nails");
			t4 = F(OFS_RETURN);
			if (xCase == 5.0f)
			{
				ternary_77528 = QSTR(58867, "super nails, quad");
			}
			else
			{
				ternary_77528 = QSTR(58868, "super nails");
			}
			qc::VR_SmallGib_TestBlows(m, spk, G->cVR_OffHand, E(G->self)->weapon, G->cVR_OffHand, t4, n, ternary_77528);
			// if(xCase == 5)
			if (xCase == 5.0f)
			{
				// VR_SmallGib_TestBlows(m, self, QVR_HITKIND_MELEE, WID_FIST, FALSE, 8, n, "a light punch, quad");
				qc::VR_SmallGib_TestBlows(m, G->self.ofs (), G->TRUE_, 0.0f, G->cVR_OffHand, 8.0f, n, QSTR(58869, "a light punch, quad"));
				// self.super_damage_finished = 0;
				game::self ().set (&qfields::super_damage_finished, 0.0f);
			}
			// remove(spk);
			QBUILTIN(qb::remove, spk);
			// else if(xCase == 23)
		}
		else if (xCase == 23.0f)
		{
			// VR_SmallGib_TestBloodless(m, min(n, 10));
			F(OFS_RETURN) = qbi::min_(n, 10.0f);
			qc::VR_SmallGib_TestBloodless(m, F(OFS_RETURN));
			// else if(xCase == 24)
		}
		else if (xCase == 24.0f)
		{
			// vr_sgib_test_b = 0; // (the blows struck, one a frame: VR_SmallGib_TestFrame)
			G->vr_sgib_test_b = 0.0f;
			// vr_sgib_test_a = n;
			G->vr_sgib_test_a = n;
			// if(m.vr_corpse == 2)
			if (E(m)->vr_corpse == 2.0f)
			{
				// m.vr_corpse_hp = 100000;
				Ent (m).set (&qfields::vr_corpse_hp, 100000.0f);
				// else
				// m.health = 100000;
			}
			else
			{
				Ent (m).set (&qfields::health, 100000.0f);
				// else if(xCase == 4)
			}
		}
		else if (xCase == 4.0f)
		{
			// VR_SmallGib_TestBlows(m, self, QVR_HITKIND_MELEE, WID_AXE, FALSE, dmg, n, "axe blade");
			qc::VR_SmallGib_TestBlows(m, G->self.ofs (), G->TRUE_, 2.0f, G->cVR_OffHand, dmg, n, QSTR(58870, "axe blade"));
			// VR_SmallGib_TestBlows(m, self, QVR_HITKIND_MELEE, WID_AXE, TRUE, dmg, n, "axe pommel");
			qc::VR_SmallGib_TestBlows(m, G->self.ofs (), G->TRUE_, 2.0f, G->TRUE_, dmg, n, QSTR(58871, "axe pommel"));
			// VR_SmallGib_TestBlows(m, self, QVR_HITKIND_MELEE, WID_SWORD, FALSE, dmg, n, "sword blade");
			qc::VR_SmallGib_TestBlows(m, G->self.ofs (), G->TRUE_, 13.0f, G->cVR_OffHand, dmg, n, QSTR(58872, "sword blade"));
			// VR_SmallGib_TestBlows(m, self, QVR_HITKIND_MELEE, WID_FIST, FALSE, 25, n, "a strong punch");
			qc::VR_SmallGib_TestBlows(m, G->self.ofs (), G->TRUE_, 0.0f, G->cVR_OffHand, 25.0f, n, QSTR(58873, "a strong punch"));
			// else if(xCase == 6)
		}
		else if (xCase == 6.0f)
		{
			// vr_sgib_test_a = vr_sgib_made;
			G->vr_sgib_test_a = G->vr_sgib_made;
			// vr_sgib_test_b = 0;
			G->vr_sgib_test_b = 0.0f;
			// VR_SmallGib_TestGoreMark();
			qc::VR_SmallGib_TestGoreMark();
			// if(m.vr_corpse == 2)
			if (E(m)->vr_corpse == 2.0f)
			{
				// m.vr_corpse_hp = 100000; // (a corpse stays dead: a ragdoll stays one)
				Ent (m).set (&qfields::vr_corpse_hp, 100000.0f);
				// else
				// m.health = max(m.health, 100000);
			}
			else
			{
				F(OFS_RETURN) = qbi::max_(E(m)->health, 100000.0f);
				Ent (m).set (&qfields::health, F(OFS_RETURN));
				// else if(xCase == 7)
			}
		}
		else if (xCase == 7.0f)
		{
			// makevectors('0 1 0' * self.v_viewangle_y);
			QBUILTIN(qb::makevectors, glm::vec3(0.0f, 1.0f, 0.0f) * E(G->self)->v_viewangle.y);
			// vector at = self.origin + v_forward * 48;
			at = E(G->self)->origin + (G->v_forward * 48.0f);
			// vr_sgib_test_a = vr_sgib_made;
			G->vr_sgib_test_a = G->vr_sgib_made;
			// entity oself = self;
			oself = G->self.ofs ();
			// self = spawn();
			G->self = Ent (QBUILTINI(qb::spawn));
			// setorigin(self, at);
			QBUILTIN(qb::setorigin, G->self, at);
			// ThrowGib("progs/gib2.mdl", -10);
			qc::ThrowGib(QSTR(53703, "progs/gib2.mdl"), -10.0f);
			// ThrowHead("progs/h_ogre.mdl", -10); // (the spawned thing itself made a head)
			qc::ThrowHead(QSTR(53709, "progs/h_ogre.mdl"), -10.0f);
			// vr_sgib_test_g = self;
			G->vr_sgib_test_g = G->self;
			// self = oself;
			G->self = Ent (oself);
			// else if(xCase == 8)
		}
		else if (xCase == 8.0f)
		{
			// cvar_set("vr_smallgibs_max", "10");
			QBUILTIN(qb::cvar_set, QSTR(53139, "vr_smallgibs_max"), QSTR(58874, "10"));
			// vr_sgib_test_a = vr_sgib_serial + 1; // the first one's serial
			G->vr_sgib_test_a = G->vr_sgib_serial + 1.0f;
			// makevectors('0 1 0' * self.v_viewangle_y);
			QBUILTIN(qb::makevectors, glm::vec3(0.0f, 1.0f, 0.0f) * E(G->self)->v_viewangle.y);
			// for(float k = 0; k < 15; k++)
			k = 0.0f;
			for (;;)
			{
				frame.loop (2);
				if (!(k < 15.0f)) break;
				// VR_SmallGib_Spawn(self.origin + v_forward * 64 + v_right * (k * 4 - 28) + '0 0 8', '0 0 0', world);
				v0 = E(G->self)->origin + (G->v_forward * 64.0f);
				qc::VR_SmallGib_Spawn((v0 + (G->v_right * ((k * 4.0f) - 28.0f))) + glm::vec3(0.0f, 0.0f, 8.0f), glm::vec3(0.0f, 0.0f, 0.0f), G->world.ofs ());
				// }
				k = k + 1.0f;
			}
			// float lowest = 0;
			lowest = 0.0f;
			// float firstFive = 0;
			firstFive = 0.0f;
			// for(float s = 0; s < 256; s++)
			s = 0.0f;
			for (;;)
			{
				frame.loop (2);
				if (!(s < 256.0f)) break;
				// if(VR_SmallGib_SlotLive(s))
				t0 = qc::VR_SmallGib_SlotLive(s) != 0.0f;
				if (QI(t0))
				{
					// if(!lowest || vr_sgib_ringid[s] < lowest)
					t0 = !lowest;
					if (!QI(t0))
					{
						t4 = (qc::ArrayGet_vr_sgib_ringid(s), F(OFS_RETURN)) < lowest;
					}
					if (t0 || t4)
					{
						// lowest = vr_sgib_ringid[s];
						lowest = (qc::ArrayGet_vr_sgib_ringid(s), F(OFS_RETURN));
					}
					// if(vr_sgib_ringid[s] < vr_sgib_test_a + 5)
					qc::ArrayGet_vr_sgib_ringid(s);
					if (F(OFS_RETURN) < (G->vr_sgib_test_a + 5.0f))
					{
						// firstFive++;
						firstFive = firstFive + 1.0f;
					}
					// }
				}
				s = s + 1.0f;
			}
			// VR_SmallGib_Count(), lowest, vr_sgib_test_a, firstFive));
			F(OFS_RETURN) = qc::VR_SmallGib_Count();
			QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(58875, "sgibtest: cap: made 15 at most 10: %d lie about, the oldest ..."), F(OFS_RETURN), lowest, G->vr_sgib_test_a, firstFive));
			// cvar_set("vr_smallgibs_max", "40");
			QBUILTIN(qb::cvar_set, QSTR(53139, "vr_smallgibs_max"), QSTR(58876, "40"));
			// vr_sgib_test = 0;
			G->vr_sgib_test = 0.0f;
			// else if(xCase == 9)
		}
		else if (xCase == 9.0f)
		{
			// cvar_set("vr_smallgibs_time", "1");
			QBUILTIN(qb::cvar_set, QSTR(53186, "vr_smallgibs_time"), QSTR(54853, "1"));
			// entity g = VR_SmallGib_Spawn(VRGetHandPos(cVR_OffHand), '0 0 0', world);
			g_ = qc::VR_SmallGib_Spawn((E(G->self)->handpos * 0.0f) + (E(G->self)->offhandpos * 1.0f), glm::vec3(0.0f, 0.0f, 0.0f), G->world.ofs ());
			// vr_sgib_test_g = g;
			G->vr_sgib_test_g = Ent (g_);
			// vr_sgib_test_id = g.vr_sgib_id;
			G->vr_sgib_test_id = E(g_)->vr_sgib_id;
			// if(g != world && VRIsHandEmpty(self, cVR_OffHand))
			t0 = g_ != G->world.ofs ();
			if (QI(t0))
			{
				F(OFS_RETURN) = qc::VRIsHandEmpty(G->self.ofs (), G->cVR_OffHand);
			}
			if (t0 && F(OFS_RETURN))
			{
				// VR_Carry_Start(self, cVR_OffHand, g);
				qc::VR_Carry_Start(G->self.ofs (), G->cVR_OffHand, g_);
			}
			// bprint(sprintf("sgibtest: held: #%d in the off hand %d\n", g.vr_sgib_id, g.carry_player == self));
			QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(58877, "sgibtest: held: #%d in the off hand %d\n"), E(g_)->vr_sgib_id, float(E(g_)->carry_player == G->self)));
			// else if(xCase == 12)
		}
		else if (xCase == 12.0f)
		{
			// float bestFrac = 2;
			bestFrac = 2.0f;
			// vector wallDir = '0 0 0';
			wallDir = glm::vec3(0.0f, 0.0f, 0.0f);
			// vector eye = self.origin + '0 0 16';
			eye = E(G->self)->origin + glm::vec3(0.0f, 0.0f, 16.0f);
			// for(float yaw = 0; yaw < 360; yaw = yaw + 90)
			yaw = 0.0f;
			for (;;)
			{
				frame.loop (2);
				if (!(yaw < 360.0f)) break;
				// makevectors('0 1 0' * yaw);
				QBUILTIN(qb::makevectors, glm::vec3(0.0f, 1.0f, 0.0f) * yaw);
				// traceline(eye, eye + v_forward * 400, TRUE, self);
				QBUILTIN(qb::traceline, eye, eye + (G->v_forward * 400.0f), G->TRUE_, G->self);
				// if(trace_fraction < bestFrac && !trace_startsolid)
				if ((G->trace_fraction < bestFrac) && (!G->trace_startsolid))
				{
					// bestFrac = trace_fraction;
					bestFrac = G->trace_fraction;
					// wallDir = v_forward;
					wallDir = G->v_forward;
				}
				// }
				yaw = yaw + 90.0f;
			}
			// if(bestFrac >= 1)
			if (bestFrac >= 1.0f)
			{
				// bprint("sgibtest: no wall within 400 units\n");
				QBUILTIN(qb::bprint, QSTR(58878, "sgibtest: no wall within 400 units\n"));
				// vr_sgib_test = 0;
				G->vr_sgib_test = 0.0f;
				// return;
				return;
			}
			// cvar_set("vr_gore_stick_thrown", "1");
			QBUILTIN(qb::cvar_set, QSTR(52352, "vr_gore_stick_thrown"), QSTR(54853, "1"));
			// vector wall = eye + wallDir * (400 * bestFrac);
			wall = eye + (wallDir * (400.0f * bestFrac));
			// makevectors(vectoangles(wallDir));
			QBUILTIN(qb::makevectors, QBUILTINV(qb::vectoangles, wallDir));
			// for(float w = 0; w < 3; w++)
			w = 0.0f;
			for (;;)
			{
				frame.loop (2);
				if (!(w < 3.0f)) break;
				// vector from = wall - wallDir * 48 + v_right * (w * 24 - 24);
				from_77550 = (wall - (wallDir * 48.0f)) + (G->v_right * ((w * 24.0f) - 24.0f));
				// if(w == 1)
				if (w == 1.0f)
				{
					// cvar_set("vr_smallgibs_grace", "0");
					QBUILTIN(qb::cvar_set, QSTR(53137, "vr_smallgibs_grace"), QSTR(53525, "0"));
					// tg = VR_SmallGib_Spawn(from, wallDir * 220, world);
					tg = qc::VR_SmallGib_Spawn(from_77550, wallDir * 220.0f, G->world.ofs ());
					// cvar_set("vr_smallgibs_grace", "0.15");
					QBUILTIN(qb::cvar_set, QSTR(53137, "vr_smallgibs_grace"), QSTR(58879, "0.15"));
					// else
					// tg = spawn();
				}
				else
				{
					tg = QBUILTINI(qb::spawn);
					// setmodel(tg, "progs/gib1.mdl");
					QBUILTIN(qb::setmodel, tg, QSTR(53702, "progs/gib1.mdl"));
					// setorigin(tg, from);
					QBUILTIN(qb::setorigin, tg, from_77550);
					// tg.think = SUB_Remove;
					Ent (tg).set (&qfields::think, G->SUB_Remove);
					// tg.nextthink = time + 30;
					Ent (tg).set (&qfields::nextthink, G->time + 30.0f);
					// VR_MakeGibGrabbable(tg);
					qc::VR_MakeGibGrabbable(tg);
					// VR_Gib_MakeDestroyable(tg, 1);
					qc::VR_Gib_MakeDestroyable(tg, 1.0f);
					// tg.vr_gib_armtime = time;
					Ent (tg).set (&qfields::vr_gib_armtime, G->time);
					// tg.vr_rigid = 1;
					Ent (tg).set (&qfields::vr_rigid, 1.0f);
					// tg.velocity = wallDir * (w == 0 ? 220 : 400);
					if (w == 0.0f)
					{
						ternary_77554 = 220.0f;
					}
					else
					{
						ternary_77554 = 400.0f;
					}
					Ent (tg).set (&qfields::velocity, wallDir * ternary_77554);
					// tg.movetype = MOVETYPE_TOSS;
				}
				Ent (tg).set (&qfields::movetype, G->QVR_HS_RIGHT_HIP_HOLSTER_);
				// VR_Gib_Released(tg, vlen(tg.velocity), cVR_MainHand);
				F(OFS_RETURN) = qbi::vlen(E(tg)->velocity);
				qc::VR_Gib_Released(tg, F(OFS_RETURN), G->TRUE_);
				// if(w == 0) { vr_sgib_test_g = tg; }
				if (w == 0.0f)
				{
					G->vr_sgib_test_g = Ent (tg);
					// else if(w == 1) { vr_sgib_test_m = tg; }
				}
				else if (w == 1.0f)
				{
					G->vr_sgib_test_m = Ent (tg);
					// else { vr_sgib_test_e = tg; }
				}
				else
				{
					G->vr_sgib_test_e = Ent (tg);
					// }
				}
				w = w + 1.0f;
			}
			// vr_sgib_test_t = time;
			G->vr_sgib_test_t = G->time;
			// else if(xCase == 11)
		}
		else if (xCase == 11.0f)
		{
			// float cnt = 0, rigid = 0, asleep = 0, stuck = 0, held = 0, brains = 0;
			cnt = 0.0f;
			rigid = 0.0f;
			asleep = 0.0f;
			stuck = 0.0f;
			held = 0.0f;
			brains = 0.0f;
			// float sz = 0, szMin = 1000, szMax = 0, last = 0;
			sz = 0.0f;
			szMin = 1000.0f;
			szMax = 0.0f;
			last = 0.0f;
			// for(float r = 0; r < 256; r++)
			r = 0.0f;
			for (;;)
			{
				frame.loop (2);
				if (!(r < 256.0f)) break;
				// if(VR_SmallGib_SlotLive(r))
				t0 = qc::VR_SmallGib_SlotLive(r) != 0.0f;
				if (QI(t0))
				{
					// entity q = vr_sgib_ring[r];
					q = (qc::ArrayGet_vr_sgib_ring(r), I(OFS_RETURN));
					// vector qd = q.absmax - q.absmin;
					qd = E(q)->absmax - E(q)->absmin;
					// float qs = max(qd_x, max(qd_y, qd_z));
					qs = qbi::max_(qd.x, qbi::max_(qd.y, qd.z));
					// cnt++;
					cnt = cnt + 1.0f;
					// last = r;
					last = r;
					// sz = sz + qs;
					sz = sz + qs;
					// szMin = min(szMin, qs);
					szMin = qbi::min_(szMin, qs);
					// szMax = max(szMax, qs);
					szMax = qbi::max_(szMax, qs);
					// rigid = rigid + (q.vr_rigid != 0);
					rigid = rigid + (E(q)->vr_rigid != 0.0f);
					// asleep = asleep + ((q.flags & FL_ONGROUND) != 0);
					asleep = asleep + ((float)((int)E(q)->flags & (int)G->FL_ONGROUND_) != 0.0f);
					// stuck = stuck + (q.vr_gib_stuck != 0);
					stuck = stuck + (E(q)->vr_gib_stuck != 0.0f);
					// held = held + (q.carry_player != world);
					held = held + (E(q)->carry_player != G->world);
					// brains = brains + (q.vr_sgib_brain != 0);
					brains = brains + (E(q)->vr_sgib_brain != 0.0f);
				}
				// }
				r = r + 1.0f;
			}
			// cnt, vr_sgib_made, szMin, szMax, sz / max(1, cnt), VR_SmallGib_RockSize()));
			t0 = sz / qbi::max_(1.0f, cnt);
			F(OFS_RETURN) = qc::VR_SmallGib_RockSize();
			QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(58880, "sgibtest: %d small gibs (%d made): size %.1f..%.1f (mean %.1..."), cnt, G->vr_sgib_made, szMin, szMax, t0, F(OFS_RETURN)));
			// bprint(sprintf("sgibtest: %d of them brain chunks (%d made)\n", brains, vr_sgib_brains_made));
			QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(58881, "sgibtest: %d of them brain chunks (%d made)\n"), brains, G->vr_sgib_brains_made));
			// cnt > 0 ? propvalue(vr_sgib_ring[last], "mass") : 0));
			if (cnt > 0.0f)
			{
				t0 = QBUILTINF(qb::propvalue, (qc::ArrayGet_vr_sgib_ring(last), F(OFS_RETURN)), QSTR(54238, "mass"));
				ternary_77571 = t0;
			}
			else
			{
				ternary_77571 = 0.0f;
			}
			QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(58882, "sgibtest: %d rigid, %d asleep, %d stuck, %d held; mass %.2f ..."), rigid, asleep, stuck, held, ternary_77571));
			// vr_sgib_test = 0;
			G->vr_sgib_test = 0.0f;
			// else if(xCase == 21)
		}
		else if (xCase == 21.0f)
		{
			// makevectors('0 1 0' * self.v_viewangle_y);
			QBUILTIN(qb::makevectors, glm::vec3(0.0f, 1.0f, 0.0f) * E(G->self)->v_viewangle.y);
			// float b0 = vr_sgib_brains_made;
			b0 = G->vr_sgib_brains_made;
			// float bd = cvar_hget(cvarh_vr_smallgibs_test_dist);
			bd = qbi::cvar_hget(G->cvarh_vr_smallgibs_test_dist);
			// bd = bd > 0 ? bd : 40;
			if (bd > 0.0f)
			{
				ternary_77574 = bd;
			}
			else
			{
				ternary_77574 = 40.0f;
			}
			bd = ternary_77574;
			// VR_SmallGib_BurstOf(self.origin + v_forward * bd + '0 0 6', '0 0 0', floor(max(0, cvar_hget(cvarh_vr_smallgibs_brains_pop)) + 0.5), TRUE, world);
			v3 = (E(G->self)->origin + (G->v_forward * bd)) + glm::vec3(0.0f, 0.0f, 6.0f);
			F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_smallgibs_brains_pop);
			F(OFS_RETURN) = qbi::floor(qbi::max_(0.0f, F(OFS_RETURN)) + 0.5f);
			qc::VR_SmallGib_BurstOf(v3, glm::vec3(0.0f, 0.0f, 0.0f), F(OFS_RETURN), G->TRUE_, G->world.ofs ());
			// bprint(sprintf("sgibtest: brain chunks ahead: %d (Head Pop %.0f)\n", vr_sgib_brains_made - b0,
			t0 = G->vr_sgib_brains_made - b0;
			// cvar_hget(cvarh_vr_smallgibs_brains_pop)));
			F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_smallgibs_brains_pop);
			QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(58883, "sgibtest: brain chunks ahead: %d (Head Pop %.0f)\n"), t0, F(OFS_RETURN)));
			// vr_sgib_test = 0;
			G->vr_sgib_test = 0.0f;
			// else if(xCase == 13)
		}
		else if (xCase == 13.0f)
		{
			// vr_sgib_test_a = 0;
			G->vr_sgib_test_a = 0.0f;
			// if(cvar_hget(cvarh_vr_smallgibs_max) < 128)
			t0 = qbi::cvar_hget(G->cvarh_vr_smallgibs_max) < 128.0f;
			if (QI(t0))
			{
				// cvar_set("vr_smallgibs_max", "128"); // (each step's lie about together)
				QBUILTIN(qb::cvar_set, QSTR(53139, "vr_smallgibs_max"), QSTR(56062, "128"));
			}
			// if(cvar_hget(cvarh_vr_smallgibs_test_hand))
			t0 = qbi::cvar_hget(G->cvarh_vr_smallgibs_test_hand) != 0.0f;
			if (QI(t0))
			{
				// localcmd(sprintf("vr_mock_hand_to main %v\n", (m.absmin + m.absmax) * 0.5));
				QBUILTIN(qb::localcmd, QBUILTINF(qb::sprintf, QSTR(58884, "vr_mock_hand_to main %v\n"), (E(m)->absmin + E(m)->absmax) * 0.5f));
				// vr_sgib_test_t = time + 0.5;
				G->vr_sgib_test_t = G->time + 0.5f;
			}
			// else if(xCase == 10)
		}
		else if (xCase == 10.0f)
		{
			// m.think = SUB_Null; // (still: its AI stopped)
			Ent (m).set (&qfields::think, G->SUB_Null);
			// m.nextthink = -1;
			Ent (m).set (&qfields::nextthink, -1.0f);
			// m.velocity = '0 0 0';
			Ent (m).set (&qfields::velocity, glm::vec3(0.0f, 0.0f, 0.0f));
			// else if(xCase == 22)
		}
		else if (xCase == 22.0f)
		{
			// vr_gst_n = max(1, n);
			G->vr_gst_n = qbi::max_(1.0f, n);
			// vr_gst_k = 0;
			G->vr_gst_k = 0.0f;
			// for(float gc = 0; gc < 54; gc++)
			gc = 0.0f;
			for (;;)
			{
				frame.loop (2);
				if (!(gc < 54.0f)) break;
				// vr_gst_stuck[gc] = 0;
				qc::ArraySet_vr_gst_stuck(gc, 0.0f);
				// vr_gst_burst[gc] = 0;
				qc::ArraySet_vr_gst_burst(gc, 0.0f);
				// vr_gst_speed[gc] = 0;
				qc::ArraySet_vr_gst_speed(gc, 0.0f);
				// }
				gc = gc + 1.0f;
			}
			// VR_SmallGib_StickRound(0);
			qc::VR_SmallGib_StickRound(0.0f);
			// vr_sgib_test_t = time;
			G->vr_sgib_test_t = G->time;
			// else if(xCase == 25)
		}
		else if (xCase == 25.0f)
		{
			// VR_SmallGib_TestImpact();
			qc::VR_SmallGib_TestImpact();
			// vr_sgib_test = 0;
			G->vr_sgib_test = 0.0f;
			// else if(xCase == 26)
		}
		else if (xCase == 26.0f)
		{
			// vector feet = self.origin + '0 0 1' * self.mins_z + '0 0 4';
			feet_77576 = (E(G->self)->origin + (glm::vec3(0.0f, 0.0f, 1.0f) * E(G->self)->mins.z)) + glm::vec3(0.0f, 0.0f, 4.0f);
			// for(float uf = 0; uf < 5; uf++)
			uf = 0.0f;
			for (;;)
			{
				frame.loop (2);
				if (!(uf < 5.0f)) break;
				// vector ufd = '1 0 0' * cos(uf * 72) + '0 1 0' * sin(uf * 72);
				v3 = glm::vec3(1.0f, 0.0f, 0.0f) * qbi::cos(uf * 72.0f);
				v4 = glm::vec3(0.0f, 1.0f, 0.0f) * qbi::sin(uf * 72.0f);
				ufd = v3 + v4;
				// VR_SmallGib_SpawnAs(feet + ufd * 6, '0 0 0', world, uf >= 3);
				qc::VR_SmallGib_SpawnAs(feet_77576 + (ufd * 6.0f), glm::vec3(0.0f, 0.0f, 0.0f), G->world.ofs (), float(uf >= 3.0f));
				// }
				uf = uf + 1.0f;
			}
			// vr_sgib_test_step = 0;
			G->vr_sgib_test_step = 0.0f;
			// vr_sgib_test_t = time;
			G->vr_sgib_test_t = G->time;
		}
		// if(xCase == 14)
	}
	if (xCase == 14.0f)
	{
		// float crowd = cvar_hget(cvarh_vr_smallgibs_test_crowd);
		crowd = qbi::cvar_hget(G->cvarh_vr_smallgibs_test_crowd);
		// crowd = crowd > 0 ? crowd : 24;
		if (crowd > 0.0f)
		{
			ternary_77584 = crowd;
		}
		else
		{
			ternary_77584 = 24.0f;
		}
		crowd = ternary_77584;
		// entity p = self;
		p = G->self.ofs ();
		// makevectors('0 1 0' * p.v_viewangle_y);
		QBUILTIN(qb::makevectors, glm::vec3(0.0f, 1.0f, 0.0f) * E(p)->v_viewangle.y);
		// vector c = p.origin + v_forward * 160;
		c = E(p)->origin + (G->v_forward * 160.0f);
		// vr_sgib_test_e = spawn();
		G->vr_sgib_test_e = Ent (QBUILTINI(qb::spawn));
		// setorigin(vr_sgib_test_e, c);
		QBUILTIN(qb::setorigin, G->vr_sgib_test_e, c);
		// vr_sgib_test_a = vr_sgib_made;
		G->vr_sgib_test_a = G->vr_sgib_made;
		// for(float i = 0; i < crowd * 1.5; i++)
		i = 0.0f;
		for (;;)
		{
			frame.loop (3);
			if (!(i < (crowd * 1.5f))) break;
			// float ring = floor(i / 12);
			ring = qbi::floor(i / 12.0f);
			// float ang = (i - ring * 12) * 30 + ring * 15;
			ang = ((i - (ring * 12.0f)) * 30.0f) + (ring * 15.0f);
			// makevectors('0 1 0' * ang);
			QBUILTIN(qb::makevectors, glm::vec3(0.0f, 1.0f, 0.0f) * ang);
			// vector at = c + v_forward * (40 + ring * 36);
			at_77592 = c + (G->v_forward * (40.0f + (ring * 36.0f)));
			// if(i - floor(i / 3) * 3 == 2)
			t0 = qbi::floor(i / 3.0f) * 3.0f;
			if ((i - t0) == 2.0f)
			{
				// self = spawn();
				G->self = Ent (QBUILTINI(qb::spawn));
				// setorigin(self, at - '16 16 0'); // (a box's origin is its corner)
				QBUILTIN(qb::setorigin, G->self, at_77592 - glm::vec3(16.0f, 16.0f, 0.0f));
				// misc_explobox();
				qc::misc_explobox();
				// else
				// entity made = VR_Test_Spawn(p, 0, at, -1);
			}
			else
			{
				made = qc::VR_Test_Spawn(p, 0.0f, at_77592, -1.0f);
				// if(made)
				if (made)
				{
					// made.angles_y = ang + 180;
					QSETF(made, fld::angles_y, 276594, ang + 180.0f);
				}
				// self = p;
			}
			G->self = Ent (p);
			// }
			i = i + 1.0f;
		}
	}
	// if(xCase <= 5 || xCase == 23)
	if ((xCase <= 5.0f) || (xCase == 23.0f))
	{
		// vr_sgib_test = 0;
		G->vr_sgib_test = 0.0f;
	}
	// };
}

// vr_smallgibs_test.qc:1193
float VR_SmallGib_TraceAge (float n)
{
	const FnFrame frame (fnum::VR_SmallGib_TraceAge, 2);
	// if(n < 1) { return 0.05; }
	if (n < 1.0f)
	{
		return 0.0500000007f;
	}
	// if(n < 2) { return 0.1; }
	if (n < 2.0f)
	{
		return 0.100000001f;
	}
	// if(n < 3) { return 0.2; }
	if (n < 3.0f)
	{
		return 0.200000003f;
	}
	// if(n < 4) { return 0.3; }
	if (n < 4.0f)
	{
		return 0.300000012f;
	}
	// if(n < 5) { return 0.5; }
	if (n < 5.0f)
	{
		return 0.5f;
	}
	// if(n < 6) { return 1; }
	if (n < 6.0f)
	{
		return 1.0f;
	}
	// if(n < 7) { return 2.5; }
	if (n < 7.0f)
	{
		return 2.5f;
	}
	// return 0;
	return 0.0f;
}

// vr_smallgibs_test.qc:1207
void VR_SmallGib_TraceFrame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_SmallGib_TraceFrame, 2);
	float t2 = F(83987); // (read before written on a path: the VM's slot)
	float i, age, sp, at, t0;
	int g_;
	glm::vec3 d;
	// if(!cvar_hget(cvarh_vr_smallgibs_trace))
	t0 = qbi::cvar_hget(G->cvarh_vr_smallgibs_trace);
	if (!QI(t0))
	{
		// return;
		return;
	}
	// for(float i = 0; i < 256; i++)
	i = 0.0f;
	for (;;)
	{
		frame.loop (2);
		if (!(i < 256.0f)) break;
		// if(!VR_SmallGib_SlotLive(i))
		t0 = qc::VR_SmallGib_SlotLive(i);
		if (!QI(t0))
		{
			// continue;
			// entity g = vr_sgib_ring[i];
		}
		else
		{
			g_ = (qc::ArrayGet_vr_sgib_ring(i), I(OFS_RETURN));
			// if(g.vr_sgib_tdone)
			if (E(g_)->vr_sgib_tdone != 0.0f)
			{
				// continue;
				// float age = time - g.vr_sgib;
			}
			else
			{
				age = G->time - E(g_)->vr_sgib;
				// float sp = vlen(g.velocity);
				sp = qbi::vlen(E(g_)->velocity);
				// if(sp > g.vr_sgib_tpeak)
				if (sp > E(g_)->vr_sgib_tpeak)
				{
					// g.vr_sgib_tpeak = sp;
					Ent (g_).set (&qfields::vr_sgib_tpeak, sp);
					// g.vr_sgib_tpeakt = age;
					Ent (g_).set (&qfields::vr_sgib_tpeakt, age);
				}
				// if(age > 0 && sp > g.vr_sgib_tlast + 25)
				t0 = age > 0.0f;
				if (QI(t0))
				{
					t2 = sp > (E(g_)->vr_sgib_tlast + 25.0f);
				}
				if (t0 && t2)
				{
					// g.vr_sgib_tlast, sp, g.velocity, g.vr_rigid, g.carry_player != world));
					QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(58885, "sgibtrace: #%g %.3f s: speed jump %.0f to %.0f u/s (%v), rig..."), E(g_)->vr_sgib_id, age, E(g_)->vr_sgib_tlast, sp, E(g_)->velocity, E(g_)->vr_rigid, float(E(g_)->carry_player != G->world)));
				}
				// g.vr_sgib_tlast = sp;
				Ent (g_).set (&qfields::vr_sgib_tlast, sp);
				// float at = VR_SmallGib_TraceAge(g.vr_sgib_tstep);
				at = qc::VR_SmallGib_TraceAge(E(g_)->vr_sgib_tstep);
				// if(at > 0 && age >= at)
				t2 = age >= at;
				if ((at > 0.0f) && t2)
				{
					// g.vr_sgib_tstep = g.vr_sgib_tstep + 1;
					t2 = QF(QCPP_ADDRESS(g_, fld::vr_sgib_tstep, 276690));
					QCPP_STOREP(QI(t2), QI(E(g_)->vr_sgib_tstep + 1.0f));
					// vector d = g.origin - g.vr_sgib_org;
					d = E(g_)->origin - E(g_)->vr_sgib_org;
					// if(at >= 2.5)
					if (at >= 2.5f)
					{
						// g.vr_sgib_tdone = TRUE;
						Ent (g_).set (&qfields::vr_sgib_tdone, G->TRUE_);
						// g.vr_sgib_id, vlen(d), vlen(d - '0 0 1' * d_z), g.vr_sgib_tpeak, g.vr_sgib_tpeakt, g.vr_sgib_sit));
						t0 = qbi::vlen(d);
						F(OFS_RETURN) = qbi::vlen(d - (glm::vec3(0.0f, 0.0f, 1.0f) * d.z));
						QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(58886, "sgibtrace: #%g done: lay %.1f units from where made (%.1f ac..."), E(g_)->vr_sgib_id, t0, F(OFS_RETURN), E(g_)->vr_sgib_tpeak, E(g_)->vr_sgib_tpeakt, E(g_)->vr_sgib_sit));
						// else
						// vlen(d), g.vr_rigid));
					}
					else
					{
						F(OFS_RETURN) = qbi::vlen(d);
						QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(58887, "sgibtrace: #%g %.2f s: %.0f u/s, %.1f units from where made,..."), E(g_)->vr_sgib_id, age, sp, F(OFS_RETURN), E(g_)->vr_rigid));
						// }
					}
				}
			}
		}
		i = i + 1.0f;
	}
	// };
}

// vr_smallgibs_test.qc:1259
float VR_SmallGib_TestUnderfoot ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_SmallGib_TestUnderfoot, 8);
	const Ent self = game::self ();
	float n, t0, t4;
	int g_;
	glm::vec3 feet, d;
	// vector feet = self.origin + '0 0 1' * self.mins_z;
	feet = self->origin + (glm::vec3(0.0f, 0.0f, 1.0f) * self->mins.z);
	// float n = 0;
	n = 0.0f;
	// for(entity g = findradius(feet, 40); g; g = g.chain)
	g_ = QBUILTINI(qb::findradius, feet, 40.0f);
	for (;;)
	{
		frame.loop (1);
		if (!g_) break;
		// vector d = (g.absmin + g.absmax) * 0.5 - feet;
		d = ((E(g_)->absmin + E(g_)->absmax) * 0.5f) - feet;
		// if(g.vr_sgib && g.vr_sgib_id && fabs(d_z) < 12 && vlen('1 0 0' * d_x + '0 1 0' * d_y) < 20)
		t0 = E(g_)->vr_sgib;
		t4 = E(g_)->vr_sgib_id;
		t0 = t0 && t4;
		if (QI(t0))
		{
			t4 = qbi::fabs(d.z) < 12.0f;
		}
		t0 = t0 && t4;
		if (QI(t0))
		{
			t4 = qbi::vlen((glm::vec3(1.0f, 0.0f, 0.0f) * d.x) + (glm::vec3(0.0f, 1.0f, 0.0f) * d.y)) < 20.0f;
		}
		if (t0 && t4)
		{
			// n++;
			n = n + 1.0f;
		}
		// }
		g_ = E(g_)->chain.ofs ();
	}
	// return n;
	return n;
}

// vr_smallgibs_test.qc:1274
void VR_SmallGib_TestFrame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_SmallGib_TestFrame, 1);
	float t1 = F(77562); // (read before written on a path: the VM's slot)
	float ask, t, k, ow, ternary, ternary_77512, ternary_77513, oldWeapon, blasts, i, ternary_77523, standing, boxes, burst, live, ternary_77537, t0, t2, t3;
	int p, oself, m, g_, inf, e, e_77527, tg, ternary_77538, ternary_77539, g1, g2, g3, pg, ternary_77559, ternary_77560;
	glm::vec3 hm, mid, c, at, eye, pv, mid2, out, o, way, v0;
	// VR_SmallGib_TraceFrame();
	qc::VR_SmallGib_TraceFrame();
	// float ask = cvar_hget(cvarh_vr_smallgibs_test);
	ask = qbi::cvar_hget(G->cvarh_vr_smallgibs_test);
	// entity p = VR_Player();
	p = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53483, "player"));
	// if(p == world)
	if (p == G->world.ofs ())
	{
		// return;
		return;
	}
	// entity oself = self;
	oself = G->self.ofs ();
	// self = p;
	G->self = Ent (p);
	// if(ask)
	if (ask != 0.0f)
	{
		// cvar_set("vr_smallgibs_test", "0");
		QBUILTIN(qb::cvar_set, QSTR(53178, "vr_smallgibs_test"), QSTR(53525, "0"));
		// VR_SmallGib_TestStart(ask);
		qc::VR_SmallGib_TestStart(ask);
		// else if(vr_sgib_test)
	}
	else if (G->vr_sgib_test != 0.0f)
	{
		// float t = time - vr_sgib_test_t;
		t = G->time - G->vr_sgib_test_t;
		// entity m = vr_sgib_test_m;
		m = G->vr_sgib_test_m.ofs ();
		// entity g = vr_sgib_test_g;
		g_ = G->vr_sgib_test_g.ofs ();
		// if(vr_sgib_test == 26)
		if (G->vr_sgib_test == 26.0f)
		{
			// if(vr_sgib_test_step == 0 && t >= 1)
			if ((G->vr_sgib_test_step == 0.0f) && (t >= 1.0f))
			{
				// vr_sgib_test_a = VR_SmallGib_TestUnderfoot();
				G->vr_sgib_test_a = qc::VR_SmallGib_TestUnderfoot();
				// setorigin(self, self.origin + '0 0 8');
				QBUILTIN(qb::setorigin, G->self, E(G->self)->origin + glm::vec3(0.0f, 0.0f, 8.0f));
				// self.flags = self.flags - (self.flags & FL_ONGROUND);
				t0 = E(G->self)->flags - (float)((int)E(G->self)->flags & (int)G->FL_ONGROUND_);
				game::self ().set (&qfields::flags, t0);
				// vr_sgib_test_step = 1;
				G->vr_sgib_test_step = 1.0f;
				// else if(vr_sgib_test_step == 1 && t >= 2)
			}
			else if ((G->vr_sgib_test_step == 1.0f) && (t >= 2.0f))
			{
				// vr_sgib_test_b = VR_SmallGib_TestUnderfoot();
				G->vr_sgib_test_b = qc::VR_SmallGib_TestUnderfoot();
				// setorigin(self, self.origin + '0 0 64');
				QBUILTIN(qb::setorigin, G->self, E(G->self)->origin + glm::vec3(0.0f, 0.0f, 64.0f));
				// self.flags = self.flags - (self.flags & FL_ONGROUND);
				t0 = E(G->self)->flags - (float)((int)E(G->self)->flags & (int)G->FL_ONGROUND_);
				game::self ().set (&qfields::flags, t0);
				// vr_sgib_test_step = 2;
				G->vr_sgib_test_step = 2.0f;
				// else if(vr_sgib_test_step == 2 && t >= 3.5)
			}
			else if ((G->vr_sgib_test_step == 2.0f) && (t >= 3.5f))
			{
				// "(Pop Underfoot %g, from %g u/s)\n", vr_sgib_test_a, vr_sgib_test_b, VR_SmallGib_TestUnderfoot(),
				F(OFS_RETURN) = qc::VR_SmallGib_TestUnderfoot();
				// cvar_hget(cvarh_vr_smallgibs_stomp), cvar_hget(cvarh_vr_smallgibs_stomp_speed)));
				t0 = F(OFS_RETURN);
				t1 = qbi::cvar_hget(G->cvarh_vr_smallgibs_stomp);
				F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_smallgibs_stomp_speed);
				QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(58888, "sgibtest: underfoot: %d lying under you, after an 8-unit dro..."), G->vr_sgib_test_a, G->vr_sgib_test_b, t0, t1, F(OFS_RETURN)));
				// vr_sgib_test = 0;
				G->vr_sgib_test = 0.0f;
			}
			// else if(vr_sgib_test == 24)
		}
		else if (G->vr_sgib_test == 24.0f)
		{
			// float k = vr_sgib_test_b - floor(vr_sgib_test_b / 5) * 5;
			t0 = qbi::floor(G->vr_sgib_test_b / 5.0f) * 5.0f;
			k = G->vr_sgib_test_b - t0;
			// if(m != world && vr_sgib_test_b < vr_sgib_test_a * 5)
			t0 = m != G->world.ofs ();
			if (QI(t0))
			{
				t1 = G->vr_sgib_test_b < (G->vr_sgib_test_a * 5.0f);
			}
			if (t0 && t1)
			{
				// float ow = self.weapon;
				ow = E(G->self)->weapon;
				// vector hm = (m.absmin + m.absmax) * 0.5;
				hm = (E(m)->absmin + E(m)->absmax) * 0.5f;
				// entity inf = self;
				inf = G->self.ofs ();
				// if(k == 4)
				if (k == 4.0f)
				{
					// inf = spawn();
					inf = QBUILTINI(qb::spawn);
					// inf.classname = "thrown_weapon";
					Ent (inf).set (&qfields::classname, game::Str (QSTR(53762, "thrown_weapon")));
					// inf.weapon = WID_AXE;
					Ent (inf).set (&qfields::weapon, 2.0f);
					// setorigin(inf, hm + normalize(self.origin - hm) * 16);
					v0 = qbi::normalize(E(G->self)->origin - hm) * 16.0f;
					QBUILTIN(qb::setorigin, inf, hm + v0);
					// inf.velocity = normalize(hm - self.origin) * 600;
					v0 = qbi::normalize(hm - E(G->self)->origin) * 600.0f;
					Ent (inf).set (&qfields::velocity, v0);
					// VR_Hit_Begin(QVR_HITKIND_NONE, -1, hm, normalize(hm - self.origin));
					QSETV(OFS_RETURN, qbi::normalize(hm - E(G->self)->origin));
					qc::VR_Hit_Begin(G->cVR_OffHand, -1.0f, hm, QV(OFS_RETURN));
					// else
					// self.weapon = k == 0 ? WID_SWORD : (k == 1 ? WID_AXE : (k == 2 ? WID_CROWBAR : WID_FIST));
				}
				else
				{
					if (k == 0.0f)
					{
						ternary = 13.0f;
					}
					else
					{
						if (k == 1.0f)
						{
							ternary_77512 = 2.0f;
						}
						else
						{
							if (k == 2.0f)
							{
								ternary_77513 = 17.0f;
							}
							else
							{
								ternary_77513 = 0.0f;
							}
							ternary_77512 = ternary_77513;
						}
						ternary = ternary_77512;
					}
					game::self ().set (&qfields::weapon, ternary);
					// VR_Hit_Begin(QVR_HITKIND_MELEE, cVR_MainHand, hm, normalize(hm - self.origin));
					QSETV(OFS_RETURN, qbi::normalize(hm - E(G->self)->origin));
					qc::VR_Hit_Begin(G->TRUE_, G->TRUE_, hm, QV(OFS_RETURN));
					// T_Damage(m, inf, self, 20);
				}
				qc::T_Damage(m, inf, G->self.ofs (), 20.0f);
				// VR_Hit_End();
				qc::VR_Hit_End();
				// self.weapon = ow;
				game::self ().set (&qfields::weapon, ow);
				// if(inf != self)
				if (inf != G->self.ofs ())
				{
					// remove(inf);
					QBUILTIN(qb::remove, inf);
				}
				// if(m.vr_corpse == 2)
				if (E(m)->vr_corpse == 2.0f)
				{
					// m.vr_corpse_hp = max(m.vr_corpse_hp, 1000);
					F(OFS_RETURN) = qbi::max_(E(m)->vr_corpse_hp, 1000.0f);
					Ent (m).set (&qfields::vr_corpse_hp, F(OFS_RETURN));
					// else
					// m.health = max(m.health, 1000);
				}
				else
				{
					F(OFS_RETURN) = qbi::max_(E(m)->health, 1000.0f);
					Ent (m).set (&qfields::health, F(OFS_RETURN));
					// vr_sgib_test_b++;
				}
				G->vr_sgib_test_b = G->vr_sgib_test_b + 1.0f;
				// else
				// vr_sgib_test_b));
			}
			else
			{
				QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(58889, "sgibtest: melee streams: %d blows struck (sword, axe, crowba..."), G->vr_sgib_test_b));
				// localcmd("vr_gore_streams_info\n");
				QBUILTIN(qb::localcmd, QSTR(58890, "vr_gore_streams_info\n"));
				// vr_sgib_test = 0;
				G->vr_sgib_test = 0.0f;
				// else if(vr_sgib_test == 6)
			}
		}
		else if (G->vr_sgib_test == 6.0f)
		{
			// if(t < 1)
			if (t < 1.0f)
			{
				// float oldWeapon = self.weapon;
				oldWeapon = E(G->self)->weapon;
				// self.weapon = WID_CHAINSAW;
				game::self ().set (&qfields::weapon, 14.0f);
				// vector mid = (m.absmin + m.absmax) * 0.5;
				mid = (E(m)->absmin + E(m)->absmax) * 0.5f;
				// VR_Hit_Begin(QVR_HITKIND_MELEE, cVR_MainHand, mid, normalize(mid - self.origin));
				QSETV(OFS_RETURN, qbi::normalize(mid - E(G->self)->origin));
				qc::VR_Hit_Begin(G->TRUE_, G->TRUE_, mid, QV(OFS_RETURN));
				// vr_dmg_dealonly = TRUE; // (a chainsaw's tick: VR_Chainsaw_Cut)
				G->vr_dmg_dealonly = G->TRUE_;
				// T_Damage(m, self, self, cvar_hget(cvarh_vr_chainsaw_damage) * frametime);
				F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_chainsaw_damage);
				qc::T_Damage(m, G->self.ofs (), G->self.ofs (), F(OFS_RETURN) * G->frametime);
				// VR_Hit_End();
				qc::VR_Hit_End();
				// self.weapon = oldWeapon;
				game::self ().set (&qfields::weapon, oldWeapon);
				// vr_sgib_test_b++;
				G->vr_sgib_test_b = G->vr_sgib_test_b + 1.0f;
				// else
				// m.classname, m.vr_corpse, vr_sgib_test_b, t, vr_sgib_made - vr_sgib_test_a,
			}
			else
			{
				t0 = G->vr_sgib_made - G->vr_sgib_test_a;
				// cvar_hget(cvarh_vr_smallgibs_saw_interval)));
				F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_smallgibs_saw_interval);
				QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(58891, "sgibtest: chainsaw on %s (corpse %d): %d ticks in %.2f s, %d..."), E(m)->classname.bits (), E(m)->vr_corpse, G->vr_sgib_test_b, t, t0, F(OFS_RETURN)));
				// VR_SmallGib_TestGorePrint("chainsaw");
				qc::VR_SmallGib_TestGorePrint(QSTR(55232, "chainsaw"));
				// vr_sgib_test = 0;
				G->vr_sgib_test = 0.0f;
				// else if(vr_sgib_test == 14)
			}
		}
		else if (G->vr_sgib_test == 14.0f)
		{
			// if(vr_sgib_test_step == 0 && t >= 1)
			if ((G->vr_sgib_test_step == 0.0f) && (t >= 1.0f))
			{
				// vector c = vr_sgib_test_e.origin;
				c = E(G->vr_sgib_test_e)->origin;
				// float blasts = max(1, cvar_hget(cvarh_vr_smallgibs_test_blasts));
				blasts = qbi::max_(1.0f, qbi::cvar_hget(G->cvarh_vr_smallgibs_test_blasts));
				// for(float i = 0; i < blasts; i++)
				i = 0.0f;
				for (;;)
				{
					frame.loop (2);
					if (!(i < blasts)) break;
					// makevectors('0 1 0' * (i * 360 / blasts));
					QBUILTIN(qb::makevectors, glm::vec3(0.0f, 1.0f, 0.0f) * ((i * 360.0f) / blasts));
					// setorigin(vr_sgib_test_e, c + v_forward * (i > 0 ? 64 : 0));
					if (i > 0.0f)
					{
						ternary_77523 = 64.0f;
					}
					else
					{
						ternary_77523 = 0.0f;
					}
					QBUILTIN(qb::setorigin, G->vr_sgib_test_e, c + (G->v_forward * ternary_77523));
					// T_RadiusDamage(vr_sgib_test_e, world, 250, world);
					qc::T_RadiusDamage(G->vr_sgib_test_e.ofs (), G->world.ofs (), 250.0f, G->world.ofs ());
					// WriteByte(MSG_BROADCAST, SVC_TEMPENTITY);
					qc::WriteByte(G->cVR_OffHand, G->SVC_TEMPENTITY_);
					// WriteByte(MSG_BROADCAST, TE_EXPLOSION);
					qc::WriteByte(G->cVR_OffHand, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
					// WriteVec3(MSG_BROADCAST, vr_sgib_test_e.origin);
					QBUILTIN(qb::WriteVec3, G->cVR_OffHand, E(G->vr_sgib_test_e)->origin);
					// }
					i = i + 1.0f;
				}
				// setorigin(vr_sgib_test_e, c);
				QBUILTIN(qb::setorigin, G->vr_sgib_test_e, c);
				// vr_sgib_test_step = 1;
				G->vr_sgib_test_step = 1.0f;
				// else if(vr_sgib_test_step == 1 && t >= 4)
			}
			else
			{
				t1 = t >= 4.0f;
				if ((G->vr_sgib_test_step == 1.0f) && t1)
				{
					// float standing = 0;
					standing = 0.0f;
					// float boxes = 0;
					boxes = 0.0f;
					// for(entity e = nextent(world); e; e = nextent(e))
					e = QBUILTINI(qb::nextent, G->world);
					for (;;)
					{
						frame.loop (1);
						if (!e) break;
						// if(e.classname == "monster_army" && e.health > 0)
						t0 = QCPP_SEQ(E(e)->classname, QSTR(53651, "monster_army"));
						if (QI(t0))
						{
							t1 = E(e)->health > 0.0f;
						}
						if (t0 && t1)
						{
							// standing++;
							standing = standing + 1.0f;
						}
						// if(e.classname == "explo_box")
						if (QCPP_SEQ(E(e)->classname, QSTR(55113, "explo_box")))
						{
							// boxes++;
							boxes = boxes + 1.0f;
						}
						// }
						e = QBUILTINI(qb::nextent, e);
					}
					// vr_sgib_made - vr_sgib_test_a));
					QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(58892, "sgibtest: crowd: %d grunts standing, %d boxes left, %d small..."), standing, boxes, G->vr_sgib_made - G->vr_sgib_test_a));
					// remove(vr_sgib_test_e);
					QBUILTIN(qb::remove, G->vr_sgib_test_e);
					// vr_sgib_test = 0;
					G->vr_sgib_test = 0.0f;
				}
				// else if(vr_sgib_test == 7)
			}
		}
		else if (G->vr_sgib_test == 7.0f)
		{
			// if(vr_sgib_test_step == 0 && t >= 0.4)
			if ((G->vr_sgib_test_step == 0.0f) && (t >= 0.400000006f))
			{
				// vr_sgib_test_a = vr_sgib_made;
				G->vr_sgib_test_a = G->vr_sgib_made;
				// vr_sgib_test_b = vr_sgib_brains_made;
				G->vr_sgib_test_b = G->vr_sgib_brains_made;
				// entity e = findradius(g.origin, 400);
				e_77527 = QBUILTINI(qb::findradius, E(g_)->origin, 400.0f);
				// float burst = 0;
				burst = 0.0f;
				// while(e)
				for (;;)
				{
					frame.loop (1);
					if (!e_77527) break;
					// if(e.vr_gib && !e.vr_sgib && e.th_die == VR_Gib_Die)
					t0 = E(e_77527)->vr_gib;
					t1 = t0 != 0.0f;
					if (QI(t1))
					{
						t1 = !E(e_77527)->vr_sgib;
					}
					t0 = t0 && t1;
					if (QI(t0))
					{
						t1 = E(e_77527)->th_die == G->VR_Gib_Die;
					}
					if (t0 && t1)
					{
						// T_Damage(e, self, self, 100);
						qc::T_Damage(e_77527, G->self.ofs (), G->self.ofs (), 100.0f);
						// burst++;
						burst = burst + 1.0f;
					}
					// e = e.chain;
					e_77527 = E(e_77527)->chain.ofs ();
				}
				// }
				// burst, vr_sgib_made - vr_sgib_test_a, cvar_hget(cvarh_vr_smallgibs_burst), vr_sgib_brains_made - vr_sgib_test_b,
				t0 = G->vr_sgib_made - G->vr_sgib_test_a;
				F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_smallgibs_burst);
				t1 = G->vr_sgib_brains_made - G->vr_sgib_test_b;
				// cvar_hget(cvarh_vr_smallgibs_brains_burst), cvar_hget(cvarh_vr_smallgibs_brains)));
				t2 = F(OFS_RETURN);
				t3 = qbi::cvar_hget(G->cvarh_vr_smallgibs_brains_burst);
				F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_smallgibs_brains);
				QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(58893, "sgibtest: burst %d large gibs and heads: %d small gibs (Burs..."), burst, t0, t2, t1, t3, F(OFS_RETURN)));
				// vr_sgib_test = 0;
				G->vr_sgib_test = 0.0f;
			}
			// else if(vr_sgib_test == 9)
		}
		else if (G->vr_sgib_test == 9.0f)
		{
			// float live = g != world && g.vr_sgib_id == vr_sgib_test_id;
			t0 = g_ != G->world.ofs ();
			if (QI(t0))
			{
				t1 = E(g_)->vr_sgib_id == G->vr_sgib_test_id;
			}
			live = t0 && t1;
			// if(vr_sgib_test_step == 0 && t >= 2.9)
			t1 = t >= 2.9000001f;
			if ((G->vr_sgib_test_step == 0.0f) && t1)
			{
				// live && g.carry_player != world, g.alpha));
				t0 = live != 0.0f;
				if (QI(t0))
				{
					t0 = E(g_)->carry_player != G->world;
				}
				QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(58895, "sgibtest: held: after %.1f s (Small Gibs Last 1 s) there %d,..."), t, live, float(live && t0), E(g_)->alpha));
				// vr_sgib_test_step = 1;
				G->vr_sgib_test_step = 1.0f;
				// vr_sgib_test_a = 0;
				G->vr_sgib_test_a = 0.0f;
				// vr_sgib_test_b = 0;
				G->vr_sgib_test_b = 0.0f;
				// else if(vr_sgib_test_step == 1)
			}
			else if (G->vr_sgib_test_step == 1.0f)
			{
				// if(!vr_sgib_test_a && live && g.carry_player == world)
				t0 = (!G->vr_sgib_test_a) && live;
				if (QI(t0))
				{
					t1 = E(g_)->carry_player == G->world;
				}
				if (t0 && t1)
				{
					// vr_sgib_test_a = t; // let go
					G->vr_sgib_test_a = t;
				}
				// if(vr_sgib_test_a && !vr_sgib_test_b && live && (g.flags & FL_ONGROUND))
				t0 = (G->vr_sgib_test_a && (!G->vr_sgib_test_b)) && live;
				if (QI(t0))
				{
					t1 = (float)((int)E(g_)->flags & (int)G->FL_ONGROUND_);
				}
				if (t0 && t1)
				{
					// vr_sgib_test_b = t; // landed
					G->vr_sgib_test_b = t;
				}
				// if(!live || t > 20)
				if ((!live) || (t > 20.0f))
				{
					// vr_sgib_test_a, vr_sgib_test_b, t, t - vr_sgib_test_b));
					QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(58896, "sgibtest: held: let go at %.2f s, landed at %.2f s, gone at ..."), G->vr_sgib_test_a, G->vr_sgib_test_b, t, t - G->vr_sgib_test_b));
					// cvar_set("vr_smallgibs_time", "20");
					QBUILTIN(qb::cvar_set, QSTR(53186, "vr_smallgibs_time"), QSTR(56126, "20"));
					// vr_sgib_test = 0;
					G->vr_sgib_test = 0.0f;
				}
				// else if(vr_sgib_test == 18)
			}
		}
		else if (G->vr_sgib_test == 18.0f)
		{
			// entity tg = vr_sgib_test_g;
			tg = G->vr_sgib_test_g.ofs ();
			// if(vr_sgib_test_step == 0 && t >= 1 && tg != world && tg.vr_gib)
			t0 = (G->vr_sgib_test_step == 0.0f) && (t >= 1.0f);
			t0 = t0 && (tg != G->world.ofs ());
			if (t0 && E(tg)->vr_gib)
			{
				// vr_sgib_test_step = 1;
				G->vr_sgib_test_step = 1.0f;
				// tg.throwhit = QVR_THROWHIT_HIT;
				Ent (tg).set (&qfields::throwhit, G->TRUE_);
				// tg.owner = world;
				Ent (tg).set (&qfields::owner, G->world);
				// tg.vr_fling_hit = 0;
				Ent (tg).set (&qfields::vr_fling_hit, 0.0f);
				// tg.flags = tg.flags - (tg.flags & FL_ONGROUND);
				t0 = E(tg)->flags - (float)((int)E(tg)->flags & (int)G->FL_ONGROUND_);
				Ent (tg).set (&qfields::flags, t0);
				// tg.vr_rigid = 1;
				Ent (tg).set (&qfields::vr_rigid, 1.0f);
				// tg.carry_letgo = self;
				Ent (tg).set (&qfields::carry_letgo, G->self);
				// tg.carry_letgo_time = time;
				Ent (tg).set (&qfields::carry_letgo_time, G->time);
				// vector at = (vr_sgib_test_m.absmin + vr_sgib_test_m.absmax) * 0.5;
				at = (E(G->vr_sgib_test_m)->absmin + E(G->vr_sgib_test_m)->absmax) * 0.5f;
				// vector eye = self.origin + '0 0 22';
				eye = E(G->self)->origin + glm::vec3(0.0f, 0.0f, 22.0f);
				// eye = eye + normalize(at - eye) * 32; // (ahead of you, out of your box)
				v0 = qbi::normalize(at - eye) * 32.0f;
				eye = eye + v0;
				// setorigin(tg, eye - 0.5 * (tg.mins + tg.maxs));
				QBUILTIN(qb::setorigin, tg, eye - (0.5f * (E(tg)->mins + E(tg)->maxs)));
				// tg.vr_spin = '0 0 0';
				Ent (tg).set (&qfields::vr_spin, glm::vec3(0.0f, 0.0f, 0.0f));
				// tg.avelocity = '0 0 0';
				Ent (tg).set (&qfields::avelocity, glm::vec3(0.0f, 0.0f, 0.0f));
				// VR_Carry_Throw(tg, normalize(at - eye) * cvar_hget(cvarh_vr_test_throw_up_speed) * VRMetersToUnits());
				QSETV(OFS_RETURN, qbi::normalize(at - eye));
				v0 = QV(OFS_RETURN);
				v0 = v0 * qbi::cvar_hget(G->cvarh_vr_test_throw_up_speed);
				v0 = v0 * qc::VRMetersToUnits();
				qc::VR_Carry_Throw(tg, v0);
			}
			// if(t >= 3.5)
			if (t >= 3.5f)
			{
				// vr_sgib_test_m.classname, 1, vr_sgib_test_a - vr_sgib_test_m.health));
				QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(58897, "sgibtest: a gib thrown at %s %.1f s after it was made: it lo..."), E(G->vr_sgib_test_m)->classname.bits (), 1.0f, G->vr_sgib_test_a - E(G->vr_sgib_test_m)->health));
				// vr_sgib_test = 0;
				G->vr_sgib_test = 0.0f;
			}
			// else if(vr_sgib_test == 20)
		}
		else if (G->vr_sgib_test == 20.0f)
		{
			// if(t >= 3)
			if (t >= 3.0f)
			{
				// vr_sgib_test_a - self.health, vr_fling_drophits, vr_fling_dropspared));
				QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(58898, "sgibtest: drop over you: you lost %.0f health; its flung hit..."), G->vr_sgib_test_a - E(G->self)->health, G->vr_fling_drophits, G->vr_fling_dropspared));
				// vr_sgib_test = 0;
				G->vr_sgib_test = 0.0f;
			}
			// else if(vr_sgib_test == 16 || vr_sgib_test == 17 || vr_sgib_test == 19)
		}
		else
		{
			t0 = (G->vr_sgib_test == 16.0f) || (G->vr_sgib_test == 17.0f);
			if (t0 || (G->vr_sgib_test == 19.0f))
			{
				// if(t >= (vr_sgib_test == 19 ? 4 : 2)) // (19: its drops come with its death frames)
				if (G->vr_sgib_test == 19.0f)
				{
					ternary_77537 = 4.0f;
				}
				else
				{
					ternary_77537 = 2.0f;
				}
				if (t >= ternary_77537)
				{
					// vr_sgib_test == 16 ? "a blow" : vr_sgib_test == 17 ? "shotgun blasts" : "killed, not gibbed", vr_sgib_test_a - self.health,
					if (G->vr_sgib_test == 16.0f)
					{
						ternary_77538 = QSTR(54339, "a blow");
					}
					else
					{
						if (G->vr_sgib_test == 17.0f)
						{
							ternary_77539 = QSTR(58900, "shotgun blasts");
						}
						else
						{
							ternary_77539 = QSTR(58901, "killed, not gibbed");
						}
						ternary_77538 = ternary_77539;
					}
					t0 = G->vr_sgib_test_a - E(G->self)->health;
					// vr_sgib_test_b - VR_SmallGib_TestNearHealth(self, world), vr_fling_gibhits, vr_fling_gibspared,
					F(OFS_RETURN) = qc::VR_SmallGib_TestNearHealth(G->self.ofs (), G->world.ofs ());
					t1 = G->vr_sgib_test_b - F(OFS_RETURN);
					// cvar_hget(cvarh_vr_gib_spawn_harmless)));
					F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_gib_spawn_harmless);
					QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(58899, "sgibtest: underfoot (%s): you lost %.0f health, the monsters..."), ternary_77538, t0, t1, G->vr_fling_gibhits, G->vr_fling_gibspared, F(OFS_RETURN)));
					// vr_fling_drophits, vr_fling_dropspared, cvar_hget(cvarh_vr_prop_drop_grace),
					F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_prop_drop_grace);
					// cvar_hget(cvarh_vr_prop_drop_falls_only), cvar_hget(cvarh_vr_prop_drop_pass_inside)));
					t0 = F(OFS_RETURN);
					t1 = qbi::cvar_hget(G->cvarh_vr_prop_drop_falls_only);
					F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_prop_drop_pass_inside);
					QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(58902, "sgibtest: underfoot drops: flung hits on you %d, spared %d (..."), G->vr_fling_drophits, G->vr_fling_dropspared, t0, t1, F(OFS_RETURN)));
					// vr_sgib_test = 0;
					G->vr_sgib_test = 0.0f;
				}
				// else if(vr_sgib_test == 22)
			}
			else if (G->vr_sgib_test == 22.0f)
			{
				// VR_SmallGib_StickFrame();
				qc::VR_SmallGib_StickFrame();
				// else if(vr_sgib_test == 12)
			}
			else if (G->vr_sgib_test == 12.0f)
			{
				// if(t >= 1)
				if (t >= 1.0f)
				{
					// entity g1 = vr_sgib_test_g;
					g1 = G->vr_sgib_test_g.ofs ();
					// entity g2 = vr_sgib_test_m;
					g2 = G->vr_sgib_test_m.ofs ();
					// entity g3 = vr_sgib_test_e;
					g3 = G->vr_sgib_test_e.ofs ();
					// g1.vr_gib_stuck != 0, !g1.vr_gib, g2.vr_gib_stuck != 0));
					QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(58903, "sgibtest: thrown into a wall: a gib at 220 stuck %d burst %d..."), float(E(g1)->vr_gib_stuck != 0.0f), float(!E(g1)->vr_gib), float(E(g2)->vr_gib_stuck != 0.0f)));
					// cvar_hget(cvarh_vr_gib_splat_speed), g3.vr_gib_stuck != 0, !g3.vr_gib));
					F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_gib_splat_speed);
					QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(58904, "sgibtest: thrown into a wall: a gib at 400 (Gib Splat Speed ..."), F(OFS_RETURN), float(E(g3)->vr_gib_stuck != 0.0f), float(!E(g3)->vr_gib)));
					// cvar_set("vr_gore_stick_thrown", "0.5");
					QBUILTIN(qb::cvar_set, QSTR(52352, "vr_gore_stick_thrown"), QSTR(58905, "0.5"));
					// vr_sgib_test = 0;
					G->vr_sgib_test = 0.0f;
				}
				// else if(vr_sgib_test == 13)
			}
			else if (G->vr_sgib_test == 13.0f)
			{
				// entity pg = find(world, classname, "vr_smallgib");
				pg = QBUILTINI(qb::find, G->world, fld::classname, QSTR(55205, "vr_smallgib"));
				// while(pg)
				for (;;)
				{
					frame.loop (1);
					if (!pg) break;
					// vector pv = pg.velocity;
					pv = E(pg)->velocity;
					// pv_z = 0;
					pv.z = 0.0f;
					// if(pg.vr_sgib_id && time - pg.vr_sgib_born < 1 && pg.carry_player == world && vlen(pv) > pg.vr_sgib_peak)
					t0 = E(pg)->vr_sgib_id;
					t1 = t0 != 0.0f;
					if (QI(t1))
					{
						t1 = (G->time - E(pg)->vr_sgib_born) < 1.0f;
					}
					t0 = t0 && t1;
					if (QI(t0))
					{
						t1 = E(pg)->carry_player == G->world;
					}
					t0 = t0 && t1;
					if (QI(t0))
					{
						t1 = qbi::vlen(pv) > E(pg)->vr_sgib_peak;
					}
					if (t0 && t1)
					{
						// pg.vr_sgib_peak = vlen(pv);
						F(OFS_RETURN) = qbi::vlen(pv);
						Ent (pg).set (&qfields::vr_sgib_peak, F(OFS_RETURN));
						// pg.vr_sgib_peakt = time - pg.vr_sgib_born;
						Ent (pg).set (&qfields::vr_sgib_peakt, G->time - E(pg)->vr_sgib_born);
					}
					// pg = find(pg, classname, "vr_smallgib");
					pg = QBUILTINI(qb::find, pg, fld::classname, QSTR(55205, "vr_smallgib"));
				}
				// }
				// if(t < 0)
				if (t < 0.0f)
				{
					// else if(!vr_sgib_test_a)
				}
				else if (!QI(G->vr_sgib_test_a))
				{
					// VR_SmallGib_TestSpeedLaunch(m, vr_sgib_test_step + 1);
					qc::VR_SmallGib_TestSpeedLaunch(m, G->vr_sgib_test_step + 1.0f);
					// vr_sgib_test_a = 1;
					G->vr_sgib_test_a = 1.0f;
					// vr_sgib_test_t = time;
					G->vr_sgib_test_t = G->time;
					// else if(t >= 2.5)
				}
				else if (t >= 2.5f)
				{
					// VR_SmallGib_TestSpeedLanded(m, vr_sgib_test_step + 1);
					qc::VR_SmallGib_TestSpeedLanded(m, G->vr_sgib_test_step + 1.0f);
					// vr_sgib_test_a = 0;
					G->vr_sgib_test_a = 0.0f;
					// vr_sgib_test_step++;
					G->vr_sgib_test_step = G->vr_sgib_test_step + 1.0f;
					// if(vr_sgib_test_step >= 9)
					if (G->vr_sgib_test_step >= 9.0f)
					{
						// vr_sgib_test = 0;
						G->vr_sgib_test = 0.0f;
					}
					// else if(vr_sgib_test == 10)
				}
			}
			else if (G->vr_sgib_test == 10.0f)
			{
				// if(vr_sgib_test_step == 0 || vr_sgib_test_step == 2)
				if ((G->vr_sgib_test_step == 0.0f) || (G->vr_sgib_test_step == 2.0f))
				{
					// if(vr_sgib_test_step == 2)
					if (G->vr_sgib_test_step == 2.0f)
					{
						// cvar_set("vr_smallgibs_grace", "0");
						QBUILTIN(qb::cvar_set, QSTR(53137, "vr_smallgibs_grace"), QSTR(53525, "0"));
					}
					// vector mid2 = (m.absmin + m.absmax) * 0.5;
					mid2 = (E(m)->absmin + E(m)->absmax) * 0.5f;
					// vector out = normalize(self.origin - m.origin);
					out = qbi::normalize(E(G->self)->origin - E(m)->origin);
					// out_z = 0;
					out.z = 0.0f;
					// g = VR_SmallGib_Spawn(mid2 - out * (m.maxs_x + 6), out * 300 + '0 0 60', m);
					g_ = qc::VR_SmallGib_Spawn(mid2 - (out * (E(m)->maxs.x + 6.0f)), (out * 300.0f) + glm::vec3(0.0f, 0.0f, 60.0f), m);
					// vr_sgib_test_g = g;
					G->vr_sgib_test_g = Ent (g_);
					// vr_sgib_test_id = g.vr_sgib_id;
					G->vr_sgib_test_id = E(g_)->vr_sgib_id;
					// vr_sgib_test_t = time;
					G->vr_sgib_test_t = G->time;
					// vr_sgib_test_a = 0;
					G->vr_sgib_test_a = 0.0f;
					// vr_sgib_test_b = 0;
					G->vr_sgib_test_b = 0.0f;
					// vr_sgib_test_step++;
					G->vr_sgib_test_step = G->vr_sgib_test_step + 1.0f;
					// else if(t >= 0.05 && t < 0.07)
				}
				else if ((t >= 0.0500000007f) && (t < 0.0700000003f))
				{
					// vr_sgib_test_b = g.owner == m;
					G->vr_sgib_test_b = E(g_)->owner.ofs () == m;
					// else if(t >= 0.3)
				}
				else if (t >= 0.300000012f)
				{
					// vector o = (g.absmin + g.absmax) * 0.5 - (m.absmin + m.absmax) * 0.5;
					v0 = (E(g_)->absmin + E(g_)->absmax) * 0.5f;
					o = v0 - ((E(m)->absmin + E(m)->absmax) * 0.5f);
					// vector way = normalize(self.origin - m.origin);
					way = qbi::normalize(E(G->self)->origin - E(m)->origin);
					// way_z = 0;
					way.z = 0.0f;
					// cvar_hget(cvarh_vr_smallgibs_grace), vr_sgib_test_b, fabs(o * way), o * way > 0 ? "in front of" : "behind",
					t0 = qbi::cvar_hget(G->cvarh_vr_smallgibs_grace);
					t2 = qbi::fabs(qdot(o, way));
					if (qdot(o, way) > 0.0f)
					{
						ternary_77559 = QSTR(58907, "in front of");
					}
					else
					{
						ternary_77559 = QSTR(58908, "behind");
						// fabs(g.velocity * way), g.velocity * way > 0 ? "on" : "back"));
					}
					t3 = qbi::fabs(qdot(E(g_)->velocity, way));
					if (qdot(E(g_)->velocity, way) > 0.0f)
					{
						ternary_77560 = QSTR(58909, "on");
					}
					else
					{
						ternary_77560 = QSTR(58910, "back");
					}
					QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(58906, "sgibtest: grace %.2f: from behind it at 300 u/s: passes thro..."), t0, G->vr_sgib_test_b, t2, ternary_77559, t3, ternary_77560));
					// vr_sgib_test_step++;
					G->vr_sgib_test_step = G->vr_sgib_test_step + 1.0f;
					// if(vr_sgib_test_step >= 4)
					if (G->vr_sgib_test_step >= 4.0f)
					{
						// cvar_set("vr_smallgibs_grace", "0.15");
						QBUILTIN(qb::cvar_set, QSTR(53137, "vr_smallgibs_grace"), QSTR(58879, "0.15"));
						// vr_sgib_test = 0;
						G->vr_sgib_test = 0.0f;
					}
					// self = oself;
				}
			}
		}
	}
	G->self = Ent (oself);
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ArraySet_vr_gst_g ()
{
	float *const qg = qcvm->globals;
	qc::ArraySet_vr_gst_g (F(OFS_PARM0), I(OFS_PARM1));
	QCPP_DONEG();
}
void ArrayGet_vr_gst_speed ()
{
	float *const qg = qcvm->globals;
	qc::ArrayGet_vr_gst_speed (F(OFS_PARM0));
}
void ArraySet_vr_gst_speed ()
{
	float *const qg = qcvm->globals;
	qc::ArraySet_vr_gst_speed (F(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void ArrayGet_vr_gst_g ()
{
	float *const qg = qcvm->globals;
	qc::ArrayGet_vr_gst_g (F(OFS_PARM0));
}
void ArrayGet_vr_gst_stuck ()
{
	float *const qg = qcvm->globals;
	qc::ArrayGet_vr_gst_stuck (F(OFS_PARM0));
}
void ArraySet_vr_gst_stuck ()
{
	float *const qg = qcvm->globals;
	qc::ArraySet_vr_gst_stuck (F(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void ArrayGet_vr_gst_burst ()
{
	float *const qg = qcvm->globals;
	qc::ArrayGet_vr_gst_burst (F(OFS_PARM0));
}
void ArraySet_vr_gst_burst ()
{
	float *const qg = qcvm->globals;
	qc::ArraySet_vr_gst_burst (F(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void VR_SmallGib_TestTarget ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::VR_SmallGib_TestTarget (I(OFS_PARM0));
}
void VR_SmallGib_TestGoreMark ()
{
	float *const qg = qcvm->globals;
	qc::VR_SmallGib_TestGoreMark ();
	QCPP_DONEG();
}
void VR_SmallGib_TestGorePrint ()
{
	float *const qg = qcvm->globals;
	qc::VR_SmallGib_TestGorePrint (I(OFS_PARM0));
	QCPP_DONEG();
}
void VR_SmallGib_TestBlasts ()
{
	float *const qg = qcvm->globals;
	qc::VR_SmallGib_TestBlasts (I(OFS_PARM0), F(OFS_PARM1), F(OFS_PARM2), QV(OFS_PARM3), F(OFS_PARM4), I(OFS_PARM5));
	QCPP_DONEG();
}
void VR_SmallGib_TestBlows ()
{
	float *const qg = qcvm->globals;
	qc::VR_SmallGib_TestBlows (I(OFS_PARM0), I(OFS_PARM1), F(OFS_PARM2), F(OFS_PARM3), F(OFS_PARM4), F(OFS_PARM5), F(OFS_PARM6), I(OFS_PARM7));
	QCPP_DONEG();
}
void VR_SmallGib_TestSpeedSit ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_SmallGib_TestSpeedSit (I(OFS_PARM0), F(OFS_PARM1));
}
void VR_SmallGib_TestSpeedName ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::VR_SmallGib_TestSpeedName (F(OFS_PARM0));
}
void VR_SmallGib_TestSpeedLaunch ()
{
	float *const qg = qcvm->globals;
	qc::VR_SmallGib_TestSpeedLaunch (I(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void VR_SmallGib_TestSpeedLanded ()
{
	float *const qg = qcvm->globals;
	qc::VR_SmallGib_TestSpeedLanded (I(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void VR_SmallGib_TestNearHealth ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_SmallGib_TestNearHealth (I(OFS_PARM0), I(OFS_PARM1));
}
void VR_SmallGib_StickName ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::VR_SmallGib_StickName (F(OFS_PARM0));
}
void VR_SmallGib_StickThrow ()
{
	float *const qg = qcvm->globals;
	qc::VR_SmallGib_StickThrow (F(OFS_PARM0));
	QCPP_DONEG();
}
void VR_SmallGib_StickRound ()
{
	float *const qg = qcvm->globals;
	qc::VR_SmallGib_StickRound (F(OFS_PARM0));
	QCPP_DONEG();
}
void VR_SmallGib_StickFrame ()
{
	float *const qg = qcvm->globals;
	qc::VR_SmallGib_StickFrame ();
	QCPP_DONEG();
}
void VR_SmallGib_TestBloodless ()
{
	float *const qg = qcvm->globals;
	qc::VR_SmallGib_TestBloodless (I(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void VR_SmallGib_TestHead ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::VR_SmallGib_TestHead (QV(OFS_PARM0));
}
void VR_SmallGib_TestImpact ()
{
	float *const qg = qcvm->globals;
	qc::VR_SmallGib_TestImpact ();
	QCPP_DONEG();
}
void VR_SmallGib_TestMultOne ()
{
	float *const qg = qcvm->globals;
	qc::VR_SmallGib_TestMultOne (I(OFS_PARM0), I(OFS_PARM1), F(OFS_PARM2), F(OFS_PARM3));
	QCPP_DONEG();
}
void VR_SmallGib_TestMultName ()
{
	float *const qg = qcvm->globals;
	qc::VR_SmallGib_TestMultName (I(OFS_PARM0), I(OFS_PARM1), F(OFS_PARM2), F(OFS_PARM3));
	QCPP_DONEG();
}
void VR_SmallGib_TestMults ()
{
	float *const qg = qcvm->globals;
	qc::VR_SmallGib_TestMults ();
	QCPP_DONEG();
}
void VR_SmallGib_TestStrstrofsCheck ()
{
	float *const qg = qcvm->globals;
	qc::VR_SmallGib_TestStrstrofsCheck (I(OFS_PARM0), F(OFS_PARM1), F(OFS_PARM2));
	QCPP_DONEG();
}
void VR_SmallGib_TestStrstrofs ()
{
	float *const qg = qcvm->globals;
	qc::VR_SmallGib_TestStrstrofs ();
	QCPP_DONEG();
}
void VR_SmallGib_TestStart ()
{
	float *const qg = qcvm->globals;
	qc::VR_SmallGib_TestStart (F(OFS_PARM0));
	QCPP_DONEG();
}
void VR_SmallGib_TraceAge ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_SmallGib_TraceAge (F(OFS_PARM0));
}
void VR_SmallGib_TraceFrame ()
{
	float *const qg = qcvm->globals;
	qc::VR_SmallGib_TraceFrame ();
	QCPP_DONEG();
}
void VR_SmallGib_TestUnderfoot ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_SmallGib_TestUnderfoot ();
}
void VR_SmallGib_TestFrame ()
{
	float *const qg = qcvm->globals;
	qc::VR_SmallGib_TestFrame ();
	QCPP_DONEG();
}
} // namespace qct

#endif // QVR_TESTS
