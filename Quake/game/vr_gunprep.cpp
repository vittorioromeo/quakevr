// vr_gunprep.cpp -- the game code of QuakeC's vr_gunprep.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/vr.h"
#include "decls/vr_ad.h"
#include "gview/vr_gunprep.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace g
{
constexpr int vr_gp_seen = 36237;
constexpr int vr_gp_order = 36269;
} // namespace g
namespace fld
{
} // namespace fld
namespace qb
{
constexpr int sprintf = 65;
constexpr int error = 9;
constexpr int nextent = 41;
constexpr int substring = 62;
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_GunPrep_Wid = 19733;
constexpr int VR_GunPrep_ClassWid = 19734;
constexpr int VR_GunPrep_MonsterWid = 19735;
constexpr int VR_GunPrep_Collect = 19736;
constexpr int VR_GunPrep_Model = 19737;
} // namespace fnum
using game::FnFrame;
} // namespace

namespace qc
{

// vr_gunprep.qc:16
void ArrayGet_vr_gp_seen (float __indexg)
{
	QCPP_ENTERF(25000, 2);
	// float vr_gp_seen[32];   // WID_* listed already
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
						QCPP_RETURNG(g::vr_gp_seen); return;
					}
					if (__indexg < 2.0f)
					{
						QCPP_RETURNG(g::vr_gp_seen + 1); return;
					}
					if (__indexg < 3.0f)
					{
						QCPP_RETURNG(g::vr_gp_seen + 2); return;
					}
					if (__indexg < 4.0f)
					{
						QCPP_RETURNG(g::vr_gp_seen + 3); return;
					}
				}
				if (__indexg < 5.0f)
				{
					QCPP_RETURNG(g::vr_gp_seen + 4); return;
				}
				if (__indexg < 6.0f)
				{
					QCPP_RETURNG(g::vr_gp_seen + 5); return;
				}
				if (__indexg < 7.0f)
				{
					QCPP_RETURNG(g::vr_gp_seen + 6); return;
				}
				if (__indexg < 8.0f)
				{
					QCPP_RETURNG(g::vr_gp_seen + 7); return;
				}
			}
			if (__indexg < 13.0f)
			{
				if (__indexg < 9.0f)
				{
					QCPP_RETURNG(g::vr_gp_seen + 8); return;
				}
				if (__indexg < 10.0f)
				{
					QCPP_RETURNG(g::vr_gp_seen + 9); return;
				}
				if (__indexg < 11.0f)
				{
					QCPP_RETURNG(g::vr_gp_seen + 10); return;
				}
				if (__indexg < 12.0f)
				{
					QCPP_RETURNG(g::vr_gp_seen + 11); return;
				}
			}
			if (__indexg < 13.0f)
			{
				QCPP_RETURNG(g::vr_gp_seen + 12); return;
			}
			if (__indexg < 14.0f)
			{
				QCPP_RETURNG(g::vr_gp_seen + 13); return;
			}
			if (__indexg < 15.0f)
			{
				QCPP_RETURNG(g::vr_gp_seen + 14); return;
			}
			if (__indexg < 16.0f)
			{
				QCPP_RETURNG(g::vr_gp_seen + 15); return;
			}
		}
		if (__indexg < 25.0f)
		{
			if (__indexg < 21.0f)
			{
				if (__indexg < 17.0f)
				{
					QCPP_RETURNG(g::vr_gp_seen + 16); return;
				}
				if (__indexg < 18.0f)
				{
					QCPP_RETURNG(g::vr_gp_seen + 17); return;
				}
				if (__indexg < 19.0f)
				{
					QCPP_RETURNG(g::vr_gp_seen + 18); return;
				}
				if (__indexg < 20.0f)
				{
					QCPP_RETURNG(g::vr_gp_seen + 19); return;
				}
			}
			if (__indexg < 21.0f)
			{
				QCPP_RETURNG(g::vr_gp_seen + 20); return;
			}
			if (__indexg < 22.0f)
			{
				QCPP_RETURNG(g::vr_gp_seen + 21); return;
			}
			if (__indexg < 23.0f)
			{
				QCPP_RETURNG(g::vr_gp_seen + 22); return;
			}
			if (__indexg < 24.0f)
			{
				QCPP_RETURNG(g::vr_gp_seen + 23); return;
			}
		}
		if (__indexg < 29.0f)
		{
			if (__indexg < 25.0f)
			{
				QCPP_RETURNG(g::vr_gp_seen + 24); return;
			}
			if (__indexg < 26.0f)
			{
				QCPP_RETURNG(g::vr_gp_seen + 25); return;
			}
			if (__indexg < 27.0f)
			{
				QCPP_RETURNG(g::vr_gp_seen + 26); return;
			}
			if (__indexg < 28.0f)
			{
				QCPP_RETURNG(g::vr_gp_seen + 27); return;
			}
		}
		if (__indexg < 29.0f)
		{
			QCPP_RETURNG(g::vr_gp_seen + 28); return;
		}
		if (__indexg < 30.0f)
		{
			QCPP_RETURNG(g::vr_gp_seen + 29); return;
		}
		if (__indexg < 31.0f)
		{
			QCPP_RETURNG(g::vr_gp_seen + 30); return;
		}
		if (__indexg < 32.0f)
		{
			QCPP_RETURNG(g::vr_gp_seen + 31); return;
		}
	}
	QBUILTIN(qb::error, QBUILTINF(qb::sprintf, QSTR(76598, "bounds check failed (0 <= %g < %g is false)\n"), __indexg, 32.0f));
	QCPP_RETURNG(g::vr_gp_seen + 31); return;
}

// vr_gunprep.qc:16
void ArraySet_vr_gp_seen (float indexs___, float value___)
{
	QCPP_ENTERF(25001, 2);
	// float vr_gp_seen[32];   // WID_* listed already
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
							G->vr_gp_seen[0] = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 2.0f)
						{
							G->vr_gp_seen[1] = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 3.0f)
						{
							G->vr_gp_seen[2] = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 4.0f)
						{
							G->vr_gp_seen[3] = value___;
							QCPP_LEAVE(); return;
						}
					}
					if (indexs___ < 5.0f)
					{
						G->vr_gp_seen[4] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 6.0f)
					{
						G->vr_gp_seen[5] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 7.0f)
					{
						G->vr_gp_seen[6] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 8.0f)
					{
						G->vr_gp_seen[7] = value___;
						QCPP_LEAVE(); return;
					}
				}
				if (indexs___ < 13.0f)
				{
					if (indexs___ < 9.0f)
					{
						G->vr_gp_seen[8] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 10.0f)
					{
						G->vr_gp_seen[9] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 11.0f)
					{
						G->vr_gp_seen[10] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 12.0f)
					{
						G->vr_gp_seen[11] = value___;
						QCPP_LEAVE(); return;
					}
				}
				if (indexs___ < 13.0f)
				{
					G->vr_gp_seen[12] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 14.0f)
				{
					G->vr_gp_seen[13] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 15.0f)
				{
					G->vr_gp_seen[14] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 16.0f)
				{
					G->vr_gp_seen[15] = value___;
					QCPP_LEAVE(); return;
				}
			}
			if (indexs___ < 25.0f)
			{
				if (indexs___ < 21.0f)
				{
					if (indexs___ < 17.0f)
					{
						G->vr_gp_seen[16] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 18.0f)
					{
						G->vr_gp_seen[17] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 19.0f)
					{
						G->vr_gp_seen[18] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 20.0f)
					{
						G->vr_gp_seen[19] = value___;
						QCPP_LEAVE(); return;
					}
				}
				if (indexs___ < 21.0f)
				{
					G->vr_gp_seen[20] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 22.0f)
				{
					G->vr_gp_seen[21] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 23.0f)
				{
					G->vr_gp_seen[22] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 24.0f)
				{
					G->vr_gp_seen[23] = value___;
					QCPP_LEAVE(); return;
				}
			}
			if (indexs___ < 29.0f)
			{
				if (indexs___ < 25.0f)
				{
					G->vr_gp_seen[24] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 26.0f)
				{
					G->vr_gp_seen[25] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 27.0f)
				{
					G->vr_gp_seen[26] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 28.0f)
				{
					G->vr_gp_seen[27] = value___;
					QCPP_LEAVE(); return;
				}
			}
			if (indexs___ < 29.0f)
			{
				G->vr_gp_seen[28] = value___;
				QCPP_LEAVE(); return;
			}
			if (indexs___ < 30.0f)
			{
				G->vr_gp_seen[29] = value___;
				QCPP_LEAVE(); return;
			}
			if (indexs___ < 31.0f)
			{
				G->vr_gp_seen[30] = value___;
				QCPP_LEAVE(); return;
			}
			if (indexs___ < 32.0f)
			{
				G->vr_gp_seen[31] = value___;
				QCPP_LEAVE(); return;
			}
		}
	}
	QBUILTIN(qb::error, QSTR(76599, "bounds check failed\n"));
	QCPP_LEAVE(); return;
}

// vr_gunprep.qc:17
void ArraySet_vr_gp_order (float indexs___, float value___)
{
	QCPP_ENTERF(25002, 2);
	// float vr_gp_order[32];  // the WID_*s in the order listed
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
							G->vr_gp_order[0] = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 2.0f)
						{
							G->vr_gp_order[1] = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 3.0f)
						{
							G->vr_gp_order[2] = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 4.0f)
						{
							G->vr_gp_order[3] = value___;
							QCPP_LEAVE(); return;
						}
					}
					if (indexs___ < 5.0f)
					{
						G->vr_gp_order[4] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 6.0f)
					{
						G->vr_gp_order[5] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 7.0f)
					{
						G->vr_gp_order[6] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 8.0f)
					{
						G->vr_gp_order[7] = value___;
						QCPP_LEAVE(); return;
					}
				}
				if (indexs___ < 13.0f)
				{
					if (indexs___ < 9.0f)
					{
						G->vr_gp_order[8] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 10.0f)
					{
						G->vr_gp_order[9] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 11.0f)
					{
						G->vr_gp_order[10] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 12.0f)
					{
						G->vr_gp_order[11] = value___;
						QCPP_LEAVE(); return;
					}
				}
				if (indexs___ < 13.0f)
				{
					G->vr_gp_order[12] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 14.0f)
				{
					G->vr_gp_order[13] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 15.0f)
				{
					G->vr_gp_order[14] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 16.0f)
				{
					G->vr_gp_order[15] = value___;
					QCPP_LEAVE(); return;
				}
			}
			if (indexs___ < 25.0f)
			{
				if (indexs___ < 21.0f)
				{
					if (indexs___ < 17.0f)
					{
						G->vr_gp_order[16] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 18.0f)
					{
						G->vr_gp_order[17] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 19.0f)
					{
						G->vr_gp_order[18] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 20.0f)
					{
						G->vr_gp_order[19] = value___;
						QCPP_LEAVE(); return;
					}
				}
				if (indexs___ < 21.0f)
				{
					G->vr_gp_order[20] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 22.0f)
				{
					G->vr_gp_order[21] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 23.0f)
				{
					G->vr_gp_order[22] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 24.0f)
				{
					G->vr_gp_order[23] = value___;
					QCPP_LEAVE(); return;
				}
			}
			if (indexs___ < 29.0f)
			{
				if (indexs___ < 25.0f)
				{
					G->vr_gp_order[24] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 26.0f)
				{
					G->vr_gp_order[25] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 27.0f)
				{
					G->vr_gp_order[26] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 28.0f)
				{
					G->vr_gp_order[27] = value___;
					QCPP_LEAVE(); return;
				}
			}
			if (indexs___ < 29.0f)
			{
				G->vr_gp_order[28] = value___;
				QCPP_LEAVE(); return;
			}
			if (indexs___ < 30.0f)
			{
				G->vr_gp_order[29] = value___;
				QCPP_LEAVE(); return;
			}
			if (indexs___ < 31.0f)
			{
				G->vr_gp_order[30] = value___;
				QCPP_LEAVE(); return;
			}
			if (indexs___ < 32.0f)
			{
				G->vr_gp_order[31] = value___;
				QCPP_LEAVE(); return;
			}
		}
	}
	QBUILTIN(qb::error, QSTR(76599, "bounds check failed\n"));
	QCPP_LEAVE(); return;
}

// vr_gunprep.qc:17
void ArrayGet_vr_gp_order (float __indexg)
{
	QCPP_ENTERF(25003, 2);
	// float vr_gp_order[32];  // the WID_*s in the order listed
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
						QCPP_RETURNG(g::vr_gp_order); return;
					}
					if (__indexg < 2.0f)
					{
						QCPP_RETURNG(g::vr_gp_order + 1); return;
					}
					if (__indexg < 3.0f)
					{
						QCPP_RETURNG(g::vr_gp_order + 2); return;
					}
					if (__indexg < 4.0f)
					{
						QCPP_RETURNG(g::vr_gp_order + 3); return;
					}
				}
				if (__indexg < 5.0f)
				{
					QCPP_RETURNG(g::vr_gp_order + 4); return;
				}
				if (__indexg < 6.0f)
				{
					QCPP_RETURNG(g::vr_gp_order + 5); return;
				}
				if (__indexg < 7.0f)
				{
					QCPP_RETURNG(g::vr_gp_order + 6); return;
				}
				if (__indexg < 8.0f)
				{
					QCPP_RETURNG(g::vr_gp_order + 7); return;
				}
			}
			if (__indexg < 13.0f)
			{
				if (__indexg < 9.0f)
				{
					QCPP_RETURNG(g::vr_gp_order + 8); return;
				}
				if (__indexg < 10.0f)
				{
					QCPP_RETURNG(g::vr_gp_order + 9); return;
				}
				if (__indexg < 11.0f)
				{
					QCPP_RETURNG(g::vr_gp_order + 10); return;
				}
				if (__indexg < 12.0f)
				{
					QCPP_RETURNG(g::vr_gp_order + 11); return;
				}
			}
			if (__indexg < 13.0f)
			{
				QCPP_RETURNG(g::vr_gp_order + 12); return;
			}
			if (__indexg < 14.0f)
			{
				QCPP_RETURNG(g::vr_gp_order + 13); return;
			}
			if (__indexg < 15.0f)
			{
				QCPP_RETURNG(g::vr_gp_order + 14); return;
			}
			if (__indexg < 16.0f)
			{
				QCPP_RETURNG(g::vr_gp_order + 15); return;
			}
		}
		if (__indexg < 25.0f)
		{
			if (__indexg < 21.0f)
			{
				if (__indexg < 17.0f)
				{
					QCPP_RETURNG(g::vr_gp_order + 16); return;
				}
				if (__indexg < 18.0f)
				{
					QCPP_RETURNG(g::vr_gp_order + 17); return;
				}
				if (__indexg < 19.0f)
				{
					QCPP_RETURNG(g::vr_gp_order + 18); return;
				}
				if (__indexg < 20.0f)
				{
					QCPP_RETURNG(g::vr_gp_order + 19); return;
				}
			}
			if (__indexg < 21.0f)
			{
				QCPP_RETURNG(g::vr_gp_order + 20); return;
			}
			if (__indexg < 22.0f)
			{
				QCPP_RETURNG(g::vr_gp_order + 21); return;
			}
			if (__indexg < 23.0f)
			{
				QCPP_RETURNG(g::vr_gp_order + 22); return;
			}
			if (__indexg < 24.0f)
			{
				QCPP_RETURNG(g::vr_gp_order + 23); return;
			}
		}
		if (__indexg < 29.0f)
		{
			if (__indexg < 25.0f)
			{
				QCPP_RETURNG(g::vr_gp_order + 24); return;
			}
			if (__indexg < 26.0f)
			{
				QCPP_RETURNG(g::vr_gp_order + 25); return;
			}
			if (__indexg < 27.0f)
			{
				QCPP_RETURNG(g::vr_gp_order + 26); return;
			}
			if (__indexg < 28.0f)
			{
				QCPP_RETURNG(g::vr_gp_order + 27); return;
			}
		}
		if (__indexg < 29.0f)
		{
			QCPP_RETURNG(g::vr_gp_order + 28); return;
		}
		if (__indexg < 30.0f)
		{
			QCPP_RETURNG(g::vr_gp_order + 29); return;
		}
		if (__indexg < 31.0f)
		{
			QCPP_RETURNG(g::vr_gp_order + 30); return;
		}
		if (__indexg < 32.0f)
		{
			QCPP_RETURNG(g::vr_gp_order + 31); return;
		}
	}
	QBUILTIN(qb::error, QBUILTINF(qb::sprintf, QSTR(76598, "bounds check failed (0 <= %g < %g is false)\n"), __indexg, 32.0f));
	QCPP_RETURNG(g::vr_gp_order + 31); return;
}


// vr_gunprep.qc:21
void VR_GunPrep_Wid (float wid)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_GunPrep_Wid, 4);
	bool t0;
	// if(wid < 1 || wid > WID_LAST || vr_gp_seen[wid])
	t0 = (wid < 1.0f) || (wid > 31.0f);
	if (!t0)
	{
		qc::ArrayGet_vr_gp_seen(wid);
	}
	if (t0 || F(OFS_RETURN))
	{
		// return;
		return;
	}
	// vr_gp_seen[wid] = TRUE;
	qc::ArraySet_vr_gp_seen(wid, G->TRUE_);
	// vr_gp_order[vr_gp_n] = wid;
	qc::ArraySet_vr_gp_order(G->vr_gp_n, wid);
	// vr_gp_n = vr_gp_n + 1;
	G->vr_gp_n = G->vr_gp_n + 1.0f;
	// };
}

// vr_gunprep.qc:32
float VR_GunPrep_ClassWid (int c)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_GunPrep_ClassWid, 2);
	bool t0;
	// if(c == "weapon_grapple")         { return WID_GRAPPLE; }
	if (QCPP_SEQ(c, QSTR(54084, "weapon_grapple")))
	{
		return 1.0f;
	}
	// if(c == "weapon_axe")             { return WID_AXE; }
	if (QCPP_SEQ(c, QSTR(54086, "weapon_axe")))
	{
		return 2.0f;
	}
	// if(c == "weapon_upgrade_axe")     { return WID_AXE; }
	if (QCPP_SEQ(c, QSTR(70370, "weapon_upgrade_axe")))
	{
		return 2.0f;
	}
	// if(c == "weapon_mjolnir")         { return WID_MJOLNIR; }
	if (QCPP_SEQ(c, QSTR(54089, "weapon_mjolnir")))
	{
		return 3.0f;
	}
	// if(c == "weapon_superaxe")        { return WID_SUPERAXE; }
	if (QCPP_SEQ(c, QSTR(54136, "weapon_superaxe")))
	{
		return 18.0f;
	}
	// if(c == "weapon_toolgun")         { return WID_TOOLGUN; }
	if (QCPP_SEQ(c, QSTR(54139, "weapon_toolgun")))
	{
		return 19.0f;
	}
	// if(c == "weapon_nailpistol")      { return WID_NAILPISTOL; }
	if (QCPP_SEQ(c, QSTR(54141, "weapon_nailpistol")))
	{
		return 29.0f;
	}
	// if(c == "weapon_flaregun")        { return WID_FLAREGUN; }
	if (QCPP_SEQ(c, QSTR(54144, "weapon_flaregun")))
	{
		return 30.0f;
	}
	// if(c == "weapon_revolver")        { return WID_REVOLVER; }
	if (QCPP_SEQ(c, QSTR(54146, "weapon_revolver")))
	{
		return 31.0f;
	}
	// if(c == "weapon_shotgun")         { return WID_SHOTGUN; }
	if (QCPP_SEQ(c, QSTR(54093, "weapon_shotgun")))
	{
		return 4.0f;
	}
	// if(c == "weapon_supershotgun")    { return WID_SUPER_SHOTGUN; }
	if (QCPP_SEQ(c, QSTR(54096, "weapon_supershotgun")))
	{
		return 5.0f;
	}
	// if(c == "weapon_upgrade_ssg")     { return WID_SUPER_SHOTGUN; }
	if (QCPP_SEQ(c, QSTR(68122, "weapon_upgrade_ssg")))
	{
		return 5.0f;
	}
	// if(c == "weapon_nailgun")         { return WID_NAILGUN; }
	if (QCPP_SEQ(c, QSTR(54099, "weapon_nailgun")))
	{
		return 6.0f;
	}
	// if(c == "weapon_supernailgun")    { return WID_SUPER_NAILGUN; }
	if (QCPP_SEQ(c, QSTR(54103, "weapon_supernailgun")))
	{
		return 7.0f;
	}
	// if(c == "weapon_grenadelauncher") { return WID_GRENADE_LAUNCHER; }
	if (QCPP_SEQ(c, QSTR(54107, "weapon_grenadelauncher")))
	{
		return 8.0f;
	}
	// if(c == "weapon_proximity_gun")   { return WID_PROXIMITY_GUN; }
	if (QCPP_SEQ(c, QSTR(54111, "weapon_proximity_gun")))
	{
		return 9.0f;
	}
	// if(c == "weapon_rocketlauncher")  { return WID_ROCKET_LAUNCHER; }
	if (QCPP_SEQ(c, QSTR(54113, "weapon_rocketlauncher")))
	{
		return 10.0f;
	}
	// if(c == "weapon_lightning")       { return WID_LIGHTNING; }
	if (QCPP_SEQ(c, QSTR(54118, "weapon_lightning")))
	{
		return 11.0f;
	}
	// if(c == "weapon_upgrade_lg")      { return WID_LIGHTNING; }
	if (QCPP_SEQ(c, QSTR(68123, "weapon_upgrade_lg")))
	{
		return 11.0f;
	}
	// if(c == "weapon_laser_gun")       { return WID_LASER_CANNON; }
	if (QCPP_SEQ(c, QSTR(54122, "weapon_laser_gun")))
	{
		return 12.0f;
	}
	// if(c == "weapon_crowbar")         { return WID_CROWBAR; }
	if (QCPP_SEQ(c, QSTR(70886, "weapon_crowbar")))
	{
		return 17.0f;
	}
	// if(c == "weapon_knight_sword" || c == "weapon_hknight_sword" || c == "weapon_dagger" || c == "weapon_spear") { return WID_SWORD; }
	t0 = QCPP_SEQ(c, QSTR(54125, "weapon_knight_sword")) || QCPP_SEQ(c, QSTR(58236, "weapon_hknight_sword"));
	t0 = t0 || QCPP_SEQ(c, QSTR(56871, "weapon_dagger"));
	if (t0 || QCPP_SEQ(c, QSTR(70887, "weapon_spear")))
	{
		return 13.0f;
	}
	// if(c == "weapon_chainsaw")        { return WID_CHAINSAW; }
	if (QCPP_SEQ(c, QSTR(54128, "weapon_chainsaw")))
	{
		return 14.0f;
	}
	// if(c == "weapon_gruntgun")        { return WID_GRUNTGUN; }
	if (QCPP_SEQ(c, QSTR(54130, "weapon_gruntgun")))
	{
		return 15.0f;
	}
	// if(c == "weapon_enfrifle")        { return WID_ENFRIFLE; }
	if (QCPP_SEQ(c, QSTR(54133, "weapon_enfrifle")))
	{
		return 16.0f;
	}
	// return 0;
	return 0.0f;
}

// vr_gunprep.qc:63
float VR_GunPrep_MonsterWid (int c, float t)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_GunPrep_MonsterWid, 2);
	// if(c == "monster_army")                                 { return WID_GRUNTGUN; }
	if (QCPP_SEQ(c, QSTR(53651, "monster_army")))
	{
		return 15.0f;
	}
	// if(c == "monster_enforcer")                             { return WID_ENFRIFLE; }
	if (QCPP_SEQ(c, QSTR(53646, "monster_enforcer")))
	{
		return 16.0f;
	}
	// if(c == "monster_knight" || c == "monster_hell_knight") { return WID_SWORD; }
	if (QCPP_SEQ(c, QSTR(53524, "monster_knight")) || QCPP_SEQ(c, QSTR(53638, "monster_hell_knight")))
	{
		return 13.0f;
	}
	// if(c == "monster_ogre" || c == "monster_ogre_marksman") { return WID_CHAINSAW; }
	if (QCPP_SEQ(c, QSTR(53624, "monster_ogre")) || QCPP_SEQ(c, QSTR(53665, "monster_ogre_marksman")))
	{
		return 14.0f;
	}
	// if(t) // AD support: an AD monster's gun by its classtype (vr_ad_enemyguns.qc)
	if (t != 0.0f)
	{
		// return max(0, VR_ADGun_ForClass(t));
		F(OFS_RETURN) = qc::VR_ADGun_ForClass(t);
		return qbi::max_(0.0f, F(OFS_RETURN));
	}
	// return 0;
	return 0.0f;
}

// vr_gunprep.qc:76
float VR_GunPrep_Collect ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_GunPrep_Collect, 1);
	float i, t0;
	int e, c;
	// for(i = 0; i < 32; i = i + 1)
	i = 0.0f;
	for (;;)
	{
		frame.loop (2);
		if (!(i < 32.0f)) break;
		// vr_gp_seen[i] = FALSE;
		qc::ArraySet_vr_gp_seen(i, 0.0f);
		// }
		i = i + 1.0f;
	}
	// vr_gp_n = 0;
	G->vr_gp_n = 0.0f;
	// entity e = nextent(world);
	e = QBUILTINI(qb::nextent, G->world);
	// while(e)
	for (;;)
	{
		frame.loop (1);
		if (!e) break;
		// string c = e.classname;
		c = E(e)->classname.id ();
		// if(c == "")
		if (QCPP_SEQ(c, QSTR(53425, "")))
		{
			// e = nextent(e);
			e = QBUILTINI(qb::nextent, e);
			// continue;
			continue;
		}
		// if(substring(c, 0, 7) == "weapon_")
		t0 = QCPP_SEQ(QBUILTINI(qb::substring, c, 0.0f, 7.0f), QSTR(70888, "weapon_"));
		if (QI(t0))
		{
			// VR_GunPrep_Wid(VR_GunPrep_ClassWid(c));
			qc::VR_GunPrep_Wid(qc::VR_GunPrep_ClassWid(c));
			// else if(c == "func_weapon_grabbable" || c == "thrown_weapon")
		}
		else if (QCPP_SEQ(c, QSTR(58193, "func_weapon_grabbable")) || QCPP_SEQ(c, QSTR(53762, "thrown_weapon")))
		{
			// VR_GunPrep_Wid(e.weapon);
			qc::VR_GunPrep_Wid(E(e)->weapon);
			// else if(substring(c, 0, 8) == "monster_")
		}
		else
		{
			t0 = QCPP_SEQ(QBUILTINI(qb::substring, c, 0.0f, 8.0f), QSTR(57159, "monster_"));
			if (QI(t0))
			{
				// VR_GunPrep_Wid(VR_GunPrep_MonsterWid(c, e.ad_classtype));
				qc::VR_GunPrep_Wid(qc::VR_GunPrep_MonsterWid(c, E(e)->ad_classtype));
				// else if(c == "backpack")
			}
			else if (QCPP_SEQ(c, QSTR(60523, "backpack")))
			{
				// if(e.items & IT_SHOTGUN)          { VR_GunPrep_Wid(WID_SHOTGUN); }
				if ((float)((int)E(e)->items & (int)G->TRUE_) != 0.0f)
				{
					qc::VR_GunPrep_Wid(4.0f);
				}
				// if(e.items & IT_SUPER_SHOTGUN)    { VR_GunPrep_Wid(WID_SUPER_SHOTGUN); }
				if ((float)((int)E(e)->items & (int)G->VR_ATT_DAGGER_) != 0.0f)
				{
					qc::VR_GunPrep_Wid(5.0f);
				}
				// if(e.items & IT_NAILGUN)          { VR_GunPrep_Wid(WID_NAILGUN); }
				if ((float)((int)E(e)->items & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
				{
					qc::VR_GunPrep_Wid(6.0f);
				}
				// if(e.items & IT_SUPER_NAILGUN)    { VR_GunPrep_Wid(WID_SUPER_NAILGUN); }
				if ((float)((int)E(e)->items & (int)G->FL_CLIENT_) != 0.0f)
				{
					qc::VR_GunPrep_Wid(7.0f);
				}
				// if(e.items & IT_GRENADE_LAUNCHER) { VR_GunPrep_Wid(WID_GRENADE_LAUNCHER); }
				if ((float)((int)E(e)->items & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_) != 0.0f)
				{
					qc::VR_GunPrep_Wid(8.0f);
				}
				// if(e.items & IT_ROCKET_LAUNCHER)  { VR_GunPrep_Wid(WID_ROCKET_LAUNCHER); }
				if ((float)((int)E(e)->items & (int)G->FL_MONSTER_) != 0.0f)
				{
					qc::VR_GunPrep_Wid(10.0f);
				}
				// if(e.items & IT_LIGHTNING)        { VR_GunPrep_Wid(WID_LIGHTNING); }
				if ((float)((int)E(e)->items & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_) != 0.0f)
				{
					qc::VR_GunPrep_Wid(11.0f);
				}
				// else if(c == "player")
			}
			else if (QCPP_SEQ(c, QSTR(53483, "player")))
			{
				// VR_GunPrep_Wid(e.weapon);
				qc::VR_GunPrep_Wid(E(e)->weapon);
				// VR_GunPrep_Wid(e.weapon2);
				qc::VR_GunPrep_Wid(E(e)->weapon2);
				// VR_GunPrep_Wid(e.holsterweapon0);
				qc::VR_GunPrep_Wid(E(e)->holsterweapon0);
				// VR_GunPrep_Wid(e.holsterweapon1);
				qc::VR_GunPrep_Wid(E(e)->holsterweapon1);
				// VR_GunPrep_Wid(e.holsterweapon2);
				qc::VR_GunPrep_Wid(E(e)->holsterweapon2);
				// VR_GunPrep_Wid(e.holsterweapon3);
				qc::VR_GunPrep_Wid(E(e)->holsterweapon3);
				// VR_GunPrep_Wid(e.holsterweapon4);
				qc::VR_GunPrep_Wid(E(e)->holsterweapon4);
				// VR_GunPrep_Wid(e.holsterweapon5);
				qc::VR_GunPrep_Wid(E(e)->holsterweapon5);
			}
			// e = nextent(e);
		}
		e = QBUILTINI(qb::nextent, e);
	}
	// }
	// return vr_gp_n;
	return G->vr_gp_n;
}

// vr_gunprep.qc:132
int VR_GunPrep_Model (float k)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_GunPrep_Model, 2);
	float h, ternary, t1;
	// float h = floor(k / 2);
	h = qbi::floor(k / 2.0f);
	// if(h >= vr_gp_n)
	if (h >= G->vr_gp_n)
	{
		// return "";
		return QSTR(53425, "");
	}
	// return WeaponIdToModel(vr_gp_order[h], (k - h * 2) ? QVR_WPNFLAG_USE_SECONDARY_AMMO : 0);
	qc::ArrayGet_vr_gp_order(h);
	t1 = F(OFS_RETURN);
	if ((k - (h * 2.0f)) != 0.0f)
	{
		ternary = G->TRUE_;
	}
	else
	{
		ternary = 0.0f;
	}
	return qc::WeaponIdToModel(t1, ternary);
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ArrayGet_vr_gp_seen ()
{
	float *const qg = qcvm->globals;
	qc::ArrayGet_vr_gp_seen (F(OFS_PARM0));
}
void ArraySet_vr_gp_seen ()
{
	float *const qg = qcvm->globals;
	qc::ArraySet_vr_gp_seen (F(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void ArraySet_vr_gp_order ()
{
	float *const qg = qcvm->globals;
	qc::ArraySet_vr_gp_order (F(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void ArrayGet_vr_gp_order ()
{
	float *const qg = qcvm->globals;
	qc::ArrayGet_vr_gp_order (F(OFS_PARM0));
}
void VR_GunPrep_Wid ()
{
	float *const qg = qcvm->globals;
	qc::VR_GunPrep_Wid (F(OFS_PARM0));
	QCPP_DONEG();
}
void VR_GunPrep_ClassWid ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_GunPrep_ClassWid (I(OFS_PARM0));
}
void VR_GunPrep_MonsterWid ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_GunPrep_MonsterWid (I(OFS_PARM0), F(OFS_PARM1));
}
void VR_GunPrep_Collect ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_GunPrep_Collect ();
}
void VR_GunPrep_Model ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::VR_GunPrep_Model (F(OFS_PARM0));
}
} // namespace qct
