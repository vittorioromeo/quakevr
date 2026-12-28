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
using game::Ent;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// vr_meleeonly_bot_test.qc:11
void VR_MeleeOnlyBotTest_Run ()
{
	QCPP_FN (VR_MeleeOnlyBotTest_Run);
	int pl = G->self.ofs ();
	qc::VR_Test_BeginFlags (QS ("meleeonlybots"), qk::VR_TEST_LOUD);
	float was = qbi::cvar_hget (G->cvarh_vr_run_meleeonly);
	float wasMelee = qbi::cvar_hget (G->cvarh_vr_run_startmelee);
	bi::cvar_set (QS ("vr_run_meleeonly"), QS ("1"));
	bi::cvar_set (QS ("vr_run_startmelee"), Str (QI (bi::ftos (qk::RUN_SM_DAGGER).bits ())));
	float f = qc::ClientNextAvailable ();
	qc::VR_Test_Check (float (f != -1.0f), QS ("a client slot free for a bot (maxplayers 2 or more)"));
	if (f == -1.0f)
	{
		bi::cvar_set (QS ("vr_run_meleeonly"), Str (QI (bi::ftos (was).bits ())));
		bi::cvar_set (QS ("vr_run_startmelee"), Str (QI (bi::ftos (wasMelee).bits ())));
		qc::VR_Test_Verdict ();
		return;
	}
	qc::BotConnect (0.0f, 0.0f, 1.0f);
	int bot = qc::GetClientEntity (f).ofs ();
	G->self = Ent (bot);
	qc::VR_Test_Check (float ((E (bot)->holsterweapon2 == WID_SWORD) &&
	                          (qc::VR_ADMelee_Kind (E (bot)->holsterweaponflags2) == qk::VR_SWORDKIND_DAGGER)),
	                   QS ("the bot starts with the run's dagger"));
	qc::VR_Test_Check (float (!(float)((int)E (bot)->items & (int)qk::IT_SHOTGUN) && (E (bot)->holsterweapon3 == WID_FIST)),
	                   QS ("the bot starts with no gun"));
	qc::bot_weapon_switch (game::self (), -1.0f);
	qc::VR_Test_Check (float ((E (bot)->weapon == WID_SWORD) &&
	                          (qc::VR_ADMelee_Kind (E (bot)->weaponflags) == qk::VR_SWORDKIND_DAGGER)),
	                   QS ("the bot draws its dagger"));
	qc::VR_WeaponUtil_EntAddWeapon (Ent (bot), WID_SHOTGUN);
	qc::VR_WeaponUtil_EntAddWeapon (Ent (bot), WID_ROCKET_LAUNCHER);
	Ent (bot).set (&qfields::ammo_shells, 25.0f);
	Ent (bot).set (&qfields::ammo_rockets, 10.0f);
	qc::VR_Test_Check (float ((qc::bot_pick_weapon (game::self (), -1.0f) == WID_SWORD) &&
	                          (qc::bot_pick_weapon (game::self (), 300.0f) == WID_SWORD) &&
	                          (qc::bot_pick_weapon (game::self (), 40.0f) == WID_SWORD)),
	                   QS ("given a shotgun and a rocket launcher, it keeps the dagger"));
	int e = qc::VR_MOT_Make (Ent (bot), 1.0f).ofs ();
	qc::VR_Test_Check (float ((e != G->world.ofs ()) && (qc::priority_for_thing (Ent (e)) == 0.0f)),
	                   QS ("a map's shotgun pickup is no goal"));
	if (e != G->world.ofs ())
	{
		bi::remove (Ent (e));
	}
	e = qc::VR_MOT_Make (Ent (bot), 3.0f).ofs ();
	qc::VR_Test_Check (float ((e != G->world.ofs ()) && (qc::priority_for_thing (Ent (e)) == 0.0f)),
	                   QS ("a box of shells is no goal"));
	if (e != G->world.ofs ())
	{
		bi::remove (Ent (e));
	}
	e = qc::VR_MOT_Make (Ent (bot), 0.0f).ofs ();
	float pr = qc::priority_for_thing (Ent (e));
	qc::VR_Test_Check (float ((pr == 0.0f) && QCPP_SNE (E (e)->model, G->string_null) && (E (bot)->weapon != WID_GRUNTGUN)),
	                   QS ("a thrown burst rifle near it: not snatched"));
	if (QI (QCPP_SNE (E (e)->model, G->string_null)))
	{
		bi::remove (Ent (e));
	}
	e = qc::VR_MOT_Make (Ent (bot), 4.0f).ofs ();
	pr = qc::priority_for_thing (Ent (e));
	qc::VR_Test_Check (float (QCPP_SEQ (E (e)->model, G->string_null) || (E (bot)->weapon == WID_AXE)),
	                   QS ("a thrown axe near it: snatched"));
	if (QI (QCPP_SNE (E (e)->model, G->string_null)))
	{
		bi::remove (Ent (e));
	}
	qc::bot_weapon_switch (game::self (), -1.0f);
	bi::makevectors (E (bot)->v_angle.y * glm::vec3 (0.0f, 1.0f, 0.0f));
	glm::vec3 v0 = E (bot)->origin + (G->v_forward * 48.0f);
	int g_ = qc::VR_Test_Spawn (Ent (bot), 0.0f, v0, bi::anglemod (E (bot)->v_angle.y + 180.0f)).ofs ();
	qc::VR_Test_Check (float (g_ != G->world.ofs ()), QS ("a grunt spawned ahead of the bot"));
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
		qc::VR_Test_Check (float (E (bot)->button0 && (E (bot)->weapon == WID_SWORD)),
		                   QS ("a grunt in reach: it swings the dagger"));
		if (!QI (E (bot)->button0))
		{
			float t0 = qc::fisible (game::self (), Ent (g_));
			QSETV (OFS_RETURN, qc::realorigin (Ent (g_)));
			float t92 = qbi::vlen (QV (OFS_RETURN) - E (bot)->origin);
			bi::bprint (
			    bi::sprintf (QS ("meleeonlybots: grunt health %g takedamage %g visible %g dist %g weapon %g enemy %g\n"),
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
	bi::cvar_set (QS ("vr_run_meleeonly"), QS ("0"));
	qc::VR_Test_Check (float (qc::bot_pick_weapon (game::self (), -1.0f) == WID_ROCKET_LAUNCHER),
	                   QS ("off: it picks the rocket launcher"));
	e = qc::VR_MOT_Make (Ent (bot), 1.0f).ofs ();
	qc::VR_Test_Check (float ((e != G->world.ofs ()) && (qc::priority_for_thing (Ent (e)) > 0.0f)),
	                   QS ("off: a map's shotgun pickup is a goal"));
	if (e != G->world.ofs ())
	{
		bi::remove (Ent (e));
	}
	G->self = Ent (pl);
	bi::cvar_set (QS ("vr_run_meleeonly"), Str (QI (bi::ftos (was).bits ())));
	bi::cvar_set (QS ("vr_run_startmelee"), Str (QI (bi::ftos (wasMelee).bits ())));
	qc::VR_Test_Verdict ();
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).

#endif // QVR_TESTS
