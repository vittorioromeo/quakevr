// vr_ragthud_test.cpp -- the game code of QuakeC's vr_ragthud_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "decls/vr.h"
#include "decls/vr_armedgrunt.h"
#include "decls/vr_armedgrunt_play.h"
#include "decls/vr_melee.h"
#include "gview/vr_ragthud_test.h"
#include "game_fields.h"
#include "game_ent.h"

#ifdef QVR_TESTS

namespace
{
namespace g
{
constexpr int rth_times = 40677;
} // namespace g
namespace fld
{
constexpr int angles_y = 20;
} // namespace fld
namespace qb
{
} // namespace qb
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
constexpr game::StrImm bounds_check_failed_0_g_g {76598}; // "bounds check failed (0 <= %g < %g is false)\n"
constexpr game::StrImm bounds_check_failed_nl {76599}; // "bounds check failed\n"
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

// vr_ragthud_test.qc:22
void ArraySet_rth_times (float indexs___, float value___)
{
	QCPP_ENTERF (25112);
	// float rth_times[8];          // its last knocks' times (a ring)
	if (!(indexs___ < 0.0f))
	{
		if (!(indexs___ >= 8.0f))
		{
			if (indexs___ < 5.0f)
			{
				if (indexs___ < 1.0f)
				{
					G->rth_times[0] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 2.0f)
				{
					G->rth_times[1] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 3.0f)
				{
					G->rth_times[2] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 4.0f)
				{
					G->rth_times[3] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 5.0f)
			{
				G->rth_times[4] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 6.0f)
			{
				G->rth_times[5] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 7.0f)
			{
				G->rth_times[6] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 8.0f)
			{
				G->rth_times[7] = value___;
				QCPP_LEAVE ();
				return;
			}
		}
	}
	bi::error (qstr::bounds_check_failed_nl);
	QCPP_LEAVE ();
	return;
}

// vr_ragthud_test.qc:22
void ArrayGet_rth_times (float __indexg)
{
	QCPP_ENTERF (25113);
	// float rth_times[8];          // its last knocks' times (a ring)
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 5.0f)
		{
			if (__indexg < 1.0f)
			{
				QCPP_RETURNG (g::rth_times);
				return;
			}
			if (__indexg < 2.0f)
			{
				QCPP_RETURNG (g::rth_times + 1);
				return;
			}
			if (__indexg < 3.0f)
			{
				QCPP_RETURNG (g::rth_times + 2);
				return;
			}
			if (__indexg < 4.0f)
			{
				QCPP_RETURNG (g::rth_times + 3);
				return;
			}
		}
		if (__indexg < 5.0f)
		{
			QCPP_RETURNG (g::rth_times + 4);
			return;
		}
		if (__indexg < 6.0f)
		{
			QCPP_RETURNG (g::rth_times + 5);
			return;
		}
		if (__indexg < 7.0f)
		{
			QCPP_RETURNG (g::rth_times + 6);
			return;
		}
		if (__indexg < 8.0f)
		{
			QCPP_RETURNG (g::rth_times + 7);
			return;
		}
	}
	bi::error (bi::sprintf (qstr::bounds_check_failed_0_g_g, __indexg, 8.0f));
	QCPP_RETURNG (g::rth_times + 7);
	return;
}


// vr_ragthud_test.qc:27
void VR_RTH_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RTH_Frame);
	float ledge, off, dies, smashing, ternary, ternary_77509, k, slot, inSecond, i, ternary_77515, ternary_77516, back,
	    lying, timedout, fell, ternary_77531, i2, t0, t4;
	int p, g_, name, ternary_77522, ternary_77523, ternary_77524, ternary_77525, ending, ternary_77527, ternary_77528,
	    ternary_77529, ternary_77530;
	glm::vec3 at;
	// entity p = vr_agt_player;
	p = G->vr_agt_player.ofs ();
	// entity g = vr_agt_grunt;
	g_ = G->vr_agt_grunt.ofs ();
	// if(mapname != "vrclimb")
	if (QI (QCPP_SNE (G->mapname, qstr::vrclimb)))
	{
		// VR_AGT_Print(sprintf("ragdoll thuds: NOT RUN on %s: map vrclimb", mapname));
		qc::VR_AGT_Print (Str (QI (bi::sprintf (qstr::ragdoll_thuds_not_run_on_s, G->mapname).bits ())));
		// cvar_set("vr_agrunt_test", "0");
		bi::cvar_set (qstr::vr_agrunt_test, qstr::n0);
		// return;
		return;
	}
	// float ledge = rth_trial != 1 && rth_trial != 4;
	ledge = (G->rth_trial != 1.0f) && (G->rth_trial != 4.0f);
	// float off = rth_trial == 3 || rth_trial == 4;
	t4 = G->rth_trial == 4.0f;
	off = (G->rth_trial == 3.0f) || t4;
	// float dies = rth_trial == 2;
	dies = G->rth_trial == 2.0f;
	// float smashing = rth_trial == 5;
	smashing = G->rth_trial == 5.0f;
	// if(rth_step == 0)
	if (G->rth_step == 0.0f)
	{
		// if(rth_trial >= RTH_TRIALS)
		if (G->rth_trial >= G->QVR_HS_RIGHT_HIP_HOLSTER_)
		{
			// VR_AGPT_Clear();
			qc::VR_AGPT_Clear ();
			// p.flags = p.flags - (p.flags & FL_NOTARGET);
			t0 = E (p)->flags - (float)((int)E (p)->flags & (int)G->VR_HANDGUARD_MAIN_);
			Ent (p).set (&qfields::flags, t0);
			// cvar_set("vr_knockdown_chance", ftos(rth_keep_chance));
			bi::cvar_set (qstr::vr_knockdown_chance, Str (QI (bi::ftos (G->rth_keep_chance).bits ())));
			// localcmd(sprintf("tune vr_physsound_living %g\n", rth_keep_living)); // (a tuning constant: tune)
			bi::localcmd (bi::sprintf (qstr::tune_vr_physsound_living_g_nl, G->rth_keep_living));
			// rth_trial = 0; // (another run starts over)
			G->rth_trial = 0.0f;
			// cvar_set("vr_agrunt_test", "0");
			bi::cvar_set (qstr::vr_agrunt_test, qstr::n0);
			// return;
			return;
		}
		// if(rth_trial == 0)
		if (G->rth_trial == 0.0f)
		{
			// rth_keep_chance = cvar_hget(cvarh_vr_knockdown_chance);
			G->rth_keep_chance = qbi::cvar_hget (G->cvarh_vr_knockdown_chance);
			// rth_keep_living = cvar_hget(cvarh_vr_physsound_living);
			G->rth_keep_living = qbi::cvar_hget (G->cvarh_vr_physsound_living);
			// cvar_set("vr_knockdown_chance", "100");
			bi::cvar_set (qstr::vr_knockdown_chance, qstr::n100);
		}
		// localcmd(sprintf("tune vr_physsound_living %g\n", off ? 0 : rth_keep_living)); // (before the shove: the spawn's 0.4 s)
		if (off != 0.0f)
		{
			ternary = 0.0f;
		}
		else
		{
			ternary = G->rth_keep_living;
		}
		bi::localcmd (bi::sprintf (qstr::tune_vr_physsound_living_g_nl, ternary));
		// p.flags = p.flags | FL_NOTARGET;
		Ent (p).set (&qfields::flags, (float)((int)E (p)->flags | (int)G->VR_HANDGUARD_MAIN_));
		// VR_AGPT_EmptyHand(p);
		qc::VR_AGPT_EmptyHand (Ent (p));
		// VR_AGPT_Clear();
		qc::VR_AGPT_Clear ();
		// vector at = '0 0 0';
		at = glm::vec3 (0.0f, 0.0f, 0.0f);
		// at_x = RTH_LIP + (ledge ? 24 : 128);
		if (ledge != 0.0f)
		{
			ternary_77509 = 24.0f;
		}
		else
		{
			ternary_77509 = 128.0f;
		}
		at.x = G->HIT_NEAR_ + ternary_77509;
		// at_y = 240 + 60 * rth_trial; // (along the ledge)
		at.y = 240.0f + (60.0f * G->rth_trial);
		// at_z = RTH_TOP + 24;
		at.z = 72.0f;
		// setorigin(p, at + '48 0 0');
		bi::setorigin (Ent (p), at + glm::vec3 (48.0f, 0.0f, 0.0f));
		// p.velocity = '0 0 0';
		Ent (p).set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
		// vr_agt_grunt = g = VR_AGT_Spawn(WID_SHOTGUN, 40);
		I (OFS_RETURN) = qc::VR_AGT_Spawn (4.0f, 40.0f).ofs ();
		g_ = I (OFS_RETURN);
		G->vr_agt_grunt = Ent (I (OFS_RETURN));
		// setorigin(g, at);
		bi::setorigin (Ent (g_), at);
		// g.angles_y = 0; // (facing the shover)
		QSETF (g_, fld::angles_y, 734199, 0.0f);
		// rth_t0 = time;
		G->rth_t0 = G->time;
		// rth_step = 1;
		G->rth_step = 1.0f;
		// return;
		return;
	}
	// if(rth_step == 1)
	if (G->rth_step == 1.0f)
	{
		// if(!g.takedamage || time < rth_t0 + 0.4)
		t0 = !E (g_)->takedamage;
		if (!QI (t0))
		{
			t4 = G->time < (G->rth_t0 + 0.400000006f);
		}
		if (t0 || t4)
		{
			// return; // (started)
			return;
		}
		// if(g.vr_wp_pack)
		if (E (g_)->vr_wp_pack)
		{
			// remove(g.vr_wp_pack); // (as vr_ledgeshove_test.qc)
			bi::remove (E (g_)->vr_wp_pack);
			// g.vr_wp_pack = world;
			Ent (g_).set (&qfields::vr_wp_pack, G->world);
		}
		// g.health = 2000; // (the fall never kills it: alive all the way down)
		Ent (g_).set (&qfields::health, 2000.0f);
		// rth_z0 = g.origin_z;
		G->rth_z0 = E (g_)->origin.z;
		// rth_k0 = physsoundinfo(g, 0);
		G->rth_k0 = bi::physsoundinfo (Ent (g_), 0.0f);
		// rth_land = -1;
		G->rth_land = -1.0f;
		// rth_n = 0;
		G->rth_n = 0.0f;
		// rth_vol = 0;
		G->rth_vol = 0.0f;
		// rth_burst = 0;
		G->rth_burst = 0.0f;
		// rth_still = 0;
		G->rth_still = 0.0f;
		// rth_last = g.origin;
		G->rth_last = E (g_)->origin;
		// entity oldself = self;
		// self = p;
		{
			const SelfScope selfScope {Ent (p)};
			// vr_bash_exhaust_dmg = 0;
			G->vr_bash_exhaust_dmg = 0.0f;
			// vr_bash_exhaust_push = 0;
			G->vr_bash_exhaust_push = 0.0f;
			// if(ledge)
			if (ledge != 0.0f)
			{
				// VR_Bash_Hit(g, g.origin, '-1 0 0', QVR_HITKIND_SHOVE, -1, 1, VR_Shove_HandsPush(TRUE));
				F (OFS_RETURN) = qc::VR_Shove_HandsPush (G->TRUE_);
				qc::VR_Bash_Hit (Ent (g_),
				                 E (g_)->origin,
				                 glm::vec3 (-1.0f, 0.0f, 0.0f),
				                 G->QVR_HS_RIGHT_SHOULDER_HOLSTER_,
				                 -1.0f,
				                 1.0f,
				                 F (OFS_RETURN));
				// else if(!VR_Knockdown_Try(g, '1 0 0', QVR_HITKIND_SHOVE, -1, 1))
			}
			else
			{
				t0 = qc::VR_Knockdown_Try (Ent (g_), glm::vec3 (1.0f, 0.0f, 0.0f), G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, -1.0f, 1.0f);
				if (!QI (t0))
				{
					// VR_Knockdown_Start(g);
					qc::VR_Knockdown_Start (Ent (g_));
				}
				// self = oldself;
			}
		}
		// if(dies)
		if (dies != 0.0f)
		{
			// g.health = 1; // (its landing kills it: its death scream as it lands)
			Ent (g_).set (&qfields::health, 1.0f);
		}
		// if(smashing)
		if (smashing != 0.0f)
		{
			// g.vr_rsmash_next = time + 20; // (as if a strike of yours smashed it all the way: VR_RagSmash's cooldown)
			Ent (g_).set (&qfields::vr_rsmash_next, G->time + 20.0f);
		}
		// rth_t0 = time;
		G->rth_t0 = G->time;
		// rth_step = 2;
		G->rth_step = 2.0f;
		// return;
		return;
	}
	// float k = physsoundinfo(g, 0) - rth_k0;
	bi::physsoundinfo (Ent (g_), 0.0f);
	k = F (OFS_RETURN) - G->rth_k0;
	// if(k > rth_n)
	if (k > G->rth_n)
	{
		// rth_n = k;
		G->rth_n = k;
		// rth_vol = max(rth_vol, physsoundinfo(g, 2));
		bi::physsoundinfo (Ent (g_), 2.0f);
		G->rth_vol = qbi::max_ (G->rth_vol, F (OFS_RETURN));
		// float slot = rth_n - 8 * floor(rth_n / 8);
		t0 = 8.0f * qbi::floor (G->rth_n / 8.0f);
		slot = G->rth_n - t0;
		// rth_times[slot] = time;
		qc::ArraySet_rth_times (slot, G->time);
		// float inSecond = 0;
		inSecond = 0.0f;
		// float i = 0;
		i = 0.0f;
		// while(i < 8)
		for (;;)
		{
			frame.loop ();
			if (!(i < 8.0f))
				break;
			// inSecond = inSecond + ((rth_times[i] > 0 && time - rth_times[i] < 1) ? 1 : 0);
			t0 = (qc::ArrayGet_rth_times (i), F (OFS_RETURN)) > 0.0f;
			if (QI (t0))
			{
				qc::ArrayGet_rth_times (i);
				t4 = (G->time - F (OFS_RETURN)) < 1.0f;
			}
			if (t0 && t4)
			{
				ternary_77515 = 1.0f;
			}
			else
			{
				ternary_77515 = 0.0f;
			}
			inSecond = inSecond + ternary_77515;
			// i = i + 1;
			i = i + 1.0f;
		}
		// }
		// rth_burst = max(rth_burst, inSecond);
		G->rth_burst = qbi::max_ (G->rth_burst, inSecond);
		// if(rth_land < 0 && g.origin_z < rth_z0 - 64)
		t0 = G->rth_land < 0.0f;
		if (QI (t0))
		{
			t4 = E (g_)->origin.z < (G->rth_z0 - 64.0f);
		}
		if (t0 && t4)
		{
			// rth_land = rth_n;
			G->rth_land = G->rth_n;
		}
		// rth_still = vlen(g.origin - rth_last) < 0.5 ? rth_still + 1 : 0;
	}
	t0 = qbi::vlen (E (g_)->origin - G->rth_last) < 0.5f;
	if (QI (t0))
	{
		ternary_77516 = G->rth_still + 1.0f;
	}
	else
	{
		ternary_77516 = 0.0f;
	}
	G->rth_still = ternary_77516;
	// rth_last = g.origin;
	G->rth_last = E (g_)->origin;
	// float back = g.health > 0 && time > rth_t0 + 0.5 && g.vr_knockdown != 1;
	t0 = E (g_)->health > 0.0f;
	if (QI (t0))
	{
		t4 = G->time > (G->rth_t0 + 0.5f);
	}
	t0 = t0 && t4;
	if (QI (t0))
	{
		t4 = E (g_)->vr_knockdown != 1.0f;
	}
	back = t0 && t4;
	// float lying = !g.vr_kd_stagger && rth_still >= 72;
	lying = (!E (g_)->vr_kd_stagger) && (G->rth_still >= 72.0f);
	// float timedout = time > rth_t0 + 8;
	timedout = G->time > (G->rth_t0 + 8.0f);
	// if(!back && !lying && !timedout)
	t0 = (!back) && (!lying);
	if (t0 && (!timedout))
	{
		// return;
		return;
	}
	// float fell = g.origin_z < rth_z0 - 150;
	fell = E (g_)->origin.z < (G->rth_z0 - 150.0f);
	// string name = ledge ? "off the ledge" : "the flat knockdown";
	if (ledge != 0.0f)
	{
		ternary_77522 = qstr::off_the_ledge.id ();
	}
	else
	{
		ternary_77522 = qstr::the_flat_knockdown.id ();
	}
	name = ternary_77522;
	// name = dies ? strcat(name, ", killed by its landing") : off ? strcat(name, ", Living Bodies 0") :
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
			// smashing ? strcat(name, ", its smash sounding") : name;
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
	// string ending = back ? "back up" : lying ? "lying still" : "timed out";
	if (back != 0.0f)
	{
		ternary_77527 = qstr::back_up.id ();
	}
	else
	{
		if (lying != 0.0f)
		{
			ternary_77528 = qstr::lying_still.id ();
		}
		else
		{
			ternary_77528 = qstr::timed_out.id ();
		}
		ternary_77527 = ternary_77528;
	}
	ending = ternary_77527;
	// rth_burst, ending, g.health > 0 ? "alive" : "dead"));
	if (E (g_)->health > 0.0f)
	{
		ternary_77529 = qstr::alive.id ();
	}
	else
	{
		ternary_77529 = qstr::dead.id ();
	}
	qc::VR_AGT_Print (Str (QI (
	    bi::sprintf (qstr::s_g_knocks_the_loudest_2f, name, G->rth_n, G->rth_vol, G->rth_burst, ending, ternary_77529).bits ())));
	// if(off)
	if (off != 0.0f)
	{
		// VR_AGT_Check(sprintf("%s: Living Bodies 0, no knocks (%g)", ledge ? "the ledge" : "the flat", rth_n), rth_n == 0);
		if (ledge != 0.0f)
		{
			ternary_77530 = qstr::the_ledge.id ();
		}
		else
		{
			ternary_77530 = qstr::the_flat.id ();
		}
		bi::sprintf (qstr::s_living_bodies_0_no_knocks, ternary_77530, G->rth_n);
		qc::VR_AGT_Check (Str (QI (F (OFS_RETURN))), float (G->rth_n == 0.0f));
		// else if(smashing)
	}
	else if (smashing != 0.0f)
	{
		// VR_AGT_Check(sprintf("the ledge, its smash sounding: no knock on top (%g)", rth_n), rth_n == 0 && fell);
		bi::sprintf (qstr::the_ledge_its_smash_sounding_no, G->rth_n);
		qc::VR_AGT_Check (Str (QI (F (OFS_RETURN))), float ((G->rth_n == 0.0f) && fell));
		// else if(ledge)
	}
	else if (ledge != 0.0f)
	{
		// VR_AGT_Check("off the ledge: it fell into the trench", fell);
		qc::VR_AGT_Check (qstr::off_the_ledge_it_fell_into, fell);
		// if(dies)
		if (dies != 0.0f)
		{
			// VR_AGT_Check("off the ledge: its landing killed it", g.health <= 0);
			qc::VR_AGT_Check (qstr::off_the_ledge_its_landing_killed, float (E (g_)->health <= 0.0f));
		}
		// rth_land < 0 ? 0 : rth_n - rth_land + 1, rth_n), rth_land > 0);
		if (G->rth_land < 0.0f)
		{
			ternary_77531 = 0.0f;
		}
		else
		{
			ternary_77531 = (G->rth_n - G->rth_land) + 1.0f;
		}
		bi::sprintf (qstr::off_the_ledge_it_knocked_as, ternary_77531, G->rth_n);
		qc::VR_AGT_Check (Str (QI (F (OFS_RETURN))), float (G->rth_land > 0.0f));
		// VR_AGT_Check(sprintf("off the ledge: no rattle (%g in a second, at most %g)", rth_burst, RTH_MOST), rth_burst <= RTH_MOST);
		bi::sprintf (qstr::off_the_ledge_no_rattle_g, G->rth_burst, G->AID_LAVA_NAILS_);
		qc::VR_AGT_Check (Str (QI (F (OFS_RETURN))), float (G->rth_burst <= G->AID_LAVA_NAILS_));
		// else
		// VR_AGT_Check(sprintf("the flat knockdown: it knocked (%g)", rth_n), rth_n > 0);
	}
	else
	{
		bi::sprintf (qstr::the_flat_knockdown_it_knocked_g, G->rth_n);
		qc::VR_AGT_Check (Str (QI (F (OFS_RETURN))), float (G->rth_n > 0.0f));
		// VR_AGT_Check(sprintf("the flat knockdown: no rattle (%g in a second, at most %g)", rth_burst, RTH_MOST), rth_burst <= RTH_MOST);
		bi::sprintf (qstr::the_flat_knockdown_no_rattle_g, G->rth_burst, G->AID_LAVA_NAILS_);
		qc::VR_AGT_Check (Str (QI (F (OFS_RETURN))), float (G->rth_burst <= G->AID_LAVA_NAILS_));
		// float i2 = 0;
	}
	i2 = 0.0f;
	// while(i2 < 8)
	for (;;)
	{
		frame.loop ();
		if (!(i2 < 8.0f))
			break;
		// rth_times[i2] = 0;
		qc::ArraySet_rth_times (i2, 0.0f);
		// i2 = i2 + 1;
		i2 = i2 + 1.0f;
	}
	// }
	// VR_AGPT_Clear();
	qc::VR_AGPT_Clear ();
	// rth_trial = rth_trial + 1;
	G->rth_trial = G->rth_trial + 1.0f;
	// rth_step = 0;
	G->rth_step = 0.0f;
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ArraySet_rth_times ()
{
	float* const qg = qcvm->globals;
	qc::ArraySet_rth_times (F (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void ArrayGet_rth_times ()
{
	float* const qg = qcvm->globals;
	qc::ArrayGet_rth_times (F (OFS_PARM0));
}
void VR_RTH_Frame ()
{
	float* const qg = qcvm->globals;
	qc::VR_RTH_Frame ();
	QCPP_DONEG ();
}
} // namespace qct

#endif // QVR_TESTS
