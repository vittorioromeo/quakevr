// vr_haptics.cpp -- the game code of QuakeC's vr_haptics.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/vr.h"
#include "gview/vr_haptics.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
} // namespace fld
namespace qb
{
constexpr int haptic = 71;
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_Haptic_Both = 501;
constexpr int VR_Haptic_Pickup = 502;
constexpr int VR_Haptic_Refuse = 503;
constexpr int VR_Haptic_FaintTap = 504;
constexpr int VR_Haptic_HolsterHover = 505;
constexpr int VR_Haptic_GrabProp = 506;
constexpr int VR_Haptic_SoftKnock = 507;
constexpr int VR_Haptic_KnockOut = 508;
constexpr int VR_Haptic_PackFull = 509;
constexpr int VR_Haptic_RagdollTouch = 510;
constexpr int VR_Haptic_LampDetach = 511;
constexpr int VR_Haptic_LampAttach = 512;
constexpr int VR_Haptic_GrenadeTrap = 513;
constexpr int VR_Haptic_GrenadeTick = 514;
constexpr int VR_Haptic_ForceCatch = 515;
constexpr int VR_Haptic_ForceLaunch = 516;
constexpr int VR_Haptic_ForceEligible = 517;
constexpr int VR_Haptic_ForceTarget = 518;
constexpr int VR_Haptic_GrabFoe = 519;
constexpr int VR_Haptic_FoeTorn = 520;
constexpr int VR_Haptic_FoeDown = 521;
constexpr int VR_Haptic_FoeHolds = 522;
constexpr int VR_Haptic_FoeBreakFree = 523;
constexpr int VR_Haptic_NeckSnap = 524;
constexpr int VR_Haptic_NeckCrack = 525;
constexpr int VR_Haptic_NeckBreak = 526;
} // namespace fnum
using game::FnFrame;
} // namespace

namespace qc
{

// vr_haptics.qc:8
void VR_Haptic_Both (int xPreset)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Haptic_Both, 2);
	// xPreset(cVR_OffHand);
	QCALLD(xPreset, G->cVR_OffHand);
	// xPreset(cVR_MainHand);
	QCALLD(xPreset, G->TRUE_);
	// };
}

// vr_haptics.qc:16
void VR_Haptic_Pickup (float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Haptic_Pickup, 6);
	// void(float xHand) VR_Haptic_Pickup = { haptic(xHand, 0.0, 0.3, 75, 1.0); };
	QBUILTIN(qb::haptic, xHand, 0.0f, 0.300000012f, 75.0f, 1.0f);
}

// vr_haptics.qc:20
void VR_Haptic_Refuse (float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Haptic_Refuse, 6);
	// haptic(xHand, 0.0, 0.06, 40, 0.8);
	QBUILTIN(qb::haptic, xHand, 0.0f, 0.0599999987f, 40.0f, 0.800000012f);
	// haptic(xHand, 0.12, 0.06, 40, 0.8);
	QBUILTIN(qb::haptic, xHand, 0.119999997f, 0.0599999987f, 40.0f, 0.800000012f);
	// };
}

// vr_haptics.qc:27
void VR_Haptic_FaintTap (float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Haptic_FaintTap, 6);
	// haptic(xHand, 0.0, 0.03, 40, 0.3);
	QBUILTIN(qb::haptic, xHand, 0.0f, 0.0299999993f, 40.0f, 0.300000012f);
	// haptic(xHand, 0.08, 0.03, 40, 0.3);
	QBUILTIN(qb::haptic, xHand, 0.0799999982f, 0.0299999993f, 40.0f, 0.300000012f);
	// };
}

// vr_haptics.qc:35
void VR_Haptic_HolsterHover (float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Haptic_HolsterHover, 2);
	float t;
	// float t = max(0.05, cvar_hget(cvarh_vr_holster_haptic_time));
	t = qbi::max_(0.0500000007f, qbi::cvar_hget(G->cvarh_vr_holster_haptic_time));
	// haptic(xHand, 0.0, t * 0.45, 80, 0.65);
	QBUILTIN(qb::haptic, xHand, 0.0f, t * 0.449999988f, 80.0f, 0.649999976f);
	// haptic(xHand, t * 0.4, t * 0.35, 80, 0.4);
	QBUILTIN(qb::haptic, xHand, t * 0.400000006f, t * 0.349999994f, 80.0f, 0.400000006f);
	// haptic(xHand, t * 0.7, t * 0.3, 80, 0.2);
	QBUILTIN(qb::haptic, xHand, t * 0.699999988f, t * 0.300000012f, 80.0f, 0.200000003f);
	// };
}

// vr_haptics.qc:45
void VR_Haptic_GrabProp (float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Haptic_GrabProp, 6);
	// void(float xHand) VR_Haptic_GrabProp = { haptic(xHand, 0.0, 0.1, 70, 0.6); };
	QBUILTIN(qb::haptic, xHand, 0.0f, 0.100000001f, 70.0f, 0.600000024f);
}

// vr_haptics.qc:48
void VR_Haptic_SoftKnock (float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Haptic_SoftKnock, 6);
	// void(float xHand) VR_Haptic_SoftKnock = { haptic(xHand, 0.0, 0.05, 60, 0.3); };
	QBUILTIN(qb::haptic, xHand, 0.0f, 0.0500000007f, 60.0f, 0.300000012f);
}

// vr_haptics.qc:52
void VR_Haptic_KnockOut (float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Haptic_KnockOut, 6);
	// void(float xHand) VR_Haptic_KnockOut = { haptic(xHand, 0.0, 0.12, 70, 1.0); };
	QBUILTIN(qb::haptic, xHand, 0.0f, 0.119999997f, 70.0f, 1.0f);
}

// vr_haptics.qc:55
void VR_Haptic_PackFull (float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Haptic_PackFull, 6);
	// void(float xHand) VR_Haptic_PackFull = { haptic(xHand, 0.0, 0.06, 40, 0.9); };
	QBUILTIN(qb::haptic, xHand, 0.0f, 0.0599999987f, 40.0f, 0.899999976f);
}

// vr_haptics.qc:58
void VR_Haptic_RagdollTouch (float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Haptic_RagdollTouch, 6);
	// void(float xHand) VR_Haptic_RagdollTouch = { haptic(xHand, 0.0, 0.08, 60, 0.5); };
	QBUILTIN(qb::haptic, xHand, 0.0f, 0.0799999982f, 60.0f, 0.5f);
}

// vr_haptics.qc:61
void VR_Haptic_LampDetach (float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Haptic_LampDetach, 6);
	// void(float xHand) VR_Haptic_LampDetach = { haptic(xHand, 0, 0.06, 90, 0.6); };
	QBUILTIN(qb::haptic, xHand, 0.0f, 0.0599999987f, 90.0f, 0.600000024f);
}

// vr_haptics.qc:63
void VR_Haptic_LampAttach (float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Haptic_LampAttach, 6);
	// haptic(xHand, 0, 0.05, 120, 0.8);
	QBUILTIN(qb::haptic, xHand, 0.0f, 0.0500000007f, 120.0f, 0.800000012f);
	// haptic(xHand, 0.09, 0.05, 160, 0.5);
	QBUILTIN(qb::haptic, xHand, 0.0900000036f, 0.0500000007f, 160.0f, 0.5f);
	// };
}

// vr_haptics.qc:69
void VR_Haptic_GrenadeTrap (float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Haptic_GrenadeTrap, 6);
	// void(float xHand) VR_Haptic_GrenadeTrap = { haptic(xHand, 0.0, 0.06, 60, 0.5); };
	QBUILTIN(qb::haptic, xHand, 0.0f, 0.0599999987f, 60.0f, 0.5f);
}

// vr_haptics.qc:70
void VR_Haptic_GrenadeTick (float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Haptic_GrenadeTick, 6);
	// void(float xHand) VR_Haptic_GrenadeTick = { haptic(xHand, 0.0, 0.03, 140, 0.35); };
	QBUILTIN(qb::haptic, xHand, 0.0f, 0.0299999993f, 140.0f, 0.349999994f);
}

// vr_haptics.qc:76
void VR_Haptic_ForceCatch (float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Haptic_ForceCatch, 6);
	// haptic(xHand, 0.0, 0.07, 90, 0.85);
	QBUILTIN(qb::haptic, xHand, 0.0f, 0.0700000003f, 90.0f, 0.850000024f);
	// haptic(xHand, 0.06, 0.08, 70, 0.4);
	QBUILTIN(qb::haptic, xHand, 0.0599999987f, 0.0799999982f, 70.0f, 0.400000006f);
	// };
}

// vr_haptics.qc:80
void VR_Haptic_ForceLaunch (float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Haptic_ForceLaunch, 6);
	// void(float xHand) VR_Haptic_ForceLaunch = { haptic(xHand, 0.0, 0.12, 50, 0.6); };   // it flies to the hand
	QBUILTIN(qb::haptic, xHand, 0.0f, 0.119999997f, 50.0f, 0.600000024f);
}

// vr_haptics.qc:81
void VR_Haptic_ForceEligible (float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Haptic_ForceEligible, 6);
	// void(float xHand) VR_Haptic_ForceEligible = { haptic(xHand, 0.0, 0.08, 75, 0.2); }; // another one in reach
	QBUILTIN(qb::haptic, xHand, 0.0f, 0.0799999982f, 75.0f, 0.200000003f);
}

// vr_haptics.qc:82
void VR_Haptic_ForceTarget (float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Haptic_ForceTarget, 6);
	// void(float xHand) VR_Haptic_ForceTarget = { haptic(xHand, 0.0, 0.1, 100, 0.5); };   // the one targeted
	QBUILTIN(qb::haptic, xHand, 0.0f, 0.100000001f, 100.0f, 0.5f);
}

// vr_haptics.qc:86
void VR_Haptic_GrabFoe (float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Haptic_GrabFoe, 6);
	// void(float xHand) VR_Haptic_GrabFoe = { haptic(xHand, 0, 0.08, 120, 0.6); };   // a foe taken
	QBUILTIN(qb::haptic, xHand, 0.0f, 0.0799999982f, 120.0f, 0.600000024f);
}

// vr_haptics.qc:87
void VR_Haptic_FoeTorn (float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Haptic_FoeTorn, 6);
	// void(float xHand) VR_Haptic_FoeTorn = { haptic(xHand, 0, 0.12, 60, 0.7); };    // torn from the hand
	QBUILTIN(qb::haptic, xHand, 0.0f, 0.119999997f, 60.0f, 0.699999988f);
}

// vr_haptics.qc:88
void VR_Haptic_FoeDown (float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Haptic_FoeDown, 6);
	// void(float xHand) VR_Haptic_FoeDown = { haptic(xHand, 0, 0.18, 90, 1); };      // thrown down
	QBUILTIN(qb::haptic, xHand, 0.0f, 0.180000007f, 90.0f, 1.0f);
}

// vr_haptics.qc:89
void VR_Haptic_FoeHolds (float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Haptic_FoeHolds, 6);
	// void(float xHand) VR_Haptic_FoeHolds = { haptic(xHand, 0, 0.1, 40, 0.5); };    // too strong: it holds its ground
	QBUILTIN(qb::haptic, xHand, 0.0f, 0.100000001f, 40.0f, 0.5f);
}

// vr_haptics.qc:90
void VR_Haptic_FoeBreakFree (float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Haptic_FoeBreakFree, 6);
	// void(float xHand) VR_Haptic_FoeBreakFree = { haptic(xHand, 0, 0.2, 60, 0.9); }; // it broke free
	QBUILTIN(qb::haptic, xHand, 0.0f, 0.200000003f, 60.0f, 0.899999976f);
}

// vr_haptics.qc:91
void VR_Haptic_NeckSnap (float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Haptic_NeckSnap, 6);
	// void(float xHand) VR_Haptic_NeckSnap = { haptic(xHand, 0, 0.15, 50, 0.8); };    // its neck snapped (no damage)
	QBUILTIN(qb::haptic, xHand, 0.0f, 0.150000006f, 50.0f, 0.800000012f);
}

// vr_haptics.qc:92
void VR_Haptic_NeckCrack (float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Haptic_NeckCrack, 6);
	// void(float xHand) VR_Haptic_NeckCrack = { haptic(xHand, 0, 0.2, 45, 0.9); };    // a tough one's neck hurt
	QBUILTIN(qb::haptic, xHand, 0.0f, 0.200000003f, 45.0f, 0.899999976f);
}

// vr_haptics.qc:93
void VR_Haptic_NeckBreak (float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Haptic_NeckBreak, 6);
	// void(float xHand) VR_Haptic_NeckBreak = { haptic(xHand, 0, 0.25, 45, 1); };     // its neck broken: dead
	QBUILTIN(qb::haptic, xHand, 0.0f, 0.25f, 45.0f, 1.0f);
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_Haptic_Both ()
{
	float *const qg = qcvm->globals;
	qc::VR_Haptic_Both (I(OFS_PARM0));
	QCPP_DONEG();
}
void VR_Haptic_Pickup ()
{
	float *const qg = qcvm->globals;
	qc::VR_Haptic_Pickup (F(OFS_PARM0));
	QCPP_DONEG();
}
void VR_Haptic_Refuse ()
{
	float *const qg = qcvm->globals;
	qc::VR_Haptic_Refuse (F(OFS_PARM0));
	QCPP_DONEG();
}
void VR_Haptic_FaintTap ()
{
	float *const qg = qcvm->globals;
	qc::VR_Haptic_FaintTap (F(OFS_PARM0));
	QCPP_DONEG();
}
void VR_Haptic_HolsterHover ()
{
	float *const qg = qcvm->globals;
	qc::VR_Haptic_HolsterHover (F(OFS_PARM0));
	QCPP_DONEG();
}
void VR_Haptic_GrabProp ()
{
	float *const qg = qcvm->globals;
	qc::VR_Haptic_GrabProp (F(OFS_PARM0));
	QCPP_DONEG();
}
void VR_Haptic_SoftKnock ()
{
	float *const qg = qcvm->globals;
	qc::VR_Haptic_SoftKnock (F(OFS_PARM0));
	QCPP_DONEG();
}
void VR_Haptic_KnockOut ()
{
	float *const qg = qcvm->globals;
	qc::VR_Haptic_KnockOut (F(OFS_PARM0));
	QCPP_DONEG();
}
void VR_Haptic_PackFull ()
{
	float *const qg = qcvm->globals;
	qc::VR_Haptic_PackFull (F(OFS_PARM0));
	QCPP_DONEG();
}
void VR_Haptic_RagdollTouch ()
{
	float *const qg = qcvm->globals;
	qc::VR_Haptic_RagdollTouch (F(OFS_PARM0));
	QCPP_DONEG();
}
void VR_Haptic_LampDetach ()
{
	float *const qg = qcvm->globals;
	qc::VR_Haptic_LampDetach (F(OFS_PARM0));
	QCPP_DONEG();
}
void VR_Haptic_LampAttach ()
{
	float *const qg = qcvm->globals;
	qc::VR_Haptic_LampAttach (F(OFS_PARM0));
	QCPP_DONEG();
}
void VR_Haptic_GrenadeTrap ()
{
	float *const qg = qcvm->globals;
	qc::VR_Haptic_GrenadeTrap (F(OFS_PARM0));
	QCPP_DONEG();
}
void VR_Haptic_GrenadeTick ()
{
	float *const qg = qcvm->globals;
	qc::VR_Haptic_GrenadeTick (F(OFS_PARM0));
	QCPP_DONEG();
}
void VR_Haptic_ForceCatch ()
{
	float *const qg = qcvm->globals;
	qc::VR_Haptic_ForceCatch (F(OFS_PARM0));
	QCPP_DONEG();
}
void VR_Haptic_ForceLaunch ()
{
	float *const qg = qcvm->globals;
	qc::VR_Haptic_ForceLaunch (F(OFS_PARM0));
	QCPP_DONEG();
}
void VR_Haptic_ForceEligible ()
{
	float *const qg = qcvm->globals;
	qc::VR_Haptic_ForceEligible (F(OFS_PARM0));
	QCPP_DONEG();
}
void VR_Haptic_ForceTarget ()
{
	float *const qg = qcvm->globals;
	qc::VR_Haptic_ForceTarget (F(OFS_PARM0));
	QCPP_DONEG();
}
void VR_Haptic_GrabFoe ()
{
	float *const qg = qcvm->globals;
	qc::VR_Haptic_GrabFoe (F(OFS_PARM0));
	QCPP_DONEG();
}
void VR_Haptic_FoeTorn ()
{
	float *const qg = qcvm->globals;
	qc::VR_Haptic_FoeTorn (F(OFS_PARM0));
	QCPP_DONEG();
}
void VR_Haptic_FoeDown ()
{
	float *const qg = qcvm->globals;
	qc::VR_Haptic_FoeDown (F(OFS_PARM0));
	QCPP_DONEG();
}
void VR_Haptic_FoeHolds ()
{
	float *const qg = qcvm->globals;
	qc::VR_Haptic_FoeHolds (F(OFS_PARM0));
	QCPP_DONEG();
}
void VR_Haptic_FoeBreakFree ()
{
	float *const qg = qcvm->globals;
	qc::VR_Haptic_FoeBreakFree (F(OFS_PARM0));
	QCPP_DONEG();
}
void VR_Haptic_NeckSnap ()
{
	float *const qg = qcvm->globals;
	qc::VR_Haptic_NeckSnap (F(OFS_PARM0));
	QCPP_DONEG();
}
void VR_Haptic_NeckCrack ()
{
	float *const qg = qcvm->globals;
	qc::VR_Haptic_NeckCrack (F(OFS_PARM0));
	QCPP_DONEG();
}
void VR_Haptic_NeckBreak ()
{
	float *const qg = qcvm->globals;
	qc::VR_Haptic_NeckBreak (F(OFS_PARM0));
	QCPP_DONEG();
}
} // namespace qct
