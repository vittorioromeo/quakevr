// vr_hosterror_test.cpp -- the game code of QuakeC's vr_hosterror_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "game_funcs.h"
#include "game_globals.h"
#include "game_fields.h"

#ifdef QVR_TESTS

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int frags = 49;
} // namespace fld
namespace qb
{
constexpr int dprint = 22;
} // namespace qb
} // namespace

namespace qc
{

// vr_hosterror_test.qc:6
void VR_HostErrorTest_Raise ()
{
	QCPP_ENTERF(3961, 3);
	int e;
	// entity e = world;
	e = G->world;
	// dprint("vr_hosterror_test: QuakeC writes a field of the world: a QuakeC error\n");
	QBUILTIN(qb::dprint, QSTR(58633, "vr_hosterror_test: QuakeC writes a field of the world: a Qua..."));
	// e.frags = e.frags + 1;
	QSETF(e, fld::frags, 269108, E(e)->frags + 1.0f);
	// };
	QCPP_LEAVE(); return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_HostErrorTest_Raise ()
{
	float *const qg = qcvm->globals;
	qc::VR_HostErrorTest_Raise ();
	QCPP_DONEG();
}
} // namespace qct

#endif // QVR_TESTS
