// vr_itemutil.cpp -- the game code of QuakeC's vr_itemutil.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/vr.h"
#include "decls/vr_util.h"
#include "gview/vr_itemutil.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace g
{
constexpr int vr_itemutil_flag = 5548;
constexpr int vr_itemutil_category = 5610;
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
constexpr int VR_ItemUtil_Impl_PrintInvalidItemId = 911;
constexpr int VR_ItemUtil_Impl_PrintInvalidItemCategory = 912;
constexpr int VR_ItemUtil_Impl_ItemIdToFlag = 913;
constexpr int VR_ItemUtil_ItemIdToItemCategory = 914;
constexpr int VR_ItemUtil_EntHasItem = 915;
constexpr int VR_ItemUtil_EntSetItem = 916;
constexpr int VR_ItemUtil_EntAddItem = 917;
constexpr int VR_ItemUtil_EntDelItem = 918;
constexpr int VR_ItemUtil_EntClearItems = 919;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm c60 {54072}; // "`"
constexpr game::StrImm invalid_item_category_for_item {54075}; // "`: invalid item category for item '"
constexpr game::StrImm invalid_item_id {54073}; // "`: invalid item id '"
constexpr game::StrImm nl {54074}; // "'\n"
constexpr game::StrImm vr_itemutil_enthasitem {54080}; // "VR_ItemUtil_EntHasItem"
constexpr game::StrImm vr_itemutil_entsetitem {54081}; // "VR_ItemUtil_EntSetItem"
constexpr game::StrImm vr_itemutil_impl_itemidtoflag {54076}; // "VR_ItemUtil_Impl_ItemIdToFlag"
constexpr game::StrImm vr_itemutil_itemidtoitemcategory {54078}; // "VR_ItemUtil_ItemIdToItemCategory"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{


// vr_itemutil.qc:9
void VR_ItemUtil_Impl_PrintInvalidItemId (Str xFnName, float xItemId)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ItemUtil_Impl_PrintInvalidItemId);
	// bprint("`");
	// bprint(xFnName);
	// bprint("`: invalid item id '");
	// bprint(ftos(xItemId));
	// bprint("'\n");
	game::bprint (qstr::c60, xFnName, qstr::invalid_item_id, xItemId, qstr::nl);
	// }
}

// vr_itemutil.qc:18
void VR_ItemUtil_Impl_PrintInvalidItemCategory (Str xFnName, float xItemId)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ItemUtil_Impl_PrintInvalidItemCategory);
	// bprint("`");
	// bprint(xFnName);
	// bprint("`: invalid item category for item '");
	// bprint(ftos(xItemId));
	// bprint("'\n");
	game::bprint (qstr::c60, xFnName, qstr::invalid_item_category_for_item, xItemId, qstr::nl);
	// }
}

// vr_itemutil.qc:161
float VR_ItemUtil_Impl_ItemIdToFlag (float xItemId)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ItemUtil_Impl_ItemIdToFlag);
	// if(xItemId < IID_ARMOR1 || xItemId > IID_LAST)
	if ((xItemId < qk::IID_ARMOR1) || (xItemId > qk::IID_LAST))
	{
		// VR_ItemUtil_Impl_PrintInvalidItemId("VR_ItemUtil_Impl_ItemIdToFlag", xItemId);
		qc::VR_ItemUtil_Impl_PrintInvalidItemId (qstr::vr_itemutil_impl_itemidtoflag, xItemId);
		// return 0;
		return 0.0f;
	}
	// return vr_itemutil_flag[xItemId];
	return game::at (G->vr_itemutil_flag, xItemId);
}

// vr_itemutil.qc:178
float VR_ItemUtil_ItemIdToItemCategory (float xItemId)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ItemUtil_ItemIdToItemCategory);
	// if(xItemId < IID_ARMOR1 || xItemId > IID_LAST)
	if ((xItemId < qk::IID_ARMOR1) || (xItemId > qk::IID_LAST))
	{
		// VR_ItemUtil_Impl_PrintInvalidItemId("VR_ItemUtil_ItemIdToItemCategory", xItemId);
		qc::VR_ItemUtil_Impl_PrintInvalidItemId (qstr::vr_itemutil_itemidtoitemcategory, xItemId);
		// return IID_CATEGORY_INVALID;
		return 0.0f;
	}
	// return vr_itemutil_category[xItemId];
	return game::at (G->vr_itemutil_category, xItemId);
}

// vr_itemutil.qc:188
float VR_ItemUtil_EntHasItem (Ent xEnt, float xItemId)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ItemUtil_EntHasItem);
	float itemCategory, itemFlag, t6;
	// if(!VR_Pack_ItemAvailable(xItemId)) { return FALSE; }
	t6 = qc::VR_Pack_ItemAvailable (xItemId);
	if (!QI (t6))
	{
		return 0.0f;
	}
	// itemCategory = VR_ItemUtil_ItemIdToItemCategory(xItemId);
	itemCategory = qc::VR_ItemUtil_ItemIdToItemCategory (xItemId);
	// itemFlag = VR_ItemUtil_Impl_ItemIdToFlag(xItemId);
	itemFlag = qc::VR_ItemUtil_Impl_ItemIdToFlag (xItemId);
	// if(itemCategory == IID_CATEGORY_ITEMS)
	if (itemCategory == qk::IID_CATEGORY_ITEMS)
	{
		// return VRHasBit(xEnt.items, itemFlag);
		return !(!(float)((int)E (xEnt)->items & (int)itemFlag));
	}
	// if(itemCategory == IID_CATEGORY_HIPNOTIC_ITEMS)
	if (itemCategory == qk::IID_CATEGORY_HIPNOTIC_ITEMS)
	{
		// return VRHasBit(xEnt.hipnotic_items, itemFlag);
		return !(!(float)((int)E (xEnt)->hipnotic_items & (int)itemFlag));
	}
	// if(itemCategory == IID_CATEGORY_ROGUE_ITEMS)
	if (itemCategory == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		// return VRHasBit(xEnt.rogue_items, itemFlag);
		return !(!(float)((int)E (xEnt)->rogue_items & (int)itemFlag));
	}
	// xItemId);
	qc::VR_ItemUtil_Impl_PrintInvalidItemCategory (qstr::vr_itemutil_enthasitem, xItemId);
	// return FALSE;
	return 0.0f;
}

// vr_itemutil.qc:217
void VR_ItemUtil_EntSetItem (Ent xEnt, float xItemId, float xOwned)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ItemUtil_EntSetItem);
	float itemCategory, itemFlag, t0;
	// if(xOwned && !VR_Pack_ItemAvailable(xItemId)) { return; }
	t0 = xOwned != 0.0f;
	if (QI (t0))
	{
		t0 = !qc::VR_Pack_ItemAvailable (xItemId);
	}
	if (xOwned && t0)
	{
		return;
	}
	// itemCategory = VR_ItemUtil_ItemIdToItemCategory(xItemId);
	itemCategory = qc::VR_ItemUtil_ItemIdToItemCategory (xItemId);
	// itemFlag = VR_ItemUtil_Impl_ItemIdToFlag(xItemId);
	itemFlag = qc::VR_ItemUtil_Impl_ItemIdToFlag (xItemId);
	// if(itemCategory == IID_CATEGORY_ITEMS)
	if (itemCategory == qk::IID_CATEGORY_ITEMS)
	{
		// xEnt.items = VRSetBit(xEnt.items, itemFlag, xOwned);
		xEnt.set (&qfields::items, qc::VRSetBit (E (xEnt)->items, itemFlag, xOwned));
		// return;
		return;
	}
	// if(itemCategory == IID_CATEGORY_HIPNOTIC_ITEMS)
	if (itemCategory == qk::IID_CATEGORY_HIPNOTIC_ITEMS)
	{
		// xEnt.hipnotic_items = VRSetBit(xEnt.hipnotic_items, itemFlag, xOwned);
		xEnt.set (&qfields::hipnotic_items, qc::VRSetBit (E (xEnt)->hipnotic_items, itemFlag, xOwned));
		// return;
		return;
	}
	// if(itemCategory == IID_CATEGORY_ROGUE_ITEMS)
	if (itemCategory == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		// xEnt.rogue_items = VRSetBit(xEnt.rogue_items, itemFlag, xOwned);
		xEnt.set (&qfields::rogue_items, qc::VRSetBit (E (xEnt)->rogue_items, itemFlag, xOwned));
		// return;
		return;
	}
	// xItemId);
	qc::VR_ItemUtil_Impl_PrintInvalidItemCategory (qstr::vr_itemutil_entsetitem, xItemId);
	// }
}

// vr_itemutil.qc:246
void VR_ItemUtil_EntAddItem (Ent xEnt, float xItemId)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ItemUtil_EntAddItem);
	// VR_ItemUtil_EntSetItem(xEnt, xItemId, TRUE);
	qc::VR_ItemUtil_EntSetItem (xEnt, xItemId, 1.0f);
	// }
}

// vr_itemutil.qc:251
void VR_ItemUtil_EntDelItem (Ent xEnt, float xItemId)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ItemUtil_EntDelItem);
	// VR_ItemUtil_EntSetItem(xEnt, xItemId, FALSE);
	qc::VR_ItemUtil_EntSetItem (xEnt, xItemId, 0.0f);
	// }
}

// vr_itemutil.qc:256
void VR_ItemUtil_EntClearItems (Ent xEnt)
{
	const FnFrame frame (fnum::VR_ItemUtil_EntClearItems);
	// xEnt.items = 0;
	xEnt.set (&qfields::items, 0.0f);
	// xEnt.hipnotic_items = 0;
	xEnt.set (&qfields::hipnotic_items, 0.0f);
	// xEnt.rogue_items = 0;
	xEnt.set (&qfields::rogue_items, 0.0f);
	// }
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_ItemUtil_Impl_PrintInvalidItemId ()
{
	float* const qg = qcvm->globals;
	qc::VR_ItemUtil_Impl_PrintInvalidItemId (Str (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void VR_ItemUtil_Impl_PrintInvalidItemCategory ()
{
	float* const qg = qcvm->globals;
	qc::VR_ItemUtil_Impl_PrintInvalidItemCategory (Str (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void VR_ItemUtil_Impl_ItemIdToFlag ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_ItemUtil_Impl_ItemIdToFlag (F (OFS_PARM0));
}
void VR_ItemUtil_ItemIdToItemCategory ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_ItemUtil_ItemIdToItemCategory (F (OFS_PARM0));
}
void VR_ItemUtil_EntHasItem ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_ItemUtil_EntHasItem (Ent (I (OFS_PARM0)), F (OFS_PARM1));
}
void VR_ItemUtil_EntSetItem ()
{
	float* const qg = qcvm->globals;
	qc::VR_ItemUtil_EntSetItem (Ent (I (OFS_PARM0)), F (OFS_PARM1), F (OFS_PARM2));
	QCPP_DONEG ();
}
void VR_ItemUtil_EntAddItem ()
{
	float* const qg = qcvm->globals;
	qc::VR_ItemUtil_EntAddItem (Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void VR_ItemUtil_EntDelItem ()
{
	float* const qg = qcvm->globals;
	qc::VR_ItemUtil_EntDelItem (Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void VR_ItemUtil_EntClearItems ()
{
	float* const qg = qcvm->globals;
	qc::VR_ItemUtil_EntClearItems (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
} // namespace qct
