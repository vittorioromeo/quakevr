// vr_run_allelites.cpp -- the game code of QuakeC's vr_run_allelites.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/vr_run.h"
#include "gview/vr_run_allelites.h"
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
constexpr int VR_RunAllElites_Forces = 3492;
} // namespace fnum
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// vr_run_allelites.qc:13
float VR_RunAllElites_Forces (game::Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RunAllElites_Forces);
	float t1 = F (82832); // (read before written on a path: the VM's slot)
	float t0;
	// if(!cvar_hget(cvarh_vr_run_allelites) || !e.vr_ag || deathmatch)
	t0 = !qbi::cvar_hget (G->cvarh_vr_run_allelites);
	if (!QI (t0))
	{
		t1 = !E (e)->vr_ag;
	}
	if ((t0 || t1) || G->deathmatch)
	{
		// return FALSE;
		return 0.0f;
	}
	// return vr_agr_hold <= 0 || vr_ar_hold_roll; // (the arena's preset waves hold the replacements, not their elites)
	return (G->vr_agr_hold <= 0.0f) || G->vr_ar_hold_roll;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_RunAllElites_Forces ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_RunAllElites_Forces (game::Ent (I (OFS_PARM0)));
}
} // namespace qct
