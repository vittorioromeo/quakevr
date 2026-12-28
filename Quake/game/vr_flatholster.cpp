// vr_flatholster.cpp -- the game code of QuakeC's vr_flatholster.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/vr.h"
#include "decls/frikbot.h"
#include "decls/items.h"
#include "decls/vr_ad.h"
#include "decls/vr_carry.h"
#include "decls/vr_reload.h"
#include "decls/vr_util.h"
#include "decls/vr_wpnholster.h"
#include "decls/weapons.h"
#include "gview/vr_flatholster.h"
#include "game_fields.h"
#include "game_ent.h"
#include "vr/vr_weapon_ids.h"

namespace
{
namespace fld
{
#ifdef QVR_TESTS // (VR_FlatHolster_TestPickup's)
#endif
} // namespace fld
namespace qb
{
#ifdef QVR_TESTS // (VR_FlatHolster_TestPickup's)
#endif
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_FlatHolsters = 3148;
constexpr int VR_FlatHolster_Hotspot = 3149;
constexpr int VR_FlatHolster_Swap = 3150;
constexpr int VR_FlatHolster_Drop = 3151;
constexpr int VR_FlatHolster_Set = 3152;
constexpr int VR_FlatHolster_SwapHolsters = 3153;
constexpr int VR_FlatHolster_Pair = 3154;
constexpr int VR_FlatHolster_Unload = 3155;
constexpr int VR_FlatHolster_From = 3156;
constexpr int VR_FlatHolster_Remember = 3157;
constexpr int VR_FlatHolster_FreeFor = 3158;
constexpr int VR_FlatHolster_KeyHandOk = 3159;
constexpr int VR_FlatHolster_Cycle = 3160;
constexpr int VR_FlatHolster_DrawInto = 3161;
constexpr int VR_FlatHolster_Put = 3162;
constexpr int VR_Wheel_Pick = 3163;
constexpr int VR_FlatHolster_Impulses = 3164;
constexpr int VR_FlatHolster_TestPickup = 3165;
} // namespace fnum
using game::Ent;
namespace bi = game::bi;
} // namespace

namespace qc
{

// vr_flatholster.qc:35
float VR_FlatHolsters (Ent p)
{
	QCPP_FN (VR_FlatHolsters);
	// return VR_FlatPlay(p) && clientpref(p, cvarh_vr_flat_holsters) != 0;
	return qc::VR_FlatPlay (p) && (bi::clientpref (p, G->cvarh_vr_flat_holsters) != 0.0f);
}

// vr_flatholster.qc:41
float VR_FlatHolster_Hotspot (float i)
{
	QCPP_FN (VR_FlatHolster_Hotspot);
	if (i == 0.0f)
	{
		return qk::QVR_HS_LEFT_SHOULDER_HOLSTER;
	}
	if (i == 1.0f)
	{
		return qk::QVR_HS_RIGHT_SHOULDER_HOLSTER;
	}
	if (i == 2.0f)
	{
		return qk::QVR_HS_LEFT_HIP_HOLSTER;
	}
	if (i == 3.0f)
	{
		return qk::QVR_HS_RIGHT_HIP_HOLSTER;
	}
	if (i == 4.0f)
	{
		return qk::QVR_HS_LEFT_UPPER_HOLSTER;
	}
	return qk::QVR_HS_RIGHT_UPPER_HOLSTER;
}

// vr_flatholster.qc:57
void VR_FlatHolster_Swap (float hs, float hand)
{
	QCPP_FN (VR_FlatHolster_Swap);
	const Ent self = game::self ();
	// (grenhold: an unarmed hand grenade back in the pouch first; armed: refused)
	if (!QI (qc::VR_HandGrenade_Stow (hand)))
	{
		return;
	}
	float hw = qc::getHolsterWeapon (self, hs);
	float empty = ((self->weapon * (hand != qk::cVR_OffHand)) + (self->weapon2 * (hand == qk::cVR_OffHand))) == 0.0f;
	int t90 = qc::VR_Carry_Held (G->self, hand).ofs ();
	if (t90 != G->world.ofs ())
	{
		// stowed as the headset stows it let go at a holster (VR_Hand_StowAt); refused only what it won't stow
		if (qc::VR_Hand_StowAt (self, hand, Ent (t90)))
		{
			return;
		}
		qc::sprint (G->self, QS ("That hand carries something: drop it first.\n"));
		bi::dprint (bi::sprintf (QS ("flat holsters: holster %g, hand %g: the hand carries something\n"), hs, hand));
		return;
	}
	if (empty && (hw == WID_FIST))
	{
		bi::dprint (bi::sprintf (QS ("flat holsters: holster %g, hand %g: both empty\n"), hs, hand));
		return;
	}
	float wid = (self->weapon * (hand != qk::cVR_OffHand)) + (self->weapon2 * (hand == qk::cVR_OffHand));
	float wfl = (self->weaponflags * (hand != qk::cVR_OffHand)) + (self->weaponflags2 * (hand == qk::cVR_OffHand));
	if (!empty && !qc::WeaponIdToHolsterable (wid, wfl))
	{
		qc::VRHolsterRefused (G->self, hand, hs, wid, wfl);
		return;
	}
	int inst = qc::VRGetEntWeaponInst (G->self, hand).ofs ();
	qc::VRHandStopFiring (G->self, hand);
	if (!QI (empty))
	{
		// (its record kept: `inst`, into the holster below)
		qc::VRSetHandEmpty (G->self, hand);
	}
	if (hw != WID_FIST)
	{
		// (the holster empty, its record in the hand)
		qc::VRDrawHolsterWeapon (self, G->self, hand, hs);
	}
	if (!QI (empty))
	{
		qc::VRPutWeaponInHolster (self, G->self, hand, hs, wid, wfl, Ent (inst));
	}
	qc::W_SetCurrentAmmoFor (self, hand);
	G->vr_flatholster_swaps = G->vr_flatholster_swaps + 1.0f;
	float t17 = (self->weapon * (hand != qk::cVR_OffHand)) + (self->weapon2 * (hand == qk::cVR_OffHand));
	bi::dprint (bi::sprintf (QS ("flat holsters: holster %g <-> hand %g: hand now %g, holster now %g\n"),
	                         hs,
	                         hand,
	                         t17,
	                         qc::getHolsterWeapon (self, hs)));
}

// vr_flatholster.qc:105
void VR_FlatHolster_Drop (Ent self, float hs)
{
	QCPP_FN (VR_FlatHolster_Drop);
	float wid = qc::getHolsterWeapon (self, hs);
	if (wid == WID_FIST)
	{
		bi::dprint (bi::sprintf (QS ("flat holsters: holster %g: empty, nothing dropped\n"), hs));
		return;
	}
	float wfl = qc::getHolsterWeaponFlags (self, hs);
	int inst = qc::VRGetEntHolsterWeaponInst (self, hs).ofs ();
	bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * self->v_angle.y);
	glm::vec3 v0 = self->origin;
	glm::vec3 org = (v0 + (G->v_forward * bi::clientpref (self, G->cvarh_vr_flat_holster_drop_ahead))) +
	                glm::vec3 (0.0f, 0.0f, 8.0f);
	bi::traceline (self->origin + glm::vec3 (0.0f, 0.0f, 8.0f), org, 1.0f, self);
	// (short of a wall)
	org = G->trace_endpos - (G->v_forward * 4.0f);
	// v_forward * 60 + '0 0 60' + self.velocity * 0.5, '0 0 0', FALSE /* disappear on hit ./, FALSE /* deal damage ./, 0);
	F (54559) = 0.0f;
	F (54562) = 0.0f;
	F (54605) = 0.0f;
	int thrown = QCALLI (qc::CreateThrownWeapon,
	                     self,
	                     wid,
	                     wfl,
	                     inst,
	                     org,
	                     glm::vec3 (0.0f, 1.0f, 0.0f) * (self->v_angle.y + 90.0f),
	                     ((G->v_forward * 60.0f) + glm::vec3 (0.0f, 0.0f, 60.0f)) + (self->velocity * 0.5f),
	                     glm::vec3 (0.0f, 0.0f, 0.0f));
	if (thrown != G->world.ofs ())
	{
		Ent (thrown).set (&qfields::vr_wpn_from, self);
		Ent (thrown).set (&qfields::vr_rigid, 1.0f);
		float gravityScale = qc::VR_Throw_GravityScale ();
		if (gravityScale != 0.0f)
		{
			Ent (thrown).set (&qfields::gravity, gravityScale);
		}
	}
	qc::setHolsterWeapon (self, hs, WID_FIST);
	// setHolsterWeaponModel(hs, WeaponIdToModel(WID_FIST, 0 /* weaponflags ./));
	qc::setHolsterWeaponModel (self, hs, game::Str (QI (qc::WeaponIdToModel (0.0f, 0.0f).bits ())));
	qc::setHolsterWeaponFlags (self, hs, 0.0f);
	qc::VRSetEntHolsterWeaponInst (self, hs, G->world);
	qc::VR_SoundVaried (self, qk::CHAN_ITEM, QS ("weapons/holster0.wav"), 1.0f, qk::ATTN_NORM);
	G->vr_flatholster_drops = G->vr_flatholster_drops + 1.0f;
	bi::dprint (bi::sprintf (QS ("flat holsters: holster %g: weapon %g dropped\n"), hs, wid));
}

// vr_flatholster.qc:141
void VR_FlatHolster_Set (Ent self, float hs, float wid, float wfl, Ent inst)
{
	QCPP_FN (VR_FlatHolster_Set);
	int ternary;
	qc::setHolsterWeapon (self, hs, wid);
	// setHolsterWeaponModel(hs, wid == WID_FIST ? WeaponIdToModel(WID_FIST, 0 /* weaponflags ./) : AD_WeaponModel(wid, wfl, inst));
	if (wid == 0.0f)
	{
		float t0 = qc::WeaponIdToModel (0.0f, 0.0f).bits ();
		ternary = QI (t0);
	}
	else
	{
		ternary = qc::AD_WeaponModel (wid, wfl, inst).id ();
	}
	qc::setHolsterWeaponModel (self, hs, game::Str (ternary));
	qc::setHolsterWeaponFlags (self, hs, wid == WID_FIST ? 0.0f : wfl);
	qc::VRSetEntHolsterWeaponInst (self, hs, Ent (wid == WID_FIST ? G->world.ofs () : inst.ofs ()));
}

// vr_flatholster.qc:153
void VR_FlatHolster_SwapHolsters (Ent self, float a, float b)
{
	QCPP_FN (VR_FlatHolster_SwapHolsters);
	float hsA = qc::VR_FlatHolster_Hotspot (a);
	float hsB = qc::VR_FlatHolster_Hotspot (b);
	float widA = qc::getHolsterWeapon (self, hsA);
	float widB = qc::getHolsterWeapon (self, hsB);
	if (a == b || ((widA == WID_FIST) && (widB == WID_FIST)))
	{
		bi::dprint (bi::sprintf (QS ("flat holsters: holsters %g, %g: nothing to move\n"), a, b));
		return;
	}
	float flA = qc::getHolsterWeaponFlags (self, hsA);
	float flB = qc::getHolsterWeaponFlags (self, hsB);
	int instA = qc::VRGetEntHolsterWeaponInst (self, hsA).ofs ();
	int instB = qc::VRGetEntHolsterWeaponInst (self, hsB).ofs ();
	qc::VR_FlatHolster_Set (self, hsA, widB, flB, Ent (instB));
	qc::VR_FlatHolster_Set (self, hsB, widA, flA, Ent (instA));
	qc::VR_SoundVaried (self, qk::CHAN_ITEM, QS ("weapons/holster1.wav"), 1.0f, qk::ATTN_NORM);
	G->vr_flatholster_swaps = G->vr_flatholster_swaps + 1.0f;
	float t0 = qc::getHolsterWeapon (self, hsA);
	bi::dprint (bi::sprintf (QS ("flat holsters: holster %g <-> holster %g: now %g and %g\n"),
	                         a,
	                         b,
	                         t0,
	                         qc::getHolsterWeapon (self, hsB)));
}

// vr_flatholster.qc:179
float VR_FlatHolster_Pair (float k)
{
	QCPP_FN (VR_FlatHolster_Pair);
	float n = 0.0f;
	float a = 0.0f;
	while (frame.turn () && (a < 5.0f))
	{
		float b = a + 1.0f;
		while (frame.turn () && (b < 6.0f))
		{
			if (n == k)
			{
				G->vr_flatholster_pa = a;
				G->vr_flatholster_pb = b;
				return 1.0f;
			}
			n = n + 1.0f;
			b = b + 1.0f;
		}
		a = a + 1.0f;
	}
	return 0.0f;
}

// vr_flatholster.qc:204
void VR_FlatHolster_Unload (float xHand)
{
	QCPP_FN (VR_FlatHolster_Unload);
	const Ent self = game::self ();
	int g_ = qc::VR_Carry_Held (G->self, xHand).ofs ();
	if ((g_ != G->world.ofs ()) && E (g_)->vr_hgren)
	{
		bi::dprint (bi::sprintf (QS ("flat holsters: UNLOAD hand %g: its grenade %s\n"),
		                         xHand,
		                         qc::VR_HandGrenade_Stow (xHand) != 0.0f ? QS ("put back in the pouch").id ()
		                                                                 : QS ("not put back").id ()));
		return;
	}
	float clip = qc::VR_FlatReload_Unloadable (self, xHand);
	if (clip <= 0.0f || qc::VR_FlatReload_Busy (G->self, xHand))
	{
		bi::dprint (bi::sprintf (QS ("flat holsters: UNLOAD hand %g: nothing to unload (clip %g, reloading %g)\n"),
		                         xHand,
		                         clip,
		                         qc::VR_FlatReload_Busy (G->self, xHand)));
		return;
	}
	float wid = (self->weapon * (xHand != qk::cVR_OffHand)) + (self->weapon2 * (xHand == qk::cVR_OffHand));
	float n = qc::VR_FlatReload_ClipBack (self,
	                                      xHand,
	                                      wid,
	                                      (self->weaponflags * (xHand != qk::cVR_OffHand)) +
	                                          (self->weaponflags2 * (xHand == qk::cVR_OffHand)),
	                                      1.0f);
	if (n <= 0.0f)
	{
		// (full up of that ammo: the rounds stay in the gun)
		qc::VR_Carry_FullCue (self, xHand, G->self);
		bi::dprint (bi::sprintf (QS ("flat holsters: UNLOAD hand %g: the reserve is full, %g rounds stay in weapon %g\n"),
		                         xHand,
		                         clip,
		                         wid));
		return;
	}
	if (qc::VRGetEntWeaponClip (G->self, xHand) <= 0.0f)
	{
		// (no auto reload of it)
		if (xHand == qk::cVR_MainHand)
		{
			self.set (&qfields::vr_flatrl_unl1, wid);
		}
		else
		{
			self.set (&qfields::vr_flatrl_unl0, wid);
		}
	}
	qc::VRHandStopFiring (G->self, xHand);
	qc::VR_Reload_AmmoChanged (G->self);
	qc::W_SetCurrentAmmoFor (self, xHand);
	float vol = qbi::min_ (1.0f, qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_flat_unload_volume)));
	if (vol > 0.0f)
	{
		qc::sound (G->self,
		           (qk::CHAN_HAND * (xHand != qk::cVR_OffHand)) + (qk::CHAN_HAND2 * (xHand == qk::cVR_OffHand)),
		           QS ("vr/reload_pouch.wav"),
		           vol,
		           qk::ATTN_NORM);
	}
	G->vr_flatholster_unloads = G->vr_flatholster_unloads + n;
	bi::dprint (bi::sprintf (QS ("flat holsters: UNLOAD hand %g: %g of %g rounds of weapon %g back into the reserve\n"),
	                         xHand,
	                         n,
	                         clip,
	                         wid));
}

// vr_flatholster.qc:260
float VR_FlatHolster_From (Ent self, float xHand)
{
	QCPP_FN (VR_FlatHolster_From);
	float s = xHand == qk::cVR_MainHand ? self->vr_flatcyc_slot1 : self->vr_flatcyc_slot0;
	int inst = xHand == qk::cVR_MainHand ? self->vr_flatcyc_inst1.ofs () : self->vr_flatcyc_inst0.ofs ();
	if (((s <= 0.0f) || (inst == G->world.ofs ()) ||
	     (((self->weapon * (xHand != qk::cVR_OffHand)) + (self->weapon2 * float (xHand == qk::cVR_OffHand))) == 0.0f)) ||
	    qc::VRGetEntWeaponInst (self, xHand).ofs () != inst)
	{
		return -1.0f;
	}
	return s - 1.0f;
}

// vr_flatholster.qc:271
void VR_FlatHolster_Remember (Ent self, float xHand, float i)
{
	QCPP_FN (VR_FlatHolster_Remember);
	int inst = G->world.ofs ();
	if (i >= 0.0f)
	{
		inst = qc::VRGetEntWeaponInst (self, xHand).ofs ();
	}
	if (xHand == qk::cVR_MainHand)
	{
		self.set (&qfields::vr_flatcyc_slot1, i + 1.0f);
		self.set (&qfields::vr_flatcyc_inst1, Ent (inst));
		return;
	}
	self.set (&qfields::vr_flatcyc_slot0, i + 1.0f);
	self.set (&qfields::vr_flatcyc_inst0, Ent (inst));
}

// vr_flatholster.qc:293
float VR_FlatHolster_FreeFor (Ent self, float xHand, float prefer, float vacant)
{
	QCPP_FN (VR_FlatHolster_FreeFor);
	if ((prefer >= 0.0f) &&
	    (prefer == vacant || qc::getHolsterWeapon (self, qc::VR_FlatHolster_Hotspot (prefer)) == WID_FIST))
	{
		return prefer;
	}
	float k = 0.0f;
	while (frame.turn () && (k < 6.0f))
	{
		// 0 the hip, 1 the chest, 2 the shoulder
		float row = k - (qbi::floor (k / 3.0f) * 3.0f);
		// 0 the left (even holsters), 1 the right
		float side = 1.0f;
		if ((k < 3.0f) == float (xHand == qk::cVR_OffHand))
		{
			side = 0.0f;
		}
		float i = side;
		if (row == 0.0f)
		{
			i = 2.0f + side;
		}
		else if (row == 1.0f)
		{
			i = 4.0f + side;
		}
		if ((i == vacant) || (qc::getHolsterWeapon (self, qc::VR_FlatHolster_Hotspot (i)) == WID_FIST))
		{
			return i;
		}
		k = k + 1.0f;
	}
	return -1.0f;
}

// vr_flatholster.qc:325
float VR_FlatHolster_KeyHandOk (float xHand)
{
	QCPP_FN (VR_FlatHolster_KeyHandOk);
	// (grenhold: an unarmed hand grenade back in the pouch first; armed: refused)
	if (!QI (qc::VR_HandGrenade_Stow (xHand)))
	{
		return 0.0f;
	}
	int t90 = qc::VR_Carry_Held (G->self, xHand).ofs ();
	if (t90 != G->world.ofs ())
	{
		// stowed (VR_Hand_StowAt): the key's work done
		if (qc::VR_Hand_StowAt (G->self, xHand, Ent (t90)))
		{
			return 0.0f;
		}
		qc::sprint (G->self, QS ("That hand carries something: drop it first.\n"));
		return 0.0f;
	}
	return 1.0f;
}

// vr_flatholster.qc:345
void VR_FlatHolster_Cycle (float xHand)
{
	QCPP_FN (VR_FlatHolster_Cycle);
	const Ent self = game::self ();
	if (!QI (qc::VR_FlatHolster_KeyHandOk (xHand)))
	{
		return;
	}
	float empty = ((self->weapon * (xHand != qk::cVR_OffHand)) + (self->weapon2 * (xHand == qk::cVR_OffHand))) == 0.0f;
	float from = qc::VR_FlatHolster_From (self, xHand);
	float next = -1.0f;
	float i = from + 1.0f;
	while (frame.turn () && (i < 6.0f) && (next < 0.0f))
	{
		if (qc::getHolsterWeapon (self, qc::VR_FlatHolster_Hotspot (i)) != WID_FIST)
		{
			next = i;
		}
		i = i + 1.0f;
	}
	if (empty && (next < 0.0f))
	{
		qc::sprint (G->self, QS ("No weapon in the holsters.\n"));
		bi::dprint (bi::sprintf (QS ("flat holsters: cycle hand %g: nothing holstered\n"), xHand));
		return;
	}
	if (qc::VR_FlatHolster_DrawInto (xHand, next) != 0.0f)
	{
		G->vr_flatholster_cycles = G->vr_flatholster_cycles + 1.0f;
	}
}

// vr_flatholster.qc:378
float VR_FlatHolster_DrawInto (float xHand, float next)
{
	QCPP_FN (VR_FlatHolster_DrawInto);
	const Ent self = game::self ();
	float empty = ((self->weapon * (xHand != qk::cVR_OffHand)) + (self->weapon2 * (xHand == qk::cVR_OffHand))) == 0.0f;
	if (empty && (next < 0.0f))
	{
		return 0.0f;
	}
	float from = qc::VR_FlatHolster_From (self, xHand);
	float wid = (self->weapon * (xHand != qk::cVR_OffHand)) + (self->weapon2 * (xHand == qk::cVR_OffHand));
	float wfl = (self->weaponflags * (xHand != qk::cVR_OffHand)) + (self->weaponflags2 * (xHand == qk::cVR_OffHand));
	float to = -1.0f;
	if (!QI (empty))
	{
		if (!QI (qc::WeaponIdToHolsterable (wid, wfl)))
		{
			float t90 = qc::VR_FlatHolster_Hotspot (qbi::max_ (0.0f, next));
			qc::VRHolsterRefused (G->self, xHand, t90, wid, wfl);
			return 0.0f;
		}
		to = qc::VR_FlatHolster_FreeFor (self, xHand, from, next);
		if (to < 0.0f)
		{
			I (OFS_RETURN) = qc::WeaponNameOf (wid, wfl).id ();
			bi::sprintf (QS ("No free holster for the %s.\n"), F (OFS_RETURN));
			qc::sprint (G->self, game::Str (QI (F (OFS_RETURN))));
			bi::dprint (bi::sprintf (QS ("flat holsters: cycle hand %g: no free holster for weapon %g\n"), xHand, wid));
			return 0.0f;
		}
	}
	int inst = qc::VRGetEntWeaponInst (G->self, xHand).ofs ();
	qc::VRHandStopFiring (G->self, xHand);
	if (!QI (empty))
	{
		// (its record kept: `inst`, into the holster below)
		qc::VRSetHandEmpty (G->self, xHand);
	}
	if (next >= 0.0f)
	{
		float t91 = qc::VR_FlatHolster_Hotspot (next);
		qc::VRDrawHolsterWeapon (self, G->self, xHand, t91);
	}
	if (!QI (empty))
	{
		float t92 = qc::VR_FlatHolster_Hotspot (to);
		qc::VRPutWeaponInHolster (self, G->self, xHand, t92, wid, wfl, Ent (inst));
	}
	qc::W_SetCurrentAmmoFor (self, xHand);
	qc::VR_FlatHolster_Remember (self, xHand, next);
	bi::dprint (
	    bi::sprintf (QS ("flat holsters: cycle hand %g: holster %g drawn, weapon %g into holster %g: hand now %g\n"),
	                 xHand,
	                 next,
	                 wid,
	                 to,
	                 (self->weapon * (xHand != qk::cVR_OffHand)) + (self->weapon2 * (xHand == qk::cVR_OffHand))));
	return 1.0f;
}

// vr_flatholster.qc:427
void VR_FlatHolster_Put (float xHand)
{
	QCPP_FN (VR_FlatHolster_Put);
	const Ent self = game::self ();
	if (!QI (qc::VR_FlatHolster_KeyHandOk (xHand)))
	{
		return;
	}
	if ((((self->weapon * (xHand != qk::cVR_OffHand)) + (self->weapon2 * (xHand == qk::cVR_OffHand))) == 0.0f) != 0.0f)
	{
		bi::dprint (bi::sprintf (QS ("flat holsters: holster hand %g: empty\n"), xHand));
		return;
	}
	float wid = (self->weapon * (xHand != qk::cVR_OffHand)) + (self->weapon2 * (xHand == qk::cVR_OffHand));
	float wfl = (self->weaponflags * (xHand != qk::cVR_OffHand)) + (self->weaponflags2 * (xHand == qk::cVR_OffHand));
	if (!QI (qc::WeaponIdToHolsterable (wid, wfl)))
	{
		float t90 = qc::VR_FlatHolster_Hotspot (0.0f);
		qc::VRHolsterRefused (G->self, xHand, t90, wid, wfl);
		return;
	}
	float to = qc::VR_FlatHolster_FreeFor (self, xHand, qc::VR_FlatHolster_From (self, xHand), -1.0f);
	if (to < 0.0f)
	{
		I (OFS_RETURN) = qc::WeaponNameOf (wid, wfl).id ();
		bi::sprintf (QS ("No free holster for the %s.\n"), F (OFS_RETURN));
		qc::sprint (G->self, game::Str (QI (F (OFS_RETURN))));
		bi::dprint (bi::sprintf (QS ("flat holsters: holster hand %g: no free holster for weapon %g\n"), xHand, wid));
		return;
	}
	qc::VRHandStopFiring (G->self, xHand);
	float t91 = qc::VR_FlatHolster_Hotspot (to);
	qc::VRHolsterHandWeapon (self, G->self, xHand, t91);
	qc::VR_FlatHolster_Remember (self, xHand, -1.0f);
	G->vr_flatholster_puts = G->vr_flatholster_puts + 1.0f;
	bi::dprint (bi::sprintf (QS ("flat holsters: holster hand %g: weapon %g into holster %g\n"), xHand, wid, to));
}

// vr_flatholster.qc:481
void VR_Wheel_Pick (float xHand, float slot)
{
	QCPP_FN (VR_Wheel_Pick);
	const Ent self = game::self ();
	if (self->health <= 0.0f)
	{
		return;
	}
	if ((slot == qk::VR_WHEEL_GRENADE) || (slot == qk::VR_WHEEL_MULTIGRENADE))
	{
		qc::VR_Wheel_Grenade (xHand, float (slot == qk::VR_WHEEL_MULTIGRENADE));
		return;
	}
	if (slot == qk::VR_WHEEL_DROP)
	{
		float dropped = qc::VR_Forcegrab_FlatDropHand (xHand);
		G->vr_flatholster_drops = G->vr_flatholster_drops + dropped;
		bi::dprint (bi::sprintf (QS ("weapon wheel: hand %g, DROP: %s\n"),
		                         xHand,
		                         dropped != 0.0f ? QS ("dropped").id () : QS ("nothing held").id ()));
		return;
	}
	if (slot == qk::VR_WHEEL_UNLOAD)
	{
		qc::VR_FlatHolster_Unload (xHand);
		return;
	}
	if (slot == qk::VR_WHEEL_FLIP)
	{
		bi::dprint (bi::sprintf (QS ("weapon wheel: hand %g, FLIP GRIP\n"), xHand));
		qc::VR_RevGrip_Flip (self, xHand);
		return;
	}
	if (!QI (qc::VR_FlatHolster_KeyHandOk (xHand)))
	{
		return;
	}
	float was = (self->weapon * (xHand != qk::cVR_OffHand)) + (self->weapon2 * (xHand == qk::cVR_OffHand));
	float hs = qc::VR_FlatHolster_Hotspot (qbi::max_ (0.0f, slot));
	float held = qc::getHolsterWeapon (self, hs);
	float empty = ((self->weapon * (xHand != qk::cVR_OffHand)) + (self->weapon2 * (xHand == qk::cVR_OffHand))) == 0.0f;
	if (slot < 0.0f)
	{
		qc::VR_FlatHolster_Put (xHand);
	}
	else if (held == WID_FIST)
	{
		if (!QI (empty))
		{
			float wid = (self->weapon * (xHand != qk::cVR_OffHand)) + (self->weapon2 * (xHand == qk::cVR_OffHand));
			float wfl = (self->weaponflags * (xHand != qk::cVR_OffHand)) +
			            (self->weaponflags2 * (xHand == qk::cVR_OffHand));
			if (!QI (qc::WeaponIdToHolsterable (wid, wfl)))
			{
				qc::VRHolsterRefused (G->self, xHand, hs, wid, wfl);
				return;
			}
			qc::VRHandStopFiring (G->self, xHand);
			qc::VRHolsterHandWeapon (self, G->self, xHand, hs);
			qc::VR_FlatHolster_Remember (self, xHand, -1.0f);
		}
	}
	else
	{
		qc::VR_FlatHolster_DrawInto (xHand, slot);
	}
	if (!(((self->weapon * (xHand != qk::cVR_OffHand)) + (self->weapon2 * (xHand == qk::cVR_OffHand))) == 0.0f))
	{
		qc::VR_Scene_HoldGiven (G->self, xHand);
	}
	float t34 = (self->weapon * (xHand != qk::cVR_OffHand)) + (self->weapon2 * (xHand == qk::cVR_OffHand));
	bi::dprint (bi::sprintf (QS ("weapon wheel: hand %g, holster %g: weapon %g -> %g, the holster %g -> %g\n"),
	                         xHand,
	                         slot,
	                         was,
	                         t34,
	                         held,
	                         qc::getHolsterWeapon (self, hs)));
}

// vr_flatholster.qc:576
float VR_FlatHolster_Impulses ()
{
	QCPP_FN (VR_FlatHolster_Impulses);
	const Ent self = game::self ();
	float imp, ternary, ternary_77501, ternary_77502, ternary_77503, droppedOff, droppedMain, hand, ternary_77507, i, b,
	    hs, ternary_77511, t0, t1;
	imp = self->impulse;
	t1 = imp <= 79.0f;
	t0 = (imp >= 60.0f) && t1;
	if (!QI (t0))
	{
		t1 = (imp >= 81.0f) && (imp <= 89.0f);
	}
	t0 = (t0 || t1) || ((imp >= 24.0f) && (imp <= 38.0f));
	if (QI (t0))
	{
		F (OFS_RETURN) = qc::VR_FlatPlay (G->self);
	}
	if (t0 && F (OFS_RETURN))
	{
		self.set (&qfields::impulse, 0.0f);
		if (self->health <= 0.0f)
		{
			return 1.0f;
		}
		if (imp >= 86.0f)
		{
			G->vr_flatholster_keys = G->vr_flatholster_keys + 1.0f;
			t0 = qc::VR_FlatHolsters (G->self);
			if (!QI (t0))
			{
				bi::dprint (bi::sprintf (QS ("flat holsters: impulse %g: the holsters are off\n"), imp));
				return 1.0f;
			}
			if (imp <= 87.0f)
			{
				if (imp == 86.0f)
				{
					ternary = qk::cVR_OffHand;
				}
				else
				{
					ternary = qk::cVR_MainHand;
				}
				qc::VR_FlatHolster_Cycle (ternary);
				return 1.0f;
			}
			if (imp == 88.0f)
			{
				ternary_77501 = qk::cVR_OffHand;
			}
			else
			{
				ternary_77501 = qk::cVR_MainHand;
			}
			qc::VR_FlatHolster_Put (ternary_77501);
			return 1.0f;
		}
		if (imp <= 38.0f)
		{
			t0 = qc::VR_FlatHolster_Pair (imp - 24.0f) != 0.0f;
			if (QI (t0))
			{
				qc::VR_FlatHolster_SwapHolsters (self, G->vr_flatholster_pa, G->vr_flatholster_pb);
			}
			return 1.0f;
		}
		if ((imp == 84.0f) || (imp == 85.0f))
		{
			// FLIP GRIP: as the eject button's flip (vr_revgrip.qc)
			if (imp == 84.0f)
			{
				ternary_77502 = qk::cVR_OffHand;
			}
			else
			{
				ternary_77502 = qk::cVR_MainHand;
			}
			qc::VR_RevGrip_Flip (self, ternary_77502);
			return 1.0f;
		}
		if ((imp == 82.0f) || (imp == 83.0f))
		{
			if (imp == 82.0f)
			{
				ternary_77503 = qk::cVR_OffHand;
			}
			else
			{
				ternary_77503 = qk::cVR_MainHand;
			}
			qc::VR_FlatHolster_Unload (ternary_77503);
			return 1.0f;
		}
		if (imp == 81.0f)
		{
			droppedOff = qc::VR_Forcegrab_FlatDropHand (qk::cVR_OffHand);
			droppedMain = qc::VR_Forcegrab_FlatDropHand (qk::cVR_MainHand);
			G->vr_flatholster_drops = G->vr_flatholster_drops + (droppedOff + droppedMain);
			bi::dprint (bi::sprintf (QS ("flat holsters: DROP BOTH: off hand %g, main hand %g\n"), droppedOff, droppedMain));
			return 1.0f;
		}
		if ((imp == 78.0f) || (imp == 79.0f))
		{
			if (imp == 78.0f)
			{
				ternary_77507 = qk::cVR_OffHand;
			}
			else
			{
				ternary_77507 = qk::cVR_MainHand;
			}
			hand = ternary_77507;
			t0 = qc::VR_Forcegrab_FlatDropHand (hand) != 0.0f;
			if (QI (t0))
			{
				G->vr_flatholster_drops = G->vr_flatholster_drops + 1.0f;
			}
			return 1.0f;
		}
		i = qbi::floor ((imp - 60.0f) / 3.0f);
		b = (imp - 60.0f) - (i * 3.0f);
		hs = qc::VR_FlatHolster_Hotspot (i);
		if (b == 1.0f)
		{
			qc::VR_FlatHolster_Drop (self, hs);
			return 1.0f;
		}
		// VR_FlatHolster_Swap(hs, b == 0 ? cVR_OffHand : cVR_MainHand);
		if (b == 0.0f)
		{
			ternary_77511 = 0.0f;
		}
		else
		{
			ternary_77511 = qk::cVR_MainHand;
		}
		qc::VR_FlatHolster_Swap (hs, ternary_77511);
		return 1.0f;
	}
#ifdef QVR_TESTS
	t0 = (imp == 80.0f) && (!G->deathmatch);
	if (t0 && (!G->coop))
	{
		self.set (&qfields::impulse, 0.0f);
		qc::VR_FlatHolster_TestPickup ();
		return 1.0f;
	}
#endif
	t0 = qc::VR_FlatHolsters (G->self);
	t1 = t0 != 0.0f;
	if (QI (t1))
	{
		t1 = (imp >= 1.0f) && (imp <= 8.0f);
		t1 = t1 || (imp == 10.0f);
		t1 = t1 || (imp == 12.0f);
		t1 = t1 || (imp == 15.0f);
		t1 = t1 || (imp == 16.0f);
		t1 = t1 || (imp == 225.0f);
		t1 = t1 || (imp == 226.0f);
	}
	if (t0 && t1)
	{
		self.set (&qfields::impulse, 0.0f);
		G->vr_flatholster_blocked = G->vr_flatholster_blocked + 1.0f;
		bi::dprint (
		    bi::sprintf (QS ("flat holsters: impulse %g does nothing (the holster menu: the wheel's button)\n"), imp));
		return 1.0f;
	}
	return 0.0f;
}

#ifdef QVR_TESTS
// vr_flatholster.qc:676
void VR_FlatHolster_TestPickup ()
{
	QCPP_FN (VR_FlatHolster_TestPickup);
	int p = G->self.ofs ();
	int e = bi::spawn ().ofs ();
	Ent (e).set (&qfields::classname, QS ("weapon_supershotgun"));
	bi::setorigin (Ent (e), E (p)->origin);
	int oself = G->self.ofs ();
	G->self = Ent (e);
	qc::weapon_supershotgun (game::self ());
	G->self = Ent (oself);
	// float wasMain = VRGetEntWeapon(p, cVR_MainHand), wasOff = VRGetEntWeapon(p, cVR_OffHand);
	float wasMain = E (p)->weapon + (E (p)->weapon2 * 0.0f);
	float wasOff = (E (p)->weapon * 0.0f) + E (p)->weapon2;
	float oldHand = E (p)->touchinghand;
	Ent (p).set (&qfields::touchinghand, qk::cVR_FakeHand);
	G->other = Ent (p);
	G->self = Ent (e);
	if (E (e)->touch)
	{
		QCALLD (E (e)->touch);
	}
	G->self = Ent (oself);
	Ent (p).set (&qfields::touchinghand, oldHand);
	// float taken = e.model == string_null || VRGetEntWeapon(p, cVR_MainHand) != wasMain || VRGetEntWeapon(p, cVR_OffHand) != wasOff;
	float taken = QCPP_SEQ (E (e)->model, G->string_null) || ((E (p)->weapon + (E (p)->weapon2 * 0.0f)) != wasMain) ||
	              (((E (p)->weapon * 0.0f) + E (p)->weapon2) != wasOff);
	G->vr_flatholster_pickup_left = taken != 0.0f ? 2.0f : 1.0f;
	bi::bprint (bi::sprintf (QS ("flatholster pickup: hands %g %g, the super shotgun %s\n"),
	                         wasMain,
	                         wasOff,
	                         taken != 0.0f ? QS ("taken").id () : QS ("left lying").id ()));
	if (!QI (taken))
	{
		bi::remove (Ent (e));
	}
}
#endif
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
#ifdef QVR_TESTS
#endif
} // namespace qct
