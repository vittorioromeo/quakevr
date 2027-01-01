// vr_run_allelites.cpp -- the game code of QuakeC's vr_run_allelites.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/vr_run.h"
#include "gview/vr_run_allelites.h"
#include "game_fields.h"
#include "game_ent.h"
#include "vr_attrs.h"

namespace
{
namespace bi = game::bi;
} // namespace

namespace qc
{

// vr_run_allelites.qc:13
float VR_RunAllElites_Forces (game::Ent e)
{
	QCPP_FN (VR_RunAllElites_Forces);
	if (!qvr::vr_run_allelites.value || G->deathmatch || !game::canBeElite (e))
	{
		return 0.0f;
	}
	// (the arena's preset waves hold the replacements, not their elites)
	return (G->vr_agr_hold <= 0.0f) || G->vr_ar_hold_roll;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
