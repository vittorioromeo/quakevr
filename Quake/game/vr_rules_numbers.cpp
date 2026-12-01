// vr_rules_numbers.cpp -- the game code of QuakeC's vr_rules_numbers.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/vr.h"
#include "gview/vr_rules_numbers.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace g
{
constexpr int VR_RN_ = 5355;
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
constexpr int VR_RN_Row = 782;
constexpr int VR_RN_ArmorType = 783;
constexpr int VR_RN_ArmorTake = 784;
constexpr int VR_RN_MegaRot = 785;
constexpr int VR_RN_PlayerFrame = 786;
constexpr int VR_RN_KeyTake = 787;
constexpr int VR_RN_KeyCount = 788;
constexpr int VR_RN_MonsterNumbers = 789;
constexpr int VR_RN_LaserDamage = 790;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm bounds_check_failed_0_g_g {76598}; // "bounds check failed (0 <= %g < %g is false)\n"
constexpr game::StrImm monster_army {53651}; // "monster_army"
constexpr game::StrImm monster_dog {53519}; // "monster_dog"
constexpr game::StrImm monster_fish {53523}; // "monster_fish"
constexpr game::StrImm monster_knight {53524}; // "monster_knight"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// vr_rules_numbers.qc:21
void ArrayGet_VR_RN (float __indexg)
{
	QCPP_ENTERF (24779);
	// {
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 25.0f)
		{
			if (__indexg < 13.0f)
			{
				if (__indexg < 7.0f)
				{
					if (__indexg < 4.0f)
					{
						if (__indexg < 1.0f)
						{
							QCPP_RETURNG (g::VR_RN_);
							return;
						}
						if (__indexg < 2.0f)
						{
							QCPP_RETURNG (g::VR_RN_ + 1);
							return;
						}
						if (__indexg < 3.0f)
						{
							QCPP_RETURNG (g::VR_RN_ + 2);
							return;
						}
					}
					if (__indexg < 4.0f)
					{
						QCPP_RETURNG (g::VR_RN_ + 3);
						return;
					}
					if (__indexg < 5.0f)
					{
						QCPP_RETURNG (g::VR_RN_ + 4);
						return;
					}
					if (__indexg < 6.0f)
					{
						QCPP_RETURNG (g::VR_RN_ + 5);
						return;
					}
				}
				if (__indexg < 10.0f)
				{
					if (__indexg < 7.0f)
					{
						QCPP_RETURNG (g::VR_RN_ + 6);
						return;
					}
					if (__indexg < 8.0f)
					{
						QCPP_RETURNG (g::VR_RN_ + 7);
						return;
					}
					if (__indexg < 9.0f)
					{
						QCPP_RETURNG (g::VR_RN_ + 8);
						return;
					}
				}
				if (__indexg < 10.0f)
				{
					QCPP_RETURNG (g::VR_RN_ + 9);
					return;
				}
				if (__indexg < 11.0f)
				{
					QCPP_RETURNG (g::VR_RN_ + 10);
					return;
				}
				if (__indexg < 12.0f)
				{
					QCPP_RETURNG (g::VR_RN_ + 11);
					return;
				}
			}
			if (__indexg < 19.0f)
			{
				if (__indexg < 16.0f)
				{
					if (__indexg < 13.0f)
					{
						QCPP_RETURNG (g::VR_RN_ + 12);
						return;
					}
					if (__indexg < 14.0f)
					{
						QCPP_RETURNG (g::VR_RN_ + 13);
						return;
					}
					if (__indexg < 15.0f)
					{
						QCPP_RETURNG (g::VR_RN_ + 14);
						return;
					}
				}
				if (__indexg < 16.0f)
				{
					QCPP_RETURNG (g::VR_RN_ + 15);
					return;
				}
				if (__indexg < 17.0f)
				{
					QCPP_RETURNG (g::VR_RN_ + 16);
					return;
				}
				if (__indexg < 18.0f)
				{
					QCPP_RETURNG (g::VR_RN_ + 17);
					return;
				}
			}
			if (__indexg < 22.0f)
			{
				if (__indexg < 19.0f)
				{
					QCPP_RETURNG (g::VR_RN_ + 18);
					return;
				}
				if (__indexg < 20.0f)
				{
					QCPP_RETURNG (g::VR_RN_ + 19);
					return;
				}
				if (__indexg < 21.0f)
				{
					QCPP_RETURNG (g::VR_RN_ + 20);
					return;
				}
			}
			if (__indexg < 22.0f)
			{
				QCPP_RETURNG (g::VR_RN_ + 21);
				return;
			}
			if (__indexg < 23.0f)
			{
				QCPP_RETURNG (g::VR_RN_ + 22);
				return;
			}
			if (__indexg < 24.0f)
			{
				QCPP_RETURNG (g::VR_RN_ + 23);
				return;
			}
		}
		if (__indexg < 37.0f)
		{
			if (__indexg < 31.0f)
			{
				if (__indexg < 28.0f)
				{
					if (__indexg < 25.0f)
					{
						QCPP_RETURNG (g::VR_RN_ + 24);
						return;
					}
					if (__indexg < 26.0f)
					{
						QCPP_RETURNG (g::VR_RN_ + 25);
						return;
					}
					if (__indexg < 27.0f)
					{
						QCPP_RETURNG (g::VR_RN_ + 26);
						return;
					}
				}
				if (__indexg < 28.0f)
				{
					QCPP_RETURNG (g::VR_RN_ + 27);
					return;
				}
				if (__indexg < 29.0f)
				{
					QCPP_RETURNG (g::VR_RN_ + 28);
					return;
				}
				if (__indexg < 30.0f)
				{
					QCPP_RETURNG (g::VR_RN_ + 29);
					return;
				}
			}
			if (__indexg < 34.0f)
			{
				if (__indexg < 31.0f)
				{
					QCPP_RETURNG (g::VR_RN_ + 30);
					return;
				}
				if (__indexg < 32.0f)
				{
					QCPP_RETURNG (g::VR_RN_ + 31);
					return;
				}
				if (__indexg < 33.0f)
				{
					QCPP_RETURNG (g::VR_RN_ + 32);
					return;
				}
			}
			if (__indexg < 34.0f)
			{
				QCPP_RETURNG (g::VR_RN_ + 33);
				return;
			}
			if (__indexg < 35.0f)
			{
				QCPP_RETURNG (g::VR_RN_ + 34);
				return;
			}
			if (__indexg < 36.0f)
			{
				QCPP_RETURNG (g::VR_RN_ + 35);
				return;
			}
		}
		if (__indexg < 43.0f)
		{
			if (__indexg < 40.0f)
			{
				if (__indexg < 37.0f)
				{
					QCPP_RETURNG (g::VR_RN_ + 36);
					return;
				}
				if (__indexg < 38.0f)
				{
					QCPP_RETURNG (g::VR_RN_ + 37);
					return;
				}
				if (__indexg < 39.0f)
				{
					QCPP_RETURNG (g::VR_RN_ + 38);
					return;
				}
			}
			if (__indexg < 40.0f)
			{
				QCPP_RETURNG (g::VR_RN_ + 39);
				return;
			}
			if (__indexg < 41.0f)
			{
				QCPP_RETURNG (g::VR_RN_ + 40);
				return;
			}
			if (__indexg < 42.0f)
			{
				QCPP_RETURNG (g::VR_RN_ + 41);
				return;
			}
		}
		if (__indexg < 46.0f)
		{
			if (__indexg < 43.0f)
			{
				QCPP_RETURNG (g::VR_RN_ + 42);
				return;
			}
			if (__indexg < 44.0f)
			{
				QCPP_RETURNG (g::VR_RN_ + 43);
				return;
			}
			if (__indexg < 45.0f)
			{
				QCPP_RETURNG (g::VR_RN_ + 44);
				return;
			}
		}
		if (__indexg < 46.0f)
		{
			QCPP_RETURNG (g::VR_RN_ + 45);
			return;
		}
		if (__indexg < 47.0f)
		{
			QCPP_RETURNG (g::VR_RN_ + 46);
			return;
		}
		if (__indexg < 48.0f)
		{
			QCPP_RETURNG (g::VR_RN_ + 47);
			return;
		}
	}
	bi::error (bi::sprintf (qstr::bounds_check_failed_0_g_g, __indexg, 48.0f));
	QCPP_RETURNG (g::VR_RN_ + 47);
	return;
}


// vr_rules_numbers.qc:32
float VR_RN_Row ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RN_Row);
	float r, ternary;
	// float r = VR_Ruleset();
	r = qc::VR_Ruleset ();
	// return (r >= 0 && r <= VR_RULES_COPPER) ? r : VR_RULES_ID;
	if ((r >= 0.0f) && (r <= G->QVR_HS_LEFT_SHOULDER_HOLSTER_))
	{
		ternary = r;
		return ternary;
	}
	ternary = G->cVR_OffHand;
	return ternary;
}

// vr_rules_numbers.qc:42
float VR_RN_ArmorType (float xTier)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RN_ArmorType);
	float ternary, ternary_77513, t0;
	[[maybe_unused]] glm::vec3 v5;
	[[maybe_unused]] glm::vec3 v6;
	[[maybe_unused]] glm::vec3 v7;
	glm::vec3 v0, v4;
	// vr_rules_nums n = VR_RN[VR_RN_Row()];
	t0 = qc::VR_RN_Row () * 12.0f;
	v4.x = (qc::ArrayGet_VR_RN (t0), F (OFS_RETURN));
	v4.y = (qc::ArrayGet_VR_RN (t0 + 1.0f), F (OFS_RETURN));
	v4.z = (qc::ArrayGet_VR_RN (t0 + 2.0f), F (OFS_RETURN));
	v5.x = (qc::ArrayGet_VR_RN (t0 + 3.0f), F (OFS_RETURN));
	v5.y = (qc::ArrayGet_VR_RN (t0 + 4.0f), F (OFS_RETURN));
	v5.z = (qc::ArrayGet_VR_RN (t0 + 5.0f), F (OFS_RETURN));
	v6.x = (qc::ArrayGet_VR_RN (t0 + 6.0f), F (OFS_RETURN));
	v6.y = (qc::ArrayGet_VR_RN (t0 + 7.0f), F (OFS_RETURN));
	v6.z = (qc::ArrayGet_VR_RN (t0 + 8.0f), F (OFS_RETURN));
	v7.x = (qc::ArrayGet_VR_RN (t0 + 9.0f), F (OFS_RETURN));
	v7.y = (qc::ArrayGet_VR_RN (t0 + 10.0f), F (OFS_RETURN));
	v7.z = (qc::ArrayGet_VR_RN (t0 + 11.0f), F (OFS_RETURN));
	v0 = v4;
	// return xTier == 2 ? n.armorRed : xTier == 1 ? n.armorYellow : n.armorGreen;
	if (xTier == 2.0f)
	{
		ternary = v0.z;
		return ternary;
	}
	if (xTier == 1.0f)
	{
		ternary_77513 = v0.y;
	}
	else
	{
		ternary_77513 = v0.x;
	}
	ternary = ternary_77513;
	return ternary;
}

// vr_rules_numbers.qc:50
float VR_RN_ArmorTake (Ent xPlayer, float xType, float xValue)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RN_ArmorTake);
	float have, type, ternary, ternary_77517, ternary_77518, ternary_77519, t0;
	[[maybe_unused]] glm::vec3 v6;
	[[maybe_unused]] glm::vec3 v7;
	glm::vec3 v0, v1, v4, v5;
	// vr_rules_nums n = VR_RN[VR_RN_Row()];
	t0 = qc::VR_RN_Row () * 12.0f;
	v4.x = (qc::ArrayGet_VR_RN (t0), F (OFS_RETURN));
	v4.y = (qc::ArrayGet_VR_RN (t0 + 1.0f), F (OFS_RETURN));
	v4.z = (qc::ArrayGet_VR_RN (t0 + 2.0f), F (OFS_RETURN));
	v5.x = (qc::ArrayGet_VR_RN (t0 + 3.0f), F (OFS_RETURN));
	v5.y = (qc::ArrayGet_VR_RN (t0 + 4.0f), F (OFS_RETURN));
	v5.z = (qc::ArrayGet_VR_RN (t0 + 5.0f), F (OFS_RETURN));
	v6.x = (qc::ArrayGet_VR_RN (t0 + 6.0f), F (OFS_RETURN));
	v6.y = (qc::ArrayGet_VR_RN (t0 + 7.0f), F (OFS_RETURN));
	v6.z = (qc::ArrayGet_VR_RN (t0 + 8.0f), F (OFS_RETURN));
	v7.x = (qc::ArrayGet_VR_RN (t0 + 9.0f), F (OFS_RETURN));
	v7.y = (qc::ArrayGet_VR_RN (t0 + 10.0f), F (OFS_RETURN));
	v7.z = (qc::ArrayGet_VR_RN (t0 + 11.0f), F (OFS_RETURN));
	v0 = v4;
	v1 = v5;
	// float have = xPlayer.armorvalue;
	have = E (xPlayer)->armorvalue;
	// float type = have > 0 ? xPlayer.armortype : 0;
	if (have > 0.0f)
	{
		ternary = E (xPlayer)->armortype;
	}
	else
	{
		ternary = 0.0f;
	}
	type = ternary;
	// if(!n.armorBreaks)
	if (!QI (v1.x))
	{
		// return ((type * have) >= (xType * xValue)) ? 0 : xValue;
		if ((type * have) >= (xType * xValue))
		{
			ternary_77517 = 0.0f;
			return ternary_77517;
		}
		ternary_77517 = xValue;
		return ternary_77517;
	}
	// if(xType < type)
	if (xType < type)
	{
		// if(xType == n.armorGreen && type == n.armorRed && have > 40) return 0;
		t0 = (xType == v0.x) && (type == v0.z);
		if (t0 && (have > 40.0f))
		{
			return 0.0f;
		}
		// if(xType == n.armorGreen && type == n.armorYellow && have > 60) return 0;
		t0 = (xType == v0.x) && (type == v0.y);
		if (t0 && (have > 60.0f))
		{
			return 0.0f;
		}
		// if(xType == n.armorYellow && type == n.armorRed && have > 100) return 0;
		t0 = (xType == v0.y) && (type == v0.z);
		if (!(t0 && (have > 100.0f)))
			goto s97338;
		return 0.0f;
	}
	// else if(xType == type)
	if (xType == type)
	{
		// if(xValue <= have) return 0;
		if (!(xValue <= have))
			goto s97338;
		return 0.0f;
	}
	// else if(xValue < have)
	if (xValue < have)
	{
		// xValue = (xType == n.armorRed && type == n.armorGreen) ? floor((xValue * 3 + have) / 4) : floor((xValue + have) / 2);
		if ((xType == v0.z) && (type == v0.x))
		{
			t0 = qbi::floor (((xValue * 3.0f) + have) / 4.0f);
			ternary_77518 = t0;
		}
		else
		{
			ternary_77518 = qbi::floor ((xValue + have) / 2.0f);
		}
		xValue = ternary_77518;
	}
	// return n.armorMax > 0 ? min(xValue, n.armorMax) : xValue;
s97338:
	if (v1.y > 0.0f)
	{
		t0 = qbi::min_ (xValue, v1.y);
		ternary_77519 = t0;
		return ternary_77519;
	}
	ternary_77519 = xValue;
	return ternary_77519;
}

// vr_rules_numbers.qc:87
float VR_RN_MegaRot (Ent xPlayer)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RN_MegaRot);
	float t0;
	// if(!VR_RN[VR_RN_Row()].rotOne)
	t0 = qc::VR_RN_Row () * 12.0f;
	t0 = (qc::ArrayGet_VR_RN (t0 + 5.0f), F (OFS_RETURN));
	if (!QI (t0))
	{
		// return FALSE;
		return 0.0f;
	}
	// xPlayer.vr_rn_rot = time + 5;
	xPlayer.set (&qfields::vr_rn_rot, G->time + 5.0f);
	// VR_ItemUtil_EntAddItem(xPlayer, IID_SUPERHEALTH);
	qc::VR_ItemUtil_EntAddItem (xPlayer, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// return TRUE;
	return G->TRUE_;
}

// vr_rules_numbers.qc:99
void VR_RN_PlayerFrame (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RN_PlayerFrame);
	// if(!self.vr_rn_rot || time < self.vr_rn_rot)
	if (!self->vr_rn_rot || G->time < self->vr_rn_rot)
	{
		// return;
		return;
	}
	// if(self.health > self.max_health)
	if (self->health > self->max_health)
	{
		// self.health = self.health - 1;
		self.set (&qfields::health, self->health - 1.0f);
		// self.vr_rn_rot = time + 1;
		self.set (&qfields::vr_rn_rot, G->time + 1.0f);
		// return;
		return;
	}
	// self.vr_rn_rot = 0;
	self.set (&qfields::vr_rn_rot, 0.0f);
	// VR_ItemUtil_EntDelItem(self, IID_SUPERHEALTH);
	qc::VR_ItemUtil_EntDelItem (self, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// };
}

// vr_rules_numbers.qc:121
float VR_RN_KeyTake (Ent xPlayer, float xIid, float xHad)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RN_KeyTake);
	float unit, ternary, extra, t0, t1;
	// if(xIid != IID_KEY1 && xIid != IID_KEY2)
	if ((xIid != G->AID_LAVA_NAILS_) && (xIid != G->QVR_HS_RIGHT_HIP_HOLSTER_))
	{
		// return !xHad;
		return !xHad;
	}
	// float unit = xIid == IID_KEY2 ? 16 : 1;
	if (xIid == G->QVR_HS_RIGHT_HIP_HOLSTER_)
	{
		ternary = 16.0f;
	}
	else
	{
		ternary = 1.0f;
	}
	unit = ternary;
	// float extra = floor(xPlayer.worldtype / unit) & 15;
	extra = (float)((int)qbi::floor (E (xPlayer)->worldtype / unit) & (int)15.0f);
	// if(!xHad)
	if (!QI (xHad))
	{
		// xPlayer.worldtype = xPlayer.worldtype - extra * unit; // (a stale count from keys lost otherwise)
		t0 = E (xPlayer)->worldtype - (extra * unit);
		xPlayer.set (&qfields::worldtype, t0);
		// return TRUE;
		return G->TRUE_;
	}
	// if(extra + 2 > VR_RN[VR_RN_Row()].keyStack)
	t0 = extra + 2.0f;
	t1 = qc::VR_RN_Row () * 12.0f;
	t0 = t0 > (qc::ArrayGet_VR_RN (t1 + 6.0f), F (OFS_RETURN));
	if (QI (t0))
	{
		// return FALSE;
		return 0.0f;
	}
	// xPlayer.worldtype = xPlayer.worldtype + unit;
	xPlayer.set (&qfields::worldtype, E (xPlayer)->worldtype + unit);
	// return TRUE;
	return G->TRUE_;
}

// vr_rules_numbers.qc:143
float VR_RN_KeyCount (Ent xPlayer, float xIid, float xHas)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RN_KeyCount);
	float ternary, t0;
	// if(!xHas)
	if (!QI (xHas))
	{
		// return 0;
		return 0.0f;
	}
	// return (floor(xPlayer.worldtype / (xIid == IID_KEY2 ? 16 : 1)) & 15) + 1;
	t0 = E (xPlayer)->worldtype;
	if (xIid == G->QVR_HS_RIGHT_HIP_HOLSTER_)
	{
		ternary = 16.0f;
	}
	else
	{
		ternary = 1.0f;
	}
	t0 = (float)((int)qbi::floor (t0 / ternary) & (int)15.0f);
	return t0 + 1.0f;
}

// vr_rules_numbers.qc:157
void VR_RN_MonsterNumbers (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RN_MonsterNumbers);
	float row, t0;
	[[maybe_unused]] glm::vec3 v8;
	[[maybe_unused]] glm::vec3 v9;
	glm::vec3 v2, v3, v6, v7, v10, v11;
	// float row = VR_RN_Row();
	row = qc::VR_RN_Row ();
	// if(row == VR_RULES_ID)
	if (row == G->cVR_OffHand)
	{
		// return;
		return;
	}
	// vr_rules_nums q = VR_RN[VR_RULES_ID], n = VR_RN[row];
	v2 = QV (g::VR_RN_ + 6);
	v3 = QV (g::VR_RN_ + 9);
	t0 = row * 12.0f;
	v8.x = (qc::ArrayGet_VR_RN (t0), F (OFS_RETURN));
	v8.y = (qc::ArrayGet_VR_RN (t0 + 1.0f), F (OFS_RETURN));
	v8.z = (qc::ArrayGet_VR_RN (t0 + 2.0f), F (OFS_RETURN));
	v9.x = (qc::ArrayGet_VR_RN (t0 + 3.0f), F (OFS_RETURN));
	v9.y = (qc::ArrayGet_VR_RN (t0 + 4.0f), F (OFS_RETURN));
	v9.z = (qc::ArrayGet_VR_RN (t0 + 5.0f), F (OFS_RETURN));
	v10.x = (qc::ArrayGet_VR_RN (t0 + 6.0f), F (OFS_RETURN));
	v10.y = (qc::ArrayGet_VR_RN (t0 + 7.0f), F (OFS_RETURN));
	v10.z = (qc::ArrayGet_VR_RN (t0 + 8.0f), F (OFS_RETURN));
	v11.x = (qc::ArrayGet_VR_RN (t0 + 9.0f), F (OFS_RETURN));
	v11.y = (qc::ArrayGet_VR_RN (t0 + 10.0f), F (OFS_RETURN));
	v11.z = (qc::ArrayGet_VR_RN (t0 + 11.0f), F (OFS_RETURN));
	v6 = v10;
	v7 = v11;
	// if(e.classname == "monster_army" && e.health == q.hpArmy) e.health = n.hpArmy;
	if (QCPP_SEQ (E (e)->classname, qstr::monster_army) && E (e)->health == v2.y)
	{
		e.set (&qfields::health, v6.y);
		// };
		return;
	}
	// else if(e.classname == "monster_dog" && e.health == q.hpDog) e.health = n.hpDog;
	if (QCPP_SEQ (E (e)->classname, qstr::monster_dog) && E (e)->health == v2.z)
	{
		e.set (&qfields::health, v6.z);
		// };
		return;
	}
	// else if(e.classname == "monster_fish" && e.health == q.hpFish) e.health = n.hpFish;
	if (QCPP_SEQ (E (e)->classname, qstr::monster_fish) && E (e)->health == v3.x)
	{
		e.set (&qfields::health, v7.x);
		// };
		return;
	}
	// else if(e.classname == "monster_knight" && e.health == q.hpKnight) e.health = n.hpKnight;
	if (QCPP_SEQ (E (e)->classname, qstr::monster_knight) && E (e)->health == v3.y)
	{
		e.set (&qfields::health, v7.y);
	}
	// };
}

// vr_rules_numbers.qc:172
float VR_RN_LaserDamage ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RN_LaserDamage);
	float t0;
	// return VR_RN[VR_RN_Row()].laserDmg;
	t0 = qc::VR_RN_Row () * 12.0f;
	return (qc::ArrayGet_VR_RN (t0 + 11.0f), F (OFS_RETURN));
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ArrayGet_VR_RN ()
{
	float* const qg = qcvm->globals;
	qc::ArrayGet_VR_RN (F (OFS_PARM0));
}
void VR_RN_Row ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_RN_Row ();
}
void VR_RN_ArmorType ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_RN_ArmorType (F (OFS_PARM0));
}
void VR_RN_ArmorTake ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_RN_ArmorTake (Ent (I (OFS_PARM0)), F (OFS_PARM1), F (OFS_PARM2));
}
void VR_RN_MegaRot ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_RN_MegaRot (Ent (I (OFS_PARM0)));
}
void VR_RN_PlayerFrame ()
{
	float* const qg = qcvm->globals;
	qc::VR_RN_PlayerFrame (game::self ());
	QCPP_DONEG ();
}
void VR_RN_KeyTake ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_RN_KeyTake (Ent (I (OFS_PARM0)), F (OFS_PARM1), F (OFS_PARM2));
}
void VR_RN_KeyCount ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_RN_KeyCount (Ent (I (OFS_PARM0)), F (OFS_PARM1), F (OFS_PARM2));
}
void VR_RN_MonsterNumbers ()
{
	float* const qg = qcvm->globals;
	qc::VR_RN_MonsterNumbers (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_RN_LaserDamage ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_RN_LaserDamage ();
}
} // namespace qct
