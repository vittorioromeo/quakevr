// vr_armedgrunt_defs.cpp -- the game code of QuakeC's vr_armedgrunt_defs.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/vr_armedgrunt.h"
#include "gview/vr_armedgrunt_defs.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace g
{
constexpr int vr_ar_hp = 4711;
} // namespace g
namespace fld
{
} // namespace fld
namespace qb
{
constexpr int sprintf = 65;
constexpr int error = 9;
constexpr int bprint = 21;
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_ScanShare_Check = 603;
constexpr int VR_AG_Still = 604;
constexpr int VR_AG_Freed = 605;
} // namespace fnum
using game::FnFrame;
} // namespace

namespace qc
{

// vr_armedgrunt_defs.qc:276
void ArrayGet_vr_ar_hp (float __indexg)
{
	QCPP_ENTERF(24879, 2);
	// .float vr_ar_hp[15];   // each piece's pool left
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 8.0f)
		{
			if (__indexg < 4.0f)
			{
				if (__indexg < 1.0f)
				{
					QCPP_RETURNG(g::vr_ar_hp); return;
				}
				if (__indexg < 2.0f)
				{
					QCPP_RETURNG(g::vr_ar_hp + 1); return;
				}
				if (__indexg < 3.0f)
				{
					QCPP_RETURNG(g::vr_ar_hp + 2); return;
				}
			}
			if (__indexg < 4.0f)
			{
				QCPP_RETURNG(g::vr_ar_hp + 3); return;
			}
			if (__indexg < 5.0f)
			{
				QCPP_RETURNG(g::vr_ar_hp + 4); return;
			}
			if (__indexg < 6.0f)
			{
				QCPP_RETURNG(g::vr_ar_hp + 5); return;
			}
			if (__indexg < 7.0f)
			{
				QCPP_RETURNG(g::vr_ar_hp + 6); return;
			}
		}
		if (__indexg < 12.0f)
		{
			if (__indexg < 8.0f)
			{
				QCPP_RETURNG(g::vr_ar_hp + 7); return;
			}
			if (__indexg < 9.0f)
			{
				QCPP_RETURNG(g::vr_ar_hp + 8); return;
			}
			if (__indexg < 10.0f)
			{
				QCPP_RETURNG(g::vr_ar_hp + 9); return;
			}
			if (__indexg < 11.0f)
			{
				QCPP_RETURNG(g::vr_ar_hp + 10); return;
			}
		}
		if (__indexg < 12.0f)
		{
			QCPP_RETURNG(g::vr_ar_hp + 11); return;
		}
		if (__indexg < 13.0f)
		{
			QCPP_RETURNG(g::vr_ar_hp + 12); return;
		}
		if (__indexg < 14.0f)
		{
			QCPP_RETURNG(g::vr_ar_hp + 13); return;
		}
		if (__indexg < 15.0f)
		{
			QCPP_RETURNG(g::vr_ar_hp + 14); return;
		}
	}
	QBUILTIN(qb::error, QBUILTINF(qb::sprintf, QSTR(76598, "bounds check failed (0 <= %g < %g is false)\n"), __indexg, 15.0f));
	QCPP_RETURNG(g::vr_ar_hp + 14); return;
}


// vr_armedgrunt_defs.qc:108
void VR_ScanShare_Check (float differs)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ScanShare_Check, 3);
	float ternary, t0;
	// vr_scan_share_checks = vr_scan_share_checks + 1;
	G->vr_scan_share_checks = G->vr_scan_share_checks + 1.0f;
	// vr_scan_share_diffs = vr_scan_share_diffs + (differs ? 1 : 0);
	if (differs != 0.0f)
	{
		ternary = 1.0f;
	}
	else
	{
		ternary = 0.0f;
	}
	G->vr_scan_share_diffs = G->vr_scan_share_diffs + ternary;
	// if(vr_scan_share_checks == floor(vr_scan_share_checks / 4000) * 4000)
	t0 = qbi::floor(G->vr_scan_share_checks / 4000.0f) * 4000.0f;
	if (G->vr_scan_share_checks == t0)
	{
		// bprint(sprintf("scanshare: %g compared, %g differed\n", vr_scan_share_checks, vr_scan_share_diffs));
		QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(53613, "scanshare: %g compared, %g differed\n"), G->vr_scan_share_checks, G->vr_scan_share_diffs));
	}
	// };
}

// vr_armedgrunt_defs.qc:270
float VR_AG_Still (int g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_Still, 2);
	float t0, t1;
	// float(entity g) VR_AG_Still = { return cvar_hget(cvarh_vr_agrunt_freeze) && g.health > 0 && !g.vr_agk_live; };
	t0 = qbi::cvar_hget(G->cvarh_vr_agrunt_freeze);
	t1 = t0 != 0.0f;
	if (QI(t1))
	{
		t1 = E(g_)->health > 0.0f;
	}
	t0 = t0 && t1;
	if (QI(t0))
	{
		t1 = !E(g_)->vr_agk_live;
	}
	return t0 && t1;
}

// vr_armedgrunt_defs.qc:320
float VR_AG_Freed (int e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_Freed, 2);
	float t1 = F(77998); // (read before written on a path: the VM's slot)
	float t0;
	// return e != world && !e.modelindex && e.nextthink == -1 && e.solid == SOLID_NOT && e.takedamage == DAMAGE_NO;
	t0 = e != G->world.ofs ();
	if (QI(t0))
	{
		t1 = !E(e)->modelindex;
	}
	t0 = t0 && t1;
	if (QI(t0))
	{
		t1 = E(e)->nextthink == -1.0f;
	}
	t0 = t0 && t1;
	if (QI(t0))
	{
		t1 = E(e)->solid == G->cVR_OffHand;
	}
	t0 = t0 && t1;
	if (QI(t0))
	{
		t1 = E(e)->takedamage == G->cVR_OffHand;
	}
	return t0 && t1;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ArrayGet_vr_ar_hp ()
{
	float *const qg = qcvm->globals;
	qc::ArrayGet_vr_ar_hp (F(OFS_PARM0));
}
void VR_ScanShare_Check ()
{
	float *const qg = qcvm->globals;
	qc::VR_ScanShare_Check (F(OFS_PARM0));
	QCPP_DONEG();
}
void VR_AG_Still ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_AG_Still (I(OFS_PARM0));
}
void VR_AG_Freed ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_AG_Freed (I(OFS_PARM0));
}
} // namespace qct
