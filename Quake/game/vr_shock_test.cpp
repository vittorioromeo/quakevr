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
namespace fld
{
constexpr int classname = 28;
constexpr int flags = 76;
} // namespace fld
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
	float ternary;
	float damage = qbi::cvar_hget (G->cvarh_vr_shock_hit_test);
	if (!QI (damage))
	{
		return;
	}
	bi::cvar_set (qstr::vr_shock_hit_test, qstr::n0);
	int p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	if (p == G->world.ofs ())
	{
		return;
	}
	int best = G->world.ofs ();
	float bestD = 512.0f;
	int e = bi::findflags (G->world, fld::flags, qk::FL_MONSTER).ofs ();
	while (frame.turn () && e)
	{
		glm::vec3 v0 = (E (e)->absmin + E (e)->absmax) * 0.5f;
		float d = qbi::vlen (v0 - E (p)->origin);
		if (E (e)->takedamage && !E (e)->vr_gib && (d < bestD))
		{
			best = e;
			bestD = d;
		}
		e = bi::findflags (Ent (e), fld::flags, qk::FL_MONSTER).ofs ();
	}
	if (best == G->world.ofs ())
	{
		bi::bprint (qstr::shockhittest_no_monster_near_nl);
		return;
	}
	float sent = G->vr_shock_sent;
	float burnt = G->vr_shock_burnt;
	float wounds = G->vr_wound_sent;
	float alive = E (best)->health > 0.0f;
	if (damage == -2.0f)
	{
		float carried = G->vr_shock_carried;
		float before = qbi::max_ (0.0f, E (best)->vr_shock_until - G->time);
		qc::T_Damage (Ent (best), Ent (p), Ent (p), qbi::max_ (1.0f, E (best)->health + 1.0f));
		bi::bprint (bi::sprintf (qstr::shockhittest_plain_kill_of_s_alive,
		                         E (best)->classname.bits (),
		                         alive,
		                         E (best)->health,
		                         before,
		                         qbi::max_ (0.0f, E (best)->vr_shock_until - G->time)));
		bi::bprint (bi::sprintf (qstr::whole_from_the_last_bolt_g,
		                         qbi::cvar_hget (G->cvarh_vr_shock_death_time),
		                         G->time - E (best)->vr_shock_bolt,
		                         G->vr_shock_carried - carried));
		return;
	}
	if (damage < 0.0f)
	{
		// (-1: just enough to kill it, not to gib it)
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
	int oself = G->self.ofs ();
	G->self = game::Ent (p);
	glm::vec3 from = E (p)->origin + E (p)->view_ofs;
	glm::vec3 to = (E (best)->absmin + E (best)->absmax) * 0.5f;
	qc::VR_Hit_Begin (qk::QVR_HITKIND_SHOT, qk::cVR_MainHand, glm::vec3 (0.0f, 0.0f, 0.0f), qbi::normalize (to - from));
	G->vr_decap_weapon = qk::QVR_DECAP_LIGHTNING;
	// (struck at its middle, whatever lies between: the gun's own hit, VR_LightningHit)
	G->trace_endpos = to;
	G->trace_ent = game::Ent (best);
	qc::VR_LightningHit (Ent (best), Ent (p), damage, to - from);
	G->vr_decap_weapon = 0.0f;
	qc::VR_Hit_End ();
	G->self = game::Ent (oself);
	bi::bprint (bi::sprintf (qstr::shockhittest_target_s_at_v_alive,
	                         E (best)->classname.bits (),
	                         E (best)->origin,
	                         alive,
	                         E (best)->health,
	                         E (best)->vr_corpse));
	bi::bprint (bi::sprintf (qstr::shockhittest_shock_left_g_lasting_sent,
	                         qbi::max_ (0.0f, E (best)->vr_shock_until - G->time),
	                         G->vr_shock_sent - sent,
	                         G->vr_shock_burnt - burnt,
	                         G->vr_wound_sent - wounds,
	                         G->time));
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).

#endif // QVR_TESTS
