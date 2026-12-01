// vr_botnav_test.cpp -- the game code of QuakeC's vr_botnav_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "decls/vr.h"
#include "decls/frikbot.h"
#include "decls/honey.h"
#include "decls/items.h"
#include "gview/vr_botnav_test.h"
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
constexpr int health = 48;
constexpr int velocity = 16;
constexpr int classname = 28;
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_BN_End = 20424;
constexpr int VR_BN_Reset = 20425;
constexpr int VR_BN_Hold = 20426;
constexpr int VR_BN_Noticed = 20427;
constexpr int VR_BN_Items = 20429;
constexpr int VR_BN_Run = 20430;
constexpr int VR_BotNavTest_Frame = 20431;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm botnav_case_g_frame_g_at {72160}; // "botnav: case %g frame %g: at %s, enemy %s, navmesh %g, ro..."
constexpr game::StrImm botnav_navmesh_g_s_in_g {72163}; // "botnav: navmesh %g: %s in %g frames (nearest %.0f units, ..."
constexpr game::StrImm bounds_check_failed_nl {76599}; // "bounds check failed\n"
constexpr game::StrImm dmtest {72053}; // "dmtest"
constexpr game::StrImm e1m1 {56156}; // "e1m1"
constexpr game::StrImm e1m1_s_a_human_s_a {72169}; // "e1m1 (%s), a human (%s), a living bot (%s), the map's start"
constexpr game::StrImm foe_s_seen_2f_s_ago {72161}; // "foe %s seen %.2f s ago, why %g, target1 %s, keys %g\n"
constexpr game::StrImm info_player_start {56503}; // "info_player_start"
constexpr game::StrImm n0 {53525}; // "0"
constexpr game::StrImm n0f_units_clear_ahead_of_the {72167}; // "%.0f units clear ahead of the start for the chain"
constexpr game::StrImm n1 {54853}; // "1"
constexpr game::StrImm navmesh_g_the_bot_notices_the {72158}; // "navmesh %g: the bot notices the human 160 units ahead (en..."
constexpr game::StrImm never_reached_him {72165}; // "never reached him"
constexpr game::StrImm past_the_west_door_s_he {72159}; // "past the west door (%s) he is out of its sight from the s..."
constexpr game::StrImm reached_him {72164}; // "reached him"
constexpr game::StrImm vr_bot_navmesh {51623}; // "vr_bot_navmesh"
constexpr game::StrImm vr_bot_navmesh_1_no_player {72168}; // "vr_bot_navmesh 1, no player near: the bot takes the rocke..."
constexpr game::StrImm vr_bot_navmesh_1_the_bot {72166}; // "vr_bot_navmesh 1: the bot walks through the west door to ..."
constexpr game::StrImm vr_dm_test {51903}; // "vr_dm_test"
constexpr game::StrImm waypoint {64006}; // "waypoint"
constexpr game::StrImm weapon_rocketlauncher {54113}; // "weapon_rocketlauncher"
} // namespace qstr
using game::Ent;
using game::FnFrame;
using game::SelfScope;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// vr_botnav_test.qc:21
void ArraySet_vr_bn_got (float indexs___, float value___)
{
	QCPP_ENTERF (25019);
	// float vr_bn_got[2];  // 19: frames to reach him by case (-1 never)
	if (!(indexs___ < 0.0f))
	{
		if (!(indexs___ >= 2.0f))
		{
			if (indexs___ < 1.0f)
			{
				G->vr_bn_got[0] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 2.0f)
			{
				G->vr_bn_got[1] = value___;
				QCPP_LEAVE ();
				return;
			}
		}
	}
	bi::error (qstr::bounds_check_failed_nl);
	QCPP_LEAVE ();
	return;
}


// vr_botnav_test.qc:31
void VR_BN_End ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_BN_End);
	// cvar_set("vr_bot_navmesh", ftos(vr_bn_nav));
	bi::cvar_set (qstr::vr_bot_navmesh, Str (QI (bi::ftos (G->vr_bn_nav).bits ())));
	// if(vr_dmt_human)
	if (G->vr_dmt_human)
	{
		// vr_dmt_human.health = 100;
		G->vr_dmt_human.set (&qfields::health, 100.0f);
	}
	// VR_Test_Verdict();
	qc::VR_Test_Verdict ();
	// cvar_set("vr_dm_test", "0");
	bi::cvar_set (qstr::vr_dm_test, qstr::n0);
	// vr_bn_on = 0;
	G->vr_bn_on = 0.0f;
	// vr_bn_s = -1;
	G->vr_bn_s = -1.0f;
	// };
}

// vr_botnav_test.qc:45
void VR_BN_Reset ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_BN_Reset);
	int b;
	// entity b = vr_dmt_bot;
	b = G->vr_dmt_bot.ofs ();
	// setorigin(b, vr_bn_start);
	bi::setorigin (Ent (b), G->vr_bn_start);
	// b.velocity = '0 0 0';
	Ent (b).set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	// b.angles = b.v_angle = vectoangles(vr_bn_fwd);
	Ent (b).set (&qfields::v_angle, bi::vectoangles (G->vr_bn_fwd));
	Ent (b).set (&qfields::angles, QV (OFS_RETURN));
	// b.health = 100;
	Ent (b).set (&qfields::health, 100.0f);
	// entity os = self;
	// self = b;
	{
		const SelfScope selfScope {Ent (b)};
		// ClearMyRoute();
		qc::ClearMyRoute (game::self ());
		// navbot(b, world, 2);
		bi::navbot (Ent (b), G->world, 2.0f);
		// self = os;
	}
	// b.target1 = b.target2 = b.target3 = b.target4 = b.enemy = world;
	Ent (b).set (&qfields::enemy, G->world);
	Ent (b).set (&qfields::target4, G->world);
	Ent (b).set (&qfields::target3, G->world);
	Ent (b).set (&qfields::target2, G->world);
	Ent (b).set (&qfields::target1, G->world);
	// b.last_way = world;
	Ent (b).set (&qfields::last_way, G->world);
	// b.b_aiflags = 0;
	Ent (b).set (&qfields::b_aiflags, 0.0f);
	// b.keys = 0;
	Ent (b).set (&qfields::keys, 0.0f);
	// b.vr_botnav = b.vr_botnav_foe = world;
	Ent (b).set (&qfields::vr_botnav_foe, G->world);
	Ent (b).set (&qfields::vr_botnav, G->world);
	// b.vr_botnav_why = 0;
	Ent (b).set (&qfields::vr_botnav_why, 0.0f);
	// b.search_time = 0;
	Ent (b).set (&qfields::search_time, 0.0f);
	// };
}

// vr_botnav_test.qc:67
void VR_BN_Hold (glm::vec3 at)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_BN_Hold);
	int h;
	// entity h = vr_dmt_human;
	h = G->vr_dmt_human.ofs ();
	// setorigin(h, at);
	bi::setorigin (Ent (h), at);
	// h.velocity = '0 0 0';
	Ent (h).set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	// h.health = 1000;
	Ent (h).set (&qfields::health, 1000.0f);
	// };
}

// vr_botnav_test.qc:75
float VR_BN_Noticed ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_BN_Noticed);
	int t1 = I (87638); // (read before written on a path: the VM's slot)
	int b, h, t0;
	// entity b = vr_dmt_bot, h = vr_dmt_human;
	b = G->vr_dmt_bot.ofs ();
	h = G->vr_dmt_human.ofs ();
	// return (b.enemy == h || b.vr_botnav_foe == h || b.target1 == h || b.target2 == h);
	t0 = QI (E (b)->enemy.ofs () == h);
	if (!t0)
	{
		t1 = QI (E (b)->vr_botnav_foe.ofs () == h);
	}
	t0 = QI (QF (t0) || QF (t1));
	if (!t0)
	{
		t1 = QI (E (b)->target1.ofs () == h);
	}
	t0 = QI (QF (t0) || QF (t1));
	if (!t0)
	{
		t1 = QI (E (b)->target2.ofs () == h);
	}
	return QF (t0) || QF (t1);
}

// vr_botnav_test.qc:81
void VR_BN_Door ()
{
	QCPP_ENTERF (20428);
	float dz, near_, ternary, t0, t1;
	[[maybe_unused]] int h;
	int b, ternary_77507;
	glm::vec3 d;
	// entity b = vr_dmt_bot, h = vr_dmt_human;
	b = G->vr_dmt_bot.ofs ();
	h = G->vr_dmt_human.ofs ();
	// if(vr_bn_s == 1) // a case: the bot at the start, the human in its sight
	if (G->vr_bn_s == 1.0f)
	{
		// cvar_set("vr_bot_navmesh", ftos(vr_bn_case));
		bi::cvar_set (qstr::vr_bot_navmesh, Str (QI (bi::ftos (G->vr_bn_case).bits ())));
		// VR_BN_Reset();
		qc::VR_BN_Reset ();
		// VR_BN_Hold(vr_bn_seen);
		qc::VR_BN_Hold (G->vr_bn_seen);
		// vr_bn_used = 0;
		G->vr_bn_used = 0.0f;
		// vr_bn_best = 100000;
		G->vr_bn_best = 100000.0f;
		// vr_bn_s = 2;
		G->vr_bn_s = 2.0f;
		// vr_bn_n = 0;
		G->vr_bn_n = 0.0f;
		// return;
		QCPP_LEAVE ();
		return;
	}
	// if(vr_bn_s == 2) // till it has noticed him
	if (G->vr_bn_s == 2.0f)
	{
		// VR_BN_Hold(vr_bn_seen);
		qc::VR_BN_Hold (G->vr_bn_seen);
		// setorigin(b, vr_bn_start);
		bi::setorigin (Ent (b), G->vr_bn_start);
		// b.velocity = '0 0 0';
		QSETV3 (b, fld::velocity, 685264, glm::vec3 (0.0f, 0.0f, 0.0f));
		// if(!VR_BN_Noticed() && vr_bn_n < VR_BN_GIVEUP)
		t0 = !qc::VR_BN_Noticed ();
		if (t0 && (G->vr_bn_n < G->ad_ART_JUMPHEIGHT))
		{
			// return;
			QCPP_LEAVE ();
			return;
		}
		// VR_Test_Check(VR_BN_Noticed(), sprintf("navmesh %g: the bot notices the human 160 units ahead (enemy %s, target1 %s) in %g frames",
		F (OFS_RETURN) = qc::VR_BN_Noticed ();
		// vr_bn_case, b.enemy.netname, b.target1.classname, vr_bn_n));
		F (OFS_PARM2) = E (E (b)->enemy)->netname.bits ();
		F (OFS_PARM3) = E (E (b)->target1)->classname.bits ();
		I (OFS_PARM0) = qstr::navmesh_g_the_bot_notices_the.id ();
		F (OFS_PARM1) = G->vr_bn_case;
		F (OFS_PARM4) = G->vr_bn_n;
		t0 = F (OFS_RETURN);
		QCPP_BUILTIN (685281, 5, 65); // sprintf
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// traceline(vr_bn_start + '0 0 22', vr_bn_past + '0 0 22', TRUE, b);
		bi::traceline (G->vr_bn_start + glm::vec3 (0.0f, 0.0f, 22.0f),
		               G->vr_bn_past + glm::vec3 (0.0f, 0.0f, 22.0f),
		               G->TRUE_,
		               Ent (b));
		// VR_Test_Check(trace_fraction < 1, sprintf("past the west door (%s) he is out of its sight from the start", vtos(vr_bn_past)));
		t0 = G->trace_fraction < 1.0f;
		bi::vtos (G->vr_bn_past);
		bi::sprintf (qstr::past_the_west_door_s_he, F (OFS_RETURN));
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// vr_bn_s = 3;
		G->vr_bn_s = 3.0f;
		// vr_bn_n = 0;
		G->vr_bn_n = 0.0f;
		// return;
		QCPP_LEAVE ();
		return;
	}
	// if(vr_bn_s == 3) // he is past the door; it walks to him
	if (G->vr_bn_s == 3.0f)
	{
		// VR_BN_Hold(vr_bn_past);
		qc::VR_BN_Hold (G->vr_bn_past);
		// b.health = max(b.health, 100);
		F (OFS_RETURN) = qbi::max_ (E (b)->health, 100.0f);
		QSETF (b, fld::health, 685311, F (OFS_RETURN));
		// if(b.vr_botnav_why == 1)
		if (E (b)->vr_botnav_why == 1.0f)
		{
			// vr_bn_used = 1;
			G->vr_bn_used = 1.0f;
		}
		// vector d = b.origin - vr_bn_past;
		d = E (b)->origin - G->vr_bn_past;
		// float dz = fabs(d_z);
		dz = qbi::fabs (d.z);
		// d_z = 0;
		d.z = 0.0f;
		// vr_bn_best = min(vr_bn_best, vlen(d));
		G->vr_bn_best = qbi::min_ (G->vr_bn_best, qbi::vlen (d));
		// if(cvar_hget(cvarh_developer) && !(vr_bn_n % 72))
		t0 = qbi::cvar_hget (G->cvarh_developer);
		t1 = t0 != 0.0f;
		if (QI (t1))
		{
			t1 = !qc::mod (G->vr_bn_n, 72.0f);
		}
		if (t0 && t1)
		{
			// vtos(b.origin), b.enemy.netname, cvar_hget(cvarh_vr_bot_navmesh), route_table == b));
			bi::vtos (E (b)->origin);
			t0 = E (b)->enemy.bits ();
			t1 = F (OFS_RETURN);
			bi::dprint (bi::sprintf (qstr::botnav_case_g_frame_g_at,
			                         G->vr_bn_case,
			                         G->vr_bn_n,
			                         t1,
			                         E (QI (t0))->netname.bits (),
			                         qbi::cvar_hget (G->cvarh_vr_bot_navmesh),
			                         float (G->route_table.ofs () == b)));
			// dprint(sprintf("foe %s seen %.2f s ago, why %g, target1 %s, keys %g\n", b.vr_botnav_foe.netname,
			// time - b.vr_botnav_seen, b.vr_botnav_why, b.target1.classname, b.keys));
			bi::dprint (bi::sprintf (qstr::foe_s_seen_2f_s_ago,
			                         E (E (b)->vr_botnav_foe)->netname.bits (),
			                         G->time - E (b)->vr_botnav_seen,
			                         E (b)->vr_botnav_why,
			                         E (E (b)->target1)->classname.bits (),
			                         E (b)->keys));
		}
		// float near = (vlen(d) <= 96 && dz < 64);
		t0 = qbi::vlen (d) <= 96.0f;
		near_ = t0 && (dz < 64.0f);
		// if(!near && vr_bn_n < VR_BN_WALK)
		if ((!near_) && (G->vr_bn_n < G->VR_BN_WALK_))
		{
			// return;
			QCPP_LEAVE ();
			return;
		}
		// vr_bn_got[vr_bn_case] = near ? vr_bn_n : -1;
		if (near_ != 0.0f)
		{
			ternary = G->vr_bn_n;
		}
		else
		{
			ternary = -1.0f;
		}
		qc::ArraySet_vr_bn_got (G->vr_bn_case, ternary);
		// vr_bn_case, near ? "reached him" : "never reached him", vr_bn_n, vr_bn_best, vr_bn_used, vtos(b.origin)));
		if (near_ != 0.0f)
		{
			ternary_77507 = qstr::reached_him.id ();
		}
		else
		{
			ternary_77507 = qstr::never_reached_him.id ();
		}
		bi::vtos (E (b)->origin);
		bi::bprint (bi::sprintf (qstr::botnav_navmesh_g_s_in_g,
		                         G->vr_bn_case,
		                         ternary_77507,
		                         G->vr_bn_n,
		                         G->vr_bn_best,
		                         G->vr_bn_used,
		                         F (OFS_RETURN)));
		// if(vr_bn_case == 1)
		if (G->vr_bn_case == 1.0f)
		{
			// VR_Test_Check(near && vr_bn_used, sprintf("vr_bot_navmesh 1: the bot walks through the west door to within 96 units "
			t0 = near_ && G->vr_bn_used;
			// vr_bn_n, vr_bn_best, vr_bn_used, vr_bn_got[0]));
			bi::sprintf (qstr::vr_bot_navmesh_1_the_bot, G->vr_bn_n, G->vr_bn_best, G->vr_bn_used, G->vr_bn_got[0]);
			qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
			// VR_BN_End();
			qc::VR_BN_End ();
			// return;
			QCPP_LEAVE ();
			return;
		}
		// vr_bn_case = 1;
		G->vr_bn_case = 1.0f;
		// vr_bn_s = 1;
		G->vr_bn_s = 1.0f;
		// vr_bn_n = 0;
		G->vr_bn_n = 0.0f;
	}
	// };
	QCPP_LEAVE ();
	return;
}

// vr_botnav_test.qc:153
void VR_BN_Items ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_BN_Items);
	float d, got, t0;
	int b, w0, w1, w2, w3, os;
	// entity b = vr_dmt_bot;
	b = G->vr_dmt_bot.ofs ();
	// if(vr_bn_s == 1) // the waypoint chain ahead of the start and the rocket launcher at its end
	if (G->vr_bn_s == 1.0f)
	{
		// cvar_set("vr_bot_navmesh", "1");
		bi::cvar_set (qstr::vr_bot_navmesh, qstr::n1);
		// VR_BN_Reset();
		qc::VR_BN_Reset ();
		// VR_BN_Hold(vr_bn_past);
		qc::VR_BN_Hold (G->vr_bn_past);
		// tracebox(vr_bn_start, VEC_HULL_MIN, VEC_HULL_MAX, vr_bn_start + vr_bn_fwd * 320, TRUE, b);
		bi::tracebox (G->vr_bn_start,
		              G->VEC_HULL_MIN_,
		              G->VEC_HULL_MAX_,
		              G->vr_bn_start + (G->vr_bn_fwd * 320.0f),
		              G->TRUE_,
		              Ent (b));
		// float d = vlen(trace_endpos - vr_bn_start) - 32;
		d = qbi::vlen (G->trace_endpos - G->vr_bn_start) - 32.0f;
		// VR_Test_Check(d >= 128, sprintf("%.0f units clear ahead of the start for the chain", d));
		t0 = d >= 128.0f;
		bi::sprintf (qstr::n0f_units_clear_ahead_of_the, d);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// if(d < 128)
		if (d < 128.0f)
		{
			// VR_BN_End();
			qc::VR_BN_End ();
			// return;
			return;
		}
		// entity w0 = make_waypoint(vr_bn_start);
		w0 = qc::make_waypoint (G->vr_bn_start).ofs ();
		// entity w1 = make_waypoint(vr_bn_start + vr_bn_fwd * (d / 3));
		w1 = qc::make_waypoint (G->vr_bn_start + (G->vr_bn_fwd * (d / 3.0f))).ofs ();
		// entity w2 = make_waypoint(vr_bn_start + vr_bn_fwd * (d * 2 / 3));
		w2 = qc::make_waypoint (G->vr_bn_start + (G->vr_bn_fwd * ((d * 2.0f) / 3.0f))).ofs ();
		// entity w3 = make_waypoint(vr_bn_start + vr_bn_fwd * d);
		w3 = qc::make_waypoint (G->vr_bn_start + (G->vr_bn_fwd * d)).ofs ();
		// LinkWays(w0, w1);
		qc::LinkWays (Ent (w0), Ent (w1));
		// LinkWays(w1, w2);
		qc::LinkWays (Ent (w1), Ent (w2));
		// LinkWays(w2, w3);
		qc::LinkWays (Ent (w2), Ent (w3));
		// entity os = self;
		os = G->self.ofs ();
		// vr_bn_item = spawn();
		G->vr_bn_item = Ent (bi::spawn ().ofs ());
		// setorigin(vr_bn_item, w3.origin);
		bi::setorigin (G->vr_bn_item, E (w3)->origin);
		// self = vr_bn_item;
		G->self = G->vr_bn_item;
		// vr_bn_item.classname = "weapon_rocketlauncher";
		G->vr_bn_item.set (&qfields::classname, qstr::weapon_rocketlauncher);
		// weapon_rocketlauncher();
		qc::weapon_rocketlauncher (game::self ());
		// self = os;
		G->self = Ent (os);
		// vr_bn_item.current_way = w3; // (its waypoint: FrikBot's priority adds the route's nearness)
		G->vr_bn_item.set (&qfields::current_way, Ent (w3));
		// vr_bn_used = 0;
		G->vr_bn_used = 0.0f;
		// vr_bn_way = 0;
		G->vr_bn_way = 0.0f;
		// vr_bn_s = 2;
		G->vr_bn_s = 2.0f;
		// vr_bn_n = 0;
		G->vr_bn_n = 0.0f;
		// return;
		return;
	}
	// if(vr_bn_s == 2) // till it has the rocket launcher
	if (G->vr_bn_s == 2.0f)
	{
		// VR_BN_Hold(vr_bn_past);
		qc::VR_BN_Hold (G->vr_bn_past);
		// b.health = max(b.health, 100);
		F (OFS_RETURN) = qbi::max_ (E (b)->health, 100.0f);
		Ent (b).set (&qfields::health, F (OFS_RETURN));
		// if(b.vr_botnav)
		if (E (b)->vr_botnav)
		{
			// vr_bn_used = max(vr_bn_used, b.vr_botnav_why);
			G->vr_bn_used = qbi::max_ (G->vr_bn_used, E (b)->vr_botnav_why);
		}
		// if(b.target1.classname == "waypoint")
		if (QCPP_SEQ (E (E (b)->target1)->classname, qstr::waypoint))
		{
			// vr_bn_way = 1;
			G->vr_bn_way = 1.0f;
		}
		// float got = VR_WeaponUtil_EntHasWeapon(b, WID_ROCKET_LAUNCHER);
		got = qc::VR_WeaponUtil_EntHasWeapon (Ent (b), 10.0f);
		// if(!got && vr_bn_n < VR_BN_WALK)
		if ((!got) && (G->vr_bn_n < G->VR_BN_WALK_))
		{
			// return;
			return;
		}
		// VR_Test_Check(got && vr_bn_way && !vr_bn_used, sprintf("vr_bot_navmesh 1, no player near: the bot takes the rocket "
		t0 = (got && G->vr_bn_way) && (!G->vr_bn_used);
		// vr_bn_way, vr_bn_used));
		bi::sprintf (qstr::vr_bot_navmesh_1_no_player, got, G->vr_bn_n, G->vr_bn_way, G->vr_bn_used);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// VR_BN_End();
		qc::VR_BN_End ();
	}
	// };
}

// vr_botnav_test.qc:214
void VR_BN_Run (float ask)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_BN_Run);
	float ok, t0;
	int st;
	// if(vr_bn_on != ask)
	if (G->vr_bn_on != ask)
	{
		// VR_Test_BeginFlags("dmtest", VR_TEST_LOUD | VR_TEST_ECHO);
		qc::VR_Test_BeginFlags (qstr::dmtest, 5.0f);
		// vr_bn_on = ask;
		G->vr_bn_on = ask;
		// vr_bn_nav = cvar_hget(cvarh_vr_bot_navmesh);
		G->vr_bn_nav = qbi::cvar_hget (G->cvarh_vr_bot_navmesh);
		// vr_bn_case = 0;
		G->vr_bn_case = 0.0f;
		// vr_bn_got[0] = vr_bn_got[1] = -1;
		G->vr_bn_got[1] = -1.0f;
		G->vr_bn_got[0] = -1.0f;
		// vr_bn_s = 0;
		G->vr_bn_s = 0.0f;
		// vr_bn_n = 0;
		G->vr_bn_n = 0.0f;
	}
	// if(vr_bn_s < 0)
	if (G->vr_bn_s < 0.0f)
	{
		// return;
		return;
	}
	// vr_bn_n++;
	G->vr_bn_n = G->vr_bn_n + 1.0f;
	// if(vr_bn_s == 0) // the human and a living bot; the map's start
	if (G->vr_bn_s == 0.0f)
	{
		// float ok = VR_BT_Find(FALSE);
		ok = qc::VR_BT_Find (G->cVR_OffHand);
		// if(!ok && vr_dmt_human && !vr_dmt_bot && vr_bn_n == 36)
		t0 = ((!ok) && G->vr_dmt_human.bits ()) && QCPP_ENOT (G->vr_dmt_bot);
		if (t0 && (G->vr_bn_n == 36.0f))
		{
			// entity os = self;
			// self = vr_dmt_human;
			const SelfScope selfScope (G->vr_dmt_human);
			// BotConnect(0, 0, cvar_hget(cvarh_skill)); // (no bot yet: one added, as his impulse 100 does)
			qc::BotConnect (0.0f, 0.0f, qbi::cvar_hget (G->cvarh_skill));
			// self = os;
		}
		// if(!ok && (vr_bn_n < VR_BN_GIVEUP))
		if ((!ok) && (G->vr_bn_n < G->ad_ART_JUMPHEIGHT))
		{
			// return;
			return;
		}
		// entity st = find(world, classname, "info_player_start");
		st = bi::find (G->world, fld::classname, qstr::info_player_start).ofs ();
		// ok = (ok && st != world && mapname == "e1m1");
		ok = (ok && (st != G->world.ofs ())) && QCPP_SEQ (G->mapname, qstr::e1m1);
		// vr_dmt_human.netname, vr_dmt_bot.netname));
		bi::sprintf (qstr::e1m1_s_a_human_s_a,
		             G->mapname,
		             E (G->vr_dmt_human)->netname.bits (),
		             E (G->vr_dmt_bot)->netname.bits ());
		qc::VR_Test_Check (ok, Str (QI (F (OFS_RETURN))));
		// if(!ok)
		if (!QI (ok))
		{
			// VR_BN_End();
			qc::VR_BN_End ();
			// return;
			return;
		}
		// vr_bn_start = st.origin;
		G->vr_bn_start = E (st)->origin;
		// makevectors(st.angles_y * '0 1 0');
		bi::makevectors (E (st)->angles.y * glm::vec3 (0.0f, 1.0f, 0.0f));
		// vr_bn_fwd = v_forward;
		G->vr_bn_fwd = G->v_forward;
		// vr_bn_seen = vr_bn_start + vr_bn_fwd * 160;
		G->vr_bn_seen = G->vr_bn_start + (G->vr_bn_fwd * 160.0f);
		// vr_bn_past = '96 576 25'; // (mp_test.py navfollow's NAVFOLLOW_TARGET: past the west door, x 209-255)
		G->vr_bn_past = glm::vec3 (96.0f, 576.0f, 25.0f);
		// vr_bn_s = 1;
		G->vr_bn_s = 1.0f;
		// vr_bn_n = 0;
		G->vr_bn_n = 0.0f;
	}
	// if(ask == 19) { VR_BN_Door(); }
	if (ask == 19.0f)
	{
		qc::VR_BN_Door ();
	}
	// if(ask == 20) { VR_BN_Items(); }
	if (ask == 20.0f)
	{
		qc::VR_BN_Items ();
	}
	// };
}

// vr_botnav_test.qc:266
void VR_BotNavTest_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_BotNavTest_Frame);
	float ask;
	// float ask = cvar_hget(cvarh_vr_dm_test);
	ask = qbi::cvar_hget (G->cvarh_vr_dm_test);
	// if(ask >= 19 && ask <= 20) { VR_BN_Run(ask); }
	if ((ask >= 19.0f) && (ask <= 20.0f))
	{
		qc::VR_BN_Run (ask);
	}
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ArraySet_vr_bn_got ()
{
	float* const qg = qcvm->globals;
	qc::ArraySet_vr_bn_got (F (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void VR_BN_End ()
{
	float* const qg = qcvm->globals;
	qc::VR_BN_End ();
	QCPP_DONEG ();
}
void VR_BN_Reset ()
{
	float* const qg = qcvm->globals;
	qc::VR_BN_Reset ();
	QCPP_DONEG ();
}
void VR_BN_Hold ()
{
	float* const qg = qcvm->globals;
	qc::VR_BN_Hold (QV (OFS_PARM0));
	QCPP_DONEG ();
}
void VR_BN_Noticed ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_BN_Noticed ();
}
void VR_BN_Door ()
{
	float* const qg = qcvm->globals;
	qc::VR_BN_Door ();
	QCPP_DONEG ();
}
void VR_BN_Items ()
{
	float* const qg = qcvm->globals;
	qc::VR_BN_Items ();
	QCPP_DONEG ();
}
void VR_BN_Run ()
{
	float* const qg = qcvm->globals;
	qc::VR_BN_Run (F (OFS_PARM0));
	QCPP_DONEG ();
}
void VR_BotNavTest_Frame ()
{
	float* const qg = qcvm->globals;
	qc::VR_BotNavTest_Frame ();
	QCPP_DONEG ();
}
} // namespace qct

#endif // QVR_TESTS
