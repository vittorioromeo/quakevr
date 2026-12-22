// vr_mg_horde.cpp -- the game code of QuakeC's vr_mg_horde.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/vr_mg.h"
#include "decls/base.h"
#include "decls/combat.h"
#include "decls/frikbot.h"
#include "decls/honey.h"
#include "decls/items.h"
#include "decls/vr.h"
#include "decls/vr_arena.h"
#include "decls/vr_carry.h"
#include "decls/vr_run.h"
#include "decls/weapons.h"
#include "gview/vr_mg_horde.h"
#include "game_fields.h"
#include "game_ent.h"
#include "vr_to.h"
#include "vr_radiuslist.h"

namespace
{
namespace g
{
constexpr int MGH_SQUADS_ = 10743;
constexpr int MGH_WAVES_ = 10924;
} // namespace g
namespace fld
{
constexpr int classname = 28;
constexpr int MGH_category = 1989;
constexpr int nextthink = 46;
constexpr int wave = 2001;
constexpr int targetname = 91;
constexpr int alpha = 662;
constexpr int MGH_expiring = 1996;
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int MGH_HordeGetPlayersAlive = 1837;
constexpr int MGH_HordeGetMonstersAlive = 1838;
constexpr int MGH_HordeFindTarget = 1839;
constexpr int MGH_monster_start_use = 1840;
constexpr int info_monster_start = 1841;
constexpr int info_monster_start_ranged = 1842;
constexpr int info_monster_start_flying = 1843;
constexpr int info_monster_start_boss = 1844;
constexpr int info_horde_ammo = 1845;
constexpr int info_horde_item = 1846;
constexpr int info_horde_key = 1847;
constexpr int MGH_PrecacheMonsters = 1848;
constexpr int MGH_SpawnMonster = 1850;
constexpr int MGH_MonsterStart = 1851;
constexpr int MGH_horde_ammo_touch = 1852;
constexpr int MGH_horde_health_touch = 1853;
constexpr int MGH_horde_armor_touch = 1854;
constexpr int MGH_horde_print_keys = 1855;
constexpr int MGH_horde_set_keys = 1856;
constexpr int MGH_horde_key_set_all = 1857;
constexpr int MGH_horde_key_give_all = 1858;
constexpr int MGH_horde_key_remove_all = 1859;
constexpr int MGH_horde_key_give = 1860;
constexpr int MGH_horde_key_spend = 1861;
constexpr int MGH_horde_key_touch = 1862;
constexpr int MGH_SpawnAmmo = 1863;
constexpr int MGH_SpawnItem = 1864;
constexpr int MGH_SpawnKey = 1865;
constexpr int MGH_SpawnGoldKey = 1866;
constexpr int MGH_SpawnSilverKey = 1867;
constexpr int MGH_GetKey = 1868;
constexpr int MGH_SpawnSquad2 = 1869;
constexpr int MGH_WaveRow = 1870;
constexpr int MGH_HordeFindSpawnpoint = 1871;
constexpr int MGH_SpawnWave2 = 1872;
constexpr int MGH_SpawnWavePrep = 1873;
constexpr int MGH_Countdown4 = 1874;
constexpr int MGH_Countdown3 = 1875;
constexpr int MGH_Countdown2 = 1876;
constexpr int MGH_Countdown = 1877;
constexpr int MGH_RespawnAllPlayers = 1878;
constexpr int MGH_Wavecheck = 1879;
constexpr int MGH_SetHorde = 1880;
constexpr int horde_manager = 1881;
constexpr int MGH_PowerupFade = 1882;
constexpr int MGH_horde_powerup_think = 1883;
constexpr int MGH_horde_spawn_powerup = 1884;
constexpr int MGH_remote_wavecheck = 1885;
constexpr int MGH_CheckBlockedSpawn = 1886;
constexpr int MGH_Active = 1887;
constexpr int MGH_CenterprintAll = 1888;
constexpr int MGH_SilentFog = 1889;
constexpr int MGH_PlacePickup = 1890;
constexpr int MGH_Revive = 1891;
constexpr int MGH_DeathThink = 1892;
constexpr int MGH_ResetHunger = 1893;
constexpr int MGH_RuneHunger = 1894;
constexpr int MGH_Kill = 1895;
constexpr int MGH_PowerupFrame = 1896;
constexpr int MGH_SelectSpawn = 1897;
constexpr int MGH_powerup_touch = 1898;
constexpr int MGH_MarkMonster = 1899;
constexpr int MGH_NextArena = 1900;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm bf_nl {53897}; // "bf\n"
constexpr game::StrImm bounds_check_failed_0_g_g {76598}; // "bounds check failed (0 <= %g < %g is false)\n"
constexpr game::StrImm check_monsters_killed_as_any_other {55715}; // "check monsters killed as any other wave\n"
constexpr game::StrImm check_monsters_killed_as_boss_wave {55714}; // "check monsters killed as boss wave\n"
constexpr game::StrImm checking_kills {55710}; // "checking kills: "
constexpr game::StrImm demon {55685}; // "demon"
constexpr game::StrImm demon_ddeath_wav {55572}; // "demon/ddeath.wav"
constexpr game::StrImm demon_dhit2_wav {55573}; // "demon/dhit2.wav"
constexpr game::StrImm demon_djump_wav {55574}; // "demon/djump.wav"
constexpr game::StrImm demon_dpain1_wav {55575}; // "demon/dpain1.wav"
constexpr game::StrImm demon_idle1_wav {55576}; // "demon/idle1.wav"
constexpr game::StrImm demon_sight2_wav {53632}; // "demon/sight2.wav"
constexpr game::StrImm didn_t_find_key_with_matching {55661}; // "didn't find key with matching spawnflag. Return last: "
constexpr game::StrImm dog_dattack1_wav {55568}; // "dog/dattack1.wav"
constexpr game::StrImm dog_ddeath_wav {55569}; // "dog/ddeath.wav"
constexpr game::StrImm dog_dpain1_wav {55570}; // "dog/dpain1.wav"
constexpr game::StrImm dog_dsight_wav {53637}; // "dog/dsight.wav"
constexpr game::StrImm dog_idle_wav {55571}; // "dog/idle.wav"
constexpr game::StrImm double_demon {55684}; // "double demon"
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm enforcer_death1_wav {55588}; // "enforcer/death1.wav"
constexpr game::StrImm enforcer_enfire_wav {55589}; // "enforcer/enfire.wav"
constexpr game::StrImm enforcer_enfstop_wav {55590}; // "enforcer/enfstop.wav"
constexpr game::StrImm enforcer_idle1_wav {55591}; // "enforcer/idle1.wav"
constexpr game::StrImm enforcer_pain1_wav {55592}; // "enforcer/pain1.wav"
constexpr game::StrImm enforcer_pain2_wav {55593}; // "enforcer/pain2.wav"
constexpr game::StrImm enforcer_sight1_wav {53647}; // "enforcer/sight1.wav"
constexpr game::StrImm enforcer_sight2_wav {53648}; // "enforcer/sight2.wav"
constexpr game::StrImm enforcer_sight3_wav {53649}; // "enforcer/sight3.wav"
constexpr game::StrImm enforcer_sight4_wav {53650}; // "enforcer/sight4.wav"
constexpr game::StrImm error_no_info_horde_key_nl {55660}; // "ERROR: No info_horde_key!\n"
constexpr game::StrImm error_should_not_spawn_boss_squad {55700}; // "ERROR: should not spawn boss squad in army wave\n"
constexpr game::StrImm error_unrecognized_squad_name_nl {55687}; // "ERROR: unrecognized squad name!\n"
constexpr game::StrImm gold_keys_nl {55630}; // " gold keys\n"
constexpr game::StrImm hknight_attack1_wav {55561}; // "hknight/attack1.wav"
constexpr game::StrImm hknight_death1_wav {55562}; // "hknight/death1.wav"
constexpr game::StrImm hknight_grunt_wav {55567}; // "hknight/grunt.wav"
constexpr game::StrImm hknight_hit_wav {55564}; // "hknight/hit.wav"
constexpr game::StrImm hknight_idle_wav {55566}; // "hknight/idle.wav"
constexpr game::StrImm hknight_pain1_wav {55563}; // "hknight/pain1.wav"
constexpr game::StrImm hknight_sight1_wav {53639}; // "hknight/sight1.wav"
constexpr game::StrImm hknight_slash1_wav {55565}; // "hknight/slash1.wav"
constexpr game::StrImm horde_event {55719}; // "horde_event"
constexpr game::StrImm horde_g {55732}; // "horde%g"
constexpr game::StrImm horde_kill_streak_g_nl {55731}; // "Horde kill streak: %g\n"
constexpr game::StrImm horde_manager {55655}; // "horde_manager"
constexpr game::StrImm horde_nyom_wav {55625}; // "horde/nyom.wav"
constexpr game::StrImm hordefindspawnpoint_found_0_valid_spawns {55693}; // "HordeFindSpawnPoint: FOUND 0 Valid spawns\n"
constexpr game::StrImm hordefindspawnpoint_found_0_valid_spawns_2 {
    55694}; // "HordeFindSpawnPoint: FOUND 0 Valid spawns after recheck\n"
constexpr game::StrImm info_horde_item {55705}; // "info_horde_item"
constexpr game::StrImm info_horde_key {55659}; // "info_horde_key"
constexpr game::StrImm info_monster_start {55692}; // "info_monster_start"
constexpr game::StrImm info_monster_start_boss {55689}; // "info_monster_start_boss"
constexpr game::StrImm info_monster_start_flying {55690}; // "info_monster_start_flying"
constexpr game::StrImm info_monster_start_ranged {55691}; // "info_monster_start_ranged"
constexpr game::StrImm info_player_coop {55342}; // "info_player_coop"
constexpr game::StrImm intermission_running {55726}; // " intermission running."
constexpr game::StrImm item_armor1 {51088}; // "item_armor1"
constexpr game::StrImm item_armor2 {51089}; // "item_armor2"
constexpr game::StrImm item_armorinv {51090}; // "item_armorInv"
constexpr game::StrImm item_artifact_invulnerability {53997}; // "item_artifact_invulnerability"
constexpr game::StrImm item_artifact_super_damage {54001}; // "item_artifact_super_damage"
constexpr game::StrImm item_cells {51087}; // "item_cells"
constexpr game::StrImm item_health {54263}; // "item_health"
constexpr game::StrImm item_rockets {51083}; // "item_rockets"
constexpr game::StrImm item_shells {51081}; // "item_shells"
constexpr game::StrImm item_spikes {51082}; // "item_spikes"
constexpr game::StrImm items_armor1_wav {53900}; // "items/armor1.wav"
constexpr game::StrImm items_damage2_wav {54017}; // "items/damage2.wav"
constexpr game::StrImm items_damage3_wav {53834}; // "items/damage3.wav"
constexpr game::StrImm items_damage_wav {54016}; // "items/damage.wav"
constexpr game::StrImm items_health1_wav {53894}; // "items/health1.wav"
constexpr game::StrImm items_protect2_wav {54004}; // "items/protect2.wav"
constexpr game::StrImm items_protect3_wav {53769}; // "items/protect3.wav"
constexpr game::StrImm items_protect_wav {54003}; // "items/protect.wav"
constexpr game::StrImm items_r_item1_wav {53884}; // "items/r_item1.wav"
constexpr game::StrImm key_shouldn_t_trigger_next_wave {55632}; // "key shouldn't trigger next wave!\n"
constexpr game::StrImm key_triggers_next_wave_nl {55631}; // "key triggers next wave\n"
constexpr game::StrImm knight_idle_wav {55559}; // "knight/idle.wav"
constexpr game::StrImm knight_kdeath_wav {55557}; // "knight/kdeath.wav"
constexpr game::StrImm knight_khurt_wav {55558}; // "knight/khurt.wav"
constexpr game::StrImm knight_ksight_wav {53629}; // "knight/ksight.wav"
constexpr game::StrImm knight_sword1_wav {54513}; // "knight/sword1.wav"
constexpr game::StrImm knight_sword2_wav {54237}; // "knight/sword2.wav"
constexpr game::StrImm maps_b_batt0_bsp {53963}; // "maps/b_batt0.bsp"
constexpr game::StrImm maps_b_batt1_bsp {53962}; // "maps/b_batt1.bsp"
constexpr game::StrImm maps_b_bh10_bsp {53883}; // "maps/b_bh10.bsp"
constexpr game::StrImm maps_b_bh25_bsp {53893}; // "maps/b_bh25.bsp"
constexpr game::StrImm maps_b_nail0_bsp {53954}; // "maps/b_nail0.bsp"
constexpr game::StrImm maps_b_nail1_bsp {53955}; // "maps/b_nail1.bsp"
constexpr game::StrImm maps_b_rock0_bsp {53958}; // "maps/b_rock0.bsp"
constexpr game::StrImm maps_b_rock1_bsp {53959}; // "maps/b_rock1.bsp"
constexpr game::StrImm maps_b_shell0_bsp {53949}; // "maps/b_shell0.bsp"
constexpr game::StrImm maps_b_shell1_bsp {53950}; // "maps/b_shell1.bsp"
constexpr game::StrImm maps_s_bsp {55733}; // "maps/%s.bsp"
constexpr game::StrImm misc_basekey_wav {53969}; // "misc/basekey.wav"
constexpr game::StrImm misc_medkey_wav {53967}; // "misc/medkey.wav"
constexpr game::StrImm misc_runekey_wav {53968}; // "misc/runekey.wav"
constexpr game::StrImm misc_talk_wav {54050}; // "misc/talk.wav"
constexpr game::StrImm monster {55539}; // "monster"
constexpr game::StrImm monster_zombie {53635}; // "monster_zombie"
constexpr game::StrImm monsters_alive_nl {55544}; // " monsters alive.\n"
constexpr game::StrImm n1 {54853}; // "1"
constexpr game::StrImm n2 {54925}; // "2"
constexpr game::StrImm n3 {54890}; // "3"
constexpr game::StrImm nl {53510}; // "\n"
constexpr game::StrImm nl_nl {55709}; // "\n===============\n"
constexpr game::StrImm nl_nl_2 {55727}; // "\n\n"
constexpr game::StrImm no_horde_ent_found {55725}; // " no horde ent found."
constexpr game::StrImm no_valid_spawns_wait_a_moment {55703}; // "no valid spawns, wait a moment\n"
constexpr game::StrImm no_wavecheck {55724}; // "no wavecheck."
constexpr game::StrImm of {55711}; // " of "
constexpr game::StrImm ogre_ogdrag_wav {53625}; // "ogre/ogdrag.wav"
constexpr game::StrImm ogre_ogdth_wav {55577}; // "ogre/ogdth.wav"
constexpr game::StrImm ogre_ogidle2_wav {55579}; // "ogre/ogidle2.wav"
constexpr game::StrImm ogre_ogidle_wav {55578}; // "ogre/ogidle.wav"
constexpr game::StrImm ogre_ogpain1_wav {55580}; // "ogre/ogpain1.wav"
constexpr game::StrImm ogre_ogsawatk_wav {55581}; // "ogre/ogsawatk.wav"
constexpr game::StrImm ogre_ogwake_wav {53628}; // "ogre/ogwake.wav"
constexpr game::StrImm picked_spawnpoint {55698}; // "picked spawnpoint: "
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm player_blocking_spawn_nl {55729}; // "player blocking spawn\n"
constexpr game::StrImm player_is_no_longer_a_client {55540}; // "Player is no longer a client!\n"
constexpr game::StrImm player_udeath_wav {53745}; // "player/udeath.wav"
constexpr game::StrImm players_alive_nl {55542}; // " players alive.\n"
constexpr game::StrImm position_of_monster {55712}; // "Position of monster: "
constexpr game::StrImm powerup_chance_was {55721}; // "powerup chance was: "
constexpr game::StrImm progs_armor_mdl {53922}; // "progs/armor.mdl"
constexpr game::StrImm progs_b_g_key_mdl {53986}; // "progs/b_g_key.mdl"
constexpr game::StrImm progs_b_s_key_mdl {53974}; // "progs/b_s_key.mdl"
constexpr game::StrImm progs_bolt_mdl {55595}; // "progs/bolt.mdl"
constexpr game::StrImm progs_demon_mdl {55468}; // "progs/demon.mdl"
constexpr game::StrImm progs_dog_mdl {55469}; // "progs/dog.mdl"
constexpr game::StrImm progs_enforcer_mdl {55470}; // "progs/enforcer.mdl"
constexpr game::StrImm progs_gib1_mdl {53702}; // "progs/gib1.mdl"
constexpr game::StrImm progs_gib2_mdl {53703}; // "progs/gib2.mdl"
constexpr game::StrImm progs_gib3_mdl {53704}; // "progs/gib3.mdl"
constexpr game::StrImm progs_grenade_mdl {54214}; // "progs/grenade.mdl"
constexpr game::StrImm progs_h_demon_mdl {53708}; // "progs/h_demon.mdl"
constexpr game::StrImm progs_h_dog_mdl {53707}; // "progs/h_dog.mdl"
constexpr game::StrImm progs_h_guard_mdl {53705}; // "progs/h_guard.mdl"
constexpr game::StrImm progs_h_hellkn_mdl {53710}; // "progs/h_hellkn.mdl"
constexpr game::StrImm progs_h_knight_mdl {53711}; // "progs/h_knight.mdl"
constexpr game::StrImm progs_h_mega_mdl {53706}; // "progs/h_mega.mdl"
constexpr game::StrImm progs_h_ogre_mdl {53709}; // "progs/h_ogre.mdl"
constexpr game::StrImm progs_h_shal_mdl {53715}; // "progs/h_shal.mdl"
constexpr game::StrImm progs_h_shams_mdl {53716}; // "progs/h_shams.mdl"
constexpr game::StrImm progs_h_wizard_mdl {53717}; // "progs/h_wizard.mdl"
constexpr game::StrImm progs_h_zombie_mdl {53720}; // "progs/h_zombie.mdl"
constexpr game::StrImm progs_hknight_mdl {55472}; // "progs/hknight.mdl"
constexpr game::StrImm progs_invulner_mdl {54002}; // "progs/invulner.mdl"
constexpr game::StrImm progs_k_spike_mdl {55560}; // "progs/k_spike.mdl"
constexpr game::StrImm progs_knight_mdl {55473}; // "progs/knight.mdl"
constexpr game::StrImm progs_laser_mdl {55587}; // "progs/laser.mdl"
constexpr game::StrImm progs_m_g_key_mdl {53984}; // "progs/m_g_key.mdl"
constexpr game::StrImm progs_m_s_key_mdl {53972}; // "progs/m_s_key.mdl"
constexpr game::StrImm progs_ogre_mdl {55360}; // "progs/ogre.mdl"
constexpr game::StrImm progs_quaddama_mdl {54015}; // "progs/quaddama.mdl"
constexpr game::StrImm progs_s_light_mdl {55594}; // "progs/s_light.mdl"
constexpr game::StrImm progs_shalrath_mdl {55477}; // "progs/shalrath.mdl"
constexpr game::StrImm progs_shambler_mdl {55478}; // "progs/shambler.mdl"
constexpr game::StrImm progs_soldier_mdl {55480}; // "progs/soldier.mdl"
constexpr game::StrImm progs_v_spike_mdl {55604}; // "progs/v_spike.mdl"
constexpr game::StrImm progs_w_g_key_mdl {53982}; // "progs/w_g_key.mdl"
constexpr game::StrImm progs_w_s_key_mdl {53970}; // "progs/w_s_key.mdl"
constexpr game::StrImm progs_w_spike_mdl {53531}; // "progs/w_spike.mdl"
constexpr game::StrImm progs_wizard_mdl {55481}; // "progs/wizard.mdl"
constexpr game::StrImm progs_zom_gib_mdl {55616}; // "progs/zom_gib.mdl"
constexpr game::StrImm progs_zombie_mdl {55615}; // "progs/zombie.mdl"
constexpr game::StrImm qc_cells {55639}; // "$qc_cells"
constexpr game::StrImm qc_gold_key {55644}; // "$qc_gold_key"
constexpr game::StrImm qc_gold_keycard {55642}; // "$qc_gold_keycard"
constexpr game::StrImm qc_gold_runekey {55640}; // "$qc_gold_runekey"
constexpr game::StrImm qc_horde_boss_wave {55707}; // "$qc_horde_boss_wave"
constexpr game::StrImm qc_horde_fight {55708}; // "$qc_horde_fight"
constexpr game::StrImm qc_horde_gold_key_appears {55645}; // "$qc_horde_gold_key_appears"
constexpr game::StrImm qc_horde_gold_keycard_appears {55643}; // "$qc_horde_gold_keycard_appears"
constexpr game::StrImm qc_horde_gold_runekey_appears {55641}; // "$qc_horde_gold_runekey_appears"
constexpr game::StrImm qc_horde_silver_key_appears {55651}; // "$qc_horde_silver_key_appears"
constexpr game::StrImm qc_horde_silver_keycard_appears {55649}; // "$qc_horde_silver_keycard_appears"
constexpr game::StrImm qc_horde_silver_runekey_appears {55647}; // "$qc_horde_silver_runekey_appears"
constexpr game::StrImm qc_nails {55637}; // "$qc_nails"
constexpr game::StrImm qc_pentagram_of_protection {55722}; // "$qc_pentagram_of_protection"
constexpr game::StrImm qc_quad_damage {55723}; // "$qc_quad_damage"
constexpr game::StrImm qc_rockets {55638}; // "$qc_rockets"
constexpr game::StrImm qc_shells {55636}; // "$qc_shells"
constexpr game::StrImm qc_silver_key {55650}; // "$qc_silver_key"
constexpr game::StrImm qc_silver_keycard {55648}; // "$qc_silver_keycard"
constexpr game::StrImm qc_silver_runekey {55646}; // "$qc_silver_runekey"
constexpr game::StrImm randomspawn {55695}; // "randomspawn: "
constexpr game::StrImm remote_wavecheck_from {55728}; // "remote wavecheck from: "
constexpr game::StrImm restart_fresh_nl {55730}; // "restart fresh\n"
constexpr game::StrImm shalrath_attack2_wav {55606}; // "shalrath/attack2.wav"
constexpr game::StrImm shalrath_attack_wav {55605}; // "shalrath/attack.wav"
constexpr game::StrImm shalrath_death_wav {55607}; // "shalrath/death.wav"
constexpr game::StrImm shalrath_idle_wav {55608}; // "shalrath/idle.wav"
constexpr game::StrImm shalrath_pain_wav {55609}; // "shalrath/pain.wav"
constexpr game::StrImm shalrath_sight_wav {53654}; // "shalrath/sight.wav"
constexpr game::StrImm shambler {55683}; // "shambler"
constexpr game::StrImm shambler_melee1_wav {55601}; // "shambler/melee1.wav"
constexpr game::StrImm shambler_melee2_wav {55602}; // "shambler/melee2.wav"
constexpr game::StrImm shambler_sattck1_wav {55596}; // "shambler/sattck1.wav"
constexpr game::StrImm shambler_sboom_wav {55597}; // "shambler/sboom.wav"
constexpr game::StrImm shambler_sdeath_wav {55598}; // "shambler/sdeath.wav"
constexpr game::StrImm shambler_shurt2_wav {55599}; // "shambler/shurt2.wav"
constexpr game::StrImm shambler_sidle_wav {55600}; // "shambler/sidle.wav"
constexpr game::StrImm shambler_smack_wav {55603}; // "shambler/smack.wav"
constexpr game::StrImm shambler_ssight_wav {53631}; // "shambler/ssight.wav"
constexpr game::StrImm silver_keys {55629}; // " silver keys : "
constexpr game::StrImm soldier_death1_wav {55582}; // "soldier/death1.wav"
constexpr game::StrImm soldier_idle_wav {55583}; // "soldier/idle.wav"
constexpr game::StrImm soldier_pain1_wav {55584}; // "soldier/pain1.wav"
constexpr game::StrImm soldier_pain2_wav {55585}; // "soldier/pain2.wav"
constexpr game::StrImm soldier_sattck1_wav {55586}; // "soldier/sattck1.wav"
constexpr game::StrImm soldier_sight1_wav {53652}; // "soldier/sight1.wav"
constexpr game::StrImm something_has_gone_horribly_wrong_nl {55699}; // "something has gone horribly wrong!\n"
constexpr game::StrImm space_colon_space {55713}; // " : "
constexpr game::StrImm spawnpoint_found_was {55701}; // "spawnpoint found was: "
constexpr game::StrImm test_it_is_september_23_2021 {55718}; // "TEST: It is September 23, 2021!\n"
constexpr game::StrImm there_are {55541}; // "there are "
constexpr game::StrImm valid_count {55697}; // " | valid count: "
constexpr game::StrImm verification_count_there_are {55543}; // "verification count. There are "
constexpr game::StrImm warning_last_player_died_at_round {55704}; // "WARNING: Last player died at round end, don't start new r..."
constexpr game::StrImm warning_powerup_fell_out_of_world {55720}; // "WARNING: Powerup fell out of world. Remove\n"
constexpr game::StrImm wave {55706}; // "wave "
constexpr game::StrImm wave_spawn_completed_nl {55702}; // "wave spawn completed!\n"
constexpr game::StrImm wavecheck_looks_good_respawning_players {55716}; // "wavecheck looks good! Respawning players\n"
constexpr game::StrImm wavecheck_now_completed_nl {55717}; // "wavecheck now completed.\n"
constexpr game::StrImm weapons_lock4_wav {53947}; // "weapons/lock4.wav"
constexpr game::StrImm whole_count {55696}; // " | whole count: "
constexpr game::StrImm wizard_hit_wav {55610}; // "wizard/hit.wav"
constexpr game::StrImm wizard_wattack_wav {53532}; // "wizard/wattack.wav"
constexpr game::StrImm wizard_wdeath_wav {55611}; // "wizard/wdeath.wav"
constexpr game::StrImm wizard_widle1_wav {55612}; // "wizard/widle1.wav"
constexpr game::StrImm wizard_widle2_wav {55613}; // "wizard/widle2.wav"
constexpr game::StrImm wizard_wpain_wav {55614}; // "wizard/wpain.wav"
constexpr game::StrImm wizard_wsight_wav {53634}; // "wizard/wsight.wav"
constexpr game::StrImm you_got {53995}; // "You got "
constexpr game::StrImm you_got_armor_nl {53899}; // "You got armor\n"
constexpr game::StrImm you_got_g_health_nl {55628}; // "You got %g health\n"
constexpr game::StrImm zombie {55627}; // "zombie"
constexpr game::StrImm zombie_idle_w2_wav {55624}; // "zombie/idle_w2.wav"
constexpr game::StrImm zombie_z_fall_wav {55622}; // "zombie/z_fall.wav"
constexpr game::StrImm zombie_z_gib_wav {55619}; // "zombie/z_gib.wav"
constexpr game::StrImm zombie_z_hit_wav {55623}; // "zombie/z_hit.wav"
constexpr game::StrImm zombie_z_idle1_wav {55617}; // "zombie/z_idle1.wav"
constexpr game::StrImm zombie_z_idle_wav {53636}; // "zombie/z_idle.wav"
constexpr game::StrImm zombie_z_miss_wav {55197}; // "zombie/z_miss.wav"
constexpr game::StrImm zombie_z_pain1_wav {55621}; // "zombie/z_pain1.wav"
constexpr game::StrImm zombie_z_pain_wav {55620}; // "zombie/z_pain.wav"
constexpr game::StrImm zombie_z_shot1_wav {55618}; // "zombie/z_shot1.wav"
} // namespace qstr
using game::Ent;
using game::FnFrame;
using game::SelfScope;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// vr_mg_horde.qc:1063
void ArrayGet_MGH_SQUADS (float __indexg)
{
	QCPP_ENTERF (24838);
	// {
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 91.0f)
		{
			if (__indexg < 46.0f)
			{
				if (__indexg < 23.0f)
				{
					if (__indexg < 12.0f)
					{
						if (__indexg < 6.0f)
						{
							if (__indexg < 3.0f)
							{
								if (__indexg < 1.0f)
								{
									QCPP_RETURNG (g::MGH_SQUADS_);
									return;
								}
								if (__indexg < 2.0f)
								{
									QCPP_RETURNG (g::MGH_SQUADS_ + 1);
									return;
								}
							}
							if (__indexg < 3.0f)
							{
								QCPP_RETURNG (g::MGH_SQUADS_ + 2);
								return;
							}
							if (__indexg < 4.0f)
							{
								QCPP_RETURNG (g::MGH_SQUADS_ + 3);
								return;
							}
							if (__indexg < 5.0f)
							{
								QCPP_RETURNG (g::MGH_SQUADS_ + 4);
								return;
							}
						}
						if (__indexg < 9.0f)
						{
							if (__indexg < 6.0f)
							{
								QCPP_RETURNG (g::MGH_SQUADS_ + 5);
								return;
							}
							if (__indexg < 7.0f)
							{
								QCPP_RETURNG (g::MGH_SQUADS_ + 6);
								return;
							}
							if (__indexg < 8.0f)
							{
								QCPP_RETURNG (g::MGH_SQUADS_ + 7);
								return;
							}
						}
						if (__indexg < 9.0f)
						{
							QCPP_RETURNG (g::MGH_SQUADS_ + 8);
							return;
						}
						if (__indexg < 10.0f)
						{
							QCPP_RETURNG (g::MGH_SQUADS_ + 9);
							return;
						}
						if (__indexg < 11.0f)
						{
							QCPP_RETURNG (g::MGH_SQUADS_ + 10);
							return;
						}
					}
					if (__indexg < 17.0f)
					{
						if (__indexg < 14.0f)
						{
							if (__indexg < 12.0f)
							{
								QCPP_RETURNG (g::MGH_SQUADS_ + 11);
								return;
							}
							if (__indexg < 13.0f)
							{
								QCPP_RETURNG (g::MGH_SQUADS_ + 12);
								return;
							}
						}
						if (__indexg < 14.0f)
						{
							QCPP_RETURNG (g::MGH_SQUADS_ + 13);
							return;
						}
						if (__indexg < 15.0f)
						{
							QCPP_RETURNG (g::MGH_SQUADS_ + 14);
							return;
						}
						if (__indexg < 16.0f)
						{
							QCPP_RETURNG (g::MGH_SQUADS_ + 15);
							return;
						}
					}
					if (__indexg < 20.0f)
					{
						if (__indexg < 17.0f)
						{
							QCPP_RETURNG (g::MGH_SQUADS_ + 16);
							return;
						}
						if (__indexg < 18.0f)
						{
							QCPP_RETURNG (g::MGH_SQUADS_ + 17);
							return;
						}
						if (__indexg < 19.0f)
						{
							QCPP_RETURNG (g::MGH_SQUADS_ + 18);
							return;
						}
					}
					if (__indexg < 20.0f)
					{
						QCPP_RETURNG (g::MGH_SQUADS_ + 19);
						return;
					}
					if (__indexg < 21.0f)
					{
						QCPP_RETURNG (g::MGH_SQUADS_ + 20);
						return;
					}
					if (__indexg < 22.0f)
					{
						QCPP_RETURNG (g::MGH_SQUADS_ + 21);
						return;
					}
				}
				if (__indexg < 34.0f)
				{
					if (__indexg < 28.0f)
					{
						if (__indexg < 25.0f)
						{
							if (__indexg < 23.0f)
							{
								QCPP_RETURNG (g::MGH_SQUADS_ + 22);
								return;
							}
							if (__indexg < 24.0f)
							{
								QCPP_RETURNG (g::MGH_SQUADS_ + 23);
								return;
							}
						}
						if (__indexg < 25.0f)
						{
							QCPP_RETURNG (g::MGH_SQUADS_ + 24);
							return;
						}
						if (__indexg < 26.0f)
						{
							QCPP_RETURNG (g::MGH_SQUADS_ + 25);
							return;
						}
						if (__indexg < 27.0f)
						{
							QCPP_RETURNG (g::MGH_SQUADS_ + 26);
							return;
						}
					}
					if (__indexg < 31.0f)
					{
						if (__indexg < 28.0f)
						{
							QCPP_RETURNG (g::MGH_SQUADS_ + 27);
							return;
						}
						if (__indexg < 29.0f)
						{
							QCPP_RETURNG (g::MGH_SQUADS_ + 28);
							return;
						}
						if (__indexg < 30.0f)
						{
							QCPP_RETURNG (g::MGH_SQUADS_ + 29);
							return;
						}
					}
					if (__indexg < 31.0f)
					{
						QCPP_RETURNG (g::MGH_SQUADS_ + 30);
						return;
					}
					if (__indexg < 32.0f)
					{
						QCPP_RETURNG (g::MGH_SQUADS_ + 31);
						return;
					}
					if (__indexg < 33.0f)
					{
						QCPP_RETURNG (g::MGH_SQUADS_ + 32);
						return;
					}
				}
				if (__indexg < 40.0f)
				{
					if (__indexg < 37.0f)
					{
						if (__indexg < 34.0f)
						{
							QCPP_RETURNG (g::MGH_SQUADS_ + 33);
							return;
						}
						if (__indexg < 35.0f)
						{
							QCPP_RETURNG (g::MGH_SQUADS_ + 34);
							return;
						}
						if (__indexg < 36.0f)
						{
							QCPP_RETURNG (g::MGH_SQUADS_ + 35);
							return;
						}
					}
					if (__indexg < 37.0f)
					{
						QCPP_RETURNG (g::MGH_SQUADS_ + 36);
						return;
					}
					if (__indexg < 38.0f)
					{
						QCPP_RETURNG (g::MGH_SQUADS_ + 37);
						return;
					}
					if (__indexg < 39.0f)
					{
						QCPP_RETURNG (g::MGH_SQUADS_ + 38);
						return;
					}
				}
				if (__indexg < 43.0f)
				{
					if (__indexg < 40.0f)
					{
						QCPP_RETURNG (g::MGH_SQUADS_ + 39);
						return;
					}
					if (__indexg < 41.0f)
					{
						QCPP_RETURNG (g::MGH_SQUADS_ + 40);
						return;
					}
					if (__indexg < 42.0f)
					{
						QCPP_RETURNG (g::MGH_SQUADS_ + 41);
						return;
					}
				}
				if (__indexg < 43.0f)
				{
					QCPP_RETURNG (g::MGH_SQUADS_ + 42);
					return;
				}
				if (__indexg < 44.0f)
				{
					QCPP_RETURNG (g::MGH_SQUADS_ + 43);
					return;
				}
				if (__indexg < 45.0f)
				{
					QCPP_RETURNG (g::MGH_SQUADS_ + 44);
					return;
				}
			}
			if (__indexg < 68.0f)
			{
				if (__indexg < 57.0f)
				{
					if (__indexg < 51.0f)
					{
						if (__indexg < 48.0f)
						{
							if (__indexg < 46.0f)
							{
								QCPP_RETURNG (g::MGH_SQUADS_ + 45);
								return;
							}
							if (__indexg < 47.0f)
							{
								QCPP_RETURNG (g::MGH_SQUADS_ + 46);
								return;
							}
						}
						if (__indexg < 48.0f)
						{
							QCPP_RETURNG (g::MGH_SQUADS_ + 47);
							return;
						}
						if (__indexg < 49.0f)
						{
							QCPP_RETURNG (g::MGH_SQUADS_ + 48);
							return;
						}
						if (__indexg < 50.0f)
						{
							QCPP_RETURNG (g::MGH_SQUADS_ + 49);
							return;
						}
					}
					if (__indexg < 54.0f)
					{
						if (__indexg < 51.0f)
						{
							QCPP_RETURNG (g::MGH_SQUADS_ + 50);
							return;
						}
						if (__indexg < 52.0f)
						{
							QCPP_RETURNG (g::MGH_SQUADS_ + 51);
							return;
						}
						if (__indexg < 53.0f)
						{
							QCPP_RETURNG (g::MGH_SQUADS_ + 52);
							return;
						}
					}
					if (__indexg < 54.0f)
					{
						QCPP_RETURNG (g::MGH_SQUADS_ + 53);
						return;
					}
					if (__indexg < 55.0f)
					{
						QCPP_RETURNG (g::MGH_SQUADS_ + 54);
						return;
					}
					if (__indexg < 56.0f)
					{
						QCPP_RETURNG (g::MGH_SQUADS_ + 55);
						return;
					}
				}
				if (__indexg < 62.0f)
				{
					if (__indexg < 59.0f)
					{
						if (__indexg < 57.0f)
						{
							QCPP_RETURNG (g::MGH_SQUADS_ + 56);
							return;
						}
						if (__indexg < 58.0f)
						{
							QCPP_RETURNG (g::MGH_SQUADS_ + 57);
							return;
						}
					}
					if (__indexg < 59.0f)
					{
						QCPP_RETURNG (g::MGH_SQUADS_ + 58);
						return;
					}
					if (__indexg < 60.0f)
					{
						QCPP_RETURNG (g::MGH_SQUADS_ + 59);
						return;
					}
					if (__indexg < 61.0f)
					{
						QCPP_RETURNG (g::MGH_SQUADS_ + 60);
						return;
					}
				}
				if (__indexg < 65.0f)
				{
					if (__indexg < 62.0f)
					{
						QCPP_RETURNG (g::MGH_SQUADS_ + 61);
						return;
					}
					if (__indexg < 63.0f)
					{
						QCPP_RETURNG (g::MGH_SQUADS_ + 62);
						return;
					}
					if (__indexg < 64.0f)
					{
						QCPP_RETURNG (g::MGH_SQUADS_ + 63);
						return;
					}
				}
				if (__indexg < 65.0f)
				{
					QCPP_RETURNG (g::MGH_SQUADS_ + 64);
					return;
				}
				if (__indexg < 66.0f)
				{
					QCPP_RETURNG (g::MGH_SQUADS_ + 65);
					return;
				}
				if (__indexg < 67.0f)
				{
					QCPP_RETURNG (g::MGH_SQUADS_ + 66);
					return;
				}
			}
			if (__indexg < 79.0f)
			{
				if (__indexg < 73.0f)
				{
					if (__indexg < 70.0f)
					{
						if (__indexg < 68.0f)
						{
							QCPP_RETURNG (g::MGH_SQUADS_ + 67);
							return;
						}
						if (__indexg < 69.0f)
						{
							QCPP_RETURNG (g::MGH_SQUADS_ + 68);
							return;
						}
					}
					if (__indexg < 70.0f)
					{
						QCPP_RETURNG (g::MGH_SQUADS_ + 69);
						return;
					}
					if (__indexg < 71.0f)
					{
						QCPP_RETURNG (g::MGH_SQUADS_ + 70);
						return;
					}
					if (__indexg < 72.0f)
					{
						QCPP_RETURNG (g::MGH_SQUADS_ + 71);
						return;
					}
				}
				if (__indexg < 76.0f)
				{
					if (__indexg < 73.0f)
					{
						QCPP_RETURNG (g::MGH_SQUADS_ + 72);
						return;
					}
					if (__indexg < 74.0f)
					{
						QCPP_RETURNG (g::MGH_SQUADS_ + 73);
						return;
					}
					if (__indexg < 75.0f)
					{
						QCPP_RETURNG (g::MGH_SQUADS_ + 74);
						return;
					}
				}
				if (__indexg < 76.0f)
				{
					QCPP_RETURNG (g::MGH_SQUADS_ + 75);
					return;
				}
				if (__indexg < 77.0f)
				{
					QCPP_RETURNG (g::MGH_SQUADS_ + 76);
					return;
				}
				if (__indexg < 78.0f)
				{
					QCPP_RETURNG (g::MGH_SQUADS_ + 77);
					return;
				}
			}
			if (__indexg < 85.0f)
			{
				if (__indexg < 82.0f)
				{
					if (__indexg < 79.0f)
					{
						QCPP_RETURNG (g::MGH_SQUADS_ + 78);
						return;
					}
					if (__indexg < 80.0f)
					{
						QCPP_RETURNG (g::MGH_SQUADS_ + 79);
						return;
					}
					if (__indexg < 81.0f)
					{
						QCPP_RETURNG (g::MGH_SQUADS_ + 80);
						return;
					}
				}
				if (__indexg < 82.0f)
				{
					QCPP_RETURNG (g::MGH_SQUADS_ + 81);
					return;
				}
				if (__indexg < 83.0f)
				{
					QCPP_RETURNG (g::MGH_SQUADS_ + 82);
					return;
				}
				if (__indexg < 84.0f)
				{
					QCPP_RETURNG (g::MGH_SQUADS_ + 83);
					return;
				}
			}
			if (__indexg < 88.0f)
			{
				if (__indexg < 85.0f)
				{
					QCPP_RETURNG (g::MGH_SQUADS_ + 84);
					return;
				}
				if (__indexg < 86.0f)
				{
					QCPP_RETURNG (g::MGH_SQUADS_ + 85);
					return;
				}
				if (__indexg < 87.0f)
				{
					QCPP_RETURNG (g::MGH_SQUADS_ + 86);
					return;
				}
			}
			if (__indexg < 88.0f)
			{
				QCPP_RETURNG (g::MGH_SQUADS_ + 87);
				return;
			}
			if (__indexg < 89.0f)
			{
				QCPP_RETURNG (g::MGH_SQUADS_ + 88);
				return;
			}
			if (__indexg < 90.0f)
			{
				QCPP_RETURNG (g::MGH_SQUADS_ + 89);
				return;
			}
		}
		if (__indexg < 136.0f)
		{
			if (__indexg < 113.0f)
			{
				if (__indexg < 102.0f)
				{
					if (__indexg < 96.0f)
					{
						if (__indexg < 93.0f)
						{
							if (__indexg < 91.0f)
							{
								QCPP_RETURNG (g::MGH_SQUADS_ + 90);
								return;
							}
							if (__indexg < 92.0f)
							{
								QCPP_RETURNG (g::MGH_SQUADS_ + 91);
								return;
							}
						}
						if (__indexg < 93.0f)
						{
							QCPP_RETURNG (g::MGH_SQUADS_ + 92);
							return;
						}
						if (__indexg < 94.0f)
						{
							QCPP_RETURNG (g::MGH_SQUADS_ + 93);
							return;
						}
						if (__indexg < 95.0f)
						{
							QCPP_RETURNG (g::MGH_SQUADS_ + 94);
							return;
						}
					}
					if (__indexg < 99.0f)
					{
						if (__indexg < 96.0f)
						{
							QCPP_RETURNG (g::MGH_SQUADS_ + 95);
							return;
						}
						if (__indexg < 97.0f)
						{
							QCPP_RETURNG (g::MGH_SQUADS_ + 96);
							return;
						}
						if (__indexg < 98.0f)
						{
							QCPP_RETURNG (g::MGH_SQUADS_ + 97);
							return;
						}
					}
					if (__indexg < 99.0f)
					{
						QCPP_RETURNG (g::MGH_SQUADS_ + 98);
						return;
					}
					if (__indexg < 100.0f)
					{
						QCPP_RETURNG (g::MGH_SQUADS_ + 99);
						return;
					}
					if (__indexg < 101.0f)
					{
						QCPP_RETURNG (g::MGH_SQUADS_ + 100);
						return;
					}
				}
				if (__indexg < 107.0f)
				{
					if (__indexg < 104.0f)
					{
						if (__indexg < 102.0f)
						{
							QCPP_RETURNG (g::MGH_SQUADS_ + 101);
							return;
						}
						if (__indexg < 103.0f)
						{
							QCPP_RETURNG (g::MGH_SQUADS_ + 102);
							return;
						}
					}
					if (__indexg < 104.0f)
					{
						QCPP_RETURNG (g::MGH_SQUADS_ + 103);
						return;
					}
					if (__indexg < 105.0f)
					{
						QCPP_RETURNG (g::MGH_SQUADS_ + 104);
						return;
					}
					if (__indexg < 106.0f)
					{
						QCPP_RETURNG (g::MGH_SQUADS_ + 105);
						return;
					}
				}
				if (__indexg < 110.0f)
				{
					if (__indexg < 107.0f)
					{
						QCPP_RETURNG (g::MGH_SQUADS_ + 106);
						return;
					}
					if (__indexg < 108.0f)
					{
						QCPP_RETURNG (g::MGH_SQUADS_ + 107);
						return;
					}
					if (__indexg < 109.0f)
					{
						QCPP_RETURNG (g::MGH_SQUADS_ + 108);
						return;
					}
				}
				if (__indexg < 110.0f)
				{
					QCPP_RETURNG (g::MGH_SQUADS_ + 109);
					return;
				}
				if (__indexg < 111.0f)
				{
					QCPP_RETURNG (g::MGH_SQUADS_ + 110);
					return;
				}
				if (__indexg < 112.0f)
				{
					QCPP_RETURNG (g::MGH_SQUADS_ + 111);
					return;
				}
			}
			if (__indexg < 124.0f)
			{
				if (__indexg < 118.0f)
				{
					if (__indexg < 115.0f)
					{
						if (__indexg < 113.0f)
						{
							QCPP_RETURNG (g::MGH_SQUADS_ + 112);
							return;
						}
						if (__indexg < 114.0f)
						{
							QCPP_RETURNG (g::MGH_SQUADS_ + 113);
							return;
						}
					}
					if (__indexg < 115.0f)
					{
						QCPP_RETURNG (g::MGH_SQUADS_ + 114);
						return;
					}
					if (__indexg < 116.0f)
					{
						QCPP_RETURNG (g::MGH_SQUADS_ + 115);
						return;
					}
					if (__indexg < 117.0f)
					{
						QCPP_RETURNG (g::MGH_SQUADS_ + 116);
						return;
					}
				}
				if (__indexg < 121.0f)
				{
					if (__indexg < 118.0f)
					{
						QCPP_RETURNG (g::MGH_SQUADS_ + 117);
						return;
					}
					if (__indexg < 119.0f)
					{
						QCPP_RETURNG (g::MGH_SQUADS_ + 118);
						return;
					}
					if (__indexg < 120.0f)
					{
						QCPP_RETURNG (g::MGH_SQUADS_ + 119);
						return;
					}
				}
				if (__indexg < 121.0f)
				{
					QCPP_RETURNG (g::MGH_SQUADS_ + 120);
					return;
				}
				if (__indexg < 122.0f)
				{
					QCPP_RETURNG (g::MGH_SQUADS_ + 121);
					return;
				}
				if (__indexg < 123.0f)
				{
					QCPP_RETURNG (g::MGH_SQUADS_ + 122);
					return;
				}
			}
			if (__indexg < 130.0f)
			{
				if (__indexg < 127.0f)
				{
					if (__indexg < 124.0f)
					{
						QCPP_RETURNG (g::MGH_SQUADS_ + 123);
						return;
					}
					if (__indexg < 125.0f)
					{
						QCPP_RETURNG (g::MGH_SQUADS_ + 124);
						return;
					}
					if (__indexg < 126.0f)
					{
						QCPP_RETURNG (g::MGH_SQUADS_ + 125);
						return;
					}
				}
				if (__indexg < 127.0f)
				{
					QCPP_RETURNG (g::MGH_SQUADS_ + 126);
					return;
				}
				if (__indexg < 128.0f)
				{
					QCPP_RETURNG (g::MGH_SQUADS_ + 127);
					return;
				}
				if (__indexg < 129.0f)
				{
					QCPP_RETURNG (g::MGH_SQUADS_ + 128);
					return;
				}
			}
			if (__indexg < 133.0f)
			{
				if (__indexg < 130.0f)
				{
					QCPP_RETURNG (g::MGH_SQUADS_ + 129);
					return;
				}
				if (__indexg < 131.0f)
				{
					QCPP_RETURNG (g::MGH_SQUADS_ + 130);
					return;
				}
				if (__indexg < 132.0f)
				{
					QCPP_RETURNG (g::MGH_SQUADS_ + 131);
					return;
				}
			}
			if (__indexg < 133.0f)
			{
				QCPP_RETURNG (g::MGH_SQUADS_ + 132);
				return;
			}
			if (__indexg < 134.0f)
			{
				QCPP_RETURNG (g::MGH_SQUADS_ + 133);
				return;
			}
			if (__indexg < 135.0f)
			{
				QCPP_RETURNG (g::MGH_SQUADS_ + 134);
				return;
			}
		}
		if (__indexg < 158.0f)
		{
			if (__indexg < 147.0f)
			{
				if (__indexg < 141.0f)
				{
					if (__indexg < 138.0f)
					{
						if (__indexg < 136.0f)
						{
							QCPP_RETURNG (g::MGH_SQUADS_ + 135);
							return;
						}
						if (__indexg < 137.0f)
						{
							QCPP_RETURNG (g::MGH_SQUADS_ + 136);
							return;
						}
					}
					if (__indexg < 138.0f)
					{
						QCPP_RETURNG (g::MGH_SQUADS_ + 137);
						return;
					}
					if (__indexg < 139.0f)
					{
						QCPP_RETURNG (g::MGH_SQUADS_ + 138);
						return;
					}
					if (__indexg < 140.0f)
					{
						QCPP_RETURNG (g::MGH_SQUADS_ + 139);
						return;
					}
				}
				if (__indexg < 144.0f)
				{
					if (__indexg < 141.0f)
					{
						QCPP_RETURNG (g::MGH_SQUADS_ + 140);
						return;
					}
					if (__indexg < 142.0f)
					{
						QCPP_RETURNG (g::MGH_SQUADS_ + 141);
						return;
					}
					if (__indexg < 143.0f)
					{
						QCPP_RETURNG (g::MGH_SQUADS_ + 142);
						return;
					}
				}
				if (__indexg < 144.0f)
				{
					QCPP_RETURNG (g::MGH_SQUADS_ + 143);
					return;
				}
				if (__indexg < 145.0f)
				{
					QCPP_RETURNG (g::MGH_SQUADS_ + 144);
					return;
				}
				if (__indexg < 146.0f)
				{
					QCPP_RETURNG (g::MGH_SQUADS_ + 145);
					return;
				}
			}
			if (__indexg < 152.0f)
			{
				if (__indexg < 149.0f)
				{
					if (__indexg < 147.0f)
					{
						QCPP_RETURNG (g::MGH_SQUADS_ + 146);
						return;
					}
					if (__indexg < 148.0f)
					{
						QCPP_RETURNG (g::MGH_SQUADS_ + 147);
						return;
					}
				}
				if (__indexg < 149.0f)
				{
					QCPP_RETURNG (g::MGH_SQUADS_ + 148);
					return;
				}
				if (__indexg < 150.0f)
				{
					QCPP_RETURNG (g::MGH_SQUADS_ + 149);
					return;
				}
				if (__indexg < 151.0f)
				{
					QCPP_RETURNG (g::MGH_SQUADS_ + 150);
					return;
				}
			}
			if (__indexg < 155.0f)
			{
				if (__indexg < 152.0f)
				{
					QCPP_RETURNG (g::MGH_SQUADS_ + 151);
					return;
				}
				if (__indexg < 153.0f)
				{
					QCPP_RETURNG (g::MGH_SQUADS_ + 152);
					return;
				}
				if (__indexg < 154.0f)
				{
					QCPP_RETURNG (g::MGH_SQUADS_ + 153);
					return;
				}
			}
			if (__indexg < 155.0f)
			{
				QCPP_RETURNG (g::MGH_SQUADS_ + 154);
				return;
			}
			if (__indexg < 156.0f)
			{
				QCPP_RETURNG (g::MGH_SQUADS_ + 155);
				return;
			}
			if (__indexg < 157.0f)
			{
				QCPP_RETURNG (g::MGH_SQUADS_ + 156);
				return;
			}
		}
		if (__indexg < 169.0f)
		{
			if (__indexg < 163.0f)
			{
				if (__indexg < 160.0f)
				{
					if (__indexg < 158.0f)
					{
						QCPP_RETURNG (g::MGH_SQUADS_ + 157);
						return;
					}
					if (__indexg < 159.0f)
					{
						QCPP_RETURNG (g::MGH_SQUADS_ + 158);
						return;
					}
				}
				if (__indexg < 160.0f)
				{
					QCPP_RETURNG (g::MGH_SQUADS_ + 159);
					return;
				}
				if (__indexg < 161.0f)
				{
					QCPP_RETURNG (g::MGH_SQUADS_ + 160);
					return;
				}
				if (__indexg < 162.0f)
				{
					QCPP_RETURNG (g::MGH_SQUADS_ + 161);
					return;
				}
			}
			if (__indexg < 166.0f)
			{
				if (__indexg < 163.0f)
				{
					QCPP_RETURNG (g::MGH_SQUADS_ + 162);
					return;
				}
				if (__indexg < 164.0f)
				{
					QCPP_RETURNG (g::MGH_SQUADS_ + 163);
					return;
				}
				if (__indexg < 165.0f)
				{
					QCPP_RETURNG (g::MGH_SQUADS_ + 164);
					return;
				}
			}
			if (__indexg < 166.0f)
			{
				QCPP_RETURNG (g::MGH_SQUADS_ + 165);
				return;
			}
			if (__indexg < 167.0f)
			{
				QCPP_RETURNG (g::MGH_SQUADS_ + 166);
				return;
			}
			if (__indexg < 168.0f)
			{
				QCPP_RETURNG (g::MGH_SQUADS_ + 167);
				return;
			}
		}
		if (__indexg < 175.0f)
		{
			if (__indexg < 172.0f)
			{
				if (__indexg < 169.0f)
				{
					QCPP_RETURNG (g::MGH_SQUADS_ + 168);
					return;
				}
				if (__indexg < 170.0f)
				{
					QCPP_RETURNG (g::MGH_SQUADS_ + 169);
					return;
				}
				if (__indexg < 171.0f)
				{
					QCPP_RETURNG (g::MGH_SQUADS_ + 170);
					return;
				}
			}
			if (__indexg < 172.0f)
			{
				QCPP_RETURNG (g::MGH_SQUADS_ + 171);
				return;
			}
			if (__indexg < 173.0f)
			{
				QCPP_RETURNG (g::MGH_SQUADS_ + 172);
				return;
			}
			if (__indexg < 174.0f)
			{
				QCPP_RETURNG (g::MGH_SQUADS_ + 173);
				return;
			}
		}
		if (__indexg < 178.0f)
		{
			if (__indexg < 175.0f)
			{
				QCPP_RETURNG (g::MGH_SQUADS_ + 174);
				return;
			}
			if (__indexg < 176.0f)
			{
				QCPP_RETURNG (g::MGH_SQUADS_ + 175);
				return;
			}
			if (__indexg < 177.0f)
			{
				QCPP_RETURNG (g::MGH_SQUADS_ + 176);
				return;
			}
		}
		if (__indexg < 178.0f)
		{
			QCPP_RETURNG (g::MGH_SQUADS_ + 177);
			return;
		}
		if (__indexg < 179.0f)
		{
			QCPP_RETURNG (g::MGH_SQUADS_ + 178);
			return;
		}
		if (__indexg < 180.0f)
		{
			QCPP_RETURNG (g::MGH_SQUADS_ + 179);
			return;
		}
	}
	bi::error (bi::sprintf (qstr::bounds_check_failed_0_g_g, __indexg, 180.0f));
	QCPP_RETURNG (g::MGH_SQUADS_ + 179);
	return;
}

// vr_mg_horde.qc:1161
void ArrayGet_MGH_WAVES (float __indexg)
{
	QCPP_ENTERF (24839);
	// {
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 41.0f)
		{
			if (__indexg < 21.0f)
			{
				if (__indexg < 11.0f)
				{
					if (__indexg < 6.0f)
					{
						if (__indexg < 3.0f)
						{
							if (__indexg < 1.0f)
							{
								QCPP_RETURNG (g::MGH_WAVES_);
								return;
							}
							if (__indexg < 2.0f)
							{
								QCPP_RETURNG (g::MGH_WAVES_ + 1);
								return;
							}
						}
						if (__indexg < 3.0f)
						{
							QCPP_RETURNG (g::MGH_WAVES_ + 2);
							return;
						}
						if (__indexg < 4.0f)
						{
							QCPP_RETURNG (g::MGH_WAVES_ + 3);
							return;
						}
						if (__indexg < 5.0f)
						{
							QCPP_RETURNG (g::MGH_WAVES_ + 4);
							return;
						}
					}
					if (__indexg < 8.0f)
					{
						if (__indexg < 6.0f)
						{
							QCPP_RETURNG (g::MGH_WAVES_ + 5);
							return;
						}
						if (__indexg < 7.0f)
						{
							QCPP_RETURNG (g::MGH_WAVES_ + 6);
							return;
						}
					}
					if (__indexg < 8.0f)
					{
						QCPP_RETURNG (g::MGH_WAVES_ + 7);
						return;
					}
					if (__indexg < 9.0f)
					{
						QCPP_RETURNG (g::MGH_WAVES_ + 8);
						return;
					}
					if (__indexg < 10.0f)
					{
						QCPP_RETURNG (g::MGH_WAVES_ + 9);
						return;
					}
				}
				if (__indexg < 16.0f)
				{
					if (__indexg < 13.0f)
					{
						if (__indexg < 11.0f)
						{
							QCPP_RETURNG (g::MGH_WAVES_ + 10);
							return;
						}
						if (__indexg < 12.0f)
						{
							QCPP_RETURNG (g::MGH_WAVES_ + 11);
							return;
						}
					}
					if (__indexg < 13.0f)
					{
						QCPP_RETURNG (g::MGH_WAVES_ + 12);
						return;
					}
					if (__indexg < 14.0f)
					{
						QCPP_RETURNG (g::MGH_WAVES_ + 13);
						return;
					}
					if (__indexg < 15.0f)
					{
						QCPP_RETURNG (g::MGH_WAVES_ + 14);
						return;
					}
				}
				if (__indexg < 18.0f)
				{
					if (__indexg < 16.0f)
					{
						QCPP_RETURNG (g::MGH_WAVES_ + 15);
						return;
					}
					if (__indexg < 17.0f)
					{
						QCPP_RETURNG (g::MGH_WAVES_ + 16);
						return;
					}
				}
				if (__indexg < 18.0f)
				{
					QCPP_RETURNG (g::MGH_WAVES_ + 17);
					return;
				}
				if (__indexg < 19.0f)
				{
					QCPP_RETURNG (g::MGH_WAVES_ + 18);
					return;
				}
				if (__indexg < 20.0f)
				{
					QCPP_RETURNG (g::MGH_WAVES_ + 19);
					return;
				}
			}
			if (__indexg < 31.0f)
			{
				if (__indexg < 26.0f)
				{
					if (__indexg < 23.0f)
					{
						if (__indexg < 21.0f)
						{
							QCPP_RETURNG (g::MGH_WAVES_ + 20);
							return;
						}
						if (__indexg < 22.0f)
						{
							QCPP_RETURNG (g::MGH_WAVES_ + 21);
							return;
						}
					}
					if (__indexg < 23.0f)
					{
						QCPP_RETURNG (g::MGH_WAVES_ + 22);
						return;
					}
					if (__indexg < 24.0f)
					{
						QCPP_RETURNG (g::MGH_WAVES_ + 23);
						return;
					}
					if (__indexg < 25.0f)
					{
						QCPP_RETURNG (g::MGH_WAVES_ + 24);
						return;
					}
				}
				if (__indexg < 28.0f)
				{
					if (__indexg < 26.0f)
					{
						QCPP_RETURNG (g::MGH_WAVES_ + 25);
						return;
					}
					if (__indexg < 27.0f)
					{
						QCPP_RETURNG (g::MGH_WAVES_ + 26);
						return;
					}
				}
				if (__indexg < 28.0f)
				{
					QCPP_RETURNG (g::MGH_WAVES_ + 27);
					return;
				}
				if (__indexg < 29.0f)
				{
					QCPP_RETURNG (g::MGH_WAVES_ + 28);
					return;
				}
				if (__indexg < 30.0f)
				{
					QCPP_RETURNG (g::MGH_WAVES_ + 29);
					return;
				}
			}
			if (__indexg < 36.0f)
			{
				if (__indexg < 33.0f)
				{
					if (__indexg < 31.0f)
					{
						QCPP_RETURNG (g::MGH_WAVES_ + 30);
						return;
					}
					if (__indexg < 32.0f)
					{
						QCPP_RETURNG (g::MGH_WAVES_ + 31);
						return;
					}
				}
				if (__indexg < 33.0f)
				{
					QCPP_RETURNG (g::MGH_WAVES_ + 32);
					return;
				}
				if (__indexg < 34.0f)
				{
					QCPP_RETURNG (g::MGH_WAVES_ + 33);
					return;
				}
				if (__indexg < 35.0f)
				{
					QCPP_RETURNG (g::MGH_WAVES_ + 34);
					return;
				}
			}
			if (__indexg < 38.0f)
			{
				if (__indexg < 36.0f)
				{
					QCPP_RETURNG (g::MGH_WAVES_ + 35);
					return;
				}
				if (__indexg < 37.0f)
				{
					QCPP_RETURNG (g::MGH_WAVES_ + 36);
					return;
				}
			}
			if (__indexg < 38.0f)
			{
				QCPP_RETURNG (g::MGH_WAVES_ + 37);
				return;
			}
			if (__indexg < 39.0f)
			{
				QCPP_RETURNG (g::MGH_WAVES_ + 38);
				return;
			}
			if (__indexg < 40.0f)
			{
				QCPP_RETURNG (g::MGH_WAVES_ + 39);
				return;
			}
		}
		if (__indexg < 61.0f)
		{
			if (__indexg < 51.0f)
			{
				if (__indexg < 46.0f)
				{
					if (__indexg < 43.0f)
					{
						if (__indexg < 41.0f)
						{
							QCPP_RETURNG (g::MGH_WAVES_ + 40);
							return;
						}
						if (__indexg < 42.0f)
						{
							QCPP_RETURNG (g::MGH_WAVES_ + 41);
							return;
						}
					}
					if (__indexg < 43.0f)
					{
						QCPP_RETURNG (g::MGH_WAVES_ + 42);
						return;
					}
					if (__indexg < 44.0f)
					{
						QCPP_RETURNG (g::MGH_WAVES_ + 43);
						return;
					}
					if (__indexg < 45.0f)
					{
						QCPP_RETURNG (g::MGH_WAVES_ + 44);
						return;
					}
				}
				if (__indexg < 48.0f)
				{
					if (__indexg < 46.0f)
					{
						QCPP_RETURNG (g::MGH_WAVES_ + 45);
						return;
					}
					if (__indexg < 47.0f)
					{
						QCPP_RETURNG (g::MGH_WAVES_ + 46);
						return;
					}
				}
				if (__indexg < 48.0f)
				{
					QCPP_RETURNG (g::MGH_WAVES_ + 47);
					return;
				}
				if (__indexg < 49.0f)
				{
					QCPP_RETURNG (g::MGH_WAVES_ + 48);
					return;
				}
				if (__indexg < 50.0f)
				{
					QCPP_RETURNG (g::MGH_WAVES_ + 49);
					return;
				}
			}
			if (__indexg < 56.0f)
			{
				if (__indexg < 53.0f)
				{
					if (__indexg < 51.0f)
					{
						QCPP_RETURNG (g::MGH_WAVES_ + 50);
						return;
					}
					if (__indexg < 52.0f)
					{
						QCPP_RETURNG (g::MGH_WAVES_ + 51);
						return;
					}
				}
				if (__indexg < 53.0f)
				{
					QCPP_RETURNG (g::MGH_WAVES_ + 52);
					return;
				}
				if (__indexg < 54.0f)
				{
					QCPP_RETURNG (g::MGH_WAVES_ + 53);
					return;
				}
				if (__indexg < 55.0f)
				{
					QCPP_RETURNG (g::MGH_WAVES_ + 54);
					return;
				}
			}
			if (__indexg < 58.0f)
			{
				if (__indexg < 56.0f)
				{
					QCPP_RETURNG (g::MGH_WAVES_ + 55);
					return;
				}
				if (__indexg < 57.0f)
				{
					QCPP_RETURNG (g::MGH_WAVES_ + 56);
					return;
				}
			}
			if (__indexg < 58.0f)
			{
				QCPP_RETURNG (g::MGH_WAVES_ + 57);
				return;
			}
			if (__indexg < 59.0f)
			{
				QCPP_RETURNG (g::MGH_WAVES_ + 58);
				return;
			}
			if (__indexg < 60.0f)
			{
				QCPP_RETURNG (g::MGH_WAVES_ + 59);
				return;
			}
		}
		if (__indexg < 71.0f)
		{
			if (__indexg < 66.0f)
			{
				if (__indexg < 63.0f)
				{
					if (__indexg < 61.0f)
					{
						QCPP_RETURNG (g::MGH_WAVES_ + 60);
						return;
					}
					if (__indexg < 62.0f)
					{
						QCPP_RETURNG (g::MGH_WAVES_ + 61);
						return;
					}
				}
				if (__indexg < 63.0f)
				{
					QCPP_RETURNG (g::MGH_WAVES_ + 62);
					return;
				}
				if (__indexg < 64.0f)
				{
					QCPP_RETURNG (g::MGH_WAVES_ + 63);
					return;
				}
				if (__indexg < 65.0f)
				{
					QCPP_RETURNG (g::MGH_WAVES_ + 64);
					return;
				}
			}
			if (__indexg < 68.0f)
			{
				if (__indexg < 66.0f)
				{
					QCPP_RETURNG (g::MGH_WAVES_ + 65);
					return;
				}
				if (__indexg < 67.0f)
				{
					QCPP_RETURNG (g::MGH_WAVES_ + 66);
					return;
				}
			}
			if (__indexg < 68.0f)
			{
				QCPP_RETURNG (g::MGH_WAVES_ + 67);
				return;
			}
			if (__indexg < 69.0f)
			{
				QCPP_RETURNG (g::MGH_WAVES_ + 68);
				return;
			}
			if (__indexg < 70.0f)
			{
				QCPP_RETURNG (g::MGH_WAVES_ + 69);
				return;
			}
		}
		if (__indexg < 76.0f)
		{
			if (__indexg < 73.0f)
			{
				if (__indexg < 71.0f)
				{
					QCPP_RETURNG (g::MGH_WAVES_ + 70);
					return;
				}
				if (__indexg < 72.0f)
				{
					QCPP_RETURNG (g::MGH_WAVES_ + 71);
					return;
				}
			}
			if (__indexg < 73.0f)
			{
				QCPP_RETURNG (g::MGH_WAVES_ + 72);
				return;
			}
			if (__indexg < 74.0f)
			{
				QCPP_RETURNG (g::MGH_WAVES_ + 73);
				return;
			}
			if (__indexg < 75.0f)
			{
				QCPP_RETURNG (g::MGH_WAVES_ + 74);
				return;
			}
		}
		if (__indexg < 78.0f)
		{
			if (__indexg < 76.0f)
			{
				QCPP_RETURNG (g::MGH_WAVES_ + 75);
				return;
			}
			if (__indexg < 77.0f)
			{
				QCPP_RETURNG (g::MGH_WAVES_ + 76);
				return;
			}
		}
		if (__indexg < 78.0f)
		{
			QCPP_RETURNG (g::MGH_WAVES_ + 77);
			return;
		}
		if (__indexg < 79.0f)
		{
			QCPP_RETURNG (g::MGH_WAVES_ + 78);
			return;
		}
		if (__indexg < 80.0f)
		{
			QCPP_RETURNG (g::MGH_WAVES_ + 79);
			return;
		}
	}
	bi::error (bi::sprintf (qstr::bounds_check_failed_0_g_g, __indexg, 80.0f));
	QCPP_RETURNG (g::MGH_WAVES_ + 79);
	return;
}


// vr_mg_horde.qc:67
float MGH_HordeGetPlayersAlive ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MGH_HordeGetPlayersAlive);
	float playercount;
	int e;
	// local float playercount = 0;
	playercount = 0.0f;
	// e = VR_Player();
	e = bi::find (G->world, fld::classname, qstr::player).ofs ();
	// while(e)
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		// if (e.health > 0)
		if (E (e)->health > 0.0f)
		{
			// if (e.flags & FL_CLIENT)
			if ((float)((int)E (e)->flags & (int)G->FL_CLIENT_) != 0.0f)
			{
				// playercount++;
				playercount = playercount + 1.0f;
				// else
				// dprint("Player is no longer a client!\n");
			}
			else
			{
				bi::dprint (qstr::player_is_no_longer_a_client);
				// e = VR_NextPlayer(e);
			}
		}
		e = bi::find (Ent (e), fld::classname, qstr::player).ofs ();
	}
	// }
	// dprint("there are ");
	// dprint(ftos(playercount));
	// dprint(" players alive.\n");
	game::dprint (qstr::there_are, playercount, qstr::players_alive_nl);
	// return playercount;
	return playercount;
}

// vr_mg_horde.qc:100
float MGH_HordeGetMonstersAlive ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MGH_HordeGetMonstersAlive);
	float monstercount, t0;
	int t1 = I (80529); // (read before written on a path: the VM's slot)
	int e;
	// local float monstercount = 0;
	monstercount = 0.0f;
	// e = find(world, MGH_category, "monster");
	e = bi::find (G->world, fld::MGH_category, qstr::monster).ofs ();
	// while(e)
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		// if ((e.health > 0) && (e.classname != "monster_zombie"))
		t0 = E (e)->health > 0.0f;
		if (QI (t0))
		{
			t1 = QI (QCPP_SNE (E (e)->classname, qstr::monster_zombie));
		}
		if (t0 && QF (t1))
		{
			// monstercount++;
			monstercount = monstercount + 1.0f;
		}
		// e = find(e, MGH_category, "monster");
		e = bi::find (Ent (e), fld::MGH_category, qstr::monster).ofs ();
	}
	// }
	// dprint("verification count. There are ");
	bi::dprint (qstr::verification_count_there_are);
	// dprint(ftos(monstercount));
	bi::dprint (bi::ftos (monstercount));
	// dprint(" monsters alive.\n");
	bi::dprint (qstr::monsters_alive_nl);
	// return monstercount;
	return monstercount;
}

// vr_mg_horde.qc:128
Ent MGH_HordeFindTarget ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MGH_HordeFindTarget);
	float playercount, rcount;
	int e;
	// local float playercount = MGH_HordeGetPlayersAlive();
	playercount = qc::MGH_HordeGetPlayersAlive ();
	// if (playercount == 0)
	if (playercount == 0.0f)
	{
		// return world;
		return G->world;
	}
	// rcount = random() * playercount;
	rcount = qbi::random () * playercount;
	// playercount = 0; // reset for new count
	playercount = 0.0f;
	// e = VR_Player();
	e = bi::find (G->world, fld::classname, qstr::player).ofs ();
	// while(e)
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		// if (e.health > 0)
		if (E (e)->health > 0.0f)
		{
			// playercount++;
			playercount = playercount + 1.0f;
		}
		// if ((rcount <= playercount) && !(e.flags & FL_NOTARGET))
		if (rcount <= playercount && !(float)((int)E (e)->flags & (int)G->VR_HANDGUARD_MAIN_))
		{
			// return e;
			return Ent (e);
		}
		// e = VR_NextPlayer(e);
		e = bi::find (Ent (e), fld::classname, qstr::player).ofs ();
	}
	// }
	// return world;
	return G->world;
}

// vr_mg_horde.qc:159
void MGH_monster_start_use (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MGH_monster_start_use);
	// if (self.spawnflags & MGH_START_OFF)
	if ((float)((int)self->spawnflags & (int)G->TRUE_) != 0.0f)
	{
		// self.spawnflags = self.spawnflags - MGH_START_OFF;
		self.set (&qfields::spawnflags, self->spawnflags - G->TRUE_);
		// };
		return;
	}
	// self.spawnflags = self.spawnflags + MGH_START_OFF;
	self.set (&qfields::spawnflags, self->spawnflags + G->TRUE_);
	// };
}

/*QUAKED info_monster_start (1 0 0) (-80 -80 0) (80 80 128) START_OFF SKIP_BLOCK_CHECK
if targeted, it will toggle between on or off, like lights
*/
// vr_mg_horde.qc:167
void info_monster_start (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::info_monster_start);
	float t0;
	// if(!MG1_Campaign()) { remove(self); return; }
	t0 = qc::MG1_Campaign ();
	if (!QI (t0))
	{
		bi::remove (self);
		return;
	}
	// self.wait = FALSE; // used for checking if this is a valid spawn
	self.set (&qfields::wait, 0.0f);
	// self.use = MGH_monster_start_use;
	self.set (&qfields::use, G->MGH_monster_start_use);
	// setorigin (self, self.origin);
	bi::setorigin (self, self->origin);
	// setsize(self, '-80 -80 0', '80 80 128');
	bi::setsize (self, glm::vec3 (-80.0f, -80.0f, 0.0f), glm::vec3 (80.0f, 80.0f, 128.0f));
	// };
}

// vr_mg_horde.qc:176
void info_monster_start_ranged (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::info_monster_start_ranged);
	float t0;
	// if(!MG1_Campaign()) { remove(self); return; }
	t0 = qc::MG1_Campaign ();
	if (!QI (t0))
	{
		bi::remove (self);
		return;
	}
	// self.wait = FALSE; // used for checking if this is a valid spawn
	self.set (&qfields::wait, 0.0f);
	// self.use = MGH_monster_start_use;
	self.set (&qfields::use, G->MGH_monster_start_use);
	// setorigin (self, self.origin);
	bi::setorigin (self, self->origin);
	// setsize(self, '-44 -44 0', '44 44 128');
	bi::setsize (self, glm::vec3 (-44.0f, -44.0f, 0.0f), glm::vec3 (44.0f, 44.0f, 128.0f));
	// };
}

// vr_mg_horde.qc:185
void info_monster_start_flying (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::info_monster_start_flying);
	float t0;
	// if(!MG1_Campaign()) { remove(self); return; }
	t0 = qc::MG1_Campaign ();
	if (!QI (t0))
	{
		bi::remove (self);
		return;
	}
	// self.wait = FALSE; // used for checking if this is a valid spawn
	self.set (&qfields::wait, 0.0f);
	// self.use = MGH_monster_start_use;
	self.set (&qfields::use, G->MGH_monster_start_use);
	// setorigin (self, self.origin);
	bi::setorigin (self, self->origin);
	// setsize(self, '-80 -80 0', '80 80 128');
	bi::setsize (self, glm::vec3 (-80.0f, -80.0f, 0.0f), glm::vec3 (80.0f, 80.0f, 128.0f));
	// };
}

// vr_mg_horde.qc:194
void info_monster_start_boss (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::info_monster_start_boss);
	float t0;
	// if(!MG1_Campaign()) { remove(self); return; }
	t0 = qc::MG1_Campaign ();
	if (!QI (t0))
	{
		bi::remove (self);
		return;
	}
	// self.wait = FALSE; // used for checking if this is a valid spawn
	self.set (&qfields::wait, 0.0f);
	// self.use = MGH_monster_start_use;
	self.set (&qfields::use, G->MGH_monster_start_use);
	// setorigin (self, self.origin);
	bi::setorigin (self, self->origin);
	// setsize(self, '-44 -44 0', '44 44 128');
	bi::setsize (self, glm::vec3 (-44.0f, -44.0f, 0.0f), glm::vec3 (44.0f, 44.0f, 128.0f));
	// };
}

// vr_mg_horde.qc:204
void info_horde_ammo (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::info_horde_ammo);
	float t0, t1;
	// if(!MG1_Campaign()) { remove(self); return; }
	t0 = qc::MG1_Campaign ();
	if (!QI (t0))
	{
		bi::remove (self);
		return;
	}
	// self.think = MGH_SpawnAmmo;
	self.set (&qfields::think, G->MGH_SpawnAmmo);
	// self.nextthink = time + MGH_HORDE_START_DELAY + random() * 3;
	t0 = G->time + G->MOVETYPE_BOUNCE_;
	t1 = qbi::random () * 3.0f;
	t0 = t0 + t1;
	self.set (&qfields::nextthink, t0);
	// };
}

// vr_mg_horde.qc:213
void info_horde_item (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::info_horde_item);
	float t0;
	// if(!MG1_Campaign()) { remove(self); return; }
	t0 = qc::MG1_Campaign ();
	if (!QI (t0))
	{
		bi::remove (self);
		return;
	}
	// self.wait = FALSE;
	self.set (&qfields::wait, 0.0f);
	// };
}

// vr_mg_horde.qc:225
void info_horde_key (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::info_horde_key);
	float t0;
	// if(!MG1_Campaign()) { remove(self); return; }
	t0 = qc::MG1_Campaign ();
	if (!QI (t0))
	{
		bi::remove (self);
		return;
	}
	// self.wait = FALSE;
	self.set (&qfields::wait, 0.0f);
	// };
}

// vr_mg_horde.qc:231
void MGH_PrecacheMonsters ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MGH_PrecacheMonsters);
	// precache_model ("progs/knight.mdl");
	bi::precache_model (qstr::progs_knight_mdl);
	// precache_model ("progs/h_knight.mdl");
	bi::precache_model (qstr::progs_h_knight_mdl);
	// precache_sound ("knight/kdeath.wav");
	bi::precache_sound (qstr::knight_kdeath_wav);
	// precache_sound ("knight/khurt.wav");
	bi::precache_sound (qstr::knight_khurt_wav);
	// precache_sound ("knight/ksight.wav");
	bi::precache_sound (qstr::knight_ksight_wav);
	// precache_sound ("knight/sword1.wav");
	bi::precache_sound (qstr::knight_sword1_wav);
	// precache_sound ("knight/sword2.wav");
	bi::precache_sound (qstr::knight_sword2_wav);
	// precache_sound ("knight/idle.wav");
	bi::precache_sound (qstr::knight_idle_wav);
	// precache_model ("progs/hknight.mdl");
	bi::precache_model (qstr::progs_hknight_mdl);
	// precache_model ("progs/k_spike.mdl");
	bi::precache_model (qstr::progs_k_spike_mdl);
	// precache_model ("progs/h_hellkn.mdl");
	bi::precache_model (qstr::progs_h_hellkn_mdl);
	// precache_sound ("hknight/attack1.wav");
	bi::precache_sound (qstr::hknight_attack1_wav);
	// precache_sound ("hknight/death1.wav");
	bi::precache_sound (qstr::hknight_death1_wav);
	// precache_sound ("hknight/pain1.wav");
	bi::precache_sound (qstr::hknight_pain1_wav);
	// precache_sound ("hknight/sight1.wav");
	bi::precache_sound (qstr::hknight_sight1_wav);
	// precache_sound ("hknight/hit.wav");  // used by C code, so don't sound2
	bi::precache_sound (qstr::hknight_hit_wav);
	// precache_sound ("hknight/slash1.wav");
	bi::precache_sound (qstr::hknight_slash1_wav);
	// precache_sound ("hknight/idle.wav");
	bi::precache_sound (qstr::hknight_idle_wav);
	// precache_sound ("hknight/grunt.wav");
	bi::precache_sound (qstr::hknight_grunt_wav);
	// precache_sound ("knight/sword1.wav");
	bi::precache_sound (qstr::knight_sword1_wav);
	// precache_sound ("knight/sword2.wav");
	bi::precache_sound (qstr::knight_sword2_wav);
	// precache_model ("progs/h_dog.mdl");
	bi::precache_model (qstr::progs_h_dog_mdl);
	// precache_model ("progs/dog.mdl");
	bi::precache_model (qstr::progs_dog_mdl);
	// precache_sound ("dog/dattack1.wav");
	bi::precache_sound (qstr::dog_dattack1_wav);
	// precache_sound ("dog/ddeath.wav");
	bi::precache_sound (qstr::dog_ddeath_wav);
	// precache_sound ("dog/dpain1.wav");
	bi::precache_sound (qstr::dog_dpain1_wav);
	// precache_sound ("dog/dsight.wav");
	bi::precache_sound (qstr::dog_dsight_wav);
	// precache_sound ("dog/idle.wav");
	bi::precache_sound (qstr::dog_idle_wav);
	// precache_model ("progs/demon.mdl");
	bi::precache_model (qstr::progs_demon_mdl);
	// precache_model ("progs/h_demon.mdl");
	bi::precache_model (qstr::progs_h_demon_mdl);
	// precache_sound ("demon/ddeath.wav");
	bi::precache_sound (qstr::demon_ddeath_wav);
	// precache_sound ("demon/dhit2.wav");
	bi::precache_sound (qstr::demon_dhit2_wav);
	// precache_sound ("demon/djump.wav");
	bi::precache_sound (qstr::demon_djump_wav);
	// precache_sound ("demon/dpain1.wav");
	bi::precache_sound (qstr::demon_dpain1_wav);
	// precache_sound ("demon/idle1.wav");
	bi::precache_sound (qstr::demon_idle1_wav);
	// precache_sound ("demon/sight2.wav");
	bi::precache_sound (qstr::demon_sight2_wav);
	// precache_model ("progs/ogre.mdl");
	bi::precache_model (qstr::progs_ogre_mdl);
	// precache_model ("progs/h_ogre.mdl");
	bi::precache_model (qstr::progs_h_ogre_mdl);
	// precache_model ("progs/grenade.mdl");
	bi::precache_model (qstr::progs_grenade_mdl);
	// precache_sound ("ogre/ogdrag.wav");
	bi::precache_sound (qstr::ogre_ogdrag_wav);
	// precache_sound ("ogre/ogdth.wav");
	bi::precache_sound (qstr::ogre_ogdth_wav);
	// precache_sound ("ogre/ogidle.wav");
	bi::precache_sound (qstr::ogre_ogidle_wav);
	// precache_sound ("ogre/ogidle2.wav");
	bi::precache_sound (qstr::ogre_ogidle2_wav);
	// precache_sound ("ogre/ogpain1.wav");
	bi::precache_sound (qstr::ogre_ogpain1_wav);
	// precache_sound ("ogre/ogsawatk.wav");
	bi::precache_sound (qstr::ogre_ogsawatk_wav);
	// precache_sound ("ogre/ogwake.wav");
	bi::precache_sound (qstr::ogre_ogwake_wav);
	// precache_model ("progs/soldier.mdl");
	bi::precache_model (qstr::progs_soldier_mdl);
	// precache_model ("progs/h_guard.mdl");
	bi::precache_model (qstr::progs_h_guard_mdl);
	// precache_model ("progs/gib1.mdl");
	bi::precache_model (qstr::progs_gib1_mdl);
	// precache_model ("progs/gib2.mdl");
	bi::precache_model (qstr::progs_gib2_mdl);
	// precache_model ("progs/gib3.mdl");
	bi::precache_model (qstr::progs_gib3_mdl);
	// precache_sound ("soldier/death1.wav");
	bi::precache_sound (qstr::soldier_death1_wav);
	// precache_sound ("soldier/idle.wav");
	bi::precache_sound (qstr::soldier_idle_wav);
	// precache_sound ("soldier/pain1.wav");
	bi::precache_sound (qstr::soldier_pain1_wav);
	// precache_sound ("soldier/pain2.wav");
	bi::precache_sound (qstr::soldier_pain2_wav);
	// precache_sound ("soldier/sattck1.wav");
	bi::precache_sound (qstr::soldier_sattck1_wav);
	// precache_sound ("soldier/sight1.wav");
	bi::precache_sound (qstr::soldier_sight1_wav);
	// precache_sound ("player/udeath.wav");  // gib death
	bi::precache_sound (qstr::player_udeath_wav);
	// precache_model ("progs/enforcer.mdl");
	bi::precache_model (qstr::progs_enforcer_mdl);
	// precache_model ("progs/h_mega.mdl");
	bi::precache_model (qstr::progs_h_mega_mdl);
	// precache_model ("progs/laser.mdl");
	bi::precache_model (qstr::progs_laser_mdl);
	// precache_sound ("enforcer/death1.wav");
	bi::precache_sound (qstr::enforcer_death1_wav);
	// precache_sound ("enforcer/enfire.wav");
	bi::precache_sound (qstr::enforcer_enfire_wav);
	// precache_sound ("enforcer/enfstop.wav");
	bi::precache_sound (qstr::enforcer_enfstop_wav);
	// precache_sound ("enforcer/idle1.wav");
	bi::precache_sound (qstr::enforcer_idle1_wav);
	// precache_sound ("enforcer/pain1.wav");
	bi::precache_sound (qstr::enforcer_pain1_wav);
	// precache_sound ("enforcer/pain2.wav");
	bi::precache_sound (qstr::enforcer_pain2_wav);
	// precache_sound ("enforcer/sight1.wav");
	bi::precache_sound (qstr::enforcer_sight1_wav);
	// precache_sound ("enforcer/sight2.wav");
	bi::precache_sound (qstr::enforcer_sight2_wav);
	// precache_sound ("enforcer/sight3.wav");
	bi::precache_sound (qstr::enforcer_sight3_wav);
	// precache_sound ("enforcer/sight4.wav");
	bi::precache_sound (qstr::enforcer_sight4_wav);
	// precache_model ("progs/shambler.mdl");
	bi::precache_model (qstr::progs_shambler_mdl);
	// precache_model ("progs/s_light.mdl");
	bi::precache_model (qstr::progs_s_light_mdl);
	// precache_model ("progs/h_shams.mdl");
	bi::precache_model (qstr::progs_h_shams_mdl);
	// precache_model ("progs/bolt.mdl");
	bi::precache_model (qstr::progs_bolt_mdl);
	// precache_sound ("shambler/sattck1.wav");
	bi::precache_sound (qstr::shambler_sattck1_wav);
	// precache_sound ("shambler/sboom.wav");
	bi::precache_sound (qstr::shambler_sboom_wav);
	// precache_sound ("shambler/sdeath.wav");
	bi::precache_sound (qstr::shambler_sdeath_wav);
	// precache_sound ("shambler/shurt2.wav");
	bi::precache_sound (qstr::shambler_shurt2_wav);
	// precache_sound ("shambler/sidle.wav");
	bi::precache_sound (qstr::shambler_sidle_wav);
	// precache_sound ("shambler/ssight.wav");
	bi::precache_sound (qstr::shambler_ssight_wav);
	// precache_sound ("shambler/melee1.wav");
	bi::precache_sound (qstr::shambler_melee1_wav);
	// precache_sound ("shambler/melee2.wav");
	bi::precache_sound (qstr::shambler_melee2_wav);
	// precache_sound ("shambler/smack.wav");
	bi::precache_sound (qstr::shambler_smack_wav);
	// precache_model ("progs/shalrath.mdl");
	bi::precache_model (qstr::progs_shalrath_mdl);
	// precache_model ("progs/h_shal.mdl");
	bi::precache_model (qstr::progs_h_shal_mdl);
	// precache_model ("progs/v_spike.mdl");
	bi::precache_model (qstr::progs_v_spike_mdl);
	// precache_sound ("shalrath/attack.wav");
	bi::precache_sound (qstr::shalrath_attack_wav);
	// precache_sound ("shalrath/attack2.wav");
	bi::precache_sound (qstr::shalrath_attack2_wav);
	// precache_sound ("shalrath/death.wav");
	bi::precache_sound (qstr::shalrath_death_wav);
	// precache_sound ("shalrath/idle.wav");
	bi::precache_sound (qstr::shalrath_idle_wav);
	// precache_sound ("shalrath/pain.wav");
	bi::precache_sound (qstr::shalrath_pain_wav);
	// precache_sound ("shalrath/sight.wav");
	bi::precache_sound (qstr::shalrath_sight_wav);
	// precache_model ("progs/wizard.mdl");
	bi::precache_model (qstr::progs_wizard_mdl);
	// precache_model ("progs/h_wizard.mdl");
	bi::precache_model (qstr::progs_h_wizard_mdl);
	// precache_model ("progs/w_spike.mdl");
	bi::precache_model (qstr::progs_w_spike_mdl);
	// precache_sound ("wizard/hit.wav");  // used by c code
	bi::precache_sound (qstr::wizard_hit_wav);
	// precache_sound ("wizard/wattack.wav");
	bi::precache_sound (qstr::wizard_wattack_wav);
	// precache_sound ("wizard/wdeath.wav");
	bi::precache_sound (qstr::wizard_wdeath_wav);
	// precache_sound ("wizard/widle1.wav");
	bi::precache_sound (qstr::wizard_widle1_wav);
	// precache_sound ("wizard/widle2.wav");
	bi::precache_sound (qstr::wizard_widle2_wav);
	// precache_sound ("wizard/wpain.wav");
	bi::precache_sound (qstr::wizard_wpain_wav);
	// precache_sound ("wizard/wsight.wav");
	bi::precache_sound (qstr::wizard_wsight_wav);
	// precache_model ("progs/zombie.mdl");
	bi::precache_model (qstr::progs_zombie_mdl);
	// precache_model ("progs/h_zombie.mdl");
	bi::precache_model (qstr::progs_h_zombie_mdl);
	// precache_model ("progs/zom_gib.mdl");
	bi::precache_model (qstr::progs_zom_gib_mdl);
	// precache_sound ("zombie/z_idle.wav");
	bi::precache_sound (qstr::zombie_z_idle_wav);
	// precache_sound ("zombie/z_idle1.wav");
	bi::precache_sound (qstr::zombie_z_idle1_wav);
	// precache_sound ("zombie/z_shot1.wav");
	bi::precache_sound (qstr::zombie_z_shot1_wav);
	// precache_sound ("zombie/z_gib.wav");
	bi::precache_sound (qstr::zombie_z_gib_wav);
	// precache_sound ("zombie/z_pain.wav");
	bi::precache_sound (qstr::zombie_z_pain_wav);
	// precache_sound ("zombie/z_pain1.wav");
	bi::precache_sound (qstr::zombie_z_pain1_wav);
	// precache_sound ("zombie/z_fall.wav");
	bi::precache_sound (qstr::zombie_z_fall_wav);
	// precache_sound ("zombie/z_miss.wav");
	bi::precache_sound (qstr::zombie_z_miss_wav);
	// precache_sound ("zombie/z_hit.wav");
	bi::precache_sound (qstr::zombie_z_hit_wav);
	// precache_sound ("zombie/idle_w2.wav");
	bi::precache_sound (qstr::zombie_idle_w2_wav);
	// precache_model ("maps/b_shell1.bsp");
	bi::precache_model (qstr::maps_b_shell1_bsp);
	// precache_model ("maps/b_shell0.bsp");
	bi::precache_model (qstr::maps_b_shell0_bsp);
	// precache_model ("maps/b_nail1.bsp");
	bi::precache_model (qstr::maps_b_nail1_bsp);
	// precache_model ("maps/b_nail0.bsp");
	bi::precache_model (qstr::maps_b_nail0_bsp);
	// precache_model ("maps/b_rock1.bsp");
	bi::precache_model (qstr::maps_b_rock1_bsp);
	// precache_model ("maps/b_rock0.bsp");
	bi::precache_model (qstr::maps_b_rock0_bsp);
	// precache_model ("maps/b_batt1.bsp");
	bi::precache_model (qstr::maps_b_batt1_bsp);
	// precache_model ("maps/b_batt0.bsp");
	bi::precache_model (qstr::maps_b_batt0_bsp);
	// precache_model("maps/b_bh10.bsp"); // rotten health
	bi::precache_model (qstr::maps_b_bh10_bsp);
	// precache_sound("items/r_item1.wav");
	bi::precache_sound (qstr::items_r_item1_wav);
	// precache_model("maps/b_bh25.bsp"); // regular health
	bi::precache_model (qstr::maps_b_bh25_bsp);
	// precache_sound("items/health1.wav");
	bi::precache_sound (qstr::items_health1_wav);
	// precache_model ("progs/armor.mdl"); // regular armor
	bi::precache_model (qstr::progs_armor_mdl);
	// precache_model ("progs/quaddama.mdl");
	bi::precache_model (qstr::progs_quaddama_mdl);
	// precache_sound ("items/damage.wav");
	bi::precache_sound (qstr::items_damage_wav);
	// precache_sound ("items/damage2.wav");
	bi::precache_sound (qstr::items_damage2_wav);
	// precache_sound ("items/damage3.wav");
	bi::precache_sound (qstr::items_damage3_wav);
	// precache_model ("progs/invulner.mdl");
	bi::precache_model (qstr::progs_invulner_mdl);
	// precache_sound ("items/protect.wav");
	bi::precache_sound (qstr::items_protect_wav);
	// precache_sound ("items/protect2.wav");
	bi::precache_sound (qstr::items_protect2_wav);
	// precache_sound ("items/protect3.wav");
	bi::precache_sound (qstr::items_protect3_wav);
	// precache_sound("horde/nyom.wav");
	bi::precache_sound (qstr::horde_nyom_wav);
	// if (world.worldtype == 0 || world.worldtype == 3)
	if (E (G->world)->worldtype == 0.0f || E (G->world)->worldtype == 3.0f)
	{
		// precache_sound ("misc/medkey.wav");
		bi::precache_sound (qstr::misc_medkey_wav);
		// precache_model("progs/w_g_key.mdl"); // gold key
		bi::precache_model (qstr::progs_w_g_key_mdl);
		// precache_model("progs/w_s_key.mdl"); // silver key
		bi::precache_model (qstr::progs_w_s_key_mdl);
	}
	// if (world.worldtype == 1)
	if (E (G->world)->worldtype == 1.0f)
	{
		// precache_sound ("misc/runekey.wav");
		bi::precache_sound (qstr::misc_runekey_wav);
		// precache_model ("progs/m_g_key.mdl");
		bi::precache_model (qstr::progs_m_g_key_mdl);
		// precache_model ("progs/m_s_key.mdl");
		bi::precache_model (qstr::progs_m_s_key_mdl);
	}
	// if (world.worldtype == 2)
	if (E (G->world)->worldtype == 2.0f)
	{
		// precache_sound ("misc/basekey.wav");
		bi::precache_sound (qstr::misc_basekey_wav);
		// precache_model ("progs/b_g_key.mdl");
		bi::precache_model (qstr::progs_b_g_key_mdl);
		// precache_model ("progs/b_s_key.mdl");
		bi::precache_model (qstr::progs_b_s_key_mdl);
	}
	// };
}

// vr_mg_horde.qc:448
Ent MGH_SpawnMonster (Str class_, glm::vec3 org, glm::vec3 v0)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MGH_SpawnMonster);
	float k;
	int manager, monster, kindSpawn;
	// entity manager = self, monster = spawn(); self = monster;
	manager = G->self.ofs ();
	monster = bi::spawn ().ofs ();
	G->self = Ent (monster);
	// monster.angles = temp_angles; setorigin(monster, org + '0 0 32');
	Ent (monster).set (&qfields::angles, v0);
	bi::setorigin (Ent (monster), org + glm::vec3 (0.0f, 0.0f, 32.0f));
	// float k = VR_WaveKind_ByName(class); // (the wave kinds' table, vr_arena.qc: id's monsters' spawns)
	k = qc::VR_WaveKind_ByName (class_);
	// if(k < 0) { remove(monster); self = manager; return world; }
	if (k < 0.0f)
	{
		bi::remove (Ent (monster));
		G->self = Ent (manager);
		return G->world;
	}
	// monster.classname = VR_WAVE_KINDS[k].classname;
	qc::ArrayGet_VR_WAVE_KINDS ((k * 4.0f) + 1.0f);
	Ent (monster).set (&qfields::classname, game::Str (I (OFS_RETURN)));
	// void() kindSpawn = VR_WAVE_KINDS[k].spawn;
	kindSpawn = (qc::ArrayGet_VR_WAVE_KINDS ((k * 4.0f) + 2.0f), I (OFS_RETURN));
	// kindSpawn();
	QCALLD (kindSpawn);
	// monster.MGH_category = MGH_CATEGORY_MONSTER;
	Ent (monster).set (&qfields::MGH_category, game::Str (G->MGH_CATEGORY_MONSTER_));
	// monster.MGH_start = monster.think;
	Ent (monster).set (&qfields::MGH_start, E (monster)->think);
	// monster.think = MGH_MonsterStart; monster.nextthink = time + 0.1;
	Ent (monster).set (&qfields::think, G->MGH_MonsterStart);
	Ent (monster).set (&qfields::nextthink, G->time + 0.100000001f);
	// monster.owner = manager;
	Ent (monster).set (&qfields::owner, Ent (manager));
	// if(class == "zombie") total_monsters--;
	if (QCPP_SEQ (class_, qstr::zombie))
	{
		G->total_monsters = G->total_monsters + -1.0f;
	}
	// self = manager; return monster;
	G->self = Ent (manager);
	return Ent (monster);
}

// vr_mg_horde.qc:463
void MGH_MonsterStart ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MGH_MonsterStart);
	// self.MGH_start();
	QCALLD (E (G->self)->MGH_start);
	// self.enemy = MGH_HordeFindTarget();
	I (OFS_RETURN) = qc::MGH_HordeFindTarget ().ofs ();
	game::self ().set (&qfields::enemy, Ent (I (OFS_RETURN)));
	// if(self.enemy) { self.think = FoundTarget; self.nextthink = time + 0.1; }
	if (E (G->self)->enemy)
	{
		game::self ().set (&qfields::think, G->FoundTarget);
		game::self ().set (&qfields::nextthink, G->time + 0.100000001f);
	}
	// };
}

// vr_mg_horde.qc:470
void MGH_horde_ammo_touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MGH_horde_ammo_touch);
	float t2 = F (77502); // (read before written on a path: the VM's slot)
	float t3 = F (77503); // (read before written on a path: the VM's slot)
	int t0, t, t1;
	// if (other.classname != "player")
	if (QI (QCPP_SNE (E (G->other)->classname, qstr::player)))
	{
		// return;
		return;
	}
	// if (other.health <= 0)
	if (E (G->other)->health <= 0.0f)
	{
		// return;
		return;
	}
	// if (VR_Run_RefusesEnt(self)) return; // QVR: Melee Only, no rounds (vr_run_meleeonly.qc)
	t1 = QI (qc::VR_Run_RefusesEnt (G->self) != 0.0f);
	if (t1)
	{
		return;
	}
	// if (((self.weapon == 1) && (other.ammo_shells >= VR_MaxAmmo(other, AID_SHELLS))) || // shotgun
	t1 = QI (E (G->self)->weapon == 1.0f);
	if (t1)
	{
		t2 = E (G->other)->ammo_shells;
		t2 = t2 >= qc::VR_MaxAmmo (G->other, G->TRUE_);
	}
	t1 = QI (QF (t1) && t2);
	if (!t1)
	{
		// ((self.weapon == 2) && (other.ammo_nails >= VR_MaxAmmo(other, AID_NAILS))) || // nailgun
		t2 = E (G->self)->weapon == 2.0f;
		if (QI (t2))
		{
			t3 = E (G->other)->ammo_nails;
			t3 = t3 >= qc::VR_MaxAmmo (G->other, G->VR_ATT_DAGGER_);
		}
		t2 = t2 && t3;
	}
	t1 = QI (QF (t1) || t2);
	if (!t1)
	{
		// ((self.weapon == 3) && (other.ammo_rockets >= VR_MaxAmmo(other, AID_ROCKETS))) || // rockets
		t2 = E (G->self)->weapon == 3.0f;
		if (QI (t2))
		{
			t3 = E (G->other)->ammo_rockets;
			t3 = t3 >= qc::VR_MaxAmmo (G->other, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		}
		t2 = t2 && t3;
	}
	t1 = QI (QF (t1) || t2);
	if (!t1)
	{
		// ((self.weapon == 4) && (other.ammo_cells >= VR_MaxAmmo(other, AID_CELLS)))) // cells
		t2 = E (G->self)->weapon == 4.0f;
		if (QI (t2))
		{
			t3 = E (G->other)->ammo_cells;
			t3 = t3 >= qc::VR_MaxAmmo (G->other, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		}
		t2 = t2 && t3;
	}
	if (QF (t1) || t2)
	{
		// return;
		return;
	}
	// sprint(other, "You got ");
	qc::sprint (G->other, qstr::you_got);
	// sprint(other, self.netname);
	qc::sprint (G->other, Str (QI (E (G->self)->netname.bits ())));
	// sprint(other, "\n");
	qc::sprint (G->other, qstr::nl);
	// sound (other, CHAN_ITEM, "weapons/lock4.wav", 1, ATTN_NORM);
	qc::sound (G->other, G->QVR_HS_LEFT_SHOULDER_HOLSTER_, qstr::weapons_lock4_wav, 1.0f, G->TRUE_);
	// stuffcmd (other, "bf\n");
	qc::stuffcmd (G->other, qstr::bf_nl);
	// temp_player = VR_Player();
	t0 = bi::find (G->world, fld::classname, qstr::player).ofs ();
	// while(temp_player)
	for (;;)
	{
		frame.loop ();
		if (!t0)
			break;
		// if (temp_player.health > 0) // only give ammo to living players
		if (E (t0)->health > 0.0f)
		{
			// if (self.weapon == 1) // shotgun
			switch (qcpp_case (E (G->self)->weapon))
			{
				case 1:
					// temp_player.ammo_shells += self.aflag;
					t1 = QI (E (t0)->ammo_shells + E (G->self)->aflag);
					Ent (t0).set (&qfields::ammo_shells, QF (t1));
					// else if (self.weapon == 2) // spikes
					break;
				case 2:
					// temp_player.ammo_nails += self.aflag;
					t1 = QI (E (t0)->ammo_nails + E (G->self)->aflag);
					Ent (t0).set (&qfields::ammo_nails, QF (t1));
					// else if (self.weapon == 3) // rockets
					break;
				case 3:
					// temp_player.ammo_rockets += self.aflag;
					t1 = QI (E (t0)->ammo_rockets + E (G->self)->aflag);
					Ent (t0).set (&qfields::ammo_rockets, QF (t1));
					// else if (self.weapon == 4) // cells
					break;
				case 4:
					// temp_player.ammo_cells += self.aflag;
					t1 = QI (E (t0)->ammo_cells + E (G->self)->aflag);
					Ent (t0).set (&qfields::ammo_cells, QF (t1));
					break;
			}
			// t = other;
			t = G->other.ofs ();
			// other = temp_player;
			G->other = Ent (t0);
			// bound_other_ammo();
			qc::bound_other_ammo ();
			// other = t;
			G->other = Ent (t);
			// t = self;
			t = G->self.ofs ();
			// self = temp_player;
			G->self = Ent (t0);
			// W_SetCurrentAmmo();
			qc::W_SetCurrentAmmo (game::self ());
			// self = t;
			G->self = Ent (t);
		}
		// temp_player = VR_NextPlayer(temp_player);
		t0 = bi::find (Ent (t0), fld::classname, qstr::player).ofs ();
	}
	// }
	// self.model = string_null;
	game::self ().set (&qfields::model, G->string_null);
	// self.solid = SOLID_NOT;
	game::self ().set (&qfields::solid, 0.0f);
	// self.MGH_pickup_spawn.think = MGH_SpawnAmmo;
	Ent (E (G->self)->MGH_pickup_spawn).set (&qfields::think, G->MGH_SpawnAmmo);
	// self.MGH_pickup_spawn.nextthink = time + MGH_HORDE_AMMO_RESPAWN_DELAY;
	Ent (E (G->self)->MGH_pickup_spawn).set (&qfields::nextthink, G->time + G->VR_MELEE_JUMP_);
	// VR_Carry_Forget(self); remove(self);
	qc::VR_Carry_Forget (G->self);
	bi::remove (G->self);
	// };
}

// vr_mg_horde.qc:537
void MGH_horde_health_touch (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MGH_horde_health_touch);
	int t0;
	// if (other.classname != "player")
	if (QI (QCPP_SNE (E (G->other)->classname, qstr::player)))
	{
		// return;
		return;
	}
	// if (!T_Heal(other, self.healamount, 0))
	t0 = QI (qc::T_Heal (G->other, self->healamount, 0.0f));
	if (!t0)
	{
		// return;
		return;
	}
	// sprint(other, sprintf("You got %g health\n", self.healamount));
	bi::sprintf (qstr::you_got_g_health_nl, self->healamount);
	qc::sprint (G->other, Str (QI (F (OFS_RETURN))));
	// sound(other, CHAN_ITEM, self.noise, 1, ATTN_NORM);
	qc::sound (G->other, G->QVR_HS_LEFT_SHOULDER_HOLSTER_, self->noise, 1.0f, G->TRUE_);
	// stuffcmd (other, "bf\n");
	qc::stuffcmd (G->other, qstr::bf_nl);
	// self.model = string_null;
	self.set (&qfields::model, G->string_null);
	// self.solid = SOLID_NOT;
	self.set (&qfields::solid, 0.0f);
	// self.MGH_pickup_spawn.wait = FALSE;
	self->MGH_pickup_spawn.set (&qfields::wait, 0.0f);
	// VR_Carry_Forget(self); remove(self);
	qc::VR_Carry_Forget (self);
	bi::remove (self);
	// };
}

// vr_mg_horde.qc:557
void MGH_horde_armor_touch (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MGH_horde_armor_touch);
	float type, value, bit, ternary, ternary_77503, t0;
	// local float type = 0, value = 0, bit = 0;
	type = 0.0f;
	value = 0.0f;
	bit = 0.0f;
	// if (other.health <= 0)
	if (E (G->other)->health <= 0.0f)
	{
		// return;
		return;
	}
	// if (other.classname != "player")
	if (QI (QCPP_SNE (E (G->other)->classname, qstr::player)))
	{
		// return;
		return;
	}
	// if (self.classname == "item_armor1")
	if (QCPP_SEQ (self->classname, qstr::item_armor1))
	{
		// type = 0.3;
		type = 0.300000012f;
		// value = 100;
		value = 100.0f;
		// bit = IT_ARMOR1;
		bit = G->QVR_VRBITS0_MAINHAND_PREVRELOADFLICKING_;
	}
	// if (self.classname == "item_armor2")
	if (QCPP_SEQ (self->classname, qstr::item_armor2))
	{
		// type = 0.6;
		type = 0.600000024f;
		// value = 150;
		value = 150.0f;
		// bit = IT_ARMOR2;
		bit = G->QVR_VRBITS0_HANDSTRACKED_;
	}
	// if (self.classname == "item_armorInv")
	if (QCPP_SEQ (self->classname, qstr::item_armorinv))
	{
		// type = 0.8;
		type = 0.800000012f;
		// value = 200;
		value = 200.0f;
		// bit = IT_ARMOR3;
		bit = G->FL_FORCEGRABBABLE_;
	}
	// if (other.armortype*other.armorvalue >= type*value)
	t0 = E (G->other)->armortype * E (G->other)->armorvalue;
	if (t0 >= (type * value))
	{
		// return;
		return;
	}
	// other.armortype = type;
	G->other.set (&qfields::armortype, type);
	// other.armorvalue = value;
	G->other.set (&qfields::armorvalue, value);
	// VR_ItemUtil_EntDelItem(other, IID_ARMOR1); VR_ItemUtil_EntDelItem(other, IID_ARMOR2); VR_ItemUtil_EntDelItem(other, IID_ARMOR3); VR_ItemUtil_EntAddItem(other, b
	qc::VR_ItemUtil_EntDelItem (G->other, G->TRUE_);
	qc::VR_ItemUtil_EntDelItem (G->other, G->VR_ATT_DAGGER_);
	qc::VR_ItemUtil_EntDelItem (G->other, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	if (bit == G->QVR_VRBITS0_MAINHAND_PREVRELOADFLICKING_)
	{
		ternary = G->TRUE_;
	}
	else
	{
		if (bit == G->QVR_VRBITS0_HANDSTRACKED_)
		{
			ternary_77503 = G->VR_ATT_DAGGER_;
		}
		else
		{
			ternary_77503 = G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
		}
		ternary = ternary_77503;
	}
	qc::VR_ItemUtil_EntAddItem (G->other, ternary);
	// self.solid = SOLID_NOT;
	self.set (&qfields::solid, 0.0f);
	// self.model = string_null;
	self.set (&qfields::model, G->string_null);
	// sprint(other, "You got armor\n");
	qc::sprint (G->other, qstr::you_got_armor_nl);
	// sound(other, CHAN_ITEM, "items/armor1.wav", 1, ATTN_NORM);
	qc::sound (G->other, G->QVR_HS_LEFT_SHOULDER_HOLSTER_, qstr::items_armor1_wav, 1.0f, G->TRUE_);
	// stuffcmd (other, "bf\n");
	qc::stuffcmd (G->other, qstr::bf_nl);
	// self.MGH_pickup_spawn.wait = FALSE;
	self->MGH_pickup_spawn.set (&qfields::wait, 0.0f);
	// VR_Carry_Forget(self); remove(self);
	qc::VR_Carry_Forget (self);
	bi::remove (self);
	// };
}

// vr_mg_horde.qc:601
void MGH_horde_print_keys ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MGH_horde_print_keys);
	// dprint(ftos(MGH_keys_silver));
	// dprint(" silver keys : ");
	// dprint(ftos(MGH_keys_gold));
	// dprint(" gold keys\n");
	game::dprint (G->MGH_keys_silver, qstr::silver_keys, G->MGH_keys_gold, qstr::gold_keys_nl);
	// };
}

// vr_mg_horde.qc:609
void MGH_horde_set_keys (Ent p0)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MGH_horde_set_keys);
	float t0 = p0.bits ();
	// VR_ItemUtil_EntDelItem(temp_player, IID_KEY1); VR_ItemUtil_EntDelItem(temp_player, IID_KEY2);
	qc::VR_ItemUtil_EntDelItem (Ent (QI (t0)), G->AID_LAVA_NAILS_);
	qc::VR_ItemUtil_EntDelItem (Ent (QI (t0)), G->QVR_HS_RIGHT_HIP_HOLSTER_);
	// if (MGH_keys_silver > 0)
	if (G->MGH_keys_silver > 0.0f)
	{
		// VR_ItemUtil_EntAddItem(temp_player, IID_KEY1);
		qc::VR_ItemUtil_EntAddItem (Ent (QI (t0)), G->AID_LAVA_NAILS_);
	}
	// if (MGH_keys_gold > 0)
	if (G->MGH_keys_gold > 0.0f)
	{
		// VR_ItemUtil_EntAddItem(temp_player, IID_KEY2);
		qc::VR_ItemUtil_EntAddItem (Ent (QI (t0)), G->QVR_HS_RIGHT_HIP_HOLSTER_);
	}
	// };
}

// vr_mg_horde.qc:623
void MGH_horde_key_set_all (float key_item, float xGive)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MGH_horde_key_set_all);
	float ternary, ternary_77503;
	int t0;
	// temp_player = VR_Player();
	t0 = bi::find (G->world, fld::classname, qstr::player).ofs ();
	// while (temp_player)
	for (;;)
	{
		frame.loop ();
		if (!t0)
			break;
		// if (xGive)
		if (xGive != 0.0f)
		{
			// VR_ItemUtil_EntAddItem(temp_player, key_item == IT_KEY1 ? IID_KEY1 : IID_KEY2);
			if (key_item == G->SPAWNFLAG_SF_AI_BBOX_CHECK_)
			{
				ternary = G->AID_LAVA_NAILS_;
			}
			else
			{
				ternary = G->QVR_HS_RIGHT_HIP_HOLSTER_;
			}
			qc::VR_ItemUtil_EntAddItem (Ent (t0), ternary);
			// else
			// VR_ItemUtil_EntDelItem(temp_player, key_item == IT_KEY1 ? IID_KEY1 : IID_KEY2);
		}
		else
		{
			if (key_item == G->SPAWNFLAG_SF_AI_BBOX_CHECK_)
			{
				ternary_77503 = G->AID_LAVA_NAILS_;
			}
			else
			{
				ternary_77503 = G->QVR_HS_RIGHT_HIP_HOLSTER_;
			}
			qc::VR_ItemUtil_EntDelItem (Ent (t0), ternary_77503);
			// temp_player = VR_NextPlayer(temp_player);
		}
		t0 = bi::find (Ent (t0), fld::classname, qstr::player).ofs ();
	}
	// }
	// MGH_horde_print_keys();
	qc::MGH_horde_print_keys ();
	// };
}

// vr_mg_horde.qc:639
void MGH_horde_key_give_all (float key_item)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MGH_horde_key_give_all);
	// void(float key_item) MGH_horde_key_give_all = { MGH_horde_key_set_all(key_item, TRUE); };
	qc::MGH_horde_key_set_all (key_item, G->TRUE_);
}

// vr_mg_horde.qc:640
void MGH_horde_key_remove_all (float key_item)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MGH_horde_key_remove_all);
	// void(float key_item) MGH_horde_key_remove_all = { MGH_horde_key_set_all(key_item, FALSE); };
	qc::MGH_horde_key_set_all (key_item, G->cVR_OffHand);
}

// vr_mg_horde.qc:643
void MGH_horde_key_give (float key_item)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MGH_horde_key_give);
	// if (key_item & IT_KEY1)
	if ((float)((int)key_item & (int)G->SPAWNFLAG_SF_AI_BBOX_CHECK_) != 0.0f)
	{
		// MGH_keys_silver++;
		G->MGH_keys_silver = G->MGH_keys_silver + 1.0f;
		// if (MGH_keys_silver == 1)
		if (G->MGH_keys_silver == 1.0f)
		{
			// MGH_horde_key_give_all(IT_KEY1);
			qc::MGH_horde_key_give_all (G->SPAWNFLAG_SF_AI_BBOX_CHECK_);
		}
		// else if (key_item & IT_KEY2)
	}
	else if ((float)((int)key_item & (int)G->QVR_VRBITS0_MAINHAND_BUSY_) != 0.0f)
	{
		// MGH_keys_gold++;
		G->MGH_keys_gold = G->MGH_keys_gold + 1.0f;
		// if (MGH_keys_gold == 1)
		if (G->MGH_keys_gold == 1.0f)
		{
			// MGH_horde_key_give_all(IT_KEY2);
			qc::MGH_horde_key_give_all (G->QVR_VRBITS0_MAINHAND_BUSY_);
		}
		// MGH_horde_print_keys();
	}
	qc::MGH_horde_print_keys ();
	// }
}

// vr_mg_horde.qc:660
void MGH_horde_key_spend (float key_item)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MGH_horde_key_spend);
	// if (key_item & IT_KEY1)
	if ((float)((int)key_item & (int)G->SPAWNFLAG_SF_AI_BBOX_CHECK_) != 0.0f)
	{
		// if(MGH_keys_silver <= 0) return; MGH_keys_silver--;
		if (G->MGH_keys_silver <= 0.0f)
		{
			return;
		}
		G->MGH_keys_silver = G->MGH_keys_silver + -1.0f;
		// if (MGH_keys_silver == 0)
		if (G->MGH_keys_silver == 0.0f)
		{
			// MGH_horde_key_remove_all(IT_KEY1);
			qc::MGH_horde_key_remove_all (G->SPAWNFLAG_SF_AI_BBOX_CHECK_);
		}
		// else if (key_item & IT_KEY2)
	}
	else if ((float)((int)key_item & (int)G->QVR_VRBITS0_MAINHAND_BUSY_) != 0.0f)
	{
		// if(MGH_keys_gold <= 0) return; MGH_keys_gold--;
		if (G->MGH_keys_gold <= 0.0f)
		{
			return;
		}
		G->MGH_keys_gold = G->MGH_keys_gold + -1.0f;
		// if (MGH_keys_gold == 0)
		if (G->MGH_keys_gold == 0.0f)
		{
			// MGH_horde_key_remove_all(IT_KEY2);
			qc::MGH_horde_key_remove_all (G->QVR_VRBITS0_MAINHAND_BUSY_);
		}
		// MGH_horde_print_keys();
	}
	qc::MGH_horde_print_keys ();
	// }
}

// vr_mg_horde.qc:677
void MGH_horde_key_touch (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MGH_horde_key_touch);
	// if (other.classname != "player")
	if (QI (QCPP_SNE (E (G->other)->classname, qstr::player)))
	{
		// return;
		return;
	}
	// if (other.health <= 0)
	if (E (G->other)->health <= 0.0f)
	{
		// return;
		return;
	}
	// sprint(other, "You got ");
	qc::sprint (G->other, qstr::you_got);
	// sprint(other, self.netname);
	qc::sprint (G->other, self->netname);
	// sprint(other, "\n");
	qc::sprint (G->other, qstr::nl);
	// sound (other, CHAN_ITEM, self.noise, 1, ATTN_NORM);
	qc::sound (G->other, G->QVR_HS_LEFT_SHOULDER_HOLSTER_, self->noise, 1.0f, G->TRUE_);
	// stuffcmd (other, "bf\n");
	qc::stuffcmd (G->other, qstr::bf_nl);
	// MGH_horde_key_give(self.items);
	qc::MGH_horde_key_give (self->items);
	// if (MGH_key_spawned)
	if (G->MGH_key_spawned != 0.0f)
	{
		// dprint("key triggers next wave\n");
		bi::dprint (qstr::key_triggers_next_wave_nl);
		// MGH_horde_ent.wait = TRUE;
		G->MGH_horde_ent.set (&qfields::wait, G->TRUE_);
		// MGH_horde_ent.think = MGH_Countdown;
		G->MGH_horde_ent.set (&qfields::think, G->MGH_Countdown);
		// MGH_horde_ent.nextthink = time;
		G->MGH_horde_ent.set (&qfields::nextthink, G->time);
		// else
		// dprint("key shouldn't trigger next wave!\n");
	}
	else
	{
		bi::dprint (qstr::key_shouldn_t_trigger_next_wave);
		// VR_Carry_Forget(self); remove(self);
	}
	qc::VR_Carry_Forget (self);
	bi::remove (self);
	// }
}

// vr_mg_horde.qc:716
void MGH_SpawnAmmo ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MGH_SpawnAmmo);
	const Ent self = game::self ();
	float r, is_big, t0;
	int item;
	glm::vec3 pos;
	// pos = self.origin;
	pos = self->origin;
	// item = spawn();
	item = bi::spawn ().ofs ();
	// is_big = (random() * 4) <= 1;
	t0 = qbi::random () * 4.0f;
	is_big = t0 <= 1.0f;
	// if (is_big)
	if (is_big != 0.0f)
	{
		// pos = pos - '16 16 0';
		pos = pos - glm::vec3 (16.0f, 16.0f, 0.0f);
		// else
		// pos = pos - '12 12 0';
	}
	else
	{
		pos = pos - glm::vec3 (12.0f, 12.0f, 0.0f);
		// r = random() * 20;
	}
	r = qbi::random () * 20.0f;
	// if (r <= 7) // shells
	if (r <= 7.0f)
	{
		// item.classname = "item_shells";
		Ent (item).set (&qfields::classname, qstr::item_shells);
		// if (is_big)
		if (is_big != 0.0f)
		{
			// setmodel (item, "maps/b_shell1.bsp");
			bi::setmodel (Ent (item), qstr::maps_b_shell1_bsp);
			// item.aflag = 40;
			Ent (item).set (&qfields::aflag, 40.0f);
			// else
			// setmodel (item, "maps/b_shell0.bsp");
		}
		else
		{
			bi::setmodel (Ent (item), qstr::maps_b_shell0_bsp);
			// item.aflag = 20;
			Ent (item).set (&qfields::aflag, 20.0f);
			// item.weapon = 1;
		}
		Ent (item).set (&qfields::weapon, 1.0f);
		// item.netname = "$qc_shells";
		Ent (item).set (&qfields::netname, qstr::qc_shells);
		// else if (r <= 14) // spikes
	}
	else if (r <= 14.0f)
	{
		// item.classname = "item_spikes";
		Ent (item).set (&qfields::classname, qstr::item_spikes);
		// if (is_big)
		if (is_big != 0.0f)
		{
			// setmodel (item, "maps/b_nail1.bsp");
			bi::setmodel (Ent (item), qstr::maps_b_nail1_bsp);
			// item.aflag = 50;
			Ent (item).set (&qfields::aflag, 50.0f);
			// else
			// setmodel (item, "maps/b_nail0.bsp");
		}
		else
		{
			bi::setmodel (Ent (item), qstr::maps_b_nail0_bsp);
			// item.aflag = 25;
			Ent (item).set (&qfields::aflag, 25.0f);
			// item.weapon = 2;
		}
		Ent (item).set (&qfields::weapon, 2.0f);
		// item.netname = "$qc_nails";
		Ent (item).set (&qfields::netname, qstr::qc_nails);
		// else if (r <= 17) // rockets
	}
	else if (r <= 17.0f)
	{
		// item.classname = "item_rockets";
		Ent (item).set (&qfields::classname, qstr::item_rockets);
		// if (is_big)
		if (is_big != 0.0f)
		{
			// setmodel (item, "maps/b_rock1.bsp");
			bi::setmodel (Ent (item), qstr::maps_b_rock1_bsp);
			// item.aflag = 10;
			Ent (item).set (&qfields::aflag, 10.0f);
			// else
			// setmodel (item, "maps/b_rock0.bsp");
		}
		else
		{
			bi::setmodel (Ent (item), qstr::maps_b_rock0_bsp);
			// item.aflag = 5;
			Ent (item).set (&qfields::aflag, 5.0f);
			// item.weapon = 3;
		}
		Ent (item).set (&qfields::weapon, 3.0f);
		// item.netname = "$qc_rockets";
		Ent (item).set (&qfields::netname, qstr::qc_rockets);
		// else // cells
		// item.classname = "item_cells";
	}
	else
	{
		Ent (item).set (&qfields::classname, qstr::item_cells);
		// if (is_big)
		if (is_big != 0.0f)
		{
			// setmodel (item, "maps/b_batt1.bsp");
			bi::setmodel (Ent (item), qstr::maps_b_batt1_bsp);
			// item.aflag = 12;
			Ent (item).set (&qfields::aflag, 12.0f);
			// else
			// setmodel (item, "maps/b_batt0.bsp");
		}
		else
		{
			bi::setmodel (Ent (item), qstr::maps_b_batt0_bsp);
			// item.aflag = 6;
			Ent (item).set (&qfields::aflag, 6.0f);
			// item.weapon = 4;
		}
		Ent (item).set (&qfields::weapon, 4.0f);
		// item.netname = "$qc_cells";
		Ent (item).set (&qfields::netname, qstr::qc_cells);
		// setorigin (item, pos + '0 0 1');
	}
	bi::setorigin (Ent (item), pos + glm::vec3 (0.0f, 0.0f, 1.0f));
	// setsize (item, '0 0 0', '32 32 56');
	bi::setsize (Ent (item), glm::vec3 (0.0f, 0.0f, 0.0f), glm::vec3 (32.0f, 32.0f, 56.0f));
	// item.MGH_pickup_spawn = self;
	Ent (item).set (&qfields::MGH_pickup_spawn, G->self);
	// self.wait = TRUE;
	self.set (&qfields::wait, G->TRUE_);
	// item.movetype = MOVETYPE_TOSS;
	Ent (item).set (&qfields::movetype, G->QVR_HS_RIGHT_HIP_HOLSTER_);
	// item.solid = SOLID_TRIGGER;
	Ent (item).set (&qfields::solid, G->TRUE_);
	// item.flags = FL_ITEM;
	Ent (item).set (&qfields::flags, G->QVR_VRBITS0_MAINHAND_RELOADING_);
	// item.touch = MGH_horde_ammo_touch; MGH_PlacePickup(item, 1);
	Ent (item).set (&qfields::touch, G->MGH_horde_ammo_touch);
	qc::MGH_PlacePickup (Ent (item), 1.0f);
	// MGH_SilentFog(pos + '0 0 8'); // added aug30
	qc::MGH_SilentFog (pos + glm::vec3 (0.0f, 0.0f, 8.0f));
	// }
}

// vr_mg_horde.qc:820
void MGH_SpawnItem ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MGH_SpawnItem);
	const Ent self = game::self ();
	float r, ternary;
	int item;
	glm::vec3 pos;
	// item = spawn();
	item = bi::spawn ().ofs ();
	// pos = self.origin; // set to origin, then offset as needed
	pos = self->origin;
	// r = random() * 6;
	r = qbi::random () * 6.0f;
	// if (r < 3) // rotten health
	if (r < 3.0f)
	{
		// item.classname = "item_health";
		Ent (item).set (&qfields::classname, qstr::item_health);
		// item.touch = MGH_horde_health_touch;
		Ent (item).set (&qfields::touch, G->MGH_horde_health_touch);
		// setmodel (item, "maps/b_bh10.bsp");
		bi::setmodel (Ent (item), qstr::maps_b_bh10_bsp);
		// item.noise = "items/r_item1.wav";
		Ent (item).set (&qfields::noise, qstr::items_r_item1_wav);
		// item.healamount = 15;
		Ent (item).set (&qfields::healamount, 15.0f);
		// item.healtype = 0;
		Ent (item).set (&qfields::healtype, 0.0f);
		// setsize (item, '0 0 0', '32 32 56');
		bi::setsize (Ent (item), glm::vec3 (0.0f, 0.0f, 0.0f), glm::vec3 (32.0f, 32.0f, 56.0f));
	}
	// if (r < 5) // regular health
	if (r < 5.0f)
	{
		// item.classname = "item_health";
		Ent (item).set (&qfields::classname, qstr::item_health);
		// item.touch = MGH_horde_health_touch;
		Ent (item).set (&qfields::touch, G->MGH_horde_health_touch);
		// setmodel (item, "maps/b_bh25.bsp");
		bi::setmodel (Ent (item), qstr::maps_b_bh25_bsp);
		// item.noise = "items/health1.wav";
		Ent (item).set (&qfields::noise, qstr::items_health1_wav);
		// item.healamount = 25;
		Ent (item).set (&qfields::healamount, 25.0f);
		// item.healtype = 1;
		Ent (item).set (&qfields::healtype, 1.0f);
		// setsize (item, '0 0 0', '32 32 56');
		bi::setsize (Ent (item), glm::vec3 (0.0f, 0.0f, 0.0f), glm::vec3 (32.0f, 32.0f, 56.0f));
		// pos = pos - '16 16 0';
		pos = pos - glm::vec3 (16.0f, 16.0f, 0.0f);
		// else // armor
		// item.classname = "item_armor1";
	}
	else
	{
		Ent (item).set (&qfields::classname, qstr::item_armor1);
		// item.touch = MGH_horde_armor_touch;
		Ent (item).set (&qfields::touch, G->MGH_horde_armor_touch);
		// item.armortype = 0.3;
		Ent (item).set (&qfields::armortype, 0.300000012f);
		// item.armorvalue = 100;
		Ent (item).set (&qfields::armorvalue, 100.0f);
		// setmodel (item, "progs/armor.mdl");
		bi::setmodel (Ent (item), qstr::progs_armor_mdl);
		// item.skin = 0;
		Ent (item).set (&qfields::skin, 0.0f);
		// setsize (item, '-16 -16 0', '16 16 56');
		bi::setsize (Ent (item), glm::vec3 (-16.0f, -16.0f, 0.0f), glm::vec3 (16.0f, 16.0f, 56.0f));
		// setorigin (item, pos + '0 0 1');
	}
	bi::setorigin (Ent (item), pos + glm::vec3 (0.0f, 0.0f, 1.0f));
	// item.MGH_pickup_spawn = self;
	Ent (item).set (&qfields::MGH_pickup_spawn, G->self);
	// self.wait = TRUE;
	self.set (&qfields::wait, G->TRUE_);
	// item.movetype = MOVETYPE_TOSS;
	Ent (item).set (&qfields::movetype, G->QVR_HS_RIGHT_HIP_HOLSTER_);
	// item.solid = SOLID_TRIGGER;
	Ent (item).set (&qfields::solid, G->TRUE_);
	// item.flags = FL_ITEM;
	Ent (item).set (&qfields::flags, G->QVR_VRBITS0_MAINHAND_RELOADING_);
	// MGH_SilentFog(pos + '0 0 8'); MGH_PlacePickup(item, item.classname == "item_health" ? 2 : 3);
	qc::MGH_SilentFog (pos + glm::vec3 (0.0f, 0.0f, 8.0f));
	if (QCPP_SEQ (E (item)->classname, qstr::item_health))
	{
		ternary = 2.0f;
	}
	else
	{
		ternary = 3.0f;
	}
	qc::MGH_PlacePickup (Ent (item), ternary);
	// };
}

// vr_mg_horde.qc:878
void MGH_SpawnKey (float is_gold)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MGH_SpawnKey);
	const Ent self = game::self ();
	float ternary;
	int item;
	// item = spawn();
	item = bi::spawn ().ofs ();
	// if (is_gold)
	if (is_gold != 0.0f)
	{
		// item.items = IT_KEY2;
		Ent (item).set (&qfields::items, G->QVR_VRBITS0_MAINHAND_BUSY_);
		// if (world.worldtype == 1)
		if (E (G->world)->worldtype == 1.0f)
		{
			// item.netname = "$qc_gold_runekey";
			Ent (item).set (&qfields::netname, qstr::qc_gold_runekey);
			// item.noise = "misc/runekey.wav";
			Ent (item).set (&qfields::noise, qstr::misc_runekey_wav);
			// setmodel (item, "progs/m_g_key.mdl");
			bi::setmodel (Ent (item), qstr::progs_m_g_key_mdl);
			// MGH_CenterprintAll("$qc_horde_gold_runekey_appears");
			qc::MGH_CenterprintAll (qstr::qc_horde_gold_runekey_appears);
			// else if (world.worldtype == 2)
		}
		else if (E (G->world)->worldtype == 2.0f)
		{
			// item.netname = "$qc_gold_keycard";
			Ent (item).set (&qfields::netname, qstr::qc_gold_keycard);
			// item.noise = "misc/basekey.wav";
			Ent (item).set (&qfields::noise, qstr::misc_basekey_wav);
			// setmodel (item, "progs/b_g_key.mdl");
			bi::setmodel (Ent (item), qstr::progs_b_g_key_mdl);
			// MGH_CenterprintAll("$qc_horde_gold_keycard_appears");
			qc::MGH_CenterprintAll (qstr::qc_horde_gold_keycard_appears);
			// else // assume medieval
			// item.netname = "$qc_gold_key";
		}
		else
		{
			Ent (item).set (&qfields::netname, qstr::qc_gold_key);
			// item.noise = "misc/medkey.wav";
			Ent (item).set (&qfields::noise, qstr::misc_medkey_wav);
			// setmodel (item, "progs/w_g_key.mdl");
			bi::setmodel (Ent (item), qstr::progs_w_g_key_mdl);
			// MGH_CenterprintAll("$qc_horde_gold_key_appears");
			qc::MGH_CenterprintAll (qstr::qc_horde_gold_key_appears);
			// else
			// item.items = IT_KEY1;
		}
	}
	else
	{
		Ent (item).set (&qfields::items, G->SPAWNFLAG_SF_AI_BBOX_CHECK_);
		// if (world.worldtype == 1)
		if (E (G->world)->worldtype == 1.0f)
		{
			// item.netname = "$qc_silver_runekey";
			Ent (item).set (&qfields::netname, qstr::qc_silver_runekey);
			// item.noise = "misc/runekey.wav";
			Ent (item).set (&qfields::noise, qstr::misc_runekey_wav);
			// setmodel (item, "progs/m_s_key.mdl");
			bi::setmodel (Ent (item), qstr::progs_m_s_key_mdl);
			// MGH_CenterprintAll("$qc_horde_silver_runekey_appears");
			qc::MGH_CenterprintAll (qstr::qc_horde_silver_runekey_appears);
			// else if (world.worldtype == 2)
		}
		else if (E (G->world)->worldtype == 2.0f)
		{
			// item.netname = "$qc_silver_keycard";
			Ent (item).set (&qfields::netname, qstr::qc_silver_keycard);
			// item.noise = "misc/basekey.wav";
			Ent (item).set (&qfields::noise, qstr::misc_basekey_wav);
			// setmodel (item, "progs/b_s_key.mdl");
			bi::setmodel (Ent (item), qstr::progs_b_s_key_mdl);
			// MGH_CenterprintAll("$qc_horde_silver_keycard_appears");
			qc::MGH_CenterprintAll (qstr::qc_horde_silver_keycard_appears);
			// else // assume medieval
			// item.netname = "$qc_silver_key";
		}
		else
		{
			Ent (item).set (&qfields::netname, qstr::qc_silver_key);
			// item.noise = "misc/medkey.wav";
			Ent (item).set (&qfields::noise, qstr::misc_medkey_wav);
			// setmodel (item, "progs/w_s_key.mdl");
			bi::setmodel (Ent (item), qstr::progs_w_s_key_mdl);
			// MGH_CenterprintAll("$qc_horde_silver_key_appears");
			qc::MGH_CenterprintAll (qstr::qc_horde_silver_key_appears);
			// setsize (item, '-16 -16 -25', '16 16 32');
		}
	}
	bi::setsize (Ent (item), glm::vec3 (-16.0f, -16.0f, -25.0f), glm::vec3 (16.0f, 16.0f, 32.0f));
	// item.touch = MGH_horde_key_touch; item.vr_itemId=is_gold ? IID_KEY2 : IID_KEY1;
	Ent (item).set (&qfields::touch, G->MGH_horde_key_touch);
	if (is_gold != 0.0f)
	{
		ternary = G->QVR_HS_RIGHT_HIP_HOLSTER_;
	}
	else
	{
		ternary = G->AID_LAVA_NAILS_;
	}
	Ent (item).set (&qfields::vr_itemId, ternary);
	// item.target = "horde_manager"; // when used, retrigger the horde manager
	Ent (item).set (&qfields::target, qstr::horde_manager);
	// item.flags = FL_ITEM;  // make extra wide
	Ent (item).set (&qfields::flags, G->QVR_VRBITS0_MAINHAND_RELOADING_);
	// item.solid = SOLID_TRIGGER;
	Ent (item).set (&qfields::solid, G->TRUE_);
	// item.movetype = MOVETYPE_TOSS;
	Ent (item).set (&qfields::movetype, G->QVR_HS_RIGHT_HIP_HOLSTER_);
	// setorigin (item, self.origin + '0 0 32');
	bi::setorigin (Ent (item), self->origin + glm::vec3 (0.0f, 0.0f, 32.0f));
	// item.velocity = '0 0 255';
	Ent (item).set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 255.0f));
	// if (world.worldtype != 1)
	if (E (G->world)->worldtype != 1.0f)
	{
		// item.effects = EF_BRIGHTLIGHT;
		Ent (item).set (&qfields::effects, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	}
	// spawn_tfog(item.origin);
	qc::spawn_tfog (E (item)->origin);
	// MGH_key_spawned = 1; MGH_PlacePickup(item, 4);
	G->MGH_key_spawned = 1.0f;
	qc::MGH_PlacePickup (Ent (item), 4.0f);
	// };
}

// vr_mg_horde.qc:960
void MGH_SpawnGoldKey ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MGH_SpawnGoldKey);
	// MGH_SpawnKey(TRUE);
	qc::MGH_SpawnKey (G->TRUE_);
	// };
}

// vr_mg_horde.qc:965
void MGH_SpawnSilverKey ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MGH_SpawnSilverKey);
	// MGH_SpawnKey(FALSE);
	qc::MGH_SpawnKey (G->cVR_OffHand);
	// };
}

// vr_mg_horde.qc:976
void MGH_GetKey (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MGH_GetKey);
	int t, l;
	// t = find(world, classname, "info_horde_key");
	t = bi::find (G->world, fld::classname, qstr::info_horde_key).ofs ();
	// l = t; // save ref for later
	l = t;
	// if (t == world)
	if (t == G->world.ofs ())
	{
		// dprint("ERROR: No info_horde_key!\n");
		bi::dprint (qstr::error_no_info_horde_key_nl);
		// self.think = MGH_Countdown;
		self.set (&qfields::think, G->MGH_Countdown);
		// self.nextthink = time + 4;
		self.set (&qfields::nextthink, G->time + 4.0f);
		// return;
		return;
	}
	// while(t != world)
	for (;;)
	{
		frame.loop ();
		if (!(t != G->world.ofs ()))
			break;
		// if (self.wave <= 3) // looking for MGH_KEY_FIRST
		if (self->wave <= 3.0f)
		{
			// if (t.spawnflags & MGH_KEY_FIRST)
			if (!((float)((int)E (t)->spawnflags & (int)G->TRUE_) != 0.0f))
				goto s153306;
			// t.think = MGH_SpawnSilverKey;
			Ent (t).set (&qfields::think, G->MGH_SpawnSilverKey);
			// t.nextthink = time;
			Ent (t).set (&qfields::nextthink, G->time);
			// return;
			return;
		}
		// else if (self.wave <= 6) // looking for MGH_KEY_SECOND
		if (self->wave <= 6.0f)
		{
			// if (t.spawnflags & MGH_KEY_SECOND)
			if (!((float)((int)E (t)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f))
				goto s153306;
			// t.think = MGH_SpawnSilverKey;
			Ent (t).set (&qfields::think, G->MGH_SpawnSilverKey);
			// t.nextthink = time;
			Ent (t).set (&qfields::nextthink, G->time);
			// return;
			return;
		}
		// else if (self.wave <= 9) // looking for MGH_KEY_THIRD
		if (self->wave <= 9.0f)
		{
			// if (t.spawnflags & MGH_KEY_THIRD)
			if (!((float)((int)E (t)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f))
				goto s153306;
			// t.think = MGH_SpawnGoldKey;
			Ent (t).set (&qfields::think, G->MGH_SpawnGoldKey);
			// t.nextthink = time;
			Ent (t).set (&qfields::nextthink, G->time);
			// return;
			return;
		}
		// if (t.spawnflags & MGH_KEY_FOURTH_PLUS)
		if ((float)((int)E (t)->spawnflags & (int)G->FL_CLIENT_) != 0.0f)
		{
			// t.think = MGH_SpawnSilverKey;
			Ent (t).set (&qfields::think, G->MGH_SpawnSilverKey);
			// t.nextthink = time;
			Ent (t).set (&qfields::nextthink, G->time);
			// return;
			return;
		}
		// t = find(t, classname, "info_horde_key");
	s153306:
		t = bi::find (Ent (t), fld::classname, qstr::info_horde_key).ofs ();
	}
	// }
	// dprint("didn't find key with matching spawnflag. Return last: ");
	// dprint(l.classname);
	game::dprint (qstr::didn_t_find_key_with_matching, E (l)->classname);
	// if (self.wave == 9)
	if (self->wave == 9.0f)
	{
		// l.think = MGH_SpawnGoldKey;
		Ent (l).set (&qfields::think, G->MGH_SpawnGoldKey);
		// else
		// l.think = MGH_SpawnSilverKey;
	}
	else
	{
		Ent (l).set (&qfields::think, G->MGH_SpawnSilverKey);
		// l.nextthink = time;
	}
	Ent (l).set (&qfields::nextthink, G->time);
	// };
}

// vr_mg_horde.qc:1098
void MGH_SpawnSquad2 (Str name, glm::vec3 org, glm::vec3 v0)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MGH_SpawnSquad2);
	float t1 = F (77513); // (read before written on a path: the VM's slot)
	float found, i, skills, t0;
	glm::vec3 v1;
	// if (name == "double demon")
	if (QCPP_SEQ (name, qstr::double_demon))
	{
		// if (skill >= 3 && random() > 0.8)
		t0 = G->skill >= 3.0f;
		if (QI (t0))
		{
			t1 = qbi::random () > 0.800000012f;
		}
		if (t0 && t1)
		{
			// MGH_SpawnMonster("shambler", org + '40 40 0', temp_angles);
			qc::MGH_SpawnMonster (qstr::shambler, org + glm::vec3 (40.0f, 40.0f, 0.0f), v0);
			// MGH_SpawnMonster("shambler", org + '-40 -40 0', temp_angles);
			qc::MGH_SpawnMonster (qstr::shambler, org + glm::vec3 (-40.0f, -40.0f, 0.0f), v0);
			// else if (skill >= 1)
		}
		else if (G->skill >= 1.0f)
		{
			// MGH_SpawnMonster("demon", org + '40 40 0', temp_angles);
			qc::MGH_SpawnMonster (qstr::demon, org + glm::vec3 (40.0f, 40.0f, 0.0f), v0);
			// MGH_SpawnMonster("demon", org + '-40 -40 0', temp_angles);
			qc::MGH_SpawnMonster (qstr::demon, org + glm::vec3 (-40.0f, -40.0f, 0.0f), v0);
			// else
			// MGH_SpawnMonster("demon", org, temp_angles);
		}
		else
		{
			qc::MGH_SpawnMonster (qstr::demon, org, v0);
			// else
			// float found = FALSE;
		}
	}
	else
	{
		found = 0.0f;
		// for (float i = 0; i < MGH_SQUADS_N; i++)
		i = 0.0f;
		for (;;)
		{
			frame.loop ();
			if (!(i < 30.0f))
				break;
			// if (MGH_SQUADS[i].squad == name)
			t0 = QCPP_SEQ ((qc::ArrayGet_MGH_SQUADS (i * 6.0f), I (OFS_RETURN)), name);
			if (QI (t0))
			{
				// found = TRUE;
				found = G->TRUE_;
				// float skills = MGH_SQUADS[i].skills;
				skills = (qc::ArrayGet_MGH_SQUADS ((i * 6.0f) + 1.0f), F (OFS_RETURN));
				// if (!skills || (skills > 0) == (skill > 0))
				t0 = !skills;
				if (!QI (t0))
				{
					t1 = (skills > 0.0f) == (G->skill > 0.0f);
				}
				if (t0 || t1)
				{
					// MGH_SpawnMonster(MGH_SQUADS[i].monster, org + MGH_SQUADS[i].at, temp_angles);
					qc::ArrayGet_MGH_SQUADS ((i * 6.0f) + 2.0f);
					t0 = (i * 6.0f) + 3.0f;
					t1 = F (OFS_RETURN);
					v1.x = (qc::ArrayGet_MGH_SQUADS (t0), F (OFS_RETURN));
					v1.y = (qc::ArrayGet_MGH_SQUADS (t0 + 1.0f), F (OFS_RETURN));
					v1.z = (qc::ArrayGet_MGH_SQUADS (t0 + 2.0f), F (OFS_RETURN));
					qc::MGH_SpawnMonster (Str (QI (t1)), org + v1, v0);
				}
				// }
			}
			i = i + 1.0f;
		}
		// if (!found)
		if (!QI (found))
		{
			// dprint("ERROR: unrecognized squad name!\n");
			bi::dprint (qstr::error_unrecognized_squad_name_nl);
		}
		// spawn_tfog(org);
	}
	qc::spawn_tfog (org);
	// };
}

// vr_mg_horde.qc:1183
float MGH_WaveRow (float xArmy, float xCat, float xRoll)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MGH_WaveRow);
	float t1 = F (80529); // (read before written on a path: the VM's slot)
	float i, first, last, r, t0;
	// float i, first = -1, last = -1;
	first = -1.0f;
	last = -1.0f;
	// for (i = 0; i < MGH_WAVES_N; i++)
	i = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(i < 16.0f))
			break;
		// if (MGH_WAVES[i].army == xArmy && MGH_WAVES[i].cat == xCat)
		t0 = (qc::ArrayGet_MGH_WAVES (i * 5.0f), F (OFS_RETURN)) == xArmy;
		if (QI (t0))
		{
			t1 = (qc::ArrayGet_MGH_WAVES ((i * 5.0f) + 1.0f), F (OFS_RETURN)) == xCat;
		}
		if (t0 && t1)
		{
			// if (first < 0)
			if (first < 0.0f)
			{
				// first = i;
				first = i;
			}
			// last = i;
			last = i;
		}
		// }
		i = i + 1.0f;
	}
	// float r = xRoll * MGH_WAVES[last].below;
	r = xRoll * (qc::ArrayGet_MGH_WAVES ((last * 5.0f) + 2.0f), F (OFS_RETURN));
	// for (i = first; i < last; i++)
	i = first;
	for (;;)
	{
		frame.loop ();
		if (!(i < last))
			break;
		// if (r < MGH_WAVES[i].below)
		t0 = r < (qc::ArrayGet_MGH_WAVES ((i * 5.0f) + 2.0f), F (OFS_RETURN));
		if (QI (t0))
		{
			// return i;
			return i;
		}
		// }
		i = i + 1.0f;
	}
	// return last;
	return last;
}

// vr_mg_horde.qc:1204
Ent MGH_HordeFindSpawnpoint (float squad_type)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MGH_HordeFindSpawnpoint);
	float t3 = F (80529); // (read before written on a path: the VM's slot)
	float spawnpoint, t0, loopcount, randomspawn, t1, t2;
	int t, squad_class;
	// spawnpoint = 0;
	spawnpoint = 0.0f;
	// loopcount = 0;
	loopcount = 0.0f;
	// if (squad_type == MGH_HORDE_SQUAD_TYPE_BOSS)
	if (squad_type == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		// squad_class = "info_monster_start_boss";
		squad_class = qstr::info_monster_start_boss.id ();
		// else if (squad_type == MGH_HORDE_SQUAD_TYPE_FLYING)
	}
	else if (squad_type == G->VR_ATT_DAGGER_)
	{
		// squad_class = "info_monster_start_flying";
		squad_class = qstr::info_monster_start_flying.id ();
		// else if (squad_type == MGH_HORDE_SQUAD_TYPE_RANGED)
	}
	else if (squad_type == G->TRUE_)
	{
		// squad_class = "info_monster_start_ranged";
		squad_class = qstr::info_monster_start_ranged.id ();
		// else
		// squad_class = "info_monster_start";
	}
	else
	{
		squad_class = qstr::info_monster_start.id ();
		// temp_spawncount = 0;
	}
	t0 = 0.0f;
	// temp_spawncount_valid = 0;
	t1 = 0.0f;
	// t = find(world, classname, squad_class);
	t = bi::find (G->world, fld::classname, Str (squad_class)).ofs ();
	// while (t)
	for (;;)
	{
		frame.loop ();
		if (!t)
			break;
		// temp_spawncount++;
		t0 = t0 + 1.0f;
		// if ((time > t.wait) && (!(t.spawnflags & MGH_START_OFF)) &&
		t2 = G->time > E (t)->wait;
		if (QI (t2))
		{
			t3 = !(float)((int)E (t)->spawnflags & (int)G->TRUE_);
		}
		t2 = t2 && t3;
		if (QI (t2))
		{
			// (!MGH_CheckBlockedSpawn(t)))
			t3 = !qc::MGH_CheckBlockedSpawn (Ent (t));
		}
		if (t2 && t3)
		{
			// temp_spawncount_valid++;
			t1 = t1 + 1.0f;
		}
		// t = find(t, classname, squad_class);
		t = bi::find (Ent (t), fld::classname, Str (squad_class)).ofs ();
	}
	// }
	// if (temp_spawncount_valid <= 0)
	if (t1 <= 0.0f)
	{
		// if (squad_type == MGH_HORDE_SQUAD_TYPE_NORMAL)
		if (squad_type == G->cVR_OffHand)
		{
			// dprint("HordeFindSpawnPoint: FOUND 0 Valid spawns\n");
			bi::dprint (qstr::hordefindspawnpoint_found_0_valid_spawns);
			// return world; // already on fallback option, oops
			return G->world;
		}
		// squad_type = MGH_HORDE_SQUAD_TYPE_NORMAL;
		squad_type = G->cVR_OffHand;
		// squad_class = "info_monster_start";
		squad_class = qstr::info_monster_start.id ();
		// t = world;
		t = G->world.ofs ();
		// loopcount = 1;
		loopcount = 1.0f;
	}
	// if (loopcount)
	if (loopcount != 0.0f)
	{
		// temp_spawncount = 0;
		t0 = 0.0f;
		// temp_spawncount_valid = 0;
		t1 = 0.0f;
		// t = find(world, classname, squad_class);
		t = bi::find (G->world, fld::classname, Str (squad_class)).ofs ();
		// while (t)
		for (;;)
		{
			frame.loop ();
			if (!t)
				break;
			// temp_spawncount++;
			t0 = t0 + 1.0f;
			// if ((time > t.wait) && (!(t.spawnflags & MGH_START_OFF)) &&
			t2 = G->time > E (t)->wait;
			if (QI (t2))
			{
				t3 = !(float)((int)E (t)->spawnflags & (int)G->TRUE_);
			}
			t2 = t2 && t3;
			if (QI (t2))
			{
				// (!MGH_CheckBlockedSpawn(t)))
				t3 = !qc::MGH_CheckBlockedSpawn (Ent (t));
			}
			if (t2 && t3)
			{
				// temp_spawncount_valid++;
				t1 = t1 + 1.0f;
			}
			// t = find(t, classname, squad_class);
			t = bi::find (Ent (t), fld::classname, Str (squad_class)).ofs ();
		}
		// }
	}
	// if (temp_spawncount_valid <= 0)
	if (t1 <= 0.0f)
	{
		// dprint("HordeFindSpawnPoint: FOUND 0 Valid spawns after recheck\n");
		bi::dprint (qstr::hordefindspawnpoint_found_0_valid_spawns_2);
		// return world; // already on fallback option, oops
		return G->world;
	}
	// loopcount = 0;
	loopcount = 0.0f;
	// randomspawn = temp_spawncount * random();
	randomspawn = t0 * qbi::random ();
	// dprint("randomspawn: ");dprint(ftos(randomspawn));
	bi::dprint (qstr::randomspawn);
	bi::dprint (bi::ftos (randomspawn));
	// dprint(" | whole count: ");dprint(ftos(temp_spawncount));
	bi::dprint (qstr::whole_count);
	bi::dprint (bi::ftos (t0));
	// dprint(" | valid count: ");dprint(ftos(temp_spawncount_valid));dprint("\n");
	bi::dprint (qstr::valid_count);
	bi::dprint (bi::ftos (t1));
	bi::dprint (qstr::nl);
	// t = find (world, classname, squad_class);
	t = bi::find (G->world, fld::classname, Str (squad_class)).ofs ();
	// while(t)
	for (;;)
	{
		frame.loop ();
		if (!t)
			break;
		// spawnpoint++;
		spawnpoint = spawnpoint + 1.0f;
		// if (spawnpoint >= randomspawn)
		if (spawnpoint >= randomspawn)
		{
			// if (!(t.spawnflags & MGH_START_OFF) && (time > t.wait) && (!(MGH_CheckBlockedSpawn(t))))
			t2 = !(float)((int)E (t)->spawnflags & (int)G->TRUE_);
			if (QI (t2))
			{
				t3 = G->time > E (t)->wait;
			}
			t2 = t2 && t3;
			if (QI (t2))
			{
				t3 = !qc::MGH_CheckBlockedSpawn (Ent (t));
			}
			if (t2 && t3)
			{
				// dprint("picked spawnpoint: ");dprint(ftos(spawnpoint));dprint("\n");
				bi::dprint (qstr::picked_spawnpoint);
				bi::dprint (bi::ftos (spawnpoint));
				bi::dprint (qstr::nl);
				// return t;
				return Ent (t);
			}
			// t = find(t, classname, squad_class);
		}
		t = bi::find (Ent (t), fld::classname, Str (squad_class)).ofs ();
		// if (!t)
		if (t)
			continue;
		// if (loopcount)
		if (loopcount != 0.0f)
		{
			// dprint("something has gone horribly wrong!\n");
			bi::dprint (qstr::something_has_gone_horribly_wrong_nl);
			// else
			continue;
		}
		// loopcount = 1;
		loopcount = 1.0f;
		// t = find(t, classname, squad_class);
		t = bi::find (Ent (t), fld::classname, Str (squad_class)).ofs ();
		// spawnpoint = 0;
		spawnpoint = 0.0f;
		// randomspawn = 0; // allow any valid spawn
		randomspawn = 0.0f;
	}
	// }
	// return world;
	return G->world;
}

// vr_mg_horde.qc:1323
void MGH_SpawnWave2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MGH_SpawnWave2);
	float squad_type, squad_cat, row, ternary, t0, t1;
	int t, squad_name;
	// local float squad_type = 0;
	squad_type = 0.0f;
	// local string squad_name = ""; // specific squad name
	squad_name = qstr::empty.id ();
	// local float squad_cat = 0; //
	squad_cat = 0.0f;
	// if (self.fodder > 0)
	if (E (G->self)->fodder > 0.0f)
	{
		// squad_cat = MGH_HORDE_SQUAD_CAT_FODDER;
		squad_cat = G->cVR_OffHand;
		// else if (self.elites > 0)
	}
	else if (E (G->self)->elites > 0.0f)
	{
		// squad_cat = MGH_HORDE_SQUAD_CAT_ELITE;
		squad_cat = G->TRUE_;
		// else if (self.bosses > 0)
	}
	else if (E (G->self)->bosses > 0.0f)
	{
		// squad_cat = MGH_HORDE_SQUAD_CAT_BOSS;
		squad_cat = G->VR_ATT_DAGGER_;
	}
	// if (self.army && squad_cat == MGH_HORDE_SQUAD_CAT_BOSS)
	t0 = E (G->self)->army;
	t1 = squad_cat == G->VR_ATT_DAGGER_;
	if (t0 && t1)
	{
		// dprint("ERROR: should not spawn boss squad in army wave\n");
		bi::dprint (qstr::error_should_not_spawn_boss_squad);
		// self.bosses = 0;
		game::self ().set (&qfields::bosses, 0.0f);
		// squad_cat = MGH_HORDE_SQUAD_CAT_ERROR;
		squad_cat = G->MGH_HORDE_SQUAD_CAT_ERROR_;
		// else if (self.fodder > 0 || self.elites > 0 || self.bosses > 0)
	}
	else
	{
		t0 = E (G->self)->fodder > 0.0f;
		if (!QI (t0))
		{
			t1 = E (G->self)->elites > 0.0f;
		}
		t0 = t0 || t1;
		if (!QI (t0))
		{
			t1 = E (G->self)->bosses > 0.0f;
		}
		if (t0 || t1)
		{
			// float row = MGH_WaveRow(self.army ? TRUE : FALSE, squad_cat, random());
			if (E (G->self)->army != 0.0f)
			{
				ternary = G->TRUE_;
			}
			else
			{
				ternary = G->cVR_OffHand;
			}
			F (OFS_RETURN) = qbi::random ();
			row = qc::MGH_WaveRow (ternary, squad_cat, F (OFS_RETURN));
			// squad_name = MGH_WAVES[row].squad;
			squad_name = (qc::ArrayGet_MGH_WAVES ((row * 5.0f) + 3.0f), I (OFS_RETURN));
			// squad_type = MGH_WAVES[row].type;
			squad_type = (qc::ArrayGet_MGH_WAVES ((row * 5.0f) + 4.0f), F (OFS_RETURN));
		}
		// t = MGH_HordeFindSpawnpoint(squad_type);
	}
	t = qc::MGH_HordeFindSpawnpoint (squad_type).ofs ();
	// dprint("spawnpoint found was: ");dprint(t.classname);dprint("\n");
	game::dprint (qstr::spawnpoint_found_was, E (t)->classname, qstr::nl);
	// if (t && (squad_cat != MGH_HORDE_SQUAD_CAT_ERROR))
	if (QF (t) && (squad_cat != G->MGH_HORDE_SQUAD_CAT_ERROR_))
	{
		// t.wait = time + MGH_SPAWN_RESET_TIME; // block spawnpoint from reuse for a duration
		Ent (t).set (&qfields::wait, G->time + G->AID_LAVA_NAILS_);
		// oself = self;
		// self = t;
		{
			const SelfScope selfScope {Ent (t)};
			// SUB_UseTargets();
			qc::SUB_UseTargets ();
			// self = oself;
		}
		// if (!t.angles)
		if (qvnot (E (t)->angles))
		{
			// t.angles = '0 0 0';
			Ent (t).set (&qfields::angles, glm::vec3 (0.0f, 0.0f, 0.0f));
		}
		// MGH_SpawnSquad2(squad_name, t.origin, t.angles);
		qc::MGH_SpawnSquad2 (Str (squad_name), E (t)->origin, E (t)->angles);
		// WriteByte(MSG_ALL, SVC_UPDATESTAT);
		qc::WriteByte (to::everyone (), G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// WriteByte(MSG_ALL, 12); // 12 = STAT_TOTALMONSTERS
		qc::WriteByte (to::everyone (), 12.0f);
		// WriteLong(MSG_ALL, total_monsters);
		qc::WriteLong (to::everyone (), G->total_monsters);
		// if (squad_cat == MGH_HORDE_SQUAD_CAT_FODDER)
		if (squad_cat == G->cVR_OffHand)
		{
			// self.fodder--;
			game::self ().set (&qfields::fodder, E (G->self)->fodder + -1.0f);
			// else if (squad_cat == MGH_HORDE_SQUAD_CAT_ELITE)
		}
		else if (squad_cat == G->TRUE_)
		{
			// self.elites--;
			game::self ().set (&qfields::elites, E (G->self)->elites + -1.0f);
			// else if (squad_cat == MGH_HORDE_SQUAD_CAT_BOSS)
		}
		else if (squad_cat == G->VR_ATT_DAGGER_)
		{
			// self.bosses--;
			game::self ().set (&qfields::bosses, E (G->self)->bosses + -1.0f);
		}
		// if ((self.fodder + self.elites + self.bosses) <= 0) // max spawns hit
		t0 = E (G->self)->fodder + E (G->self)->elites;
		if ((t0 + E (G->self)->bosses) <= 0.0f)
		{
			// dprint("wave spawn completed!\n");
			bi::dprint (qstr::wave_spawn_completed_nl);
			// self.wait = FALSE;
			game::self ().set (&qfields::wait, 0.0f);
			// self.think = MGH_Wavecheck;
			game::self ().set (&qfields::think, G->MGH_Wavecheck);
			// self.nextthink = time + 30;
			game::self ().set (&qfields::nextthink, G->time + 30.0f);
			// else
			return;
		}
		// self.think = MGH_SpawnWave2;
		game::self ().set (&qfields::think, G->MGH_SpawnWave2);
		// self.nextthink = time + 1 + random() + 1;
		t0 = G->time + 1.0f;
		t0 = t0 + qbi::random ();
		game::self ().set (&qfields::nextthink, t0 + 1.0f);
		// };
		return;
	}
	// dprint("no valid spawns, wait a moment\n");
	bi::dprint (qstr::no_valid_spawns_wait_a_moment);
	// self.think = MGH_SpawnWave2;
	game::self ().set (&qfields::think, G->MGH_SpawnWave2);
	// self.nextthink = time + 1;
	game::self ().set (&qfields::nextthink, G->time + 1.0f);
	// };
}

// vr_mg_horde.qc:1407
float MGH_SpawnWavePrep ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MGH_SpawnWavePrep);
	float playercount, playerscalar, t0, t1;
	int p, t2;
	// MGH_key_spawned = FALSE;
	G->MGH_key_spawned = G->cVR_OffHand;
	// if (MGH_HordeGetPlayersAlive() < 1)
	t1 = qc::MGH_HordeGetPlayersAlive () < 1.0f;
	if (QI (t1))
	{
		// dprint("WARNING: Last player died at round end, don't start new round!\n");
		bi::dprint (qstr::warning_last_player_died_at_round);
		// return 0;
		return 0.0f;
	}
	// p = find (world, classname, "info_horde_item");
	p = bi::find (G->world, fld::classname, qstr::info_horde_item).ofs ();
	// while (p)
	for (;;)
	{
		frame.loop ();
		if (!p)
			break;
		// if (!p.wait)
		if (!QI (E (p)->wait))
		{
			// p.think = MGH_SpawnItem;
			Ent (p).set (&qfields::think, G->MGH_SpawnItem);
			// p.nextthink = time + random() * 2;
			t1 = qbi::random () * 2.0f;
			Ent (p).set (&qfields::nextthink, G->time + t1);
		}
		// p = find (p, classname, "info_horde_item");
		p = bi::find (Ent (p), fld::classname, qstr::info_horde_item).ofs ();
	}
	// }
	// self.wave++;
	t2 = QCPP_ADDRESS (G->self, fld::wave, 153795);
	QCPP_STOREP (t2, QI (E (G->self)->wave + 1.0f));
	// dprint("wave ");
	// dprint(ftos(self.wave));
	// dprint("\n");
	game::dprint (qstr::wave, E (G->self)->wave, qstr::nl);
	// if (skill >= 3)
	if (G->skill >= 3.0f)
	{
		// temp_wave = self.wave + 6;
		t0 = E (G->self)->wave + 6.0f;
		// else if (skill >= 2)
	}
	else if (G->skill >= 2.0f)
	{
		// temp_wave = self.wave + 3;
		t0 = E (G->self)->wave + 3.0f;
		// else
		// temp_wave = self.wave;
	}
	else
	{
		t0 = E (G->self)->wave;
		// if ((temp_wave + 2) % 3 == 0)
	}
	t1 = qc::mod (t0 + 2.0f, 3.0f) == 0.0f;
	if (QI (t1))
	{
		// self.army = TRUE;
		game::self ().set (&qfields::army, G->TRUE_);
		// else
		// self.army = FALSE;
	}
	else
	{
		game::self ().set (&qfields::army, 0.0f);
		// playercount = MGH_HordeGetPlayersAlive();
	}
	playercount = qc::MGH_HordeGetPlayersAlive ();
	// if (playercount >= 4)
	if (playercount >= 4.0f)
	{
		// playerscalar = 2;
		playerscalar = 2.0f;
		// else if (playercount >= 3)
	}
	else if (playercount >= 3.0f)
	{
		// playerscalar = 1.5;
		playerscalar = 1.5f;
		// else if (playercount >= 2)
	}
	else if (playercount >= 2.0f)
	{
		// playerscalar = 1.25;
		playerscalar = 1.25f;
		// else
		// playerscalar = 1;
	}
	else
	{
		playerscalar = 1.0f;
		// if (temp_wave % 3 == 0)
	}
	t1 = qc::mod (t0, 3.0f) == 0.0f;
	if (QI (t1))
	{
		// self.bosses = floor((temp_wave+1)/4);
		game::self ().set (&qfields::bosses, qbi::floor ((t0 + 1.0f) / 4.0f));
		// else if ((skill > 1) && (!self.army) && (temp_wave > 9))
	}
	else
	{
		t1 = G->skill > 1.0f;
		if (QI (t1))
		{
			t2 = QI (!E (G->self)->army);
		}
		t1 = t1 && QF (t2);
		if (t1 && (t0 > 9.0f))
		{
			// self.bosses = floor((temp_wave+1)/8);
			game::self ().set (&qfields::bosses, qbi::floor ((t0 + 1.0f) / 8.0f));
		}
		// self.elites = ceil((temp_wave - 1)/3) - floor(self.bosses/2);
	}
	F (OFS_RETURN) = qbi::ceil ((t0 - 1.0f) / 3.0f);
	F (OFS_PARM0) = E (G->self)->bosses / 2.0f;
	t1 = F (OFS_RETURN);
	QCPP_BUILTIN (153871, 1, 33); // floor
	game::self ().set (&qfields::elites, t1 - F (OFS_RETURN));
	// self.elites = floor(self.elites * playerscalar);
	game::self ().set (&qfields::elites, qbi::floor (E (G->self)->elites * playerscalar));
	// self.fodder = (temp_wave + 2) - (self.bosses * 2 + self.elites);
	t1 = (t0 + 2.0f) - ((E (G->self)->bosses * 2.0f) + E (G->self)->elites);
	game::self ().set (&qfields::fodder, t1);
	// self.fodder = floor(self.fodder * playerscalar);
	game::self ().set (&qfields::fodder, qbi::floor (E (G->self)->fodder * playerscalar));
	// p = find (world, targetname, self.target);
	p = bi::find (G->world, fld::targetname, E (G->self)->target).ofs ();
	// while(p)
	for (;;)
	{
		frame.loop ();
		if (!p)
			break;
		// stemp = self;
		// self = p;
		{
			const SelfScope selfScope {Ent (p)};
			// if (self.use != SUB_Null)
			if (E (G->self)->use != G->SUB_Null)
			{
				// if (self.use)
				if (E (G->self)->use)
				{
					// self.use ();
					QCALLD (E (G->self)->use);
				}
				// self = stemp;
			}
		}
		// p = find (p, targetname, self.target);
		p = bi::find (Ent (p), fld::targetname, E (G->self)->target).ofs ();
	}
	// }
	// self.wait = TRUE;
	game::self ().set (&qfields::wait, G->TRUE_);
	// return 1;
	return 1.0f;
}

// vr_mg_horde.qc:1505
void MGH_Countdown4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MGH_Countdown4);
	const Ent self = game::self ();
	bool t0;
	// if (self.wave % 3 == 0)
	t0 = qc::mod (self->wave, 3.0f) == 0.0f;
	if (t0)
	{
		// MGH_CenterprintAll("$qc_horde_boss_wave");
		qc::MGH_CenterprintAll (qstr::qc_horde_boss_wave);
		// else
		// MGH_CenterprintAll("$qc_horde_fight");
	}
	else
	{
		qc::MGH_CenterprintAll (qstr::qc_horde_fight);
		// MGH_SpawnWave2();
	}
	qc::MGH_SpawnWave2 ();
	// sound(self, CHAN_VOICE, "misc/talk.wav", 1, ATTN_NONE);
	qc::sound (G->self, G->VR_ATT_DAGGER_, qstr::misc_talk_wav, 1.0f, G->cVR_OffHand);
	// };
}

// vr_mg_horde.qc:1514
void MGH_Countdown3 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MGH_Countdown3);
	// MGH_CenterprintAll("1");
	qc::MGH_CenterprintAll (qstr::n1);
	// self.think = MGH_Countdown4;
	self.set (&qfields::think, G->MGH_Countdown4);
	// self.nextthink = time + 1;
	self.set (&qfields::nextthink, G->time + 1.0f);
	// sound(self, CHAN_VOICE, "misc/talk.wav", 1, ATTN_NONE);
	qc::sound (self, G->VR_ATT_DAGGER_, qstr::misc_talk_wav, 1.0f, G->cVR_OffHand);
	// };
}

// vr_mg_horde.qc:1521
void MGH_Countdown2 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MGH_Countdown2);
	// MGH_CenterprintAll("2");
	qc::MGH_CenterprintAll (qstr::n2);
	// self.think = MGH_Countdown3;
	self.set (&qfields::think, G->MGH_Countdown3);
	// self.nextthink = time + 1;
	self.set (&qfields::nextthink, G->time + 1.0f);
	// sound(self, CHAN_VOICE, "misc/talk.wav", 1, ATTN_NONE);
	qc::sound (self, G->VR_ATT_DAGGER_, qstr::misc_talk_wav, 1.0f, G->cVR_OffHand);
	// };
}

// vr_mg_horde.qc:1528
void MGH_Countdown ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MGH_Countdown);
	const Ent self = game::self ();
	float t0;
	// if (!MGH_SpawnWavePrep())
	t0 = qc::MGH_SpawnWavePrep ();
	if (!QI (t0))
	{
		// return;
		return;
	}
	// MGH_CenterprintAll("3");
	qc::MGH_CenterprintAll (qstr::n3);
	// self.think = MGH_Countdown2;
	self.set (&qfields::think, G->MGH_Countdown2);
	// self.nextthink = time + 1;
	self.set (&qfields::nextthink, G->time + 1.0f);
	// sound(self, CHAN_VOICE, "misc/talk.wav", 1, ATTN_NONE);
	qc::sound (G->self, G->VR_ATT_DAGGER_, qstr::misc_talk_wav, 1.0f, G->cVR_OffHand);
	// };
}

// vr_mg_horde.qc:1540
void MGH_RespawnAllPlayers ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MGH_RespawnAllPlayers);
	int p;
	// p = VR_Player();
	p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	// while (p)
	for (;;)
	{
		frame.loop ();
		if (!p)
			break;
		// if (p.deadflag > 0)
		if (E (p)->deadflag > 0.0f)
		{
			// oself = self;
			// self = p;
			const SelfScope selfScope {Ent (p)};
			// MGH_Revive();
			qc::MGH_Revive ();
			// self = oself;
		}
		// p = VR_NextPlayer(p);
		p = bi::find (Ent (p), fld::classname, qstr::player).ofs ();
	}
	// }
	// };
}

// vr_mg_horde.qc:1563
void MGH_Wavecheck ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MGH_Wavecheck);
	const Ent self = game::self ();
	float t0;
	int t, t1;
	// if (self.wait) // still in the process of spawning monsters, don't wavecheck
	if (self->wait != 0.0f)
	{
		// return;
		return;
	}
	// self.think = MGH_Wavecheck;
	self.set (&qfields::think, G->MGH_Wavecheck);
	// self.nextthink = time + 10;
	t1 = QCPP_ADDRESS (G->self, fld::nextthink, 154009);
	QCPP_STOREP (t1, QI (G->time + 10.0f));
	// dprint("\n===============\n");
	// dprint("checking kills: ");
	// dprint(ftos(killed_monsters));
	// dprint(" of ");
	// dprint(ftos(total_monsters));
	// dprint("\n");
	game::dprint (qstr::nl_nl, qstr::checking_kills, G->killed_monsters, qstr::of, G->total_monsters, qstr::nl);
	// if (killed_monsters + 3 >= total_monsters)
	if ((G->killed_monsters + 3.0f) >= G->total_monsters)
	{
		// t = find(world, MGH_category, MGH_CATEGORY_MONSTER);
		t = bi::find (G->world, fld::MGH_category, Str (G->MGH_CATEGORY_MONSTER_)).ofs ();
		// while(t)
		for (;;)
		{
			frame.loop ();
			if (!t)
				break;
			// if (t.health > 0)
			if (E (t)->health > 0.0f)
			{
				// dprint("Position of monster: ");
				// dprint(t.classname);
				// dprint(" : ");
				// dprint(vtos(t.origin));
				// dprint("\n");
				game::dprint (qstr::position_of_monster, E (t)->classname, qstr::space_colon_space, E (t)->origin, qstr::nl);
				// else
				// t.MGH_category = string_null;
			}
			else
			{
				Ent (t).set (&qfields::MGH_category, G->string_null);
				// t = find(t, MGH_category, MGH_CATEGORY_MONSTER);
			}
			t = bi::find (Ent (t), fld::MGH_category, Str (G->MGH_CATEGORY_MONSTER_)).ofs ();
		}
		// }
	}
	// if ((self.wave % 3 == 0) || (self.wave < 3)) // Be exact?
	t0 = qc::mod (self->wave, 3.0f) == 0.0f;
	if (!QI (t0))
	{
		t1 = QI (self->wave < 3.0f);
	}
	if (t0 || QF (t1))
	{
		// dprint("check monsters killed as boss wave\n");
		bi::dprint (qstr::check_monsters_killed_as_boss_wave);
		// if (MGH_HordeGetMonstersAlive() > 0) // testing the new way
		t0 = qc::MGH_HordeGetMonstersAlive () > 0.0f;
		if (!QI (t0))
			goto s154082;
		// return;
		return;
	}
	// dprint("check monsters killed as any other wave\n");
	bi::dprint (qstr::check_monsters_killed_as_any_other);
	// if (MGH_HordeGetMonstersAlive() > 5)
	t0 = qc::MGH_HordeGetMonstersAlive () > 5.0f;
	if (QI (t0))
	{
		// return;
		return;
	}
	// dprint("wavecheck looks good! Respawning players\n");
s154082:
	bi::dprint (qstr::wavecheck_looks_good_respawning_players);
	// self.wait = 1; // Revival telefrags cannot re-enter this completed wave.
	self.set (&qfields::wait, 1.0f);
	// MGH_RespawnAllPlayers();
	qc::MGH_RespawnAllPlayers ();
	// self.think = MGH_Countdown;
	self.set (&qfields::think, G->MGH_Countdown);
	// if (self.wave % 3 == 0) // it was a boss wave
	t0 = qc::mod (self->wave, 3.0f) == 0.0f;
	if (QI (t0))
	{
		// if(!MGH_key_spawned) // key was already spawned, don't spawn another yet!
		if (!QI (G->MGH_key_spawned))
		{
			// MGH_GetKey();
			qc::MGH_GetKey (self);
		}
		// self.nextthink = time + 20; // in case the players are slow to find the key
		self.set (&qfields::nextthink, G->time + 20.0f);
		// else
		// self.nextthink = time;
	}
	else
	{
		self.set (&qfields::nextthink, G->time);
		// dprint("wavecheck now completed.\n");
	}
	bi::dprint (qstr::wavecheck_now_completed_nl);
	// };
}

// vr_mg_horde.qc:1638
void MGH_SetHorde (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MGH_SetHorde);
	float t0, t1;
	int m;
	// dprint("TEST: It is September 23, 2021!\n"); // yoder sanity test
	bi::dprint (qstr::test_it_is_september_23_2021);
	// entity m = nextent(world); while(m) { if((m.flags & FL_MONSTER) && m.health > 0 && !m.MG_deferred) m.MGH_category=MGH_CATEGORY_MONSTER; m=nextent(m); }
	m = bi::nextent (G->world).ofs ();
	for (;;)
	{
		frame.loop ();
		if (!m)
			break;
		t0 = (float)((int)E (m)->flags & (int)G->FL_MONSTER_);
		t1 = t0 != 0.0f;
		if (QI (t1))
		{
			t1 = E (m)->health > 0.0f;
		}
		t0 = t0 && t1;
		if (QI (t0))
		{
			t1 = !E (m)->MG_deferred;
		}
		if (t0 && t1)
		{
			Ent (m).set (&qfields::MGH_category, game::Str (G->MGH_CATEGORY_MONSTER_));
		}
		m = bi::nextent (Ent (m)).ofs ();
	}
	// self.think = MGH_Countdown;
	self.set (&qfields::think, G->MGH_Countdown);
	// self.nextthink = time + 1;
	self.set (&qfields::nextthink, G->time + 1.0f);
	// }
}

/*QUAKED horde_manager (1 0 0) (-8 -8 -8) (8 8 8)
Machine Horde manager with source waves, rewards, and spawn selection.
*/
// vr_mg_horde.qc:1650
void horde_manager (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::horde_manager);
	float t0;
	// if(!MG1_Campaign() || deathmatch) { remove(self); return; }
	t0 = !qc::MG1_Campaign ();
	if (t0 || G->deathmatch)
	{
		bi::remove (self);
		return;
	}
	// MGH_PrecacheMonsters();
	qc::MGH_PrecacheMonsters ();
	// MGH_horde_ent = self; MGH_initial_serverflags = serverflags; // set global reference to the horde manager
	G->MGH_horde_ent = self;
	G->MGH_initial_serverflags = G->serverflags;
	// if (!self.target)
	if (QCPP_SNOT (self->target))
	{
		// self.target = "horde_event"; // default name
		self.set (&qfields::target, qstr::horde_event);
	}
	// self.targetname = "horde_manager";
	self.set (&qfields::targetname, qstr::horde_manager);
	// self.think = MGH_SetHorde;
	self.set (&qfields::think, G->MGH_SetHorde);
	// self.nextthink = time + MGH_HORDE_START_DELAY;
	self.set (&qfields::nextthink, G->time + G->MOVETYPE_BOUNCE_);
	// self.use = MGH_Wavecheck;
	self.set (&qfields::use, G->MGH_Wavecheck);
	// self.wait = 1; // waiting before next wave?
	self.set (&qfields::wait, 1.0f);
	// self.delay = 9; // max number of  squads to spawn in a wave
	self.set (&qfields::delay, 9.0f);
	// self.wave = 0;
	self.set (&qfields::wave, 0.0f);
	// };
}

// vr_mg_horde.qc:1675
void MGH_PowerupFade (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MGH_PowerupFade);
	float t0;
	// if (self.alpha > 0)
	if (self->alpha > 0.0f)
	{
		// self.alpha = self.alpha - 0.25 * frametime;
		t0 = self->alpha - (0.25f * G->frametime);
		self.set (&qfields::alpha, t0);
		// self.nextthink = time; // think next frame
		self.set (&qfields::nextthink, G->time);
		// }
		return;
	}
	// VR_Carry_Forget(self); remove(self);
	qc::VR_Carry_Forget (self);
	bi::remove (self);
	// }
}

// vr_mg_horde.qc:1688
void MGH_horde_powerup_think (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MGH_horde_powerup_think);
	// if (self.velocity_z < 0)
	if (self->velocity.z < 0.0f)
	{
		// dprint("WARNING: Powerup fell out of world. Remove\n");
		bi::dprint (qstr::warning_powerup_fell_out_of_world);
		// VR_Carry_Forget(self); remove(self);
		qc::VR_Carry_Forget (self);
		bi::remove (self);
		// };
		return;
	}
	// self.alpha = 1;
	self.set (&qfields::alpha, 1.0f);
	// self.think = MGH_PowerupFade;
	self.set (&qfields::think, G->MGH_PowerupFade);
	// self.nextthink = time;
	self.set (&qfields::nextthink, G->time);
	// };
}

// vr_mg_horde.qc:1703
void MGH_horde_spawn_powerup ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MGH_horde_spawn_powerup);
	float t0;
	int powerup;
	// if (!MGH_powerup_chance)
	if (!QI (G->MGH_powerup_chance))
	{
		// MGH_powerup_chance = MGH_DEFAULT_POWERUP_CHANCE;
		G->MGH_powerup_chance = G->MGH_DEFAULT_POWERUP_CHANCE_;
	}
	// if (random() < MGH_powerup_chance) // "if(1)" to guarantee powerup drop
	F (OFS_RETURN) = qbi::random ();
	if (F (OFS_RETURN) < G->MGH_powerup_chance)
	{
		// dprint("powerup chance was: ");
		// dprint(ftos(MGH_powerup_chance));
		// dprint("\n");
		game::dprint (qstr::powerup_chance_was, G->MGH_powerup_chance, qstr::nl);
		// MGH_powerup_chance = MGH_DEFAULT_POWERUP_CHANCE;
		G->MGH_powerup_chance = G->MGH_DEFAULT_POWERUP_CHANCE_;
		// local entity powerup = spawn();
		powerup = bi::spawn ().ofs ();
		// setorigin (powerup, self.origin + '0 0 0');
		bi::setorigin (Ent (powerup), E (G->self)->origin + glm::vec3 (0.0f, 0.0f, 0.0f));
		// powerup.flags = FL_ITEM;
		Ent (powerup).set (&qfields::flags, G->QVR_VRBITS0_MAINHAND_RELOADING_);
		// powerup.solid = SOLID_TRIGGER;
		Ent (powerup).set (&qfields::solid, G->TRUE_);
		// powerup.movetype = MOVETYPE_BOUNCE;
		Ent (powerup).set (&qfields::movetype, G->MOVETYPE_BOUNCE_);
		// powerup.velocity = '0 0 300';
		Ent (powerup).set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 300.0f));
		// powerup.touch = MGH_powerup_touch; powerup.handtouch=MGH_powerup_touch; powerup.carry_use=MGH_powerup_touch; powerup.MGH_powerup_expire=time+14; powerup.MGH_exp
		Ent (powerup).set (&qfields::touch, G->MGH_powerup_touch);
		Ent (powerup).set (&qfields::handtouch, G->MGH_powerup_touch);
		Ent (powerup).set (&qfields::carry_use, G->MGH_powerup_touch);
		Ent (powerup).set (&qfields::MGH_powerup_expire, G->time + 14.0f);
		Ent (powerup).set (&qfields::MGH_expiring, G->TRUE_);
		// powerup.think = SUB_Null;
		Ent (powerup).set (&qfields::think, G->SUB_Null);
		// powerup.nextthink = 0;
		Ent (powerup).set (&qfields::nextthink, 0.0f);
		// if (random() < 0.25) // spawn pentagram (invulnerability)
		t0 = qbi::random () < 0.25f;
		if (QI (t0))
		{
			// powerup.noise = "items/protect.wav";
			Ent (powerup).set (&qfields::noise, qstr::items_protect_wav);
			// setmodel(powerup, "progs/invulner.mdl");
			bi::setmodel (Ent (powerup), qstr::progs_invulner_mdl);
			// powerup.netname = "$qc_pentagram_of_protection";
			Ent (powerup).set (&qfields::netname, qstr::qc_pentagram_of_protection);
			// powerup.items = IT_INVULNERABILITY; powerup.vr_itemId = IID_INVULNERABILITY;
			Ent (powerup).set (&qfields::items, G->QVR_VRBITS0_MAINHAND_SECONDARY_);
			Ent (powerup).set (&qfields::vr_itemId, G->FL_CLIENT_);
			// powerup.classname = "item_artifact_invulnerability";
			Ent (powerup).set (&qfields::classname, qstr::item_artifact_invulnerability);
			// else // spawn quad damage
			// powerup.noise = "items/damage.wav";
		}
		else
		{
			Ent (powerup).set (&qfields::noise, qstr::items_damage_wav);
			// setmodel(powerup, "progs/quaddama.mdl");
			bi::setmodel (Ent (powerup), qstr::progs_quaddama_mdl);
			// powerup.netname = "$qc_quad_damage";
			Ent (powerup).set (&qfields::netname, qstr::qc_quad_damage);
			// powerup.items = IT_QUAD; powerup.vr_itemId = IID_QUAD;
			Ent (powerup).set (&qfields::items, G->QVR_VRBITS0_MAINHAND_PRIMARY_);
			Ent (powerup).set (&qfields::vr_itemId, G->MOVETYPE_BOUNCE_);
			// powerup.classname = "item_artifact_super_damage";
			Ent (powerup).set (&qfields::classname, qstr::item_artifact_super_damage);
			// setsize (powerup, '-12 -12 -12', '12 12 12'); entity caller=self; self=powerup; VR_PickupObj_Mark(QVR_PICKUPOBJ_HOLSTER); self=caller;
		}
		bi::setsize (Ent (powerup), glm::vec3 (-12.0f, -12.0f, -12.0f), glm::vec3 (12.0f, 12.0f, 12.0f));
		const SelfScope selfScope {Ent (powerup)};
		qc::VR_PickupObj_Mark (game::self (), G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// };
		return;
	}
	// MGH_powerup_chance = MGH_powerup_chance + MGH_POWERUP_CHANCE_GAIN;
	G->MGH_powerup_chance = G->MGH_powerup_chance + G->MGH_DEFAULT_POWERUP_CHANCE_;
	// };
}

// vr_mg_horde.qc:1757
void MGH_remote_wavecheck ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MGH_remote_wavecheck);
	// if(!MGH_horde_ent || (intermission_running))
	if (QCPP_ENOT (G->MGH_horde_ent) || G->intermission_running)
	{
		// dprint("no wavecheck.");
		bi::dprint (qstr::no_wavecheck);
		// if (!MGH_horde_ent)
		if (!G->MGH_horde_ent)
		{
			// dprint(" no horde ent found.");
			bi::dprint (qstr::no_horde_ent_found);
		}
		// if (intermission_running)
		if (G->intermission_running != 0.0f)
		{
			// dprint(" intermission running.");
			bi::dprint (qstr::intermission_running);
		}
		// dprint("\n\n");
		bi::dprint (qstr::nl_nl_2);
		// return;
		return;
	}
	// dprint("remote wavecheck from: ");
	// dprint(self.classname);
	// dprint("\n");
	game::dprint (qstr::remote_wavecheck_from, E (G->self)->classname, qstr::nl);
	// local entity stemp = self; // the entity that is triggering the remote wavecheck
	// self = MGH_horde_ent;
	const SelfScope selfScope (G->MGH_horde_ent);
	// self.use();
	QCALLD (E (G->self)->use);
	// self = stemp; // set self back to whatever it was
	// };
}

// vr_mg_horde.qc:1784
float MGH_CheckBlockedSpawn (Ent spawnpoint)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MGH_CheckBlockedSpawn);
	float t13 = F (80529); // (read before written on a path: the VM's slot)
	float blocked, t12;
	int p;
	glm::vec3 p_mins, p_maxs, s_mins, s_maxs;
	// local float blocked = FALSE;
	blocked = 0.0f;
	// if (spawnpoint.spawnflags & MGH_SKIP_BLOCK_CHECK)
	if ((float)((int)E (spawnpoint)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// return FALSE;
		return 0.0f;
	}
	// p = VR_Player();
	p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	// while(p && !blocked)
	for (;;)
	{
		frame.loop ();
		if (!(QF (p) && (!blocked)))
			break;
		// if ((p.health > 0) && (p.deadflag <= 0))
		t12 = E (p)->health > 0.0f;
		if (QI (t12))
		{
			t13 = E (p)->deadflag <= 0.0f;
		}
		if (t12 && t13)
		{
			// p_mins = p.origin + p.mins;
			p_mins = E (p)->origin + E (p)->mins;
			// p_maxs = p.origin + p.maxs;
			p_maxs = E (p)->origin + E (p)->maxs;
			// s_mins = spawnpoint.origin + spawnpoint.mins;
			s_mins = E (spawnpoint)->origin + E (spawnpoint)->mins;
			// s_maxs = spawnpoint.origin + spawnpoint.maxs;
			s_maxs = E (spawnpoint)->origin + E (spawnpoint)->maxs;
			// if (((p_maxs_x > s_mins_x) && (p_mins_x < s_maxs_x)) &&
			t13 = p_mins.x < s_maxs.x;
			t12 = (p_maxs.x > s_mins.x) && t13;
			if (QI (t12))
			{
				// ((p_maxs_y > s_mins_y) && (p_mins_y < s_maxs_y)) &&
				t13 = (p_maxs.y > s_mins.y) && (p_mins.y < s_maxs.y);
			}
			t12 = t12 && t13;
			if (QI (t12))
			{
				// ((p_maxs_z > s_mins_z) && (p_mins_z < s_maxs_z)))
				t13 = (p_maxs.z > s_mins.z) && (p_mins.z < s_maxs.z);
			}
			if (t12 && t13)
			{
				// dprint("player blocking spawn\n");
				bi::dprint (qstr::player_blocking_spawn_nl);
				// blocked = TRUE;
				blocked = G->TRUE_;
			}
			// p = VR_NextPlayer(p);
		}
		p = bi::find (Ent (p), fld::classname, qstr::player).ofs ();
	}
	// }
	// return blocked;
	return blocked;
}

// vr_mg_horde.qc:1814
float MGH_Active ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MGH_Active);
	float t0;
	// float() MGH_Active = { return MG1_Campaign() && MGH_horde_ent != world; };
	t0 = qc::MG1_Campaign ();
	return t0 && (G->MGH_horde_ent != G->world);
}

// vr_mg_horde.qc:1815
void MGH_CenterprintAll (Str text)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MGH_CenterprintAll);
	int p;
	// entity p = VR_Player(); while(p) { centerprint(p,text); p=VR_NextPlayer(p); }
	p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	for (;;)
	{
		frame.loop ();
		if (!p)
			break;
		qc::centerprint (Ent (p), text);
		p = bi::find (Ent (p), fld::classname, qstr::player).ofs ();
	}
	// };
}

// vr_mg_horde.qc:1818
void MGH_SilentFog (glm::vec3 org)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MGH_SilentFog);
	// WriteByte(MSG_BROADCAST,SVC_TEMPENTITY); WriteByte(MSG_BROADCAST,TE_TELEPORT);
	qc::WriteByte (to::everyoneLossy (), G->SVC_TEMPENTITY_);
	qc::WriteByte (to::everyoneLossy (), G->IID_WETSUIT_);
	// WriteCoord(MSG_BROADCAST,org_x); WriteCoord(MSG_BROADCAST,org_y); WriteCoord(MSG_BROADCAST,org_z);
	qc::WriteCoord (to::everyoneLossy (), org.x);
	qc::WriteCoord (to::everyoneLossy (), org.y);
	qc::WriteCoord (to::everyoneLossy (), org.z);
	// };
}

// vr_mg_horde.qc:1822
void MGH_PlacePickup (Ent item, float kind)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MGH_PlacePickup);
	float ternary, ternary_77503;
	int t0;
	// entity caller=self; self=item;
	const SelfScope selfScope (item);
	// item.handtouch=item.touch;
	item.set (&qfields::handtouch, E (item)->touch);
	// if(kind == 1 || kind == 2) {
	if ((kind == 1.0f) || (kind == 2.0f))
	{
		// if(kind == 1 ? cvar_hget(cvarh_vr_forcegrabbable_ammo_boxes) : cvar_hget(cvarh_vr_forcegrabbable_health_boxes)) MakeItemGrabbable();
		if (kind == 1.0f)
		{
			t0 = QI (qbi::cvar_hget (G->cvarh_vr_forcegrabbable_ammo_boxes));
			ternary = QF (t0);
		}
		else
		{
			ternary = qbi::cvar_hget (G->cvarh_vr_forcegrabbable_health_boxes);
		}
		if (ternary != 0.0f)
		{
			qc::MakeItemGrabbable (game::self ());
			// else VRScalePickup();
		}
		else
		{
			qc::VRScalePickup (game::self ());
			// } else {
			// item.carry_use = item.handtouch;
		}
	}
	else
	{
		item.set (&qfields::carry_use, E (item)->handtouch);
		// VR_PickupObj_Mark(kind == 3 ? QVR_PICKUPOBJ_ARMOUR : QVR_PICKUPOBJ_HOLSTER);
		if (kind == 3.0f)
		{
			ternary_77503 = G->TRUE_;
		}
		else
		{
			ternary_77503 = G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
		}
		qc::VR_PickupObj_Mark (game::self (), ternary_77503);
		// self=caller;
	}
	// };
}

// vr_mg_horde.qc:1834
void MGH_Revive ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MGH_Revive);
	int mainrecord, offrecord, record0, record1, record2, record3, record4, record5;
	// entity mainrecord=self.weaponinst, offrecord=self.weaponinst2;
	mainrecord = E (G->self)->weaponinst.ofs ();
	offrecord = E (G->self)->weaponinst2.ofs ();
	// entity record0=self.holsterweaponinst0;
	record0 = E (G->self)->holsterweaponinst0.ofs ();
	// entity record1=self.holsterweaponinst1;
	record1 = E (G->self)->holsterweaponinst1.ofs ();
	// entity record2=self.holsterweaponinst2;
	record2 = E (G->self)->holsterweaponinst2.ofs ();
	// entity record3=self.holsterweaponinst3;
	record3 = E (G->self)->holsterweaponinst3.ofs ();
	// entity record4=self.holsterweaponinst4;
	record4 = E (G->self)->holsterweaponinst4.ofs ();
	// entity record5=self.holsterweaponinst5;
	record5 = E (G->self)->holsterweaponinst5.ofs ();
	// self.health=self.max_health; SetChangeParms(); self.MGH_reviving=TRUE; PutClientInServer(); self.MGH_reviving=FALSE;
	game::self ().set (&qfields::health, E (G->self)->max_health);
	qc::SetChangeParms ();
	game::self ().set (&qfields::MGH_reviving, G->TRUE_);
	qc::PutClientInServer ();
	game::self ().set (&qfields::MGH_reviving, 0.0f);
	// self.weaponinst=mainrecord; self.weaponinst2=offrecord;
	game::self ().set (&qfields::weaponinst, Ent (mainrecord));
	game::self ().set (&qfields::weaponinst2, Ent (offrecord));
	// self.holsterweaponinst0=record0;
	game::self ().set (&qfields::holsterweaponinst0, Ent (record0));
	// self.holsterweaponinst1=record1;
	game::self ().set (&qfields::holsterweaponinst1, Ent (record1));
	// self.holsterweaponinst2=record2;
	game::self ().set (&qfields::holsterweaponinst2, Ent (record2));
	// self.holsterweaponinst3=record3;
	game::self ().set (&qfields::holsterweaponinst3, Ent (record3));
	// self.holsterweaponinst4=record4;
	game::self ().set (&qfields::holsterweaponinst4, Ent (record4));
	// self.holsterweaponinst5=record5;
	game::self ().set (&qfields::holsterweaponinst5, Ent (record5));
	// self.health=self.max_health; MGH_horde_set_keys(self); MGH_ResetHunger(self);
	game::self ().set (&qfields::health, E (G->self)->max_health);
	qc::MGH_horde_set_keys (G->self);
	qc::MGH_ResetHunger (G->self);
	// };
}

// vr_mg_horde.qc:1854
void MGH_DeathThink ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MGH_DeathThink);
	bool t0;
	// if(coop && MGH_HordeGetPlayersAlive() > 0) return;
	t0 = G->coop != 0.0f;
	if (t0)
	{
		t0 = qc::MGH_HordeGetPlayersAlive () > 0.0f;
	}
	if (G->coop && t0)
	{
		return;
	}
	// if(MGH_restart_queued) return;
	if (G->MGH_restart_queued != 0.0f)
	{
		return;
	}
	// MGH_restart_queued = TRUE;
	G->MGH_restart_queued = G->TRUE_;
	// serverflags = MGH_initial_serverflags;
	G->serverflags = G->MGH_initial_serverflags;
	// localcmd("restart fresh\n");
	bi::localcmd (qstr::restart_fresh_nl);
	// };
}

// vr_mg_horde.qc:1866
void MGH_ResetHunger (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MGH_ResetHunger);
	float t0;
	// void(entity p) MGH_ResetHunger = { if(MGH_Active() && (serverflags & 2)) p.MGH_hunger_time=time+10; };
	t0 = qc::MGH_Active ();
	if (t0 && (float)((int)G->serverflags & (int)2.0f))
	{
		p.set (&qfields::MGH_hunger_time, G->time + 10.0f);
	}
}

// vr_mg_horde.qc:1867
void MGH_RuneHunger (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MGH_RuneHunger);
	int p;
	// if(!MGH_Active() || !(self.spawnflags & 2)) return;
	if (!qc::MGH_Active () || !(float)((int)self->spawnflags & (int)2.0f))
	{
		return;
	}
	// entity p=VR_Player(); while(p) { p.MGH_hunger_time=time+10; p=VR_NextPlayer(p); }
	p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	for (;;)
	{
		frame.loop ();
		if (!p)
			break;
		Ent (p).set (&qfields::MGH_hunger_time, G->time + 10.0f);
		p = bi::find (Ent (p), fld::classname, qstr::player).ofs ();
	}
	// };
}

// vr_mg_horde.qc:1871
void MGH_Kill (Ent attacker)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MGH_Kill);
	const Ent self = game::self ();
	float t0, t1;
	// if(!MGH_Active()) return;
	t0 = qc::MGH_Active ();
	if (!QI (t0))
	{
		return;
	}
	// if(self.classname == "player") {
	if (QCPP_SEQ (self->classname, qstr::player))
	{
		// self.MGH_killspree=0;
		self.set (&qfields::MGH_killspree, 0.0f);
		// if(attacker.classname == "player" && attacker!=self) { attacker.MGH_killspree=0; attacker.MGH_killtime=0; attacker.frags-=2; }
		if (QCPP_SEQ (E (attacker)->classname, qstr::player) && (attacker != G->self))
		{
			attacker.set (&qfields::MGH_killspree, 0.0f);
			attacker.set (&qfields::MGH_killtime, 0.0f);
			attacker.set (&qfields::frags, E (attacker)->frags - 2.0f);
		}
		// return;
		return;
	}
	// if(!(self.flags & FL_MONSTER)) return;
	if (!QI ((float)((int)self->flags & (int)G->FL_MONSTER_)))
	{
		return;
	}
	// if(attacker.classname == "player") {
	if (QCPP_SEQ (E (attacker)->classname, qstr::player))
	{
		// attacker.frags++;
		attacker.set (&qfields::frags, E (attacker)->frags + 1.0f);
		// if(time > attacker.MGH_killtime) attacker.MGH_killspree=0;
		if (G->time > E (attacker)->MGH_killtime)
		{
			attacker.set (&qfields::MGH_killspree, 0.0f);
		}
		// attacker.MGH_killspree++; attacker.MGH_killtime=time+2;
		attacker.set (&qfields::MGH_killspree, E (attacker)->MGH_killspree + 1.0f);
		attacker.set (&qfields::MGH_killtime, G->time + 2.0f);
		// if(attacker.MGH_killspree >= 2) sprint(attacker,sprintf("Horde kill streak: %g\n",attacker.MGH_killspree));
		if (E (attacker)->MGH_killspree >= 2.0f)
		{
			bi::sprintf (qstr::horde_kill_streak_g_nl, E (attacker)->MGH_killspree);
			qc::sprint (attacker, Str (QI (F (OFS_RETURN))));
		}
		// self.MGH_corpse_expire=time+11+random()*5; self.MGH_expiring=TRUE;
	}
	t0 = G->time + 11.0f;
	t1 = qbi::random () * 5.0f;
	t0 = t0 + t1;
	self.set (&qfields::MGH_corpse_expire, t0);
	self.set (&qfields::MGH_expiring, G->TRUE_);
	// MGH_horde_spawn_powerup();
	qc::MGH_horde_spawn_powerup ();
	// MGH_remote_wavecheck();
	qc::MGH_remote_wavecheck ();
	// };
}

// vr_mg_horde.qc:1890
void MGH_PowerupFrame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MGH_PowerupFrame);
	float t1 = F (80529); // (read before written on a path: the VM's slot)
	float t0;
	int e, next;
	// if(!MGH_Active()) return;
	t0 = qc::MGH_Active ();
	if (!QI (t0))
	{
		return;
	}
	// entity e=findflags(world,MGH_expiring,1); while(e) {
	e = bi::findflags (G->world, fld::MGH_expiring, 1.0f).ofs ();
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		// entity next=findflags(e,MGH_expiring,1);
		next = bi::findflags (Ent (e), fld::MGH_expiring, 1.0f).ofs ();
		// if(e.MGH_corpse_expire > 0 && e.health <= 0) {
		t0 = E (e)->MGH_corpse_expire > 0.0f;
		if (QI (t0))
		{
			t1 = E (e)->health <= 0.0f;
		}
		if (t0 && t1)
		{
			// if(time >= e.MGH_corpse_expire) { VR_Carry_Forget(e); VR_Head_StopFlies(e); remove(e); e=next; continue; }
			if (G->time >= E (e)->MGH_corpse_expire)
			{
				qc::VR_Carry_Forget (Ent (e));
				qc::VR_Head_StopFlies (Ent (e));
				bi::remove (Ent (e));
				e = next;
				continue;
			}
			// else if(time > e.MGH_corpse_expire-1) e.alpha=e.MGH_corpse_expire-time;
			if (G->time > (E (e)->MGH_corpse_expire + -1.0f))
			{
				t1 = QF (QCPP_ADDRESS (e, fld::alpha, 154640));
				QCPP_STOREP (QI (t1), QI (E (e)->MGH_corpse_expire - G->time));
			}
			// if(e.MGH_powerup_expire > 0) {
		}
		if (E (e)->MGH_powerup_expire > 0.0f)
		{
			// if(time >= e.MGH_powerup_expire) { VR_Carry_Forget(e); remove(e); }
			if (G->time >= E (e)->MGH_powerup_expire)
			{
				qc::VR_Carry_Forget (Ent (e));
				bi::remove (Ent (e));
				// else if(time > e.MGH_powerup_expire-4) e.alpha=(e.MGH_powerup_expire-time)*0.25;
			}
			else if (G->time > (E (e)->MGH_powerup_expire + -4.0f))
			{
				t1 = QF (QCPP_ADDRESS (e, fld::alpha, 154660));
				QCPP_STOREP (QI (t1), QI ((E (e)->MGH_powerup_expire - G->time) * 0.25f));
			}
			// e=next;
		}
		e = next;
	}
	// }
	// };
}

// vr_mg_horde.qc:1906
Ent MGH_SelectSpawn (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MGH_SelectSpawn);
	float t1 = F (80529); // (read before written on a path: the VM's slot)
	float blocked, t0;
	int spot, thing;
	// if(!MGH_Active()) return world;
	t0 = qc::MGH_Active ();
	if (!QI (t0))
	{
		return G->world;
	}
	// entity spot=find(world,classname,"info_player_coop");
	spot = bi::find (G->world, fld::classname, qstr::info_player_coop).ofs ();
	// while(spot) {
	for (;;)
	{
		frame.loop ();
		if (!spot)
			break;
		// entity thing=findradius(spot.origin,64); float blocked=FALSE;
		RadiusList inRange (E (spot)->origin, 64.0f);
		thing = inRange.next ();
		blocked = 0.0f;
		// while(thing) { if(thing.classname=="player" && thing.health>0 && thing!=self) blocked=TRUE; thing=thing.chain; }
		for (;;)
		{
			frame.loop ();
			if (!thing)
				break;
			t0 = QCPP_SEQ (E (thing)->classname, qstr::player) && E (thing)->health > 0.0f;
			t1 = thing != self.ofs ();
			if (t0 && t1)
			{
				blocked = G->TRUE_;
			}
			thing = inRange.next ();
		}
		// if(!blocked) return spot;
		if (!QI (blocked))
		{
			return Ent (spot);
		}
		// spot=find(spot,classname,"info_player_coop");
		spot = bi::find (Ent (spot), fld::classname, qstr::info_player_coop).ofs ();
	}
	// }
	// return world;
	return G->world;
}

// vr_mg_horde.qc:1918
void MGH_powerup_touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MGH_powerup_touch);
	float t1 = F (80529); // (read before written on a path: the VM's slot)
	int t0;
	// if(other.classname != "player" || other.health <= 0 || self.model == string_null) return;
	t0 = QI (QCPP_SNE (E (G->other)->classname, qstr::player));
	if (!t0)
	{
		t1 = E (G->other)->health <= 0.0f;
	}
	t0 = QI (QF (t0) || t1);
	if (!t0)
	{
		t1 = QCPP_SEQ (E (G->self)->model, G->string_null);
	}
	if (QF (t0) || t1)
	{
		return;
	}
	// powerup_touch(); VR_Carry_Forget(self); remove(self);
	qc::powerup_touch ();
	qc::VR_Carry_Forget (G->self);
	bi::remove (G->self);
	// };
}

// vr_mg_horde.qc:1923
void MGH_MarkMonster (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MGH_MarkMonster);
	float t0, t1;
	// void() MGH_MarkMonster = { if((self.flags & FL_MONSTER) && self.health > 0) self.MGH_category=MGH_CATEGORY_MONSTER; };
	t0 = (float)((int)self->flags & (int)G->FL_MONSTER_);
	t1 = t0 != 0.0f;
	if (QI (t1))
	{
		t1 = self->health > 0.0f;
	}
	if (t0 && t1)
	{
		self.set (&qfields::MGH_category, game::Str (G->MGH_CATEGORY_MONSTER_));
	}
}

// vr_mg_horde.qc:1925
Str MGH_NextArena ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MGH_NextArena);
	float current, i, tries;
	int name;
	bool t0;
	// float current=0, i=1;
	current = 0.0f;
	i = 1.0f;
	// while(i<=7) { if(mapname==sprintf("horde%g",i)) current=i; i++; }
	for (;;)
	{
		frame.loop ();
		if (!(i <= 7.0f))
			break;
		bi::sprintf (qstr::horde_g, i);
		if (QCPP_SEQ (G->mapname, I (OFS_RETURN)))
		{
			current = i;
		}
		i = i + 1.0f;
	}
	// i=current+1; float tries=0;
	i = current + 1.0f;
	tries = 0.0f;
	// while(tries<7) { if(i>7) i=1; string name=sprintf("horde%g",i); if(fileexists(sprintf("maps/%s.bsp",name))) return name; i++; tries++; }
	for (;;)
	{
		frame.loop ();
		if (!(tries < 7.0f))
			break;
		if (i > 7.0f)
		{
			i = 1.0f;
		}
		name = bi::sprintf (qstr::horde_g, i).id ();
		t0 = bi::fileexists (bi::sprintf (qstr::maps_s_bsp, name)) != 0.0f;
		if (t0)
		{
			return Str (name);
		}
		i = i + 1.0f;
		tries = tries + 1.0f;
	}
	// return mapname;
	return G->mapname;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ArrayGet_MGH_SQUADS ()
{
	float* const qg = qcvm->globals;
	qc::ArrayGet_MGH_SQUADS (F (OFS_PARM0));
}
void ArrayGet_MGH_WAVES ()
{
	float* const qg = qcvm->globals;
	qc::ArrayGet_MGH_WAVES (F (OFS_PARM0));
}
void MGH_HordeGetPlayersAlive ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::MGH_HordeGetPlayersAlive ();
}
void MGH_HordeGetMonstersAlive ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::MGH_HordeGetMonstersAlive ();
}
void MGH_HordeFindTarget ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::MGH_HordeFindTarget ().ofs ();
}
void MGH_monster_start_use ()
{
	float* const qg = qcvm->globals;
	qc::MGH_monster_start_use (game::self ());
	QCPP_DONEG ();
}
void info_monster_start ()
{
	float* const qg = qcvm->globals;
	qc::info_monster_start (game::self ());
	QCPP_DONEG ();
}
void info_monster_start_ranged ()
{
	float* const qg = qcvm->globals;
	qc::info_monster_start_ranged (game::self ());
	QCPP_DONEG ();
}
void info_monster_start_flying ()
{
	float* const qg = qcvm->globals;
	qc::info_monster_start_flying (game::self ());
	QCPP_DONEG ();
}
void info_monster_start_boss ()
{
	float* const qg = qcvm->globals;
	qc::info_monster_start_boss (game::self ());
	QCPP_DONEG ();
}
void info_horde_ammo ()
{
	float* const qg = qcvm->globals;
	qc::info_horde_ammo (game::self ());
	QCPP_DONEG ();
}
void info_horde_item ()
{
	float* const qg = qcvm->globals;
	qc::info_horde_item (game::self ());
	QCPP_DONEG ();
}
void info_horde_key ()
{
	float* const qg = qcvm->globals;
	qc::info_horde_key (game::self ());
	QCPP_DONEG ();
}
void MGH_PrecacheMonsters ()
{
	float* const qg = qcvm->globals;
	qc::MGH_PrecacheMonsters ();
	QCPP_DONEG ();
}
void MGH_SpawnMonster ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::MGH_SpawnMonster (Str (I (OFS_PARM0)), QV (OFS_PARM1), QV (OFS_PARM2)).ofs ();
}
void MGH_MonsterStart ()
{
	float* const qg = qcvm->globals;
	qc::MGH_MonsterStart ();
	QCPP_DONEG ();
}
void MGH_horde_ammo_touch ()
{
	float* const qg = qcvm->globals;
	qc::MGH_horde_ammo_touch ();
	QCPP_DONEG ();
}
void MGH_horde_health_touch ()
{
	float* const qg = qcvm->globals;
	qc::MGH_horde_health_touch (game::self ());
	QCPP_DONEG ();
}
void MGH_horde_armor_touch ()
{
	float* const qg = qcvm->globals;
	qc::MGH_horde_armor_touch (game::self ());
	QCPP_DONEG ();
}
void MGH_horde_print_keys ()
{
	float* const qg = qcvm->globals;
	qc::MGH_horde_print_keys ();
	QCPP_DONEG ();
}
void MGH_horde_set_keys ()
{
	float* const qg = qcvm->globals;
	qc::MGH_horde_set_keys (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void MGH_horde_key_set_all ()
{
	float* const qg = qcvm->globals;
	qc::MGH_horde_key_set_all (F (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void MGH_horde_key_give_all ()
{
	float* const qg = qcvm->globals;
	qc::MGH_horde_key_give_all (F (OFS_PARM0));
	QCPP_DONEG ();
}
void MGH_horde_key_remove_all ()
{
	float* const qg = qcvm->globals;
	qc::MGH_horde_key_remove_all (F (OFS_PARM0));
	QCPP_DONEG ();
}
void MGH_horde_key_give ()
{
	float* const qg = qcvm->globals;
	qc::MGH_horde_key_give (F (OFS_PARM0));
	QCPP_DONEG ();
}
void MGH_horde_key_spend ()
{
	float* const qg = qcvm->globals;
	qc::MGH_horde_key_spend (F (OFS_PARM0));
	QCPP_DONEG ();
}
void MGH_horde_key_touch ()
{
	float* const qg = qcvm->globals;
	qc::MGH_horde_key_touch (game::self ());
	QCPP_DONEG ();
}
void MGH_SpawnAmmo ()
{
	float* const qg = qcvm->globals;
	qc::MGH_SpawnAmmo ();
	QCPP_DONEG ();
}
void MGH_SpawnItem ()
{
	float* const qg = qcvm->globals;
	qc::MGH_SpawnItem ();
	QCPP_DONEG ();
}
void MGH_SpawnKey ()
{
	float* const qg = qcvm->globals;
	qc::MGH_SpawnKey (F (OFS_PARM0));
	QCPP_DONEG ();
}
void MGH_SpawnGoldKey ()
{
	float* const qg = qcvm->globals;
	qc::MGH_SpawnGoldKey ();
	QCPP_DONEG ();
}
void MGH_SpawnSilverKey ()
{
	float* const qg = qcvm->globals;
	qc::MGH_SpawnSilverKey ();
	QCPP_DONEG ();
}
void MGH_GetKey ()
{
	float* const qg = qcvm->globals;
	qc::MGH_GetKey (game::self ());
	QCPP_DONEG ();
}
void MGH_SpawnSquad2 ()
{
	float* const qg = qcvm->globals;
	qc::MGH_SpawnSquad2 (Str (I (OFS_PARM0)), QV (OFS_PARM1), QV (OFS_PARM2));
	QCPP_DONEG ();
}
void MGH_WaveRow ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::MGH_WaveRow (F (OFS_PARM0), F (OFS_PARM1), F (OFS_PARM2));
}
void MGH_HordeFindSpawnpoint ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::MGH_HordeFindSpawnpoint (F (OFS_PARM0)).ofs ();
}
void MGH_SpawnWave2 ()
{
	float* const qg = qcvm->globals;
	qc::MGH_SpawnWave2 ();
	QCPP_DONEG ();
}
void MGH_SpawnWavePrep ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::MGH_SpawnWavePrep ();
}
void MGH_Countdown4 ()
{
	float* const qg = qcvm->globals;
	qc::MGH_Countdown4 ();
	QCPP_DONEG ();
}
void MGH_Countdown3 ()
{
	float* const qg = qcvm->globals;
	qc::MGH_Countdown3 (game::self ());
	QCPP_DONEG ();
}
void MGH_Countdown2 ()
{
	float* const qg = qcvm->globals;
	qc::MGH_Countdown2 (game::self ());
	QCPP_DONEG ();
}
void MGH_Countdown ()
{
	float* const qg = qcvm->globals;
	qc::MGH_Countdown ();
	QCPP_DONEG ();
}
void MGH_RespawnAllPlayers ()
{
	float* const qg = qcvm->globals;
	qc::MGH_RespawnAllPlayers ();
	QCPP_DONEG ();
}
void MGH_Wavecheck ()
{
	float* const qg = qcvm->globals;
	qc::MGH_Wavecheck ();
	QCPP_DONEG ();
}
void MGH_SetHorde ()
{
	float* const qg = qcvm->globals;
	qc::MGH_SetHorde (game::self ());
	QCPP_DONEG ();
}
void horde_manager ()
{
	float* const qg = qcvm->globals;
	qc::horde_manager (game::self ());
	QCPP_DONEG ();
}
void MGH_PowerupFade ()
{
	float* const qg = qcvm->globals;
	qc::MGH_PowerupFade (game::self ());
	QCPP_DONEG ();
}
void MGH_horde_powerup_think ()
{
	float* const qg = qcvm->globals;
	qc::MGH_horde_powerup_think (game::self ());
	QCPP_DONEG ();
}
void MGH_horde_spawn_powerup ()
{
	float* const qg = qcvm->globals;
	qc::MGH_horde_spawn_powerup ();
	QCPP_DONEG ();
}
void MGH_remote_wavecheck ()
{
	float* const qg = qcvm->globals;
	qc::MGH_remote_wavecheck ();
	QCPP_DONEG ();
}
void MGH_CheckBlockedSpawn ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::MGH_CheckBlockedSpawn (Ent (I (OFS_PARM0)));
}
void MGH_Active ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::MGH_Active ();
}
void MGH_CenterprintAll ()
{
	float* const qg = qcvm->globals;
	qc::MGH_CenterprintAll (Str (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void MGH_SilentFog ()
{
	float* const qg = qcvm->globals;
	qc::MGH_SilentFog (QV (OFS_PARM0));
	QCPP_DONEG ();
}
void MGH_PlacePickup ()
{
	float* const qg = qcvm->globals;
	qc::MGH_PlacePickup (Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void MGH_Revive ()
{
	float* const qg = qcvm->globals;
	qc::MGH_Revive ();
	QCPP_DONEG ();
}
void MGH_DeathThink ()
{
	float* const qg = qcvm->globals;
	qc::MGH_DeathThink ();
	QCPP_DONEG ();
}
void MGH_ResetHunger ()
{
	float* const qg = qcvm->globals;
	qc::MGH_ResetHunger (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void MGH_RuneHunger ()
{
	float* const qg = qcvm->globals;
	qc::MGH_RuneHunger (game::self ());
	QCPP_DONEG ();
}
void MGH_Kill ()
{
	float* const qg = qcvm->globals;
	qc::MGH_Kill (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void MGH_PowerupFrame ()
{
	float* const qg = qcvm->globals;
	qc::MGH_PowerupFrame ();
	QCPP_DONEG ();
}
void MGH_SelectSpawn ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::MGH_SelectSpawn (game::self ()).ofs ();
}
void MGH_powerup_touch ()
{
	float* const qg = qcvm->globals;
	qc::MGH_powerup_touch ();
	QCPP_DONEG ();
}
void MGH_MarkMonster ()
{
	float* const qg = qcvm->globals;
	qc::MGH_MarkMonster (game::self ());
	QCPP_DONEG ();
}
void MGH_NextArena ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::MGH_NextArena ().id ();
}
} // namespace qct
