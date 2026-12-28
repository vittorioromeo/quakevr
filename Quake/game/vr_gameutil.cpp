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
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_GameUtil_InTutorialMap = 907;
constexpr int VR_GameUtil_InStartMap = 908;
constexpr int VR_GameUtil_InHoneyMap = 909;
constexpr int VR_GameUtil_EnableHoneyExtensions = 910;
} // namespace fnum
namespace bi = game::bi;
} // namespace

namespace qc
{

// vr_gameutil.qc:9
float VR_GameUtil_InTutorialMap ()
{
	QCPP_FN (VR_GameUtil_InTutorialMap);
	return QCPP_SEQ (G->mapname, QS ("vrtutorial"));
}

// vr_gameutil.qc:14
float VR_GameUtil_InStartMap ()
{
	QCPP_FN (VR_GameUtil_InStartMap);
	return QCPP_SEQ (G->mapname, QS ("start"));
}

// vr_gameutil.qc:19
float VR_GameUtil_InHoneyMap ()
{
	QCPP_FN (VR_GameUtil_InHoneyMap);
	return QCPP_SEQ (G->mapname, QS ("saint")) || QCPP_SEQ (G->mapname, QS ("honey")) ||
	       QCPP_SEQ (G->mapname, QS ("h_hub1")) || QCPP_SEQ (G->mapname, QS ("h_hub2")) ||
	       QCPP_SEQ (G->mapname, QS ("h_end")) || QCPP_SEQ (G->mapname, QS ("credits"));
}

// vr_gameutil.qc:29
float VR_GameUtil_EnableHoneyExtensions ()
{
	QCPP_FN (VR_GameUtil_EnableHoneyExtensions);
	if (qc::MG_WorldCampaign () != 0.0f)
	{
		return 0.0f;
	}
	float t0 = qc::VR_GameUtil_InStartMap ();
	if (t0 != 0.0f)
	{
		F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_honey_context);
	}
	if ((t0 && F (OFS_RETURN)) || qc::VR_GameUtil_InHoneyMap ())
	{
		return 1.0f;
	}
	return 0.0f;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
