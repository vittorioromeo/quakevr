// vr_ragthud_test.cpp -- the game code of QuakeC's vr_ragthud_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/vr.h"
#include "decls/vr_armedgrunt.h"
#include "decls/vr_armedgrunt_play.h"
#include "decls/vr_melee.h"
#include "gview/vr_ragthud_test.h"
#include "game_fields.h"
#include "game_ent.h"
#include "vr/vr_weapon_ids.h"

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
constexpr int VR_RTH_Frame = 21160;
} // namespace fnum
using game::Ent;
using game::SelfScope;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{


// vr_ragthud_test.qc:27
void VR_RTH_Frame ()
{
	QCPP_FN (VR_RTH_Frame);
	float t0, t4;
	int ternary_77523, ternary_77524, ternary_77525;
	int p = G->vr_agt_player.ofs ();
	int g_ = G->vr_agt_grunt.ofs ();
	if (QI (QCPP_SNE (G->mapname, QS ("vrclimb"))))
	{
		qc::VR_AGT_Print (Str (QI (bi::sprintf (QS ("ragdoll thuds: NOT RUN on %s: map vrclimb"), G->mapname).bits ())));
		bi::cvar_set (QS ("vr_agrunt_test"), QS ("0"));
		return;
	}
	float ledge = (G->rth_trial != 1.0f) && (G->rth_trial != 4.0f);
	float off = (G->rth_trial == 3.0f) || float (G->rth_trial == 4.0f);
	float dies = G->rth_trial == 2.0f;
	float smashing = G->rth_trial == 5.0f;
	if (G->rth_step == 0.0f)
	{
		if (G->rth_trial >= qk::RTH_TRIALS)
		{
			qc::VR_AGPT_Clear ();
			Ent (p).set (&qfields::flags, E (p)->flags - (float)((int)E (p)->flags & (int)qk::FL_NOTARGET));
			bi::cvar_set (QS ("vr_knockdown_chance"), Str (QI (bi::ftos (G->rth_keep_chance).bits ())));
			// (a tuning constant: tune)
			bi::localcmd (bi::sprintf (QS ("tune vr_physsound_living %g\n"), G->rth_keep_living));
			// (another run starts over)
			G->rth_trial = 0.0f;
			bi::cvar_set (QS ("vr_agrunt_test"), QS ("0"));
			return;
		}
		if (G->rth_trial == 0.0f)
		{
			G->rth_keep_chance = qbi::cvar_hget (G->cvarh_vr_knockdown_chance);
			G->rth_keep_living = qbi::cvar_hget (G->cvarh_vr_physsound_living);
			bi::cvar_set (QS ("vr_knockdown_chance"), QS ("100"));
		}
		// (before the shove: the spawn's 0.4 s)
		bi::localcmd (bi::sprintf (QS ("tune vr_physsound_living %g\n"), off != 0.0f ? 0.0f : G->rth_keep_living));
		Ent (p).set (&qfields::flags, (float)((int)E (p)->flags | (int)qk::FL_NOTARGET));
		qc::VR_AGPT_EmptyHand (Ent (p));
		qc::VR_AGPT_Clear ();
		glm::vec3 at = glm::vec3 (0.0f, 0.0f, 0.0f);
		at.x = qk::RTH_LIP + (ledge != 0.0f ? 24.0f : 128.0f);
		// (along the ledge)
		at.y = 240.0f + (60.0f * G->rth_trial);
		// at_z = RTH_TOP + 24;
		at.z = 72.0f;
		bi::setorigin (Ent (p), at + glm::vec3 (48.0f, 0.0f, 0.0f));
		Ent (p).set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
		int t90 = qc::VR_AGT_Spawn (WID_SHOTGUN, 40.0f).ofs ();
		g_ = t90;
		G->vr_agt_grunt = Ent (t90);
		bi::setorigin (Ent (g_), at);
		// (facing the shover)
		QSETF (g_, fld::angles_y, 734199, 0.0f);
		G->rth_t0 = G->time;
		G->rth_step = 1.0f;
		return;
	}
	if (G->rth_step == 1.0f)
	{
		if (!E (g_)->takedamage || (G->time < (G->rth_t0 + 0.400000006f)))
		{
			// (started)
			return;
		}
		if (E (g_)->vr_wp_pack)
		{
			// (as vr_ledgeshove_test.qc)
			bi::remove (E (g_)->vr_wp_pack);
			Ent (g_).set (&qfields::vr_wp_pack, G->world);
		}
		// (the fall never kills it: alive all the way down)
		Ent (g_).set (&qfields::health, 2000.0f);
		G->rth_z0 = E (g_)->origin.z;
		G->rth_k0 = bi::physsoundinfo (Ent (g_), 0.0f);
		G->rth_land = -1.0f;
		G->rth_n = 0.0f;
		G->rth_vol = 0.0f;
		G->rth_burst = 0.0f;
		G->rth_still = 0.0f;
		G->rth_last = E (g_)->origin;
		{
			const SelfScope selfScope {Ent (p)};
			G->vr_bash_exhaust_dmg = 0.0f;
			G->vr_bash_exhaust_push = 0.0f;
			if (ledge != 0.0f)
			{
				float t91 = qc::VR_Shove_HandsPush (1.0f);
				qc::VR_Bash_Hit (Ent (g_), E (g_)->origin, glm::vec3 (-1.0f, 0.0f, 0.0f), qk::QVR_HITKIND_SHOVE, -1.0f, 1.0f, t91);
			}
			else
			{
				if (!QI (qc::VR_Knockdown_Try (Ent (g_), glm::vec3 (1.0f, 0.0f, 0.0f), qk::QVR_HITKIND_SHOVE, -1.0f, 1.0f)))
				{
					qc::VR_Knockdown_Start (Ent (g_));
				}
			}
		}
		if (dies != 0.0f)
		{
			// (its landing kills it: its death scream as it lands)
			Ent (g_).set (&qfields::health, 1.0f);
		}
		if (smashing != 0.0f)
		{
			// (as if a strike of yours smashed it all the way: VR_RagSmash's cooldown)
			Ent (g_).set (&qfields::vr_rsmash_next, G->time + 20.0f);
		}
		G->rth_t0 = G->time;
		G->rth_step = 2.0f;
		return;
	}
	bi::physsoundinfo (Ent (g_), 0.0f);
	float k = F (OFS_RETURN) - G->rth_k0;
	if (k > G->rth_n)
	{
		G->rth_n = k;
		bi::physsoundinfo (Ent (g_), 2.0f);
		G->rth_vol = qbi::max_ (G->rth_vol, F (OFS_RETURN));
		float slot = G->rth_n - (8.0f * qbi::floor (G->rth_n / 8.0f));
		game::ref (G->rth_times, slot) = G->time;
		float inSecond = 0.0f;
		float i = 0.0f;
		while (frame.turn () && (i < 8.0f))
		{
			t0 = game::at (G->rth_times, i) > 0.0f;
			if (QI (t0))
			{
				t4 = (G->time - game::at (G->rth_times, i)) < 1.0f;
			}
			inSecond = inSecond + (t0 && t4 ? 1.0f : 0.0f);
			i = i + 1.0f;
		}
		G->rth_burst = qbi::max_ (G->rth_burst, inSecond);
		if ((G->rth_land < 0.0f) && (E (g_)->origin.z < (G->rth_z0 - 64.0f)))
		{
			G->rth_land = G->rth_n;
		}
	}
	G->rth_still = qbi::vlen (E (g_)->origin - G->rth_last) < 0.5f ? G->rth_still + 1.0f : 0.0f;
	G->rth_last = E (g_)->origin;
	float back = (E (g_)->health > 0.0f) && (G->time > (G->rth_t0 + 0.5f)) && (E (g_)->vr_knockdown != 1.0f);
	float lying = (!E (g_)->vr_kd_stagger) && (G->rth_still >= 72.0f);
	float timedout = G->time > (G->rth_t0 + 8.0f);
	if ((!back) && (!lying) && (!timedout))
	{
		return;
	}
	float fell = E (g_)->origin.z < (G->rth_z0 - 150.0f);
	int name = ledge != 0.0f ? QS ("off the ledge").id () : QS ("the flat knockdown").id ();
	if (dies != 0.0f)
	{
		t0 = bi::strcat (Str (name), QS (", killed by its landing")).bits ();
		ternary_77523 = QI (t0);
	}
	else
	{
		if (off != 0.0f)
		{
			t0 = bi::strcat (Str (name), QS (", Living Bodies 0")).bits ();
			ternary_77524 = QI (t0);
		}
		else
		{
			if (smashing != 0.0f)
			{
				t0 = bi::strcat (Str (name), QS (", its smash sounding")).bits ();
				ternary_77525 = QI (t0);
			}
			else
			{
				ternary_77525 = name;
			}
			ternary_77524 = ternary_77525;
		}
		ternary_77523 = ternary_77524;
	}
	name = ternary_77523;
	int ending = back != 0.0f ? QS ("back up").id () : (lying != 0.0f ? QS ("lying still").id () : QS ("timed out").id ());
	qc::VR_AGT_Print (Str (QI (
	    bi::sprintf (QS ("%s: %g knocks (the loudest %.2f), %g in its busiest second, %s, %s"),
	                 name,
	                 G->rth_n,
	                 G->rth_vol,
	                 G->rth_burst,
	                 ending,
	                 E (g_)->health > 0.0f ? QS ("alive").id () : QS ("dead").id ())
	        .bits ())));
	if (off != 0.0f)
	{
		bi::sprintf (QS ("%s: Living Bodies 0, no knocks (%g)"),
		             ledge != 0.0f ? QS ("the ledge").id () : QS ("the flat").id (),
		             G->rth_n);
		qc::VR_AGT_Check (Str (QI (F (OFS_RETURN))), float (G->rth_n == 0.0f));
	}
	else if (smashing != 0.0f)
	{
		bi::sprintf (QS ("the ledge, its smash sounding: no knock on top (%g)"), G->rth_n);
		qc::VR_AGT_Check (Str (QI (F (OFS_RETURN))), float ((G->rth_n == 0.0f) && fell));
	}
	else if (ledge != 0.0f)
	{
		qc::VR_AGT_Check (QS ("off the ledge: it fell into the trench"), fell);
		if (dies != 0.0f)
		{
			qc::VR_AGT_Check (QS ("off the ledge: its landing killed it"), float (E (g_)->health <= 0.0f));
		}
		bi::sprintf (QS ("off the ledge: it knocked as it landed (%g of %g knocks below the top)"),
		             G->rth_land < 0.0f ? 0.0f : (G->rth_n - G->rth_land) + 1.0f,
		             G->rth_n);
		qc::VR_AGT_Check (Str (QI (F (OFS_RETURN))), float (G->rth_land > 0.0f));
		bi::sprintf (QS ("off the ledge: no rattle (%g in a second, at most %g)"), G->rth_burst, qk::RTH_MOST);
		qc::VR_AGT_Check (Str (QI (F (OFS_RETURN))), float (G->rth_burst <= qk::RTH_MOST));
	}
	else
	{
		bi::sprintf (QS ("the flat knockdown: it knocked (%g)"), G->rth_n);
		qc::VR_AGT_Check (Str (QI (F (OFS_RETURN))), float (G->rth_n > 0.0f));
		bi::sprintf (QS ("the flat knockdown: no rattle (%g in a second, at most %g)"), G->rth_burst, qk::RTH_MOST);
		qc::VR_AGT_Check (Str (QI (F (OFS_RETURN))), float (G->rth_burst <= qk::RTH_MOST));
	}
	float i2 = 0.0f;
	while (frame.turn () && (i2 < 8.0f))
	{
		game::ref (G->rth_times, i2) = 0.0f;
		i2 = i2 + 1.0f;
	}
	qc::VR_AGPT_Clear ();
	G->rth_trial = G->rth_trial + 1.0f;
	G->rth_step = 0.0f;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).

#endif // QVR_TESTS
