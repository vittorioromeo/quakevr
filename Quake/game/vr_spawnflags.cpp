// vr_spawnflags.cpp -- the game code of QuakeC's vr_spawnflags.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/vr.h"
#include "decls/vr_ad.h"
#include "decls/vr_mg3.h"
#include "gview/vr_spawnflags.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
using game::Ent;
namespace bi = game::bi;
} // namespace

namespace qc
{

// One of AD's monsters that another map has in its own one's place (Randomized Enemies'): AD's code reads its spawnflags, by
// AD's bits, so those the map gave it, by the map's, are vr_run_kindflags.
static bool keepsMapFlags (Ent e)
{
	QCPP_VM ();
	return !e->vr_run_mapclass.empty () && qc::AD_Run (e) && !qc::AD_Rules ();
}

int VR_SF_MapFlags (Ent e)
{
	return (int)(keepsMapFlags (e) ? e->vr_run_kindflags : e->spawnflags);
}

// vr_spawnflags.qc:36
float VR_SF_Ruleset (Ent e)
{
	QCPP_FN (VR_SF_Ruleset);
	if (qc::AD_Run (e) != 0.0f && !keepsMapFlags (e))
	{
		return qk::VR_RULES_AD;
	}
	return qc::VR_Ruleset ();
}

// vr_spawnflags.qc:46
float VR_SF_Bit (float r, float m)
{
	QCPP_FN (VR_SF_Bit);
	// (QC/ad/ad_defscustom.qc: MON_SPAWN_*, ENT_STARTOFF, ITEM_RESPAWN; ad_triggers.qc TRIG_CMAPRESETINV)
	if (r == qk::VR_RULES_AD)
	{
		if (m == qk::VR_SF_MON_DELAYED)
		{
			return 64.0f;
		}
		if (m == qk::VR_SF_MON_ANGRY)
		{
			return 128.0f;
		}
		if (m == qk::VR_SF_MON_NOSPAWNFX)
		{
			return 32.0f;
		}
		if (m == qk::VR_SF_STARTOFF)
		{
			return 64.0f;
		}
		if (m == qk::VR_SF_ITEM_RESPAWN)
		{
			return 16.0f;
		}
		if (!(m == qk::VR_SF_EXIT_RESETINV))
		{
			return 0.0f;
		}
		return 2.0f;
	}
	// (the re-release's monsters.qc/subs.qc: not in single player, not in coop)
	if (r == qk::VR_RULES_MG)
	{
		if (m == qk::VR_SF_COOP_ONLY)
		{
			return 32768.0f;
		}
		if (!(m == qk::VR_SF_NOT_COOP))
		{
			return 0.0f;
		}
		return 131072.0f;
	}
	// (Copper's constants.qc SPAWN_*; inert until Copper's maps are detected: DWELL.md P1b)
	if (r == qk::VR_RULES_COPPER)
	{
		if (m == qk::VR_SF_MON_DELAYED)
		{
			return 16.0f;
		}
		if (m == qk::VR_SF_MON_ANGRY)
		{
			return 128.0f;
		}
		if (m == qk::VR_SF_MON_NOSPAWNFX)
		{
			return 32.0f;
		}
		if (m == qk::VR_SF_MON_NOTELEFRAG)
		{
			return 64.0f;
		}
		if (m == qk::VR_SF_COOP_ONLY)
		{
			return 4096.0f;
		}
		if (m == qk::VR_SF_NOT_COOP)
		{
			return 8192.0f;
		}
	}
	return 0.0f;
}

// An entity of the map that isn't in this game: for co-op only, in a single-player one, or the other way round.
bool VR_SF_NotInThisGame (Ent e)
{
	QCPP_VM ();
	const float flag = qc::VR_SF_Bit (qc::VR_Ruleset (), G->coop ? qk::VR_SF_NOT_COOP : qk::VR_SF_COOP_ONLY);
	return ((int)e->spawnflags & (int)flag) != 0;
}

// vr_spawnflags.qc:77
float VR_SF_SpawnInhibited (Ent self)
{
	QCPP_FN (VR_SF_SpawnInhibited);
	// (MG3's campaign only)
	if (qc::MG3_RuneRemoved (self) != 0.0f)
	{
		return 1.0f;
	}
	if (qc::VR_SF_NotInThisGame (self))
	{
		bi::remove (self);
		return 1.0f;
	}
	return 0.0f;
}

// vr_spawnflags.qc:90
float VR_SF_Has (Ent e, float m)
{
	QCPP_FN (VR_SF_Has);
	float b = qc::VR_SF_Bit (qc::VR_SF_Ruleset (e), m);
	return (b != 0.0f) && (qc::VR_SF_MapFlags (e) & (int)b) != 0;
}

// vr_spawnflags.qc:103
float VR_OtherFlags ()
{
	QCPP_FN (VR_OtherFlags);
	return qc::VR_Ruleset () != qk::VR_RULES_ID;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
