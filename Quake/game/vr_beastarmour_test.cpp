// vr_beastarmour_test.cpp -- the game code of QuakeC's vr_beastarmour_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "decls/vr.h"
#include "decls/combat.h"
#include "decls/orig_mon.h"
#include "decls/orig_mon_demon.h"
#include "decls/orig_mon_dog.h"
#include "decls/orig_mon_ogre.h"
#include "decls/orig_mon_shambler.h"
#include "decls/vr_agarmor.h"
#include "decls/vr_armedgrunt.h"
#include "decls/weapons.h"
#include "gview/vr_beastarmour_test.h"
#include "game_fields.h"
#include "game_ent.h"

#ifdef QVR_TESTS

namespace
{
namespace g
{
constexpr int vr_bat_size0 = 16504;
constexpr int vr_bat_spread = 16544;
constexpr int vr_ttk_res = 16622;
} // namespace g
namespace fld
{
constexpr int angles_y = 20;
constexpr int classname = 28;
constexpr int health = 48;
constexpr int think = 44;
constexpr int vr_ar_type = 986;
constexpr int flags = 76;
constexpr int nextthink = 46;
constexpr int frame = 30;
constexpr int scale = 1948;
constexpr int vr_ar_mask = 987;
} // namespace fld
namespace qb
{
constexpr int error = 9;
constexpr int sprintf = 65;
constexpr int makevectors = 2;
constexpr int spawn = 13;
constexpr int setorigin = 3;
constexpr int vectoyaw = 12;
constexpr int limbpiece = 187;
constexpr int ragdollbone = 176;
constexpr int ragdolllimbs = 184;
constexpr int remove = 14;
constexpr int find = 17;
constexpr int cvar_set = 49;
constexpr int ftos = 23;
constexpr int localcmd = 39;
constexpr int traceline = 15;
constexpr int vectoangles = 44;
constexpr int strcat = 9630;
constexpr int bprint = 21;
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_BAT_Ent = 4072;
constexpr int VR_BAT_Spawn = 4073;
constexpr int VR_BAT_SpawnOwn = 4074;
constexpr int VR_BAT_Hit = 4075;
constexpr int VR_BAT_Slots = 4076;
constexpr int VR_BAT_Group = 4077;
constexpr int VR_BAT_CuirassWorn = 4078;
constexpr int VR_BAT_PairB = 4079;
constexpr int VR_BAT_Frames = 4080;
constexpr int VR_BAT_SizeSpread = 4081;
constexpr int VR_BAT_FrameA = 4082;
constexpr int VR_BAT_FrameB = 4083;
constexpr int VR_BAT_Count = 4084;
constexpr int VR_BAT_LimbAt = 4085;
constexpr int VR_BAT_RecordA = 4086;
constexpr int VR_BAT_BreakPart = 4087;
constexpr int VR_BAT_PartsAlone = 4088;
constexpr int VR_BAT_TailCutPrepare = 4089;
constexpr int VR_BAT_TailCut = 4090;
constexpr int VR_DLT_Name = 4092;
constexpr int VR_DLT_Spawn = 4093;
constexpr int VR_DLT_Move = 4094;
constexpr int VR_DLT_Frame = 4095;
constexpr int VR_ARC_Alive = 4096;
constexpr int VR_ARC_Shots = 4097;
constexpr int VR_ARC_Frame = 4098;
constexpr int VR_TTK_Name = 4099;
constexpr int VR_TTK_Weapon = 4100;
constexpr int VR_TTK_Refire = 4101;
constexpr int VR_TTK_State = 4102;
constexpr int VR_TTK_Type = 4103;
constexpr int VR_TTK_Mask = 4104;
constexpr int VR_TTK_Spawn = 4105;
constexpr int VR_TTK_Hold = 4106;
constexpr int VR_TTK_Fire = 4107;
constexpr int VR_TTK_Report = 4108;
constexpr int VR_TTK_Frame = 4109;
constexpr int VR_BMP_Pieces = 4110;
constexpr int VR_BMP_Say = 4111;
constexpr int VR_BMP_Kill = 4112;
constexpr int VR_BMP_Frame = 4113;
} // namespace fnum
using game::FnFrame;
using game::Ent;
} // namespace

namespace qc
{

// vr_beastarmour_test.qc:31
void ArraySet_vr_bat_size0 (float indexs___, float value___)
{
	QCPP_ENTERF(24896, 2);
	// float vr_bat_size0[40]; // each beast's (4) pieces' (10) size as drawn at the sweep's first frame (limbpiece 18: the box's diagonal)
	if (!(indexs___ < 0.0f))
	{
		if (!(indexs___ >= 40.0f))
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
								G->vr_bat_size0[0] = value___;
								QCPP_LEAVE(); return;
							}
							if (indexs___ < 2.0f)
							{
								G->vr_bat_size0[1] = value___;
								QCPP_LEAVE(); return;
							}
						}
						if (indexs___ < 3.0f)
						{
							G->vr_bat_size0[2] = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 4.0f)
						{
							G->vr_bat_size0[3] = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 5.0f)
						{
							G->vr_bat_size0[4] = value___;
							QCPP_LEAVE(); return;
						}
					}
					if (indexs___ < 8.0f)
					{
						if (indexs___ < 6.0f)
						{
							G->vr_bat_size0[5] = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 7.0f)
						{
							G->vr_bat_size0[6] = value___;
							QCPP_LEAVE(); return;
						}
					}
					if (indexs___ < 8.0f)
					{
						G->vr_bat_size0[7] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 9.0f)
					{
						G->vr_bat_size0[8] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 10.0f)
					{
						G->vr_bat_size0[9] = value___;
						QCPP_LEAVE(); return;
					}
				}
				if (indexs___ < 16.0f)
				{
					if (indexs___ < 13.0f)
					{
						if (indexs___ < 11.0f)
						{
							G->vr_bat_size0[10] = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 12.0f)
						{
							G->vr_bat_size0[11] = value___;
							QCPP_LEAVE(); return;
						}
					}
					if (indexs___ < 13.0f)
					{
						G->vr_bat_size0[12] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 14.0f)
					{
						G->vr_bat_size0[13] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 15.0f)
					{
						G->vr_bat_size0[14] = value___;
						QCPP_LEAVE(); return;
					}
				}
				if (indexs___ < 18.0f)
				{
					if (indexs___ < 16.0f)
					{
						G->vr_bat_size0[15] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 17.0f)
					{
						G->vr_bat_size0[16] = value___;
						QCPP_LEAVE(); return;
					}
				}
				if (indexs___ < 18.0f)
				{
					G->vr_bat_size0[17] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 19.0f)
				{
					G->vr_bat_size0[18] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 20.0f)
				{
					G->vr_bat_size0[19] = value___;
					QCPP_LEAVE(); return;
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
							G->vr_bat_size0[20] = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 22.0f)
						{
							G->vr_bat_size0[21] = value___;
							QCPP_LEAVE(); return;
						}
					}
					if (indexs___ < 23.0f)
					{
						G->vr_bat_size0[22] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 24.0f)
					{
						G->vr_bat_size0[23] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 25.0f)
					{
						G->vr_bat_size0[24] = value___;
						QCPP_LEAVE(); return;
					}
				}
				if (indexs___ < 28.0f)
				{
					if (indexs___ < 26.0f)
					{
						G->vr_bat_size0[25] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 27.0f)
					{
						G->vr_bat_size0[26] = value___;
						QCPP_LEAVE(); return;
					}
				}
				if (indexs___ < 28.0f)
				{
					G->vr_bat_size0[27] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 29.0f)
				{
					G->vr_bat_size0[28] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 30.0f)
				{
					G->vr_bat_size0[29] = value___;
					QCPP_LEAVE(); return;
				}
			}
			if (indexs___ < 36.0f)
			{
				if (indexs___ < 33.0f)
				{
					if (indexs___ < 31.0f)
					{
						G->vr_bat_size0[30] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 32.0f)
					{
						G->vr_bat_size0[31] = value___;
						QCPP_LEAVE(); return;
					}
				}
				if (indexs___ < 33.0f)
				{
					G->vr_bat_size0[32] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 34.0f)
				{
					G->vr_bat_size0[33] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 35.0f)
				{
					G->vr_bat_size0[34] = value___;
					QCPP_LEAVE(); return;
				}
			}
			if (indexs___ < 38.0f)
			{
				if (indexs___ < 36.0f)
				{
					G->vr_bat_size0[35] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 37.0f)
				{
					G->vr_bat_size0[36] = value___;
					QCPP_LEAVE(); return;
				}
			}
			if (indexs___ < 38.0f)
			{
				G->vr_bat_size0[37] = value___;
				QCPP_LEAVE(); return;
			}
			if (indexs___ < 39.0f)
			{
				G->vr_bat_size0[38] = value___;
				QCPP_LEAVE(); return;
			}
			if (indexs___ < 40.0f)
			{
				G->vr_bat_size0[39] = value___;
				QCPP_LEAVE(); return;
			}
		}
	}
	QBUILTIN(qb::error, QSTR(76599, "bounds check failed\n"));
	QCPP_LEAVE(); return;
}

// vr_beastarmour_test.qc:31
void ArrayGet_vr_bat_size0 (float __indexg)
{
	QCPP_ENTERF(24897, 2);
	// float vr_bat_size0[40]; // each beast's (4) pieces' (10) size as drawn at the sweep's first frame (limbpiece 18: the box's diagonal)
	if (!(__indexg < 0.0f))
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
							QCPP_RETURNG(g::vr_bat_size0); return;
						}
						if (__indexg < 2.0f)
						{
							QCPP_RETURNG(g::vr_bat_size0 + 1); return;
						}
					}
					if (__indexg < 3.0f)
					{
						QCPP_RETURNG(g::vr_bat_size0 + 2); return;
					}
					if (__indexg < 4.0f)
					{
						QCPP_RETURNG(g::vr_bat_size0 + 3); return;
					}
					if (__indexg < 5.0f)
					{
						QCPP_RETURNG(g::vr_bat_size0 + 4); return;
					}
				}
				if (__indexg < 8.0f)
				{
					if (__indexg < 6.0f)
					{
						QCPP_RETURNG(g::vr_bat_size0 + 5); return;
					}
					if (__indexg < 7.0f)
					{
						QCPP_RETURNG(g::vr_bat_size0 + 6); return;
					}
				}
				if (__indexg < 8.0f)
				{
					QCPP_RETURNG(g::vr_bat_size0 + 7); return;
				}
				if (__indexg < 9.0f)
				{
					QCPP_RETURNG(g::vr_bat_size0 + 8); return;
				}
				if (__indexg < 10.0f)
				{
					QCPP_RETURNG(g::vr_bat_size0 + 9); return;
				}
			}
			if (__indexg < 16.0f)
			{
				if (__indexg < 13.0f)
				{
					if (__indexg < 11.0f)
					{
						QCPP_RETURNG(g::vr_bat_size0 + 10); return;
					}
					if (__indexg < 12.0f)
					{
						QCPP_RETURNG(g::vr_bat_size0 + 11); return;
					}
				}
				if (__indexg < 13.0f)
				{
					QCPP_RETURNG(g::vr_bat_size0 + 12); return;
				}
				if (__indexg < 14.0f)
				{
					QCPP_RETURNG(g::vr_bat_size0 + 13); return;
				}
				if (__indexg < 15.0f)
				{
					QCPP_RETURNG(g::vr_bat_size0 + 14); return;
				}
			}
			if (__indexg < 18.0f)
			{
				if (__indexg < 16.0f)
				{
					QCPP_RETURNG(g::vr_bat_size0 + 15); return;
				}
				if (__indexg < 17.0f)
				{
					QCPP_RETURNG(g::vr_bat_size0 + 16); return;
				}
			}
			if (__indexg < 18.0f)
			{
				QCPP_RETURNG(g::vr_bat_size0 + 17); return;
			}
			if (__indexg < 19.0f)
			{
				QCPP_RETURNG(g::vr_bat_size0 + 18); return;
			}
			if (__indexg < 20.0f)
			{
				QCPP_RETURNG(g::vr_bat_size0 + 19); return;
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
						QCPP_RETURNG(g::vr_bat_size0 + 20); return;
					}
					if (__indexg < 22.0f)
					{
						QCPP_RETURNG(g::vr_bat_size0 + 21); return;
					}
				}
				if (__indexg < 23.0f)
				{
					QCPP_RETURNG(g::vr_bat_size0 + 22); return;
				}
				if (__indexg < 24.0f)
				{
					QCPP_RETURNG(g::vr_bat_size0 + 23); return;
				}
				if (__indexg < 25.0f)
				{
					QCPP_RETURNG(g::vr_bat_size0 + 24); return;
				}
			}
			if (__indexg < 28.0f)
			{
				if (__indexg < 26.0f)
				{
					QCPP_RETURNG(g::vr_bat_size0 + 25); return;
				}
				if (__indexg < 27.0f)
				{
					QCPP_RETURNG(g::vr_bat_size0 + 26); return;
				}
			}
			if (__indexg < 28.0f)
			{
				QCPP_RETURNG(g::vr_bat_size0 + 27); return;
			}
			if (__indexg < 29.0f)
			{
				QCPP_RETURNG(g::vr_bat_size0 + 28); return;
			}
			if (__indexg < 30.0f)
			{
				QCPP_RETURNG(g::vr_bat_size0 + 29); return;
			}
		}
		if (__indexg < 36.0f)
		{
			if (__indexg < 33.0f)
			{
				if (__indexg < 31.0f)
				{
					QCPP_RETURNG(g::vr_bat_size0 + 30); return;
				}
				if (__indexg < 32.0f)
				{
					QCPP_RETURNG(g::vr_bat_size0 + 31); return;
				}
			}
			if (__indexg < 33.0f)
			{
				QCPP_RETURNG(g::vr_bat_size0 + 32); return;
			}
			if (__indexg < 34.0f)
			{
				QCPP_RETURNG(g::vr_bat_size0 + 33); return;
			}
			if (__indexg < 35.0f)
			{
				QCPP_RETURNG(g::vr_bat_size0 + 34); return;
			}
		}
		if (__indexg < 38.0f)
		{
			if (__indexg < 36.0f)
			{
				QCPP_RETURNG(g::vr_bat_size0 + 35); return;
			}
			if (__indexg < 37.0f)
			{
				QCPP_RETURNG(g::vr_bat_size0 + 36); return;
			}
		}
		if (__indexg < 38.0f)
		{
			QCPP_RETURNG(g::vr_bat_size0 + 37); return;
		}
		if (__indexg < 39.0f)
		{
			QCPP_RETURNG(g::vr_bat_size0 + 38); return;
		}
		if (__indexg < 40.0f)
		{
			QCPP_RETURNG(g::vr_bat_size0 + 39); return;
		}
	}
	QBUILTIN(qb::error, QBUILTINF(qb::sprintf, QSTR(76598, "bounds check failed (0 <= %g < %g is false)\n"), __indexg, 40.0f));
	QCPP_RETURNG(g::vr_bat_size0 + 39); return;
}

// vr_beastarmour_test.qc:32
void ArrayGet_vr_bat_spread (float __indexg)
{
	QCPP_ENTERF(24898, 2);
	// float vr_bat_spread[4]; // the most any of its pieces' sizes strayed from that, as a share
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 1.0f)
		{
			QCPP_RETURNG(g::vr_bat_spread); return;
		}
		if (__indexg < 2.0f)
		{
			QCPP_RETURNG(g::vr_bat_spread + 1); return;
		}
		if (__indexg < 3.0f)
		{
			QCPP_RETURNG(g::vr_bat_spread + 2); return;
		}
		if (__indexg < 4.0f)
		{
			QCPP_RETURNG(g::vr_bat_spread + 3); return;
		}
	}
	QBUILTIN(qb::error, QBUILTINF(qb::sprintf, QSTR(76598, "bounds check failed (0 <= %g < %g is false)\n"), __indexg, 4.0f));
	QCPP_RETURNG(g::vr_bat_spread + 3); return;
}

// vr_beastarmour_test.qc:32
void ArraySet_vr_bat_spread (float indexs___, float value___)
{
	QCPP_ENTERF(24899, 2);
	// float vr_bat_spread[4]; // the most any of its pieces' sizes strayed from that, as a share
	if (!(indexs___ < 0.0f))
	{
		if (!(indexs___ >= 4.0f))
		{
			if (indexs___ < 1.0f)
			{
				G->vr_bat_spread[0] = value___;
				QCPP_LEAVE(); return;
			}
			if (indexs___ < 2.0f)
			{
				G->vr_bat_spread[1] = value___;
				QCPP_LEAVE(); return;
			}
			if (indexs___ < 3.0f)
			{
				G->vr_bat_spread[2] = value___;
				QCPP_LEAVE(); return;
			}
			if (indexs___ < 4.0f)
			{
				G->vr_bat_spread[3] = value___;
				QCPP_LEAVE(); return;
			}
		}
	}
	QBUILTIN(qb::error, QSTR(76599, "bounds check failed\n"));
	QCPP_LEAVE(); return;
}

// vr_beastarmour_test.qc:852
void ArrayGet_vr_ttk_res (float __indexg)
{
	QCPP_ENTERF(24900, 2);
	// float vr_ttk_res[72];  // shots to kill, summed over the trials
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 37.0f)
		{
			if (__indexg < 19.0f)
			{
				if (__indexg < 10.0f)
				{
					if (__indexg < 5.0f)
					{
						if (__indexg < 1.0f)
						{
							QCPP_RETURNG(g::vr_ttk_res); return;
						}
						if (__indexg < 2.0f)
						{
							QCPP_RETURNG(g::vr_ttk_res + 1); return;
						}
						if (__indexg < 3.0f)
						{
							QCPP_RETURNG(g::vr_ttk_res + 2); return;
						}
						if (__indexg < 4.0f)
						{
							QCPP_RETURNG(g::vr_ttk_res + 3); return;
						}
					}
					if (__indexg < 7.0f)
					{
						if (__indexg < 5.0f)
						{
							QCPP_RETURNG(g::vr_ttk_res + 4); return;
						}
						if (__indexg < 6.0f)
						{
							QCPP_RETURNG(g::vr_ttk_res + 5); return;
						}
					}
					if (__indexg < 7.0f)
					{
						QCPP_RETURNG(g::vr_ttk_res + 6); return;
					}
					if (__indexg < 8.0f)
					{
						QCPP_RETURNG(g::vr_ttk_res + 7); return;
					}
					if (__indexg < 9.0f)
					{
						QCPP_RETURNG(g::vr_ttk_res + 8); return;
					}
				}
				if (__indexg < 14.0f)
				{
					if (__indexg < 10.0f)
					{
						QCPP_RETURNG(g::vr_ttk_res + 9); return;
					}
					if (__indexg < 11.0f)
					{
						QCPP_RETURNG(g::vr_ttk_res + 10); return;
					}
					if (__indexg < 12.0f)
					{
						QCPP_RETURNG(g::vr_ttk_res + 11); return;
					}
					if (__indexg < 13.0f)
					{
						QCPP_RETURNG(g::vr_ttk_res + 12); return;
					}
				}
				if (__indexg < 16.0f)
				{
					if (__indexg < 14.0f)
					{
						QCPP_RETURNG(g::vr_ttk_res + 13); return;
					}
					if (__indexg < 15.0f)
					{
						QCPP_RETURNG(g::vr_ttk_res + 14); return;
					}
				}
				if (__indexg < 16.0f)
				{
					QCPP_RETURNG(g::vr_ttk_res + 15); return;
				}
				if (__indexg < 17.0f)
				{
					QCPP_RETURNG(g::vr_ttk_res + 16); return;
				}
				if (__indexg < 18.0f)
				{
					QCPP_RETURNG(g::vr_ttk_res + 17); return;
				}
			}
			if (__indexg < 28.0f)
			{
				if (__indexg < 23.0f)
				{
					if (__indexg < 19.0f)
					{
						QCPP_RETURNG(g::vr_ttk_res + 18); return;
					}
					if (__indexg < 20.0f)
					{
						QCPP_RETURNG(g::vr_ttk_res + 19); return;
					}
					if (__indexg < 21.0f)
					{
						QCPP_RETURNG(g::vr_ttk_res + 20); return;
					}
					if (__indexg < 22.0f)
					{
						QCPP_RETURNG(g::vr_ttk_res + 21); return;
					}
				}
				if (__indexg < 25.0f)
				{
					if (__indexg < 23.0f)
					{
						QCPP_RETURNG(g::vr_ttk_res + 22); return;
					}
					if (__indexg < 24.0f)
					{
						QCPP_RETURNG(g::vr_ttk_res + 23); return;
					}
				}
				if (__indexg < 25.0f)
				{
					QCPP_RETURNG(g::vr_ttk_res + 24); return;
				}
				if (__indexg < 26.0f)
				{
					QCPP_RETURNG(g::vr_ttk_res + 25); return;
				}
				if (__indexg < 27.0f)
				{
					QCPP_RETURNG(g::vr_ttk_res + 26); return;
				}
			}
			if (__indexg < 32.0f)
			{
				if (__indexg < 28.0f)
				{
					QCPP_RETURNG(g::vr_ttk_res + 27); return;
				}
				if (__indexg < 29.0f)
				{
					QCPP_RETURNG(g::vr_ttk_res + 28); return;
				}
				if (__indexg < 30.0f)
				{
					QCPP_RETURNG(g::vr_ttk_res + 29); return;
				}
				if (__indexg < 31.0f)
				{
					QCPP_RETURNG(g::vr_ttk_res + 30); return;
				}
			}
			if (__indexg < 34.0f)
			{
				if (__indexg < 32.0f)
				{
					QCPP_RETURNG(g::vr_ttk_res + 31); return;
				}
				if (__indexg < 33.0f)
				{
					QCPP_RETURNG(g::vr_ttk_res + 32); return;
				}
			}
			if (__indexg < 34.0f)
			{
				QCPP_RETURNG(g::vr_ttk_res + 33); return;
			}
			if (__indexg < 35.0f)
			{
				QCPP_RETURNG(g::vr_ttk_res + 34); return;
			}
			if (__indexg < 36.0f)
			{
				QCPP_RETURNG(g::vr_ttk_res + 35); return;
			}
		}
		if (__indexg < 55.0f)
		{
			if (__indexg < 46.0f)
			{
				if (__indexg < 41.0f)
				{
					if (__indexg < 37.0f)
					{
						QCPP_RETURNG(g::vr_ttk_res + 36); return;
					}
					if (__indexg < 38.0f)
					{
						QCPP_RETURNG(g::vr_ttk_res + 37); return;
					}
					if (__indexg < 39.0f)
					{
						QCPP_RETURNG(g::vr_ttk_res + 38); return;
					}
					if (__indexg < 40.0f)
					{
						QCPP_RETURNG(g::vr_ttk_res + 39); return;
					}
				}
				if (__indexg < 43.0f)
				{
					if (__indexg < 41.0f)
					{
						QCPP_RETURNG(g::vr_ttk_res + 40); return;
					}
					if (__indexg < 42.0f)
					{
						QCPP_RETURNG(g::vr_ttk_res + 41); return;
					}
				}
				if (__indexg < 43.0f)
				{
					QCPP_RETURNG(g::vr_ttk_res + 42); return;
				}
				if (__indexg < 44.0f)
				{
					QCPP_RETURNG(g::vr_ttk_res + 43); return;
				}
				if (__indexg < 45.0f)
				{
					QCPP_RETURNG(g::vr_ttk_res + 44); return;
				}
			}
			if (__indexg < 50.0f)
			{
				if (__indexg < 46.0f)
				{
					QCPP_RETURNG(g::vr_ttk_res + 45); return;
				}
				if (__indexg < 47.0f)
				{
					QCPP_RETURNG(g::vr_ttk_res + 46); return;
				}
				if (__indexg < 48.0f)
				{
					QCPP_RETURNG(g::vr_ttk_res + 47); return;
				}
				if (__indexg < 49.0f)
				{
					QCPP_RETURNG(g::vr_ttk_res + 48); return;
				}
			}
			if (__indexg < 52.0f)
			{
				if (__indexg < 50.0f)
				{
					QCPP_RETURNG(g::vr_ttk_res + 49); return;
				}
				if (__indexg < 51.0f)
				{
					QCPP_RETURNG(g::vr_ttk_res + 50); return;
				}
			}
			if (__indexg < 52.0f)
			{
				QCPP_RETURNG(g::vr_ttk_res + 51); return;
			}
			if (__indexg < 53.0f)
			{
				QCPP_RETURNG(g::vr_ttk_res + 52); return;
			}
			if (__indexg < 54.0f)
			{
				QCPP_RETURNG(g::vr_ttk_res + 53); return;
			}
		}
		if (__indexg < 64.0f)
		{
			if (__indexg < 59.0f)
			{
				if (__indexg < 55.0f)
				{
					QCPP_RETURNG(g::vr_ttk_res + 54); return;
				}
				if (__indexg < 56.0f)
				{
					QCPP_RETURNG(g::vr_ttk_res + 55); return;
				}
				if (__indexg < 57.0f)
				{
					QCPP_RETURNG(g::vr_ttk_res + 56); return;
				}
				if (__indexg < 58.0f)
				{
					QCPP_RETURNG(g::vr_ttk_res + 57); return;
				}
			}
			if (__indexg < 61.0f)
			{
				if (__indexg < 59.0f)
				{
					QCPP_RETURNG(g::vr_ttk_res + 58); return;
				}
				if (__indexg < 60.0f)
				{
					QCPP_RETURNG(g::vr_ttk_res + 59); return;
				}
			}
			if (__indexg < 61.0f)
			{
				QCPP_RETURNG(g::vr_ttk_res + 60); return;
			}
			if (__indexg < 62.0f)
			{
				QCPP_RETURNG(g::vr_ttk_res + 61); return;
			}
			if (__indexg < 63.0f)
			{
				QCPP_RETURNG(g::vr_ttk_res + 62); return;
			}
		}
		if (__indexg < 68.0f)
		{
			if (__indexg < 64.0f)
			{
				QCPP_RETURNG(g::vr_ttk_res + 63); return;
			}
			if (__indexg < 65.0f)
			{
				QCPP_RETURNG(g::vr_ttk_res + 64); return;
			}
			if (__indexg < 66.0f)
			{
				QCPP_RETURNG(g::vr_ttk_res + 65); return;
			}
			if (__indexg < 67.0f)
			{
				QCPP_RETURNG(g::vr_ttk_res + 66); return;
			}
		}
		if (__indexg < 70.0f)
		{
			if (__indexg < 68.0f)
			{
				QCPP_RETURNG(g::vr_ttk_res + 67); return;
			}
			if (__indexg < 69.0f)
			{
				QCPP_RETURNG(g::vr_ttk_res + 68); return;
			}
		}
		if (__indexg < 70.0f)
		{
			QCPP_RETURNG(g::vr_ttk_res + 69); return;
		}
		if (__indexg < 71.0f)
		{
			QCPP_RETURNG(g::vr_ttk_res + 70); return;
		}
		if (__indexg < 72.0f)
		{
			QCPP_RETURNG(g::vr_ttk_res + 71); return;
		}
	}
	QBUILTIN(qb::error, QBUILTINF(qb::sprintf, QSTR(76598, "bounds check failed (0 <= %g < %g is false)\n"), __indexg, 72.0f));
	QCPP_RETURNG(g::vr_ttk_res + 71); return;
}

// vr_beastarmour_test.qc:852
void ArraySet_vr_ttk_res (float indexs___, float value___)
{
	QCPP_ENTERF(24901, 2);
	// float vr_ttk_res[72];  // shots to kill, summed over the trials
	if (!(indexs___ < 0.0f))
	{
		if (!(indexs___ >= 72.0f))
		{
			if (indexs___ < 37.0f)
			{
				if (indexs___ < 19.0f)
				{
					if (indexs___ < 10.0f)
					{
						if (indexs___ < 5.0f)
						{
							if (indexs___ < 1.0f)
							{
								G->vr_ttk_res[0] = value___;
								QCPP_LEAVE(); return;
							}
							if (indexs___ < 2.0f)
							{
								G->vr_ttk_res[1] = value___;
								QCPP_LEAVE(); return;
							}
							if (indexs___ < 3.0f)
							{
								G->vr_ttk_res[2] = value___;
								QCPP_LEAVE(); return;
							}
							if (indexs___ < 4.0f)
							{
								G->vr_ttk_res[3] = value___;
								QCPP_LEAVE(); return;
							}
						}
						if (indexs___ < 7.0f)
						{
							if (indexs___ < 5.0f)
							{
								G->vr_ttk_res[4] = value___;
								QCPP_LEAVE(); return;
							}
							if (indexs___ < 6.0f)
							{
								G->vr_ttk_res[5] = value___;
								QCPP_LEAVE(); return;
							}
						}
						if (indexs___ < 7.0f)
						{
							G->vr_ttk_res[6] = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 8.0f)
						{
							G->vr_ttk_res[7] = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 9.0f)
						{
							G->vr_ttk_res[8] = value___;
							QCPP_LEAVE(); return;
						}
					}
					if (indexs___ < 14.0f)
					{
						if (indexs___ < 10.0f)
						{
							G->vr_ttk_res[9] = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 11.0f)
						{
							G->vr_ttk_res[10] = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 12.0f)
						{
							G->vr_ttk_res[11] = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 13.0f)
						{
							G->vr_ttk_res[12] = value___;
							QCPP_LEAVE(); return;
						}
					}
					if (indexs___ < 16.0f)
					{
						if (indexs___ < 14.0f)
						{
							G->vr_ttk_res[13] = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 15.0f)
						{
							G->vr_ttk_res[14] = value___;
							QCPP_LEAVE(); return;
						}
					}
					if (indexs___ < 16.0f)
					{
						G->vr_ttk_res[15] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 17.0f)
					{
						G->vr_ttk_res[16] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 18.0f)
					{
						G->vr_ttk_res[17] = value___;
						QCPP_LEAVE(); return;
					}
				}
				if (indexs___ < 28.0f)
				{
					if (indexs___ < 23.0f)
					{
						if (indexs___ < 19.0f)
						{
							G->vr_ttk_res[18] = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 20.0f)
						{
							G->vr_ttk_res[19] = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 21.0f)
						{
							G->vr_ttk_res[20] = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 22.0f)
						{
							G->vr_ttk_res[21] = value___;
							QCPP_LEAVE(); return;
						}
					}
					if (indexs___ < 25.0f)
					{
						if (indexs___ < 23.0f)
						{
							G->vr_ttk_res[22] = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 24.0f)
						{
							G->vr_ttk_res[23] = value___;
							QCPP_LEAVE(); return;
						}
					}
					if (indexs___ < 25.0f)
					{
						G->vr_ttk_res[24] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 26.0f)
					{
						G->vr_ttk_res[25] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 27.0f)
					{
						G->vr_ttk_res[26] = value___;
						QCPP_LEAVE(); return;
					}
				}
				if (indexs___ < 32.0f)
				{
					if (indexs___ < 28.0f)
					{
						G->vr_ttk_res[27] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 29.0f)
					{
						G->vr_ttk_res[28] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 30.0f)
					{
						G->vr_ttk_res[29] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 31.0f)
					{
						G->vr_ttk_res[30] = value___;
						QCPP_LEAVE(); return;
					}
				}
				if (indexs___ < 34.0f)
				{
					if (indexs___ < 32.0f)
					{
						G->vr_ttk_res[31] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 33.0f)
					{
						G->vr_ttk_res[32] = value___;
						QCPP_LEAVE(); return;
					}
				}
				if (indexs___ < 34.0f)
				{
					G->vr_ttk_res[33] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 35.0f)
				{
					G->vr_ttk_res[34] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 36.0f)
				{
					G->vr_ttk_res[35] = value___;
					QCPP_LEAVE(); return;
				}
			}
			if (indexs___ < 55.0f)
			{
				if (indexs___ < 46.0f)
				{
					if (indexs___ < 41.0f)
					{
						if (indexs___ < 37.0f)
						{
							G->vr_ttk_res[36] = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 38.0f)
						{
							G->vr_ttk_res[37] = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 39.0f)
						{
							G->vr_ttk_res[38] = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 40.0f)
						{
							G->vr_ttk_res[39] = value___;
							QCPP_LEAVE(); return;
						}
					}
					if (indexs___ < 43.0f)
					{
						if (indexs___ < 41.0f)
						{
							G->vr_ttk_res[40] = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 42.0f)
						{
							G->vr_ttk_res[41] = value___;
							QCPP_LEAVE(); return;
						}
					}
					if (indexs___ < 43.0f)
					{
						G->vr_ttk_res[42] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 44.0f)
					{
						G->vr_ttk_res[43] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 45.0f)
					{
						G->vr_ttk_res[44] = value___;
						QCPP_LEAVE(); return;
					}
				}
				if (indexs___ < 50.0f)
				{
					if (indexs___ < 46.0f)
					{
						G->vr_ttk_res[45] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 47.0f)
					{
						G->vr_ttk_res[46] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 48.0f)
					{
						G->vr_ttk_res[47] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 49.0f)
					{
						G->vr_ttk_res[48] = value___;
						QCPP_LEAVE(); return;
					}
				}
				if (indexs___ < 52.0f)
				{
					if (indexs___ < 50.0f)
					{
						G->vr_ttk_res[49] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 51.0f)
					{
						G->vr_ttk_res[50] = value___;
						QCPP_LEAVE(); return;
					}
				}
				if (indexs___ < 52.0f)
				{
					G->vr_ttk_res[51] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 53.0f)
				{
					G->vr_ttk_res[52] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 54.0f)
				{
					G->vr_ttk_res[53] = value___;
					QCPP_LEAVE(); return;
				}
			}
			if (indexs___ < 64.0f)
			{
				if (indexs___ < 59.0f)
				{
					if (indexs___ < 55.0f)
					{
						G->vr_ttk_res[54] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 56.0f)
					{
						G->vr_ttk_res[55] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 57.0f)
					{
						G->vr_ttk_res[56] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 58.0f)
					{
						G->vr_ttk_res[57] = value___;
						QCPP_LEAVE(); return;
					}
				}
				if (indexs___ < 61.0f)
				{
					if (indexs___ < 59.0f)
					{
						G->vr_ttk_res[58] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 60.0f)
					{
						G->vr_ttk_res[59] = value___;
						QCPP_LEAVE(); return;
					}
				}
				if (indexs___ < 61.0f)
				{
					G->vr_ttk_res[60] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 62.0f)
				{
					G->vr_ttk_res[61] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 63.0f)
				{
					G->vr_ttk_res[62] = value___;
					QCPP_LEAVE(); return;
				}
			}
			if (indexs___ < 68.0f)
			{
				if (indexs___ < 64.0f)
				{
					G->vr_ttk_res[63] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 65.0f)
				{
					G->vr_ttk_res[64] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 66.0f)
				{
					G->vr_ttk_res[65] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 67.0f)
				{
					G->vr_ttk_res[66] = value___;
					QCPP_LEAVE(); return;
				}
			}
			if (indexs___ < 70.0f)
			{
				if (indexs___ < 68.0f)
				{
					G->vr_ttk_res[67] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 69.0f)
				{
					G->vr_ttk_res[68] = value___;
					QCPP_LEAVE(); return;
				}
			}
			if (indexs___ < 70.0f)
			{
				G->vr_ttk_res[69] = value___;
				QCPP_LEAVE(); return;
			}
			if (indexs___ < 71.0f)
			{
				G->vr_ttk_res[70] = value___;
				QCPP_LEAVE(); return;
			}
			if (indexs___ < 72.0f)
			{
				G->vr_ttk_res[71] = value___;
				QCPP_LEAVE(); return;
			}
		}
	}
	QBUILTIN(qb::error, QSTR(76599, "bounds check failed\n"));
	QCPP_LEAVE(); return;
}


// vr_beastarmour_test.qc:37
int VR_BAT_Ent (float i)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_BAT_Ent, 2);
	// if(i == 0) return vr_bat_e0;
	if (i == 0.0f)
	{
		return G->vr_bat_e0.ofs ();
	}
	// if(i == 1) return vr_bat_e1;
	if (i == 1.0f)
	{
		return G->vr_bat_e1.ofs ();
	}
	// if(i == 2) return vr_bat_e2;
	if (i == 2.0f)
	{
		return G->vr_bat_e2.ofs ();
	}
	// return vr_bat_e3;
	return G->vr_bat_e3.ofs ();
}

// vr_beastarmour_test.qc:48
int VR_BAT_Spawn (int p, float kind, float side, float ahead, float turn)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_BAT_Spawn, 3);
	float t0;
	int oself, g_;
	glm::vec3 ternary, v0;
	// makevectors('0 1 0' * p.angles_y);
	QBUILTIN(qb::makevectors, glm::vec3(0.0f, 1.0f, 0.0f) * E(p)->angles.y);
	// entity oself = self;
	oself = G->self.ofs ();
	// self = spawn();
	G->self = Ent (QBUILTINI(qb::spawn));
	// setorigin(self, p.origin + v_forward * ahead + v_right * side + (kind == 2 ? '0 0 24' : '0 0 8'));
	v0 = E(p)->origin + (G->v_forward * ahead);
	v0 = v0 + (G->v_right * side);
	if (kind == 2.0f)
	{
		ternary = glm::vec3(0.0f, 0.0f, 24.0f);
	}
	else
	{
		ternary = glm::vec3(0.0f, 0.0f, 8.0f);
	}
	QBUILTIN(qb::setorigin, G->self, v0 + ternary);
	// self.angles_y = vectoyaw(p.origin - self.origin) + turn;
	t0 = QBUILTINF(qb::vectoyaw, E(p)->origin - E(G->self)->origin) + turn;
	QSETF(G->self, fld::angles_y, 278028, t0);
	// if(kind == 0) { self.classname = "monster_dog"; monster_dog(); }
	switch (qcpp_case(kind))
	{
	case 0:
		game::self ().set (&qfields::classname, game::Str (QSTR(53519, "monster_dog")));
		qc::monster_dog();
		// else if(kind == 1) { self.classname = "monster_ogre"; monster_ogre(); }
		break;
	case 1:
		game::self ().set (&qfields::classname, game::Str (QSTR(53624, "monster_ogre")));
		qc::monster_ogre();
		// else if(kind == 2) { self.classname = "monster_wizard"; monster_wizard(); }
		break;
	case 2:
		game::self ().set (&qfields::classname, game::Str (QSTR(53633, "monster_wizard")));
		qc::monster_wizard();
		// else if(kind == 4) { self.classname = "monster_shambler"; monster_shambler(); } // (no armour: the drawn-shape check's)
		break;
	case 4:
		game::self ().set (&qfields::classname, game::Str (QSTR(53630, "monster_shambler")));
		qc::monster_shambler();
		// else { self.classname = "monster_demon1"; monster_demon1(); }
		break;
	default:
		game::self ().set (&qfields::classname, game::Str (QSTR(53520, "monster_demon1")));
		qc::monster_demon1();
		// entity g = self;
		break;
	}
	g_ = G->self.ofs ();
	// self = oself;
	G->self = Ent (oself);
	// vr_bat_spawn_health = g.health;
	G->vr_bat_spawn_health = E(g_)->health;
	// g.health = 1000;
	Ent (g_).set (&qfields::health, 1000.0f);
	// return g;
	return g_;
}

// vr_beastarmour_test.qc:68
int VR_BAT_SpawnOwn (int p, float kind, float side, float ahead, float turn)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_BAT_SpawnOwn, 6);
	int g_;
	// entity g = VR_BAT_Spawn(p, kind, side, ahead, turn);
	g_ = qc::VR_BAT_Spawn(p, kind, side, ahead, turn);
	// g.health = vr_bat_spawn_health;
	Ent (g_).set (&qfields::health, G->vr_bat_spawn_health);
	// return g;
	return g_;
}

// vr_beastarmour_test.qc:76
float VR_BAT_Hit (int g_, glm::vec3 at, float d)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_BAT_Hit, 5);
	float h0;
	// float h0 = g.health;
	h0 = E(g_)->health;
	// VR_Hit_SetZone(g, 0, at);
	qc::VR_Hit_SetZone(g_, 0.0f, at);
	// T_Damage(g, world, world, d);
	qc::T_Damage(g_, G->world.ofs (), G->world.ofs (), d);
	// return h0 - g.health;
	return h0 - E(g_)->health;
}

// vr_beastarmour_test.qc:86
float VR_BAT_Slots (float kind)
{
	const FnFrame frame (fnum::VR_BAT_Slots, 2);
	float ternary, ternary_77501, ternary_77502;
	// float(float kind) VR_BAT_Slots = { return kind == 0 ? 975 : kind == 1 ? 4095 : kind == 2 ? 32575 : 1023; };
	if (kind == 0.0f)
	{
		ternary = 975.0f;
		return ternary;
	}
	if (kind == 1.0f)
	{
		ternary_77501 = 4095.0f;
	}
	else
	{
		if (kind == 2.0f)
		{
			ternary_77502 = 32575.0f;
		}
		else
		{
			ternary_77502 = 1023.0f;
		}
		ternary_77501 = ternary_77502;
	}
	ternary = ternary_77501;
	return ternary;
}

// vr_beastarmour_test.qc:87
float VR_BAT_Group (float kind)
{
	const FnFrame frame (fnum::VR_BAT_Group, 2);
	float ternary;
	// float(float kind) VR_BAT_Group = { return kind == 0 ? 257 : 769; };
	if (kind == 0.0f)
	{
		ternary = 257.0f;
		return ternary;
	}
	ternary = 769.0f;
	return ternary;
}

// vr_beastarmour_test.qc:88
float VR_BAT_CuirassWorn (float kind)
{
	const FnFrame frame (fnum::VR_BAT_CuirassWorn, 2);
	float ternary;
	// float(float kind) VR_BAT_CuirassWorn = { return kind == 2 ? 32513 : VR_BAT_Group(kind); };
	if (kind == 2.0f)
	{
		ternary = 32513.0f;
		return ternary;
	}
	ternary = qc::VR_BAT_Group(kind);
	return ternary;
}

// vr_beastarmour_test.qc:90
float VR_BAT_PairB (float kind)
{
	const FnFrame frame (fnum::VR_BAT_PairB, 2);
	float ternary;
	// float(float kind) VR_BAT_PairB = { return kind == 1 ? 8 : 9; };
	if (kind == 1.0f)
	{
		ternary = 8.0f;
		return ternary;
	}
	ternary = 9.0f;
	return ternary;
}

// vr_beastarmour_test.qc:92
float VR_BAT_Frames (float kind)
{
	const FnFrame frame (fnum::VR_BAT_Frames, 2);
	float ternary, ternary_77501, ternary_77502;
	// float(float kind) VR_BAT_Frames = { return kind == 0 ? 86 : kind == 1 ? 149 : kind == 2 ? 55 : 69; };
	if (kind == 0.0f)
	{
		ternary = 86.0f;
		return ternary;
	}
	if (kind == 1.0f)
	{
		ternary_77501 = 149.0f;
	}
	else
	{
		if (kind == 2.0f)
		{
			ternary_77502 = 55.0f;
		}
		else
		{
			ternary_77502 = 69.0f;
		}
		ternary_77501 = ternary_77502;
	}
	ternary = ternary_77501;
	return ternary;
}

// vr_beastarmour_test.qc:96
float VR_BAT_SizeSpread (float i, float first)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_BAT_SizeSpread, 2);
	float k, worst, sz, s0, ternary, t1;
	int e;
	glm::vec3 size;
	// entity e = VR_BAT_Ent(i);
	e = qc::VR_BAT_Ent(i);
	// float k, worst = 0;
	worst = 0.0f;
	// for(k = 0; k < VR_AR_PIECES; k++)
	k = 0.0f;
	for (;;)
	{
		frame.loop (2);
		if (!(k < G->MOVETYPE_BOUNCE_)) break;
		// if(!VR_AgArmor_On(e, k)) continue;
		t1 = qc::VR_AgArmor_On(e, k);
		if (!QI(t1))
		{
			// vector size = limbpiece(e, k, 18);
		}
		else
		{
			size = QBUILTINV(qb::limbpiece, e, k, 18.0f);
			// float sz = size_y;
			sz = size.y;
			// if(first) vr_bat_size0[i * 10 + k] = sz;
			if (first != 0.0f)
			{
				qc::ArraySet_vr_bat_size0((i * 10.0f) + k, sz);
			}
			// float s0 = vr_bat_size0[i * 10 + k];
			s0 = (qc::ArrayGet_vr_bat_size0((i * 10.0f) + k), F(OFS_RETURN));
			// worst = max(worst, s0 > 0 ? fabs(sz - s0) / s0 : 1);
			if (s0 > 0.0f)
			{
				ternary = qbi::fabs(sz - s0) / s0;
			}
			else
			{
				ternary = 1.0f;
			}
			worst = qbi::max_(worst, ternary);
			// }
		}
		k = k + 1.0f;
	}
	// return worst;
	return worst;
}

// vr_beastarmour_test.qc:112
float VR_BAT_FrameA (float kind)
{
	const FnFrame frame (fnum::VR_BAT_FrameA, 2);
	float ternary;
	// float(float kind) VR_BAT_FrameA = { return kind == 0 ? 69 : 0; };
	if (kind == 0.0f)
	{
		ternary = 69.0f;
		return ternary;
	}
	ternary = 0.0f;
	return ternary;
}

// vr_beastarmour_test.qc:114
float VR_BAT_FrameB (float kind)
{
	const FnFrame frame (fnum::VR_BAT_FrameB, 2);
	float ternary, ternary_77501, ternary_77502;
	// float(float kind) VR_BAT_FrameB = { return kind == 0 ? 48 : kind == 1 ? 28 : kind == 2 ? 31 : 54; };
	if (kind == 0.0f)
	{
		ternary = 48.0f;
		return ternary;
	}
	if (kind == 1.0f)
	{
		ternary_77501 = 28.0f;
	}
	else
	{
		if (kind == 2.0f)
		{
			ternary_77502 = 31.0f;
		}
		else
		{
			ternary_77502 = 54.0f;
		}
		ternary_77501 = ternary_77502;
	}
	ternary = ternary_77501;
	return ternary;
}

// vr_beastarmour_test.qc:117
float VR_BAT_Count (int e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_BAT_Count, 2);
	float n, i, t0;
	// float n = 0;
	n = 0.0f;
	// for(i = 0; i < VR_AR_PIECES; i++)
	i = 0.0f;
	for (;;)
	{
		frame.loop (2);
		if (!(i < G->MOVETYPE_BOUNCE_)) break;
		// n = n + ((e.vr_ar_mask & VR_AgArmor_Bit(i)) != 0);
		t0 = E(e)->vr_ar_mask;
		t0 = (float)((int)t0 & (int)qc::VR_AgArmor_Bit(i));
		n = n + (t0 != 0.0f);
		// }
		i = i + 1.0f;
	}
	// return n;
	return n;
}

// vr_beastarmour_test.qc:129
glm::vec3 VR_BAT_LimbAt (int e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_BAT_LimbAt, 1);
	float i;
	bool t0;
	// for(i = 2; i < 8; i++)
	i = 2.0f;
	for (;;)
	{
		frame.loop (2);
		if (!(i < 8.0f)) break;
		// if(VR_AgArmor_On(e, i)) return limbpiece(e, i, 10) - e.origin;
		t0 = qc::VR_AgArmor_On(e, i) != 0.0f;
		if (t0)
		{
			QBUILTIN(qb::limbpiece, e, i, 10.0f);
			return QV(OFS_RETURN) - E(e)->origin;
		}
		// }
		i = i + 1.0f;
	}
	// return '0 0 0';
	return glm::vec3(0.0f, 0.0f, 0.0f);
}

// vr_beastarmour_test.qc:139
void VR_BAT_RecordA (float i, int e, float kind)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_BAT_RecordA, 2);
	float gap;
	glm::vec3 at, v0;
	// vector at = VR_BAT_LimbAt(e);
	at = qc::VR_BAT_LimbAt(e);
	// float gap = vlen(limbpiece(e, 0, 10) - limbpiece(e, VR_BAT_PairB(kind), 10));
	QBUILTIN(qb::limbpiece, e, 0.0f, 10.0f);
	v0 = QV(OFS_RETURN);
	F(OFS_RETURN) = qc::VR_BAT_PairB(kind);
	gap = qbi::vlen(v0 - QBUILTINV(qb::limbpiece, e, F(OFS_RETURN), 10.0f));
	// if(i == 0) { vr_bat_was0 = at; vr_bat_gap0 = gap; }
	if (i == 0.0f)
	{
		G->vr_bat_was0 = at;
		G->vr_bat_gap0 = gap;
		// };
		return;
	}
	// else if(i == 1) { vr_bat_was1 = at; vr_bat_gap1 = gap; }
	if (i == 1.0f)
	{
		G->vr_bat_was1 = at;
		G->vr_bat_gap1 = gap;
		// };
		return;
	}
	// else if(i == 2) { vr_bat_was2 = at; vr_bat_gap2 = gap; }
	if (i == 2.0f)
	{
		G->vr_bat_was2 = at;
		G->vr_bat_gap2 = gap;
		// };
		return;
	}
	// else { vr_bat_was3 = at; vr_bat_gap3 = gap; }
	G->vr_bat_was3 = at;
	G->vr_bat_gap3 = gap;
	// };
}

// vr_beastarmour_test.qc:155
float VR_BAT_BreakPart (int e, float b)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_BAT_BreakPart, 4);
	float met, k, made;
	glm::vec3 at, out, ternary, ternary_77512, ternary_77515;
	// vector at = limbpiece(e, b, 10);
	at = QBUILTINV(qb::limbpiece, e, b, 10.0f);
	// vector out = normalize(at - (e.absmin + e.absmax) * 0.5);
	out = qbi::normalize(at - ((E(e)->absmin + E(e)->absmax) * 0.5f));
	// makevectors('0 1 0' * e.angles_y);
	QBUILTIN(qb::makevectors, glm::vec3(0.0f, 1.0f, 0.0f) * E(e)->angles.y);
	// float met = ragdollbone(e, at, QVR_ARMOR_SHOT, -out);
	met = QBUILTINF(qb::ragdollbone, e, at, G->QVR_ARMOR_SHOT_, glm::vec3(0.0f, 0.0f, 0.0f) - out);
	// for(k = 0; k < 4 && met != b; k++)
	k = 0.0f;
	for (;;)
	{
		frame.loop (4);
		if (!((k < 4.0f) && (met != b))) break;
		// out = k == 0 ? v_right : k == 1 ? -v_right : k == 2 ? -v_forward : '0 0 -1';
		if (k == 0.0f)
		{
			ternary = G->v_right;
		}
		else
		{
			if (k == 1.0f)
			{
				ternary_77512 = glm::vec3(0.0f, 0.0f, 0.0f) - G->v_right;
			}
			else
			{
				if (k == 2.0f)
				{
					ternary_77515 = glm::vec3(0.0f, 0.0f, 0.0f) - G->v_forward;
				}
				else
				{
					ternary_77515 = glm::vec3(0.0f, 0.0f, -1.0f);
				}
				ternary_77512 = ternary_77515;
			}
			ternary = ternary_77512;
		}
		out = ternary;
		// met = ragdollbone(e, at, QVR_ARMOR_SHOT, -out);
		met = QBUILTINF(qb::ragdollbone, e, at, G->QVR_ARMOR_SHOT_, glm::vec3(0.0f, 0.0f, 0.0f) - out);
		// }
		k = k + 1.0f;
	}
	// float made = vr_ar_debris_made;
	made = G->vr_ar_debris_made;
	// VR_AgArmor_Shot(e, at, -out);
	qc::VR_AgArmor_Shot(e, at, glm::vec3(0.0f, 0.0f, 0.0f) - out);
	// vr_bat_took = VR_BAT_Hit(e, at, 400);
	G->vr_bat_took = qc::VR_BAT_Hit(e, at, 400.0f);
	// vr_bat_debris = vr_ar_debris_made - made;
	G->vr_bat_debris = G->vr_ar_debris_made - made;
	// e.health = 1000;
	Ent (e).set (&qfields::health, 1000.0f);
	// return met;
	return met;
}

// vr_beastarmour_test.qc:175
void VR_BAT_PartsAlone (int e, float kind)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_BAT_PartsAlone, 4);
	float t1 = F(77519); // (read before written on a path: the VM's slot)
	float b, j, slots, owner, pieces, split, partOf, ternary, whole, mask0, met, others, tail, m13, d13, left13, m11, t0;
	glm::vec3 v0;
	// float slots = ragdollbone(e, '0 0 0', QVR_ARMOR_BEAST);
	slots = QBUILTINF(qb::ragdollbone, e, glm::vec3(0.0f, 0.0f, 0.0f), G->QVR_ARMOR_BEAST_);
	// for(b = VR_AR_PIECES; b < VR_AR_SLOTS; b++)
	b = G->MOVETYPE_BOUNCE_;
	for (;;)
	{
		frame.loop (2);
		if (!(b < G->VR_GRAB_AMMO_POUCH_)) break;
		// if(!(slots & VR_AgArmor_Bit(b)))
		t0 = (float)((int)slots & (int)qc::VR_AgArmor_Bit(b));
		if (!QI(t0))
		{
			// continue;
			// VR_AgArmor_Give(e, 2, 1023);
		}
		else
		{
			qc::VR_AgArmor_Give(e, 2.0f, 1023.0f);
			// float owner = ragdollbone(e, [4, b, 0], QVR_ARMOR_BEAST);
			v0.x = 4.0f;
			v0.y = b;
			v0.z = 0.0f;
			owner = QBUILTINF(qb::ragdollbone, e, v0, G->QVR_ARMOR_BEAST_);
			// float pieces = ragdollbone(e, [3, b, 0], QVR_ARMOR_BEAST);
			v0.x = 3.0f;
			v0.y = b;
			v0.z = 0.0f;
			pieces = QBUILTINF(qb::ragdollbone, e, v0, G->QVR_ARMOR_BEAST_);
			// float split = VR_AgArmor_FullOf(e, owner);
			split = qc::VR_AgArmor_FullOf(e, owner);
			// for(j = VR_AR_PIECES; j < VR_AR_SLOTS; j++)
			j = G->MOVETYPE_BOUNCE_;
			for (;;)
			{
				frame.loop (2);
				if (!(j < G->VR_GRAB_AMMO_POUCH_)) break;
				// float partOf = (slots & VR_AgArmor_Bit(j)) && (ragdollbone(e, [4, j, 0], QVR_ARMOR_BEAST) == owner);
				t0 = (float)((int)slots & (int)qc::VR_AgArmor_Bit(j));
				t1 = t0 != 0.0f;
				if (QI(t1))
				{
					v0.x = 4.0f;
					v0.y = j;
					v0.z = 0.0f;
					t1 = QBUILTINF(qb::ragdollbone, e, v0, G->QVR_ARMOR_BEAST_) == owner;
				}
				partOf = t0 && t1;
				// split = split + (partOf ? VR_AgArmor_FullOf(e, j) : 0);
				if (partOf != 0.0f)
				{
					t0 = qc::VR_AgArmor_FullOf(e, j);
					ternary = t0;
				}
				else
				{
					ternary = 0.0f;
				}
				split = split + ternary;
				// }
				j = j + 1.0f;
			}
			// float whole = rint(VR_AgArmor_Full(2, owner) * VR_AgArmor_PoolScale(e));
			F(OFS_RETURN) = qc::VR_AgArmor_Full(2.0f, owner);
			t0 = F(OFS_RETURN);
			whole = qbi::rint(t0 * qc::VR_AgArmor_PoolScale(e));
			// VR_Test_Check(owner >= 0 && VR_AgArmor_On(e, b) && e.vr_ar_hp[b] == VR_AgArmor_FullOf(e, b) && fabs(split - whole) <= 2 && pieces == 1,
			t0 = owner >= 0.0f;
			if (QI(t0))
			{
				F(OFS_RETURN) = qc::VR_AgArmor_On(e, b);
			}
			t0 = t0 && F(OFS_RETURN);
			if (QI(t0))
			{
				t1 = QCPP_LOADF(e, (qc::ArrayGet_vr_ar_hp(b), I(OFS_RETURN)));
				t1 = t1 == qc::VR_AgArmor_FullOf(e, b);
			}
			t0 = (t0 && t1) && qbi::fabs(split - whole) <= 2.0f;
			t1 = pieces == 1.0f;
			t0 = t0 && t1;
			// pieces, e.vr_ar_hp[b], split, whole));
			qc::ArrayGet_vr_ar_hp(b);
			QBUILTIN(qb::sprintf, QSTR(58929, "%s: part %g (with slot %g, %g pieces: 1) worn, its pool %g; ..."), E(e)->classname.bits (), b, owner, pieces, QCPP_LOADF(e, I(OFS_RETURN)), split, whole);
			qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
			// float mask0 = e.vr_ar_mask;
			mask0 = E(e)->vr_ar_mask;
			// float met = VR_BAT_BreakPart(e, b);
			met = qc::VR_BAT_BreakPart(e, b);
			// float others = mask0 - VR_AgArmor_Bit(b);
			others = mask0 - qc::VR_AgArmor_Bit(b);
			// VR_Test_Check(met == b && e.vr_ar_mask == others && vr_bat_took == 0 && vr_bat_debris == pieces,
			t0 = met == b && E(e)->vr_ar_mask == others;
			t0 = t0 && (G->vr_bat_took == 0.0f);
			t1 = G->vr_bat_debris == pieces;
			t0 = t0 && t1;
			// e.vr_ar_mask, vr_bat_took, vr_bat_debris, pieces));
			QBUILTIN(qb::sprintf, QSTR(58930, "%s: part %g alone broke (a shot met %g; pieces left %g, took..."), E(e)->classname.bits (), b, met, E(e)->vr_ar_mask, G->vr_bat_took, G->vr_bat_debris, pieces);
			qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
			// }
		}
		b = b + 1.0f;
	}
	// if(kind == 2)
	if (kind == 2.0f)
	{
		// VR_AgArmor_Give(e, 2, 1023);
		qc::VR_AgArmor_Give(e, 2.0f, 1023.0f);
		// float tail = 2048 + 4096 + 8192 + 16384;
		tail = 30720.0f;
		// float m13 = VR_BAT_BreakPart(e, 13);
		m13 = qc::VR_BAT_BreakPart(e, 13.0f);
		// float d13 = vr_bat_debris;
		d13 = G->vr_bat_debris;
		// float left13 = e.vr_ar_mask & tail;
		left13 = (float)((int)E(e)->vr_ar_mask & (int)tail);
		// float m11 = VR_BAT_BreakPart(e, 11);
		m11 = qc::VR_BAT_BreakPart(e, 11.0f);
		// VR_Test_Check(m13 == 13 && d13 == 1 && left13 == tail - 8192 && m11 == 11 && vr_bat_debris == 1 &&
		t1 = d13 == 1.0f;
		t0 = ((m13 == 13.0f) && t1) && left13 == (tail - 8192.0f);
		t0 = t0 && (m11 == 11.0f);
		t1 = G->vr_bat_debris == 1.0f;
		t0 = t0 && t1;
		if (QI(t0))
		{
			// (e.vr_ar_mask & tail) == 4096 + 16384 && VR_AgArmor_On(e, 8) && VR_AgArmor_On(e, 10),
			t1 = (float)((int)E(e)->vr_ar_mask & (int)tail) == 20480.0f;
		}
		t0 = ((t0 && t1) && qc::VR_AgArmor_On(e, 8.0f)) && qc::VR_AgArmor_On(e, 10.0f);
		// m13, d13, left13, m11, vr_bat_debris, e.vr_ar_mask & tail));
		QBUILTIN(qb::sprintf, QSTR(58933, "scrag: tail3 broke first (met %g, debris %g, tail left %g), ..."), m13, d13, left13, m11, G->vr_bat_debris, (float)((int)E(e)->vr_ar_mask & (int)tail));
		qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
	}
	// VR_AgArmor_Give(e, 2, 1023);
	qc::VR_AgArmor_Give(e, 2.0f, 1023.0f);
	// };
}

// vr_beastarmour_test.qc:228
void VR_BAT_TailCutPrepare ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_BAT_TailCutPrepare, 5);
	float type4;
	int e;
	// entity e = vr_bat_cut;
	e = G->vr_bat_cut.ofs ();
	// VR_AgArmor_Give(e, 2, 1023);
	qc::VR_AgArmor_Give(e, 2.0f, 1023.0f);
	// e.health = 2;
	Ent (e).set (&qfields::health, 2.0f);
	// e.think = SUB_Null;
	Ent (e).set (&qfields::think, G->SUB_Null);
	// float type4 = e.vr_ar_type;
	type4 = E(e)->vr_ar_type;
	// e.vr_ar_type = 0; // (the killing blow past its plates)
	Ent (e).set (&qfields::vr_ar_type, 0.0f);
	// T_Damage(e, world, world, 5);
	qc::T_Damage(e, G->world.ofs (), G->world.ofs (), 5.0f);
	// e.vr_ar_type = type4;
	Ent (e).set (&qfields::vr_ar_type, type4);
	// };
}

// vr_beastarmour_test.qc:239
void VR_BAT_TailCut (int p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_BAT_TailCut, 5);
	float b, j, limbs, joint, most, takes, n, ternary, on, cutBits, takes2, ternary_77512, hit, ternary_77514, mask0, made, cut, t0, t1;
	int e;
	glm::vec3 v0;
	// entity e = vr_bat_cut;
	e = G->vr_bat_cut.ofs ();
	// vr_bat_cut = world;
	G->vr_bat_cut = G->world;
	// float limbs = ragdolllimbs(e, 0);
	limbs = QBUILTINF(qb::ragdolllimbs, e, 0.0f);
	// float joint = -1, most = 0;
	joint = -1.0f;
	most = 0.0f;
	// for(j = 0; j < 24; j++)
	j = 0.0f;
	for (;;)
	{
		frame.loop (2);
		if (!(j < 24.0f)) break;
		// if(!(limbs & VR_AgArmor_Bit(j)))
		t0 = (float)((int)limbs & (int)qc::VR_AgArmor_Bit(j));
		if (!QI(t0))
		{
			// continue;
			// float takes = ragdolllimbs(e, 4, j);
		}
		else
		{
			takes = QBUILTINF(qb::ragdolllimbs, e, 4.0f, j);
			// float n = 0;
			n = 0.0f;
			// for(b = 11; b < 15; b++)
			b = 11.0f;
			for (;;)
			{
				frame.loop (2);
				if (!(b < 15.0f)) break;
				// n = n + ((ragdollbone(e, [b, 0, 0], QVR_ARMOR_PIECE_BONES) & takes) != 0);
				t0 = (float)((int)QBUILTINF(qb::ragdollbone, e, glm::vec3(1.0f, 0.0f, 0.0f) * b, G->QVR_ARMOR_PIECE_BONES_) & (int)takes);
				n = n + (t0 != 0.0f);
				// }
				b = b + 1.0f;
			}
			// joint = n > most ? j : joint;
			if (n > most)
			{
				ternary = j;
			}
			else
			{
				ternary = joint;
			}
			joint = ternary;
			// most = max(most, n);
			most = qbi::max_(most, n);
			// }
		}
		j = j + 1.0f;
	}
	// VR_AgArmor_Break(e, 14);
	qc::VR_AgArmor_Break(e, 14.0f);
	// float on = 0, cutBits = 0;
	on = 0.0f;
	cutBits = 0.0f;
	// float takes2 = joint >= 0 ? ragdolllimbs(e, 4, joint) : 0;
	if (joint >= 0.0f)
	{
		t0 = QBUILTINF(qb::ragdolllimbs, e, 4.0f, joint);
		ternary_77512 = t0;
	}
	else
	{
		ternary_77512 = 0.0f;
	}
	takes2 = ternary_77512;
	// for(b = 11; b < 15; b++)
	b = 11.0f;
	for (;;)
	{
		frame.loop (2);
		if (!(b < 15.0f)) break;
		// float hit = VR_AgArmor_On(e, b) && (ragdollbone(e, [b, 0, 0], QVR_ARMOR_PIECE_BONES) & takes2);
		t0 = qc::VR_AgArmor_On(e, b);
		t1 = t0 != 0.0f;
		if (QI(t1))
		{
			t1 = (float)((int)QBUILTINF(qb::ragdollbone, e, glm::vec3(1.0f, 0.0f, 0.0f) * b, G->QVR_ARMOR_PIECE_BONES_) & (int)takes2);
		}
		hit = t0 && t1;
		// on = on + hit;
		on = on + hit;
		// cutBits = cutBits + (hit ? VR_AgArmor_Bit(b) : 0);
		if (hit != 0.0f)
		{
			t0 = qc::VR_AgArmor_Bit(b);
			ternary_77514 = t0;
		}
		else
		{
			ternary_77514 = 0.0f;
		}
		cutBits = cutBits + ternary_77514;
		// }
		b = b + 1.0f;
	}
	// float mask0 = e.vr_ar_mask;
	mask0 = E(e)->vr_ar_mask;
	// float made = vr_ar_debris_made;
	made = G->vr_ar_debris_made;
	// float cut = joint >= 0 && VR_Limb_Cut(e, p, normalize(e.origin - p.origin) * 200, QVR_DECAP_SWING, joint, FALSE);
	t0 = joint >= 0.0f;
	if (QI(t0))
	{
		v0 = qbi::normalize(E(e)->origin - E(p)->origin) * 200.0f;
		F(OFS_RETURN) = qc::VR_Limb_Cut(e, p, v0, G->TRUE_, joint, G->cVR_OffHand);
	}
	cut = t0 && F(OFS_RETURN);
	// VR_Test_Check(cut && most == 4 && on == 3 && vr_ar_debris_made - made == on && e.vr_ar_mask == mask0 - cutBits,
	t1 = on == 3.0f;
	t0 = (cut && (most == 4.0f)) && t1;
	if (QI(t0))
	{
		t1 = (G->vr_ar_debris_made - made) == on;
	}
	t0 = (t0 && t1) && E(e)->vr_ar_mask == (mask0 - cutBits);
	// joint, cut, most, vr_ar_debris_made - made, on, mask0, e.vr_ar_mask));
	QBUILTIN(qb::sprintf, QSTR(58934, "scrag: the cut at joint %g (cut %g; takes %g of the 4 segmen..."), joint, cut, most, G->vr_ar_debris_made - made, on, mask0, E(e)->vr_ar_mask);
	qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
	// remove(e);
	QBUILTIN(qb::remove, e);
	// };
}

// vr_beastarmour_test.qc:280
void VR_BAT_Frame (float req)
{
	QCPP_ENTERF(4091, 4);
	float i, ternary, ternary_77504, tier, ternary_77506, sl, gr, sp, ternary_77511, ternary_77515, want, heard, drawn, parts, ents, gap0, ternary_77534, ternary_77535, ternary_77536, moved, gap, k, met, turn, ternary_77548, near_, d, type, mask, bare, made, s0, s1, sk, type4, drawn4, t0;
	int p, e, m, t1;
	glm::vec3 sc, was, ternary_77524, ternary_77527, ternary_77530, at, out, pc, died, ternary_77565, pc4, v0;
	// entity p = VR_Player();
	p = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53483, "player"));
	// if(req >= 16)
	if (req >= 16.0f)
	{
		// p.flags = p.flags | FL_NOTARGET;
		QSETF(p, fld::flags, 278707, (float)((int)E(p)->flags | (int)G->VR_HANDGUARD_MAIN_));
		// if(req == 16)
		if (req == 16.0f)
		{
			// VR_AgArmor_Give(VR_BAT_SpawnOwn(p, 0, -84, 150, 0), 1, 1023);
			qc::VR_AgArmor_Give(QI(QF(qc::VR_BAT_SpawnOwn(p, 0.0f, -84.0f, 150.0f, 0.0f))), 1.0f, 1023.0f);
			// VR_AgArmor_Give(VR_BAT_SpawnOwn(p, 1, -28, 170, 0), 2, 1023);
			qc::VR_AgArmor_Give(QI(QF(qc::VR_BAT_SpawnOwn(p, 1.0f, -28.0f, 170.0f, 0.0f))), 2.0f, 1023.0f);
			// VR_AgArmor_Give(VR_BAT_SpawnOwn(p, 2, 28, 150, 0), 3, 1023);
			qc::VR_AgArmor_Give(QI(QF(qc::VR_BAT_SpawnOwn(p, 2.0f, 28.0f, 150.0f, 0.0f))), 3.0f, 1023.0f);
			// VR_AgArmor_Give(VR_BAT_SpawnOwn(p, 3, 84, 170, 0), 2, 1023);
			qc::VR_AgArmor_Give(QI(QF(qc::VR_BAT_SpawnOwn(p, 3.0f, 84.0f, 170.0f, 0.0f))), 2.0f, 1023.0f);
			// return;
			QCPP_LEAVE(); return;
		}
		// if(vr_bat_render)
		if (G->vr_bat_render)
		{
			// remove(vr_bat_render); // (the one before: one at a time, for a row of renders)
			QBUILTIN(qb::remove, G->vr_bat_render);
		}
		// vr_bat_render = VR_BAT_SpawnOwn(p, req - 17, 0, req == 19 ? 100 : req == 18 ? 150 : 130, 35);
		t0 = req - 17.0f;
		if (req == 19.0f)
		{
			ternary = 100.0f;
		}
		else
		{
			if (req == 18.0f)
			{
				ternary_77504 = 150.0f;
			}
			else
			{
				ternary_77504 = 130.0f;
			}
			ternary = ternary_77504;
		}
		G->vr_bat_render = Ent (qc::VR_BAT_SpawnOwn(p, t0, 0.0f, ternary, 35.0f));
		// float tier = cvar_hget(cvarh_temp1); // (temp1 1-3: that tier, else yellow)
		tier = qbi::cvar_hget(G->cvarh_temp1);
		// VR_AgArmor_Give(vr_bat_render, (tier >= 1 && tier <= 3) ? tier : 2, 1023);
		if ((tier >= 1.0f) && (tier <= 3.0f))
		{
			ternary_77506 = tier;
		}
		else
		{
			ternary_77506 = 2.0f;
		}
		qc::VR_AgArmor_Give(G->vr_bat_render.ofs (), ternary_77506, 1023.0f);
		// return;
		QCPP_LEAVE(); return;
	}
	// if(req == 15)
	if (req == 15.0f)
	{
		// VR_Test_BeginFlags("beastarmour test", VR_TEST_LOUD);
		qc::VR_Test_BeginFlags(QSTR(58936, "beastarmour test"), G->TRUE_);
		// vr_bat_busy = TRUE;
		G->vr_bat_busy = G->TRUE_;
		// vr_bat_rule = cvar_hget(cvarh_vr_agarmor_rule);
		G->vr_bat_rule = qbi::cvar_hget(G->cvarh_vr_agarmor_rule);
		// vr_bat_spreadd = 0;
		G->vr_bat_spreadd = 0.0f;
		// p.flags = p.flags | FL_NOTARGET;
		QSETF(p, fld::flags, 278800, (float)((int)E(p)->flags | (int)G->VR_HANDGUARD_MAIN_));
		// vr_bat_e0 = VR_BAT_Spawn(p, 0, -96, 170, 0);
		G->vr_bat_e0 = Ent (qc::VR_BAT_Spawn(p, 0.0f, -96.0f, 170.0f, 0.0f));
		// vr_bat_e1 = VR_BAT_Spawn(p, 1, -32, 190, 0);
		G->vr_bat_e1 = Ent (qc::VR_BAT_Spawn(p, 1.0f, -32.0f, 190.0f, 0.0f));
		// vr_bat_e2 = VR_BAT_Spawn(p, 2, 32, 170, 0);
		G->vr_bat_e2 = Ent (qc::VR_BAT_Spawn(p, 2.0f, 32.0f, 170.0f, 0.0f));
		// vr_bat_e3 = VR_BAT_Spawn(p, 3, 96, 190, 0);
		G->vr_bat_e3 = Ent (qc::VR_BAT_Spawn(p, 3.0f, 96.0f, 190.0f, 0.0f));
		// vr_bat_cut = VR_BAT_Spawn(p, 2, 0, 100, 0);// (scragtail's tail cut: bare until then, settled with the others)
		G->vr_bat_cut = Ent (qc::VR_BAT_Spawn(p, 2.0f, 0.0f, 100.0f, 0.0f));
		// vr_bat_state = 1;
		G->vr_bat_state = 1.0f;
		// vr_bat_wait = time + 0.8; // (their start_go: up to half a second's spread)
		G->vr_bat_wait = G->time + 0.800000012f;
		// vr_bat_until = time + 20;
		G->vr_bat_until = G->time + 20.0f;
		// return;
		QCPP_LEAVE(); return;
	}
	// if(time > vr_bat_until)
	if (G->time > G->vr_bat_until)
	{
		// VR_Test_Check(FALSE, sprintf("timed out in state %g", vr_bat_state));
		QBUILTIN(qb::sprintf, QSTR(58939, "timed out in state %g"), G->vr_bat_state);
		qc::VR_Test_Check(G->cVR_OffHand, QI(F(OFS_RETURN)));
		// vr_bat_state = 9;
		G->vr_bat_state = 9.0f;
	}
	// if(vr_bat_state == 4)
	if (G->vr_bat_state == 4.0f)
	{
		// for(i = 0; i < 2; i++)
		i = 0.0f;
		for (;;)
		{
			QCPP_LOOP(2);
			if (!(i < 2.0f)) break;
			// vr_bat_spreadd = max(vr_bat_spreadd, VR_BAT_SizeSpread(i, FALSE));
			F(OFS_RETURN) = qc::VR_BAT_SizeSpread(i, G->cVR_OffHand);
			G->vr_bat_spreadd = qbi::max_(G->vr_bat_spreadd, F(OFS_RETURN));
			// }
			i = i + 1.0f;
		}
	}
	// if(time < vr_bat_wait && vr_bat_state != 9)
	t1 = QI(G->vr_bat_state != 9.0f);
	if ((G->time < G->vr_bat_wait) && QF(t1))
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// if(vr_bat_state == 1)
	if (G->vr_bat_state == 1.0f)
	{
		// for(i = 0; i < 4; i++)
		i = 0.0f;
		for (;;)
		{
			QCPP_LOOP(2);
			if (!(i < 4.0f)) break;
			// e = VR_BAT_Ent(i);
			e = qc::VR_BAT_Ent(i);
			// float sl = ragdollbone(e, '0 0 0', QVR_ARMOR_BEAST);
			sl = QBUILTINF(qb::ragdollbone, e, glm::vec3(0.0f, 0.0f, 0.0f), G->QVR_ARMOR_BEAST_);
			// float gr = ragdollbone(e, '1 0 0', QVR_ARMOR_BEAST);
			gr = QBUILTINF(qb::ragdollbone, e, glm::vec3(1.0f, 0.0f, 0.0f), G->QVR_ARMOR_BEAST_);
			// VR_Test_Check(sl == VR_BAT_Slots(i) && gr == VR_BAT_Group(i), sprintf("%s: slots %g (%g), cuirass group %g (%g)",
			t0 = sl == qc::VR_BAT_Slots(i);
			if (QI(t0))
			{
				t1 = QI(gr == qc::VR_BAT_Group(i));
			}
			t0 = t0 && QF(t1);
			// e.classname, sl, VR_BAT_Slots(i), gr, VR_BAT_Group(i)));
			F(OFS_RETURN) = qc::VR_BAT_Slots(i);
			t1 = QI(F(OFS_RETURN));
			F(OFS_RETURN) = qc::VR_BAT_Group(i);
			QBUILTIN(qb::sprintf, QSTR(58940, "%s: slots %g (%g), cuirass group %g (%g)"), E(e)->classname.bits (), sl, t1, gr, F(OFS_RETURN));
			qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
			// VR_AgArmor_Give(e, 2, 1);
			qc::VR_AgArmor_Give(e, 2.0f, 1.0f);
			// VR_Test_Check(e.vr_ar_mask == VR_BAT_CuirassWorn(i), sprintf("%s: the cuirass alone gives its group (%g)", e.classname, e.vr_ar_mask));
			t0 = E(e)->vr_ar_mask;
			t0 = t0 == qc::VR_BAT_CuirassWorn(i);
			QBUILTIN(qb::sprintf, QSTR(58941, "%s: the cuirass alone gives its group (%g)"), E(e)->classname.bits (), E(e)->vr_ar_mask);
			qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
			// VR_AgArmor_Give(e, 2, 1023);
			qc::VR_AgArmor_Give(e, 2.0f, 1023.0f);
			// VR_Test_Check(e.vr_ar_mask == VR_BAT_Slots(i) && e.vr_ar_hp[0] == VR_AgArmor_FullOf(e, 0),
			t0 = E(e)->vr_ar_mask;
			t0 = t0 == qc::VR_BAT_Slots(i);
			if (QI(t0))
			{
				t1 = QI(E(e)->vr_ar_hp_0_);
				t1 = QI(QF(t1) == qc::VR_AgArmor_FullOf(e, 0.0f));
			}
			t0 = t0 && QF(t1);
			// sprintf("%s: a full set is its own pieces (%g), the cuirass's pool %g", e.classname, e.vr_ar_mask, e.vr_ar_hp[0]));
			QBUILTIN(qb::sprintf, QSTR(58942, "%s: a full set is its own pieces (%g), the cuirass's pool %g"), E(e)->classname.bits (), E(e)->vr_ar_mask, E(e)->vr_ar_hp_0_);
			qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
			// string m = VR_AgArmor_Model(e, 0);
			m = qc::VR_AgArmor_Model(e, 0.0f);
			// VR_Test_Check(m != "" && (VR_AgArmor_Model(e, 4) == "") == (i == 0), sprintf("%s: its cuirass's model %s", e.classname, m));
			t0 = QCPP_SNE(m, QSTR(53425, ""));
			if (QI(t0))
			{
				t1 = QI(QCPP_SEQ(qc::VR_AgArmor_Model(e, 4.0f), QSTR(53425, "")));
				t1 = QI(QF(t1) == (i == 0.0f));
			}
			t0 = t0 && QF(t1);
			QBUILTIN(qb::sprintf, QSTR(58943, "%s: its cuirass's model %s"), E(e)->classname.bits (), m);
			qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
			// e.nextthink = time + 60; // (frozen: its frames are the test's)
			t1 = QCPP_ADDRESS(e, fld::nextthink, 278969);
			QCPP_STOREP(t1, QI(G->time + 60.0f));
			// e.think = SUB_Null;
			QSETI(e, fld::think, 278971, G->SUB_Null);
			// e.frame = 0;
			QSETF(e, fld::frame, 278973, 0.0f);
			// }
			i = i + 1.0f;
		}
		// vr_bat_e2.scale = 1.25;
		QSETF(G->vr_bat_e2, fld::scale, 278977, 1.25f);
		// vr_bat_sweep = 0;
		G->vr_bat_sweep = 0.0f;
		// vr_bat_state = 5;
		G->vr_bat_state = 5.0f;
		// return;
		QCPP_LEAVE(); return;
	}
	// if(vr_bat_state == 5)
	if (G->vr_bat_state == 5.0f)
	{
		// for(i = 0; i < 4; i++)
		i = 0.0f;
		for (;;)
		{
			QCPP_LOOP(2);
			if (!(i < 4.0f)) break;
			// e = VR_BAT_Ent(i);
			e = qc::VR_BAT_Ent(i);
			// float sp = VR_BAT_SizeSpread(i, vr_bat_sweep == 0);
			sp = qc::VR_BAT_SizeSpread(i, float(G->vr_bat_sweep == 0.0f));
			// vr_bat_spread[i] = vr_bat_sweep == 0 ? 0 : max(vr_bat_spread[i], sp);
			if (G->vr_bat_sweep == 0.0f)
			{
				ternary_77511 = 0.0f;
			}
			else
			{
				ternary_77511 = qbi::max_((qc::ArrayGet_vr_bat_spread(i), F(OFS_RETURN)), sp);
			}
			qc::ArraySet_vr_bat_spread(i, ternary_77511);
			// e.frame = min(vr_bat_sweep, VR_BAT_Frames(i) - 1);
			t0 = qc::VR_BAT_Frames(i) - 1.0f;
			F(OFS_RETURN) = qbi::min_(G->vr_bat_sweep, t0);
			QSETF(e, fld::frame, 279014, F(OFS_RETURN));
			// }
			i = i + 1.0f;
		}
		// vr_bat_sweep = vr_bat_sweep + 1;
		G->vr_bat_sweep = G->vr_bat_sweep + 1.0f;
		// if(vr_bat_sweep <= VR_BAT_Frames(1)) return;
		F(OFS_RETURN) = qc::VR_BAT_Frames(1.0f);
		if (G->vr_bat_sweep <= F(OFS_RETURN))
		{
			QCPP_LEAVE(); return;
		}
		// for(i = 0; i < 4; i++)
		i = 0.0f;
		for (;;)
		{
			QCPP_LOOP(2);
			if (!(i < 4.0f)) break;
			// e = VR_BAT_Ent(i);
			e = qc::VR_BAT_Ent(i);
			// vector sc = limbpiece(e, 0, 18);
			sc = QBUILTINV(qb::limbpiece, e, 0.0f, 18.0f);
			// VR_Test_Check(vr_bat_spread[i] < 0.01 && fabs(sc_x - (i == 2 ? 1.25 : 1)) < 0.01,
			t0 = (qc::ArrayGet_vr_bat_spread(i), F(OFS_RETURN)) < 0.00999999978f;
			if (QI(t0))
			{
				if (i == 2.0f)
				{
					ternary_77515 = 1.25f;
				}
				else
				{
					ternary_77515 = 1.0f;
				}
				t1 = QI(qbi::fabs(sc.x - ternary_77515) < 0.00999999978f);
			}
			t0 = t0 && QF(t1);
			// VR_BAT_Frames(i), vr_bat_spread[i], sc_x));
			F(OFS_RETURN) = qc::VR_BAT_Frames(i);
			t1 = QI(F(OFS_RETURN));
			qc::ArrayGet_vr_bat_spread(i);
			QBUILTIN(qb::sprintf, QSTR(58946, "%s: its pieces keep their size through all %g frames (straye..."), E(e)->classname.bits (), t1, F(OFS_RETURN), sc.x);
			qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
			// e.frame = VR_BAT_FrameA(i);
			F(OFS_RETURN) = qc::VR_BAT_FrameA(i);
			QSETF(e, fld::frame, 279064, F(OFS_RETURN));
			// }
			i = i + 1.0f;
		}
		// vr_bat_e2.scale = 0;
		QSETF(G->vr_bat_e2, fld::scale, 279068, 0.0f);
		// vr_bat_state = 2;
		G->vr_bat_state = 2.0f;
		// vr_bat_wait = time + 0.4; // (the client told, the frame's lerp done)
		G->vr_bat_wait = G->time + 0.400000006f;
		// return;
		QCPP_LEAVE(); return;
	}
	// if(vr_bat_state == 2)
	if (G->vr_bat_state == 2.0f)
	{
		// float want = 0;
		want = 0.0f;
		// for(i = 0; i < 4; i++)
		i = 0.0f;
		for (;;)
		{
			QCPP_LOOP(2);
			if (!(i < 4.0f)) break;
			// e = VR_BAT_Ent(i);
			e = qc::VR_BAT_Ent(i);
			// want = want + VR_BAT_Count(e);
			want = want + qc::VR_BAT_Count(e);
			// float heard = ragdollbone(e, '1 0 0', QVR_ARMOR_CLIENT);
			heard = QBUILTINF(qb::ragdollbone, e, glm::vec3(1.0f, 0.0f, 0.0f), G->QVR_ARMOR_CLIENT_);
			// VR_Test_Check(heard == e.vr_ar_mask, sprintf("%s: the client heard pieces %g (%g)", e.classname, heard, e.vr_ar_mask));
			t0 = heard == E(e)->vr_ar_mask;
			QBUILTIN(qb::sprintf, QSTR(58947, "%s: the client heard pieces %g (%g)"), E(e)->classname.bits (), heard, E(e)->vr_ar_mask);
			qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
			// VR_BAT_RecordA(i, e, i);
			qc::VR_BAT_RecordA(i, e, i);
			// e.frame = VR_BAT_FrameB(i);
			F(OFS_RETURN) = qc::VR_BAT_FrameB(i);
			QSETF(e, fld::frame, 279106, F(OFS_RETURN));
			// }
			i = i + 1.0f;
		}
		// float drawn = ragdollbone(world, '2 0 0', QVR_ARMOR_BEAST);
		drawn = QBUILTINF(qb::ragdollbone, G->world, glm::vec3(2.0f, 0.0f, 0.0f), G->QVR_ARMOR_BEAST_);
		// VR_Test_Check(drawn == want, sprintf("every piece drawn: %g of %g", drawn, want));
		t0 = drawn == want;
		QBUILTIN(qb::sprintf, QSTR(58951, "every piece drawn: %g of %g"), drawn, want);
		qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
		// float parts = VR_AgArmor_On(vr_bat_e1, 10) + VR_AgArmor_On(vr_bat_e1, 11) + VR_AgArmor_On(vr_bat_e2, 10) + VR_AgArmor_On(vr_bat_e2, 11) +
		F(OFS_RETURN) = qc::VR_AgArmor_On(G->vr_bat_e1.ofs (), 10.0f);
		t0 = F(OFS_RETURN);
		t0 = t0 + qc::VR_AgArmor_On(G->vr_bat_e1.ofs (), 11.0f);
		t0 = t0 + qc::VR_AgArmor_On(G->vr_bat_e2.ofs (), 10.0f);
		t0 = t0 + qc::VR_AgArmor_On(G->vr_bat_e2.ofs (), 11.0f);
		// VR_AgArmor_On(vr_bat_e2, 12) + VR_AgArmor_On(vr_bat_e2, 13) + VR_AgArmor_On(vr_bat_e2, 14); // (scragtail: a bit each segment)
		t0 = t0 + qc::VR_AgArmor_On(G->vr_bat_e2.ofs (), 12.0f);
		t0 = t0 + qc::VR_AgArmor_On(G->vr_bat_e2.ofs (), 13.0f);
		parts = t0 + qc::VR_AgArmor_On(G->vr_bat_e2.ofs (), 14.0f);
		// float ents = ragdollbone(world, '2 1 0', QVR_ARMOR_BEAST);
		ents = QBUILTINF(qb::ragdollbone, G->world, glm::vec3(2.0f, 1.0f, 0.0f), G->QVR_ARMOR_BEAST_);
		// VR_Test_Check((ents == want + parts) && (parts == 7), sprintf("every part drawn: %g entities, %g pieces and %g parts", ents, want,
		t0 = (ents == (want + parts)) && (parts == 7.0f);
		// parts));
		QBUILTIN(qb::sprintf, QSTR(58955, "every part drawn: %g entities, %g pieces and %g parts"), ents, want, parts);
		qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
		// vr_bat_state = 3;
		G->vr_bat_state = 3.0f;
		// vr_bat_wait = time + 0.4;
		G->vr_bat_wait = G->time + 0.400000006f;
		// return;
		QCPP_LEAVE(); return;
	}
	// if(vr_bat_state == 3)
	if (G->vr_bat_state == 3.0f)
	{
		// for(i = 0; i < 4; i++)
		i = 0.0f;
		for (;;)
		{
			QCPP_LOOP(2);
			if (!(i < 4.0f)) break;
			// e = VR_BAT_Ent(i);
			e = qc::VR_BAT_Ent(i);
			// vector was = i == 0 ? vr_bat_was0 : i == 1 ? vr_bat_was1 : i == 2 ? vr_bat_was2 : vr_bat_was3;
			if (i == 0.0f)
			{
				ternary_77524 = G->vr_bat_was0;
			}
			else
			{
				if (i == 1.0f)
				{
					ternary_77527 = G->vr_bat_was1;
				}
				else
				{
					if (i == 2.0f)
					{
						ternary_77530 = G->vr_bat_was2;
					}
					else
					{
						ternary_77530 = G->vr_bat_was3;
					}
					ternary_77527 = ternary_77530;
				}
				ternary_77524 = ternary_77527;
			}
			was = ternary_77524;
			// float gap0 = i == 0 ? vr_bat_gap0 : i == 1 ? vr_bat_gap1 : i == 2 ? vr_bat_gap2 : vr_bat_gap3;
			if (i == 0.0f)
			{
				ternary_77534 = G->vr_bat_gap0;
			}
			else
			{
				if (i == 1.0f)
				{
					ternary_77535 = G->vr_bat_gap1;
				}
				else
				{
					if (i == 2.0f)
					{
						ternary_77536 = G->vr_bat_gap2;
					}
					else
					{
						ternary_77536 = G->vr_bat_gap3;
					}
					ternary_77535 = ternary_77536;
				}
				ternary_77534 = ternary_77535;
			}
			gap0 = ternary_77534;
			// float moved = vlen(VR_BAT_LimbAt(e) - was);
			moved = qbi::vlen(qc::VR_BAT_LimbAt(e) - was);
			// float gap = vlen(limbpiece(e, 0, 10) - limbpiece(e, VR_BAT_PairB(i), 10));
			QBUILTIN(qb::limbpiece, e, 0.0f, 10.0f);
			v0 = QV(OFS_RETURN);
			F(OFS_RETURN) = qc::VR_BAT_PairB(i);
			gap = qbi::vlen(v0 - QBUILTINV(qb::limbpiece, e, F(OFS_RETURN), 10.0f));
			// VR_Test_Check(moved > 0.5 && moved < 40, sprintf("%s: a limb's piece follows frame %g -> %g (moved %g)", e.classname,
			t0 = (moved > 0.5f) && (moved < 40.0f);
			// VR_BAT_FrameA(i), VR_BAT_FrameB(i), moved));
			F(OFS_RETURN) = qc::VR_BAT_FrameA(i);
			t1 = QI(F(OFS_RETURN));
			F(OFS_RETURN) = qc::VR_BAT_FrameB(i);
			QBUILTIN(qb::sprintf, QSTR(58956, "%s: a limb's piece follows frame %g -> %g (moved %g)"), E(e)->classname.bits (), t1, F(OFS_RETURN), moved);
			qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
			// VR_Test_Check(fabs(gap - gap0) < 0.75 && gap0 > 0.5, sprintf("%s: two pieces on its chest keep their distance (%g -> %g)",
			t0 = qbi::fabs(gap - gap0) < 0.75f;
			t1 = QI(gap0 > 0.5f);
			t0 = t0 && QF(t1);
			// e.classname, gap0, gap));
			QBUILTIN(qb::sprintf, QSTR(58957, "%s: two pieces on its chest keep their distance (%g -> %g)"), E(e)->classname.bits (), gap0, gap);
			qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
			// for(k = 0; k < 2; k++)
			k = 0.0f;
			for (;;)
			{
				QCPP_LOOP(2);
				if (!(k < 2.0f)) break;
				// vector at = limbpiece(e, k, 10);
				at = QBUILTINV(qb::limbpiece, e, k, 10.0f);
				// vector out = normalize(at - (e.absmin + e.absmax) * 0.5);
				out = qbi::normalize(at - ((E(e)->absmin + E(e)->absmax) * 0.5f));
				// if(k == 0 && (i == 1 || i == 2))
				t0 = k == 0.0f;
				if (QI(t0))
				{
					t1 = QI((i == 1.0f) || (i == 2.0f));
				}
				if (t0 && QF(t1))
				{
					// met = -1;
					met = -1.0f;
					// for(turn = 0; turn <= 40 && met != k; turn = turn > 0 ? -turn : 10 - turn)
					turn = 0.0f;
					for (;;)
					{
						QCPP_LOOP(4);
						if (!((turn <= 40.0f) && (met != k))) goto s279315;
						// makevectors('0 1 0' * (e.angles_y + turn));
						QBUILTIN(qb::makevectors, glm::vec3(0.0f, 1.0f, 0.0f) * (E(e)->angles.y + turn));
						// out = v_forward;
						out = G->v_forward;
						// met = ragdollbone(e, at, QVR_ARMOR_SHOT, -out);
						met = QBUILTINF(qb::ragdollbone, e, at, G->QVR_ARMOR_SHOT_, glm::vec3(0.0f, 0.0f, 0.0f) - out);
						// }
						if (turn > 0.0f)
						{
							ternary_77548 = 0.0f - turn;
						}
						else
						{
							ternary_77548 = 10.0f - turn;
						}
						turn = ternary_77548;
					}
				}
				// met = ragdollbone(e, at, QVR_ARMOR_SHOT, -out);
				met = QBUILTINF(qb::ragdollbone, e, at, G->QVR_ARMOR_SHOT_, glm::vec3(0.0f, 0.0f, 0.0f) - out);
				// float near = ragdollbone(e, at, QVR_ARMOR_PIECE_AT);
s279315:
				near_ = QBUILTINF(qb::ragdollbone, e, at, G->QVR_ARMOR_PIECE_AT_);
				// VR_Test_Check(met == k && near == k, sprintf("%s: a shot at piece %g meets %g, its point %g", e.classname, k, met, near));
				t1 = QI(near_ == k);
				t0 = (met == k) && QF(t1);
				QBUILTIN(qb::sprintf, QSTR(58958, "%s: a shot at piece %g meets %g, its point %g"), E(e)->classname.bits (), k, met, near_);
				qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
				// }
				k = k + 1.0f;
			}
			// cvar_set("vr_agarmor_rule", "1");
			QBUILTIN(qb::cvar_set, QSTR(51196, "vr_agarmor_rule"), QSTR(54853, "1"));
			// vector pc = limbpiece(e, 0, 10);
			pc = QBUILTINV(qb::limbpiece, e, 0.0f, 10.0f);
			// float d = VR_BAT_Hit(e, pc, 10);
			d = qc::VR_BAT_Hit(e, pc, 10.0f);
			// float type = e.vr_ar_type;
			type = E(e)->vr_ar_type;
			// float mask = e.vr_ar_mask;
			mask = E(e)->vr_ar_mask;
			// e.vr_ar_type = 0;
			QSETF(e, fld::vr_ar_type, 279349, 0.0f);
			// float bare = VR_BAT_Hit(e, pc, 10);
			bare = qc::VR_BAT_Hit(e, pc, 10.0f);
			// e.vr_ar_type = type;
			QSETF(e, fld::vr_ar_type, 279356, type);
			// e.vr_ar_mask = mask;
			QSETF(e, fld::vr_ar_mask, 279358, mask);
			// VR_Test_Check(d == 0 && bare > 0, sprintf("%s: 10 on the cuirass takes %g (bare %g)", e.classname, d, bare));
			t0 = (d == 0.0f) && (bare > 0.0f);
			QBUILTIN(qb::sprintf, QSTR(58959, "%s: 10 on the cuirass takes %g (bare %g)"), E(e)->classname.bits (), d, bare);
			qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
			// float made = vr_ar_debris_made;
			made = G->vr_ar_debris_made;
			// d = VR_BAT_Hit(e, limbpiece(e, 1, 10), 400);
			QBUILTIN(qb::limbpiece, e, 1.0f, 10.0f);
			d = qc::VR_BAT_Hit(e, QV(OFS_RETURN), 400.0f);
			// VR_Test_Check(!VR_AgArmor_On(e, 1) && vr_ar_debris_made > made && d == 0,
			t0 = !qc::VR_AgArmor_On(e, 1.0f);
			t0 = t0 && (G->vr_ar_debris_made > made);
			t0 = t0 && (d == 0.0f);
			// sprintf("%s: the helmet broke (pieces %g, debris %g, took %g)", e.classname, e.vr_ar_mask, vr_ar_debris_made - made, d));
			QBUILTIN(qb::sprintf, QSTR(58960, "%s: the helmet broke (pieces %g, debris %g, took %g)"), E(e)->classname.bits (), E(e)->vr_ar_mask, G->vr_ar_debris_made - made, d);
			qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
			// e.health = 1000;
			QSETF(e, fld::health, 279399, 1000.0f);
			// if(i == 1 || i == 2)
			t1 = QI(i == 2.0f);
			if ((i == 1.0f) || QF(t1))
			{
				// VR_BAT_PartsAlone(e, i);
				qc::VR_BAT_PartsAlone(e, i);
			}
			// }
			i = i + 1.0f;
		}
		// cvar_set("vr_agarmor_rule", ftos(vr_bat_rule));
		QBUILTIN(qb::ftos, G->vr_bat_rule);
		QBUILTIN(qb::cvar_set, QSTR(51196, "vr_agarmor_rule"), F(OFS_RETURN));
		// float s0 = cvar_hget(cvarh_vr_agarmor_skill3), s1 = cvar_hget(cvarh_vr_agarmor_skill3_pieces), sk = cvar_hget(cvarh_skill);
		s0 = qbi::cvar_hget(G->cvarh_vr_agarmor_skill3);
		s1 = qbi::cvar_hget(G->cvarh_vr_agarmor_skill3_pieces);
		sk = qbi::cvar_hget(G->cvarh_skill);
		// cvar_set("vr_agarmor_skill3", "1");
		QBUILTIN(qb::cvar_set, QSTR(51206, "vr_agarmor_skill3"), QSTR(54853, "1"));
		// cvar_set("vr_agarmor_skill3_pieces", "10");
		QBUILTIN(qb::cvar_set, QSTR(51207, "vr_agarmor_skill3_pieces"), QSTR(58874, "10"));
		// cvar_set("skill", "3");
		QBUILTIN(qb::cvar_set, QSTR(51107, "skill"), QSTR(54890, "3"));
		// e = VR_BAT_Spawn(p, 1, 0, 300, 0);
		e = qc::VR_BAT_Spawn(p, 1.0f, 0.0f, 300.0f, 0.0f);
		// VR_Test_Check(e.vr_ar_type > 0 && e.vr_ar_mask == 4095, sprintf("the skill's roll dresses a spawned ogre (type %g, pieces %g)",
		t0 = E(e)->vr_ar_type > 0.0f;
		if (QI(t0))
		{
			t1 = QI(E(e)->vr_ar_mask == 4095.0f);
		}
		t0 = t0 && QF(t1);
		// e.vr_ar_type, e.vr_ar_mask));
		QBUILTIN(qb::sprintf, QSTR(58961, "the skill's roll dresses a spawned ogre (type %g, pieces %g)"), E(e)->vr_ar_type, E(e)->vr_ar_mask);
		qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
		// remove(e);
		QBUILTIN(qb::remove, e);
		// cvar_set("vr_agarmor_skill3", ftos(s0));
		QBUILTIN(qb::ftos, s0);
		QBUILTIN(qb::cvar_set, QSTR(51206, "vr_agarmor_skill3"), F(OFS_RETURN));
		// cvar_set("vr_agarmor_skill3_pieces", ftos(s1));
		QBUILTIN(qb::ftos, s1);
		QBUILTIN(qb::cvar_set, QSTR(51207, "vr_agarmor_skill3_pieces"), F(OFS_RETURN));
		// cvar_set("skill", ftos(sk));
		QBUILTIN(qb::ftos, sk);
		QBUILTIN(qb::cvar_set, QSTR(51107, "skill"), F(OFS_RETURN));
		// vr_bat_dead0 = vr_bat_e0.origin;
		G->vr_bat_dead0 = E(G->vr_bat_e0)->origin;
		// vr_bat_dead1 = vr_bat_e1.origin;
		G->vr_bat_dead1 = E(G->vr_bat_e1)->origin;
		// for(i = 0; i < 2; i++)
		i = 0.0f;
		for (;;)
		{
			QCPP_LOOP(2);
			if (!(i < 2.0f)) break;
			// e = VR_BAT_Ent(i);
			e = qc::VR_BAT_Ent(i);
			// e.health = 2;
			QSETF(e, fld::health, 279478, 2.0f);
			// e.think = SUB_Null;
			QSETI(e, fld::think, 279480, G->SUB_Null);
			// float type4 = e.vr_ar_type;
			type4 = E(e)->vr_ar_type;
			// e.vr_ar_type = 0; // (the killing blow past its plates: a corpse wearing them, not a hit they absorb)
			QSETF(e, fld::vr_ar_type, 279483, 0.0f);
			// T_Damage(e, world, world, 5);
			qc::T_Damage(e, G->world.ofs (), G->world.ofs (), 5.0f);
			// e.vr_ar_type = type4;
			QSETF(e, fld::vr_ar_type, 279490, type4);
			// }
			i = i + 1.0f;
		}
		// VR_BAT_TailCutPrepare();
		qc::VR_BAT_TailCutPrepare();
		// vr_bat_state = 4;
		G->vr_bat_state = 4.0f;
		// vr_bat_wait = time + 3; // (their death animations and ragdolls)
		G->vr_bat_wait = G->time + 3.0f;
		// return;
		QCPP_LEAVE(); return;
	}
	// if(vr_bat_state == 4)
	if (G->vr_bat_state == 4.0f)
	{
		// for(i = 0; i < 2; i++)
		i = 0.0f;
		for (;;)
		{
			QCPP_LOOP(2);
			if (!(i < 2.0f)) break;
			// e = VR_BAT_Ent(i);
			e = qc::VR_BAT_Ent(i);
			// vector died = i == 0 ? vr_bat_dead0 : vr_bat_dead1;
			if (i == 0.0f)
			{
				ternary_77565 = G->vr_bat_dead0;
			}
			else
			{
				ternary_77565 = G->vr_bat_dead1;
			}
			died = ternary_77565;
			// vector pc4 = limbpiece(e, 0, 10);
			pc4 = QBUILTINV(qb::limbpiece, e, 0.0f, 10.0f);
			// VR_Test_Check(e.health <= 0 && e.vr_ar_mask != 0 && vlen(pc4 - (e.absmin + e.absmax) * 0.5) < 48,
			t0 = E(e)->health <= 0.0f;
			if (QI(t0))
			{
				t1 = QI(E(e)->vr_ar_mask != 0.0f);
			}
			t0 = t0 && QF(t1);
			if (QI(t0))
			{
				t1 = QI(qbi::vlen(pc4 - ((E(e)->absmin + E(e)->absmax) * 0.5f)) < 48.0f);
			}
			t0 = t0 && QF(t1);
			// e.classname, e.health, e.vr_ar_mask, vlen(pc4 - (e.absmin + e.absmax) * 0.5), vlen(e.origin - died)));
			t1 = QI(qbi::vlen(pc4 - ((E(e)->absmin + E(e)->absmax) * 0.5f)));
			F(OFS_RETURN) = qbi::vlen(E(e)->origin - died);
			QBUILTIN(qb::sprintf, QSTR(58962, "%s: dead (health %g), keeps its pieces %g, its cuirass on th..."), E(e)->classname.bits (), E(e)->health, E(e)->vr_ar_mask, t1, F(OFS_RETURN));
			qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
			// }
			i = i + 1.0f;
		}
		// VR_Test_Check(vr_bat_spreadd < 0.01, sprintf("the corpses' pieces keep their size through the fall and the ragdoll (strayed %g)",
		t0 = G->vr_bat_spreadd < 0.00999999978f;
		// vr_bat_spreadd));
		QBUILTIN(qb::sprintf, QSTR(58963, "the corpses' pieces keep their size through the fall and the..."), G->vr_bat_spreadd);
		qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
		// float drawn4 = ragdollbone(world, '2 0 0', QVR_ARMOR_BEAST);
		drawn4 = QBUILTINF(qb::ragdollbone, G->world, glm::vec3(2.0f, 0.0f, 0.0f), G->QVR_ARMOR_BEAST_);
		// VR_Test_Check(drawn4 > 0, sprintf("the corpses' and the living's pieces drawn: %g", drawn4));
		t0 = drawn4 > 0.0f;
		QBUILTIN(qb::sprintf, QSTR(58964, "the corpses' and the living's pieces drawn: %g"), drawn4);
		qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
		// VR_BAT_TailCut(p);
		qc::VR_BAT_TailCut(p);
		// vr_bat_state = 9;
		G->vr_bat_state = 9.0f;
	}
	// if(vr_bat_state == 9)
	if (G->vr_bat_state == 9.0f)
	{
		// cvar_set("vr_agarmor_rule", ftos(vr_bat_rule));
		QBUILTIN(qb::ftos, G->vr_bat_rule);
		QBUILTIN(qb::cvar_set, QSTR(51196, "vr_agarmor_rule"), F(OFS_RETURN));
		// for(i = 0; i < 4; i++)
		i = 0.0f;
		for (;;)
		{
			QCPP_LOOP(2);
			if (!(i < 4.0f)) break;
			// e = VR_BAT_Ent(i);
			e = qc::VR_BAT_Ent(i);
			// if(e) remove(e);
			if (e)
			{
				QBUILTIN(qb::remove, e);
			}
			// }
			i = i + 1.0f;
		}
		// if(vr_bat_cut) remove(vr_bat_cut); // (timed out before its cut)
		if (G->vr_bat_cut)
		{
			QBUILTIN(qb::remove, G->vr_bat_cut);
		}
		// vr_bat_cut = world;
		G->vr_bat_cut = G->world;
		// p.flags = p.flags - (p.flags & FL_NOTARGET);
		t0 = E(p)->flags - (float)((int)E(p)->flags & (int)G->VR_HANDGUARD_MAIN_);
		QSETF(p, fld::flags, 279602, t0);
		// vr_bat_busy = FALSE;
		G->vr_bat_busy = G->cVR_OffHand;
		// vr_bat_state = 0;
		G->vr_bat_state = 0.0f;
		// VR_Test_Verdict();
		qc::VR_Test_Verdict();
	}
	// };
	QCPP_LEAVE(); return;
}

// vr_beastarmour_test.qc:573
int VR_DLT_Name (float c)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DLT_Name, 2);
	int ternary, ternary_77501, ternary_77502, ternary_77503, ternary_77504, ternary_77505;
	// c = c - floor(c / VR_DLT_CASES) * VR_DLT_CASES;
	c = c - (qbi::floor(c / G->AID_PLASMA_) * G->AID_PLASMA_);
	// return c == 0 ? "rottweiler leap" : c == 1 ? "rottweiler run" : c == 2 ? "rottweiler roll (shoved)" : c == 3 ? "scrag flying" : c == 4 ? "ogre running" : c == 5
	if (c == 0.0f)
	{
		ternary = QSTR(58965, "rottweiler leap");
		return ternary;
	}
	if (c == 1.0f)
	{
		ternary_77501 = QSTR(58966, "rottweiler run");
	}
	else
	{
		if (c == 2.0f)
		{
			ternary_77502 = QSTR(58967, "rottweiler roll (shoved)");
		}
		else
		{
			if (c == 3.0f)
			{
				ternary_77503 = QSTR(58968, "scrag flying");
			}
			else
			{
				if (c == 4.0f)
				{
					ternary_77504 = QSTR(58969, "ogre running");
				}
				else
				{
					if (c == 5.0f)
					{
						ternary_77505 = QSTR(58970, "ogre chainsaw");
					}
					else
					{
						ternary_77505 = QSTR(58971, "shambler running");
					}
					ternary_77504 = ternary_77505;
				}
				ternary_77503 = ternary_77504;
			}
			ternary_77502 = ternary_77503;
		}
		ternary_77501 = ternary_77502;
	}
	ternary = ternary_77501;
	return ternary;
}

// vr_beastarmour_test.qc:580
void VR_DLT_Spawn (int p, float c)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DLT_Spawn, 2);
	float k, kind, ternary, ternary_77504, ternary_77505, ternary_77506, ternary_77507;
	int ternary_77508;
	// float k = c - floor(c / VR_DLT_CASES) * VR_DLT_CASES;
	k = c - (qbi::floor(c / G->AID_PLASMA_) * G->AID_PLASMA_);
	// float kind = k <= 2 ? 0 : k == 3 ? 2 : k == 6 ? 4 : 1;
	if (k <= 2.0f)
	{
		ternary = 0.0f;
	}
	else
	{
		if (k == 3.0f)
		{
			ternary_77504 = 2.0f;
		}
		else
		{
			if (k == 6.0f)
			{
				ternary_77505 = 4.0f;
			}
			else
			{
				ternary_77505 = 1.0f;
			}
			ternary_77504 = ternary_77505;
		}
		ternary = ternary_77504;
	}
	kind = ternary;
	// vr_dlt_e = VR_BAT_Spawn(p, kind, 0, k == 1 ? 420 : k >= 4 ? 360 : 220, 0);
	if (k == 1.0f)
	{
		ternary_77506 = 420.0f;
	}
	else
	{
		if (k >= 4.0f)
		{
			ternary_77507 = 360.0f;
		}
		else
		{
			ternary_77507 = 220.0f;
		}
		ternary_77506 = ternary_77507;
	}
	G->vr_dlt_e = Ent (qc::VR_BAT_Spawn(p, kind, 0.0f, ternary_77506, 0.0f));
	// if(kind != 4)
	if (kind != 4.0f)
	{
		// VR_AgArmor_Give(vr_dlt_e, 2, 1023);
		qc::VR_AgArmor_Give(G->vr_dlt_e.ofs (), 2.0f, 1023.0f);
	}
	// cvar_set("vr_timescale", c < VR_DLT_CASES ? "0.25" : "1");
	if (c < G->AID_PLASMA_)
	{
		ternary_77508 = QSTR(58972, "0.25");
	}
	else
	{
		ternary_77508 = QSTR(54853, "1");
	}
	QBUILTIN(qb::cvar_set, QSTR(53366, "vr_timescale"), ternary_77508);
	// vr_dlt_flew = FALSE;
	G->vr_dlt_flew = G->cVR_OffHand;
	// vr_dlt_state = 1;
	G->vr_dlt_state = 1.0f;
	// vr_dlt_wait = time + 0.8; // (its start_go: up to half a second's spread)
	G->vr_dlt_wait = G->time + 0.800000012f;
	// vr_dlt_until = time + 6;
	G->vr_dlt_until = G->time + 6.0f;
	// };
}

// vr_beastarmour_test.qc:597
void VR_DLT_Move (int p, float c)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DLT_Move, 2);
	float k, ternary, ternary_77504;
	int oself;
	// float k = c - floor(c / VR_DLT_CASES) * VR_DLT_CASES;
	k = c - (qbi::floor(c / G->AID_PLASMA_) * G->AID_PLASMA_);
	// entity oself = self;
	oself = G->self.ofs ();
	// self = vr_dlt_e;
	G->self = G->vr_dlt_e;
	// self.enemy = self.goalentity = p;
	game::self ().set (&qfields::goalentity, Ent (p));
	game::self ().set (&qfields::enemy, Ent (p));
	// self.attack_finished = time + 100; // (no attacks: a muzzle flash's frames are drawn unlerped on purpose, cl_main.c)
	game::self ().set (&qfields::attack_finished, G->time + 100.0f);
	// if(k == 0)
	switch (qcpp_case(k))
	{
	case 0:
		// dog_leap1();
		qc::dog_leap1();
		// else if(k == 1)
		break;
	case 1:
		// dog_run1();
		qc::dog_run1();
		// else if(k == 2)
		break;
	case 2:
		// makevectors('0 1 0' * self.angles_y);
		QBUILTIN(qb::makevectors, glm::vec3(0.0f, 1.0f, 0.0f) * E(G->self)->angles.y);
		// VR_Push(self, -v_forward, 300, 120);
		qc::VR_Push(G->self.ofs (), glm::vec3(0.0f, 0.0f, 0.0f) - G->v_forward, 300.0f, 120.0f);
		// dog_painb1();
		qc::dog_painb1();
		// else if(k == 3)
		break;
	case 3:
		// wiz_run1();
		qc::wiz_run1();
		// else if(k == 4)
		break;
	case 4:
		// ogre_run1();
		qc::ogre_run1();
		// else if(k == 5)
		break;
	case 5:
		// ogre_swing1(); // (its chainsaw's frames: the player out of its reach)
		qc::ogre_swing1();
		// else
		// sham_run1();
		break;
	default:
		qc::sham_run1();
		// self = oself;
		break;
	}
	G->self = Ent (oself);
	// localcmd(sprintf("vr_drawnlerp_watch %s\n", vr_dlt_e.classname));
	QBUILTIN(qb::localcmd, QBUILTINF(qb::sprintf, QSTR(58973, "vr_drawnlerp_watch %s\n"), E(G->vr_dlt_e)->classname.bits ()));
	// localcmd(sprintf("vr_drawnhits_check %s\n", vr_dlt_e.classname));
	QBUILTIN(qb::localcmd, QBUILTINF(qb::sprintf, QSTR(58974, "vr_drawnhits_check %s\n"), E(G->vr_dlt_e)->classname.bits ()));
	// vr_dlt_state = 2;
	G->vr_dlt_state = 2.0f;
	// vr_dlt_wait = time + (k == 2 ? 1.6 : k == 5 ? 1.4 : 0.8); // (the run, the flight: 8 frames; the roll: its 16; the swing its 14)
	if (k == 2.0f)
	{
		ternary = 1.60000002f;
	}
	else
	{
		if (k == 5.0f)
		{
			ternary_77504 = 1.39999998f;
		}
		else
		{
			ternary_77504 = 0.800000012f;
		}
		ternary = ternary_77504;
	}
	G->vr_dlt_wait = G->time + ternary;
	// };
}

// vr_beastarmour_test.qc:641
void VR_DLT_Frame (float req)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DLT_Frame, 4);
	float k, done, r, hr, t0, t2;
	int p, ternary, ternary_77504, ternary_77505, ternary_77507, ternary_77508, ternary_77509, ternary_77511, ternary_77512, t1;
	// entity p = VR_Player();
	p = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53483, "player"));
	// if(req == 21)
	if (req == 21.0f)
	{
		// VR_Test_BeginFlags("doglerp test", VR_TEST_LOUD);
		qc::VR_Test_BeginFlags(QSTR(58975, "doglerp test"), G->TRUE_);
		// vr_dlt_busy = TRUE;
		G->vr_dlt_busy = G->TRUE_;
		// vr_dlt_scale0 = cvar_hget(cvarh_vr_timescale);
		G->vr_dlt_scale0 = qbi::cvar_hget(G->cvarh_vr_timescale);
		// vr_dlt_ramp0 = cvar_hget(cvarh_vr_timescale_ramp);
		G->vr_dlt_ramp0 = qbi::cvar_hget(G->cvarh_vr_timescale_ramp);
		// vr_dlt_kd0 = cvar_hget(cvarh_vr_knockdown_chance);
		G->vr_dlt_kd0 = qbi::cvar_hget(G->cvarh_vr_knockdown_chance);
		// cvar_set("vr_timescale_ramp", "0");
		QBUILTIN(qb::cvar_set, QSTR(53367, "vr_timescale_ramp"), QSTR(53525, "0"));
		// cvar_set("vr_knockdown_chance", "0"); // (the roll is its pain frames, not a knockdown's ragdoll)
		QBUILTIN(qb::cvar_set, QSTR(52554, "vr_knockdown_chance"), QSTR(53525, "0"));
		// p.flags = p.flags | FL_NOTARGET | FL_GODMODE;
		Ent (p).set (&qfields::flags, (float)((int)(float)((int)E(p)->flags | (int)G->VR_HANDGUARD_MAIN_) | (int)G->QVR_VRBITS0_OFFHAND_RELOADING_));
		// vr_dlt_case = 0;
		G->vr_dlt_case = 0.0f;
		// VR_DLT_Spawn(p, 0);
		qc::VR_DLT_Spawn(p, 0.0f);
		// return;
		return;
	}
	// if(time > vr_dlt_until && vr_dlt_state < 3)
	t1 = QI(G->vr_dlt_state < 3.0f);
	if ((G->time > G->vr_dlt_until) && QF(t1))
	{
		// VR_Test_Check(FALSE, sprintf("%s: timed out in state %g", VR_DLT_Name(vr_dlt_case), vr_dlt_state));
		I(OFS_RETURN) = qc::VR_DLT_Name(G->vr_dlt_case);
		QBUILTIN(qb::sprintf, QSTR(58976, "%s: timed out in state %g"), F(OFS_RETURN), G->vr_dlt_state);
		qc::VR_Test_Check(G->cVR_OffHand, QI(F(OFS_RETURN)));
		// localcmd("vr_drawnlerp_watch 0 timedout\n");
		QBUILTIN(qb::localcmd, QSTR(58977, "vr_drawnlerp_watch 0 timedout\n"));
		// localcmd("vr_drawnhits_check 0 timedout\n");
		QBUILTIN(qb::localcmd, QSTR(58978, "vr_drawnhits_check 0 timedout\n"));
		// vr_dlt_state = 3;
		G->vr_dlt_state = 3.0f;
		// vr_dlt_ticks = -1000; // (no result read)
		G->vr_dlt_ticks = -1000.0f;
	}
	// if(vr_dlt_state == 1)
	if (G->vr_dlt_state == 1.0f)
	{
		// if(time >= vr_dlt_wait)
		if (G->time >= G->vr_dlt_wait)
		{
			// VR_DLT_Move(p, vr_dlt_case);
			qc::VR_DLT_Move(p, G->vr_dlt_case);
		}
		// return;
		return;
	}
	// if(vr_dlt_state == 2)
	if (G->vr_dlt_state == 2.0f)
	{
		// float k = vr_dlt_case - floor(vr_dlt_case / VR_DLT_CASES) * VR_DLT_CASES;
		k = G->vr_dlt_case - (qbi::floor(G->vr_dlt_case / G->AID_PLASMA_) * G->AID_PLASMA_);
		// if(!(vr_dlt_e.flags & FL_ONGROUND))
		if (!QI((float)((int)E(G->vr_dlt_e)->flags & (int)G->FL_ONGROUND_)))
		{
			// vr_dlt_flew = TRUE;
			G->vr_dlt_flew = G->TRUE_;
		}
		// float done = k == 0 ? (vr_dlt_flew && (vr_dlt_e.flags & FL_ONGROUND) && time >= vr_dlt_wait - 0.6) : time >= vr_dlt_wait;
		if (k == 0.0f)
		{
			t0 = G->vr_dlt_flew != 0.0f;
			if (QI(t0))
			{
				t0 = (float)((int)E(G->vr_dlt_e)->flags & (int)G->FL_ONGROUND_);
			}
			t0 = G->vr_dlt_flew && t0;
			if (QI(t0))
			{
				t1 = QI(G->time >= (G->vr_dlt_wait - 0.600000024f));
			}
			ternary = QI(t0 && QF(t1));
		}
		else
		{
			ternary = QI(G->time >= G->vr_dlt_wait);
		}
		done = QF(ternary);
		// if(!done)
		if (!QI(done))
		{
			// return;
			return;
		}
		// if(k == 0 || k == 2)
		if ((k == 0.0f) || (k == 2.0f))
		{
			// VR_Test_Check(vr_dlt_flew, sprintf("%s: off the ground in it", VR_DLT_Name(vr_dlt_case)));
			I(OFS_RETURN) = qc::VR_DLT_Name(G->vr_dlt_case);
			QBUILTIN(qb::sprintf, QSTR(58979, "%s: off the ground in it"), F(OFS_RETURN));
			qc::VR_Test_Check(G->vr_dlt_flew, QI(F(OFS_RETURN)));
		}
		// localcmd(sprintf("vr_drawnlerp_watch 0 \"%s at %s\"\n", VR_DLT_Name(vr_dlt_case), vr_dlt_case < VR_DLT_CASES ? "0.25x" : "1x"));
		I(OFS_RETURN) = qc::VR_DLT_Name(G->vr_dlt_case);
		t1 = QI(F(OFS_RETURN));
		if (G->vr_dlt_case < G->AID_PLASMA_)
		{
			ternary_77504 = QSTR(58981, "0.25x");
		}
		else
		{
			ternary_77504 = QSTR(58982, "1x");
		}
		QBUILTIN(qb::localcmd, QBUILTINF(qb::sprintf, QSTR(58980, "vr_drawnlerp_watch 0 \"%s at %s\"\n"), t1, ternary_77504));
		// localcmd(sprintf("vr_drawnhits_check 0 \"%s at %s\"\n", VR_DLT_Name(vr_dlt_case), vr_dlt_case < VR_DLT_CASES ? "0.25x" : "1x"));
		I(OFS_RETURN) = qc::VR_DLT_Name(G->vr_dlt_case);
		t1 = QI(F(OFS_RETURN));
		if (G->vr_dlt_case < G->AID_PLASMA_)
		{
			ternary_77505 = QSTR(58981, "0.25x");
		}
		else
		{
			ternary_77505 = QSTR(58982, "1x");
		}
		QBUILTIN(qb::localcmd, QBUILTINF(qb::sprintf, QSTR(58983, "vr_drawnhits_check 0 \"%s at %s\"\n"), t1, ternary_77505));
		// vr_dlt_state = 3;
		G->vr_dlt_state = 3.0f;
		// vr_dlt_ticks = 0;
		G->vr_dlt_ticks = 0.0f;
		// return;
		return;
	}
	// if(vr_dlt_state == 3)
	if (G->vr_dlt_state == 3.0f)
	{
		// vr_dlt_ticks = vr_dlt_ticks + 1;
		G->vr_dlt_ticks = G->vr_dlt_ticks + 1.0f;
		// if(vr_dlt_ticks >= 0 && vr_dlt_ticks < 3)
		if ((G->vr_dlt_ticks >= 0.0f) && (G->vr_dlt_ticks < 3.0f))
		{
			// return; // (the watch's end runs at the next frame's commands)
			return;
		}
		// if(vr_dlt_ticks >= 0)
		if (G->vr_dlt_ticks >= 0.0f)
		{
			// float r = cvar_hget(cvarh_vr_drawnlerp_result);
			r = qbi::cvar_hget(G->cvarh_vr_drawnlerp_result);
			// VR_Test_Check(r == 1, sprintf("%s at %s: drawn smoothly, the armour in step (%s)", VR_DLT_Name(vr_dlt_case),
			t0 = r == 1.0f;
			I(OFS_RETURN) = qc::VR_DLT_Name(G->vr_dlt_case);
			// vr_dlt_case < VR_DLT_CASES ? "0.25x" : "1x", r == 0 ? "not smooth" : r < 0 ? "too few frames" : "smooth"));
			t2 = F(OFS_RETURN);
			if (G->vr_dlt_case < G->AID_PLASMA_)
			{
				ternary_77507 = QSTR(58981, "0.25x");
			}
			else
			{
				ternary_77507 = QSTR(58982, "1x");
			}
			if (r == 0.0f)
			{
				ternary_77508 = QSTR(58985, "not smooth");
			}
			else
			{
				if (r < 0.0f)
				{
					ternary_77509 = QSTR(58986, "too few frames");
				}
				else
				{
					ternary_77509 = QSTR(58987, "smooth");
				}
				ternary_77508 = ternary_77509;
			}
			QBUILTIN(qb::sprintf, QSTR(58984, "%s at %s: drawn smoothly, the armour in step (%s)"), t2, ternary_77507, ternary_77508);
			qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
			// float hr = cvar_hget(cvarh_vr_drawnhits_result);
			hr = qbi::cvar_hget(G->cvarh_vr_drawnhits_result);
			// if(hr >= 0)
			if (hr >= 0.0f)
			{
				// VR_Test_Check(hr == 1, sprintf("%s at %s: shots at the drawn pieces' middles strike them (%s)", VR_DLT_Name(vr_dlt_case),
				t0 = hr == 1.0f;
				I(OFS_RETURN) = qc::VR_DLT_Name(G->vr_dlt_case);
				// vr_dlt_case < VR_DLT_CASES ? "0.25x" : "1x", hr == 1 ? "struck" : "too few struck"));
				t2 = F(OFS_RETURN);
				if (G->vr_dlt_case < G->AID_PLASMA_)
				{
					ternary_77511 = QSTR(58981, "0.25x");
				}
				else
				{
					ternary_77511 = QSTR(58982, "1x");
				}
				if (hr == 1.0f)
				{
					ternary_77512 = QSTR(58187, "struck");
				}
				else
				{
					ternary_77512 = QSTR(58989, "too few struck");
				}
				QBUILTIN(qb::sprintf, QSTR(58988, "%s at %s: shots at the drawn pieces' middles strike them (%s..."), t2, ternary_77511, ternary_77512);
				qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
			}
			// if(vr_dlt_e) remove(vr_dlt_e);
		}
		if (G->vr_dlt_e)
		{
			QBUILTIN(qb::remove, G->vr_dlt_e);
		}
		// vr_dlt_e = world;
		G->vr_dlt_e = G->world;
		// vr_dlt_case = vr_dlt_case + 1;
		G->vr_dlt_case = G->vr_dlt_case + 1.0f;
		// if(vr_dlt_case < 2 * VR_DLT_CASES)
		if (G->vr_dlt_case < 14.0f)
		{
			// VR_DLT_Spawn(p, vr_dlt_case);
			qc::VR_DLT_Spawn(p, G->vr_dlt_case);
			// return;
			return;
		}
		// cvar_set("vr_timescale", ftos(vr_dlt_scale0));
		QBUILTIN(qb::ftos, G->vr_dlt_scale0);
		QBUILTIN(qb::cvar_set, QSTR(53366, "vr_timescale"), F(OFS_RETURN));
		// cvar_set("vr_timescale_ramp", ftos(vr_dlt_ramp0));
		QBUILTIN(qb::ftos, G->vr_dlt_ramp0);
		QBUILTIN(qb::cvar_set, QSTR(53367, "vr_timescale_ramp"), F(OFS_RETURN));
		// cvar_set("vr_knockdown_chance", ftos(vr_dlt_kd0));
		QBUILTIN(qb::ftos, G->vr_dlt_kd0);
		QBUILTIN(qb::cvar_set, QSTR(52554, "vr_knockdown_chance"), F(OFS_RETURN));
		// p.flags = p.flags - (p.flags & (FL_NOTARGET | FL_GODMODE));
		t0 = E(p)->flags - (float)((int)E(p)->flags & (int)192.0f);
		Ent (p).set (&qfields::flags, t0);
		// vr_dlt_busy = FALSE;
		G->vr_dlt_busy = G->cVR_OffHand;
		// vr_dlt_state = 0;
		G->vr_dlt_state = 0.0f;
		// VR_Test_Verdict();
		qc::VR_Test_Verdict();
	}
	// };
}

// vr_beastarmour_test.qc:745
float VR_ARC_Alive ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARC_Alive, 5);
	float n, ternary;
	int e;
	// float n = 0;
	n = 0.0f;
	// entity e = find(world, classname, "monster_ogre");
	e = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53624, "monster_ogre"));
	// while(e)
	for (;;)
	{
		frame.loop (1);
		if (!e) break;
		// n = n + (e.health > 0 ? 1 : 0);
		if (E(e)->health > 0.0f)
		{
			ternary = 1.0f;
		}
		else
		{
			ternary = 0.0f;
		}
		n = n + ternary;
		// e = find(e, classname, "monster_ogre");
		e = QBUILTINI(qb::find, e, fld::classname, QSTR(53624, "monster_ogre"));
	}
	// }
	// return n;
	return n;
}

// vr_beastarmour_test.qc:758
void VR_ARC_Shots (int p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARC_Shots, 4);
	int e;
	glm::vec3 v0;
	// entity e = find(world, classname, "monster_ogre");
	e = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53624, "monster_ogre"));
	// while(e)
	for (;;)
	{
		frame.loop (1);
		if (!e) break;
		// traceline(p.origin + p.view_ofs, e.origin + '0 0 8', MOVE_HITMODEL, p);
		v0 = E(p)->origin + E(p)->view_ofs;
		QBUILTIN(qb::traceline, v0, E(e)->origin + glm::vec3(0.0f, 0.0f, 8.0f), G->FL_ONGROUND_, p);
		// e = find(e, classname, "monster_ogre");
		e = QBUILTINI(qb::find, e, fld::classname, QSTR(53624, "monster_ogre"));
	}
	// }
	// };
}

// vr_beastarmour_test.qc:768
void VR_ARC_Frame (float req)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARC_Frame, 4);
	float i, row, t0;
	int p, g_, oself, e, nx;
	// entity p = VR_Player();
	p = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53483, "player"));
	// if(req == 23)
	if (req == 23.0f)
	{
		// VR_Test_BeginFlags("armourcost", VR_TEST_LOUD);
		qc::VR_Test_BeginFlags(QSTR(58990, "armourcost"), G->TRUE_);
		// vr_arc_busy = TRUE;
		G->vr_arc_busy = G->TRUE_;
		// p.flags = p.flags | FL_NOTARGET | FL_GODMODE;
		Ent (p).set (&qfields::flags, (float)((int)(float)((int)E(p)->flags | (int)G->VR_HANDGUARD_MAIN_) | (int)G->QVR_VRBITS0_OFFHAND_RELOADING_));
		// float i = 0;
		i = 0.0f;
		// while(i < 10)
		for (;;)
		{
			frame.loop (2);
			if (!(i < 10.0f)) break;
			// float row = floor(i / 5);
			row = qbi::floor(i / 5.0f);
			// entity g = VR_BAT_Spawn(p, 1, (i - row * 5 - 2) * 72, 320 + row * 110, 0);
			g_ = qc::VR_BAT_Spawn(p, 1.0f, ((i - (row * 5.0f)) - 2.0f) * 72.0f, 320.0f + (row * 110.0f), 0.0f);
			// VR_AgArmor_Give(g, 2, VR_BAT_Slots(1));
			F(OFS_RETURN) = qc::VR_BAT_Slots(1.0f);
			qc::VR_AgArmor_Give(g_, 2.0f, F(OFS_RETURN));
			// entity oself = self;
			oself = G->self.ofs ();
			// self = g;
			G->self = Ent (g_);
			// self.enemy = self.goalentity = p;
			game::self ().set (&qfields::goalentity, Ent (p));
			game::self ().set (&qfields::enemy, Ent (p));
			// self.attack_finished = time + 100;
			game::self ().set (&qfields::attack_finished, G->time + 100.0f);
			// ogre_run1();
			qc::ogre_run1();
			// self = oself;
			G->self = Ent (oself);
			// i = i + 1;
			i = i + 1.0f;
		}
		// }
		// vr_arc_state = 1;
		G->vr_arc_state = 1.0f;
		// vr_arc_frames = 0;
		G->vr_arc_frames = 0.0f;
		// return;
		return;
	}
	// vr_arc_frames = vr_arc_frames + 1;
	G->vr_arc_frames = G->vr_arc_frames + 1.0f;
	// if(vr_arc_state == 1 && vr_arc_frames >= VR_ARC_SETTLE)
	if ((G->vr_arc_state == 1.0f) && (G->vr_arc_frames >= G->VR_ARC_SETTLE_))
	{
		// localcmd("vr_anim_smooth_info\n"); // (its counts reset)
		QBUILTIN(qb::localcmd, QSTR(58991, "vr_anim_smooth_info\n"));
		// localcmd("vr_hitmodel_stats reset\n");
		QBUILTIN(qb::localcmd, QSTR(58992, "vr_hitmodel_stats reset\n"));
		// vr_arc_state = 2;
		G->vr_arc_state = 2.0f;
		// vr_arc_frames = 0;
		G->vr_arc_frames = 0.0f;
		// return;
		return;
	}
	// if(vr_arc_state == 2)
	if (G->vr_arc_state == 2.0f)
	{
		// VR_ARC_Shots(VR_Player());
		qc::VR_ARC_Shots(QI(QBUILTINF(qb::find, G->world, fld::classname, QSTR(53483, "player"))));
	}
	// if(vr_arc_state == 2 && vr_arc_frames >= VR_ARC_FRAMES)
	if ((G->vr_arc_state == 2.0f) && (G->vr_arc_frames >= G->VR_ARC_FRAMES_))
	{
		// localcmd("vr_anim_smooth_info\n");
		QBUILTIN(qb::localcmd, QSTR(58991, "vr_anim_smooth_info\n"));
		// localcmd("vr_hitmodel_stats\n");
		QBUILTIN(qb::localcmd, QSTR(58993, "vr_hitmodel_stats\n"));
		// VR_Test_Check(VR_ARC_Alive() == 10, sprintf("ten armoured ogres alive through %g frames (%g)", VR_ARC_FRAMES, VR_ARC_Alive()));
		t0 = qc::VR_ARC_Alive() == 10.0f;
		F(OFS_RETURN) = qc::VR_ARC_Alive();
		QBUILTIN(qb::sprintf, QSTR(58994, "ten armoured ogres alive through %g frames (%g)"), G->VR_ARC_FRAMES_, F(OFS_RETURN));
		qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
		// vr_arc_state = 3;
		G->vr_arc_state = 3.0f;
		// vr_arc_frames = 0;
		G->vr_arc_frames = 0.0f;
		// return;
		return;
	}
	// if(vr_arc_state == 3 && vr_arc_frames >= 3) // (the info runs at the next frame's commands)
	if ((G->vr_arc_state == 3.0f) && (G->vr_arc_frames >= 3.0f))
	{
		// entity e = find(world, classname, "monster_ogre");
		e = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53624, "monster_ogre"));
		// while(e)
		for (;;)
		{
			frame.loop (1);
			if (!e) break;
			// entity nx = find(e, classname, "monster_ogre");
			nx = QBUILTINI(qb::find, e, fld::classname, QSTR(53624, "monster_ogre"));
			// remove(e);
			QBUILTIN(qb::remove, e);
			// e = nx;
			e = nx;
		}
		// }
		// p.flags = p.flags - (p.flags & (FL_NOTARGET | FL_GODMODE));
		t0 = E(p)->flags - (float)((int)E(p)->flags & (int)192.0f);
		Ent (p).set (&qfields::flags, t0);
		// vr_arc_busy = FALSE;
		G->vr_arc_busy = G->cVR_OffHand;
		// vr_arc_state = 0;
		G->vr_arc_state = 0.0f;
		// VR_Test_Verdict();
		qc::VR_Test_Verdict();
	}
	// };
}

// vr_beastarmour_test.qc:864
int VR_TTK_Name (float t)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_TTK_Name, 2);
	int ternary, ternary_77501, ternary_77502, ternary_77503, ternary_77504;
	// return t == 0 ? "rottweiler" : t == 1 ? "ogre" : t == 2 ? "scrag" : t == 3 ? "fiend" : t == 4 ? "grunt" : "knight";
	if (t == 0.0f)
	{
		ternary = QSTR(58995, "rottweiler");
		return ternary;
	}
	if (t == 1.0f)
	{
		ternary_77501 = QSTR(55674, "ogre");
	}
	else
	{
		if (t == 2.0f)
		{
			ternary_77502 = QSTR(58996, "scrag");
		}
		else
		{
			if (t == 3.0f)
			{
				ternary_77503 = QSTR(58997, "fiend");
			}
			else
			{
				if (t == 4.0f)
				{
					ternary_77504 = QSTR(55662, "grunt");
				}
				else
				{
					ternary_77504 = QSTR(55675, "knight");
				}
				ternary_77503 = ternary_77504;
			}
			ternary_77502 = ternary_77503;
		}
		ternary_77501 = ternary_77502;
	}
	ternary = ternary_77501;
	return ternary;
}

// vr_beastarmour_test.qc:867
int VR_TTK_Weapon (float w)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_TTK_Weapon, 2);
	int ternary, ternary_77501;
	// string(float w) VR_TTK_Weapon = { return w == 0 ? "shotgun" : w == 1 ? "super shotgun" : "nailgun"; };
	if (w == 0.0f)
	{
		ternary = QSTR(58864, "shotgun");
		return ternary;
	}
	if (w == 1.0f)
	{
		ternary_77501 = QSTR(58865, "super shotgun");
	}
	else
	{
		ternary_77501 = QSTR(58998, "nailgun");
	}
	ternary = ternary_77501;
	return ternary;
}

// vr_beastarmour_test.qc:868
float VR_TTK_Refire (float w)
{
	const FnFrame frame (fnum::VR_TTK_Refire, 2);
	float ternary, ternary_77501;
	// float(float w) VR_TTK_Refire = { return w == 0 ? 0.5 : w == 1 ? 0.7 : 0.1; };
	if (w == 0.0f)
	{
		ternary = 0.5f;
		return ternary;
	}
	if (w == 1.0f)
	{
		ternary_77501 = 0.699999988f;
	}
	else
	{
		ternary_77501 = 0.100000001f;
	}
	ternary = ternary_77501;
	return ternary;
}

// vr_beastarmour_test.qc:869
int VR_TTK_State (float s)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_TTK_State, 2);
	int ternary, ternary_77501, ternary_77502;
	// string(float s) VR_TTK_State = { return s == 0 ? "bare" : s == 1 ? "Normal" : s == 2 ? "Hard" : "Nightmare"; };
	if (s == 0.0f)
	{
		ternary = QSTR(58999, "bare");
		return ternary;
	}
	if (s == 1.0f)
	{
		ternary_77501 = QSTR(59000, "Normal");
	}
	else
	{
		if (s == 2.0f)
		{
			ternary_77502 = QSTR(59001, "Hard");
		}
		else
		{
			ternary_77502 = QSTR(59002, "Nightmare");
		}
		ternary_77501 = ternary_77502;
	}
	ternary = ternary_77501;
	return ternary;
}

// vr_beastarmour_test.qc:872
float VR_TTK_Type (float s)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_TTK_Type, 2);
	float ternary;
	// float(float s) VR_TTK_Type = { return s <= 0 ? 0 : max(1, min(3, floor(VR_AgArmor_SkillValue(s, 1)))); };
	if (s <= 0.0f)
	{
		ternary = 0.0f;
		return ternary;
	}
	F(OFS_RETURN) = qbi::floor(qc::VR_AgArmor_SkillValue(s, 1.0f));
	ternary = qbi::max_(1.0f, qbi::min_(3.0f, F(OFS_RETURN)));
	return ternary;
}

// vr_beastarmour_test.qc:874
float VR_TTK_Mask (float s)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_TTK_Mask, 3);
	float n, t0;
	// float n = max(1, min(VR_AR_PIECES, floor(VR_AgArmor_SkillValue(s, 2))));
	F(OFS_RETURN) = qbi::floor(qc::VR_AgArmor_SkillValue(s, 2.0f));
	n = qbi::max_(1.0f, qbi::min_(G->MOVETYPE_BOUNCE_, F(OFS_RETURN)));
	// return VR_AgArmor_Bit(n) - 1;
	t0 = qc::VR_AgArmor_Bit(n) - 1.0f;
	return t0;
}

// vr_beastarmour_test.qc:880
int VR_TTK_Spawn (int p, float t)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_TTK_Spawn, 2);
	float ternary;
	int g_, oself;
	// if(t < 4)
	if (t < 4.0f)
	{
		// g = VR_BAT_SpawnOwn(p, t, 0, 128, 0);
		g_ = qc::VR_BAT_SpawnOwn(p, t, 0.0f, 128.0f, 0.0f);
		// else
		// makevectors('0 1 0' * p.angles_y);
	}
	else
	{
		QBUILTIN(qb::makevectors, glm::vec3(0.0f, 1.0f, 0.0f) * E(p)->angles.y);
		// entity oself = self;
		oself = G->self.ofs ();
		// self = spawn();
		G->self = Ent (QBUILTINI(qb::spawn));
		// setorigin(self, p.origin + v_forward * 128);
		QBUILTIN(qb::setorigin, G->self, E(p)->origin + (G->v_forward * 128.0f));
		// self.angles_y = vectoyaw(p.origin - self.origin);
		QBUILTIN(qb::vectoyaw, E(p)->origin - E(G->self)->origin);
		QSETF(G->self, fld::angles_y, 280299, F(OFS_RETURN));
		// self.weapon = -1; // (its fists)
		game::self ().set (&qfields::weapon, -1.0f);
		// VR_AM_Spawn(t == 4 ? 0 : 2);
		if (t == 4.0f)
		{
			ternary = 0.0f;
		}
		else
		{
			ternary = 2.0f;
		}
		qc::VR_AM_Spawn(ternary);
		// g = self;
		g_ = G->self.ofs ();
		// self = oself;
		G->self = Ent (oself);
		// VR_AgArmor_Give(g, 0, 0); // (its own roll's off)
	}
	qc::VR_AgArmor_Give(g_, 0.0f, 0.0f);
	// return g;
	return g_;
}

// vr_beastarmour_test.qc:904
void VR_TTK_Hold (int e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_TTK_Hold, 18);
	// e.think = SUB_Null;
	Ent (e).set (&qfields::think, G->SUB_Null);
	// e.nextthink = time + 60;
	Ent (e).set (&qfields::nextthink, G->time + 60.0f);
	// e.enemy = world;
	Ent (e).set (&qfields::enemy, G->world);
	// e.velocity = '0 0 0';
	Ent (e).set (&qfields::velocity, glm::vec3(0.0f, 0.0f, 0.0f));
	// e.avelocity = '0 0 0';
	Ent (e).set (&qfields::avelocity, glm::vec3(0.0f, 0.0f, 0.0f));
	// e.angles = vr_ttk_ang;
	Ent (e).set (&qfields::angles, G->vr_ttk_ang);
	// e.frame = vr_ttk_frame0;
	Ent (e).set (&qfields::frame, G->vr_ttk_frame0);
	// setorigin(e, vr_ttk_org);
	QBUILTIN(qb::setorigin, e, G->vr_ttk_org);
	// };
}

// vr_beastarmour_test.qc:916
void VR_TTK_Fire (int p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_TTK_Fire, 3);
	float w, a1, a2, ternary, ternary_77521, t1;
	int e, oself;
	glm::vec3 mid, to, src, aim, dir, ternary_77522, v0, v1;
	// entity e = vr_ttk_e;
	e = G->vr_ttk_e.ofs ();
	// float w = vr_ttk_run - floor(vr_ttk_run / 3) * 3;
	t1 = qbi::floor(G->vr_ttk_run / 3.0f) * 3.0f;
	w = G->vr_ttk_run - t1;
	// vector mid = (e.absmin + e.absmax) * 0.5;
	mid = (E(e)->absmin + E(e)->absmax) * 0.5f;
	// vector to = p.origin - mid;
	to = E(p)->origin - mid;
	// to_z = 0;
	to.z = 0.0f;
	// to = normalize(to);
	to = qbi::normalize(to);
	// vector src = mid + to * 128;
	src = mid + (to * 128.0f);
	// float a1 = 0.5 + vr_ttk_aim * 0.7548776662;
	a1 = 0.5f + (G->vr_ttk_aim * 0.754877687f);
	// float a2 = 0.5 + vr_ttk_aim * 0.5698402910;
	a2 = 0.5f + (G->vr_ttk_aim * 0.569840312f);
	// a1 = a1 - floor(a1);
	a1 = a1 - qbi::floor(a1);
	// a2 = a2 - floor(a2);
	a2 = a2 - qbi::floor(a2);
	// vr_ttk_aim = vr_ttk_aim + 1;
	G->vr_ttk_aim = G->vr_ttk_aim + 1.0f;
	// makevectors(vectoangles(-to));
	QBUILTIN(qb::makevectors, QBUILTINV(qb::vectoangles, glm::vec3(0.0f, 0.0f, 0.0f) - to));
	// vector aim = mid + v_right * (a1 - 0.5) * 0.6 * e.size_x + '0 0 1' * (a2 - 0.5) * 0.6 * e.size_z;
	v0 = (G->v_right * (a1 - 0.5f)) * 0.600000024f;
	v0 = mid + (v0 * E(e)->size.x);
	v1 = (glm::vec3(0.0f, 0.0f, 1.0f) * (a2 - 0.5f)) * 0.600000024f;
	aim = v0 + (v1 * E(e)->size.z);
	// vector dir = normalize(aim - src);
	dir = qbi::normalize(aim - src);
	// entity oself = self;
	oself = G->self.ofs ();
	// self = p;
	G->self = Ent (p);
	// if(w == 2)
	if (w == 2.0f)
	{
		// vr_ttk_nail = launch_spike(aim - dir * 48, dir); // (on the same line, near: a frame or two in flight)
		G->vr_ttk_nail = Ent (qc::launch_spike(aim - (dir * 48.0f), dir));
		// vr_ttk_nail_until = time + 0.5;
		G->vr_ttk_nail_until = G->time + 0.5f;
		// else
		// VR_Hit_Begin(QVR_HITKIND_SHOT, 0, '0 0 0', dir);
	}
	else
	{
		qc::VR_Hit_Begin(G->AID_LAVA_NAILS_, 0.0f, glm::vec3(0.0f, 0.0f, 0.0f), dir);
		// vr_pellet_damage = cvar_hget(w == 0 ? cvarh_vr_dmg_shotgun : cvarh_vr_dmg_super_shotgun);
		if (w == 0.0f)
		{
			ternary = G->cvarh_vr_dmg_shotgun;
		}
		else
		{
			ternary = G->cvarh_vr_dmg_super_shotgun;
		}
		G->vr_pellet_damage = qbi::cvar_hget(ternary);
		// FireBulletsImpl(w == 0 ? 6 : 14, dir, w == 0 ? '0.01 0.01 0' : '0.035 0.025 0', src, 2048, FALSE);
		if (w == 0.0f)
		{
			ternary_77521 = 6.0f;
		}
		else
		{
			ternary_77521 = 14.0f;
		}
		if (w == 0.0f)
		{
			ternary_77522 = glm::vec3(0.00999999978f, 0.00999999978f, 0.0f);
		}
		else
		{
			ternary_77522 = glm::vec3(0.0350000001f, 0.0250000004f, 0.0f);
		}
		qc::FireBulletsImpl(ternary_77521, dir, ternary_77522, src, 2048.0f, G->cVR_OffHand);
		// vr_pellet_damage = 0;
		G->vr_pellet_damage = 0.0f;
		// VR_Hit_End();
		qc::VR_Hit_End();
		// self = oself;
	}
	G->self = Ent (oself);
	// vr_ttk_shots = vr_ttk_shots + 1;
	G->vr_ttk_shots = G->vr_ttk_shots + 1.0f;
	// };
}

// vr_beastarmour_test.qc:953
void VR_TTK_Report ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_TTK_Report, 1);
	float t1 = F(77513); // (read before written on a path: the VM's slot)
	float t, s, w, b, a, ternary, hr, hb, ha, bb, ba, br, t0, t2, t3, t4, t5;
	int line;
	// for(t = 0; t < VR_TTK_TARGETS; t++)
	t = 0.0f;
	for (;;)
	{
		frame.loop (2);
		if (!(t < G->QVR_HS_RIGHT_HIP_HOLSTER_)) break;
		// for(w = 0; w < 3; w++)
		w = 0.0f;
		for (;;)
		{
			frame.loop (2);
			if (!(w < 3.0f)) break;
			// float b = vr_ttk_res[t * 12 + w] / VR_TTK_TRIALS;
			qc::ArrayGet_vr_ttk_res((t * 12.0f) + w);
			b = F(OFS_RETURN) / G->VR_ATT_DAGGER_;
			// string line = sprintf("ttk: %s, %s: bare %g shots (%g s)", VR_TTK_Name(t), VR_TTK_Weapon(w), b, b * VR_TTK_Refire(w));
			I(OFS_RETURN) = qc::VR_TTK_Name(t);
			t0 = F(OFS_RETURN);
			I(OFS_RETURN) = qc::VR_TTK_Weapon(w);
			t1 = F(OFS_RETURN);
			t2 = b * qc::VR_TTK_Refire(w);
			line = QBUILTINI(qb::sprintf, QSTR(59004, "ttk: %s, %s: bare %g shots (%g s)"), t0, t1, b, t2);
			// for(s = 1; s < 4; s++)
			s = 1.0f;
			for (;;)
			{
				frame.loop (2);
				if (!(s < 4.0f)) break;
				// float a = vr_ttk_res[t * 12 + s * 3 + w] / VR_TTK_TRIALS;
				qc::ArrayGet_vr_ttk_res(((t * 12.0f) + (s * 3.0f)) + w);
				a = F(OFS_RETURN) / G->VR_ATT_DAGGER_;
				// line = strcat(line, sprintf("; %s %g (%g s, %gx)", VR_TTK_State(s), a, a * VR_TTK_Refire(w), b > 0 ? rint(a / b * 100) / 100 : 0));
				I(OFS_RETURN) = qc::VR_TTK_State(s);
				t0 = F(OFS_RETURN);
				t1 = a * qc::VR_TTK_Refire(w);
				if (b > 0.0f)
				{
					ternary = qbi::rint((a / b) * 100.0f) / 100.0f;
				}
				else
				{
					ternary = 0.0f;
				}
				QBUILTIN(qb::sprintf, QSTR(59005, "; %s %g (%g s, %gx)"), t0, a, t1, ternary);
				line = QBUILTINI(qb::strcat, line, F(OFS_RETURN));
				// }
				s = s + 1.0f;
			}
			// VR_Test_Print(strcat(line, "\n"));
			qc::VR_Test_Print(QI(QBUILTINF(qb::strcat, line, QSTR(53510, "\n"))));
			// }
			w = w + 1.0f;
		}
		// }
		t = t + 1.0f;
	}
	// for(s = 1; s < 4; s++)
	s = 1.0f;
	for (;;)
	{
		frame.loop (2);
		if (!(s < 4.0f)) break;
		// float hr = 0;
		hr = 0.0f;
		// for(t = 4; t < 6; t++)
		t = 4.0f;
		for (;;)
		{
			frame.loop (2);
			if (!(t < 6.0f)) break;
			// float hb = 0, ha = 0;
			hb = 0.0f;
			ha = 0.0f;
			// for(w = 0; w < 3; w++)
			w = 0.0f;
			for (;;)
			{
				frame.loop (2);
				if (!(w < 3.0f)) break;
				// hb = hb + vr_ttk_res[t * 12 + w];
				hb = hb + (qc::ArrayGet_vr_ttk_res((t * 12.0f) + w), F(OFS_RETURN));
				// ha = ha + vr_ttk_res[t * 12 + s * 3 + w];
				t1 = s * 3.0f;
				ha = ha + (qc::ArrayGet_vr_ttk_res(((t * 12.0f) + t1) + w), F(OFS_RETURN));
				// }
				w = w + 1.0f;
			}
			// hr = hr + ha / max(1, hb) / 2;
			t0 = ha / qbi::max_(1.0f, hb);
			hr = hr + (t0 / 2.0f);
			// }
			t = t + 1.0f;
		}
		// for(t = 0; t < 4; t++)
		t = 0.0f;
		for (;;)
		{
			frame.loop (2);
			if (!(t < 4.0f)) break;
			// float bb = 0, ba = 0;
			bb = 0.0f;
			ba = 0.0f;
			// for(w = 0; w < 3; w++)
			w = 0.0f;
			for (;;)
			{
				frame.loop (2);
				if (!(w < 3.0f)) break;
				// bb = bb + vr_ttk_res[t * 12 + w];
				bb = bb + (qc::ArrayGet_vr_ttk_res((t * 12.0f) + w), F(OFS_RETURN));
				// ba = ba + vr_ttk_res[t * 12 + s * 3 + w];
				t1 = s * 3.0f;
				ba = ba + (qc::ArrayGet_vr_ttk_res(((t * 12.0f) + t1) + w), F(OFS_RETURN));
				// }
				w = w + 1.0f;
			}
			// float br = ba / max(1, bb);
			br = ba / qbi::max_(1.0f, bb);
			// VR_Test_Check(br >= hr * VR_TTK_LO && br <= hr * VR_TTK_HI, sprintf("%s on %s: armoured / bare %g, the humanoids' %g (%g of it)",
			t0 = br >= (hr * G->VR_PARRY_ROCK_) && br <= (hr * G->VR_MELEE_GUN_LAND_);
			// VR_TTK_Name(t), VR_TTK_State(s), rint(br * 100) / 100, rint(hr * 100) / 100, rint(br / max(0.01, hr) * 100) / 100));
			I(OFS_RETURN) = qc::VR_TTK_Name(t);
			t1 = F(OFS_RETURN);
			I(OFS_RETURN) = qc::VR_TTK_State(s);
			t2 = F(OFS_RETURN);
			t3 = qbi::rint(br * 100.0f) / 100.0f;
			t4 = qbi::rint(hr * 100.0f) / 100.0f;
			t5 = br / qbi::max_(0.00999999978f, hr);
			t5 = qbi::rint(t5 * 100.0f) / 100.0f;
			QBUILTIN(qb::sprintf, QSTR(59006, "%s on %s: armoured / bare %g, the humanoids' %g (%g of it)"), t1, t2, t3, t4, t5);
			qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
			// }
			t = t + 1.0f;
		}
		// }
		s = s + 1.0f;
	}
	// };
}

// vr_beastarmour_test.qc:999
void VR_TTK_Frame (float req)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_TTK_Frame, 4);
	float i, ternary, st, ternary_77505, dead, t0, t2;
	int t1 = I(77508); // (read before written on a path: the VM's slot)
	int p, e;
	// entity p = VR_Player();
	p = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53483, "player"));
	// if(req == 22)
	if (req == 22.0f)
	{
		// VR_Test_BeginFlags("armour ttk test", VR_TEST_LOUD);
		qc::VR_Test_BeginFlags(QSTR(59007, "armour ttk test"), G->TRUE_);
		// vr_ttk_busy = TRUE;
		G->vr_ttk_busy = G->TRUE_;
		// vr_ttk_god = p.flags & (FL_GODMODE | FL_NOTARGET);
		G->vr_ttk_god = (float)((int)E(p)->flags & (int)192.0f);
		// p.flags = p.flags | FL_GODMODE | FL_NOTARGET;
		Ent (p).set (&qfields::flags, (float)((int)(float)((int)E(p)->flags | (int)G->QVR_VRBITS0_OFFHAND_RELOADING_) | (int)G->VR_HANDGUARD_MAIN_));
		// for(i = 0; i < 72; i++)
		i = 0.0f;
		for (;;)
		{
			frame.loop (2);
			if (!(i < 72.0f)) break;
			// vr_ttk_res[i] = 0;
			qc::ArraySet_vr_ttk_res(i, 0.0f);
			// }
			i = i + 1.0f;
		}
		// vr_ttk_run = 0;
		G->vr_ttk_run = 0.0f;
		// vr_ttk_trial = 0;
		G->vr_ttk_trial = 0.0f;
		// vr_ttk_step = 0;
		G->vr_ttk_step = 0.0f;
		// vr_ttk_until = time + 1; // (the level settled: the player standing where he spawned)
		G->vr_ttk_until = G->time + 1.0f;
		// return;
		return;
	}
	// if(vr_ttk_step == 0)
	if (G->vr_ttk_step == 0.0f)
	{
		// if(time < vr_ttk_until)
		if (G->time < G->vr_ttk_until)
		{
			// return;
			return;
		}
		// vr_ttk_e = VR_TTK_Spawn(p, floor(vr_ttk_run / 12));
		F(OFS_RETURN) = qbi::floor(G->vr_ttk_run / 12.0f);
		G->vr_ttk_e = Ent (qc::VR_TTK_Spawn(p, F(OFS_RETURN)));
		// vr_ttk_step = 1;
		G->vr_ttk_step = 1.0f;
		// vr_ttk_nail_until = time + 0.6; // (its start_go: up to half a second's spread)
		G->vr_ttk_nail_until = G->time + 0.600000024f;
		// vr_ttk_until = time + 2;
		G->vr_ttk_until = G->time + 2.0f;
		// return;
		return;
	}
	// if(vr_ttk_step == 1)
	if (G->vr_ttk_step == 1.0f)
	{
		// if((vr_ttk_e.takedamage == DAMAGE_NO || time < vr_ttk_nail_until) && time < vr_ttk_until)
		t0 = (E(G->vr_ttk_e)->takedamage == G->cVR_OffHand) || (G->time < G->vr_ttk_nail_until);
		t1 = QI(G->time < G->vr_ttk_until);
		if (t0 && QF(t1))
		{
			// return; // (walkmonster_start_go not run yet)
			return;
		}
		// vr_ttk_own = vr_ttk_e.health;
		G->vr_ttk_own = E(G->vr_ttk_e)->health;
		// vr_ttk_org = vr_ttk_e.origin;
		G->vr_ttk_org = E(G->vr_ttk_e)->origin;
		// vr_ttk_ang = vr_ttk_e.angles;
		G->vr_ttk_ang = E(G->vr_ttk_e)->angles;
		// vr_ttk_frame0 = floor(vr_ttk_run / 12) == 0 ? 69 : 0; // (VR_BAT_FrameA: standing)
		t0 = qbi::floor(G->vr_ttk_run / 12.0f) == 0.0f;
		if (QI(t0))
		{
			ternary = 69.0f;
		}
		else
		{
			ternary = 0.0f;
		}
		G->vr_ttk_frame0 = ternary;
		// vr_ttk_step = 3;
		G->vr_ttk_step = 3.0f;
	}
	// entity e = vr_ttk_e;
	e = G->vr_ttk_e.ofs ();
	// if(vr_ttk_step == 3)
	if (G->vr_ttk_step == 3.0f)
	{
		// float st = floor(vr_ttk_run / 3) - floor(vr_ttk_run / 12) * 4;
		t0 = qbi::floor(G->vr_ttk_run / 3.0f);
		t1 = QI(qbi::floor(G->vr_ttk_run / 12.0f) * 4.0f);
		st = t0 - QF(t1);
		// VR_AgArmor_Give(e, VR_TTK_Type(st), st > 0 ? VR_TTK_Mask(st) : 0);
		F(OFS_RETURN) = qc::VR_TTK_Type(st);
		t1 = QI(F(OFS_RETURN));
		if (st > 0.0f)
		{
			t0 = qc::VR_TTK_Mask(st);
			ternary_77505 = t0;
		}
		else
		{
			ternary_77505 = 0.0f;
		}
		qc::VR_AgArmor_Give(e, QF(t1), ternary_77505);
		// e.health = vr_ttk_own + 100000;
		Ent (e).set (&qfields::health, G->vr_ttk_own + 100000.0f);
		// VR_TTK_Hold(e);
		qc::VR_TTK_Hold(e);
		// vr_ttk_shots = 0;
		G->vr_ttk_shots = 0.0f;
		// vr_ttk_aim = 0;
		G->vr_ttk_aim = 0.0f;
		// vr_ttk_nail = world;
		G->vr_ttk_nail = G->world;
		// vr_ttk_step = 2;
		G->vr_ttk_step = 2.0f;
		// vr_ttk_until = time + 120;
		G->vr_ttk_until = G->time + 120.0f;
		// return;
		return;
	}
	// VR_TTK_Hold(e); // (every frame: a hit's flinch never carries it out of the next nail's way)
	qc::VR_TTK_Hold(e);
	// if(vr_ttk_nail != world && vr_ttk_nail.modelindex != 0 && vr_ttk_nail.classname == "spike" && time < vr_ttk_nail_until)
	t0 = G->vr_ttk_nail != G->world;
	if (QI(t0))
	{
		t1 = QI(E(G->vr_ttk_nail)->modelindex != 0.0f);
	}
	t0 = t0 && QF(t1);
	if (QI(t0))
	{
		t1 = QI(QCPP_SEQ(E(G->vr_ttk_nail)->classname, QSTR(55218, "spike")));
	}
	t0 = t0 && QF(t1);
	if (t0 && (G->time < G->vr_ttk_nail_until))
	{
		// return;
		return;
	}
	// vr_ttk_nail = world;
	G->vr_ttk_nail = G->world;
	// float dead = vr_ttk_own + 100000 - e.health >= vr_ttk_own || e.modelindex == 0;
	t1 = QI(E(e)->health);
	t0 = ((G->vr_ttk_own + 100000.0f) - QF(t1)) >= G->vr_ttk_own;
	if (!QI(t0))
	{
		t1 = QI(E(e)->modelindex == 0.0f);
	}
	dead = t0 || QF(t1);
	// if(!dead && vr_ttk_shots < VR_TTK_MAXSHOTS && time < vr_ttk_until)
	t0 = (!dead) && (G->vr_ttk_shots < G->GH_HOLD_SPEED_);
	if (t0 && (G->time < G->vr_ttk_until))
	{
		// VR_TTK_Fire(p);
		qc::VR_TTK_Fire(p);
		// return;
		return;
	}
	// if(!dead)
	if (!QI(dead))
	{
		// VR_Test_Check(FALSE, sprintf("%s, %s, %s: not killed after %g shots (took %g of %g; timed out)", VR_TTK_Name(floor(vr_ttk_run / 12)),
		I(OFS_RETURN) = qc::VR_TTK_Name(qbi::floor(G->vr_ttk_run / 12.0f));
		// VR_TTK_State(floor(vr_ttk_run / 3) - floor(vr_ttk_run / 12) * 4), VR_TTK_Weapon(vr_ttk_run - floor(vr_ttk_run / 3) * 3),
		t0 = F(OFS_RETURN);
		t1 = QI(qbi::floor(G->vr_ttk_run / 3.0f));
		t2 = qbi::floor(G->vr_ttk_run / 12.0f) * 4.0f;
		I(OFS_RETURN) = qc::VR_TTK_State(QF(t1) - t2);
		t1 = QI(F(OFS_RETURN));
		t2 = qbi::floor(G->vr_ttk_run / 3.0f) * 3.0f;
		I(OFS_RETURN) = qc::VR_TTK_Weapon(G->vr_ttk_run - t2);
		// vr_ttk_shots, vr_ttk_own + 100000 - e.health, vr_ttk_own));
		QBUILTIN(qb::sprintf, QSTR(59009, "%s, %s, %s: not killed after %g shots (took %g of %g; timed ..."), t0, t1, F(OFS_RETURN), G->vr_ttk_shots, (G->vr_ttk_own + 100000.0f) - E(e)->health, G->vr_ttk_own);
		qc::VR_Test_Check(G->cVR_OffHand, QI(F(OFS_RETURN)));
	}
	// vr_ttk_res[vr_ttk_run] = vr_ttk_res[vr_ttk_run] + vr_ttk_shots;
	qc::ArrayGet_vr_ttk_res(G->vr_ttk_run);
	qc::ArraySet_vr_ttk_res(G->vr_ttk_run, F(OFS_RETURN) + G->vr_ttk_shots);
	// vr_ttk_run = vr_ttk_run + 1;
	G->vr_ttk_run = G->vr_ttk_run + 1.0f;
	// vr_ttk_step = 3;
	G->vr_ttk_step = 3.0f;
	// if(vr_ttk_run - floor(vr_ttk_run / 12) * 12 != 0)
	t0 = qbi::floor(G->vr_ttk_run / 12.0f) * 12.0f;
	if ((G->vr_ttk_run - t0) != 0.0f)
	{
		// return; // (this body's next run)
		return;
	}
	// vr_ttk_trial = vr_ttk_trial + 1;
	G->vr_ttk_trial = G->vr_ttk_trial + 1.0f;
	// if(vr_ttk_trial < VR_TTK_TRIALS)
	if (G->vr_ttk_trial < G->VR_ATT_DAGGER_)
	{
		// vr_ttk_run = vr_ttk_run - 12; // (its runs again)
		G->vr_ttk_run = G->vr_ttk_run - 12.0f;
		// return;
		return;
	}
	// vr_ttk_trial = 0;
	G->vr_ttk_trial = 0.0f;
	// if(e.modelindex != 0)
	if (E(e)->modelindex != 0.0f)
	{
		// remove(e);
		QBUILTIN(qb::remove, e);
	}
	// vr_ttk_e = world;
	G->vr_ttk_e = G->world;
	// vr_ttk_step = 0;
	G->vr_ttk_step = 0.0f;
	// if(vr_ttk_run < VR_TTK_TARGETS * 12)
	if (G->vr_ttk_run < 72.0f)
	{
		// return;
		return;
	}
	// VR_TTK_Report();
	qc::VR_TTK_Report();
	// p.flags = p.flags - (p.flags & (FL_GODMODE | FL_NOTARGET)) + vr_ttk_god;
	t0 = (E(p)->flags - (float)((int)E(p)->flags & (int)192.0f)) + G->vr_ttk_god;
	Ent (p).set (&qfields::flags, t0);
	// vr_ttk_busy = FALSE;
	G->vr_ttk_busy = G->cVR_OffHand;
	// VR_Test_Verdict();
	qc::VR_Test_Verdict();
	// };
}

// vr_beastarmour_test.qc:1114
float VR_BMP_Pieces (int e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_BMP_Pieces, 2);
	float b, n, ternary, t0;
	glm::vec3 v0;
	// float b, n = 0;
	n = 0.0f;
	// for(b = 0; b < VR_AR_SLOTS; b++)
	b = 0.0f;
	for (;;)
	{
		frame.loop (2);
		if (!(b < G->VR_GRAB_AMMO_POUCH_)) break;
		// n = n + (VR_AgArmor_On(e, b) ? ragdollbone(e, [3, b, 0], QVR_ARMOR_BEAST) : 0);
		t0 = qc::VR_AgArmor_On(e, b) != 0.0f;
		if (QI(t0))
		{
			v0.x = 3.0f;
			v0.y = b;
			v0.z = 0.0f;
			t0 = QBUILTINF(qb::ragdollbone, e, v0, G->QVR_ARMOR_BEAST_);
			ternary = t0;
		}
		else
		{
			ternary = 0.0f;
		}
		n = n + ternary;
		// }
		b = b + 1.0f;
	}
	// return n;
	return n;
}

// vr_beastarmour_test.qc:1124
void VR_BMP_Say (int e, int what)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_BMP_Say, 2);
	// bprint(sprintf("beastmp: %s mask %g pieces %g wear %g/%g debris %g health %g\n", what, e.vr_ar_mask, VR_BMP_Pieces(e),
	F(OFS_RETURN) = qc::VR_BMP_Pieces(e);
	// e.vr_ar_wear, e.vr_ar_wear2, vr_ar_debris_made, e.health));
	QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(59010, "beastmp: %s mask %g pieces %g wear %g/%g debris %g health %g..."), what, E(e)->vr_ar_mask, F(OFS_RETURN), E(e)->vr_ar_wear, E(e)->vr_ar_wear2, G->vr_ar_debris_made, E(e)->health));
	// };
}

// vr_beastarmour_test.qc:1130
void VR_BMP_Kill (int e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_BMP_Kill, 10);
	float type;
	// e.health = 2;
	Ent (e).set (&qfields::health, 2.0f);
	// float type = e.vr_ar_type;
	type = E(e)->vr_ar_type;
	// e.vr_ar_type = 0; // (the killing blow past its plates)
	Ent (e).set (&qfields::vr_ar_type, 0.0f);
	// T_Damage(e, world, world, 5);
	qc::T_Damage(e, G->world.ofs (), G->world.ofs (), 5.0f);
	// e.vr_ar_type = type;
	Ent (e).set (&qfields::vr_ar_type, type);
	// };
}

// vr_beastarmour_test.qc:1139
void VR_BMP_Frame (float req)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_BMP_Frame, 4);
	int p;
	// entity p = VR_Player();
	p = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53483, "player"));
	// if(req == 25)
	if (req == 25.0f)
	{
		// p.flags = p.flags | FL_NOTARGET;
		Ent (p).set (&qfields::flags, (float)((int)E(p)->flags | (int)G->VR_HANDGUARD_MAIN_));
		// vr_bmp_ogre = VR_BAT_SpawnOwn(p, 1, -40, 170, 0);
		G->vr_bmp_ogre = Ent (qc::VR_BAT_SpawnOwn(p, 1.0f, -40.0f, 170.0f, 0.0f));
		// vr_bmp_scrag = VR_BAT_SpawnOwn(p, 2, 40, 150, 0);
		G->vr_bmp_scrag = Ent (qc::VR_BAT_SpawnOwn(p, 2.0f, 40.0f, 150.0f, 0.0f));
		// VR_AgArmor_Give(vr_bmp_ogre, 2, 1023);
		qc::VR_AgArmor_Give(G->vr_bmp_ogre.ofs (), 2.0f, 1023.0f);
		// VR_AgArmor_Give(vr_bmp_scrag, 2, 1023);
		qc::VR_AgArmor_Give(G->vr_bmp_scrag.ofs (), 2.0f, 1023.0f);
		// else if(req == 26 && vr_bmp_ogre && vr_bmp_scrag)
	}
	else if (((req == 26.0f) && G->vr_bmp_ogre.bits ()) && G->vr_bmp_scrag.bits ())
	{
		// VR_AgArmor_Break(vr_bmp_ogre, 10);
		qc::VR_AgArmor_Break(G->vr_bmp_ogre.ofs (), 10.0f);
		// VR_AgArmor_Break(vr_bmp_scrag, 13);
		qc::VR_AgArmor_Break(G->vr_bmp_scrag.ofs (), 13.0f);
		// vr_bmp_ogre.vr_ar_wear = VR_AgArmor_Bit(0);
		F(OFS_RETURN) = qc::VR_AgArmor_Bit(0.0f);
		Ent (G->vr_bmp_ogre).set (&qfields::vr_ar_wear, F(OFS_RETURN));
		// else if(req == 27 && vr_bmp_ogre && vr_bmp_scrag)
	}
	else if (((req == 27.0f) && G->vr_bmp_ogre.bits ()) && G->vr_bmp_scrag.bits ())
	{
		// VR_BMP_Kill(vr_bmp_ogre);
		qc::VR_BMP_Kill(G->vr_bmp_ogre.ofs ());
		// VR_BMP_Kill(vr_bmp_scrag);
		qc::VR_BMP_Kill(G->vr_bmp_scrag.ofs ());
	}
	// if(vr_bmp_ogre && vr_bmp_scrag)
	if (G->vr_bmp_ogre.bits () && G->vr_bmp_scrag.bits ())
	{
		// VR_BMP_Say(vr_bmp_ogre, "ogre");
		qc::VR_BMP_Say(G->vr_bmp_ogre.ofs (), QSTR(55674, "ogre"));
		// VR_BMP_Say(vr_bmp_scrag, "scrag");
		qc::VR_BMP_Say(G->vr_bmp_scrag.ofs (), QSTR(58996, "scrag"));
	}
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ArraySet_vr_bat_size0 ()
{
	float *const qg = qcvm->globals;
	qc::ArraySet_vr_bat_size0 (F(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void ArrayGet_vr_bat_size0 ()
{
	float *const qg = qcvm->globals;
	qc::ArrayGet_vr_bat_size0 (F(OFS_PARM0));
}
void ArrayGet_vr_bat_spread ()
{
	float *const qg = qcvm->globals;
	qc::ArrayGet_vr_bat_spread (F(OFS_PARM0));
}
void ArraySet_vr_bat_spread ()
{
	float *const qg = qcvm->globals;
	qc::ArraySet_vr_bat_spread (F(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void ArrayGet_vr_ttk_res ()
{
	float *const qg = qcvm->globals;
	qc::ArrayGet_vr_ttk_res (F(OFS_PARM0));
}
void ArraySet_vr_ttk_res ()
{
	float *const qg = qcvm->globals;
	qc::ArraySet_vr_ttk_res (F(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void VR_BAT_Ent ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::VR_BAT_Ent (F(OFS_PARM0));
}
void VR_BAT_Spawn ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::VR_BAT_Spawn (I(OFS_PARM0), F(OFS_PARM1), F(OFS_PARM2), F(OFS_PARM3), F(OFS_PARM4));
}
void VR_BAT_SpawnOwn ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::VR_BAT_SpawnOwn (I(OFS_PARM0), F(OFS_PARM1), F(OFS_PARM2), F(OFS_PARM3), F(OFS_PARM4));
}
void VR_BAT_Hit ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_BAT_Hit (I(OFS_PARM0), QV(OFS_PARM1), F(OFS_PARM2));
}
void VR_BAT_Slots ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_BAT_Slots (F(OFS_PARM0));
}
void VR_BAT_Group ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_BAT_Group (F(OFS_PARM0));
}
void VR_BAT_CuirassWorn ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_BAT_CuirassWorn (F(OFS_PARM0));
}
void VR_BAT_PairB ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_BAT_PairB (F(OFS_PARM0));
}
void VR_BAT_Frames ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_BAT_Frames (F(OFS_PARM0));
}
void VR_BAT_SizeSpread ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_BAT_SizeSpread (F(OFS_PARM0), F(OFS_PARM1));
}
void VR_BAT_FrameA ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_BAT_FrameA (F(OFS_PARM0));
}
void VR_BAT_FrameB ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_BAT_FrameB (F(OFS_PARM0));
}
void VR_BAT_Count ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_BAT_Count (I(OFS_PARM0));
}
void VR_BAT_LimbAt ()
{
	float *const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_BAT_LimbAt (I(OFS_PARM0));
	QSETV(OFS_RETURN, r);
}
void VR_BAT_RecordA ()
{
	float *const qg = qcvm->globals;
	qc::VR_BAT_RecordA (F(OFS_PARM0), I(OFS_PARM1), F(OFS_PARM2));
	QCPP_DONEG();
}
void VR_BAT_BreakPart ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_BAT_BreakPart (I(OFS_PARM0), F(OFS_PARM1));
}
void VR_BAT_PartsAlone ()
{
	float *const qg = qcvm->globals;
	qc::VR_BAT_PartsAlone (I(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void VR_BAT_TailCutPrepare ()
{
	float *const qg = qcvm->globals;
	qc::VR_BAT_TailCutPrepare ();
	QCPP_DONEG();
}
void VR_BAT_TailCut ()
{
	float *const qg = qcvm->globals;
	qc::VR_BAT_TailCut (I(OFS_PARM0));
	QCPP_DONEG();
}
void VR_BAT_Frame ()
{
	float *const qg = qcvm->globals;
	qc::VR_BAT_Frame (F(OFS_PARM0));
	QCPP_DONEG();
}
void VR_DLT_Name ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::VR_DLT_Name (F(OFS_PARM0));
}
void VR_DLT_Spawn ()
{
	float *const qg = qcvm->globals;
	qc::VR_DLT_Spawn (I(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void VR_DLT_Move ()
{
	float *const qg = qcvm->globals;
	qc::VR_DLT_Move (I(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void VR_DLT_Frame ()
{
	float *const qg = qcvm->globals;
	qc::VR_DLT_Frame (F(OFS_PARM0));
	QCPP_DONEG();
}
void VR_ARC_Alive ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_ARC_Alive ();
}
void VR_ARC_Shots ()
{
	float *const qg = qcvm->globals;
	qc::VR_ARC_Shots (I(OFS_PARM0));
	QCPP_DONEG();
}
void VR_ARC_Frame ()
{
	float *const qg = qcvm->globals;
	qc::VR_ARC_Frame (F(OFS_PARM0));
	QCPP_DONEG();
}
void VR_TTK_Name ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::VR_TTK_Name (F(OFS_PARM0));
}
void VR_TTK_Weapon ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::VR_TTK_Weapon (F(OFS_PARM0));
}
void VR_TTK_Refire ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_TTK_Refire (F(OFS_PARM0));
}
void VR_TTK_State ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::VR_TTK_State (F(OFS_PARM0));
}
void VR_TTK_Type ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_TTK_Type (F(OFS_PARM0));
}
void VR_TTK_Mask ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_TTK_Mask (F(OFS_PARM0));
}
void VR_TTK_Spawn ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::VR_TTK_Spawn (I(OFS_PARM0), F(OFS_PARM1));
}
void VR_TTK_Hold ()
{
	float *const qg = qcvm->globals;
	qc::VR_TTK_Hold (I(OFS_PARM0));
	QCPP_DONEG();
}
void VR_TTK_Fire ()
{
	float *const qg = qcvm->globals;
	qc::VR_TTK_Fire (I(OFS_PARM0));
	QCPP_DONEG();
}
void VR_TTK_Report ()
{
	float *const qg = qcvm->globals;
	qc::VR_TTK_Report ();
	QCPP_DONEG();
}
void VR_TTK_Frame ()
{
	float *const qg = qcvm->globals;
	qc::VR_TTK_Frame (F(OFS_PARM0));
	QCPP_DONEG();
}
void VR_BMP_Pieces ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_BMP_Pieces (I(OFS_PARM0));
}
void VR_BMP_Say ()
{
	float *const qg = qcvm->globals;
	qc::VR_BMP_Say (I(OFS_PARM0), I(OFS_PARM1));
	QCPP_DONEG();
}
void VR_BMP_Kill ()
{
	float *const qg = qcvm->globals;
	qc::VR_BMP_Kill (I(OFS_PARM0));
	QCPP_DONEG();
}
void VR_BMP_Frame ()
{
	float *const qg = qcvm->globals;
	qc::VR_BMP_Frame (F(OFS_PARM0));
	QCPP_DONEG();
}
} // namespace qct

#endif // QVR_TESTS
