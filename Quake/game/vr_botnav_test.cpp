// vr_botnav_test.cpp -- the game code of QuakeC's vr_botnav_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/vr.h"
#include "decls/frikbot.h"
#include "decls/honey.h"
#include "decls/items.h"
#include "gview/vr_botnav_test.h"
#include "game_fields.h"
#include "game_ent.h"
#include "vr/vr_weapon_ids.h"

#ifdef QVR_TESTS

namespace
{
using game::Ent;
using game::SelfScope;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{


// vr_botnav_test.qc:31
void VR_BN_End ()
{
	QCPP_FN (VR_BN_End);
	bi::cvar_set (QS ("vr_bot_navmesh"), Str (QI (bi::ftos (G->vr_bn_nav).bits ())));
	if (G->vr_dmt_human)
	{
		G->vr_dmt_human.set (&qfields::health, 100.0f);
	}
	qc::VR_Test_Verdict ();
	bi::cvar_set (QS ("vr_dm_test"), QS ("0"));
	G->vr_bn_on = 0.0f;
	G->vr_bn_s = -1.0f;
}

// vr_botnav_test.qc:45
void VR_BN_Reset ()
{
	QCPP_FN (VR_BN_Reset);
	int b = G->vr_dmt_bot.ofs ();
	bi::setorigin (Ent (b), G->vr_bn_start);
	Ent (b).set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	Ent (b).set (&qfields::v_angle, bi::vectoangles (G->vr_bn_fwd));
	Ent (b).set (&qfields::angles, QV (OFS_RETURN));
	Ent (b).set (&qfields::health, 100.0f);
	{
		const SelfScope selfScope {Ent (b)};
		qc::ClearMyRoute (game::self ());
		bi::navbot (Ent (b), G->world, 2.0f);
	}
	Ent (b).set (&qfields::enemy, G->world);
	Ent (b).set (&qfields::target4, G->world);
	Ent (b).set (&qfields::target3, G->world);
	Ent (b).set (&qfields::target2, G->world);
	Ent (b).set (&qfields::target1, G->world);
	// Do not seed the next route from a waypoint cached at the previous test's end.
	Ent (b).set (&qfields::current_way, G->world);
	Ent (b).set (&qfields::route_failed, 0.f);
	Ent (b).set (&qfields::last_way, G->world);
	Ent (b).set (&qfields::b_aiflags, 0.0f);
	Ent (b).set (&qfields::keys, 0.0f);
	Ent (b).set (&qfields::vr_botnav_foe, G->world);
	Ent (b).set (&qfields::vr_botnav, G->world);
	Ent (b).set (&qfields::vr_botnav_why, 0.0f);
	Ent (b).set (&qfields::search_time, 0.0f);
}

// vr_botnav_test.qc:67
void VR_BN_Hold (glm::vec3 at)
{
	QCPP_FN (VR_BN_Hold);
	int h = G->vr_dmt_human.ofs ();
	bi::setorigin (Ent (h), at);
	Ent (h).set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	Ent (h).set (&qfields::health, 1000.0f);
}

// vr_botnav_test.qc:75
float VR_BN_Noticed ()
{
	QCPP_FN (VR_BN_Noticed);
	int b = G->vr_dmt_bot.ofs ();
	int h = G->vr_dmt_human.ofs ();
	return (E (b)->enemy.ofs () == h) || (E (b)->vr_botnav_foe.ofs () == h) || (E (b)->target1.ofs () == h) ||
	       (E (b)->target2.ofs () == h);
}

// vr_botnav_test.qc:81
void VR_BN_Door ()
{
	QCPP_ENTERF (20428);
	float t0;
	[[maybe_unused]] int h;
	int b = G->vr_dmt_bot.ofs ();
	h = G->vr_dmt_human.ofs ();
	// a case: the bot at the start, the human in its sight
	if (G->vr_bn_s == 1.0f)
	{
		bi::cvar_set (QS ("vr_bot_navmesh"), Str (QI (bi::ftos (G->vr_bn_case).bits ())));
		qc::VR_BN_Reset ();
		qc::VR_BN_Hold (G->vr_bn_seen);
		G->vr_bn_used = 0.0f;
		G->vr_bn_best = 100000.0f;
		G->vr_bn_s = 2.0f;
		G->vr_bn_n = 0.0f;
		QCPP_LEAVE ();
		return;
	}
	// till it has noticed him
	if (G->vr_bn_s == 2.0f)
	{
		qc::VR_BN_Hold (G->vr_bn_seen);
		bi::setorigin (Ent (b), G->vr_bn_start);
		QSETV3 (b, fld::velocity, 685264, glm::vec3 (0.0f, 0.0f, 0.0f));
		if (!qc::VR_BN_Noticed () && (G->vr_bn_n < qk::VR_BN_GIVEUP))
		{
			QCPP_LEAVE ();
			return;
		}
		F (OFS_RETURN) = qc::VR_BN_Noticed ();
		F (OFS_PARM2) = E (E (b)->enemy)->netname.bits ();
		F (OFS_PARM3) = E (E (b)->target1)->classname.bits ();
		I (OFS_PARM0) = QS ("navmesh %g: the bot notices the human 160 units ahead (enemy %s, target1 %s) in %g frames").id ();
		F (OFS_PARM1) = G->vr_bn_case;
		F (OFS_PARM4) = G->vr_bn_n;
		t0 = F (OFS_RETURN);
		QCPP_BUILTIN (685281, 5, 65); // sprintf
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		bi::traceline (G->vr_bn_start + glm::vec3 (0.0f, 0.0f, 22.0f),
		               G->vr_bn_past + glm::vec3 (0.0f, 0.0f, 22.0f),
		               1.0f,
		               Ent (b));
		t0 = G->trace_fraction < 1.0f;
		bi::vtos (G->vr_bn_past);
		bi::sprintf (QS ("past the west door (%s) he is out of its sight from the start"), F (OFS_RETURN));
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		G->vr_bn_s = 3.0f;
		G->vr_bn_n = 0.0f;
		QCPP_LEAVE ();
		return;
	}
	// he is past the door; it walks to him
	if (G->vr_bn_s == 3.0f)
	{
		qc::VR_BN_Hold (G->vr_bn_past);
		F (OFS_RETURN) = qbi::max_ (E (b)->health, 100.0f);
		QSETF (b, fld::health, 685311, F (OFS_RETURN));
		if (E (b)->vr_botnav_why == 1.0f)
		{
			G->vr_bn_used = 1.0f;
		}
		glm::vec3 d = E (b)->origin - G->vr_bn_past;
		float dz = qbi::fabs (d.z);
		d.z = 0.0f;
		G->vr_bn_best = qbi::min_ (G->vr_bn_best, qbi::vlen (d));
		if (::developer.value && !qc::mod (G->vr_bn_n, 72.0f))
		{
			bi::vtos (E (b)->origin);
			bi::dprint (bi::sprintf (QS ("botnav: case %g frame %g: at %s, enemy %s, navmesh %g, routing %g, "),
			                         G->vr_bn_case,
			                         G->vr_bn_n,
			                         F (OFS_RETURN),
			                         E (QI (E (b)->enemy.bits ()))->netname.bits (),
			                         qvr::vr_bot_navmesh.value,
			                         float (G->route_table.ofs () == b)));
			bi::dprint (bi::sprintf (QS ("foe %s seen %.2f s ago, why %g, target1 %s, keys %g\n"),
			                         E (E (b)->vr_botnav_foe)->netname.bits (),
			                         G->time - E (b)->vr_botnav_seen,
			                         E (b)->vr_botnav_why,
			                         E (E (b)->target1)->classname.bits (),
			                         E (b)->keys));
		}
		float near_ = (qbi::vlen (d) <= 96.0f) && (dz < 64.0f);
		if ((!near_) && (G->vr_bn_n < qk::VR_BN_WALK))
		{
			QCPP_LEAVE ();
			return;
		}
		float ternary = near_ != 0.0f ? G->vr_bn_n : -1.0f;
		game::ref (G->vr_bn_got, G->vr_bn_case) = ternary;
		int ternary_77507 = near_ != 0.0f ? QS ("reached him").id () : QS ("never reached him").id ();
		bi::vtos (E (b)->origin);
		bi::bprint (
		    bi::sprintf (QS ("botnav: navmesh %g: %s in %g frames (nearest %.0f units, the navmesh chase used %g), at %s\n"),
		                 G->vr_bn_case,
		                 ternary_77507,
		                 G->vr_bn_n,
		                 G->vr_bn_best,
		                 G->vr_bn_used,
		                 F (OFS_RETURN)));
		if (G->vr_bn_case == 1.0f)
		{
			t0 = near_ && G->vr_bn_used;
			bi::sprintf (QS ("vr_bot_navmesh 1: the bot walks through the west door to within 96 units of him by the navmesh (%g frames; nearest %.0f; chase used %g); navmesh 0 for contrast: %g frames"),
			             G->vr_bn_n,
			             G->vr_bn_best,
			             G->vr_bn_used,
			             G->vr_bn_got[0]);
			qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
			qc::VR_BN_End ();
			QCPP_LEAVE ();
			return;
		}
		G->vr_bn_case = 1.0f;
		G->vr_bn_s = 1.0f;
		G->vr_bn_n = 0.0f;
	}
	QCPP_LEAVE ();
	return;
}

// Keep the drop and the bot fixed. Only the obstruction changes.
static void testBlockedDrop (Ent bot)
{
	QCPP_VM ();
	qc::VR_BN_Reset ();
	const Ent gun = qc::VR_MOT_Make (G->vr_dmt_human, 0.f);
	const Ent magazine = gun->weaponinst;
	const glm::vec3 eye = bot->origin + bot->view_ofs;
	bi::setorigin (gun, eye + G->vr_bn_fwd * 96.f);
	const Ent wall = bi::spawn ();
	wall.set (&qfields::solid, qk::SOLID_BBOX);
	bi::setsize (wall, glm::vec3 (-12.f), glm::vec3 (12.f));
	bi::setorigin (wall, eye + G->vr_bn_fwd * 48.f);
	const SelfScope scope (bot);
	qc::VR_Test_Check (qc::priority_for_thing (gun) > 0 && bot->weaponinst != magazine && gun->weaponinst == magazine,
	                   QS ("scoring a dropped gun leaves it in the world"));
	qc::VR_Test_Check (!qc::botTakeNearbyGun (gun) && bot->weaponinst != magazine && gun->weaponinst == magazine,
	                   QS ("a bot cannot pull a nearby gun through a wall"));
	bi::remove (wall);
	qc::VR_Test_Check (qc::botTakeNearbyGun (gun) && bot->weapon == WID_GRUNTGUN && bot->weaponinst == magazine,
	                   QS ("a bot can take the same gun once the path is clear"));
}

// vr_botnav_test.qc:153
void VR_BN_Items ()
{
	QCPP_FN (VR_BN_Items);
	float t0;
	int b = G->vr_dmt_bot.ofs ();
	// the waypoint chain ahead of the start and the rocket launcher at its end
	if (G->vr_bn_s == 1.0f)
	{
		bi::cvar_set (QS ("vr_bot_navmesh"), QS ("1"));
		qc::VR_BN_Reset ();
		qc::VR_BN_Hold (G->vr_bn_past);
		bi::tracebox (G->vr_bn_start, qk::VEC_HULL_MIN, qk::VEC_HULL_MAX, G->vr_bn_start + (G->vr_bn_fwd * 320.0f), 1.0f, Ent (b));
		float d = qbi::vlen (G->trace_endpos - G->vr_bn_start) - 32.0f;
		t0 = d >= 128.0f;
		bi::sprintf (QS ("%.0f units clear ahead of the start for the chain"), d);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		if (d < 128.0f)
		{
			qc::VR_BN_End ();
			return;
		}
		int w0 = qc::make_waypoint (G->vr_bn_start).ofs ();
		int w1 = qc::make_waypoint (G->vr_bn_start + (G->vr_bn_fwd * (d / 3.0f))).ofs ();
		int w2 = qc::make_waypoint (G->vr_bn_start + (G->vr_bn_fwd * ((d * 2.0f) / 3.0f))).ofs ();
		// The launcher drops down the ramp. Put its waypoint at standing height
		// there, so a dynamic waypoint left by the chase cannot be nearer.
		const glm::vec3 drop = G->vr_bn_start + G->vr_bn_fwd * d;
		bi::tracebox (drop, qk::VEC_HULL_MIN, qk::VEC_HULL_MAX, drop - glm::vec3 (0, 0, 128), 1.f, Ent (b));
		int w3 = qc::make_waypoint (G->trace_endpos).ofs ();
		// Hold the input across the precision transition. Use a disposable entity so
		// the view and key changes made by CL_KeyMove cannot influence the real bot.
		const Ent probe = bi::spawn ();
		probe.set (&qfields::b_skill, 2.f);
		probe.set (&qfields::keys, qk::KEY_MOVEFORWARD);
		qc::CL_KeyMove (probe);
		const float normal = probe->movevect.x;
		probe.set (&qfields::b_aiflags, qk::AI_PRECISION);
		qc::CL_KeyMove (probe);
		qc::VR_Test_Check (normal == 400 && probe->movevect.x == 200, QS ("precision halves speed with forward held"));
		bi::remove (probe);
		Ent (b).set (&qfields::current_way, Ent (w0));
		qc::LinkWays (Ent (w0), Ent (w1));
		qc::LinkWays (Ent (w1), Ent (w2));
		qc::LinkWays (Ent (w2), Ent (w3));
		int os = G->self.ofs ();
		G->vr_bn_item = Ent (bi::spawn ().ofs ());
		bi::setorigin (G->vr_bn_item, drop);
		G->self = G->vr_bn_item;
		G->vr_bn_item.set (&qfields::classname, QS ("weapon_rocketlauncher"));
		qc::weapon_rocketlauncher (game::self ());
		G->self = Ent (os);
		// (its waypoint: FrikBot's priority adds the route's nearness)
		G->vr_bn_item.set (&qfields::current_way, Ent (w3));
		G->vr_bn_used = 0.0f;
		G->vr_bn_way = 0.0f;
		G->vr_bn_s = 2.0f;
		G->vr_bn_n = 0.0f;
		return;
	}
	// till it has the rocket launcher
	if (G->vr_bn_s == 2.0f)
	{
		qc::VR_BN_Hold (G->vr_bn_past);
		F (OFS_RETURN) = qbi::max_ (E (b)->health, 100.0f);
		Ent (b).set (&qfields::health, F (OFS_RETURN));
		if (E (b)->vr_botnav)
		{
			G->vr_bn_used = qbi::max_ (G->vr_bn_used, E (b)->vr_botnav_why);
		}
		if (QCPP_SEQ (E (E (b)->target1)->classname, QS ("waypoint")))
		{
			G->vr_bn_way = 1.0f;
		}
		float got = qc::VR_WeaponUtil_EntHasWeapon (Ent (b), WID_ROCKET_LAUNCHER);
		if ((!got) && (G->vr_bn_n < qk::VR_BN_WALK))
		{
			return;
		}
		t0 = (got && G->vr_bn_way) && (!G->vr_bn_used);
		bi::sprintf (QS ("vr_bot_navmesh 1, no player near: the bot takes the rocket launcher by its waypoints (taken %g in %g frames, target1 a waypoint %g, navmesh used %g)"),
		             got,
		             G->vr_bn_n,
		             G->vr_bn_way,
		             G->vr_bn_used);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		testBlockedDrop (Ent (b));
		qc::VR_BN_End ();
	}
}

// vr_botnav_test.qc:214
void VR_BN_Run (float ask)
{
	QCPP_FN (VR_BN_Run);
	if (G->vr_bn_on != ask)
	{
		// VR_Test_BeginFlags("dmtest", VR_TEST_LOUD | VR_TEST_ECHO);
		qc::VR_Test_BeginFlags (QS ("dmtest"), 5.0f);
		G->vr_bn_on = ask;
		G->vr_bn_nav = qvr::vr_bot_navmesh.value;
		G->vr_bn_case = 0.0f;
		G->vr_bn_got[1] = -1.0f;
		G->vr_bn_got[0] = -1.0f;
		G->vr_bn_s = 0.0f;
		G->vr_bn_n = 0.0f;
	}
	if (G->vr_bn_s < 0.0f)
	{
		return;
	}
	G->vr_bn_n = G->vr_bn_n + 1.0f;
	// the human and a living bot; the map's start
	if (G->vr_bn_s == 0.0f)
	{
		float ok = qc::VR_BT_Find (0.0f);
		if (((!ok) && G->vr_dmt_human.bits ()) && QCPP_ENOT (G->vr_dmt_bot) && (G->vr_bn_n == 36.0f))
		{
			const SelfScope selfScope (G->vr_dmt_human);
			// (no bot yet: one added, as his impulse 100 does)
			qc::BotConnect (0.0f, 0.0f, ::skill.value);
		}
		if ((!ok) && (G->vr_bn_n < qk::VR_BN_GIVEUP))
		{
			return;
		}
		int st = bi::find (G->world, fld::classname, QS ("info_player_start")).ofs ();
		ok = (ok && (st != G->world.ofs ())) && QCPP_SEQ (G->mapname, QS ("e1m1"));
		bi::sprintf (QS ("e1m1 (%s), a human (%s), a living bot (%s), the map's start"),
		             G->mapname,
		             E (G->vr_dmt_human)->netname.bits (),
		             E (G->vr_dmt_bot)->netname.bits ());
		qc::VR_Test_Check (ok, Str (QI (F (OFS_RETURN))));
		if (!QI (ok))
		{
			qc::VR_BN_End ();
			return;
		}
		G->vr_bn_start = E (st)->origin;
		bi::makevectors (E (st)->angles.y * glm::vec3 (0.0f, 1.0f, 0.0f));
		G->vr_bn_fwd = G->v_forward;
		G->vr_bn_seen = G->vr_bn_start + (G->vr_bn_fwd * 160.0f);
		// (mp_test.py navfollow's NAVFOLLOW_TARGET: past the west door, x 209-255)
		G->vr_bn_past = glm::vec3 (96.0f, 576.0f, 25.0f);
		G->vr_bn_s = 1.0f;
		G->vr_bn_n = 0.0f;
	}
	if (ask == 19.0f)
	{
		qc::VR_BN_Door ();
	}
	if (ask == 20.0f)
	{
		qc::VR_BN_Items ();
	}
}

// vr_botnav_test.qc:266
void VR_BotNavTest_Frame ()
{
	QCPP_FN (VR_BotNavTest_Frame);
	float ask = qvr::vr_dm_test.value;
	if ((ask >= 19.0f) && (ask <= 20.0f))
	{
		qc::VR_BN_Run (ask);
	}
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).

#endif // QVR_TESTS
