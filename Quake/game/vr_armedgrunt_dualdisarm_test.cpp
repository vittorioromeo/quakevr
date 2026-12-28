// vr_armedgrunt_dualdisarm_test.cpp -- the game code of QuakeC's vr_armedgrunt_dualdisarm_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "game_consts.h"
#include "../vr/cvars/vr_cvars_agrunt.hpp"
#include "cvar.h"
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
namespace fld
{
constexpr int flags = 76;
constexpr int angles_y = 20;
} // namespace fld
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
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
using game::Str;

// Each knock's phases watch what it kept, for 58 frames: its going for the fallen one (0.5 to 1 s after a knock, taken up
// at once when it lies near) is a phase of its own. vr_agrunt_rearm is 0 but in that one, its value kept here; -1 not set
// aside.
float rearmKept = -1.0f;

void rearmOff ()
{
	if (rearmKept < 0.0f)
	{
		rearmKept = qvr::vr_agrunt_rearm.value;
	}
	Cvar_SetValueQuick (&qvr::vr_agrunt_rearm, 0.0f);
}

void rearmBack ()
{
	if (rearmKept >= 0.0f)
	{
		Cvar_SetValueQuick (&qvr::vr_agrunt_rearm, rearmKept);
		rearmKept = -1.0f;
	}
}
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
	QCPP_FN (VR_AGDD_Kind);
	float ternary, ternary_77501, ternary_77502, ternary_77503, ternary_77504, ternary_77505;
	// (vr_agrunt_test_kind asked for a kind past the ones this test goes through: that one alone)
	if (qbi::cvar_hget (G->cvarh_vr_agrunt_test_kind) > 3.0f)
	{
		return qbi::cvar_hget (G->cvarh_vr_agrunt_test_kind);
	}
	if (c >= 7.0f)
	{
		c = qc::mod (c - 7.0f, 3.0f);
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
		ternary_77502 = qk::VR_AM_ENFORCER;
		return ternary_77502;
	}
	if (c == 3.0f)
	{
		ternary_77503 = 2.0f;
	}
	else
	{
		if (c == 4.0f)
		{
			ternary_77504 = 3.0f;
		}
		else
		{
			if (c == 5.0f)
			{
				ternary_77505 = qk::VR_AM_ENFORCER;
			}
			else
			{
				ternary_77505 = qk::VR_AM_GRUNT;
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
	if (c >= 7.0f)
	{
		c = qc::mod (c - 7.0f, 3.0f);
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
	QCPP_FN (VR_AGDD_One);
	float ternary;
	if ((E (p)->owner != g_) || QCPP_SNE (E (p)->classname, QS ("vr_ag_weapon")))
	{
		G->vr_agdd_bad = G->vr_agdd_bad + 1.0f;
		G->vr_agdd_badwhy = QS ("owner");
	}
	glm::vec3 at = bi::weapondrawnpose (p, 0.0f, 30.0f);
	if (E (p)->vr_ag_left != 0.0f)
	{
		ternary = 1.0f;
	}
	else
	{
		ternary = 0.0f;
	}
	glm::vec3 hand = bi::weapondrawnpose (g_, ternary, 41.0f);
	if (E (p)->nextthink < (G->time - 0.100000001f))
	{
		G->vr_agdd_bad = G->vr_agdd_bad + 1.0f;
		G->vr_agdd_badwhy = QS ("its think stopped: nothing places it, nothing sends its pose");
	}
	if (qveq (at, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		G->vr_agdd_undrawn = G->vr_agdd_undrawn + 1.0f;
		return;
	}
	// (none on a ragdoll, and just after one: the hand query's the posed body's)
	if (qvne (hand, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		G->vr_agdd_gap = qbi::max_ (G->vr_agdd_gap, qbi::vlen (at - hand));
	}
}

// vr_armedgrunt_dualdisarm_test.qc:78
void VR_AGDD_Watch (Ent g_)
{
	QCPP_FN (VR_AGDD_Watch);
	float t0 = F (87704); // (read before written on a path: the VM's slot)
	float t1 = F (87717); // (read before written on a path: the VM's slot)
	int a = E (g_)->vr_ag_prop.ofs ();
	int b = E (g_)->vr_ag_prop2.ofs ();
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
		G->vr_agdd_bad = G->vr_agdd_bad + 1.0f;
		G->vr_agdd_badwhy = QS ("wid");
	}
	if ((QF (a) && QF (b)) && E (a)->vr_ag_left == E (b)->vr_ag_left)
	{
		G->vr_agdd_bad = G->vr_agdd_bad + 1.0f;
		G->vr_agdd_badwhy = QS ("both one hand");
	}
	if ((QF (a) && QCPP_ENOT (b)) && E (a)->vr_ag_left)
	{
		G->vr_agdd_bad = G->vr_agdd_bad + 1.0f;
		G->vr_agdd_badwhy = QS ("one, in its left");
	}
	if (E (g_)->vr_ag_took_at > 0.0f)
	{
		// (on its way up from the floor: not on its hand's hold yet)
		return;
	}
	if (a)
	{
		qc::VR_AGDD_One (g_, Ent (a));
	}
	if (b)
	{
		qc::VR_AGDD_One (g_, Ent (b));
	}
}

// vr_armedgrunt_dualdisarm_test.qc:106
void VR_AGDD_Phase (Str what, float ok)
{
	QCPP_FN (VR_AGDD_Phase);
	int ternary;
	float t0 = qc::VR_AGDD_Kind (G->vr_agdd_case);
	int t90 = qc::VR_AGT_Name (qc::VR_AGDD_Wid (G->vr_agdd_case)).id ();
	int head = bi::sprintf (QS ("dualdisarm %g (kind %g, %s) %s"), G->vr_agdd_case, t0, QF (t90), what).id ();
	if (G->vr_agdd_bad != 0.0f)
	{
		t0 = bi::sprintf (QS (" (%s)"), G->vr_agdd_badwhy).bits ();
		ternary = QI (t0);
	}
	else
	{
		ternary = QS ("").id ();
	}
	t0 = bi::sprintf (QS ("%s: worst gap %.1f, undrawn %g, bad slots %g%s"),
	                  head,
	                  G->vr_agdd_gap,
	                  G->vr_agdd_undrawn,
	                  G->vr_agdd_bad,
	                  ternary)
	         .bits ();
	float t1 = (ok && (G->vr_agdd_gap <= qk::VR_AGDD_GAP)) && (G->vr_agdd_bad == 0.0f);
	qc::VR_AGT_Check (Str (QI (t0)), float (t1 && (G->vr_agdd_undrawn < 15.0f)));
	G->vr_agdd_gap = 0.0f;
	G->vr_agdd_undrawn = 0.0f;
	G->vr_agdd_bad = 0.0f;
	G->vr_agdd_frames = 0.0f;
}

// vr_armedgrunt_dualdisarm_test.qc:118
void VR_AGDD_Knock (Ent g_, float left)
{
	QCPP_FN (VR_AGDD_Knock);
	int t1 = I (87717); // (read before written on a path: the VM's slot)
	int t0 = E (g_)->vr_ag_prop2.ofs ();
	if (t0)
	{
		t1 = QI (E (E (g_)->vr_ag_prop)->vr_ag_left != left);
	}
	if (QF (t0) && QF (t1))
	{
		qc::VR_AG_Swap (g_);
	}
	bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (g_)->angles.y);
	int ternary = qc::VR_AGDD_Method (G->vr_agdd_case) != 0.0f ? G->vr_agt_player.ofs () : G->world.ofs ();
	qc::VR_AG_DisarmBy (g_, Ent (ternary), G->v_right * (left != 0.0f ? -1.0f : 1.0f), 150.0f, QS ("the test's"));
}

// vr_armedgrunt_dualdisarm_test.qc:128
void VR_AGDD_Frame ()
{
	QCPP_FN (VR_AGDD_Frame);
	float t2 = F (87718); // (read before written on a path: the VM's slot)
	float t0;
	int pl = G->vr_agt_player.ofs ();
	int g_ = G->vr_agt_grunt.ofs ();
	float c = G->vr_agdd_case;
	int t1 = QCPP_ADDRESS (pl, fld::flags, 736360);
	QCPP_STOREP (t1, QI ((float)((int)(float)((int)E (pl)->flags | (int)qk::FL_GODMODE) | (int)qk::FL_NOTARGET)));
	if (G->vr_agt_step == 0.0f)
	{
		if (c >= qk::VR_AGDD_CASES)
		{
			rearmBack ();
			// pl.flags = pl.flags - (pl.flags & (FL_GODMODE | FL_NOTARGET));
			Ent (pl).set (&qfields::flags, E (pl)->flags - (float)((int)E (pl)->flags & (int)192.0f));
			bi::cvar_set (QS ("vr_agrunt_test_kind"), QS ("0"));
			qc::VR_Test_VerdictPart (QS ("test 203 over:"));
			bi::cvar_set (QS ("vr_agrunt_test"), QS ("0"));
			return;
		}
		if ((c == 0.0f) && (qbi::cvar_hget (G->cvarh_scratch1) > 0.0f))
		{
			// (scratch1 n: from case n - 1)
			c = qbi::cvar_hget (G->cvarh_scratch1) - 1.0f;
			G->vr_agdd_case = c;
		}
		rearmOff ();
		qc::VR_AGT_ClearWeapons ();
		bi::cvar_set (QS ("vr_agrunt_test_kind"), Str (QI (bi::ftos (qc::VR_AGDD_Kind (c)).bits ())));
		t0 = qc::VR_AGDD_Wid (c);
		float t91 = qc::VR_AGDD_Wid (c);
		t1 = QI (t91);
		float ternary = qc::VR_AGDD_Method (c) != 0.0f ? 60.0f : 200.0f;
		G->vr_agt_grunt = qc::VR_AGT_SpawnPair (t0, QF (t1), ternary);
		G->vr_agaw_home = E (G->vr_agt_grunt)->origin;
		G->vr_agdd_frames = 0.0f;
		G->vr_agdd_gap = 0.0f;
		G->vr_agdd_undrawn = 0.0f;
		G->vr_agdd_bad = 0.0f;
		G->vr_agt_step = 1.0f;
		return;
	}
	G->vr_agdd_frames = G->vr_agdd_frames + 1.0f;
	if (G->vr_agt_step == 1.0f)
	{
		// (its arms drawn a few frames)
		if (G->vr_agdd_frames < 20.0f)
		{
			return;
		}
		qc::VR_AGDD_Watch (Ent (g_));
		if (G->vr_agdd_frames < 30.0f)
		{
			return;
		}
		qc::VR_AGDD_Phase (QS ("both, before"), float (E (g_)->vr_ag_prop.bits () && E (g_)->vr_ag_prop2.bits ()));
		G->vr_agdd_kept = Ent (
		    E (E (g_)->vr_ag_prop)->vr_ag_left != 0.0f ? E (g_)->vr_ag_prop2.ofs () : E (g_)->vr_ag_prop.ofs ());
		if (qc::VR_AGDD_Method (c) == 2.0f)
		{
			bi::cvar_set (QS ("vr_mock_hand_to_absolute"), QS ("1"));
			qc::VR_AGPT_EmptyHand (Ent (pl));
			// pl.weaponmodel = WeaponIdToModel(WID_FIST, 0);
			Ent (pl).set (&qfields::weaponmodel, qc::WeaponIdToModel (0.0f, 0.0f));
			bi::localcmd (QS ("-grabmain\n"));
			bi::cvar_set (QS ("vr_agrunt_disarm_yank"), QS ("0"));
			Ent (pl).set (&qfields::mainhand_lastgrabtime, G->time - 2.0f);
			Ent (pl).set (&qfields::mainhand_lastreleasetime, G->time - 1.0f);
			G->vr_agt_step = 10.0f;
			return;
		}
		if (qc::VR_AGDD_Method (c) == 1.0f)
		{
			G->vr_agdd_until = G->time + qk::VR_AGDD_GIVEUP;
			G->vr_agt_step = 13.0f;
			return;
		}
		qc::VR_AGDD_Knock (Ent (g_), 1.0f);
		G->vr_agt_step = 2.0f;
		return;
	}
	if (G->vr_agt_step == 13.0f)
	{
		int lw = E (E (g_)->vr_ag_prop)->vr_ag_left != 0.0f ? E (g_)->vr_ag_prop.ofs () : G->world.ofs ();
		t0 = E (g_)->vr_ag_prop2.bits ();
		if (QI (t0))
		{
			t1 = QI (E (E (g_)->vr_ag_prop2)->vr_ag_left);
		}
		if (t0 && QF (t1))
		{
			lw = E (g_)->vr_ag_prop2.ofs ();
		}
		if (QF (lw) && (G->time < G->vr_agdd_until))
		{
			G->vr_agaw_aim = Ent (lw);
			E (g_)->vr_ag_prop.set (&qfields::nextthink, 0.0f);
			qc::VR_AGAW_DualBlow (Ent (g_));
			// (a fist closed before it struck, not a grip pressed on the weapon: the blow's grabbing bit, new this frame,
			// would take the other weapon out of the staggered enemy's hand)
			Ent (pl).set (&qfields::mainhand_lastreleasetime, G->time);
			return;
		}
		// (the blow's fist: your grip's own now)
		Ent (pl).set (&qfields::vrbits0,
		              E (pl)->vrbits0 - (float)((int)E (pl)->vrbits0 & (int)qk::QVR_VRBITS0_MAINHAND_GRABBING));
		G->vr_agdd_frames = 0.0f;
		G->vr_agt_step = 2.0f;
		return;
	}
	if (G->vr_agt_step == 10.0f)
	{
		bi::localcmd (QS ("vr_mock_hand_to main agweaponpalm 0.5 0 left\n"));
		if (G->vr_agdd_frames < 12.0f)
		{
			return;
		}
		bi::cvar_set (QS ("vr_agrunt_disarm_yank"), QS ("1"));
		bi::localcmd (QS ("+grabmain\n"));
		Ent (pl).set (&qfields::mainhand_lastgrabtime, G->time);
		Ent (pl).set (&qfields::mainhand_lastreleasetime, G->time - 1.0f);
		G->vr_agdd_until = G->time + 3.0f;
		G->vr_agt_step = 11.0f;
		G->vr_agdd_frames = 0.0f;
		return;
	}
	if (G->vr_agt_step == 11.0f)
	{
		t1 = QI (G->vr_agdd_frames < 11.0f);
		if ((E (g_)->vr_ag_tug_pl.ofs () != pl) && QF (t1))
		{
			return;
		}
		if (E (g_)->vr_ag_tug_pl.ofs () != pl)
		{
			glm::vec3 v0 = E (pl)->handpos;
			t0 = E (g_)->vr_ag_prop2.bits ();
			if (QI (t0))
			{
				t1 = QI (E (E (g_)->vr_ag_prop2)->vr_ag_left);
			}
			F (OFS_RETURN) = qbi::vlen (
			    v0 - (t0 && QF (t1) ? E (E (g_)->vr_ag_prop2)->origin : E (E (g_)->vr_ag_prop)->origin));
			qc::VR_AGT_Print (Str (QI (
			    bi::sprintf (QS ("dualdisarm %g: the press found no weapon: grabbed directly (hand %.1f off its left grip)"),
			                 c,
			                 F (OFS_RETURN))
			        .bits ())));
			if (!QI (E (E (g_)->vr_ag_prop)->vr_ag_left))
			{
				qc::VR_AG_Swap (Ent (g_));
			}
			qc::VR_AG_GrabBy (Ent (g_), Ent (pl), qk::cVR_MainHand);
		}
		bi::sprintf (QS ("dualdisarm %g: a tug %g over its %s (left %g)"),
		             c,
		             float (E (g_)->vr_ag_tug_pl.ofs () == pl),
		             E (g_)->vr_ag_prop ? E (E (g_)->vr_ag_prop)->netname.id () : QS ("nothing").id (),
		             E (E (g_)->vr_ag_prop)->vr_ag_left);
		t0 = E (g_)->vr_ag_tug_pl.ofs () == pl;
		t1 = QI (F (OFS_RETURN));
		if (QI (t0))
		{
			t2 = E (E (g_)->vr_ag_prop)->vr_ag_left;
		}
		qc::VR_AGT_Check (Str (t1), float (t0 && t2));
		G->vr_ag_tug_test_force = qbi::max_ (1.0f, qbi::cvar_hget (G->cvarh_vr_agrunt_tug_break_force)) * 1.29999995f;
		G->vr_agt_step = 12.0f;
		return;
	}
	if (G->vr_agt_step == 12.0f)
	{
		if ((E (g_)->vr_ag_tug_pl.ofs () == pl) && (G->time < G->vr_agdd_until))
		{
			return;
		}
		G->vr_ag_tug_test_force = 0.0f;
		int t93 = qc::VR_AGT_Name (E (pl)->weapon).id ();
		qc::VR_AGT_Print (Str (
		    QI (bi::sprintf (QS ("dualdisarm %g: tug over (%s): yours %s, it holds %s"),
		                     c,
		                     G->vr_ag_tug_why,
		                     t93,
		                     E (g_)->vr_ag_prop ? E (E (g_)->vr_ag_prop)->netname.id () : QS ("nothing").id ())
		            .bits ())));
		G->vr_agdd_frames = 0.0f;
		G->vr_agt_step = 2.0f;
		return;
	}
	qc::VR_AGDD_Watch (Ent (g_));
	if (G->vr_agt_step == 2.0f)
	{
		if (G->vr_agdd_frames < qk::VR_AGDD_WATCH)
		{
			return;
		}
		int ternary_77511 = E (g_)->vr_ag_prop ? E (E (g_)->vr_ag_prop)->netname.id () : QS ("nothing").id ();
		bi::sprintf (QS ("its left knocked out: holds %s%s (kept: %g)"),
		             ternary_77511,
		             E (g_)->vr_ag_prop2 ? QS (" and more").id () : QS ("").id (),
		             float (E (g_)->vr_ag_prop == G->vr_agdd_kept));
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
		G->vr_agdd_until = G->time + qk::VR_AGDD_GIVEUP;
		G->vr_agt_step = 3.0f;
		rearmBack ();
		if (qc::VR_AGDD_Method (c) != 0.0f)
		{
			bi::localcmd (QS ("-grabmain\n"));
			qc::VR_AGPT_EmptyHand (Ent (pl));
			bi::cvar_set (QS ("vr_mock_hand_to_absolute"), QS ("0"));
			qc::VR_AGAW_Calm (Ent (g_));
			if (qc::VR_AGDD_Method (c) != 0.0f)
			{
				QSETF (pl, fld::angles_y, 736708, E (pl)->angles.y + 35.0f);
				int src = qc::VR_AGT_Spawn (qc::VR_AGDD_Wid (c), 60.0f).ofs ();
				QSETF (pl, fld::angles_y, 736718, E (pl)->angles.y - 35.0f);
				G->vr_agdd_spare = qc::VR_AG_DropHeld (Ent (src), glm::vec3 (0.0f, 0.0f, 0.0f));
				qc::VR_AGT_Remove (Ent (src));
			}
		}
		return;
	}
	if (G->vr_agt_step == 3.0f)
	{
		t0 = E (g_)->vr_ag_prop2.bits ();
		if (QI (t0))
		{
			t1 = QI (E (g_)->vr_ag_took_at <= 0.0f);
		}
		if (!(t0 && QF (t1)) && (G->time < G->vr_agdd_until))
		{
			return;
		}
		int lh = E (E (g_)->vr_ag_prop)->vr_ag_left != 0.0f ? E (g_)->vr_ag_prop.ofs () : E (g_)->vr_ag_prop2.ofs ();
		t0 = QCPP_ENOT (lh);
		if (QI (t0))
		{
			F (OFS_RETURN) = qc::VR_AGDD_Method (c);
		}
		if (t0 && F (OFS_RETURN))
		{
			qc::VR_AGT_Print (Str (QI (
			    bi::sprintf (QS ("dualdisarm %g: not taken up: it at %v, the spare at %v (%s), you at %v"),
			                 c,
			                 E (g_)->origin,
			                 E (G->vr_agdd_spare)->origin,
			                 E (G->vr_agdd_spare)->classname.bits (),
			                 E (pl)->origin)
			        .bits ())));
		}
		bi::sprintf (QS ("going for the fallen one: left hand %s"), lh ? E (lh)->netname.id () : QS ("empty").id ());
		qc::VR_AGDD_Phase (Str (QI (F (OFS_RETURN))),
		                   float ((E (g_)->vr_ag_prop.bits () && E (g_)->vr_ag_prop2.bits ()) && QF (lh)));
		G->vr_agt_step = 4.0f;
		rearmOff ();
		return;
	}
	if (G->vr_agt_step == 4.0f)
	{
		if (G->vr_agdd_frames < qk::VR_AGDD_WATCH)
		{
			return;
		}
		qc::VR_AGDD_Phase (QS ("both again"), float (E (g_)->vr_ag_prop.bits () && E (g_)->vr_ag_prop2.bits ()));
		if (!E (g_)->vr_ag_prop2)
		{
			qc::VR_AGT_RemovePair (Ent (g_));
			G->vr_agdd_case = c + 1.0f;
			G->vr_agt_step = 0.0f;
			return;
		}
		G->vr_agdd_kept = Ent (
		    E (E (g_)->vr_ag_prop)->vr_ag_left != 0.0f ? E (g_)->vr_ag_prop.ofs () : E (g_)->vr_ag_prop2.ofs ());
		qc::VR_AGDD_Knock (Ent (g_), 0.0f);
		G->vr_agt_step = 5.0f;
		return;
	}
	if (G->vr_agt_step == 5.0f)
	{
		if (G->vr_agdd_frames < qk::VR_AGDD_WATCH)
		{
			return;
		}
		bi::sprintf (QS ("its right knocked out: holds %s"),
		             E (g_)->vr_ag_prop ? E (E (g_)->vr_ag_prop)->netname.id () : QS ("nothing").id ());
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
		qc::VR_AGDD_Knock (Ent (g_), 0.0f);
		G->vr_agt_step = 6.0f;
		return;
	}
	if (G->vr_agdd_frames < 10.0f)
	{
		return;
	}
	qc::VR_AGDD_Phase (QS ("the last knocked out"),
	                   float (!E (g_)->vr_ag_prop && !E (g_)->vr_ag_prop2 && E (g_)->vr_ag_wid == -1.0f &&
	                          E (g_)->vr_ag_wid2 == -1.0f));
	qc::VR_AGT_RemovePair (Ent (g_));
	G->vr_agdd_case = c + 1.0f;
	G->vr_agt_step = 0.0f;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).

#endif // QVR_TESTS
