// vr_copper_defs.cpp -- the game code of QuakeC's vr_copper_defs.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/vr.h"
#include "gview/vr_copper_defs.h"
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
constexpr int CU_Rules = 601;
} // namespace fnum
using game::FnFrame;
} // namespace

namespace qc
{

// vr_copper_defs.qc:7
float CU_Rules ()
{
	QCPP_VM ();
	float retF = F(OFS_RETURN);
	const FnFrame frame (fnum::CU_Rules);
	// return VR_Ruleset() == VR_RULES_COPPER;
	retF = qc::VR_Ruleset();
	return retF == G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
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
