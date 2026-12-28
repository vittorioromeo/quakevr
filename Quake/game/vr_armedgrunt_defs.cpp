// vr_armedgrunt_defs.cpp -- the game code of QuakeC's vr_armedgrunt_defs.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/vr_armedgrunt.h"
#include "gview/vr_armedgrunt_defs.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_AG_Still = 604;
constexpr int VR_AG_Freed = 605;
} // namespace fnum
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{


// vr_armedgrunt_defs.qc:270
float VR_AG_Still (game::Ent g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_Still);
	// float(entity g) VR_AG_Still = { return cvar_hget(cvarh_vr_agrunt_freeze) && g.health > 0 && !g.vr_agk_live; };
	return qbi::cvar_hget (G->cvarh_vr_agrunt_freeze) && (E (g_)->health > 0.0f) && !E (g_)->vr_agk_live;
}

// vr_armedgrunt_defs.qc:320
float VR_AG_Freed (game::Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_Freed);
	// return e != world && !e.modelindex && e.nextthink == -1 && e.solid == SOLID_NOT && e.takedamage == DAMAGE_NO;
	return (e != G->world) && !E (e)->modelindex && (E (e)->nextthink == -1.0f) && (E (e)->solid == qk::SOLID_NOT) &&
	       (E (e)->takedamage == qk::DAMAGE_NO);
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
