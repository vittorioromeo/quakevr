// vr_gameutil.cpp -- the game code of QuakeC's vr_gameutil.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/vr.h"
#include "decls/vr_mg.h"
#include "gview/vr_gameutil.h"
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
constexpr int VR_GameUtil_InTutorialMap = 907;
constexpr int VR_GameUtil_InStartMap = 908;
constexpr int VR_GameUtil_InHoneyMap = 909;
constexpr int VR_GameUtil_EnableHoneyExtensions = 910;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm credits {54071}; // "credits"
constexpr game::StrImm h_end {54070}; // "h_end"
constexpr game::StrImm h_hub1 {54068}; // "h_hub1"
constexpr game::StrImm h_hub2 {54069}; // "h_hub2"
constexpr game::StrImm honey {54067}; // "honey"
constexpr game::StrImm saint {54066}; // "saint"
constexpr game::StrImm start {54065}; // "start"
constexpr game::StrImm vrtutorial {54064}; // "vrtutorial"
} // namespace qstr
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// vr_gameutil.qc:9
float VR_GameUtil_InTutorialMap ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_GameUtil_InTutorialMap);
	// return mapname == "vrtutorial";
	return QCPP_SEQ (G->mapname, qstr::vrtutorial);
}

// vr_gameutil.qc:14
float VR_GameUtil_InStartMap ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_GameUtil_InStartMap);
	// return (mapname == "start");
	return QCPP_SEQ (G->mapname, qstr::start);
}

// vr_gameutil.qc:19
float VR_GameUtil_InHoneyMap ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_GameUtil_InHoneyMap);
	float t0;
	// return (mapname == "saint") ||
	// (mapname == "honey") ||
	t0 = QCPP_SEQ (G->mapname, qstr::saint) || QCPP_SEQ (G->mapname, qstr::honey);
	// (mapname == "h_hub1") ||
	t0 = t0 || QCPP_SEQ (G->mapname, qstr::h_hub1);
	// (mapname == "h_hub2") ||
	t0 = t0 || QCPP_SEQ (G->mapname, qstr::h_hub2);
	// (mapname == "h_end") ||
	t0 = t0 || QCPP_SEQ (G->mapname, qstr::h_end);
	// (mapname == "credits");
	return t0 || QCPP_SEQ (G->mapname, qstr::credits);
}

// vr_gameutil.qc:29
float VR_GameUtil_EnableHoneyExtensions ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_GameUtil_EnableHoneyExtensions);
	float t0;
	// if(MG_WorldCampaign()) return FALSE;
	t0 = qc::MG_WorldCampaign () != 0.0f;
	if (QI (t0))
	{
		return 0.0f;
	}
	// if((VR_GameUtil_InStartMap() && cvar_hget(cvarh_vr_honey_context)) || VR_GameUtil_InHoneyMap())
	t0 = qc::VR_GameUtil_InStartMap ();
	if (t0 != 0.0f)
	{
		F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_honey_context);
	}
	if ((t0 && F (OFS_RETURN)) || qc::VR_GameUtil_InHoneyMap ())
	{
		// return TRUE;
		return G->TRUE_;
	}
	// return FALSE;
	return 0.0f;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_GameUtil_InTutorialMap ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_GameUtil_InTutorialMap ();
}
void VR_GameUtil_InStartMap ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_GameUtil_InStartMap ();
}
void VR_GameUtil_InHoneyMap ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_GameUtil_InHoneyMap ();
}
void VR_GameUtil_EnableHoneyExtensions ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_GameUtil_EnableHoneyExtensions ();
}
} // namespace qct
