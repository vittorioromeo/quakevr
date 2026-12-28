// vr_motion.cpp -- the game code of QuakeC's vr_motion.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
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
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm bash {54549}; // "bash"
constexpr game::StrImm both {60186}; // "both"
constexpr game::StrImm decap {61300}; // "decap"
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm guard {61308}; // "guard"
constexpr game::StrImm headbutt {61299}; // "headbutt"
constexpr game::StrImm m_blow {61309}; // "m_blow"
constexpr game::StrImm m_butt {61301}; // "m_butt"
constexpr game::StrImm m_end {61303}; // "m_end"
constexpr game::StrImm main {53500}; // "main"
constexpr game::StrImm melee {55239}; // "melee"
constexpr game::StrImm no {58129}; // "no"
constexpr game::StrImm o_blow {61310}; // "o_blow"
constexpr game::StrImm o_butt {61302}; // "o_butt"
constexpr game::StrImm o_end {61304}; // "o_end"
constexpr game::StrImm off {53501}; // "off"
constexpr game::StrImm parry {53815}; // "parry"
constexpr game::StrImm parrybash {54569}; // "parrybash"
constexpr game::StrImm shove {54550}; // "shove"
constexpr game::StrImm yes {58128}; // "yes"
} // namespace qstr
using game::Ent;
using game::FnFrame;
using game::SelfScope;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// vr_motion.qc:32
void VR_Motion_Event (Str xKind, Str xSub, float xHand, float xValue, glm::vec3 xAt, Ent xTarg, Str xDetail)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Motion_Event);
	// motionevent(xKind, xSub, xHand, xValue, xAt, xTarg, xDetail);
	bi::motionevent (xKind, xSub, xHand, xValue, xAt, xTarg, xDetail);
	// };
}

// vr_motion.qc:39
void VR_Anim_Event (Ent xPlayer, Str xKind, float xHand, Str xDetail)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Anim_Event);
	// animevent(xPlayer, xKind, xHand, xDetail);
	bi::animevent (xPlayer, xKind, xHand, xDetail);
	// };
}

// vr_motion.qc:45
Str VR_Motion_HandSub (float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Motion_HandSub);
	// if(xHand == cVR_MainHand) return "main";
	if (xHand == qk::cVR_MainHand)
	{
		return qstr::main;
	}
	// if(xHand == cVR_OffHand) return "off";
	if (xHand == qk::cVR_OffHand)
	{
		return qstr::off;
	}
	if (xHand == qc::VR_HAND_FOOT)
	{
		return Str (PR_SetEngineString ("foot")); // (kickmelee2: the kick's foot)
	}
	// return "both";
	return qstr::both;
}

// vr_motion.qc:54
void VR_Motion_Hit (Ent xTarg, Ent xAttacker, float xDamage, float xIsVRMelee)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Motion_Hit);
	float hand, ternary_77505, decap;
	int ternary, sub, point, b, ternary_77515;
	glm::vec3 at;
	// if(!(xAttacker.flags & FL_CLIENT) || xTarg == xAttacker)
	if ((!(float)((int)E (xAttacker)->flags & (int)qk::FL_CLIENT)) || (xTarg == xAttacker))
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
			ternary = qstr::parrybash.id ();
		}
		else
		{
			ternary = qstr::bash.id ();
		}
		I (OFS_RETURN) = qc::VR_Motion_HandSub (G->hit_hand).id ();
		// hit_pos, xTarg, "");
		qc::VR_Motion_Event (Str (ternary), Str (QI (F (OFS_RETURN))), G->hit_hand, xDamage, G->hit_pos, xTarg, qstr::empty);
		// return;
		return;
	}
	// if(hit_kind == QVR_HITKIND_SHOVE)
	if (G->hit_kind == qk::QVR_HITKIND_SHOVE)
	{
		// VR_Motion_Event("shove", VR_Motion_HandSub(hit_hand), hit_hand, xDamage, hit_pos, xTarg, "");
		I (OFS_RETURN) = qc::VR_Motion_HandSub (G->hit_hand).id ();
		qc::VR_Motion_Event (qstr::shove, Str (QI (F (OFS_RETURN))), G->hit_hand, xDamage, G->hit_pos, xTarg, qstr::empty);
		// return;
		return;
	}
	// if(hit_kind == QVR_HITKIND_HEADBUTT)
	if (G->hit_kind == qk::QVR_HITKIND_HEADBUTT)
	{
		// VR_Motion_Event("headbutt", "", -1, xDamage, hit_pos, xTarg, "");
		qc::VR_Motion_Event (qstr::headbutt, qstr::empty, -1.0f, xDamage, G->hit_pos, xTarg, qstr::empty);
		// return;
		return;
	}
	// if(hit_kind != QVR_HITKIND_MELEE && !xIsVRMelee)
	if ((G->hit_kind != qk::QVR_HITKIND_MELEE) && (!xIsVRMelee))
	{
		// return;
		return;
	}
	// float hand = hit_kind == QVR_HITKIND_MELEE ? hit_hand : -1;
	if (G->hit_kind == qk::QVR_HITKIND_MELEE)
	{
		ternary_77505 = G->hit_hand;
	}
	else
	{
		ternary_77505 = -1.0f;
	}
	hand = ternary_77505;
	// string sub = "";
	sub = qstr::empty.id ();
	// string point = "";
	point = qstr::empty.id ();
	// vector at = hit_pos;
	at = G->hit_pos;
	// if(hand >= 0 && xAttacker.ishuman)
	if ((hand >= 0.0f) && E (xAttacker)->ishuman)
	{
		// entity oldSelf = self;
		// self = xAttacker;
		{
			const SelfScope selfScope (xAttacker);
			// entity b = VR_Blow(hand);
			b = qc::VR_Blow (game::self (), hand).ofs ();
			// self = oldSelf;
		}
		// sub = VR_Melee_Category(b.mh_kind, b.mh_thing);
		sub = qc::VR_Melee_Category (E (b)->mh_kind, E (b)->mh_thing).id ();
		// point = b.mh_part;
		point = E (b)->mh_part.id ();
		// if(at == '0 0 0')
		if (qveq (at, glm::vec3 (0.0f, 0.0f, 0.0f)))
		{
			// at = b.mh_c_pos;
			at = E (b)->mh_c_pos;
		}
		// VR_Motion_Event("melee", sub, hand, xDamage, at, xTarg, point);
	}
	qc::VR_Motion_Event (qstr::melee, Str (sub), hand, xDamage, at, xTarg, Str (point));
	// if(hand >= 0 && xAttacker.ishuman)
	if ((hand >= 0.0f) && E (xAttacker)->ishuman)
	{
		// entity oldSelf2 = self;
		// self = xAttacker;
		{
			const SelfScope selfScope2 (xAttacker);
			// float decap = VR_Decap_Judge(xTarg, hand);
			decap = qc::VR_Decap_Judge (game::self (), xTarg, hand);
			// self = oldSelf2;
		}
		// if(decap >= 0)
		if (decap >= 0.0f)
		{
			// VR_Motion_Event("decap", decap ? "yes" : "no", hand, 0, at, xTarg, vr_decap_judge_why);
			if (decap != 0.0f)
			{
				ternary_77515 = qstr::yes.id ();
			}
			else
			{
				ternary_77515 = qstr::no.id ();
			}
			qc::VR_Motion_Event (qstr::decap, Str (ternary_77515), hand, 0.0f, at, xTarg, G->vr_decap_judge_why);
		}
		// };
	}
}

// vr_motion.qc:125
void VR_Motion_Sample (Ent self, Ent xTarget)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Motion_Sample);
	float hand, t0, t1;
	int pb, ternary, ternary_77503, bm, bo;
	glm::vec3 to, d, oldForward, oldRight, oldUp, parry, guard, v0;
	// for(hand = 0; hand < 2; ++hand)
	hand = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(hand < 2.0f))
			break;
		// entity pb = VR_Blow(hand);
		pb = qc::VR_Blow (self, hand).ofs ();
		// VR_Melee_LayoutOf(pb);
		qc::VR_Melee_LayoutOf (Ent (pb));
		// if(pb.mh_thing == VR_MTHING_SWORD)
		if (E (pb)->mh_thing == qk::VR_MTHING_SWORD)
		{
			// VR_MOTION_POINT(0)
			if (0.0f < E (pb)->mh_n)
			{
				bi::motionpoint (hand, E (pb)->mh_cp_0_, Str (G->vr_mpt_name[0]));
			}
			// VR_MOTION_POINT(1)
			if (1.0f < E (pb)->mh_n)
			{
				bi::motionpoint (hand, QCPP_LOADV3 (pb, I (g::mh_cp + 3)), Str (G->vr_mpt_name[1]));
			}
			// VR_MOTION_POINT(3)
			if (3.0f < E (pb)->mh_n)
			{
				bi::motionpoint (hand, QCPP_LOADV3 (pb, I (g::mh_cp + 9)), Str (G->vr_mpt_name[3]));
			}
			// VR_MOTION_POINT(5)
			if (5.0f < E (pb)->mh_n)
			{
				bi::motionpoint (hand, QCPP_LOADV3 (pb, I (g::mh_cp + 15)), Str (G->vr_mpt_name[5]));
			}
			// VR_MOTION_POINT(6)
			if (6.0f < E (pb)->mh_n)
			{
				bi::motionpoint (hand, QCPP_LOADV3 (pb, I (g::mh_cp + 18)), Str (G->vr_mpt_name[6]));
			}
			// VR_MOTION_POINT(8)
			if (8.0f < E (pb)->mh_n)
			{
				bi::motionpoint (hand, QCPP_LOADV3 (pb, I (g::mh_cp + 24)), Str (G->vr_mpt_name[8]));
			}
			// else if(pb.mh_thing == VR_MTHING_CROWBAR)
		}
		else if (E (pb)->mh_thing == qk::VR_MTHING_CROWBAR)
		{
			// VR_MOTION_POINT(0) // the chisel end, the grip, the bar, the hook
			if (0.0f < E (pb)->mh_n)
			{
				bi::motionpoint (hand, E (pb)->mh_cp_0_, Str (G->vr_mpt_name[0]));
			}
			// VR_MOTION_POINT(1)
			if (1.0f < E (pb)->mh_n)
			{
				bi::motionpoint (hand, QCPP_LOADV3 (pb, I (g::mh_cp + 3)), Str (G->vr_mpt_name[1]));
			}
			// VR_MOTION_POINT(2)
			if (2.0f < E (pb)->mh_n)
			{
				bi::motionpoint (hand, QCPP_LOADV3 (pb, I (g::mh_cp + 6)), Str (G->vr_mpt_name[2]));
			}
			// VR_MOTION_POINT(4)
			if (4.0f < E (pb)->mh_n)
			{
				bi::motionpoint (hand, QCPP_LOADV3 (pb, I (g::mh_cp + 12)), Str (G->vr_mpt_name[4]));
			}
			// VR_MOTION_POINT(6)
			if (6.0f < E (pb)->mh_n)
			{
				bi::motionpoint (hand, QCPP_LOADV3 (pb, I (g::mh_cp + 18)), Str (G->vr_mpt_name[6]));
			}
			// VR_MOTION_POINT(7)
			if (7.0f < E (pb)->mh_n)
			{
				bi::motionpoint (hand, QCPP_LOADV3 (pb, I (g::mh_cp + 21)), Str (G->vr_mpt_name[7]));
			}
			// else
			// VR_MOTION_POINT(0)
		}
		else
		{
			if (0.0f < E (pb)->mh_n)
			{
				bi::motionpoint (hand, E (pb)->mh_cp_0_, Str (G->vr_mpt_name[0]));
			}
			// VR_MOTION_POINT(1)
			if (1.0f < E (pb)->mh_n)
			{
				bi::motionpoint (hand, QCPP_LOADV3 (pb, I (g::mh_cp + 3)), Str (G->vr_mpt_name[1]));
			}
			// VR_MOTION_POINT(2)
			if (2.0f < E (pb)->mh_n)
			{
				bi::motionpoint (hand, QCPP_LOADV3 (pb, I (g::mh_cp + 6)), Str (G->vr_mpt_name[2]));
			}
			// VR_MOTION_POINT(3)
			if (3.0f < E (pb)->mh_n)
			{
				bi::motionpoint (hand, QCPP_LOADV3 (pb, I (g::mh_cp + 9)), Str (G->vr_mpt_name[3]));
			}
			// VR_MOTION_POINT(4)
			if (4.0f < E (pb)->mh_n)
			{
				bi::motionpoint (hand, QCPP_LOADV3 (pb, I (g::mh_cp + 12)), Str (G->vr_mpt_name[4]));
			}
			// VR_MOTION_POINT(5)
			if (5.0f < E (pb)->mh_n)
			{
				bi::motionpoint (hand, QCPP_LOADV3 (pb, I (g::mh_cp + 15)), Str (G->vr_mpt_name[5]));
			}
			// if(VR_Parry_WeaponLine(self, hand))
		}
		t0 = qc::VR_Parry_WeaponLine (self, hand) != 0.0f;
		if (QI (t0))
		{
			// motionvalue(hand == cVR_MainHand ? "m_butt" : "o_butt", vr_parry_butt);
			if (hand == qk::cVR_MainHand)
			{
				ternary = qstr::m_butt.id ();
			}
			else
			{
				ternary = qstr::o_butt.id ();
			}
			bi::motionvalue (Str (ternary), G->vr_parry_butt);
			// motionvalue(hand == cVR_MainHand ? "m_end" : "o_end", vr_parry_end);
			if (hand == qk::cVR_MainHand)
			{
				ternary_77503 = qstr::m_end.id ();
			}
			else
			{
				ternary_77503 = qstr::o_end.id ();
			}
			bi::motionvalue (Str (ternary_77503), G->vr_parry_end);
		}
		// }
		hand = hand + 1.0f;
	}
	// vector to = VRForwardOf('0 1 0' * self.v_viewangle_y);
	to = qc::VRForwardOf (glm::vec3 (0.0f, 1.0f, 0.0f) * self->v_viewangle.y);
	// if(xTarget != world)
	if (xTarget != G->world)
	{
		// vector d = xTarget.origin + (xTarget.mins + xTarget.maxs) * 0.5 - self.origin;
		v0 = E (xTarget)->origin + ((E (xTarget)->mins + E (xTarget)->maxs) * 0.5f);
		d = v0 - self->origin;
		// d_z = 0;
		d.z = 0.0f;
		// if(vlen(d) > 0.1)
		t0 = qbi::vlen (d) > 0.100000001f;
		if (QI (t0))
		{
			// to = normalize(d);
			to = qbi::normalize (d);
		}
		// vector oldForward = v_forward;
	}
	oldForward = G->v_forward;
	// vector oldRight = v_right;
	oldRight = G->v_right;
	// vector oldUp = v_up;
	oldUp = G->v_up;
	// vector parry = '0 0 0';
	parry = glm::vec3 (0.0f, 0.0f, 0.0f);
	// parry_z = VR_Parry_ArmsCrossed(self, to);
	parry.z = qc::VR_Parry_ArmsCrossed (self, to);
	// motionvalue("parry", parry);
	bi::motionvalue (qstr::parry, parry);
	// entity bm = VR_Blow(cVR_MainHand);
	bm = qc::VR_Blow (self, qk::cVR_MainHand).ofs ();
	// entity bo = VR_Blow(cVR_OffHand);
	bo = qc::VR_Blow (self, qk::cVR_OffHand).ofs ();
	// vector guard = '-1 -1 0';
	guard = glm::vec3 (-1.0f, -1.0f, 0.0f);
	// if(bm.mh_stance == 1)
	if (E (bm)->mh_stance == 1.0f)
	{
		// guard_x = cVR_MainHand;
		guard.x = qk::cVR_MainHand;
		// else if(bo.mh_stance == 1)
	}
	else if (E (bo)->mh_stance == 1.0f)
	{
		// guard_x = cVR_OffHand;
		guard.x = qk::cVR_OffHand;
	}
	// if(bm.mh_pushing)
	if (E (bm)->mh_pushing != 0.0f)
	{
		// guard_y = cVR_MainHand;
		guard.y = qk::cVR_MainHand;
		// guard_z = bm.mh_push_dist;
		guard.z = E (bm)->mh_push_dist;
		// else if(bo.mh_pushing)
	}
	else if (E (bo)->mh_pushing != 0.0f)
	{
		// guard_y = cVR_OffHand;
		guard.y = qk::cVR_OffHand;
		// guard_z = bo.mh_push_dist;
		guard.z = E (bo)->mh_push_dist;
	}
	// motionvalue("guard", guard);
	bi::motionvalue (qstr::guard, guard);
	// v_forward = oldForward;
	G->v_forward = oldForward;
	// v_right = oldRight;
	G->v_right = oldRight;
	// v_up = oldUp;
	G->v_up = oldUp;
	// motionvalue("m_blow", [vlen(bm.mh_vfar), vlen(bm.mh_vgrip), meleerun(bm, FALSE)]);
	t0 = qbi::vlen (E (bm)->mh_vfar);
	t1 = qbi::vlen (E (bm)->mh_vgrip);
	bi::meleerun (Ent (bm), 0.0f);
	v0.x = t0;
	v0.y = t1;
	v0.z = F (OFS_RETURN);
	bi::motionvalue (qstr::m_blow, v0);
	// motionvalue("o_blow", [vlen(bo.mh_vfar), vlen(bo.mh_vgrip), meleerun(bo, FALSE)]);
	t0 = qbi::vlen (E (bo)->mh_vfar);
	t1 = qbi::vlen (E (bo)->mh_vgrip);
	bi::meleerun (Ent (bo), 0.0f);
	v0.x = t0;
	v0.y = t1;
	v0.z = F (OFS_RETURN);
	bi::motionvalue (qstr::o_blow, v0);
	// VR_KdTrig_ChargeSample(); // (the shoulder charge's pose: `charge`, `charge_ok`)
	qc::VR_KdTrig_ChargeSample (self);
	// };
}

// vr_motion.qc:227
void VR_Motion_Equip (Ent self, float xHand, float xWid, float xFlags)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Motion_Equip);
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
		qc::VR_WeaponUtil_EntAddWeapon (self, xWid);
	}
	// VRGiveEntWeapon(self, xHand, xWid, xFlags & QVR_WPNFLAG_USE_SECONDARY_AMMO, WeaponIdToBaseClipSize(xWid));
	t0 = (float)((int)xFlags & (int)qk::QVR_WPNFLAG_USE_SECONDARY_AMMO);
	F (OFS_RETURN) = qc::WeaponIdToBaseClipSize (xWid);
	qc::VRGiveEntWeapon (self, xHand, xWid, t0, F (OFS_RETURN));
	// W_SetCurrentAmmoFor(xHand);
	qc::W_SetCurrentAmmoFor (self, xHand);
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_Motion_Event ()
{
	float* const qg = qcvm->globals;
	qc::VR_Motion_Event (Str (I (OFS_PARM0)),
	                     Str (I (OFS_PARM1)),
	                     F (OFS_PARM2),
	                     F (OFS_PARM3),
	                     QV (OFS_PARM4),
	                     Ent (I (OFS_PARM5)),
	                     Str (I (OFS_PARM6)));
	QCPP_DONEG ();
}
void VR_Anim_Event ()
{
	float* const qg = qcvm->globals;
	qc::VR_Anim_Event (Ent (I (OFS_PARM0)), Str (I (OFS_PARM1)), F (OFS_PARM2), Str (I (OFS_PARM3)));
	QCPP_DONEG ();
}
void VR_Motion_HandSub ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_Motion_HandSub (F (OFS_PARM0)).id ();
}
void VR_Motion_Hit ()
{
	float* const qg = qcvm->globals;
	qc::VR_Motion_Hit (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), F (OFS_PARM2), F (OFS_PARM3));
	QCPP_DONEG ();
}
void VR_Motion_Sample ()
{
	float* const qg = qcvm->globals;
	qc::VR_Motion_Sample (game::self (), Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_Motion_Equip ()
{
	float* const qg = qcvm->globals;
	qc::VR_Motion_Equip (game::self (), F (OFS_PARM0), F (OFS_PARM1), F (OFS_PARM2));
	QCPP_DONEG ();
}
} // namespace qct
