// vr_fields.cpp -- the game code of QuakeC's vr_fields.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_bi.h"
#include "decls/vr.h"
#include "game_fields.h"

namespace
{
namespace g
{
constexpr int holsterhover = 948;
constexpr int holsterprevhover = 954;
} // namespace g
namespace fld
{
} // namespace fld
namespace qb
{
} // namespace qb
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm bounds_check_failed_0_g_g {76598}; // "bounds check failed (0 <= %g < %g is false)\n"
} // namespace qstr
namespace bi = game::bi;
} // namespace

namespace qc
{

// vr_fields.qc:218
void ArrayGet_holsterhover (float __indexg)
{
	QCPP_ENTERF (24840);
	// .float holsterhover[6];
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 4.0f)
		{
			if (__indexg < 1.0f)
			{
				QCPP_RETURNG (g::holsterhover);
				return;
			}
			if (__indexg < 2.0f)
			{
				QCPP_RETURNG (g::holsterhover + 1);
				return;
			}
			if (__indexg < 3.0f)
			{
				QCPP_RETURNG (g::holsterhover + 2);
				return;
			}
		}
		if (__indexg < 4.0f)
		{
			QCPP_RETURNG (g::holsterhover + 3);
			return;
		}
		if (__indexg < 5.0f)
		{
			QCPP_RETURNG (g::holsterhover + 4);
			return;
		}
		if (__indexg < 6.0f)
		{
			QCPP_RETURNG (g::holsterhover + 5);
			return;
		}
	}
	bi::error (bi::sprintf (qstr::bounds_check_failed_0_g_g, __indexg, 6.0f));
	QCPP_RETURNG (g::holsterhover + 5);
	return;
}


// vr_fields.qc:219
void ArrayGet_holsterprevhover (float __indexg)
{
	QCPP_ENTERF (24866);
	// .float holsterprevhover[6];
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 4.0f)
		{
			if (__indexg < 1.0f)
			{
				QCPP_RETURNG (g::holsterprevhover);
				return;
			}
			if (__indexg < 2.0f)
			{
				QCPP_RETURNG (g::holsterprevhover + 1);
				return;
			}
			if (__indexg < 3.0f)
			{
				QCPP_RETURNG (g::holsterprevhover + 2);
				return;
			}
		}
		if (__indexg < 4.0f)
		{
			QCPP_RETURNG (g::holsterprevhover + 3);
			return;
		}
		if (__indexg < 5.0f)
		{
			QCPP_RETURNG (g::holsterprevhover + 4);
			return;
		}
		if (__indexg < 6.0f)
		{
			QCPP_RETURNG (g::holsterprevhover + 5);
			return;
		}
	}
	bi::error (bi::sprintf (qstr::bounds_check_failed_0_g_g, __indexg, 6.0f));
	QCPP_RETURNG (g::holsterprevhover + 5);
	return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ArrayGet_holsterhover ()
{
	float* const qg = qcvm->globals;
	qc::ArrayGet_holsterhover (F (OFS_PARM0));
}
void ArrayGet_holsterprevhover ()
{
	float* const qg = qcvm->globals;
	qc::ArrayGet_holsterprevhover (F (OFS_PARM0));
}
} // namespace qct
