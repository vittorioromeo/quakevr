// vr_armedgrunt_raggrab_test.cpp -- the game code of QuakeC's vr_armedgrunt_raggrab_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "decls/vr_armedgrunt.h"
#include "decls/vr.h"
#include "decls/vr_armedgrunt_play.h"
#include "decls/vr_wpnholster.h"
#include "gview/vr_armedgrunt_raggrab_test.h"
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
constexpr int VR_AGRB_Trig = 20994;
constexpr int VR_AGRB_Point = 20995;
constexpr int VR_AGRB_Pt = 20996;
constexpr int VR_AGRB_Bone = 20997;
constexpr int VR_AGRB_Next = 20998;
constexpr int VR_AGRB_End = 20999;
constexpr int VR_AGRB_Frame = 21000;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm barrel {61311}; // "barrel"
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm forearm {72990}; // "forearm"
constexpr game::StrImm gone {57367}; // "gone"
constexpr game::StrImm grabmain_nl {59145}; // "+grabmain\n"
constexpr game::StrImm grabmain_nl_graboff_nl {60269}; // "-grabmain\n-graboff\n"
constexpr game::StrImm graboff_nl {59093}; // "+graboff\n"
constexpr game::StrImm grip {72989}; // "grip"
constexpr game::StrImm grip_forearm {72988}; // "grip+forearm"
constexpr game::StrImm hand {57368}; // "hand"
constexpr game::StrImm held {54759}; // "held"
constexpr game::StrImm it_dropped_its_weapon {72998}; // "it dropped its weapon"
constexpr game::StrImm its_weapon_gone {71486}; // "its weapon gone"
constexpr game::StrImm limb_held {73008}; // "limb held"
constexpr game::StrImm lost {71805}; // "lost"
constexpr game::StrImm lying {58570}; // "lying"
constexpr game::StrImm n0 {53525}; // "0"
constexpr game::StrImm n0_5 {58905}; // "0.5"
constexpr game::StrImm n1 {54853}; // "1"
constexpr game::StrImm n100 {61166}; // "100"
constexpr game::StrImm n2 {54925}; // "2"
constexpr game::StrImm n6cm_off {72991}; // "6cm-off"
constexpr game::StrImm never_got_there {72997}; // "never got there"
constexpr game::StrImm nothing {54842}; // "nothing"
constexpr game::StrImm raggrab_g_g_won_limb_held {72994}; // "raggrab: %g/%g won (limb held or kept %g; %g no state):"
constexpr game::StrImm raggrab_s_s {72995}; // "raggrab %s %s"
constexpr game::StrImm s_its_weapon_rides_part_g {72999}; // "%s: its weapon rides part %g; its hand %g, forearm %g"
constexpr game::StrImm s_no_state_s_before_the {73000}; // "%s: no state (%s before the press, %.2f s on)"
constexpr game::StrImm s_no_state_s_knockdown_g {72996}; // "%s: no state (%s; knockdown %g, ragdoll %g)"
constexpr game::StrImm s_no_state_the_hand_never {73005}; // "%s: no state (the hand never got there: bone %g, nearest ..."
constexpr game::StrImm s_s_after_2f_s_s {73010}; // "%s: %s after %.2f s (%s; ragdoll at the press %g, gap %.1..."
constexpr game::StrImm staggering {59348}; // "staggering"
constexpr game::StrImm stuck {73009}; // "STUCK"
constexpr game::StrImm test {54850}; // "test"
constexpr game::StrImm tug_progress_2f_eased_g_knockdown {73012}; // "    tug: progress %.2f, eased %g, knockdown %g stagger %g..."
constexpr game::StrImm tune_vr_agrunt_disarm_damage_9999 {72992}; // "tune vr_agrunt_disarm_damage 9999\n"
constexpr game::StrImm tune_vr_agrunt_disarm_damage_g {72993}; // "tune vr_agrunt_disarm_damage %g\n"
constexpr game::StrImm two_hands_g_your_hand_holds {73011}; // "; two hands %g; your hand holds %s, its weapon %s)"
constexpr game::StrImm up_again {73001}; // "up again"
constexpr game::StrImm vr_agrunt_debug {51260}; // "vr_agrunt_debug"
constexpr game::StrImm vr_agrunt_disarm_yank {51267}; // "vr_agrunt_disarm_yank"
constexpr game::StrImm vr_agrunt_fall_drop {51272}; // "vr_agrunt_fall_drop"
constexpr game::StrImm vr_agrunt_fall_keep_impact {51279}; // "vr_agrunt_fall_keep_impact"
constexpr game::StrImm vr_agrunt_test {51441}; // "vr_agrunt_test"
constexpr game::StrImm vr_agrunt_tug_downed_scale {51457}; // "vr_agrunt_tug_downed_scale"
constexpr game::StrImm vr_debug_disarm {51810}; // "vr_debug_disarm"
constexpr game::StrImm vr_mock_hand_lift {52686}; // "vr_mock_hand_lift"
constexpr game::StrImm vr_mock_hand_pull {52687}; // "vr_mock_hand_pull"
constexpr game::StrImm vr_mock_hand_pull_off {72958}; // "vr_mock_hand_pull_off"
constexpr game::StrImm vr_mock_hand_to_absolute {72504}; // "vr_mock_hand_to_absolute"
constexpr game::StrImm vr_mock_hand_to_main_agweaponpalm {73003}; // "vr_mock_hand_to main agweaponpalm 0.85 %g\n"
constexpr game::StrImm vr_mock_hand_to_main_agweaponpalm_2 {73004}; // "vr_mock_hand_to main agweaponpalm %g 0 either\n"
constexpr game::StrImm vr_mock_hand_to_main_ragdoll {73002}; // "vr_mock_hand_to main ragdoll %g\n"
constexpr game::StrImm vr_mock_hand_to_off_ragdoll {73006}; // "vr_mock_hand_to off ragdoll %g\n"
constexpr game::StrImm won {71804}; // "won"
constexpr game::StrImm yours_at_once {73007}; // "yours at once"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// vr_armedgrunt_raggrab_test.qc:34
Str VR_AGRB_Trig (float c)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGRB_Trig);
	int ternary;
	// string(float c) VR_AGRB_Trig = { return (c == 10 || floor(c / 5) == 0) ? "lying" : "staggering"; };
	if (c == 10.0f || qbi::floor (c / 5.0f) == 0.0f)
	{
		ternary = qstr::lying.id ();
		return Str (ternary);
	}
	ternary = qstr::staggering.id ();
	return Str (ternary);
}

// vr_armedgrunt_raggrab_test.qc:36
Str VR_AGRB_Point (float c)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGRB_Point);
	float k, t0;
	int ternary, ternary_77502, ternary_77503, ternary_77504;
	// if(c == 10) { return "grip+forearm"; }
	if (c == 10.0f)
	{
		return qstr::grip_forearm;
	}
	// float k = c - floor(c / 5) * 5;
	t0 = qbi::floor (c / 5.0f) * 5.0f;
	k = c - t0;
	// return k == 0 ? "grip" : k == 1 ? "barrel" : k == 2 ? "hand" : k == 3 ? "forearm" : "6cm-off";
	if (k == 0.0f)
	{
		ternary = qstr::grip.id ();
		return Str (ternary);
	}
	if (k == 1.0f)
	{
		ternary_77502 = qstr::barrel.id ();
	}
	else
	{
		if (k == 2.0f)
		{
			ternary_77503 = qstr::hand.id ();
		}
		else
		{
			if (k == 3.0f)
			{
				ternary_77504 = qstr::forearm.id ();
			}
			else
			{
				ternary_77504 = qstr::n6cm_off.id ();
			}
			ternary_77503 = ternary_77504;
		}
		ternary_77502 = ternary_77503;
	}
	ternary = ternary_77502;
	return Str (ternary);
}

// vr_armedgrunt_raggrab_test.qc:41
float VR_AGRB_Pt (float c)
{
	const FnFrame frame (fnum::VR_AGRB_Pt);
	float ternary, t0;
	// float(float c) VR_AGRB_Pt = { return c == 10 ? 0 : c - floor(c / 5) * 5; };
	if (c == 10.0f)
	{
		ternary = 0.0f;
		return ternary;
	}
	t0 = qbi::floor (c / 5.0f) * 5.0f;
	ternary = c - t0;
	return ternary;
}

// vr_armedgrunt_raggrab_test.qc:46
float VR_AGRB_Bone (Ent g_, float c)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGRB_Bone);
	float t1 = F (87701); // (read before written on a path: the VM's slot)
	float holder, forearm, hand, b, ternary, t0;
	int p;
	// entity p = g.vr_ag_prop;
	p = E (g_)->vr_ag_prop.ofs ();
	// if(!p || !p.vr_ag_rb)
	t0 = QCPP_ENOT (p);
	if (!QI (t0))
	{
		t1 = !E (p)->vr_ag_rb;
	}
	if (t0 || t1)
	{
		// return -1;
		return -1.0f;
	}
	// float holder = ragdolllimbs(g, 7, p.vr_ag_rb - 1);
	holder = bi::ragdolllimbs (g_, 7.0f, E (p)->vr_ag_rb - 1.0f);
	// float forearm = ragdolllimbs(g, 5, holder);
	forearm = bi::ragdolllimbs (g_, 5.0f, holder);
	// float hand = holder;
	hand = holder;
	// if(holder == ragdolllimbs(g, 6, 4) || holder == ragdolllimbs(g, 6, 5))
	t0 = holder == bi::ragdolllimbs (g_, 6.0f, 4.0f);
	if (!QI (t0))
	{
		t1 = holder == bi::ragdolllimbs (g_, 6.0f, 5.0f);
	}
	if (t0 || t1)
	{
		// forearm = holder;
		forearm = holder;
		// for(b = 0; b < 32; b++)
		b = 0.0f;
		for (;;)
		{
			frame.loop ();
			if (!(b < 32.0f))
				break;
			// if(ragdolllimbs(g, 5, b) == forearm)
			t0 = bi::ragdolllimbs (g_, 5.0f, b) == forearm;
			if (QI (t0))
			{
				// hand = b;
				hand = b;
				// break;
				break;
			}
			// }
			b = b + 1.0f;
		}
	}
	// return (VR_AGRB_Pt(c) == 3 || c == 10) ? forearm : hand;
	t0 = qc::VR_AGRB_Pt (c) == 3.0f;
	if (t0 || (c == 10.0f))
	{
		ternary = forearm;
		return ternary;
	}
	ternary = hand;
	return ternary;
}

// vr_armedgrunt_raggrab_test.qc:74
float VR_AGRB_Next ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGRB_Next);
	float a, t1;
	bool t0;
	// float a = cvar_hget(cvarh_scratch1);
	a = qbi::cvar_hget (G->cvarh_scratch1);
	// vr_agrb_case = vr_agrb_case + 1;
	do
	{
		frame.loop ();
		G->vr_agrb_case = G->vr_agrb_case + 1.0f;
		// if(vr_agrb_case > 10)
		if (G->vr_agrb_case > 10.0f)
		{
			// return FALSE;
			return 0.0f;
		}
		// if((a <= 0 && vr_agrb_case != 9) || vr_agrb_case == a - 1)
		t1 = G->vr_agrb_case != 9.0f;
		t0 = (a <= 0.0f) && t1;
		if (!t0)
		{
			t1 = G->vr_agrb_case == (a - 1.0f);
		}
	} while (!(t0 || t1));
	// return TRUE; // (not 9, staggering 6 cm off: up again before the search ends; scratch1 10 runs it)
	return G->TRUE_;
}

// vr_armedgrunt_raggrab_test.qc:92
void VR_AGRB_End (Ent p, Ent g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGRB_End);
	float ternary;
	int t0;
	// if(g.vr_ag_tug_pl)
	if (E (g_)->vr_ag_tug_pl)
	{
		// VR_AG_TugEnd(g, FALSE, "test");
		qc::VR_AG_TugEnd (g_, G->cVR_OffHand, qstr::test);
	}
	// localcmd("-grabmain\n-graboff\n");
	bi::localcmd (qstr::grabmain_nl_graboff_nl);
	// ragdollrelease(p, cVR_MainHand, '0 0 0');
	bi::ragdollrelease (p, G->TRUE_, glm::vec3 (0.0f, 0.0f, 0.0f));
	// ragdollrelease(p, cVR_OffHand, '0 0 0');
	bi::ragdollrelease (p, G->cVR_OffHand, glm::vec3 (0.0f, 0.0f, 0.0f));
	// cvar_set("vr_mock_hand_pull", "0");
	bi::cvar_set (qstr::vr_mock_hand_pull, qstr::n0);
	// cvar_set("vr_mock_hand_pull_off", "0");
	bi::cvar_set (qstr::vr_mock_hand_pull_off, qstr::n0);
	// cvar_set("vr_mock_hand_to_absolute", "0");
	bi::cvar_set (qstr::vr_mock_hand_to_absolute, qstr::n0);
	// cvar_set("vr_debug_disarm", ftos(vr_agrb_keep_dv));
	bi::cvar_set (qstr::vr_debug_disarm, Str (QI (bi::ftos (G->vr_agrb_keep_dv).bits ())));
	// VR_AGPT_EmptyHand(p);
	qc::VR_AGPT_EmptyHand (p);
	// p.weapon2 = WID_FIST;
	p.set (&qfields::weapon2, 0.0f);
	// vr_agt_step = VR_AGRB_Next() ? 0 : 9;
	t0 = QI (qc::VR_AGRB_Next () != 0.0f);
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

// vr_armedgrunt_raggrab_test.qc:110
void VR_AGRB_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGRB_Frame);
	float t1 = F (77544); // (read before written on a path: the VM's slot)
	float t5 = F (87702); // (read before written on a path: the VM's slot)
	float u, c, a, lying, pt, t, there, ternary_77513, rb, bone, near_, gp, ternary_77528, ternary_77529, tp, tug, limb,
	    yours, t0;
	int p, g_, name, ternary, ternary_77524, outcome, ternary_77538, s1, s2, ternary_77541, ternary_77542;
	glm::vec3 back, mid, out, at, away, v0;
	// entity p = vr_agt_player;
	p = G->vr_agt_player.ofs ();
	// entity g = vr_agt_grunt;
	g_ = G->vr_agt_grunt.ofs ();
	// float u = VRMetersToUnits();
	u = qc::VRMetersToUnits ();
	// float c = vr_agrb_case;
	c = G->vr_agrb_case;
	// if(vr_agt_step == 0)
	if (G->vr_agt_step == 0.0f)
	{
		// if(c == 0 && vr_agrb_n + vr_agrb_nost == 0)
		t0 = c == 0.0f;
		if (QI (t0))
		{
			t1 = (G->vr_agrb_n + G->vr_agrb_nost) == 0.0f;
		}
		if (t0 && t1)
		{
			// vr_agrb_home = p.origin;
			G->vr_agrb_home = E (p)->origin;
			// vr_agrb_keep_scale = cvar_hget(cvarh_vr_agrunt_tug_downed_scale);
			G->vr_agrb_keep_scale = qbi::cvar_hget (G->cvarh_vr_agrunt_tug_downed_scale);
			// vr_agrb_keep_impact = cvar_hget(cvarh_vr_agrunt_fall_keep_impact);
			G->vr_agrb_keep_impact = qbi::cvar_hget (G->cvarh_vr_agrunt_fall_keep_impact);
			// vr_agrb_keep_drop = cvar_hget(cvarh_vr_agrunt_fall_drop);
			G->vr_agrb_keep_drop = qbi::cvar_hget (G->cvarh_vr_agrunt_fall_drop);
			// vr_agrb_keep_dbg = cvar_hget(cvarh_vr_agrunt_debug);
			G->vr_agrb_keep_dbg = qbi::cvar_hget (G->cvarh_vr_agrunt_debug);
			// vr_agrb_keep_dv = cvar_hget(cvarh_vr_debug_disarm);
			G->vr_agrb_keep_dv = qbi::cvar_hget (G->cvarh_vr_debug_disarm);
			// vr_agrb_keep_dmg = cvar_hget(cvarh_vr_agrunt_disarm_damage);
			G->vr_agrb_keep_dmg = qbi::cvar_hget (G->cvarh_vr_agrunt_disarm_damage);
			// localcmd("tune vr_agrunt_disarm_damage 9999\n"); // (a tunable: the mock hand's jump onto it is no blow that disarms)
			bi::localcmd (qstr::tune_vr_agrunt_disarm_damage_9999);
			// cvar_set("vr_agrunt_tug_downed_scale", "0.5"); // (as shipped: a downed one's weapon needs a tug)
			bi::cvar_set (qstr::vr_agrunt_tug_downed_scale, qstr::n0_5);
			// cvar_set("vr_agrunt_fall_keep_impact", "100"); // (its weapon kept however hard it lands)
			bi::cvar_set (qstr::vr_agrunt_fall_keep_impact, qstr::n100);
			// cvar_set("vr_agrunt_fall_drop", "0");
			bi::cvar_set (qstr::vr_agrunt_fall_drop, qstr::n0);
			// if(!vr_agrb_keep_dbg)
			if (!QI (G->vr_agrb_keep_dbg))
			{
				// cvar_set("vr_agrunt_debug", "0.5"); // (the engine's reading of the fist's gap: vr_agrunt_grab_gap)
				bi::cvar_set (qstr::vr_agrunt_debug, qstr::n0_5);
			}
			// float a = cvar_hget(cvarh_scratch1);
			a = qbi::cvar_hget (G->cvarh_scratch1);
			// if(a > 0)
			if (a > 0.0f)
			{
				// vr_agrb_case = -1;
				G->vr_agrb_case = -1.0f;
				// if(!VR_AGRB_Next())
				t0 = qc::VR_AGRB_Next ();
				if (!QI (t0))
				{
					// vr_agt_step = 9;
					G->vr_agt_step = 9.0f;
					// return;
					return;
				}
				// c = vr_agrb_case;
				c = G->vr_agrb_case;
			}
			// p.flags = p.flags | FL_NOTARGET;
		}
		Ent (p).set (&qfields::flags, (float)((int)E (p)->flags | (int)G->VR_HANDGUARD_MAIN_));
		// VR_AGPT_EmptyHand(p);
		qc::VR_AGPT_EmptyHand (Ent (p));
		// p.weapon2 = WID_FIST;
		Ent (p).set (&qfields::weapon2, 0.0f);
		// localcmd("-grabmain\n-graboff\n");
		bi::localcmd (qstr::grabmain_nl_graboff_nl);
		// cvar_set("vr_mock_hand_pull", "0");
		bi::cvar_set (qstr::vr_mock_hand_pull, qstr::n0);
		// cvar_set("vr_mock_hand_pull_off", "0");
		bi::cvar_set (qstr::vr_mock_hand_pull_off, qstr::n0);
		// cvar_set("vr_mock_hand_lift", "0");
		bi::cvar_set (qstr::vr_mock_hand_lift, qstr::n0);
		// cvar_set("vr_mock_hand_to_absolute", "0");
		bi::cvar_set (qstr::vr_mock_hand_to_absolute, qstr::n0);
		// cvar_set("vr_agrunt_disarm_yank", "0"); // (no grab before the press)
		bi::cvar_set (qstr::vr_agrunt_disarm_yank, qstr::n0);
		// p.mainhand_lastgrabtime = time - 2;
		Ent (p).set (&qfields::mainhand_lastgrabtime, G->time - 2.0f);
		// p.mainhand_lastreleasetime = time - 1;
		Ent (p).set (&qfields::mainhand_lastreleasetime, G->time - 1.0f);
		// p.offhand_lastgrabtime = time - 2;
		Ent (p).set (&qfields::offhand_lastgrabtime, G->time - 2.0f);
		// p.offhand_lastreleasetime = time - 1;
		Ent (p).set (&qfields::offhand_lastreleasetime, G->time - 1.0f);
		// VR_AGPT_Clear();
		qc::VR_AGPT_Clear ();
		// setorigin(p, vr_agrb_home);
		bi::setorigin (Ent (p), G->vr_agrb_home);
		// p.velocity = '0 0 0';
		Ent (p).set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
		// vr_agt_grunt = g = VR_AGT_Spawn(WID_SHOTGUN, 80);
		I (OFS_RETURN) = qc::VR_AGT_Spawn (4.0f, 80.0f).ofs ();
		g_ = I (OFS_RETURN);
		G->vr_agt_grunt = Ent (I (OFS_RETURN));
		// g.health = 400; // (a landing's impact damage never kills it)
		Ent (g_).set (&qfields::health, 400.0f);
		// if(g.vr_wp_pack)
		if (E (g_)->vr_wp_pack)
		{
			// remove(g.vr_wp_pack);
			bi::remove (E (g_)->vr_wp_pack);
			// g.vr_wp_pack = world;
			Ent (g_).set (&qfields::vr_wp_pack, G->world);
		}
		// vr_agrb_t0 = time;
		G->vr_agrb_t0 = G->time;
		// vr_agrb_still = 0;
		G->vr_agrb_still = 0.0f;
		// vr_agrb_tugged = 0;
		G->vr_agrb_tugged = 0.0f;
		// vr_agrb_two = 0;
		G->vr_agrb_two = 0.0f;
		// vr_agrb_h = 3;
		G->vr_agrb_h = 3.0f;
		// vr_agt_step = 1;
		G->vr_agt_step = 1.0f;
		// return;
		return;
	}
	// if(vr_agt_step == 9)
	if (G->vr_agt_step == 9.0f)
	{
		// localcmd(sprintf("tune vr_agrunt_disarm_damage %g\n", vr_agrb_keep_dmg));
		bi::localcmd (bi::sprintf (qstr::tune_vr_agrunt_disarm_damage_g, G->vr_agrb_keep_dmg));
		// vr_agt_step = 11;
		G->vr_agt_step = 11.0f;
		// return;
		return;
	}
	// if(vr_agt_step == 11)
	if (G->vr_agt_step == 11.0f)
	{
		// vr_agrb_nost), vr_agrb_n > 0 && vr_agrb_won == vr_agrb_n && vr_agrb_bad == 0);
		bi::sprintf (qstr::raggrab_g_g_won_limb_held, G->vr_agrb_won, G->vr_agrb_n, G->vr_agrb_bad, G->vr_agrb_nost);
		t0 = (G->vr_agrb_n > 0.0f) && (G->vr_agrb_won == G->vr_agrb_n);
		qc::VR_AGT_Check (Str (QI (F (OFS_RETURN))), float (t0 && (G->vr_agrb_bad == 0.0f)));
		// VR_AGPT_Clear();
		qc::VR_AGPT_Clear ();
		// VR_AGPT_EmptyHand(p);
		qc::VR_AGPT_EmptyHand (Ent (p));
		// localcmd("-grabmain\n-graboff\n");
		bi::localcmd (qstr::grabmain_nl_graboff_nl);
		// cvar_set("vr_mock_hand_to_absolute", "0");
		bi::cvar_set (qstr::vr_mock_hand_to_absolute, qstr::n0);
		// cvar_set("vr_mock_hand_pull", "0");
		bi::cvar_set (qstr::vr_mock_hand_pull, qstr::n0);
		// cvar_set("vr_mock_hand_pull_off", "0");
		bi::cvar_set (qstr::vr_mock_hand_pull_off, qstr::n0);
		// cvar_set("vr_agrunt_debug", ftos(vr_agrb_keep_dbg));
		bi::cvar_set (qstr::vr_agrunt_debug, Str (QI (bi::ftos (G->vr_agrb_keep_dbg).bits ())));
		// cvar_set("vr_agrunt_disarm_yank", "1");
		bi::cvar_set (qstr::vr_agrunt_disarm_yank, qstr::n1);
		// cvar_set("vr_agrunt_tug_downed_scale", ftos(vr_agrb_keep_scale));
		bi::cvar_set (qstr::vr_agrunt_tug_downed_scale, Str (QI (bi::ftos (G->vr_agrb_keep_scale).bits ())));
		// cvar_set("vr_agrunt_fall_keep_impact", ftos(vr_agrb_keep_impact));
		bi::cvar_set (qstr::vr_agrunt_fall_keep_impact, Str (QI (bi::ftos (G->vr_agrb_keep_impact).bits ())));
		// cvar_set("vr_agrunt_fall_drop", ftos(vr_agrb_keep_drop));
		bi::cvar_set (qstr::vr_agrunt_fall_drop, Str (QI (bi::ftos (G->vr_agrb_keep_drop).bits ())));
		// cvar_set("vr_debug_disarm", ftos(vr_agrb_keep_dv));
		bi::cvar_set (qstr::vr_debug_disarm, Str (QI (bi::ftos (G->vr_agrb_keep_dv).bits ())));
		// setorigin(p, vr_agrb_home);
		bi::setorigin (Ent (p), G->vr_agrb_home);
		// p.flags = p.flags - (p.flags & FL_NOTARGET);
		t0 = E (p)->flags - (float)((int)E (p)->flags & (int)G->VR_HANDGUARD_MAIN_);
		Ent (p).set (&qfields::flags, t0);
		// vr_agrb_case = 0;
		G->vr_agrb_case = 0.0f;
		// vr_agrb_won = 0;
		G->vr_agrb_won = 0.0f;
		// vr_agrb_n = 0;
		G->vr_agrb_n = 0.0f;
		// vr_agrb_bad = 0;
		G->vr_agrb_bad = 0.0f;
		// vr_agrb_nost = 0;
		G->vr_agrb_nost = 0.0f;
		// cvar_set("vr_agrunt_test", "0");
		bi::cvar_set (qstr::vr_agrunt_test, qstr::n0);
		// return;
		return;
	}
	// string name = sprintf("raggrab %s %s", VR_AGRB_Trig(c), VR_AGRB_Point(c));
	t0 = qc::VR_AGRB_Trig (c).bits ();
	I (OFS_RETURN) = qc::VR_AGRB_Point (c).id ();
	name = bi::sprintf (qstr::raggrab_s_s, t0, F (OFS_RETURN)).id ();
	// float lying = (VR_AGRB_Trig(c) == "lying");
	lying = QCPP_SEQ (qc::VR_AGRB_Trig (c), qstr::lying);
	// float pt = VR_AGRB_Pt(c);
	pt = qc::VR_AGRB_Pt (c);
	// if(vr_agt_step == 1)
	if (G->vr_agt_step == 1.0f)
	{
		// if(!g.takedamage || time < vr_agrb_t0 + 0.3)
		t0 = !E (g_)->takedamage;
		if (!QI (t0))
		{
			t1 = G->time < (G->vr_agrb_t0 + 0.300000012f);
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
		// if(lying)
		if (lying != 0.0f)
		{
			// VR_Knockdown_Start(g);
			qc::VR_Knockdown_Start (Ent (g_));
			// ragdollshovetopple(g, back, 1, FALSE, 40);
			bi::ragdollshovetopple (Ent (g_), back, 1.0f, G->cVR_OffHand, 40.0f);
			// else
			// VR_Knockdown_Stagger(g, back, 0.5, 0.95);
		}
		else
		{
			qc::VR_Knockdown_Stagger (Ent (g_), back, 0.5f, 0.949999988f);
			// vr_agrb_t0 = time;
		}
		G->vr_agrb_t0 = G->time;
		// vr_agt_step = 2;
		G->vr_agt_step = 2.0f;
		// return;
		return;
	}
	// float t = time - vr_agrb_t0;
	t = G->time - G->vr_agrb_t0;
	// if(vr_agt_step == 2)
	if (G->vr_agt_step == 2.0f)
	{
		// if(!g.vr_ag_prop || t > 6)
		t1 = t > 6.0f;
		if (QCPP_ENOT (E (g_)->vr_ag_prop) || t1)
		{
			// VR_AGT_Print(sprintf("%s: no state (%s; knockdown %g, ragdoll %g)", name, g.vr_ag_prop ? "never got there" :
			if (E (g_)->vr_ag_prop)
			{
				ternary = qstr::never_got_there.id ();
				// "it dropped its weapon", g.vr_knockdown, isragdoll(g)));
			}
			else
			{
				ternary = qstr::it_dropped_its_weapon.id ();
			}
			bi::isragdoll (Ent (g_));
			qc::VR_AGT_Print (Str (QI (
			    bi::sprintf (qstr::s_no_state_s_knockdown_g, name, ternary, E (g_)->vr_knockdown, F (OFS_RETURN)).bits ())));
			// vr_agrb_nost = vr_agrb_nost + 1;
			G->vr_agrb_nost = G->vr_agrb_nost + 1.0f;
			// VR_AGRB_End(p, g);
			qc::VR_AGRB_End (Ent (p), Ent (g_));
			// return;
			return;
		}
		// float there = FALSE;
		there = 0.0f;
		// if(lying)
		if (lying != 0.0f)
		{
			// vr_agrb_still = (g.vr_knockdown == 1 && !g.vr_kd_stagger && vlen(g.vr_ag_fall_v) < 10 && t > 0.5) ?
			t0 = E (g_)->vr_knockdown == 1.0f;
			if (QI (t0))
			{
				t1 = !E (g_)->vr_kd_stagger;
			}
			t0 = (t0 && t1) && qbi::vlen (E (g_)->vr_ag_fall_v) < 10.0f;
			t1 = t > 0.5f;
			if (t0 && t1)
			{
				// vr_agrb_still + 1 : 0;
				ternary_77513 = G->vr_agrb_still + 1.0f;
			}
			else
			{
				ternary_77513 = 0.0f;
			}
			G->vr_agrb_still = ternary_77513;
			// there = (vr_agrb_still >= 15 && g.vr_ag_prop.vr_ag_rb);
			t0 = G->vr_agrb_still >= 15.0f;
			if (QI (t0))
			{
				t1 = E (E (g_)->vr_ag_prop)->vr_ag_rb;
			}
			there = t0 && t1;
			// else
			// there = (isragdoll(g) && g.vr_kd_stagger && g.vr_ag_prop.vr_ag_rb && t > 0.05);
		}
		else
		{
			t0 = bi::isragdoll (Ent (g_));
			t1 = E (g_)->vr_kd_stagger;
			t0 = t0 && t1;
			if (QI (t0))
			{
				t1 = E (E (g_)->vr_ag_prop)->vr_ag_rb;
			}
			t0 = t0 && t1;
			there = t0 && (t > 0.0500000007f);
			// if(!there)
		}
		if (!QI (there))
		{
			// return;
			return;
		}
		// float rb = g.vr_ag_prop.vr_ag_rb - 1;
		rb = E (E (g_)->vr_ag_prop)->vr_ag_rb - 1.0f;
		// VR_AGT_Print(sprintf("%s: its weapon rides part %g; its hand %g, forearm %g", name, rb, VR_AGRB_Bone(g, 2),
		// VR_AGRB_Bone(g, 3)));
		t0 = qc::VR_AGRB_Bone (Ent (g_), 2.0f);
		F (OFS_RETURN) = qc::VR_AGRB_Bone (Ent (g_), 3.0f);
		qc::VR_AGT_Print (Str (QI (bi::sprintf (qstr::s_its_weapon_rides_part_g, name, rb, t0, F (OFS_RETURN)).bits ())));
		// VR_AG_WeaponLine(g.vr_ag_prop);
		qc::VR_AG_WeaponLine (E (g_)->vr_ag_prop);
		// vector mid = (vr_ag_wa + vr_ag_wb) * 0.5;
		mid = (G->vr_ag_wa + G->vr_ag_wb) * 0.5f;
		// vector out = vr_agrb_home - g.origin;
		out = G->vr_agrb_home - E (g_)->origin;
		// out_z = 0;
		out.z = 0.0f;
		// vector at = mid + normalize(out) * 28;
		v0 = qbi::normalize (out) * 28.0f;
		at = mid + v0;
		// at_z = p.origin_z;
		at.z = E (p)->origin.z;
		// setorigin(p, at);
		bi::setorigin (Ent (p), at);
		// p.velocity = '0 0 0';
		Ent (p).set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
		// cvar_set("vr_mock_hand_to_absolute", "1");
		bi::cvar_set (qstr::vr_mock_hand_to_absolute, qstr::n1);
		// if(pt == 4)
		if (pt == 4.0f)
		{
			// cvar_set("vr_debug_disarm", "2"); // (Show Disarm Volumes: its hover printed)
			bi::cvar_set (qstr::vr_debug_disarm, qstr::n2);
		}
		// vr_agrb_track = 0;
		G->vr_agrb_track = 0.0f;
		// vr_agt_step = 3;
		G->vr_agt_step = 3.0f;
		// return;
		return;
	}
	// if(vr_agt_step == 3)
	if (G->vr_agt_step == 3.0f)
	{
		// if(!g.vr_ag_prop || !isragdoll(g))
		t0 = QCPP_ENOT (E (g_)->vr_ag_prop);
		if (!QI (t0))
		{
			t1 = !bi::isragdoll (Ent (g_));
		}
		if (t0 || t1)
		{
			// VR_AGT_Print(sprintf("%s: no state (%s before the press, %.2f s on)", name, g.vr_ag_prop ? "up again" :
			if (E (g_)->vr_ag_prop)
			{
				ternary_77524 = qstr::up_again.id ();
				// "its weapon gone", t));
			}
			else
			{
				ternary_77524 = qstr::its_weapon_gone.id ();
			}
			qc::VR_AGT_Print (Str (QI (bi::sprintf (qstr::s_no_state_s_before_the, name, ternary_77524, t).bits ())));
			// vr_agrb_nost = vr_agrb_nost + 1;
			G->vr_agrb_nost = G->vr_agrb_nost + 1.0f;
			// VR_AGRB_End(p, g);
			qc::VR_AGRB_End (Ent (p), Ent (g_));
			// return;
			return;
		}
		// float bone = VR_AGRB_Bone(g, c);
		bone = qc::VR_AGRB_Bone (Ent (g_), c);
		// float near = FALSE;
		near_ = 0.0f;
		// vr_agrb_track = vr_agrb_track + 1;
		G->vr_agrb_track = G->vr_agrb_track + 1.0f;
		// p.vr_ag_knock_at = time + 0.3; // (the hand put there is no blow on its weapon or hand: a grab's approach)
		Ent (p).set (&qfields::vr_ag_knock_at, G->time + 0.300000012f);
		// p.vr_ag_knock_off = time + 0.3;
		Ent (p).set (&qfields::vr_ag_knock_off, G->time + 0.300000012f);
		// if(pt == 2 || pt == 3)
		t1 = pt == 3.0f;
		if ((pt == 2.0f) || t1)
		{
			// localcmd(sprintf("vr_mock_hand_to main ragdoll %g\n", bone));
			bi::localcmd (bi::sprintf (qstr::vr_mock_hand_to_main_ragdoll, bone));
			// near = (bone >= 0 && ragdollbone(g, p.handpos) == bone);
			t0 = bone >= 0.0f;
			if (QI (t0))
			{
				t1 = bi::ragdollbone (Ent (g_), E (p)->handpos) == bone;
			}
			near_ = t0 && t1;
			// else if(pt == 4)
		}
		else if (pt == 4.0f)
		{
			// if(vr_agrb_track >= 12 && (vr_agrb_track - floor(vr_agrb_track / 3) * 3) == 0)
			t0 = G->vr_agrb_track >= 12.0f;
			if (QI (t0))
			{
				t1 = qbi::floor (G->vr_agrb_track / 3.0f) * 3.0f;
				t1 = (G->vr_agrb_track - t1) == 0.0f;
			}
			if (t0 && t1)
			{
				// float gp = cvar_hget(cvarh_vr_agrunt_grab_gap);
				gp = qbi::cvar_hget (G->cvarh_vr_agrunt_grab_gap);
				// if(gp >= 5.5 && gp <= 7.5)
				t1 = gp <= 7.5f;
				if ((gp >= 5.5f) && t1)
				{
					// near = TRUE;
					near_ = G->TRUE_;
					// else if(gp < 5.5)
				}
				else if (gp < 5.5f)
				{
					// vr_agrb_h = vr_agrb_h + 0.5;
					G->vr_agrb_h = G->vr_agrb_h + 0.5f;
					// else
					// vr_agrb_h = max(0, vr_agrb_h - 0.5);
				}
				else
				{
					G->vr_agrb_h = qbi::max_ (0.0f, G->vr_agrb_h - 0.5f);
					// if(!near)
				}
			}
			if (!QI (near_))
			{
				// localcmd(sprintf("vr_mock_hand_to main agweaponpalm 0.85 %g\n", vr_agrb_h));
				bi::localcmd (bi::sprintf (qstr::vr_mock_hand_to_main_agweaponpalm, G->vr_agrb_h));
			}
			// else
			// localcmd(sprintf("vr_mock_hand_to main agweaponpalm %g 0 either\n", (pt == 0) ? 0.25 : 0.85));
		}
		else
		{
			if (pt == 0.0f)
			{
				ternary_77528 = 0.25f;
			}
			else
			{
				ternary_77528 = 0.850000024f;
			}
			bi::localcmd (bi::sprintf (qstr::vr_mock_hand_to_main_agweaponpalm_2, ternary_77528));
			// VR_AG_WeaponLine(g.vr_ag_prop);
			qc::VR_AG_WeaponLine (E (g_)->vr_ag_prop);
			// near = (VR_AG_SegDist(p.handpos, p.handpos, vr_ag_wa, vr_ag_wb) <= 5);
			near_ = qc::VR_AG_SegDist (E (p)->handpos, E (p)->handpos, G->vr_ag_wa, G->vr_ag_wb) <= 5.0f;
			// if(vr_agrb_track < (lying ? 12 : 4) || (!near && vr_agrb_track < 150))
		}
		if (lying != 0.0f)
		{
			ternary_77529 = 12.0f;
		}
		else
		{
			ternary_77529 = 4.0f;
		}
		t0 = G->vr_agrb_track < ternary_77529;
		if (!QI (t0))
		{
			t1 = (!near_) && (G->vr_agrb_track < 150.0f);
		}
		if (t0 || t1)
		{
			// return;
			return;
		}
		// if(!near)
		if (!QI (near_))
		{
			// ragdollbone(g, p.handpos), cvar_hget(cvarh_vr_agrunt_grab_gap)));
			t0 = bi::ragdollbone (Ent (g_), E (p)->handpos);
			F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_agrunt_grab_gap);
			qc::VR_AGT_Print (
			    Str (QI (bi::sprintf (qstr::s_no_state_the_hand_never, name, bone, t0, F (OFS_RETURN)).bits ())));
			// vr_agrb_nost = vr_agrb_nost + 1;
			G->vr_agrb_nost = G->vr_agrb_nost + 1.0f;
			// VR_AGRB_End(p, g);
			qc::VR_AGRB_End (Ent (p), Ent (g_));
			// return;
			return;
		}
		// vr_agrb_gap = cvar_hget(cvarh_vr_agrunt_grab_gap);
		G->vr_agrb_gap = qbi::cvar_hget (G->cvarh_vr_agrunt_grab_gap);
		// vr_agrb_rag = isragdoll(g);
		G->vr_agrb_rag = bi::isragdoll (Ent (g_));
		// cvar_set("vr_agrunt_disarm_yank", "1");
		bi::cvar_set (qstr::vr_agrunt_disarm_yank, qstr::n1);
		// localcmd("+grabmain\n"); // (the grip pressed as the engine presses it: every touch that frame racing for it)
		bi::localcmd (qstr::grabmain_nl);
		// vr_agrb_press = time;
		G->vr_agrb_press = G->time;
		// vr_agrb_press2 = 0;
		G->vr_agrb_press2 = 0.0f;
		// vr_ag_tug_why = "";
		G->vr_ag_tug_why = qstr::empty;
		// vr_agt_step = 4;
		G->vr_agt_step = 4.0f;
		// return;
		return;
	}
	// float tp = time - vr_agrb_press;
	tp = G->time - G->vr_agrb_press;
	// float tug = (g.vr_ag_tug_pl == p);
	tug = E (g_)->vr_ag_tug_pl.ofs () == p;
	// float limb = !tug && ((ragdollheld(p, cVR_MainHand) == 1) || (ragdollheld(p, cVR_OffHand) == 1)); // (not the physical tug's hold)
	t0 = !tug;
	if (QI (t0))
	{
		t1 = bi::ragdollheld (Ent (p), G->TRUE_) == 1.0f;
		if (!QI (t1))
		{
			t5 = bi::ragdollheld (Ent (p), G->cVR_OffHand) == 1.0f;
		}
		t1 = t1 || t5;
	}
	limb = t0 && t1;
	// float yours = (p.weapon == WID_SHOTGUN) || (c == 10 && p.weapon2 == WID_SHOTGUN);
	t0 = E (p)->weapon == 4.0f;
	if (!QI (t0))
	{
		t1 = c == 10.0f;
		if (QI (t1))
		{
			t5 = E (p)->weapon2 == 4.0f;
		}
		t1 = t1 && t5;
	}
	yours = t0 || t1;
	// p.vr_ag_knock_at = time + 0.3; // (the grab and the pull are no blow on its weapon or hand)
	Ent (p).set (&qfields::vr_ag_knock_at, G->time + 0.300000012f);
	// p.vr_ag_knock_off = time + 0.3;
	Ent (p).set (&qfields::vr_ag_knock_off, G->time + 0.300000012f);
	// if(tug)
	if (tug != 0.0f)
	{
		// vr_agrb_tugged = 1;
		G->vr_agrb_tugged = 1.0f;
		// vr_agrb_two = max(vr_agrb_two, g.vr_ag_tug_two);
		G->vr_agrb_two = qbi::max_ (G->vr_agrb_two, E (g_)->vr_ag_tug_two);
	}
	// if(c == 10 && tug && !vr_agrb_press2 && tp >= 0.1)
	t0 = ((c == 10.0f) && tug) && (!G->vr_agrb_press2);
	t1 = tp >= 0.100000001f;
	if (t0 && t1)
	{
		// localcmd(sprintf("vr_mock_hand_to off ragdoll %g\n", VR_AGRB_Bone(g, c)));
		bi::localcmd (bi::sprintf (qstr::vr_mock_hand_to_off_ragdoll, qc::VR_AGRB_Bone (Ent (g_), c)));
		// if(tp >= 0.3)
		if (tp >= 0.300000012f)
		{
			// localcmd("+graboff\n");
			bi::localcmd (qstr::graboff_nl);
			// vr_agrb_press2 = time;
			G->vr_agrb_press2 = G->time;
		}
		// return;
		return;
	}
	// if(tp > 0.05 && (c != 10 || (vr_agrb_press2 && time > vr_agrb_press2 + 0.1)))
	t0 = tp > 0.0500000007f;
	if (QI (t0))
	{
		t1 = c != 10.0f;
		if (!QI (t1))
		{
			t5 = G->vr_agrb_press2 != 0.0f;
			if (QI (t5))
			{
				t5 = G->time > (G->vr_agrb_press2 + 0.100000001f);
			}
			t5 = G->vr_agrb_press2 && t5;
		}
		t1 = t1 || t5;
	}
	if (t0 && t1)
	{
		// vector away = p.handpos - g.origin;
		away = E (p)->handpos - E (g_)->origin;
		// away_z = 0;
		away.z = 0.0f;
		// away = normalize(away);
		away = qbi::normalize (away);
		// setorigin(p, p.origin + away * 0.6 * frametime * u);
		bi::setorigin (Ent (p), E (p)->origin + (((away * 0.600000024f) * G->frametime) * u));
		// p.velocity = '0 0 0';
		Ent (p).set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	}
	// string outcome = "";
	outcome = qstr::empty.id ();
	// if(yours)
	if (yours != 0.0f)
	{
		// outcome = vr_agrb_tugged ? "won" : "yours at once";
		if (G->vr_agrb_tugged != 0.0f)
		{
			ternary_77538 = qstr::won.id ();
		}
		else
		{
			ternary_77538 = qstr::yours_at_once.id ();
		}
		outcome = ternary_77538;
		// else if(limb && tp > 0.1)
	}
	else if (limb && (tp > 0.100000001f))
	{
		// outcome = "limb held";
		outcome = qstr::limb_held.id ();
		// else if(!tug && tp > 0.15 && vr_agrb_tugged)
	}
	else
	{
		t1 = tp > 0.150000006f;
		if (((!tug) && t1) && G->vr_agrb_tugged)
		{
			// outcome = "lost";
			outcome = qstr::lost.id ();
			// else if(!tug && tp > 0.3 && !vr_agrb_tugged)
		}
		else
		{
			t0 = (!tug) && (tp > 0.300000012f);
			t1 = !G->vr_agrb_tugged;
			if (t0 && t1)
			{
				// outcome = "nothing";
				outcome = qstr::nothing.id ();
				// else if(tp > 5)
			}
			else if (tp > 5.0f)
			{
				// outcome = "STUCK";
				outcome = qstr::stuck.id ();
			}
			// if(outcome == "")
		}
	}
	if (QCPP_SEQ (outcome, qstr::empty))
	{
		// return;
		return;
	}
	// vr_agrb_rag, vr_agrb_gap);
	s1 = bi::sprintf (qstr::s_s_after_2f_s_s, name, outcome, tp, G->vr_ag_tug_why, G->vr_agrb_rag, G->vr_agrb_gap).id ();
	// string s2 = sprintf("; two hands %g; your hand holds %s, its weapon %s)", vr_agrb_two, p.mainhand_held ?
	if (E (p)->mainhand_held)
	{
		// p.mainhand_held.classname : "nothing", g.vr_ag_prop ? "held" : "gone");
		ternary_77541 = E (E (p)->mainhand_held)->classname.id ();
	}
	else
	{
		ternary_77541 = qstr::nothing.id ();
	}
	if (E (g_)->vr_ag_prop)
	{
		ternary_77542 = qstr::held.id ();
	}
	else
	{
		ternary_77542 = qstr::gone.id ();
	}
	s2 = bi::sprintf (qstr::two_hands_g_your_hand_holds, G->vr_agrb_two, ternary_77541, ternary_77542).id ();
	// VR_AGT_Print(strcat(s1, s2));
	qc::VR_AGT_Print (Str (QI (bi::strcat (Str (s1), Str (s2)).bits ())));
	// if(outcome != "won")
	if (QI (QCPP_SNE (outcome, qstr::won)))
	{
		// g.vr_ag_tug_prog, g.vr_ag_tug_down, g.vr_knockdown, g.vr_kd_stagger, vr_ag_raggrabs));
		qc::VR_AGT_Print (Str (QI (
		    bi::sprintf (qstr::tug_progress_2f_eased_g_knockdown,
		                 E (g_)->vr_ag_tug_prog,
		                 E (g_)->vr_ag_tug_down,
		                 E (g_)->vr_knockdown,
		                 E (g_)->vr_kd_stagger,
		                 G->vr_ag_raggrabs)
		        .bits ())));
	}
	// vr_agrb_n = vr_agrb_n + 1;
	G->vr_agrb_n = G->vr_agrb_n + 1.0f;
	// if(outcome == "won" && (c != 10 || vr_agrb_two))
	t0 = QCPP_SEQ (outcome, qstr::won);
	if (QI (t0))
	{
		t1 = (c != 10.0f) || G->vr_agrb_two;
	}
	if (t0 && t1)
	{
		// vr_agrb_won = vr_agrb_won + 1;
		G->vr_agrb_won = G->vr_agrb_won + 1.0f;
		// else if(outcome == "limb held" || outcome == "lost" || outcome == "STUCK")
	}
	else
	{
		t0 = QCPP_SEQ (outcome, qstr::limb_held) || QCPP_SEQ (outcome, qstr::lost);
		if (t0 || QCPP_SEQ (outcome, qstr::stuck))
		{
			// vr_agrb_bad = vr_agrb_bad + 1;
			G->vr_agrb_bad = G->vr_agrb_bad + 1.0f;
		}
		// VR_AGRB_End(p, g);
	}
	qc::VR_AGRB_End (Ent (p), Ent (g_));
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_AGRB_Trig ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_AGRB_Trig (F (OFS_PARM0)).id ();
}
void VR_AGRB_Point ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_AGRB_Point (F (OFS_PARM0)).id ();
}
void VR_AGRB_Pt ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AGRB_Pt (F (OFS_PARM0));
}
void VR_AGRB_Bone ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AGRB_Bone (Ent (I (OFS_PARM0)), F (OFS_PARM1));
}
void VR_AGRB_Next ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AGRB_Next ();
}
void VR_AGRB_End ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGRB_End (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)));
	QCPP_DONEG ();
}
void VR_AGRB_Frame ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGRB_Frame ();
	QCPP_DONEG ();
}
} // namespace qct

#endif // QVR_TESTS
