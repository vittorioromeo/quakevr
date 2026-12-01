// vr_ammoutil.cpp -- the game code of QuakeC's vr_ammoutil.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/vr.h"
#include "decls/vr_ad.h"
#include "decls/vr_mg.h"
#include "decls/vr_mg3.h"
#include "gview/vr_ammoutil.h"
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
constexpr int VR_AmmoUtil_AmmoIdToItemId = 896;
constexpr int VR_AmmoUtil_GetAmmoCountByAmmoId = 897;
constexpr int VR_AmmoUtil_SetAmmoCountByAmmoId = 898;
constexpr int VR_AmmoUtil_AddAmmoCountByAmmoId = 899;
constexpr int VR_AmmoUtil_AmmoIdToItemName = 900;
constexpr int VR_AmmoUtil_AmmoIdToNetname = 901;
constexpr int VR_AmmoUtil_DelAmmoCountByAmmoId = 902;
constexpr int VR_MaxAmmo = 903;
constexpr int VR_BaseHealth = 904;
constexpr int VR_MaxHealth = 905;
constexpr int VR_MegaHealthCap = 906;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm assertion_failure_nl_vr_ammoutil {54051}; // "Assertion failure!\n'VR_AmmoUtil_AmmoIdToItemId' at 18\nE..."
constexpr game::StrImm assertion_failure_nl_vr_ammoutil_2 {54052}; // "Assertion failure!\n'VR_AmmoUtil_GetAmmoCountByAmmoId' at..."
constexpr game::StrImm assertion_failure_nl_vr_ammoutil_3 {54053}; // "Assertion failure!\n'VR_AmmoUtil_SetAmmoCountByAmmoId' at..."
constexpr game::StrImm assertion_failure_nl_vr_ammoutil_4 {54054}; // "Assertion failure!\n'VR_AmmoUtil_AddAmmoCountByAmmoId' at..."
constexpr game::StrImm assertion_failure_nl_vr_ammoutil_5 {54055}; // "Assertion failure!\n'VR_AmmoUtil_AmmoIdToItemName' at 78\..."
constexpr game::StrImm assertion_failure_nl_vr_ammoutil_6 {54062}; // "Assertion failure!\n'VR_AmmoUtil_AmmoIdToNetname' at 92\n..."
constexpr game::StrImm cells {54059}; // "cells"
constexpr game::StrImm error_ammo_count_less_than_zero {54063}; // "ERROR: ammo count less than zero!\n"
constexpr game::StrImm lava_nails {54060}; // "lava nails"
constexpr game::StrImm multi_rockets {54061}; // "multi rockets"
constexpr game::StrImm nails {54057}; // "nails"
constexpr game::StrImm plasma {53560}; // "plasma"
constexpr game::StrImm rockets {54058}; // "rockets"
constexpr game::StrImm shells {54056}; // "shells"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// vr_ammoutil.qc:9
float VR_AmmoUtil_AmmoIdToItemId (float xAid)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AmmoUtil_AmmoIdToItemId);
	// if(xAid == AID_SHELLS)        { return IID_SHELLS; }
	if (xAid == G->TRUE_)
	{
		return G->SVC_TEMPENTITY_;
	}
	// if(xAid == AID_NAILS)         { return IID_NAILS; }
	if (xAid == G->VR_ATT_DAGGER_)
	{
		return G->IID_NAILS_;
	}
	// if(xAid == AID_ROCKETS)       { return IID_ROCKETS; }
	if (xAid == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		return G->IID_ROCKETS_;
	}
	// if(xAid == AID_CELLS)         { return IID_CELLS; }
	if (xAid == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
	{
		return G->IID_CELLS_;
	}
	// if(xAid == AID_LAVA_NAILS)    { return IID_LAVA_NAILS; }
	if (xAid == G->AID_LAVA_NAILS_)
	{
		return G->IID_LAVA_NAILS_;
	}
	// if(xAid == AID_MULTI_ROCKETS) { return IID_MULTI_ROCKETS; }
	if (xAid == G->QVR_HS_RIGHT_HIP_HOLSTER_)
	{
		return G->IID_MULTI_ROCKETS_;
	}
	// if(xAid == AID_PLASMA)        { return IID_PLASMA_AMMO; }
	if (xAid == G->AID_PLASMA_)
	{
		return G->IID_PLASMA_AMMO_;
	}
	// ASSERT(FALSE);
	bi::bprint (qstr::assertion_failure_nl_vr_ammoutil);
	// return 0;
	return 0.0f;
}

// vr_ammoutil.qc:23
float VR_AmmoUtil_GetAmmoCountByAmmoId (Ent xEnt, float xAid)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AmmoUtil_GetAmmoCountByAmmoId);
	float t0;
	// if(!VR_Pack_AmmoAvailable(xAid)) { return 0; }
	t0 = qc::VR_Pack_AmmoAvailable (xAid);
	if (!QI (t0))
	{
		return 0.0f;
	}
	// if(xAid == AID_SHELLS)        { return xEnt.ammo_shells; }
	if (xAid == G->TRUE_)
	{
		return E (xEnt)->ammo_shells;
	}
	// if(xAid == AID_NAILS)         { return xEnt.ammo_nails; }
	if (xAid == G->VR_ATT_DAGGER_)
	{
		return E (xEnt)->ammo_nails;
	}
	// if(xAid == AID_ROCKETS)       { return xEnt.ammo_rockets; }
	if (xAid == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		return E (xEnt)->ammo_rockets;
	}
	// if(xAid == AID_CELLS)         { return xEnt.ammo_cells; }
	if (xAid == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
	{
		return E (xEnt)->ammo_cells;
	}
	// if(xAid == AID_LAVA_NAILS)    { return xEnt.ammo_lava_nails; }
	if (xAid == G->AID_LAVA_NAILS_)
	{
		return E (xEnt)->ammo_lava_nails;
	}
	// if(xAid == AID_MULTI_ROCKETS) { return xEnt.ammo_multi_rockets; }
	if (xAid == G->QVR_HS_RIGHT_HIP_HOLSTER_)
	{
		return E (xEnt)->ammo_multi_rockets;
	}
	// if(xAid == AID_PLASMA)        { return xEnt.ammo_plasma; }
	if (xAid == G->AID_PLASMA_)
	{
		return E (xEnt)->ammo_plasma;
	}
	// ASSERT(FALSE);
	bi::bprint (qstr::assertion_failure_nl_vr_ammoutil_2);
	// return 0;
	return 0.0f;
}

// vr_ammoutil.qc:39
void VR_AmmoUtil_SetAmmoCountByAmmoId (Ent xEnt, float xAid, float xValue)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AmmoUtil_SetAmmoCountByAmmoId);
	float t0;
	// if(!VR_Pack_AmmoAvailable(xAid)) { return; }
	t0 = qc::VR_Pack_AmmoAvailable (xAid);
	if (!QI (t0))
	{
		return;
	}
	// if(xAid == AID_SHELLS)        { xEnt.ammo_shells = xValue; return; }
	if (xAid == G->TRUE_)
	{
		xEnt.set (&qfields::ammo_shells, xValue);
		return;
	}
	// if(xAid == AID_NAILS)         { xEnt.ammo_nails = xValue; return; }
	if (xAid == G->VR_ATT_DAGGER_)
	{
		xEnt.set (&qfields::ammo_nails, xValue);
		return;
	}
	// if(xAid == AID_ROCKETS)       { xEnt.ammo_rockets = xValue; return; }
	if (xAid == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		xEnt.set (&qfields::ammo_rockets, xValue);
		return;
	}
	// if(xAid == AID_CELLS)         { xEnt.ammo_cells = xValue; return; }
	if (xAid == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
	{
		xEnt.set (&qfields::ammo_cells, xValue);
		return;
	}
	// if(xAid == AID_LAVA_NAILS)    { xEnt.ammo_lava_nails = xValue; return; }
	if (xAid == G->AID_LAVA_NAILS_)
	{
		xEnt.set (&qfields::ammo_lava_nails, xValue);
		return;
	}
	// if(xAid == AID_MULTI_ROCKETS) { xEnt.ammo_multi_rockets = xValue; return; }
	if (xAid == G->QVR_HS_RIGHT_HIP_HOLSTER_)
	{
		xEnt.set (&qfields::ammo_multi_rockets, xValue);
		return;
	}
	// if(xAid == AID_PLASMA)        { xEnt.ammo_plasma = xValue; return; }
	if (xAid == G->AID_PLASMA_)
	{
		xEnt.set (&qfields::ammo_plasma, xValue);
		return;
	}
	// ASSERT(FALSE);
	bi::bprint (qstr::assertion_failure_nl_vr_ammoutil_3);
	// }
}

// vr_ammoutil.qc:54
void VR_AmmoUtil_AddAmmoCountByAmmoId (Ent xEnt, float xAid, float xValue)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AmmoUtil_AddAmmoCountByAmmoId);
	float t0;
	// if(!VR_Pack_AmmoAvailable(xAid)) { return; }
	t0 = qc::VR_Pack_AmmoAvailable (xAid);
	if (!QI (t0))
	{
		return;
	}
	// if(xAid == AID_SHELLS)        { xEnt.ammo_shells = xEnt.ammo_shells + xValue; return; }
	if (xAid == G->TRUE_)
	{
		xEnt.set (&qfields::ammo_shells, E (xEnt)->ammo_shells + xValue);
		return;
	}
	// if(xAid == AID_NAILS)         { xEnt.ammo_nails = xEnt.ammo_nails + xValue; return; }
	if (xAid == G->VR_ATT_DAGGER_)
	{
		xEnt.set (&qfields::ammo_nails, E (xEnt)->ammo_nails + xValue);
		return;
	}
	// if(xAid == AID_ROCKETS)       { xEnt.ammo_rockets = xEnt.ammo_rockets + xValue; return; }
	if (xAid == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		xEnt.set (&qfields::ammo_rockets, E (xEnt)->ammo_rockets + xValue);
		return;
	}
	// if(xAid == AID_CELLS)         { xEnt.ammo_cells = xEnt.ammo_cells + xValue; return; }
	if (xAid == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
	{
		xEnt.set (&qfields::ammo_cells, E (xEnt)->ammo_cells + xValue);
		return;
	}
	// if(xAid == AID_LAVA_NAILS)    { xEnt.ammo_lava_nails = xEnt.ammo_lava_nails + xValue; return; }
	if (xAid == G->AID_LAVA_NAILS_)
	{
		xEnt.set (&qfields::ammo_lava_nails, E (xEnt)->ammo_lava_nails + xValue);
		return;
	}
	// if(xAid == AID_MULTI_ROCKETS) { xEnt.ammo_multi_rockets = xEnt.ammo_multi_rockets + xValue; return; }
	if (xAid == G->QVR_HS_RIGHT_HIP_HOLSTER_)
	{
		xEnt.set (&qfields::ammo_multi_rockets, E (xEnt)->ammo_multi_rockets + xValue);
		return;
	}
	// if(xAid == AID_PLASMA)        { xEnt.ammo_plasma = xEnt.ammo_plasma + xValue; return; }
	if (xAid == G->AID_PLASMA_)
	{
		xEnt.set (&qfields::ammo_plasma, E (xEnt)->ammo_plasma + xValue);
		return;
	}
	// ASSERT(FALSE);
	bi::bprint (qstr::assertion_failure_nl_vr_ammoutil_4);
	// }
}

// vr_ammoutil.qc:69
game::Str VR_AmmoUtil_AmmoIdToItemName (float xAid)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AmmoUtil_AmmoIdToItemName);
	// if(xAid == AID_SHELLS)        { return ITEM_NAME_SHELLS; }
	if (xAid == G->TRUE_)
	{
		return game::Str (G->ITEM_NAME_SHELLS_);
	}
	// if(xAid == AID_NAILS)         { return ITEM_NAME_SPIKES; }
	if (xAid == G->VR_ATT_DAGGER_)
	{
		return game::Str (G->ITEM_NAME_SPIKES_);
	}
	// if(xAid == AID_ROCKETS)       { return ITEM_NAME_ROCKETS; }
	if (xAid == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		return game::Str (G->ITEM_NAME_ROCKETS_);
	}
	// if(xAid == AID_CELLS)         { return ITEM_NAME_CELLS; }
	if (xAid == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
	{
		return game::Str (G->ITEM_NAME_CELLS_);
	}
	// if(xAid == AID_LAVA_NAILS)    { return ITEM_NAME_LAVA_SPIKES; }
	if (xAid == G->AID_LAVA_NAILS_)
	{
		return game::Str (G->ITEM_NAME_LAVA_SPIKES_);
	}
	// if(xAid == AID_MULTI_ROCKETS) { return ITEM_NAME_MULTI_ROCKETS; }
	if (xAid == G->QVR_HS_RIGHT_HIP_HOLSTER_)
	{
		return game::Str (G->ITEM_NAME_MULTI_ROCKETS_);
	}
	// if(xAid == AID_PLASMA)        { return ITEM_NAME_PLASMA; }
	if (xAid == G->AID_PLASMA_)
	{
		return game::Str (G->ITEM_NAME_PLASMA_);
	}
	// ASSERT(FALSE);
	bi::bprint (qstr::assertion_failure_nl_vr_ammoutil_5);
	// return NULLSTR;
	return game::Str (I (616));
}

// vr_ammoutil.qc:83
game::Str VR_AmmoUtil_AmmoIdToNetname (float xAid)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AmmoUtil_AmmoIdToNetname);
	// if(xAid == AID_SHELLS)        { return "shells"; }
	if (xAid == G->TRUE_)
	{
		return qstr::shells;
	}
	// if(xAid == AID_NAILS)         { return "nails"; }
	if (xAid == G->VR_ATT_DAGGER_)
	{
		return qstr::nails;
	}
	// if(xAid == AID_ROCKETS)       { return "rockets"; }
	if (xAid == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		return qstr::rockets;
	}
	// if(xAid == AID_CELLS)         { return "cells"; }
	if (xAid == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
	{
		return qstr::cells;
	}
	// if(xAid == AID_LAVA_NAILS)    { return "lava nails"; }
	if (xAid == G->AID_LAVA_NAILS_)
	{
		return qstr::lava_nails;
	}
	// if(xAid == AID_MULTI_ROCKETS) { return "multi rockets"; }
	if (xAid == G->QVR_HS_RIGHT_HIP_HOLSTER_)
	{
		return qstr::multi_rockets;
	}
	// if(xAid == AID_PLASMA)        { return "plasma"; }
	if (xAid == G->AID_PLASMA_)
	{
		return qstr::plasma;
	}
	// ASSERT(FALSE);
	bi::bprint (qstr::assertion_failure_nl_vr_ammoutil_6);
	// return NULLSTR;
	return game::Str (I (616));
}

// vr_ammoutil.qc:97
void VR_AmmoUtil_DelAmmoCountByAmmoId (Ent xEnt, float xAid, float xValue)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AmmoUtil_DelAmmoCountByAmmoId);
	float t0;
	// VR_AmmoUtil_AddAmmoCountByAmmoId(xEnt, xAid, -xValue);
	qc::VR_AmmoUtil_AddAmmoCountByAmmoId (xEnt, xAid, 0.0f - xValue);
	// if(VR_AmmoUtil_GetAmmoCountByAmmoId(xEnt, xAid) < 0)
	t0 = qc::VR_AmmoUtil_GetAmmoCountByAmmoId (xEnt, xAid) < 0.0f;
	if (QI (t0))
	{
		// bprint("ERROR: ammo count less than zero!\n");
		bi::bprint (qstr::error_ammo_count_less_than_zero);
	}
	// }
}

// vr_ammoutil.qc:113
float VR_MaxAmmo (Ent, float xAid)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_MaxAmmo);
	// if(xAid >= AID_SHELLS && xAid <= AID_CELLS && MG3_Campaign()) { return MG3_Capacity(xAid); }
	if (((xAid >= G->TRUE_) && (xAid <= G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)) && qc::MG3_Campaign ())
	{
		return qc::MG3_Capacity (xAid);
	}
	// if(xAid == AID_NAILS || xAid == AID_LAVA_NAILS) { return 200; }
	if ((xAid == G->VR_ATT_DAGGER_) || (xAid == G->AID_LAVA_NAILS_))
	{
		return 200.0f;
	}
	// return 100;
	return 100.0f;
}

// vr_ammoutil.qc:122
float VR_BaseHealth ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_BaseHealth);
	float ternary, t0;
	// if(deathmatch) { return 100; }
	if (G->deathmatch != 0.0f)
	{
		return 100.0f;
	}
	// if(AD_Evil()) { return 50; } // AD support: AD's Evil skill (vr_ad_player.qc)
	t0 = qc::AD_Evil () != 0.0f;
	if (QI (t0))
	{
		return 50.0f;
	}
	// if(MG3_Campaign()) { return MG3_BASE_HEALTH; }
	t0 = qc::MG3_Campaign () != 0.0f;
	if (QI (t0))
	{
		return G->MG3_BASE_HEALTH_;
	}
	// return ((Dopa_Campaign() || MG1_Campaign()) && skill == 3) ? 50 : 100;
	t0 = qc::Dopa_Campaign ();
	if (!(t0 != 0.0f))
	{
		F (OFS_RETURN) = qc::MG1_Campaign ();
	}
	if ((t0 || F (OFS_RETURN)) && (G->skill == 3.0f))
	{
		ternary = 50.0f;
		return ternary;
	}
	ternary = 100.0f;
	return ternary;
}

// vr_ammoutil.qc:131
float VR_MaxHealth (Ent)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_MaxHealth);
	bool t0;
	// if(AD_Evil()) { return 50; } // AD support: AD's Evil skill (vr_ad_player.qc)
	t0 = qc::AD_Evil () != 0.0f;
	if (t0)
	{
		return 50.0f;
	}
	// if(MG3_Campaign()) { return MG3_Capacity(MG3_UPGRADE_HEALTH); }
	t0 = qc::MG3_Campaign () != 0.0f;
	if (t0)
	{
		return qc::MG3_Capacity (G->cVR_OffHand);
	}
	// return VR_BaseHealth();
	return qc::VR_BaseHealth ();
}

// vr_ammoutil.qc:139
float VR_MegaHealthCap (Ent)
{
	const FnFrame frame (fnum::VR_MegaHealthCap);
	float ternary;
	bool t0;
	// if(AD_Evil()) { return 100; } // AD support: AD's Evil skill: megahealth to 100 (vr_ad_player.qc)
	t0 = qc::AD_Evil () != 0.0f;
	if (t0)
	{
		return 100.0f;
	}
	// return MG3_Campaign() ? 500 : 250;
	t0 = qc::MG3_Campaign () != 0.0f;
	if (t0)
	{
		ternary = 500.0f;
		return ternary;
	}
	ternary = 250.0f;
	return ternary;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_AmmoUtil_AmmoIdToItemId ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AmmoUtil_AmmoIdToItemId (F (OFS_PARM0));
}
void VR_AmmoUtil_GetAmmoCountByAmmoId ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AmmoUtil_GetAmmoCountByAmmoId (Ent (I (OFS_PARM0)), F (OFS_PARM1));
}
void VR_AmmoUtil_SetAmmoCountByAmmoId ()
{
	float* const qg = qcvm->globals;
	qc::VR_AmmoUtil_SetAmmoCountByAmmoId (Ent (I (OFS_PARM0)), F (OFS_PARM1), F (OFS_PARM2));
	QCPP_DONEG ();
}
void VR_AmmoUtil_AddAmmoCountByAmmoId ()
{
	float* const qg = qcvm->globals;
	qc::VR_AmmoUtil_AddAmmoCountByAmmoId (Ent (I (OFS_PARM0)), F (OFS_PARM1), F (OFS_PARM2));
	QCPP_DONEG ();
}
void VR_AmmoUtil_AmmoIdToItemName ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_AmmoUtil_AmmoIdToItemName (F (OFS_PARM0)).id ();
}
void VR_AmmoUtil_AmmoIdToNetname ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_AmmoUtil_AmmoIdToNetname (F (OFS_PARM0)).id ();
}
void VR_AmmoUtil_DelAmmoCountByAmmoId ()
{
	float* const qg = qcvm->globals;
	qc::VR_AmmoUtil_DelAmmoCountByAmmoId (Ent (I (OFS_PARM0)), F (OFS_PARM1), F (OFS_PARM2));
	QCPP_DONEG ();
}
void VR_MaxAmmo ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_MaxAmmo (Ent (I (OFS_PARM0)), F (OFS_PARM1));
}
void VR_BaseHealth ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_BaseHealth ();
}
void VR_MaxHealth ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_MaxHealth (Ent (I (OFS_PARM0)));
}
void VR_MegaHealthCap ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_MegaHealthCap (Ent (I (OFS_PARM0)));
}
} // namespace qct
