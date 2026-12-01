// vr_run_pickups.cpp -- the game code of QuakeC's vr_run_pickups.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/vr_run.h"
#include "decls/vr.h"
#include "decls/vr_ad.h"
#include "decls/vr_mg3.h"
#include "gview/vr_run_pickups.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace g
{
constexpr int VR_RPK_ITEMS_ = 13457;
constexpr int vr_rpk_rcls = 13600;
constexpr int vr_rpk_rsf = 13648;
constexpr int vr_rpk_rcat = 13696;
constexpr int vr_rpk_rtier = 13744;
constexpr int vr_rpk_rwid = 13792;
constexpr int vr_rpk_raid = 13840;
constexpr int vr_rpk_rad = 13888;
constexpr int vr_rpk_bad = 13401;
constexpr int vr_rpk_cand = 13950;
} // namespace g
namespace fld
{
constexpr int vr_rpk_mask = 2118;
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_RPK_Add = 2967;
constexpr int VR_RPK_WeaponTier = 2968;
constexpr int VR_RPK_Build = 2969;
constexpr int VR_RPK_Load = 2970;
constexpr int VR_RPK_Spawn = 2971;
constexpr int VR_RPK_RowOf = 2972;
constexpr int VR_RPK_Unclassified = 2973;
constexpr int VR_RPK_AmmoBit = 2974;
constexpr int VR_RPK_HeldMask = 2975;
constexpr int VR_RPK_Protected = 2976;
constexpr int VR_RunPickups_ItemSpawned = 2977;
constexpr int VR_RPK_Roll = 2978;
constexpr int VR_RPK_Allowed = 2979;
constexpr int VR_RPK_Candidates = 2980;
constexpr int VR_RPK_Corner = 2981;
constexpr int VR_RPK_Make = 2982;
constexpr int VR_RPK_NearMask = 2983;
constexpr int VR_RPK_One = 2984;
constexpr int VR_RunPickups_MapSpawned = 2985;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm anything_goes {57197}; // "anything goes"
constexpr game::StrImm assertion_failure_nl_vr_rpk_add {57163}; // "Assertion failure!\n'VR_RPK_Add' at 108\nExpression is fa..."
constexpr game::StrImm balanced {57198}; // "balanced"
constexpr game::StrImm bounds_check_failed_0_g_g {76598}; // "bounds check failed (0 <= %g < %g is false)\n"
constexpr game::StrImm bounds_check_failed_nl {76599}; // "bounds check failed\n"
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm item_armorinv {57180}; // "item_armorinv"
constexpr game::StrImm item_armorinv_2 {51090}; // "item_armorInv"
constexpr game::StrImm item_health {54263}; // "item_health"
constexpr game::StrImm pickup_tier {57171}; // "pickup_tier"
constexpr game::StrImm randomized_pickups_s_g_of_g {57196}; // "Randomized pickups (%s): %g of %g items swapped, %g kept ..."
constexpr game::StrImm randomized_pickups_s_is_not_classified {
    57182}; // "Randomized pickups: %s is not classified: pickup_tier in ..."
constexpr game::StrImm randomized_pickups_s_weapon_g_is {57181}; // "Randomized pickups: %s (weapon %g) is not classified: pic..."
constexpr game::StrImm vr {57195}; // "vr"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// vr_run_pickups.qc:97
void ArraySet_vr_rpk_rcls (float indexs___, int value___)
{
	QCPP_ENTERF (24845);
	// nosave string vr_rpk_rcls[RPK_ROWS_MAX];
	if (!(indexs___ < 0.0f))
	{
		if (!(indexs___ >= 48.0f))
		{
			if (indexs___ < 25.0f)
			{
				if (indexs___ < 13.0f)
				{
					if (indexs___ < 7.0f)
					{
						if (indexs___ < 4.0f)
						{
							if (indexs___ < 1.0f)
							{
								G->vr_rpk_rcls[0] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 2.0f)
							{
								G->vr_rpk_rcls[1] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 3.0f)
							{
								G->vr_rpk_rcls[2] = value___;
								QCPP_LEAVE ();
								return;
							}
						}
						if (indexs___ < 4.0f)
						{
							G->vr_rpk_rcls[3] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 5.0f)
						{
							G->vr_rpk_rcls[4] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 6.0f)
						{
							G->vr_rpk_rcls[5] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 10.0f)
					{
						if (indexs___ < 7.0f)
						{
							G->vr_rpk_rcls[6] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 8.0f)
						{
							G->vr_rpk_rcls[7] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 9.0f)
						{
							G->vr_rpk_rcls[8] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 10.0f)
					{
						G->vr_rpk_rcls[9] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 11.0f)
					{
						G->vr_rpk_rcls[10] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 12.0f)
					{
						G->vr_rpk_rcls[11] = value___;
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
							G->vr_rpk_rcls[12] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 14.0f)
						{
							G->vr_rpk_rcls[13] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 15.0f)
						{
							G->vr_rpk_rcls[14] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 16.0f)
					{
						G->vr_rpk_rcls[15] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 17.0f)
					{
						G->vr_rpk_rcls[16] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 18.0f)
					{
						G->vr_rpk_rcls[17] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 22.0f)
				{
					if (indexs___ < 19.0f)
					{
						G->vr_rpk_rcls[18] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 20.0f)
					{
						G->vr_rpk_rcls[19] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 21.0f)
					{
						G->vr_rpk_rcls[20] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 22.0f)
				{
					G->vr_rpk_rcls[21] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 23.0f)
				{
					G->vr_rpk_rcls[22] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 24.0f)
				{
					G->vr_rpk_rcls[23] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 37.0f)
			{
				if (indexs___ < 31.0f)
				{
					if (indexs___ < 28.0f)
					{
						if (indexs___ < 25.0f)
						{
							G->vr_rpk_rcls[24] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 26.0f)
						{
							G->vr_rpk_rcls[25] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 27.0f)
						{
							G->vr_rpk_rcls[26] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 28.0f)
					{
						G->vr_rpk_rcls[27] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 29.0f)
					{
						G->vr_rpk_rcls[28] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 30.0f)
					{
						G->vr_rpk_rcls[29] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 34.0f)
				{
					if (indexs___ < 31.0f)
					{
						G->vr_rpk_rcls[30] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 32.0f)
					{
						G->vr_rpk_rcls[31] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 33.0f)
					{
						G->vr_rpk_rcls[32] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 34.0f)
				{
					G->vr_rpk_rcls[33] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 35.0f)
				{
					G->vr_rpk_rcls[34] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 36.0f)
				{
					G->vr_rpk_rcls[35] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 43.0f)
			{
				if (indexs___ < 40.0f)
				{
					if (indexs___ < 37.0f)
					{
						G->vr_rpk_rcls[36] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 38.0f)
					{
						G->vr_rpk_rcls[37] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 39.0f)
					{
						G->vr_rpk_rcls[38] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 40.0f)
				{
					G->vr_rpk_rcls[39] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 41.0f)
				{
					G->vr_rpk_rcls[40] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 42.0f)
				{
					G->vr_rpk_rcls[41] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 46.0f)
			{
				if (indexs___ < 43.0f)
				{
					G->vr_rpk_rcls[42] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 44.0f)
				{
					G->vr_rpk_rcls[43] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 45.0f)
				{
					G->vr_rpk_rcls[44] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 46.0f)
			{
				G->vr_rpk_rcls[45] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 47.0f)
			{
				G->vr_rpk_rcls[46] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 48.0f)
			{
				G->vr_rpk_rcls[47] = value___;
				QCPP_LEAVE ();
				return;
			}
		}
	}
	bi::error (qstr::bounds_check_failed_nl);
	QCPP_LEAVE ();
	return;
}

// vr_run_pickups.qc:98
void ArraySet_vr_rpk_rsf (float indexs___, float value___)
{
	QCPP_ENTERF (24846);
	// nosave float vr_rpk_rsf[RPK_ROWS_MAX];
	if (!(indexs___ < 0.0f))
	{
		if (!(indexs___ >= 48.0f))
		{
			if (indexs___ < 25.0f)
			{
				if (indexs___ < 13.0f)
				{
					if (indexs___ < 7.0f)
					{
						if (indexs___ < 4.0f)
						{
							if (indexs___ < 1.0f)
							{
								G->vr_rpk_rsf[0] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 2.0f)
							{
								G->vr_rpk_rsf[1] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 3.0f)
							{
								G->vr_rpk_rsf[2] = value___;
								QCPP_LEAVE ();
								return;
							}
						}
						if (indexs___ < 4.0f)
						{
							G->vr_rpk_rsf[3] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 5.0f)
						{
							G->vr_rpk_rsf[4] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 6.0f)
						{
							G->vr_rpk_rsf[5] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 10.0f)
					{
						if (indexs___ < 7.0f)
						{
							G->vr_rpk_rsf[6] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 8.0f)
						{
							G->vr_rpk_rsf[7] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 9.0f)
						{
							G->vr_rpk_rsf[8] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 10.0f)
					{
						G->vr_rpk_rsf[9] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 11.0f)
					{
						G->vr_rpk_rsf[10] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 12.0f)
					{
						G->vr_rpk_rsf[11] = value___;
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
							G->vr_rpk_rsf[12] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 14.0f)
						{
							G->vr_rpk_rsf[13] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 15.0f)
						{
							G->vr_rpk_rsf[14] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 16.0f)
					{
						G->vr_rpk_rsf[15] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 17.0f)
					{
						G->vr_rpk_rsf[16] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 18.0f)
					{
						G->vr_rpk_rsf[17] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 22.0f)
				{
					if (indexs___ < 19.0f)
					{
						G->vr_rpk_rsf[18] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 20.0f)
					{
						G->vr_rpk_rsf[19] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 21.0f)
					{
						G->vr_rpk_rsf[20] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 22.0f)
				{
					G->vr_rpk_rsf[21] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 23.0f)
				{
					G->vr_rpk_rsf[22] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 24.0f)
				{
					G->vr_rpk_rsf[23] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 37.0f)
			{
				if (indexs___ < 31.0f)
				{
					if (indexs___ < 28.0f)
					{
						if (indexs___ < 25.0f)
						{
							G->vr_rpk_rsf[24] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 26.0f)
						{
							G->vr_rpk_rsf[25] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 27.0f)
						{
							G->vr_rpk_rsf[26] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 28.0f)
					{
						G->vr_rpk_rsf[27] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 29.0f)
					{
						G->vr_rpk_rsf[28] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 30.0f)
					{
						G->vr_rpk_rsf[29] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 34.0f)
				{
					if (indexs___ < 31.0f)
					{
						G->vr_rpk_rsf[30] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 32.0f)
					{
						G->vr_rpk_rsf[31] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 33.0f)
					{
						G->vr_rpk_rsf[32] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 34.0f)
				{
					G->vr_rpk_rsf[33] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 35.0f)
				{
					G->vr_rpk_rsf[34] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 36.0f)
				{
					G->vr_rpk_rsf[35] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 43.0f)
			{
				if (indexs___ < 40.0f)
				{
					if (indexs___ < 37.0f)
					{
						G->vr_rpk_rsf[36] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 38.0f)
					{
						G->vr_rpk_rsf[37] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 39.0f)
					{
						G->vr_rpk_rsf[38] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 40.0f)
				{
					G->vr_rpk_rsf[39] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 41.0f)
				{
					G->vr_rpk_rsf[40] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 42.0f)
				{
					G->vr_rpk_rsf[41] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 46.0f)
			{
				if (indexs___ < 43.0f)
				{
					G->vr_rpk_rsf[42] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 44.0f)
				{
					G->vr_rpk_rsf[43] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 45.0f)
				{
					G->vr_rpk_rsf[44] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 46.0f)
			{
				G->vr_rpk_rsf[45] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 47.0f)
			{
				G->vr_rpk_rsf[46] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 48.0f)
			{
				G->vr_rpk_rsf[47] = value___;
				QCPP_LEAVE ();
				return;
			}
		}
	}
	bi::error (qstr::bounds_check_failed_nl);
	QCPP_LEAVE ();
	return;
}

// vr_run_pickups.qc:99
void ArraySet_vr_rpk_rcat (float indexs___, float value___)
{
	QCPP_ENTERF (24847);
	// nosave float vr_rpk_rcat[RPK_ROWS_MAX];
	if (!(indexs___ < 0.0f))
	{
		if (!(indexs___ >= 48.0f))
		{
			if (indexs___ < 25.0f)
			{
				if (indexs___ < 13.0f)
				{
					if (indexs___ < 7.0f)
					{
						if (indexs___ < 4.0f)
						{
							if (indexs___ < 1.0f)
							{
								G->vr_rpk_rcat[0] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 2.0f)
							{
								G->vr_rpk_rcat[1] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 3.0f)
							{
								G->vr_rpk_rcat[2] = value___;
								QCPP_LEAVE ();
								return;
							}
						}
						if (indexs___ < 4.0f)
						{
							G->vr_rpk_rcat[3] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 5.0f)
						{
							G->vr_rpk_rcat[4] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 6.0f)
						{
							G->vr_rpk_rcat[5] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 10.0f)
					{
						if (indexs___ < 7.0f)
						{
							G->vr_rpk_rcat[6] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 8.0f)
						{
							G->vr_rpk_rcat[7] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 9.0f)
						{
							G->vr_rpk_rcat[8] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 10.0f)
					{
						G->vr_rpk_rcat[9] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 11.0f)
					{
						G->vr_rpk_rcat[10] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 12.0f)
					{
						G->vr_rpk_rcat[11] = value___;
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
							G->vr_rpk_rcat[12] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 14.0f)
						{
							G->vr_rpk_rcat[13] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 15.0f)
						{
							G->vr_rpk_rcat[14] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 16.0f)
					{
						G->vr_rpk_rcat[15] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 17.0f)
					{
						G->vr_rpk_rcat[16] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 18.0f)
					{
						G->vr_rpk_rcat[17] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 22.0f)
				{
					if (indexs___ < 19.0f)
					{
						G->vr_rpk_rcat[18] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 20.0f)
					{
						G->vr_rpk_rcat[19] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 21.0f)
					{
						G->vr_rpk_rcat[20] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 22.0f)
				{
					G->vr_rpk_rcat[21] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 23.0f)
				{
					G->vr_rpk_rcat[22] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 24.0f)
				{
					G->vr_rpk_rcat[23] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 37.0f)
			{
				if (indexs___ < 31.0f)
				{
					if (indexs___ < 28.0f)
					{
						if (indexs___ < 25.0f)
						{
							G->vr_rpk_rcat[24] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 26.0f)
						{
							G->vr_rpk_rcat[25] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 27.0f)
						{
							G->vr_rpk_rcat[26] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 28.0f)
					{
						G->vr_rpk_rcat[27] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 29.0f)
					{
						G->vr_rpk_rcat[28] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 30.0f)
					{
						G->vr_rpk_rcat[29] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 34.0f)
				{
					if (indexs___ < 31.0f)
					{
						G->vr_rpk_rcat[30] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 32.0f)
					{
						G->vr_rpk_rcat[31] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 33.0f)
					{
						G->vr_rpk_rcat[32] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 34.0f)
				{
					G->vr_rpk_rcat[33] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 35.0f)
				{
					G->vr_rpk_rcat[34] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 36.0f)
				{
					G->vr_rpk_rcat[35] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 43.0f)
			{
				if (indexs___ < 40.0f)
				{
					if (indexs___ < 37.0f)
					{
						G->vr_rpk_rcat[36] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 38.0f)
					{
						G->vr_rpk_rcat[37] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 39.0f)
					{
						G->vr_rpk_rcat[38] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 40.0f)
				{
					G->vr_rpk_rcat[39] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 41.0f)
				{
					G->vr_rpk_rcat[40] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 42.0f)
				{
					G->vr_rpk_rcat[41] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 46.0f)
			{
				if (indexs___ < 43.0f)
				{
					G->vr_rpk_rcat[42] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 44.0f)
				{
					G->vr_rpk_rcat[43] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 45.0f)
				{
					G->vr_rpk_rcat[44] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 46.0f)
			{
				G->vr_rpk_rcat[45] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 47.0f)
			{
				G->vr_rpk_rcat[46] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 48.0f)
			{
				G->vr_rpk_rcat[47] = value___;
				QCPP_LEAVE ();
				return;
			}
		}
	}
	bi::error (qstr::bounds_check_failed_nl);
	QCPP_LEAVE ();
	return;
}

// vr_run_pickups.qc:100
void ArraySet_vr_rpk_rtier (float indexs___, float value___)
{
	QCPP_ENTERF (24848);
	// nosave float vr_rpk_rtier[RPK_ROWS_MAX];
	if (!(indexs___ < 0.0f))
	{
		if (!(indexs___ >= 48.0f))
		{
			if (indexs___ < 25.0f)
			{
				if (indexs___ < 13.0f)
				{
					if (indexs___ < 7.0f)
					{
						if (indexs___ < 4.0f)
						{
							if (indexs___ < 1.0f)
							{
								G->vr_rpk_rtier[0] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 2.0f)
							{
								G->vr_rpk_rtier[1] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 3.0f)
							{
								G->vr_rpk_rtier[2] = value___;
								QCPP_LEAVE ();
								return;
							}
						}
						if (indexs___ < 4.0f)
						{
							G->vr_rpk_rtier[3] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 5.0f)
						{
							G->vr_rpk_rtier[4] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 6.0f)
						{
							G->vr_rpk_rtier[5] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 10.0f)
					{
						if (indexs___ < 7.0f)
						{
							G->vr_rpk_rtier[6] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 8.0f)
						{
							G->vr_rpk_rtier[7] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 9.0f)
						{
							G->vr_rpk_rtier[8] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 10.0f)
					{
						G->vr_rpk_rtier[9] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 11.0f)
					{
						G->vr_rpk_rtier[10] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 12.0f)
					{
						G->vr_rpk_rtier[11] = value___;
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
							G->vr_rpk_rtier[12] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 14.0f)
						{
							G->vr_rpk_rtier[13] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 15.0f)
						{
							G->vr_rpk_rtier[14] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 16.0f)
					{
						G->vr_rpk_rtier[15] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 17.0f)
					{
						G->vr_rpk_rtier[16] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 18.0f)
					{
						G->vr_rpk_rtier[17] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 22.0f)
				{
					if (indexs___ < 19.0f)
					{
						G->vr_rpk_rtier[18] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 20.0f)
					{
						G->vr_rpk_rtier[19] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 21.0f)
					{
						G->vr_rpk_rtier[20] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 22.0f)
				{
					G->vr_rpk_rtier[21] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 23.0f)
				{
					G->vr_rpk_rtier[22] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 24.0f)
				{
					G->vr_rpk_rtier[23] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 37.0f)
			{
				if (indexs___ < 31.0f)
				{
					if (indexs___ < 28.0f)
					{
						if (indexs___ < 25.0f)
						{
							G->vr_rpk_rtier[24] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 26.0f)
						{
							G->vr_rpk_rtier[25] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 27.0f)
						{
							G->vr_rpk_rtier[26] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 28.0f)
					{
						G->vr_rpk_rtier[27] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 29.0f)
					{
						G->vr_rpk_rtier[28] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 30.0f)
					{
						G->vr_rpk_rtier[29] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 34.0f)
				{
					if (indexs___ < 31.0f)
					{
						G->vr_rpk_rtier[30] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 32.0f)
					{
						G->vr_rpk_rtier[31] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 33.0f)
					{
						G->vr_rpk_rtier[32] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 34.0f)
				{
					G->vr_rpk_rtier[33] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 35.0f)
				{
					G->vr_rpk_rtier[34] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 36.0f)
				{
					G->vr_rpk_rtier[35] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 43.0f)
			{
				if (indexs___ < 40.0f)
				{
					if (indexs___ < 37.0f)
					{
						G->vr_rpk_rtier[36] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 38.0f)
					{
						G->vr_rpk_rtier[37] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 39.0f)
					{
						G->vr_rpk_rtier[38] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 40.0f)
				{
					G->vr_rpk_rtier[39] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 41.0f)
				{
					G->vr_rpk_rtier[40] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 42.0f)
				{
					G->vr_rpk_rtier[41] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 46.0f)
			{
				if (indexs___ < 43.0f)
				{
					G->vr_rpk_rtier[42] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 44.0f)
				{
					G->vr_rpk_rtier[43] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 45.0f)
				{
					G->vr_rpk_rtier[44] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 46.0f)
			{
				G->vr_rpk_rtier[45] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 47.0f)
			{
				G->vr_rpk_rtier[46] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 48.0f)
			{
				G->vr_rpk_rtier[47] = value___;
				QCPP_LEAVE ();
				return;
			}
		}
	}
	bi::error (qstr::bounds_check_failed_nl);
	QCPP_LEAVE ();
	return;
}

// vr_run_pickups.qc:101
void ArraySet_vr_rpk_rwid (float indexs___, float value___)
{
	QCPP_ENTERF (24849);
	// nosave float vr_rpk_rwid[RPK_ROWS_MAX];
	if (!(indexs___ < 0.0f))
	{
		if (!(indexs___ >= 48.0f))
		{
			if (indexs___ < 25.0f)
			{
				if (indexs___ < 13.0f)
				{
					if (indexs___ < 7.0f)
					{
						if (indexs___ < 4.0f)
						{
							if (indexs___ < 1.0f)
							{
								G->vr_rpk_rwid[0] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 2.0f)
							{
								G->vr_rpk_rwid[1] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 3.0f)
							{
								G->vr_rpk_rwid[2] = value___;
								QCPP_LEAVE ();
								return;
							}
						}
						if (indexs___ < 4.0f)
						{
							G->vr_rpk_rwid[3] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 5.0f)
						{
							G->vr_rpk_rwid[4] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 6.0f)
						{
							G->vr_rpk_rwid[5] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 10.0f)
					{
						if (indexs___ < 7.0f)
						{
							G->vr_rpk_rwid[6] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 8.0f)
						{
							G->vr_rpk_rwid[7] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 9.0f)
						{
							G->vr_rpk_rwid[8] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 10.0f)
					{
						G->vr_rpk_rwid[9] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 11.0f)
					{
						G->vr_rpk_rwid[10] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 12.0f)
					{
						G->vr_rpk_rwid[11] = value___;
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
							G->vr_rpk_rwid[12] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 14.0f)
						{
							G->vr_rpk_rwid[13] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 15.0f)
						{
							G->vr_rpk_rwid[14] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 16.0f)
					{
						G->vr_rpk_rwid[15] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 17.0f)
					{
						G->vr_rpk_rwid[16] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 18.0f)
					{
						G->vr_rpk_rwid[17] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 22.0f)
				{
					if (indexs___ < 19.0f)
					{
						G->vr_rpk_rwid[18] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 20.0f)
					{
						G->vr_rpk_rwid[19] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 21.0f)
					{
						G->vr_rpk_rwid[20] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 22.0f)
				{
					G->vr_rpk_rwid[21] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 23.0f)
				{
					G->vr_rpk_rwid[22] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 24.0f)
				{
					G->vr_rpk_rwid[23] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 37.0f)
			{
				if (indexs___ < 31.0f)
				{
					if (indexs___ < 28.0f)
					{
						if (indexs___ < 25.0f)
						{
							G->vr_rpk_rwid[24] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 26.0f)
						{
							G->vr_rpk_rwid[25] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 27.0f)
						{
							G->vr_rpk_rwid[26] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 28.0f)
					{
						G->vr_rpk_rwid[27] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 29.0f)
					{
						G->vr_rpk_rwid[28] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 30.0f)
					{
						G->vr_rpk_rwid[29] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 34.0f)
				{
					if (indexs___ < 31.0f)
					{
						G->vr_rpk_rwid[30] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 32.0f)
					{
						G->vr_rpk_rwid[31] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 33.0f)
					{
						G->vr_rpk_rwid[32] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 34.0f)
				{
					G->vr_rpk_rwid[33] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 35.0f)
				{
					G->vr_rpk_rwid[34] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 36.0f)
				{
					G->vr_rpk_rwid[35] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 43.0f)
			{
				if (indexs___ < 40.0f)
				{
					if (indexs___ < 37.0f)
					{
						G->vr_rpk_rwid[36] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 38.0f)
					{
						G->vr_rpk_rwid[37] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 39.0f)
					{
						G->vr_rpk_rwid[38] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 40.0f)
				{
					G->vr_rpk_rwid[39] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 41.0f)
				{
					G->vr_rpk_rwid[40] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 42.0f)
				{
					G->vr_rpk_rwid[41] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 46.0f)
			{
				if (indexs___ < 43.0f)
				{
					G->vr_rpk_rwid[42] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 44.0f)
				{
					G->vr_rpk_rwid[43] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 45.0f)
				{
					G->vr_rpk_rwid[44] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 46.0f)
			{
				G->vr_rpk_rwid[45] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 47.0f)
			{
				G->vr_rpk_rwid[46] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 48.0f)
			{
				G->vr_rpk_rwid[47] = value___;
				QCPP_LEAVE ();
				return;
			}
		}
	}
	bi::error (qstr::bounds_check_failed_nl);
	QCPP_LEAVE ();
	return;
}

// vr_run_pickups.qc:102
void ArraySet_vr_rpk_raid (float indexs___, float value___)
{
	QCPP_ENTERF (24850);
	// nosave float vr_rpk_raid[RPK_ROWS_MAX];
	if (!(indexs___ < 0.0f))
	{
		if (!(indexs___ >= 48.0f))
		{
			if (indexs___ < 25.0f)
			{
				if (indexs___ < 13.0f)
				{
					if (indexs___ < 7.0f)
					{
						if (indexs___ < 4.0f)
						{
							if (indexs___ < 1.0f)
							{
								G->vr_rpk_raid[0] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 2.0f)
							{
								G->vr_rpk_raid[1] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 3.0f)
							{
								G->vr_rpk_raid[2] = value___;
								QCPP_LEAVE ();
								return;
							}
						}
						if (indexs___ < 4.0f)
						{
							G->vr_rpk_raid[3] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 5.0f)
						{
							G->vr_rpk_raid[4] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 6.0f)
						{
							G->vr_rpk_raid[5] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 10.0f)
					{
						if (indexs___ < 7.0f)
						{
							G->vr_rpk_raid[6] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 8.0f)
						{
							G->vr_rpk_raid[7] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 9.0f)
						{
							G->vr_rpk_raid[8] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 10.0f)
					{
						G->vr_rpk_raid[9] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 11.0f)
					{
						G->vr_rpk_raid[10] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 12.0f)
					{
						G->vr_rpk_raid[11] = value___;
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
							G->vr_rpk_raid[12] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 14.0f)
						{
							G->vr_rpk_raid[13] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 15.0f)
						{
							G->vr_rpk_raid[14] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 16.0f)
					{
						G->vr_rpk_raid[15] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 17.0f)
					{
						G->vr_rpk_raid[16] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 18.0f)
					{
						G->vr_rpk_raid[17] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 22.0f)
				{
					if (indexs___ < 19.0f)
					{
						G->vr_rpk_raid[18] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 20.0f)
					{
						G->vr_rpk_raid[19] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 21.0f)
					{
						G->vr_rpk_raid[20] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 22.0f)
				{
					G->vr_rpk_raid[21] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 23.0f)
				{
					G->vr_rpk_raid[22] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 24.0f)
				{
					G->vr_rpk_raid[23] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 37.0f)
			{
				if (indexs___ < 31.0f)
				{
					if (indexs___ < 28.0f)
					{
						if (indexs___ < 25.0f)
						{
							G->vr_rpk_raid[24] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 26.0f)
						{
							G->vr_rpk_raid[25] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 27.0f)
						{
							G->vr_rpk_raid[26] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 28.0f)
					{
						G->vr_rpk_raid[27] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 29.0f)
					{
						G->vr_rpk_raid[28] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 30.0f)
					{
						G->vr_rpk_raid[29] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 34.0f)
				{
					if (indexs___ < 31.0f)
					{
						G->vr_rpk_raid[30] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 32.0f)
					{
						G->vr_rpk_raid[31] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 33.0f)
					{
						G->vr_rpk_raid[32] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 34.0f)
				{
					G->vr_rpk_raid[33] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 35.0f)
				{
					G->vr_rpk_raid[34] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 36.0f)
				{
					G->vr_rpk_raid[35] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 43.0f)
			{
				if (indexs___ < 40.0f)
				{
					if (indexs___ < 37.0f)
					{
						G->vr_rpk_raid[36] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 38.0f)
					{
						G->vr_rpk_raid[37] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 39.0f)
					{
						G->vr_rpk_raid[38] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 40.0f)
				{
					G->vr_rpk_raid[39] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 41.0f)
				{
					G->vr_rpk_raid[40] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 42.0f)
				{
					G->vr_rpk_raid[41] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 46.0f)
			{
				if (indexs___ < 43.0f)
				{
					G->vr_rpk_raid[42] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 44.0f)
				{
					G->vr_rpk_raid[43] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 45.0f)
				{
					G->vr_rpk_raid[44] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 46.0f)
			{
				G->vr_rpk_raid[45] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 47.0f)
			{
				G->vr_rpk_raid[46] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 48.0f)
			{
				G->vr_rpk_raid[47] = value___;
				QCPP_LEAVE ();
				return;
			}
		}
	}
	bi::error (qstr::bounds_check_failed_nl);
	QCPP_LEAVE ();
	return;
}

// vr_run_pickups.qc:103
void ArraySet_vr_rpk_rad (float indexs___, float value___)
{
	QCPP_ENTERF (24851);
	// nosave float vr_rpk_rad[RPK_ROWS_MAX];
	if (!(indexs___ < 0.0f))
	{
		if (!(indexs___ >= 48.0f))
		{
			if (indexs___ < 25.0f)
			{
				if (indexs___ < 13.0f)
				{
					if (indexs___ < 7.0f)
					{
						if (indexs___ < 4.0f)
						{
							if (indexs___ < 1.0f)
							{
								G->vr_rpk_rad[0] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 2.0f)
							{
								G->vr_rpk_rad[1] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 3.0f)
							{
								G->vr_rpk_rad[2] = value___;
								QCPP_LEAVE ();
								return;
							}
						}
						if (indexs___ < 4.0f)
						{
							G->vr_rpk_rad[3] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 5.0f)
						{
							G->vr_rpk_rad[4] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 6.0f)
						{
							G->vr_rpk_rad[5] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 10.0f)
					{
						if (indexs___ < 7.0f)
						{
							G->vr_rpk_rad[6] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 8.0f)
						{
							G->vr_rpk_rad[7] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 9.0f)
						{
							G->vr_rpk_rad[8] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 10.0f)
					{
						G->vr_rpk_rad[9] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 11.0f)
					{
						G->vr_rpk_rad[10] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 12.0f)
					{
						G->vr_rpk_rad[11] = value___;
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
							G->vr_rpk_rad[12] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 14.0f)
						{
							G->vr_rpk_rad[13] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 15.0f)
						{
							G->vr_rpk_rad[14] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 16.0f)
					{
						G->vr_rpk_rad[15] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 17.0f)
					{
						G->vr_rpk_rad[16] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 18.0f)
					{
						G->vr_rpk_rad[17] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 22.0f)
				{
					if (indexs___ < 19.0f)
					{
						G->vr_rpk_rad[18] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 20.0f)
					{
						G->vr_rpk_rad[19] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 21.0f)
					{
						G->vr_rpk_rad[20] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 22.0f)
				{
					G->vr_rpk_rad[21] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 23.0f)
				{
					G->vr_rpk_rad[22] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 24.0f)
				{
					G->vr_rpk_rad[23] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 37.0f)
			{
				if (indexs___ < 31.0f)
				{
					if (indexs___ < 28.0f)
					{
						if (indexs___ < 25.0f)
						{
							G->vr_rpk_rad[24] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 26.0f)
						{
							G->vr_rpk_rad[25] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 27.0f)
						{
							G->vr_rpk_rad[26] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 28.0f)
					{
						G->vr_rpk_rad[27] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 29.0f)
					{
						G->vr_rpk_rad[28] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 30.0f)
					{
						G->vr_rpk_rad[29] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 34.0f)
				{
					if (indexs___ < 31.0f)
					{
						G->vr_rpk_rad[30] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 32.0f)
					{
						G->vr_rpk_rad[31] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 33.0f)
					{
						G->vr_rpk_rad[32] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 34.0f)
				{
					G->vr_rpk_rad[33] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 35.0f)
				{
					G->vr_rpk_rad[34] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 36.0f)
				{
					G->vr_rpk_rad[35] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 43.0f)
			{
				if (indexs___ < 40.0f)
				{
					if (indexs___ < 37.0f)
					{
						G->vr_rpk_rad[36] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 38.0f)
					{
						G->vr_rpk_rad[37] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 39.0f)
					{
						G->vr_rpk_rad[38] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 40.0f)
				{
					G->vr_rpk_rad[39] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 41.0f)
				{
					G->vr_rpk_rad[40] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 42.0f)
				{
					G->vr_rpk_rad[41] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 46.0f)
			{
				if (indexs___ < 43.0f)
				{
					G->vr_rpk_rad[42] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 44.0f)
				{
					G->vr_rpk_rad[43] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 45.0f)
				{
					G->vr_rpk_rad[44] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 46.0f)
			{
				G->vr_rpk_rad[45] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 47.0f)
			{
				G->vr_rpk_rad[46] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 48.0f)
			{
				G->vr_rpk_rad[47] = value___;
				QCPP_LEAVE ();
				return;
			}
		}
	}
	bi::error (qstr::bounds_check_failed_nl);
	QCPP_LEAVE ();
	return;
}

// vr_run_pickups.qc:71
void ArrayGet_VR_RPK_ITEMS (float __indexg)
{
	QCPP_ENTERF (24852);
	// {
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 71.0f)
		{
			if (__indexg < 36.0f)
			{
				if (__indexg < 18.0f)
				{
					if (__indexg < 9.0f)
					{
						if (__indexg < 5.0f)
						{
							if (__indexg < 1.0f)
							{
								QCPP_RETURNG (g::VR_RPK_ITEMS_);
								return;
							}
							if (__indexg < 2.0f)
							{
								QCPP_RETURNG (g::VR_RPK_ITEMS_ + 1);
								return;
							}
							if (__indexg < 3.0f)
							{
								QCPP_RETURNG (g::VR_RPK_ITEMS_ + 2);
								return;
							}
							if (__indexg < 4.0f)
							{
								QCPP_RETURNG (g::VR_RPK_ITEMS_ + 3);
								return;
							}
						}
						if (__indexg < 5.0f)
						{
							QCPP_RETURNG (g::VR_RPK_ITEMS_ + 4);
							return;
						}
						if (__indexg < 6.0f)
						{
							QCPP_RETURNG (g::VR_RPK_ITEMS_ + 5);
							return;
						}
						if (__indexg < 7.0f)
						{
							QCPP_RETURNG (g::VR_RPK_ITEMS_ + 6);
							return;
						}
						if (__indexg < 8.0f)
						{
							QCPP_RETURNG (g::VR_RPK_ITEMS_ + 7);
							return;
						}
					}
					if (__indexg < 13.0f)
					{
						if (__indexg < 9.0f)
						{
							QCPP_RETURNG (g::VR_RPK_ITEMS_ + 8);
							return;
						}
						if (__indexg < 10.0f)
						{
							QCPP_RETURNG (g::VR_RPK_ITEMS_ + 9);
							return;
						}
						if (__indexg < 11.0f)
						{
							QCPP_RETURNG (g::VR_RPK_ITEMS_ + 10);
							return;
						}
						if (__indexg < 12.0f)
						{
							QCPP_RETURNG (g::VR_RPK_ITEMS_ + 11);
							return;
						}
					}
					if (__indexg < 15.0f)
					{
						if (__indexg < 13.0f)
						{
							QCPP_RETURNG (g::VR_RPK_ITEMS_ + 12);
							return;
						}
						if (__indexg < 14.0f)
						{
							QCPP_RETURNG (g::VR_RPK_ITEMS_ + 13);
							return;
						}
					}
					if (__indexg < 15.0f)
					{
						QCPP_RETURNG (g::VR_RPK_ITEMS_ + 14);
						return;
					}
					if (__indexg < 16.0f)
					{
						QCPP_RETURNG (g::VR_RPK_ITEMS_ + 15);
						return;
					}
					if (__indexg < 17.0f)
					{
						QCPP_RETURNG (g::VR_RPK_ITEMS_ + 16);
						return;
					}
				}
				if (__indexg < 27.0f)
				{
					if (__indexg < 22.0f)
					{
						if (__indexg < 18.0f)
						{
							QCPP_RETURNG (g::VR_RPK_ITEMS_ + 17);
							return;
						}
						if (__indexg < 19.0f)
						{
							QCPP_RETURNG (g::VR_RPK_ITEMS_ + 18);
							return;
						}
						if (__indexg < 20.0f)
						{
							QCPP_RETURNG (g::VR_RPK_ITEMS_ + 19);
							return;
						}
						if (__indexg < 21.0f)
						{
							QCPP_RETURNG (g::VR_RPK_ITEMS_ + 20);
							return;
						}
					}
					if (__indexg < 24.0f)
					{
						if (__indexg < 22.0f)
						{
							QCPP_RETURNG (g::VR_RPK_ITEMS_ + 21);
							return;
						}
						if (__indexg < 23.0f)
						{
							QCPP_RETURNG (g::VR_RPK_ITEMS_ + 22);
							return;
						}
					}
					if (__indexg < 24.0f)
					{
						QCPP_RETURNG (g::VR_RPK_ITEMS_ + 23);
						return;
					}
					if (__indexg < 25.0f)
					{
						QCPP_RETURNG (g::VR_RPK_ITEMS_ + 24);
						return;
					}
					if (__indexg < 26.0f)
					{
						QCPP_RETURNG (g::VR_RPK_ITEMS_ + 25);
						return;
					}
				}
				if (__indexg < 31.0f)
				{
					if (__indexg < 27.0f)
					{
						QCPP_RETURNG (g::VR_RPK_ITEMS_ + 26);
						return;
					}
					if (__indexg < 28.0f)
					{
						QCPP_RETURNG (g::VR_RPK_ITEMS_ + 27);
						return;
					}
					if (__indexg < 29.0f)
					{
						QCPP_RETURNG (g::VR_RPK_ITEMS_ + 28);
						return;
					}
					if (__indexg < 30.0f)
					{
						QCPP_RETURNG (g::VR_RPK_ITEMS_ + 29);
						return;
					}
				}
				if (__indexg < 33.0f)
				{
					if (__indexg < 31.0f)
					{
						QCPP_RETURNG (g::VR_RPK_ITEMS_ + 30);
						return;
					}
					if (__indexg < 32.0f)
					{
						QCPP_RETURNG (g::VR_RPK_ITEMS_ + 31);
						return;
					}
				}
				if (__indexg < 33.0f)
				{
					QCPP_RETURNG (g::VR_RPK_ITEMS_ + 32);
					return;
				}
				if (__indexg < 34.0f)
				{
					QCPP_RETURNG (g::VR_RPK_ITEMS_ + 33);
					return;
				}
				if (__indexg < 35.0f)
				{
					QCPP_RETURNG (g::VR_RPK_ITEMS_ + 34);
					return;
				}
			}
			if (__indexg < 53.0f)
			{
				if (__indexg < 44.0f)
				{
					if (__indexg < 40.0f)
					{
						if (__indexg < 36.0f)
						{
							QCPP_RETURNG (g::VR_RPK_ITEMS_ + 35);
							return;
						}
						if (__indexg < 37.0f)
						{
							QCPP_RETURNG (g::VR_RPK_ITEMS_ + 36);
							return;
						}
						if (__indexg < 38.0f)
						{
							QCPP_RETURNG (g::VR_RPK_ITEMS_ + 37);
							return;
						}
						if (__indexg < 39.0f)
						{
							QCPP_RETURNG (g::VR_RPK_ITEMS_ + 38);
							return;
						}
					}
					if (__indexg < 40.0f)
					{
						QCPP_RETURNG (g::VR_RPK_ITEMS_ + 39);
						return;
					}
					if (__indexg < 41.0f)
					{
						QCPP_RETURNG (g::VR_RPK_ITEMS_ + 40);
						return;
					}
					if (__indexg < 42.0f)
					{
						QCPP_RETURNG (g::VR_RPK_ITEMS_ + 41);
						return;
					}
					if (__indexg < 43.0f)
					{
						QCPP_RETURNG (g::VR_RPK_ITEMS_ + 42);
						return;
					}
				}
				if (__indexg < 48.0f)
				{
					if (__indexg < 44.0f)
					{
						QCPP_RETURNG (g::VR_RPK_ITEMS_ + 43);
						return;
					}
					if (__indexg < 45.0f)
					{
						QCPP_RETURNG (g::VR_RPK_ITEMS_ + 44);
						return;
					}
					if (__indexg < 46.0f)
					{
						QCPP_RETURNG (g::VR_RPK_ITEMS_ + 45);
						return;
					}
					if (__indexg < 47.0f)
					{
						QCPP_RETURNG (g::VR_RPK_ITEMS_ + 46);
						return;
					}
				}
				if (__indexg < 50.0f)
				{
					if (__indexg < 48.0f)
					{
						QCPP_RETURNG (g::VR_RPK_ITEMS_ + 47);
						return;
					}
					if (__indexg < 49.0f)
					{
						QCPP_RETURNG (g::VR_RPK_ITEMS_ + 48);
						return;
					}
				}
				if (__indexg < 50.0f)
				{
					QCPP_RETURNG (g::VR_RPK_ITEMS_ + 49);
					return;
				}
				if (__indexg < 51.0f)
				{
					QCPP_RETURNG (g::VR_RPK_ITEMS_ + 50);
					return;
				}
				if (__indexg < 52.0f)
				{
					QCPP_RETURNG (g::VR_RPK_ITEMS_ + 51);
					return;
				}
			}
			if (__indexg < 62.0f)
			{
				if (__indexg < 57.0f)
				{
					if (__indexg < 53.0f)
					{
						QCPP_RETURNG (g::VR_RPK_ITEMS_ + 52);
						return;
					}
					if (__indexg < 54.0f)
					{
						QCPP_RETURNG (g::VR_RPK_ITEMS_ + 53);
						return;
					}
					if (__indexg < 55.0f)
					{
						QCPP_RETURNG (g::VR_RPK_ITEMS_ + 54);
						return;
					}
					if (__indexg < 56.0f)
					{
						QCPP_RETURNG (g::VR_RPK_ITEMS_ + 55);
						return;
					}
				}
				if (__indexg < 59.0f)
				{
					if (__indexg < 57.0f)
					{
						QCPP_RETURNG (g::VR_RPK_ITEMS_ + 56);
						return;
					}
					if (__indexg < 58.0f)
					{
						QCPP_RETURNG (g::VR_RPK_ITEMS_ + 57);
						return;
					}
				}
				if (__indexg < 59.0f)
				{
					QCPP_RETURNG (g::VR_RPK_ITEMS_ + 58);
					return;
				}
				if (__indexg < 60.0f)
				{
					QCPP_RETURNG (g::VR_RPK_ITEMS_ + 59);
					return;
				}
				if (__indexg < 61.0f)
				{
					QCPP_RETURNG (g::VR_RPK_ITEMS_ + 60);
					return;
				}
			}
			if (__indexg < 66.0f)
			{
				if (__indexg < 62.0f)
				{
					QCPP_RETURNG (g::VR_RPK_ITEMS_ + 61);
					return;
				}
				if (__indexg < 63.0f)
				{
					QCPP_RETURNG (g::VR_RPK_ITEMS_ + 62);
					return;
				}
				if (__indexg < 64.0f)
				{
					QCPP_RETURNG (g::VR_RPK_ITEMS_ + 63);
					return;
				}
				if (__indexg < 65.0f)
				{
					QCPP_RETURNG (g::VR_RPK_ITEMS_ + 64);
					return;
				}
			}
			if (__indexg < 68.0f)
			{
				if (__indexg < 66.0f)
				{
					QCPP_RETURNG (g::VR_RPK_ITEMS_ + 65);
					return;
				}
				if (__indexg < 67.0f)
				{
					QCPP_RETURNG (g::VR_RPK_ITEMS_ + 66);
					return;
				}
			}
			if (__indexg < 68.0f)
			{
				QCPP_RETURNG (g::VR_RPK_ITEMS_ + 67);
				return;
			}
			if (__indexg < 69.0f)
			{
				QCPP_RETURNG (g::VR_RPK_ITEMS_ + 68);
				return;
			}
			if (__indexg < 70.0f)
			{
				QCPP_RETURNG (g::VR_RPK_ITEMS_ + 69);
				return;
			}
		}
		if (__indexg < 106.0f)
		{
			if (__indexg < 88.0f)
			{
				if (__indexg < 79.0f)
				{
					if (__indexg < 75.0f)
					{
						if (__indexg < 71.0f)
						{
							QCPP_RETURNG (g::VR_RPK_ITEMS_ + 70);
							return;
						}
						if (__indexg < 72.0f)
						{
							QCPP_RETURNG (g::VR_RPK_ITEMS_ + 71);
							return;
						}
						if (__indexg < 73.0f)
						{
							QCPP_RETURNG (g::VR_RPK_ITEMS_ + 72);
							return;
						}
						if (__indexg < 74.0f)
						{
							QCPP_RETURNG (g::VR_RPK_ITEMS_ + 73);
							return;
						}
					}
					if (__indexg < 75.0f)
					{
						QCPP_RETURNG (g::VR_RPK_ITEMS_ + 74);
						return;
					}
					if (__indexg < 76.0f)
					{
						QCPP_RETURNG (g::VR_RPK_ITEMS_ + 75);
						return;
					}
					if (__indexg < 77.0f)
					{
						QCPP_RETURNG (g::VR_RPK_ITEMS_ + 76);
						return;
					}
					if (__indexg < 78.0f)
					{
						QCPP_RETURNG (g::VR_RPK_ITEMS_ + 77);
						return;
					}
				}
				if (__indexg < 83.0f)
				{
					if (__indexg < 79.0f)
					{
						QCPP_RETURNG (g::VR_RPK_ITEMS_ + 78);
						return;
					}
					if (__indexg < 80.0f)
					{
						QCPP_RETURNG (g::VR_RPK_ITEMS_ + 79);
						return;
					}
					if (__indexg < 81.0f)
					{
						QCPP_RETURNG (g::VR_RPK_ITEMS_ + 80);
						return;
					}
					if (__indexg < 82.0f)
					{
						QCPP_RETURNG (g::VR_RPK_ITEMS_ + 81);
						return;
					}
				}
				if (__indexg < 85.0f)
				{
					if (__indexg < 83.0f)
					{
						QCPP_RETURNG (g::VR_RPK_ITEMS_ + 82);
						return;
					}
					if (__indexg < 84.0f)
					{
						QCPP_RETURNG (g::VR_RPK_ITEMS_ + 83);
						return;
					}
				}
				if (__indexg < 85.0f)
				{
					QCPP_RETURNG (g::VR_RPK_ITEMS_ + 84);
					return;
				}
				if (__indexg < 86.0f)
				{
					QCPP_RETURNG (g::VR_RPK_ITEMS_ + 85);
					return;
				}
				if (__indexg < 87.0f)
				{
					QCPP_RETURNG (g::VR_RPK_ITEMS_ + 86);
					return;
				}
			}
			if (__indexg < 97.0f)
			{
				if (__indexg < 92.0f)
				{
					if (__indexg < 88.0f)
					{
						QCPP_RETURNG (g::VR_RPK_ITEMS_ + 87);
						return;
					}
					if (__indexg < 89.0f)
					{
						QCPP_RETURNG (g::VR_RPK_ITEMS_ + 88);
						return;
					}
					if (__indexg < 90.0f)
					{
						QCPP_RETURNG (g::VR_RPK_ITEMS_ + 89);
						return;
					}
					if (__indexg < 91.0f)
					{
						QCPP_RETURNG (g::VR_RPK_ITEMS_ + 90);
						return;
					}
				}
				if (__indexg < 94.0f)
				{
					if (__indexg < 92.0f)
					{
						QCPP_RETURNG (g::VR_RPK_ITEMS_ + 91);
						return;
					}
					if (__indexg < 93.0f)
					{
						QCPP_RETURNG (g::VR_RPK_ITEMS_ + 92);
						return;
					}
				}
				if (__indexg < 94.0f)
				{
					QCPP_RETURNG (g::VR_RPK_ITEMS_ + 93);
					return;
				}
				if (__indexg < 95.0f)
				{
					QCPP_RETURNG (g::VR_RPK_ITEMS_ + 94);
					return;
				}
				if (__indexg < 96.0f)
				{
					QCPP_RETURNG (g::VR_RPK_ITEMS_ + 95);
					return;
				}
			}
			if (__indexg < 101.0f)
			{
				if (__indexg < 97.0f)
				{
					QCPP_RETURNG (g::VR_RPK_ITEMS_ + 96);
					return;
				}
				if (__indexg < 98.0f)
				{
					QCPP_RETURNG (g::VR_RPK_ITEMS_ + 97);
					return;
				}
				if (__indexg < 99.0f)
				{
					QCPP_RETURNG (g::VR_RPK_ITEMS_ + 98);
					return;
				}
				if (__indexg < 100.0f)
				{
					QCPP_RETURNG (g::VR_RPK_ITEMS_ + 99);
					return;
				}
			}
			if (__indexg < 103.0f)
			{
				if (__indexg < 101.0f)
				{
					QCPP_RETURNG (g::VR_RPK_ITEMS_ + 100);
					return;
				}
				if (__indexg < 102.0f)
				{
					QCPP_RETURNG (g::VR_RPK_ITEMS_ + 101);
					return;
				}
			}
			if (__indexg < 103.0f)
			{
				QCPP_RETURNG (g::VR_RPK_ITEMS_ + 102);
				return;
			}
			if (__indexg < 104.0f)
			{
				QCPP_RETURNG (g::VR_RPK_ITEMS_ + 103);
				return;
			}
			if (__indexg < 105.0f)
			{
				QCPP_RETURNG (g::VR_RPK_ITEMS_ + 104);
				return;
			}
		}
		if (__indexg < 123.0f)
		{
			if (__indexg < 114.0f)
			{
				if (__indexg < 110.0f)
				{
					if (__indexg < 106.0f)
					{
						QCPP_RETURNG (g::VR_RPK_ITEMS_ + 105);
						return;
					}
					if (__indexg < 107.0f)
					{
						QCPP_RETURNG (g::VR_RPK_ITEMS_ + 106);
						return;
					}
					if (__indexg < 108.0f)
					{
						QCPP_RETURNG (g::VR_RPK_ITEMS_ + 107);
						return;
					}
					if (__indexg < 109.0f)
					{
						QCPP_RETURNG (g::VR_RPK_ITEMS_ + 108);
						return;
					}
				}
				if (__indexg < 110.0f)
				{
					QCPP_RETURNG (g::VR_RPK_ITEMS_ + 109);
					return;
				}
				if (__indexg < 111.0f)
				{
					QCPP_RETURNG (g::VR_RPK_ITEMS_ + 110);
					return;
				}
				if (__indexg < 112.0f)
				{
					QCPP_RETURNG (g::VR_RPK_ITEMS_ + 111);
					return;
				}
				if (__indexg < 113.0f)
				{
					QCPP_RETURNG (g::VR_RPK_ITEMS_ + 112);
					return;
				}
			}
			if (__indexg < 118.0f)
			{
				if (__indexg < 114.0f)
				{
					QCPP_RETURNG (g::VR_RPK_ITEMS_ + 113);
					return;
				}
				if (__indexg < 115.0f)
				{
					QCPP_RETURNG (g::VR_RPK_ITEMS_ + 114);
					return;
				}
				if (__indexg < 116.0f)
				{
					QCPP_RETURNG (g::VR_RPK_ITEMS_ + 115);
					return;
				}
				if (__indexg < 117.0f)
				{
					QCPP_RETURNG (g::VR_RPK_ITEMS_ + 116);
					return;
				}
			}
			if (__indexg < 120.0f)
			{
				if (__indexg < 118.0f)
				{
					QCPP_RETURNG (g::VR_RPK_ITEMS_ + 117);
					return;
				}
				if (__indexg < 119.0f)
				{
					QCPP_RETURNG (g::VR_RPK_ITEMS_ + 118);
					return;
				}
			}
			if (__indexg < 120.0f)
			{
				QCPP_RETURNG (g::VR_RPK_ITEMS_ + 119);
				return;
			}
			if (__indexg < 121.0f)
			{
				QCPP_RETURNG (g::VR_RPK_ITEMS_ + 120);
				return;
			}
			if (__indexg < 122.0f)
			{
				QCPP_RETURNG (g::VR_RPK_ITEMS_ + 121);
				return;
			}
		}
		if (__indexg < 132.0f)
		{
			if (__indexg < 127.0f)
			{
				if (__indexg < 123.0f)
				{
					QCPP_RETURNG (g::VR_RPK_ITEMS_ + 122);
					return;
				}
				if (__indexg < 124.0f)
				{
					QCPP_RETURNG (g::VR_RPK_ITEMS_ + 123);
					return;
				}
				if (__indexg < 125.0f)
				{
					QCPP_RETURNG (g::VR_RPK_ITEMS_ + 124);
					return;
				}
				if (__indexg < 126.0f)
				{
					QCPP_RETURNG (g::VR_RPK_ITEMS_ + 125);
					return;
				}
			}
			if (__indexg < 129.0f)
			{
				if (__indexg < 127.0f)
				{
					QCPP_RETURNG (g::VR_RPK_ITEMS_ + 126);
					return;
				}
				if (__indexg < 128.0f)
				{
					QCPP_RETURNG (g::VR_RPK_ITEMS_ + 127);
					return;
				}
			}
			if (__indexg < 129.0f)
			{
				QCPP_RETURNG (g::VR_RPK_ITEMS_ + 128);
				return;
			}
			if (__indexg < 130.0f)
			{
				QCPP_RETURNG (g::VR_RPK_ITEMS_ + 129);
				return;
			}
			if (__indexg < 131.0f)
			{
				QCPP_RETURNG (g::VR_RPK_ITEMS_ + 130);
				return;
			}
		}
		if (__indexg < 136.0f)
		{
			if (__indexg < 132.0f)
			{
				QCPP_RETURNG (g::VR_RPK_ITEMS_ + 131);
				return;
			}
			if (__indexg < 133.0f)
			{
				QCPP_RETURNG (g::VR_RPK_ITEMS_ + 132);
				return;
			}
			if (__indexg < 134.0f)
			{
				QCPP_RETURNG (g::VR_RPK_ITEMS_ + 133);
				return;
			}
			if (__indexg < 135.0f)
			{
				QCPP_RETURNG (g::VR_RPK_ITEMS_ + 134);
				return;
			}
		}
		if (__indexg < 138.0f)
		{
			if (__indexg < 136.0f)
			{
				QCPP_RETURNG (g::VR_RPK_ITEMS_ + 135);
				return;
			}
			if (__indexg < 137.0f)
			{
				QCPP_RETURNG (g::VR_RPK_ITEMS_ + 136);
				return;
			}
		}
		if (__indexg < 138.0f)
		{
			QCPP_RETURNG (g::VR_RPK_ITEMS_ + 137);
			return;
		}
		if (__indexg < 139.0f)
		{
			QCPP_RETURNG (g::VR_RPK_ITEMS_ + 138);
			return;
		}
		if (__indexg < 140.0f)
		{
			QCPP_RETURNG (g::VR_RPK_ITEMS_ + 139);
			return;
		}
	}
	bi::error (bi::sprintf (qstr::bounds_check_failed_0_g_g, __indexg, 140.0f));
	QCPP_RETURNG (g::VR_RPK_ITEMS_ + 139);
	return;
}

// vr_run_pickups.qc:97
void ArrayGet_vr_rpk_rcls (float __indexg)
{
	QCPP_ENTERF (24853);
	// nosave string vr_rpk_rcls[RPK_ROWS_MAX];
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 25.0f)
		{
			if (__indexg < 13.0f)
			{
				if (__indexg < 7.0f)
				{
					if (__indexg < 4.0f)
					{
						if (__indexg < 1.0f)
						{
							QCPP_RETURNG (g::vr_rpk_rcls);
							return;
						}
						if (__indexg < 2.0f)
						{
							QCPP_RETURNG (g::vr_rpk_rcls + 1);
							return;
						}
						if (__indexg < 3.0f)
						{
							QCPP_RETURNG (g::vr_rpk_rcls + 2);
							return;
						}
					}
					if (__indexg < 4.0f)
					{
						QCPP_RETURNG (g::vr_rpk_rcls + 3);
						return;
					}
					if (__indexg < 5.0f)
					{
						QCPP_RETURNG (g::vr_rpk_rcls + 4);
						return;
					}
					if (__indexg < 6.0f)
					{
						QCPP_RETURNG (g::vr_rpk_rcls + 5);
						return;
					}
				}
				if (__indexg < 10.0f)
				{
					if (__indexg < 7.0f)
					{
						QCPP_RETURNG (g::vr_rpk_rcls + 6);
						return;
					}
					if (__indexg < 8.0f)
					{
						QCPP_RETURNG (g::vr_rpk_rcls + 7);
						return;
					}
					if (__indexg < 9.0f)
					{
						QCPP_RETURNG (g::vr_rpk_rcls + 8);
						return;
					}
				}
				if (__indexg < 10.0f)
				{
					QCPP_RETURNG (g::vr_rpk_rcls + 9);
					return;
				}
				if (__indexg < 11.0f)
				{
					QCPP_RETURNG (g::vr_rpk_rcls + 10);
					return;
				}
				if (__indexg < 12.0f)
				{
					QCPP_RETURNG (g::vr_rpk_rcls + 11);
					return;
				}
			}
			if (__indexg < 19.0f)
			{
				if (__indexg < 16.0f)
				{
					if (__indexg < 13.0f)
					{
						QCPP_RETURNG (g::vr_rpk_rcls + 12);
						return;
					}
					if (__indexg < 14.0f)
					{
						QCPP_RETURNG (g::vr_rpk_rcls + 13);
						return;
					}
					if (__indexg < 15.0f)
					{
						QCPP_RETURNG (g::vr_rpk_rcls + 14);
						return;
					}
				}
				if (__indexg < 16.0f)
				{
					QCPP_RETURNG (g::vr_rpk_rcls + 15);
					return;
				}
				if (__indexg < 17.0f)
				{
					QCPP_RETURNG (g::vr_rpk_rcls + 16);
					return;
				}
				if (__indexg < 18.0f)
				{
					QCPP_RETURNG (g::vr_rpk_rcls + 17);
					return;
				}
			}
			if (__indexg < 22.0f)
			{
				if (__indexg < 19.0f)
				{
					QCPP_RETURNG (g::vr_rpk_rcls + 18);
					return;
				}
				if (__indexg < 20.0f)
				{
					QCPP_RETURNG (g::vr_rpk_rcls + 19);
					return;
				}
				if (__indexg < 21.0f)
				{
					QCPP_RETURNG (g::vr_rpk_rcls + 20);
					return;
				}
			}
			if (__indexg < 22.0f)
			{
				QCPP_RETURNG (g::vr_rpk_rcls + 21);
				return;
			}
			if (__indexg < 23.0f)
			{
				QCPP_RETURNG (g::vr_rpk_rcls + 22);
				return;
			}
			if (__indexg < 24.0f)
			{
				QCPP_RETURNG (g::vr_rpk_rcls + 23);
				return;
			}
		}
		if (__indexg < 37.0f)
		{
			if (__indexg < 31.0f)
			{
				if (__indexg < 28.0f)
				{
					if (__indexg < 25.0f)
					{
						QCPP_RETURNG (g::vr_rpk_rcls + 24);
						return;
					}
					if (__indexg < 26.0f)
					{
						QCPP_RETURNG (g::vr_rpk_rcls + 25);
						return;
					}
					if (__indexg < 27.0f)
					{
						QCPP_RETURNG (g::vr_rpk_rcls + 26);
						return;
					}
				}
				if (__indexg < 28.0f)
				{
					QCPP_RETURNG (g::vr_rpk_rcls + 27);
					return;
				}
				if (__indexg < 29.0f)
				{
					QCPP_RETURNG (g::vr_rpk_rcls + 28);
					return;
				}
				if (__indexg < 30.0f)
				{
					QCPP_RETURNG (g::vr_rpk_rcls + 29);
					return;
				}
			}
			if (__indexg < 34.0f)
			{
				if (__indexg < 31.0f)
				{
					QCPP_RETURNG (g::vr_rpk_rcls + 30);
					return;
				}
				if (__indexg < 32.0f)
				{
					QCPP_RETURNG (g::vr_rpk_rcls + 31);
					return;
				}
				if (__indexg < 33.0f)
				{
					QCPP_RETURNG (g::vr_rpk_rcls + 32);
					return;
				}
			}
			if (__indexg < 34.0f)
			{
				QCPP_RETURNG (g::vr_rpk_rcls + 33);
				return;
			}
			if (__indexg < 35.0f)
			{
				QCPP_RETURNG (g::vr_rpk_rcls + 34);
				return;
			}
			if (__indexg < 36.0f)
			{
				QCPP_RETURNG (g::vr_rpk_rcls + 35);
				return;
			}
		}
		if (__indexg < 43.0f)
		{
			if (__indexg < 40.0f)
			{
				if (__indexg < 37.0f)
				{
					QCPP_RETURNG (g::vr_rpk_rcls + 36);
					return;
				}
				if (__indexg < 38.0f)
				{
					QCPP_RETURNG (g::vr_rpk_rcls + 37);
					return;
				}
				if (__indexg < 39.0f)
				{
					QCPP_RETURNG (g::vr_rpk_rcls + 38);
					return;
				}
			}
			if (__indexg < 40.0f)
			{
				QCPP_RETURNG (g::vr_rpk_rcls + 39);
				return;
			}
			if (__indexg < 41.0f)
			{
				QCPP_RETURNG (g::vr_rpk_rcls + 40);
				return;
			}
			if (__indexg < 42.0f)
			{
				QCPP_RETURNG (g::vr_rpk_rcls + 41);
				return;
			}
		}
		if (__indexg < 46.0f)
		{
			if (__indexg < 43.0f)
			{
				QCPP_RETURNG (g::vr_rpk_rcls + 42);
				return;
			}
			if (__indexg < 44.0f)
			{
				QCPP_RETURNG (g::vr_rpk_rcls + 43);
				return;
			}
			if (__indexg < 45.0f)
			{
				QCPP_RETURNG (g::vr_rpk_rcls + 44);
				return;
			}
		}
		if (__indexg < 46.0f)
		{
			QCPP_RETURNG (g::vr_rpk_rcls + 45);
			return;
		}
		if (__indexg < 47.0f)
		{
			QCPP_RETURNG (g::vr_rpk_rcls + 46);
			return;
		}
		if (__indexg < 48.0f)
		{
			QCPP_RETURNG (g::vr_rpk_rcls + 47);
			return;
		}
	}
	bi::error (bi::sprintf (qstr::bounds_check_failed_0_g_g, __indexg, 48.0f));
	QCPP_RETURNG (g::vr_rpk_rcls + 47);
	return;
}

// vr_run_pickups.qc:98
void ArrayGet_vr_rpk_rsf (float __indexg)
{
	QCPP_ENTERF (24854);
	// nosave float vr_rpk_rsf[RPK_ROWS_MAX];
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 25.0f)
		{
			if (__indexg < 13.0f)
			{
				if (__indexg < 7.0f)
				{
					if (__indexg < 4.0f)
					{
						if (__indexg < 1.0f)
						{
							QCPP_RETURNG (g::vr_rpk_rsf);
							return;
						}
						if (__indexg < 2.0f)
						{
							QCPP_RETURNG (g::vr_rpk_rsf + 1);
							return;
						}
						if (__indexg < 3.0f)
						{
							QCPP_RETURNG (g::vr_rpk_rsf + 2);
							return;
						}
					}
					if (__indexg < 4.0f)
					{
						QCPP_RETURNG (g::vr_rpk_rsf + 3);
						return;
					}
					if (__indexg < 5.0f)
					{
						QCPP_RETURNG (g::vr_rpk_rsf + 4);
						return;
					}
					if (__indexg < 6.0f)
					{
						QCPP_RETURNG (g::vr_rpk_rsf + 5);
						return;
					}
				}
				if (__indexg < 10.0f)
				{
					if (__indexg < 7.0f)
					{
						QCPP_RETURNG (g::vr_rpk_rsf + 6);
						return;
					}
					if (__indexg < 8.0f)
					{
						QCPP_RETURNG (g::vr_rpk_rsf + 7);
						return;
					}
					if (__indexg < 9.0f)
					{
						QCPP_RETURNG (g::vr_rpk_rsf + 8);
						return;
					}
				}
				if (__indexg < 10.0f)
				{
					QCPP_RETURNG (g::vr_rpk_rsf + 9);
					return;
				}
				if (__indexg < 11.0f)
				{
					QCPP_RETURNG (g::vr_rpk_rsf + 10);
					return;
				}
				if (__indexg < 12.0f)
				{
					QCPP_RETURNG (g::vr_rpk_rsf + 11);
					return;
				}
			}
			if (__indexg < 19.0f)
			{
				if (__indexg < 16.0f)
				{
					if (__indexg < 13.0f)
					{
						QCPP_RETURNG (g::vr_rpk_rsf + 12);
						return;
					}
					if (__indexg < 14.0f)
					{
						QCPP_RETURNG (g::vr_rpk_rsf + 13);
						return;
					}
					if (__indexg < 15.0f)
					{
						QCPP_RETURNG (g::vr_rpk_rsf + 14);
						return;
					}
				}
				if (__indexg < 16.0f)
				{
					QCPP_RETURNG (g::vr_rpk_rsf + 15);
					return;
				}
				if (__indexg < 17.0f)
				{
					QCPP_RETURNG (g::vr_rpk_rsf + 16);
					return;
				}
				if (__indexg < 18.0f)
				{
					QCPP_RETURNG (g::vr_rpk_rsf + 17);
					return;
				}
			}
			if (__indexg < 22.0f)
			{
				if (__indexg < 19.0f)
				{
					QCPP_RETURNG (g::vr_rpk_rsf + 18);
					return;
				}
				if (__indexg < 20.0f)
				{
					QCPP_RETURNG (g::vr_rpk_rsf + 19);
					return;
				}
				if (__indexg < 21.0f)
				{
					QCPP_RETURNG (g::vr_rpk_rsf + 20);
					return;
				}
			}
			if (__indexg < 22.0f)
			{
				QCPP_RETURNG (g::vr_rpk_rsf + 21);
				return;
			}
			if (__indexg < 23.0f)
			{
				QCPP_RETURNG (g::vr_rpk_rsf + 22);
				return;
			}
			if (__indexg < 24.0f)
			{
				QCPP_RETURNG (g::vr_rpk_rsf + 23);
				return;
			}
		}
		if (__indexg < 37.0f)
		{
			if (__indexg < 31.0f)
			{
				if (__indexg < 28.0f)
				{
					if (__indexg < 25.0f)
					{
						QCPP_RETURNG (g::vr_rpk_rsf + 24);
						return;
					}
					if (__indexg < 26.0f)
					{
						QCPP_RETURNG (g::vr_rpk_rsf + 25);
						return;
					}
					if (__indexg < 27.0f)
					{
						QCPP_RETURNG (g::vr_rpk_rsf + 26);
						return;
					}
				}
				if (__indexg < 28.0f)
				{
					QCPP_RETURNG (g::vr_rpk_rsf + 27);
					return;
				}
				if (__indexg < 29.0f)
				{
					QCPP_RETURNG (g::vr_rpk_rsf + 28);
					return;
				}
				if (__indexg < 30.0f)
				{
					QCPP_RETURNG (g::vr_rpk_rsf + 29);
					return;
				}
			}
			if (__indexg < 34.0f)
			{
				if (__indexg < 31.0f)
				{
					QCPP_RETURNG (g::vr_rpk_rsf + 30);
					return;
				}
				if (__indexg < 32.0f)
				{
					QCPP_RETURNG (g::vr_rpk_rsf + 31);
					return;
				}
				if (__indexg < 33.0f)
				{
					QCPP_RETURNG (g::vr_rpk_rsf + 32);
					return;
				}
			}
			if (__indexg < 34.0f)
			{
				QCPP_RETURNG (g::vr_rpk_rsf + 33);
				return;
			}
			if (__indexg < 35.0f)
			{
				QCPP_RETURNG (g::vr_rpk_rsf + 34);
				return;
			}
			if (__indexg < 36.0f)
			{
				QCPP_RETURNG (g::vr_rpk_rsf + 35);
				return;
			}
		}
		if (__indexg < 43.0f)
		{
			if (__indexg < 40.0f)
			{
				if (__indexg < 37.0f)
				{
					QCPP_RETURNG (g::vr_rpk_rsf + 36);
					return;
				}
				if (__indexg < 38.0f)
				{
					QCPP_RETURNG (g::vr_rpk_rsf + 37);
					return;
				}
				if (__indexg < 39.0f)
				{
					QCPP_RETURNG (g::vr_rpk_rsf + 38);
					return;
				}
			}
			if (__indexg < 40.0f)
			{
				QCPP_RETURNG (g::vr_rpk_rsf + 39);
				return;
			}
			if (__indexg < 41.0f)
			{
				QCPP_RETURNG (g::vr_rpk_rsf + 40);
				return;
			}
			if (__indexg < 42.0f)
			{
				QCPP_RETURNG (g::vr_rpk_rsf + 41);
				return;
			}
		}
		if (__indexg < 46.0f)
		{
			if (__indexg < 43.0f)
			{
				QCPP_RETURNG (g::vr_rpk_rsf + 42);
				return;
			}
			if (__indexg < 44.0f)
			{
				QCPP_RETURNG (g::vr_rpk_rsf + 43);
				return;
			}
			if (__indexg < 45.0f)
			{
				QCPP_RETURNG (g::vr_rpk_rsf + 44);
				return;
			}
		}
		if (__indexg < 46.0f)
		{
			QCPP_RETURNG (g::vr_rpk_rsf + 45);
			return;
		}
		if (__indexg < 47.0f)
		{
			QCPP_RETURNG (g::vr_rpk_rsf + 46);
			return;
		}
		if (__indexg < 48.0f)
		{
			QCPP_RETURNG (g::vr_rpk_rsf + 47);
			return;
		}
	}
	bi::error (bi::sprintf (qstr::bounds_check_failed_0_g_g, __indexg, 48.0f));
	QCPP_RETURNG (g::vr_rpk_rsf + 47);
	return;
}

// vr_run_pickups.qc:99
void ArrayGet_vr_rpk_rcat (float __indexg)
{
	QCPP_ENTERF (24855);
	// nosave float vr_rpk_rcat[RPK_ROWS_MAX];
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 25.0f)
		{
			if (__indexg < 13.0f)
			{
				if (__indexg < 7.0f)
				{
					if (__indexg < 4.0f)
					{
						if (__indexg < 1.0f)
						{
							QCPP_RETURNG (g::vr_rpk_rcat);
							return;
						}
						if (__indexg < 2.0f)
						{
							QCPP_RETURNG (g::vr_rpk_rcat + 1);
							return;
						}
						if (__indexg < 3.0f)
						{
							QCPP_RETURNG (g::vr_rpk_rcat + 2);
							return;
						}
					}
					if (__indexg < 4.0f)
					{
						QCPP_RETURNG (g::vr_rpk_rcat + 3);
						return;
					}
					if (__indexg < 5.0f)
					{
						QCPP_RETURNG (g::vr_rpk_rcat + 4);
						return;
					}
					if (__indexg < 6.0f)
					{
						QCPP_RETURNG (g::vr_rpk_rcat + 5);
						return;
					}
				}
				if (__indexg < 10.0f)
				{
					if (__indexg < 7.0f)
					{
						QCPP_RETURNG (g::vr_rpk_rcat + 6);
						return;
					}
					if (__indexg < 8.0f)
					{
						QCPP_RETURNG (g::vr_rpk_rcat + 7);
						return;
					}
					if (__indexg < 9.0f)
					{
						QCPP_RETURNG (g::vr_rpk_rcat + 8);
						return;
					}
				}
				if (__indexg < 10.0f)
				{
					QCPP_RETURNG (g::vr_rpk_rcat + 9);
					return;
				}
				if (__indexg < 11.0f)
				{
					QCPP_RETURNG (g::vr_rpk_rcat + 10);
					return;
				}
				if (__indexg < 12.0f)
				{
					QCPP_RETURNG (g::vr_rpk_rcat + 11);
					return;
				}
			}
			if (__indexg < 19.0f)
			{
				if (__indexg < 16.0f)
				{
					if (__indexg < 13.0f)
					{
						QCPP_RETURNG (g::vr_rpk_rcat + 12);
						return;
					}
					if (__indexg < 14.0f)
					{
						QCPP_RETURNG (g::vr_rpk_rcat + 13);
						return;
					}
					if (__indexg < 15.0f)
					{
						QCPP_RETURNG (g::vr_rpk_rcat + 14);
						return;
					}
				}
				if (__indexg < 16.0f)
				{
					QCPP_RETURNG (g::vr_rpk_rcat + 15);
					return;
				}
				if (__indexg < 17.0f)
				{
					QCPP_RETURNG (g::vr_rpk_rcat + 16);
					return;
				}
				if (__indexg < 18.0f)
				{
					QCPP_RETURNG (g::vr_rpk_rcat + 17);
					return;
				}
			}
			if (__indexg < 22.0f)
			{
				if (__indexg < 19.0f)
				{
					QCPP_RETURNG (g::vr_rpk_rcat + 18);
					return;
				}
				if (__indexg < 20.0f)
				{
					QCPP_RETURNG (g::vr_rpk_rcat + 19);
					return;
				}
				if (__indexg < 21.0f)
				{
					QCPP_RETURNG (g::vr_rpk_rcat + 20);
					return;
				}
			}
			if (__indexg < 22.0f)
			{
				QCPP_RETURNG (g::vr_rpk_rcat + 21);
				return;
			}
			if (__indexg < 23.0f)
			{
				QCPP_RETURNG (g::vr_rpk_rcat + 22);
				return;
			}
			if (__indexg < 24.0f)
			{
				QCPP_RETURNG (g::vr_rpk_rcat + 23);
				return;
			}
		}
		if (__indexg < 37.0f)
		{
			if (__indexg < 31.0f)
			{
				if (__indexg < 28.0f)
				{
					if (__indexg < 25.0f)
					{
						QCPP_RETURNG (g::vr_rpk_rcat + 24);
						return;
					}
					if (__indexg < 26.0f)
					{
						QCPP_RETURNG (g::vr_rpk_rcat + 25);
						return;
					}
					if (__indexg < 27.0f)
					{
						QCPP_RETURNG (g::vr_rpk_rcat + 26);
						return;
					}
				}
				if (__indexg < 28.0f)
				{
					QCPP_RETURNG (g::vr_rpk_rcat + 27);
					return;
				}
				if (__indexg < 29.0f)
				{
					QCPP_RETURNG (g::vr_rpk_rcat + 28);
					return;
				}
				if (__indexg < 30.0f)
				{
					QCPP_RETURNG (g::vr_rpk_rcat + 29);
					return;
				}
			}
			if (__indexg < 34.0f)
			{
				if (__indexg < 31.0f)
				{
					QCPP_RETURNG (g::vr_rpk_rcat + 30);
					return;
				}
				if (__indexg < 32.0f)
				{
					QCPP_RETURNG (g::vr_rpk_rcat + 31);
					return;
				}
				if (__indexg < 33.0f)
				{
					QCPP_RETURNG (g::vr_rpk_rcat + 32);
					return;
				}
			}
			if (__indexg < 34.0f)
			{
				QCPP_RETURNG (g::vr_rpk_rcat + 33);
				return;
			}
			if (__indexg < 35.0f)
			{
				QCPP_RETURNG (g::vr_rpk_rcat + 34);
				return;
			}
			if (__indexg < 36.0f)
			{
				QCPP_RETURNG (g::vr_rpk_rcat + 35);
				return;
			}
		}
		if (__indexg < 43.0f)
		{
			if (__indexg < 40.0f)
			{
				if (__indexg < 37.0f)
				{
					QCPP_RETURNG (g::vr_rpk_rcat + 36);
					return;
				}
				if (__indexg < 38.0f)
				{
					QCPP_RETURNG (g::vr_rpk_rcat + 37);
					return;
				}
				if (__indexg < 39.0f)
				{
					QCPP_RETURNG (g::vr_rpk_rcat + 38);
					return;
				}
			}
			if (__indexg < 40.0f)
			{
				QCPP_RETURNG (g::vr_rpk_rcat + 39);
				return;
			}
			if (__indexg < 41.0f)
			{
				QCPP_RETURNG (g::vr_rpk_rcat + 40);
				return;
			}
			if (__indexg < 42.0f)
			{
				QCPP_RETURNG (g::vr_rpk_rcat + 41);
				return;
			}
		}
		if (__indexg < 46.0f)
		{
			if (__indexg < 43.0f)
			{
				QCPP_RETURNG (g::vr_rpk_rcat + 42);
				return;
			}
			if (__indexg < 44.0f)
			{
				QCPP_RETURNG (g::vr_rpk_rcat + 43);
				return;
			}
			if (__indexg < 45.0f)
			{
				QCPP_RETURNG (g::vr_rpk_rcat + 44);
				return;
			}
		}
		if (__indexg < 46.0f)
		{
			QCPP_RETURNG (g::vr_rpk_rcat + 45);
			return;
		}
		if (__indexg < 47.0f)
		{
			QCPP_RETURNG (g::vr_rpk_rcat + 46);
			return;
		}
		if (__indexg < 48.0f)
		{
			QCPP_RETURNG (g::vr_rpk_rcat + 47);
			return;
		}
	}
	bi::error (bi::sprintf (qstr::bounds_check_failed_0_g_g, __indexg, 48.0f));
	QCPP_RETURNG (g::vr_rpk_rcat + 47);
	return;
}

// vr_run_pickups.qc:100
void ArrayGet_vr_rpk_rtier (float __indexg)
{
	QCPP_ENTERF (24856);
	// nosave float vr_rpk_rtier[RPK_ROWS_MAX];
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 25.0f)
		{
			if (__indexg < 13.0f)
			{
				if (__indexg < 7.0f)
				{
					if (__indexg < 4.0f)
					{
						if (__indexg < 1.0f)
						{
							QCPP_RETURNG (g::vr_rpk_rtier);
							return;
						}
						if (__indexg < 2.0f)
						{
							QCPP_RETURNG (g::vr_rpk_rtier + 1);
							return;
						}
						if (__indexg < 3.0f)
						{
							QCPP_RETURNG (g::vr_rpk_rtier + 2);
							return;
						}
					}
					if (__indexg < 4.0f)
					{
						QCPP_RETURNG (g::vr_rpk_rtier + 3);
						return;
					}
					if (__indexg < 5.0f)
					{
						QCPP_RETURNG (g::vr_rpk_rtier + 4);
						return;
					}
					if (__indexg < 6.0f)
					{
						QCPP_RETURNG (g::vr_rpk_rtier + 5);
						return;
					}
				}
				if (__indexg < 10.0f)
				{
					if (__indexg < 7.0f)
					{
						QCPP_RETURNG (g::vr_rpk_rtier + 6);
						return;
					}
					if (__indexg < 8.0f)
					{
						QCPP_RETURNG (g::vr_rpk_rtier + 7);
						return;
					}
					if (__indexg < 9.0f)
					{
						QCPP_RETURNG (g::vr_rpk_rtier + 8);
						return;
					}
				}
				if (__indexg < 10.0f)
				{
					QCPP_RETURNG (g::vr_rpk_rtier + 9);
					return;
				}
				if (__indexg < 11.0f)
				{
					QCPP_RETURNG (g::vr_rpk_rtier + 10);
					return;
				}
				if (__indexg < 12.0f)
				{
					QCPP_RETURNG (g::vr_rpk_rtier + 11);
					return;
				}
			}
			if (__indexg < 19.0f)
			{
				if (__indexg < 16.0f)
				{
					if (__indexg < 13.0f)
					{
						QCPP_RETURNG (g::vr_rpk_rtier + 12);
						return;
					}
					if (__indexg < 14.0f)
					{
						QCPP_RETURNG (g::vr_rpk_rtier + 13);
						return;
					}
					if (__indexg < 15.0f)
					{
						QCPP_RETURNG (g::vr_rpk_rtier + 14);
						return;
					}
				}
				if (__indexg < 16.0f)
				{
					QCPP_RETURNG (g::vr_rpk_rtier + 15);
					return;
				}
				if (__indexg < 17.0f)
				{
					QCPP_RETURNG (g::vr_rpk_rtier + 16);
					return;
				}
				if (__indexg < 18.0f)
				{
					QCPP_RETURNG (g::vr_rpk_rtier + 17);
					return;
				}
			}
			if (__indexg < 22.0f)
			{
				if (__indexg < 19.0f)
				{
					QCPP_RETURNG (g::vr_rpk_rtier + 18);
					return;
				}
				if (__indexg < 20.0f)
				{
					QCPP_RETURNG (g::vr_rpk_rtier + 19);
					return;
				}
				if (__indexg < 21.0f)
				{
					QCPP_RETURNG (g::vr_rpk_rtier + 20);
					return;
				}
			}
			if (__indexg < 22.0f)
			{
				QCPP_RETURNG (g::vr_rpk_rtier + 21);
				return;
			}
			if (__indexg < 23.0f)
			{
				QCPP_RETURNG (g::vr_rpk_rtier + 22);
				return;
			}
			if (__indexg < 24.0f)
			{
				QCPP_RETURNG (g::vr_rpk_rtier + 23);
				return;
			}
		}
		if (__indexg < 37.0f)
		{
			if (__indexg < 31.0f)
			{
				if (__indexg < 28.0f)
				{
					if (__indexg < 25.0f)
					{
						QCPP_RETURNG (g::vr_rpk_rtier + 24);
						return;
					}
					if (__indexg < 26.0f)
					{
						QCPP_RETURNG (g::vr_rpk_rtier + 25);
						return;
					}
					if (__indexg < 27.0f)
					{
						QCPP_RETURNG (g::vr_rpk_rtier + 26);
						return;
					}
				}
				if (__indexg < 28.0f)
				{
					QCPP_RETURNG (g::vr_rpk_rtier + 27);
					return;
				}
				if (__indexg < 29.0f)
				{
					QCPP_RETURNG (g::vr_rpk_rtier + 28);
					return;
				}
				if (__indexg < 30.0f)
				{
					QCPP_RETURNG (g::vr_rpk_rtier + 29);
					return;
				}
			}
			if (__indexg < 34.0f)
			{
				if (__indexg < 31.0f)
				{
					QCPP_RETURNG (g::vr_rpk_rtier + 30);
					return;
				}
				if (__indexg < 32.0f)
				{
					QCPP_RETURNG (g::vr_rpk_rtier + 31);
					return;
				}
				if (__indexg < 33.0f)
				{
					QCPP_RETURNG (g::vr_rpk_rtier + 32);
					return;
				}
			}
			if (__indexg < 34.0f)
			{
				QCPP_RETURNG (g::vr_rpk_rtier + 33);
				return;
			}
			if (__indexg < 35.0f)
			{
				QCPP_RETURNG (g::vr_rpk_rtier + 34);
				return;
			}
			if (__indexg < 36.0f)
			{
				QCPP_RETURNG (g::vr_rpk_rtier + 35);
				return;
			}
		}
		if (__indexg < 43.0f)
		{
			if (__indexg < 40.0f)
			{
				if (__indexg < 37.0f)
				{
					QCPP_RETURNG (g::vr_rpk_rtier + 36);
					return;
				}
				if (__indexg < 38.0f)
				{
					QCPP_RETURNG (g::vr_rpk_rtier + 37);
					return;
				}
				if (__indexg < 39.0f)
				{
					QCPP_RETURNG (g::vr_rpk_rtier + 38);
					return;
				}
			}
			if (__indexg < 40.0f)
			{
				QCPP_RETURNG (g::vr_rpk_rtier + 39);
				return;
			}
			if (__indexg < 41.0f)
			{
				QCPP_RETURNG (g::vr_rpk_rtier + 40);
				return;
			}
			if (__indexg < 42.0f)
			{
				QCPP_RETURNG (g::vr_rpk_rtier + 41);
				return;
			}
		}
		if (__indexg < 46.0f)
		{
			if (__indexg < 43.0f)
			{
				QCPP_RETURNG (g::vr_rpk_rtier + 42);
				return;
			}
			if (__indexg < 44.0f)
			{
				QCPP_RETURNG (g::vr_rpk_rtier + 43);
				return;
			}
			if (__indexg < 45.0f)
			{
				QCPP_RETURNG (g::vr_rpk_rtier + 44);
				return;
			}
		}
		if (__indexg < 46.0f)
		{
			QCPP_RETURNG (g::vr_rpk_rtier + 45);
			return;
		}
		if (__indexg < 47.0f)
		{
			QCPP_RETURNG (g::vr_rpk_rtier + 46);
			return;
		}
		if (__indexg < 48.0f)
		{
			QCPP_RETURNG (g::vr_rpk_rtier + 47);
			return;
		}
	}
	bi::error (bi::sprintf (qstr::bounds_check_failed_0_g_g, __indexg, 48.0f));
	QCPP_RETURNG (g::vr_rpk_rtier + 47);
	return;
}

// vr_run_pickups.qc:101
void ArrayGet_vr_rpk_rwid (float __indexg)
{
	QCPP_ENTERF (24857);
	// nosave float vr_rpk_rwid[RPK_ROWS_MAX];
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 25.0f)
		{
			if (__indexg < 13.0f)
			{
				if (__indexg < 7.0f)
				{
					if (__indexg < 4.0f)
					{
						if (__indexg < 1.0f)
						{
							QCPP_RETURNG (g::vr_rpk_rwid);
							return;
						}
						if (__indexg < 2.0f)
						{
							QCPP_RETURNG (g::vr_rpk_rwid + 1);
							return;
						}
						if (__indexg < 3.0f)
						{
							QCPP_RETURNG (g::vr_rpk_rwid + 2);
							return;
						}
					}
					if (__indexg < 4.0f)
					{
						QCPP_RETURNG (g::vr_rpk_rwid + 3);
						return;
					}
					if (__indexg < 5.0f)
					{
						QCPP_RETURNG (g::vr_rpk_rwid + 4);
						return;
					}
					if (__indexg < 6.0f)
					{
						QCPP_RETURNG (g::vr_rpk_rwid + 5);
						return;
					}
				}
				if (__indexg < 10.0f)
				{
					if (__indexg < 7.0f)
					{
						QCPP_RETURNG (g::vr_rpk_rwid + 6);
						return;
					}
					if (__indexg < 8.0f)
					{
						QCPP_RETURNG (g::vr_rpk_rwid + 7);
						return;
					}
					if (__indexg < 9.0f)
					{
						QCPP_RETURNG (g::vr_rpk_rwid + 8);
						return;
					}
				}
				if (__indexg < 10.0f)
				{
					QCPP_RETURNG (g::vr_rpk_rwid + 9);
					return;
				}
				if (__indexg < 11.0f)
				{
					QCPP_RETURNG (g::vr_rpk_rwid + 10);
					return;
				}
				if (__indexg < 12.0f)
				{
					QCPP_RETURNG (g::vr_rpk_rwid + 11);
					return;
				}
			}
			if (__indexg < 19.0f)
			{
				if (__indexg < 16.0f)
				{
					if (__indexg < 13.0f)
					{
						QCPP_RETURNG (g::vr_rpk_rwid + 12);
						return;
					}
					if (__indexg < 14.0f)
					{
						QCPP_RETURNG (g::vr_rpk_rwid + 13);
						return;
					}
					if (__indexg < 15.0f)
					{
						QCPP_RETURNG (g::vr_rpk_rwid + 14);
						return;
					}
				}
				if (__indexg < 16.0f)
				{
					QCPP_RETURNG (g::vr_rpk_rwid + 15);
					return;
				}
				if (__indexg < 17.0f)
				{
					QCPP_RETURNG (g::vr_rpk_rwid + 16);
					return;
				}
				if (__indexg < 18.0f)
				{
					QCPP_RETURNG (g::vr_rpk_rwid + 17);
					return;
				}
			}
			if (__indexg < 22.0f)
			{
				if (__indexg < 19.0f)
				{
					QCPP_RETURNG (g::vr_rpk_rwid + 18);
					return;
				}
				if (__indexg < 20.0f)
				{
					QCPP_RETURNG (g::vr_rpk_rwid + 19);
					return;
				}
				if (__indexg < 21.0f)
				{
					QCPP_RETURNG (g::vr_rpk_rwid + 20);
					return;
				}
			}
			if (__indexg < 22.0f)
			{
				QCPP_RETURNG (g::vr_rpk_rwid + 21);
				return;
			}
			if (__indexg < 23.0f)
			{
				QCPP_RETURNG (g::vr_rpk_rwid + 22);
				return;
			}
			if (__indexg < 24.0f)
			{
				QCPP_RETURNG (g::vr_rpk_rwid + 23);
				return;
			}
		}
		if (__indexg < 37.0f)
		{
			if (__indexg < 31.0f)
			{
				if (__indexg < 28.0f)
				{
					if (__indexg < 25.0f)
					{
						QCPP_RETURNG (g::vr_rpk_rwid + 24);
						return;
					}
					if (__indexg < 26.0f)
					{
						QCPP_RETURNG (g::vr_rpk_rwid + 25);
						return;
					}
					if (__indexg < 27.0f)
					{
						QCPP_RETURNG (g::vr_rpk_rwid + 26);
						return;
					}
				}
				if (__indexg < 28.0f)
				{
					QCPP_RETURNG (g::vr_rpk_rwid + 27);
					return;
				}
				if (__indexg < 29.0f)
				{
					QCPP_RETURNG (g::vr_rpk_rwid + 28);
					return;
				}
				if (__indexg < 30.0f)
				{
					QCPP_RETURNG (g::vr_rpk_rwid + 29);
					return;
				}
			}
			if (__indexg < 34.0f)
			{
				if (__indexg < 31.0f)
				{
					QCPP_RETURNG (g::vr_rpk_rwid + 30);
					return;
				}
				if (__indexg < 32.0f)
				{
					QCPP_RETURNG (g::vr_rpk_rwid + 31);
					return;
				}
				if (__indexg < 33.0f)
				{
					QCPP_RETURNG (g::vr_rpk_rwid + 32);
					return;
				}
			}
			if (__indexg < 34.0f)
			{
				QCPP_RETURNG (g::vr_rpk_rwid + 33);
				return;
			}
			if (__indexg < 35.0f)
			{
				QCPP_RETURNG (g::vr_rpk_rwid + 34);
				return;
			}
			if (__indexg < 36.0f)
			{
				QCPP_RETURNG (g::vr_rpk_rwid + 35);
				return;
			}
		}
		if (__indexg < 43.0f)
		{
			if (__indexg < 40.0f)
			{
				if (__indexg < 37.0f)
				{
					QCPP_RETURNG (g::vr_rpk_rwid + 36);
					return;
				}
				if (__indexg < 38.0f)
				{
					QCPP_RETURNG (g::vr_rpk_rwid + 37);
					return;
				}
				if (__indexg < 39.0f)
				{
					QCPP_RETURNG (g::vr_rpk_rwid + 38);
					return;
				}
			}
			if (__indexg < 40.0f)
			{
				QCPP_RETURNG (g::vr_rpk_rwid + 39);
				return;
			}
			if (__indexg < 41.0f)
			{
				QCPP_RETURNG (g::vr_rpk_rwid + 40);
				return;
			}
			if (__indexg < 42.0f)
			{
				QCPP_RETURNG (g::vr_rpk_rwid + 41);
				return;
			}
		}
		if (__indexg < 46.0f)
		{
			if (__indexg < 43.0f)
			{
				QCPP_RETURNG (g::vr_rpk_rwid + 42);
				return;
			}
			if (__indexg < 44.0f)
			{
				QCPP_RETURNG (g::vr_rpk_rwid + 43);
				return;
			}
			if (__indexg < 45.0f)
			{
				QCPP_RETURNG (g::vr_rpk_rwid + 44);
				return;
			}
		}
		if (__indexg < 46.0f)
		{
			QCPP_RETURNG (g::vr_rpk_rwid + 45);
			return;
		}
		if (__indexg < 47.0f)
		{
			QCPP_RETURNG (g::vr_rpk_rwid + 46);
			return;
		}
		if (__indexg < 48.0f)
		{
			QCPP_RETURNG (g::vr_rpk_rwid + 47);
			return;
		}
	}
	bi::error (bi::sprintf (qstr::bounds_check_failed_0_g_g, __indexg, 48.0f));
	QCPP_RETURNG (g::vr_rpk_rwid + 47);
	return;
}

// vr_run_pickups.qc:102
void ArrayGet_vr_rpk_raid (float __indexg)
{
	QCPP_ENTERF (24858);
	// nosave float vr_rpk_raid[RPK_ROWS_MAX];
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 25.0f)
		{
			if (__indexg < 13.0f)
			{
				if (__indexg < 7.0f)
				{
					if (__indexg < 4.0f)
					{
						if (__indexg < 1.0f)
						{
							QCPP_RETURNG (g::vr_rpk_raid);
							return;
						}
						if (__indexg < 2.0f)
						{
							QCPP_RETURNG (g::vr_rpk_raid + 1);
							return;
						}
						if (__indexg < 3.0f)
						{
							QCPP_RETURNG (g::vr_rpk_raid + 2);
							return;
						}
					}
					if (__indexg < 4.0f)
					{
						QCPP_RETURNG (g::vr_rpk_raid + 3);
						return;
					}
					if (__indexg < 5.0f)
					{
						QCPP_RETURNG (g::vr_rpk_raid + 4);
						return;
					}
					if (__indexg < 6.0f)
					{
						QCPP_RETURNG (g::vr_rpk_raid + 5);
						return;
					}
				}
				if (__indexg < 10.0f)
				{
					if (__indexg < 7.0f)
					{
						QCPP_RETURNG (g::vr_rpk_raid + 6);
						return;
					}
					if (__indexg < 8.0f)
					{
						QCPP_RETURNG (g::vr_rpk_raid + 7);
						return;
					}
					if (__indexg < 9.0f)
					{
						QCPP_RETURNG (g::vr_rpk_raid + 8);
						return;
					}
				}
				if (__indexg < 10.0f)
				{
					QCPP_RETURNG (g::vr_rpk_raid + 9);
					return;
				}
				if (__indexg < 11.0f)
				{
					QCPP_RETURNG (g::vr_rpk_raid + 10);
					return;
				}
				if (__indexg < 12.0f)
				{
					QCPP_RETURNG (g::vr_rpk_raid + 11);
					return;
				}
			}
			if (__indexg < 19.0f)
			{
				if (__indexg < 16.0f)
				{
					if (__indexg < 13.0f)
					{
						QCPP_RETURNG (g::vr_rpk_raid + 12);
						return;
					}
					if (__indexg < 14.0f)
					{
						QCPP_RETURNG (g::vr_rpk_raid + 13);
						return;
					}
					if (__indexg < 15.0f)
					{
						QCPP_RETURNG (g::vr_rpk_raid + 14);
						return;
					}
				}
				if (__indexg < 16.0f)
				{
					QCPP_RETURNG (g::vr_rpk_raid + 15);
					return;
				}
				if (__indexg < 17.0f)
				{
					QCPP_RETURNG (g::vr_rpk_raid + 16);
					return;
				}
				if (__indexg < 18.0f)
				{
					QCPP_RETURNG (g::vr_rpk_raid + 17);
					return;
				}
			}
			if (__indexg < 22.0f)
			{
				if (__indexg < 19.0f)
				{
					QCPP_RETURNG (g::vr_rpk_raid + 18);
					return;
				}
				if (__indexg < 20.0f)
				{
					QCPP_RETURNG (g::vr_rpk_raid + 19);
					return;
				}
				if (__indexg < 21.0f)
				{
					QCPP_RETURNG (g::vr_rpk_raid + 20);
					return;
				}
			}
			if (__indexg < 22.0f)
			{
				QCPP_RETURNG (g::vr_rpk_raid + 21);
				return;
			}
			if (__indexg < 23.0f)
			{
				QCPP_RETURNG (g::vr_rpk_raid + 22);
				return;
			}
			if (__indexg < 24.0f)
			{
				QCPP_RETURNG (g::vr_rpk_raid + 23);
				return;
			}
		}
		if (__indexg < 37.0f)
		{
			if (__indexg < 31.0f)
			{
				if (__indexg < 28.0f)
				{
					if (__indexg < 25.0f)
					{
						QCPP_RETURNG (g::vr_rpk_raid + 24);
						return;
					}
					if (__indexg < 26.0f)
					{
						QCPP_RETURNG (g::vr_rpk_raid + 25);
						return;
					}
					if (__indexg < 27.0f)
					{
						QCPP_RETURNG (g::vr_rpk_raid + 26);
						return;
					}
				}
				if (__indexg < 28.0f)
				{
					QCPP_RETURNG (g::vr_rpk_raid + 27);
					return;
				}
				if (__indexg < 29.0f)
				{
					QCPP_RETURNG (g::vr_rpk_raid + 28);
					return;
				}
				if (__indexg < 30.0f)
				{
					QCPP_RETURNG (g::vr_rpk_raid + 29);
					return;
				}
			}
			if (__indexg < 34.0f)
			{
				if (__indexg < 31.0f)
				{
					QCPP_RETURNG (g::vr_rpk_raid + 30);
					return;
				}
				if (__indexg < 32.0f)
				{
					QCPP_RETURNG (g::vr_rpk_raid + 31);
					return;
				}
				if (__indexg < 33.0f)
				{
					QCPP_RETURNG (g::vr_rpk_raid + 32);
					return;
				}
			}
			if (__indexg < 34.0f)
			{
				QCPP_RETURNG (g::vr_rpk_raid + 33);
				return;
			}
			if (__indexg < 35.0f)
			{
				QCPP_RETURNG (g::vr_rpk_raid + 34);
				return;
			}
			if (__indexg < 36.0f)
			{
				QCPP_RETURNG (g::vr_rpk_raid + 35);
				return;
			}
		}
		if (__indexg < 43.0f)
		{
			if (__indexg < 40.0f)
			{
				if (__indexg < 37.0f)
				{
					QCPP_RETURNG (g::vr_rpk_raid + 36);
					return;
				}
				if (__indexg < 38.0f)
				{
					QCPP_RETURNG (g::vr_rpk_raid + 37);
					return;
				}
				if (__indexg < 39.0f)
				{
					QCPP_RETURNG (g::vr_rpk_raid + 38);
					return;
				}
			}
			if (__indexg < 40.0f)
			{
				QCPP_RETURNG (g::vr_rpk_raid + 39);
				return;
			}
			if (__indexg < 41.0f)
			{
				QCPP_RETURNG (g::vr_rpk_raid + 40);
				return;
			}
			if (__indexg < 42.0f)
			{
				QCPP_RETURNG (g::vr_rpk_raid + 41);
				return;
			}
		}
		if (__indexg < 46.0f)
		{
			if (__indexg < 43.0f)
			{
				QCPP_RETURNG (g::vr_rpk_raid + 42);
				return;
			}
			if (__indexg < 44.0f)
			{
				QCPP_RETURNG (g::vr_rpk_raid + 43);
				return;
			}
			if (__indexg < 45.0f)
			{
				QCPP_RETURNG (g::vr_rpk_raid + 44);
				return;
			}
		}
		if (__indexg < 46.0f)
		{
			QCPP_RETURNG (g::vr_rpk_raid + 45);
			return;
		}
		if (__indexg < 47.0f)
		{
			QCPP_RETURNG (g::vr_rpk_raid + 46);
			return;
		}
		if (__indexg < 48.0f)
		{
			QCPP_RETURNG (g::vr_rpk_raid + 47);
			return;
		}
	}
	bi::error (bi::sprintf (qstr::bounds_check_failed_0_g_g, __indexg, 48.0f));
	QCPP_RETURNG (g::vr_rpk_raid + 47);
	return;
}

// vr_run_pickups.qc:103
void ArrayGet_vr_rpk_rad (float __indexg)
{
	QCPP_ENTERF (24859);
	// nosave float vr_rpk_rad[RPK_ROWS_MAX];
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 25.0f)
		{
			if (__indexg < 13.0f)
			{
				if (__indexg < 7.0f)
				{
					if (__indexg < 4.0f)
					{
						if (__indexg < 1.0f)
						{
							QCPP_RETURNG (g::vr_rpk_rad);
							return;
						}
						if (__indexg < 2.0f)
						{
							QCPP_RETURNG (g::vr_rpk_rad + 1);
							return;
						}
						if (__indexg < 3.0f)
						{
							QCPP_RETURNG (g::vr_rpk_rad + 2);
							return;
						}
					}
					if (__indexg < 4.0f)
					{
						QCPP_RETURNG (g::vr_rpk_rad + 3);
						return;
					}
					if (__indexg < 5.0f)
					{
						QCPP_RETURNG (g::vr_rpk_rad + 4);
						return;
					}
					if (__indexg < 6.0f)
					{
						QCPP_RETURNG (g::vr_rpk_rad + 5);
						return;
					}
				}
				if (__indexg < 10.0f)
				{
					if (__indexg < 7.0f)
					{
						QCPP_RETURNG (g::vr_rpk_rad + 6);
						return;
					}
					if (__indexg < 8.0f)
					{
						QCPP_RETURNG (g::vr_rpk_rad + 7);
						return;
					}
					if (__indexg < 9.0f)
					{
						QCPP_RETURNG (g::vr_rpk_rad + 8);
						return;
					}
				}
				if (__indexg < 10.0f)
				{
					QCPP_RETURNG (g::vr_rpk_rad + 9);
					return;
				}
				if (__indexg < 11.0f)
				{
					QCPP_RETURNG (g::vr_rpk_rad + 10);
					return;
				}
				if (__indexg < 12.0f)
				{
					QCPP_RETURNG (g::vr_rpk_rad + 11);
					return;
				}
			}
			if (__indexg < 19.0f)
			{
				if (__indexg < 16.0f)
				{
					if (__indexg < 13.0f)
					{
						QCPP_RETURNG (g::vr_rpk_rad + 12);
						return;
					}
					if (__indexg < 14.0f)
					{
						QCPP_RETURNG (g::vr_rpk_rad + 13);
						return;
					}
					if (__indexg < 15.0f)
					{
						QCPP_RETURNG (g::vr_rpk_rad + 14);
						return;
					}
				}
				if (__indexg < 16.0f)
				{
					QCPP_RETURNG (g::vr_rpk_rad + 15);
					return;
				}
				if (__indexg < 17.0f)
				{
					QCPP_RETURNG (g::vr_rpk_rad + 16);
					return;
				}
				if (__indexg < 18.0f)
				{
					QCPP_RETURNG (g::vr_rpk_rad + 17);
					return;
				}
			}
			if (__indexg < 22.0f)
			{
				if (__indexg < 19.0f)
				{
					QCPP_RETURNG (g::vr_rpk_rad + 18);
					return;
				}
				if (__indexg < 20.0f)
				{
					QCPP_RETURNG (g::vr_rpk_rad + 19);
					return;
				}
				if (__indexg < 21.0f)
				{
					QCPP_RETURNG (g::vr_rpk_rad + 20);
					return;
				}
			}
			if (__indexg < 22.0f)
			{
				QCPP_RETURNG (g::vr_rpk_rad + 21);
				return;
			}
			if (__indexg < 23.0f)
			{
				QCPP_RETURNG (g::vr_rpk_rad + 22);
				return;
			}
			if (__indexg < 24.0f)
			{
				QCPP_RETURNG (g::vr_rpk_rad + 23);
				return;
			}
		}
		if (__indexg < 37.0f)
		{
			if (__indexg < 31.0f)
			{
				if (__indexg < 28.0f)
				{
					if (__indexg < 25.0f)
					{
						QCPP_RETURNG (g::vr_rpk_rad + 24);
						return;
					}
					if (__indexg < 26.0f)
					{
						QCPP_RETURNG (g::vr_rpk_rad + 25);
						return;
					}
					if (__indexg < 27.0f)
					{
						QCPP_RETURNG (g::vr_rpk_rad + 26);
						return;
					}
				}
				if (__indexg < 28.0f)
				{
					QCPP_RETURNG (g::vr_rpk_rad + 27);
					return;
				}
				if (__indexg < 29.0f)
				{
					QCPP_RETURNG (g::vr_rpk_rad + 28);
					return;
				}
				if (__indexg < 30.0f)
				{
					QCPP_RETURNG (g::vr_rpk_rad + 29);
					return;
				}
			}
			if (__indexg < 34.0f)
			{
				if (__indexg < 31.0f)
				{
					QCPP_RETURNG (g::vr_rpk_rad + 30);
					return;
				}
				if (__indexg < 32.0f)
				{
					QCPP_RETURNG (g::vr_rpk_rad + 31);
					return;
				}
				if (__indexg < 33.0f)
				{
					QCPP_RETURNG (g::vr_rpk_rad + 32);
					return;
				}
			}
			if (__indexg < 34.0f)
			{
				QCPP_RETURNG (g::vr_rpk_rad + 33);
				return;
			}
			if (__indexg < 35.0f)
			{
				QCPP_RETURNG (g::vr_rpk_rad + 34);
				return;
			}
			if (__indexg < 36.0f)
			{
				QCPP_RETURNG (g::vr_rpk_rad + 35);
				return;
			}
		}
		if (__indexg < 43.0f)
		{
			if (__indexg < 40.0f)
			{
				if (__indexg < 37.0f)
				{
					QCPP_RETURNG (g::vr_rpk_rad + 36);
					return;
				}
				if (__indexg < 38.0f)
				{
					QCPP_RETURNG (g::vr_rpk_rad + 37);
					return;
				}
				if (__indexg < 39.0f)
				{
					QCPP_RETURNG (g::vr_rpk_rad + 38);
					return;
				}
			}
			if (__indexg < 40.0f)
			{
				QCPP_RETURNG (g::vr_rpk_rad + 39);
				return;
			}
			if (__indexg < 41.0f)
			{
				QCPP_RETURNG (g::vr_rpk_rad + 40);
				return;
			}
			if (__indexg < 42.0f)
			{
				QCPP_RETURNG (g::vr_rpk_rad + 41);
				return;
			}
		}
		if (__indexg < 46.0f)
		{
			if (__indexg < 43.0f)
			{
				QCPP_RETURNG (g::vr_rpk_rad + 42);
				return;
			}
			if (__indexg < 44.0f)
			{
				QCPP_RETURNG (g::vr_rpk_rad + 43);
				return;
			}
			if (__indexg < 45.0f)
			{
				QCPP_RETURNG (g::vr_rpk_rad + 44);
				return;
			}
		}
		if (__indexg < 46.0f)
		{
			QCPP_RETURNG (g::vr_rpk_rad + 45);
			return;
		}
		if (__indexg < 47.0f)
		{
			QCPP_RETURNG (g::vr_rpk_rad + 46);
			return;
		}
		if (__indexg < 48.0f)
		{
			QCPP_RETURNG (g::vr_rpk_rad + 47);
			return;
		}
	}
	bi::error (bi::sprintf (qstr::bounds_check_failed_0_g_g, __indexg, 48.0f));
	QCPP_RETURNG (g::vr_rpk_rad + 47);
	return;
}

// vr_run_pickups.qc:43
void ArrayGet_vr_rpk_bad (float __indexg)
{
	QCPP_ENTERF (24860);
	// nosave float vr_rpk_bad[RPK_ROWS_MAX + 1]; // 1: a row whose spawn function refused it on this map
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 25.0f)
		{
			if (__indexg < 13.0f)
			{
				if (__indexg < 7.0f)
				{
					if (__indexg < 4.0f)
					{
						if (__indexg < 1.0f)
						{
							QCPP_RETURNG (g::vr_rpk_bad);
							return;
						}
						if (__indexg < 2.0f)
						{
							QCPP_RETURNG (g::vr_rpk_bad + 1);
							return;
						}
						if (__indexg < 3.0f)
						{
							QCPP_RETURNG (g::vr_rpk_bad + 2);
							return;
						}
					}
					if (__indexg < 4.0f)
					{
						QCPP_RETURNG (g::vr_rpk_bad + 3);
						return;
					}
					if (__indexg < 5.0f)
					{
						QCPP_RETURNG (g::vr_rpk_bad + 4);
						return;
					}
					if (__indexg < 6.0f)
					{
						QCPP_RETURNG (g::vr_rpk_bad + 5);
						return;
					}
				}
				if (__indexg < 10.0f)
				{
					if (__indexg < 7.0f)
					{
						QCPP_RETURNG (g::vr_rpk_bad + 6);
						return;
					}
					if (__indexg < 8.0f)
					{
						QCPP_RETURNG (g::vr_rpk_bad + 7);
						return;
					}
					if (__indexg < 9.0f)
					{
						QCPP_RETURNG (g::vr_rpk_bad + 8);
						return;
					}
				}
				if (__indexg < 10.0f)
				{
					QCPP_RETURNG (g::vr_rpk_bad + 9);
					return;
				}
				if (__indexg < 11.0f)
				{
					QCPP_RETURNG (g::vr_rpk_bad + 10);
					return;
				}
				if (__indexg < 12.0f)
				{
					QCPP_RETURNG (g::vr_rpk_bad + 11);
					return;
				}
			}
			if (__indexg < 19.0f)
			{
				if (__indexg < 16.0f)
				{
					if (__indexg < 13.0f)
					{
						QCPP_RETURNG (g::vr_rpk_bad + 12);
						return;
					}
					if (__indexg < 14.0f)
					{
						QCPP_RETURNG (g::vr_rpk_bad + 13);
						return;
					}
					if (__indexg < 15.0f)
					{
						QCPP_RETURNG (g::vr_rpk_bad + 14);
						return;
					}
				}
				if (__indexg < 16.0f)
				{
					QCPP_RETURNG (g::vr_rpk_bad + 15);
					return;
				}
				if (__indexg < 17.0f)
				{
					QCPP_RETURNG (g::vr_rpk_bad + 16);
					return;
				}
				if (__indexg < 18.0f)
				{
					QCPP_RETURNG (g::vr_rpk_bad + 17);
					return;
				}
			}
			if (__indexg < 22.0f)
			{
				if (__indexg < 19.0f)
				{
					QCPP_RETURNG (g::vr_rpk_bad + 18);
					return;
				}
				if (__indexg < 20.0f)
				{
					QCPP_RETURNG (g::vr_rpk_bad + 19);
					return;
				}
				if (__indexg < 21.0f)
				{
					QCPP_RETURNG (g::vr_rpk_bad + 20);
					return;
				}
			}
			if (__indexg < 22.0f)
			{
				QCPP_RETURNG (g::vr_rpk_bad + 21);
				return;
			}
			if (__indexg < 23.0f)
			{
				QCPP_RETURNG (g::vr_rpk_bad + 22);
				return;
			}
			if (__indexg < 24.0f)
			{
				QCPP_RETURNG (g::vr_rpk_bad + 23);
				return;
			}
		}
		if (__indexg < 37.0f)
		{
			if (__indexg < 31.0f)
			{
				if (__indexg < 28.0f)
				{
					if (__indexg < 25.0f)
					{
						QCPP_RETURNG (g::vr_rpk_bad + 24);
						return;
					}
					if (__indexg < 26.0f)
					{
						QCPP_RETURNG (g::vr_rpk_bad + 25);
						return;
					}
					if (__indexg < 27.0f)
					{
						QCPP_RETURNG (g::vr_rpk_bad + 26);
						return;
					}
				}
				if (__indexg < 28.0f)
				{
					QCPP_RETURNG (g::vr_rpk_bad + 27);
					return;
				}
				if (__indexg < 29.0f)
				{
					QCPP_RETURNG (g::vr_rpk_bad + 28);
					return;
				}
				if (__indexg < 30.0f)
				{
					QCPP_RETURNG (g::vr_rpk_bad + 29);
					return;
				}
			}
			if (__indexg < 34.0f)
			{
				if (__indexg < 31.0f)
				{
					QCPP_RETURNG (g::vr_rpk_bad + 30);
					return;
				}
				if (__indexg < 32.0f)
				{
					QCPP_RETURNG (g::vr_rpk_bad + 31);
					return;
				}
				if (__indexg < 33.0f)
				{
					QCPP_RETURNG (g::vr_rpk_bad + 32);
					return;
				}
			}
			if (__indexg < 34.0f)
			{
				QCPP_RETURNG (g::vr_rpk_bad + 33);
				return;
			}
			if (__indexg < 35.0f)
			{
				QCPP_RETURNG (g::vr_rpk_bad + 34);
				return;
			}
			if (__indexg < 36.0f)
			{
				QCPP_RETURNG (g::vr_rpk_bad + 35);
				return;
			}
		}
		if (__indexg < 43.0f)
		{
			if (__indexg < 40.0f)
			{
				if (__indexg < 37.0f)
				{
					QCPP_RETURNG (g::vr_rpk_bad + 36);
					return;
				}
				if (__indexg < 38.0f)
				{
					QCPP_RETURNG (g::vr_rpk_bad + 37);
					return;
				}
				if (__indexg < 39.0f)
				{
					QCPP_RETURNG (g::vr_rpk_bad + 38);
					return;
				}
			}
			if (__indexg < 40.0f)
			{
				QCPP_RETURNG (g::vr_rpk_bad + 39);
				return;
			}
			if (__indexg < 41.0f)
			{
				QCPP_RETURNG (g::vr_rpk_bad + 40);
				return;
			}
			if (__indexg < 42.0f)
			{
				QCPP_RETURNG (g::vr_rpk_bad + 41);
				return;
			}
		}
		if (__indexg < 46.0f)
		{
			if (__indexg < 43.0f)
			{
				QCPP_RETURNG (g::vr_rpk_bad + 42);
				return;
			}
			if (__indexg < 44.0f)
			{
				QCPP_RETURNG (g::vr_rpk_bad + 43);
				return;
			}
			if (__indexg < 45.0f)
			{
				QCPP_RETURNG (g::vr_rpk_bad + 44);
				return;
			}
		}
		if (__indexg < 46.0f)
		{
			QCPP_RETURNG (g::vr_rpk_bad + 45);
			return;
		}
		if (__indexg < 47.0f)
		{
			QCPP_RETURNG (g::vr_rpk_bad + 46);
			return;
		}
		if (__indexg < 48.0f)
		{
			QCPP_RETURNG (g::vr_rpk_bad + 47);
			return;
		}
		if (__indexg < 49.0f)
		{
			QCPP_RETURNG (g::vr_rpk_bad + 48);
			return;
		}
	}
	bi::error (bi::sprintf (qstr::bounds_check_failed_0_g_g, __indexg, 49.0f));
	QCPP_RETURNG (g::vr_rpk_bad + 48);
	return;
}

// vr_run_pickups.qc:276
void ArraySet_vr_rpk_cand (float indexs___, float value___)
{
	QCPP_ENTERF (24861);
	// float vr_rpk_cand[RPK_ROWS_MAX + 1];
	if (!(indexs___ < 0.0f))
	{
		if (!(indexs___ >= 49.0f))
		{
			if (indexs___ < 25.0f)
			{
				if (indexs___ < 13.0f)
				{
					if (indexs___ < 7.0f)
					{
						if (indexs___ < 4.0f)
						{
							if (indexs___ < 1.0f)
							{
								G->vr_rpk_cand[0] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 2.0f)
							{
								G->vr_rpk_cand[1] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 3.0f)
							{
								G->vr_rpk_cand[2] = value___;
								QCPP_LEAVE ();
								return;
							}
						}
						if (indexs___ < 4.0f)
						{
							G->vr_rpk_cand[3] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 5.0f)
						{
							G->vr_rpk_cand[4] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 6.0f)
						{
							G->vr_rpk_cand[5] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 10.0f)
					{
						if (indexs___ < 7.0f)
						{
							G->vr_rpk_cand[6] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 8.0f)
						{
							G->vr_rpk_cand[7] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 9.0f)
						{
							G->vr_rpk_cand[8] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 10.0f)
					{
						G->vr_rpk_cand[9] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 11.0f)
					{
						G->vr_rpk_cand[10] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 12.0f)
					{
						G->vr_rpk_cand[11] = value___;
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
							G->vr_rpk_cand[12] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 14.0f)
						{
							G->vr_rpk_cand[13] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 15.0f)
						{
							G->vr_rpk_cand[14] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 16.0f)
					{
						G->vr_rpk_cand[15] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 17.0f)
					{
						G->vr_rpk_cand[16] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 18.0f)
					{
						G->vr_rpk_cand[17] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 22.0f)
				{
					if (indexs___ < 19.0f)
					{
						G->vr_rpk_cand[18] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 20.0f)
					{
						G->vr_rpk_cand[19] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 21.0f)
					{
						G->vr_rpk_cand[20] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 22.0f)
				{
					G->vr_rpk_cand[21] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 23.0f)
				{
					G->vr_rpk_cand[22] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 24.0f)
				{
					G->vr_rpk_cand[23] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 37.0f)
			{
				if (indexs___ < 31.0f)
				{
					if (indexs___ < 28.0f)
					{
						if (indexs___ < 25.0f)
						{
							G->vr_rpk_cand[24] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 26.0f)
						{
							G->vr_rpk_cand[25] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 27.0f)
						{
							G->vr_rpk_cand[26] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 28.0f)
					{
						G->vr_rpk_cand[27] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 29.0f)
					{
						G->vr_rpk_cand[28] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 30.0f)
					{
						G->vr_rpk_cand[29] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 34.0f)
				{
					if (indexs___ < 31.0f)
					{
						G->vr_rpk_cand[30] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 32.0f)
					{
						G->vr_rpk_cand[31] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 33.0f)
					{
						G->vr_rpk_cand[32] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 34.0f)
				{
					G->vr_rpk_cand[33] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 35.0f)
				{
					G->vr_rpk_cand[34] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 36.0f)
				{
					G->vr_rpk_cand[35] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 43.0f)
			{
				if (indexs___ < 40.0f)
				{
					if (indexs___ < 37.0f)
					{
						G->vr_rpk_cand[36] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 38.0f)
					{
						G->vr_rpk_cand[37] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 39.0f)
					{
						G->vr_rpk_cand[38] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 40.0f)
				{
					G->vr_rpk_cand[39] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 41.0f)
				{
					G->vr_rpk_cand[40] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 42.0f)
				{
					G->vr_rpk_cand[41] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 46.0f)
			{
				if (indexs___ < 43.0f)
				{
					G->vr_rpk_cand[42] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 44.0f)
				{
					G->vr_rpk_cand[43] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 45.0f)
				{
					G->vr_rpk_cand[44] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 46.0f)
			{
				G->vr_rpk_cand[45] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 47.0f)
			{
				G->vr_rpk_cand[46] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 48.0f)
			{
				G->vr_rpk_cand[47] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 49.0f)
			{
				G->vr_rpk_cand[48] = value___;
				QCPP_LEAVE ();
				return;
			}
		}
	}
	bi::error (qstr::bounds_check_failed_nl);
	QCPP_LEAVE ();
	return;
}

// vr_run_pickups.qc:276
void ArrayGet_vr_rpk_cand (float __indexg)
{
	QCPP_ENTERF (24862);
	// float vr_rpk_cand[RPK_ROWS_MAX + 1];
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 25.0f)
		{
			if (__indexg < 13.0f)
			{
				if (__indexg < 7.0f)
				{
					if (__indexg < 4.0f)
					{
						if (__indexg < 1.0f)
						{
							QCPP_RETURNG (g::vr_rpk_cand);
							return;
						}
						if (__indexg < 2.0f)
						{
							QCPP_RETURNG (g::vr_rpk_cand + 1);
							return;
						}
						if (__indexg < 3.0f)
						{
							QCPP_RETURNG (g::vr_rpk_cand + 2);
							return;
						}
					}
					if (__indexg < 4.0f)
					{
						QCPP_RETURNG (g::vr_rpk_cand + 3);
						return;
					}
					if (__indexg < 5.0f)
					{
						QCPP_RETURNG (g::vr_rpk_cand + 4);
						return;
					}
					if (__indexg < 6.0f)
					{
						QCPP_RETURNG (g::vr_rpk_cand + 5);
						return;
					}
				}
				if (__indexg < 10.0f)
				{
					if (__indexg < 7.0f)
					{
						QCPP_RETURNG (g::vr_rpk_cand + 6);
						return;
					}
					if (__indexg < 8.0f)
					{
						QCPP_RETURNG (g::vr_rpk_cand + 7);
						return;
					}
					if (__indexg < 9.0f)
					{
						QCPP_RETURNG (g::vr_rpk_cand + 8);
						return;
					}
				}
				if (__indexg < 10.0f)
				{
					QCPP_RETURNG (g::vr_rpk_cand + 9);
					return;
				}
				if (__indexg < 11.0f)
				{
					QCPP_RETURNG (g::vr_rpk_cand + 10);
					return;
				}
				if (__indexg < 12.0f)
				{
					QCPP_RETURNG (g::vr_rpk_cand + 11);
					return;
				}
			}
			if (__indexg < 19.0f)
			{
				if (__indexg < 16.0f)
				{
					if (__indexg < 13.0f)
					{
						QCPP_RETURNG (g::vr_rpk_cand + 12);
						return;
					}
					if (__indexg < 14.0f)
					{
						QCPP_RETURNG (g::vr_rpk_cand + 13);
						return;
					}
					if (__indexg < 15.0f)
					{
						QCPP_RETURNG (g::vr_rpk_cand + 14);
						return;
					}
				}
				if (__indexg < 16.0f)
				{
					QCPP_RETURNG (g::vr_rpk_cand + 15);
					return;
				}
				if (__indexg < 17.0f)
				{
					QCPP_RETURNG (g::vr_rpk_cand + 16);
					return;
				}
				if (__indexg < 18.0f)
				{
					QCPP_RETURNG (g::vr_rpk_cand + 17);
					return;
				}
			}
			if (__indexg < 22.0f)
			{
				if (__indexg < 19.0f)
				{
					QCPP_RETURNG (g::vr_rpk_cand + 18);
					return;
				}
				if (__indexg < 20.0f)
				{
					QCPP_RETURNG (g::vr_rpk_cand + 19);
					return;
				}
				if (__indexg < 21.0f)
				{
					QCPP_RETURNG (g::vr_rpk_cand + 20);
					return;
				}
			}
			if (__indexg < 22.0f)
			{
				QCPP_RETURNG (g::vr_rpk_cand + 21);
				return;
			}
			if (__indexg < 23.0f)
			{
				QCPP_RETURNG (g::vr_rpk_cand + 22);
				return;
			}
			if (__indexg < 24.0f)
			{
				QCPP_RETURNG (g::vr_rpk_cand + 23);
				return;
			}
		}
		if (__indexg < 37.0f)
		{
			if (__indexg < 31.0f)
			{
				if (__indexg < 28.0f)
				{
					if (__indexg < 25.0f)
					{
						QCPP_RETURNG (g::vr_rpk_cand + 24);
						return;
					}
					if (__indexg < 26.0f)
					{
						QCPP_RETURNG (g::vr_rpk_cand + 25);
						return;
					}
					if (__indexg < 27.0f)
					{
						QCPP_RETURNG (g::vr_rpk_cand + 26);
						return;
					}
				}
				if (__indexg < 28.0f)
				{
					QCPP_RETURNG (g::vr_rpk_cand + 27);
					return;
				}
				if (__indexg < 29.0f)
				{
					QCPP_RETURNG (g::vr_rpk_cand + 28);
					return;
				}
				if (__indexg < 30.0f)
				{
					QCPP_RETURNG (g::vr_rpk_cand + 29);
					return;
				}
			}
			if (__indexg < 34.0f)
			{
				if (__indexg < 31.0f)
				{
					QCPP_RETURNG (g::vr_rpk_cand + 30);
					return;
				}
				if (__indexg < 32.0f)
				{
					QCPP_RETURNG (g::vr_rpk_cand + 31);
					return;
				}
				if (__indexg < 33.0f)
				{
					QCPP_RETURNG (g::vr_rpk_cand + 32);
					return;
				}
			}
			if (__indexg < 34.0f)
			{
				QCPP_RETURNG (g::vr_rpk_cand + 33);
				return;
			}
			if (__indexg < 35.0f)
			{
				QCPP_RETURNG (g::vr_rpk_cand + 34);
				return;
			}
			if (__indexg < 36.0f)
			{
				QCPP_RETURNG (g::vr_rpk_cand + 35);
				return;
			}
		}
		if (__indexg < 43.0f)
		{
			if (__indexg < 40.0f)
			{
				if (__indexg < 37.0f)
				{
					QCPP_RETURNG (g::vr_rpk_cand + 36);
					return;
				}
				if (__indexg < 38.0f)
				{
					QCPP_RETURNG (g::vr_rpk_cand + 37);
					return;
				}
				if (__indexg < 39.0f)
				{
					QCPP_RETURNG (g::vr_rpk_cand + 38);
					return;
				}
			}
			if (__indexg < 40.0f)
			{
				QCPP_RETURNG (g::vr_rpk_cand + 39);
				return;
			}
			if (__indexg < 41.0f)
			{
				QCPP_RETURNG (g::vr_rpk_cand + 40);
				return;
			}
			if (__indexg < 42.0f)
			{
				QCPP_RETURNG (g::vr_rpk_cand + 41);
				return;
			}
		}
		if (__indexg < 46.0f)
		{
			if (__indexg < 43.0f)
			{
				QCPP_RETURNG (g::vr_rpk_cand + 42);
				return;
			}
			if (__indexg < 44.0f)
			{
				QCPP_RETURNG (g::vr_rpk_cand + 43);
				return;
			}
			if (__indexg < 45.0f)
			{
				QCPP_RETURNG (g::vr_rpk_cand + 44);
				return;
			}
		}
		if (__indexg < 46.0f)
		{
			QCPP_RETURNG (g::vr_rpk_cand + 45);
			return;
		}
		if (__indexg < 47.0f)
		{
			QCPP_RETURNG (g::vr_rpk_cand + 46);
			return;
		}
		if (__indexg < 48.0f)
		{
			QCPP_RETURNG (g::vr_rpk_cand + 47);
			return;
		}
		if (__indexg < 49.0f)
		{
			QCPP_RETURNG (g::vr_rpk_cand + 48);
			return;
		}
	}
	bi::error (bi::sprintf (qstr::bounds_check_failed_0_g_g, __indexg, 49.0f));
	QCPP_RETURNG (g::vr_rpk_cand + 48);
	return;
}

// vr_run_pickups.qc:43
void ArraySet_vr_rpk_bad (float indexs___, float value___)
{
	QCPP_ENTERF (24863);
	// nosave float vr_rpk_bad[RPK_ROWS_MAX + 1]; // 1: a row whose spawn function refused it on this map
	if (!(indexs___ < 0.0f))
	{
		if (!(indexs___ >= 49.0f))
		{
			if (indexs___ < 25.0f)
			{
				if (indexs___ < 13.0f)
				{
					if (indexs___ < 7.0f)
					{
						if (indexs___ < 4.0f)
						{
							if (indexs___ < 1.0f)
							{
								G->vr_rpk_bad[0] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 2.0f)
							{
								G->vr_rpk_bad[1] = value___;
								QCPP_LEAVE ();
								return;
							}
							if (indexs___ < 3.0f)
							{
								G->vr_rpk_bad[2] = value___;
								QCPP_LEAVE ();
								return;
							}
						}
						if (indexs___ < 4.0f)
						{
							G->vr_rpk_bad[3] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 5.0f)
						{
							G->vr_rpk_bad[4] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 6.0f)
						{
							G->vr_rpk_bad[5] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 10.0f)
					{
						if (indexs___ < 7.0f)
						{
							G->vr_rpk_bad[6] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 8.0f)
						{
							G->vr_rpk_bad[7] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 9.0f)
						{
							G->vr_rpk_bad[8] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 10.0f)
					{
						G->vr_rpk_bad[9] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 11.0f)
					{
						G->vr_rpk_bad[10] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 12.0f)
					{
						G->vr_rpk_bad[11] = value___;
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
							G->vr_rpk_bad[12] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 14.0f)
						{
							G->vr_rpk_bad[13] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 15.0f)
						{
							G->vr_rpk_bad[14] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 16.0f)
					{
						G->vr_rpk_bad[15] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 17.0f)
					{
						G->vr_rpk_bad[16] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 18.0f)
					{
						G->vr_rpk_bad[17] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 22.0f)
				{
					if (indexs___ < 19.0f)
					{
						G->vr_rpk_bad[18] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 20.0f)
					{
						G->vr_rpk_bad[19] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 21.0f)
					{
						G->vr_rpk_bad[20] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 22.0f)
				{
					G->vr_rpk_bad[21] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 23.0f)
				{
					G->vr_rpk_bad[22] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 24.0f)
				{
					G->vr_rpk_bad[23] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 37.0f)
			{
				if (indexs___ < 31.0f)
				{
					if (indexs___ < 28.0f)
					{
						if (indexs___ < 25.0f)
						{
							G->vr_rpk_bad[24] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 26.0f)
						{
							G->vr_rpk_bad[25] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 27.0f)
						{
							G->vr_rpk_bad[26] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 28.0f)
					{
						G->vr_rpk_bad[27] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 29.0f)
					{
						G->vr_rpk_bad[28] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 30.0f)
					{
						G->vr_rpk_bad[29] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 34.0f)
				{
					if (indexs___ < 31.0f)
					{
						G->vr_rpk_bad[30] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 32.0f)
					{
						G->vr_rpk_bad[31] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 33.0f)
					{
						G->vr_rpk_bad[32] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 34.0f)
				{
					G->vr_rpk_bad[33] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 35.0f)
				{
					G->vr_rpk_bad[34] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 36.0f)
				{
					G->vr_rpk_bad[35] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 43.0f)
			{
				if (indexs___ < 40.0f)
				{
					if (indexs___ < 37.0f)
					{
						G->vr_rpk_bad[36] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 38.0f)
					{
						G->vr_rpk_bad[37] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 39.0f)
					{
						G->vr_rpk_bad[38] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 40.0f)
				{
					G->vr_rpk_bad[39] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 41.0f)
				{
					G->vr_rpk_bad[40] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 42.0f)
				{
					G->vr_rpk_bad[41] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 46.0f)
			{
				if (indexs___ < 43.0f)
				{
					G->vr_rpk_bad[42] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 44.0f)
				{
					G->vr_rpk_bad[43] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 45.0f)
				{
					G->vr_rpk_bad[44] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 46.0f)
			{
				G->vr_rpk_bad[45] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 47.0f)
			{
				G->vr_rpk_bad[46] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 48.0f)
			{
				G->vr_rpk_bad[47] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 49.0f)
			{
				G->vr_rpk_bad[48] = value___;
				QCPP_LEAVE ();
				return;
			}
		}
	}
	bi::error (qstr::bounds_check_failed_nl);
	QCPP_LEAVE ();
	return;
}


// vr_run_pickups.qc:107
void VR_RPK_Add (Str c, float sf, float cat, float tier, float wid, float aid, float ad)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RPK_Add);
	// if(vr_rpk_nrows >= RPK_ROWS_MAX) { ASSERT(FALSE); return; }
	if (G->vr_rpk_nrows >= 48.0f)
	{
		bi::bprint (qstr::assertion_failure_nl_vr_rpk_add);
		return;
	}
	// vr_rpk_rcls[vr_rpk_nrows] = c;
	qc::ArraySet_vr_rpk_rcls (G->vr_rpk_nrows, c.id ());
	// vr_rpk_rsf[vr_rpk_nrows] = sf;
	qc::ArraySet_vr_rpk_rsf (G->vr_rpk_nrows, sf);
	// vr_rpk_rcat[vr_rpk_nrows] = cat;
	qc::ArraySet_vr_rpk_rcat (G->vr_rpk_nrows, cat);
	// vr_rpk_rtier[vr_rpk_nrows] = tier;
	qc::ArraySet_vr_rpk_rtier (G->vr_rpk_nrows, tier);
	// vr_rpk_rwid[vr_rpk_nrows] = wid;
	qc::ArraySet_vr_rpk_rwid (G->vr_rpk_nrows, wid);
	// vr_rpk_raid[vr_rpk_nrows] = aid;
	qc::ArraySet_vr_rpk_raid (G->vr_rpk_nrows, aid);
	// vr_rpk_rad[vr_rpk_nrows] = ad;
	qc::ArraySet_vr_rpk_rad (G->vr_rpk_nrows, ad);
	// vr_rpk_nrows++;
	G->vr_rpk_nrows = G->vr_rpk_nrows + 1.0f;
	// };
}

// vr_run_pickups.qc:120
float VR_RPK_WeaponTier (float wid)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RPK_WeaponTier);
	// float(float wid) VR_RPK_WeaponTier = { return weaponvalue(VR_WEAPONS[wid].model, "pickup_tier"); };
	return bi::weaponvalue (Str (QI ((qc::ArrayGet_VR_WEAPONS ((wid * 13.0f) + 4.0f), F (OFS_RETURN)))), qstr::pickup_tier);
}

// vr_run_pickups.qc:123
void VR_RPK_Build ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RPK_Build);
	float t1 = F (77504); // (read before written on a path: the VM's slot)
	float i, t, wid, uw, t0, t2, t3;
	// vr_rpk_nrows = 0;
	G->vr_rpk_nrows = 0.0f;
	// for(i = 0; i < RPK_BEFORE_WEAPONS; i++)
	i = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(i < 20.0f))
			break;
		// VR_RPK_Add(VR_RPK_ITEMS[i].cls, VR_RPK_ITEMS[i].sf, VR_RPK_ITEMS[i].cat, VR_RPK_ITEMS[i].tier, 0,
		qc::ArrayGet_VR_RPK_ITEMS (i * 5.0f);
		F (OFS_PARM0) = (i * 5.0f) + 1.0f;
		t0 = F (OFS_RETURN);
		QCPP_CALL (203603, 1, qct::ArrayGet_VR_RPK_ITEMS);
		F (OFS_PARM0) = (i * 5.0f) + 2.0f;
		t1 = F (OFS_RETURN);
		QCPP_CALL (203607, 1, qct::ArrayGet_VR_RPK_ITEMS);
		F (OFS_PARM0) = (i * 5.0f) + 3.0f;
		t2 = F (OFS_RETURN);
		QCPP_CALL (203611, 1, qct::ArrayGet_VR_RPK_ITEMS);
		// VR_RPK_ITEMS[i].aid, FALSE);
		F (OFS_PARM0) = (i * 5.0f) + 4.0f;
		t3 = F (OFS_RETURN);
		QCPP_CALL (203615, 1, qct::ArrayGet_VR_RPK_ITEMS);
		qc::VR_RPK_Add (Str (QI (t0)), t1, t2, t3, 0.0f, F (OFS_RETURN), G->cVR_OffHand);
		// }
		i = i + 1.0f;
	}
	// for(float t = 0; t <= 3; t++)
	t = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(t <= 3.0f))
			break;
		// for(float wid = WID_FIST; wid <= WID_LAST; wid++)
		wid = 0.0f;
		for (;;)
		{
			frame.loop ();
			if (!(wid <= 31.0f))
				break;
			// if(VR_WEAPONS[wid].classname != "" && VR_RPK_WeaponTier(wid) == t)
			t0 = QCPP_SNE ((qc::ArrayGet_VR_WEAPONS (wid * 13.0f), I (OFS_RETURN)), qstr::empty);
			if (QI (t0))
			{
				t1 = qc::VR_RPK_WeaponTier (wid) == t;
			}
			if (t0 && t1)
			{
				// VR_RPK_Add(VR_WEAPONS[wid].classname, 0, RPK_WEAPON, t, wid, WeaponIdToAmmoId(wid, 0), FALSE);
				qc::ArrayGet_VR_WEAPONS (wid * 13.0f);
				t0 = F (OFS_RETURN);
				F (OFS_RETURN) = qc::WeaponIdToAmmoId (wid, 0.0f);
				qc::VR_RPK_Add (Str (QI (t0)), 0.0f, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, t, wid, F (OFS_RETURN), G->cVR_OffHand);
			}
			// }
			wid = wid + 1.0f;
		}
		// for(i = 0; i < RPK_AD_UPGRADES; i++)
		i = 0.0f;
		for (;;)
		{
			frame.loop ();
			if (!(i < 3.0f))
				break;
			// if(weaponvalue(AD_UpgradeVRModel(i), "pickup_tier") == t)
			t0 = bi::weaponvalue (Str (QI (qc::AD_UpgradeVRModel (i).bits ())), qstr::pickup_tier) == t;
			if (QI (t0))
			{
				// float uw = AD_UpgradeWid(i);
				uw = qc::AD_UpgradeWid (i);
				// VR_RPK_Add(AD_UpgradeMapClass(i), 0, RPK_WEAPON, t, uw, WeaponIdToAmmoId(uw, 0), TRUE);
				I (OFS_RETURN) = qc::AD_UpgradeMapClass (i).id ();
				t0 = F (OFS_RETURN);
				F (OFS_RETURN) = qc::WeaponIdToAmmoId (uw, 0.0f);
				qc::VR_RPK_Add (Str (QI (t0)), 0.0f, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, t, uw, F (OFS_RETURN), G->TRUE_);
			}
			// }
			i = i + 1.0f;
		}
		// }
		t = t + 1.0f;
	}
	// for(i = RPK_BEFORE_WEAPONS; i < VR_RPK_ITEMS_N; i++)
	i = 20.0f;
	for (;;)
	{
		frame.loop ();
		if (!(i < 28.0f))
			break;
		// VR_RPK_Add(VR_RPK_ITEMS[i].cls, VR_RPK_ITEMS[i].sf, VR_RPK_ITEMS[i].cat, VR_RPK_ITEMS[i].tier, 0,
		qc::ArrayGet_VR_RPK_ITEMS (i * 5.0f);
		F (OFS_PARM0) = (i * 5.0f) + 1.0f;
		t0 = F (OFS_RETURN);
		QCPP_CALL (203696, 1, qct::ArrayGet_VR_RPK_ITEMS);
		F (OFS_PARM0) = (i * 5.0f) + 2.0f;
		t1 = F (OFS_RETURN);
		QCPP_CALL (203700, 1, qct::ArrayGet_VR_RPK_ITEMS);
		F (OFS_PARM0) = (i * 5.0f) + 3.0f;
		t2 = F (OFS_RETURN);
		QCPP_CALL (203704, 1, qct::ArrayGet_VR_RPK_ITEMS);
		// VR_RPK_ITEMS[i].aid, FALSE);
		F (OFS_PARM0) = (i * 5.0f) + 4.0f;
		t3 = F (OFS_RETURN);
		QCPP_CALL (203708, 1, qct::ArrayGet_VR_RPK_ITEMS);
		qc::VR_RPK_Add (Str (QI (t0)), t1, t2, t3, 0.0f, F (OFS_RETURN), G->cVR_OffHand);
		// }
		i = i + 1.0f;
	}
	// };
}

// vr_run_pickups.qc:157
void VR_RPK_Load (float r)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RPK_Load);
	// if(!vr_rpk_nrows) VR_RPK_Build();
	if (!QI (G->vr_rpk_nrows))
	{
		qc::VR_RPK_Build ();
	}
	// vr_rpk_cls = vr_rpk_rcls[r];
	G->vr_rpk_cls = game::Str ((qc::ArrayGet_vr_rpk_rcls (r), I (OFS_RETURN)));
	// vr_rpk_sf = vr_rpk_rsf[r];
	G->vr_rpk_sf = (qc::ArrayGet_vr_rpk_rsf (r), F (OFS_RETURN));
	// vr_rpk_cat = vr_rpk_rcat[r];
	G->vr_rpk_cat = (qc::ArrayGet_vr_rpk_rcat (r), F (OFS_RETURN));
	// vr_rpk_tier = vr_rpk_rtier[r];
	G->vr_rpk_tier = (qc::ArrayGet_vr_rpk_rtier (r), F (OFS_RETURN));
	// vr_rpk_wid = vr_rpk_rwid[r];
	G->vr_rpk_wid = (qc::ArrayGet_vr_rpk_rwid (r), F (OFS_RETURN));
	// vr_rpk_aid = vr_rpk_raid[r];
	G->vr_rpk_aid = (qc::ArrayGet_vr_rpk_raid (r), F (OFS_RETURN));
	// vr_rpk_ad = vr_rpk_rad[r];
	G->vr_rpk_ad = (qc::ArrayGet_vr_rpk_rad (r), F (OFS_RETURN));
	// };
}

// vr_run_pickups.qc:170
void VR_RPK_Spawn (float r)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RPK_Spawn);
	// VR_RPK_Load(r);
	qc::VR_RPK_Load (r);
	// callspawn(vr_rpk_cls);
	bi::callspawn (G->vr_rpk_cls);
	// };
}

// vr_run_pickups.qc:177
float VR_RPK_RowOf (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RPK_RowOf);
	float t1 = F (81444); // (read before written on a path: the VM's slot)
	float vari, ternary, ternary_77503, r, t0;
	int c;
	// if(!vr_rpk_nrows) VR_RPK_Build();
	if (!QI (G->vr_rpk_nrows))
	{
		qc::VR_RPK_Build ();
	}
	// string c = e.classname;
	c = E (e)->classname.id ();
	// if(c == "item_armorinv") c = "item_armorInv"; // (both spellings spawn it)
	if (QCPP_SEQ (c, qstr::item_armorinv))
	{
		c = qstr::item_armorinv_2.id ();
	}
	// float vari = 0;
	vari = 0.0f;
	// if(c == "item_health") vari = (e.spawnflags & H_ROTTEN) ? H_ROTTEN : ((e.spawnflags & H_MEGA) ? H_MEGA : 0);
	if (QCPP_SEQ (c, qstr::item_health))
	{
		if ((float)((int)E (e)->spawnflags & (int)G->TRUE_) != 0.0f)
		{
			ternary = G->TRUE_;
		}
		else
		{
			if ((float)((int)E (e)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
			{
				ternary_77503 = G->VR_ATT_DAGGER_;
			}
			else
			{
				ternary_77503 = 0.0f;
			}
			ternary = ternary_77503;
		}
		vari = ternary;
		// else vari = e.spawnflags & WEAPON_BIG2;
	}
	else
	{
		vari = (float)((int)E (e)->spawnflags & (int)G->TRUE_);
		// for(float r = 0; r < vr_rpk_nrows; r++)
	}
	r = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(r < G->vr_rpk_nrows))
			break;
		// VR_RPK_Load(r);
		qc::VR_RPK_Load (r);
		// if(vr_rpk_cls == c && (vr_rpk_cat == RPK_WEAPON || vr_rpk_cat == RPK_ARMOUR || vr_rpk_cat == RPK_POWER ||
		t0 = QCPP_SEQ (G->vr_rpk_cls, c);
		if (QI (t0))
		{
			t1 = (G->vr_rpk_cat == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) ||
			     (G->vr_rpk_cat == G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
			t1 = t1 || (G->vr_rpk_cat == G->AID_LAVA_NAILS_);
			// vr_rpk_sf == vari))
			t1 = t1 || (G->vr_rpk_sf == vari);
		}
		if (t0 && t1)
		{
			// return r;
			return r;
		}
		// }
		r = r + 1.0f;
	}
	// return -1;
	return -1.0f;
}

// vr_run_pickups.qc:199
float VR_RPK_Unclassified ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RPK_Unclassified);
	float t1 = F (81444); // (read before written on a path: the VM's slot)
	float n, wid, i, t0;
	// float n = 0;
	n = 0.0f;
	// for(float wid = WID_FIST; wid <= WID_LAST; wid++)
	wid = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(wid <= 31.0f))
			break;
		// if(VR_WEAPONS[wid].classname == "" || VR_RPK_WeaponTier(wid) != -2) continue;
		t0 = QCPP_SEQ ((qc::ArrayGet_VR_WEAPONS (wid * 13.0f), I (OFS_RETURN)), qstr::empty);
		if (!QI (t0))
		{
			t1 = qc::VR_RPK_WeaponTier (wid) != -2.0f;
		}
		if (t0 || t1)
		{
			// n++;
		}
		else
		{
			n = n + 1.0f;
			// "slot (%s)\n", VR_WEAPONS[wid].classname, wid, VR_WEAPONS[wid].model));
			qc::ArrayGet_VR_WEAPONS (wid * 13.0f);
			F (OFS_PARM0) = (wid * 13.0f) + 4.0f;
			t0 = F (OFS_RETURN);
			QCPP_CALL (203816, 1, qct::ArrayGet_VR_WEAPONS);
			bi::dprint (bi::sprintf (qstr::randomized_pickups_s_weapon_g_is, t0, wid, F (OFS_RETURN)));
			// }
		}
		wid = wid + 1.0f;
	}
	// for(float i = 0; i < RPK_AD_UPGRADES; i++)
	i = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(i < 3.0f))
			break;
		// if(weaponvalue(AD_UpgradeVRModel(i), "pickup_tier") != -2) continue;
		t0 = bi::weaponvalue (Str (QI (qc::AD_UpgradeVRModel (i).bits ())), qstr::pickup_tier) != -2.0f;
		if (QI (t0))
		{
			// n++;
		}
		else
		{
			n = n + 1.0f;
			// AD_UpgradeMapClass(i), AD_UpgradeVRModel(i)));
			I (OFS_RETURN) = qc::AD_UpgradeMapClass (i).id ();
			t0 = F (OFS_RETURN);
			I (OFS_RETURN) = qc::AD_UpgradeVRModel (i).id ();
			bi::dprint (bi::sprintf (qstr::randomized_pickups_s_is_not_classified, t0, F (OFS_RETURN)));
			// }
		}
		i = i + 1.0f;
	}
	// return n;
	return n;
}

// vr_run_pickups.qc:219
float VR_RPK_AmmoBit (float aid)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RPK_AmmoBit);
	float ternary, t0;
	// return (aid >= AID_SHELLS && aid <= AID_CELLS) ? VRUTIL_POWER_OF_TWO((aid - 1)) : 0;
	if ((aid >= G->TRUE_) && (aid <= G->QVR_HS_RIGHT_SHOULDER_HOLSTER_))
	{
		t0 = qbi::floor (bi::pow (2.0f, aid - 1.0f));
		ternary = t0;
		return ternary;
	}
	ternary = 0.0f;
	return ternary;
}

// vr_run_pickups.qc:225
float VR_RPK_HeldMask (float items)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RPK_HeldMask);
	float m;
	// float m = VR_RPK_AmmoBit(AID_SHELLS);
	m = qc::VR_RPK_AmmoBit (G->TRUE_);
	// if(items & (IT_NAILGUN | IT_SUPER_NAILGUN)) m = m | VR_RPK_AmmoBit(AID_NAILS);
	if ((float)((int)items & (int)12.0f) != 0.0f)
	{
		m = (float)((int)m | (int)qc::VR_RPK_AmmoBit (G->VR_ATT_DAGGER_));
	}
	// if(items & (IT_GRENADE_LAUNCHER | IT_ROCKET_LAUNCHER)) m = m | VR_RPK_AmmoBit(AID_ROCKETS);
	if ((float)((int)items & (int)48.0f) != 0.0f)
	{
		m = (float)((int)m | (int)qc::VR_RPK_AmmoBit (G->QVR_HS_LEFT_SHOULDER_HOLSTER_));
	}
	// if(items & (IT_LIGHTNING | IT_LASER_CANNON)) m = m | VR_RPK_AmmoBit(AID_CELLS);
	if ((float)((int)items & (int)8388672.0f) != 0.0f)
	{
		m = (float)((int)m | (int)qc::VR_RPK_AmmoBit (G->QVR_HS_RIGHT_SHOULDER_HOLSTER_));
	}
	// return m;
	return m;
}

// vr_run_pickups.qc:235
float VR_RPK_Protected (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RPK_Protected);
	int t1 = I (81444); // (read before written on a path: the VM's slot)
	int t0;
	// if(e.targetname != "" || e.target != "" || e.killtarget != "") return TRUE;
	t0 = QI (QCPP_SNE (E (e)->targetname, qstr::empty));
	if (!t0)
	{
		t1 = QI (QCPP_SNE (E (e)->target, qstr::empty));
	}
	t0 = QI (QF (t0) || QF (t1));
	if (!t0)
	{
		t1 = QI (QCPP_SNE (E (e)->killtarget, qstr::empty));
	}
	if (QF (t0) || QF (t1))
	{
		return G->TRUE_;
	}
	// if(e.spawnflags & (HONEY_SPAWNFLAG_ITEM_SECRET | SPAWNFLAG_TRIGGER_SPAWN)) return TRUE;
	if ((float)((int)E (e)->spawnflags & (int)(float)((int)G->VR_HANDGUARD_MAIN_ | (int)G->QVR_VRBITS0_HANDSTRACKED_)) != 0.0f)
	{
		return G->TRUE_;
	}
	// if(MG3_Campaign() && (e.spawnflags & MG3_ITEM_SPAWNED)) return TRUE;
	t0 = QI (qc::MG3_Campaign ());
	t1 = QI (QF (t0) != 0.0f);
	if (t1)
	{
		t1 = QI ((float)((int)E (e)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_));
	}
	if (QF (t0) && QF (t1))
	{
		return G->TRUE_;
	}
	// return FALSE;
	return 0.0f;
}

// vr_run_pickups.qc:244
void VR_RunPickups_ItemSpawned (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RunPickups_ItemSpawned);
	float r, ternary, t0;
	// if(vr_rpk_busy || vr_spawn_live) return;
	if (G->vr_rpk_busy || G->vr_spawn_live)
	{
		return;
	}
	// float r = VR_RPK_RowOf(self);
	r = qc::VR_RPK_RowOf (self);
	// if(r < 0) return;
	if (r < 0.0f)
	{
		return;
	}
	// VR_RPK_Load(r);
	qc::VR_RPK_Load (r);
	// if(vr_rpk_cat == RPK_WEAPON) self.vr_rpk_wa = VR_RPK_AmmoBit(vr_rpk_aid);
	if (G->vr_rpk_cat == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
	{
		self.set (&qfields::vr_rpk_wa, qc::VR_RPK_AmmoBit (G->vr_rpk_aid));
	}
	// if(!cvar_hget(cvarh_vr_run_pickups) || deathmatch) return;
	t0 = !qbi::cvar_hget (G->cvarh_vr_run_pickups);
	if (t0 || G->deathmatch)
	{
		return;
	}
	// self.vr_rpk_row = VR_RPK_Protected(self) ? -(r + 1) : r + 1;
	t0 = qc::VR_RPK_Protected (self) != 0.0f;
	if (QI (t0))
	{
		ternary = 0.0f - (r + 1.0f);
	}
	else
	{
		ternary = r + 1.0f;
	}
	self.set (&qfields::vr_rpk_row, ternary);
	// };
}

// vr_run_pickups.qc:256
float VR_RPK_Roll (Ent e, float salt)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RPK_Roll);
	float x, t0;
	// float x = e.origin_x * 0.1213 + e.origin_y * 0.3377 + e.origin_z * 0.7741 + vr_rpk_seed * 0.0917 + salt * 1.618 +
	t0 = (E (e)->origin.x * 0.121299997f) + (E (e)->origin.y * 0.337700009f);
	t0 = t0 + (E (e)->origin.z * 0.774100006f);
	t0 = t0 + (G->vr_rpk_seed * 0.0917000026f);
	t0 = t0 + (salt * 1.61800003f);
	// e.vr_rpk_row * 0.271;
	x = t0 + (E (e)->vr_rpk_row * 0.270999998f);
	// x = sin(x) * 43758.5453;
	x = qbi::sin (x) * 43758.5469f;
	// return x - floor(x);
	t0 = x - qbi::floor (x);
	return t0;
}

// vr_run_pickups.qc:266
float VR_RPK_Allowed (float r, float r0)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RPK_Allowed);
	float gun0;
	bool t0;
	// if(vr_rpk_bad[r]) return FALSE;
	t0 = (qc::ArrayGet_vr_rpk_bad (r), F (OFS_RETURN)) != 0.0f;
	if (t0)
	{
		return 0.0f;
	}
	// VR_RPK_Load(r0);
	qc::VR_RPK_Load (r0);
	// float gun0 = (vr_rpk_cat == RPK_WEAPON) && VR_RunMeleeOnly_Refuses(vr_rpk_wid);
	gun0 = G->vr_rpk_cat == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_ && qc::VR_RunMeleeOnly_Refuses (G->vr_rpk_wid);
	// VR_RPK_Load(r);
	qc::VR_RPK_Load (r);
	// if(vr_rpk_ad && !VR_AD_FeatureScope(1)) return FALSE;
	t0 = G->vr_rpk_ad != 0.0f;
	if (t0)
	{
		t0 = !qc::VR_AD_FeatureScope (1.0f);
	}
	if (G->vr_rpk_ad && t0)
	{
		return 0.0f;
	}
	// if(vr_rpk_cat == RPK_WEAPON && !gun0 && VR_RunMeleeOnly_Refuses(vr_rpk_wid)) return FALSE;
	if (((G->vr_rpk_cat == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) && (!gun0)) && qc::VR_RunMeleeOnly_Refuses (G->vr_rpk_wid))
	{
		return 0.0f;
	}
	// return TRUE;
	return G->TRUE_;
}

// vr_run_pickups.qc:281
void VR_RPK_Candidates (Ent e, float r0, float mode, float mask, float salt)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RPK_Candidates);
	float t1 = F (81444); // (read before written on a path: the VM's slot)
	float cat, tier, r, t0;
	// vr_rpk_ncand = 0;
	G->vr_rpk_ncand = 0.0f;
	// VR_RPK_Load(r0);
	qc::VR_RPK_Load (r0);
	// float cat = vr_rpk_cat;
	cat = G->vr_rpk_cat;
	// float tier = vr_rpk_tier;
	tier = G->vr_rpk_tier;
	// if(mode >= 2)
	if (mode >= 2.0f)
	{
		// cat = 1 + floor(VR_RPK_Roll(e, salt + 7) * 5); // (Anything Goes: a kind first, then any of it)
		cat = 1.0f + qbi::floor (qc::VR_RPK_Roll (e, salt + 7.0f) * 5.0f);
		// if(cat > RPK_POWER) cat = RPK_POWER;
		if (cat > G->AID_LAVA_NAILS_)
		{
			cat = G->AID_LAVA_NAILS_;
		}
		// for(float r = 0; r < vr_rpk_nrows; r++)
	}
	r = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(r < G->vr_rpk_nrows))
			break;
		// if(r != r0 && !VR_RPK_Allowed(r, r0)) continue;
		t0 = r != r0;
		if (QI (t0))
		{
			t1 = !qc::VR_RPK_Allowed (r, r0);
		}
		if (t0 && t1)
		{
			// VR_RPK_Load(r);
		}
		else
		{
			qc::VR_RPK_Load (r);
			// if(vr_rpk_cat != cat) continue;
			if (G->vr_rpk_cat != cat)
			{
				// if(mode < 2)
			}
			else
			{
				if (mode < 2.0f)
				{
					// if(vr_rpk_cat == RPK_ARMOUR) { if(fabs(vr_rpk_tier - tier) > 1) continue; }
					if (G->vr_rpk_cat == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
					{
						t0 = qbi::fabs (G->vr_rpk_tier - tier) > 1.0f;
						if (!QI (t0))
							goto s204053;
						goto s204068;
					}
					// else if(vr_rpk_tier != tier) continue;
					if (G->vr_rpk_tier != tier)
					{
						goto s204068;
					}
					// if(vr_rpk_cat == RPK_AMMO && r != r0 && !(mask & VR_RPK_AmmoBit(vr_rpk_aid))) continue;
				s204053:
					t1 = r != r0;
					t0 = (G->vr_rpk_cat == G->TRUE_) && t1;
					if (QI (t0))
					{
						t1 = (float)((int)mask & (int)qc::VR_RPK_AmmoBit (G->vr_rpk_aid));
						t1 = !t1;
					}
					if (t0 && t1)
					{
						goto s204068;
					}
					// vr_rpk_cand[vr_rpk_ncand] = r;
				}
				qc::ArraySet_vr_rpk_cand (G->vr_rpk_ncand, r);
				// vr_rpk_ncand++;
				G->vr_rpk_ncand = G->vr_rpk_ncand + 1.0f;
				// }
			}
		}
	s204068:
		r = r + 1.0f;
	}
	// };
}

// vr_run_pickups.qc:310
float VR_RPK_Corner (float r)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RPK_Corner);
	// VR_RPK_Load(r);
	qc::VR_RPK_Load (r);
	// return vr_rpk_cat == RPK_AMMO || vr_rpk_cat == RPK_HEALTH;
	return (G->vr_rpk_cat == G->TRUE_) || (G->vr_rpk_cat == G->VR_ATT_DAGGER_);
}

// vr_run_pickups.qc:319
Ent VR_RPK_Make (Ent e, float r0, float r)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RPK_Make);
	float corner0, corner, fits, t0;
	int n, oldself;
	glm::vec3 at, o;
	// vector at = e.origin;
	at = E (e)->origin;
	// float corner0 = VR_RPK_Corner(r0);
	corner0 = qc::VR_RPK_Corner (r0);
	// float corner = VR_RPK_Corner(r);
	corner = qc::VR_RPK_Corner (r);
	// if(corner0 && !corner) at = at + '16 16 0';
	if (corner0 && (!corner))
	{
		at = at + glm::vec3 (16.0f, 16.0f, 0.0f);
		// else if(corner && !corner0) at = at - '16 16 0';
	}
	else if (corner && (!corner0))
	{
		at = at - glm::vec3 (16.0f, 16.0f, 0.0f);
	}
	// VR_RPK_Load(r);
	qc::VR_RPK_Load (r);
	// entity n = spawn();
	n = bi::spawn ().ofs ();
	// n.classname = vr_rpk_cls;
	Ent (n).set (&qfields::classname, G->vr_rpk_cls);
	// n.spawnflags = (e.spawnflags - (e.spawnflags & 3)) | vr_rpk_sf; // (its vari's bits; the rest as the map's)
	t0 = (float)((int)(E (e)->spawnflags - (float)((int)E (e)->spawnflags & (int)3.0f)) | (int)G->vr_rpk_sf);
	Ent (n).set (&qfields::spawnflags, t0);
	// n.angles = e.angles;
	Ent (n).set (&qfields::angles, E (e)->angles);
	// setorigin(n, at);
	bi::setorigin (Ent (n), at);
	// entity oldself = self;
	oldself = G->self.ofs ();
	// self = n;
	G->self = Ent (n);
	// vr_rpk_busy = TRUE;
	G->vr_rpk_busy = G->TRUE_;
	// vr_rpk_misfit = FALSE;
	G->vr_rpk_misfit = G->cVR_OffHand;
	// VR_RPK_Spawn(r);
	qc::VR_RPK_Spawn (r);
	// vr_rpk_busy = FALSE;
	G->vr_rpk_busy = G->cVR_OffHand;
	// if(n.nextthink == -1)
	if (E (n)->nextthink == -1.0f)
	{
		// self = oldself;
		G->self = Ent (oldself);
		// return world; // (removed: its game's data missing, or not in this campaign)
		return G->world;
	}
	// if(n.think != PlaceItem)
	if (E (n)->think != G->PlaceItem)
	{
		// self = oldself;
		G->self = Ent (oldself);
		// remove(n);
		bi::remove (Ent (n));
		// return world;
		return G->world;
	}
	// vector o = n.origin;
	o = E (n)->origin;
	// setorigin(n, o + '0 0 6');
	bi::setorigin (Ent (n), o + glm::vec3 (0.0f, 0.0f, 6.0f));
	// float fits = droptofloor();
	fits = bi::droptofloor ();
	// setorigin(n, o);
	bi::setorigin (Ent (n), o);
	// self = oldself;
	G->self = Ent (oldself);
	// if(!fits)
	if (!QI (fits))
	{
		// vr_rpk_misfit = TRUE;
		G->vr_rpk_misfit = G->TRUE_;
		// remove(n);
		bi::remove (Ent (n));
		// return world;
		return G->world;
	}
	// return n;
	return Ent (n);
}

// vr_run_pickups.qc:366
float VR_RPK_NearMask (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RPK_NearMask);
	float m;
	int w;
	// float m = 0;
	m = 0.0f;
	// for(entity w = vr_rpk_weapons; w; w = w.vr_rpk_wnext)
	w = G->vr_rpk_weapons.ofs ();
	for (;;)
	{
		frame.loop ();
		if (!w)
			break;
		// if(vlen(w.origin - e.origin) <= RPK_NEAR) m = m | w.vr_rpk_wa;
		if (qbi::vlen (E (w)->origin - E (e)->origin) <= G->RPK_NEAR_)
		{
			m = (float)((int)m | (int)E (w)->vr_rpk_wa);
		}
		// }
		w = E (w)->vr_rpk_wnext.ofs ();
	}
	// return m;
	return m;
}

// vr_run_pickups.qc:376
void VR_RPK_One (Ent e, float mode)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RPK_One);
	float r0, mask, tries, pick, t0;
	int n;
	// float r0 = e.vr_rpk_row - 1;
	r0 = E (e)->vr_rpk_row - 1.0f;
	// vr_rpk_seen++;
	G->vr_rpk_seen = G->vr_rpk_seen + 1.0f;
	// VR_RPK_Load(r0);
	qc::VR_RPK_Load (r0);
	// float mask = e.vr_rpk_mask;
	mask = E (e)->vr_rpk_mask;
	// for(float tries = 0; tries < 4; tries++)
	tries = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(tries < 4.0f))
			break;
		// VR_RPK_Candidates(e, r0, mode, mask, tries * 3);
		qc::VR_RPK_Candidates (e, r0, mode, mask, tries * 3.0f);
		// if(!vr_rpk_ncand) return;
		if (!QI (G->vr_rpk_ncand))
		{
			return;
		}
		// float pick = vr_rpk_cand[min(vr_rpk_ncand - 1, floor(VR_RPK_Roll(e, tries * 3 + 1) * vr_rpk_ncand))];
		t0 = G->vr_rpk_ncand - 1.0f;
		F (OFS_RETURN) = qc::VR_RPK_Roll (e, (tries * 3.0f) + 1.0f);
		F (OFS_RETURN) = qbi::floor (F (OFS_RETURN) * G->vr_rpk_ncand);
		pick = (qc::ArrayGet_vr_rpk_cand (qbi::min_ (t0, F (OFS_RETURN))), F (OFS_RETURN));
		// if(pick == r0) return;
		if (pick == r0)
		{
			return;
		}
		// entity n = VR_RPK_Make(e, r0, pick);
		n = qc::VR_RPK_Make (e, r0, pick).ofs ();
		// if(n)
		if (n)
		{
			// n.vr_rpk_from = r0 + 1;
			Ent (n).set (&qfields::vr_rpk_from, r0 + 1.0f);
			// n.vr_rpk_mask = mask;
			Ent (n).set (&qfields::vr_rpk_mask, mask);
			// remove(e);
			bi::remove (e);
			// vr_rpk_swapped++;
			G->vr_rpk_swapped = G->vr_rpk_swapped + 1.0f;
			// return;
			return;
		}
		// if(!vr_rpk_misfit) vr_rpk_bad[pick] = TRUE;
		if (!QI (G->vr_rpk_misfit))
		{
			qc::ArraySet_vr_rpk_bad (pick, G->TRUE_);
		}
		// }
		tries = tries + 1.0f;
	}
	// };
}

// vr_run_pickups.qc:402
void VR_RunPickups_MapSpawned (float held)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RunPickups_MapSpawned);
	float t1 = F (81444); // (read before written on a path: the VM's slot)
	float mode, r, t0;
	int e, next, ternary;
	// vr_rpk_seen = 0;
	G->vr_rpk_seen = 0.0f;
	// vr_rpk_swapped = 0;
	G->vr_rpk_swapped = 0.0f;
	// float mode = cvar_hget(cvarh_vr_run_pickups);
	mode = qbi::cvar_hget (G->cvarh_vr_run_pickups);
	// if(!mode || deathmatch || substring(mapname, 0, 2) == "vr") return; // (Quake VR's own maps are no run's)
	t0 = (!mode) || G->deathmatch;
	if (!QI (t0))
	{
		t1 = QCPP_SEQ (bi::substring (G->mapname, 0.0f, 2.0f).id (), qstr::vr);
	}
	if (t0 || t1)
	{
		return;
	}
	// vr_rpk_seed = cvar_hget(cvarh_vr_run_seed);
	G->vr_rpk_seed = qbi::cvar_hget (G->cvarh_vr_run_seed);
	// if(!vr_rpk_seed) vr_rpk_seed = 1 + floor(random() * 65535);
	if (!QI (G->vr_rpk_seed))
	{
		G->vr_rpk_seed = 1.0f + qbi::floor (qbi::random () * 65535.0f);
	}
	// for(float r = 0; r < vr_rpk_nrows; r++) vr_rpk_bad[r] = FALSE;
	r = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(r < G->vr_rpk_nrows))
			break;
		qc::ArraySet_vr_rpk_bad (r, 0.0f);
		r = r + 1.0f;
	}
	// vr_rpk_heldmask = VR_RPK_HeldMask(held);
	G->vr_rpk_heldmask = qc::VR_RPK_HeldMask (held);
	// vr_rpk_weapons = world;
	G->vr_rpk_weapons = G->world;
	// vr_rpk_kept = 0;
	G->vr_rpk_kept = 0.0f;
	// for(e = nextent(world); e; e = nextent(e))
	e = bi::nextent (G->world).ofs ();
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		// if(e.vr_rpk_wa)
		if (E (e)->vr_rpk_wa != 0.0f)
		{
			// e.vr_rpk_wnext = vr_rpk_weapons;
			Ent (e).set (&qfields::vr_rpk_wnext, G->vr_rpk_weapons);
			// vr_rpk_weapons = e;
			G->vr_rpk_weapons = Ent (e);
		}
		// if(e.vr_rpk_row < 0) vr_rpk_kept++;
		if (E (e)->vr_rpk_row < 0.0f)
		{
			G->vr_rpk_kept = G->vr_rpk_kept + 1.0f;
		}
		// }
		e = bi::nextent (Ent (e)).ofs ();
	}
	// for(e = nextent(world); e; e = nextent(e))
	e = bi::nextent (G->world).ofs ();
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		// if(e.vr_rpk_row > 0 && e.vr_rpk_row <= RPK_AMMO_ROWS) e.vr_rpk_mask = vr_rpk_heldmask | VR_RPK_NearMask(e);
		t0 = E (e)->vr_rpk_row > 0.0f;
		if (QI (t0))
		{
			t1 = E (e)->vr_rpk_row <= 14.0f;
		}
		if (t0 && t1)
		{
			F (OFS_RETURN) = qc::VR_RPK_NearMask (Ent (e));
			t1 = QF (QCPP_ADDRESS (e, fld::vr_rpk_mask, 204290));
			QCPP_STOREP (QI (t1), QI ((float)((int)G->vr_rpk_heldmask | (int)F (OFS_RETURN))));
		}
		// }
		e = bi::nextent (Ent (e)).ofs ();
	}
	// e = nextent(world);
	e = bi::nextent (G->world).ofs ();
	// while(e)
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		// entity next = nextent(e);
		next = bi::nextent (Ent (e)).ofs ();
		// if(e.vr_rpk_row > 0)
		if (E (e)->vr_rpk_row > 0.0f)
		{
			// VR_RPK_One(e, mode);
			qc::VR_RPK_One (Ent (e), mode);
		}
		// e = next;
		e = next;
	}
	// }
	// mode >= 2 ? "anything goes" : "balanced", vr_rpk_swapped, vr_rpk_seen, vr_rpk_kept, vr_rpk_seed));
	if (mode >= 2.0f)
	{
		ternary = qstr::anything_goes.id ();
	}
	else
	{
		ternary = qstr::balanced.id ();
	}
	bi::dprint (
	    bi::sprintf (qstr::randomized_pickups_s_g_of_g, ternary, G->vr_rpk_swapped, G->vr_rpk_seen, G->vr_rpk_kept, G->vr_rpk_seed));
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ArraySet_vr_rpk_rcls ()
{
	float* const qg = qcvm->globals;
	qc::ArraySet_vr_rpk_rcls (F (OFS_PARM0), I (OFS_PARM1));
	QCPP_DONEG ();
}
void ArraySet_vr_rpk_rsf ()
{
	float* const qg = qcvm->globals;
	qc::ArraySet_vr_rpk_rsf (F (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void ArraySet_vr_rpk_rcat ()
{
	float* const qg = qcvm->globals;
	qc::ArraySet_vr_rpk_rcat (F (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void ArraySet_vr_rpk_rtier ()
{
	float* const qg = qcvm->globals;
	qc::ArraySet_vr_rpk_rtier (F (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void ArraySet_vr_rpk_rwid ()
{
	float* const qg = qcvm->globals;
	qc::ArraySet_vr_rpk_rwid (F (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void ArraySet_vr_rpk_raid ()
{
	float* const qg = qcvm->globals;
	qc::ArraySet_vr_rpk_raid (F (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void ArraySet_vr_rpk_rad ()
{
	float* const qg = qcvm->globals;
	qc::ArraySet_vr_rpk_rad (F (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void ArrayGet_VR_RPK_ITEMS ()
{
	float* const qg = qcvm->globals;
	qc::ArrayGet_VR_RPK_ITEMS (F (OFS_PARM0));
}
void ArrayGet_vr_rpk_rcls ()
{
	float* const qg = qcvm->globals;
	qc::ArrayGet_vr_rpk_rcls (F (OFS_PARM0));
}
void ArrayGet_vr_rpk_rsf ()
{
	float* const qg = qcvm->globals;
	qc::ArrayGet_vr_rpk_rsf (F (OFS_PARM0));
}
void ArrayGet_vr_rpk_rcat ()
{
	float* const qg = qcvm->globals;
	qc::ArrayGet_vr_rpk_rcat (F (OFS_PARM0));
}
void ArrayGet_vr_rpk_rtier ()
{
	float* const qg = qcvm->globals;
	qc::ArrayGet_vr_rpk_rtier (F (OFS_PARM0));
}
void ArrayGet_vr_rpk_rwid ()
{
	float* const qg = qcvm->globals;
	qc::ArrayGet_vr_rpk_rwid (F (OFS_PARM0));
}
void ArrayGet_vr_rpk_raid ()
{
	float* const qg = qcvm->globals;
	qc::ArrayGet_vr_rpk_raid (F (OFS_PARM0));
}
void ArrayGet_vr_rpk_rad ()
{
	float* const qg = qcvm->globals;
	qc::ArrayGet_vr_rpk_rad (F (OFS_PARM0));
}
void ArrayGet_vr_rpk_bad ()
{
	float* const qg = qcvm->globals;
	qc::ArrayGet_vr_rpk_bad (F (OFS_PARM0));
}
void ArraySet_vr_rpk_cand ()
{
	float* const qg = qcvm->globals;
	qc::ArraySet_vr_rpk_cand (F (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void ArrayGet_vr_rpk_cand ()
{
	float* const qg = qcvm->globals;
	qc::ArrayGet_vr_rpk_cand (F (OFS_PARM0));
}
void ArraySet_vr_rpk_bad ()
{
	float* const qg = qcvm->globals;
	qc::ArraySet_vr_rpk_bad (F (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void VR_RPK_Add ()
{
	float* const qg = qcvm->globals;
	qc::VR_RPK_Add (Str (I (OFS_PARM0)), F (OFS_PARM1), F (OFS_PARM2), F (OFS_PARM3), F (OFS_PARM4), F (OFS_PARM5), F (OFS_PARM6));
	QCPP_DONEG ();
}
void VR_RPK_WeaponTier ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_RPK_WeaponTier (F (OFS_PARM0));
}
void VR_RPK_Build ()
{
	float* const qg = qcvm->globals;
	qc::VR_RPK_Build ();
	QCPP_DONEG ();
}
void VR_RPK_Load ()
{
	float* const qg = qcvm->globals;
	qc::VR_RPK_Load (F (OFS_PARM0));
	QCPP_DONEG ();
}
void VR_RPK_Spawn ()
{
	float* const qg = qcvm->globals;
	qc::VR_RPK_Spawn (F (OFS_PARM0));
	QCPP_DONEG ();
}
void VR_RPK_RowOf ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_RPK_RowOf (Ent (I (OFS_PARM0)));
}
void VR_RPK_Unclassified ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_RPK_Unclassified ();
}
void VR_RPK_AmmoBit ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_RPK_AmmoBit (F (OFS_PARM0));
}
void VR_RPK_HeldMask ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_RPK_HeldMask (F (OFS_PARM0));
}
void VR_RPK_Protected ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_RPK_Protected (Ent (I (OFS_PARM0)));
}
void VR_RunPickups_ItemSpawned ()
{
	float* const qg = qcvm->globals;
	qc::VR_RunPickups_ItemSpawned (game::self ());
	QCPP_DONEG ();
}
void VR_RPK_Roll ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_RPK_Roll (Ent (I (OFS_PARM0)), F (OFS_PARM1));
}
void VR_RPK_Allowed ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_RPK_Allowed (F (OFS_PARM0), F (OFS_PARM1));
}
void VR_RPK_Candidates ()
{
	float* const qg = qcvm->globals;
	qc::VR_RPK_Candidates (Ent (I (OFS_PARM0)), F (OFS_PARM1), F (OFS_PARM2), F (OFS_PARM3), F (OFS_PARM4));
	QCPP_DONEG ();
}
void VR_RPK_Corner ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_RPK_Corner (F (OFS_PARM0));
}
void VR_RPK_Make ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_RPK_Make (Ent (I (OFS_PARM0)), F (OFS_PARM1), F (OFS_PARM2)).ofs ();
}
void VR_RPK_NearMask ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_RPK_NearMask (Ent (I (OFS_PARM0)));
}
void VR_RPK_One ()
{
	float* const qg = qcvm->globals;
	qc::VR_RPK_One (Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void VR_RunPickups_MapSpawned ()
{
	float* const qg = qcvm->globals;
	qc::VR_RunPickups_MapSpawned (F (OFS_PARM0));
	QCPP_DONEG ();
}
} // namespace qct
