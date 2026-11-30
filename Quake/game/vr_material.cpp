// vr_material.cpp -- the game code of QuakeC's vr_material.qc, as C++ (converted at the source switch, 2026-11-29:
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

// vr_material.qc:13
float VR_Mat_Row (float m)
{
	QCPP_ENTERF(1558, 2);
	// if(m == VR_MAT_STONE) return VR_MATROW_STONE;
	if (m == 1.0f)
	{
		return QRET(8.0f);
	}
	// if(m == VR_MAT_DIRT) return VR_MATROW_DIRT;
	if (m == 2.0f)
	{
		return QRET(8.0f);
	}
	// if(m == VR_MAT_METAL) return VR_MATROW_METAL;
	if (m == 3.0f)
	{
		return QRET(42.0f);
	}
	// if(m == VR_MAT_WOOD) return VR_MATROW_WOOD;
	if (m == 4.0f)
	{
		return QRET(17.0f);
	}
	// if(m == VR_MAT_FLESH) return VR_MATROW_FLESH;
	if (m == 5.0f)
	{
		return QRET(5.0f);
	}
	// if(m == VR_MAT_ARMOUR) return VR_MATROW_ARMOUR;
	if (m == 6.0f)
	{
		return QRET(15.0f);
	}
	// if(m == VR_MAT_TORCH) return VR_MATROW_TORCH;
	if (m == 7.0f)
	{
		return QRET(0.0f);
	}
	// if(m == VR_MAT_GRENADE) return VR_MATROW_GRENADE;
	if (m == 8.0f)
	{
		return QRET(0.0f);
	}
	// return VR_MATROW_NONE;
	return QRET(0.0f);
}

// vr_material.qc:26
float VR_Mat_Is (float m, float xBit)
{
	QCPP_ENTERF(1559, 2);
	float t0;
	// float(float m, float xBit) VR_Mat_Is = { return (VR_Mat_Row(m) & xBit) != 0; };
	t0 = (float)((int)qc::VR_Mat_Row(m) & (int)xBit);
	return QRET(t0 != 0.0f);
}

// vr_material.qc:29
float VR_Mat_Has (int e, float xBit)
{
	QCPP_ENTERF(1560, 2);
	// float(entity e, float xBit) VR_Mat_Has = { return VR_Mat_Is(VR_MaterialOf(e), xBit); };
	return QRET(qc::VR_Mat_Is(qc::VR_MaterialOf(e), xBit));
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
