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
namespace fld
{
constexpr int classname = 28;
constexpr int fog_info_entity = 1969;
constexpr int target = 90;
} // namespace fld
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int MG_TestCheck = 4711;
constexpr int MG_TestTarget = 4712;
constexpr int MG_TestFinish = 4713;
constexpr int MG_TestFrame = 4714;
constexpr int MG_rotate_object_continuously_tick = 1743;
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
	qc::VR_Test_Count (ok);
	if (ok != 0.0f)
	{
		ternary = qstr::pass.id ();
	}
	else
	{
		ternary = qstr::fail.id ();
	}
	bi::dprint (bi::sprintf (qstr::mgworldtest_s_s_nl, ternary, label));
}

// vr_mg_world_test.qc:12
void MG_TestTarget ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG_TestTarget);
	G->MG_test_targets = G->MG_test_targets + 1.0f;
	G->MG_test_actor = G->activator;
}

// vr_mg_world_test.qc:13
void MG_TestFinish (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG_TestFinish);
	qc::MG_TestCheck (float (G->MG_test_targets == 1.0f), qstr::barrel_fires_its_target_once);
	qc::MG_TestCheck (float (!E (G->MG_test_barrel)->MG_test_tag || (E (G->MG_test_barrel)->solid == qk::SOLID_NOT)),
	                  qstr::barrel_ceases_blocking_after_its_delayed);
	qc::MG_TestCheck (float (QCPP_SEQ (E (G->MG_test_actor)->classname, qstr::player)),
	                  qstr::target_retains_the_attacking_player_as);
	qc::VR_Test_Verdict ();
	bi::remove (self);
}

// vr_mg_world_test.qc:21
void MG_TestFrame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG_TestFrame);
	float request = qbi::cvar_hget (G->cvarh_vr_mg_world_test);
	if (!QI (request))
	{
		return;
	}
	bi::cvar_set (qstr::vr_mg_world_test, qstr::n0);
	if (!QI (qc::MG_WorldCampaign ()))
	{
		bi::dprint (qstr::mgworldtest_select_a_native_developer);
		return;
	}
	int oself = G->self.ofs ();
	int oother = G->other.ofs ();
	int p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	if (!p)
	{
		bi::dprint (qstr::mgworldtest_no_player_nl);
		return;
	}
	int fog = qc::VR_Fog_InfoEntity (G->world, fld::fog_info_entity).ofs ();
	bi::dprint (bi::sprintf (qstr::mgworldtest_map_s_world_fog_6f,
	                         G->mapname,
	                         E (fog)->fog_density,
	                         E (fog)->fog_color,
	                         E (p)->fog_density,
	                         E (p)->fog_color));
	if (request == 1.0f)
	{
		return;
	}
	if (request == 3.0f)
	{
		qc::MG_ActivationTest ();
		return;
	}
	if (request >= 4.0f)
	{
		qc::MG_ProgressTest (request);
		return;
	}
	qc::VR_Test_Begin (qstr::mgworldtest);
	G->MG_test_targets = 0.0f;
	int e = bi::spawn ().ofs ();
	G->self = Ent (e);
	Ent (e).set (&qfields::dest, glm::vec3 (0.0f, 0.0f, 64.0f));
	float t0 = qdot (qc::MG_func_bob_GetPositionForAngle (game::self (), 90.0f), glm::vec3 (0.0f, 0.0f, 1.0f));
	qc::MG_TestCheck (float (qbi::fabs (t0 - 64.0f) < 0.00100000005f), qstr::bob_uses_authored_degrees);
	Ent (e).set (&qfields::count, 0.0f);
	Ent (e).set (&qfields::dest2, glm::vec3 (32.0f, 0.0f, 0.0f));
	t0 = qdot (qc::MG_func_bob_GetPositionForAngle (game::self (), 0.0f), glm::vec3 (1.0f, 0.0f, 0.0f));
	qc::MG_TestCheck (float (qbi::fabs (t0 - 32.0f) < 0.00100000005f), qstr::bob_cosine_second_amplitude);
	Ent (e).set (&qfields::angles, glm::vec3 (0.0f, 0.0f, -15.0f));
	Ent (e).set (&qfields::avelocity, glm::vec3 (0.0f, 90.0f, 0.0f));
	qc::MG_rotate_object_continuously_tick (game::self (), 1.0f);
	qc::MG_TestCheck (float ((E (e)->angles.y == 90.0f) && (E (e)->angles.z == 345.0f)),
	                  qstr::rotation_and_negative_roll_normalization);
	Ent (e).set (&qfields::delay, 1.0f);
	Ent (e).set (&qfields::distance, 1.0f);
	Ent (e).set (&qfields::speed, 0.0f);
	Ent (e).set (&qfields::state, 0.0f);
	Ent (e).set (&qfields::MG_tick, game::Fn (fnum::MG_rotate_object_continuously_tick));
	qc::MG_rotate_object_continuously_use (game::self ());
	qc::MG_rotate_object_tween_tick (1.0f);
	qc::MG_TestCheck (float ((E (e)->state == 2.0f) && (E (e)->speed == 1.0f)), qstr::rotation_accelerates_on);
	qc::MG_rotate_object_continuously_use (game::self ());
	qc::MG_rotate_object_tween_tick (1.0f);
	qc::MG_TestCheck (float ((E (e)->state == 0.0f) && !E (e)->MG_registered), qstr::rotation_decelerates_off);
	Ent (e).set (&qfields::style, 0.0f);
	Ent (e).set (&qfields::mins, glm::vec3 (-10.0f, 0.0f, 0.0f));
	Ent (e).set (&qfields::size, glm::vec3 (20.0f, 20.0f, 20.0f));
	Ent (e).set (&qfields::origin, glm::vec3 (100.0f, 0.0f, 0.0f));
	glm::vec3 porigin = E (p)->origin;
	Ent (p).set (&qfields::origin, glm::vec3 (95.0f, 0.0f, 0.0f));
	qc::MG_TestCheck (float (qbi::fabs (qc::MG_trigger_fog_transition_touch_get_tween (game::self (), Ent (p)) - 0.25f) <
	                         0.00100000005f),
	                  qstr::fog_interpolates_translated_brush_bounds);
	Ent (p).set (&qfields::origin, porigin);
	qc::MG_TestCheck (float (E (p)->MG_fog_valid && (qbi::fabs (E (p)->fog_density - E (fog)->fog_density) < 0.00100000005f)),
	                  qstr::spawnpoint_falls_back_to_authored_world);
	bi::remove (Ent (e));
	G->MG_test_barrel = Ent (bi::find (G->world, fld::classname, qstr::func_explode).ofs ());
	if (!G->MG_test_barrel)
	{
		qc::VR_Test_Verdict ();
		bi::dprint (qstr::mgworldtest_barrel_test_needs_e5m1_nl);
	}
	else
	{
		int barrel = G->MG_test_barrel.ofs ();
		float oldsolid = E (barrel)->solid;
		Ent (barrel).set (&qfields::solid, qk::SOLID_NOT);
		int hazard = bi::spawn ().ofs ();
		G->self = Ent (hazard);
		Ent (hazard).set (&qfields::classname, qstr::func_hurt);
		Ent (hazard).set (&qfields::model, E (barrel)->model);
		Ent (hazard).set (&qfields::spawnflags, qk::FUNC_HURT_START_ON);
		qc::func_hurt (game::self ());
		int player = bi::spawn ().ofs ();
		Ent (player).set (&qfields::classname, qstr::player);
		Ent (player).set (&qfields::ishuman, 1.0f);
		Ent (player).set (&qfields::flags, qk::FL_CLIENT);
		Ent (player).set (&qfields::vrbits0, qk::QVR_VRBITS0_HANDSTRACKED);
		Ent (player).set (&qfields::health, 100.0f);
		Ent (player).set (&qfields::takedamage, qk::DAMAGE_YES);
		Ent (player).set (&qfields::origin, E (p)->origin);
		Ent (player).set (&qfields::handpos, (E (hazard)->absmin + E (hazard)->absmax) * 0.5f);
		Ent (player).set (&qfields::offhandpos, E (p)->origin);
		qc::MG_func_hurt_tick (0.100000001f);
		bi::dprint (bi::sprintf (qstr::mgworldtest_hazard_health_2f_dmg_2f,
		                         E (player)->health,
		                         E (hazard)->dmg,
		                         E (hazard)->attack_finished,
		                         G->time));
		qc::MG_TestCheck (float (E (player)->health == 90.0f), qstr::hazard_damages_tracked_main_hand_outside);
		Ent (hazard).set (&qfields::attack_finished, 0.0f);
		Ent (player).set (&qfields::offhandpos, E (player)->handpos);
		Ent (player).set (&qfields::handpos, E (p)->origin);
		qc::MG_func_hurt_tick (0.100000001f);
		bi::dprint (bi::sprintf (qstr::mgworldtest_hazard_health_2f_dmg_2f,
		                         E (player)->health,
		                         E (hazard)->dmg,
		                         E (hazard)->attack_finished,
		                         G->time));
		qc::MG_TestCheck (float (E (player)->health == 80.0f), qstr::hazard_damages_tracked_off_hand_outside);
		Ent (hazard).set (&qfields::attack_finished, 0.0f);
		Ent (player).set (&qfields::offhandpos, E (p)->origin);
		qc::MG_func_hurt_tick (0.100000001f);
		bi::dprint (bi::sprintf (qstr::mgworldtest_hazard_health_2f_dmg_2f,
		                         E (player)->health,
		                         E (hazard)->dmg,
		                         E (hazard)->attack_finished,
		                         G->time));
		qc::MG_TestCheck (float (E (player)->health == 80.0f), qstr::hazard_spares_hands_outside_its_brush);
		G->other = Ent (player);
		qc::MG_func_hurt_touch ();
		bi::dprint (bi::sprintf (qstr::mgworldtest_hazard_health_2f_dmg_2f,
		                         E (player)->health,
		                         E (hazard)->dmg,
		                         E (hazard)->attack_finished,
		                         G->time));
		qc::MG_TestCheck (float (E (player)->health == 70.0f), qstr::authored_body_touch_damages_once);
		qc::MG_func_hurt_touch ();
		bi::dprint (bi::sprintf (qstr::mgworldtest_hazard_health_2f_dmg_2f,
		                         E (player)->health,
		                         E (hazard)->dmg,
		                         E (hazard)->attack_finished,
		                         G->time));
		qc::MG_TestCheck (float (E (player)->health == 70.0f), qstr::hand_and_body_share_authored_damage);
		qc::MG_func_hurt_use (game::self ());
		Ent (hazard).set (&qfields::attack_finished, 0.0f);
		qc::MG_func_hurt_touch ();
		bi::dprint (bi::sprintf (qstr::mgworldtest_hazard_health_2f_dmg_2f,
		                         E (player)->health,
		                         E (hazard)->dmg,
		                         E (hazard)->attack_finished,
		                         G->time));
		qc::MG_TestCheck (float (E (player)->health == 70.0f), qstr::toggled_hazard_off_stops_damage);
		bi::remove (Ent (player));
		bi::remove (Ent (hazard));
		Ent (barrel).set (&qfields::solid, oldsolid);
		int receiver = bi::spawn ().ofs ();
		Ent (receiver).set (&qfields::targetname, qstr::mg_world_test_receiver);
		Ent (receiver).set (&qfields::use, game::Fn (fnum::MG_TestTarget));
		G->MG_test_barrel.set (&qfields::MG_test_tag, 1.0f);
		float t1 = QF (QCPP_ADDRESS (G->MG_test_barrel, fld::target, 344224));
		QCPP_STOREP (QI (t1), E (receiver)->targetname);
		G->MG_test_barrel.set (&qfields::killtarget, qstr::empty);
		G->MG_test_blood = G->vr_blood_sent;
		qc::MG_TestCheck (qc::VR_Hit_Metal (G->MG_test_barrel), qstr::breakable_brush_follows_vr_metal_impact);
		int projectile = bi::spawn ().ofs ();
		G->self = Ent (projectile);
		G->other = G->MG_test_barrel;
		Ent (projectile).set (&qfields::origin, (E (G->other)->absmin + E (G->other)->absmax) * 0.5f);
		qc::spawn_touchblood (game::self (), 10.0f);
		qc::MG_TestCheck (float (G->vr_blood_sent == G->MG_test_blood), qstr::brush_impact_emits_no_blood);
		bi::remove (Ent (projectile));
		G->self = Ent (p);
		qc::T_Damage (G->MG_test_barrel, Ent (p), Ent (p), 25.0f);
		qc::MG_TestCheck (float ((E (G->MG_test_barrel)->takedamage == qk::DAMAGE_NO) &&
		                         (E (G->MG_test_barrel)->nextthink > E (G->MG_test_barrel)->ltime)),
		                  qstr::barrel_starts_delayed_detonation);
		e = bi::spawn ().ofs ();
		Ent (e).set (&qfields::think, game::Fn (fnum::MG_TestFinish));
		Ent (e).set (&qfields::nextthink, G->time + 0.5f);
	}
	G->self = Ent (oself);
	G->other = Ent (oother);
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).

#endif // QVR_TESTS
