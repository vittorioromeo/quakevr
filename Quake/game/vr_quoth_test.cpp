// vr_quoth_test.cpp -- the game code of QuakeC's vr_quoth_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/vr.h"
#include "decls/ad.h"
#include "decls/base.h"
#include "decls/combat.h"
#include "decls/vr_armedgrunt.h"
#include "gview/vr_quoth_test.h"
#include "game_fields.h"
#include "game_ent.h"
#include "vr/vr_weapon_ids.h"

#ifdef QVR_TESTS

namespace
{
namespace fld
{
constexpr int classname = 28;
constexpr int targetname = 91;
constexpr int target = 90;
constexpr int flags = 76;
constexpr int angles_y = 20;
} // namespace fld
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_QT_CountUse = 24725;
constexpr int VR_QT_CountMore = 24726;
constexpr int VR_QT_Grunts = 24727;
constexpr int VR_QT_SpawnersDone = 24728;
constexpr int VR_QT_Use = 24729;
constexpr int VR_Quoth_Test = 24730;
constexpr int VR_QP_GoalUse = 24731;
constexpr int VR_QP_Goal = 24732;
constexpr int VR_QP_Round = 24733;
constexpr int VR_Quoth_Play = 24734;
constexpr int VR_QF_Floor = 24735;
constexpr int VR_QF_Think = 24736;
constexpr int VR_Quoth_FieldTest = 24737;
constexpr int SUB_Null = 879;
constexpr int monster_army = 6104;
} // namespace fnum
using game::Ent;
using game::SelfScope;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// vr_quoth_test.qc:12
void VR_QT_CountUse ()
{
	QCPP_FN (VR_QT_CountUse);
	// void() VR_QT_CountUse = { vr_qt_uses = vr_qt_uses + 1; };
	G->vr_qt_uses = G->vr_qt_uses + 1.0f;
}

// vr_quoth_test.qc:14
void VR_QT_CountMore ()
{
	QCPP_FN (VR_QT_CountMore);
	// void() VR_QT_CountMore = { vr_qt_more = vr_qt_more + 1; };
	G->vr_qt_more = G->vr_qt_more + 1.0f;
}

// vr_quoth_test.qc:17
float VR_QT_Grunts ()
{
	QCPP_FN (VR_QT_Grunts);
	float n = F (77491); // (read before written on a path: the VM's slot)
	int e = bi::find (G->world, fld::classname, QS ("monster_army")).ofs ();
	while (frame.turn () && e)
	{
		float t0 = (float)((int)E (e)->flags & (int)qk::FL_MONSTER);
		if (t0 && (t0 != 0.0f) && (E (e)->health > 0.0f) && QCPP_SEQ (E (e)->target, QS ("vr_qt_wave")))
		{
			n = n + 1.0f;
		}
		e = bi::find (Ent (e), fld::classname, QS ("monster_army")).ofs ();
	}
	return n;
}

// vr_quoth_test.qc:27
void VR_QT_SpawnersDone (Ent self)
{
	QCPP_FN (VR_QT_SpawnersDone);
	float t0;
	if (G->vr_qt_map)
	{
		int t1 = E (G->vr_qt_map)->enemy.ofs ();
		t0 = (E (G->vr_qt_map)->cnt == 0.0f) && QF (t1) && E (E (G->vr_qt_map)->enemy)->modelindex;
		bi::sprintf (QS ("the map's spawner made its %g %s"),
		             E (G->vr_qt_map)->count,
		             E (G->vr_qt_map)->spawnclassname.bits ());
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
	}
	float t90 = qc::VR_QT_Grunts ();
	t0 = (t90 - G->vr_qt_before) == 2.0f;
	F (OFS_RETURN) = qc::VR_QT_Grunts ();
	bi::sprintf (QS ("the made spawner made 2 grunts carrying its target (%g)"), F (OFS_RETURN) - G->vr_qt_before);
	qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
	qc::VR_Test_Verdict ();
	bi::remove (self);
}

// vr_quoth_test.qc:38
void VR_QT_Use (Ent s)
{
	QCPP_FN (VR_QT_Use);
	const SelfScope selfScope (s);
	QCALLD (E (s)->use);
}

// vr_quoth_test.qc:47
void VR_Quoth_Test (Ent p)
{
	QCPP_FN (VR_Quoth_Test);
	// (not ECHO: its localcmd would queue after a script's quit)
	qc::VR_Test_BeginFlags (QS ("quothkeys"), qk::VR_TEST_LOUD);
	int t = bi::spawn ().ofs ();
	Ent (t).set (&qfields::classname, QS ("vr_qt_target"));
	Ent (t).set (&qfields::use, game::Fn (fnum::VR_QT_CountUse));
	Ent (t).set (&qfields::targetname2, QS ("vr_qt_second"));
	Ent (t).set (&qfields::targetname3, QS ("vr_qt_third"));
	G->vr_qt_uses = 0.0f;
	// (this map's aliases once more: the old ones renamed first, so each entity keeps one)
	G->vr_quoth_aliased = 0.0f;
	int u = bi::find (G->world, fld::classname, QS ("vr_quoth_alias")).ofs ();
	while (frame.turn () && u)
	{
		Ent (u).set (&qfields::classname, QS ("vr_qt_oldalias"));
		u = bi::find (Ent (u), fld::classname, QS ("vr_quoth_alias")).ofs ();
	}
	u = bi::find (G->world, fld::classname, QS ("vr_qt_oldalias")).ofs ();
	while (frame.turn () && u)
	{
		E (u)->owner.set (&qfields::targetname2, QS (""));
		E (u)->owner.set (&qfields::targetname3, QS (""));
		u = bi::find (Ent (u), fld::classname, QS ("vr_qt_oldalias")).ofs ();
	}
	// (fired by its target3 and target4 through its relays)
	int w = bi::spawn ().ofs ();
	Ent (w).set (&qfields::classname, QS ("vr_qt_more"));
	Ent (w).set (&qfields::targetname, QS ("vr_qt_more"));
	Ent (w).set (&qfields::use, game::Fn (fnum::VR_QT_CountMore));
	int s = bi::spawn ().ofs ();
	Ent (s).set (&qfields::classname, QS ("vr_qt_source"));
	Ent (s).set (&qfields::ad_target4, QS ("vr_qt_more"));
	Ent (s).set (&qfields::ad_target3, QS ("vr_qt_more"));
	G->vr_qt_more = 0.0f;
	qc::VR_Quoth_Frame ();
	int oself = G->self.ofs ();
	G->self = Ent (s);
	G->ad_activator = p;
	G->activator = p;
	qc::ad_SUB_UseTargets ();
	G->self = Ent (oself);
	int t0 = QI (G->vr_qt_more == 2.0f);
	bi::sprintf (QS ("its target3 and target4 both used (%g)"), G->vr_qt_more);
	qc::VR_Test_Check (QF (t0), Str (QI (F (OFS_RETURN))));
	u = bi::spawn ().ofs ();
	Ent (u).set (&qfields::target, QS ("vr_qt_second"));
	oself = G->self.ofs ();
	G->self = Ent (u);
	G->activator = p;
	qc::SUB_UseTargets ();
	t0 = QI (G->vr_qt_uses == 1.0f);
	bi::sprintf (QS ("used by its targetname2 once (%g)"), G->vr_qt_uses);
	qc::VR_Test_Check (QF (t0), Str (QI (F (OFS_RETURN))));
	Ent (u).set (&qfields::target, QS ("vr_qt_third"));
	qc::SUB_UseTargets ();
	G->self = Ent (oself);
	t0 = QI (G->vr_qt_uses == 2.0f);
	int t1 = QI (G->vr_qt_uses - 1.0f);
	bi::sprintf (QS ("used by its targetname3 once (%g in all)"), t1);
	qc::VR_Test_Check (QF (t0), Str (QI (F (OFS_RETURN))));
	// (its count3 is known only by its targetname3: the engine made that its name)
	if (QCPP_SEQ (G->mapname, QS ("kellbase1")))
	{
		u = bi::find (G->world, fld::targetname, QS ("count3")).ofs ();
		t0 = QI (QCPP_SEQ (E (u)->classname, QS ("trigger_counter")));
		if (t0)
		{
			t1 = QI (QCPP_SEQ (E (u)->targetname3, QS ("")));
		}
		t0 = QI (QF (t0) && QF (t1));
		bi::sprintf (QS ("count3, named only by targetname3, kept as its targetname (%s)"), E (u)->classname.bits ());
		qc::VR_Test_Check (QF (t0), Str (QI (F (OFS_RETURN))));
	}
	G->vr_qt_map = Ent (bi::find (G->world, fld::classname, QS ("info_multispawn")).ofs ());
	if (G->vr_qt_map)
	{
		t0 = E (G->vr_qt_map)->spawnfunction.num ();
		if (t0)
		{
			t1 = QI (QCPP_SNE (E (G->vr_qt_map)->spawnclassname, QS ("")));
		}
		t0 = QI (QF (t0) && QF (t1) && QCPP_SNE (E (G->vr_qt_map)->spawnclassname, QS ("monster")));
		bi::sprintf (QS ("the map's spawner named its thing from spawnfunction (%s)"),
		             E (G->vr_qt_map)->spawnclassname.bits ());
		qc::VR_Test_Check (QF (t0), Str (QI (F (OFS_RETURN))));
		qc::VR_QT_Use (G->vr_qt_map);
	}
	G->vr_qt_made = Ent (bi::spawn ().ofs ());
	G->vr_qt_made.set (&qfields::classname, QS ("info_multispawn"));
	G->vr_qt_made.set (&qfields::spawnfunction, game::Fn (fnum::monster_army));
	G->vr_qt_made.set (&qfields::spawnclassname, QS ("monster_army"));
	G->vr_qt_made.set (&qfields::count, 2.0f);
	G->vr_qt_made.set (&qfields::target, QS ("vr_qt_wave"));
	bi::makevectors (E (p)->angles);
	bi::setorigin (G->vr_qt_made, (E (p)->origin + (G->v_forward * 160.0f)) + glm::vec3 (0.0f, 0.0f, 8.0f));
	oself = G->self.ofs ();
	G->self = G->vr_qt_made;
	qc::info_multispawn (game::self ());
	G->self = Ent (oself);
	G->vr_qt_before = qc::VR_QT_Grunts ();
	qc::VR_QT_Use (G->vr_qt_made);
	w = bi::spawn ().ofs ();
	Ent (w).set (&qfields::think, game::Fn (fnum::VR_QT_SpawnersDone));
	Ent (w).set (&qfields::nextthink, (G->time + 0.600000024f) + 0.5f);
}

// vr_quoth_test.qc:139
void VR_QP_GoalUse ()
{
	QCPP_FN (VR_QP_GoalUse);
	// void() VR_QP_GoalUse = { vr_qp_goalused = vr_qp_goalused + 1; };
	G->vr_qp_goalused = G->vr_qp_goalused + 1.0f;
}

// vr_quoth_test.qc:142
Str VR_QP_Goal ()
{
	QCPP_FN (VR_QP_Goal);
	// its four waves' counters (wave1..wave4, keyblock)
	if (QCPP_SEQ (G->mapname, QS ("ne_marb")))
	{
		return QS ("keyblockmarb");
	}
	// its stages' counters, the final power count
	if (QCPP_SEQ (G->mapname, QS ("metmon")))
	{
		return QS ("phase4_relay");
	}
	// its point trigger's target; hordes on the way
	if (QCPP_SEQ (G->mapname, QS ("lpqsp1")))
	{
		return QS ("voreo");
	}
	// the 16 kills that open its exit (the plasma gun's spawner)
	if (QCPP_SEQ (G->mapname, QS ("kellbase1")))
	{
		return QS ("exitlock");
	}
	if (QCPP_SEQ (G->mapname, QS ("e1m1quoth")))
	{
		return QS ("ramproom_door");
	}
	return QS ("");
}

// vr_quoth_test.qc:152
void VR_QP_Round ()
{
	QCPP_FN (VR_QP_Round);
	float awake = F (77495); // (read before written on a path: the VM's slot)
	int t0;
	if (QI (QCPP_SNE (E (G->vr_qp_player)->classname, QS ("player"))))
	{
		G->vr_qp_player = Ent (bi::find (G->world, fld::classname, QS ("player")).ofs ());
		if (!G->vr_qp_player)
		{
			game::self ().set (&qfields::nextthink, G->time + 0.5f);
			return;
		}
	}
	int t2 = QCPP_ADDRESS (G->vr_qp_player, fld::flags, 838366);
	QCPP_STOREP (t2, QI ((float)((int)E (G->vr_qp_player)->flags | (int)qk::FL_GODMODE)));
	G->vr_qp_round = G->vr_qp_round + 1.0f;
	int e = bi::nextent (G->world).ofs ();
	while (frame.turn () && e)
	{
		t0 = QI ((float)((int)E (e)->flags & (int)qk::FL_MONSTER));
		t2 = QI ((QF (t0) != 0.0f) && !E (e)->vr_qp_mark);
		if (QF (t0) && QF (t2))
		{
			Ent (e).set (&qfields::vr_qp_mark, 1.0f);
			if (G->vr_qp_round > 1.0f)
			{
				G->vr_qp_made = G->vr_qp_made + 1.0f;
			}
		}
		e = bi::nextent (Ent (e)).ofs ();
	}
	int oself = G->self.ofs ();
	int oother = G->other.ofs ();
	e = bi::nextent (G->world).ofs ();
	while (frame.turn () && e)
	{
		t0 = E (e)->touch.num ();
		if (t0)
		{
			t2 = QI (E (e)->vr_qp_mark != 2.0f);
		}
		t0 = QI (QF (t0) && QF (t2));
		if (t0)
		{
			t2 = QI (E (e)->solid == qk::SOLID_TRIGGER);
		}
		t0 = QI (QF (t0) && QF (t2));
		if (t0)
		{
			t2 = QI (QCPP_SEQ (E (e)->classname, QS ("trigger_once")) ||
			         QCPP_SEQ (E (e)->classname, QS ("trigger_multiple")) ||
			         QCPP_SEQ (E (e)->classname, QS ("trigger_once_point")) ||
			         QCPP_SEQ (E (e)->classname, QS ("trigger_secret")) ||
			         QCPP_SEQ (E (e)->classname, QS ("trigger_secret_point")));
		}
		if (QF (t0) && QF (t2))
		{
			t0 = QI (QCPP_SEQ (E (e)->classname, QS ("trigger_once")));
			if (!t0)
			{
				t2 = QI (QCPP_SEQ (E (e)->classname, QS ("trigger_once_point")));
			}
			t0 = QI (QF (t0) || QF (t2));
			if (!t0)
			{
				t2 = QI (QCPP_SEQ (E (e)->classname, QS ("trigger_secret_point")));
			}
			if (QF (t0) || QF (t2))
			{
				Ent (e).set (&qfields::vr_qp_mark, 2.0f);
			}
			G->self = Ent (e);
			G->other = G->vr_qp_player;
			G->activator = G->vr_qp_player;
			QCALLD (E (e)->touch);
			G->vr_qp_touched = G->vr_qp_touched + 1.0f;
		}
		e = bi::nextent (Ent (e)).ofs ();
	}
	e = bi::find (G->world, fld::classname, QS ("func_button")).ofs ();
	while (frame.turn () && e)
	{
		t0 = QI (E (e)->vr_qp_mark != 3.0f);
		if (t0)
		{
			t2 = QI (E (e)->state == qk::STATE_BOTTOM);
		}
		t0 = QI (QF (t0) && QF (t2));
		if (t0)
		{
			t2 = QI (E (e)->touch.bits () || E (e)->takedamage);
		}
		if (QF (t0) && QF (t2))
		{
			if (E (e)->takedamage != 0.0f)
			{
				G->self = Ent (oself);
				qc::T_Damage (Ent (e), G->vr_qp_player, G->vr_qp_player, E (e)->health + 1.0f);
			}
			else
			{
				G->self = Ent (e);
				G->other = G->vr_qp_player;
				G->activator = G->vr_qp_player;
				if (E (e)->handtouch)
				{
					QCALLD (E (e)->handtouch);
				}
				else
				{
					QCALLD (E (e)->touch);
				}
			}
			if (E (e)->state == qk::STATE_UP)
			{
				Ent (e).set (&qfields::vr_qp_mark, 3.0f);
				G->vr_qp_pressed = G->vr_qp_pressed + 1.0f;
			}
		}
		e = bi::find (Ent (e), fld::classname, QS ("func_button")).ofs ();
	}
	G->self = Ent (oself);
	G->other = Ent (oother);
	e = bi::nextent (G->world).ofs ();
	while (frame.turn () && e)
	{
		if ((float)((int)E (e)->flags & (int)qk::FL_MONSTER) && (E (e)->health > 0.0f) && E (e)->takedamage &&
		    (E (e)->solid != qk::SOLID_NOT) && E (e)->modelindex)
		{
			awake = awake + 1.0f;
			qc::T_Damage (Ent (e), G->vr_qp_player, G->vr_qp_player, E (e)->health + 100.0f);
			G->vr_qp_killed = G->vr_qp_killed + 1.0f;
		}
		e = bi::nextent (Ent (e)).ofs ();
	}
	if (G->vr_qp_goalused != 0.0f)
	{
		G->vr_qp_after = G->vr_qp_after + 1.0f;
	}
	t2 = QI (G->vr_qp_round >= 90.0f);
	if ((G->vr_qp_after >= 2.0f) || QF (t2) || (QCPP_SEQ (qc::VR_QP_Goal (), QS ("")) && (G->vr_qp_round >= 30.0f)))
	{
		t0 = QI (G->vr_qp_killed > 0.0f);
		bi::sprintf (QS ("%s: %g monsters killed in %g rounds, %g made by spawners, %g triggers touched, %g buttons pressed"),
		             G->mapname,
		             G->vr_qp_killed,
		             G->vr_qp_round,
		             G->vr_qp_made,
		             G->vr_qp_touched,
		             G->vr_qp_pressed);
		qc::VR_Test_Check (QF (t0), Str (QI (F (OFS_RETURN))));
		if (QCPP_SNE (qc::VR_QP_Goal (), QS ("")))
		{
			t0 = QI (G->vr_qp_goalused > 0.0f);
			I (OFS_RETURN) = qc::VR_QP_Goal ().id ();
			int t1 = QI (F (OFS_RETURN));
			int ternary = G->vr_qp_goalused != 0.0f
			                  ? QI (bi::sprintf (QS ("reached in round %g"), G->vr_qp_round - G->vr_qp_after).bits ())
			                  : QS ("timed out").id ();
			bi::sprintf (QS ("%s: its last stage (%s) %s"), G->mapname, t1, ternary);
			qc::VR_Test_Check (QF (t0), Str (QI (F (OFS_RETURN))));
		}
		// (where the flow stopped: each counter's uses still to come, and
		if (QCPP_SNE (qc::VR_QP_Goal (), QS ("")) && !G->vr_qp_goalused)
		{
			e = bi::find (G->world, fld::classname, QS ("trigger_counter")).ofs ();
			while (frame.turn () && e)
			{
				bi::bprint (bi::sprintf (QS ("quothplay: counter %s (%s) %g of %g left, state %g\n"),
				                         E (e)->targetname.bits (),
				                         E (e)->target.bits (),
				                         E (e)->count,
				                         E (e)->height,
				                         E (e)->ad_estate));
				e = bi::find (Ent (e), fld::classname, QS ("trigger_counter")).ofs ();
			}
			int t90 = qc::VR_QP_Goal ().id ();
			e = bi::find (G->world, fld::target, Str (t90)).ofs ();
			while (frame.turn () && e)
			{
				t0 = QI ((E (e)->touch != game::Fn (fnum::SUB_Null)) && (E (e)->touch.num () != I (616)));
				bi::bprint (bi::sprintf (QS ("quothplay: source %s %s: solid %g, touch %g, use %g, state %g, size %v\n"),
				                         E (e)->classname.bits (),
				                         E (e)->targetname.bits (),
				                         E (e)->solid,
				                         t0,
				                         QI (E (e)->use.num () != I (616)),
				                         E (e)->ad_estate,
				                         E (e)->size));
				int t91 = qc::VR_QP_Goal ().id ();
				e = bi::find (Ent (e), fld::target, Str (t91)).ofs ();
			}
		}
		qc::VR_Test_Check (float (E (G->vr_qp_player)->health > 0.0f), QS ("the player alive (god)"));
		qc::VR_Test_Verdict ();
		// (quoth_play.sh's next step, its alias; elsewhere an unknown command)
		bi::localcmd (QS ("qp_next\n"));
		bi::remove (G->self);
		return;
	}
	game::self ().set (&qfields::nextthink, G->time + 1.0f);
}

// vr_quoth_test.qc:258
void VR_Quoth_Play (Ent p)
{
	QCPP_FN (VR_Quoth_Play);
	qc::VR_Test_BeginFlags (QS ("quothplay"), qk::VR_TEST_LOUD);
	G->vr_qp_player = p;
	G->vr_qp_made = 0.0f;
	G->vr_qp_after = 0.0f;
	G->vr_qp_goalused = 0.0f;
	G->vr_qp_pressed = 0.0f;
	G->vr_qp_touched = 0.0f;
	G->vr_qp_killed = 0.0f;
	G->vr_qp_round = 0.0f;
	if (QCPP_SNE (qc::VR_QP_Goal (), QS ("")))
	{
		int s = bi::spawn ().ofs ();
		Ent (s).set (&qfields::classname, QS ("vr_qp_goal"));
		Ent (s).set (&qfields::targetname, qc::VR_QP_Goal ());
		Ent (s).set (&qfields::use, game::Fn (fnum::VR_QP_GoalUse));
	}
	int w = bi::spawn ().ofs ();
	Ent (w).set (&qfields::classname, QS ("vr_qp_driver"));
	Ent (w).set (&qfields::think, game::Fn (fnum::VR_QP_Round));
	Ent (w).set (&qfields::nextthink, G->time + 0.5f);
}

// vr_quoth_test.qc:289
glm::vec3 VR_QF_Floor (glm::vec3 at)
{
	QCPP_FN (VR_QF_Floor);
	bi::traceline (at, at - glm::vec3 (0.0f, 0.0f, 256.0f), 1.0f, G->world);
	return G->trace_endpos + glm::vec3 (0.0f, 0.0f, 24.0300007f);
}

// vr_quoth_test.qc:295
void VR_QF_Think ()
{
	QCPP_FN (VR_QF_Think);
	if (G->time < G->vr_qf_end)
	{
		if ((E (G->vr_qf_foe)->health > 0.0f) && (E (G->vr_qf_foe)->enemy != G->vr_qf_player))
		{
			const SelfScope selfScope (G->vr_qf_foe);
			game::self ().set (&qfields::enemy, G->vr_qf_player);
			qc::FoundTarget (game::self ());
		}
		game::self ().set (&qfields::nextthink, G->time + 0.100000001f);
		return;
	}
	float hits = G->vr_twall_monhits - G->vr_qf_hits0;
	float t0 = hits <= 2.0f;
	bi::sprintf (QS ("the enforcer behind it touched it %g times in 20 s (at most 2), health %g, at %v"),
	             hits,
	             E (G->vr_qf_foe)->health,
	             E (G->vr_qf_foe)->origin);
	qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
	t0 = E (G->vr_qf_player)->health;
	qc::VR_Test_Check (float (t0 > 0.0f), QS ("the player alive (god)"));
	int fx = bi::find (G->world, fld::classname, QS ("vr_twall_fx")).ofs ();
	if (fx)
	{
		t0 = E (fx)->owner == G->vr_qf_wall;
	}
	t0 = QF (fx) && t0 && (E (fx)->color == 47.0f) && (E (fx)->count == 50.0f);
	bi::sprintf (QS ("its particle field made (Quoth's spawnflag 2: colour %g, %g sparks a tenth)"),
	             E (fx)->color,
	             E (fx)->count);
	qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
	t0 = (G->vr_twall_sparks - G->vr_qf_sparks0) > 1000.0f;
	bi::sprintf (QS ("its sparks drawn with you near: %g in 20 s"), G->vr_twall_sparks - G->vr_qf_sparks0);
	qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
	qc::VR_Test_Verdict ();
	bi::remove (G->self);
}

// vr_quoth_test.qc:323
void VR_Quoth_FieldTest (Ent p)
{
	QCPP_FN (VR_Quoth_FieldTest);
	float t4 = F (88024); // (read before written on a path: the VM's slot)
	qc::VR_Test_BeginFlags (QS ("quothfield"), qk::VR_TEST_LOUD);
	G->vr_qf_player = p;
	G->vr_qf_wall = G->world;
	int e = bi::nextent (G->world).ofs ();
	while (frame.turn () && e)
	{
		float t3 = E (e)->ad_classtype == qk::ad_CT_FUNCTOGWALL;
		if (QI (t3))
		{
			t4 = E (e)->dmg > 0.0f;
		}
		t3 = t3 && t4;
		if (QI (t3))
		{
			t4 = E (e)->ad_estate == qk::ad_ESTATE_ON;
		}
		if (t3 && t4)
		{
			G->vr_qf_wall = Ent (e);
		}
		e = bi::nextent (Ent (e)).ofs ();
	}
	if (!G->vr_qf_wall)
	{
		qc::VR_Test_Check (0.0f, QS ("a hurting togglewall on this map (kellbase1)"));
		qc::VR_Test_Verdict ();
		return;
	}
	glm::vec3 c = (E (G->vr_qf_wall)->absmin + E (G->vr_qf_wall)->absmax) * 0.5f;
	glm::vec3 sz = E (G->vr_qf_wall)->absmax - E (G->vr_qf_wall)->absmin;
	glm::vec3 n = glm::vec3 (0.0f, 0.0f, 1.0f);
	if ((sz.x <= sz.y) && (sz.x <= sz.z))
	{
		n = glm::vec3 (1.0f, 0.0f, 0.0f);
	}
	else if (sz.y <= sz.z)
	{
		n = glm::vec3 (0.0f, 1.0f, 0.0f);
	}
	bi::setorigin (p, qc::VR_QF_Floor (c + (n * 96.0f)));
	p.set (&qfields::v_angle, bi::vectoangles (glm::vec3 (0.0f, 0.0f, 0.0f) - n));
	p.set (&qfields::angles, QV (OFS_RETURN));
	p.set (&qfields::fixangle, 1.0f);
	e = bi::spawn ().ofs ();
	bi::setorigin (Ent (e), qc::VR_QF_Floor (c - (n * 96.0f)));
	bi::vectoyaw (n);
	QSETF (e, fld::angles_y, 838841, F (OFS_RETURN));
	Ent (e).set (&qfields::weapon, WID_ENFRIFLE);
	int w = G->self.ofs ();
	G->self = Ent (e);
	qc::VR_AM_Spawn (qk::VR_AM_ENFORCER);
	G->self = Ent (w);
	Ent (e).set (&qfields::health, 1000.0f);
	G->vr_qf_foe = Ent (e);
	G->vr_qf_hits0 = G->vr_twall_monhits;
	G->vr_qf_sparks0 = G->vr_twall_sparks;
	G->vr_qf_end = G->time + 20.0f;
	bi::bprint (
	    bi::sprintf (QS ("quothfield: wall at %v size %v, you at %v, the enforcer at %v\n"), c, sz, E (p)->origin, E (e)->origin));
	w = bi::spawn ().ofs ();
	Ent (w).set (&qfields::classname, QS ("vr_qf_driver"));
	Ent (w).set (&qfields::think, game::Fn (fnum::VR_QF_Think));
	Ent (w).set (&qfields::nextthink, G->time + 1.0f);
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).

#endif // QVR_TESTS
