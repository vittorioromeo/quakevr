// vr_run_startgun.cpp -- the game code of QuakeC's vr_run_startgun.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/vr_run.h"
#include "decls/vr.h"
#include "decls/vr_ad.h"
#include "decls/vr_reload.h"
#include "game_globals.h"
#include "game_fields.h"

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
} // namespace

namespace qc
{

// vr_run_startgun.qc:25
float VR_RunStartGun_Choice ()
{
	QCPP_ENTERF(2955, 2);
	bool t0;
	// if(cvar_hget(cvarh_vr_run_meleeonly)) return RUN_SG_NOTHING;
	t0 = qbi::cvar_hget(G->cvarh_vr_run_meleeonly) != 0.0f;
	if (t0)
	{
		return QRET(G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	}
	// return cvar_hget(cvarh_vr_run_startgun);
	return QRET(qbi::cvar_hget(G->cvarh_vr_run_startgun));
}

// vr_run_startgun.qc:31
float VR_RunStartMelee_Choice ()
{
	QCPP_ENTERF(2956, 2);
	// return cvar_hget(cvarh_vr_run_startmelee);
	F(OFS_PARM0) = G->cvarh_vr_run_startmelee;
	QCPP_BUILTIN(203246, 1, 241); // cvar_hget
	return QRET(F(OFS_RETURN));
}

// vr_run_startgun.qc:36
void VR_RunStartWeapon_NewParms ()
{
	QCPP_ENTERF(2957, 1);
	float g_, m, items, t0;
	bool t1;
	// float g = VR_RunStartGun_Choice();
	g_ = qc::VR_RunStartGun_Choice();
	// float m = VR_RunStartMelee_Choice();
	m = qc::VR_RunStartMelee_Choice();
	// if(g == RUN_SG_SHOTGUN && m == RUN_SM_AXE) return;
	if ((g_ == G->cVR_OffHand) && (m == G->cVR_OffHand))
	{
		QCPP_LEAVE(); return;
	}
	// if(g != RUN_SG_SHOTGUN)
	if (g_ != G->cVR_OffHand)
	{
		// parm4 = parm4 + parm36; // (the shotgun's loaded shells back with the rest)
		G->parm4 = G->parm4 + G->parm36;
		// parm36 = 0;
		G->parm36 = 0.0f;
	}
	// float items = 0;
	items = 0.0f;
	// if(g == RUN_SG_SHOTGUN) items = items | IT_SHOTGUN;
	if (g_ == G->cVR_OffHand)
	{
		items = (float)((int)items | (int)G->TRUE_);
	}
	// if(m == RUN_SM_AXE) items = items | IT_AXE;
	if (m == G->cVR_OffHand)
	{
		items = (float)((int)items | (int)G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_);
	}
	// parm1 = items;
	G->parm1 = items;
	// if(g == RUN_SG_NAILPISTOL)
	if (g_ == G->TRUE_)
	{
		// parm14 = WID_NAILPISTOL;
		G->parm14 = 29.0f;
		// parm17 = parm17 | HIP_IT_NAILPISTOL;
		G->parm17 = (float)((int)G->parm17 | (int)G->QVR_VRBITS0_OFFHAND_PRIMARY_);
		// parm5 = max(parm5, 50);
		G->parm5 = qbi::max_(G->parm5, 50.0f);
		// parm36 = VR_NailPistol_MagSize();
		G->parm36 = qc::VR_NailPistol_MagSize();
		// else if(g == RUN_SG_REVOLVER)
	}
	else if (g_ == G->VR_ATT_DAGGER_)
	{
		// parm14 = WID_REVOLVER;
		G->parm14 = 31.0f;
		// parm17 = parm17 | HIP_IT_REVOLVER;
		G->parm17 = (float)((int)G->parm17 | (int)G->IT_LASER_CANNON_);
		// if(VR_Reload_ManualFor(parm14) && !VR_FlatReload_NewGameCycles())
		t0 = qc::VR_Reload_ManualFor(G->parm14);
		t1 = t0 != 0.0f;
		if (t1)
		{
			t1 = !qc::VR_FlatReload_NewGameCycles();
		}
		if (t0 && t1)
		{
			// parm36 = min(WeaponIdToBaseClipSize(parm14), parm4);
			F(OFS_PARM0) = qc::WeaponIdToBaseClipSize(G->parm14);
			F(OFS_PARM1) = G->parm4;
			QCPP_BUILTIN(203297, 2, 57); // min
			G->parm36 = F(OFS_RETURN);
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
	if (m == G->cVR_OffHand)
	{
		// parm13 = WID_AXE;
		G->parm13 = 2.0f;
		// };
		QCPP_LEAVE(); return;
	}
	// else if(m == RUN_SM_DAGGER)
	if (m == G->TRUE_)
	{
		// parm13 = WID_SWORD;
		G->parm13 = 13.0f;
		// parm27 = VR_ADMelee_Flags(VR_SWORDKIND_DAGGER);
		G->parm27 = qc::VR_ADMelee_Flags(G->IID_EMPATHY_SHIELDS_);
		// parm17 = parm17 | HIP_IT_SWORD;
		G->parm17 = (float)((int)G->parm17 | (int)G->FL_MONSTER_);
		// };
		QCPP_LEAVE(); return;
	}
	// else if(m == RUN_SM_SPEAR)
	if (m == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		// parm13 = WID_SWORD;
		G->parm13 = 13.0f;
		// parm27 = VR_ADMelee_Flags(VR_SWORDKIND_SPEAR);
		G->parm27 = qc::VR_ADMelee_Flags(G->IID_HORN_OF_CONJURING_);
		// parm17 = parm17 | HIP_IT_SWORD;
		G->parm17 = (float)((int)G->parm17 | (int)G->FL_MONSTER_);
		// };
		QCPP_LEAVE(); return;
	}
	// parm13 = WID_FIST; // (nothing: bare fists)
	G->parm13 = 0.0f;
	// };
	QCPP_LEAVE(); return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_RunStartGun_Choice ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_RunStartGun_Choice ();
}
void VR_RunStartMelee_Choice ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_RunStartMelee_Choice ();
}
void VR_RunStartWeapon_NewParms ()
{
	float *const qg = qcvm->globals;
	qc::VR_RunStartWeapon_NewParms ();
	QCPP_DONEG();
}
} // namespace qct
