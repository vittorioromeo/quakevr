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
	G->vr_grab_ent = G->world;
	G->vr_grab_dist = 0.0f;
	if (xUpTo >= qk::VR_GRAB_TORCH && qc::VR_WallTorch_GrabCandidate (game::self (), xHand))
	{
		return qk::VR_GRAB_TORCH;
	}
	if (xUpTo >= qk::VR_GRAB_GRENADE_POUCH && qc::VR_HandGrenade_GrabCandidate (game::self (), xHand))
	{
		return qk::VR_GRAB_GRENADE_POUCH;
	}
	if (xUpTo >= qk::VR_GRAB_AMMO_POUCH && qc::VR_Reload_GrabCandidate (xHand))
	{
		return qk::VR_GRAB_AMMO_POUCH;
	}
	return qk::VR_GRAB_NONE;
}

// vr_grab.qc:56
game::Str VR_Grab_Name (float xKind)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Grab_Name);
	int ternary;
	if (xKind == qk::VR_GRAB_TORCH)
	{
		return qstr::torch;
	}
	if (xKind == qk::VR_GRAB_GRENADE_POUCH)
	{
		return qstr::grenade_pouch;
	}
	if (xKind == qk::VR_GRAB_AMMO_POUCH)
	{
		return qstr::ammo_pouch;
	}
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
	int ternary_77504;
	float kind = qc::VR_Grab_Query (xHand, xKind);
	if (kind != qk::VR_GRAB_NONE && qbi::cvar_hget (G->cvarh_vr_debug_grab))
	{
		int ternary = xHand == qk::cVR_MainHand ? qstr::main.id () : qstr::off.id ();
		float t1 = qc::VR_Grab_Name (kind).bits ();
		int ternary_77503 = G->vr_grab_ent == G->world ? qstr::made.id () : E (G->vr_grab_ent)->classname.id ();
		if (kind == xKind)
		{
			ternary_77504 = qstr::empty.id ();
		}
		else
		{
			int t90 = qc::VR_Grab_Name (xKind).id ();
			ternary_77504 = bi::sprintf (qstr::not_the_s_s, QF (t90)).id ();
		}
		bi::bprint (bi::sprintf (qstr::grabquery_s_hand_s_s_1f, ternary, t1, ternary_77503, G->vr_grab_dist, ternary_77504));
	}
	return kind == xKind;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
