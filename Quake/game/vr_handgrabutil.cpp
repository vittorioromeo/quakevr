// vr_handgrabutil.cpp -- the game code of QuakeC's vr_handgrabutil.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/vr.h"
#include "decls/vr_carry.h"
#include "decls/vr_util.h"
#include "gview/vr_handgrabutil.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int offhand_lastgrabtime = 567;
constexpr int offhand_lastreleasetime = 569;
constexpr int mainhand_lastgrabtime = 568;
constexpr int mainhand_lastreleasetime = 570;
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_HandGrabUtil_Impl_UpdateStateForHand = 551;
constexpr int VR_HandGrabUtil_UpdateState = 554;
constexpr int VR_HandGrabUtil_StartedHandGrabbing = 557;
constexpr int VR_FoeGrab_HandHolds = 559;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm grip_s_s_main_hand_s {53512}; // "grip: %s's main hand %s at %.3f\n"
constexpr game::StrImm grip_s_s_off_hand_s {53515}; // "grip: %s's off hand %s at %.3f\n"
constexpr game::StrImm let_go {53514}; // "let go"
constexpr game::StrImm pressed {53513}; // "pressed"
} // namespace qstr
using game::FnFrame;
namespace bi = game::bi;

// pouchtrigger (GitHub #85 item 2): the hands' bits the trigger take reads (QVR_VRBITS0_*: vr_client.cpp VrBits0) and
// vr_pouch_trig's own (the trigger last frame; what the hand holds was taken by its trigger)
constexpr int vrbitsOffGrip = 1 << 1;
constexpr int vrbitsMainGrip = 1 << 3;
constexpr int vrbits2hAiming = 1 << 5;
constexpr int trigPrevOff = 1;
constexpr int trigPrevMain = 2;
constexpr int trigTookOff = 4;
constexpr int trigTookMain = 8;
constexpr float trigFresh = 0.125f; // (a press this recent starts a take: the grip's, VR_HandGrabUtil_StartedHandGrabbing)

// the hand's trigger (VRGetFireButtonPressed) and grip (VR_HandGrabUtil_IsHandGrabbing); hand 1 main, 0 off
bool pouchTrigTrigger (game::Ent p, float hand)
{
	return (hand != 0.0f ? p->button0 : p->button3) != 0.0f;
}
bool pouchTrigGrip (game::Ent p, float hand)
{
	return ((int)p->vrbits0 & (hand != 0.0f ? vrbitsMainGrip : vrbitsOffGrip)) != 0;
}
} // namespace

namespace qc
{

// vr_handgrabutil.qc:11
void VR_HandGrabUtil_Impl_UpdateStateForHand (float xCurrBit, float xPrevBit, int xOutLastGrabTime, int xOutLastReleaseTime)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_HandGrabUtil_Impl_UpdateStateForHand);
	// if(!xPrevBit && xCurrBit) // Rising edge (grab)
	if ((!xPrevBit) && xCurrBit)
	{
		// *xOutLastGrabTime = time;
		QCPP_STOREP (xOutLastGrabTime, QI (G->time));
	}
	// if(xPrevBit && !xCurrBit) // Falling edge (release)
	if (xPrevBit && (!xCurrBit))
	{
		// *xOutLastReleaseTime = time;
		QCPP_STOREP (xOutLastReleaseTime, QI (G->time));
	}
	// }
}

// vr_handgrabutil.qc:42
void VR_HandGrabUtil_UpdateState (game::Ent xEntPlayer)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_HandGrabUtil_UpdateState);
	float t16 = F (77518); // (read before written on a path: the VM's slot)
	int ternary, ternary_77501, t8, t9, t14, t15;
	// VRGetOffHandGrabbingBit(xEntPlayer),
	// VRGetOffHandPrevGrabbingBit(xEntPlayer),
	// &xEntPlayer.offhand_lastgrabtime,
	t8 = QCPP_ADDRESS (xEntPlayer, fld::offhand_lastgrabtime, 85480);
	// &xEntPlayer.offhand_lastreleasetime
	t9 = QCPP_ADDRESS (xEntPlayer, fld::offhand_lastreleasetime, 85481);
	// );
	qc::VR_HandGrabUtil_Impl_UpdateStateForHand (float (!(!(float)((int)E (xEntPlayer)->vrbits0 & (int)G->VR_ATT_DAGGER_))),
	                                             float (!(!(float)((int)E (xEntPlayer)->vrbits0 &
	                                                               (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_))),
	                                             t8,
	                                             t9);
	// VRGetMainHandGrabbingBit(xEntPlayer),
	// VRGetMainHandPrevGrabbingBit(xEntPlayer),
	// &xEntPlayer.mainhand_lastgrabtime,
	t14 = QCPP_ADDRESS (xEntPlayer, fld::mainhand_lastgrabtime, 85495);
	// &xEntPlayer.mainhand_lastreleasetime
	t15 = QCPP_ADDRESS (xEntPlayer, fld::mainhand_lastreleasetime, 85496);
	// );
	qc::VR_HandGrabUtil_Impl_UpdateStateForHand (float (!(!(float)((int)E (xEntPlayer)->vrbits0 & (int)G->FL_CLIENT_))),
	                                             float (!(!(float)((int)E (xEntPlayer)->vrbits0 &
	                                                               (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_))),
	                                             t14,
	                                             t15);
	// if(cvar_hget(cvarh_vr_debug_carry) >= 2 && VRGetMainHandGrabbingBit(xEntPlayer) != VRGetMainHandPrevGrabbingBit(xEntPlayer))
	t9 = QI (qbi::cvar_hget (G->cvarh_vr_debug_carry) >= 2.0f);
	if (t9)
	{
		t16 = (!(!(float)((int)E (xEntPlayer)->vrbits0 & (int)G->FL_CLIENT_))) !=
		      (!(!(float)((int)E (xEntPlayer)->vrbits0 & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_)));
	}
	if (QF (t9) && t16)
	{
		// VRGetMainHandGrabbingBit(xEntPlayer) ? "pressed" : "let go", time));
		if (!((!(float)((int)E (xEntPlayer)->vrbits0 & (int)G->FL_CLIENT_)) != 0.0f))
		{
			ternary = qstr::pressed.id ();
		}
		else
		{
			ternary = qstr::let_go.id ();
		}
		bi::dprint (bi::sprintf (qstr::grip_s_s_main_hand_s, E (xEntPlayer)->netname.bits (), ternary, G->time));
	}
	// if(cvar_hget(cvarh_vr_debug_carry) >= 2 && VRGetOffHandGrabbingBit(xEntPlayer) != VRGetOffHandPrevGrabbingBit(xEntPlayer))
	if (qbi::cvar_hget (G->cvarh_vr_debug_carry) >= 2.0f &&
	    (!(!(float)((int)E (xEntPlayer)->vrbits0 & (int)G->VR_ATT_DAGGER_))) !=
	        (!(!(float)((int)E (xEntPlayer)->vrbits0 & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_))))
	{
		// VRGetOffHandGrabbingBit(xEntPlayer) ? "pressed" : "let go", time));
		if (!((!(float)((int)E (xEntPlayer)->vrbits0 & (int)G->VR_ATT_DAGGER_)) != 0.0f))
		{
			ternary_77501 = qstr::pressed.id ();
		}
		else
		{
			ternary_77501 = qstr::let_go.id ();
		}
		bi::dprint (bi::sprintf (qstr::grip_s_s_off_hand_s, E (xEntPlayer)->netname.bits (), ternary_77501, G->time));
	}
	// }
	qc::VR_PouchTrig_Frame (xEntPlayer); // (pouchtrigger: the triggers' presses, as the grips')
}

// vr_handgrabutil.qc:79
float VR_HandGrabUtil_StartedHandGrabbing (game::Ent xEntPlayer, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_HandGrabUtil_StartedHandGrabbing);
	float lastGrabTime, lastReleaseTime;
	// float lastGrabTime = VR_HandGrabUtil_Impl_GetLastGrabTime(xEntPlayer, xHand);
	lastGrabTime = (E (xEntPlayer)->mainhand_lastgrabtime * (xHand != G->cVR_OffHand)) +
	               (E (xEntPlayer)->offhand_lastgrabtime * (xHand == G->cVR_OffHand));
	// float lastReleaseTime = VR_HandGrabUtil_Impl_GetLastReleaseTime(xEntPlayer, xHand);
	lastReleaseTime = (E (xEntPlayer)->mainhand_lastreleasetime * (xHand != G->cVR_OffHand)) +
	                  (E (xEntPlayer)->offhand_lastreleasetime * (xHand == G->cVR_OffHand));
	// if(lastReleaseTime + 0.125 > lastGrabTime)
	if ((lastReleaseTime + 0.125f) > lastGrabTime)
	{
		// return FALSE;
		return 0.0f;
	}
	// return time < lastGrabTime + 0.125
	// && time > lastReleaseTime;
	return (G->time < (lastGrabTime + 0.125f)) && (G->time > lastReleaseTime);
}

// loosegun: whether hand `xHand`'s grip closes in this very frame (its grabbing bit risen, the previous one not: the
// touches of the move that brings the press run before PlayerPostThink notes its time, so StartedHandGrabbing says no
// to them), not a quick re-grip (let go of 0.125 s before at least, as StartedHandGrabbing asks). (A loose gun under the
// closing fist: the fist's body kicked it away before the next frame's touch, its take lost: wpnthrow_hand_takes.)
float VR_HandGrabUtil_PressedNow (game::Ent xEntPlayer, float xHand)
{
	QCPP_VM ();
	const bool off = xHand == G->cVR_OffHand;
	const int bits = (int)E (xEntPlayer)->vrbits0;
	const bool now = (bits & (int)(off ? G->VR_ATT_DAGGER_ : G->FL_CLIENT_)) != 0;
	const bool before = (bits & (int)(off ? G->QVR_HS_RIGHT_SHOULDER_HOLSTER_ : G->QVR_VRBITS0_MAINHAND_PREVGRABBING_)) != 0;
	const float letGo = off ? E (xEntPlayer)->offhand_lastreleasetime : E (xEntPlayer)->mainhand_lastreleasetime;
	return (now && !before && G->time >= letGo + 0.125f) ? 1.0f : 0.0f;
}

// pouchtrigger (GitHub #85 item 2): vr_pouch_grab_button, the player's own (a per-player preference): the button an
// empty hand takes from the ammo and grenade pouches with, 0 the grip, 1 the trigger, 2 either. Flat-screen play: the grip
// (its pouches have their own keys).
float VR_PouchTrig_Mode (game::Ent p)
{
	QCPP_VM ();
	if (qc::VR_FlatPlay (p) != 0.0f)
		return 0.0f;
	return bi::clientpref (p, G->cvarh_vr_pouch_grab_button);
}

// Each frame before the hands' (VR_HandGrabUtil_UpdateState): each trigger's press, when it starts a take (only an
// empty hand's: not one that fired, then holstered or dropped its gun with the trigger still held; not the off hand
// steadying a two-handed weapon), and what a trigger took forgotten once it lets go (or the hand holds nothing).
void VR_PouchTrig_Frame (game::Ent p)
{
	QCPP_VM ();
	const float mode = qc::VR_PouchTrig_Mode (p);
	int bits = (int)p->vr_pouch_trig;
	for (int h = 0; h < 2; h++)
	{
		const float hand = (float)h; // (cVR_OffHand 0, cVR_MainHand 1)
		const int prevBit = h ? trigPrevMain : trigPrevOff;
		const int tookBit = h ? trigTookMain : trigTookOff;
		const bool trig = pouchTrigTrigger (p, hand);
		if (trig && !(bits & prevBit))
		{
			// (sysauditB2: the hand steadying a two-handed weapon is the one whose other hand holds it, either hand: a gun
			// in the off hand steadied by the main hand no longer starts a take on the main trigger)
			const bool steadying = ((int)p->vrbits0 & vrbits2hAiming) && (h ? p->weapon2 : p->weapon) != 0.0f;
			const bool starts = mode >= 1.0f && qc::VR_HandGrenade_PouchHandEmpty (p, hand) != 0.0f && !steadying;
			p.set (h ? &qfields::vr_pouch_trig_main : &qfields::vr_pouch_trig_off, starts ? G->time : 0.0f);
		}
		if (!trig || qc::VR_Carry_Held (p, hand) == G->world)
			bits &= ~tookBit;
		bits = trig ? (bits | prevBit) : (bits & ~prevBit);
	}
	p.set (&qfields::vr_pouch_trig, (float)bits);
}

// The trigger's start of a pouch take (Trigger, Either): a fresh press of the empty hand's trigger, still held.
float VR_PouchTrig_Pressed (game::Ent p, float hand)
{
	QCPP_VM ();
	if (qc::VR_PouchTrig_Mode (p) < 1.0f || !pouchTrigTrigger (p, hand))
		return 0.0f;
	const float at = hand != 0.0f ? p->vr_pouch_trig_main : p->vr_pouch_trig_off;
	return at > 0.0f && G->time < at + trigFresh;
}

// A pouch take's start (the ammo and grenade pouches' grab candidates, in VR_HandGrabUtil_StartedHandGrabbing's place):
// the grip's press (Grip, Either) or the trigger's (Trigger, Either).
float VR_PouchTrig_Started (game::Ent p, float hand)
{
	QCPP_VM ();
	if (qc::VR_PouchTrig_Mode (p) != 1.0f && qc::VR_HandGrabUtil_StartedHandGrabbing (p, hand) != 0.0f)
		return 1.0f;
	return qc::VR_PouchTrig_Pressed (p, hand);
}

// After a pouch take (VR_Reload_Take, VR_HandGrenade_Take): taken by the trigger, the hand holds it while that trigger is
// held (VR_PouchTrig_Holding); the press that took it is no press on it (VR_Carry_HandFrame's trigger edge: a grenade's
// pin, Carry Take).
void VR_PouchTrig_Took (game::Ent p, float hand)
{
	QCPP_VM ();
	if (qc::VR_PouchTrig_Pressed (p, hand) == 0.0f)
		return;
	const game::Ent held = qc::VR_Carry_Held (p, hand);
	if (held == G->world)
		return;
	p.set (&qfields::vr_pouch_trig, (float)((int)p->vr_pouch_trig | (hand != 0.0f ? trigTookMain : trigTookOff)));
	held.set (&qfields::carry_trigger, 1.0f);
}

// Whether the hand keeps what it carries (VR_Carry_HandFrame, in VR_HandGrabUtil_IsHandGrabbing's place): its grip, or
// the trigger that took it from a pouch, still held. (Grip mode: the grip, as before.)
float VR_PouchTrig_Holding (game::Ent p, float hand)
{
	return pouchTrigGrip (p, hand) || ((int)p->vr_pouch_trig & (hand != 0.0f ? trigTookMain : trigTookOff)) != 0;
}

// Whether a button that takes from the pouches is held (the pouches' "tried" bits last while it is: one take a press).
float VR_PouchTrig_Pressing (game::Ent p, float hand)
{
	return pouchTrigGrip (p, hand) || (qc::VR_PouchTrig_Mode (p) >= 1.0f && pouchTrigTrigger (p, hand));
}

// vr_handgrabutil.qc:107
float VR_FoeGrab_HandHolds (game::Ent p, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FoeGrab_HandHolds);
	float ternary;
	// return VR_Hand_Kind(p, xHand) == VR_HOLD_FOE;
	if (xHand == G->cVR_OffHand)
	{
		ternary = E (p)->vr_hold_kind_off;
	}
	else
	{
		ternary = E (p)->vr_hold_kind_main;
	}
	return ternary == G->QVR_HS_RIGHT_HIP_HOLSTER_;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_HandGrabUtil_Impl_UpdateStateForHand ()
{
	float* const qg = qcvm->globals;
	qc::VR_HandGrabUtil_Impl_UpdateStateForHand (F (OFS_PARM0), F (OFS_PARM1), I (OFS_PARM2), I (OFS_PARM3));
	QCPP_DONEG ();
}
void VR_HandGrabUtil_UpdateState ()
{
	float* const qg = qcvm->globals;
	qc::VR_HandGrabUtil_UpdateState (game::Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_HandGrabUtil_StartedHandGrabbing ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_HandGrabUtil_StartedHandGrabbing (game::Ent (I (OFS_PARM0)), F (OFS_PARM1));
}
void VR_FoeGrab_HandHolds ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_FoeGrab_HandHolds (game::Ent (I (OFS_PARM0)), F (OFS_PARM1));
}
} // namespace qct
