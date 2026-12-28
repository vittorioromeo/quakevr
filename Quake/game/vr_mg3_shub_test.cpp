// vr_mg3_shub_test.cpp -- the game code of QuakeC's vr_mg3_shub_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "game_consts.h"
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
constexpr int oldnew_idle1 = 9098;
constexpr int spammer_think = 9241;
constexpr int oldnew_swipe = 9243;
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
	bi::sprintf (qstr::mg3shubtest_total_g_g_nl, G->vr_test_pass, G->vr_test_fail);
	bi::dprint (Str (QI (F (OFS_RETURN))));
	G->mg3st_step = 0.0f;
}

// vr_mg3_shub_test.qc:30
void MG3_ST_TargetUse ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_ST_TargetUse);
	G->mg3st_used = G->mg3st_used + 1.0f;
}

// vr_mg3_shub_test.qc:34
float MG3_ST_Count (Str xClass)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_ST_Count);
	float n = 0.0f;
	G->mg3st_n2 = 0.0f;
	int e = bi::find (G->world, fld::classname, xClass).ofs ();
	while (frame.turn () && e)
	{
		n = n + 1.0f;
		if (E (e)->health > 0.0f)
		{
			G->mg3st_n2 = G->mg3st_n2 + 1.0f;
		}
		e = bi::find (Ent (e), fld::classname, xClass).ofs ();
	}
	return n;
}

// vr_mg3_shub_test.qc:48
void MG3_ST_Report ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_ST_Report);
	int m = bi::find (G->world, fld::classname, qstr::monster_oldone_new).ofs ();
	float t0 = qbi::cvar_hget (G->cvarh_vr_campaign);
	F (OFS_RETURN) = qc::MG3_Shub_Available ();
	bi::dprint (bi::sprintf (qstr::mg3shubtest_report_map_s_campaign_g, G->mapname, t0, G->skill, F (OFS_RETURN)));
	bi::dprint (bi::sprintf (qstr::mg3shubtest_shub_g_phase_g_health,
	                         float (m != G->world.ofs ()),
	                         E (m)->mg3_shub_phase,
	                         E (m)->health,
	                         E (m)->max_health,
	                         E (m)->mg3_shub_immune,
	                         E (m)->mg3_shub_free,
	                         E (m)->origin));
	float spawns = qc::MG3_ST_Count (qstr::info_szombie_spawn);
	float pillars = qc::MG3_ST_Count (qstr::func_breakable);
	float zombies = 0.0f;
	int e = bi::find (G->world, fld::classname, qstr::monster_zombie).ofs ();
	while (frame.turn () && e)
	{
		if (qc::MG3_SZombie_Is (Ent (e)) != 0.0f)
		{
			zombies = zombies + 1.0f;
		}
		e = bi::find (Ent (e), fld::classname, qstr::monster_zombie).ofs ();
	}
	float kids = qc::MG3_ST_Count (qstr::oldnew_child);
	float eyes = qc::MG3_ST_Count (qstr::oldnew_eye);
	bi::dprint (bi::sprintf (qstr::mg3shubtest_szombie_spawns_g_pillars_g,
	                         spawns,
	                         pillars,
	                         zombies,
	                         kids,
	                         eyes,
	                         G->killed_monsters,
	                         G->total_monsters));
	int sunk = qstr::empty.id ();
	e = bi::find (G->world, fld::classname, qstr::func_breakable).ofs ();
	while (frame.turn () && e)
	{
		bi::sprintf (qstr::g, 0.0f - E (e)->origin.z);
		sunk = bi::strcat (Str (sunk), Str (QI (F (OFS_RETURN)))).id ();
		e = bi::find (Ent (e), fld::classname, qstr::func_breakable).ofs ();
	}
	if (pillars != 0.0f)
	{
		bi::dprint (bi::sprintf (qstr::mg3shubtest_pillars_sunk_by_s_nl, sunk));
	}
}

// vr_mg3_shub_test.qc:70
Ent MG3_ST_Shub (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_ST_Shub);
	int m = bi::find (G->world, fld::classname, qstr::monster_oldone_new).ofs ();
	if (m)
	{
		int dest = bi::find (G->world, fld::targetname, qstr::tele1).ofs ();
		if (dest)
		{
			bi::setorigin (p, E (dest)->origin);
			p.set (&qfields::angles, E (dest)->angles);
			p.set (&qfields::fixangle, 1.0f);
		}
		return Ent (m);
	}
	bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (p)->v_angle.y);
	return qc::VR_Test_Spawn (p, 60.0f, E (p)->origin + (G->v_forward * 450.0f), -1.0f);
}

// vr_mg3_shub_test.qc:89
void MG3_ST_Wake (Ent e, Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_ST_Wake);
	const SelfScope selfScope (e);
	game::self ().set (&qfields::enemy, p);
	qc::FoundTarget (game::self ());
}

// vr_mg3_shub_test.qc:99
float MG3_ST_KillChildren (Ent p, float spend)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_ST_KillChildren);
	float n = 0.0f;
	int e = bi::find (G->world, fld::classname, qstr::oldnew_child).ofs ();
	while (frame.turn () && e)
	{
		int nx = bi::find (Ent (e), fld::classname, qstr::oldnew_child).ofs ();
		if (E (e)->takedamage && (E (e)->health > 0.0f))
		{
			if (spend != 0.0f)
			{
				Ent (e).set (&qfields::count, 72.0f);
				spend = 0.0f;
			}
			else
			{
				qc::T_Damage (Ent (e), p, p, 500.0f);
				n = n + 1.0f;
			}
		}
		e = nx;
	}
	e = bi::find (G->world, fld::classname, qstr::oldnew_eye).ofs ();
	while (frame.turn () && e)
	{
		int nx2 = bi::find (Ent (e), fld::classname, qstr::oldnew_eye).ofs ();
		qc::T_Damage (Ent (e), p, p, 500.0f);
		n = n + 1.0f;
		e = nx2;
	}
	return n;
}

// vr_mg3_shub_test.qc:125
void MG3_ST_Attacks (Ent self, float phase, float n)
{
	const FnFrame frame (fnum::MG3_ST_Attacks);
	self.set (&qfields::mg3_shub_phase, phase);
	self.set (&qfields::count, 0.0f);
	while (frame.turn () && (n > 0.0f))
	{
		self.set (&qfields::cnt, 0.0f);
		qc::oldnew_attack (self);
		n = n + -1.0f;
	}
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
	return ((G->mg3_shub_spammers - G->mg3st_c1) == a) && ((G->mg3_shub_swipers - G->mg3st_c2) == b) &&
	       ((G->mg3_shub_vortices - G->mg3st_c3) == c) && ((G->mg3_shub_blasters - G->mg3st_c4) == d) &&
	       ((G->mg3_shub_eyes - G->mg3st_c5) == e);
}

// vr_mg3_shub_test.qc:144
Str MG3_ST_MadeStr ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_ST_MadeStr);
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
	float t0;
	int p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	int m = G->mg3st_m.ofs ();
	int oldself = G->self.ofs ();
	if (G->mg3st_step == 1.0f)
	{
		qc::VR_Test_Begin (qstr::mg3shubtest);
		QSETF (p, fld::flags, 412034, (float)((int)E (p)->flags | (int)qk::FL_GODMODE));
		G->mg3st_t = G->total_monsters;
		I (OFS_RETURN) = qc::MG3_ST_Shub (Ent (p)).ofs ();
		G->mg3st_m = Ent (I (OFS_RETURN));
		m = I (OFS_RETURN);
		t0 = QCPP_SEQ (E (m)->classname, qstr::monster_oldone_new) && QCPP_SEQ (E (m)->model, qstr::progs_oldone_mdl) &&
		     (E (m)->health == 12000.0f) && (E (m)->max_health == 12000.0f) && (E (m)->mg3_shub_phase == 0.0f) &&
		     (float)((int)E (m)->flags & (int)qk::FL_MONSTER);
		bi::sprintf (qstr::shub_her_model_12000_health_the,
		             E (m)->classname.bits (),
		             E (m)->model.bits (),
		             E (m)->health,
		             E (m)->mg3_shub_free);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		t0 = qc::VR_Grapple_MonsterMass (Ent (m)) == 10000.0f;
		F (OFS_RETURN) = qc::VR_Grapple_MonsterMass (Ent (m));
		bi::sprintf (qstr::n10000_kg_to_the_grapple_g, F (OFS_RETURN));
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		int t = bi::find (G->world, fld::targetname, qstr::mg3st_target).ofs ();
		if (!t)
		{
			t = bi::spawn ().ofs ();
			Ent (t).set (&qfields::targetname, qstr::mg3st_target);
			Ent (t).set (&qfields::use, game::Fn (fnum::MG3_ST_TargetUse));
		}
		Ent (m).set (&qfields::wave1, qstr::mg3st_target);
		Ent (m).set (&qfields::wave2, qstr::mg3st_target);
		G->mg3st_used = 0.0f;
		qc::MG3_ST_Wake (Ent (m), Ent (p));
		G->mg3st_step = 2.0f;
		G->mg3st_next = G->time + 0.300000012f;
		return;
	}
	if (G->mg3st_step == 2.0f)
	{
		qc::VR_Test_Check (float ((E (m)->enemy.ofs () == p) && (E (m)->think != game::Fn (fnum::oldnew_idle1))),
		                   qstr::awake_facing_you);
		glm::vec3 o = E (m)->origin;
		qc::VR_Push (Ent (m), glm::vec3 (1.0f, 0.0f, 0.0f), 700.0f, 200.0f);
		qc::VR_Test_Check (float (qveq (E (m)->velocity, glm::vec3 (0.0f, 0.0f, 0.0f)) && qveq (E (m)->origin, o)),
		                   qstr::no_shove_moves_her);
		G->mg3st_n = G->mg3_shub_eyes;
		qc::T_Damage (Ent (m), Ent (p), Ent (p), 10.0f);
		t0 = (E (m)->mg3_shub_phase == 1.0f) && E (m)->mg3_shub_immune && (E (m)->health == 11990.0f);
		bi::sprintf (qstr::her_first_wound_phase_1_thrashing, E (m)->mg3_shub_phase, E (m)->health);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		qc::T_Damage (Ent (m), Ent (p), Ent (p), 100.0f);
		t0 = E (m)->health == 11990.0f;
		bi::sprintf (qstr::immune_no_damage_while_she_thrashes, E (m)->health);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		G->mg3st_step = 3.0f;
		G->mg3st_next = G->time + 1.70000005f;
		return;
	}
	if ((G->mg3st_step >= 3.0f) && (G->mg3st_step <= 5.0f))
	{
		float want = G->mg3st_step - 1.0f;
		float hp = E (m)->health;
		qc::VR_Test_Check (float (!E (m)->mg3_shub_immune), qstr::the_thrash_over_not_immune);
		qc::T_Damage (Ent (m), Ent (p), Ent (p), 3000.0f);
		t0 = (E (m)->mg3_shub_phase == want) && E (m)->mg3_shub_immune && (E (m)->health == (hp - 3000.0f));
		bi::sprintf (qstr::under_g_4_of_her_health, QI (5.0f - want), want, E (m)->mg3_shub_phase, E (m)->health);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		if (want == 2.0f)
		{
			qc::VR_Test_Check (float ((G->mg3_shub_eyes == (G->mg3st_n + 1.0f)) &&
			                          (bi::find (G->world, fld::classname, qstr::oldnew_eye).ofs () != G->world.ofs ())),
			                   qstr::phase_2_a_seeker_eye);
		}
		t0 = G->mg3st_used == (want - 1.0f);
		bi::sprintf (qstr::her_waves_fired_g_wave1_at, G->mg3st_used);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		G->mg3st_step = G->mg3st_step + 1.0f;
		G->mg3st_next = G->time + 1.70000005f;
		return;
	}
	if (G->mg3st_step == 6.0f)
	{
		G->mg3st_t = G->total_monsters;
		G->self = Ent (m);
		game::self ().set (&qfields::mg3_shub_immune, 0.0f);
		qc::MG3_ST_Mark ();
		qc::MG3_ST_Attacks (game::self (), 1.0f, 2.0f);
		t0 = qc::MG3_ST_Made (1.0f, 1.0f, 0.0f, 0.0f, 0.0f);
		I (OFS_RETURN) = qc::MG3_ST_MadeStr ().id ();
		bi::sprintf (qstr::phase_1_a_spammer_a_swiper, F (OFS_RETURN));
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		qc::MG3_ST_Mark ();
		qc::MG3_ST_Attacks (game::self (), 2.0f, 3.0f);
		t0 = qc::MG3_ST_Made (1.0f, 1.0f, 1.0f, 0.0f, 0.0f);
		I (OFS_RETURN) = qc::MG3_ST_MadeStr ().id ();
		bi::sprintf (qstr::phase_2_a_vortex_a_swiper, F (OFS_RETURN));
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		qc::MG3_ST_Mark ();
		qc::MG3_ST_Attacks (game::self (), 3.0f, 4.0f);
		t0 = qc::MG3_ST_Made (0.0f, 3.0f, 0.0f, 1.0f, 0.0f);
		I (OFS_RETURN) = qc::MG3_ST_MadeStr ().id ();
		bi::sprintf (qstr::phase_3_blasters_three_swipers_s, F (OFS_RETURN));
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		qc::MG3_ST_Mark ();
		qc::MG3_ST_Attacks (game::self (), 4.0f, 4.0f);
		t0 = qc::MG3_ST_Made (1.0f, 1.0f, 0.0f, 1.0f, 1.0f);
		I (OFS_RETURN) = qc::MG3_ST_MadeStr ().id ();
		bi::sprintf (qstr::phase_4_a_spammer_a_seeker, F (OFS_RETURN));
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		G->mg3st_n = qc::MG3_ST_Count (qstr::oldnew_chunks);
		game::self ().set (&qfields::cnt, 1.0f);
		qc::oldnew_attack (game::self ());
		F (OFS_RETURN) = qc::MG3_ST_Count (qstr::oldnew_chunks);
		qc::VR_Test_Check (float ((F (OFS_RETURN) == (G->mg3st_n + 1.0f)) && (E (G->self)->cnt == 2.0f)),
		                   qstr::a_volley_of_diamonds_between);
		qc::MG3_ST_Mark ();
		game::self ().set (&qfields::mg3_shub_immune, 1.0f);
		game::self ().set (&qfields::cnt, 0.0f);
		qc::oldnew_attack (game::self ());
		t0 = qc::MG3_ST_Made (0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
		int t1 = QI ((t0 != 0.0f) && (E (G->self)->cnt == 0.0f));
		qc::VR_Test_Check (float (t0 && QF (t1)), qstr::none_while_immune);
		game::self ().set (&qfields::mg3_shub_immune, 0.0f);
		G->mg3st_n = G->mg3_shub_autogun;
		float c = 1.0f;
		float expect = 0.0f;
		while (frame.turn () && (c <= 5.0f))
		{
			qc::oldnew_autogun_check (1.0f, 0.0500000007f * c, c);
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
			c = c + 1.0f;
		}
		t0 = (G->mg3_shub_autogun - G->mg3st_n) == expect;
		bi::sprintf (qstr::her_autoguns_at_skill_g_g, G->skill, expect, G->mg3_shub_autogun - G->mg3st_n);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		t0 = G->total_monsters == (G->mg3st_t + 5.0f);
		bi::sprintf (qstr::her_eyes_counted_as_they_appear, QI (G->total_monsters - G->mg3st_t));
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		G->mg3st_k = G->killed_monsters;
		G->mg3st_n = qc::MG3_ST_KillChildren (Ent (p), 0.0f);
		t0 = (G->mg3st_n == 7.0f) && ((G->killed_monsters - G->mg3st_k) == 5.0f);
		bi::sprintf (qstr::killed_5_eyes_and_2_seekers, G->mg3st_n, G->killed_monsters - G->mg3st_k);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		G->self = Ent (oldself);
		// (once their telefrag triggers are gone: 0.2 s)
		G->mg3st_step = 9.0f;
		G->mg3st_next = G->time + 0.5f;
		return;
	}
	if (G->mg3st_step == 9.0f)
	{
		G->self = Ent (m);
		qc::spawn_blaster (game::self ());
		G->self = Ent (oldself);
		G->mg3st_n2 = G->mg3_shub_blasts;
		G->mg3st_step = 7.0f;
		G->mg3st_next = G->time + 3.0f;
		return;
	}
	if (G->mg3st_step == 7.0f)
	{
		float spammers = 0.0f;
		float swipers = 0.0f;
		int e = bi::find (G->world, fld::classname, qstr::oldnew_child).ofs ();
		while (frame.turn () && e)
		{
			if (E (e)->think == game::Fn (fnum::spammer_think))
			{
				spammers = spammers + 1.0f;
			}
			if (E (e)->think == game::Fn (fnum::oldnew_swipe))
			{
				swipers = swipers + 1.0f;
			}
			e = bi::find (Ent (e), fld::classname, qstr::oldnew_child).ofs ();
		}
		t0 = (spammers == 0.0f) && (swipers == 0.0f);
		bi::sprintf (qstr::spammers_and_swipers_done_and_gone, spammers, swipers);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		t0 = G->mg3_shub_spam >= 39.0f;
		bi::sprintf (qstr::the_spammers_plasma_13_each_g, G->mg3_shub_spam);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		t0 = G->mg3_shub_blasts > G->mg3st_n2;
		bi::sprintf (qstr::the_eyes_spiral_spheres_at_you, G->mg3_shub_blasts - G->mg3st_n2);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		G->mg3st_k = G->killed_monsters;
		G->mg3st_n = qc::MG3_ST_KillChildren (Ent (p), 1.0f);
		G->mg3st_step = 8.0f;
		G->mg3st_next = G->time + 1.5f;
		return;
	}
	if (G->mg3st_step == 8.0f)
	{
		F (OFS_RETURN) = qc::MG3_ST_Count (qstr::oldnew_child);
		t0 = F (OFS_RETURN);
		float left = t0 + qc::MG3_ST_Count (qstr::oldnew_eye);
		t0 = left == 0.0f;
		bi::sprintf (qstr::every_child_dead_g_killed_the, G->mg3st_n, left);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		t0 = (G->killed_monsters - G->mg3st_k) == 2.0f;
		bi::sprintf (qstr::the_blasters_counted_dead_g_2, G->killed_monsters - G->mg3st_k);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		float inflight = qc::MG3_ST_Count (qstr::spam);
		t0 = (((G->mg3_shub_spamblasts + G->mg3_shub_spamhits) + inflight) == G->mg3_shub_spam) &&
		     (G->mg3_shub_spamblasts > 0.0f);
		bi::sprintf (qstr::the_plasma_g_fired_g_blown, G->mg3_shub_spam, G->mg3_shub_spamblasts, G->mg3_shub_spamhits, inflight);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		Ent (m).set (&qfields::mg3_shub_immune, 0.0f);
		Ent (p).set (&qfields::flags, E (p)->flags - (float)((int)E (p)->flags & (int)qk::FL_GODMODE));
		qc::MG3_ST_Total ();
		return;
	}
}

// vr_mg3_shub_test.qc:288
void MG3_ST_EndStep ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_ST_EndStep);
	float t0;
	int p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	int m = G->mg3st_m.ofs ();
	if (G->mg3st_step == 20.0f)
	{
		qc::VR_Test_Begin (qstr::mg3shubtest);
		Ent (p).set (&qfields::flags, (float)((int)E (p)->flags | (int)qk::FL_GODMODE));
		I (OFS_RETURN) = qc::MG3_ST_Shub (Ent (p)).ofs ();
		G->mg3st_m = Ent (I (OFS_RETURN));
		m = I (OFS_RETURN);
		qc::MG3_ST_Wake (Ent (m), Ent (p));
		{
			const SelfScope selfScope {Ent (m)};
			qc::spawn_blaster (game::self ());
			qc::spawn_eye (game::self ());
			qc::MG3_SZombie_Raise ();
			qc::MG3_SZombie_Raise ();
		}
		Ent (m).set (&qfields::mg3_shub_phase, 4.0f);
		Ent (m).set (&qfields::mg3_shub_immune, 0.0f);
		Ent (m).set (&qfields::health, 100.0f);
		G->mg3st_k = G->killed_monsters;
		G->mg3st_n = G->mg3_shub_gibs;
		qc::T_Damage (Ent (m), Ent (p), Ent (p), 200.0f);
		t0 = (E (m)->takedamage == qk::DAMAGE_NO) && E (m)->mg3_shub_immune && (G->killed_monsters == (G->mg3st_k + 1.0f));
		bi::sprintf (qstr::killed_counted_immune_dying_g, G->killed_monsters - G->mg3st_k);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		qc::VR_Test_Check (float (bi::find (G->world, fld::classname, qstr::oldnew_zombie_cleaner).ofs () != G->world.ofs ()),
		                   qstr::her_zombies_cleaner_set);
		G->mg3st_step = 21.0f;
		G->mg3st_next = G->time + 1.0f;
		return;
	}
	if (G->mg3st_step == 21.0f)
	{
		qc::VR_Test_Check (float ((qc::MG3_ST_Count (qstr::oldnew_child) == 0.0f) &&
		                          (qc::MG3_ST_Count (qstr::oldnew_eye) == 0.0f)),
		                   qstr::her_children_gone);
		qc::VR_Test_Check (float (QCPP_SEQ (E (m)->classname, qstr::monster_oldone_new) && (G->intermission_running == 0.0f)),
		                   qstr::still_thrashing);
		G->mg3st_step = 22.0f;
		G->mg3st_next = G->time + 5.0f;
		return;
	}
	if (G->mg3st_step == 22.0f)
	{
		float up = 0.0f;
		float i = 0.0f;
		while (frame.turn () && (i < 100.0f))
		{
			glm::vec3 v = qc::MG3_Shub_SphereDir (i);
			if (v.z > 0.0f)
			{
				up = up + 1.0f;
			}
			i = i + 1.0f;
		}
		qc::VR_Test_Check (float ((E (m)->modelindex == 0.0f) && !E (m)->takedamage), qstr::burst_gone);
		t0 = (G->mg3_shub_gibs - G->mg3st_n) == up;
		bi::sprintf (qstr::her_gibs_g_g, G->mg3_shub_gibs - G->mg3st_n, up);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		float zs = 0.0f;
		int z = bi::find (G->world, fld::classname, qstr::monster_zombie).ofs ();
		while (frame.turn () && z)
		{
			if (qc::MG3_SZombie_Is (Ent (z)) != 0.0f)
			{
				zs = zs + 1.0f;
			}
			z = bi::find (Ent (z), fld::classname, qstr::monster_zombie).ofs ();
		}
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
		if (E (m)->mg3_shub_free != 0.0f)
		{
			qc::VR_Test_Check (float (G->intermission_running == 0.0f), qstr::a_free_shub_ends_nothing);
			Ent (p).set (&qfields::flags, E (p)->flags - (float)((int)E (p)->flags & (int)qk::FL_GODMODE));
			qc::MG3_ST_Total ();
			return;
		}
		t0 = (G->intermission_running == 1.0f) && QCPP_SEQ (G->nextmap, qstr::start) &&
		     QCPP_SEQ (G->MG_intermissiontext, qstr::map_dopa_endtext_final);
		bi::sprintf (qstr::the_ending_intermission_g_next_map, G->intermission_running, G->nextmap, G->MG_intermissiontext);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		G->mg3st_step = 23.0f;
		G->mg3st_next = G->time + 2.5f;
		return;
	}
	if ((G->mg3st_step == 23.0f) || (G->mg3st_step == 24.0f))
	{
		{
			const SelfScope selfScope2 {Ent (p)};
			qc::ExitIntermission ();
		}
		if (G->mg3st_step == 23.0f)
		{
			t0 = (G->intermission_running == 2.0f) && QCPP_SEQ (G->MG_intermissiontext, qstr::empty);
			bi::sprintf (qstr::a_press_the_final_text_stage, G->intermission_running);
			qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
			G->mg3st_step = 24.0f;
			G->mg3st_next = G->time + 1.5f;
			return;
		}
		t0 = G->intermission_running == 3.0f;
		bi::sprintf (qstr::another_the_credits_stage_g_disconnect, G->intermission_running);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		qc::MG3_ST_Total ();
		return;
	}
}

// vr_mg3_shub_test.qc:365
float MG3_ST_SZombies (float alive)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_ST_SZombies);
	float n = 0.0f;
	int e = bi::find (G->world, fld::classname, qstr::monster_zombie).ofs ();
	while (frame.turn () && e)
	{
		if (E (e)->mg3_szombie && (!alive || E (e)->health > 0.0f))
		{
			n = n + 1.0f;
		}
		e = bi::find (Ent (e), fld::classname, qstr::monster_zombie).ofs ();
	}
	return n;
}

// vr_mg3_shub_test.qc:374
void MG3_ST_ZombieStep ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_ST_ZombieStep);
	float t0;
	int t1;
	int p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	int m = G->mg3st_m.ofs ();
	int oldself = G->self.ofs ();
	if (G->mg3st_step == 50.0f)
	{
		qc::VR_Test_Begin (qstr::mg3shubtest);
		Ent (p).set (&qfields::flags, (float)((int)E (p)->flags | (int)qk::FL_GODMODE));
		I (OFS_RETURN) = qc::MG3_ST_Shub (Ent (p)).ofs ();
		G->mg3st_m = Ent (I (OFS_RETURN));
		m = I (OFS_RETURN);
		float spawns = 0.0f;
		float rested = 0.0f;
		int e = bi::find (G->world, fld::classname, qstr::info_szombie_spawn).ofs ();
		while (frame.turn () && e)
		{
			spawns = spawns + 1.0f;
			if (E (e)->wait == -1.0f)
			{
				rested = rested + 1.0f;
			}
			e = bi::find (Ent (e), fld::classname, qstr::info_szombie_spawn).ofs ();
		}
		t0 = (spawns == 36.0f) && float (rested == 36.0f);
		bi::sprintf (qstr::boss2_s_36_shub_zombie_spawns, spawns, rested);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		float pillars = 0.0f;
		float good = 0.0f;
		e = bi::find (G->world, fld::classname, qstr::func_breakable).ofs ();
		while (frame.turn () && e)
		{
			pillars = pillars + 1.0f;
			if ((E (e)->solid == qk::SOLID_BSP) && (E (e)->movetype == qk::MOVETYPE_PUSH) &&
			    (E (e)->health == 10000.0f) && E (e)->takedamage)
			{
				good = good + 1.0f;
			}
			e = bi::find (Ent (e), fld::classname, qstr::func_breakable).ofs ();
		}
		t1 = QI (good == 8.0f);
		t0 = (pillars == 8.0f) && QF (t1);
		bi::sprintf (qstr::its_8_pillars_solid_pushers_of, pillars, good);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		G->mg3st_t = G->total_monsters;
		G->self = Ent (m);
		qc::MG3_SZombie_Raise ();
		G->self = Ent (oldself);
		int z = bi::find (G->world, fld::classname, qstr::monster_zombie).ofs ();
		while (frame.turn ())
		{
			if (z)
			{
				t0 = !E (z)->mg3_szombie;
			}
			t0 = QF (z) && t0;
			if (!QI (t0))
				break;
			z = bi::find (Ent (z), fld::classname, qstr::monster_zombie).ofs ();
		}
		G->mg3st_z = Ent (z);
		e = bi::find (G->world, fld::classname, qstr::info_szombie_spawn).ofs ();
		float at = 0.0f;
		while (frame.turn () && e)
		{
			t0 = qveq (E (e)->origin, E (z)->origin);
			if (QI (t0))
			{
				t1 = QI (E (e)->wait > G->time);
			}
			if (t0 && QF (t1))
			{
				at = 1.0f;
			}
			e = bi::find (Ent (e), fld::classname, qstr::info_szombie_spawn).ofs ();
		}
		// VR_Test_Check(z && at && z.solid == SOLID_NOT && z.frame == MG3_ZOMBIE_PAINE12 + 1 && z.inpain == 2 && z.health == 60 &&
		t0 = QF (z) && at && (E (z)->solid == qk::SOLID_NOT) && (E (z)->frame == 174.0f) && (E (z)->inpain == 2.0f) &&
		     (E (z)->health == 60.0f) && (E (z)->enemy.ofs () == p) && (G->total_monsters == (G->mg3st_t + 1.0f)) &&
		     QCPP_SEQ (E (z)->model, qstr::progs_zombie_mdl);
		bi::sprintf (qstr::a_shub_zombie_raised_lying_at, E (z)->origin);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		qc::VR_Test_Check (float (QCPP_SEQ (qc::VR_Decap_HeadModel (Ent (z)), qstr::progs_h_zombie_mdl)),
		                   qstr::a_zombie_s_head_to_lose);
		float i = 0.0f;
		G->self = Ent (m);
		while (frame.turn () && (i < 40.0f))
		{
			qc::MG3_SZombie_Raise ();
			i = i + 1.0f;
		}
		G->self = Ent (oldself);
		G->mg3st_n = qc::MG3_ST_SZombies (1.0f);
		t0 = (G->mg3st_n == 33.0f) && (G->total_monsters == (G->mg3st_t + 33.0f));
		bi::sprintf (qstr::at_most_33_alive_g_counted, G->mg3st_n, G->total_monsters - G->mg3st_t);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		int s1 = bi::spawn ().ofs ();
		Ent (s1).set (&qfields::owner, Ent (m));
		Ent (s1).set (&qfields::classname, qstr::spike);
		QSETF (s1, fld::nextthink, 412958, G->time + 5.0f);
		G->self = Ent (s1);
		G->other = Ent (z);
		qc::sphere_mis_touch ();
		G->self = Ent (oldself);
		// (freed: nextthink -1)
		qc::VR_Test_Check (float ((E (z)->health == 60.0f) && (E (s1)->nextthink == -1.0f)),
		                   qstr::her_sphere_passes_it_gone_no);
		G->self = Ent (z);
		t0 = QF (QCPP_ADDRESS (z, fld::enemy, 412973));
		QCPP_STOREP (QI (t0), p);
		bi::makevectors (E (z)->angles);
		qc::ZombieFireGrenade (game::self (), glm::vec3 (-10.0f, -22.0f, 30.0f));
		G->self = Ent (oldself);
		int g_ = bi::find (G->world, fld::classname, qstr::zgrenade).ofs ();
		while (frame.turn ())
		{
			if (g_)
			{
				t0 = E (g_)->owner.ofs () != z;
			}
			t0 = QF (g_) && t0;
			if (!QI (t0))
				break;
			g_ = bi::find (Ent (g_), fld::classname, qstr::zgrenade).ofs ();
		}
		float hp = E (m)->health;
		G->self = Ent (g_);
		G->other = Ent (m);
		t0 = E (g_)->touch.bits ();
		QCALLD (QI (t0));
		G->self = Ent (oldself);
		if (g_)
		{
			t0 = E (m)->health == hp;
		}
		t0 = QF (g_) && t0 && (E (g_)->nextthink == -1.0f);
		bi::sprintf (qstr::its_flesh_passes_her_g, E (m)->health);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		G->mg3st_step = 51.0f;
		G->mg3st_next = G->time + 8.0f;
		return;
	}
	if (G->mg3st_step == 51.0f)
	{
		float up = 0.0f;
		int e2 = bi::find (G->world, fld::classname, qstr::monster_zombie).ofs ();
		while (frame.turn () && e2)
		{
			if (E (e2)->mg3_szombie && (E (e2)->health > 0.0f) && (E (e2)->solid == qk::SOLID_SLIDEBOX))
			{
				up = up + 1.0f;
			}
			e2 = bi::find (Ent (e2), fld::classname, qstr::monster_zombie).ofs ();
		}
		t0 = (up >= 1.0f) && (E (G->mg3st_z)->solid == qk::SOLID_SLIDEBOX);
		F (OFS_RETURN) = qc::MG3_ST_SZombies (1.0f);
		bi::sprintf (qstr::up_7_s_later_g_of, up, F (OFS_RETURN));
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		G->mg3st_k = G->killed_monsters;
		qc::T_Damage (G->mg3st_z, Ent (m), Ent (m), 100.0f);
		qc::VR_Test_Check (float ((E (G->mg3st_z)->health <= 0.0f) && (G->killed_monsters == (G->mg3st_k + 1.0f))),
		                   qstr::a_100_kills_one_counted);
		float n = 0.0f;
		e2 = bi::find (G->world, fld::classname, qstr::monster_zombie).ofs ();
		while (frame.turn () && e2)
		{
			int nx = bi::find (Ent (e2), fld::classname, qstr::monster_zombie).ofs ();
			if (qc::MG3_SZombie_Is (Ent (e2)) != 0.0f)
			{
				qc::T_Damage (Ent (e2), Ent (p), Ent (p), 200.0f);
				n = n + 1.0f;
			}
			e2 = nx;
		}
		t0 = (qc::MG3_ST_SZombies (1.0f) == 0.0f) && (G->killed_monsters == ((G->mg3st_k + 1.0f) + n));
		bi::sprintf (qstr::all_g_more_killed_counted, n);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		G->mg3st_b = Ent (bi::find (G->world, fld::classname, qstr::func_breakable).ofs ());
		while (frame.turn ())
		{
			if (G->mg3st_b)
			{
				t0 = QCPP_SNE (E (G->mg3st_b)->model, qstr::n52);
			}
			t0 = G->mg3st_b.bits () && t0;
			if (!QI (t0))
				break;
			G->mg3st_b = Ent (bi::find (G->mg3st_b, fld::classname, qstr::func_breakable).ofs ());
		}
		G->mg3st_z0 = E (G->mg3st_b)->origin.z;
		qc::T_Damage (G->mg3st_b, Ent (p), Ent (p), 10.0f);
		qc::VR_Test_Check (float ((E (G->mg3st_b)->health == 10000.0f) && (E (G->mg3st_b)->velocity.z == -20.0f)),
		                   qstr::a_pillar_hit_sinking_its_health);
		G->mg3st_step = 52.0f;
		G->mg3st_next = G->time + 1.5f;
		return;
	}
	if (G->mg3st_step == 52.0f)
	{
		float d = G->mg3st_z0 - E (G->mg3st_b)->origin.z;
		t0 = (qbi::fabs (d - 20.0f) < 1.0f) && qveq (E (G->mg3st_b)->velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
		bi::sprintf (qstr::n20_down_stopped_g, d);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		int bl = bi::spawn ().ofs ();
		bi::setorigin (Ent (bl),
		               ((E (G->mg3st_b)->absmin + E (G->mg3st_b)->absmax) * 0.5f) + glm::vec3 (0.0f, -100.0f, 0.0f));
		QSETF (bl, fld::origin_z, 413172, 32.0f);
		qc::T_RadiusDamage (Ent (bl), Ent (bl), 100.0f, G->world);
		bi::remove (Ent (bl));
		qc::VR_Test_Check (float (E (G->mg3st_b)->velocity.z == -20.0f), qstr::a_blast_beside_it_sinks_it);
		bi::setorigin (Ent (p),
		               glm::vec3 (2840.0f, -496.0f, 0.0f) +
		                   (glm::vec3 (0.0f, 0.0f, 1.0f) * (E (G->mg3st_b)->absmax.z + 26.0f)));
		Ent (p).set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
		// (the floor beside it)
		bi::traceline (glm::vec3 (2700.0f, -496.0f, 64.0f), glm::vec3 (2700.0f, -496.0f, -64.0f), 1.0f, Ent (p));
		G->mg3st_floor = G->trace_endpos.z;
		G->mg3st_n = 0.0f;
		G->mg3st_step = 53.0f;
		G->mg3st_next = G->time + 0.5f;
		return;
	}
	if (G->mg3st_step == 53.0f)
	{
		qc::T_Damage (G->mg3st_b, Ent (p), Ent (p), 1.0f);
		G->mg3st_n = G->mg3st_n + 1.0f;
		if ((E (G->mg3st_b)->absmax.z > (G->mg3st_floor + 2.0f)) && (G->mg3st_n < 40.0f))
		{
			G->mg3st_next = G->time + 0.899999976f;
			return;
		}
		G->mg3st_step = 54.0f;
		G->mg3st_next = G->time + 3.0f;
		return;
	}
	if (G->mg3st_step == 54.0f)
	{
		float feet = E (p)->origin.z + E (p)->mins.z;
		float onground = (float)((int)E (p)->flags & (int)qk::FL_ONGROUND) != 0.0f;
		// VR_Test_Check(mg3st_b.absmax_z < mg3st_floor + 2 && feet >= mg3st_floor - 1 && pointcontents(p.origin) != CONTENT_SOLID &&
		t1 = QI (G->mg3st_floor + 2.0f);
		t0 = ((E (G->mg3st_b)->absmax.z < QF (t1)) && (feet >= (G->mg3st_floor - 1.0f)) &&
		      (bi::pointcontents (E (p)->origin) != qk::CONTENT_SOLID)) &&
		     onground;
		bi::sprintf (qstr::you_rode_it_down_g_hits, G->mg3st_n, E (G->mg3st_b)->absmax.z, G->mg3st_floor, feet, onground);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		Ent (p).set (&qfields::flags, E (p)->flags - (float)((int)E (p)->flags & (int)qk::FL_GODMODE));
		qc::MG3_ST_Total ();
		return;
	}
}

// vr_mg3_shub_test.qc:512
void MG3_ST_DummyStep ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_ST_DummyStep);
	float t0;
	int p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	if ((G->mg3st_step == 30.0f) || (G->mg3st_step == 33.0f))
	{
		if (G->mg3st_step == 30.0f)
		{
			qc::VR_Test_Begin (qstr::mg3shubtest);
		}
		bi::cvar_set (qstr::vr_dummy_type, Str (G->mg3st_step == 30.0f ? qstr::n50.id () : qstr::n51.id ()));
		bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (p)->v_angle.y);
		int oldself = G->self.ofs ();
		G->self = Ent (bi::spawn ().ofs ());
		game::self ().set (&qfields::classname, qstr::vr_dummy);
		bi::setorigin (G->self, (E (p)->origin + (G->v_forward * 300.0f)) + glm::vec3 (0.0f, 0.0f, 16.0f));
		QSETF (G->self, fld::angles_y, 413301, E (p)->v_angle.y + 180.0f);
		qc::vr_dummy ();
		G->mg3st_d = G->self;
		G->self = Ent (oldself);
		G->mg3st_step = G->mg3st_step + 1.0f;
		G->mg3st_next = G->time + 1.0f;
		return;
	}
	if ((G->mg3st_step == 31.0f) || (G->mg3st_step == 34.0f))
	{
		int want = G->mg3st_step == 31.0f ? qstr::progs_oldone_mdl.id () : qstr::owned_mg3_progs_teleporter_eye_mdl.id ();
		t0 = QCPP_SEQ (E (G->mg3st_d)->model, want) && ((G->mg3st_step != 31.0f) || E (G->mg3st_d)->mg3_shub_free);
		I (OFS_RETURN) = qc::VR_Dummy_Name (G->mg3st_d).id ();
		bi::sprintf (qstr::the_dummy_as_s_s_free, F (OFS_RETURN), E (G->mg3st_d)->model.bits (), E (G->mg3st_d)->mg3_shub_free);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		bi::cvar_set (qstr::vr_dummy_test, qstr::n1);
		G->mg3st_step = G->mg3st_step + 1.0f;
		G->mg3st_next = G->time + 0.5f;
		if (G->mg3st_step == 32.0f)
		{
			bi::cvar_set (qstr::vr_dummy_test, qstr::n1);
		}
		return;
	}
	if ((G->mg3st_step == 32.0f) || (G->mg3st_step == 35.0f))
	{
		qc::T_Damage (G->mg3st_d, Ent (p), Ent (p), 100000.0f);
		G->mg3st_step = G->mg3st_step + 10.0f;
		G->mg3st_next = G->time + 7.0f;
		return;
	}
	if ((G->mg3st_step == 42.0f) || (G->mg3st_step == 45.0f))
	{
		qc::VR_Test_Check (float (G->intermission_running == 0.0f), qstr::killed_as_its_enemy_it_ends);
		float stands = 0.0f;
		int e = bi::nextent (G->world).ofs ();
		while (frame.turn () && e)
		{
			if (qc::VR_IsDummy (Ent (e)) && !E (e)->vr_dummy_dead)
			{
				stands = stands + 1.0f;
			}
			e = bi::nextent (Ent (e)).ofs ();
		}
		t0 = stands == 1.0f;
		bi::sprintf (qstr::a_dummy_stands_again_g, stands);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		if (G->mg3st_step == 42.0f)
		{
			e = bi::nextent (G->world).ofs ();
			while (frame.turn () && e)
			{
				if (qc::VR_IsDummy (Ent (e)) != 0.0f)
				{
					bi::remove (Ent (e));
				}
				e = bi::nextent (Ent (e)).ofs ();
			}
			G->mg3st_step = 33.0f;
			G->mg3st_next = G->time + 0.5f;
			return;
		}
		bi::cvar_set (qstr::vr_dummy_type, qstr::n0);
		qc::MG3_ST_Total ();
		return;
	}
}

// vr_mg3_shub_test.qc:568
void MG3_ShubTestFrame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_ShubTestFrame);
	if (G->mg3st_step && (G->time >= G->mg3st_next))
	{
		int os = G->self.ofs ();
		int oo = G->other.ofs ();
		int oa = G->activator.ofs ();
		if (G->mg3st_step < 20.0f)
		{
			qc::MG3_ST_PhaseStep ();
		}
		else if (G->mg3st_step < 30.0f)
		{
			qc::MG3_ST_EndStep ();
		}
		else if (G->mg3st_step < 50.0f)
		{
			qc::MG3_ST_DummyStep ();
		}
		else if (G->mg3st_step < 60.0f)
		{
			qc::MG3_ST_ZombieStep ();
		}
		G->self = Ent (os);
		G->other = Ent (oo);
		G->activator = Ent (oa);
	}
	float request = qbi::cvar_hget (G->cvarh_vr_mg3_shubtest);
	if (!QI (request))
	{
		return;
	}
	bi::cvar_set (qstr::vr_mg3_shubtest, qstr::n0);
	if (!QI (bi::find (G->world, fld::classname, qstr::player).bits ()))
	{
		return;
	}
	int oldself = G->self.ofs ();
	int oldother = G->other.ofs ();
	int oldact = G->activator.ofs ();
	if (request == 1.0f)
	{
		qc::MG3_ST_Report ();
	}
	else
	{
		if (!QI (qc::MG3_Shub_Available ()))
		{
			bi::dprint (qstr::mg3shubtest_the_dawn_of_the_machine);
		}
		else
		{
			switch (qcpp_case (request))
			{
				case 2:
					G->mg3st_step = 1.0f;
					G->mg3st_next = G->time;
					break;
				case 4:
					G->mg3st_step = 20.0f;
					G->mg3st_next = G->time;
					break;
				case 3:
					if (QI (QCPP_SNE (G->mapname, qstr::boss2)))
					{
						bi::dprint (qstr::mg3shubtest_dawn_of_the_machine_s);
					}
					else
					{
						G->mg3st_step = 50.0f;
						G->mg3st_next = G->time;
					}
					break;
				case 5:
					G->mg3st_step = 30.0f;
					G->mg3st_next = G->time;
					break;
				default:
					bi::dprint (bi::sprintf (qstr::mg3shubtest_unknown_request_g_nl, request));
					break;
			}
		}
	}
	G->self = Ent (oldself);
	G->other = Ent (oldother);
	G->activator = Ent (oldact);
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).

#endif // QVR_TESTS
