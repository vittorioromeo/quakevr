// vr_weaponutil.cpp -- the game code of QuakeC's vr_weaponutil.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/vr.h"
#include "decls/dwell.h"
#include "decls/vr_ad.h"
#include "decls/vr_arena.h"
#include "decls/vr_util.h"
#include "decls/vr_wpnholster.h"
#include "gview/vr_weaponutil.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace g
{
constexpr int VR_WEAPONS_ = 5704;
} // namespace g
namespace fld
{
constexpr int classname = 28;
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_WeaponUtil_Impl_GetEnemyDrops = 922;
constexpr int VR_WeaponUtil_Impl_GetAmmoBoxDrops = 923;
constexpr int VR_WeaponUtil_IsValidWeaponId = 924;
constexpr int VR_WeaponUtil_EntHasWeapon = 925;
constexpr int VR_WeaponUtil_EntIsEligibleForWeapon = 926;
constexpr int VR_WeaponUtil_EntAddWeapon = 927;
constexpr int VR_WeaponUtil_EntDelWeapon = 928;
constexpr int FindEntPlayerForDrop = 929;
constexpr int TryEnemyDrop = 930;
constexpr int TryAmmoBoxDropRule = 931;
constexpr int TryAmmoBoxDrop = 932;
constexpr int WeaponIdToItemId = 933;
constexpr int WeaponIdToModel = 934;
constexpr int WeaponIdToAmmoId = 935;
constexpr int PlayerHasAmmoForWeapon = 936;
constexpr int WeaponIdToThrowMult = 937;
constexpr int WeaponIdToThrowStabilizeDim = 938;
constexpr int WeaponIdToThrowDamage = 939;
constexpr int WeaponIdToThrowBounds = 940;
constexpr int WeaponClassNameToWeaponId = 941;
constexpr int WeaponIdToInitialAmmoCount = 942;
constexpr int WeaponNameOf = 943;
constexpr int WeaponIdToWeaponName = 944;
constexpr int WeaponSupportsSecondaryAmmoFlag = 945;
constexpr int WeaponIdToSupportsReload = 946;
constexpr int VR_Reload_ModeOf = 947;
constexpr int VR_Reload_ModeOfInst = 948;
constexpr int VR_Reload_BestMode = 949;
constexpr int WeaponIdToSupportsReloadFlicking = 950;
constexpr int WeaponIdToBaseClipSize = 951;
constexpr int VR_ClipSizeOf = 952;
constexpr int VR_ClipSizeIn = 953;
constexpr int WeaponIdToHolsterable = 954;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm assertion_failure_nl {54153}; // "Assertion failure!\n'WeaponIdToThrowStabilizeDim' at 291\..."
constexpr game::StrImm assertion_failure_nl_2 {54154}; // "Assertion failure!\n'WeaponIdToThrowDamage' at 297\nExpre..."
constexpr game::StrImm assertion_failure_nl_3 {54155}; // "Assertion failure!\n'WeaponIdToThrowBounds' at 303\nExpre..."
constexpr game::StrImm assertion_failure_nl_4 {54156}; // "Assertion failure!\n'WeaponClassNameToWeaponId' at 317\nE..."
constexpr game::StrImm assertion_failure_nl_5 {54157}; // "Assertion failure!\n'WeaponIdToInitialAmmoCount' at 323\n..."
constexpr game::StrImm assertion_failure_nl_6 {54159}; // "Assertion failure!\n'WeaponIdToWeaponName' at 346\nExpres..."
constexpr game::StrImm assertion_failure_nl_7 {54160}; // "Assertion failure!\n'WeaponIdToSupportsReload' at 358\nEx..."
constexpr game::StrImm assertion_failure_nl_8 {54161}; // "Assertion failure!\n'WeaponIdToSupportsReloadFlicking' at..."
constexpr game::StrImm assertion_failure_nl_9 {54162}; // "Assertion failure!\n'WeaponIdToBaseClipSize' at 420\nExpr..."
constexpr game::StrImm assertion_failure_nl_vr_weaponutil {54082}; // "Assertion failure!\n'VR_WeaponUtil_EntHasWeapon' at 52\nE..."
constexpr game::StrImm assertion_failure_nl_weaponidtoammoid_at {
    54151}; // "Assertion failure!\n'WeaponIdToAmmoId' at 264\nExpression..."
constexpr game::StrImm assertion_failure_nl_weaponidtoitemid_at {
    54148}; // "Assertion failure!\n'WeaponIdToItemId' at 248\nExpression..."
constexpr game::StrImm assertion_failure_nl_weaponidtomodel_at {
    54150}; // "Assertion failure!\n'WeaponIdToModel' at 254\nExpression ..."
constexpr game::StrImm assertion_failure_nl_weaponidtothrowmult {
    54152}; // "Assertion failure!\n'WeaponIdToThrowMult' at 285\nExpress..."
constexpr game::StrImm bounds_check_failed_0_g_g {76598}; // "bounds check failed (0 <= %g < %g is false)\n"
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm hell_knight_s_sword {54158}; // "Hell Knight's Sword"
constexpr game::StrImm player {53483}; // "player"
} // namespace qstr
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// vr_weaponutil.qc:207
void ArrayGet_VR_WEAPONS (float __indexg)
{
	QCPP_ENTERF (24782);
	// {
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 209.0f)
		{
			if (__indexg < 105.0f)
			{
				if (__indexg < 53.0f)
				{
					if (__indexg < 27.0f)
					{
						if (__indexg < 14.0f)
						{
							if (__indexg < 7.0f)
							{
								if (__indexg < 4.0f)
								{
									if (__indexg < 1.0f)
									{
										QCPP_RETURNG (g::VR_WEAPONS_);
										return;
									}
									if (__indexg < 2.0f)
									{
										QCPP_RETURNG (g::VR_WEAPONS_ + 1);
										return;
									}
									if (__indexg < 3.0f)
									{
										QCPP_RETURNG (g::VR_WEAPONS_ + 2);
										return;
									}
								}
								if (__indexg < 4.0f)
								{
									QCPP_RETURNG (g::VR_WEAPONS_ + 3);
									return;
								}
								if (__indexg < 5.0f)
								{
									QCPP_RETURNG (g::VR_WEAPONS_ + 4);
									return;
								}
								if (__indexg < 6.0f)
								{
									QCPP_RETURNG (g::VR_WEAPONS_ + 5);
									return;
								}
							}
							if (__indexg < 10.0f)
							{
								if (__indexg < 7.0f)
								{
									QCPP_RETURNG (g::VR_WEAPONS_ + 6);
									return;
								}
								if (__indexg < 8.0f)
								{
									QCPP_RETURNG (g::VR_WEAPONS_ + 7);
									return;
								}
								if (__indexg < 9.0f)
								{
									QCPP_RETURNG (g::VR_WEAPONS_ + 8);
									return;
								}
							}
							if (__indexg < 10.0f)
							{
								QCPP_RETURNG (g::VR_WEAPONS_ + 9);
								return;
							}
							if (__indexg < 11.0f)
							{
								QCPP_RETURNG (g::VR_WEAPONS_ + 10);
								return;
							}
							if (__indexg < 12.0f)
							{
								QCPP_RETURNG (g::VR_WEAPONS_ + 11);
								return;
							}
							if (__indexg < 13.0f)
							{
								QCPP_RETURNG (g::VR_WEAPONS_ + 12);
								return;
							}
						}
						if (__indexg < 20.0f)
						{
							if (__indexg < 17.0f)
							{
								if (__indexg < 14.0f)
								{
									QCPP_RETURNG (g::VR_WEAPONS_ + 13);
									return;
								}
								if (__indexg < 15.0f)
								{
									QCPP_RETURNG (g::VR_WEAPONS_ + 14);
									return;
								}
								if (__indexg < 16.0f)
								{
									QCPP_RETURNG (g::VR_WEAPONS_ + 15);
									return;
								}
							}
							if (__indexg < 17.0f)
							{
								QCPP_RETURNG (g::VR_WEAPONS_ + 16);
								return;
							}
							if (__indexg < 18.0f)
							{
								QCPP_RETURNG (g::VR_WEAPONS_ + 17);
								return;
							}
							if (__indexg < 19.0f)
							{
								QCPP_RETURNG (g::VR_WEAPONS_ + 18);
								return;
							}
						}
						if (__indexg < 23.0f)
						{
							if (__indexg < 20.0f)
							{
								QCPP_RETURNG (g::VR_WEAPONS_ + 19);
								return;
							}
							if (__indexg < 21.0f)
							{
								QCPP_RETURNG (g::VR_WEAPONS_ + 20);
								return;
							}
							if (__indexg < 22.0f)
							{
								QCPP_RETURNG (g::VR_WEAPONS_ + 21);
								return;
							}
						}
						if (__indexg < 23.0f)
						{
							QCPP_RETURNG (g::VR_WEAPONS_ + 22);
							return;
						}
						if (__indexg < 24.0f)
						{
							QCPP_RETURNG (g::VR_WEAPONS_ + 23);
							return;
						}
						if (__indexg < 25.0f)
						{
							QCPP_RETURNG (g::VR_WEAPONS_ + 24);
							return;
						}
						if (__indexg < 26.0f)
						{
							QCPP_RETURNG (g::VR_WEAPONS_ + 25);
							return;
						}
					}
					if (__indexg < 40.0f)
					{
						if (__indexg < 33.0f)
						{
							if (__indexg < 30.0f)
							{
								if (__indexg < 27.0f)
								{
									QCPP_RETURNG (g::VR_WEAPONS_ + 26);
									return;
								}
								if (__indexg < 28.0f)
								{
									QCPP_RETURNG (g::VR_WEAPONS_ + 27);
									return;
								}
								if (__indexg < 29.0f)
								{
									QCPP_RETURNG (g::VR_WEAPONS_ + 28);
									return;
								}
							}
							if (__indexg < 30.0f)
							{
								QCPP_RETURNG (g::VR_WEAPONS_ + 29);
								return;
							}
							if (__indexg < 31.0f)
							{
								QCPP_RETURNG (g::VR_WEAPONS_ + 30);
								return;
							}
							if (__indexg < 32.0f)
							{
								QCPP_RETURNG (g::VR_WEAPONS_ + 31);
								return;
							}
						}
						if (__indexg < 36.0f)
						{
							if (__indexg < 33.0f)
							{
								QCPP_RETURNG (g::VR_WEAPONS_ + 32);
								return;
							}
							if (__indexg < 34.0f)
							{
								QCPP_RETURNG (g::VR_WEAPONS_ + 33);
								return;
							}
							if (__indexg < 35.0f)
							{
								QCPP_RETURNG (g::VR_WEAPONS_ + 34);
								return;
							}
						}
						if (__indexg < 36.0f)
						{
							QCPP_RETURNG (g::VR_WEAPONS_ + 35);
							return;
						}
						if (__indexg < 37.0f)
						{
							QCPP_RETURNG (g::VR_WEAPONS_ + 36);
							return;
						}
						if (__indexg < 38.0f)
						{
							QCPP_RETURNG (g::VR_WEAPONS_ + 37);
							return;
						}
						if (__indexg < 39.0f)
						{
							QCPP_RETURNG (g::VR_WEAPONS_ + 38);
							return;
						}
					}
					if (__indexg < 46.0f)
					{
						if (__indexg < 43.0f)
						{
							if (__indexg < 40.0f)
							{
								QCPP_RETURNG (g::VR_WEAPONS_ + 39);
								return;
							}
							if (__indexg < 41.0f)
							{
								QCPP_RETURNG (g::VR_WEAPONS_ + 40);
								return;
							}
							if (__indexg < 42.0f)
							{
								QCPP_RETURNG (g::VR_WEAPONS_ + 41);
								return;
							}
						}
						if (__indexg < 43.0f)
						{
							QCPP_RETURNG (g::VR_WEAPONS_ + 42);
							return;
						}
						if (__indexg < 44.0f)
						{
							QCPP_RETURNG (g::VR_WEAPONS_ + 43);
							return;
						}
						if (__indexg < 45.0f)
						{
							QCPP_RETURNG (g::VR_WEAPONS_ + 44);
							return;
						}
					}
					if (__indexg < 49.0f)
					{
						if (__indexg < 46.0f)
						{
							QCPP_RETURNG (g::VR_WEAPONS_ + 45);
							return;
						}
						if (__indexg < 47.0f)
						{
							QCPP_RETURNG (g::VR_WEAPONS_ + 46);
							return;
						}
						if (__indexg < 48.0f)
						{
							QCPP_RETURNG (g::VR_WEAPONS_ + 47);
							return;
						}
					}
					if (__indexg < 49.0f)
					{
						QCPP_RETURNG (g::VR_WEAPONS_ + 48);
						return;
					}
					if (__indexg < 50.0f)
					{
						QCPP_RETURNG (g::VR_WEAPONS_ + 49);
						return;
					}
					if (__indexg < 51.0f)
					{
						QCPP_RETURNG (g::VR_WEAPONS_ + 50);
						return;
					}
					if (__indexg < 52.0f)
					{
						QCPP_RETURNG (g::VR_WEAPONS_ + 51);
						return;
					}
				}
				if (__indexg < 79.0f)
				{
					if (__indexg < 66.0f)
					{
						if (__indexg < 59.0f)
						{
							if (__indexg < 56.0f)
							{
								if (__indexg < 53.0f)
								{
									QCPP_RETURNG (g::VR_WEAPONS_ + 52);
									return;
								}
								if (__indexg < 54.0f)
								{
									QCPP_RETURNG (g::VR_WEAPONS_ + 53);
									return;
								}
								if (__indexg < 55.0f)
								{
									QCPP_RETURNG (g::VR_WEAPONS_ + 54);
									return;
								}
							}
							if (__indexg < 56.0f)
							{
								QCPP_RETURNG (g::VR_WEAPONS_ + 55);
								return;
							}
							if (__indexg < 57.0f)
							{
								QCPP_RETURNG (g::VR_WEAPONS_ + 56);
								return;
							}
							if (__indexg < 58.0f)
							{
								QCPP_RETURNG (g::VR_WEAPONS_ + 57);
								return;
							}
						}
						if (__indexg < 62.0f)
						{
							if (__indexg < 59.0f)
							{
								QCPP_RETURNG (g::VR_WEAPONS_ + 58);
								return;
							}
							if (__indexg < 60.0f)
							{
								QCPP_RETURNG (g::VR_WEAPONS_ + 59);
								return;
							}
							if (__indexg < 61.0f)
							{
								QCPP_RETURNG (g::VR_WEAPONS_ + 60);
								return;
							}
						}
						if (__indexg < 62.0f)
						{
							QCPP_RETURNG (g::VR_WEAPONS_ + 61);
							return;
						}
						if (__indexg < 63.0f)
						{
							QCPP_RETURNG (g::VR_WEAPONS_ + 62);
							return;
						}
						if (__indexg < 64.0f)
						{
							QCPP_RETURNG (g::VR_WEAPONS_ + 63);
							return;
						}
						if (__indexg < 65.0f)
						{
							QCPP_RETURNG (g::VR_WEAPONS_ + 64);
							return;
						}
					}
					if (__indexg < 72.0f)
					{
						if (__indexg < 69.0f)
						{
							if (__indexg < 66.0f)
							{
								QCPP_RETURNG (g::VR_WEAPONS_ + 65);
								return;
							}
							if (__indexg < 67.0f)
							{
								QCPP_RETURNG (g::VR_WEAPONS_ + 66);
								return;
							}
							if (__indexg < 68.0f)
							{
								QCPP_RETURNG (g::VR_WEAPONS_ + 67);
								return;
							}
						}
						if (__indexg < 69.0f)
						{
							QCPP_RETURNG (g::VR_WEAPONS_ + 68);
							return;
						}
						if (__indexg < 70.0f)
						{
							QCPP_RETURNG (g::VR_WEAPONS_ + 69);
							return;
						}
						if (__indexg < 71.0f)
						{
							QCPP_RETURNG (g::VR_WEAPONS_ + 70);
							return;
						}
					}
					if (__indexg < 75.0f)
					{
						if (__indexg < 72.0f)
						{
							QCPP_RETURNG (g::VR_WEAPONS_ + 71);
							return;
						}
						if (__indexg < 73.0f)
						{
							QCPP_RETURNG (g::VR_WEAPONS_ + 72);
							return;
						}
						if (__indexg < 74.0f)
						{
							QCPP_RETURNG (g::VR_WEAPONS_ + 73);
							return;
						}
					}
					if (__indexg < 75.0f)
					{
						QCPP_RETURNG (g::VR_WEAPONS_ + 74);
						return;
					}
					if (__indexg < 76.0f)
					{
						QCPP_RETURNG (g::VR_WEAPONS_ + 75);
						return;
					}
					if (__indexg < 77.0f)
					{
						QCPP_RETURNG (g::VR_WEAPONS_ + 76);
						return;
					}
					if (__indexg < 78.0f)
					{
						QCPP_RETURNG (g::VR_WEAPONS_ + 77);
						return;
					}
				}
				if (__indexg < 92.0f)
				{
					if (__indexg < 85.0f)
					{
						if (__indexg < 82.0f)
						{
							if (__indexg < 79.0f)
							{
								QCPP_RETURNG (g::VR_WEAPONS_ + 78);
								return;
							}
							if (__indexg < 80.0f)
							{
								QCPP_RETURNG (g::VR_WEAPONS_ + 79);
								return;
							}
							if (__indexg < 81.0f)
							{
								QCPP_RETURNG (g::VR_WEAPONS_ + 80);
								return;
							}
						}
						if (__indexg < 82.0f)
						{
							QCPP_RETURNG (g::VR_WEAPONS_ + 81);
							return;
						}
						if (__indexg < 83.0f)
						{
							QCPP_RETURNG (g::VR_WEAPONS_ + 82);
							return;
						}
						if (__indexg < 84.0f)
						{
							QCPP_RETURNG (g::VR_WEAPONS_ + 83);
							return;
						}
					}
					if (__indexg < 88.0f)
					{
						if (__indexg < 85.0f)
						{
							QCPP_RETURNG (g::VR_WEAPONS_ + 84);
							return;
						}
						if (__indexg < 86.0f)
						{
							QCPP_RETURNG (g::VR_WEAPONS_ + 85);
							return;
						}
						if (__indexg < 87.0f)
						{
							QCPP_RETURNG (g::VR_WEAPONS_ + 86);
							return;
						}
					}
					if (__indexg < 88.0f)
					{
						QCPP_RETURNG (g::VR_WEAPONS_ + 87);
						return;
					}
					if (__indexg < 89.0f)
					{
						QCPP_RETURNG (g::VR_WEAPONS_ + 88);
						return;
					}
					if (__indexg < 90.0f)
					{
						QCPP_RETURNG (g::VR_WEAPONS_ + 89);
						return;
					}
					if (__indexg < 91.0f)
					{
						QCPP_RETURNG (g::VR_WEAPONS_ + 90);
						return;
					}
				}
				if (__indexg < 98.0f)
				{
					if (__indexg < 95.0f)
					{
						if (__indexg < 92.0f)
						{
							QCPP_RETURNG (g::VR_WEAPONS_ + 91);
							return;
						}
						if (__indexg < 93.0f)
						{
							QCPP_RETURNG (g::VR_WEAPONS_ + 92);
							return;
						}
						if (__indexg < 94.0f)
						{
							QCPP_RETURNG (g::VR_WEAPONS_ + 93);
							return;
						}
					}
					if (__indexg < 95.0f)
					{
						QCPP_RETURNG (g::VR_WEAPONS_ + 94);
						return;
					}
					if (__indexg < 96.0f)
					{
						QCPP_RETURNG (g::VR_WEAPONS_ + 95);
						return;
					}
					if (__indexg < 97.0f)
					{
						QCPP_RETURNG (g::VR_WEAPONS_ + 96);
						return;
					}
				}
				if (__indexg < 101.0f)
				{
					if (__indexg < 98.0f)
					{
						QCPP_RETURNG (g::VR_WEAPONS_ + 97);
						return;
					}
					if (__indexg < 99.0f)
					{
						QCPP_RETURNG (g::VR_WEAPONS_ + 98);
						return;
					}
					if (__indexg < 100.0f)
					{
						QCPP_RETURNG (g::VR_WEAPONS_ + 99);
						return;
					}
				}
				if (__indexg < 101.0f)
				{
					QCPP_RETURNG (g::VR_WEAPONS_ + 100);
					return;
				}
				if (__indexg < 102.0f)
				{
					QCPP_RETURNG (g::VR_WEAPONS_ + 101);
					return;
				}
				if (__indexg < 103.0f)
				{
					QCPP_RETURNG (g::VR_WEAPONS_ + 102);
					return;
				}
				if (__indexg < 104.0f)
				{
					QCPP_RETURNG (g::VR_WEAPONS_ + 103);
					return;
				}
			}
			if (__indexg < 157.0f)
			{
				if (__indexg < 131.0f)
				{
					if (__indexg < 118.0f)
					{
						if (__indexg < 111.0f)
						{
							if (__indexg < 108.0f)
							{
								if (__indexg < 105.0f)
								{
									QCPP_RETURNG (g::VR_WEAPONS_ + 104);
									return;
								}
								if (__indexg < 106.0f)
								{
									QCPP_RETURNG (g::VR_WEAPONS_ + 105);
									return;
								}
								if (__indexg < 107.0f)
								{
									QCPP_RETURNG (g::VR_WEAPONS_ + 106);
									return;
								}
							}
							if (__indexg < 108.0f)
							{
								QCPP_RETURNG (g::VR_WEAPONS_ + 107);
								return;
							}
							if (__indexg < 109.0f)
							{
								QCPP_RETURNG (g::VR_WEAPONS_ + 108);
								return;
							}
							if (__indexg < 110.0f)
							{
								QCPP_RETURNG (g::VR_WEAPONS_ + 109);
								return;
							}
						}
						if (__indexg < 114.0f)
						{
							if (__indexg < 111.0f)
							{
								QCPP_RETURNG (g::VR_WEAPONS_ + 110);
								return;
							}
							if (__indexg < 112.0f)
							{
								QCPP_RETURNG (g::VR_WEAPONS_ + 111);
								return;
							}
							if (__indexg < 113.0f)
							{
								QCPP_RETURNG (g::VR_WEAPONS_ + 112);
								return;
							}
						}
						if (__indexg < 114.0f)
						{
							QCPP_RETURNG (g::VR_WEAPONS_ + 113);
							return;
						}
						if (__indexg < 115.0f)
						{
							QCPP_RETURNG (g::VR_WEAPONS_ + 114);
							return;
						}
						if (__indexg < 116.0f)
						{
							QCPP_RETURNG (g::VR_WEAPONS_ + 115);
							return;
						}
						if (__indexg < 117.0f)
						{
							QCPP_RETURNG (g::VR_WEAPONS_ + 116);
							return;
						}
					}
					if (__indexg < 124.0f)
					{
						if (__indexg < 121.0f)
						{
							if (__indexg < 118.0f)
							{
								QCPP_RETURNG (g::VR_WEAPONS_ + 117);
								return;
							}
							if (__indexg < 119.0f)
							{
								QCPP_RETURNG (g::VR_WEAPONS_ + 118);
								return;
							}
							if (__indexg < 120.0f)
							{
								QCPP_RETURNG (g::VR_WEAPONS_ + 119);
								return;
							}
						}
						if (__indexg < 121.0f)
						{
							QCPP_RETURNG (g::VR_WEAPONS_ + 120);
							return;
						}
						if (__indexg < 122.0f)
						{
							QCPP_RETURNG (g::VR_WEAPONS_ + 121);
							return;
						}
						if (__indexg < 123.0f)
						{
							QCPP_RETURNG (g::VR_WEAPONS_ + 122);
							return;
						}
					}
					if (__indexg < 127.0f)
					{
						if (__indexg < 124.0f)
						{
							QCPP_RETURNG (g::VR_WEAPONS_ + 123);
							return;
						}
						if (__indexg < 125.0f)
						{
							QCPP_RETURNG (g::VR_WEAPONS_ + 124);
							return;
						}
						if (__indexg < 126.0f)
						{
							QCPP_RETURNG (g::VR_WEAPONS_ + 125);
							return;
						}
					}
					if (__indexg < 127.0f)
					{
						QCPP_RETURNG (g::VR_WEAPONS_ + 126);
						return;
					}
					if (__indexg < 128.0f)
					{
						QCPP_RETURNG (g::VR_WEAPONS_ + 127);
						return;
					}
					if (__indexg < 129.0f)
					{
						QCPP_RETURNG (g::VR_WEAPONS_ + 128);
						return;
					}
					if (__indexg < 130.0f)
					{
						QCPP_RETURNG (g::VR_WEAPONS_ + 129);
						return;
					}
				}
				if (__indexg < 144.0f)
				{
					if (__indexg < 137.0f)
					{
						if (__indexg < 134.0f)
						{
							if (__indexg < 131.0f)
							{
								QCPP_RETURNG (g::VR_WEAPONS_ + 130);
								return;
							}
							if (__indexg < 132.0f)
							{
								QCPP_RETURNG (g::VR_WEAPONS_ + 131);
								return;
							}
							if (__indexg < 133.0f)
							{
								QCPP_RETURNG (g::VR_WEAPONS_ + 132);
								return;
							}
						}
						if (__indexg < 134.0f)
						{
							QCPP_RETURNG (g::VR_WEAPONS_ + 133);
							return;
						}
						if (__indexg < 135.0f)
						{
							QCPP_RETURNG (g::VR_WEAPONS_ + 134);
							return;
						}
						if (__indexg < 136.0f)
						{
							QCPP_RETURNG (g::VR_WEAPONS_ + 135);
							return;
						}
					}
					if (__indexg < 140.0f)
					{
						if (__indexg < 137.0f)
						{
							QCPP_RETURNG (g::VR_WEAPONS_ + 136);
							return;
						}
						if (__indexg < 138.0f)
						{
							QCPP_RETURNG (g::VR_WEAPONS_ + 137);
							return;
						}
						if (__indexg < 139.0f)
						{
							QCPP_RETURNG (g::VR_WEAPONS_ + 138);
							return;
						}
					}
					if (__indexg < 140.0f)
					{
						QCPP_RETURNG (g::VR_WEAPONS_ + 139);
						return;
					}
					if (__indexg < 141.0f)
					{
						QCPP_RETURNG (g::VR_WEAPONS_ + 140);
						return;
					}
					if (__indexg < 142.0f)
					{
						QCPP_RETURNG (g::VR_WEAPONS_ + 141);
						return;
					}
					if (__indexg < 143.0f)
					{
						QCPP_RETURNG (g::VR_WEAPONS_ + 142);
						return;
					}
				}
				if (__indexg < 150.0f)
				{
					if (__indexg < 147.0f)
					{
						if (__indexg < 144.0f)
						{
							QCPP_RETURNG (g::VR_WEAPONS_ + 143);
							return;
						}
						if (__indexg < 145.0f)
						{
							QCPP_RETURNG (g::VR_WEAPONS_ + 144);
							return;
						}
						if (__indexg < 146.0f)
						{
							QCPP_RETURNG (g::VR_WEAPONS_ + 145);
							return;
						}
					}
					if (__indexg < 147.0f)
					{
						QCPP_RETURNG (g::VR_WEAPONS_ + 146);
						return;
					}
					if (__indexg < 148.0f)
					{
						QCPP_RETURNG (g::VR_WEAPONS_ + 147);
						return;
					}
					if (__indexg < 149.0f)
					{
						QCPP_RETURNG (g::VR_WEAPONS_ + 148);
						return;
					}
				}
				if (__indexg < 153.0f)
				{
					if (__indexg < 150.0f)
					{
						QCPP_RETURNG (g::VR_WEAPONS_ + 149);
						return;
					}
					if (__indexg < 151.0f)
					{
						QCPP_RETURNG (g::VR_WEAPONS_ + 150);
						return;
					}
					if (__indexg < 152.0f)
					{
						QCPP_RETURNG (g::VR_WEAPONS_ + 151);
						return;
					}
				}
				if (__indexg < 153.0f)
				{
					QCPP_RETURNG (g::VR_WEAPONS_ + 152);
					return;
				}
				if (__indexg < 154.0f)
				{
					QCPP_RETURNG (g::VR_WEAPONS_ + 153);
					return;
				}
				if (__indexg < 155.0f)
				{
					QCPP_RETURNG (g::VR_WEAPONS_ + 154);
					return;
				}
				if (__indexg < 156.0f)
				{
					QCPP_RETURNG (g::VR_WEAPONS_ + 155);
					return;
				}
			}
			if (__indexg < 183.0f)
			{
				if (__indexg < 170.0f)
				{
					if (__indexg < 163.0f)
					{
						if (__indexg < 160.0f)
						{
							if (__indexg < 157.0f)
							{
								QCPP_RETURNG (g::VR_WEAPONS_ + 156);
								return;
							}
							if (__indexg < 158.0f)
							{
								QCPP_RETURNG (g::VR_WEAPONS_ + 157);
								return;
							}
							if (__indexg < 159.0f)
							{
								QCPP_RETURNG (g::VR_WEAPONS_ + 158);
								return;
							}
						}
						if (__indexg < 160.0f)
						{
							QCPP_RETURNG (g::VR_WEAPONS_ + 159);
							return;
						}
						if (__indexg < 161.0f)
						{
							QCPP_RETURNG (g::VR_WEAPONS_ + 160);
							return;
						}
						if (__indexg < 162.0f)
						{
							QCPP_RETURNG (g::VR_WEAPONS_ + 161);
							return;
						}
					}
					if (__indexg < 166.0f)
					{
						if (__indexg < 163.0f)
						{
							QCPP_RETURNG (g::VR_WEAPONS_ + 162);
							return;
						}
						if (__indexg < 164.0f)
						{
							QCPP_RETURNG (g::VR_WEAPONS_ + 163);
							return;
						}
						if (__indexg < 165.0f)
						{
							QCPP_RETURNG (g::VR_WEAPONS_ + 164);
							return;
						}
					}
					if (__indexg < 166.0f)
					{
						QCPP_RETURNG (g::VR_WEAPONS_ + 165);
						return;
					}
					if (__indexg < 167.0f)
					{
						QCPP_RETURNG (g::VR_WEAPONS_ + 166);
						return;
					}
					if (__indexg < 168.0f)
					{
						QCPP_RETURNG (g::VR_WEAPONS_ + 167);
						return;
					}
					if (__indexg < 169.0f)
					{
						QCPP_RETURNG (g::VR_WEAPONS_ + 168);
						return;
					}
				}
				if (__indexg < 176.0f)
				{
					if (__indexg < 173.0f)
					{
						if (__indexg < 170.0f)
						{
							QCPP_RETURNG (g::VR_WEAPONS_ + 169);
							return;
						}
						if (__indexg < 171.0f)
						{
							QCPP_RETURNG (g::VR_WEAPONS_ + 170);
							return;
						}
						if (__indexg < 172.0f)
						{
							QCPP_RETURNG (g::VR_WEAPONS_ + 171);
							return;
						}
					}
					if (__indexg < 173.0f)
					{
						QCPP_RETURNG (g::VR_WEAPONS_ + 172);
						return;
					}
					if (__indexg < 174.0f)
					{
						QCPP_RETURNG (g::VR_WEAPONS_ + 173);
						return;
					}
					if (__indexg < 175.0f)
					{
						QCPP_RETURNG (g::VR_WEAPONS_ + 174);
						return;
					}
				}
				if (__indexg < 179.0f)
				{
					if (__indexg < 176.0f)
					{
						QCPP_RETURNG (g::VR_WEAPONS_ + 175);
						return;
					}
					if (__indexg < 177.0f)
					{
						QCPP_RETURNG (g::VR_WEAPONS_ + 176);
						return;
					}
					if (__indexg < 178.0f)
					{
						QCPP_RETURNG (g::VR_WEAPONS_ + 177);
						return;
					}
				}
				if (__indexg < 179.0f)
				{
					QCPP_RETURNG (g::VR_WEAPONS_ + 178);
					return;
				}
				if (__indexg < 180.0f)
				{
					QCPP_RETURNG (g::VR_WEAPONS_ + 179);
					return;
				}
				if (__indexg < 181.0f)
				{
					QCPP_RETURNG (g::VR_WEAPONS_ + 180);
					return;
				}
				if (__indexg < 182.0f)
				{
					QCPP_RETURNG (g::VR_WEAPONS_ + 181);
					return;
				}
			}
			if (__indexg < 196.0f)
			{
				if (__indexg < 189.0f)
				{
					if (__indexg < 186.0f)
					{
						if (__indexg < 183.0f)
						{
							QCPP_RETURNG (g::VR_WEAPONS_ + 182);
							return;
						}
						if (__indexg < 184.0f)
						{
							QCPP_RETURNG (g::VR_WEAPONS_ + 183);
							return;
						}
						if (__indexg < 185.0f)
						{
							QCPP_RETURNG (g::VR_WEAPONS_ + 184);
							return;
						}
					}
					if (__indexg < 186.0f)
					{
						QCPP_RETURNG (g::VR_WEAPONS_ + 185);
						return;
					}
					if (__indexg < 187.0f)
					{
						QCPP_RETURNG (g::VR_WEAPONS_ + 186);
						return;
					}
					if (__indexg < 188.0f)
					{
						QCPP_RETURNG (g::VR_WEAPONS_ + 187);
						return;
					}
				}
				if (__indexg < 192.0f)
				{
					if (__indexg < 189.0f)
					{
						QCPP_RETURNG (g::VR_WEAPONS_ + 188);
						return;
					}
					if (__indexg < 190.0f)
					{
						QCPP_RETURNG (g::VR_WEAPONS_ + 189);
						return;
					}
					if (__indexg < 191.0f)
					{
						QCPP_RETURNG (g::VR_WEAPONS_ + 190);
						return;
					}
				}
				if (__indexg < 192.0f)
				{
					QCPP_RETURNG (g::VR_WEAPONS_ + 191);
					return;
				}
				if (__indexg < 193.0f)
				{
					QCPP_RETURNG (g::VR_WEAPONS_ + 192);
					return;
				}
				if (__indexg < 194.0f)
				{
					QCPP_RETURNG (g::VR_WEAPONS_ + 193);
					return;
				}
				if (__indexg < 195.0f)
				{
					QCPP_RETURNG (g::VR_WEAPONS_ + 194);
					return;
				}
			}
			if (__indexg < 202.0f)
			{
				if (__indexg < 199.0f)
				{
					if (__indexg < 196.0f)
					{
						QCPP_RETURNG (g::VR_WEAPONS_ + 195);
						return;
					}
					if (__indexg < 197.0f)
					{
						QCPP_RETURNG (g::VR_WEAPONS_ + 196);
						return;
					}
					if (__indexg < 198.0f)
					{
						QCPP_RETURNG (g::VR_WEAPONS_ + 197);
						return;
					}
				}
				if (__indexg < 199.0f)
				{
					QCPP_RETURNG (g::VR_WEAPONS_ + 198);
					return;
				}
				if (__indexg < 200.0f)
				{
					QCPP_RETURNG (g::VR_WEAPONS_ + 199);
					return;
				}
				if (__indexg < 201.0f)
				{
					QCPP_RETURNG (g::VR_WEAPONS_ + 200);
					return;
				}
			}
			if (__indexg < 205.0f)
			{
				if (__indexg < 202.0f)
				{
					QCPP_RETURNG (g::VR_WEAPONS_ + 201);
					return;
				}
				if (__indexg < 203.0f)
				{
					QCPP_RETURNG (g::VR_WEAPONS_ + 202);
					return;
				}
				if (__indexg < 204.0f)
				{
					QCPP_RETURNG (g::VR_WEAPONS_ + 203);
					return;
				}
			}
			if (__indexg < 205.0f)
			{
				QCPP_RETURNG (g::VR_WEAPONS_ + 204);
				return;
			}
			if (__indexg < 206.0f)
			{
				QCPP_RETURNG (g::VR_WEAPONS_ + 205);
				return;
			}
			if (__indexg < 207.0f)
			{
				QCPP_RETURNG (g::VR_WEAPONS_ + 206);
				return;
			}
			if (__indexg < 208.0f)
			{
				QCPP_RETURNG (g::VR_WEAPONS_ + 207);
				return;
			}
		}
		if (__indexg < 313.0f)
		{
			if (__indexg < 261.0f)
			{
				if (__indexg < 235.0f)
				{
					if (__indexg < 222.0f)
					{
						if (__indexg < 215.0f)
						{
							if (__indexg < 212.0f)
							{
								if (__indexg < 209.0f)
								{
									QCPP_RETURNG (g::VR_WEAPONS_ + 208);
									return;
								}
								if (__indexg < 210.0f)
								{
									QCPP_RETURNG (g::VR_WEAPONS_ + 209);
									return;
								}
								if (__indexg < 211.0f)
								{
									QCPP_RETURNG (g::VR_WEAPONS_ + 210);
									return;
								}
							}
							if (__indexg < 212.0f)
							{
								QCPP_RETURNG (g::VR_WEAPONS_ + 211);
								return;
							}
							if (__indexg < 213.0f)
							{
								QCPP_RETURNG (g::VR_WEAPONS_ + 212);
								return;
							}
							if (__indexg < 214.0f)
							{
								QCPP_RETURNG (g::VR_WEAPONS_ + 213);
								return;
							}
						}
						if (__indexg < 218.0f)
						{
							if (__indexg < 215.0f)
							{
								QCPP_RETURNG (g::VR_WEAPONS_ + 214);
								return;
							}
							if (__indexg < 216.0f)
							{
								QCPP_RETURNG (g::VR_WEAPONS_ + 215);
								return;
							}
							if (__indexg < 217.0f)
							{
								QCPP_RETURNG (g::VR_WEAPONS_ + 216);
								return;
							}
						}
						if (__indexg < 218.0f)
						{
							QCPP_RETURNG (g::VR_WEAPONS_ + 217);
							return;
						}
						if (__indexg < 219.0f)
						{
							QCPP_RETURNG (g::VR_WEAPONS_ + 218);
							return;
						}
						if (__indexg < 220.0f)
						{
							QCPP_RETURNG (g::VR_WEAPONS_ + 219);
							return;
						}
						if (__indexg < 221.0f)
						{
							QCPP_RETURNG (g::VR_WEAPONS_ + 220);
							return;
						}
					}
					if (__indexg < 228.0f)
					{
						if (__indexg < 225.0f)
						{
							if (__indexg < 222.0f)
							{
								QCPP_RETURNG (g::VR_WEAPONS_ + 221);
								return;
							}
							if (__indexg < 223.0f)
							{
								QCPP_RETURNG (g::VR_WEAPONS_ + 222);
								return;
							}
							if (__indexg < 224.0f)
							{
								QCPP_RETURNG (g::VR_WEAPONS_ + 223);
								return;
							}
						}
						if (__indexg < 225.0f)
						{
							QCPP_RETURNG (g::VR_WEAPONS_ + 224);
							return;
						}
						if (__indexg < 226.0f)
						{
							QCPP_RETURNG (g::VR_WEAPONS_ + 225);
							return;
						}
						if (__indexg < 227.0f)
						{
							QCPP_RETURNG (g::VR_WEAPONS_ + 226);
							return;
						}
					}
					if (__indexg < 231.0f)
					{
						if (__indexg < 228.0f)
						{
							QCPP_RETURNG (g::VR_WEAPONS_ + 227);
							return;
						}
						if (__indexg < 229.0f)
						{
							QCPP_RETURNG (g::VR_WEAPONS_ + 228);
							return;
						}
						if (__indexg < 230.0f)
						{
							QCPP_RETURNG (g::VR_WEAPONS_ + 229);
							return;
						}
					}
					if (__indexg < 231.0f)
					{
						QCPP_RETURNG (g::VR_WEAPONS_ + 230);
						return;
					}
					if (__indexg < 232.0f)
					{
						QCPP_RETURNG (g::VR_WEAPONS_ + 231);
						return;
					}
					if (__indexg < 233.0f)
					{
						QCPP_RETURNG (g::VR_WEAPONS_ + 232);
						return;
					}
					if (__indexg < 234.0f)
					{
						QCPP_RETURNG (g::VR_WEAPONS_ + 233);
						return;
					}
				}
				if (__indexg < 248.0f)
				{
					if (__indexg < 241.0f)
					{
						if (__indexg < 238.0f)
						{
							if (__indexg < 235.0f)
							{
								QCPP_RETURNG (g::VR_WEAPONS_ + 234);
								return;
							}
							if (__indexg < 236.0f)
							{
								QCPP_RETURNG (g::VR_WEAPONS_ + 235);
								return;
							}
							if (__indexg < 237.0f)
							{
								QCPP_RETURNG (g::VR_WEAPONS_ + 236);
								return;
							}
						}
						if (__indexg < 238.0f)
						{
							QCPP_RETURNG (g::VR_WEAPONS_ + 237);
							return;
						}
						if (__indexg < 239.0f)
						{
							QCPP_RETURNG (g::VR_WEAPONS_ + 238);
							return;
						}
						if (__indexg < 240.0f)
						{
							QCPP_RETURNG (g::VR_WEAPONS_ + 239);
							return;
						}
					}
					if (__indexg < 244.0f)
					{
						if (__indexg < 241.0f)
						{
							QCPP_RETURNG (g::VR_WEAPONS_ + 240);
							return;
						}
						if (__indexg < 242.0f)
						{
							QCPP_RETURNG (g::VR_WEAPONS_ + 241);
							return;
						}
						if (__indexg < 243.0f)
						{
							QCPP_RETURNG (g::VR_WEAPONS_ + 242);
							return;
						}
					}
					if (__indexg < 244.0f)
					{
						QCPP_RETURNG (g::VR_WEAPONS_ + 243);
						return;
					}
					if (__indexg < 245.0f)
					{
						QCPP_RETURNG (g::VR_WEAPONS_ + 244);
						return;
					}
					if (__indexg < 246.0f)
					{
						QCPP_RETURNG (g::VR_WEAPONS_ + 245);
						return;
					}
					if (__indexg < 247.0f)
					{
						QCPP_RETURNG (g::VR_WEAPONS_ + 246);
						return;
					}
				}
				if (__indexg < 254.0f)
				{
					if (__indexg < 251.0f)
					{
						if (__indexg < 248.0f)
						{
							QCPP_RETURNG (g::VR_WEAPONS_ + 247);
							return;
						}
						if (__indexg < 249.0f)
						{
							QCPP_RETURNG (g::VR_WEAPONS_ + 248);
							return;
						}
						if (__indexg < 250.0f)
						{
							QCPP_RETURNG (g::VR_WEAPONS_ + 249);
							return;
						}
					}
					if (__indexg < 251.0f)
					{
						QCPP_RETURNG (g::VR_WEAPONS_ + 250);
						return;
					}
					if (__indexg < 252.0f)
					{
						QCPP_RETURNG (g::VR_WEAPONS_ + 251);
						return;
					}
					if (__indexg < 253.0f)
					{
						QCPP_RETURNG (g::VR_WEAPONS_ + 252);
						return;
					}
				}
				if (__indexg < 257.0f)
				{
					if (__indexg < 254.0f)
					{
						QCPP_RETURNG (g::VR_WEAPONS_ + 253);
						return;
					}
					if (__indexg < 255.0f)
					{
						QCPP_RETURNG (g::VR_WEAPONS_ + 254);
						return;
					}
					if (__indexg < 256.0f)
					{
						QCPP_RETURNG (g::VR_WEAPONS_ + 255);
						return;
					}
				}
				if (__indexg < 257.0f)
				{
					QCPP_RETURNG (g::VR_WEAPONS_ + 256);
					return;
				}
				if (__indexg < 258.0f)
				{
					QCPP_RETURNG (g::VR_WEAPONS_ + 257);
					return;
				}
				if (__indexg < 259.0f)
				{
					QCPP_RETURNG (g::VR_WEAPONS_ + 258);
					return;
				}
				if (__indexg < 260.0f)
				{
					QCPP_RETURNG (g::VR_WEAPONS_ + 259);
					return;
				}
			}
			if (__indexg < 287.0f)
			{
				if (__indexg < 274.0f)
				{
					if (__indexg < 267.0f)
					{
						if (__indexg < 264.0f)
						{
							if (__indexg < 261.0f)
							{
								QCPP_RETURNG (g::VR_WEAPONS_ + 260);
								return;
							}
							if (__indexg < 262.0f)
							{
								QCPP_RETURNG (g::VR_WEAPONS_ + 261);
								return;
							}
							if (__indexg < 263.0f)
							{
								QCPP_RETURNG (g::VR_WEAPONS_ + 262);
								return;
							}
						}
						if (__indexg < 264.0f)
						{
							QCPP_RETURNG (g::VR_WEAPONS_ + 263);
							return;
						}
						if (__indexg < 265.0f)
						{
							QCPP_RETURNG (g::VR_WEAPONS_ + 264);
							return;
						}
						if (__indexg < 266.0f)
						{
							QCPP_RETURNG (g::VR_WEAPONS_ + 265);
							return;
						}
					}
					if (__indexg < 270.0f)
					{
						if (__indexg < 267.0f)
						{
							QCPP_RETURNG (g::VR_WEAPONS_ + 266);
							return;
						}
						if (__indexg < 268.0f)
						{
							QCPP_RETURNG (g::VR_WEAPONS_ + 267);
							return;
						}
						if (__indexg < 269.0f)
						{
							QCPP_RETURNG (g::VR_WEAPONS_ + 268);
							return;
						}
					}
					if (__indexg < 270.0f)
					{
						QCPP_RETURNG (g::VR_WEAPONS_ + 269);
						return;
					}
					if (__indexg < 271.0f)
					{
						QCPP_RETURNG (g::VR_WEAPONS_ + 270);
						return;
					}
					if (__indexg < 272.0f)
					{
						QCPP_RETURNG (g::VR_WEAPONS_ + 271);
						return;
					}
					if (__indexg < 273.0f)
					{
						QCPP_RETURNG (g::VR_WEAPONS_ + 272);
						return;
					}
				}
				if (__indexg < 280.0f)
				{
					if (__indexg < 277.0f)
					{
						if (__indexg < 274.0f)
						{
							QCPP_RETURNG (g::VR_WEAPONS_ + 273);
							return;
						}
						if (__indexg < 275.0f)
						{
							QCPP_RETURNG (g::VR_WEAPONS_ + 274);
							return;
						}
						if (__indexg < 276.0f)
						{
							QCPP_RETURNG (g::VR_WEAPONS_ + 275);
							return;
						}
					}
					if (__indexg < 277.0f)
					{
						QCPP_RETURNG (g::VR_WEAPONS_ + 276);
						return;
					}
					if (__indexg < 278.0f)
					{
						QCPP_RETURNG (g::VR_WEAPONS_ + 277);
						return;
					}
					if (__indexg < 279.0f)
					{
						QCPP_RETURNG (g::VR_WEAPONS_ + 278);
						return;
					}
				}
				if (__indexg < 283.0f)
				{
					if (__indexg < 280.0f)
					{
						QCPP_RETURNG (g::VR_WEAPONS_ + 279);
						return;
					}
					if (__indexg < 281.0f)
					{
						QCPP_RETURNG (g::VR_WEAPONS_ + 280);
						return;
					}
					if (__indexg < 282.0f)
					{
						QCPP_RETURNG (g::VR_WEAPONS_ + 281);
						return;
					}
				}
				if (__indexg < 283.0f)
				{
					QCPP_RETURNG (g::VR_WEAPONS_ + 282);
					return;
				}
				if (__indexg < 284.0f)
				{
					QCPP_RETURNG (g::VR_WEAPONS_ + 283);
					return;
				}
				if (__indexg < 285.0f)
				{
					QCPP_RETURNG (g::VR_WEAPONS_ + 284);
					return;
				}
				if (__indexg < 286.0f)
				{
					QCPP_RETURNG (g::VR_WEAPONS_ + 285);
					return;
				}
			}
			if (__indexg < 300.0f)
			{
				if (__indexg < 293.0f)
				{
					if (__indexg < 290.0f)
					{
						if (__indexg < 287.0f)
						{
							QCPP_RETURNG (g::VR_WEAPONS_ + 286);
							return;
						}
						if (__indexg < 288.0f)
						{
							QCPP_RETURNG (g::VR_WEAPONS_ + 287);
							return;
						}
						if (__indexg < 289.0f)
						{
							QCPP_RETURNG (g::VR_WEAPONS_ + 288);
							return;
						}
					}
					if (__indexg < 290.0f)
					{
						QCPP_RETURNG (g::VR_WEAPONS_ + 289);
						return;
					}
					if (__indexg < 291.0f)
					{
						QCPP_RETURNG (g::VR_WEAPONS_ + 290);
						return;
					}
					if (__indexg < 292.0f)
					{
						QCPP_RETURNG (g::VR_WEAPONS_ + 291);
						return;
					}
				}
				if (__indexg < 296.0f)
				{
					if (__indexg < 293.0f)
					{
						QCPP_RETURNG (g::VR_WEAPONS_ + 292);
						return;
					}
					if (__indexg < 294.0f)
					{
						QCPP_RETURNG (g::VR_WEAPONS_ + 293);
						return;
					}
					if (__indexg < 295.0f)
					{
						QCPP_RETURNG (g::VR_WEAPONS_ + 294);
						return;
					}
				}
				if (__indexg < 296.0f)
				{
					QCPP_RETURNG (g::VR_WEAPONS_ + 295);
					return;
				}
				if (__indexg < 297.0f)
				{
					QCPP_RETURNG (g::VR_WEAPONS_ + 296);
					return;
				}
				if (__indexg < 298.0f)
				{
					QCPP_RETURNG (g::VR_WEAPONS_ + 297);
					return;
				}
				if (__indexg < 299.0f)
				{
					QCPP_RETURNG (g::VR_WEAPONS_ + 298);
					return;
				}
			}
			if (__indexg < 306.0f)
			{
				if (__indexg < 303.0f)
				{
					if (__indexg < 300.0f)
					{
						QCPP_RETURNG (g::VR_WEAPONS_ + 299);
						return;
					}
					if (__indexg < 301.0f)
					{
						QCPP_RETURNG (g::VR_WEAPONS_ + 300);
						return;
					}
					if (__indexg < 302.0f)
					{
						QCPP_RETURNG (g::VR_WEAPONS_ + 301);
						return;
					}
				}
				if (__indexg < 303.0f)
				{
					QCPP_RETURNG (g::VR_WEAPONS_ + 302);
					return;
				}
				if (__indexg < 304.0f)
				{
					QCPP_RETURNG (g::VR_WEAPONS_ + 303);
					return;
				}
				if (__indexg < 305.0f)
				{
					QCPP_RETURNG (g::VR_WEAPONS_ + 304);
					return;
				}
			}
			if (__indexg < 309.0f)
			{
				if (__indexg < 306.0f)
				{
					QCPP_RETURNG (g::VR_WEAPONS_ + 305);
					return;
				}
				if (__indexg < 307.0f)
				{
					QCPP_RETURNG (g::VR_WEAPONS_ + 306);
					return;
				}
				if (__indexg < 308.0f)
				{
					QCPP_RETURNG (g::VR_WEAPONS_ + 307);
					return;
				}
			}
			if (__indexg < 309.0f)
			{
				QCPP_RETURNG (g::VR_WEAPONS_ + 308);
				return;
			}
			if (__indexg < 310.0f)
			{
				QCPP_RETURNG (g::VR_WEAPONS_ + 309);
				return;
			}
			if (__indexg < 311.0f)
			{
				QCPP_RETURNG (g::VR_WEAPONS_ + 310);
				return;
			}
			if (__indexg < 312.0f)
			{
				QCPP_RETURNG (g::VR_WEAPONS_ + 311);
				return;
			}
		}
		if (__indexg < 365.0f)
		{
			if (__indexg < 339.0f)
			{
				if (__indexg < 326.0f)
				{
					if (__indexg < 319.0f)
					{
						if (__indexg < 316.0f)
						{
							if (__indexg < 313.0f)
							{
								QCPP_RETURNG (g::VR_WEAPONS_ + 312);
								return;
							}
							if (__indexg < 314.0f)
							{
								QCPP_RETURNG (g::VR_WEAPONS_ + 313);
								return;
							}
							if (__indexg < 315.0f)
							{
								QCPP_RETURNG (g::VR_WEAPONS_ + 314);
								return;
							}
						}
						if (__indexg < 316.0f)
						{
							QCPP_RETURNG (g::VR_WEAPONS_ + 315);
							return;
						}
						if (__indexg < 317.0f)
						{
							QCPP_RETURNG (g::VR_WEAPONS_ + 316);
							return;
						}
						if (__indexg < 318.0f)
						{
							QCPP_RETURNG (g::VR_WEAPONS_ + 317);
							return;
						}
					}
					if (__indexg < 322.0f)
					{
						if (__indexg < 319.0f)
						{
							QCPP_RETURNG (g::VR_WEAPONS_ + 318);
							return;
						}
						if (__indexg < 320.0f)
						{
							QCPP_RETURNG (g::VR_WEAPONS_ + 319);
							return;
						}
						if (__indexg < 321.0f)
						{
							QCPP_RETURNG (g::VR_WEAPONS_ + 320);
							return;
						}
					}
					if (__indexg < 322.0f)
					{
						QCPP_RETURNG (g::VR_WEAPONS_ + 321);
						return;
					}
					if (__indexg < 323.0f)
					{
						QCPP_RETURNG (g::VR_WEAPONS_ + 322);
						return;
					}
					if (__indexg < 324.0f)
					{
						QCPP_RETURNG (g::VR_WEAPONS_ + 323);
						return;
					}
					if (__indexg < 325.0f)
					{
						QCPP_RETURNG (g::VR_WEAPONS_ + 324);
						return;
					}
				}
				if (__indexg < 332.0f)
				{
					if (__indexg < 329.0f)
					{
						if (__indexg < 326.0f)
						{
							QCPP_RETURNG (g::VR_WEAPONS_ + 325);
							return;
						}
						if (__indexg < 327.0f)
						{
							QCPP_RETURNG (g::VR_WEAPONS_ + 326);
							return;
						}
						if (__indexg < 328.0f)
						{
							QCPP_RETURNG (g::VR_WEAPONS_ + 327);
							return;
						}
					}
					if (__indexg < 329.0f)
					{
						QCPP_RETURNG (g::VR_WEAPONS_ + 328);
						return;
					}
					if (__indexg < 330.0f)
					{
						QCPP_RETURNG (g::VR_WEAPONS_ + 329);
						return;
					}
					if (__indexg < 331.0f)
					{
						QCPP_RETURNG (g::VR_WEAPONS_ + 330);
						return;
					}
				}
				if (__indexg < 335.0f)
				{
					if (__indexg < 332.0f)
					{
						QCPP_RETURNG (g::VR_WEAPONS_ + 331);
						return;
					}
					if (__indexg < 333.0f)
					{
						QCPP_RETURNG (g::VR_WEAPONS_ + 332);
						return;
					}
					if (__indexg < 334.0f)
					{
						QCPP_RETURNG (g::VR_WEAPONS_ + 333);
						return;
					}
				}
				if (__indexg < 335.0f)
				{
					QCPP_RETURNG (g::VR_WEAPONS_ + 334);
					return;
				}
				if (__indexg < 336.0f)
				{
					QCPP_RETURNG (g::VR_WEAPONS_ + 335);
					return;
				}
				if (__indexg < 337.0f)
				{
					QCPP_RETURNG (g::VR_WEAPONS_ + 336);
					return;
				}
				if (__indexg < 338.0f)
				{
					QCPP_RETURNG (g::VR_WEAPONS_ + 337);
					return;
				}
			}
			if (__indexg < 352.0f)
			{
				if (__indexg < 345.0f)
				{
					if (__indexg < 342.0f)
					{
						if (__indexg < 339.0f)
						{
							QCPP_RETURNG (g::VR_WEAPONS_ + 338);
							return;
						}
						if (__indexg < 340.0f)
						{
							QCPP_RETURNG (g::VR_WEAPONS_ + 339);
							return;
						}
						if (__indexg < 341.0f)
						{
							QCPP_RETURNG (g::VR_WEAPONS_ + 340);
							return;
						}
					}
					if (__indexg < 342.0f)
					{
						QCPP_RETURNG (g::VR_WEAPONS_ + 341);
						return;
					}
					if (__indexg < 343.0f)
					{
						QCPP_RETURNG (g::VR_WEAPONS_ + 342);
						return;
					}
					if (__indexg < 344.0f)
					{
						QCPP_RETURNG (g::VR_WEAPONS_ + 343);
						return;
					}
				}
				if (__indexg < 348.0f)
				{
					if (__indexg < 345.0f)
					{
						QCPP_RETURNG (g::VR_WEAPONS_ + 344);
						return;
					}
					if (__indexg < 346.0f)
					{
						QCPP_RETURNG (g::VR_WEAPONS_ + 345);
						return;
					}
					if (__indexg < 347.0f)
					{
						QCPP_RETURNG (g::VR_WEAPONS_ + 346);
						return;
					}
				}
				if (__indexg < 348.0f)
				{
					QCPP_RETURNG (g::VR_WEAPONS_ + 347);
					return;
				}
				if (__indexg < 349.0f)
				{
					QCPP_RETURNG (g::VR_WEAPONS_ + 348);
					return;
				}
				if (__indexg < 350.0f)
				{
					QCPP_RETURNG (g::VR_WEAPONS_ + 349);
					return;
				}
				if (__indexg < 351.0f)
				{
					QCPP_RETURNG (g::VR_WEAPONS_ + 350);
					return;
				}
			}
			if (__indexg < 358.0f)
			{
				if (__indexg < 355.0f)
				{
					if (__indexg < 352.0f)
					{
						QCPP_RETURNG (g::VR_WEAPONS_ + 351);
						return;
					}
					if (__indexg < 353.0f)
					{
						QCPP_RETURNG (g::VR_WEAPONS_ + 352);
						return;
					}
					if (__indexg < 354.0f)
					{
						QCPP_RETURNG (g::VR_WEAPONS_ + 353);
						return;
					}
				}
				if (__indexg < 355.0f)
				{
					QCPP_RETURNG (g::VR_WEAPONS_ + 354);
					return;
				}
				if (__indexg < 356.0f)
				{
					QCPP_RETURNG (g::VR_WEAPONS_ + 355);
					return;
				}
				if (__indexg < 357.0f)
				{
					QCPP_RETURNG (g::VR_WEAPONS_ + 356);
					return;
				}
			}
			if (__indexg < 361.0f)
			{
				if (__indexg < 358.0f)
				{
					QCPP_RETURNG (g::VR_WEAPONS_ + 357);
					return;
				}
				if (__indexg < 359.0f)
				{
					QCPP_RETURNG (g::VR_WEAPONS_ + 358);
					return;
				}
				if (__indexg < 360.0f)
				{
					QCPP_RETURNG (g::VR_WEAPONS_ + 359);
					return;
				}
			}
			if (__indexg < 361.0f)
			{
				QCPP_RETURNG (g::VR_WEAPONS_ + 360);
				return;
			}
			if (__indexg < 362.0f)
			{
				QCPP_RETURNG (g::VR_WEAPONS_ + 361);
				return;
			}
			if (__indexg < 363.0f)
			{
				QCPP_RETURNG (g::VR_WEAPONS_ + 362);
				return;
			}
			if (__indexg < 364.0f)
			{
				QCPP_RETURNG (g::VR_WEAPONS_ + 363);
				return;
			}
		}
		if (__indexg < 391.0f)
		{
			if (__indexg < 378.0f)
			{
				if (__indexg < 371.0f)
				{
					if (__indexg < 368.0f)
					{
						if (__indexg < 365.0f)
						{
							QCPP_RETURNG (g::VR_WEAPONS_ + 364);
							return;
						}
						if (__indexg < 366.0f)
						{
							QCPP_RETURNG (g::VR_WEAPONS_ + 365);
							return;
						}
						if (__indexg < 367.0f)
						{
							QCPP_RETURNG (g::VR_WEAPONS_ + 366);
							return;
						}
					}
					if (__indexg < 368.0f)
					{
						QCPP_RETURNG (g::VR_WEAPONS_ + 367);
						return;
					}
					if (__indexg < 369.0f)
					{
						QCPP_RETURNG (g::VR_WEAPONS_ + 368);
						return;
					}
					if (__indexg < 370.0f)
					{
						QCPP_RETURNG (g::VR_WEAPONS_ + 369);
						return;
					}
				}
				if (__indexg < 374.0f)
				{
					if (__indexg < 371.0f)
					{
						QCPP_RETURNG (g::VR_WEAPONS_ + 370);
						return;
					}
					if (__indexg < 372.0f)
					{
						QCPP_RETURNG (g::VR_WEAPONS_ + 371);
						return;
					}
					if (__indexg < 373.0f)
					{
						QCPP_RETURNG (g::VR_WEAPONS_ + 372);
						return;
					}
				}
				if (__indexg < 374.0f)
				{
					QCPP_RETURNG (g::VR_WEAPONS_ + 373);
					return;
				}
				if (__indexg < 375.0f)
				{
					QCPP_RETURNG (g::VR_WEAPONS_ + 374);
					return;
				}
				if (__indexg < 376.0f)
				{
					QCPP_RETURNG (g::VR_WEAPONS_ + 375);
					return;
				}
				if (__indexg < 377.0f)
				{
					QCPP_RETURNG (g::VR_WEAPONS_ + 376);
					return;
				}
			}
			if (__indexg < 384.0f)
			{
				if (__indexg < 381.0f)
				{
					if (__indexg < 378.0f)
					{
						QCPP_RETURNG (g::VR_WEAPONS_ + 377);
						return;
					}
					if (__indexg < 379.0f)
					{
						QCPP_RETURNG (g::VR_WEAPONS_ + 378);
						return;
					}
					if (__indexg < 380.0f)
					{
						QCPP_RETURNG (g::VR_WEAPONS_ + 379);
						return;
					}
				}
				if (__indexg < 381.0f)
				{
					QCPP_RETURNG (g::VR_WEAPONS_ + 380);
					return;
				}
				if (__indexg < 382.0f)
				{
					QCPP_RETURNG (g::VR_WEAPONS_ + 381);
					return;
				}
				if (__indexg < 383.0f)
				{
					QCPP_RETURNG (g::VR_WEAPONS_ + 382);
					return;
				}
			}
			if (__indexg < 387.0f)
			{
				if (__indexg < 384.0f)
				{
					QCPP_RETURNG (g::VR_WEAPONS_ + 383);
					return;
				}
				if (__indexg < 385.0f)
				{
					QCPP_RETURNG (g::VR_WEAPONS_ + 384);
					return;
				}
				if (__indexg < 386.0f)
				{
					QCPP_RETURNG (g::VR_WEAPONS_ + 385);
					return;
				}
			}
			if (__indexg < 387.0f)
			{
				QCPP_RETURNG (g::VR_WEAPONS_ + 386);
				return;
			}
			if (__indexg < 388.0f)
			{
				QCPP_RETURNG (g::VR_WEAPONS_ + 387);
				return;
			}
			if (__indexg < 389.0f)
			{
				QCPP_RETURNG (g::VR_WEAPONS_ + 388);
				return;
			}
			if (__indexg < 390.0f)
			{
				QCPP_RETURNG (g::VR_WEAPONS_ + 389);
				return;
			}
		}
		if (__indexg < 404.0f)
		{
			if (__indexg < 397.0f)
			{
				if (__indexg < 394.0f)
				{
					if (__indexg < 391.0f)
					{
						QCPP_RETURNG (g::VR_WEAPONS_ + 390);
						return;
					}
					if (__indexg < 392.0f)
					{
						QCPP_RETURNG (g::VR_WEAPONS_ + 391);
						return;
					}
					if (__indexg < 393.0f)
					{
						QCPP_RETURNG (g::VR_WEAPONS_ + 392);
						return;
					}
				}
				if (__indexg < 394.0f)
				{
					QCPP_RETURNG (g::VR_WEAPONS_ + 393);
					return;
				}
				if (__indexg < 395.0f)
				{
					QCPP_RETURNG (g::VR_WEAPONS_ + 394);
					return;
				}
				if (__indexg < 396.0f)
				{
					QCPP_RETURNG (g::VR_WEAPONS_ + 395);
					return;
				}
			}
			if (__indexg < 400.0f)
			{
				if (__indexg < 397.0f)
				{
					QCPP_RETURNG (g::VR_WEAPONS_ + 396);
					return;
				}
				if (__indexg < 398.0f)
				{
					QCPP_RETURNG (g::VR_WEAPONS_ + 397);
					return;
				}
				if (__indexg < 399.0f)
				{
					QCPP_RETURNG (g::VR_WEAPONS_ + 398);
					return;
				}
			}
			if (__indexg < 400.0f)
			{
				QCPP_RETURNG (g::VR_WEAPONS_ + 399);
				return;
			}
			if (__indexg < 401.0f)
			{
				QCPP_RETURNG (g::VR_WEAPONS_ + 400);
				return;
			}
			if (__indexg < 402.0f)
			{
				QCPP_RETURNG (g::VR_WEAPONS_ + 401);
				return;
			}
			if (__indexg < 403.0f)
			{
				QCPP_RETURNG (g::VR_WEAPONS_ + 402);
				return;
			}
		}
		if (__indexg < 410.0f)
		{
			if (__indexg < 407.0f)
			{
				if (__indexg < 404.0f)
				{
					QCPP_RETURNG (g::VR_WEAPONS_ + 403);
					return;
				}
				if (__indexg < 405.0f)
				{
					QCPP_RETURNG (g::VR_WEAPONS_ + 404);
					return;
				}
				if (__indexg < 406.0f)
				{
					QCPP_RETURNG (g::VR_WEAPONS_ + 405);
					return;
				}
			}
			if (__indexg < 407.0f)
			{
				QCPP_RETURNG (g::VR_WEAPONS_ + 406);
				return;
			}
			if (__indexg < 408.0f)
			{
				QCPP_RETURNG (g::VR_WEAPONS_ + 407);
				return;
			}
			if (__indexg < 409.0f)
			{
				QCPP_RETURNG (g::VR_WEAPONS_ + 408);
				return;
			}
		}
		if (__indexg < 413.0f)
		{
			if (__indexg < 410.0f)
			{
				QCPP_RETURNG (g::VR_WEAPONS_ + 409);
				return;
			}
			if (__indexg < 411.0f)
			{
				QCPP_RETURNG (g::VR_WEAPONS_ + 410);
				return;
			}
			if (__indexg < 412.0f)
			{
				QCPP_RETURNG (g::VR_WEAPONS_ + 411);
				return;
			}
		}
		if (__indexg < 413.0f)
		{
			QCPP_RETURNG (g::VR_WEAPONS_ + 412);
			return;
		}
		if (__indexg < 414.0f)
		{
			QCPP_RETURNG (g::VR_WEAPONS_ + 413);
			return;
		}
		if (__indexg < 415.0f)
		{
			QCPP_RETURNG (g::VR_WEAPONS_ + 414);
			return;
		}
		if (__indexg < 416.0f)
		{
			QCPP_RETURNG (g::VR_WEAPONS_ + 415);
			return;
		}
	}
	bi::error (bi::sprintf (qstr::bounds_check_failed_0_g_g, __indexg, 416.0f));
	QCPP_RETURNG (g::VR_WEAPONS_ + 415);
	return;
}


// vr_weaponutil.qc:9
float VR_WeaponUtil_Impl_GetEnemyDrops ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_WeaponUtil_Impl_GetEnemyDrops);
	// return cvar_hget(cvarh_vr_enemy_drops);
	F (OFS_PARM0) = G->cvarh_vr_enemy_drops;
	QCPP_BUILTIN (101945, 1, 241); // cvar_hget
	return F (OFS_RETURN);
}

// vr_weaponutil.qc:14
float VR_WeaponUtil_Impl_GetAmmoBoxDrops ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_WeaponUtil_Impl_GetAmmoBoxDrops);
	// return cvar_hget(cvarh_vr_ammobox_drops);
	F (OFS_PARM0) = G->cvarh_vr_ammobox_drops;
	QCPP_BUILTIN (101948, 1, 241); // cvar_hget
	return F (OFS_RETURN);
}

// vr_weaponutil.qc:45
float VR_WeaponUtil_IsValidWeaponId (float xWeaponId)
{
	const FnFrame frame (fnum::VR_WeaponUtil_IsValidWeaponId);
	// return (xWeaponId >= WID_FIST)
	// && (xWeaponId <= WID_LAST);
	return (xWeaponId >= 0.0f) && (xWeaponId <= 31.0f);
}

// vr_weaponutil.qc:51
float VR_WeaponUtil_EntHasWeapon (game::Ent xEnt, float xWeaponId)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_WeaponUtil_EntHasWeapon);
	float t0;
	// ASSERT(VR_WeaponUtil_IsValidWeaponId(xWeaponId));
	t0 = qc::VR_WeaponUtil_IsValidWeaponId (xWeaponId);
	if (!QI (t0))
	{
		bi::bprint (qstr::assertion_failure_nl_vr_weaponutil);
	}
	// if(!VR_Pack_WeaponAvailable(xWeaponId)) { return FALSE; }
	t0 = qc::VR_Pack_WeaponAvailable (xWeaponId);
	if (!QI (t0))
	{
		return 0.0f;
	}
	// if(xWeaponId == WID_FIST)
	if (xWeaponId == 0.0f)
	{
		// return TRUE;
		return G->TRUE_;
	}
	// return VR_ItemUtil_EntHasItem(xEnt, WeaponIdToItemId(xWeaponId));
	return qc::VR_ItemUtil_EntHasItem (xEnt, qc::WeaponIdToItemId (xWeaponId));
}

// vr_weaponutil.qc:65
float VR_WeaponUtil_EntIsEligibleForWeapon (game::Ent xEnt, float xWeaponId)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_WeaponUtil_EntIsEligibleForWeapon);
	bool t0;
	// if(xWeaponId == WID_FIST)    { return TRUE; }
	if (xWeaponId == 0.0f)
	{
		return G->TRUE_;
	}
	// if(xWeaponId == WID_AXE)     { return TRUE; }
	if (xWeaponId == 2.0f)
	{
		return G->TRUE_;
	}
	// if(xWeaponId == WID_SHOTGUN) { return TRUE; }
	if (xWeaponId == 4.0f)
	{
		return G->TRUE_;
	}
	// if(VR_ARK_Running()) { return VR_Pack_WeaponAvailable(xWeaponId); }
	t0 = qc::VR_ARK_Running () != 0.0f;
	if (t0)
	{
		return qc::VR_Pack_WeaponAvailable (xWeaponId);
	}
	// return VR_WeaponUtil_EntHasWeapon(xEnt, xWeaponId);
	return qc::VR_WeaponUtil_EntHasWeapon (xEnt, xWeaponId);
}

// vr_weaponutil.qc:81
void VR_WeaponUtil_EntAddWeapon (game::Ent xEnt, float xWeaponId)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_WeaponUtil_EntAddWeapon);
	// VR_ItemUtil_EntAddItem(xEnt, WeaponIdToItemId(xWeaponId));
	qc::VR_ItemUtil_EntAddItem (xEnt, qc::WeaponIdToItemId (xWeaponId));
	// }
}

// vr_weaponutil.qc:86
void VR_WeaponUtil_EntDelWeapon (game::Ent xEnt, float xWeaponId)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_WeaponUtil_EntDelWeapon);
	// VR_ItemUtil_EntDelItem(xEnt, WeaponIdToItemId(xWeaponId));
	qc::VR_ItemUtil_EntDelItem (xEnt, qc::WeaponIdToItemId (xWeaponId));
	// }
}

// vr_weaponutil.qc:98
game::Ent FindEntPlayerForDrop ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::FindEntPlayerForDrop);
	// if(VR_WeaponUtil_Impl_GetEnemyDrops() == QVR_ENEMYDROPS_DISABLE)
	F (OFS_RETURN) = qc::VR_WeaponUtil_Impl_GetEnemyDrops ();
	if (F (OFS_RETURN) == G->VR_ATT_DAGGER_)
	{
		// return world;
		return G->world;
	}
	// The killer when a player did it (party-aware loot, sysaudit A Items 1), else the first player (the party decides:
	// VR_Loot_Eligible).
	const game::Ent killer = qc::VR_Loot_Killer ();
	if (killer != G->world)
	{
		return killer;
	}
	return bi::find (G->world, fld::classname, qstr::player);
}

// Party-aware loot (sysaudit A Items 1): the player who killed decides what drops; with none (infighting, the world,
// a box rolled at spawn) any connected player does. The killer: damage_attacker when a player, or the player owning
// what hit (a missile, a thrown thing).
game::Ent VR_Loot_Killer ()
{
	QCPP_VM ();
	const game::Ent a = G->damage_attacker;
	if (a == G->world)
	{
		return G->world;
	}
	if (QCPP_SEQ (E (a)->classname, qstr::player))
	{
		return a;
	}
	const game::Ent o = E (a)->owner;
	if (o != G->world && QCPP_SEQ (E (o)->classname, qstr::player))
	{
		return o;
	}
	return G->world;
}

// decider: a player decides alone; anything else (world) asks every connected player. hasOnly: owns the weapon
// (VR_WeaponUtil_EntHasWeapon) instead of eligible for it.
bool VR_Loot_Eligible (game::Ent decider, float wid, bool hasOnly)
{
	QCPP_VM ();
	const auto ok = [wid, hasOnly] (game::Ent p)
	{
		return (hasOnly ? qc::VR_WeaponUtil_EntHasWeapon (p, wid) : qc::VR_WeaponUtil_EntIsEligibleForWeapon (p, wid)) !=
		       0.0f;
	};
	if (decider != G->world && QCPP_SEQ (E (decider)->classname, qstr::player))
	{
		return ok (decider);
	}
	for (game::Ent p = qc::VR_Player (); p != G->world; p = qc::VR_NextPlayer (p))
	{
		if (ok (p))
		{
			return true;
		}
	}
	return false;
}

// vr_weaponutil.qc:108
float TryEnemyDrop (game::Ent entEnemy, game::Ent entPlayer, float xWeapon, float xChance)
{
	QCPP_VM ();
	const FnFrame frame (fnum::TryEnemyDrop);
	float eligible, roll, t0;
	// if(!VR_Pack_WeaponAvailable(xWeapon)) { return FALSE; }
	t0 = qc::VR_Pack_WeaponAvailable (xWeapon);
	if (!QI (t0))
	{
		return 0.0f;
	}
	// if(VR_WeaponUtil_Impl_GetEnemyDrops() == QVR_ENEMYDROPS_DISABLE)
	F (OFS_RETURN) = qc::VR_WeaponUtil_Impl_GetEnemyDrops ();
	if (F (OFS_RETURN) == G->VR_ATT_DAGGER_)
	{
		// return FALSE;
		return 0.0f;
	}
	// float eligible = (VR_WeaponUtil_Impl_GetEnemyDrops() == QVR_ENEMYDROPS_ALWAYS) |
	F (OFS_RETURN) = qc::VR_WeaponUtil_Impl_GetEnemyDrops ();
	t0 = F (OFS_RETURN) == G->TRUE_;
	// (party-aware: the killer when entPlayer killed, else any connected player; VR_Loot_Eligible)
	eligible = (float)((int)t0 |
	                   (int)qc::VR_Loot_Eligible (entPlayer == qc::VR_Loot_Killer () ? entPlayer : G->world, xWeapon, false));
	// float roll = random(); // (the chance multiplier is ShouldDrop*'s, applied once)
	roll = qbi::random ();
	// if(eligible && (roll < xChance))
	if (eligible && (roll < xChance))
	{
		// CreateWeaponDrop(entEnemy, xWeapon, entEnemy.origin);
		qc::CreateWeaponDrop (entEnemy, xWeapon, E (entEnemy)->origin);
		// return TRUE;
		return G->TRUE_;
	}
	// return FALSE;
	return 0.0f;
}

// vr_weaponutil.qc:137
float TryAmmoBoxDropRule (game::Ent entAmmoBox, game::Ent entPlayer, float xWeapon, float xChance, float xRule)
{
	QCPP_VM ();
	const FnFrame frame (fnum::TryAmmoBoxDropRule);
	float t2 = F (78235); // (read before written on a path: the VM's slot)
	float eligible, roll, t0;
	glm::vec3 at;
	// if(!VR_Pack_WeaponAvailable(xWeapon)) { return FALSE; }
	t0 = qc::VR_Pack_WeaponAvailable (xWeapon);
	if (!QI (t0))
	{
		return 0.0f;
	}
	// if(VR_WeaponUtil_Impl_GetAmmoBoxDrops() == QVR_AMMOBOXDROPS_DISABLE)
	F (OFS_RETURN) = qc::VR_WeaponUtil_Impl_GetAmmoBoxDrops ();
	if (F (OFS_RETURN) == G->VR_ATT_DAGGER_)
	{
		// return FALSE;
		return 0.0f;
	}
	// float eligible = (VR_WeaponUtil_Impl_GetAmmoBoxDrops() == QVR_AMMOBOXDROPS_ALWAYS) |
	F (OFS_RETURN) = qc::VR_WeaponUtil_Impl_GetAmmoBoxDrops ();
	t0 = F (OFS_RETURN) == G->TRUE_;
	// (party-aware: a box has no opener when it rolls, so any connected player; VR_Loot_Eligible)
	eligible = (float)((int)t0 | (int)qc::VR_Loot_Eligible (G->world, xWeapon, false));
	// if(!VR_ARK_Running())
	t0 = qc::VR_ARK_Running ();
	if (!QI (t0))
	{
		// if(xRule == AMMOBOX_RULE_ANYONE) { eligible = TRUE; }
		if (xRule == 1.0f)
		{
			eligible = G->TRUE_;
		}
		// if(xRule == AMMOBOX_RULE_SSG_OR_SELF && VR_WeaponUtil_Impl_GetAmmoBoxDrops() != QVR_AMMOBOXDROPS_ALWAYS)
		t0 = xRule == 2.0f;
		if (QI (t0))
		{
			F (OFS_RETURN) = qc::VR_WeaponUtil_Impl_GetAmmoBoxDrops ();
			t2 = F (OFS_RETURN) != G->TRUE_;
		}
		if (t0 && t2)
		{
			// eligible = VR_WeaponUtil_EntHasWeapon(entPlayer, WID_SUPER_SHOTGUN) |
			// VR_WeaponUtil_EntHasWeapon(entPlayer, xWeapon);
			// (party-aware: anyone connected)
			eligible = (float)(qc::VR_Loot_Eligible (G->world, 5.0f, true) ||
			                   qc::VR_Loot_Eligible (G->world, xWeapon, true));
		}
		// float roll = random(); // (the chance multiplier is ShouldDrop*'s, applied once)
	}
	roll = qbi::random ();
	// if(eligible && (roll < xChance))
	if (eligible && (roll < xChance))
	{
		// vector at = entAmmoBox.origin + (entAmmoBox.mins + entAmmoBox.maxs) * 0.5;
		at = E (entAmmoBox)->origin + ((E (entAmmoBox)->mins + E (entAmmoBox)->maxs) * 0.5f);
		// at_z = entAmmoBox.origin_z + entAmmoBox.maxs_z + 10;
		at.z = (E (entAmmoBox)->origin.z + E (entAmmoBox)->maxs.z) + 10.0f;
		// CreateAmmoBoxWeaponDrop(entPlayer, xWeapon, at);
		qc::CreateAmmoBoxWeaponDrop (entPlayer, xWeapon, at);
		// return TRUE;
		return G->TRUE_;
	}
	// return FALSE;
	return 0.0f;
}

// vr_weaponutil.qc:175
float TryAmmoBoxDrop (game::Ent entAmmoBox, game::Ent entPlayer, float xWeapon, float xChance)
{
	const FnFrame frame (fnum::TryAmmoBoxDrop);
	// return TryAmmoBoxDropRule(entAmmoBox, entPlayer, xWeapon, xChance, AMMOBOX_RULE_OWNED);
	return qc::TryAmmoBoxDropRule (entAmmoBox, entPlayer, xWeapon, xChance, 0.0f);
}

// vr_weaponutil.qc:247
float WeaponIdToItemId (float wid)
{
	QCPP_VM ();
	const FnFrame frame (fnum::WeaponIdToItemId);
	// //
	// if(!VR_WROW_OK(wid)) { ASSERT(FALSE); return -1; }
	if (!((wid >= 0.0f) && (wid <= 31.0f)))
	{
		bi::bprint (qstr::assertion_failure_nl_weaponidtoitemid_at);
		return -1.0f;
	}
	// return VR_WEAPONS[wid].item;
	return (qc::ArrayGet_VR_WEAPONS ((wid * 13.0f) + 1.0f), F (OFS_RETURN));
}

// vr_weaponutil.qc:253
game::Str WeaponIdToModel (float wid, float xWeaponFlags)
{
	QCPP_VM ();
	const FnFrame frame (fnum::WeaponIdToModel);
	float t0;
	// //
	// if(!VR_WROW_OK(wid)) { ASSERT(FALSE); return ""; }
	if (!((wid >= 0.0f) && (wid <= 31.0f)))
	{
		bi::bprint (qstr::assertion_failure_nl_weaponidtomodel_at);
		return qstr::empty;
	}
	// xWeaponFlags = VR_Pack_WeaponFlags(wid, xWeaponFlags);
	xWeaponFlags = qc::VR_Pack_WeaponFlags (wid, xWeaponFlags);
	// if(wid == WID_SWORD && VR_ADMelee_Kind(xWeaponFlags)) { return VR_ADMelee_Model(VR_ADMelee_Kind(xWeaponFlags)); } // AD
	if (wid == 13.0f && qc::VR_ADMelee_Kind (xWeaponFlags))
	{
		return qc::VR_ADMelee_Model (qc::VR_ADMelee_Kind (xWeaponFlags));
	}
	// if(VR_IsADGun(wid)) { return VR_ADGun_Model(wid); } // AD support (vr_ad_guns_defs.qc)
	t0 = qc::VR_IsADGun (wid) != 0.0f;
	if (QI (t0))
	{
		return qc::VR_ADGun_Model (wid);
	}
	// if(VRHasBit(xWeaponFlags, QVR_WPNFLAG_USE_SECONDARY_AMMO)) { return VR_WEAPONS[wid].model2; }
	if (!((!(float)((int)xWeaponFlags & (int)1.0f)) != 0.0f))
	{
		return game::Str ((qc::ArrayGet_VR_WEAPONS ((wid * 13.0f) + 5.0f), I (OFS_RETURN)));
	}
	// return VR_WEAPONS[wid].model;
	return game::Str ((qc::ArrayGet_VR_WEAPONS ((wid * 13.0f) + 4.0f), I (OFS_RETURN)));
}

// syshands (2026-12-04): how many hands the weapon drawn with `model` takes, weapons.txt's `hands` key (0 any, 1 one
// hand only, 2 two required, 3 pairable: vr_weapons.inc; the engine's weapons::hands, whose rule this mirrors:
// Two-Handed: Not Allowed, 2h_mode 2, counts as one hand only). No such weapon: any.
float VR_WeaponHands (game::Str model)
{
	if (bi::weaponvalue (model, game::Str::engine ("2h_mode")) == 2.0f)
	{
		return 1.0f;
	}
	const float h = bi::weaponvalue (model, game::Str::engine ("hands"));
	return h >= 0.0f && h <= 3.0f ? qbi::floor (h) : 0.0f;
}

// Whether the weapon drawn with `model` is swung (weapons.txt's `melee` key).
float VR_WeaponMelee (game::Str model)
{
	return bi::weaponvalue (model, game::Str::engine ("melee")) != 0.0f ? 1.0f : 0.0f;
}

// vr_weaponutil.qc:263
float WeaponIdToAmmoId (float wid, float xWeaponFlags)
{
	QCPP_VM ();
	const FnFrame frame (fnum::WeaponIdToAmmoId);
	// //
	// if(!VR_WROW_OK(wid)) { ASSERT(FALSE); return AID_NONE; }
	if (!((wid >= 0.0f) && (wid <= 31.0f)))
	{
		bi::bprint (qstr::assertion_failure_nl_weaponidtoammoid_at);
		return 0.0f;
	}
	// xWeaponFlags = VR_Pack_WeaponFlags(wid, xWeaponFlags);
	xWeaponFlags = qc::VR_Pack_WeaponFlags (wid, xWeaponFlags);
	// if(VRHasBit(xWeaponFlags, QVR_WPNFLAG_USE_SECONDARY_AMMO)) { return VR_WEAPONS[wid].ammo2; }
	if (!((!(float)((int)xWeaponFlags & (int)1.0f)) != 0.0f))
	{
		return (qc::ArrayGet_VR_WEAPONS ((wid * 13.0f) + 3.0f), F (OFS_RETURN));
	}
	// return VR_WEAPONS[wid].ammo;
	return (qc::ArrayGet_VR_WEAPONS ((wid * 13.0f) + 2.0f), F (OFS_RETURN));
}

// vr_weaponutil.qc:271
float PlayerHasAmmoForWeapon (game::Ent xPlayer, float wid, float xWeaponFlags)
{
	QCPP_VM ();
	const FnFrame frame (fnum::PlayerHasAmmoForWeapon);
	float ammoId, t0;
	// ammoId = WeaponIdToAmmoId(wid, xWeaponFlags);
	ammoId = qc::WeaponIdToAmmoId (wid, xWeaponFlags);
	// if(ammoId == AID_NONE)
	if (ammoId == G->cVR_OffHand)
	{
		// return TRUE;
		return G->TRUE_;
	}
	// return VR_AmmoUtil_GetAmmoCountByAmmoId(xPlayer, ammoId) > 0;
	t0 = qc::VR_AmmoUtil_GetAmmoCountByAmmoId (xPlayer, ammoId) > 0.0f;
	return t0;
}

// vr_weaponutil.qc:284
float WeaponIdToThrowMult (float wid)
{
	QCPP_VM ();
	const FnFrame frame (fnum::WeaponIdToThrowMult);
	// //
	// if(!VR_WROW_OK(wid)) { ASSERT(FALSE); return 1; }
	if (!((wid >= 0.0f) && (wid <= 31.0f)))
	{
		bi::bprint (qstr::assertion_failure_nl_weaponidtothrowmult);
		return 1.0f;
	}
	// return VR_WEAPONS[wid].throwMult;
	return (qc::ArrayGet_VR_WEAPONS ((wid * 13.0f) + 7.0f), F (OFS_RETURN));
}

// vr_weaponutil.qc:290
float WeaponIdToThrowStabilizeDim (float wid)
{
	QCPP_VM ();
	const FnFrame frame (fnum::WeaponIdToThrowStabilizeDim);
	float ternary, t0;
	// //
	// if(!VR_WROW_OK(wid)) { ASSERT(FALSE); return 0; }
	if (!((wid >= 0.0f) && (wid <= 31.0f)))
	{
		bi::bprint (qstr::assertion_failure_nl);
		return 0.0f;
	}
	// return (VR_WEAPONS[wid].flags & VR_WROW_STABILIZE) ? 2 : 0;
	t0 = (float)((int)(qc::ArrayGet_VR_WEAPONS ((wid * 13.0f) + 12.0f), F (OFS_RETURN)) & (int)8.0f);
	if (t0 != 0.0f)
	{
		ternary = 2.0f;
		return ternary;
	}
	ternary = 0.0f;
	return ternary;
}

// vr_weaponutil.qc:296
float WeaponIdToThrowDamage (float wid)
{
	QCPP_VM ();
	const FnFrame frame (fnum::WeaponIdToThrowDamage);
	// //
	// if(!VR_WROW_OK(wid)) { ASSERT(FALSE); return 0; }
	if (!((wid >= 0.0f) && (wid <= 31.0f)))
	{
		bi::bprint (qstr::assertion_failure_nl_2);
		return 0.0f;
	}
	// return VR_WEAPONS[wid].throwDamage;
	return (qc::ArrayGet_VR_WEAPONS ((wid * 13.0f) + 8.0f), F (OFS_RETURN));
}

// vr_weaponutil.qc:302
float WeaponIdToThrowBounds (float wid)
{
	QCPP_VM ();
	const FnFrame frame (fnum::WeaponIdToThrowBounds);
	// //
	// if(!VR_WROW_OK(wid)) { ASSERT(FALSE); return 0; }
	if (!((wid >= 0.0f) && (wid <= 31.0f)))
	{
		bi::bprint (qstr::assertion_failure_nl_3);
		return 0.0f;
	}
	// return VR_WEAPONS[wid].throwBounds;
	return (qc::ArrayGet_VR_WEAPONS ((wid * 13.0f) + 9.0f), F (OFS_RETURN));
}

// vr_weaponutil.qc:308
float WeaponClassNameToWeaponId (game::Str wpnClassname)
{
	QCPP_VM ();
	const FnFrame frame (fnum::WeaponClassNameToWeaponId);
	float wid, t0;
	// if(wpnClassname != "")
	if (QI (QCPP_SNE (wpnClassname, qstr::empty)))
	{
		// for(float wid = WID_FIST; wid <= WID_LAST; wid++)
		wid = 0.0f;
		for (;;)
		{
			frame.loop ();
			if (!(wid <= 31.0f))
				break;
			// if(VR_WEAPONS[wid].classname == wpnClassname) { return wid; }
			t0 = QCPP_SEQ ((qc::ArrayGet_VR_WEAPONS (wid * 13.0f), I (OFS_RETURN)), wpnClassname);
			if (QI (t0))
			{
				return wid;
			}
			// }
			wid = wid + 1.0f;
		}
	}
	// ASSERT(FALSE);
	bi::bprint (qstr::assertion_failure_nl_4);
	// return WID_FIST;
	return 0.0f;
}

// vr_weaponutil.qc:322
float WeaponIdToInitialAmmoCount (float wid)
{
	QCPP_VM ();
	const FnFrame frame (fnum::WeaponIdToInitialAmmoCount);
	// //
	// if(!VR_WROW_OK(wid)) { ASSERT(FALSE); return -1; }
	if (!((wid >= 0.0f) && (wid <= 31.0f)))
	{
		bi::bprint (qstr::assertion_failure_nl_5);
		return -1.0f;
	}
	// return VR_WEAPONS[wid].initialAmmo;
	return (qc::ArrayGet_VR_WEAPONS ((wid * 13.0f) + 10.0f), F (OFS_RETURN));
}

// vr_weaponutil.qc:332
game::Str WeaponNameOf (float wid, float xWeaponFlags)
{
	QCPP_VM ();
	const FnFrame frame (fnum::WeaponNameOf);
	// if(wid == WID_SWORD && VR_ADMelee_Kind(xWeaponFlags))
	if (wid == 13.0f && qc::VR_ADMelee_Kind (xWeaponFlags))
	{
		// return VR_ADMelee_Name(VR_ADMelee_Kind(xWeaponFlags));
		return qc::VR_ADMelee_Name (qc::VR_ADMelee_Kind (xWeaponFlags));
	}
	// if(wid == WID_SWORD && (xWeaponFlags & QVR_WPNFLAG_USE_SECONDARY_AMMO))
	if ((wid == 13.0f) && (float)((int)xWeaponFlags & (int)G->TRUE_))
	{
		// return "Hell Knight's Sword";
		return qstr::hell_knight_s_sword;
	}
	// The drill (drillgun): the chainsaw's id with QVR_WPNFLAG_USE_SECONDARY_AMMO (Quake/vr/vr_drill.hpp).
	if (wid == 14.0f && ((int)xWeaponFlags & 1) != 0)
	{
		return game::Str::engine ("Drill");
	}
	// return WeaponIdToWeaponName(wid);
	return qc::WeaponIdToWeaponName (wid);
}

// vr_weaponutil.qc:345
game::Str WeaponIdToWeaponName (float wid)
{
	QCPP_VM ();
	const FnFrame frame (fnum::WeaponIdToWeaponName);
	float t0;
	// //
	// if(!VR_WROW_OK(wid)) { ASSERT(FALSE); return ""; }
	if (!((wid >= 0.0f) && (wid <= 31.0f)))
	{
		bi::bprint (qstr::assertion_failure_nl_6);
		return qstr::empty;
	}
	// if(VR_IsADGun(wid)) { return VR_ADGun_Name(wid); } // AD support (vr_ad_guns_defs.qc)
	t0 = qc::VR_IsADGun (wid) != 0.0f;
	if (QI (t0))
	{
		return qc::VR_ADGun_Name (wid);
	}
	// return VR_WEAPONS[wid].name;
	return game::Str ((qc::ArrayGet_VR_WEAPONS ((wid * 13.0f) + 6.0f), I (OFS_RETURN)));
}

// vr_weaponutil.qc:352
float WeaponSupportsSecondaryAmmoFlag (float wid)
{
	QCPP_VM ();
	const FnFrame frame (fnum::WeaponSupportsSecondaryAmmoFlag);
	float t0, t1;
	// //
	t1 = wid <= 31.0f;
	t0 = (wid >= 0.0f) && t1;
	// return VR_WROW_OK(wid) && (VR_WEAPONS[wid].flags & VR_WROW_SECONDARY);
	if (QI (t0))
	{
		t1 = (float)((int)(qc::ArrayGet_VR_WEAPONS ((wid * 13.0f) + 12.0f), F (OFS_RETURN)) & (int)1.0f);
	}
	return t0 && t1;
}

// vr_weaponutil.qc:357
float WeaponIdToSupportsReload (float wid)
{
	QCPP_VM ();
	const FnFrame frame (fnum::WeaponIdToSupportsReload);
	float ternary, t0;
	// //
	// if(!VR_WROW_OK(wid)) { ASSERT(FALSE); return -1; }
	if (!((wid >= 0.0f) && (wid <= 31.0f)))
	{
		bi::bprint (qstr::assertion_failure_nl_7);
		return -1.0f;
	}
	// return (VR_WEAPONS[wid].flags & VR_WROW_RELOAD) ? TRUE : FALSE;
	t0 = (float)((int)(qc::ArrayGet_VR_WEAPONS ((wid * 13.0f) + 12.0f), F (OFS_RETURN)) & (int)2.0f);
	if (t0 != 0.0f)
	{
		ternary = G->TRUE_;
		return ternary;
	}
	ternary = G->cVR_OffHand;
	return ternary;
}

// vr_weaponutil.qc:365
float VR_Reload_ModeOf (float wid)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_ModeOf);
	float own, ternary;
	// float own = -1;
	own = -1.0f;
	// if(wid == WID_SHOTGUN)               { own = cvar_hget(cvarh_vr_reload_mode_shot); }
	switch (qcpp_case (wid))
	{
		case 4:
			own = qbi::cvar_hget (G->cvarh_vr_reload_mode_shot);
			// else if(wid == WID_SUPER_SHOTGUN)    { own = cvar_hget(cvarh_vr_reload_mode_sshot); }
			break;
		case 5:
			own = qbi::cvar_hget (G->cvarh_vr_reload_mode_sshot);
			// else if(wid == WID_NAILGUN)          { own = cvar_hget(cvarh_vr_reload_mode_nail); }
			break;
		case 6:
			own = qbi::cvar_hget (G->cvarh_vr_reload_mode_nail);
			// else if(wid == WID_SUPER_NAILGUN)    { own = cvar_hget(cvarh_vr_reload_mode_snail); }
			break;
		case 7:
			own = qbi::cvar_hget (G->cvarh_vr_reload_mode_snail);
			// else if(wid == WID_GRENADE_LAUNCHER) { own = cvar_hget(cvarh_vr_reload_mode_gl); }
			break;
		case 8:
			own = qbi::cvar_hget (G->cvarh_vr_reload_mode_gl);
			// else if(wid == WID_PROXIMITY_GUN)    { own = cvar_hget(cvarh_vr_reload_mode_prox); }
			break;
		case 9:
			own = qbi::cvar_hget (G->cvarh_vr_reload_mode_prox);
			// else if(wid == WID_ROCKET_LAUNCHER)  { own = cvar_hget(cvarh_vr_reload_mode_rl); }
			break;
		case 10:
			own = qbi::cvar_hget (G->cvarh_vr_reload_mode_rl);
			// else if(wid == WID_LIGHTNING)        { own = cvar_hget(cvarh_vr_reload_mode_light); }
			break;
		case 11:
			own = qbi::cvar_hget (G->cvarh_vr_reload_mode_light);
			// else if(wid == WID_NAILPISTOL)       { own = cvar_hget(cvarh_vr_reload_mode_npistol); }
			break;
		case 29:
			own = qbi::cvar_hget (G->cvarh_vr_reload_mode_npistol);
			// else if(wid == WID_REVOLVER)         { own = cvar_hget(cvarh_vr_reload_mode_revolver); }
			break;
		case 31:
			own = qbi::cvar_hget (G->cvarh_vr_reload_mode_revolver);
			break;
	}
	// return own >= 0 ? own : cvar_hget(cvarh_vr_reload_mode);
	if (own >= 0.0f)
	{
		ternary = own;
		return ternary;
	}
	ternary = qbi::cvar_hget (G->cvarh_vr_reload_mode);
	return ternary;
}

// vr_weaponutil.qc:384
float VR_Reload_ModeOfInst (game::Ent self, float wid, game::Ent inst)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_ModeOfInst);
	// The pole lance shares the lightning weapon ID but feeds straight from the
	// pouch. It has no magazine to eject, pull or knock out in either hand.
	if (wid == 11.f && inst != G->world && qc::DW_LanceFedFromPouch (inst))
		return 0.f; // QVR_RELOADMODE_NONE
	float own, ternary;
	// float own = -1;
	own = -1.0f;
	// if(wid == WID_SUPER_SHOTGUN && AD_Widowmaker(inst))    { own = cvar_hget(cvarh_vr_reload_mode_widow); }
	if (wid == 5.0f && qc::AD_Widowmaker (self, inst))
	{
		own = qbi::cvar_hget (G->cvarh_vr_reload_mode_widow);
		// else if(wid == WID_LIGHTNING && AD_PlasmaGunInst(inst)) { own = cvar_hget(cvarh_vr_reload_mode_adplasma); }
	}
	else
	{
		if (wid == 11.0f && qc::AD_PlasmaGunInst (self, inst))
		{
			own = qbi::cvar_hget (G->cvarh_vr_reload_mode_adplasma);
			// else                                                    { return VR_Reload_ModeOf(wid); }
		}
		else
		{
			return qc::VR_Reload_ModeOf (wid);
			// return own >= 0 ? own : cvar_hget(cvarh_vr_reload_mode);
		}
	}
	if (own >= 0.0f)
	{
		ternary = own;
		return ternary;
	}
	ternary = qbi::cvar_hget (G->cvarh_vr_reload_mode);
	return ternary;
}

// vr_weaponutil.qc:395
float VR_Reload_BestMode ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_BestMode);
	float best;
	// float best = cvar_hget(cvarh_vr_reload_mode);
	best = qbi::cvar_hget (G->cvarh_vr_reload_mode);
	// best = max(best, cvar_hget(cvarh_vr_reload_mode_shot));
	best = qbi::max_ (best, qbi::cvar_hget (G->cvarh_vr_reload_mode_shot));
	// best = max(best, cvar_hget(cvarh_vr_reload_mode_sshot));
	best = qbi::max_ (best, qbi::cvar_hget (G->cvarh_vr_reload_mode_sshot));
	// best = max(best, cvar_hget(cvarh_vr_reload_mode_nail));
	best = qbi::max_ (best, qbi::cvar_hget (G->cvarh_vr_reload_mode_nail));
	// best = max(best, cvar_hget(cvarh_vr_reload_mode_snail));
	best = qbi::max_ (best, qbi::cvar_hget (G->cvarh_vr_reload_mode_snail));
	// best = max(best, cvar_hget(cvarh_vr_reload_mode_gl));
	best = qbi::max_ (best, qbi::cvar_hget (G->cvarh_vr_reload_mode_gl));
	// best = max(best, cvar_hget(cvarh_vr_reload_mode_prox));
	best = qbi::max_ (best, qbi::cvar_hget (G->cvarh_vr_reload_mode_prox));
	// best = max(best, cvar_hget(cvarh_vr_reload_mode_rl));
	best = qbi::max_ (best, qbi::cvar_hget (G->cvarh_vr_reload_mode_rl));
	// best = max(best, cvar_hget(cvarh_vr_reload_mode_light));
	best = qbi::max_ (best, qbi::cvar_hget (G->cvarh_vr_reload_mode_light));
	// best = max(best, cvar_hget(cvarh_vr_reload_mode_npistol));
	best = qbi::max_ (best, qbi::cvar_hget (G->cvarh_vr_reload_mode_npistol));
	// best = max(best, cvar_hget(cvarh_vr_reload_mode_revolver));
	best = qbi::max_ (best, qbi::cvar_hget (G->cvarh_vr_reload_mode_revolver));
	// best = max(best, cvar_hget(cvarh_vr_reload_mode_widow));
	best = qbi::max_ (best, qbi::cvar_hget (G->cvarh_vr_reload_mode_widow));
	// best = max(best, cvar_hget(cvarh_vr_reload_mode_adplasma));
	best = qbi::max_ (best, qbi::cvar_hget (G->cvarh_vr_reload_mode_adplasma));
	// return best;
	return best;
}

// vr_weaponutil.qc:413
float WeaponIdToSupportsReloadFlicking (float wid)
{
	QCPP_VM ();
	const FnFrame frame (fnum::WeaponIdToSupportsReloadFlicking);
	float ternary, t0;
	// //
	// if(!VR_WROW_OK(wid)) { ASSERT(FALSE); return -1; }
	if (!((wid >= 0.0f) && (wid <= 31.0f)))
	{
		bi::bprint (qstr::assertion_failure_nl_8);
		return -1.0f;
	}
	// return (VR_WEAPONS[wid].flags & VR_WROW_FLICK) ? TRUE : FALSE;
	t0 = (float)((int)(qc::ArrayGet_VR_WEAPONS ((wid * 13.0f) + 12.0f), F (OFS_RETURN)) & (int)4.0f);
	if (t0 != 0.0f)
	{
		ternary = G->TRUE_;
		return ternary;
	}
	ternary = G->cVR_OffHand;
	return ternary;
}

// vr_weaponutil.qc:419
float WeaponIdToBaseClipSize (float wid)
{
	QCPP_VM ();
	const FnFrame frame (fnum::WeaponIdToBaseClipSize);
	float t0;
	// //
	// if(!VR_WROW_OK(wid)) { ASSERT(FALSE); return -1; }
	if (!((wid >= 0.0f) && (wid <= 31.0f)))
	{
		bi::bprint (qstr::assertion_failure_nl_9);
		return -1.0f;
	}
	// if(wid == WID_GRUNTGUN)   { return VR_GruntGun_ClipSize(); } // a multiple of 3 (vr_enemyguns.qc)
	if (wid == 15.0f)
	{
		return qc::VR_GruntGun_ClipSize ();
	}
	// if(wid == WID_ENFRIFLE)   { return cvar_hget(cvarh_vr_enfrifle_ammo); }
	if (wid == 16.0f)
	{
		return qbi::cvar_hget (G->cvarh_vr_enfrifle_ammo);
	}
	// if(wid == WID_NAILPISTOL) { return VR_NailPistol_MagSize(); }
	if (wid == 29.0f)
	{
		return qc::VR_NailPistol_MagSize ();
	}
	// if(wid == WID_FLAREGUN)   { return VR_FlareGun_Barrels(); }
	if (wid == 30.0f)
	{
		return qc::VR_FlareGun_Barrels ();
	}
	// if(wid == WID_REVOLVER)   { return VR_Revolver_Chambers(); }
	if (wid == 31.0f)
	{
		return qc::VR_Revolver_Chambers ();
	}
	// if(VR_IsADGun(wid))       { return VR_ADGun_ClipSize(wid); } // AD support (vr_ad_guns_defs.qc)
	t0 = qc::VR_IsADGun (wid) != 0.0f;
	if (QI (t0))
	{
		return qc::VR_ADGun_ClipSize (wid);
	}
	// return VR_WEAPONS[wid].clip;
	return (qc::ArrayGet_VR_WEAPONS ((wid * 13.0f) + 11.0f), F (OFS_RETURN));
}

// vr_weaponutil.qc:435
float VR_ClipSizeOf (game::Ent self, float wid, game::Ent inst)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ClipSizeOf);
	// if(wid == WID_SUPER_SHOTGUN && AD_Widowmaker(inst))
	if (wid == 5.0f && qc::AD_Widowmaker (self, inst))
	{
		// return max(2, rint(cvar_hget(cvarh_vr_ad_widowmaker_tube)));
		return qbi::max_ (2.0f, qbi::rint (qbi::cvar_hget (G->cvarh_vr_ad_widowmaker_tube)));
	}
	// if(wid == WID_LIGHTNING && AD_PlasmaGunInst(inst))
	if (wid == 11.0f && qc::AD_PlasmaGunInst (self, inst))
	{
		// return max(1, rint(cvar_hget(cvarh_vr_ad_plasmagun_cell)));
		return qbi::max_ (1.0f, qbi::rint (qbi::cvar_hget (G->cvarh_vr_ad_plasmagun_cell)));
	}
	// return WeaponIdToBaseClipSize(wid);
	return qc::WeaponIdToBaseClipSize (wid);
}

// vr_weaponutil.qc:449
float VR_ClipSizeIn (game::Ent p, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ClipSizeIn);
	float t4;
	// return VR_ClipSizeOf(VRGetEntWeapon(p, xHand), VRGetEntWeaponInst(p, xHand));
	t4 = (E (p)->weapon * (xHand != G->cVR_OffHand)) + (E (p)->weapon2 * (xHand == G->cVR_OffHand));
	return qc::VR_ClipSizeOf (game::self (), t4, game::Ent (QI (qc::VRGetEntWeaponInst (p, xHand).bits ())));
}

// vr_weaponutil.qc:457
float WeaponIdToHolsterable (float wid, float xFlags)
{
	QCPP_VM ();
	const FnFrame frame (fnum::WeaponIdToHolsterable);
	// if(wid == WID_SWORD)
	if (wid == 13.0f)
	{
		// return VR_ADMelee_Holsterable(VR_ADMelee_Kind(xFlags));
		return qc::VR_ADMelee_Holsterable (qc::VR_ADMelee_Kind (xFlags));
	}
	// return TRUE;
	return G->TRUE_;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ArrayGet_VR_WEAPONS ()
{
	float* const qg = qcvm->globals;
	qc::ArrayGet_VR_WEAPONS (F (OFS_PARM0));
}
void VR_WeaponUtil_Impl_GetEnemyDrops ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_WeaponUtil_Impl_GetEnemyDrops ();
}
void VR_WeaponUtil_Impl_GetAmmoBoxDrops ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_WeaponUtil_Impl_GetAmmoBoxDrops ();
}
void VR_WeaponUtil_IsValidWeaponId ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_WeaponUtil_IsValidWeaponId (F (OFS_PARM0));
}
void VR_WeaponUtil_EntHasWeapon ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_WeaponUtil_EntHasWeapon (game::Ent (I (OFS_PARM0)), F (OFS_PARM1));
}
void VR_WeaponUtil_EntIsEligibleForWeapon ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_WeaponUtil_EntIsEligibleForWeapon (game::Ent (I (OFS_PARM0)), F (OFS_PARM1));
}
void VR_WeaponUtil_EntAddWeapon ()
{
	float* const qg = qcvm->globals;
	qc::VR_WeaponUtil_EntAddWeapon (game::Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void VR_WeaponUtil_EntDelWeapon ()
{
	float* const qg = qcvm->globals;
	qc::VR_WeaponUtil_EntDelWeapon (game::Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void FindEntPlayerForDrop ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::FindEntPlayerForDrop ().ofs ();
}
void TryEnemyDrop ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::TryEnemyDrop (game::Ent (I (OFS_PARM0)), game::Ent (I (OFS_PARM1)), F (OFS_PARM2), F (OFS_PARM3));
}
void TryAmmoBoxDropRule ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::TryAmmoBoxDropRule (game::Ent (I (OFS_PARM0)),
	                                         game::Ent (I (OFS_PARM1)),
	                                         F (OFS_PARM2),
	                                         F (OFS_PARM3),
	                                         F (OFS_PARM4));
}
void TryAmmoBoxDrop ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::TryAmmoBoxDrop (game::Ent (I (OFS_PARM0)), game::Ent (I (OFS_PARM1)), F (OFS_PARM2), F (OFS_PARM3));
}
void WeaponIdToItemId ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::WeaponIdToItemId (F (OFS_PARM0));
}
void WeaponIdToModel ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::WeaponIdToModel (F (OFS_PARM0), F (OFS_PARM1)).id ();
}
void WeaponIdToAmmoId ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::WeaponIdToAmmoId (F (OFS_PARM0), F (OFS_PARM1));
}
void PlayerHasAmmoForWeapon ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::PlayerHasAmmoForWeapon (game::Ent (I (OFS_PARM0)), F (OFS_PARM1), F (OFS_PARM2));
}
void WeaponIdToThrowMult ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::WeaponIdToThrowMult (F (OFS_PARM0));
}
void WeaponIdToThrowStabilizeDim ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::WeaponIdToThrowStabilizeDim (F (OFS_PARM0));
}
void WeaponIdToThrowDamage ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::WeaponIdToThrowDamage (F (OFS_PARM0));
}
void WeaponIdToThrowBounds ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::WeaponIdToThrowBounds (F (OFS_PARM0));
}
void WeaponClassNameToWeaponId ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::WeaponClassNameToWeaponId (game::Str (I (OFS_PARM0)));
}
void WeaponIdToInitialAmmoCount ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::WeaponIdToInitialAmmoCount (F (OFS_PARM0));
}
void WeaponNameOf ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::WeaponNameOf (F (OFS_PARM0), F (OFS_PARM1)).id ();
}
void WeaponIdToWeaponName ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::WeaponIdToWeaponName (F (OFS_PARM0)).id ();
}
void WeaponSupportsSecondaryAmmoFlag ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::WeaponSupportsSecondaryAmmoFlag (F (OFS_PARM0));
}
void WeaponIdToSupportsReload ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::WeaponIdToSupportsReload (F (OFS_PARM0));
}
void VR_Reload_ModeOf ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Reload_ModeOf (F (OFS_PARM0));
}
void VR_Reload_ModeOfInst ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Reload_ModeOfInst (game::self (), F (OFS_PARM0), game::Ent (I (OFS_PARM1)));
}
void VR_Reload_BestMode ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Reload_BestMode ();
}
void WeaponIdToSupportsReloadFlicking ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::WeaponIdToSupportsReloadFlicking (F (OFS_PARM0));
}
void WeaponIdToBaseClipSize ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::WeaponIdToBaseClipSize (F (OFS_PARM0));
}
void VR_ClipSizeOf ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_ClipSizeOf (game::self (), F (OFS_PARM0), game::Ent (I (OFS_PARM1)));
}
void VR_ClipSizeIn ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_ClipSizeIn (game::Ent (I (OFS_PARM0)), F (OFS_PARM1));
}
void WeaponIdToHolsterable ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::WeaponIdToHolsterable (F (OFS_PARM0), F (OFS_PARM1));
}
} // namespace qct
