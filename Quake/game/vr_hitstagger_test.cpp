// vr_hitstagger_test.cpp -- the game code of QuakeC's vr_hitstagger_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "game_entry.h"
#include "game_consts.h"
#include "decls/vr.h"
#include "decls/vr_carry.h"
#include "decls/vr_wpnholster.h"
#include "gview/vr_hitstagger_test.h"
#include "game_fields.h"
#include "game_ent.h"

#ifdef QVR_TESTS

namespace
{
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_HitStagger_Test = 9373;
constexpr int forcegrabbable_touch = 3016;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm head_punch {63810}; // "head punch"
constexpr game::StrImm heavy_throw {63807}; // "heavy throw"
constexpr game::StrImm hit_stagger_chances_s_health_g {63802}; // "hit stagger chances: %s (health %g of %g)"
constexpr game::StrImm hit_stagger_state_s_knockdown_g {63804}; // "hit stagger state: %s knockdown %g stagger %g, cooldown %..."
constexpr game::StrImm hit_stagger_test_no_live_monster {63801}; // "hit stagger test: no live monster\n"
constexpr game::StrImm hit_stagger_test_no_prop_nl {63805}; // "hit stagger test: no prop\n"
constexpr game::StrImm hit_stagger_test_s_1f_kg {63806}; // "hit stagger test: %s (%.1f kg) thrown at %s at %.1f m/s\n"
constexpr game::StrImm hit_stagger_test_s_s_g {63811}; // "hit stagger test: %s %s: %g\n"
constexpr game::StrImm strong_blow {63808}; // "strong blow"
constexpr game::StrImm weak_tap {63809}; // "weak tap"
constexpr game::StrImm weak_tap_3f_strong_blow_3f {63803}; // ": weak tap %.3f, strong blow %.3f, head punch %.3f, heavy..."
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// vr_hitstagger_test.qc:11
void VR_HitStagger_Test (float xMode)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_HitStagger_Test);
	const Ent self = game::self ();
	float t0, t1;
	int best = G->world.ofs ();
	float bestDist = 100000.0f;
	int m = bi::nextent (G->world).ofs ();
	while (frame.turn () && m)
	{
		t0 = (float)((int)E (m)->flags & (int)qk::FL_MONSTER);
		if (t0 && (t0 != 0.0f) && (E (m)->health > 0.0f) && (qbi::vlen (E (m)->origin - self->origin) < bestDist))
		{
			best = m;
			bestDist = qbi::vlen (E (m)->origin - self->origin);
		}
		m = bi::nextent (Ent (m)).ofs ();
	}
	if (best == G->world.ofs ())
	{
		bi::dprint (qstr::hit_stagger_test_no_live_monster);
		return;
	}
	float m2u = qc::VRMetersToUnits ();
	float meleeRef = qbi::max_ (1.0f, qbi::cvar_hget (G->cvarh_vr_hit_stagger_melee_ref));
	float throwRef = qbi::max_ (1.0f, qbi::cvar_hget (G->cvarh_vr_hit_stagger_throw_ref));
	if (xMode == 40.0f)
	{
		bi::dprint (bi::sprintf (qstr::hit_stagger_chances_s_health_g,
		                         E (best)->classname.bits (),
		                         E (best)->health,
		                         E (best)->max_health));
		F (OFS_RETURN) = qc::VR_HitStagger_Chance (Ent (best), 5.0f / meleeRef, 5.0f);
		I (OFS_PARM0) = best;
		F (OFS_PARM1) = 36.0f / meleeRef;
		F (OFS_PARM2) = 36.0f;
		t0 = F (OFS_RETURN);
		QCPP_CALL (420881, 3, game::entry<qc::VR_HitStagger_Chance>);
		t1 = 20.0f / meleeRef;
		float t2 = F (OFS_RETURN);
		F (OFS_RETURN) = qc::VR_HitStagger_Chance (Ent (best),
		                                           t1 * qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_hit_stagger_head)),
		                                           20.0f);
		I (OFS_PARM0) = best;
		F (OFS_PARM1) = 120.0f / throwRef;
		F (OFS_PARM2) = 16.0f;
		t1 = F (OFS_RETURN);
		QCPP_CALL (420899, 3, game::entry<qc::VR_HitStagger_Chance>);
		I (OFS_PARM0) = best;
		F (OFS_PARM1) = 36.0f / throwRef;
		F (OFS_PARM2) = 24.0f;
		float t3 = F (OFS_RETURN);
		QCPP_CALL (420905, 3, game::entry<qc::VR_HitStagger_Chance>);
		bi::dprint (bi::sprintf (qstr::weak_tap_3f_strong_blow_3f, t0, t2, t1, t3, F (OFS_RETURN)));
		return;
	}
	if (xMode == 45.0f)
	{
		bi::dprint (bi::sprintf (qstr::hit_stagger_state_s_knockdown_g,
		                         E (best)->classname.bits (),
		                         E (best)->vr_knockdown,
		                         E (best)->vr_kd_stagger,
		                         qbi::max_ (0.0f, E (best)->vr_hst_next - G->time)));
		return;
	}
	if (xMode == 46.0f)
	{
		int prop = G->world.ofs ();
		float near_ = 1024.0f;
		int p = bi::nextent (G->world).ofs ();
		while (frame.turn () && (p != G->world.ofs ()))
		{
			t0 = E (p)->vr_rigid;
			t1 = (t0 != 0.0f) && (E (p)->carry_player == G->world);
			if (t0 && t1 && ((E (p)->touch == game::Fn (fnum::forcegrabbable_touch)) || E (p)->vr_impact.bits ()) &&
			    (qbi::vlen (E (p)->origin - self->origin) < near_))
			{
				near_ = qbi::vlen (E (p)->origin - self->origin);
				prop = p;
			}
			p = bi::nextent (Ent (p)).ofs ();
		}
		if (prop == G->world.ofs ())
		{
			bi::dprint (qstr::hit_stagger_test_no_prop_nl);
			return;
		}
		glm::vec3 to = E (best)->origin - self->origin;
		to.z = 0.0f;
		to = qbi::normalize (to);
		glm::vec3 mid = (E (best)->absmin + E (best)->absmax) * 0.5f;
		Ent (prop).set (&qfields::throwhit, qk::QVR_THROWHIT_HIT);
		Ent (prop).set (&qfields::owner, G->world);
		Ent (prop).set (&qfields::vr_fling_hit, 0.0f);
		Ent (prop).set (&qfields::fg_state, 0.0f);
		Ent (prop).set (&qfields::flags, E (prop)->flags - (float)((int)E (prop)->flags & (int)qk::FL_ONGROUND));
		Ent (prop).set (&qfields::carry_letgo, G->self);
		Ent (prop).set (&qfields::carry_letgo_time, G->time);
		bi::setorigin (Ent (prop), (mid - (to * (40.0f + E (best)->maxs.x))) - ((E (prop)->mins + E (prop)->maxs) * 0.5f));
		Ent (prop).set (&qfields::vr_spin, glm::vec3 (0.0f, 0.0f, 0.0f));
		Ent (prop).set (&qfields::avelocity, glm::vec3 (0.0f, 0.0f, 0.0f));
		glm::vec3 v0 = to * qbi::cvar_hget (G->cvarh_vr_test_throw_up_speed);
		qc::VR_Carry_Throw (self, Ent (prop), v0 * qc::VRMetersToUnits ());
		t0 = qc::VR_Thrown_Mass (Ent (prop));
		float t90 = qbi::cvar_hget (G->cvarh_vr_test_throw_up_speed);
		bi::dprint (
		    bi::sprintf (qstr::hit_stagger_test_s_1f_kg, E (prop)->classname.bits (), t0, E (best)->classname.bits (), t90));
		return;
	}
	float cooling = G->time < E (best)->vr_hst_next;
	glm::vec3 dir = E (best)->origin - self->origin;
	float r = 0.0f;
	int what = qstr::empty.id ();
	G->vr_hst_test = 1.0f;
	switch (qcpp_case (xMode))
	{
		case 41:
			what = qstr::heavy_throw.id ();
			r = qc::VR_HitStagger_Throw (Ent (best), G->self, dir, 12.0f, 10.0f * m2u, 16.0f);
			break;
		case 42:
			what = qstr::strong_blow.id ();
			r = qc::VR_HitStagger_Melee (Ent (best), G->self, dir, 36.0f, 0.0f);
			break;
		case 43:
			what = qstr::weak_tap.id ();
			r = qc::VR_HitStagger_Melee (Ent (best), G->self, dir, 5.0f, 0.0f);
			break;
		case 44:
			what = qstr::head_punch.id ();
			r = qc::VR_HitStagger_Melee (Ent (best), G->self, dir, 20.0f, 1.0f);
			break;
	}
	G->vr_hst_test = 0.0f;
	bi::dprint (bi::sprintf (qstr::hit_stagger_test_s_s_g, E (best)->classname.bits (), what, cooling && (!r) ? -1.0f : r));
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).

#endif // QVR_TESTS
