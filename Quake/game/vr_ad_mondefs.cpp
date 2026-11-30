// vr_ad_mondefs.cpp -- the game code of QuakeC's vr_ad_mondefs.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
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

// vr_ad_mondefs.qc:24
float VR_AD_Code (int e)
{
	QCPP_ENTERF(602, 3);
	float t0, t1;
	// return e.vr_ad_mon && !(e.vr_ad_mon & VR_ADM_OURS);
	t0 = E(e)->vr_ad_mon;
	t1 = t0 != 0.0f;
	if (QI(t1))
	{
		t1 = !(float)((int)E(e)->vr_ad_mon & (int)G->FL_MONSTER_);
	}
	return QRET(t0 && t1);
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_AD_Code ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_AD_Code (I(OFS_PARM0));
}
} // namespace qct
