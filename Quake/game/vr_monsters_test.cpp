// vr_monsters_test.cpp -- the game code of QuakeC's vr_monsters_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "world.h" // (MOVE_)
#include "game_consts.h"
#include "decls/vr.h"
#include "decls/base.h"
#include "decls/combat.h"
#include "decls/vr_ad.h"
#include "gview/vr_monsters_test.h"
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
constexpr int VR_MonstersTest_Run = 4787;
constexpr int VR_MonstersTest_HitProbe = 4788;
constexpr int VR_MonstersTest_Frame = 4789;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm hitprobe_hit_from_g_to_g {61825}; // "hitprobe:   hit from %g to %g\n"
constexpr game::StrImm hitprobe_no_monster_near_nl {61824}; // "hitprobe: no monster near\n"
constexpr game::StrImm hitprobe_s_at_v_solid_g {61826}; // "hitprobe: %s at %v (solid %g, %.0f away) box z %g..%g: %g..."
constexpr game::StrImm monsterstest_request_g_map_s_live {61823}; // "monsterstest: request %g map %s live %g awake %g dead %g ..."
constexpr game::StrImm monsterstest_s_at_v_enemy_s {61822}; // "monsterstest: %s at %v enemy %s sees the player %g\n"
constexpr game::StrImm n0 {53525}; // "0"
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm vr_test_monsters {53324}; // "vr_test_monsters"
} // namespace qstr
using game::FnFrame;
namespace bi = game::bi;
using game::Ent;
} // namespace

namespace qc
{

// vr_monsters_test.qc:9
void VR_MonstersTest_Run (float xRequest)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_MonstersTest_Run);
	int p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	float live = 0.0f;
	float dead = 0.0f;
	float awake = 0.0f;
	float waiting = 0.0f;
	float acted = 0.0f;
	int oself = G->self.ofs ();
	int oother = G->other.ofs ();
	int oact = G->activator.ofs ();
	int e = bi::nextent (G->world).ofs ();
	while (frame.turn () && e)
	{
		// (AD support: AD's own delayed monsters too)
		float t0 = E (e)->MG_deferred;
		if (!(t0 != 0.0f))
		{
			F (OFS_RETURN) = qc::AD_TestWaiting (Ent (e));
		}
		if (t0 || F (OFS_RETURN))
		{
			if (xRequest == 4.0f)
			{
				G->self = game::Ent (e);
				G->activator = game::Ent (p);
				// MG_MonsterActivate (AD support: AD_MonsterActivate, AD's monster_spawn)
				QCALLD (E (G->self)->use);
				acted = acted + 1.0f;
			}
			else
			{
				waiting = waiting + 1.0f;
			}
		}
		else if (!QI ((float)((int)E (e)->flags & (int)qk::FL_MONSTER)))
		{
		}
		else
		{
			if ((E (e)->health <= 0.0f) || (E (e)->deadflag != qk::DEAD_NO))
			{
				dead = dead + 1.0f;
			}
			else
			{
				t0 = QF (p) && (xRequest == 2.0f) && (E (e)->enemy.ofs () != p);
				if (QI (t0))
				{
					F (OFS_RETURN) = qc::AD_Run (Ent (e));
				}
				if (t0 && F (OFS_RETURN))
				{
					G->self = game::Ent (e);
					// AD support: AD's monsters by AD's AI
					if (qc::AD_TestWake (game::self (), Ent (p)) != 0.0f)
					{
						acted = acted + 1.0f;
					}
				}
				else
				{
					if (QF (p) && (xRequest == 2.0f) && (E (e)->enemy.ofs () != p) && E (e)->th_run.bits ())
					{
						G->self = game::Ent (e);
						game::self ().set (&qfields::enemy, game::Ent (p));
						qc::FoundTarget (game::self ());
						acted = acted + 1.0f;
					}
					else if ((QF (p) && (xRequest == 3.0f)) && E (e)->takedamage)
					{
						G->self = game::Ent (oself);
						qc::T_Damage (Ent (e), Ent (p), Ent (p), E (e)->health + 1.0f);
						acted = acted + 1.0f;
					}
				}
				live = live + 1.0f;
				if (xRequest == 1.0f)
				{
					float sees = 0.0f;
					if (p)
					{
						bi::traceline (E (e)->origin + E (e)->view_ofs, E (p)->origin + E (p)->view_ofs, 1.0f, Ent (e));
						sees = G->trace_fraction == 1.0f;
					}
					bi::dprint (bi::sprintf (qstr::monsterstest_s_at_v_enemy_s,
					                         E (e)->classname.bits (),
					                         E (e)->origin,
					                         E (E (e)->enemy)->classname.bits (),
					                         sees));
				}
				if (E (e)->enemy)
				{
					awake = awake + 1.0f;
				}
			}
		}
		e = bi::nextent (Ent (e)).ofs ();
	}
	G->self = game::Ent (oself);
	G->other = game::Ent (oother);
	G->activator = game::Ent (oact);
	bi::bprint (
	    bi::sprintf (qstr::monsterstest_request_g_map_s_live, xRequest, G->mapname, live, awake, dead, waiting, acted));
}

// vr_monsters_test.qc:87
void VR_MonstersTest_HitProbe ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_MonstersTest_HitProbe);
	float t2 = F (86274); // (read before written on a path: the VM's slot)
	float t0;
	int p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	int m = G->world.ofs ();
	float best = 3000.0f;
	int e = bi::findflags (G->world, fld::flags, qk::FL_MONSTER).ofs ();
	while (frame.turn () && e)
	{
		t0 = E (e)->health > 0.0f;
		if (QI (t0))
		{
			t2 = qbi::vlen (E (e)->origin - E (p)->origin) < best;
		}
		if (t0 && t2)
		{
			best = qbi::vlen (E (e)->origin - E (p)->origin);
			m = e;
		}
		e = bi::findflags (Ent (e), fld::flags, qk::FL_MONSTER).ofs ();
	}
	if (m == G->world.ofs ())
	{
		bi::bprint (qstr::hitprobe_no_monster_near_nl);
		return;
	}
	glm::vec3 dir = E (m)->origin - E (p)->origin;
	dir.z = 0.0f;
	dir = qbi::normalize (dir);
	float from = 0.0f;
	float last = 0.0f;
	float open = 0.0f;
	float hits = 0.0f;
	float z = E (m)->mins.z - 16.0f;
	while (frame.turn () && (z <= (E (m)->maxs.z + 160.0f)))
	{
		glm::vec3 a = (E (m)->origin - (dir * (E (m)->maxs.x + 72.0f))) + (glm::vec3 (0.0f, 0.0f, 1.0f) * z);
		glm::vec3 b = a + (dir * ((2.0f * E (m)->maxs.x) + 144.0f));
		bi::traceline (a, b, MOVE_HITMODEL, Ent (p));
		float k = 0.0f;
		while (frame.turn ())
		{
			t0 = (k < 4.0f) && (G->trace_ent.ofs () != m) && (G->trace_ent != G->world);
			if (!(t0 && (G->trace_fraction < 1.0f)))
				break;
			bi::traceline (G->trace_endpos + dir, b, MOVE_HITMODEL, G->trace_ent);
			k = k + 1.0f;
		}
		if (G->trace_ent.ofs () == m)
		{
			hits = hits + 1.0f;
			if (!QI (open))
			{
				from = z;
				open = 1.0f;
			}
			last = z;
		}
		else if (open != 0.0f)
		{
			bi::bprint (bi::sprintf (qstr::hitprobe_hit_from_g_to_g, from, last));
			open = 0.0f;
		}
		z = z + 8.0f;
	}
	if (open != 0.0f)
	{
		bi::bprint (bi::sprintf (qstr::hitprobe_hit_from_g_to_g, from, last));
	}
	bi::bprint (bi::sprintf (qstr::hitprobe_s_at_v_solid_g,
	                         E (m)->classname.bits (),
	                         E (m)->origin,
	                         E (m)->solid,
	                         best,
	                         E (m)->mins.z,
	                         E (m)->maxs.z,
	                         hits));
}

// vr_monsters_test.qc:143
void VR_MonstersTest_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_MonstersTest_Frame);
	float request = qbi::cvar_hget (G->cvarh_vr_test_monsters);
	if (!QI (request))
	{
		return;
	}
	bi::cvar_set (qstr::vr_test_monsters, qstr::n0);
	if (request == 5.0f)
	{
		qc::VR_MonstersTest_HitProbe ();
		return;
	}
	qc::VR_MonstersTest_Run (request);
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).

#endif // QVR_TESTS
