// vr_mg_world_test.cpp -- the game code of QuakeC's vr_mg_world_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/vr_mg.h"
#include "decls/combat.h"
#include "decls/vr.h"
#include "decls/weapons.h"
#include "gview/vr_mg_world_test.h"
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
constexpr int fog_info_entity = 1969;
constexpr int target = 90;
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int MG_TestCheck = 4711;
constexpr int MG_TestTarget = 4712;
constexpr int MG_TestFinish = 4713;
constexpr int MG_TestFrame = 4714;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm authored_body_touch_damages_once {61369}; // "authored body touch damages once"
constexpr game::StrImm barrel_ceases_blocking_after_its_delayed {61331}; // "barrel ceases blocking after its delayed explosion"
constexpr game::StrImm barrel_fires_its_target_once {61330}; // "barrel fires its target once"
constexpr game::StrImm barrel_starts_delayed_detonation {61375}; // "barrel starts delayed detonation"
constexpr game::StrImm bob_cosine_second_amplitude {61341}; // "bob cosine second amplitude"
constexpr game::StrImm bob_uses_authored_degrees {61337}; // "bob uses authored degrees"
constexpr game::StrImm breakable_brush_follows_vr_metal_impact {61373}; // "breakable brush follows VR metal impact path"
constexpr game::StrImm brush_impact_emits_no_blood {61374}; // "brush impact emits no blood"
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm fail {53507}; // "FAIL"
constexpr game::StrImm fog_interpolates_translated_brush_bounds {61361}; // "fog interpolates translated brush bounds"
constexpr game::StrImm func_explode {53698}; // "func_explode"
constexpr game::StrImm func_hurt {61364}; // "func_hurt"
constexpr game::StrImm hand_and_body_share_authored_damage {61370}; // "hand and body share authored damage cooldown"
constexpr game::StrImm hazard_damages_tracked_main_hand_outside {61366}; // "hazard damages tracked main hand outside body"
constexpr game::StrImm hazard_damages_tracked_off_hand_outside {61367}; // "hazard damages tracked off hand outside body"
constexpr game::StrImm hazard_spares_hands_outside_its_brush {61368}; // "hazard spares hands outside its brush hull"
constexpr game::StrImm mg_world_test_receiver {61372}; // "MG_world_test_receiver"
constexpr game::StrImm mgworldtest {61336}; // "mgworldtest"
constexpr game::StrImm mgworldtest_barrel_test_needs_e5m1_nl {61363}; // "mgworldtest: barrel test needs e5m1\n"
constexpr game::StrImm mgworldtest_hazard_health_2f_dmg_2f {61365}; // "mgworldtest: hazard health %.2f dmg %.2f next %.2f time %..."
constexpr game::StrImm mgworldtest_map_s_world_fog_6f {61335}; // "mgworldtest: map %s world fog %.6f %v; player fog %.6f %v\n"
constexpr game::StrImm mgworldtest_no_player_nl {61334}; // "mgworldtest: no player\n"
constexpr game::StrImm mgworldtest_s_s_nl {61329}; // "mgworldtest: %s %s\n"
constexpr game::StrImm mgworldtest_select_a_native_developer {61333}; // "mgworldtest: select a native developer campaign first\n"
constexpr game::StrImm n0 {53525}; // "0"
constexpr game::StrImm pass {53506}; // "PASS"
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm rotation_accelerates_on {61347}; // "rotation accelerates on"
constexpr game::StrImm rotation_and_negative_roll_normalization {61346}; // "rotation and negative roll normalization"
constexpr game::StrImm rotation_decelerates_off {61348}; // "rotation decelerates off"
constexpr game::StrImm spawnpoint_falls_back_to_authored_world {61362}; // "spawnpoint falls back to authored world fog"
constexpr game::StrImm target_retains_the_attacking_player_as {61332}; // "target retains the attacking player as activator"
constexpr game::StrImm toggled_hazard_off_stops_damage {61371}; // "toggled hazard off stops damage"
constexpr game::StrImm vr_mg_world_test {52684}; // "vr_mg_world_test"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// vr_mg_world_test.qc:8
void MG_TestCheck (float ok, game::Str label)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG_TestCheck);
	int ternary;
	// VR_Test_Count(ok);
	qc::VR_Test_Count (ok);
	// dprint(sprintf("mgworldtest: %s %s\n", ok ? "PASS" : "FAIL", label));
	if (ok != 0.0f)
	{
		ternary = qstr::pass.id ();
	}
	else
	{
		ternary = qstr::fail.id ();
	}
	bi::dprint (bi::sprintf (qstr::mgworldtest_s_s_nl, ternary, label));
	// };
}

// vr_mg_world_test.qc:12
void MG_TestTarget ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG_TestTarget);
	// void() MG_TestTarget = { MG_test_targets++; MG_test_actor = activator; };
	G->MG_test_targets = G->MG_test_targets + 1.0f;
	G->MG_test_actor = G->activator;
}

// vr_mg_world_test.qc:13
void MG_TestFinish (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG_TestFinish);
	float t1 = F (86274); // (read before written on a path: the VM's slot)
	float t0;
	// MG_TestCheck(MG_test_targets == 1, "barrel fires its target once");
	qc::MG_TestCheck (float (G->MG_test_targets == 1.0f), qstr::barrel_fires_its_target_once);
	// MG_TestCheck(!MG_test_barrel.MG_test_tag || MG_test_barrel.solid == SOLID_NOT,
	t0 = !E (G->MG_test_barrel)->MG_test_tag;
	if (!QI (t0))
	{
		t1 = E (G->MG_test_barrel)->solid == qk::SOLID_NOT;
	}
	// "barrel ceases blocking after its delayed explosion");
	qc::MG_TestCheck (float (t0 || t1), qstr::barrel_ceases_blocking_after_its_delayed);
	// MG_TestCheck(MG_test_actor.classname == "player", "target retains the attacking player as activator");
	qc::MG_TestCheck (float (QCPP_SEQ (E (G->MG_test_actor)->classname, qstr::player)),
	                  qstr::target_retains_the_attacking_player_as);
	// VR_Test_Verdict();
	qc::VR_Test_Verdict ();
	// remove(self);
	bi::remove (self);
	// };
}

// vr_mg_world_test.qc:21
void MG_TestFrame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG_TestFrame);
	float t1 = F (86274); // (read before written on a path: the VM's slot)
	float request, oldsolid, t0;
	int oself, oother, p, fog, e, barrel, hazard, player, receiver, projectile;
	glm::vec3 porigin;
	// float request = cvar_hget(cvarh_vr_mg_world_test);
	request = qbi::cvar_hget (G->cvarh_vr_mg_world_test);
	// if(!request) return;
	if (!QI (request))
	{
		return;
	}
	// cvar_set("vr_mg_world_test", "0");
	bi::cvar_set (qstr::vr_mg_world_test, qstr::n0);
	// if(!MG_WorldCampaign()) { dprint("mgworldtest: select a native developer campaign first\n"); return; }
	t0 = qc::MG_WorldCampaign ();
	if (!QI (t0))
	{
		bi::dprint (qstr::mgworldtest_select_a_native_developer);
		return;
	}
	// entity oself = self;
	oself = G->self.ofs ();
	// entity oother = other;
	oother = G->other.ofs ();
	// entity p = VR_Player();
	p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	// if(!p) { dprint("mgworldtest: no player\n"); return; }
	if (!p)
	{
		bi::dprint (qstr::mgworldtest_no_player_nl);
		return;
	}
	// entity fog = VR_Fog_InfoEntity(world);
	fog = qc::VR_Fog_InfoEntity (G->world, fld::fog_info_entity).ofs ();
	// mapname, fog.fog_density, fog.fog_color, p.fog_density, p.fog_color));
	bi::dprint (bi::sprintf (qstr::mgworldtest_map_s_world_fog_6f,
	                         G->mapname,
	                         E (fog)->fog_density,
	                         E (fog)->fog_color,
	                         E (p)->fog_density,
	                         E (p)->fog_color));
	// if(request == 1) return;
	if (request == 1.0f)
	{
		return;
	}
	// if(request == 3) { MG_ActivationTest(); return; }
	if (request == 3.0f)
	{
		qc::MG_ActivationTest ();
		return;
	}
	// if(request >= 4) { MG_ProgressTest(request); return; }
	if (request >= 4.0f)
	{
		qc::MG_ProgressTest (request);
		return;
	}
	// VR_Test_Begin("mgworldtest");
	qc::VR_Test_Begin (qstr::mgworldtest);
	// MG_test_targets = 0;
	G->MG_test_targets = 0.0f;
	// entity e = spawn();
	e = bi::spawn ().ofs ();
	// self = e;
	G->self = Ent (e);
	// e.dest = '0 0 64';
	Ent (e).set (&qfields::dest, glm::vec3 (0.0f, 0.0f, 64.0f));
	// MG_TestCheck(fabs((MG_func_bob_GetPositionForAngle(90) * '0 0 1') - 64) < 0.001, "bob uses authored degrees");
	t0 = qdot (qc::MG_func_bob_GetPositionForAngle (game::self (), 90.0f), glm::vec3 (0.0f, 0.0f, 1.0f));
	qc::MG_TestCheck (float (qbi::fabs (t0 - 64.0f) < 0.00100000005f), qstr::bob_uses_authored_degrees);
	// e.count = 0;
	Ent (e).set (&qfields::count, 0.0f);
	// e.dest2 = '32 0 0';
	Ent (e).set (&qfields::dest2, glm::vec3 (32.0f, 0.0f, 0.0f));
	// MG_TestCheck(fabs((MG_func_bob_GetPositionForAngle(0) * '1 0 0') - 32) < 0.001, "bob cosine second amplitude");
	t0 = qdot (qc::MG_func_bob_GetPositionForAngle (game::self (), 0.0f), glm::vec3 (1.0f, 0.0f, 0.0f));
	qc::MG_TestCheck (float (qbi::fabs (t0 - 32.0f) < 0.00100000005f), qstr::bob_cosine_second_amplitude);
	// e.angles = '0 0 -15';
	Ent (e).set (&qfields::angles, glm::vec3 (0.0f, 0.0f, -15.0f));
	// e.avelocity = '0 90 0';
	Ent (e).set (&qfields::avelocity, glm::vec3 (0.0f, 90.0f, 0.0f));
	// MG_rotate_object_continuously_tick(1);
	qc::MG_rotate_object_continuously_tick (game::self (), 1.0f);
	// MG_TestCheck(e.angles_y == 90 && e.angles_z == 345, "rotation and negative roll normalization");
	t0 = E (e)->angles.y == 90.0f;
	if (QI (t0))
	{
		t1 = E (e)->angles.z == 345.0f;
	}
	qc::MG_TestCheck (float (t0 && t1), qstr::rotation_and_negative_roll_normalization);
	// e.delay = 1;
	Ent (e).set (&qfields::delay, 1.0f);
	// e.distance = 1;
	Ent (e).set (&qfields::distance, 1.0f);
	// e.speed = 0;
	Ent (e).set (&qfields::speed, 0.0f);
	// e.state = RotateStateOff;
	Ent (e).set (&qfields::state, 0.0f);
	// e.MG_tick = MG_rotate_object_continuously_tick;
	Ent (e).set (&qfields::MG_tick, G->MG_rotate_object_continuously_tick);
	// MG_rotate_object_continuously_use();
	qc::MG_rotate_object_continuously_use (game::self ());
	// MG_rotate_object_tween_tick(1);
	qc::MG_rotate_object_tween_tick (1.0f);
	// MG_TestCheck(e.state == RotateStateOn && e.speed == 1, "rotation accelerates on");
	t0 = E (e)->state == 2.0f;
	if (QI (t0))
	{
		t1 = E (e)->speed == 1.0f;
	}
	qc::MG_TestCheck (float (t0 && t1), qstr::rotation_accelerates_on);
	// MG_rotate_object_continuously_use();
	qc::MG_rotate_object_continuously_use (game::self ());
	// MG_rotate_object_tween_tick(1);
	qc::MG_rotate_object_tween_tick (1.0f);
	// MG_TestCheck(e.state == RotateStateOff && !e.MG_registered, "rotation decelerates off");
	t0 = E (e)->state == 0.0f;
	if (QI (t0))
	{
		t1 = !E (e)->MG_registered;
	}
	qc::MG_TestCheck (float (t0 && t1), qstr::rotation_decelerates_off);
	// e.style = 0;
	Ent (e).set (&qfields::style, 0.0f);
	// e.mins = '-10 0 0';
	Ent (e).set (&qfields::mins, glm::vec3 (-10.0f, 0.0f, 0.0f));
	// e.size = '20 20 20';
	Ent (e).set (&qfields::size, glm::vec3 (20.0f, 20.0f, 20.0f));
	// e.origin = '100 0 0';
	Ent (e).set (&qfields::origin, glm::vec3 (100.0f, 0.0f, 0.0f));
	// vector porigin = p.origin;
	porigin = E (p)->origin;
	// p.origin = '95 0 0';
	Ent (p).set (&qfields::origin, glm::vec3 (95.0f, 0.0f, 0.0f));
	// MG_TestCheck(fabs(MG_trigger_fog_transition_touch_get_tween(p) - 0.25) < 0.001,
	// "fog interpolates translated brush bounds");
	qc::MG_TestCheck (float (qbi::fabs (qc::MG_trigger_fog_transition_touch_get_tween (game::self (), Ent (p)) - 0.25f) <
	                         0.00100000005f),
	                  qstr::fog_interpolates_translated_brush_bounds);
	// p.origin = porigin;
	Ent (p).set (&qfields::origin, porigin);
	// MG_TestCheck(p.MG_fog_valid && fabs(p.fog_density - fog.fog_density) < 0.001,
	t0 = E (p)->MG_fog_valid;
	t1 = t0 != 0.0f;
	if (QI (t1))
	{
		t1 = qbi::fabs (E (p)->fog_density - E (fog)->fog_density) < 0.00100000005f;
	}
	// "spawnpoint falls back to authored world fog");
	qc::MG_TestCheck (float (t0 && t1), qstr::spawnpoint_falls_back_to_authored_world);
	// remove(e);
	bi::remove (Ent (e));
	// MG_test_barrel = find(world, classname, "func_explode");
	G->MG_test_barrel = Ent (bi::find (G->world, fld::classname, qstr::func_explode).ofs ());
	// if(!MG_test_barrel) {
	if (!G->MG_test_barrel)
	{
		// VR_Test_Verdict();
		qc::VR_Test_Verdict ();
		// dprint("mgworldtest: barrel test needs e5m1\n");
		bi::dprint (qstr::mgworldtest_barrel_test_needs_e5m1_nl);
		// } else {
		// entity barrel = MG_test_barrel;
	}
	else
	{
		barrel = G->MG_test_barrel.ofs ();
		// float oldsolid = barrel.solid;
		oldsolid = E (barrel)->solid;
		// barrel.solid = SOLID_NOT;
		Ent (barrel).set (&qfields::solid, 0.0f);
		// entity hazard = spawn();
		hazard = bi::spawn ().ofs ();
		// self = hazard;
		G->self = Ent (hazard);
		// hazard.classname = "func_hurt";
		Ent (hazard).set (&qfields::classname, qstr::func_hurt);
		// hazard.model = barrel.model;
		Ent (hazard).set (&qfields::model, E (barrel)->model);
		// hazard.spawnflags = FUNC_HURT_START_ON;
		Ent (hazard).set (&qfields::spawnflags, qk::FUNC_HURT_START_ON);
		// func_hurt();
		qc::func_hurt (game::self ());
		// entity player = spawn();
		player = bi::spawn ().ofs ();
		// player.classname = "player";
		Ent (player).set (&qfields::classname, qstr::player);
		// player.ishuman = TRUE;
		Ent (player).set (&qfields::ishuman, 1.0f);
		// player.flags = FL_CLIENT;
		Ent (player).set (&qfields::flags, qk::FL_CLIENT);
		// player.vrbits0 = QVR_VRBITS0_HANDSTRACKED;
		Ent (player).set (&qfields::vrbits0, qk::QVR_VRBITS0_HANDSTRACKED);
		// player.health = 100;
		Ent (player).set (&qfields::health, 100.0f);
		// player.takedamage = DAMAGE_YES;
		Ent (player).set (&qfields::takedamage, qk::DAMAGE_YES);
		// player.origin = p.origin;
		Ent (player).set (&qfields::origin, E (p)->origin);
		// player.handpos = (hazard.absmin + hazard.absmax) * 0.5;
		Ent (player).set (&qfields::handpos, (E (hazard)->absmin + E (hazard)->absmax) * 0.5f);
		// player.offhandpos = p.origin;
		Ent (player).set (&qfields::offhandpos, E (p)->origin);
		// MG_func_hurt_tick(0.1);
		qc::MG_func_hurt_tick (0.100000001f);
		// dprint(sprintf("mgworldtest: hazard health %.2f dmg %.2f next %.2f time %.2f\n", player.health, hazard.dmg, hazard.attack_finished, time));
		bi::dprint (bi::sprintf (qstr::mgworldtest_hazard_health_2f_dmg_2f,
		                         E (player)->health,
		                         E (hazard)->dmg,
		                         E (hazard)->attack_finished,
		                         G->time));
		// MG_TestCheck(player.health == 90, "hazard damages tracked main hand outside body");
		qc::MG_TestCheck (float (E (player)->health == 90.0f), qstr::hazard_damages_tracked_main_hand_outside);
		// hazard.attack_finished = 0;
		Ent (hazard).set (&qfields::attack_finished, 0.0f);
		// player.offhandpos = player.handpos;
		Ent (player).set (&qfields::offhandpos, E (player)->handpos);
		// player.handpos = p.origin;
		Ent (player).set (&qfields::handpos, E (p)->origin);
		// MG_func_hurt_tick(0.1);
		qc::MG_func_hurt_tick (0.100000001f);
		// dprint(sprintf("mgworldtest: hazard health %.2f dmg %.2f next %.2f time %.2f\n", player.health, hazard.dmg, hazard.attack_finished, time));
		bi::dprint (bi::sprintf (qstr::mgworldtest_hazard_health_2f_dmg_2f,
		                         E (player)->health,
		                         E (hazard)->dmg,
		                         E (hazard)->attack_finished,
		                         G->time));
		// MG_TestCheck(player.health == 80, "hazard damages tracked off hand outside body");
		qc::MG_TestCheck (float (E (player)->health == 80.0f), qstr::hazard_damages_tracked_off_hand_outside);
		// hazard.attack_finished = 0;
		Ent (hazard).set (&qfields::attack_finished, 0.0f);
		// player.offhandpos = p.origin;
		Ent (player).set (&qfields::offhandpos, E (p)->origin);
		// MG_func_hurt_tick(0.1);
		qc::MG_func_hurt_tick (0.100000001f);
		// dprint(sprintf("mgworldtest: hazard health %.2f dmg %.2f next %.2f time %.2f\n", player.health, hazard.dmg, hazard.attack_finished, time));
		bi::dprint (bi::sprintf (qstr::mgworldtest_hazard_health_2f_dmg_2f,
		                         E (player)->health,
		                         E (hazard)->dmg,
		                         E (hazard)->attack_finished,
		                         G->time));
		// MG_TestCheck(player.health == 80, "hazard spares hands outside its brush hull");
		qc::MG_TestCheck (float (E (player)->health == 80.0f), qstr::hazard_spares_hands_outside_its_brush);
		// other = player;
		G->other = Ent (player);
		// MG_func_hurt_touch();
		qc::MG_func_hurt_touch ();
		// dprint(sprintf("mgworldtest: hazard health %.2f dmg %.2f next %.2f time %.2f\n", player.health, hazard.dmg, hazard.attack_finished, time));
		bi::dprint (bi::sprintf (qstr::mgworldtest_hazard_health_2f_dmg_2f,
		                         E (player)->health,
		                         E (hazard)->dmg,
		                         E (hazard)->attack_finished,
		                         G->time));
		// MG_TestCheck(player.health == 70, "authored body touch damages once");
		qc::MG_TestCheck (float (E (player)->health == 70.0f), qstr::authored_body_touch_damages_once);
		// MG_func_hurt_touch();
		qc::MG_func_hurt_touch ();
		// dprint(sprintf("mgworldtest: hazard health %.2f dmg %.2f next %.2f time %.2f\n", player.health, hazard.dmg, hazard.attack_finished, time));
		bi::dprint (bi::sprintf (qstr::mgworldtest_hazard_health_2f_dmg_2f,
		                         E (player)->health,
		                         E (hazard)->dmg,
		                         E (hazard)->attack_finished,
		                         G->time));
		// MG_TestCheck(player.health == 70, "hand and body share authored damage cooldown");
		qc::MG_TestCheck (float (E (player)->health == 70.0f), qstr::hand_and_body_share_authored_damage);
		// MG_func_hurt_use();
		qc::MG_func_hurt_use (game::self ());
		// hazard.attack_finished = 0;
		Ent (hazard).set (&qfields::attack_finished, 0.0f);
		// MG_func_hurt_touch();
		qc::MG_func_hurt_touch ();
		// dprint(sprintf("mgworldtest: hazard health %.2f dmg %.2f next %.2f time %.2f\n", player.health, hazard.dmg, hazard.attack_finished, time));
		bi::dprint (bi::sprintf (qstr::mgworldtest_hazard_health_2f_dmg_2f,
		                         E (player)->health,
		                         E (hazard)->dmg,
		                         E (hazard)->attack_finished,
		                         G->time));
		// MG_TestCheck(player.health == 70, "toggled hazard off stops damage");
		qc::MG_TestCheck (float (E (player)->health == 70.0f), qstr::toggled_hazard_off_stops_damage);
		// remove(player);
		bi::remove (Ent (player));
		// remove(hazard);
		bi::remove (Ent (hazard));
		// barrel.solid = oldsolid;
		Ent (barrel).set (&qfields::solid, oldsolid);
		// entity receiver = spawn();
		receiver = bi::spawn ().ofs ();
		// receiver.targetname = "MG_world_test_receiver";
		Ent (receiver).set (&qfields::targetname, qstr::mg_world_test_receiver);
		// receiver.use = MG_TestTarget;
		Ent (receiver).set (&qfields::use, G->MG_TestTarget);
		// MG_test_barrel.MG_test_tag = 1;
		G->MG_test_barrel.set (&qfields::MG_test_tag, 1.0f);
		// MG_test_barrel.target = receiver.targetname;
		t1 = QF (QCPP_ADDRESS (G->MG_test_barrel, fld::target, 344224));
		QCPP_STOREP (QI (t1), E (receiver)->targetname);
		// MG_test_barrel.killtarget = "";
		G->MG_test_barrel.set (&qfields::killtarget, qstr::empty);
		// MG_test_blood = vr_blood_sent;
		G->MG_test_blood = G->vr_blood_sent;
		// MG_TestCheck(VR_Hit_Metal(MG_test_barrel), "breakable brush follows VR metal impact path");
		qc::MG_TestCheck (qc::VR_Hit_Metal (G->MG_test_barrel), qstr::breakable_brush_follows_vr_metal_impact);
		// entity projectile = spawn();
		projectile = bi::spawn ().ofs ();
		// self = projectile;
		G->self = Ent (projectile);
		// other = MG_test_barrel;
		G->other = G->MG_test_barrel;
		// projectile.origin = (other.absmin + other.absmax) * 0.5;
		Ent (projectile).set (&qfields::origin, (E (G->other)->absmin + E (G->other)->absmax) * 0.5f);
		// spawn_touchblood(10);
		qc::spawn_touchblood (game::self (), 10.0f);
		// MG_TestCheck(vr_blood_sent == MG_test_blood, "brush impact emits no blood");
		qc::MG_TestCheck (float (G->vr_blood_sent == G->MG_test_blood), qstr::brush_impact_emits_no_blood);
		// remove(projectile);
		bi::remove (Ent (projectile));
		// self = p;
		G->self = Ent (p);
		// T_Damage(MG_test_barrel, p, p, 25);
		qc::T_Damage (G->MG_test_barrel, Ent (p), Ent (p), 25.0f);
		// MG_TestCheck(MG_test_barrel.takedamage == DAMAGE_NO && MG_test_barrel.nextthink > MG_test_barrel.ltime,
		t0 = E (G->MG_test_barrel)->takedamage == qk::DAMAGE_NO;
		if (QI (t0))
		{
			t1 = E (G->MG_test_barrel)->nextthink > E (G->MG_test_barrel)->ltime;
		}
		// "barrel starts delayed detonation");
		qc::MG_TestCheck (float (t0 && t1), qstr::barrel_starts_delayed_detonation);
		// e = spawn();
		e = bi::spawn ().ofs ();
		// e.think = MG_TestFinish;
		Ent (e).set (&qfields::think, G->MG_TestFinish);
		// e.nextthink = time + 0.5;
		Ent (e).set (&qfields::nextthink, G->time + 0.5f);
		// self = oself;
	}
	G->self = Ent (oself);
	// other = oother;
	G->other = Ent (oother);
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void MG_TestCheck ()
{
	float* const qg = qcvm->globals;
	qc::MG_TestCheck (F (OFS_PARM0), game::Str (I (OFS_PARM1)));
	QCPP_DONEG ();
}
void MG_TestTarget ()
{
	float* const qg = qcvm->globals;
	qc::MG_TestTarget ();
	QCPP_DONEG ();
}
void MG_TestFinish ()
{
	float* const qg = qcvm->globals;
	qc::MG_TestFinish (game::self ());
	QCPP_DONEG ();
}
void MG_TestFrame ()
{
	float* const qg = qcvm->globals;
	qc::MG_TestFrame ();
	QCPP_DONEG ();
}
} // namespace qct

#endif // QVR_TESTS
