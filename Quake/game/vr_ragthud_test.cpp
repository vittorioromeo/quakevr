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
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm alive {56219}; // "alive"
constexpr game::StrImm back_up {73580}; // "back up"
constexpr game::StrImm dead {54776}; // "dead"
constexpr game::StrImm its_smash_sounding {73579}; // ", its smash sounding"
constexpr game::StrImm killed_by_its_landing {73577}; // ", killed by its landing"
constexpr game::StrImm living_bodies_0 {73578}; // ", Living Bodies 0"
constexpr game::StrImm lying_still {73581}; // "lying still"
constexpr game::StrImm n0 {53525}; // "0"
constexpr game::StrImm n100 {61166}; // "100"
constexpr game::StrImm off_the_ledge {73575}; // "off the ledge"
constexpr game::StrImm off_the_ledge_it_fell_into {73587}; // "off the ledge: it fell into the trench"
constexpr game::StrImm off_the_ledge_it_knocked_as {73589}; // "off the ledge: it knocked as it landed (%g of %g knocks b..."
constexpr game::StrImm off_the_ledge_its_landing_killed {73588}; // "off the ledge: its landing killed it"
constexpr game::StrImm off_the_ledge_no_rattle_g {73590}; // "off the ledge: no rattle (%g in a second, at most %g)"
constexpr game::StrImm ragdoll_thuds_not_run_on_s {73571}; // "ragdoll thuds: NOT RUN on %s: map vrclimb"
constexpr game::StrImm s_g_knocks_the_loudest_2f {73582}; // "%s: %g knocks (the loudest %.2f), %g in its busiest secon..."
constexpr game::StrImm s_living_bodies_0_no_knocks {73583}; // "%s: Living Bodies 0, no knocks (%g)"
constexpr game::StrImm the_flat {73585}; // "the flat"
constexpr game::StrImm the_flat_knockdown {73576}; // "the flat knockdown"
constexpr game::StrImm the_flat_knockdown_it_knocked_g {73591}; // "the flat knockdown: it knocked (%g)"
constexpr game::StrImm the_flat_knockdown_no_rattle_g {73592}; // "the flat knockdown: no rattle (%g in a second, at most %g)"
constexpr game::StrImm the_ledge {73584}; // "the ledge"
constexpr game::StrImm the_ledge_its_smash_sounding_no {73586}; // "the ledge, its smash sounding: no knock on top (%g)"
constexpr game::StrImm timed_out {60373}; // "timed out"
constexpr game::StrImm tune_vr_physsound_living_g_nl {73572}; // "tune vr_physsound_living %g\n"
constexpr game::StrImm vr_agrunt_test {51441}; // "vr_agrunt_test"
constexpr game::StrImm vr_knockdown_chance {52554}; // "vr_knockdown_chance"
constexpr game::StrImm vrclimb {73521}; // "vrclimb"
} // namespace qstr
using game::Ent;
using game::FnFrame;
using game::SelfScope;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{


// vr_ragthud_test.qc:27
void VR_RTH_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RTH_Frame);
	float t0, t4;
	int ternary_77523, ternary_77524, ternary_77525;
	int p = G->vr_agt_player.ofs ();
	int g_ = G->vr_agt_grunt.ofs ();
	if (QI (QCPP_SNE (G->mapname, qstr::vrclimb)))
	{
		qc::VR_AGT_Print (Str (QI (bi::sprintf (qstr::ragdoll_thuds_not_run_on_s, G->mapname).bits ())));
		bi::cvar_set (qstr::vr_agrunt_test, qstr::n0);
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
			bi::cvar_set (qstr::vr_knockdown_chance, Str (QI (bi::ftos (G->rth_keep_chance).bits ())));
			// (a tuning constant: tune)
			bi::localcmd (bi::sprintf (qstr::tune_vr_physsound_living_g_nl, G->rth_keep_living));
			// (another run starts over)
			G->rth_trial = 0.0f;
			bi::cvar_set (qstr::vr_agrunt_test, qstr::n0);
			return;
		}
		if (G->rth_trial == 0.0f)
		{
			G->rth_keep_chance = qbi::cvar_hget (G->cvarh_vr_knockdown_chance);
			G->rth_keep_living = qbi::cvar_hget (G->cvarh_vr_physsound_living);
			bi::cvar_set (qstr::vr_knockdown_chance, qstr::n100);
		}
		// (before the shove: the spawn's 0.4 s)
		bi::localcmd (bi::sprintf (qstr::tune_vr_physsound_living_g_nl, off != 0.0f ? 0.0f : G->rth_keep_living));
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
	int name = ledge != 0.0f ? qstr::off_the_ledge.id () : qstr::the_flat_knockdown.id ();
	if (dies != 0.0f)
	{
		t0 = bi::strcat (Str (name), qstr::killed_by_its_landing).bits ();
		ternary_77523 = QI (t0);
	}
	else
	{
		if (off != 0.0f)
		{
			t0 = bi::strcat (Str (name), qstr::living_bodies_0).bits ();
			ternary_77524 = QI (t0);
		}
		else
		{
			if (smashing != 0.0f)
			{
				t0 = bi::strcat (Str (name), qstr::its_smash_sounding).bits ();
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
	int ending = back != 0.0f ? qstr::back_up.id () : (lying != 0.0f ? qstr::lying_still.id () : qstr::timed_out.id ());
	qc::VR_AGT_Print (Str (QI (
	    bi::sprintf (qstr::s_g_knocks_the_loudest_2f,
	                 name,
	                 G->rth_n,
	                 G->rth_vol,
	                 G->rth_burst,
	                 ending,
	                 E (g_)->health > 0.0f ? qstr::alive.id () : qstr::dead.id ())
	        .bits ())));
	if (off != 0.0f)
	{
		bi::sprintf (qstr::s_living_bodies_0_no_knocks, ledge != 0.0f ? qstr::the_ledge.id () : qstr::the_flat.id (), G->rth_n);
		qc::VR_AGT_Check (Str (QI (F (OFS_RETURN))), float (G->rth_n == 0.0f));
	}
	else if (smashing != 0.0f)
	{
		bi::sprintf (qstr::the_ledge_its_smash_sounding_no, G->rth_n);
		qc::VR_AGT_Check (Str (QI (F (OFS_RETURN))), float ((G->rth_n == 0.0f) && fell));
	}
	else if (ledge != 0.0f)
	{
		qc::VR_AGT_Check (qstr::off_the_ledge_it_fell_into, fell);
		if (dies != 0.0f)
		{
			qc::VR_AGT_Check (qstr::off_the_ledge_its_landing_killed, float (E (g_)->health <= 0.0f));
		}
		bi::sprintf (qstr::off_the_ledge_it_knocked_as, G->rth_land < 0.0f ? 0.0f : (G->rth_n - G->rth_land) + 1.0f, G->rth_n);
		qc::VR_AGT_Check (Str (QI (F (OFS_RETURN))), float (G->rth_land > 0.0f));
		bi::sprintf (qstr::off_the_ledge_no_rattle_g, G->rth_burst, qk::RTH_MOST);
		qc::VR_AGT_Check (Str (QI (F (OFS_RETURN))), float (G->rth_burst <= qk::RTH_MOST));
	}
	else
	{
		bi::sprintf (qstr::the_flat_knockdown_it_knocked_g, G->rth_n);
		qc::VR_AGT_Check (Str (QI (F (OFS_RETURN))), float (G->rth_n > 0.0f));
		bi::sprintf (qstr::the_flat_knockdown_no_rattle_g, G->rth_burst, qk::RTH_MOST);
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
