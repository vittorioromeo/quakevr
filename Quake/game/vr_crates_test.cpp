// vr_crates_test.cpp -- the game code of QuakeC's vr_crates_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "decls/vr.h"
#include "game_fields.h"
#include "game_ent.h"

#ifdef QVR_TESTS

namespace
{
namespace fld
{
constexpr int angles_z = 21;
} // namespace fld
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_Crate_TestSpawn = 1607;
constexpr int VR_Crate_ClimbTestSpawn = 1608;
} // namespace fnum
using game::Ent;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// vr_crates_test.qc:8
Ent VR_Crate_TestSpawn (glm::vec3 at, float kind, float yaw, float stacked)
{
	QCPP_FN (VR_Crate_TestSpawn);
	int e = bi::spawn ().ofs ();
	bi::setmodel (Ent (e), Str (kind == 2.0f ? QS ("progs/vr_crate2.mdl").id () : QS ("progs/vr_crate1.mdl").id ()));
	Ent (e).set (&qfields::angles, glm::vec3 (0.0f, 1.0f, 0.0f) * yaw);
	bi::setorigin (Ent (e), at);
	bi::crateplace (Ent (e));
	qc::VR_Crate_Setup (Ent (e), kind);
	bi::dprint (bi::sprintf (QS ("test spawn: crate at %v, box %v .. %v, health %.0f\n"),
	                         E (e)->origin,
	                         E (e)->mins,
	                         E (e)->maxs,
	                         E (e)->health));
	if (stacked != 0.0f)
	{
		int top = bi::spawn ().ofs ();
		bi::setmodel (Ent (top), QS ("progs/vr_crate1.mdl"));
		glm::vec3 v0 = glm::vec3 (0.0f, 1.0f, 0.0f) * (yaw + 20.0f);
		Ent (top).set (&qfields::angles, v0);
		bi::setorigin (Ent (top), at + glm::vec3 (3.0f, 0.0f, 0.0f));
		bi::crateplace (Ent (top));
		float t2 = E (e)->origin.z + E (e)->maxs.z;
		v0.x = E (top)->origin.x;
		v0.y = E (top)->origin.y;
		v0.z = (t2 - E (top)->mins.z) + 0.0500000007f;
		bi::setorigin (Ent (top), v0);
		qc::VR_Crate_Setup (Ent (top), 1.0f);
		bi::dprint (bi::sprintf (QS ("test spawn: a crate on it at %v\n"), E (top)->origin));
	}
	return Ent (e);
}

// vr_crates_test.qc:36
Ent VR_Crate_ClimbTestSpawn (glm::vec3 at, float yaw, float what)
{
	QCPP_FN (VR_Crate_ClimbTestSpawn);
	glm::vec3 v0;
	int e = bi::spawn ().ofs ();
	bi::setmodel (Ent (e), Str (what == 5.0f ? QS ("progs/vr_crate1.mdl").id () : QS ("progs/vr_crate2.mdl").id ()));
	Ent (e).set (&qfields::angles, glm::vec3 (0.0f, 1.0f, 0.0f) * yaw);
	bi::setorigin (Ent (e), at);
	bi::crateplace (Ent (e));
	if (what == 3.0f)
	{
		QSETF (e, fld::angles_z, 142846, 90.0f);
		// (lying: 20 under its middle, not 24; it drops the half unit)
		bi::setorigin (Ent (e), E (e)->origin - glm::vec3 (0.0f, 0.0f, 3.5f));
	}
	qc::VR_Crate_Setup (Ent (e), what == 5.0f ? 1.0f : 2.0f);
	bi::dprint (bi::sprintf (QS ("test spawn: climb crate at %v, angles %v, box %v .. %v\n"),
	                         E (e)->origin,
	                         E (e)->angles,
	                         E (e)->mins,
	                         E (e)->maxs));
	if ((what == 2.0f) || (what == 4.0f))
	{
		int top = bi::spawn ().ofs ();
		bi::setmodel (Ent (top), Str (what == 2.0f ? QS ("progs/vr_crate2.mdl").id () : QS ("progs/vr_crate1.mdl").id ()));
		Ent (top).set (&qfields::angles, E (e)->angles);
		bi::setorigin (Ent (top), at);
		bi::crateplace (Ent (top));
		float t2 = E (e)->origin.z + E (e)->maxs.z;
		v0.x = E (e)->origin.x;
		v0.y = E (e)->origin.y;
		v0.z = (t2 - E (top)->mins.z) + 0.0500000007f;
		bi::setorigin (Ent (top), v0);
		qc::VR_Crate_Setup (Ent (top), what == 2.0f ? 2.0f : 1.0f);
		bi::dprint (
		    bi::sprintf (QS ("test spawn: a crate on it at %v, box %v .. %v\n"), E (top)->origin, E (top)->mins, E (top)->maxs));
	}
	return Ent (e);
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).

#endif // QVR_TESTS
