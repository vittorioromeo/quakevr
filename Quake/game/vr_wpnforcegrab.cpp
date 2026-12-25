// vr_wpnforcegrab.cpp -- the game code of QuakeC's vr_wpnforcegrab.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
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

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int movetype = 8;
constexpr int avelocity = 22;
constexpr int velocity_z = 18;
constexpr int avelocity_y = 23;
constexpr int avelocity_z = 24;
} // namespace fld
namespace qb
{
} // namespace qb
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
	// if(xHand == cVR_OffHand) return self.offhand_fgtarget;
	if (xHand == G->cVR_OffHand)
	{
		return self->offhand_fgtarget;
	}
	// return self.mainhand_fgtarget;
	return self->mainhand_fgtarget;
}

// vr_wpnforcegrab.qc:48
void VR_Forcegrab_Set (Ent self, float xHand, Ent xTarget, float xLocked)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Forcegrab_Set);
	// if(xHand == cVR_OffHand)
	if (xHand == G->cVR_OffHand)
	{
		// self.offhand_fgtarget = xTarget;
		self.set (&qfields::offhand_fgtarget, xTarget);
		// self.offhand_fglocked = xLocked;
		self.set (&qfields::offhand_fglocked, xLocked);
		// }
		return;
	}
	// self.mainhand_fgtarget = xTarget;
	self.set (&qfields::mainhand_fgtarget, xTarget);
	// self.mainhand_fglocked = xLocked;
	self.set (&qfields::mainhand_fglocked, xLocked);
	// }
}

// vr_wpnforcegrab.qc:63
float VR_Forcegrab_IsHandBusy (Ent xPlayer, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Forcegrab_IsHandBusy);
	// (gripgrab: locked on by its grip the hand stays free for what comes into its reach: that use of the grip wins)
	const float locked = xHand == G->cVR_OffHand ? E (xPlayer)->offhand_fglocked : E (xPlayer)->mainhand_fglocked;
	return (float)((int)locked & fgTrigger);
}

// vr_wpnforcegrab.qc:78
float VR_Hand_Free (Ent xPlayer, float xHand, float xAllow)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Hand_Free);
	float t1 = F (78243); // (read before written on a path: the VM's slot)
	float k, ternary, t0;
	bool t2;
	// if(!VRIsHandEmpty(xPlayer, xHand))
	t0 = qc::VRIsHandEmpty (xPlayer, xHand);
	if (!QI (t0))
	{
		// return FALSE;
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
	// float k = VR_Hand_Kind(xPlayer, xHand);
	if (xHand == G->cVR_OffHand)
	{
		ternary = E (xPlayer)->vr_hold_kind_off;
	}
	else
	{
		ternary = E (xPlayer)->vr_hold_kind_main;
	}
	k = ternary;
	// if(k != VR_HOLD_NONE && !(xAllow & VR_HANDFREE_BUSY) && !((xAllow & VR_HANDFREE_FOE) && k == VR_HOLD_FOE) &&
	t0 = k != G->cVR_OffHand;
	if (QI (t0))
	{
		t1 = !(float)((int)xAllow & (int)G->TRUE_);
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		t1 = (float)((int)xAllow & (int)G->VR_ATT_DAGGER_);
		t1 = !(t1 && (k == G->QVR_HS_RIGHT_HIP_HOLSTER_));
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		// !((xAllow & VR_HANDFREE_GUNGRIP) && (k == VR_HOLD_SSGGRIP || k == VR_HOLD_MAGREHOLD)))
		t1 = (float)((int)xAllow & (int)G->FL_CLIENT_);
		t2 = t1 != 0.0f;
		if (t2)
		{
			t2 = (k == G->FL_CLIENT_) || (k == G->QVR_HS_RIGHT_UPPER_HOLSTER_);
		}
		t1 = !(t1 && t2);
	}
	if (t0 && t1)
	{
		// return FALSE;
		return 0.0f;
	}
	// return (xAllow & VR_HANDFREE_LOCKED) || !VR_Forcegrab_IsHandBusy(xPlayer, xHand);
	t0 = (float)((int)xAllow & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	t1 = t0 != 0.0f;
	if (!QI (t1))
	{
		t1 = !qc::VR_Forcegrab_IsHandBusy (xPlayer, xHand);
	}
	return t0 || t1;
}

// vr_wpnforcegrab.qc:95
float VR_Forcegrab_IsPulling (Ent self, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Forcegrab_IsPulling);
	float t1 = F (78243); // (read before written on a path: the VM's slot)
	float t0;
	int pulled;
	// entity pulled = self.mainhand_fgpulled;
	pulled = self->mainhand_fgpulled.ofs ();
	// if(xHand == cVR_OffHand) pulled = self.offhand_fgpulled;
	if (xHand == G->cVR_OffHand)
	{
		pulled = self->offhand_fgpulled.ofs ();
	}
	// return pulled != world && pulled.fg_state == 1 && pulled.fg_player == self && pulled.fg_hand == xHand;
	t0 = pulled != G->world.ofs ();
	if (QI (t0))
	{
		t1 = E (pulled)->fg_state == 1.0f;
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		t1 = E (pulled)->fg_player == self;
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		t1 = E (pulled)->fg_hand == xHand;
	}
	return t0 && t1;
}

// vr_wpnforcegrab.qc:102
// (gripgrab: the buttons to let go of, of which xHeld are held: those no longer held are forgotten)
float VR_Forcegrab_WaitsForRelease (Ent self, float xHand, float xHeld)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Forcegrab_WaitsForRelease);
	const bool off = xHand == G->cVR_OffHand;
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
	// if(xHand == cVR_OffHand)
	if (xHand == G->cVR_OffHand)
	{
		// self.offhand_fgpulled = xPulled;
		self.set (&qfields::offhand_fgpulled, xPulled);
		// self.offhand_fgrearm = TRUE;
		self.set (&qfields::offhand_fgrearm, (float)fgBoth);
		// }
		return;
	}
	// self.mainhand_fgpulled = xPulled;
	self.set (&qfields::mainhand_fgpulled, xPulled);
	// self.mainhand_fgrearm = TRUE;
	self.set (&qfields::mainhand_fgrearm, (float)fgBoth);
	// }
}

// vr_wpnforcegrab.qc:129
void VR_Forcegrab_Reset (Ent xPlayer)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Forcegrab_Reset);
	// xPlayer.offhand_fgtarget = world;
	xPlayer.set (&qfields::offhand_fgtarget, G->world);
	// xPlayer.offhand_fglocked = FALSE;
	xPlayer.set (&qfields::offhand_fglocked, 0.0f);
	// xPlayer.mainhand_fgtarget = world;
	xPlayer.set (&qfields::mainhand_fgtarget, G->world);
	// xPlayer.mainhand_fglocked = FALSE;
	xPlayer.set (&qfields::mainhand_fglocked, 0.0f);
	// xPlayer.offhand_fgpulled = world;
	xPlayer.set (&qfields::offhand_fgpulled, G->world);
	// xPlayer.mainhand_fgpulled = world;
	xPlayer.set (&qfields::mainhand_fgpulled, G->world);
	// xPlayer.offhand_fgrearm = FALSE;
	xPlayer.set (&qfields::offhand_fgrearm, 0.0f);
	// xPlayer.mainhand_fgrearm = FALSE;
	xPlayer.set (&qfields::mainhand_fgrearm, 0.0f);
	// }
}

// vr_wpnforcegrab.qc:147
glm::vec3 VR_Forcegrab_Centre (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Forcegrab_Centre);
	// return modelcentre(e);
	return bi::modelcentre (e);
}

// vr_wpnforcegrab.qc:154
glm::vec3 VR_Forcegrab_GrabPoint (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Forcegrab_GrabPoint);
	// return forcegrabpoint(e);
	return bi::forcegrabpoint (e);
}

// vr_wpnforcegrab.qc:169
float VR_Weapon_Spent (float xWid, Ent xInst)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Weapon_Spent);
	float t1 = F (78243); // (read before written on a path: the VM's slot)
	float t0;
	// if(xInst == world || !(VR_IsEnemyGun(xWid) || xWid == WID_CHAINSAW || xWid == WID_FLAREGUN)) // (the flare gun: both flares out)
	t0 = xInst == G->world;
	if (!QI (t0))
	{
		t1 = qc::VR_IsEnemyGun (xWid);
		t1 = t1 || (xWid == 14.0f);
		t1 = !(t1 || (xWid == 30.0f));
	}
	if (t0 || t1)
	{
		// return FALSE;
		return 0.0f;
	}
	// return xInst.wi_clip <= 0;
	return E (xInst)->wi_clip <= 0.0f;
}

// vr_wpnforcegrab.qc:183
float VR_EnemyGun_DepletedSkipped (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_EnemyGun_DepletedSkipped);
	float t0;
	bool t1;
	// return (e.vr_depleted || VR_Reload_MagEmpty(e)) && !cvar_hget(cvarh_vr_enemy_weapon_depleted_loot);
	t0 = E (e)->vr_depleted;
	t1 = t0 != 0.0f;
	if (!t1)
	{
		F (OFS_RETURN) = qc::VR_Reload_MagEmpty (e);
	}
	t0 = t0 || F (OFS_RETURN);
	if (QI (t0))
	{
		t1 = !qbi::cvar_hget (G->cvarh_vr_enemy_weapon_depleted_loot);
	}
	return t0 && t1;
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
		return e->carry_player == G->world ? G->TRUE_ : 0.0f;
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
			const bool both = qc::VR_Carry_Held (player, G->TRUE_) == e && qc::VR_Carry_Held (player, G->cVR_OffHand) == e;
			return both ? 0.0f : G->TRUE_;
		}
		// A wall torch: always (force: VR_WallTorch_ForceGrabbable).
		if (qc::VR_WallTorch_IsTorch (e) != 0.0f)
		{
			return G->TRUE_;
		}
		const bool solid = e->solid != solidNot;
		// A carry thing (a prop, a pickup object) with Carry on: by its carry (force: by its "forcegrab" prop key).
		const bool carryThing = e->handtouch == G->VR_Carry_Handtouch || e->handtouch == G->VR_PickupObj_Handtouch;
		if (carryThing && solid && qc::VR_Carry_On (e) != 0.0f)
		{
			return G->TRUE_;
		}
		// A thrown weapon, or a floating weapon pickup (never taken passively by body touch).
		const bool weaponPickup = e->handtouch == G->weapon_touch;
		if ((QCPP_SEQ (e->classname, qstr::thrown_weapon) || weaponPickup) && solid)
		{
			return G->TRUE_;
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
	const bool dropped = ((int)e->flags & (int)G->FL_FORCEGRABBABLE_) != 0 || QCPP_SEQ (e->classname, qstr::thrown_weapon);
	const bool weaponPickup = e->handtouch == G->weapon_touch;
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
	const bool slow = ((int)e->flags & (int)G->FL_ONGROUND_) != 0 || qbi::vlen (e->velocity) < 300.0f;
	return (!dropped || slow || e->vr_grenade != 0.0f) ? G->TRUE_ : 0.0f;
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
	if ((e->handtouch == G->VR_Carry_Handtouch || e->handtouch == G->VR_PickupObj_Handtouch) && qc::VR_Carry_On (e) != 0.0f)
	{
		return 0.0f; // (taken by its carry: the carry thing's own row)
	}
	if (e->handtouch == G->weapon_touch && (G->deathmatch != 0.0f || G->coop != 0.0f))
	{
		return 0.0f;
	}
	return G->TRUE_;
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
	const bool offHand = xHand == G->cVR_OffHand;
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
	// entity best = world;
	best = G->world.ofs ();
	// float bestScore = 0;
	bestScore = 0.0f;
	// for(entity e = findportalcone(handPos, range, aim, minCos); e; e = e.chain)
	RadiusList inCone = RadiusList::portalCone (handPos, range, aim, minCos);
	e = inCone.next ();
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		// if(e.model == string_null) // (spares most a call: triggers)
		if (QCPP_SEQ (E (e)->model, G->string_null))
		{
			// continue;
			// vector c = portal_pullimage(handPos, VR_Forcegrab_Centre(e));
		}
		else
		{
			c = bi::portal_pullimage (handPos, qc::VR_Forcegrab_Centre (Ent (e)));
			// float dist = vlen(c - handPos);
			dist = qbi::vlen (c - handPos);
			// if(dist < 1)
			if (dist < 1.0f)
			{
				// continue;
				// float cosAngle = ((c - handPos) * aim) / dist;
			}
			else
			{
				cosAngle = qdot (c - handPos, aim) / dist;
				// if(cosAngle < minCos || !VR_Forcegrab_IsEligible(e))
				t0 = QI (cosAngle < minCos);
				if (!t0)
				{
					t1 = !qc::VR_Forcegrab_IsEligible (Ent (e));
				}
				if (QF (t0) || t1)
				{
					// continue;
					// traceline(handPos, c, TRUE | MOVE_PORTALS, self);
				}
				else
				{
					bi::traceline (handPos, c, 4097.0f, self);
					// if(vlen(trace_endpos - VR_Forcegrab_Centre(e)) > 8)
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
						// continue;
						// if(cvar_hget(cvarh_vr_forcegrab_bodies_block))
					}
					else
					{
						t0 = QI (qbi::cvar_hget (G->cvarh_vr_forcegrab_bodies_block) != 0.0f);
						if (t0)
						{
							// traceline(handPos, c, MOVE_PORTALS, self);
							bi::traceline (handPos, c, G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_, self);
							// if(trace_ent != world && trace_ent != e && ((trace_ent.flags & FL_MONSTER) || isragdoll(trace_ent)) &&
							t1 = G->trace_ent.ofs () != e;
							t0 = QI ((G->trace_ent != G->world) && t1);
							if (t0)
							{
								t1 = (float)((int)E (G->trace_ent)->flags & (int)G->FL_MONSTER_);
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
								// !(trace_ent == e.vr_stick_ent && (e.vr_stick_kind == 3 || e.vr_stick_kind == 4))) // (a monster's model or box)
								t1 = G->trace_ent == E (e)->vr_stick_ent;
								if (QI (t1))
								{
									t2 = E (e)->vr_stick_kind == 3.0f || E (e)->vr_stick_kind == 4.0f;
								}
								t1 = !(t1 && t2);
							}
							if (QF (t0) && t1)
							{
								// if(cvar_hget(cvarh_developer) >= 2) // (every frame an open hand points at it)
								t0 = QI (qbi::cvar_hget (G->cvarh_developer) >= 2.0f);
								if (!t0)
									goto s103002;
								// dprint(sprintf("forcegrab: %s behind %s, skipped\n", e.classname, trace_ent.classname));
								bi::dprint (bi::sprintf (qstr::forcegrab_s_behind_s_skipped_nl,
								                         E (e)->classname.bits (),
								                         E (G->trace_ent)->classname.bits ()));
								// continue;
								goto s103002;
							}
							// float score = cosAngle - dist * 0.0002;
						}
						score = cosAngle - (dist * 0.000199999995f);
						// if(best == world || score > bestScore)
						t1 = score > bestScore;
						if ((best == G->world.ofs ()) || t1)
						{
							// best = e;
							best = e;
							// bestScore = score;
							bestScore = score;
						}
						// }
					}
				}
			}
		}
	s103002:
		e = inCone.next ();
	}
	// return best;
	return Ent (best);
}

// vr_wpnforcegrab.qc:312
float VR_Forcegrab_Flicked (Ent self, float xHand, Ent xTarget)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Forcegrab_Flicked);
	float t3, t5;
	glm::vec3 back, pull, w, f, tip, v4, v8;
	// vector back = VRGetHandPos(xHand) - portal_pullimage(VRGetHandPos(xHand), VR_Forcegrab_Centre(xTarget));
	v4 = (self->handpos * float (xHand != G->cVR_OffHand)) + (self->offhandpos * float (xHand == G->cVR_OffHand));
	v8 = (self->handpos * float (xHand != G->cVR_OffHand)) + (self->offhandpos * float (xHand == G->cVR_OffHand));
	QSETV (OFS_RETURN, qc::VR_Forcegrab_Centre (xTarget));
	back = v4 - bi::portal_pullimage (v8, QV (OFS_RETURN));
	const bool windUp = fgWindUp (self, xHand == G->cVR_OffHand, -back); // (gripgrab: no flick but a sharp wrist's)
	// back_z = 0;
	back.z = 0.0f;
	// vector pull = normalize(normalize(back) + '0 0 1');
	pull = qbi::normalize (qbi::normalize (back) + glm::vec3 (0.0f, 0.0f, 1.0f));
	// if(VRGetHandVel(xHand) * pull >= cvar_hget(cvarh_vr_forcegrab_flick_speed))
	t3 = qdot ((self->handvel * float (xHand != G->cVR_OffHand)) + (self->offhandvel * float (xHand == G->cVR_OffHand)),
	           pull);
	t3 = !windUp && t3 >= qbi::cvar_hget (G->cvarh_vr_forcegrab_flick_speed);
	if (QI (t3))
	{
		// return TRUE;
		return G->TRUE_;
	}
	// makeforward(VRGetHandRot(xHand));
	bi::makeforward (
	    (self->handrot * float (xHand != G->cVR_OffHand)) + (self->offhandrot * float (xHand == G->cVR_OffHand)));
	// vector w = VRGetHandAVel(xHand);
	w = (self->handavel * float (xHand != G->cVR_OffHand)) + (self->offhandavel * float (xHand == G->cVR_OffHand));
	// vector f = v_forward;
	f = G->v_forward;
	// tip_x = w_y * f_z - w_z * f_y;
	tip.x = (w.y * f.z) - (w.z * f.y);
	// tip_y = w_z * f_x - w_x * f_z;
	tip.y = (w.z * f.x) - (w.x * f.z);
	// tip_z = w_x * f_y - w_y * f_x;
	tip.z = (w.x * f.y) - (w.y * f.x);
	// return (tip * pull) * 57.29578 >= cvar_hget(cvarh_vr_forcegrab_flick_turn);
	t5 = qdot (tip, pull) * 57.2957802f;
	t5 = t5 >= qbi::cvar_hget (G->cvarh_vr_forcegrab_flick_turn) * (windUp ? fgWindUpTurn : 1.0f);
	return t5;
}

// vr_wpnforcegrab.qc:340
void VR_Forcegrab_Restore (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Forcegrab_Restore);
	float ternary;
	// e.movetype = e.fg_movetype;
	e.set (&qfields::movetype, E (e)->fg_movetype);
	// e.solid = e.fg_solid;
	e.set (&qfields::solid, E (e)->fg_solid);
	// e.think = e.fg_think;
	e.set (&qfields::think, E (e)->fg_think);
	// e.nextthink = e.fg_think ? time + 0.02 : 0;
	if (E (e)->fg_think)
	{
		ternary = G->time + 0.0199999996f;
	}
	else
	{
		ternary = 0.0f;
	}
	e.set (&qfields::nextthink, ternary);
	// e.fg_state = 0;
	e.set (&qfields::fg_state, 0.0f);
	// e.fg_portal = 0;
	e.set (&qfields::fg_portal, 0.0f);
	// setorigin(e, e.origin);
	bi::setorigin (e, E (e)->origin);
	// }
}

// vr_wpnforcegrab.qc:354
float VR_Forcegrab_FlatFree (Ent self, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Forcegrab_FlatFree);
	float t0;
	bool t1;
	// return VR_Hand_Free(self, xHand, VR_HANDFREE_LOCKED) && !VR_Forcegrab_IsPulling(xHand);
	t0 = qc::VR_Hand_Free (self, xHand, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	t1 = t0 != 0.0f;
	if (t1)
	{
		t1 = !qc::VR_Forcegrab_IsPulling (self, xHand);
	}
	return t0 && t1;
}

// vr_wpnforcegrab.qc:364
void VR_Forcegrab_FlatGrab (Ent self, float xWant)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Forcegrab_FlatGrab);
	float t1 = F (78307); // (read before written on a path: the VM's slot)
	float xHand, t0;
	int g_;
	// if(!cvar_hget(cvarh_vr_forcegrab_mode) || !self.ishuman || self.health <= 0)
	t0 = !bi::clientpref (self, G->cvarh_vr_forcegrab_mode);
	if (!QI (t0))
	{
		t1 = !self->ishuman;
	}
	if ((t0 || t1) || self->health <= 0.0f)
	{
		// return;
		return;
	}
	// float xHand = cVR_MainHand;
	xHand = G->TRUE_;
	// if(xWant >= 0 && VR_Forcegrab_FlatFree(xWant))
	t0 = xWant >= 0.0f;
	if (QI (t0))
	{
		F (OFS_RETURN) = qc::VR_Forcegrab_FlatFree (self, xWant);
	}
	if (t0 && F (OFS_RETURN))
	{
		// xHand = xWant;
		xHand = xWant;
		// else if(!VR_Forcegrab_FlatFree(xHand))
	}
	else
	{
		t0 = qc::VR_Forcegrab_FlatFree (self, xHand);
		if (!QI (t0))
		{
			// xHand = cVR_OffHand;
			xHand = G->cVR_OffHand;
			// if(!VR_Forcegrab_FlatFree(xHand))
			t0 = qc::VR_Forcegrab_FlatFree (self, xHand);
			if (!QI (t0))
			{
				// dprint("flat grab: neither hand is free\n");
				bi::dprint (qstr::flat_grab_neither_hand_is_free);
				// return;
				return;
			}
			// makeforward(self.v_angle);
		}
	}
	g_ = qc::VR_Forcegrab_FindTarget (self, xHand).ofs ();
	// (flatgrab: a big thing at the player's feet has its middle out of the cone: what H would take there)
	if (g_ == G->world.ofs ())
	{
		bi::makeforward (self->v_angle);
		g_ = qc::VR_FlatGrab_FindTarget (self, qc::VRGetHeadPos (self), G->v_forward).ofs ();
	}
	// if(g == world || !VR_Forcegrab_IsEligible(g))
	if (g_ == G->world.ofs () || !qc::VR_Forcegrab_IsEligible (Ent (g_)))
	{
		// dprint("flat grab: nothing to take where you look\n");
		bi::dprint (qstr::flat_grab_nothing_to_take_where);
		// return;
		return;
	}
	// if(VR_AxeStick_IsStuck(g))
	t0 = qc::VR_AxeStick_IsStuck (Ent (g_)) != 0.0f;
	if (QI (t0))
	{
		// VR_AxeStick_Tug(g, self, xHand);
		qc::VR_AxeStick_Tug (Ent (g_), self, xHand);
		// return;
		return;
	}
	// particle2(VR_Forcegrab_GrabPoint(g), '0 0 0', QVR_PARTICLE_PRESET_GUNFORCEGRAB, 1);
	QSETV (OFS_PARM0, qc::VR_Forcegrab_GrabPoint (Ent (g_)));
	QSETV (OFS_PARM1, glm::vec3 (0.0f, 0.0f, 0.0f));
	F (OFS_PARM2) = G->QVR_HS_RIGHT_UPPER_HOLSTER_;
	F (OFS_PARM3) = 1.0f;
	QCPP_BUILTIN (103178, 4, 67); // particle2
	// VR_Forcegrab_Launch(g, xHand);
	qc::VR_Forcegrab_Launch (self, Ent (g_), xHand);
	// VR_Forcegrab_SetPulled(xHand, g);
	qc::VR_Forcegrab_SetPulled (self, xHand, Ent (g_));
	// };
}

// vr_wpnforcegrab.qc:411
void VR_Forcegrab_FlatPreview (Ent self, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Forcegrab_FlatPreview);
	float t0;
	int best;
	bool t1;
	// entity best = world;
	best = G->world.ofs ();
	// if(cvar_hget(cvarh_vr_flat_grab_preview) && !VR_Forcegrab_IsPulling(xHand) &&
	t0 = qbi::cvar_hget (G->cvarh_vr_flat_grab_preview);
	t1 = t0 != 0.0f;
	if (t1)
	{
		t1 = !qc::VR_Forcegrab_IsPulling (self, xHand);
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		// (xHand == cVR_MainHand || !VR_Forcegrab_FlatFree(cVR_MainHand)))
		t1 = xHand == G->TRUE_ || !qc::VR_Forcegrab_FlatFree (self, G->TRUE_);
	}
	if (t0 && t1)
	{
		best = qc::VR_Forcegrab_FindTarget (self, xHand).ofs ();
	}
	// VR_Forcegrab_Set(xHand, best, FALSE);
	qc::VR_Forcegrab_Set (self, xHand, Ent (best), G->cVR_OffHand);
	// };
}

// vr_wpnforcegrab.qc:433
float VR_Forcegrab_FlatDropHand (float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Forcegrab_FlatDropHand);
	const Ent self = game::self ();
	float t16 = F (77527); // (read before written on a path: the VM's slot)
	float wid, flags, ternary, otherEmbed, ternary_77506, other, t15, t17;
	int blade, ternary_77504, ternary_77507, box, ternary_77510;
	bool t18;
	// if(!VRIsHandWeaponless(self, xHand))
	if (!(((self->weapon * (xHand != G->cVR_OffHand)) + (self->weapon2 * (xHand == G->cVR_OffHand))) == 0.0f))
	{
		// float wid = VRGetEntWeapon(self, xHand);
		wid = (self->weapon * (xHand != G->cVR_OffHand)) + (self->weapon2 * (xHand == G->cVR_OffHand));
		// float flags = VRGetEntWeaponFlags(self, xHand);
		flags = (self->weaponflags * (xHand != G->cVR_OffHand)) + (self->weaponflags2 * (xHand == G->cVR_OffHand));
		// DropWeaponInHand(self, xHand, wid, flags);
		qc::DropWeaponInHand (self, G->self, xHand, wid, flags);
		// VRHandStopFiring(self, xHand);
		qc::VRHandStopFiring (G->self, xHand);
		// dprint(sprintf("flat drop: weapon %g out of hand %g\n", wid, xHand));
		bi::dprint (bi::sprintf (qstr::flat_drop_weapon_g_out_of, wid, xHand));
		// return TRUE;
		return G->TRUE_;
	}
	// if(VR_Hand_Kind(self, xHand) == VR_HOLD_EMBED)
	if (xHand == G->cVR_OffHand)
	{
		ternary = self->vr_hold_kind_off;
	}
	else
	{
		ternary = self->vr_hold_kind_main;
	}
	if (ternary == G->IID_WETSUIT_)
	{
		// entity blade = VR_Hand_BusyEnt(self, xHand);
		if (xHand == G->cVR_OffHand)
		{
			ternary_77504 = self->vr_hold_ent_off.ofs ();
		}
		else
		{
			ternary_77504 = self->vr_hold_ent_main.ofs ();
		}
		blade = ternary_77504;
		// float otherEmbed = VRGetOtherHand(xHand);
		otherEmbed = (G->cVR_OffHand * (xHand != G->cVR_OffHand)) + (xHand == G->cVR_OffHand);
		// if(VR_Hand_Kind(self, otherEmbed) == VR_HOLD_EMBED && VR_Hand_BusyEnt(self, otherEmbed) == blade)
		if (otherEmbed == G->cVR_OffHand)
		{
			ternary_77506 = self->vr_hold_kind_off;
		}
		else
		{
			ternary_77506 = self->vr_hold_kind_main;
		}
		t15 = ternary_77506 == G->IID_WETSUIT_;
		if (QI (t15))
		{
			if (otherEmbed == G->cVR_OffHand)
			{
				ternary_77507 = self->vr_hold_ent_off.ofs ();
			}
			else
			{
				ternary_77507 = self->vr_hold_ent_main.ofs ();
			}
			t16 = ternary_77507 == blade;
		}
		if (t15 && t16)
		{
			// VR_Embed_DropHand(blade, otherEmbed, "flat drop");
			qc::VR_Embed_DropHand (Ent (blade), otherEmbed, qstr::flat_drop);
		}
		// VR_Embed_DropHand(blade, xHand, "flat drop");
		qc::VR_Embed_DropHand (Ent (blade), xHand, qstr::flat_drop);
		// dprint(sprintf("flat drop: hand %g let go of its stuck blade\n", xHand));
		bi::dprint (bi::sprintf (qstr::flat_drop_hand_g_let_go, xHand));
		// return TRUE;
		return G->TRUE_;
	}
	// entity box = VR_Carry_Held(self, xHand);
	box = qc::VR_Carry_Held (G->self, xHand).ofs ();
	// if(box == world)
	if (box == G->world.ofs ())
	{
		// return FALSE;
		return 0.0f;
	}
	// float other = VRGetOtherHand(xHand);
	other = (G->cVR_OffHand * (xHand != G->cVR_OffHand)) + (xHand == G->cVR_OffHand);
	// if(box.carry_2h && box == VR_Carry_Held(self, other))
	t17 = E (box)->carry_2h;
	t18 = t17 != 0.0f;
	if (t18)
	{
		t18 = box == qc::VR_Carry_Held (G->self, other).ofs ();
	}
	if (t17 && t18)
	{
		// VR_Hand_Release(self, other, "drop");
		qc::VR_Hand_Release (G->self, other, qstr::drop);
	}
	// VR_Hand_Release(self, xHand, "drop");
	qc::VR_Hand_Release (G->self, xHand, qstr::drop);
	// VR_Carry_Loose(box);
	qc::VR_Carry_Loose (Ent (box));
	// dprint(sprintf("flat drop: %s let go by hand %g%s\n", box.classname, xHand, box.carry_2h ? " (it was held in both)" : ""));
	if (E (box)->carry_2h != 0.0f)
	{
		ternary_77510 = qstr::it_was_held_in_both.id ();
	}
	else
	{
		ternary_77510 = qstr::empty.id ();
	}
	bi::dprint (bi::sprintf (qstr::flat_drop_s_let_go_by, E (box)->classname.bits (), xHand, ternary_77510));
	// return TRUE;
	return G->TRUE_;
}

// vr_wpnforcegrab.qc:480
void VR_Forcegrab_FlatDrop ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Forcegrab_FlatDrop);
	// if(!VR_Forcegrab_FlatDropHand(cVR_OffHand) && !VR_Forcegrab_FlatDropHand(cVR_MainHand))
	if (!qc::VR_Forcegrab_FlatDropHand (G->cVR_OffHand) && !qc::VR_Forcegrab_FlatDropHand (G->TRUE_))
	{
		// dprint("flat drop: neither hand holds anything\n");
		bi::dprint (qstr::flat_drop_neither_hand_holds_anything);
	}
	// };
}

// vr_wpnforcegrab.qc:490
float VR_Forcegrab_CanCatch (Ent xPlayer, float xHand, float xArrive)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Forcegrab_CanCatch);
	float t0, t4, t5;
	// if(VR_FlatPlay(xPlayer))
	t0 = qc::VR_FlatPlay (xPlayer) != 0.0f;
	if (QI (t0))
	{
		// return VR_Hand_Free(xPlayer, xHand, VR_HANDFREE_LOCKED);
		// (flatgrab: at the flight's end alone, not as soon as it is within vr_forcegrab_catch_radius: a thing near him, H's
		// always, would be caught before the hand has turned its palm to it, vr_flatfgrab.cpp)
		constexpr float flatCatchLast = 0.08f; // s before it arrives
		return G->time >= xArrive - flatCatchLast &&
		       qc::VR_Hand_Free (xPlayer, xHand, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f;
	}
	// if(!VR_Hand_Free(xPlayer, xHand, VR_HANDFREE_LOCKED) || !VR_HandGrabUtil_IsHandGrabbing(xPlayer, xHand))
	if (!qc::VR_Hand_Free (xPlayer, xHand, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) ||
	    !(((!(!(float)((int)E (xPlayer)->vrbits0 & (int)G->FL_CLIENT_))) * (xHand != G->cVR_OffHand)) +
	      ((!(!(float)((int)E (xPlayer)->vrbits0 & (int)G->VR_ATT_DAGGER_))) * (xHand == G->cVR_OffHand))))
	{
		// return FALSE;
		return 0.0f;
	}
	// (gripgrab: the grip that pulled it, never let go of since, catches it too)
	const bool offHand = xHand == G->cVR_OffHand;
	if (fgButton (xPlayer) == fgGrip &&
	    ((int)(offHand ? E (xPlayer)->offhand_fgrearm : E (xPlayer)->mainhand_fgrearm) & fgGrip))
	{
		return G->TRUE_;
	}
	// return VR_HandGrabUtil_Impl_GetLastGrabTime(xPlayer, xHand) >=
	t4 = (E (xPlayer)->mainhand_lastgrabtime * (xHand != G->cVR_OffHand)) +
	     (E (xPlayer)->offhand_lastgrabtime * (xHand == G->cVR_OffHand));
	// xArrive - cvar_hget(cvarh_vr_forcegrab_catch_early);
	t5 = xArrive - qbi::cvar_hget (G->cvarh_vr_forcegrab_catch_early);
	return t4 >= t5;
}

// vr_wpnforcegrab.qc:509
void VR_Forcegrab_Distances (Ent e, glm::vec3 xHandPos)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Forcegrab_Distances);
	// dprint("grab point ");
	bi::dprint (qstr::grab_point);
	// dprint(ftos(vlen(VR_Forcegrab_GrabPoint(e) - xHandPos)));
	bi::dprint (bi::ftos (qbi::vlen (qc::VR_Forcegrab_GrabPoint (e) - xHandPos)));
	// dprint(", handle ");
	bi::dprint (qstr::handle);
	// dprint(ftos(vlen(e.origin - xHandPos)));
	bi::dprint (bi::ftos (qbi::vlen (E (e)->origin - xHandPos)));
	// dprint(", middle ");
	bi::dprint (qstr::middle);
	// dprint(ftos(vlen(VR_Forcegrab_Centre(e) - xHandPos)));
	bi::dprint (bi::ftos (qbi::vlen (qc::VR_Forcegrab_Centre (e) - xHandPos)));
	// dprint(" from the hand\n");
	bi::dprint (qstr::from_the_hand_nl);
	// }
}

// vr_wpnforcegrab.qc:520
void VR_Forcegrab_Catch (Ent e, Ent xPlayer, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Forcegrab_Catch);
	float t1;
	int oldSelf, oldOther;
	glm::vec3 handPos, grabPoint, flewAt, flewAngles;
	// vector handPos = VRGetEntHandPos(xPlayer, xHand);
	handPos = (E (xPlayer)->handpos * float (xHand != G->cVR_OffHand)) +
	          (E (xPlayer)->offhandpos * float (xHand == G->cVR_OffHand));
	// vector grabPoint = VR_Forcegrab_GrabPoint(e);
	grabPoint = qc::VR_Forcegrab_GrabPoint (e);
	// dprint("force grab: caught ");
	// dprint(e.classname);
	// dprint(" at ");
	// dprint(ftos(time - e.fg_arrive));
	// dprint(" s: ");
	game::dprint (qstr::force_grab_caught, E (e)->classname, qstr::at, G->time - E (e)->fg_arrive, qstr::s);
	// VR_Forcegrab_Distances(e, handPos);
	qc::VR_Forcegrab_Distances (e, handPos);
	// vector flewAt = e.origin;
	flewAt = E (e)->origin;
	// vector flewAngles = e.angles;
	flewAngles = E (e)->angles;
	// VR_Forcegrab_Restore(e);
	qc::VR_Forcegrab_Restore (e);
	// e.velocity = '0 0 0';
	e.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	// e.avelocity = '0 0 0';
	e.set (&qfields::avelocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	// e.vr_spin = '0 0 0';
	e.set (&qfields::vr_spin, glm::vec3 (0.0f, 0.0f, 0.0f));
	// if(cvar_hget(cvarh_vr_forcegrab_settle) > 0)
	t1 = qbi::cvar_hget (G->cvarh_vr_forcegrab_settle) > 0.0f;
	if (QI (t1))
	{
		// e.angles = e.fg_angles;
		e.set (&qfields::angles, E (e)->fg_angles);
		// grabPoint = VR_Forcegrab_GrabPoint(e);
		grabPoint = qc::VR_Forcegrab_GrabPoint (e);
	}
	// setorigin(e, handPos - (grabPoint - e.origin));
	bi::setorigin (e, handPos - (grabPoint - E (e)->origin));
	// entity oldSelf = self;
	oldSelf = G->self.ofs ();
	// entity oldOther = other;
	oldOther = G->other.ofs ();
	// xPlayer.touchinghand = xHand;
	xPlayer.set (&qfields::touchinghand, xHand);
	// e.handtouch_hand = xHand;
	e.set (&qfields::handtouch_hand, xHand);
	// e.handtouch_ent = xPlayer;
	e.set (&qfields::handtouch_ent, xPlayer);
	// self = e;
	G->self = e;
	// other = xPlayer;
	G->other = xPlayer;
	// forcegrabCatching = TRUE;
	G->forcegrabCatching = G->TRUE_;
	// self.handtouch();
	QCALLD (E (G->self)->handtouch);
	// forcegrabCatching = FALSE;
	G->forcegrabCatching = G->cVR_OffHand;
	// if(xPlayer.ishuman)
	if (E (xPlayer)->ishuman != 0.0f)
	{
		// self = xPlayer;
		G->self = xPlayer;
		// if(!VRIsHandEmpty(xPlayer, xHand))
		t1 = qc::VRIsHandEmpty (xPlayer, xHand);
		if (!QI (t1))
		{
			// catchblend(xHand, e, flewAt, flewAngles);
			bi::catchblend (xHand, e, flewAt, flewAngles);
		}
		// VR_Haptic_ForceCatch(xHand);
		qc::VR_Haptic_ForceCatch (xHand);
		// dprint("force grab: catch haptic, hand "); dprint(ftos(xHand)); dprint("\n");
		game::dprint (qstr::force_grab_catch_haptic_hand, xHand, qstr::nl);
	}
	// self = oldSelf;
	G->self = Ent (oldSelf);
	// other = oldOther;
	G->other = Ent (oldOther);
	// }
}

// vr_wpnforcegrab.qc:580
void VR_Forcegrab_Miss (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Forcegrab_Miss);
	float placed, t2;
	int p, t1;
	glm::vec3 v, v0;
	// dprint("force grab: missed ");
	// dprint(e.classname);
	// dprint("\n");
	game::dprint (qstr::force_grab_missed, E (e)->classname, qstr::nl);
	// entity p = e.fg_player;
	p = E (e)->fg_player.ofs ();
	// float placed = FALSE;
	placed = 0.0f;
	// if(p.classname == "player")
	if (QCPP_SEQ (E (p)->classname, qstr::player))
	{
		// tracebox(p.origin + p.mins - e.mins, e.mins, e.maxs, e.origin, TRUE, p);
		v0 = E (p)->origin + E (p)->mins;
		bi::tracebox (v0 - E (e)->mins, E (e)->mins, E (e)->maxs, E (e)->origin, G->TRUE_, Ent (p));
		// if(trace_startsolid || trace_allsolid)
		if (G->trace_startsolid || G->trace_allsolid)
		{
			// tracebox(p.origin, e.mins, e.maxs, e.origin, TRUE, p);
			bi::tracebox (E (p)->origin, E (e)->mins, E (e)->maxs, E (e)->origin, G->TRUE_, Ent (p));
		}
		// if(!trace_startsolid && !trace_allsolid)
		if ((!G->trace_startsolid) && (!G->trace_allsolid))
		{
			// setorigin(e, trace_endpos);
			bi::setorigin (e, G->trace_endpos);
			// placed = TRUE;
			placed = G->TRUE_;
			// else
			// tracebox(e.origin, e.mins, e.maxs, e.origin, TRUE, p);
		}
		else
		{
			bi::tracebox (E (e)->origin, E (e)->mins, E (e)->maxs, E (e)->origin, G->TRUE_, Ent (p));
			// if(!trace_startsolid && !trace_allsolid)
			if ((!G->trace_startsolid) && (!G->trace_allsolid))
			{
				// traceline(p.origin, e.origin, TRUE, p);
				bi::traceline (E (p)->origin, E (e)->origin, G->TRUE_, Ent (p));
				// placed = trace_fraction == 1;
				placed = G->trace_fraction == 1.0f;
			}
			// if(!placed)
		}
	}
	if (!QI (placed))
	{
		// setorigin(e, e.fg_origin);
		bi::setorigin (e, E (e)->fg_origin);
	}
	// vector v = e.velocity * cvar_hget(cvarh_vr_forcegrab_miss_speed);
	v0 = E (e)->velocity;
	v = v0 * qbi::cvar_hget (G->cvarh_vr_forcegrab_miss_speed);
	// v_z = 0;
	v.z = 0.0f;
	// e.velocity = v;
	e.set (&qfields::velocity, v);
	// e.avelocity = e.avelocity * 0.5;
	e.set (&qfields::avelocity, E (e)->avelocity * 0.5f);
	// e.movetype = e.fg_movetype;
	t2 = QF (QCPP_ADDRESS (e, fld::movetype, 103602));
	QCPP_STOREP (QI (t2), QI (E (e)->fg_movetype));
	// if(e.movetype == MOVETYPE_NONE || e.movetype == MOVETYPE_NOCLIP)
	t1 = QI (E (e)->movetype == G->cVR_OffHand);
	if (!t1)
	{
		t2 = E (e)->movetype == G->FL_CLIENT_;
	}
	if (QF (t1) || t2)
	{
		// e.movetype = MOVETYPE_TOSS;
		e.set (&qfields::movetype, G->QVR_HS_RIGHT_HIP_HOLSTER_);
	}
	// if(e.vr_pickup_obj)
	if (E (e)->vr_pickup_obj != 0.0f)
	{
		// e.fg_movetype = MOVETYPE_TOSS;
		e.set (&qfields::fg_movetype, G->QVR_HS_RIGHT_HIP_HOLSTER_);
		// e.vr_rigid = 1;
		e.set (&qfields::vr_rigid, 1.0f);
	}
	// e.flags = e.flags - (e.flags & FL_ONGROUND);
	t1 = QI (E (e)->flags - (float)((int)E (e)->flags & (int)G->FL_ONGROUND_));
	e.set (&qfields::flags, QF (t1));
	// e.fg_state = 2;
	e.set (&qfields::fg_state, 2.0f);
	// setorigin(e, e.origin);
	bi::setorigin (e, E (e)->origin);
	// }
}

// vr_wpnforcegrab.qc:643
void VR_Forcegrab_FlightThink ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Forcegrab_FlightThink);
	const Ent self = game::self ();
	float t1 = F (77518); // (read before written on a path: the VM's slot)
	float t2 = F (77519); // (read before written on a path: the VM's slot)
	float hand, reach, catchRadius, remaining, settle, t17;
	int p, t0;
	glm::vec3 handPos, grabOffset, target, turn, v3;
	// self.nextthink = time; // every frame
	self.set (&qfields::nextthink, G->time);
	// entity p = self.fg_player;
	p = self->fg_player.ofs ();
	// float hand = self.fg_hand;
	hand = self->fg_hand;
	// if(p.classname != "player" || p.health <= 0)
	t0 = QI (QCPP_SNE (E (p)->classname, qstr::player));
	if (!t0)
	{
		t1 = E (p)->health <= 0.0f;
	}
	if (QF (t0) || t1)
	{
		// if(self.fg_state == 1)
		if (self->fg_state == 1.0f)
		{
			// VR_Forcegrab_Miss(self);
			qc::VR_Forcegrab_Miss (G->self);
		}
		// VR_Forcegrab_Restore(self);
		qc::VR_Forcegrab_Restore (G->self);
		// return;
		return;
	}
	// vector handPos = portal_pulltarget(self, VRGetEntHandPos(p, hand), FALSE);
	handPos = bi::portal_pulltarget (G->self,
	                                 (E (p)->handpos * float (hand != G->cVR_OffHand)) +
	                                     (E (p)->offhandpos * float (hand == G->cVR_OffHand)),
	                                 G->cVR_OffHand);
	// if(self.fg_portal < 0)
	if (self->fg_portal < 0.0f)
	{
		// VR_Forcegrab_Restore(self);
		qc::VR_Forcegrab_Restore (G->self);
		// self.velocity = '0 0 0';
		self.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
		// dprint("force grab: portal pull cancelled, object dropped in its room\n");
		bi::dprint (qstr::force_grab_portal_pull_cancelled_object);
		// return;
		return;
	}
	// vector grabOffset = VR_Forcegrab_GrabPoint(self) - self.origin;
	QSETV (OFS_RETURN, qc::VR_Forcegrab_GrabPoint (G->self));
	grabOffset = QV (OFS_RETURN) - self->origin;
	// float reach = vlen(handPos - (self.origin + grabOffset));
	reach = qbi::vlen (handPos - (self->origin + grabOffset));
	// float catchRadius = cvar_hget(cvarh_vr_forcegrab_catch_radius);
	catchRadius = qbi::cvar_hget (G->cvarh_vr_forcegrab_catch_radius);
	// if(self.fg_state == 1)
	if (self->fg_state == 1.0f)
	{
		// if(!self.fg_portal && reach < catchRadius && VR_Forcegrab_CanCatch(p, hand, self.fg_arrive))
		t1 = (!self->fg_portal) && (reach < catchRadius);
		if (QI (t1))
		{
			F (OFS_RETURN) = qc::VR_Forcegrab_CanCatch (Ent (p), hand, self->fg_arrive);
		}
		if (t1 && F (OFS_RETURN))
		{
			// VR_Forcegrab_Catch(self, p, hand);
			qc::VR_Forcegrab_Catch (G->self, Ent (p), hand);
			// return;
			return;
		}
		// float remaining = self.fg_arrive - time;
		remaining = self->fg_arrive - G->time;
		// if(remaining <= 0.001)
		if (remaining <= 0.00100000005f)
		{
			// dprint("force grab: arrived, ");
			bi::dprint (qstr::force_grab_arrived);
			// VR_Forcegrab_Distances(self, handPos);
			qc::VR_Forcegrab_Distances (G->self, handPos);
			// VR_Hand_Free(p, hand, VR_HANDFREE_LOCKED), VR_HandGrabUtil_IsHandGrabbing(p, hand),
			t1 = qc::VR_Hand_Free (Ent (p), hand, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
			t17 = ((!(!(float)((int)E (p)->vrbits0 & (int)G->FL_CLIENT_))) * (hand != G->cVR_OffHand)) +
			      ((!(!(float)((int)E (p)->vrbits0 & (int)G->VR_ATT_DAGGER_))) * (hand == G->cVR_OffHand));
			// self.fg_arrive - VR_HandGrabUtil_Impl_GetLastGrabTime(p, hand)));
			bi::dprint (bi::sprintf (qstr::force_grab_hand_g_free_g,
			                         hand,
			                         t1,
			                         t17,
			                         self->fg_arrive - ((E (p)->mainhand_lastgrabtime * (hand != G->cVR_OffHand)) +
			                                            (E (p)->offhand_lastgrabtime * (hand == G->cVR_OffHand)))));
			// VR_Forcegrab_Miss(self);
			qc::VR_Forcegrab_Miss (G->self);
			// return;
			return;
		}
		// vector target = handPos - grabOffset;
		target = handPos - grabOffset;
		// self.velocity = (target - self.origin) * (1 / remaining);
		v3 = (target - self->origin) * (1.0f / remaining);
		self.set (&qfields::velocity, v3);
		// self.velocity_z = self.velocity_z + 0.5 * self.fg_gravity * remaining;
		t1 = self->velocity.z + ((0.5f * self->fg_gravity) * remaining);
		QSETF (G->self, fld::velocity_z, 103763, t1);
		// float settle = cvar_hget(cvarh_vr_forcegrab_settle);
		settle = qbi::cvar_hget (G->cvarh_vr_forcegrab_settle);
		// if(settle > 0 && remaining < settle)
		if ((settle > 0.0f) && (remaining < settle))
		{
			// vector turn = self.fg_angles - self.angles;
			turn = self->fg_angles - self->angles;
			// turn_x = turn_x - 360 * rint(turn_x / 360);
			t1 = 360.0f * qbi::rint (turn.x / 360.0f);
			turn.x = turn.x - t1;
			// turn_y = turn_y - 360 * rint(turn_y / 360);
			t1 = 360.0f * qbi::rint (turn.y / 360.0f);
			turn.y = turn.y - t1;
			// turn_z = turn_z - 360 * rint(turn_z / 360);
			t1 = 360.0f * qbi::rint (turn.z / 360.0f);
			turn.z = turn.z - t1;
			// self.avelocity = turn * (1 / remaining);
			v3 = turn * (1.0f / remaining);
			self.set (&qfields::avelocity, v3);
		}
		// return;
		return;
	}
	// if(!self.fg_portal && time < self.fg_arrive + cvar_hget(cvarh_vr_forcegrab_catch_late) && reach < catchRadius * 1.5 &&
	t1 = !self->fg_portal;
	if (QI (t1))
	{
		t2 = self->fg_arrive;
		t2 = t2 + qbi::cvar_hget (G->cvarh_vr_forcegrab_catch_late);
		t2 = G->time < t2;
	}
	t1 = (t1 && t2) && reach < (catchRadius * 1.5f);
	if (QI (t1))
	{
		// VR_Forcegrab_CanCatch(p, hand, self.fg_arrive))
		F (OFS_RETURN) = qc::VR_Forcegrab_CanCatch (Ent (p), hand, self->fg_arrive);
	}
	if (t1 && F (OFS_RETURN))
	{
		// VR_Forcegrab_Catch(self, p, hand);
		qc::VR_Forcegrab_Catch (G->self, Ent (p), hand);
		// return;
		return;
	}
	// if(time >= self.fg_arrive + 0.4)
	if (G->time >= (self->fg_arrive + 0.400000006f))
	{
		// VR_Forcegrab_Restore(self);
		qc::VR_Forcegrab_Restore (G->self);
	}
	// }
}

// vr_wpnforcegrab.qc:728
void VR_Forcegrab_Launch (Ent self, Ent e, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Forcegrab_Launch);
	float dist, flight, arc, t0, t1, t2;
	glm::vec3 start, handPos, mid;
	// VR_WP_Taken(e); // (a dead one's worn backpack comes off its back as it goes: vr_wornpack.qc)
	qc::VR_WP_Taken (e);
	// if(VR_WallTorch_OnWall(e))
	t0 = qc::VR_WallTorch_OnWall (e) != 0.0f;
	if (QI (t0))
	{
		// dprint("walltorch: pulled out by a force grab\n");
		bi::dprint (qstr::walltorch_pulled_out_by_a_force);
		// VR_WallTorch_Take(e);
		qc::VR_WallTorch_Take (e);
	}
	// vector start = VR_Forcegrab_GrabPoint(e);
	start = qc::VR_Forcegrab_GrabPoint (e);
	// vector handPos = portal_pulltarget(e, VRGetHandPos(xHand), TRUE);
	handPos = bi::portal_pulltarget (e,
	                                 (self->handpos * float (xHand != G->cVR_OffHand)) +
	                                     (self->offhandpos * float (xHand == G->cVR_OffHand)),
	                                 G->TRUE_);
	// float dist = vlen(handPos - start);
	dist = qbi::vlen (handPos - start);
	// float flight = cvar_hget(cvarh_vr_forcegrab_time) + dist / max(1, cvar_hget(cvarh_vr_forcegrab_speed));
	t1 = qbi::cvar_hget (G->cvarh_vr_forcegrab_time);
	t2 = dist / qbi::max_ (1.0f, qbi::cvar_hget (G->cvarh_vr_forcegrab_speed));
	flight = t1 + t2;
	// float arc = cvar_hget(cvarh_vr_forcegrab_arc) * dist;
	arc = qbi::cvar_hget (G->cvarh_vr_forcegrab_arc) * dist;
	// vector mid = (start + handPos) * 0.5;
	mid = (start + handPos) * 0.5f;
	// traceline(mid, mid + '0 0 1' * (arc + 8), TRUE, e);
	bi::traceline (mid, mid + (glm::vec3 (0.0f, 0.0f, 1.0f) * (arc + 8.0f)), G->TRUE_, e);
	// arc = max(0, (arc + 8) * trace_fraction - 8);
	arc = qbi::max_ (0.0f, ((arc + 8.0f) * G->trace_fraction) - 8.0f);
	// e.fg_movetype = e.movetype;
	e.set (&qfields::fg_movetype, E (e)->movetype);
	// e.fg_origin = e.origin;
	e.set (&qfields::fg_origin, E (e)->origin);
	// e.fg_angles = e.angles;
	e.set (&qfields::fg_angles, E (e)->angles);
	// e.fg_solid = e.solid;
	e.set (&qfields::fg_solid, E (e)->solid);
	// e.fg_think = e.think;
	e.set (&qfields::fg_think, E (e)->think);
	// e.fg_player = self;
	e.set (&qfields::fg_player, self);
	// e.fg_hand = xHand;
	e.set (&qfields::fg_hand, xHand);
	// e.fg_state = 1;
	e.set (&qfields::fg_state, 1.0f);
	// e.fg_arrive = time + flight;
	e.set (&qfields::fg_arrive, G->time + flight);
	// e.fg_gravity = 8 * arc / (flight * flight);
	t1 = (8.0f * arc) / (flight * flight);
	e.set (&qfields::fg_gravity, t1);
	// if(e.throwhit == QVR_THROWHIT_NEVER_HIT)
	if (E (e)->throwhit == G->cVR_OffHand)
	{
		// e.throwhit = QVR_THROWHIT_HIT;
		e.set (&qfields::throwhit, G->TRUE_);
	}
	// e.owner = self; // does not land on the player's head
	e.set (&qfields::owner, self);
	// e.movetype = MOVETYPE_NOCLIP;
	e.set (&qfields::movetype, G->FL_CLIENT_);
	// e.solid = SOLID_NOT;
	e.set (&qfields::solid, 0.0f);
	// e.flags = e.flags - (e.flags & FL_ONGROUND);
	t1 = E (e)->flags - (float)((int)E (e)->flags & (int)G->FL_ONGROUND_);
	e.set (&qfields::flags, t1);
	// e.vr_spin = '0 0 0';
	e.set (&qfields::vr_spin, glm::vec3 (0.0f, 0.0f, 0.0f));
	// e.avelocity_x = crandom() * 60;
	t1 = qc::crandom () * 60.0f;
	QSETF (e, fld::avelocity, 103932, t1);
	// e.avelocity_y = crandom() * 180;
	t1 = qc::crandom () * 180.0f;
	QSETF (e, fld::avelocity_y, 103936, t1);
	// e.avelocity_z = crandom() * 60;
	t1 = qc::crandom () * 60.0f;
	QSETF (e, fld::avelocity_z, 103940, t1);
	// e.think = VR_Forcegrab_FlightThink;
	e.set (&qfields::think, G->VR_Forcegrab_FlightThink);
	// e.nextthink = time;
	e.set (&qfields::nextthink, G->time);
	// setorigin(e, e.origin);
	bi::setorigin (e, E (e)->origin);
	// sound(e, CHAN_AUTO, "forcegrab.wav", 0.65, ATTN_NORM);
	qc::sound (e, G->cVR_OffHand, qstr::forcegrab_wav, 0.649999976f, G->TRUE_);
	// VR_Haptic_ForceLaunch(xHand);
	qc::VR_Haptic_ForceLaunch (xHand);
	// dprint("force grab: ");
	// dprint(e.classname);
	// dprint(" flies ");
	// dprint(ftos(dist));
	// dprint(" units in ");
	// dprint(ftos(flight));
	// dprint(" s\n");
	game::dprint (qstr::force_grab, E (e)->classname, qstr::flies, dist, qstr::units_in, flight, qstr::s_nl);
	// }
}

// vr_wpnforcegrab.qc:792
void VR_Forcegrab_PortalTest (Ent self, glm::vec3 at)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Forcegrab_PortalTest);
	float eligible;
	int g_, selected, t0, t1;
	glm::vec3 image, delta, v7, v15, v16;
	// entity g = spawn();
	g_ = bi::spawn ().ofs ();
	// setmodel(g, "progs/gib1.mdl");
	bi::setmodel (Ent (g_), qstr::progs_gib1_mdl);
	// setsize(g, '0 0 0', '0 0 0');
	bi::setsize (Ent (g_), glm::vec3 (0.0f, 0.0f, 0.0f), glm::vec3 (0.0f, 0.0f, 0.0f));
	// g.movetype = MOVETYPE_BOUNCE;
	Ent (g_).set (&qfields::movetype, G->MOVETYPE_BOUNCE_);
	// VR_MakeGibGrabbable(g);
	qc::VR_MakeGibGrabbable (Ent (g_));
	// VR_Gib_MakeDestroyable(g, 1);
	qc::VR_Gib_MakeDestroyable (Ent (g_), 1.0f);
	// setorigin(g, at);
	bi::setorigin (Ent (g_), at);
	// g.velocity = '0 0 0';
	Ent (g_).set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	// g.owner = world;
	Ent (g_).set (&qfields::owner, G->world);
	// g.flags = g.flags | FL_ONGROUND;
	Ent (g_).set (&qfields::flags, (float)((int)E (g_)->flags | (int)G->FL_ONGROUND_));
	// makeforward(VRGetHandRot(cVR_MainHand));
	bi::makeforward ((self->handrot * 1.0f) + (self->offhandrot * 0.0f));
	// vector image = portal_pullimage(VRGetHandPos(cVR_MainHand), VR_Forcegrab_Centre(g));
	v7 = (self->handpos * 1.0f) + (self->offhandpos * 0.0f);
	image = bi::portal_pullimage (v7, qc::VR_Forcegrab_Centre (Ent (g_)));
	// vector delta = image - VRGetHandPos(cVR_MainHand);
	delta = image - ((self->handpos * 1.0f) + (self->offhandpos * 0.0f));
	// float eligible = VR_Forcegrab_IsEligible(g);
	eligible = qc::VR_Forcegrab_IsEligible (Ent (g_));
	// normalize(delta) * v_forward, cvar_hget(cvarh_vr_forcegrab_cone), VRGetHandPos(cVR_MainHand), v_forward));
	t0 = QI (qdot (qbi::normalize (delta), G->v_forward));
	t1 = QI (qbi::cvar_hget (G->cvarh_vr_forcegrab_cone));
	bi::bprint (bi::sprintf (qstr::portalpulltest_eligible_g_cos_g_cone,
	                         eligible,
	                         t0,
	                         t1,
	                         (self->handpos * 1.0f) + (self->offhandpos * 0.0f),
	                         G->v_forward));
	// entity selected = VR_Forcegrab_FindTarget(cVR_MainHand);
	selected = qc::VR_Forcegrab_FindTarget (self, G->TRUE_).ofs ();
	// bprint(sprintf("portalpulltest: selected=%g image=%v point=%v\n", selected == g,
	t0 = QI (selected == g_);
	// portal_pullimage(VRGetHandPos(cVR_MainHand), VR_Forcegrab_Centre(g)), VR_Forcegrab_Centre(g)));
	v16 = (self->handpos * 1.0f) + (self->offhandpos * 0.0f);
	v15 = bi::portal_pullimage (v16, qc::VR_Forcegrab_Centre (Ent (g_)));
	bi::bprint (bi::sprintf (qstr::portalpulltest_selected_g_image_v_point, t0, v15, qc::VR_Forcegrab_Centre (Ent (g_))));
	// VR_Forcegrab_Launch(g, cVR_MainHand);
	qc::VR_Forcegrab_Launch (self, Ent (g_), G->TRUE_);
	// bprint(sprintf("portalpulltest: gate=%g flight=%g\n", g.fg_portal, g.fg_arrive - time));
	bi::bprint (bi::sprintf (qstr::portalpulltest_gate_g_flight_g_nl, E (g_)->fg_portal, E (g_)->fg_arrive - G->time));
	// };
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
	const bool offHand = xHand == G->cVR_OffHand;
	const int button = fgButton (self); // (gripgrab: the trigger or the grip)
	const int held = fgHeld (self, offHand, button);
	// if(VR_FoeGrab_HandHolds(self, xHand))
	t0 = qc::VR_FoeGrab_HandHolds (self, xHand) != 0.0f;
	if (QI (t0))
	{
		// if(xHand == cVR_OffHand) { self.offhand_fgheldfoe = time; self.offhand_fgrearm = TRUE; }
		if (xHand == G->cVR_OffHand)
		{
			self.set (&qfields::offhand_fgheldfoe, G->time);
			self.set (&qfields::offhand_fgrearm, (float)fgBoth);
			// else                     { self.mainhand_fgheldfoe = time; self.mainhand_fgrearm = TRUE; }
		}
		else
		{
			self.set (&qfields::mainhand_fgheldfoe, G->time);
			self.set (&qfields::mainhand_fgrearm, (float)fgBoth);
			// if(time < (xHand == cVR_OffHand ? self.offhand_fgheldfoe : self.mainhand_fgheldfoe) + cVR_Forcegrab_AfterFoe)
		}
	}
	if (xHand == G->cVR_OffHand)
	{
		ternary = self->offhand_fgheldfoe;
	}
	else
	{
		ternary = self->mainhand_fgheldfoe;
	}
	if (G->time < (ternary + G->cVR_Forcegrab_AfterFoe))
	{
		// VR_Forcegrab_Set(xHand, world, FALSE);
		qc::VR_Forcegrab_Set (self, xHand, G->world, G->cVR_OffHand);
		// VR_Forcegrab_WaitsForRelease(xHand, VRGetFireButtonPressed(xHand)); // (the trigger let go meanwhile counts)
		qc::VR_Forcegrab_WaitsForRelease (self, xHand, (float)held);
		// return;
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
		// if(VRGetFireButtonPressed(xHand) && cvar_hget(cvarh_developer) >= 2)
		t14 = (self->button0 * (xHand != G->cVR_OffHand)) + (self->button3 * (xHand == G->cVR_OffHand));
		t12 = t14 != 0.0f;
		if (QI (t12))
		{
			t12 = qbi::cvar_hget (G->cvarh_developer) >= 2.0f;
		}
		if (t14 && t12)
		{
			// dprint("forcegrab: off while climbing\n");
			bi::dprint (qstr::forcegrab_off_while_climbing_nl);
		}
		if (button == fgGrip)
		{
			fgGripTaken (self, offHand); // (a grip that climbed, still closed after, pulls nothing)
		}
		// VR_Forcegrab_Set(xHand, world, FALSE);
		qc::VR_Forcegrab_Set (self, xHand, G->world, G->cVR_OffHand);
		// return;
		return;
	}
	// if(!cvar_hget(cvarh_vr_forcegrab_mode) || !self.ishuman || self.health <= 0 ||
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
		// !VR_Hand_Free(self, xHand, VR_HANDFREE_LOCKED))
		t13 = !qc::VR_Hand_Free (self, xHand, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	}
	if (t12 || t13)
	{
		if (button == fgGrip)
		{
			fgGripTaken (self, offHand); // (nor does one that still holds on as its thing goes)
		}
		// VR_Forcegrab_Set(xHand, world, FALSE);
		qc::VR_Forcegrab_Set (self, xHand, G->world, G->cVR_OffHand);
		// return;
		return;
	}
	// if(VR_FlatPlay(self))
	t12 = qc::VR_FlatPlay (self) != 0.0f;
	if (QI (t12))
	{
		// VR_Forcegrab_FlatPreview(xHand);
		qc::VR_Forcegrab_FlatPreview (self, xHand);
		// return;
		return;
	}
	// entity target = VR_Forcegrab_GetTarget(xHand);
	target = qc::VR_Forcegrab_GetTarget (self, xHand).ofs ();
	// if(VR_Forcegrab_WaitsForRelease(xHand, trigger) || VR_Forcegrab_IsPulling(xHand))
	t16 = qc::VR_Forcegrab_WaitsForRelease (self, xHand, (float)held);
	t17 = t16 != 0.0f;
	if (!QI (t17))
	{
		F (OFS_RETURN) = qc::VR_Forcegrab_IsPulling (self, xHand);
	}
	if (t16 || F (OFS_RETURN))
	{
		// VR_Forcegrab_Set(xHand, world, FALSE);
		qc::VR_Forcegrab_Set (self, xHand, G->world, G->cVR_OffHand);
		// return;
		return;
	}
	// (gripgrab) The closed hand thrust at the thing: a fist, no pull; its grip does nothing more until it opens.
	const auto thrust = [&] (Ent thing)
	{
		const glm::vec3 at = offHand ? self->offhandpos : self->handpos;
		const glm::vec3 to = bi::portal_pullimage (at, qc::VR_Forcegrab_Centre (thing)) - at;
		return qdot (offHand ? self->offhandvel : self->handvel, qbi::normalize (to)) > fgPunchSpeed;
	};
	// if(VR_Forcegrab_IsHandBusy(self, xHand))
	const int lockedBy = (int)(offHand ? self->offhand_fglocked : self->mainhand_fglocked); // (the button that locked)
	if (lockedBy != 0)
	{
		// if(!trigger || !VR_Forcegrab_IsEligible(target) ||
		t16 = !(held & lockedBy) || !qc::VR_Forcegrab_IsEligible (Ent (target));
		if (!QI (t16))
		{
			// vlen(portal_pullimage(VRGetHandPos(xHand), VR_Forcegrab_Centre(target)) - VRGetHandPos(xHand)) >
			v3 = (self->handpos * float (xHand != G->cVR_OffHand)) + (self->offhandpos * float (xHand == G->cVR_OffHand));
			v6 = bi::portal_pullimage (v3, qc::VR_Forcegrab_Centre (Ent (target)));
			// cvar_hget(cvarh_vr_forcegrab_distance) * 1.25)
			t19 = qbi::vlen (v6 - ((self->handpos * float (xHand != G->cVR_OffHand)) +
			                       (self->offhandpos * float (xHand == G->cVR_OffHand))));
			t20 = fgReach (self).distance * 1.25f;
			t19 = t19 > t20;
		}
		if (t16 || t19)
		{
			// VR_Forcegrab_Set(xHand, world, FALSE);
			qc::VR_Forcegrab_Set (self, xHand, G->world, G->cVR_OffHand);
			// return;
			return;
		}
		if ((lockedBy & fgGrip) && thrust (Ent (target)))
		{
			fgGripTaken (self, offHand);
			qc::VR_Forcegrab_Set (self, xHand, G->world, G->cVR_OffHand);
			return;
		}
		// if(VR_Forcegrab_Flicked(xHand, target))
		t16 = qc::VR_Forcegrab_Flicked (self, xHand, Ent (target)) != 0.0f;
		if (QI (t16))
		{
			// if(VR_AxeStick_IsStuck(target))
			t16 = qc::VR_AxeStick_IsStuck (Ent (target)) != 0.0f;
			if (QI (t16))
			{
				// VR_AxeStick_Tug(target, self, xHand);
				qc::VR_AxeStick_Tug (Ent (target), self, xHand);
				// VR_Forcegrab_Set(xHand, world, FALSE);
				qc::VR_Forcegrab_Set (self, xHand, G->world, G->cVR_OffHand);
				// return;
				return;
			}
			// VR_Forcegrab_Launch(target, xHand);
			qc::VR_Forcegrab_Launch (self, Ent (target), xHand);
			// VR_Forcegrab_Set(xHand, world, FALSE);
			qc::VR_Forcegrab_Set (self, xHand, G->world, G->cVR_OffHand);
			// VR_Forcegrab_SetPulled(xHand, target);
			qc::VR_Forcegrab_SetPulled (self, xHand, Ent (target));
			// return;
			return;
		}
		// particle2(VR_Forcegrab_GrabPoint(target), '0 0 0', QVR_PARTICLE_PRESET_GUNFORCEGRAB, 1);
		QSETV (OFS_PARM0, qc::VR_Forcegrab_GrabPoint (Ent (target)));
		QSETV (OFS_PARM1, glm::vec3 (0.0f, 0.0f, 0.0f));
		F (OFS_PARM2) = G->QVR_HS_RIGHT_UPPER_HOLSTER_;
		F (OFS_PARM3) = 1.0f;
		QCPP_BUILTIN (104294, 4, 67); // particle2
		// return;
		return;
	}
	// if(VR_HandGrabUtil_IsHandGrabbing(self, xHand))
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
		// VR_Forcegrab_Set(xHand, world, FALSE);
		qc::VR_Forcegrab_Set (self, xHand, G->world, G->cVR_OffHand);
		// return;
		return;
	}
	// entity best = VR_Forcegrab_FindTarget(xHand);
	best = qc::VR_Forcegrab_FindTarget (self, xHand).ofs ();
	// if(best != target && best != world && cvar_hget(cvarh_vr_forcegrab_eligible_haptics))
	if (((best != target) && (best != G->world.ofs ())) && bi::clientpref (self, G->cvarh_vr_forcegrab_eligible_haptics))
	{
		// VR_Haptic_ForceEligible(xHand);
		qc::VR_Haptic_ForceEligible (xHand);
	}
	// if(best == world)
	if (best == G->world.ofs ())
	{
		// VR_Forcegrab_Set(xHand, world, FALSE);
		qc::VR_Forcegrab_Set (self, xHand, G->world, G->cVR_OffHand);
		// return;
		return;
	}
	// if(trigger)
	if (held == fgTrigger)
	{
		// VR_Forcegrab_Set(xHand, best, TRUE);
		qc::VR_Forcegrab_Set (self, xHand, Ent (best), G->TRUE_);
		// VR_Haptic_ForceTarget(xHand);
		qc::VR_Haptic_ForceTarget (xHand);
		// return;
		return;
	}
	// VR_Forcegrab_Set(xHand, best, FALSE);
	qc::VR_Forcegrab_Set (self, xHand, Ent (best), G->cVR_OffHand);
	// if(cvar_hget(cvarh_vr_forcegrab_eligible_particles) && random() < 0.12)
	t16 = qbi::cvar_hget (G->cvarh_vr_forcegrab_eligible_particles);
	t19 = t16 != 0.0f;
	if (QI (t19))
	{
		t19 = qbi::random () < 0.119999997f;
	}
	if (t16 && t19)
	{
		// particle2(VR_Forcegrab_GrabPoint(best), '0 0 0', QVR_PARTICLE_PRESET_GUNFORCEGRAB, 1);
		QSETV (OFS_PARM0, qc::VR_Forcegrab_GrabPoint (Ent (best)));
		QSETV (OFS_PARM1, glm::vec3 (0.0f, 0.0f, 0.0f));
		F (OFS_PARM2) = G->QVR_HS_RIGHT_UPPER_HOLSTER_;
		F (OFS_PARM3) = 1.0f;
		QCPP_BUILTIN (104364, 4, 67); // particle2
	}
	// }
}

// vr_wpnforcegrab.qc:937
void W_Frame_Forcegrab (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::W_Frame_Forcegrab);
	// VR_Forcegrab_HandFrame(cVR_MainHand);
	qc::VR_Forcegrab_HandFrame (self, G->TRUE_);
	// VR_Forcegrab_HandFrame(cVR_OffHand);
	qc::VR_Forcegrab_HandFrame (self, G->cVR_OffHand);
	// }
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_Forcegrab_GetTarget ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_Forcegrab_GetTarget (game::self (), F (OFS_PARM0)).ofs ();
}
void VR_Forcegrab_Set ()
{
	float* const qg = qcvm->globals;
	qc::VR_Forcegrab_Set (game::self (), F (OFS_PARM0), Ent (I (OFS_PARM1)), F (OFS_PARM2));
	QCPP_DONEG ();
}
void VR_Forcegrab_IsHandBusy ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Forcegrab_IsHandBusy (Ent (I (OFS_PARM0)), F (OFS_PARM1));
}
void VR_Hand_Free ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Hand_Free (Ent (I (OFS_PARM0)), F (OFS_PARM1), F (OFS_PARM2));
}
void VR_Forcegrab_IsPulling ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Forcegrab_IsPulling (game::self (), F (OFS_PARM0));
}
void VR_Forcegrab_WaitsForRelease ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Forcegrab_WaitsForRelease (game::self (), F (OFS_PARM0), F (OFS_PARM1));
}
void VR_Forcegrab_SetPulled ()
{
	float* const qg = qcvm->globals;
	qc::VR_Forcegrab_SetPulled (game::self (), F (OFS_PARM0), Ent (I (OFS_PARM1)));
	QCPP_DONEG ();
}
void VR_Forcegrab_Reset ()
{
	float* const qg = qcvm->globals;
	qc::VR_Forcegrab_Reset (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_Forcegrab_Centre ()
{
	float* const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_Forcegrab_Centre (Ent (I (OFS_PARM0)));
	QSETV (OFS_RETURN, r);
}
void VR_Forcegrab_GrabPoint ()
{
	float* const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_Forcegrab_GrabPoint (Ent (I (OFS_PARM0)));
	QSETV (OFS_RETURN, r);
}
void VR_Weapon_Spent ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Weapon_Spent (F (OFS_PARM0), Ent (I (OFS_PARM1)));
}
void VR_EnemyGun_DepletedSkipped ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_EnemyGun_DepletedSkipped (Ent (I (OFS_PARM0)));
}
void VR_Forcegrab_IsEligible ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Forcegrab_IsEligible (Ent (I (OFS_PARM0)));
}
void VR_Forcegrab_FindTarget ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_Forcegrab_FindTarget (game::self (), F (OFS_PARM0)).ofs ();
}
void VR_Forcegrab_FindTargetAlong ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_Forcegrab_FindTargetAlong (game::self (), QV (OFS_PARM0), QV (OFS_PARM1)).ofs ();
}
void VR_Forcegrab_Flicked ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Forcegrab_Flicked (game::self (), F (OFS_PARM0), Ent (I (OFS_PARM1)));
}
void VR_Forcegrab_Restore ()
{
	float* const qg = qcvm->globals;
	qc::VR_Forcegrab_Restore (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_Forcegrab_FlatFree ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Forcegrab_FlatFree (game::self (), F (OFS_PARM0));
}
void VR_Forcegrab_FlatGrab ()
{
	float* const qg = qcvm->globals;
	qc::VR_Forcegrab_FlatGrab (game::self (), F (OFS_PARM0));
	QCPP_DONEG ();
}
void VR_Forcegrab_FlatPreview ()
{
	float* const qg = qcvm->globals;
	qc::VR_Forcegrab_FlatPreview (game::self (), F (OFS_PARM0));
	QCPP_DONEG ();
}
void VR_Forcegrab_FlatDropHand ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Forcegrab_FlatDropHand (F (OFS_PARM0));
}
void VR_Forcegrab_FlatDrop ()
{
	float* const qg = qcvm->globals;
	qc::VR_Forcegrab_FlatDrop ();
	QCPP_DONEG ();
}
void VR_Forcegrab_CanCatch ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Forcegrab_CanCatch (Ent (I (OFS_PARM0)), F (OFS_PARM1), F (OFS_PARM2));
}
void VR_Forcegrab_Distances ()
{
	float* const qg = qcvm->globals;
	qc::VR_Forcegrab_Distances (Ent (I (OFS_PARM0)), QV (OFS_PARM1));
	QCPP_DONEG ();
}
void VR_Forcegrab_Catch ()
{
	float* const qg = qcvm->globals;
	qc::VR_Forcegrab_Catch (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), F (OFS_PARM2));
	QCPP_DONEG ();
}
void VR_Forcegrab_Miss ()
{
	float* const qg = qcvm->globals;
	qc::VR_Forcegrab_Miss (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_Forcegrab_FlightThink ()
{
	float* const qg = qcvm->globals;
	qc::VR_Forcegrab_FlightThink ();
	QCPP_DONEG ();
}
void VR_Forcegrab_Launch ()
{
	float* const qg = qcvm->globals;
	qc::VR_Forcegrab_Launch (game::self (), Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void VR_Forcegrab_PortalTest ()
{
	float* const qg = qcvm->globals;
	qc::VR_Forcegrab_PortalTest (game::self (), QV (OFS_PARM0));
	QCPP_DONEG ();
}
void VR_Forcegrab_HandFrame ()
{
	float* const qg = qcvm->globals;
	qc::VR_Forcegrab_HandFrame (game::self (), F (OFS_PARM0));
	QCPP_DONEG ();
}
void W_Frame_Forcegrab ()
{
	float* const qg = qcvm->globals;
	qc::W_Frame_Forcegrab (game::self ());
	QCPP_DONEG ();
}
} // namespace qct
