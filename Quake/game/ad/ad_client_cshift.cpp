// ad_client_cshift.cpp -- the game code of QuakeC's ad/ad_client_cshift.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/ad_client.h"
#include "decls/vr_ad.h"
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

// ad/ad_client_cshift.qc:18
void ad_ResetCShift (int ad_targ)
{
	QCPP_ENTERF(10332, 5);
	// VR_AD_Tint(ad_targ, '0 0 0', 0, 0);
	qc::VR_AD_Tint(ad_targ, glm::vec3(0.0f, 0.0f, 0.0f), 0.0f, 0.0f);
	// };
	QCPP_LEAVE(); return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ad_ResetCShift ()
{
	float *const qg = qcvm->globals;
	qc::ad_ResetCShift (I(OFS_PARM0));
	QCPP_DONEG();
}
} // namespace qct
