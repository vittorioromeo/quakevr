// vr_material.cpp -- the game code of QuakeC's vr_material.qc, as C++ (converted at the source switch, 2026-11-29:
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
constexpr int VR_Mat_Row = 1558;
constexpr int VR_Mat_Is = 1559;
constexpr int VR_Mat_Has = 1560;
} // namespace fnum
using game::FnFrame;
} // namespace

namespace qc
{

// vr_material.qc:13
float VR_Mat_Row (float m)
{
	const FnFrame frame (fnum::VR_Mat_Row, 2);
	// if(m == VR_MAT_STONE) return VR_MATROW_STONE;
	if (m == 1.0f)
	{
		return 8.0f;
	}
	// if(m == VR_MAT_DIRT) return VR_MATROW_DIRT;
	if (m == 2.0f)
	{
		return 8.0f;
	}
	// if(m == VR_MAT_METAL) return VR_MATROW_METAL;
	if (m == 3.0f)
	{
		return 42.0f;
	}
	// if(m == VR_MAT_WOOD) return VR_MATROW_WOOD;
	if (m == 4.0f)
	{
		return 17.0f;
	}
	// if(m == VR_MAT_FLESH) return VR_MATROW_FLESH;
	if (m == 5.0f)
	{
		return 5.0f;
	}
	// if(m == VR_MAT_ARMOUR) return VR_MATROW_ARMOUR;
	if (m == 6.0f)
	{
		return 15.0f;
	}
	// if(m == VR_MAT_TORCH) return VR_MATROW_TORCH;
	if (m == 7.0f)
	{
		return 0.0f;
	}
	// if(m == VR_MAT_GRENADE) return VR_MATROW_GRENADE;
	if (m == 8.0f)
	{
		return 0.0f;
	}
	// return VR_MATROW_NONE;
	return 0.0f;
}

// vr_material.qc:26
float VR_Mat_Is (float m, float xBit)
{
	const FnFrame frame (fnum::VR_Mat_Is, 2);
	float t0;
	// float(float m, float xBit) VR_Mat_Is = { return (VR_Mat_Row(m) & xBit) != 0; };
	t0 = (float)((int)qc::VR_Mat_Row(m) & (int)xBit);
	return t0 != 0.0f;
}

// vr_material.qc:29
float VR_Mat_Has (int e, float xBit)
{
	const FnFrame frame (fnum::VR_Mat_Has, 2);
	// float(entity e, float xBit) VR_Mat_Has = { return VR_Mat_Is(VR_MaterialOf(e), xBit); };
	return qc::VR_Mat_Is(qc::VR_MaterialOf(e), xBit);
}

} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_Mat_Row ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Mat_Row (F(OFS_PARM0));
}
void VR_Mat_Is ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Mat_Is (F(OFS_PARM0), F(OFS_PARM1));
}
void VR_Mat_Has ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Mat_Has (I(OFS_PARM0), F(OFS_PARM1));
}
} // namespace qct
