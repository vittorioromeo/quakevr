// vr_run_ironman.cpp -- the game code of QuakeC's vr_run_ironman.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/vr_run.h"
#include "gview/vr_run_ironman.h"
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
constexpr int VR_RunIronman_Respawn = 2986;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm ironman_s_from_its_start_nl {57199}; // "Ironman: %s from its start\n"
constexpr game::StrImm restart_fresh_nl {55730}; // "restart fresh\n"
} // namespace qstr
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// vr_run_ironman.qc:18
float VR_RunIronman_Respawn ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RunIronman_Respawn);
	bool t0;
	// if(!cvar_hget(cvarh_vr_run_ironman) || coop || deathmatch)
	t0 = !qbi::cvar_hget (G->cvarh_vr_run_ironman);
	if ((t0 || G->coop) || G->deathmatch)
	{
		// return FALSE;
		return 0.0f;
	}
	// if(!vr_restart_queued) // (once: PlayerDeathThink asks every frame the button is held)
	if (!QI (G->vr_restart_queued))
	{
		// vr_restart_queued = TRUE;
		G->vr_restart_queued = G->TRUE_;
		// dprint(sprintf("Ironman: %s from its start\n", mapname));
		bi::dprint (bi::sprintf (qstr::ironman_s_from_its_start_nl, G->mapname));
		// localcmd("restart fresh\n");
		bi::localcmd (qstr::restart_fresh_nl);
	}
	// return TRUE;
	return G->TRUE_;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_RunIronman_Respawn ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_RunIronman_Respawn ();
}
} // namespace qct
