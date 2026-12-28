// vr_cvars.cpp -- the game code of QuakeC's vr_cvars.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/vr.h"
#include "gview/vr_cvars.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// vr_cvars.qc:41
void VR_CVars_Frame ()
{
	QCPP_FN (VR_CVars_Frame);
	G->vr_weapondrop_particles_on = qvr::vr_weapondrop_particles.value;
	G->vr_grab_gibs_level = qvr::vr_grab_gibs.value;
	G->vr_forcegrabbable_return = G->deathmatch != 0.0f ? qvr::vr_forcegrabbable_return_time_deathmatch.value
	                                                    : qvr::vr_forcegrabbable_return_time_singleplayer.value;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
