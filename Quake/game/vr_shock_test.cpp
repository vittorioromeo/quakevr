// vr_shock_test.cpp -- the game code of QuakeC's vr_shock_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/vr.h"
#include "decls/combat.h"
#include "decls/weapons.h"
#include "gview/vr_shock_test.h"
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
constexpr int flags = 76;
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_Shock_TestFrame = 4020;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm n0 {53525}; // "0"
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm shockhittest_no_monster_near_nl {58688}; // "shockhittest: no monster near\n"
constexpr game::StrImm shockhittest_plain_kill_of_s_alive {58689}; // "shockhittest: plain kill of %s: alive_before=%g health=%g..."
constexpr game::StrImm shockhittest_shock_left_g_lasting_sent {
    58692}; // "shockhittest: shock_left=%g lasting_sent=%g burns=%g hit_..."
constexpr game::StrImm shockhittest_target_s_at_v_alive {58691}; // "shockhittest: target=%s at=%v alive_before=%g health=%g c..."
constexpr game::StrImm vr_shock_hit_test {53084}; // "vr_shock_hit_test"
constexpr game::StrImm whole_from_the_last_bolt_g {58690}; // " (whole from the last bolt %g, %g s ago) carried=%g\n"
} // namespace qstr
using game::FnFrame;
namespace bi = game::bi;
using game::Ent;
} // namespace

namespace qc
{

// vr_shock_test.qc:10
void VR_Shock_TestFrame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Shock_TestFrame);
	float damage, bestD, d, sent, burnt, wounds, alive, carried, before, ternary, t0, t1;
	int p, best, e, oself;
	glm::vec3 from, to, v0;
	// float damage = cvar_hget(cvarh_vr_shock_hit_test);
	damage = qbi::cvar_hget (G->cvarh_vr_shock_hit_test);
	// if(!damage)
	if (!QI (damage))
	{
		// return;
		return;
	}
	// cvar_set("vr_shock_hit_test", "0");
	bi::cvar_set (qstr::vr_shock_hit_test, qstr::n0);
	// entity p = VR_Player();
	p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	// if(p == world)
	if (p == G->world.ofs ())
	{
		// return;
		return;
	}
	// entity best = world;
	best = G->world.ofs ();
	// float bestD = 512;
	bestD = 512.0f;
	// for(entity e = findflags(world, flags, FL_MONSTER); e; e = findflags(e, flags, FL_MONSTER))
	e = bi::findflags (G->world, fld::flags, qk::FL_MONSTER).ofs ();
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		// float d = vlen((e.absmin + e.absmax) * 0.5 - p.origin);
		v0 = (E (e)->absmin + E (e)->absmax) * 0.5f;
		d = qbi::vlen (v0 - E (p)->origin);
		// if(e.takedamage && !e.vr_gib && d < bestD)
		t0 = E (e)->takedamage;
		t1 = t0 != 0.0f;
		if (QI (t1))
		{
			t1 = !E (e)->vr_gib;
		}
		t0 = t0 && t1;
		if (t0 && (d < bestD))
		{
			// best = e;
			best = e;
			// bestD = d;
			bestD = d;
		}
		// }
		e = bi::findflags (Ent (e), fld::flags, qk::FL_MONSTER).ofs ();
	}
	// if(best == world)
	if (best == G->world.ofs ())
	{
		// bprint("shockhittest: no monster near\n");
		bi::bprint (qstr::shockhittest_no_monster_near_nl);
		// return;
		return;
	}
	// float sent = vr_shock_sent;
	sent = G->vr_shock_sent;
	// float burnt = vr_shock_burnt;
	burnt = G->vr_shock_burnt;
	// float wounds = vr_wound_sent;
	wounds = G->vr_wound_sent;
	// float alive = best.health > 0;
	alive = E (best)->health > 0.0f;
	// if(damage == -2)
	if (damage == -2.0f)
	{
		// float carried = vr_shock_carried;
		carried = G->vr_shock_carried;
		// float before = max(0, best.vr_shock_until - time);
		before = qbi::max_ (0.0f, E (best)->vr_shock_until - G->time);
		// T_Damage(best, p, p, max(1, best.health + 1));
		qc::T_Damage (Ent (best), Ent (p), Ent (p), qbi::max_ (1.0f, E (best)->health + 1.0f));
		// best.health, before, max(0, best.vr_shock_until - time)));
		bi::bprint (bi::sprintf (qstr::shockhittest_plain_kill_of_s_alive,
		                         E (best)->classname.bits (),
		                         alive,
		                         E (best)->health,
		                         before,
		                         qbi::max_ (0.0f, E (best)->vr_shock_until - G->time)));
		// bprint(sprintf(" (whole from the last bolt %g, %g s ago) carried=%g\n", cvar_hget(cvarh_vr_shock_death_time),
		// time - best.vr_shock_bolt, vr_shock_carried - carried));
		bi::bprint (bi::sprintf (qstr::whole_from_the_last_bolt_g,
		                         qbi::cvar_hget (G->cvarh_vr_shock_death_time),
		                         G->time - E (best)->vr_shock_bolt,
		                         G->vr_shock_carried - carried));
		// return;
		return;
	}
	// if(damage < 0)
	if (damage < 0.0f)
	{
		// damage = alive ? best.health + 1 : 1; // (-1: just enough to kill it, not to gib it)
		if (alive != 0.0f)
		{
			ternary = E (best)->health + 1.0f;
		}
		else
		{
			ternary = 1.0f;
		}
		damage = ternary;
	}
	// entity oself = self;
	oself = G->self.ofs ();
	// self = p;
	G->self = game::Ent (p);
	// vector from = p.origin + p.view_ofs;
	from = E (p)->origin + E (p)->view_ofs;
	// vector to = (best.absmin + best.absmax) * 0.5;
	to = (E (best)->absmin + E (best)->absmax) * 0.5f;
	// VR_Hit_Begin(QVR_HITKIND_SHOT, cVR_MainHand, '0 0 0', normalize(to - from));
	qc::VR_Hit_Begin (qk::QVR_HITKIND_SHOT, qk::cVR_MainHand, glm::vec3 (0.0f, 0.0f, 0.0f), qbi::normalize (to - from));
	// vr_decap_weapon = QVR_DECAP_LIGHTNING;
	G->vr_decap_weapon = qk::QVR_DECAP_LIGHTNING;
	// trace_endpos = to; // (struck at its middle, whatever lies between: the gun's own hit, VR_LightningHit)
	G->trace_endpos = to;
	// trace_ent = best;
	G->trace_ent = game::Ent (best);
	// VR_LightningHit(best, p, damage, to - from);
	qc::VR_LightningHit (Ent (best), Ent (p), damage, to - from);
	// vr_decap_weapon = 0;
	G->vr_decap_weapon = 0.0f;
	// VR_Hit_End();
	qc::VR_Hit_End ();
	// self = oself;
	G->self = game::Ent (oself);
	// alive, best.health, best.vr_corpse));
	bi::bprint (bi::sprintf (qstr::shockhittest_target_s_at_v_alive,
	                         E (best)->classname.bits (),
	                         E (best)->origin,
	                         alive,
	                         E (best)->health,
	                         E (best)->vr_corpse));
	// max(0, best.vr_shock_until - time), vr_shock_sent - sent, vr_shock_burnt - burnt, vr_wound_sent - wounds, time));
	bi::bprint (bi::sprintf (qstr::shockhittest_shock_left_g_lasting_sent,
	                         qbi::max_ (0.0f, E (best)->vr_shock_until - G->time),
	                         G->vr_shock_sent - sent,
	                         G->vr_shock_burnt - burnt,
	                         G->vr_wound_sent - wounds,
	                         G->time));
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_Shock_TestFrame ()
{
	float* const qg = qcvm->globals;
	qc::VR_Shock_TestFrame ();
	QCPP_DONEG ();
}
} // namespace qct

#endif // QVR_TESTS
