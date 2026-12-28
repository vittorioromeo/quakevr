// vr_grab.cpp -- the game code of QuakeC's vr_grab.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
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
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_Grab_Query = 537;
constexpr int VR_Grab_Name = 538;
constexpr int VR_Grab_Answers = 539;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm ammo_pouch {53497}; // "ammo pouch"
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm grabquery_s_hand_s_s_1f {53499}; // "grabquery: %s hand, %s (%s, %.1f u)%s\n"
constexpr game::StrImm grenade_pouch {53496}; // "grenade pouch"
constexpr game::StrImm made {53502}; // "made"
constexpr game::StrImm main {53500}; // "main"
constexpr game::StrImm none {53498}; // "none"
constexpr game::StrImm not_the_s_s {53503}; // ", not the %s's"
constexpr game::StrImm off {53501}; // "off"
constexpr game::StrImm torch {53495}; // "torch"
} // namespace qstr
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// vr_grab.qc:37
float VR_Grab_Query (float xHand, float xUpTo)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Grab_Query);
	// vr_grab_ent = world;
	G->vr_grab_ent = G->world;
	// vr_grab_dist = 0;
	G->vr_grab_dist = 0.0f;
	// if(xUpTo >= VR_GRAB_TORCH && VR_WallTorch_GrabCandidate(xHand))
	if (xUpTo >= qk::VR_GRAB_TORCH && qc::VR_WallTorch_GrabCandidate (game::self (), xHand))
	{
		// return VR_GRAB_TORCH;
		return qk::VR_GRAB_TORCH;
	}
	// if(xUpTo >= VR_GRAB_GRENADE_POUCH && VR_HandGrenade_GrabCandidate(xHand))
	if (xUpTo >= qk::VR_GRAB_GRENADE_POUCH && qc::VR_HandGrenade_GrabCandidate (game::self (), xHand))
	{
		// return VR_GRAB_GRENADE_POUCH;
		return qk::VR_GRAB_GRENADE_POUCH;
	}
	// if(xUpTo >= VR_GRAB_AMMO_POUCH && VR_Reload_GrabCandidate(xHand))
	if (xUpTo >= qk::VR_GRAB_AMMO_POUCH && qc::VR_Reload_GrabCandidate (xHand))
	{
		// return VR_GRAB_AMMO_POUCH;
		return qk::VR_GRAB_AMMO_POUCH;
	}
	// return VR_GRAB_NONE;
	return 0.0f;
}

// vr_grab.qc:56
game::Str VR_Grab_Name (float xKind)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Grab_Name);
	int ternary;
	// if(xKind == VR_GRAB_TORCH)
	if (xKind == qk::VR_GRAB_TORCH)
	{
		// return "torch";
		return qstr::torch;
	}
	// if(xKind == VR_GRAB_GRENADE_POUCH)
	if (xKind == qk::VR_GRAB_GRENADE_POUCH)
	{
		// return "grenade pouch";
		return qstr::grenade_pouch;
	}
	// if(xKind == VR_GRAB_AMMO_POUCH)
	if (xKind == qk::VR_GRAB_AMMO_POUCH)
	{
		// return "ammo pouch";
		return qstr::ammo_pouch;
	}
	// return xKind == VR_GRAB_NONE ? "none" : ftos(xKind);
	if (xKind == qk::VR_GRAB_NONE)
	{
		ternary = qstr::none.id ();
		return game::Str (ternary);
	}
	ternary = bi::ftos (xKind).id ();
	return game::Str (ternary);
}

// vr_grab.qc:74
float VR_Grab_Answers (float xHand, float xKind)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Grab_Answers);
	float kind, t1;
	int ternary, ternary_77503, ternary_77504;
	// float kind = VR_Grab_Query(xHand, xKind);
	kind = qc::VR_Grab_Query (xHand, xKind);
	// if(kind != VR_GRAB_NONE && cvar_hget(cvarh_vr_debug_grab))
	if (kind != qk::VR_GRAB_NONE && qbi::cvar_hget (G->cvarh_vr_debug_grab))
	{
		// bprint(sprintf("grabquery: %s hand, %s (%s, %.1f u)%s\n", xHand == cVR_MainHand ? "main" : "off", VR_Grab_Name(kind),
		if (xHand == qk::cVR_MainHand)
		{
			ternary = qstr::main.id ();
		}
		else
		{
			ternary = qstr::off.id ();
		}
		// vr_grab_ent == world ? "made" : vr_grab_ent.classname, vr_grab_dist,
		t1 = qc::VR_Grab_Name (kind).bits ();
		if (G->vr_grab_ent == G->world)
		{
			ternary_77503 = qstr::made.id ();
		}
		else
		{
			ternary_77503 = E (G->vr_grab_ent)->classname.id ();
			// kind == xKind ? "" : sprintf(", not the %s's", VR_Grab_Name(xKind))));
		}
		if (kind == xKind)
		{
			ternary_77504 = qstr::empty.id ();
		}
		else
		{
			I (OFS_RETURN) = qc::VR_Grab_Name (xKind).id ();
			ternary_77504 = bi::sprintf (qstr::not_the_s_s, F (OFS_RETURN)).id ();
		}
		bi::bprint (bi::sprintf (qstr::grabquery_s_hand_s_s_1f, ternary, t1, ternary_77503, G->vr_grab_dist, ternary_77504));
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
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Grab_Query (F (OFS_PARM0), F (OFS_PARM1));
}
void VR_Grab_Name ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_Grab_Name (F (OFS_PARM0)).id ();
}
void VR_Grab_Answers ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Grab_Answers (F (OFS_PARM0), F (OFS_PARM1));
}
} // namespace qct
