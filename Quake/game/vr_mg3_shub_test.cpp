// vr_mg3_shub_test.cpp -- the game code of QuakeC's vr_mg3_shub_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "decls/vr_mg3_shub.h"
#include "decls/base.h"
#include "decls/combat.h"
#include "decls/orig_mon_zombie.h"
#include "decls/vr.h"
#include "decls/vr_grapple.h"
#include "gview/vr_mg3_shub_test.h"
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
constexpr int targetname = 91;
constexpr int enemy = 75;
constexpr int flags = 76;
constexpr int nextthink = 46;
constexpr int origin_z = 12;
constexpr int angles_y = 20;
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int MG3_ST_Total = 9277;
constexpr int MG3_ST_TargetUse = 9278;
constexpr int MG3_ST_Count = 9279;
constexpr int MG3_ST_Report = 9280;
constexpr int MG3_ST_Shub = 9281;
constexpr int MG3_ST_Wake = 9282;
constexpr int MG3_ST_KillChildren = 9283;
constexpr int MG3_ST_Attacks = 9284;
constexpr int MG3_ST_Mark = 9285;
constexpr int MG3_ST_Made = 9286;
constexpr int MG3_ST_MadeStr = 9287;
constexpr int MG3_ST_PhaseStep = 9288;
constexpr int MG3_ST_EndStep = 9289;
constexpr int MG3_ST_SZombies = 9290;
constexpr int MG3_ST_ZombieStep = 9291;
constexpr int MG3_ST_DummyStep = 9292;
constexpr int MG3_ShubTestFrame = 9293;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm a_100_kills_one_counted {63519}; // "a 100 kills one, counted"
constexpr game::StrImm a_blast_beside_it_sinks_it {63527}; // "a blast beside it sinks it"
constexpr game::StrImm a_dummy_stands_again_g {63543}; // "a dummy stands again (%g)"
constexpr game::StrImm a_free_shub_ends_nothing {63507}; // "a free Shub ends nothing"
constexpr game::StrImm a_pillar_hit_sinking_its_health {63522}; // "a pillar hit: sinking, its health back"
constexpr game::StrImm a_press_the_final_text_stage {63509}; // "a press: the final text (stage %g)"
constexpr game::StrImm a_shub_zombie_raised_lying_at {63513}; // "a shub zombie raised: lying at a spawn point (resting now..."
constexpr game::StrImm a_volley_of_diamonds_between {63489}; // "a volley of diamonds between"
constexpr game::StrImm a_zombie_s_head_to_lose {63514}; // "a zombie's head to lose"
constexpr game::StrImm all_g_more_killed_counted {63520}; // "all %g more killed, counted"
constexpr game::StrImm another_the_credits_stage_g_disconnect {
    63510}; // "another: the credits (stage %g; disconnect, menu_credits ..."
constexpr game::StrImm at_most_33_alive_g_counted {63515}; // "at most 33 alive (%g; counted %g)"
constexpr game::StrImm awake_facing_you {63476}; // "awake: facing you"
constexpr game::StrImm boss2 {55734}; // "boss2"
constexpr game::StrImm boss2_s_36_shub_zombie_spawns {63511}; // "boss2's 36 shub zombie spawns, unused (%g, %g)"
constexpr game::StrImm burst_gone {63504}; // "burst: gone"
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm every_child_dead_g_killed_the {63497}; // "every child dead: %g killed, the other eye spent its shot..."
constexpr game::StrImm func_breakable {63466}; // "func_breakable"
constexpr game::StrImm g {63468}; // " %g"
constexpr game::StrImm her_autoguns_at_skill_g_g {63491}; // "her autoguns at skill %g: %g of 5 (%g)"
constexpr game::StrImm her_children_gone {63502}; // "her children gone"
constexpr game::StrImm her_eyes_counted_as_they_appear {63492}; // "her eyes counted as they appear: %g (5)"
constexpr game::StrImm her_first_wound_phase_1_thrashing {63479}; // "her first wound: phase 1, thrashing, immune (phase %g hea..."
constexpr game::StrImm her_gibs_g_g {63505}; // "her gibs: %g (%g)"
constexpr game::StrImm her_sphere_passes_it_gone_no {63516}; // "her sphere passes it (gone, no harm)"
constexpr game::StrImm her_waves_fired_g_wave1_at {63484}; // "her waves fired: %g (wave1 at 2, wave2 at 3 and 4)"
constexpr game::StrImm her_zombies_cleaner_set {63501}; // "her zombies' cleaner set"
constexpr game::StrImm her_zombies_gibbed_by_her_cleaner {63506}; // "her zombies gibbed by her cleaner: %g left"
constexpr game::StrImm immune_no_damage_while_she_thrashes {63480}; // "immune: no damage while she thrashes (%g)"
constexpr game::StrImm info_szombie_spawn {63461}; // "info_szombie_spawn"
constexpr game::StrImm its_8_pillars_solid_pushers_of {63512}; // "its 8 pillars, solid pushers of 10000 (%g, %g)"
constexpr game::StrImm its_flesh_passes_her_g {63517}; // "its flesh passes her (%g)"
constexpr game::StrImm killed_5_eyes_and_2_seekers {63493}; // "killed: 5 eyes and 2 seekers (%g), the eyes counted dead ..."
constexpr game::StrImm killed_as_its_enemy_it_ends {63542}; // "killed as its enemy, it ends nothing"
constexpr game::StrImm killed_counted_immune_dying_g {63500}; // "killed: counted, immune, dying (%g)"
constexpr game::StrImm map_dopa_endtext_final {56924}; // "$map_dopa_endtext_final"
constexpr game::StrImm mg3shubtest {63472}; // "mg3shubtest"
constexpr game::StrImm mg3shubtest_dawn_of_the_machine_s {63545}; // "mg3shubtest: Dawn of the Machine's boss2 needed\n"
constexpr game::StrImm mg3shubtest_pillars_sunk_by_s_nl {63469}; // "mg3shubtest: pillars sunk by:%s\n"
constexpr game::StrImm mg3shubtest_report_map_s_campaign_g {63464}; // "mg3shubtest: report map %s campaign %g skill %g data %g\n"
constexpr game::StrImm mg3shubtest_shub_g_phase_g_health {63465}; // "mg3shubtest: shub %g phase %g health %g/%g immune %g free..."
constexpr game::StrImm mg3shubtest_szombie_spawns_g_pillars_g {
    63467}; // "mg3shubtest: szombie spawns %g, pillars %g, shub zombies ..."
constexpr game::StrImm mg3shubtest_the_dawn_of_the_machine {63544}; // "mg3shubtest: the Dawn of the Machine data is not there (n..."
constexpr game::StrImm mg3shubtest_total_g_g_nl {63463}; // "mg3shubtest: total %g/%g\n"
constexpr game::StrImm mg3shubtest_unknown_request_g_nl {63546}; // "mg3shubtest: unknown request %g\n"
constexpr game::StrImm mg3st_target {63475}; // "mg3st_target"
constexpr game::StrImm monster_oldone_new {53860}; // "monster_oldone_new"
constexpr game::StrImm monster_zombie {53635}; // "monster_zombie"
constexpr game::StrImm n0 {53525}; // "0"
constexpr game::StrImm n1 {54853}; // "1"
constexpr game::StrImm n10000_kg_to_the_grapple_g {63474}; // "10000 kg to the grapple (%g)"
constexpr game::StrImm n20_down_stopped_g {63523}; // "20 down, stopped (%g)"
constexpr game::StrImm n50 {63538}; // "50"
constexpr game::StrImm n51 {63539}; // "51"
constexpr game::StrImm n52 {63521}; // "*52"
constexpr game::StrImm no_shove_moves_her {63477}; // "no shove moves her"
constexpr game::StrImm none_while_immune {63490}; // "none while immune"
constexpr game::StrImm oldnew_child {62059}; // "oldnew_child"
constexpr game::StrImm oldnew_chunks {63160}; // "oldnew_chunks"
constexpr game::StrImm oldnew_eye {63134}; // "oldnew_eye"
constexpr game::StrImm oldnew_zombie_cleaner {63136}; // "oldnew_zombie_cleaner"
constexpr game::StrImm owned_mg3_progs_teleporter_eye_mdl {56465}; // "owned/mg3/progs/teleporter_eye.mdl"
constexpr game::StrImm phase_1_a_spammer_a_swiper {63485}; // "phase 1: a spammer, a swiper (%s)"
constexpr game::StrImm phase_2_a_seeker_eye {63483}; // "phase 2: a seeker eye"
constexpr game::StrImm phase_2_a_vortex_a_swiper {63486}; // "phase 2: a vortex, a swiper, a spammer (%s)"
constexpr game::StrImm phase_3_blasters_three_swipers_s {63487}; // "phase 3: blasters, three swipers (%s)"
constexpr game::StrImm phase_4_a_spammer_a_seeker {63488}; // "phase 4: a spammer, a seeker, a swiper, blasters (%s)"
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm progs_h_zombie_mdl {53720}; // "progs/h_zombie.mdl"
constexpr game::StrImm progs_oldone_mdl {62020}; // "progs/oldone.mdl"
constexpr game::StrImm progs_zombie_mdl {55615}; // "progs/zombie.mdl"
constexpr game::StrImm shub_her_model_12000_health_the {63473}; // "Shub: her model, 12000 health, the prelude (%s %s %g, fre..."
constexpr game::StrImm spam {63144}; // "spam"
constexpr game::StrImm spammers_and_swipers_done_and_gone {63494}; // "spammers and swipers done and gone (%g, %g)"
constexpr game::StrImm spammers_g_swipers_g_vortices_g {63471}; // "spammers %g swipers %g vortices %g blasters %g seekers %g"
constexpr game::StrImm spike {55218}; // "spike"
constexpr game::StrImm start {54065}; // "start"
constexpr game::StrImm still_thrashing {63503}; // "still thrashing"
constexpr game::StrImm tele1 {63470}; // "tele1"
constexpr game::StrImm the_blasters_counted_dead_g_2 {63498}; // "the blasters counted dead: %g (2)"
constexpr game::StrImm the_dummy_as_s_s_free {63541}; // "the dummy as %s (%s; free %g)"
constexpr game::StrImm the_ending_intermission_g_next_map {63508}; // "the ending: intermission %g, next map %s, text %s"
constexpr game::StrImm the_eyes_spiral_spheres_at_you {63496}; // "the eyes spiral spheres at you (%g)"
constexpr game::StrImm the_plasma_g_fired_g_blown {63499}; // "the plasma: %g fired, %g blown up where they landed, %g o..."
constexpr game::StrImm the_spammers_plasma_13_each_g {63495}; // "the spammers' plasma: 13 each (%g)"
constexpr game::StrImm the_thrash_over_not_immune {63481}; // "the thrash over: not immune"
constexpr game::StrImm under_g_4_of_her_health {63482}; // "under %g/4 of her health: phase %g (%g, health %g)"
constexpr game::StrImm up_7_s_later_g_of {63518}; // "up 7 s later: %g of %g standing (the rest wait for room)"
constexpr game::StrImm vr_dummy {63540}; // "vr_dummy"
constexpr game::StrImm vr_dummy_test {51958}; // "vr_dummy_test"
constexpr game::StrImm vr_dummy_type {51959}; // "vr_dummy_type"
constexpr game::StrImm vr_mg3_shubtest {52675}; // "vr_mg3_shubtest"
constexpr game::StrImm you_rode_it_down_g_hits {63537}; // "you rode it down %g hits, the floor took you as it sank o..."
constexpr game::StrImm zgrenade {62060}; // "zgrenade"
} // namespace qstr
using game::Ent;
using game::FnFrame;
using game::SelfScope;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// vr_mg3_shub_test.qc:25
void MG3_ST_Total ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_ST_Total);
	// dprint(sprintf("mg3shubtest: total %g/%g\n", vr_test_pass, vr_test_fail));
	bi::sprintf (qstr::mg3shubtest_total_g_g_nl, G->vr_test_pass, G->vr_test_fail);
	bi::dprint (Str (QI (F (OFS_RETURN))));
	// mg3st_step = 0;
	G->mg3st_step = 0.0f;
	// };
}

// vr_mg3_shub_test.qc:30
void MG3_ST_TargetUse ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_ST_TargetUse);
	// void() MG3_ST_TargetUse = { mg3st_used = mg3st_used + 1; };
	G->mg3st_used = G->mg3st_used + 1.0f;
}

// vr_mg3_shub_test.qc:34
float MG3_ST_Count (Str xClass)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_ST_Count);
	float n;
	int e;
	// float n = 0;
	n = 0.0f;
	// mg3st_n2 = 0;
	G->mg3st_n2 = 0.0f;
	// entity e = find(world, classname, xClass);
	e = bi::find (G->world, fld::classname, xClass).ofs ();
	// while(e)
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		// n++;
		n = n + 1.0f;
		// if(e.health > 0) mg3st_n2++;
		if (E (e)->health > 0.0f)
		{
			G->mg3st_n2 = G->mg3st_n2 + 1.0f;
		}
		// e = find(e, classname, xClass);
		e = bi::find (Ent (e), fld::classname, xClass).ofs ();
	}
	// }
	// return n;
	return n;
}

// vr_mg3_shub_test.qc:48
void MG3_ST_Report ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_ST_Report);
	float spawns, pillars, zombies, kids, eyes, t0;
	int m, e, sunk;
	// entity m = find(world, classname, "monster_oldone_new");
	m = bi::find (G->world, fld::classname, qstr::monster_oldone_new).ofs ();
	// dprint(sprintf("mg3shubtest: report map %s campaign %g skill %g data %g\n", mapname, cvar_hget(cvarh_vr_campaign), skill, MG3_Shub_Available()));
	t0 = qbi::cvar_hget (G->cvarh_vr_campaign);
	F (OFS_RETURN) = qc::MG3_Shub_Available ();
	bi::dprint (bi::sprintf (qstr::mg3shubtest_report_map_s_campaign_g, G->mapname, t0, G->skill, F (OFS_RETURN)));
	// dprint(sprintf("mg3shubtest: shub %g phase %g health %g/%g immune %g free %g at %v\n", m != world, m.mg3_shub_phase,
	// m.health, m.max_health, m.mg3_shub_immune, m.mg3_shub_free, m.origin));
	bi::dprint (bi::sprintf (qstr::mg3shubtest_shub_g_phase_g_health,
	                         float (m != G->world.ofs ()),
	                         E (m)->mg3_shub_phase,
	                         E (m)->health,
	                         E (m)->max_health,
	                         E (m)->mg3_shub_immune,
	                         E (m)->mg3_shub_free,
	                         E (m)->origin));
	// float spawns = MG3_ST_Count("info_szombie_spawn");
	spawns = qc::MG3_ST_Count (qstr::info_szombie_spawn);
	// float pillars = MG3_ST_Count("func_breakable");
	pillars = qc::MG3_ST_Count (qstr::func_breakable);
	// float zombies = 0;
	zombies = 0.0f;
	// entity e = find(world, classname, "monster_zombie");
	e = bi::find (G->world, fld::classname, qstr::monster_zombie).ofs ();
	// while(e) { if(MG3_SZombie_Is(e)) zombies++; e = find(e, classname, "monster_zombie"); }
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		t0 = qc::MG3_SZombie_Is (Ent (e)) != 0.0f;
		if (QI (t0))
		{
			zombies = zombies + 1.0f;
		}
		e = bi::find (Ent (e), fld::classname, qstr::monster_zombie).ofs ();
	}
	// float kids = MG3_ST_Count("oldnew_child");
	kids = qc::MG3_ST_Count (qstr::oldnew_child);
	// float eyes = MG3_ST_Count("oldnew_eye");
	eyes = qc::MG3_ST_Count (qstr::oldnew_eye);
	// spawns, pillars, zombies, kids, eyes, killed_monsters, total_monsters));
	bi::dprint (bi::sprintf (qstr::mg3shubtest_szombie_spawns_g_pillars_g,
	                         spawns,
	                         pillars,
	                         zombies,
	                         kids,
	                         eyes,
	                         G->killed_monsters,
	                         G->total_monsters));
	// string sunk = "";
	sunk = qstr::empty.id ();
	// e = find(world, classname, "func_breakable");
	e = bi::find (G->world, fld::classname, qstr::func_breakable).ofs ();
	// while(e) { sunk = strcat(sunk, sprintf(" %g", -e.origin_z)); e = find(e, classname, "func_breakable"); }
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		bi::sprintf (qstr::g, 0.0f - E (e)->origin.z);
		sunk = bi::strcat (Str (sunk), Str (QI (F (OFS_RETURN)))).id ();
		e = bi::find (Ent (e), fld::classname, qstr::func_breakable).ofs ();
	}
	// if(pillars) dprint(sprintf("mg3shubtest: pillars sunk by:%s\n", sunk));
	if (pillars != 0.0f)
	{
		bi::dprint (bi::sprintf (qstr::mg3shubtest_pillars_sunk_by_s_nl, sunk));
	}
	// };
}

// vr_mg3_shub_test.qc:70
Ent MG3_ST_Shub (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_ST_Shub);
	int m, dest;
	// entity m = find(world, classname, "monster_oldone_new");
	m = bi::find (G->world, fld::classname, qstr::monster_oldone_new).ofs ();
	// if(m)
	if (m)
	{
		// entity dest = find(world, targetname, "tele1");
		dest = bi::find (G->world, fld::targetname, qstr::tele1).ofs ();
		// if(dest)
		if (dest)
		{
			// setorigin(p, dest.origin);
			bi::setorigin (p, E (dest)->origin);
			// p.angles = dest.angles;
			p.set (&qfields::angles, E (dest)->angles);
			// p.fixangle = TRUE;
			p.set (&qfields::fixangle, G->TRUE_);
		}
		// return m;
		return Ent (m);
	}
	// makevectors('0 1 0' * p.v_angle_y);
	bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (p)->v_angle.y);
	// return VR_Test_Spawn(p, 60, p.origin + v_forward * 450, -1);
	return qc::VR_Test_Spawn (p, 60.0f, E (p)->origin + (G->v_forward * 450.0f), -1.0f);
}

// vr_mg3_shub_test.qc:89
void MG3_ST_Wake (Ent e, Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_ST_Wake);
	// entity oldself = self;
	// self = e;
	const SelfScope selfScope (e);
	// self.enemy = p;
	game::self ().set (&qfields::enemy, p);
	// FoundTarget();
	qc::FoundTarget (game::self ());
	// self = oldself;
	// };
}

// vr_mg3_shub_test.qc:99
float MG3_ST_KillChildren (Ent p, float spend)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_ST_KillChildren);
	float n, t0, t1;
	int e, nx, nx2;
	// float n = 0;
	n = 0.0f;
	// entity e = find(world, classname, "oldnew_child");
	e = bi::find (G->world, fld::classname, qstr::oldnew_child).ofs ();
	// while(e)
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		// entity nx = find(e, classname, "oldnew_child");
		nx = bi::find (Ent (e), fld::classname, qstr::oldnew_child).ofs ();
		// if(e.takedamage && e.health > 0)
		t0 = E (e)->takedamage;
		t1 = t0 != 0.0f;
		if (QI (t1))
		{
			t1 = E (e)->health > 0.0f;
		}
		if (t0 && t1)
		{
			// if(spend) { e.count = 72; spend = FALSE; }
			if (spend != 0.0f)
			{
				Ent (e).set (&qfields::count, 72.0f);
				spend = G->cVR_OffHand;
				// else { T_Damage(e, p, p, 500); n++; }
			}
			else
			{
				qc::T_Damage (Ent (e), p, p, 500.0f);
				n = n + 1.0f;
				// e = nx;
			}
		}
		e = nx;
	}
	// }
	// e = find(world, classname, "oldnew_eye");
	e = bi::find (G->world, fld::classname, qstr::oldnew_eye).ofs ();
	// while(e)
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		// entity nx2 = find(e, classname, "oldnew_eye");
		nx2 = bi::find (Ent (e), fld::classname, qstr::oldnew_eye).ofs ();
		// T_Damage(e, p, p, 500);
		qc::T_Damage (Ent (e), p, p, 500.0f);
		// n++;
		n = n + 1.0f;
		// e = nx2;
		e = nx2;
	}
	// }
	// return n;
	return n;
}

// vr_mg3_shub_test.qc:125
void MG3_ST_Attacks (Ent self, float phase, float n)
{
	const FnFrame frame (fnum::MG3_ST_Attacks);
	// self.mg3_shub_phase = phase;
	self.set (&qfields::mg3_shub_phase, phase);
	// self.count = 0;
	self.set (&qfields::count, 0.0f);
	// while(n > 0)
	for (;;)
	{
		frame.loop ();
		if (!(n > 0.0f))
			break;
		// self.cnt = 0;
		self.set (&qfields::cnt, 0.0f);
		// oldnew_attack();
		qc::oldnew_attack (self);
		// n--;
		n = n + -1.0f;
	}
	// }
	// };
}

// vr_mg3_shub_test.qc:137
void MG3_ST_Mark ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_ST_Mark);
	// void() MG3_ST_Mark = { mg3st_c1 = mg3_shub_spammers; mg3st_c2 = mg3_shub_swipers; mg3st_c3 = mg3_shub_vortices; mg3st_c4 = mg3_shub_blasters; mg3st_c5 = mg3_shu
	G->mg3st_c1 = G->mg3_shub_spammers;
	G->mg3st_c2 = G->mg3_shub_swipers;
	G->mg3st_c3 = G->mg3_shub_vortices;
	G->mg3st_c4 = G->mg3_shub_blasters;
	G->mg3st_c5 = G->mg3_shub_eyes;
}

// vr_mg3_shub_test.qc:139
float MG3_ST_Made (float a, float b, float c, float d, float e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_ST_Made);
	float t1 = F (86387); // (read before written on a path: the VM's slot)
	float t0;
	// return mg3_shub_spammers - mg3st_c1 == a && mg3_shub_swipers - mg3st_c2 == b && mg3_shub_vortices - mg3st_c3 == c &&
	t0 = (G->mg3_shub_spammers - G->mg3st_c1) == a;
	if (QI (t0))
	{
		t1 = (G->mg3_shub_swipers - G->mg3st_c2) == b;
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		t1 = (G->mg3_shub_vortices - G->mg3st_c3) == c;
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		// mg3_shub_blasters - mg3st_c4 == d && mg3_shub_eyes - mg3st_c5 == e;
		t1 = (G->mg3_shub_blasters - G->mg3st_c4) == d;
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		t1 = (G->mg3_shub_eyes - G->mg3st_c5) == e;
	}
	return t0 && t1;
}

// vr_mg3_shub_test.qc:144
Str MG3_ST_MadeStr ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_ST_MadeStr);
	// return sprintf("spammers %g swipers %g vortices %g blasters %g seekers %g", mg3_shub_spammers - mg3st_c1,
	// mg3_shub_swipers - mg3st_c2, mg3_shub_vortices - mg3st_c3, mg3_shub_blasters - mg3st_c4, mg3_shub_eyes - mg3st_c5);
	return bi::sprintf (qstr::spammers_g_swipers_g_vortices_g,
	                    G->mg3_shub_spammers - G->mg3st_c1,
	                    G->mg3_shub_swipers - G->mg3st_c2,
	                    G->mg3_shub_vortices - G->mg3st_c3,
	                    G->mg3_shub_blasters - G->mg3st_c4,
	                    G->mg3_shub_eyes - G->mg3st_c5);
}

// vr_mg3_shub_test.qc:150
void MG3_ST_PhaseStep ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_ST_PhaseStep);
	float want, hp, c, expect, spammers, swipers, left, inflight, t0;
	int t1 = I (86387); // (read before written on a path: the VM's slot)
	int p, m, oldself, t, e;
	glm::vec3 o;
	// entity p = VR_Player();
	p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	// entity m = mg3st_m;
	m = G->mg3st_m.ofs ();
	// entity oldself = self;
	oldself = G->self.ofs ();
	// if(mg3st_step == 1)
	if (G->mg3st_step == 1.0f)
	{
		// VR_Test_Begin("mg3shubtest");
		qc::VR_Test_Begin (qstr::mg3shubtest);
		// p.flags = p.flags | FL_GODMODE;
		t1 = QCPP_ADDRESS (p, fld::flags, 412034);
		QCPP_STOREP (t1, QI ((float)((int)E (p)->flags | (int)G->QVR_VRBITS0_OFFHAND_RELOADING_)));
		// mg3st_t = total_monsters;
		G->mg3st_t = G->total_monsters;
		// m = mg3st_m = MG3_ST_Shub(p);
		I (OFS_RETURN) = qc::MG3_ST_Shub (Ent (p)).ofs ();
		G->mg3st_m = Ent (I (OFS_RETURN));
		m = I (OFS_RETURN);
		// VR_Test_Check(m.classname == "monster_oldone_new" && m.model == "progs/oldone.mdl" && m.health == 12000 &&
		t0 = QCPP_SEQ (E (m)->classname, qstr::monster_oldone_new);
		if (QI (t0))
		{
			t1 = QI (QCPP_SEQ (E (m)->model, qstr::progs_oldone_mdl));
		}
		t0 = t0 && QF (t1);
		if (QI (t0))
		{
			t1 = QI (E (m)->health == 12000.0f);
		}
		t0 = t0 && QF (t1);
		if (QI (t0))
		{
			// m.max_health == 12000 && m.mg3_shub_phase == 0 && (m.flags & FL_MONSTER),
			t1 = QI (E (m)->max_health == 12000.0f);
		}
		t0 = t0 && QF (t1);
		if (QI (t0))
		{
			t1 = QI (E (m)->mg3_shub_phase == 0.0f);
		}
		t0 = t0 && QF (t1);
		if (QI (t0))
		{
			t1 = QI ((float)((int)E (m)->flags & (int)G->FL_MONSTER_));
		}
		t0 = t0 && QF (t1);
		// sprintf("Shub: her model, 12000 health, the prelude (%s %s %g, free %g)", m.classname, m.model, m.health, m.mg3_shub_free));
		bi::sprintf (qstr::shub_her_model_12000_health_the,
		             E (m)->classname.bits (),
		             E (m)->model.bits (),
		             E (m)->health,
		             E (m)->mg3_shub_free);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// VR_Test_Check(VR_Grapple_MonsterMass(m) == 10000, sprintf("10000 kg to the grapple (%g)", VR_Grapple_MonsterMass(m)));
		t0 = qc::VR_Grapple_MonsterMass (Ent (m)) == 10000.0f;
		F (OFS_RETURN) = qc::VR_Grapple_MonsterMass (Ent (m));
		bi::sprintf (qstr::n10000_kg_to_the_grapple_g, F (OFS_RETURN));
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// entity t = find(world, targetname, "mg3st_target");
		t = bi::find (G->world, fld::targetname, qstr::mg3st_target).ofs ();
		// if(!t) { t = spawn(); t.targetname = "mg3st_target"; t.use = MG3_ST_TargetUse; }
		if (!t)
		{
			t = bi::spawn ().ofs ();
			Ent (t).set (&qfields::targetname, qstr::mg3st_target);
			Ent (t).set (&qfields::use, G->MG3_ST_TargetUse);
		}
		// m.wave1 = "mg3st_target";
		Ent (m).set (&qfields::wave1, qstr::mg3st_target);
		// m.wave2 = "mg3st_target";
		Ent (m).set (&qfields::wave2, qstr::mg3st_target);
		// mg3st_used = 0;
		G->mg3st_used = 0.0f;
		// MG3_ST_Wake(m, p);
		qc::MG3_ST_Wake (Ent (m), Ent (p));
		// mg3st_step = 2; mg3st_next = time + 0.3;
		G->mg3st_step = 2.0f;
		G->mg3st_next = G->time + 0.300000012f;
		// return;
		return;
	}
	// if(mg3st_step == 2)
	if (G->mg3st_step == 2.0f)
	{
		// VR_Test_Check(m.enemy == p && m.think != oldnew_idle1, "awake: facing you");
		t0 = E (m)->enemy.ofs () == p;
		if (QI (t0))
		{
			t1 = QI (E (m)->think != G->oldnew_idle1);
		}
		qc::VR_Test_Check (float (t0 && QF (t1)), qstr::awake_facing_you);
		// vector o = m.origin;
		o = E (m)->origin;
		// VR_Push(m, '1 0 0', 700, 200);
		qc::VR_Push (Ent (m), glm::vec3 (1.0f, 0.0f, 0.0f), 700.0f, 200.0f);
		// VR_Test_Check(m.velocity == '0 0 0' && m.origin == o, "no shove moves her");
		t0 = qveq (E (m)->velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
		if (QI (t0))
		{
			t1 = QI (qveq (E (m)->origin, o));
		}
		qc::VR_Test_Check (float (t0 && QF (t1)), qstr::no_shove_moves_her);
		// mg3st_n = mg3_shub_eyes;
		G->mg3st_n = G->mg3_shub_eyes;
		// T_Damage(m, p, p, 10);
		qc::T_Damage (Ent (m), Ent (p), Ent (p), 10.0f);
		// VR_Test_Check(m.mg3_shub_phase == 1 && m.mg3_shub_immune && m.health == 11990,
		t1 = QI (E (m)->mg3_shub_immune);
		t0 = (E (m)->mg3_shub_phase == 1.0f) && QF (t1);
		if (QI (t0))
		{
			t1 = QI (E (m)->health == 11990.0f);
		}
		t0 = t0 && QF (t1);
		// sprintf("her first wound: phase 1, thrashing, immune (phase %g health %g)", m.mg3_shub_phase, m.health));
		bi::sprintf (qstr::her_first_wound_phase_1_thrashing, E (m)->mg3_shub_phase, E (m)->health);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// T_Damage(m, p, p, 100);
		qc::T_Damage (Ent (m), Ent (p), Ent (p), 100.0f);
		// VR_Test_Check(m.health == 11990, sprintf("immune: no damage while she thrashes (%g)", m.health));
		t0 = E (m)->health == 11990.0f;
		bi::sprintf (qstr::immune_no_damage_while_she_thrashes, E (m)->health);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// mg3st_step = 3; mg3st_next = time + 1.7;
		G->mg3st_step = 3.0f;
		G->mg3st_next = G->time + 1.70000005f;
		// return;
		return;
	}
	// if(mg3st_step >= 3 && mg3st_step <= 5)
	t1 = QI (G->mg3st_step <= 5.0f);
	if ((G->mg3st_step >= 3.0f) && QF (t1))
	{
		// float want = mg3st_step - 1;
		want = G->mg3st_step - 1.0f;
		// float hp = m.health;
		hp = E (m)->health;
		// VR_Test_Check(!m.mg3_shub_immune, "the thrash over: not immune");
		qc::VR_Test_Check (float (!E (m)->mg3_shub_immune), qstr::the_thrash_over_not_immune);
		// T_Damage(m, p, p, 3000);
		qc::T_Damage (Ent (m), Ent (p), Ent (p), 3000.0f);
		// VR_Test_Check(m.mg3_shub_phase == want && m.mg3_shub_immune && m.health == hp - 3000,
		t1 = QI (E (m)->mg3_shub_immune);
		t0 = (E (m)->mg3_shub_phase == want) && QF (t1);
		if (QI (t0))
		{
			t1 = QI (E (m)->health == (hp - 3000.0f));
		}
		t0 = t0 && QF (t1);
		// sprintf("under %g/4 of her health: phase %g (%g, health %g)", 5 - want, want, m.mg3_shub_phase, m.health));
		t1 = QI (5.0f - want);
		bi::sprintf (qstr::under_g_4_of_her_health, t1, want, E (m)->mg3_shub_phase, E (m)->health);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// if(want == 2)
		if (want == 2.0f)
		{
			// VR_Test_Check(mg3_shub_eyes == mg3st_n + 1 && find(world, classname, "oldnew_eye") != world, "phase 2: a seeker eye");
			t0 = G->mg3_shub_eyes == (G->mg3st_n + 1.0f);
			if (QI (t0))
			{
				t1 = QI (bi::find (G->world, fld::classname, qstr::oldnew_eye).ofs () != G->world.ofs ());
			}
			qc::VR_Test_Check (float (t0 && QF (t1)), qstr::phase_2_a_seeker_eye);
		}
		// VR_Test_Check(mg3st_used == want - 1, sprintf("her waves fired: %g (wave1 at 2, wave2 at 3 and 4)", mg3st_used));
		t0 = G->mg3st_used == (want - 1.0f);
		bi::sprintf (qstr::her_waves_fired_g_wave1_at, G->mg3st_used);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// mg3st_step = mg3st_step + 1; mg3st_next = time + 1.7;
		G->mg3st_step = G->mg3st_step + 1.0f;
		G->mg3st_next = G->time + 1.70000005f;
		// return;
		return;
	}
	// if(mg3st_step == 6)
	if (G->mg3st_step == 6.0f)
	{
		// mg3st_t = total_monsters;
		G->mg3st_t = G->total_monsters;
		// self = m;
		G->self = Ent (m);
		// self.mg3_shub_immune = 0;
		game::self ().set (&qfields::mg3_shub_immune, 0.0f);
		// MG3_ST_Mark(); MG3_ST_Attacks(1, 2);
		qc::MG3_ST_Mark ();
		qc::MG3_ST_Attacks (game::self (), 1.0f, 2.0f);
		// VR_Test_Check(MG3_ST_Made(1, 1, 0, 0, 0), sprintf("phase 1: a spammer, a swiper (%s)", MG3_ST_MadeStr()));
		t0 = qc::MG3_ST_Made (1.0f, 1.0f, 0.0f, 0.0f, 0.0f);
		I (OFS_RETURN) = qc::MG3_ST_MadeStr ().id ();
		bi::sprintf (qstr::phase_1_a_spammer_a_swiper, F (OFS_RETURN));
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// MG3_ST_Mark(); MG3_ST_Attacks(2, 3);
		qc::MG3_ST_Mark ();
		qc::MG3_ST_Attacks (game::self (), 2.0f, 3.0f);
		// VR_Test_Check(MG3_ST_Made(1, 1, 1, 0, 0), sprintf("phase 2: a vortex, a swiper, a spammer (%s)", MG3_ST_MadeStr()));
		t0 = qc::MG3_ST_Made (1.0f, 1.0f, 1.0f, 0.0f, 0.0f);
		I (OFS_RETURN) = qc::MG3_ST_MadeStr ().id ();
		bi::sprintf (qstr::phase_2_a_vortex_a_swiper, F (OFS_RETURN));
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// MG3_ST_Mark(); MG3_ST_Attacks(3, 4);
		qc::MG3_ST_Mark ();
		qc::MG3_ST_Attacks (game::self (), 3.0f, 4.0f);
		// VR_Test_Check(MG3_ST_Made(0, 3, 0, 1, 0), sprintf("phase 3: blasters, three swipers (%s)", MG3_ST_MadeStr()));
		t0 = qc::MG3_ST_Made (0.0f, 3.0f, 0.0f, 1.0f, 0.0f);
		I (OFS_RETURN) = qc::MG3_ST_MadeStr ().id ();
		bi::sprintf (qstr::phase_3_blasters_three_swipers_s, F (OFS_RETURN));
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// MG3_ST_Mark(); MG3_ST_Attacks(4, 4);
		qc::MG3_ST_Mark ();
		qc::MG3_ST_Attacks (game::self (), 4.0f, 4.0f);
		// VR_Test_Check(MG3_ST_Made(1, 1, 0, 1, 1), sprintf("phase 4: a spammer, a seeker, a swiper, blasters (%s)", MG3_ST_MadeStr()));
		t0 = qc::MG3_ST_Made (1.0f, 1.0f, 0.0f, 1.0f, 1.0f);
		I (OFS_RETURN) = qc::MG3_ST_MadeStr ().id ();
		bi::sprintf (qstr::phase_4_a_spammer_a_seeker, F (OFS_RETURN));
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// mg3st_n = MG3_ST_Count("oldnew_chunks");
		G->mg3st_n = qc::MG3_ST_Count (qstr::oldnew_chunks);
		// self.cnt = 1;
		game::self ().set (&qfields::cnt, 1.0f);
		// oldnew_attack();
		qc::oldnew_attack (game::self ());
		// VR_Test_Check(MG3_ST_Count("oldnew_chunks") == mg3st_n + 1 && self.cnt == 2, "a volley of diamonds between");
		F (OFS_RETURN) = qc::MG3_ST_Count (qstr::oldnew_chunks);
		t0 = F (OFS_RETURN) == (G->mg3st_n + 1.0f);
		if (QI (t0))
		{
			t1 = QI (E (G->self)->cnt == 2.0f);
		}
		qc::VR_Test_Check (float (t0 && QF (t1)), qstr::a_volley_of_diamonds_between);
		// MG3_ST_Mark();
		qc::MG3_ST_Mark ();
		// self.mg3_shub_immune = 1;
		game::self ().set (&qfields::mg3_shub_immune, 1.0f);
		// self.cnt = 0;
		game::self ().set (&qfields::cnt, 0.0f);
		// oldnew_attack();
		qc::oldnew_attack (game::self ());
		// VR_Test_Check(MG3_ST_Made(0, 0, 0, 0, 0) && self.cnt == 0, "none while immune");
		t0 = qc::MG3_ST_Made (0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
		t1 = QI (t0 != 0.0f);
		if (t1)
		{
			t1 = QI (E (G->self)->cnt == 0.0f);
		}
		qc::VR_Test_Check (float (t0 && QF (t1)), qstr::none_while_immune);
		// self.mg3_shub_immune = 0;
		game::self ().set (&qfields::mg3_shub_immune, 0.0f);
		// mg3st_n = mg3_shub_autogun;
		G->mg3st_n = G->mg3_shub_autogun;
		// float c = 1;
		c = 1.0f;
		// float expect = 0;
		expect = 0.0f;
		// while(c <= 5)
		for (;;)
		{
			frame.loop ();
			if (!(c <= 5.0f))
				break;
			// oldnew_autogun_check(1, 0.05 * c, c);
			qc::oldnew_autogun_check (1.0f, 0.0500000007f * c, c);
			// if(skill > 0 && c <= self.mg3_shub_phase + 2 && c <= skill + 1) expect++;
			t0 = G->skill > 0.0f;
			if (QI (t0))
			{
				t1 = QI (c <= (E (G->self)->mg3_shub_phase + 2.0f));
			}
			t0 = t0 && QF (t1);
			if (QI (t0))
			{
				t1 = QI (c <= (G->skill + 1.0f));
			}
			if (t0 && QF (t1))
			{
				expect = expect + 1.0f;
			}
			// c++;
			c = c + 1.0f;
		}
		// }
		// VR_Test_Check(mg3_shub_autogun - mg3st_n == expect, sprintf("her autoguns at skill %g: %g of 5 (%g)", skill, expect, mg3_shub_autogun - mg3st_n));
		t0 = (G->mg3_shub_autogun - G->mg3st_n) == expect;
		bi::sprintf (qstr::her_autoguns_at_skill_g_g, G->skill, expect, G->mg3_shub_autogun - G->mg3st_n);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// VR_Test_Check(total_monsters == mg3st_t + 5, sprintf("her eyes counted as they appear: %g (5)", total_monsters - mg3st_t));
		t0 = G->total_monsters == (G->mg3st_t + 5.0f);
		t1 = QI (G->total_monsters - G->mg3st_t);
		bi::sprintf (qstr::her_eyes_counted_as_they_appear, t1);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// mg3st_k = killed_monsters;
		G->mg3st_k = G->killed_monsters;
		// mg3st_n = MG3_ST_KillChildren(p, FALSE);
		G->mg3st_n = qc::MG3_ST_KillChildren (Ent (p), G->cVR_OffHand);
		// VR_Test_Check(mg3st_n == 7 && killed_monsters - mg3st_k == 5,
		t0 = G->mg3st_n == 7.0f;
		if (QI (t0))
		{
			t1 = QI ((G->killed_monsters - G->mg3st_k) == 5.0f);
		}
		t0 = t0 && QF (t1);
		// sprintf("killed: 5 eyes and 2 seekers (%g), the eyes counted dead (%g)", mg3st_n, killed_monsters - mg3st_k));
		bi::sprintf (qstr::killed_5_eyes_and_2_seekers, G->mg3st_n, G->killed_monsters - G->mg3st_k);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// self = oldself;
		G->self = Ent (oldself);
		// mg3st_step = 9; mg3st_next = time + 0.5; // (once their telefrag triggers are gone: 0.2 s)
		G->mg3st_step = 9.0f;
		G->mg3st_next = G->time + 0.5f;
		// return;
		return;
	}
	// if(mg3st_step == 9)
	if (G->mg3st_step == 9.0f)
	{
		// self = m;
		G->self = Ent (m);
		// spawn_blaster();
		qc::spawn_blaster (game::self ());
		// self = oldself;
		G->self = Ent (oldself);
		// mg3st_n2 = mg3_shub_blasts;
		G->mg3st_n2 = G->mg3_shub_blasts;
		// mg3st_step = 7; mg3st_next = time + 3;
		G->mg3st_step = 7.0f;
		G->mg3st_next = G->time + 3.0f;
		// return;
		return;
	}
	// if(mg3st_step == 7)
	if (G->mg3st_step == 7.0f)
	{
		// float spammers = 0, swipers = 0;
		spammers = 0.0f;
		swipers = 0.0f;
		// entity e = find(world, classname, "oldnew_child");
		e = bi::find (G->world, fld::classname, qstr::oldnew_child).ofs ();
		// while(e) { if(e.think == spammer_think) spammers++; if(e.think == oldnew_swipe) swipers++; e = find(e, classname, "oldnew_child"); }
		for (;;)
		{
			frame.loop ();
			if (!e)
				break;
			if (E (e)->think == G->spammer_think)
			{
				spammers = spammers + 1.0f;
			}
			if (E (e)->think == G->oldnew_swipe)
			{
				swipers = swipers + 1.0f;
			}
			e = bi::find (Ent (e), fld::classname, qstr::oldnew_child).ofs ();
		}
		// VR_Test_Check(spammers == 0 && swipers == 0, sprintf("spammers and swipers done and gone (%g, %g)", spammers, swipers));
		t0 = (spammers == 0.0f) && (swipers == 0.0f);
		bi::sprintf (qstr::spammers_and_swipers_done_and_gone, spammers, swipers);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// VR_Test_Check(mg3_shub_spam >= 39, sprintf("the spammers' plasma: 13 each (%g)", mg3_shub_spam));
		t0 = G->mg3_shub_spam >= 39.0f;
		bi::sprintf (qstr::the_spammers_plasma_13_each_g, G->mg3_shub_spam);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// VR_Test_Check(mg3_shub_blasts > mg3st_n2, sprintf("the eyes spiral spheres at you (%g)", mg3_shub_blasts - mg3st_n2));
		t0 = G->mg3_shub_blasts > G->mg3st_n2;
		bi::sprintf (qstr::the_eyes_spiral_spheres_at_you, G->mg3_shub_blasts - G->mg3st_n2);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// mg3st_k = killed_monsters;
		G->mg3st_k = G->killed_monsters;
		// mg3st_n = MG3_ST_KillChildren(p, TRUE);
		G->mg3st_n = qc::MG3_ST_KillChildren (Ent (p), G->TRUE_);
		// mg3st_step = 8; mg3st_next = time + 1.5;
		G->mg3st_step = 8.0f;
		G->mg3st_next = G->time + 1.5f;
		// return;
		return;
	}
	// if(mg3st_step == 8)
	if (G->mg3st_step == 8.0f)
	{
		// float left = MG3_ST_Count("oldnew_child") + MG3_ST_Count("oldnew_eye");
		F (OFS_RETURN) = qc::MG3_ST_Count (qstr::oldnew_child);
		t0 = F (OFS_RETURN);
		left = t0 + qc::MG3_ST_Count (qstr::oldnew_eye);
		// VR_Test_Check(left == 0, sprintf("every child dead: %g killed, the other eye spent its shots; %g left", mg3st_n, left));
		t0 = left == 0.0f;
		bi::sprintf (qstr::every_child_dead_g_killed_the, G->mg3st_n, left);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// VR_Test_Check(killed_monsters - mg3st_k == 2, sprintf("the blasters counted dead: %g (2)", killed_monsters - mg3st_k));
		t0 = (G->killed_monsters - G->mg3st_k) == 2.0f;
		bi::sprintf (qstr::the_blasters_counted_dead_g_2, G->killed_monsters - G->mg3st_k);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// float inflight = MG3_ST_Count("spam");
		inflight = qc::MG3_ST_Count (qstr::spam);
		// VR_Test_Check(mg3_shub_spamblasts + mg3_shub_spamhits + inflight == mg3_shub_spam && mg3_shub_spamblasts > 0,
		t0 = (((G->mg3_shub_spamblasts + G->mg3_shub_spamhits) + inflight) == G->mg3_shub_spam) &&
		     (G->mg3_shub_spamblasts > 0.0f);
		// mg3_shub_spam, mg3_shub_spamblasts, mg3_shub_spamhits, inflight));
		bi::sprintf (qstr::the_plasma_g_fired_g_blown, G->mg3_shub_spam, G->mg3_shub_spamblasts, G->mg3_shub_spamhits, inflight);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// m.mg3_shub_immune = 0;
		Ent (m).set (&qfields::mg3_shub_immune, 0.0f);
		// p.flags = p.flags - (p.flags & FL_GODMODE);
		t0 = E (p)->flags - (float)((int)E (p)->flags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_);
		Ent (p).set (&qfields::flags, t0);
		// MG3_ST_Total();
		qc::MG3_ST_Total ();
		// return;
		return;
	}
	// };
}

// vr_mg3_shub_test.qc:288
void MG3_ST_EndStep ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_ST_EndStep);
	float up, i, zs, t0;
	int t2 = I (86387); // (read before written on a path: the VM's slot)
	int p, m, z;
	glm::vec3 v;
	// entity p = VR_Player();
	p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	// entity m = mg3st_m;
	m = G->mg3st_m.ofs ();
	// if(mg3st_step == 20)
	if (G->mg3st_step == 20.0f)
	{
		// VR_Test_Begin("mg3shubtest");
		qc::VR_Test_Begin (qstr::mg3shubtest);
		// p.flags = p.flags | FL_GODMODE;
		Ent (p).set (&qfields::flags, (float)((int)E (p)->flags | (int)G->QVR_VRBITS0_OFFHAND_RELOADING_));
		// m = mg3st_m = MG3_ST_Shub(p);
		I (OFS_RETURN) = qc::MG3_ST_Shub (Ent (p)).ofs ();
		G->mg3st_m = Ent (I (OFS_RETURN));
		m = I (OFS_RETURN);
		// MG3_ST_Wake(m, p);
		qc::MG3_ST_Wake (Ent (m), Ent (p));
		// entity oldself = self;
		// self = m;
		{
			const SelfScope selfScope {Ent (m)};
			// spawn_blaster();
			qc::spawn_blaster (game::self ());
			// spawn_eye();
			qc::spawn_eye (game::self ());
			// MG3_SZombie_Raise();
			qc::MG3_SZombie_Raise ();
			// MG3_SZombie_Raise();
			qc::MG3_SZombie_Raise ();
			// self = oldself;
		}
		// m.mg3_shub_phase = 4;
		Ent (m).set (&qfields::mg3_shub_phase, 4.0f);
		// m.mg3_shub_immune = 0;
		Ent (m).set (&qfields::mg3_shub_immune, 0.0f);
		// m.health = 100;
		Ent (m).set (&qfields::health, 100.0f);
		// mg3st_k = killed_monsters;
		G->mg3st_k = G->killed_monsters;
		// mg3st_n = mg3_shub_gibs;
		G->mg3st_n = G->mg3_shub_gibs;
		// T_Damage(m, p, p, 200);
		qc::T_Damage (Ent (m), Ent (p), Ent (p), 200.0f);
		// VR_Test_Check(m.takedamage == DAMAGE_NO && m.mg3_shub_immune && killed_monsters == mg3st_k + 1,
		t2 = QI (E (m)->mg3_shub_immune);
		t0 = (E (m)->takedamage == G->cVR_OffHand) && QF (t2);
		if (QI (t0))
		{
			t2 = QI (G->killed_monsters == (G->mg3st_k + 1.0f));
		}
		t0 = t0 && QF (t2);
		// sprintf("killed: counted, immune, dying (%g)", killed_monsters - mg3st_k));
		bi::sprintf (qstr::killed_counted_immune_dying_g, G->killed_monsters - G->mg3st_k);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// VR_Test_Check(find(world, classname, "oldnew_zombie_cleaner") != world, "her zombies' cleaner set");
		qc::VR_Test_Check (float (bi::find (G->world, fld::classname, qstr::oldnew_zombie_cleaner).ofs () != G->world.ofs ()),
		                   qstr::her_zombies_cleaner_set);
		// mg3st_step = 21; mg3st_next = time + 1;
		G->mg3st_step = 21.0f;
		G->mg3st_next = G->time + 1.0f;
		// return;
		return;
	}
	// if(mg3st_step == 21)
	if (G->mg3st_step == 21.0f)
	{
		// VR_Test_Check(MG3_ST_Count("oldnew_child") == 0 && MG3_ST_Count("oldnew_eye") == 0, "her children gone");
		t0 = qc::MG3_ST_Count (qstr::oldnew_child) == 0.0f;
		if (QI (t0))
		{
			t2 = QI (qc::MG3_ST_Count (qstr::oldnew_eye) == 0.0f);
		}
		qc::VR_Test_Check (float (t0 && QF (t2)), qstr::her_children_gone);
		// VR_Test_Check(m.classname == "monster_oldone_new" && intermission_running == 0, "still thrashing");
		qc::VR_Test_Check (float (float (QCPP_SEQ (E (m)->classname, qstr::monster_oldone_new)) &&
		                          float (G->intermission_running == 0.0f)),
		                   qstr::still_thrashing);
		// mg3st_step = 22; mg3st_next = time + 5;
		G->mg3st_step = 22.0f;
		G->mg3st_next = G->time + 5.0f;
		// return;
		return;
	}
	// if(mg3st_step == 22)
	if (G->mg3st_step == 22.0f)
	{
		// float up = 0, i = 0;
		up = 0.0f;
		i = 0.0f;
		// while(i < 100) { vector v = MG3_Shub_SphereDir(i); if(v_z > 0) up++; i++; }
		for (;;)
		{
			frame.loop ();
			if (!(i < 100.0f))
				break;
			v = qc::MG3_Shub_SphereDir (i);
			if (v.z > 0.0f)
			{
				up = up + 1.0f;
			}
			i = i + 1.0f;
		}
		// VR_Test_Check(m.modelindex == 0 && !m.takedamage, "burst: gone");
		t0 = E (m)->modelindex == 0.0f;
		if (QI (t0))
		{
			t2 = QI (!E (m)->takedamage);
		}
		qc::VR_Test_Check (float (t0 && QF (t2)), qstr::burst_gone);
		// VR_Test_Check(mg3_shub_gibs - mg3st_n == up, sprintf("her gibs: %g (%g)", mg3_shub_gibs - mg3st_n, up));
		t0 = (G->mg3_shub_gibs - G->mg3st_n) == up;
		bi::sprintf (qstr::her_gibs_g_g, G->mg3_shub_gibs - G->mg3st_n, up);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// float zs = 0;
		zs = 0.0f;
		// entity z = find(world, classname, "monster_zombie");
		z = bi::find (G->world, fld::classname, qstr::monster_zombie).ofs ();
		// while(z) { if(MG3_SZombie_Is(z)) zs++; z = find(z, classname, "monster_zombie"); }
		for (;;)
		{
			frame.loop ();
			if (!z)
				break;
			t0 = qc::MG3_SZombie_Is (Ent (z)) != 0.0f;
			if (QI (t0))
			{
				zs = zs + 1.0f;
			}
			z = bi::find (Ent (z), fld::classname, qstr::monster_zombie).ofs ();
		}
		// VR_Test_Check(zs == 0, sprintf("her zombies gibbed by her cleaner: %g left", zs));
		t0 = zs == 0.0f;
		bi::sprintf (qstr::her_zombies_gibbed_by_her_cleaner, zs);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		qc::VR_Test_Check (float (!bi::find (G->world, fld::classname, qstr::oldnew_zombie_cleaner).ofs ()),
		                   Str::engine ("her zombies' cleaner gone, its work done"));
		{
			// One of her shots against a door (a brush model without health).
			const Ent door = bi::spawn (), shot = bi::spawn ();
			door.set (&qfields::solid, 4.0f); // SOLID_BSP
			const SelfScope selfScope (shot);
			const Ent other0 = G->other;
			G->other = door;
			qc::oldnew_spam_touch ();
			G->other = other0;
			qc::VR_Test_Check (float (shot.ed ()->free), Str::engine ("her shot stopped by a door is gone"));
			bi::remove (door);
		}
		// if(m.mg3_shub_free)
		if (E (m)->mg3_shub_free != 0.0f)
		{
			// VR_Test_Check(intermission_running == 0, "a free Shub ends nothing");
			qc::VR_Test_Check (float (G->intermission_running == 0.0f), qstr::a_free_shub_ends_nothing);
			// p.flags = p.flags - (p.flags & FL_GODMODE);
			t0 = E (p)->flags - (float)((int)E (p)->flags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_);
			Ent (p).set (&qfields::flags, t0);
			// MG3_ST_Total();
			qc::MG3_ST_Total ();
			// return;
			return;
		}
		// VR_Test_Check(intermission_running == 1 && nextmap == "start" && MG_intermissiontext == "$map_dopa_endtext_final",
		t0 = (G->intermission_running == 1.0f) && QCPP_SEQ (G->nextmap, qstr::start);
		t0 = t0 && QCPP_SEQ (G->MG_intermissiontext, qstr::map_dopa_endtext_final);
		// sprintf("the ending: intermission %g, next map %s, text %s", intermission_running, nextmap, MG_intermissiontext));
		bi::sprintf (qstr::the_ending_intermission_g_next_map, G->intermission_running, G->nextmap, G->MG_intermissiontext);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// mg3st_step = 23; mg3st_next = time + 2.5;
		G->mg3st_step = 23.0f;
		G->mg3st_next = G->time + 2.5f;
		// return;
		return;
	}
	// if(mg3st_step == 23 || mg3st_step == 24)
	if ((G->mg3st_step == 23.0f) || (G->mg3st_step == 24.0f))
	{
		// entity oldself2 = self;
		// self = p;
		{
			const SelfScope selfScope2 {Ent (p)};
			// ExitIntermission();
			qc::ExitIntermission ();
			// self = oldself2;
		}
		// if(mg3st_step == 23)
		if (G->mg3st_step == 23.0f)
		{
			// VR_Test_Check(intermission_running == 2 && MG_intermissiontext == "", sprintf("a press: the final text (stage %g)", intermission_running));
			t0 = (G->intermission_running == 2.0f) && QCPP_SEQ (G->MG_intermissiontext, qstr::empty);
			bi::sprintf (qstr::a_press_the_final_text_stage, G->intermission_running);
			qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
			// mg3st_step = 24; mg3st_next = time + 1.5;
			G->mg3st_step = 24.0f;
			G->mg3st_next = G->time + 1.5f;
			// return;
			return;
		}
		// VR_Test_Check(intermission_running == 3, sprintf("another: the credits (stage %g; disconnect, menu_credits queued)", intermission_running));
		t0 = G->intermission_running == 3.0f;
		bi::sprintf (qstr::another_the_credits_stage_g_disconnect, G->intermission_running);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// MG3_ST_Total();
		qc::MG3_ST_Total ();
		// return;
		return;
	}
	// };
}

// vr_mg3_shub_test.qc:365
float MG3_ST_SZombies (float alive)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_ST_SZombies);
	float n, t0;
	int e;
	bool t1;
	// float n = 0;
	n = 0.0f;
	// entity e = find(world, classname, "monster_zombie");
	e = bi::find (G->world, fld::classname, qstr::monster_zombie).ofs ();
	// while(e) { if(e.mg3_szombie && (!alive || e.health > 0)) n++; e = find(e, classname, "monster_zombie"); }
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		t0 = E (e)->mg3_szombie;
		t1 = t0 != 0.0f;
		if (t1)
		{
			t1 = !alive || E (e)->health > 0.0f;
		}
		if (t0 && t1)
		{
			n = n + 1.0f;
		}
		e = bi::find (Ent (e), fld::classname, qstr::monster_zombie).ofs ();
	}
	// return n;
	return n;
}

// vr_mg3_shub_test.qc:374
void MG3_ST_ZombieStep ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_ST_ZombieStep);
	float spawns, rested, pillars, good, at, i, hp, up, n, d, feet, onground, t0;
	int t1 = I (86387); // (read before written on a path: the VM's slot)
	int p, m, oldself, e, z, s1, g_, e2, nx, bl;
	// entity p = VR_Player();
	p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	// entity m = mg3st_m;
	m = G->mg3st_m.ofs ();
	// entity oldself = self;
	oldself = G->self.ofs ();
	// if(mg3st_step == 50)
	if (G->mg3st_step == 50.0f)
	{
		// VR_Test_Begin("mg3shubtest");
		qc::VR_Test_Begin (qstr::mg3shubtest);
		// p.flags = p.flags | FL_GODMODE;
		Ent (p).set (&qfields::flags, (float)((int)E (p)->flags | (int)G->QVR_VRBITS0_OFFHAND_RELOADING_));
		// m = mg3st_m = MG3_ST_Shub(p);
		I (OFS_RETURN) = qc::MG3_ST_Shub (Ent (p)).ofs ();
		G->mg3st_m = Ent (I (OFS_RETURN));
		m = I (OFS_RETURN);
		// float spawns = 0, rested = 0;
		spawns = 0.0f;
		rested = 0.0f;
		// entity e = find(world, classname, "info_szombie_spawn");
		e = bi::find (G->world, fld::classname, qstr::info_szombie_spawn).ofs ();
		// while(e) { spawns++; if(e.wait == -1) rested++; e = find(e, classname, "info_szombie_spawn"); }
		for (;;)
		{
			frame.loop ();
			if (!e)
				break;
			spawns = spawns + 1.0f;
			if (E (e)->wait == -1.0f)
			{
				rested = rested + 1.0f;
			}
			e = bi::find (Ent (e), fld::classname, qstr::info_szombie_spawn).ofs ();
		}
		// VR_Test_Check(spawns == 36 && rested == 36, sprintf("boss2's 36 shub zombie spawns, unused (%g, %g)", spawns, rested));
		t1 = QI (rested == 36.0f);
		t0 = (spawns == 36.0f) && QF (t1);
		bi::sprintf (qstr::boss2_s_36_shub_zombie_spawns, spawns, rested);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// float pillars = 0, good = 0;
		pillars = 0.0f;
		good = 0.0f;
		// e = find(world, classname, "func_breakable");
		e = bi::find (G->world, fld::classname, qstr::func_breakable).ofs ();
		// while(e)
		for (;;)
		{
			frame.loop ();
			if (!e)
				break;
			// pillars++;
			pillars = pillars + 1.0f;
			// if(e.solid == SOLID_BSP && e.movetype == MOVETYPE_PUSH && e.health == 10000 && e.takedamage) good++;
			t0 = E (e)->solid == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
			if (QI (t0))
			{
				t1 = QI (E (e)->movetype == G->AID_PLASMA_);
			}
			t0 = t0 && QF (t1);
			if (QI (t0))
			{
				t1 = QI (E (e)->health == 10000.0f);
			}
			t0 = t0 && QF (t1);
			t1 = QI (E (e)->takedamage);
			if (t0 && QF (t1))
			{
				good = good + 1.0f;
			}
			// e = find(e, classname, "func_breakable");
			e = bi::find (Ent (e), fld::classname, qstr::func_breakable).ofs ();
		}
		// }
		// VR_Test_Check(pillars == 8 && good == 8, sprintf("its 8 pillars, solid pushers of 10000 (%g, %g)", pillars, good));
		t1 = QI (good == 8.0f);
		t0 = (pillars == 8.0f) && QF (t1);
		bi::sprintf (qstr::its_8_pillars_solid_pushers_of, pillars, good);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// mg3st_t = total_monsters;
		G->mg3st_t = G->total_monsters;
		// self = m;
		G->self = Ent (m);
		// MG3_SZombie_Raise();
		qc::MG3_SZombie_Raise ();
		// self = oldself;
		G->self = Ent (oldself);
		// entity z = find(world, classname, "monster_zombie");
		z = bi::find (G->world, fld::classname, qstr::monster_zombie).ofs ();
		// while(z && !z.mg3_szombie) z = find(z, classname, "monster_zombie");
		for (;;)
		{
			frame.loop ();
			if (z)
			{
				t0 = !E (z)->mg3_szombie;
			}
			t0 = QF (z) && t0;
			if (!QI (t0))
				break;
			z = bi::find (Ent (z), fld::classname, qstr::monster_zombie).ofs ();
		}
		// mg3st_z = z;
		G->mg3st_z = Ent (z);
		// e = find(world, classname, "info_szombie_spawn");
		e = bi::find (G->world, fld::classname, qstr::info_szombie_spawn).ofs ();
		// float at = FALSE;
		at = 0.0f;
		// while(e) { if(e.origin == z.origin && e.wait > time) at = TRUE; e = find(e, classname, "info_szombie_spawn"); }
		for (;;)
		{
			frame.loop ();
			if (!e)
				break;
			t0 = qveq (E (e)->origin, E (z)->origin);
			if (QI (t0))
			{
				t1 = QI (E (e)->wait > G->time);
			}
			if (t0 && QF (t1))
			{
				at = G->TRUE_;
			}
			e = bi::find (Ent (e), fld::classname, qstr::info_szombie_spawn).ofs ();
		}
		// VR_Test_Check(z && at && z.solid == SOLID_NOT && z.frame == MG3_ZOMBIE_PAINE12 + 1 && z.inpain == 2 && z.health == 60 &&
		t0 = QF (z) && at;
		if (QI (t0))
		{
			t1 = QI (E (z)->solid == G->cVR_OffHand);
		}
		t0 = t0 && QF (t1);
		if (QI (t0))
		{
			t1 = QI (E (z)->frame == 174.0f);
		}
		t0 = t0 && QF (t1);
		if (QI (t0))
		{
			t1 = QI (E (z)->inpain == 2.0f);
		}
		t0 = t0 && QF (t1);
		if (QI (t0))
		{
			t1 = QI (E (z)->health == 60.0f);
		}
		t0 = t0 && QF (t1);
		if (QI (t0))
		{
			// z.enemy == p && total_monsters == mg3st_t + 1 && z.model == "progs/zombie.mdl",
			t1 = QI (E (z)->enemy.ofs () == p);
		}
		t0 = t0 && QF (t1);
		if (QI (t0))
		{
			t1 = QI (G->total_monsters == (G->mg3st_t + 1.0f));
		}
		t0 = t0 && QF (t1);
		if (QI (t0))
		{
			t1 = QI (QCPP_SEQ (E (z)->model, qstr::progs_zombie_mdl));
		}
		t0 = t0 && QF (t1);
		// sprintf("a shub zombie raised: lying at a spawn point (resting now), 60, counted, after you (%v)", z.origin));
		bi::sprintf (qstr::a_shub_zombie_raised_lying_at, E (z)->origin);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// VR_Test_Check(VR_Decap_HeadModel(z) == "progs/h_zombie.mdl", "a zombie's head to lose");
		qc::VR_Test_Check (float (QCPP_SEQ (qc::VR_Decap_HeadModel (Ent (z)), qstr::progs_h_zombie_mdl)),
		                   qstr::a_zombie_s_head_to_lose);
		// float i = 0;
		i = 0.0f;
		// self = m;
		G->self = Ent (m);
		// while(i < 40) { MG3_SZombie_Raise(); i++; }
		for (;;)
		{
			frame.loop ();
			if (!(i < 40.0f))
				break;
			qc::MG3_SZombie_Raise ();
			i = i + 1.0f;
		}
		// self = oldself;
		G->self = Ent (oldself);
		// mg3st_n = MG3_ST_SZombies(TRUE);
		G->mg3st_n = qc::MG3_ST_SZombies (G->TRUE_);
		// VR_Test_Check(mg3st_n == 33 && total_monsters == mg3st_t + 33, sprintf("at most 33 alive (%g; counted %g)", mg3st_n, total_monsters - mg3st_t));
		t0 = G->mg3st_n == 33.0f;
		if (QI (t0))
		{
			t1 = QI (G->total_monsters == (G->mg3st_t + 33.0f));
		}
		t0 = t0 && QF (t1);
		bi::sprintf (qstr::at_most_33_alive_g_counted, G->mg3st_n, G->total_monsters - G->mg3st_t);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// entity s1 = spawn();
		s1 = bi::spawn ().ofs ();
		// s1.owner = m;
		Ent (s1).set (&qfields::owner, Ent (m));
		// s1.classname = "spike";
		Ent (s1).set (&qfields::classname, qstr::spike);
		// s1.nextthink = time + 5;
		t1 = QCPP_ADDRESS (s1, fld::nextthink, 412958);
		QCPP_STOREP (t1, QI (G->time + 5.0f));
		// self = s1; other = z;
		G->self = Ent (s1);
		G->other = Ent (z);
		// sphere_mis_touch();
		qc::sphere_mis_touch ();
		// self = oldself;
		G->self = Ent (oldself);
		// VR_Test_Check(z.health == 60 && s1.nextthink == -1, "her sphere passes it (gone, no harm)"); // (freed: nextthink -1)
		t0 = E (z)->health == 60.0f;
		if (QI (t0))
		{
			t1 = QI (E (s1)->nextthink == -1.0f);
		}
		qc::VR_Test_Check (float (t0 && QF (t1)), qstr::her_sphere_passes_it_gone_no);
		// self = z;
		G->self = Ent (z);
		// z.enemy = p;
		t0 = QF (QCPP_ADDRESS (z, fld::enemy, 412973));
		QCPP_STOREP (QI (t0), p);
		// makevectors(z.angles);
		bi::makevectors (E (z)->angles);
		// ZombieFireGrenade('-10 -22 30');
		qc::ZombieFireGrenade (game::self (), glm::vec3 (-10.0f, -22.0f, 30.0f));
		// self = oldself;
		G->self = Ent (oldself);
		// entity g = find(world, classname, "zgrenade");
		g_ = bi::find (G->world, fld::classname, qstr::zgrenade).ofs ();
		// while(g && g.owner != z) g = find(g, classname, "zgrenade");
		for (;;)
		{
			frame.loop ();
			if (g_)
			{
				t0 = E (g_)->owner.ofs () != z;
			}
			t0 = QF (g_) && t0;
			if (!QI (t0))
				break;
			g_ = bi::find (Ent (g_), fld::classname, qstr::zgrenade).ofs ();
		}
		// float hp = m.health;
		hp = E (m)->health;
		// self = g; other = m;
		G->self = Ent (g_);
		G->other = Ent (m);
		// g.touch();
		t0 = E (g_)->touch.bits ();
		QCALLD (QI (t0));
		// self = oldself;
		G->self = Ent (oldself);
		// VR_Test_Check(g && m.health == hp && g.nextthink == -1, sprintf("its flesh passes her (%g)", m.health));
		if (g_)
		{
			t0 = E (m)->health == hp;
		}
		t0 = QF (g_) && t0;
		if (QI (t0))
		{
			t1 = QI (E (g_)->nextthink == -1.0f);
		}
		t0 = t0 && QF (t1);
		bi::sprintf (qstr::its_flesh_passes_her_g, E (m)->health);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// mg3st_step = 51; mg3st_next = time + 8;
		G->mg3st_step = 51.0f;
		G->mg3st_next = G->time + 8.0f;
		// return;
		return;
	}
	// if(mg3st_step == 51)
	if (G->mg3st_step == 51.0f)
	{
		// float up = 0;
		up = 0.0f;
		// entity e2 = find(world, classname, "monster_zombie");
		e2 = bi::find (G->world, fld::classname, qstr::monster_zombie).ofs ();
		// while(e2) { if(e2.mg3_szombie && e2.health > 0 && e2.solid == SOLID_SLIDEBOX) up++; e2 = find(e2, classname, "monster_zombie"); }
		for (;;)
		{
			frame.loop ();
			if (!e2)
				break;
			t0 = E (e2)->mg3_szombie;
			t1 = QI (t0 != 0.0f);
			if (t1)
			{
				t1 = QI (E (e2)->health > 0.0f);
			}
			t0 = t0 && QF (t1);
			if (QI (t0))
			{
				t1 = QI (E (e2)->solid == G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
			}
			if (t0 && QF (t1))
			{
				up = up + 1.0f;
			}
			e2 = bi::find (Ent (e2), fld::classname, qstr::monster_zombie).ofs ();
		}
		// VR_Test_Check(up >= 1 && mg3st_z.solid == SOLID_SLIDEBOX, sprintf("up 7 s later: %g of %g standing (the rest wait for room)", up, MG3_ST_SZombies(TRUE)));
		t0 = up >= 1.0f;
		if (QI (t0))
		{
			t1 = QI (E (G->mg3st_z)->solid == G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		}
		t0 = t0 && QF (t1);
		F (OFS_RETURN) = qc::MG3_ST_SZombies (G->TRUE_);
		bi::sprintf (qstr::up_7_s_later_g_of, up, F (OFS_RETURN));
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// mg3st_k = killed_monsters;
		G->mg3st_k = G->killed_monsters;
		// T_Damage(mg3st_z, m, m, 100);
		qc::T_Damage (G->mg3st_z, Ent (m), Ent (m), 100.0f);
		// VR_Test_Check(mg3st_z.health <= 0 && killed_monsters == mg3st_k + 1, "a 100 kills one, counted");
		t0 = E (G->mg3st_z)->health <= 0.0f;
		if (QI (t0))
		{
			t1 = QI (G->killed_monsters == (G->mg3st_k + 1.0f));
		}
		qc::VR_Test_Check (float (t0 && QF (t1)), qstr::a_100_kills_one_counted);
		// float n = 0;
		n = 0.0f;
		// e2 = find(world, classname, "monster_zombie");
		e2 = bi::find (G->world, fld::classname, qstr::monster_zombie).ofs ();
		// while(e2) { entity nx = find(e2, classname, "monster_zombie"); if(MG3_SZombie_Is(e2)) { T_Damage(e2, p, p, 200); n++; } e2 = nx; }
		for (;;)
		{
			frame.loop ();
			if (!e2)
				break;
			nx = bi::find (Ent (e2), fld::classname, qstr::monster_zombie).ofs ();
			t0 = qc::MG3_SZombie_Is (Ent (e2)) != 0.0f;
			if (QI (t0))
			{
				qc::T_Damage (Ent (e2), Ent (p), Ent (p), 200.0f);
				n = n + 1.0f;
			}
			e2 = nx;
		}
		// VR_Test_Check(MG3_ST_SZombies(TRUE) == 0 && killed_monsters == mg3st_k + 1 + n, sprintf("all %g more killed, counted", n));
		t0 = qc::MG3_ST_SZombies (G->TRUE_) == 0.0f;
		if (QI (t0))
		{
			t1 = QI (G->killed_monsters == ((G->mg3st_k + 1.0f) + n));
		}
		t0 = t0 && QF (t1);
		bi::sprintf (qstr::all_g_more_killed_counted, n);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// mg3st_b = find(world, classname, "func_breakable");
		G->mg3st_b = Ent (bi::find (G->world, fld::classname, qstr::func_breakable).ofs ());
		// while(mg3st_b && mg3st_b.model != "*52") mg3st_b = find(mg3st_b, classname, "func_breakable");
		for (;;)
		{
			frame.loop ();
			if (G->mg3st_b)
			{
				t0 = QCPP_SNE (E (G->mg3st_b)->model, qstr::n52);
			}
			t0 = G->mg3st_b.bits () && t0;
			if (!QI (t0))
				break;
			G->mg3st_b = Ent (bi::find (G->mg3st_b, fld::classname, qstr::func_breakable).ofs ());
		}
		// mg3st_z0 = mg3st_b.origin_z;
		G->mg3st_z0 = E (G->mg3st_b)->origin.z;
		// T_Damage(mg3st_b, p, p, 10);
		qc::T_Damage (G->mg3st_b, Ent (p), Ent (p), 10.0f);
		// VR_Test_Check(mg3st_b.health == 10000 && mg3st_b.velocity_z == -20, "a pillar hit: sinking, its health back");
		t0 = E (G->mg3st_b)->health == 10000.0f;
		if (QI (t0))
		{
			t1 = QI (E (G->mg3st_b)->velocity.z == -20.0f);
		}
		qc::VR_Test_Check (float (t0 && QF (t1)), qstr::a_pillar_hit_sinking_its_health);
		// mg3st_step = 52; mg3st_next = time + 1.5;
		G->mg3st_step = 52.0f;
		G->mg3st_next = G->time + 1.5f;
		// return;
		return;
	}
	// if(mg3st_step == 52)
	if (G->mg3st_step == 52.0f)
	{
		// float d = mg3st_z0 - mg3st_b.origin_z;
		d = G->mg3st_z0 - E (G->mg3st_b)->origin.z;
		// VR_Test_Check(fabs(d - 20) < 1 && mg3st_b.velocity == '0 0 0', sprintf("20 down, stopped (%g)", d));
		t0 = qbi::fabs (d - 20.0f) < 1.0f;
		if (QI (t0))
		{
			t1 = QI (qveq (E (G->mg3st_b)->velocity, glm::vec3 (0.0f, 0.0f, 0.0f)));
		}
		t0 = t0 && QF (t1);
		bi::sprintf (qstr::n20_down_stopped_g, d);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// entity bl = spawn();
		bl = bi::spawn ().ofs ();
		// setorigin(bl, (mg3st_b.absmin + mg3st_b.absmax) * 0.5 + '0 -100 0');
		bi::setorigin (Ent (bl),
		               ((E (G->mg3st_b)->absmin + E (G->mg3st_b)->absmax) * 0.5f) + glm::vec3 (0.0f, -100.0f, 0.0f));
		// bl.origin_z = 32;
		QSETF (bl, fld::origin_z, 413172, 32.0f);
		// T_RadiusDamage(bl, bl, 100, world);
		qc::T_RadiusDamage (Ent (bl), Ent (bl), 100.0f, G->world);
		// remove(bl);
		bi::remove (Ent (bl));
		// VR_Test_Check(mg3st_b.velocity_z == -20, "a blast beside it sinks it");
		qc::VR_Test_Check (float (E (G->mg3st_b)->velocity.z == -20.0f), qstr::a_blast_beside_it_sinks_it);
		// setorigin(p, '2840 -496 0' + '0 0 1' * (mg3st_b.absmax_z + 26));
		bi::setorigin (Ent (p),
		               glm::vec3 (2840.0f, -496.0f, 0.0f) +
		                   (glm::vec3 (0.0f, 0.0f, 1.0f) * (E (G->mg3st_b)->absmax.z + 26.0f)));
		// p.velocity = '0 0 0';
		Ent (p).set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
		// traceline('2700 -496 64', '2700 -496 -64', TRUE, p); // (the floor beside it)
		bi::traceline (glm::vec3 (2700.0f, -496.0f, 64.0f), glm::vec3 (2700.0f, -496.0f, -64.0f), G->TRUE_, Ent (p));
		// mg3st_floor = trace_endpos_z;
		G->mg3st_floor = G->trace_endpos.z;
		// mg3st_n = 0;
		G->mg3st_n = 0.0f;
		// mg3st_step = 53; mg3st_next = time + 0.5;
		G->mg3st_step = 53.0f;
		G->mg3st_next = G->time + 0.5f;
		// return;
		return;
	}
	// if(mg3st_step == 53)
	if (G->mg3st_step == 53.0f)
	{
		// T_Damage(mg3st_b, p, p, 1);
		qc::T_Damage (G->mg3st_b, Ent (p), Ent (p), 1.0f);
		// mg3st_n++;
		G->mg3st_n = G->mg3st_n + 1.0f;
		// if(mg3st_b.absmax_z > mg3st_floor + 2 && mg3st_n < 40) { mg3st_next = time + 0.9; return; }
		t0 = E (G->mg3st_b)->absmax.z > (G->mg3st_floor + 2.0f);
		if (t0 && (G->mg3st_n < 40.0f))
		{
			G->mg3st_next = G->time + 0.899999976f;
			return;
		}
		// mg3st_step = 54; mg3st_next = time + 3;
		G->mg3st_step = 54.0f;
		G->mg3st_next = G->time + 3.0f;
		// return;
		return;
	}
	// if(mg3st_step == 54)
	if (G->mg3st_step == 54.0f)
	{
		// float feet = p.origin_z + p.mins_z;
		feet = E (p)->origin.z + E (p)->mins.z;
		// float onground = (p.flags & FL_ONGROUND) != 0;
		onground = (float)((int)E (p)->flags & (int)G->FL_ONGROUND_) != 0.0f;
		// VR_Test_Check(mg3st_b.absmax_z < mg3st_floor + 2 && feet >= mg3st_floor - 1 && pointcontents(p.origin) != CONTENT_SOLID &&
		t1 = QI (G->mg3st_floor + 2.0f);
		t0 = E (G->mg3st_b)->absmax.z < QF (t1);
		if (QI (t0))
		{
			t1 = QI (feet >= (G->mg3st_floor - 1.0f));
		}
		t0 = t0 && QF (t1);
		if (QI (t0))
		{
			t1 = QI (bi::pointcontents (E (p)->origin) != G->CONTENT_SOLID_);
		}
		// onground, sprintf("you rode it down %g hits, the floor took you as it sank on: its top %g, the floor %g, your feet %g, on the ground %g",
		t0 = (t0 && QF (t1)) && onground;
		// mg3st_n, mg3st_b.absmax_z, mg3st_floor, feet, onground));
		bi::sprintf (qstr::you_rode_it_down_g_hits, G->mg3st_n, E (G->mg3st_b)->absmax.z, G->mg3st_floor, feet, onground);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// p.flags = p.flags - (p.flags & FL_GODMODE);
		t0 = E (p)->flags - (float)((int)E (p)->flags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_);
		Ent (p).set (&qfields::flags, t0);
		// MG3_ST_Total();
		qc::MG3_ST_Total ();
		// return;
		return;
	}
	// };
}

// vr_mg3_shub_test.qc:512
void MG3_ST_DummyStep ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_ST_DummyStep);
	float stands, t0, t1;
	int p, ternary, oldself, want, ternary_77503, e;
	// entity p = VR_Player();
	p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	// if(mg3st_step == 30 || mg3st_step == 33)
	if ((G->mg3st_step == 30.0f) || (G->mg3st_step == 33.0f))
	{
		// if(mg3st_step == 30) { VR_Test_Begin("mg3shubtest"); }
		if (G->mg3st_step == 30.0f)
		{
			qc::VR_Test_Begin (qstr::mg3shubtest);
		}
		// cvar_set("vr_dummy_type", mg3st_step == 30 ? "50" : "51");
		if (G->mg3st_step == 30.0f)
		{
			ternary = qstr::n50.id ();
		}
		else
		{
			ternary = qstr::n51.id ();
		}
		bi::cvar_set (qstr::vr_dummy_type, Str (ternary));
		// makevectors('0 1 0' * p.v_angle_y);
		bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (p)->v_angle.y);
		// entity oldself = self;
		oldself = G->self.ofs ();
		// self = spawn();
		G->self = Ent (bi::spawn ().ofs ());
		// self.classname = "vr_dummy";
		game::self ().set (&qfields::classname, qstr::vr_dummy);
		// setorigin(self, p.origin + v_forward * 300 + '0 0 16');
		bi::setorigin (G->self, (E (p)->origin + (G->v_forward * 300.0f)) + glm::vec3 (0.0f, 0.0f, 16.0f));
		// self.angles_y = p.v_angle_y + 180;
		QSETF (G->self, fld::angles_y, 413301, E (p)->v_angle.y + 180.0f);
		// vr_dummy();
		qc::vr_dummy ();
		// mg3st_d = self;
		G->mg3st_d = G->self;
		// self = oldself;
		G->self = Ent (oldself);
		// mg3st_step = mg3st_step + 1; mg3st_next = time + 1;
		G->mg3st_step = G->mg3st_step + 1.0f;
		G->mg3st_next = G->time + 1.0f;
		// return;
		return;
	}
	// if(mg3st_step == 31 || mg3st_step == 34)
	t1 = G->mg3st_step == 34.0f;
	if ((G->mg3st_step == 31.0f) || t1)
	{
		// string want = mg3st_step == 31 ? "progs/oldone.mdl" : "owned/mg3/progs/teleporter_eye.mdl";
		if (G->mg3st_step == 31.0f)
		{
			ternary_77503 = qstr::progs_oldone_mdl.id ();
		}
		else
		{
			ternary_77503 = qstr::owned_mg3_progs_teleporter_eye_mdl.id ();
		}
		want = ternary_77503;
		// VR_Test_Check(mg3st_d.model == want && (mg3st_step != 31 || mg3st_d.mg3_shub_free),
		t0 = QCPP_SEQ (E (G->mg3st_d)->model, want);
		if (QI (t0))
		{
			t1 = (G->mg3st_step != 31.0f) || E (G->mg3st_d)->mg3_shub_free;
		}
		t0 = t0 && t1;
		// sprintf("the dummy as %s (%s; free %g)", VR_Dummy_Name(mg3st_d), mg3st_d.model, mg3st_d.mg3_shub_free));
		I (OFS_RETURN) = qc::VR_Dummy_Name (G->mg3st_d).id ();
		bi::sprintf (qstr::the_dummy_as_s_s_free, F (OFS_RETURN), E (G->mg3st_d)->model.bits (), E (G->mg3st_d)->mg3_shub_free);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// cvar_set("vr_dummy_test", "1");
		bi::cvar_set (qstr::vr_dummy_test, qstr::n1);
		// mg3st_step = mg3st_step + 1; mg3st_next = time + 0.5;
		G->mg3st_step = G->mg3st_step + 1.0f;
		G->mg3st_next = G->time + 0.5f;
		// if(mg3st_step == 32) { cvar_set("vr_dummy_test", "1"); }
		if (G->mg3st_step == 32.0f)
		{
			bi::cvar_set (qstr::vr_dummy_test, qstr::n1);
		}
		// return;
		return;
	}
	// if(mg3st_step == 32 || mg3st_step == 35)
	if ((G->mg3st_step == 32.0f) || (G->mg3st_step == 35.0f))
	{
		// T_Damage(mg3st_d, p, p, 100000);
		qc::T_Damage (G->mg3st_d, Ent (p), Ent (p), 100000.0f);
		// mg3st_step = mg3st_step + 10; mg3st_next = time + 7;
		G->mg3st_step = G->mg3st_step + 10.0f;
		G->mg3st_next = G->time + 7.0f;
		// return;
		return;
	}
	// if(mg3st_step == 42 || mg3st_step == 45)
	if ((G->mg3st_step == 42.0f) || (G->mg3st_step == 45.0f))
	{
		// VR_Test_Check(intermission_running == 0, "killed as its enemy, it ends nothing");
		qc::VR_Test_Check (float (G->intermission_running == 0.0f), qstr::killed_as_its_enemy_it_ends);
		// float stands = 0;
		stands = 0.0f;
		// entity e = nextent(world);
		e = bi::nextent (G->world).ofs ();
		// while(e) { if(VR_IsDummy(e) && !e.vr_dummy_dead) stands++; e = nextent(e); }
		for (;;)
		{
			frame.loop ();
			if (!e)
				break;
			t0 = qc::VR_IsDummy (Ent (e));
			t1 = t0 != 0.0f;
			if (QI (t1))
			{
				t1 = !E (e)->vr_dummy_dead;
			}
			if (t0 && t1)
			{
				stands = stands + 1.0f;
			}
			e = bi::nextent (Ent (e)).ofs ();
		}
		// VR_Test_Check(stands == 1, sprintf("a dummy stands again (%g)", stands));
		t0 = stands == 1.0f;
		bi::sprintf (qstr::a_dummy_stands_again_g, stands);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// if(mg3st_step == 42)
		if (G->mg3st_step == 42.0f)
		{
			// e = nextent(world);
			e = bi::nextent (G->world).ofs ();
			// while(e) { if(VR_IsDummy(e)) remove(e); e = nextent(e); }
			for (;;)
			{
				frame.loop ();
				if (!e)
					break;
				t0 = qc::VR_IsDummy (Ent (e)) != 0.0f;
				if (QI (t0))
				{
					bi::remove (Ent (e));
				}
				e = bi::nextent (Ent (e)).ofs ();
			}
			// mg3st_step = 33; mg3st_next = time + 0.5;
			G->mg3st_step = 33.0f;
			G->mg3st_next = G->time + 0.5f;
			// return;
			return;
		}
		// cvar_set("vr_dummy_type", "0");
		bi::cvar_set (qstr::vr_dummy_type, qstr::n0);
		// MG3_ST_Total();
		qc::MG3_ST_Total ();
		// return;
		return;
	}
	// };
}

// vr_mg3_shub_test.qc:568
void MG3_ShubTestFrame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_ShubTestFrame);
	float request, t0;
	int os, oo, oa, oldself, oldother, oldact;
	// if(mg3st_step && time >= mg3st_next)
	if (G->mg3st_step && (G->time >= G->mg3st_next))
	{
		// entity os = self, oo = other, oa = activator;
		os = G->self.ofs ();
		oo = G->other.ofs ();
		oa = G->activator.ofs ();
		// if(mg3st_step < 20) MG3_ST_PhaseStep();
		if (G->mg3st_step < 20.0f)
		{
			qc::MG3_ST_PhaseStep ();
			// else if(mg3st_step < 30) MG3_ST_EndStep();
		}
		else if (G->mg3st_step < 30.0f)
		{
			qc::MG3_ST_EndStep ();
			// else if(mg3st_step < 50) MG3_ST_DummyStep();
		}
		else if (G->mg3st_step < 50.0f)
		{
			qc::MG3_ST_DummyStep ();
			// else if(mg3st_step < 60) MG3_ST_ZombieStep();
		}
		else if (G->mg3st_step < 60.0f)
		{
			qc::MG3_ST_ZombieStep ();
		}
		// self = os; other = oo; activator = oa;
		G->self = Ent (os);
		G->other = Ent (oo);
		G->activator = Ent (oa);
	}
	// float request = cvar_hget(cvarh_vr_mg3_shubtest);
	request = qbi::cvar_hget (G->cvarh_vr_mg3_shubtest);
	// if(!request) return;
	if (!QI (request))
	{
		return;
	}
	// cvar_set("vr_mg3_shubtest", "0");
	bi::cvar_set (qstr::vr_mg3_shubtest, qstr::n0);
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
	// if(request == 1) MG3_ST_Report();
	if (request == 1.0f)
	{
		qc::MG3_ST_Report ();
		// else if(!MG3_Shub_Available()) dprint("mg3shubtest: the Dawn of the Machine data is not there (no Shub)\n");
	}
	else
	{
		t0 = qc::MG3_Shub_Available ();
		if (!QI (t0))
		{
			bi::dprint (qstr::mg3shubtest_the_dawn_of_the_machine);
			// else if(request == 2) { mg3st_step = 1; mg3st_next = time; }
		}
		else
		{
			switch (qcpp_case (request))
			{
				case 2:
					G->mg3st_step = 1.0f;
					G->mg3st_next = G->time;
					// else if(request == 4) { mg3st_step = 20; mg3st_next = time; }
					break;
				case 4:
					G->mg3st_step = 20.0f;
					G->mg3st_next = G->time;
					// else if(request == 3)
					break;
				case 3:
					// if(mapname != "boss2") dprint("mg3shubtest: Dawn of the Machine's boss2 needed\n");
					if (QI (QCPP_SNE (G->mapname, qstr::boss2)))
					{
						bi::dprint (qstr::mg3shubtest_dawn_of_the_machine_s);
						// else { mg3st_step = 50; mg3st_next = time; }
					}
					else
					{
						G->mg3st_step = 50.0f;
						G->mg3st_next = G->time;
						// else if(request == 5) { mg3st_step = 30; mg3st_next = time; }
					}
					break;
				case 5:
					G->mg3st_step = 30.0f;
					G->mg3st_next = G->time;
					// else dprint(sprintf("mg3shubtest: unknown request %g\n", request));
					break;
				default:
					bi::dprint (bi::sprintf (qstr::mg3shubtest_unknown_request_g_nl, request));
					// self = oldself; other = oldother; activator = oldact;
					break;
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
void MG3_ST_Total ()
{
	float* const qg = qcvm->globals;
	qc::MG3_ST_Total ();
	QCPP_DONEG ();
}
void MG3_ST_TargetUse ()
{
	float* const qg = qcvm->globals;
	qc::MG3_ST_TargetUse ();
	QCPP_DONEG ();
}
void MG3_ST_Count ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::MG3_ST_Count (Str (I (OFS_PARM0)));
}
void MG3_ST_Report ()
{
	float* const qg = qcvm->globals;
	qc::MG3_ST_Report ();
	QCPP_DONEG ();
}
void MG3_ST_Shub ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::MG3_ST_Shub (Ent (I (OFS_PARM0))).ofs ();
}
void MG3_ST_Wake ()
{
	float* const qg = qcvm->globals;
	qc::MG3_ST_Wake (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)));
	QCPP_DONEG ();
}
void MG3_ST_KillChildren ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::MG3_ST_KillChildren (Ent (I (OFS_PARM0)), F (OFS_PARM1));
}
void MG3_ST_Attacks ()
{
	float* const qg = qcvm->globals;
	qc::MG3_ST_Attacks (game::self (), F (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void MG3_ST_Mark ()
{
	float* const qg = qcvm->globals;
	qc::MG3_ST_Mark ();
	QCPP_DONEG ();
}
void MG3_ST_Made ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::MG3_ST_Made (F (OFS_PARM0), F (OFS_PARM1), F (OFS_PARM2), F (OFS_PARM3), F (OFS_PARM4));
}
void MG3_ST_MadeStr ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::MG3_ST_MadeStr ().id ();
}
void MG3_ST_PhaseStep ()
{
	float* const qg = qcvm->globals;
	qc::MG3_ST_PhaseStep ();
	QCPP_DONEG ();
}
void MG3_ST_EndStep ()
{
	float* const qg = qcvm->globals;
	qc::MG3_ST_EndStep ();
	QCPP_DONEG ();
}
void MG3_ST_SZombies ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::MG3_ST_SZombies (F (OFS_PARM0));
}
void MG3_ST_ZombieStep ()
{
	float* const qg = qcvm->globals;
	qc::MG3_ST_ZombieStep ();
	QCPP_DONEG ();
}
void MG3_ST_DummyStep ()
{
	float* const qg = qcvm->globals;
	qc::MG3_ST_DummyStep ();
	QCPP_DONEG ();
}
void MG3_ShubTestFrame ()
{
	float* const qg = qcvm->globals;
	qc::MG3_ShubTestFrame ();
	QCPP_DONEG ();
}
} // namespace qct

#endif // QVR_TESTS
