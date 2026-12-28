// vr_mg3_monsters_test.cpp -- the game code of QuakeC's vr_mg3_monsters_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/vr_mg3.h"
#include "decls/base.h"
#include "decls/combat.h"
#include "decls/orig_mon_dog.h"
#include "decls/orig_mon_ogre.h"
#include "decls/vr.h"
#include "decls/vr_mg3_rknight.h"
#include "decls/weapons.h"
#include "gview/vr_mg3_monsters_test.h"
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
constexpr int angles_y = 20;
constexpr int classname = 28;
constexpr int health = 48;
constexpr int enemy = 75;
constexpr int velocity = 16;
constexpr int flags = 76;
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int MG3_MT_Total = 8667;
constexpr int MG3_MT_Spawn = 8668;
constexpr int MG3_MT_Report = 8669;
constexpr int MG3_MT_Hurt = 8670;
constexpr int MG3_MT_CheckTurned = 8671;
constexpr int MG3_MT_Drops = 8672;
constexpr int MG3_MT_AllDrops = 8673;
constexpr int MG3_MT_CheckDrop = 8674;
constexpr int MG3_MT_KillInfected = 8676;
constexpr int MG3_MonstersTestFrame = 8677;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm a_beheading_cut_bursts_the_knight {63026}; // "a beheading cut bursts the knight; his zombie keeps its h..."
constexpr game::StrImm a_demo_dog_s_s_health {63048}; // "a demo dog (%s %s health %g)"
constexpr game::StrImm a_diamond_in_flight_a_monster {63059}; // "a diamond in flight, a monster's missile to bat (%s)"
constexpr game::StrImm a_fan_of_six_diamonds_g {63060}; // "a fan of six diamonds (%g so far)"
constexpr game::StrImm a_ranged_knight_s_s_health {63057}; // "a ranged knight (%s %s health %g, no melee)"
constexpr game::StrImm a_rocket_ogre_s_s_health {63040}; // "a rocket ogre (%s %s health %g)"
constexpr game::StrImm alive_a_second_later_a_zombie {63035}; // "alive a second later, a zombie's and a fiend's death (%g %g)"
constexpr game::StrImm another_gibbed_the_death_knight_s {63061}; // "another gibbed: the death knight's head (%s)"
constexpr game::StrImm beheaded_grenades_g_it_lies_headless {63055}; // "beheaded: grenades %g, it lies headless (%s headless %g)"
constexpr game::StrImm four_infected_counted_among_the_monsters {63023}; // "four infected counted among the monsters (%g -> %g)"
constexpr game::StrImm four_turned_g {63028}; // "four turned (%g)"
constexpr game::StrImm it_burst_s_counted_g_g {63050}; // "it burst (%s), counted (%g -> %g)"
constexpr game::StrImm its_chainsaw_dropped_g {63046}; // "its chainsaw dropped (%g)"
constexpr game::StrImm its_grenades_went_off_g {63051}; // "its grenades went off (%g)"
constexpr game::StrImm its_leap_onto_the_player_killed {63053}; // "its leap onto the player killed it: health %g, grenades %..."
constexpr game::StrImm its_own_head_zone_g_up {63041}; // "its own head zone (%g up, %g forward, %g wide)"
constexpr game::StrImm its_own_head_zone_g_up_2 {63058}; // "its own head zone (%g up, %g forward, %g wide), the death..."
constexpr game::StrImm its_rocket_in_flight_a_monster {63042}; // "its rocket in flight, a monster's missile to bat (%g)"
constexpr game::StrImm killed_a_corpse_in_its_death {63045}; // "killed: a corpse in its death frames (frame %g)"
constexpr game::StrImm killed_again_four_kills_counted_g {63037}; // "killed again: four kills counted (%g -> %g)"
constexpr game::StrImm killed_he_bursts_into_a_fiend {63064}; // "killed, he bursts into a fiend"
constexpr game::StrImm knightspike {55222}; // "knightspike"
constexpr game::StrImm mg3mtest {63015}; // "mg3mtest"
constexpr game::StrImm mg3mtest_its_grenades_at_the_player {63054}; // "mg3mtest: its grenades at the player's feet: the nearest ..."
constexpr game::StrImm mg3mtest_monsters_alive_g_killed_g {63017}; // "mg3mtest: monsters alive %g, killed %g of %g\n"
constexpr game::StrImm mg3mtest_report_map_s_campaign_g {63016}; // "mg3mtest: report map %s campaign %g: infected (to zombie ..."
constexpr game::StrImm mg3mtest_rocket_ogres_g_demo_dogs {63019}; // "mg3mtest: rocket ogres %g, demo dogs %g, ranged knights %..."
constexpr game::StrImm mg3mtest_the_dawn_of_the_machine {63039}; // "mg3mtest: the Dawn of the Machine data is not there (no r..."
constexpr game::StrImm mg3mtest_the_dawn_of_the_machine_2 {63047}; // "mg3mtest: the Dawn of the Machine data is not there (no d..."
constexpr game::StrImm mg3mtest_the_dawn_of_the_machine_3 {63056}; // "mg3mtest: the Dawn of the Machine data is not there (no r..."
constexpr game::StrImm mg3mtest_the_infected_grunt_knocked_down {63025}; // "mg3mtest: the infected grunt knocked down %g\n"
constexpr game::StrImm mg3mtest_the_rising_death_knight_s {63018}; // "mg3mtest: the rising death knight's sound %s\n"
constexpr game::StrImm monster_army {53651}; // "monster_army"
constexpr game::StrImm monster_demon1 {53520}; // "monster_demon1"
constexpr game::StrImm monster_dog {53519}; // "monster_dog"
constexpr game::StrImm monster_enforcer {53646}; // "monster_enforcer"
constexpr game::StrImm monster_hell_knight {53638}; // "monster_hell_knight"
constexpr game::StrImm monster_knight {53524}; // "monster_knight"
constexpr game::StrImm monster_ogre {53624}; // "monster_ogre"
constexpr game::StrImm monster_ranged_knight {53640}; // "monster_ranged_knight"
constexpr game::StrImm monster_zombie {53635}; // "monster_zombie"
constexpr game::StrImm n0 {53525}; // "0"
constexpr game::StrImm no_kill_counted_for_the_bursts {63029}; // "no kill counted for the bursts (%g -> %g)"
constexpr game::StrImm none {53498}; // "none"
constexpr game::StrImm ogre_missile {63000}; // "ogre_missile"
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm progs_demon_mdl {55468}; // "progs/demon.mdl"
constexpr game::StrImm progs_h_dog_mdl {53707}; // "progs/h_dog.mdl"
constexpr game::StrImm progs_h_hellkn_mdl {53710}; // "progs/h_hellkn.mdl"
constexpr game::StrImm progs_zombie_mdl {55615}; // "progs/zombie.mdl"
constexpr game::StrImm s_burst_into_a_s_s {63020}; // "%s burst into a %s (%s %s health %g solid %g)"
constexpr game::StrImm s_dropped_his_weapon_as_he {63021}; // "%s dropped his weapon as he turned (%g dropped: %s flags ..."
constexpr game::StrImm shot_dead_its_grenades_spill_g {63049}; // "shot dead: its grenades spill (%g)"
constexpr game::StrImm the_death_knight {63033}; // "the death knight"
constexpr game::StrImm the_death_knight_lies_as_a {63062}; // "the death knight lies as a corpse (solid %g frame %g heal..."
constexpr game::StrImm the_enforcer {63032}; // "the enforcer"
constexpr game::StrImm the_grunt {63030}; // "the grunt"
constexpr game::StrImm the_grunt_beside_it_hurt_by {63052}; // "the grunt beside it hurt by the nearest (%g units off): %..."
constexpr game::StrImm the_grunt_killed_down_knocked_down {63027}; // "the grunt killed down (knocked down %g) gets up as a zomb..."
constexpr game::StrImm the_knight {63031}; // "the knight"
constexpr game::StrImm the_map_s_g_infected_killed {63065}; // "the map's %g infected killed: %g turned, kills %g -> %g"
constexpr game::StrImm the_monster_total_unchanged_by_the {63038}; // "the monster total unchanged by the bursts (%g)"
constexpr game::StrImm the_player_hurt_g_g {63044}; // "the player hurt (%g -> %g)"
constexpr game::StrImm the_zombies_and_fiends_killed_drop {63036}; // "the zombies and fiends killed drop no weapon (%g -> %g ly..."
constexpr game::StrImm their_boxes_the_fiend_s_and {63034}; // "their boxes the fiend's and the zombie's, or (crowded) th..."
constexpr game::StrImm they_are_a_grunt_a_knight {63024}; // "they are a grunt, a knight, an enforcer and a death knigh..."
constexpr game::StrImm thrown_weapon {53762}; // "thrown_weapon"
constexpr game::StrImm total {63014}; // "total"
constexpr game::StrImm volleys_of_two_rockets_g {63043}; // "volleys of two rockets (%g)"
constexpr game::StrImm vr_mg3_mtest {52674}; // "vr_mg3_mtest"
constexpr game::StrImm vr_test_spawn_flags {53332}; // "vr_test_spawn_flags"
constexpr game::StrImm woken_he_rose_and_fights_solid {63063}; // "woken, he rose and fights (solid %g frame %g)"
} // namespace qstr
using game::FnFrame;
namespace bi = game::bi;
using game::Ent;
using game::Str;
} // namespace

namespace qc
{

// vr_mg3_monsters_test.qc:30
void MG3_MT_Total ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_MT_Total);
	// VR_Test_VerdictPart("total");
	qc::VR_Test_VerdictPart (qstr::total);
	// VR_Test_Begin("mg3mtest");
	qc::VR_Test_Begin (qstr::mg3mtest);
	// };
}

// vr_mg3_monsters_test.qc:37
Ent MG3_MT_Spawn (Ent p, float xChoice, float xDist, float xSide)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_MT_Spawn);
	int m;
	glm::vec3 v0;
	// makevectors('0 1 0' * p.v_angle_y);
	bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (p)->v_angle.y);
	// entity m = VR_Test_Spawn(p, xChoice, p.origin + v_forward * xDist + v_right * xSide, -1);
	v0 = E (p)->origin + (G->v_forward * xDist);
	m = qc::VR_Test_Spawn (p, xChoice, v0 + (G->v_right * xSide), -1.0f).ofs ();
	// if(!m)
	if (!m)
	{
		// return m;
		return Ent (m);
	}
	// m.angles_y = p.v_angle_y + 180;
	QSETF (m, fld::angles_y, 402624, E (p)->v_angle.y + 180.0f);
	// return m;
	return Ent (m);
}

// vr_mg3_monsters_test.qc:49
void MG3_MT_Report ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_MT_Report);
	float t1 = F (86367); // (read before written on a path: the VM's slot)
	float n1, n2, n3, n4, n5, n6, n7;
	int e, t0;
	// float n1 = 0, n2 = 0, n3 = 0, n4 = 0, n5 = 0, n6 = 0, n7 = 0;
	n1 = 0.0f;
	n2 = 0.0f;
	n3 = 0.0f;
	n4 = 0.0f;
	n5 = 0.0f;
	n6 = 0.0f;
	n7 = 0.0f;
	// entity e = nextent(world);
	e = bi::nextent (G->world).ofs ();
	// while(e)
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		// if(e.th_stand == MG3_HKnight_Lie && e.solid == SOLID_NOT) { n4 = n4 + 1; }
		t0 = QI (E (e)->th_stand == G->MG3_HKnight_Lie);
		if (t0)
		{
			t1 = E (e)->solid == qk::SOLID_NOT;
		}
		if (QF (t0) && t1)
		{
			n4 = n4 + 1.0f;
		}
		// if(e.vr_mg3_mon == MG3_MON_ROCKET_OGRE && e.health > 0) { n5 = n5 + 1; }
		t0 = QI (E (e)->vr_mg3_mon == qk::MG3_MON_ROCKET_OGRE);
		if (t0)
		{
			t1 = E (e)->health > 0.0f;
		}
		if (QF (t0) && t1)
		{
			n5 = n5 + 1.0f;
		}
		// if(e.vr_mg3_mon == MG3_MON_DEMODOG && e.health > 0) { n6 = n6 + 1; }
		t0 = QI (E (e)->vr_mg3_mon == qk::MG3_MON_DEMODOG);
		if (t0)
		{
			t1 = E (e)->health > 0.0f;
		}
		if (QF (t0) && t1)
		{
			n6 = n6 + 1.0f;
		}
		// if(e.vr_mg3_mon == MG3_MON_RANGED_KNIGHT && e.health > 0) { n7 = n7 + 1; }
		t0 = QI (E (e)->vr_mg3_mon == G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		if (t0)
		{
			t1 = E (e)->health > 0.0f;
		}
		if (QF (t0) && t1)
		{
			n7 = n7 + 1.0f;
		}
		// if(e.vr_mg3_infected == MG3_INFECTED_ZOMBIE) { n1 = n1 + 1; }
		if (E (e)->vr_mg3_infected == qk::MG3_INFECTED_ZOMBIE)
		{
			n1 = n1 + 1.0f;
			// else if(e.vr_mg3_infected == MG3_INFECTED_FIEND) { n2 = n2 + 1; }
		}
		else if (E (e)->vr_mg3_infected == qk::MG3_INFECTED_FIEND)
		{
			n2 = n2 + 1.0f;
		}
		// if((e.flags & FL_MONSTER) && e.health > 0) { n3 = n3 + 1; }
		t0 = QI ((float)((int)E (e)->flags & (int)qk::FL_MONSTER));
		t1 = QF (t0) != 0.0f;
		if (QI (t1))
		{
			t1 = E (e)->health > 0.0f;
		}
		if (QF (t0) && t1)
		{
			n3 = n3 + 1.0f;
		}
		// e = nextent(e);
		e = bi::nextent (Ent (e)).ofs ();
	}
	// }
	// mapname, cvar_hget(cvarh_vr_campaign), n1, n2, n4, vr_mg3_infected_turned));
	F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_campaign);
	bi::dprint (
	    bi::sprintf (qstr::mg3mtest_report_map_s_campaign_g, G->mapname, F (OFS_RETURN), n1, n2, n4, G->vr_mg3_infected_turned));
	// dprint(sprintf("mg3mtest: monsters alive %g, killed %g of %g\n", n3, killed_monsters, total_monsters));
	bi::dprint (bi::sprintf (qstr::mg3mtest_monsters_alive_g_killed_g, n3, G->killed_monsters, G->total_monsters));
	// dprint(sprintf("mg3mtest: the rising death knight's sound %s\n", MG3_Infected_RiseSound()));
	bi::dprint (bi::sprintf (qstr::mg3mtest_the_rising_death_knight_s, qc::MG3_Infected_RiseSound ().bits ()));
	// dprint(sprintf("mg3mtest: rocket ogres %g, demo dogs %g, ranged knights %g (alive)\n", n5, n6, n7));
	bi::dprint (bi::sprintf (qstr::mg3mtest_rocket_ogres_g_demo_dogs, n5, n6, n7));
	// };
}

// vr_mg3_monsters_test.qc:72
void MG3_MT_Hurt (Ent p, Ent m, float xDamage)
{
	const FnFrame frame (fnum::MG3_MT_Hurt);
	// T_Damage(m, p, p, xDamage);
	qc::T_Damage (m, p, p, xDamage);
	// };
}

// vr_mg3_monsters_test.qc:77
void MG3_MT_CheckTurned (Ent m, Str xFrom, Str xClass, Str xModel, float xHealth)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_MT_CheckTurned);
	int t1 = I (86367); // (read before written on a path: the VM's slot)
	int t0;
	// VR_Test_Check(m.classname == xClass && m.model == xModel && m.health == xHealth && !m.vr_mg3_infected &&
	t0 = QI (QCPP_SEQ (E (m)->classname, xClass));
	if (t0)
	{
		t1 = QI (QCPP_SEQ (E (m)->model, xModel));
	}
	t0 = QI (QF (t0) && QF (t1));
	if (t0)
	{
		t1 = QI (E (m)->health == xHealth);
	}
	t0 = QI (QF (t0) && QF (t1));
	if (t0)
	{
		t1 = QI (!E (m)->vr_mg3_infected);
	}
	t0 = QI (QF (t0) && QF (t1));
	if (t0)
	{
		// m.solid == SOLID_SLIDEBOX && m.takedamage == DAMAGE_AIM && !m.vr_headless,
		t1 = QI (E (m)->solid == G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	}
	t0 = QI (QF (t0) && QF (t1));
	if (t0)
	{
		t1 = QI (E (m)->takedamage == qk::DAMAGE_AIM);
	}
	t0 = QI (QF (t0) && QF (t1));
	if (t0)
	{
		t1 = QI (!E (m)->vr_headless);
	}
	t0 = QI (QF (t0) && QF (t1));
	// sprintf("%s burst into a %s (%s %s health %g solid %g)", xFrom, xClass, m.classname, m.model, m.health, m.solid));
	bi::sprintf (qstr::s_burst_into_a_s_s,
	             xFrom,
	             xClass,
	             E (m)->classname.bits (),
	             E (m)->model.bits (),
	             E (m)->health,
	             E (m)->solid);
	qc::VR_Test_Check (QF (t0), Str (QI (F (OFS_RETURN))));
	// };
}

// vr_mg3_monsters_test.qc:86
float MG3_MT_Drops (Ent m)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_MT_Drops);
	float n;
	int t;
	// float n = 0;
	n = 0.0f;
	// mg3mt_drop = world;
	G->mg3mt_drop = G->world;
	// for(entity t = find(world, classname, "thrown_weapon"); t; t = find(t, classname, "thrown_weapon"))
	t = bi::find (G->world, fld::classname, qstr::thrown_weapon).ofs ();
	for (;;)
	{
		frame.loop ();
		if (!t)
			break;
		// if(t.owner == m)
		if (E (t)->owner == m)
		{
			// n = n + 1;
			n = n + 1.0f;
			// mg3mt_drop = t;
			G->mg3mt_drop = game::Ent (t);
		}
		// }
		t = bi::find (Ent (t), fld::classname, qstr::thrown_weapon).ofs ();
	}
	// return n;
	return n;
}

// vr_mg3_monsters_test.qc:101
float MG3_MT_AllDrops ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_MT_AllDrops);
	float n;
	int t;
	// float n = 0;
	n = 0.0f;
	// for(entity t = find(world, classname, "thrown_weapon"); t; t = find(t, classname, "thrown_weapon"))
	t = bi::find (G->world, fld::classname, qstr::thrown_weapon).ofs ();
	for (;;)
	{
		frame.loop ();
		if (!t)
			break;
		// n = n + 1;
		n = n + 1.0f;
		// }
		t = bi::find (Ent (t), fld::classname, qstr::thrown_weapon).ofs ();
	}
	// return n;
	return n;
}

// vr_mg3_monsters_test.qc:113
void MG3_MT_CheckDrop (Ent m, Str xFrom, float xWid, float xFlags)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_MT_CheckDrop);
	float t1 = F (77508); // (read before written on a path: the VM's slot)
	float n, ternary_77506, t0;
	int t2 = I (86377); // (read before written on a path: the VM's slot)
	int w, ternary;
	// float n = MG3_MT_Drops(m);
	n = qc::MG3_MT_Drops (m);
	// entity w = mg3mt_drop;
	w = G->mg3mt_drop.ofs ();
	// VR_Test_Check(n == 1 && w.weapon == xWid && w.weaponflags == xFlags && w.modelindex > 0 && w.touch == wpnthrow_touch &&
	t0 = n == 1.0f;
	if (QI (t0))
	{
		t1 = E (w)->weapon == xWid;
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		t1 = E (w)->weaponflags == xFlags;
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		t1 = E (w)->modelindex > 0.0f;
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		t1 = E (w)->touch == G->wpnthrow_touch;
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		// w.weaponinst.wi_clip == WeaponIdToBaseClipSize(xWid) && vlen(w.origin - m.origin) < 96 &&
		t1 = E (E (w)->weaponinst)->wi_clip;
		t1 = t1 == qc::WeaponIdToBaseClipSize (xWid);
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		t1 = qbi::vlen (E (w)->origin - E (m)->origin) < 96.0f;
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		// (m.model == "progs/zombie.mdl" || m.model == "progs/demon.mdl"),
		t1 = QCPP_SEQ (E (m)->model, qstr::progs_zombie_mdl);
		if (!QI (t1))
		{
			t2 = QI (QCPP_SEQ (E (m)->model, qstr::progs_demon_mdl));
		}
		t1 = t1 || QF (t2);
	}
	t0 = t0 && t1;
	// w ? w.model : "none", w.weaponflags, w.weaponinst.wi_clip, w ? vlen(w.origin - m.origin) : -1, m.model));
	if (w)
	{
		ternary = E (w)->model.id ();
	}
	else
	{
		ternary = qstr::none.id ();
	}
	t1 = E (w)->weaponinst.bits ();
	if (w)
	{
		t2 = QI (qbi::vlen (E (w)->origin - E (m)->origin));
		ternary_77506 = QF (t2);
	}
	else
	{
		ternary_77506 = -1.0f;
	}
	bi::sprintf (qstr::s_dropped_his_weapon_as_he,
	             xFrom,
	             n,
	             ternary,
	             E (w)->weaponflags,
	             E (QI (t1))->wi_clip,
	             ternary_77506,
	             E (m)->model.bits ());
	qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
	// };
}

// vr_mg3_monsters_test.qc:124
void MG3_MT_Step ()
{
	QCPP_ENTERF (8675);
	float t1 = F (86367); // (read before written on a path: the VM's slot)
	float turned, armed, drops, fired, saws, armed_77513, fan, t0;
	int p, os2, r, w, os3, oo3, os4, d, os;
	glm::vec3 head, v0;
	// entity p = VR_Player();
	p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	// if(!p) { mg3mt_step = 0; return; }
	if (!p)
	{
		G->mg3mt_step = 0.0f;
		QCPP_LEAVE ();
		return;
	}
	// if(mg3mt_step == 1)
	if (G->mg3mt_step == 1.0f)
	{
		// mg3mt_total = total_monsters;
		G->mg3mt_total = G->total_monsters;
		// mg3mt_m1 = MG3_MT_Spawn(p, 30, 96, 0); // (in a line ahead: e1m1's start corridor, MG3's map rooms)
		G->mg3mt_m1 = qc::MG3_MT_Spawn (Ent (p), 30.0f, 96.0f, 0.0f);
		// mg3mt_m2 = MG3_MT_Spawn(p, 31, 176, 0);
		G->mg3mt_m2 = qc::MG3_MT_Spawn (Ent (p), 31.0f, 176.0f, 0.0f);
		// mg3mt_m3 = MG3_MT_Spawn(p, 32, 256, 0);
		G->mg3mt_m3 = qc::MG3_MT_Spawn (Ent (p), 32.0f, 256.0f, 0.0f);
		// mg3mt_m4 = MG3_MT_Spawn(p, 33, 336, 0);
		G->mg3mt_m4 = qc::MG3_MT_Spawn (Ent (p), 33.0f, 336.0f, 0.0f);
		// VR_Test_Check(total_monsters == mg3mt_total + 4, sprintf("four infected counted among the monsters (%g -> %g)",
		t0 = G->total_monsters == (G->mg3mt_total + 4.0f);
		// mg3mt_total, total_monsters));
		bi::sprintf (qstr::four_infected_counted_among_the_monsters, G->mg3mt_total, G->total_monsters);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// VR_Test_Check(mg3mt_m1.classname == "monster_army" && mg3mt_m1.vr_mg3_infected == MG3_INFECTED_ZOMBIE &&
		t0 = QCPP_SEQ (E (G->mg3mt_m1)->classname, qstr::monster_army);
		if (QI (t0))
		{
			t1 = E (G->mg3mt_m1)->vr_mg3_infected == qk::MG3_INFECTED_ZOMBIE;
		}
		t0 = t0 && t1;
		if (QI (t0))
		{
			// mg3mt_m2.classname == "monster_knight" && mg3mt_m3.classname == "monster_enforcer" &&
			t1 = QCPP_SEQ (E (G->mg3mt_m2)->classname, qstr::monster_knight);
		}
		t0 = t0 && t1;
		if (QI (t0))
		{
			t1 = QCPP_SEQ (E (G->mg3mt_m3)->classname, qstr::monster_enforcer);
		}
		t0 = t0 && t1;
		if (QI (t0))
		{
			// mg3mt_m4.classname == "monster_hell_knight" && mg3mt_m4.vr_mg3_infected == MG3_INFECTED_FIEND,
			t1 = QCPP_SEQ (E (G->mg3mt_m4)->classname, qstr::monster_hell_knight);
		}
		t0 = t0 && t1;
		if (QI (t0))
		{
			t1 = E (G->mg3mt_m4)->vr_mg3_infected == qk::MG3_INFECTED_FIEND;
		}
		// "they are a grunt, a knight, an enforcer and a death knight, infected");
		qc::VR_Test_Check (float (t0 && t1), qstr::they_are_a_grunt_a_knight);
		// mg3mt_step = 5; mg3mt_next = time + 0.7; // (they start: walkmonster_start_go)
		G->mg3mt_step = 5.0f;
		G->mg3mt_next = G->time + 0.699999988f;
		// return;
		QCPP_LEAVE ();
		return;
	}
	// if(mg3mt_step == 5)
	if (G->mg3mt_step == 5.0f)
	{
		// mg3mt_kd = VR_Knockdown_Start(mg3mt_m1); // (vr_ragdoll 1: the grunt down as a ragdoll, killed down there)
		G->mg3mt_kd = qc::VR_Knockdown_Start (G->mg3mt_m1);
		// dprint(sprintf("mg3mtest: the infected grunt knocked down %g\n", mg3mt_kd));
		bi::dprint (bi::sprintf (qstr::mg3mtest_the_infected_grunt_knocked_down, G->mg3mt_kd));
		// mg3mt_step = 2; mg3mt_next = time + 1;
		G->mg3mt_step = 2.0f;
		G->mg3mt_next = G->time + 1.0f;
		// return;
		QCPP_LEAVE ();
		return;
	}
	// if(mg3mt_step == 2)
	if (G->mg3mt_step == 2.0f)
	{
		// mg3mt_killed = killed_monsters;
		G->mg3mt_killed = G->killed_monsters;
		// float turned = vr_mg3_infected_turned;
		turned = G->vr_mg3_infected_turned;
		// MG3_MT_Hurt(p, mg3mt_m1, mg3mt_m1.health + 5);
		qc::MG3_MT_Hurt (Ent (p), G->mg3mt_m1, E (G->mg3mt_m1)->health + 5.0f);
		// makevectors('0 1 0' * p.v_angle_y);
		bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (p)->v_angle.y);
		// float armed = VR_Decap_Arm(mg3mt_m2, p, mg3mt_m2.origin + '0 0 20', v_right * 400, QVR_DECAP_SWING);
		armed = qc::VR_Decap_Arm (G->mg3mt_m2,
		                          Ent (p),
		                          E (G->mg3mt_m2)->origin + glm::vec3 (0.0f, 0.0f, 20.0f),
		                          G->v_right * 400.0f,
		                          qk::QVR_DECAP_SWING);
		// MG3_MT_Hurt(p, mg3mt_m2, mg3mt_m2.health + 5);
		qc::MG3_MT_Hurt (Ent (p), G->mg3mt_m2, E (G->mg3mt_m2)->health + 5.0f);
		// VR_Decap_After(mg3mt_m2);
		qc::VR_Decap_After (G->mg3mt_m2);
		// VR_Test_Check(armed && mg3mt_m2.health > 0 && !mg3mt_m2.vr_headless && mg3mt_m2.classname == "monster_zombie",
		t0 = armed != 0.0f;
		if (QI (t0))
		{
			t0 = E (G->mg3mt_m2)->health > 0.0f;
		}
		t0 = armed && t0;
		if (QI (t0))
		{
			t1 = !E (G->mg3mt_m2)->vr_headless;
		}
		t0 = t0 && t1;
		if (QI (t0))
		{
			t1 = QCPP_SEQ (E (G->mg3mt_m2)->classname, qstr::monster_zombie);
		}
		t0 = t0 && t1;
		// mg3mt_m2.health, mg3mt_m2.vr_headless));
		bi::sprintf (qstr::a_beheading_cut_bursts_the_knight, armed, E (G->mg3mt_m2)->health, E (G->mg3mt_m2)->vr_headless);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// VR_Test_Check(mg3mt_m1.vr_knockdown == 0 && mg3mt_m1.solid == SOLID_SLIDEBOX && mg3mt_m1.movetype == MOVETYPE_STEP,
		t0 = E (G->mg3mt_m1)->vr_knockdown == 0.0f;
		if (QI (t0))
		{
			t1 = E (G->mg3mt_m1)->solid == G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
		}
		t0 = (t0 && t1) && E (G->mg3mt_m1)->movetype == qk::MOVETYPE_STEP;
		// mg3mt_m1.vr_knockdown, mg3mt_m1.solid));
		bi::sprintf (qstr::the_grunt_killed_down_knocked_down,
		             G->mg3mt_kd,
		             E (G->mg3mt_m1)->vr_knockdown,
		             E (G->mg3mt_m1)->solid);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// MG3_MT_Hurt(p, mg3mt_m3, mg3mt_m3.health + 5);
		qc::MG3_MT_Hurt (Ent (p), G->mg3mt_m3, E (G->mg3mt_m3)->health + 5.0f);
		// MG3_MT_Hurt(p, mg3mt_m4, mg3mt_m4.health + 5);
		qc::MG3_MT_Hurt (Ent (p), G->mg3mt_m4, E (G->mg3mt_m4)->health + 5.0f);
		// VR_Test_Check(vr_mg3_infected_turned == turned + 4, sprintf("four turned (%g)", vr_mg3_infected_turned - turned));
		t0 = G->vr_mg3_infected_turned == (turned + 4.0f);
		t1 = G->vr_mg3_infected_turned - turned;
		bi::sprintf (qstr::four_turned_g, t1);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// VR_Test_Check(killed_monsters == mg3mt_killed, sprintf("no kill counted for the bursts (%g -> %g)", mg3mt_killed,
		t0 = G->killed_monsters == G->mg3mt_killed;
		// killed_monsters));
		bi::sprintf (qstr::no_kill_counted_for_the_bursts, G->mg3mt_killed, G->killed_monsters);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// MG3_MT_CheckTurned(mg3mt_m1, "the grunt", "monster_zombie", "progs/zombie.mdl", 60);
		qc::MG3_MT_CheckTurned (G->mg3mt_m1, qstr::the_grunt, qstr::monster_zombie, qstr::progs_zombie_mdl, 60.0f);
		// MG3_MT_CheckTurned(mg3mt_m2, "the knight", "monster_zombie", "progs/zombie.mdl", 60);
		qc::MG3_MT_CheckTurned (G->mg3mt_m2, qstr::the_knight, qstr::monster_zombie, qstr::progs_zombie_mdl, 60.0f);
		// MG3_MT_CheckTurned(mg3mt_m3, "the enforcer", "monster_demon1", "progs/demon.mdl", 300);
		qc::MG3_MT_CheckTurned (G->mg3mt_m3, qstr::the_enforcer, qstr::monster_demon1, qstr::progs_demon_mdl, 300.0f);
		// MG3_MT_CheckTurned(mg3mt_m4, "the death knight", "monster_demon1", "progs/demon.mdl", 300);
		qc::MG3_MT_CheckTurned (G->mg3mt_m4, qstr::the_death_knight, qstr::monster_demon1, qstr::progs_demon_mdl, 300.0f);
		// MG3_MT_CheckDrop(mg3mt_m1, "the grunt", WID_GRUNTGUN, 0);
		qc::MG3_MT_CheckDrop (G->mg3mt_m1, qstr::the_grunt, 15.0f, 0.0f);
		// MG3_MT_CheckDrop(mg3mt_m2, "the knight", WID_SWORD, 0);
		qc::MG3_MT_CheckDrop (G->mg3mt_m2, qstr::the_knight, 13.0f, 0.0f);
		// MG3_MT_CheckDrop(mg3mt_m3, "the enforcer", WID_ENFRIFLE, 0);
		qc::MG3_MT_CheckDrop (G->mg3mt_m3, qstr::the_enforcer, 16.0f, 0.0f);
		// MG3_MT_CheckDrop(mg3mt_m4, "the death knight", WID_SWORD, QVR_WPNFLAG_USE_SECONDARY_AMMO);
		qc::MG3_MT_CheckDrop (G->mg3mt_m4, qstr::the_death_knight, 13.0f, qk::QVR_WPNFLAG_USE_SECONDARY_AMMO);
		// VR_Test_Check(mg3mt_m3.maxs_x == 16 && (mg3mt_m1.maxs_x == 12 || mg3mt_m1.maxs_x == 16), sprintf("their boxes the "
		t0 = E (G->mg3mt_m3)->maxs.x == 16.0f;
		if (QI (t0))
		{
			t1 = E (G->mg3mt_m1)->maxs.x == 12.0f || E (G->mg3mt_m1)->maxs.x == 16.0f;
		}
		t0 = t0 && t1;
		// mg3mt_m3.maxs, mg3mt_m1.maxs));
		bi::sprintf (qstr::their_boxes_the_fiend_s_and, E (G->mg3mt_m3)->maxs, E (G->mg3mt_m1)->maxs);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// mg3mt_step = 3; mg3mt_next = time + 1.5;
		G->mg3mt_step = 3.0f;
		G->mg3mt_next = G->time + 1.5f;
		// return;
		QCPP_LEAVE ();
		return;
	}
	// if(mg3mt_step == 3)
	if (G->mg3mt_step == 3.0f)
	{
		// VR_Test_Check(mg3mt_m1.health > 0 && mg3mt_m3.health > 0 && mg3mt_m1.th_die == zombie_die && mg3mt_m3.th_die == demon_die,
		t0 = E (G->mg3mt_m1)->health > 0.0f;
		if (QI (t0))
		{
			t1 = E (G->mg3mt_m3)->health > 0.0f;
		}
		t0 = t0 && t1;
		if (QI (t0))
		{
			t1 = E (G->mg3mt_m1)->th_die == G->zombie_die;
		}
		t0 = t0 && t1;
		if (QI (t0))
		{
			t1 = E (G->mg3mt_m3)->th_die == G->demon_die;
		}
		t0 = t0 && t1;
		// sprintf("alive a second later, a zombie's and a fiend's death (%g %g)", mg3mt_m1.health, mg3mt_m3.health));
		bi::sprintf (qstr::alive_a_second_later_a_zombie, E (G->mg3mt_m1)->health, E (G->mg3mt_m3)->health);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// float drops = MG3_MT_AllDrops();
		drops = qc::MG3_MT_AllDrops ();
		// MG3_MT_Hurt(p, mg3mt_m1, 200);
		qc::MG3_MT_Hurt (Ent (p), G->mg3mt_m1, 200.0f);
		// MG3_MT_Hurt(p, mg3mt_m2, 200);
		qc::MG3_MT_Hurt (Ent (p), G->mg3mt_m2, 200.0f);
		// MG3_MT_Hurt(p, mg3mt_m3, 500);
		qc::MG3_MT_Hurt (Ent (p), G->mg3mt_m3, 500.0f);
		// MG3_MT_Hurt(p, mg3mt_m4, 500);
		qc::MG3_MT_Hurt (Ent (p), G->mg3mt_m4, 500.0f);
		// VR_Test_Check(MG3_MT_AllDrops() == drops, sprintf("the zombies and fiends killed drop no weapon (%g -> %g lying)",
		t0 = qc::MG3_MT_AllDrops () == drops;
		// drops, MG3_MT_AllDrops()));
		F (OFS_RETURN) = qc::MG3_MT_AllDrops ();
		bi::sprintf (qstr::the_zombies_and_fiends_killed_drop, drops, F (OFS_RETURN));
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// VR_Test_Check(killed_monsters == mg3mt_killed + 4, sprintf("killed again: four kills counted (%g -> %g)",
		t0 = G->killed_monsters == (G->mg3mt_killed + 4.0f);
		// mg3mt_killed, killed_monsters));
		bi::sprintf (qstr::killed_again_four_kills_counted_g, G->mg3mt_killed, G->killed_monsters);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// VR_Test_Check(mg3mt_total + 4 == total_monsters, sprintf("the monster total unchanged by the bursts (%g)", total_monsters));
		t0 = (G->mg3mt_total + 4.0f) == G->total_monsters;
		bi::sprintf (qstr::the_monster_total_unchanged_by_the, G->total_monsters);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// mg3mt_step = 0;
		G->mg3mt_step = 0.0f;
		// MG3_MT_Total();
		qc::MG3_MT_Total ();
		// return;
		QCPP_LEAVE ();
		return;
	}
	// if(mg3mt_step == 20)
	if (G->mg3mt_step == 20.0f)
	{
		// if(!MG3_RocketOgre_Available())
		t0 = qc::MG3_RocketOgre_Available ();
		if (!QI (t0))
		{
			// dprint("mg3mtest: the Dawn of the Machine data is not there (no rocket ogre)\n");
			bi::dprint (qstr::mg3mtest_the_dawn_of_the_machine);
			// mg3mt_step = 0;
			G->mg3mt_step = 0.0f;
			// return;
			QCPP_LEAVE ();
			return;
		}
		// mg3mt_m1 = MG3_MT_Spawn(p, 34, 256, 0);
		G->mg3mt_m1 = qc::MG3_MT_Spawn (Ent (p), 34.0f, 256.0f, 0.0f);
		// VR_Test_Check(mg3mt_m1.classname == "monster_ogre" && mg3mt_m1.vr_mg3_mon == MG3_MON_ROCKET_OGRE &&
		t0 = QCPP_SEQ (E (G->mg3mt_m1)->classname, qstr::monster_ogre);
		if (QI (t0))
		{
			t1 = E (G->mg3mt_m1)->vr_mg3_mon == qk::MG3_MON_ROCKET_OGRE;
		}
		t0 = t0 && t1;
		if (QI (t0))
		{
			// mg3mt_m1.model == MG3_OGRE_ROCKET_MDL && mg3mt_m1.health == 200, sprintf("a rocket ogre (%s %s health %g)",
			t1 = QCPP_SEQ (E (G->mg3mt_m1)->model, G->MG3_OGRE_ROCKET_MDL_);
		}
		t0 = t0 && t1;
		if (QI (t0))
		{
			t1 = E (G->mg3mt_m1)->health == 200.0f;
		}
		t0 = t0 && t1;
		// mg3mt_m1.classname, mg3mt_m1.model, mg3mt_m1.health));
		bi::sprintf (qstr::a_rocket_ogre_s_s_health,
		             E (G->mg3mt_m1)->classname.bits (),
		             E (G->mg3mt_m1)->model.bits (),
		             E (G->mg3mt_m1)->health);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// VR_Test_Check(PositionalHead(mg3mt_m1) && xHeadUp == 33 && xHeadForward == 10, sprintf("its own head zone (%g up, %g "
		t0 = qc::PositionalHead (G->mg3mt_m1);
		t0 = t0 && (G->xHeadUp == 33.0f);
		t0 = t0 && (G->xHeadForward == 10.0f);
		// "forward, %g wide)", xHeadUp, xHeadForward, xHeadRadius));
		bi::sprintf (qstr::its_own_head_zone_g_up, G->xHeadUp, G->xHeadForward, G->xHeadRadius);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// mg3mt_step = 21; mg3mt_next = time + 1;
		G->mg3mt_step = 21.0f;
		G->mg3mt_next = G->time + 1.0f;
		// return;
		QCPP_LEAVE ();
		return;
	}
	// if(mg3mt_step == 21)
	if (G->mg3mt_step == 21.0f)
	{
		// p.health = 500;
		QSETF (p, fld::health, 403250, 500.0f);
		// mg3mt_h = p.health;
		G->mg3mt_h = E (p)->health;
		// mg3mt_n = vr_mg3_rockets;
		G->mg3mt_n = G->vr_mg3_rockets;
		// mg3mt_m1.enemy = p;
		QSETI (G->mg3mt_m1, fld::enemy, 403254, p);
		// entity os2 = self;
		os2 = G->self.ofs ();
		// self = mg3mt_m1;
		G->self = G->mg3mt_m1;
		// ai_face();
		qc::ai_face (game::self ());
		// ogre_nail1();
		game::playFrame (G->ogre_nail1);
		// self = os2;
		G->self = game::Ent (os2);
		// mg3mt_step = 22; mg3mt_next = time + 0.45;
		G->mg3mt_step = 22.0f;
		G->mg3mt_next = G->time + 0.449999988f;
		// return;
		QCPP_LEAVE ();
		return;
	}
	// if(mg3mt_step == 22)
	if (G->mg3mt_step == 22.0f)
	{
		// entity r = find(world, classname, "ogre_missile");
		r = bi::find (G->world, fld::classname, qstr::ogre_missile).ofs ();
		// VR_Test_Check(r != world && VR_Deflect_IsProjectile(r) && r.owner == mg3mt_m1, sprintf("its rocket in flight, a "
		t0 = r != G->world.ofs () && qc::VR_Deflect_IsProjectile (Ent (r));
		if (QI (t0))
		{
			t1 = E (r)->owner == G->mg3mt_m1;
		}
		t0 = t0 && t1;
		// "monster's missile to bat (%g)", r != world));
		bi::sprintf (qstr::its_rocket_in_flight_a_monster, float (r != G->world.ofs ()));
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// mg3mt_step = 23; mg3mt_next = time + 1.5;
		G->mg3mt_step = 23.0f;
		G->mg3mt_next = G->time + 1.5f;
		// return;
		QCPP_LEAVE ();
		return;
	}
	// if(mg3mt_step == 23)
	if (G->mg3mt_step == 23.0f)
	{
		// float fired = vr_mg3_rockets - mg3mt_n; // (one volley made, more of its own may follow: it has an enemy now)
		fired = G->vr_mg3_rockets - G->mg3mt_n;
		// VR_Test_Check(fired >= 2 && fired == floor(fired / 2) * 2, sprintf("volleys of two rockets (%g)", fired));
		t0 = fired >= 2.0f;
		if (QI (t0))
		{
			t1 = qbi::floor (fired / 2.0f) * 2.0f;
			t1 = fired == t1;
		}
		t0 = t0 && t1;
		bi::sprintf (qstr::volleys_of_two_rockets_g, fired);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// VR_Test_Check(p.health < mg3mt_h, sprintf("the player hurt (%g -> %g)", mg3mt_h, p.health));
		t0 = E (p)->health < G->mg3mt_h;
		bi::sprintf (qstr::the_player_hurt_g_g, G->mg3mt_h, E (p)->health);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// MG3_MT_Hurt(p, mg3mt_m1, mg3mt_m1.health + 5);
		qc::MG3_MT_Hurt (Ent (p), G->mg3mt_m1, E (G->mg3mt_m1)->health + 5.0f);
		// mg3mt_step = 24; mg3mt_next = time + 2;
		G->mg3mt_step = 24.0f;
		G->mg3mt_next = G->time + 2.0f;
		// return;
		QCPP_LEAVE ();
		return;
	}
	// if(mg3mt_step == 24)
	if (G->mg3mt_step == 24.0f)
	{
		// VR_Test_Check(mg3mt_m1.health <= 0 && mg3mt_m1.model == MG3_OGRE_ROCKET_MDL && mg3mt_m1.frame >= 112 &&
		t0 = E (G->mg3mt_m1)->health <= 0.0f;
		if (QI (t0))
		{
			t1 = QCPP_SEQ (E (G->mg3mt_m1)->model, G->MG3_OGRE_ROCKET_MDL_);
		}
		t0 = t0 && t1;
		if (QI (t0))
		{
			t1 = E (G->mg3mt_m1)->frame >= 112.0f;
		}
		t0 = t0 && t1;
		if (QI (t0))
		{
			// mg3mt_m1.frame <= 135, sprintf("killed: a corpse in its death frames (frame %g)", mg3mt_m1.frame));
			t1 = E (G->mg3mt_m1)->frame <= 135.0f;
		}
		t0 = t0 && t1;
		bi::sprintf (qstr::killed_a_corpse_in_its_death, E (G->mg3mt_m1)->frame);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// float saws = 0;
		saws = 0.0f;
		// entity w = find(world, classname, "thrown_weapon");
		w = bi::find (G->world, fld::classname, qstr::thrown_weapon).ofs ();
		// while(w) { if(w.weapon == WID_CHAINSAW) { saws = saws + 1; } w = find(w, classname, "thrown_weapon"); }
		for (;;)
		{
			QCPP_LOOP ();
			if (!w)
				break;
			if (E (w)->weapon == 14.0f)
			{
				saws = saws + 1.0f;
			}
			w = bi::find (Ent (w), fld::classname, qstr::thrown_weapon).ofs ();
		}
		// VR_Test_Check(saws == 1, sprintf("its chainsaw dropped (%g)", saws));
		t0 = saws == 1.0f;
		bi::sprintf (qstr::its_chainsaw_dropped_g, saws);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// mg3mt_step = 0;
		G->mg3mt_step = 0.0f;
		// MG3_MT_Total();
		qc::MG3_MT_Total ();
		// return;
		QCPP_LEAVE ();
		return;
	}
	// if(mg3mt_step == 30)
	if (G->mg3mt_step == 30.0f)
	{
		// if(!MG3_DemoDog_Available())
		t0 = qc::MG3_DemoDog_Available ();
		if (!QI (t0))
		{
			// dprint("mg3mtest: the Dawn of the Machine data is not there (no demo dog)\n");
			bi::dprint (qstr::mg3mtest_the_dawn_of_the_machine_2);
			// mg3mt_step = 0;
			G->mg3mt_step = 0.0f;
			// return;
			QCPP_LEAVE ();
			return;
		}
		// mg3mt_m1 = MG3_MT_Spawn(p, 35, 192, 0);
		G->mg3mt_m1 = qc::MG3_MT_Spawn (Ent (p), 35.0f, 192.0f, 0.0f);
		// mg3mt_m2 = MG3_MT_Spawn(p, 0, 192, 40); // (a grunt beside it)
		G->mg3mt_m2 = qc::MG3_MT_Spawn (Ent (p), 0.0f, 192.0f, 40.0f);
		// mg3mt_m2.health = 300; // (survives a grenade or two: hurt, not gone)
		QSETF (G->mg3mt_m2, fld::health, 403394, 300.0f);
		// VR_Test_Check(mg3mt_m1.classname == "monster_dog" && mg3mt_m1.vr_mg3_mon == MG3_MON_DEMODOG &&
		t0 = QCPP_SEQ (E (G->mg3mt_m1)->classname, qstr::monster_dog);
		if (QI (t0))
		{
			t1 = E (G->mg3mt_m1)->vr_mg3_mon == qk::MG3_MON_DEMODOG;
		}
		t0 = t0 && t1;
		if (QI (t0))
		{
			// mg3mt_m1.model == MG3_DEMODOG_MDL && mg3mt_m1.health == 25, sprintf("a demo dog (%s %s health %g)",
			t1 = QCPP_SEQ (E (G->mg3mt_m1)->model, G->MG3_DEMODOG_MDL_);
		}
		t0 = t0 && t1;
		if (QI (t0))
		{
			t1 = E (G->mg3mt_m1)->health == 25.0f;
		}
		t0 = t0 && t1;
		// mg3mt_m1.classname, mg3mt_m1.model, mg3mt_m1.health));
		bi::sprintf (qstr::a_demo_dog_s_s_health,
		             E (G->mg3mt_m1)->classname.bits (),
		             E (G->mg3mt_m1)->model.bits (),
		             E (G->mg3mt_m1)->health);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// mg3mt_step = 31; mg3mt_next = time + 0.7;
		G->mg3mt_step = 31.0f;
		G->mg3mt_next = G->time + 0.699999988f;
		// return;
		QCPP_LEAVE ();
		return;
	}
	// if(mg3mt_step == 31)
	if (G->mg3mt_step == 31.0f)
	{
		// mg3mt_n = vr_mg3_demo_grenades;
		G->mg3mt_n = G->vr_mg3_demo_grenades;
		// mg3mt_killed = killed_monsters;
		G->mg3mt_killed = G->killed_monsters;
		// mg3mt_h = mg3mt_m2.health;
		G->mg3mt_h = E (G->mg3mt_m2)->health;
		// mg3mt_total = vr_mg3_demo_blasts;
		G->mg3mt_total = G->vr_mg3_demo_blasts;
		// vr_mg3_demo_watch = mg3mt_m2;
		G->vr_mg3_demo_watch = G->mg3mt_m2;
		// vr_mg3_demo_nearest = 100000;
		G->vr_mg3_demo_nearest = 100000.0f;
		// MG3_MT_Hurt(p, mg3mt_m1, 30); // (a shotgun blast's worth: not a gib for a rottweiler)
		qc::MG3_MT_Hurt (Ent (p), G->mg3mt_m1, 30.0f);
		// VR_Test_Check(vr_mg3_demo_grenades - mg3mt_n >= 3, sprintf("shot dead: its grenades spill (%g)",
		t0 = (G->vr_mg3_demo_grenades - G->mg3mt_n) >= 3.0f;
		// vr_mg3_demo_grenades - mg3mt_n));
		t1 = G->vr_mg3_demo_grenades - G->mg3mt_n;
		bi::sprintf (qstr::shot_dead_its_grenades_spill_g, t1);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// VR_Test_Check(mg3mt_m1.model == "progs/h_dog.mdl" && killed_monsters == mg3mt_killed + 1, sprintf("it burst (%s), "
		t0 = QCPP_SEQ (E (G->mg3mt_m1)->model, qstr::progs_h_dog_mdl);
		if (QI (t0))
		{
			t1 = G->killed_monsters == (G->mg3mt_killed + 1.0f);
		}
		t0 = t0 && t1;
		// "counted (%g -> %g)", mg3mt_m1.model, mg3mt_killed, killed_monsters));
		bi::sprintf (qstr::it_burst_s_counted_g_g, E (G->mg3mt_m1)->model.bits (), G->mg3mt_killed, G->killed_monsters);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// mg3mt_step = 32; mg3mt_next = time + 3.2;
		G->mg3mt_step = 32.0f;
		G->mg3mt_next = G->time + 3.20000005f;
		// return;
		QCPP_LEAVE ();
		return;
	}
	// if(mg3mt_step == 32)
	if (G->mg3mt_step == 32.0f)
	{
		// VR_Test_Check(vr_mg3_demo_blasts - mg3mt_total == vr_mg3_demo_grenades - mg3mt_n, sprintf("its grenades went off (%g)",
		t0 = (G->vr_mg3_demo_blasts - G->mg3mt_total) == (G->vr_mg3_demo_grenades - G->mg3mt_n);
		// vr_mg3_demo_blasts - mg3mt_total));
		bi::sprintf (qstr::its_grenades_went_off_g, G->vr_mg3_demo_blasts - G->mg3mt_total);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// VR_Test_Check(mg3mt_m2.health < mg3mt_h || vr_mg3_demo_nearest > 100, sprintf("the grunt beside it hurt by the "
		t0 = (E (G->mg3mt_m2)->health < G->mg3mt_h) || (G->vr_mg3_demo_nearest > 100.0f);
		// "nearest (%g units off): %g -> %g", vr_mg3_demo_nearest, mg3mt_h, mg3mt_m2.health));
		bi::sprintf (qstr::the_grunt_beside_it_hurt_by, G->vr_mg3_demo_nearest, G->mg3mt_h, E (G->mg3mt_m2)->health);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// vr_mg3_demo_watch = world;
		G->vr_mg3_demo_watch = G->world;
		// if(mg3mt_m2.health > 0) { MG3_MT_Hurt(p, mg3mt_m2, mg3mt_m2.health + 50); }
		if (E (G->mg3mt_m2)->health > 0.0f)
		{
			qc::MG3_MT_Hurt (Ent (p), G->mg3mt_m2, E (G->mg3mt_m2)->health + 50.0f);
		}
		// p.health = 500;
		QSETF (p, fld::health, 403493, 500.0f);
		// mg3mt_h = p.health;
		G->mg3mt_h = E (p)->health;
		// mg3mt_n = vr_mg3_demo_grenades;
		G->mg3mt_n = G->vr_mg3_demo_grenades;
		// mg3mt_m1 = MG3_MT_Spawn(p, 35, 128, 0);
		G->mg3mt_m1 = qc::MG3_MT_Spawn (Ent (p), 35.0f, 128.0f, 0.0f);
		// mg3mt_step = 33; mg3mt_next = time + 0.7;
		G->mg3mt_step = 33.0f;
		G->mg3mt_next = G->time + 0.699999988f;
		// return;
		QCPP_LEAVE ();
		return;
	}
	// if(mg3mt_step == 33)
	if (G->mg3mt_step == 33.0f)
	{
		// entity os3 = self, oo3 = other;
		os3 = G->self.ofs ();
		oo3 = G->other.ofs ();
		// self = mg3mt_m1;
		G->self = G->mg3mt_m1;
		// self.enemy = p;
		QSETI (G->self, fld::enemy, 403511, p);
		// self.velocity = normalize(p.origin - self.origin) * 400;
		v0 = qbi::normalize (E (p)->origin - E (G->self)->origin) * 400.0f;
		QSETV3 (G->self, fld::velocity, 403518, v0);
		// self.flags = self.flags - (self.flags & FL_ONGROUND);
		t0 = E (G->self)->flags - (float)((int)E (G->self)->flags & (int)qk::FL_ONGROUND);
		QSETF (G->self, fld::flags, 403524, t0);
		// other = p;
		G->other = game::Ent (p);
		// Dog_JumpTouch();
		qc::Dog_JumpTouch ();
		// self = os3; other = oo3;
		G->self = game::Ent (os3);
		G->other = game::Ent (oo3);
		// mg3mt_step = 34; mg3mt_next = time + 0.5;
		G->mg3mt_step = 34.0f;
		G->mg3mt_next = G->time + 0.5f;
		// return;
		QCPP_LEAVE ();
		return;
	}
	// if(mg3mt_step == 34)
	if (G->mg3mt_step == 34.0f)
	{
		// VR_Test_Check(mg3mt_m1.health <= 0 && vr_mg3_demo_grenades - mg3mt_n >= 3 && p.health < mg3mt_h,
		t0 = E (G->mg3mt_m1)->health <= 0.0f;
		if (QI (t0))
		{
			t1 = (G->vr_mg3_demo_grenades - G->mg3mt_n) >= 3.0f;
		}
		t0 = t0 && t1;
		if (QI (t0))
		{
			t1 = E (p)->health < G->mg3mt_h;
		}
		t0 = t0 && t1;
		// vr_mg3_demo_grenades - mg3mt_n, mg3mt_h, p.health));
		bi::sprintf (qstr::its_leap_onto_the_player_killed,
		             E (G->mg3mt_m1)->health,
		             G->vr_mg3_demo_grenades - G->mg3mt_n,
		             G->mg3mt_h,
		             E (p)->health);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// mg3mt_h = p.health;
		G->mg3mt_h = E (p)->health;
		// vr_mg3_demo_watch = p;
		G->vr_mg3_demo_watch = game::Ent (p);
		// vr_mg3_demo_nearest = 100000;
		G->vr_mg3_demo_nearest = 100000.0f;
		// mg3mt_step = 37; mg3mt_next = time + 3;
		G->mg3mt_step = 37.0f;
		G->mg3mt_next = G->time + 3.0f;
		// return;
		QCPP_LEAVE ();
		return;
	}
	// if(mg3mt_step == 37)
	if (G->mg3mt_step == 37.0f)
	{
		// vr_mg3_demo_nearest, mg3mt_h, p.health));
		bi::dprint (
		    bi::sprintf (qstr::mg3mtest_its_grenades_at_the_player, G->vr_mg3_demo_nearest, G->mg3mt_h, E (p)->health));
		// vr_mg3_demo_watch = world;
		G->vr_mg3_demo_watch = G->world;
		// mg3mt_step = 35; mg3mt_next = time;
		G->mg3mt_step = 35.0f;
		G->mg3mt_next = G->time;
		// return;
		QCPP_LEAVE ();
		return;
	}
	// if(mg3mt_step == 35)
	if (G->mg3mt_step == 35.0f)
	{
		// mg3mt_m1 = MG3_MT_Spawn(p, 35, 96, 0);
		G->mg3mt_m1 = qc::MG3_MT_Spawn (Ent (p), 35.0f, 96.0f, 0.0f);
		// mg3mt_step = 36; mg3mt_next = time + 0.7;
		G->mg3mt_step = 36.0f;
		G->mg3mt_next = G->time + 0.699999988f;
		// return;
		QCPP_LEAVE ();
		return;
	}
	// if(mg3mt_step == 36)
	if (G->mg3mt_step == 36.0f)
	{
		// mg3mt_n = vr_mg3_demo_grenades;
		G->mg3mt_n = G->vr_mg3_demo_grenades;
		// makevectors('0 1 0' * p.v_angle_y);
		bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (p)->v_angle.y);
		// PositionalHead(mg3mt_m1);
		qc::PositionalHead (G->mg3mt_m1);
		// makevectors('0 1 0' * mg3mt_m1.angles_y);
		bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (G->mg3mt_m1)->angles.y);
		// vector head = mg3mt_m1.origin + v_forward * xHeadForward + '0 0 1' * xHeadUp;
		v0 = E (G->mg3mt_m1)->origin + (G->v_forward * G->xHeadForward);
		head = v0 + (glm::vec3 (0.0f, 0.0f, 1.0f) * G->xHeadUp);
		// makevectors('0 1 0' * p.v_angle_y);
		bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (p)->v_angle.y);
		// float armed = VR_Decap_Arm(mg3mt_m1, p, head, v_right * 400, QVR_DECAP_SWING);
		armed_77513 = qc::VR_Decap_Arm (G->mg3mt_m1, Ent (p), head, G->v_right * 400.0f, qk::QVR_DECAP_SWING);
		// MG3_MT_Hurt(p, mg3mt_m1, 30);
		qc::MG3_MT_Hurt (Ent (p), G->mg3mt_m1, 30.0f);
		// VR_Decap_After(mg3mt_m1);
		qc::VR_Decap_After (G->mg3mt_m1);
		// VR_Test_Check(armed && mg3mt_m1.vr_headless && mg3mt_m1.model == MG3_DEMODOG_MDL && vr_mg3_demo_grenades - mg3mt_n >= 3,
		t0 = armed_77513 && E (G->mg3mt_m1)->vr_headless;
		if (QI (t0))
		{
			t1 = QCPP_SEQ (E (G->mg3mt_m1)->model, G->MG3_DEMODOG_MDL_);
		}
		t0 = t0 && t1;
		if (QI (t0))
		{
			t1 = (G->vr_mg3_demo_grenades - G->mg3mt_n) >= 3.0f;
		}
		t0 = t0 && t1;
		// sprintf("beheaded: grenades %g, it lies headless (%s headless %g)", vr_mg3_demo_grenades - mg3mt_n,
		// mg3mt_m1.model, mg3mt_m1.vr_headless));
		bi::sprintf (qstr::beheaded_grenades_g_it_lies_headless,
		             G->vr_mg3_demo_grenades - G->mg3mt_n,
		             E (G->mg3mt_m1)->model.bits (),
		             E (G->mg3mt_m1)->vr_headless);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// mg3mt_step = 0;
		G->mg3mt_step = 0.0f;
		// MG3_MT_Total();
		qc::MG3_MT_Total ();
		// return;
		QCPP_LEAVE ();
		return;
	}
	// if(mg3mt_step == 40)
	if (G->mg3mt_step == 40.0f)
	{
		// if(!MG3_RKnight_Available())
		t0 = qc::MG3_RKnight_Available ();
		if (!QI (t0))
		{
			// dprint("mg3mtest: the Dawn of the Machine data is not there (no ranged knight)\n");
			bi::dprint (qstr::mg3mtest_the_dawn_of_the_machine_3);
			// mg3mt_step = 0;
			G->mg3mt_step = 0.0f;
			// return;
			QCPP_LEAVE ();
			return;
		}
		// mg3mt_m1 = MG3_MT_Spawn(p, 36, 256, 0);
		G->mg3mt_m1 = qc::MG3_MT_Spawn (Ent (p), 36.0f, 256.0f, 0.0f);
		// VR_Test_Check(mg3mt_m1.classname == "monster_ranged_knight" && mg3mt_m1.vr_mg3_mon == MG3_MON_RANGED_KNIGHT &&
		t0 = QCPP_SEQ (E (G->mg3mt_m1)->classname, qstr::monster_ranged_knight);
		if (QI (t0))
		{
			t1 = E (G->mg3mt_m1)->vr_mg3_mon == G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
		}
		t0 = t0 && t1;
		if (QI (t0))
		{
			// mg3mt_m1.model == MG3_RKNIGHT_MDL && mg3mt_m1.health == 250 && !mg3mt_m1.th_melee, sprintf("a ranged knight "
			t1 = QCPP_SEQ (E (G->mg3mt_m1)->model, G->MG3_RKNIGHT_MDL_);
		}
		t0 = t0 && t1;
		if (QI (t0))
		{
			t1 = E (G->mg3mt_m1)->health == 250.0f;
		}
		t0 = (t0 && t1) && !(E (G->mg3mt_m1)->th_melee);
		// "(%s %s health %g, no melee)", mg3mt_m1.classname, mg3mt_m1.model, mg3mt_m1.health));
		bi::sprintf (qstr::a_ranged_knight_s_s_health,
		             E (G->mg3mt_m1)->classname.bits (),
		             E (G->mg3mt_m1)->model.bits (),
		             E (G->mg3mt_m1)->health);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// VR_Test_Check(PositionalHead(mg3mt_m1) && xHeadUp == 33 && xHeadForward == 7 && VR_Decap_HeadModel(mg3mt_m1) ==
		t0 = qc::PositionalHead (G->mg3mt_m1);
		t0 = t0 && (G->xHeadUp == 33.0f);
		t1 = G->xHeadForward == 7.0f;
		t0 = t0 && t1;
		if (QI (t0))
		{
			// "progs/h_hellkn.mdl", sprintf("its own head zone (%g up, %g forward, %g wide), the death knight's head",
			t1 = QCPP_SEQ (qc::VR_Decap_HeadModel (G->mg3mt_m1), qstr::progs_h_hellkn_mdl);
		}
		t0 = t0 && t1;
		// xHeadUp, xHeadForward, xHeadRadius));
		bi::sprintf (qstr::its_own_head_zone_g_up_2, G->xHeadUp, G->xHeadForward, G->xHeadRadius);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// mg3mt_step = 41; mg3mt_next = time + 1;
		G->mg3mt_step = 41.0f;
		G->mg3mt_next = G->time + 1.0f;
		// return;
		QCPP_LEAVE ();
		return;
	}
	// if(mg3mt_step == 41)
	if (G->mg3mt_step == 41.0f)
	{
		// p.health = 500;
		QSETF (p, fld::health, 403708, 500.0f);
		// mg3mt_h = p.health;
		G->mg3mt_h = E (p)->health;
		// mg3mt_n = vr_mg3_diamonds;
		G->mg3mt_n = G->vr_mg3_diamonds;
		// mg3mt_m1.enemy = p;
		QSETI (G->mg3mt_m1, fld::enemy, 403712, p);
		// entity os4 = self;
		os4 = G->self.ofs ();
		// self = mg3mt_m1;
		G->self = G->mg3mt_m1;
		// ai_face();
		qc::ai_face (game::self ());
		// rknight_magicc1();
		game::playFrame (G->rknight_magicc1);
		// self = os4;
		G->self = game::Ent (os4);
		// mg3mt_step = 42; mg3mt_next = time + 0.8;
		G->mg3mt_step = 42.0f;
		G->mg3mt_next = G->time + 0.800000012f;
		// return;
		QCPP_LEAVE ();
		return;
	}
	// if(mg3mt_step == 42)
	if (G->mg3mt_step == 42.0f)
	{
		// entity d = find(world, classname, "knightspike");
		d = bi::find (G->world, fld::classname, qstr::knightspike).ofs ();
		// VR_Test_Check(d != world && d.model == MG3_DIAMOND_MDL && d.owner == mg3mt_m1 && VR_Deflect_IsProjectile(d),
		t0 = d != G->world.ofs ();
		if (QI (t0))
		{
			t1 = QCPP_SEQ (E (d)->model, G->MG3_DIAMOND_MDL_);
		}
		t0 = t0 && t1;
		if (QI (t0))
		{
			t1 = E (d)->owner == G->mg3mt_m1;
		}
		t0 = (t0 && t1) && qc::VR_Deflect_IsProjectile (Ent (d));
		// sprintf("a diamond in flight, a monster's missile to bat (%s)", d.model));
		bi::sprintf (qstr::a_diamond_in_flight_a_monster, E (d)->model.bits ());
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// mg3mt_step = 43; mg3mt_next = time + 1.5;
		G->mg3mt_step = 43.0f;
		G->mg3mt_next = G->time + 1.5f;
		// return;
		QCPP_LEAVE ();
		return;
	}
	// if(mg3mt_step == 43)
	if (G->mg3mt_step == 43.0f)
	{
		// float fan = vr_mg3_diamonds - mg3mt_n;
		fan = G->vr_mg3_diamonds - G->mg3mt_n;
		// VR_Test_Check(fan >= 6, sprintf("a fan of six diamonds (%g so far)", fan));
		t0 = fan >= 6.0f;
		bi::sprintf (qstr::a_fan_of_six_diamonds_g, fan);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// VR_Test_Check(p.health < mg3mt_h, sprintf("the player hurt (%g -> %g)", mg3mt_h, p.health));
		t0 = E (p)->health < G->mg3mt_h;
		bi::sprintf (qstr::the_player_hurt_g_g, G->mg3mt_h, E (p)->health);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// MG3_MT_Hurt(p, mg3mt_m1, mg3mt_m1.health + 5);
		qc::MG3_MT_Hurt (Ent (p), G->mg3mt_m1, E (G->mg3mt_m1)->health + 5.0f);
		// mg3mt_m2 = MG3_MT_Spawn(p, 36, 160, 48);
		G->mg3mt_m2 = qc::MG3_MT_Spawn (Ent (p), 36.0f, 160.0f, 48.0f);
		// mg3mt_step = 44; mg3mt_next = time + 2;
		G->mg3mt_step = 44.0f;
		G->mg3mt_next = G->time + 2.0f;
		// return;
		QCPP_LEAVE ();
		return;
	}
	// if(mg3mt_step == 44)
	if (G->mg3mt_step == 44.0f)
	{
		// VR_Test_Check(mg3mt_m1.health <= 0 && mg3mt_m1.model == MG3_RKNIGHT_MDL && mg3mt_m1.frame >= 42 && mg3mt_m1.frame <= 62,
		t0 = E (G->mg3mt_m1)->health <= 0.0f;
		if (QI (t0))
		{
			t1 = QCPP_SEQ (E (G->mg3mt_m1)->model, G->MG3_RKNIGHT_MDL_);
		}
		t0 = t0 && t1;
		if (QI (t0))
		{
			t1 = E (G->mg3mt_m1)->frame >= 42.0f;
		}
		t0 = t0 && t1;
		if (QI (t0))
		{
			t1 = E (G->mg3mt_m1)->frame <= 62.0f;
		}
		t0 = t0 && t1;
		// sprintf("killed: a corpse in its death frames (frame %g)", mg3mt_m1.frame));
		bi::sprintf (qstr::killed_a_corpse_in_its_death, E (G->mg3mt_m1)->frame);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// MG3_MT_Hurt(p, mg3mt_m2, mg3mt_m2.health + 100);
		qc::MG3_MT_Hurt (Ent (p), G->mg3mt_m2, E (G->mg3mt_m2)->health + 100.0f);
		// VR_Test_Check(mg3mt_m2.model == "progs/h_hellkn.mdl", sprintf("another gibbed: the death knight's head (%s)",
		t0 = QCPP_SEQ (E (G->mg3mt_m2)->model, qstr::progs_h_hellkn_mdl);
		// mg3mt_m2.model));
		bi::sprintf (qstr::another_gibbed_the_death_knight_s, E (G->mg3mt_m2)->model.bits ());
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// mg3mt_step = 0;
		G->mg3mt_step = 0.0f;
		// MG3_MT_Total();
		qc::MG3_MT_Total ();
		// return;
		QCPP_LEAVE ();
		return;
	}
	// if(mg3mt_step == 10)
	if (G->mg3mt_step == 10.0f)
	{
		// cvar_set("vr_test_spawn_flags", ftos(MG3_CORPSE_A));
		bi::cvar_set (qstr::vr_test_spawn_flags, Str (QI (bi::ftos (qk::MG3_CORPSE_A).bits ())));
		// mg3mt_m1 = MG3_MT_Spawn(p, 33, 128, 0);
		G->mg3mt_m1 = qc::MG3_MT_Spawn (Ent (p), 33.0f, 128.0f, 0.0f);
		// cvar_set("vr_test_spawn_flags", "0");
		bi::cvar_set (qstr::vr_test_spawn_flags, qstr::n0);
		// mg3mt_step = 11; mg3mt_next = time + 1.5;
		G->mg3mt_step = 11.0f;
		G->mg3mt_next = G->time + 1.5f;
		// return;
		QCPP_LEAVE ();
		return;
	}
	// if(mg3mt_step == 11)
	if (G->mg3mt_step == 11.0f)
	{
		// VR_Test_Check(mg3mt_m1.solid == SOLID_NOT && mg3mt_m1.frame == MG3_HKNIGHT_DEATH1 + 11 && mg3mt_m1.health > 0,
		t0 = E (G->mg3mt_m1)->solid == qk::SOLID_NOT;
		if (QI (t0))
		{
			t1 = E (G->mg3mt_m1)->frame == 53.0f;
		}
		t0 = t0 && t1;
		if (QI (t0))
		{
			t1 = E (G->mg3mt_m1)->health > 0.0f;
		}
		t0 = t0 && t1;
		// mg3mt_m1.health));
		bi::sprintf (qstr::the_death_knight_lies_as_a, E (G->mg3mt_m1)->solid, E (G->mg3mt_m1)->frame, E (G->mg3mt_m1)->health);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// entity os = self;
		os = G->self.ofs ();
		// self = mg3mt_m1;
		G->self = G->mg3mt_m1;
		// activator = p;
		G->activator = game::Ent (p);
		// monster_use();
		qc::monster_use (game::self ());
		// self = os;
		G->self = game::Ent (os);
		// mg3mt_step = 12; mg3mt_next = time + 2.5;
		G->mg3mt_step = 12.0f;
		G->mg3mt_next = G->time + 2.5f;
		// return;
		QCPP_LEAVE ();
		return;
	}
	// if(mg3mt_step == 12)
	if (G->mg3mt_step == 12.0f)
	{
		// VR_Test_Check(mg3mt_m1.solid == SOLID_SLIDEBOX && mg3mt_m1.th_pain == hknight_pain && mg3mt_m1.th_run == hknight_run1 &&
		t0 = E (G->mg3mt_m1)->solid == G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
		if (QI (t0))
		{
			t1 = E (G->mg3mt_m1)->th_pain == G->hknight_pain;
		}
		t0 = t0 && t1;
		if (QI (t0))
		{
			t1 = E (G->mg3mt_m1)->th_run == G->hknight_run1;
		}
		t0 = t0 && t1;
		if (QI (t0))
		{
			// (mg3mt_m1.frame < MG3_HKNIGHT_DEATH1 || mg3mt_m1.frame > MG3_HKNIGHT_DEATHB1 + 8),
			t1 = E (G->mg3mt_m1)->frame < qk::MG3_HKNIGHT_DEATH1 || E (G->mg3mt_m1)->frame > 62.0f;
		}
		t0 = t0 && t1;
		// sprintf("woken, he rose and fights (solid %g frame %g)", mg3mt_m1.solid, mg3mt_m1.frame));
		bi::sprintf (qstr::woken_he_rose_and_fights_solid, E (G->mg3mt_m1)->solid, E (G->mg3mt_m1)->frame);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// MG3_MT_Hurt(p, mg3mt_m1, mg3mt_m1.health + 5);
		qc::MG3_MT_Hurt (Ent (p), G->mg3mt_m1, E (G->mg3mt_m1)->health + 5.0f);
		// VR_Test_Check(mg3mt_m1.classname == "monster_demon1", "killed, he bursts into a fiend");
		qc::VR_Test_Check (float (QCPP_SEQ (E (G->mg3mt_m1)->classname, qstr::monster_demon1)),
		                   qstr::killed_he_bursts_into_a_fiend);
		// mg3mt_step = 0;
		G->mg3mt_step = 0.0f;
		// MG3_MT_Total();
		qc::MG3_MT_Total ();
		// return;
		QCPP_LEAVE ();
		return;
	}
	// mg3mt_step = 0;
	G->mg3mt_step = 0.0f;
	// };
	QCPP_LEAVE ();
	return;
}

// vr_mg3_monsters_test.qc:473
void MG3_MT_KillInfected ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_MT_KillInfected);
	float killed, n, turned, t0, t1;
	int p, e, nx;
	// entity p = VR_Player();
	p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	// float killed = killed_monsters, n = 0, turned = vr_mg3_infected_turned;
	killed = G->killed_monsters;
	n = 0.0f;
	turned = G->vr_mg3_infected_turned;
	// entity e = nextent(world);
	e = bi::nextent (G->world).ofs ();
	// while(e)
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		// entity nx = nextent(e);
		nx = bi::nextent (Ent (e)).ofs ();
		// if(e.vr_mg3_infected && e.health > 0 && e.takedamage)
		t0 = E (e)->vr_mg3_infected;
		t1 = t0 != 0.0f;
		if (QI (t1))
		{
			t1 = E (e)->health > 0.0f;
		}
		t0 = t0 && t1;
		if (t0 && E (e)->takedamage)
		{
			// n = n + 1;
			n = n + 1.0f;
			// MG3_MT_Hurt(p, e, e.health + 5);
			qc::MG3_MT_Hurt (Ent (p), Ent (e), E (e)->health + 5.0f);
		}
		// e = nx;
		e = nx;
	}
	// }
	// VR_Test_Check(vr_mg3_infected_turned - turned == n && killed_monsters == killed, sprintf("the map's %g infected killed: "
	t0 = ((G->vr_mg3_infected_turned - turned) == n) && (G->killed_monsters == killed);
	// "%g turned, kills %g -> %g", n, vr_mg3_infected_turned - turned, killed, killed_monsters));
	bi::sprintf (qstr::the_map_s_g_infected_killed, n, G->vr_mg3_infected_turned - turned, killed, G->killed_monsters);
	qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
	// MG3_MT_Total();
	qc::MG3_MT_Total ();
	// };
}

// vr_mg3_monsters_test.qc:493
void MG3_MonstersTestFrame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_MonstersTestFrame);
	float request, t0;
	int os, oo, oa, oldself, oldother, oldact;
	// if(mg3mt_step && time >= mg3mt_next)
	if (G->mg3mt_step && (G->time >= G->mg3mt_next))
	{
		// entity os = self, oo = other, oa = activator;
		os = G->self.ofs ();
		oo = G->other.ofs ();
		oa = G->activator.ofs ();
		// MG3_MT_Step();
		qc::MG3_MT_Step ();
		// self = os; other = oo; activator = oa;
		G->self = game::Ent (os);
		G->other = game::Ent (oo);
		G->activator = game::Ent (oa);
	}
	// float request = cvar_hget(cvarh_vr_mg3_mtest);
	request = qbi::cvar_hget (G->cvarh_vr_mg3_mtest);
	// if(!request) return;
	if (!QI (request))
	{
		return;
	}
	// cvar_set("vr_mg3_mtest", "0");
	bi::cvar_set (qstr::vr_mg3_mtest, qstr::n0);
	// if(!VR_Player()) return;
	t0 = bi::find (G->world, fld::classname, qstr::player).bits ();
	if (!QI (t0))
	{
		return;
	}
	// entity oldself = self, oldother = other, oldact = activator;
	oldself = G->self.ofs ();
	oldother = G->other.ofs ();
	oldact = G->activator.ofs ();
	// if(request == 1) MG3_MT_Report();
	switch (qcpp_case (request))
	{
		case 1:
			qc::MG3_MT_Report ();
			// else if(request == 2) { mg3mt_step = 1; mg3mt_next = time; }
			break;
		case 2:
			G->mg3mt_step = 1.0f;
			G->mg3mt_next = G->time;
			// else if(request == 3) { mg3mt_step = 10; mg3mt_next = time; }
			break;
		case 3:
			G->mg3mt_step = 10.0f;
			G->mg3mt_next = G->time;
			// else if(request == 4) MG3_MT_KillInfected();
			break;
		case 4:
			qc::MG3_MT_KillInfected ();
			// else if(request == 5) { mg3mt_step = 20; mg3mt_next = time; }
			break;
		case 5:
			G->mg3mt_step = 20.0f;
			G->mg3mt_next = G->time;
			// else if(request == 6) { mg3mt_step = 30; mg3mt_next = time; }
			break;
		case 6:
			G->mg3mt_step = 30.0f;
			G->mg3mt_next = G->time;
			// else if(request == 7) { mg3mt_step = 40; mg3mt_next = time; }
			break;
		case 7:
			G->mg3mt_step = 40.0f;
			G->mg3mt_next = G->time;
			break;
	}
	// self = oldself; other = oldother; activator = oldact;
	G->self = game::Ent (oldself);
	G->other = game::Ent (oldother);
	G->activator = game::Ent (oldact);
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void MG3_MT_Total ()
{
	float* const qg = qcvm->globals;
	qc::MG3_MT_Total ();
	QCPP_DONEG ();
}
void MG3_MT_Spawn ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::MG3_MT_Spawn (Ent (I (OFS_PARM0)), F (OFS_PARM1), F (OFS_PARM2), F (OFS_PARM3)).ofs ();
}
void MG3_MT_Report ()
{
	float* const qg = qcvm->globals;
	qc::MG3_MT_Report ();
	QCPP_DONEG ();
}
void MG3_MT_Hurt ()
{
	float* const qg = qcvm->globals;
	qc::MG3_MT_Hurt (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), F (OFS_PARM2));
	QCPP_DONEG ();
}
void MG3_MT_CheckTurned ()
{
	float* const qg = qcvm->globals;
	qc::MG3_MT_CheckTurned (Ent (I (OFS_PARM0)), Str (I (OFS_PARM1)), Str (I (OFS_PARM2)), Str (I (OFS_PARM3)), F (OFS_PARM4));
	QCPP_DONEG ();
}
void MG3_MT_Drops ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::MG3_MT_Drops (Ent (I (OFS_PARM0)));
}
void MG3_MT_AllDrops ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::MG3_MT_AllDrops ();
}
void MG3_MT_CheckDrop ()
{
	float* const qg = qcvm->globals;
	qc::MG3_MT_CheckDrop (Ent (I (OFS_PARM0)), Str (I (OFS_PARM1)), F (OFS_PARM2), F (OFS_PARM3));
	QCPP_DONEG ();
}
void MG3_MT_Step ()
{
	float* const qg = qcvm->globals;
	qc::MG3_MT_Step ();
	QCPP_DONEG ();
}
void MG3_MT_KillInfected ()
{
	float* const qg = qcvm->globals;
	qc::MG3_MT_KillInfected ();
	QCPP_DONEG ();
}
void MG3_MonstersTestFrame ()
{
	float* const qg = qcvm->globals;
	qc::MG3_MonstersTestFrame ();
	QCPP_DONEG ();
}
} // namespace qct

#endif // QVR_TESTS
