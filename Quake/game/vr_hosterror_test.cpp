// vr_hosterror_test.cpp -- the game code of QuakeC's vr_hosterror_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "decls/vr.h"
#include "gview/vr_hosterror_test.h"
#include "game_fields.h"
#include "game_ent.h"

#ifdef QVR_TESTS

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
constexpr int VR_HostErrorTest_Raise = 3961;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm vr_hosterror_test_quakec_writes_a {58633}; // "vr_hosterror_test: QuakeC writes a field of the world: a ..."
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// vr_hosterror_test.qc:6
void VR_HostErrorTest_Raise ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_HostErrorTest_Raise);
	int e;
	// entity e = world;
	e = G->world.ofs ();
	// dprint("vr_hosterror_test: QuakeC writes a field of the world: a QuakeC error\n");
	bi::dprint (qstr::vr_hosterror_test_quakec_writes_a);
	// e.frags = e.frags + 1;
	Ent (e).set (&qfields::frags, E (e)->frags + 1.0f);
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_HostErrorTest_Raise ()
{
	float* const qg = qcvm->globals;
	qc::VR_HostErrorTest_Raise ();
	QCPP_DONEG ();
}
} // namespace qct

#endif // QVR_TESTS
