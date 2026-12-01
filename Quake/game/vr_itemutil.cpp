// vr_itemutil.cpp -- the game code of QuakeC's vr_itemutil.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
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
constexpr game::StrImm bounds_check_failed_0_g_g {76598}; // "bounds check failed (0 <= %g < %g is false)\n"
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

// vr_itemutil.qc:29
void ArrayGet_vr_itemutil_flag (float __indexg)
{
	QCPP_ENTERF (24780);
	// {
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 32.0f)
		{
			if (__indexg < 16.0f)
			{
				if (__indexg < 8.0f)
				{
					if (__indexg < 4.0f)
					{
						if (__indexg < 1.0f)
						{
							QCPP_RETURNG (g::vr_itemutil_flag);
							return;
						}
						if (__indexg < 2.0f)
						{
							QCPP_RETURNG (g::vr_itemutil_flag + 1);
							return;
						}
						if (__indexg < 3.0f)
						{
							QCPP_RETURNG (g::vr_itemutil_flag + 2);
							return;
						}
					}
					if (__indexg < 4.0f)
					{
						QCPP_RETURNG (g::vr_itemutil_flag + 3);
						return;
					}
					if (__indexg < 5.0f)
					{
						QCPP_RETURNG (g::vr_itemutil_flag + 4);
						return;
					}
					if (__indexg < 6.0f)
					{
						QCPP_RETURNG (g::vr_itemutil_flag + 5);
						return;
					}
					if (__indexg < 7.0f)
					{
						QCPP_RETURNG (g::vr_itemutil_flag + 6);
						return;
					}
				}
				if (__indexg < 12.0f)
				{
					if (__indexg < 8.0f)
					{
						QCPP_RETURNG (g::vr_itemutil_flag + 7);
						return;
					}
					if (__indexg < 9.0f)
					{
						QCPP_RETURNG (g::vr_itemutil_flag + 8);
						return;
					}
					if (__indexg < 10.0f)
					{
						QCPP_RETURNG (g::vr_itemutil_flag + 9);
						return;
					}
					if (__indexg < 11.0f)
					{
						QCPP_RETURNG (g::vr_itemutil_flag + 10);
						return;
					}
				}
				if (__indexg < 12.0f)
				{
					QCPP_RETURNG (g::vr_itemutil_flag + 11);
					return;
				}
				if (__indexg < 13.0f)
				{
					QCPP_RETURNG (g::vr_itemutil_flag + 12);
					return;
				}
				if (__indexg < 14.0f)
				{
					QCPP_RETURNG (g::vr_itemutil_flag + 13);
					return;
				}
				if (__indexg < 15.0f)
				{
					QCPP_RETURNG (g::vr_itemutil_flag + 14);
					return;
				}
			}
			if (__indexg < 24.0f)
			{
				if (__indexg < 20.0f)
				{
					if (__indexg < 16.0f)
					{
						QCPP_RETURNG (g::vr_itemutil_flag + 15);
						return;
					}
					if (__indexg < 17.0f)
					{
						QCPP_RETURNG (g::vr_itemutil_flag + 16);
						return;
					}
					if (__indexg < 18.0f)
					{
						QCPP_RETURNG (g::vr_itemutil_flag + 17);
						return;
					}
					if (__indexg < 19.0f)
					{
						QCPP_RETURNG (g::vr_itemutil_flag + 18);
						return;
					}
				}
				if (__indexg < 20.0f)
				{
					QCPP_RETURNG (g::vr_itemutil_flag + 19);
					return;
				}
				if (__indexg < 21.0f)
				{
					QCPP_RETURNG (g::vr_itemutil_flag + 20);
					return;
				}
				if (__indexg < 22.0f)
				{
					QCPP_RETURNG (g::vr_itemutil_flag + 21);
					return;
				}
				if (__indexg < 23.0f)
				{
					QCPP_RETURNG (g::vr_itemutil_flag + 22);
					return;
				}
			}
			if (__indexg < 28.0f)
			{
				if (__indexg < 24.0f)
				{
					QCPP_RETURNG (g::vr_itemutil_flag + 23);
					return;
				}
				if (__indexg < 25.0f)
				{
					QCPP_RETURNG (g::vr_itemutil_flag + 24);
					return;
				}
				if (__indexg < 26.0f)
				{
					QCPP_RETURNG (g::vr_itemutil_flag + 25);
					return;
				}
				if (__indexg < 27.0f)
				{
					QCPP_RETURNG (g::vr_itemutil_flag + 26);
					return;
				}
			}
			if (__indexg < 28.0f)
			{
				QCPP_RETURNG (g::vr_itemutil_flag + 27);
				return;
			}
			if (__indexg < 29.0f)
			{
				QCPP_RETURNG (g::vr_itemutil_flag + 28);
				return;
			}
			if (__indexg < 30.0f)
			{
				QCPP_RETURNG (g::vr_itemutil_flag + 29);
				return;
			}
			if (__indexg < 31.0f)
			{
				QCPP_RETURNG (g::vr_itemutil_flag + 30);
				return;
			}
		}
		if (__indexg < 47.0f)
		{
			if (__indexg < 39.0f)
			{
				if (__indexg < 35.0f)
				{
					if (__indexg < 32.0f)
					{
						QCPP_RETURNG (g::vr_itemutil_flag + 31);
						return;
					}
					if (__indexg < 33.0f)
					{
						QCPP_RETURNG (g::vr_itemutil_flag + 32);
						return;
					}
					if (__indexg < 34.0f)
					{
						QCPP_RETURNG (g::vr_itemutil_flag + 33);
						return;
					}
				}
				if (__indexg < 35.0f)
				{
					QCPP_RETURNG (g::vr_itemutil_flag + 34);
					return;
				}
				if (__indexg < 36.0f)
				{
					QCPP_RETURNG (g::vr_itemutil_flag + 35);
					return;
				}
				if (__indexg < 37.0f)
				{
					QCPP_RETURNG (g::vr_itemutil_flag + 36);
					return;
				}
				if (__indexg < 38.0f)
				{
					QCPP_RETURNG (g::vr_itemutil_flag + 37);
					return;
				}
			}
			if (__indexg < 43.0f)
			{
				if (__indexg < 39.0f)
				{
					QCPP_RETURNG (g::vr_itemutil_flag + 38);
					return;
				}
				if (__indexg < 40.0f)
				{
					QCPP_RETURNG (g::vr_itemutil_flag + 39);
					return;
				}
				if (__indexg < 41.0f)
				{
					QCPP_RETURNG (g::vr_itemutil_flag + 40);
					return;
				}
				if (__indexg < 42.0f)
				{
					QCPP_RETURNG (g::vr_itemutil_flag + 41);
					return;
				}
			}
			if (__indexg < 43.0f)
			{
				QCPP_RETURNG (g::vr_itemutil_flag + 42);
				return;
			}
			if (__indexg < 44.0f)
			{
				QCPP_RETURNG (g::vr_itemutil_flag + 43);
				return;
			}
			if (__indexg < 45.0f)
			{
				QCPP_RETURNG (g::vr_itemutil_flag + 44);
				return;
			}
			if (__indexg < 46.0f)
			{
				QCPP_RETURNG (g::vr_itemutil_flag + 45);
				return;
			}
		}
		if (__indexg < 55.0f)
		{
			if (__indexg < 51.0f)
			{
				if (__indexg < 47.0f)
				{
					QCPP_RETURNG (g::vr_itemutil_flag + 46);
					return;
				}
				if (__indexg < 48.0f)
				{
					QCPP_RETURNG (g::vr_itemutil_flag + 47);
					return;
				}
				if (__indexg < 49.0f)
				{
					QCPP_RETURNG (g::vr_itemutil_flag + 48);
					return;
				}
				if (__indexg < 50.0f)
				{
					QCPP_RETURNG (g::vr_itemutil_flag + 49);
					return;
				}
			}
			if (__indexg < 51.0f)
			{
				QCPP_RETURNG (g::vr_itemutil_flag + 50);
				return;
			}
			if (__indexg < 52.0f)
			{
				QCPP_RETURNG (g::vr_itemutil_flag + 51);
				return;
			}
			if (__indexg < 53.0f)
			{
				QCPP_RETURNG (g::vr_itemutil_flag + 52);
				return;
			}
			if (__indexg < 54.0f)
			{
				QCPP_RETURNG (g::vr_itemutil_flag + 53);
				return;
			}
		}
		if (__indexg < 59.0f)
		{
			if (__indexg < 55.0f)
			{
				QCPP_RETURNG (g::vr_itemutil_flag + 54);
				return;
			}
			if (__indexg < 56.0f)
			{
				QCPP_RETURNG (g::vr_itemutil_flag + 55);
				return;
			}
			if (__indexg < 57.0f)
			{
				QCPP_RETURNG (g::vr_itemutil_flag + 56);
				return;
			}
			if (__indexg < 58.0f)
			{
				QCPP_RETURNG (g::vr_itemutil_flag + 57);
				return;
			}
		}
		if (__indexg < 59.0f)
		{
			QCPP_RETURNG (g::vr_itemutil_flag + 58);
			return;
		}
		if (__indexg < 60.0f)
		{
			QCPP_RETURNG (g::vr_itemutil_flag + 59);
			return;
		}
		if (__indexg < 61.0f)
		{
			QCPP_RETURNG (g::vr_itemutil_flag + 60);
			return;
		}
		if (__indexg < 62.0f)
		{
			QCPP_RETURNG (g::vr_itemutil_flag + 61);
			return;
		}
	}
	bi::error (bi::sprintf (qstr::bounds_check_failed_0_g_g, __indexg, 62.0f));
	QCPP_RETURNG (g::vr_itemutil_flag + 61);
	return;
}

// vr_itemutil.qc:95
void ArrayGet_vr_itemutil_category (float __indexg)
{
	QCPP_ENTERF (24781);
	// {
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 32.0f)
		{
			if (__indexg < 16.0f)
			{
				if (__indexg < 8.0f)
				{
					if (__indexg < 4.0f)
					{
						if (__indexg < 1.0f)
						{
							QCPP_RETURNG (g::vr_itemutil_category);
							return;
						}
						if (__indexg < 2.0f)
						{
							QCPP_RETURNG (g::vr_itemutil_category + 1);
							return;
						}
						if (__indexg < 3.0f)
						{
							QCPP_RETURNG (g::vr_itemutil_category + 2);
							return;
						}
					}
					if (__indexg < 4.0f)
					{
						QCPP_RETURNG (g::vr_itemutil_category + 3);
						return;
					}
					if (__indexg < 5.0f)
					{
						QCPP_RETURNG (g::vr_itemutil_category + 4);
						return;
					}
					if (__indexg < 6.0f)
					{
						QCPP_RETURNG (g::vr_itemutil_category + 5);
						return;
					}
					if (__indexg < 7.0f)
					{
						QCPP_RETURNG (g::vr_itemutil_category + 6);
						return;
					}
				}
				if (__indexg < 12.0f)
				{
					if (__indexg < 8.0f)
					{
						QCPP_RETURNG (g::vr_itemutil_category + 7);
						return;
					}
					if (__indexg < 9.0f)
					{
						QCPP_RETURNG (g::vr_itemutil_category + 8);
						return;
					}
					if (__indexg < 10.0f)
					{
						QCPP_RETURNG (g::vr_itemutil_category + 9);
						return;
					}
					if (__indexg < 11.0f)
					{
						QCPP_RETURNG (g::vr_itemutil_category + 10);
						return;
					}
				}
				if (__indexg < 12.0f)
				{
					QCPP_RETURNG (g::vr_itemutil_category + 11);
					return;
				}
				if (__indexg < 13.0f)
				{
					QCPP_RETURNG (g::vr_itemutil_category + 12);
					return;
				}
				if (__indexg < 14.0f)
				{
					QCPP_RETURNG (g::vr_itemutil_category + 13);
					return;
				}
				if (__indexg < 15.0f)
				{
					QCPP_RETURNG (g::vr_itemutil_category + 14);
					return;
				}
			}
			if (__indexg < 24.0f)
			{
				if (__indexg < 20.0f)
				{
					if (__indexg < 16.0f)
					{
						QCPP_RETURNG (g::vr_itemutil_category + 15);
						return;
					}
					if (__indexg < 17.0f)
					{
						QCPP_RETURNG (g::vr_itemutil_category + 16);
						return;
					}
					if (__indexg < 18.0f)
					{
						QCPP_RETURNG (g::vr_itemutil_category + 17);
						return;
					}
					if (__indexg < 19.0f)
					{
						QCPP_RETURNG (g::vr_itemutil_category + 18);
						return;
					}
				}
				if (__indexg < 20.0f)
				{
					QCPP_RETURNG (g::vr_itemutil_category + 19);
					return;
				}
				if (__indexg < 21.0f)
				{
					QCPP_RETURNG (g::vr_itemutil_category + 20);
					return;
				}
				if (__indexg < 22.0f)
				{
					QCPP_RETURNG (g::vr_itemutil_category + 21);
					return;
				}
				if (__indexg < 23.0f)
				{
					QCPP_RETURNG (g::vr_itemutil_category + 22);
					return;
				}
			}
			if (__indexg < 28.0f)
			{
				if (__indexg < 24.0f)
				{
					QCPP_RETURNG (g::vr_itemutil_category + 23);
					return;
				}
				if (__indexg < 25.0f)
				{
					QCPP_RETURNG (g::vr_itemutil_category + 24);
					return;
				}
				if (__indexg < 26.0f)
				{
					QCPP_RETURNG (g::vr_itemutil_category + 25);
					return;
				}
				if (__indexg < 27.0f)
				{
					QCPP_RETURNG (g::vr_itemutil_category + 26);
					return;
				}
			}
			if (__indexg < 28.0f)
			{
				QCPP_RETURNG (g::vr_itemutil_category + 27);
				return;
			}
			if (__indexg < 29.0f)
			{
				QCPP_RETURNG (g::vr_itemutil_category + 28);
				return;
			}
			if (__indexg < 30.0f)
			{
				QCPP_RETURNG (g::vr_itemutil_category + 29);
				return;
			}
			if (__indexg < 31.0f)
			{
				QCPP_RETURNG (g::vr_itemutil_category + 30);
				return;
			}
		}
		if (__indexg < 47.0f)
		{
			if (__indexg < 39.0f)
			{
				if (__indexg < 35.0f)
				{
					if (__indexg < 32.0f)
					{
						QCPP_RETURNG (g::vr_itemutil_category + 31);
						return;
					}
					if (__indexg < 33.0f)
					{
						QCPP_RETURNG (g::vr_itemutil_category + 32);
						return;
					}
					if (__indexg < 34.0f)
					{
						QCPP_RETURNG (g::vr_itemutil_category + 33);
						return;
					}
				}
				if (__indexg < 35.0f)
				{
					QCPP_RETURNG (g::vr_itemutil_category + 34);
					return;
				}
				if (__indexg < 36.0f)
				{
					QCPP_RETURNG (g::vr_itemutil_category + 35);
					return;
				}
				if (__indexg < 37.0f)
				{
					QCPP_RETURNG (g::vr_itemutil_category + 36);
					return;
				}
				if (__indexg < 38.0f)
				{
					QCPP_RETURNG (g::vr_itemutil_category + 37);
					return;
				}
			}
			if (__indexg < 43.0f)
			{
				if (__indexg < 39.0f)
				{
					QCPP_RETURNG (g::vr_itemutil_category + 38);
					return;
				}
				if (__indexg < 40.0f)
				{
					QCPP_RETURNG (g::vr_itemutil_category + 39);
					return;
				}
				if (__indexg < 41.0f)
				{
					QCPP_RETURNG (g::vr_itemutil_category + 40);
					return;
				}
				if (__indexg < 42.0f)
				{
					QCPP_RETURNG (g::vr_itemutil_category + 41);
					return;
				}
			}
			if (__indexg < 43.0f)
			{
				QCPP_RETURNG (g::vr_itemutil_category + 42);
				return;
			}
			if (__indexg < 44.0f)
			{
				QCPP_RETURNG (g::vr_itemutil_category + 43);
				return;
			}
			if (__indexg < 45.0f)
			{
				QCPP_RETURNG (g::vr_itemutil_category + 44);
				return;
			}
			if (__indexg < 46.0f)
			{
				QCPP_RETURNG (g::vr_itemutil_category + 45);
				return;
			}
		}
		if (__indexg < 55.0f)
		{
			if (__indexg < 51.0f)
			{
				if (__indexg < 47.0f)
				{
					QCPP_RETURNG (g::vr_itemutil_category + 46);
					return;
				}
				if (__indexg < 48.0f)
				{
					QCPP_RETURNG (g::vr_itemutil_category + 47);
					return;
				}
				if (__indexg < 49.0f)
				{
					QCPP_RETURNG (g::vr_itemutil_category + 48);
					return;
				}
				if (__indexg < 50.0f)
				{
					QCPP_RETURNG (g::vr_itemutil_category + 49);
					return;
				}
			}
			if (__indexg < 51.0f)
			{
				QCPP_RETURNG (g::vr_itemutil_category + 50);
				return;
			}
			if (__indexg < 52.0f)
			{
				QCPP_RETURNG (g::vr_itemutil_category + 51);
				return;
			}
			if (__indexg < 53.0f)
			{
				QCPP_RETURNG (g::vr_itemutil_category + 52);
				return;
			}
			if (__indexg < 54.0f)
			{
				QCPP_RETURNG (g::vr_itemutil_category + 53);
				return;
			}
		}
		if (__indexg < 59.0f)
		{
			if (__indexg < 55.0f)
			{
				QCPP_RETURNG (g::vr_itemutil_category + 54);
				return;
			}
			if (__indexg < 56.0f)
			{
				QCPP_RETURNG (g::vr_itemutil_category + 55);
				return;
			}
			if (__indexg < 57.0f)
			{
				QCPP_RETURNG (g::vr_itemutil_category + 56);
				return;
			}
			if (__indexg < 58.0f)
			{
				QCPP_RETURNG (g::vr_itemutil_category + 57);
				return;
			}
		}
		if (__indexg < 59.0f)
		{
			QCPP_RETURNG (g::vr_itemutil_category + 58);
			return;
		}
		if (__indexg < 60.0f)
		{
			QCPP_RETURNG (g::vr_itemutil_category + 59);
			return;
		}
		if (__indexg < 61.0f)
		{
			QCPP_RETURNG (g::vr_itemutil_category + 60);
			return;
		}
		if (__indexg < 62.0f)
		{
			QCPP_RETURNG (g::vr_itemutil_category + 61);
			return;
		}
	}
	bi::error (bi::sprintf (qstr::bounds_check_failed_0_g_g, __indexg, 62.0f));
	QCPP_RETURNG (g::vr_itemutil_category + 61);
	return;
}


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
	if ((xItemId < G->TRUE_) || (xItemId > G->IID_LAST_))
	{
		// VR_ItemUtil_Impl_PrintInvalidItemId("VR_ItemUtil_Impl_ItemIdToFlag", xItemId);
		qc::VR_ItemUtil_Impl_PrintInvalidItemId (qstr::vr_itemutil_impl_itemidtoflag, xItemId);
		// return 0;
		return 0.0f;
	}
	// return vr_itemutil_flag[xItemId];
	return (qc::ArrayGet_vr_itemutil_flag (xItemId), F (OFS_RETURN));
}

// vr_itemutil.qc:178
float VR_ItemUtil_ItemIdToItemCategory (float xItemId)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ItemUtil_ItemIdToItemCategory);
	// if(xItemId < IID_ARMOR1 || xItemId > IID_LAST)
	if ((xItemId < G->TRUE_) || (xItemId > G->IID_LAST_))
	{
		// VR_ItemUtil_Impl_PrintInvalidItemId("VR_ItemUtil_ItemIdToItemCategory", xItemId);
		qc::VR_ItemUtil_Impl_PrintInvalidItemId (qstr::vr_itemutil_itemidtoitemcategory, xItemId);
		// return IID_CATEGORY_INVALID;
		return 0.0f;
	}
	// return vr_itemutil_category[xItemId];
	return (qc::ArrayGet_vr_itemutil_category (xItemId), F (OFS_RETURN));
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
	if (itemCategory == G->TRUE_)
	{
		// return VRHasBit(xEnt.items, itemFlag);
		return !(!(float)((int)E (xEnt)->items & (int)itemFlag));
	}
	// if(itemCategory == IID_CATEGORY_HIPNOTIC_ITEMS)
	if (itemCategory == G->VR_ATT_DAGGER_)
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
	if (itemCategory == G->TRUE_)
	{
		// xEnt.items = VRSetBit(xEnt.items, itemFlag, xOwned);
		xEnt.set (&qfields::items, qc::VRSetBit (E (xEnt)->items, itemFlag, xOwned));
		// return;
		return;
	}
	// if(itemCategory == IID_CATEGORY_HIPNOTIC_ITEMS)
	if (itemCategory == G->VR_ATT_DAGGER_)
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
	qc::VR_ItemUtil_EntSetItem (xEnt, xItemId, G->TRUE_);
	// }
}

// vr_itemutil.qc:251
void VR_ItemUtil_EntDelItem (Ent xEnt, float xItemId)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ItemUtil_EntDelItem);
	// VR_ItemUtil_EntSetItem(xEnt, xItemId, FALSE);
	qc::VR_ItemUtil_EntSetItem (xEnt, xItemId, G->cVR_OffHand);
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
void ArrayGet_vr_itemutil_flag ()
{
	float* const qg = qcvm->globals;
	qc::ArrayGet_vr_itemutil_flag (F (OFS_PARM0));
}
void ArrayGet_vr_itemutil_category ()
{
	float* const qg = qcvm->globals;
	qc::ArrayGet_vr_itemutil_category (F (OFS_PARM0));
}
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
