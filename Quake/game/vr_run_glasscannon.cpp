// vr_run_glasscannon.cpp -- the game code of QuakeC's vr_run_glasscannon.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/vr_run.h"
#include "gview/vr_run_glasscannon.h"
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
constexpr int VR_RunGlassCannon_Damage = 2961;
} // namespace fnum
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// vr_run_glasscannon.qc:12
float VR_RunGlassCannon_Damage (game::Ent targ, float damage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RunGlassCannon_Damage);
	float t0;
	// if(!cvar_hget(cvarh_vr_run_glasscannon)) return damage;
	t0 = qbi::cvar_hget (G->cvarh_vr_run_glasscannon);
	if (!QI (t0))
	{
		return damage;
	}
	// if(!(targ.flags & (FL_CLIENT | FL_MONSTER))) return damage;
	if (!QI ((float)((int)E (targ)->flags & (int)40.0f)))
	{
		return damage;
	}
	// return damage * 2;
	return damage * 2.0f;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_RunGlassCannon_Damage ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_RunGlassCannon_Damage (game::Ent (I (OFS_PARM0)), F (OFS_PARM1));
}
} // namespace qct
