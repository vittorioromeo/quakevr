// vr_rules_numbers.cpp -- the game code of QuakeC's vr_rules_numbers.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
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


// vr_rules_numbers.qc:32
float VR_RN_Row ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RN_Row);
	float ternary;
	float r = qc::VR_Ruleset ();
	if ((r >= 0.0f) && (r <= qk::VR_RULES_COPPER))
	{
		ternary = r;
		return ternary;
	}
	ternary = qk::VR_RULES_ID;
	return ternary;
}

// vr_rules_numbers.qc:42
float VR_RN_ArmorType (float xTier)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RN_ArmorType);
	[[maybe_unused]] glm::vec3 v5;
	[[maybe_unused]] glm::vec3 v6;
	[[maybe_unused]] glm::vec3 v7;
	glm::vec3 v4;
	// vr_rules_nums n = VR_RN[VR_RN_Row()];
	float t0 = qc::VR_RN_Row () * 12.0f;
	v4.x = F (g::VR_RN_ + game::arrayIndex (t0, 48));
	v4.y = F (g::VR_RN_ + game::arrayIndex (t0 + 1.0f, 48));
	v4.z = F (g::VR_RN_ + game::arrayIndex (t0 + 2.0f, 48));
	v5.x = F (g::VR_RN_ + game::arrayIndex (t0 + 3.0f, 48));
	v5.y = F (g::VR_RN_ + game::arrayIndex (t0 + 4.0f, 48));
	v5.z = F (g::VR_RN_ + game::arrayIndex (t0 + 5.0f, 48));
	v6.x = F (g::VR_RN_ + game::arrayIndex (t0 + 6.0f, 48));
	v6.y = F (g::VR_RN_ + game::arrayIndex (t0 + 7.0f, 48));
	v6.z = F (g::VR_RN_ + game::arrayIndex (t0 + 8.0f, 48));
	v7.x = F (g::VR_RN_ + game::arrayIndex (t0 + 9.0f, 48));
	v7.y = F (g::VR_RN_ + game::arrayIndex (t0 + 10.0f, 48));
	v7.z = F (g::VR_RN_ + game::arrayIndex (t0 + 11.0f, 48));
	glm::vec3 v0 = v4;
	if (xTier == 2.0f)
	{
		return v0.z;
	}
	return xTier == 1.0f ? v0.y : v0.x;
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
	v4.x = F (g::VR_RN_ + game::arrayIndex (t0, 48));
	v4.y = F (g::VR_RN_ + game::arrayIndex (t0 + 1.0f, 48));
	v4.z = F (g::VR_RN_ + game::arrayIndex (t0 + 2.0f, 48));
	v5.x = F (g::VR_RN_ + game::arrayIndex (t0 + 3.0f, 48));
	v5.y = F (g::VR_RN_ + game::arrayIndex (t0 + 4.0f, 48));
	v5.z = F (g::VR_RN_ + game::arrayIndex (t0 + 5.0f, 48));
	v6.x = F (g::VR_RN_ + game::arrayIndex (t0 + 6.0f, 48));
	v6.y = F (g::VR_RN_ + game::arrayIndex (t0 + 7.0f, 48));
	v6.z = F (g::VR_RN_ + game::arrayIndex (t0 + 8.0f, 48));
	v7.x = F (g::VR_RN_ + game::arrayIndex (t0 + 9.0f, 48));
	v7.y = F (g::VR_RN_ + game::arrayIndex (t0 + 10.0f, 48));
	v7.z = F (g::VR_RN_ + game::arrayIndex (t0 + 11.0f, 48));
	v0 = v4;
	v1 = v5;
	have = E (xPlayer)->armorvalue;
	if (have > 0.0f)
	{
		ternary = E (xPlayer)->armortype;
	}
	else
	{
		ternary = 0.0f;
	}
	type = ternary;
	if (!QI (v1.x))
	{
		if ((type * have) >= (xType * xValue))
		{
			ternary_77517 = 0.0f;
			return ternary_77517;
		}
		ternary_77517 = xValue;
		return ternary_77517;
	}
	if (xType < type)
	{
		t0 = (xType == v0.x) && (type == v0.z);
		if (t0 && (have > 40.0f))
		{
			return 0.0f;
		}
		t0 = (xType == v0.x) && (type == v0.y);
		if (t0 && (have > 60.0f))
		{
			return 0.0f;
		}
		t0 = (xType == v0.y) && (type == v0.z);
		if (!(t0 && (have > 100.0f)))
			goto s97338;
		return 0.0f;
	}
	if (xType == type)
	{
		if (!(xValue <= have))
			goto s97338;
		return 0.0f;
	}
	if (xValue < have)
	{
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
	// if(!VR_RN[VR_RN_Row()].rotOne)
	float t0 = qc::VR_RN_Row () * 12.0f;
	if (!QI (F (g::VR_RN_ + game::arrayIndex (t0 + 5.0f, 48))))
	{
		return 0.0f;
	}
	xPlayer.set (&qfields::vr_rn_rot, G->time + 5.0f);
	qc::VR_ItemUtil_EntAddItem (xPlayer, qk::IID_SUPERHEALTH);
	return 1.0f;
}

// vr_rules_numbers.qc:99
void VR_RN_PlayerFrame (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RN_PlayerFrame);
	if (!self->vr_rn_rot || G->time < self->vr_rn_rot)
	{
		return;
	}
	if (self->health > self->max_health)
	{
		self.set (&qfields::health, self->health - 1.0f);
		self.set (&qfields::vr_rn_rot, G->time + 1.0f);
		return;
	}
	self.set (&qfields::vr_rn_rot, 0.0f);
	qc::VR_ItemUtil_EntDelItem (self, qk::IID_SUPERHEALTH);
}

// vr_rules_numbers.qc:121
float VR_RN_KeyTake (Ent xPlayer, float xIid, float xHad)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RN_KeyTake);
	if ((xIid != qk::IID_KEY1) && (xIid != qk::IID_KEY2))
	{
		return !xHad;
	}
	float unit = xIid == qk::IID_KEY2 ? 16.0f : 1.0f;
	float extra = (float)((int)qbi::floor (E (xPlayer)->worldtype / unit) & (int)15.0f);
	if (!QI (xHad))
	{
		// (a stale count from keys lost otherwise)
		xPlayer.set (&qfields::worldtype, E (xPlayer)->worldtype - (extra * unit));
		return 1.0f;
	}
	// if(extra + 2 > VR_RN[VR_RN_Row()].keyStack)
	float t0 = extra + 2.0f;
	float t1 = qc::VR_RN_Row () * 12.0f;
	if (t0 > F (g::VR_RN_ + game::arrayIndex (t1 + 6.0f, 48)))
	{
		return 0.0f;
	}
	xPlayer.set (&qfields::worldtype, E (xPlayer)->worldtype + unit);
	return 1.0f;
}

// vr_rules_numbers.qc:143
float VR_RN_KeyCount (Ent xPlayer, float xIid, float xHas)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RN_KeyCount);
	if (!QI (xHas))
	{
		return 0.0f;
	}
	return ((float)((int)qbi::floor (E (xPlayer)->worldtype / (xIid == qk::IID_KEY2 ? 16.0f : 1.0f)) & (int)15.0f)) + 1.0f;
}

// vr_rules_numbers.qc:157
void VR_RN_MonsterNumbers (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RN_MonsterNumbers);
	[[maybe_unused]] glm::vec3 v8;
	[[maybe_unused]] glm::vec3 v9;
	glm::vec3 v10, v11;
	float row = qc::VR_RN_Row ();
	if (row == qk::VR_RULES_ID)
	{
		return;
	}
	// vr_rules_nums q = VR_RN[VR_RULES_ID], n = VR_RN[row];
	glm::vec3 v2 = QV (g::VR_RN_ + 6);
	glm::vec3 v3 = QV (g::VR_RN_ + 9);
	float t0 = row * 12.0f;
	v8.x = F (g::VR_RN_ + game::arrayIndex (t0, 48));
	v8.y = F (g::VR_RN_ + game::arrayIndex (t0 + 1.0f, 48));
	v8.z = F (g::VR_RN_ + game::arrayIndex (t0 + 2.0f, 48));
	v9.x = F (g::VR_RN_ + game::arrayIndex (t0 + 3.0f, 48));
	v9.y = F (g::VR_RN_ + game::arrayIndex (t0 + 4.0f, 48));
	v9.z = F (g::VR_RN_ + game::arrayIndex (t0 + 5.0f, 48));
	v10.x = F (g::VR_RN_ + game::arrayIndex (t0 + 6.0f, 48));
	v10.y = F (g::VR_RN_ + game::arrayIndex (t0 + 7.0f, 48));
	v10.z = F (g::VR_RN_ + game::arrayIndex (t0 + 8.0f, 48));
	v11.x = F (g::VR_RN_ + game::arrayIndex (t0 + 9.0f, 48));
	v11.y = F (g::VR_RN_ + game::arrayIndex (t0 + 10.0f, 48));
	v11.z = F (g::VR_RN_ + game::arrayIndex (t0 + 11.0f, 48));
	glm::vec3 v6 = v10;
	glm::vec3 v7 = v11;
	if (QCPP_SEQ (E (e)->classname, qstr::monster_army) && E (e)->health == v2.y)
	{
		e.set (&qfields::health, v6.y);
		return;
	}
	if (QCPP_SEQ (E (e)->classname, qstr::monster_dog) && E (e)->health == v2.z)
	{
		e.set (&qfields::health, v6.z);
		return;
	}
	if (QCPP_SEQ (E (e)->classname, qstr::monster_fish) && E (e)->health == v3.x)
	{
		e.set (&qfields::health, v7.x);
		return;
	}
	if (QCPP_SEQ (E (e)->classname, qstr::monster_knight) && E (e)->health == v3.y)
	{
		e.set (&qfields::health, v7.y);
	}
}

// vr_rules_numbers.qc:172
float VR_RN_LaserDamage ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RN_LaserDamage);
	// return VR_RN[VR_RN_Row()].laserDmg;
	float t0 = qc::VR_RN_Row () * 12.0f;
	return F (g::VR_RN_ + game::arrayIndex (t0 + 11.0f, 48));
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
