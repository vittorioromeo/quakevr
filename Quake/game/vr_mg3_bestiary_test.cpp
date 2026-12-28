// vr_mg3_bestiary_test.cpp -- the game code of QuakeC's vr_mg3_bestiary_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "decls/vr_mg3.h"
#include "decls/base.h"
#include "decls/combat.h"
#include "decls/items.h"
#include "decls/orig_mon.h"
#include "decls/orig_mon_enforcer.h"
#include "decls/orig_mon_hknight.h"
#include "decls/orig_mon_ogre.h"
#include "decls/orig_mon_zombie.h"
#include "decls/rogue_lavaman.h"
#include "decls/vr.h"
#include "decls/vr_grapple.h"
#include "decls/vr_mg3_shub.h"
#include "decls/vr_mg3_supershambler.h"
#include "decls/weapons.h"
#include "gview/vr_mg3_bestiary_test.h"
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
constexpr int flags = 76;
constexpr int angles_y = 20;
constexpr int pain_finished = 476;
constexpr int weapon2 = 125;
constexpr int weapon = 50;
constexpr int model = 29;
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int MG3_BT_Total = 9294;
constexpr int MG3_BT_Spawn = 9295;
constexpr int MG3_BT_Count = 9296;
constexpr int MG3_BT_TargetUse = 9297;
constexpr int MG3_BT_Target = 9298;
constexpr int MG3_BT_KillSpawns = 9299;
constexpr int MG3_BT_Report = 9300;
constexpr int MG3_BT_Wake = 9301;
constexpr int MG3_BT_GhostSlimeStep = 9303;
constexpr int MG3_BT_MapSacrifices = 9304;
constexpr int MG3_BT_LavaBalls = 9305;
constexpr int MG3_BT_MapLavaStep = 9307;
constexpr int MG3_BT_SuperShamblerStep = 9308;
constexpr int MG3_BT_MapSuperShambler = 9309;
constexpr int MG3_BT_Backpacks = 9310;
constexpr int MG3_BT_Flinches = 9311;
constexpr int MG3_BT_StockStep = 9312;
constexpr int MG3_BestiaryTestFrame = 9313;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm a_blast_at_it_half_g {63621}; // "a blast at it: half (%g of 100 at most)"
constexpr game::StrImm a_blow_0_8_of_it {63603}; // "a blow: 0.8 of it (%g of 100)"
constexpr game::StrImm a_blow_it_dies {63576}; // "a blow: it dies"
constexpr game::StrImm a_claw_sprays_9_g {63623}; // "a claw sprays 9 (%g)"
constexpr game::StrImm a_counter_of_3_g_left {63581}; // "a counter of 3: %g left after two, fired on the third (%g)"
constexpr game::StrImm a_ghost_ahead_s_s_g {63571}; // "a ghost ahead (%s, %s, %g)"
constexpr game::StrImm a_grunt_s_backpack_g_campaign {63633}; // "a grunt's backpack: %g (campaign 5: none)"
constexpr game::StrImm a_hand_s_touch_lays_it {63573}; // "a hand's touch lays it to rest too"
constexpr game::StrImm a_hard_hit_its_pain_lightning {63564}; // "a hard hit: its pain (lightning about it)"
constexpr game::StrImm a_heavy_blow_200_no_gibs {63577}; // "a heavy blow (200): no gibs (%g), limbs (%g) or ragdoll; ..."
constexpr game::StrImm a_sacrifice_ahead_s_s {63579}; // "a sacrifice ahead (%s, %s)"
constexpr game::StrImm a_slime_ahead_a_plain_spawn {63583}; // "a slime ahead: a plain spawn, two generations to come, co..."
constexpr game::StrImm a_super_shambler_ahead_s_g {63617}; // "a super shambler ahead (%s, %g health), counted"
constexpr game::StrImm a_use_kills_it_its_head {63600}; // "a use kills it; its head zone"
constexpr game::StrImm a_zombie_with_spawnflag_8388608_hangs {63649}; // "a zombie with spawnflag 8388608 hangs (campaign 5)"
constexpr game::StrImm after_the_load_g_health_its {63631}; // "after the load: %g health, its model and death"
constexpr game::StrImm all_dead_g_killed_of_g {63591}; // "all dead: %g killed of %g counted"
constexpr game::StrImm an_mg3_lava_man_ahead_s {63598}; // "an MG3 lava man ahead (%s, %s)"
constexpr game::StrImm an_orb_ahead_s_s {63556}; // "an orb ahead (%s, %s)"
constexpr game::StrImm and_never_again {63582}; // "and never again"
constexpr game::StrImm awake_it_bursts_spheres_at_you {63563}; // "awake, it bursts spheres at you (%g in 6 s)"
constexpr game::StrImm awake_it_throws_lava_balls_g {63609}; // "awake, it throws lava balls (%g in flight at once)"
constexpr game::StrImm both_faded_away_after_their_deaths {63578}; // "both faded away after their deaths (%g)"
constexpr game::StrImm drawn_see_through_alpha_2f_vr {63575}; // "drawn see-through: alpha %.2f (vr_mg3_ghost_alpha)"
constexpr game::StrImm each_blob_a_child_or_a {63586}; // "each blob a child or a blast (%g children, %g blasts), ea..."
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm flung_v_falling {63566}; // "flung (%v), falling"
constexpr game::StrImm g_lava_men_of_mg3_s {63613}; // "%g lava men of MG3's, %g waiting for their trigger"
constexpr game::StrImm he_lies_as_a_ragdoll_vr {63626}; // "he lies as a ragdoll (vr_ragdoll %g), his limb bits %g"
constexpr game::StrImm hiplaser {55221}; // "hiplaser"
constexpr game::StrImm hurt_to_g_g_of_its {63630}; // "hurt to %g: %g of its %g relays fired"
constexpr game::StrImm it_blew_up_throwing_g_blobs {63585}; // "it blew up throwing %g blobs"
constexpr game::StrImm it_blew_up_where_it_landed {63567}; // "it blew up where it landed (%g), still counted once"
constexpr game::StrImm it_flies_a_monster_hurt_by {63560}; // "it flies, a monster, hurt by shots"
constexpr game::StrImm it_flies_stays_at_the_lava {63599}; // "it flies (stays at the lava's surface), %g health, counted"
constexpr game::StrImm it_never_fell_g {63610}; // "it never fell (%g)"
constexpr game::StrImm it_sank_and_is_gone_counted {63612}; // "it sank and is gone, counted once"
constexpr game::StrImm its_blows_parried_800_kg_to {63619}; // "its blows parried, 800 kg to the grapple, the dummy's ene..."
constexpr game::StrImm its_eyes_ahead_g_behind_g {63561}; // "its eyes: ahead %g, behind %g, aside %g"
constexpr game::StrImm its_fast_cast_3_bolts_g {63624}; // "its fast cast: 3 bolts (%g), its glow gone"
constexpr game::StrImm its_first_hit_staggers_it_frame {63604}; // "its first hit staggers it (frame %g)"
constexpr game::StrImm its_head_zone_and_head_gib {63618}; // "its head zone and head gib"
constexpr game::StrImm its_smash_sprays_11_plasma_balls {63622}; // "its smash sprays 11 plasma balls (%g)"
constexpr game::StrImm its_trigger_fired_g_of_g {63614}; // "its trigger fired: %g of %g risen, flying, after you"
constexpr game::StrImm killed_counted {63625}; // "killed, counted"
constexpr game::StrImm killed_counted_once {63565}; // "killed, counted once"
constexpr game::StrImm knightspike {55222}; // "knightspike"
constexpr game::StrImm lavaman_ball {62398}; // "lavaman_ball"
constexpr game::StrImm light_blows_the_grunt_flinched_g {63634}; // "light blows: the grunt flinched %g of 20, the enforcer %g"
constexpr game::StrImm map8_s_super_shambler_g_health {63628}; // "map8's super shambler (%g health, health_target %s: %g re..."
constexpr game::StrImm mg3bt_target {63548}; // "mg3bt_target"
constexpr game::StrImm mg3btest {63555}; // "mg3btest"
constexpr game::StrImm mg3btest_below_it_s_solid_g {63570}; // "mg3btest: below it: %s (solid %g, health %g, model %s) at..."
constexpr game::StrImm mg3btest_bloody_nightmare_on_serverflags {63652}; // "mg3btest: Bloody Nightmare on (serverflags 64)\n"
constexpr game::StrImm mg3btest_g_victims_used_g_gibbed {63595}; // "mg3btest: %g victims used, %g gibbed; the counter at %g, ..."
constexpr game::StrImm mg3btest_in_6_s_g_spheres {63562}; // "mg3btest: in 6 s: %g spheres, enemy %s, state %g, frame %g\n"
constexpr game::StrImm mg3btest_its_think_orb_death4_g {63569}; // "mg3btest: its think orb_death4 %g, next %g (now %g), fram..."
constexpr game::StrImm mg3btest_lava_man_frame_g_enemy {63608}; // "mg3btest: lava man frame %g enemy %s attack_finished %g (..."
constexpr game::StrImm mg3btest_monster_ghost_g_misc_sacrifice {
    63552}; // "mg3btest: monster_ghost %g; misc_sacrifice %g; counter %s..."
constexpr game::StrImm mg3btest_monster_lava_man_g_mg3 {63554}; // "mg3btest: monster_lava_man %g (MG3's %g, walking %g)\n"
constexpr game::StrImm mg3btest_monster_orb_g_alive_g {63550}; // "mg3btest: monster_orb %g alive %g dead; monsters %g/%g\n"
constexpr game::StrImm mg3btest_monster_super_shambler_g_alive {63553}; // "mg3btest: monster_super_shambler %g alive\n"
constexpr game::StrImm mg3btest_no_dissolution_of_eternity_here {
    63602}; // "mg3btest: no Dissolution of Eternity here: Rogue's lava m..."
constexpr game::StrImm mg3btest_no_living_monster_super {63627}; // "mg3btest: no living monster_super_shambler here (Dawn of ..."
constexpr game::StrImm mg3btest_no_trigger_sacrifice_counter {63592}; // "mg3btest: no trigger_sacrifice_counter here (Dawn of the ..."
constexpr game::StrImm mg3btest_report_map_s_campaign_g {63549}; // "mg3btest: report map %s campaign %g mg3 data: orb %g\n"
constexpr game::StrImm mg3btest_second_generation_g_blobs_g {63588}; // "mg3btest: second generation: %g blobs: %g started, %g ble..."
constexpr game::StrImm mg3btest_slime_g_blobs_g_children {63584}; // "mg3btest: slime: %g blobs, %g children started, %g blew u..."
constexpr game::StrImm mg3btest_stock_monsters_campaign_5_g {63632}; // "mg3btest: stock monsters: campaign 5 %g, skill %g, Bloody..."
constexpr game::StrImm mg3btest_the_dawn_of_the_machine {63651}; // "mg3btest: the Dawn of the Machine data is not there (no o..."
constexpr game::StrImm mg3btest_the_dawn_of_the_machine_2 {63653}; // "mg3btest: the Dawn of the Machine data is not there (no l..."
constexpr game::StrImm mg3btest_the_first_generation_killed_g {63587}; // "mg3btest: the first generation killed: %g\n"
constexpr game::StrImm mg3btest_the_orb_s_body_model {63568}; // "mg3btest: the orb's body: model %s at %v velocity %v flag..."
constexpr game::StrImm mg3btest_total_g_g_nl {63547}; // "mg3btest: total %g/%g\n"
constexpr game::StrImm misc_sacrifice {56478}; // "misc_sacrifice"
constexpr game::StrImm monster_boss {53517}; // "monster_boss"
constexpr game::StrImm monster_ghost {56477}; // "monster_ghost"
constexpr game::StrImm monster_lava_man {53859}; // "monster_lava_man"
constexpr game::StrImm monster_orb {53627}; // "monster_orb"
constexpr game::StrImm monster_super_shambler {53773}; // "monster_super_shambler"
constexpr game::StrImm monster_tarbaby {53521}; // "monster_tarbaby"
constexpr game::StrImm monster_zombie {53635}; // "monster_zombie"
constexpr game::StrImm n0 {53525}; // "0"
constexpr game::StrImm n300_health_g_counted_g {63557}; // "300 health (%g), counted (%g)"
constexpr game::StrImm not_a_monster_not_counted_it {63572}; // "not a monster, not counted, it flies"
constexpr game::StrImm nothing_from_chthon {63606}; // "nothing from Chthon"
constexpr game::StrImm owned_mg3_progs_lavaman_mdl {56463}; // "owned/mg3/progs/lavaman.mdl"
constexpr game::StrImm owned_mg3_progs_shambler_blood_mdl {56464}; // "owned/mg3/progs/shambler_blood.mdl"
constexpr game::StrImm owned_mg3_progs_teleporter_eye_blink {56461}; // "owned/mg3/progs/teleporter_eye_blink.mdl"
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm progs_backpack_mdl {54033}; // "progs/backpack.mdl"
constexpr game::StrImm progs_h_shams_mdl {53716}; // "progs/h_shams.mdl"
constexpr game::StrImm progs_lavaman_mdl {62399}; // "progs/lavaman.mdl"
constexpr game::StrImm progs_player_mdl {55482}; // "progs/player.mdl"
constexpr game::StrImm rogue_s_lava_man_beside_it {63601}; // "Rogue's lava man beside it: its own (walks, its model, no..."
constexpr game::StrImm rogue_s_takes_the_whole_blow {63607}; // "Rogue's takes the whole blow (%g)"
constexpr game::StrImm sacrifice {63594}; // "sacrifice_"
constexpr game::StrImm shal_missile {62028}; // "shal_missile"
constexpr game::StrImm spawnflag_128_its_flesh_thrown_only {63650}; // "spawnflag 128: its flesh thrown only up close (campaign 5)"
constexpr game::StrImm started_a_rig_knocked_down_as {63620}; // "started; a rig, knocked down as a shambler"
constexpr game::StrImm struck_down_gibbed_its_target_fired {63580}; // "struck down: gibbed, its target fired"
constexpr game::StrImm sunk_gone_counted_once {63616}; // "sunk, gone, counted once"
constexpr game::StrImm the_8_victims_gibbed {63596}; // "the 8 victims gibbed"
constexpr game::StrImm the_children_split_again_g_blobs {63589}; // "the children split again: %g blobs from %g, each a spawn ..."
constexpr game::StrImm the_counter_reached_0_and_fired {63597}; // "the counter reached 0 and fired its target"
constexpr game::StrImm the_counter_s_needs_g {63593}; // "the counter %s needs %g"
constexpr game::StrImm the_death_knight_s_spike_g {63639}; // "the death knight's spike: %g a second"
constexpr game::StrImm the_enforcer_s_shot_g_more {63638}; // "the enforcer's shot: %g more lasers"
constexpr game::StrImm the_grandchildren_do_not_split {63590}; // "the grandchildren do not split"
constexpr game::StrImm the_grapple_weighs_it_120_kg {63558}; // "the grapple weighs it 120 kg"
constexpr game::StrImm the_laser_cannon_s_bolt_g {63605}; // "the laser cannon's bolt %g, the lightning gun's %g: whole"
constexpr game::StrImm the_nightmare_pain_rest_the_fiend {63636}; // "the nightmare pain rest: the fiend's %g s, the zombie's %g s"
constexpr game::StrImm the_ogre_s_burst_g_more {63642}; // "the ogre's burst: %g more grenades"
constexpr game::StrImm the_scrag_s_six_spikes_brought {63641}; // "the scrag's six spikes brought %g more"
constexpr game::StrImm the_shambler_s_lightning_after_g {63637}; // "the shambler's lightning after %g blows (cast %g)"
constexpr game::StrImm the_training_dummy_can_stand_as {63559}; // "the training dummy can stand as one (type 30)"
constexpr game::StrImm the_vore_s_ball_steers_every {63640}; // "the vore's ball steers every 0.1 s at %g (%s)"
constexpr game::StrImm trigger_health_relay {56907}; // "trigger_health_relay"
constexpr game::StrImm trigger_sacrifice_counter {63551}; // "trigger_sacrifice_counter"
constexpr game::StrImm used_again_all_dead_counted_g {63615}; // "used again: all dead, counted (%g)"
constexpr game::StrImm used_again_it_dies_counted {63611}; // "used again: it dies, counted"
constexpr game::StrImm vr_mg3_btest {52671}; // "vr_mg3_btest"
constexpr game::StrImm your_touch_it_dies {63574}; // "your touch: it dies"
} // namespace qstr
using game::Ent;
using game::FnFrame;
using game::SelfScope;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// vr_mg3_bestiary_test.qc:31
void MG3_BT_Total ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_BT_Total);
	// dprint(sprintf("mg3btest: total %g/%g\n", vr_test_pass, vr_test_fail));
	bi::sprintf (qstr::mg3btest_total_g_g_nl, G->vr_test_pass, G->vr_test_fail);
	bi::dprint (Str (QI (F (OFS_RETURN))));
	// mg3bt_step = 0;
	G->mg3bt_step = 0.0f;
	// };
}

// vr_mg3_bestiary_test.qc:38
Ent MG3_BT_Spawn (Ent p, float xChoice, float xDist, float xSide, float xUp)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_BT_Spawn);
	glm::vec3 v0;
	// makevectors('0 1 0' * p.v_angle_y);
	bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (p)->v_angle.y);
	// return VR_Test_Spawn(p, xChoice, p.origin + v_forward * xDist + v_right * xSide + '0 0 1' * xUp, -1);
	v0 = E (p)->origin + (G->v_forward * xDist);
	v0 = v0 + (G->v_right * xSide);
	return qc::VR_Test_Spawn (p, xChoice, v0 + (glm::vec3 (0.0f, 0.0f, 1.0f) * xUp), -1.0f);
}

// vr_mg3_bestiary_test.qc:45
float MG3_BT_Count (Str xClass)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_BT_Count);
	float alive;
	int e;
	// float alive = 0;
	alive = 0.0f;
	// mg3bt_n2 = 0;
	G->mg3bt_n2 = 0.0f;
	// entity e = find(world, classname, xClass);
	e = bi::find (G->world, fld::classname, xClass).ofs ();
	// while(e)
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		// if(e.health > 0 || e.MG_deferred) alive++; else mg3bt_n2++;
		if ((E (e)->health > 0.0f) || E (e)->MG_deferred)
		{
			alive = alive + 1.0f;
		}
		else
		{
			G->mg3bt_n2 = G->mg3bt_n2 + 1.0f;
			// e = find(e, classname, xClass);
		}
		e = bi::find (Ent (e), fld::classname, xClass).ofs ();
	}
	// }
	// return alive;
	return alive;
}

// vr_mg3_bestiary_test.qc:58
void MG3_BT_TargetUse ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_BT_TargetUse);
	// void() MG3_BT_TargetUse = { mg3bt_used = mg3bt_used + 1; };
	G->mg3bt_used = G->mg3bt_used + 1.0f;
}

// vr_mg3_bestiary_test.qc:60
Ent MG3_BT_Target ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_BT_Target);
	int t;
	// entity t = find(world, targetname, "mg3bt_target");
	t = bi::find (G->world, fld::targetname, qstr::mg3bt_target).ofs ();
	// if(!t) { t = spawn(); t.targetname = "mg3bt_target"; t.use = MG3_BT_TargetUse; }
	if (!t)
	{
		t = bi::spawn ().ofs ();
		Ent (t).set (&qfields::targetname, qstr::mg3bt_target);
		Ent (t).set (&qfields::use, G->MG3_BT_TargetUse);
	}
	// return t;
	return Ent (t);
}

// vr_mg3_bestiary_test.qc:68
float MG3_BT_KillSpawns (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_BT_KillSpawns);
	float n;
	int e;
	// float n = 0;
	n = 0.0f;
	// entity e = find(world, classname, "monster_tarbaby");
	e = bi::find (G->world, fld::classname, qstr::monster_tarbaby).ofs ();
	// while(e)
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		// if(e.health > 0 && e.takedamage) { T_Damage(e, p, p, 500); n++; }
		if ((E (e)->health > 0.0f) && E (e)->takedamage)
		{
			qc::T_Damage (Ent (e), p, p, 500.0f);
			n = n + 1.0f;
		}
		// e = find(e, classname, "monster_tarbaby");
		e = bi::find (Ent (e), fld::classname, qstr::monster_tarbaby).ofs ();
	}
	// }
	// return n;
	return n;
}

// vr_mg3_bestiary_test.qc:80
void MG3_BT_Report ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_BT_Report);
	float n, sac, slimes, lava, lavamg3, lavastep, t0;
	int ctr, e;
	// dprint(sprintf("mg3btest: report map %s campaign %g mg3 data: orb %g\n", mapname, cvar_hget(cvarh_vr_campaign), MG3_Orb_Available()));
	t0 = qbi::cvar_hget (G->cvarh_vr_campaign);
	F (OFS_RETURN) = qc::MG3_Orb_Available ();
	bi::dprint (bi::sprintf (qstr::mg3btest_report_map_s_campaign_g, G->mapname, t0, F (OFS_RETURN)));
	// float n = MG3_BT_Count("monster_orb");
	n = qc::MG3_BT_Count (qstr::monster_orb);
	// dprint(sprintf("mg3btest: monster_orb %g alive %g dead; monsters %g/%g\n", n, mg3bt_n2, killed_monsters, total_monsters));
	bi::dprint (bi::sprintf (qstr::mg3btest_monster_orb_g_alive_g, n, G->mg3bt_n2, G->killed_monsters, G->total_monsters));
	// n = MG3_BT_Count("monster_ghost");
	n = qc::MG3_BT_Count (qstr::monster_ghost);
	// float sac = MG3_BT_Count("misc_sacrifice");
	sac = qc::MG3_BT_Count (qstr::misc_sacrifice);
	// entity ctr = find(world, classname, "trigger_sacrifice_counter");
	ctr = bi::find (G->world, fld::classname, qstr::trigger_sacrifice_counter).ofs ();
	// float slimes = 0;
	slimes = 0.0f;
	// entity e = find(world, classname, "monster_tarbaby");
	e = bi::find (G->world, fld::classname, qstr::monster_tarbaby).ofs ();
	// while(e) { if(e.mg3_slime > 0) slimes++; e = find(e, classname, "monster_tarbaby"); }
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		if (E (e)->mg3_slime > 0.0f)
		{
			slimes = slimes + 1.0f;
		}
		e = bi::find (Ent (e), fld::classname, qstr::monster_tarbaby).ofs ();
	}
	// dprint(sprintf("mg3btest: monster_ghost %g; misc_sacrifice %g; counter %s count %g; slimes %g\n", n, sac, ctr.targetname, ctr.count, slimes));
	bi::dprint (
	    bi::sprintf (qstr::mg3btest_monster_ghost_g_misc_sacrifice, n, sac, E (ctr)->targetname.bits (), E (ctr)->count, slimes));
	// float lava = 0, lavamg3 = 0, lavastep = 0;
	lava = 0.0f;
	lavamg3 = 0.0f;
	lavastep = 0.0f;
	// e = find(world, classname, "monster_lava_man");
	e = bi::find (G->world, fld::classname, qstr::monster_lava_man).ofs ();
	// while(e) { lava++; if(e.mg3_lavaman) lavamg3++; if(e.movetype == MOVETYPE_STEP) lavastep++; e = find(e, classname, "monster_lava_man"); }
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		lava = lava + 1.0f;
		if (E (e)->mg3_lavaman != 0.0f)
		{
			lavamg3 = lavamg3 + 1.0f;
		}
		if (E (e)->movetype == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
		{
			lavastep = lavastep + 1.0f;
		}
		e = bi::find (Ent (e), fld::classname, qstr::monster_lava_man).ofs ();
	}
	// dprint(sprintf("mg3btest: monster_super_shambler %g alive\n", MG3_BT_Count("monster_super_shambler")));
	bi::dprint (
	    bi::sprintf (qstr::mg3btest_monster_super_shambler_g_alive, qc::MG3_BT_Count (qstr::monster_super_shambler)));
	// dprint(sprintf("mg3btest: monster_lava_man %g (MG3's %g, walking %g)\n", lava, lavamg3, lavastep));
	bi::dprint (bi::sprintf (qstr::mg3btest_monster_lava_man_g_mg3, lava, lavamg3, lavastep));
	// };
}

// vr_mg3_bestiary_test.qc:100
void MG3_BT_Wake (Ent m, Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_BT_Wake);
	// entity oldself = self;
	// self = m;
	const SelfScope selfScope (m);
	// self.enemy = p;
	game::self ().set (&qfields::enemy, p);
	// FoundTarget();
	qc::FoundTarget (game::self ());
	// self = oldself;
	// };
}

// vr_mg3_bestiary_test.qc:109
void MG3_BT_OrbStep ()
{
	QCPP_ENTERF (9302);
	float total, behind, ahead, side, fired, t0;
	int t1 = I (86387); // (read before written on a path: the VM's slot)
	int p, oldself;
	// entity p = VR_Player();
	p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	// entity oldself = self;
	oldself = G->self.ofs ();
	// if(mg3bt_step == 1)
	if (G->mg3bt_step == 1.0f)
	{
		// VR_Test_Begin("mg3btest");
		qc::VR_Test_Begin (qstr::mg3btest);
		// p.flags = p.flags | FL_GODMODE;
		t1 = QCPP_ADDRESS (p, fld::flags, 413708);
		QCPP_STOREP (t1, QI ((float)((int)E (p)->flags | (int)G->QVR_VRBITS0_OFFHAND_RELOADING_)));
		// float total = total_monsters;
		total = G->total_monsters;
		// mg3bt_a = MG3_BT_Spawn(p, 40, 160, 0, 48);
		G->mg3bt_a = qc::MG3_BT_Spawn (Ent (p), 40.0f, 160.0f, 0.0f, 48.0f);
		// VR_Test_Check(mg3bt_a.classname == "monster_orb" && mg3bt_a.model == "owned/mg3/progs/teleporter_eye_blink.mdl",
		t0 = QCPP_SEQ (E (G->mg3bt_a)->classname, qstr::monster_orb);
		if (QI (t0))
		{
			t1 = QI (QCPP_SEQ (E (G->mg3bt_a)->model, qstr::owned_mg3_progs_teleporter_eye_blink));
		}
		t0 = t0 && QF (t1);
		// sprintf("an orb ahead (%s, %s)", mg3bt_a.classname, mg3bt_a.model));
		bi::sprintf (qstr::an_orb_ahead_s_s, E (G->mg3bt_a)->classname.bits (), E (G->mg3bt_a)->model.bits ());
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// VR_Test_Check(mg3bt_a.health == 300 && total_monsters == total + 1, sprintf("300 health (%g), counted (%g)", mg3bt_a.health, total_monsters - total));
		t0 = E (G->mg3bt_a)->health == 300.0f;
		if (QI (t0))
		{
			t1 = QI (G->total_monsters == (total + 1.0f));
		}
		t0 = t0 && QF (t1);
		bi::sprintf (qstr::n300_health_g_counted_g, E (G->mg3bt_a)->health, G->total_monsters - total);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// VR_Test_Check(VR_Grapple_MonsterMass(mg3bt_a) == 120, "the grapple weighs it 120 kg");
		qc::VR_Test_Check (float (qc::VR_Grapple_MonsterMass (G->mg3bt_a) == 120.0f), qstr::the_grapple_weighs_it_120_kg);
		// VR_Test_Check(VR_Dummy_Available(30), "the training dummy can stand as one (type 30)");
		qc::VR_Test_Check (qc::VR_Dummy_Available (30.0f), qstr::the_training_dummy_can_stand_as);
		// mg3bt_step = 2; mg3bt_next = time + 1;
		G->mg3bt_step = 2.0f;
		G->mg3bt_next = G->time + 1.0f;
		// return;
		QCPP_LEAVE ();
		return;
	}
	// if(mg3bt_step == 2)
	if (G->mg3bt_step == 2.0f)
	{
		// VR_Test_Check((mg3bt_a.flags & FL_FLY) && (mg3bt_a.flags & FL_MONSTER) && mg3bt_a.takedamage, "it flies, a monster, hurt by shots");
		t0 = (float)((int)E (G->mg3bt_a)->flags & (int)G->TRUE_);
		t1 = QI (t0 != 0.0f);
		if (t1)
		{
			t1 = QI ((float)((int)E (G->mg3bt_a)->flags & (int)G->FL_MONSTER_));
		}
		t0 = t0 && QF (t1);
		qc::VR_Test_Check (float (t0 && E (G->mg3bt_a)->takedamage), qstr::it_flies_a_monster_hurt_by);
		// self = mg3bt_a;
		G->self = G->mg3bt_a;
		// self.angles_y = vectoyaw(self.origin - p.origin);
		bi::vectoyaw (E (G->self)->origin - E (p)->origin);
		QSETF (G->self, fld::angles_y, 413776, F (OFS_RETURN));
		// float behind = infront(p);
		behind = qc::infront (game::self (), Ent (p));
		// self.angles_y = vectoyaw(p.origin - self.origin);
		bi::vectoyaw (E (p)->origin - E (G->self)->origin);
		QSETF (G->self, fld::angles_y, 413785, F (OFS_RETURN));
		// float ahead = infront(p);
		ahead = qc::infront (game::self (), Ent (p));
		// self.angles_y = 90 + vectoyaw(p.origin - self.origin);
		t0 = 90.0f + bi::vectoyaw (E (p)->origin - E (G->self)->origin);
		QSETF (G->self, fld::angles_y, 413795, t0);
		// float side = infront(p);
		side = qc::infront (game::self (), Ent (p));
		// self = oldself;
		G->self = Ent (oldself);
		// VR_Test_Check(behind && ahead && !side, sprintf("its eyes: ahead %g, behind %g, aside %g", ahead, behind, side));
		t0 = (behind && ahead) && (!side);
		bi::sprintf (qstr::its_eyes_ahead_g_behind_g, ahead, behind, side);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// mg3bt_n = mg3_orb_spheres;
		G->mg3bt_n = G->mg3_orb_spheres;
		// mg3bt_n2 = p.health;
		G->mg3bt_n2 = E (p)->health;
		// MG3_BT_Wake(mg3bt_a, p);
		qc::MG3_BT_Wake (G->mg3bt_a, Ent (p));
		// mg3bt_step = 3; mg3bt_next = time + 6;
		G->mg3bt_step = 3.0f;
		G->mg3bt_next = G->time + 6.0f;
		// return;
		QCPP_LEAVE ();
		return;
	}
	// if(mg3bt_step == 3)
	if (G->mg3bt_step == 3.0f)
	{
		// float fired = mg3_orb_spheres - mg3bt_n;
		fired = G->mg3_orb_spheres - G->mg3bt_n;
		// dprint(sprintf("mg3btest: in 6 s: %g spheres, enemy %s, state %g, frame %g\n", fired, mg3bt_a.enemy.classname, mg3bt_a.attack_state, mg3bt_a.frame));
		bi::dprint (bi::sprintf (qstr::mg3btest_in_6_s_g_spheres,
		                         fired,
		                         E (E (G->mg3bt_a)->enemy)->classname.bits (),
		                         E (G->mg3bt_a)->attack_state,
		                         E (G->mg3bt_a)->frame));
		// VR_Test_Check(fired >= 4 && mg3bt_a.enemy == p, sprintf("awake, it bursts spheres at you (%g in 6 s)", fired));
		t0 = fired >= 4.0f;
		if (QI (t0))
		{
			t1 = QI (E (G->mg3bt_a)->enemy.ofs () == p);
		}
		t0 = t0 && QF (t1);
		bi::sprintf (qstr::awake_it_bursts_spheres_at_you, fired);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// self = mg3bt_a;
		G->self = G->mg3bt_a;
		// self.pain_finished = 0;
		QSETF (G->self, fld::pain_finished, 413845, 0.0f);
		// Orb_Pain(p, 250);
		qc::Orb_Pain (game::self (), Ent (p), 250.0f);
		// self = oldself;
		G->self = Ent (oldself);
		// VR_Test_Check(mg3bt_a.pain_finished > time && mg3bt_a.think == orb_pain2, "a hard hit: its pain (lightning about it)");
		t0 = E (G->mg3bt_a)->pain_finished > G->time;
		if (QI (t0))
		{
			t1 = QI (E (G->mg3bt_a)->think == G->orb_pain2);
		}
		qc::VR_Test_Check (float (t0 && QF (t1)), qstr::a_hard_hit_its_pain_lightning);
		// mg3bt_step = 4; mg3bt_next = time + 1.2;
		G->mg3bt_step = 4.0f;
		G->mg3bt_next = G->time + 1.20000005f;
		// return;
		QCPP_LEAVE ();
		return;
	}
	// if(mg3bt_step == 4)
	if (G->mg3bt_step == 4.0f)
	{
		// mg3bt_n = killed_monsters;
		G->mg3bt_n = G->killed_monsters;
		// mg3bt_n2 = mg3_orb_blowups;
		G->mg3bt_n2 = G->mg3_orb_blowups;
		// T_Damage(mg3bt_a, p, p, 1000);
		qc::T_Damage (G->mg3bt_a, Ent (p), Ent (p), 1000.0f);
		// VR_Test_Check(mg3bt_a.health <= 0 && killed_monsters == mg3bt_n + 1, "killed, counted once");
		t0 = E (G->mg3bt_a)->health <= 0.0f;
		if (QI (t0))
		{
			t1 = QI (G->killed_monsters == (G->mg3bt_n + 1.0f));
		}
		qc::VR_Test_Check (float (t0 && QF (t1)), qstr::killed_counted_once);
		// VR_Test_Check(!(mg3bt_a.flags & FL_FLY) && vlen(mg3bt_a.velocity) > 100 && mg3bt_a.size == '0 0 0',
		t0 = !(float)((int)E (G->mg3bt_a)->flags & (int)G->TRUE_);
		if (QI (t0))
		{
			t1 = QI (qbi::vlen (E (G->mg3bt_a)->velocity) > 100.0f);
		}
		t0 = t0 && QF (t1);
		if (QI (t0))
		{
			t1 = QI (qveq (E (G->mg3bt_a)->size, glm::vec3 (0.0f, 0.0f, 0.0f)));
		}
		t0 = t0 && QF (t1);
		// sprintf("flung (%v), falling", mg3bt_a.velocity));
		bi::sprintf (qstr::flung_v_falling, E (G->mg3bt_a)->velocity);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// mg3bt_step = 5; mg3bt_next = time + 8;
		G->mg3bt_step = 5.0f;
		G->mg3bt_next = G->time + 8.0f;
		// return;
		QCPP_LEAVE ();
		return;
	}
	// if(mg3bt_step == 5)
	if (G->mg3bt_step == 5.0f)
	{
		// VR_Test_Check(mg3_orb_blowups == mg3bt_n2 + 1 && killed_monsters == mg3bt_n + 1,
		t0 = G->mg3_orb_blowups == (G->mg3bt_n2 + 1.0f);
		if (QI (t0))
		{
			t1 = QI (G->killed_monsters == (G->mg3bt_n + 1.0f));
		}
		t0 = t0 && QF (t1);
		// sprintf("it blew up where it landed (%g), still counted once", mg3_orb_blowups - mg3bt_n2));
		bi::sprintf (qstr::it_blew_up_where_it_landed, G->mg3_orb_blowups - G->mg3bt_n2);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// if(mg3_orb_blowups == mg3bt_n2)
		if (G->mg3_orb_blowups == G->mg3bt_n2)
		{
			// mg3bt_a.velocity, mg3bt_a.flags, mg3bt_a.touch == orb_death_touch));
			bi::dprint (bi::sprintf (qstr::mg3btest_the_orb_s_body_model,
			                         E (G->mg3bt_a)->model.bits (),
			                         E (G->mg3bt_a)->origin,
			                         E (G->mg3bt_a)->velocity,
			                         E (G->mg3bt_a)->flags,
			                         float (E (G->mg3bt_a)->touch == G->orb_death_touch)));
		}
		// if(mg3_orb_blowups == mg3bt_n2)
		if (G->mg3_orb_blowups == G->mg3bt_n2)
		{
			// dprint(sprintf("mg3btest: its think orb_death4 %g, next %g (now %g), frame %g, solid %g, movetype %g\n", mg3bt_a.think == orb_death4,
			// mg3bt_a.nextthink, time, mg3bt_a.frame, mg3bt_a.solid, mg3bt_a.movetype));
			bi::dprint (bi::sprintf (qstr::mg3btest_its_think_orb_death4_g,
			                         float (E (G->mg3bt_a)->think == G->orb_death4),
			                         E (G->mg3bt_a)->nextthink,
			                         G->time,
			                         E (G->mg3bt_a)->frame,
			                         E (G->mg3bt_a)->solid,
			                         E (G->mg3bt_a)->movetype));
		}
		// if(mg3_orb_blowups == mg3bt_n2)
		if (G->mg3_orb_blowups == G->mg3bt_n2)
		{
			// traceline(mg3bt_a.origin, mg3bt_a.origin - '0 0 8', FALSE, mg3bt_a);
			bi::traceline (E (G->mg3bt_a)->origin,
			               E (G->mg3bt_a)->origin - glm::vec3 (0.0f, 0.0f, 8.0f),
			               G->cVR_OffHand,
			               G->mg3bt_a);
			// trace_ent.health, trace_ent.model, trace_fraction));
			bi::dprint (bi::sprintf (qstr::mg3btest_below_it_s_solid_g,
			                         E (G->trace_ent)->classname.bits (),
			                         E (G->trace_ent)->solid,
			                         E (G->trace_ent)->health,
			                         E (G->trace_ent)->model.bits (),
			                         G->trace_fraction));
		}
		// p.flags = p.flags - (p.flags & FL_GODMODE);
		t0 = E (p)->flags - (float)((int)E (p)->flags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_);
		QSETF (p, fld::flags, 413964, t0);
		// MG3_BT_Total();
		qc::MG3_BT_Total ();
		// return;
		QCPP_LEAVE ();
		return;
	}
	// };
	QCPP_LEAVE ();
	return;
}

// vr_mg3_bestiary_test.qc:193
void MG3_BT_GhostSlimeStep ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_BT_GhostSlimeStep);
	float total, ternary, gibs0, cuts0, after2, used2, blobs, kids, lost, n, kids2, blobs2, lost2, alive, t0;
	int t1 = I (86387); // (read before written on a path: the VM's slot)
	int p, oldself, oldother, oldact, e;
	// entity p = VR_Player();
	p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	// entity oldself = self, oldother = other, oldact = activator;
	oldself = G->self.ofs ();
	oldother = G->other.ofs ();
	oldact = G->activator.ofs ();
	// if(mg3bt_step == 10)
	if (G->mg3bt_step == 10.0f)
	{
		// VR_Test_Begin("mg3btest");
		qc::VR_Test_Begin (qstr::mg3btest);
		// p.flags = p.flags | FL_GODMODE;
		t1 = QCPP_ADDRESS (p, fld::flags, 413983);
		QCPP_STOREP (t1, QI ((float)((int)E (p)->flags | (int)G->QVR_VRBITS0_OFFHAND_RELOADING_)));
		// float total = total_monsters;
		total = G->total_monsters;
		// mg3bt_a = MG3_BT_Spawn(p, 42, 96, 0, 0);
		G->mg3bt_a = qc::MG3_BT_Spawn (Ent (p), 42.0f, 96.0f, 0.0f, 0.0f);
		// VR_Test_Check(mg3bt_a.classname == "monster_ghost" && mg3bt_a.model == "progs/player.mdl" && mg3bt_a.health == 10,
		t0 = QCPP_SEQ (E (G->mg3bt_a)->classname, qstr::monster_ghost);
		if (QI (t0))
		{
			t1 = QI (QCPP_SEQ (E (G->mg3bt_a)->model, qstr::progs_player_mdl));
		}
		t0 = t0 && QF (t1);
		if (QI (t0))
		{
			t1 = QI (E (G->mg3bt_a)->health == 10.0f);
		}
		t0 = t0 && QF (t1);
		// sprintf("a ghost ahead (%s, %s, %g)", mg3bt_a.classname, mg3bt_a.model, mg3bt_a.health));
		bi::sprintf (qstr::a_ghost_ahead_s_s_g,
		             E (G->mg3bt_a)->classname.bits (),
		             E (G->mg3bt_a)->model.bits (),
		             E (G->mg3bt_a)->health);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// VR_Test_Check(!(mg3bt_a.flags & FL_MONSTER) && total_monsters == total && mg3bt_a.movetype == MOVETYPE_FLY,
		t1 = QI (G->total_monsters == total);
		t0 = (!(float)((int)E (G->mg3bt_a)->flags & (int)G->FL_MONSTER_)) && QF (t1);
		if (QI (t0))
		{
			t1 = QI (E (G->mg3bt_a)->movetype == G->AID_LAVA_NAILS_);
		}
		// "not a monster, not counted, it flies");
		qc::VR_Test_Check (float (t0 && QF (t1)), qstr::not_a_monster_not_counted_it);
		// VR_Test_Check(mg3bt_a.handtouch == mg3_ghost_touch, "a hand's touch lays it to rest too");
		qc::VR_Test_Check (float (E (G->mg3bt_a)->handtouch == G->mg3_ghost_touch), qstr::a_hand_s_touch_lays_it);
		// mg3bt_n = mg3_ghosts_gone;
		G->mg3bt_n = G->mg3_ghosts_gone;
		// self = mg3bt_a; other = p;
		G->self = G->mg3bt_a;
		G->other = Ent (p);
		// mg3_ghost_touch();
		qc::mg3_ghost_touch ();
		// self = oldself; other = oldother;
		G->self = Ent (oldself);
		G->other = Ent (oldother);
		// VR_Test_Check(mg3bt_a.health <= 0 && mg3bt_a.takedamage == DAMAGE_NO, "your touch: it dies");
		t0 = E (G->mg3bt_a)->health <= 0.0f;
		if (QI (t0))
		{
			t1 = QI (E (G->mg3bt_a)->takedamage == G->cVR_OffHand);
		}
		qc::VR_Test_Check (float (t0 && QF (t1)), qstr::your_touch_it_dies);
		// mg3bt_b = MG3_BT_Spawn(p, 42, 96, 48, 0);
		G->mg3bt_b = qc::MG3_BT_Spawn (Ent (p), 42.0f, 96.0f, 48.0f, 0.0f);
		// VR_Test_Check(mg3bt_b.alpha == (cvar_hget(cvarh_vr_mg3_ghost_alpha) >= 1 ? 0 : max(0.05, cvar_hget(cvarh_vr_mg3_ghost_alpha))),
		t0 = E (G->mg3bt_b)->alpha;
		t1 = QI (qbi::cvar_hget (G->cvarh_vr_mg3_ghost_alpha) >= 1.0f);
		if (t1)
		{
			ternary = 0.0f;
		}
		else
		{
			ternary = qbi::max_ (0.0500000007f, qbi::cvar_hget (G->cvarh_vr_mg3_ghost_alpha));
		}
		t0 = t0 == ternary;
		// sprintf("drawn see-through: alpha %.2f (vr_mg3_ghost_alpha)", mg3bt_b.alpha));
		bi::sprintf (qstr::drawn_see_through_alpha_2f_vr, E (G->mg3bt_b)->alpha);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// float gibs0 = vr_sgib_made, cuts0 = vr_limb_cuts + vr_limb_pops;
		gibs0 = G->vr_sgib_made;
		cuts0 = G->vr_limb_cuts + G->vr_limb_pops;
		// T_Damage(mg3bt_b, p, p, 200);
		qc::T_Damage (G->mg3bt_b, Ent (p), Ent (p), 200.0f);
		// VR_Test_Check(mg3bt_b.health <= 0, "a blow: it dies");
		qc::VR_Test_Check (float (E (G->mg3bt_b)->health <= 0.0f), qstr::a_blow_it_dies);
		// VR_Test_Check(vr_sgib_made == gibs0 && vr_limb_cuts + vr_limb_pops == cuts0 && !isragdoll(mg3bt_b) &&
		t0 = G->vr_sgib_made == gibs0;
		if (QI (t0))
		{
			t1 = QI ((G->vr_limb_cuts + G->vr_limb_pops) == cuts0);
		}
		t0 = t0 && QF (t1);
		if (QI (t0))
		{
			t1 = QI (!bi::isragdoll (G->mg3bt_b));
		}
		t0 = t0 && QF (t1);
		if (QI (t0))
		{
			// mg3bt_b.model == "progs/player.mdl",
			t1 = QI (QCPP_SEQ (E (G->mg3bt_b)->model, qstr::progs_player_mdl));
		}
		t0 = t0 && QF (t1);
		// sprintf("a heavy blow (200): no gibs (%g), limbs (%g) or ragdoll; it plays its death", vr_sgib_made - gibs0,
		// vr_limb_cuts + vr_limb_pops - cuts0));
		bi::sprintf (qstr::a_heavy_blow_200_no_gibs, G->vr_sgib_made - gibs0, (G->vr_limb_cuts + G->vr_limb_pops) - cuts0);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// mg3bt_step = 11; mg3bt_next = time + 2.5;
		G->mg3bt_step = 11.0f;
		G->mg3bt_next = G->time + 2.5f;
		// return;
		return;
	}
	// if(mg3bt_step == 11)
	if (G->mg3bt_step == 11.0f)
	{
		// VR_Test_Check(mg3_ghosts_gone == mg3bt_n + 2 && mg3bt_a.model == "" && mg3bt_b.model == "",
		t0 = G->mg3_ghosts_gone == (G->mg3bt_n + 2.0f);
		if (QI (t0))
		{
			t1 = QI (QCPP_SEQ (E (G->mg3bt_a)->model, qstr::empty));
		}
		t0 = t0 && QF (t1);
		if (QI (t0))
		{
			t1 = QI (QCPP_SEQ (E (G->mg3bt_b)->model, qstr::empty));
		}
		t0 = t0 && QF (t1);
		// sprintf("both faded away after their deaths (%g)", mg3_ghosts_gone - mg3bt_n));
		t1 = QI (G->mg3_ghosts_gone - G->mg3bt_n);
		bi::sprintf (qstr::both_faded_away_after_their_deaths, t1);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// mg3bt_a = MG3_BT_Spawn(p, 43, 96, 0, 48);
		G->mg3bt_a = qc::MG3_BT_Spawn (Ent (p), 43.0f, 96.0f, 0.0f, 48.0f);
		// MG3_BT_Target();
		qc::MG3_BT_Target ();
		// mg3bt_a.target = "mg3bt_target";
		G->mg3bt_a.set (&qfields::target, qstr::mg3bt_target);
		// mg3bt_used = 0;
		G->mg3bt_used = 0.0f;
		// mg3bt_n = mg3_sacrifices;
		G->mg3bt_n = G->mg3_sacrifices;
		// VR_Test_Check(mg3bt_a.classname == "misc_sacrifice" && mg3bt_a.takedamage == DAMAGE_AIM && mg3bt_a.health == 100,
		t0 = QCPP_SEQ (E (G->mg3bt_a)->classname, qstr::misc_sacrifice);
		if (QI (t0))
		{
			t1 = QI (E (G->mg3bt_a)->takedamage == G->VR_ATT_DAGGER_);
		}
		t0 = t0 && QF (t1);
		if (QI (t0))
		{
			t1 = QI (E (G->mg3bt_a)->health == 100.0f);
		}
		t0 = t0 && QF (t1);
		// sprintf("a sacrifice ahead (%s, %s)", mg3bt_a.classname, mg3bt_a.model));
		bi::sprintf (qstr::a_sacrifice_ahead_s_s, E (G->mg3bt_a)->classname.bits (), E (G->mg3bt_a)->model.bits ());
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// activator = p;
		G->activator = Ent (p);
		// T_Damage(mg3bt_a, p, p, 150);
		qc::T_Damage (G->mg3bt_a, Ent (p), Ent (p), 150.0f);
		// VR_Test_Check(mg3_sacrifices == mg3bt_n + 1 && mg3bt_used == 1 && mg3bt_a.model == "", "struck down: gibbed, its target fired");
		t1 = QI (G->mg3bt_used == 1.0f);
		t0 = (G->mg3_sacrifices == (G->mg3bt_n + 1.0f)) && QF (t1);
		if (QI (t0))
		{
			t1 = QI (QCPP_SEQ (E (G->mg3bt_a)->model, qstr::empty));
		}
		qc::VR_Test_Check (float (t0 && QF (t1)), qstr::struck_down_gibbed_its_target_fired);
		// self = spawn();
		G->self = Ent (bi::spawn ().ofs ());
		// self.classname = "trigger_sacrifice_counter";
		game::self ().set (&qfields::classname, qstr::trigger_sacrifice_counter);
		// self.count = 3;
		game::self ().set (&qfields::count, 3.0f);
		// self.target = "mg3bt_target";
		game::self ().set (&qfields::target, qstr::mg3bt_target);
		// trigger_sacrifice_counter();
		qc::trigger_sacrifice_counter (game::self ());
		// mg3bt_ctr = self;
		G->mg3bt_ctr = G->self;
		// self = oldself;
		G->self = Ent (oldself);
		// mg3bt_used = 0;
		G->mg3bt_used = 0.0f;
		// activator = p;
		G->activator = Ent (p);
		// self = mg3bt_ctr; self.use(); self.use();
		G->self = G->mg3bt_ctr;
		QCALLD (E (G->self)->use);
		QCALLD (E (G->self)->use);
		// float after2 = self.count;
		after2 = E (G->self)->count;
		// float used2 = mg3bt_used;
		used2 = G->mg3bt_used;
		// activator = p; self.use();
		G->activator = Ent (p);
		QCALLD (E (G->self)->use);
		// self = oldself;
		G->self = Ent (oldself);
		// VR_Test_Check(after2 == 1 && used2 == 0 && mg3bt_used == 1 && mg3bt_ctr.count == 0,
		t0 = (after2 == 1.0f) && (used2 == 0.0f);
		t1 = QI (G->mg3bt_used == 1.0f);
		t0 = t0 && QF (t1);
		if (QI (t0))
		{
			t1 = QI (E (G->mg3bt_ctr)->count == 0.0f);
		}
		t0 = t0 && QF (t1);
		// sprintf("a counter of 3: %g left after two, fired on the third (%g)", after2, mg3bt_used));
		bi::sprintf (qstr::a_counter_of_3_g_left, after2, G->mg3bt_used);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// self = mg3bt_ctr; activator = p; self.use(); self = oldself;
		G->self = G->mg3bt_ctr;
		G->activator = Ent (p);
		QCALLD (E (G->self)->use);
		G->self = Ent (oldself);
		// VR_Test_Check(mg3bt_used == 1, "and never again");
		qc::VR_Test_Check (float (G->mg3bt_used == 1.0f), qstr::and_never_again);
		// activator = oldact;
		G->activator = Ent (oldact);
		// mg3bt_t = total_monsters;
		G->mg3bt_t = G->total_monsters;
		// mg3bt_k = killed_monsters;
		G->mg3bt_k = G->killed_monsters;
		// mg3bt_n = mg3_slime_blobs;
		G->mg3bt_n = G->mg3_slime_blobs;
		// mg3bt_c0 = mg3_slime_children;
		G->mg3bt_c0 = G->mg3_slime_children;
		// mg3bt_c1 = mg3_slime_stuck + mg3_slime_hits;
		G->mg3bt_c1 = G->mg3_slime_stuck + G->mg3_slime_hits;
		// mg3bt_a = MG3_BT_Spawn(p, 41, 220, 0, 0);
		G->mg3bt_a = qc::MG3_BT_Spawn (Ent (p), 41.0f, 220.0f, 0.0f, 0.0f);
		// VR_Test_Check(mg3bt_a.classname == "monster_tarbaby" && mg3bt_a.mg3_slime == 2 && mg3bt_a.skin == 0 && mg3bt_a.health == 80 &&
		t0 = QCPP_SEQ (E (G->mg3bt_a)->classname, qstr::monster_tarbaby);
		if (QI (t0))
		{
			t1 = QI (E (G->mg3bt_a)->mg3_slime == 2.0f);
		}
		t0 = t0 && QF (t1);
		if (QI (t0))
		{
			t1 = QI (E (G->mg3bt_a)->skin == 0.0f);
		}
		t0 = t0 && QF (t1);
		if (QI (t0))
		{
			t1 = QI (E (G->mg3bt_a)->health == 80.0f);
		}
		t0 = t0 && QF (t1);
		if (QI (t0))
		{
			// mg3bt_a.th_pain == SUB_NullPain && total_monsters == mg3bt_t + 1, "a slime ahead: a plain spawn, two generations to come, counted");
			t1 = QI (E (G->mg3bt_a)->th_pain == G->SUB_NullPain);
		}
		t0 = t0 && QF (t1);
		if (QI (t0))
		{
			t1 = QI (G->total_monsters == (G->mg3bt_t + 1.0f));
		}
		qc::VR_Test_Check (float (t0 && QF (t1)), qstr::a_slime_ahead_a_plain_spawn);
		// mg3bt_step = 12; mg3bt_next = time + 1;
		G->mg3bt_step = 12.0f;
		G->mg3bt_next = G->time + 1.0f;
		// return;
		return;
	}
	// if(mg3bt_step == 12)
	if (G->mg3bt_step == 12.0f)
	{
		// mg3bt_a.angles_y = vectoyaw(mg3bt_a.origin - p.origin); // (its blobs thrown away from you, mostly)
		bi::vectoyaw (E (G->mg3bt_a)->origin - E (p)->origin);
		QSETF (G->mg3bt_a, fld::angles_y, 414263, F (OFS_RETURN));
		// T_Damage(mg3bt_a, p, p, 500);
		qc::T_Damage (G->mg3bt_a, Ent (p), Ent (p), 500.0f);
		// mg3bt_step = 13; mg3bt_next = time + 4;
		G->mg3bt_step = 13.0f;
		G->mg3bt_next = G->time + 4.0f;
		// return;
		return;
	}
	// if(mg3bt_step == 13)
	if (G->mg3bt_step == 13.0f)
	{
		// float blobs = mg3_slime_blobs - mg3bt_n;
		blobs = G->mg3_slime_blobs - G->mg3bt_n;
		// float kids = mg3_slime_children - mg3bt_c0;
		kids = G->mg3_slime_children - G->mg3bt_c0;
		// blobs, kids, mg3_slime_stuck - mg3bt_c1, total_monsters, total_monsters - mg3bt_t, killed_monsters - mg3bt_k));
		bi::dprint (bi::sprintf (qstr::mg3btest_slime_g_blobs_g_children,
		                         blobs,
		                         kids,
		                         G->mg3_slime_stuck - G->mg3bt_c1,
		                         G->total_monsters,
		                         G->total_monsters - G->mg3bt_t,
		                         G->killed_monsters - G->mg3bt_k));
		// VR_Test_Check(blobs >= 2 && blobs <= 3, sprintf("it blew up throwing %g blobs", blobs));
		t1 = QI (blobs <= 3.0f);
		t0 = (blobs >= 2.0f) && QF (t1);
		bi::sprintf (qstr::it_blew_up_throwing_g_blobs, blobs);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// float lost = mg3_slime_stuck + mg3_slime_hits - mg3bt_c1; // (where they land: walls and you vary with the spot)
		lost = (G->mg3_slime_stuck + G->mg3_slime_hits) - G->mg3bt_c1;
		// VR_Test_Check(kids + lost == blobs && total_monsters == mg3bt_t + 1 + kids,
		t0 = (kids + lost) == blobs;
		if (QI (t0))
		{
			t1 = QI (G->total_monsters == ((G->mg3bt_t + 1.0f) + kids));
		}
		t0 = t0 && QF (t1);
		// sprintf("each blob a child or a blast (%g children, %g blasts), each child counted once", kids, lost));
		bi::sprintf (qstr::each_blob_a_child_or_a, kids, lost);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// mg3bt_n2 = kids;
		G->mg3bt_n2 = kids;
		// mg3bt_n = mg3_slime_blobs;
		G->mg3bt_n = G->mg3_slime_blobs;
		// mg3bt_c1 = mg3_slime_stuck + mg3_slime_hits;
		G->mg3bt_c1 = G->mg3_slime_stuck + G->mg3_slime_hits;
		// float n = MG3_BT_KillSpawns(p);
		n = qc::MG3_BT_KillSpawns (Ent (p));
		// dprint(sprintf("mg3btest: the first generation killed: %g\n", n));
		bi::dprint (bi::sprintf (qstr::mg3btest_the_first_generation_killed_g, n));
		// mg3bt_step = 14; mg3bt_next = time + 4;
		G->mg3bt_step = 14.0f;
		G->mg3bt_next = G->time + 4.0f;
		// return;
		return;
	}
	// if(mg3bt_step == 14)
	if (G->mg3bt_step == 14.0f)
	{
		// float kids2 = mg3_slime_children - mg3bt_c0 - mg3bt_n2;
		kids2 = (G->mg3_slime_children - G->mg3bt_c0) - G->mg3bt_n2;
		// float blobs2 = mg3_slime_blobs - mg3bt_n;
		blobs2 = G->mg3_slime_blobs - G->mg3bt_n;
		// float lost2 = mg3_slime_stuck + mg3_slime_hits - mg3bt_c1;
		lost2 = (G->mg3_slime_stuck + G->mg3_slime_hits) - G->mg3bt_c1;
		// dprint(sprintf("mg3btest: second generation: %g blobs: %g started, %g blew up (a wall, something alive)\n", blobs2, kids2, lost2));
		bi::dprint (bi::sprintf (qstr::mg3btest_second_generation_g_blobs_g, blobs2, kids2, lost2));
		// VR_Test_Check(blobs2 >= 2 * mg3bt_n2 && blobs2 <= 3 * mg3bt_n2 && kids2 + lost2 == blobs2,
		t0 = blobs2 >= (2.0f * G->mg3bt_n2);
		if (QI (t0))
		{
			t1 = QI (blobs2 <= (3.0f * G->mg3bt_n2));
		}
		t0 = t0 && QF (t1);
		if (QI (t0))
		{
			t1 = QI ((kids2 + lost2) == blobs2);
		}
		t0 = t0 && QF (t1);
		// sprintf("the children split again: %g blobs from %g, each a spawn or a blast", blobs2, mg3bt_n2));
		bi::sprintf (qstr::the_children_split_again_g_blobs, blobs2, G->mg3bt_n2);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// MG3_BT_KillSpawns(p);
		qc::MG3_BT_KillSpawns (Ent (p));
		// mg3bt_n2 = mg3_slime_children;
		G->mg3bt_n2 = G->mg3_slime_children;
		// mg3bt_step = 15; mg3bt_next = time + 4;
		G->mg3bt_step = 15.0f;
		G->mg3bt_next = G->time + 4.0f;
		// return;
		return;
	}
	// if(mg3bt_step == 15)
	if (G->mg3bt_step == 15.0f)
	{
		// VR_Test_Check(mg3_slime_children == mg3bt_n2, "the grandchildren do not split");
		qc::VR_Test_Check (float (G->mg3_slime_children == G->mg3bt_n2), qstr::the_grandchildren_do_not_split);
		// MG3_BT_KillSpawns(p);
		qc::MG3_BT_KillSpawns (Ent (p));
		// mg3bt_step = 16; mg3bt_next = time + 1;
		G->mg3bt_step = 16.0f;
		G->mg3bt_next = G->time + 1.0f;
		// return;
		return;
	}
	// if(mg3bt_step == 16)
	if (G->mg3bt_step == 16.0f)
	{
		// float alive = 0;
		alive = 0.0f;
		// entity e = find(world, classname, "monster_tarbaby");
		e = bi::find (G->world, fld::classname, qstr::monster_tarbaby).ofs ();
		// while(e) { if(e.health > 0) alive++; e = find(e, classname, "monster_tarbaby"); }
		for (;;)
		{
			frame.loop ();
			if (!e)
				break;
			if (E (e)->health > 0.0f)
			{
				alive = alive + 1.0f;
			}
			e = bi::find (Ent (e), fld::classname, qstr::monster_tarbaby).ofs ();
		}
		// VR_Test_Check(!alive && killed_monsters - mg3bt_k == total_monsters - mg3bt_t,
		t0 = !alive;
		if (QI (t0))
		{
			t1 = QI ((G->killed_monsters - G->mg3bt_k) == (G->total_monsters - G->mg3bt_t));
		}
		t0 = t0 && QF (t1);
		// sprintf("all dead: %g killed of %g counted", killed_monsters - mg3bt_k, total_monsters - mg3bt_t));
		bi::sprintf (qstr::all_dead_g_killed_of_g, G->killed_monsters - G->mg3bt_k, G->total_monsters - G->mg3bt_t);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// p.flags = p.flags - (p.flags & FL_GODMODE);
		t0 = E (p)->flags - (float)((int)E (p)->flags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_);
		Ent (p).set (&qfields::flags, t0);
		// MG3_BT_Total();
		qc::MG3_BT_Total ();
		// return;
		return;
	}
	// };
}

// vr_mg3_bestiary_test.qc:332
void MG3_BT_MapSacrifices ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_BT_MapSacrifices);
	float used, t0;
	int t1 = I (86387); // (read before written on a path: the VM's slot)
	int p, oldself, s, nxt;
	// entity p = VR_Player();
	p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	// entity oldself = self;
	oldself = G->self.ofs ();
	// VR_Test_Begin("mg3btest");
	qc::VR_Test_Begin (qstr::mg3btest);
	// mg3bt_ctr = find(world, classname, "trigger_sacrifice_counter");
	G->mg3bt_ctr = Ent (bi::find (G->world, fld::classname, qstr::trigger_sacrifice_counter).ofs ());
	// if(!mg3bt_ctr) { dprint("mg3btest: no trigger_sacrifice_counter here (Dawn of the Machine's map8 has one)\n"); return; }
	if (!G->mg3bt_ctr)
	{
		bi::dprint (qstr::mg3btest_no_trigger_sacrifice_counter);
		return;
	}
	// VR_Test_Check(mg3bt_ctr.count == 8 && mg3bt_ctr.use == sacrifice_counter_use, sprintf("the counter %s needs %g", mg3bt_ctr.targetname, mg3bt_ctr.count));
	t0 = E (G->mg3bt_ctr)->count == 8.0f;
	if (QI (t0))
	{
		t1 = QI (E (G->mg3bt_ctr)->use == G->sacrifice_counter_use);
	}
	t0 = t0 && QF (t1);
	bi::sprintf (qstr::the_counter_s_needs_g, E (G->mg3bt_ctr)->targetname.bits (), E (G->mg3bt_ctr)->count);
	qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
	// mg3bt_n = mg3_sacrifices;
	G->mg3bt_n = G->mg3_sacrifices;
	// float used = 0;
	used = 0.0f;
	// entity s = find(world, classname, "misc_sacrifice");
	s = bi::find (G->world, fld::classname, qstr::misc_sacrifice).ofs ();
	// while(s)
	for (;;)
	{
		frame.loop ();
		if (!s)
			break;
		// entity nxt = find(s, classname, "misc_sacrifice");
		nxt = bi::find (Ent (s), fld::classname, qstr::misc_sacrifice).ofs ();
		// if(substring(s.target, 0, 10) == "sacrifice_")
		t0 = QCPP_SEQ (bi::substring (E (s)->target, 0.0f, 10.0f).id (), qstr::sacrifice);
		if (QI (t0))
		{
			// activator = p;
			G->activator = Ent (p);
			// self = s;
			G->self = Ent (s);
			// self.use();
			QCALLD (E (G->self)->use);
			// self = oldself;
			G->self = Ent (oldself);
			// used++;
			used = used + 1.0f;
		}
		// s = nxt;
		s = nxt;
	}
	// }
	// mg3_sacrifices - mg3bt_n, mg3bt_ctr.count, mg3bt_ctr.nextthink, time));
	bi::dprint (bi::sprintf (qstr::mg3btest_g_victims_used_g_gibbed,
	                         used,
	                         G->mg3_sacrifices - G->mg3bt_n,
	                         E (G->mg3bt_ctr)->count,
	                         E (G->mg3bt_ctr)->nextthink,
	                         G->time));
	// VR_Test_Check(used == 8 && mg3_sacrifices == mg3bt_n + 8, "the 8 victims gibbed");
	t0 = used == 8.0f;
	if (QI (t0))
	{
		t1 = QI (G->mg3_sacrifices == (G->mg3bt_n + 8.0f));
	}
	qc::VR_Test_Check (float (t0 && QF (t1)), qstr::the_8_victims_gibbed);
	// VR_Test_Check(mg3bt_ctr.count == 0 && mg3bt_ctr.nextthink > time, "the counter reached 0 and fired its target");
	t0 = E (G->mg3bt_ctr)->count == 0.0f;
	if (QI (t0))
	{
		t1 = QI (E (G->mg3bt_ctr)->nextthink > G->time);
	}
	qc::VR_Test_Check (float (t0 && QF (t1)), qstr::the_counter_reached_0_and_fired);
	// MG3_BT_Total();
	qc::MG3_BT_Total ();
	// };
}

// vr_mg3_bestiary_test.qc:364
float MG3_BT_LavaBalls (Ent m)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_BT_LavaBalls);
	float n;
	int b;
	// float n = 0;
	n = 0.0f;
	// entity b = find(world, classname, "lavaman_ball");
	b = bi::find (G->world, fld::classname, qstr::lavaman_ball).ofs ();
	// while(b) { if(b.owner == m) n++; b = find(b, classname, "lavaman_ball"); }
	for (;;)
	{
		frame.loop ();
		if (!b)
			break;
		if (E (b)->owner == m)
		{
			n = n + 1.0f;
		}
		b = bi::find (Ent (b), fld::classname, qstr::lavaman_ball).ofs ();
	}
	// return n;
	return n;
}

// vr_mg3_bestiary_test.qc:372
void MG3_BT_LavaStep ()
{
	QCPP_ENTERF (9306);
	float h, d1, d2, w1, w2, d3, t0;
	int t1 = I (86387); // (read before written on a path: the VM's slot)
	int p, oldself, oldact, bolt, chthon;
	glm::vec3 v0;
	// entity p = VR_Player();
	p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	// entity oldself = self, oldact = activator;
	oldself = G->self.ofs ();
	oldact = G->activator.ofs ();
	// if(mg3bt_step == 30)
	if (G->mg3bt_step == 30.0f)
	{
		// VR_Test_Begin("mg3btest");
		qc::VR_Test_Begin (qstr::mg3btest);
		// p.flags = p.flags | FL_GODMODE;
		QSETF (p, fld::flags, 414534, (float)((int)E (p)->flags | (int)G->QVR_VRBITS0_OFFHAND_RELOADING_));
		// mg3bt_t = total_monsters;
		G->mg3bt_t = G->total_monsters;
		// mg3bt_a = MG3_BT_Spawn(p, 44, 260, -60, 0);
		G->mg3bt_a = qc::MG3_BT_Spawn (Ent (p), 44.0f, 260.0f, -60.0f, 0.0f);
		// VR_Test_Check(mg3bt_a.classname == "monster_lava_man" && mg3bt_a.mg3_lavaman && mg3bt_a.model == "owned/mg3/progs/lavaman.mdl",
		t1 = QI (E (G->mg3bt_a)->mg3_lavaman);
		t0 = QCPP_SEQ (E (G->mg3bt_a)->classname, qstr::monster_lava_man) && QF (t1);
		if (QI (t0))
		{
			t1 = QI (QCPP_SEQ (E (G->mg3bt_a)->model, qstr::owned_mg3_progs_lavaman_mdl));
		}
		t0 = t0 && QF (t1);
		// sprintf("an MG3 lava man ahead (%s, %s)", mg3bt_a.classname, mg3bt_a.model));
		bi::sprintf (qstr::an_mg3_lava_man_ahead_s, E (G->mg3bt_a)->classname.bits (), E (G->mg3bt_a)->model.bits ());
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// VR_Test_Check(mg3bt_a.movetype == MOVETYPE_FLY && mg3bt_a.health == 1250 + 250 * skill && total_monsters == mg3bt_t + 1,
		t0 = E (G->mg3bt_a)->movetype == G->AID_LAVA_NAILS_;
		if (QI (t0))
		{
			t1 = QI (E (G->mg3bt_a)->health == (1250.0f + (250.0f * G->skill)));
		}
		t0 = t0 && QF (t1);
		if (QI (t0))
		{
			t1 = QI (G->total_monsters == (G->mg3bt_t + 1.0f));
		}
		t0 = t0 && QF (t1);
		// sprintf("it flies (stays at the lava's surface), %g health, counted", mg3bt_a.health));
		bi::sprintf (qstr::it_flies_stays_at_the_lava, E (G->mg3bt_a)->health);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// VR_Test_Check(mg3bt_a.use == lavaman_force_death && PositionalHead(mg3bt_a) && xHeadUp == 70, "a use kills it; its head zone");
		t0 = E (G->mg3bt_a)->use == G->lavaman_force_death;
		if (QI (t0))
		{
			F (OFS_RETURN) = qc::PositionalHead (G->mg3bt_a);
		}
		t1 = QI (G->xHeadUp == 70.0f);
		qc::VR_Test_Check (float (float (t0 && F (OFS_RETURN)) && QF (t1)), qstr::a_use_kills_it_its_head);
		// mg3bt_b = world;
		G->mg3bt_b = G->world;
		// if(VR_Pack_Rogue())
		t0 = qc::VR_Pack_Rogue () != 0.0f;
		if (QI (t0))
		{
			// self = spawn();
			G->self = Ent (bi::spawn ().ofs ());
			// makevectors('0 1 0' * p.v_angle_y);
			bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (p)->v_angle.y);
			// setorigin(self, p.origin + v_forward * 260 + v_right * 80);
			v0 = E (p)->origin + (G->v_forward * 260.0f);
			bi::setorigin (G->self, v0 + (G->v_right * 80.0f));
			// self.classname = "monster_lava_man";
			QSETI (G->self, fld::classname, 414604, qstr::monster_lava_man.id ());
			// monster_lava_man();
			qc::monster_lava_man (game::self ());
			// mg3bt_b = self;
			G->mg3bt_b = G->self;
			// self = oldself;
			G->self = Ent (oldself);
			// VR_Test_Check(!mg3bt_b.mg3_lavaman && mg3bt_b.movetype == MOVETYPE_STEP && mg3bt_b.model == "progs/lavaman.mdl" &&
			t0 = !E (G->mg3bt_b)->mg3_lavaman;
			if (QI (t0))
			{
				t1 = QI (E (G->mg3bt_b)->movetype == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
			}
			t0 = t0 && QF (t1);
			if (QI (t0))
			{
				t1 = QI (QCPP_SEQ (E (G->mg3bt_b)->model, qstr::progs_lavaman_mdl));
			}
			t0 = t0 && QF (t1);
			if (QI (t0))
			{
				// mg3bt_b.use != lavaman_force_death && !PositionalHead(mg3bt_b), "Rogue's lava man beside it: its own (walks, its model, no head zone)");
				t1 = QI (E (G->mg3bt_b)->use != G->lavaman_force_death);
			}
			t0 = t0 && QF (t1);
			if (QI (t0))
			{
				t1 = QI (!qc::PositionalHead (G->mg3bt_b));
			}
			qc::VR_Test_Check (float (t0 && QF (t1)), qstr::rogue_s_lava_man_beside_it);
			// else
			// dprint("mg3btest: no Dissolution of Eternity here: Rogue's lava man not checked\n");
		}
		else
		{
			bi::dprint (qstr::mg3btest_no_dissolution_of_eternity_here);
			// mg3bt_step = 31; mg3bt_next = time + 2.5; // (risen)
		}
		G->mg3bt_step = 31.0f;
		G->mg3bt_next = G->time + 2.5f;
		// return;
		QCPP_LEAVE ();
		return;
	}
	// if(mg3bt_step == 31)
	if (G->mg3bt_step == 31.0f)
	{
		// float h = mg3bt_a.health;
		h = E (G->mg3bt_a)->health;
		// T_Damage(mg3bt_a, p, p, 100);
		qc::T_Damage (G->mg3bt_a, Ent (p), Ent (p), 100.0f);
		// float d1 = h - mg3bt_a.health;
		d1 = h - E (G->mg3bt_a)->health;
		// VR_Test_Check(d1 == 80, sprintf("a blow: 0.8 of it (%g of 100)", d1));
		t0 = d1 == 80.0f;
		bi::sprintf (qstr::a_blow_0_8_of_it, d1);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// VR_Test_Check(mg3bt_a.count == 1 && mg3bt_a.frame == 80, sprintf("its first hit staggers it (frame %g)", mg3bt_a.frame));
		t0 = E (G->mg3bt_a)->count == 1.0f;
		if (QI (t0))
		{
			t1 = QI (E (G->mg3bt_a)->frame == 80.0f);
		}
		t0 = t0 && QF (t1);
		bi::sprintf (qstr::its_first_hit_staggers_it_frame, E (G->mg3bt_a)->frame);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// entity bolt = spawn();
		bolt = bi::spawn ().ofs ();
		// bolt.classname = "hiplaser";
		QSETI (bolt, fld::classname, 414667, qstr::hiplaser.id ());
		// h = mg3bt_a.health;
		h = E (G->mg3bt_a)->health;
		// T_Damage(mg3bt_a, bolt, p, 100);
		qc::T_Damage (G->mg3bt_a, Ent (bolt), Ent (p), 100.0f);
		// remove(bolt);
		bi::remove (Ent (bolt));
		// float d2 = h - mg3bt_a.health;
		d2 = h - E (G->mg3bt_a)->health;
		// float w1 = p.weapon, w2 = p.weapon2;
		w1 = E (p)->weapon;
		w2 = E (p)->weapon2;
		// p.weapon = p.weapon2 = WID_LIGHTNING;
		QSETF (p, fld::weapon2, 414681, 11.0f);
		QSETF (p, fld::weapon, 414683, 11.0f);
		// VR_Hit_Begin(QVR_HITKIND_SHOT, cVR_MainHand, '0 0 0', '0 0 0');
		qc::VR_Hit_Begin (G->AID_LAVA_NAILS_, G->TRUE_, glm::vec3 (0.0f, 0.0f, 0.0f), glm::vec3 (0.0f, 0.0f, 0.0f));
		// h = mg3bt_a.health;
		h = E (G->mg3bt_a)->health;
		// T_Damage(mg3bt_a, p, p, 100);
		qc::T_Damage (G->mg3bt_a, Ent (p), Ent (p), 100.0f);
		// float d3 = h - mg3bt_a.health;
		d3 = h - E (G->mg3bt_a)->health;
		// VR_Hit_End();
		qc::VR_Hit_End ();
		// p.weapon = w1; p.weapon2 = w2;
		QSETF (p, fld::weapon, 414699, w1);
		QSETF (p, fld::weapon2, 414701, w2);
		// VR_Test_Check(d2 == 100 && d3 == 100, sprintf("the laser cannon's bolt %g, the lightning gun's %g: whole", d2, d3));
		t0 = (d2 == 100.0f) && (d3 == 100.0f);
		bi::sprintf (qstr::the_laser_cannon_s_bolt_g, d2, d3);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// entity chthon = spawn();
		chthon = bi::spawn ().ofs ();
		// chthon.classname = "monster_boss";
		QSETI (chthon, fld::classname, 414715, qstr::monster_boss.id ());
		// h = mg3bt_a.health;
		h = E (G->mg3bt_a)->health;
		// T_Damage(mg3bt_a, chthon, chthon, 100);
		qc::T_Damage (G->mg3bt_a, Ent (chthon), Ent (chthon), 100.0f);
		// remove(chthon);
		bi::remove (Ent (chthon));
		// VR_Test_Check(mg3bt_a.health == h, "nothing from Chthon");
		qc::VR_Test_Check (float (E (G->mg3bt_a)->health == h), qstr::nothing_from_chthon);
		// if(mg3bt_b)
		if (G->mg3bt_b)
		{
			// h = mg3bt_b.health;
			h = E (G->mg3bt_b)->health;
			// T_Damage(mg3bt_b, p, p, 100);
			qc::T_Damage (G->mg3bt_b, Ent (p), Ent (p), 100.0f);
			// VR_Test_Check(h - mg3bt_b.health == 100, sprintf("Rogue's takes the whole blow (%g)", h - mg3bt_b.health));
			t0 = (h - E (G->mg3bt_b)->health) == 100.0f;
			bi::sprintf (qstr::rogue_s_takes_the_whole_blow, h - E (G->mg3bt_b)->health);
			qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		}
		// MG3_BT_Wake(mg3bt_a, p);
		qc::MG3_BT_Wake (G->mg3bt_a, Ent (p));
		// self = mg3bt_a;
		G->self = G->mg3bt_a;
		// self.th_missile(); // (its throws, whatever stands between: e1m1's start has walls)
		QCALLD (E (G->self)->th_missile);
		// self = oldself;
		G->self = Ent (oldself);
		// mg3bt_n = 0;
		G->mg3bt_n = 0.0f;
		// mg3bt_n2 = mg3bt_a.origin_z;
		G->mg3bt_n2 = E (G->mg3bt_a)->origin.z;
		// mg3bt_step = 32; mg3bt_next = time + 0.5;
		G->mg3bt_step = 32.0f;
		G->mg3bt_next = G->time + 0.5f;
		// return;
		QCPP_LEAVE ();
		return;
	}
	// if(mg3bt_step >= 32 && mg3bt_step < 40)
	t1 = QI (G->mg3bt_step < 40.0f);
	if ((G->mg3bt_step >= 32.0f) && QF (t1))
	{
		// mg3bt_n = max(mg3bt_n, MG3_BT_LavaBalls(mg3bt_a));
		F (OFS_RETURN) = qc::MG3_BT_LavaBalls (G->mg3bt_a);
		G->mg3bt_n = qbi::max_ (G->mg3bt_n, F (OFS_RETURN));
		// if(mg3bt_step < 39) { mg3bt_step++; mg3bt_next = time + 0.7; return; }
		if (G->mg3bt_step < 39.0f)
		{
			G->mg3bt_step = G->mg3bt_step + 1.0f;
			G->mg3bt_next = G->time + 0.699999988f;
			QCPP_LEAVE ();
			return;
		}
		// traceline(mg3bt_a.origin + '0 0 64', p.origin, FALSE, mg3bt_a);
		bi::traceline (E (G->mg3bt_a)->origin + glm::vec3 (0.0f, 0.0f, 64.0f), E (p)->origin, G->cVR_OffHand, G->mg3bt_a);
		// mg3bt_a.enemy.classname, mg3bt_a.attack_finished, time, trace_ent.classname, mg3bt_a.origin));
		bi::dprint (bi::sprintf (qstr::mg3btest_lava_man_frame_g_enemy,
		                         E (G->mg3bt_a)->frame,
		                         E (E (G->mg3bt_a)->enemy)->classname.bits (),
		                         E (G->mg3bt_a)->attack_finished,
		                         G->time,
		                         E (G->trace_ent)->classname.bits (),
		                         E (G->mg3bt_a)->origin));
		// VR_Test_Check(mg3bt_n >= 1, sprintf("awake, it throws lava balls (%g in flight at once)", mg3bt_n));
		t0 = G->mg3bt_n >= 1.0f;
		bi::sprintf (qstr::awake_it_throws_lava_balls_g, G->mg3bt_n);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// VR_Test_Check(mg3bt_a.origin_z - mg3bt_n2 > -1, sprintf("it never fell (%g)", mg3bt_a.origin_z - mg3bt_n2));
		t0 = (E (G->mg3bt_a)->origin.z - G->mg3bt_n2) > -1.0f;
		t1 = QI (E (G->mg3bt_a)->origin.z - G->mg3bt_n2);
		bi::sprintf (qstr::it_never_fell_g, t1);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// mg3bt_k = killed_monsters;
		G->mg3bt_k = G->killed_monsters;
		// activator = p;
		G->activator = Ent (p);
		// self = mg3bt_a;
		G->self = G->mg3bt_a;
		// self.use();
		QCALLD (E (G->self)->use);
		// self = oldself; activator = oldact;
		G->self = Ent (oldself);
		G->activator = Ent (oldact);
		// VR_Test_Check(mg3bt_a.health <= 0 && killed_monsters == mg3bt_k + 1, "used again: it dies, counted");
		t0 = E (G->mg3bt_a)->health <= 0.0f;
		if (QI (t0))
		{
			t1 = QI (G->killed_monsters == (G->mg3bt_k + 1.0f));
		}
		qc::VR_Test_Check (float (t0 && QF (t1)), qstr::used_again_it_dies_counted);
		// if(mg3bt_b) T_Damage(mg3bt_b, p, p, 5000);
		if (G->mg3bt_b)
		{
			qc::T_Damage (G->mg3bt_b, Ent (p), Ent (p), 5000.0f);
		}
		// mg3bt_step = 40; mg3bt_next = time + 2;
		G->mg3bt_step = 40.0f;
		G->mg3bt_next = G->time + 2.0f;
		// return;
		QCPP_LEAVE ();
		return;
	}
	// if(mg3bt_step == 40)
	if (G->mg3bt_step == 40.0f)
	{
		// VR_Test_Check(mg3bt_a.model == "" && killed_monsters == mg3bt_k + 1 + (mg3bt_b != world), "it sank and is gone, counted once");
		t0 = QCPP_SEQ (E (G->mg3bt_a)->model, qstr::empty);
		if (QI (t0))
		{
			t1 = QI (G->killed_monsters == ((G->mg3bt_k + 1.0f) + (G->mg3bt_b != G->world)));
		}
		qc::VR_Test_Check (float (t0 && QF (t1)), qstr::it_sank_and_is_gone_counted);
		// p.flags = p.flags - (p.flags & FL_GODMODE);
		t0 = E (p)->flags - (float)((int)E (p)->flags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_);
		QSETF (p, fld::flags, 414850, t0);
		// MG3_BT_Total();
		qc::MG3_BT_Total ();
		// return;
		QCPP_LEAVE ();
		return;
	}
	// };
	QCPP_LEAVE ();
	return;
}

// vr_mg3_bestiary_test.qc:478
void MG3_BT_MapLavaStep ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_BT_MapLavaStep);
	[[maybe_unused]] float dead;
	float n, waiting, risen, t0;
	int t1 = I (86387); // (read before written on a path: the VM's slot)
	int p, oldself, oldact, e, nxt;
	// entity p = VR_Player();
	p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	// entity oldself = self, oldact = activator;
	oldself = G->self.ofs ();
	oldact = G->activator.ofs ();
	// float n = 0, waiting = 0, risen = 0, dead = 0;
	n = 0.0f;
	waiting = 0.0f;
	risen = 0.0f;
	dead = 0.0f;
	// if(mg3bt_step == 50)
	if (G->mg3bt_step == 50.0f)
	{
		// VR_Test_Begin("mg3btest");
		qc::VR_Test_Begin (qstr::mg3btest);
		// p.flags = p.flags | FL_GODMODE;
		Ent (p).set (&qfields::flags, (float)((int)E (p)->flags | (int)G->QVR_VRBITS0_OFFHAND_RELOADING_));
		// e = find(world, classname, "monster_lava_man");
		e = bi::find (G->world, fld::classname, qstr::monster_lava_man).ofs ();
		// while(e)
		for (;;)
		{
			frame.loop ();
			if (!e)
				break;
			// n++;
			n = n + 1.0f;
			// if(e.mg3_lavaman && e.use == lavaman_awake && !e.takedamage && e.targetname != "") waiting++;
			t0 = E (e)->mg3_lavaman;
			t1 = QI (t0 != 0.0f);
			if (t1)
			{
				t1 = QI (E (e)->use == G->lavaman_awake);
			}
			t0 = t0 && QF (t1);
			if (QI (t0))
			{
				t1 = QI (!E (e)->takedamage);
			}
			t0 = t0 && QF (t1);
			if (QI (t0))
			{
				t1 = QI (QCPP_SNE (E (e)->targetname, qstr::empty));
			}
			if (t0 && QF (t1))
			{
				waiting = waiting + 1.0f;
			}
			// e = find(e, classname, "monster_lava_man");
			e = bi::find (Ent (e), fld::classname, qstr::monster_lava_man).ofs ();
		}
		// }
		// VR_Test_Check(n >= 1 && waiting == n, sprintf("%g lava men of MG3's, %g waiting for their trigger", n, waiting));
		t0 = (n >= 1.0f) && (waiting == n);
		bi::sprintf (qstr::g_lava_men_of_mg3_s, n, waiting);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// mg3bt_t = total_monsters;
		G->mg3bt_t = G->total_monsters;
		// mg3bt_k = killed_monsters;
		G->mg3bt_k = G->killed_monsters;
		// e = find(world, classname, "monster_lava_man");
		e = bi::find (G->world, fld::classname, qstr::monster_lava_man).ofs ();
		// while(e)
		for (;;)
		{
			frame.loop ();
			if (!e)
				break;
			// entity nxt = find(e, classname, "monster_lava_man");
			nxt = bi::find (Ent (e), fld::classname, qstr::monster_lava_man).ofs ();
			// activator = p; self = e; self.use(); self = oldself;
			G->activator = Ent (p);
			G->self = Ent (e);
			QCALLD (E (G->self)->use);
			G->self = Ent (oldself);
			// e = nxt;
			e = nxt;
		}
		// }
		// activator = oldact;
		G->activator = Ent (oldact);
		// mg3bt_step = 51; mg3bt_next = time + 2.5;
		G->mg3bt_step = 51.0f;
		G->mg3bt_next = G->time + 2.5f;
		// return;
		return;
	}
	// if(mg3bt_step == 51)
	if (G->mg3bt_step == 51.0f)
	{
		// e = find(world, classname, "monster_lava_man");
		e = bi::find (G->world, fld::classname, qstr::monster_lava_man).ofs ();
		// while(e)
		for (;;)
		{
			frame.loop ();
			if (!e)
				break;
			// n++;
			n = n + 1.0f;
			// if(e.takedamage && e.movetype == MOVETYPE_FLY && e.model == "owned/mg3/progs/lavaman.mdl" && e.use == lavaman_force_death && e.enemy == p) risen++;
			t0 = E (e)->takedamage;
			t1 = QI (t0 != 0.0f);
			if (t1)
			{
				t1 = QI (E (e)->movetype == G->AID_LAVA_NAILS_);
			}
			t0 = t0 && QF (t1);
			if (QI (t0))
			{
				t1 = QI (QCPP_SEQ (E (e)->model, qstr::owned_mg3_progs_lavaman_mdl));
			}
			t0 = t0 && QF (t1);
			if (QI (t0))
			{
				t1 = QI (E (e)->use == G->lavaman_force_death);
			}
			t0 = t0 && QF (t1);
			if (QI (t0))
			{
				t1 = QI (E (e)->enemy.ofs () == p);
			}
			if (t0 && QF (t1))
			{
				risen = risen + 1.0f;
			}
			// e = find(e, classname, "monster_lava_man");
			e = bi::find (Ent (e), fld::classname, qstr::monster_lava_man).ofs ();
		}
		// }
		// VR_Test_Check(n >= 1 && risen == n, sprintf("its trigger fired: %g of %g risen, flying, after you", risen, n));
		t0 = (n >= 1.0f) && (risen == n);
		bi::sprintf (qstr::its_trigger_fired_g_of_g, risen, n);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// e = find(world, classname, "monster_lava_man");
		e = bi::find (G->world, fld::classname, qstr::monster_lava_man).ofs ();
		// while(e)
		for (;;)
		{
			frame.loop ();
			if (!e)
				break;
			// activator = p; self = e; self.use(); self = oldself;
			G->activator = Ent (p);
			G->self = Ent (e);
			QCALLD (E (G->self)->use);
			G->self = Ent (oldself);
			// e = find(e, classname, "monster_lava_man");
			e = bi::find (Ent (e), fld::classname, qstr::monster_lava_man).ofs ();
		}
		// }
		// activator = oldact;
		G->activator = Ent (oldact);
		// VR_Test_Check(killed_monsters == mg3bt_k + n && total_monsters == mg3bt_t, sprintf("used again: all dead, counted (%g)", killed_monsters - mg3bt_k));
		t0 = (G->killed_monsters == (G->mg3bt_k + n)) && (G->total_monsters == G->mg3bt_t);
		bi::sprintf (qstr::used_again_all_dead_counted_g, G->killed_monsters - G->mg3bt_k);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// mg3bt_n = n;
		G->mg3bt_n = n;
		// mg3bt_step = 52; mg3bt_next = time + 2;
		G->mg3bt_step = 52.0f;
		G->mg3bt_next = G->time + 2.0f;
		// return;
		return;
	}
	// if(mg3bt_step == 52)
	if (G->mg3bt_step == 52.0f)
	{
		// VR_Test_Check(!find(world, classname, "monster_lava_man") && killed_monsters == mg3bt_k + mg3bt_n, "sunk, gone, counted once");
		t0 = QCPP_ENOT (bi::find (G->world, fld::classname, qstr::monster_lava_man).ofs ());
		if (QI (t0))
		{
			t1 = QI (G->killed_monsters == (G->mg3bt_k + G->mg3bt_n));
		}
		qc::VR_Test_Check (float (t0 && QF (t1)), qstr::sunk_gone_counted_once);
		// p.flags = p.flags - (p.flags & FL_GODMODE);
		t0 = E (p)->flags - (float)((int)E (p)->flags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_);
		Ent (p).set (&qfields::flags, t0);
		// MG3_BT_Total();
		qc::MG3_BT_Total ();
		// return;
		return;
	}
	// };
}

// vr_mg3_bestiary_test.qc:541
void MG3_BT_SuperShamblerStep ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_BT_SuperShamblerStep);
	float h, lost, t0;
	int t1 = I (77505); // (read before written on a path: the VM's slot)
	int p, oldself, boom;
	// entity p = VR_Player();
	p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	// entity oldself = self;
	oldself = G->self.ofs ();
	// if(mg3bt_step == 60)
	if (G->mg3bt_step == 60.0f)
	{
		// VR_Test_Begin("mg3btest");
		qc::VR_Test_Begin (qstr::mg3btest);
		// p.flags = p.flags | FL_GODMODE;
		t1 = QCPP_ADDRESS (p, fld::flags, 415049);
		QCPP_STOREP (t1, QI ((float)((int)E (p)->flags | (int)G->QVR_VRBITS0_OFFHAND_RELOADING_)));
		// mg3bt_t = total_monsters;
		G->mg3bt_t = G->total_monsters;
		// mg3bt_a = MG3_BT_Spawn(p, 45, 200, 0, 0);
		G->mg3bt_a = qc::MG3_BT_Spawn (Ent (p), 45.0f, 200.0f, 0.0f, 0.0f);
		// VR_Test_Check(mg3bt_a.classname == "monster_super_shambler" && mg3bt_a.model == "owned/mg3/progs/shambler_blood.mdl" &&
		t0 = QCPP_SEQ (E (G->mg3bt_a)->classname, qstr::monster_super_shambler);
		if (QI (t0))
		{
			t1 = QI (QCPP_SEQ (E (G->mg3bt_a)->model, qstr::owned_mg3_progs_shambler_blood_mdl));
		}
		t0 = t0 && QF (t1);
		if (QI (t0))
		{
			// mg3bt_a.health == 2000 && total_monsters == mg3bt_t + 1, sprintf("a super shambler ahead (%s, %g health), counted", mg3bt_a.model, mg3bt_a.health));
			t1 = QI (E (G->mg3bt_a)->health == 2000.0f);
		}
		t0 = t0 && QF (t1);
		if (QI (t0))
		{
			t1 = QI (G->total_monsters == (G->mg3bt_t + 1.0f));
		}
		t0 = t0 && QF (t1);
		bi::sprintf (qstr::a_super_shambler_ahead_s_g, E (G->mg3bt_a)->model.bits (), E (G->mg3bt_a)->health);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// VR_Test_Check(PositionalHead(mg3bt_a) && xHeadUp == 53 && VR_Decap_HeadModel(mg3bt_a) == "progs/h_shams.mdl", "its head zone and head gib");
		t0 = qc::PositionalHead (G->mg3bt_a);
		t1 = QI (G->xHeadUp == 53.0f);
		t0 = t0 && QF (t1);
		if (QI (t0))
		{
			t1 = QI (QCPP_SEQ (qc::VR_Decap_HeadModel (G->mg3bt_a), qstr::progs_h_shams_mdl));
		}
		qc::VR_Test_Check (float (t0 && QF (t1)), qstr::its_head_zone_and_head_gib);
		// VR_Test_Check(VR_Parry_MeleeMonster(mg3bt_a) && VR_Grapple_MonsterMass(mg3bt_a) == 800 && VR_Dummy_Available(33),
		t0 = qc::VR_Parry_MeleeMonster (G->mg3bt_a);
		t1 = QI (t0 != 0.0f);
		if (t1)
		{
			t1 = QI (qc::VR_Grapple_MonsterMass (G->mg3bt_a) == 800.0f);
		}
		t0 = t0 && QF (t1);
		if (QI (t0))
		{
			F (OFS_RETURN) = qc::VR_Dummy_Available (33.0f);
		}
		// "its blows parried, 800 kg to the grapple, the dummy's enemy 33");
		qc::VR_Test_Check (float (t0 && F (OFS_RETURN)), qstr::its_blows_parried_800_kg_to);
		// mg3bt_step = 61; mg3bt_next = time + 1; // (started: hurt by shots)
		G->mg3bt_step = 61.0f;
		G->mg3bt_next = G->time + 1.0f;
		// return;
		return;
	}
	// if(mg3bt_step == 61)
	if (G->mg3bt_step == 61.0f)
	{
		// VR_Test_Check(mg3bt_a.takedamage && canragdoll(mg3bt_a) && mg3bt_a.vr_kd_chance_h == cvarh_vr_knockdown_chance_shambler,
		t0 = E (G->mg3bt_a)->takedamage;
		t1 = QI (t0 != 0.0f);
		if (t1)
		{
			bi::canragdoll (G->mg3bt_a);
		}
		t0 = t0 && F (OFS_RETURN);
		if (QI (t0))
		{
			t1 = QI (E (G->mg3bt_a)->vr_kd_chance_h == G->cvarh_vr_knockdown_chance_shambler);
		}
		// "started; a rig, knocked down as a shambler");
		qc::VR_Test_Check (float (t0 && QF (t1)), qstr::started_a_rig_knocked_down_as);
		// entity boom = spawn();
		boom = bi::spawn ().ofs ();
		// setorigin(boom, mg3bt_a.origin);
		bi::setorigin (Ent (boom), E (G->mg3bt_a)->origin);
		// float h = mg3bt_a.health;
		h = E (G->mg3bt_a)->health;
		// T_RadiusDamage(boom, p, 100, world);
		qc::T_RadiusDamage (Ent (boom), Ent (p), 100.0f, G->world);
		// remove(boom);
		bi::remove (Ent (boom));
		// float lost = h - mg3bt_a.health;
		lost = h - E (G->mg3bt_a)->health;
		// VR_Test_Check(lost > 0 && lost <= 50, sprintf("a blast at it: half (%g of 100 at most)", lost));
		t0 = (lost > 0.0f) && (lost <= 50.0f);
		bi::sprintf (qstr::a_blast_at_it_half_g, lost);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// mg3bt_a.enemy = p;
		G->mg3bt_a.set (&qfields::enemy, Ent (p));
		// mg3bt_n = mg3_supsham_plasma;
		G->mg3bt_n = G->mg3_supsham_plasma;
		// self = mg3bt_a; supsham_smash1(); self = oldself;
		G->self = G->mg3bt_a;
		game::playFrame (G->supsham_smash1);
		G->self = Ent (oldself);
		// mg3bt_step = 62; mg3bt_next = time + 1.5;
		G->mg3bt_step = 62.0f;
		G->mg3bt_next = G->time + 1.5f;
		// return;
		return;
	}
	// if(mg3bt_step == 62)
	if (G->mg3bt_step == 62.0f)
	{
		// VR_Test_Check(mg3_supsham_plasma - mg3bt_n == 11, sprintf("its smash sprays 11 plasma balls (%g)", mg3_supsham_plasma - mg3bt_n));
		t0 = (G->mg3_supsham_plasma - G->mg3bt_n) == 11.0f;
		bi::sprintf (qstr::its_smash_sprays_11_plasma_balls, G->mg3_supsham_plasma - G->mg3bt_n);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// mg3bt_n = mg3_supsham_plasma;
		G->mg3bt_n = G->mg3_supsham_plasma;
		// self = mg3bt_a; supsham_swingl1(); self = oldself;
		G->self = G->mg3bt_a;
		game::playFrame (G->supsham_swingl1);
		G->self = Ent (oldself);
		// mg3bt_step = 63; mg3bt_next = time + 1.2;
		G->mg3bt_step = 63.0f;
		G->mg3bt_next = G->time + 1.20000005f;
		// return;
		return;
	}
	// if(mg3bt_step == 63)
	if (G->mg3bt_step == 63.0f)
	{
		// VR_Test_Check(mg3_supsham_plasma - mg3bt_n == 9, sprintf("a claw sprays 9 (%g)", mg3_supsham_plasma - mg3bt_n));
		t0 = (G->mg3_supsham_plasma - G->mg3bt_n) == 9.0f;
		bi::sprintf (qstr::a_claw_sprays_9_g, G->mg3_supsham_plasma - G->mg3bt_n);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// mg3bt_n = mg3_supsham_bolts;
		G->mg3bt_n = G->mg3_supsham_bolts;
		// self = mg3bt_a; supsham_magic_b1(); self = oldself;
		G->self = G->mg3bt_a;
		game::playFrame (G->supsham_magic_b1);
		G->self = Ent (oldself);
		// mg3bt_step = 64; mg3bt_next = time + 1.6;
		G->mg3bt_step = 64.0f;
		G->mg3bt_next = G->time + 1.60000002f;
		// return;
		return;
	}
	// if(mg3bt_step == 64)
	if (G->mg3bt_step == 64.0f)
	{
		// VR_Test_Check(mg3_supsham_bolts - mg3bt_n == 3 && !mg3bt_a.supsham_child, sprintf("its fast cast: 3 bolts (%g), its glow gone", mg3_supsham_bolts - mg3bt_n));
		t0 = (G->mg3_supsham_bolts - G->mg3bt_n) == 3.0f;
		if (QI (t0))
		{
			t1 = QI (QCPP_ENOT (E (G->mg3bt_a)->supsham_child));
		}
		t0 = t0 && QF (t1);
		t1 = QI (G->mg3_supsham_bolts - G->mg3bt_n);
		bi::sprintf (qstr::its_fast_cast_3_bolts_g, t1);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// mg3bt_k = killed_monsters;
		G->mg3bt_k = G->killed_monsters;
		// mg3bt_a.health = 10;
		G->mg3bt_a.set (&qfields::health, 10.0f);
		// T_Damage(mg3bt_a, p, p, 20); // (dies whole: not below -60)
		qc::T_Damage (G->mg3bt_a, Ent (p), Ent (p), 20.0f);
		// VR_Test_Check(mg3bt_a.health <= 0 && killed_monsters == mg3bt_k + 1, "killed, counted");
		t0 = E (G->mg3bt_a)->health <= 0.0f;
		if (QI (t0))
		{
			t1 = QI (G->killed_monsters == (G->mg3bt_k + 1.0f));
		}
		qc::VR_Test_Check (float (t0 && QF (t1)), qstr::killed_counted);
		// mg3bt_step = 65; mg3bt_next = time + 2;
		G->mg3bt_step = 65.0f;
		G->mg3bt_next = G->time + 2.0f;
		// return;
		return;
	}
	// if(mg3bt_step == 65)
	if (G->mg3bt_step == 65.0f)
	{
		// VR_Test_Check(isragdoll(mg3bt_a) && ragdolllimbs(mg3bt_a, 0) > 0, sprintf("he lies as a ragdoll (vr_ragdoll %g), his limb bits %g", cvar_hget(cvarh_vr_ragdoll),
		t0 = bi::isragdoll (G->mg3bt_a);
		t1 = QI (t0 != 0.0f);
		if (t1)
		{
			t1 = QI (bi::ragdolllimbs (G->mg3bt_a, 0.0f) > 0.0f);
		}
		t0 = t0 && QF (t1);
		t1 = QI (qbi::cvar_hget (G->cvarh_vr_ragdoll));
		bi::ragdolllimbs (G->mg3bt_a, 0.0f);
		bi::sprintf (qstr::he_lies_as_a_ragdoll_vr, t1, F (OFS_RETURN));
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// p.flags = p.flags - (p.flags & FL_GODMODE);
		t0 = E (p)->flags - (float)((int)E (p)->flags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_);
		Ent (p).set (&qfields::flags, t0);
		// MG3_BT_Total();
		qc::MG3_BT_Total ();
		// return;
		return;
	}
	// };
}

// vr_mg3_bestiary_test.qc:613
void MG3_BT_MapSuperShambler (float xPart)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_BT_MapSuperShambler);
	float t0 = F (77505); // (read before written on a path: the VM's slot)
	float t1 = F (86387); // (read before written on a path: the VM's slot)
	float relays, left;
	int p, s, r;
	// entity p = VR_Player();
	p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	// VR_Test_Begin("mg3btest");
	qc::VR_Test_Begin (qstr::mg3btest);
	// entity s = find(world, classname, "monster_super_shambler");
	s = bi::find (G->world, fld::classname, qstr::monster_super_shambler).ofs ();
	// while(s && s.health <= 0) s = find(s, classname, "monster_super_shambler");
	for (;;)
	{
		frame.loop ();
		if (s)
		{
			t0 = E (s)->health <= 0.0f;
		}
		t0 = QF (s) && t0;
		if (!QI (t0))
			break;
		s = bi::find (Ent (s), fld::classname, qstr::monster_super_shambler).ofs ();
	}
	// if(!s) { dprint("mg3btest: no living monster_super_shambler here (Dawn of the Machine's map8 has one)\n"); return; }
	if (!s)
	{
		bi::dprint (qstr::mg3btest_no_living_monster_super);
		return;
	}
	// if(xPart == 1)
	if (xPart == 1.0f)
	{
		// float relays = 0;
		relays = 0.0f;
		// entity r = find(world, targetname, s.health_target);
		r = bi::find (G->world, fld::targetname, E (s)->health_target).ofs ();
		// while(r) { if(r.classname == "trigger_health_relay") relays++; r = find(r, targetname, s.health_target); }
		for (;;)
		{
			frame.loop ();
			if (!r)
				break;
			if (QCPP_SEQ (E (r)->classname, qstr::trigger_health_relay))
			{
				relays = relays + 1.0f;
			}
			r = bi::find (Ent (r), fld::targetname, E (s)->health_target).ofs ();
		}
		// VR_Test_Check(s.model == "owned/mg3/progs/shambler_blood.mdl" && s.health == 2000 && s.max_health == 2000 && relays >= 1,
		t0 = QCPP_SEQ (E (s)->model, qstr::owned_mg3_progs_shambler_blood_mdl);
		if (QI (t0))
		{
			t1 = E (s)->health == 2000.0f;
		}
		t0 = t0 && t1;
		if (QI (t0))
		{
			t1 = E (s)->max_health == 2000.0f;
		}
		t0 = t0 && t1;
		t0 = t0 && (relays >= 1.0f);
		// sprintf("map8's super shambler (%g health, health_target %s: %g relays)", s.health, s.health_target, relays));
		bi::sprintf (qstr::map8_s_super_shambler_g_health, E (s)->health, E (s)->health_target.bits (), relays);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// s.enemy = p;
		Ent (s).set (&qfields::enemy, Ent (p));
		// T_Damage(s, p, p, 1100);
		qc::T_Damage (Ent (s), Ent (p), Ent (p), 1100.0f);
		// T_Damage(s, p, p, 1); // (its relays read its health before a blow, as upstream: the next blow fires them)
		qc::T_Damage (Ent (s), Ent (p), Ent (p), 1.0f);
		// float left = 0;
		left = 0.0f;
		// r = find(world, targetname, s.health_target);
		r = bi::find (G->world, fld::targetname, E (s)->health_target).ofs ();
		// while(r) { if(r.classname == "trigger_health_relay") left++; r = find(r, targetname, s.health_target); }
		for (;;)
		{
			frame.loop ();
			if (!r)
				break;
			if (QCPP_SEQ (E (r)->classname, qstr::trigger_health_relay))
			{
				left = left + 1.0f;
			}
			r = bi::find (Ent (r), fld::targetname, E (s)->health_target).ofs ();
		}
		// VR_Test_Check(s.health == 899 && left < relays, sprintf("hurt to %g: %g of its %g relays fired", s.health, relays - left, relays));
		t0 = (E (s)->health == 899.0f) && (left < relays);
		bi::sprintf (qstr::hurt_to_g_g_of_its, E (s)->health, relays - left, relays);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// else
		// VR_Test_Check(s.health == 899 && s.takedamage && s.model == "owned/mg3/progs/shambler_blood.mdl" && s.th_die == supsham_die,
	}
	else
	{
		t1 = E (s)->takedamage;
		t0 = (E (s)->health == 899.0f) && t1;
		if (QI (t0))
		{
			t1 = QCPP_SEQ (E (s)->model, qstr::owned_mg3_progs_shambler_blood_mdl);
		}
		t0 = t0 && t1;
		if (QI (t0))
		{
			t1 = E (s)->th_die == G->supsham_die;
		}
		t0 = t0 && t1;
		// sprintf("after the load: %g health, its model and death", s.health));
		bi::sprintf (qstr::after_the_load_g_health_its, E (s)->health);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// mg3bt_k = killed_monsters;
		G->mg3bt_k = G->killed_monsters;
		// T_Damage(s, p, p, 950);
		qc::T_Damage (Ent (s), Ent (p), Ent (p), 950.0f);
		// VR_Test_Check(s.health <= 0 && killed_monsters == mg3bt_k + 1, "killed, counted once");
		t0 = E (s)->health <= 0.0f;
		if (QI (t0))
		{
			t1 = G->killed_monsters == (G->mg3bt_k + 1.0f);
		}
		qc::VR_Test_Check (float (t0 && t1), qstr::killed_counted_once);
		// MG3_BT_Total();
	}
	qc::MG3_BT_Total ();
	// };
}

// vr_mg3_bestiary_test.qc:647
float MG3_BT_Backpacks ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_BT_Backpacks);
	float n;
	int e;
	// float n = 0;
	n = 0.0f;
	// entity e = find(world, model, "progs/backpack.mdl");
	e = bi::find (G->world, fld::model, qstr::progs_backpack_mdl).ofs ();
	// while(e) { n++; e = find(e, model, "progs/backpack.mdl"); }
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		n = n + 1.0f;
		e = bi::find (Ent (e), fld::model, qstr::progs_backpack_mdl).ofs ();
	}
	// return n;
	return n;
}

// vr_mg3_bestiary_test.qc:657
float MG3_BT_Flinches (Ent m, float n, float xDamage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_BT_Flinches);
	float flinched, t0;
	int oldself;
	// entity oldself = self;
	oldself = G->self.ofs ();
	// float flinched = 0;
	flinched = 0.0f;
	// self = m;
	G->self = m;
	// while(n > 0)
	for (;;)
	{
		frame.loop ();
		if (!(n > 0.0f))
			break;
		// self.pain_finished = 0;
		game::self ().set (&qfields::pain_finished, 0.0f);
		// self.think = SUB_Null;
		game::self ().set (&qfields::think, G->SUB_Null);
		// self.th_pain(VR_Player(), xDamage);
		t0 = E (G->self)->th_pain.bits ();
		QCALLD (QI (t0), bi::find (G->world, fld::classname, qstr::player).bits (), xDamage);
		// if(self.think != SUB_Null) flinched++;
		if (E (G->self)->think != G->SUB_Null)
		{
			flinched = flinched + 1.0f;
		}
		// n--;
		n = n + -1.0f;
	}
	// }
	// self.think = self.th_run;
	game::self ().set (&qfields::think, E (G->self)->th_run);
	// self = oldself;
	G->self = Ent (oldself);
	// return flinched;
	return flinched;
}

// vr_mg3_bestiary_test.qc:677
void MG3_BT_StockStep ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_BT_StockStep);
	float mg3, bn, sk3, packs, f1, f2, zr, dr, calls, cast, ternary_77519, ternary_77520, ternary_77526, steered, want,
	    late, speed, wiz, tries, ternary_77535, t0, t2;
	int ternary_77514 = I (77514); // (read before written on a path: the VM's slot)
	int t1 = I (86387); // (read before written on a path: the VM's slot)
	int p, oldself, g_, en, ternary, z, d, ternary_77515, s, ternary_77521, e2, h, k, newest, ball, ternary_77533,
	    ternary_77536, ternary_77537;
	// entity p = VR_Player();
	p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	// entity oldself = self;
	oldself = G->self.ofs ();
	// float mg3 = MG3_Campaign();
	mg3 = qc::MG3_Campaign ();
	// float bn = MG3_BloodyNightmare();
	bn = qc::MG3_BloodyNightmare ();
	// float sk3 = skill > 2;
	sk3 = G->skill > 2.0f;
	// if(mg3bt_step == 70)
	if (G->mg3bt_step == 70.0f)
	{
		// VR_Test_Begin("mg3btest");
		qc::VR_Test_Begin (qstr::mg3btest);
		// p.flags = p.flags | FL_GODMODE;
		Ent (p).set (&qfields::flags, (float)((int)E (p)->flags | (int)G->QVR_VRBITS0_OFFHAND_RELOADING_));
		// dprint(sprintf("mg3btest: stock monsters: campaign 5 %g, skill %g, Bloody Nightmare %g\n", mg3, skill, bn));
		bi::dprint (bi::sprintf (qstr::mg3btest_stock_monsters_campaign_5_g, mg3, G->skill, bn));
		// float packs = MG3_BT_Backpacks();
		packs = qc::MG3_BT_Backpacks ();
		// entity g = MG3_BT_Spawn(p, 0, 120, -60, 0);
		g_ = qc::MG3_BT_Spawn (Ent (p), 0.0f, 120.0f, -60.0f, 0.0f).ofs ();
		// g.ammo_shells = 5; // (as its death code gives it)
		Ent (g_).set (&qfields::ammo_shells, 5.0f);
		// self = g; DropBackpack(); self = oldself;
		G->self = Ent (g_);
		qc::DropBackpack (game::self ());
		G->self = Ent (oldself);
		// VR_Test_Check(MG3_BT_Backpacks() == packs + (!mg3), sprintf("a grunt's backpack: %g (campaign 5: none)", MG3_BT_Backpacks() - packs));
		F (OFS_RETURN) = qc::MG3_BT_Backpacks ();
		t0 = F (OFS_RETURN) == (packs + (!mg3));
		t1 = QI (qc::MG3_BT_Backpacks () - packs);
		bi::sprintf (qstr::a_grunt_s_backpack_g_campaign, t1);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// float f1 = MG3_BT_Flinches(g, 20, 1);
		f1 = qc::MG3_BT_Flinches (Ent (g_), 20.0f, 1.0f);
		// entity en = MG3_BT_Spawn(p, 8, 120, 60, 0);
		en = qc::MG3_BT_Spawn (Ent (p), 8.0f, 120.0f, 60.0f, 0.0f).ofs ();
		// float f2 = MG3_BT_Flinches(en, 20, 1);
		f2 = qc::MG3_BT_Flinches (Ent (en), 20.0f, 1.0f);
		// VR_Test_Check((mg3 && sk3) ? (f1 <= 2 && f2 <= 2) : (f1 >= 15 && f2 >= 15), sprintf("light blows: the grunt flinched %g of 20, the enforcer %g", f1, f2));
		if (mg3 && sk3)
		{
			ternary = QI ((f1 <= 2.0f) && (f2 <= 2.0f));
		}
		else
		{
			ternary = QI ((f1 >= 15.0f) && (f2 >= 15.0f));
		}
		bi::sprintf (qstr::light_blows_the_grunt_flinched_g, f1, f2);
		qc::VR_Test_Check (QF (ternary), Str (QI (F (OFS_RETURN))));
		// remove(g); remove(en);
		bi::remove (Ent (g_));
		bi::remove (Ent (en));
		// entity z = MG3_BT_Spawn(p, 2, 120, 0, 0);
		z = qc::MG3_BT_Spawn (Ent (p), 2.0f, 120.0f, 0.0f, 0.0f).ofs ();
		// entity d = MG3_BT_Spawn(p, 9, 160, 0, 0);
		d = qc::MG3_BT_Spawn (Ent (p), 9.0f, 160.0f, 0.0f, 0.0f).ofs ();
		// mg3bt_a = z; mg3bt_b = d;
		G->mg3bt_a = Ent (z);
		G->mg3bt_b = Ent (d);
		// mg3bt_step = 71; mg3bt_next = time + 1;
		G->mg3bt_step = 71.0f;
		G->mg3bt_next = G->time + 1.0f;
		// return;
		return;
	}
	// if(mg3bt_step == 71)
	if (G->mg3bt_step == 71.0f)
	{
		// mg3bt_a.pain_finished = 0; mg3bt_b.pain_finished = 0;
		G->mg3bt_a.set (&qfields::pain_finished, 0.0f);
		G->mg3bt_b.set (&qfields::pain_finished, 0.0f);
		// T_Damage(mg3bt_a, p, p, 30);
		qc::T_Damage (G->mg3bt_a, Ent (p), Ent (p), 30.0f);
		// T_Damage(mg3bt_b, p, p, 100);
		qc::T_Damage (G->mg3bt_b, Ent (p), Ent (p), 100.0f);
		// float zr = mg3bt_a.pain_finished - time, dr = mg3bt_b.pain_finished - time;
		zr = E (G->mg3bt_a)->pain_finished - G->time;
		dr = E (G->mg3bt_b)->pain_finished - G->time;
		// VR_Test_Check(sk3 ? (dr > 4.9 && (mg3 ? (zr < 4.9) : (zr > 4.9))) : TRUE,
		if (sk3 != 0.0f)
		{
			t0 = dr > 4.9000001f;
			if (QI (t0))
			{
				if (mg3 != 0.0f)
				{
					ternary_77514 = QI (zr < 4.9000001f);
				}
				else
				{
					ternary_77514 = QI (zr > 4.9000001f);
				}
			}
			ternary_77515 = QI (t0 && QF (ternary_77514));
		}
		else
		{
			ternary_77515 = QI (G->TRUE_);
			// sprintf("the nightmare pain rest: the fiend's %g s, the zombie's %g s", dr, zr));
		}
		bi::sprintf (qstr::the_nightmare_pain_rest_the_fiend, dr, zr);
		qc::VR_Test_Check (QF (ternary_77515), Str (QI (F (OFS_RETURN))));
		// remove(mg3bt_a); remove(mg3bt_b);
		bi::remove (G->mg3bt_a);
		bi::remove (G->mg3bt_b);
		// entity s = MG3_BT_Spawn(p, 3, 200, 0, 0);
		s = qc::MG3_BT_Spawn (Ent (p), 3.0f, 200.0f, 0.0f, 0.0f).ofs ();
		// self = s;
		G->self = Ent (s);
		// self.count = 0;
		game::self ().set (&qfields::count, 0.0f);
		// float calls = 0, cast = 0;
		calls = 0.0f;
		cast = 0.0f;
		// while(calls < 6 && !cast) { calls++; cast = MG3_ShamblerCasts(); }
		for (;;)
		{
			frame.loop ();
			t1 = QI (!cast);
			if (!((calls < 6.0f) && QF (t1)))
				break;
			calls = calls + 1.0f;
			cast = qc::MG3_ShamblerCasts (game::self ());
		}
		// self = oldself;
		G->self = Ent (oldself);
		// VR_Test_Check((mg3 && sk3) ? (cast && calls <= (bn ? 4 : 5) && calls >= (bn ? 3 : 4)) : (!cast),
		if (mg3 && sk3)
		{
			t0 = cast != 0.0f;
			if (QI (t0))
			{
				if (bn != 0.0f)
				{
					ternary_77519 = 4.0f;
				}
				else
				{
					ternary_77519 = 5.0f;
				}
				t0 = calls <= ternary_77519;
			}
			t0 = cast && t0;
			if (QI (t0))
			{
				if (bn != 0.0f)
				{
					ternary_77520 = 3.0f;
				}
				else
				{
					ternary_77520 = 4.0f;
				}
				t1 = QI (calls >= ternary_77520);
			}
			ternary_77521 = QI (t0 && QF (t1));
		}
		else
		{
			ternary_77521 = QI (!cast);
			// sprintf("the shambler's lightning after %g blows (cast %g)", calls, cast));
		}
		bi::sprintf (qstr::the_shambler_s_lightning_after_g, calls, cast);
		qc::VR_Test_Check (QF (ternary_77521), Str (QI (F (OFS_RETURN))));
		// remove(s);
		bi::remove (Ent (s));
		// mg3bt_a = MG3_BT_Spawn(p, 10, 300, 0, 0);
		G->mg3bt_a = qc::MG3_BT_Spawn (Ent (p), 10.0f, 300.0f, 0.0f, 0.0f);
		// mg3bt_a.enemy = p;
		G->mg3bt_a.set (&qfields::enemy, Ent (p));
		// self = mg3bt_a; ShalMissile(); self = oldself;
		G->self = G->mg3bt_a;
		qc::ShalMissile (game::self ());
		G->self = Ent (oldself);
		// mg3bt_n = mg3_bn_extra;
		G->mg3bt_n = G->mg3_bn_extra;
		// entity e2 = MG3_BT_Spawn(p, 8, 200, -80, 0);
		e2 = qc::MG3_BT_Spawn (Ent (p), 8.0f, 200.0f, -80.0f, 0.0f).ofs ();
		// e2.enemy = p;
		Ent (e2).set (&qfields::enemy, Ent (p));
		// self = e2; enforcer_fire(); self = oldself;
		G->self = Ent (e2);
		qc::enforcer_fire (game::self ());
		G->self = Ent (oldself);
		// VR_Test_Check(mg3_bn_extra - mg3bt_n == bn, sprintf("the enforcer's shot: %g more lasers", mg3_bn_extra - mg3bt_n));
		t0 = (G->mg3_bn_extra - G->mg3bt_n) == bn;
		t1 = QI (G->mg3_bn_extra - G->mg3bt_n);
		bi::sprintf (qstr::the_enforcer_s_shot_g_more, t1);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// remove(e2);
		bi::remove (Ent (e2));
		// entity h = MG3_BT_Spawn(p, 6, 200, 80, 0);
		h = qc::MG3_BT_Spawn (Ent (p), 6.0f, 200.0f, 80.0f, 0.0f).ofs ();
		// h.enemy = p;
		Ent (h).set (&qfields::enemy, Ent (p));
		// self = h; hknight_shot(0); self = oldself;
		G->self = Ent (h);
		qc::hknight_shot (0.0f);
		G->self = Ent (oldself);
		// entity k = find(world, classname, "knightspike");
		k = bi::find (G->world, fld::classname, qstr::knightspike).ofs ();
		// entity newest = world;
		newest = G->world.ofs ();
		// while(k) { if(k.owner == h) newest = k; k = find(k, classname, "knightspike"); }
		for (;;)
		{
			frame.loop ();
			if (!k)
				break;
			if (E (k)->owner.ofs () == h)
			{
				newest = k;
			}
			k = bi::find (Ent (k), fld::classname, qstr::knightspike).ofs ();
		}
		// VR_Test_Check((newest != world) && fabs(vlen(newest.velocity) - (bn ? 500 : 300)) < 1, sprintf("the death knight's spike: %g a second", vlen(newest.velocity)));
		t0 = newest != G->world.ofs ();
		if (QI (t0))
		{
			t2 = qbi::vlen (E (newest)->velocity);
			if (bn != 0.0f)
			{
				ternary_77526 = 500.0f;
			}
			else
			{
				ternary_77526 = 300.0f;
			}
			t1 = QI (qbi::fabs (t2 - ternary_77526) < 1.0f);
		}
		t0 = t0 && QF (t1);
		F (OFS_RETURN) = qbi::vlen (E (newest)->velocity);
		bi::sprintf (qstr::the_death_knight_s_spike_g, F (OFS_RETURN));
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// remove(h);
		bi::remove (Ent (h));
		// mg3bt_b = MG3_BT_Spawn(p, 4, 200, 0, 64);
		G->mg3bt_b = qc::MG3_BT_Spawn (Ent (p), 4.0f, 200.0f, 0.0f, 64.0f);
		// mg3bt_b.enemy = p;
		G->mg3bt_b.set (&qfields::enemy, Ent (p));
		// self = mg3bt_b; Wiz_StartFast(); Wiz_StartFast(); Wiz_StartFast(); self = oldself;
		G->self = G->mg3bt_b;
		qc::Wiz_StartFast (game::self ());
		qc::Wiz_StartFast (game::self ());
		qc::Wiz_StartFast (game::self ());
		G->self = Ent (oldself);
		// mg3bt_n = mg3_bn_extra;
		G->mg3bt_n = G->mg3_bn_extra;
		// mg3bt_step = 72; mg3bt_next = time + 0.6;
		G->mg3bt_step = 72.0f;
		G->mg3bt_next = G->time + 0.600000024f;
		// return;
		return;
	}
	// if(mg3bt_step == 72)
	if (G->mg3bt_step == 72.0f)
	{
		// entity ball = find(world, classname, "shal_missile");
		ball = bi::find (G->world, fld::classname, qstr::shal_missile).ofs ();
		// if(mg3)
		if (mg3 != 0.0f)
		{
			// float steered = FALSE;
			steered = 0.0f;
			// if(ball)
			if (ball)
			{
				// self = ball; ShalHome(); self = oldself;
				G->self = Ent (ball);
				qc::ShalHome (game::self ());
				G->self = Ent (oldself);
				// float want = 250;
				want = 250.0f;
				// if(skill == 3) want = 285;
				if (G->skill == 3.0f)
				{
					want = 285.0f;
				}
				// float late = ball.nextthink - time;
				late = E (ball)->nextthink - G->time;
				// float speed = vlen(ball.velocity);
				speed = qbi::vlen (E (ball)->velocity);
				// if(fabs(late - 0.1) < 0.01 && fabs(speed - want) < 1) steered = TRUE;
				t0 = qbi::fabs (late - 0.100000001f) < 0.00999999978f;
				if (QI (t0))
				{
					t1 = QI (qbi::fabs (speed - want) < 1.0f);
				}
				if (t0 && QF (t1))
				{
					steered = G->TRUE_;
				}
				// VR_Test_Check(steered, sprintf("the vore's ball steers every 0.1 s at %g (%s)", vlen(ball.velocity), ball.classname));
			}
			F (OFS_RETURN) = qbi::vlen (E (ball)->velocity);
			bi::sprintf (qstr::the_vore_s_ball_steers_every, F (OFS_RETURN), E (ball)->classname.bits ());
			qc::VR_Test_Check (steered, Str (QI (F (OFS_RETURN))));
		}
		// remove(mg3bt_a);
		bi::remove (G->mg3bt_a);
		// mg3bt_step = 73; mg3bt_next = time + 1.2;
		G->mg3bt_step = 73.0f;
		G->mg3bt_next = G->time + 1.20000005f;
		// return;
		return;
	}
	// if(mg3bt_step == 73)
	if (G->mg3bt_step == 73.0f)
	{
		// float wiz = mg3_bn_extra - mg3bt_n;
		wiz = G->mg3_bn_extra - G->mg3bt_n;
		// VR_Test_Check(bn ? (wiz >= 1) : (wiz == 0), sprintf("the scrag's six spikes brought %g more", wiz));
		if (bn != 0.0f)
		{
			ternary_77533 = QI (wiz >= 1.0f);
		}
		else
		{
			ternary_77533 = QI (wiz == 0.0f);
		}
		bi::sprintf (qstr::the_scrag_s_six_spikes_brought, wiz);
		qc::VR_Test_Check (QF (ternary_77533), Str (QI (F (OFS_RETURN))));
		// remove(mg3bt_b);
		bi::remove (G->mg3bt_b);
		// mg3bt_a = MG3_BT_Spawn(p, 1, 250, 0, 0); // (an ogre: started, then its volleys)
		G->mg3bt_a = qc::MG3_BT_Spawn (Ent (p), 1.0f, 250.0f, 0.0f, 0.0f);
		// mg3bt_step = 74; mg3bt_next = time + 1;
		G->mg3bt_step = 74.0f;
		G->mg3bt_next = G->time + 1.0f;
		// return;
		return;
	}
	// if(mg3bt_step == 74)
	if (G->mg3bt_step == 74.0f)
	{
		// mg3bt_a.enemy = p;
		G->mg3bt_a.set (&qfields::enemy, Ent (p));
		// mg3bt_n = mg3_bn_extra;
		G->mg3bt_n = G->mg3_bn_extra;
		// float tries = 0;
		tries = 0.0f;
		// self = mg3bt_a;
		G->self = G->mg3bt_a;
		// while(tries < 10 && !self.mg3_burst) { tries++; OgreFireGrenade(); MG3_OgreBurst(); }
		for (;;)
		{
			frame.loop ();
			t0 = tries < 10.0f;
			if (QI (t0))
			{
				t1 = QI (!E (G->self)->mg3_burst);
			}
			if (!(t0 && QF (t1)))
				break;
			tries = tries + 1.0f;
			qc::OgreFireGrenade (game::self ());
			qc::MG3_OgreBurst (game::self ());
		}
		// self = oldself;
		G->self = Ent (oldself);
		// mg3bt_step = 75; mg3bt_next = time + 1;
		G->mg3bt_step = 75.0f;
		G->mg3bt_next = G->time + 1.0f;
		// return;
		return;
	}
	// if(mg3bt_step == 75)
	if (G->mg3bt_step == 75.0f)
	{
		// VR_Test_Check(mg3_bn_extra - mg3bt_n == (bn ? 2 : 0), sprintf("the ogre's burst: %g more grenades", mg3_bn_extra - mg3bt_n));
		t0 = G->mg3_bn_extra - G->mg3bt_n;
		if (bn != 0.0f)
		{
			ternary_77535 = 2.0f;
		}
		else
		{
			ternary_77535 = 0.0f;
		}
		t0 = t0 == ternary_77535;
		t1 = QI (G->mg3_bn_extra - G->mg3bt_n);
		bi::sprintf (qstr::the_ogre_s_burst_g_more, t1);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// remove(mg3bt_a);
		bi::remove (G->mg3bt_a);
		// self = spawn();
		G->self = Ent (bi::spawn ().ofs ());
		// setorigin(self, p.origin + '96 0 32');
		bi::setorigin (G->self, E (p)->origin + glm::vec3 (96.0f, 0.0f, 32.0f));
		// self.classname = "monster_zombie";
		game::self ().set (&qfields::classname, qstr::monster_zombie);
		// self.spawnflags = MG3_ZOMBIE_HANGING;
		game::self ().set (&qfields::spawnflags, G->IT_LASER_CANNON_);
		// monster_zombie();
		qc::monster_zombie ();
		// mg3bt_a = self;
		G->mg3bt_a = G->self;
		// self = spawn();
		G->self = Ent (bi::spawn ().ofs ());
		// setorigin(self, p.origin + '96 64 0');
		bi::setorigin (G->self, E (p)->origin + glm::vec3 (96.0f, 64.0f, 0.0f));
		// self.classname = "monster_zombie";
		game::self ().set (&qfields::classname, qstr::monster_zombie);
		// self.spawnflags = MG3_ZOMBIE_CLOSE_THROW;
		game::self ().set (&qfields::spawnflags, G->VR_HANDGUARD_MAIN_);
		// monster_zombie();
		qc::monster_zombie ();
		// mg3bt_b = self;
		G->mg3bt_b = G->self;
		// self = oldself;
		G->self = Ent (oldself);
		// VR_Test_Check(mg3 ? (mg3bt_a.movetype == MOVETYPE_NONE && mg3bt_a.think == mg3_zombie_hang1) : (mg3bt_a.think != mg3_zombie_hang1),
		if (mg3 != 0.0f)
		{
			t0 = E (G->mg3bt_a)->movetype == G->cVR_OffHand;
			if (QI (t0))
			{
				t1 = QI (E (G->mg3bt_a)->think == G->mg3_zombie_hang1);
			}
			ternary_77536 = QI (t0 && QF (t1));
		}
		else
		{
			ternary_77536 = QI (E (G->mg3bt_a)->think != G->mg3_zombie_hang1);
			// "a zombie with spawnflag 8388608 hangs (campaign 5)");
		}
		qc::VR_Test_Check (QF (ternary_77536), qstr::a_zombie_with_spawnflag_8388608_hangs);
		// VR_Test_Check(mg3 ? (mg3bt_b.th_melee == zombie_missile && mg3bt_b.th_missile == SUB_Null) : (mg3bt_b.th_missile == zombie_missile),
		if (mg3 != 0.0f)
		{
			t0 = E (G->mg3bt_b)->th_melee == G->zombie_missile;
			if (QI (t0))
			{
				t1 = QI (E (G->mg3bt_b)->th_missile == G->SUB_Null);
			}
			ternary_77537 = QI (t0 && QF (t1));
		}
		else
		{
			ternary_77537 = QI (E (G->mg3bt_b)->th_missile == G->zombie_missile);
			// "spawnflag 128: its flesh thrown only up close (campaign 5)");
		}
		qc::VR_Test_Check (QF (ternary_77537), qstr::spawnflag_128_its_flesh_thrown_only);
		// p.flags = p.flags - (p.flags & FL_GODMODE);
		t0 = E (p)->flags - (float)((int)E (p)->flags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_);
		Ent (p).set (&qfields::flags, t0);
		// MG3_BT_Total();
		qc::MG3_BT_Total ();
		// return;
		return;
	}
	// };
}

// vr_mg3_bestiary_test.qc:824
void MG3_BestiaryTestFrame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_BestiaryTestFrame);
	float request, t0;
	int os, oo, oa, oldself, oldother, oldact;
	// if(mg3bt_step && time >= mg3bt_next)
	if (G->mg3bt_step && (G->time >= G->mg3bt_next))
	{
		// entity os = self, oo = other, oa = activator;
		os = G->self.ofs ();
		oo = G->other.ofs ();
		oa = G->activator.ofs ();
		// if(mg3bt_step < 10) MG3_BT_OrbStep();
		if (G->mg3bt_step < 10.0f)
		{
			qc::MG3_BT_OrbStep ();
			// else if(mg3bt_step < 20) MG3_BT_GhostSlimeStep();
		}
		else if (G->mg3bt_step < 20.0f)
		{
			qc::MG3_BT_GhostSlimeStep ();
			// else if(mg3bt_step >= 30 && mg3bt_step < 50) MG3_BT_LavaStep();
		}
		else if ((G->mg3bt_step >= 30.0f) && (G->mg3bt_step < 50.0f))
		{
			qc::MG3_BT_LavaStep ();
			// else if(mg3bt_step >= 50 && mg3bt_step < 60) MG3_BT_MapLavaStep();
		}
		else if ((G->mg3bt_step >= 50.0f) && (G->mg3bt_step < 60.0f))
		{
			qc::MG3_BT_MapLavaStep ();
			// else if(mg3bt_step >= 60 && mg3bt_step < 70) MG3_BT_SuperShamblerStep();
		}
		else if ((G->mg3bt_step >= 60.0f) && (G->mg3bt_step < 70.0f))
		{
			qc::MG3_BT_SuperShamblerStep ();
			// else if(mg3bt_step >= 70 && mg3bt_step < 80) MG3_BT_StockStep();
		}
		else if ((G->mg3bt_step >= 70.0f) && (G->mg3bt_step < 80.0f))
		{
			qc::MG3_BT_StockStep ();
		}
		// self = os; other = oo; activator = oa;
		G->self = Ent (os);
		G->other = Ent (oo);
		G->activator = Ent (oa);
	}
	// float request = cvar_hget(cvarh_vr_mg3_btest);
	request = qbi::cvar_hget (G->cvarh_vr_mg3_btest);
	// if(!request) return;
	if (!QI (request))
	{
		return;
	}
	// cvar_set("vr_mg3_btest", "0");
	bi::cvar_set (qstr::vr_mg3_btest, qstr::n0);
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
	// if(request == 1) MG3_BT_Report();
	switch (qcpp_case (request))
	{
		case 1:
			qc::MG3_BT_Report ();
			// else if(request == 2)
			break;
		case 2:
			// if(!MG3_Orb_Available()) dprint("mg3btest: the Dawn of the Machine data is not there (no orb)\n");
			t0 = qc::MG3_Orb_Available ();
			if (!QI (t0))
			{
				bi::dprint (qstr::mg3btest_the_dawn_of_the_machine);
				// else { mg3bt_step = 1; mg3bt_next = time; }
			}
			else
			{
				G->mg3bt_step = 1.0f;
				G->mg3bt_next = G->time;
				// else if(request == 3) { mg3bt_step = 10; mg3bt_next = time; }
			}
			break;
		case 3:
			G->mg3bt_step = 10.0f;
			G->mg3bt_next = G->time;
			// else if(request == 4) MG3_BT_MapSacrifices();
			break;
		case 4:
			qc::MG3_BT_MapSacrifices ();
			// else if(request == 6) { mg3bt_step = 50; mg3bt_next = time; }
			break;
		case 6:
			G->mg3bt_step = 50.0f;
			G->mg3bt_next = G->time;
			// else if(request == 8) MG3_BT_MapSuperShambler(1);
			break;
		case 8:
			qc::MG3_BT_MapSuperShambler (1.0f);
			// else if(request == 10) { mg3bt_step = 70; mg3bt_next = time; }
			break;
		case 10:
			G->mg3bt_step = 70.0f;
			G->mg3bt_next = G->time;
			// else if(request == 11) { serverflags = serverflags | MG3_SF_BN_ACTIVE; dprint("mg3btest: Bloody Nightmare on (serverflags 64)\n"); }
			break;
		case 11:
			G->serverflags = (float)((int)G->serverflags | (int)G->QVR_VRBITS0_OFFHAND_RELOADING_);
			bi::dprint (qstr::mg3btest_bloody_nightmare_on_serverflags);
			// else if(request == 9) MG3_BT_MapSuperShambler(2);
			break;
		case 9:
			qc::MG3_BT_MapSuperShambler (2.0f);
			// else if(request == 7) { if(MG3_SuperShambler_Available()) { mg3bt_step = 60; mg3bt_next = time; } }
			break;
		case 7:
			t0 = qc::MG3_SuperShambler_Available () != 0.0f;
			if (QI (t0))
			{
				G->mg3bt_step = 60.0f;
				G->mg3bt_next = G->time;
			}
			// else if(request == 5)
			break;
		case 5:
			// if(!MG3_LavaMan_Available()) dprint("mg3btest: the Dawn of the Machine data is not there (no lava man)\n");
			t0 = qc::MG3_LavaMan_Available ();
			if (!QI (t0))
			{
				bi::dprint (qstr::mg3btest_the_dawn_of_the_machine_2);
				// else { mg3bt_step = 30; mg3bt_next = time; }
			}
			else
			{
				G->mg3bt_step = 30.0f;
				G->mg3bt_next = G->time;
				// self = oldself; other = oldother; activator = oldact;
			}
			break;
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
void MG3_BT_Total ()
{
	float* const qg = qcvm->globals;
	qc::MG3_BT_Total ();
	QCPP_DONEG ();
}
void MG3_BT_Spawn ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::MG3_BT_Spawn (Ent (I (OFS_PARM0)), F (OFS_PARM1), F (OFS_PARM2), F (OFS_PARM3), F (OFS_PARM4)).ofs ();
}
void MG3_BT_Count ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::MG3_BT_Count (Str (I (OFS_PARM0)));
}
void MG3_BT_TargetUse ()
{
	float* const qg = qcvm->globals;
	qc::MG3_BT_TargetUse ();
	QCPP_DONEG ();
}
void MG3_BT_Target ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::MG3_BT_Target ().ofs ();
}
void MG3_BT_KillSpawns ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::MG3_BT_KillSpawns (Ent (I (OFS_PARM0)));
}
void MG3_BT_Report ()
{
	float* const qg = qcvm->globals;
	qc::MG3_BT_Report ();
	QCPP_DONEG ();
}
void MG3_BT_Wake ()
{
	float* const qg = qcvm->globals;
	qc::MG3_BT_Wake (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)));
	QCPP_DONEG ();
}
void MG3_BT_OrbStep ()
{
	float* const qg = qcvm->globals;
	qc::MG3_BT_OrbStep ();
	QCPP_DONEG ();
}
void MG3_BT_GhostSlimeStep ()
{
	float* const qg = qcvm->globals;
	qc::MG3_BT_GhostSlimeStep ();
	QCPP_DONEG ();
}
void MG3_BT_MapSacrifices ()
{
	float* const qg = qcvm->globals;
	qc::MG3_BT_MapSacrifices ();
	QCPP_DONEG ();
}
void MG3_BT_LavaBalls ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::MG3_BT_LavaBalls (Ent (I (OFS_PARM0)));
}
void MG3_BT_LavaStep ()
{
	float* const qg = qcvm->globals;
	qc::MG3_BT_LavaStep ();
	QCPP_DONEG ();
}
void MG3_BT_MapLavaStep ()
{
	float* const qg = qcvm->globals;
	qc::MG3_BT_MapLavaStep ();
	QCPP_DONEG ();
}
void MG3_BT_SuperShamblerStep ()
{
	float* const qg = qcvm->globals;
	qc::MG3_BT_SuperShamblerStep ();
	QCPP_DONEG ();
}
void MG3_BT_MapSuperShambler ()
{
	float* const qg = qcvm->globals;
	qc::MG3_BT_MapSuperShambler (F (OFS_PARM0));
	QCPP_DONEG ();
}
void MG3_BT_Backpacks ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::MG3_BT_Backpacks ();
}
void MG3_BT_Flinches ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::MG3_BT_Flinches (Ent (I (OFS_PARM0)), F (OFS_PARM1), F (OFS_PARM2));
}
void MG3_BT_StockStep ()
{
	float* const qg = qcvm->globals;
	qc::MG3_BT_StockStep ();
	QCPP_DONEG ();
}
void MG3_BestiaryTestFrame ()
{
	float* const qg = qcvm->globals;
	qc::MG3_BestiaryTestFrame ();
	QCPP_DONEG ();
}
} // namespace qct

#endif // QVR_TESTS
