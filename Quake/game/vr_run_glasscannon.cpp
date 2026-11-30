// vr_run_glasscannon.cpp -- the game code of QuakeC's vr_run_glasscannon.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/vr_run.h"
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

// vr_run_glasscannon.qc:12
float VR_RunGlassCannon_Damage (int targ, float damage)
{
	QCPP_ENTERF(2961, 2);
	float t0;
	// if(!cvar_hget(cvarh_vr_run_glasscannon)) return damage;
	t0 = qbi::cvar_hget(G->cvarh_vr_run_glasscannon);
	if (!QI(t0))
	{
		return QRET(damage);
	}
	// if(!(targ.flags & (FL_CLIENT | FL_MONSTER))) return damage;
	if (!QI((float)((int)E(targ)->flags & (int)40.0f)))
	{
		return QRET(damage);
	}
	// return damage * 2;
	return QRET(damage * 2.0f);
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_RunGlassCannon_Damage ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_RunGlassCannon_Damage (I(OFS_PARM0), F(OFS_PARM1));
}
} // namespace qct
