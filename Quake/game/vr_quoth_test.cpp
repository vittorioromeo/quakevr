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
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm a_hurting_togglewall_on_this_map {76526}; // "a hurting togglewall on this map (kellbase1)"
constexpr game::StrImm count3 {76495}; // "count3"
constexpr game::StrImm count3_named_only_by_targetname3_kept {76496}; // "count3, named only by targetname3, kept as its targetname..."
constexpr game::StrImm e1m1quoth {76505}; // "e1m1quoth"
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm exitlock {76472}; // "exitlock"
constexpr game::StrImm func_button {54047}; // "func_button"
constexpr game::StrImm info_multispawn {76497}; // "info_multispawn"
constexpr game::StrImm its_particle_field_made_quoth_s {76523}; // "its particle field made (Quoth's spawnflag 2: colour %g, ..."
constexpr game::StrImm its_sparks_drawn_with_you_near {76524}; // "its sparks drawn with you near: %g in 20 s"
constexpr game::StrImm its_target3_and_target4_both_used {76492}; // "its target3 and target4 both used (%g)"
constexpr game::StrImm kellbase1 {76474}; // "kellbase1"
constexpr game::StrImm keyblockmarb {76500}; // "keyblockmarb"
constexpr game::StrImm lpqsp1 {76503}; // "lpqsp1"
constexpr game::StrImm metmon {76501}; // "metmon"
constexpr game::StrImm monster {55539}; // "monster"
constexpr game::StrImm monster_army {53651}; // "monster_army"
constexpr game::StrImm ne_marb {76499}; // "ne_marb"
constexpr game::StrImm phase4_relay {76502}; // "phase4_relay"
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm qp_next_nl {76515}; // "qp_next\n"
constexpr game::StrImm quothfield {76525}; // "quothfield"
constexpr game::StrImm quothfield_wall_at_v_size_v {76527}; // "quothfield: wall at %v size %v, you at %v, the enforcer a..."
constexpr game::StrImm quothkeys {76485}; // "quothkeys"
constexpr game::StrImm quothplay {76516}; // "quothplay"
constexpr game::StrImm quothplay_counter_s_s_g_of {76512}; // "quothplay: counter %s (%s) %g of %g left, state %g\n"
constexpr game::StrImm quothplay_source_s_s_solid_g {76513}; // "quothplay: source %s %s: solid %g, touch %g, use %g, stat..."
constexpr game::StrImm ramproom_door {76506}; // "ramproom_door"
constexpr game::StrImm reached_in_round_g {76511}; // "reached in round %g"
constexpr game::StrImm s_g_monsters_killed_in_g {76509}; // "%s: %g monsters killed in %g rounds, %g made by spawners,..."
constexpr game::StrImm s_its_last_stage_s_s {76510}; // "%s: its last stage (%s) %s"
constexpr game::StrImm the_enforcer_behind_it_touched_it {76522}; // "the enforcer behind it touched it %g times in 20 s (at mo..."
constexpr game::StrImm the_made_spawner_made_2_grunts {76484}; // "the made spawner made 2 grunts carrying its target (%g)"
constexpr game::StrImm the_map_s_spawner_made_its {76483}; // "the map's spawner made its %g %s"
constexpr game::StrImm the_map_s_spawner_named_its {76498}; // "the map's spawner named its thing from spawnfunction (%s)"
constexpr game::StrImm the_player_alive_god {76514}; // "the player alive (god)"
constexpr game::StrImm timed_out {60373}; // "timed out"
constexpr game::StrImm trigger_counter {57223}; // "trigger_counter"
constexpr game::StrImm trigger_multiple {55123}; // "trigger_multiple"
constexpr game::StrImm trigger_once {55124}; // "trigger_once"
constexpr game::StrImm trigger_once_point {76507}; // "trigger_once_point"
constexpr game::StrImm trigger_secret {55125}; // "trigger_secret"
constexpr game::StrImm trigger_secret_point {76508}; // "trigger_secret_point"
constexpr game::StrImm used_by_its_targetname2_once_g {76493}; // "used by its targetname2 once (%g)"
constexpr game::StrImm used_by_its_targetname3_once_g {76494}; // "used by its targetname3 once (%g in all)"
constexpr game::StrImm voreo {76504}; // "voreo"
constexpr game::StrImm vr_qf_driver {76528}; // "vr_qf_driver"
constexpr game::StrImm vr_qp_driver {76518}; // "vr_qp_driver"
constexpr game::StrImm vr_qp_goal {76517}; // "vr_qp_goal"
constexpr game::StrImm vr_qt_more {76490}; // "vr_qt_more"
constexpr game::StrImm vr_qt_oldalias {76489}; // "vr_qt_oldalias"
constexpr game::StrImm vr_qt_second {76487}; // "vr_qt_second"
constexpr game::StrImm vr_qt_source {76491}; // "vr_qt_source"
constexpr game::StrImm vr_qt_target {76486}; // "vr_qt_target"
constexpr game::StrImm vr_qt_third {76488}; // "vr_qt_third"
constexpr game::StrImm vr_qt_wave {76482}; // "vr_qt_wave"
constexpr game::StrImm vr_quoth_alias {76465}; // "vr_quoth_alias"
constexpr game::StrImm vr_twall_fx {68375}; // "vr_twall_fx"
} // namespace qstr
using game::Ent;
using game::FnFrame;
using game::SelfScope;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// vr_quoth_test.qc:12
void VR_QT_CountUse ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_QT_CountUse);
	// void() VR_QT_CountUse = { vr_qt_uses = vr_qt_uses + 1; };
	G->vr_qt_uses = G->vr_qt_uses + 1.0f;
}

// vr_quoth_test.qc:14
void VR_QT_CountMore ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_QT_CountMore);
	// void() VR_QT_CountMore = { vr_qt_more = vr_qt_more + 1; };
	G->vr_qt_more = G->vr_qt_more + 1.0f;
}

// vr_quoth_test.qc:17
float VR_QT_Grunts ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_QT_Grunts);
	float n = F (77491); // (read before written on a path: the VM's slot)
	float t0, t1;
	int e;
	// for (e = find(world, classname, "monster_army"); e; e = find(e, classname, "monster_army"))
	e = bi::find (G->world, fld::classname, qstr::monster_army).ofs ();
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		// if (e.flags & FL_MONSTER && e.health > 0 && e.target == "vr_qt_wave")
		t0 = (float)((int)E (e)->flags & (int)qk::FL_MONSTER);
		t1 = t0 != 0.0f;
		if (QI (t1))
		{
			t1 = E (e)->health > 0.0f;
		}
		t0 = t0 && t1;
		if (QI (t0))
		{
			t1 = QCPP_SEQ (E (e)->target, qstr::vr_qt_wave);
		}
		if (t0 && t1)
		{
			// n = n + 1;
			n = n + 1.0f;
		}
		e = bi::find (Ent (e), fld::classname, qstr::monster_army).ofs ();
	}
	// return n;
	return n;
}

// vr_quoth_test.qc:27
void VR_QT_SpawnersDone (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_QT_SpawnersDone);
	float t0;
	int t1;
	// if (vr_qt_map)
	if (G->vr_qt_map)
	{
		// VR_Test_Check(vr_qt_map.cnt == 0 && vr_qt_map.enemy && vr_qt_map.enemy.modelindex,
		t1 = E (G->vr_qt_map)->enemy.ofs ();
		t0 = (E (G->vr_qt_map)->cnt == 0.0f) && QF (t1);
		if (QI (t0))
		{
			t1 = QI (E (E (G->vr_qt_map)->enemy)->modelindex);
		}
		t0 = t0 && QF (t1);
		// sprintf("the map's spawner made its %g %s", vr_qt_map.count, vr_qt_map.spawnclassname));
		bi::sprintf (qstr::the_map_s_spawner_made_its, E (G->vr_qt_map)->count, E (G->vr_qt_map)->spawnclassname.bits ());
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
	}
	// VR_Test_Check(VR_QT_Grunts() - vr_qt_before == 2,
	F (OFS_RETURN) = qc::VR_QT_Grunts ();
	t0 = (F (OFS_RETURN) - G->vr_qt_before) == 2.0f;
	// sprintf("the made spawner made 2 grunts carrying its target (%g)", VR_QT_Grunts() - vr_qt_before));
	F (OFS_RETURN) = qc::VR_QT_Grunts ();
	bi::sprintf (qstr::the_made_spawner_made_2_grunts, F (OFS_RETURN) - G->vr_qt_before);
	qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
	// VR_Test_Verdict();
	qc::VR_Test_Verdict ();
	// remove(self);
	bi::remove (self);
	// };
}

// vr_quoth_test.qc:38
void VR_QT_Use (Ent s)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_QT_Use);
	// oself = self;
	// self = s;
	const SelfScope selfScope (s);
	// s.use();
	QCALLD (E (s)->use);
	// self = oself;
	// };
}

// vr_quoth_test.qc:47
void VR_Quoth_Test (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Quoth_Test);
	int t, u, oself, w, s, t0, t1;
	// VR_Test_BeginFlags("quothkeys", VR_TEST_LOUD); // (not ECHO: its localcmd would queue after a script's quit)
	qc::VR_Test_BeginFlags (qstr::quothkeys, qk::VR_TEST_LOUD);
	// t = spawn();
	t = bi::spawn ().ofs ();
	// t.classname = "vr_qt_target";
	Ent (t).set (&qfields::classname, qstr::vr_qt_target);
	// t.use = VR_QT_CountUse;
	Ent (t).set (&qfields::use, G->VR_QT_CountUse);
	// t.targetname2 = "vr_qt_second";
	Ent (t).set (&qfields::targetname2, qstr::vr_qt_second);
	// t.targetname3 = "vr_qt_third";
	Ent (t).set (&qfields::targetname3, qstr::vr_qt_third);
	// vr_qt_uses = 0;
	G->vr_qt_uses = 0.0f;
	// vr_quoth_aliased = 0; // (this map's aliases once more: the old ones renamed first, so each entity keeps one)
	G->vr_quoth_aliased = 0.0f;
	// for (u = find(world, classname, "vr_quoth_alias"); u; u = find(u, classname, "vr_quoth_alias"))
	u = bi::find (G->world, fld::classname, qstr::vr_quoth_alias).ofs ();
	for (;;)
	{
		frame.loop ();
		if (!u)
			break;
		// u.classname = "vr_qt_oldalias";
		Ent (u).set (&qfields::classname, qstr::vr_qt_oldalias);
		u = bi::find (Ent (u), fld::classname, qstr::vr_quoth_alias).ofs ();
	}
	// for (u = find(world, classname, "vr_qt_oldalias"); u; u = find(u, classname, "vr_qt_oldalias"))
	u = bi::find (G->world, fld::classname, qstr::vr_qt_oldalias).ofs ();
	for (;;)
	{
		frame.loop ();
		if (!u)
			break;
		// u.owner.targetname2 = "";
		E (u)->owner.set (&qfields::targetname2, qstr::empty);
		// u.owner.targetname3 = "";
		E (u)->owner.set (&qfields::targetname3, qstr::empty);
		// }
		u = bi::find (Ent (u), fld::classname, qstr::vr_qt_oldalias).ofs ();
	}
	// w = spawn(); // (fired by its target3 and target4 through its relays)
	w = bi::spawn ().ofs ();
	// w.classname = "vr_qt_more";
	Ent (w).set (&qfields::classname, qstr::vr_qt_more);
	// w.targetname = "vr_qt_more";
	Ent (w).set (&qfields::targetname, qstr::vr_qt_more);
	// w.use = VR_QT_CountMore;
	Ent (w).set (&qfields::use, G->VR_QT_CountMore);
	// s = spawn();
	s = bi::spawn ().ofs ();
	// s.classname = "vr_qt_source";
	Ent (s).set (&qfields::classname, qstr::vr_qt_source);
	// s.ad_target3 = s.ad_target4 = "vr_qt_more";
	Ent (s).set (&qfields::ad_target4, qstr::vr_qt_more);
	Ent (s).set (&qfields::ad_target3, qstr::vr_qt_more);
	// vr_qt_more = 0;
	G->vr_qt_more = 0.0f;
	// VR_Quoth_Frame();
	qc::VR_Quoth_Frame ();
	// oself = self;
	oself = G->self.ofs ();
	// self = s;
	G->self = Ent (s);
	// activator = ad_activator = p;
	G->ad_activator = p;
	G->activator = p;
	// ad_SUB_UseTargets();
	qc::ad_SUB_UseTargets ();
	// self = oself;
	G->self = Ent (oself);
	// VR_Test_Check(vr_qt_more == 2, sprintf("its target3 and target4 both used (%g)", vr_qt_more));
	t0 = QI (G->vr_qt_more == 2.0f);
	bi::sprintf (qstr::its_target3_and_target4_both_used, G->vr_qt_more);
	qc::VR_Test_Check (QF (t0), Str (QI (F (OFS_RETURN))));
	// u = spawn();
	u = bi::spawn ().ofs ();
	// u.target = "vr_qt_second";
	Ent (u).set (&qfields::target, qstr::vr_qt_second);
	// oself = self;
	oself = G->self.ofs ();
	// self = u;
	G->self = Ent (u);
	// activator = p;
	G->activator = p;
	// SUB_UseTargets();
	qc::SUB_UseTargets ();
	// VR_Test_Check(vr_qt_uses == 1, sprintf("used by its targetname2 once (%g)", vr_qt_uses));
	t0 = QI (G->vr_qt_uses == 1.0f);
	bi::sprintf (qstr::used_by_its_targetname2_once_g, G->vr_qt_uses);
	qc::VR_Test_Check (QF (t0), Str (QI (F (OFS_RETURN))));
	// u.target = "vr_qt_third";
	Ent (u).set (&qfields::target, qstr::vr_qt_third);
	// SUB_UseTargets();
	qc::SUB_UseTargets ();
	// self = oself;
	G->self = Ent (oself);
	// VR_Test_Check(vr_qt_uses == 2, sprintf("used by its targetname3 once (%g in all)", vr_qt_uses - 1));
	t0 = QI (G->vr_qt_uses == 2.0f);
	t1 = QI (G->vr_qt_uses - 1.0f);
	bi::sprintf (qstr::used_by_its_targetname3_once_g, t1);
	qc::VR_Test_Check (QF (t0), Str (QI (F (OFS_RETURN))));
	// if (mapname == "kellbase1") // (its count3 is known only by its targetname3: the engine made that its name)
	if (QCPP_SEQ (G->mapname, qstr::kellbase1))
	{
		// u = find(world, targetname, "count3");
		u = bi::find (G->world, fld::targetname, qstr::count3).ofs ();
		// VR_Test_Check(u.classname == "trigger_counter" && u.targetname3 == "",
		t0 = QI (QCPP_SEQ (E (u)->classname, qstr::trigger_counter));
		if (t0)
		{
			t1 = QI (QCPP_SEQ (E (u)->targetname3, qstr::empty));
		}
		t0 = QI (QF (t0) && QF (t1));
		// sprintf("count3, named only by targetname3, kept as its targetname (%s)", u.classname));
		bi::sprintf (qstr::count3_named_only_by_targetname3_kept, E (u)->classname.bits ());
		qc::VR_Test_Check (QF (t0), Str (QI (F (OFS_RETURN))));
	}
	// vr_qt_map = find(world, classname, "info_multispawn");
	G->vr_qt_map = Ent (bi::find (G->world, fld::classname, qstr::info_multispawn).ofs ());
	// if (vr_qt_map)
	if (G->vr_qt_map)
	{
		// VR_Test_Check(vr_qt_map.spawnfunction && vr_qt_map.spawnclassname != "" && vr_qt_map.spawnclassname != "monster",
		t0 = E (G->vr_qt_map)->spawnfunction.num ();
		if (t0)
		{
			t1 = QI (QCPP_SNE (E (G->vr_qt_map)->spawnclassname, qstr::empty));
		}
		t0 = QI (QF (t0) && QF (t1));
		if (t0)
		{
			t1 = QI (QCPP_SNE (E (G->vr_qt_map)->spawnclassname, qstr::monster));
		}
		t0 = QI (QF (t0) && QF (t1));
		// sprintf("the map's spawner named its thing from spawnfunction (%s)", vr_qt_map.spawnclassname));
		bi::sprintf (qstr::the_map_s_spawner_named_its, E (G->vr_qt_map)->spawnclassname.bits ());
		qc::VR_Test_Check (QF (t0), Str (QI (F (OFS_RETURN))));
		// VR_QT_Use(vr_qt_map);
		qc::VR_QT_Use (G->vr_qt_map);
	}
	// vr_qt_made = spawn();
	G->vr_qt_made = Ent (bi::spawn ().ofs ());
	// vr_qt_made.classname = "info_multispawn";
	G->vr_qt_made.set (&qfields::classname, qstr::info_multispawn);
	// vr_qt_made.spawnfunction = monster_army;
	G->vr_qt_made.set (&qfields::spawnfunction, G->monster_army);
	// vr_qt_made.spawnclassname = "monster_army";
	G->vr_qt_made.set (&qfields::spawnclassname, qstr::monster_army);
	// vr_qt_made.count = 2;
	G->vr_qt_made.set (&qfields::count, 2.0f);
	// vr_qt_made.target = "vr_qt_wave";
	G->vr_qt_made.set (&qfields::target, qstr::vr_qt_wave);
	// makevectors(p.angles);
	bi::makevectors (E (p)->angles);
	// setorigin(vr_qt_made, p.origin + v_forward * 160 + '0 0 8');
	bi::setorigin (G->vr_qt_made, (E (p)->origin + (G->v_forward * 160.0f)) + glm::vec3 (0.0f, 0.0f, 8.0f));
	// oself = self;
	oself = G->self.ofs ();
	// self = vr_qt_made;
	G->self = G->vr_qt_made;
	// info_multispawn();
	qc::info_multispawn (game::self ());
	// self = oself;
	G->self = Ent (oself);
	// vr_qt_before = VR_QT_Grunts();
	G->vr_qt_before = qc::VR_QT_Grunts ();
	// VR_QT_Use(vr_qt_made);
	qc::VR_QT_Use (G->vr_qt_made);
	// w = spawn();
	w = bi::spawn ().ofs ();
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
	const FnFrame frame (fnum::VR_QP_GoalUse);
	// void() VR_QP_GoalUse = { vr_qp_goalused = vr_qp_goalused + 1; };
	G->vr_qp_goalused = G->vr_qp_goalused + 1.0f;
}

// vr_quoth_test.qc:142
Str VR_QP_Goal ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_QP_Goal);
	// if (mapname == "ne_marb") return "keyblockmarb"; // its four waves' counters (wave1..wave4, keyblock)
	if (QCPP_SEQ (G->mapname, qstr::ne_marb))
	{
		return qstr::keyblockmarb;
	}
	// if (mapname == "metmon") return "phase4_relay";  // its stages' counters, the final power count
	if (QCPP_SEQ (G->mapname, qstr::metmon))
	{
		return qstr::phase4_relay;
	}
	// if (mapname == "lpqsp1") return "voreo";         // its point trigger's target; hordes on the way
	if (QCPP_SEQ (G->mapname, qstr::lpqsp1))
	{
		return qstr::voreo;
	}
	// if (mapname == "kellbase1") return "exitlock";   // the 16 kills that open its exit (the plasma gun's spawner)
	if (QCPP_SEQ (G->mapname, qstr::kellbase1))
	{
		return qstr::exitlock;
	}
	// if (mapname == "e1m1quoth") return "ramproom_door";
	if (QCPP_SEQ (G->mapname, qstr::e1m1quoth))
	{
		return qstr::ramproom_door;
	}
	// return "";
	return qstr::empty;
}

// vr_quoth_test.qc:152
void VR_QP_Round ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_QP_Round);
	float awake = F (77495); // (read before written on a path: the VM's slot)
	int t1 = I (77498); // (read before written on a path: the VM's slot)
	int e, oself, oother, ternary, t0, t2;
	// if (vr_qp_player.classname != "player")
	if (QI (QCPP_SNE (E (G->vr_qp_player)->classname, qstr::player)))
	{
		// vr_qp_player = VR_Player();
		G->vr_qp_player = Ent (bi::find (G->world, fld::classname, qstr::player).ofs ());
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
	t2 = QCPP_ADDRESS (G->vr_qp_player, fld::flags, 838366);
	QCPP_STOREP (t2, QI ((float)((int)E (G->vr_qp_player)->flags | (int)qk::FL_GODMODE)));
	// vr_qp_round = vr_qp_round + 1;
	G->vr_qp_round = G->vr_qp_round + 1.0f;
	// for (e = nextent(world); e; e = nextent(e))
	e = bi::nextent (G->world).ofs ();
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		// if (e.flags & FL_MONSTER && !e.vr_qp_mark)
		t0 = QI ((float)((int)E (e)->flags & (int)qk::FL_MONSTER));
		t2 = QI (QF (t0) != 0.0f);
		if (t2)
		{
			t2 = QI (!E (e)->vr_qp_mark);
		}
		if (QF (t0) && QF (t2))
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
		e = bi::nextent (Ent (e)).ofs ();
	}
	// oself = self;
	oself = G->self.ofs ();
	// oother = other;
	oother = G->other.ofs ();
	// for (e = nextent(world); e; e = nextent(e))
	e = bi::nextent (G->world).ofs ();
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		// if (e.touch && e.vr_qp_mark != 2 && e.solid == SOLID_TRIGGER &&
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
			// (e.classname == "trigger_once" || e.classname == "trigger_multiple" || e.classname == "trigger_once_point" ||
			t2 = QI (QCPP_SEQ (E (e)->classname, qstr::trigger_once));
			if (!t2)
			{
				t1 = QI (QCPP_SEQ (E (e)->classname, qstr::trigger_multiple));
			}
			t2 = QI (QF (t2) || QF (t1));
			if (!t2)
			{
				t1 = QI (QCPP_SEQ (E (e)->classname, qstr::trigger_once_point));
			}
			t2 = QI (QF (t2) || QF (t1));
			if (!t2)
			{
				// e.classname == "trigger_secret" || e.classname == "trigger_secret_point"))
				t1 = QI (QCPP_SEQ (E (e)->classname, qstr::trigger_secret));
			}
			t2 = QI (QF (t2) || QF (t1));
			if (!t2)
			{
				t1 = QI (QCPP_SEQ (E (e)->classname, qstr::trigger_secret_point));
			}
			t2 = QI (QF (t2) || QF (t1));
		}
		if (QF (t0) && QF (t2))
		{
			// if (e.classname == "trigger_once" || e.classname == "trigger_once_point" || e.classname == "trigger_secret_point")
			t0 = QI (QCPP_SEQ (E (e)->classname, qstr::trigger_once));
			if (!t0)
			{
				t2 = QI (QCPP_SEQ (E (e)->classname, qstr::trigger_once_point));
			}
			t0 = QI (QF (t0) || QF (t2));
			if (!t0)
			{
				t2 = QI (QCPP_SEQ (E (e)->classname, qstr::trigger_secret_point));
			}
			if (QF (t0) || QF (t2))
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
			QCALLD (E (e)->touch);
			// vr_qp_touched = vr_qp_touched + 1;
			G->vr_qp_touched = G->vr_qp_touched + 1.0f;
		}
		// }
		e = bi::nextent (Ent (e)).ofs ();
	}
	// for (e = find(world, classname, "func_button"); e; e = find(e, classname, "func_button"))
	e = bi::find (G->world, fld::classname, qstr::func_button).ofs ();
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		// if (e.vr_qp_mark != 3 && e.state == STATE_BOTTOM && (e.touch || e.takedamage))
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
			// if (e.takedamage)
			if (E (e)->takedamage != 0.0f)
			{
				// self = oself;
				G->self = Ent (oself);
				// T_Damage(e, vr_qp_player, vr_qp_player, e.health + 1);
				qc::T_Damage (Ent (e), G->vr_qp_player, G->vr_qp_player, E (e)->health + 1.0f);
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
				if (E (e)->handtouch)
				{
					// e.handtouch();
					QCALLD (E (e)->handtouch);
					// else
					// e.touch();
				}
				else
				{
					QCALLD (E (e)->touch);
					// if (e.state == STATE_UP)
				}
			}
			if (E (e)->state == qk::STATE_UP)
			{
				// e.vr_qp_mark = 3;
				Ent (e).set (&qfields::vr_qp_mark, 3.0f);
				// vr_qp_pressed = vr_qp_pressed + 1;
				G->vr_qp_pressed = G->vr_qp_pressed + 1.0f;
			}
			// }
		}
		e = bi::find (Ent (e), fld::classname, qstr::func_button).ofs ();
	}
	// self = oself;
	G->self = Ent (oself);
	// other = oother;
	G->other = Ent (oother);
	// for (e = nextent(world); e; e = nextent(e))
	e = bi::nextent (G->world).ofs ();
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		// if (e.flags & FL_MONSTER && e.health > 0 && e.takedamage && e.solid != SOLID_NOT && e.modelindex)
		t0 = QI ((float)((int)E (e)->flags & (int)qk::FL_MONSTER));
		t2 = QI (QF (t0) != 0.0f);
		if (t2)
		{
			t2 = QI (E (e)->health > 0.0f);
		}
		t0 = QI (QF (t0) && QF (t2));
		t2 = QI (E (e)->takedamage);
		t0 = QI (QF (t0) && QF (t2));
		if (t0)
		{
			t2 = QI (E (e)->solid != qk::SOLID_NOT);
		}
		t0 = QI (QF (t0) && QF (t2));
		if (QF (t0) && E (e)->modelindex)
		{
			// awake = awake + 1;
			awake = awake + 1.0f;
			// T_Damage(e, vr_qp_player, vr_qp_player, e.health + 100);
			qc::T_Damage (Ent (e), G->vr_qp_player, G->vr_qp_player, E (e)->health + 100.0f);
			// vr_qp_killed = vr_qp_killed + 1;
			G->vr_qp_killed = G->vr_qp_killed + 1.0f;
		}
		// }
		e = bi::nextent (Ent (e)).ofs ();
	}
	// if (vr_qp_goalused)
	if (G->vr_qp_goalused != 0.0f)
	{
		// vr_qp_after = vr_qp_after + 1;
		G->vr_qp_after = G->vr_qp_after + 1.0f;
	}
	// if (vr_qp_after >= 2 || vr_qp_round >= 90 || (VR_QP_Goal() == "" && vr_qp_round >= 30))
	t2 = QI (G->vr_qp_round >= 90.0f);
	t0 = QI ((G->vr_qp_after >= 2.0f) || QF (t2));
	if (!t0)
	{
		t2 = QI (QCPP_SEQ (qc::VR_QP_Goal (), qstr::empty));
		t2 = QI (QF (t2) && (G->vr_qp_round >= 30.0f));
	}
	if (QF (t0) || QF (t2))
	{
		// VR_Test_Check(vr_qp_killed > 0,
		t0 = QI (G->vr_qp_killed > 0.0f);
		// mapname, vr_qp_killed, vr_qp_round, vr_qp_made, vr_qp_touched, vr_qp_pressed));
		bi::sprintf (qstr::s_g_monsters_killed_in_g,
		             G->mapname,
		             G->vr_qp_killed,
		             G->vr_qp_round,
		             G->vr_qp_made,
		             G->vr_qp_touched,
		             G->vr_qp_pressed);
		qc::VR_Test_Check (QF (t0), Str (QI (F (OFS_RETURN))));
		// if (VR_QP_Goal() != "")
		t0 = QI (QCPP_SNE (qc::VR_QP_Goal (), qstr::empty));
		if (t0)
		{
			// VR_Test_Check(vr_qp_goalused > 0, sprintf("%s: its last stage (%s) %s", mapname, VR_QP_Goal(),
			t0 = QI (G->vr_qp_goalused > 0.0f);
			I (OFS_RETURN) = qc::VR_QP_Goal ().id ();
			// vr_qp_goalused ? sprintf("reached in round %g", vr_qp_round - vr_qp_after) : "timed out"));
			t1 = QI (F (OFS_RETURN));
			if (G->vr_qp_goalused != 0.0f)
			{
				t2 = QI (bi::sprintf (qstr::reached_in_round_g, G->vr_qp_round - G->vr_qp_after).bits ());
				ternary = t2;
			}
			else
			{
				ternary = qstr::timed_out.id ();
			}
			bi::sprintf (qstr::s_its_last_stage_s_s, G->mapname, t1, ternary);
			qc::VR_Test_Check (QF (t0), Str (QI (F (OFS_RETURN))));
		}
		// if (VR_QP_Goal() != "" && !vr_qp_goalused) // (where the flow stopped: each counter's uses still to come, and
		t0 = QI (QCPP_SNE (qc::VR_QP_Goal (), qstr::empty));
		t2 = QI (!G->vr_qp_goalused);
		if (QF (t0) && QF (t2))
		{
			// for (e = find(world, classname, "trigger_counter"); e; e = find(e, classname, "trigger_counter"))
			e = bi::find (G->world, fld::classname, qstr::trigger_counter).ofs ();
			for (;;)
			{
				frame.loop ();
				if (!e)
					break;
				// e.height, e.ad_estate));
				bi::bprint (bi::sprintf (qstr::quothplay_counter_s_s_g_of,
				                         E (e)->targetname.bits (),
				                         E (e)->target.bits (),
				                         E (e)->count,
				                         E (e)->height,
				                         E (e)->ad_estate));
				e = bi::find (Ent (e), fld::classname, qstr::trigger_counter).ofs ();
			}
			// for (e = find(world, target, VR_QP_Goal()); e; e = find(e, target, VR_QP_Goal()))
			I (OFS_RETURN) = qc::VR_QP_Goal ().id ();
			e = bi::find (G->world, fld::target, Str (QI (F (OFS_RETURN)))).ofs ();
			for (;;)
			{
				frame.loop ();
				if (!e)
					break;
				// e.targetname, e.solid, e.touch != SUB_Null && e.touch != __NULL__, e.use != __NULL__, e.ad_estate,
				t0 = QI (E (e)->touch != G->SUB_Null);
				if (t0)
				{
					t2 = QI (E (e)->touch.num () != I (616));
				}
				t0 = QI (QF (t0) && QF (t2));
				t2 = QI (E (e)->use.num () != I (616));
				// e.size));
				bi::bprint (bi::sprintf (qstr::quothplay_source_s_s_solid_g,
				                         E (e)->classname.bits (),
				                         E (e)->targetname.bits (),
				                         E (e)->solid,
				                         t0,
				                         t2,
				                         E (e)->ad_estate,
				                         E (e)->size));
				I (OFS_RETURN) = qc::VR_QP_Goal ().id ();
				e = bi::find (Ent (e), fld::target, Str (QI (F (OFS_RETURN)))).ofs ();
			}
		}
		// VR_Test_Check(vr_qp_player.health > 0, "the player alive (god)");
		qc::VR_Test_Check (float (E (G->vr_qp_player)->health > 0.0f), qstr::the_player_alive_god);
		// VR_Test_Verdict();
		qc::VR_Test_Verdict ();
		// localcmd("qp_next\n"); // (quoth_play.sh's next step, its alias; elsewhere an unknown command)
		bi::localcmd (qstr::qp_next_nl);
		// remove(self);
		bi::remove (G->self);
		// return;
		return;
	}
	// self.nextthink = time + 1;
	game::self ().set (&qfields::nextthink, G->time + 1.0f);
	// };
}

// vr_quoth_test.qc:258
void VR_Quoth_Play (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Quoth_Play);
	float t0;
	int s, w;
	// VR_Test_BeginFlags("quothplay", VR_TEST_LOUD);
	qc::VR_Test_BeginFlags (qstr::quothplay, qk::VR_TEST_LOUD);
	// vr_qp_player = p;
	G->vr_qp_player = p;
	// vr_qp_round = vr_qp_killed = vr_qp_touched = vr_qp_pressed = vr_qp_goalused = vr_qp_after = vr_qp_made = 0;
	G->vr_qp_made = 0.0f;
	G->vr_qp_after = 0.0f;
	G->vr_qp_goalused = 0.0f;
	G->vr_qp_pressed = 0.0f;
	G->vr_qp_touched = 0.0f;
	G->vr_qp_killed = 0.0f;
	G->vr_qp_round = 0.0f;
	// if (VR_QP_Goal() != "")
	t0 = QCPP_SNE (qc::VR_QP_Goal (), qstr::empty);
	if (QI (t0))
	{
		// s = spawn();
		s = bi::spawn ().ofs ();
		// s.classname = "vr_qp_goal";
		Ent (s).set (&qfields::classname, qstr::vr_qp_goal);
		// s.targetname = VR_QP_Goal();
		Ent (s).set (&qfields::targetname, qc::VR_QP_Goal ());
		// s.use = VR_QP_GoalUse;
		Ent (s).set (&qfields::use, G->VR_QP_GoalUse);
	}
	// w = spawn();
	w = bi::spawn ().ofs ();
	// w.classname = "vr_qp_driver";
	Ent (w).set (&qfields::classname, qstr::vr_qp_driver);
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
	const FnFrame frame (fnum::VR_QF_Floor);
	// traceline(at, at - '0 0 256', TRUE, world);
	bi::traceline (at, at - glm::vec3 (0.0f, 0.0f, 256.0f), 1.0f, G->world);
	// return trace_endpos + '0 0 24.03';
	return G->trace_endpos + glm::vec3 (0.0f, 0.0f, 24.0300007f);
}

// vr_quoth_test.qc:295
void VR_QF_Think ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_QF_Think);
	float hits, t0;
	int t1 = I (88024); // (read before written on a path: the VM's slot)
	int fx;
	// if (time < vr_qf_end)
	if (G->time < G->vr_qf_end)
	{
		// if (vr_qf_foe.health > 0 && vr_qf_foe.enemy != vr_qf_player)
		t0 = E (G->vr_qf_foe)->health > 0.0f;
		if (QI (t0))
		{
			t1 = QI (E (G->vr_qf_foe)->enemy != G->vr_qf_player);
		}
		if (t0 && QF (t1))
		{
			// local entity os = self;
			// self = vr_qf_foe;
			const SelfScope selfScope (G->vr_qf_foe);
			// self.enemy = vr_qf_player;
			game::self ().set (&qfields::enemy, G->vr_qf_player);
			// FoundTarget();
			qc::FoundTarget (game::self ());
			// self = os;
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
	bi::sprintf (qstr::the_enforcer_behind_it_touched_it, hits, E (G->vr_qf_foe)->health, E (G->vr_qf_foe)->origin);
	qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
	// VR_Test_Check(vr_qf_player.health > 0, "the player alive (god)");
	t0 = E (G->vr_qf_player)->health;
	qc::VR_Test_Check (float (t0 > 0.0f), qstr::the_player_alive_god);
	// local entity fx = find(world, classname, "vr_twall_fx");
	fx = bi::find (G->world, fld::classname, qstr::vr_twall_fx).ofs ();
	// VR_Test_Check(fx && fx.owner == vr_qf_wall && fx.color == 47 && fx.count == 50,
	if (fx)
	{
		t0 = E (fx)->owner == G->vr_qf_wall;
	}
	t0 = QF (fx) && t0;
	if (QI (t0))
	{
		t1 = QI (E (fx)->color == 47.0f);
	}
	t0 = t0 && QF (t1);
	if (QI (t0))
	{
		t1 = QI (E (fx)->count == 50.0f);
	}
	t0 = t0 && QF (t1);
	// sprintf("its particle field made (Quoth's spawnflag 2: colour %g, %g sparks a tenth)", fx.color, fx.count));
	bi::sprintf (qstr::its_particle_field_made_quoth_s, E (fx)->color, E (fx)->count);
	qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
	// VR_Test_Check(vr_twall_sparks - vr_qf_sparks0 > 1000, sprintf("its sparks drawn with you near: %g in 20 s",
	t0 = (G->vr_twall_sparks - G->vr_qf_sparks0) > 1000.0f;
	// vr_twall_sparks - vr_qf_sparks0));
	bi::sprintf (qstr::its_sparks_drawn_with_you_near, G->vr_twall_sparks - G->vr_qf_sparks0);
	qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
	// VR_Test_Verdict();
	qc::VR_Test_Verdict ();
	// remove(self);
	bi::remove (G->self);
	// };
}

// vr_quoth_test.qc:323
void VR_Quoth_FieldTest (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Quoth_FieldTest);
	float t4 = F (88024); // (read before written on a path: the VM's slot)
	float t3;
	int e, w;
	glm::vec3 c, sz, n;
	// VR_Test_BeginFlags("quothfield", VR_TEST_LOUD);
	qc::VR_Test_BeginFlags (qstr::quothfield, qk::VR_TEST_LOUD);
	// vr_qf_player = p;
	G->vr_qf_player = p;
	// vr_qf_wall = world;
	G->vr_qf_wall = G->world;
	// for (e = nextent(world); e; e = nextent(e))
	e = bi::nextent (G->world).ofs ();
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		// if (e.ad_classtype == ad_CT_FUNCTOGWALL && e.dmg > 0 && e.ad_estate == ad_ESTATE_ON)
		t3 = E (e)->ad_classtype == qk::ad_CT_FUNCTOGWALL;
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
			// vr_qf_wall = e;
			G->vr_qf_wall = Ent (e);
		}
		e = bi::nextent (Ent (e)).ofs ();
	}
	// if (!vr_qf_wall)
	if (!G->vr_qf_wall)
	{
		// VR_Test_Check(FALSE, "a hurting togglewall on this map (kellbase1)");
		qc::VR_Test_Check (0.0f, qstr::a_hurting_togglewall_on_this_map);
		// VR_Test_Verdict();
		qc::VR_Test_Verdict ();
		// return;
		return;
	}
	// c = (vr_qf_wall.absmin + vr_qf_wall.absmax) * 0.5;
	c = (E (G->vr_qf_wall)->absmin + E (G->vr_qf_wall)->absmax) * 0.5f;
	// sz = vr_qf_wall.absmax - vr_qf_wall.absmin;
	sz = E (G->vr_qf_wall)->absmax - E (G->vr_qf_wall)->absmin;
	// n = '0 0 1';
	n = glm::vec3 (0.0f, 0.0f, 1.0f);
	// if (sz_x <= sz_y && sz_x <= sz_z)
	if ((sz.x <= sz.y) && (sz.x <= sz.z))
	{
		// n = '1 0 0';
		n = glm::vec3 (1.0f, 0.0f, 0.0f);
		// else if (sz_y <= sz_z)
	}
	else if (sz.y <= sz.z)
	{
		// n = '0 1 0';
		n = glm::vec3 (0.0f, 1.0f, 0.0f);
	}
	// setorigin(p, VR_QF_Floor(c + n * 96));
	bi::setorigin (p, qc::VR_QF_Floor (c + (n * 96.0f)));
	// p.angles = p.v_angle = vectoangles(-n);
	p.set (&qfields::v_angle, bi::vectoangles (glm::vec3 (0.0f, 0.0f, 0.0f) - n));
	p.set (&qfields::angles, QV (OFS_RETURN));
	// p.fixangle = TRUE;
	p.set (&qfields::fixangle, 1.0f);
	// e = spawn();
	e = bi::spawn ().ofs ();
	// setorigin(e, VR_QF_Floor(c - n * 96));
	bi::setorigin (Ent (e), qc::VR_QF_Floor (c - (n * 96.0f)));
	// e.angles_y = vectoyaw(n);
	bi::vectoyaw (n);
	QSETF (e, fld::angles_y, 838841, F (OFS_RETURN));
	// e.weapon = WID_ENFRIFLE;
	Ent (e).set (&qfields::weapon, 16.0f);
	// w = self;
	w = G->self.ofs ();
	// self = e;
	G->self = Ent (e);
	// VR_AM_Spawn(VR_AM_ENFORCER);
	qc::VR_AM_Spawn (qk::VR_AM_ENFORCER);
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
	bi::bprint (bi::sprintf (qstr::quothfield_wall_at_v_size_v, c, sz, E (p)->origin, E (e)->origin));
	// w = spawn();
	w = bi::spawn ().ofs ();
	// w.classname = "vr_qf_driver";
	Ent (w).set (&qfields::classname, qstr::vr_qf_driver);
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
	float* const qg = qcvm->globals;
	qc::VR_QT_CountUse ();
	QCPP_DONEG ();
}
void VR_QT_CountMore ()
{
	float* const qg = qcvm->globals;
	qc::VR_QT_CountMore ();
	QCPP_DONEG ();
}
void VR_QT_Grunts ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_QT_Grunts ();
}
void VR_QT_SpawnersDone ()
{
	float* const qg = qcvm->globals;
	qc::VR_QT_SpawnersDone (game::self ());
	QCPP_DONEG ();
}
void VR_QT_Use ()
{
	float* const qg = qcvm->globals;
	qc::VR_QT_Use (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_Quoth_Test ()
{
	float* const qg = qcvm->globals;
	qc::VR_Quoth_Test (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_QP_GoalUse ()
{
	float* const qg = qcvm->globals;
	qc::VR_QP_GoalUse ();
	QCPP_DONEG ();
}
void VR_QP_Goal ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_QP_Goal ().id ();
}
void VR_QP_Round ()
{
	float* const qg = qcvm->globals;
	qc::VR_QP_Round ();
	QCPP_DONEG ();
}
void VR_Quoth_Play ()
{
	float* const qg = qcvm->globals;
	qc::VR_Quoth_Play (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_QF_Floor ()
{
	float* const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_QF_Floor (QV (OFS_PARM0));
	QSETV (OFS_RETURN, r);
}
void VR_QF_Think ()
{
	float* const qg = qcvm->globals;
	qc::VR_QF_Think ();
	QCPP_DONEG ();
}
void VR_Quoth_FieldTest ()
{
	float* const qg = qcvm->globals;
	qc::VR_Quoth_FieldTest (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
} // namespace qct

#endif // QVR_TESTS
