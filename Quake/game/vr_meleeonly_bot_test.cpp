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

#ifdef QVR_TESTS

namespace
{
namespace g
{
} // namespace g
namespace fld
{
} // namespace fld
namespace qb
{
} // namespace qb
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
	float t2 = F (86474); // (read before written on a path: the VM's slot)
	float was, wasMelee, f, pr, t0;
	int pl, bot, e, g_;
	glm::vec3 a, v0;
	// entity pl = self;
	pl = G->self.ofs ();
	// VR_Test_BeginFlags("meleeonlybots", VR_TEST_LOUD);
	qc::VR_Test_BeginFlags (qstr::meleeonlybots, qk::VR_TEST_LOUD);
	// float was = cvar_hget(cvarh_vr_run_meleeonly);
	was = qbi::cvar_hget (G->cvarh_vr_run_meleeonly);
	// float wasMelee = cvar_hget(cvarh_vr_run_startmelee);
	wasMelee = qbi::cvar_hget (G->cvarh_vr_run_startmelee);
	// cvar_set("vr_run_meleeonly", "1");
	bi::cvar_set (qstr::vr_run_meleeonly, qstr::n1);
	// cvar_set("vr_run_startmelee", ftos(RUN_SM_DAGGER));
	bi::cvar_set (qstr::vr_run_startmelee, Str (QI (bi::ftos (qk::RUN_SM_DAGGER).bits ())));
	// float f = ClientNextAvailable();
	f = qc::ClientNextAvailable ();
	// VR_Test_Check(f != -1, "a client slot free for a bot (maxplayers 2 or more)");
	qc::VR_Test_Check (float (f != -1.0f), qstr::a_client_slot_free_for_a);
	// if(f == -1)
	if (f == -1.0f)
	{
		// cvar_set("vr_run_meleeonly", ftos(was));
		bi::cvar_set (qstr::vr_run_meleeonly, Str (QI (bi::ftos (was).bits ())));
		// cvar_set("vr_run_startmelee", ftos(wasMelee));
		bi::cvar_set (qstr::vr_run_startmelee, Str (QI (bi::ftos (wasMelee).bits ())));
		// VR_Test_Verdict();
		qc::VR_Test_Verdict ();
		// return;
		return;
	}
	// BotConnect(0, 0, 1);
	qc::BotConnect (0.0f, 0.0f, 1.0f);
	// entity bot = GetClientEntity(f);
	bot = qc::GetClientEntity (f).ofs ();
	// self = bot;
	G->self = Ent (bot);
	// VR_Test_Check(bot.holsterweapon2 == WID_SWORD && VR_ADMelee_Kind(bot.holsterweaponflags2) == VR_SWORDKIND_DAGGER,
	t0 = E (bot)->holsterweapon2 == 13.0f;
	if (QI (t0))
	{
		F (OFS_RETURN) = qc::VR_ADMelee_Kind (E (bot)->holsterweaponflags2);
		t2 = F (OFS_RETURN) == qk::VR_SWORDKIND_DAGGER;
	}
	// "the bot starts with the run's dagger");
	qc::VR_Test_Check (float (t0 && t2), qstr::the_bot_starts_with_the_run);
	// VR_Test_Check(!(bot.items & IT_SHOTGUN) && bot.holsterweapon3 == WID_FIST, "the bot starts with no gun");
	t0 = !(float)((int)E (bot)->items & (int)qk::IT_SHOTGUN);
	if (QI (t0))
	{
		t2 = E (bot)->holsterweapon3 == 0.0f;
	}
	qc::VR_Test_Check (float (t0 && t2), qstr::the_bot_starts_with_no_gun);
	// bot_weapon_switch(-1);
	qc::bot_weapon_switch (game::self (), -1.0f);
	// VR_Test_Check(bot.weapon == WID_SWORD && VR_ADMelee_Kind(bot.weaponflags) == VR_SWORDKIND_DAGGER,
	t0 = E (bot)->weapon == 13.0f;
	if (QI (t0))
	{
		F (OFS_RETURN) = qc::VR_ADMelee_Kind (E (bot)->weaponflags);
		t2 = F (OFS_RETURN) == qk::VR_SWORDKIND_DAGGER;
	}
	// "the bot draws its dagger");
	qc::VR_Test_Check (float (t0 && t2), qstr::the_bot_draws_its_dagger);
	// VR_WeaponUtil_EntAddWeapon(bot, WID_SHOTGUN);
	qc::VR_WeaponUtil_EntAddWeapon (Ent (bot), 4.0f);
	// VR_WeaponUtil_EntAddWeapon(bot, WID_ROCKET_LAUNCHER);
	qc::VR_WeaponUtil_EntAddWeapon (Ent (bot), 10.0f);
	// bot.ammo_shells = 25;
	Ent (bot).set (&qfields::ammo_shells, 25.0f);
	// bot.ammo_rockets = 10;
	Ent (bot).set (&qfields::ammo_rockets, 10.0f);
	// VR_Test_Check(bot_pick_weapon(-1) == WID_SWORD && bot_pick_weapon(300) == WID_SWORD && bot_pick_weapon(40) == WID_SWORD,
	t0 = qc::bot_pick_weapon (game::self (), -1.0f) == 13.0f;
	if (QI (t0))
	{
		t2 = qc::bot_pick_weapon (game::self (), 300.0f) == 13.0f;
	}
	t0 = t0 && t2;
	if (QI (t0))
	{
		t2 = qc::bot_pick_weapon (game::self (), 40.0f) == 13.0f;
	}
	// "given a shotgun and a rocket launcher, it keeps the dagger");
	qc::VR_Test_Check (float (t0 && t2), qstr::given_a_shotgun_and_a_rocket);
	// entity e = VR_MOT_Make(bot, 1);
	e = qc::VR_MOT_Make (Ent (bot), 1.0f).ofs ();
	// VR_Test_Check(e != world && priority_for_thing(e) == 0, "a map's shotgun pickup is no goal");
	t0 = e != G->world.ofs ();
	if (QI (t0))
	{
		t2 = qc::priority_for_thing (Ent (e)) == 0.0f;
	}
	qc::VR_Test_Check (float (t0 && t2), qstr::a_map_s_shotgun_pickup_is);
	// if(e != world) { remove(e); }
	if (e != G->world.ofs ())
	{
		bi::remove (Ent (e));
	}
	// e = VR_MOT_Make(bot, 3);
	e = qc::VR_MOT_Make (Ent (bot), 3.0f).ofs ();
	// VR_Test_Check(e != world && priority_for_thing(e) == 0, "a box of shells is no goal");
	t0 = e != G->world.ofs ();
	if (QI (t0))
	{
		t2 = qc::priority_for_thing (Ent (e)) == 0.0f;
	}
	qc::VR_Test_Check (float (t0 && t2), qstr::a_box_of_shells_is_no);
	// if(e != world) { remove(e); }
	if (e != G->world.ofs ())
	{
		bi::remove (Ent (e));
	}
	// e = VR_MOT_Make(bot, 0);
	e = qc::VR_MOT_Make (Ent (bot), 0.0f).ofs ();
	// float pr = priority_for_thing(e);
	pr = qc::priority_for_thing (Ent (e));
	// VR_Test_Check(pr == 0 && e.model != string_null && bot.weapon != WID_GRUNTGUN, "a thrown burst rifle near it: not snatched");
	t0 = pr == 0.0f;
	if (QI (t0))
	{
		t2 = QCPP_SNE (E (e)->model, G->string_null);
	}
	t0 = t0 && t2;
	if (QI (t0))
	{
		t2 = E (bot)->weapon != 15.0f;
	}
	qc::VR_Test_Check (float (t0 && t2), qstr::a_thrown_burst_rifle_near_it);
	// if(e.model != string_null) { remove(e); }
	if (QI (QCPP_SNE (E (e)->model, G->string_null)))
	{
		bi::remove (Ent (e));
	}
	// e = VR_MOT_Make(bot, 4);
	e = qc::VR_MOT_Make (Ent (bot), 4.0f).ofs ();
	// pr = priority_for_thing(e);
	pr = qc::priority_for_thing (Ent (e));
	// VR_Test_Check(e.model == string_null || bot.weapon == WID_AXE, "a thrown axe near it: snatched");
	t0 = QCPP_SEQ (E (e)->model, G->string_null);
	if (!QI (t0))
	{
		t2 = E (bot)->weapon == 2.0f;
	}
	qc::VR_Test_Check (float (t0 || t2), qstr::a_thrown_axe_near_it_snatched);
	// if(e.model != string_null) { remove(e); }
	if (QI (QCPP_SNE (E (e)->model, G->string_null)))
	{
		bi::remove (Ent (e));
	}
	// bot_weapon_switch(-1);
	qc::bot_weapon_switch (game::self (), -1.0f);
	// makevectors(bot.v_angle_y * '0 1 0');
	bi::makevectors (E (bot)->v_angle.y * glm::vec3 (0.0f, 1.0f, 0.0f));
	// entity g = VR_Test_Spawn(bot, 0, bot.origin + v_forward * 48, anglemod(bot.v_angle_y + 180));
	v0 = E (bot)->origin + (G->v_forward * 48.0f);
	g_ = qc::VR_Test_Spawn (Ent (bot), 0.0f, v0, bi::anglemod (E (bot)->v_angle.y + 180.0f)).ofs ();
	// VR_Test_Check(g != world, "a grunt spawned ahead of the bot");
	qc::VR_Test_Check (float (g_ != G->world.ofs ()), qstr::a_grunt_spawned_ahead_of_the);
	// if(g != world)
	if (g_ != G->world.ofs ())
	{
		// if(!g.takedamage && g.think)
		if ((!E (g_)->takedamage) && E (g_)->think.bits ())
		{
			// self = g;
			G->self = Ent (g_);
			// g.think(); // (its start now, not a frame later: it takes damage from then on)
			QCALLD (E (g_)->think);
			// self = bot;
			G->self = Ent (bot);
		}
		// vector a = vectoangles(g.origin - bot.origin);
		a = bi::vectoangles (E (g_)->origin - E (bot)->origin);
		// a_x = 0;
		a.x = 0.0f;
		// bot.v_angle = bot.b_angle = a;
		Ent (bot).set (&qfields::b_angle, a);
		Ent (bot).set (&qfields::v_angle, a);
		// bot.angles = a;
		Ent (bot).set (&qfields::angles, a);
		// bot.enemy = g;
		Ent (bot).set (&qfields::enemy, Ent (g_));
		// bot.button0 = FALSE;
		Ent (bot).set (&qfields::button0, 0.0f);
		// bot.vr_botreact_of = g;
		Ent (bot).set (&qfields::vr_botreact_of, Ent (g_));
		// bot.vr_botreact_seen = time;
		Ent (bot).set (&qfields::vr_botreact_seen, G->time);
		// bot.vr_botreact_at = 0;
		Ent (bot).set (&qfields::vr_botreact_at, 0.0f);
		// bot.vr_botburst_until = 0;
		Ent (bot).set (&qfields::vr_botburst_until, 0.0f);
		// bot_fight_style();
		qc::bot_fight_style ();
		// VR_Test_Check(bot.button0 && bot.weapon == WID_SWORD, "a grunt in reach: it swings the dagger");
		t0 = E (bot)->button0;
		t2 = t0 != 0.0f;
		if (QI (t2))
		{
			t2 = E (bot)->weapon == 13.0f;
		}
		qc::VR_Test_Check (float (t0 && t2), qstr::a_grunt_in_reach_it_swings);
		// if(!bot.button0)
		if (!QI (E (bot)->button0))
		{
			// g.takedamage, fisible(g), vlen(realorigin(g) - bot.origin), bot.weapon, bot.enemy == g));
			t0 = qc::fisible (game::self (), Ent (g_));
			QSETV (OFS_RETURN, qc::realorigin (Ent (g_)));
			F (OFS_RETURN) = qbi::vlen (QV (OFS_RETURN) - E (bot)->origin);
			t2 = E (bot)->enemy.ofs () == g_;
			bi::bprint (bi::sprintf (qstr::meleeonlybots_grunt_health_g_takedamage,
			                         E (g_)->health,
			                         E (g_)->takedamage,
			                         t0,
			                         F (OFS_RETURN),
			                         E (bot)->weapon,
			                         t2));
		}
		// bot.enemy = world;
		Ent (bot).set (&qfields::enemy, G->world);
		// remove(g);
		bi::remove (Ent (g_));
	}
	// cvar_set("vr_run_meleeonly", "0");
	bi::cvar_set (qstr::vr_run_meleeonly, qstr::n0);
	// VR_Test_Check(bot_pick_weapon(-1) == WID_ROCKET_LAUNCHER, "off: it picks the rocket launcher");
	qc::VR_Test_Check (float (qc::bot_pick_weapon (game::self (), -1.0f) == 10.0f), qstr::off_it_picks_the_rocket_launcher);
	// e = VR_MOT_Make(bot, 1);
	e = qc::VR_MOT_Make (Ent (bot), 1.0f).ofs ();
	// VR_Test_Check(e != world && priority_for_thing(e) > 0, "off: a map's shotgun pickup is a goal");
	t0 = e != G->world.ofs ();
	if (QI (t0))
	{
		t2 = qc::priority_for_thing (Ent (e)) > 0.0f;
	}
	qc::VR_Test_Check (float (t0 && t2), qstr::off_a_map_s_shotgun_pickup);
	// if(e != world) { remove(e); }
	if (e != G->world.ofs ())
	{
		bi::remove (Ent (e));
	}
	// self = pl;
	G->self = Ent (pl);
	// cvar_set("vr_run_meleeonly", ftos(was));
	bi::cvar_set (qstr::vr_run_meleeonly, Str (QI (bi::ftos (was).bits ())));
	// cvar_set("vr_run_startmelee", ftos(wasMelee));
	bi::cvar_set (qstr::vr_run_startmelee, Str (QI (bi::ftos (wasMelee).bits ())));
	// VR_Test_Verdict();
	qc::VR_Test_Verdict ();
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_MeleeOnlyBotTest_Run ()
{
	float* const qg = qcvm->globals;
	qc::VR_MeleeOnlyBotTest_Run ();
	QCPP_DONEG ();
}
} // namespace qct

#endif // QVR_TESTS
