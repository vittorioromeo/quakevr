// vr_hitstagger_test.cpp -- the game code of QuakeC's vr_hitstagger_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "decls/vr.h"
#include "decls/vr_carry.h"
#include "decls/vr_wpnholster.h"
#include "gview/vr_hitstagger_test.h"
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
constexpr int VR_HitStagger_Test = 9373;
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
	float bestDist, m2u, meleeRef, throwRef, near_, cooling, r, ternary, t0, t1, t2, t3;
	int best, m, prop, p, what;
	glm::vec3 to, mid, dir, v0;
	// entity best = world;
	best = G->world.ofs ();
	// float bestDist = 100000;
	bestDist = 100000.0f;
	// for(entity m = nextent(world); m; m = nextent(m))
	m = bi::nextent (G->world).ofs ();
	for (;;)
	{
		frame.loop ();
		if (!m)
			break;
		// if((m.flags & FL_MONSTER) && m.health > 0 && vlen(m.origin - self.origin) < bestDist)
		t0 = (float)((int)E (m)->flags & (int)G->FL_MONSTER_);
		t1 = t0 != 0.0f;
		if (QI (t1))
		{
			t1 = E (m)->health > 0.0f;
		}
		t0 = t0 && t1;
		if (QI (t0))
		{
			t1 = qbi::vlen (E (m)->origin - self->origin) < bestDist;
		}
		if (t0 && t1)
		{
			// best = m;
			best = m;
			// bestDist = vlen(m.origin - self.origin);
			bestDist = qbi::vlen (E (m)->origin - self->origin);
		}
		// }
		m = bi::nextent (Ent (m)).ofs ();
	}
	// if(best == world)
	if (best == G->world.ofs ())
	{
		// dprint("hit stagger test: no live monster\n");
		bi::dprint (qstr::hit_stagger_test_no_live_monster);
		// return;
		return;
	}
	// float m2u = VRMetersToUnits();
	m2u = qc::VRMetersToUnits ();
	// float meleeRef = max(1, cvar_hget(cvarh_vr_hit_stagger_melee_ref));
	meleeRef = qbi::max_ (1.0f, qbi::cvar_hget (G->cvarh_vr_hit_stagger_melee_ref));
	// float throwRef = max(1, cvar_hget(cvarh_vr_hit_stagger_throw_ref));
	throwRef = qbi::max_ (1.0f, qbi::cvar_hget (G->cvarh_vr_hit_stagger_throw_ref));
	// if(xMode == 40)
	if (xMode == 40.0f)
	{
		// dprint(sprintf("hit stagger chances: %s (health %g of %g)", best.classname, best.health, best.max_health));
		bi::dprint (bi::sprintf (qstr::hit_stagger_chances_s_health_g,
		                         E (best)->classname.bits (),
		                         E (best)->health,
		                         E (best)->max_health));
		// VR_HitStagger_Chance(best, 5 / meleeRef, 5), VR_HitStagger_Chance(best, 36 / meleeRef, 36),
		F (OFS_RETURN) = qc::VR_HitStagger_Chance (Ent (best), 5.0f / meleeRef, 5.0f);
		I (OFS_PARM0) = best;
		F (OFS_PARM1) = 36.0f / meleeRef;
		F (OFS_PARM2) = 36.0f;
		t0 = F (OFS_RETURN);
		QCPP_CALL (420881, 3, qct::VR_HitStagger_Chance);
		// VR_HitStagger_Chance(best, 20 / meleeRef * max(0, cvar_hget(cvarh_vr_hit_stagger_head)), 20),
		t1 = 20.0f / meleeRef;
		t2 = F (OFS_RETURN);
		t1 = t1 * qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_hit_stagger_head));
		F (OFS_RETURN) = qc::VR_HitStagger_Chance (Ent (best), t1, 20.0f);
		// VR_HitStagger_Chance(best, 120 / throwRef, 16), VR_HitStagger_Chance(best, 36 / throwRef, 24)));
		I (OFS_PARM0) = best;
		F (OFS_PARM1) = 120.0f / throwRef;
		F (OFS_PARM2) = 16.0f;
		t1 = F (OFS_RETURN);
		QCPP_CALL (420899, 3, qct::VR_HitStagger_Chance);
		I (OFS_PARM0) = best;
		F (OFS_PARM1) = 36.0f / throwRef;
		F (OFS_PARM2) = 24.0f;
		t3 = F (OFS_RETURN);
		QCPP_CALL (420905, 3, qct::VR_HitStagger_Chance);
		bi::dprint (bi::sprintf (qstr::weak_tap_3f_strong_blow_3f, t0, t2, t1, t3, F (OFS_RETURN)));
		// return;
		return;
	}
	// if(xMode == 45)
	if (xMode == 45.0f)
	{
		// best.vr_kd_stagger, max(0, best.vr_hst_next - time)));
		bi::dprint (bi::sprintf (qstr::hit_stagger_state_s_knockdown_g,
		                         E (best)->classname.bits (),
		                         E (best)->vr_knockdown,
		                         E (best)->vr_kd_stagger,
		                         qbi::max_ (0.0f, E (best)->vr_hst_next - G->time)));
		// return;
		return;
	}
	// if(xMode == 46)
	if (xMode == 46.0f)
	{
		// entity prop = world;
		prop = G->world.ofs ();
		// float near = 1024;
		near_ = 1024.0f;
		// for(entity p = nextent(world); p != world; p = nextent(p))
		p = bi::nextent (G->world).ofs ();
		for (;;)
		{
			frame.loop ();
			if (!(p != G->world.ofs ()))
				break;
			// if(p.vr_rigid && p.carry_player == world && (p.touch == forcegrabbable_touch || p.vr_impact) &&
			t0 = E (p)->vr_rigid;
			t1 = t0 != 0.0f;
			if (QI (t1))
			{
				t1 = E (p)->carry_player == G->world;
			}
			t0 = t0 && t1;
			if (QI (t0))
			{
				t1 = (E (p)->touch == G->forcegrabbable_touch) || E (p)->vr_impact.bits ();
			}
			t0 = t0 && t1;
			if (QI (t0))
			{
				// vlen(p.origin - self.origin) < near)
				t1 = qbi::vlen (E (p)->origin - self->origin) < near_;
			}
			if (t0 && t1)
			{
				// near = vlen(p.origin - self.origin);
				near_ = qbi::vlen (E (p)->origin - self->origin);
				// prop = p;
				prop = p;
			}
			// }
			p = bi::nextent (Ent (p)).ofs ();
		}
		// if(prop == world)
		if (prop == G->world.ofs ())
		{
			// dprint("hit stagger test: no prop\n");
			bi::dprint (qstr::hit_stagger_test_no_prop_nl);
			// return;
			return;
		}
		// vector to = best.origin - self.origin;
		to = E (best)->origin - self->origin;
		// to_z = 0;
		to.z = 0.0f;
		// to = normalize(to);
		to = qbi::normalize (to);
		// vector mid = (best.absmin + best.absmax) * 0.5;
		mid = (E (best)->absmin + E (best)->absmax) * 0.5f;
		// prop.throwhit = QVR_THROWHIT_HIT;
		Ent (prop).set (&qfields::throwhit, G->TRUE_);
		// prop.owner = world;
		Ent (prop).set (&qfields::owner, G->world);
		// prop.vr_fling_hit = 0;
		Ent (prop).set (&qfields::vr_fling_hit, 0.0f);
		// prop.fg_state = 0;
		Ent (prop).set (&qfields::fg_state, 0.0f);
		// prop.flags = prop.flags - (prop.flags & FL_ONGROUND);
		t0 = E (prop)->flags - (float)((int)E (prop)->flags & (int)G->FL_ONGROUND_);
		Ent (prop).set (&qfields::flags, t0);
		// prop.carry_letgo = self;
		Ent (prop).set (&qfields::carry_letgo, G->self);
		// prop.carry_letgo_time = time;
		Ent (prop).set (&qfields::carry_letgo_time, G->time);
		// setorigin(prop, mid - to * (40 + best.maxs_x) - (prop.mins + prop.maxs) * 0.5);
		bi::setorigin (Ent (prop), (mid - (to * (40.0f + E (best)->maxs.x))) - ((E (prop)->mins + E (prop)->maxs) * 0.5f));
		// prop.vr_spin = '0 0 0';
		Ent (prop).set (&qfields::vr_spin, glm::vec3 (0.0f, 0.0f, 0.0f));
		// prop.avelocity = '0 0 0';
		Ent (prop).set (&qfields::avelocity, glm::vec3 (0.0f, 0.0f, 0.0f));
		// VR_Carry_Throw(prop, to * cvar_hget(cvarh_vr_test_throw_up_speed) * VRMetersToUnits());
		v0 = to * qbi::cvar_hget (G->cvarh_vr_test_throw_up_speed);
		v0 = v0 * qc::VRMetersToUnits ();
		qc::VR_Carry_Throw (self, Ent (prop), v0);
		// dprint(sprintf("hit stagger test: %s (%.1f kg) thrown at %s at %.1f m/s\n", prop.classname, VR_Thrown_Mass(prop),
		// best.classname, cvar_hget(cvarh_vr_test_throw_up_speed)));
		t0 = qc::VR_Thrown_Mass (Ent (prop));
		F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_test_throw_up_speed);
		bi::dprint (bi::sprintf (qstr::hit_stagger_test_s_1f_kg,
		                         E (prop)->classname.bits (),
		                         t0,
		                         E (best)->classname.bits (),
		                         F (OFS_RETURN)));
		// return;
		return;
	}
	// float cooling = time < best.vr_hst_next;
	cooling = G->time < E (best)->vr_hst_next;
	// vector dir = best.origin - self.origin;
	dir = E (best)->origin - self->origin;
	// float r = 0;
	r = 0.0f;
	// string what = "";
	what = qstr::empty.id ();
	// vr_hst_test = TRUE;
	G->vr_hst_test = G->TRUE_;
	// if(xMode == 41)
	switch (qcpp_case (xMode))
	{
		case 41:
			// what = "heavy throw";
			what = qstr::heavy_throw.id ();
			// r = VR_HitStagger_Throw(best, self, dir, 12, 10 * m2u, 16);
			r = qc::VR_HitStagger_Throw (Ent (best), G->self, dir, 12.0f, 10.0f * m2u, 16.0f);
			// else if(xMode == 42)
			break;
		case 42:
			// what = "strong blow";
			what = qstr::strong_blow.id ();
			// r = VR_HitStagger_Melee(best, self, dir, 36, FALSE);
			r = qc::VR_HitStagger_Melee (Ent (best), G->self, dir, 36.0f, G->cVR_OffHand);
			// else if(xMode == 43)
			break;
		case 43:
			// what = "weak tap";
			what = qstr::weak_tap.id ();
			// r = VR_HitStagger_Melee(best, self, dir, 5, FALSE);
			r = qc::VR_HitStagger_Melee (Ent (best), G->self, dir, 5.0f, G->cVR_OffHand);
			// else if(xMode == 44)
			break;
		case 44:
			// what = "head punch";
			what = qstr::head_punch.id ();
			// r = VR_HitStagger_Melee(best, self, dir, 20, TRUE);
			r = qc::VR_HitStagger_Melee (Ent (best), G->self, dir, 20.0f, G->TRUE_);
			break;
	}
	// vr_hst_test = FALSE;
	G->vr_hst_test = G->cVR_OffHand;
	// dprint(sprintf("hit stagger test: %s %s: %g\n", best.classname, what, (cooling && !r) ? -1 : r));
	if (cooling && (!r))
	{
		ternary = -1.0f;
	}
	else
	{
		ternary = r;
	}
	bi::dprint (bi::sprintf (qstr::hit_stagger_test_s_s_g, E (best)->classname.bits (), what, ternary));
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_HitStagger_Test ()
{
	float* const qg = qcvm->globals;
	qc::VR_HitStagger_Test (F (OFS_PARM0));
	QCPP_DONEG ();
}
} // namespace qct

#endif // QVR_TESTS
