// vr_handgrabutil.cpp -- the game code of QuakeC's vr_handgrabutil.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/vr.h"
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
		QCPP_STOREP(xOutLastGrabTime, QI(G->time));
	}
	// if(xPrevBit && !xCurrBit) // Falling edge (release)
	if (xPrevBit && (!xCurrBit))
	{
		// *xOutLastReleaseTime = time;
		QCPP_STOREP(xOutLastReleaseTime, QI(G->time));
	}
	// }
}

// vr_handgrabutil.qc:42
void VR_HandGrabUtil_UpdateState (game::Ent xEntPlayer)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_HandGrabUtil_UpdateState);
	float t16 = F(77518); // (read before written on a path: the VM's slot)
	int ternary, ternary_77501, t8, t9, t14, t15;
	// VRGetOffHandGrabbingBit(xEntPlayer),
	// VRGetOffHandPrevGrabbingBit(xEntPlayer),
	// &xEntPlayer.offhand_lastgrabtime,
	t8 = QCPP_ADDRESS(xEntPlayer, fld::offhand_lastgrabtime, 85480);
	// &xEntPlayer.offhand_lastreleasetime
	t9 = QCPP_ADDRESS(xEntPlayer, fld::offhand_lastreleasetime, 85481);
	// );
	qc::VR_HandGrabUtil_Impl_UpdateStateForHand(float(!(!(float)((int)E(xEntPlayer)->vrbits0 & (int)G->VR_ATT_DAGGER_))), float(!(!(float)((int)E(xEntPlayer)->vrbits0 & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_))), t8, t9);
	// VRGetMainHandGrabbingBit(xEntPlayer),
	// VRGetMainHandPrevGrabbingBit(xEntPlayer),
	// &xEntPlayer.mainhand_lastgrabtime,
	t14 = QCPP_ADDRESS(xEntPlayer, fld::mainhand_lastgrabtime, 85495);
	// &xEntPlayer.mainhand_lastreleasetime
	t15 = QCPP_ADDRESS(xEntPlayer, fld::mainhand_lastreleasetime, 85496);
	// );
	qc::VR_HandGrabUtil_Impl_UpdateStateForHand(float(!(!(float)((int)E(xEntPlayer)->vrbits0 & (int)G->FL_CLIENT_))), float(!(!(float)((int)E(xEntPlayer)->vrbits0 & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_))), t14, t15);
	// if(cvar_hget(cvarh_vr_debug_carry) >= 2 && VRGetMainHandGrabbingBit(xEntPlayer) != VRGetMainHandPrevGrabbingBit(xEntPlayer))
	t9 = QI(qbi::cvar_hget(G->cvarh_vr_debug_carry) >= 2.0f);
	if (t9)
	{
		t16 = (!(!(float)((int)E(xEntPlayer)->vrbits0 & (int)G->FL_CLIENT_))) != (!(!(float)((int)E(xEntPlayer)->vrbits0 & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_)));
	}
	if (QF(t9) && t16)
	{
		// VRGetMainHandGrabbingBit(xEntPlayer) ? "pressed" : "let go", time));
		if (!((!(float)((int)E(xEntPlayer)->vrbits0 & (int)G->FL_CLIENT_)) != 0.0f))
		{
			ternary = qstr::pressed.id ();
		}
		else
		{
			ternary = qstr::let_go.id ();
		}
		bi::dprint (bi::sprintf (qstr::grip_s_s_main_hand_s, E(xEntPlayer)->netname.bits (), ternary, G->time));
	}
	// if(cvar_hget(cvarh_vr_debug_carry) >= 2 && VRGetOffHandGrabbingBit(xEntPlayer) != VRGetOffHandPrevGrabbingBit(xEntPlayer))
	if (qbi::cvar_hget(G->cvarh_vr_debug_carry) >= 2.0f && (!(!(float)((int)E(xEntPlayer)->vrbits0 & (int)G->VR_ATT_DAGGER_))) != (!(!(float)((int)E(xEntPlayer)->vrbits0 & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_))))
	{
		// VRGetOffHandGrabbingBit(xEntPlayer) ? "pressed" : "let go", time));
		if (!((!(float)((int)E(xEntPlayer)->vrbits0 & (int)G->VR_ATT_DAGGER_)) != 0.0f))
		{
			ternary_77501 = qstr::pressed.id ();
		}
		else
		{
			ternary_77501 = qstr::let_go.id ();
		}
		bi::dprint (bi::sprintf (qstr::grip_s_s_off_hand_s, E(xEntPlayer)->netname.bits (), ternary_77501, G->time));
	}
	// }
}

// vr_handgrabutil.qc:79
float VR_HandGrabUtil_StartedHandGrabbing (game::Ent xEntPlayer, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_HandGrabUtil_StartedHandGrabbing);
	float lastGrabTime, lastReleaseTime;
	// float lastGrabTime = VR_HandGrabUtil_Impl_GetLastGrabTime(xEntPlayer, xHand);
	lastGrabTime = (E(xEntPlayer)->mainhand_lastgrabtime * (xHand != G->cVR_OffHand)) + (E(xEntPlayer)->offhand_lastgrabtime * (xHand == G->cVR_OffHand));
	// float lastReleaseTime = VR_HandGrabUtil_Impl_GetLastReleaseTime(xEntPlayer, xHand);
	lastReleaseTime = (E(xEntPlayer)->mainhand_lastreleasetime * (xHand != G->cVR_OffHand)) + (E(xEntPlayer)->offhand_lastreleasetime * (xHand == G->cVR_OffHand));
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

// vr_handgrabutil.qc:107
float VR_FoeGrab_HandHolds (game::Ent p, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FoeGrab_HandHolds);
	float ternary;
	// return VR_Hand_Kind(p, xHand) == VR_HOLD_FOE;
	if (xHand == G->cVR_OffHand)
	{
		ternary = E(p)->vr_hold_kind_off;
	}
	else
	{
		ternary = E(p)->vr_hold_kind_main;
	}
	return ternary == G->QVR_HS_RIGHT_HIP_HOLSTER_;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_HandGrabUtil_Impl_UpdateStateForHand ()
{
	float *const qg = qcvm->globals;
	qc::VR_HandGrabUtil_Impl_UpdateStateForHand (F(OFS_PARM0), F(OFS_PARM1), I(OFS_PARM2), I(OFS_PARM3));
	QCPP_DONEG();
}
void VR_HandGrabUtil_UpdateState ()
{
	float *const qg = qcvm->globals;
	qc::VR_HandGrabUtil_UpdateState (game::Ent (I(OFS_PARM0)));
	QCPP_DONEG();
}
void VR_HandGrabUtil_StartedHandGrabbing ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_HandGrabUtil_StartedHandGrabbing (game::Ent (I(OFS_PARM0)), F(OFS_PARM1));
}
void VR_FoeGrab_HandHolds ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_FoeGrab_HandHolds (game::Ent (I(OFS_PARM0)), F(OFS_PARM1));
}
} // namespace qct
