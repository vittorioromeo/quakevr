// vr_dummy_test.cpp -- the game code of QuakeC's vr_dummy_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "decls/vr.h"
#include "decls/combat.h"
#include "decls/weapons.h"
#include "gview/vr_dummy_test.h"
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
constexpr int classname = 28;
} // namespace fld
namespace qb
{
constexpr int makevectors = 2;
constexpr int traceline = 15;
constexpr int bprint = 21;
constexpr int sprintf = 65;
constexpr int cvar_set = 49;
constexpr int find = 17;
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_Dummy_TestZone = 4685;
constexpr int VR_Dummy_TestFrame = 4687;
} // namespace fnum
using game::FnFrame;
} // namespace

namespace qc
{

// vr_dummy_test.qc:7
float VR_Dummy_TestZone (int d, float xUp)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Dummy_TestZone, 3);
	float t0, t1;
	glm::vec3 at, from, v0;
	// makevectors('0 1 0' * d.angles_y);
	QBUILTIN(qb::makevectors, glm::vec3(0.0f, 1.0f, 0.0f) * E(d)->angles.y);
	// vector at = d.origin + '0 0 1' * xUp;
	at = E(d)->origin + (glm::vec3(0.0f, 0.0f, 1.0f) * xUp);
	// if(PositionalHead(d) && xUp > d.maxs_z * 0.5)
	t0 = qc::PositionalHead(d);
	t1 = t0 != 0.0f;
	if (QI(t1))
	{
		t1 = xUp > (E(d)->maxs.z * 0.5f);
	}
	if (t0 && t1)
	{
		// at = d.origin + v_forward * xHeadForward + VR_HeadSide(v_forward) + '0 0 1' * xHeadUp; // (its head sphere's middle)
		v0 = E(d)->origin + (G->v_forward * G->xHeadForward);
		v0 = v0 + qc::VR_HeadSide(G->v_forward);
		at = v0 + (glm::vec3(0.0f, 0.0f, 1.0f) * G->xHeadUp);
	}
	// vector from = at + v_forward * 64;
	from = at + (G->v_forward * 64.0f);
	// traceline(from, at - v_forward * 64, FALSE, self); // (self: you, between)
	QBUILTIN(qb::traceline, from, at - (G->v_forward * 64.0f), G->cVR_OffHand, G->self);
	// if(trace_ent != d)
	if (G->trace_ent.ofs () != d)
	{
		// return -2; // (missed it)
		return -2.0f;
	}
	// return PositionalRegion(d, trace_endpos, at - from);
	return qc::PositionalRegion(d, G->trace_endpos, at - from);
}

// vr_dummy_test.qc:24
void VR_Dummy_Test (float xTest)
{
	QCPP_ENTERF(4686, 2);
	float hurt, ternary, down, t0, t1;
	int d, ternary_77503;
	glm::vec3 dir;
	// entity d = VR_Dummy_Nearest(self);
	d = qc::VR_Dummy_Nearest(G->self.ofs ());
	// if(d == world)
	if (d == G->world.ofs ())
	{
		// bprint("dummytest: no training dummy\n");
		QBUILTIN(qb::bprint, QSTR(61277, "dummytest: no training dummy\n"));
		// return;
		QCPP_LEAVE(); return;
	}
	// VR_Dummy_Health(d);
	qc::VR_Dummy_Health(d);
	// if(xTest == 1)
	if (xTest == 1.0f)
	{
		// bprint(sprintf("dummytest: %s (%s) model %s box %v .. %v\n", VR_Dummy_Name(d), d.classname, d.model, d.mins,
		I(OFS_RETURN) = qc::VR_Dummy_Name(d);
		// d.maxs));
		QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(61278, "dummytest: %s (%s) model %s box %v .. %v\n"), F(OFS_RETURN), E(d)->classname.bits (), E(d)->model.bits (), E(d)->mins, E(d)->maxs));
		// bprint(sprintf("dummytest: own health %g, health %g/%g\n", d.vr_dummy_own_health, d.vr_dummy_hp, d.vr_dummy_hpmax));
		QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(61279, "dummytest: own health %g, health %g/%g\n"), E(d)->vr_dummy_own_health, E(d)->vr_dummy_hp, E(d)->vr_dummy_hpmax));
		// VR_Dummy_TestZone(d, d.maxs_z), VR_Dummy_TestZone(d, d.maxs_z * 0.3), VR_Dummy_TestZone(d, d.mins_z * 0.5)));
		F(OFS_RETURN) = qc::VR_Dummy_TestZone(d, E(d)->maxs.z);
		I(OFS_PARM0) = d;
		F(OFS_PARM1) = E(d)->maxs.z * 0.300000012f;
		t0 = F(OFS_RETURN);
		QCPP_CALL(342589, 2, qct::VR_Dummy_TestZone);
		I(OFS_PARM0) = d;
		F(OFS_PARM1) = E(d)->mins.z * 0.5f;
		t1 = F(OFS_RETURN);
		QCPP_CALL(342595, 2, qct::VR_Dummy_TestZone);
		QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(61280, "dummytest: zones head %g body %g legs %g (1 head, 0 body, 2 ..."), t0, t1, F(OFS_RETURN)));
		// return;
		QCPP_LEAVE(); return;
	}
	// if(xTest == 2 || xTest == 3)
	if ((xTest == 2.0f) || (xTest == 3.0f))
	{
		// float hurt = xTest == 2 ? 10 : max(1, d.vr_dummy_hp);
		if (xTest == 2.0f)
		{
			ternary = 10.0f;
		}
		else
		{
			ternary = qbi::max_(1.0f, E(d)->vr_dummy_hp);
		}
		hurt = ternary;
		// T_Damage(d, self, self, hurt);
		qc::T_Damage(d, G->self.ofs (), G->self.ofs (), hurt);
		// VR_IsDummy(d) ? "standing" : sprintf("killed (%s, health %g)", d.classname, d.health)));
		t0 = qc::VR_IsDummy(d) != 0.0f;
		if (QI(t0))
		{
			ternary_77503 = QSTR(58499, "standing");
		}
		else
		{
			ternary_77503 = QBUILTINI(qb::sprintf, QSTR(61282, "killed (%s, health %g)"), E(d)->classname.bits (), E(d)->health);
		}
		QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(61281, "dummytest: hit for %g: health %g/%g, %s\n"), hurt, E(d)->vr_dummy_hp, E(d)->vr_dummy_hpmax, ternary_77503));
		// return;
		QCPP_LEAVE(); return;
	}
	// if(xTest == 5)
	if (xTest == 5.0f)
	{
		// vector dir = normalize(d.origin - self.origin);
		dir = qbi::normalize(E(d)->origin - E(G->self)->origin);
		// dir_z = 0;
		dir.z = 0.0f;
		// float down = VR_Knockdown_Try(d, dir, QVR_HITKIND_SHOVE, -1, 1);
		down = qc::VR_Knockdown_Try(d, dir, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, -1.0f, 1.0f);
		// VR_Shove_Start(d, dir, 400);
		qc::VR_Shove_Start(d, dir, 400.0f);
		// bprint(sprintf("dummytest: shoved (anchored %g): knocked down %g, sliding %g\n", cvar_hget(cvarh_vr_dummy_anchored),
		// down || d.vr_knockdown, d.vr_shove != world));
		t0 = qbi::cvar_hget(G->cvarh_vr_dummy_anchored);
		QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(61283, "dummytest: shoved (anchored %g): knocked down %g, sliding %g..."), t0, float(down || E(d)->vr_knockdown), float(E(d)->vr_shove != G->world)));
		// return;
		QCPP_LEAVE(); return;
	}
	// time - d.vr_dummy_hit_time));
	QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(61284, "dummytest: health %g/%g (%.1f s since its last hit)\n"), E(d)->vr_dummy_hp, E(d)->vr_dummy_hpmax, G->time - E(d)->vr_dummy_hit_time));
	// d.vr_knockdown, d.think == vr_dummy_think, d.frame, vlen(d.origin - d.vr_dummy_home), d.movetype));
	t0 = E(d)->think == G->vr_dummy_think;
	F(OFS_RETURN) = qbi::vlen(E(d)->origin - E(d)->vr_dummy_home);
	QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(61285, "dummytest: recovery down %g, dummy think %g, frame %g, home ..."), E(d)->vr_knockdown, t0, E(d)->frame, F(OFS_RETURN), E(d)->movetype));
	// };
	QCPP_LEAVE(); return;
}

// vr_dummy_test.qc:68
void VR_Dummy_TestFrame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Dummy_TestFrame, 2);
	float ask;
	int p, oself;
	// float ask = cvar_hget(cvarh_vr_dummy_test);
	ask = qbi::cvar_hget(G->cvarh_vr_dummy_test);
	// if(!ask)
	if (!QI(ask))
	{
		// return;
		return;
	}
	// cvar_set("vr_dummy_test", "0");
	QBUILTIN(qb::cvar_set, QSTR(51958, "vr_dummy_test"), QSTR(53525, "0"));
	// entity p = VR_Player();
	p = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53483, "player"));
	// if(p == world)
	if (p == G->world.ofs ())
	{
		// return;
		return;
	}
	// entity oself = self;
	oself = G->self.ofs ();
	// self = p;
	G->self = game::Ent (p);
	// VR_Dummy_Test(ask);
	qc::VR_Dummy_Test(ask);
	// self = oself;
	G->self = game::Ent (oself);
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_Dummy_TestZone ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Dummy_TestZone (I(OFS_PARM0), F(OFS_PARM1));
}
void VR_Dummy_Test ()
{
	float *const qg = qcvm->globals;
	qc::VR_Dummy_Test (F(OFS_PARM0));
	QCPP_DONEG();
}
void VR_Dummy_TestFrame ()
{
	float *const qg = qcvm->globals;
	qc::VR_Dummy_TestFrame ();
	QCPP_DONEG();
}
} // namespace qct

#endif // QVR_TESTS
