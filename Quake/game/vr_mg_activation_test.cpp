// vr_mg_activation_test.cpp -- the game code of QuakeC's vr_mg_activation_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/vr_mg.h"
#include "decls/base.h"
#include "decls/combat.h"
#include "decls/honey.h"
#include "decls/items.h"
#include "decls/orig_mon_knight.h"
#include "decls/orig_mon_soldier.h"
#include "decls/vr.h"
#include "gview/vr_mg_activation_test.h"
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
constexpr int target = 90;
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int MG_ActivationTestFinish = 1715;
constexpr int MG_ActivationTest = 1716;
constexpr int MG_ProgressTest = 1717;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm activated_monster_death_counts_once {55354}; // "activated monster death counts once"
constexpr game::StrImm activation_does_not_count_monster_twice {55352}; // "activation does not count monster twice"
constexpr game::StrImm activation_restores_native_vr_monster {55350}; // "activation restores native VR monster model bounds"
constexpr game::StrImm activation_telefrag_kills_overlapping {55343}; // "activation telefrag kills overlapping monster through VR ..."
constexpr game::StrImm angry_activation_attacks_triggering {55351}; // "angry activation attacks triggering player"
constexpr game::StrImm checkpoint_activation_switches_named {55370}; // "checkpoint activation switches named spawn set"
constexpr game::StrImm coop_inhibition_rejects_not_in_coop {55367}; // "coop inhibition rejects not-in-coop monsters without coun..."
constexpr game::StrImm coop_respawn_selects_activated {55371}; // "coop respawn selects activated checkpoint"
constexpr game::StrImm deferred_counted_exactly_once_as_future {55349}; // "deferred counted exactly once as future monster"
constexpr game::StrImm deferred_killtarget_counts_once {55355}; // "deferred killtarget counts once"
constexpr game::StrImm deferred_monster_invisible_non_solid {55348}; // "deferred monster invisible non-solid idle invulnerable"
constexpr game::StrImm e5sm1 {55381}; // "e5sm1"
constexpr game::StrImm e5sm2 {55382}; // "e5sm2"
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm exec_mgactivation_after_cfg_nl {55386}; // "exec mgactivation_after.cfg\n"
constexpr game::StrImm info_player_coop {55342}; // "info_player_coop"
constexpr game::StrImm mg_activation_path {55364}; // "mg_activation_path"
constexpr game::StrImm mg_checkpoint_a {55368}; // "mg_checkpoint_a"
constexpr game::StrImm mg_checkpoint_b {55369}; // "mg_checkpoint_b"
constexpr game::StrImm mgactivationtest {55344}; // "mgactivationtest"
constexpr game::StrImm mghealthtest_mega_health_g_max_g {55377}; // "mghealthtest: mega health %g max %g\n"
constexpr game::StrImm mghealthtest_ordinary_health_g_max_g {55376}; // "mghealthtest: ordinary health %g max %g\n"
constexpr game::StrImm mgprogresstest_authored_target_relay_s {55384}; // "mgprogresstest: authored target relay %s activated %s\n"
constexpr game::StrImm mgprogresstest_exit_s_s_text_s {55383}; // "mgprogresstest: exit %s -> %s text %s\n"
constexpr game::StrImm mgprogresstest_intermission_g_next_s_nl {55385}; // "mgprogresstest: intermission %g next %s\n"
constexpr game::StrImm mgprogresstest_map_s_total_g_active {55373}; // "mgprogresstest: map %s total %g active %g deferred %g kil..."
constexpr game::StrImm mgprogresstest_offid_g_holster_g_clip {55375}; // "mgprogresstest: offid %g holster %g clip %g id %g flags %g\n"
constexpr game::StrImm mgprogresstest_seeded_independent_hands {
    55379}; // "mgprogresstest: seeded independent hands/holster clips an..."
constexpr game::StrImm mgprogresstest_shells_g_hands_g_g {55374}; // "mgprogresstest: shells %g hands %g %g clips %g %g ids %g\n"
constexpr game::StrImm monster_army {53651}; // "monster_army"
constexpr game::StrImm monster_knight {53524}; // "monster_knight"
constexpr game::StrImm monster_ogre_marksman {53665}; // "monster_ogre_marksman"
constexpr game::StrImm official_marksman_uses_authored_ogre {55361}; // "official marksman uses authored ogre without Honey crown"
constexpr game::StrImm official_monster_flags_do_not_enable {55362}; // "official monster flags do not enable Rogue statue"
constexpr game::StrImm path_corner {55363}; // "path_corner"
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm progs_ogre_mdl {55360}; // "progs/ogre.mdl"
constexpr game::StrImm repeated_target_use_cannot_corrupt {55353}; // "repeated target use cannot corrupt active attack"
constexpr game::StrImm solo_coop_only_monster_inhibited_without {55356}; // "solo coop-only monster inhibited without affecting count"
constexpr game::StrImm tfog_flag_emits_authored_teleport_effect {55372}; // "tfog flag emits authored teleport effect and sound helper"
constexpr game::StrImm trigger_changelevel {55380}; // "trigger_changelevel"
constexpr game::StrImm waitwalk_retains_authored_path_and_waits {55365}; // "waitwalk retains authored path and waits for use"
constexpr game::StrImm waitwalk_use_resumes_authored_walking {55366}; // "waitwalk use resumes authored walking"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// vr_mg_activation_test.qc:5
void MG_ActivationTestFinish (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG_ActivationTestFinish);
	// MG_TestCheck(MG_telefrag_victim.health <= 0, "activation telefrag kills overlapping monster through VR damage");
	qc::MG_TestCheck (float (E (G->MG_telefrag_victim)->health <= 0.0f), qstr::activation_telefrag_kills_overlapping);
	// VR_Test_Verdict();
	qc::VR_Test_Verdict ();
	// remove(MG_telefrag_victim); remove(MG_telefrag_monster); remove(self);
	bi::remove (G->MG_telefrag_victim);
	bi::remove (G->MG_telefrag_monster);
	bi::remove (self);
	// };
}

// vr_mg_activation_test.qc:11
void MG_ActivationTest ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG_ActivationTest);
	float total, kills, before, oldcoop, prior, found, t1;
	int oldself, oldact, p, e, thought, path, a, b, previous, fog, finish, t0;
	// entity oldself = self;
	oldself = G->self.ofs ();
	// entity oldact = activator;
	oldact = G->activator.ofs ();
	// entity p = VR_Player();
	p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	// VR_Test_Begin("mgactivationtest");
	qc::VR_Test_Begin (qstr::mgactivationtest);
	// float total = total_monsters;
	total = G->total_monsters;
	// entity e = spawn();
	e = bi::spawn ().ofs ();
	// self = e; e.classname = "monster_army"; e.spawnflags = 4 | 8 | 16;
	G->self = Ent (e);
	Ent (e).set (&qfields::classname, qstr::monster_army);
	Ent (e).set (&qfields::spawnflags, 28.0f);
	// setorigin(e, p.origin + '128 0 32');
	bi::setorigin (Ent (e), E (p)->origin + glm::vec3 (128.0f, 0.0f, 32.0f));
	// monster_army();
	qc::monster_army ();
	// MG_TestCheck(e.MG_deferred && !e.modelindex && !e.solid && !e.takedamage && !e.nextthink, "deferred monster invisible non-solid idle invulnerable");
	t0 = QI (E (e)->MG_deferred);
	t1 = QF (t0) != 0.0f;
	if (QI (t1))
	{
		t1 = !E (e)->modelindex;
	}
	t0 = QI (QF (t0) && t1);
	if (t0)
	{
		t1 = !E (e)->solid;
	}
	t0 = QI (QF (t0) && t1);
	if (t0)
	{
		t1 = !E (e)->takedamage;
	}
	t0 = QI (QF (t0) && t1);
	if (t0)
	{
		t1 = !E (e)->nextthink;
	}
	qc::MG_TestCheck (float (QF (t0) && t1), qstr::deferred_monster_invisible_non_solid);
	// MG_TestCheck(total_monsters == total + 1 && !(e.flags & FL_MONSTER) && e.MG_deferred, "deferred counted exactly once as future monster");
	t0 = QI (G->total_monsters == (total + 1.0f));
	if (t0)
	{
		t1 = !(float)((int)E (e)->flags & (int)qk::FL_MONSTER);
	}
	t0 = QI (QF (t0) && t1);
	qc::MG_TestCheck (float (QF (t0) && E (e)->MG_deferred), qstr::deferred_counted_exactly_once_as_future);
	// activator = p; MG_MonsterActivate();
	G->activator = Ent (p);
	qc::MG_MonsterActivate (game::self ());
	// MG_TestCheck(!e.MG_deferred && e.modelindex && e.solid == SOLID_SLIDEBOX && (e.flags & FL_MONSTER), "activation restores native VR monster model bounds");
	t1 = E (e)->modelindex;
	t0 = QI ((!E (e)->MG_deferred) && t1);
	if (t0)
	{
		t1 = E (e)->solid == G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
	}
	t0 = QI (QF (t0) && t1);
	if (t0)
	{
		t1 = (float)((int)E (e)->flags & (int)qk::FL_MONSTER);
	}
	qc::MG_TestCheck (float (QF (t0) && t1), qstr::activation_restores_native_vr_monster);
	// MG_MonsterRunStart();
	qc::MG_MonsterRunStart ();
	// MG_TestCheck(e.enemy == p && e.think == FoundTarget, "angry activation attacks triggering player");
	t0 = QI (E (e)->enemy.ofs () == p);
	if (t0)
	{
		t1 = E (e)->think == G->FoundTarget;
	}
	qc::MG_TestCheck (float (QF (t0) && t1), qstr::angry_activation_attacks_triggering);
	// MG_TestCheck(total_monsters == total + 1, "activation does not count monster twice");
	qc::MG_TestCheck (float (G->total_monsters == (total + 1.0f)), qstr::activation_does_not_count_monster_twice);
	// void() thought = e.think; MG_MonsterActivate();
	thought = E (e)->think.num ();
	qc::MG_MonsterActivate (game::self ());
	// MG_TestCheck(e.enemy == p && e.think == thought, "repeated target use cannot corrupt active attack");
	t0 = QI (E (e)->enemy.ofs () == p);
	if (t0)
	{
		t1 = E (e)->think.num () == thought;
	}
	qc::MG_TestCheck (float (QF (t0) && t1), qstr::repeated_target_use_cannot_corrupt);
	// e.MG_deferred = FALSE;
	Ent (e).set (&qfields::MG_deferred, 0.0f);
	// float kills = killed_monsters; e.health = 1;
	kills = G->killed_monsters;
	Ent (e).set (&qfields::health, 1.0f);
	// Killed(e, p);
	qc::Killed (Ent (e), Ent (p));
	// MG_TestCheck(killed_monsters == kills + 1, "activated monster death counts once");
	qc::MG_TestCheck (float (G->killed_monsters == (kills + 1.0f)), qstr::activated_monster_death_counts_once);
	// remove(e);
	bi::remove (Ent (e));
	// e = spawn(); self = e; e.classname = "monster_army"; e.spawnflags = 4;
	e = bi::spawn ().ofs ();
	G->self = Ent (e);
	Ent (e).set (&qfields::classname, qstr::monster_army);
	Ent (e).set (&qfields::spawnflags, 4.0f);
	// setorigin(e, p.origin + '128 0 32'); monster_army();
	bi::setorigin (Ent (e), E (p)->origin + glm::vec3 (128.0f, 0.0f, 32.0f));
	qc::monster_army ();
	// MG_MonsterKillDeferred(e, p);
	qc::MG_MonsterKillDeferred (Ent (e), Ent (p));
	// MG_TestCheck(killed_monsters == kills + 2, "deferred killtarget counts once");
	qc::MG_TestCheck (float (G->killed_monsters == (kills + 2.0f)), qstr::deferred_killtarget_counts_once);
	// e = spawn(); self = e; e.spawnflags = 32768;
	e = bi::spawn ().ofs ();
	G->self = Ent (e);
	Ent (e).set (&qfields::spawnflags, 32768.0f);
	// float before = total_monsters; monster_army();
	before = G->total_monsters;
	qc::monster_army ();
	// MG_TestCheck(total_monsters == before, "solo coop-only monster inhibited without affecting count");
	qc::MG_TestCheck (float (G->total_monsters == before), qstr::solo_coop_only_monster_inhibited_without);
	// e = spawn(); self = e; e.classname = "monster_ogre_marksman";
	e = bi::spawn ().ofs ();
	G->self = Ent (e);
	Ent (e).set (&qfields::classname, qstr::monster_ogre_marksman);
	// setorigin(e, p.origin + '256 0 32'); monster_ogre_marksman();
	bi::setorigin (Ent (e), E (p)->origin + glm::vec3 (256.0f, 0.0f, 32.0f));
	qc::monster_ogre_marksman (game::self ());
	// MG_TestCheck(e.wad == "progs/ogre.mdl", "official marksman uses authored ogre without Honey crown"); remove(e);
	qc::MG_TestCheck (float (QCPP_SEQ (E (e)->wad, qstr::progs_ogre_mdl)), qstr::official_marksman_uses_authored_ogre);
	bi::remove (Ent (e));
	// e = spawn(); self = e; e.classname = "monster_knight"; e.spawnflags = 2;
	e = bi::spawn ().ofs ();
	G->self = Ent (e);
	Ent (e).set (&qfields::classname, qstr::monster_knight);
	Ent (e).set (&qfields::spawnflags, 2.0f);
	// setorigin(e, p.origin + '256 0 32'); vr_agr_hold = vr_agr_hold + 1; monster_knight(); vr_agr_hold = vr_agr_hold - 1; // (the stock knight's statue code)
	bi::setorigin (Ent (e), E (p)->origin + glm::vec3 (256.0f, 0.0f, 32.0f));
	G->vr_agr_hold = G->vr_agr_hold + 1.0f;
	qc::monster_knight ();
	G->vr_agr_hold = G->vr_agr_hold - 1.0f;
	// MG_TestCheck(e.health == 75 && e.skin == 0, "official monster flags do not enable Rogue statue"); remove(e);
	t0 = QI (E (e)->health == 75.0f);
	if (t0)
	{
		t1 = E (e)->skin == 0.0f;
	}
	qc::MG_TestCheck (float (QF (t0) && t1), qstr::official_monster_flags_do_not_enable);
	bi::remove (Ent (e));
	// e = spawn(); self = e; e.classname = "monster_army"; e.spawnflags = 4096;
	e = bi::spawn ().ofs ();
	G->self = Ent (e);
	Ent (e).set (&qfields::classname, qstr::monster_army);
	Ent (e).set (&qfields::spawnflags, 4096.0f);
	// entity path = spawn(); path.classname = "path_corner"; path.targetname = "mg_activation_path";
	path = bi::spawn ().ofs ();
	Ent (path).set (&qfields::classname, qstr::path_corner);
	Ent (path).set (&qfields::targetname, qstr::mg_activation_path);
	// setorigin(path, p.origin + '256 0 32'); e.target = path.targetname;
	bi::setorigin (Ent (path), E (p)->origin + glm::vec3 (256.0f, 0.0f, 32.0f));
	t1 = QF (QCPP_ADDRESS (e, fld::target, 148014));
	QCPP_STOREP (QI (t1), E (path)->targetname);
	// setorigin(e, p.origin + '128 0 32'); monster_army(); walkmonster_start_go();
	bi::setorigin (Ent (e), E (p)->origin + glm::vec3 (128.0f, 0.0f, 32.0f));
	qc::monster_army ();
	qc::walkmonster_start_go ();
	// MG_TestCheck(e.use == MG_MonsterBeginWalking && e.movetarget == path, "waitwalk retains authored path and waits for use");
	t0 = QI (E (e)->use == G->MG_MonsterBeginWalking);
	if (t0)
	{
		t1 = E (e)->movetarget.ofs () == path;
	}
	qc::MG_TestCheck (float (QF (t0) && t1), qstr::waitwalk_retains_authored_path_and_waits);
	// MG_MonsterBeginWalking();
	qc::MG_MonsterBeginWalking ();
	// MG_TestCheck(e.use == monster_use && !e.pausetime, "waitwalk use resumes authored walking"); remove(e); remove(path);
	t0 = QI (E (e)->use == G->monster_use);
	if (t0)
	{
		t1 = !E (e)->pausetime;
	}
	qc::MG_TestCheck (float (QF (t0) && t1), qstr::waitwalk_use_resumes_authored_walking);
	bi::remove (Ent (e));
	bi::remove (Ent (path));
	// float oldcoop = coop; coop = 1;
	oldcoop = G->coop;
	G->coop = 1.0f;
	// float prior = total_monsters;
	prior = G->total_monsters;
	// e = spawn(); self = e; e.spawnflags = 131072; monster_army();
	e = bi::spawn ().ofs ();
	G->self = Ent (e);
	Ent (e).set (&qfields::spawnflags, 131072.0f);
	qc::monster_army ();
	// MG_TestCheck(total_monsters == prior, "coop inhibition rejects not-in-coop monsters without counting");
	qc::MG_TestCheck (float (G->total_monsters == prior), qstr::coop_inhibition_rejects_not_in_coop);
	// entity a = spawn(); self = a; a.classname = "info_player_coop"; a.targetname = "mg_checkpoint_a"; info_player_coop();
	a = bi::spawn ().ofs ();
	G->self = Ent (a);
	Ent (a).set (&qfields::classname, qstr::info_player_coop);
	Ent (a).set (&qfields::targetname, qstr::mg_checkpoint_a);
	qc::info_player_coop (game::self ());
	// entity b = spawn(); self = b; b.classname = "info_player_coop"; b.targetname = "mg_checkpoint_b"; info_player_coop();
	b = bi::spawn ().ofs ();
	G->self = Ent (b);
	Ent (b).set (&qfields::classname, qstr::info_player_coop);
	Ent (b).set (&qfields::targetname, qstr::mg_checkpoint_b);
	qc::info_player_coop (game::self ());
	// e = spawn(); self = e; e.target = "mg_checkpoint_b"; MG_CoopActivate();
	e = bi::spawn ().ofs ();
	G->self = Ent (e);
	Ent (e).set (&qfields::target, qstr::mg_checkpoint_b);
	qc::MG_CoopActivate (game::self ());
	// MG_TestCheck(a.state == 0 && b.state == 73, "checkpoint activation switches named spawn set");
	t0 = QI (E (a)->state == 0.0f);
	if (t0)
	{
		t1 = E (b)->state == 73.0f;
	}
	qc::MG_TestCheck (float (QF (t0) && t1), qstr::checkpoint_activation_switches_named);
	// entity previous = lastspawn; self = p;
	previous = G->lastspawn.ofs ();
	G->self = Ent (p);
	// MG_TestCheck(SelectSpawnPoint() == b, "coop respawn selects activated checkpoint");
	qc::MG_TestCheck (float (qc::SelectSpawnPoint (game::self ()).ofs () == b), qstr::coop_respawn_selects_activated);
	// lastspawn = previous; coop = oldcoop; remove(a); remove(b); remove(e);
	G->lastspawn = Ent (previous);
	G->coop = oldcoop;
	bi::remove (Ent (a));
	bi::remove (Ent (b));
	bi::remove (Ent (e));
	// MG_telefrag_victim = spawn(); self = MG_telefrag_victim;
	G->MG_telefrag_victim = Ent (bi::spawn ().ofs ());
	G->self = G->MG_telefrag_victim;
	// self.classname = "monster_army"; setorigin(self, p.origin + '128 0 32'); monster_army(); walkmonster_start_go();
	game::self ().set (&qfields::classname, qstr::monster_army);
	bi::setorigin (G->self, E (p)->origin + glm::vec3 (128.0f, 0.0f, 32.0f));
	qc::monster_army ();
	qc::walkmonster_start_go ();
	// MG_telefrag_monster = spawn(); self = MG_telefrag_monster;
	G->MG_telefrag_monster = Ent (bi::spawn ().ofs ());
	G->self = G->MG_telefrag_monster;
	// self.classname = "monster_army"; self.spawnflags = 4 | 16;
	game::self ().set (&qfields::classname, qstr::monster_army);
	game::self ().set (&qfields::spawnflags, 20.0f);
	// setorigin(self, MG_telefrag_victim.origin); monster_army(); activator = p; MG_MonsterActivate();
	bi::setorigin (G->self, E (G->MG_telefrag_victim)->origin);
	qc::monster_army ();
	G->activator = Ent (p);
	qc::MG_MonsterActivate (game::self ());
	// entity fog = nextent(world); float found = FALSE;
	fog = bi::nextent (G->world).ofs ();
	found = 0.0f;
	// while(fog) { if(fog.think == play_teleport && fog.origin == self.origin) found = TRUE; fog = nextent(fog); }
	for (;;)
	{
		frame.loop ();
		if (!fog)
			break;
		t0 = QI (E (fog)->think == G->play_teleport);
		if (t0)
		{
			t1 = qveq (E (fog)->origin, E (G->self)->origin);
		}
		if (QF (t0) && t1)
		{
			found = 1.0f;
		}
		fog = bi::nextent (Ent (fog)).ofs ();
	}
	// MG_TestCheck(found, "tfog flag emits authored teleport effect and sound helper");
	qc::MG_TestCheck (found, qstr::tfog_flag_emits_authored_teleport_effect);
	// entity finish = spawn(); finish.think = MG_ActivationTestFinish; finish.nextthink = time + 0.4;
	finish = bi::spawn ().ofs ();
	Ent (finish).set (&qfields::think, G->MG_ActivationTestFinish);
	Ent (finish).set (&qfields::nextthink, G->time + 0.400000006f);
	// self = oldself; activator = oldact;
	G->self = Ent (oldself);
	G->activator = Ent (oldact);
	// };
}

// vr_mg_activation_test.qc:78
void MG_ProgressTest (float request)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG_ProgressTest);
	float dormant, active, secret, t0, t1;
	int p, oldself, oldother, oldact, e, pickup, e_77508, e_77510, relay;
	// entity p = VR_Player();
	p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	// entity oldself = self;
	oldself = G->self.ofs ();
	// entity oldother = other;
	oldother = G->other.ofs ();
	// entity oldact = activator;
	oldact = G->activator.ofs ();
	// if(request == 4) {
	if (request == 4.0f)
	{
		// float dormant = 0; float active = 0;
		dormant = 0.0f;
		active = 0.0f;
		// entity e = nextent(world);
		e = bi::nextent (G->world).ofs ();
		// while(e) { if(e.MG_deferred) dormant++; else if((e.flags & FL_MONSTER) && e.health > 0) active++; e = nextent(e); }
		for (;;)
		{
			frame.loop ();
			if (!e)
				break;
			if (E (e)->MG_deferred != 0.0f)
			{
				dormant = dormant + 1.0f;
			}
			else
			{
				t0 = (float)((int)E (e)->flags & (int)qk::FL_MONSTER);
				t1 = t0 != 0.0f;
				if (QI (t1))
				{
					t1 = E (e)->health > 0.0f;
				}
				if (t0 && t1)
				{
					active = active + 1.0f;
				}
			}
			e = bi::nextent (Ent (e)).ofs ();
		}
		// dprint(sprintf("mgprogresstest: map %s total %g active %g deferred %g kills %g health %g max %g\n",mapname,total_monsters,active,dormant,killed_monsters,p.healt
		bi::dprint (bi::sprintf (qstr::mgprogresstest_map_s_total_g_active,
		                         G->mapname,
		                         G->total_monsters,
		                         active,
		                         dormant,
		                         G->killed_monsters,
		                         E (p)->health,
		                         E (p)->max_health));
		// dprint(sprintf("mgprogresstest: shells %g hands %g %g clips %g %g ids %g\n",p.ammo_shells,p.weapon,p.weapon2,p.weaponinst.wi_clip,p.weaponinst2.wi_clip,p.weapon
		bi::dprint (bi::sprintf (qstr::mgprogresstest_shells_g_hands_g_g,
		                         E (p)->ammo_shells,
		                         E (p)->weapon,
		                         E (p)->weapon2,
		                         E (E (p)->weaponinst)->wi_clip,
		                         E (E (p)->weaponinst2)->wi_clip,
		                         E (E (p)->weaponinst)->wi_uid));
		// dprint(sprintf("mgprogresstest: offid %g holster %g clip %g id %g flags %g\n",p.weaponinst2.wi_uid,p.holsterweapon0,p.holsterweaponinst0.wi_clip,p.holsterweapon
		bi::dprint (bi::sprintf (qstr::mgprogresstest_offid_g_holster_g_clip,
		                         E (E (p)->weaponinst2)->wi_uid,
		                         E (p)->holsterweapon0,
		                         E (E (p)->holsterweaponinst0)->wi_clip,
		                         E (E (p)->holsterweaponinst0)->wi_uid,
		                         G->serverflags));
		// } else if(request == 11 || request == 12) {
	}
	else if ((request == 11.0f) || (request == 12.0f))
	{
		// p.health = 40;
		Ent (p).set (&qfields::health, 40.0f);
		// entity pickup = spawn(); self = pickup; other = p;
		pickup = bi::spawn ().ofs ();
		G->self = Ent (pickup);
		G->other = Ent (p);
		// item_health(); health_touch();
		qc::item_health (game::self ());
		qc::health_touch ();
		// dprint(sprintf("mghealthtest: ordinary health %g max %g\n", p.health, p.max_health));
		bi::dprint (bi::sprintf (qstr::mghealthtest_ordinary_health_g_max_g, E (p)->health, E (p)->max_health));
		// remove(pickup);
		bi::remove (Ent (pickup));
		// if(request == 12) {
		if (request == 12.0f)
		{
			// pickup = spawn(); self = pickup; other = p; pickup.spawnflags = H_MEGA;
			pickup = bi::spawn ().ofs ();
			G->self = Ent (pickup);
			G->other = Ent (p);
			Ent (pickup).set (&qfields::spawnflags, qk::H_MEGA);
			// item_health(); health_touch();
			qc::item_health (game::self ());
			qc::health_touch ();
			// dprint(sprintf("mghealthtest: mega health %g max %g\n", p.health, p.max_health));
			bi::dprint (bi::sprintf (qstr::mghealthtest_mega_health_g_max_g, E (p)->health, E (p)->max_health));
		}
		// } else if(request == 8) {
	}
	else if (request == 8.0f)
	{
		// p.health = 73; p.ammo_shells = 42; p.ammo_nails = 67;
		Ent (p).set (&qfields::health, 73.0f);
		Ent (p).set (&qfields::ammo_shells, 42.0f);
		Ent (p).set (&qfields::ammo_nails, 67.0f);
		// p.weapon = WID_SHOTGUN; p.weapon2 = WID_NAILGUN;
		Ent (p).set (&qfields::weapon, 4.0f);
		Ent (p).set (&qfields::weapon2, 6.0f);
		// p.weaponflags = p.weaponflags2 = 0;
		Ent (p).set (&qfields::weaponflags2, 0.0f);
		Ent (p).set (&qfields::weaponflags, 0.0f);
		// p.weaponinst = WeaponInst_Carried(WID_SHOTGUN, 3, 0);
		Ent (p).set (&qfields::weaponinst, qc::WeaponInst_Carried (4.0f, 3.0f, 0.0f));
		// p.weaponinst2 = WeaponInst_Carried(WID_NAILGUN, 7, 0);
		Ent (p).set (&qfields::weaponinst2, qc::WeaponInst_Carried (6.0f, 7.0f, 0.0f));
		// p.holsterweapon0 = WID_SUPER_SHOTGUN; p.holsterweaponflags0 = 0;
		Ent (p).set (&qfields::holsterweapon0, 5.0f);
		Ent (p).set (&qfields::holsterweaponflags0, 0.0f);
		// p.holsterweaponinst0 = WeaponInst_Carried(WID_SUPER_SHOTGUN, 2, 0);
		Ent (p).set (&qfields::holsterweaponinst0, qc::WeaponInst_Carried (5.0f, 2.0f, 0.0f));
		// dprint("mgprogresstest: seeded independent hands/holster clips and health\n");
		bi::dprint (qstr::mgprogresstest_seeded_independent_hands);
		// } else if(request == 5 || request == 6) {
	}
	else
	{
		t1 = request == 6.0f;
		if ((request == 5.0f) || t1)
		{
			// entity e = find(world, classname, "trigger_changelevel");
			e_77508 = bi::find (G->world, fld::classname, qstr::trigger_changelevel).ofs ();
			// while(e) {
			for (;;)
			{
				frame.loop ();
				if (!e_77508)
					break;
				// float secret = e.map == "e5sm1" || e.map == "e5sm2";
				secret = QCPP_SEQ (E (e_77508)->map, qstr::e5sm1) || QCPP_SEQ (E (e_77508)->map, qstr::e5sm2);
				// if((request == 5 && !secret) || (request == 6 && secret)) break;
				t1 = !secret;
				t0 = (request == 5.0f) && t1;
				if (!QI (t0))
				{
					t1 = (request == 6.0f) && secret;
				}
				if (t0 || t1)
				{
					break;
				}
				// e = find(e, classname, "trigger_changelevel");
				e_77508 = bi::find (Ent (e_77508), fld::classname, qstr::trigger_changelevel).ofs ();
			}
			// }
			// if(e) { self = e; other = activator = p; changelevel_touch(); dprint(sprintf("mgprogresstest: exit %s -> %s text %s\n", mapname, nextmap, MG_intermissiontext));
			if (e_77508)
			{
				G->self = Ent (e_77508);
				G->activator = Ent (p);
				G->other = Ent (p);
				qc::changelevel_touch ();
				bi::dprint (
				    bi::sprintf (qstr::mgprogresstest_exit_s_s_text_s, G->mapname, G->nextmap, G->MG_intermissiontext));
			}
			// } else if(request == 9) {
		}
		else
		{
			t0 = request == 9.0f;
			if (QI (t0))
			{
				// entity e = nextent(world);
				e_77510 = bi::nextent (G->world).ofs ();
				// while(e && (!e.MG_deferred || e.targetname == "")) e = nextent(e);
				for (;;)
				{
					frame.loop ();
					if (e_77510)
					{
						t0 = !E (e_77510)->MG_deferred;
						if (!QI (t0))
						{
							t1 = QCPP_SEQ (E (e_77510)->targetname, qstr::empty);
						}
						t0 = t0 || t1;
					}
					t0 = QF (e_77510) && t0;
					if (!QI (t0))
						break;
					e_77510 = bi::nextent (Ent (e_77510)).ofs ();
				}
				// if(e) {
				if (e_77510)
				{
					// entity relay = spawn(); self = relay; relay.target = e.targetname; activator = p;
					relay = bi::spawn ().ofs ();
					G->self = Ent (relay);
					Ent (relay).set (&qfields::target, E (e_77510)->targetname);
					G->activator = Ent (p);
					// SUB_UseTargets(); dprint(sprintf("mgprogresstest: authored target relay %s activated %s\n", relay.target, e.classname)); remove(relay);
					qc::SUB_UseTargets ();
					bi::dprint (bi::sprintf (qstr::mgprogresstest_authored_target_relay_s,
					                         E (relay)->target.bits (),
					                         E (e_77510)->classname.bits ()));
					bi::remove (Ent (relay));
				}
				// } else if(request == 7 || request == 10) {
			}
			else if ((request == 7.0f) || (request == 10.0f))
			{
				// self = p; if(intermission_running) ExitIntermission();
				G->self = Ent (p);
				if (G->intermission_running != 0.0f)
				{
					qc::ExitIntermission ();
				}
				// dprint(sprintf("mgprogresstest: intermission %g next %s\n", intermission_running, nextmap));
				bi::dprint (
				    bi::sprintf (qstr::mgprogresstest_intermission_g_next_s_nl, G->intermission_running, G->nextmap));
				// if(request == 10) localcmd("exec mgactivation_after.cfg\n");
				if (request == 10.0f)
				{
					bi::localcmd (qstr::exec_mgactivation_after_cfg_nl);
				}
				// self = oldself; other = oldother; activator = oldact;
			}
		}
	}
	G->self = Ent (oldself);
	G->other = Ent (oldother);
	G->activator = Ent (oldact);
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void MG_ActivationTestFinish ()
{
	float* const qg = qcvm->globals;
	qc::MG_ActivationTestFinish (game::self ());
	QCPP_DONEG ();
}
void MG_ActivationTest ()
{
	float* const qg = qcvm->globals;
	qc::MG_ActivationTest ();
	QCPP_DONEG ();
}
void MG_ProgressTest ()
{
	float* const qg = qcvm->globals;
	qc::MG_ProgressTest (F (OFS_PARM0));
	QCPP_DONEG ();
}
} // namespace qct

#endif // QVR_TESTS
