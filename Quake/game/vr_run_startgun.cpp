// vr_run_startgun.cpp -- the game code of QuakeC's vr_run_startgun.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/vr_run.h"
#include "decls/vr.h"
#include "decls/vr_ad.h"
#include "decls/vr_reload.h"
#include "gview/vr_run_startgun.h"
#include "game_fields.h"
#include "game_ent.h"
#include "vr/vr_weapon_ids.h"

namespace
{
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_RunStartGun_Choice = 2955;
constexpr int VR_RunStartMelee_Choice = 2956;
constexpr int VR_RunStartWeapon_NewParms = 2957;
} // namespace fnum
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// vr_run_startgun.qc:25
float VR_RunStartGun_Choice ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RunStartGun_Choice);
	if (qbi::cvar_hget (G->cvarh_vr_run_meleeonly) != 0.0f)
	{
		return qk::RUN_SG_NOTHING;
	}
	return qbi::cvar_hget (G->cvarh_vr_run_startgun);
}

// vr_run_startgun.qc:31
float VR_RunStartMelee_Choice ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RunStartMelee_Choice);
	F (OFS_PARM0) = G->cvarh_vr_run_startmelee;
	QCPP_BUILTIN (203246, 1, 241); // cvar_hget
	return F (OFS_RETURN);
}

// vr_run_startgun.qc:36
void VR_RunStartWeapon_NewParms (game::Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RunStartWeapon_NewParms);
	float g_ = qc::VR_RunStartGun_Choice ();
	float m = qc::VR_RunStartMelee_Choice ();
	if ((g_ == qk::RUN_SG_SHOTGUN) && (m == qk::RUN_SM_AXE))
	{
		return;
	}
	if (g_ != qk::RUN_SG_SHOTGUN)
	{
		// (the shotgun's loaded shells back with the rest)
		G->parm4 = G->parm4 + G->parm36;
		G->parm36 = 0.0f;
	}
	float items = 0.0f;
	if (g_ == qk::RUN_SG_SHOTGUN)
	{
		items = (float)((int)items | (int)qk::IT_SHOTGUN);
	}
	if (m == qk::RUN_SM_AXE)
	{
		items = (float)((int)items | (int)qk::IT_AXE);
	}
	G->parm1 = items;
	if (g_ == qk::RUN_SG_NAILPISTOL)
	{
		G->parm14 = WID_NAILPISTOL;
		G->parm17 = (float)((int)G->parm17 | (int)qk::HIP_IT_NAILPISTOL);
		G->parm5 = qbi::max_ (G->parm5, 50.0f);
		G->parm36 = qc::VR_NailPistol_MagSize ();
	}
	else if (g_ == qk::RUN_SG_REVOLVER)
	{
		G->parm14 = WID_REVOLVER;
		G->parm17 = (float)((int)G->parm17 | (int)qk::HIP_IT_REVOLVER);
		if (qc::VR_Reload_ManualFor (G->parm14) && !qc::VR_FlatReload_NewGameCycles (self))
		{
			F (OFS_PARM0) = qc::WeaponIdToBaseClipSize (G->parm14);
			F (OFS_PARM1) = G->parm4;
			QCPP_BUILTIN (203297, 2, 57); // min
			G->parm36 = F (OFS_RETURN);
			G->parm4 = G->parm4 - G->parm36;
		}
	}
	else if (g_ == qk::RUN_SG_NOTHING)
	{
		G->parm14 = WID_FIST;
	}
	if (m == qk::RUN_SM_AXE)
	{
		G->parm13 = WID_AXE;
		return;
	}
	if (m == qk::RUN_SM_DAGGER)
	{
		G->parm13 = WID_SWORD;
		G->parm27 = qc::VR_ADMelee_Flags (qk::VR_SWORDKIND_DAGGER);
		G->parm17 = (float)((int)G->parm17 | (int)qk::HIP_IT_SWORD);
		return;
	}
	if (m == qk::RUN_SM_SPEAR)
	{
		G->parm13 = WID_SWORD;
		G->parm27 = qc::VR_ADMelee_Flags (qk::VR_SWORDKIND_SPEAR);
		G->parm17 = (float)((int)G->parm17 | (int)qk::HIP_IT_SWORD);
		return;
	}
	// (nothing: bare fists)
	G->parm13 = WID_FIST;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
