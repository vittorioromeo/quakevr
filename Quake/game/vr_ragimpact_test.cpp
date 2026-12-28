// vr_ragimpact_test.cpp -- the game code of QuakeC's vr_ragimpact_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/vr.h"
#include "decls/combat.h"
#include "decls/vr_wpnholster.h"
#include "gview/vr_ragimpact_test.h"
#include "game_fields.h"
#include "game_ent.h"

#ifdef QVR_TESTS

namespace
{
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_RagImpact_Test = 9434;
} // namespace fnum
using game::Ent;
namespace bi = game::bi;
} // namespace

namespace qc
{


// vr_ragimpact_test.qc:18
void VR_RagImpact_Test (float xMode)
{
	QCPP_FN (VR_RagImpact_Test);
	float t0;
	int ternary_77505;
	float t4 = xMode == 57.0f;
	if ((xMode == 56.0f) || t4)
	{
		G->vr_rimp_test = xMode == 56.0f;
		bi::dprint (bi::sprintf (QS ("ragimpact test: prints %s\n"),
		                         G->vr_rimp_test != 0.0f ? QS ("on").id () : QS ("off").id ()));
		return;
	}
	int best = G->world.ofs ();
	float bestDist = 100000.0f;
	int m = bi::nextent (G->world).ofs ();
	while (frame.turn () && m)
	{
		t0 = !(float)((int)E (m)->flags & (int)qk::FL_MONSTER);
		if (!QI (t0))
		{
			t4 = qbi::vlen (E (m)->origin - E (G->self)->origin) >= bestDist;
		}
		if (t0 || t4)
		{
		}
		else
		{
			float down = E (m)->health > 0.0f && E (m)->vr_knockdown == 1.0f;
			t0 = (xMode == 60.0f) || (xMode == 61.0f) || (xMode == 62.0f) || (xMode == 63.0f);
			t4 = xMode == 64.0f;
			if (t0 || t4)
			{
				if (xMode == 62.0f)
				{
					ternary_77505 = QI (E (m)->health > 0.0f);
				}
				else
				{
					t0 = bi::isragdoll (Ent (m));
					t4 = (t0 != 0.0f) && !E (m)->vr_gib;
					ternary_77505 = QI (t0 && t4);
				}
				down = QF (ternary_77505);
			}
			else
			{
				t0 = (xMode == 54.0f) || (xMode == 55.0f) || (xMode == 58.0f);
				t4 = xMode == 59.0f;
				if (t0 || t4)
				{
					t0 = E (m)->health > 0.0f;
					if (QI (t0))
					{
						t4 = !E (m)->vr_knockdown;
					}
					down = t0 && t4;
				}
				else if (xMode == 50.0f)
				{
					t0 = bi::isragdoll (Ent (m));
					t4 = (t0 != 0.0f) || (E (m)->health > 0.0f);
					down = t0 || t4;
				}
			}
			if (down != 0.0f)
			{
				best = m;
				bestDist = qbi::vlen (E (m)->origin - E (G->self)->origin);
			}
		}
		m = bi::nextent (Ent (m)).ofs ();
	}
	if (best == G->world.ofs ())
	{
		bi::dprint (QS ("ragimpact test: no monster\n"));
		return;
	}
	if (xMode == 50.0f)
	{
		float limbs = 0.0f;
		// for(float i = 1; i < VR_LIMB_JOINTS; i++)
		float i = 1.0f;
		while (frame.turn () && (i < 24.0f))
		{
			limbs = qbi::max_ (limbs, QCPP_LOADF (best, game::at (G->vr_limb_corpse_dmg, i)));
			i = i + 1.0f;
		}
		bi::dprint (
		    bi::sprintf (QS ("ragimpact state: %s health %g knockdown %g headless %g head worn %.1f, most on a limb %.1f"),
		                 E (best)->classname.bits (),
		                 E (best)->health,
		                 E (best)->vr_knockdown,
		                 E (best)->vr_headless,
		                 E (best)->vr_limb_corpse_dmg_0_,
		                 limbs));
		bi::dprint (bi::sprintf (QS ("; strikes %g, %.1f damage; decaps %g, limb pops %g"),
		                         G->vr_rimp_dealt,
		                         G->vr_rimp_total,
		                         G->vr_decap_count,
		                         G->vr_limb_pops));
		float head = bi::ragdolllimbs (Ent (best), 3.0f);
		glm::vec3 at = bi::isragdoll (Ent (best)) && (head >= 0.0f)
		                   ? bi::ragdollpoint (Ent (best), head, glm::vec3 (0.0f, 0.0f, 0.0f), 1.0f)
		                   : E (best)->origin;
		// VRGetHandPos(cVR_MainHand)));
		bi::dprint (bi::sprintf (QS ("; its head at %v, its feet at %.0f; your main hand at %v\n"),
		                         at,
		                         E (best)->absmin.z,
		                         (E (G->self)->handpos * 1.0f) + (E (G->self)->offhandpos * 0.0f)));
		bi::dprint (bi::sprintf (QS ("ragimpact you: health %g\n"), E (G->self)->health));
		bi::isragdoll (Ent (best));
		bi::dprint (bi::sprintf (QS ("ragimpact doll: %s ragdoll %g knockdown %g health %g\n"),
		                         E (best)->classname.bits (),
		                         F (OFS_RETURN),
		                         E (best)->vr_knockdown,
		                         E (best)->health));
		return;
	}
	if (xMode == 51.0f)
	{
		glm::vec3 from = (E (best)->absmin + E (best)->absmax) * 0.5f;
		glm::vec3 dir = glm::vec3 (0.0f, 0.0f, 0.0f);
		float near_ = 2.0f;
		float k = 0.0f;
		while (frame.turn () && (k < 8.0f))
		{
			bi::makevectors ((glm::vec3 (0.0f, 1.0f, 0.0f) * k) * 45.0f);
			bi::traceline (from, from + (G->v_forward * 512.0f), 1.0f, Ent (best));
			if (G->trace_fraction < near_)
			{
				near_ = G->trace_fraction;
				dir = G->v_forward;
			}
			k = k + 1.0f;
		}
		if (qveq (dir, glm::vec3 (0.0f, 0.0f, 0.0f)))
		{
			dir = E (best)->origin - E (G->self)->origin;
			dir.z = 0.0f;
			dir = qbi::normalize (dir);
		}
		t0 = qbi::cvar_hget (G->cvarh_vr_test_throw_up_speed);
		float speed = t0 * qc::VRMetersToUnits ();
		glm::vec3 v3 = dir * speed;
		Ent (best).set (&qfields::velocity, v3 + (glm::vec3 (0.0f, 0.0f, 3.0f) * qc::VRMetersToUnits ()));
		Ent (best).set (&qfields::vr_rag_letgo, G->self);
		Ent (best).set (&qfields::vr_rag_letgo_hand, 0.0f);
		Ent (best).set (&qfields::vr_rag_letgo_time, G->time);
		float t90 = qbi::cvar_hget (G->cvarh_vr_test_throw_up_speed);
		bi::dprint (bi::sprintf (QS ("ragimpact test: %s flung at %.1f m/s at a wall %.0f units away\n"),
		                         E (best)->classname.bits (),
		                         t90,
		                         near_ * 512.0f));
		return;
	}
	if ((xMode == 52.0f) || (xMode == 53.0f))
	{
		float up = xMode == 52.0f ? qbi::cvar_hget (G->cvarh_vr_test_drop_height) : 96.0f;
		glm::vec3 mid = (E (best)->absmin + E (best)->absmax) * 0.5f;
		bi::setorigin (G->self, mid + (glm::vec3 (0.0f, 0.0f, 1.0f) * (up - E (G->self)->mins.z)));
		game::self ().set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
		game::self ().set (&qfields::flags, E (G->self)->flags - (float)((int)E (G->self)->flags & (int)qk::FL_ONGROUND));
		bi::dprint (bi::sprintf (QS ("ragimpact test: you %g units over %s\n"), up, E (best)->classname.bits ()));
		return;
	}
	if ((xMode == 60.0f) || (xMode == 61.0f))
	{
		float part = xMode == 60.0f ? bi::ragdolllimbs (Ent (best), 3.0f) : bi::ragdolllimbs (Ent (best), 6.0f, 6.0f);
		if (part < 0.0f)
		{
			bi::dprint (bi::sprintf (QS ("ragimpact test: %s has no such part\n"), E (best)->classname.bits ()));
			return;
		}
		// (the head's middle; a point on the shin)
		glm::vec3 on = bi::limbplace (Ent (best), part, xMode == 60.0f ? 0.0f : 3.0f);
		bi::traceline (on, on - glm::vec3 (0.0f, 0.0f, 256.0f), 1.0f, Ent (best));
		on.z = G->trace_endpos.z + qbi::cvar_hget (G->cvarh_vr_test_drop_height);
		bi::setorigin (G->self, on - (glm::vec3 (0.0f, 0.0f, 1.0f) * E (G->self)->mins.z));
		game::self ().set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
		game::self ().set (&qfields::flags, E (G->self)->flags - (float)((int)E (G->self)->flags & (int)qk::FL_ONGROUND));
		t4 = qbi::cvar_hget (G->cvarh_vr_test_drop_height);
		bi::dprint (bi::sprintf (QS ("ragimpact test: you %g units over %s's %s (health %g)\n"),
		                         t4,
		                         E (best)->classname.bits (),
		                         xMode == 60.0f ? QS ("head").id () : QS ("left shin").id (),
		                         E (best)->health));
		return;
	}
	if (xMode == 63.0f)
	{
		glm::vec3 over = (E (best)->absmin + E (best)->absmax) * 0.5f;
		bi::traceline (over, over - glm::vec3 (0.0f, 0.0f, 256.0f), 1.0f, Ent (best));
		over.z = G->trace_endpos.z + qbi::cvar_hget (G->cvarh_vr_test_drop_height);
		bi::setorigin (G->self, over - (glm::vec3 (0.0f, 0.0f, 1.0f) * E (G->self)->mins.z));
		game::self ().set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
		game::self ().set (&qfields::flags, E (G->self)->flags - (float)((int)E (G->self)->flags & (int)qk::FL_ONGROUND));
		float t92 = qbi::cvar_hget (G->cvarh_vr_test_drop_height);
		bi::dprint (bi::sprintf (QS ("ragimpact test: you %g units over %s's middle (health %g)\n"),
		                         t92,
		                         E (best)->classname.bits (),
		                         E (best)->health));
		return;
	}
	if (xMode == 64.0f)
	{
		float most = 0.0f;
		float sum = 0.0f;
		float n = 0.0f;
		// for(float b = 0; b < VR_LIMB_JOINTS; b++)
		float b = 0.0f;
		while (frame.turn () && (b < 24.0f))
		{
			glm::vec3 at2 = bi::ragdollpoint (Ent (best), b, glm::vec3 (0.0f, 0.0f, 0.0f), 1.0f);
			if (qveq (at2, glm::vec3 (0.0f, 0.0f, 0.0f)))
			{
			}
			else if (G->vr_rimp_test_kept != 0.0f)
			{
				float moved = qbi::vlen (at2 - game::at (G->vr_rimp_test_parts, (b * 3.0f) / 3.0f));
				most = qbi::max_ (most, moved);
				sum = sum + moved;
				n = n + 1.0f;
			}
			else
			{
				game::ref (G->vr_rimp_test_parts, (b * 3.0f) / 3.0f) = at2;
			}
			b = b + 1.0f;
		}
		if (G->vr_rimp_test_kept != 0.0f)
		{
			bi::dprint (bi::sprintf (QS ("ragimpact parts: %s, %g parts moved %.1f units at most, %.1f on average\n"),
			                         E (best)->classname.bits (),
			                         n,
			                         most,
			                         n > 0.0f ? sum / n : 0.0f));
		}
		else
		{
			bi::ragdollpoint (Ent (best), bi::ragdolllimbs (Ent (best), 3.0f), glm::vec3 (0.0f, 0.0f, 0.0f), 1.0f);
			bi::dprint (bi::sprintf (QS ("ragimpact parts: %s, its parts' places kept (head at %v)\n"),
			                         E (best)->classname.bits (),
			                         QV (OFS_RETURN)));
		}
		G->vr_rimp_test_kept = 1.0f;
		return;
	}
	if (xMode == 65.0f)
	{
		qc::T_Damage (Ent (best), G->self, G->self, 1.0f);
		bi::dprint (bi::sprintf (QS ("ragimpact test: %s hit for 1 (health %g), %.2f s down, up at %.2f s\n"),
		                         E (best)->classname.bits (),
		                         E (best)->health,
		                         G->time - E (best)->vr_kd_since,
		                         E (best)->vr_kd_until - E (best)->vr_kd_since));
		return;
	}
	if (xMode == 62.0f)
	{
		qc::T_Damage (Ent (best), G->world, G->self, E (best)->health + 1.0f);
		bi::isragdoll (Ent (best));
		bi::dprint (
		    bi::sprintf (QS ("ragimpact test: %s killed, ragdoll %g\n"), E (best)->classname.bits (), F (OFS_RETURN)));
		return;
	}
	if (xMode == 59.0f)
	{
		float drop = qbi::cvar_hget (G->cvarh_vr_test_drop_height);
		bi::setorigin (G->self,
		               E (best)->origin +
		                   (glm::vec3 (0.0f, 0.0f, 1.0f) * ((E (best)->maxs.z + drop) - E (G->self)->mins.z)));
		game::self ().set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
		game::self ().set (&qfields::flags, E (G->self)->flags - (float)((int)E (G->self)->flags & (int)qk::FL_ONGROUND));
		bi::dprint (bi::sprintf (QS ("ragimpact test: you %g units over standing %s (health %g)\n"),
		                         drop,
		                         E (best)->classname.bits (),
		                         E (best)->health));
		return;
	}
	if (xMode == 58.0f)
	{
		glm::vec3 mid_77549 = (E (best)->absmin + E (best)->absmax) * 0.5f;
		float wall = 2.0f;
		glm::vec3 way = glm::vec3 (0.0f, 0.0f, 0.0f);
		float w = 0.0f;
		while (frame.turn () && (w < 8.0f))
		{
			bi::makevectors ((glm::vec3 (0.0f, 1.0f, 0.0f) * w) * 45.0f);
			bi::traceline (mid_77549, mid_77549 + (G->v_forward * 512.0f), 1.0f, Ent (best));
			if (G->trace_fraction < wall)
			{
				wall = G->trace_fraction;
				way = G->v_forward;
			}
			w = w + 1.0f;
		}
		if (qveq (way, glm::vec3 (0.0f, 0.0f, 0.0f)))
		{
			bi::dprint (QS ("ragimpact test: no wall near\n"));
			return;
		}
		float move = ((wall * 512.0f) - 48.0f) - E (best)->maxs.x;
		bi::setorigin (Ent (best), E (best)->origin + (way * move));
		bi::dprint (bi::sprintf (QS ("ragimpact test: %s moved %.0f units towards a wall, 48 off it\n"),
		                         E (best)->classname.bits (),
		                         move));
		return;
	}
	if (xMode == 54.0f)
	{
		qc::VR_Manhandle_Shaken (Ent (best));
		bi::dprint (bi::sprintf (QS ("ragimpact test: %s staggered now\n"), E (best)->classname.bits ()));
		return;
	}
	if (xMode == 55.0f)
	{
		float full = E (best)->max_health > 0.0f ? E (best)->max_health : E (best)->health;
		Ent (best).set (&qfields::health, qbi::max_ (1.0f, qbi::rint (full * 0.200000003f)));
		bi::dprint (
		    bi::sprintf (QS ("ragimpact test: %s at %g of %g health\n"), E (best)->classname.bits (), E (best)->health, full));
		return;
	}
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).

#endif // QVR_TESTS
