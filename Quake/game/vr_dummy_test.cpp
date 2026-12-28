// vr_dummy_test.cpp -- the game code of QuakeC's vr_dummy_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "game_entry.h"
#include "game_consts.h"
#include "decls/vr.h"
#include "decls/combat.h"
#include "decls/weapons.h"
#include "gview/vr_dummy_test.h"
#include "game_fields.h"
#include "game_ent.h"

#ifdef QVR_TESTS

namespace
{
namespace fld
{
constexpr int classname = 28;
} // namespace fld
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_Dummy_TestZone = 4685;
constexpr int VR_Dummy_TestFrame = 4687;
constexpr int vr_dummy_think = 4668;
} // namespace fnum
namespace bi = game::bi;
} // namespace

namespace qc
{

// vr_dummy_test.qc:7
float VR_Dummy_TestZone (game::Ent self, game::Ent d, float xUp)
{
	QCPP_FN (VR_Dummy_TestZone);
	bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (d)->angles.y);
	glm::vec3 at = E (d)->origin + (glm::vec3 (0.0f, 0.0f, 1.0f) * xUp);
	if (qc::PositionalHead (d) && (xUp > (E (d)->maxs.z * 0.5f)))
	{
		// (its head sphere's middle)
		glm::vec3 v0 = E (d)->origin + (G->v_forward * G->xHeadForward);
		v0 = v0 + qc::VR_HeadSide (G->v_forward);
		at = v0 + (glm::vec3 (0.0f, 0.0f, 1.0f) * G->xHeadUp);
	}
	glm::vec3 from = at + (G->v_forward * 64.0f);
	// (self: you, between)
	bi::traceline (from, at - (G->v_forward * 64.0f), 0.0f, self);
	if (G->trace_ent != d)
	{
		// (missed it)
		return -2.0f;
	}
	return qc::PositionalRegion (d, G->trace_endpos, at - from);
}

// vr_dummy_test.qc:24
void VR_Dummy_Test (float xTest)
{
	QCPP_ENTERF (4686);
	float t0;
	int d = qc::VR_Dummy_Nearest (G->self).ofs ();
	if (d == G->world.ofs ())
	{
		bi::bprint (QS ("dummytest: no training dummy\n"));
		QCPP_LEAVE ();
		return;
	}
	qc::VR_Dummy_Health (game::Ent (d));
	if (xTest == 1.0f)
	{
		int t90 = qc::VR_Dummy_Name (game::Ent (d)).id ();
		bi::bprint (bi::sprintf (QS ("dummytest: %s (%s) model %s box %v .. %v\n"),
		                         QF (t90),
		                         E (d)->classname.bits (),
		                         E (d)->model.bits (),
		                         E (d)->mins,
		                         E (d)->maxs));
		bi::bprint (bi::sprintf (QS ("dummytest: own health %g, health %g/%g\n"),
		                         E (d)->vr_dummy_own_health,
		                         E (d)->vr_dummy_hp,
		                         E (d)->vr_dummy_hpmax));
		F (OFS_RETURN) = qc::VR_Dummy_TestZone (game::self (), game::Ent (d), E (d)->maxs.z);
		I (OFS_PARM0) = d;
		F (OFS_PARM1) = E (d)->maxs.z * 0.300000012f;
		t0 = F (OFS_RETURN);
		QCPP_CALL (342589, 2, game::entrySelf<qc::VR_Dummy_TestZone>);
		I (OFS_PARM0) = d;
		F (OFS_PARM1) = E (d)->mins.z * 0.5f;
		float t1 = F (OFS_RETURN);
		QCPP_CALL (342595, 2, game::entrySelf<qc::VR_Dummy_TestZone>);
		bi::bprint (
		    bi::sprintf (QS ("dummytest: zones head %g body %g legs %g (1 head, 0 body, 2 limbs, 3 legs, -1 none, -2 missed)\n"),
		                 t0,
		                 t1,
		                 F (OFS_RETURN)));
		QCPP_LEAVE ();
		return;
	}
	if ((xTest == 2.0f) || (xTest == 3.0f))
	{
		float hurt = xTest == 2.0f ? 10.0f : qbi::max_ (1.0f, E (d)->vr_dummy_hp);
		qc::T_Damage (game::Ent (d), G->self, G->self, hurt);
		int ternary_77503 = qc::VR_IsDummy (game::Ent (d)) != 0.0f
		                        ? QS ("standing").id ()
		                        : bi::sprintf (QS ("killed (%s, health %g)"), E (d)->classname.bits (), E (d)->health).id ();
		bi::bprint (bi::sprintf (QS ("dummytest: hit for %g: health %g/%g, %s\n"),
		                         hurt,
		                         E (d)->vr_dummy_hp,
		                         E (d)->vr_dummy_hpmax,
		                         ternary_77503));
		QCPP_LEAVE ();
		return;
	}
	if (xTest == 5.0f)
	{
		glm::vec3 dir = qbi::normalize (E (d)->origin - E (G->self)->origin);
		dir.z = 0.0f;
		float down = qc::VR_Knockdown_Try (game::Ent (d), dir, qk::QVR_HITKIND_SHOVE, -1.0f, 1.0f);
		qc::VR_Shove_Start (game::Ent (d), dir, 400.0f);
		t0 = qbi::cvar_hget (G->cvarh_vr_dummy_anchored);
		bi::bprint (bi::sprintf (QS ("dummytest: shoved (anchored %g): knocked down %g, sliding %g\n"),
		                         t0,
		                         float (down || E (d)->vr_knockdown),
		                         float (E (d)->vr_shove != G->world)));
		QCPP_LEAVE ();
		return;
	}
	bi::bprint (bi::sprintf (QS ("dummytest: health %g/%g (%.1f s since its last hit)\n"),
	                         E (d)->vr_dummy_hp,
	                         E (d)->vr_dummy_hpmax,
	                         G->time - E (d)->vr_dummy_hit_time));
	t0 = E (d)->think == game::Fn (fnum::vr_dummy_think);
	bi::bprint (bi::sprintf (QS ("dummytest: recovery down %g, dummy think %g, frame %g, home gap %.2f, movement %g\n"),
	                         E (d)->vr_knockdown,
	                         t0,
	                         E (d)->frame,
	                         qbi::vlen (E (d)->origin - E (d)->vr_dummy_home),
	                         E (d)->movetype));
	QCPP_LEAVE ();
	return;
}

// vr_dummy_test.qc:68
void VR_Dummy_TestFrame ()
{
	QCPP_FN (VR_Dummy_TestFrame);
	float ask = qbi::cvar_hget (G->cvarh_vr_dummy_test);
	if (!QI (ask))
	{
		return;
	}
	bi::cvar_set (QS ("vr_dummy_test"), QS ("0"));
	int p = bi::find (G->world, fld::classname, QS ("player")).ofs ();
	if (p == G->world.ofs ())
	{
		return;
	}
	int oself = G->self.ofs ();
	G->self = game::Ent (p);
	qc::VR_Dummy_Test (ask);
	G->self = game::Ent (oself);
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).

#endif // QVR_TESTS
