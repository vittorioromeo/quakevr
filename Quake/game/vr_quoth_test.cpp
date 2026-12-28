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
	int e = bi::find (G->world, fld::classname, qstr::monster_army).ofs ();
	while (frame.turn () && e)
	{
		float t0 = (float)((int)E (e)->flags & (int)qk::FL_MONSTER);
		if (t0 && (t0 != 0.0f) && (E (e)->health > 0.0f) && QCPP_SEQ (E (e)->target, qstr::vr_qt_wave))
		{
			n = n + 1.0f;
		}
		e = bi::find (Ent (e), fld::classname, qstr::monster_army).ofs ();
	}
	return n;
}

// vr_quoth_test.qc:27
void VR_QT_SpawnersDone (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_QT_SpawnersDone);
	float t0;
	if (G->vr_qt_map)
	{
		int t1 = E (G->vr_qt_map)->enemy.ofs ();
		t0 = (E (G->vr_qt_map)->cnt == 0.0f) && QF (t1) && E (E (G->vr_qt_map)->enemy)->modelindex;
		bi::sprintf (qstr::the_map_s_spawner_made_its, E (G->vr_qt_map)->count, E (G->vr_qt_map)->spawnclassname.bits ());
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
	}
	float t90 = qc::VR_QT_Grunts ();
	t0 = (t90 - G->vr_qt_before) == 2.0f;
	F (OFS_RETURN) = qc::VR_QT_Grunts ();
	bi::sprintf (qstr::the_made_spawner_made_2_grunts, F (OFS_RETURN) - G->vr_qt_before);
	qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
	qc::VR_Test_Verdict ();
	bi::remove (self);
}

// vr_quoth_test.qc:38
void VR_QT_Use (Ent s)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_QT_Use);
	const SelfScope selfScope (s);
	QCALLD (E (s)->use);
}

// vr_quoth_test.qc:47
void VR_Quoth_Test (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Quoth_Test);
	// (not ECHO: its localcmd would queue after a script's quit)
	qc::VR_Test_BeginFlags (qstr::quothkeys, qk::VR_TEST_LOUD);
	int t = bi::spawn ().ofs ();
	Ent (t).set (&qfields::classname, qstr::vr_qt_target);
	Ent (t).set (&qfields::use, game::Fn (fnum::VR_QT_CountUse));
	Ent (t).set (&qfields::targetname2, qstr::vr_qt_second);
	Ent (t).set (&qfields::targetname3, qstr::vr_qt_third);
	G->vr_qt_uses = 0.0f;
	// (this map's aliases once more: the old ones renamed first, so each entity keeps one)
	G->vr_quoth_aliased = 0.0f;
	int u = bi::find (G->world, fld::classname, qstr::vr_quoth_alias).ofs ();
	while (frame.turn () && u)
	{
		Ent (u).set (&qfields::classname, qstr::vr_qt_oldalias);
		u = bi::find (Ent (u), fld::classname, qstr::vr_quoth_alias).ofs ();
	}
	u = bi::find (G->world, fld::classname, qstr::vr_qt_oldalias).ofs ();
	while (frame.turn () && u)
	{
		E (u)->owner.set (&qfields::targetname2, qstr::empty);
		E (u)->owner.set (&qfields::targetname3, qstr::empty);
		u = bi::find (Ent (u), fld::classname, qstr::vr_qt_oldalias).ofs ();
	}
	// (fired by its target3 and target4 through its relays)
	int w = bi::spawn ().ofs ();
	Ent (w).set (&qfields::classname, qstr::vr_qt_more);
	Ent (w).set (&qfields::targetname, qstr::vr_qt_more);
	Ent (w).set (&qfields::use, game::Fn (fnum::VR_QT_CountMore));
	int s = bi::spawn ().ofs ();
	Ent (s).set (&qfields::classname, qstr::vr_qt_source);
	Ent (s).set (&qfields::ad_target4, qstr::vr_qt_more);
	Ent (s).set (&qfields::ad_target3, qstr::vr_qt_more);
	G->vr_qt_more = 0.0f;
	qc::VR_Quoth_Frame ();
	int oself = G->self.ofs ();
	G->self = Ent (s);
	G->ad_activator = p;
	G->activator = p;
	qc::ad_SUB_UseTargets ();
	G->self = Ent (oself);
	int t0 = QI (G->vr_qt_more == 2.0f);
	bi::sprintf (qstr::its_target3_and_target4_both_used, G->vr_qt_more);
	qc::VR_Test_Check (QF (t0), Str (QI (F (OFS_RETURN))));
	u = bi::spawn ().ofs ();
	Ent (u).set (&qfields::target, qstr::vr_qt_second);
	oself = G->self.ofs ();
	G->self = Ent (u);
	G->activator = p;
	qc::SUB_UseTargets ();
	t0 = QI (G->vr_qt_uses == 1.0f);
	bi::sprintf (qstr::used_by_its_targetname2_once_g, G->vr_qt_uses);
	qc::VR_Test_Check (QF (t0), Str (QI (F (OFS_RETURN))));
	Ent (u).set (&qfields::target, qstr::vr_qt_third);
	qc::SUB_UseTargets ();
	G->self = Ent (oself);
	t0 = QI (G->vr_qt_uses == 2.0f);
	int t1 = QI (G->vr_qt_uses - 1.0f);
	bi::sprintf (qstr::used_by_its_targetname3_once_g, t1);
	qc::VR_Test_Check (QF (t0), Str (QI (F (OFS_RETURN))));
	// (its count3 is known only by its targetname3: the engine made that its name)
	if (QCPP_SEQ (G->mapname, qstr::kellbase1))
	{
		u = bi::find (G->world, fld::targetname, qstr::count3).ofs ();
		t0 = QI (QCPP_SEQ (E (u)->classname, qstr::trigger_counter));
		if (t0)
		{
			t1 = QI (QCPP_SEQ (E (u)->targetname3, qstr::empty));
		}
		t0 = QI (QF (t0) && QF (t1));
		bi::sprintf (qstr::count3_named_only_by_targetname3_kept, E (u)->classname.bits ());
		qc::VR_Test_Check (QF (t0), Str (QI (F (OFS_RETURN))));
	}
	G->vr_qt_map = Ent (bi::find (G->world, fld::classname, qstr::info_multispawn).ofs ());
	if (G->vr_qt_map)
	{
		t0 = E (G->vr_qt_map)->spawnfunction.num ();
		if (t0)
		{
			t1 = QI (QCPP_SNE (E (G->vr_qt_map)->spawnclassname, qstr::empty));
		}
		t0 = QI (QF (t0) && QF (t1) && QCPP_SNE (E (G->vr_qt_map)->spawnclassname, qstr::monster));
		bi::sprintf (qstr::the_map_s_spawner_named_its, E (G->vr_qt_map)->spawnclassname.bits ());
		qc::VR_Test_Check (QF (t0), Str (QI (F (OFS_RETURN))));
		qc::VR_QT_Use (G->vr_qt_map);
	}
	G->vr_qt_made = Ent (bi::spawn ().ofs ());
	G->vr_qt_made.set (&qfields::classname, qstr::info_multispawn);
	G->vr_qt_made.set (&qfields::spawnfunction, game::Fn (fnum::monster_army));
	G->vr_qt_made.set (&qfields::spawnclassname, qstr::monster_army);
	G->vr_qt_made.set (&qfields::count, 2.0f);
	G->vr_qt_made.set (&qfields::target, qstr::vr_qt_wave);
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
	// its four waves' counters (wave1..wave4, keyblock)
	if (QCPP_SEQ (G->mapname, qstr::ne_marb))
	{
		return qstr::keyblockmarb;
	}
	// its stages' counters, the final power count
	if (QCPP_SEQ (G->mapname, qstr::metmon))
	{
		return qstr::phase4_relay;
	}
	// its point trigger's target; hordes on the way
	if (QCPP_SEQ (G->mapname, qstr::lpqsp1))
	{
		return qstr::voreo;
	}
	// the 16 kills that open its exit (the plasma gun's spawner)
	if (QCPP_SEQ (G->mapname, qstr::kellbase1))
	{
		return qstr::exitlock;
	}
	if (QCPP_SEQ (G->mapname, qstr::e1m1quoth))
	{
		return qstr::ramproom_door;
	}
	return qstr::empty;
}

// vr_quoth_test.qc:152
void VR_QP_Round ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_QP_Round);
	float awake = F (77495); // (read before written on a path: the VM's slot)
	int t0;
	if (QI (QCPP_SNE (E (G->vr_qp_player)->classname, qstr::player)))
	{
		G->vr_qp_player = Ent (bi::find (G->world, fld::classname, qstr::player).ofs ());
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
			t2 = QI (QCPP_SEQ (E (e)->classname, qstr::trigger_once) ||
			         QCPP_SEQ (E (e)->classname, qstr::trigger_multiple) ||
			         QCPP_SEQ (E (e)->classname, qstr::trigger_once_point) ||
			         QCPP_SEQ (E (e)->classname, qstr::trigger_secret) ||
			         QCPP_SEQ (E (e)->classname, qstr::trigger_secret_point));
		}
		if (QF (t0) && QF (t2))
		{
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
	e = bi::find (G->world, fld::classname, qstr::func_button).ofs ();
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
		e = bi::find (Ent (e), fld::classname, qstr::func_button).ofs ();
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
	if ((G->vr_qp_after >= 2.0f) || QF (t2) || (QCPP_SEQ (qc::VR_QP_Goal (), qstr::empty) && (G->vr_qp_round >= 30.0f)))
	{
		t0 = QI (G->vr_qp_killed > 0.0f);
		bi::sprintf (qstr::s_g_monsters_killed_in_g,
		             G->mapname,
		             G->vr_qp_killed,
		             G->vr_qp_round,
		             G->vr_qp_made,
		             G->vr_qp_touched,
		             G->vr_qp_pressed);
		qc::VR_Test_Check (QF (t0), Str (QI (F (OFS_RETURN))));
		if (QCPP_SNE (qc::VR_QP_Goal (), qstr::empty))
		{
			t0 = QI (G->vr_qp_goalused > 0.0f);
			I (OFS_RETURN) = qc::VR_QP_Goal ().id ();
			int t1 = QI (F (OFS_RETURN));
			int ternary = G->vr_qp_goalused != 0.0f
			                  ? QI (bi::sprintf (qstr::reached_in_round_g, G->vr_qp_round - G->vr_qp_after).bits ())
			                  : qstr::timed_out.id ();
			bi::sprintf (qstr::s_its_last_stage_s_s, G->mapname, t1, ternary);
			qc::VR_Test_Check (QF (t0), Str (QI (F (OFS_RETURN))));
		}
		// (where the flow stopped: each counter's uses still to come, and
		if (QCPP_SNE (qc::VR_QP_Goal (), qstr::empty) && !G->vr_qp_goalused)
		{
			e = bi::find (G->world, fld::classname, qstr::trigger_counter).ofs ();
			while (frame.turn () && e)
			{
				bi::bprint (bi::sprintf (qstr::quothplay_counter_s_s_g_of,
				                         E (e)->targetname.bits (),
				                         E (e)->target.bits (),
				                         E (e)->count,
				                         E (e)->height,
				                         E (e)->ad_estate));
				e = bi::find (Ent (e), fld::classname, qstr::trigger_counter).ofs ();
			}
			int t90 = qc::VR_QP_Goal ().id ();
			e = bi::find (G->world, fld::target, Str (t90)).ofs ();
			while (frame.turn () && e)
			{
				t0 = QI ((E (e)->touch != game::Fn (fnum::SUB_Null)) && (E (e)->touch.num () != I (616)));
				bi::bprint (bi::sprintf (qstr::quothplay_source_s_s_solid_g,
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
		qc::VR_Test_Check (float (E (G->vr_qp_player)->health > 0.0f), qstr::the_player_alive_god);
		qc::VR_Test_Verdict ();
		// (quoth_play.sh's next step, its alias; elsewhere an unknown command)
		bi::localcmd (qstr::qp_next_nl);
		bi::remove (G->self);
		return;
	}
	game::self ().set (&qfields::nextthink, G->time + 1.0f);
}

// vr_quoth_test.qc:258
void VR_Quoth_Play (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Quoth_Play);
	qc::VR_Test_BeginFlags (qstr::quothplay, qk::VR_TEST_LOUD);
	G->vr_qp_player = p;
	G->vr_qp_made = 0.0f;
	G->vr_qp_after = 0.0f;
	G->vr_qp_goalused = 0.0f;
	G->vr_qp_pressed = 0.0f;
	G->vr_qp_touched = 0.0f;
	G->vr_qp_killed = 0.0f;
	G->vr_qp_round = 0.0f;
	if (QCPP_SNE (qc::VR_QP_Goal (), qstr::empty))
	{
		int s = bi::spawn ().ofs ();
		Ent (s).set (&qfields::classname, qstr::vr_qp_goal);
		Ent (s).set (&qfields::targetname, qc::VR_QP_Goal ());
		Ent (s).set (&qfields::use, game::Fn (fnum::VR_QP_GoalUse));
	}
	int w = bi::spawn ().ofs ();
	Ent (w).set (&qfields::classname, qstr::vr_qp_driver);
	Ent (w).set (&qfields::think, game::Fn (fnum::VR_QP_Round));
	Ent (w).set (&qfields::nextthink, G->time + 0.5f);
}

// vr_quoth_test.qc:289
glm::vec3 VR_QF_Floor (glm::vec3 at)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_QF_Floor);
	bi::traceline (at, at - glm::vec3 (0.0f, 0.0f, 256.0f), 1.0f, G->world);
	return G->trace_endpos + glm::vec3 (0.0f, 0.0f, 24.0300007f);
}

// vr_quoth_test.qc:295
void VR_QF_Think ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_QF_Think);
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
	bi::sprintf (qstr::the_enforcer_behind_it_touched_it, hits, E (G->vr_qf_foe)->health, E (G->vr_qf_foe)->origin);
	qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
	t0 = E (G->vr_qf_player)->health;
	qc::VR_Test_Check (float (t0 > 0.0f), qstr::the_player_alive_god);
	int fx = bi::find (G->world, fld::classname, qstr::vr_twall_fx).ofs ();
	if (fx)
	{
		t0 = E (fx)->owner == G->vr_qf_wall;
	}
	t0 = QF (fx) && t0 && (E (fx)->color == 47.0f) && (E (fx)->count == 50.0f);
	bi::sprintf (qstr::its_particle_field_made_quoth_s, E (fx)->color, E (fx)->count);
	qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
	t0 = (G->vr_twall_sparks - G->vr_qf_sparks0) > 1000.0f;
	bi::sprintf (qstr::its_sparks_drawn_with_you_near, G->vr_twall_sparks - G->vr_qf_sparks0);
	qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
	qc::VR_Test_Verdict ();
	bi::remove (G->self);
}

// vr_quoth_test.qc:323
void VR_Quoth_FieldTest (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Quoth_FieldTest);
	float t4 = F (88024); // (read before written on a path: the VM's slot)
	qc::VR_Test_BeginFlags (qstr::quothfield, qk::VR_TEST_LOUD);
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
		qc::VR_Test_Check (0.0f, qstr::a_hurting_togglewall_on_this_map);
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
	bi::bprint (bi::sprintf (qstr::quothfield_wall_at_v_size_v, c, sz, E (p)->origin, E (e)->origin));
	w = bi::spawn ().ofs ();
	Ent (w).set (&qfields::classname, qstr::vr_qf_driver);
	Ent (w).set (&qfields::think, game::Fn (fnum::VR_QF_Think));
	Ent (w).set (&qfields::nextthink, G->time + 1.0f);
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).

#endif // QVR_TESTS
