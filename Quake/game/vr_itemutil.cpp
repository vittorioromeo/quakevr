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
	QCPP_FN (VR_ItemUtil_Impl_PrintInvalidItemId);
	game::bprint (QS ("`"), xFnName, QS ("`: invalid item id '"), xItemId, QS ("'\n"));
}

// vr_itemutil.qc:18
void VR_ItemUtil_Impl_PrintInvalidItemCategory (Str xFnName, float xItemId)
{
	QCPP_FN (VR_ItemUtil_Impl_PrintInvalidItemCategory);
	game::bprint (QS ("`"), xFnName, QS ("`: invalid item category for item '"), xItemId, QS ("'\n"));
}

// vr_itemutil.qc:161
float VR_ItemUtil_Impl_ItemIdToFlag (float xItemId)
{
	QCPP_FN (VR_ItemUtil_Impl_ItemIdToFlag);
	if ((xItemId < qk::IID_ARMOR1) || (xItemId > qk::IID_LAST))
	{
		qc::VR_ItemUtil_Impl_PrintInvalidItemId (QS ("VR_ItemUtil_Impl_ItemIdToFlag"), xItemId);
		return 0.0f;
	}
	return game::at (G->vr_itemutil_flag, xItemId);
}

// vr_itemutil.qc:178
float VR_ItemUtil_ItemIdToItemCategory (float xItemId)
{
	QCPP_FN (VR_ItemUtil_ItemIdToItemCategory);
	if ((xItemId < qk::IID_ARMOR1) || (xItemId > qk::IID_LAST))
	{
		qc::VR_ItemUtil_Impl_PrintInvalidItemId (QS ("VR_ItemUtil_ItemIdToItemCategory"), xItemId);
		// return IID_CATEGORY_INVALID;
		return 0.0f;
	}
	return game::at (G->vr_itemutil_category, xItemId);
}

// vr_itemutil.qc:188
float VR_ItemUtil_EntHasItem (Ent xEnt, float xItemId)
{
	QCPP_FN (VR_ItemUtil_EntHasItem);
	if (!QI (qc::VR_Pack_ItemAvailable (xItemId)))
	{
		return 0.0f;
	}
	float itemCategory = qc::VR_ItemUtil_ItemIdToItemCategory (xItemId);
	float itemFlag = qc::VR_ItemUtil_Impl_ItemIdToFlag (xItemId);
	if (itemCategory == qk::IID_CATEGORY_ITEMS)
	{
		return !(!(float)((int)E (xEnt)->items & (int)itemFlag));
	}
	if (itemCategory == qk::IID_CATEGORY_HIPNOTIC_ITEMS)
	{
		return !(!(float)((int)E (xEnt)->hipnotic_items & (int)itemFlag));
	}
	if (itemCategory == qk::IID_CATEGORY_ROGUE_ITEMS)
	{
		return !(!(float)((int)E (xEnt)->rogue_items & (int)itemFlag));
	}
	qc::VR_ItemUtil_Impl_PrintInvalidItemCategory (QS ("VR_ItemUtil_EntHasItem"), xItemId);
	return 0.0f;
}

// vr_itemutil.qc:217
void VR_ItemUtil_EntSetItem (Ent xEnt, float xItemId, float xOwned)
{
	QCPP_FN (VR_ItemUtil_EntSetItem);
	if (xOwned && !qc::VR_Pack_ItemAvailable (xItemId))
	{
		return;
	}
	float itemCategory = qc::VR_ItemUtil_ItemIdToItemCategory (xItemId);
	float itemFlag = qc::VR_ItemUtil_Impl_ItemIdToFlag (xItemId);
	if (itemCategory == qk::IID_CATEGORY_ITEMS)
	{
		xEnt.set (&qfields::items, qc::VRSetBit (E (xEnt)->items, itemFlag, xOwned));
		return;
	}
	if (itemCategory == qk::IID_CATEGORY_HIPNOTIC_ITEMS)
	{
		xEnt.set (&qfields::hipnotic_items, qc::VRSetBit (E (xEnt)->hipnotic_items, itemFlag, xOwned));
		return;
	}
	if (itemCategory == qk::IID_CATEGORY_ROGUE_ITEMS)
	{
		xEnt.set (&qfields::rogue_items, qc::VRSetBit (E (xEnt)->rogue_items, itemFlag, xOwned));
		return;
	}
	qc::VR_ItemUtil_Impl_PrintInvalidItemCategory (QS ("VR_ItemUtil_EntSetItem"), xItemId);
}

// vr_itemutil.qc:246
void VR_ItemUtil_EntAddItem (Ent xEnt, float xItemId)
{
	QCPP_FN (VR_ItemUtil_EntAddItem);
	qc::VR_ItemUtil_EntSetItem (xEnt, xItemId, 1.0f);
}

// vr_itemutil.qc:251
void VR_ItemUtil_EntDelItem (Ent xEnt, float xItemId)
{
	QCPP_FN (VR_ItemUtil_EntDelItem);
	qc::VR_ItemUtil_EntSetItem (xEnt, xItemId, 0.0f);
}

// vr_itemutil.qc:256
void VR_ItemUtil_EntClearItems (Ent xEnt)
{
	const FnFrame frame (fnum::VR_ItemUtil_EntClearItems);
	xEnt.set (&qfields::items, 0.0f);
	xEnt.set (&qfields::hipnotic_items, 0.0f);
	xEnt.set (&qfields::rogue_items, 0.0f);
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
