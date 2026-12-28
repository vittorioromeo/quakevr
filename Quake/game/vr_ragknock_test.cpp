// vr_ragknock_test.cpp -- the game code of QuakeC's vr_ragknock_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/vr.h"
#include "decls/combat.h"
#include "decls/vr_armedgrunt.h"
#include "decls/vr_armedgrunt_play.h"
#include "decls/vr_melee.h"
#include "gview/vr_ragknock_test.h"
#include "game_fields.h"
#include "game_ent.h"

#ifdef QVR_TESTS

namespace
{
namespace fld
{
constexpr int angles_y = 20;
} // namespace fld
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_RK_Name = 21161;
constexpr int VR_RK_Spot = 21162;
constexpr int VR_RK_Frame = 21163;
} // namespace fnum
using game::Ent;
using game::SelfScope;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{


// vr_ragknock_test.qc:31
Str VR_RK_Name (float c)
{
	QCPP_FN (VR_RK_Name);
	if (c == 0.0f)
	{
		return QS ("a light drop");
	}
	if (c == 1.0f)
	{
		return QS ("a corpse falling beside it");
	}
	if (c == 2.0f)
	{
		return QS ("a hard shove into it");
	}
	if (c == 3.0f)
	{
		return QS ("a body falling from height");
	}
	if (c == 4.0f)
	{
		return QS ("an ogre struck by a flung corpse");
	}
	return QS ("a grunt struck by a flung corpse");
}

// vr_ragknock_test.qc:42
glm::vec3 VR_RK_Spot ()
{
	QCPP_FN (VR_RK_Spot);
	float s = (G->rk_case * qk::RK_TRIALS) + G->rk_trial;
	float col = s - (8.0f * qbi::floor (s / 8.0f));
	glm::vec3 v0 = glm::vec3 (1.0f, 0.0f, 0.0f) * (-1100.0f + (200.0f * col));
	return (v0 + (glm::vec3 (0.0f, -1.0f, 0.0f) * (150.0f + (270.0f * qbi::floor (s / 8.0f))))) +
	       glm::vec3 (0.0f, 0.0f, 24.0f);
}

// vr_ragknock_test.qc:49
void VR_RK_Frame ()
{
	QCPP_FN (VR_RK_Frame);
	int p = G->vr_agt_player.ofs ();
	if (QI (QCPP_SNE (G->mapname, QS ("vrragtriggers"))))
	{
		qc::VR_AGT_Print (Str (QI (bi::sprintf (QS ("ragknock: NOT RUN on %s: map vrragtriggers"), G->mapname).bits ())));
		bi::cvar_set (QS ("vr_agrunt_test"), QS ("0"));
		return;
	}
	if (G->rk_step == 0.0f)
	{
		if ((G->rk_case == 0.0f) && (G->rk_trial == 0.0f))
		{
			G->rk_keep_chance = qbi::cvar_hget (G->cvarh_vr_knockdown_chance);
			G->rk_keep_class = qbi::cvar_hget (G->cvarh_vr_kdtrig_test_class);
			G->rk_keep_push = qbi::cvar_hget (G->cvarh_vr_kill_push);
			G->rk_timeouts = 0.0f;
			float j = 0.0f;
			while (frame.turn () && (j < qk::RK_CASES))
			{
				game::ref (G->rk_downs, j) = 0.0f;
				game::ref (G->rk_bodydowns, j) = 0.0f;
				game::ref (G->rk_staggers, j) = 0.0f;
				j = j + 1.0f;
			}
		}
		if (G->rk_case >= qk::RK_CASES)
		{
			qc::VR_KdTrig_TestClear ();
			bi::cvar_set (QS ("vr_knockdown_chance"), Str (QI (bi::ftos (G->rk_keep_chance).bits ())));
			bi::cvar_set (QS ("vr_kdtrig_test_class"), Str (QI (bi::ftos (G->rk_keep_class).bits ())));
			bi::cvar_set (QS ("vr_kill_push"), Str (QI (bi::ftos (G->rk_keep_push).bits ())));
			Ent (p).set (&qfields::flags, E (p)->flags - (float)((int)E (p)->flags & (int)qk::FL_NOTARGET));
			float n = qk::RK_TRIALS;
			I (OFS_RETURN) = qc::VR_RK_Name (0.0f).id ();
			bi::sprintf (QS ("%s: stands (%g of %g down, %g staggered)"), F (OFS_RETURN), G->rk_downs[0], n, G->rk_staggers[0]);
			qc::VR_AGT_Check (Str (QI (F (OFS_RETURN))), float (G->rk_downs[0] == 0.0f));
			I (OFS_RETURN) = qc::VR_RK_Name (1.0f).id ();
			bi::sprintf (QS ("%s: stands (%g of %g down, %g staggered)"), F (OFS_RETURN), G->rk_downs[1], n, G->rk_staggers[1]);
			qc::VR_AGT_Check (Str (QI (F (OFS_RETURN))), float (G->rk_downs[1] == 0.0f));
			I (OFS_RETURN) = qc::VR_RK_Name (2.0f).id ();
			bi::sprintf (QS ("%s: both down (the shoved %g, the one behind %g of %g)"),
			             F (OFS_RETURN),
			             G->rk_bodydowns[2],
			             G->rk_downs[2],
			             n);
			qc::VR_AGT_Check (Str (QI (F (OFS_RETURN))), float ((G->rk_bodydowns[2] == n) && (G->rk_downs[2] == n)));
			I (OFS_RETURN) = qc::VR_RK_Name (3.0f).id ();
			bi::sprintf (QS ("%s: down (%g of %g)"), F (OFS_RETURN), G->rk_downs[3], n);
			qc::VR_AGT_Check (Str (QI (F (OFS_RETURN))), float (G->rk_downs[3] == n));
			I (OFS_RETURN) = qc::VR_RK_Name (4.0f).id ();
			bi::sprintf (QS ("%s: not down (%g of %g down, %g staggered)"), F (OFS_RETURN), G->rk_downs[4], n, G->rk_staggers[4]);
			qc::VR_AGT_Check (Str (QI (F (OFS_RETURN))), float (G->rk_downs[4] == 0.0f));
			I (OFS_RETURN) = qc::VR_RK_Name (5.0f).id ();
			bi::sprintf (QS ("%s: down (%g of %g, at least %g)"), F (OFS_RETURN), G->rk_downs[5], n, n - 1.0f);
			qc::VR_AGT_Check (Str (QI (F (OFS_RETURN))), float (G->rk_downs[5] >= (n - 1.0f)));
			bi::sprintf (QS ("no trial timed out (%g)"), G->rk_timeouts);
			qc::VR_AGT_Check (Str (QI (F (OFS_RETURN))), float (G->rk_timeouts == 0.0f));
			// (another run starts over)
			G->rk_case = 0.0f;
			G->rk_trial = 0.0f;
			bi::cvar_set (QS ("vr_agrunt_test"), QS ("0"));
			return;
		}
		bi::cvar_set (QS ("vr_knockdown_chance"),
		              Str (G->rk_case == 2.0f ? QS ("100").id () : bi::ftos (G->rk_keep_chance).id ()));
		bi::cvar_set (QS ("vr_kill_push"), Str (G->rk_case == 1.0f ? QS ("0").id () : bi::ftos (G->rk_keep_push).id ()));
		Ent (p).set (&qfields::flags, (float)((int)E (p)->flags | (int)qk::FL_NOTARGET));
		qc::VR_AGPT_EmptyHand (Ent (p));
		qc::VR_KdTrig_TestClear ();
		glm::vec3 at = qc::VR_RK_Spot ();
		bi::cvar_set (QS ("vr_kdtrig_test_class"), Str (G->rk_case == 4.0f ? QS ("4").id () : QS ("0").id ()));
		G->rk_tgt = qc::VR_KdTrig_TestSpawn (Ent (p), at);
		bi::cvar_set (QS ("vr_kdtrig_test_class"), QS ("0"));
		// (facing north, towards the body)
		QSETF (G->rk_tgt, fld::angles_y, 734746, 90.0f);
		glm::vec3 off = glm::vec3 (0.0f, 128.0f, 0.0f);
		if ((G->rk_case == 0.0f) || (G->rk_case == 3.0f))
		{
			off = glm::vec3 (0.0f, 0.0f, 0.0f);
		}
		else if (G->rk_case == 1.0f)
		{
			off = glm::vec3 (40.0f, 0.0f, 0.0f);
		}
		else if (G->rk_case == 2.0f)
		{
			off = glm::vec3 (0.0f, 48.0f, 0.0f);
		}
		G->vr_kdt_spawn_grunt = 1.0f;
		G->rk_body = qc::VR_KdTrig_TestSpawn (Ent (p), E (G->rk_tgt)->origin + off);
		G->vr_kdt_spawn_grunt = 0.0f;
		if ((G->rk_case == 0.0f) || (G->rk_case == 3.0f))
		{
			// (it comes down on its head and stands there)
			bi::setorigin (G->rk_body, E (G->rk_tgt)->origin + glm::vec3 (0.0f, 0.0f, 72.0f));
			G->rk_body.set (&qfields::flags,
			                E (G->rk_body)->flags - (float)((int)E (G->rk_body)->flags & (int)qk::FL_ONGROUND));
		}
		// (facing south, the way it goes; beside it, facing away: it falls back onto it)
		QSETF (G->rk_body, fld::angles_y, 734790, G->rk_case == 1.0f ? 0.0f : 270.0f);
		glm::vec3 pat = E (G->rk_tgt)->origin + glm::vec3 (0.0f, 200.0f, 0.0f);
		if (G->rk_case == 1.0f)
		{
			pat = E (G->rk_body)->origin + glm::vec3 (64.0f, 0.0f, 0.0f);
		}
		else if (G->rk_case == 2.0f)
		{
			pat = E (G->rk_body)->origin + glm::vec3 (0.0f, 40.0f, 0.0f);
		}
		else if ((G->rk_case == 4.0f) || (G->rk_case == 5.0f))
		{
			pat = E (G->rk_body)->origin + glm::vec3 (-64.0f, 0.0f, 0.0f);
		}
		bi::setorigin (Ent (p), pat);
		Ent (p).set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
		G->rk_down = 0.0f;
		G->rk_bumped = 0.0f;
		G->rk_still = 0.0f;
		G->rk_t0 = G->time;
		G->rk_step = 1.0f;
		return;
	}
	int t = G->rk_tgt.ofs ();
	int b = G->rk_body.ofs ();
	// (their AI begun: the event)
	if (G->rk_step == 1.0f)
	{
		if (G->time < (G->rk_t0 + 0.600000024f))
		{
			return;
		}
		Ent (t).set (&qfields::vr_kdt_bump, 0.0f);
		Ent (t).set (&qfields::vr_kdt_fired, 0.0f);
		// (nothing in the trial kills it)
		Ent (t).set (&qfields::health, 1000.0f);
		if ((G->rk_case == 0.0f) || (G->rk_case == 3.0f))
		{
			if (!QI (qc::VR_Knockdown_Start (Ent (b))))
			{
				int t90 = qc::VR_RK_Name (G->rk_case).id ();
				qc::VR_AGT_Print (Str (
				    QI (bi::sprintf (QS ("ragknock: %s: the body above could not be knocked down"), QF (t90)).bits ())));
			}
			int t91 = qc::VR_RK_Name (G->rk_case).id ();
			qc::VR_AGT_Print (
			    Str (QI (bi::sprintf (QS ("ragknock: %s: the body at %.0f over the target's feet (its top %.0f)"),
			                          QF (t91),
			                          E (b)->origin.z - E (t)->origin.z,
			                          E (t)->absmax.z - E (t)->origin.z)
			                 .bits ())));
		}
		else if (G->rk_case == 2.0f)
		{
			const SelfScope selfScope {Ent (p)};
			G->vr_bash_exhaust_dmg = 0.0f;
			G->vr_bash_exhaust_push = 0.0f;
			float t92 = qc::VR_Shove_HandsPush (1.0f);
			qc::VR_Bash_Hit (Ent (b), E (b)->origin, glm::vec3 (0.0f, -1.0f, 0.0f), qk::QVR_HITKIND_SHOVE, -1.0f, 1.0f, t92);
		}
		else
		{
			qc::T_Damage (Ent (b), Ent (p), Ent (p), E (b)->health + 1.0f);
		}
		G->rk_t0 = G->time;
		G->rk_step = (G->rk_case == 3.0f) || (G->rk_case >= 4.0f) ? 2.0f : 3.0f;
		return;
	}
	// (3: the body up over its head; 4, 5: the corpse made, then flung at it)
	if (G->rk_step == 2.0f)
	{
		if (!bi::isragdoll (Ent (b)) || (G->rk_case >= 4.0f && G->time < (G->rk_t0 + 1.20000005f)))
		{
			if (G->time > (G->rk_t0 + 5.0f))
			{
				int t93 = qc::VR_RK_Name (G->rk_case).id ();
				qc::VR_AGT_Print (Str (QI (bi::sprintf (QS ("ragknock: %s: no ragdoll"), QF (t93)).bits ())));
				G->rk_step = 3.0f;
			}
			return;
		}
		if (G->rk_case == 3.0f)
		{
			bi::ragdollfling (Ent (b),
			                  glm::vec3 (0.0f, 0.0f, 1.0f) *
			                      qbi::sqrt ((2.0f * qbi::cvar_hget (G->cvarh_sv_gravity)) * 140.0f));
		}
		else
		{
			Ent (t).set (&qfields::vr_kdt_bump, 0.0f);
			glm::vec3 from = bi::ragdollpoint (Ent (b), 0.0f, glm::vec3 (0.0f, 0.0f, 0.0f), 1.0f);
			glm::vec3 to = (((E (t)->absmin + E (t)->absmax) * 0.5f) +
			                (glm::vec3 (0.0f, 0.0f, 1.0f) * (0.300000012f * (E (t)->absmax.z - E (t)->absmin.z)))) -
			               from;
			float flight = qbi::vlen (to) / 380.0f;
			bi::ragdollfling (Ent (b),
			                  (qbi::normalize (to) * 380.0f) +
			                      (glm::vec3 (0.0f, 0.0f, 1.0f) * ((0.5f * qbi::cvar_hget (G->cvarh_sv_gravity)) * flight)));
		}
		G->rk_t0 = G->time;
		G->rk_step = 3.0f;
		return;
	}
	if (E (t)->vr_kdt_bump == 2.0f || (E (t)->vr_knockdown == 1.0f && !E (t)->vr_kd_stagger))
	{
		G->rk_down = 1.0f;
	}
	G->rk_bumped = qbi::max_ (G->rk_bumped, E (t)->vr_kdt_bump);
	float stillNow = (bi::isragdoll (Ent (b)) || (E (b)->health <= 0.0f)) && qbi::vlen (E (b)->origin - G->rk_last) < 0.5f;
	G->rk_still = stillNow != 0.0f ? G->rk_still + 1.0f : 0.0f;
	G->rk_last = E (b)->origin;
	float bodyDown = E (b)->vr_knockdown == 1.0f && !E (b)->vr_kd_stagger;
	float settled = ((G->time > (G->rk_t0 + 0.5f)) && (G->rk_still >= 36.0f)) &&
	                (((G->rk_case != 2.0f) || bodyDown) || E (b)->vr_knockdown != 1.0f);
	float done = G->rk_down && float ((G->rk_down != 0.0f) && ((G->rk_case != 2.0f) || bodyDown));
	float timedout = G->time > (G->rk_t0 + 6.0f);
	if ((!done) && (!settled) && (!timedout))
	{
		return;
	}
	if ((timedout && (!done)) && (!settled))
	{
		G->rk_timeouts = G->rk_timeouts + 1.0f;
	}
	F (OFS_RETURN) = game::at (G->rk_downs, G->rk_case);
	game::ref (G->rk_downs, G->rk_case) = F (OFS_RETURN) + G->rk_down;
	float t0 = game::at (G->rk_bodydowns, G->rk_case) + bodyDown;
	game::ref (G->rk_bodydowns, G->rk_case) = t0;
	F (OFS_RETURN) = game::at (G->rk_staggers, G->rk_case);
	game::ref (G->rk_staggers, G->rk_case) = F (OFS_RETURN) + ((!G->rk_down) && (G->rk_bumped == 1.0f));
	int t94 = qc::VR_RK_Name (G->rk_case).id ();
	t0 = G->rk_trial + 1.0f;
	float t2 = QF (t94);
	int ternary_77532 = G->rk_down != 0.0f ? QS ("down").id ()
	                                       : (G->rk_bumped == 1.0f ? QS ("staggered").id () : QS ("stood").id ());
	int ternary_77535 = G->rk_case == 2.0f
	                        ? (bodyDown != 0.0f ? QS (", the shoved down").id () : QS (", the shoved up").id ())
	                        : QS ("").id ();
	qc::VR_AGT_Print (Str (QI (
	    bi::sprintf (QS ("ragknock: %s, trial %g: the target %s%s, %.2f s%s"),
	                 t2,
	                 t0,
	                 ternary_77532,
	                 ternary_77535,
	                 G->time - G->rk_t0,
	                 done || settled ? QS ("").id () : QS (" (timed out)").id ())
	        .bits ())));
	G->rk_trial = G->rk_trial + 1.0f;
	if (G->rk_trial >= qk::RK_TRIALS)
	{
		G->rk_trial = 0.0f;
		G->rk_case = G->rk_case + 1.0f;
	}
	G->rk_step = 0.0f;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).

#endif // QVR_TESTS
