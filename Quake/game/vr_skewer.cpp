// vr_skewer.cpp -- the game code of QuakeC's vr_skewer.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/vr.h"
#include "decls/vr_armedgrunt.h"
#include "decls/vr_carry.h"
#include "decls/vr_melee.h"
#include "decls/vr_smallgibs.h"
#include "decls/vr_util.h"
#include "decls/vr_wpnholster.h"
#include "decls/weapons.h"
#include "gview/vr_skewer.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int angles = 19;
constexpr int classname = 28;
} // namespace fld
namespace qb
{
constexpr int weaponvalue = 125;
constexpr int makevectors = 2;
constexpr int setorigin = 3;
constexpr int traceline = 15;
constexpr int sprintf = 65;
constexpr int dprint = 22;
constexpr int skewerplace = 115;
constexpr int find = 17;
constexpr int carryreach = 199;
constexpr int nextent = 41;
constexpr int carryfit = 113;
constexpr int skewerhold = 114;
constexpr int hitmodel_any = 214;
constexpr int embedsay = 294;
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_Skewer_ToBasis = 3783;
constexpr int VR_Skewer_FromBasis = 3784;
constexpr int VR_Skewer_Bit = 3785;
constexpr int VR_Skewer_HasBlade = 3786;
constexpr int VR_Skewer_Most = 3787;
constexpr int VR_Skewer_CutBlade = 3788;
constexpr int VR_Skewer_Radius = 3789;
constexpr int VR_Skewer_Mass = 3790;
constexpr int VR_Skewer_Place0 = 3791;
constexpr int VR_Skewer_Back = 3792;
constexpr int VR_Skewer_Basis = 3793;
constexpr int VR_Skewer_Line = 3794;
constexpr int VR_Skewer_SetAt = 3795;
constexpr int VR_Skewer_Place = 3796;
constexpr int VR_Skewer_Clear = 3797;
constexpr int VR_Skewer_Off = 3798;
constexpr int VR_Skewer_Take = 3799;
constexpr int VR_Skewer_Find = 3800;
constexpr int VR_Skewer_Gripper = 3801;
constexpr int VR_Skewer_ForGrip = 3802;
constexpr int VR_Skewer_GripEnd = 3803;
constexpr int VR_Skewer_Grip = 3804;
constexpr int VR_Skewer_ThrownBounce = 3805;
constexpr int VR_Skewer_Impact = 3806;
constexpr int VR_Skewer_Tally = 3807;
constexpr int VR_Skewer_Fling = 3808;
constexpr int VR_Skewer_Think = 3809;
constexpr int VR_Skewer_FreeSlot = 3810;
constexpr int VR_Skewer_Thrust = 3811;
constexpr int VR_Skewer_Through = 3812;
constexpr int VR_Skewer_Can = 3813;
constexpr int VR_Skewer_GoesBy = 3814;
constexpr int VR_Skewer_SweepPasses = 3815;
constexpr int VR_Skewer_AirTarget = 3816;
constexpr int VR_Skewer_Blow = 3817;
constexpr int VR_Skewer_SwingHit = 3818;
constexpr int VR_Skewer_CutOn = 3819;
constexpr int VR_Skewer_AllOff = 3820;
} // namespace fnum
using game::FnFrame;
using game::Ent;
} // namespace

namespace qc
{

// vr_skewer.qc:70
glm::vec3 VR_Skewer_ToBasis (glm::vec3 d)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Skewer_ToBasis, 4);
	glm::vec3 r;
	// r_x = d * v_forward;
	r.x = qdot(d, G->v_forward);
	// r_y = d * v_right;
	r.y = qdot(d, G->v_right);
	// r_z = d * v_up;
	r.z = qdot(d, G->v_up);
	// return r;
	return r;
}

// vr_skewer.qc:80
glm::vec3 VR_Skewer_FromBasis (glm::vec3 d)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Skewer_FromBasis, 6);
	glm::vec3 v0;
	// return v_forward * d_x + v_right * d_y + v_up * d_z;
	v0 = (G->v_forward * d.x) + (G->v_right * d.y);
	return v0 + (G->v_up * d.z);
}

// vr_skewer.qc:86
float VR_Skewer_Bit (float xSlot)
{
	const FnFrame frame (fnum::VR_Skewer_Bit, 2);
	float bit, i;
	// float bit = 1;
	bit = 1.0f;
	// for(float i = 0; i < xSlot; ++i)
	i = 0.0f;
	for (;;)
	{
		frame.loop (2);
		if (!(i < xSlot)) break;
		// bit = bit * 2;
		bit = bit * 2.0f;
		// }
		i = i + 1.0f;
	}
	// return bit;
	return bit;
}

// vr_skewer.qc:97
float VR_Skewer_HasBlade (int p, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Skewer_HasBlade, 17);
	float t14 = F(77516); // (read before written on a path: the VM's slot)
	float flags, t8, t9;
	// float flags = VRGetEntWeaponFlags(p, xHand);
	flags = (E(p)->weaponflags * (xHand != G->cVR_OffHand)) + (E(p)->weaponflags2 * (xHand == G->cVR_OffHand));
	// return !VRIsHandWeaponless(p, xHand) && !(flags & QVR_WPNFLAG_FOREGRIP_CARRIED) &&
	t9 = E(p)->weapon2 * (xHand == G->cVR_OffHand);
	t8 = !(((E(p)->weapon * (xHand != G->cVR_OffHand)) + t9) == 0.0f) && !(float)((int)flags & (int)G->VR_ATT_DAGGER_);
	if (QI(t8))
	{
		// VR_Attach_Embed(WeaponIdToModel(VRGetEntWeapon(p, xHand), flags), VRGetEntWeaponInst(p, xHand)) == AXESTICK_POINT;
		I(OFS_RETURN) = qc::WeaponIdToModel((E(p)->weapon * (xHand != G->cVR_OffHand)) + (E(p)->weapon2 * (xHand == G->cVR_OffHand)), flags);
		t14 = F(OFS_RETURN);
		I(OFS_RETURN) = qc::VRGetEntWeaponInst(p, xHand);
		F(OFS_RETURN) = qc::VR_Attach_Embed(QI(t14), QI(F(OFS_RETURN)));
		t14 = F(OFS_RETURN) == G->TRUE_;
	}
	return t8 && t14;
}

// vr_skewer.qc:105
float VR_Skewer_Most (int p, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Skewer_Most, 2);
	float most, own, ternary, ternary_77504, t13;
	// float most = cvar_hget(cvarh_vr_embed_skewer_most);
	most = qbi::cvar_hget(G->cvarh_vr_embed_skewer_most);
	// float own = VRIsHandWeaponless(p, xHand) ? 0 : weaponvalue(WeaponIdToModel(VRGetEntWeapon(p, xHand), VRGetEntWeaponFlags(p, xHand)), "skewer_most");
	if ((((E(p)->weapon * (xHand != G->cVR_OffHand)) + (E(p)->weapon2 * (xHand == G->cVR_OffHand))) == 0.0f) != 0.0f)
	{
		ternary = 0.0f;
	}
	else
	{
		t13 = (E(p)->weapon * (xHand != G->cVR_OffHand)) + (E(p)->weapon2 * (xHand == G->cVR_OffHand));
		ternary = QBUILTINF(qb::weaponvalue, QF(qc::WeaponIdToModel(t13, (E(p)->weaponflags * (xHand != G->cVR_OffHand)) + (E(p)->weaponflags2 * (xHand == G->cVR_OffHand)))), QSTR(58403, "skewer_most"));
	}
	own = ternary;
	// return own > 0 ? min(most, own) : most;
	if (own > 0.0f)
	{
		t13 = qbi::min_(most, own);
		ternary_77504 = t13;
		return ternary_77504;
	}
	ternary_77504 = most;
	return ternary_77504;
}

// vr_skewer.qc:113
float VR_Skewer_CutBlade (int p, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Skewer_CutBlade, 2);
	float t12 = F(77516); // (read before written on a path: the VM's slot)
	float on, flags, kind, t4, t13, t14;
	// float on = cvar_hget(cvarh_vr_embed_cuton);
	on = qbi::cvar_hget(G->cvarh_vr_embed_cuton);
	// float flags = VRGetEntWeaponFlags(p, xHand);
	flags = (E(p)->weaponflags * (xHand != G->cVR_OffHand)) + (E(p)->weaponflags2 * (xHand == G->cVR_OffHand));
	// if(on <= 0 || VRIsHandWeaponless(p, xHand) || (flags & QVR_WPNFLAG_FOREGRIP_CARRIED))
	t4 = on <= 0.0f;
	if (!QI(t4))
	{
		t12 = ((E(p)->weapon * (xHand != G->cVR_OffHand)) + (E(p)->weapon2 * (xHand == G->cVR_OffHand))) == 0.0f;
	}
	if ((t4 || t12) || (float)((int)flags & (int)G->VR_ATT_DAGGER_))
	{
		// return FALSE;
		return 0.0f;
	}
	// float kind = VR_Attach_Embed(WeaponIdToModel(VRGetEntWeapon(p, xHand), flags), VRGetEntWeaponInst(p, xHand));
	t14 = E(p)->weapon2 * (xHand == G->cVR_OffHand);
	I(OFS_RETURN) = qc::WeaponIdToModel((E(p)->weapon * (xHand != G->cVR_OffHand)) + t14, flags);
	t13 = F(OFS_RETURN);
	I(OFS_RETURN) = qc::VRGetEntWeaponInst(p, xHand);
	kind = qc::VR_Attach_Embed(QI(t13), QI(F(OFS_RETURN)));
	// return kind == AXESTICK_EDGE || (kind == AXESTICK_POINT && on >= 2);
	t13 = kind == G->VR_ATT_DAGGER_;
	if (!QI(t13))
	{
		t14 = (kind == G->TRUE_) && (on >= 2.0f);
	}
	return t13 || t14;
}

// vr_skewer.qc:126
float VR_Skewer_Radius (int g_)
{
	const FnFrame frame (fnum::VR_Skewer_Radius, 9);
	glm::vec3 size;
	// vector size = g.maxs - g.mins;
	size = E(g_)->maxs - E(g_)->mins;
	// return max(2, (size_x + size_y + size_z) / 6);
	return qbi::max_(2.0f, ((size.x + size.y) + size.z) / 6.0f);
}

// vr_skewer.qc:136
float VR_Skewer_Mass (int g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Skewer_Mass, 3);
	float ternary, t0;
	// if(g.vr_gib_healthmult >= 1.5)
	if (E(g_)->vr_gib_healthmult >= 1.5f)
	{
		// return max(0, cvar_hget(cvarh_vr_embed_skewer_mass_head));
		F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_embed_skewer_mass_head);
		return qbi::max_(0.0f, F(OFS_RETURN));
	}
	// return max(0, cvar_hget(g.vr_prop_mass > 0 ? cvarh_vr_embed_skewer_mass_limb : cvarh_vr_embed_skewer_mass_gib)) *
	if (E(g_)->vr_prop_mass > 0.0f)
	{
		ternary = G->cvarh_vr_embed_skewer_mass_limb;
	}
	else
	{
		ternary = G->cvarh_vr_embed_skewer_mass_gib;
	}
	F(OFS_RETURN) = qbi::cvar_hget(ternary);
	F(OFS_RETURN) = qbi::max_(0.0f, F(OFS_RETURN));
	// min(1.5, max(0.5, VR_Skewer_Radius(g) / VR_SKEWER_MIDDLING));
	t0 = F(OFS_RETURN);
	F(OFS_RETURN) = qc::VR_Skewer_Radius(g_);
	t0 = t0 * qbi::min_(1.5f, qbi::max_(0.5f, F(OFS_RETURN) / G->AID_LAVA_NAILS_));
	return t0;
}

// vr_skewer.qc:150
float VR_Skewer_Place0 (int g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Skewer_Place0, 3);
	float share, ternary_77503, t1, t10;
	int m, ternary, t0;
	// string m = g.vr_skewer_w != world ? g.vr_skewer_w.model : WeaponIdToModel(VRGetEntWeapon(g.vr_skewer_p, g.vr_skewer_hand), VRGetEntWeaponFlags(g.vr_skewer_p, g.
	if (E(g_)->vr_skewer_w != G->world)
	{
		ternary = E(E(g_)->vr_skewer_w)->model.id ();
	}
	else
	{
		t0 = E(g_)->vr_skewer_p.ofs ();
		t1 = E(g_)->vr_skewer_hand;
		t10 = (E(t0)->weapon * (t1 != G->cVR_OffHand)) + (E(t0)->weapon2 * (t1 == G->cVR_OffHand));
		t0 = E(g_)->vr_skewer_p.ofs ();
		t1 = E(g_)->vr_skewer_hand;
		ternary = qc::WeaponIdToModel(t10, (E(t0)->weaponflags * (t1 != G->cVR_OffHand)) + (E(t0)->weaponflags2 * (t1 == G->cVR_OffHand)));
	}
	m = ternary;
	// float share = weaponvalue(m, "skewer_depth");
	share = QBUILTINF(qb::weaponvalue, m, QSTR(58404, "skewer_depth"));
	// return cvar_hget(cvarh_vr_embed_skewer_depth) * (share > 0 ? share : 1) + g.vr_skewer_slot * cvar_hget(cvarh_vr_embed_skewer_gap);
	t1 = qbi::cvar_hget(G->cvarh_vr_embed_skewer_depth);
	if (share > 0.0f)
	{
		ternary_77503 = share;
	}
	else
	{
		ternary_77503 = 1.0f;
	}
	t0 = QI(t1 * ternary_77503);
	t1 = E(g_)->vr_skewer_slot;
	t1 = t1 * qbi::cvar_hget(G->cvarh_vr_embed_skewer_gap);
	return QF(t0) + t1;
}

// vr_skewer.qc:159
float VR_Skewer_Back (int g_, float xLen)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Skewer_Back, 2);
	// return min(VR_Skewer_Place0(g) + g.vr_skewer_shift, xLen * VR_SKEWER_HILT);
	F(OFS_RETURN) = qc::VR_Skewer_Place0(g_);
	return qbi::min_(F(OFS_RETURN) + E(g_)->vr_skewer_shift, xLen * G->VR_SKEWER_HILT_);
}

// vr_skewer.qc:165
void VR_Skewer_Basis (int g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Skewer_Basis, 3);
	float t3;
	int t2;
	glm::vec3 a;
	// if(g.vr_skewer_w != world)
	if (E(g_)->vr_skewer_w != G->world)
	{
		// vector a = g.vr_skewer_w.angles;
		a = E(E(g_)->vr_skewer_w)->angles;
		// a_x = -a_x;
		a.x = 0.0f - a.x;
		// makevectors(a);
		QBUILTIN(qb::makevectors, a);
		// vr_skewer_o = g.vr_skewer_w.origin;
		G->vr_skewer_o = E(E(g_)->vr_skewer_w)->origin;
		// };
		return;
	}
	// makevectors(VRGetEntHandRot(g.vr_skewer_p, g.vr_skewer_hand));
	t2 = E(g_)->vr_skewer_p.ofs ();
	t3 = E(g_)->vr_skewer_hand;
	QBUILTIN(qb::makevectors, (E(t2)->handrot * float(t3 != G->cVR_OffHand)) + (E(t2)->offhandrot * float(t3 == G->cVR_OffHand)));
	// vr_skewer_o = VRGetEntHandPos(g.vr_skewer_p, g.vr_skewer_hand);
	t2 = E(g_)->vr_skewer_p.ofs ();
	t3 = E(g_)->vr_skewer_hand;
	G->vr_skewer_o = (E(t2)->handpos * float(t3 != G->cVR_OffHand)) + (E(t2)->offhandpos * float(t3 == G->cVR_OffHand));
	// };
}

// vr_skewer.qc:182
float VR_Skewer_Line (int g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Skewer_Line, 3);
	float t0;
	int w;
	// entity w = g.vr_skewer_w;
	w = E(g_)->vr_skewer_w.ofs ();
	// if(w != world)
	if (w != G->world.ofs ())
	{
		// VR_Skewer_Basis(g);
		qc::VR_Skewer_Basis(g_);
		// vr_skewer_way = VR_Skewer_FromBasis(g.vr_skewer_axis);
		G->vr_skewer_way = qc::VR_Skewer_FromBasis(E(g_)->vr_skewer_axis);
		// vr_skewer_tip = weaponmuzzle(w);
		G->vr_skewer_tip = qc::weaponmuzzle(w);
		// return vlen(vr_skewer_tip - w.origin);
		return qbi::vlen(G->vr_skewer_tip - E(w)->origin);
	}
	// if(!VR_Melee_Line(g.vr_skewer_p, g.vr_skewer_hand, VR_Melee_Thing(g.vr_skewer_p, g.vr_skewer_hand)))
	F(OFS_RETURN) = qc::VR_Melee_Thing(QI(E(g_)->vr_skewer_p.bits ()), E(g_)->vr_skewer_hand);
	t0 = qc::VR_Melee_Line(QI(E(g_)->vr_skewer_p.bits ()), E(g_)->vr_skewer_hand, F(OFS_RETURN));
	if (!QI(t0))
	{
		// return 0;
		return 0.0f;
	}
	// vr_skewer_tip = vr_mline_far;
	G->vr_skewer_tip = G->vr_mline_far;
	// vr_skewer_way = normalize(vr_mline_far - vr_mline_grip);
	G->vr_skewer_way = qbi::normalize(G->vr_mline_far - G->vr_mline_grip);
	// return vlen(vr_mline_far - vr_mline_grip);
	return qbi::vlen(G->vr_mline_far - G->vr_mline_grip);
}

// vr_skewer.qc:202
void VR_Skewer_SetAt (int g_, float xLen)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Skewer_SetAt, 2);
	// VR_Skewer_Basis(g);
	qc::VR_Skewer_Basis(g_);
	// g.vr_skewer_at = VR_Skewer_ToBasis(vr_skewer_tip - vr_skewer_way * VR_Skewer_Back(g, xLen) - g.vr_skewer_w.origin);
	F(OFS_RETURN) = qc::VR_Skewer_Back(g_, xLen);
	QSETV(OFS_RETURN, qc::VR_Skewer_ToBasis((G->vr_skewer_tip - (G->vr_skewer_way * F(OFS_RETURN))) - E(E(g_)->vr_skewer_w)->origin));
	Ent (g_).set (&qfields::vr_skewer_at, QV(OFS_RETURN));
	// };
}

// vr_skewer.qc:209
float VR_Skewer_Place (int g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Skewer_Place, 7);
	float h, t4;
	int p;
	glm::vec3 c, line, f, u, ang, mid, v0;
	// vector c = '0 0 0';
	c = glm::vec3(0.0f, 0.0f, 0.0f);
	// vector line = '0 0 0';
	line = glm::vec3(0.0f, 0.0f, 0.0f);
	// entity p = g.vr_skewer_p;
	p = E(g_)->vr_skewer_p.ofs ();
	// float h = g.vr_skewer_hand;
	h = E(g_)->vr_skewer_hand;
	// if(g.vr_skewer_cut)
	if (E(g_)->vr_skewer_cut != 0.0f)
	{
		// VR_Skewer_Basis(g);
		qc::VR_Skewer_Basis(g_);
		// c = vr_skewer_o + VR_Skewer_FromBasis(g.vr_skewer_at);
		QSETV(OFS_RETURN, qc::VR_Skewer_FromBasis(E(g_)->vr_skewer_at));
		c = G->vr_skewer_o + QV(OFS_RETURN);
		// else
		// if(g.vr_skewer_w == world)
	}
	else
	{
		if (E(g_)->vr_skewer_w == G->world)
		{
			// if(!VR_Melee_Line(p, h, VR_Melee_Thing(p, h)))
			F(OFS_RETURN) = qc::VR_Melee_Thing(p, h);
			t4 = qc::VR_Melee_Line(p, h, F(OFS_RETURN));
			if (!QI(t4))
			{
				// return FALSE;
				return 0.0f;
			}
			// line = vr_mline_far - vr_mline_grip;
			line = G->vr_mline_far - G->vr_mline_grip;
			// c = vr_mline_far - normalize(line) * VR_Skewer_Back(g, vlen(line));
			QSETV(OFS_RETURN, qbi::normalize(line));
			v0 = QV(OFS_RETURN);
			F(OFS_RETURN) = qbi::vlen(line);
			v0 = v0 * qc::VR_Skewer_Back(g_, F(OFS_RETURN));
			c = G->vr_mline_far - v0;
		}
		// VR_Skewer_Basis(g);
		qc::VR_Skewer_Basis(g_);
		// if(g.vr_skewer_w == world)
		if (E(g_)->vr_skewer_w == G->world)
		{
			// g.vr_skewer_axis = VR_Skewer_ToBasis(normalize(line));
			QSETV(OFS_RETURN, qc::VR_Skewer_ToBasis(qbi::normalize(line)));
			Ent (g_).set (&qfields::vr_skewer_axis, QV(OFS_RETURN));
			// else
			// c = vr_skewer_o + VR_Skewer_FromBasis(g.vr_skewer_at);
		}
		else
		{
			QSETV(OFS_RETURN, qc::VR_Skewer_FromBasis(E(g_)->vr_skewer_at));
			c = G->vr_skewer_o + QV(OFS_RETURN);
			// vector f = VR_Skewer_FromBasis(g.vr_skewer_fw);
		}
	}
	f = qc::VR_Skewer_FromBasis(E(g_)->vr_skewer_fw);
	// vector u = VR_Skewer_FromBasis(g.vr_skewer_up);
	u = qc::VR_Skewer_FromBasis(E(g_)->vr_skewer_up);
	// vector ang = VR_AxeStick_Angles(f, u);
	ang = qc::VR_AxeStick_Angles(f, u);
	// makevectors(ang);
	QBUILTIN(qb::makevectors, ang);
	// vector mid = (g.mins + g.maxs) * 0.5;
	mid = (E(g_)->mins + E(g_)->maxs) * 0.5f;
	// g.angles = ang;
	Ent (g_).set (&qfields::angles, ang);
	// g.angles_x = -ang_x;
	QSETF(g_, fld::angles, 256361, 0.0f - ang.x);
	// g.vr_skewer_c = c;
	Ent (g_).set (&qfields::vr_skewer_c, c);
	// setorigin(g, c - (v_forward * mid_x - v_right * mid_y + v_up * mid_z));
	v0 = (G->v_forward * mid.x) - (G->v_right * mid.y);
	QBUILTIN(qb::setorigin, g_, c - (v0 + (G->v_up * mid.z)));
	// return TRUE;
	return G->TRUE_;
}

// vr_skewer.qc:255
void VR_Skewer_Clear (int g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Skewer_Clear, 6);
	float ternary;
	// g.think = g.vr_skewer_think;
	Ent (g_).set (&qfields::think, E(g_)->vr_skewer_think);
	// g.nextthink = g.vr_skewer_next > 0 ? time + g.vr_skewer_next : 0;
	if (E(g_)->vr_skewer_next > 0.0f)
	{
		ternary = G->time + E(g_)->vr_skewer_next;
	}
	else
	{
		ternary = 0.0f;
	}
	Ent (g_).set (&qfields::nextthink, ternary);
	// if(g.think == SUB_Remove)
	if (E(g_)->think == G->SUB_Remove)
	{
		// VR_Gib_FadeAnew(g);
		qc::VR_Gib_FadeAnew(g_);
	}
	// g.flags = g.flags | FL_FORCEGRABBABLE;
	Ent (g_).set (&qfields::flags, (float)((int)E(g_)->flags | (int)G->FL_FORCEGRABBABLE_));
	// g.vr_skewer_cut = FALSE;
	Ent (g_).set (&qfields::vr_skewer_cut, 0.0f);
	// VR_Skewer_Gone(g);
	qc::VR_Skewer_Gone(g_);
	// };
}

// vr_skewer.qc:269
void VR_Skewer_Off (int g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Skewer_Off, 5);
	float h, inHand;
	int t1 = I(77513); // (read before written on a path: the VM's slot)
	int p, t0;
	glm::vec3 v, ternary, ternary_77509, v4;
	// entity p = g.vr_skewer_p;
	p = E(g_)->vr_skewer_p.ofs ();
	// float h = g.vr_skewer_hand;
	h = E(g_)->vr_skewer_hand;
	// float inHand = g.vr_skewer_w == world && p.classname == "player";
	t0 = QI(E(g_)->vr_skewer_w == G->world);
	if (t0)
	{
		t1 = QI(QCPP_SEQ(E(p)->classname, QSTR(53483, "player")));
	}
	inHand = QF(t0) && QF(t1);
	// vector v = g.vr_skewer_w != world ? g.vr_skewer_w.velocity : (inHand ? VRGetEntHandVel(p, h) * VRMetersToUnits() : '0 0 0');
	if (E(g_)->vr_skewer_w != G->world)
	{
		ternary = E(E(g_)->vr_skewer_w)->velocity;
	}
	else
	{
		if (inHand != 0.0f)
		{
			v4 = (E(p)->handvel * float(h != G->cVR_OffHand)) + (E(p)->offhandvel * float(h == G->cVR_OffHand));
			ternary_77509 = v4 * qc::VRMetersToUnits();
		}
		else
		{
			ternary_77509 = glm::vec3(0.0f, 0.0f, 0.0f);
		}
		ternary = ternary_77509;
	}
	v = ternary;
	// if(inHand)
	if (inHand != 0.0f)
	{
		// traceline(VRGetEntHandPos(p, h), g.origin, TRUE, p);
		QBUILTIN(qb::traceline, (E(p)->handpos * float(h != G->cVR_OffHand)) + (E(p)->offhandpos * float(h == G->cVR_OffHand)), E(g_)->origin, G->TRUE_, p);
		// if(trace_fraction < 1)
		if (G->trace_fraction < 1.0f)
		{
			// setorigin(g, trace_endpos + trace_plane_normal * 2);
			QBUILTIN(qb::setorigin, g_, G->trace_endpos + (G->trace_plane_normal * 2.0f));
		}
		// g.vr_gib_releasetime = time; // (no blow of that hand's follow-through)
		Ent (g_).set (&qfields::vr_gib_releasetime, G->time);
		// g.vr_gib_releasehand = h;
		Ent (g_).set (&qfields::vr_gib_releasehand, h);
		// g.carry_letgo = p;
		Ent (g_).set (&qfields::carry_letgo, Ent (p));
		// g.carry_letgo_time = time;
		Ent (g_).set (&qfields::carry_letgo_time, G->time);
	}
	// VR_Skewer_Clear(g);
	qc::VR_Skewer_Clear(g_);
	// VR_Carry_Loose(g);
	qc::VR_Carry_Loose(g_);
	// g.velocity = v;
	Ent (g_).set (&qfields::velocity, v);
	// dprint(sprintf("skewer: %s falls off\n", g.classname));
	QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(58405, "skewer: %s falls off\n"), E(g_)->classname.bits ()));
	// };
}

// vr_skewer.qc:295
void VR_Skewer_Take (int g_, int p, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Skewer_Take, 4);
	float asHeld, t1;
	glm::vec3 v6;
	// float asHeld = g.vr_skewer_grip == xHand + 1 && g.vr_skewer_gripd != '0 0 0';
	t1 = xHand + 1.0f;
	asHeld = E(g_)->vr_skewer_grip == t1 && qvne(E(g_)->vr_skewer_gripd, glm::vec3(0.0f, 0.0f, 0.0f));
	// if(asHeld)
	if (asHeld != 0.0f)
	{
		// setorigin(g, skewerplace(g, VRGetEntHandPos(p, xHand), VRGetEntHandRot(p, xHand), g.vr_skewer_gripl, g.vr_skewer_gript));
		v6 = (E(p)->handpos * float(xHand != G->cVR_OffHand)) + (E(p)->offhandpos * float(xHand == G->cVR_OffHand));
		QBUILTIN(qb::skewerplace, g_, v6, (E(p)->handrot * float(xHand != G->cVR_OffHand)) + (E(p)->offhandrot * float(xHand == G->cVR_OffHand)), E(g_)->vr_skewer_gripl, E(g_)->vr_skewer_gript);
		QBUILTIN(qb::setorigin, g_, QV(OFS_RETURN));
	}
	// VR_Skewer_Clear(g);
	qc::VR_Skewer_Clear(g_);
	// vr_carry_asheld = asHeld;
	G->vr_carry_asheld = asHeld;
	// VR_Carry_Start(p, xHand, g);
	qc::VR_Carry_Start(p, xHand, g_);
	// vr_carry_asheld = FALSE;
	G->vr_carry_asheld = G->cVR_OffHand;
	// dprint(sprintf("skewer: %s taken by hand %g\n", g.classname, xHand));
	QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(58406, "skewer: %s taken by hand %g\n"), E(g_)->classname.bits (), xHand));
	// };
}

// vr_skewer.qc:317
float VR_Skewer_Find (int g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Skewer_Find, 2);
	float ternary = F(77504); // (read before written on a path: the VM's slot)
	float t1 = F(83602); // (read before written on a path: the VM's slot)
	float h, ternary_77506, ternary_77507, t0;
	int p, inst, w, e;
	// if(!cvar_hget(cvarh_vr_embed))
	t0 = qbi::cvar_hget(G->cvarh_vr_embed);
	if (!QI(t0))
	{
		// return FALSE;
		return 0.0f;
	}
	// entity p = g.vr_skewer_p;
	p = E(g_)->vr_skewer_p.ofs ();
	// entity inst = g.vr_skewer_inst;
	inst = E(g_)->vr_skewer_inst.ofs ();
	// entity w = g.vr_skewer_w;
	w = E(g_)->vr_skewer_w.ofs ();
	// if(w != world)
	if (w != G->world.ofs ())
	{
		// if(w.modelindex && w.classname == "thrown_weapon" && w.weaponinst == inst) // (a removed one keeps its classname)
		t0 = E(w)->modelindex;
		t1 = t0 != 0.0f;
		if (QI(t1))
		{
			t1 = QCPP_SEQ(E(w)->classname, QSTR(53762, "thrown_weapon"));
		}
		t0 = t0 && t1;
		if (QI(t0))
		{
			t1 = E(w)->weaponinst.ofs () == inst;
		}
		if (!(t0 && t1)) goto s256570;
		// return TRUE;
		return G->TRUE_;
	}
	// else if(p.classname == "player" && p.health > 0 && VRGetEntWeaponInst(p, g.vr_skewer_hand) == inst &&
	t0 = QCPP_SEQ(E(p)->classname, QSTR(53483, "player"));
	if (QI(t0))
	{
		t1 = E(p)->health > 0.0f;
	}
	t0 = t0 && t1;
	if (QI(t0))
	{
		t1 = qc::VRGetEntWeaponInst(p, E(g_)->vr_skewer_hand) == inst;
	}
	t0 = t0 && t1;
	if (QI(t0))
	{
		// (g.vr_skewer_cut ? VR_Skewer_CutBlade(p, g.vr_skewer_hand) : VR_Skewer_HasBlade(p, g.vr_skewer_hand)))
		t1 = E(g_)->vr_skewer_cut != 0.0f;
		if (QI(t1))
		{
			t1 = qc::VR_Skewer_CutBlade(p, E(g_)->vr_skewer_hand);
			ternary = t1;
		}
		else
		{
			ternary = qc::VR_Skewer_HasBlade(p, E(g_)->vr_skewer_hand);
		}
	}
	if (t0 && ternary)
	{
		// return TRUE;
		return G->TRUE_;
	}
	// if(g.vr_skewer_cut)
s256570:
	if (E(g_)->vr_skewer_cut != 0.0f)
	{
		// return FALSE; // (on the edge only in the hand that cut it)
		return 0.0f;
	}
	// for(e = find(world, classname, "thrown_weapon"); e; e = find(e, classname, "thrown_weapon"))
	e = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53762, "thrown_weapon"));
	for (;;)
	{
		frame.loop (1);
		if (!e) break;
		// if(e.weaponinst == inst)
		if (E(e)->weaponinst.ofs () == inst)
		{
			// g.vr_skewer_w = e;
			Ent (g_).set (&qfields::vr_skewer_w, Ent (e));
			// e.vr_skewer_gen = e.vr_skewer_gen + 1;
			Ent (e).set (&qfields::vr_skewer_gen, E(e)->vr_skewer_gen + 1.0f);
			// VR_Skewer_SetAt(g, VR_Skewer_Line(g));
			F(OFS_RETURN) = qc::VR_Skewer_Line(g_);
			qc::VR_Skewer_SetAt(g_, F(OFS_RETURN));
			// g.vr_skewer_lastt = 0;
			Ent (g_).set (&qfields::vr_skewer_lastt, 0.0f);
			// g.vr_skewer_gentle = TRUE; // (until its way across says it was thrown: VR_Skewer_Impact)
			Ent (g_).set (&qfields::vr_skewer_gentle, G->TRUE_);
			// return TRUE;
			return G->TRUE_;
		}
		// }
		e = QBUILTINI(qb::find, e, fld::classname, QSTR(53762, "thrown_weapon"));
	}
	// for(e = VR_Player(); e; e = VR_NextPlayer(e))
	e = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53483, "player"));
	for (;;)
	{
		frame.loop (1);
		if (!e) break;
		// float h = VRGetEntWeaponInst(e, cVR_MainHand) == inst ? cVR_MainHand : (VRGetEntWeaponInst(e, cVR_OffHand) == inst ? cVR_OffHand : -1);
		t0 = qc::VRGetEntWeaponInst(e, G->TRUE_) == inst;
		if (QI(t0))
		{
			ternary_77506 = G->TRUE_;
		}
		else
		{
			t0 = qc::VRGetEntWeaponInst(e, G->cVR_OffHand) == inst;
			if (QI(t0))
			{
				ternary_77507 = G->cVR_OffHand;
			}
			else
			{
				ternary_77507 = -1.0f;
			}
			ternary_77506 = ternary_77507;
		}
		h = ternary_77506;
		// if(h >= 0 && e.health > 0 && VR_Skewer_HasBlade(e, h))
		t0 = h >= 0.0f;
		if (QI(t0))
		{
			t1 = E(e)->health > 0.0f;
		}
		t0 = t0 && t1;
		if (QI(t0))
		{
			F(OFS_RETURN) = qc::VR_Skewer_HasBlade(e, h);
		}
		if (t0 && F(OFS_RETURN))
		{
			// VR_Skewer_Gone(g); // (off the thrown one)
			qc::VR_Skewer_Gone(g_);
			// g.vr_skewer_p = e;
			Ent (g_).set (&qfields::vr_skewer_p, Ent (e));
			// VR_Skewer_Link(g); // (the shots' list: VR_Gib_TraceHeld)
			qc::VR_Skewer_Link(g_);
			// g.vr_skewer_hand = h;
			Ent (g_).set (&qfields::vr_skewer_hand, h);
			// g.vr_skewer_lastt = 0;
			Ent (g_).set (&qfields::vr_skewer_lastt, 0.0f);
			// g.vr_skewer_grip = 0;
			Ent (g_).set (&qfields::vr_skewer_grip, 0.0f);
			// return TRUE;
			return G->TRUE_;
		}
		// }
		e = QBUILTINI(qb::find, e, fld::classname, QSTR(53483, "player"));
	}
	// return FALSE;
	return 0.0f;
}

// vr_skewer.qc:374
float VR_Skewer_Gripper (int g_, int p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Skewer_Gripper, 6);
	float t1 = F(83602); // (read before written on a path: the VM's slot)
	float hand;
	int was, t0;
	// float hand = -1;
	hand = -1.0f;
	// entity was = self;
	was = G->self.ofs ();
	// self = p; // (carryreach: self's hand)
	G->self = Ent (p);
	// if(g.vr_skewer_w != world || g.vr_skewer_hand != cVR_MainHand)
	t0 = QI(E(g_)->vr_skewer_w != G->world);
	if (!t0)
	{
		t1 = E(g_)->vr_skewer_hand != G->TRUE_;
	}
	if (QF(t0) || t1)
	{
		// if(VR_Carry_GripPressed(p, cVR_MainHand) && VR_Hand_Free(p, cVR_MainHand, 0) && !VR_Carry_IsHolding(p, cVR_MainHand) && carryreach(g, VRGetHandPos(cVR_MainHand)
		t0 = QI(qc::VR_Carry_GripPressed(p, G->TRUE_));
		t1 = QF(t0) != 0.0f;
		if (QI(t1))
		{
			F(OFS_RETURN) = qc::VR_Hand_Free(p, G->TRUE_, 0.0f);
		}
		t0 = QI(QF(t0) && F(OFS_RETURN));
		if (t0)
		{
			t1 = !qc::VR_Carry_IsHolding(p, G->TRUE_);
		}
		t0 = QI(QF(t0) && t1);
		if (t0)
		{
			QBUILTIN(qb::carryreach, g_, (E(G->self)->handpos * 1.0f) + (E(G->self)->offhandpos * 0.0f), G->TRUE_);
		}
		if (QF(t0) && F(OFS_RETURN))
		{
			// hand = cVR_MainHand;
			hand = G->TRUE_;
		}
		// if(hand < 0 && (g.vr_skewer_w != world || g.vr_skewer_hand != cVR_OffHand))
	}
	t0 = QI(hand < 0.0f);
	if (t0)
	{
		t1 = E(g_)->vr_skewer_w != G->world || E(g_)->vr_skewer_hand != G->cVR_OffHand;
	}
	if (QF(t0) && t1)
	{
		// if(VR_Carry_GripPressed(p, cVR_OffHand) && VR_Hand_Free(p, cVR_OffHand, 0) && !VR_Carry_IsHolding(p, cVR_OffHand) && carryreach(g, VRGetHandPos(cVR_OffHand), cV
		t0 = QI(qc::VR_Carry_GripPressed(p, G->cVR_OffHand));
		t1 = QF(t0) != 0.0f;
		if (QI(t1))
		{
			F(OFS_RETURN) = qc::VR_Hand_Free(p, G->cVR_OffHand, 0.0f);
		}
		t0 = QI(QF(t0) && F(OFS_RETURN));
		if (t0)
		{
			t1 = !qc::VR_Carry_IsHolding(p, G->cVR_OffHand);
		}
		t0 = QI(QF(t0) && t1);
		if (t0)
		{
			QBUILTIN(qb::carryreach, g_, (E(G->self)->handpos * 0.0f) + (E(G->self)->offhandpos * 1.0f), G->cVR_OffHand);
		}
		if (QF(t0) && F(OFS_RETURN))
		{
			// hand = cVR_OffHand;
			hand = G->cVR_OffHand;
		}
		// self = was;
	}
	G->self = Ent (was);
	// return hand;
	return hand;
}

// vr_skewer.qc:398
int VR_Skewer_ForGrip (int p, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Skewer_ForGrip, 11);
	float bestD, d;
	int best, e;
	glm::vec3 at;
	// entity best = world;
	best = G->world.ofs ();
	// float bestD = 0;
	bestD = 0.0f;
	// vector at = VRGetEntHandPos(p, xHand);
	at = (E(p)->handpos * float(xHand != G->cVR_OffHand)) + (E(p)->offhandpos * float(xHand == G->cVR_OffHand));
	// for(entity e = nextent(world); e; e = nextent(e))
	e = QBUILTINI(qb::nextent, G->world);
	for (;;)
	{
		frame.loop (1);
		if (!e) break;
		// if(e.vr_skewer_p == p)
		if (E(e)->vr_skewer_p.ofs () == p)
		{
			// if(e.vr_skewer_grip == xHand + 1)
			if (E(e)->vr_skewer_grip == (xHand + 1.0f))
			{
				// return e;
				return e;
			}
			// float d = vlen(e.vr_skewer_c - at);
			d = qbi::vlen(E(e)->vr_skewer_c - at);
			// if(best == world || d < bestD)
			if ((best == G->world.ofs ()) || (d < bestD))
			{
				// best = e;
				best = e;
				// bestD = d;
				bestD = d;
			}
			// }
		}
		e = QBUILTINI(qb::nextent, e);
	}
	// return best;
	return best;
}

// vr_skewer.qc:423
void VR_Skewer_GripEnd (int g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Skewer_GripEnd, 5);
	// g.vr_skewer_grip = 0;
	Ent (g_).set (&qfields::vr_skewer_grip, 0.0f);
	// if(g.vr_skewer_w != world)
	if (E(g_)->vr_skewer_w != G->world)
	{
		// g.vr_skewer_w.vr_skewer_gen = g.vr_skewer_w.vr_skewer_gen + 1;
		Ent (E(g_)->vr_skewer_w).set (&qfields::vr_skewer_gen, E(E(g_)->vr_skewer_w)->vr_skewer_gen + 1.0f);
	}
	// };
}

// vr_skewer.qc:434
float VR_Skewer_Grip (int g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Skewer_Grip, 5);
	float t1 = F(77537); // (read before written on a path: the VM's slot)
	float t8 = F(77610); // (read before written on a path: the VM's slot)
	float h, len, along, ternary, yank, stretch, ternary_77525, ternary_77526, tugSpeed, tugStretch, want, now, gap, place, slid, buzz, t0, t7, t9, t11, t12;
	int p, e;
	glm::vec3 d, palmWay, ternary_77511, across, rel, ternary_77520, v10, v27, v28, v33;
	// entity p = g.vr_skewer_p;
	p = E(g_)->vr_skewer_p.ofs ();
	// float h = g.vr_skewer_grip - 1;
	h = E(g_)->vr_skewer_grip - 1.0f;
	// if(h < 0)
	if (h < 0.0f)
	{
		// h = VR_Skewer_Gripper(g, p);
		h = qc::VR_Skewer_Gripper(g_, p);
		// len = ((h >= 0) && (VR_Skewer_ForGrip(p, h) == g)) ? VR_Skewer_Line(g) : 0;
		t0 = h >= 0.0f;
		if (QI(t0))
		{
			t1 = qc::VR_Skewer_ForGrip(p, h) == g_;
		}
		if (t0 && t1)
		{
			t0 = qc::VR_Skewer_Line(g_);
			ternary = t0;
		}
		else
		{
			ternary = 0.0f;
		}
		len = ternary;
		// if(len > 0)
		if (len > 0.0f)
		{
			// d = VRGetEntHandPos(p, h) - vr_skewer_tip;
			d = ((E(p)->handpos * float(h != G->cVR_OffHand)) + (E(p)->offhandpos * float(h == G->cVR_OffHand))) - G->vr_skewer_tip;
			// along = -(d * vr_skewer_way);
			along = 0.0f - qdot(d, G->vr_skewer_way);
			// g.vr_skewer_grip = h + 1;
			Ent (g_).set (&qfields::vr_skewer_grip, h + 1.0f);
			// g.vr_skewer_gripat = VR_Skewer_Back(g, len) - along;
			t1 = qc::VR_Skewer_Back(g_, len) - along;
			Ent (g_).set (&qfields::vr_skewer_gripat, t1);
			// g.vr_skewer_gripoff = vlen(d + vr_skewer_way * along);
			F(OFS_RETURN) = qbi::vlen(d + (G->vr_skewer_way * along));
			Ent (g_).set (&qfields::vr_skewer_gripoff, F(OFS_RETURN));
			// makevectors(VRGetEntHandRot(p, h));
			QBUILTIN(qb::makevectors, (E(p)->handrot * float(h != G->cVR_OffHand)) + (E(p)->offhandrot * float(h == G->cVR_OffHand)));
			// vector palmWay = h == cVR_MainHand ? v_right * -1 : v_right;
			if (h == G->TRUE_)
			{
				ternary_77511 = G->v_right * -1.0f;
			}
			else
			{
				ternary_77511 = G->v_right;
			}
			palmWay = ternary_77511;
			// g.vr_skewer_gripd = VRGetEntHandPos(p, h) - carryfit(g, VRGetEntHandPos(p, h), palmWay) - g.vr_skewer_c;
			v10 = (E(p)->handpos * float(h != G->cVR_OffHand)) + (E(p)->offhandpos * float(h == G->cVR_OffHand));
			v10 = v10 - QBUILTINV(qb::carryfit, g_, (E(p)->handpos * float(h != G->cVR_OffHand)) + (E(p)->offhandpos * float(h == G->cVR_OffHand)), palmWay);
			Ent (g_).set (&qfields::vr_skewer_gripd, v10 - E(g_)->vr_skewer_c);
			// g.vr_skewer_gripl = skewerhold(g, g.vr_skewer_c + g.vr_skewer_gripd, VRGetEntHandRot(p, h), 0);
			v10 = E(g_)->vr_skewer_c + E(g_)->vr_skewer_gripd;
			QBUILTIN(qb::skewerhold, g_, v10, (E(p)->handrot * float(h != G->cVR_OffHand)) + (E(p)->offhandrot * float(h == G->cVR_OffHand)), 0.0f);
			Ent (g_).set (&qfields::vr_skewer_gripl, QV(OFS_RETURN));
			// g.vr_skewer_gript = skewerhold(g, '0 0 0', VRGetEntHandRot(p, h), 1);
			QBUILTIN(qb::skewerhold, g_, glm::vec3(0.0f, 0.0f, 0.0f), (E(p)->handrot * float(h != G->cVR_OffHand)) + (E(p)->offhandrot * float(h == G->cVR_OffHand)), 1.0f);
			Ent (g_).set (&qfields::vr_skewer_gript, QV(OFS_RETURN));
			// if(g.vr_skewer_cut)
			if (E(g_)->vr_skewer_cut != 0.0f)
			{
				// VR_Skewer_Basis(g);
				qc::VR_Skewer_Basis(g_);
				// g.vr_skewer_gripv = VR_Skewer_ToBasis(VRGetEntHandPos(p, h) - vr_skewer_o);
				QSETV(OFS_RETURN, qc::VR_Skewer_ToBasis(((E(p)->handpos * float(h != G->cVR_OffHand)) + (E(p)->offhandpos * float(h == G->cVR_OffHand))) - G->vr_skewer_o));
				Ent (g_).set (&qfields::vr_skewer_gripv, QV(OFS_RETURN));
			}
			// VRMeleeHapticByHand(h);
			qc::VRMeleeHapticByHand(h);
			// dprint(sprintf("skewer: %s held by hand %g\n", g.classname, h));
			QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(58407, "skewer: %s held by hand %g\n"), E(g_)->classname.bits (), h));
		}
		// return FALSE;
		return 0.0f;
	}
	// len = VR_Skewer_Line(g);
	len = qc::VR_Skewer_Line(g_);
	// if(!len || !VR_HandGrabUtil_IsHandGrabbing(p, h) || !VR_Hand_Free(p, h, 0) || VR_Carry_IsHolding(p, h))
	t7 = !len;
	if (!QI(t7))
	{
		t8 = !(((!(!(float)((int)E(p)->vrbits0 & (int)G->FL_CLIENT_))) * (h != G->cVR_OffHand)) + ((!(!(float)((int)E(p)->vrbits0 & (int)G->VR_ATT_DAGGER_))) * (h == G->cVR_OffHand)));
	}
	t7 = t7 || t8;
	if (!QI(t7))
	{
		t8 = !qc::VR_Hand_Free(p, h, 0.0f);
	}
	t7 = t7 || t8;
	if (!QI(t7))
	{
		F(OFS_RETURN) = qc::VR_Carry_IsHolding(p, h);
	}
	if (t7 || F(OFS_RETURN))
	{
		// VR_Skewer_GripEnd(g);
		qc::VR_Skewer_GripEnd(g_);
		// return FALSE;
		return 0.0f;
	}
	// d = VRGetEntHandPos(p, h) - vr_skewer_tip;
	d = ((E(p)->handpos * float(h != G->cVR_OffHand)) + (E(p)->offhandpos * float(h == G->cVR_OffHand))) - G->vr_skewer_tip;
	// along = -(d * vr_skewer_way);
	along = 0.0f - qdot(d, G->vr_skewer_way);
	// vector across = d + vr_skewer_way * along;
	across = d + (G->vr_skewer_way * along);
	// vector rel = VRGetEntHandVel(p, h) - (g.vr_skewer_w != world ? g.vr_skewer_w.velocity * (1 / VRMetersToUnits()) : VRGetEntHandVel(p, g.vr_skewer_hand));
	v28 = (E(p)->handvel * float(h != G->cVR_OffHand)) + (E(p)->offhandvel * float(h == G->cVR_OffHand));
	if (E(g_)->vr_skewer_w != G->world)
	{
		v27 = E(E(g_)->vr_skewer_w)->velocity;
		t9 = 1.0f / qc::VRMetersToUnits();
		ternary_77520 = v27 * t9;
	}
	else
	{
		t9 = E(g_)->vr_skewer_hand;
		ternary_77520 = (E(p)->handvel * float(t9 != G->cVR_OffHand)) + (E(p)->offhandvel * float(t9 == G->cVR_OffHand));
	}
	rel = v28 - ternary_77520;
	// if(g.vr_skewer_cut)
	if (E(g_)->vr_skewer_cut != 0.0f)
	{
		// VR_Skewer_Basis(g);
		qc::VR_Skewer_Basis(g_);
		// across = VRGetEntHandPos(p, h) - (vr_skewer_o + VR_Skewer_FromBasis(g.vr_skewer_gripv));
		v33 = (E(p)->handpos * float(h != G->cVR_OffHand)) + (E(p)->offhandpos * float(h == G->cVR_OffHand));
		QSETV(OFS_RETURN, qc::VR_Skewer_FromBasis(E(g_)->vr_skewer_gripv));
		across = v33 - (G->vr_skewer_o + QV(OFS_RETURN));
		// yank = vlen(across) > 1 ? rel * normalize(across) : vlen(rel);
		t11 = qbi::vlen(across) > 1.0f;
		if (QI(t11))
		{
			ternary_77525 = qdot(rel, qbi::normalize(across));
		}
		else
		{
			ternary_77525 = qbi::vlen(rel);
		}
		yank = ternary_77525;
		// stretch = vlen(across) * (100 / VRMetersToUnits());
		t11 = qbi::vlen(across);
		t12 = 100.0f / qc::VRMetersToUnits();
		stretch = t11 * t12;
		// else
		// rel = rel - vr_skewer_way * (rel * vr_skewer_way);
	}
	else
	{
		rel = rel - (G->vr_skewer_way * qdot(rel, G->vr_skewer_way));
		// yank = vlen(across) > 1 ? rel * normalize(across) : vlen(rel);
		t11 = qbi::vlen(across) > 1.0f;
		if (QI(t11))
		{
			ternary_77526 = qdot(rel, qbi::normalize(across));
		}
		else
		{
			ternary_77526 = qbi::vlen(rel);
		}
		yank = ternary_77526;
		// stretch = (vlen(across) - g.vr_skewer_gripoff) * (100 / VRMetersToUnits());
		t11 = qbi::vlen(across) - E(g_)->vr_skewer_gripoff;
		t12 = 100.0f / qc::VRMetersToUnits();
		stretch = t11 * t12;
		// float tugSpeed = cvar_hget(cvarh_vr_embed_skewer_tug_speed);
	}
	tugSpeed = qbi::cvar_hget(G->cvarh_vr_embed_skewer_tug_speed);
	// float tugStretch = cvar_hget(cvarh_vr_embed_skewer_tug_stretch);
	tugStretch = qbi::cvar_hget(G->cvarh_vr_embed_skewer_tug_stretch);
	// if((tugSpeed > 0 && yank >= tugSpeed && stretch >= max(VR_SKEWER_YANK_FROM, tugStretch * 0.5)) || (tugStretch > 0 && stretch >= tugStretch))
	t12 = yank >= tugSpeed;
	t11 = (tugSpeed > 0.0f) && t12;
	if (QI(t11))
	{
		t12 = stretch >= qbi::max_(G->AID_LAVA_NAILS_, tugStretch * 0.5f);
	}
	t11 = t11 && t12;
	if (!QI(t11))
	{
		t12 = (tugStretch > 0.0f) && (stretch >= tugStretch);
	}
	if (t11 || t12)
	{
		// dprint(sprintf("skewer: %s tugged off: %.1f m/s, %.0f cm\n", g.classname, yank, stretch));
		QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(58408, "skewer: %s tugged off: %.1f m/s, %.0f cm\n"), E(g_)->classname.bits (), yank, stretch));
		// VR_Skewer_Take(g, p, h);
		qc::VR_Skewer_Take(g_, p, h);
		// return TRUE;
		return G->TRUE_;
	}
	// if(g.vr_skewer_cut)
	if (E(g_)->vr_skewer_cut != 0.0f)
	{
		// return FALSE;
		return 0.0f;
	}
	// float want = min(along + g.vr_skewer_gripat, len * VR_SKEWER_HILT);
	t12 = len * G->VR_SKEWER_HILT_;
	want = qbi::min_(along + E(g_)->vr_skewer_gripat, t12);
	// float now = VR_Skewer_Back(g, len);
	now = qc::VR_Skewer_Back(g_, len);
	// float gap = cvar_hget(cvarh_vr_embed_skewer_gap);
	gap = qbi::cvar_hget(G->cvarh_vr_embed_skewer_gap);
	// for(entity e = nextent(world); e; e = nextent(e))
	e = QBUILTINI(qb::nextent, G->world);
	for (;;)
	{
		frame.loop (1);
		if (!e) break;
		// if(e != g && e.vr_skewer_p == p && e.vr_skewer_inst == g.vr_skewer_inst && !e.vr_skewer_cut)
		t11 = e != g_;
		if (QI(t11))
		{
			t12 = E(e)->vr_skewer_p.ofs () == p;
		}
		t11 = t11 && t12;
		if (QI(t11))
		{
			t12 = E(e)->vr_skewer_inst == E(g_)->vr_skewer_inst;
		}
		t11 = t11 && t12;
		if (QI(t11))
		{
			t12 = !E(e)->vr_skewer_cut;
		}
		if (t11 && t12)
		{
			// float place = VR_Skewer_Back(e, len);
			place = qc::VR_Skewer_Back(e, len);
			// if(place < now && want < place + gap)
			t11 = place < now;
			if (QI(t11))
			{
				t12 = want < (place + gap);
			}
			if (t11 && t12)
			{
				// want = min(now, place + gap);
				want = qbi::min_(now, place + gap);
				// else if(place >= now && want > place - gap)
			}
			else
			{
				t11 = place >= now;
				if (QI(t11))
				{
					t12 = want > (place - gap);
				}
				if (t11 && t12)
				{
					// want = max(now, place - gap);
					want = qbi::max_(now, place - gap);
				}
				// }
			}
		}
		e = QBUILTINI(qb::nextent, e);
	}
	// g.vr_skewer_shift = want - VR_Skewer_Place0(g);
	t11 = want - qc::VR_Skewer_Place0(g_);
	Ent (g_).set (&qfields::vr_skewer_shift, t11);
	// float slid = want - now;
	slid = want - now;
	// if(fabs(slid) > 0.01)
	t11 = qbi::fabs(slid) > 0.00999999978f;
	if (QI(t11))
	{
		// VR_Embed_SlideFlesh(g, slid, 0.01 * VRMetersToUnits());
		t11 = 0.00999999978f * qc::VRMetersToUnits();
		qc::VR_Embed_SlideFlesh(g_, slid, t11);
		// if(time >= g.vr_hold_buzz)
		if (G->time >= E(g_)->vr_hold_buzz)
		{
			// g.vr_hold_buzz = time + 0.06;
			Ent (g_).set (&qfields::vr_hold_buzz, G->time + 0.0599999987f);
			// float buzz = min(0.6, 0.2 + fabs(slid) / max(0.001, frametime) / VRMetersToUnits() * 0.3); // (by its speed along)
			t11 = qbi::fabs(slid);
			t11 = t11 / qbi::max_(0.00100000005f, G->frametime);
			t11 = t11 / qc::VRMetersToUnits();
			buzz = qbi::min_(0.600000024f, 0.200000003f + (t11 * 0.300000012f));
			// VR_Embed_Haptic(p, h, 0.05, 45, buzz);
			qc::VR_Embed_Haptic(p, h, 0.0500000007f, 45.0f, buzz);
			// VR_Embed_Haptic(p, g.vr_skewer_hand, 0.05, 45, buzz * 0.6);
			qc::VR_Embed_Haptic(p, E(g_)->vr_skewer_hand, 0.0500000007f, 45.0f, buzz * 0.600000024f);
		}
		// if(want <= -VR_Skewer_Radius(g))
	}
	t11 = 0.0f - qc::VR_Skewer_Radius(g_);
	if (want <= t11)
	{
		// dprint(sprintf("skewer: %s slid off the tip\n", g.classname));
		QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(58409, "skewer: %s slid off the tip\n"), E(g_)->classname.bits ()));
		// VR_Skewer_Take(g, p, h);
		qc::VR_Skewer_Take(g_, p, h);
		// return TRUE;
		return G->TRUE_;
	}
	// if(g.vr_skewer_w != world)
	if (E(g_)->vr_skewer_w != G->world)
	{
		// VR_Skewer_SetAt(g, len);
		qc::VR_Skewer_SetAt(g_, len);
	}
	// return FALSE;
	return 0.0f;
}

// vr_skewer.qc:565
float VR_Skewer_ThrownBounce (int g_, int w, glm::vec3 xLastV, glm::vec3 xV, float xReach)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Skewer_ThrownBounce, 2);
	float t1 = F(83707); // (read before written on a path: the VM's slot)
	float lastLen, far_, i, t0;
	int ternary;
	glm::vec3 way, tip, at;
	// float lastLen = vlen(xLastV);
	lastLen = qbi::vlen(xLastV);
	// if(lastLen < 0.01 || VR_AxeStick_IsStuck(w) || xV * (xLastV * (1 / lastLen)) > 0.5 * lastLen)
	t0 = lastLen < 0.00999999978f || qc::VR_AxeStick_IsStuck(w);
	if (!QI(t0))
	{
		t1 = qdot(xV, xLastV * (1.0f / lastLen)) > (0.5f * lastLen);
	}
	if (t0 || t1)
	{
		// return FALSE;
		return 0.0f;
	}
	// vector way = xLastV * (1 / lastLen);
	way = xLastV * (1.0f / lastLen);
	// vector tip = weaponmuzzle(w);
	tip = qc::weaponmuzzle(w);
	// float far = xReach + lastLen;
	far_ = xReach + lastLen;
	// for(float i = 0; i < 3; i = i + 1)
	i = 0.0f;
	for (;;)
	{
		frame.loop (2);
		if (!(i < 3.0f)) break;
		// vector at = w.origin + (tip - w.origin) * (i * 0.5);
		at = E(w)->origin + ((tip - E(w)->origin) * (i * 0.5f));
		// traceline(at, at + way * far, MOVE_HITMODEL_MELEE, w);
		QBUILTIN(qb::traceline, at, at + (way * far_), G->MOVE_HITMODEL_MELEE_, w);
		// if(trace_fraction < 1 && trace_ent != g.vr_skewer_p && trace_ent != g && (trace_ent.carry_player != g.vr_skewer_p || trace_ent == world))
		t0 = G->trace_fraction < 1.0f && G->trace_ent != E(g_)->vr_skewer_p;
		t1 = G->trace_ent.ofs () != g_;
		t0 = t0 && t1;
		if (QI(t0))
		{
			t1 = E(G->trace_ent)->carry_player != E(g_)->vr_skewer_p;
			t1 = t1 || (G->trace_ent == G->world);
		}
		if (t0 && t1)
		{
			// dprint(sprintf("skewer: the thrown %s a gib is on bounced off %s\n", w.netname, trace_ent == world ? "the level" : trace_ent.classname));
			if (G->trace_ent == G->world)
			{
				ternary = QSTR(54288, "the level");
			}
			else
			{
				ternary = E(G->trace_ent)->classname.id ();
			}
			QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(58410, "skewer: the thrown %s a gib is on bounced off %s\n"), E(w)->netname.bits (), ternary));
			// return TRUE;
			return G->TRUE_;
		}
		// }
		i = i + 1.0f;
	}
	// return FALSE;
	return 0.0f;
}

// vr_skewer.qc:592
float VR_Skewer_Impact (int g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Skewer_Impact, 14);
	float dt, lastsp, first, sp, snap, ternary_77525, ternary_77526, reach, hit, vLen, t0, t1, t3;
	int w, p, ignore, ternary_77528;
	glm::vec3 v, lastv, from, own, ternary, across, dir, ahead, ahead2;
	// entity w = g.vr_skewer_w;
	w = E(g_)->vr_skewer_w.ofs ();
	// entity p = g.vr_skewer_p;
	p = E(g_)->vr_skewer_p.ofs ();
	// float dt = time - g.vr_skewer_lastt;
	dt = G->time - E(g_)->vr_skewer_lastt;
	// vector v = g.vr_skewer_c - g.vr_skewer_lastc;
	v = E(g_)->vr_skewer_c - E(g_)->vr_skewer_lastc;
	// vector lastv = g.vr_skewer_lastv;
	lastv = E(g_)->vr_skewer_lastv;
	// float lastsp = g.vr_skewer_lastsp;
	lastsp = E(g_)->vr_skewer_lastsp;
	// float first = ((!g.vr_skewer_lastt) || (dt <= 0) || VR_Blade_Jumped(g.vr_skewer_lastc, g.vr_skewer_c));
	first = ((!E(g_)->vr_skewer_lastt) || (dt <= 0.0f)) || qc::VR_Blade_Jumped(E(g_)->vr_skewer_lastc, E(g_)->vr_skewer_c);
	// vector from = g.vr_skewer_lastc;
	from = E(g_)->vr_skewer_lastc;
	// g.vr_skewer_lastt = time;
	Ent (g_).set (&qfields::vr_skewer_lastt, G->time);
	// g.vr_skewer_lastc = g.vr_skewer_c;
	Ent (g_).set (&qfields::vr_skewer_lastc, E(g_)->vr_skewer_c);
	// if(first)
	if (first != 0.0f)
	{
		// g.vr_skewer_lastsp = 0;
		Ent (g_).set (&qfields::vr_skewer_lastsp, 0.0f);
		// g.vr_skewer_lastv = '0 0 0';
		Ent (g_).set (&qfields::vr_skewer_lastv, glm::vec3(0.0f, 0.0f, 0.0f));
		// return FALSE;
		return 0.0f;
	}
	// vector own = w != world ? v : v - p.velocity * dt;
	if (w != G->world.ofs ())
	{
		ternary = v;
	}
	else
	{
		ternary = v - (E(p)->velocity * dt);
	}
	own = ternary;
	// float sp = vlen(own) * (1 / dt) * (1 / VRMetersToUnits());
	t0 = qbi::vlen(own) * (1.0f / dt);
	t1 = 1.0f / qc::VRMetersToUnits();
	sp = t0 * t1;
	// vector across = own;
	across = own;
	// across_z = 0;
	across.z = 0.0f;
	// if(w != world && vlen(across) * (1 / dt) * (1 / VRMetersToUnits()) >= 0.5 * cvar_hget(cvarh_vr_embed_skewer_throw_burst))
	t0 = w != G->world.ofs ();
	if (QI(t0))
	{
		t1 = qbi::vlen(across) * (1.0f / dt);
		t3 = 1.0f / qc::VRMetersToUnits();
		t1 = t1 * t3;
		t3 = 0.5f * qbi::cvar_hget(G->cvarh_vr_embed_skewer_throw_burst);
		t1 = t1 >= t3;
	}
	if (t0 && t1)
	{
		// g.vr_skewer_gentle = FALSE;
		Ent (g_).set (&qfields::vr_skewer_gentle, 0.0f);
	}
	// float snap = w == world && sp > VR_SKEWER_SNAP;
	snap = (w == G->world.ofs ()) && (sp > G->IID_LAVA_NAILGUN_);
	// if(snap)
	if (snap != 0.0f)
	{
		// sp = 0;
		sp = 0.0f;
	}
	// g.vr_skewer_lastsp = snap ? -1 : sp; // (a snap: no speed read, for VR_Skewer_Fling neither a fast move nor a stop)
	if (snap != 0.0f)
	{
		ternary_77525 = -1.0f;
	}
	else
	{
		ternary_77525 = sp;
	}
	Ent (g_).set (&qfields::vr_skewer_lastsp, ternary_77525);
	// g.vr_skewer_lastv = v;
	Ent (g_).set (&qfields::vr_skewer_lastv, v);
	// if(g.vr_skewer_cut && time < g.vr_skewer_cutt + VR_SKEWER_CUT_SETTLE)
	t0 = E(g_)->vr_skewer_cut;
	t1 = t0 != 0.0f;
	if (QI(t1))
	{
		t1 = G->time < (E(g_)->vr_skewer_cutt + G->VR_RAGDOLL_LETGO_SPARE_);
	}
	if (t0 && t1)
	{
		// return FALSE; // (the swing that cut it, still going on through the body it came from)
		return 0.0f;
	}
	// if(w == world && !VR_HandMotionTracked(p, g.vr_skewer_hand))
	if (w == G->world.ofs () && !qc::VR_HandMotionTracked(p, E(g_)->vr_skewer_hand))
	{
		// return FALSE;
		return 0.0f;
	}
	// if(max(sp, lastsp) < cvar_hget(w != world ? cvarh_vr_embed_skewer_throw_burst : cvarh_vr_embed_skewer_swing_burst) || (w != world && g.vr_skewer_gentle))
	t1 = qbi::max_(sp, lastsp);
	if (w != G->world.ofs ())
	{
		ternary_77526 = G->cvarh_vr_embed_skewer_throw_burst;
	}
	else
	{
		ternary_77526 = G->cvarh_vr_embed_skewer_swing_burst;
	}
	t0 = t1 < qbi::cvar_hget(ternary_77526);
	if (!QI(t0))
	{
		t1 = (w != G->world.ofs ()) && E(g_)->vr_skewer_gentle;
	}
	if (t0 || t1)
	{
		// return FALSE;
		return 0.0f;
	}
	// entity ignore = w != world ? w : p;
	if (w != G->world.ofs ())
	{
		ternary_77528 = w;
	}
	else
	{
		ternary_77528 = p;
	}
	ignore = ternary_77528;
	// if(w == world)
	if (w == G->world.ofs ())
	{
		// VR_Skewer_Line(g);
		qc::VR_Skewer_Line(g_);
		// if(normalize(own) * vr_skewer_way >= VR_SKEWER_THRUST)
		QSETV(OFS_RETURN, qbi::normalize(own));
		if (qdot(QV(OFS_RETURN), G->vr_skewer_way) >= G->VR_SLAP_RADIAL_)
		{
			// return FALSE;
			return 0.0f;
		}
		// float reach = VR_Skewer_Radius(g) + 2;
	}
	reach = qc::VR_Skewer_Radius(g_) + 2.0f;
	// vector dir = v;
	dir = v;
	// if(sp < lastsp)
	if (sp < lastsp)
	{
		// dir = lastv;
		dir = lastv;
	}
	// float hit = FALSE;
	hit = 0.0f;
	// float vLen = vlen(v);
	vLen = qbi::vlen(v);
	// if(vLen > 0.01)
	if (vLen > 0.00999999978f)
	{
		// vector ahead = normalize(v) * reach;
		ahead = qbi::normalize(v) * reach;
		// traceline(from, g.vr_skewer_c + ahead, MOVE_HITMODEL_MELEE, ignore);
		QBUILTIN(qb::traceline, from, E(g_)->vr_skewer_c + ahead, G->MOVE_HITMODEL_MELEE_, ignore);
		// hit = ((trace_fraction < 1) && (trace_ent != p) && (trace_ent.carry_player != p || trace_ent == world));
		t1 = G->trace_ent.ofs () != p;
		t0 = (G->trace_fraction < 1.0f) && t1;
		if (QI(t0))
		{
			t1 = (E(G->trace_ent)->carry_player.ofs () != p) || (G->trace_ent == G->world);
		}
		hit = t0 && t1;
	}
	// if((!hit) && (vlen(lastv) > 0.01))
	t0 = !hit;
	if (QI(t0))
	{
		t1 = qbi::vlen(lastv) > 0.00999999978f;
	}
	if (t0 && t1)
	{
		// vector ahead2 = normalize(lastv) * reach;
		ahead2 = qbi::normalize(lastv) * reach;
		// traceline(g.vr_skewer_c, g.vr_skewer_c + ahead2, MOVE_HITMODEL_MELEE, ignore);
		QBUILTIN(qb::traceline, E(g_)->vr_skewer_c, E(g_)->vr_skewer_c + ahead2, G->MOVE_HITMODEL_MELEE_, ignore);
		// hit = ((trace_fraction < 1) && (trace_ent != p) && (trace_ent.carry_player != p || trace_ent == world));
		t1 = G->trace_ent.ofs () != p;
		hit = ((G->trace_fraction < 1.0f) && t1) && ((E(G->trace_ent)->carry_player.ofs () != p) || (G->trace_ent == G->world));
	}
	// if((!hit) && w != world)
	if ((!hit) && (w != G->world.ofs ()))
	{
		// hit = VR_Skewer_ThrownBounce(g, w, lastv, v, reach);
		hit = qc::VR_Skewer_ThrownBounce(g_, w, lastv, v, reach);
	}
	// if(!hit)
	if (!QI(hit))
	{
		// return FALSE;
		return 0.0f;
	}
	// dprint(sprintf("skewer: %s bursts on what it met at %.1f m/s\n", g.classname, max(sp, lastsp)));
	F(OFS_RETURN) = qbi::max_(sp, lastsp);
	QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(58411, "skewer: %s bursts on what it met at %.1f m/s\n"), E(g_)->classname.bits (), F(OFS_RETURN)));
	// if(w == world)
	if (w == G->world.ofs ())
	{
		// VRMeleeHapticByHand(g.vr_skewer_hand);
		qc::VRMeleeHapticByHand(E(g_)->vr_skewer_hand);
	}
	// VR_Gib_Burst(g, normalize(dir));
	QSETV(OFS_RETURN, qbi::normalize(dir));
	qc::VR_Gib_Burst(g_, QV(OFS_RETURN));
	// return TRUE;
	return G->TRUE_;
}

// vr_skewer.qc:687
void VR_Skewer_Tally (int g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Skewer_Tally, 3);
	float m, d, t0, t2;
	int p;
	glm::vec3 add, v3;
	// entity p = g.vr_skewer_p;
	p = E(g_)->vr_skewer_p.ofs ();
	// float m = VR_Skewer_Mass(g);
	m = qc::VR_Skewer_Mass(g_);
	// float d = vlen(g.vr_skewer_c - VRGetEntHandPos(p, g.vr_skewer_hand)) * (1 / VRMetersToUnits());
	t0 = E(g_)->vr_skewer_hand;
	t0 = qbi::vlen(E(g_)->vr_skewer_c - ((E(p)->handpos * float(t0 != G->cVR_OffHand)) + (E(p)->offhandpos * float(t0 == G->cVR_OffHand))));
	t2 = 1.0f / qc::VRMetersToUnits();
	d = t0 * t2;
	// vector add = '1 0 0' * m + '0 1 0' * (m * d) + '0 0 1' * (m * d * d);
	v3 = (glm::vec3(1.0f, 0.0f, 0.0f) * m) + (glm::vec3(0.0f, 1.0f, 0.0f) * (m * d));
	add = v3 + (glm::vec3(0.0f, 0.0f, 1.0f) * ((m * d) * d));
	// if(g.vr_skewer_hand == cVR_MainHand)
	if (E(g_)->vr_skewer_hand == G->TRUE_)
	{
		// p.vr_skewer_sum_main = p.vr_skewer_sum_main + add;
		Ent (p).set (&qfields::vr_skewer_sum_main, E(p)->vr_skewer_sum_main + add);
		// };
		return;
	}
	// p.vr_skewer_sum_off = p.vr_skewer_sum_off + add;
	Ent (p).set (&qfields::vr_skewer_sum_off, E(p)->vr_skewer_sum_off + add);
	// };
}

// vr_skewer.qc:711
float VR_Skewer_Fling (int g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Skewer_Fling, 2);
	float t1 = F(83708); // (read before written on a path: the VM's slot)
	float fling, sp, t0;
	int p;
	glm::vec3 ternary, v, v0;
	// float fling = cvar_hget(cvarh_vr_embed_cuton_fling);
	fling = qbi::cvar_hget(G->cvarh_vr_embed_cuton_fling);
	// float sp = g.vr_skewer_lastsp;
	sp = E(g_)->vr_skewer_lastsp;
	// if(fling <= 0 || time < g.vr_skewer_cutt + VR_SKEWER_CUT_SETTLE)
	t0 = fling <= 0.0f;
	if (!QI(t0))
	{
		t1 = G->time < (E(g_)->vr_skewer_cutt + G->VR_RAGDOLL_LETGO_SPARE_);
	}
	if (t0 || t1)
	{
		// g.vr_skewer_peak = 0;
		Ent (g_).set (&qfields::vr_skewer_peak, 0.0f);
		// return FALSE;
		return 0.0f;
	}
	// if(sp < 0)
	if (sp < 0.0f)
	{
		// return FALSE;
		return 0.0f;
	}
	// if(!VR_HandMotionTracked(g.vr_skewer_p, g.vr_skewer_hand))
	t0 = qc::VR_HandMotionTracked(QI(E(g_)->vr_skewer_p.bits ()), E(g_)->vr_skewer_hand);
	if (!QI(t0))
	{
		// if(time - g.vr_skewer_peakt > VR_SKEWER_FLING_WINDOW)
		if ((G->time - E(g_)->vr_skewer_peakt) > G->VR_COUNTER_PULSE_EVERY_)
		{
			// g.vr_skewer_peak = 0; // (the hand's own move long past: none)
			Ent (g_).set (&qfields::vr_skewer_peak, 0.0f);
			// return FALSE;
			return 0.0f;
		}
		// if(sp >= g.vr_skewer_peak)
		if (!(sp >= E(g_)->vr_skewer_peak)) goto s257628;
		// return FALSE; // (the look turning on: no stop, and no fast move of the hand's)
		return 0.0f;
	}
	// else if(sp >= g.vr_skewer_peak || time - g.vr_skewer_peakt > VR_SKEWER_FLING_WINDOW)
	t0 = sp >= E(g_)->vr_skewer_peak;
	if (!QI(t0))
	{
		t1 = (G->time - E(g_)->vr_skewer_peakt) > G->VR_COUNTER_PULSE_EVERY_;
	}
	if (t0 || t1)
	{
		// g.vr_skewer_peak = sp;
		Ent (g_).set (&qfields::vr_skewer_peak, sp);
		// g.vr_skewer_peakv = vlen(g.vr_skewer_lastv) > 0.001 ? normalize(g.vr_skewer_lastv) * sp * VRMetersToUnits() : '0 0 0';
		t0 = qbi::vlen(E(g_)->vr_skewer_lastv) > 0.00100000005f;
		if (QI(t0))
		{
			v0 = qbi::normalize(E(g_)->vr_skewer_lastv) * sp;
			ternary = v0 * qc::VRMetersToUnits();
		}
		else
		{
			ternary = glm::vec3(0.0f, 0.0f, 0.0f);
		}
		Ent (g_).set (&qfields::vr_skewer_peakv, ternary);
		// g.vr_skewer_peakt = time;
		Ent (g_).set (&qfields::vr_skewer_peakt, G->time);
		// return FALSE;
		return 0.0f;
	}
	// if(g.vr_skewer_peak < fling || sp > g.vr_skewer_peak * 0.5)
s257628:
	if (E(g_)->vr_skewer_peak < fling || sp > (E(g_)->vr_skewer_peak * 0.5f))
	{
		// return FALSE;
		return 0.0f;
	}
	// entity p = g.vr_skewer_p;
	p = E(g_)->vr_skewer_p.ofs ();
	// vector v = g.vr_skewer_peakv + p.velocity;
	v = E(g_)->vr_skewer_peakv + E(p)->velocity;
	// dprint(sprintf("skewer: %s flung off the edge: %.1f m/s, stopped to %.1f\n", g.classname, g.vr_skewer_peak, sp));
	QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(58412, "skewer: %s flung off the edge: %.1f m/s, stopped to %.1f\n"), E(g_)->classname.bits (), E(g_)->vr_skewer_peak, sp));
	// VR_Skewer_Off(g);
	qc::VR_Skewer_Off(g_);
	// g.velocity = v;
	Ent (g_).set (&qfields::velocity, v);
	// return TRUE;
	return G->TRUE_;
}

// vr_skewer.qc:756
void VR_Skewer_Think ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Skewer_Think, 5);
	int t1 = I(77501); // (read before written on a path: the VM's slot)
	int g_, t0;
	// entity g = self;
	g_ = G->self.ofs ();
	// g.nextthink = time;
	Ent (g_).set (&qfields::nextthink, G->time);
	// VR_Carry_KeepAlive(g); // (a fade on its other think)
	qc::VR_Carry_KeepAlive(g_);
	// if(!VR_Skewer_Find(g))
	t0 = QI(qc::VR_Skewer_Find(g_));
	if (!t0)
	{
		// VR_Skewer_Off(g);
		qc::VR_Skewer_Off(g_);
		// return;
		return;
	}
	// if(VR_Skewer_Grip(g))
	t0 = QI(qc::VR_Skewer_Grip(g_) != 0.0f);
	if (t0)
	{
		// return;
		return;
	}
	// if(!VR_Skewer_Place(g))
	t0 = QI(qc::VR_Skewer_Place(g_));
	if (!t0)
	{
		// VR_Skewer_Off(g);
		qc::VR_Skewer_Off(g_);
		// return;
		return;
	}
	// if(!VR_Skewer_Impact(g) && g.vr_skewer_w == world && !(g.vr_skewer_cut && VR_Skewer_Fling(g)))
	t0 = QI(!qc::VR_Skewer_Impact(g_));
	if (t0)
	{
		t1 = QI(E(g_)->vr_skewer_w == G->world);
	}
	t0 = QI(QF(t0) && QF(t1));
	if (t0)
	{
		t1 = QI(E(g_)->vr_skewer_cut);
		if (QF(t1) != 0.0f)
		{
			F(OFS_RETURN) = qc::VR_Skewer_Fling(g_);
		}
		t1 = QI(!(QF(t1) && F(OFS_RETURN)));
	}
	if (QF(t0) && QF(t1))
	{
		// VR_Skewer_Tally(g);
		qc::VR_Skewer_Tally(g_);
	}
	// };
}

// vr_skewer.qc:782
float VR_Skewer_FreeSlot (int p, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Skewer_FreeSlot, 3);
	float most, taken, s;
	int t1 = I(83708); // (read before written on a path: the VM's slot)
	int e, t0;
	// float most = VR_Skewer_Most(p, xHand);
	most = qc::VR_Skewer_Most(p, xHand);
	// float taken = 0;
	taken = 0.0f;
	// for(entity e = nextent(world); e; e = nextent(e))
	e = QBUILTINI(qb::nextent, G->world);
	for (;;)
	{
		frame.loop (1);
		if (!e) break;
		// if(e.vr_skewer_p == p && e.vr_skewer_w == world && e.vr_skewer_hand == xHand && !e.vr_skewer_cut)
		t0 = QI(E(e)->vr_skewer_p.ofs () == p);
		if (t0)
		{
			t1 = QI(E(e)->vr_skewer_w == G->world);
		}
		t0 = QI(QF(t0) && QF(t1));
		if (t0)
		{
			t1 = QI(E(e)->vr_skewer_hand == xHand);
		}
		t0 = QI(QF(t0) && QF(t1));
		if (t0)
		{
			t1 = QI(!E(e)->vr_skewer_cut);
		}
		if (QF(t0) && QF(t1))
		{
			// taken = taken | VR_Skewer_Bit(e.vr_skewer_slot);
			taken = (float)((int)taken | (int)qc::VR_Skewer_Bit(E(e)->vr_skewer_slot));
		}
		// }
		e = QBUILTINI(qb::nextent, e);
	}
	// for(float s = 0; s < most; ++s)
	s = 0.0f;
	for (;;)
	{
		frame.loop (2);
		if (!(s < most)) break;
		// if(!(taken & VR_Skewer_Bit(s)))
		t0 = QI((float)((int)taken & (int)qc::VR_Skewer_Bit(s)));
		if (!t0)
		{
			// return s;
			return s;
		}
		// }
		s = s + 1.0f;
	}
	// return -1;
	return -1.0f;
}

// vr_skewer.qc:804
float VR_Skewer_Thrust (int p, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Skewer_Thrust, 2);
	float t1 = F(83708); // (read before written on a path: the VM's slot)
	float t0;
	glm::vec3 v3;
	// if(!cvar_hget(cvarh_vr_embed) || !cvar_hget(cvarh_vr_embed_skewer_most) || !VR_Skewer_HasBlade(p, xHand) ||
	t0 = !qbi::cvar_hget(G->cvarh_vr_embed);
	if (!QI(t0))
	{
		t1 = !qbi::cvar_hget(G->cvarh_vr_embed_skewer_most);
	}
	t0 = t0 || t1;
	if (!QI(t0))
	{
		t1 = !qc::VR_Skewer_HasBlade(p, xHand);
	}
	t0 = t0 || t1;
	if (!QI(t0))
	{
		// !VR_Melee_Line(p, xHand, VR_Melee_Thing(p, xHand)))
		F(OFS_RETURN) = qc::VR_Melee_Thing(p, xHand);
		t1 = !qc::VR_Melee_Line(p, xHand, F(OFS_RETURN));
	}
	if (t0 || t1)
	{
		// return FALSE;
		return 0.0f;
	}
	// return normalize(VRGetEntHandVel(p, xHand)) * normalize(vr_mline_far - vr_mline_grip) >= VR_SKEWER_THRUST;
	QSETV(OFS_RETURN, qbi::normalize((E(p)->handvel * float(xHand != G->cVR_OffHand)) + (E(p)->offhandvel * float(xHand == G->cVR_OffHand))));
	v3 = QV(OFS_RETURN);
	t1 = qdot(v3, qbi::normalize(G->vr_mline_far - G->vr_mline_grip));
	return t1 >= G->VR_SLAP_RADIAL_;
}

// vr_skewer.qc:816
float VR_Skewer_Through (int b, int g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Skewer_Through, 5);
	float thick, t;
	glm::vec3 far_, pad, v0, v1;
	// vector far = b.mh_far + normalize(b.mh_far - b.mh_grip) * 2;
	v0 = E(b)->mh_far;
	v1 = qbi::normalize(E(b)->mh_far - E(b)->mh_grip) * 2.0f;
	far_ = v0 + v1;
	// float thick = max(0, cvar_hget(cvarh_vr_embed_skewer_thick));
	thick = qbi::max_(0.0f, qbi::cvar_hget(G->cvarh_vr_embed_skewer_thick));
	// float t = hitmodel_any(g, b.mh_grip, far, thick);
	t = QBUILTINF(qb::hitmodel_any, g_, E(b)->mh_grip, far_, thick);
	// if(t == -2)
	if (t == -2.0f)
	{
		// vector pad = '1 1 1' * thick;
		pad = glm::vec3(1.0f, 1.0f, 1.0f) * thick;
		// t = VR_SegmentBox(b.mh_grip, far, g.origin + g.mins - pad, g.origin + g.maxs + pad);
		v0 = (E(g_)->origin + E(g_)->mins) - pad;
		t = qc::VR_SegmentBox(E(b)->mh_grip, far_, v0, (E(g_)->origin + E(g_)->maxs) + pad);
	}
	// return t >= 0;
	return t >= 0.0f;
}

// vr_skewer.qc:830
float VR_Skewer_Can (int p, float xHand, int g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Skewer_Can, 2);
	float t0, t1;
	// return cvar_hget(cvarh_vr_embed) && cvar_hget(cvarh_vr_embed_skewer_most) > 0 && p.ishuman && !g.vr_sgib && g.carry_player == world &&
	t0 = qbi::cvar_hget(G->cvarh_vr_embed);
	t1 = t0 != 0.0f;
	if (QI(t1))
	{
		t1 = qbi::cvar_hget(G->cvarh_vr_embed_skewer_most) > 0.0f;
	}
	t0 = t0 && t1;
	t1 = E(p)->ishuman;
	t0 = t0 && t1;
	if (QI(t0))
	{
		t1 = !E(g_)->vr_sgib;
	}
	t0 = t0 && t1;
	if (QI(t0))
	{
		t1 = E(g_)->carry_player == G->world;
	}
	t0 = t0 && t1;
	if (QI(t0))
	{
		// g.vr_skewer_p == world && VR_Skewer_HasBlade(p, xHand);
		t1 = E(g_)->vr_skewer_p == G->world;
	}
	t0 = t0 && t1;
	if (QI(t0))
	{
		F(OFS_RETURN) = qc::VR_Skewer_HasBlade(p, xHand);
	}
	return t0 && F(OFS_RETURN);
}

// vr_skewer.qc:838
float VR_Skewer_GoesBy (float xHand, int b)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Skewer_GoesBy, 4);
	float t1 = F(83709); // (read before written on a path: the VM's slot)
	float t0;
	int g_;
	// entity g = b.mh_c_ent;
	g_ = E(b)->mh_c_ent.ofs ();
	// if(!g.vr_gib || !VR_Skewer_Can(self, xHand, g) || VR_Embed_StabWhy(b, b.mh_c_pos, b.mh_c_dir, b.mh_speed, 0, b.mh_kind) != string_null ||
	t0 = !E(g_)->vr_gib;
	if (!QI(t0))
	{
		t1 = !qc::VR_Skewer_Can(G->self.ofs (), xHand, g_);
	}
	t0 = t0 || t1;
	if (!QI(t0))
	{
		I(OFS_RETURN) = qc::VR_Embed_StabWhy(b, E(b)->mh_c_pos, E(b)->mh_c_dir, E(b)->mh_speed, 0.0f, E(b)->mh_kind);
		t1 = QCPP_SNE(I(OFS_RETURN), G->string_null);
	}
	t0 = t0 || t1;
	if (!QI(t0))
	{
		// VR_Skewer_Through(b, g))
		F(OFS_RETURN) = qc::VR_Skewer_Through(b, g_);
	}
	if (t0 || F(OFS_RETURN))
	{
		// return FALSE;
		return 0.0f;
	}
	// if(cvar_hget(cvarh_vr_debug_embed))
	t0 = qbi::cvar_hget(G->cvarh_vr_debug_embed) != 0.0f;
	if (QI(t0))
	{
		// embedsay(sprintf("%s NOT SKEWERED: the blade's line goes by it", g.classname));
		QBUILTIN(qb::embedsay, QBUILTINF(qb::sprintf, QSTR(58413, "%s NOT SKEWERED: the blade's line goes by it"), E(g_)->classname.bits ()));
	}
	// return TRUE;
	return G->TRUE_;
}

// vr_skewer.qc:855
float VR_Skewer_SweepPasses (float xHand, int b, int e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Skewer_SweepPasses, 3);
	float t0;
	bool t1;
	// return e.vr_gib && VR_Skewer_Can(self, xHand, e) && VR_Skewer_Thrust(self, xHand) && !VR_Skewer_Through(b, e);
	t0 = E(e)->vr_gib;
	t1 = t0 != 0.0f;
	if (t1)
	{
		F(OFS_RETURN) = qc::VR_Skewer_Can(G->self.ofs (), xHand, e);
	}
	t0 = (t0 && F(OFS_RETURN)) && qc::VR_Skewer_Thrust(G->self.ofs (), xHand);
	if (QI(t0))
	{
		t1 = !qc::VR_Skewer_Through(b, e);
	}
	return t0 && t1;
}

// vr_skewer.qc:864
float VR_Skewer_AirTarget (float xHand, int e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Skewer_AirTarget, 3);
	float t0, t1;
	// return e.vr_gib && e.owner == self && e.carry_player == world && e.solid == SOLID_NOT_BUT_TOUCHABLE && e.takedamage &&
	t0 = E(e)->vr_gib;
	t1 = t0 != 0.0f;
	if (QI(t1))
	{
		t1 = E(e)->owner == G->self;
	}
	t0 = t0 && t1;
	if (QI(t0))
	{
		t1 = E(e)->carry_player == G->world;
	}
	t0 = (t0 && t1) && E(e)->solid == G->AID_LAVA_NAILS_;
	t0 = t0 && E(e)->takedamage;
	if (QI(t0))
	{
		// VR_Skewer_Can(self, xHand, e) && VR_Skewer_Thrust(self, xHand);
		F(OFS_RETURN) = qc::VR_Skewer_Can(G->self.ofs (), xHand, e);
	}
	t0 = t0 && F(OFS_RETURN);
	if (QI(t0))
	{
		F(OFS_RETURN) = qc::VR_Skewer_Thrust(G->self.ofs (), xHand);
	}
	return t0 && F(OFS_RETURN);
}

// vr_skewer.qc:871
float VR_Skewer_Blow (float xHand, int b, int g_, glm::vec3 xAt, glm::vec3 xDir, float xSpeed, float xKind)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Skewer_Blow, 4);
	float slot, ternary, ternary_77515, t1;
	int why, ternary_77513, ternary_77514;
	glm::vec3 a, f, u;
	// if(!VR_Skewer_Can(self, xHand, g))
	t1 = qc::VR_Skewer_Can(G->self.ofs (), xHand, g_);
	if (!QI(t1))
	{
		// return FALSE;
		return 0.0f;
	}
	// string why = VR_Embed_StabWhy(b, xAt, xDir, xSpeed, 0, xKind);
	why = qc::VR_Embed_StabWhy(b, xAt, xDir, xSpeed, 0.0f, xKind);
	// float slot = why == string_null ? VR_Skewer_FreeSlot(self, xHand) : -1;
	if (QCPP_SEQ(why, G->string_null))
	{
		t1 = qc::VR_Skewer_FreeSlot(G->self.ofs (), xHand);
		ternary = t1;
	}
	else
	{
		ternary = -1.0f;
	}
	slot = ternary;
	// if(cvar_hget(cvarh_vr_debug_embed))
	t1 = qbi::cvar_hget(G->cvarh_vr_debug_embed) != 0.0f;
	if (QI(t1))
	{
		// embedsay(why != string_null ? sprintf("%s NOT SKEWERED: %s", g.classname, why) :
		if (QI(QCPP_SNE(why, G->string_null)))
		{
			t1 = QBUILTINF(qb::sprintf, QSTR(58414, "%s NOT SKEWERED: %s"), E(g_)->classname.bits (), why);
			ternary_77513 = QI(t1);
			// (slot < 0 ? sprintf("%s NOT SKEWERED: the blade is full", g.classname) : sprintf("%s skewered: %.1f m/s", g.classname, xSpeed)));
		}
		else
		{
			if (slot < 0.0f)
			{
				t1 = QBUILTINF(qb::sprintf, QSTR(58415, "%s NOT SKEWERED: the blade is full"), E(g_)->classname.bits ());
				ternary_77514 = QI(t1);
			}
			else
			{
				ternary_77514 = QBUILTINI(qb::sprintf, QSTR(58416, "%s skewered: %.1f m/s"), E(g_)->classname.bits (), xSpeed);
			}
			ternary_77513 = ternary_77514;
		}
		QBUILTIN(qb::embedsay, ternary_77513);
	}
	// if(slot < 0)
	if (slot < 0.0f)
	{
		// return FALSE;
		return 0.0f;
	}
	// VR_Head_StopFlies(g);
	qc::VR_Head_StopFlies(g_);
	// g.vr_skewer_cut = FALSE;
	Ent (g_).set (&qfields::vr_skewer_cut, 0.0f);
	// g.vr_skewer_p = self;
	Ent (g_).set (&qfields::vr_skewer_p, G->self);
	// VR_Skewer_Link(g); // (the shots' list: VR_Gib_TraceHeld)
	qc::VR_Skewer_Link(g_);
	// g.vr_skewer_hand = xHand;
	Ent (g_).set (&qfields::vr_skewer_hand, xHand);
	// g.vr_skewer_slot = slot;
	Ent (g_).set (&qfields::vr_skewer_slot, slot);
	// g.vr_skewer_shift = 0;
	Ent (g_).set (&qfields::vr_skewer_shift, 0.0f);
	// g.vr_skewer_grip = 0;
	Ent (g_).set (&qfields::vr_skewer_grip, 0.0f);
	// g.vr_skewer_lastt = 0;
	Ent (g_).set (&qfields::vr_skewer_lastt, 0.0f);
	// g.vr_skewer_inst = VRGetEntWeaponInst(self, xHand);
	I(OFS_RETURN) = qc::VRGetEntWeaponInst(G->self.ofs (), xHand);
	Ent (g_).set (&qfields::vr_skewer_inst, Ent (I(OFS_RETURN)));
	// g.vr_skewer_w = world;
	Ent (g_).set (&qfields::vr_skewer_w, G->world);
	// g.vr_skewer_mass = VR_Skewer_Mass(g);
	F(OFS_RETURN) = qc::VR_Skewer_Mass(g_);
	Ent (g_).set (&qfields::vr_skewer_mass, F(OFS_RETURN));
	// g.vr_skewer_think = g.think;
	Ent (g_).set (&qfields::vr_skewer_think, E(g_)->think);
	// g.vr_skewer_next = g.nextthink > time ? g.nextthink - time : 0;
	if (E(g_)->nextthink > G->time)
	{
		ternary_77515 = E(g_)->nextthink - G->time;
	}
	else
	{
		ternary_77515 = 0.0f;
	}
	Ent (g_).set (&qfields::vr_skewer_next, ternary_77515);
	// g.think = VR_Skewer_Think;
	Ent (g_).set (&qfields::think, G->VR_Skewer_Think);
	// g.nextthink = time;
	Ent (g_).set (&qfields::nextthink, G->time);
	// g.movetype = MOVETYPE_NONE;
	Ent (g_).set (&qfields::movetype, 0.0f);
	// g.solid = SOLID_NOT;
	Ent (g_).set (&qfields::solid, 0.0f);
	// g.velocity = '0 0 0';
	Ent (g_).set (&qfields::velocity, glm::vec3(0.0f, 0.0f, 0.0f));
	// g.avelocity = '0 0 0';
	Ent (g_).set (&qfields::avelocity, glm::vec3(0.0f, 0.0f, 0.0f));
	// g.vr_spin = '0 0 0';
	Ent (g_).set (&qfields::vr_spin, glm::vec3(0.0f, 0.0f, 0.0f));
	// g.vr_gib_flight = 0;
	Ent (g_).set (&qfields::vr_gib_flight, 0.0f);
	// g.owner = world; // (skewered in the air: its throw is over, VR_Skewer_AirTarget)
	Ent (g_).set (&qfields::owner, G->world);
	// g.carry_thrown = 0;
	Ent (g_).set (&qfields::carry_thrown, 0.0f);
	// g.vr_throw_self = 0;
	Ent (g_).set (&qfields::vr_throw_self, 0.0f);
	// g.flags = g.flags - (g.flags & (FL_FORCEGRABBABLE | FL_ONGROUND));
	t1 = E(g_)->flags - (float)((int)E(g_)->flags & (int)33280.0f);
	Ent (g_).set (&qfields::flags, t1);
	// vector a = g.angles;
	a = E(g_)->angles;
	// a_x = -a_x;
	a.x = 0.0f - a.x;
	// makevectors(a);
	QBUILTIN(qb::makevectors, a);
	// vector f = v_forward;
	f = G->v_forward;
	// vector u = v_up;
	u = G->v_up;
	// VR_Skewer_Basis(g);
	qc::VR_Skewer_Basis(g_);
	// g.vr_skewer_fw = VR_Skewer_ToBasis(f);
	QSETV(OFS_RETURN, qc::VR_Skewer_ToBasis(f));
	Ent (g_).set (&qfields::vr_skewer_fw, QV(OFS_RETURN));
	// g.vr_skewer_up = VR_Skewer_ToBasis(u);
	QSETV(OFS_RETURN, qc::VR_Skewer_ToBasis(u));
	Ent (g_).set (&qfields::vr_skewer_up, QV(OFS_RETURN));
	// VR_Skewer_Place(g);
	qc::VR_Skewer_Place(g_);
	// VRSetMeleeHitSoundPlayed(xHand, TRUE);
	qc::VRSetMeleeHitSoundPlayed(xHand, G->TRUE_);
	// VRMeleeHapticByHand(xHand);
	qc::VRMeleeHapticByHand(xHand);
	// VR_Gib_Squish(g, 0.8);
	qc::VR_Gib_Squish(g_, 0.800000012f);
	// return TRUE;
	return G->TRUE_;
}

// vr_skewer.qc:932
void VR_Skewer_SwingHit (float xHand, int b)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Skewer_SwingHit, 4);
	float at, reach, ternary, t1, t2;
	int e, t0;
	glm::vec3 line, v0;
	// if(b.mh_c_ent.vr_gib || b.mh_kind == VR_MKIND_STAB || b.mh_c_pos == '0 0 0' || b.mh_speed < cvar_hget(cvarh_vr_embed_skewer_swing_burst))
	t0 = QI(E(E(b)->mh_c_ent)->vr_gib);
	t1 = QF(t0) != 0.0f;
	if (!QI(t1))
	{
		t1 = E(b)->mh_kind == G->TRUE_;
	}
	t0 = QI(QF(t0) || t1);
	if (!t0)
	{
		t1 = qveq(E(b)->mh_c_pos, glm::vec3(0.0f, 0.0f, 0.0f));
	}
	t0 = QI(QF(t0) || t1);
	if (!t0)
	{
		t1 = E(b)->mh_speed;
		t1 = t1 < qbi::cvar_hget(G->cvarh_vr_embed_skewer_swing_burst);
	}
	if (QF(t0) || t1)
	{
		// return;
		return;
	}
	// vector line = b.mh_far - b.mh_grip;
	line = E(b)->mh_far - E(b)->mh_grip;
	// float at = (b.mh_far - b.mh_c_pos) * normalize(line); // (from the tip)
	v0 = E(b)->mh_far - E(b)->mh_c_pos;
	at = qdot(v0, qbi::normalize(line));
	// float reach = cvar_hget(cvarh_vr_embed_skewer_swing_reach);
	reach = qbi::cvar_hget(G->cvarh_vr_embed_skewer_swing_reach);
	// for(entity e = nextent(world); e; e = nextent(e))
	e = QBUILTINI(qb::nextent, G->world);
	for (;;)
	{
		frame.loop (1);
		if (!e) break;
		// if(e.vr_skewer_p == self && e.vr_skewer_w == world && e.vr_skewer_hand == xHand &&
		t0 = QI(E(e)->vr_skewer_p == G->self);
		if (t0)
		{
			t1 = E(e)->vr_skewer_w == G->world;
		}
		t0 = QI(QF(t0) && t1);
		if (t0)
		{
			t1 = E(e)->vr_skewer_hand == xHand;
		}
		t0 = QI(QF(t0) && t1);
		if (t0)
		{
			// !(e.vr_skewer_cut && time < e.vr_skewer_cutt + VR_SKEWER_CUT_SETTLE) &&
			t1 = E(e)->vr_skewer_cut;
			t2 = t1 != 0.0f;
			if (QI(t2))
			{
				t2 = G->time < (E(e)->vr_skewer_cutt + G->VR_RAGDOLL_LETGO_SPARE_);
			}
			t1 = !(t1 && t2);
		}
		t0 = QI(QF(t0) && t1);
		if (t0)
		{
			// fabs(at - (e.vr_skewer_cut ? (b.mh_far - e.vr_skewer_c) * normalize(line) : VR_Skewer_Back(e, vlen(line)))) <= VR_Skewer_Radius(e) + reach)
			if (E(e)->vr_skewer_cut != 0.0f)
			{
				v0 = E(b)->mh_far - E(e)->vr_skewer_c;
				ternary = qdot(v0, qbi::normalize(line));
			}
			else
			{
				F(OFS_RETURN) = qbi::vlen(line);
				ternary = qc::VR_Skewer_Back(e, F(OFS_RETURN));
			}
			t1 = qbi::fabs(at - ternary);
			t2 = qc::VR_Skewer_Radius(e) + reach;
			t1 = t1 <= t2;
		}
		if (QF(t0) && t1)
		{
			// dprint(sprintf("skewer: %s bursts: the swing's contact at it, %.1f m/s\n", e.classname, b.mh_speed));
			QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(58418, "skewer: %s bursts: the swing's contact at it, %.1f m/s\n"), E(e)->classname.bits (), E(b)->mh_speed));
			// VR_Gib_Burst(e, b.mh_c_dir);
			qc::VR_Gib_Burst(e, E(b)->mh_c_dir);
		}
		// }
		e = QBUILTINI(qb::nextent, e);
	}
	// };
}

// vr_skewer.qc:958
float VR_Skewer_CutOn (int g_, int c, int by, float xHow, glm::vec3 xCut)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Skewer_CutOn, 2);
	float t9 = F(83709); // (read before written on a path: the VM's slot)
	float hand, bestD, h, th, d, n, depthShare, ternary, t0;
	int e;
	glm::vec3 on, at, lw, a0, mid0, cNow, sw, want, a, f, u, mid, c0, v0, v3;
	// if(g == world || !g.vr_gib || xHow != QVR_DECAP_SWING || !(by.flags & FL_CLIENT) || !by.ishuman || by.health <= 0 ||
	t0 = g_ == G->world.ofs () || !E(g_)->vr_gib;
	t9 = xHow != G->TRUE_;
	t0 = t0 || t9;
	if (!QI(t0))
	{
		t9 = !(float)((int)E(by)->flags & (int)G->FL_CLIENT_);
	}
	t0 = t0 || t9;
	if (!QI(t0))
	{
		t9 = !E(by)->ishuman;
	}
	t0 = t0 || t9;
	if (!QI(t0))
	{
		t9 = E(by)->health <= 0.0f;
	}
	t0 = t0 || t9;
	if (!QI(t0))
	{
		// !cvar_hget(cvarh_vr_embed) || g.carry_player != world || g.vr_skewer_p != world)
		t9 = !qbi::cvar_hget(G->cvarh_vr_embed);
	}
	t0 = t0 || t9;
	if (!QI(t0))
	{
		t9 = E(g_)->carry_player != G->world;
	}
	t0 = t0 || t9;
	if (!QI(t0))
	{
		t9 = E(g_)->vr_skewer_p != G->world;
	}
	if (t0 || t9)
	{
		// return FALSE;
		return 0.0f;
	}
	// float hand = -1;
	hand = -1.0f;
	// float bestD = VR_SKEWER_CUT_REACH;
	bestD = G->QVR_VRBITS0_MAINHAND_PREVGRABBING_;
	// vector on = '0 0 0';
	on = glm::vec3(0.0f, 0.0f, 0.0f);
	// for(float h = 0; h < 2; ++h)
	h = 0.0f;
	for (;;)
	{
		frame.loop (2);
		if (!(h < 2.0f)) break;
		// float th = VR_Melee_Thing(by, h);
		th = qc::VR_Melee_Thing(by, h);
		// if(!VR_Skewer_CutBlade(by, h) || !VR_Melee_Line(by, h, th))
		t0 = !qc::VR_Skewer_CutBlade(by, h);
		if (!QI(t0))
		{
			t9 = !qc::VR_Melee_Line(by, h, th);
		}
		if (t0 || t9)
		{
			// continue;
			// vector at = VR_Blade_EdgePoint(th, xCut); // (the drawn edge's nearest point: its curve, from its Blade Start)
		}
		else
		{
			at = qc::VR_Blade_EdgePoint(th, xCut);
			// float d = vlen(xCut - at);
			d = qbi::vlen(xCut - at);
			// if(d < bestD)
			if (d < bestD)
			{
				// hand = h;
				hand = h;
				// bestD = d;
				bestD = d;
				// on = at;
				on = at;
			}
			// }
		}
		h = h + 1.0f;
	}
	// if(hand < 0)
	if (hand < 0.0f)
	{
		// dprint(sprintf("skewer: %s cut off, not onto a blade: no edge at the cut\n", g.classname));
		QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(58419, "skewer: %s cut off, not onto a blade: no edge at the cut\n"), E(g_)->classname.bits ()));
		// return FALSE;
		return 0.0f;
	}
	// float n = 0;
	n = 0.0f;
	// for(entity e = nextent(world); e; e = nextent(e))
	e = QBUILTINI(qb::nextent, G->world);
	for (;;)
	{
		frame.loop (1);
		if (!e) break;
		// if(e.vr_skewer_p == by && e.vr_skewer_cut && e.vr_skewer_hand == hand)
		t9 = E(e)->vr_skewer_cut;
		t0 = (E(e)->vr_skewer_p.ofs () == by) && t9;
		if (QI(t0))
		{
			t9 = E(e)->vr_skewer_hand == hand;
		}
		if (t0 && t9)
		{
			// n = n + 1;
			n = n + 1.0f;
		}
		// }
		e = QBUILTINI(qb::nextent, e);
	}
	// if(n >= VR_Skewer_Most(by, hand))
	t0 = n >= qc::VR_Skewer_Most(by, hand);
	if (QI(t0))
	{
		// dprint(sprintf("skewer: %s cut off, not onto the blade: it has %g already\n", g.classname, n));
		QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(58420, "skewer: %s cut off, not onto the blade: it has %g already\n"), E(g_)->classname.bits (), n));
		// return FALSE;
		return 0.0f;
	}
	// VR_Head_StopFlies(g);
	qc::VR_Head_StopFlies(g_);
	// setorigin(g, g.origin + (on - xCut)); // (its cut end on the edge)
	QBUILTIN(qb::setorigin, g_, E(g_)->origin + (on - xCut));
	// float depthShare = max(0, min(1, cvar_hget(cvarh_vr_embed_cuton_depth)));
	F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_embed_cuton_depth);
	depthShare = qbi::max_(0.0f, qbi::min_(1.0f, F(OFS_RETURN)));
	// if(depthShare > 0 && VR_Melee_Line(by, hand, VR_Melee_Thing(by, hand)))
	t0 = depthShare > 0.0f;
	if (QI(t0))
	{
		F(OFS_RETURN) = qc::VR_Melee_Thing(by, hand);
		F(OFS_RETURN) = qc::VR_Melee_Line(by, hand, F(OFS_RETURN));
	}
	if (t0 && F(OFS_RETURN))
	{
		// vector lw = normalize(vr_mline_far - vr_mline_grip);
		lw = qbi::normalize(G->vr_mline_far - G->vr_mline_grip);
		// vector a0 = g.angles;
		a0 = E(g_)->angles;
		// a0_x = -a0_x;
		a0.x = 0.0f - a0.x;
		// makevectors(a0);
		QBUILTIN(qb::makevectors, a0);
		// vector mid0 = (g.mins + g.maxs) * 0.5;
		mid0 = (E(g_)->mins + E(g_)->maxs) * 0.5f;
		// vector cNow = g.origin + v_forward * mid0_x - v_right * mid0_y + v_up * mid0_z;
		v0 = E(g_)->origin + (G->v_forward * mid0.x);
		v0 = v0 - (G->v_right * mid0.y);
		cNow = v0 + (G->v_up * mid0.z);
		// vector sw = VRGetEntHandVel(by, hand);
		sw = (E(by)->handvel * float(hand != G->cVR_OffHand)) + (E(by)->offhandvel * float(hand == G->cVR_OffHand));
		// sw = sw - lw * (sw * lw);
		sw = sw - (lw * qdot(sw, lw));
		// if(vlen(sw) < 1) // (m/s: no swing to go by)
		t9 = qbi::vlen(sw) < 1.0f;
		if (QI(t9))
		{
			// sw = cNow - on;
			sw = cNow - on;
			// sw = sw - lw * (sw * lw);
			sw = sw - (lw * qdot(sw, lw));
		}
		// if(vlen(sw) > 0.001)
		t9 = qbi::vlen(sw) > 0.00100000005f;
		if (QI(t9))
		{
			// vector want = on + normalize(sw) * (VR_Skewer_Radius(g) * (1 - depthShare));
			QSETV(OFS_RETURN, qbi::normalize(sw));
			v3 = QV(OFS_RETURN);
			F(OFS_RETURN) = qc::VR_Skewer_Radius(g_);
			want = on + (v3 * (F(OFS_RETURN) * (1.0f - depthShare)));
			// setorigin(g, g.origin + (want - cNow));
			QBUILTIN(qb::setorigin, g_, E(g_)->origin + (want - cNow));
		}
		// g.vr_skewer_cut = TRUE;
	}
	Ent (g_).set (&qfields::vr_skewer_cut, G->TRUE_);
	// g.vr_skewer_cutt = time;
	Ent (g_).set (&qfields::vr_skewer_cutt, G->time);
	// g.vr_skewer_peak = 0;
	Ent (g_).set (&qfields::vr_skewer_peak, 0.0f);
	// g.vr_skewer_p = by;
	Ent (g_).set (&qfields::vr_skewer_p, Ent (by));
	// VR_Skewer_Link(g); // (the shots' list: VR_Gib_TraceHeld)
	qc::VR_Skewer_Link(g_);
	// g.vr_skewer_hand = hand;
	Ent (g_).set (&qfields::vr_skewer_hand, hand);
	// g.vr_skewer_slot = 0;
	Ent (g_).set (&qfields::vr_skewer_slot, 0.0f);
	// g.vr_skewer_shift = 0;
	Ent (g_).set (&qfields::vr_skewer_shift, 0.0f);
	// g.vr_skewer_grip = 0;
	Ent (g_).set (&qfields::vr_skewer_grip, 0.0f);
	// g.vr_skewer_lastt = 0;
	Ent (g_).set (&qfields::vr_skewer_lastt, 0.0f);
	// g.vr_skewer_inst = VRGetEntWeaponInst(by, hand);
	I(OFS_RETURN) = qc::VRGetEntWeaponInst(by, hand);
	Ent (g_).set (&qfields::vr_skewer_inst, Ent (I(OFS_RETURN)));
	// g.vr_skewer_w = world;
	Ent (g_).set (&qfields::vr_skewer_w, G->world);
	// g.vr_skewer_mass = VR_Skewer_Mass(g);
	F(OFS_RETURN) = qc::VR_Skewer_Mass(g_);
	Ent (g_).set (&qfields::vr_skewer_mass, F(OFS_RETURN));
	// g.vr_skewer_think = g.think;
	Ent (g_).set (&qfields::vr_skewer_think, E(g_)->think);
	// g.vr_skewer_next = g.nextthink > time ? g.nextthink - time : 0;
	if (E(g_)->nextthink > G->time)
	{
		ternary = E(g_)->nextthink - G->time;
	}
	else
	{
		ternary = 0.0f;
	}
	Ent (g_).set (&qfields::vr_skewer_next, ternary);
	// g.think = VR_Skewer_Think;
	Ent (g_).set (&qfields::think, G->VR_Skewer_Think);
	// g.nextthink = time;
	Ent (g_).set (&qfields::nextthink, G->time);
	// g.movetype = MOVETYPE_NONE;
	Ent (g_).set (&qfields::movetype, 0.0f);
	// g.solid = SOLID_NOT;
	Ent (g_).set (&qfields::solid, 0.0f);
	// g.velocity = '0 0 0';
	Ent (g_).set (&qfields::velocity, glm::vec3(0.0f, 0.0f, 0.0f));
	// g.avelocity = '0 0 0';
	Ent (g_).set (&qfields::avelocity, glm::vec3(0.0f, 0.0f, 0.0f));
	// g.vr_spin = '0 0 0';
	Ent (g_).set (&qfields::vr_spin, glm::vec3(0.0f, 0.0f, 0.0f));
	// g.vr_gib_flight = 0;
	Ent (g_).set (&qfields::vr_gib_flight, 0.0f);
	// g.vr_gib_flingtill = 0; // (no wall to stick to: its fling watch ends)
	Ent (g_).set (&qfields::vr_gib_flingtill, 0.0f);
	// g.flags = g.flags - (g.flags & (FL_FORCEGRABBABLE | FL_ONGROUND));
	t9 = E(g_)->flags - (float)((int)E(g_)->flags & (int)33280.0f);
	Ent (g_).set (&qfields::flags, t9);
	// vector a = g.angles;
	a = E(g_)->angles;
	// a_x = -a_x;
	a.x = 0.0f - a.x;
	// makevectors(a);
	QBUILTIN(qb::makevectors, a);
	// vector f = v_forward;
	f = G->v_forward;
	// vector u = v_up;
	u = G->v_up;
	// vector mid = (g.mins + g.maxs) * 0.5;
	mid = (E(g_)->mins + E(g_)->maxs) * 0.5f;
	// vector c0 = g.origin + v_forward * mid_x - v_right * mid_y + v_up * mid_z;
	v3 = E(g_)->origin + (G->v_forward * mid.x);
	v3 = v3 - (G->v_right * mid.y);
	c0 = v3 + (G->v_up * mid.z);
	// VR_Skewer_Basis(g);
	qc::VR_Skewer_Basis(g_);
	// g.vr_skewer_fw = VR_Skewer_ToBasis(f);
	QSETV(OFS_RETURN, qc::VR_Skewer_ToBasis(f));
	Ent (g_).set (&qfields::vr_skewer_fw, QV(OFS_RETURN));
	// g.vr_skewer_up = VR_Skewer_ToBasis(u);
	QSETV(OFS_RETURN, qc::VR_Skewer_ToBasis(u));
	Ent (g_).set (&qfields::vr_skewer_up, QV(OFS_RETURN));
	// g.vr_skewer_at = VR_Skewer_ToBasis(c0 - vr_skewer_o);
	QSETV(OFS_RETURN, qc::VR_Skewer_ToBasis(c0 - G->vr_skewer_o));
	Ent (g_).set (&qfields::vr_skewer_at, QV(OFS_RETURN));
	// VR_Skewer_Place(g);
	qc::VR_Skewer_Place(g_);
	// VRMeleeHapticByHand(hand);
	qc::VRMeleeHapticByHand(hand);
	// dprint(sprintf("skewer: %s cut off %s onto hand %g's blade (its edge %.1f units from the cut)\n", g.classname, c.classname, hand, bestD));
	QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(58421, "skewer: %s cut off %s onto hand %g's blade (its edge %.1f un..."), E(g_)->classname.bits (), E(c)->classname.bits (), hand, bestD));
	// return TRUE;
	return G->TRUE_;
}

// vr_skewer.qc:1072
void VR_Skewer_AllOff (int p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Skewer_AllOff, 2);
	int e;
	// for(entity e = nextent(world); e; e = nextent(e))
	e = QBUILTINI(qb::nextent, G->world);
	for (;;)
	{
		frame.loop (1);
		if (!e) break;
		// if(e.vr_skewer_p == p)
		if (E(e)->vr_skewer_p.ofs () == p)
		{
			// VR_Skewer_Off(e);
			qc::VR_Skewer_Off(e);
		}
		// }
		e = QBUILTINI(qb::nextent, e);
	}
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_Skewer_ToBasis ()
{
	float *const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_Skewer_ToBasis (QV(OFS_PARM0));
	QSETV(OFS_RETURN, r);
}
void VR_Skewer_FromBasis ()
{
	float *const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_Skewer_FromBasis (QV(OFS_PARM0));
	QSETV(OFS_RETURN, r);
}
void VR_Skewer_Bit ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Skewer_Bit (F(OFS_PARM0));
}
void VR_Skewer_HasBlade ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Skewer_HasBlade (I(OFS_PARM0), F(OFS_PARM1));
}
void VR_Skewer_Most ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Skewer_Most (I(OFS_PARM0), F(OFS_PARM1));
}
void VR_Skewer_CutBlade ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Skewer_CutBlade (I(OFS_PARM0), F(OFS_PARM1));
}
void VR_Skewer_Radius ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Skewer_Radius (I(OFS_PARM0));
}
void VR_Skewer_Mass ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Skewer_Mass (I(OFS_PARM0));
}
void VR_Skewer_Place0 ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Skewer_Place0 (I(OFS_PARM0));
}
void VR_Skewer_Back ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Skewer_Back (I(OFS_PARM0), F(OFS_PARM1));
}
void VR_Skewer_Basis ()
{
	float *const qg = qcvm->globals;
	qc::VR_Skewer_Basis (I(OFS_PARM0));
	QCPP_DONEG();
}
void VR_Skewer_Line ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Skewer_Line (I(OFS_PARM0));
}
void VR_Skewer_SetAt ()
{
	float *const qg = qcvm->globals;
	qc::VR_Skewer_SetAt (I(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void VR_Skewer_Place ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Skewer_Place (I(OFS_PARM0));
}
void VR_Skewer_Clear ()
{
	float *const qg = qcvm->globals;
	qc::VR_Skewer_Clear (I(OFS_PARM0));
	QCPP_DONEG();
}
void VR_Skewer_Off ()
{
	float *const qg = qcvm->globals;
	qc::VR_Skewer_Off (I(OFS_PARM0));
	QCPP_DONEG();
}
void VR_Skewer_Take ()
{
	float *const qg = qcvm->globals;
	qc::VR_Skewer_Take (I(OFS_PARM0), I(OFS_PARM1), F(OFS_PARM2));
	QCPP_DONEG();
}
void VR_Skewer_Find ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Skewer_Find (I(OFS_PARM0));
}
void VR_Skewer_Gripper ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Skewer_Gripper (I(OFS_PARM0), I(OFS_PARM1));
}
void VR_Skewer_ForGrip ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::VR_Skewer_ForGrip (I(OFS_PARM0), F(OFS_PARM1));
}
void VR_Skewer_GripEnd ()
{
	float *const qg = qcvm->globals;
	qc::VR_Skewer_GripEnd (I(OFS_PARM0));
	QCPP_DONEG();
}
void VR_Skewer_Grip ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Skewer_Grip (I(OFS_PARM0));
}
void VR_Skewer_ThrownBounce ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Skewer_ThrownBounce (I(OFS_PARM0), I(OFS_PARM1), QV(OFS_PARM2), QV(OFS_PARM3), F(OFS_PARM4));
}
void VR_Skewer_Impact ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Skewer_Impact (I(OFS_PARM0));
}
void VR_Skewer_Tally ()
{
	float *const qg = qcvm->globals;
	qc::VR_Skewer_Tally (I(OFS_PARM0));
	QCPP_DONEG();
}
void VR_Skewer_Fling ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Skewer_Fling (I(OFS_PARM0));
}
void VR_Skewer_Think ()
{
	float *const qg = qcvm->globals;
	qc::VR_Skewer_Think ();
	QCPP_DONEG();
}
void VR_Skewer_FreeSlot ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Skewer_FreeSlot (I(OFS_PARM0), F(OFS_PARM1));
}
void VR_Skewer_Thrust ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Skewer_Thrust (I(OFS_PARM0), F(OFS_PARM1));
}
void VR_Skewer_Through ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Skewer_Through (I(OFS_PARM0), I(OFS_PARM1));
}
void VR_Skewer_Can ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Skewer_Can (I(OFS_PARM0), F(OFS_PARM1), I(OFS_PARM2));
}
void VR_Skewer_GoesBy ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Skewer_GoesBy (F(OFS_PARM0), I(OFS_PARM1));
}
void VR_Skewer_SweepPasses ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Skewer_SweepPasses (F(OFS_PARM0), I(OFS_PARM1), I(OFS_PARM2));
}
void VR_Skewer_AirTarget ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Skewer_AirTarget (F(OFS_PARM0), I(OFS_PARM1));
}
void VR_Skewer_Blow ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Skewer_Blow (F(OFS_PARM0), I(OFS_PARM1), I(OFS_PARM2), QV(OFS_PARM3), QV(OFS_PARM4), F(OFS_PARM5), F(OFS_PARM6));
}
void VR_Skewer_SwingHit ()
{
	float *const qg = qcvm->globals;
	qc::VR_Skewer_SwingHit (F(OFS_PARM0), I(OFS_PARM1));
	QCPP_DONEG();
}
void VR_Skewer_CutOn ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Skewer_CutOn (I(OFS_PARM0), I(OFS_PARM1), I(OFS_PARM2), F(OFS_PARM3), QV(OFS_PARM4));
}
void VR_Skewer_AllOff ()
{
	float *const qg = qcvm->globals;
	qc::VR_Skewer_AllOff (I(OFS_PARM0));
	QCPP_DONEG();
}
} // namespace qct
