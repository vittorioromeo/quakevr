// vr_grab.cpp -- the game code of QuakeC's vr_grab.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/vr.h"
#include "decls/vr_reload.h"
#include "gview/vr_grab.h"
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
constexpr int ftos = 23;
constexpr int sprintf = 65;
constexpr int bprint = 21;
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_Grab_Query = 537;
constexpr int VR_Grab_Name = 538;
constexpr int VR_Grab_Answers = 539;
} // namespace fnum
using game::FnFrame;
} // namespace

namespace qc
{

// vr_grab.qc:37
float VR_Grab_Query (float xHand, float xUpTo)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Grab_Query, 4);
	// vr_grab_ent = world;
	G->vr_grab_ent = G->world;
	// vr_grab_dist = 0;
	G->vr_grab_dist = 0.0f;
	// if(xUpTo >= VR_GRAB_TORCH && VR_WallTorch_GrabCandidate(xHand))
	if (xUpTo >= G->IID_HORN_OF_CONJURING_ && qc::VR_WallTorch_GrabCandidate(xHand))
	{
		// return VR_GRAB_TORCH;
		return G->IID_HORN_OF_CONJURING_;
	}
	// if(xUpTo >= VR_GRAB_GRENADE_POUCH && VR_HandGrenade_GrabCandidate(xHand))
	if (xUpTo >= G->VR_GRAB_GRENADE_POUCH_ && qc::VR_HandGrenade_GrabCandidate(xHand))
	{
		// return VR_GRAB_GRENADE_POUCH;
		return G->VR_GRAB_GRENADE_POUCH_;
	}
	// if(xUpTo >= VR_GRAB_AMMO_POUCH && VR_Reload_GrabCandidate(xHand))
	if (xUpTo >= G->VR_GRAB_AMMO_POUCH_ && qc::VR_Reload_GrabCandidate(xHand))
	{
		// return VR_GRAB_AMMO_POUCH;
		return G->VR_GRAB_AMMO_POUCH_;
	}
	// return VR_GRAB_NONE;
	return 0.0f;
}

// vr_grab.qc:56
int VR_Grab_Name (float xKind)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Grab_Name, 2);
	int ternary;
	// if(xKind == VR_GRAB_TORCH)
	if (xKind == G->IID_HORN_OF_CONJURING_)
	{
		// return "torch";
		return QSTR(53495, "torch");
	}
	// if(xKind == VR_GRAB_GRENADE_POUCH)
	if (xKind == G->VR_GRAB_GRENADE_POUCH_)
	{
		// return "grenade pouch";
		return QSTR(53496, "grenade pouch");
	}
	// if(xKind == VR_GRAB_AMMO_POUCH)
	if (xKind == G->VR_GRAB_AMMO_POUCH_)
	{
		// return "ammo pouch";
		return QSTR(53497, "ammo pouch");
	}
	// return xKind == VR_GRAB_NONE ? "none" : ftos(xKind);
	if (xKind == G->cVR_OffHand)
	{
		ternary = QSTR(53498, "none");
		return ternary;
	}
	ternary = QBUILTINI(qb::ftos, xKind);
	return ternary;
}

// vr_grab.qc:74
float VR_Grab_Answers (float xHand, float xKind)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Grab_Answers, 3);
	float kind, t1;
	int ternary, ternary_77503, ternary_77504;
	// float kind = VR_Grab_Query(xHand, xKind);
	kind = qc::VR_Grab_Query(xHand, xKind);
	// if(kind != VR_GRAB_NONE && cvar_hget(cvarh_vr_debug_grab))
	if (kind != G->cVR_OffHand && qbi::cvar_hget(G->cvarh_vr_debug_grab))
	{
		// bprint(sprintf("grabquery: %s hand, %s (%s, %.1f u)%s\n", xHand == cVR_MainHand ? "main" : "off", VR_Grab_Name(kind),
		if (xHand == G->TRUE_)
		{
			ternary = QSTR(53500, "main");
		}
		else
		{
			ternary = QSTR(53501, "off");
		}
		I(OFS_RETURN) = qc::VR_Grab_Name(kind);
		// vr_grab_ent == world ? "made" : vr_grab_ent.classname, vr_grab_dist,
		t1 = F(OFS_RETURN);
		if (G->vr_grab_ent == G->world)
		{
			ternary_77503 = QSTR(53502, "made");
		}
		else
		{
			ternary_77503 = E(G->vr_grab_ent)->classname.id ();
			// kind == xKind ? "" : sprintf(", not the %s's", VR_Grab_Name(xKind))));
		}
		if (kind == xKind)
		{
			ternary_77504 = QSTR(53425, "");
		}
		else
		{
			I(OFS_RETURN) = qc::VR_Grab_Name(xKind);
			ternary_77504 = QBUILTINI(qb::sprintf, QSTR(53503, ", not the %s's"), F(OFS_RETURN));
		}
		QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(53499, "grabquery: %s hand, %s (%s, %.1f u)%s\n"), ternary, t1, ternary_77503, G->vr_grab_dist, ternary_77504));
	}
	// return kind == xKind;
	return kind == xKind;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_Grab_Query ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Grab_Query (F(OFS_PARM0), F(OFS_PARM1));
}
void VR_Grab_Name ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::VR_Grab_Name (F(OFS_PARM0));
}
void VR_Grab_Answers ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Grab_Answers (F(OFS_PARM0), F(OFS_PARM1));
}
} // namespace qct
