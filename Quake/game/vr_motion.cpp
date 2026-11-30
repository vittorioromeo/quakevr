// vr_motion.cpp -- the game code of QuakeC's vr_motion.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/vr.h"
#include "decls/combat.h"
#include "decls/vr_melee.h"
#include "decls/vr_util.h"
#include "decls/weapons.h"
#include "gview/vr_motion.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace g
{
constexpr int mh_cp = 6534;
} // namespace g
namespace fld
{
} // namespace fld
namespace qb
{
constexpr int motionevent = 4691;
constexpr int animevent = 4694;
constexpr int motionpoint = 4692;
constexpr int motionvalue = 4693;
constexpr int meleerun = 284;
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_Motion_Event = 4695;
constexpr int VR_Anim_Event = 4696;
constexpr int VR_Motion_HandSub = 4697;
constexpr int VR_Motion_Hit = 4698;
constexpr int VR_Motion_Sample = 4699;
constexpr int VR_Motion_Equip = 4700;
} // namespace fnum
using game::FnFrame;
using game::Ent;
} // namespace

namespace qc
{

// vr_motion.qc:32
void VR_Motion_Event (int xKind, int xSub, float xHand, float xValue, glm::vec3 xAt, int xTarg, int xDetail)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Motion_Event, 8);
	// motionevent(xKind, xSub, xHand, xValue, xAt, xTarg, xDetail);
	QBUILTIN(qb::motionevent, xKind, xSub, xHand, xValue, xAt, xTarg, xDetail);
	// };
}

// vr_motion.qc:39
void VR_Anim_Event (int xPlayer, int xKind, float xHand, int xDetail)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Anim_Event, 5);
	// animevent(xPlayer, xKind, xHand, xDetail);
	QBUILTIN(qb::animevent, xPlayer, xKind, xHand, xDetail);
	// };
}

// vr_motion.qc:45
int VR_Motion_HandSub (float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Motion_HandSub, 2);
	// if(xHand == cVR_MainHand) return "main";
	if (xHand == G->TRUE_)
	{
		return QSTR(53500, "main");
	}
	// if(xHand == cVR_OffHand) return "off";
	if (xHand == G->cVR_OffHand)
	{
		return QSTR(53501, "off");
	}
	// return "both";
	return QSTR(60186, "both");
}

// vr_motion.qc:54
void VR_Motion_Hit (int xTarg, int xAttacker, float xDamage, float xIsVRMelee)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Motion_Hit, 6);
	float hand, ternary_77505, decap;
	int ternary, sub, point, oldSelf, b, oldSelf2, ternary_77515;
	glm::vec3 at;
	// if(!(xAttacker.flags & FL_CLIENT) || xTarg == xAttacker)
	if ((!(float)((int)E(xAttacker)->flags & (int)G->FL_CLIENT_)) || (xTarg == xAttacker))
	{
		// return;
		return;
	}
	// if(hit_kind == QVR_HITKIND_BASH)
	if (G->hit_kind == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		// VR_Motion_Event(vr_bash_counter ? "parrybash" : "bash", VR_Motion_HandSub(hit_hand), hit_hand, xDamage,
		if (G->vr_bash_counter != 0.0f)
		{
			ternary = QSTR(54569, "parrybash");
		}
		else
		{
			ternary = QSTR(54549, "bash");
		}
		I(OFS_RETURN) = qc::VR_Motion_HandSub(G->hit_hand);
		// hit_pos, xTarg, "");
		qc::VR_Motion_Event(ternary, QI(F(OFS_RETURN)), G->hit_hand, xDamage, G->hit_pos, xTarg, QSTR(53425, ""));
		// return;
		return;
	}
	// if(hit_kind == QVR_HITKIND_SHOVE)
	if (G->hit_kind == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
	{
		// VR_Motion_Event("shove", VR_Motion_HandSub(hit_hand), hit_hand, xDamage, hit_pos, xTarg, "");
		I(OFS_RETURN) = qc::VR_Motion_HandSub(G->hit_hand);
		qc::VR_Motion_Event(QSTR(54550, "shove"), QI(F(OFS_RETURN)), G->hit_hand, xDamage, G->hit_pos, xTarg, QSTR(53425, ""));
		// return;
		return;
	}
	// if(hit_kind == QVR_HITKIND_HEADBUTT)
	if (G->hit_kind == G->VR_ATT_DAGGER_)
	{
		// VR_Motion_Event("headbutt", "", -1, xDamage, hit_pos, xTarg, "");
		qc::VR_Motion_Event(QSTR(61299, "headbutt"), QSTR(53425, ""), -1.0f, xDamage, G->hit_pos, xTarg, QSTR(53425, ""));
		// return;
		return;
	}
	// if(hit_kind != QVR_HITKIND_MELEE && !xIsVRMelee)
	if ((G->hit_kind != G->TRUE_) && (!xIsVRMelee))
	{
		// return;
		return;
	}
	// float hand = hit_kind == QVR_HITKIND_MELEE ? hit_hand : -1;
	if (G->hit_kind == G->TRUE_)
	{
		ternary_77505 = G->hit_hand;
	}
	else
	{
		ternary_77505 = -1.0f;
	}
	hand = ternary_77505;
	// string sub = "";
	sub = QSTR(53425, "");
	// string point = "";
	point = QSTR(53425, "");
	// vector at = hit_pos;
	at = G->hit_pos;
	// if(hand >= 0 && xAttacker.ishuman)
	if ((hand >= 0.0f) && E(xAttacker)->ishuman)
	{
		// entity oldSelf = self;
		oldSelf = G->self.ofs ();
		// self = xAttacker;
		G->self = Ent (xAttacker);
		// entity b = VR_Blow(hand);
		b = qc::VR_Blow(hand);
		// self = oldSelf;
		G->self = Ent (oldSelf);
		// sub = VR_Melee_Category(b.mh_kind, b.mh_thing);
		sub = qc::VR_Melee_Category(E(b)->mh_kind, E(b)->mh_thing);
		// point = b.mh_part;
		point = E(b)->mh_part.id ();
		// if(at == '0 0 0')
		if (qveq(at, glm::vec3(0.0f, 0.0f, 0.0f)))
		{
			// at = b.mh_c_pos;
			at = E(b)->mh_c_pos;
		}
		// VR_Motion_Event("melee", sub, hand, xDamage, at, xTarg, point);
	}
	qc::VR_Motion_Event(QSTR(55239, "melee"), sub, hand, xDamage, at, xTarg, point);
	// if(hand >= 0 && xAttacker.ishuman)
	if ((hand >= 0.0f) && E(xAttacker)->ishuman)
	{
		// entity oldSelf2 = self;
		oldSelf2 = G->self.ofs ();
		// self = xAttacker;
		G->self = Ent (xAttacker);
		// float decap = VR_Decap_Judge(xTarg, hand);
		decap = qc::VR_Decap_Judge(xTarg, hand);
		// self = oldSelf2;
		G->self = Ent (oldSelf2);
		// if(decap >= 0)
		if (decap >= 0.0f)
		{
			// VR_Motion_Event("decap", decap ? "yes" : "no", hand, 0, at, xTarg, vr_decap_judge_why);
			if (decap != 0.0f)
			{
				ternary_77515 = QSTR(58128, "yes");
			}
			else
			{
				ternary_77515 = QSTR(58129, "no");
			}
			qc::VR_Motion_Event(QSTR(61300, "decap"), ternary_77515, hand, 0.0f, at, xTarg, G->vr_decap_judge_why.id ());
		}
		// };
	}
}

// vr_motion.qc:125
void VR_Motion_Sample (int xTarget)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Motion_Sample, 1);
	const Ent self = game::self ();
	float hand, t0, t1;
	int pb, ternary, ternary_77503, bm, bo;
	glm::vec3 to, d, oldForward, oldRight, oldUp, parry, guard, v0;
	// for(hand = 0; hand < 2; ++hand)
	hand = 0.0f;
	for (;;)
	{
		frame.loop (2);
		if (!(hand < 2.0f)) break;
		// entity pb = VR_Blow(hand);
		pb = qc::VR_Blow(hand);
		// VR_Melee_LayoutOf(pb);
		qc::VR_Melee_LayoutOf(pb);
		// if(pb.mh_thing == VR_MTHING_SWORD)
		if (E(pb)->mh_thing == G->TRUE_)
		{
			// VR_MOTION_POINT(0)
			if (0.0f < E(pb)->mh_n)
			{
				QBUILTIN(qb::motionpoint, hand, E(pb)->mh_cp_0_, G->vr_mpt_name[0]);
			}
			// VR_MOTION_POINT(1)
			if (1.0f < E(pb)->mh_n)
			{
				QBUILTIN(qb::motionpoint, hand, QCPP_LOADV3(pb, I(g::mh_cp + 3)), G->vr_mpt_name[1]);
			}
			// VR_MOTION_POINT(3)
			if (3.0f < E(pb)->mh_n)
			{
				QBUILTIN(qb::motionpoint, hand, QCPP_LOADV3(pb, I(g::mh_cp + 9)), G->vr_mpt_name[3]);
			}
			// VR_MOTION_POINT(5)
			if (5.0f < E(pb)->mh_n)
			{
				QBUILTIN(qb::motionpoint, hand, QCPP_LOADV3(pb, I(g::mh_cp + 15)), G->vr_mpt_name[5]);
			}
			// VR_MOTION_POINT(6)
			if (6.0f < E(pb)->mh_n)
			{
				QBUILTIN(qb::motionpoint, hand, QCPP_LOADV3(pb, I(g::mh_cp + 18)), G->vr_mpt_name[6]);
			}
			// VR_MOTION_POINT(8)
			if (8.0f < E(pb)->mh_n)
			{
				QBUILTIN(qb::motionpoint, hand, QCPP_LOADV3(pb, I(g::mh_cp + 24)), G->vr_mpt_name[8]);
			}
			// else if(pb.mh_thing == VR_MTHING_CROWBAR)
		}
		else if (E(pb)->mh_thing == G->AID_PLASMA_)
		{
			// VR_MOTION_POINT(0) // the chisel end, the grip, the bar, the hook
			if (0.0f < E(pb)->mh_n)
			{
				QBUILTIN(qb::motionpoint, hand, E(pb)->mh_cp_0_, G->vr_mpt_name[0]);
			}
			// VR_MOTION_POINT(1)
			if (1.0f < E(pb)->mh_n)
			{
				QBUILTIN(qb::motionpoint, hand, QCPP_LOADV3(pb, I(g::mh_cp + 3)), G->vr_mpt_name[1]);
			}
			// VR_MOTION_POINT(2)
			if (2.0f < E(pb)->mh_n)
			{
				QBUILTIN(qb::motionpoint, hand, QCPP_LOADV3(pb, I(g::mh_cp + 6)), G->vr_mpt_name[2]);
			}
			// VR_MOTION_POINT(4)
			if (4.0f < E(pb)->mh_n)
			{
				QBUILTIN(qb::motionpoint, hand, QCPP_LOADV3(pb, I(g::mh_cp + 12)), G->vr_mpt_name[4]);
			}
			// VR_MOTION_POINT(6)
			if (6.0f < E(pb)->mh_n)
			{
				QBUILTIN(qb::motionpoint, hand, QCPP_LOADV3(pb, I(g::mh_cp + 18)), G->vr_mpt_name[6]);
			}
			// VR_MOTION_POINT(7)
			if (7.0f < E(pb)->mh_n)
			{
				QBUILTIN(qb::motionpoint, hand, QCPP_LOADV3(pb, I(g::mh_cp + 21)), G->vr_mpt_name[7]);
			}
			// else
			// VR_MOTION_POINT(0)
		}
		else
		{
			if (0.0f < E(pb)->mh_n)
			{
				QBUILTIN(qb::motionpoint, hand, E(pb)->mh_cp_0_, G->vr_mpt_name[0]);
			}
			// VR_MOTION_POINT(1)
			if (1.0f < E(pb)->mh_n)
			{
				QBUILTIN(qb::motionpoint, hand, QCPP_LOADV3(pb, I(g::mh_cp + 3)), G->vr_mpt_name[1]);
			}
			// VR_MOTION_POINT(2)
			if (2.0f < E(pb)->mh_n)
			{
				QBUILTIN(qb::motionpoint, hand, QCPP_LOADV3(pb, I(g::mh_cp + 6)), G->vr_mpt_name[2]);
			}
			// VR_MOTION_POINT(3)
			if (3.0f < E(pb)->mh_n)
			{
				QBUILTIN(qb::motionpoint, hand, QCPP_LOADV3(pb, I(g::mh_cp + 9)), G->vr_mpt_name[3]);
			}
			// VR_MOTION_POINT(4)
			if (4.0f < E(pb)->mh_n)
			{
				QBUILTIN(qb::motionpoint, hand, QCPP_LOADV3(pb, I(g::mh_cp + 12)), G->vr_mpt_name[4]);
			}
			// VR_MOTION_POINT(5)
			if (5.0f < E(pb)->mh_n)
			{
				QBUILTIN(qb::motionpoint, hand, QCPP_LOADV3(pb, I(g::mh_cp + 15)), G->vr_mpt_name[5]);
			}
			// if(VR_Parry_WeaponLine(self, hand))
		}
		t0 = qc::VR_Parry_WeaponLine(G->self.ofs (), hand) != 0.0f;
		if (QI(t0))
		{
			// motionvalue(hand == cVR_MainHand ? "m_butt" : "o_butt", vr_parry_butt);
			if (hand == G->TRUE_)
			{
				ternary = QSTR(61301, "m_butt");
			}
			else
			{
				ternary = QSTR(61302, "o_butt");
			}
			QBUILTIN(qb::motionvalue, ternary, G->vr_parry_butt);
			// motionvalue(hand == cVR_MainHand ? "m_end" : "o_end", vr_parry_end);
			if (hand == G->TRUE_)
			{
				ternary_77503 = QSTR(61303, "m_end");
			}
			else
			{
				ternary_77503 = QSTR(61304, "o_end");
			}
			QBUILTIN(qb::motionvalue, ternary_77503, G->vr_parry_end);
		}
		// }
		hand = hand + 1.0f;
	}
	// vector to = VRForwardOf('0 1 0' * self.v_viewangle_y);
	to = qc::VRForwardOf(glm::vec3(0.0f, 1.0f, 0.0f) * self->v_viewangle.y);
	// if(xTarget != world)
	if (xTarget != G->world.ofs ())
	{
		// vector d = xTarget.origin + (xTarget.mins + xTarget.maxs) * 0.5 - self.origin;
		v0 = E(xTarget)->origin + ((E(xTarget)->mins + E(xTarget)->maxs) * 0.5f);
		d = v0 - self->origin;
		// d_z = 0;
		d.z = 0.0f;
		// if(vlen(d) > 0.1)
		t0 = qbi::vlen(d) > 0.100000001f;
		if (QI(t0))
		{
			// to = normalize(d);
			to = qbi::normalize(d);
		}
		// vector oldForward = v_forward;
	}
	oldForward = G->v_forward;
	// vector oldRight = v_right;
	oldRight = G->v_right;
	// vector oldUp = v_up;
	oldUp = G->v_up;
	// vector parry = '0 0 0';
	parry = glm::vec3(0.0f, 0.0f, 0.0f);
	// parry_z = VR_Parry_ArmsCrossed(self, to);
	parry.z = qc::VR_Parry_ArmsCrossed(G->self.ofs (), to);
	// motionvalue("parry", parry);
	QBUILTIN(qb::motionvalue, QSTR(53815, "parry"), parry);
	// entity bm = VR_Blow(cVR_MainHand);
	bm = qc::VR_Blow(G->TRUE_);
	// entity bo = VR_Blow(cVR_OffHand);
	bo = qc::VR_Blow(G->cVR_OffHand);
	// vector guard = '-1 -1 0';
	guard = glm::vec3(-1.0f, -1.0f, 0.0f);
	// if(bm.mh_stance == 1)
	if (E(bm)->mh_stance == 1.0f)
	{
		// guard_x = cVR_MainHand;
		guard.x = G->TRUE_;
		// else if(bo.mh_stance == 1)
	}
	else if (E(bo)->mh_stance == 1.0f)
	{
		// guard_x = cVR_OffHand;
		guard.x = G->cVR_OffHand;
	}
	// if(bm.mh_pushing)
	if (E(bm)->mh_pushing != 0.0f)
	{
		// guard_y = cVR_MainHand;
		guard.y = G->TRUE_;
		// guard_z = bm.mh_push_dist;
		guard.z = E(bm)->mh_push_dist;
		// else if(bo.mh_pushing)
	}
	else if (E(bo)->mh_pushing != 0.0f)
	{
		// guard_y = cVR_OffHand;
		guard.y = G->cVR_OffHand;
		// guard_z = bo.mh_push_dist;
		guard.z = E(bo)->mh_push_dist;
	}
	// motionvalue("guard", guard);
	QBUILTIN(qb::motionvalue, QSTR(61308, "guard"), guard);
	// v_forward = oldForward;
	G->v_forward = oldForward;
	// v_right = oldRight;
	G->v_right = oldRight;
	// v_up = oldUp;
	G->v_up = oldUp;
	// motionvalue("m_blow", [vlen(bm.mh_vfar), vlen(bm.mh_vgrip), meleerun(bm, FALSE)]);
	t0 = qbi::vlen(E(bm)->mh_vfar);
	t1 = qbi::vlen(E(bm)->mh_vgrip);
	QBUILTIN(qb::meleerun, bm, G->cVR_OffHand);
	v0.x = t0;
	v0.y = t1;
	v0.z = F(OFS_RETURN);
	QBUILTIN(qb::motionvalue, QSTR(61309, "m_blow"), v0);
	// motionvalue("o_blow", [vlen(bo.mh_vfar), vlen(bo.mh_vgrip), meleerun(bo, FALSE)]);
	t0 = qbi::vlen(E(bo)->mh_vfar);
	t1 = qbi::vlen(E(bo)->mh_vgrip);
	QBUILTIN(qb::meleerun, bo, G->cVR_OffHand);
	v0.x = t0;
	v0.y = t1;
	v0.z = F(OFS_RETURN);
	QBUILTIN(qb::motionvalue, QSTR(61310, "o_blow"), v0);
	// VR_KdTrig_ChargeSample(); // (the shoulder charge's pose: `charge`, `charge_ok`)
	qc::VR_KdTrig_ChargeSample();
	// };
}

// vr_motion.qc:227
void VR_Motion_Equip (float xHand, float xWid, float xFlags)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Motion_Equip, 4);
	float t0;
	// if(xWid < WID_FIST || xWid > WID_LAST)
	if ((xWid < 0.0f) || (xWid > 31.0f))
	{
		// return;
		return;
	}
	// if(xWid != WID_FIST)
	if (xWid != 0.0f)
	{
		// VR_WeaponUtil_EntAddWeapon(self, xWid);
		qc::VR_WeaponUtil_EntAddWeapon(G->self.ofs (), xWid);
	}
	// VRGiveEntWeapon(self, xHand, xWid, xFlags & QVR_WPNFLAG_USE_SECONDARY_AMMO, WeaponIdToBaseClipSize(xWid));
	t0 = (float)((int)xFlags & (int)G->TRUE_);
	F(OFS_RETURN) = qc::WeaponIdToBaseClipSize(xWid);
	qc::VRGiveEntWeapon(G->self.ofs (), xHand, xWid, t0, F(OFS_RETURN));
	// W_SetCurrentAmmoFor(xHand);
	qc::W_SetCurrentAmmoFor(xHand);
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_Motion_Event ()
{
	float *const qg = qcvm->globals;
	qc::VR_Motion_Event (I(OFS_PARM0), I(OFS_PARM1), F(OFS_PARM2), F(OFS_PARM3), QV(OFS_PARM4), I(OFS_PARM5), I(OFS_PARM6));
	QCPP_DONEG();
}
void VR_Anim_Event ()
{
	float *const qg = qcvm->globals;
	qc::VR_Anim_Event (I(OFS_PARM0), I(OFS_PARM1), F(OFS_PARM2), I(OFS_PARM3));
	QCPP_DONEG();
}
void VR_Motion_HandSub ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::VR_Motion_HandSub (F(OFS_PARM0));
}
void VR_Motion_Hit ()
{
	float *const qg = qcvm->globals;
	qc::VR_Motion_Hit (I(OFS_PARM0), I(OFS_PARM1), F(OFS_PARM2), F(OFS_PARM3));
	QCPP_DONEG();
}
void VR_Motion_Sample ()
{
	float *const qg = qcvm->globals;
	qc::VR_Motion_Sample (I(OFS_PARM0));
	QCPP_DONEG();
}
void VR_Motion_Equip ()
{
	float *const qg = qcvm->globals;
	qc::VR_Motion_Equip (F(OFS_PARM0), F(OFS_PARM1), F(OFS_PARM2));
	QCPP_DONEG();
}
} // namespace qct
