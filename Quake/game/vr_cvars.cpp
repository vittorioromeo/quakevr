// vr_cvars.cpp -- the game code of QuakeC's vr_cvars.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/vr.h"
#include "gview/vr_cvars.h"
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
constexpr int cvar_hmake = 240;
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_CVar_Make = 335;
constexpr int VR_CVars_InitAllHandles = 337;
constexpr int VR_CVars_Frame = 338;
} // namespace fnum
using game::FnFrame;
} // namespace

namespace qc
{

// vr_cvars.qc:13
float VR_CVar_Make (int name)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_CVar_Make, 2);
	float h;
	// float h = cvar_hmake(name);
	h = QBUILTINF(qb::cvar_hmake, name);
	// if(h < 0)
	if (h < 0.0f)
	{
		// vr_cvar_handles_bad = vr_cvar_handles_bad + 1;
		G->vr_cvar_handles_bad = G->vr_cvar_handles_bad + 1.0f;
	}
	// return h;
	return h;
}


// vr_cvars.qc:25
void VR_CVars_InitAllHandles ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_CVars_InitAllHandles, 1);
	// cvar_hclear();
	QCPP_BUILTIN(82518, 0, 242); // cvar_hclear
	// vr_cvar_handles_bad = 0;
	G->vr_cvar_handles_bad = 0.0f;
	// VR_CVars_InitGenerated(); // (vr_cvars_gen.qc)
	QCPP_CALL(82520, 0, qct::VR_CVars_InitGenerated);
	// };
}

// vr_cvars.qc:41
void VR_CVars_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_CVars_Frame, 2);
	float ternary, t0;
	// vr_weapondrop_particles_on = cvar_hget(cvarh_vr_weapondrop_particles);
	G->vr_weapondrop_particles_on = qbi::cvar_hget(G->cvarh_vr_weapondrop_particles);
	// vr_grab_gibs_level = cvar_hget(cvarh_vr_grab_gibs);
	G->vr_grab_gibs_level = qbi::cvar_hget(G->cvarh_vr_grab_gibs);
	// vr_forcegrabbable_return = deathmatch ? cvar_hget(cvarh_vr_forcegrabbable_return_time_deathmatch)
	if (G->deathmatch != 0.0f)
	{
		t0 = qbi::cvar_hget(G->cvarh_vr_forcegrabbable_return_time_deathmatch);
		ternary = t0;
		// : cvar_hget(cvarh_vr_forcegrabbable_return_time_singleplayer);
	}
	else
	{
		ternary = qbi::cvar_hget(G->cvarh_vr_forcegrabbable_return_time_singleplayer);
	}
	G->vr_forcegrabbable_return = ternary;
	// }
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_CVar_Make ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_CVar_Make (I(OFS_PARM0));
}
void VR_CVars_InitAllHandles ()
{
	float *const qg = qcvm->globals;
	qc::VR_CVars_InitAllHandles ();
	QCPP_DONEG();
}
void VR_CVars_Frame ()
{
	float *const qg = qcvm->globals;
	qc::VR_CVars_Frame ();
	QCPP_DONEG();
}
} // namespace qct
