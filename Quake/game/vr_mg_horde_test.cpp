// vr_mg_horde_test.cpp -- the game code of QuakeC's vr_mg_horde_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/vr_mg.h"
#include "decls/base.h"
#include "decls/combat.h"
#include "decls/items.h"
#include "decls/player.h"
#include "decls/vr.h"
#include "gview/vr_mg_horde_test.h"
#include "game_fields.h"
#include "game_ent.h"

#ifdef QVR_TESTS

namespace
{
namespace fld
{
constexpr int classname = 28;
constexpr int ammo_shells = 54;
constexpr int MGH_category = 1989;
constexpr int attack_finished = 475;
} // namespace fld
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int MGH_Report = 4743;
constexpr int MGH_Unit = 4744;
constexpr int MGH_KillWave = 4745;
constexpr int MGH_TestMonitor = 4746;
constexpr int MGH_TestFrame = 4747;
constexpr int FoundTarget = 629;
constexpr int SUB_Null = 879;
constexpr int MGH_horde_ammo_touch = 1852;
constexpr int MGH_horde_health_touch = 1853;
constexpr int MGH_horde_armor_touch = 1854;
constexpr int MGH_horde_key_touch = 1862;
constexpr int MGH_SpawnAmmo = 1863;
constexpr int MGH_powerup_touch = 1898;
constexpr int door_touch = 2385;
constexpr int enf_atk1 = 5144;
constexpr int sham_die = 5985;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm a_second_shared_key_stays_available {61628}; // "a second shared key stays available after the spend"
constexpr game::StrImm actual_keyed_physical_button_spends {61613}; // "actual keyed physical button spends shared currency once"
constexpr game::StrImm actual_powerup_grants_source_thirty {61597}; // "actual powerup grants source thirty-second effect"
constexpr game::StrImm authored_bypass_permits_occupied_spawn {61571}; // "authored bypass permits occupied spawn"
constexpr game::StrImm authored_deferred_arena_monster_joins {61618}; // "authored deferred arena monster joins live wave accounting"
constexpr game::StrImm boss {61606}; // "boss"
constexpr game::StrImm boss_uses_native_vr_shambler_constructor {61579}; // "boss uses native VR shambler constructor"
constexpr game::StrImm chance_drop_exposes_native_physical {61596}; // "chance drop exposes native physical powerup and authored ..."
constexpr game::StrImm door {55536}; // "door"
constexpr game::StrImm elite {61605}; // "elite"
constexpr game::StrImm enforcer {55673}; // "enforcer"
constexpr game::StrImm exec_mghorde_after_cfg_nl {61617}; // "exec mghorde_after.cfg\n"
constexpr game::StrImm first_hunger_rune_sets_timer_before {61598}; // "first Hunger rune sets timer before server rune bit is re..."
constexpr game::StrImm flying_squad_uses_native_vr_scrag {61577}; // "flying squad uses native VR scrag constructor"
constexpr game::StrImm fodder {61604}; // "fodder"
constexpr game::StrImm func_button {54047}; // "func_button"
constexpr game::StrImm held_button_contact_does_not_spend {61614}; // "held button contact does not spend again"
constexpr game::StrImm hunger_rune_schedules_source_ten_second {61599}; // "Hunger rune schedules source ten-second timer"
constexpr game::StrImm info_monster_start {55692}; // "info_monster_start"
constexpr game::StrImm keyed_door_spends_one_shared_key {61627}; // "keyed door spends one shared key and opens"
constexpr game::StrImm keyed_door_stays_shut_without_shared {61626}; // "keyed door stays shut without shared currency"
constexpr game::StrImm last_key_clears_shared_bit_without {61584}; // "last key clears shared bit without underflow"
constexpr game::StrImm living_player_blocks_overlapping_normal {61566}; // "living player blocks overlapping normal spawn"
constexpr game::StrImm mghordeplayer_s_client_g_health_g {61623}; // "mghordeplayer: %s client %g health %g dead %g "
constexpr game::StrImm mghordeplayers_wave_g_waiting_g_live {61622}; // "mghordeplayers: wave %g waiting %g live %g alive %g coop ..."
constexpr game::StrImm mghordesquad_wave_g_squad_g_cat {61607}; // "mghordesquad: wave %g squad %g cat %s army %g class %s\n"
constexpr game::StrImm mghordetest {61565}; // "mghordetest"
constexpr game::StrImm mghordetest_actual_authored_arena_exit {61616}; // "mghordetest: actual authored arena exit next %s\n"
constexpr game::StrImm mghordetest_actual_killed_g_wave_g {61602}; // "mghordetest: actual killed %g wave %g live %g\n"
constexpr game::StrImm mghordetest_flashlight_g_holster_clips_g {
    61563}; // "mghordetest: flashlight %g holster clips %g/%g/%g/%g/%g/%g\n"
constexpr game::StrImm mghordetest_forced_production_powerup {61631}; // "mghordetest: forced production powerup drop\n"
constexpr game::StrImm mghordetest_hands_weapons_g_g_clips {61562}; // "mghordetest: hands weapons %g/%g clips %g/%g ids %g/%g\n"
constexpr game::StrImm mghordetest_holster_ids_g_g_g {61564}; // "mghordetest: holster ids %g/%g/%g/%g/%g/%g\n"
constexpr game::StrImm mghordetest_key_collected_g_silver_g {61609}; // "mghordetest: key collected %g silver %g gold %g\n"
constexpr game::StrImm mghordetest_map_s_active_g_wave {61559}; // "mghordetest: map %s active %g wave %g waiting %g live %g\n"
constexpr game::StrImm mghordetest_no_authored_deferred_monster {61619}; // "mghordetest: no authored deferred monster in this arena\n"
constexpr game::StrImm mghordetest_no_authored_keyed_button_in {61615}; // "mghordetest: no authored keyed button in this arena\n"
constexpr game::StrImm mghordetest_no_authored_keyed_door_in {61629}; // "mghordetest: no authored keyed door in this arena\n"
constexpr game::StrImm mghordetest_owned_machine_horde_arena {61608}; // "mghordetest: owned Machine Horde arena required\n"
constexpr game::StrImm mghordetest_player_health_g_max_g {61561}; // "mghordetest: player health %g max %g hunger %g time %g sh..."
constexpr game::StrImm mghordetest_save_hunger_timer_set_nl {61620}; // "mghordetest: save Hunger timer set\n"
constexpr game::StrImm mghordetest_squads_g_g_g_keys {61560}; // "mghordetest: squads %g/%g/%g keys %g/%g spawned %g\n"
constexpr game::StrImm mghordetest_team_wiped_alive_g_nl {61625}; // "mghordetest: team wiped, alive %g\n"
constexpr game::StrImm mghordetest_wave_monitor_off_nl {61630}; // "mghordetest: wave monitor off\n"
constexpr game::StrImm mghordetest_wave_monitor_on_nl {61621}; // "mghordetest: wave monitor on\n"
constexpr game::StrImm mghordewave_wave_g_skill_g_players {61603}; // "mghordewave: wave %g skill %g players %g army %g squads %..."
constexpr game::StrImm monster_enforcer {53646}; // "monster_enforcer"
constexpr game::StrImm monster_shambler {53630}; // "monster_shambler"
constexpr game::StrImm monster_wizard {53633}; // "monster_wizard"
constexpr game::StrImm monster_zombie {53635}; // "monster_zombie"
constexpr game::StrImm n0 {53525}; // "0"
constexpr game::StrImm native_horde_revival_restores_live {61610}; // "native Horde revival restores live player"
constexpr game::StrImm native_spawns_count_once_each {61581}; // "native spawns count once each"
constexpr game::StrImm other {55226}; // "other"
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm ranged_squad_uses_native_vr_enforcer {61580}; // "ranged squad uses native VR enforcer constructor"
constexpr game::StrImm rejected_healing_does_not_reset_hunger {61601}; // "rejected healing does not reset Hunger timer"
constexpr game::StrImm revival_preserves_hand_instance_ids_and {61611}; // "revival preserves hand instance IDs and magazines"
constexpr game::StrImm revival_preserves_independent_holster {61612}; // "revival preserves independent holster instance IDs"
constexpr game::StrImm shambler {55683}; // "shambler"
constexpr game::StrImm shared_ammo_awards_reserve_and_schedules {
    61589}; // "shared ammo awards reserve and schedules source 20-second..."
constexpr game::StrImm shared_ammo_preserves_both_hand_weapons {61590}; // "shared ammo preserves both hand weapons and IDs"
constexpr game::StrImm silver_g_gold_g_frags_g {61624}; // "silver %g gold %g frags %g ids %g/%g\n"
constexpr game::StrImm spawned_ammunition_has_physical_vr_box {61588}; // "spawned ammunition has physical VR box interface"
constexpr game::StrImm spawned_scrag_targets_living_player {61578}; // "spawned scrag targets living player"
constexpr game::StrImm spending_retains_last_available_key_bit {61583}; // "spending retains last available key bit"
constexpr game::StrImm successful_healing_resets_hunger_timer {61600}; // "successful healing resets Hunger timer"
constexpr game::StrImm target_toggles_spawn_disabled {61572}; // "target toggles spawn disabled"
constexpr game::StrImm target_toggles_spawn_enabled {61573}; // "target toggles spawn enabled"
constexpr game::StrImm trigger_changelevel {55380}; // "trigger_changelevel"
constexpr game::StrImm two_shared_silver_currency_pickups {61582}; // "two shared silver currency pickups"
constexpr game::StrImm vertical_separation_permits_spawn {61570}; // "vertical separation permits spawn"
constexpr game::StrImm vr_mg_horde_test {52679}; // "vr_mg_horde_test"
constexpr game::StrImm wave_reward_exposes_physical_health_or {
    61594}; // "wave reward exposes physical health or wearable armor pickup"
constexpr game::StrImm wave_reward_heals_or_grants_source {61595}; // "wave reward heals or grants source armor and frees spawn"
constexpr game::StrImm wizard {55676}; // "wizard"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// vr_mg_horde_test.qc:3
void MGH_Report ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MGH_Report);
	int p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	// dprint(sprintf("mghordetest: map %s active %g wave %g waiting %g live %g\n",mapname,MGH_Active(),MGH_horde_ent.wave,MGH_horde_ent.wait,MGH_HordeGetMonstersAlive
	float t0 = qc::MGH_Active ();
	float t90 = qc::MGH_HordeGetMonstersAlive ();
	bi::dprint (bi::sprintf (qstr::mghordetest_map_s_active_g_wave,
	                         G->mapname,
	                         t0,
	                         E (G->MGH_horde_ent)->wave,
	                         E (G->MGH_horde_ent)->wait,
	                         t90));
	// dprint(sprintf("mghordetest: squads %g/%g/%g keys %g/%g spawned %g\n",MGH_horde_ent.fodder,MGH_horde_ent.elites,MGH_horde_ent.bosses,MGH_keys_silver,MGH_keys_go
	bi::dprint (bi::sprintf (qstr::mghordetest_squads_g_g_g_keys,
	                         E (G->MGH_horde_ent)->fodder,
	                         E (G->MGH_horde_ent)->elites,
	                         E (G->MGH_horde_ent)->bosses,
	                         G->MGH_keys_silver,
	                         G->MGH_keys_gold,
	                         G->MGH_key_spawned));
	// dprint(sprintf("mghordetest: player health %g max %g hunger %g time %g shells %g armor %g\n",p.health,p.max_health,p.MGH_hunger_time,time,p.ammo_shells,p.armorv
	bi::dprint (bi::sprintf (qstr::mghordetest_player_health_g_max_g,
	                         E (p)->health,
	                         E (p)->max_health,
	                         E (p)->MGH_hunger_time,
	                         G->time,
	                         E (p)->ammo_shells,
	                         E (p)->armorvalue));
	// dprint(sprintf("mghordetest: hands weapons %g/%g clips %g/%g ids %g/%g\n",p.weapon,p.weapon2,p.weaponinst.wi_clip,p.weaponinst2.wi_clip,p.weaponinst.wi_uid,p.we
	bi::dprint (bi::sprintf (qstr::mghordetest_hands_weapons_g_g_clips,
	                         E (p)->weapon,
	                         E (p)->weapon2,
	                         E (E (p)->weaponinst)->wi_clip,
	                         E (E (p)->weaponinst2)->wi_clip,
	                         E (E (p)->weaponinst)->wi_uid,
	                         E (E (p)->weaponinst2)->wi_uid));
	// dprint(sprintf("mghordetest: flashlight %g holster clips %g/%g/%g/%g/%g/%g\n",p.vr_flashlight_state,p.holsterweaponinst0.wi_clip,p.holsterweaponinst1.wi_clip,p.
	bi::dprint (bi::sprintf (qstr::mghordetest_flashlight_g_holster_clips_g,
	                         E (p)->vr_flashlight_state,
	                         E (E (p)->holsterweaponinst0)->wi_clip,
	                         E (E (p)->holsterweaponinst1)->wi_clip,
	                         E (E (p)->holsterweaponinst2)->wi_clip,
	                         E (E (p)->holsterweaponinst3)->wi_clip,
	                         E (E (p)->holsterweaponinst4)->wi_clip,
	                         E (E (p)->holsterweaponinst5)->wi_clip));
	// dprint(sprintf("mghordetest: holster ids %g/%g/%g/%g/%g/%g\n",p.holsterweaponinst0.wi_uid,p.holsterweaponinst1.wi_uid,p.holsterweaponinst2.wi_uid,p.holsterweapo
	bi::dprint (bi::sprintf (qstr::mghordetest_holster_ids_g_g_g,
	                         E (E (p)->holsterweaponinst0)->wi_uid,
	                         E (E (p)->holsterweaponinst1)->wi_uid,
	                         E (E (p)->holsterweaponinst2)->wi_uid,
	                         E (E (p)->holsterweaponinst3)->wi_uid,
	                         E (E (p)->holsterweaponinst4)->wi_uid,
	                         E (E (p)->holsterweaponinst5)->wi_uid));
}

// vr_mg_horde_test.qc:13
void MGH_Unit ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MGH_Unit);
	float t1;
	int caller = G->self.ofs ();
	int p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	int manager = G->MGH_horde_ent.ofs ();
	qc::VR_Test_Begin (qstr::mghordetest);
	Ent (manager).set (&qfields::nextthink, 0.0f);
	Ent (manager).set (&qfields::think, game::Fn (fnum::SUB_Null));
	glm::vec3 pos = E (p)->origin;
	float savedflags = G->serverflags;
	int point = bi::spawn ().ofs ();
	G->self = Ent (point);
	Ent (point).set (&qfields::classname, qstr::info_monster_start);
	bi::setorigin (Ent (point), E (p)->origin);
	qc::info_monster_start (game::self ());
	qc::VR_Test_Check (qc::MGH_CheckBlockedSpawn (Ent (point)), qstr::living_player_blocks_overlapping_normal);
	bi::setorigin (Ent (point), E (p)->origin + glm::vec3 (0.0f, 0.0f, 1024.0f));
	qc::VR_Test_Check (float (!qc::MGH_CheckBlockedSpawn (Ent (point))), qstr::vertical_separation_permits_spawn);
	Ent (point).set (&qfields::spawnflags, 2.0f);
	bi::setorigin (Ent (point), E (p)->origin);
	qc::VR_Test_Check (float (!qc::MGH_CheckBlockedSpawn (Ent (point))), qstr::authored_bypass_permits_occupied_spawn);
	// point.spawnflags=0; MGH_monster_start_use(); VR_Test_Check(point.spawnflags & 1,"target toggles spawn disabled"); MGH_monster_start_use(); VR_Test_Check(!(point
	Ent (point).set (&qfields::spawnflags, 0.0f);
	qc::MGH_monster_start_use (game::self ());
	qc::VR_Test_Check ((float)((int)E (point)->spawnflags & (int)1.0f), qstr::target_toggles_spawn_disabled);
	qc::MGH_monster_start_use (game::self ());
	qc::VR_Test_Check (float (!(float)((int)E (point)->spawnflags & (int)1.0f)), qstr::target_toggles_spawn_enabled);
	bi::remove (Ent (point));
	float before = G->total_monsters;
	G->self = Ent (manager);
	int m = qc::MGH_SpawnMonster (qstr::wizard, E (p)->origin + glm::vec3 (256.0f, 0.0f, 160.0f), glm::vec3 (0.0f, 0.0f, 0.0f))
	            .ofs ();
	G->self = Ent (m);
	qc::MGH_MonsterStart ();
	qc::VR_Test_Check (float (QCPP_SEQ (E (m)->classname, qstr::monster_wizard) &&
	                          (float)((int)E (m)->flags & (int)qk::FL_FLY) && (E (m)->max_health == 80.0f)),
	                   qstr::flying_squad_uses_native_vr_scrag);
	qc::VR_Test_Check (float ((E (m)->enemy.ofs () == p) && (E (m)->think == game::Fn (fnum::FoundTarget))),
	                   qstr::spawned_scrag_targets_living_player);
	bi::remove (Ent (m));
	G->self = Ent (manager);
	m = qc::MGH_SpawnMonster (qstr::shambler, E (p)->origin + glm::vec3 (256.0f, 0.0f, 0.0f), glm::vec3 (0.0f, 0.0f, 0.0f))
	        .ofs ();
	G->self = Ent (m);
	qc::MGH_MonsterStart ();
	qc::VR_Test_Check (float (QCPP_SEQ (E (m)->classname, qstr::monster_shambler) && (E (m)->max_health == 600.0f) &&
	                          (E (m)->th_die == game::Fn (fnum::sham_die))),
	                   qstr::boss_uses_native_vr_shambler_constructor);
	bi::remove (Ent (m));
	G->self = Ent (manager);
	m = qc::MGH_SpawnMonster (qstr::enforcer, E (p)->origin + glm::vec3 (256.0f, 0.0f, 0.0f), glm::vec3 (0.0f, 0.0f, 0.0f))
	        .ofs ();
	G->self = Ent (m);
	qc::MGH_MonsterStart ();
	qc::VR_Test_Check (float (QCPP_SEQ (E (m)->classname, qstr::monster_enforcer) && (E (m)->max_health == 80.0f) &&
	                          (E (m)->th_missile == game::Fn (fnum::enf_atk1))),
	                   qstr::ranged_squad_uses_native_vr_enforcer);
	bi::remove (Ent (m));
	qc::VR_Test_Check (float (G->total_monsters == (before + 3.0f)), qstr::native_spawns_count_once_each);
	G->MGH_keys_silver = 0.0f;
	G->MGH_keys_gold = 0.0f;
	qc::MGH_horde_key_give (qk::IT_KEY1);
	qc::MGH_horde_key_give (qk::IT_KEY1);
	qc::VR_Test_Check (float ((G->MGH_keys_silver == 2.0f) && qc::VR_ItemUtil_EntHasItem (Ent (p), qk::IID_KEY1)),
	                   qstr::two_shared_silver_currency_pickups);
	qc::MGH_horde_key_spend (qk::IT_KEY1);
	qc::VR_Test_Check (float ((G->MGH_keys_silver == 1.0f) && qc::VR_ItemUtil_EntHasItem (Ent (p), qk::IID_KEY1)),
	                   qstr::spending_retains_last_available_key_bit);
	qc::MGH_horde_key_spend (qk::IT_KEY1);
	qc::MGH_horde_key_spend (qk::IT_KEY1);
	int t0 = QI (G->MGH_keys_silver == 0.0f);
	if (t0)
	{
		t1 = !qc::VR_ItemUtil_EntHasItem (Ent (p), qk::IID_KEY1);
	}
	qc::VR_Test_Check (float (QF (t0) && t1), qstr::last_key_clears_shared_bit_without);
	int sp = bi::spawn ().ofs ();
	G->self = Ent (sp);
	bi::setorigin (Ent (sp), E (p)->origin + glm::vec3 (64.0f, 0.0f, 0.0f));
	qc::MGH_SpawnAmmo ();
	int item = bi::nextent (G->world).ofs ();
	while (frame.turn ())
	{
		if (item)
		{
			t0 = QI (E (item)->MGH_pickup_spawn.ofs () != sp);
		}
		t0 = QI (QF (item) && QF (t0));
		if (!t0)
			break;
		item = bi::nextent (Ent (item)).ofs ();
	}
	float w = E (p)->weapon;
	float w2 = E (p)->weapon2;
	float id = E (E (p)->weaponinst)->wi_uid;
	float id2 = E (E (p)->weaponinst2)->wi_uid;
	Ent (p).set (&qfields::ammo_cells, 0.0f);
	Ent (p).set (&qfields::ammo_rockets, 0.0f);
	Ent (p).set (&qfields::ammo_nails, 0.0f);
	t0 = QCPP_ADDRESS (p, fld::ammo_shells, 347057);
	QCPP_STOREP (t0, I (616));
	if (item)
	{
		t0 = QI (E (item)->carry_use == game::Fn (fnum::MGH_horde_ammo_touch));
	}
	qc::VR_Test_Check (float (QF (item) && QF (t0) && (float)((int)E (item)->flags & (int)qk::FL_FORCEGRABBABLE)),
	                   qstr::spawned_ammunition_has_physical_vr_box);
	G->self = Ent (item);
	G->other = Ent (p);
	QCALLD (E (item)->carry_use);
	// VR_Test_Check(p.ammo_shells+p.ammo_nails+p.ammo_rockets+p.ammo_cells>0 && sp.think==MGH_SpawnAmmo && sp.nextthink==time+20,"shared ammo awards reserve and sched
	qc::VR_Test_Check (float (((((E (p)->ammo_shells + E (p)->ammo_nails) + E (p)->ammo_rockets) + E (p)->ammo_cells) > 0.0f) &&
	                          (E (sp)->think == game::Fn (fnum::MGH_SpawnAmmo)) && (E (sp)->nextthink == (G->time + 20.0f))),
	                   qstr::shared_ammo_awards_reserve_and_schedules);
	// VR_Test_Check(p.weapon==w && p.weapon2==w2 && p.weaponinst.wi_uid==id && p.weaponinst2.wi_uid==id2,"shared ammo preserves both hand weapons and IDs"); remove(sp
	t0 = QI ((E (p)->weapon == w) && (E (p)->weapon2 == w2) && (E (E (p)->weaponinst)->wi_uid == id));
	if (t0)
	{
		t1 = E (E (p)->weaponinst2)->wi_uid == id2;
	}
	qc::VR_Test_Check (float (QF (t0) && t1), qstr::shared_ammo_preserves_both_hand_weapons);
	bi::remove (Ent (sp));
	int rewardspawn = bi::spawn ().ofs ();
	bi::setorigin (Ent (rewardspawn), E (p)->origin + glm::vec3 (64.0f, 64.0f, 0.0f));
	G->self = Ent (rewardspawn);
	qc::MGH_SpawnItem ();
	int reward = bi::nextent (G->world).ofs ();
	while (frame.turn ())
	{
		if (reward)
		{
			t0 = QI (E (reward)->MGH_pickup_spawn.ofs () != rewardspawn);
		}
		t0 = QI (QF (reward) && QF (t0));
		if (!t0)
			break;
		reward = bi::nextent (Ent (reward)).ofs ();
	}
	// VR_Test_Check(reward && (reward.carry_use==MGH_horde_health_touch || reward.carry_use==MGH_horde_armor_touch || reward.handtouch==MGH_horde_armor_touch),"wave r
	if (reward)
	{
		t0 = QI ((E (reward)->carry_use == game::Fn (fnum::MGH_horde_health_touch)) ||
		         (E (reward)->carry_use == game::Fn (fnum::MGH_horde_armor_touch)) ||
		         (E (reward)->handtouch == game::Fn (fnum::MGH_horde_armor_touch)));
	}
	qc::VR_Test_Check (float (QF (reward) && QF (t0)), qstr::wave_reward_exposes_physical_health_or);
	Ent (p).set (&qfields::health, 10.0f);
	Ent (p).set (&qfields::armorvalue, 0.0f);
	G->self = Ent (reward);
	G->other = Ent (p);
	if (E (reward)->carry_use)
	{
		QCALLD (E (reward)->carry_use);
	}
	else
	{
		QCALLD (E (reward)->handtouch);
	}
	t0 = QI (!E (rewardspawn)->wait);
	if (t0)
	{
		t1 = (E (p)->health > 10.0f) || (E (p)->armorvalue == 100.0f);
	}
	qc::VR_Test_Check (float (QF (t0) && t1), qstr::wave_reward_heals_or_grants_source);
	bi::remove (Ent (rewardspawn));
	G->self = Ent (manager);
	G->MGH_powerup_chance = 1.0f;
	qc::MGH_horde_spawn_powerup ();
	int power = bi::nextent (G->world).ofs ();
	while (frame.turn ())
	{
		if (power)
		{
			t0 = QI (!E (power)->MGH_powerup_expire);
		}
		t0 = QI (QF (power) && QF (t0));
		if (!t0)
			break;
		power = bi::nextent (Ent (power)).ofs ();
	}
	// VR_Test_Check(power && power.vr_pickup_obj==QVR_PICKUPOBJ_HOLSTER && power.carry_use==MGH_powerup_touch,"chance drop exposes native physical powerup and authore
	if (power)
	{
		t0 = QI (E (power)->vr_pickup_obj == qk::QVR_PICKUPOBJ_HOLSTER);
	}
	qc::VR_Test_Check (float (QF (power) && QF (t0) && (E (power)->carry_use == game::Fn (fnum::MGH_powerup_touch))),
	                   qstr::chance_drop_exposes_native_physical);
	G->self = Ent (power);
	G->other = Ent (p);
	qc::MGH_powerup_touch ();
	qc::VR_Test_Check (float ((E (p)->super_damage_finished == (G->time + 30.0f)) ||
	                          (E (p)->invincible_finished == (G->time + 30.0f))),
	                   qstr::actual_powerup_grants_source_thirty);
	int runetest = bi::spawn ().ofs ();
	G->self = Ent (runetest);
	Ent (runetest).set (&qfields::spawnflags, 2.0f);
	G->serverflags = savedflags - (float)((int)savedflags & (int)2.0f);
	Ent (p).set (&qfields::MGH_hunger_time, 0.0f);
	qc::MGH_RuneHunger (game::self ());
	qc::VR_Test_Check (float (E (p)->MGH_hunger_time == (G->time + 10.0f)), qstr::first_hunger_rune_sets_timer_before);
	bi::remove (Ent (runetest));
	G->serverflags = (float)((int)G->serverflags | (int)2.0f);
	Ent (p).set (&qfields::health, 40.0f);
	G->other = Ent (p);
	qc::MGH_ResetHunger (Ent (p));
	qc::VR_Test_Check (float (E (p)->MGH_hunger_time == (G->time + 10.0f)), qstr::hunger_rune_schedules_source_ten_second);
	Ent (p).set (&qfields::MGH_hunger_time, 0.0f);
	qc::T_Heal (Ent (p), 5.0f, 0.0f);
	qc::VR_Test_Check (float ((E (p)->MGH_hunger_time == (G->time + 10.0f)) && (E (p)->health == 45.0f)),
	                   qstr::successful_healing_resets_hunger_timer);
	Ent (p).set (&qfields::health, E (p)->max_health);
	Ent (p).set (&qfields::MGH_hunger_time, 123.0f);
	qc::T_Heal (Ent (p), 5.0f, 0.0f);
	qc::VR_Test_Check (float (E (p)->MGH_hunger_time == 123.0f), qstr::rejected_healing_does_not_reset_hunger);
	G->serverflags = savedflags;
	bi::setorigin (Ent (p), pos);
	G->self = Ent (caller);
	qc::VR_Test_Verdict ();
}

// vr_mg_horde_test.qc:76
void MGH_KillWave ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MGH_KillWave);
	int t1 = I (86274); // (read before written on a path: the VM's slot)
	// entity p=VR_Player(),e=find(world,MGH_category,MGH_CATEGORY_MONSTER);
	int p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	int e = bi::find (G->world, fld::MGH_category, Str (G->MGH_CATEGORY_MONSTER_)).ofs ();
	// float count=0; while(e) { entity next=find(e,MGH_category,MGH_CATEGORY_MONSTER); if(e.health>0 && e.classname!="monster_zombie") { e.health=0; Killed(e,p); coun
	float count = 0.0f;
	while (frame.turn () && e)
	{
		int next = bi::find (Ent (e), fld::MGH_category, Str (G->MGH_CATEGORY_MONSTER_)).ofs ();
		float t0 = E (e)->health > 0.0f;
		if (QI (t0))
		{
			t1 = QI (QCPP_SNE (E (e)->classname, qstr::monster_zombie));
		}
		if (t0 && QF (t1))
		{
			Ent (e).set (&qfields::health, 0.0f);
			qc::Killed (Ent (e), Ent (p));
			count = count + 1.0f;
		}
		e = next;
	}
	float t90 = qc::MGH_HordeGetMonstersAlive ();
	bi::dprint (bi::sprintf (qstr::mghordetest_actual_killed_g_wave_g, count, E (G->MGH_horde_ent)->wave, t90));
}

// vr_mg_horde_test.qc:85
void MGH_TestMonitor ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MGH_TestMonitor);
	int manager = G->MGH_horde_ent.ofs ();
	if (!manager)
	{
		return;
	}
	if (E (manager)->wave != G->MGH_test_wave)
	{
		G->MGH_test_wave = E (manager)->wave;
		// dprint(sprintf("mghordewave: wave %g skill %g players %g army %g squads %g/%g/%g\n",manager.wave,skill,MGH_HordeGetPlayersAlive(),manager.army,manager.fodder,ma
		float t90 = qc::MGH_HordeGetPlayersAlive ();
		bi::dprint (bi::sprintf (qstr::mghordewave_wave_g_skill_g_players,
		                         E (manager)->wave,
		                         G->skill,
		                         t90,
		                         E (manager)->army,
		                         E (manager)->fodder,
		                         E (manager)->elites,
		                         E (manager)->bosses));
	}
	int cat = qstr::other.id ();
	if (E (manager)->fodder < G->MGH_test_fodder)
	{
		cat = qstr::fodder.id ();
	}
	else if (E (manager)->elites < G->MGH_test_elites)
	{
		cat = qstr::elite.id ();
	}
	else if (E (manager)->bosses < G->MGH_test_bosses)
	{
		cat = qstr::boss.id ();
	}
	// float fresh=FALSE; entity e=find(world,MGH_category,MGH_CATEGORY_MONSTER);
	float fresh = 0.0f;
	int e = bi::find (G->world, fld::MGH_category, Str (G->MGH_CATEGORY_MONSTER_)).ofs ();
	while (frame.turn () && e)
	{
		if (!QI (E (e)->MGH_test_seen))
		{
			if (!QI (fresh))
			{
				fresh = 1.0f;
				G->MGH_test_squad = G->MGH_test_squad + 1.0f;
			}
			Ent (e).set (&qfields::MGH_test_seen, 1.0f);
			bi::dprint (bi::sprintf (qstr::mghordesquad_wave_g_squad_g_cat,
			                         E (manager)->wave,
			                         G->MGH_test_squad,
			                         cat,
			                         E (manager)->army,
			                         E (e)->classname.bits ()));
		}
		// e=find(e,MGH_category,MGH_CATEGORY_MONSTER);
		e = bi::find (Ent (e), fld::MGH_category, Str (G->MGH_CATEGORY_MONSTER_)).ofs ();
	}
	G->MGH_test_fodder = E (manager)->fodder;
	G->MGH_test_elites = E (manager)->elites;
	G->MGH_test_bosses = E (manager)->bosses;
}

// vr_mg_horde_test.qc:104
void MGH_TestFrame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MGH_TestFrame);
	float request, mainid, offid, clip, offclip, h0, h5, keybit, expected, ternary, ternary_77517, ternary_77518,
	    silver, keybit_77530, ternary_77531, ternary_77532, t0;
	int t1 = I (86274); // (read before written on a path: the VM's slot)
	int t2 = I (86275); // (read before written on a path: the VM's slot)
	int caller, prevother, prevact, key, p, p_77505, p_77512, button, p_77519, exit, p_77521, m, p_77523, seen, pl,
	    victim, p_77527, door, p_77533;
	if (G->MGH_test_monitor != 0.0f)
	{
		qc::MGH_TestMonitor ();
	}
	request = qbi::cvar_hget (G->cvarh_vr_mg_horde_test);
	if (!QI (request))
	{
		return;
	}
	bi::cvar_set (qstr::vr_mg_horde_test, qstr::n0);
	caller = G->self.ofs ();
	prevother = G->other.ofs ();
	prevact = G->activator.ofs ();
	if (request == 2.0f)
	{
		qc::MGH_Report ();
	}
	else
	{
		t0 = qc::MGH_Active ();
		if (!QI (t0))
		{
			bi::dprint (qstr::mghordetest_owned_machine_horde_arena);
		}
		else if (request == 1.0f)
		{
			qc::MGH_Unit ();
		}
		else if (request == 3.0f)
		{
			qc::MGH_KillWave ();
		}
		else if (request == 4.0f)
		{
			G->self = G->MGH_horde_ent;
			game::self ().set (&qfields::wave, 2.0f);
			game::self ().set (&qfields::wait, 1.0f);
			game::self ().set (&qfields::bosses, 0.0f);
			game::self ().set (&qfields::elites, 0.0f);
			game::self ().set (&qfields::fodder, 0.0f);
			qc::MGH_Countdown ();
		}
		else if (request == 5.0f)
		{
			// entity key=nextent(world),p=VR_Player(); while(key) { if(key.touch==MGH_horde_key_touch || key.carry_use==MGH_horde_key_touch) { self=key; other=p; MGH_horde_ke
			key = bi::nextent (G->world).ofs ();
			p = bi::find (G->world, fld::classname, qstr::player).ofs ();
			for (;;)
			{
				frame.loop ();
				if (!key)
					break;
				t0 = E (key)->touch == game::Fn (fnum::MGH_horde_key_touch);
				if (!QI (t0))
				{
					t1 = QI (E (key)->carry_use == game::Fn (fnum::MGH_horde_key_touch));
				}
				if (t0 || QF (t1))
				{
					G->self = Ent (key);
					G->other = Ent (p);
					qc::MGH_horde_key_touch (game::self ());
					break;
				}
				key = bi::nextent (Ent (key)).ofs ();
			}
			bi::dprint (bi::sprintf (qstr::mghordetest_key_collected_g_silver_g,
			                         float (!QCPP_ENOT (key)),
			                         G->MGH_keys_silver,
			                         G->MGH_keys_gold));
		}
		else if (request == 6.0f)
		{
			p_77505 = bi::find (G->world, fld::classname, qstr::player).ofs ();
			G->self = Ent (p_77505);
			mainid = E (E (p_77505)->weaponinst)->wi_uid;
			offid = E (E (p_77505)->weaponinst2)->wi_uid;
			clip = E (E (p_77505)->weaponinst)->wi_clip;
			offclip = E (E (p_77505)->weaponinst2)->wi_clip;
			h0 = E (E (p_77505)->holsterweaponinst0)->wi_uid;
			h5 = E (E (p_77505)->holsterweaponinst5)->wi_uid;
			Ent (p_77505).set (&qfields::health, 0.0f);
			qc::PlayerDie ();
			G->self = G->MGH_horde_ent;
			t0 = qc::MGH_HordeGetMonstersAlive () == 0.0f;
			if (QI (t0))
			{
				game::self ().set (&qfields::wave, 1.0f);
				game::self ().set (&qfields::wait, 0.0f);
				qc::MGH_Wavecheck ();
			}
			else
			{
				qc::MGH_RespawnAllPlayers ();
			}
			G->self = Ent (p_77505);
			t1 = QI (E (p_77505)->max_health);
			t0 = E (p_77505)->health == QF (t1);
			if (QI (t0))
			{
				t1 = QI (E (p_77505)->deadflag == qk::DEAD_NO);
			}
			qc::VR_Test_Check (float (t0 && QF (t1)), qstr::native_horde_revival_restores_live);
			// VR_Test_Check(p.weaponinst.wi_uid==mainid && p.weaponinst2.wi_uid==offid && p.weaponinst.wi_clip==clip && p.weaponinst2.wi_clip==offclip,"revival preserves hand
			t0 = E (E (p_77505)->weaponinst)->wi_uid == mainid;
			if (QI (t0))
			{
				t1 = QI (E (E (p_77505)->weaponinst2)->wi_uid == offid);
			}
			t0 = t0 && QF (t1);
			if (QI (t0))
			{
				t1 = QI (E (E (p_77505)->weaponinst)->wi_clip == clip);
			}
			t0 = t0 && QF (t1);
			if (QI (t0))
			{
				t1 = QI (E (E (p_77505)->weaponinst2)->wi_clip == offclip);
			}
			qc::VR_Test_Check (float (t0 && QF (t1)), qstr::revival_preserves_hand_instance_ids_and);
			t0 = E (E (p_77505)->holsterweaponinst0)->wi_uid == h0;
			if (QI (t0))
			{
				t1 = QI (E (E (p_77505)->holsterweaponinst5)->wi_uid == h5);
			}
			qc::VR_Test_Check (float (t0 && QF (t1)), qstr::revival_preserves_independent_holster);
			qc::MGH_Report ();
		}
		else
		{
			t0 = request == 8.0f;
			if (QI (t0))
			{
				p_77512 = bi::find (G->world, fld::classname, qstr::player).ofs ();
				button = bi::find (G->world, fld::classname, qstr::func_button).ofs ();
				for (;;)
				{
					frame.loop ();
					if (button)
					{
						t0 = !E (button)->items;
					}
					t0 = QF (button) && t0;
					if (!QI (t0))
						break;
					button = bi::find (Ent (button), fld::classname, qstr::func_button).ofs ();
				}
				if (button)
				{
					keybit = E (button)->items;
					if (keybit == qk::IT_KEY1)
					{
						ternary = G->MGH_keys_silver;
					}
					else
					{
						ternary = G->MGH_keys_gold;
					}
					expected = ternary;
					qc::MGH_horde_key_give (keybit);
					G->self = Ent (button);
					G->other = Ent (p_77512);
					G->activator = Ent (p_77512);
					qc::button_touch ();
					if (keybit == qk::IT_KEY1)
					{
						ternary_77517 = G->MGH_keys_silver;
					}
					else
					{
						ternary_77517 = G->MGH_keys_gold;
					}
					qc::VR_Test_Check (float (ternary_77517 == expected), qstr::actual_keyed_physical_button_spends);
					qc::button_touch ();
					if (keybit == qk::IT_KEY1)
					{
						ternary_77518 = G->MGH_keys_silver;
					}
					else
					{
						ternary_77518 = G->MGH_keys_gold;
					}
					qc::VR_Test_Check (float (ternary_77518 == expected), qstr::held_button_contact_does_not_spend);
				}
				else
				{
					bi::dprint (qstr::mghordetest_no_authored_keyed_button_in);
				}
			}
			else if (request == 11.0f)
			{
				p_77519 = bi::find (G->world, fld::classname, qstr::player).ofs ();
				exit = bi::find (G->world, fld::classname, qstr::trigger_changelevel).ofs ();
				if (exit)
				{
					G->self = Ent (exit);
					G->activator = Ent (p_77519);
					G->other = Ent (p_77519);
					qc::changelevel_touch ();
					bi::dprint (bi::sprintf (qstr::mghordetest_actual_authored_arena_exit, G->nextmap));
				}
			}
			else if (request == 12.0f)
			{
				if (G->intermission_running != 0.0f)
				{
					qc::ExitIntermission ();
					bi::localcmd (qstr::exec_mghorde_after_cfg_nl);
				}
			}
			else
			{
				t0 = request == 10.0f;
				if (QI (t0))
				{
					p_77521 = bi::find (G->world, fld::classname, qstr::player).ofs ();
					m = bi::nextent (G->world).ofs ();
					for (;;)
					{
						frame.loop ();
						if (m)
						{
							t0 = !E (m)->MG_deferred;
						}
						t0 = QF (m) && t0;
						if (!QI (t0))
							break;
						m = bi::nextent (Ent (m)).ofs ();
					}
					if (m)
					{
						G->self = Ent (m);
						G->activator = Ent (p_77521);
						qc::MG_MonsterActivate (game::self ());
						qc::MG_MonsterRunStart ();
						// VR_Test_Check(m.MGH_category==MGH_CATEGORY_MONSTER && m.health>0,"authored deferred arena monster joins live wave accounting");
						t0 = QCPP_SEQ (E (m)->MGH_category, G->MGH_CATEGORY_MONSTER_);
						if (QI (t0))
						{
							t1 = QI (E (m)->health > 0.0f);
						}
						qc::VR_Test_Check (float (t0 && QF (t1)), qstr::authored_deferred_arena_monster_joins);
					}
					else
					{
						bi::dprint (qstr::mghordetest_no_authored_deferred_monster);
					}
				}
				else if (request == 9.0f)
				{
					p_77523 = bi::find (G->world, fld::classname, qstr::player).ofs ();
					Ent (p_77523).set (&qfields::MGH_hunger_time, G->time + 10.0f);
					G->serverflags = (float)((int)G->serverflags | (int)2.0f);
					bi::dprint (qstr::mghordetest_save_hunger_timer_set_nl);
				}
				else if (request == 13.0f)
				{
					G->MGH_test_monitor = 1.0f;
					G->MGH_test_wave = -1.0f;
					G->MGH_test_bosses = 0.0f;
					G->MGH_test_elites = 0.0f;
					G->MGH_test_fodder = 0.0f;
					// entity seen=find(world,MGH_category,MGH_CATEGORY_MONSTER); while(seen) { seen.MGH_test_seen=TRUE; seen=find(seen,MGH_category,MGH_CATEGORY_MONSTER); }
					seen = bi::find (G->world, fld::MGH_category, Str (G->MGH_CATEGORY_MONSTER_)).ofs ();
					for (;;)
					{
						frame.loop ();
						if (!seen)
							break;
						Ent (seen).set (&qfields::MGH_test_seen, 1.0f);
						seen = bi::find (Ent (seen), fld::MGH_category, Str (G->MGH_CATEGORY_MONSTER_)).ofs ();
					}
					bi::dprint (qstr::mghordetest_wave_monitor_on_nl);
				}
				else
				{
					if (request == 15.0f)
					{
						// dprint(sprintf("mghordeplayers: wave %g waiting %g live %g alive %g coop %g keys %g/%g\n",MGH_horde_ent.wave,MGH_horde_ent.wait,MGH_HordeGetMonstersAlive(),MGH_
						t0 = qc::MGH_HordeGetMonstersAlive ();
						F (OFS_RETURN) = qc::MGH_HordeGetPlayersAlive ();
						bi::dprint (bi::sprintf (qstr::mghordeplayers_wave_g_waiting_g_live,
						                         E (G->MGH_horde_ent)->wave,
						                         E (G->MGH_horde_ent)->wait,
						                         t0,
						                         F (OFS_RETURN),
						                         G->coop,
						                         G->MGH_keys_silver,
						                         G->MGH_keys_gold));
						pl = bi::find (G->world, fld::classname, qstr::player).ofs ();
						for (;;)
						{
							frame.loop ();
							if (!pl)
								goto s347920;
							bi::dprint (bi::sprintf (qstr::mghordeplayer_s_client_g_health_g,
							                         E (pl)->netname.bits (),
							                         float (!(!(float)((int)E (pl)->flags & (int)qk::FL_CLIENT))),
							                         E (pl)->health,
							                         E (pl)->deadflag));
							// dprint(sprintf("silver %g gold %g frags %g ids %g/%g\n",VR_ItemUtil_EntHasItem(pl,IID_KEY1),VR_ItemUtil_EntHasItem(pl,IID_KEY2),pl.frags,pl.weaponinst.wi_uid,pl
							t0 = qc::VR_ItemUtil_EntHasItem (Ent (pl), qk::IID_KEY1);
							F (OFS_RETURN) = qc::VR_ItemUtil_EntHasItem (Ent (pl), qk::IID_KEY2);
							bi::dprint (bi::sprintf (qstr::silver_g_gold_g_frags_g,
							                         t0,
							                         F (OFS_RETURN),
							                         E (pl)->frags,
							                         E (E (pl)->weaponinst)->wi_uid,
							                         E (E (pl)->weaponinst2)->wi_uid));
							pl = bi::find (Ent (pl), fld::classname, qstr::player).ofs ();
						}
					}
					if (request == 17.0f)
					{
						victim = bi::find (G->world, fld::classname, qstr::player).ofs ();
						for (;;)
						{
							frame.loop ();
							if (!victim)
								break;
							t0 = E (victim)->health > 0.0f;
							if (QI (t0))
							{
								t1 = QI ((float)((int)E (victim)->flags & (int)qk::FL_CLIENT));
							}
							if (t0 && QF (t1))
							{
								G->self = Ent (victim);
								game::self ().set (&qfields::health, 0.0f);
								qc::PlayerDie ();
							}
							victim = bi::find (Ent (victim), fld::classname, qstr::player).ofs ();
						}
						bi::dprint (bi::sprintf (qstr::mghordetest_team_wiped_alive_g_nl, qc::MGH_HordeGetPlayersAlive ()));
					}
					else
					{
						t0 = request == 18.0f;
						if (QI (t0))
						{
							p_77527 = bi::find (G->world, fld::classname, qstr::player).ofs ();
							door = bi::find (G->world, fld::classname, qstr::door).ofs ();
							for (;;)
							{
								frame.loop ();
								if (door)
								{
									t0 = E (door)->touch == game::Fn (fnum::door_touch);
									if (QI (t0))
									{
										t1 = QI (E (door)->vr_itemId == qk::IID_KEY1);
										if (!t1)
										{
											t2 = QI (E (door)->vr_itemId == qk::IID_KEY2);
										}
										t1 = QI (QF (t1) || QF (t2));
									}
									t0 = !(t0 && QF (t1));
								}
								t0 = QF (door) && t0;
								if (!QI (t0))
									break;
								door = bi::find (Ent (door), fld::classname, qstr::door).ofs ();
							}
							if (door)
							{
								qc::VR_Test_Begin (qstr::mghordetest);
								silver = E (door)->vr_itemId == qk::IID_KEY1;
								if (silver != 0.0f)
								{
									ternary_77531 = qk::IT_KEY1;
								}
								else
								{
									ternary_77531 = qk::IT_KEY2;
								}
								keybit_77530 = ternary_77531;
								G->MGH_keys_gold = 0.0f;
								G->MGH_keys_silver = 0.0f;
								qc::MGH_horde_key_remove_all (qk::IT_KEY1);
								qc::MGH_horde_key_remove_all (qk::IT_KEY2);
								G->self = Ent (door);
								G->activator = Ent (p_77527);
								G->other = Ent (p_77527);
								t1 = QCPP_ADDRESS (E (door)->owner, fld::attack_finished, 347849);
								QCPP_STOREP (t1, I (616));
								qc::door_touch ();
								t0 = E (door)->touch == game::Fn (fnum::door_touch);
								if (QI (t0))
								{
									t1 = QI (E (E (door)->owner)->state == qk::STATE_BOTTOM);
								}
								qc::VR_Test_Check (float (t0 && QF (t1)), qstr::keyed_door_stays_shut_without_shared);
								qc::MGH_horde_key_give (keybit_77530);
								qc::MGH_horde_key_give (keybit_77530);
								t1 = QCPP_ADDRESS (E (door)->owner, fld::attack_finished, 347866);
								QCPP_STOREP (t1, I (616));
								qc::door_touch ();
								if (silver != 0.0f)
								{
									ternary_77532 = G->MGH_keys_silver;
								}
								else
								{
									ternary_77532 = G->MGH_keys_gold;
								}
								t0 = ternary_77532 == 1.0f;
								if (QI (t0))
								{
									t1 = QI (E (door)->touch == game::Fn (fnum::SUB_Null));
								}
								t0 = t0 && QF (t1);
								if (QI (t0))
								{
									t1 = QI (E (E (door)->owner)->state == qk::STATE_UP);
								}
								qc::VR_Test_Check (float (t0 && QF (t1)), qstr::keyed_door_spends_one_shared_key);
								qc::VR_Test_Check (qc::VR_ItemUtil_EntHasItem (Ent (p_77527), E (door)->vr_itemId),
								                   qstr::a_second_shared_key_stays_available);
								qc::VR_Test_Verdict ();
							}
							else
							{
								bi::dprint (qstr::mghordetest_no_authored_keyed_door_in);
							}
						}
						else
						{
							switch (qcpp_case (request))
							{
								case 16:
									bi::localcmd (qstr::exec_mghorde_after_cfg_nl);
									break;
								case 14:
									G->MGH_test_monitor = 0.0f;
									bi::dprint (qstr::mghordetest_wave_monitor_off_nl);
									break;
								case 7:
									p_77533 = bi::find (G->world, fld::classname, qstr::player).ofs ();
									G->self = Ent (p_77533);
									G->MGH_powerup_chance = 1.0f;
									qc::MGH_horde_spawn_powerup ();
									bi::dprint (qstr::mghordetest_forced_production_powerup);
									break;
							}
						}
					}
				}
			}
		}
	}
s347920:
	G->self = Ent (caller);
	G->other = Ent (prevother);
	G->activator = Ent (prevact);
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).

#endif // QVR_TESTS
