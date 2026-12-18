// vr_armedgrunt_downtug_test.cpp -- the game code of QuakeC's vr_armedgrunt_downtug_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "decls/vr_armedgrunt.h"
#include "decls/combat.h"
#include "decls/vr.h"
#include "decls/vr_armedgrunt_play.h"
#include "decls/vr_wpnholster.h"
#include "decls/weapons.h"
#include "gview/vr_armedgrunt_downtug_test.h"
#include "game_fields.h"
#include "game_ent.h"

#include <stdio.h>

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
// The press's hand is a player's, as the grab table's (vr_armedgrunt_grab_test.cpp, fr_grab): it doesn't ride a weapon
// that flies up with its holder (3 to 5 m/s, the test's hand a frame or two behind: "too fast" by what it saw too) but
// stays where it is until it slows, goes to it, and closes once it has arrived.
constexpr float kHandMost = 2.0f; // m/s: what a careful hand goes along with
constexpr float kArrived = 1.0f; // m/s: a hand no faster than that against you has arrived
constexpr int kRest = 2; // frames it has, at the press
constexpr float kSettle = 4.0f; // frames it has on the weapon again after it stayed
constexpr float kMostFollow = 2.5f; // s following one weapon
constexpr float kSteady = 1.0f; // m/s: its speed's change in a frame, at most, for a hand to go along with it
constexpr int kLeastRode = 15; // frames of weapons gone along with (over kHandMost) as their holders got up, in a whole test
struct Hand
{
	glm::vec3 at; // the weapon's point from its holder, the frame before
	glm::vec3 seen; // ... in the world, as drawn
	glm::vec3 goes; // how it went then (units a second)
	glm::vec3 hand; // your hand from you, the frame before
	int rest; // frames it has been slow
	bool stayed; // it stayed where it was, the frame before
	float since; // when it went after this weapon
	int rode, fast; // as their holders got up: frames of a hand going with the weapon as drawn, those too fast to grab
	float worst; // ... the fastest (m/s)
	char msg[200];
};
Hand hd;
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_AGDT_MName = 21190;
constexpr int VR_AGDT_Point = 21191;
constexpr int VR_AGDT_PullName = 21192;
constexpr int VR_AGDT_Next = 21193;
constexpr int VR_AGDT_TryEnd = 21194;
constexpr int VR_AGDT_Down = 21195;
constexpr int VR_AGWS_Wid = 21196;
constexpr int VR_AGWS_SName = 21197;
constexpr int VR_AGWS_Fire = 21198;
constexpr int VR_AGWS_Frame = 21199;
constexpr int VR_AGDT_Frame = 21200;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm agtest {72488}; // "agtest"
constexpr game::StrImm at_it {73757}; // "at it"
constexpr game::StrImm barrel {61311}; // "barrel"
constexpr game::StrImm before {73760}; // " (before)"
constexpr game::StrImm behind_it {73755}; // "behind it"
constexpr game::StrImm charge {63861}; // "charge"
constexpr game::StrImm down {54440}; // "down"
constexpr game::StrImm downtug_3f_s_your_weapon_g {73740}; // "downtug %.3f s: your weapon %g, your hand holds %s, its w..."
constexpr game::StrImm downtug_g_g_taken_or_let {73731}; // "downtug: %g/%g taken or let go (at once %g, won %g in %.2..."
constexpr game::StrImm downtug_g_tries_had_no_state {73733}; // "downtug: %g tries had no state (dropped its weapon, never..."
constexpr game::StrImm downtug_s_s_s_s {73734}; // "downtug %s %s %s %s"
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm fail {73759}; // ": FAIL"
constexpr game::StrImm fast_3_m_s {73729}; // "fast 3 m/s"
constexpr game::StrImm getting_up {73735}; // "getting-up"
constexpr game::StrImm gone {57367}; // "gone"
constexpr game::StrImm grabmain_nl {59186}; // "-grabmain\n"
constexpr game::StrImm grabmain_nl_2 {59145}; // "+grabmain\n"
constexpr game::StrImm grip {72989}; // "grip"
constexpr game::StrImm held {54759}; // "held"
constexpr game::StrImm in_front_a_hand_or_arm {73756}; // "in front (a hand or arm)"
constexpr game::StrImm it_dropped_its_weapon {72998}; // "it dropped its weapon"
constexpr game::StrImm its_body_s_1f_units_past {73754}; // " (its body %s: %.1f units past the weapon's line)"
constexpr game::StrImm judo {73727}; // "judo"
constexpr game::StrImm knockdown_g_at_the_press_g {73743}; // "knockdown %g, at the press %g, ragdoll %g; its weapon %s, "
constexpr game::StrImm let_go {53514}; // "let go"
constexpr game::StrImm let_go_g_stuck_g_nothing {73732}; // "let go %g; stuck %g, nothing %g):"
constexpr game::StrImm lift {72677}; // "lift"
constexpr game::StrImm n0 {53525}; // "0"
constexpr game::StrImm n0_5 {58905}; // "0.5"
constexpr game::StrImm n1 {54853}; // "1"
constexpr game::StrImm n100 {61166}; // "100"
constexpr game::StrImm nail {57641}; // "nail"
constexpr game::StrImm nail_at_its_head {73748}; // "nail at its head"
constexpr game::StrImm never_got_there {72997}; // "never got there"
constexpr game::StrImm nothing {54842}; // "nothing"
constexpr game::StrImm pass {73758}; // ": PASS"
constexpr game::StrImm pellet {60452}; // "pellet"
constexpr game::StrImm pellet_at_its_head {73747}; // "pellet at its head"
constexpr game::StrImm revolver_slug {73745}; // "revolver slug"
constexpr game::StrImm s_no_state_its_weapon_gone {73738}; // "%s: no state (its weapon gone before the press)"
constexpr game::StrImm s_no_state_s_down_g {73737}; // "%s: no state (%s; down %g, knockdown %g, %.1f s)"
constexpr game::StrImm s_no_state_the_hand_never {73739}; // "%s: no state (the hand never got onto it: %.1f units off)"
constexpr game::StrImm s_s_after_2f_s_s {73742}; // "%s: %s after %.2f s (%s; tug %g, hold %g; "
constexpr game::StrImm shove {54550}; // "shove"
constexpr game::StrImm slow_0_6_m_s {73728}; // "slow 0.6 m/s"
constexpr game::StrImm spike {55218}; // "spike"
constexpr game::StrImm step_back_0_5_m_s {73730}; // "step back 0.5 m/s"
constexpr game::StrImm stock {73736}; // "stock"
constexpr game::StrImm stuck {73009}; // "STUCK"
constexpr game::StrImm super_shotgun_14_pellets {73746}; // "super shotgun (14 pellets)"
constexpr game::StrImm test {54850}; // "test"
constexpr game::StrImm the_test_s_charge {73467}; // "the test's charge"
constexpr game::StrImm took_its_body {73741}; // "took its body"
constexpr game::StrImm vr_agrunt_debug {51260}; // "vr_agrunt_debug"
constexpr game::StrImm vr_agrunt_disarm_yank {51267}; // "vr_agrunt_disarm_yank"
constexpr game::StrImm vr_agrunt_fall_keep_impact {51279}; // "vr_agrunt_fall_keep_impact"
constexpr game::StrImm vr_agrunt_shotdisarm_block {51402}; // "vr_agrunt_shotdisarm_block"
constexpr game::StrImm vr_agrunt_shotdisarm_chance {51403}; // "vr_agrunt_shotdisarm_chance"
constexpr game::StrImm vr_agrunt_shotdisarm_chance_scale {51404}; // "vr_agrunt_shotdisarm_chance_scale"
constexpr game::StrImm vr_agrunt_test {51441}; // "vr_agrunt_test"
constexpr game::StrImm vr_agrunt_tug_downed_scale {51457}; // "vr_agrunt_tug_downed_scale"
constexpr game::StrImm vr_mock_hand_lift {52686}; // "vr_mock_hand_lift"
constexpr game::StrImm vr_mock_hand_pull {52687}; // "vr_mock_hand_pull"
constexpr game::StrImm vr_mock_hand_to_absolute {72504}; // "vr_mock_hand_to_absolute"
constexpr game::StrImm vr_mock_hand_to_main_agweaponpalm {73004}; // "vr_mock_hand_to main agweaponpalm %g 0 either\n"
constexpr game::StrImm weaponshot {73750}; // "weaponshot:"
constexpr game::StrImm weaponshot_nail_at_v_1f_from {73751}; // "weaponshot nail at %v (%.1f from its weapon, %.1f from it..."
constexpr game::StrImm weaponshot_nail_from_v_dir_v {73749}; // "weaponshot nail from %v dir %v: at %v, a line ahead stops..."
constexpr game::StrImm weaponshot_s_no_weapon {73752}; // "weaponshot %s: no weapon"
constexpr game::StrImm weaponshot_s_s_block_g_damage {73753}; // "weaponshot %s, %s, block %g: damage %g, stopped %g"
constexpr game::StrImm won {71804}; // "won"
constexpr game::StrImm your_hand_holds_s {73744}; // "your hand holds %s)"
constexpr game::StrImm yours_at_once {73007}; // "yours at once"
} // namespace qstr
using game::Ent;
using game::FnFrame;
using game::SelfScope;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// vr_armedgrunt_downtug_test.qc:44
Str VR_AGDT_MName (float m)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGDT_MName);
	int ternary, ternary_77501, ternary_77502;
	// string(float m) VR_AGDT_MName = { return m == 0 ? "shove" : m == 1 ? "charge" : m == 2 ? "lift" : "judo"; };
	if (m == 0.0f)
	{
		ternary = qstr::shove.id ();
		return Str (ternary);
	}
	if (m == 1.0f)
	{
		ternary_77501 = qstr::charge.id ();
	}
	else
	{
		if (m == 2.0f)
		{
			ternary_77502 = qstr::lift.id ();
		}
		else
		{
			ternary_77502 = qstr::judo.id ();
		}
		ternary_77501 = ternary_77502;
	}
	ternary = ternary_77501;
	return Str (ternary);
}

// vr_armedgrunt_downtug_test.qc:45
float VR_AGDT_Point (float t)
{
	const FnFrame frame (fnum::VR_AGDT_Point);
	float ternary, ternary_77501;
	// float(float t) VR_AGDT_Point = { return t == 0 ? 0.05 : t == 1 ? 0.25 : 0.85; };
	if (t == 0.0f)
	{
		ternary = 0.0500000007f;
		return ternary;
	}
	if (t == 1.0f)
	{
		ternary_77501 = 0.25f;
	}
	else
	{
		ternary_77501 = 0.850000024f;
	}
	ternary = ternary_77501;
	return ternary;
}

// vr_armedgrunt_downtug_test.qc:46
Str VR_AGDT_PullName (float t)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGDT_PullName);
	int ternary, ternary_77501;
	// string(float t) VR_AGDT_PullName = { return t == 0 ? "slow 0.6 m/s" : t == 1 ? "fast 3 m/s" : "step back 0.5 m/s"; };
	if (t == 0.0f)
	{
		ternary = qstr::slow_0_6_m_s.id ();
		return Str (ternary);
	}
	if (t == 1.0f)
	{
		ternary_77501 = qstr::fast_3_m_s.id ();
	}
	else
	{
		ternary_77501 = qstr::step_back_0_5_m_s.id ();
	}
	ternary = ternary_77501;
	return Str (ternary);
}

// vr_armedgrunt_downtug_test.qc:50
float VR_AGDT_Next ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGDT_Next);
	float t1 = F (87717); // (read before written on a path: the VM's slot)
	float a, b;
	bool t0;
	// vr_agdt_try = vr_agdt_try + 1;
	do
	{
		frame.loop ();
		G->vr_agdt_try = G->vr_agdt_try + 1.0f;
		// if(vr_agdt_try > 2)
		if (G->vr_agdt_try > 2.0f)
		{
			// vr_agdt_try = 0;
			G->vr_agdt_try = 0.0f;
			// vr_agdt_ph = vr_agdt_ph + 1;
			G->vr_agdt_ph = G->vr_agdt_ph + 1.0f;
		}
		// if(vr_agdt_ph > 1)
		if (G->vr_agdt_ph > 1.0f)
		{
			// vr_agdt_ph = 0;
			G->vr_agdt_ph = 0.0f;
			// vr_agdt_m = vr_agdt_m + 1;
			G->vr_agdt_m = G->vr_agdt_m + 1.0f;
		}
		// if(vr_agdt_m > 3)
		if (G->vr_agdt_m > 3.0f)
		{
			// return FALSE;
			return 0.0f;
		}
		// float a = cvar_hget(cvarh_scratch1), b = cvar_hget(cvarh_scratch2);
		a = qbi::cvar_hget (G->cvarh_scratch1);
		b = qbi::cvar_hget (G->cvarh_scratch2);
		// if((a <= 0 || vr_agdt_m == a - 1) && (b <= 0 || vr_agdt_ph == b - 1))
		t0 = a <= 0.0f;
		if (!t0)
		{
			t1 = G->vr_agdt_m == (a - 1.0f);
		}
		t0 = t0 || t1;
		if (t0)
		{
			t1 = b <= 0.0f || G->vr_agdt_ph == (b - 1.0f);
		}
	} while (!(t0 && t1));
	// return TRUE;
	return G->TRUE_;
}

// vr_armedgrunt_downtug_test.qc:78
void VR_AGDT_TryEnd (Ent p, Ent g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGDT_TryEnd);
	float ternary;
	int t0;
	// if(g.vr_ag_tug_pl)
	if (E (g_)->vr_ag_tug_pl)
	{
		// VR_AG_TugEnd(g, FALSE, "test");
		qc::VR_AG_TugEnd (g_, G->cVR_OffHand, qstr::test);
	}
	// localcmd("-grabmain\n");
	bi::localcmd (qstr::grabmain_nl);
	// cvar_set("vr_mock_hand_pull", "0");
	bi::cvar_set (qstr::vr_mock_hand_pull, qstr::n0);
	// cvar_set("vr_mock_hand_to_absolute", "0");
	bi::cvar_set (qstr::vr_mock_hand_to_absolute, qstr::n0);
	// VR_AGPT_EmptyHand(p);
	qc::VR_AGPT_EmptyHand (p);
	// vr_agt_step = VR_AGDT_Next() ? 0 : 9;
	t0 = QI (qc::VR_AGDT_Next () != 0.0f);
	if (t0)
	{
		ternary = 0.0f;
	}
	else
	{
		ternary = 9.0f;
	}
	G->vr_agt_step = ternary;
	// };
}

// vr_armedgrunt_downtug_test.qc:93
void VR_AGDT_Down ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGDT_Down);
	[[maybe_unused]] float r;
	float u, a, b, avg, ternary, t, there, ternary_77520, near_, tp, tug, hold, yours, speed, ternary_77538,
	    ternary_77539, t0, t1, t5;
	int p, g_, s1, s2, name, ternary_77509, ternary_77510, ternary_77511, oldself, ternary_77518, ternary_77535,
	    ternary_77536, outcome, ternary_77544, s1_77545, s2_77546, ternary_77547, ternary_77548;
	glm::vec3 back, pt, out, at, away, v0, v1;
	// entity p = vr_agt_player;
	p = G->vr_agt_player.ofs ();
	// entity g = vr_agt_grunt;
	g_ = G->vr_agt_grunt.ofs ();
	// float u = VRMetersToUnits();
	u = qc::VRMetersToUnits ();
	// if(vr_agt_step == 0)
	if (G->vr_agt_step == 0.0f)
	{
		// if(vr_agdt_m == 0 && vr_agdt_ph == 0 && vr_agdt_try == 0 && vr_agdt_n + vr_agdt_nost == 0)
		t0 = (G->vr_agdt_m == 0.0f) && (G->vr_agdt_ph == 0.0f);
		t1 = G->vr_agdt_try == 0.0f;
		t0 = t0 && t1;
		if (QI (t0))
		{
			t1 = (G->vr_agdt_n + G->vr_agdt_nost) == 0.0f;
		}
		if (t0 && t1)
		{
			// vr_agdt_keep_scale = cvar_hget(cvarh_vr_agrunt_tug_downed_scale);
			G->vr_agdt_keep_scale = qbi::cvar_hget (G->cvarh_vr_agrunt_tug_downed_scale);
			// cvar_set("vr_agrunt_tug_downed_scale", "0");
			bi::cvar_set (qstr::vr_agrunt_tug_downed_scale, qstr::n0);
			// vr_agdt_home = p.origin;
			G->vr_agdt_home = E (p)->origin;
			// float a = cvar_hget(cvarh_scratch1), b = cvar_hget(cvarh_scratch2);
			a = qbi::cvar_hget (G->cvarh_scratch1);
			b = qbi::cvar_hget (G->cvarh_scratch2);
			// if(!((a <= 0 || a == 1) && (b <= 0 || b == 1)))
			t1 = a == 1.0f;
			t0 = (a <= 0.0f) || t1;
			if (QI (t0))
			{
				t1 = (b <= 0.0f) || (b == 1.0f);
			}
			if (!(t0 && t1))
			{
				// vr_agdt_try = -1; // (the first wanted)
				G->vr_agdt_try = -1.0f;
				// if(!VR_AGDT_Next())
				t0 = qc::VR_AGDT_Next ();
				if (!QI (t0))
				{
					// vr_agt_step = 9;
					G->vr_agt_step = 9.0f;
					// return;
					return;
				}
				// if(!cvar_hget(cvarh_vr_agrunt_debug))
			}
			t0 = qbi::cvar_hget (G->cvarh_vr_agrunt_debug);
			if (!QI (t0))
			{
				// cvar_set("vr_agrunt_debug", "0.5"); // (the engine's reading of the fist's gap: vr_agrunt_grab_gap)
				bi::cvar_set (qstr::vr_agrunt_debug, qstr::n0_5);
			}
			// vr_agdt_keep_impact = cvar_hget(cvarh_vr_agrunt_fall_keep_impact);
			G->vr_agdt_keep_impact = qbi::cvar_hget (G->cvarh_vr_agrunt_fall_keep_impact);
			// cvar_set("vr_agrunt_fall_keep_impact", "100");
			bi::cvar_set (qstr::vr_agrunt_fall_keep_impact, qstr::n100);
		}
		// p.flags = p.flags | FL_NOTARGET;
		Ent (p).set (&qfields::flags, (float)((int)E (p)->flags | (int)G->VR_HANDGUARD_MAIN_));
		// VR_AGPT_EmptyHand(p);
		qc::VR_AGPT_EmptyHand (Ent (p));
		// localcmd("-grabmain\n");
		bi::localcmd (qstr::grabmain_nl);
		// cvar_set("vr_mock_hand_pull", "0");
		bi::cvar_set (qstr::vr_mock_hand_pull, qstr::n0);
		// cvar_set("vr_mock_hand_lift", "0");
		bi::cvar_set (qstr::vr_mock_hand_lift, qstr::n0);
		// cvar_set("vr_mock_hand_to_absolute", "0");
		bi::cvar_set (qstr::vr_mock_hand_to_absolute, qstr::n0);
		// cvar_set("vr_agrunt_disarm_yank", "0"); // (no grab before its press)
		bi::cvar_set (qstr::vr_agrunt_disarm_yank, qstr::n0);
		// p.mainhand_lastgrabtime = time - 2;
		Ent (p).set (&qfields::mainhand_lastgrabtime, G->time - 2.0f);
		// p.mainhand_lastreleasetime = time - 1;
		Ent (p).set (&qfields::mainhand_lastreleasetime, G->time - 1.0f);
		// VR_AGPT_Clear();
		qc::VR_AGPT_Clear ();
		// setorigin(p, vr_agdt_home);
		bi::setorigin (Ent (p), G->vr_agdt_home);
		// p.velocity = '0 0 0';
		Ent (p).set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
		// vr_agt_grunt = g = VR_AGT_Spawn(WID_SHOTGUN, 80);
		I (OFS_RETURN) = qc::VR_AGT_Spawn (4.0f, 80.0f).ofs ();
		g_ = I (OFS_RETURN);
		G->vr_agt_grunt = Ent (I (OFS_RETURN));
		// g.health = 400; // (a landing's impact damage never kills it)
		Ent (g_).set (&qfields::health, 400.0f);
		// vr_agdt_t0 = time;
		G->vr_agdt_t0 = G->time;
		// vr_agdt_still = 0;
		G->vr_agdt_still = 0.0f;
		// vr_agdt_wasdown = 0;
		G->vr_agdt_wasdown = 0.0f;
		// vr_agdt_tugged = 0;
		G->vr_agdt_tugged = 0.0f;
		// vr_agt_step = 1;
		G->vr_agt_step = 1.0f;
		// return;
		return;
	}
	// if(vr_agt_step == 9)
	if (G->vr_agt_step == 9.0f)
	{
		// float avg = vr_agdt_won > 0 ? vr_agdt_wonsum / vr_agdt_won : 0;
		if (G->vr_agdt_won > 0.0f)
		{
			ternary = G->vr_agdt_wonsum / G->vr_agdt_won;
		}
		else
		{
			ternary = 0.0f;
		}
		avg = ternary;
		// vr_agdt_yank, vr_agdt_won, avg);
		s1 = bi::sprintf (qstr::downtug_g_g_taken_or_let, G->vr_agdt_ok, G->vr_agdt_n, G->vr_agdt_yank, G->vr_agdt_won, avg)
		         .id ();
		// string s2 = sprintf("let go %g; stuck %g, nothing %g):", vr_agdt_lost, vr_agdt_stuck, vr_agdt_none);
		s2 = bi::sprintf (qstr::let_go_g_stuck_g_nothing, G->vr_agdt_lost, G->vr_agdt_stuck, G->vr_agdt_none).id ();
		// VR_AGT_Check(strcat(s1, s2), vr_agdt_stuck == 0 && vr_agdt_n > 0 && vr_agdt_ok >= vr_agdt_n * 0.8);
		t1 = bi::strcat (Str (s1), Str (s2)).bits ();
		t5 = G->vr_agdt_n > 0.0f;
		t0 = (G->vr_agdt_stuck == 0.0f) && t5;
		if (QI (t0))
		{
			t5 = G->vr_agdt_ok >= (G->vr_agdt_n * 0.800000012f);
		}
		qc::VR_AGT_Check (Str (QI (t1)), float (t0 && t5));
		// if(vr_agdt_nost > 0)
		if (G->vr_agdt_nost > 0.0f)
		{
			// VR_AGT_Print(sprintf("downtug: %g tries had no state (dropped its weapon, never got there)", vr_agdt_nost));
			qc::VR_AGT_Print (Str (QI (bi::sprintf (qstr::downtug_g_tries_had_no_state, G->vr_agdt_nost).bits ())));
		}
		// VR_AGPT_Clear();
		qc::VR_AGPT_Clear ();
		// VR_AGPT_EmptyHand(p);
		qc::VR_AGPT_EmptyHand (Ent (p));
		// localcmd("-grabmain\n");
		bi::localcmd (qstr::grabmain_nl);
		// cvar_set("vr_mock_hand_to_absolute", "0");
		bi::cvar_set (qstr::vr_mock_hand_to_absolute, qstr::n0);
		// cvar_set("vr_mock_hand_pull", "0");
		bi::cvar_set (qstr::vr_mock_hand_pull, qstr::n0);
		// if(cvar_hget(cvarh_vr_agrunt_debug) == 0.5)
		t0 = qbi::cvar_hget (G->cvarh_vr_agrunt_debug) == 0.5f;
		if (QI (t0))
		{
			// cvar_set("vr_agrunt_debug", "0");
			bi::cvar_set (qstr::vr_agrunt_debug, qstr::n0);
		}
		// cvar_set("vr_agrunt_disarm_yank", "1");
		bi::cvar_set (qstr::vr_agrunt_disarm_yank, qstr::n1);
		// cvar_set("vr_agrunt_fall_keep_impact", ftos(vr_agdt_keep_impact));
		bi::cvar_set (qstr::vr_agrunt_fall_keep_impact, Str (QI (bi::ftos (G->vr_agdt_keep_impact).bits ())));
		// setorigin(p, vr_agdt_home);
		bi::setorigin (Ent (p), G->vr_agdt_home);
		// p.flags = p.flags - (p.flags & FL_NOTARGET);
		t0 = E (p)->flags - (float)((int)E (p)->flags & (int)G->VR_HANDGUARD_MAIN_);
		Ent (p).set (&qfields::flags, t0);
		// vr_agdt_m = 0;
		G->vr_agdt_m = 0.0f;
		// vr_agdt_ph = 0;
		G->vr_agdt_ph = 0.0f;
		// vr_agdt_try = 0;
		G->vr_agdt_try = 0.0f;
		// vr_agdt_ok = 0;
		G->vr_agdt_ok = 0.0f;
		// vr_agdt_n = 0;
		G->vr_agdt_n = 0.0f;
		// vr_agdt_stuck = 0;
		G->vr_agdt_stuck = 0.0f;
		// vr_agdt_none = 0;
		G->vr_agdt_none = 0.0f;
		// vr_agdt_nost = 0;
		G->vr_agdt_nost = 0.0f;
		// vr_agdt_won = 0;
		G->vr_agdt_won = 0.0f;
		// vr_agdt_yank = 0;
		G->vr_agdt_yank = 0.0f;
		// vr_agdt_lost = 0;
		G->vr_agdt_lost = 0.0f;
		// vr_agdt_wonsum = 0;
		G->vr_agdt_wonsum = 0.0f;
		if (qbi::cvar_hget (G->cvarh_scratch1) <= 0.0f && qbi::cvar_hget (G->cvarh_scratch2) <= 0.0f)
		{
			snprintf (hd.msg,
			          sizeof hd.msg,
			          "downtug: a hand going with the weapon it sees as its holder gets up: %d frames (%d or more), %d too "
			          "fast to take hold (none), the fastest %.2f m/s against it:",
			          hd.rode,
			          kLeastRode,
			          hd.fast,
			          hd.worst);
			qc::VR_AGT_Check (Str (PR_SetEngineString (hd.msg)), float (hd.rode >= kLeastRode && hd.fast == 0));
		}
		hd.rode = hd.fast = 0;
		hd.worst = 0.0f;
		// cvar_set("vr_agrunt_tug_downed_scale", ftos(vr_agdt_keep_scale));
		bi::cvar_set (qstr::vr_agrunt_tug_downed_scale, Str (QI (bi::ftos (G->vr_agdt_keep_scale).bits ())));
		// cvar_set("vr_agrunt_test", "0");
		bi::cvar_set (qstr::vr_agrunt_test, qstr::n0);
		// return;
		return;
	}
	// string name = sprintf("downtug %s %s %s %s", VR_AGDT_MName(vr_agdt_m), vr_agdt_ph ? "getting-up" : "down",
	t1 = qc::VR_AGDT_MName (G->vr_agdt_m).bits ();
	if (G->vr_agdt_ph != 0.0f)
	{
		ternary_77509 = qstr::getting_up.id ();
	}
	else
	{
		ternary_77509 = qstr::down.id ();
		// vr_agdt_try == 0 ? "stock" : vr_agdt_try == 1 ? "grip" : "barrel", VR_AGDT_PullName(vr_agdt_try));
	}
	if (G->vr_agdt_try == 0.0f)
	{
		ternary_77510 = qstr::stock.id ();
	}
	else
	{
		if (G->vr_agdt_try == 1.0f)
		{
			ternary_77511 = qstr::grip.id ();
		}
		else
		{
			ternary_77511 = qstr::barrel.id ();
		}
		ternary_77510 = ternary_77511;
	}
	I (OFS_RETURN) = qc::VR_AGDT_PullName (G->vr_agdt_try).id ();
	name = bi::sprintf (qstr::downtug_s_s_s_s, t1, ternary_77509, ternary_77510, F (OFS_RETURN)).id ();
	// if(vr_agt_step == 1)
	if (G->vr_agt_step == 1.0f)
	{
		// if(!g.takedamage || time < vr_agdt_t0 + 0.3)
		t0 = !E (g_)->takedamage;
		if (!QI (t0))
		{
			t1 = G->time < (G->vr_agdt_t0 + 0.300000012f);
		}
		if (t0 || t1)
		{
			// return; // (started)
			return;
		}
		// makevectors('0 1 0' * g.angles_y);
		bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (g_)->angles.y);
		// vector back = v_forward * -1;
		back = G->v_forward * -1.0f;
		// float r = 0;
		r = 0.0f;
		// entity oldself = self;
		oldself = G->self.ofs ();
		// if(vr_agdt_m == 0)
		switch (qcpp_case (G->vr_agdt_m))
		{
			case 0:
				// VR_Knockdown_Start(g);
				qc::VR_Knockdown_Start (Ent (g_));
				// r = ragdollshovetopple(g, back, 1, FALSE, 40);
				r = bi::ragdollshovetopple (Ent (g_), back, 1.0f, G->cVR_OffHand, 40.0f);
				// else if(vr_agdt_m == 1)
				break;
			case 1:
				// r = VR_KdTrig_Bump(VR_KDT_TACKLE, g, p, cvar_hget(cvarh_vr_kdtrig_tackle_weight), back, 1, "the test's charge");
				r = qc::VR_KdTrig_Bump (G->FL_CLIENT_,
				                        Ent (g_),
				                        Ent (p),
				                        qbi::cvar_hget (G->cvarh_vr_kdtrig_tackle_weight),
				                        back,
				                        1.0f,
				                        qstr::the_test_s_charge);
				// else if(vr_agdt_m == 2)
				break;
			case 2:
				// self = p;
				G->self = Ent (p);
				// r = VR_FoeGrab_Lift(g, cvar_hget(cvarh_vr_foegrab_lift_up), 1);
				r = qc::VR_FoeGrab_Lift (Ent (g_), qbi::cvar_hget (G->cvarh_vr_foegrab_lift_up), 1.0f);
				// self = oldself;
				G->self = Ent (oldself);
				// else
				// self = p;
				break;
			default:
				G->self = Ent (p);
				// r = VR_FoeGrab_Throw(g, g.angles_y + 90, -1);
				r = qc::VR_FoeGrab_Throw (Ent (g_), E (g_)->angles.y + 90.0f, -1.0f);
				// self = oldself;
				G->self = Ent (oldself);
				// vr_agdt_t0 = time;
				break;
		}
		G->vr_agdt_t0 = G->time;
		// vr_agt_step = 2;
		G->vr_agt_step = 2.0f;
		// return;
		return;
	}
	// float t = time - vr_agdt_t0;
	t = G->time - G->vr_agdt_t0;
	// if(vr_agt_step == 2)
	if (G->vr_agt_step == 2.0f)
	{
		// if(vr_agdt_m == 2 && t >= 0.35 && t - frametime < 0.35)
		t1 = t >= 0.349999994f;
		if (((G->vr_agdt_m == 2.0f) && t1) && (t - G->frametime) < 0.349999994f)
		{
			// ragdollfling(g, '0 0 -1' * u); // (let go: down onto the floor)
			bi::ragdollfling (Ent (g_), glm::vec3 (0.0f, 0.0f, -1.0f) * u);
		}
		// if(g.vr_knockdown)
		if (E (g_)->vr_knockdown != 0.0f)
		{
			// vr_agdt_wasdown = 1;
			G->vr_agdt_wasdown = 1.0f;
		}
		// if(!g.vr_ag_prop || t > 10 || (t > 2 && !vr_agdt_wasdown))
		t1 = t > 10.0f;
		t0 = QCPP_ENOT (E (g_)->vr_ag_prop) || t1;
		if (!QI (t0))
		{
			t1 = (t > 2.0f) && (!G->vr_agdt_wasdown);
		}
		if (t0 || t1)
		{
			// VR_AGT_Print(sprintf("%s: no state (%s; down %g, knockdown %g, %.1f s)", name, g.vr_ag_prop ? "never got there" :
			if (E (g_)->vr_ag_prop)
			{
				ternary_77518 = qstr::never_got_there.id ();
				// "it dropped its weapon", vr_agdt_wasdown, g.vr_knockdown, t));
			}
			else
			{
				ternary_77518 = qstr::it_dropped_its_weapon.id ();
			}
			qc::VR_AGT_Print (Str (QI (
			    bi::sprintf (qstr::s_no_state_s_down_g, name, ternary_77518, G->vr_agdt_wasdown, E (g_)->vr_knockdown, t)
			        .bits ())));
			// vr_agdt_nost = vr_agdt_nost + 1;
			G->vr_agdt_nost = G->vr_agdt_nost + 1.0f;
			// VR_AGDT_TryEnd(p, g);
			qc::VR_AGDT_TryEnd (Ent (p), Ent (g_));
			// return;
			return;
		}
		// float there = FALSE;
		there = 0.0f;
		// if(vr_agdt_ph == 0)
		if (G->vr_agdt_ph == 0.0f)
		{
			// vr_agdt_still = (g.vr_knockdown == 1 && vlen(g.vr_ag_fall_v) < VR_AGDT_STILL && t > 0.5) ? vr_agdt_still + 1 : 0;
			t0 = E (g_)->vr_knockdown == 1.0f;
			if (QI (t0))
			{
				t1 = qbi::vlen (E (g_)->vr_ag_fall_v) < G->IID_LAVA_NAILGUN_;
			}
			t0 = t0 && t1;
			if (t0 && (t > 0.5f))
			{
				ternary_77520 = G->vr_agdt_still + 1.0f;
			}
			else
			{
				ternary_77520 = 0.0f;
			}
			G->vr_agdt_still = ternary_77520;
			// there = vr_agdt_still >= 15;
			there = G->vr_agdt_still >= 15.0f;
			// else
			// there = (vr_agdt_wasdown && (g.vr_knockdown == 2 || !g.vr_knockdown)); // (its get-up begun, or just up)
		}
		else
		{
			t0 = G->vr_agdt_wasdown != 0.0f;
			if (QI (t0))
			{
				t0 = E (g_)->vr_knockdown == 2.0f;
				if (!QI (t0))
				{
					t1 = !E (g_)->vr_knockdown;
				}
				t0 = t0 || t1;
			}
			there = G->vr_agdt_wasdown && t0;
			// if(!there)
		}
		if (!QI (there))
		{
			// return;
			return;
		}
		// vr_agdt_kd0 = g.vr_knockdown;
		G->vr_agdt_kd0 = E (g_)->vr_knockdown;
		// VR_AG_WeaponLine(g.vr_ag_prop);
		qc::VR_AG_WeaponLine (E (g_)->vr_ag_prop);
		// vector pt = vr_ag_wa + (vr_ag_wb - vr_ag_wa) * VR_AGDT_Point(vr_agdt_try);
		v0 = G->vr_ag_wb - G->vr_ag_wa;
		v0 = v0 * qc::VR_AGDT_Point (G->vr_agdt_try);
		pt = G->vr_ag_wa + v0;
		// vector out = pt - g.origin;
		out = pt - E (g_)->origin;
		// out_z = 0;
		out.z = 0.0f;
		// if(vlen(out) < 1)
		t0 = qbi::vlen (out) < 1.0f;
		if (QI (t0))
		{
			// out = vr_agdt_home - g.origin;
			out = G->vr_agdt_home - E (g_)->origin;
			// out_z = 0;
			out.z = 0.0f;
		}
		// vector at = pt + normalize(out) * 28;
		v0 = qbi::normalize (out) * 28.0f;
		at = pt + v0;
		// at_z = p.origin_z;
		at.z = E (p)->origin.z;
		// setorigin(p, at);
		bi::setorigin (Ent (p), at);
		// p.velocity = '0 0 0';
		Ent (p).set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
		// cvar_set("vr_mock_hand_to_absolute", "1");
		bi::cvar_set (qstr::vr_mock_hand_to_absolute, qstr::n1);
		// vr_agdt_track = 0;
		G->vr_agdt_track = 0.0f;
		// vr_agt_step = 3;
		G->vr_agt_step = 3.0f;
		// return;
		return;
	}
	// if(vr_agt_step == 3)
	if (G->vr_agt_step == 3.0f)
	{
		// if(!g.vr_ag_prop)
		if (!E (g_)->vr_ag_prop)
		{
			// VR_AGT_Print(sprintf("%s: no state (its weapon gone before the press)", name));
			qc::VR_AGT_Print (Str (QI (bi::sprintf (qstr::s_no_state_its_weapon_gone, name).bits ())));
			// vr_agdt_nost = vr_agdt_nost + 1;
			G->vr_agdt_nost = G->vr_agdt_nost + 1.0f;
			// VR_AGDT_TryEnd(p, g);
			qc::VR_AGDT_TryEnd (Ent (p), Ent (g_));
			// return;
			return;
		}
		// VR_AG_WeaponLine(g.vr_ag_prop);
		qc::VR_AG_WeaponLine (E (g_)->vr_ag_prop);
		const glm::vec3 world = G->vr_ag_wa + (G->vr_ag_wb - G->vr_ag_wa) * qc::VR_AGDT_Point (G->vr_agdt_try);
		const glm::vec3 held = world - E (g_)->origin, hand = E (p)->handpos - E (p)->origin;
		const float most = kHandMost * qc::VRMetersToUnits () * G->frametime;
		const bool followed = G->vr_agdt_track > 0.0f; // (the frame before is this try's)
		const bool flies = followed && qbi::vlen (held - hd.at) > most;
		hd.rest = followed && qbi::vlen (hand - hd.hand) <= most * (kArrived / kHandMost) ? hd.rest + 1 : 0;
		hd.since = followed ? hd.since : G->time;
		if (followed && G->vr_agdt_ph == 1.0f)
		{
			// (A hand a frame behind it, and only while it goes on as it went: no hand follows one frame's jump.)
			// (Where it is drawn now, a hand's width along it: VR_AG_WeaponLine's is still the frame before's here.)
			const bool drawn = qc::VR_AG_DrawnFrame (E (g_)->vr_ag_prop) != 0.0f;
			const glm::vec3 seen = G->vr_ag_df_o + G->vr_ag_df_fw * 4.0f;
			const glm::vec3 goes = (seen - hd.seen) * (1.0f / G->frametime);
			if (drawn && G->vr_agdt_track > 2.0f && qbi::vlen (goes - hd.goes) < kSteady * qc::VRMetersToUnits () &&
			    qbi::vlen (goes) > kHandMost * qc::VRMetersToUnits ())
			{
				const float speed = qc::VR_AG_GrabSpeed (E (g_)->vr_ag_prop, Ent (p), seen, hd.goes - E (p)->velocity);
				hd.rode++;
				hd.fast += speed > qbi::cvar_hget (G->cvarh_vr_agrunt_grab_speed) ? 1 : 0;
				hd.worst = qbi::max_ (hd.worst, speed);
			}
			hd.goes = goes;
			hd.seen = seen;
		}
		if (followed && hd.stayed && !flies)
		{
			G->vr_agdt_track = qbi::min_ (G->vr_agdt_track, 12.0f - kSettle); // (it goes to the weapon again)
		}
		hd.at = held;
		hd.hand = hand;
		hd.stayed = flies;
		if (!flies)
		{
			// localcmd(sprintf("vr_mock_hand_to main agweaponpalm %g 0 either\n", VR_AGDT_Point(vr_agdt_try)));
			bi::localcmd (bi::sprintf (qstr::vr_mock_hand_to_main_agweaponpalm, qc::VR_AGDT_Point (G->vr_agdt_try)));
		}
		// vr_agdt_track = vr_agdt_track + 1;
		G->vr_agdt_track = G->vr_agdt_track + 1.0f;
		// float near = VR_AG_SegDist(p.handpos, p.handpos, vr_ag_wa, vr_ag_wb) <= 5;
		near_ = qc::VR_AG_SegDist (E (p)->handpos, E (p)->handpos, G->vr_ag_wa, G->vr_ag_wb) <= 5.0f && hd.rest >= kRest;
		// if(vr_agdt_track < 12 || (!near && vr_agdt_track < 90))
		t0 = G->vr_agdt_track < 12.0f;
		if (!QI (t0))
		{
			t1 = (!near_) && (G->time - hd.since < kMostFollow);
		}
		if (t0 || t1)
		{
			// return;
			return;
		}
		// if(!near)
		if (!QI (near_))
		{
			// VR_AG_SegDist(p.handpos, p.handpos, vr_ag_wa, vr_ag_wb)));
			F (OFS_RETURN) = qc::VR_AG_SegDist (E (p)->handpos, E (p)->handpos, G->vr_ag_wa, G->vr_ag_wb);
			qc::VR_AGT_Print (Str (QI (bi::sprintf (qstr::s_no_state_the_hand_never, name, F (OFS_RETURN)).bits ())));
			// vr_agdt_nost = vr_agdt_nost + 1;
			G->vr_agdt_nost = G->vr_agdt_nost + 1.0f;
			// VR_AGDT_TryEnd(p, g);
			qc::VR_AGDT_TryEnd (Ent (p), Ent (g_));
			// return;
			return;
		}
		// vr_agdt_kd1 = g.vr_knockdown;
		G->vr_agdt_kd1 = E (g_)->vr_knockdown;
		// vr_agdt_rag1 = isragdoll(g);
		G->vr_agdt_rag1 = bi::isragdoll (Ent (g_));
		// cvar_set("vr_agrunt_disarm_yank", "1");
		bi::cvar_set (qstr::vr_agrunt_disarm_yank, qstr::n1);
		// localcmd("+grabmain\n");
		bi::localcmd (qstr::grabmain_nl_2);
		// vr_agdt_press = time;
		G->vr_agdt_press = G->time;
		// vr_ag_tug_why = "";
		G->vr_ag_tug_why = qstr::empty;
		// vr_agt_step = 4;
		G->vr_agt_step = 4.0f;
		// return;
		return;
	}
	// float tp = time - vr_agdt_press;
	tp = G->time - G->vr_agdt_press;
	// float tug = g.vr_ag_tug_pl == p;
	tug = E (g_)->vr_ag_tug_pl.ofs () == p;
	// float hold = ragdollreach(p, cVR_MainHand) >= 0;
	hold = bi::ragdollreach (Ent (p), G->TRUE_) >= 0.0f;
	// float yours = p.weapon == WID_SHOTGUN;
	yours = E (p)->weapon == 4.0f;
	// if(tug)
	if (tug != 0.0f)
	{
		// vr_agdt_tugged = 1;
		G->vr_agdt_tugged = 1.0f;
	}
	// if(cvar_hget(cvarh_vr_agrunt_debug) >= 1 && tp < 0.06)
	t0 = qbi::cvar_hget (G->cvarh_vr_agrunt_debug) >= 1.0f;
	if (t0 && (tp < 0.0599999987f))
	{
		// p.mainhand_held ? p.mainhand_held.classname : "nothing", g.vr_ag_prop ? "held" : "gone", tug, vr_ag_tug_why));
		if (E (p)->mainhand_held)
		{
			ternary_77535 = E (E (p)->mainhand_held)->classname.id ();
		}
		else
		{
			ternary_77535 = qstr::nothing.id ();
		}
		if (E (g_)->vr_ag_prop)
		{
			ternary_77536 = qstr::held.id ();
		}
		else
		{
			ternary_77536 = qstr::gone.id ();
		}
		qc::VR_AGT_Print (Str (QI (
		    bi::sprintf (qstr::downtug_3f_s_your_weapon_g, tp, E (p)->weapon, ternary_77535, ternary_77536, tug, G->vr_ag_tug_why)
		        .bits ())));
	}
	// if(tp > 0.05)
	if (tp > 0.0500000007f)
	{
		// float speed = vr_agdt_try == 0 ? 0.6 : vr_agdt_try == 1 ? 3 : 0;
		if (G->vr_agdt_try == 0.0f)
		{
			ternary_77538 = 0.600000024f;
		}
		else
		{
			if (G->vr_agdt_try == 1.0f)
			{
				ternary_77539 = 3.0f;
			}
			else
			{
				ternary_77539 = 0.0f;
			}
			ternary_77538 = ternary_77539;
		}
		speed = ternary_77538;
		// cvar_set("vr_mock_hand_pull", ftos(min(1, (tp - 0.05) * speed)));
		bi::cvar_set (qstr::vr_mock_hand_pull,
		              Str (QI (bi::ftos (qbi::min_ (1.0f, (tp - 0.0500000007f) * speed)).bits ())));
		// if(vr_agdt_try == 2 && tp < 2.05)
		if ((G->vr_agdt_try == 2.0f) && (tp < 2.04999995f))
		{
			// vector away = p.origin - g.origin;
			away = E (p)->origin - E (g_)->origin;
			// away_z = 0;
			away.z = 0.0f;
			// setorigin(p, p.origin + normalize(away) * 0.5 * frametime * u);
			v0 = E (p)->origin;
			v1 = qbi::normalize (away) * 0.5f;
			bi::setorigin (Ent (p), v0 + ((v1 * G->frametime) * u));
		}
		// string outcome = "";
	}
	outcome = qstr::empty.id ();
	// if(yours)
	if (yours != 0.0f)
	{
		// outcome = vr_agdt_tugged ? "won" : "yours at once";
		if (G->vr_agdt_tugged != 0.0f)
		{
			ternary_77544 = qstr::won.id ();
		}
		else
		{
			ternary_77544 = qstr::yours_at_once.id ();
		}
		outcome = ternary_77544;
		// else if(!tug && !hold && tp > 0.15 && vr_agdt_tugged)
	}
	else
	{
		t0 = (!tug) && (!hold);
		if ((t0 && (tp > 0.150000006f)) && G->vr_agdt_tugged)
		{
			// outcome = "let go";
			outcome = qstr::let_go.id ();
			// else if(!tug && !hold && tp > 0.3 && !vr_agdt_tugged)
		}
		else
		{
			t0 = (!tug) && (!hold);
			t0 = t0 && (tp > 0.300000012f);
			if (t0 && (!G->vr_agdt_tugged))
			{
				// outcome = "nothing";
				outcome = qstr::nothing.id ();
				// else if(tp > 7 && !tug && !g.vr_ag_prop)
			}
			else
			{
				t1 = !tug;
				// (foeshove5: also with its weapon still in its hand, while the hand holds its body and it is down: a
				// held enemy that is down doesn't break free on the timer any more ("Held Enemies Shove You Off": only
				// one that stands shoves), so that hold lasts until the hand opens; origin/next's timer ended it at
				// 6.2 s, "nothing". Standing and still held at 7 s stays STUCK: its shove is due by then.)
				if (((tp > 7.0f) && t1) && (QCPP_ENOT (E (g_)->vr_ag_prop) || (hold && E (g_)->vr_knockdown != 0.0f)))
				{
					// outcome = "took its body";
					outcome = qstr::took_its_body.id ();
					// else if(tp > 7)
				}
				else if (tp > 7.0f)
				{
					// outcome = "STUCK";
					outcome = qstr::stuck.id ();
				}
				// if(outcome == "")
			}
		}
	}
	if (QCPP_SEQ (outcome, qstr::empty))
	{
		// return;
		return;
	}
	// string s1 = sprintf("%s: %s after %.2f s (%s; tug %g, hold %g; ", name, outcome, tp, vr_ag_tug_why, tug, hold);
	s1_77545 = bi::sprintf (qstr::s_s_after_2f_s_s, name, outcome, tp, G->vr_ag_tug_why, tug, hold).id ();
	// g.vr_ag_prop ? "held" : "gone");
	if (E (g_)->vr_ag_prop)
	{
		ternary_77547 = qstr::held.id ();
	}
	else
	{
		ternary_77547 = qstr::gone.id ();
	}
	s2_77546 = bi::sprintf (qstr::knockdown_g_at_the_press_g, G->vr_agdt_kd0, G->vr_agdt_kd1, G->vr_agdt_rag1, ternary_77547)
	               .id ();
	// VR_AGT_Print(strcat(strcat(s1, s2), sprintf("your hand holds %s)", p.mainhand_held ? p.mainhand_held.classname :
	t1 = bi::strcat (Str (s1_77545), Str (s2_77546)).bits ();
	if (E (p)->mainhand_held)
	{
		ternary_77548 = E (E (p)->mainhand_held)->classname.id ();
		// "nothing")));
	}
	else
	{
		ternary_77548 = qstr::nothing.id ();
	}
	bi::sprintf (qstr::your_hand_holds_s, ternary_77548);
	qc::VR_AGT_Print (Str (QI (bi::strcat (Str (QI (t1)), Str (QI (F (OFS_RETURN)))).bits ())));
	// vr_agdt_n = vr_agdt_n + 1;
	G->vr_agdt_n = G->vr_agdt_n + 1.0f;
	// if(outcome == "won") { vr_agdt_won = vr_agdt_won + 1; vr_agdt_wonsum = vr_agdt_wonsum + tp; vr_agdt_ok = vr_agdt_ok + 1; }
	if (QCPP_SEQ (outcome, qstr::won))
	{
		G->vr_agdt_won = G->vr_agdt_won + 1.0f;
		G->vr_agdt_wonsum = G->vr_agdt_wonsum + tp;
		G->vr_agdt_ok = G->vr_agdt_ok + 1.0f;
		// else if(outcome == "yours at once") { vr_agdt_yank = vr_agdt_yank + 1; vr_agdt_ok = vr_agdt_ok + 1; }
	}
	else if (QCPP_SEQ (outcome, qstr::yours_at_once))
	{
		G->vr_agdt_yank = G->vr_agdt_yank + 1.0f;
		G->vr_agdt_ok = G->vr_agdt_ok + 1.0f;
		// else if(outcome == "let go") { vr_agdt_lost = vr_agdt_lost + 1; vr_agdt_ok = vr_agdt_ok + 1; }
	}
	else if (QCPP_SEQ (outcome, qstr::let_go))
	{
		G->vr_agdt_lost = G->vr_agdt_lost + 1.0f;
		G->vr_agdt_ok = G->vr_agdt_ok + 1.0f;
		// else if(outcome == "STUCK") { vr_agdt_stuck = vr_agdt_stuck + 1; }
	}
	else if (QCPP_SEQ (outcome, qstr::stuck))
	{
		G->vr_agdt_stuck = G->vr_agdt_stuck + 1.0f;
		// else { vr_agdt_none = vr_agdt_none + 1; }
	}
	else
	{
		G->vr_agdt_none = G->vr_agdt_none + 1.0f;
		// VR_AGDT_TryEnd(p, g);
	}
	qc::VR_AGDT_TryEnd (Ent (p), Ent (g_));
	// };
}

// vr_armedgrunt_downtug_test.qc:392
float VR_AGWS_Wid (float c)
{
	const FnFrame frame (fnum::VR_AGWS_Wid);
	float ternary, ternary_77501, ternary_77502, ternary_77503, ternary_77504;
	// return c == 0 ? WID_SHOTGUN : c == 1 ? WID_NAILGUN : c == 2 ? WID_AXE : c == 3 ? WID_SWORD : c == 4 ? WID_CHAINSAW :
	if (c == 0.0f)
	{
		ternary = 4.0f;
		// WID_SUPER_SHOTGUN;
		return ternary;
	}
	// return c == 0 ? WID_SHOTGUN : c == 1 ? WID_NAILGUN : c == 2 ? WID_AXE : c == 3 ? WID_SWORD : c == 4 ? WID_CHAINSAW :
	if (c == 1.0f)
	{
		ternary_77501 = 6.0f;
	}
	else
	{
		if (c == 2.0f)
		{
			ternary_77502 = 2.0f;
		}
		else
		{
			if (c == 3.0f)
			{
				ternary_77503 = 13.0f;
			}
			else
			{
				if (c == 4.0f)
				{
					ternary_77504 = 14.0f;
					// WID_SUPER_SHOTGUN;
				}
				else
				{
					ternary_77504 = 5.0f;
				}
				ternary_77503 = ternary_77504;
			}
			ternary_77502 = ternary_77503;
		}
		ternary_77501 = ternary_77502;
	}
	ternary = ternary_77501;
	return ternary;
}

// vr_armedgrunt_downtug_test.qc:397
Str VR_AGWS_SName (float s)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGWS_SName);
	int ternary, ternary_77501, ternary_77502, ternary_77503, ternary_77504;
	// return s == 0 ? "pellet" : s == 1 ? "revolver slug" : s == 2 ? "nail" : s == 3 ? "super shotgun (14 pellets)" :
	if (s == 0.0f)
	{
		ternary = qstr::pellet.id ();
		// s == 4 ? "pellet at its head" : "nail at its head";
		return Str (ternary);
	}
	// return s == 0 ? "pellet" : s == 1 ? "revolver slug" : s == 2 ? "nail" : s == 3 ? "super shotgun (14 pellets)" :
	if (s == 1.0f)
	{
		ternary_77501 = qstr::revolver_slug.id ();
	}
	else
	{
		if (s == 2.0f)
		{
			ternary_77502 = qstr::nail.id ();
		}
		else
		{
			if (s == 3.0f)
			{
				ternary_77503 = qstr::super_shotgun_14_pellets.id ();
				// s == 4 ? "pellet at its head" : "nail at its head";
			}
			else
			{
				if (s == 4.0f)
				{
					ternary_77504 = qstr::pellet_at_its_head.id ();
				}
				else
				{
					ternary_77504 = qstr::nail_at_its_head.id ();
				}
				ternary_77503 = ternary_77504;
			}
			ternary_77502 = ternary_77503;
		}
		ternary_77501 = ternary_77502;
	}
	ternary = ternary_77501;
	return Str (ternary);
}

// vr_armedgrunt_downtug_test.qc:404
void VR_AGWS_Fire (glm::vec3 from, glm::vec3 dir)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGWS_Fire);
	float n, ternary, ternary_77515;
	int pl;
	glm::vec3 spread, ternary_77512;
	bool t0;
	// entity pl = vr_agt_player;
	pl = G->vr_agt_player.ofs ();
	// entity oldself = self;
	// self = pl;
	const SelfScope selfScope {Ent (pl)};
	// if(vr_agws_s == 1)
	if (G->vr_agws_s == 1.0f)
	{
		// VR_Revolver_SlugFrom(from, dir, 400);
		qc::VR_Revolver_SlugFrom (from, dir, 400.0f);
		// else if(vr_agws_s == 2 || vr_agws_s == 5)
	}
	else if ((G->vr_agws_s == 2.0f) || (G->vr_agws_s == 5.0f))
	{
		// vr_agws_nail = launch_spike(from, dir);
		G->vr_agws_nail = qc::launch_spike (from, dir);
		// if(cvar_hget(cvarh_scratch3) > 0)
		t0 = qbi::cvar_hget (G->cvarh_scratch3) > 0.0f;
		if (t0)
		{
			// traceline(from, from + dir * 30, FALSE, pl);
			bi::traceline (from, from + (dir * 30.0f), G->cVR_OffHand, Ent (pl));
			// vr_agws_nail.origin, trace_fraction, trace_ent.classname, trace_startsolid));
			qc::VR_AGT_Print (Str (QI (
			    bi::sprintf (qstr::weaponshot_nail_from_v_dir_v,
			                 from,
			                 dir,
			                 E (G->vr_agws_nail)->origin,
			                 G->trace_fraction,
			                 E (G->trace_ent)->classname.bits (),
			                 G->trace_startsolid)
			        .bits ())));
		}
		// else
		// float n = vr_agws_s == 3 ? 14 : 1;
	}
	else
	{
		if (G->vr_agws_s == 3.0f)
		{
			ternary = 14.0f;
		}
		else
		{
			ternary = 1.0f;
		}
		n = ternary;
		// vector spread = vr_agws_s == 3 ? '0.035 0.025 0' : '0 0 0';
		if (G->vr_agws_s == 3.0f)
		{
			ternary_77512 = glm::vec3 (0.0350000001f, 0.0250000004f, 0.0f);
		}
		else
		{
			ternary_77512 = glm::vec3 (0.0f, 0.0f, 0.0f);
		}
		spread = ternary_77512;
		// vr_pellet_damage = cvar_hget(vr_agws_s == 3 ? cvarh_vr_dmg_super_shotgun : cvarh_vr_dmg_shotgun);
		if (G->vr_agws_s == 3.0f)
		{
			ternary_77515 = G->cvarh_vr_dmg_super_shotgun;
		}
		else
		{
			ternary_77515 = G->cvarh_vr_dmg_shotgun;
		}
		G->vr_pellet_damage = qbi::cvar_hget (ternary_77515);
		// VR_DamageCredit_FromHand(pl, pl, cVR_MainHand);
		qc::VR_DamageCredit_FromHand (Ent (pl), Ent (pl), G->TRUE_);
		// VR_Hit_Begin(QVR_HITKIND_SHOT, cVR_MainHand, '0 0 0', dir);
		qc::VR_Hit_Begin (G->AID_LAVA_NAILS_, G->TRUE_, glm::vec3 (0.0f, 0.0f, 0.0f), dir);
		// vr_tracer_hand = cVR_MainHand;
		G->vr_tracer_hand = G->TRUE_;
		// vr_tracer_from = from;
		G->vr_tracer_from = from;
		// FireBulletsImpl(n, dir, spread, from, 400, FALSE);
		qc::FireBulletsImpl (n, dir, spread, from, 400.0f, G->cVR_OffHand, G->vr_agws_s != 3.f);
		// VR_Hit_End();
		qc::VR_Hit_End ();
		// vr_pellet_damage = 0;
		G->vr_pellet_damage = 0.0f;
		// self = oldself;
	}
	// };
}

// vr_armedgrunt_downtug_test.qc:439
void VR_AGWS_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGWS_Frame);
	float t1 = F (77533); // (read before written on a path: the VM's slot)
	float t2 = F (77534); // (read before written on a path: the VM's slot)
	float bt, ternary, ternary_77519, dmg, stopped, first, ternary_77524, ternary_77525, ok, judged, t0;
	int p, g_, w, a, b, ternary_77527, ternary_77528, ternary_77531;
	glm::vec3 mid, chest, dir, from, head;
	// entity p = vr_agt_player;
	p = G->vr_agt_player.ofs ();
	// entity g = vr_agt_grunt;
	g_ = G->vr_agt_grunt.ofs ();
	// if(vr_agt_step == 0)
	if (G->vr_agt_step == 0.0f)
	{
		// if(vr_agws_w == 0 && vr_agws_s == 0 && vr_agws_block == 0)
		t0 = (G->vr_agws_w == 0.0f) && (G->vr_agws_s == 0.0f);
		if (t0 && (G->vr_agws_block == 0.0f))
		{
			// vr_agws_keep_block = cvar_hget(cvarh_vr_agrunt_shotdisarm_block);
			G->vr_agws_keep_block = qbi::cvar_hget (G->cvarh_vr_agrunt_shotdisarm_block);
			// vr_agws_keep_chance = cvar_hget(cvarh_vr_agrunt_shotdisarm_chance);
			G->vr_agws_keep_chance = qbi::cvar_hget (G->cvarh_vr_agrunt_shotdisarm_chance);
			// vr_agws_keep_scale = cvar_hget(cvarh_vr_agrunt_shotdisarm_chance_scale);
			G->vr_agws_keep_scale = qbi::cvar_hget (G->cvarh_vr_agrunt_shotdisarm_chance_scale);
			// cvar_set("vr_agrunt_shotdisarm_chance", "0"); // (its weapon stays in its hand: every shot on it)
			bi::cvar_set (qstr::vr_agrunt_shotdisarm_chance, qstr::n0);
			// cvar_set("vr_agrunt_shotdisarm_chance_scale", "0");
			bi::cvar_set (qstr::vr_agrunt_shotdisarm_chance_scale, qstr::n0);
			// VR_Test_Nest("agtest", VR_TEST_LOUD); // (its own tally)
			qc::VR_Test_Nest (qstr::agtest, G->TRUE_);
		}
		// if(vr_agws_w > 5)
		if (G->vr_agws_w > 5.0f)
		{
			// cvar_set("vr_agrunt_shotdisarm_block", ftos(vr_agws_keep_block));
			bi::cvar_set (qstr::vr_agrunt_shotdisarm_block, Str (QI (bi::ftos (G->vr_agws_keep_block).bits ())));
			// cvar_set("vr_agrunt_shotdisarm_chance", ftos(vr_agws_keep_chance));
			bi::cvar_set (qstr::vr_agrunt_shotdisarm_chance, Str (QI (bi::ftos (G->vr_agws_keep_chance).bits ())));
			// cvar_set("vr_agrunt_shotdisarm_chance_scale", ftos(vr_agws_keep_scale));
			bi::cvar_set (qstr::vr_agrunt_shotdisarm_chance_scale, Str (QI (bi::ftos (G->vr_agws_keep_scale).bits ())));
			// VR_Test_VerdictPart("weaponshot:");
			qc::VR_Test_VerdictPart (qstr::weaponshot);
			// VR_Test_Unnest();
			qc::VR_Test_Unnest ();
			// VR_AGPT_Clear();
			qc::VR_AGPT_Clear ();
			// p.flags = p.flags - (p.flags & FL_NOTARGET);
			t0 = E (p)->flags - (float)((int)E (p)->flags & (int)G->VR_HANDGUARD_MAIN_);
			Ent (p).set (&qfields::flags, t0);
			// vr_agws_w = 0;
			G->vr_agws_w = 0.0f;
			// vr_agws_s = 0;
			G->vr_agws_s = 0.0f;
			// vr_agws_block = 0;
			G->vr_agws_block = 0.0f;
			// cvar_set("vr_agrunt_test", "0");
			bi::cvar_set (qstr::vr_agrunt_test, qstr::n0);
			// return;
			return;
		}
		// p.flags = p.flags | FL_NOTARGET;
		Ent (p).set (&qfields::flags, (float)((int)E (p)->flags | (int)G->VR_HANDGUARD_MAIN_));
		// cvar_set("vr_agrunt_shotdisarm_block", ftos(vr_agws_block));
		bi::cvar_set (qstr::vr_agrunt_shotdisarm_block, Str (QI (bi::ftos (G->vr_agws_block).bits ())));
		// VR_AGPT_Clear();
		qc::VR_AGPT_Clear ();
		// vr_agt_grunt = g = VR_AGT_Spawn(VR_AGWS_Wid(vr_agws_w), 200);
		I (OFS_RETURN) = qc::VR_AGT_Spawn (qc::VR_AGWS_Wid (G->vr_agws_w), 200.0f).ofs ();
		g_ = I (OFS_RETURN);
		G->vr_agt_grunt = Ent (I (OFS_RETURN));
		// g.health = 5000;
		Ent (g_).set (&qfields::health, 5000.0f);
		// vr_agws_until = time + 0.4;
		G->vr_agws_until = G->time + 0.400000006f;
		// vr_agt_step = 1;
		G->vr_agt_step = 1.0f;
		// return;
		return;
	}
	// if(cvar_hget(cvarh_scratch3) > 0 && vr_agws_nail && vr_agws_nail.classname == "spike" && vr_agt_step == 2)
	t0 = qbi::cvar_hget (G->cvarh_scratch3) > 0.0f;
	t0 = (t0 && G->vr_agws_nail.bits ()) && QCPP_SEQ (E (G->vr_agws_nail)->classname, qstr::spike);
	t1 = G->vr_agt_step == 2.0f;
	if (t0 && t1)
	{
		// vlen(vr_agws_nail.origin - g.vr_ag_prop.origin), vlen(vr_agws_nail.origin - g.origin), vr_agws_nail.enemy.classname));
		t0 = qbi::vlen (E (G->vr_agws_nail)->origin - E (E (g_)->vr_ag_prop)->origin);
		F (OFS_RETURN) = qbi::vlen (E (G->vr_agws_nail)->origin - E (g_)->origin);
		t1 = E (G->vr_agws_nail)->enemy.bits ();
		qc::VR_AGT_Print (Str (QI (bi::sprintf (qstr::weaponshot_nail_at_v_1f_from,
		                                        E (G->vr_agws_nail)->origin,
		                                        t0,
		                                        F (OFS_RETURN),
		                                        E (QI (t1))->classname.bits ())
		                               .bits ())));
	}
	// if(time < vr_agws_until)
	if (G->time < G->vr_agws_until)
	{
		// return;
		return;
	}
	// entity w = g.vr_ag_prop;
	w = E (g_)->vr_ag_prop.ofs ();
	// if(vr_agt_step == 1)
	if (G->vr_agt_step == 1.0f)
	{
		// if(!w || !g.takedamage)
		t0 = QCPP_ENOT (w);
		if (!QI (t0))
		{
			t1 = !E (g_)->takedamage;
		}
		if (t0 || t1)
		{
			// VR_AGT_Print(sprintf("weaponshot %s: no weapon", VR_AGT_Name(VR_AGWS_Wid(vr_agws_w))));
			I (OFS_RETURN) = qc::VR_AGT_Name (qc::VR_AGWS_Wid (G->vr_agws_w)).id ();
			qc::VR_AGT_Print (Str (QI (bi::sprintf (qstr::weaponshot_s_no_weapon, F (OFS_RETURN)).bits ())));
			// VR_Test_Count(FALSE);
			qc::VR_Test_Count (G->cVR_OffHand);
			// vr_agws_w = vr_agws_w + 1;
			G->vr_agws_w = G->vr_agws_w + 1.0f;
			// vr_agt_step = 0;
			G->vr_agt_step = 0.0f;
			// return;
			return;
		}
		// VR_AG_WeaponLine(w);
		qc::VR_AG_WeaponLine (Ent (w));
		// vector mid = vr_ag_wa + (vr_ag_wb - vr_ag_wa) * 0.7; // (past its grip hand, short of its muzzle)
		mid = G->vr_ag_wa + ((G->vr_ag_wb - G->vr_ag_wa) * 0.699999988f);
		// vector chest = g.origin + '0 0 1' * (g.maxs_z * 0.35);
		chest = E (g_)->origin + (glm::vec3 (0.0f, 0.0f, 1.0f) * (E (g_)->maxs.z * 0.349999994f));
		// vector dir = chest - mid;
		dir = chest - mid;
		// if(vlen(dir) < 4)
		t0 = qbi::vlen (dir) < 4.0f;
		if (QI (t0))
		{
			// dir = g.origin - p.origin;
			dir = E (g_)->origin - E (p)->origin;
			// dir_z = 0;
			dir.z = 0.0f;
		}
		// dir = normalize(dir);
		dir = qbi::normalize (dir);
		// vector from = mid - dir * 96;
		from = mid - (dir * 96.0f);
		// traceline(from, mid, TRUE, p);
		bi::traceline (from, mid, G->TRUE_, Ent (p));
		// if(trace_startsolid || trace_fraction < 1)
		if (G->trace_startsolid || (G->trace_fraction < 1.0f))
		{
			// dir = normalize(mid - (p.origin + p.view_ofs));
			dir = qbi::normalize (mid - (E (p)->origin + E (p)->view_ofs));
			// from = mid - dir * 96;
			from = mid - (dir * 96.0f);
		}
		// if(vr_agws_s >= 4)
		if (G->vr_agws_s >= 4.0f)
		{
			// vector head = g.origin + '0 0 1' * (g.maxs_z - 5);
			head = E (g_)->origin + (glm::vec3 (0.0f, 0.0f, 1.0f) * (E (g_)->maxs.z - 5.0f));
			// from = p.origin + p.view_ofs;
			from = E (p)->origin + E (p)->view_ofs;
			// dir = normalize(head - from);
			dir = qbi::normalize (head - from);
			// from = head - dir * 96;
			from = head - (dir * 96.0f);
		}
		// float bt = hitmodel_segment(g, from, from + dir * 300, 0, HITCLASS_GUNS);
		bt = bi::hitmodel_segment (Ent (g_), from, from + (dir * 300.0f), 0.0f, G->cVR_OffHand);
		// vr_agws_body = bt < 0 ? 999 : bt * 300 - 96; // (its body met this far beyond the weapon's line: negative before it)
		if (bt < 0.0f)
		{
			ternary = 999.0f;
		}
		else
		{
			ternary = (bt * 300.0f) - 96.0f;
		}
		G->vr_agws_body = ternary;
		// vr_agws_h0 = g.health;
		G->vr_agws_h0 = E (g_)->health;
		// vr_agws_ab0 = vr_ags_absorbed;
		G->vr_agws_ab0 = G->vr_ags_absorbed;
		// VR_AGWS_Fire(from, dir);
		qc::VR_AGWS_Fire (from, dir);
		// vr_agws_until = time + ((vr_agws_s == 2 || vr_agws_s == 5) ? 0.3 : 0.1);
		if ((G->vr_agws_s == 2.0f) || (G->vr_agws_s == 5.0f))
		{
			ternary_77519 = 0.300000012f;
		}
		else
		{
			ternary_77519 = 0.100000001f;
		}
		G->vr_agws_until = G->time + ternary_77519;
		// vr_agt_step = 2;
		G->vr_agt_step = 2.0f;
		// return;
		return;
	}
	// float dmg = vr_agws_h0 - g.health;
	dmg = G->vr_agws_h0 - E (g_)->health;
	// float stopped = vr_ags_absorbed - vr_agws_ab0;
	stopped = G->vr_ags_absorbed - G->vr_agws_ab0;
	// string a = sprintf("weaponshot %s, %s, block %g: damage %g, stopped %g", VR_AGT_Name(VR_AGWS_Wid(vr_agws_w)),
	// VR_AGWS_SName(vr_agws_s), vr_agws_block, dmg, stopped);
	t0 = qc::VR_AGT_Name (qc::VR_AGWS_Wid (G->vr_agws_w)).bits ();
	I (OFS_RETURN) = qc::VR_AGWS_SName (G->vr_agws_s).id ();
	a = bi::sprintf (qstr::weaponshot_s_s_block_g_damage, t0, F (OFS_RETURN), G->vr_agws_block, dmg, stopped).id ();
	// float first = (vr_agws_body < -1 && vr_agws_body > -90) ? 2 : ((vr_agws_body > 1 || vr_agws_body <= -90) ? 1 : 0);
	if ((G->vr_agws_body < -1.0f) && (G->vr_agws_body > -90.0f))
	{
		ternary_77524 = 2.0f;
	}
	else
	{
		if ((G->vr_agws_body > 1.0f) || (G->vr_agws_body <= -90.0f))
		{
			ternary_77525 = 1.0f;
		}
		else
		{
			ternary_77525 = 0.0f;
		}
		ternary_77524 = ternary_77525;
	}
	first = ternary_77524;
	// string b = sprintf(" (its body %s: %.1f units past the weapon's line)", first == 1 ? "behind it" : first == 2 ?
	if (first == 1.0f)
	{
		ternary_77527 = qstr::behind_it.id ();
	}
	else
	{
		if (first == 2.0f)
		{
			// "in front (a hand or arm)" : "at it", vr_agws_body);
			ternary_77528 = qstr::in_front_a_hand_or_arm.id ();
		}
		else
		{
			ternary_77528 = qstr::at_it.id ();
		}
		ternary_77527 = ternary_77528;
	}
	b = bi::sprintf (qstr::its_body_s_1f_units_past, ternary_77527, G->vr_agws_body).id ();
	// float ok = TRUE;
	ok = G->TRUE_;
	// float judged = vr_agws_block == 1 || vr_agws_s >= 4;
	judged = (G->vr_agws_block == 1.0f) || (G->vr_agws_s >= 4.0f);
	// if(vr_agws_s >= 4)
	if (G->vr_agws_s >= 4.0f)
	{
		// ok = (dmg > 0 && stopped == 0); // (clear of the weapon: the body as ever)
		ok = (dmg > 0.0f) && (stopped == 0.0f);
		// else if(vr_agws_block == 1 && vr_agws_s == 3)
	}
	else
	{
		t1 = G->vr_agws_s == 3.0f;
		if ((G->vr_agws_block == 1.0f) && t1)
		{
			// ok = (stopped >= 1 && (stopped == 14 || dmg < (14 - stopped + 1) * cvar_hget(cvarh_vr_dmg_super_shotgun) * 3));
			t0 = stopped >= 1.0f;
			if (QI (t0))
			{
				t1 = stopped == 14.0f;
				if (!QI (t1))
				{
					t2 = (14.0f - stopped) + 1.0f;
					t2 = t2 * qbi::cvar_hget (G->cvarh_vr_dmg_super_shotgun);
					t2 = dmg < (t2 * 3.0f);
				}
				t1 = t1 || t2;
			}
			ok = t0 && t1;
			// else if(vr_agws_block == 1 && first == 1)
		}
		else if ((G->vr_agws_block == 1.0f) && (first == 1.0f))
		{
			// ok = (dmg == 0 && stopped == 1);
			ok = (dmg == 0.0f) && (stopped == 1.0f);
			// else if(vr_agws_block == 1 && first == 2)
		}
		else if ((G->vr_agws_block == 1.0f) && (first == 2.0f))
		{
			// ok = (stopped == 0 && dmg > 0); // (its hand first: the body's, hurt)
			ok = (stopped == 0.0f) && (dmg > 0.0f);
			// else if(vr_agws_block == 1)
		}
		else if (G->vr_agws_block == 1.0f)
		{
			// judged = FALSE;
			judged = G->cVR_OffHand;
		}
		// if(judged)
	}
	if (judged != 0.0f)
	{
		// VR_AGT_Print(strcat(strcat(a, b), ok ? ": PASS" : ": FAIL"));
		t1 = bi::strcat (Str (a), Str (b)).bits ();
		if (ok != 0.0f)
		{
			ternary_77531 = qstr::pass.id ();
		}
		else
		{
			ternary_77531 = qstr::fail.id ();
		}
		qc::VR_AGT_Print (Str (QI (bi::strcat (Str (QI (t1)), Str (ternary_77531)).bits ())));
		// VR_Test_Count(ok);
		qc::VR_Test_Count (ok);
		// else
		// VR_AGT_Print(strcat(strcat(a, b), " (before)"));
	}
	else
	{
		qc::VR_AGT_Print (Str (QI (bi::strcat (bi::strcat (Str (a), Str (b)), qstr::before).bits ())));
		// if(vr_agws_s < 4 && vr_agws_block == 0)
	}
	if ((G->vr_agws_s < 4.0f) && (G->vr_agws_block == 0.0f))
	{
		// vr_agws_block = 1;
		G->vr_agws_block = 1.0f;
		// else
		// vr_agws_block = 0;
	}
	else
	{
		G->vr_agws_block = 0.0f;
		// vr_agws_s = vr_agws_s + 1;
		G->vr_agws_s = G->vr_agws_s + 1.0f;
		// if(vr_agws_s > 5)
		if (G->vr_agws_s > 5.0f)
		{
			// vr_agws_s = 0;
			G->vr_agws_s = 0.0f;
			// vr_agws_w = vr_agws_w + 1;
			G->vr_agws_w = G->vr_agws_w + 1.0f;
		}
		// if(vr_agws_s >= 4)
	}
	if (G->vr_agws_s >= 4.0f)
	{
		// vr_agws_block = 1;
		G->vr_agws_block = 1.0f;
	}
	// vr_agt_step = 0;
	G->vr_agt_step = 0.0f;
	// };
}

// vr_armedgrunt_downtug_test.qc:596
void VR_AGDT_Frame (float t)
{
	const FnFrame frame (fnum::VR_AGDT_Frame);
	// if(t == 74) { VR_AGDT_Down(); }
	if (t == 74.0f)
	{
		qc::VR_AGDT_Down ();
		// };
		return;
	}
	// else if(t == 75) { VR_AGWS_Frame(); }
	if (t == 75.0f)
	{
		qc::VR_AGWS_Frame ();
	}
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_AGDT_MName ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_AGDT_MName (F (OFS_PARM0)).id ();
}
void VR_AGDT_Point ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AGDT_Point (F (OFS_PARM0));
}
void VR_AGDT_PullName ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_AGDT_PullName (F (OFS_PARM0)).id ();
}
void VR_AGDT_Next ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AGDT_Next ();
}
void VR_AGDT_TryEnd ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGDT_TryEnd (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)));
	QCPP_DONEG ();
}
void VR_AGDT_Down ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGDT_Down ();
	QCPP_DONEG ();
}
void VR_AGWS_Wid ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AGWS_Wid (F (OFS_PARM0));
}
void VR_AGWS_SName ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_AGWS_SName (F (OFS_PARM0)).id ();
}
void VR_AGWS_Fire ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGWS_Fire (QV (OFS_PARM0), QV (OFS_PARM1));
	QCPP_DONEG ();
}
void VR_AGWS_Frame ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGWS_Frame ();
	QCPP_DONEG ();
}
void VR_AGDT_Frame ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGDT_Frame (F (OFS_PARM0));
	QCPP_DONEG ();
}
} // namespace qct

#endif // QVR_TESTS
