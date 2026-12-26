// vr_flatgrab.cpp -- the game code of QuakeC's vr_flatgrab.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/vr.h"
#include "decls/base.h"
#include "decls/frikbot.h"
#include "decls/vr_armedgrunt.h"
#include "decls/vr_carry.h"
#include "decls/vr_melee.h"
#include "decls/vr_run.h"
#include "decls/vr_util.h"
#include "decls/vr_wpnholster.h"
#include "gview/vr_flatgrab.h"
#include "game_fields.h"
#include "game_ent.h"
#include "vr_radiuslist.h"
#include "server.h"
#include "console.h"
#include "../vr/vr_edictindex.hpp"
#include "../vr/vr_foegrab.hpp"
#include "../vr/vr_geomoddoors.hpp"
#include "../vr/tunables/vr_tunables_flat.hpp"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int vr_flatgrab_hands = 2204;
constexpr int carry_offset_x = 1097;
constexpr int carry_offset_y = 1098;
constexpr int carry_offset_z = 1099;
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_FlatGrab_HandBit = 3271;
constexpr int VR_FlatGrab_Held = 3272;
constexpr int VR_FlatGrab_DragHeldBy = 3273;
constexpr int VR_FlatGrab_UsesHoldPose = 3274;
constexpr int VR_FlatGrab_Bits = 3275;
constexpr int VR_FlatGrab_SyncStat = 3276;
constexpr int VR_FlatGrab_NoteThrown = 3277;
constexpr int VR_FlatGrab_CanHandGrab = 3278;
constexpr int VR_FlatGrab_IsEligible = 3279;
constexpr int VR_FlatGrab_Reach = 3280;
constexpr int VR_FlatGrab_ReachDist = 3281;
constexpr int VR_FlatGrab_RayEntry = 3282;
constexpr int VR_FlatGrab_TargetPoint = 3283;
constexpr int VR_FlatGrab_FindTarget = 3284;
constexpr int VR_FlatGrab_PlaceClear = 3285;
constexpr int VR_FlatGrab_TakeRagdoll = 3286;
constexpr int VR_FlatGrab_Drags = 3287;
constexpr int VR_FlatGrab_DragHold = 3288;
constexpr int VR_FlatGrab_LetGoDrag = 3289;
constexpr int VR_FlatGrab_TakeDrag = 3290;
constexpr int VR_FlatGrab_TakeCarry = 3291;
constexpr int VR_FlatGrab_TakeHandTouch = 3292;
constexpr int VR_FlatGrab_TryGrab = 3293;
constexpr int VR_FlatGrab_ReleaseHeld = 3294;
constexpr int VR_FlatGrab_ReleaseAll = 3295;
constexpr int VR_FlatGrab_CatchTry = 3296;
constexpr int VR_FlatGrab_CatchOpen = 3297;
constexpr int VR_FlatGrab_Toggle = 3298;
constexpr int VR_FlatGrab_HoldStart = 3299;
constexpr int VR_FlatGrab_HoldEnd = 3300;
constexpr int VR_FlatGrab_Frame = 3301;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm active {57554}; // "active"
constexpr game::StrImm dead {54776}; // "dead"
constexpr game::StrImm drag {57557}; // "drag"
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm flat_grab_drags_s_0f_kg {57558}; // "flat grab: drags %s (%.0f kg) by its surface %s\n"
constexpr game::StrImm flat_grab_equipped_weapon_s_with {57563}; // "flat grab: equipped weapon %s with %s hand\n"
constexpr game::StrImm flat_grab_let_go_of_dragged {57567}; // "flat grab: let go of dragged %s\n"
constexpr game::StrImm flat_grab_no_empty_hand_available {57564}; // "flat grab: no empty hand available\n"
constexpr game::StrImm flat_grab_nothing_grabbable_in_reach {57565}; // "flat grab: nothing grabbable in reach (%.2f m)\n"
constexpr game::StrImm flat_grab_released_ragdoll_s_nl {57568}; // "flat grab: released ragdoll %s\n"
constexpr game::StrImm flat_grab_released_s_nl {57569}; // "flat grab: released %s\n"
constexpr game::StrImm flat_grab_target_s_0f_kg {57566}; // "flat grab: target %s, %.0f kg, %.2f m away (reach %.2f m)\n"
constexpr game::StrImm flat_grab_the_s_hand_loses {57571}; // "flat grab: the %s hand loses its hold on the dragged %s\n"
constexpr game::StrImm flat_grab_took_ragdoll_s_s {57553}; // "flat grab: took ragdoll %s (%s)%s\n"
constexpr game::StrImm flat_grab_took_s_with_both {57561}; // "flat grab: took %s with both hands\n"
constexpr game::StrImm flat_grab_took_s_with_s {57562}; // "flat grab: took %s with %s hand\n"
constexpr game::StrImm h_s_catch_2f_s_after {57570}; // "H's catch, %.2f s after the press, its path %.1f units of..."
constexpr game::StrImm letgo {54260}; // "letgo"
constexpr game::StrImm mass {54238}; // "mass"
constexpr game::StrImm prop {57572}; // "prop"
constexpr game::StrImm thrown_weapon {53762}; // "thrown_weapon"
constexpr game::StrImm two_hands {54276}; // "two_hands"
constexpr game::StrImm with_both_hands {57555}; // " with both hands"
constexpr game::StrImm with_both_hands_2 {57559}; // "with both hands"
constexpr game::StrImm with_s_hand {57556}; // " with %s hand"
constexpr game::StrImm with_s_hand_2 {57560}; // "with %s hand"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// vr_flatgrab.qc:22
float VR_FlatGrab_HandBit (float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlatGrab_HandBit);
	float ternary;
	// return xHand == cVR_OffHand ? 1 : 2;
	if (xHand == G->cVR_OffHand)
	{
		ternary = 1.0f;
		return ternary;
	}
	ternary = 2.0f;
	return ternary;
}

// vr_flatgrab.qc:29
Ent VR_FlatGrab_Held (Ent p, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlatGrab_Held);
	float t1 = F (82469); // (read before written on a path: the VM's slot)
	float ternary;
	int t, ternary_77503;
	bool t0;
	// entity t = VR_Carry_Held(p, xHand);
	t = qc::VR_Carry_Held (p, xHand).ofs ();
	// if(t == world && VR_Hand_Kind(p, xHand) == VR_HOLD_DRAG)
	t0 = t == G->world.ofs ();
	if (t0)
	{
		if (xHand == G->cVR_OffHand)
		{
			ternary = E (p)->vr_hold_kind_off;
		}
		else
		{
			ternary = E (p)->vr_hold_kind_main;
		}
		t1 = ternary == G->IID_EMPATHY_SHIELDS_;
	}
	if (t0 && t1)
	{
		// t = VR_Hand_BusyEnt(p, xHand);
		if (xHand == G->cVR_OffHand)
		{
			ternary_77503 = E (p)->vr_hold_ent_off.ofs ();
		}
		else
		{
			ternary_77503 = E (p)->vr_hold_ent_main.ofs ();
		}
		t = ternary_77503;
	}
	// return t;
	return Ent (t);
}

// vr_flatgrab.qc:40
float VR_FlatGrab_DragHeldBy (Ent e, Ent xPlayer, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlatGrab_DragHeldBy);
	float t0;
	int t1 = I (77503); // (read before written on a path: the VM's slot)
	// return e != world && e.model != string_null && xPlayer.health > 0 && (xPlayer.vr_flatgrab_hands & VR_FlatGrab_HandBit(xHand)) != 0;
	t0 = e != G->world;
	if (QI (t0))
	{
		t1 = QI (QCPP_SNE (E (e)->model, G->string_null));
	}
	t0 = t0 && QF (t1);
	if (QI (t0))
	{
		t1 = QI (E (xPlayer)->health > 0.0f);
	}
	t0 = t0 && QF (t1);
	if (QI (t0))
	{
		t1 = QI (E (xPlayer)->vr_flatgrab_hands);
		t1 = QI ((float)((int)QF (t1) & (int)qc::VR_FlatGrab_HandBit (xHand)));
		t1 = QI (QF (t1) != 0.0f);
	}
	return t0 && QF (t1);
}

// vr_flatgrab.qc:48
float VR_FlatGrab_UsesHoldPose (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlatGrab_UsesHoldPose);
	float t1 = F (82469); // (read before written on a path: the VM's slot)
	float h, ternary_77502, t0, t2;
	int e, ternary;
	// if(!self.vr_flatgrab_hands)
	if (!QI (self->vr_flatgrab_hands))
	{
		// return FALSE;
		return 0.0f;
	}
	// float h = cVR_OffHand;
	h = 0.0f;
	// while(h <= cVR_MainHand)
	for (;;)
	{
		frame.loop ();
		if (!(h <= G->TRUE_))
			break;
		// entity e = (self.vr_flatgrab_hands & VR_FlatGrab_HandBit(h)) ? VR_FlatGrab_Held(self, h) : world;
		t0 = self->vr_flatgrab_hands;
		t0 = (float)((int)t0 & (int)qc::VR_FlatGrab_HandBit (h));
		if (t0 != 0.0f)
		{
			t0 = qc::VR_FlatGrab_Held (self, h).bits ();
			ternary = QI (t0);
		}
		else
		{
			ternary = G->world.ofs ();
		}
		e = ternary;
		// if(e != world && (isragdoll(e) || e.carry_2h || VR_Hand_Kind(self, h) == VR_HOLD_DRAG))
		t0 = e != G->world.ofs ();
		if (QI (t0))
		{
			t1 = bi::isragdoll (Ent (e));
			t2 = E (e)->carry_2h;
			t1 = t1 || t2;
			if (!QI (t1))
			{
				if (h == G->cVR_OffHand)
				{
					ternary_77502 = self->vr_hold_kind_off;
				}
				else
				{
					ternary_77502 = self->vr_hold_kind_main;
				}
				t2 = ternary_77502 == G->IID_EMPATHY_SHIELDS_;
			}
			t1 = t1 || t2;
		}
		if (t0 && t1)
		{
			// return TRUE;
			return G->TRUE_;
		}
		// h = h + 1;
		h = h + 1.0f;
	}
	// }
	// return FALSE;
	return 0.0f;
}

// vr_flatgrab.qc:68
float VR_FlatGrab_Bits (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlatGrab_Bits);
	float bits, t0;
	// float bits = (self.vr_flatgrab_hands & 3) * 256;
	bits = (float)((int)self->vr_flatgrab_hands & (int)3.0f) * 256.0f;
	// if(VR_FlatGrab_UsesHoldPose())
	t0 = qc::VR_FlatGrab_UsesHoldPose (self) != 0.0f;
	if (QI (t0))
	{
		// bits = bits + 1024;
		bits = bits + 1024.0f;
	}
	// return bits;
	return bits;
}

// vr_flatgrab.qc:79
void VR_FlatGrab_SyncStat (Ent self)
{
	const FnFrame frame (fnum::VR_FlatGrab_SyncStat);
	float t0;
	// self.vr_flatgren = VR_FlatGrenade_SlotBits() + VR_FlatThrow_Bits() + VR_FlatGrab_Bits();
	t0 = qc::VR_FlatGrenade_SlotBits (self);
	t0 = t0 + qc::VR_FlatThrow_Bits (self);
	t0 = t0 + qc::VR_FlatGrab_Bits (self);
	self.set (&qfields::vr_flatgren, t0);
	// };
}

// vr_flatgrab.qc:85
void VR_FlatGrab_NoteThrown (Ent self, Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlatGrab_NoteThrown);
	// self.vr_flatgrab_ignore = e;
	self.set (&qfields::vr_flatgrab_ignore, e);
	// self.vr_flatgrab_ignore_until = time + 0.45;
	self.set (&qfields::vr_flatgrab_ignore_until, G->time + 0.449999988f);
	// if(self.vr_flatgrab_holdmode)
	if (self->vr_flatgrab_holdmode != 0.0f)
	{
		// self.vr_flatgrab_hold_done = TRUE;
		self.set (&qfields::vr_flatgrab_hold_done, G->TRUE_);
	}
	// };
}

// vr_flatgrab.qc:96
float VR_FlatGrab_CanHandGrab (Ent self, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlatGrab_CanHandGrab);
	float t0;
	// if(VR_FlatReload_Busy(self, xHand))
	t0 = qc::VR_FlatReload_Busy (self, xHand) != 0.0f;
	if (QI (t0))
	{
		// return FALSE;
		return 0.0f;
	}
	// if(VR_FlatGrenade_HandBusy(xHand)) // (either hand's quick grenade: flatmenu4)
	t0 = qc::VR_FlatGrenade_HandBusy (self, xHand) != 0.0f;
	if (QI (t0))
	{
		// return FALSE;
		return 0.0f;
	}
	// if(self.vr_flatthrow_phase == VR_FLATTHROW_WIND && self.vr_flatthrow_hand == xHand)
	if (self->vr_flatthrow_phase == G->TRUE_ && self->vr_flatthrow_hand == xHand)
	{
		// return FALSE;
		return 0.0f;
	}
	// (flatgrab: nor one a thing is flying to, or that reaches for one)
	if (qc::VR_Forcegrab_IsPulling (self, xHand) != 0.0f || qc::VR_FlatGrab_ReachedFor (self, xHand) != G->world)
	{
		return 0.0f;
	}
	// return VR_Hand_Free(self, xHand, VR_HANDFREE_GUNGRIP);
	return qc::VR_Hand_Free (self, xHand, G->FL_CLIENT_);
}

// vr_flatgrab.qc:114
float VR_FlatGrab_IsEligible (Ent self, Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlatGrab_IsEligible);
	// if(e == self.vr_flatgrab_ignore && time < self.vr_flatgrab_ignore_until)
	if (e == self->vr_flatgrab_ignore && G->time < self->vr_flatgrab_ignore_until)
	{
		// return FALSE;
		return 0.0f;
	}
	// return VR_Grab_CanTake(self, e, VR_GRAB_FLAT); (sysitems2: one set of grab rules, vr_wpnforcegrab.cpp)
	return qc::VR_Grab_CanTake (self, e, VR_GRAB_FLAT);
}

// vr_flatgrab.qc:165
float VR_FlatGrab_Reach ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlatGrab_Reach);
	float t0;
	// return clamp(cvar_hget(cvarh_vr_flat_grab_reach), 0.3, 4) * VRMetersToUnits();
	t0 = qc::clamp (qbi::cvar_hget (G->cvarh_vr_flat_grab_reach), 0.300000012f, 4.0f);
	t0 = t0 * qc::VRMetersToUnits ();
	return t0;
}

// vr_flatgrab.qc:172
float VR_FlatGrab_ReachDist (Ent self, glm::vec3 eye, glm::vec3 pt)
{
	const FnFrame frame (fnum::VR_FlatGrab_ReachDist);
	glm::vec3 d;
	// if(pt_z < self.absmin_z - 8)
	if (pt.z < (self->absmin.z - 8.0f))
	{
		// return -1;
		return -1.0f;
	}
	// vector d = pt - eye;
	d = pt - eye;
	// d_z = max(0, d_z);
	d.z = qbi::max_ (0.0f, d.z);
	// return vlen(d);
	return qbi::vlen (d);
}

// vr_flatgrab.qc:184
glm::vec3 VR_FlatGrab_RayEntry (Ent e, glm::vec3 eye, glm::vec3 aim)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlatGrab_RayEntry);
	float t0, t1, axis, hits, o, ternary, ternary_77512, d, ternary_77514, ternary_77515, lo, ternary_77517,
	    ternary_77518, hi, ternary_77520, ternary_77521, ta, tb, t6;
	glm::vec3 centre, rayPt, pt, v0;
	// float t0 = 0;
	t0 = 0.0f;
	// float t1 = 100000;
	t1 = 100000.0f;
	// float axis = 0;
	axis = 0.0f;
	// float hits = TRUE;
	hits = G->TRUE_;
	// while((axis < 3) && hits)
	for (;;)
	{
		frame.loop ();
		if (!((axis < 3.0f) && hits))
			break;
		// float o = (axis == 0) ? eye_x : ((axis == 1) ? eye_y : eye_z);
		if (axis == 0.0f)
		{
			ternary = eye.x;
		}
		else
		{
			if (axis == 1.0f)
			{
				ternary_77512 = eye.y;
			}
			else
			{
				ternary_77512 = eye.z;
			}
			ternary = ternary_77512;
		}
		o = ternary;
		// float d = (axis == 0) ? aim_x : ((axis == 1) ? aim_y : aim_z);
		if (axis == 0.0f)
		{
			ternary_77514 = aim.x;
		}
		else
		{
			if (axis == 1.0f)
			{
				ternary_77515 = aim.y;
			}
			else
			{
				ternary_77515 = aim.z;
			}
			ternary_77514 = ternary_77515;
		}
		d = ternary_77514;
		// float lo = (axis == 0) ? e.absmin_x : ((axis == 1) ? e.absmin_y : e.absmin_z);
		if (axis == 0.0f)
		{
			ternary_77517 = E (e)->absmin.x;
		}
		else
		{
			if (axis == 1.0f)
			{
				ternary_77518 = E (e)->absmin.y;
			}
			else
			{
				ternary_77518 = E (e)->absmin.z;
			}
			ternary_77517 = ternary_77518;
		}
		lo = ternary_77517;
		// float hi = (axis == 0) ? e.absmax_x : ((axis == 1) ? e.absmax_y : e.absmax_z);
		if (axis == 0.0f)
		{
			ternary_77520 = E (e)->absmax.x;
		}
		else
		{
			if (axis == 1.0f)
			{
				ternary_77521 = E (e)->absmax.y;
			}
			else
			{
				ternary_77521 = E (e)->absmax.z;
			}
			ternary_77520 = ternary_77521;
		}
		hi = ternary_77520;
		// if(fabs(d) < 0.0001)
		t6 = qbi::fabs (d) < 9.99999975e-05f;
		if (QI (t6))
		{
			// hits = ((o >= lo) && (o <= hi));
			hits = (o >= lo) && (o <= hi);
			// else
			// float ta = (lo - o) / d;
		}
		else
		{
			ta = (lo - o) / d;
			// float tb = (hi - o) / d;
			tb = (hi - o) / d;
			// t0 = max(t0, min(ta, tb));
			t0 = qbi::max_ (t0, qbi::min_ (ta, tb));
			// t1 = min(t1, max(ta, tb));
			t1 = qbi::min_ (t1, qbi::max_ (ta, tb));
			// hits = t0 <= t1;
			hits = t0 <= t1;
			// axis = axis + 1;
		}
		axis = axis + 1.0f;
	}
	// }
	// if(hits)
	if (hits != 0.0f)
	{
		// return eye + aim * t0;
		return eye + (aim * t0);
	}
	// vector centre = VR_Forcegrab_Centre(e);
	centre = qc::VR_Forcegrab_Centre (e);
	// vector rayPt = eye + aim * max(0, (centre - eye) * aim);
	v0 = aim * qbi::max_ (0.0f, qdot (centre - eye, aim));
	rayPt = eye + v0;
	// pt_x = clamp(rayPt_x, e.absmin_x, e.absmax_x);
	pt.x = qc::clamp (rayPt.x, E (e)->absmin.x, E (e)->absmax.x);
	// pt_y = clamp(rayPt_y, e.absmin_y, e.absmax_y);
	pt.y = qc::clamp (rayPt.y, E (e)->absmin.y, E (e)->absmax.y);
	// pt_z = clamp(rayPt_z, e.absmin_z, e.absmax_z);
	pt.z = qc::clamp (rayPt.z, E (e)->absmin.z, E (e)->absmax.z);
	// return pt;
	return pt;
}

// vr_flatgrab.qc:225
glm::vec3 VR_FlatGrab_TargetPoint (Ent e, glm::vec3 eye, glm::vec3 aim)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlatGrab_TargetPoint);
	float t0, t1;
	// if(e.absmax_x > e.absmin_x || e.absmax_y > e.absmin_y || e.absmax_z > e.absmin_z)
	t1 = E (e)->absmin.x;
	t0 = E (e)->absmax.x > t1;
	if (!QI (t0))
	{
		t1 = E (e)->absmax.y > E (e)->absmin.y;
	}
	if ((t0 || t1) || E (e)->absmax.z > E (e)->absmin.z)
	{
		// return VR_FlatGrab_RayEntry(e, eye, aim); // (its near side where the crosshair meets it: what the hand reaches)
		return qc::VR_FlatGrab_RayEntry (e, eye, aim);
	}
	// return VR_Forcegrab_Centre(e);
	return qc::VR_Forcegrab_Centre (e);
}

// vr_flatgrab.qc:235
Ent VR_FlatGrab_FindTarget (Ent self, glm::vec3 eye, glm::vec3 aim)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlatGrab_FindTarget);
	float reach, cone, minCos, closeCos, bestScore, dist, reachDist, dot, needCos, ternary, score, t0;
	int best, e;
	glm::vec3 bestPt, pt, d, mid;
	// float reach = VR_FlatGrab_Reach();
	reach = qc::VR_FlatGrab_Reach ();
	// float cone = clamp(cvar_hget(cvarh_vr_flat_grab_cone), 1, 80);
	cone = qc::clamp (qbi::cvar_hget (G->cvarh_vr_flat_grab_cone), 1.0f, 80.0f);
	// float minCos = cos(cone * 0.0174533);
	minCos = qbi::cos (cone * 0.0174532998f);
	// float closeCos = cos(min(80, cone * 1.6) * 0.0174533);
	closeCos = qbi::cos (qbi::min_ (80.0f, cone * 1.60000002f) * 0.0174532998f);
	// entity best = world;
	best = G->world.ofs ();
	// float bestScore = -10;
	bestScore = -10.0f;
	// vector bestPt = '0 0 0';
	bestPt = glm::vec3 (0.0f, 0.0f, 0.0f);
	// for(entity e = findradius(eye, reach + 96); e; e = e.chain)
	RadiusList inRange (eye, reach + 96.0f);
	e = inRange.next ();
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		// if(!VR_FlatGrab_IsEligible(e))
		t0 = qc::VR_FlatGrab_IsEligible (self, Ent (e));
		if (!QI (t0))
		{
			// continue;
			// vector pt = VR_FlatGrab_TargetPoint(e, eye, aim);
		}
		else
		{
			pt = qc::VR_FlatGrab_TargetPoint (Ent (e), eye, aim);
			// vector d = pt - eye;
			d = pt - eye;
			// float dist = vlen(d);
			dist = qbi::vlen (d);
			// float reachDist = VR_FlatGrab_ReachDist(eye, pt);
			reachDist = qc::VR_FlatGrab_ReachDist (self, eye, pt);
			// if(reachDist < 0 || reachDist > reach || dist < 0.01)
			t0 = (reachDist < 0.0f) || (reachDist > reach);
			if (t0 || (dist < 0.00999999978f))
			{
				// continue;
				// float dot = (d * aim) / dist;
			}
			else
			{
				dot = qdot (d, aim) / dist;
				// float needCos = dist < 40 ? closeCos : minCos;
				if (dist < 40.0f)
				{
					ternary = closeCos;
				}
				else
				{
					ternary = minCos;
				}
				needCos = ternary;
				// if(dot < needCos)
				if (dot < needCos)
				{
					// continue;
					// traceline(eye, pt, TRUE, self);
				}
				else
				{
					bi::traceline (eye, pt, G->TRUE_, self);
					// if(trace_fraction < 0.95 && trace_ent != e)
					if ((G->trace_fraction < 0.949999988f) && (G->trace_ent.ofs () != e))
					{
						// vector mid = VR_Forcegrab_Centre(e);
						mid = qc::VR_Forcegrab_Centre (Ent (e));
						// traceline(eye, mid, TRUE, self);
						bi::traceline (eye, mid, G->TRUE_, self);
						// if(trace_fraction < 0.95 && trace_ent != e)
						if ((G->trace_fraction < 0.949999988f) && (G->trace_ent.ofs () != e))
						{
							// continue;
							goto s221370;
						}
						// pt = mid;
						pt = mid;
					}
					// float score = dot - (dist / (reach * 4));
					score = dot - (dist / (reach * 4.0f));
					// if(score > bestScore)
					if (score > bestScore)
					{
						// bestScore = score;
						bestScore = score;
						// best = e;
						best = e;
						// bestPt = pt;
						bestPt = pt;
					}
					// }
				}
			}
		}
	s221370:
		e = inRange.next ();
	}
	// vr_flatgrab_hitpt = bestPt;
	G->vr_flatgrab_hitpt = bestPt;
	// return best;
	return Ent (best);
}

// vr_flatgrab.qc:292
glm::vec3 VR_FlatGrab_PlaceClear (Ent self, Ent e, glm::vec3 eye, glm::vec3 from, glm::vec3 aim, float dist)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlatGrab_PlaceClear);
	glm::vec3 target;
	// vector target = from + aim * dist;
	target = from + (aim * dist);
	// if(e.maxs != e.mins)
	if (qvne (E (e)->maxs, E (e)->mins))
	{
		// tracebox(eye, e.mins, e.maxs, target, TRUE, self);
		bi::tracebox (eye, E (e)->mins, E (e)->maxs, target, G->TRUE_, self);
		// if(!trace_startsolid && !trace_allsolid)
		if ((!G->trace_startsolid) && (!G->trace_allsolid))
		{
			// return trace_endpos;
			return G->trace_endpos;
		}
		// traceline(eye, target, TRUE, self);
	}
	bi::traceline (eye, target, G->TRUE_, self);
	// return trace_endpos;
	return G->trace_endpos;
}

// Whether the main hand is right of the other one as the player sees them (`right`: the view's).
static bool mainOnRight (Ent self, const glm::vec3& right)
{
	QCPP_VM ();
	return qdot (self->handpos - self->offhandpos, right) >= 0.0f;
}

// handgrab: which hand takes a thing at `at` (the author, 2026-12-26: the hands "very often" ended up crossed: it was the
// main one whenever it was free): the one on that side of the view, straight ahead the main one; the free one if only one is.
static float sideHand (Ent self, const glm::vec3& at, float canMain, float canOff)
{
	QCPP_VM ();
	constexpr float straight = 2.0f; // units off the middle of the view
	if (canMain == 0.0f || canOff == 0.0f)
	{
		return canMain != 0.0f ? G->TRUE_ : G->cVR_OffHand;
	}
	bi::makevectors (self->v_angle);
	const glm::vec3 right = G->v_right;
	const float across = qdot (at - qc::VRGetHeadPos (self), right);
	return qbi::fabs (across) < straight || (across > 0.0f) == mainOnRight (self, right) ? G->TRUE_ : G->cVR_OffHand;
}

// vr_flatgrab.qc:309
float VR_FlatGrab_TakeRagdoll (Ent self, Ent e, float canMain, float canOff, float reach, glm::vec3 aim)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlatGrab_TakeRagdoll);
	float h1, part1, takenBoth, h2, part2, t0, t2, t4;
	int ternary_77512, ternary_77513;
	h1 = sideHand (self, G->vr_flatgrab_hitpt, canMain, canOff);
	// if(VR_Carry_Held(self, h1) == e)
	t0 = qc::VR_Carry_Held (self, h1) == e;
	if (QI (t0))
	{
		// h1 = VRGetOtherHand(h1);
		h1 = (G->cVR_OffHand * (h1 != G->cVR_OffHand)) + (h1 == G->cVR_OffHand);
		// if(!VR_FlatGrab_CanHandGrab(h1))
		t2 = qc::VR_FlatGrab_CanHandGrab (self, h1);
		if (!QI (t2))
		{
			// return FALSE;
			return 0.0f;
		}
		// canMain = (h1 == cVR_MainHand);
		canMain = h1 == G->TRUE_;
		// canOff = (h1 == cVR_OffHand);
		canOff = h1 == G->cVR_OffHand;
	}
	// float part1 = ragdollgrabreach(e, self, h1, vr_flatgrab_hitpt, reach + 24, -1, aim);
	part1 = qc::ragdollgrabreach (e, self, h1, G->vr_flatgrab_hitpt, reach + 24.0f, -1.0f, aim);
	// if(part1 <= 0)
	if (part1 <= 0.0f)
	{
		// return FALSE;
		return 0.0f;
	}
	// VR_Hand_Take(self, h1, e);
	qc::VR_Hand_Take (self, h1, e);
	// VR_Haptic_RagdollTouch(h1);
	qc::VR_Haptic_RagdollTouch (h1);
	// self.vr_flatgrab_hands = self.vr_flatgrab_hands | VR_FlatGrab_HandBit(h1);
	t2 = self->vr_flatgrab_hands;
	t2 = (float)((int)t2 | (int)qc::VR_FlatGrab_HandBit (h1));
	self.set (&qfields::vr_flatgrab_hands, t2);
	// float takenBoth = FALSE;
	takenBoth = 0.0f;
	// if(canMain && canOff)
	if (canMain && canOff)
	{
		// float h2 = VRGetOtherHand(h1);
		h2 = (G->cVR_OffHand * (h1 != G->cVR_OffHand)) + (h1 == G->cVR_OffHand);
		// float part2 = ragdollgrabreach(e, self, h2, vr_flatgrab_hitpt, reach + 24, part1 - 1, aim);
		part2 = qc::ragdollgrabreach (e, self, h2, G->vr_flatgrab_hitpt, reach + 24.0f, part1 - 1.0f, aim);
		// if(part2 > 0)
		if (part2 > 0.0f)
		{
			// VR_Hand_Take(self, h2, e);
			qc::VR_Hand_Take (self, h2, e);
			// VR_Haptic_RagdollTouch(h2);
			qc::VR_Haptic_RagdollTouch (h2);
			// self.vr_flatgrab_hands = self.vr_flatgrab_hands | VR_FlatGrab_HandBit(h2);
			t4 = self->vr_flatgrab_hands;
			t4 = (float)((int)t4 | (int)qc::VR_FlatGrab_HandBit (h2));
			self.set (&qfields::vr_flatgrab_hands, t4);
			// takenBoth = TRUE;
			takenBoth = G->TRUE_;
		}
		// vr_flatgrab_count++;
	}
	G->vr_flatgrab_count = G->vr_flatgrab_count + 1.0f;
	// dprint(sprintf("flat grab: took ragdoll %s (%s)%s\n", e.classname, e.health > 0 ? "active" : "dead",
	if (E (e)->health > 0.0f)
	{
		ternary_77512 = qstr::active.id ();
	}
	else
	{
		ternary_77512 = qstr::dead.id ();
		// takenBoth ? " with both hands" : sprintf(" with %s hand", VR_FlatGrenade_HandName(h1))));
	}
	if (takenBoth != 0.0f)
	{
		ternary_77513 = qstr::with_both_hands.id ();
	}
	else
	{
		I (OFS_RETURN) = qc::VR_FlatGrenade_HandName (h1).id ();
		ternary_77513 = bi::sprintf (qstr::with_s_hand, F (OFS_RETURN)).id ();
	}
	bi::dprint (bi::sprintf (qstr::flat_grab_took_ragdoll_s_s, E (e)->classname.bits (), ternary_77512, ternary_77513));
	// return TRUE;
	return G->TRUE_;
}

// vr_flatgrab.qc:355
float VR_FlatGrab_Drags (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlatGrab_Drags);
	if (bi::isragdoll (e) || E (e)->handtouch != G->VR_Carry_Handtouch)
		return 0.0f;

	// A gib, a head, a torn limb: in the hand whatever it weighs, as a force grab's catch (flatgrab).
	if (E (e)->vr_gib != 0.0f)
		return 0.0f;

	// A solid door panel can be broad but thin and light. Keep H on its surface even at low Door Debris Weight.
	if (qvr::geomoddoors::bitSolid (e.ed ()))
		return 1.0f;

	return bi::propvalue (e, qstr::mass) >= qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_flat_grab_drag_mass));
}

// vr_flatgrab.qc:362
float VR_FlatGrab_DragHold (Ent self, Ent e, float xHand, glm::vec3 xTarget)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlatGrab_DragHold);
	float t0, t1, t2, t3;
	// return propdrag(e, self, xHand, xTarget, max(0, cvar_hget(cvarh_vr_flat_grab_drag_force)), max(0, cvar_hget(cvarh_vr_flat_grab_drag_lift)),
	t0 = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_flat_grab_drag_force));
	F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_flat_grab_drag_lift);
	F (OFS_RETURN) = qbi::max_ (0.0f, F (OFS_RETURN));
	// cvar_hget(cvarh_vr_flat_grab_drag_hertz), max(0.1, cvar_hget(cvarh_vr_flat_grab_drag_letgo)) * VRMetersToUnits()) >= 0;
	t1 = F (OFS_RETURN);
	t2 = qbi::cvar_hget (G->cvarh_vr_flat_grab_drag_hertz);
	t3 = qbi::max_ (0.100000001f, qbi::cvar_hget (G->cvarh_vr_flat_grab_drag_letgo));
	t3 = t3 * qc::VRMetersToUnits ();
	t0 = bi::propdrag (e, self, xHand, xTarget, t0, t1, t2, t3) >= 0.0f;
	return t0;
}

// vr_flatgrab.qc:369
void VR_FlatGrab_LetGoDrag (Ent self, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlatGrab_LetGoDrag);
	float t0, t1;
	// propdrag(world, self, xHand, '0 0 0', -1, 0, 0, 0);
	bi::propdrag (G->world, self, xHand, glm::vec3 (0.0f, 0.0f, 0.0f), -1.0f, 0.0f, 0.0f, 0.0f);
	// VR_Hand_Unbusy(self, xHand, VR_HOLD_DRAG, "letgo");
	qc::VR_Hand_Unbusy (self, xHand, G->IID_EMPATHY_SHIELDS_, qstr::letgo);
	// self.vr_flatgrab_hands = self.vr_flatgrab_hands - (self.vr_flatgrab_hands & VR_FlatGrab_HandBit(xHand));
	t0 = self->vr_flatgrab_hands;
	t1 = self->vr_flatgrab_hands;
	t1 = (float)((int)t1 & (int)qc::VR_FlatGrab_HandBit (xHand));
	t0 = t0 - t1;
	self.set (&qfields::vr_flatgrab_hands, t0);
	// };
}

// vr_flatgrab.qc:379
float VR_FlatGrab_TakeDrag (Ent self, Ent e, glm::vec3 eye, glm::vec3 aim, float canMain, float canOff)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlatGrab_TakeDrag);
	float both, half, ternary, took, first, h, can, ternary_77521, side, t0, t1;
	int grab, ternary_77525, t2;
	glm::vec3 entry, right, v4;
	// vector entry = VR_FlatGrab_RayEntry(e, eye, aim);
	entry = qc::VR_FlatGrab_RayEntry (e, eye, aim);
	// makevectors(self.v_angle);
	bi::makevectors (self->v_angle);
	// vector right = v_right;
	right = G->v_right;
	// float both = (canMain && canOff);
	both = canMain && canOff;
	// float half = both ? clamp(0.5 * fabs((VRGetHandPos(cVR_MainHand) - VRGetHandPos(cVR_OffHand)) * right), 3, 12) : 0;
	if (both != 0.0f)
	{
		v4 = (self->handpos * 1.0f) + (self->offhandpos * 0.0f);
		t0 = qc::clamp (0.5f * qbi::fabs (qdot (v4 - ((self->handpos * 0.0f) + (self->offhandpos * 1.0f)), right)), 3.0f, 12.0f);
		ternary = t0;
	}
	else
	{
		ternary = 0.0f;
	}
	half = ternary;
	// float took = 0;
	took = 0.0f;
	// float first = cVR_MainHand;
	first = G->TRUE_;
	// float h = cVR_MainHand;
	h = G->TRUE_;
	// while(h >= cVR_OffHand)
	for (;;)
	{
		frame.loop ();
		if (!(h >= G->cVR_OffHand))
			break;
		// float can = h == cVR_MainHand ? canMain : canOff;
		if (h == G->TRUE_)
		{
			ternary_77521 = canMain;
		}
		else
		{
			ternary_77521 = canOff;
		}
		can = ternary_77521;
		// if(can && VR_Hand_Free(self, h, 0)) // (not on the gun's grip either: a busy kind of its own)
		if (can != 0.0f)
		{
			F (OFS_RETURN) = qc::VR_Hand_Free (self, h, 0.0f);
		}
		if (can && F (OFS_RETURN))
		{
			// (handgrab: the right hand's place is right of the left one's, wherever both are now)
			side = mainOnRight (self, right) == (h == G->TRUE_) ? 1.0f : -1.0f;
			// if(VR_FlatGrab_DragHold(e, h, entry + right * (side * half)))
			t1 = qc::VR_FlatGrab_DragHold (self, e, h, entry + (right * (side * half))) != 0.0f;
			if (QI (t1))
			{
				// VR_Hand_Busy(self, h, VR_HOLD_DRAG, e, "drag");
				qc::VR_Hand_Busy (self, h, G->IID_EMPATHY_SHIELDS_, e, qstr::drag);
				// self.vr_flatgrab_hands = self.vr_flatgrab_hands | VR_FlatGrab_HandBit(h);
				t1 = self->vr_flatgrab_hands;
				t1 = (float)((int)t1 | (int)qc::VR_FlatGrab_HandBit (h));
				self.set (&qfields::vr_flatgrab_hands, t1);
				// VR_Haptic_GrabProp(h);
				qc::VR_Haptic_GrabProp (h);
				// if(!took)
				if (!QI (took))
				{
					// first = h;
					first = h;
				}
				// took = took + 1;
				took = took + 1.0f;
			}
			// h = h - 1;
		}
		h = h - 1.0f;
	}
	// }
	// if(!took)
	if (!QI (took))
	{
		// return FALSE;
		return 0.0f;
	}
	// string grab = VR_Carry_GrabSound(e);
	grab = qc::VR_Carry_GrabSound (e).id ();
	// if(grab != "")
	if (QI (QCPP_SNE (grab, qstr::empty)))
	{
		// sound(e, CHAN_AUTO, grab, 1, ATTN_NORM);
		qc::sound (e, G->cVR_OffHand, game::Str (grab), 1.0f, G->TRUE_);
	}
	// vr_flatgrab_count++;
	G->vr_flatgrab_count = G->vr_flatgrab_count + 1.0f;
	// dprint(sprintf("flat grab: drags %s (%.0f kg) by its surface %s\n", e.classname, propvalue(e, "mass"),
	// took > 1 ? "with both hands" : sprintf("with %s hand", VR_FlatGrenade_HandName(first))));
	t2 = QI (bi::propvalue (e, qstr::mass));
	if (took > 1.0f)
	{
		ternary_77525 = qstr::with_both_hands_2.id ();
	}
	else
	{
		I (OFS_RETURN) = qc::VR_FlatGrenade_HandName (first).id ();
		ternary_77525 = bi::sprintf (qstr::with_s_hand_2, F (OFS_RETURN)).id ();
	}
	bi::dprint (bi::sprintf (qstr::flat_grab_drags_s_0f_kg, E (e)->classname.bits (), t2, ternary_77525));
	// return TRUE;
	return G->TRUE_;
}

// vr_flatgrab.qc:425
float VR_FlatGrab_TakeCarry (Ent e, glm::vec3 eye, glm::vec3 aim, float canMain, float canOff)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlatGrab_TakeCarry);
	const Ent self = game::self ();
	float t1 = F (77529); // (read before written on a path: the VM's slot)
	float twoH, halfExt, wantDist, curDist, useDist, h, ternary, dist1h, t0;
	glm::vec3 handMid, placeAt, handPos, placeAt_77524, v4;
	// float twoH = (canMain && canOff && propvalue(e, "two_hands") != 0);
	t0 = canMain && canOff;
	if (QI (t0))
	{
		t1 = bi::propvalue (e, qstr::two_hands) != 0.0f;
	}
	twoH = t0 && t1;
	// float halfExt = clamp(vlen(e.maxs - e.mins) * 0.35, 4, 28);
	halfExt = qc::clamp (qbi::vlen (E (e)->maxs - E (e)->mins) * 0.349999994f, 4.0f, 28.0f);
	// if(twoH)
	if (twoH != 0.0f)
	{
		// vector handMid = (VRGetHandPos(cVR_MainHand) + VRGetHandPos(cVR_OffHand)) * 0.5;
		v4 = (self->handpos * 1.0f) + (self->offhandpos * 0.0f);
		handMid = (v4 + ((self->handpos * 0.0f) + (self->offhandpos * 1.0f))) * 0.5f;
		// float wantDist = max(clamp(cvar_hget(cvarh_vr_flat_grab_carry_dist), 8, 96), halfExt + 14);
		wantDist = qbi::max_ (qc::clamp (qbi::cvar_hget (G->cvarh_vr_flat_grab_carry_dist), 8.0f, 96.0f), halfExt + 14.0f);
		// float curDist = vlen(e.origin - handMid);
		curDist = qbi::vlen (E (e)->origin - handMid);
		// float useDist = clamp(curDist, halfExt + 14, wantDist);
		useDist = qc::clamp (curDist, halfExt + 14.0f, wantDist);
		// vector placeAt = VR_FlatGrab_PlaceClear(e, eye, handMid, aim, useDist);
		placeAt = qc::VR_FlatGrab_PlaceClear (self, e, eye, handMid, aim, useDist);
		// placeAt = carrybody(e, self, placeAt);
		placeAt = bi::carrybody (e, G->self, placeAt);
		// setorigin(e, placeAt);
		bi::setorigin (e, placeAt);
		// VR_Carry_Start(self, cVR_MainHand, e);
		qc::VR_Carry_Start (G->self, G->TRUE_, e);
		// if(VR_Carry_Held(self, cVR_MainHand) != e)
		t0 = qc::VR_Carry_Held (G->self, G->TRUE_) != e;
		if (QI (t0))
		{
			// return FALSE;
			return 0.0f;
		}
		// VR_Hand_Take(self, cVR_OffHand, e);
		qc::VR_Hand_Take (G->self, G->cVR_OffHand, e);
		// e.carry_2h = TRUE;
		e.set (&qfields::carry_2h, G->TRUE_);
		// carry2h(e, self, TRUE);
		bi::carry2h (e, G->self, G->TRUE_);
		// VR_Haptic_GrabProp(cVR_OffHand);
		qc::VR_Haptic_GrabProp (G->cVR_OffHand);
		// self.vr_flatgrab_hands = self.vr_flatgrab_hands | 3;
		self.set (&qfields::vr_flatgrab_hands, (float)((int)self->vr_flatgrab_hands | (int)3.0f));
		// vr_flatgrab_count++;
		G->vr_flatgrab_count = G->vr_flatgrab_count + 1.0f;
		// dprint(sprintf("flat grab: took %s with both hands\n", e.classname));
		bi::dprint (bi::sprintf (qstr::flat_grab_took_s_with_both, E (e)->classname.bits ()));
		// return TRUE;
		return G->TRUE_;
	}
	// float h = canMain ? cVR_MainHand : cVR_OffHand;
	if (canMain != 0.0f)
	{
		ternary = G->TRUE_;
	}
	else
	{
		ternary = G->cVR_OffHand;
	}
	h = ternary;
	// vector handPos = VRGetHandPos(h);
	handPos = (self->handpos * float (h != G->cVR_OffHand)) + (self->offhandpos * float (h == G->cVR_OffHand));
	// vector placeAt = handPos;
	placeAt_77524 = handPos;
	// if(halfExt > 8)
	if (halfExt > 8.0f)
	{
		// float dist1h = max(24, halfExt + 12);
		dist1h = qbi::max_ (24.0f, halfExt + 12.0f);
		// placeAt = VR_FlatGrab_PlaceClear(e, eye, eye - '0 0 10', aim, dist1h);
		placeAt_77524 = qc::VR_FlatGrab_PlaceClear (self, e, eye, eye - glm::vec3 (0.0f, 0.0f, 10.0f), aim, dist1h);
		// placeAt_z = max(placeAt_z, self.absmin_z - e.mins_z + 6);
		placeAt_77524.z = qbi::max_ (placeAt_77524.z, (self->absmin.z - E (e)->mins.z) + 6.0f);
		// placeAt = carrybody(e, self, placeAt);
		placeAt_77524 = bi::carrybody (e, G->self, placeAt_77524);
	}
	// setorigin(e, placeAt);
	bi::setorigin (e, placeAt_77524);
	// VR_Carry_Start(self, h, e);
	qc::VR_Carry_Start (G->self, h, e);
	// if(VR_Carry_Held(self, h) == e)
	t1 = qc::VR_Carry_Held (G->self, h) == e;
	if (QI (t1))
	{
		// if(halfExt > 8)
		if (halfExt > 8.0f)
		{
			// e.carry_offset_x = max(e.carry_offset_x, halfExt + 2);
			F (OFS_RETURN) = qbi::max_ (E (e)->carry_offset.x, halfExt + 2.0f);
			QSETF (e, fld::carry_offset_x, 221873, F (OFS_RETURN));
			// e.carry_offset_y = clamp(e.carry_offset_y, -8, 8);
			F (OFS_RETURN) = qc::clamp (E (e)->carry_offset.y, -8.0f, 8.0f);
			QSETF (e, fld::carry_offset_y, 221879, F (OFS_RETURN));
			// e.carry_offset_z = clamp(e.carry_offset_z, -6, 6);
			F (OFS_RETURN) = qc::clamp (E (e)->carry_offset.z, -6.0f, 6.0f);
			QSETF (e, fld::carry_offset_z, 221885, F (OFS_RETURN));
		}
		// self.vr_flatgrab_hands = self.vr_flatgrab_hands | VR_FlatGrab_HandBit(h);
		t1 = self->vr_flatgrab_hands;
		t1 = (float)((int)t1 | (int)qc::VR_FlatGrab_HandBit (h));
		self.set (&qfields::vr_flatgrab_hands, t1);
		// vr_flatgrab_count++;
		G->vr_flatgrab_count = G->vr_flatgrab_count + 1.0f;
		// dprint(sprintf("flat grab: took %s with %s hand\n", e.classname, VR_FlatGrenade_HandName(h)));
		I (OFS_RETURN) = qc::VR_FlatGrenade_HandName (h).id ();
		bi::dprint (bi::sprintf (qstr::flat_grab_took_s_with_s, E (e)->classname.bits (), F (OFS_RETURN)));
		// return TRUE;
		return G->TRUE_;
	}
	// return FALSE;
	return 0.0f;
}

// handgrab: a thing taken in one hand is taken by hand (the author, 2026-12-26: H is "a manual hand grab", never a force
// grab): the hand reaches out to it, open, its palm to it (vr_flatfgrab.cpp, by STAT_QVR_FGMAIN / _FGOFF), and closes on it
// there (VR_FlatGrab_ReachFrame); then it comes back to its hold with the thing in it. Meanwhile the thing lies as it did.
// The hand's bit is set from here on, so H again (or let go of, in the hold mode) calls the reach off or lets go.
Ent VR_FlatGrab_ReachedFor (Ent self, float xHand)
{
	return xHand == 0.0f ? self->offhand_reach : self->mainhand_reach;
}

float VR_FlatGrab_StartReach (Ent self, Ent e, float xHand)
{
	QCPP_VM ();
	const bool off = xHand == G->cVR_OffHand;
	self.set (off ? &qfields::offhand_reach : &qfields::mainhand_reach, e);
	self.set (off ? &qfields::offhand_reach_at : &qfields::mainhand_reach_at, G->time + qvr::vr_flat_grab_reach_time.value);
	self.set (&qfields::vr_flatgrab_hands, (float)((int)self->vr_flatgrab_hands | (int)qc::VR_FlatGrab_HandBit (xHand)));
	Con_DPrintf ("flat grab: the %s hand reaches for %s\n", off ? "left" : "right", E (e)->classname.c_str ());
	return G->TRUE_;
}

// The hand's reach is over (called off, or it takes the thing now): its bit with it.
void VR_FlatGrab_EndReach (Ent self, float xHand)
{
	QCPP_VM ();
	const bool off = xHand == G->cVR_OffHand;
	self.set (off ? &qfields::offhand_reach : &qfields::mainhand_reach, G->world);
	self.set (&qfields::vr_flatgrab_hands, (float)((int)self->vr_flatgrab_hands & ~(int)qc::VR_FlatGrab_HandBit (xHand)));
}

// What the hand holds after a reach, as a force grab's catch has it, without its sound and buzz: the thing as it lay, by
// the point a force grab takes it by, at the hand.
static float takeByHand (Ent self, Ent e, float xHand)
{
	QCPP_VM ();
	const bool off = xHand == G->cVR_OffHand;
	qc::VR_WP_Taken (e); // (a dead one's worn backpack comes off its back)
	if (qc::VR_WallTorch_OnWall (e) != 0.0f)
	{
		qc::VR_WallTorch_Take (e);
	}
	const glm::vec3 oldOrg = e->origin, oldAng = e->angles;
	e.set (&qfields::velocity, glm::vec3 (0.0f));
	e.set (&qfields::avelocity, glm::vec3 (0.0f));
	e.set (&qfields::vr_spin, glm::vec3 (0.0f));
	bi::setorigin (e, (off ? self->offhandpos : self->handpos) - (qc::VR_Forcegrab_GrabPoint (e) - oldOrg));
	const Ent oldSelf = game::self (), oldOther = game::other ();
	self.set (&qfields::touchinghand, xHand);
	e.set (&qfields::handtouch_hand, xHand);
	e.set (&qfields::handtouch_ent, self);
	G->self = e;
	G->other = self;
	G->forcegrabCatching = G->TRUE_;
	QCALLD (e->handtouch);
	G->forcegrabCatching = 0.0f;
	G->self = self;
	G->other = oldOther;
	const bool held = qc::VR_Carry_Held (self, xHand) == e;
	if (held)
	{
		bi::catchblend (xHand, e, oldOrg, oldAng);
		self.set (&qfields::vr_flatgrab_hands,
		          (float)((int)self->vr_flatgrab_hands | (int)qc::VR_FlatGrab_HandBit (xHand)));
		G->vr_flatgrab_count = G->vr_flatgrab_count + 1.0f;
		I (OFS_RETURN) = qc::VR_FlatGrenade_HandName (xHand).id ();
		bi::dprint (bi::sprintf (qstr::flat_grab_took_s_with_s, E (e)->classname.bits (), F (OFS_RETURN)));
	}
	else if (e->solid != 0.0f && E (e)->carry_player == G->world)
	{
		bi::setorigin (e, oldOrg); // (not taken after all: it stays where it lay)
	}
	G->self = oldSelf;
	return held ? G->TRUE_ : 0.0f;
}

// How far off, level, H takes hold of a living enemy: the arm and the lean the hand goes to a thing at the feet with (the
// arm alone ends short of one standing against you).
static float foeReach ()
{
	return qc::VR_FlatGrab_Reach () + (qbi::max_ (0.0f, qvr::vr_flat_grab_reach_lean.value) * qc::VRMetersToUnits ());
}

// Who holds weapon `e`: a living armed enemy; world: it is none's.
static Ent weaponHolder (Ent e)
{
	QCPP_VM ();
	const Ent g = e->owner;
	return g != G->world && g->health > 0.0f && (g->vr_ag_prop == e || g->vr_ag_prop2 == e) ? g : G->world;
}

// Hand `xHand` is in the tug over an enemy's weapon (VR_AG_TugBegin).
static bool tugs (Ent self, float xHand)
{
	QCPP_VM ();
	for (int num = qvr::edictindex::nextFlagged (svs.maxclients, FL_MONSTER); num > 0;
	     num = qvr::edictindex::nextFlagged (num, FL_MONSTER))
	{
		const Ent g (EDICT_TO_PROG (EDICT_NUM (num)));
		if (g->vr_ag_tug_pl == self && (g->vr_ag_tug_hand == xHand || g->vr_ag_tug_two != 0.0f))
		{
			return true;
		}
	}
	return false;
}

// A living enemy on its feet, or its weapon: VR's hold's (vr_foegrab.cpp), not a thing's.
static bool livingFoe (Ent e)
{
	QCPP_VM ();
	if (weaponHolder (e) != G->world)
	{
		return true;
	}
	return ((int)e->flags & (int)G->FL_MONSTER_) != 0 && e->health > 0.0f && bi::isragdoll (e) == 0.0f;
}

// Each frame of a reach: given up when the thing or the hand is no longer to be had; taken once the hand is on it (over it
// as the eyes see it: a thing at the feet is past the arm), at the latest a moment after it should be (a guest's lag).
void VR_FlatGrab_ReachFrame (Ent self, float xHand)
{
	QCPP_VM ();
	constexpr float handOver = 5.0f; // units: the hand this near the line from the eyes to the thing covers it
	constexpr float lateMost = 0.25f; // s
	const Ent e = qc::VR_FlatGrab_ReachedFor (self, xHand);
	if (e == G->world)
	{
		return;
	}
	const bool off = xHand == G->cVR_OffHand;
	const int side = off ? 0 : 1;
	const glm::vec3 eye = qc::VRGetHeadPos (self);
	const bool foe = livingFoe (e);
	glm::vec3 spot (0.0f);
	const bool there = foe ? qvr::foegrab::flatSpot (self.ed (), side, spot) : qc::VR_FlatGrab_IsEligible (self, e) != 0.0f;
	if (!foe && there)
	{
		spot = qc::VR_FlatGrab_TargetPoint (e, eye, qbi::normalize (qc::VR_Forcegrab_Centre (e) - eye));
	}
	const float dist = there ? qc::VR_FlatGrab_ReachDist (self, eye, spot) : -1.0f;
	if (!there || dist < 0.0f || dist > (foe ? foeReach () : qc::VR_FlatGrab_Reach ()) * 1.5f ||
	    qc::VR_Hand_Free (self, xHand, G->FL_CLIENT_) == 0.0f)
	{
		Con_DPrintf ("flat grab: the %s hand gives its reach up\n", off ? "left" : "right");
		if (foe)
		{
			qvr::foegrab::flatLetGo (self.ed (), side);
		}
		qc::VR_FlatGrab_EndReach (self, xHand);
		return;
	}
	const float late = G->time - (off ? self->offhand_reach_at : self->mainhand_reach_at);
	if (late < 0.0f)
	{
		return;
	}
	const glm::vec3 way = qbi::normalize ((foe ? spot : qc::VR_Forcegrab_GrabPoint (e)) - eye);
	const glm::vec3 hand = (off ? self->offhandpos : self->handpos) - eye;
	const float along = qdot (hand, way);
	if (late < lateMost && (along <= 0.0f || qbi::vlen (hand - (way * along)) > handOver))
	{
		return;
	}
	if (weaponHolder (e) != G->world)
	{
		// (Its weapon: the grip closes on it as VR's does, H its press: the tug, or at once out of a shaky hand. The hand still
		// too fast for a grab, or the weapon: again the next frame.)
		self.set (off ? &qfields::offhand_lastgrabtime : &qfields::mainhand_lastgrabtime, G->time);
		qc::VR_AG_HandGrab (e, self, xHand);
		const bool tug = tugs (self, xHand);
		if (!tug && qc::VRIsHandEmpty (self, xHand) != 0.0f && late < lateMost)
		{
			return;
		}
		qc::VR_FlatGrab_EndReach (self, xHand);
		if (tug)
		{
			self.set (&qfields::vr_flatgrab_hands,
			          (float)((int)self->vr_flatgrab_hands | (int)qc::VR_FlatGrab_HandBit (xHand)));
		}
		Con_DPrintf ("flat grab: the %s hand %s the enemy's weapon\n",
		             off ? "left" : "right",
		             tug                                       ? "holds on to"
		             : qc::VRIsHandEmpty (self, xHand) != 0.0f ? "gets no hold of"
		                                                       : "takes");
		return;
	}
	qc::VR_FlatGrab_EndReach (self, xHand);
	if (foe)
	{
		// (VR's own hold takes it from here, as a grip closed on it: its limb grab, its pack's and its weapon's tug)
		qvr::foegrab::flatGrip (self.ed (), side);
		self.set (&qfields::vr_flatgrab_hands,
		          (float)((int)self->vr_flatgrab_hands | (int)qc::VR_FlatGrab_HandBit (xHand)));
		Con_DPrintf ("flat grab: the %s hand closes on %s\n", off ? "left" : "right", E (e)->classname.c_str ());
		return;
	}
	const float main = off ? 0.0f : G->TRUE_;
	if (QCPP_SEQ (e->classname, qstr::thrown_weapon) || qc::VR_AxeStick_IsStuck (e) != 0.0f ||
	    e->handtouch == G->weapon_touch)
	{
		const Ent oldSelf = game::self ();
		G->self = self;
		qc::VR_FlatGrab_TakeHandTouch (e, main, off ? G->TRUE_ : 0.0f);
		G->self = oldSelf;
	}
	else if (qc::VR_Grab_TouchPickup (e) != 0.0f)
	{
		qc::VR_FlatGrab_TakePickup (self, e, main);
	}
	else
	{
		takeByHand (self, e, xHand);
	}
}

// vr_flatgrab.qc:484
// A weapon (it is wielded in its own grip), or a thing stuck in something (pulled out of it): taken by the hand at it.
float VR_FlatGrab_TakeHandTouch (Ent e, float canMain, float)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlatGrab_TakeHandTouch);
	float h, ternary, t1;
	int oldSelf, oldOther;
	glm::vec3 oldOrg, oldAng, handPos, grabPoint;
	// float h = canMain ? cVR_MainHand : cVR_OffHand;
	if (canMain != 0.0f)
	{
		ternary = G->TRUE_;
	}
	else
	{
		ternary = G->cVR_OffHand;
	}
	h = ternary;
	// vector oldOrg = e.origin;
	oldOrg = E (e)->origin;
	// vector oldAng = e.angles;
	oldAng = E (e)->angles;
	// vector handPos = VRGetHandPos(h);
	handPos = (E (G->self)->handpos * float (h != G->cVR_OffHand)) +
	          (E (G->self)->offhandpos * float (h == G->cVR_OffHand));
	// vector grabPoint = VR_Forcegrab_GrabPoint(e);
	grabPoint = qc::VR_Forcegrab_GrabPoint (e);
	// setorigin(e, handPos - (grabPoint - e.origin));
	bi::setorigin (e, handPos - (grabPoint - E (e)->origin));
	// entity oldSelf = self;
	oldSelf = G->self.ofs ();
	// entity oldOther = other;
	oldOther = G->other.ofs ();
	// self.touchinghand = h;
	game::self ().set (&qfields::touchinghand, h);
	// e.handtouch_hand = h;
	e.set (&qfields::handtouch_hand, h);
	// e.handtouch_ent = self;
	e.set (&qfields::handtouch_ent, G->self);
	// self = e;
	G->self = e;
	// other = oldSelf;
	G->other = Ent (oldSelf);
	// forcegrabCatching = TRUE;
	G->forcegrabCatching = G->TRUE_;
	// self.handtouch();
	QCALLD (E (G->self)->handtouch);
	// forcegrabCatching = FALSE;
	G->forcegrabCatching = G->cVR_OffHand;
	// self = oldSelf;
	G->self = Ent (oldSelf);
	// other = oldOther;
	G->other = Ent (oldOther);
	// if(VR_Carry_Held(self, h) != world)
	I (OFS_RETURN) = qc::VR_Carry_Held (G->self, h).ofs ();
	if (I (OFS_RETURN) != G->world.ofs ())
	{
		// self.vr_flatgrab_hands = self.vr_flatgrab_hands | VR_FlatGrab_HandBit(h);
		t1 = E (G->self)->vr_flatgrab_hands;
		t1 = (float)((int)t1 | (int)qc::VR_FlatGrab_HandBit (h));
		game::self ().set (&qfields::vr_flatgrab_hands, t1);
		// vr_flatgrab_count++;
		G->vr_flatgrab_count = G->vr_flatgrab_count + 1.0f;
		// dprint(sprintf("flat grab: took %s with %s hand\n", e.classname, VR_FlatGrenade_HandName(h)));
		I (OFS_RETURN) = qc::VR_FlatGrenade_HandName (h).id ();
		bi::dprint (bi::sprintf (qstr::flat_grab_took_s_with_s, E (e)->classname.bits (), F (OFS_RETURN)));
		// return TRUE;
		return G->TRUE_;
	}
	// if(!VRIsHandWeaponless(self, h))
	if (!(((E (G->self)->weapon * (h != G->cVR_OffHand)) + (E (G->self)->weapon2 * (h == G->cVR_OffHand))) == 0.0f))
	{
		// catchblend(h, e, oldOrg, oldAng);
		bi::catchblend (h, e, oldOrg, oldAng);
		// vr_flatgrab_count++;
		G->vr_flatgrab_count = G->vr_flatgrab_count + 1.0f;
		// dprint(sprintf("flat grab: equipped weapon %s with %s hand\n", e.classname, VR_FlatGrenade_HandName(h)));
		I (OFS_RETURN) = qc::VR_FlatGrenade_HandName (h).id ();
		bi::dprint (bi::sprintf (qstr::flat_grab_equipped_weapon_s_with, E (e)->classname.bits (), F (OFS_RETURN)));
		// return TRUE;
		return G->TRUE_;
	}
	// return FALSE;
	return 0.0f;
}

// sysitems2 (sysaudit A Props 10): the flat grab takes a pickup by its touch, as a VR hand's brush does (C++ only, no
// table line): the hand's touch fields set, its .handtouch run as that hand. Nothing is moved (a pickup not taken, health
// at full, stays where it is). Taken: gone (removed, or waiting to respawn) or the player's items changed (a coop key).
float VR_FlatGrab_TakePickup (Ent self, Ent e, float canMain)
{
	QCPP_VM ();
	const float h = canMain != 0.0f ? G->TRUE_ : G->cVR_OffHand;
	const float cls = e->classname.bits ();
	const float items0 = self->items;
	const float wpn0 = h == G->cVR_OffHand ? self->weapon2 : self->weapon;
	const glm::vec3 oldOrg = e->origin, oldAng = e->angles;
	const Ent oldSelf = game::self (), oldOther = game::other ();
	self.set (&qfields::touchinghand, h);
	e.set (&qfields::handtouch_hand, h);
	e.set (&qfields::handtouch_ent, self);
	G->self = e;
	G->other = self;
	QCALLD (e->handtouch);
	G->self = oldSelf;
	G->other = oldOther;
	const bool wields = wpn0 == 0.0f && (h == G->cVR_OffHand ? self->weapon2 : self->weapon) != 0.0f;
	if (wields)
	{
		G->self = self;
		bi::catchblend (h, e, oldOrg, oldAng); // (a weapon comes up from where it lay)
		G->self = oldSelf;
	}
	const bool taken = QCPP_SEQ (e->model, G->string_null) || self->items != items0 || wields;
	if (taken)
	{
		G->vr_flatgrab_count = G->vr_flatgrab_count + 1.0f;
		I (OFS_RETURN) = qc::VR_FlatGrenade_HandName (h).id ();
		bi::dprint (bi::sprintf (qstr::flat_grab_took_s_with_s, cls, F (OFS_RETURN)));
	}
	return taken ? G->TRUE_ : 0.0f;
}

// vr_flatgrab.qc:526
float VR_FlatGrab_TryGrab ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlatGrab_TryGrab);
	const Ent self = game::self ();
	float t1 = F (82540); // (read before written on a path: the VM's slot)
	float canMain, canOff, reach, ok, ternary, t0;
	int e;
	glm::vec3 eye, aim;
	// if(!VR_FlatPlay(self) || self.health <= 0 || !self.ishuman)
	t0 = !qc::VR_FlatPlay (G->self);
	if (!QI (t0))
	{
		t1 = self->health <= 0.0f;
	}
	t0 = t0 || t1;
	if (!QI (t0))
	{
		t1 = !self->ishuman;
	}
	if (t0 || t1)
	{
		// return FALSE;
		return 0.0f;
	}
	// float canMain = VR_FlatGrab_CanHandGrab(cVR_MainHand);
	canMain = qc::VR_FlatGrab_CanHandGrab (self, G->TRUE_);
	// float canOff = VR_FlatGrab_CanHandGrab(cVR_OffHand);
	canOff = qc::VR_FlatGrab_CanHandGrab (self, G->cVR_OffHand);
	// if(!canMain && !canOff)
	if ((!canMain) && (!canOff))
	{
		// dprint("flat grab: no empty hand available\n");
		bi::dprint (qstr::flat_grab_no_empty_hand_available);
		// return FALSE;
		return 0.0f;
	}
	// vector eye = VRGetHeadPos(self);
	eye = qc::VRGetHeadPos (G->self);
	// makevectors(self.v_angle);
	bi::makevectors (self->v_angle);
	// vector aim = v_forward;
	aim = G->v_forward;
	// float reach = VR_FlatGrab_Reach();
	reach = qc::VR_FlatGrab_Reach ();
	// entity e = VR_FlatGrab_FindTarget(eye, aim);
	e = qc::VR_FlatGrab_FindTarget (self, eye, aim).ofs ();
	// A living enemy nearer than that under the crosshair: held by the spot aimed at.
	{
		const glm::vec3 thing = G->vr_flatgrab_hitpt;
		const float far = foeReach () * 1.5f;
		bi::traceline (eye, eye + (aim * far), G->TRUE_, self);
		const float wall = G->trace_fraction;
		const float most = e == G->world.ofs () ? wall : qbi::min_ (wall, qbi::vlen (thing - eye) / far);
		edict_t* foe = nullptr;
		float at = qvr::foegrab::flatReach (self.ed (), -1, eye, eye + (aim * far), most, foe);
		// (Its weapon just shook a hand off, or another's is on it: the body behind.)
		const Ent armed = foe ? weaponHolder (Ent (EDICT_TO_PROG (foe))) : Ent (G->world);
		const bool weapons = armed == G->world ||
		                     (G->time >= armed->vr_ag_tug_cool && (!armed->vr_ag_tug_pl || armed->vr_ag_tug_pl == self));
		if (!weapons)
		{
			at = qvr::foegrab::flatReach (self.ed (), -1, eye, eye + (aim * far), most, foe, false);
		}
		const glm::vec3 spot = eye + (aim * (far * at));
		if (foe && qc::VR_FlatGrab_ReachDist (self, eye, spot) <= foeReach ())
		{
			const float hand = sideHand (self, spot, canMain, canOff);
			(void)qvr::foegrab::flatReach (self.ed (), hand == G->cVR_OffHand ? 0 : 1, eye, eye + (aim * far), most, foe, weapons);
			ok = qc::VR_FlatGrab_StartReach (self, Ent (EDICT_TO_PROG (foe)), hand);
			qc::VR_FlatGrab_SyncStat (self);
			return ok;
		}
		if (foe)
		{
			Con_DPrintf ("flat grab: %s under the crosshair is too far (%.2f m)\n",
			             Ent (EDICT_TO_PROG (foe))->classname.c_str (),
			             qc::VR_FlatGrab_ReachDist (self, eye, spot) / qc::VRMetersToUnits ());
		}
		G->vr_flatgrab_hitpt = thing;
	}
	// if(e == world)
	if (e == G->world.ofs ())
	{
		// dprint(sprintf("flat grab: nothing grabbable in reach (%.2f m)\n", reach / VRMetersToUnits()));
		t0 = reach / qc::VRMetersToUnits ();
		bi::dprint (bi::sprintf (qstr::flat_grab_nothing_grabbable_in_reach, t0));
		// return FALSE;
		return 0.0f;
	}
	// float ok = FALSE;
	ok = 0.0f;
	// dprint(sprintf("flat grab: target %s, %.0f kg, %.2f m away (reach %.2f m)\n", e.classname, isragdoll(e) ? 0 : propvalue(e, "mass"),
	t0 = bi::isragdoll (Ent (e)) != 0.0f;
	if (QI (t0))
	{
		ternary = 0.0f;
	}
	else
	{
		ternary = bi::propvalue (Ent (e), qstr::mass);
		// VR_FlatGrab_ReachDist(eye, vr_flatgrab_hitpt) / VRMetersToUnits(), reach / VRMetersToUnits()));
	}
	t0 = qc::VR_FlatGrab_ReachDist (self, eye, G->vr_flatgrab_hitpt);
	t0 = t0 / qc::VRMetersToUnits ();
	t1 = reach / qc::VRMetersToUnits ();
	bi::dprint (bi::sprintf (qstr::flat_grab_target_s_0f_kg, E (e)->classname.bits (), ternary, t0, t1));
	// if(isragdoll(e))
	t0 = bi::isragdoll (Ent (e)) != 0.0f;
	if (QI (t0))
	{
		// ok = VR_FlatGrab_TakeRagdoll(e, canMain, canOff, reach, aim);
		ok = qc::VR_FlatGrab_TakeRagdoll (self, Ent (e), canMain, canOff, reach, aim);
		// else if(e.classname == "thrown_weapon" || e.handtouch == weapon_touch || VR_AxeStick_IsStuck(e))
	}
	else
	{
		// A weapon, a stuck thing and a pickup taken by its touch are light enough for one hand; so is what isn't dragged.
		const bool inOneHand = QCPP_SEQ (E (e)->classname, qstr::thrown_weapon) ||
		                       qc::VR_AxeStick_IsStuck (Ent (e)) != 0.0f || E (e)->handtouch == G->weapon_touch ||
		                       qc::VR_Grab_TouchPickup (Ent (e)) != 0.0f;
		if (inOneHand || qc::VR_FlatGrab_Drags (Ent (e)) == 0.0f)
		{
			ok = qc::VR_FlatGrab_StartReach (self, Ent (e), sideHand (self, qc::VR_Forcegrab_Centre (Ent (e)), canMain, canOff));
		}
		else
		{
			// ok = VR_FlatGrab_TakeDrag(e, eye, aim, canMain, canOff);
			ok = qc::VR_FlatGrab_TakeDrag (self, Ent (e), eye, aim, canMain, canOff);
			if (!QI (ok))
			{
				// ok = VR_FlatGrab_TakeCarry(e, eye, aim, canMain, canOff);
				ok = qc::VR_FlatGrab_TakeCarry (Ent (e), eye, aim, canMain, canOff);
			}
		}
	}
	if (ok != 0.0f)
	{
		// VR_FlatGrab_SyncStat();
		qc::VR_FlatGrab_SyncStat (self);
	}
	// return ok;
	return ok;
}

// vr_flatgrab.qc:588
void VR_FlatGrab_ReleaseHeld (Ent self, Ent xRag, glm::vec3 xVel)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlatGrab_ReleaseHeld);
	float t1 = F (82540); // (read before written on a path: the VM's slot)
	float dragged, h, ternary, hadOff, hadMain, t0;
	int ternary_77506;
	glm::vec3 v0;
	// if(xRag == world)
	if (xRag == G->world)
	{
		// return;
		return;
	}
	// if(!isragdoll(xRag))
	t0 = bi::isragdoll (xRag);
	if (!QI (t0))
	{
		// float dragged = FALSE;
		dragged = 0.0f;
		// float h = cVR_OffHand;
		h = 0.0f;
		// while(h <= cVR_MainHand)
		for (;;)
		{
			frame.loop ();
			if (!(h <= G->TRUE_))
				break;
			// if(VR_Hand_Kind(self, h) == VR_HOLD_DRAG && VR_Hand_BusyEnt(self, h) == xRag)
			if (h == G->cVR_OffHand)
			{
				ternary = self->vr_hold_kind_off;
			}
			else
			{
				ternary = self->vr_hold_kind_main;
			}
			t0 = ternary == G->IID_EMPATHY_SHIELDS_;
			if (QI (t0))
			{
				if (h == G->cVR_OffHand)
				{
					ternary_77506 = self->vr_hold_ent_off.ofs ();
				}
				else
				{
					ternary_77506 = self->vr_hold_ent_main.ofs ();
				}
				t1 = ternary_77506 == xRag.ofs ();
			}
			if (t0 && t1)
			{
				// VR_FlatGrab_LetGoDrag(h);
				qc::VR_FlatGrab_LetGoDrag (self, h);
				// dragged = TRUE;
				dragged = G->TRUE_;
			}
			// h = h + 1;
			h = h + 1.0f;
		}
		// }
		// if(dragged && xVel != '0 0 0')
		if (dragged && qvne (xVel, glm::vec3 (0.0f, 0.0f, 0.0f)))
		{
			// xRag.velocity = xVel * VR_Thrown_Lenient(xRag);
			v0 = xVel * qc::VR_Thrown_Lenient (xRag);
			xRag.set (&qfields::velocity, v0);
			// VR_Throw_SelfStart(xRag, self);
			qc::VR_Throw_SelfStart (xRag, self);
		}
		// return;
		return;
	}
	// float hadOff = (VR_Carry_Held(self, cVR_OffHand) == xRag);
	hadOff = qc::VR_Carry_Held (self, G->cVR_OffHand) == xRag;
	// float hadMain = (VR_Carry_Held(self, cVR_MainHand) == xRag);
	hadMain = qc::VR_Carry_Held (self, G->TRUE_) == xRag;
	// ragdollthrow(xRag, self, xVel);
	qc::ragdollthrow (xRag, self, xVel);
	// if(hadOff)
	if (hadOff != 0.0f)
	{
		// VR_Hand_Release(self, cVR_OffHand, "letgo");
		qc::VR_Hand_Release (self, G->cVR_OffHand, qstr::letgo);
		// VR_Ragdoll_LetGo(cVR_OffHand, xRag);
		qc::VR_Ragdoll_LetGo (self, G->cVR_OffHand, xRag);
		// self.vr_flatgrab_hands = self.vr_flatgrab_hands - (self.vr_flatgrab_hands & 1);
		t0 = self->vr_flatgrab_hands - (float)((int)self->vr_flatgrab_hands & (int)1.0f);
		self.set (&qfields::vr_flatgrab_hands, t0);
	}
	// if(hadMain)
	if (hadMain != 0.0f)
	{
		// VR_Hand_Release(self, cVR_MainHand, "letgo");
		qc::VR_Hand_Release (self, G->TRUE_, qstr::letgo);
		// VR_Ragdoll_LetGo(cVR_MainHand, xRag);
		qc::VR_Ragdoll_LetGo (self, G->TRUE_, xRag);
		// self.vr_flatgrab_hands = self.vr_flatgrab_hands - (self.vr_flatgrab_hands & 2);
		t0 = self->vr_flatgrab_hands - (float)((int)self->vr_flatgrab_hands & (int)2.0f);
		self.set (&qfields::vr_flatgrab_hands, t0);
	}
	// };
}

// vr_flatgrab.qc:632
void VR_FlatGrab_ReleaseAll ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlatGrab_ReleaseAll);
	const Ent self = game::self ();
	float released, h, bit, ternary, t0;
	int e;
	// if(!self.vr_flatgrab_hands)
	if (!QI (self->vr_flatgrab_hands))
	{
		// return;
		return;
	}
	// float released = FALSE;
	released = 0.0f;
	// float h = cVR_OffHand;
	h = 0.0f;
	// while(h <= cVR_MainHand)
	for (;;)
	{
		frame.loop ();
		if (!(h <= G->TRUE_))
			break;
		// float bit = VR_FlatGrab_HandBit(h);
		bit = qc::VR_FlatGrab_HandBit (h);
		// if(self.vr_flatgrab_hands & bit)
		if ((float)((int)self->vr_flatgrab_hands & (int)bit) != 0.0f)
		{
			// (handgrab: still reaching for it: the hand comes back empty)
			if (qc::VR_FlatGrab_ReachedFor (self, h) != G->world)
			{
				qc::VR_FlatGrab_EndReach (self, h);
				released = G->TRUE_;
			}
			// (an enemy, or its weapon or pack: the hand opens)
			if (qvr::foegrab::flatLetGo (self.ed (), h == G->cVR_OffHand ? 0 : 1))
			{
				Con_DPrintf ("flat grab: the %s hand lets go of an enemy\n", h == G->cVR_OffHand ? "left" : "right");
				released = G->TRUE_;
			}
			// entity e = VR_FlatGrab_Held(self, h);
			e = qc::VR_FlatGrab_Held (G->self, h).ofs ();
			// if(e != world)
			if (e != G->world.ofs ())
			{
				// if(VR_Hand_Kind(self, h) == VR_HOLD_DRAG)
				if (h == G->cVR_OffHand)
				{
					ternary = self->vr_hold_kind_off;
				}
				else
				{
					ternary = self->vr_hold_kind_main;
				}
				if (ternary == G->IID_EMPATHY_SHIELDS_)
				{
					// VR_FlatGrab_LetGoDrag(h);
					qc::VR_FlatGrab_LetGoDrag (self, h);
					// dprint(sprintf("flat grab: let go of dragged %s\n", e.classname));
					bi::dprint (bi::sprintf (qstr::flat_grab_let_go_of_dragged, E (e)->classname.bits ()));
					// released = TRUE;
					released = G->TRUE_;
					// else if(isragdoll(e))
				}
				else
				{
					t0 = bi::isragdoll (Ent (e)) != 0.0f;
					if (QI (t0))
					{
						// VR_FlatGrab_ReleaseHeld(e, '0 0 0');
						qc::VR_FlatGrab_ReleaseHeld (self, Ent (e), glm::vec3 (0.0f, 0.0f, 0.0f));
						// dprint(sprintf("flat grab: released ragdoll %s\n", e.classname));
						bi::dprint (bi::sprintf (qstr::flat_grab_released_ragdoll_s_nl, E (e)->classname.bits ()));
						// released = TRUE;
						released = G->TRUE_;
						// else if(VR_Forcegrab_FlatDropHand(h))
					}
					else
					{
						t0 = qc::VR_Forcegrab_FlatDropHand (h) != 0.0f;
						if (QI (t0))
						{
							// dprint(sprintf("flat grab: released %s\n", e.classname));
							bi::dprint (bi::sprintf (qstr::flat_grab_released_s_nl, E (e)->classname.bits ()));
							// released = TRUE;
							released = G->TRUE_;
						}
						// self.vr_flatgrab_hands = self.vr_flatgrab_hands - (self.vr_flatgrab_hands & bit);
					}
				}
			}
			t0 = self->vr_flatgrab_hands - (float)((int)self->vr_flatgrab_hands & (int)bit);
			self.set (&qfields::vr_flatgrab_hands, t0);
		}
		// h = h + 1;
		h = h + 1.0f;
	}
	// }
	// self.vr_flatgrab_hands = 0;
	self.set (&qfields::vr_flatgrab_hands, 0.0f);
	// if(released)
	if (released != 0.0f)
	{
		// vr_flatgrab_releases++;
		G->vr_flatgrab_releases = G->vr_flatgrab_releases + 1.0f;
	}
	// VR_FlatGrab_SyncStat();
	qc::VR_FlatGrab_SyncStat (self);
	// };
}

// vr_flatgrab.qc:686
float VR_FlatGrab_CatchTry ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlatGrab_CatchTry);
	const Ent self = game::self ();
	float reach, dt, d, h, window, t0;
	int g_;
	glm::vec3 head, at;
	bool t1;
	// if(time > self.vr_flatcatch_until || time >= vr_gren_fuse_last || !VR_Grenade_On(FALSE))
	t1 = G->time >= G->vr_gren_fuse_last;
	t0 = (G->time > self->vr_flatcatch_until) || t1;
	if (!QI (t0))
	{
		t1 = !qc::VR_Grenade_On (G->cVR_OffHand);
	}
	if (t0 || t1)
	{
		// return FALSE;
		return 0.0f;
	}
	// float reach = clamp(cvar_hget(cvarh_vr_flat_grab_catch_reach), 0.3, 3) * VRMetersToUnits();
	t0 = qc::clamp (qbi::cvar_hget (G->cvarh_vr_flat_grab_catch_reach), 0.300000012f, 3.0f);
	reach = t0 * qc::VRMetersToUnits ();
	// vector head = VRGetHeadPos(self);
	head = qc::VRGetHeadPos (G->self);
	// float dt = max(frametime, 0.011);
	dt = qbi::max_ (G->frametime, 0.0109999999f);
	// for(entity g = findradius(head, reach + 200); g; g = g.chain)
	RadiusList inRange (head, reach + 200.0f);
	g_ = inRange.next ();
	for (;;)
	{
		frame.loop ();
		if (!g_)
			break;
		// if(!VR_Grenade_Catchable(g))
		t0 = qc::VR_Grenade_Catchable (Ent (g_));
		if (!QI (t0))
		{
			// continue;
			// vector at = g.origin + (g.mins + g.maxs) * 0.5;
		}
		else
		{
			at = E (g_)->origin + ((E (g_)->mins + E (g_)->maxs) * 0.5f);
			// float d = VR_SegmentDistance(at - g.velocity * dt, at + g.velocity * (dt * 0.5), self.origin, head);
			d = qc::VR_SegmentDistanceEps (at - (E (g_)->velocity * dt),
			                               at + (E (g_)->velocity * (dt * 0.5f)),
			                               self->origin,
			                               head,
			                               9.99999975e-05f,
			                               9.99999975e-05f);
			// if(d > reach + g.maxs_x)
			if (d > (reach + E (g_)->maxs.x))
			{
				// continue;
				// float h = -1;
			}
			else
			{
				h = -1.0f;
				// if(VR_Grenade_HandCatches(cVR_MainHand, VR_Blow(cVR_MainHand)))
				I (OFS_RETURN) = qc::VR_Blow (self, G->TRUE_).ofs ();
				t0 = qc::VR_Grenade_HandCatches (self, G->TRUE_, Ent (QI (F (OFS_RETURN)))) != 0.0f;
				if (QI (t0))
				{
					// h = cVR_MainHand;
					h = G->TRUE_;
					// else if(VR_Grenade_HandCatches(cVR_OffHand, VR_Blow(cVR_OffHand)))
				}
				else
				{
					I (OFS_RETURN) = qc::VR_Blow (self, G->cVR_OffHand).ofs ();
					t0 = qc::VR_Grenade_HandCatches (self, G->cVR_OffHand, Ent (QI (F (OFS_RETURN)))) != 0.0f;
					if (QI (t0))
					{
						// h = cVR_OffHand;
						h = G->cVR_OffHand;
					}
					// if(h < 0)
				}
				if (h < 0.0f)
				{
					// return FALSE; // (no free hand: it flies on)
					return 0.0f;
				}
				// float window = clamp(cvar_hget(cvarh_vr_flat_grab_catch_window), 0.05, 1);
				window = qc::clamp (qbi::cvar_hget (G->cvarh_vr_flat_grab_catch_window), 0.0500000007f, 1.0f);
				// (self.vr_flatcatch_until - time), d));
				bi::sprintf (qstr::h_s_catch_2f_s_after, window - (self->vr_flatcatch_until - G->time), d);
				qc::VR_Grenade_Take (G->self, h, Ent (g_), game::Str (QI (F (OFS_RETURN))));
				// self.vr_flatcatch_until = 0;
				self.set (&qfields::vr_flatcatch_until, 0.0f);
				// vr_flatcatch_count++;
				G->vr_flatcatch_count = G->vr_flatcatch_count + 1.0f;
				// return TRUE;
				return G->TRUE_;
				// }
			}
		}
		g_ = inRange.next ();
	}
	// return FALSE;
	return 0.0f;
}

// vr_flatgrab.qc:731
float VR_FlatGrab_CatchOpen ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlatGrab_CatchOpen);
	const Ent self = game::self ();
	// self.vr_flatcatch_until = time + clamp(cvar_hget(cvarh_vr_flat_grab_catch_window), 0.05, 1);
	F (OFS_RETURN) = qc::clamp (qbi::cvar_hget (G->cvarh_vr_flat_grab_catch_window), 0.0500000007f, 1.0f);
	self.set (&qfields::vr_flatcatch_until, G->time + F (OFS_RETURN));
	// return VR_FlatGrab_CatchTry();
	return qc::VR_FlatGrab_CatchTry ();
}

// vr_flatgrab.qc:738
void VR_FlatGrab_Toggle ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlatGrab_Toggle);
	const Ent self = game::self ();
	float t1 = F (82540); // (read before written on a path: the VM's slot)
	float t0;
	// if(!VR_FlatPlay(self) || self.health <= 0 || !self.ishuman)
	t0 = !qc::VR_FlatPlay (G->self);
	if (!QI (t0))
	{
		t1 = self->health <= 0.0f;
	}
	if ((t0 || t1) || !self->ishuman)
	{
		// return;
		return;
	}
	// self.vr_flatgrab_holdmode = FALSE;
	self.set (&qfields::vr_flatgrab_holdmode, 0.0f);
	// self.vr_flatgrab_hold_done = FALSE;
	self.set (&qfields::vr_flatgrab_hold_done, 0.0f);
	// if(VR_FlatGrab_CatchOpen()) // (a grenade coming at him caught: that is all this press does)
	t0 = qc::VR_FlatGrab_CatchOpen () != 0.0f;
	if (QI (t0))
	{
		// return;
		return;
	}
	// if(self.vr_flatgrab_hands)
	if (self->vr_flatgrab_hands != 0.0f)
	{
		// VR_FlatGrab_ReleaseAll();
		qc::VR_FlatGrab_ReleaseAll ();
		// return;
		return;
	}
	// VR_FlatGrab_TryGrab();
	qc::VR_FlatGrab_TryGrab ();
	// };
}

// vr_flatgrab.qc:759
void VR_FlatGrab_HoldStart ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlatGrab_HoldStart);
	const Ent self = game::self ();
	float t1 = F (82540); // (read before written on a path: the VM's slot)
	float fresh, t0;
	// if(!VR_FlatPlay(self) || self.health <= 0 || !self.ishuman)
	t0 = !qc::VR_FlatPlay (G->self);
	if (!QI (t0))
	{
		t1 = self->health <= 0.0f;
	}
	if ((t0 || t1) || !self->ishuman)
	{
		// return;
		return;
	}
	// float fresh = !self.vr_flatgrab_holdmode; // (the press itself, not the client's retries while H is held)
	fresh = !self->vr_flatgrab_holdmode;
	// self.vr_flatgrab_holdmode = TRUE;
	self.set (&qfields::vr_flatgrab_holdmode, G->TRUE_);
	// if(fresh && VR_FlatGrab_CatchOpen())
	if (fresh != 0.0f)
	{
		F (OFS_RETURN) = qc::VR_FlatGrab_CatchOpen ();
	}
	if (fresh && F (OFS_RETURN))
	{
		// return;
		return;
	}
	// if(self.vr_flatgrab_hands || self.vr_flatgrab_hold_done)
	t0 = self->vr_flatgrab_hands;
	if (t0 || self->vr_flatgrab_hold_done)
	{
		// return;
		return;
	}
	// VR_FlatGrab_TryGrab();
	qc::VR_FlatGrab_TryGrab ();
	// };
}

// vr_flatgrab.qc:779
void VR_FlatGrab_HoldEnd ()
{
	const FnFrame frame (fnum::VR_FlatGrab_HoldEnd);
	const Ent self = game::self ();
	// self.vr_flatgrab_holdmode = FALSE;
	self.set (&qfields::vr_flatgrab_holdmode, 0.0f);
	// self.vr_flatgrab_hold_done = FALSE;
	self.set (&qfields::vr_flatgrab_hold_done, 0.0f);
	// if(self.vr_flatgrab_hands)
	if (self->vr_flatgrab_hands != 0.0f)
	{
		// VR_FlatGrab_ReleaseAll();
		qc::VR_FlatGrab_ReleaseAll ();
	}
	// };
}

// vr_flatgrab.qc:790
void VR_FlatGrab_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlatGrab_Frame);
	const Ent self = game::self ();
	float t1 = F (82540); // (read before written on a path: the VM's slot)
	float h, ternary, before, bit, ternary_77503, t0;
	int e, ternary_77505, ternary_77506;
	// if(self.vr_flatcatch_until) // (H's catch window: VR_FlatGrab_CatchTry)
	if (self->vr_flatcatch_until != 0.0f)
	{
		// if(time > self.vr_flatcatch_until || !VR_FlatPlay(self))
		t0 = G->time > self->vr_flatcatch_until;
		if (!QI (t0))
		{
			t1 = !qc::VR_FlatPlay (G->self);
		}
		if (t0 || t1)
		{
			// self.vr_flatcatch_until = 0;
			self.set (&qfields::vr_flatcatch_until, 0.0f);
			// else
			// VR_FlatGrab_CatchTry();
		}
		else
		{
			qc::VR_FlatGrab_CatchTry ();
			// if(!self.vr_flatgrab_hands)
		}
	}
	if (!QI (self->vr_flatgrab_hands))
	{
		// return;
		return;
	}
	// if(!VR_FlatPlay(self) || self.health <= 0)
	t0 = !qc::VR_FlatPlay (G->self);
	if (!QI (t0))
	{
		t1 = self->health <= 0.0f;
	}
	if (t0 || t1)
	{
		// for(h = cVR_OffHand; h <= cVR_MainHand; h++)
		h = G->cVR_OffHand;
		for (;;)
		{
			frame.loop ();
			if (!(h <= G->TRUE_))
				break;
			// if(VR_Hand_Kind(self, h) == VR_HOLD_DRAG)
			if (h == G->cVR_OffHand)
			{
				ternary = self->vr_hold_kind_off;
			}
			else
			{
				ternary = self->vr_hold_kind_main;
			}
			if (ternary == G->IID_EMPATHY_SHIELDS_)
			{
				// VR_FlatGrab_LetGoDrag(h);
				qc::VR_FlatGrab_LetGoDrag (self, h);
			}
			// }
			h = h + 1.0f;
		}
		self.set (&qfields::offhand_reach, G->world);
		self.set (&qfields::mainhand_reach, G->world);
		// self.vr_flatgrab_hands = 0;
		self.set (&qfields::vr_flatgrab_hands, 0.0f);
		// self.vr_flatgrab_holdmode = FALSE;
		self.set (&qfields::vr_flatgrab_holdmode, 0.0f);
		// self.vr_flatgrab_hold_done = FALSE;
		self.set (&qfields::vr_flatgrab_hold_done, 0.0f);
		// VR_FlatGrab_SyncStat();
		qc::VR_FlatGrab_SyncStat (self);
		// return;
		return;
	}
	// float before = self.vr_flatgrab_hands;
	before = self->vr_flatgrab_hands;
	qc::VR_FlatGrab_ReachFrame (self, G->cVR_OffHand);
	qc::VR_FlatGrab_ReachFrame (self, G->TRUE_);
	// for(h = cVR_OffHand; h <= cVR_MainHand; h++)
	h = G->cVR_OffHand;
	for (;;)
	{
		frame.loop ();
		if (!(h <= G->TRUE_))
			break;
		// float bit = VR_FlatGrab_HandBit(h);
		bit = qc::VR_FlatGrab_HandBit (h);
		// if(!(self.vr_flatgrab_hands & bit))
		if (!QI ((float)((int)self->vr_flatgrab_hands & (int)bit)))
		{
			// continue;
			// if(VR_Hand_Kind(self, h) == VR_HOLD_DRAG)
		}
		else
		{
			if (h == G->cVR_OffHand)
			{
				ternary_77503 = self->vr_hold_kind_off;
			}
			else
			{
				ternary_77503 = self->vr_hold_kind_main;
			}
			if (ternary_77503 == G->IID_EMPATHY_SHIELDS_)
			{
				// entity e = VR_Hand_BusyEnt(self, h);
				if (h == G->cVR_OffHand)
				{
					ternary_77505 = self->vr_hold_ent_off.ofs ();
				}
				else
				{
					ternary_77505 = self->vr_hold_ent_main.ofs ();
				}
				e = ternary_77505;
				// if(e == world || e.model == string_null || !VR_FlatGrab_DragHold(e, h, '0 0 0'))
				t0 = e == G->world.ofs ();
				if (!QI (t0))
				{
					t1 = QCPP_SEQ (E (e)->model, G->string_null);
				}
				t0 = t0 || t1;
				if (!QI (t0))
				{
					t1 = !qc::VR_FlatGrab_DragHold (self, Ent (e), h, glm::vec3 (0.0f, 0.0f, 0.0f));
				}
				if (t0 || t1)
				{
					// dprint(sprintf("flat grab: the %s hand loses its hold on the dragged %s\n", VR_FlatGrenade_HandName(h), e == world ? "prop" : e.classname));
					t1 = qc::VR_FlatGrenade_HandName (h).bits ();
					if (e == G->world.ofs ())
					{
						ternary_77506 = qstr::prop.id ();
					}
					else
					{
						ternary_77506 = E (e)->classname.id ();
					}
					bi::dprint (bi::sprintf (qstr::flat_grab_the_s_hand_loses, t1, ternary_77506));
					// VR_FlatGrab_LetGoDrag(h);
					qc::VR_FlatGrab_LetGoDrag (self, h);
				}
				// else if(VR_Carry_Held(self, h) == world)
			}
			else
			{
				I (OFS_RETURN) = qc::VR_Carry_Held (G->self, h).ofs ();
				if (I (OFS_RETURN) == G->world.ofs () && qc::VR_FlatGrab_ReachedFor (self, h) == G->world &&
				    ternary_77503 == 0.0f && !qvr::foegrab::flatHolds (self.ed (), h == G->cVR_OffHand ? 0 : 1) &&
				    !tugs (self, h))
				{
					// self.vr_flatgrab_hands = self.vr_flatgrab_hands - bit;
					t1 = QF (QCPP_ADDRESS (G->self, fld::vr_flatgrab_hands, 222608));
					QCPP_STOREP (QI (t1), QI (self->vr_flatgrab_hands - bit));
				}
				// }
			}
		}
		h = h + 1.0f;
	}
	// if(self.vr_flatgrab_hands != before)
	if (self->vr_flatgrab_hands != before)
	{
		// VR_FlatGrab_SyncStat();
		qc::VR_FlatGrab_SyncStat (self);
	}
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_FlatGrab_HandBit ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_FlatGrab_HandBit (F (OFS_PARM0));
}
void VR_FlatGrab_Held ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_FlatGrab_Held (Ent (I (OFS_PARM0)), F (OFS_PARM1)).ofs ();
}
void VR_FlatGrab_DragHeldBy ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_FlatGrab_DragHeldBy (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), F (OFS_PARM2));
}
void VR_FlatGrab_UsesHoldPose ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_FlatGrab_UsesHoldPose (game::self ());
}
void VR_FlatGrab_Bits ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_FlatGrab_Bits (game::self ());
}
void VR_FlatGrab_SyncStat ()
{
	float* const qg = qcvm->globals;
	qc::VR_FlatGrab_SyncStat (game::self ());
	QCPP_DONEG ();
}
void VR_FlatGrab_NoteThrown ()
{
	float* const qg = qcvm->globals;
	qc::VR_FlatGrab_NoteThrown (game::self (), Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_FlatGrab_CanHandGrab ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_FlatGrab_CanHandGrab (game::self (), F (OFS_PARM0));
}
void VR_FlatGrab_IsEligible ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_FlatGrab_IsEligible (game::self (), Ent (I (OFS_PARM0)));
}
void VR_FlatGrab_Reach ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_FlatGrab_Reach ();
}
void VR_FlatGrab_ReachDist ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_FlatGrab_ReachDist (game::self (), QV (OFS_PARM0), QV (OFS_PARM1));
}
void VR_FlatGrab_RayEntry ()
{
	float* const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_FlatGrab_RayEntry (Ent (I (OFS_PARM0)), QV (OFS_PARM1), QV (OFS_PARM2));
	QSETV (OFS_RETURN, r);
}
void VR_FlatGrab_TargetPoint ()
{
	float* const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_FlatGrab_TargetPoint (Ent (I (OFS_PARM0)), QV (OFS_PARM1), QV (OFS_PARM2));
	QSETV (OFS_RETURN, r);
}
void VR_FlatGrab_FindTarget ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_FlatGrab_FindTarget (game::self (), QV (OFS_PARM0), QV (OFS_PARM1)).ofs ();
}
void VR_FlatGrab_PlaceClear ()
{
	float* const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_FlatGrab_PlaceClear (game::self (),
	                                                Ent (I (OFS_PARM0)),
	                                                QV (OFS_PARM1),
	                                                QV (OFS_PARM2),
	                                                QV (OFS_PARM3),
	                                                F (OFS_PARM4));
	QSETV (OFS_RETURN, r);
}
void VR_FlatGrab_TakeRagdoll ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_FlatGrab_TakeRagdoll (game::self (),
	                                              Ent (I (OFS_PARM0)),
	                                              F (OFS_PARM1),
	                                              F (OFS_PARM2),
	                                              F (OFS_PARM3),
	                                              QV (OFS_PARM4));
}
void VR_FlatGrab_Drags ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_FlatGrab_Drags (Ent (I (OFS_PARM0)));
}
void VR_FlatGrab_DragHold ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_FlatGrab_DragHold (game::self (), Ent (I (OFS_PARM0)), F (OFS_PARM1), QV (OFS_PARM2));
}
void VR_FlatGrab_LetGoDrag ()
{
	float* const qg = qcvm->globals;
	qc::VR_FlatGrab_LetGoDrag (game::self (), F (OFS_PARM0));
	QCPP_DONEG ();
}
void VR_FlatGrab_TakeDrag ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_FlatGrab_TakeDrag (game::self (),
	                                           Ent (I (OFS_PARM0)),
	                                           QV (OFS_PARM1),
	                                           QV (OFS_PARM2),
	                                           F (OFS_PARM3),
	                                           F (OFS_PARM4));
}
void VR_FlatGrab_TakeCarry ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_FlatGrab_TakeCarry (Ent (I (OFS_PARM0)), QV (OFS_PARM1), QV (OFS_PARM2), F (OFS_PARM3), F (OFS_PARM4));
}
void VR_FlatGrab_TakeHandTouch ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_FlatGrab_TakeHandTouch (Ent (I (OFS_PARM0)), F (OFS_PARM1), F (OFS_PARM2));
}
void VR_FlatGrab_TryGrab ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_FlatGrab_TryGrab ();
}
void VR_FlatGrab_ReleaseHeld ()
{
	float* const qg = qcvm->globals;
	qc::VR_FlatGrab_ReleaseHeld (game::self (), Ent (I (OFS_PARM0)), QV (OFS_PARM1));
	QCPP_DONEG ();
}
void VR_FlatGrab_ReleaseAll ()
{
	float* const qg = qcvm->globals;
	qc::VR_FlatGrab_ReleaseAll ();
	QCPP_DONEG ();
}
void VR_FlatGrab_CatchTry ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_FlatGrab_CatchTry ();
}
void VR_FlatGrab_CatchOpen ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_FlatGrab_CatchOpen ();
}
void VR_FlatGrab_Toggle ()
{
	float* const qg = qcvm->globals;
	qc::VR_FlatGrab_Toggle ();
	QCPP_DONEG ();
}
void VR_FlatGrab_HoldStart ()
{
	float* const qg = qcvm->globals;
	qc::VR_FlatGrab_HoldStart ();
	QCPP_DONEG ();
}
void VR_FlatGrab_HoldEnd ()
{
	float* const qg = qcvm->globals;
	qc::VR_FlatGrab_HoldEnd ();
	QCPP_DONEG ();
}
void VR_FlatGrab_Frame ()
{
	float* const qg = qcvm->globals;
	qc::VR_FlatGrab_Frame ();
	QCPP_DONEG ();
}
} // namespace qct
