// vr_handgrabutil.cpp -- the game code of QuakeC's vr_handgrabutil.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_funcs.h"
#include "game_globals.h"
#include "game_fields.h"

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
constexpr int sprintf = 65;
constexpr int dprint = 22;
} // namespace qb
} // namespace

namespace qc
{

// vr_handgrabutil.qc:11
void VR_HandGrabUtil_Impl_UpdateStateForHand (float xCurrBit, float xPrevBit, int xOutLastGrabTime, int xOutLastReleaseTime)
{
	QCPP_ENTERF(551, 3);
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
	QCPP_LEAVE(); return;
}

// vr_handgrabutil.qc:24
float VR_HandGrabUtil_Impl_GetLastGrabTime (int xEntPlayer, float xHand)
{
	QCPP_ENTERF(552, 8);
	float t0;
	// return VR_IMPL_SELECT(xHand, xEntPlayer.offhand_lastgrabtime, xEntPlayer.mainhand_lastgrabtime);
	t0 = E(xEntPlayer)->mainhand_lastgrabtime * (xHand != G->cVR_OffHand);
	return QRET(t0 + (E(xEntPlayer)->offhand_lastgrabtime * (xHand == G->cVR_OffHand)));
}

// vr_handgrabutil.qc:29
float VR_HandGrabUtil_Impl_GetLastReleaseTime (int xEntPlayer, float xHand)
{
	QCPP_ENTERF(553, 8);
	float t0;
	// return VR_IMPL_SELECT(xHand, xEntPlayer.offhand_lastreleasetime, xEntPlayer.mainhand_lastreleasetime);
	t0 = E(xEntPlayer)->mainhand_lastreleasetime * (xHand != G->cVR_OffHand);
	return QRET(t0 + (E(xEntPlayer)->offhand_lastreleasetime * (xHand == G->cVR_OffHand)));
}

// vr_handgrabutil.qc:42
void VR_HandGrabUtil_UpdateState (int xEntPlayer)
{
	QCPP_ENTERF(554, 15);
	float t16 = F(77501); // (read before written on a path: the VM's slot)
	int ternary, ternary_77484, t8, t9, t14, t15;
	// VRGetOffHandGrabbingBit(xEntPlayer),
	// VRGetOffHandPrevGrabbingBit(xEntPlayer),
	// &xEntPlayer.offhand_lastgrabtime,
	t8 = QCPP_ADDRESS(xEntPlayer, fld::offhand_lastgrabtime, 85471);
	// &xEntPlayer.offhand_lastreleasetime
	t9 = QCPP_ADDRESS(xEntPlayer, fld::offhand_lastreleasetime, 85472);
	// );
	qc::VR_HandGrabUtil_Impl_UpdateStateForHand(float(!(!(float)((int)E(xEntPlayer)->vrbits0 & (int)G->VR_ATT_DAGGER_))), float(!(!(float)((int)E(xEntPlayer)->vrbits0 & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_))), t8, t9);
	// VRGetMainHandGrabbingBit(xEntPlayer),
	// VRGetMainHandPrevGrabbingBit(xEntPlayer),
	// &xEntPlayer.mainhand_lastgrabtime,
	t14 = QCPP_ADDRESS(xEntPlayer, fld::mainhand_lastgrabtime, 85486);
	// &xEntPlayer.mainhand_lastreleasetime
	t15 = QCPP_ADDRESS(xEntPlayer, fld::mainhand_lastreleasetime, 85487);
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
			ternary = QSTR(53506, "pressed");
		}
		else
		{
			ternary = QSTR(53507, "let go");
		}
		QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(53505, "grip: %s's main hand %s at %.3f\n"), QF(E(xEntPlayer)->netname), ternary, G->time));
	}
	// if(cvar_hget(cvarh_vr_debug_carry) >= 2 && VRGetOffHandGrabbingBit(xEntPlayer) != VRGetOffHandPrevGrabbingBit(xEntPlayer))
	if (qbi::cvar_hget(G->cvarh_vr_debug_carry) >= 2.0f && (!(!(float)((int)E(xEntPlayer)->vrbits0 & (int)G->VR_ATT_DAGGER_))) != (!(!(float)((int)E(xEntPlayer)->vrbits0 & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_))))
	{
		// VRGetOffHandGrabbingBit(xEntPlayer) ? "pressed" : "let go", time));
		if (!((!(float)((int)E(xEntPlayer)->vrbits0 & (int)G->VR_ATT_DAGGER_)) != 0.0f))
		{
			ternary_77484 = QSTR(53506, "pressed");
		}
		else
		{
			ternary_77484 = QSTR(53507, "let go");
		}
		QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(53508, "grip: %s's off hand %s at %.3f\n"), QF(E(xEntPlayer)->netname), ternary_77484, G->time));
	}
	// }
	QCPP_LEAVE(); return;
}

// vr_handgrabutil.qc:69
float VR_HandGrabUtil_IsHandGrabbing (int xEntPlayer, float xHand)
{
	QCPP_ENTERF(555, 14);
	// return VRIsEntHandGrabbingBit(xEntPlayer, xHand);
	return QRET(((!(!(float)((int)E(xEntPlayer)->vrbits0 & (int)G->FL_CLIENT_))) * (xHand != G->cVR_OffHand)) + ((!(!(float)((int)E(xEntPlayer)->vrbits0 & (int)G->VR_ATT_DAGGER_))) * (xHand == G->cVR_OffHand)));
}

// vr_handgrabutil.qc:74
float VR_HandGrabUtil_IsHandPrevGrabbing (int xEntPlayer, float xHand)
{
	QCPP_ENTERF(556, 14);
	// return VRIsEntHandPrevGrabbingBit(xEntPlayer, xHand);
	return QRET(((!(!(float)((int)E(xEntPlayer)->vrbits0 & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_))) * (xHand != G->cVR_OffHand)) + ((!(!(float)((int)E(xEntPlayer)->vrbits0 & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_))) * (xHand == G->cVR_OffHand)));
}

// vr_handgrabutil.qc:79
float VR_HandGrabUtil_StartedHandGrabbing (int xEntPlayer, float xHand)
{
	QCPP_ENTERF(557, 17);
	float lastGrabTime, lastReleaseTime;
	// float lastGrabTime = VR_HandGrabUtil_Impl_GetLastGrabTime(xEntPlayer, xHand);
	lastGrabTime = (E(xEntPlayer)->mainhand_lastgrabtime * (xHand != G->cVR_OffHand)) + (E(xEntPlayer)->offhand_lastgrabtime * (xHand == G->cVR_OffHand));
	// float lastReleaseTime = VR_HandGrabUtil_Impl_GetLastReleaseTime(xEntPlayer, xHand);
	lastReleaseTime = (E(xEntPlayer)->mainhand_lastreleasetime * (xHand != G->cVR_OffHand)) + (E(xEntPlayer)->offhand_lastreleasetime * (xHand == G->cVR_OffHand));
	// if(lastReleaseTime + 0.125 > lastGrabTime)
	if ((lastReleaseTime + 0.125f) > lastGrabTime)
	{
		// return FALSE;
		return QRET(0.0f);
	}
	// return time < lastGrabTime + 0.125
	// && time > lastReleaseTime;
	return QRET((G->time < (lastGrabTime + 0.125f)) && (G->time > lastReleaseTime));
}

// vr_handgrabutil.qc:93
float VR_HandGrabUtil_IsHandReloadFlicking (int xEntPlayer, float xHand)
{
	QCPP_ENTERF(558, 14);
	// return VRIsEntHandReloadFlickingBit(xEntPlayer, xHand);
	return QRET(((!(!(float)((int)E(xEntPlayer)->vrbits0 & (int)G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_))) * (xHand != G->cVR_OffHand)) + ((!(!(float)((int)E(xEntPlayer)->vrbits0 & (int)G->QVR_VRBITS0_OFFHAND_RELOADFLICKING_))) * (xHand == G->cVR_OffHand)));
}

// vr_handgrabutil.qc:107
float VR_FoeGrab_HandHolds (int p, float xHand)
{
	QCPP_ENTERF(559, 2);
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
	return QRET(ternary == G->QVR_HS_RIGHT_HIP_HOLSTER_);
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
void VR_HandGrabUtil_Impl_GetLastGrabTime ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_HandGrabUtil_Impl_GetLastGrabTime (I(OFS_PARM0), F(OFS_PARM1));
}
void VR_HandGrabUtil_Impl_GetLastReleaseTime ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_HandGrabUtil_Impl_GetLastReleaseTime (I(OFS_PARM0), F(OFS_PARM1));
}
void VR_HandGrabUtil_UpdateState ()
{
	float *const qg = qcvm->globals;
	qc::VR_HandGrabUtil_UpdateState (I(OFS_PARM0));
	QCPP_DONEG();
}
void VR_HandGrabUtil_IsHandGrabbing ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_HandGrabUtil_IsHandGrabbing (I(OFS_PARM0), F(OFS_PARM1));
}
void VR_HandGrabUtil_IsHandPrevGrabbing ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_HandGrabUtil_IsHandPrevGrabbing (I(OFS_PARM0), F(OFS_PARM1));
}
void VR_HandGrabUtil_StartedHandGrabbing ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_HandGrabUtil_StartedHandGrabbing (I(OFS_PARM0), F(OFS_PARM1));
}
void VR_HandGrabUtil_IsHandReloadFlicking ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_HandGrabUtil_IsHandReloadFlicking (I(OFS_PARM0), F(OFS_PARM1));
}
void VR_FoeGrab_HandHolds ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_FoeGrab_HandHolds (I(OFS_PARM0), F(OFS_PARM1));
}
} // namespace qct
