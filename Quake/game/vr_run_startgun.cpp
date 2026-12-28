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

namespace
{
namespace g
{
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
	bool t0;
	// if(cvar_hget(cvarh_vr_run_meleeonly)) return RUN_SG_NOTHING;
	t0 = qbi::cvar_hget (G->cvarh_vr_run_meleeonly) != 0.0f;
	if (t0)
	{
		return G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
	}
	// return cvar_hget(cvarh_vr_run_startgun);
	return qbi::cvar_hget (G->cvarh_vr_run_startgun);
}

// vr_run_startgun.qc:31
float VR_RunStartMelee_Choice ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RunStartMelee_Choice);
	// return cvar_hget(cvarh_vr_run_startmelee);
	F (OFS_PARM0) = G->cvarh_vr_run_startmelee;
	QCPP_BUILTIN (203246, 1, 241); // cvar_hget
	return F (OFS_RETURN);
}

// vr_run_startgun.qc:36
void VR_RunStartWeapon_NewParms (game::Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RunStartWeapon_NewParms);
	float g_, m, items, t0;
	bool t1;
	// float g = VR_RunStartGun_Choice();
	g_ = qc::VR_RunStartGun_Choice ();
	// float m = VR_RunStartMelee_Choice();
	m = qc::VR_RunStartMelee_Choice ();
	// if(g == RUN_SG_SHOTGUN && m == RUN_SM_AXE) return;
	if ((g_ == qk::RUN_SG_SHOTGUN) && (m == qk::RUN_SM_AXE))
	{
		return;
	}
	// if(g != RUN_SG_SHOTGUN)
	if (g_ != qk::RUN_SG_SHOTGUN)
	{
		// parm4 = parm4 + parm36; // (the shotgun's loaded shells back with the rest)
		G->parm4 = G->parm4 + G->parm36;
		// parm36 = 0;
		G->parm36 = 0.0f;
	}
	// float items = 0;
	items = 0.0f;
	// if(g == RUN_SG_SHOTGUN) items = items | IT_SHOTGUN;
	if (g_ == qk::RUN_SG_SHOTGUN)
	{
		items = (float)((int)items | (int)qk::IT_SHOTGUN);
	}
	// if(m == RUN_SM_AXE) items = items | IT_AXE;
	if (m == qk::RUN_SM_AXE)
	{
		items = (float)((int)items | (int)qk::IT_AXE);
	}
	// parm1 = items;
	G->parm1 = items;
	// if(g == RUN_SG_NAILPISTOL)
	if (g_ == qk::RUN_SG_NAILPISTOL)
	{
		// parm14 = WID_NAILPISTOL;
		G->parm14 = 29.0f;
		// parm17 = parm17 | HIP_IT_NAILPISTOL;
		G->parm17 = (float)((int)G->parm17 | (int)qk::HIP_IT_NAILPISTOL);
		// parm5 = max(parm5, 50);
		G->parm5 = qbi::max_ (G->parm5, 50.0f);
		// parm36 = VR_NailPistol_MagSize();
		G->parm36 = qc::VR_NailPistol_MagSize ();
		// else if(g == RUN_SG_REVOLVER)
	}
	else if (g_ == qk::RUN_SG_REVOLVER)
	{
		// parm14 = WID_REVOLVER;
		G->parm14 = 31.0f;
		// parm17 = parm17 | HIP_IT_REVOLVER;
		G->parm17 = (float)((int)G->parm17 | (int)qk::HIP_IT_REVOLVER);
		// if(VR_Reload_ManualFor(parm14) && !VR_FlatReload_NewGameCycles())
		t0 = qc::VR_Reload_ManualFor (G->parm14);
		t1 = t0 != 0.0f;
		if (t1)
		{
			t1 = !qc::VR_FlatReload_NewGameCycles (self);
		}
		if (t0 && t1)
		{
			// parm36 = min(WeaponIdToBaseClipSize(parm14), parm4);
			F (OFS_PARM0) = qc::WeaponIdToBaseClipSize (G->parm14);
			F (OFS_PARM1) = G->parm4;
			QCPP_BUILTIN (203297, 2, 57); // min
			G->parm36 = F (OFS_RETURN);
			// parm4 = parm4 - parm36;
			G->parm4 = G->parm4 - G->parm36;
		}
		// else if(g == RUN_SG_NOTHING)
	}
	else if (g_ == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		// parm14 = WID_FIST;
		G->parm14 = 0.0f;
	}
	// if(m == RUN_SM_AXE)
	if (m == qk::RUN_SM_AXE)
	{
		// parm13 = WID_AXE;
		G->parm13 = 2.0f;
		// };
		return;
	}
	// else if(m == RUN_SM_DAGGER)
	if (m == qk::RUN_SM_DAGGER)
	{
		// parm13 = WID_SWORD;
		G->parm13 = 13.0f;
		// parm27 = VR_ADMelee_Flags(VR_SWORDKIND_DAGGER);
		G->parm27 = qc::VR_ADMelee_Flags (qk::VR_SWORDKIND_DAGGER);
		// parm17 = parm17 | HIP_IT_SWORD;
		G->parm17 = (float)((int)G->parm17 | (int)qk::HIP_IT_SWORD);
		// };
		return;
	}
	// else if(m == RUN_SM_SPEAR)
	if (m == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		// parm13 = WID_SWORD;
		G->parm13 = 13.0f;
		// parm27 = VR_ADMelee_Flags(VR_SWORDKIND_SPEAR);
		G->parm27 = qc::VR_ADMelee_Flags (qk::VR_SWORDKIND_SPEAR);
		// parm17 = parm17 | HIP_IT_SWORD;
		G->parm17 = (float)((int)G->parm17 | (int)qk::HIP_IT_SWORD);
		// };
		return;
	}
	// parm13 = WID_FIST; // (nothing: bare fists)
	G->parm13 = 0.0f;
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_RunStartGun_Choice ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_RunStartGun_Choice ();
}
void VR_RunStartMelee_Choice ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_RunStartMelee_Choice ();
}
void VR_RunStartWeapon_NewParms ()
{
	float* const qg = qcvm->globals;
	qc::VR_RunStartWeapon_NewParms (game::self ());
	QCPP_DONEG ();
}
} // namespace qct
