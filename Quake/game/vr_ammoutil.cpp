// vr_ammoutil.cpp -- the game code of QuakeC's vr_ammoutil.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/vr.h"
#include "decls/vr_ad.h"
#include "decls/vr_mg.h"
#include "decls/vr_mg3.h"
#include "game_globals.h"
#include "game_fields.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int ammo_shells = 54;
constexpr int ammo_nails = 55;
constexpr int ammo_rockets = 56;
constexpr int ammo_cells = 57;
constexpr int ammo_lava_nails = 2787;
constexpr int ammo_multi_rockets = 2788;
constexpr int ammo_plasma = 2789;
} // namespace fld
namespace qb
{
constexpr int bprint = 21;
} // namespace qb
} // namespace

namespace qc
{

// vr_ammoutil.qc:9
float VR_AmmoUtil_AmmoIdToItemId (float xAid)
{
	QCPP_ENTERF(896, 2);
	// if(xAid == AID_SHELLS)        { return IID_SHELLS; }
	if (xAid == G->TRUE_)
	{
		return QRET(G->SVC_TEMPENTITY_);
	}
	// if(xAid == AID_NAILS)         { return IID_NAILS; }
	if (xAid == G->VR_ATT_DAGGER_)
	{
		return QRET(G->IID_NAILS_);
	}
	// if(xAid == AID_ROCKETS)       { return IID_ROCKETS; }
	if (xAid == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		return QRET(G->IID_ROCKETS_);
	}
	// if(xAid == AID_CELLS)         { return IID_CELLS; }
	if (xAid == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
	{
		return QRET(G->IID_CELLS_);
	}
	// if(xAid == AID_LAVA_NAILS)    { return IID_LAVA_NAILS; }
	if (xAid == G->AID_LAVA_NAILS_)
	{
		return QRET(G->IID_LAVA_NAILS_);
	}
	// if(xAid == AID_MULTI_ROCKETS) { return IID_MULTI_ROCKETS; }
	if (xAid == G->QVR_HS_RIGHT_HIP_HOLSTER_)
	{
		return QRET(G->IID_MULTI_ROCKETS_);
	}
	// if(xAid == AID_PLASMA)        { return IID_PLASMA_AMMO; }
	if (xAid == G->AID_PLASMA_)
	{
		return QRET(G->IID_PLASMA_AMMO_);
	}
	// ASSERT(FALSE);
	QBUILTIN(qb::bprint, QSTR(54051, "Assertion failure!\n'VR_AmmoUtil_AmmoIdToItemId' at 18\nExpres..."));
	// return 0;
	return QRET(0.0f);
}

// vr_ammoutil.qc:23
float VR_AmmoUtil_GetAmmoCountByAmmoId (int xEnt, float xAid)
{
	QCPP_ENTERF(897, 2);
	float t0;
	// if(!VR_Pack_AmmoAvailable(xAid)) { return 0; }
	t0 = qc::VR_Pack_AmmoAvailable(xAid);
	if (!QI(t0))
	{
		return QRET(0.0f);
	}
	// if(xAid == AID_SHELLS)        { return xEnt.ammo_shells; }
	if (xAid == G->TRUE_)
	{
		return QRET(E(xEnt)->ammo_shells);
	}
	// if(xAid == AID_NAILS)         { return xEnt.ammo_nails; }
	if (xAid == G->VR_ATT_DAGGER_)
	{
		return QRET(E(xEnt)->ammo_nails);
	}
	// if(xAid == AID_ROCKETS)       { return xEnt.ammo_rockets; }
	if (xAid == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		return QRET(E(xEnt)->ammo_rockets);
	}
	// if(xAid == AID_CELLS)         { return xEnt.ammo_cells; }
	if (xAid == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
	{
		return QRET(E(xEnt)->ammo_cells);
	}
	// if(xAid == AID_LAVA_NAILS)    { return xEnt.ammo_lava_nails; }
	if (xAid == G->AID_LAVA_NAILS_)
	{
		return QRET(E(xEnt)->ammo_lava_nails);
	}
	// if(xAid == AID_MULTI_ROCKETS) { return xEnt.ammo_multi_rockets; }
	if (xAid == G->QVR_HS_RIGHT_HIP_HOLSTER_)
	{
		return QRET(E(xEnt)->ammo_multi_rockets);
	}
	// if(xAid == AID_PLASMA)        { return xEnt.ammo_plasma; }
	if (xAid == G->AID_PLASMA_)
	{
		return QRET(E(xEnt)->ammo_plasma);
	}
	// ASSERT(FALSE);
	QBUILTIN(qb::bprint, QSTR(54052, "Assertion failure!\n'VR_AmmoUtil_GetAmmoCountByAmmoId' at 34\n..."));
	// return 0;
	return QRET(0.0f);
}

// vr_ammoutil.qc:39
void VR_AmmoUtil_SetAmmoCountByAmmoId (int xEnt, float xAid, float xValue)
{
	QCPP_ENTERF(898, 2);
	float t0;
	// if(!VR_Pack_AmmoAvailable(xAid)) { return; }
	t0 = qc::VR_Pack_AmmoAvailable(xAid);
	if (!QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// if(xAid == AID_SHELLS)        { xEnt.ammo_shells = xValue; return; }
	if (xAid == G->TRUE_)
	{
		QSETF(xEnt, fld::ammo_shells, 101540, xValue);
		QCPP_LEAVE(); return;
	}
	// if(xAid == AID_NAILS)         { xEnt.ammo_nails = xValue; return; }
	if (xAid == G->VR_ATT_DAGGER_)
	{
		QSETF(xEnt, fld::ammo_nails, 101545, xValue);
		QCPP_LEAVE(); return;
	}
	// if(xAid == AID_ROCKETS)       { xEnt.ammo_rockets = xValue; return; }
	if (xAid == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		QSETF(xEnt, fld::ammo_rockets, 101550, xValue);
		QCPP_LEAVE(); return;
	}
	// if(xAid == AID_CELLS)         { xEnt.ammo_cells = xValue; return; }
	if (xAid == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
	{
		QSETF(xEnt, fld::ammo_cells, 101555, xValue);
		QCPP_LEAVE(); return;
	}
	// if(xAid == AID_LAVA_NAILS)    { xEnt.ammo_lava_nails = xValue; return; }
	if (xAid == G->AID_LAVA_NAILS_)
	{
		QSETF(xEnt, fld::ammo_lava_nails, 101560, xValue);
		QCPP_LEAVE(); return;
	}
	// if(xAid == AID_MULTI_ROCKETS) { xEnt.ammo_multi_rockets = xValue; return; }
	if (xAid == G->QVR_HS_RIGHT_HIP_HOLSTER_)
	{
		QSETF(xEnt, fld::ammo_multi_rockets, 101565, xValue);
		QCPP_LEAVE(); return;
	}
	// if(xAid == AID_PLASMA)        { xEnt.ammo_plasma = xValue; return; }
	if (xAid == G->AID_PLASMA_)
	{
		QSETF(xEnt, fld::ammo_plasma, 101570, xValue);
		QCPP_LEAVE(); return;
	}
	// ASSERT(FALSE);
	QBUILTIN(qb::bprint, QSTR(54053, "Assertion failure!\n'VR_AmmoUtil_SetAmmoCountByAmmoId' at 50\n..."));
	// }
	QCPP_LEAVE(); return;
}

// vr_ammoutil.qc:54
void VR_AmmoUtil_AddAmmoCountByAmmoId (int xEnt, float xAid, float xValue)
{
	QCPP_ENTERF(899, 2);
	float t0;
	// if(!VR_Pack_AmmoAvailable(xAid)) { return; }
	t0 = qc::VR_Pack_AmmoAvailable(xAid);
	if (!QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// if(xAid == AID_SHELLS)        { xEnt.ammo_shells = xEnt.ammo_shells + xValue; return; }
	if (xAid == G->TRUE_)
	{
		QSETF(xEnt, fld::ammo_shells, 101585, E(xEnt)->ammo_shells + xValue);
		QCPP_LEAVE(); return;
	}
	// if(xAid == AID_NAILS)         { xEnt.ammo_nails = xEnt.ammo_nails + xValue; return; }
	if (xAid == G->VR_ATT_DAGGER_)
	{
		QSETF(xEnt, fld::ammo_nails, 101592, E(xEnt)->ammo_nails + xValue);
		QCPP_LEAVE(); return;
	}
	// if(xAid == AID_ROCKETS)       { xEnt.ammo_rockets = xEnt.ammo_rockets + xValue; return; }
	if (xAid == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		QSETF(xEnt, fld::ammo_rockets, 101599, E(xEnt)->ammo_rockets + xValue);
		QCPP_LEAVE(); return;
	}
	// if(xAid == AID_CELLS)         { xEnt.ammo_cells = xEnt.ammo_cells + xValue; return; }
	if (xAid == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
	{
		QSETF(xEnt, fld::ammo_cells, 101606, E(xEnt)->ammo_cells + xValue);
		QCPP_LEAVE(); return;
	}
	// if(xAid == AID_LAVA_NAILS)    { xEnt.ammo_lava_nails = xEnt.ammo_lava_nails + xValue; return; }
	if (xAid == G->AID_LAVA_NAILS_)
	{
		QSETF(xEnt, fld::ammo_lava_nails, 101613, E(xEnt)->ammo_lava_nails + xValue);
		QCPP_LEAVE(); return;
	}
	// if(xAid == AID_MULTI_ROCKETS) { xEnt.ammo_multi_rockets = xEnt.ammo_multi_rockets + xValue; return; }
	if (xAid == G->QVR_HS_RIGHT_HIP_HOLSTER_)
	{
		QSETF(xEnt, fld::ammo_multi_rockets, 101620, E(xEnt)->ammo_multi_rockets + xValue);
		QCPP_LEAVE(); return;
	}
	// if(xAid == AID_PLASMA)        { xEnt.ammo_plasma = xEnt.ammo_plasma + xValue; return; }
	if (xAid == G->AID_PLASMA_)
	{
		QSETF(xEnt, fld::ammo_plasma, 101627, E(xEnt)->ammo_plasma + xValue);
		QCPP_LEAVE(); return;
	}
	// ASSERT(FALSE);
	QBUILTIN(qb::bprint, QSTR(54054, "Assertion failure!\n'VR_AmmoUtil_AddAmmoCountByAmmoId' at 65\n..."));
	// }
	QCPP_LEAVE(); return;
}

// vr_ammoutil.qc:69
int VR_AmmoUtil_AmmoIdToItemName (float xAid)
{
	QCPP_ENTERF(900, 2);
	// if(xAid == AID_SHELLS)        { return ITEM_NAME_SHELLS; }
	if (xAid == G->TRUE_)
	{
		return QRET(G->ITEM_NAME_SHELLS_);
	}
	// if(xAid == AID_NAILS)         { return ITEM_NAME_SPIKES; }
	if (xAid == G->VR_ATT_DAGGER_)
	{
		return QRET(G->ITEM_NAME_SPIKES_);
	}
	// if(xAid == AID_ROCKETS)       { return ITEM_NAME_ROCKETS; }
	if (xAid == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		return QRET(G->ITEM_NAME_ROCKETS_);
	}
	// if(xAid == AID_CELLS)         { return ITEM_NAME_CELLS; }
	if (xAid == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
	{
		return QRET(G->ITEM_NAME_CELLS_);
	}
	// if(xAid == AID_LAVA_NAILS)    { return ITEM_NAME_LAVA_SPIKES; }
	if (xAid == G->AID_LAVA_NAILS_)
	{
		return QRET(G->ITEM_NAME_LAVA_SPIKES_);
	}
	// if(xAid == AID_MULTI_ROCKETS) { return ITEM_NAME_MULTI_ROCKETS; }
	if (xAid == G->QVR_HS_RIGHT_HIP_HOLSTER_)
	{
		return QRET(G->ITEM_NAME_MULTI_ROCKETS_);
	}
	// if(xAid == AID_PLASMA)        { return ITEM_NAME_PLASMA; }
	if (xAid == G->AID_PLASMA_)
	{
		return QRET(G->ITEM_NAME_PLASMA_);
	}
	// ASSERT(FALSE);
	QBUILTIN(qb::bprint, QSTR(54055, "Assertion failure!\n'VR_AmmoUtil_AmmoIdToItemName' at 78\nExpr..."));
	// return NULLSTR;
	return QRET(I(616));
}

// vr_ammoutil.qc:83
int VR_AmmoUtil_AmmoIdToNetname (float xAid)
{
	QCPP_ENTERF(901, 2);
	// if(xAid == AID_SHELLS)        { return "shells"; }
	if (xAid == G->TRUE_)
	{
		return QRET(QSTR(54056, "shells"));
	}
	// if(xAid == AID_NAILS)         { return "nails"; }
	if (xAid == G->VR_ATT_DAGGER_)
	{
		return QRET(QSTR(54057, "nails"));
	}
	// if(xAid == AID_ROCKETS)       { return "rockets"; }
	if (xAid == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		return QRET(QSTR(54058, "rockets"));
	}
	// if(xAid == AID_CELLS)         { return "cells"; }
	if (xAid == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
	{
		return QRET(QSTR(54059, "cells"));
	}
	// if(xAid == AID_LAVA_NAILS)    { return "lava nails"; }
	if (xAid == G->AID_LAVA_NAILS_)
	{
		return QRET(QSTR(54060, "lava nails"));
	}
	// if(xAid == AID_MULTI_ROCKETS) { return "multi rockets"; }
	if (xAid == G->QVR_HS_RIGHT_HIP_HOLSTER_)
	{
		return QRET(QSTR(54061, "multi rockets"));
	}
	// if(xAid == AID_PLASMA)        { return "plasma"; }
	if (xAid == G->AID_PLASMA_)
	{
		return QRET(QSTR(53560, "plasma"));
	}
	// ASSERT(FALSE);
	QBUILTIN(qb::bprint, QSTR(54062, "Assertion failure!\n'VR_AmmoUtil_AmmoIdToNetname' at 92\nExpre..."));
	// return NULLSTR;
	return QRET(I(616));
}

// vr_ammoutil.qc:97
void VR_AmmoUtil_DelAmmoCountByAmmoId (int xEnt, float xAid, float xValue)
{
	QCPP_ENTERF(902, 5);
	float t0;
	// VR_AmmoUtil_AddAmmoCountByAmmoId(xEnt, xAid, -xValue);
	qc::VR_AmmoUtil_AddAmmoCountByAmmoId(xEnt, xAid, 0.0f - xValue);
	// if(VR_AmmoUtil_GetAmmoCountByAmmoId(xEnt, xAid) < 0)
	t0 = qc::VR_AmmoUtil_GetAmmoCountByAmmoId(xEnt, xAid) < 0.0f;
	if (QI(t0))
	{
		// bprint("ERROR: ammo count less than zero!\n");
		QBUILTIN(qb::bprint, QSTR(54063, "ERROR: ammo count less than zero!\n"));
	}
	// }
	QCPP_LEAVE(); return;
}

// vr_ammoutil.qc:113
float VR_MaxAmmo (int, float xAid)
{
	QCPP_ENTERF(903, 4);
	// if(xAid >= AID_SHELLS && xAid <= AID_CELLS && MG3_Campaign()) { return MG3_Capacity(xAid); }
	if (((xAid >= G->TRUE_) && (xAid <= G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)) && qc::MG3_Campaign())
	{
		return QRET(qc::MG3_Capacity(xAid));
	}
	// if(xAid == AID_NAILS || xAid == AID_LAVA_NAILS) { return 200; }
	if ((xAid == G->VR_ATT_DAGGER_) || (xAid == G->AID_LAVA_NAILS_))
	{
		return QRET(200.0f);
	}
	// return 100;
	return QRET(100.0f);
}

// vr_ammoutil.qc:122
float VR_BaseHealth ()
{
	QCPP_ENTERF(904, 2);
	float ternary, t0;
	// if(deathmatch) { return 100; }
	if (G->deathmatch != 0.0f)
	{
		return QRET(100.0f);
	}
	// if(AD_Evil()) { return 50; } // AD support: AD's Evil skill (vr_ad_player.qc)
	t0 = qc::AD_Evil() != 0.0f;
	if (QI(t0))
	{
		return QRET(50.0f);
	}
	// if(MG3_Campaign()) { return MG3_BASE_HEALTH; }
	t0 = qc::MG3_Campaign() != 0.0f;
	if (QI(t0))
	{
		return QRET(G->MG3_BASE_HEALTH_);
	}
	// return ((Dopa_Campaign() || MG1_Campaign()) && skill == 3) ? 50 : 100;
	t0 = qc::Dopa_Campaign();
	if (!(t0 != 0.0f))
	{
		F(OFS_RETURN) = qc::MG1_Campaign();
	}
	if ((t0 || F(OFS_RETURN)) && (G->skill == 3.0f))
	{
		ternary = 50.0f;
		return QRET(ternary);
	}
	ternary = 100.0f;
	return QRET(ternary);
}

// vr_ammoutil.qc:131
float VR_MaxHealth (int)
{
	QCPP_ENTERF(905, 1);
	bool t0;
	// if(AD_Evil()) { return 50; } // AD support: AD's Evil skill (vr_ad_player.qc)
	t0 = qc::AD_Evil() != 0.0f;
	if (t0)
	{
		return QRET(50.0f);
	}
	// if(MG3_Campaign()) { return MG3_Capacity(MG3_UPGRADE_HEALTH); }
	t0 = qc::MG3_Campaign() != 0.0f;
	if (t0)
	{
		return QRET(qc::MG3_Capacity(G->cVR_OffHand));
	}
	// return VR_BaseHealth();
	return QRET(qc::VR_BaseHealth());
}

// vr_ammoutil.qc:139
float VR_MegaHealthCap (int)
{
	QCPP_ENTERF(906, 1);
	float ternary;
	bool t0;
	// if(AD_Evil()) { return 100; } // AD support: AD's Evil skill: megahealth to 100 (vr_ad_player.qc)
	t0 = qc::AD_Evil() != 0.0f;
	if (t0)
	{
		return QRET(100.0f);
	}
	// return MG3_Campaign() ? 500 : 250;
	t0 = qc::MG3_Campaign() != 0.0f;
	if (t0)
	{
		ternary = 500.0f;
		return QRET(ternary);
	}
	ternary = 250.0f;
	return QRET(ternary);
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_AmmoUtil_AmmoIdToItemId ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_AmmoUtil_AmmoIdToItemId (F(OFS_PARM0));
}
void VR_AmmoUtil_GetAmmoCountByAmmoId ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_AmmoUtil_GetAmmoCountByAmmoId (I(OFS_PARM0), F(OFS_PARM1));
}
void VR_AmmoUtil_SetAmmoCountByAmmoId ()
{
	float *const qg = qcvm->globals;
	qc::VR_AmmoUtil_SetAmmoCountByAmmoId (I(OFS_PARM0), F(OFS_PARM1), F(OFS_PARM2));
	QCPP_DONEG();
}
void VR_AmmoUtil_AddAmmoCountByAmmoId ()
{
	float *const qg = qcvm->globals;
	qc::VR_AmmoUtil_AddAmmoCountByAmmoId (I(OFS_PARM0), F(OFS_PARM1), F(OFS_PARM2));
	QCPP_DONEG();
}
void VR_AmmoUtil_AmmoIdToItemName ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::VR_AmmoUtil_AmmoIdToItemName (F(OFS_PARM0));
}
void VR_AmmoUtil_AmmoIdToNetname ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::VR_AmmoUtil_AmmoIdToNetname (F(OFS_PARM0));
}
void VR_AmmoUtil_DelAmmoCountByAmmoId ()
{
	float *const qg = qcvm->globals;
	qc::VR_AmmoUtil_DelAmmoCountByAmmoId (I(OFS_PARM0), F(OFS_PARM1), F(OFS_PARM2));
	QCPP_DONEG();
}
void VR_MaxAmmo ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_MaxAmmo (I(OFS_PARM0), F(OFS_PARM1));
}
void VR_BaseHealth ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_BaseHealth ();
}
void VR_MaxHealth ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_MaxHealth (I(OFS_PARM0));
}
void VR_MegaHealthCap ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_MegaHealthCap (I(OFS_PARM0));
}
} // namespace qct
