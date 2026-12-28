// vr_wpnforcegrab.cpp -- the game code of QuakeC's vr_wpnforcegrab.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "world.h" // (MOVE_)
#include "game_consts.h"
#include "decls/vr.h"
#include "decls/frikbot.h"
#include "decls/vr_carry.h"
#include "decls/vr_reload.h"
#include "decls/vr_run.h"
#include "decls/vr_util.h"
#include "decls/vr_wpnholster.h"
#include "decls/weapons.h"
#include "gview/vr_wpnforcegrab.h"
#include "game_fields.h"
#include "game_ent.h"
#include "vr_radiuslist.h"
#include "../vr/tunables/vr_tunables_misc_f.hpp"
#include "vr/vr_weapon_ids.h"

namespace
{
namespace fld
{
constexpr int movetype = 8;
constexpr int avelocity = 22;
constexpr int velocity_z = 18;
constexpr int avelocity_y = 23;
constexpr int avelocity_z = 24;
} // namespace fld
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_Forcegrab_GetTarget = 955;
constexpr int VR_Forcegrab_Set = 956;
constexpr int VR_Forcegrab_IsHandBusy = 957;
constexpr int VR_Hand_Free = 958;
constexpr int VR_Forcegrab_IsPulling = 959;
constexpr int VR_Forcegrab_WaitsForRelease = 960;
constexpr int VR_Forcegrab_SetPulled = 961;
constexpr int VR_Forcegrab_Reset = 962;
constexpr int VR_Forcegrab_Centre = 963;
constexpr int VR_Forcegrab_GrabPoint = 964;
constexpr int VR_Weapon_Spent = 965;
constexpr int VR_EnemyGun_DepletedSkipped = 966;
constexpr int VR_Forcegrab_IsEligible = 967;
constexpr int VR_Forcegrab_FindTarget = 968;
constexpr int VR_Forcegrab_FindTargetAlong = 969;
constexpr int VR_Forcegrab_Flicked = 970;
constexpr int VR_Forcegrab_Restore = 971;
constexpr int VR_Forcegrab_FlatFree = 972;
constexpr int VR_Forcegrab_FlatGrab = 973;
constexpr int VR_Forcegrab_FlatPreview = 974;
constexpr int VR_Forcegrab_FlatDropHand = 975;
constexpr int VR_Forcegrab_FlatDrop = 976;
constexpr int VR_Forcegrab_CanCatch = 977;
constexpr int VR_Forcegrab_Distances = 978;
constexpr int VR_Forcegrab_Catch = 979;
constexpr int VR_Forcegrab_Miss = 980;
constexpr int VR_Forcegrab_FlightThink = 981;
constexpr int VR_Forcegrab_Launch = 982;
constexpr int VR_Forcegrab_PortalTest = 983;
constexpr int VR_Forcegrab_HandFrame = 984;
constexpr int W_Frame_Forcegrab = 985;
constexpr int VR_PickupObj_Handtouch = 826;
constexpr int weapon_touch = 835;
constexpr int VR_Carry_Handtouch = 1073;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm at {53810}; // " at "
constexpr game::StrImm drop {54173}; // "drop"
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm flat_drop {54171}; // "flat drop"
constexpr game::StrImm flat_drop_hand_g_let_go {54172}; // "flat drop: hand %g let go of its stuck blade\n"
constexpr game::StrImm flat_drop_neither_hand_holds_anything {54176}; // "flat drop: neither hand holds anything\n"
constexpr game::StrImm flat_drop_s_let_go_by {54174}; // "flat drop: %s let go by hand %g%s\n"
constexpr game::StrImm flat_drop_weapon_g_out_of {54170}; // "flat drop: weapon %g out of hand %g\n"
constexpr game::StrImm flat_grab_neither_hand_is_free {54168}; // "flat grab: neither hand is free\n"
constexpr game::StrImm flat_grab_nothing_to_take_where {54169}; // "flat grab: nothing to take where you look\n"
constexpr game::StrImm flies {54192}; // " flies "
constexpr game::StrImm force_grab {54191}; // "force grab: "
constexpr game::StrImm force_grab_arrived {54187}; // "force grab: arrived, "
constexpr game::StrImm force_grab_catch_haptic_hand {54183}; // "force grab: catch haptic, hand "
constexpr game::StrImm force_grab_caught {54181}; // "force grab: caught "
constexpr game::StrImm force_grab_hand_g_free_g {54188}; // "force grab: hand %g free %g, gripping %g, grip pressed %...."
constexpr game::StrImm force_grab_missed {54184}; // "force grab: missed "
constexpr game::StrImm force_grab_portal_pull_cancelled_object {
    54185}; // "force grab: portal pull cancelled, object dropped in its ..."
constexpr game::StrImm forcegrab {54164}; // "forcegrab"
constexpr game::StrImm forcegrab_off_while_climbing_nl {54198}; // "forcegrab: off while climbing\n"
constexpr game::StrImm forcegrab_s_behind_s_skipped_nl {54166}; // "forcegrab: %s behind %s, skipped\n"
constexpr game::StrImm forcegrab_wav {54190}; // "forcegrab.wav"
constexpr game::StrImm from_the_hand_nl {54180}; // " from the hand\n"
constexpr game::StrImm grab_point {54177}; // "grab point "
constexpr game::StrImm handle {54178}; // ", handle "
constexpr game::StrImm it_was_held_in_both {54175}; // " (it was held in both)"
constexpr game::StrImm middle {54179}; // ", middle "
constexpr game::StrImm nl {53510}; // "\n"
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm portalpulltest_eligible_g_cos_g_cone {54195}; // "portalpulltest: eligible=%g cos=%g cone=%g hand=%v aim=%v\n"
constexpr game::StrImm portalpulltest_gate_g_flight_g_nl {54197}; // "portalpulltest: gate=%g flight=%g\n"
constexpr game::StrImm portalpulltest_selected_g_image_v_point {54196}; // "portalpulltest: selected=%g image=%v point=%v\n"
constexpr game::StrImm progs_gib1_mdl {53702}; // "progs/gib1.mdl"
constexpr game::StrImm s {54182}; // " s: "
constexpr game::StrImm s_nl {54194}; // " s\n"
constexpr game::StrImm thrown_weapon {53762}; // "thrown_weapon"
constexpr game::StrImm units_in {54193}; // " units in "
constexpr game::StrImm vr_ag_weapon {54163}; // "vr_ag_weapon"
constexpr game::StrImm walltorch_pulled_out_by_a_force {54189}; // "walltorch: pulled out by a force grab\n"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;

// gripgrab (a player's wish, 2026-12-20: "I keep expecting the 'Force Pull' item button to be the grip button, due to
// games like HL: Alyx"): vr_forcegrab_button, the player's own (a per-player preference): what locks a force grab on, 0
// the trigger, 1 the grip. The buttons as bits: in .*hand_fglocked the one that locked (the trigger's is the
// TRUE it was), in .*hand_fgrearm those to let go of before the next.
constexpr int fgTrigger = 1;
constexpr int fgGrip = 2;
constexpr int fgBoth = fgTrigger | fgGrip;
constexpr float fgFresh = 0.125f; // s a squeeze is fresh (VR_HandGrabUtil_StartedHandGrabbing's)
constexpr float fgSettle = 0.05f; // s after the squeeze it locks: what the hand is at takes it first (the next frames' touches)
constexpr float fgPunchSpeed = 1.5f; // m/s towards the thing: the closed hand is a fist, no pull
constexpr float fgKnuckles = 0.7f; // the closed hand within 45 degrees of the thing: a fist held at it
constexpr float fgFlickRise = 0.5f; // of its speed, upwards (30 degrees): a flick, not a fist drawn back
constexpr float fgWindUpTurn = 2.0f; // times the flick's turn, while it is drawn back
constexpr int bitOffGrip = 1 << 1; // QVR_VRBITS0_OFFHAND_GRABBING
constexpr int bitMainGrip = 1 << 3; // QVR_VRBITS0_MAINHAND_GRABBING
constexpr int bit2hAiming = 1 << 5; // QVR_VRBITS0_2H_AIMING
constexpr float hs2hGrabMain = 2.0f; // QVR_HS_MAINHAND_2H_GRAB (1 the off hand's, 0 none): the hands 5 to 25 units apart
constexpr float hsHandSwitch = 7.0f; // QVR_HS_HAND_SWITCH: nearer, armed or not

bool fgGripping (Ent p, bool off)
{
	return ((int)p->vrbits0 & (off ? bitOffGrip : bitMainGrip)) != 0;
}

// The button that locks a force grab on for `p`.
int fgButton (Ent p)
{
	QCPP_VM ();
	return bi::clientpref (p, G->cvarh_vr_forcegrab_button) == 1.0f ? fgGrip : fgTrigger;
}

// It, held now (0: not).
int fgHeld (Ent p, bool off, int button)
{
	const bool held = button == fgGrip ? fgGripping (p, off) : (off ? p->button3 : p->button0) != 0.0f;
	return held ? button : 0;
}

// vr_forcegrab_leniency, the player's own: the cone's width and the reach together times this (1 as made). Held within
// the tunables' ends here, on the server, so no client reaches across a map.
float fgLeniency (Ent p)
{
	QCPP_VM ();
	return qbi::min_ (qbi::max_ (bi::clientpref (p, G->cvarh_vr_forcegrab_leniency), qvr::vr_forcegrab_lenient_least.value),
	                  qvr::vr_forcegrab_lenient_most.value);
}

// How far, and how far off the aim, a player's force grab finds a thing: the hand's numbers or the flat screen's view's
// (forcegrab3), either times the player's leniency.
struct FgReach
{
	float distance, cone; // units, degrees
};
FgReach fgReach (Ent p)
{
	QCPP_VM ();
	const float lenient = fgLeniency (p);
	if (qc::VR_FlatPlay (p) != 0.0f)
	{
		return {qvr::vr_forcegrab_flat_distance.value * lenient, qvr::vr_forcegrab_flat_cone.value * lenient};
	}
	return {qbi::cvar_hget (G->cvarh_vr_forcegrab_distance) * lenient,
	        qbi::cvar_hget (G->cvarh_vr_forcegrab_cone) * lenient};
}

// The grip is something else's until it opens.
void fgGripTaken (Ent p, bool off)
{
	const float wait = off ? p->offhand_fgrearm : p->mainhand_fgrearm;
	p.set (off ? &qfields::offhand_fgrearm : &qfields::mainhand_fgrearm, (float)((int)wait | fgGrip));
}

// A punch's wind-up (the button Grip: the closed hand is a fist too): the knuckles at the thing, the hand going away
// from it without rising as a flick does. An open palm's hand drawn back (the aim Palm) is none: its fingers are up.
bool fgWindUp (Ent p, bool off, glm::vec3 toThing)
{
	QCPP_VM ();
	if (fgButton (p) != fgGrip)
	{
		return false;
	}
	const glm::vec3 vel = off ? p->offhandvel : p->handvel;
	const float speed = qbi::vlen (vel);
	if (speed < qbi::cvar_hget (G->cvarh_vr_forcegrab_flick_speed) || qdot (vel, toThing) >= 0.0f ||
	    vel.z >= speed * fgFlickRise)
	{
		return false;
	}
	const glm::vec3 fingers = bi::makevectors (off ? p->offhandrot : p->handrot).forward;
	return qdot (fingers, qbi::normalize (toThing)) > fgKnuckles;
}

// Whether the closing hand is at a use of its own: a holster or a pouch (empty too), the other hand's gun.
bool fgGripNear (Ent p, bool off)
{
	const float hotspot = off ? p->offhand_hotspot : p->mainhand_hotspot;
	const bool otherArmed = (off ? p->weapon : p->weapon2) != 0.0f;
	return (hotspot > hs2hGrabMain && (hotspot != hsHandSwitch || otherArmed)) ||
	       (otherArmed && ((int)p->vrbits0 & bit2hAiming) != 0);
}
} // namespace

namespace qc
{

// vr_wpnforcegrab.qc:42
Ent VR_Forcegrab_GetTarget (Ent self, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Forcegrab_GetTarget);
	if (xHand == qk::cVR_OffHand)
	{
		return self->offhand_fgtarget;
	}
	return self->mainhand_fgtarget;
}

// vr_wpnforcegrab.qc:48
void VR_Forcegrab_Set (Ent self, float xHand, Ent xTarget, float xLocked)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Forcegrab_Set);
	if (xHand == qk::cVR_OffHand)
	{
		self.set (&qfields::offhand_fgtarget, xTarget);
		self.set (&qfields::offhand_fglocked, xLocked);
		return;
	}
	self.set (&qfields::mainhand_fgtarget, xTarget);
	self.set (&qfields::mainhand_fglocked, xLocked);
}

// vr_wpnforcegrab.qc:63
float VR_Forcegrab_IsHandBusy (Ent xPlayer, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Forcegrab_IsHandBusy);
	// (gripgrab: locked on by its grip the hand stays free for what comes into its reach: that use of the grip wins)
	const float locked = xHand == qk::cVR_OffHand ? E (xPlayer)->offhand_fglocked : E (xPlayer)->mainhand_fglocked;
	return (float)((int)locked & fgTrigger);
}

// vr_wpnforcegrab.qc:78
float VR_Hand_Free (Ent xPlayer, float xHand, float xAllow)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Hand_Free);
	float ternary;
	if (!QI (qc::VRIsHandEmpty (xPlayer, xHand)))
	{
		return 0.0f;
	}
	// sysweap (B Dual 3): a hand steadying its own weapon (weaponanygrip: on its hotspot or anywhere along it, its client's
	// twohand::helpKind) is busy: closing on its foregrip never reads as a fresh free-hand grab (a PvP pull, a pickup).
	// Callers allowing a busy hand or a hand on a gun's grip (VR_HANDFREE_BUSY, VR_HANDFREE_GUNGRIP) keep it free.
	constexpr int allowBusy = 1, allowGunGrip = 8; // VR_HANDFREE_BUSY, VR_HANDFREE_GUNGRIP
	if (!((int)xAllow & (allowBusy | allowGunGrip)) && bi::weaponanygrip (xPlayer, xHand) != 0.0f)
	{
		return 0.0f;
	}
	if (xHand == qk::cVR_OffHand)
	{
		ternary = E (xPlayer)->vr_hold_kind_off;
	}
	else
	{
		ternary = E (xPlayer)->vr_hold_kind_main;
	}
	float k = ternary;
	if ((k != qk::VR_HOLD_NONE) && !(float)((int)xAllow & (int)qk::VR_HANDFREE_BUSY) &&
	    !((float)((int)xAllow & (int)qk::VR_HANDFREE_FOE) && (k == qk::VR_HOLD_FOE)) &&
	    !((float)((int)xAllow & (int)qk::VR_HANDFREE_GUNGRIP) &&
	      ((k == qk::VR_HOLD_SSGGRIP) || (k == qk::VR_HOLD_MAGREHOLD))))
	{
		return 0.0f;
	}
	return (float)((int)xAllow & (int)qk::VR_HANDFREE_LOCKED) || !qc::VR_Forcegrab_IsHandBusy (xPlayer, xHand);
}

// vr_wpnforcegrab.qc:95
float VR_Forcegrab_IsPulling (Ent self, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Forcegrab_IsPulling);
	int pulled = self->mainhand_fgpulled.ofs ();
	if (xHand == qk::cVR_OffHand)
	{
		pulled = self->offhand_fgpulled.ofs ();
	}
	return (pulled != G->world.ofs ()) && (E (pulled)->fg_state == 1.0f) && (E (pulled)->fg_player == self) &&
	       (E (pulled)->fg_hand == xHand);
}

// vr_wpnforcegrab.qc:102
// (gripgrab: the buttons to let go of, of which xHeld are held: those no longer held are forgotten)
float VR_Forcegrab_WaitsForRelease (Ent self, float xHand, float xHeld)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Forcegrab_WaitsForRelease);
	const bool off = xHand == qk::cVR_OffHand;
	const float wait = off ? self->offhand_fgrearm : self->mainhand_fgrearm;
	const float still = (float)((int)wait & (int)xHeld);
	if (still != wait)
	{
		self.set (off ? &qfields::offhand_fgrearm : &qfields::mainhand_fgrearm, still);
	}
	return still;
}

// vr_wpnforcegrab.qc:115
void VR_Forcegrab_SetPulled (Ent self, float xHand, Ent xPulled)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Forcegrab_SetPulled);
	if (xHand == qk::cVR_OffHand)
	{
		self.set (&qfields::offhand_fgpulled, xPulled);
		self.set (&qfields::offhand_fgrearm, (float)fgBoth);
		return;
	}
	self.set (&qfields::mainhand_fgpulled, xPulled);
	self.set (&qfields::mainhand_fgrearm, (float)fgBoth);
}

// vr_wpnforcegrab.qc:129
void VR_Forcegrab_Reset (Ent xPlayer)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Forcegrab_Reset);
	xPlayer.set (&qfields::offhand_fgtarget, G->world);
	xPlayer.set (&qfields::offhand_fglocked, 0.0f);
	xPlayer.set (&qfields::mainhand_fgtarget, G->world);
	xPlayer.set (&qfields::mainhand_fglocked, 0.0f);
	xPlayer.set (&qfields::offhand_fgpulled, G->world);
	xPlayer.set (&qfields::mainhand_fgpulled, G->world);
	xPlayer.set (&qfields::offhand_fgrearm, 0.0f);
	xPlayer.set (&qfields::mainhand_fgrearm, 0.0f);
}

// vr_wpnforcegrab.qc:147
glm::vec3 VR_Forcegrab_Centre (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Forcegrab_Centre);
	return bi::modelcentre (e);
}

// vr_wpnforcegrab.qc:154
glm::vec3 VR_Forcegrab_GrabPoint (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Forcegrab_GrabPoint);
	return bi::forcegrabpoint (e);
}

// vr_wpnforcegrab.qc:169
float VR_Weapon_Spent (float xWid, Ent xInst)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Weapon_Spent);
	// (the flare gun: both flares out)
	if ((xInst == G->world) || !(qc::VR_IsEnemyGun (xWid) || (xWid == WID_CHAINSAW) || (xWid == WID_FLAREGUN)))
	{
		return 0.0f;
	}
	return E (xInst)->wi_clip <= 0.0f;
}

// vr_wpnforcegrab.qc:183
float VR_EnemyGun_DepletedSkipped (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_EnemyGun_DepletedSkipped);
	float t0 = E (e)->vr_depleted;
	if (!(t0 != 0.0f))
	{
		F (OFS_RETURN) = qc::VR_Reload_MagEmpty (e);
	}
	return (t0 || F (OFS_RETURN)) && !qbi::cvar_hget (G->cvarh_vr_enemy_weapon_depleted_loot);
}

// vr_wpnforcegrab.qc:188
float VR_Forcegrab_IsEligible (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Forcegrab_IsEligible);
	// return VR_Grab_CanTake(world, e, VR_GRAB_FORCE); (sysitems2: one set of grab rules, vr_wpnforcegrab.cpp)
	return qc::VR_Grab_CanTake (G->world, e, VR_GRAB_FORCE);
}

// sysitems2 (sysaudit A Props 10): whether `player` may take `e` by a VR hand's touch (VR_GRAB_HAND: VR_Carry_Handtouch),
// the flat grab (VR_GRAB_FLAT: VR_FlatGrab_IsEligible, after its own let-go window) or the force grab (VR_GRAB_FORCE:
// VR_Forcegrab_IsEligible; `player` unused). One table of rules (C++ only, no table line); where the three ways differ,
// the row says so (archive/ROUND26.md, "sysitems2"). A VR hand's own .handtouch decides the rest for it: a stuck thing gripped as
// stuck (VR_Embed_Grip), a force grab's catch taking a thing in flight, a refused one nudged.
float VR_Grab_CanTake (Ent player, Ent e, float how)
{
	QCPP_VM ();
	constexpr float solidNot = 0.0f; // SOLID_NOT
	const bool flat = how == VR_GRAB_FLAT;
	// Nothing to take: the world, a thing with no model (all three ways).
	if (e == G->world || QCPP_SEQ (e->model, G->string_null))
	{
		return 0.0f;
	}
	// A VR hand: anything nobody carries (another hand's, another player's, its own other hand's: carried two-handed by
	// VR_Carry_Take2H, not this).
	if (how == VR_GRAB_HAND)
	{
		return e->carry_player == G->world ? 1.0f : 0.0f;
	}
	// Flat and force: not the taker, nor a thing in a force grab's flight, being tugged out (VR_AxeStick), held stuck
	// (VR_Embed), an armed monster's own weapon.
	if (e == player || e->fg_state != 0.0f || qc::VR_AxeStick_Tugging (e) != 0.0f || qc::VR_Embed_Held (e) != 0.0f ||
	    QCPP_SEQ (e->classname, qstr::vr_ag_weapon))
	{
		return 0.0f;
	}
	if (flat)
	{
		// The flat grab: a run's refusal before all; anything carried (force: not asked, as before).
		if (qc::VR_Run_RefusesEnt (e) != 0.0f || e->carry_player != G->world)
		{
			return 0.0f;
		}
		// A ragdoll: with Ragdoll Grab on, unless both hands hold it already (force: never).
		if (bi::isragdoll (e) != 0.0f)
		{
			if (qbi::cvar_hget (G->cvarh_vr_ragdoll_grab) < 1.0f)
			{
				return 0.0f;
			}
			const bool both = qc::VR_Carry_Held (player, 1.0f) == e && qc::VR_Carry_Held (player, 0.0f) == e;
			return both ? 0.0f : 1.0f;
		}
		// A wall torch: always (force: VR_WallTorch_ForceGrabbable).
		if (qc::VR_WallTorch_IsTorch (e) != 0.0f)
		{
			return 1.0f;
		}
		const bool solid = e->solid != solidNot;
		// A carry thing (a prop, a pickup object) with Carry on: by its carry (force: by its "forcegrab" prop key).
		const bool carryThing = e->handtouch == game::Fn (fnum::VR_Carry_Handtouch) ||
		                        e->handtouch == game::Fn (fnum::VR_PickupObj_Handtouch);
		if (carryThing && solid && qc::VR_Carry_On (e) != 0.0f)
		{
			return 1.0f;
		}
		// A thrown weapon, or a floating weapon pickup (never taken passively by body touch).
		const bool weaponPickup = e->handtouch == game::Fn (fnum::weapon_touch);
		if ((QCPP_SEQ (e->classname, qstr::thrown_weapon) || weaponPickup) && solid)
		{
			return 1.0f;
		}
		// sysitems2: a pickup a VR hand takes by touching it (a key, a powerup, an AD artifact or custom key, any item with
		// Carry off): its own touch decides, as for a VR hand (force: not, it has no flight to the hand).
		return qc::VR_Grab_TouchPickup (e);
	}
	// The force grab.
	if (bi::isragdoll (e) != 0.0f)
	{
		return 0.0f;
	}
	if (qc::VR_WallTorch_IsTorch (e) != 0.0f)
	{
		return qc::VR_WallTorch_ForceGrabbable (e);
	}
	// A dropped thing (a prop, a pickup object, a thrown weapon), or a floating weapon pickup.
	const bool dropped = ((int)e->flags & (int)qk::FL_FORCEGRABBABLE) != 0 || QCPP_SEQ (e->classname, qstr::thrown_weapon);
	const bool weaponPickup = e->handtouch == game::Fn (fnum::weapon_touch);
	if ((!dropped && !weaponPickup) || e->solid == solidNot)
	{
		return 0.0f;
	}
	if (!bi::propvalue (e, qstr::forcegrab) || qc::VR_EnemyGun_DepletedSkipped (e) != 0.0f ||
	    qc::VR_Run_RefusesEnt (e) != 0.0f)
	{
		return 0.0f;
	}
	// A gib: with Grab Gibs at 2 (vr_cvars.qc, once a frame).
	if (e->vr_gib != 0.0f && G->vr_grab_gibs_level < 2.0f)
	{
		return 0.0f;
	}
	// A dropped thing flying fast is not pulled (a live grenade is).
	const bool slow = ((int)e->flags & (int)qk::FL_ONGROUND) != 0 || qbi::vlen (e->velocity) < 300.0f;
	return (!dropped || slow || e->vr_grenade != 0.0f) ? 1.0f : 0.0f;
}

// sysitems2: a pickup taken by touching it (FL_ITEM with a .handtouch of its own, not a carry thing's) that a VR hand
// takes on a brush: a key, a powerup, armour or health with Carry off, AD's artifacts and custom pickups (their own
// ad_item_touch). Not a weapon pickup in deathmatch or coop (walked over for its ammo). C++ only, no table line.
float VR_Grab_TouchPickup (Ent e)
{
	QCPP_VM ();
	constexpr int flItem = 256; // FL_ITEM
	constexpr float solidNot = 0.0f;
	if (!((int)e->flags & flItem) || !e->handtouch || e->solid == solidNot || QCPP_SEQ (e->model, G->string_null))
	{
		return 0.0f;
	}
	if ((e->handtouch == game::Fn (fnum::VR_Carry_Handtouch) || e->handtouch == game::Fn (fnum::VR_PickupObj_Handtouch)) &&
	    qc::VR_Carry_On (e) != 0.0f)
	{
		return 0.0f; // (taken by its carry: the carry thing's own row)
	}
	if (e->handtouch == game::Fn (fnum::weapon_touch) && (G->deathmatch != 0.0f || G->coop != 0.0f))
	{
		return 0.0f;
	}
	return 1.0f;
}

// vr_wpnforcegrab.qc:238
// The hand's target along the one way it aims, the player's own choice (vr_forcegrab_aim, his note 2026-12-20: "having
// both the open palm and finger direction work at the same time ... can lead to unexpected results"): 0 where the fingers
// point (the hand's forward), 1 where the palm faces. The palm faces out of the hand's side: the right controller's left,
// the left controller's right (the main hand is the right controller, left-handed too; vr_grip_default.cpp's palm normal).
// v_forward is left the hand's forward, as before. On a flat screen either hand aims by the view, from the eyes.
Ent VR_Forcegrab_FindTarget (Ent self, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Forcegrab_FindTarget);
	if (qc::VR_FlatPlay (self) != 0.0f)
	{
		bi::makeforward (self->v_angle);
		return qc::VR_Forcegrab_FindTargetAlong (self, qc::VRGetHeadPos (self), G->v_forward);
	}
	const bool offHand = xHand == 0.0f;
	const glm::vec3 handRot = offHand ? self->offhandrot : self->handrot;
	const glm::vec3 handPos = offHand ? self->offhandpos : self->handpos;
	bi::makeforward (handRot);
	const glm::vec3 forward = G->v_forward;
	if (bi::clientpref (self, G->cvarh_vr_forcegrab_aim) != 1.0f)
	{
		return qc::VR_Forcegrab_FindTargetAlong (self, handPos, forward);
	}
	const glm::vec3 oldRight = G->v_right, oldUp = G->v_up;
	bi::makevectors (handRot);
	const glm::vec3 palm = offHand ? G->v_right : G->v_right * -1.0f;
	G->v_forward = forward;
	G->v_right = oldRight;
	G->v_up = oldUp;
	return qc::VR_Forcegrab_FindTargetAlong (self, handPos, palm);
}

// vr_wpnforcegrab.qc:245
Ent VR_Forcegrab_FindTargetAlong (Ent self, glm::vec3 handPos, glm::vec3 aim)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Forcegrab_FindTargetAlong);
	float t1 = F (77517); // (read before written on a path: the VM's slot)
	float t2 = F (78264); // (read before written on a path: the VM's slot)
	float range, minCos, bestScore, dist, cosAngle, score;
	int best, e, t0;
	glm::vec3 c;
	const FgReach reach = fgReach (self);
	range = reach.distance;
	minCos = qbi::cos (reach.cone * 0.0174532998f);
	best = G->world.ofs ();
	bestScore = 0.0f;
	RadiusList inCone = RadiusList::portalCone (handPos, range, aim, minCos);
	e = inCone.next ();
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		// (spares most a call: triggers)
		if (QCPP_SEQ (E (e)->model, G->string_null))
		{
		}
		else
		{
			c = bi::portal_pullimage (handPos, qc::VR_Forcegrab_Centre (Ent (e)));
			dist = qbi::vlen (c - handPos);
			if (dist < 1.0f)
			{
			}
			else
			{
				cosAngle = qdot (c - handPos, aim) / dist;
				t0 = QI (cosAngle < minCos);
				if (!t0)
				{
					t1 = !qc::VR_Forcegrab_IsEligible (Ent (e));
				}
				if (QF (t0) || t1)
				{
					// traceline(handPos, c, TRUE | MOVE_PORTALS, self);
				}
				else
				{
					bi::traceline (handPos, c, 4097.0f, self);
					const glm::vec3 centre = qc::VR_Forcegrab_Centre (Ent (e));
					QSETV (OFS_RETURN, centre);
					t0 = QI (qbi::vlen (G->trace_endpos - centre) > 8.0f);
					if (t0)
					{
						// (forcegrab3) Its middle hidden, its top may not be: a flat kit on a shelf over the head shows
						// its near edge past the shelf's lip, its middle under it (vrtutorial's lesson 5: the lip hid
						// the middle from nearly all the room's floor). The point of its top nearest the hand, a unit
						// in, reached within 2 units (the hand taken where the pull's image puts the thing).
						const glm::vec3 lo = E (e)->absmin, hi = E (e)->absmax;
						const glm::vec3 handThere = handPos + (centre - c);
						const glm::vec3 topAt (qbi::min_ (qbi::max_ (handThere.x, lo.x + 1.0f),
						                                  qbi::max_ (lo.x + 1.0f, hi.x - 1.0f)),
						                       qbi::min_ (qbi::max_ (handThere.y, lo.y + 1.0f),
						                                  qbi::max_ (lo.y + 1.0f, hi.y - 1.0f)),
						                       qbi::max_ (centre.z, hi.z - 1.0f));
						bi::traceline (handPos, c + (topAt - centre), 4097.0f, self);
						t0 = QI (qbi::vlen (G->trace_endpos - topAt) > 2.0f);
					}
					if (t0)
					{
					}
					else
					{
						t0 = QI (qbi::cvar_hget (G->cvarh_vr_forcegrab_bodies_block) != 0.0f);
						if (t0)
						{
							bi::traceline (handPos, c, MOVE_PORTALS, self);
							t1 = G->trace_ent.ofs () != e;
							t0 = QI ((G->trace_ent != G->world) && t1);
							if (t0)
							{
								t1 = (float)((int)E (G->trace_ent)->flags & (int)qk::FL_MONSTER);
								t2 = t1 != 0.0f;
								if (!QI (t2))
								{
									bi::isragdoll (G->trace_ent);
								}
								t1 = t1 || F (OFS_RETURN);
							}
							t0 = QI (QF (t0) && t1);
							if (t0)
							{
								// (a monster's model or box)
								t1 = G->trace_ent == E (e)->vr_stick_ent;
								if (QI (t1))
								{
									t2 = E (e)->vr_stick_kind == 3.0f || E (e)->vr_stick_kind == 4.0f;
								}
								t1 = !(t1 && t2);
							}
							if (QF (t0) && t1)
							{
								// (every frame an open hand points at it)
								t0 = QI (qbi::cvar_hget (G->cvarh_developer) >= 2.0f);
								if (!t0)
									goto s103002;
								bi::dprint (bi::sprintf (qstr::forcegrab_s_behind_s_skipped_nl,
								                         E (e)->classname.bits (),
								                         E (G->trace_ent)->classname.bits ()));
								goto s103002;
							}
						}
						score = cosAngle - (dist * 0.000199999995f);
						t1 = score > bestScore;
						if ((best == G->world.ofs ()) || t1)
						{
							best = e;
							bestScore = score;
						}
					}
				}
			}
		}
	s103002:
		e = inCone.next ();
	}
	return Ent (best);
}

// vr_wpnforcegrab.qc:312
float VR_Forcegrab_Flicked (Ent self, float xHand, Ent xTarget)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Forcegrab_Flicked);
	glm::vec3 tip;
	glm::vec3 v4 = (self->handpos * float (xHand != qk::cVR_OffHand)) +
	               (self->offhandpos * float (xHand == qk::cVR_OffHand));
	glm::vec3 v8 = (self->handpos * float (xHand != qk::cVR_OffHand)) +
	               (self->offhandpos * float (xHand == qk::cVR_OffHand));
	QSETV (OFS_RETURN, qc::VR_Forcegrab_Centre (xTarget));
	glm::vec3 back = v4 - bi::portal_pullimage (v8, QV (OFS_RETURN));
	const bool windUp = fgWindUp (self, xHand == qk::cVR_OffHand, -back); // (gripgrab: no flick but a sharp wrist's)
	back.z = 0.0f;
	glm::vec3 pull = qbi::normalize (qbi::normalize (back) + glm::vec3 (0.0f, 0.0f, 1.0f));
	float t3 = qdot ((self->handvel * float (xHand != qk::cVR_OffHand)) +
	                     (self->offhandvel * float (xHand == qk::cVR_OffHand)),
	                 pull);
	if (!windUp && t3 >= qbi::cvar_hget (G->cvarh_vr_forcegrab_flick_speed))
	{
		return 1.0f;
	}
	bi::makeforward (
	    (self->handrot * float (xHand != qk::cVR_OffHand)) + (self->offhandrot * float (xHand == qk::cVR_OffHand)));
	glm::vec3 w = (self->handavel * float (xHand != qk::cVR_OffHand)) +
	              (self->offhandavel * float (xHand == qk::cVR_OffHand));
	glm::vec3 f = G->v_forward;
	tip.x = (w.y * f.z) - (w.z * f.y);
	tip.y = (w.z * f.x) - (w.x * f.z);
	tip.z = (w.x * f.y) - (w.y * f.x);
	float t5 = qdot (tip, pull) * 57.2957802f;
	return float (t5 >= qbi::cvar_hget (G->cvarh_vr_forcegrab_flick_turn) * (windUp ? fgWindUpTurn : 1.0f));
}

// vr_wpnforcegrab.qc:340
void VR_Forcegrab_Restore (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Forcegrab_Restore);
	float ternary;
	e.set (&qfields::movetype, E (e)->fg_movetype);
	e.set (&qfields::solid, E (e)->fg_solid);
	e.set (&qfields::think, E (e)->fg_think);
	if (E (e)->fg_think)
	{
		ternary = G->time + 0.0199999996f;
	}
	else
	{
		ternary = 0.0f;
	}
	e.set (&qfields::nextthink, ternary);
	e.set (&qfields::fg_state, 0.0f);
	e.set (&qfields::fg_portal, 0.0f);
	bi::setorigin (e, E (e)->origin);
}

// vr_wpnforcegrab.qc:354
float VR_Forcegrab_FlatFree (Ent self, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Forcegrab_FlatFree);
	return qc::VR_Hand_Free (self, xHand, qk::VR_HANDFREE_LOCKED) && !qc::VR_Forcegrab_IsPulling (self, xHand);
}

// vr_wpnforcegrab.qc:364
void VR_Forcegrab_FlatGrab (Ent self, float xWant)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Forcegrab_FlatGrab);
	if ((!bi::clientpref (self, G->cvarh_vr_forcegrab_mode) || !self->ishuman) || self->health <= 0.0f)
	{
		return;
	}
	float xHand = qk::cVR_MainHand;
	if ((xWant >= 0.0f) && qc::VR_Forcegrab_FlatFree (self, xWant))
	{
		xHand = xWant;
	}
	else
	{
		if (!QI (qc::VR_Forcegrab_FlatFree (self, xHand)))
		{
			xHand = qk::cVR_OffHand;
			if (!QI (qc::VR_Forcegrab_FlatFree (self, xHand)))
			{
				bi::dprint (qstr::flat_grab_neither_hand_is_free);
				return;
			}
		}
	}
	int g_ = qc::VR_Forcegrab_FindTarget (self, xHand).ofs ();
	// (flatgrab: a big thing at the player's feet has its middle out of the cone: what H would take there)
	if (g_ == G->world.ofs ())
	{
		bi::makeforward (self->v_angle);
		g_ = qc::VR_FlatGrab_FindTarget (self, qc::VRGetHeadPos (self), G->v_forward).ofs ();
	}
	if (g_ == G->world.ofs () || !qc::VR_Forcegrab_IsEligible (Ent (g_)))
	{
		bi::dprint (qstr::flat_grab_nothing_to_take_where);
		return;
	}
	if (qc::VR_AxeStick_IsStuck (Ent (g_)) != 0.0f)
	{
		qc::VR_AxeStick_Tug (Ent (g_), self, xHand);
		return;
	}
	QSETV (OFS_PARM0, qc::VR_Forcegrab_GrabPoint (Ent (g_)));
	QSETV (OFS_PARM1, glm::vec3 (0.0f, 0.0f, 0.0f));
	F (OFS_PARM2) = qk::QVR_PARTICLE_PRESET_GUNFORCEGRAB;
	F (OFS_PARM3) = 1.0f;
	QCPP_BUILTIN (103178, 4, 67); // particle2
	qc::VR_Forcegrab_Launch (self, Ent (g_), xHand);
	qc::VR_Forcegrab_SetPulled (self, xHand, Ent (g_));
}

// vr_wpnforcegrab.qc:411
void VR_Forcegrab_FlatPreview (Ent self, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Forcegrab_FlatPreview);
	int best = G->world.ofs ();
	float t0 = qbi::cvar_hget (G->cvarh_vr_flat_grab_preview);
	bool t1 = (t0 != 0.0f) && !qc::VR_Forcegrab_IsPulling (self, xHand);
	if (t0 && t1 && (xHand == qk::cVR_MainHand || !qc::VR_Forcegrab_FlatFree (self, qk::cVR_MainHand)))
	{
		best = qc::VR_Forcegrab_FindTarget (self, xHand).ofs ();
	}
	qc::VR_Forcegrab_Set (self, xHand, Ent (best), 0.0f);
}

// vr_wpnforcegrab.qc:433
float VR_Forcegrab_FlatDropHand (float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Forcegrab_FlatDropHand);
	const Ent self = game::self ();
	if (!(((self->weapon * (xHand != qk::cVR_OffHand)) + (self->weapon2 * (xHand == qk::cVR_OffHand))) == 0.0f))
	{
		float wid = (self->weapon * (xHand != qk::cVR_OffHand)) + (self->weapon2 * (xHand == qk::cVR_OffHand));
		float flags = (self->weaponflags * (xHand != qk::cVR_OffHand)) + (self->weaponflags2 * (xHand == qk::cVR_OffHand));
		qc::DropWeaponInHand (self, G->self, xHand, wid, flags);
		qc::VRHandStopFiring (G->self, xHand);
		bi::dprint (bi::sprintf (qstr::flat_drop_weapon_g_out_of, wid, xHand));
		return 1.0f;
	}
	if ((xHand == qk::cVR_OffHand ? self->vr_hold_kind_off : self->vr_hold_kind_main) == qk::VR_HOLD_EMBED)
	{
		int blade = xHand == qk::cVR_OffHand ? self->vr_hold_ent_off.ofs () : self->vr_hold_ent_main.ofs ();
		float otherEmbed = (0.0f * (xHand != qk::cVR_OffHand)) + (xHand == qk::cVR_OffHand);
		if (((otherEmbed == 0.0f ? self->vr_hold_kind_off : self->vr_hold_kind_main) == qk::VR_HOLD_EMBED) &&
		    ((otherEmbed == 0.0f ? self->vr_hold_ent_off.ofs () : self->vr_hold_ent_main.ofs ()) == blade))
		{
			qc::VR_Embed_DropHand (Ent (blade), otherEmbed, qstr::flat_drop);
		}
		qc::VR_Embed_DropHand (Ent (blade), xHand, qstr::flat_drop);
		bi::dprint (bi::sprintf (qstr::flat_drop_hand_g_let_go, xHand));
		return 1.0f;
	}
	int box = qc::VR_Carry_Held (G->self, xHand).ofs ();
	if (box == G->world.ofs ())
	{
		return 0.0f;
	}
	float other = (0.0f * (xHand != qk::cVR_OffHand)) + (xHand == qk::cVR_OffHand);
	if (E (box)->carry_2h && (box == qc::VR_Carry_Held (G->self, other).ofs ()))
	{
		qc::VR_Hand_Release (G->self, other, qstr::drop);
	}
	qc::VR_Hand_Release (G->self, xHand, qstr::drop);
	qc::VR_Carry_Loose (Ent (box));
	bi::dprint (bi::sprintf (qstr::flat_drop_s_let_go_by,
	                         E (box)->classname.bits (),
	                         xHand,
	                         E (box)->carry_2h != 0.0f ? qstr::it_was_held_in_both.id () : qstr::empty.id ()));
	return 1.0f;
}

// vr_wpnforcegrab.qc:480
void VR_Forcegrab_FlatDrop ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Forcegrab_FlatDrop);
	if (!qc::VR_Forcegrab_FlatDropHand (qk::cVR_OffHand) && !qc::VR_Forcegrab_FlatDropHand (qk::cVR_MainHand))
	{
		bi::dprint (qstr::flat_drop_neither_hand_holds_anything);
	}
}

// vr_wpnforcegrab.qc:490
float VR_Forcegrab_CanCatch (Ent xPlayer, float xHand, float xArrive)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Forcegrab_CanCatch);
	if (qc::VR_FlatPlay (xPlayer) != 0.0f)
	{
		// (flatgrab: at the flight's end alone, not as soon as it is within vr_forcegrab_catch_radius: a thing near him, H's
		// always, would be caught before the hand has turned its palm to it, vr_flatfgrab.cpp)
		constexpr float flatCatchLast = 0.08f; // s before it arrives
		return G->time >= xArrive - flatCatchLast && qc::VR_Hand_Free (xPlayer, xHand, qk::VR_HANDFREE_LOCKED) != 0.0f;
	}
	if (!qc::VR_Hand_Free (xPlayer, xHand, qk::VR_HANDFREE_LOCKED) ||
	    !(((!(!(float)((int)E (xPlayer)->vrbits0 & (int)qk::QVR_VRBITS0_MAINHAND_GRABBING))) * (xHand != qk::cVR_OffHand)) +
	      ((!(!(float)((int)E (xPlayer)->vrbits0 & (int)qk::QVR_VRBITS0_OFFHAND_GRABBING))) * (xHand == qk::cVR_OffHand))))
	{
		return 0.0f;
	}
	// (gripgrab: the grip that pulled it, never let go of since, catches it too)
	const bool offHand = xHand == qk::cVR_OffHand;
	if (fgButton (xPlayer) == fgGrip &&
	    ((int)(offHand ? E (xPlayer)->offhand_fgrearm : E (xPlayer)->mainhand_fgrearm) & fgGrip))
	{
		return 1.0f;
	}
	float t4 = (E (xPlayer)->mainhand_lastgrabtime * (xHand != qk::cVR_OffHand)) +
	           (E (xPlayer)->offhand_lastgrabtime * (xHand == qk::cVR_OffHand));
	return t4 >= (xArrive - qbi::cvar_hget (G->cvarh_vr_forcegrab_catch_early));
}

// vr_wpnforcegrab.qc:509
void VR_Forcegrab_Distances (Ent e, glm::vec3 xHandPos)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Forcegrab_Distances);
	bi::dprint (qstr::grab_point);
	bi::dprint (bi::ftos (qbi::vlen (qc::VR_Forcegrab_GrabPoint (e) - xHandPos)));
	bi::dprint (qstr::handle);
	bi::dprint (bi::ftos (qbi::vlen (E (e)->origin - xHandPos)));
	bi::dprint (qstr::middle);
	bi::dprint (bi::ftos (qbi::vlen (qc::VR_Forcegrab_Centre (e) - xHandPos)));
	bi::dprint (qstr::from_the_hand_nl);
}

// vr_wpnforcegrab.qc:520
void VR_Forcegrab_Catch (Ent e, Ent xPlayer, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Forcegrab_Catch);
	glm::vec3 handPos = (E (xPlayer)->handpos * float (xHand != qk::cVR_OffHand)) +
	                    (E (xPlayer)->offhandpos * float (xHand == qk::cVR_OffHand));
	glm::vec3 grabPoint = qc::VR_Forcegrab_GrabPoint (e);
	game::dprint (qstr::force_grab_caught, E (e)->classname, qstr::at, G->time - E (e)->fg_arrive, qstr::s);
	qc::VR_Forcegrab_Distances (e, handPos);
	glm::vec3 flewAt = E (e)->origin;
	glm::vec3 flewAngles = E (e)->angles;
	qc::VR_Forcegrab_Restore (e);
	e.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	e.set (&qfields::avelocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	e.set (&qfields::vr_spin, glm::vec3 (0.0f, 0.0f, 0.0f));
	if (qbi::cvar_hget (G->cvarh_vr_forcegrab_settle) > 0.0f)
	{
		e.set (&qfields::angles, E (e)->fg_angles);
		grabPoint = qc::VR_Forcegrab_GrabPoint (e);
	}
	bi::setorigin (e, handPos - (grabPoint - E (e)->origin));
	int oldSelf = G->self.ofs ();
	int oldOther = G->other.ofs ();
	xPlayer.set (&qfields::touchinghand, xHand);
	e.set (&qfields::handtouch_hand, xHand);
	e.set (&qfields::handtouch_ent, xPlayer);
	G->self = e;
	G->other = xPlayer;
	G->forcegrabCatching = 1.0f;
	QCALLD (E (G->self)->handtouch);
	G->forcegrabCatching = 0.0f;
	if (E (xPlayer)->ishuman != 0.0f)
	{
		G->self = xPlayer;
		if (!QI (qc::VRIsHandEmpty (xPlayer, xHand)))
		{
			bi::catchblend (xHand, e, flewAt, flewAngles);
		}
		qc::VR_Haptic_ForceCatch (xHand);
		game::dprint (qstr::force_grab_catch_haptic_hand, xHand, qstr::nl);
	}
	G->self = Ent (oldSelf);
	G->other = Ent (oldOther);
}

// vr_wpnforcegrab.qc:580
void VR_Forcegrab_Miss (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Forcegrab_Miss);
	game::dprint (qstr::force_grab_missed, E (e)->classname, qstr::nl);
	int p = E (e)->fg_player.ofs ();
	float placed = 0.0f;
	if (QCPP_SEQ (E (p)->classname, qstr::player))
	{
		bi::tracebox ((E (p)->origin + E (p)->mins) - E (e)->mins, E (e)->mins, E (e)->maxs, E (e)->origin, 1.0f, Ent (p));
		if (G->trace_startsolid || G->trace_allsolid)
		{
			bi::tracebox (E (p)->origin, E (e)->mins, E (e)->maxs, E (e)->origin, 1.0f, Ent (p));
		}
		if ((!G->trace_startsolid) && (!G->trace_allsolid))
		{
			bi::setorigin (e, G->trace_endpos);
			placed = 1.0f;
		}
		else
		{
			bi::tracebox (E (e)->origin, E (e)->mins, E (e)->maxs, E (e)->origin, 1.0f, Ent (p));
			if ((!G->trace_startsolid) && (!G->trace_allsolid))
			{
				bi::traceline (E (p)->origin, E (e)->origin, 1.0f, Ent (p));
				placed = G->trace_fraction == 1.0f;
			}
		}
	}
	if (!QI (placed))
	{
		bi::setorigin (e, E (e)->fg_origin);
	}
	glm::vec3 v = E (e)->velocity * qbi::cvar_hget (G->cvarh_vr_forcegrab_miss_speed);
	v.z = 0.0f;
	e.set (&qfields::velocity, v);
	e.set (&qfields::avelocity, E (e)->avelocity * 0.5f);
	QSETF (e, fld::movetype, 103602, E (e)->fg_movetype);
	if ((E (e)->movetype == qk::MOVETYPE_NONE) || (E (e)->movetype == qk::MOVETYPE_NOCLIP))
	{
		e.set (&qfields::movetype, qk::MOVETYPE_TOSS);
	}
	if (E (e)->vr_pickup_obj != 0.0f)
	{
		e.set (&qfields::fg_movetype, qk::MOVETYPE_TOSS);
		e.set (&qfields::vr_rigid, 1.0f);
	}
	e.set (&qfields::flags, E (e)->flags - (float)((int)E (e)->flags & (int)qk::FL_ONGROUND));
	e.set (&qfields::fg_state, 2.0f);
	bi::setorigin (e, E (e)->origin);
}

// vr_wpnforcegrab.qc:643
void VR_Forcegrab_FlightThink ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Forcegrab_FlightThink);
	const Ent self = game::self ();
	float t1;
	float t2 = F (77519); // (read before written on a path: the VM's slot)
	// every frame
	self.set (&qfields::nextthink, G->time);
	int p = self->fg_player.ofs ();
	float hand = self->fg_hand;
	if (QCPP_SNE (E (p)->classname, qstr::player) || (E (p)->health <= 0.0f))
	{
		if (self->fg_state == 1.0f)
		{
			qc::VR_Forcegrab_Miss (G->self);
		}
		qc::VR_Forcegrab_Restore (G->self);
		return;
	}
	glm::vec3 handPos = bi::portal_pulltarget (G->self,
	                                           (E (p)->handpos * float (hand != qk::cVR_OffHand)) +
	                                               (E (p)->offhandpos * float (hand == qk::cVR_OffHand)),
	                                           0.0f);
	if (self->fg_portal < 0.0f)
	{
		qc::VR_Forcegrab_Restore (G->self);
		self.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
		bi::dprint (qstr::force_grab_portal_pull_cancelled_object);
		return;
	}
	QSETV (OFS_RETURN, qc::VR_Forcegrab_GrabPoint (G->self));
	glm::vec3 grabOffset = QV (OFS_RETURN) - self->origin;
	float reach = qbi::vlen (handPos - (self->origin + grabOffset));
	float catchRadius = qbi::cvar_hget (G->cvarh_vr_forcegrab_catch_radius);
	if (self->fg_state == 1.0f)
	{
		if ((!self->fg_portal) && (reach < catchRadius) && qc::VR_Forcegrab_CanCatch (Ent (p), hand, self->fg_arrive))
		{
			qc::VR_Forcegrab_Catch (G->self, Ent (p), hand);
			return;
		}
		float remaining = self->fg_arrive - G->time;
		if (remaining <= 0.00100000005f)
		{
			bi::dprint (qstr::force_grab_arrived);
			qc::VR_Forcegrab_Distances (G->self, handPos);
			t1 = qc::VR_Hand_Free (Ent (p), hand, qk::VR_HANDFREE_LOCKED);
			float t17 = ((!(!(float)((int)E (p)->vrbits0 & (int)qk::QVR_VRBITS0_MAINHAND_GRABBING))) *
			             (hand != qk::cVR_OffHand)) +
			            ((!(!(float)((int)E (p)->vrbits0 & (int)qk::QVR_VRBITS0_OFFHAND_GRABBING))) *
			             (hand == qk::cVR_OffHand));
			bi::dprint (bi::sprintf (qstr::force_grab_hand_g_free_g,
			                         hand,
			                         t1,
			                         t17,
			                         self->fg_arrive - ((E (p)->mainhand_lastgrabtime * (hand != qk::cVR_OffHand)) +
			                                            (E (p)->offhand_lastgrabtime * (hand == qk::cVR_OffHand)))));
			qc::VR_Forcegrab_Miss (G->self);
			return;
		}
		glm::vec3 target = handPos - grabOffset;
		self.set (&qfields::velocity, (target - self->origin) * (1.0f / remaining));
		QSETF (G->self, fld::velocity_z, 103763, self->velocity.z + ((0.5f * self->fg_gravity) * remaining));
		float settle = qbi::cvar_hget (G->cvarh_vr_forcegrab_settle);
		if ((settle > 0.0f) && (remaining < settle))
		{
			glm::vec3 turn = self->fg_angles - self->angles;
			turn.x = turn.x - (360.0f * qbi::rint (turn.x / 360.0f));
			turn.y = turn.y - (360.0f * qbi::rint (turn.y / 360.0f));
			turn.z = turn.z - (360.0f * qbi::rint (turn.z / 360.0f));
			self.set (&qfields::avelocity, turn * (1.0f / remaining));
		}
		return;
	}
	t1 = !self->fg_portal;
	if (QI (t1))
	{
		t2 = self->fg_arrive;
		t2 = t2 + qbi::cvar_hget (G->cvarh_vr_forcegrab_catch_late);
		t2 = G->time < t2;
	}
	if ((t1 && t2) && reach < (catchRadius * 1.5f) && qc::VR_Forcegrab_CanCatch (Ent (p), hand, self->fg_arrive))
	{
		qc::VR_Forcegrab_Catch (G->self, Ent (p), hand);
		return;
	}
	if (G->time >= (self->fg_arrive + 0.400000006f))
	{
		qc::VR_Forcegrab_Restore (G->self);
	}
}

// vr_wpnforcegrab.qc:728
void VR_Forcegrab_Launch (Ent self, Ent e, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Forcegrab_Launch);
	// (a dead one's worn backpack comes off its back as it goes: vr_wornpack.qc)
	qc::VR_WP_Taken (e);
	if (qc::VR_WallTorch_OnWall (e) != 0.0f)
	{
		bi::dprint (qstr::walltorch_pulled_out_by_a_force);
		qc::VR_WallTorch_Take (e);
	}
	glm::vec3 start = qc::VR_Forcegrab_GrabPoint (e);
	glm::vec3 handPos = bi::portal_pulltarget (e,
	                                           (self->handpos * float (xHand != qk::cVR_OffHand)) +
	                                               (self->offhandpos * float (xHand == qk::cVR_OffHand)),
	                                           1.0f);
	float dist = qbi::vlen (handPos - start);
	float flight = qbi::cvar_hget (G->cvarh_vr_forcegrab_time) +
	               (dist / qbi::max_ (1.0f, qbi::cvar_hget (G->cvarh_vr_forcegrab_speed)));
	float arc = qbi::cvar_hget (G->cvarh_vr_forcegrab_arc) * dist;
	glm::vec3 mid = (start + handPos) * 0.5f;
	bi::traceline (mid, mid + (glm::vec3 (0.0f, 0.0f, 1.0f) * (arc + 8.0f)), 1.0f, e);
	arc = qbi::max_ (0.0f, ((arc + 8.0f) * G->trace_fraction) - 8.0f);
	e.set (&qfields::fg_movetype, E (e)->movetype);
	e.set (&qfields::fg_origin, E (e)->origin);
	e.set (&qfields::fg_angles, E (e)->angles);
	e.set (&qfields::fg_solid, E (e)->solid);
	e.set (&qfields::fg_think, E (e)->think);
	e.set (&qfields::fg_player, self);
	e.set (&qfields::fg_hand, xHand);
	e.set (&qfields::fg_state, 1.0f);
	e.set (&qfields::fg_arrive, G->time + flight);
	e.set (&qfields::fg_gravity, (8.0f * arc) / (flight * flight));
	if (E (e)->throwhit == qk::QVR_THROWHIT_NEVER_HIT)
	{
		e.set (&qfields::throwhit, qk::QVR_THROWHIT_HIT);
	}
	// does not land on the player's head
	e.set (&qfields::owner, self);
	e.set (&qfields::movetype, qk::MOVETYPE_NOCLIP);
	e.set (&qfields::solid, qk::SOLID_NOT);
	e.set (&qfields::flags, E (e)->flags - (float)((int)E (e)->flags & (int)qk::FL_ONGROUND));
	e.set (&qfields::vr_spin, glm::vec3 (0.0f, 0.0f, 0.0f));
	QSETF (e, fld::avelocity, 103932, qc::crandom () * 60.0f);
	QSETF (e, fld::avelocity_y, 103936, qc::crandom () * 180.0f);
	QSETF (e, fld::avelocity_z, 103940, qc::crandom () * 60.0f);
	e.set (&qfields::think, game::Fn (fnum::VR_Forcegrab_FlightThink));
	e.set (&qfields::nextthink, G->time);
	bi::setorigin (e, E (e)->origin);
	qc::sound (e, qk::CHAN_AUTO, qstr::forcegrab_wav, 0.649999976f, qk::ATTN_NORM);
	qc::VR_Haptic_ForceLaunch (xHand);
	game::dprint (qstr::force_grab, E (e)->classname, qstr::flies, dist, qstr::units_in, flight, qstr::s_nl);
}

// vr_wpnforcegrab.qc:792
void VR_Forcegrab_PortalTest (Ent self, glm::vec3 at)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Forcegrab_PortalTest);
	int g_ = bi::spawn ().ofs ();
	bi::setmodel (Ent (g_), qstr::progs_gib1_mdl);
	bi::setsize (Ent (g_), glm::vec3 (0.0f, 0.0f, 0.0f), glm::vec3 (0.0f, 0.0f, 0.0f));
	Ent (g_).set (&qfields::movetype, qk::MOVETYPE_BOUNCE);
	qc::VR_MakeGibGrabbable (Ent (g_));
	qc::VR_Gib_MakeDestroyable (Ent (g_), 1.0f);
	bi::setorigin (Ent (g_), at);
	Ent (g_).set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	Ent (g_).set (&qfields::owner, G->world);
	Ent (g_).set (&qfields::flags, (float)((int)E (g_)->flags | (int)qk::FL_ONGROUND));
	// makeforward(VRGetHandRot(cVR_MainHand));
	bi::makeforward ((self->handrot * 1.0f) + (self->offhandrot * 0.0f));
	// vector image = portal_pullimage(VRGetHandPos(cVR_MainHand), VR_Forcegrab_Centre(g));
	glm::vec3 v7 = (self->handpos * 1.0f) + (self->offhandpos * 0.0f);
	glm::vec3 image = bi::portal_pullimage (v7, qc::VR_Forcegrab_Centre (Ent (g_)));
	// vector delta = image - VRGetHandPos(cVR_MainHand);
	glm::vec3 delta = image - ((self->handpos * 1.0f) + (self->offhandpos * 0.0f));
	float eligible = qc::VR_Forcegrab_IsEligible (Ent (g_));
	// normalize(delta) * v_forward, cvar_hget(cvarh_vr_forcegrab_cone), VRGetHandPos(cVR_MainHand), v_forward));
	int t0 = QI (qdot (qbi::normalize (delta), G->v_forward));
	int t1 = QI (qbi::cvar_hget (G->cvarh_vr_forcegrab_cone));
	bi::bprint (bi::sprintf (qstr::portalpulltest_eligible_g_cos_g_cone,
	                         eligible,
	                         t0,
	                         t1,
	                         (self->handpos * 1.0f) + (self->offhandpos * 0.0f),
	                         G->v_forward));
	int selected = qc::VR_Forcegrab_FindTarget (self, qk::cVR_MainHand).ofs ();
	t0 = QI (selected == g_);
	// portal_pullimage(VRGetHandPos(cVR_MainHand), VR_Forcegrab_Centre(g)), VR_Forcegrab_Centre(g)));
	glm::vec3 v16 = (self->handpos * 1.0f) + (self->offhandpos * 0.0f);
	glm::vec3 v15 = bi::portal_pullimage (v16, qc::VR_Forcegrab_Centre (Ent (g_)));
	bi::bprint (bi::sprintf (qstr::portalpulltest_selected_g_image_v_point, t0, v15, qc::VR_Forcegrab_Centre (Ent (g_))));
	qc::VR_Forcegrab_Launch (self, Ent (g_), qk::cVR_MainHand);
	bi::bprint (bi::sprintf (qstr::portalpulltest_gate_g_flight_g_nl, E (g_)->fg_portal, E (g_)->fg_arrive - G->time));
}

// vr_wpnforcegrab.qc:821
void VR_Forcegrab_HandFrame (Ent self, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Forcegrab_HandFrame);
	float t10 = F (77523); // (read before written on a path: the VM's slot)
	float t13 = F (77526); // (read before written on a path: the VM's slot)
	float t19 = F (77532); // (read before written on a path: the VM's slot)
	float ternary, t0, t7, t12, t14, t16, t17, t20;
	int target, best;
	glm::vec3 v3, v6;
	const bool offHand = xHand == qk::cVR_OffHand;
	const int button = fgButton (self); // (gripgrab: the trigger or the grip)
	const int held = fgHeld (self, offHand, button);
	t0 = qc::VR_FoeGrab_HandHolds (self, xHand) != 0.0f;
	if (QI (t0))
	{
		if (xHand == qk::cVR_OffHand)
		{
			self.set (&qfields::offhand_fgheldfoe, G->time);
			self.set (&qfields::offhand_fgrearm, (float)fgBoth);
		}
		else
		{
			self.set (&qfields::mainhand_fgheldfoe, G->time);
			self.set (&qfields::mainhand_fgrearm, (float)fgBoth);
		}
	}
	if (xHand == qk::cVR_OffHand)
	{
		ternary = self->offhand_fgheldfoe;
	}
	else
	{
		ternary = self->mainhand_fgheldfoe;
	}
	if (G->time < (ternary + qk::cVR_Forcegrab_AfterFoe))
	{
		qc::VR_Forcegrab_Set (self, xHand, G->world, 0.0f);
		// (the trigger let go meanwhile counts)
		qc::VR_Forcegrab_WaitsForRelease (self, xHand, (float)held);
		return;
	}
	// if(VRHasBit(self.vrbits0, QVR_VRBITS0_OFFHAND_CLIMBING) || VRHasBit(self.vrbits0, QVR_VRBITS0_MAINHAND_CLIMBING))
	t7 = !(!(float)((int)self->vrbits0 & (int)32768.0f));
	if (!(t7 != 0.0f))
	{
		t10 = !(!(float)((int)self->vrbits0 & (int)65536.0f));
	}
	if (t7 || t10)
	{
		t14 = (self->button0 * (xHand != qk::cVR_OffHand)) + (self->button3 * (xHand == qk::cVR_OffHand));
		t12 = t14 != 0.0f;
		if (QI (t12))
		{
			t12 = qbi::cvar_hget (G->cvarh_developer) >= 2.0f;
		}
		if (t14 && t12)
		{
			bi::dprint (qstr::forcegrab_off_while_climbing_nl);
		}
		if (button == fgGrip)
		{
			fgGripTaken (self, offHand); // (a grip that climbed, still closed after, pulls nothing)
		}
		qc::VR_Forcegrab_Set (self, xHand, G->world, 0.0f);
		return;
	}
	t12 = !bi::clientpref (self, G->cvarh_vr_forcegrab_mode);
	if (!QI (t12))
	{
		t13 = !self->ishuman;
	}
	t12 = t12 || t13;
	if (!QI (t12))
	{
		t13 = self->health <= 0.0f;
	}
	t12 = t12 || t13;
	if (!QI (t12))
	{
		t13 = !qc::VR_Hand_Free (self, xHand, qk::VR_HANDFREE_LOCKED);
	}
	if (t12 || t13)
	{
		if (button == fgGrip)
		{
			fgGripTaken (self, offHand); // (nor does one that still holds on as its thing goes)
		}
		qc::VR_Forcegrab_Set (self, xHand, G->world, 0.0f);
		return;
	}
	t12 = qc::VR_FlatPlay (self) != 0.0f;
	if (QI (t12))
	{
		qc::VR_Forcegrab_FlatPreview (self, xHand);
		return;
	}
	target = qc::VR_Forcegrab_GetTarget (self, xHand).ofs ();
	t16 = qc::VR_Forcegrab_WaitsForRelease (self, xHand, (float)held);
	t17 = t16 != 0.0f;
	if (!QI (t17))
	{
		F (OFS_RETURN) = qc::VR_Forcegrab_IsPulling (self, xHand);
	}
	if (t16 || F (OFS_RETURN))
	{
		qc::VR_Forcegrab_Set (self, xHand, G->world, 0.0f);
		return;
	}
	// (gripgrab) The closed hand thrust at the thing: a fist, no pull; its grip does nothing more until it opens.
	const auto thrust = [&] (Ent thing)
	{
		const glm::vec3 at = offHand ? self->offhandpos : self->handpos;
		const glm::vec3 to = bi::portal_pullimage (at, qc::VR_Forcegrab_Centre (thing)) - at;
		return qdot (offHand ? self->offhandvel : self->handvel, qbi::normalize (to)) > fgPunchSpeed;
	};
	const int lockedBy = (int)(offHand ? self->offhand_fglocked : self->mainhand_fglocked); // (the button that locked)
	if (lockedBy != 0)
	{
		t16 = !(held & lockedBy) || !qc::VR_Forcegrab_IsEligible (Ent (target));
		if (!QI (t16))
		{
			v3 = (self->handpos * float (xHand != qk::cVR_OffHand)) + (self->offhandpos * float (xHand == qk::cVR_OffHand));
			v6 = bi::portal_pullimage (v3, qc::VR_Forcegrab_Centre (Ent (target)));
			t19 = qbi::vlen (v6 - ((self->handpos * float (xHand != qk::cVR_OffHand)) +
			                       (self->offhandpos * float (xHand == qk::cVR_OffHand))));
			t20 = fgReach (self).distance * 1.25f;
			t19 = t19 > t20;
		}
		if (t16 || t19)
		{
			qc::VR_Forcegrab_Set (self, xHand, G->world, 0.0f);
			return;
		}
		if ((lockedBy & fgGrip) && thrust (Ent (target)))
		{
			fgGripTaken (self, offHand);
			qc::VR_Forcegrab_Set (self, xHand, G->world, 0.0f);
			return;
		}
		t16 = qc::VR_Forcegrab_Flicked (self, xHand, Ent (target)) != 0.0f;
		if (QI (t16))
		{
			t16 = qc::VR_AxeStick_IsStuck (Ent (target)) != 0.0f;
			if (QI (t16))
			{
				qc::VR_AxeStick_Tug (Ent (target), self, xHand);
				qc::VR_Forcegrab_Set (self, xHand, G->world, 0.0f);
				return;
			}
			qc::VR_Forcegrab_Launch (self, Ent (target), xHand);
			qc::VR_Forcegrab_Set (self, xHand, G->world, 0.0f);
			qc::VR_Forcegrab_SetPulled (self, xHand, Ent (target));
			return;
		}
		QSETV (OFS_PARM0, qc::VR_Forcegrab_GrabPoint (Ent (target)));
		QSETV (OFS_PARM1, glm::vec3 (0.0f, 0.0f, 0.0f));
		F (OFS_PARM2) = qk::QVR_PARTICLE_PRESET_GUNFORCEGRAB;
		F (OFS_PARM3) = 1.0f;
		QCPP_BUILTIN (104294, 4, 67); // particle2
		return;
	}
	if (fgGripping (self, offHand))
	{
		// gripgrab: a fresh squeeze locks on what the open hand aimed at (its target still), fgSettle after it: whatever the hand is at has taken it by then (the hand is no longer free, above). A grip held for
		// longer has no target, so a closed hand passing over things finds none.
		const float closedFor = G->time - (offHand ? self->offhand_lastgrabtime : self->mainhand_lastgrabtime);
		Ent aimed (target);
		if (button == fgGrip && aimed == G->world && closedFor < fgFresh)
		{
			aimed = qc::VR_Forcegrab_FindTarget (self, xHand);
		}
		if (button == fgGrip && aimed != G->world && qc::VR_Forcegrab_IsEligible (aimed) != 0.0f)
		{
			if (fgGripNear (self, offHand) || thrust (aimed))
			{
				fgGripTaken (self, offHand);
			}
			else
			{
				const bool locks = closedFor >= fgSettle;
				qc::VR_Forcegrab_Set (self, xHand, aimed, locks ? (float)fgGrip : 0.0f);
				if (locks)
				{
					qc::VR_Haptic_ForceTarget (xHand);
				}
				return;
			}
		}
		qc::VR_Forcegrab_Set (self, xHand, G->world, 0.0f);
		return;
	}
	best = qc::VR_Forcegrab_FindTarget (self, xHand).ofs ();
	if (((best != target) && (best != G->world.ofs ())) && bi::clientpref (self, G->cvarh_vr_forcegrab_eligible_haptics))
	{
		qc::VR_Haptic_ForceEligible (xHand);
	}
	if (best == G->world.ofs ())
	{
		qc::VR_Forcegrab_Set (self, xHand, G->world, 0.0f);
		return;
	}
	if (held == fgTrigger)
	{
		qc::VR_Forcegrab_Set (self, xHand, Ent (best), 1.0f);
		qc::VR_Haptic_ForceTarget (xHand);
		return;
	}
	qc::VR_Forcegrab_Set (self, xHand, Ent (best), 0.0f);
	t16 = qbi::cvar_hget (G->cvarh_vr_forcegrab_eligible_particles);
	t19 = t16 != 0.0f;
	if (QI (t19))
	{
		t19 = qbi::random () < 0.119999997f;
	}
	if (t16 && t19)
	{
		QSETV (OFS_PARM0, qc::VR_Forcegrab_GrabPoint (Ent (best)));
		QSETV (OFS_PARM1, glm::vec3 (0.0f, 0.0f, 0.0f));
		F (OFS_PARM2) = qk::QVR_PARTICLE_PRESET_GUNFORCEGRAB;
		F (OFS_PARM3) = 1.0f;
		QCPP_BUILTIN (104364, 4, 67); // particle2
	}
}

// vr_wpnforcegrab.qc:937
void W_Frame_Forcegrab (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::W_Frame_Forcegrab);
	qc::VR_Forcegrab_HandFrame (self, qk::cVR_MainHand);
	qc::VR_Forcegrab_HandFrame (self, qk::cVR_OffHand);
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
