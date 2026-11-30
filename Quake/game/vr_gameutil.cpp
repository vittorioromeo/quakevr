// vr_gameutil.cpp -- the game code of QuakeC's vr_gameutil.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/vr.h"
#include "decls/vr_mg.h"
#include "game_globals.h"
#include "game_fields.h"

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
} // namespace

namespace qc
{

// vr_gameutil.qc:9
float VR_GameUtil_InTutorialMap ()
{
	QCPP_ENTERF(907, 2);
	// return mapname == "vrtutorial";
	return QRET(QCPP_SEQ(G->mapname, QSTR(54064, "vrtutorial")));
}

// vr_gameutil.qc:14
float VR_GameUtil_InStartMap ()
{
	QCPP_ENTERF(908, 2);
	// return (mapname == "start");
	return QRET(QCPP_SEQ(G->mapname, QSTR(54065, "start")));
}

// vr_gameutil.qc:19
float VR_GameUtil_InHoneyMap ()
{
	QCPP_ENTERF(909, 12);
	float t0;
	// return (mapname == "saint") ||
	// (mapname == "honey") ||
	t0 = QCPP_SEQ(G->mapname, QSTR(54066, "saint")) || QCPP_SEQ(G->mapname, QSTR(54067, "honey"));
	// (mapname == "h_hub1") ||
	t0 = t0 || QCPP_SEQ(G->mapname, QSTR(54068, "h_hub1"));
	// (mapname == "h_hub2") ||
	t0 = t0 || QCPP_SEQ(G->mapname, QSTR(54069, "h_hub2"));
	// (mapname == "h_end") ||
	t0 = t0 || QCPP_SEQ(G->mapname, QSTR(54070, "h_end"));
	// (mapname == "credits");
	return QRET(t0 || QCPP_SEQ(G->mapname, QSTR(54071, "credits")));
}

// vr_gameutil.qc:29
float VR_GameUtil_EnableHoneyExtensions ()
{
	QCPP_ENTERF(910, 1);
	float t0;
	// if(MG_WorldCampaign()) return FALSE;
	t0 = qc::MG_WorldCampaign() != 0.0f;
	if (QI(t0))
	{
		return QRET(0.0f);
	}
	// if((VR_GameUtil_InStartMap() && cvar_hget(cvarh_vr_honey_context)) || VR_GameUtil_InHoneyMap())
	t0 = qc::VR_GameUtil_InStartMap();
	if (t0 != 0.0f)
	{
		F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_honey_context);
	}
	if ((t0 && F(OFS_RETURN)) || qc::VR_GameUtil_InHoneyMap())
	{
		// return TRUE;
		return QRET(G->TRUE_);
	}
	// return FALSE;
	return QRET(0.0f);
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_GameUtil_InTutorialMap ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_GameUtil_InTutorialMap ();
}
void VR_GameUtil_InStartMap ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_GameUtil_InStartMap ();
}
void VR_GameUtil_InHoneyMap ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_GameUtil_InHoneyMap ();
}
void VR_GameUtil_EnableHoneyExtensions ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_GameUtil_EnableHoneyExtensions ();
}
} // namespace qct
