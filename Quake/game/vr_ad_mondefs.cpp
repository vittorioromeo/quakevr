// vr_ad_mondefs.cpp -- the game code of QuakeC's vr_ad_mondefs.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/vr_ad.h"
#include "gview/vr_ad_mondefs.h"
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
constexpr int VR_AD_Code = 602;
} // namespace fnum
using game::FnFrame;
} // namespace

namespace qc
{

// vr_ad_mondefs.qc:24
float VR_AD_Code (game::Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AD_Code);
	float t0, t1;
	// return e.vr_ad_mon && !(e.vr_ad_mon & VR_ADM_OURS);
	t0 = E (e)->vr_ad_mon;
	t1 = t0 != 0.0f;
	if (QI (t1))
	{
		t1 = !(float)((int)E (e)->vr_ad_mon & (int)qk::VR_ADM_OURS);
	}
	return t0 && t1;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_AD_Code ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AD_Code (game::Ent (I (OFS_PARM0)));
}
} // namespace qct
