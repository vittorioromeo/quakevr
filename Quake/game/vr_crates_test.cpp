// vr_crates_test.cpp -- the game code of QuakeC's vr_crates_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "decls/vr.h"
#include "game_globals.h"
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
constexpr int angles_z = 21;
} // namespace fld
namespace qb
{
constexpr int spawn = 13;
constexpr int setmodel = 4;
constexpr int setorigin = 3;
constexpr int crateplace = 141;
constexpr int sprintf = 65;
constexpr int dprint = 22;
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_Crate_TestSpawn = 1607;
constexpr int VR_Crate_ClimbTestSpawn = 1608;
} // namespace fnum
using game::FnFrame;
using game::Ent;
} // namespace

namespace qc
{

// vr_crates_test.qc:8
int VR_Crate_TestSpawn (glm::vec3 at, float kind, float yaw, float stacked)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Crate_TestSpawn, 1);
	float t2;
	int e, ternary, top;
	glm::vec3 v0;
	// entity e = spawn();
	e = QBUILTINI(qb::spawn);
	// setmodel(e, kind == 2 ? "progs/vr_crate2.mdl" : "progs/vr_crate1.mdl");
	if (kind == 2.0f)
	{
		ternary = QSTR(55091, "progs/vr_crate2.mdl");
	}
	else
	{
		ternary = QSTR(55090, "progs/vr_crate1.mdl");
	}
	QBUILTIN(qb::setmodel, e, ternary);
	// e.angles = '0 1 0' * yaw;
	Ent (e).set (&qfields::angles, glm::vec3(0.0f, 1.0f, 0.0f) * yaw);
	// setorigin(e, at);
	QBUILTIN(qb::setorigin, e, at);
	// crateplace(e);
	QBUILTIN(qb::crateplace, e);
	// VR_Crate_Setup(e, kind);
	qc::VR_Crate_Setup(e, kind);
	// dprint(sprintf("test spawn: crate at %v, box %v .. %v, health %.0f\n", e.origin, e.mins, e.maxs, e.health));
	QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(55175, "test spawn: crate at %v, box %v .. %v, health %.0f\n"), E(e)->origin, E(e)->mins, E(e)->maxs, E(e)->health));
	// if(stacked)
	if (stacked != 0.0f)
	{
		// entity top = spawn();
		top = QBUILTINI(qb::spawn);
		// setmodel(top, "progs/vr_crate1.mdl");
		QBUILTIN(qb::setmodel, top, QSTR(55090, "progs/vr_crate1.mdl"));
		// top.angles = '0 1 0' * (yaw + 20);
		v0 = glm::vec3(0.0f, 1.0f, 0.0f) * (yaw + 20.0f);
		Ent (top).set (&qfields::angles, v0);
		// setorigin(top, at + '3 0 0');
		QBUILTIN(qb::setorigin, top, at + glm::vec3(3.0f, 0.0f, 0.0f));
		// crateplace(top);
		QBUILTIN(qb::crateplace, top);
		// setorigin(top, [top.origin_x, top.origin_y, e.origin_z + e.maxs_z - top.mins_z + 0.05]);
		t2 = E(e)->origin.z + E(e)->maxs.z;
		v0.x = E(top)->origin.x;
		v0.y = E(top)->origin.y;
		v0.z = (t2 - E(top)->mins.z) + 0.0500000007f;
		QBUILTIN(qb::setorigin, top, v0);
		// VR_Crate_Setup(top, 1);
		qc::VR_Crate_Setup(top, 1.0f);
		// dprint(sprintf("test spawn: a crate on it at %v\n", top.origin));
		QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(55179, "test spawn: a crate on it at %v\n"), E(top)->origin));
	}
	// return e;
	return e;
}

// vr_crates_test.qc:36
int VR_Crate_ClimbTestSpawn (glm::vec3 at, float yaw, float what)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Crate_ClimbTestSpawn, 1);
	float ternary_77506, ternary_77509, t2;
	int e, ternary, top, ternary_77508;
	glm::vec3 v0;
	// entity e = spawn();
	e = QBUILTINI(qb::spawn);
	// setmodel(e, what == 5 ? "progs/vr_crate1.mdl" : "progs/vr_crate2.mdl");
	if (what == 5.0f)
	{
		ternary = QSTR(55090, "progs/vr_crate1.mdl");
	}
	else
	{
		ternary = QSTR(55091, "progs/vr_crate2.mdl");
	}
	QBUILTIN(qb::setmodel, e, ternary);
	// e.angles = '0 1 0' * yaw;
	Ent (e).set (&qfields::angles, glm::vec3(0.0f, 1.0f, 0.0f) * yaw);
	// setorigin(e, at);
	QBUILTIN(qb::setorigin, e, at);
	// crateplace(e);
	QBUILTIN(qb::crateplace, e);
	// if(what == 3)
	if (what == 3.0f)
	{
		// e.angles_z = 90;
		QSETF(e, fld::angles_z, 142846, 90.0f);
		// setorigin(e, e.origin - '0 0 3.5'); // (lying: 20 under its middle, not 24; it drops the half unit)
		QBUILTIN(qb::setorigin, e, E(e)->origin - glm::vec3(0.0f, 0.0f, 3.5f));
	}
	// VR_Crate_Setup(e, what == 5 ? 1 : 2);
	if (what == 5.0f)
	{
		ternary_77506 = 1.0f;
	}
	else
	{
		ternary_77506 = 2.0f;
	}
	qc::VR_Crate_Setup(e, ternary_77506);
	// dprint(sprintf("test spawn: climb crate at %v, angles %v, box %v .. %v\n", e.origin, e.angles, e.mins, e.maxs));
	QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(55183, "test spawn: climb crate at %v, angles %v, box %v .. %v\n"), E(e)->origin, E(e)->angles, E(e)->mins, E(e)->maxs));
	// if(what == 2 || what == 4)
	if ((what == 2.0f) || (what == 4.0f))
	{
		// entity top = spawn();
		top = QBUILTINI(qb::spawn);
		// setmodel(top, what == 2 ? "progs/vr_crate2.mdl" : "progs/vr_crate1.mdl");
		if (what == 2.0f)
		{
			ternary_77508 = QSTR(55091, "progs/vr_crate2.mdl");
		}
		else
		{
			ternary_77508 = QSTR(55090, "progs/vr_crate1.mdl");
		}
		QBUILTIN(qb::setmodel, top, ternary_77508);
		// top.angles = e.angles;
		Ent (top).set (&qfields::angles, E(e)->angles);
		// setorigin(top, at);
		QBUILTIN(qb::setorigin, top, at);
		// crateplace(top);
		QBUILTIN(qb::crateplace, top);
		// setorigin(top, [e.origin_x, e.origin_y, e.origin_z + e.maxs_z - top.mins_z + 0.05]);
		t2 = E(e)->origin.z + E(e)->maxs.z;
		v0.x = E(e)->origin.x;
		v0.y = E(e)->origin.y;
		v0.z = (t2 - E(top)->mins.z) + 0.0500000007f;
		QBUILTIN(qb::setorigin, top, v0);
		// VR_Crate_Setup(top, what == 2 ? 2 : 1);
		if (what == 2.0f)
		{
			ternary_77509 = 2.0f;
		}
		else
		{
			ternary_77509 = 1.0f;
		}
		qc::VR_Crate_Setup(top, ternary_77509);
		// dprint(sprintf("test spawn: a crate on it at %v, box %v .. %v\n", top.origin, top.mins, top.maxs));
		QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(55184, "test spawn: a crate on it at %v, box %v .. %v\n"), E(top)->origin, E(top)->mins, E(top)->maxs));
	}
	// return e;
	return e;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_Crate_TestSpawn ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::VR_Crate_TestSpawn (QV(OFS_PARM0), F(OFS_PARM1), F(OFS_PARM2), F(OFS_PARM3));
}
void VR_Crate_ClimbTestSpawn ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::VR_Crate_ClimbTestSpawn (QV(OFS_PARM0), F(OFS_PARM1), F(OFS_PARM2));
}
} // namespace qct

#endif // QVR_TESTS
