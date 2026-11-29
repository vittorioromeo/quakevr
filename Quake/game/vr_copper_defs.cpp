// vr_copper_defs.cpp -- the game code of QuakeC's vr_copper_defs.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_funcs.h"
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

// vr_copper_defs.qc:7
float CU_Rules ()
{
	QCPP_ENTERF(601, 1);
	// return VR_Ruleset() == VR_RULES_COPPER;
	F(OFS_RETURN) = qc::VR_Ruleset();
	return QRET(F(OFS_RETURN) == G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void CU_Rules ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::CU_Rules ();
}
} // namespace qct
