// vr_defs.cpp -- the game code of QuakeC's vr_defs.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/vr.h"
#include "gview/vr_defs.h"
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
constexpr int VR_PelletHeavy = 1;
} // namespace fnum
using game::FnFrame;
} // namespace

namespace qc
{

// vr_defs.qc:150
float VR_PelletHeavy (game::Ent targ, float xDamage, float xMult, float xHealth)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PelletHeavy);
	float t1 = F (77504); // (read before written on a path: the VM's slot)
	float t0;
	t0 = xMult > 0.0f;
	if (QI (t0))
	{
		t1 = (float)((int)E (targ)->flags & (int)qk::FL_MONSTER);
	}
	if ((t0 && t1) && E (targ)->max_health >= xHealth)
	{
		return xDamage * xMult;
	}
	return xDamage;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_PelletHeavy ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_PelletHeavy (game::Ent (I (OFS_PARM0)), F (OFS_PARM1), F (OFS_PARM2), F (OFS_PARM3));
}
} // namespace qct
