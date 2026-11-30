// vr_scaleutil.cpp -- the game code of QuakeC's vr_scaleutil.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/vr.h"
#include "game_globals.h"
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
constexpr int VR_ScaleUtil_SetScale = 920;
constexpr int VR_ScaleUtil_GetUniformScaleVector = 921;
} // namespace fnum
using game::FnFrame;
using game::Ent;
} // namespace

namespace qc
{

// vr_scaleutil.qc:9
void VR_ScaleUtil_SetScale (int xEnt, glm::vec3 xScale)
{
	const FnFrame frame (fnum::VR_ScaleUtil_SetScale, 4);
	// xEnt.model_scale = xScale - '1 1 1';
	Ent (xEnt).set (&qfields::model_scale, xScale - glm::vec3(1.0f, 1.0f, 1.0f));
	// }
}

// vr_scaleutil.qc:14
glm::vec3 VR_ScaleUtil_GetUniformScaleVector (float xFactor)
{
	const FnFrame frame (fnum::VR_ScaleUtil_GetUniformScaleVector, 4);
	glm::vec3 factorVector;
	// factorVector.x = xFactor;
	factorVector.x = xFactor;
	// factorVector.y = xFactor;
	factorVector.y = xFactor;
	// factorVector.z = xFactor;
	factorVector.z = xFactor;
	// return factorVector;
	return factorVector;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_ScaleUtil_SetScale ()
{
	float *const qg = qcvm->globals;
	qc::VR_ScaleUtil_SetScale (I(OFS_PARM0), QV(OFS_PARM1));
	QCPP_DONEG();
}
void VR_ScaleUtil_GetUniformScaleVector ()
{
	float *const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_ScaleUtil_GetUniformScaleVector (F(OFS_PARM0));
	QSETV(OFS_RETURN, r);
}
} // namespace qct
