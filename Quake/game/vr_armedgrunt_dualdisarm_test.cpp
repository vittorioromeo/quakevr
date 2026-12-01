// vr_armedgrunt_dualdisarm_test.cpp -- the game code of QuakeC's vr_armedgrunt_dualdisarm_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "decls/vr_armedgrunt.h"
#include "decls/honey.h"
#include "decls/vr.h"
#include "decls/vr_armedgrunt_play.h"
#include "gview/vr_armedgrunt_dualdisarm_test.h"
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
constexpr int flags = 76;
constexpr int angles_y = 20;
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_AGDD_Method = 21174;
constexpr int VR_AGDD_Kind = 21175;
constexpr int VR_AGDD_Wid = 21176;
constexpr int VR_AGDD_One = 21177;
constexpr int VR_AGDD_Watch = 21178;
constexpr int VR_AGDD_Phase = 21179;
constexpr int VR_AGDD_Knock = 21180;
constexpr int VR_AGDD_Frame = 21181;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm and_more {73454}; // " and more"
constexpr game::StrImm both_again {73689}; // "both again"
constexpr game::StrImm both_before {73681}; // "both, before"
constexpr game::StrImm both_one_hand {73674}; // "both one hand"
constexpr game::StrImm dualdisarm_g_a_tug_g_over {73684}; // "dualdisarm %g: a tug %g over its %s (left %g)"
constexpr game::StrImm dualdisarm_g_after_the_last_knock {73691}; // "dualdisarm %g: after the last knock it took up %s from th..."
constexpr game::StrImm dualdisarm_g_kind_g_s_s {73676}; // "dualdisarm %g (kind %g, %s) %s"
constexpr game::StrImm dualdisarm_g_not_taken_up_it {73687}; // "dualdisarm %g: not taken up: it at %v, the spare at %v (%..."
constexpr game::StrImm dualdisarm_g_the_press_found_no {73683}; // "dualdisarm %g: the press found no weapon: grabbed directl..."
constexpr game::StrImm dualdisarm_g_tug_over_s_yours {73685}; // "dualdisarm %g: tug over (%s): yours %s, it holds %s"
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm empty_2 {57035}; // "empty"
constexpr game::StrImm going_for_the_fallen_one_left {73688}; // "going for the fallen one: left hand %s"
constexpr game::StrImm grabmain_nl {59186}; // "-grabmain\n"
constexpr game::StrImm grabmain_nl_2 {59145}; // "+grabmain\n"
constexpr game::StrImm its_left_knocked_out_holds_s {73686}; // "its left knocked out: holds %s%s (kept: %g)"
constexpr game::StrImm its_right_knocked_out_holds_s {73690}; // "its right knocked out: holds %s"
constexpr game::StrImm its_think_stopped_nothing_places_it {73672}; // "its think stopped: nothing places it, nothing sends its pose"
constexpr game::StrImm n0 {53525}; // "0"
constexpr game::StrImm n1 {54853}; // "1"
constexpr game::StrImm nothing {54842}; // "nothing"
constexpr game::StrImm one_in_its_left {73675}; // "one, in its left"
constexpr game::StrImm owner {73671}; // "owner"
constexpr game::StrImm s {73678}; // " (%s)"
constexpr game::StrImm s_worst_gap_1f_undrawn_g {73677}; // "%s: worst gap %.1f, undrawn %g, bad slots %g%s"
constexpr game::StrImm test_203_over {73680}; // "test 203 over:"
constexpr game::StrImm the_last_knocked_out {73692}; // "the last knocked out"
constexpr game::StrImm the_test_s {73679}; // "the test's"
constexpr game::StrImm vr_ag_weapon {54163}; // "vr_ag_weapon"
constexpr game::StrImm vr_agrunt_disarm_yank {51267}; // "vr_agrunt_disarm_yank"
constexpr game::StrImm vr_agrunt_test {51441}; // "vr_agrunt_test"
constexpr game::StrImm vr_agrunt_test_kind {51443}; // "vr_agrunt_test_kind"
constexpr game::StrImm vr_mock_hand_to_absolute {72504}; // "vr_mock_hand_to_absolute"
constexpr game::StrImm vr_mock_hand_to_main_agweaponpalm {73682}; // "vr_mock_hand_to main agweaponpalm 0.5 0 left\n"
constexpr game::StrImm wid {73673}; // "wid"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// vr_armedgrunt_dualdisarm_test.qc:29
float VR_AGDD_Method (float c)
{
	const FnFrame frame (fnum::VR_AGDD_Method);
	float ternary, ternary_77501;
	// float(float c) VR_AGDD_Method = { return c < 7 ? 0 : c < 10 ? 1 : 2; };
	if (c < 7.0f)
	{
		ternary = 0.0f;
		return ternary;
	}
	if (c < 10.0f)
	{
		ternary_77501 = 1.0f;
	}
	else
	{
		ternary_77501 = 2.0f;
	}
	ternary = ternary_77501;
	return ternary;
}

// vr_armedgrunt_dualdisarm_test.qc:31
float VR_AGDD_Kind (float c)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGDD_Kind);
	float ternary, ternary_77501, ternary_77502, ternary_77503, ternary_77504, ternary_77505;
	// if(c >= 7)
	if (c >= 7.0f)
	{
		// c = (c - 7) % 3;
		c = qc::mod (c - 7.0f, 3.0f);
		// c = c == 0 ? 0 : c == 1 ? 2 : 3;
		if (c == 0.0f)
		{
			ternary = 0.0f;
		}
		else
		{
			if (c == 1.0f)
			{
				ternary_77501 = 2.0f;
			}
			else
			{
				ternary_77501 = 3.0f;
			}
			ternary = ternary_77501;
		}
		c = ternary;
	}
	// return c == 2 ? VR_AM_ENFORCER : c == 3 ? VR_AM_KNIGHT : c == 4 ? VR_AM_DKNIGHT : c == 5 ? VR_AM_ENFORCER : VR_AM_GRUNT;
	if (c == 2.0f)
	{
		ternary_77502 = G->TRUE_;
		return ternary_77502;
	}
	if (c == 3.0f)
	{
		ternary_77503 = G->VR_ATT_DAGGER_;
	}
	else
	{
		if (c == 4.0f)
		{
			ternary_77504 = G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
		}
		else
		{
			if (c == 5.0f)
			{
				ternary_77505 = G->TRUE_;
			}
			else
			{
				ternary_77505 = G->cVR_OffHand;
			}
			ternary_77504 = ternary_77505;
		}
		ternary_77503 = ternary_77504;
	}
	ternary_77502 = ternary_77503;
	return ternary_77502;
}

// vr_armedgrunt_dualdisarm_test.qc:41
float VR_AGDD_Wid (float c)
{
	const FnFrame frame (fnum::VR_AGDD_Wid);
	float ternary, ternary_77501, ternary_77502, ternary_77503, ternary_77504;
	// if(c >= 7)
	if (c >= 7.0f)
	{
		// c = (c - 7) % 3;
		c = qc::mod (c - 7.0f, 3.0f);
		// c = c == 0 ? 0 : c == 1 ? 2 : 3;
		if (c == 0.0f)
		{
			ternary = 0.0f;
		}
		else
		{
			if (c == 1.0f)
			{
				ternary_77501 = 2.0f;
			}
			else
			{
				ternary_77501 = 3.0f;
			}
			ternary = ternary_77501;
		}
		c = ternary;
	}
	// return c == 0 ? WID_NAILPISTOL : c == 1 ? WID_SHOTGUN : c == 2 ? WID_NAILGUN : WID_SWORD;
	if (c == 0.0f)
	{
		ternary_77502 = 29.0f;
		return ternary_77502;
	}
	if (c == 1.0f)
	{
		ternary_77503 = 4.0f;
	}
	else
	{
		if (c == 2.0f)
		{
			ternary_77504 = 6.0f;
		}
		else
		{
			ternary_77504 = 13.0f;
		}
		ternary_77503 = ternary_77504;
	}
	ternary_77502 = ternary_77503;
	return ternary_77502;
}

// vr_armedgrunt_dualdisarm_test.qc:52
void VR_AGDD_One (Ent g_, Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGDD_One);
	float ternary;
	int t1 = I (87717); // (read before written on a path: the VM's slot)
	int t0;
	glm::vec3 at, hand;
	// if(p.owner != g || p.classname != "vr_ag_weapon")
	t0 = QI (E (p)->owner != g_);
	if (!t0)
	{
		t1 = QI (QCPP_SNE (E (p)->classname, qstr::vr_ag_weapon));
	}
	if (QF (t0) || QF (t1))
	{
		// vr_agdd_bad = vr_agdd_bad + 1;
		G->vr_agdd_bad = G->vr_agdd_bad + 1.0f;
		// vr_agdd_badwhy = "owner";
		G->vr_agdd_badwhy = qstr::owner;
	}
	// vector at = weapondrawnpose(p, 0, 30);
	at = bi::weapondrawnpose (p, 0.0f, 30.0f);
	// vector hand = weapondrawnpose(g, p.vr_ag_left ? 1 : 0, 41);
	if (E (p)->vr_ag_left != 0.0f)
	{
		ternary = 1.0f;
	}
	else
	{
		ternary = 0.0f;
	}
	hand = bi::weapondrawnpose (g_, ternary, 41.0f);
	// if(p.nextthink < time - 0.1)
	if (E (p)->nextthink < (G->time - 0.100000001f))
	{
		// vr_agdd_bad = vr_agdd_bad + 1;
		G->vr_agdd_bad = G->vr_agdd_bad + 1.0f;
		// vr_agdd_badwhy = "its think stopped: nothing places it, nothing sends its pose";
		G->vr_agdd_badwhy = qstr::its_think_stopped_nothing_places_it;
	}
	// if(at == '0 0 0')
	if (qveq (at, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		// vr_agdd_undrawn = vr_agdd_undrawn + 1;
		G->vr_agdd_undrawn = G->vr_agdd_undrawn + 1.0f;
		// return;
		return;
	}
	// if(hand != '0 0 0') // (none on a ragdoll, and just after one: the hand query's the posed body's)
	if (qvne (hand, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		// vr_agdd_gap = max(vr_agdd_gap, vlen(at - hand));
		G->vr_agdd_gap = qbi::max_ (G->vr_agdd_gap, qbi::vlen (at - hand));
	}
	// };
}

// vr_armedgrunt_dualdisarm_test.qc:78
void VR_AGDD_Watch (Ent g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGDD_Watch);
	float t0 = F (87704); // (read before written on a path: the VM's slot)
	float t1 = F (87717); // (read before written on a path: the VM's slot)
	int a, b;
	// entity a = g.vr_ag_prop;
	a = E (g_)->vr_ag_prop.ofs ();
	// entity b = g.vr_ag_prop2;
	b = E (g_)->vr_ag_prop2.ofs ();
	// if((a && g.vr_ag_wid != a.weapon) || (b && g.vr_ag_wid2 != b.weapon) || (!a && b))
	if (a)
	{
		t1 = E (a)->weapon;
		t0 = E (g_)->vr_ag_wid != t1;
	}
	t0 = QF (a) && t0;
	if (!QI (t0))
	{
		if (b)
		{
			t1 = E (g_)->vr_ag_wid2 != E (b)->weapon;
		}
		t1 = QF (b) && t1;
	}
	if ((t0 || t1) || (QCPP_ENOT (a) && QF (b)))
	{
		// vr_agdd_bad = vr_agdd_bad + 1;
		G->vr_agdd_bad = G->vr_agdd_bad + 1.0f;
		// vr_agdd_badwhy = "wid";
		G->vr_agdd_badwhy = qstr::wid;
	}
	// if(a && b && a.vr_ag_left == b.vr_ag_left)
	if ((QF (a) && QF (b)) && E (a)->vr_ag_left == E (b)->vr_ag_left)
	{
		// vr_agdd_bad = vr_agdd_bad + 1;
		G->vr_agdd_bad = G->vr_agdd_bad + 1.0f;
		// vr_agdd_badwhy = "both one hand";
		G->vr_agdd_badwhy = qstr::both_one_hand;
	}
	// if(a && !b && a.vr_ag_left)
	if ((QF (a) && QCPP_ENOT (b)) && E (a)->vr_ag_left)
	{
		// vr_agdd_bad = vr_agdd_bad + 1;
		G->vr_agdd_bad = G->vr_agdd_bad + 1.0f;
		// vr_agdd_badwhy = "one, in its left";
		G->vr_agdd_badwhy = qstr::one_in_its_left;
	}
	// if(g.vr_ag_took_at > 0)
	if (E (g_)->vr_ag_took_at > 0.0f)
	{
		// return; // (on its way up from the floor: not on its hand's hold yet)
		return;
	}
	// if(a) { VR_AGDD_One(g, a); }
	if (a)
	{
		qc::VR_AGDD_One (g_, Ent (a));
	}
	// if(b) { VR_AGDD_One(g, b); }
	if (b)
	{
		qc::VR_AGDD_One (g_, Ent (b));
	}
	// };
}

// vr_armedgrunt_dualdisarm_test.qc:106
void VR_AGDD_Phase (Str what, float ok)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGDD_Phase);
	float t0, t1;
	int head, ternary;
	// string head = sprintf("dualdisarm %g (kind %g, %s) %s", vr_agdd_case, VR_AGDD_Kind(vr_agdd_case), VR_AGT_Name(VR_AGDD_Wid(vr_agdd_case)), what);
	t0 = qc::VR_AGDD_Kind (G->vr_agdd_case);
	I (OFS_RETURN) = qc::VR_AGT_Name (qc::VR_AGDD_Wid (G->vr_agdd_case)).id ();
	head = bi::sprintf (qstr::dualdisarm_g_kind_g_s_s, G->vr_agdd_case, t0, F (OFS_RETURN), what).id ();
	// vr_agdd_bad ? sprintf(" (%s)", vr_agdd_badwhy) : ""), ok && vr_agdd_gap <= VR_AGDD_GAP && vr_agdd_bad == 0 && vr_agdd_undrawn < 15);
	if (G->vr_agdd_bad != 0.0f)
	{
		t0 = bi::sprintf (qstr::s, G->vr_agdd_badwhy).bits ();
		ternary = QI (t0);
	}
	else
	{
		ternary = qstr::empty.id ();
	}
	t0 = bi::sprintf (qstr::s_worst_gap_1f_undrawn_g, head, G->vr_agdd_gap, G->vr_agdd_undrawn, G->vr_agdd_bad, ternary).bits ();
	t1 = (ok && (G->vr_agdd_gap <= G->VR_GRAB_GRENADE_POUCH_)) && (G->vr_agdd_bad == 0.0f);
	qc::VR_AGT_Check (Str (QI (t0)), float (t1 && (G->vr_agdd_undrawn < 15.0f)));
	// vr_agdd_gap = 0;
	G->vr_agdd_gap = 0.0f;
	// vr_agdd_undrawn = 0;
	G->vr_agdd_undrawn = 0.0f;
	// vr_agdd_bad = 0;
	G->vr_agdd_bad = 0.0f;
	// vr_agdd_frames = 0;
	G->vr_agdd_frames = 0.0f;
	// };
}

// vr_armedgrunt_dualdisarm_test.qc:118
void VR_AGDD_Knock (Ent g_, float left)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGDD_Knock);
	float ternary_77502;
	int t1 = I (87717); // (read before written on a path: the VM's slot)
	int ternary, t0;
	// if(g.vr_ag_prop2 && (g.vr_ag_prop.vr_ag_left != left))
	t0 = E (g_)->vr_ag_prop2.ofs ();
	if (t0)
	{
		t1 = QI (E (E (g_)->vr_ag_prop)->vr_ag_left != left);
	}
	if (QF (t0) && QF (t1))
	{
		// VR_AG_Swap(g);
		qc::VR_AG_Swap (g_);
	}
	// makevectors('0 1 0' * g.angles_y);
	bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (g_)->angles.y);
	// VR_AG_DisarmBy(g, VR_AGDD_Method(vr_agdd_case) ? vr_agt_player : world, v_right * (left ? -1 : 1), 150, "the test's");
	t0 = QI (qc::VR_AGDD_Method (G->vr_agdd_case) != 0.0f);
	if (t0)
	{
		ternary = G->vr_agt_player.ofs ();
	}
	else
	{
		ternary = G->world.ofs ();
	}
	if (left != 0.0f)
	{
		ternary_77502 = -1.0f;
	}
	else
	{
		ternary_77502 = 1.0f;
	}
	qc::VR_AG_DisarmBy (g_, Ent (ternary), G->v_right * ternary_77502, 150.0f, qstr::the_test_s);
	// };
}

// vr_armedgrunt_dualdisarm_test.qc:128
void VR_AGDD_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGDD_Frame);
	float t2 = F (87718); // (read before written on a path: the VM's slot)
	float c, ternary, t0;
	int pl, g_, ternary_77503, lw, ternary_77505, ternary_77509, ternary_77510, ternary_77511, ternary_77512, src, lh,
	    ternary_77515, ternary_77516, ternary_77517, ternary_77518, t1;
	glm::vec3 ternary_77506, v0;
	// entity pl = vr_agt_player;
	pl = G->vr_agt_player.ofs ();
	// entity g = vr_agt_grunt;
	g_ = G->vr_agt_grunt.ofs ();
	// float c = vr_agdd_case;
	c = G->vr_agdd_case;
	// pl.flags = pl.flags | FL_GODMODE | FL_NOTARGET;
	t1 = QCPP_ADDRESS (pl, fld::flags, 736360);
	QCPP_STOREP (t1,
	             QI ((float)((int)(float)((int)E (pl)->flags | (int)G->QVR_VRBITS0_OFFHAND_RELOADING_) |
	                         (int)G->VR_HANDGUARD_MAIN_)));
	// if(vr_agt_step == 0)
	if (G->vr_agt_step == 0.0f)
	{
		// if(c >= VR_AGDD_CASES)
		if (c >= G->IID_HORN_OF_CONJURING_)
		{
			// pl.flags = pl.flags - (pl.flags & (FL_GODMODE | FL_NOTARGET));
			t0 = E (pl)->flags - (float)((int)E (pl)->flags & (int)192.0f);
			Ent (pl).set (&qfields::flags, t0);
			// cvar_set("vr_agrunt_test_kind", "0");
			bi::cvar_set (qstr::vr_agrunt_test_kind, qstr::n0);
			// VR_Test_VerdictPart("test 203 over:");
			qc::VR_Test_VerdictPart (qstr::test_203_over);
			// cvar_set("vr_agrunt_test", "0");
			bi::cvar_set (qstr::vr_agrunt_test, qstr::n0);
			// return;
			return;
		}
		// if(c == 0 && cvar_hget(cvarh_scratch1) > 0)
		t0 = c == 0.0f;
		if (QI (t0))
		{
			t1 = QI (qbi::cvar_hget (G->cvarh_scratch1) > 0.0f);
		}
		if (t0 && QF (t1))
		{
			// vr_agdd_case = c = cvar_hget(cvarh_scratch1) - 1; // (scratch1 n: from case n - 1)
			c = qbi::cvar_hget (G->cvarh_scratch1) - 1.0f;
			G->vr_agdd_case = c;
		}
		// VR_AGT_ClearWeapons();
		qc::VR_AGT_ClearWeapons ();
		// cvar_set("vr_agrunt_test_kind", ftos(VR_AGDD_Kind(c)));
		bi::cvar_set (qstr::vr_agrunt_test_kind, Str (QI (bi::ftos (qc::VR_AGDD_Kind (c)).bits ())));
		// vr_agt_grunt = VR_AGT_SpawnPair(VR_AGDD_Wid(c), VR_AGDD_Wid(c), VR_AGDD_Method(c) ? 60 : 200);
		F (OFS_RETURN) = qc::VR_AGDD_Wid (c);
		t0 = F (OFS_RETURN);
		F (OFS_RETURN) = qc::VR_AGDD_Wid (c);
		t1 = QI (F (OFS_RETURN));
		t2 = qc::VR_AGDD_Method (c) != 0.0f;
		if (QI (t2))
		{
			ternary = 60.0f;
		}
		else
		{
			ternary = 200.0f;
		}
		G->vr_agt_grunt = qc::VR_AGT_SpawnPair (t0, QF (t1), ternary);
		// vr_agaw_home = vr_agt_grunt.origin;
		G->vr_agaw_home = E (G->vr_agt_grunt)->origin;
		// vr_agdd_frames = 0;
		G->vr_agdd_frames = 0.0f;
		// vr_agdd_gap = 0;
		G->vr_agdd_gap = 0.0f;
		// vr_agdd_undrawn = 0;
		G->vr_agdd_undrawn = 0.0f;
		// vr_agdd_bad = 0;
		G->vr_agdd_bad = 0.0f;
		// vr_agt_step = 1;
		G->vr_agt_step = 1.0f;
		// return;
		return;
	}
	// vr_agdd_frames = vr_agdd_frames + 1;
	G->vr_agdd_frames = G->vr_agdd_frames + 1.0f;
	// if(vr_agt_step == 1)
	if (G->vr_agt_step == 1.0f)
	{
		// if(vr_agdd_frames < 20) { return; } // (its arms drawn a few frames)
		if (G->vr_agdd_frames < 20.0f)
		{
			return;
		}
		// VR_AGDD_Watch(g);
		qc::VR_AGDD_Watch (Ent (g_));
		// if(vr_agdd_frames < 30) { return; }
		if (G->vr_agdd_frames < 30.0f)
		{
			return;
		}
		// VR_AGDD_Phase("both, before", g.vr_ag_prop && g.vr_ag_prop2);
		qc::VR_AGDD_Phase (qstr::both_before, float (E (g_)->vr_ag_prop.bits () && E (g_)->vr_ag_prop2.bits ()));
		// vr_agdd_kept = g.vr_ag_prop.vr_ag_left ? g.vr_ag_prop2 : g.vr_ag_prop;
		if (E (E (g_)->vr_ag_prop)->vr_ag_left != 0.0f)
		{
			ternary_77503 = E (g_)->vr_ag_prop2.ofs ();
		}
		else
		{
			ternary_77503 = E (g_)->vr_ag_prop.ofs ();
		}
		G->vr_agdd_kept = Ent (ternary_77503);
		// if(VR_AGDD_Method(c) == 2)
		t0 = qc::VR_AGDD_Method (c) == 2.0f;
		if (QI (t0))
		{
			// cvar_set("vr_mock_hand_to_absolute", "1");
			bi::cvar_set (qstr::vr_mock_hand_to_absolute, qstr::n1);
			// VR_AGPT_EmptyHand(pl);
			qc::VR_AGPT_EmptyHand (Ent (pl));
			// pl.weaponmodel = WeaponIdToModel(WID_FIST, 0);
			I (OFS_RETURN) = qc::WeaponIdToModel (0.0f, 0.0f).id ();
			Ent (pl).set (&qfields::weaponmodel, game::Str (I (OFS_RETURN)));
			// localcmd("-grabmain\n");
			bi::localcmd (qstr::grabmain_nl);
			// cvar_set("vr_agrunt_disarm_yank", "0");
			bi::cvar_set (qstr::vr_agrunt_disarm_yank, qstr::n0);
			// pl.mainhand_lastgrabtime = time - 2;
			Ent (pl).set (&qfields::mainhand_lastgrabtime, G->time - 2.0f);
			// pl.mainhand_lastreleasetime = time - 1;
			Ent (pl).set (&qfields::mainhand_lastreleasetime, G->time - 1.0f);
			// vr_agt_step = 10;
			G->vr_agt_step = 10.0f;
			// return;
			return;
		}
		// if(VR_AGDD_Method(c) == 1)
		t0 = qc::VR_AGDD_Method (c) == 1.0f;
		if (QI (t0))
		{
			// vr_agdd_until = time + VR_AGDD_GIVEUP;
			G->vr_agdd_until = G->time + G->IID_EMPATHY_SHIELDS_;
			// vr_agt_step = 13;
			G->vr_agt_step = 13.0f;
			// return;
			return;
		}
		// VR_AGDD_Knock(g, 1);
		qc::VR_AGDD_Knock (Ent (g_), 1.0f);
		// vr_agt_step = 2;
		G->vr_agt_step = 2.0f;
		// return;
		return;
	}
	// if(vr_agt_step == 13)
	if (G->vr_agt_step == 13.0f)
	{
		// entity lw = g.vr_ag_prop.vr_ag_left ? g.vr_ag_prop : world;
		if (E (E (g_)->vr_ag_prop)->vr_ag_left != 0.0f)
		{
			ternary_77505 = E (g_)->vr_ag_prop.ofs ();
		}
		else
		{
			ternary_77505 = G->world.ofs ();
		}
		lw = ternary_77505;
		// if(g.vr_ag_prop2 && g.vr_ag_prop2.vr_ag_left)
		t0 = E (g_)->vr_ag_prop2.bits ();
		if (QI (t0))
		{
			t1 = QI (E (E (g_)->vr_ag_prop2)->vr_ag_left);
		}
		if (t0 && QF (t1))
		{
			// lw = g.vr_ag_prop2;
			lw = E (g_)->vr_ag_prop2.ofs ();
		}
		// if(lw && time < vr_agdd_until)
		if (QF (lw) && (G->time < G->vr_agdd_until))
		{
			// vr_agaw_aim = lw;
			G->vr_agaw_aim = Ent (lw);
			// g.vr_ag_prop.nextthink = 0;
			E (g_)->vr_ag_prop.set (&qfields::nextthink, 0.0f);
			// VR_AGAW_DualBlow(g);
			qc::VR_AGAW_DualBlow (Ent (g_));
			// return;
			return;
		}
		// pl.vrbits0 = pl.vrbits0 - (pl.vrbits0 & QVR_VRBITS0_MAINHAND_GRABBING); // (the blow's fist: your grip's own now)
		t0 = E (pl)->vrbits0 - (float)((int)E (pl)->vrbits0 & (int)G->FL_CLIENT_);
		Ent (pl).set (&qfields::vrbits0, t0);
		// vr_agdd_frames = 0;
		G->vr_agdd_frames = 0.0f;
		// vr_agt_step = 2;
		G->vr_agt_step = 2.0f;
		// return;
		return;
	}
	// if(vr_agt_step == 10)
	if (G->vr_agt_step == 10.0f)
	{
		// localcmd("vr_mock_hand_to main agweaponpalm 0.5 0 left\n");
		bi::localcmd (qstr::vr_mock_hand_to_main_agweaponpalm);
		// if(vr_agdd_frames < 12) { return; }
		if (G->vr_agdd_frames < 12.0f)
		{
			return;
		}
		// cvar_set("vr_agrunt_disarm_yank", "1");
		bi::cvar_set (qstr::vr_agrunt_disarm_yank, qstr::n1);
		// localcmd("+grabmain\n");
		bi::localcmd (qstr::grabmain_nl_2);
		// pl.mainhand_lastgrabtime = time;
		Ent (pl).set (&qfields::mainhand_lastgrabtime, G->time);
		// pl.mainhand_lastreleasetime = time - 1;
		Ent (pl).set (&qfields::mainhand_lastreleasetime, G->time - 1.0f);
		// vr_agdd_until = time + 3;
		G->vr_agdd_until = G->time + 3.0f;
		// vr_agt_step = 11;
		G->vr_agt_step = 11.0f;
		// vr_agdd_frames = 0;
		G->vr_agdd_frames = 0.0f;
		// return;
		return;
	}
	// if(vr_agt_step == 11)
	if (G->vr_agt_step == 11.0f)
	{
		// if(g.vr_ag_tug_pl != pl && vr_agdd_frames < 11) { return; }
		t1 = QI (G->vr_agdd_frames < 11.0f);
		if ((E (g_)->vr_ag_tug_pl.ofs () != pl) && QF (t1))
		{
			return;
		}
		// if(g.vr_ag_tug_pl != pl)
		if (E (g_)->vr_ag_tug_pl.ofs () != pl)
		{
			// vlen(pl.handpos - ((g.vr_ag_prop2 && g.vr_ag_prop2.vr_ag_left) ? g.vr_ag_prop2.origin : g.vr_ag_prop.origin))));
			v0 = E (pl)->handpos;
			t0 = E (g_)->vr_ag_prop2.bits ();
			if (QI (t0))
			{
				t1 = QI (E (E (g_)->vr_ag_prop2)->vr_ag_left);
			}
			if (t0 && QF (t1))
			{
				ternary_77506 = E (E (g_)->vr_ag_prop2)->origin;
			}
			else
			{
				ternary_77506 = E (E (g_)->vr_ag_prop)->origin;
			}
			F (OFS_RETURN) = qbi::vlen (v0 - ternary_77506);
			qc::VR_AGT_Print (Str (QI (bi::sprintf (qstr::dualdisarm_g_the_press_found_no, c, F (OFS_RETURN)).bits ())));
			// if(!g.vr_ag_prop.vr_ag_left)
			if (!QI (E (E (g_)->vr_ag_prop)->vr_ag_left))
			{
				// VR_AG_Swap(g);
				qc::VR_AG_Swap (Ent (g_));
			}
			// VR_AG_GrabBy(g, pl, cVR_MainHand);
			qc::VR_AG_GrabBy (Ent (g_), Ent (pl), G->TRUE_);
		}
		// VR_AGT_Check(sprintf("dualdisarm %g: a tug %g over its %s (left %g)", c, g.vr_ag_tug_pl == pl, g.vr_ag_prop ? g.vr_ag_prop.netname : "nothing",
		t0 = E (g_)->vr_ag_tug_pl.ofs () == pl;
		if (E (g_)->vr_ag_prop)
		{
			ternary_77509 = E (E (g_)->vr_ag_prop)->netname.id ();
		}
		else
		{
			ternary_77509 = qstr::nothing.id ();
			// g.vr_ag_prop.vr_ag_left), g.vr_ag_tug_pl == pl && g.vr_ag_prop.vr_ag_left);
		}
		bi::sprintf (qstr::dualdisarm_g_a_tug_g_over, c, t0, ternary_77509, E (E (g_)->vr_ag_prop)->vr_ag_left);
		t0 = E (g_)->vr_ag_tug_pl.ofs () == pl;
		t1 = QI (F (OFS_RETURN));
		if (QI (t0))
		{
			t2 = E (E (g_)->vr_ag_prop)->vr_ag_left;
		}
		qc::VR_AGT_Check (Str (t1), float (t0 && t2));
		// vr_ag_tug_test_force = max(1, cvar_hget(cvarh_vr_agrunt_tug_break_force)) * 1.3;
		G->vr_ag_tug_test_force = qbi::max_ (1.0f, qbi::cvar_hget (G->cvarh_vr_agrunt_tug_break_force)) * 1.29999995f;
		// vr_agt_step = 12;
		G->vr_agt_step = 12.0f;
		// return;
		return;
	}
	// if(vr_agt_step == 12)
	if (G->vr_agt_step == 12.0f)
	{
		// if(g.vr_ag_tug_pl == pl && time < vr_agdd_until) { return; }
		if ((E (g_)->vr_ag_tug_pl.ofs () == pl) && (G->time < G->vr_agdd_until))
		{
			return;
		}
		// vr_ag_tug_test_force = 0;
		G->vr_ag_tug_test_force = 0.0f;
		// VR_AGT_Print(sprintf("dualdisarm %g: tug over (%s): yours %s, it holds %s", c, vr_ag_tug_why, VR_AGT_Name(pl.weapon),
		I (OFS_RETURN) = qc::VR_AGT_Name (E (pl)->weapon).id ();
		// g.vr_ag_prop ? g.vr_ag_prop.netname : "nothing"));
		t1 = QI (F (OFS_RETURN));
		if (E (g_)->vr_ag_prop)
		{
			ternary_77510 = E (E (g_)->vr_ag_prop)->netname.id ();
		}
		else
		{
			ternary_77510 = qstr::nothing.id ();
		}
		qc::VR_AGT_Print (
		    Str (QI (bi::sprintf (qstr::dualdisarm_g_tug_over_s_yours, c, G->vr_ag_tug_why, t1, ternary_77510).bits ())));
		// vr_agdd_frames = 0;
		G->vr_agdd_frames = 0.0f;
		// vr_agt_step = 2;
		G->vr_agt_step = 2.0f;
		// return;
		return;
	}
	// VR_AGDD_Watch(g);
	qc::VR_AGDD_Watch (Ent (g_));
	// if(vr_agt_step == 2)
	if (G->vr_agt_step == 2.0f)
	{
		// if(vr_agdd_frames < VR_AGDD_WATCH) { return; }
		if (G->vr_agdd_frames < G->ad_CLIENT_CKEYSKIN4)
		{
			return;
		}
		// VR_AGDD_Phase(sprintf("its left knocked out: holds %s%s (kept: %g)", g.vr_ag_prop ? g.vr_ag_prop.netname : "nothing", g.vr_ag_prop2 ? " and more" : "",
		if (E (g_)->vr_ag_prop)
		{
			ternary_77511 = E (E (g_)->vr_ag_prop)->netname.id ();
		}
		else
		{
			ternary_77511 = qstr::nothing.id ();
		}
		if (E (g_)->vr_ag_prop2)
		{
			ternary_77512 = qstr::and_more.id ();
		}
		else
		{
			ternary_77512 = qstr::empty.id ();
			// g.vr_ag_prop == vr_agdd_kept),
		}
		bi::sprintf (qstr::its_left_knocked_out_holds_s,
		             ternary_77511,
		             ternary_77512,
		             float (E (g_)->vr_ag_prop == G->vr_agdd_kept));
		// g.vr_ag_prop == vr_agdd_kept && !g.vr_ag_prop2 && !vr_agdd_kept.vr_ag_left);
		t0 = E (g_)->vr_ag_prop == G->vr_agdd_kept;
		t1 = QI (F (OFS_RETURN));
		if (QI (t0))
		{
			t2 = QCPP_ENOT (E (g_)->vr_ag_prop2);
		}
		t0 = t0 && t2;
		if (QI (t0))
		{
			t2 = !E (G->vr_agdd_kept)->vr_ag_left;
		}
		qc::VR_AGDD_Phase (Str (t1), float (t0 && t2));
		// vr_agdd_until = time + VR_AGDD_GIVEUP;
		G->vr_agdd_until = G->time + G->IID_EMPATHY_SHIELDS_;
		// vr_agt_step = 3;
		G->vr_agt_step = 3.0f;
		// if(VR_AGDD_Method(c))
		t0 = qc::VR_AGDD_Method (c) != 0.0f;
		if (QI (t0))
		{
			// localcmd("-grabmain\n");
			bi::localcmd (qstr::grabmain_nl);
			// VR_AGPT_EmptyHand(pl);
			qc::VR_AGPT_EmptyHand (Ent (pl));
			// cvar_set("vr_mock_hand_to_absolute", "0");
			bi::cvar_set (qstr::vr_mock_hand_to_absolute, qstr::n0);
			// VR_AGAW_Calm(g);
			qc::VR_AGAW_Calm (Ent (g_));
			// if(VR_AGDD_Method(c))
			t0 = qc::VR_AGDD_Method (c) != 0.0f;
			if (QI (t0))
			{
				// pl.angles_y = pl.angles_y + 35;
				QSETF (pl, fld::angles_y, 736708, E (pl)->angles.y + 35.0f);
				// entity src = VR_AGT_Spawn(VR_AGDD_Wid(c), 60);
				src = qc::VR_AGT_Spawn (qc::VR_AGDD_Wid (c), 60.0f).ofs ();
				// pl.angles_y = pl.angles_y - 35;
				QSETF (pl, fld::angles_y, 736718, E (pl)->angles.y - 35.0f);
				// vr_agdd_spare = VR_AG_DropHeld(src, '0 0 0');
				G->vr_agdd_spare = qc::VR_AG_DropHeld (Ent (src), glm::vec3 (0.0f, 0.0f, 0.0f));
				// VR_AGT_Remove(src);
				qc::VR_AGT_Remove (Ent (src));
			}
			// return;
		}
		return;
	}
	// if(vr_agt_step == 3)
	if (G->vr_agt_step == 3.0f)
	{
		// if(!(g.vr_ag_prop2 && g.vr_ag_took_at <= 0) && time < vr_agdd_until) { return; }
		t0 = E (g_)->vr_ag_prop2.bits ();
		if (QI (t0))
		{
			t1 = QI (E (g_)->vr_ag_took_at <= 0.0f);
		}
		t0 = !(t0 && QF (t1));
		if (t0 && (G->time < G->vr_agdd_until))
		{
			return;
		}
		// entity lh = g.vr_ag_prop.vr_ag_left ? g.vr_ag_prop : g.vr_ag_prop2;
		if (E (E (g_)->vr_ag_prop)->vr_ag_left != 0.0f)
		{
			ternary_77515 = E (g_)->vr_ag_prop.ofs ();
		}
		else
		{
			ternary_77515 = E (g_)->vr_ag_prop2.ofs ();
		}
		lh = ternary_77515;
		// if(!lh && VR_AGDD_Method(c))
		t0 = QCPP_ENOT (lh);
		if (QI (t0))
		{
			F (OFS_RETURN) = qc::VR_AGDD_Method (c);
		}
		if (t0 && F (OFS_RETURN))
		{
			// vr_agdd_spare.origin, vr_agdd_spare.classname, pl.origin));
			qc::VR_AGT_Print (Str (QI (
			    bi::sprintf (qstr::dualdisarm_g_not_taken_up_it,
			                 c,
			                 E (g_)->origin,
			                 E (G->vr_agdd_spare)->origin,
			                 E (G->vr_agdd_spare)->classname.bits (),
			                 E (pl)->origin)
			        .bits ())));
		}
		// VR_AGDD_Phase(sprintf("going for the fallen one: left hand %s", lh ? lh.netname : "empty"), g.vr_ag_prop && g.vr_ag_prop2 && lh);
		if (lh)
		{
			ternary_77516 = E (lh)->netname.id ();
		}
		else
		{
			ternary_77516 = qstr::empty_2.id ();
		}
		bi::sprintf (qstr::going_for_the_fallen_one_left, ternary_77516);
		qc::VR_AGDD_Phase (Str (QI (F (OFS_RETURN))),
		                   float ((E (g_)->vr_ag_prop.bits () && E (g_)->vr_ag_prop2.bits ()) && QF (lh)));
		// vr_agt_step = 4;
		G->vr_agt_step = 4.0f;
		// return;
		return;
	}
	// if(vr_agt_step == 4)
	if (G->vr_agt_step == 4.0f)
	{
		// if(vr_agdd_frames < VR_AGDD_WATCH) { return; }
		if (G->vr_agdd_frames < G->ad_CLIENT_CKEYSKIN4)
		{
			return;
		}
		// VR_AGDD_Phase("both again", g.vr_ag_prop && g.vr_ag_prop2);
		qc::VR_AGDD_Phase (qstr::both_again, float (E (g_)->vr_ag_prop.bits () && E (g_)->vr_ag_prop2.bits ()));
		// if(!g.vr_ag_prop2)
		if (!E (g_)->vr_ag_prop2)
		{
			// VR_AGT_RemovePair(g);
			qc::VR_AGT_RemovePair (Ent (g_));
			// vr_agdd_case = c + 1;
			G->vr_agdd_case = c + 1.0f;
			// vr_agt_step = 0;
			G->vr_agt_step = 0.0f;
			// return;
			return;
		}
		// vr_agdd_kept = g.vr_ag_prop.vr_ag_left ? g.vr_ag_prop : g.vr_ag_prop2;
		if (E (E (g_)->vr_ag_prop)->vr_ag_left != 0.0f)
		{
			ternary_77517 = E (g_)->vr_ag_prop.ofs ();
		}
		else
		{
			ternary_77517 = E (g_)->vr_ag_prop2.ofs ();
		}
		G->vr_agdd_kept = Ent (ternary_77517);
		// VR_AGDD_Knock(g, 0);
		qc::VR_AGDD_Knock (Ent (g_), 0.0f);
		// vr_agt_step = 5;
		G->vr_agt_step = 5.0f;
		// return;
		return;
	}
	// if(vr_agt_step == 5)
	if (G->vr_agt_step == 5.0f)
	{
		// if(vr_agdd_frames < VR_AGDD_WATCH) { return; }
		if (G->vr_agdd_frames < G->ad_CLIENT_CKEYSKIN4)
		{
			return;
		}
		// VR_AGDD_Phase(sprintf("its right knocked out: holds %s", g.vr_ag_prop ? g.vr_ag_prop.netname : "nothing"),
		if (E (g_)->vr_ag_prop)
		{
			ternary_77518 = E (E (g_)->vr_ag_prop)->netname.id ();
		}
		else
		{
			ternary_77518 = qstr::nothing.id ();
		}
		bi::sprintf (qstr::its_right_knocked_out_holds_s, ternary_77518);
		// g.vr_ag_prop == vr_agdd_kept && !g.vr_ag_prop2 && !vr_agdd_kept.vr_ag_left);
		t0 = E (g_)->vr_ag_prop == G->vr_agdd_kept;
		t1 = QI (F (OFS_RETURN));
		if (QI (t0))
		{
			t2 = QCPP_ENOT (E (g_)->vr_ag_prop2);
		}
		t0 = t0 && t2;
		if (QI (t0))
		{
			t2 = !E (G->vr_agdd_kept)->vr_ag_left;
		}
		qc::VR_AGDD_Phase (Str (t1), float (t0 && t2));
		// VR_AGDD_Knock(g, 0);
		qc::VR_AGDD_Knock (Ent (g_), 0.0f);
		// vr_agdd_knock_at = time;
		G->vr_agdd_knock_at = G->time;
		// vr_agt_step = 6;
		G->vr_agt_step = 6.0f;
		// return;
		return;
	}
	// if(vr_agdd_frames < 10) { return; }
	if (G->vr_agdd_frames < 10.0f)
	{
		return;
	}
	// if(!g.vr_ag_prop2 && g.vr_ag_wid2 == -1 && g.vr_ag_prop && g.vr_ag_took_at >= vr_agdd_knock_at && !g.vr_ag_took_done)
	t0 = QCPP_ENOT (E (g_)->vr_ag_prop2);
	if (QI (t0))
	{
		t1 = QI (E (g_)->vr_ag_wid2 == -1.0f);
	}
	t0 = t0 && QF (t1);
	t1 = E (g_)->vr_ag_prop.ofs ();
	t0 = t0 && QF (t1);
	if (QI (t0))
	{
		t1 = QI (E (g_)->vr_ag_took_at >= G->vr_agdd_knock_at);
	}
	t0 = t0 && QF (t1);
	if (QI (t0))
	{
		t1 = QI (!E (g_)->vr_ag_took_done);
	}
	if (t0 && QF (t1))
	{
		// g.vr_ag_prop.netname, g.vr_ag_took_at - vr_agdd_knock_at));
		qc::VR_AGT_Print (Str (QI (bi::sprintf (qstr::dualdisarm_g_after_the_last_knock,
		                                        c,
		                                        E (E (g_)->vr_ag_prop)->netname.bits (),
		                                        E (g_)->vr_ag_took_at - G->vr_agdd_knock_at)
		                               .bits ())));
		// VR_AGDD_Phase("the last knocked out", TRUE);
		qc::VR_AGDD_Phase (qstr::the_last_knocked_out, G->TRUE_);
		// else
		// VR_AGDD_Phase("the last knocked out", !g.vr_ag_prop && !g.vr_ag_prop2 && g.vr_ag_wid == -1 && g.vr_ag_wid2 == -1);
	}
	else
	{
		t0 = QCPP_ENOT (E (g_)->vr_ag_prop);
		if (QI (t0))
		{
			t1 = QI (QCPP_ENOT (E (g_)->vr_ag_prop2));
		}
		t0 = t0 && QF (t1);
		if (QI (t0))
		{
			t1 = QI (E (g_)->vr_ag_wid == -1.0f);
		}
		t0 = t0 && QF (t1);
		if (QI (t0))
		{
			t1 = QI (E (g_)->vr_ag_wid2 == -1.0f);
		}
		qc::VR_AGDD_Phase (qstr::the_last_knocked_out, float (t0 && QF (t1)));
		// VR_AGT_RemovePair(g);
	}
	qc::VR_AGT_RemovePair (Ent (g_));
	// vr_agdd_case = c + 1;
	G->vr_agdd_case = c + 1.0f;
	// vr_agt_step = 0;
	G->vr_agt_step = 0.0f;
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_AGDD_Method ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AGDD_Method (F (OFS_PARM0));
}
void VR_AGDD_Kind ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AGDD_Kind (F (OFS_PARM0));
}
void VR_AGDD_Wid ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AGDD_Wid (F (OFS_PARM0));
}
void VR_AGDD_One ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGDD_One (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)));
	QCPP_DONEG ();
}
void VR_AGDD_Watch ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGDD_Watch (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_AGDD_Phase ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGDD_Phase (Str (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void VR_AGDD_Knock ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGDD_Knock (Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void VR_AGDD_Frame ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGDD_Frame ();
	QCPP_DONEG ();
}
} // namespace qct

#endif // QVR_TESTS
