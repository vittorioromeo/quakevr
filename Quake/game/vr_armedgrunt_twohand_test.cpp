// vr_armedgrunt_twohand_test.cpp -- the game code of QuakeC's vr_armedgrunt_twohand_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/vr_armedgrunt.h"
#include "decls/base.h"
#include "decls/vr.h"
#include "decls/vr_armedgrunt_play.h"
#include "decls/vr_melee.h"
#include "gview/vr_armedgrunt_twohand_test.h"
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
constexpr int VR_AG2_Print = 20987;
constexpr int VR_AG2_Pull = 20988;
constexpr int VR_AG2_Fresh = 20989;
constexpr int VR_AG2_OffStrike = 20990;
constexpr int VR_AG2_Frame = 20991;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm agtwo_s_nl {72957}; // "agtwo: %s\n"
constexpr game::StrImm kept {72802}; // "kept"
constexpr game::StrImm knocked_down {58549}; // "knocked down"
constexpr game::StrImm main {53500}; // "main"
constexpr game::StrImm n0 {53525}; // "0"
constexpr game::StrImm n0_5 {58905}; // "0.5"
constexpr game::StrImm n0f_n_s_progress_2f_the {72968}; // "    %.0f N s, progress %.2f; the off hand: joint %.0f, st..."
constexpr game::StrImm n1 {54853}; // "1"
constexpr game::StrImm nothing {54842}; // "nothing"
constexpr game::StrImm off_placed_last {72972}; // "off (placed last)"
constexpr game::StrImm s_it_got_up_mid_tug {72975}; // "%s it got up mid-tug, the tug went on standing (standing ..."
constexpr game::StrImm s_one_hand_s_2f_s {72974}; // "%s one hand's %.2f s:"
constexpr game::StrImm s_within_2_s {72976}; // "%s within 2 s:"
constexpr game::StrImm staggering {59348}; // "staggering"
constexpr game::StrImm struck {58187}; // "struck"
constexpr game::StrImm torn_away {71818}; // "torn away"
constexpr game::StrImm tug_g_knockdown_g_stagger_g {72969}; // "    tug %g, knockdown %g stagger %g, hand to grunt %.1f (..."
constexpr game::StrImm two_1_the_hand_placed_first {72973}; // "two 1: the hand placed first (main) left empty: %s:"
constexpr game::StrImm two_2_the_other_fist_at {72964}; // "two 2: the other fist at 2 m/s %s, 3.5 m/s %s (%s): your ..."
constexpr game::StrImm two_3_the_main_hand_let {72978}; // "two 3: the main hand let go: tug %g on hand %g, second ha..."
constexpr game::StrImm two_3_the_off_hand_let {72977}; // "two 3: the off hand let go: tug %g on hand %g, second han..."
constexpr game::StrImm two_g_at_1f_s_0f {72967}; // "two %g at %.1f s: %.0f N (joint %.0f, stretch %.0f), held..."
constexpr game::StrImm two_g_begun_tug_g_second {72961}; // "two %g: begun: tug %g, second hand %g:"
constexpr game::StrImm two_g_downed_tug_g_its {72966}; // "two %g: downed: tug %g, its arm's pull on the still hold ..."
constexpr game::StrImm two_g_downed_your_pull_moved {72970}; // "two %g: downed: your pull moved its weapon %.1f units (ov..."
constexpr game::StrImm two_g_held_still_0_4 {72965}; // "two %g: held still 0.4 s: tug %g, it holds %s:"
constexpr game::StrImm two_g_held_still_kept_s {72963}; // "two %g: held still: kept: %s:"
constexpr game::StrImm two_g_pulled_at_1f_m {72971}; // "two %g: pulled at %.1f m/s: %s after %.2f s (peak %.0f N)..."
constexpr game::StrImm two_g_s_grabbed_not_at {72962}; // "two %g: %s grabbed: not at once: tug %g (eased %g), it ho..."
constexpr game::StrImm vr_agrunt_disarm_yank {51267}; // "vr_agrunt_disarm_yank"
constexpr game::StrImm vr_agrunt_fall_drop {51272}; // "vr_agrunt_fall_drop"
constexpr game::StrImm vr_agrunt_test {51441}; // "vr_agrunt_test"
constexpr game::StrImm vr_agrunt_tug_downed_scale {51457}; // "vr_agrunt_tug_downed_scale"
constexpr game::StrImm vr_mock_hand_lift {52686}; // "vr_mock_hand_lift"
constexpr game::StrImm vr_mock_hand_pull {52687}; // "vr_mock_hand_pull"
constexpr game::StrImm vr_mock_hand_pull_off {72958}; // "vr_mock_hand_pull_off"
constexpr game::StrImm vr_mock_hand_to_main_agweapon {72959}; // "vr_mock_hand_to main agweapon 0.5\n"
constexpr game::StrImm vr_mock_hand_to_off_agweapon {72960}; // "vr_mock_hand_to off agweapon 0.85\n"
constexpr game::StrImm won {71804}; // "won"
} // namespace qstr
using game::Ent;
using game::FnFrame;
using game::SelfScope;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// vr_armedgrunt_twohand_test.qc:34
void VR_AG2_Print (Str s)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG2_Print);
	// void(string s) VR_AG2_Print = { bprint(sprintf("agtwo: %s\n", s)); };
	bi::bprint (bi::sprintf (qstr::agtwo_s_nl, s));
}

// vr_armedgrunt_twohand_test.qc:38
void VR_AG2_Pull (float m, float o)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG2_Pull);
	// cvar_set("vr_mock_hand_pull", ftos(m));
	bi::cvar_set (qstr::vr_mock_hand_pull, Str (QI (bi::ftos (m).bits ())));
	// cvar_set("vr_mock_hand_pull_off", ftos(o));
	bi::cvar_set (qstr::vr_mock_hand_pull_off, Str (QI (bi::ftos (o).bits ())));
	// };
}

// vr_armedgrunt_twohand_test.qc:45
void VR_AG2_Fresh ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG2_Fresh);
	float ternary;
	int p;
	// entity p = vr_agt_player;
	p = G->vr_agt_player.ofs ();
	// VR_AGPT_Clear();
	qc::VR_AGPT_Clear ();
	// VR_AGPT_EmptyHand(p);
	qc::VR_AGPT_EmptyHand (Ent (p));
	// p.weapon2 = WID_FIST;
	Ent (p).set (&qfields::weapon2, 0.0f);
	// VR_AG2_Pull(0, 0);
	qc::VR_AG2_Pull (0.0f, 0.0f);
	// cvar_set("vr_mock_hand_lift", "0");
	bi::cvar_set (qstr::vr_mock_hand_lift, qstr::n0);
	// if(vr_ag2_phase == 0)
	if (G->vr_ag2_phase == 0.0f)
	{
		// vr_ag2_start = p.origin;
		G->vr_ag2_start = E (p)->origin;
		// else
		// setorigin(p, vr_ag2_start);
	}
	else
	{
		bi::setorigin (Ent (p), G->vr_ag2_start);
		// p.velocity = '0 0 0';
		Ent (p).set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
		// vr_agt_grunt =VR_AGT_Spawn(vr_ag2_phase == 6 ? WID_SWORD : WID_SHOTGUN, 60);
	}
	if (G->vr_ag2_phase == 6.0f)
	{
		ternary = 13.0f;
	}
	else
	{
		ternary = 4.0f;
	}
	G->vr_agt_grunt = qc::VR_AGT_Spawn (ternary, 60.0f);
	// };
}

// vr_armedgrunt_twohand_test.qc:69
float VR_AG2_OffStrike (Ent g_, Ent p, float sp)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG2_OffStrike);
	int pl, b;
	// entity pl = vr_agt_player;
	pl = G->vr_agt_player.ofs ();
	// VR_AG_WeaponLine(p);
	qc::VR_AG_WeaponLine (p);
	// pl.offhandpos = (vr_ag_wa + vr_ag_wb) * 0.5;
	Ent (pl).set (&qfields::offhandpos, (G->vr_ag_wa + G->vr_ag_wb) * 0.5f);
	// makevectors(pl.angles);
	bi::makevectors (E (pl)->angles);
	// pl.offhandvel = v_forward * sp; // (metres a second)
	Ent (pl).set (&qfields::offhandvel, G->v_forward * sp);
	// pl.velocity = '0 0 0';
	Ent (pl).set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	// entity was = self;
	// self = pl;
	{
		const SelfScope selfScope {Ent (pl)};
		// entity b = VR_Blow(cVR_OffHand);
		b = qc::VR_Blow (game::self (), qk::cVR_OffHand).ofs ();
		// self = was;
	}
	// b.mh_thing = VR_MTHING_FIST;
	Ent (b).set (&qfields::mh_thing, 0.0f);
	// b.mh_time = time;
	Ent (b).set (&qfields::mh_time, G->time);
	// b.mh_fast = sp;
	Ent (b).set (&qfields::mh_fast, sp);
	// b.mh_vfar_last = v_forward * sp;
	Ent (b).set (&qfields::mh_vfar_last, G->v_forward * sp);
	// pl.vrbits0 = pl.vrbits0 | QVR_VRBITS0_OFFHAND_GRABBING;
	Ent (pl).set (&qfields::vrbits0, (float)((int)E (pl)->vrbits0 | (int)qk::QVR_VRBITS0_OFFHAND_GRABBING));
	// pl.vr_ag_knock_off = 0;
	Ent (pl).set (&qfields::vr_ag_knock_off, 0.0f);
	// return VR_AG_WeaponStruck(g, p);
	return qc::VR_AG_WeaponStruck (g_, p);
}

// vr_armedgrunt_twohand_test.qc:90
void VR_AG2_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG2_Frame);
	float t2 = F (77532); // (read before written on a path: the VM's slot)
	float ph, ternary_77507, slow, hard, ternary_77510, rate, ternary_77516, pull, ternary_77518, got, ternary_77520,
	    won, ternary_77522, took, ternary_77524, t0, t1;
	int p, g_, ternary, ternary_77503, ternary_77511, ternary_77512, ternary_77513, ternary_77514, what, ternary_77526,
	    ternary_77527, ternary_77528, ternary_77529;
	glm::vec3 ternary_77504;
	// entity p = vr_agt_player;
	p = G->vr_agt_player.ofs ();
	// entity g = vr_agt_grunt;
	g_ = G->vr_agt_grunt.ofs ();
	// float ph = vr_ag2_phase;
	ph = G->vr_ag2_phase;
	// if(vr_agt_step == 0)
	if (G->vr_agt_step == 0.0f)
	{
		// if(ph == 0)
		if (ph == 0.0f)
		{
			// vr_ag2_keep_drop = cvar_hget(cvarh_vr_agrunt_fall_drop);
			G->vr_ag2_keep_drop = qbi::cvar_hget (G->cvarh_vr_agrunt_fall_drop);
			// vr_ag2_keep_scale = cvar_hget(cvarh_vr_agrunt_tug_downed_scale);
			G->vr_ag2_keep_scale = qbi::cvar_hget (G->cvarh_vr_agrunt_tug_downed_scale);
			// cvar_set("vr_agrunt_fall_drop", "0"); // (knocked down: it keeps it, for the tug)
			bi::cvar_set (qstr::vr_agrunt_fall_drop, qstr::n0);
			// cvar_set("vr_agrunt_tug_downed_scale", "0.5");
			bi::cvar_set (qstr::vr_agrunt_tug_downed_scale, qstr::n0_5);
		}
		// if(ph > 6)
		if (ph > 6.0f)
		{
			// cvar_set("vr_agrunt_fall_drop", ftos(vr_ag2_keep_drop));
			bi::cvar_set (qstr::vr_agrunt_fall_drop, Str (QI (bi::ftos (G->vr_ag2_keep_drop).bits ())));
			// cvar_set("vr_agrunt_tug_downed_scale", ftos(vr_ag2_keep_scale));
			bi::cvar_set (qstr::vr_agrunt_tug_downed_scale, Str (QI (bi::ftos (G->vr_ag2_keep_scale).bits ())));
			// VR_AG2_Pull(0, 0);
			qc::VR_AG2_Pull (0.0f, 0.0f);
			// VR_AGPT_Clear();
			qc::VR_AGPT_Clear ();
			// vr_ag2_phase = 0;
			G->vr_ag2_phase = 0.0f;
			// cvar_set("vr_agrunt_test", "0");
			bi::cvar_set (qstr::vr_agrunt_test, qstr::n0);
			// return;
			return;
		}
		// cvar_set("vr_agrunt_disarm_yank", "0"); // (no grab by the hands' own touches: the test's grabs)
		bi::cvar_set (qstr::vr_agrunt_disarm_yank, qstr::n0);
		// VR_AG2_Fresh();
		qc::VR_AG2_Fresh ();
		// vr_agt_step = 1;
		G->vr_agt_step = 1.0f;
		// vr_agt_until = time + 1;
		G->vr_agt_until = G->time + 1.0f;
		// return;
		return;
	}
	// if(time < vr_agt_until && vr_agt_step != 4 && vr_agt_step != 5) { return; }
	t0 = (G->time < G->vr_agt_until) && (G->vr_agt_step != 4.0f);
	t1 = G->vr_agt_step != 5.0f;
	if (t0 && t1)
	{
		return;
	}
	// if(vr_agt_step == 1)
	if (G->vr_agt_step == 1.0f)
	{
		// VR_AGT_Hunt(g);
		qc::VR_AGT_Hunt (Ent (g_));
		// VR_AGT_HandToHeight(p, g.vr_ag_prop.origin_z);
		qc::VR_AGT_HandToHeight (Ent (p), E (E (g_)->vr_ag_prop)->origin.z);
		// vr_agt_step = 2;
		G->vr_agt_step = 2.0f;
		// vr_agt_until = time + 0.3;
		G->vr_agt_until = G->time + 0.300000012f;
		// return;
		return;
	}
	// if(vr_agt_step == 2)
	if (G->vr_agt_step == 2.0f)
	{
		// if(ph >= 4)
		if (ph >= 4.0f)
		{
			// makevectors('0 1 0' * g.angles_y);
			bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (g_)->angles.y);
			// VR_Knockdown_Stagger(g, v_forward * -1, 0.5, 0.95); // (as test 23)
			qc::VR_Knockdown_Stagger (Ent (g_), G->v_forward * -1.0f, 0.5f, 0.949999988f);
			// if(ph >= 5) { VR_Knockdown_Start(g); }
			if (ph >= 5.0f)
			{
				qc::VR_Knockdown_Start (Ent (g_));
			}
			// if(ph < 4) { VR_AGPT_ToHand(g, p); }
		}
		if (ph < 4.0f)
		{
			qc::VR_AGPT_ToHand (Ent (g_), Ent (p));
			// else { cvar_set("vr_mock_hand_lift", "0"); localcmd("vr_mock_hand_to main agweapon 0.5\n"); }
		}
		else
		{
			bi::cvar_set (qstr::vr_mock_hand_lift, qstr::n0);
			bi::localcmd (qstr::vr_mock_hand_to_main_agweapon);
			// if(ph == 1 || ph == 3) { localcmd("vr_mock_hand_to off agweapon 0.85\n"); }
		}
		if ((ph == 1.0f) || (ph == 3.0f))
		{
			bi::localcmd (qstr::vr_mock_hand_to_off_agweapon);
		}
		// vr_agt_step = 3;
		G->vr_agt_step = 3.0f;
		// vr_agt_until = time + 0.15;
		G->vr_agt_until = G->time + 0.150000006f;
		// return;
		return;
	}
	// if(vr_agt_step == 3)
	if (G->vr_agt_step == 3.0f)
	{
		// cvar_set("vr_agrunt_disarm_yank", "1");
		bi::cvar_set (qstr::vr_agrunt_disarm_yank, qstr::n1);
		// VR_AG_GrabBy(g, p, cVR_MainHand);
		qc::VR_AG_GrabBy (Ent (g_), Ent (p), qk::cVR_MainHand);
		// if((ph == 1 || ph == 3) && g.vr_ag_tug_pl == p)
		t1 = ph == 3.0f;
		t0 = (ph == 1.0f) || t1;
		if (QI (t0))
		{
			t1 = E (g_)->vr_ag_tug_pl.ofs () == p;
		}
		if (t0 && t1)
		{
			// VR_AG_GrabBy(g, p, cVR_OffHand);
			qc::VR_AG_GrabBy (Ent (g_), Ent (p), qk::cVR_OffHand);
		}
		// if(ph <= 3)
		if (ph <= 3.0f)
		{
			// VR_AGT_Check(sprintf("two %g: begun: tug %g, second hand %g:", ph, g.vr_ag_tug_pl == p,
			// g.vr_ag_tug_two), g.vr_ag_tug_pl == p && g.vr_ag_tug_two == (ph == 1 || ph == 3));
			bi::sprintf (qstr::two_g_begun_tug_g_second, ph, float (E (g_)->vr_ag_tug_pl.ofs () == p), E (g_)->vr_ag_tug_two);
			t0 = E (g_)->vr_ag_tug_pl.ofs () == p;
			t1 = F (OFS_RETURN);
			if (QI (t0))
			{
				t2 = E (g_)->vr_ag_tug_two == ((ph == 1.0f) || (ph == 3.0f));
			}
			qc::VR_AGT_Check (Str (QI (t1)), float (t0 && t2));
			// else
			// ph == 4 ? "staggering" : "knocked down", g.vr_ag_tug_pl == p, g.vr_ag_tug_down,
		}
		else
		{
			if (ph == 4.0f)
			{
				ternary = qstr::staggering.id ();
			}
			else
			{
				ternary = qstr::knocked_down.id ();
			}
			t0 = E (g_)->vr_ag_tug_pl.ofs () == p;
			// g.vr_ag_prop ? g.vr_ag_prop.netname : "nothing"), g.vr_ag_tug_pl == p && g.vr_ag_tug_down > 0 &&
			if (E (g_)->vr_ag_prop)
			{
				ternary_77503 = E (E (g_)->vr_ag_prop)->netname.id ();
			}
			else
			{
				ternary_77503 = qstr::nothing.id ();
			}
			bi::sprintf (qstr::two_g_s_grabbed_not_at, ph, ternary, t0, E (g_)->vr_ag_tug_down, ternary_77503);
			t0 = E (g_)->vr_ag_tug_pl.ofs () == p;
			t1 = F (OFS_RETURN);
			if (QI (t0))
			{
				t2 = E (g_)->vr_ag_tug_down > 0.0f;
			}
			t0 = t0 && t2;
			if (QI (t0))
			{
				// g.vr_ag_prop != world);
				t2 = E (g_)->vr_ag_prop != G->world;
			}
			qc::VR_AGT_Check (Str (QI (t1)), float (t0 && t2));
			// vr_ag2_w0 = g.vr_ag_prop ? g.vr_ag_prop.origin : '0 0 0';
		}
		if (E (g_)->vr_ag_prop)
		{
			ternary_77504 = E (E (g_)->vr_ag_prop)->origin;
		}
		else
		{
			ternary_77504 = glm::vec3 (0.0f, 0.0f, 0.0f);
		}
		G->vr_ag2_w0 = ternary_77504;
		// vr_ag2_moved = 0;
		G->vr_ag2_moved = 0.0f;
		// vr_ag2_back = 0;
		G->vr_ag2_back = 0.0f;
		// vr_ag2_rose = FALSE;
		G->vr_ag2_rose = 0.0f;
		// vr_agt_clip = time;
		G->vr_agt_clip = G->time;
		// vr_agt_step = 4;
		G->vr_agt_step = 4.0f;
		// vr_agt_until = time + (ph >= 4 ? 0.4 : 0.5);
		if (ph >= 4.0f)
		{
			ternary_77507 = 0.400000006f;
		}
		else
		{
			ternary_77507 = 0.5f;
		}
		G->vr_agt_until = G->time + ternary_77507;
		// return;
		return;
	}
	// if(vr_agt_step == 4)
	if (G->vr_agt_step == 4.0f)
	{
		// if(time < vr_agt_until)
		if (G->time < G->vr_agt_until)
		{
			// if(ph >= 4 && !g.vr_ag_tug_pl)
			t0 = ph >= 4.0f;
			if (QI (t0))
			{
				t1 = QCPP_ENOT (E (g_)->vr_ag_tug_pl);
			}
			if (t0 && t1)
			{
				// VR_AGT_Check(sprintf("two %g: held still: kept: %s:", ph, vr_ag_tug_why), FALSE);
				F (OFS_PARM0) = bi::sprintf (qstr::two_g_held_still_kept_s, ph, G->vr_ag_tug_why).bits ();
				F (OFS_PARM1) = 0.0f;
				QCPP_CALL (717169, 2, qct::VR_AGT_Check);
				// vr_agt_step = 9;
				G->vr_agt_step = 9.0f;
				// vr_agt_until = time;
				G->vr_agt_until = G->time;
			}
			// if(ph >= 5 && g.vr_ag_tug_pl)
			if ((ph >= 5.0f) && E (g_)->vr_ag_tug_pl.bits ())
			{
				// vr_ag2_back = max(vr_ag2_back, vr_ag_tug_fjoint);
				G->vr_ag2_back = qbi::max_ (G->vr_ag2_back, G->vr_ag_tug_fjoint);
			}
			// return;
			return;
		}
		// if(ph == 2)
		if (ph == 2.0f)
		{
			// float slow = VR_AG2_OffStrike(g, g.vr_ag_prop, 2);
			slow = qc::VR_AG2_OffStrike (Ent (g_), E (g_)->vr_ag_prop, 2.0f);
			// float hard = slow ? 0 : VR_AG2_OffStrike(g, g.vr_ag_prop, 3.5);
			if (slow != 0.0f)
			{
				ternary_77510 = 0.0f;
			}
			else
			{
				ternary_77510 = qc::VR_AG2_OffStrike (Ent (g_), E (g_)->vr_ag_prop, 3.5f);
			}
			hard = ternary_77510;
			// slow ? "struck" : "kept", hard ? "struck" : "kept", vr_ag_tug_why, VR_AGT_Name(p.weapon),
			if (slow != 0.0f)
			{
				ternary_77511 = qstr::struck.id ();
			}
			else
			{
				ternary_77511 = qstr::kept.id ();
			}
			if (hard != 0.0f)
			{
				ternary_77512 = qstr::struck.id ();
			}
			else
			{
				ternary_77512 = qstr::kept.id ();
			}
			I (OFS_RETURN) = qc::VR_AGT_Name (E (p)->weapon).id ();
			// g.vr_ag_prop ? g.vr_ag_prop.netname : "nothing"), !slow && hard && p.weapon == WID_SHOTGUN && !g.vr_ag_prop);
			t1 = F (OFS_RETURN);
			if (E (g_)->vr_ag_prop)
			{
				ternary_77513 = E (E (g_)->vr_ag_prop)->netname.id ();
			}
			else
			{
				ternary_77513 = qstr::nothing.id ();
			}
			bi::sprintf (qstr::two_2_the_other_fist_at, ternary_77511, ternary_77512, G->vr_ag_tug_why, t1, ternary_77513);
			t1 = F (OFS_RETURN);
			t0 = (!slow) && hard;
			if (QI (t0))
			{
				t2 = E (p)->weapon == 4.0f;
			}
			t0 = t0 && t2;
			if (QI (t0))
			{
				t2 = QCPP_ENOT (E (g_)->vr_ag_prop);
			}
			qc::VR_AGT_Check (Str (QI (t1)), float (t0 && t2));
			// vr_agt_step = 9;
			G->vr_agt_step = 9.0f;
			// vr_agt_until = time + 0.5;
			G->vr_agt_until = G->time + 0.5f;
			// return;
			return;
		}
		// if(ph == 3)
		if (ph == 3.0f)
		{
			// p.offhand_lastreleasetime = time; // (the off hand lets go)
			Ent (p).set (&qfields::offhand_lastreleasetime, G->time);
			// vr_agt_step = 6;
			G->vr_agt_step = 6.0f;
			// vr_agt_until = time + 0.1;
			G->vr_agt_until = G->time + 0.100000001f;
			// return;
			return;
		}
		// if(ph >= 4)
		if (ph >= 4.0f)
		{
			// VR_AGT_Check(sprintf("two %g: held still 0.4 s: tug %g, it holds %s:", ph, g.vr_ag_tug_pl == p,
			t0 = E (g_)->vr_ag_tug_pl.ofs () == p;
			// g.vr_ag_prop ? g.vr_ag_prop.netname : "nothing"), g.vr_ag_tug_pl == p && g.vr_ag_prop != world);
			if (E (g_)->vr_ag_prop)
			{
				ternary_77514 = E (E (g_)->vr_ag_prop)->netname.id ();
			}
			else
			{
				ternary_77514 = qstr::nothing.id ();
			}
			bi::sprintf (qstr::two_g_held_still_0_4, ph, t0, ternary_77514);
			t0 = E (g_)->vr_ag_tug_pl.ofs () == p;
			t1 = F (OFS_RETURN);
			if (QI (t0))
			{
				t2 = E (g_)->vr_ag_prop != G->world;
			}
			qc::VR_AGT_Check (Str (QI (t1)), float (t0 && t2));
		}
		// if(ph >= 5)
		if (ph >= 5.0f)
		{
			// g.vr_ag_tug_pl != world, vr_ag2_back, VR_AG_TugDownBack(g)), g.vr_ag_tug_pl && vr_ag2_back > 0);
			t0 = E (g_)->vr_ag_tug_pl != G->world;
			F (OFS_RETURN) = qc::VR_AG_TugDownBack (Ent (g_));
			bi::sprintf (qstr::two_g_downed_tug_g_its, ph, t0, G->vr_ag2_back, F (OFS_RETURN));
			qc::VR_AGT_Check (Str (QI (F (OFS_RETURN))), float (E (g_)->vr_ag_tug_pl.bits () && (G->vr_ag2_back > 0.0f)));
		}
		// vr_agt_clip = time;
		G->vr_agt_clip = G->time;
		// vr_agt_step = 5;
		G->vr_agt_step = 5.0f;
		// vr_agt_until = time + 5;
		G->vr_agt_until = G->time + 5.0f;
		// return;
		return;
	}
	// if(vr_agt_step == 5) // pulling
	if (G->vr_agt_step == 5.0f)
	{
		// float rate = ph >= 4 ? 0.6 : 0.4;
		if (ph >= 4.0f)
		{
			ternary_77516 = 0.600000024f;
		}
		else
		{
			ternary_77516 = 0.400000006f;
		}
		rate = ternary_77516;
		// float pull = min(0.7, (time - vr_agt_clip) * rate);
		pull = qbi::min_ (0.699999988f, (G->time - G->vr_agt_clip) * rate);
		// VR_AG2_Pull(pull, ph == 1 ? pull : 0);
		if (ph == 1.0f)
		{
			ternary_77518 = pull;
		}
		else
		{
			ternary_77518 = 0.0f;
		}
		qc::VR_AG2_Pull (pull, ternary_77518);
		// if(ph >= 5 && g.vr_ag_prop && g.vr_ag_tug_pl)
		t0 = (ph >= 5.0f) && E (g_)->vr_ag_prop.bits ();
		if (t0 && E (g_)->vr_ag_tug_pl.bits ())
		{
			// vr_ag2_moved = max(vr_ag2_moved, vlen(g.vr_ag_prop.origin - vr_ag2_w0));
			G->vr_ag2_moved = qbi::max_ (G->vr_ag2_moved, qbi::vlen (E (E (g_)->vr_ag_prop)->origin - G->vr_ag2_w0));
		}
		// if(ph == 4 && g.vr_ag_tug_pl && !g.vr_ag_tug_down) // (VR_AG_TugFrame: up again, the eased tug over)
		t1 = E (g_)->vr_ag_tug_pl.bits ();
		t0 = (ph == 4.0f) && t1;
		if (QI (t0))
		{
			t1 = !E (g_)->vr_ag_tug_down;
		}
		if (t0 && t1)
		{
			// vr_ag2_rose = TRUE;
			G->vr_ag2_rose = 1.0f;
		}
		// if(g.vr_ag_tug_pl && floor((time - vr_agt_clip) * 2) != floor((time - frametime - vr_agt_clip) * 2))
		t0 = E (g_)->vr_ag_tug_pl.bits ();
		if (QI (t0))
		{
			F (OFS_RETURN) = qbi::floor ((G->time - G->vr_agt_clip) * 2.0f);
			F (OFS_PARM0) = ((G->time - G->frametime) - G->vr_agt_clip) * 2.0f;
			t1 = F (OFS_RETURN);
			QCPP_BUILTIN (717350, 1, 33); // floor
			t1 = t1 != F (OFS_RETURN);
		}
		if (t0 && t1)
		{
			// VR_AG2_Print(sprintf("two %g at %.1f s: %.0f N (joint %.0f, stretch %.0f), held %.2f s,", ph, time - vr_agt_clip,
			// vr_ag_tug_force, vr_ag_tug_fjoint, vr_ag_tug_fstretch, g.vr_ag_tug_held));
			qc::VR_AG2_Print (Str (QI (
			    bi::sprintf (qstr::two_g_at_1f_s_0f,
			                 ph,
			                 G->time - G->vr_agt_clip,
			                 G->vr_ag_tug_force,
			                 G->vr_ag_tug_fjoint,
			                 G->vr_ag_tug_fstretch,
			                 E (g_)->vr_ag_tug_held)
			        .bits ())));
			// g.vr_ag_tug_imp, g.vr_ag_tug_prog, ragdolltug(g, p, cVR_OffHand, 1), ragdolltug(g, p, cVR_OffHand, 3)));
			F (OFS_RETURN) = qc::ragdolltug (Ent (g_), Ent (p), qk::cVR_OffHand, 1.0f, QV (OFS_PARM4), F (OFS_PARM5), F (OFS_PARM6));
			t0 = F (OFS_RETURN);
			F (OFS_RETURN) = qc::ragdolltug (Ent (g_), Ent (p), qk::cVR_OffHand, 3.0f, QV (OFS_PARM4), F (OFS_PARM5), F (OFS_PARM6));
			qc::VR_AG2_Print (Str (QI (
			    bi::sprintf (qstr::n0f_n_s_progress_2f_the, E (g_)->vr_ag_tug_imp, E (g_)->vr_ag_tug_prog, t0, F (OFS_RETURN))
			        .bits ())));
			// VR_AG2_Print(sprintf("    tug %g, knockdown %g stagger %g, hand to grunt %.1f (off hand %.1f)", g.vr_ag_tug_pl != world, g.vr_knockdown,
			t0 = E (g_)->vr_ag_tug_pl != G->world;
			// g.vr_kd_stagger, vlen(p.handpos - g.origin), vlen(p.offhandpos - g.origin)));
			t1 = qbi::vlen (E (p)->handpos - E (g_)->origin);
			F (OFS_RETURN) = qbi::vlen (E (p)->offhandpos - E (g_)->origin);
			qc::VR_AG2_Print (Str (QI (
			    bi::sprintf (qstr::tug_g_knockdown_g_stagger_g, t0, E (g_)->vr_knockdown, E (g_)->vr_kd_stagger, t1, F (OFS_RETURN))
			        .bits ())));
		}
		// if(g.vr_ag_tug_pl && time < vr_agt_until) { return; }
		t1 = G->time < G->vr_agt_until;
		if (E (g_)->vr_ag_tug_pl.bits () && t1)
		{
			return;
		}
		// float got = ph == 1 ? p.weapon2 : p.weapon;
		if (ph == 1.0f)
		{
			ternary_77520 = E (p)->weapon2;
		}
		else
		{
			ternary_77520 = E (p)->weapon;
		}
		got = ternary_77520;
		// float won = g.vr_ag_tug_wins >= 1 && got == (ph == 6 ? WID_SWORD : WID_SHOTGUN) && !g.vr_ag_prop;
		t0 = E (g_)->vr_ag_tug_wins >= 1.0f;
		if (QI (t0))
		{
			if (ph == 6.0f)
			{
				ternary_77522 = 13.0f;
			}
			else
			{
				ternary_77522 = 4.0f;
			}
			t1 = got == ternary_77522;
		}
		t0 = t0 && t1;
		if (QI (t0))
		{
			t1 = QCPP_ENOT (E (g_)->vr_ag_prop);
		}
		won = t0 && t1;
		// if(ph >= 5)
		if (ph >= 5.0f)
		{
			// VR_AGT_Check(sprintf("two %g: downed: your pull moved its weapon %.1f units (over 8):", ph, vr_ag2_moved),
			bi::sprintf (qstr::two_g_downed_your_pull_moved, ph, G->vr_ag2_moved);
			// vr_ag2_moved > 8);
			qc::VR_AGT_Check (Str (QI (F (OFS_RETURN))), float (G->vr_ag2_moved > 8.0f));
		}
		// float took = won ? time - vr_agt_clip : 99;
		if (won != 0.0f)
		{
			ternary_77524 = G->time - G->vr_agt_clip;
		}
		else
		{
			ternary_77524 = 99.0f;
		}
		took = ternary_77524;
		// won ? "won" : vr_ag_tug_why, time - vr_agt_clip, g.vr_ag_tug_peak, ph == 1 ? "off (placed last)" : "main",
		if (won != 0.0f)
		{
			ternary_77526 = qstr::won.id ();
		}
		else
		{
			ternary_77526 = G->vr_ag_tug_why.id ();
		}
		t0 = G->time - G->vr_agt_clip;
		if (ph == 1.0f)
		{
			ternary_77527 = qstr::off_placed_last.id ();
		}
		else
		{
			ternary_77527 = qstr::main.id ();
			// VR_AGT_Name(got));
		}
		I (OFS_RETURN) = qc::VR_AGT_Name (got).id ();
		what = bi::sprintf (qstr::two_g_pulled_at_1f_m, ph, rate, ternary_77526, t0, E (g_)->vr_ag_tug_peak, ternary_77527, F (OFS_RETURN))
		           .id ();
		// if(ph == 1)
		if (ph == 1.0f)
		{
			// VR_AGT_Check(sprintf("two 1: the hand placed first (main) left empty: %s:", VR_AGT_Name(p.weapon)),
			I (OFS_RETURN) = qc::VR_AGT_Name (E (p)->weapon).id ();
			bi::sprintf (qstr::two_1_the_hand_placed_first, F (OFS_RETURN));
			// !won || p.weapon == WID_FIST);
			t0 = !won;
			t1 = F (OFS_RETURN);
			if (!QI (t0))
			{
				t2 = E (p)->weapon == 0.0f;
			}
			qc::VR_AGT_Check (Str (QI (t1)), float (t0 || t2));
		}
		// if(ph == 0)
		if (ph == 0.0f)
		{
			// vr_ag2_one = took;
			G->vr_ag2_one = took;
			// VR_AG2_Print(what);
			qc::VR_AG2_Print (Str (what));
			// else if(ph == 1)
		}
		else if (ph == 1.0f)
		{
			// VR_AGT_Check(sprintf("%s one hand's %.2f s:", what, vr_ag2_one), won && (vr_ag2_one >= 99 || took <= vr_ag2_one * 0.75));
			t0 = bi::sprintf (qstr::s_one_hand_s_2f_s, what, G->vr_ag2_one).bits ();
			t1 = won != 0.0f;
			if (QI (t1))
			{
				t1 = G->vr_ag2_one >= 99.0f;
				if (!QI (t1))
				{
					t2 = took <= (G->vr_ag2_one * 0.75f);
				}
				t1 = t1 || t2;
			}
			qc::VR_AGT_Check (Str (QI (t0)), float (won && t1));
			// else if(ph == 4 && vr_ag2_rose)
		}
		else if ((ph == 4.0f) && G->vr_ag2_rose)
		{
			// g.vr_ag_tug_imp), won ? g.vr_ag_tug_peak >= cvar_hget(cvarh_vr_agrunt_tug_break_force) ||
			bi::sprintf (qstr::s_it_got_up_mid_tug, what, G->vr_ag_tug_why, E (g_)->vr_ag_tug_imp);
			t1 = F (OFS_RETURN);
			if (won != 0.0f)
			{
				t0 = E (g_)->vr_ag_tug_peak;
				t0 = t0 >= qbi::cvar_hget (G->cvarh_vr_agrunt_tug_break_force);
				if (!QI (t0))
				{
					// g.vr_ag_tug_imp >= cvar_hget(cvarh_vr_agrunt_tug_break_impulse) : vr_ag_tug_why == "torn away");
					t2 = E (g_)->vr_ag_tug_imp;
					t2 = t2 >= qbi::cvar_hget (G->cvarh_vr_agrunt_tug_break_impulse);
				}
				ternary_77528 = QI (t0 || t2);
			}
			else
			{
				ternary_77528 = QI (QCPP_SEQ (G->vr_ag_tug_why, qstr::torn_away));
			}
			qc::VR_AGT_Check (Str (QI (t1)), QF (ternary_77528));
			// else
			// VR_AGT_Check(sprintf("%s within 2 s:", what), won && took <= 2);
		}
		else
		{
			t0 = bi::sprintf (qstr::s_within_2_s, what).bits ();
			qc::VR_AGT_Check (Str (QI (t0)), float (won && (took <= 2.0f)));
			// VR_AG2_Pull(0, 0);
		}
		qc::VR_AG2_Pull (0.0f, 0.0f);
		// vr_agt_step = 9;
		G->vr_agt_step = 9.0f;
		// vr_agt_until = time + 0.5;
		G->vr_agt_until = G->time + 0.5f;
		// return;
		return;
	}
	// if(vr_agt_step == 6) // phase 3: the off hand let go
	if (G->vr_agt_step == 6.0f)
	{
		// VR_AGT_Check(sprintf("two 3: the off hand let go: tug %g on hand %g, second hand %g:", g.vr_ag_tug_pl == p,
		// g.vr_ag_tug_hand, g.vr_ag_tug_two), g.vr_ag_tug_pl == p && g.vr_ag_tug_hand == cVR_MainHand && !g.vr_ag_tug_two);
		bi::sprintf (qstr::two_3_the_off_hand_let,
		             float (E (g_)->vr_ag_tug_pl.ofs () == p),
		             E (g_)->vr_ag_tug_hand,
		             E (g_)->vr_ag_tug_two);
		t0 = E (g_)->vr_ag_tug_pl.ofs () == p;
		t1 = F (OFS_RETURN);
		if (QI (t0))
		{
			t2 = E (g_)->vr_ag_tug_hand == qk::cVR_MainHand;
		}
		t0 = t0 && t2;
		if (QI (t0))
		{
			t2 = !E (g_)->vr_ag_tug_two;
		}
		qc::VR_AGT_Check (Str (QI (t1)), float (t0 && t2));
		// VR_AG_GrabBy(g, p, cVR_OffHand); // (again)
		qc::VR_AG_GrabBy (Ent (g_), Ent (p), qk::cVR_OffHand);
		// p.mainhand_lastreleasetime = time + 0.01; // (then the main lets go)
		Ent (p).set (&qfields::mainhand_lastreleasetime, G->time + 0.00999999978f);
		// vr_agt_step = 7;
		G->vr_agt_step = 7.0f;
		// vr_agt_until = time + 0.1;
		G->vr_agt_until = G->time + 0.100000001f;
		// return;
		return;
	}
	// if(vr_agt_step == 7)
	if (G->vr_agt_step == 7.0f)
	{
		// VR_AGT_Check(sprintf("two 3: the main hand let go: tug %g on hand %g, second hand %g, it holds %s:", g.vr_ag_tug_pl == p,
		t0 = E (g_)->vr_ag_tug_pl.ofs () == p;
		// g.vr_ag_tug_hand, g.vr_ag_tug_two, g.vr_ag_prop ? g.vr_ag_prop.netname : "nothing"),
		if (E (g_)->vr_ag_prop)
		{
			ternary_77529 = E (E (g_)->vr_ag_prop)->netname.id ();
		}
		else
		{
			ternary_77529 = qstr::nothing.id ();
		}
		bi::sprintf (qstr::two_3_the_main_hand_let, t0, E (g_)->vr_ag_tug_hand, E (g_)->vr_ag_tug_two, ternary_77529);
		// g.vr_ag_tug_pl == p && g.vr_ag_tug_hand == cVR_OffHand && !g.vr_ag_tug_two && g.vr_ag_prop != world);
		t0 = E (g_)->vr_ag_tug_pl.ofs () == p;
		t1 = F (OFS_RETURN);
		if (QI (t0))
		{
			t2 = E (g_)->vr_ag_tug_hand == qk::cVR_OffHand;
		}
		t0 = t0 && t2;
		if (QI (t0))
		{
			t2 = !E (g_)->vr_ag_tug_two;
		}
		t0 = t0 && t2;
		if (QI (t0))
		{
			t2 = E (g_)->vr_ag_prop != G->world;
		}
		qc::VR_AGT_Check (Str (QI (t1)), float (t0 && t2));
		// p.offhand_lastreleasetime = time + 0.01;
		Ent (p).set (&qfields::offhand_lastreleasetime, G->time + 0.00999999978f);
		// vr_agt_step = 9;
		G->vr_agt_step = 9.0f;
		// vr_agt_until = time + 0.5;
		G->vr_agt_until = G->time + 0.5f;
		// return;
		return;
	}
	// VR_AG2_Pull(0, 0);
	qc::VR_AG2_Pull (0.0f, 0.0f);
	// p.mainhand_lastreleasetime = time; // (both let go: any tug over)
	Ent (p).set (&qfields::mainhand_lastreleasetime, G->time);
	// p.offhand_lastreleasetime = time;
	Ent (p).set (&qfields::offhand_lastreleasetime, G->time);
	// if(g.vr_ag_tug_pl && time < vr_agt_until + 1) { return; }
	t0 = E (g_)->vr_ag_tug_pl.bits ();
	if (QI (t0))
	{
		t1 = G->time < (G->vr_agt_until + 1.0f);
	}
	if (t0 && t1)
	{
		return;
	}
	// vr_ag2_phase = vr_ag2_phase + 1;
	G->vr_ag2_phase = G->vr_ag2_phase + 1.0f;
	// vr_agt_step = 0;
	G->vr_agt_step = 0.0f;
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_AG2_Print ()
{
	float* const qg = qcvm->globals;
	qc::VR_AG2_Print (Str (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_AG2_Pull ()
{
	float* const qg = qcvm->globals;
	qc::VR_AG2_Pull (F (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void VR_AG2_Fresh ()
{
	float* const qg = qcvm->globals;
	qc::VR_AG2_Fresh ();
	QCPP_DONEG ();
}
void VR_AG2_OffStrike ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AG2_OffStrike (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), F (OFS_PARM2));
}
void VR_AG2_Frame ()
{
	float* const qg = qcvm->globals;
	qc::VR_AG2_Frame ();
	QCPP_DONEG ();
}
} // namespace qct

#endif // QVR_TESTS
