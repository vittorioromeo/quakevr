// vr_flatholster.cpp -- the game code of QuakeC's vr_flatholster.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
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

namespace
{
namespace g
{
} // namespace g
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
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm dropped {57357}; // "dropped"
constexpr game::StrImm flat_holsters_cycle_hand_g_holster {57352}; // "flat holsters: cycle hand %g: holster %g drawn, weapon %g..."
constexpr game::StrImm flat_holsters_cycle_hand_g_no {57351}; // "flat holsters: cycle hand %g: no free holster for weapon ..."
constexpr game::StrImm flat_holsters_cycle_hand_g_nothing {57349}; // "flat holsters: cycle hand %g: nothing holstered\n"
constexpr game::StrImm flat_holsters_drop_both_off_hand {57362}; // "flat holsters: DROP BOTH: off hand %g, main hand %g\n"
constexpr game::StrImm flat_holsters_holster_g_empty_nothing {57338}; // "flat holsters: holster %g: empty, nothing dropped\n"
constexpr game::StrImm flat_holsters_holster_g_hand_g {57335}; // "flat holsters: holster %g, hand %g: the hand carries some..."
constexpr game::StrImm flat_holsters_holster_g_hand_g_2 {57336}; // "flat holsters: holster %g, hand %g: both empty\n"
constexpr game::StrImm flat_holsters_holster_g_hand_g_3 {57337}; // "flat holsters: holster %g <-> hand %g: hand now %g, holst..."
constexpr game::StrImm flat_holsters_holster_g_holster_g {57341}; // "flat holsters: holster %g <-> holster %g: now %g and %g\n"
constexpr game::StrImm flat_holsters_holster_g_weapon_g {57339}; // "flat holsters: holster %g: weapon %g dropped\n"
constexpr game::StrImm flat_holsters_holster_hand_g_empty {57353}; // "flat holsters: holster hand %g: empty\n"
constexpr game::StrImm flat_holsters_holster_hand_g_no {57354}; // "flat holsters: holster hand %g: no free holster for weapo..."
constexpr game::StrImm flat_holsters_holster_hand_g_weapon {57355}; // "flat holsters: holster hand %g: weapon %g into holster %g\n"
constexpr game::StrImm flat_holsters_holsters_g_g_nothing {57340}; // "flat holsters: holsters %g, %g: nothing to move\n"
constexpr game::StrImm flat_holsters_impulse_g_does_nothing {57363}; // "flat holsters: impulse %g does nothing (the holster menu:..."
constexpr game::StrImm flat_holsters_impulse_g_the_holsters {57361}; // "flat holsters: impulse %g: the holsters are off\n"
constexpr game::StrImm flat_holsters_unload_hand_g_g {57347}; // "flat holsters: UNLOAD hand %g: %g of %g rounds of weapon ..."
constexpr game::StrImm flat_holsters_unload_hand_g_its {57342}; // "flat holsters: UNLOAD hand %g: its grenade %s\n"
constexpr game::StrImm flat_holsters_unload_hand_g_nothing {57345}; // "flat holsters: UNLOAD hand %g: nothing to unload (clip %g..."
constexpr game::StrImm flat_holsters_unload_hand_g_the {57346}; // "flat holsters: UNLOAD hand %g: the reserve is full, %g ro..."
constexpr game::StrImm flatholster_pickup_hands_g_g_the {57364}; // "flatholster pickup: hands %g %g, the super shotgun %s\n"
constexpr game::StrImm left_lying {57366}; // "left lying"
constexpr game::StrImm no_free_holster_for_the_s {57350}; // "No free holster for the %s.\n"
constexpr game::StrImm no_weapon_in_the_holsters_nl {57348}; // "No weapon in the holsters.\n"
constexpr game::StrImm not_put_back {57344}; // "not put back"
constexpr game::StrImm nothing_held {57358}; // "nothing held"
constexpr game::StrImm put_back_in_the_pouch {57343}; // "put back in the pouch"
constexpr game::StrImm taken {57365}; // "taken"
constexpr game::StrImm that_hand_carries_something_drop_it {57334}; // "That hand carries something: drop it first.\n"
constexpr game::StrImm vr_reload_pouch_wav {54702}; // "vr/reload_pouch.wav"
constexpr game::StrImm weapon_supershotgun {54096}; // "weapon_supershotgun"
constexpr game::StrImm weapon_wheel_hand_g_drop_s {57356}; // "weapon wheel: hand %g, DROP: %s\n"
constexpr game::StrImm weapon_wheel_hand_g_flip_grip {57359}; // "weapon wheel: hand %g, FLIP GRIP\n"
constexpr game::StrImm weapon_wheel_hand_g_holster_g {57360}; // "weapon wheel: hand %g, holster %g: weapon %g -> %g, the h..."
constexpr game::StrImm weapons_holster0_wav {56978}; // "weapons/holster0.wav"
constexpr game::StrImm weapons_holster1_wav {56979}; // "weapons/holster1.wav"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// vr_flatholster.qc:35
float VR_FlatHolsters (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlatHolsters);
	float t0;
	bool t1;
	// return VR_FlatPlay(p) && clientpref(p, cvarh_vr_flat_holsters) != 0 && getWeaponMode() == QVR_WEAPONMODE_IMMERSIVE;
	t0 = qc::VR_FlatPlay (p);
	t1 = t0 != 0.0f;
	if (t1)
	{
		t1 = bi::clientpref (p, G->cvarh_vr_flat_holsters) != 0.0f;
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		F (OFS_RETURN) = qc::getWeaponMode ();
		t1 = F (OFS_RETURN) == G->cVR_OffHand;
	}
	return t0 && t1;
}

// vr_flatholster.qc:41
float VR_FlatHolster_Hotspot (float i)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlatHolster_Hotspot);
	// if(i == 0) { return QVR_HS_LEFT_SHOULDER_HOLSTER; }
	if (i == 0.0f)
	{
		return G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
	}
	// if(i == 1) { return QVR_HS_RIGHT_SHOULDER_HOLSTER; }
	if (i == 1.0f)
	{
		return G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
	}
	// if(i == 2) { return QVR_HS_LEFT_HIP_HOLSTER; }
	if (i == 2.0f)
	{
		return G->AID_LAVA_NAILS_;
	}
	// if(i == 3) { return QVR_HS_RIGHT_HIP_HOLSTER; }
	if (i == 3.0f)
	{
		return G->QVR_HS_RIGHT_HIP_HOLSTER_;
	}
	// if(i == 4) { return QVR_HS_LEFT_UPPER_HOLSTER; }
	if (i == 4.0f)
	{
		return G->FL_CLIENT_;
	}
	// return QVR_HS_RIGHT_UPPER_HOLSTER;
	return G->QVR_HS_RIGHT_UPPER_HOLSTER_;
}

// vr_flatholster.qc:57
void VR_FlatHolster_Swap (float hs, float hand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlatHolster_Swap);
	const Ent self = game::self ();
	float hw, empty, wid, wfl, t0, t14, t17;
	int inst;
	// if(!VR_HandGrenade_Stow(hand)) // (grenhold: an unarmed hand grenade back in the pouch first; armed: refused)
	t0 = qc::VR_HandGrenade_Stow (hand);
	if (!QI (t0))
	{
		// return;
		return;
	}
	// float hw = getHolsterWeapon(hs);
	hw = qc::getHolsterWeapon (self, hs);
	// float empty = VRIsHandWeaponless(self, hand);
	empty = ((self->weapon * (hand != G->cVR_OffHand)) + (self->weapon2 * (hand == G->cVR_OffHand))) == 0.0f;
	// if(VR_Carry_Held(self, hand) != world)
	I (OFS_RETURN) = qc::VR_Carry_Held (G->self, hand).ofs ();
	if (I (OFS_RETURN) != G->world.ofs ())
	{
		// stowed as the headset stows it let go at a holster (VR_Hand_StowAt); refused only what it won't stow
		if (qc::VR_Hand_StowAt (self, hand, Ent (I (OFS_RETURN))))
		{
			return;
		}
		// sprint(self, "That hand carries something: drop it first.\n");
		qc::sprint (G->self, qstr::that_hand_carries_something_drop_it);
		// dprint(sprintf("flat holsters: holster %g, hand %g: the hand carries something\n", hs, hand));
		bi::dprint (bi::sprintf (qstr::flat_holsters_holster_g_hand_g, hs, hand));
		// return;
		return;
	}
	// if(empty && hw == WID_FIST)
	if (empty && (hw == 0.0f))
	{
		// dprint(sprintf("flat holsters: holster %g, hand %g: both empty\n", hs, hand));
		bi::dprint (bi::sprintf (qstr::flat_holsters_holster_g_hand_g_2, hs, hand));
		// return;
		return;
	}
	// float wid = VRGetEntWeapon(self, hand);
	wid = (self->weapon * (hand != G->cVR_OffHand)) + (self->weapon2 * (hand == G->cVR_OffHand));
	// float wfl = VRGetEntWeaponFlags(self, hand);
	t14 = self->weaponflags2 * (hand == G->cVR_OffHand);
	wfl = (self->weaponflags * (hand != G->cVR_OffHand)) + t14;
	// if(!empty && !WeaponIdToHolsterable(wid, wfl))
	if (!empty && !qc::WeaponIdToHolsterable (wid, wfl))
	{
		// VRHolsterRefused(self, hand, hs, wid, wfl);
		qc::VRHolsterRefused (G->self, hand, hs, wid, wfl);
		// return;
		return;
	}
	// entity inst = VRGetEntWeaponInst(self, hand);
	inst = qc::VRGetEntWeaponInst (G->self, hand).ofs ();
	// VRHandStopFiring(self, hand);
	qc::VRHandStopFiring (G->self, hand);
	// if(!empty)
	if (!QI (empty))
	{
		// VRSetHandEmpty(self, hand); // (its record kept: `inst`, into the holster below)
		qc::VRSetHandEmpty (G->self, hand);
	}
	// if(hw != WID_FIST)
	if (hw != 0.0f)
	{
		// VRDrawHolsterWeapon(self, hand, hs); // (the holster empty, its record in the hand)
		qc::VRDrawHolsterWeapon (self, G->self, hand, hs);
	}
	// if(!empty)
	if (!QI (empty))
	{
		// VRPutWeaponInHolster(self, hand, hs, wid, wfl, inst);
		qc::VRPutWeaponInHolster (self, G->self, hand, hs, wid, wfl, Ent (inst));
	}
	// W_SetCurrentAmmoFor(hand);
	qc::W_SetCurrentAmmoFor (self, hand);
	// vr_flatholster_swaps++;
	G->vr_flatholster_swaps = G->vr_flatholster_swaps + 1.0f;
	// VRGetEntWeapon(self, hand), getHolsterWeapon(hs)));
	t17 = (self->weapon * (hand != G->cVR_OffHand)) + (self->weapon2 * (hand == G->cVR_OffHand));
	F (OFS_RETURN) = qc::getHolsterWeapon (self, hs);
	bi::dprint (bi::sprintf (qstr::flat_holsters_holster_g_hand_g_3, hs, hand, t17, F (OFS_RETURN)));
	// };
}

// vr_flatholster.qc:105
void VR_FlatHolster_Drop (Ent self, float hs)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlatHolster_Drop);
	float wid, wfl, gravityScale;
	int inst, thrown;
	glm::vec3 org, v0;
	// float wid = getHolsterWeapon(hs);
	wid = qc::getHolsterWeapon (self, hs);
	// if(wid == WID_FIST)
	if (wid == 0.0f)
	{
		// dprint(sprintf("flat holsters: holster %g: empty, nothing dropped\n", hs));
		bi::dprint (bi::sprintf (qstr::flat_holsters_holster_g_empty_nothing, hs));
		// return;
		return;
	}
	// float wfl = getHolsterWeaponFlags(hs);
	wfl = qc::getHolsterWeaponFlags (self, hs);
	// entity inst = VRGetEntHolsterWeaponInst(self, hs);
	inst = qc::VRGetEntHolsterWeaponInst (self, hs).ofs ();
	// makevectors([0, self.v_angle_y, 0]);
	bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * self->v_angle.y);
	// vector org = self.origin + v_forward * cvar_hget(cvarh_vr_flat_holster_drop_ahead) + '0 0 8';
	v0 = self->origin;
	org = (v0 + (G->v_forward * qbi::cvar_hget (G->cvarh_vr_flat_holster_drop_ahead))) + glm::vec3 (0.0f, 0.0f, 8.0f);
	// traceline(self.origin + '0 0 8', org, TRUE, self);
	bi::traceline (self->origin + glm::vec3 (0.0f, 0.0f, 8.0f), org, G->TRUE_, self);
	// org = trace_endpos - v_forward * 4; // (short of a wall)
	org = G->trace_endpos - (G->v_forward * 4.0f);
	// entity thrown = CreateThrownWeapon(self, wid, wfl, inst, org, [0, self.v_angle_y + 90, 0],
	// v_forward * 60 + '0 0 60' + self.velocity * 0.5, '0 0 0', FALSE /* disappear on hit ./, FALSE /* deal damage ./, 0);
	F (54559) = G->cVR_OffHand;
	F (54562) = G->cVR_OffHand;
	F (54605) = 0.0f;
	thrown = QCALLI (qc::CreateThrownWeapon,
	                 self,
	                 wid,
	                 wfl,
	                 inst,
	                 org,
	                 glm::vec3 (0.0f, 1.0f, 0.0f) * (self->v_angle.y + 90.0f),
	                 ((G->v_forward * 60.0f) + glm::vec3 (0.0f, 0.0f, 60.0f)) + (self->velocity * 0.5f),
	                 glm::vec3 (0.0f, 0.0f, 0.0f));
	// if(thrown != world)
	if (thrown != G->world.ofs ())
	{
		// thrown.vr_wpn_from = self;
		Ent (thrown).set (&qfields::vr_wpn_from, self);
		// thrown.vr_rigid = 1;
		Ent (thrown).set (&qfields::vr_rigid, 1.0f);
		// float gravityScale = VR_Throw_GravityScale();
		gravityScale = qc::VR_Throw_GravityScale ();
		// if(gravityScale)
		if (gravityScale != 0.0f)
		{
			// thrown.gravity = gravityScale;
			Ent (thrown).set (&qfields::gravity, gravityScale);
		}
		// setHolsterWeapon(hs, WID_FIST);
	}
	qc::setHolsterWeapon (self, hs, 0.0f);
	// setHolsterWeaponModel(hs, WeaponIdToModel(WID_FIST, 0 /* weaponflags ./));
	qc::setHolsterWeaponModel (self, hs, game::Str (QI (qc::WeaponIdToModel (0.0f, 0.0f).bits ())));
	// setHolsterWeaponFlags(hs, 0);
	qc::setHolsterWeaponFlags (self, hs, 0.0f);
	// VRSetEntHolsterWeaponInst(self, hs, world);
	qc::VRSetEntHolsterWeaponInst (self, hs, G->world);
	// VR_SoundVaried(self, CHAN_ITEM, "weapons/holster0.wav", 1, ATTN_NORM);
	qc::VR_SoundVaried (self, G->QVR_HS_LEFT_SHOULDER_HOLSTER_, qstr::weapons_holster0_wav, 1.0f, G->TRUE_);
	// vr_flatholster_drops++;
	G->vr_flatholster_drops = G->vr_flatholster_drops + 1.0f;
	// dprint(sprintf("flat holsters: holster %g: weapon %g dropped\n", hs, wid));
	bi::dprint (bi::sprintf (qstr::flat_holsters_holster_g_weapon_g, hs, wid));
	// };
}

// vr_flatholster.qc:141
void VR_FlatHolster_Set (Ent self, float hs, float wid, float wfl, Ent inst)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlatHolster_Set);
	float ternary_77504, t0;
	int ternary, ternary_77505;
	// setHolsterWeapon(hs, wid);
	qc::setHolsterWeapon (self, hs, wid);
	// setHolsterWeaponModel(hs, wid == WID_FIST ? WeaponIdToModel(WID_FIST, 0 /* weaponflags ./) : AD_WeaponModel(wid, wfl, inst));
	if (wid == 0.0f)
	{
		t0 = qc::WeaponIdToModel (0.0f, 0.0f).bits ();
		ternary = QI (t0);
	}
	else
	{
		ternary = qc::AD_WeaponModel (wid, wfl, inst).id ();
	}
	qc::setHolsterWeaponModel (self, hs, game::Str (ternary));
	// setHolsterWeaponFlags(hs, wid == WID_FIST ? 0 : wfl);
	if (wid == 0.0f)
	{
		ternary_77504 = 0.0f;
	}
	else
	{
		ternary_77504 = wfl;
	}
	qc::setHolsterWeaponFlags (self, hs, ternary_77504);
	// VRSetEntHolsterWeaponInst(self, hs, wid == WID_FIST ? world : inst);
	if (wid == 0.0f)
	{
		ternary_77505 = G->world.ofs ();
	}
	else
	{
		ternary_77505 = inst.ofs ();
	}
	qc::VRSetEntHolsterWeaponInst (self, hs, Ent (ternary_77505));
	// };
}

// vr_flatholster.qc:153
void VR_FlatHolster_SwapHolsters (Ent self, float a, float b)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlatHolster_SwapHolsters);
	float hsA, hsB, widA, widB, flA, flB, t0;
	int instA, instB;
	// float hsA = VR_FlatHolster_Hotspot(a);
	hsA = qc::VR_FlatHolster_Hotspot (a);
	// float hsB = VR_FlatHolster_Hotspot(b);
	hsB = qc::VR_FlatHolster_Hotspot (b);
	// float widA = getHolsterWeapon(hsA);
	widA = qc::getHolsterWeapon (self, hsA);
	// float widB = getHolsterWeapon(hsB);
	widB = qc::getHolsterWeapon (self, hsB);
	// if(a == b || (widA == WID_FIST && widB == WID_FIST))
	if (a == b || ((widA == 0.0f) && (widB == 0.0f)))
	{
		// dprint(sprintf("flat holsters: holsters %g, %g: nothing to move\n", a, b));
		bi::dprint (bi::sprintf (qstr::flat_holsters_holsters_g_g_nothing, a, b));
		// return;
		return;
	}
	// float flA = getHolsterWeaponFlags(hsA);
	flA = qc::getHolsterWeaponFlags (self, hsA);
	// float flB = getHolsterWeaponFlags(hsB);
	flB = qc::getHolsterWeaponFlags (self, hsB);
	// entity instA = VRGetEntHolsterWeaponInst(self, hsA);
	instA = qc::VRGetEntHolsterWeaponInst (self, hsA).ofs ();
	// entity instB = VRGetEntHolsterWeaponInst(self, hsB);
	instB = qc::VRGetEntHolsterWeaponInst (self, hsB).ofs ();
	// VR_FlatHolster_Set(hsA, widB, flB, instB);
	qc::VR_FlatHolster_Set (self, hsA, widB, flB, Ent (instB));
	// VR_FlatHolster_Set(hsB, widA, flA, instA);
	qc::VR_FlatHolster_Set (self, hsB, widA, flA, Ent (instA));
	// VR_SoundVaried(self, CHAN_ITEM, "weapons/holster1.wav", 1, ATTN_NORM);
	qc::VR_SoundVaried (self, G->QVR_HS_LEFT_SHOULDER_HOLSTER_, qstr::weapons_holster1_wav, 1.0f, G->TRUE_);
	// vr_flatholster_swaps++;
	G->vr_flatholster_swaps = G->vr_flatholster_swaps + 1.0f;
	// dprint(sprintf("flat holsters: holster %g <-> holster %g: now %g and %g\n", a, b, getHolsterWeapon(hsA), getHolsterWeapon(hsB)));
	t0 = qc::getHolsterWeapon (self, hsA);
	F (OFS_RETURN) = qc::getHolsterWeapon (self, hsB);
	bi::dprint (bi::sprintf (qstr::flat_holsters_holster_g_holster_g, a, b, t0, F (OFS_RETURN)));
	// };
}

// vr_flatholster.qc:179
float VR_FlatHolster_Pair (float k)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlatHolster_Pair);
	float n, a, b;
	// float n = 0;
	n = 0.0f;
	// for(float a = 0; a < 5; a++)
	a = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(a < 5.0f))
			break;
		// for(float b = a + 1; b < 6; b++)
		b = a + 1.0f;
		for (;;)
		{
			frame.loop ();
			if (!(b < 6.0f))
				break;
			// if(n == k)
			if (n == k)
			{
				// vr_flatholster_pa = a;
				G->vr_flatholster_pa = a;
				// vr_flatholster_pb = b;
				G->vr_flatholster_pb = b;
				// return TRUE;
				return G->TRUE_;
			}
			// n++;
			n = n + 1.0f;
			// }
			b = b + 1.0f;
		}
		// }
		a = a + 1.0f;
	}
	// return FALSE;
	return 0.0f;
}

// vr_flatholster.qc:204
void VR_FlatHolster_Unload (float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlatHolster_Unload);
	const Ent self = game::self ();
	float clip, wid, n, vol, t0, t8;
	int g_, ternary;
	// entity g = VR_Carry_Held(self, xHand);
	g_ = qc::VR_Carry_Held (G->self, xHand).ofs ();
	// if(g != world && g.vr_hgren)
	if ((g_ != G->world.ofs ()) && E (g_)->vr_hgren)
	{
		// VR_HandGrenade_Stow(xHand) ? "put back in the pouch" : "not put back"));
		t0 = qc::VR_HandGrenade_Stow (xHand) != 0.0f;
		if (QI (t0))
		{
			ternary = qstr::put_back_in_the_pouch.id ();
		}
		else
		{
			ternary = qstr::not_put_back.id ();
		}
		bi::dprint (bi::sprintf (qstr::flat_holsters_unload_hand_g_its, xHand, ternary));
		// return;
		return;
	}
	// float clip = VR_FlatReload_Unloadable(xHand);
	clip = qc::VR_FlatReload_Unloadable (self, xHand);
	// if(clip <= 0 || VR_FlatReload_Busy(self, xHand))
	if (clip <= 0.0f || qc::VR_FlatReload_Busy (G->self, xHand))
	{
		// VR_FlatReload_Busy(self, xHand)));
		F (OFS_RETURN) = qc::VR_FlatReload_Busy (G->self, xHand);
		bi::dprint (bi::sprintf (qstr::flat_holsters_unload_hand_g_nothing, xHand, clip, F (OFS_RETURN)));
		// return;
		return;
	}
	// float wid = VRGetEntWeapon(self, xHand);
	wid = (self->weapon * (xHand != G->cVR_OffHand)) + (self->weapon2 * (xHand == G->cVR_OffHand));
	// float n = VR_FlatReload_ClipBack(xHand, wid, VRGetEntWeaponFlags(self, xHand), TRUE);
	n = qc::VR_FlatReload_ClipBack (self,
	                                xHand,
	                                wid,
	                                (self->weaponflags * (xHand != G->cVR_OffHand)) +
	                                    (self->weaponflags2 * (xHand == G->cVR_OffHand)),
	                                G->TRUE_);
	// if(n <= 0)
	if (n <= 0.0f)
	{
		// VR_Carry_FullCue(xHand, self); // (full up of that ammo: the rounds stay in the gun)
		qc::VR_Carry_FullCue (self, xHand, G->self);
		// dprint(sprintf("flat holsters: UNLOAD hand %g: the reserve is full, %g rounds stay in weapon %g\n", xHand, clip, wid));
		bi::dprint (bi::sprintf (qstr::flat_holsters_unload_hand_g_the, xHand, clip, wid));
		// return;
		return;
	}
	// if(VRGetEntWeaponClip(self, xHand) <= 0)
	t8 = qc::VRGetEntWeaponClip (G->self, xHand) <= 0.0f;
	if (QI (t8))
	{
		// if(xHand == cVR_MainHand) { self.vr_flatrl_unl1 = wid; } else { self.vr_flatrl_unl0 = wid; } // (no auto reload of it)
		if (xHand == G->TRUE_)
		{
			self.set (&qfields::vr_flatrl_unl1, wid);
		}
		else
		{
			self.set (&qfields::vr_flatrl_unl0, wid);
			// VRHandStopFiring(self, xHand);
		}
	}
	qc::VRHandStopFiring (G->self, xHand);
	// VR_Reload_AmmoChanged(self);
	qc::VR_Reload_AmmoChanged (G->self);
	// W_SetCurrentAmmoFor(xHand);
	qc::W_SetCurrentAmmoFor (self, xHand);
	// float vol = min(1, max(0, cvar_hget(cvarh_vr_flat_unload_volume)));
	vol = qbi::min_ (1.0f, qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_flat_unload_volume)));
	// if(vol > 0)
	if (vol > 0.0f)
	{
		// sound(self, VRGetHandChannel(xHand), "vr/reload_pouch.wav", vol, ATTN_NORM);
		qc::sound (G->self,
		           (G->FL_CLIENT_ * (xHand != G->cVR_OffHand)) +
		               (G->QVR_HS_RIGHT_UPPER_HOLSTER_ * (xHand == G->cVR_OffHand)),
		           qstr::vr_reload_pouch_wav,
		           vol,
		           G->TRUE_);
	}
	// vr_flatholster_unloads += n;
	G->vr_flatholster_unloads = G->vr_flatholster_unloads + n;
	// dprint(sprintf("flat holsters: UNLOAD hand %g: %g of %g rounds of weapon %g back into the reserve\n", xHand, n, clip, wid));
	bi::dprint (bi::sprintf (qstr::flat_holsters_unload_hand_g_g, xHand, n, clip, wid));
	// };
}

// vr_flatholster.qc:260
float VR_FlatHolster_From (Ent self, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlatHolster_From);
	float t6 = F (82085); // (read before written on a path: the VM's slot)
	float t8 = F (82088); // (read before written on a path: the VM's slot)
	float s, ternary, t0;
	int inst, ternary_77503;
	// float s = xHand == cVR_MainHand ? self.vr_flatcyc_slot1 : self.vr_flatcyc_slot0;
	if (xHand == G->TRUE_)
	{
		ternary = self->vr_flatcyc_slot1;
	}
	else
	{
		ternary = self->vr_flatcyc_slot0;
	}
	s = ternary;
	// entity inst = xHand == cVR_MainHand ? self.vr_flatcyc_inst1 : self.vr_flatcyc_inst0;
	if (xHand == G->TRUE_)
	{
		ternary_77503 = self->vr_flatcyc_inst1.ofs ();
	}
	else
	{
		ternary_77503 = self->vr_flatcyc_inst0.ofs ();
	}
	inst = ternary_77503;
	// if(s <= 0 || inst == world || VRIsHandWeaponless(self, xHand) || VRGetEntWeaponInst(self, xHand) != inst)
	t0 = (s <= 0.0f) || (inst == G->world.ofs ());
	if (!QI (t0))
	{
		t6 = xHand == G->cVR_OffHand;
		t8 = ((self->weapon * (xHand != G->cVR_OffHand)) + (self->weapon2 * t6)) == 0.0f;
	}
	if ((t0 || t8) || qc::VRGetEntWeaponInst (self, xHand).ofs () != inst)
	{
		// return -1;
		return -1.0f;
	}
	// return s - 1;
	return s - 1.0f;
}

// vr_flatholster.qc:271
void VR_FlatHolster_Remember (Ent self, float xHand, float i)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlatHolster_Remember);
	int inst;
	// entity inst = world;
	inst = G->world.ofs ();
	// if(i >= 0)
	if (i >= 0.0f)
	{
		// inst = VRGetEntWeaponInst(self, xHand);
		inst = qc::VRGetEntWeaponInst (self, xHand).ofs ();
	}
	// if(xHand == cVR_MainHand)
	if (xHand == G->TRUE_)
	{
		// self.vr_flatcyc_slot1 = i + 1;
		self.set (&qfields::vr_flatcyc_slot1, i + 1.0f);
		// self.vr_flatcyc_inst1 = inst;
		self.set (&qfields::vr_flatcyc_inst1, Ent (inst));
		// };
		return;
	}
	// self.vr_flatcyc_slot0 = i + 1;
	self.set (&qfields::vr_flatcyc_slot0, i + 1.0f);
	// self.vr_flatcyc_inst0 = inst;
	self.set (&qfields::vr_flatcyc_inst0, Ent (inst));
	// };
}

// vr_flatholster.qc:293
float VR_FlatHolster_FreeFor (Ent self, float xHand, float prefer, float vacant)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlatHolster_FreeFor);
	float t1 = F (77507); // (read before written on a path: the VM's slot)
	float k, row, side, i, t0;
	// if(prefer >= 0 && (prefer == vacant || getHolsterWeapon(VR_FlatHolster_Hotspot(prefer)) == WID_FIST))
	t0 = prefer >= 0.0f;
	if (QI (t0))
	{
		t1 = prefer == vacant || qc::getHolsterWeapon (self, qc::VR_FlatHolster_Hotspot (prefer)) == 0.0f;
	}
	if (t0 && t1)
	{
		// return prefer;
		return prefer;
	}
	// for(float k = 0; k < 6; k++)
	k = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(k < 6.0f))
			break;
		// float row = k - floor(k / 3) * 3; // 0 the hip, 1 the chest, 2 the shoulder
		t0 = qbi::floor (k / 3.0f) * 3.0f;
		row = k - t0;
		// float side = 1;                    // 0 the left (even holsters), 1 the right
		side = 1.0f;
		// if((k < 3) == (xHand == cVR_OffHand))
		t1 = xHand == G->cVR_OffHand;
		if ((k < 3.0f) == t1)
		{
			// side = 0;
			side = 0.0f;
		}
		// float i = side;
		i = side;
		// if(row == 0)
		if (row == 0.0f)
		{
			// i = 2 + side;
			i = 2.0f + side;
			// else if(row == 1)
		}
		else if (row == 1.0f)
		{
			// i = 4 + side;
			i = 4.0f + side;
		}
		// if(i == vacant || getHolsterWeapon(VR_FlatHolster_Hotspot(i)) == WID_FIST)
		t0 = i == vacant;
		if (!QI (t0))
		{
			t1 = qc::getHolsterWeapon (self, qc::VR_FlatHolster_Hotspot (i)) == 0.0f;
		}
		if (t0 || t1)
		{
			// return i;
			return i;
		}
		// }
		k = k + 1.0f;
	}
	// return -1;
	return -1.0f;
}

// vr_flatholster.qc:325
float VR_FlatHolster_KeyHandOk (float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlatHolster_KeyHandOk);
	float t0;
	// if(!VR_HandGrenade_Stow(xHand)) // (grenhold: an unarmed hand grenade back in the pouch first; armed: refused)
	t0 = qc::VR_HandGrenade_Stow (xHand);
	if (!QI (t0))
	{
		// return FALSE;
		return 0.0f;
	}
	// if(VR_Carry_Held(self, xHand) != world)
	I (OFS_RETURN) = qc::VR_Carry_Held (G->self, xHand).ofs ();
	if (I (OFS_RETURN) != G->world.ofs ())
	{
		// stowed (VR_Hand_StowAt): the key's work done
		if (qc::VR_Hand_StowAt (G->self, xHand, Ent (I (OFS_RETURN))))
		{
			return 0.0f;
		}
		// sprint(self, "That hand carries something: drop it first.\n");
		qc::sprint (G->self, qstr::that_hand_carries_something_drop_it);
		// return FALSE;
		return 0.0f;
	}
	// return TRUE;
	return G->TRUE_;
}

// vr_flatholster.qc:345
void VR_FlatHolster_Cycle (float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlatHolster_Cycle);
	const Ent self = game::self ();
	float empty, from, next, i, t0, t5;
	// if(!VR_FlatHolster_KeyHandOk(xHand))
	t0 = qc::VR_FlatHolster_KeyHandOk (xHand);
	if (!QI (t0))
	{
		// return;
		return;
	}
	// float empty = VRIsHandWeaponless(self, xHand);
	empty = ((self->weapon * (xHand != G->cVR_OffHand)) + (self->weapon2 * (xHand == G->cVR_OffHand))) == 0.0f;
	// float from = VR_FlatHolster_From(xHand);
	from = qc::VR_FlatHolster_From (self, xHand);
	// float next = -1;
	next = -1.0f;
	// for(float i = from + 1; i < 6 && next < 0; i++)
	i = from + 1.0f;
	for (;;)
	{
		frame.loop ();
		if (!((i < 6.0f) && (next < 0.0f)))
			break;
		// if(getHolsterWeapon(VR_FlatHolster_Hotspot(i)) != WID_FIST)
		t5 = qc::getHolsterWeapon (self, qc::VR_FlatHolster_Hotspot (i)) != 0.0f;
		if (QI (t5))
		{
			// next = i;
			next = i;
		}
		// }
		i = i + 1.0f;
	}
	// if(empty && next < 0)
	if (empty && (next < 0.0f))
	{
		// sprint(self, "No weapon in the holsters.\n");
		qc::sprint (G->self, qstr::no_weapon_in_the_holsters_nl);
		// dprint(sprintf("flat holsters: cycle hand %g: nothing holstered\n", xHand));
		bi::dprint (bi::sprintf (qstr::flat_holsters_cycle_hand_g_nothing, xHand));
		// return;
		return;
	}
	// if(VR_FlatHolster_DrawInto(xHand, next))
	t5 = qc::VR_FlatHolster_DrawInto (xHand, next) != 0.0f;
	if (QI (t5))
	{
		// vr_flatholster_cycles++;
		G->vr_flatholster_cycles = G->vr_flatholster_cycles + 1.0f;
	}
	// };
}

// vr_flatholster.qc:378
float VR_FlatHolster_DrawInto (float xHand, float next)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlatHolster_DrawInto);
	const Ent self = game::self ();
	float empty, from, wid, wfl, to, t13;
	int inst;
	// float empty = VRIsHandWeaponless(self, xHand);
	empty = ((self->weapon * (xHand != G->cVR_OffHand)) + (self->weapon2 * (xHand == G->cVR_OffHand))) == 0.0f;
	// if(empty && next < 0)
	if (empty && (next < 0.0f))
	{
		// return FALSE;
		return 0.0f;
	}
	// float from = VR_FlatHolster_From(xHand);
	from = qc::VR_FlatHolster_From (self, xHand);
	// float wid = VRGetEntWeapon(self, xHand);
	wid = (self->weapon * (xHand != G->cVR_OffHand)) + (self->weapon2 * (xHand == G->cVR_OffHand));
	// float wfl = VRGetEntWeaponFlags(self, xHand);
	wfl = (self->weaponflags * (xHand != G->cVR_OffHand)) + (self->weaponflags2 * (xHand == G->cVR_OffHand));
	// float to = -1;
	to = -1.0f;
	// if(!empty)
	if (!QI (empty))
	{
		// if(!WeaponIdToHolsterable(wid, wfl))
		t13 = qc::WeaponIdToHolsterable (wid, wfl);
		if (!QI (t13))
		{
			// VRHolsterRefused(self, xHand, VR_FlatHolster_Hotspot(max(0, next)), wid, wfl);
			F (OFS_RETURN) = qc::VR_FlatHolster_Hotspot (qbi::max_ (0.0f, next));
			qc::VRHolsterRefused (G->self, xHand, F (OFS_RETURN), wid, wfl);
			// return FALSE;
			return 0.0f;
		}
		// to = VR_FlatHolster_FreeFor(xHand, from, next);
		to = qc::VR_FlatHolster_FreeFor (self, xHand, from, next);
		// if(to < 0)
		if (to < 0.0f)
		{
			// sprint(self, sprintf("No free holster for the %s.\n", WeaponNameOf(wid, wfl)));
			I (OFS_RETURN) = qc::WeaponNameOf (wid, wfl).id ();
			bi::sprintf (qstr::no_free_holster_for_the_s, F (OFS_RETURN));
			qc::sprint (G->self, game::Str (QI (F (OFS_RETURN))));
			// dprint(sprintf("flat holsters: cycle hand %g: no free holster for weapon %g\n", xHand, wid));
			bi::dprint (bi::sprintf (qstr::flat_holsters_cycle_hand_g_no, xHand, wid));
			// return FALSE;
			return 0.0f;
		}
		// entity inst = VRGetEntWeaponInst(self, xHand);
	}
	inst = qc::VRGetEntWeaponInst (G->self, xHand).ofs ();
	// VRHandStopFiring(self, xHand);
	qc::VRHandStopFiring (G->self, xHand);
	// if(!empty)
	if (!QI (empty))
	{
		// VRSetHandEmpty(self, xHand); // (its record kept: `inst`, into the holster below)
		qc::VRSetHandEmpty (G->self, xHand);
	}
	// if(next >= 0)
	if (next >= 0.0f)
	{
		// VRDrawHolsterWeapon(self, xHand, VR_FlatHolster_Hotspot(next));
		F (OFS_RETURN) = qc::VR_FlatHolster_Hotspot (next);
		qc::VRDrawHolsterWeapon (self, G->self, xHand, F (OFS_RETURN));
	}
	// if(!empty)
	if (!QI (empty))
	{
		// VRPutWeaponInHolster(self, xHand, VR_FlatHolster_Hotspot(to), wid, wfl, inst);
		F (OFS_RETURN) = qc::VR_FlatHolster_Hotspot (to);
		qc::VRPutWeaponInHolster (self, G->self, xHand, F (OFS_RETURN), wid, wfl, Ent (inst));
	}
	// W_SetCurrentAmmoFor(xHand);
	qc::W_SetCurrentAmmoFor (self, xHand);
	// VR_FlatHolster_Remember(xHand, next);
	qc::VR_FlatHolster_Remember (self, xHand, next);
	// wid, to, VRGetEntWeapon(self, xHand)));
	bi::dprint (bi::sprintf (qstr::flat_holsters_cycle_hand_g_holster,
	                         xHand,
	                         next,
	                         wid,
	                         to,
	                         (self->weapon * (xHand != G->cVR_OffHand)) + (self->weapon2 * (xHand == G->cVR_OffHand))));
	// return TRUE;
	return G->TRUE_;
}

// vr_flatholster.qc:427
void VR_FlatHolster_Put (float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlatHolster_Put);
	const Ent self = game::self ();
	float wid, wfl, to, t0, t13;
	// if(!VR_FlatHolster_KeyHandOk(xHand))
	t0 = qc::VR_FlatHolster_KeyHandOk (xHand);
	if (!QI (t0))
	{
		// return;
		return;
	}
	// if(VRIsHandWeaponless(self, xHand))
	if ((((self->weapon * (xHand != G->cVR_OffHand)) + (self->weapon2 * (xHand == G->cVR_OffHand))) == 0.0f) != 0.0f)
	{
		// dprint(sprintf("flat holsters: holster hand %g: empty\n", xHand));
		bi::dprint (bi::sprintf (qstr::flat_holsters_holster_hand_g_empty, xHand));
		// return;
		return;
	}
	// float wid = VRGetEntWeapon(self, xHand);
	wid = (self->weapon * (xHand != G->cVR_OffHand)) + (self->weapon2 * (xHand == G->cVR_OffHand));
	// float wfl = VRGetEntWeaponFlags(self, xHand);
	wfl = (self->weaponflags * (xHand != G->cVR_OffHand)) + (self->weaponflags2 * (xHand == G->cVR_OffHand));
	// if(!WeaponIdToHolsterable(wid, wfl))
	t13 = qc::WeaponIdToHolsterable (wid, wfl);
	if (!QI (t13))
	{
		// VRHolsterRefused(self, xHand, VR_FlatHolster_Hotspot(0), wid, wfl);
		F (OFS_RETURN) = qc::VR_FlatHolster_Hotspot (0.0f);
		qc::VRHolsterRefused (G->self, xHand, F (OFS_RETURN), wid, wfl);
		// return;
		return;
	}
	// float to = VR_FlatHolster_FreeFor(xHand, VR_FlatHolster_From(xHand), -1);
	to = qc::VR_FlatHolster_FreeFor (self, xHand, qc::VR_FlatHolster_From (self, xHand), -1.0f);
	// if(to < 0)
	if (to < 0.0f)
	{
		// sprint(self, sprintf("No free holster for the %s.\n", WeaponNameOf(wid, wfl)));
		I (OFS_RETURN) = qc::WeaponNameOf (wid, wfl).id ();
		bi::sprintf (qstr::no_free_holster_for_the_s, F (OFS_RETURN));
		qc::sprint (G->self, game::Str (QI (F (OFS_RETURN))));
		// dprint(sprintf("flat holsters: holster hand %g: no free holster for weapon %g\n", xHand, wid));
		bi::dprint (bi::sprintf (qstr::flat_holsters_holster_hand_g_no, xHand, wid));
		// return;
		return;
	}
	// VRHandStopFiring(self, xHand);
	qc::VRHandStopFiring (G->self, xHand);
	// VRHolsterHandWeapon(self, xHand, VR_FlatHolster_Hotspot(to));
	F (OFS_RETURN) = qc::VR_FlatHolster_Hotspot (to);
	qc::VRHolsterHandWeapon (self, G->self, xHand, F (OFS_RETURN));
	// VR_FlatHolster_Remember(xHand, -1);
	qc::VR_FlatHolster_Remember (self, xHand, -1.0f);
	// vr_flatholster_puts++;
	G->vr_flatholster_puts = G->vr_flatholster_puts + 1.0f;
	// dprint(sprintf("flat holsters: holster hand %g: weapon %g into holster %g\n", xHand, wid, to));
	bi::dprint (bi::sprintf (qstr::flat_holsters_holster_hand_g_weapon, xHand, wid, to));
	// };
}

// vr_flatholster.qc:481
void VR_Wheel_Pick (float xHand, float slot)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Wheel_Pick);
	const Ent self = game::self ();
	float dropped, was, hs, held, empty, wid, wfl, t0, t15, t25, t34;
	int ternary;
	// if(self.health <= 0)
	if (self->health <= 0.0f)
	{
		// return;
		return;
	}
	// if(slot == VR_WHEEL_GRENADE || slot == VR_WHEEL_MULTIGRENADE)
	if ((slot == G->CONTENT_LAVA_) || (slot == G->CONTENT_SKY_))
	{
		// VR_Wheel_Grenade(xHand, slot == VR_WHEEL_MULTIGRENADE);
		qc::VR_Wheel_Grenade (xHand, float (slot == G->CONTENT_SKY_));
		// return;
		return;
	}
	// if(slot == VR_WHEEL_DROP)
	if (slot == G->CONTENT_SOLID_)
	{
		// float dropped = VR_Forcegrab_FlatDropHand(xHand);
		dropped = qc::VR_Forcegrab_FlatDropHand (xHand);
		// vr_flatholster_drops += dropped;
		G->vr_flatholster_drops = G->vr_flatholster_drops + dropped;
		// dprint(sprintf("weapon wheel: hand %g, DROP: %s\n", xHand, dropped ? "dropped" : "nothing held"));
		if (dropped != 0.0f)
		{
			ternary = qstr::dropped.id ();
		}
		else
		{
			ternary = qstr::nothing_held.id ();
		}
		bi::dprint (bi::sprintf (qstr::weapon_wheel_hand_g_drop_s, xHand, ternary));
		// return;
		return;
	}
	// if(slot == VR_WHEEL_UNLOAD)
	if (slot == G->CONTENT_WATER_)
	{
		// VR_FlatHolster_Unload(xHand);
		qc::VR_FlatHolster_Unload (xHand);
		// return;
		return;
	}
	// if(slot == VR_WHEEL_FLIP)
	if (slot == G->CONTENT_SLIME_)
	{
		// dprint(sprintf("weapon wheel: hand %g, FLIP GRIP\n", xHand));
		bi::dprint (bi::sprintf (qstr::weapon_wheel_hand_g_flip_grip, xHand));
		// VR_RevGrip_Flip(xHand);
		qc::VR_RevGrip_Flip (self, xHand);
		// return;
		return;
	}
	// if(!VR_FlatHolster_KeyHandOk(xHand))
	t0 = qc::VR_FlatHolster_KeyHandOk (xHand);
	if (!QI (t0))
	{
		// return;
		return;
	}
	// float was = VRGetEntWeapon(self, xHand);
	was = (self->weapon * (xHand != G->cVR_OffHand)) + (self->weapon2 * (xHand == G->cVR_OffHand));
	// float hs = VR_FlatHolster_Hotspot(max(0, slot));
	hs = qc::VR_FlatHolster_Hotspot (qbi::max_ (0.0f, slot));
	// float held = getHolsterWeapon(hs);
	held = qc::getHolsterWeapon (self, hs);
	// float empty = VRIsHandWeaponless(self, xHand);
	empty = ((self->weapon * (xHand != G->cVR_OffHand)) + (self->weapon2 * (xHand == G->cVR_OffHand))) == 0.0f;
	// if(getWeaponMode() != QVR_WEAPONMODE_IMMERSIVE)
	F (OFS_RETURN) = qc::getWeaponMode ();
	if (F (OFS_RETURN) != G->cVR_OffHand)
	{
		// VRHandStopFiring(self, xHand);
		qc::VRHandStopFiring (G->self, xHand);
		// if(slot >= 0 && held == WID_FIST)
		if ((slot >= 0.0f) && (held == 0.0f))
		{
			// if(!empty)
			if (!QI (empty))
			{
				// VRLetGoAtHolster(self, xHand, hs, VRGetEntWeapon(self, xHand), VRGetEntWeaponFlags(self, xHand), FALSE);
				t15 = (self->weapon * (xHand != G->cVR_OffHand)) + (self->weapon2 * (xHand == G->cVR_OffHand));
				qc::VRLetGoAtHolster (self,
				                      G->self,
				                      xHand,
				                      hs,
				                      t15,
				                      (self->weaponflags * (xHand != G->cVR_OffHand)) +
				                          (self->weaponflags2 * (xHand == G->cVR_OffHand)),
				                      G->cVR_OffHand);
			}
			// else
			// if(!empty)
		}
		else
		{
			if (!QI (empty))
			{
				// VRSetHandEmpty(self, xHand);
				qc::VRSetHandEmpty (G->self, xHand);
			}
			// if(slot >= 0)
			if (slot >= 0.0f)
			{
				// VRDrawHolsterWeapon(self, xHand, hs);
				qc::VRDrawHolsterWeapon (self, G->self, xHand, hs);
			}
			// W_SetCurrentAmmoFor(xHand);
			qc::W_SetCurrentAmmoFor (self, xHand);
			// else if(slot < 0)
		}
	}
	else if (slot < 0.0f)
	{
		// VR_FlatHolster_Put(xHand);
		qc::VR_FlatHolster_Put (xHand);
		// else if(held == WID_FIST)
	}
	else if (held == 0.0f)
	{
		// if(!empty)
		if (!QI (empty))
		{
			// float wid = VRGetEntWeapon(self, xHand);
			wid = (self->weapon * (xHand != G->cVR_OffHand)) + (self->weapon2 * (xHand == G->cVR_OffHand));
			// float wfl = VRGetEntWeaponFlags(self, xHand);
			wfl = (self->weaponflags * (xHand != G->cVR_OffHand)) + (self->weaponflags2 * (xHand == G->cVR_OffHand));
			// if(!WeaponIdToHolsterable(wid, wfl))
			t25 = qc::WeaponIdToHolsterable (wid, wfl);
			if (!QI (t25))
			{
				// VRHolsterRefused(self, xHand, hs, wid, wfl);
				qc::VRHolsterRefused (G->self, xHand, hs, wid, wfl);
				// return;
				return;
			}
			// VRHandStopFiring(self, xHand);
			qc::VRHandStopFiring (G->self, xHand);
			// VRHolsterHandWeapon(self, xHand, hs);
			qc::VRHolsterHandWeapon (self, G->self, xHand, hs);
			// VR_FlatHolster_Remember(xHand, -1);
			qc::VR_FlatHolster_Remember (self, xHand, -1.0f);
		}
		// else
		// VR_FlatHolster_DrawInto(xHand, slot);
	}
	else
	{
		qc::VR_FlatHolster_DrawInto (xHand, slot);
		// if(!VRIsHandWeaponless(self, xHand))
	}
	if (!(((self->weapon * (xHand != G->cVR_OffHand)) + (self->weapon2 * (xHand == G->cVR_OffHand))) == 0.0f))
	{
		// VR_Scene_HoldGiven(self, xHand);
		qc::VR_Scene_HoldGiven (G->self, xHand);
	}
	// VRGetEntWeapon(self, xHand), held, getHolsterWeapon(hs)));
	t34 = (self->weapon * (xHand != G->cVR_OffHand)) + (self->weapon2 * (xHand == G->cVR_OffHand));
	F (OFS_RETURN) = qc::getHolsterWeapon (self, hs);
	bi::dprint (bi::sprintf (qstr::weapon_wheel_hand_g_holster_g, xHand, slot, was, t34, held, F (OFS_RETURN)));
	// };
}

// vr_flatholster.qc:576
float VR_FlatHolster_Impulses ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlatHolster_Impulses);
	const Ent self = game::self ();
	float imp, ternary, ternary_77501, ternary_77502, ternary_77503, droppedOff, droppedMain, hand, ternary_77507, i, b,
	    hs, ternary_77511, t0, t1;
	// float imp = self.impulse;
	imp = self->impulse;
	// if(((imp >= 60 && imp <= 79) || (imp >= 81 && imp <= 89) || (imp >= 24 && imp <= 38)) && VR_FlatPlay(self))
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
		// self.impulse = 0;
		self.set (&qfields::impulse, 0.0f);
		// if(self.health <= 0)
		if (self->health <= 0.0f)
		{
			// return TRUE;
			return G->TRUE_;
		}
		// if(imp >= 86)
		if (imp >= 86.0f)
		{
			// vr_flatholster_keys++;
			G->vr_flatholster_keys = G->vr_flatholster_keys + 1.0f;
			// if(!VR_FlatHolsters(self))
			t0 = qc::VR_FlatHolsters (G->self);
			if (!QI (t0))
			{
				// dprint(sprintf("flat holsters: impulse %g: the holsters are off\n", imp));
				bi::dprint (bi::sprintf (qstr::flat_holsters_impulse_g_the_holsters, imp));
				// return TRUE;
				return G->TRUE_;
			}
			// else if(imp <= 87)
			if (imp <= 87.0f)
			{
				// VR_FlatHolster_Cycle(imp == 86 ? cVR_OffHand : cVR_MainHand);
				if (imp == 86.0f)
				{
					ternary = G->cVR_OffHand;
				}
				else
				{
					ternary = G->TRUE_;
				}
				qc::VR_FlatHolster_Cycle (ternary);
				// return TRUE;
				return G->TRUE_;
			}
			// VR_FlatHolster_Put(imp == 88 ? cVR_OffHand : cVR_MainHand);
			if (imp == 88.0f)
			{
				ternary_77501 = G->cVR_OffHand;
			}
			else
			{
				ternary_77501 = G->TRUE_;
			}
			qc::VR_FlatHolster_Put (ternary_77501);
			// return TRUE;
			return G->TRUE_;
		}
		// if(imp <= 38)
		if (imp <= 38.0f)
		{
			// if(VR_FlatHolster_Pair(imp - 24))
			t0 = qc::VR_FlatHolster_Pair (imp - 24.0f) != 0.0f;
			if (QI (t0))
			{
				// VR_FlatHolster_SwapHolsters(vr_flatholster_pa, vr_flatholster_pb);
				qc::VR_FlatHolster_SwapHolsters (self, G->vr_flatholster_pa, G->vr_flatholster_pb);
			}
			// return TRUE;
			return G->TRUE_;
		}
		// if(imp == 84 || imp == 85)
		if ((imp == 84.0f) || (imp == 85.0f))
		{
			// VR_RevGrip_Flip(imp == 84 ? cVR_OffHand : cVR_MainHand); // FLIP GRIP: as the eject button's flip (vr_revgrip.qc)
			if (imp == 84.0f)
			{
				ternary_77502 = G->cVR_OffHand;
			}
			else
			{
				ternary_77502 = G->TRUE_;
			}
			qc::VR_RevGrip_Flip (self, ternary_77502);
			// return TRUE;
			return G->TRUE_;
		}
		// if(imp == 82 || imp == 83)
		if ((imp == 82.0f) || (imp == 83.0f))
		{
			// VR_FlatHolster_Unload(imp == 82 ? cVR_OffHand : cVR_MainHand);
			if (imp == 82.0f)
			{
				ternary_77503 = G->cVR_OffHand;
			}
			else
			{
				ternary_77503 = G->TRUE_;
			}
			qc::VR_FlatHolster_Unload (ternary_77503);
			// return TRUE;
			return G->TRUE_;
		}
		// if(imp == 81)
		if (imp == 81.0f)
		{
			// float droppedOff = VR_Forcegrab_FlatDropHand(cVR_OffHand);
			droppedOff = qc::VR_Forcegrab_FlatDropHand (G->cVR_OffHand);
			// float droppedMain = VR_Forcegrab_FlatDropHand(cVR_MainHand);
			droppedMain = qc::VR_Forcegrab_FlatDropHand (G->TRUE_);
			// vr_flatholster_drops += droppedOff + droppedMain;
			G->vr_flatholster_drops = G->vr_flatholster_drops + (droppedOff + droppedMain);
			// dprint(sprintf("flat holsters: DROP BOTH: off hand %g, main hand %g\n", droppedOff, droppedMain));
			bi::dprint (bi::sprintf (qstr::flat_holsters_drop_both_off_hand, droppedOff, droppedMain));
			// return TRUE;
			return G->TRUE_;
		}
		// if(imp == 78 || imp == 79)
		if ((imp == 78.0f) || (imp == 79.0f))
		{
			// float hand = imp == 78 ? cVR_OffHand : cVR_MainHand;
			if (imp == 78.0f)
			{
				ternary_77507 = G->cVR_OffHand;
			}
			else
			{
				ternary_77507 = G->TRUE_;
			}
			hand = ternary_77507;
			// if(VR_Forcegrab_FlatDropHand(hand))
			t0 = qc::VR_Forcegrab_FlatDropHand (hand) != 0.0f;
			if (QI (t0))
			{
				// vr_flatholster_drops++;
				G->vr_flatholster_drops = G->vr_flatholster_drops + 1.0f;
			}
			// return TRUE;
			return G->TRUE_;
		}
		// float i = floor((imp - 60) / 3);
		i = qbi::floor ((imp - 60.0f) / 3.0f);
		// float b = imp - 60 - i * 3;
		b = (imp - 60.0f) - (i * 3.0f);
		// float hs = VR_FlatHolster_Hotspot(i);
		hs = qc::VR_FlatHolster_Hotspot (i);
		// if(b == 1)
		if (b == 1.0f)
		{
			// VR_FlatHolster_Drop(hs);
			qc::VR_FlatHolster_Drop (self, hs);
			// return TRUE;
			return G->TRUE_;
		}
		// VR_FlatHolster_Swap(hs, b == 0 ? cVR_OffHand : cVR_MainHand);
		if (b == 0.0f)
		{
			ternary_77511 = G->cVR_OffHand;
		}
		else
		{
			ternary_77511 = G->TRUE_;
		}
		qc::VR_FlatHolster_Swap (hs, ternary_77511);
		// return TRUE;
		return G->TRUE_;
	}
#ifdef QVR_TESTS
	// if(imp == 80 && !deathmatch && !coop)
	t0 = (imp == 80.0f) && (!G->deathmatch);
	if (t0 && (!G->coop))
	{
		// self.impulse = 0;
		self.set (&qfields::impulse, 0.0f);
		// VR_FlatHolster_TestPickup();
		qc::VR_FlatHolster_TestPickup ();
		// return TRUE;
		return G->TRUE_;
	}
#endif
	// if(VR_FlatHolsters(self) &&
	t0 = qc::VR_FlatHolsters (G->self);
	t1 = t0 != 0.0f;
	if (QI (t1))
	{
		// ((imp >= 1 && imp <= 8) || imp == 10 || imp == 12 || imp == 15 || imp == 16 || imp == 225 || imp == 226))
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
		// self.impulse = 0;
		self.set (&qfields::impulse, 0.0f);
		// vr_flatholster_blocked++;
		G->vr_flatholster_blocked = G->vr_flatholster_blocked + 1.0f;
		// dprint(sprintf("flat holsters: impulse %g does nothing (the holster menu: the wheel's button)\n", imp));
		bi::dprint (bi::sprintf (qstr::flat_holsters_impulse_g_does_nothing, imp));
		// return TRUE;
		return G->TRUE_;
	}
	// return FALSE;
	return 0.0f;
}

#ifdef QVR_TESTS
// vr_flatholster.qc:676
void VR_FlatHolster_TestPickup ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlatHolster_TestPickup);
	float t7 = F (77515); // (read before written on a path: the VM's slot)
	float wasMain, wasOff, oldHand, taken, ternary, t4, t5, t9;
	int t11 = I (82165); // (read before written on a path: the VM's slot)
	int p, e, oself, ternary_77507, t0, t10;
	// entity p = self;
	p = G->self.ofs ();
	// entity e = spawn();
	e = bi::spawn ().ofs ();
	// e.classname = "weapon_supershotgun";
	Ent (e).set (&qfields::classname, qstr::weapon_supershotgun);
	// setorigin(e, p.origin);
	bi::setorigin (Ent (e), E (p)->origin);
	// entity oself = self;
	oself = G->self.ofs ();
	// self = e;
	G->self = Ent (e);
	// weapon_supershotgun();
	qc::weapon_supershotgun (game::self ());
	// self = oself;
	G->self = Ent (oself);
	// float wasMain = VRGetEntWeapon(p, cVR_MainHand), wasOff = VRGetEntWeapon(p, cVR_OffHand);
	t0 = QI (E (p)->weapon);
	wasMain = QF (t0) + (E (p)->weapon2 * 0.0f);
	t4 = E (p)->weapon2;
	wasOff = (E (p)->weapon * 0.0f) + t4;
	// float oldHand = p.touchinghand;
	oldHand = E (p)->touchinghand;
	// p.touchinghand = cVR_FakeHand;
	Ent (p).set (&qfields::touchinghand, G->VR_ATT_DAGGER_);
	// other = p;
	G->other = Ent (p);
	// self = e;
	G->self = Ent (e);
	// if(e.touch)
	if (E (e)->touch)
	{
		// e.touch();
		QCALLD (E (e)->touch);
	}
	// self = oself;
	G->self = Ent (oself);
	// p.touchinghand = oldHand;
	Ent (p).set (&qfields::touchinghand, oldHand);
	// float taken = e.model == string_null || VRGetEntWeapon(p, cVR_MainHand) != wasMain || VRGetEntWeapon(p, cVR_OffHand) != wasOff;
	t10 = QI (QCPP_SEQ (E (e)->model, G->string_null));
	if (!t10)
	{
		t5 = E (p)->weapon;
		t7 = (t5 + (E (p)->weapon2 * 0.0f)) != wasMain;
	}
	t10 = QI (QF (t10) || t7);
	if (!t10)
	{
		t9 = E (p)->weapon2;
		t11 = QI (((E (p)->weapon * 0.0f) + t9) != wasOff);
	}
	taken = QF (t10) || QF (t11);
	// vr_flatholster_pickup_left = taken ? 2 : 1;
	if (taken != 0.0f)
	{
		ternary = 2.0f;
	}
	else
	{
		ternary = 1.0f;
	}
	G->vr_flatholster_pickup_left = ternary;
	// bprint(sprintf("flatholster pickup: hands %g %g, the super shotgun %s\n", wasMain, wasOff, taken ? "taken" : "left lying"));
	if (taken != 0.0f)
	{
		ternary_77507 = qstr::taken.id ();
	}
	else
	{
		ternary_77507 = qstr::left_lying.id ();
	}
	bi::bprint (bi::sprintf (qstr::flatholster_pickup_hands_g_g_the, wasMain, wasOff, ternary_77507));
	// if(!taken)
	if (!QI (taken))
	{
		// remove(e);
		bi::remove (Ent (e));
	}
	// };
}
#endif
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_FlatHolsters ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_FlatHolsters (Ent (I (OFS_PARM0)));
}
void VR_FlatHolster_Hotspot ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_FlatHolster_Hotspot (F (OFS_PARM0));
}
void VR_FlatHolster_Swap ()
{
	float* const qg = qcvm->globals;
	qc::VR_FlatHolster_Swap (F (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void VR_FlatHolster_Drop ()
{
	float* const qg = qcvm->globals;
	qc::VR_FlatHolster_Drop (game::self (), F (OFS_PARM0));
	QCPP_DONEG ();
}
void VR_FlatHolster_Set ()
{
	float* const qg = qcvm->globals;
	qc::VR_FlatHolster_Set (game::self (), F (OFS_PARM0), F (OFS_PARM1), F (OFS_PARM2), Ent (I (OFS_PARM3)));
	QCPP_DONEG ();
}
void VR_FlatHolster_SwapHolsters ()
{
	float* const qg = qcvm->globals;
	qc::VR_FlatHolster_SwapHolsters (game::self (), F (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void VR_FlatHolster_Pair ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_FlatHolster_Pair (F (OFS_PARM0));
}
void VR_FlatHolster_Unload ()
{
	float* const qg = qcvm->globals;
	qc::VR_FlatHolster_Unload (F (OFS_PARM0));
	QCPP_DONEG ();
}
void VR_FlatHolster_From ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_FlatHolster_From (game::self (), F (OFS_PARM0));
}
void VR_FlatHolster_Remember ()
{
	float* const qg = qcvm->globals;
	qc::VR_FlatHolster_Remember (game::self (), F (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void VR_FlatHolster_FreeFor ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_FlatHolster_FreeFor (game::self (), F (OFS_PARM0), F (OFS_PARM1), F (OFS_PARM2));
}
void VR_FlatHolster_KeyHandOk ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_FlatHolster_KeyHandOk (F (OFS_PARM0));
}
void VR_FlatHolster_Cycle ()
{
	float* const qg = qcvm->globals;
	qc::VR_FlatHolster_Cycle (F (OFS_PARM0));
	QCPP_DONEG ();
}
void VR_FlatHolster_DrawInto ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_FlatHolster_DrawInto (F (OFS_PARM0), F (OFS_PARM1));
}
void VR_FlatHolster_Put ()
{
	float* const qg = qcvm->globals;
	qc::VR_FlatHolster_Put (F (OFS_PARM0));
	QCPP_DONEG ();
}
void VR_Wheel_Pick ()
{
	float* const qg = qcvm->globals;
	qc::VR_Wheel_Pick (F (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void VR_FlatHolster_Impulses ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_FlatHolster_Impulses ();
}
#ifdef QVR_TESTS
void VR_FlatHolster_TestPickup ()
{
	float* const qg = qcvm->globals;
	qc::VR_FlatHolster_TestPickup ();
	QCPP_DONEG ();
}
#endif
} // namespace qct
