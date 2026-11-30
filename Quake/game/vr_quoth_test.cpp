// vr_quoth_test.cpp -- the game code of QuakeC's vr_quoth_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "decls/vr.h"
#include "decls/ad.h"
#include "decls/base.h"
#include "decls/combat.h"
#include "decls/vr_armedgrunt.h"
#include "gview/vr_quoth_test.h"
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
constexpr int classname = 28;
constexpr int targetname = 91;
constexpr int target = 90;
constexpr int flags = 76;
constexpr int angles_y = 20;
} // namespace fld
namespace qb
{
constexpr int find = 17;
constexpr int sprintf = 65;
constexpr int remove = 14;
constexpr int spawn = 13;
constexpr int makevectors = 2;
constexpr int setorigin = 3;
constexpr int nextent = 41;
constexpr int bprint = 21;
constexpr int localcmd = 39;
constexpr int traceline = 15;
constexpr int vectoangles = 44;
constexpr int vectoyaw = 12;
} // namespace qb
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
} // namespace fnum
using game::FnFrame;
using game::Ent;
} // namespace

namespace qc
{

// vr_quoth_test.qc:12
void VR_QT_CountUse ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_QT_CountUse, 2);
	// void() VR_QT_CountUse = { vr_qt_uses = vr_qt_uses + 1; };
	G->vr_qt_uses = G->vr_qt_uses + 1.0f;
}

// vr_quoth_test.qc:14
void VR_QT_CountMore ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_QT_CountMore, 2);
	// void() VR_QT_CountMore = { vr_qt_more = vr_qt_more + 1; };
	G->vr_qt_more = G->vr_qt_more + 1.0f;
}

// vr_quoth_test.qc:17
float VR_QT_Grunts ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_QT_Grunts, 4);
	float n = F(77491); // (read before written on a path: the VM's slot)
	float t0, t1;
	int e;
	// for (e = find(world, classname, "monster_army"); e; e = find(e, classname, "monster_army"))
	e = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53651, "monster_army"));
	for (;;)
	{
		frame.loop (1);
		if (!e) break;
		// if (e.flags & FL_MONSTER && e.health > 0 && e.target == "vr_qt_wave")
		t0 = (float)((int)E(e)->flags & (int)G->FL_MONSTER_);
		t1 = t0 != 0.0f;
		if (QI(t1))
		{
			t1 = E(e)->health > 0.0f;
		}
		t0 = t0 && t1;
		if (QI(t0))
		{
			t1 = QCPP_SEQ(E(e)->target, QSTR(76482, "vr_qt_wave"));
		}
		if (t0 && t1)
		{
			// n = n + 1;
			n = n + 1.0f;
		}
		e = QBUILTINI(qb::find, e, fld::classname, QSTR(53651, "monster_army"));
	}
	// return n;
	return n;
}

// vr_quoth_test.qc:27
void VR_QT_SpawnersDone ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_QT_SpawnersDone, 1);
	float t0;
	int t1;
	// if (vr_qt_map)
	if (G->vr_qt_map)
	{
		// VR_Test_Check(vr_qt_map.cnt == 0 && vr_qt_map.enemy && vr_qt_map.enemy.modelindex,
		t1 = E(G->vr_qt_map)->enemy.ofs ();
		t0 = (E(G->vr_qt_map)->cnt == 0.0f) && QF(t1);
		if (QI(t0))
		{
			t1 = QI(E(E(G->vr_qt_map)->enemy)->modelindex);
		}
		t0 = t0 && QF(t1);
		// sprintf("the map's spawner made its %g %s", vr_qt_map.count, vr_qt_map.spawnclassname));
		QBUILTIN(qb::sprintf, QSTR(76483, "the map's spawner made its %g %s"), E(G->vr_qt_map)->count, E(G->vr_qt_map)->spawnclassname.bits ());
		qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
	}
	// VR_Test_Check(VR_QT_Grunts() - vr_qt_before == 2,
	F(OFS_RETURN) = qc::VR_QT_Grunts();
	t0 = (F(OFS_RETURN) - G->vr_qt_before) == 2.0f;
	// sprintf("the made spawner made 2 grunts carrying its target (%g)", VR_QT_Grunts() - vr_qt_before));
	F(OFS_RETURN) = qc::VR_QT_Grunts();
	QBUILTIN(qb::sprintf, QSTR(76484, "the made spawner made 2 grunts carrying its target (%g)"), F(OFS_RETURN) - G->vr_qt_before);
	qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
	// VR_Test_Verdict();
	qc::VR_Test_Verdict();
	// remove(self);
	QBUILTIN(qb::remove, G->self);
	// };
}

// vr_quoth_test.qc:38
void VR_QT_Use (int s)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_QT_Use, 4);
	int oself;
	// oself = self;
	oself = G->self.ofs ();
	// self = s;
	G->self = Ent (s);
	// s.use();
	QCALLD(E(s)->use);
	// self = oself;
	G->self = Ent (oself);
	// };
}

// vr_quoth_test.qc:47
void VR_Quoth_Test (int p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Quoth_Test, 3);
	int t, u, oself, w, s, t0, t1;
	// VR_Test_BeginFlags("quothkeys", VR_TEST_LOUD); // (not ECHO: its localcmd would queue after a script's quit)
	qc::VR_Test_BeginFlags(QSTR(76485, "quothkeys"), G->TRUE_);
	// t = spawn();
	t = QBUILTINI(qb::spawn);
	// t.classname = "vr_qt_target";
	Ent (t).set (&qfields::classname, game::Str (QSTR(76486, "vr_qt_target")));
	// t.use = VR_QT_CountUse;
	Ent (t).set (&qfields::use, G->VR_QT_CountUse);
	// t.targetname2 = "vr_qt_second";
	Ent (t).set (&qfields::targetname2, game::Str (QSTR(76487, "vr_qt_second")));
	// t.targetname3 = "vr_qt_third";
	Ent (t).set (&qfields::targetname3, game::Str (QSTR(76488, "vr_qt_third")));
	// vr_qt_uses = 0;
	G->vr_qt_uses = 0.0f;
	// vr_quoth_aliased = 0; // (this map's aliases once more: the old ones renamed first, so each entity keeps one)
	G->vr_quoth_aliased = 0.0f;
	// for (u = find(world, classname, "vr_quoth_alias"); u; u = find(u, classname, "vr_quoth_alias"))
	u = QBUILTINI(qb::find, G->world, fld::classname, QSTR(76465, "vr_quoth_alias"));
	for (;;)
	{
		frame.loop (1);
		if (!u) break;
		// u.classname = "vr_qt_oldalias";
		Ent (u).set (&qfields::classname, game::Str (QSTR(76489, "vr_qt_oldalias")));
		u = QBUILTINI(qb::find, u, fld::classname, QSTR(76465, "vr_quoth_alias"));
	}
	// for (u = find(world, classname, "vr_qt_oldalias"); u; u = find(u, classname, "vr_qt_oldalias"))
	u = QBUILTINI(qb::find, G->world, fld::classname, QSTR(76489, "vr_qt_oldalias"));
	for (;;)
	{
		frame.loop (1);
		if (!u) break;
		// u.owner.targetname2 = "";
		Ent (E(u)->owner).set (&qfields::targetname2, game::Str (QSTR(53425, "")));
		// u.owner.targetname3 = "";
		Ent (E(u)->owner).set (&qfields::targetname3, game::Str (QSTR(53425, "")));
		// }
		u = QBUILTINI(qb::find, u, fld::classname, QSTR(76489, "vr_qt_oldalias"));
	}
	// w = spawn(); // (fired by its target3 and target4 through its relays)
	w = QBUILTINI(qb::spawn);
	// w.classname = "vr_qt_more";
	Ent (w).set (&qfields::classname, game::Str (QSTR(76490, "vr_qt_more")));
	// w.targetname = "vr_qt_more";
	Ent (w).set (&qfields::targetname, game::Str (QSTR(76490, "vr_qt_more")));
	// w.use = VR_QT_CountMore;
	Ent (w).set (&qfields::use, G->VR_QT_CountMore);
	// s = spawn();
	s = QBUILTINI(qb::spawn);
	// s.classname = "vr_qt_source";
	Ent (s).set (&qfields::classname, game::Str (QSTR(76491, "vr_qt_source")));
	// s.ad_target3 = s.ad_target4 = "vr_qt_more";
	Ent (s).set (&qfields::ad_target4, game::Str (QSTR(76490, "vr_qt_more")));
	Ent (s).set (&qfields::ad_target3, game::Str (QSTR(76490, "vr_qt_more")));
	// vr_qt_more = 0;
	G->vr_qt_more = 0.0f;
	// VR_Quoth_Frame();
	qc::VR_Quoth_Frame();
	// oself = self;
	oself = G->self.ofs ();
	// self = s;
	G->self = Ent (s);
	// activator = ad_activator = p;
	G->ad_activator = Ent (p);
	G->activator = Ent (p);
	// ad_SUB_UseTargets();
	qc::ad_SUB_UseTargets();
	// self = oself;
	G->self = Ent (oself);
	// VR_Test_Check(vr_qt_more == 2, sprintf("its target3 and target4 both used (%g)", vr_qt_more));
	t0 = QI(G->vr_qt_more == 2.0f);
	QBUILTIN(qb::sprintf, QSTR(76492, "its target3 and target4 both used (%g)"), G->vr_qt_more);
	qc::VR_Test_Check(QF(t0), QI(F(OFS_RETURN)));
	// u = spawn();
	u = QBUILTINI(qb::spawn);
	// u.target = "vr_qt_second";
	Ent (u).set (&qfields::target, game::Str (QSTR(76487, "vr_qt_second")));
	// oself = self;
	oself = G->self.ofs ();
	// self = u;
	G->self = Ent (u);
	// activator = p;
	G->activator = Ent (p);
	// SUB_UseTargets();
	qc::SUB_UseTargets();
	// VR_Test_Check(vr_qt_uses == 1, sprintf("used by its targetname2 once (%g)", vr_qt_uses));
	t0 = QI(G->vr_qt_uses == 1.0f);
	QBUILTIN(qb::sprintf, QSTR(76493, "used by its targetname2 once (%g)"), G->vr_qt_uses);
	qc::VR_Test_Check(QF(t0), QI(F(OFS_RETURN)));
	// u.target = "vr_qt_third";
	Ent (u).set (&qfields::target, game::Str (QSTR(76488, "vr_qt_third")));
	// SUB_UseTargets();
	qc::SUB_UseTargets();
	// self = oself;
	G->self = Ent (oself);
	// VR_Test_Check(vr_qt_uses == 2, sprintf("used by its targetname3 once (%g in all)", vr_qt_uses - 1));
	t0 = QI(G->vr_qt_uses == 2.0f);
	t1 = QI(G->vr_qt_uses - 1.0f);
	QBUILTIN(qb::sprintf, QSTR(76494, "used by its targetname3 once (%g in all)"), t1);
	qc::VR_Test_Check(QF(t0), QI(F(OFS_RETURN)));
	// if (mapname == "kellbase1") // (its count3 is known only by its targetname3: the engine made that its name)
	if (QCPP_SEQ(G->mapname, QSTR(76474, "kellbase1")))
	{
		// u = find(world, targetname, "count3");
		u = QBUILTINI(qb::find, G->world, fld::targetname, QSTR(76495, "count3"));
		// VR_Test_Check(u.classname == "trigger_counter" && u.targetname3 == "",
		t0 = QI(QCPP_SEQ(E(u)->classname, QSTR(57223, "trigger_counter")));
		if (t0)
		{
			t1 = QI(QCPP_SEQ(E(u)->targetname3, QSTR(53425, "")));
		}
		t0 = QI(QF(t0) && QF(t1));
		// sprintf("count3, named only by targetname3, kept as its targetname (%s)", u.classname));
		QBUILTIN(qb::sprintf, QSTR(76496, "count3, named only by targetname3, kept as its targetname (%..."), E(u)->classname.bits ());
		qc::VR_Test_Check(QF(t0), QI(F(OFS_RETURN)));
	}
	// vr_qt_map = find(world, classname, "info_multispawn");
	G->vr_qt_map = Ent (QBUILTINI(qb::find, G->world, fld::classname, QSTR(76497, "info_multispawn")));
	// if (vr_qt_map)
	if (G->vr_qt_map)
	{
		// VR_Test_Check(vr_qt_map.spawnfunction && vr_qt_map.spawnclassname != "" && vr_qt_map.spawnclassname != "monster",
		t0 = E(G->vr_qt_map)->spawnfunction.num ();
		if (t0)
		{
			t1 = QI(QCPP_SNE(E(G->vr_qt_map)->spawnclassname, QSTR(53425, "")));
		}
		t0 = QI(QF(t0) && QF(t1));
		if (t0)
		{
			t1 = QI(QCPP_SNE(E(G->vr_qt_map)->spawnclassname, QSTR(55539, "monster")));
		}
		t0 = QI(QF(t0) && QF(t1));
		// sprintf("the map's spawner named its thing from spawnfunction (%s)", vr_qt_map.spawnclassname));
		QBUILTIN(qb::sprintf, QSTR(76498, "the map's spawner named its thing from spawnfunction (%s)"), E(G->vr_qt_map)->spawnclassname.bits ());
		qc::VR_Test_Check(QF(t0), QI(F(OFS_RETURN)));
		// VR_QT_Use(vr_qt_map);
		qc::VR_QT_Use(G->vr_qt_map.ofs ());
	}
	// vr_qt_made = spawn();
	G->vr_qt_made = Ent (QBUILTINI(qb::spawn));
	// vr_qt_made.classname = "info_multispawn";
	Ent (G->vr_qt_made).set (&qfields::classname, game::Str (QSTR(76497, "info_multispawn")));
	// vr_qt_made.spawnfunction = monster_army;
	Ent (G->vr_qt_made).set (&qfields::spawnfunction, G->monster_army);
	// vr_qt_made.spawnclassname = "monster_army";
	Ent (G->vr_qt_made).set (&qfields::spawnclassname, game::Str (QSTR(53651, "monster_army")));
	// vr_qt_made.count = 2;
	Ent (G->vr_qt_made).set (&qfields::count, 2.0f);
	// vr_qt_made.target = "vr_qt_wave";
	Ent (G->vr_qt_made).set (&qfields::target, game::Str (QSTR(76482, "vr_qt_wave")));
	// makevectors(p.angles);
	QBUILTIN(qb::makevectors, E(p)->angles);
	// setorigin(vr_qt_made, p.origin + v_forward * 160 + '0 0 8');
	QBUILTIN(qb::setorigin, G->vr_qt_made, (E(p)->origin + (G->v_forward * 160.0f)) + glm::vec3(0.0f, 0.0f, 8.0f));
	// oself = self;
	oself = G->self.ofs ();
	// self = vr_qt_made;
	G->self = G->vr_qt_made;
	// info_multispawn();
	qc::info_multispawn();
	// self = oself;
	G->self = Ent (oself);
	// vr_qt_before = VR_QT_Grunts();
	G->vr_qt_before = qc::VR_QT_Grunts();
	// VR_QT_Use(vr_qt_made);
	qc::VR_QT_Use(G->vr_qt_made.ofs ());
	// w = spawn();
	w = QBUILTINI(qb::spawn);
	// w.think = VR_QT_SpawnersDone;
	Ent (w).set (&qfields::think, G->VR_QT_SpawnersDone);
	// w.nextthink = time + 0.3 * 2 + 0.5;
	Ent (w).set (&qfields::nextthink, (G->time + 0.600000024f) + 0.5f);
	// };
}

// vr_quoth_test.qc:139
void VR_QP_GoalUse ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_QP_GoalUse, 2);
	// void() VR_QP_GoalUse = { vr_qp_goalused = vr_qp_goalused + 1; };
	G->vr_qp_goalused = G->vr_qp_goalused + 1.0f;
}

// vr_quoth_test.qc:142
int VR_QP_Goal ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_QP_Goal, 2);
	// if (mapname == "ne_marb") return "keyblockmarb"; // its four waves' counters (wave1..wave4, keyblock)
	if (QCPP_SEQ(G->mapname, QSTR(76499, "ne_marb")))
	{
		return QSTR(76500, "keyblockmarb");
	}
	// if (mapname == "metmon") return "phase4_relay";  // its stages' counters, the final power count
	if (QCPP_SEQ(G->mapname, QSTR(76501, "metmon")))
	{
		return QSTR(76502, "phase4_relay");
	}
	// if (mapname == "lpqsp1") return "voreo";         // its point trigger's target; hordes on the way
	if (QCPP_SEQ(G->mapname, QSTR(76503, "lpqsp1")))
	{
		return QSTR(76504, "voreo");
	}
	// if (mapname == "kellbase1") return "exitlock";   // the 16 kills that open its exit (the plasma gun's spawner)
	if (QCPP_SEQ(G->mapname, QSTR(76474, "kellbase1")))
	{
		return QSTR(76472, "exitlock");
	}
	// if (mapname == "e1m1quoth") return "ramproom_door";
	if (QCPP_SEQ(G->mapname, QSTR(76505, "e1m1quoth")))
	{
		return QSTR(76506, "ramproom_door");
	}
	// return "";
	return QSTR(53425, "");
}

// vr_quoth_test.qc:152
void VR_QP_Round ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_QP_Round, 3);
	float awake = F(77495); // (read before written on a path: the VM's slot)
	int t1 = I(77498); // (read before written on a path: the VM's slot)
	int e, oself, oother, ternary, t0, t2;
	// if (vr_qp_player.classname != "player")
	if (QI(QCPP_SNE(E(G->vr_qp_player)->classname, QSTR(53483, "player"))))
	{
		// vr_qp_player = VR_Player();
		G->vr_qp_player = Ent (QBUILTINI(qb::find, G->world, fld::classname, QSTR(53483, "player")));
		// if (!vr_qp_player)
		if (!G->vr_qp_player)
		{
			// self.nextthink = time + 0.5;
			game::self ().set (&qfields::nextthink, G->time + 0.5f);
			// return;
			return;
		}
		// vr_qp_player.flags = vr_qp_player.flags | FL_GODMODE;
	}
	t2 = QCPP_ADDRESS(G->vr_qp_player, fld::flags, 838366);
	QCPP_STOREP(t2, QI((float)((int)E(G->vr_qp_player)->flags | (int)G->QVR_VRBITS0_OFFHAND_RELOADING_)));
	// vr_qp_round = vr_qp_round + 1;
	G->vr_qp_round = G->vr_qp_round + 1.0f;
	// for (e = nextent(world); e; e = nextent(e))
	e = QBUILTINI(qb::nextent, G->world);
	for (;;)
	{
		frame.loop (1);
		if (!e) break;
		// if (e.flags & FL_MONSTER && !e.vr_qp_mark)
		t0 = QI((float)((int)E(e)->flags & (int)G->FL_MONSTER_));
		t2 = QI(QF(t0) != 0.0f);
		if (t2)
		{
			t2 = QI(!E(e)->vr_qp_mark);
		}
		if (QF(t0) && QF(t2))
		{
			// e.vr_qp_mark = 1;
			Ent (e).set (&qfields::vr_qp_mark, 1.0f);
			// if (vr_qp_round > 1)
			if (G->vr_qp_round > 1.0f)
			{
				// vr_qp_made = vr_qp_made + 1;
				G->vr_qp_made = G->vr_qp_made + 1.0f;
			}
			// }
		}
		e = QBUILTINI(qb::nextent, e);
	}
	// oself = self;
	oself = G->self.ofs ();
	// oother = other;
	oother = G->other.ofs ();
	// for (e = nextent(world); e; e = nextent(e))
	e = QBUILTINI(qb::nextent, G->world);
	for (;;)
	{
		frame.loop (1);
		if (!e) break;
		// if (e.touch && e.vr_qp_mark != 2 && e.solid == SOLID_TRIGGER &&
		t0 = E(e)->touch.num ();
		if (t0)
		{
			t2 = QI(E(e)->vr_qp_mark != 2.0f);
		}
		t0 = QI(QF(t0) && QF(t2));
		if (t0)
		{
			t2 = QI(E(e)->solid == G->TRUE_);
		}
		t0 = QI(QF(t0) && QF(t2));
		if (t0)
		{
			// (e.classname == "trigger_once" || e.classname == "trigger_multiple" || e.classname == "trigger_once_point" ||
			t2 = QI(QCPP_SEQ(E(e)->classname, QSTR(55124, "trigger_once")));
			if (!t2)
			{
				t1 = QI(QCPP_SEQ(E(e)->classname, QSTR(55123, "trigger_multiple")));
			}
			t2 = QI(QF(t2) || QF(t1));
			if (!t2)
			{
				t1 = QI(QCPP_SEQ(E(e)->classname, QSTR(76507, "trigger_once_point")));
			}
			t2 = QI(QF(t2) || QF(t1));
			if (!t2)
			{
				// e.classname == "trigger_secret" || e.classname == "trigger_secret_point"))
				t1 = QI(QCPP_SEQ(E(e)->classname, QSTR(55125, "trigger_secret")));
			}
			t2 = QI(QF(t2) || QF(t1));
			if (!t2)
			{
				t1 = QI(QCPP_SEQ(E(e)->classname, QSTR(76508, "trigger_secret_point")));
			}
			t2 = QI(QF(t2) || QF(t1));
		}
		if (QF(t0) && QF(t2))
		{
			// if (e.classname == "trigger_once" || e.classname == "trigger_once_point" || e.classname == "trigger_secret_point")
			t0 = QI(QCPP_SEQ(E(e)->classname, QSTR(55124, "trigger_once")));
			if (!t0)
			{
				t2 = QI(QCPP_SEQ(E(e)->classname, QSTR(76507, "trigger_once_point")));
			}
			t0 = QI(QF(t0) || QF(t2));
			if (!t0)
			{
				t2 = QI(QCPP_SEQ(E(e)->classname, QSTR(76508, "trigger_secret_point")));
			}
			if (QF(t0) || QF(t2))
			{
				// e.vr_qp_mark = 2;
				Ent (e).set (&qfields::vr_qp_mark, 2.0f);
			}
			// self = e;
			G->self = Ent (e);
			// other = vr_qp_player;
			G->other = G->vr_qp_player;
			// activator = vr_qp_player;
			G->activator = G->vr_qp_player;
			// e.touch();
			QCALLD(E(e)->touch);
			// vr_qp_touched = vr_qp_touched + 1;
			G->vr_qp_touched = G->vr_qp_touched + 1.0f;
		}
		// }
		e = QBUILTINI(qb::nextent, e);
	}
	// for (e = find(world, classname, "func_button"); e; e = find(e, classname, "func_button"))
	e = QBUILTINI(qb::find, G->world, fld::classname, QSTR(54047, "func_button"));
	for (;;)
	{
		frame.loop (1);
		if (!e) break;
		// if (e.vr_qp_mark != 3 && e.state == STATE_BOTTOM && (e.touch || e.takedamage))
		t0 = QI(E(e)->vr_qp_mark != 3.0f);
		if (t0)
		{
			t2 = QI(E(e)->state == G->TRUE_);
		}
		t0 = QI(QF(t0) && QF(t2));
		if (t0)
		{
			t2 = QI(E(e)->touch.bits () || E(e)->takedamage);
		}
		if (QF(t0) && QF(t2))
		{
			// if (e.takedamage)
			if (E(e)->takedamage != 0.0f)
			{
				// self = oself;
				G->self = Ent (oself);
				// T_Damage(e, vr_qp_player, vr_qp_player, e.health + 1);
				qc::T_Damage(e, G->vr_qp_player.ofs (), G->vr_qp_player.ofs (), E(e)->health + 1.0f);
				// else
				// self = e;
			}
			else
			{
				G->self = Ent (e);
				// other = vr_qp_player;
				G->other = G->vr_qp_player;
				// activator = vr_qp_player;
				G->activator = G->vr_qp_player;
				// if (e.handtouch)
				if (E(e)->handtouch)
				{
					// e.handtouch();
					QCALLD(E(e)->handtouch);
					// else
					// e.touch();
				}
				else
				{
					QCALLD(E(e)->touch);
					// if (e.state == STATE_UP)
				}
			}
			if (E(e)->state == G->VR_ATT_DAGGER_)
			{
				// e.vr_qp_mark = 3;
				Ent (e).set (&qfields::vr_qp_mark, 3.0f);
				// vr_qp_pressed = vr_qp_pressed + 1;
				G->vr_qp_pressed = G->vr_qp_pressed + 1.0f;
			}
			// }
		}
		e = QBUILTINI(qb::find, e, fld::classname, QSTR(54047, "func_button"));
	}
	// self = oself;
	G->self = Ent (oself);
	// other = oother;
	G->other = Ent (oother);
	// for (e = nextent(world); e; e = nextent(e))
	e = QBUILTINI(qb::nextent, G->world);
	for (;;)
	{
		frame.loop (1);
		if (!e) break;
		// if (e.flags & FL_MONSTER && e.health > 0 && e.takedamage && e.solid != SOLID_NOT && e.modelindex)
		t0 = QI((float)((int)E(e)->flags & (int)G->FL_MONSTER_));
		t2 = QI(QF(t0) != 0.0f);
		if (t2)
		{
			t2 = QI(E(e)->health > 0.0f);
		}
		t0 = QI(QF(t0) && QF(t2));
		t2 = QI(E(e)->takedamage);
		t0 = QI(QF(t0) && QF(t2));
		if (t0)
		{
			t2 = QI(E(e)->solid != G->cVR_OffHand);
		}
		t0 = QI(QF(t0) && QF(t2));
		if (QF(t0) && E(e)->modelindex)
		{
			// awake = awake + 1;
			awake = awake + 1.0f;
			// T_Damage(e, vr_qp_player, vr_qp_player, e.health + 100);
			qc::T_Damage(e, G->vr_qp_player.ofs (), G->vr_qp_player.ofs (), E(e)->health + 100.0f);
			// vr_qp_killed = vr_qp_killed + 1;
			G->vr_qp_killed = G->vr_qp_killed + 1.0f;
		}
		// }
		e = QBUILTINI(qb::nextent, e);
	}
	// if (vr_qp_goalused)
	if (G->vr_qp_goalused != 0.0f)
	{
		// vr_qp_after = vr_qp_after + 1;
		G->vr_qp_after = G->vr_qp_after + 1.0f;
	}
	// if (vr_qp_after >= 2 || vr_qp_round >= 90 || (VR_QP_Goal() == "" && vr_qp_round >= 30))
	t2 = QI(G->vr_qp_round >= 90.0f);
	t0 = QI((G->vr_qp_after >= 2.0f) || QF(t2));
	if (!t0)
	{
		t2 = QI(QCPP_SEQ(qc::VR_QP_Goal(), QSTR(53425, "")));
		t2 = QI(QF(t2) && (G->vr_qp_round >= 30.0f));
	}
	if (QF(t0) || QF(t2))
	{
		// VR_Test_Check(vr_qp_killed > 0,
		t0 = QI(G->vr_qp_killed > 0.0f);
		// mapname, vr_qp_killed, vr_qp_round, vr_qp_made, vr_qp_touched, vr_qp_pressed));
		QBUILTIN(qb::sprintf, QSTR(76509, "%s: %g monsters killed in %g rounds, %g made by spawners, %g..."), G->mapname, G->vr_qp_killed, G->vr_qp_round, G->vr_qp_made, G->vr_qp_touched, G->vr_qp_pressed);
		qc::VR_Test_Check(QF(t0), QI(F(OFS_RETURN)));
		// if (VR_QP_Goal() != "")
		t0 = QI(QCPP_SNE(qc::VR_QP_Goal(), QSTR(53425, "")));
		if (t0)
		{
			// VR_Test_Check(vr_qp_goalused > 0, sprintf("%s: its last stage (%s) %s", mapname, VR_QP_Goal(),
			t0 = QI(G->vr_qp_goalused > 0.0f);
			I(OFS_RETURN) = qc::VR_QP_Goal();
			// vr_qp_goalused ? sprintf("reached in round %g", vr_qp_round - vr_qp_after) : "timed out"));
			t1 = QI(F(OFS_RETURN));
			if (G->vr_qp_goalused != 0.0f)
			{
				t2 = QI(QBUILTINF(qb::sprintf, QSTR(76511, "reached in round %g"), G->vr_qp_round - G->vr_qp_after));
				ternary = t2;
			}
			else
			{
				ternary = QSTR(60373, "timed out");
			}
			QBUILTIN(qb::sprintf, QSTR(76510, "%s: its last stage (%s) %s"), G->mapname, t1, ternary);
			qc::VR_Test_Check(QF(t0), QI(F(OFS_RETURN)));
		}
		// if (VR_QP_Goal() != "" && !vr_qp_goalused) // (where the flow stopped: each counter's uses still to come, and
		t0 = QI(QCPP_SNE(qc::VR_QP_Goal(), QSTR(53425, "")));
		t2 = QI(!G->vr_qp_goalused);
		if (QF(t0) && QF(t2))
		{
			// for (e = find(world, classname, "trigger_counter"); e; e = find(e, classname, "trigger_counter"))
			e = QBUILTINI(qb::find, G->world, fld::classname, QSTR(57223, "trigger_counter"));
			for (;;)
			{
				frame.loop (1);
				if (!e) break;
				// e.height, e.ad_estate));
				QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(76512, "quothplay: counter %s (%s) %g of %g left, state %g\n"), E(e)->targetname.bits (), E(e)->target.bits (), E(e)->count, E(e)->height, E(e)->ad_estate));
				e = QBUILTINI(qb::find, e, fld::classname, QSTR(57223, "trigger_counter"));
			}
			// for (e = find(world, target, VR_QP_Goal()); e; e = find(e, target, VR_QP_Goal()))
			I(OFS_RETURN) = qc::VR_QP_Goal();
			e = QBUILTINI(qb::find, G->world, fld::target, F(OFS_RETURN));
			for (;;)
			{
				frame.loop (1);
				if (!e) break;
				// e.targetname, e.solid, e.touch != SUB_Null && e.touch != __NULL__, e.use != __NULL__, e.ad_estate,
				t0 = QI(E(e)->touch != G->SUB_Null);
				if (t0)
				{
					t2 = QI(E(e)->touch.num () != I(616));
				}
				t0 = QI(QF(t0) && QF(t2));
				t2 = QI(E(e)->use.num () != I(616));
				// e.size));
				QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(76513, "quothplay: source %s %s: solid %g, touch %g, use %g, state %..."), E(e)->classname.bits (), E(e)->targetname.bits (), E(e)->solid, t0, t2, E(e)->ad_estate, E(e)->size));
				I(OFS_RETURN) = qc::VR_QP_Goal();
				e = QBUILTINI(qb::find, e, fld::target, F(OFS_RETURN));
			}
		}
		// VR_Test_Check(vr_qp_player.health > 0, "the player alive (god)");
		qc::VR_Test_Check(float(E(G->vr_qp_player)->health > 0.0f), QSTR(76514, "the player alive (god)"));
		// VR_Test_Verdict();
		qc::VR_Test_Verdict();
		// localcmd("qp_next\n"); // (quoth_play.sh's next step, its alias; elsewhere an unknown command)
		QBUILTIN(qb::localcmd, QSTR(76515, "qp_next\n"));
		// remove(self);
		QBUILTIN(qb::remove, G->self);
		// return;
		return;
	}
	// self.nextthink = time + 1;
	game::self ().set (&qfields::nextthink, G->time + 1.0f);
	// };
}

// vr_quoth_test.qc:258
void VR_Quoth_Play (int p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Quoth_Play, 3);
	float t0;
	int s, w;
	// VR_Test_BeginFlags("quothplay", VR_TEST_LOUD);
	qc::VR_Test_BeginFlags(QSTR(76516, "quothplay"), G->TRUE_);
	// vr_qp_player = p;
	G->vr_qp_player = Ent (p);
	// vr_qp_round = vr_qp_killed = vr_qp_touched = vr_qp_pressed = vr_qp_goalused = vr_qp_after = vr_qp_made = 0;
	G->vr_qp_made = 0.0f;
	G->vr_qp_after = 0.0f;
	G->vr_qp_goalused = 0.0f;
	G->vr_qp_pressed = 0.0f;
	G->vr_qp_touched = 0.0f;
	G->vr_qp_killed = 0.0f;
	G->vr_qp_round = 0.0f;
	// if (VR_QP_Goal() != "")
	t0 = QCPP_SNE(qc::VR_QP_Goal(), QSTR(53425, ""));
	if (QI(t0))
	{
		// s = spawn();
		s = QBUILTINI(qb::spawn);
		// s.classname = "vr_qp_goal";
		Ent (s).set (&qfields::classname, game::Str (QSTR(76517, "vr_qp_goal")));
		// s.targetname = VR_QP_Goal();
		I(OFS_RETURN) = qc::VR_QP_Goal();
		Ent (s).set (&qfields::targetname, game::Str (I(OFS_RETURN)));
		// s.use = VR_QP_GoalUse;
		Ent (s).set (&qfields::use, G->VR_QP_GoalUse);
	}
	// w = spawn();
	w = QBUILTINI(qb::spawn);
	// w.classname = "vr_qp_driver";
	Ent (w).set (&qfields::classname, game::Str (QSTR(76518, "vr_qp_driver")));
	// w.think = VR_QP_Round;
	Ent (w).set (&qfields::think, G->VR_QP_Round);
	// w.nextthink = time + 0.5;
	Ent (w).set (&qfields::nextthink, G->time + 0.5f);
	// };
}

// vr_quoth_test.qc:289
glm::vec3 VR_QF_Floor (glm::vec3 at)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_QF_Floor, 6);
	// traceline(at, at - '0 0 256', TRUE, world);
	QBUILTIN(qb::traceline, at, at - glm::vec3(0.0f, 0.0f, 256.0f), G->TRUE_, G->world);
	// return trace_endpos + '0 0 24.03';
	return G->trace_endpos + glm::vec3(0.0f, 0.0f, 24.0300007f);
}

// vr_quoth_test.qc:295
void VR_QF_Think ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_QF_Think, 2);
	float hits, t0;
	int t1 = I(88024); // (read before written on a path: the VM's slot)
	int os, fx;
	// if (time < vr_qf_end)
	if (G->time < G->vr_qf_end)
	{
		// if (vr_qf_foe.health > 0 && vr_qf_foe.enemy != vr_qf_player)
		t0 = E(G->vr_qf_foe)->health > 0.0f;
		if (QI(t0))
		{
			t1 = QI(E(G->vr_qf_foe)->enemy != G->vr_qf_player);
		}
		if (t0 && QF(t1))
		{
			// local entity os = self;
			os = G->self.ofs ();
			// self = vr_qf_foe;
			G->self = G->vr_qf_foe;
			// self.enemy = vr_qf_player;
			game::self ().set (&qfields::enemy, G->vr_qf_player);
			// FoundTarget();
			qc::FoundTarget();
			// self = os;
			G->self = Ent (os);
		}
		// self.nextthink = time + 0.1;
		game::self ().set (&qfields::nextthink, G->time + 0.100000001f);
		// return;
		return;
	}
	// local float hits = vr_twall_monhits - vr_qf_hits0;
	hits = G->vr_twall_monhits - G->vr_qf_hits0;
	// VR_Test_Check(hits <= 2, sprintf("the enforcer behind it touched it %g times in 20 s (at most 2), health %g, at %v",
	t0 = hits <= 2.0f;
	// hits, vr_qf_foe.health, vr_qf_foe.origin));
	QBUILTIN(qb::sprintf, QSTR(76522, "the enforcer behind it touched it %g times in 20 s (at most ..."), hits, E(G->vr_qf_foe)->health, E(G->vr_qf_foe)->origin);
	qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
	// VR_Test_Check(vr_qf_player.health > 0, "the player alive (god)");
	t0 = E(G->vr_qf_player)->health;
	qc::VR_Test_Check(float(t0 > 0.0f), QSTR(76514, "the player alive (god)"));
	// local entity fx = find(world, classname, "vr_twall_fx");
	fx = QBUILTINI(qb::find, G->world, fld::classname, QSTR(68375, "vr_twall_fx"));
	// VR_Test_Check(fx && fx.owner == vr_qf_wall && fx.color == 47 && fx.count == 50,
	if (fx)
	{
		t0 = E(fx)->owner == G->vr_qf_wall;
	}
	t0 = QF(fx) && t0;
	if (QI(t0))
	{
		t1 = QI(E(fx)->color == 47.0f);
	}
	t0 = t0 && QF(t1);
	if (QI(t0))
	{
		t1 = QI(E(fx)->count == 50.0f);
	}
	t0 = t0 && QF(t1);
	// sprintf("its particle field made (Quoth's spawnflag 2: colour %g, %g sparks a tenth)", fx.color, fx.count));
	QBUILTIN(qb::sprintf, QSTR(76523, "its particle field made (Quoth's spawnflag 2: colour %g, %g ..."), E(fx)->color, E(fx)->count);
	qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
	// VR_Test_Check(vr_twall_sparks - vr_qf_sparks0 > 1000, sprintf("its sparks drawn with you near: %g in 20 s",
	t0 = (G->vr_twall_sparks - G->vr_qf_sparks0) > 1000.0f;
	// vr_twall_sparks - vr_qf_sparks0));
	QBUILTIN(qb::sprintf, QSTR(76524, "its sparks drawn with you near: %g in 20 s"), G->vr_twall_sparks - G->vr_qf_sparks0);
	qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
	// VR_Test_Verdict();
	qc::VR_Test_Verdict();
	// remove(self);
	QBUILTIN(qb::remove, G->self);
	// };
}

// vr_quoth_test.qc:323
void VR_Quoth_FieldTest (int p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Quoth_FieldTest, 3);
	float t4 = F(88024); // (read before written on a path: the VM's slot)
	float t3;
	int e, w;
	glm::vec3 c, sz, n;
	// VR_Test_BeginFlags("quothfield", VR_TEST_LOUD);
	qc::VR_Test_BeginFlags(QSTR(76525, "quothfield"), G->TRUE_);
	// vr_qf_player = p;
	G->vr_qf_player = Ent (p);
	// vr_qf_wall = world;
	G->vr_qf_wall = G->world;
	// for (e = nextent(world); e; e = nextent(e))
	e = QBUILTINI(qb::nextent, G->world);
	for (;;)
	{
		frame.loop (1);
		if (!e) break;
		// if (e.ad_classtype == ad_CT_FUNCTOGWALL && e.dmg > 0 && e.ad_estate == ad_ESTATE_ON)
		t3 = E(e)->ad_classtype == G->ad_CT_FUNCTOGWALL;
		if (QI(t3))
		{
			t4 = E(e)->dmg > 0.0f;
		}
		t3 = t3 && t4;
		if (QI(t3))
		{
			t4 = E(e)->ad_estate == G->TRUE_;
		}
		if (t3 && t4)
		{
			// vr_qf_wall = e;
			G->vr_qf_wall = Ent (e);
		}
		e = QBUILTINI(qb::nextent, e);
	}
	// if (!vr_qf_wall)
	if (!G->vr_qf_wall)
	{
		// VR_Test_Check(FALSE, "a hurting togglewall on this map (kellbase1)");
		qc::VR_Test_Check(G->cVR_OffHand, QSTR(76526, "a hurting togglewall on this map (kellbase1)"));
		// VR_Test_Verdict();
		qc::VR_Test_Verdict();
		// return;
		return;
	}
	// c = (vr_qf_wall.absmin + vr_qf_wall.absmax) * 0.5;
	c = (E(G->vr_qf_wall)->absmin + E(G->vr_qf_wall)->absmax) * 0.5f;
	// sz = vr_qf_wall.absmax - vr_qf_wall.absmin;
	sz = E(G->vr_qf_wall)->absmax - E(G->vr_qf_wall)->absmin;
	// n = '0 0 1';
	n = glm::vec3(0.0f, 0.0f, 1.0f);
	// if (sz_x <= sz_y && sz_x <= sz_z)
	if ((sz.x <= sz.y) && (sz.x <= sz.z))
	{
		// n = '1 0 0';
		n = glm::vec3(1.0f, 0.0f, 0.0f);
		// else if (sz_y <= sz_z)
	}
	else if (sz.y <= sz.z)
	{
		// n = '0 1 0';
		n = glm::vec3(0.0f, 1.0f, 0.0f);
	}
	// setorigin(p, VR_QF_Floor(c + n * 96));
	QSETV(OFS_RETURN, qc::VR_QF_Floor(c + (n * 96.0f)));
	QBUILTIN(qb::setorigin, p, QV(OFS_RETURN));
	// p.angles = p.v_angle = vectoangles(-n);
	QBUILTIN(qb::vectoangles, glm::vec3(0.0f, 0.0f, 0.0f) - n);
	Ent (p).set (&qfields::v_angle, QV(OFS_RETURN));
	Ent (p).set (&qfields::angles, QV(OFS_RETURN));
	// p.fixangle = TRUE;
	Ent (p).set (&qfields::fixangle, G->TRUE_);
	// e = spawn();
	e = QBUILTINI(qb::spawn);
	// setorigin(e, VR_QF_Floor(c - n * 96));
	QSETV(OFS_RETURN, qc::VR_QF_Floor(c - (n * 96.0f)));
	QBUILTIN(qb::setorigin, e, QV(OFS_RETURN));
	// e.angles_y = vectoyaw(n);
	QBUILTIN(qb::vectoyaw, n);
	QSETF(e, fld::angles_y, 838841, F(OFS_RETURN));
	// e.weapon = WID_ENFRIFLE;
	Ent (e).set (&qfields::weapon, 16.0f);
	// w = self;
	w = G->self.ofs ();
	// self = e;
	G->self = Ent (e);
	// VR_AM_Spawn(VR_AM_ENFORCER);
	qc::VR_AM_Spawn(G->TRUE_);
	// self = w;
	G->self = Ent (w);
	// e.health = 1000;
	Ent (e).set (&qfields::health, 1000.0f);
	// vr_qf_foe = e;
	G->vr_qf_foe = Ent (e);
	// vr_qf_hits0 = vr_twall_monhits;
	G->vr_qf_hits0 = G->vr_twall_monhits;
	// vr_qf_sparks0 = vr_twall_sparks;
	G->vr_qf_sparks0 = G->vr_twall_sparks;
	// vr_qf_end = time + 20;
	G->vr_qf_end = G->time + 20.0f;
	// bprint(sprintf("quothfield: wall at %v size %v, you at %v, the enforcer at %v\n", c, sz, p.origin, e.origin));
	QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(76527, "quothfield: wall at %v size %v, you at %v, the enforcer at %..."), c, sz, E(p)->origin, E(e)->origin));
	// w = spawn();
	w = QBUILTINI(qb::spawn);
	// w.classname = "vr_qf_driver";
	Ent (w).set (&qfields::classname, game::Str (QSTR(76528, "vr_qf_driver")));
	// w.think = VR_QF_Think;
	Ent (w).set (&qfields::think, G->VR_QF_Think);
	// w.nextthink = time + 1;
	Ent (w).set (&qfields::nextthink, G->time + 1.0f);
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_QT_CountUse ()
{
	float *const qg = qcvm->globals;
	qc::VR_QT_CountUse ();
	QCPP_DONEG();
}
void VR_QT_CountMore ()
{
	float *const qg = qcvm->globals;
	qc::VR_QT_CountMore ();
	QCPP_DONEG();
}
void VR_QT_Grunts ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_QT_Grunts ();
}
void VR_QT_SpawnersDone ()
{
	float *const qg = qcvm->globals;
	qc::VR_QT_SpawnersDone ();
	QCPP_DONEG();
}
void VR_QT_Use ()
{
	float *const qg = qcvm->globals;
	qc::VR_QT_Use (I(OFS_PARM0));
	QCPP_DONEG();
}
void VR_Quoth_Test ()
{
	float *const qg = qcvm->globals;
	qc::VR_Quoth_Test (I(OFS_PARM0));
	QCPP_DONEG();
}
void VR_QP_GoalUse ()
{
	float *const qg = qcvm->globals;
	qc::VR_QP_GoalUse ();
	QCPP_DONEG();
}
void VR_QP_Goal ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::VR_QP_Goal ();
}
void VR_QP_Round ()
{
	float *const qg = qcvm->globals;
	qc::VR_QP_Round ();
	QCPP_DONEG();
}
void VR_Quoth_Play ()
{
	float *const qg = qcvm->globals;
	qc::VR_Quoth_Play (I(OFS_PARM0));
	QCPP_DONEG();
}
void VR_QF_Floor ()
{
	float *const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_QF_Floor (QV(OFS_PARM0));
	QSETV(OFS_RETURN, r);
}
void VR_QF_Think ()
{
	float *const qg = qcvm->globals;
	qc::VR_QF_Think ();
	QCPP_DONEG();
}
void VR_Quoth_FieldTest ()
{
	float *const qg = qcvm->globals;
	qc::VR_Quoth_FieldTest (I(OFS_PARM0));
	QCPP_DONEG();
}
} // namespace qct

#endif // QVR_TESTS
