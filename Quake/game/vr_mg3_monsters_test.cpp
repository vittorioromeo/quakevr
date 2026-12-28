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
#include "vr/vr_weapon_ids.h"

#ifdef QVR_TESTS

namespace
{
namespace fld
{
constexpr int angles_y = 20;
constexpr int classname = 28;
constexpr int health = 48;
constexpr int enemy = 75;
constexpr int velocity = 16;
constexpr int flags = 76;
} // namespace fld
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
constexpr int wpnthrow_touch = 3017;
constexpr int demon_die = 5008;
constexpr int hknight_run1 = 5358;
constexpr int hknight_pain = 5497;
constexpr int ogre_nail1 = 5671;
constexpr int zombie_die = 6456;
constexpr int MG3_HKnight_Lie = 8514;
constexpr int rknight_magicc1 = 8654;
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
	qc::VR_Test_VerdictPart (qstr::total);
	qc::VR_Test_Begin (qstr::mg3mtest);
}

// vr_mg3_monsters_test.qc:37
Ent MG3_MT_Spawn (Ent p, float xChoice, float xDist, float xSide)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_MT_Spawn);
	bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (p)->v_angle.y);
	glm::vec3 v0 = E (p)->origin + (G->v_forward * xDist);
	int m = qc::VR_Test_Spawn (p, xChoice, v0 + (G->v_right * xSide), -1.0f).ofs ();
	if (!m)
	{
		return Ent (m);
	}
	QSETF (m, fld::angles_y, 402624, E (p)->v_angle.y + 180.0f);
	return Ent (m);
}

// vr_mg3_monsters_test.qc:49
void MG3_MT_Report ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_MT_Report);
	float n1 = 0.0f;
	float n2 = 0.0f;
	float n3 = 0.0f;
	float n4 = 0.0f;
	float n5 = 0.0f;
	float n6 = 0.0f;
	float n7 = 0.0f;
	int e = bi::nextent (G->world).ofs ();
	while (frame.turn () && e)
	{
		if ((E (e)->th_stand == game::Fn (fnum::MG3_HKnight_Lie)) && (E (e)->solid == qk::SOLID_NOT))
		{
			n4 = n4 + 1.0f;
		}
		if ((E (e)->vr_mg3_mon == qk::MG3_MON_ROCKET_OGRE) && (E (e)->health > 0.0f))
		{
			n5 = n5 + 1.0f;
		}
		if ((E (e)->vr_mg3_mon == qk::MG3_MON_DEMODOG) && (E (e)->health > 0.0f))
		{
			n6 = n6 + 1.0f;
		}
		if ((E (e)->vr_mg3_mon == qk::MG3_MON_RANGED_KNIGHT) && (E (e)->health > 0.0f))
		{
			n7 = n7 + 1.0f;
		}
		if (E (e)->vr_mg3_infected == qk::MG3_INFECTED_ZOMBIE)
		{
			n1 = n1 + 1.0f;
		}
		else if (E (e)->vr_mg3_infected == qk::MG3_INFECTED_FIEND)
		{
			n2 = n2 + 1.0f;
		}
		int t0 = QI ((float)((int)E (e)->flags & (int)qk::FL_MONSTER));
		if (QF (t0) && (QF (t0) != 0.0f) && (E (e)->health > 0.0f))
		{
			n3 = n3 + 1.0f;
		}
		e = bi::nextent (Ent (e)).ofs ();
	}
	bi::dprint (bi::sprintf (qstr::mg3mtest_report_map_s_campaign_g,
	                         G->mapname,
	                         qbi::cvar_hget (G->cvarh_vr_campaign),
	                         n1,
	                         n2,
	                         n4,
	                         G->vr_mg3_infected_turned));
	bi::dprint (bi::sprintf (qstr::mg3mtest_monsters_alive_g_killed_g, n3, G->killed_monsters, G->total_monsters));
	bi::dprint (bi::sprintf (qstr::mg3mtest_the_rising_death_knight_s, qc::MG3_Infected_RiseSound ().bits ()));
	bi::dprint (bi::sprintf (qstr::mg3mtest_rocket_ogres_g_demo_dogs, n5, n6, n7));
}

// vr_mg3_monsters_test.qc:72
void MG3_MT_Hurt (Ent p, Ent m, float xDamage)
{
	const FnFrame frame (fnum::MG3_MT_Hurt);
	qc::T_Damage (m, p, p, xDamage);
}

// vr_mg3_monsters_test.qc:77
void MG3_MT_CheckTurned (Ent m, Str xFrom, Str xClass, Str xModel, float xHealth)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_MT_CheckTurned);
	int t0 = QI (QCPP_SEQ (E (m)->classname, xClass) && QCPP_SEQ (E (m)->model, xModel) && (E (m)->health == xHealth) &&
	             !E (m)->vr_mg3_infected && (E (m)->solid == qk::SOLID_SLIDEBOX) &&
	             (E (m)->takedamage == qk::DAMAGE_AIM) && !E (m)->vr_headless);
	bi::sprintf (qstr::s_burst_into_a_s_s,
	             xFrom,
	             xClass,
	             E (m)->classname.bits (),
	             E (m)->model.bits (),
	             E (m)->health,
	             E (m)->solid);
	qc::VR_Test_Check (QF (t0), Str (QI (F (OFS_RETURN))));
}

// vr_mg3_monsters_test.qc:86
float MG3_MT_Drops (Ent m)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_MT_Drops);
	float n = 0.0f;
	G->mg3mt_drop = G->world;
	int t = bi::find (G->world, fld::classname, qstr::thrown_weapon).ofs ();
	while (frame.turn () && t)
	{
		if (E (t)->owner == m)
		{
			n = n + 1.0f;
			G->mg3mt_drop = game::Ent (t);
		}
		t = bi::find (Ent (t), fld::classname, qstr::thrown_weapon).ofs ();
	}
	return n;
}

// vr_mg3_monsters_test.qc:101
float MG3_MT_AllDrops ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_MT_AllDrops);
	float n = 0.0f;
	int t = bi::find (G->world, fld::classname, qstr::thrown_weapon).ofs ();
	while (frame.turn () && t)
	{
		n = n + 1.0f;
		t = bi::find (Ent (t), fld::classname, qstr::thrown_weapon).ofs ();
	}
	return n;
}

// vr_mg3_monsters_test.qc:113
void MG3_MT_CheckDrop (Ent m, Str xFrom, float xWid, float xFlags)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_MT_CheckDrop);
	float t1 = F (77508); // (read before written on a path: the VM's slot)
	float n = qc::MG3_MT_Drops (m);
	int w = G->mg3mt_drop.ofs ();
	float t0 = n == 1.0f;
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
		t1 = E (w)->touch == game::Fn (fnum::wpnthrow_touch);
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		t1 = E (E (w)->weaponinst)->wi_clip;
		t1 = t1 == qc::WeaponIdToBaseClipSize (xWid);
	}
	t0 = t0 && t1 && (qbi::vlen (E (w)->origin - E (m)->origin) < 96.0f) &&
	     (QCPP_SEQ (E (m)->model, qstr::progs_zombie_mdl) || QCPP_SEQ (E (m)->model, qstr::progs_demon_mdl));
	bi::sprintf (qstr::s_dropped_his_weapon_as_he,
	             xFrom,
	             n,
	             w ? E (w)->model.id () : qstr::none.id (),
	             E (w)->weaponflags,
	             E (QI (E (w)->weaponinst.bits ()))->wi_clip,
	             w ? qbi::vlen (E (w)->origin - E (m)->origin) : -1.0f,
	             E (m)->model.bits ());
	qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
}

// vr_mg3_monsters_test.qc:124
void MG3_MT_Step ()
{
	QCPP_ENTERF (8675);
	float t1 = F (86367); // (read before written on a path: the VM's slot)
	float t0;
	int p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	if (!p)
	{
		G->mg3mt_step = 0.0f;
		QCPP_LEAVE ();
		return;
	}
	if (G->mg3mt_step == 1.0f)
	{
		G->mg3mt_total = G->total_monsters;
		// (in a line ahead: e1m1's start corridor, MG3's map rooms)
		G->mg3mt_m1 = qc::MG3_MT_Spawn (Ent (p), 30.0f, 96.0f, 0.0f);
		G->mg3mt_m2 = qc::MG3_MT_Spawn (Ent (p), 31.0f, 176.0f, 0.0f);
		G->mg3mt_m3 = qc::MG3_MT_Spawn (Ent (p), 32.0f, 256.0f, 0.0f);
		G->mg3mt_m4 = qc::MG3_MT_Spawn (Ent (p), 33.0f, 336.0f, 0.0f);
		t0 = G->total_monsters == (G->mg3mt_total + 4.0f);
		bi::sprintf (qstr::four_infected_counted_among_the_monsters, G->mg3mt_total, G->total_monsters);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		qc::VR_Test_Check (float (QCPP_SEQ (E (G->mg3mt_m1)->classname, qstr::monster_army) &&
		                          (E (G->mg3mt_m1)->vr_mg3_infected == qk::MG3_INFECTED_ZOMBIE) &&
		                          QCPP_SEQ (E (G->mg3mt_m2)->classname, qstr::monster_knight) &&
		                          QCPP_SEQ (E (G->mg3mt_m3)->classname, qstr::monster_enforcer) &&
		                          QCPP_SEQ (E (G->mg3mt_m4)->classname, qstr::monster_hell_knight) &&
		                          (E (G->mg3mt_m4)->vr_mg3_infected == qk::MG3_INFECTED_FIEND)),
		                   qstr::they_are_a_grunt_a_knight);
		// (they start: walkmonster_start_go)
		G->mg3mt_step = 5.0f;
		G->mg3mt_next = G->time + 0.699999988f;
		QCPP_LEAVE ();
		return;
	}
	if (G->mg3mt_step == 5.0f)
	{
		// (vr_ragdoll 1: the grunt down as a ragdoll, killed down there)
		G->mg3mt_kd = qc::VR_Knockdown_Start (G->mg3mt_m1);
		bi::dprint (bi::sprintf (qstr::mg3mtest_the_infected_grunt_knocked_down, G->mg3mt_kd));
		G->mg3mt_step = 2.0f;
		G->mg3mt_next = G->time + 1.0f;
		QCPP_LEAVE ();
		return;
	}
	if (G->mg3mt_step == 2.0f)
	{
		G->mg3mt_killed = G->killed_monsters;
		float turned = G->vr_mg3_infected_turned;
		qc::MG3_MT_Hurt (Ent (p), G->mg3mt_m1, E (G->mg3mt_m1)->health + 5.0f);
		bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (p)->v_angle.y);
		float armed = qc::VR_Decap_Arm (G->mg3mt_m2,
		                                Ent (p),
		                                E (G->mg3mt_m2)->origin + glm::vec3 (0.0f, 0.0f, 20.0f),
		                                G->v_right * 400.0f,
		                                qk::QVR_DECAP_SWING);
		qc::MG3_MT_Hurt (Ent (p), G->mg3mt_m2, E (G->mg3mt_m2)->health + 5.0f);
		qc::VR_Decap_After (G->mg3mt_m2);
		t0 = armed && (E (G->mg3mt_m2)->health > 0.0f) && !E (G->mg3mt_m2)->vr_headless &&
		     QCPP_SEQ (E (G->mg3mt_m2)->classname, qstr::monster_zombie);
		bi::sprintf (qstr::a_beheading_cut_bursts_the_knight, armed, E (G->mg3mt_m2)->health, E (G->mg3mt_m2)->vr_headless);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		t0 = ((E (G->mg3mt_m1)->vr_knockdown == 0.0f) && (E (G->mg3mt_m1)->solid == qk::SOLID_SLIDEBOX)) &&
		     E (G->mg3mt_m1)->movetype == qk::MOVETYPE_STEP;
		bi::sprintf (qstr::the_grunt_killed_down_knocked_down,
		             G->mg3mt_kd,
		             E (G->mg3mt_m1)->vr_knockdown,
		             E (G->mg3mt_m1)->solid);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		qc::MG3_MT_Hurt (Ent (p), G->mg3mt_m3, E (G->mg3mt_m3)->health + 5.0f);
		qc::MG3_MT_Hurt (Ent (p), G->mg3mt_m4, E (G->mg3mt_m4)->health + 5.0f);
		t0 = G->vr_mg3_infected_turned == (turned + 4.0f);
		bi::sprintf (qstr::four_turned_g, G->vr_mg3_infected_turned - turned);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		t0 = G->killed_monsters == G->mg3mt_killed;
		bi::sprintf (qstr::no_kill_counted_for_the_bursts, G->mg3mt_killed, G->killed_monsters);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		qc::MG3_MT_CheckTurned (G->mg3mt_m1, qstr::the_grunt, qstr::monster_zombie, qstr::progs_zombie_mdl, 60.0f);
		qc::MG3_MT_CheckTurned (G->mg3mt_m2, qstr::the_knight, qstr::monster_zombie, qstr::progs_zombie_mdl, 60.0f);
		qc::MG3_MT_CheckTurned (G->mg3mt_m3, qstr::the_enforcer, qstr::monster_demon1, qstr::progs_demon_mdl, 300.0f);
		qc::MG3_MT_CheckTurned (G->mg3mt_m4, qstr::the_death_knight, qstr::monster_demon1, qstr::progs_demon_mdl, 300.0f);
		qc::MG3_MT_CheckDrop (G->mg3mt_m1, qstr::the_grunt, WID_GRUNTGUN, 0.0f);
		qc::MG3_MT_CheckDrop (G->mg3mt_m2, qstr::the_knight, WID_SWORD, 0.0f);
		qc::MG3_MT_CheckDrop (G->mg3mt_m3, qstr::the_enforcer, WID_ENFRIFLE, 0.0f);
		qc::MG3_MT_CheckDrop (G->mg3mt_m4, qstr::the_death_knight, WID_SWORD, qk::QVR_WPNFLAG_USE_SECONDARY_AMMO);
		t0 = (E (G->mg3mt_m3)->maxs.x == 16.0f) && (E (G->mg3mt_m1)->maxs.x == 12.0f || E (G->mg3mt_m1)->maxs.x == 16.0f);
		bi::sprintf (qstr::their_boxes_the_fiend_s_and, E (G->mg3mt_m3)->maxs, E (G->mg3mt_m1)->maxs);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		G->mg3mt_step = 3.0f;
		G->mg3mt_next = G->time + 1.5f;
		QCPP_LEAVE ();
		return;
	}
	if (G->mg3mt_step == 3.0f)
	{
		t0 = (E (G->mg3mt_m1)->health > 0.0f) && (E (G->mg3mt_m3)->health > 0.0f) &&
		     (E (G->mg3mt_m1)->th_die == game::Fn (fnum::zombie_die)) &&
		     (E (G->mg3mt_m3)->th_die == game::Fn (fnum::demon_die));
		bi::sprintf (qstr::alive_a_second_later_a_zombie, E (G->mg3mt_m1)->health, E (G->mg3mt_m3)->health);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		float drops = qc::MG3_MT_AllDrops ();
		qc::MG3_MT_Hurt (Ent (p), G->mg3mt_m1, 200.0f);
		qc::MG3_MT_Hurt (Ent (p), G->mg3mt_m2, 200.0f);
		qc::MG3_MT_Hurt (Ent (p), G->mg3mt_m3, 500.0f);
		qc::MG3_MT_Hurt (Ent (p), G->mg3mt_m4, 500.0f);
		t0 = qc::MG3_MT_AllDrops () == drops;
		F (OFS_RETURN) = qc::MG3_MT_AllDrops ();
		bi::sprintf (qstr::the_zombies_and_fiends_killed_drop, drops, F (OFS_RETURN));
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		t0 = G->killed_monsters == (G->mg3mt_killed + 4.0f);
		bi::sprintf (qstr::killed_again_four_kills_counted_g, G->mg3mt_killed, G->killed_monsters);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		t0 = (G->mg3mt_total + 4.0f) == G->total_monsters;
		bi::sprintf (qstr::the_monster_total_unchanged_by_the, G->total_monsters);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		G->mg3mt_step = 0.0f;
		qc::MG3_MT_Total ();
		QCPP_LEAVE ();
		return;
	}
	if (G->mg3mt_step == 20.0f)
	{
		if (!QI (qc::MG3_RocketOgre_Available ()))
		{
			bi::dprint (qstr::mg3mtest_the_dawn_of_the_machine);
			G->mg3mt_step = 0.0f;
			QCPP_LEAVE ();
			return;
		}
		G->mg3mt_m1 = qc::MG3_MT_Spawn (Ent (p), 34.0f, 256.0f, 0.0f);
		// mg3mt_m1.model == MG3_OGRE_ROCKET_MDL && mg3mt_m1.health == 200, sprintf("a rocket ogre (%s %s health %g)",
		t0 = QCPP_SEQ (E (G->mg3mt_m1)->classname, qstr::monster_ogre) &&
		     (E (G->mg3mt_m1)->vr_mg3_mon == qk::MG3_MON_ROCKET_OGRE) &&
		     QCPP_SEQ (E (G->mg3mt_m1)->model, G->MG3_OGRE_ROCKET_MDL_) && (E (G->mg3mt_m1)->health == 200.0f);
		bi::sprintf (qstr::a_rocket_ogre_s_s_health,
		             E (G->mg3mt_m1)->classname.bits (),
		             E (G->mg3mt_m1)->model.bits (),
		             E (G->mg3mt_m1)->health);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		t0 = qc::PositionalHead (G->mg3mt_m1) && (G->xHeadUp == 33.0f) && (G->xHeadForward == 10.0f);
		bi::sprintf (qstr::its_own_head_zone_g_up, G->xHeadUp, G->xHeadForward, G->xHeadRadius);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		G->mg3mt_step = 21.0f;
		G->mg3mt_next = G->time + 1.0f;
		QCPP_LEAVE ();
		return;
	}
	if (G->mg3mt_step == 21.0f)
	{
		QSETF (p, fld::health, 403250, 500.0f);
		G->mg3mt_h = E (p)->health;
		G->mg3mt_n = G->vr_mg3_rockets;
		QSETI (G->mg3mt_m1, fld::enemy, 403254, p);
		int os2 = G->self.ofs ();
		G->self = G->mg3mt_m1;
		qc::ai_face (game::self ());
		game::playFrame (game::Fn (fnum::ogre_nail1));
		G->self = game::Ent (os2);
		G->mg3mt_step = 22.0f;
		G->mg3mt_next = G->time + 0.449999988f;
		QCPP_LEAVE ();
		return;
	}
	if (G->mg3mt_step == 22.0f)
	{
		int r = bi::find (G->world, fld::classname, qstr::ogre_missile).ofs ();
		t0 = r != G->world.ofs () && qc::VR_Deflect_IsProjectile (Ent (r)) && (E (r)->owner == G->mg3mt_m1);
		bi::sprintf (qstr::its_rocket_in_flight_a_monster, float (r != G->world.ofs ()));
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		G->mg3mt_step = 23.0f;
		G->mg3mt_next = G->time + 1.5f;
		QCPP_LEAVE ();
		return;
	}
	if (G->mg3mt_step == 23.0f)
	{
		// (one volley made, more of its own may follow: it has an enemy now)
		float fired = G->vr_mg3_rockets - G->mg3mt_n;
		t0 = fired >= 2.0f;
		if (QI (t0))
		{
			t1 = qbi::floor (fired / 2.0f) * 2.0f;
			t1 = fired == t1;
		}
		t0 = t0 && t1;
		bi::sprintf (qstr::volleys_of_two_rockets_g, fired);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		t0 = E (p)->health < G->mg3mt_h;
		bi::sprintf (qstr::the_player_hurt_g_g, G->mg3mt_h, E (p)->health);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		qc::MG3_MT_Hurt (Ent (p), G->mg3mt_m1, E (G->mg3mt_m1)->health + 5.0f);
		G->mg3mt_step = 24.0f;
		G->mg3mt_next = G->time + 2.0f;
		QCPP_LEAVE ();
		return;
	}
	if (G->mg3mt_step == 24.0f)
	{
		// VR_Test_Check(mg3mt_m1.health <= 0 && mg3mt_m1.model == MG3_OGRE_ROCKET_MDL && mg3mt_m1.frame >= 112 &&
		t0 = (E (G->mg3mt_m1)->health <= 0.0f) && QCPP_SEQ (E (G->mg3mt_m1)->model, G->MG3_OGRE_ROCKET_MDL_) &&
		     (E (G->mg3mt_m1)->frame >= 112.0f) && (E (G->mg3mt_m1)->frame <= 135.0f);
		bi::sprintf (qstr::killed_a_corpse_in_its_death, E (G->mg3mt_m1)->frame);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		float saws = 0.0f;
		int w = bi::find (G->world, fld::classname, qstr::thrown_weapon).ofs ();
		for (;;)
		{
			QCPP_LOOP ();
			if (!w)
				break;
			if (E (w)->weapon == WID_CHAINSAW)
			{
				saws = saws + 1.0f;
			}
			w = bi::find (Ent (w), fld::classname, qstr::thrown_weapon).ofs ();
		}
		t0 = saws == 1.0f;
		bi::sprintf (qstr::its_chainsaw_dropped_g, saws);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		G->mg3mt_step = 0.0f;
		qc::MG3_MT_Total ();
		QCPP_LEAVE ();
		return;
	}
	if (G->mg3mt_step == 30.0f)
	{
		if (!QI (qc::MG3_DemoDog_Available ()))
		{
			bi::dprint (qstr::mg3mtest_the_dawn_of_the_machine_2);
			G->mg3mt_step = 0.0f;
			QCPP_LEAVE ();
			return;
		}
		G->mg3mt_m1 = qc::MG3_MT_Spawn (Ent (p), 35.0f, 192.0f, 0.0f);
		// (a grunt beside it)
		G->mg3mt_m2 = qc::MG3_MT_Spawn (Ent (p), 0.0f, 192.0f, 40.0f);
		// (survives a grenade or two: hurt, not gone)
		QSETF (G->mg3mt_m2, fld::health, 403394, 300.0f);
		// mg3mt_m1.model == MG3_DEMODOG_MDL && mg3mt_m1.health == 25, sprintf("a demo dog (%s %s health %g)",
		t0 = QCPP_SEQ (E (G->mg3mt_m1)->classname, qstr::monster_dog) &&
		     (E (G->mg3mt_m1)->vr_mg3_mon == qk::MG3_MON_DEMODOG) &&
		     QCPP_SEQ (E (G->mg3mt_m1)->model, G->MG3_DEMODOG_MDL_) && (E (G->mg3mt_m1)->health == 25.0f);
		bi::sprintf (qstr::a_demo_dog_s_s_health,
		             E (G->mg3mt_m1)->classname.bits (),
		             E (G->mg3mt_m1)->model.bits (),
		             E (G->mg3mt_m1)->health);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		G->mg3mt_step = 31.0f;
		G->mg3mt_next = G->time + 0.699999988f;
		QCPP_LEAVE ();
		return;
	}
	if (G->mg3mt_step == 31.0f)
	{
		G->mg3mt_n = G->vr_mg3_demo_grenades;
		G->mg3mt_killed = G->killed_monsters;
		G->mg3mt_h = E (G->mg3mt_m2)->health;
		G->mg3mt_total = G->vr_mg3_demo_blasts;
		G->vr_mg3_demo_watch = G->mg3mt_m2;
		G->vr_mg3_demo_nearest = 100000.0f;
		// (a shotgun blast's worth: not a gib for a rottweiler)
		qc::MG3_MT_Hurt (Ent (p), G->mg3mt_m1, 30.0f);
		t0 = (G->vr_mg3_demo_grenades - G->mg3mt_n) >= 3.0f;
		bi::sprintf (qstr::shot_dead_its_grenades_spill_g, G->vr_mg3_demo_grenades - G->mg3mt_n);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		t0 = QCPP_SEQ (E (G->mg3mt_m1)->model, qstr::progs_h_dog_mdl) && (G->killed_monsters == (G->mg3mt_killed + 1.0f));
		bi::sprintf (qstr::it_burst_s_counted_g_g, E (G->mg3mt_m1)->model.bits (), G->mg3mt_killed, G->killed_monsters);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		G->mg3mt_step = 32.0f;
		G->mg3mt_next = G->time + 3.20000005f;
		QCPP_LEAVE ();
		return;
	}
	if (G->mg3mt_step == 32.0f)
	{
		t0 = (G->vr_mg3_demo_blasts - G->mg3mt_total) == (G->vr_mg3_demo_grenades - G->mg3mt_n);
		bi::sprintf (qstr::its_grenades_went_off_g, G->vr_mg3_demo_blasts - G->mg3mt_total);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		t0 = (E (G->mg3mt_m2)->health < G->mg3mt_h) || (G->vr_mg3_demo_nearest > 100.0f);
		bi::sprintf (qstr::the_grunt_beside_it_hurt_by, G->vr_mg3_demo_nearest, G->mg3mt_h, E (G->mg3mt_m2)->health);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		G->vr_mg3_demo_watch = G->world;
		if (E (G->mg3mt_m2)->health > 0.0f)
		{
			qc::MG3_MT_Hurt (Ent (p), G->mg3mt_m2, E (G->mg3mt_m2)->health + 50.0f);
		}
		QSETF (p, fld::health, 403493, 500.0f);
		G->mg3mt_h = E (p)->health;
		G->mg3mt_n = G->vr_mg3_demo_grenades;
		G->mg3mt_m1 = qc::MG3_MT_Spawn (Ent (p), 35.0f, 128.0f, 0.0f);
		G->mg3mt_step = 33.0f;
		G->mg3mt_next = G->time + 0.699999988f;
		QCPP_LEAVE ();
		return;
	}
	if (G->mg3mt_step == 33.0f)
	{
		int os3 = G->self.ofs ();
		int oo3 = G->other.ofs ();
		G->self = G->mg3mt_m1;
		QSETI (G->self, fld::enemy, 403511, p);
		QSETV3 (G->self, fld::velocity, 403518, qbi::normalize (E (p)->origin - E (G->self)->origin) * 400.0f);
		QSETF (G->self, fld::flags, 403524, E (G->self)->flags - (float)((int)E (G->self)->flags & (int)qk::FL_ONGROUND));
		G->other = game::Ent (p);
		qc::Dog_JumpTouch ();
		G->self = game::Ent (os3);
		G->other = game::Ent (oo3);
		G->mg3mt_step = 34.0f;
		G->mg3mt_next = G->time + 0.5f;
		QCPP_LEAVE ();
		return;
	}
	if (G->mg3mt_step == 34.0f)
	{
		t0 = (E (G->mg3mt_m1)->health <= 0.0f) && ((G->vr_mg3_demo_grenades - G->mg3mt_n) >= 3.0f) &&
		     (E (p)->health < G->mg3mt_h);
		bi::sprintf (qstr::its_leap_onto_the_player_killed,
		             E (G->mg3mt_m1)->health,
		             G->vr_mg3_demo_grenades - G->mg3mt_n,
		             G->mg3mt_h,
		             E (p)->health);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		G->mg3mt_h = E (p)->health;
		G->vr_mg3_demo_watch = game::Ent (p);
		G->vr_mg3_demo_nearest = 100000.0f;
		G->mg3mt_step = 37.0f;
		G->mg3mt_next = G->time + 3.0f;
		QCPP_LEAVE ();
		return;
	}
	if (G->mg3mt_step == 37.0f)
	{
		bi::dprint (
		    bi::sprintf (qstr::mg3mtest_its_grenades_at_the_player, G->vr_mg3_demo_nearest, G->mg3mt_h, E (p)->health));
		G->vr_mg3_demo_watch = G->world;
		G->mg3mt_step = 35.0f;
		G->mg3mt_next = G->time;
		QCPP_LEAVE ();
		return;
	}
	if (G->mg3mt_step == 35.0f)
	{
		G->mg3mt_m1 = qc::MG3_MT_Spawn (Ent (p), 35.0f, 96.0f, 0.0f);
		G->mg3mt_step = 36.0f;
		G->mg3mt_next = G->time + 0.699999988f;
		QCPP_LEAVE ();
		return;
	}
	if (G->mg3mt_step == 36.0f)
	{
		G->mg3mt_n = G->vr_mg3_demo_grenades;
		bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (p)->v_angle.y);
		qc::PositionalHead (G->mg3mt_m1);
		bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (G->mg3mt_m1)->angles.y);
		glm::vec3 head = (E (G->mg3mt_m1)->origin + (G->v_forward * G->xHeadForward)) +
		                 (glm::vec3 (0.0f, 0.0f, 1.0f) * G->xHeadUp);
		bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (p)->v_angle.y);
		float armed_77513 = qc::VR_Decap_Arm (G->mg3mt_m1, Ent (p), head, G->v_right * 400.0f, qk::QVR_DECAP_SWING);
		qc::MG3_MT_Hurt (Ent (p), G->mg3mt_m1, 30.0f);
		qc::VR_Decap_After (G->mg3mt_m1);
		// VR_Test_Check(armed && mg3mt_m1.vr_headless && mg3mt_m1.model == MG3_DEMODOG_MDL && vr_mg3_demo_grenades - mg3mt_n >= 3,
		t0 = armed_77513 && E (G->mg3mt_m1)->vr_headless && QCPP_SEQ (E (G->mg3mt_m1)->model, G->MG3_DEMODOG_MDL_) &&
		     ((G->vr_mg3_demo_grenades - G->mg3mt_n) >= 3.0f);
		bi::sprintf (qstr::beheaded_grenades_g_it_lies_headless,
		             G->vr_mg3_demo_grenades - G->mg3mt_n,
		             E (G->mg3mt_m1)->model.bits (),
		             E (G->mg3mt_m1)->vr_headless);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		G->mg3mt_step = 0.0f;
		qc::MG3_MT_Total ();
		QCPP_LEAVE ();
		return;
	}
	if (G->mg3mt_step == 40.0f)
	{
		if (!QI (qc::MG3_RKnight_Available ()))
		{
			bi::dprint (qstr::mg3mtest_the_dawn_of_the_machine_3);
			G->mg3mt_step = 0.0f;
			QCPP_LEAVE ();
			return;
		}
		G->mg3mt_m1 = qc::MG3_MT_Spawn (Ent (p), 36.0f, 256.0f, 0.0f);
		// mg3mt_m1.model == MG3_RKNIGHT_MDL && mg3mt_m1.health == 250 && !mg3mt_m1.th_melee, sprintf("a ranged knight "
		t0 = (QCPP_SEQ (E (G->mg3mt_m1)->classname, qstr::monster_ranged_knight) &&
		      (E (G->mg3mt_m1)->vr_mg3_mon == qk::MG3_MON_RANGED_KNIGHT) &&
		      QCPP_SEQ (E (G->mg3mt_m1)->model, G->MG3_RKNIGHT_MDL_) && (E (G->mg3mt_m1)->health == 250.0f)) &&
		     !(E (G->mg3mt_m1)->th_melee);
		bi::sprintf (qstr::a_ranged_knight_s_s_health,
		             E (G->mg3mt_m1)->classname.bits (),
		             E (G->mg3mt_m1)->model.bits (),
		             E (G->mg3mt_m1)->health);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		t0 = qc::PositionalHead (G->mg3mt_m1) && (G->xHeadUp == 33.0f);
		t1 = G->xHeadForward == 7.0f;
		t0 = t0 && t1 && QCPP_SEQ (qc::VR_Decap_HeadModel (G->mg3mt_m1), qstr::progs_h_hellkn_mdl);
		bi::sprintf (qstr::its_own_head_zone_g_up_2, G->xHeadUp, G->xHeadForward, G->xHeadRadius);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		G->mg3mt_step = 41.0f;
		G->mg3mt_next = G->time + 1.0f;
		QCPP_LEAVE ();
		return;
	}
	if (G->mg3mt_step == 41.0f)
	{
		QSETF (p, fld::health, 403708, 500.0f);
		G->mg3mt_h = E (p)->health;
		G->mg3mt_n = G->vr_mg3_diamonds;
		QSETI (G->mg3mt_m1, fld::enemy, 403712, p);
		int os4 = G->self.ofs ();
		G->self = G->mg3mt_m1;
		qc::ai_face (game::self ());
		game::playFrame (game::Fn (fnum::rknight_magicc1));
		G->self = game::Ent (os4);
		G->mg3mt_step = 42.0f;
		G->mg3mt_next = G->time + 0.800000012f;
		QCPP_LEAVE ();
		return;
	}
	if (G->mg3mt_step == 42.0f)
	{
		int d = bi::find (G->world, fld::classname, qstr::knightspike).ofs ();
		// VR_Test_Check(d != world && d.model == MG3_DIAMOND_MDL && d.owner == mg3mt_m1 && VR_Deflect_IsProjectile(d),
		t0 = ((d != G->world.ofs ()) && QCPP_SEQ (E (d)->model, G->MG3_DIAMOND_MDL_) && (E (d)->owner == G->mg3mt_m1)) &&
		     qc::VR_Deflect_IsProjectile (Ent (d));
		bi::sprintf (qstr::a_diamond_in_flight_a_monster, E (d)->model.bits ());
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		G->mg3mt_step = 43.0f;
		G->mg3mt_next = G->time + 1.5f;
		QCPP_LEAVE ();
		return;
	}
	if (G->mg3mt_step == 43.0f)
	{
		float fan = G->vr_mg3_diamonds - G->mg3mt_n;
		t0 = fan >= 6.0f;
		bi::sprintf (qstr::a_fan_of_six_diamonds_g, fan);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		t0 = E (p)->health < G->mg3mt_h;
		bi::sprintf (qstr::the_player_hurt_g_g, G->mg3mt_h, E (p)->health);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		qc::MG3_MT_Hurt (Ent (p), G->mg3mt_m1, E (G->mg3mt_m1)->health + 5.0f);
		G->mg3mt_m2 = qc::MG3_MT_Spawn (Ent (p), 36.0f, 160.0f, 48.0f);
		G->mg3mt_step = 44.0f;
		G->mg3mt_next = G->time + 2.0f;
		QCPP_LEAVE ();
		return;
	}
	if (G->mg3mt_step == 44.0f)
	{
		// VR_Test_Check(mg3mt_m1.health <= 0 && mg3mt_m1.model == MG3_RKNIGHT_MDL && mg3mt_m1.frame >= 42 && mg3mt_m1.frame <= 62,
		t0 = (E (G->mg3mt_m1)->health <= 0.0f) && QCPP_SEQ (E (G->mg3mt_m1)->model, G->MG3_RKNIGHT_MDL_) &&
		     (E (G->mg3mt_m1)->frame >= 42.0f) && (E (G->mg3mt_m1)->frame <= 62.0f);
		bi::sprintf (qstr::killed_a_corpse_in_its_death, E (G->mg3mt_m1)->frame);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		qc::MG3_MT_Hurt (Ent (p), G->mg3mt_m2, E (G->mg3mt_m2)->health + 100.0f);
		t0 = QCPP_SEQ (E (G->mg3mt_m2)->model, qstr::progs_h_hellkn_mdl);
		bi::sprintf (qstr::another_gibbed_the_death_knight_s, E (G->mg3mt_m2)->model.bits ());
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		G->mg3mt_step = 0.0f;
		qc::MG3_MT_Total ();
		QCPP_LEAVE ();
		return;
	}
	if (G->mg3mt_step == 10.0f)
	{
		bi::cvar_set (qstr::vr_test_spawn_flags, Str (QI (bi::ftos (qk::MG3_CORPSE_A).bits ())));
		G->mg3mt_m1 = qc::MG3_MT_Spawn (Ent (p), 33.0f, 128.0f, 0.0f);
		bi::cvar_set (qstr::vr_test_spawn_flags, qstr::n0);
		G->mg3mt_step = 11.0f;
		G->mg3mt_next = G->time + 1.5f;
		QCPP_LEAVE ();
		return;
	}
	if (G->mg3mt_step == 11.0f)
	{
		// VR_Test_Check(mg3mt_m1.solid == SOLID_NOT && mg3mt_m1.frame == MG3_HKNIGHT_DEATH1 + 11 && mg3mt_m1.health > 0,
		t0 = (E (G->mg3mt_m1)->solid == qk::SOLID_NOT) && (E (G->mg3mt_m1)->frame == 53.0f) &&
		     (E (G->mg3mt_m1)->health > 0.0f);
		bi::sprintf (qstr::the_death_knight_lies_as_a, E (G->mg3mt_m1)->solid, E (G->mg3mt_m1)->frame, E (G->mg3mt_m1)->health);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		int os = G->self.ofs ();
		G->self = G->mg3mt_m1;
		G->activator = game::Ent (p);
		qc::monster_use (game::self ());
		G->self = game::Ent (os);
		G->mg3mt_step = 12.0f;
		G->mg3mt_next = G->time + 2.5f;
		QCPP_LEAVE ();
		return;
	}
	if (G->mg3mt_step == 12.0f)
	{
		// (mg3mt_m1.frame < MG3_HKNIGHT_DEATH1 || mg3mt_m1.frame > MG3_HKNIGHT_DEATHB1 + 8),
		t0 = (E (G->mg3mt_m1)->solid == qk::SOLID_SLIDEBOX) &&
		     (E (G->mg3mt_m1)->th_pain == game::Fn (fnum::hknight_pain)) &&
		     (E (G->mg3mt_m1)->th_run == game::Fn (fnum::hknight_run1)) &&
		     (E (G->mg3mt_m1)->frame < qk::MG3_HKNIGHT_DEATH1 || E (G->mg3mt_m1)->frame > 62.0f);
		bi::sprintf (qstr::woken_he_rose_and_fights_solid, E (G->mg3mt_m1)->solid, E (G->mg3mt_m1)->frame);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		qc::MG3_MT_Hurt (Ent (p), G->mg3mt_m1, E (G->mg3mt_m1)->health + 5.0f);
		qc::VR_Test_Check (float (QCPP_SEQ (E (G->mg3mt_m1)->classname, qstr::monster_demon1)),
		                   qstr::killed_he_bursts_into_a_fiend);
		G->mg3mt_step = 0.0f;
		qc::MG3_MT_Total ();
		QCPP_LEAVE ();
		return;
	}
	G->mg3mt_step = 0.0f;
	QCPP_LEAVE ();
	return;
}

// vr_mg3_monsters_test.qc:473
void MG3_MT_KillInfected ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_MT_KillInfected);
	int p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	float killed = G->killed_monsters;
	float n = 0.0f;
	float turned = G->vr_mg3_infected_turned;
	int e = bi::nextent (G->world).ofs ();
	while (frame.turn () && e)
	{
		int nx = bi::nextent (Ent (e)).ofs ();
		if (E (e)->vr_mg3_infected && (E (e)->health > 0.0f) && E (e)->takedamage)
		{
			n = n + 1.0f;
			qc::MG3_MT_Hurt (Ent (p), Ent (e), E (e)->health + 5.0f);
		}
		e = nx;
	}
	float t0 = ((G->vr_mg3_infected_turned - turned) == n) && (G->killed_monsters == killed);
	bi::sprintf (qstr::the_map_s_g_infected_killed, n, G->vr_mg3_infected_turned - turned, killed, G->killed_monsters);
	qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
	qc::MG3_MT_Total ();
}

// vr_mg3_monsters_test.qc:493
void MG3_MonstersTestFrame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_MonstersTestFrame);
	if (G->mg3mt_step && (G->time >= G->mg3mt_next))
	{
		int os = G->self.ofs ();
		int oo = G->other.ofs ();
		int oa = G->activator.ofs ();
		qc::MG3_MT_Step ();
		G->self = game::Ent (os);
		G->other = game::Ent (oo);
		G->activator = game::Ent (oa);
	}
	float request = qbi::cvar_hget (G->cvarh_vr_mg3_mtest);
	if (!QI (request))
	{
		return;
	}
	bi::cvar_set (qstr::vr_mg3_mtest, qstr::n0);
	if (!QI (bi::find (G->world, fld::classname, qstr::player).bits ()))
	{
		return;
	}
	int oldself = G->self.ofs ();
	int oldother = G->other.ofs ();
	int oldact = G->activator.ofs ();
	switch (qcpp_case (request))
	{
		case 1:
			qc::MG3_MT_Report ();
			break;
		case 2:
			G->mg3mt_step = 1.0f;
			G->mg3mt_next = G->time;
			break;
		case 3:
			G->mg3mt_step = 10.0f;
			G->mg3mt_next = G->time;
			break;
		case 4:
			qc::MG3_MT_KillInfected ();
			break;
		case 5:
			G->mg3mt_step = 20.0f;
			G->mg3mt_next = G->time;
			break;
		case 6:
			G->mg3mt_step = 30.0f;
			G->mg3mt_next = G->time;
			break;
		case 7:
			G->mg3mt_step = 40.0f;
			G->mg3mt_next = G->time;
			break;
	}
	G->self = game::Ent (oldself);
	G->other = game::Ent (oldother);
	G->activator = game::Ent (oldact);
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).

#endif // QVR_TESTS
