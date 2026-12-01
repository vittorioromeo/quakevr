// vr_mg3_test.cpp -- the game code of QuakeC's vr_mg3_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "decls/vr_mg3.h"
#include "decls/base.h"
#include "decls/combat.h"
#include "decls/items.h"
#include "decls/vr.h"
#include "decls/vr_mg.h"
#include "gview/vr_mg3_test.h"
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
constexpr int MG3_T_want = 2732;
constexpr int aggro_target = 703;
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int MG3_T_Report = 4748;
constexpr int MG3_T_Caps = 4749;
constexpr int MG3_T_IsUpgrade = 4750;
constexpr int MG3_T_Collect = 4751;
constexpr int MG3_T_Sink = 4752;
constexpr int MG3_T_SinkCount = 4753;
constexpr int MG3_T_Spawn = 4754;
constexpr int MG3_T_Touch = 4755;
constexpr int MG3_T_Use = 4756;
constexpr int MG3_T_TriggersLate = 4757;
constexpr int MG3_T_Triggers = 4758;
constexpr int MG3_T_RepeatersLate = 4759;
constexpr int MG3_T_Repeaters = 4760;
constexpr int MG3_T_KeysLate = 4761;
constexpr int MG3_T_Keys = 4762;
constexpr int MG3_T_Take = 4763;
constexpr int MG3_T_LavaHurts = 4764;
constexpr int MG3_T_Items = 4765;
constexpr int MG3_T_Runes = 4766;
constexpr int MG3_T_DoorOpen = 4767;
constexpr int MG3_T_HubLate = 4768;
constexpr int MG3_T_Hub = 4769;
constexpr int MG3_T_RuneReport = 4770;
constexpr int MG3_T_Named = 4771;
constexpr int MG3_T_Skill = 4772;
constexpr int MG3_T_SkillButtons = 4773;
constexpr int MG3_T_Holster = 4774;
constexpr int MG3_T_SeedLoadout = 4775;
constexpr int MG3_T_CheckLoadout = 4776;
constexpr int MG3_T_BNDamage = 4777;
constexpr int MG3_T_RouteReport = 4778;
constexpr int MG3_T_RouteMap = 4779;
constexpr int MG3_T_RouteWalk = 4780;
constexpr int MG3_T_RouteFrame = 4781;
constexpr int MG3_T_PressButton = 4782;
constexpr int MG3_T_KillMonster = 4783;
constexpr int MG3_T_RuneState = 4784;
constexpr int MG3_T_Sacrifices = 4785;
constexpr int MG3_TestFrame = 4786;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm a_rune_taken_sets_its_bit {61750}; // "a rune taken sets its bit"
constexpr game::StrImm a_shard_5_green_armour {61726}; // "a shard: 5 green armour"
constexpr game::StrImm a_shard_is_an_armour_object {61725}; // "a shard is an armour object (force-grabbable, worn or put..."
constexpr game::StrImm a_shard_on_yellow_armour_adds {61730}; // "a shard on yellow armour adds 5, keeps yellow"
constexpr game::StrImm a_trigger_brought_item_appears_when {61748}; // "a trigger-brought item appears when used"
constexpr game::StrImm aggro_groups_off_upstream_nothing_else {61712}; // "aggro groups off (upstream): nothing else wakes"
constexpr game::StrImm ammo_g_g_g_g_nl {61776}; // " ammo %g %g %g %g\n"
constexpr game::StrImm and_discovers_it_for_good_the {61744}; // "and discovers it for good (the menu)"
constexpr game::StrImm armed {57471}; // "armed"
constexpr game::StrImm armour_and_ammunition_kept {61779}; // "armour and ammunition kept"
constexpr game::StrImm bloody_nightmare_80_dealt_120_taken {61783}; // "Bloody Nightmare: 80% dealt, 120% taken (else 100%)"
constexpr game::StrImm bn_button {61766}; // "bn_button"
constexpr game::StrImm boss {61606}; // "boss"
constexpr game::StrImm boss2 {55734}; // "boss2"
constexpr game::StrImm bound_other_ammo_caps_at_the {61645}; // "bound_other_ammo caps at the capacities"
constexpr game::StrImm buttons {61767}; // "buttons"
constexpr game::StrImm caps {61649}; // "caps"
constexpr game::StrImm caps_g_g_g_g_g {61787}; // " caps %g %g %g %g %g\n"
constexpr game::StrImm cells_10_once_filled {61665}; // "cells +10 once, filled"
constexpr game::StrImm cells_g_before_g_g_g {61657}; // " cells %g (before %g %g %g %g %g)\n"
constexpr game::StrImm clips_g_g_g_g_g {61790}; // " clips %g %g %g %g %g %g"
constexpr game::StrImm counted_repeaters_blasted_their_counts {61707}; // "counted repeaters blasted their counts"
constexpr game::StrImm damage {61478}; // "damage"
constexpr game::StrImm door {55536}; // "door"
constexpr game::StrImm doorgroup_relay_fires_only_with_every {61699}; // "doorgroup relay fires only with every door at its goal"
constexpr game::StrImm each_relay_fires_on_the_first {61718}; // "each relay fires on the first hit taken below its fractio..."
constexpr game::StrImm each_relay_fires_once_then_is {61719}; // "each relay fires once, then is gone"
constexpr game::StrImm each_rune_s_doors_open_with {61759}; // "each rune's doors open with that rune only"
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm every_door_relay_toggles_its_doors {61689}; // "every door relay toggles its doors and buttons by state"
constexpr game::StrImm every_draught_moves_the_player_by {61737}; // "every draught moves the player by its height or to its de..."
constexpr game::StrImm every_repeater_fired {61706}; // "every repeater fired"
constexpr game::StrImm every_silent_teleport_moves_the_player {
    61685}; // "every silent teleport moves the player by its height into..."
constexpr game::StrImm every_upgrade_is_taken_by_its {61658}; // "every upgrade is taken by its pickup"
constexpr game::StrImm exit {61757}; // "exit"
constexpr game::StrImm explosion_repeater_blasts_at_once {61700}; // "explosion repeater blasts at once without a delay"
constexpr game::StrImm explosion_repeater_count_3_blasts_then {61679}; // "explosion repeater: count 3 blasts, then gone"
constexpr game::StrImm func_axe_button {53772}; // "func_axe_button"
constexpr game::StrImm func_button {54047}; // "func_button"
constexpr game::StrImm func_door {56900}; // "func_door"
constexpr game::StrImm g_g_g_g_items_g {61775}; // " %g %g %g %g items %g armour %g"
constexpr game::StrImm g_g_g_nl {61638}; // " %g %g %g\n"
constexpr game::StrImm head {57789}; // "head"
constexpr game::StrImm health_capacity_10_once {61660}; // "health capacity +10 once"
constexpr game::StrImm health_filled_to_the_new_capacity {61661}; // "health filled to the new capacity (a known upgrade: none)"
constexpr game::StrImm hidden {61807}; // "hidden"
constexpr game::StrImm holsters_guns_and_sword_gone_the {61778}; // "holsters: guns and sword gone, the axe back in its holste..."
constexpr game::StrImm hub {56534}; // "hub"
constexpr game::StrImm ids_g_g_g_g_g {61791}; // " ids %g %g %g %g %g %g\n"
constexpr game::StrImm info_intermission {56502}; // "info_intermission"
constexpr game::StrImm item_armor_shard {53901}; // "item_armor_shard"
constexpr game::StrImm item_artifact_lavasuit {54000}; // "item_artifact_lavasuit"
constexpr game::StrImm item_draught_insight {61731}; // "item_draught_insight"
constexpr game::StrImm item_draught_stupor {61732}; // "item_draught_stupor"
constexpr game::StrImm item_head_hellknight {61741}; // "item_head_hellknight"
constexpr game::StrImm item_health {54263}; // "item_health"
constexpr game::StrImm item_sigil {53882}; // "item_sigil"
constexpr game::StrImm item_upgrade_cells {61654}; // "item_upgrade_cells"
constexpr game::StrImm item_upgrade_health {61650}; // "item_upgrade_health"
constexpr game::StrImm item_upgrade_nails {61652}; // "item_upgrade_nails"
constexpr game::StrImm item_upgrade_rockets {61653}; // "item_upgrade_rockets"
constexpr game::StrImm item_upgrade_shells {61651}; // "item_upgrade_shells"
constexpr game::StrImm items {61749}; // "items"
constexpr game::StrImm its_killtarget_is_gone {61745}; // "its killtarget is gone"
constexpr game::StrImm keys {61714}; // "keys"
constexpr game::StrImm lava_g_multi_g_plasma_g {61641}; // " lava %g multi %g plasma %g\n"
constexpr game::StrImm map1 {55736}; // "map1"
constexpr game::StrImm map2 {55737}; // "map2"
constexpr game::StrImm map2b {55738}; // "map2b"
constexpr game::StrImm map3 {55739}; // "map3"
constexpr game::StrImm map4 {55740}; // "map4"
constexpr game::StrImm map5 {55741}; // "map5"
constexpr game::StrImm map6 {55742}; // "map6"
constexpr game::StrImm map7 {55743}; // "map7"
constexpr game::StrImm map8 {55744}; // "map8"
constexpr game::StrImm megahealth_stops_at_the_mega_cap {61648}; // "megahealth stops at the mega cap"
constexpr game::StrImm mg3btn_no_button_g_g_buttons {61799}; // "mg3btn: no button %g (%g buttons)\n"
constexpr game::StrImm mg3btn_press_g_s_s_target {61800}; // "mg3btn: press %g %s %s target %s killtarget %s health %g\n"
constexpr game::StrImm mg3kill_kill_g_s_target_s {61802}; // "mg3kill: kill %g %s target %s health %g\n"
constexpr game::StrImm mg3kill_killed_g_health_g_trace {61803}; // "mg3kill: killed %g health %g trace %g\n"
constexpr game::StrImm mg3kill_no_monster_g_g_monsters {61801}; // "mg3kill: no monster %g (%g monsters)\n"
constexpr game::StrImm mg3route_died_health_g_deadflag_g {61797}; // "mg3route: died health %g deadflag %g\n"
constexpr game::StrImm mg3route_four_runes_given_serverflags_g {61798}; // "mg3route: four runes given: serverflags %g\n"
constexpr game::StrImm mg3route_hands_g_g_clips_g {61788}; // "mg3route: hands %g/%g clips %g/%g ids %g/%g\n"
constexpr game::StrImm mg3route_holsters_g_g_g_g {61789}; // "mg3route: holsters %g %g %g %g %g %g"
constexpr game::StrImm mg3route_masks_g_g_g_g {61786}; // "mg3route: masks %g %g %g %g %g bloody %g"
constexpr game::StrImm mg3route_player_health_g_max_g {61785}; // "mg3route: player health %g max %g armor %g shells %g nail..."
constexpr game::StrImm mg3route_report_map_s_skill_g {61784}; // "mg3route: report map %s skill %g serverflags %g runes %g ..."
constexpr game::StrImm mg3route_seeded_equipment_and_masks_5 {61794}; // "mg3route: seeded equipment and masks 5 2 8192 16384 1\n"
constexpr game::StrImm mg3route_skill_brush_g_found_g {61796}; // "mg3route: skill brush %g found %g: skill cvar %g\n"
constexpr game::StrImm mg3route_walk_s_no_exit_to {61792}; // "mg3route: walk %s no exit to %s\n"
constexpr game::StrImm mg3route_walk_s_s_fits_g {61793}; // "mg3route: walk %s -> %s fits %g\n"
constexpr game::StrImm mg3rune_g_sacrifices_made_nl {61811}; // "mg3rune: %g sacrifices made\n"
constexpr game::StrImm mg3rune_player_at_v_nl {61804}; // "mg3rune: player at %v\n"
constexpr game::StrImm mg3rune_sigil_s_s_solid_g {61805}; // "mg3rune: sigil %s %s solid %g modelindex %g\n"
constexpr game::StrImm mg3rune_trigger_s_s_nl {61808}; // "mg3rune: trigger %s %s\n"
constexpr game::StrImm mg3test {61642}; // "mg3test"
constexpr game::StrImm mg3test_added_health_bit_64_nl {61814}; // "mg3test: added health bit 64\n"
constexpr game::StrImm mg3test_aggro_s_groups_g_g {61710}; // "mg3test: aggro %s (groups %g): %g of %g named woke\n"
constexpr game::StrImm mg3test_ammo_shells_g_nails_g {61636}; // "mg3test: ammo shells %g nails %g rockets %g cells %g\n"
constexpr game::StrImm mg3test_bloody_nightmare_g_50_on {61782}; // "mg3test: Bloody Nightmare %g: 50 on a %s deals %g; 10 fro..."
constexpr game::StrImm mg3test_bloody_nightmare_new_game {61816}; // "mg3test: Bloody Nightmare new game: serverflags %g\n"
constexpr game::StrImm mg3test_bounded_shells_g_nails_g {61644}; // "mg3test: bounded shells %g nails %g rockets %g cells %g"
constexpr game::StrImm mg3test_caps_campaign_g_skill_g {61639}; // "mg3test: caps campaign %g skill %g dm %g health %g max_he..."
constexpr game::StrImm mg3test_caps_health_g_shells_g {61656}; // "mg3test: caps health %g shells %g nails %g rockets %g"
constexpr game::StrImm mg3test_changelevel_to_s_nl {61815}; // "mg3test: changelevel to %s\n"
constexpr game::StrImm mg3test_chthon_beaten_serverflags_g_nl {61818}; // "mg3test: Chthon beaten, serverflags %g\n"
constexpr game::StrImm mg3test_dawn_of_the_machine_campaign {61812}; // "mg3test: Dawn of the Machine campaign required (Official ..."
constexpr game::StrImm mg3test_door_relay_s_s_state {61687}; // "mg3test: door relay %s: %s state %g (want %g)\n"
constexpr game::StrImm mg3test_g_door_relays_g_toggled {61688}; // "mg3test: %g door relays, %g toggled their targets (%g doo..."
constexpr game::StrImm mg3test_g_hits_of_5_relays {61717}; // "mg3test: %g hits of 5%%: relays fired %g (due %g), %g hit..."
constexpr game::StrImm mg3test_g_items_wait_for_a {61747}; // "mg3test: %g items wait for a trigger\n"
constexpr game::StrImm mg3test_g_runes_taken_serverflags_g {61751}; // "mg3test: %g runes taken: serverflags %g -> %g (runes %g)\n"
constexpr game::StrImm mg3test_g_shards_taken_g_hidden {61727}; // "mg3test: %g shards taken (%g hidden), armour %g type %g\n"
constexpr game::StrImm mg3test_g_silent_teleports_g_moved {61684}; // "mg3test: %g silent teleports, %g moved by their height, %..."
constexpr game::StrImm mg3test_hands_g_g_holsters_g {61637}; // "mg3test: hands %g/%g holsters %g %g %g"
constexpr game::StrImm mg3test_head_taken_serverflags_g_g {61742}; // "mg3test: head taken: serverflags %g -> %g skill %g discov..."
constexpr game::StrImm mg3test_healed_g_mega_g_nl {61646}; // "mg3test: healed %g mega %g\n"
constexpr game::StrImm mg3test_hub_serverflags_g_head_g {61765}; // "mg3test: hub serverflags %g: head %g bn_button %g buttons..."
constexpr game::StrImm mg3test_hub_with_serverflags_g_g {61758}; // "mg3test: hub with serverflags %g (%g runes): rune doors %..."
constexpr game::StrImm mg3test_intermission_g_next_map_s {61820}; // "mg3test: intermission %g, next map %s\n"
constexpr game::StrImm mg3test_lava_suit_g_s_lava {61738}; // "mg3test: lava suit %g s; lava/slime hurt (1 lava, 2 slime..."
constexpr game::StrImm mg3test_loadout_serverflags_g_skill_g {61774}; // "mg3test: loadout serverflags %g skill %g bloody %g: hands..."
constexpr game::StrImm mg3test_lore_s_nl {61723}; // "mg3test: lore %s\n"
constexpr game::StrImm mg3test_masks_live_g_g_g {61633}; // "mg3test: masks live %g %g %g %g %g bloody %g"
constexpr game::StrImm mg3test_no_head_here_serverflags_g {61746}; // "mg3test: no head here (serverflags %g); megahealths %g\n"
constexpr game::StrImm mg3test_no_monster_for_the_damage {61781}; // "mg3test: no monster for the damage check\n"
constexpr game::StrImm mg3test_no_monster_with_a_health {61720}; // "mg3test: no monster with a health_target relay here\n"
constexpr game::StrImm mg3test_no_skill_buttons_here_nl {61769}; // "mg3test: no skill buttons here\n"
constexpr game::StrImm mg3test_no_sleeping_monster_with_an {61721}; // "mg3test: no sleeping monster with an aggro_target here\n"
constexpr game::StrImm mg3test_not_a_bloody_nightmare_game {61777}; // "mg3test: not a Bloody Nightmare game: nothing stripped\n"
constexpr game::StrImm mg3test_player_health_g_max_g {61635}; // "mg3test: player health %g max %g armor %g items %g\n"
constexpr game::StrImm mg3test_repeaters_g_used_g_done {61705}; // "mg3test: repeaters %g used, %g done and gone, %g still go..."
constexpr game::StrImm mg3test_report_map_s_worldtype_g {61632}; // "mg3test: report map %s worldtype %g skill %g serverflags ..."
constexpr game::StrImm mg3test_s_health_g_g_health {61716}; // "mg3test: %s health %g/%g health_target %s (%g relays, fra..."
constexpr game::StrImm mg3test_s_height_g_s_v {61733}; // "mg3test: %s height %g%s: %v -> %v %s\n"
constexpr game::StrImm mg3test_s_with_g_runes_g {61763}; // "mg3test: %s with %g runes: %g monsters, %g items, %g inte..."
constexpr game::StrImm mg3test_seeded_holsters_5_11_0 {61773}; // "mg3test: seeded holsters 5 11 0 13 4 3 (hands empty), yel..."
constexpr game::StrImm mg3test_seeded_masks_5_2_8192 {61813}; // "mg3test: seeded masks 5 2 8192 16384 1 bloody 3\n"
constexpr game::StrImm mg3test_shub_beaten_nl {61819}; // "mg3test: Shub beaten\n"
constexpr game::StrImm mg3test_silent_teleport_at_v_lands {61683}; // "mg3test: silent teleport at %v lands in solid at %v\n"
constexpr game::StrImm mg3test_the_exit_to_s_leads {61817}; // "mg3test: the exit to %s leads to %s\n"
constexpr game::StrImm mg3test_unknown_request_g_nl {61821}; // "mg3test: unknown request %g\n"
constexpr game::StrImm mg3test_upgrades_on_s_flag_g {61655}; // "mg3test: upgrades on %s flag %g: %g found, %g taken, %g f..."
constexpr game::StrImm mg3test_used_g_explosion_repeaters_nl {61709}; // "mg3test: used %g explosion repeaters\n"
constexpr game::StrImm mg3tt {61690}; // "mg3tt"
constexpr game::StrImm mg3tt_always {61670}; // "mg3tt_always"
constexpr game::StrImm mg3tt_cat {61698}; // "mg3tt_cat"
constexpr game::StrImm mg3tt_door {61697}; // "mg3tt_door"
constexpr game::StrImm mg3tt_group {61696}; // "mg3tt_group"
constexpr game::StrImm mg3tt_health {61715}; // "mg3tt_health"
constexpr game::StrImm mg3tt_kill {61702}; // "mg3tt_kill"
constexpr game::StrImm mg3tt_multi {61672}; // "mg3tt_multi"
constexpr game::StrImm mg3tt_multi16 {61674}; // "mg3tt_multi16"
constexpr game::StrImm mg3tt_multi64 {61676}; // "mg3tt_multi64"
constexpr game::StrImm mg3tt_music {61693}; // "mg3tt_music"
constexpr game::StrImm mg3tt_repeater {61678}; // "mg3tt_repeater"
constexpr game::StrImm mg3tt_victim {61701}; // "mg3tt_victim"
constexpr game::StrImm mghub_presser {61536}; // "mghub_presser"
constexpr game::StrImm misc_corpse {61762}; // "misc_corpse"
constexpr game::StrImm misc_sacrifice {56478}; // "misc_sacrifice"
constexpr game::StrImm monster {57159}; // "monster_"
constexpr game::StrImm multitouch_fires_once_on_the_first {61691}; // "multitouch fires once on the first touch"
constexpr game::StrImm multitouch_first_touch_then_emptied {61673}; // "multitouch: first touch, then emptied"
constexpr game::StrImm multitouch_ignore_first_touch_emptied {61675}; // "multitouch IGNORE_FIRST_TOUCH: emptied only"
constexpr game::StrImm multitouch_require_onground_an_airborne {
    61677}; // "multitouch REQUIRE_ONGROUND: an airborne player does nothing"
constexpr game::StrImm n0 {53525}; // "0"
constexpr game::StrImm n1 {54853}; // "1"
constexpr game::StrImm n3 {54890}; // "3"
constexpr game::StrImm n4 {54990}; // "4"
constexpr game::StrImm nails_10_once_filled {61663}; // "nails +10 once, filled"
constexpr game::StrImm ng {61768}; // "ng"
constexpr game::StrImm ok {61735}; // "ok"
constexpr game::StrImm ordinary_healing_stops_at_the_capacity {61647}; // "ordinary healing stops at the capacity"
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm repeaters {61708}; // "repeaters"
constexpr game::StrImm rockets_10_once_filled {61664}; // "rockets +10 once, filled"
constexpr game::StrImm rune_1 {61753}; // "rune_1"
constexpr game::StrImm rune_2 {61754}; // "rune_2"
constexpr game::StrImm rune_3 {61755}; // "rune_3"
constexpr game::StrImm rune_4 {61756}; // "rune_4"
constexpr game::StrImm rune_sacrifice {61810}; // "rune_sacrifice"
constexpr game::StrImm runecheck {61761}; // "runecheck"
constexpr game::StrImm runes {61752}; // "runes"
constexpr game::StrImm secret1 {55745}; // "secret1"
constexpr game::StrImm secret2 {55746}; // "secret2"
constexpr game::StrImm secret3 {55747}; // "secret3"
constexpr game::StrImm secret4 {55748}; // "secret4"
constexpr game::StrImm secret5 {55749}; // "secret5"
constexpr game::StrImm secret6 {55750}; // "secret6"
constexpr game::StrImm shards_add_5_each_up_to {61728}; // "shards add 5 each, up to 200"
constexpr game::StrImm shells_10_once_filled {61662}; // "shells +10 once, filled"
constexpr game::StrImm shells_g_nails_g_rockets_g {61640}; // " shells %g nails %g rockets %g cells %g"
constexpr game::StrImm skill {51107}; // "skill"
constexpr game::StrImm skill_1_bloody_nightmare_off_skill {61771}; // "skill 1: Bloody Nightmare off, skill 1"
constexpr game::StrImm skill_4_again_on {61772}; // "skill 4 again: on"
constexpr game::StrImm skill_4_bloody_nightmare_on_and {61770}; // "skill 4: Bloody Nightmare on and found, skill 3"
constexpr game::StrImm start {54065}; // "start"
constexpr game::StrImm start_g_g_g_g_g {61634}; // " start %g %g %g %g %g bloody %g\n"
constexpr game::StrImm strip {61780}; // "strip"
constexpr game::StrImm taken_with_a_wait_it_comes {61740}; // "taken; with a wait it comes back"
constexpr game::StrImm the_aggro_group_wakes_together_its {61711}; // "the aggro group wakes together, its key cleared"
constexpr game::StrImm the_exit_opens_with_all_four {61760}; // "the exit opens with all four runes only"
constexpr game::StrImm the_head_turns_bloody_nightmare_on {61743}; // "the head turns Bloody Nightmare on"
constexpr game::StrImm the_health_mask_has_the_map {61659}; // "the health mask has the map's bit"
constexpr game::StrImm the_lava_suit_30_s_without {61739}; // "the lava suit: 30 s without lava or slime damage"
constexpr game::StrImm the_lore_text_is_cleared_after {61713}; // "the lore text is cleared after the dwell"
constexpr game::StrImm the_player_s_max_health_is {61643}; // "the player's max_health is its capacity"
constexpr game::StrImm the_quad_of_trigger_quad_ends {61680}; // "the quad of trigger_quad ends after leaving it"
constexpr game::StrImm there {61806}; // "there"
constexpr game::StrImm to_its_target {61734}; // " (to its target)"
constexpr game::StrImm touching_a_lore_shows_its_text {61724}; // "touching a lore shows its text"
constexpr game::StrImm trigger_always_fired_its_target_once {61671}; // "trigger_always fired its target once after load"
constexpr game::StrImm trigger_changelevel {55380}; // "trigger_changelevel"
constexpr game::StrImm trigger_door_relay {61686}; // "trigger_door_relay"
constexpr game::StrImm trigger_explosion_repeater {61704}; // "trigger_explosion_repeater"
constexpr game::StrImm trigger_heal_heals_dmg_once_per {61692}; // "trigger_heal heals dmg once per wait"
constexpr game::StrImm trigger_health_relay {56907}; // "trigger_health_relay"
constexpr game::StrImm trigger_lore {61722}; // "trigger_lore"
constexpr game::StrImm trigger_multiple {55123}; // "trigger_multiple"
constexpr game::StrImm trigger_music {56905}; // "trigger_music"
constexpr game::StrImm trigger_music_switches_to_its_style {61694}; // "trigger_music switches to its style"
constexpr game::StrImm trigger_once {55124}; // "trigger_once"
constexpr game::StrImm trigger_quad_gives_quad_inside {61695}; // "trigger_quad gives quad inside"
constexpr game::StrImm trigger_relay_killmonster_kills_its {61703}; // "trigger_relay_killmonster kills its target"
constexpr game::StrImm trigger_relay_setskill {61764}; // "trigger_relay_setskill"
constexpr game::StrImm trigger_setskill {61795}; // "trigger_setskill"
constexpr game::StrImm trigger_teleport_silent {61682}; // "trigger_teleport_silent"
constexpr game::StrImm triggers {61681}; // "triggers"
constexpr game::StrImm upgrades {61666}; // "upgrades"
constexpr game::StrImm vr_mg3_bn_discovered {52669}; // "vr_mg3_bn_discovered"
constexpr game::StrImm vr_mg3_test {52677}; // "vr_mg3_test"
constexpr game::StrImm waiting {61809}; // "waiting"
constexpr game::StrImm wrong {61736}; // "WRONG"
} // namespace qstr
using game::Ent;
using game::FnFrame;
using game::SelfScope;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// vr_mg3_test.qc:4
void MG3_T_Report ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_T_Report);
	int p;
	// entity p = VR_Player();
	p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	// dprint(sprintf("mg3test: report map %s worldtype %g skill %g serverflags %g\n", mapname, world.worldtype, skill, serverflags));
	bi::dprint (
	    bi::sprintf (qstr::mg3test_report_map_s_worldtype_g, G->mapname, E (G->world)->worldtype, G->skill, G->serverflags));
	// MG3_upgrade_rockets, MG3_upgrade_cells, MG3_bloody));
	bi::dprint (bi::sprintf (qstr::mg3test_masks_live_g_g_g,
	                         G->MG3_upgrade_health,
	                         G->MG3_upgrade_shells,
	                         G->MG3_upgrade_nails,
	                         G->MG3_upgrade_rockets,
	                         G->MG3_upgrade_cells,
	                         G->MG3_bloody));
	// dprint(sprintf(" start %g %g %g %g %g bloody %g\n", parm51, parm52, parm53, parm54, parm55, parm56));
	bi::dprint (bi::sprintf (qstr::start_g_g_g_g_g, G->parm51, G->parm52, G->parm53, G->parm54, G->parm55, G->parm56));
	// if(!p) return;
	if (!p)
	{
		return;
	}
	// dprint(sprintf("mg3test: player health %g max %g armor %g items %g\n", p.health, p.max_health, p.armorvalue, p.items));
	bi::dprint (
	    bi::sprintf (qstr::mg3test_player_health_g_max_g, E (p)->health, E (p)->max_health, E (p)->armorvalue, E (p)->items));
	// dprint(sprintf("mg3test: ammo shells %g nails %g rockets %g cells %g\n", p.ammo_shells, p.ammo_nails, p.ammo_rockets, p.ammo_cells));
	bi::dprint (bi::sprintf (qstr::mg3test_ammo_shells_g_nails_g,
	                         E (p)->ammo_shells,
	                         E (p)->ammo_nails,
	                         E (p)->ammo_rockets,
	                         E (p)->ammo_cells));
	// dprint(sprintf("mg3test: hands %g/%g holsters %g %g %g", p.weapon, p.weapon2, p.holsterweapon0, p.holsterweapon1, p.holsterweapon2));
	bi::dprint (bi::sprintf (qstr::mg3test_hands_g_g_holsters_g,
	                         E (p)->weapon,
	                         E (p)->weapon2,
	                         E (p)->holsterweapon0,
	                         E (p)->holsterweapon1,
	                         E (p)->holsterweapon2));
	// dprint(sprintf(" %g %g %g\n", p.holsterweapon3, p.holsterweapon4, p.holsterweapon5));
	bi::dprint (bi::sprintf (qstr::g_g_g_nl, E (p)->holsterweapon3, E (p)->holsterweapon4, E (p)->holsterweapon5));
	// };
}

// vr_mg3_test.qc:17
void MG3_T_Caps ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_T_Caps);
	float mh, mega, s, n, r, c, healed, t0, t1;
	int p;
	// entity p = VR_Player(); if(!p) return;
	p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	if (!p)
	{
		return;
	}
	// float mh = VR_MaxHealth(p), mega = VR_MegaHealthCap(p);
	mh = qc::VR_MaxHealth (Ent (p));
	mega = qc::VR_MegaHealthCap (Ent (p));
	// float s = VR_MaxAmmo(p, AID_SHELLS), n = VR_MaxAmmo(p, AID_NAILS), r = VR_MaxAmmo(p, AID_ROCKETS), c = VR_MaxAmmo(p, AID_CELLS);
	s = qc::VR_MaxAmmo (Ent (p), G->TRUE_);
	n = qc::VR_MaxAmmo (Ent (p), G->VR_ATT_DAGGER_);
	r = qc::VR_MaxAmmo (Ent (p), G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	c = qc::VR_MaxAmmo (Ent (p), G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// dprint(sprintf("mg3test: caps campaign %g skill %g dm %g health %g max_health %g mega %g", cvar_hget(cvarh_vr_campaign), skill, deathmatch, mh, p.max_health, me
	bi::dprint (bi::sprintf (qstr::mg3test_caps_campaign_g_skill_g,
	                         qbi::cvar_hget (G->cvarh_vr_campaign),
	                         G->skill,
	                         G->deathmatch,
	                         mh,
	                         E (p)->max_health,
	                         mega));
	// dprint(sprintf(" shells %g nails %g rockets %g cells %g", s, n, r, c));
	bi::dprint (bi::sprintf (qstr::shells_g_nails_g_rockets_g, s, n, r, c));
	// dprint(sprintf(" lava %g multi %g plasma %g\n", VR_MaxAmmo(p, AID_LAVA_NAILS), VR_MaxAmmo(p, AID_MULTI_ROCKETS), VR_MaxAmmo(p, AID_PLASMA)));
	t0 = qc::VR_MaxAmmo (Ent (p), G->AID_LAVA_NAILS_);
	t1 = qc::VR_MaxAmmo (Ent (p), G->QVR_HS_RIGHT_HIP_HOLSTER_);
	bi::dprint (bi::sprintf (qstr::lava_g_multi_g_plasma_g, t0, t1, qc::VR_MaxAmmo (Ent (p), G->AID_PLASMA_)));
	// VR_Test_Begin("mg3test");
	qc::VR_Test_Begin (qstr::mg3test);
	// VR_Test_Check(p.max_health == mh, "the player's max_health is its capacity");
	qc::VR_Test_Check (float (E (p)->max_health == mh), qstr::the_player_s_max_health_is);
	// p.ammo_shells = p.ammo_nails = p.ammo_rockets = p.ammo_cells = 1000;
	Ent (p).set (&qfields::ammo_cells, 1000.0f);
	Ent (p).set (&qfields::ammo_rockets, 1000.0f);
	Ent (p).set (&qfields::ammo_nails, 1000.0f);
	Ent (p).set (&qfields::ammo_shells, 1000.0f);
	// p.ammo_lava_nails = p.ammo_multi_rockets = p.ammo_plasma = 1000;
	Ent (p).set (&qfields::ammo_plasma, 1000.0f);
	Ent (p).set (&qfields::ammo_multi_rockets, 1000.0f);
	Ent (p).set (&qfields::ammo_lava_nails, 1000.0f);
	// other = p; bound_other_ammo();
	G->other = Ent (p);
	qc::bound_other_ammo ();
	// dprint(sprintf("mg3test: bounded shells %g nails %g rockets %g cells %g", p.ammo_shells, p.ammo_nails, p.ammo_rockets, p.ammo_cells));
	bi::dprint (bi::sprintf (qstr::mg3test_bounded_shells_g_nails_g,
	                         E (p)->ammo_shells,
	                         E (p)->ammo_nails,
	                         E (p)->ammo_rockets,
	                         E (p)->ammo_cells));
	// dprint(sprintf(" lava %g multi %g plasma %g\n", p.ammo_lava_nails, p.ammo_multi_rockets, p.ammo_plasma));
	bi::dprint (
	    bi::sprintf (qstr::lava_g_multi_g_plasma_g, E (p)->ammo_lava_nails, E (p)->ammo_multi_rockets, E (p)->ammo_plasma));
	// VR_Test_Check(p.ammo_shells == s && p.ammo_nails == n && p.ammo_rockets == r && p.ammo_cells == c, "bound_other_ammo caps at the capacities");
	t0 = E (p)->ammo_shells == s;
	if (QI (t0))
	{
		t1 = E (p)->ammo_nails == n;
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		t1 = E (p)->ammo_rockets == r;
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		t1 = E (p)->ammo_cells == c;
	}
	qc::VR_Test_Check (float (t0 && t1), qstr::bound_other_ammo_caps_at_the);
	// p.health = 1; other = p; T_Heal(p, 1000, FALSE);
	Ent (p).set (&qfields::health, 1.0f);
	G->other = Ent (p);
	qc::T_Heal (Ent (p), 1000.0f, G->cVR_OffHand);
	// float healed = p.health;
	healed = E (p)->health;
	// T_Heal(p, 1000, TRUE);
	qc::T_Heal (Ent (p), 1000.0f, G->TRUE_);
	// dprint(sprintf("mg3test: healed %g mega %g\n", healed, p.health));
	bi::dprint (bi::sprintf (qstr::mg3test_healed_g_mega_g_nl, healed, E (p)->health));
	// VR_Test_Check(healed == mh, "ordinary healing stops at the capacity");
	qc::VR_Test_Check (float (healed == mh), qstr::ordinary_healing_stops_at_the_capacity);
	// VR_Test_Check(p.health == mega, "megahealth stops at the mega cap");
	qc::VR_Test_Check (float (E (p)->health == mega), qstr::megahealth_stops_at_the_mega_cap);
	// VR_Test_VerdictPart("caps");
	qc::VR_Test_VerdictPart (qstr::caps);
	// };
}

// vr_mg3_test.qc:40
float MG3_T_IsUpgrade (Str c)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_T_IsUpgrade);
	float t0;
	// return c == "item_upgrade_health" || c == "item_upgrade_shells" || c == "item_upgrade_nails" || c == "item_upgrade_rockets"
	t0 = QCPP_SEQ (c, qstr::item_upgrade_health) || QCPP_SEQ (c, qstr::item_upgrade_shells);
	t0 = t0 || QCPP_SEQ (c, qstr::item_upgrade_nails);
	t0 = t0 || QCPP_SEQ (c, qstr::item_upgrade_rockets);
	// || c == "item_upgrade_cells";
	return t0 || QCPP_SEQ (c, qstr::item_upgrade_cells);
}

// vr_mg3_test.qc:46
void MG3_T_Collect ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_T_Collect);
	float flag, h0, s0, n0, r0, c0, hadH, hadS, hadN, hadR, hadC, found, taken, faded, kinds, bit, k, ternary,
	    ternary_77521, ternary_77522, ternary_77523, ternary_77524, ternary_77525, ternary_77526, ternary_77527,
	    ternary_77528, t1, t2;
	int p, e, nx, ternary_77520, t0;
	// entity p = VR_Player(); if(!p) return;
	p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	if (!p)
	{
		return;
	}
	// float flag = MG3_UpgradeFlag();
	flag = qc::MG3_UpgradeFlag ();
	// float h0 = VR_MaxHealth(p), s0 = VR_MaxAmmo(p, AID_SHELLS), n0 = VR_MaxAmmo(p, AID_NAILS), r0 = VR_MaxAmmo(p, AID_ROCKETS), c0 = VR_MaxAmmo(p, AID_CELLS);
	h0 = qc::VR_MaxHealth (Ent (p));
	s0 = qc::VR_MaxAmmo (Ent (p), G->TRUE_);
	n0 = qc::VR_MaxAmmo (Ent (p), G->VR_ATT_DAGGER_);
	r0 = qc::VR_MaxAmmo (Ent (p), G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	c0 = qc::VR_MaxAmmo (Ent (p), G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// float hadH = MG3_upgrade_health & flag, hadS = MG3_upgrade_shells & flag, hadN = MG3_upgrade_nails & flag;
	hadH = (float)((int)G->MG3_upgrade_health & (int)flag);
	hadS = (float)((int)G->MG3_upgrade_shells & (int)flag);
	hadN = (float)((int)G->MG3_upgrade_nails & (int)flag);
	// float hadR = MG3_upgrade_rockets & flag, hadC = MG3_upgrade_cells & flag;
	hadR = (float)((int)G->MG3_upgrade_rockets & (int)flag);
	hadC = (float)((int)G->MG3_upgrade_cells & (int)flag);
	// float found = 0, taken = 0, faded = 0, kinds = 0;
	found = 0.0f;
	taken = 0.0f;
	faded = 0.0f;
	kinds = 0.0f;
	// p.health = 1; p.ammo_shells = p.ammo_nails = p.ammo_rockets = p.ammo_cells = 0;
	Ent (p).set (&qfields::health, 1.0f);
	Ent (p).set (&qfields::ammo_cells, 0.0f);
	Ent (p).set (&qfields::ammo_rockets, 0.0f);
	Ent (p).set (&qfields::ammo_nails, 0.0f);
	Ent (p).set (&qfields::ammo_shells, 0.0f);
	// entity e = nextent(world);
	e = bi::nextent (G->world).ofs ();
	// while(e) {
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		// entity nx = nextent(e);
		nx = bi::nextent (Ent (e)).ofs ();
		// if(MG3_T_IsUpgrade(e.classname) && e.model != string_null) {
		t0 = QI (qc::MG3_T_IsUpgrade (E (e)->classname));
		t1 = QF (t0) != 0.0f;
		if (QI (t1))
		{
			t1 = QCPP_SNE (E (e)->model, G->string_null);
		}
		if (QF (t0) && t1)
		{
			// found++;
			found = found + 1.0f;
			// if(e.alpha == 0.6) faded++;
			if (E (e)->alpha == 0.600000024f)
			{
				faded = faded + 1.0f;
			}
			// float bit = 1, k = e.MG3_upgrade_kind; // (1 health, 2 shells ... 16 cells)
			bit = 1.0f;
			k = E (e)->MG3_upgrade_kind;
			// while(k > 0) { bit *= 2; k--; }
			for (;;)
			{
				frame.loop ();
				if (!(k > 0.0f))
					break;
				bit = bit * 2.0f;
				k = k + -1.0f;
			}
			// kinds = kinds | bit;
			kinds = (float)((int)kinds | (int)bit);
			// self = e; other = p;
			G->self = Ent (e);
			G->other = Ent (p);
			// if(self.carry_use) self.carry_use(); else self.handtouch();
			if (E (G->self)->carry_use)
			{
				QCALLD (E (G->self)->carry_use);
			}
			else
			{
				QCALLD (E (G->self)->handtouch);
				// if(e.model == string_null) taken++;
			}
			if (QCPP_SEQ (E (e)->model, G->string_null))
			{
				taken = taken + 1.0f;
			}
			// e = nx;
		}
		e = nx;
	}
	// }
	// dprint(sprintf("mg3test: upgrades on %s flag %g: %g found, %g taken, %g faded (kinds %g)\n", mapname, flag, found, taken, faded, kinds));
	bi::dprint (bi::sprintf (qstr::mg3test_upgrades_on_s_flag_g, G->mapname, flag, found, taken, faded, kinds));
	// MG3_T_Report();
	qc::MG3_T_Report ();
	// dprint(sprintf("mg3test: caps health %g shells %g nails %g rockets %g", VR_MaxHealth(p), VR_MaxAmmo(p, AID_SHELLS), VR_MaxAmmo(p, AID_NAILS), VR_MaxAmmo(p, AID_
	t0 = QI (qc::VR_MaxHealth (Ent (p)));
	t1 = qc::VR_MaxAmmo (Ent (p), G->TRUE_);
	t2 = qc::VR_MaxAmmo (Ent (p), G->VR_ATT_DAGGER_);
	bi::dprint (
	    bi::sprintf (qstr::mg3test_caps_health_g_shells_g, t0, t1, t2, qc::VR_MaxAmmo (Ent (p), G->QVR_HS_LEFT_SHOULDER_HOLSTER_)));
	// dprint(sprintf(" cells %g (before %g %g %g %g %g)\n", VR_MaxAmmo(p, AID_CELLS), h0, s0, n0, r0, c0));
	F (OFS_RETURN) = qc::VR_MaxAmmo (Ent (p), G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	bi::dprint (bi::sprintf (qstr::cells_g_before_g_g_g, F (OFS_RETURN), h0, s0, n0, r0, c0));
	// VR_Test_Begin("mg3test");
	qc::VR_Test_Begin (qstr::mg3test);
	// VR_Test_Check(found > 0 && taken == found, "every upgrade is taken by its pickup");
	qc::VR_Test_Check (float (float (found > 0.0f) && float (taken == found)), qstr::every_upgrade_is_taken_by_its);
	// if(kinds & 1) {
	if ((float)((int)kinds & (int)1.0f) != 0.0f)
	{
		// VR_Test_Check(MG3_upgrade_health & flag, "the health mask has the map's bit");
		qc::VR_Test_Check ((float)((int)G->MG3_upgrade_health & (int)flag), qstr::the_health_mask_has_the_map);
		// VR_Test_Check(VR_MaxHealth(p) == h0 + (hadH ? 0 : 10) && p.max_health == VR_MaxHealth(p), "health capacity +10 once");
		t1 = qc::VR_MaxHealth (Ent (p));
		if (hadH != 0.0f)
		{
			ternary = 0.0f;
		}
		else
		{
			ternary = 10.0f;
		}
		t0 = QI (t1 == (h0 + ternary));
		if (t0)
		{
			t1 = E (p)->max_health;
			t1 = t1 == qc::VR_MaxHealth (Ent (p));
		}
		qc::VR_Test_Check (float (QF (t0) && t1), qstr::health_capacity_10_once);
		// VR_Test_Check(hadH ? p.health == 1 : p.health == p.max_health, "health filled to the new capacity (a known upgrade: none)");
		if (hadH != 0.0f)
		{
			ternary_77520 = QI (E (p)->health == 1.0f);
		}
		else
		{
			ternary_77520 = QI (E (p)->health == E (p)->max_health);
		}
		qc::VR_Test_Check (QF (ternary_77520), qstr::health_filled_to_the_new_capacity);
	}
	// if(kinds & 2) VR_Test_Check(VR_MaxAmmo(p, AID_SHELLS) == s0 + (hadS ? 0 : 10) && p.ammo_shells == (hadS ? 0 : VR_MaxAmmo(p, AID_SHELLS)), "shells +10 once, fill
	if ((float)((int)kinds & (int)2.0f) != 0.0f)
	{
		t1 = qc::VR_MaxAmmo (Ent (p), G->TRUE_);
		if (hadS != 0.0f)
		{
			ternary_77521 = 0.0f;
		}
		else
		{
			ternary_77521 = 10.0f;
		}
		t0 = QI (t1 == (s0 + ternary_77521));
		if (t0)
		{
			t1 = E (p)->ammo_shells;
			if (hadS != 0.0f)
			{
				ternary_77522 = 0.0f;
			}
			else
			{
				ternary_77522 = qc::VR_MaxAmmo (Ent (p), G->TRUE_);
			}
			t1 = t1 == ternary_77522;
		}
		qc::VR_Test_Check (float (QF (t0) && t1), qstr::shells_10_once_filled);
	}
	// if(kinds & 4) VR_Test_Check(VR_MaxAmmo(p, AID_NAILS) == n0 + (hadN ? 0 : 10) && p.ammo_nails == (hadN ? 0 : VR_MaxAmmo(p, AID_NAILS)), "nails +10 once, filled")
	if ((float)((int)kinds & (int)4.0f) != 0.0f)
	{
		t1 = qc::VR_MaxAmmo (Ent (p), G->VR_ATT_DAGGER_);
		if (hadN != 0.0f)
		{
			ternary_77523 = 0.0f;
		}
		else
		{
			ternary_77523 = 10.0f;
		}
		t0 = QI (t1 == (n0 + ternary_77523));
		if (t0)
		{
			t1 = E (p)->ammo_nails;
			if (hadN != 0.0f)
			{
				ternary_77524 = 0.0f;
			}
			else
			{
				ternary_77524 = qc::VR_MaxAmmo (Ent (p), G->VR_ATT_DAGGER_);
			}
			t1 = t1 == ternary_77524;
		}
		qc::VR_Test_Check (float (QF (t0) && t1), qstr::nails_10_once_filled);
	}
	// if(kinds & 8) VR_Test_Check(VR_MaxAmmo(p, AID_ROCKETS) == r0 + (hadR ? 0 : 10) && p.ammo_rockets == (hadR ? 0 : VR_MaxAmmo(p, AID_ROCKETS)), "rockets +10 once,
	if ((float)((int)kinds & (int)8.0f) != 0.0f)
	{
		t1 = qc::VR_MaxAmmo (Ent (p), G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		if (hadR != 0.0f)
		{
			ternary_77525 = 0.0f;
		}
		else
		{
			ternary_77525 = 10.0f;
		}
		t0 = QI (t1 == (r0 + ternary_77525));
		if (t0)
		{
			t1 = E (p)->ammo_rockets;
			if (hadR != 0.0f)
			{
				ternary_77526 = 0.0f;
			}
			else
			{
				ternary_77526 = qc::VR_MaxAmmo (Ent (p), G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
			}
			t1 = t1 == ternary_77526;
		}
		qc::VR_Test_Check (float (QF (t0) && t1), qstr::rockets_10_once_filled);
	}
	// if(kinds & 16) VR_Test_Check(VR_MaxAmmo(p, AID_CELLS) == c0 + (hadC ? 0 : 10) && p.ammo_cells == (hadC ? 0 : VR_MaxAmmo(p, AID_CELLS)), "cells +10 once, filled"
	if ((float)((int)kinds & (int)16.0f) != 0.0f)
	{
		t1 = qc::VR_MaxAmmo (Ent (p), G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		if (hadC != 0.0f)
		{
			ternary_77527 = 0.0f;
		}
		else
		{
			ternary_77527 = 10.0f;
		}
		t0 = QI (t1 == (c0 + ternary_77527));
		if (t0)
		{
			t1 = E (p)->ammo_cells;
			if (hadC != 0.0f)
			{
				ternary_77528 = 0.0f;
			}
			else
			{
				ternary_77528 = qc::VR_MaxAmmo (Ent (p), G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
			}
			t1 = t1 == ternary_77528;
		}
		qc::VR_Test_Check (float (QF (t0) && t1), qstr::cells_10_once_filled);
	}
	// VR_Test_VerdictPart("upgrades");
	qc::VR_Test_VerdictPart (qstr::upgrades);
	// };
}

// vr_mg3_test.qc:96
Ent MG3_T_Sink (Str tname)
{
	const FnFrame frame (fnum::MG3_T_Sink);
	// entity(string tname) MG3_T_Sink = { return MG_T_NewSink(tname); };
	return qc::MG_T_NewSink (tname);
}

// vr_mg3_test.qc:97
float MG3_T_SinkCount (Str tname)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_T_SinkCount);
	float ternary;
	int e;
	// float(string tname) MG3_T_SinkCount = { entity e = find(world, targetname, tname); return e ? e.cnt : -1; };
	e = bi::find (G->world, fld::targetname, tname).ofs ();
	if (e)
	{
		ternary = E (e)->cnt;
		return ternary;
	}
	ternary = -1.0f;
	return ternary;
}

// vr_mg3_test.qc:98
Ent MG3_T_Spawn (Str cls_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_T_Spawn);
	int e;
	// entity e = spawn(); e.classname = cls;
	e = bi::spawn ().ofs ();
	Ent (e).set (&qfields::classname, cls_);
	// setorigin(e, MG3_T_player.origin + '0 0 -4096'); // far below the map: nothing touches it by itself
	bi::setorigin (Ent (e), E (G->MG3_T_player)->origin + glm::vec3 (0.0f, 0.0f, -4096.0f));
	// return e;
	return Ent (e);
}

// vr_mg3_test.qc:103
void MG3_T_Touch (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_T_Touch);
	int os, oo;
	// void(entity e) MG3_T_Touch = { entity os = self, oo = other; self = e; other = MG3_T_player; activator = MG3_T_player; e.touch(); self = os; other = oo; };
	os = G->self.ofs ();
	oo = G->other.ofs ();
	G->self = e;
	G->other = G->MG3_T_player;
	G->activator = G->MG3_T_player;
	QCALLD (E (e)->touch);
	G->self = Ent (os);
	G->other = Ent (oo);
}

// vr_mg3_test.qc:104
void MG3_T_Use (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_T_Use);
	// void(entity e) MG3_T_Use = { entity os = self; self = e; activator = MG3_T_player; e.use(); self = os; };
	const SelfScope selfScope (e);
	G->activator = G->MG3_T_player;
	QCALLD (E (e)->use);
}

// vr_mg3_test.qc:105
void MG3_T_TriggersLate (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_T_TriggersLate);
	float t1 = F (86274); // (read before written on a path: the VM's slot)
	float t0;
	int p;
	// entity p = MG3_T_player;
	p = G->MG3_T_player.ofs ();
	// VR_Test_Check(MG3_T_SinkCount("mg3tt_always") == 1, "trigger_always fired its target once after load");
	qc::VR_Test_Check (float (qc::MG3_T_SinkCount (qstr::mg3tt_always) == 1.0f), qstr::trigger_always_fired_its_target_once);
	// VR_Test_Check(MG3_T_SinkCount("mg3tt_multi") == 2, "multitouch: first touch, then emptied");
	qc::VR_Test_Check (float (qc::MG3_T_SinkCount (qstr::mg3tt_multi) == 2.0f), qstr::multitouch_first_touch_then_emptied);
	// VR_Test_Check(MG3_T_SinkCount("mg3tt_multi16") == 1, "multitouch IGNORE_FIRST_TOUCH: emptied only");
	qc::VR_Test_Check (float (qc::MG3_T_SinkCount (qstr::mg3tt_multi16) == 1.0f),
	                   qstr::multitouch_ignore_first_touch_emptied);
	// VR_Test_Check(MG3_T_SinkCount("mg3tt_multi64") == 0, "multitouch REQUIRE_ONGROUND: an airborne player does nothing");
	qc::VR_Test_Check (float (qc::MG3_T_SinkCount (qstr::mg3tt_multi64) == 0.0f),
	                   qstr::multitouch_require_onground_an_airborne);
	// VR_Test_Check(!find(world, classname, "mg3tt_repeater") && MG3_explosion_blasts - MG3_T_blasts0 == 3, "explosion repeater: count 3 blasts, then gone");
	t0 = QCPP_ENOT (bi::find (G->world, fld::classname, qstr::mg3tt_repeater).ofs ());
	if (QI (t0))
	{
		t1 = (G->MG3_explosion_blasts - G->MG3_T_blasts0) == 3.0f;
	}
	qc::VR_Test_Check (float (t0 && t1), qstr::explosion_repeater_count_3_blasts_then);
	// VR_Test_Check(p.super_damage_finished <= time, "the quad of trigger_quad ends after leaving it");
	qc::VR_Test_Check (float (E (p)->super_damage_finished <= G->time), qstr::the_quad_of_trigger_quad_ends);
	// p.flags = p.flags - (p.flags & FL_GODMODE); p.health = MG3_T_health0;
	t0 = E (p)->flags - (float)((int)E (p)->flags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_);
	Ent (p).set (&qfields::flags, t0);
	Ent (p).set (&qfields::health, G->MG3_T_health0);
	// VR_Test_VerdictPart("triggers");
	qc::VR_Test_VerdictPart (qstr::triggers);
	// remove(self);
	bi::remove (self);
	// };
}

// vr_mg3_test.qc:117
void MG3_T_Triggers ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_T_Triggers);
	float n, moved, open, want, rn, rok, toggles, good, pf, h1, ternary, g1, t0;
	int p, e, t, os, d1, d2, m, mt, t4;
	glm::vec3 keep, c;
	// entity p = VR_Player(); if(!p) return;
	p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	if (!p)
	{
		return;
	}
	// MG3_T_player = p; VR_Test_Begin("mg3test");
	G->MG3_T_player = Ent (p);
	qc::VR_Test_Begin (qstr::mg3test);
	// p.flags = p.flags | FL_GODMODE; MG3_T_health0 = p.health;
	t4 = QCPP_ADDRESS (p, fld::flags, 348545);
	QCPP_STOREP (t4, QI ((float)((int)E (p)->flags | (int)G->QVR_VRBITS0_OFFHAND_RELOADING_)));
	G->MG3_T_health0 = E (p)->health;
	// vector keep = p.origin;
	keep = E (p)->origin;
	// float n = 0, moved = 0, open = 0;
	n = 0.0f;
	moved = 0.0f;
	open = 0.0f;
	// entity e = find(world, classname, "trigger_teleport_silent");
	e = bi::find (G->world, fld::classname, qstr::trigger_teleport_silent).ofs ();
	// while(e) {
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		// vector c = (e.absmin + e.absmax) * 0.5;
		c = (E (e)->absmin + E (e)->absmax) * 0.5f;
		// setorigin(p, c);
		bi::setorigin (Ent (p), c);
		// MG3_T_Touch(e);
		qc::MG3_T_Touch (Ent (e));
		// float want = c_z + e.height; if(e.height < 0) want = want + 1;
		want = c.z + E (e)->height;
		if (E (e)->height < 0.0f)
		{
			want = want + 1.0f;
		}
		// n++;
		n = n + 1.0f;
		// if(p.origin_z == want && p.origin_x == c_x && p.origin_y == c_y) moved++;
		t0 = E (p)->origin.z == want;
		if (QI (t0))
		{
			t4 = QI (E (p)->origin.x == c.x);
		}
		t0 = t0 && QF (t4);
		if (QI (t0))
		{
			t4 = QI (E (p)->origin.y == c.y);
		}
		if (t0 && QF (t4))
		{
			moved = moved + 1.0f;
		}
		// if(pointcontents(p.origin) != CONTENT_SOLID) open++;
		if (bi::pointcontents (E (p)->origin) != G->CONTENT_SOLID_)
		{
			open = open + 1.0f;
			// else dprint(sprintf("mg3test: silent teleport at %v lands in solid at %v\n", c, p.origin));
		}
		else
		{
			bi::dprint (bi::sprintf (qstr::mg3test_silent_teleport_at_v_lands, c, E (p)->origin));
			// e = find(e, classname, "trigger_teleport_silent");
		}
		e = bi::find (Ent (e), fld::classname, qstr::trigger_teleport_silent).ofs ();
	}
	// }
	// setorigin(p, keep);
	bi::setorigin (Ent (p), keep);
	// dprint(sprintf("mg3test: %g silent teleports, %g moved by their height, %g land in the open\n", n, moved, open));
	bi::dprint (bi::sprintf (qstr::mg3test_g_silent_teleports_g_moved, n, moved, open));
	// if(n) VR_Test_Check(moved == n && open == n, "every silent teleport moves the player by its height into the open");
	if (n != 0.0f)
	{
		t4 = QI (open == n);
		qc::VR_Test_Check (float (float (moved == n) && QF (t4)), qstr::every_silent_teleport_moves_the_player);
	}
	// float rn = 0, rok = 0, toggles = 0;
	rn = 0.0f;
	rok = 0.0f;
	toggles = 0.0f;
	// e = find(world, classname, "trigger_door_relay");
	e = bi::find (G->world, fld::classname, qstr::trigger_door_relay).ofs ();
	// while(e) {
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		// entity t = find(world, targetname, e.target);
		t = bi::find (G->world, fld::targetname, E (e)->target).ofs ();
		// while(t) {
		for (;;)
		{
			frame.loop ();
			if (!t)
				break;
			// t.MG3_T_want = 10 + t.state; // unchanged
			t4 = QCPP_ADDRESS (t, fld::MG3_T_want, 348638);
			QCPP_STOREP (t4, QI (10.0f + E (t)->state));
			// if(t.classname == "door" || t.classname == "func_door" || t.classname == "func_button") {
			t0 = QCPP_SEQ (E (t)->classname, qstr::door);
			if (!QI (t0))
			{
				t4 = QI (QCPP_SEQ (E (t)->classname, qstr::func_door));
			}
			t0 = t0 || QF (t4);
			if (!QI (t0))
			{
				t4 = QI (QCPP_SEQ (E (t)->classname, qstr::func_button));
			}
			if (t0 || QF (t4))
			{
				// if((t.state == STATE_TOP || t.state == STATE_UP) && !(e.spawnflags & 1)) t.MG3_T_want = 1;
				t0 = E (t)->state == G->cVR_OffHand;
				if (!QI (t0))
				{
					t4 = QI (E (t)->state == G->VR_ATT_DAGGER_);
				}
				t0 = t0 || QF (t4);
				if (QI (t0))
				{
					t4 = QI (!(float)((int)E (e)->spawnflags & (int)1.0f));
				}
				if (t0 && QF (t4))
				{
					Ent (t).set (&qfields::MG3_T_want, 1.0f);
				}
				// if((t.state == STATE_BOTTOM || t.state == STATE_DOWN) && !(e.spawnflags & 2)) t.MG3_T_want = 2;
				t0 = E (t)->state == G->TRUE_;
				if (!QI (t0))
				{
					t4 = QI (E (t)->state == G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
				}
				t0 = t0 || QF (t4);
				if (QI (t0))
				{
					t4 = QI (!(float)((int)E (e)->spawnflags & (int)2.0f));
				}
				if (t0 && QF (t4))
				{
					Ent (t).set (&qfields::MG3_T_want, 2.0f);
				}
				// t = find(t, targetname, e.target);
			}
			t = bi::find (Ent (t), fld::targetname, E (e)->target).ofs ();
		}
		// }
		// MG3_T_Use(e);
		qc::MG3_T_Use (Ent (e));
		// float good = TRUE;
		good = G->TRUE_;
		// t = find(world, targetname, e.target);
		t = bi::find (G->world, fld::targetname, E (e)->target).ofs ();
		// while(t) {
		for (;;)
		{
			frame.loop ();
			if (!t)
				break;
			// if(t.MG3_T_want == 1 && t.state != STATE_DOWN && t.state != STATE_BOTTOM) good = FALSE;
			t0 = E (t)->MG3_T_want == 1.0f;
			if (QI (t0))
			{
				t4 = QI (E (t)->state != G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
			}
			t0 = t0 && QF (t4);
			if (QI (t0))
			{
				t4 = QI (E (t)->state != G->TRUE_);
			}
			if (t0 && QF (t4))
			{
				good = G->cVR_OffHand;
			}
			// if(t.MG3_T_want == 2 && t.state != STATE_UP && t.state != STATE_TOP) good = FALSE;
			t0 = E (t)->MG3_T_want == 2.0f;
			if (QI (t0))
			{
				t4 = QI (E (t)->state != G->VR_ATT_DAGGER_);
			}
			t0 = t0 && QF (t4);
			if (QI (t0))
			{
				t4 = QI (E (t)->state != G->cVR_OffHand);
			}
			if (t0 && QF (t4))
			{
				good = G->cVR_OffHand;
			}
			// if(t.MG3_T_want >= 10 && t.state != t.MG3_T_want - 10) good = FALSE;
			t0 = E (t)->MG3_T_want >= 10.0f;
			if (QI (t0))
			{
				t4 = QI (E (t)->state != (E (t)->MG3_T_want - 10.0f));
			}
			if (t0 && QF (t4))
			{
				good = G->cVR_OffHand;
			}
			// if(t.MG3_T_want == 1 || t.MG3_T_want == 2) toggles++;
			t0 = E (t)->MG3_T_want == 1.0f;
			if (!QI (t0))
			{
				t4 = QI (E (t)->MG3_T_want == 2.0f);
			}
			if (t0 || QF (t4))
			{
				toggles = toggles + 1.0f;
			}
			// if(!good) dprint(sprintf("mg3test: door relay %s: %s state %g (want %g)\n", e.target, t.classname, t.state, t.MG3_T_want));
			if (!QI (good))
			{
				bi::dprint (bi::sprintf (qstr::mg3test_door_relay_s_s_state,
				                         E (e)->target.bits (),
				                         E (t)->classname.bits (),
				                         E (t)->state,
				                         E (t)->MG3_T_want));
			}
			// t = find(t, targetname, e.target);
			t = bi::find (Ent (t), fld::targetname, E (e)->target).ofs ();
		}
		// }
		// rn++; if(good) rok++;
		rn = rn + 1.0f;
		if (good != 0.0f)
		{
			rok = rok + 1.0f;
		}
		// e = find(e, classname, "trigger_door_relay");
		e = bi::find (Ent (e), fld::classname, qstr::trigger_door_relay).ofs ();
	}
	// }
	// dprint(sprintf("mg3test: %g door relays, %g toggled their targets (%g doors and buttons moved)\n", rn, rok, toggles));
	bi::dprint (bi::sprintf (qstr::mg3test_g_door_relays_g_toggled, rn, rok, toggles));
	// if(rn) VR_Test_Check(rok == rn, "every door relay toggles its doors and buttons by state");
	if (rn != 0.0f)
	{
		qc::VR_Test_Check (float (rok == rn), qstr::every_door_relay_toggles_its_doors);
	}
	// entity os = self;
	os = G->self.ofs ();
	// MG3_T_Sink("mg3tt_always");
	qc::MG3_T_Sink (qstr::mg3tt_always);
	// e = MG3_T_Spawn("mg3tt"); e.target = "mg3tt_always"; self = e; trigger_always(); self = os;
	e = qc::MG3_T_Spawn (qstr::mg3tt).ofs ();
	Ent (e).set (&qfields::target, qstr::mg3tt_always);
	G->self = Ent (e);
	qc::trigger_always (game::self ());
	G->self = Ent (os);
	// MG3_T_Sink("mg3tt_multi"); MG3_T_Sink("mg3tt_multi16"); MG3_T_Sink("mg3tt_multi64");
	qc::MG3_T_Sink (qstr::mg3tt_multi);
	qc::MG3_T_Sink (qstr::mg3tt_multi16);
	qc::MG3_T_Sink (qstr::mg3tt_multi64);
	// e = MG3_T_Spawn("mg3tt"); e.target = "mg3tt_multi"; self = e; trigger_multitouch(); self = os;
	e = qc::MG3_T_Spawn (qstr::mg3tt).ofs ();
	Ent (e).set (&qfields::target, qstr::mg3tt_multi);
	G->self = Ent (e);
	qc::trigger_multitouch (game::self ());
	G->self = Ent (os);
	// MG3_T_Touch(e); MG3_T_Touch(e);
	qc::MG3_T_Touch (Ent (e));
	qc::MG3_T_Touch (Ent (e));
	// VR_Test_Check(MG3_T_SinkCount("mg3tt_multi") == 1, "multitouch fires once on the first touch");
	qc::VR_Test_Check (float (qc::MG3_T_SinkCount (qstr::mg3tt_multi) == 1.0f), qstr::multitouch_fires_once_on_the_first);
	// e = MG3_T_Spawn("mg3tt"); e.target = "mg3tt_multi16"; e.spawnflags = 16; self = e; trigger_multitouch(); self = os;
	e = qc::MG3_T_Spawn (qstr::mg3tt).ofs ();
	Ent (e).set (&qfields::target, qstr::mg3tt_multi16);
	Ent (e).set (&qfields::spawnflags, 16.0f);
	G->self = Ent (e);
	qc::trigger_multitouch (game::self ());
	G->self = Ent (os);
	// MG3_T_Touch(e);
	qc::MG3_T_Touch (Ent (e));
	// float pf = p.flags; p.flags = p.flags - (p.flags & FL_ONGROUND);
	pf = E (p)->flags;
	t0 = E (p)->flags - (float)((int)E (p)->flags & (int)G->FL_ONGROUND_);
	t4 = QCPP_ADDRESS (p, fld::flags, 348824);
	QCPP_STOREP (t4, QI (t0));
	// e = MG3_T_Spawn("mg3tt"); e.target = "mg3tt_multi64"; e.spawnflags = 64 | 16; self = e; trigger_multitouch(); self = os;
	e = qc::MG3_T_Spawn (qstr::mg3tt).ofs ();
	Ent (e).set (&qfields::target, qstr::mg3tt_multi64);
	Ent (e).set (&qfields::spawnflags, 80.0f);
	G->self = Ent (e);
	qc::trigger_multitouch (game::self ());
	G->self = Ent (os);
	// MG3_T_Touch(e); p.flags = pf;
	qc::MG3_T_Touch (Ent (e));
	Ent (p).set (&qfields::flags, pf);
	// e = MG3_T_Spawn("mg3tt"); e.dmg = 5; self = e; trigger_heal(); self = os;
	e = qc::MG3_T_Spawn (qstr::mg3tt).ofs ();
	Ent (e).set (&qfields::dmg, 5.0f);
	G->self = Ent (e);
	qc::trigger_heal (game::self ());
	G->self = Ent (os);
	// p.health = 10; MG3_T_Touch(e); float h1 = p.health; MG3_T_Touch(e);
	Ent (p).set (&qfields::health, 10.0f);
	qc::MG3_T_Touch (Ent (e));
	h1 = E (p)->health;
	qc::MG3_T_Touch (Ent (e));
	// VR_Test_Check(h1 == 15 && p.health == 15, "trigger_heal heals dmg once per wait");
	t0 = h1 == 15.0f;
	if (QI (t0))
	{
		t4 = QI (E (p)->health == 15.0f);
	}
	qc::VR_Test_Check (float (t0 && QF (t4)), qstr::trigger_heal_heals_dmg_once_per);
	// e = MG3_T_Spawn("trigger_music"); e.targetname = "mg3tt_music"; e.style = (world.sounds == 7) ? 8 : 7; self = e; trigger_music(); self = os;
	e = qc::MG3_T_Spawn (qstr::trigger_music).ofs ();
	Ent (e).set (&qfields::targetname, qstr::mg3tt_music);
	if (E (G->world)->sounds == 7.0f)
	{
		ternary = 8.0f;
	}
	else
	{
		ternary = 7.0f;
	}
	Ent (e).set (&qfields::style, ternary);
	G->self = Ent (e);
	qc::trigger_music (game::self ());
	G->self = Ent (os);
	// MG3_T_Use(e);
	qc::MG3_T_Use (Ent (e));
	// VR_Test_Check(e.sounds == e.style && e.style != world.sounds, "trigger_music switches to its style");
	t4 = QI (E (e)->style);
	t0 = E (e)->sounds == QF (t4);
	if (QI (t0))
	{
		t4 = QI (E (e)->style != E (G->world)->sounds);
	}
	qc::VR_Test_Check (float (t0 && QF (t4)), qstr::trigger_music_switches_to_its_style);
	// e = MG3_T_Spawn("mg3tt"); self = e; trigger_quad(); self = os;
	e = qc::MG3_T_Spawn (qstr::mg3tt).ofs ();
	G->self = Ent (e);
	qc::trigger_quad (game::self ());
	G->self = Ent (os);
	// MG3_T_Touch(e);
	qc::MG3_T_Touch (Ent (e));
	// VR_Test_Check(VR_ItemUtil_EntHasItem(p, IID_QUAD) && p.super_damage_finished > time, "trigger_quad gives quad inside");
	t0 = qc::VR_ItemUtil_EntHasItem (Ent (p), G->MOVETYPE_BOUNCE_);
	t4 = QI (t0 != 0.0f);
	if (t4)
	{
		t4 = QI (E (p)->super_damage_finished > G->time);
	}
	qc::VR_Test_Check (float (t0 && QF (t4)), qstr::trigger_quad_gives_quad_inside);
	// MG3_T_Sink("mg3tt_group");
	qc::MG3_T_Sink (qstr::mg3tt_group);
	// entity d1 = MG3_T_Spawn("mg3tt_door"), d2 = MG3_T_Spawn("mg3tt_door");
	d1 = qc::MG3_T_Spawn (qstr::mg3tt_door).ofs ();
	d2 = qc::MG3_T_Spawn (qstr::mg3tt_door).ofs ();
	// d1.category = d2.category = "mg3tt_cat"; d1.state = STATE_TOP; d2.state = STATE_BOTTOM;
	Ent (d2).set (&qfields::category, qstr::mg3tt_cat);
	Ent (d1).set (&qfields::category, qstr::mg3tt_cat);
	Ent (d1).set (&qfields::state, 0.0f);
	Ent (d2).set (&qfields::state, G->TRUE_);
	// d1.goal_state = STATE_TOP; d2.goal_state = STATE_TOP;
	Ent (d1).set (&qfields::goal_state, 0.0f);
	Ent (d2).set (&qfields::goal_state, 0.0f);
	// e = MG3_T_Spawn("mg3tt"); e.category = "mg3tt_cat"; e.target = "mg3tt_group"; self = e; trigger_doorgroup_relay(); self = os;
	e = qc::MG3_T_Spawn (qstr::mg3tt).ofs ();
	Ent (e).set (&qfields::category, qstr::mg3tt_cat);
	Ent (e).set (&qfields::target, qstr::mg3tt_group);
	G->self = Ent (e);
	qc::trigger_doorgroup_relay (game::self ());
	G->self = Ent (os);
	// MG3_T_Use(e); float g1 = MG3_T_SinkCount("mg3tt_group");
	qc::MG3_T_Use (Ent (e));
	g1 = qc::MG3_T_SinkCount (qstr::mg3tt_group);
	// d2.state = STATE_UP; MG3_T_Use(e);
	Ent (d2).set (&qfields::state, G->VR_ATT_DAGGER_);
	qc::MG3_T_Use (Ent (e));
	// VR_Test_Check(g1 == 0 && MG3_T_SinkCount("mg3tt_group") == 1, "doorgroup relay fires only with every door at its goal");
	t0 = g1 == 0.0f;
	if (QI (t0))
	{
		t4 = QI (qc::MG3_T_SinkCount (qstr::mg3tt_group) == 1.0f);
	}
	qc::VR_Test_Check (float (t0 && QF (t4)), qstr::doorgroup_relay_fires_only_with_every);
	// MG3_T_blasts0 = MG3_explosion_blasts;
	G->MG3_T_blasts0 = G->MG3_explosion_blasts;
	// e = MG3_T_Spawn("mg3tt_repeater"); e.spawnflags = 4; e.count = 3; e.wait = 0.1; self = e; trigger_explosion_repeater(); self = os;
	e = qc::MG3_T_Spawn (qstr::mg3tt_repeater).ofs ();
	Ent (e).set (&qfields::spawnflags, 4.0f);
	Ent (e).set (&qfields::count, 3.0f);
	Ent (e).set (&qfields::wait, 0.100000001f);
	G->self = Ent (e);
	qc::trigger_explosion_repeater (game::self ());
	G->self = Ent (os);
	// MG3_T_Use(e);
	qc::MG3_T_Use (Ent (e));
	// VR_Test_Check(MG3_explosion_blasts - MG3_T_blasts0 == 1, "explosion repeater blasts at once without a delay");
	t0 = G->MG3_explosion_blasts - G->MG3_T_blasts0;
	qc::VR_Test_Check (float (t0 == 1.0f), qstr::explosion_repeater_blasts_at_once);
	// entity m = nextent(world);
	m = bi::nextent (G->world).ofs ();
	// while(m && !((m.flags & FL_MONSTER) && m.health > 0)) m = nextent(m);
	for (;;)
	{
		frame.loop ();
		if (m)
		{
			t0 = (float)((int)E (m)->flags & (int)G->FL_MONSTER_);
			t4 = QI (t0 != 0.0f);
			if (t4)
			{
				t4 = QI (E (m)->health > 0.0f);
			}
			t0 = !(t0 && QF (t4));
		}
		t0 = QF (m) && t0;
		if (!QI (t0))
			break;
		m = bi::nextent (Ent (m)).ofs ();
	}
	// if(m) {
	if (m)
	{
		// string mt = m.targetname; m.targetname = "mg3tt_victim";
		mt = E (m)->targetname.id ();
		Ent (m).set (&qfields::targetname, qstr::mg3tt_victim);
		// e = MG3_T_Spawn("mg3tt"); e.targetname = "mg3tt_kill"; e.target = "mg3tt_victim"; self = e; trigger_relay_killmonster(); self = os;
		e = qc::MG3_T_Spawn (qstr::mg3tt).ofs ();
		Ent (e).set (&qfields::targetname, qstr::mg3tt_kill);
		Ent (e).set (&qfields::target, qstr::mg3tt_victim);
		G->self = Ent (e);
		qc::trigger_relay_killmonster (game::self ());
		G->self = Ent (os);
		// MG3_T_Use(e);
		qc::MG3_T_Use (Ent (e));
		// VR_Test_Check(m.health <= 0, "trigger_relay_killmonster kills its target");
		qc::VR_Test_Check (float (E (m)->health <= 0.0f), qstr::trigger_relay_killmonster_kills_its);
		// m.targetname = mt;
		Ent (m).set (&qfields::targetname, game::Str (mt));
	}
	// e = spawn(); e.think = MG3_T_TriggersLate; e.nextthink = time + 0.5;
	e = bi::spawn ().ofs ();
	Ent (e).set (&qfields::think, G->MG3_T_TriggersLate);
	Ent (e).set (&qfields::nextthink, G->time + 0.5f);
	// };
}

// vr_mg3_test.qc:213
void MG3_T_RepeatersLate (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_T_RepeatersLate);
	float t1 = F (86274); // (read before written on a path: the VM's slot)
	float left, fired, done, t0;
	int e;
	// float left = 0, fired = 0;
	left = 0.0f;
	fired = 0.0f;
	// entity e = find(world, classname, "trigger_explosion_repeater");
	e = bi::find (G->world, fld::classname, qstr::trigger_explosion_repeater).ofs ();
	// while(e) { left++; if(e.MG3_explosions > 0) fired++; e = find(e, classname, "trigger_explosion_repeater"); }
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		left = left + 1.0f;
		if (E (e)->MG3_explosions > 0.0f)
		{
			fired = fired + 1.0f;
		}
		e = bi::find (Ent (e), fld::classname, qstr::trigger_explosion_repeater).ofs ();
	}
	// float done = MG3_T_reps - left;
	done = G->MG3_T_reps - left;
	// MG3_T_reps, done, left, fired, MG3_explosion_blasts - MG3_T_blasts0, MG3_T_repcount));
	bi::dprint (bi::sprintf (qstr::mg3test_repeaters_g_used_g_done,
	                         G->MG3_T_reps,
	                         done,
	                         left,
	                         fired,
	                         G->MG3_explosion_blasts - G->MG3_T_blasts0,
	                         G->MG3_T_repcount));
	// VR_Test_Begin("mg3test");
	qc::VR_Test_Begin (qstr::mg3test);
	// VR_Test_Check(MG3_T_reps > 0 && done + fired == MG3_T_reps, "every repeater fired");
	t0 = G->MG3_T_reps > 0.0f;
	if (QI (t0))
	{
		t1 = (done + fired) == G->MG3_T_reps;
	}
	qc::VR_Test_Check (float (t0 && t1), qstr::every_repeater_fired);
	// VR_Test_Check(MG3_T_repcount == 0 || MG3_explosion_blasts - MG3_T_blasts0 >= MG3_T_repcount, "counted repeaters blasted their counts");
	t0 = G->MG3_T_repcount == 0.0f;
	if (!QI (t0))
	{
		t1 = (G->MG3_explosion_blasts - G->MG3_T_blasts0) >= G->MG3_T_repcount;
	}
	qc::VR_Test_Check (float (t0 || t1), qstr::counted_repeaters_blasted_their_counts);
	// MG3_T_player.flags = MG3_T_player.flags - (MG3_T_player.flags & FL_GODMODE);
	t0 = E (G->MG3_T_player)->flags - (float)((int)E (G->MG3_T_player)->flags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_);
	G->MG3_T_player.set (&qfields::flags, t0);
	// VR_Test_VerdictPart("repeaters");
	qc::VR_Test_VerdictPart (qstr::repeaters);
	// remove(self);
	bi::remove (self);
	// };
}

// vr_mg3_test.qc:227
void MG3_T_Repeaters ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_T_Repeaters);
	int p, e, nx;
	// entity p = VR_Player(); if(!p) return;
	p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	if (!p)
	{
		return;
	}
	// MG3_T_player = p; p.flags = p.flags | FL_GODMODE;
	G->MG3_T_player = Ent (p);
	Ent (p).set (&qfields::flags, (float)((int)E (p)->flags | (int)G->QVR_VRBITS0_OFFHAND_RELOADING_));
	// MG3_T_blasts0 = MG3_explosion_blasts; MG3_T_reps = MG3_T_repcount = 0;
	G->MG3_T_blasts0 = G->MG3_explosion_blasts;
	G->MG3_T_repcount = 0.0f;
	G->MG3_T_reps = 0.0f;
	// entity e = find(world, classname, "trigger_explosion_repeater");
	e = bi::find (G->world, fld::classname, qstr::trigger_explosion_repeater).ofs ();
	// while(e) {
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		// entity nx = find(e, classname, "trigger_explosion_repeater");
		nx = bi::find (Ent (e), fld::classname, qstr::trigger_explosion_repeater).ofs ();
		// MG3_T_reps++; if(e.spawnflags & 4) MG3_T_repcount = MG3_T_repcount + e.count;
		G->MG3_T_reps = G->MG3_T_reps + 1.0f;
		if ((float)((int)E (e)->spawnflags & (int)4.0f) != 0.0f)
		{
			G->MG3_T_repcount = G->MG3_T_repcount + E (e)->count;
		}
		// MG3_T_Use(e);
		qc::MG3_T_Use (Ent (e));
		// e = nx;
		e = nx;
	}
	// }
	// dprint(sprintf("mg3test: used %g explosion repeaters\n", MG3_T_reps));
	bi::dprint (bi::sprintf (qstr::mg3test_used_g_explosion_repeaters_nl, G->MG3_T_reps));
	// e = spawn(); e.think = MG3_T_RepeatersLate; e.nextthink = time + 20;
	e = bi::spawn ().ofs ();
	Ent (e).set (&qfields::think, G->MG3_T_RepeatersLate);
	Ent (e).set (&qfields::nextthink, G->time + 20.0f);
	// };
}

// vr_mg3_test.qc:251
void MG3_T_KeysLate (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_T_KeysLate);
	float t1 = F (86274); // (read before written on a path: the VM's slot)
	float woken, on, t0;
	int p, b;
	// entity p = MG3_T_player;
	p = G->MG3_T_player.ofs ();
	// if(MG3_T_aggro_m) {
	if (G->MG3_T_aggro_m)
	{
		// float woken = 0;
		woken = 0.0f;
		// entity b = find(world, targetname, MG3_T_aggro_name);
		b = bi::find (G->world, fld::targetname, G->MG3_T_aggro_name).ofs ();
		// while(b) { if(b.MG3_T_mark && b.enemy) woken++; b = find(b, targetname, MG3_T_aggro_name); }
		for (;;)
		{
			frame.loop ();
			if (!b)
				break;
			t0 = E (b)->MG3_T_mark;
			t1 = E (b)->enemy.bits ();
			if (t0 && t1)
			{
				woken = woken + 1.0f;
			}
			b = bi::find (Ent (b), fld::targetname, G->MG3_T_aggro_name).ofs ();
		}
		// float on = cvar_hget(cvarh_vr_mg3_aggro_groups);
		on = qbi::cvar_hget (G->cvarh_vr_mg3_aggro_groups);
		// dprint(sprintf("mg3test: aggro %s (groups %g): %g of %g named woke\n", MG3_T_aggro_name, on, woken, MG3_T_aggro_n));
		bi::dprint (bi::sprintf (qstr::mg3test_aggro_s_groups_g_g, G->MG3_T_aggro_name, on, woken, G->MG3_T_aggro_n));
		// if(on) VR_Test_Check(woken == MG3_T_aggro_n && !find(world, aggro_target, MG3_T_aggro_name), "the aggro group wakes together, its key cleared");
		if (on != 0.0f)
		{
			t0 = woken == G->MG3_T_aggro_n;
			if (QI (t0))
			{
				t1 = QCPP_ENOT (bi::find (G->world, fld::aggro_target, G->MG3_T_aggro_name).ofs ());
			}
			qc::VR_Test_Check (float (t0 && t1), qstr::the_aggro_group_wakes_together_its);
			// else VR_Test_Check(woken == 0, "aggro groups off (upstream): nothing else wakes");
		}
		else
		{
			qc::VR_Test_Check (float (woken == 0.0f), qstr::aggro_groups_off_upstream_nothing_else);
			// if(MG3_T_lore) VR_Test_Check(p.MG3_lore_clear == 0, "the lore text is cleared after the dwell");
		}
	}
	if (G->MG3_T_lore)
	{
		qc::VR_Test_Check (float (E (p)->MG3_lore_clear == 0.0f), qstr::the_lore_text_is_cleared_after);
	}
	// p.flags = p.flags - (p.flags & FL_GODMODE); p.health = MG3_T_health0;
	t0 = E (p)->flags - (float)((int)E (p)->flags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_);
	Ent (p).set (&qfields::flags, t0);
	Ent (p).set (&qfields::health, G->MG3_T_health0);
	// VR_Test_VerdictPart("keys");
	qc::VR_Test_VerdictPart (qstr::keys);
	// remove(self);
	bi::remove (self);
	// };
}

// vr_mg3_test.qc:267
void MG3_T_Keys ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_T_Keys);
	float relays, full, due, hits, bad, early, pre, fired, t0;
	int p, m, r, b, e, t1;
	// entity p = VR_Player(); if(!p) return;
	p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	if (!p)
	{
		return;
	}
	// MG3_T_player = p; VR_Test_Begin("mg3test");
	G->MG3_T_player = Ent (p);
	qc::VR_Test_Begin (qstr::mg3test);
	// p.flags = p.flags | FL_GODMODE; MG3_T_health0 = p.health;
	t0 = (float)((int)E (p)->flags | (int)G->QVR_VRBITS0_OFFHAND_RELOADING_);
	t1 = QCPP_ADDRESS (p, fld::flags, 349209);
	QCPP_STOREP (t1, QI (t0));
	G->MG3_T_health0 = E (p)->health;
	// entity m = nextent(world), r;
	m = bi::nextent (G->world).ofs ();
	// while(m) {
	for (;;)
	{
		frame.loop ();
		if (!m)
			break;
		// if((m.flags & FL_MONSTER) && m.health > 0 && m.health_target != string_null) {
		t0 = (float)((int)E (m)->flags & (int)G->FL_MONSTER_);
		t1 = QI (t0 != 0.0f);
		if (t1)
		{
			t1 = QI (E (m)->health > 0.0f);
		}
		t0 = t0 && QF (t1);
		if (QI (t0))
		{
			t1 = QI (QCPP_SNE (E (m)->health_target, G->string_null));
		}
		t0 = t0 && QF (t1);
		if (QI (t0))
		{
			// r = find(world, targetname, m.health_target);
			r = bi::find (G->world, fld::targetname, E (m)->health_target).ofs ();
			// if(r && r.classname == "trigger_health_relay") break;
			if (r)
			{
				t0 = QCPP_SEQ (E (r)->classname, qstr::trigger_health_relay);
			}
			t0 = QF (r) && t0;
			if (QI (t0))
			{
				break;
			}
			// m = nextent(m);
		}
		m = bi::nextent (Ent (m)).ofs ();
	}
	// }
	// if(m) {
	if (m)
	{
		// float relays = 0;
		relays = 0.0f;
		// r = find(world, targetname, m.health_target);
		r = bi::find (G->world, fld::targetname, E (m)->health_target).ofs ();
		// while(r) { if(r.classname == "trigger_health_relay") { relays++; r.target = "mg3tt_health"; } r = find(r, targetname, m.health_target); }
		for (;;)
		{
			frame.loop ();
			if (!r)
				break;
			if (QCPP_SEQ (E (r)->classname, qstr::trigger_health_relay))
			{
				relays = relays + 1.0f;
				Ent (r).set (&qfields::target, qstr::mg3tt_health);
			}
			r = bi::find (Ent (r), fld::targetname, E (m)->health_target).ofs ();
		}
		// MG3_T_Sink("mg3tt_health");
		qc::MG3_T_Sink (qstr::mg3tt_health);
		// float full = m.max_health;
		full = E (m)->max_health;
		// dprint(sprintf("mg3test: %s health %g/%g health_target %s (%g relays, fraction %g)\n", m.classname, m.health, full, m.health_target, relays, find(world, targetn
		bi::find (G->world, fld::targetname, E (m)->health_target);
		bi::dprint (bi::sprintf (qstr::mg3test_s_health_g_g_health,
		                         E (m)->classname.bits (),
		                         E (m)->health,
		                         full,
		                         E (m)->health_target.bits (),
		                         relays,
		                         E (I (OFS_RETURN))->health));
		// float due = 0, hits = 0, bad = 0, early = 0;
		due = 0.0f;
		hits = 0.0f;
		bad = 0.0f;
		early = 0.0f;
		// while(m.health > full * 0.3 && hits < 40) {
		for (;;)
		{
			frame.loop ();
			t0 = E (m)->health > (full * 0.300000012f);
			t1 = QI (hits < 40.0f);
			if (!(t0 && QF (t1)))
				break;
			// float pre = m.health / full;
			pre = E (m)->health / full;
			// r = find(world, targetname, m.health_target);
			r = bi::find (G->world, fld::targetname, E (m)->health_target).ofs ();
			// while(r) { if(r.classname == "trigger_health_relay" && pre < r.health) due++; r = find(r, targetname, m.health_target); }
			for (;;)
			{
				frame.loop ();
				if (!r)
					break;
				t0 = QCPP_SEQ (E (r)->classname, qstr::trigger_health_relay);
				if (QI (t0))
				{
					t1 = QI (pre < E (r)->health);
				}
				if (t0 && QF (t1))
				{
					due = due + 1.0f;
				}
				r = bi::find (Ent (r), fld::targetname, E (m)->health_target).ofs ();
			}
			// T_Damage(m, p, p, full * 0.05);
			qc::T_Damage (Ent (m), Ent (p), Ent (p), full * 0.0500000007f);
			// float fired = MG3_T_SinkCount("mg3tt_health");
			fired = qc::MG3_T_SinkCount (qstr::mg3tt_health);
			// if(fired != due) bad++;
			if (fired != due)
			{
				bad = bad + 1.0f;
			}
			// if(fired > due) early++;
			if (fired > due)
			{
				early = early + 1.0f;
			}
			// hits++;
			hits = hits + 1.0f;
		}
		// }
		// dprint(sprintf("mg3test: %g hits of 5%%: relays fired %g (due %g), %g hits off, %g early; health now %g\n", hits, MG3_T_SinkCount("mg3tt_health"), due, bad, ear
		F (OFS_RETURN) = qc::MG3_T_SinkCount (qstr::mg3tt_health);
		bi::dprint (bi::sprintf (qstr::mg3test_g_hits_of_5_relays, hits, F (OFS_RETURN), due, bad, early, E (m)->health));
		// VR_Test_Check(bad == 0, "each relay fires on the first hit taken below its fraction (the health before the blow), not before");
		qc::VR_Test_Check (float (bad == 0.0f), qstr::each_relay_fires_on_the_first);
		// VR_Test_Check(due == relays && MG3_T_SinkCount("mg3tt_health") == relays && !find(world, targetname, m.health_target), "each relay fires once, then is gone");
		t0 = due == relays;
		if (QI (t0))
		{
			t1 = QI (qc::MG3_T_SinkCount (qstr::mg3tt_health) == relays);
		}
		t0 = t0 && QF (t1);
		if (QI (t0))
		{
			t1 = QI (QCPP_ENOT (bi::find (G->world, fld::targetname, E (m)->health_target).ofs ()));
		}
		qc::VR_Test_Check (float (t0 && QF (t1)), qstr::each_relay_fires_once_then_is);
		// else dprint("mg3test: no monster with a health_target relay here\n");
	}
	else
	{
		bi::dprint (qstr::mg3test_no_monster_with_a_health);
		// MG3_T_aggro_m = world;
	}
	G->MG3_T_aggro_m = G->world;
	// m = nextent(world);
	m = bi::nextent (G->world).ofs ();
	// while(m && !((m.flags & FL_MONSTER) && m.health > 0 && !m.enemy && m.aggro_target != string_null && find(world, targetname, m.aggro_target))) m = nextent(m);
	for (;;)
	{
		frame.loop ();
		if (m)
		{
			t0 = (float)((int)E (m)->flags & (int)G->FL_MONSTER_);
			t1 = QI (t0 != 0.0f);
			if (t1)
			{
				t1 = QI (E (m)->health > 0.0f);
			}
			t0 = t0 && QF (t1);
			if (QI (t0))
			{
				t1 = QI (QCPP_ENOT (E (m)->enemy));
			}
			t0 = t0 && QF (t1);
			if (QI (t0))
			{
				t1 = QI (QCPP_SNE (E (m)->aggro_target, G->string_null));
			}
			t0 = t0 && QF (t1);
			if (QI (t0))
			{
				bi::find (G->world, fld::targetname, E (m)->aggro_target);
			}
			t0 = !(t0 && F (OFS_RETURN));
		}
		t0 = QF (m) && t0;
		if (!QI (t0))
			break;
		m = bi::nextent (Ent (m)).ofs ();
	}
	// if(m) {
	if (m)
	{
		// MG3_T_aggro_m = m; MG3_T_aggro_name = m.aggro_target; MG3_T_aggro_n = 0;
		G->MG3_T_aggro_m = Ent (m);
		G->MG3_T_aggro_name = E (m)->aggro_target;
		G->MG3_T_aggro_n = 0.0f;
		// entity b = find(world, targetname, m.aggro_target);
		b = bi::find (G->world, fld::targetname, E (m)->aggro_target).ofs ();
		// while(b) { if(b != m && !b.enemy && b.use) { b.MG3_T_mark = TRUE; MG3_T_aggro_n++; } b = find(b, targetname, m.aggro_target); }
		for (;;)
		{
			frame.loop ();
			if (!b)
				break;
			t0 = b != m;
			if (QI (t0))
			{
				t1 = QI (QCPP_ENOT (E (b)->enemy));
			}
			t0 = t0 && QF (t1);
			t1 = E (b)->use.num ();
			if (t0 && QF (t1))
			{
				Ent (b).set (&qfields::MG3_T_mark, G->TRUE_);
				G->MG3_T_aggro_n = G->MG3_T_aggro_n + 1.0f;
			}
			b = bi::find (Ent (b), fld::targetname, E (m)->aggro_target).ofs ();
		}
		// entity os = self; self = m; self.enemy = p; FoundTarget(); self = os;
		const SelfScope selfScope {Ent (m)};
		game::self ().set (&qfields::enemy, Ent (p));
		qc::FoundTarget (game::self ());
		// else dprint("mg3test: no sleeping monster with an aggro_target here\n");
	}
	else
	{
		bi::dprint (qstr::mg3test_no_sleeping_monster_with_an);
		// MG3_T_lore = find(world, classname, "trigger_lore");
	}
	G->MG3_T_lore = Ent (bi::find (G->world, fld::classname, qstr::trigger_lore).ofs ());
	// if(MG3_T_lore) {
	if (G->MG3_T_lore)
	{
		// dprint(sprintf("mg3test: lore %s\n", MG3_T_lore.message));
		bi::dprint (bi::sprintf (qstr::mg3test_lore_s_nl, E (G->MG3_T_lore)->message.bits ()));
		// MG3_T_Touch(MG3_T_lore);
		qc::MG3_T_Touch (G->MG3_T_lore);
		// VR_Test_Check(p.MG3_lore_clear > time && p.MG3_lore_next > time, "touching a lore shows its text");
		t0 = E (p)->MG3_lore_clear > G->time;
		if (QI (t0))
		{
			t1 = QI (E (p)->MG3_lore_next > G->time);
		}
		qc::VR_Test_Check (float (t0 && QF (t1)), qstr::touching_a_lore_shows_its_text);
	}
	// entity e = spawn(); e.think = MG3_T_KeysLate; e.nextthink = time + MG3_LORE_DWELL + 0.5;
	e = bi::spawn ().ofs ();
	Ent (e).set (&qfields::think, G->MG3_T_KeysLate);
	Ent (e).set (&qfields::nextthink, (G->time + G->QVR_HS_LEFT_SHOULDER_HOLSTER_) + 0.5f);
	// };
}

// vr_mg3_test.qc:329
Ent MG3_T_Take (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_T_Take);
	int os, oo;
	// entity os = self, oo = other;
	os = G->self.ofs ();
	oo = G->other.ofs ();
	// self = e; other = MG3_T_player;
	G->self = e;
	G->other = G->MG3_T_player;
	// if(self.carry_use) self.carry_use(); else self.handtouch();
	if (E (G->self)->carry_use)
	{
		QCALLD (E (G->self)->carry_use);
	}
	else
	{
		QCALLD (E (G->self)->handtouch);
		// self = os; other = oo;
	}
	G->self = Ent (os);
	G->other = Ent (oo);
	// return e;
	return e;
}

// vr_mg3_test.qc:336
float MG3_T_LavaHurts (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_T_LavaHurts);
	float h, h2;
	int os;
	// entity os = self;
	os = G->self.ofs ();
	// p.health = 100; p.dmgtime = 0; p.watertype = CONTENT_LAVA; p.waterlevel = 3; p.flags = p.flags | FL_INWATER;
	p.set (&qfields::health, 100.0f);
	p.set (&qfields::dmgtime, 0.0f);
	p.set (&qfields::watertype, G->CONTENT_LAVA_);
	p.set (&qfields::waterlevel, 3.0f);
	p.set (&qfields::flags, (float)((int)E (p)->flags | (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_));
	// self = p; WaterMove(); float h = p.health;
	G->self = p;
	qc::WaterMove ();
	h = E (p)->health;
	// p.dmgtime = 0; p.watertype = CONTENT_SLIME; WaterMove(); float h2 = p.health;
	p.set (&qfields::dmgtime, 0.0f);
	p.set (&qfields::watertype, G->CONTENT_SLIME_);
	qc::WaterMove ();
	h2 = E (p)->health;
	// p.watertype = CONTENT_EMPTY; p.waterlevel = 0; p.dmgtime = 0; self = os;
	p.set (&qfields::watertype, G->MGH_HORDE_SQUAD_CAT_ERROR_);
	p.set (&qfields::waterlevel, 0.0f);
	p.set (&qfields::dmgtime, 0.0f);
	G->self = Ent (os);
	// return (h < 100) + 2 * (h2 < h);
	return (h < 100.0f) + (2.0f * (h2 < h));
}

// vr_mg3_test.qc:344
void MG3_T_Items ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_T_Items);
	float t2 = F (86274); // (read before written on a path: the VM's slot)
	float n, hidden, rn, rok, good, wantz, before, t30, during, after, sf, megas, hid;
	int p, e, dest, ternary, ternary_77515, kt, first, t0;
	glm::vec3 keep, from;
	// entity p = VR_Player(); if(!p) return;
	p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	if (!p)
	{
		return;
	}
	// MG3_T_player = p; VR_Test_Begin("mg3test");
	G->MG3_T_player = Ent (p);
	qc::VR_Test_Begin (qstr::mg3test);
	// vector keep = p.origin;
	keep = E (p)->origin;
	// float n = 0, hidden = 0;
	n = 0.0f;
	hidden = 0.0f;
	// e = find(world, classname, "item_armor_shard");
	e = bi::find (G->world, fld::classname, qstr::item_armor_shard).ofs ();
	// if(e) {
	if (e)
	{
		// VR_ItemUtil_EntDelItem(p, IID_ARMOR1); VR_ItemUtil_EntDelItem(p, IID_ARMOR2); VR_ItemUtil_EntDelItem(p, IID_ARMOR3);
		qc::VR_ItemUtil_EntDelItem (Ent (p), G->TRUE_);
		qc::VR_ItemUtil_EntDelItem (Ent (p), G->VR_ATT_DAGGER_);
		qc::VR_ItemUtil_EntDelItem (Ent (p), G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// p.armortype = 0; p.armorvalue = 0;
		Ent (p).set (&qfields::armortype, 0.0f);
		Ent (p).set (&qfields::armorvalue, 0.0f);
		// if(VR_PickupObj_Enabled(e))
		t0 = QI (qc::VR_PickupObj_Enabled (Ent (e)) != 0.0f);
		if (t0)
		{
			// VR_Test_Check(e.vr_pickup_obj == QVR_PICKUPOBJ_ARMOUR && e.vr_wearable && (e.flags & FL_FORCEGRABBABLE) && e.handtouch == VR_PickupObj_Handtouch,
			t2 = E (e)->vr_wearable;
			t0 = QI ((E (e)->vr_pickup_obj == G->TRUE_) && t2);
			if (t0)
			{
				t2 = (float)((int)E (e)->flags & (int)G->FL_FORCEGRABBABLE_);
			}
			t0 = QI (QF (t0) && t2);
			if (t0)
			{
				t2 = E (e)->handtouch == G->VR_PickupObj_Handtouch;
			}
			// "a shard is an armour object (force-grabbable, worn or put in a holster or pouch)");
			qc::VR_Test_Check (float (QF (t0) && t2), qstr::a_shard_is_an_armour_object);
		}
		// MG3_T_Take(e); n++;
		qc::MG3_T_Take (Ent (e));
		n = n + 1.0f;
		// VR_Test_Check(p.armorvalue == 5 && p.armortype == 0.3 && VR_ItemUtil_EntHasItem(p, IID_ARMOR1) && e.model == string_null, "a shard: 5 green armour");
		t0 = QI (E (p)->armorvalue == 5.0f);
		if (t0)
		{
			t2 = E (p)->armortype == 0.300000012f;
		}
		t0 = QI (QF (t0) && t2);
		if (t0)
		{
			F (OFS_RETURN) = qc::VR_ItemUtil_EntHasItem (Ent (p), G->TRUE_);
		}
		t0 = QI (QF (t0) && F (OFS_RETURN));
		if (t0)
		{
			t2 = QCPP_SEQ (E (e)->model, G->string_null);
		}
		qc::VR_Test_Check (float (QF (t0) && t2), qstr::a_shard_5_green_armour);
		// e = find(e, classname, "item_armor_shard");
		e = bi::find (Ent (e), fld::classname, qstr::item_armor_shard).ofs ();
		// while(e) { if(e.model == string_null) hidden++; else { MG3_T_Take(e); n++; } e = find(e, classname, "item_armor_shard"); }
		for (;;)
		{
			frame.loop ();
			if (!e)
				break;
			if (QCPP_SEQ (E (e)->model, G->string_null))
			{
				hidden = hidden + 1.0f;
			}
			else
			{
				qc::MG3_T_Take (Ent (e));
				n = n + 1.0f;
			}
			e = bi::find (Ent (e), fld::classname, qstr::item_armor_shard).ofs ();
		}
		// dprint(sprintf("mg3test: %g shards taken (%g hidden), armour %g type %g\n", n, hidden, p.armorvalue, p.armortype));
		bi::dprint (bi::sprintf (qstr::mg3test_g_shards_taken_g_hidden, n, hidden, E (p)->armorvalue, E (p)->armortype));
		// VR_Test_Check(p.armorvalue == min(200, 5 * n), "shards add 5 each, up to 200");
		t0 = QI (E (p)->armorvalue);
		t2 = 5.0f * n;
		qc::VR_Test_Check (float (QF (t0) == qbi::min_ (200.0f, t2)), qstr::shards_add_5_each_up_to);
		// VR_ItemUtil_EntDelItem(p, IID_ARMOR1); VR_ItemUtil_EntAddItem(p, IID_ARMOR2); p.armortype = 0.6; p.armorvalue = 150;
		qc::VR_ItemUtil_EntDelItem (Ent (p), G->TRUE_);
		qc::VR_ItemUtil_EntAddItem (Ent (p), G->VR_ATT_DAGGER_);
		Ent (p).set (&qfields::armortype, 0.600000024f);
		Ent (p).set (&qfields::armorvalue, 150.0f);
		// e = spawn(); setorigin(e, p.origin); self = e; item_armor_shard(); self = p;
		e = bi::spawn ().ofs ();
		bi::setorigin (Ent (e), E (p)->origin);
		G->self = Ent (e);
		qc::item_armor_shard (game::self ());
		G->self = Ent (p);
		// if(e.handtouch == MG3_armor_shard_touch) { self = e; other = p; MG3_armor_shard_touch(); self = p; }
		if (E (e)->handtouch == G->MG3_armor_shard_touch)
		{
			G->self = Ent (e);
			G->other = Ent (p);
			qc::MG3_armor_shard_touch ();
			G->self = Ent (p);
		}
		// VR_Test_Check(p.armorvalue == 155 && p.armortype == 0.6 && VR_ItemUtil_EntHasItem(p, IID_ARMOR2), "a shard on yellow armour adds 5, keeps yellow");
		t0 = QI (E (p)->armorvalue == 155.0f);
		if (t0)
		{
			t2 = E (p)->armortype == 0.600000024f;
		}
		t0 = QI (QF (t0) && t2);
		if (t0)
		{
			F (OFS_RETURN) = qc::VR_ItemUtil_EntHasItem (Ent (p), G->VR_ATT_DAGGER_);
		}
		qc::VR_Test_Check (float (QF (t0) && F (OFS_RETURN)), qstr::a_shard_on_yellow_armour_adds);
	}
	// float rn = 0, rok = 0;
	rn = 0.0f;
	rok = 0.0f;
	// e = nextent(world);
	e = bi::nextent (G->world).ofs ();
	// while(e) {
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		// if((e.classname == "item_draught_insight" || e.classname == "item_draught_stupor") && e.model != string_null) {
		t0 = QI (QCPP_SEQ (E (e)->classname, qstr::item_draught_insight));
		if (!t0)
		{
			t2 = QCPP_SEQ (E (e)->classname, qstr::item_draught_stupor);
		}
		t0 = QI (QF (t0) || t2);
		if (t0)
		{
			t2 = QCPP_SNE (E (e)->model, G->string_null);
		}
		if (QF (t0) && t2)
		{
			// setorigin(p, e.origin + '0 0 8'); p.health = 100;
			bi::setorigin (Ent (p), E (e)->origin + glm::vec3 (0.0f, 0.0f, 8.0f));
			Ent (p).set (&qfields::health, 100.0f);
			// vector from = p.origin;
			from = E (p)->origin;
			// entity dest = world;
			dest = G->world.ofs ();
			// if((e.spawnflags & 1) && e.target != string_null) dest = find(world, targetname, e.target);
			t0 = QI ((float)((int)E (e)->spawnflags & (int)1.0f));
			t2 = QF (t0) != 0.0f;
			if (QI (t2))
			{
				t2 = QCPP_SNE (E (e)->target, G->string_null);
			}
			if (QF (t0) && t2)
			{
				dest = bi::find (G->world, fld::targetname, E (e)->target).ofs ();
			}
			// MG3_T_Take(e);
			qc::MG3_T_Take (Ent (e));
			// if(dest) good = p.origin == dest.origin;
			if (dest)
			{
				good = qveq (E (p)->origin, E (dest)->origin);
				// else {
				// float wantz = from_z + e.height;
			}
			else
			{
				wantz = from.z + E (e)->height;
				// if(e.height < 0) wantz = wantz + 1;
				if (E (e)->height < 0.0f)
				{
					wantz = wantz + 1.0f;
				}
				// good = ((p.origin_z == wantz) && (pointcontents(p.origin) != CONTENT_SOLID));
				t0 = QI (E (p)->origin.z == wantz);
				if (t0)
				{
					t2 = bi::pointcontents (E (p)->origin) != G->CONTENT_SOLID_;
				}
				good = QF (t0) && t2;
				// dprint(sprintf("mg3test: %s height %g%s: %v -> %v %s\n", e.classname, e.height, dest ? " (to its target)" : "", from, p.origin, good ? "ok" : "WRONG"));
			}
			if (dest)
			{
				ternary = qstr::to_its_target.id ();
			}
			else
			{
				ternary = qstr::empty.id ();
			}
			if (good != 0.0f)
			{
				ternary_77515 = qstr::ok.id ();
			}
			else
			{
				ternary_77515 = qstr::wrong.id ();
			}
			bi::dprint (bi::sprintf (qstr::mg3test_s_height_g_s_v,
			                         E (e)->classname.bits (),
			                         E (e)->height,
			                         ternary,
			                         from,
			                         E (p)->origin,
			                         ternary_77515));
			// rn++; if(good) rok++;
			rn = rn + 1.0f;
			if (good != 0.0f)
			{
				rok = rok + 1.0f;
			}
			// e = nextent(e);
		}
		e = bi::nextent (Ent (e)).ofs ();
	}
	// }
	// setorigin(p, keep);
	bi::setorigin (Ent (p), keep);
	// if(rn) VR_Test_Check(rn == rok, "every draught moves the player by its height or to its destination");
	t0 = QI (rn != 0.0f);
	if (t0)
	{
		qc::VR_Test_Check (float (rn == rok), qstr::every_draught_moves_the_player_by);
	}
	// e = find(world, classname, "item_artifact_lavasuit");
	e = bi::find (G->world, fld::classname, qstr::item_artifact_lavasuit).ofs ();
	// while(e && e.model == string_null) e = find(e, classname, "item_artifact_lavasuit");
	for (;;)
	{
		frame.loop ();
		if (e)
		{
			t0 = QI (QCPP_SEQ (E (e)->model, G->string_null));
		}
		t0 = QI (QF (e) && QF (t0));
		if (!t0)
			break;
		e = bi::find (Ent (e), fld::classname, qstr::item_artifact_lavasuit).ofs ();
	}
	// if(e) {
	if (e)
	{
		// float before = MG3_T_LavaHurts(p);
		before = qc::MG3_T_LavaHurts (Ent (p));
		// MG3_T_Take(e);
		qc::MG3_T_Take (Ent (e));
		// float t30 = p.lavasuit_finished - time;
		t30 = E (p)->lavasuit_finished - G->time;
		// float during = MG3_T_LavaHurts(p);
		during = qc::MG3_T_LavaHurts (Ent (p));
		// p.lavasuit_finished = time - 1; entity os = self; self = p; CheckPowerups(); self = os;
		Ent (p).set (&qfields::lavasuit_finished, G->time - 1.0f);
		{
			const SelfScope selfScope {Ent (p)};
			qc::CheckPowerups (game::self ());
		}
		// float after = MG3_T_LavaHurts(p);
		after = qc::MG3_T_LavaHurts (Ent (p));
		// dprint(sprintf("mg3test: lava suit %g s; lava/slime hurt (1 lava, 2 slime) before %g, wearing %g, worn out %g; respawns %g\n", t30, before, during, after, e.wai
		bi::dprint (bi::sprintf (qstr::mg3test_lava_suit_g_s_lava, t30, before, during, after, E (e)->wait));
		// VR_Test_Check(t30 == 30 && before == 3 && during == 0 && after == 3 && !p.lavasuit_finished, "the lava suit: 30 s without lava or slime damage");
		t0 = QI ((t30 == 30.0f) && (before == 3.0f));
		t0 = QI (QF (t0) && (during == 0.0f));
		t2 = after == 3.0f;
		t0 = QI (QF (t0) && t2);
		if (t0)
		{
			t2 = !E (p)->lavasuit_finished;
		}
		qc::VR_Test_Check (float (QF (t0) && t2), qstr::the_lava_suit_30_s_without);
		// VR_Test_Check(e.model == string_null && (!e.wait || e.nextthink2 > time), "taken; with a wait it comes back");
		t0 = QI (QCPP_SEQ (E (e)->model, G->string_null));
		if (t0)
		{
			t2 = !E (e)->wait || E (e)->nextthink2 > G->time;
		}
		qc::VR_Test_Check (float (QF (t0) && t2), qstr::taken_with_a_wait_it_comes);
	}
	// e = find(world, classname, "item_head_hellknight");
	e = bi::find (G->world, fld::classname, qstr::item_head_hellknight).ofs ();
	// if(e) {
	if (e)
	{
		// string kt = e.killtarget;
		kt = E (e)->killtarget.id ();
		// float sf = serverflags;
		sf = G->serverflags;
		// cvar_set("vr_mg3_bn_discovered", "0");
		bi::cvar_set (qstr::vr_mg3_bn_discovered, qstr::n0);
		// MG3_T_Take(e);
		qc::MG3_T_Take (Ent (e));
		// dprint(sprintf("mg3test: head taken: serverflags %g -> %g skill %g discovered %g\n", sf, serverflags, cvar_hget(cvarh_skill), cvar_hget(cvarh_vr_mg3_bn_discover
		t0 = QI (qbi::cvar_hget (G->cvarh_skill));
		bi::dprint (bi::sprintf (qstr::mg3test_head_taken_serverflags_g_g,
		                         sf,
		                         G->serverflags,
		                         t0,
		                         qbi::cvar_hget (G->cvarh_vr_mg3_bn_discovered)));
		// VR_Test_Check((serverflags & (MG3_SF_BN_ACTIVE | MG3_SF_BN_DISCOVERED)) == (MG3_SF_BN_ACTIVE | MG3_SF_BN_DISCOVERED) && cvar_hget(cvarh_skill) == 3, "the head t
		t0 = QI ((float)((int)G->serverflags & (int)192.0f) == 192.0f);
		if (t0)
		{
			t2 = qbi::cvar_hget (G->cvarh_skill) == 3.0f;
		}
		qc::VR_Test_Check (float (QF (t0) && t2), qstr::the_head_turns_bloody_nightmare_on);
		// VR_Test_Check(cvar_hget(cvarh_vr_mg3_bn_discovered) == 1, "and discovers it for good (the menu)");
		qc::VR_Test_Check (float (qbi::cvar_hget (G->cvarh_vr_mg3_bn_discovered) == 1.0f),
		                   qstr::and_discovers_it_for_good_the);
		// VR_Test_Check(kt == string_null || !find(world, targetname, kt), "its killtarget is gone");
		t0 = QI (QCPP_SEQ (kt, G->string_null));
		if (!t0)
		{
			t2 = QCPP_ENOT (bi::find (G->world, fld::targetname, Str (kt)).ofs ());
		}
		qc::VR_Test_Check (float (QF (t0) || t2), qstr::its_killtarget_is_gone);
		// else {
		// e = find(world, classname, "item_health");
	}
	else
	{
		e = bi::find (G->world, fld::classname, qstr::item_health).ofs ();
		// float megas = 0; while(e) { if(e.spawnflags & H_MEGA) megas++; e = find(e, classname, "item_health"); }
		megas = 0.0f;
		for (;;)
		{
			frame.loop ();
			if (!e)
				break;
			if ((float)((int)E (e)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
			{
				megas = megas + 1.0f;
			}
			e = bi::find (Ent (e), fld::classname, qstr::item_health).ofs ();
		}
		// dprint(sprintf("mg3test: no head here (serverflags %g); megahealths %g\n", serverflags, megas));
		bi::dprint (bi::sprintf (qstr::mg3test_no_head_here_serverflags_g, G->serverflags, megas));
		// float hid = 0; e = nextent(world);
	}
	hid = 0.0f;
	e = bi::nextent (G->world).ofs ();
	// entity first = world;
	first = G->world.ofs ();
	// while(e) { if(e.use == MG3_ItemSpawn && e.model == string_null) { hid++; if(!first) first = e; } e = nextent(e); }
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		t0 = QI (E (e)->use == G->MG3_ItemSpawn);
		if (t0)
		{
			t2 = QCPP_SEQ (E (e)->model, G->string_null);
		}
		if (QF (t0) && t2)
		{
			hid = hid + 1.0f;
			if (!first)
			{
				first = e;
			}
		}
		e = bi::nextent (Ent (e)).ofs ();
	}
	// dprint(sprintf("mg3test: %g items wait for a trigger\n", hid));
	bi::dprint (bi::sprintf (qstr::mg3test_g_items_wait_for_a, hid));
	// if(first) {
	if (first)
	{
		// entity os2 = self; self = first; first.use(); self = os2;
		{
			const SelfScope selfScope2 {Ent (first)};
			QCALLD (E (first)->use);
		}
		// VR_Test_Check(first.model != string_null && first.solid == SOLID_TRIGGER, "a trigger-brought item appears when used");
		t0 = QI (QCPP_SNE (E (first)->model, G->string_null));
		if (t0)
		{
			t2 = E (first)->solid == G->TRUE_;
		}
		qc::VR_Test_Check (float (QF (t0) && t2), qstr::a_trigger_brought_item_appears_when);
	}
	// p.health = 100;
	Ent (p).set (&qfields::health, 100.0f);
	// VR_Test_VerdictPart("items");
	qc::VR_Test_VerdictPart (qstr::items);
	// };
}

// vr_mg3_test.qc:441
void MG3_T_Runes ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_T_Runes);
	float sf, n, bit;
	int t1 = I (86274); // (read before written on a path: the VM's slot)
	int p, e, t0;
	// entity p = VR_Player(); if(!p) return;
	p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	if (!p)
	{
		return;
	}
	// MG3_T_player = p; VR_Test_Begin("mg3test");
	G->MG3_T_player = Ent (p);
	qc::VR_Test_Begin (qstr::mg3test);
	// float sf = serverflags, n = 0;
	sf = G->serverflags;
	n = 0.0f;
	// entity e = find(world, classname, "item_sigil");
	e = bi::find (G->world, fld::classname, qstr::item_sigil).ofs ();
	// while(e) {
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		// if(e.model == string_null && e.use == MG3_ItemSpawn) { entity os = self; self = e; e.use(); self = os; }
		t0 = QI (QCPP_SEQ (E (e)->model, G->string_null));
		if (t0)
		{
			t1 = QI (E (e)->use == G->MG3_ItemSpawn);
		}
		if (QF (t0) && QF (t1))
		{
			const SelfScope selfScope {Ent (e)};
			QCALLD (E (e)->use);
		}
		// if(e.model != string_null) {
		if (QI (QCPP_SNE (E (e)->model, G->string_null)))
		{
			// float bit = e.style;
			bit = E (e)->style;
			// MG3_T_Take(e); n++;
			qc::MG3_T_Take (Ent (e));
			n = n + 1.0f;
			// VR_Test_Check(e.model == string_null && (serverflags & bit), "a rune taken sets its bit");
			t1 = QI ((float)((int)G->serverflags & (int)bit));
			qc::VR_Test_Check (float (float (QCPP_SEQ (E (e)->model, G->string_null)) && QF (t1)),
			                   qstr::a_rune_taken_sets_its_bit);
		}
		// e = find(e, classname, "item_sigil");
		e = bi::find (Ent (e), fld::classname, qstr::item_sigil).ofs ();
	}
	// }
	// dprint(sprintf("mg3test: %g runes taken: serverflags %g -> %g (runes %g)\n", n, sf, serverflags, MG3_RuneCount()));
	F (OFS_RETURN) = qc::MG3_RuneCount ();
	bi::dprint (bi::sprintf (qstr::mg3test_g_runes_taken_serverflags_g, n, sf, G->serverflags, F (OFS_RETURN)));
	// VR_Test_VerdictPart("runes");
	qc::VR_Test_VerdictPart (qstr::runes);
	// };
}

// vr_mg3_test.qc:458
float MG3_T_DoorOpen (Str door)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_T_DoorOpen);
	float t1 = F (86274); // (read before written on a path: the VM's slot)
	float open, all;
	int d, t0;
	// float open = 0, all = 0;
	open = 0.0f;
	all = 0.0f;
	// entity d = find(world, targetname, door);
	d = bi::find (G->world, fld::targetname, door).ofs ();
	// while(d) { if(d.classname == "door") { all++; if(d.state == STATE_TOP || d.state == STATE_UP) open++; } d = find(d, targetname, door); }
	for (;;)
	{
		frame.loop ();
		if (!d)
			break;
		if (QCPP_SEQ (E (d)->classname, qstr::door))
		{
			all = all + 1.0f;
			t0 = QI (E (d)->state == G->cVR_OffHand);
			if (!t0)
			{
				t1 = E (d)->state == G->VR_ATT_DAGGER_;
			}
			if (QF (t0) || t1)
			{
				open = open + 1.0f;
			}
		}
		d = bi::find (Ent (d), fld::targetname, door).ofs ();
	}
	// if(!all) return -1;
	if (!QI (all))
	{
		return -1.0f;
	}
	// return open == all;
	return open == all;
}

// vr_mg3_test.qc:465
void MG3_T_HubLate (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_T_HubLate);
	float t1 = F (86274); // (read before written on a path: the VM's slot)
	float r1, r2, r3, r4, ex, t0;
	// VR_Test_Begin("mg3test");
	qc::VR_Test_Begin (qstr::mg3test);
	// float r1 = MG3_T_DoorOpen("rune_1"), r2 = MG3_T_DoorOpen("rune_2"), r3 = MG3_T_DoorOpen("rune_3"), r4 = MG3_T_DoorOpen("rune_4");
	r1 = qc::MG3_T_DoorOpen (qstr::rune_1);
	r2 = qc::MG3_T_DoorOpen (qstr::rune_2);
	r3 = qc::MG3_T_DoorOpen (qstr::rune_3);
	r4 = qc::MG3_T_DoorOpen (qstr::rune_4);
	// float ex = MG3_T_DoorOpen("exit");
	ex = qc::MG3_T_DoorOpen (qstr::exit);
	// dprint(sprintf("mg3test: hub with serverflags %g (%g runes): rune doors %g %g %g %g, exit %g\n", serverflags, MG3_RuneCount(), r1, r2, r3, r4, ex));
	F (OFS_RETURN) = qc::MG3_RuneCount ();
	bi::dprint (bi::sprintf (qstr::mg3test_hub_with_serverflags_g_g, G->serverflags, F (OFS_RETURN), r1, r2, r3, r4, ex));
	// VR_Test_Check(r1 == !!(serverflags & 1) && r2 == !!(serverflags & 2) && r3 == !!(serverflags & 4) && r4 == !!(serverflags & 8), "each rune's doors open with tha
	t0 = r1 == (!(!(float)((int)G->serverflags & (int)1.0f)));
	if (QI (t0))
	{
		t1 = r2 == (!(!(float)((int)G->serverflags & (int)2.0f)));
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		t1 = r3 == (!(!(float)((int)G->serverflags & (int)4.0f)));
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		t1 = r4 == (!(!(float)((int)G->serverflags & (int)8.0f)));
	}
	qc::VR_Test_Check (float (t0 && t1), qstr::each_rune_s_doors_open_with);
	// VR_Test_Check(ex == (MG3_RuneCount() == 4), "the exit opens with all four runes only");
	t0 = qc::MG3_RuneCount () == 4.0f;
	qc::VR_Test_Check (float (ex == t0), qstr::the_exit_opens_with_all_four);
	// VR_Test_VerdictPart("hub");
	qc::VR_Test_VerdictPart (qstr::hub);
	// remove(self);
	bi::remove (self);
	// };
}

// vr_mg3_test.qc:475
void MG3_T_Hub ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_T_Hub);
	int p, e;
	// entity p = VR_Player(); if(!p) return;
	p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	if (!p)
	{
		return;
	}
	// MG3_T_player = p;
	G->MG3_T_player = Ent (p);
	// MG_T_Fire("runecheck", p);
	qc::MG_T_Fire (qstr::runecheck, Ent (p));
	// entity e = spawn(); e.think = MG3_T_HubLate; e.nextthink = time + 6;
	e = bi::spawn ().ofs ();
	Ent (e).set (&qfields::think, G->MG3_T_HubLate);
	Ent (e).set (&qfields::nextthink, G->time + 6.0f);
	// };
}

// vr_mg3_test.qc:481
void MG3_T_RuneReport ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_T_RuneReport);
	float mon, items, inter, corpses, t0, t1;
	int e;
	// float mon = 0, items = 0, inter = 0, corpses = 0;
	mon = 0.0f;
	items = 0.0f;
	inter = 0.0f;
	corpses = 0.0f;
	// entity e = nextent(world);
	e = bi::nextent (G->world).ofs ();
	// while(e) {
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		// if(((e.flags & FL_MONSTER) && !e.vr_corpse_placed) || e.MG_deferred) mon++;
		t0 = (float)((int)E (e)->flags & (int)G->FL_MONSTER_);
		t1 = t0 != 0.0f;
		if (QI (t1))
		{
			t1 = !E (e)->vr_corpse_placed;
		}
		t0 = t0 && t1;
		if (t0 || E (e)->MG_deferred)
		{
			mon = mon + 1.0f;
			// else if(e.flags & FL_ITEM) items++;
		}
		else if ((float)((int)E (e)->flags & (int)G->QVR_VRBITS0_MAINHAND_RELOADING_) != 0.0f)
		{
			items = items + 1.0f;
		}
		// if(e.classname == "info_intermission") inter++;
		if (QCPP_SEQ (E (e)->classname, qstr::info_intermission))
		{
			inter = inter + 1.0f;
		}
		// if(e.classname == "misc_corpse" || e.vr_corpse_placed) corpses++; // (a placed body: vr_mg_corpses.qc)
		if (QCPP_SEQ (E (e)->classname, qstr::misc_corpse) || E (e)->vr_corpse_placed)
		{
			corpses = corpses + 1.0f;
		}
		// e = nextent(e);
		e = bi::nextent (Ent (e)).ofs ();
	}
	// }
	// dprint(sprintf("mg3test: %s with %g runes: %g monsters, %g items, %g intermission views, %g corpses (total_monsters %g)\n", mapname, MG3_RuneCount(), mon, items
	F (OFS_RETURN) = qc::MG3_RuneCount ();
	bi::dprint (
	    bi::sprintf (qstr::mg3test_s_with_g_runes_g, G->mapname, F (OFS_RETURN), mon, items, inter, corpses, G->total_monsters));
	// };
}

// vr_mg3_test.qc:499
float MG3_T_Named (Str tname)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_T_Named);
	float t0;
	// float(string tname) MG3_T_Named = { return !!find(world, targetname, tname); };
	t0 = QCPP_ENOT (bi::find (G->world, fld::targetname, tname).ofs ());
	return !t0;
}

// vr_mg3_test.qc:500
void MG3_T_Skill (Str msg)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_T_Skill);
	int t0 = I (86271); // (read before written on a path: the VM's slot)
	int b;
	// entity b = find(world, classname, "trigger_relay_setskill");
	b = bi::find (G->world, fld::classname, qstr::trigger_relay_setskill).ofs ();
	// while(b && b.message != msg) b = find(b, classname, "trigger_relay_setskill");
	for (;;)
	{
		frame.loop ();
		if (b)
		{
			t0 = QI (QCPP_SNE (E (b)->message, msg));
		}
		t0 = QI (QF (b) && QF (t0));
		if (!t0)
			break;
		b = bi::find (Ent (b), fld::classname, qstr::trigger_relay_setskill).ofs ();
	}
	// if(b) MG3_T_Use(b);
	if (b)
	{
		qc::MG3_T_Use (Ent (b));
	}
	// };
}

// vr_mg3_test.qc:505
void MG3_T_SkillButtons ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_T_SkillButtons);
	float t0, t1, t2;
	int p;
	// entity p = VR_Player(); if(!p) return;
	p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	if (!p)
	{
		return;
	}
	// MG3_T_player = p; VR_Test_Begin("mg3test");
	G->MG3_T_player = Ent (p);
	qc::VR_Test_Begin (qstr::mg3test);
	// MG3_T_Named("head"), MG3_T_Named("bn_button"), MG3_T_Named("buttons"), MG3_T_Named("ng")));
	t0 = qc::MG3_T_Named (qstr::head);
	t1 = qc::MG3_T_Named (qstr::bn_button);
	t2 = qc::MG3_T_Named (qstr::buttons);
	F (OFS_RETURN) = qc::MG3_T_Named (qstr::ng);
	bi::dprint (bi::sprintf (qstr::mg3test_hub_serverflags_g_head_g, G->serverflags, t0, t1, t2, F (OFS_RETURN)));
	// if(!find(world, classname, "trigger_relay_setskill")) { dprint("mg3test: no skill buttons here\n"); return; }
	t0 = bi::find (G->world, fld::classname, qstr::trigger_relay_setskill).bits ();
	if (!QI (t0))
	{
		bi::dprint (qstr::mg3test_no_skill_buttons_here_nl);
		return;
	}
	// cvar_set("vr_mg3_bn_discovered", "0");
	bi::cvar_set (qstr::vr_mg3_bn_discovered, qstr::n0);
	// MG3_T_Skill("4");
	qc::MG3_T_Skill (qstr::n4);
	// VR_Test_Check((serverflags & (MG3_SF_BN_ACTIVE | MG3_SF_BN_DISCOVERED)) == (MG3_SF_BN_ACTIVE | MG3_SF_BN_DISCOVERED) && cvar_hget(cvarh_skill) == 3 && cvar_hget
	t0 = (float)((int)G->serverflags & (int)192.0f) == 192.0f;
	if (QI (t0))
	{
		t1 = qbi::cvar_hget (G->cvarh_skill) == 3.0f;
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		t1 = qbi::cvar_hget (G->cvarh_vr_mg3_bn_discovered) == 1.0f;
	}
	qc::VR_Test_Check (float (t0 && t1), qstr::skill_4_bloody_nightmare_on_and);
	// MG3_T_Skill("1");
	qc::MG3_T_Skill (qstr::n1);
	// VR_Test_Check(!(serverflags & MG3_SF_BN_ACTIVE) && (serverflags & MG3_SF_BN_DISCOVERED) && cvar_hget(cvarh_skill) == 1, "skill 1: Bloody Nightmare off, skill 1"
	t1 = (float)((int)G->serverflags & (int)G->VR_HANDGUARD_MAIN_);
	t0 = (!(float)((int)G->serverflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_)) && t1;
	if (QI (t0))
	{
		t1 = qbi::cvar_hget (G->cvarh_skill) == 1.0f;
	}
	qc::VR_Test_Check (float (t0 && t1), qstr::skill_1_bloody_nightmare_off_skill);
	// MG3_T_Skill("4");
	qc::MG3_T_Skill (qstr::n4);
	// VR_Test_Check((serverflags & MG3_SF_BN_ACTIVE) && cvar_hget(cvarh_skill) == 3, "skill 4 again: on");
	t0 = (float)((int)G->serverflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_);
	t1 = t0 != 0.0f;
	if (QI (t1))
	{
		t1 = qbi::cvar_hget (G->cvarh_skill) == 3.0f;
	}
	qc::VR_Test_Check (float (t0 && t1), qstr::skill_4_again_on);
	// VR_Test_VerdictPart("skill");
	qc::VR_Test_VerdictPart (qstr::skill);
	// };
}

// vr_mg3_test.qc:520
void MG3_T_Holster (Ent p, float slot, float wid)
{
	const FnFrame frame (fnum::MG3_T_Holster);
	int wi, m;
	// entity wi = WeaponInst_Carried(wid, 1, 0);
	wi = qc::WeaponInst_Carried (wid, 1.0f, 0.0f).ofs ();
	// string m = WeaponIdToModel(wid, 0);
	m = qc::WeaponIdToModel (wid, 0.0f).id ();
	// if(slot == 0) { p.holsterweapon0 = wid; p.holsterweaponflags0 = 0; p.holsterweaponinst0 = wi; p.holsterweaponmodel0 = m; }
	if (slot == 0.0f)
	{
		p.set (&qfields::holsterweapon0, wid);
		p.set (&qfields::holsterweaponflags0, 0.0f);
		p.set (&qfields::holsterweaponinst0, Ent (wi));
		p.set (&qfields::holsterweaponmodel0, game::Str (m));
	}
	// if(slot == 1) { p.holsterweapon1 = wid; p.holsterweaponflags1 = 0; p.holsterweaponinst1 = wi; p.holsterweaponmodel1 = m; }
	if (slot == 1.0f)
	{
		p.set (&qfields::holsterweapon1, wid);
		p.set (&qfields::holsterweaponflags1, 0.0f);
		p.set (&qfields::holsterweaponinst1, Ent (wi));
		p.set (&qfields::holsterweaponmodel1, game::Str (m));
	}
	// if(slot == 2) { p.holsterweapon2 = wid; p.holsterweaponflags2 = 0; p.holsterweaponinst2 = wi; p.holsterweaponmodel2 = m; }
	if (slot == 2.0f)
	{
		p.set (&qfields::holsterweapon2, wid);
		p.set (&qfields::holsterweaponflags2, 0.0f);
		p.set (&qfields::holsterweaponinst2, Ent (wi));
		p.set (&qfields::holsterweaponmodel2, game::Str (m));
	}
	// if(slot == 3) { p.holsterweapon3 = wid; p.holsterweaponflags3 = 0; p.holsterweaponinst3 = wi; p.holsterweaponmodel3 = m; }
	if (slot == 3.0f)
	{
		p.set (&qfields::holsterweapon3, wid);
		p.set (&qfields::holsterweaponflags3, 0.0f);
		p.set (&qfields::holsterweaponinst3, Ent (wi));
		p.set (&qfields::holsterweaponmodel3, game::Str (m));
	}
	// if(slot == 4) { p.holsterweapon4 = wid; p.holsterweaponflags4 = 0; p.holsterweaponinst4 = wi; p.holsterweaponmodel4 = m; }
	if (slot == 4.0f)
	{
		p.set (&qfields::holsterweapon4, wid);
		p.set (&qfields::holsterweaponflags4, 0.0f);
		p.set (&qfields::holsterweaponinst4, Ent (wi));
		p.set (&qfields::holsterweaponmodel4, game::Str (m));
	}
	// if(slot == 5) { p.holsterweapon5 = wid; p.holsterweaponflags5 = 0; p.holsterweaponinst5 = wi; p.holsterweaponmodel5 = m; }
	if (slot == 5.0f)
	{
		p.set (&qfields::holsterweapon5, wid);
		p.set (&qfields::holsterweaponflags5, 0.0f);
		p.set (&qfields::holsterweaponinst5, Ent (wi));
		p.set (&qfields::holsterweaponmodel5, game::Str (m));
	}
	// };
}

// vr_mg3_test.qc:530
void MG3_T_SeedLoadout ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_T_SeedLoadout);
	int p;
	// entity p = VR_Player(); if(!p) return;
	p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	if (!p)
	{
		return;
	}
	// MG3_T_Holster(p, 0, WID_SUPER_SHOTGUN); MG3_T_Holster(p, 1, WID_LIGHTNING); MG3_T_Holster(p, 2, WID_FIST);
	qc::MG3_T_Holster (Ent (p), 0.0f, 5.0f);
	qc::MG3_T_Holster (Ent (p), 1.0f, 11.0f);
	qc::MG3_T_Holster (Ent (p), 2.0f, 0.0f);
	// MG3_T_Holster(p, 3, WID_SWORD); MG3_T_Holster(p, 4, WID_SHOTGUN); MG3_T_Holster(p, 5, WID_MJOLNIR);
	qc::MG3_T_Holster (Ent (p), 3.0f, 13.0f);
	qc::MG3_T_Holster (Ent (p), 4.0f, 4.0f);
	qc::MG3_T_Holster (Ent (p), 5.0f, 3.0f);
	// p.items = p.items | IT_ARMOR2; p.armortype = 0.6; p.armorvalue = 120;
	Ent (p).set (&qfields::items, (float)((int)E (p)->items | (int)G->QVR_VRBITS0_HANDSTRACKED_));
	Ent (p).set (&qfields::armortype, 0.600000024f);
	Ent (p).set (&qfields::armorvalue, 120.0f);
	// p.ammo_shells = 40; p.ammo_nails = 50; p.ammo_rockets = 10; p.ammo_cells = 30;
	Ent (p).set (&qfields::ammo_shells, 40.0f);
	Ent (p).set (&qfields::ammo_nails, 50.0f);
	Ent (p).set (&qfields::ammo_rockets, 10.0f);
	Ent (p).set (&qfields::ammo_cells, 30.0f);
	// dprint("mg3test: seeded holsters 5 11 0 13 4 3 (hands empty), yellow armour 120, ammo 40 50 10 30\n");
	bi::dprint (qstr::mg3test_seeded_holsters_5_11_0);
	// };
}

// vr_mg3_test.qc:538
void MG3_T_CheckLoadout ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_T_CheckLoadout);
	float t1 = F (86274); // (read before written on a path: the VM's slot)
	float ssg, ternary, t0;
	int p;
	// entity p = VR_Player(); if(!p) return;
	p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	if (!p)
	{
		return;
	}
	// VR_Test_Begin("mg3test");
	qc::VR_Test_Begin (qstr::mg3test);
	// dprint(sprintf("mg3test: loadout serverflags %g skill %g bloody %g: hands %g/%g holsters %g %g", serverflags, skill, MG3_bloody, p.weapon, p.weapon2, p.holsterw
	bi::dprint (bi::sprintf (qstr::mg3test_loadout_serverflags_g_skill_g,
	                         G->serverflags,
	                         G->skill,
	                         G->MG3_bloody,
	                         E (p)->weapon,
	                         E (p)->weapon2,
	                         E (p)->holsterweapon0,
	                         E (p)->holsterweapon1));
	// dprint(sprintf(" %g %g %g %g items %g armour %g", p.holsterweapon2, p.holsterweapon3, p.holsterweapon4, p.holsterweapon5, p.items, p.armorvalue));
	bi::dprint (bi::sprintf (qstr::g_g_g_g_items_g,
	                         E (p)->holsterweapon2,
	                         E (p)->holsterweapon3,
	                         E (p)->holsterweapon4,
	                         E (p)->holsterweapon5,
	                         E (p)->items,
	                         E (p)->armorvalue));
	// dprint(sprintf(" ammo %g %g %g %g\n", p.ammo_shells, p.ammo_nails, p.ammo_rockets, p.ammo_cells)); // (sprintf: 8 arguments at most)
	bi::dprint (
	    bi::sprintf (qstr::ammo_g_g_g_g_nl, E (p)->ammo_shells, E (p)->ammo_nails, E (p)->ammo_rockets, E (p)->ammo_cells));
	// if(!(serverflags & MG3_SF_BN_ACTIVE)) { dprint("mg3test: not a Bloody Nightmare game: nothing stripped\n"); return; }
	if (!QI ((float)((int)G->serverflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_)))
	{
		bi::dprint (qstr::mg3test_not_a_bloody_nightmare_game);
		return;
	}
	// float ssg = (MG3_bloody & MG3_BLOODY_SSG) ? WID_SUPER_SHOTGUN : WID_FIST;
	if ((float)((int)G->MG3_bloody & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		ternary = 5.0f;
	}
	else
	{
		ternary = 0.0f;
	}
	ssg = ternary;
	// VR_Test_Check(p.holsterweapon0 == ssg && p.holsterweapon1 == WID_FIST && p.holsterweapon2 == WID_AXE && p.holsterweapon3 == WID_FIST
	t0 = E (p)->holsterweapon0 == ssg;
	if (QI (t0))
	{
		t1 = E (p)->holsterweapon1 == 0.0f;
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		t1 = E (p)->holsterweapon2 == 2.0f;
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		t1 = E (p)->holsterweapon3 == 0.0f;
	}
	t0 = t0 && t1;
	// && p.holsterweapon4 == WID_SHOTGUN && p.holsterweapon5 == WID_MJOLNIR, "holsters: guns and sword gone, the axe back in its holster, shotgun and Super Axe kept")
	if (QI (t0))
	{
		t1 = E (p)->holsterweapon4 == 4.0f;
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		t1 = E (p)->holsterweapon5 == 3.0f;
	}
	qc::VR_Test_Check (float (t0 && t1), qstr::holsters_guns_and_sword_gone_the);
	// VR_Test_Check((p.items & IT_ARMOR2) && p.armorvalue == 120 && p.ammo_nails == 50 && p.ammo_rockets == 10, "armour and ammunition kept");
	t0 = (float)((int)E (p)->items & (int)G->QVR_VRBITS0_HANDSTRACKED_);
	t1 = t0 != 0.0f;
	if (QI (t1))
	{
		t1 = E (p)->armorvalue == 120.0f;
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		t1 = E (p)->ammo_nails == 50.0f;
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		t1 = E (p)->ammo_rockets == 10.0f;
	}
	qc::VR_Test_Check (float (t0 && t1), qstr::armour_and_ammunition_kept);
	// VR_Test_VerdictPart("strip");
	qc::VR_Test_VerdictPart (qstr::strip);
	// };
}

// vr_mg3_test.qc:551
void MG3_T_BNDamage ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_T_BNDamage);
	float t0 = F (86271); // (read before written on a path: the VM's slot)
	float mh, dealt, taken, bn, ternary, ternary_77506, t1;
	int p, m;
	// entity p = VR_Player(); if(!p) return;
	p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	if (!p)
	{
		return;
	}
	// VR_Test_Begin("mg3test");
	qc::VR_Test_Begin (qstr::mg3test);
	// entity m = nextent(world);
	m = bi::nextent (G->world).ofs ();
	// while(m && !((m.flags & FL_MONSTER) && m.health > 100 && m.takedamage)) m = nextent(m);
	for (;;)
	{
		frame.loop ();
		if (m)
		{
			t0 = (float)((int)E (m)->flags & (int)G->FL_MONSTER_);
			t1 = t0 != 0.0f;
			if (QI (t1))
			{
				t1 = E (m)->health > 100.0f;
			}
			t0 = t0 && t1;
			t0 = !(t0 && E (m)->takedamage);
		}
		t0 = QF (m) && t0;
		if (!QI (t0))
			break;
		m = bi::nextent (Ent (m)).ofs ();
	}
	// if(!m) { dprint("mg3test: no monster for the damage check\n"); return; }
	if (!m)
	{
		bi::dprint (qstr::mg3test_no_monster_for_the_damage);
		return;
	}
	// float mh = m.health; T_Damage(m, p, p, 50); float dealt = mh - m.health;
	mh = E (m)->health;
	qc::T_Damage (Ent (m), Ent (p), Ent (p), 50.0f);
	dealt = mh - E (m)->health;
	// p.flags = p.flags - (p.flags & FL_GODMODE); p.health = 100; p.armorvalue = 0; p.armortype = 0;
	t0 = E (p)->flags - (float)((int)E (p)->flags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_);
	t1 = QF (QCPP_ADDRESS (p, fld::flags, 350533));
	QCPP_STOREP (QI (t1), QI (t0));
	Ent (p).set (&qfields::health, 100.0f);
	Ent (p).set (&qfields::armorvalue, 0.0f);
	Ent (p).set (&qfields::armortype, 0.0f);
	// T_Damage(p, m, m, 10); float taken = 100 - p.health;
	qc::T_Damage (Ent (p), Ent (m), Ent (m), 10.0f);
	taken = 100.0f - E (p)->health;
	// p.health = 100;
	Ent (p).set (&qfields::health, 100.0f);
	// float bn = !!(serverflags & MG3_SF_BN_ACTIVE);
	bn = !(!(float)((int)G->serverflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_));
	// dprint(sprintf("mg3test: Bloody Nightmare %g: 50 on a %s deals %g; 10 from it takes %g\n", bn, m.classname, dealt, taken));
	bi::dprint (bi::sprintf (qstr::mg3test_bloody_nightmare_g_50_on, bn, E (m)->classname.bits (), dealt, taken));
	// VR_Test_Check(dealt == (bn ? 40 : 50) && taken == (bn ? 12 : 10), "Bloody Nightmare: 80% dealt, 120% taken (else 100%)");
	if (bn != 0.0f)
	{
		ternary = 40.0f;
	}
	else
	{
		ternary = 50.0f;
	}
	t0 = dealt == ternary;
	if (QI (t0))
	{
		if (bn != 0.0f)
		{
			ternary_77506 = 12.0f;
		}
		else
		{
			ternary_77506 = 10.0f;
		}
		t1 = taken == ternary_77506;
	}
	qc::VR_Test_Check (float (t0 && t1), qstr::bloody_nightmare_80_dealt_120_taken);
	// VR_Test_VerdictPart("damage");
	qc::VR_Test_VerdictPart (qstr::damage);
	// };
}

// vr_mg3_test.qc:574
void MG3_T_RouteReport ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_T_RouteReport);
	float t0, t1, t2, t3;
	int p;
	// entity p = VR_Player(); if(!p) return;
	p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	if (!p)
	{
		return;
	}
	// dprint(sprintf("mg3route: report map %s skill %g serverflags %g runes %g intermission %g\n", mapname, skill, serverflags, MG3_RuneCount(), intermission_running)
	F (OFS_RETURN) = qc::MG3_RuneCount ();
	bi::dprint (
	    bi::sprintf (qstr::mg3route_report_map_s_skill_g, G->mapname, G->skill, G->serverflags, F (OFS_RETURN), G->intermission_running));
	// p.armorvalue, p.ammo_shells, p.ammo_nails, p.ammo_rockets, p.ammo_cells));
	bi::dprint (bi::sprintf (qstr::mg3route_player_health_g_max_g,
	                         E (p)->health,
	                         E (p)->max_health,
	                         E (p)->armorvalue,
	                         E (p)->ammo_shells,
	                         E (p)->ammo_nails,
	                         E (p)->ammo_rockets,
	                         E (p)->ammo_cells));
	// MG3_upgrade_rockets, MG3_upgrade_cells, MG3_bloody));
	bi::dprint (bi::sprintf (qstr::mg3route_masks_g_g_g_g,
	                         G->MG3_upgrade_health,
	                         G->MG3_upgrade_shells,
	                         G->MG3_upgrade_nails,
	                         G->MG3_upgrade_rockets,
	                         G->MG3_upgrade_cells,
	                         G->MG3_bloody));
	// dprint(sprintf(" caps %g %g %g %g %g\n", VR_MaxHealth(p), VR_MaxAmmo(p, AID_SHELLS), VR_MaxAmmo(p, AID_NAILS), VR_MaxAmmo(p, AID_ROCKETS), VR_MaxAmmo(p, AID_CEL
	t0 = qc::VR_MaxHealth (Ent (p));
	t1 = qc::VR_MaxAmmo (Ent (p), G->TRUE_);
	t2 = qc::VR_MaxAmmo (Ent (p), G->VR_ATT_DAGGER_);
	t3 = qc::VR_MaxAmmo (Ent (p), G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	bi::dprint (
	    bi::sprintf (qstr::caps_g_g_g_g_g, t0, t1, t2, t3, qc::VR_MaxAmmo (Ent (p), G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)));
	// dprint(sprintf("mg3route: hands %g/%g clips %g/%g ids %g/%g\n", p.weapon, p.weapon2, p.weaponinst.wi_clip, p.weaponinst2.wi_clip,
	// p.weaponinst.wi_uid, p.weaponinst2.wi_uid));
	bi::dprint (bi::sprintf (qstr::mg3route_hands_g_g_clips_g,
	                         E (p)->weapon,
	                         E (p)->weapon2,
	                         E (E (p)->weaponinst)->wi_clip,
	                         E (E (p)->weaponinst2)->wi_clip,
	                         E (E (p)->weaponinst)->wi_uid,
	                         E (E (p)->weaponinst2)->wi_uid));
	// p.holsterweapon4, p.holsterweapon5));
	bi::dprint (bi::sprintf (qstr::mg3route_holsters_g_g_g_g,
	                         E (p)->holsterweapon0,
	                         E (p)->holsterweapon1,
	                         E (p)->holsterweapon2,
	                         E (p)->holsterweapon3,
	                         E (p)->holsterweapon4,
	                         E (p)->holsterweapon5));
	// dprint(sprintf(" clips %g %g %g %g %g %g", p.holsterweaponinst0.wi_clip, p.holsterweaponinst1.wi_clip, p.holsterweaponinst2.wi_clip,
	// p.holsterweaponinst3.wi_clip, p.holsterweaponinst4.wi_clip, p.holsterweaponinst5.wi_clip));
	bi::dprint (bi::sprintf (qstr::clips_g_g_g_g_g,
	                         E (E (p)->holsterweaponinst0)->wi_clip,
	                         E (E (p)->holsterweaponinst1)->wi_clip,
	                         E (E (p)->holsterweaponinst2)->wi_clip,
	                         E (E (p)->holsterweaponinst3)->wi_clip,
	                         E (E (p)->holsterweaponinst4)->wi_clip,
	                         E (E (p)->holsterweaponinst5)->wi_clip));
	// dprint(sprintf(" ids %g %g %g %g %g %g\n", p.holsterweaponinst0.wi_uid, p.holsterweaponinst1.wi_uid, p.holsterweaponinst2.wi_uid,
	// p.holsterweaponinst3.wi_uid, p.holsterweaponinst4.wi_uid, p.holsterweaponinst5.wi_uid));
	bi::dprint (bi::sprintf (qstr::ids_g_g_g_g_g,
	                         E (E (p)->holsterweaponinst0)->wi_uid,
	                         E (E (p)->holsterweaponinst1)->wi_uid,
	                         E (E (p)->holsterweaponinst2)->wi_uid,
	                         E (E (p)->holsterweaponinst3)->wi_uid,
	                         E (E (p)->holsterweaponinst4)->wi_uid,
	                         E (E (p)->holsterweaponinst5)->wi_uid));
	// };
}

// vr_mg3_test.qc:591
Str MG3_T_RouteMap (float i)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_T_RouteMap);
	// if(i == 1) return "start"; if(i == 2) return "map1"; if(i == 3) return "map2"; if(i == 4) return "map2b";
	if (i == 1.0f)
	{
		return qstr::start;
	}
	if (i == 2.0f)
	{
		return qstr::map1;
	}
	if (i == 3.0f)
	{
		return qstr::map2;
	}
	if (i == 4.0f)
	{
		return qstr::map2b;
	}
	// if(i == 5) return "map3"; if(i == 6) return "map4"; if(i == 7) return "map5"; if(i == 8) return "map6";
	if (i == 5.0f)
	{
		return qstr::map3;
	}
	if (i == 6.0f)
	{
		return qstr::map4;
	}
	if (i == 7.0f)
	{
		return qstr::map5;
	}
	if (i == 8.0f)
	{
		return qstr::map6;
	}
	// if(i == 9) return "map7"; if(i == 10) return "map8"; if(i == 11) return "hub"; if(i == 12) return "secret1";
	if (i == 9.0f)
	{
		return qstr::map7;
	}
	if (i == 10.0f)
	{
		return qstr::map8;
	}
	if (i == 11.0f)
	{
		return qstr::hub;
	}
	if (i == 12.0f)
	{
		return qstr::secret1;
	}
	// if(i == 13) return "secret2"; if(i == 14) return "secret3"; if(i == 15) return "secret4"; if(i == 16) return "secret5";
	if (i == 13.0f)
	{
		return qstr::secret2;
	}
	if (i == 14.0f)
	{
		return qstr::secret3;
	}
	if (i == 15.0f)
	{
		return qstr::secret4;
	}
	if (i == 16.0f)
	{
		return qstr::secret5;
	}
	// if(i == 17) return "secret6"; if(i == 18) return "boss"; if(i == 19) return "boss2";
	if (i == 17.0f)
	{
		return qstr::secret6;
	}
	if (i == 18.0f)
	{
		return qstr::boss;
	}
	if (i == 19.0f)
	{
		return qstr::boss2;
	}
	// return "";
	return qstr::empty;
}

// vr_mg3_test.qc:599
void MG3_T_RouteWalk (float m, float nth)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_T_RouteWalk);
	float t0;
	int p, dest, cl_;
	// entity p = VR_Player(); if(!p) return;
	p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	if (!p)
	{
		return;
	}
	// string dest = MG3_T_RouteMap(m);
	dest = qc::MG3_T_RouteMap (m).id ();
	// entity cl = find(world, classname, "trigger_changelevel");
	cl_ = bi::find (G->world, fld::classname, qstr::trigger_changelevel).ofs ();
	// if(strlen(dest)) {
	t0 = bi::strlen (Str (dest)) != 0.0f;
	if (QI (t0))
	{
		// while(cl && cl.map != dest) cl = find(cl, classname, "trigger_changelevel");
		for (;;)
		{
			frame.loop ();
			if (cl_)
			{
				t0 = QCPP_SNE (E (cl_)->map, dest);
			}
			t0 = QF (cl_) && t0;
			if (!QI (t0))
				break;
			cl_ = bi::find (Ent (cl_), fld::classname, qstr::trigger_changelevel).ofs ();
		}
		// if(cl && nth >= 1) { cl = find(cl, classname, "trigger_changelevel"); while(cl && cl.map != dest) cl = find(cl, classname, "trigger_changelevel"); }
		t0 = QF (cl_) && (nth >= 1.0f);
		if (QI (t0))
		{
			cl_ = bi::find (Ent (cl_), fld::classname, qstr::trigger_changelevel).ofs ();
			for (;;)
			{
				frame.loop ();
				if (cl_)
				{
					t0 = QCPP_SNE (E (cl_)->map, dest);
				}
				t0 = QF (cl_) && t0;
				if (!QI (t0))
					break;
				cl_ = bi::find (Ent (cl_), fld::classname, qstr::trigger_changelevel).ofs ();
			}
		}
		// if(!cl) { dprint(sprintf("mg3route: walk %s no exit to %s\n", mapname, dest)); return; }
	}
	if (!cl_)
	{
		bi::dprint (bi::sprintf (qstr::mg3route_walk_s_no_exit_to, G->mapname, dest));
		return;
	}
	// setorigin(p, MG1_H_SpotIn(cl, p));
	bi::setorigin (Ent (p), qc::MG1_H_SpotIn (Ent (cl_), Ent (p)));
	// if(!MG1_H_spotfound) p.movetype = MOVETYPE_NOCLIP;
	if (!QI (G->MG1_H_spotfound))
	{
		Ent (p).set (&qfields::movetype, G->FL_CLIENT_);
	}
	// p.velocity = '0 0 0';
	Ent (p).set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	// dprint(sprintf("mg3route: walk %s -> %s fits %g\n", mapname, cl.map, MG1_H_spotfound));
	bi::dprint (bi::sprintf (qstr::mg3route_walk_s_s_fits_g, G->mapname, E (cl_)->map.bits (), G->MG1_H_spotfound));
	// MG1_H_Presser();
	qc::MG1_H_Presser ();
	// };
}

// vr_mg3_test.qc:616
void MG3_T_RouteFrame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_T_RouteFrame);
	float request, t0, t1;
	int p, b, pr;
	// float request = cvar_hget(cvarh_vr_mg3_test);
	request = qbi::cvar_hget (G->cvarh_vr_mg3_test);
	// entity p = VR_Player();
	p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	// if(request >= 100 && request < 140) MG3_T_RouteWalk(floor((request - 100) / 2), (request - 100) & 1);
	if ((request >= 100.0f) && (request < 140.0f))
	{
		qc::MG3_T_RouteWalk (qbi::floor ((request - 100.0f) / 2.0f), (float)((int)(request - 100.0f) & (int)1.0f));
		// };
		return;
	}
	// else if(request == 31) MG3_T_RouteReport();
	if (request == 31.0f)
	{
		qc::MG3_T_RouteReport ();
		// };
		return;
	}
	// else if(request == 32) {
	if (request == 32.0f)
	{
		// MG1_H_Route(20); // (vr_mg_hub_test.qc: hands' magazines 3/7, holsters' 1..6, health 73, shells 42)
		qc::MG1_H_Route (20.0f);
		// MG3_SetUpgradeMask(MG3_UPGRADE_HEALTH, 5); MG3_SetUpgradeMask(AID_SHELLS, 2); MG3_SetUpgradeMask(AID_NAILS, 8192);
		qc::MG3_SetUpgradeMask (G->cVR_OffHand, 5.0f);
		qc::MG3_SetUpgradeMask (G->TRUE_, 2.0f);
		qc::MG3_SetUpgradeMask (G->VR_ATT_DAGGER_, 8192.0f);
		// MG3_SetUpgradeMask(AID_ROCKETS, 16384); MG3_SetUpgradeMask(AID_CELLS, 1);
		qc::MG3_SetUpgradeMask (G->QVR_HS_LEFT_SHOULDER_HOLSTER_, 16384.0f);
		qc::MG3_SetUpgradeMask (G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, 1.0f);
		// if(p) p.max_health = VR_MaxHealth(p);
		if (p)
		{
			Ent (p).set (&qfields::max_health, qc::VR_MaxHealth (Ent (p)));
		}
		// dprint("mg3route: seeded equipment and masks 5 2 8192 16384 1\n");
		bi::dprint (qstr::mg3route_seeded_equipment_and_masks_5);
		// };
		return;
	}
	// else if(request >= 40 && request <= 43) {
	t0 = (request >= 40.0f) && (request <= 43.0f);
	if (QI (t0))
	{
		// entity b = find(world, classname, "trigger_setskill");
		b = bi::find (G->world, fld::classname, qstr::trigger_setskill).ofs ();
		// while(b && stof(b.message) != request - 40) b = find(b, classname, "trigger_setskill");
		for (;;)
		{
			frame.loop ();
			if (b)
			{
				t0 = bi::stof (E (b)->message) != (request - 40.0f);
			}
			t0 = QF (b) && t0;
			if (!QI (t0))
				break;
			b = bi::find (Ent (b), fld::classname, qstr::trigger_setskill).ofs ();
		}
		// if(b && p) { MG3_T_player = p; MG3_T_Touch(b); }
		if (QF (b) && QF (p))
		{
			G->MG3_T_player = Ent (p);
			qc::MG3_T_Touch (Ent (b));
		}
		// dprint(sprintf("mg3route: skill brush %g found %g: skill cvar %g\n", request - 40, !!b, cvar_hget(cvarh_skill)));
		t0 = request - 40.0f;
		t1 = !QCPP_ENOT (b);
		bi::dprint (bi::sprintf (qstr::mg3route_skill_brush_g_found_g, t0, t1, qbi::cvar_hget (G->cvarh_skill)));
		// };
		return;
	}
	// else if(request == 35 && p) {
	if ((request == 35.0f) && QF (p))
	{
		// p.flags = p.flags - (p.flags & FL_GODMODE);
		t0 = E (p)->flags - (float)((int)E (p)->flags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_);
		Ent (p).set (&qfields::flags, t0);
		// T_Damage(p, world, world, p.health + 1000);
		qc::T_Damage (Ent (p), G->world, G->world, E (p)->health + 1000.0f);
		// dprint(sprintf("mg3route: died health %g deadflag %g\n", p.health, p.deadflag));
		bi::dprint (bi::sprintf (qstr::mg3route_died_health_g_deadflag_g, E (p)->health, E (p)->deadflag));
		// MG1_H_Presser();
		qc::MG1_H_Presser ();
		// };
		return;
	}
	// else if(request == 36) { serverflags = serverflags | MG3_SF_RUNES; dprint(sprintf("mg3route: four runes given: serverflags %g\n", serverflags)); }
	if (request == 36.0f)
	{
		G->serverflags = (float)((int)G->serverflags | (int)G->VR_GRAB_AMMO_POUCH_);
		bi::dprint (bi::sprintf (qstr::mg3route_four_runes_given_serverflags_g, G->serverflags));
		// };
		return;
	}
	// else if(request == 37) MG1_H_Presser();
	if (request == 37.0f)
	{
		qc::MG1_H_Presser ();
		// };
		return;
	}
	// else if(request == 38) { MG1_H_Presser(); entity pr = find(world, classname, "mghub_presser"); if(pr) pr.cnt = 1; }
	if (request == 38.0f)
	{
		qc::MG1_H_Presser ();
		pr = bi::find (G->world, fld::classname, qstr::mghub_presser).ofs ();
		if (pr)
		{
			Ent (pr).set (&qfields::cnt, 1.0f);
		}
		// };
	}
}

// vr_mg3_test.qc:648
void MG3_T_PressButton (float k)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_T_PressButton);
	float n;
	int t1 = I (86274); // (read before written on a path: the VM's slot)
	int p, b, t0;
	// entity p = VR_Player();
	p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	// entity b = nextent(world);
	b = bi::nextent (G->world).ofs ();
	// float n = 0;
	n = 0.0f;
	// while(b) {
	for (;;)
	{
		frame.loop ();
		if (!b)
			break;
		// if(b.classname == "func_button" || b.classname == "func_axe_button") { if(n == k) break; n = n + 1; }
		t0 = QI (QCPP_SEQ (E (b)->classname, qstr::func_button));
		if (!t0)
		{
			t1 = QI (QCPP_SEQ (E (b)->classname, qstr::func_axe_button));
		}
		if (QF (t0) || QF (t1))
		{
			if (n == k)
			{
				break;
			}
			n = n + 1.0f;
		}
		// b = nextent(b);
		b = bi::nextent (Ent (b)).ofs ();
	}
	// }
	// if(!b || !p) { dprint(sprintf("mg3btn: no button %g (%g buttons)\n", k, n)); return; }
	if (QCPP_ENOT (b) || QCPP_ENOT (p))
	{
		bi::dprint (bi::sprintf (qstr::mg3btn_no_button_g_g_buttons, k, n));
		return;
	}
	// b.target, b.killtarget, b.health));
	bi::dprint (bi::sprintf (qstr::mg3btn_press_g_s_s_target,
	                         k,
	                         E (b)->classname.bits (),
	                         E (b)->model.bits (),
	                         E (b)->target.bits (),
	                         E (b)->killtarget.bits (),
	                         E (b)->health));
	// MG3_T_player = p;
	G->MG3_T_player = Ent (p);
	// if(b.health > 0) T_Damage(b, p, p, b.health + 1);
	if (E (b)->health > 0.0f)
	{
		qc::T_Damage (Ent (b), Ent (p), Ent (p), E (b)->health + 1.0f);
		// };
		return;
	}
	// else MG3_T_Touch(b);
	qc::MG3_T_Touch (Ent (b));
	// };
}

// vr_mg3_test.qc:668
void MG3_T_KillMonster (float k)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_T_KillMonster);
	float n, t0;
	int p, m, bomb;
	glm::vec3 kmid;
	// entity p = VR_Player();
	p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	// entity m = nextent(world);
	m = bi::nextent (G->world).ofs ();
	// float n = 0;
	n = 0.0f;
	// while(m) {
	for (;;)
	{
		frame.loop ();
		if (!m)
			break;
		// if(substring(m.classname, 0, 8) == "monster_") { if(n == k) break; n = n + 1; }
		t0 = QCPP_SEQ (bi::substring (E (m)->classname, 0.0f, 8.0f).id (), qstr::monster);
		if (QI (t0))
		{
			if (n == k)
			{
				break;
			}
			n = n + 1.0f;
		}
		// m = nextent(m);
		m = bi::nextent (Ent (m)).ofs ();
	}
	// }
	// if(!m || !p) { dprint(sprintf("mg3kill: no monster %g (%g monsters)\n", k, n)); return; }
	if (QCPP_ENOT (m) || QCPP_ENOT (p))
	{
		bi::dprint (bi::sprintf (qstr::mg3kill_no_monster_g_g_monsters, k, n));
		return;
	}
	// dprint(sprintf("mg3kill: kill %g %s target %s health %g\n", k, m.classname, m.target, m.health));
	bi::dprint (
	    bi::sprintf (qstr::mg3kill_kill_g_s_target_s, k, E (m)->classname.bits (), E (m)->target.bits (), E (m)->health));
	// if(m.health <= 0) return;
	if (E (m)->health <= 0.0f)
	{
		return;
	}
	// vector kmid = (m.absmin + m.absmax) * 0.5;
	kmid = (E (m)->absmin + E (m)->absmax) * 0.5f;
	// entity bomb = spawn();
	bomb = bi::spawn ().ofs ();
	// setorigin(bomb, kmid);
	bi::setorigin (Ent (bomb), kmid);
	// bomb.owner = p;
	Ent (bomb).set (&qfields::owner, Ent (p));
	// T_RadiusDamage(bomb, p, 160 + m.health * 2, world);
	qc::T_RadiusDamage (Ent (bomb), Ent (p), 160.0f + (E (m)->health * 2.0f), G->world);
	// remove(bomb);
	bi::remove (Ent (bomb));
	// traceline(p.origin, kmid, TRUE, p);
	bi::traceline (E (p)->origin, kmid, G->TRUE_, Ent (p));
	// dprint(sprintf("mg3kill: killed %g health %g trace %g\n", k, m.health, trace_fraction));
	bi::dprint (bi::sprintf (qstr::mg3kill_killed_g_health_g_trace, k, E (m)->health, G->trace_fraction));
	// };
}

// vr_mg3_test.qc:692
void MG3_T_RuneState ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_T_RuneState);
	int t1 = I (86274); // (read before written on a path: the VM's slot)
	int e, ternary, ternary_77501, t0;
	// entity e = VR_Player();
	e = bi::find (G->world, fld::classname, qstr::player).ofs ();
	// if(e) dprint(sprintf("mg3rune: player at %v\n", e.origin));
	if (e)
	{
		bi::dprint (bi::sprintf (qstr::mg3rune_player_at_v_nl, E (e)->origin));
	}
	// e = find(world, classname, "item_sigil");
	e = bi::find (G->world, fld::classname, qstr::item_sigil).ofs ();
	// while(e) {
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		// e.model != string_null ? "there" : "hidden", e.solid, e.modelindex));
		if (QI (QCPP_SNE (E (e)->model, G->string_null)))
		{
			ternary = qstr::there.id ();
		}
		else
		{
			ternary = qstr::hidden.id ();
		}
		bi::dprint (
		    bi::sprintf (qstr::mg3rune_sigil_s_s_solid_g, E (e)->targetname.bits (), ternary, E (e)->solid, E (e)->modelindex));
		// e = find(e, classname, "item_sigil");
		e = bi::find (Ent (e), fld::classname, qstr::item_sigil).ofs ();
	}
	// }
	// e = nextent(world);
	e = bi::nextent (G->world).ofs ();
	// while(e) {
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		// if((e.classname == "trigger_once" || e.classname == "trigger_multiple") && e.targetname != string_null)
		t0 = QI (QCPP_SEQ (E (e)->classname, qstr::trigger_once));
		if (!t0)
		{
			t1 = QI (QCPP_SEQ (E (e)->classname, qstr::trigger_multiple));
		}
		t0 = QI (QF (t0) || QF (t1));
		if (t0)
		{
			t1 = QI (QCPP_SNE (E (e)->targetname, G->string_null));
		}
		if (QF (t0) && QF (t1))
		{
			// dprint(sprintf("mg3rune: trigger %s %s\n", e.targetname, e.use == trigger_multiple ? "waiting" : "armed"));
			if (E (e)->use == G->trigger_multiple)
			{
				ternary_77501 = qstr::waiting.id ();
			}
			else
			{
				ternary_77501 = qstr::armed.id ();
			}
			bi::dprint (bi::sprintf (qstr::mg3rune_trigger_s_s_nl, E (e)->targetname.bits (), ternary_77501));
		}
		// e = nextent(e);
		e = bi::nextent (Ent (e)).ofs ();
	}
	// }
	// };
}

// vr_mg3_test.qc:708
void MG3_T_Sacrifices ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_T_Sacrifices);
	float n;
	int e, nx, os, oa;
	// float n = 0;
	n = 0.0f;
	// entity e = find(world, classname, "misc_sacrifice");
	e = bi::find (G->world, fld::classname, qstr::misc_sacrifice).ofs ();
	// while(e) {
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		// entity nx = find(e, classname, "misc_sacrifice");
		nx = bi::find (Ent (e), fld::classname, qstr::misc_sacrifice).ofs ();
		// if(e.targetname != "rune_sacrifice") {
		if (QI (QCPP_SNE (E (e)->targetname, qstr::rune_sacrifice)))
		{
			// entity os = self, oa = activator;
			os = G->self.ofs ();
			oa = G->activator.ofs ();
			// self = e; activator = MG3_T_player; e.use();
			G->self = Ent (e);
			G->activator = G->MG3_T_player;
			QCALLD (E (e)->use);
			// self = os; activator = oa;
			G->self = Ent (os);
			G->activator = Ent (oa);
			// n = n + 1;
			n = n + 1.0f;
		}
		// e = nx;
		e = nx;
	}
	// }
	// dprint(sprintf("mg3rune: %g sacrifices made\n", n));
	bi::dprint (bi::sprintf (qstr::mg3rune_g_sacrifices_made_nl, n));
	// };
}

// vr_mg3_test.qc:723
void MG3_TestFrame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_TestFrame);
	float request, t0;
	int ros, roo, roa, os, oo, oa, oldself, oldother, oldact, cl_, pl, cl2, pl2, ip;
	bool t1;
	// float request = cvar_hget(cvarh_vr_mg3_test); if(!request) return;
	request = qbi::cvar_hget (G->cvarh_vr_mg3_test);
	if (!QI (request))
	{
		return;
	}
	// if(((request >= 31 && request <= 38) || (request >= 40 && request <= 43) || (request >= 100 && request < 140)) && MG3_Campaign()) {
	t1 = request <= 38.0f;
	t0 = (request >= 31.0f) && t1;
	if (!QI (t0))
	{
		t1 = (request >= 40.0f) && (request <= 43.0f);
	}
	t0 = t0 || t1;
	if (!QI (t0))
	{
		t1 = (request >= 100.0f) && (request < 140.0f);
	}
	if ((t0 || t1) && qc::MG3_Campaign ())
	{
		// entity ros = self, roo = other, roa = activator;
		ros = G->self.ofs ();
		roo = G->other.ofs ();
		roa = G->activator.ofs ();
		// MG3_T_RouteFrame();
		qc::MG3_T_RouteFrame ();
		// self = ros; other = roo; activator = roa;
		G->self = Ent (ros);
		G->other = Ent (roo);
		G->activator = Ent (roa);
		// cvar_set("vr_mg3_test", "0");
		bi::cvar_set (qstr::vr_mg3_test, qstr::n0);
		// return;
		return;
	}
	// cvar_set("vr_mg3_test", "0");
	bi::cvar_set (qstr::vr_mg3_test, qstr::n0);
	// if(request == 4 || request == 6 || request == 7) { // any campaign
	t0 = (request == 4.0f) || (request == 6.0f);
	if (t0 || (request == 7.0f))
	{
		// entity os = self, oo = other, oa = activator;
		os = G->self.ofs ();
		oo = G->other.ofs ();
		oa = G->activator.ofs ();
		// if(request == 4) MG3_T_Caps(); else if(request == 6) MG3_T_Triggers(); else MG3_T_Repeaters();
		if (request == 4.0f)
		{
			qc::MG3_T_Caps ();
		}
		else if (request == 6.0f)
		{
			qc::MG3_T_Triggers ();
		}
		else
		{
			qc::MG3_T_Repeaters ();
			// self = os; other = oo; activator = oa; return;
		}
		G->self = Ent (os);
		G->other = Ent (oo);
		G->activator = Ent (oa);
		return;
	}
	// if(!MG3_Campaign()) { dprint("mg3test: Dawn of the Machine campaign required (Official Campaigns, or vr_campaign_native mg3)\n"); return; }
	t0 = qc::MG3_Campaign ();
	if (!QI (t0))
	{
		bi::dprint (qstr::mg3test_dawn_of_the_machine_campaign);
		return;
	}
	// entity oldself = self, oldother = other, oldact = activator;
	oldself = G->self.ofs ();
	oldother = G->other.ofs ();
	oldact = G->activator.ofs ();
	// if(request == 1) MG3_T_Report();
	if (request == 1.0f)
	{
		qc::MG3_T_Report ();
		// else if(request == 2) { // seed every slot with a distinct mask (map1, map3, map2b, secret6 bits...)
	}
	else if (request == 2.0f)
	{
		// MG3_SetUpgradeMask(MG3_UPGRADE_HEALTH, 5); MG3_SetUpgradeMask(AID_SHELLS, 2); MG3_SetUpgradeMask(AID_NAILS, 8192);
		qc::MG3_SetUpgradeMask (G->cVR_OffHand, 5.0f);
		qc::MG3_SetUpgradeMask (G->TRUE_, 2.0f);
		qc::MG3_SetUpgradeMask (G->VR_ATT_DAGGER_, 8192.0f);
		// MG3_SetUpgradeMask(AID_ROCKETS, 16384); MG3_SetUpgradeMask(AID_CELLS, 1); MG3_SetBloodyBits(MG3_BLOODY_SG | MG3_BLOODY_SSG);
		qc::MG3_SetUpgradeMask (G->QVR_HS_LEFT_SHOULDER_HOLSTER_, 16384.0f);
		qc::MG3_SetUpgradeMask (G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, 1.0f);
		qc::MG3_SetBloodyBits (3.0f);
		// dprint("mg3test: seeded masks 5 2 8192 16384 1 bloody 3\n"); MG3_T_Report();
		bi::dprint (qstr::mg3test_seeded_masks_5_2_8192);
		qc::MG3_T_Report ();
		// else if(request == 3) { // one more health bit this level (a death's restart takes it back: the level-start masks)
	}
	else if (request == 3.0f)
	{
		// MG3_SetUpgradeMask(MG3_UPGRADE_HEALTH, MG3_UpgradeMask(MG3_UPGRADE_HEALTH) | 64);
		t0 = (float)((int)qc::MG3_UpgradeMask (G->cVR_OffHand) | (int)64.0f);
		qc::MG3_SetUpgradeMask (G->cVR_OffHand, t0);
		// dprint("mg3test: added health bit 64\n"); MG3_T_Report();
		bi::dprint (qstr::mg3test_added_health_bit_64_nl);
		qc::MG3_T_Report ();
		// else if(request == 5) MG3_T_Collect();
	}
	else if (request == 5.0f)
	{
		qc::MG3_T_Collect ();
		// else if(request == 8) MG3_T_Keys();
	}
	else if (request == 8.0f)
	{
		qc::MG3_T_Keys ();
		// else if(request == 9) MG3_T_Items();
	}
	else if (request == 9.0f)
	{
		qc::MG3_T_Items ();
		// else if(request == 10) MG3_T_Runes();
	}
	else if (request == 10.0f)
	{
		qc::MG3_T_Runes ();
		// else if(request == 11) MG3_T_Hub();
	}
	else if (request == 11.0f)
	{
		qc::MG3_T_Hub ();
		// else if(request == 12) MG3_T_RuneReport();
	}
	else if (request == 12.0f)
	{
		qc::MG3_T_RuneReport ();
		// else if(request == 15) MG3_T_SkillButtons();
	}
	else if (request == 15.0f)
	{
		qc::MG3_T_SkillButtons ();
		// else if(request == 16) MG3_T_SeedLoadout();
	}
	else if (request == 16.0f)
	{
		qc::MG3_T_SeedLoadout ();
		// else if(request == 17) MG3_T_CheckLoadout();
	}
	else if (request == 17.0f)
	{
		qc::MG3_T_CheckLoadout ();
		// else if(request == 18) MG3_T_BNDamage();
	}
	else if (request == 18.0f)
	{
		qc::MG3_T_BNDamage ();
		// else if(request == 13) { // walk into this map's first changelevel (its route)
	}
	else if (request == 13.0f)
	{
		// entity cl = find(world, classname, "trigger_changelevel");
		cl_ = bi::find (G->world, fld::classname, qstr::trigger_changelevel).ofs ();
		// entity pl = VR_Player();
		pl = bi::find (G->world, fld::classname, qstr::player).ofs ();
		// if(cl && pl) { dprint(sprintf("mg3test: changelevel to %s\n", cl.map)); MG3_T_player = pl; MG3_T_Touch(cl); }
		if (QF (cl_) && QF (pl))
		{
			bi::dprint (bi::sprintf (qstr::mg3test_changelevel_to_s_nl, E (cl_)->map.bits ()));
			G->MG3_T_player = Ent (pl);
			qc::MG3_T_Touch (Ent (cl_));
		}
		// else if(request == 19) { // Bloody Nightmare's new game (upstream impulse 223 + 224): its flags and skill 3
	}
	else if (request == 19.0f)
	{
		// serverflags = serverflags | MG3_SF_BN_ACTIVE | MG3_SF_BN_DISCOVERED | MG3_SF_BN_NEWGAME;
		G->serverflags = (float)((int)(float)((int)(float)((int)G->serverflags | (int)G->QVR_VRBITS0_OFFHAND_RELOADING_) |
		                                      (int)G->VR_HANDGUARD_MAIN_) |
		                         (int)G->QVR_VRBITS0_MAINHAND_RELOADING_);
		// cvar_set("skill", "3"); skill = 3;
		bi::cvar_set (qstr::skill, qstr::n3);
		G->skill = 3.0f;
		// dprint(sprintf("mg3test: Bloody Nightmare new game: serverflags %g\n", serverflags));
		bi::dprint (bi::sprintf (qstr::mg3test_bloody_nightmare_new_game, G->serverflags));
		// else if(request == 20) { // walk into the exit to secret2 (the hub's final one)
	}
	else
	{
		t0 = request == 20.0f;
		if (QI (t0))
		{
			// entity cl2 = find(world, classname, "trigger_changelevel");
			cl2 = bi::find (G->world, fld::classname, qstr::trigger_changelevel).ofs ();
			// while(cl2 && cl2.map != "secret2") cl2 = find(cl2, classname, "trigger_changelevel");
			for (;;)
			{
				frame.loop ();
				if (cl2)
				{
					t0 = QCPP_SNE (E (cl2)->map, qstr::secret2);
				}
				t0 = QF (cl2) && t0;
				if (!QI (t0))
					break;
				cl2 = bi::find (Ent (cl2), fld::classname, qstr::trigger_changelevel).ofs ();
			}
			// entity pl2 = VR_Player();
			pl2 = bi::find (G->world, fld::classname, qstr::player).ofs ();
			// if(cl2 && pl2) { MG3_T_player = pl2; MG3_T_Touch(cl2); dprint(sprintf("mg3test: the exit to %s leads to %s\n", cl2.map, nextmap)); }
			if (QF (cl2) && QF (pl2))
			{
				G->MG3_T_player = Ent (pl2);
				qc::MG3_T_Touch (Ent (cl2));
				bi::dprint (bi::sprintf (qstr::mg3test_the_exit_to_s_leads, E (cl2)->map.bits (), G->nextmap));
			}
			// else if(request == 21) { dprint(sprintf("mg3test: Chthon beaten, serverflags %g\n", serverflags)); MG3_BossEnding(); }
		}
		else if (request == 21.0f)
		{
			bi::dprint (bi::sprintf (qstr::mg3test_chthon_beaten_serverflags_g_nl, G->serverflags));
			qc::MG3_BossEnding ();
			// else if(request == 22) { dprint("mg3test: Shub beaten\n"); MG3_ShubEnding(); }
		}
		else if (request == 22.0f)
		{
			bi::dprint (qstr::mg3test_shub_beaten_nl);
			qc::MG3_ShubEnding ();
			// else if(request >= 200 && request < 300) MG3_T_PressButton(request - 200);
		}
		else if ((request >= 200.0f) && (request < 300.0f))
		{
			qc::MG3_T_PressButton (request - 200.0f);
			// else if(request >= 300 && request < 1300) MG3_T_KillMonster(request - 300);
		}
		else if ((request >= 300.0f) && (request < 1300.0f))
		{
			qc::MG3_T_KillMonster (request - 300.0f);
			// else if(request == 23) MG3_T_RuneState();
		}
		else
		{
			switch (qcpp_case (request))
			{
				case 23:
					qc::MG3_T_RuneState ();
					// else if(request == 24) { MG3_T_player = VR_Player(); MG3_T_Sacrifices(); }
					break;
				case 24:
					G->MG3_T_player = Ent (bi::find (G->world, fld::classname, qstr::player).ofs ());
					qc::MG3_T_Sacrifices ();
					// else if(request == 14) { // leave the intermission (a button press)
					break;
				case 14:
					// entity ip = VR_Player();
					ip = bi::find (G->world, fld::classname, qstr::player).ofs ();
					// dprint(sprintf("mg3test: intermission %g, next map %s\n", intermission_running, nextmap));
					bi::dprint (bi::sprintf (qstr::mg3test_intermission_g_next_map_s, G->intermission_running, G->nextmap));
					// if(intermission_running && ip) { self = ip; ExitIntermission(); }
					if (G->intermission_running && QF (ip))
					{
						G->self = Ent (ip);
						qc::ExitIntermission ();
					}
					// else dprint(sprintf("mg3test: unknown request %g\n", request));
					break;
				default:
					bi::dprint (bi::sprintf (qstr::mg3test_unknown_request_g_nl, request));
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
void MG3_T_Report ()
{
	float* const qg = qcvm->globals;
	qc::MG3_T_Report ();
	QCPP_DONEG ();
}
void MG3_T_Caps ()
{
	float* const qg = qcvm->globals;
	qc::MG3_T_Caps ();
	QCPP_DONEG ();
}
void MG3_T_IsUpgrade ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::MG3_T_IsUpgrade (Str (I (OFS_PARM0)));
}
void MG3_T_Collect ()
{
	float* const qg = qcvm->globals;
	qc::MG3_T_Collect ();
	QCPP_DONEG ();
}
void MG3_T_Sink ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::MG3_T_Sink (Str (I (OFS_PARM0))).ofs ();
}
void MG3_T_SinkCount ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::MG3_T_SinkCount (Str (I (OFS_PARM0)));
}
void MG3_T_Spawn ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::MG3_T_Spawn (Str (I (OFS_PARM0))).ofs ();
}
void MG3_T_Touch ()
{
	float* const qg = qcvm->globals;
	qc::MG3_T_Touch (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void MG3_T_Use ()
{
	float* const qg = qcvm->globals;
	qc::MG3_T_Use (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void MG3_T_TriggersLate ()
{
	float* const qg = qcvm->globals;
	qc::MG3_T_TriggersLate (game::self ());
	QCPP_DONEG ();
}
void MG3_T_Triggers ()
{
	float* const qg = qcvm->globals;
	qc::MG3_T_Triggers ();
	QCPP_DONEG ();
}
void MG3_T_RepeatersLate ()
{
	float* const qg = qcvm->globals;
	qc::MG3_T_RepeatersLate (game::self ());
	QCPP_DONEG ();
}
void MG3_T_Repeaters ()
{
	float* const qg = qcvm->globals;
	qc::MG3_T_Repeaters ();
	QCPP_DONEG ();
}
void MG3_T_KeysLate ()
{
	float* const qg = qcvm->globals;
	qc::MG3_T_KeysLate (game::self ());
	QCPP_DONEG ();
}
void MG3_T_Keys ()
{
	float* const qg = qcvm->globals;
	qc::MG3_T_Keys ();
	QCPP_DONEG ();
}
void MG3_T_Take ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::MG3_T_Take (Ent (I (OFS_PARM0))).ofs ();
}
void MG3_T_LavaHurts ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::MG3_T_LavaHurts (Ent (I (OFS_PARM0)));
}
void MG3_T_Items ()
{
	float* const qg = qcvm->globals;
	qc::MG3_T_Items ();
	QCPP_DONEG ();
}
void MG3_T_Runes ()
{
	float* const qg = qcvm->globals;
	qc::MG3_T_Runes ();
	QCPP_DONEG ();
}
void MG3_T_DoorOpen ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::MG3_T_DoorOpen (Str (I (OFS_PARM0)));
}
void MG3_T_HubLate ()
{
	float* const qg = qcvm->globals;
	qc::MG3_T_HubLate (game::self ());
	QCPP_DONEG ();
}
void MG3_T_Hub ()
{
	float* const qg = qcvm->globals;
	qc::MG3_T_Hub ();
	QCPP_DONEG ();
}
void MG3_T_RuneReport ()
{
	float* const qg = qcvm->globals;
	qc::MG3_T_RuneReport ();
	QCPP_DONEG ();
}
void MG3_T_Named ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::MG3_T_Named (Str (I (OFS_PARM0)));
}
void MG3_T_Skill ()
{
	float* const qg = qcvm->globals;
	qc::MG3_T_Skill (Str (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void MG3_T_SkillButtons ()
{
	float* const qg = qcvm->globals;
	qc::MG3_T_SkillButtons ();
	QCPP_DONEG ();
}
void MG3_T_Holster ()
{
	float* const qg = qcvm->globals;
	qc::MG3_T_Holster (Ent (I (OFS_PARM0)), F (OFS_PARM1), F (OFS_PARM2));
	QCPP_DONEG ();
}
void MG3_T_SeedLoadout ()
{
	float* const qg = qcvm->globals;
	qc::MG3_T_SeedLoadout ();
	QCPP_DONEG ();
}
void MG3_T_CheckLoadout ()
{
	float* const qg = qcvm->globals;
	qc::MG3_T_CheckLoadout ();
	QCPP_DONEG ();
}
void MG3_T_BNDamage ()
{
	float* const qg = qcvm->globals;
	qc::MG3_T_BNDamage ();
	QCPP_DONEG ();
}
void MG3_T_RouteReport ()
{
	float* const qg = qcvm->globals;
	qc::MG3_T_RouteReport ();
	QCPP_DONEG ();
}
void MG3_T_RouteMap ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::MG3_T_RouteMap (F (OFS_PARM0)).id ();
}
void MG3_T_RouteWalk ()
{
	float* const qg = qcvm->globals;
	qc::MG3_T_RouteWalk (F (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void MG3_T_RouteFrame ()
{
	float* const qg = qcvm->globals;
	qc::MG3_T_RouteFrame ();
	QCPP_DONEG ();
}
void MG3_T_PressButton ()
{
	float* const qg = qcvm->globals;
	qc::MG3_T_PressButton (F (OFS_PARM0));
	QCPP_DONEG ();
}
void MG3_T_KillMonster ()
{
	float* const qg = qcvm->globals;
	qc::MG3_T_KillMonster (F (OFS_PARM0));
	QCPP_DONEG ();
}
void MG3_T_RuneState ()
{
	float* const qg = qcvm->globals;
	qc::MG3_T_RuneState ();
	QCPP_DONEG ();
}
void MG3_T_Sacrifices ()
{
	float* const qg = qcvm->globals;
	qc::MG3_T_Sacrifices ();
	QCPP_DONEG ();
}
void MG3_TestFrame ()
{
	float* const qg = qcvm->globals;
	qc::MG3_TestFrame ();
	QCPP_DONEG ();
}
} // namespace qct

#endif // QVR_TESTS
