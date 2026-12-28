// vr_meleeonly_bot_test.cpp -- the game code of QuakeC's vr_meleeonly_bot_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/vr.h"
#include "decls/frikbot.h"
#include "decls/vr_ad.h"
#include "gview/vr_meleeonly_bot_test.h"
#include "game_fields.h"
#include "game_ent.h"
#include "vr/vr_weapon_ids.h"

#ifdef QVR_TESTS

namespace
{
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_MeleeOnlyBotTest_Run = 9639;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm a_box_of_shells_is_no {64262}; // "a box of shells is no goal"
constexpr game::StrImm a_client_slot_free_for_a {64256}; // "a client slot free for a bot (maxplayers 2 or more)"
constexpr game::StrImm a_grunt_in_reach_it_swings {64266}; // "a grunt in reach: it swings the dagger"
constexpr game::StrImm a_grunt_spawned_ahead_of_the {64265}; // "a grunt spawned ahead of the bot"
constexpr game::StrImm a_map_s_shotgun_pickup_is {64261}; // "a map's shotgun pickup is no goal"
constexpr game::StrImm a_thrown_axe_near_it_snatched {64264}; // "a thrown axe near it: snatched"
constexpr game::StrImm a_thrown_burst_rifle_near_it {64263}; // "a thrown burst rifle near it: not snatched"
constexpr game::StrImm given_a_shotgun_and_a_rocket {64260}; // "given a shotgun and a rocket launcher, it keeps the dagger"
constexpr game::StrImm meleeonlybots {64255}; // "meleeonlybots"
constexpr game::StrImm meleeonlybots_grunt_health_g_takedamage {
    64267}; // "meleeonlybots: grunt health %g takedamage %g visible %g d..."
constexpr game::StrImm n0 {53525}; // "0"
constexpr game::StrImm n1 {54853}; // "1"
constexpr game::StrImm off_a_map_s_shotgun_pickup {64269}; // "off: a map's shotgun pickup is a goal"
constexpr game::StrImm off_it_picks_the_rocket_launcher {64268}; // "off: it picks the rocket launcher"
constexpr game::StrImm the_bot_draws_its_dagger {64259}; // "the bot draws its dagger"
constexpr game::StrImm the_bot_starts_with_no_gun {64258}; // "the bot starts with no gun"
constexpr game::StrImm the_bot_starts_with_the_run {64257}; // "the bot starts with the run's dagger"
constexpr game::StrImm vr_run_meleeonly {53060}; // "vr_run_meleeonly"
constexpr game::StrImm vr_run_startmelee {53065}; // "vr_run_startmelee"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// vr_meleeonly_bot_test.qc:11
void VR_MeleeOnlyBotTest_Run ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_MeleeOnlyBotTest_Run);
	int pl = G->self.ofs ();
	qc::VR_Test_BeginFlags (qstr::meleeonlybots, qk::VR_TEST_LOUD);
	float was = qbi::cvar_hget (G->cvarh_vr_run_meleeonly);
	float wasMelee = qbi::cvar_hget (G->cvarh_vr_run_startmelee);
	bi::cvar_set (qstr::vr_run_meleeonly, qstr::n1);
	bi::cvar_set (qstr::vr_run_startmelee, Str (QI (bi::ftos (qk::RUN_SM_DAGGER).bits ())));
	float f = qc::ClientNextAvailable ();
	qc::VR_Test_Check (float (f != -1.0f), qstr::a_client_slot_free_for_a);
	if (f == -1.0f)
	{
		bi::cvar_set (qstr::vr_run_meleeonly, Str (QI (bi::ftos (was).bits ())));
		bi::cvar_set (qstr::vr_run_startmelee, Str (QI (bi::ftos (wasMelee).bits ())));
		qc::VR_Test_Verdict ();
		return;
	}
	qc::BotConnect (0.0f, 0.0f, 1.0f);
	int bot = qc::GetClientEntity (f).ofs ();
	G->self = Ent (bot);
	qc::VR_Test_Check (float ((E (bot)->holsterweapon2 == WID_SWORD) &&
	                          (qc::VR_ADMelee_Kind (E (bot)->holsterweaponflags2) == qk::VR_SWORDKIND_DAGGER)),
	                   qstr::the_bot_starts_with_the_run);
	qc::VR_Test_Check (float (!(float)((int)E (bot)->items & (int)qk::IT_SHOTGUN) && (E (bot)->holsterweapon3 == WID_FIST)),
	                   qstr::the_bot_starts_with_no_gun);
	qc::bot_weapon_switch (game::self (), -1.0f);
	qc::VR_Test_Check (float ((E (bot)->weapon == WID_SWORD) &&
	                          (qc::VR_ADMelee_Kind (E (bot)->weaponflags) == qk::VR_SWORDKIND_DAGGER)),
	                   qstr::the_bot_draws_its_dagger);
	qc::VR_WeaponUtil_EntAddWeapon (Ent (bot), WID_SHOTGUN);
	qc::VR_WeaponUtil_EntAddWeapon (Ent (bot), WID_ROCKET_LAUNCHER);
	Ent (bot).set (&qfields::ammo_shells, 25.0f);
	Ent (bot).set (&qfields::ammo_rockets, 10.0f);
	qc::VR_Test_Check (float ((qc::bot_pick_weapon (game::self (), -1.0f) == WID_SWORD) &&
	                          (qc::bot_pick_weapon (game::self (), 300.0f) == WID_SWORD) &&
	                          (qc::bot_pick_weapon (game::self (), 40.0f) == WID_SWORD)),
	                   qstr::given_a_shotgun_and_a_rocket);
	int e = qc::VR_MOT_Make (Ent (bot), 1.0f).ofs ();
	qc::VR_Test_Check (float ((e != G->world.ofs ()) && (qc::priority_for_thing (Ent (e)) == 0.0f)),
	                   qstr::a_map_s_shotgun_pickup_is);
	if (e != G->world.ofs ())
	{
		bi::remove (Ent (e));
	}
	e = qc::VR_MOT_Make (Ent (bot), 3.0f).ofs ();
	qc::VR_Test_Check (float ((e != G->world.ofs ()) && (qc::priority_for_thing (Ent (e)) == 0.0f)),
	                   qstr::a_box_of_shells_is_no);
	if (e != G->world.ofs ())
	{
		bi::remove (Ent (e));
	}
	e = qc::VR_MOT_Make (Ent (bot), 0.0f).ofs ();
	float pr = qc::priority_for_thing (Ent (e));
	qc::VR_Test_Check (float ((pr == 0.0f) && QCPP_SNE (E (e)->model, G->string_null) && (E (bot)->weapon != WID_GRUNTGUN)),
	                   qstr::a_thrown_burst_rifle_near_it);
	if (QI (QCPP_SNE (E (e)->model, G->string_null)))
	{
		bi::remove (Ent (e));
	}
	e = qc::VR_MOT_Make (Ent (bot), 4.0f).ofs ();
	pr = qc::priority_for_thing (Ent (e));
	qc::VR_Test_Check (float (QCPP_SEQ (E (e)->model, G->string_null) || (E (bot)->weapon == WID_AXE)),
	                   qstr::a_thrown_axe_near_it_snatched);
	if (QI (QCPP_SNE (E (e)->model, G->string_null)))
	{
		bi::remove (Ent (e));
	}
	qc::bot_weapon_switch (game::self (), -1.0f);
	bi::makevectors (E (bot)->v_angle.y * glm::vec3 (0.0f, 1.0f, 0.0f));
	glm::vec3 v0 = E (bot)->origin + (G->v_forward * 48.0f);
	int g_ = qc::VR_Test_Spawn (Ent (bot), 0.0f, v0, bi::anglemod (E (bot)->v_angle.y + 180.0f)).ofs ();
	qc::VR_Test_Check (float (g_ != G->world.ofs ()), qstr::a_grunt_spawned_ahead_of_the);
	if (g_ != G->world.ofs ())
	{
		if ((!E (g_)->takedamage) && E (g_)->think.bits ())
		{
			G->self = Ent (g_);
			// (its start now, not a frame later: it takes damage from then on)
			QCALLD (E (g_)->think);
			G->self = Ent (bot);
		}
		glm::vec3 a = bi::vectoangles (E (g_)->origin - E (bot)->origin);
		a.x = 0.0f;
		Ent (bot).set (&qfields::b_angle, a);
		Ent (bot).set (&qfields::v_angle, a);
		Ent (bot).set (&qfields::angles, a);
		Ent (bot).set (&qfields::enemy, Ent (g_));
		Ent (bot).set (&qfields::button0, 0.0f);
		Ent (bot).set (&qfields::vr_botreact_of, Ent (g_));
		Ent (bot).set (&qfields::vr_botreact_seen, G->time);
		Ent (bot).set (&qfields::vr_botreact_at, 0.0f);
		Ent (bot).set (&qfields::vr_botburst_until, 0.0f);
		qc::bot_fight_style ();
		qc::VR_Test_Check (float (E (bot)->button0 && (E (bot)->weapon == WID_SWORD)), qstr::a_grunt_in_reach_it_swings);
		if (!QI (E (bot)->button0))
		{
			float t0 = qc::fisible (game::self (), Ent (g_));
			QSETV (OFS_RETURN, qc::realorigin (Ent (g_)));
			float t92 = qbi::vlen (QV (OFS_RETURN) - E (bot)->origin);
			bi::bprint (bi::sprintf (qstr::meleeonlybots_grunt_health_g_takedamage,
			                         E (g_)->health,
			                         E (g_)->takedamage,
			                         t0,
			                         t92,
			                         E (bot)->weapon,
			                         float (E (bot)->enemy.ofs () == g_)));
		}
		Ent (bot).set (&qfields::enemy, G->world);
		bi::remove (Ent (g_));
	}
	bi::cvar_set (qstr::vr_run_meleeonly, qstr::n0);
	qc::VR_Test_Check (float (qc::bot_pick_weapon (game::self (), -1.0f) == WID_ROCKET_LAUNCHER),
	                   qstr::off_it_picks_the_rocket_launcher);
	e = qc::VR_MOT_Make (Ent (bot), 1.0f).ofs ();
	qc::VR_Test_Check (float ((e != G->world.ofs ()) && (qc::priority_for_thing (Ent (e)) > 0.0f)),
	                   qstr::off_a_map_s_shotgun_pickup);
	if (e != G->world.ofs ())
	{
		bi::remove (Ent (e));
	}
	G->self = Ent (pl);
	bi::cvar_set (qstr::vr_run_meleeonly, Str (QI (bi::ftos (was).bits ())));
	bi::cvar_set (qstr::vr_run_startmelee, Str (QI (bi::ftos (wasMelee).bits ())));
	qc::VR_Test_Verdict ();
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).

#endif // QVR_TESTS
