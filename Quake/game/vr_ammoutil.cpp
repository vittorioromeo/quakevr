// vr_ammoutil.cpp -- the game code of QuakeC's vr_ammoutil.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/vr.h"
#include "decls/vr_ad.h"
#include "decls/vr_mg.h"
#include "decls/vr_mg3.h"
#include "gview/vr_ammoutil.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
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
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// vr_ammoutil.qc:9
float VR_AmmoUtil_AmmoIdToItemId (float xAid)
{
	QCPP_FN (VR_AmmoUtil_AmmoIdToItemId);
	if (xAid == qk::AID_SHELLS)
	{
		return qk::IID_SHELLS;
	}
	if (xAid == qk::AID_NAILS)
	{
		return qk::IID_NAILS;
	}
	if (xAid == qk::AID_ROCKETS)
	{
		return qk::IID_ROCKETS;
	}
	if (xAid == qk::AID_CELLS)
	{
		return qk::IID_CELLS;
	}
	if (xAid == qk::AID_LAVA_NAILS)
	{
		return qk::IID_LAVA_NAILS;
	}
	if (xAid == qk::AID_MULTI_ROCKETS)
	{
		return qk::IID_MULTI_ROCKETS;
	}
	if (xAid == qk::AID_PLASMA)
	{
		return qk::IID_PLASMA_AMMO;
	}
	bi::bprint (QS ("Assertion failure!\n'VR_AmmoUtil_AmmoIdToItemId' at 18\nExpression is false: 'FALSE'\n"));
	return 0.0f;
}

// vr_ammoutil.qc:23
float VR_AmmoUtil_GetAmmoCountByAmmoId (Ent xEnt, float xAid)
{
	QCPP_FN (VR_AmmoUtil_GetAmmoCountByAmmoId);
	if (!QI (qc::VR_Pack_AmmoAvailable (xAid)))
	{
		return 0.0f;
	}
	if (xAid == qk::AID_SHELLS)
	{
		return E (xEnt)->ammo_shells;
	}
	if (xAid == qk::AID_NAILS)
	{
		return E (xEnt)->ammo_nails;
	}
	if (xAid == qk::AID_ROCKETS)
	{
		return E (xEnt)->ammo_rockets;
	}
	if (xAid == qk::AID_CELLS)
	{
		return E (xEnt)->ammo_cells;
	}
	if (xAid == qk::AID_LAVA_NAILS)
	{
		return E (xEnt)->ammo_lava_nails;
	}
	if (xAid == qk::AID_MULTI_ROCKETS)
	{
		return E (xEnt)->ammo_multi_rockets;
	}
	if (xAid == qk::AID_PLASMA)
	{
		return E (xEnt)->ammo_plasma;
	}
	bi::bprint (QS ("Assertion failure!\n'VR_AmmoUtil_GetAmmoCountByAmmoId' at 34\nExpression is false: 'FALSE'\n"));
	return 0.0f;
}

// vr_ammoutil.qc:39
void VR_AmmoUtil_SetAmmoCountByAmmoId (Ent xEnt, float xAid, float xValue)
{
	QCPP_FN (VR_AmmoUtil_SetAmmoCountByAmmoId);
	if (!QI (qc::VR_Pack_AmmoAvailable (xAid)))
	{
		return;
	}
	if (xAid == qk::AID_SHELLS)
	{
		xEnt.set (&qfields::ammo_shells, xValue);
		return;
	}
	if (xAid == qk::AID_NAILS)
	{
		xEnt.set (&qfields::ammo_nails, xValue);
		return;
	}
	if (xAid == qk::AID_ROCKETS)
	{
		xEnt.set (&qfields::ammo_rockets, xValue);
		return;
	}
	if (xAid == qk::AID_CELLS)
	{
		xEnt.set (&qfields::ammo_cells, xValue);
		return;
	}
	if (xAid == qk::AID_LAVA_NAILS)
	{
		xEnt.set (&qfields::ammo_lava_nails, xValue);
		return;
	}
	if (xAid == qk::AID_MULTI_ROCKETS)
	{
		xEnt.set (&qfields::ammo_multi_rockets, xValue);
		return;
	}
	if (xAid == qk::AID_PLASMA)
	{
		xEnt.set (&qfields::ammo_plasma, xValue);
		return;
	}
	bi::bprint (QS ("Assertion failure!\n'VR_AmmoUtil_SetAmmoCountByAmmoId' at 50\nExpression is false: 'FALSE'\n"));
}

// vr_ammoutil.qc:54
void VR_AmmoUtil_AddAmmoCountByAmmoId (Ent xEnt, float xAid, float xValue)
{
	QCPP_FN (VR_AmmoUtil_AddAmmoCountByAmmoId);
	if (!QI (qc::VR_Pack_AmmoAvailable (xAid)))
	{
		return;
	}
	if (xAid == qk::AID_SHELLS)
	{
		xEnt.set (&qfields::ammo_shells, E (xEnt)->ammo_shells + xValue);
		return;
	}
	if (xAid == qk::AID_NAILS)
	{
		xEnt.set (&qfields::ammo_nails, E (xEnt)->ammo_nails + xValue);
		return;
	}
	if (xAid == qk::AID_ROCKETS)
	{
		xEnt.set (&qfields::ammo_rockets, E (xEnt)->ammo_rockets + xValue);
		return;
	}
	if (xAid == qk::AID_CELLS)
	{
		xEnt.set (&qfields::ammo_cells, E (xEnt)->ammo_cells + xValue);
		return;
	}
	if (xAid == qk::AID_LAVA_NAILS)
	{
		xEnt.set (&qfields::ammo_lava_nails, E (xEnt)->ammo_lava_nails + xValue);
		return;
	}
	if (xAid == qk::AID_MULTI_ROCKETS)
	{
		xEnt.set (&qfields::ammo_multi_rockets, E (xEnt)->ammo_multi_rockets + xValue);
		return;
	}
	if (xAid == qk::AID_PLASMA)
	{
		xEnt.set (&qfields::ammo_plasma, E (xEnt)->ammo_plasma + xValue);
		return;
	}
	bi::bprint (QS ("Assertion failure!\n'VR_AmmoUtil_AddAmmoCountByAmmoId' at 65\nExpression is false: 'FALSE'\n"));
}

// vr_ammoutil.qc:69
game::Str VR_AmmoUtil_AmmoIdToItemName (float xAid)
{
	QCPP_FN (VR_AmmoUtil_AmmoIdToItemName);
	// if(xAid == AID_SHELLS)        { return ITEM_NAME_SHELLS; }
	if (xAid == qk::AID_SHELLS)
	{
		return game::Str (G->ITEM_NAME_SHELLS_);
	}
	// if(xAid == AID_NAILS)         { return ITEM_NAME_SPIKES; }
	if (xAid == qk::AID_NAILS)
	{
		return game::Str (G->ITEM_NAME_SPIKES_);
	}
	// if(xAid == AID_ROCKETS)       { return ITEM_NAME_ROCKETS; }
	if (xAid == qk::AID_ROCKETS)
	{
		return game::Str (G->ITEM_NAME_ROCKETS_);
	}
	// if(xAid == AID_CELLS)         { return ITEM_NAME_CELLS; }
	if (xAid == qk::AID_CELLS)
	{
		return game::Str (G->ITEM_NAME_CELLS_);
	}
	// if(xAid == AID_LAVA_NAILS)    { return ITEM_NAME_LAVA_SPIKES; }
	if (xAid == qk::AID_LAVA_NAILS)
	{
		return game::Str (G->ITEM_NAME_LAVA_SPIKES_);
	}
	// if(xAid == AID_MULTI_ROCKETS) { return ITEM_NAME_MULTI_ROCKETS; }
	if (xAid == qk::AID_MULTI_ROCKETS)
	{
		return game::Str (G->ITEM_NAME_MULTI_ROCKETS_);
	}
	// if(xAid == AID_PLASMA)        { return ITEM_NAME_PLASMA; }
	if (xAid == qk::AID_PLASMA)
	{
		return game::Str (G->ITEM_NAME_PLASMA_);
	}
	bi::bprint (QS ("Assertion failure!\n'VR_AmmoUtil_AmmoIdToItemName' at 78\nExpression is false: 'FALSE'\n"));
	return game::Str (I (616));
}

// vr_ammoutil.qc:83
game::Str VR_AmmoUtil_AmmoIdToNetname (float xAid)
{
	QCPP_FN (VR_AmmoUtil_AmmoIdToNetname);
	if (xAid == qk::AID_SHELLS)
	{
		return QS ("shells");
	}
	if (xAid == qk::AID_NAILS)
	{
		return QS ("nails");
	}
	if (xAid == qk::AID_ROCKETS)
	{
		return QS ("rockets");
	}
	if (xAid == qk::AID_CELLS)
	{
		return QS ("cells");
	}
	if (xAid == qk::AID_LAVA_NAILS)
	{
		return QS ("lava nails");
	}
	if (xAid == qk::AID_MULTI_ROCKETS)
	{
		return QS ("multi rockets");
	}
	if (xAid == qk::AID_PLASMA)
	{
		return QS ("plasma");
	}
	bi::bprint (QS ("Assertion failure!\n'VR_AmmoUtil_AmmoIdToNetname' at 92\nExpression is false: 'FALSE'\n"));
	return game::Str (I (616));
}

// vr_ammoutil.qc:97
void VR_AmmoUtil_DelAmmoCountByAmmoId (Ent xEnt, float xAid, float xValue)
{
	QCPP_FN (VR_AmmoUtil_DelAmmoCountByAmmoId);
	qc::VR_AmmoUtil_AddAmmoCountByAmmoId (xEnt, xAid, 0.0f - xValue);
	if (qc::VR_AmmoUtil_GetAmmoCountByAmmoId (xEnt, xAid) < 0.0f)
	{
		bi::bprint (QS ("ERROR: ammo count less than zero!\n"));
	}
}

// vr_ammoutil.qc:113
float VR_MaxAmmo (Ent, float xAid)
{
	QCPP_FN (VR_MaxAmmo);
	if (((xAid >= qk::AID_SHELLS) && (xAid <= qk::AID_CELLS)) && qc::MG3_Campaign ())
	{
		return qc::MG3_Capacity (xAid);
	}
	if ((xAid == qk::AID_NAILS) || (xAid == qk::AID_LAVA_NAILS))
	{
		return 200.0f;
	}
	return 100.0f;
}

// vr_ammoutil.qc:122
float VR_BaseHealth ()
{
	QCPP_FN (VR_BaseHealth);
	if (G->deathmatch != 0.0f)
	{
		return 100.0f;
	}
	// AD support: AD's Evil skill (vr_ad_player.qc)
	if (qc::AD_Evil () != 0.0f)
	{
		return 50.0f;
	}
	if (qc::MG3_Campaign () != 0.0f)
	{
		return qk::MG3_BASE_HEALTH;
	}
	float t0 = qc::Dopa_Campaign ();
	if (!(t0 != 0.0f))
	{
		F (OFS_RETURN) = qc::MG1_Campaign ();
	}
	if ((t0 || F (OFS_RETURN)) && (G->skill == 3.0f))
	{
		return 50.0f;
	}
	return 100.0f;
}

// vr_ammoutil.qc:131
float VR_MaxHealth (Ent)
{
	QCPP_FN (VR_MaxHealth);
	// AD support: AD's Evil skill (vr_ad_player.qc)
	if (qc::AD_Evil () != 0.0f)
	{
		return 50.0f;
	}
	if (qc::MG3_Campaign () != 0.0f)
	{
		return qc::MG3_Capacity (qk::MG3_UPGRADE_HEALTH);
	}
	return qc::VR_BaseHealth ();
}

// vr_ammoutil.qc:139
float VR_MegaHealthCap (Ent)
{
	const FnFrame frame (fnum::VR_MegaHealthCap);
	float ternary;
	// AD support: AD's Evil skill: megahealth to 100 (vr_ad_player.qc)
	if (qc::AD_Evil () != 0.0f)
	{
		return 100.0f;
	}
	if (qc::MG3_Campaign () != 0.0f)
	{
		ternary = 500.0f;
		return ternary;
	}
	ternary = 250.0f;
	return ternary;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
