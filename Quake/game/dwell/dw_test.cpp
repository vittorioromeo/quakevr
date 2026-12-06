// dw_test.cpp -- the game code of QuakeC's dwell/dw_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "decls/dwell.h"
#include "decls/base.h"
#include "decls/combat.h"
#include "decls/items.h"
#include "decls/vr.h"
#include "decls/vr_ad.h"
#include "decls/vr_armedgrunt.h"
#include "decls/vr_carry.h"
#include "decls/vr_mg3.h"
#include "decls/vr_reload.h"
#include "decls/vr_util.h"
#include "decls/vr_wpnholster.h"
#include "decls/weapons.h"
#include "gview/dwell/dw_test.h"
#include "game_fields.h"
#include "game_ent.h"

#ifdef QVR_TESTS

namespace
{
namespace g
{
constexpr int dw_gt_g = 50914;
constexpr int dw_gt_t = 50916;
} // namespace g
namespace fld
{
constexpr int classname = 28;
constexpr int flags = 76;
constexpr int nextthink = 46;
constexpr int dw_test_seen = 4364;
constexpr int targetname = 91;
constexpr int attack_finished = 475;
constexpr int cnt = 519;
constexpr int wi_clip = 138;
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int DW_Test_Edicts = 24638;
constexpr int DW_HellSweep_Place = 24639;
constexpr int DW_HellSweep_Think = 24640;
constexpr int DW_BossTest_Think = 24641;
constexpr int DW_BossTest = 24642;
constexpr int DW_WeaponsTest_Give = 24643;
constexpr int DW_WeaponsTest_Hold = 24644;
constexpr int DW_WeaponsTest_Place = 24645;
constexpr int DW_WeaponsTest_Shoot = 24646;
constexpr int DW_WeaponsTest_SwapHolster = 24647;
constexpr int DW_WeaponsTest_Targets = 24648;
constexpr int DW_WeaponsTest_Think = 24649;
constexpr int DW_GruntTest_Think = 24650;
constexpr int DW_GruntTest = 24651;
constexpr int DW_ModelsTest_Think = 24652;
constexpr int DW_ModelsTest = 24653;
constexpr int DW_RifleGoneTest = 24654;
constexpr int DW_PickupTest_Make = 24655;
constexpr int DW_PickupTest = 24656;
constexpr int DW_GateTest_Find = 24657;
constexpr int DW_GateTest_Think = 24658;
constexpr int DW_GateTest = 24659;
constexpr int DW_KamiTest_Think = 24660;
constexpr int DW_KamiTest = 24661;
constexpr int DW_StuckTest_Think = 24662;
constexpr int DW_StuckTest = 24663;
constexpr int DW_LanceTest_Think = 24664;
constexpr int DW_LanceTest = 24665;
constexpr int DW_ChargeTest_Place = 24666;
constexpr int DW_ChargeTest_End = 24667;
constexpr int DW_ChargeTest_Think = 24668;
constexpr int DW_ChargeTest = 24669;
constexpr int DW_PushTest_At = 24670;
constexpr int DW_PushTest_Name = 24671;
constexpr int DW_PushTest_Fire = 24672;
constexpr int DW_PushTest_Think = 24673;
constexpr int DW_PushTest = 24674;
constexpr int DW_RotaryTest_Think = 24675;
constexpr int DW_RotaryTest = 24676;
constexpr int DW_WeaponsTest = 24677;
constexpr int DW_RingHitTest = 24678;
constexpr int DW_OwnedCheck = 24679;
constexpr int DW_OwnedHolster = 24680;
constexpr int DW_OwnedPickup = 24681;
constexpr int DW_OwnedTest_Think = 24682;
constexpr int DW_OwnedTest = 24683;
constexpr int DW_OwnedTest2 = 24684;
constexpr int DW_OwnedMP_Setup = 24685;
constexpr int DW_OwnedMP_Think = 24686;
constexpr int DW_OwnedTests = 24687;
constexpr int DW_CoexistTake = 24688;
constexpr int DW_CoexistCheck = 24689;
constexpr int DW_CoexistRound = 24690;
constexpr int DW_CoexistTest_Think = 24691;
constexpr int DW_CoexistTest = 24692;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm a {56272}; // "A"
constexpr game::StrImm a_client_s_weapon_key_8 {76451}; // "a client's weapon key (8) reached the server (timed out a..."
constexpr game::StrImm a_holster_s_draw_immersive {76439}; // "a holster's draw (immersive)"
constexpr game::StrImm a_holster_s_draw_quick_slot {76440}; // "a holster's draw (quick slot: its copy)"
constexpr game::StrImm a_plain_lightning_gun_prop_made {76442}; // "a plain lightning gun prop made (its record plain)"
constexpr game::StrImm a_plain_lightning_gun_prop_taken {76443}; // "a plain lightning gun prop taken"
constexpr game::StrImm a_plain_lightning_gun_s_pickup {76437}; // "a plain lightning gun's pickup"
constexpr game::StrImm a_plain_record_put_in_the {76430}; // "a plain record put in the off hand, 4 frames on"
constexpr game::StrImm a_plain_super_shotgun_drawn_as {76315}; // "a plain super shotgun drawn as ours"
constexpr game::StrImm a_pouch_handful_at_its_port {76408}; // "a pouch handful at its port goes in at once (%g, a handfu..."
constexpr game::StrImm a_shotgun_blast {57719}; // "a shotgun blast"
constexpr game::StrImm a_shotgun_has_no_dwell_variant {76324}; // "a shotgun has no Dwell variant (%g) nor Dwell model (\"%s\")"
constexpr game::StrImm a_super_shotgun_blast {57720}; // "a super shotgun blast"
constexpr game::StrImm ad_s_widowmaker_still_its_own {76316}; // "AD's Widowmaker still its own (%s)"
constexpr game::StrImm an_older_save_s_rifle_record {76325}; // "an older save's Rifle record is a plain shotgun: %s"
constexpr game::StrImm b {72507}; // "B"
constexpr game::StrImm bad {76280}; // "BAD"
constexpr game::StrImm both_ended_no_tint_g {76303}; // "both ended: no tint (%g)"
constexpr game::StrImm both_still_owned_bits_g_want {76446}; // "both still owned (bits %g, want 3)"
constexpr game::StrImm bounds_check_failed_0_g_g {76598}; // "bounds check failed (0 <= %g < %g is false)\n"
constexpr game::StrImm bounds_check_failed_nl {76599}; // "bounds check failed\n"
constexpr game::StrImm charge_time_0_5_full_3f {76381}; // "charge time 0.5: full %.3f s after it began"
constexpr game::StrImm charge_time_1_half_charged_3f {76376}; // "charge time 1: half charged %.3f s after it began (0.5; c..."
constexpr game::StrImm crystal_lance {59970}; // "Crystal Lance"
constexpr game::StrImm dw_bosstest {76289}; // "dw_bosstest"
constexpr game::StrImm dw_chargetest {76386}; // "dw_chargetest"
constexpr game::StrImm dw_gatetest {76353}; // "dw_gatetest"
constexpr game::StrImm dw_grunttest {76309}; // "dw_grunttest"
constexpr game::StrImm dw_hellmark {76249}; // "dw_hellmark"
constexpr game::StrImm dw_hellshot {76274}; // "dw_hellshot"
constexpr game::StrImm dw_helltask {76275}; // "dw_helltask"
constexpr game::StrImm dw_kamitest {76360}; // "dw_kamitest"
constexpr game::StrImm dw_lancetest {76371}; // "dw_lancetest"
constexpr game::StrImm dw_modelstest {76317}; // "dw_modelstest"
constexpr game::StrImm dw_pushtest {76403}; // "dw_pushtest"
constexpr game::StrImm dw_rifle {76322}; // "dw_rifle"
constexpr game::StrImm dw_ringtest {76419}; // "dw_ringtest"
constexpr game::StrImm dw_rotarytest {76412}; // "dw_rotarytest"
constexpr game::StrImm dw_stucktest {76366}; // "dw_stucktest"
constexpr game::StrImm dw_weaponstest {76417}; // "dw_weaponstest"
constexpr game::StrImm dwbosstest_no_boss_or_no_player {76287}; // "dwbosstest: no boss (or no player) here: FAIL\n"
constexpr game::StrImm dwbosstest_phase_g_over_state_g {76286}; // "dwbosstest: phase %g over (state %g, was %g)\n"
constexpr game::StrImm dwbosstest_s_health_g_fight_nl {76288}; // "dwbosstest: %s health %g fight\n"
constexpr game::StrImm dwbosstest_s_health_g_state_g {76282}; // "dwbosstest: (%s health %g state %g)\n"
constexpr game::StrImm dwbosstest_s_phases_g_died_g {76284}; // "dwbosstest: %s phases %g died %g motion %g patterns %g: %s\n"
constexpr game::StrImm dwbosstest_states_seen_g_rested_at {76283}; // "dwbosstest: states seen %g, rested at target2 %g\n"
constexpr game::StrImm dwbosstest_the_sculptor_used_nl {76285}; // "dwbosstest: the Sculptor used\n"
constexpr game::StrImm dwcharge {76373}; // "dwcharge"
constexpr game::StrImm dwcoexist {76462}; // "dwcoexist"
constexpr game::StrImm dwell_s_data_found_its_folder {76311}; // "Dwell's data found (its folder)"
constexpr game::StrImm dwell_s_data_g_and_ad {76464}; // "Dwell's data (%g) and AD's Plasma Gun model (%g) here"
constexpr game::StrImm dwgate {76348}; // "dwgate"
constexpr game::StrImm dwgrunt {76304}; // "dwgrunt"
constexpr game::StrImm dwhelltest_emitter_g_units_from_the {76278}; // "dwhelltest: emitter %g units from the player (at %v)\n"
constexpr game::StrImm dwhelltest_patterns_g_8_fired_the {76281}; // "dwhelltest: patterns %g/8 fired, the line's hits %g, hits..."
constexpr game::StrImm dwhelltest_style_g_shots_g_hits {76279}; // "dwhelltest: style %g shots %g hits %g (edicts peak +%g)\n"
constexpr game::StrImm dwkami {76358}; // "dwkami"
constexpr game::StrImm dwlance {76152}; // "dwlance"
constexpr game::StrImm dwmodels {76310}; // "dwmodels"
constexpr game::StrImm dwmodels_s_in_the_main_hand {76318}; // "dwmodels: %s in the main hand\n"
constexpr game::StrImm dwowned {76431}; // "dwowned"
constexpr game::StrImm dwowned2 {76445}; // "dwowned2"
constexpr game::StrImm dwowned_mp {76449}; // "dwowned_mp"
constexpr game::StrImm dwpickup {76326}; // "dwpickup"
constexpr game::StrImm dwpush {76402}; // "dwpush"
constexpr game::StrImm dwpush_s_moved_s_1f_units {76393}; // "dwpush: %s moved %s %.1f units (from %v to %v, %.1f lowes..."
constexpr game::StrImm dwrifle {76319}; // "dwrifle"
constexpr game::StrImm dwring {76418}; // "dwring"
constexpr game::StrImm dwrotary {76404}; // "dwrotary"
constexpr game::StrImm dwrotary_the_rotary_in_the_off {76411}; // "dwrotary: the Rotary in the off hand, its tube empty\n"
constexpr game::StrImm dwstuck {76364}; // "dwstuck"
constexpr game::StrImm dwweapons {76413}; // "dwweapons"
constexpr game::StrImm dwweapons_given_main_g_var_g {76291}; // "dwweapons: given: main %g var %g, off %g var %g, holster0..."
constexpr game::StrImm echo_dwowned_mp_ready_g_players {76450}; // "echo \"dwowned_mp: ready, %g players own the Crystal Lanc..."
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm ep1_fakewall {76336}; // "ep1_fakewall"
constexpr game::StrImm ep1_portal {76341}; // "ep1_portal"
constexpr game::StrImm ep1_tunneltele {76339}; // "ep1_tunneltele"
constexpr game::StrImm ep2_fakewall {76337}; // "ep2_fakewall"
constexpr game::StrImm ep2_portal {76342}; // "ep2_portal"
constexpr game::StrImm ep2_tunneltele {76340}; // "ep2_tunneltele"
constexpr game::StrImm episode_g_s_teleporter_portal_sheet {76344}; // "episode %g's teleporter, portal sheet and destination found"
constexpr game::StrImm episode_g_s_teleporter_took_the {76347}; // "episode %g's teleporter took the player to %v (%v)"
constexpr game::StrImm episode_g_s_teleporter_unlocked {76346}; // "episode %g's teleporter unlocked"
constexpr game::StrImm episode_g_walkable_from_the_portal {76345}; // "episode %g: walkable from the portal to its teleporter (%..."
constexpr game::StrImm fail {53507}; // "FAIL"
constexpr game::StrImm func_fade {76343}; // "func_fade"
constexpr game::StrImm func_wall {64033}; // "func_wall"
constexpr game::StrImm gone {57367}; // "gone"
constexpr game::StrImm hand_g_s_variant_g_fired {76292}; // "hand %g's variant %g fired"
constexpr game::StrImm haste_and_berserk_tint_orange_g {76302}; // "Haste and Berserk tint orange (%g, %g)"
constexpr game::StrImm haste_tints_yellow_g_g {76300}; // "Haste tints yellow (%g, %g)"
constexpr game::StrImm he_is_free_there_in_s {76362}; // "he is free there (in %s)"
constexpr game::StrImm held_charged_30_frames_no_shot {76382}; // "held charged 30 frames: no shot yet (%g), no cells (%g), ..."
constexpr game::StrImm his_own_drop_of_a_lightning {76444}; // "his own drop of a lightning gun: its record's variant %g"
constexpr game::StrImm holster_0_s_shotgun_the_retired {76416}; // "holster 0's shotgun (the retired Rifle's variant: %g) a p..."
constexpr game::StrImm holster_0_s_super_shotgun_the {76447}; // "holster 0's super shotgun the Rotary (weapon %g, variant %g)"
constexpr game::StrImm it_burst_near_the_player_0f {76356}; // "it burst near the player: %.0f units from him"
constexpr game::StrImm it_burst_within_15_s {76355}; // "it burst within 15 s"
constexpr game::StrImm it_chased_first_burst_2f_s {76354}; // "it chased first: burst %.2f s after it was made, %g units..."
constexpr game::StrImm it_loads_by_hand_never_broken {71048}; // "it loads by hand (never broken open)"
constexpr game::StrImm its_blow_the_crystal_head_s {76368}; // "its blow the crystal head's (DW_LanceMelee)"
constexpr game::StrImm its_explosion_drawn_g_explosions {76357}; // "its explosion drawn (%g explosions)"
constexpr game::StrImm its_shell_port_found_load_point {76406}; // "its shell port found (load point %v after %g frames)"
constexpr game::StrImm its_tube_fills_at_the_port {76409}; // "its tube fills at the port (%g of %g after %g inserts)"
constexpr game::StrImm its_tube_the_widowmaker_s_g {76407}; // "its tube the Widowmaker's (%g)"
constexpr game::StrImm let_go_at_half_charge_a {76377}; // "let go at half charge: a charge let go short (%g), none f..."
constexpr game::StrImm let_go_at_half_charge_no {76378}; // "let go at half charge: no shot (%g), no damage (%g), no c..."
constexpr game::StrImm let_go_charged_150_to_the {76384}; // "let go charged: 150 to the grunt (%g), 6 cells (%g of %g)"
constexpr game::StrImm let_go_charged_the_shot_g {76383}; // "let go charged: the shot (%g, a charge fired %g)"
constexpr game::StrImm main {53500}; // "main"
constexpr game::StrImm monster_d1boss {55782}; // "monster_d1boss"
constexpr game::StrImm monster_d2boss {55783}; // "monster_d2boss"
constexpr game::StrImm monster_kamikaze {55779}; // "monster_kamikaze"
constexpr game::StrImm moved_0f_units_just_outside_it {76363}; // "moved %.0f units: just outside it"
constexpr game::StrImm n0 {53525}; // "0"
constexpr game::StrImm n1 {54853}; // "1"
constexpr game::StrImm n100000 {72725}; // "100000"
constexpr game::StrImm n48_armed_from_the_pool_g {76323}; // "48 armed from the pool: %g weapons, %g with a Dwell varia..."
constexpr game::StrImm n4_cells_no_charge_begun_g {76385}; // "4 cells: no charge begun (%g), no shot (%g), the cells ke..."
constexpr game::StrImm named_s {76306}; // "named %s"
constexpr game::StrImm next_weapon_the_lightning_gun {76436}; // "next weapon: the lightning gun"
constexpr game::StrImm next_weapon_the_super_shotgun {76434}; // "next weapon: the super shotgun"
constexpr game::StrImm next_weapon_went_through_the_super {76435}; // "next weapon went through the super shotgun"
constexpr game::StrImm no_path_left_a_record_to {76429}; // "no path left a record to PlayerPostThink's sync, the one ..."
constexpr game::StrImm no_shot_later_g_frames_on {76379}; // "no shot later (%g frames on: %g shots, %g damage)"
constexpr game::StrImm off {53501}; // "off"
constexpr game::StrImm ok {61735}; // "ok"
constexpr game::StrImm pass {53506}; // "PASS"
constexpr game::StrImm plasma_gun {68118}; // "Plasma Gun"
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm progs_dw_lance_mdl_vr {58385}; // "progs/dw_lance.mdl#vr"
constexpr game::StrImm progs_dw_rail_mdl_vr {76180}; // "progs/dw_rail.mdl#vr"
constexpr game::StrImm progs_dw_rotary_mdl_vr {76178}; // "progs/dw_rotary.mdl#vr"
constexpr game::StrImm progs_dw_shot3_mdl_vr {76179}; // "progs/dw_shot3.mdl#vr"
constexpr game::StrImm progs_mon_d2bossb_mdl {76260}; // "progs/mon_d2bossb.mdl"
constexpr game::StrImm progs_v_plasma_mdl {76463}; // "progs/v_plasma.mdl"
constexpr game::StrImm progs_v_plasma_mdl_vr {70373}; // "progs/v_plasma.mdl#vr"
constexpr game::StrImm progs_v_shot3_mdl_vr {70371}; // "progs/v_shot3.mdl#vr"
constexpr game::StrImm rifle {76321}; // "Rifle"
constexpr game::StrImm room_for_the_chase_g_units {76359}; // "room for the chase: %g units clear at yaw %g"
constexpr game::StrImm room_for_the_ring_g_units {76420}; // "room for the ring: %g units clear at yaw %g"
constexpr game::StrImm rune1_set {76349}; // "rune1_set"
constexpr game::StrImm rune2_set {76350}; // "rune2_set"
constexpr game::StrImm rune_g_s_pedestal_found {76352}; // "rune %g's pedestal found"
constexpr game::StrImm s_4_frames_on {76461}; // "%s, 4 frames on"
constexpr game::StrImm s_armed_its_record_and_variant {76305}; // "%s armed: its record and variant kept (variant %g)"
constexpr game::StrImm s_both_taken {76458}; // "%s, both taken"
constexpr game::StrImm s_dwell_s_shot_fired_g {76298}; // "%s: Dwell's shot fired (%g shots, clip %g -> %g)"
constexpr game::StrImm s_respawned_still_owns_the_lance {76453}; // "%s respawned still owns the Lance (bits %g)"
constexpr game::StrImm s_respawned_the_weapon_key_s {76454}; // "%s respawned: the weapon key's lightning gun"
constexpr game::StrImm s_s_weapon_key_from_his {76452}; // "%s's weapon key, from his client"
constexpr game::StrImm s_the_plasma_gun_holstered_and {76460}; // "%s, the Plasma Gun holstered and drawn"
constexpr game::StrImm s_the_s_hand_drawn_with {76457}; // "%s: the %s hand drawn with %s (want %s)"
constexpr game::StrImm s_the_s_hand_s_weapon {76456}; // "%s: the %s hand's weapon %g, variant %g, upgrade %g (want..."
constexpr game::StrImm s_weapon_g_want_g_its {76426}; // "%s: weapon %g (want %g), its variant %g (want %g)"
constexpr game::StrImm still_a_ragdoll_after_the_beam {76401}; // "still a ragdoll after the beam (not gibbed)"
constexpr game::StrImm still_there {58205}; // "still there"
constexpr game::StrImm taken_the_hand_holds_g_bloody {76335}; // "taken: the hand holds %g, bloody bits %g, shells %g -> %g"
constexpr game::StrImm target {68509}; // "target"
constexpr game::StrImm target_bullethell {76290}; // "target_bullethell"
constexpr game::StrImm targetname {68508}; // "targetname"
constexpr game::StrImm the_beam_shoved_the_crate_not {76396}; // "the beam shoved the crate, not flung it: %.1f units"
constexpr game::StrImm the_cheat_impulse_150_id {76438}; // "the cheat impulse 150 + id"
constexpr game::StrImm the_corridors_walls_toggled_away_solid {76338}; // "the corridors' walls toggled away (solid %g, %g)"
constexpr game::StrImm the_crate {76394}; // "the crate"
constexpr game::StrImm the_crate_stayed_on_the_floor {76397}; // "the crate stayed on the floor (%.1f under)"
constexpr game::StrImm the_crystal_lance_150_to_each {76295}; // "the Crystal Lance: 150 to each, through the first (%g, %g)"
constexpr game::StrImm the_crystal_lance_drawn_as_itself {76313}; // "the Crystal Lance drawn as itself (%s)"
constexpr game::StrImm the_crystal_lance_still_in_the {76415}; // "the Crystal Lance still in the off hand (weapon %g, varia..."
constexpr game::StrImm the_grunt_killed_is_a_ragdoll {76391}; // "the grunt killed is a ragdoll (%g)"
constexpr game::StrImm the_holstered_shotgun_the_retired_rifle {
    76293}; // "the holstered shotgun (the retired Rifle's variant %g): i..."
constexpr game::StrImm the_holstered_shotgun_the_retired_rifle_2 {
    76314}; // "the holstered shotgun (the retired Rifle's variant) drawn..."
constexpr game::StrImm the_lance_drawn_as_a_lance {76367}; // "the Lance drawn as a lance (%s)"
constexpr game::StrImm the_lance_in_the_main_hand {76374}; // "the Lance in the main hand charges its shots"
constexpr game::StrImm the_lance_s_beam {76387}; // "the Lance's beam"
constexpr game::StrImm the_lance_s_beam_on_the {76389}; // "the Lance's beam on the ragdoll"
constexpr game::StrImm the_lance_s_beam_shoves_a {76398}; // "the Lance's beam shoves a crate further than a super shot..."
constexpr game::StrImm the_lightning_gun_held_1_s {76388}; // "the lightning gun held 1 s"
constexpr game::StrImm the_map_s_crystal_lance_taken {76330}; // "the map's Crystal Lance taken: off hand weapon %g variant %g"
constexpr game::StrImm the_map_s_rotary_shotgun_taken {76328}; // "the map's Rotary Shotgun taken: weapon %g variant %g, pic..."
constexpr game::StrImm the_map_s_sculptor_found {76365}; // "the map's Sculptor found"
constexpr game::StrImm the_pedestals_relays_unlocked_by_the {76351}; // "the pedestals' relays unlocked by the spawn point's targe..."
constexpr game::StrImm the_player_put_out_of_its {76361}; // "the player put out of its box: at %v, its box %v to %v"
constexpr game::StrImm the_pool_g_weapons_in_4000 {76320}; // "the pool: %g weapons in 4000 picks (%g shotguns), every o..."
constexpr game::StrImm the_ragdoll_moved_by_the_beam {76399}; // "the ragdoll moved by the beam: %.1f units"
constexpr game::StrImm the_ragdoll_s_root {76395}; // "the ragdoll's root"
constexpr game::StrImm the_ragdoll_stayed_on_the_floor {76400}; // "the ragdoll stayed on the floor (its root %.1f under wher..."
constexpr game::StrImm the_rotary_drawn_as_a_gauntlet {76405}; // "the Rotary drawn as a gauntlet (%s)"
constexpr game::StrImm the_rotary_shotgun_drawn_as_itself {76312}; // "the Rotary Shotgun drawn as itself (%s)"
constexpr game::StrImm the_rotary_shotgun_pellets_of_2 {76294}; // "the Rotary Shotgun: pellets of 2, 20 at most (%g, %g)"
constexpr game::StrImm the_rotary_shotgun_still_in_the {76414}; // "the Rotary Shotgun still in the main hand (weapon %g, var..."
constexpr game::StrImm the_s_owned_bits_g {76428}; // "the %s owned (bits %g)"
constexpr game::StrImm the_s_s_pickup {76427}; // "the %s's pickup"
constexpr game::StrImm the_toolgun_s_rotary_shotgun_comes {76333}; // "the toolgun's Rotary Shotgun comes loaded: %g"
constexpr game::StrImm the_toolgun_s_s_laid_as {76332}; // "the toolgun's %s laid as a prop: %s, weapon %g variant %g..."
constexpr game::StrImm the_toolgun_s_s_laid_as_2 {76334}; // "the toolgun's %s laid as a prop: %s, weapon %g, bit %g, m..."
constexpr game::StrImm the_toolgun_s_s_laid_weapon {76455}; // "the toolgun's %s laid (weapon %g)"
constexpr game::StrImm the_weapon_key_8_flat {76432}; // "the weapon key (8, flat)"
constexpr game::StrImm the_weapon_key_8_w_changeweapon {76433}; // "the weapon key (8, W_ChangeWeapon)"
constexpr game::StrImm the_weapon_key_s_lightning_gun {76448}; // "the weapon key's lightning gun"
constexpr game::StrImm the_weapon_wheel_s_pick {76441}; // "the weapon wheel's pick"
constexpr game::StrImm thrown_weapon {53762}; // "thrown_weapon"
constexpr game::StrImm thunderbolt {54121}; // "Thunderbolt"
constexpr game::StrImm timed_out {60373}; // "timed out"
constexpr game::StrImm timed_out_step_g {75437}; // "timed out (step %g)"
constexpr game::StrImm timed_out_trial_g_step_g {76390}; // "timed out (trial %g, step %g)"
constexpr game::StrImm toolgun {76331}; // "toolgun"
constexpr game::StrImm trigger_once {55124}; // "trigger_once"
constexpr game::StrImm trigger_relay {75862}; // "trigger_relay"
constexpr game::StrImm trigger_teleport {53551}; // "trigger_teleport"
constexpr game::StrImm tune_vr_dw_lance_charge_0 {76380}; // "tune vr_dw_lance_charge 0.5\n"
constexpr game::StrImm tune_vr_dw_lance_charge_1 {76375}; // "tune vr_dw_lance_charge 1\n"
constexpr game::StrImm tune_vr_dw_lance_charge_g {76372}; // "tune vr_dw_lance_charge %g\n"
constexpr game::StrImm turned_v_g_of_g_hits {76424}; // "turned %v: %g of %g hits past the old box"
constexpr game::StrImm turned_v_g_shots_flew_on {76425}; // "turned %v: %g shots flew on through the box between its s..."
constexpr game::StrImm vr_corpse_gib_hit_min {51749}; // "vr_corpse_gib_hit_min"
constexpr game::StrImm vr_corpse_gib_overkill {51750}; // "vr_corpse_gib_overkill"
constexpr game::StrImm vr_dw_lance_pole {51967}; // "vr_dw_lance_pole"
constexpr game::StrImm vr_dw_lance_pole_0_the {76369}; // "vr_dw_lance_pole 0: the pistol (%s)"
constexpr game::StrImm vr_dw_lance_pole_0_the_2 {76370}; // "vr_dw_lance_pole 0: the gun's club"
constexpr game::StrImm vr_dw_rotary_gauntlet {51970}; // "vr_dw_rotary_gauntlet"
constexpr game::StrImm vr_dw_rotary_gauntlet_0_the {76410}; // "vr_dw_rotary_gauntlet 0: the super shotgun's grip (%s)"
constexpr game::StrImm vr_holster_mode {52449}; // "vr_holster_mode"
constexpr game::StrImm weapon_quad_shotgun {76327}; // "weapon_quad_shotgun"
constexpr game::StrImm weapon_railgun {76329}; // "weapon_railgun"
} // namespace qstr
using game::Ent;
using game::FnFrame;
using game::SelfScope;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// dwell/dw_test.qc:337
void ArrayGet_dw_gt_g (float __indexg)
{
	QCPP_ENTERF (25212);
	// entity dw_gt_g[2], dw_gt_t[2];
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 1.0f)
		{
			QCPP_RETURNG (g::dw_gt_g);
			return;
		}
		if (__indexg < 2.0f)
		{
			QCPP_RETURNG (g::dw_gt_g + 1);
			return;
		}
	}
	bi::error (bi::sprintf (qstr::bounds_check_failed_0_g_g, __indexg, 2.0f));
	QCPP_RETURNG (g::dw_gt_g + 1);
	return;
}

// dwell/dw_test.qc:337
void ArrayGet_dw_gt_t (float __indexg)
{
	QCPP_ENTERF (25213);
	// entity dw_gt_g[2], dw_gt_t[2];
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 1.0f)
		{
			QCPP_RETURNG (g::dw_gt_t);
			return;
		}
		if (__indexg < 2.0f)
		{
			QCPP_RETURNG (g::dw_gt_t + 1);
			return;
		}
	}
	bi::error (bi::sprintf (qstr::bounds_check_failed_0_g_g, __indexg, 2.0f));
	QCPP_RETURNG (g::dw_gt_t + 1);
	return;
}

// dwell/dw_test.qc:337
void ArraySet_dw_gt_g (float indexs___, int value___)
{
	QCPP_ENTERF (25214);
	// entity dw_gt_g[2], dw_gt_t[2];
	if (!(indexs___ < 0.0f))
	{
		if (!(indexs___ >= 2.0f))
		{
			if (indexs___ < 1.0f)
			{
				G->dw_gt_g[0] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 2.0f)
			{
				G->dw_gt_g[1] = value___;
				QCPP_LEAVE ();
				return;
			}
		}
	}
	bi::error (qstr::bounds_check_failed_nl);
	QCPP_LEAVE ();
	return;
}

// dwell/dw_test.qc:337
void ArraySet_dw_gt_t (float indexs___, int value___)
{
	QCPP_ENTERF (25215);
	// entity dw_gt_g[2], dw_gt_t[2];
	if (!(indexs___ < 0.0f))
	{
		if (!(indexs___ >= 2.0f))
		{
			if (indexs___ < 1.0f)
			{
				G->dw_gt_t[0] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 2.0f)
			{
				G->dw_gt_t[1] = value___;
				QCPP_LEAVE ();
				return;
			}
		}
	}
	bi::error (qstr::bounds_check_failed_nl);
	QCPP_LEAVE ();
	return;
}

// dwell/dw_test.qc:1039
void ArraySet_dw_pt_moved (float indexs___, float value___)
{
	QCPP_ENTERF (25216);
	// float dw_pt_moved[5]; // each trial's distance: the Lance, shotgun, super shotgun, lightning gun (crates), the ragdoll
	if (!(indexs___ < 0.0f))
	{
		if (!(indexs___ >= 5.0f))
		{
			if (indexs___ < 3.0f)
			{
				if (indexs___ < 1.0f)
				{
					G->dw_pt_moved[0] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 2.0f)
				{
					G->dw_pt_moved[1] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 3.0f)
			{
				G->dw_pt_moved[2] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 4.0f)
			{
				G->dw_pt_moved[3] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 5.0f)
			{
				G->dw_pt_moved[4] = value___;
				QCPP_LEAVE ();
				return;
			}
		}
	}
	bi::error (qstr::bounds_check_failed_nl);
	QCPP_LEAVE ();
	return;
}


// dwell/dw_test.qc:20
float DW_Test_Edicts ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_Test_Edicts);
	float n;
	int e;
	// float n = 0;
	n = 0.0f;
	// entity e = nextent(world);
	e = bi::nextent (G->world).ofs ();
	// while(e)
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		// n = n + 1;
		n = n + 1.0f;
		// e = nextent(e);
		e = bi::nextent (Ent (e)).ofs ();
	}
	// }
	// return n;
	return n;
}

// dwell/dw_test.qc:34
void DW_HellSweep_Place (Ent em, Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_HellSweep_Place);
	float k, best;
	glm::vec3 at, v0, v1;
	// float k, best = -1;
	best = -1.0f;
	// vector at = p.origin;
	at = E (p)->origin;
	// for(k = 0; k < 8; k++)
	k = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(k < 8.0f))
			break;
		// traceline(p.origin, p.origin + DW_Yaw(k * 45) * 320, FALSE, p);
		v0 = E (p)->origin;
		v1 = qc::DW_Yaw (k * 45.0f) * 320.0f;
		bi::traceline (E (p)->origin, v0 + v1, G->cVR_OffHand, p);
		// if(trace_fraction > best)
		if (G->trace_fraction > best)
		{
			// best = trace_fraction;
			best = G->trace_fraction;
			// at = trace_endpos - DW_Yaw(k * 45) * 32;
			v0 = qc::DW_Yaw (k * 45.0f) * 32.0f;
			at = G->trace_endpos - v0;
		}
		// }
		k = k + 1.0f;
	}
	// setorigin(em, at);
	bi::setorigin (em, at);
	// bprint(sprintf("dwhelltest: emitter %g units from the player (at %v)\n", vlen(at - p.origin), p.origin));
	F (OFS_RETURN) = qbi::vlen (at - E (p)->origin);
	bi::bprint (bi::sprintf (qstr::dwhelltest_emitter_g_units_from_the, F (OFS_RETURN), E (p)->origin));
	// };
}

// dwell/dw_test.qc:52
float DW_HellSweep_Think ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_HellSweep_Think);
	float t1 = F (87952); // (read before written on a path: the VM's slot)
	float n, left, peak, fine, tidy, t0;
	int em, p, word;
	// entity em = self.dw_test_em;
	em = E (G->self)->dw_test_em.ofs ();
	// entity p = self.owner;
	p = E (G->self)->owner.ofs ();
	// if(!em || self.dw_test_style > 8) { return FALSE; }
	t0 = QCPP_ENOT (em);
	if (!QI (t0))
	{
		t1 = E (G->self)->dw_test_style > 8.0f;
	}
	if (t0 || t1)
	{
		return 0.0f;
	}
	// self.dw_test_peak = max(self.dw_test_peak, DW_Test_Edicts());
	F (OFS_RETURN) = qc::DW_Test_Edicts ();
	F (OFS_RETURN) = qbi::max_ (E (G->self)->dw_test_peak, F (OFS_RETURN));
	game::self ().set (&qfields::dw_test_peak, F (OFS_RETURN));
	// if(find(world, classname, "dw_helltask") || find(world, classname, "dw_hellshot") || find(world, classname, "dw_hellmark"))
	t0 = bi::find (G->world, fld::classname, qstr::dw_helltask).bits ();
	if (!QI (t0))
	{
		bi::find (G->world, fld::classname, qstr::dw_hellshot);
	}
	t0 = t0 || F (OFS_RETURN);
	if (!QI (t0))
	{
		bi::find (G->world, fld::classname, qstr::dw_hellmark);
	}
	if (t0 || F (OFS_RETURN))
	{
		// return TRUE;
		return G->TRUE_;
	}
	// if(!self.dw_test_style && !(p.flags & FL_ONGROUND)) { return TRUE; } // (d2end drops him in: on his feet first)
	t0 = !E (G->self)->dw_test_style;
	if (QI (t0))
	{
		t1 = !(float)((int)E (p)->flags & (int)G->FL_ONGROUND_);
	}
	if (t0 && t1)
	{
		return G->TRUE_;
	}
	// if(self.dw_test_style > 0)
	if (E (G->self)->dw_test_style > 0.0f)
	{
		// float n = dw_hell_shots - self.dw_test_shots0;
		n = G->dw_hell_shots - E (G->self)->dw_test_shots0;
		// if(self.dw_test_style == 1) { self.dw_test_linehits = dw_hell_hits - self.dw_test_hits; } // (aimed at him)
		if (E (G->self)->dw_test_style == 1.0f)
		{
			game::self ().set (&qfields::dw_test_linehits, G->dw_hell_hits - E (G->self)->dw_test_hits);
		}
		// dw_hell_hits - self.dw_test_hits, self.dw_test_peak - self.dw_test_base));
		bi::bprint (bi::sprintf (qstr::dwhelltest_style_g_shots_g_hits,
		                         E (G->self)->dw_test_style,
		                         n,
		                         G->dw_hell_hits - E (G->self)->dw_test_hits,
		                         E (G->self)->dw_test_peak - E (G->self)->dw_test_base));
		// if(n > 0) { self.dw_test_fired = self.dw_test_fired + 1; }
		if (n > 0.0f)
		{
			game::self ().set (&qfields::dw_test_fired, E (G->self)->dw_test_fired + 1.0f);
		}
		// self.dw_test_style = self.dw_test_style + 1;
	}
	game::self ().set (&qfields::dw_test_style, E (G->self)->dw_test_style + 1.0f);
	// if(self.dw_test_style > 8)
	if (E (G->self)->dw_test_style > 8.0f)
	{
		// float left = DW_Test_Edicts() - self.dw_test_base;
		F (OFS_RETURN) = qc::DW_Test_Edicts ();
		left = F (OFS_RETURN) - E (G->self)->dw_test_base;
		// float peak = self.dw_test_peak - self.dw_test_base;
		peak = E (G->self)->dw_test_peak - E (G->self)->dw_test_base;
		// setorigin(em, self.dw_test_emorg);
		bi::setorigin (Ent (em), E (G->self)->dw_test_emorg);
		// em.style = self.dw_test_emstyle;
		Ent (em).set (&qfields::style, E (G->self)->dw_test_emstyle);
		// p.flags = (p.flags - (p.flags & FL_GODMODE)) | self.dw_test_god;
		t0 = E (p)->flags - (float)((int)E (p)->flags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_);
		t0 = (float)((int)t0 | (int)E (G->self)->dw_test_god);
		t1 = QF (QCPP_ADDRESS (p, fld::flags, 833112));
		QCPP_STOREP (QI (t1), QI (t0));
		// float fine = self.dw_test_fired == 8 && self.dw_test_linehits > 0;
		fine = E (G->self)->dw_test_fired == 8.0f && E (G->self)->dw_test_linehits > 0.0f;
		// float tidy = left <= 2 && peak < 400;
		tidy = (left <= 2.0f) && (peak < 400.0f);
		// self.dw_test_hellok = (fine && tidy);
		game::self ().set (&qfields::dw_test_hellok, fine && tidy);
		// string word = "BAD";
		word = qstr::bad.id ();
		// if(self.dw_test_hellok) { word = "ok"; }
		if (E (G->self)->dw_test_hellok != 0.0f)
		{
			word = qstr::ok.id ();
		}
		// self.dw_test_fired, self.dw_test_linehits, dw_hell_hits, peak, left, word));
		bi::bprint (bi::sprintf (qstr::dwhelltest_patterns_g_8_fired_the,
		                         E (G->self)->dw_test_fired,
		                         E (G->self)->dw_test_linehits,
		                         G->dw_hell_hits,
		                         peak,
		                         left,
		                         word));
		// return FALSE;
		return 0.0f;
	}
	// self.dw_test_shots0 = dw_hell_shots;
	game::self ().set (&qfields::dw_test_shots0, G->dw_hell_shots);
	// self.dw_test_hits = dw_hell_hits;
	game::self ().set (&qfields::dw_test_hits, G->dw_hell_hits);
	// em.style = self.dw_test_style;
	Ent (em).set (&qfields::style, E (G->self)->dw_test_style);
	// DW_HellSweep_Place(em, p);
	qc::DW_HellSweep_Place (Ent (em), Ent (p));
	// entity oself = self;
	// self = em;
	{
		const SelfScope selfScope {Ent (em)};
		// activator = p;
		G->activator = Ent (p);
		// em.use();
		QCALLD (E (em)->use);
		// self = oself;
	}
	// return TRUE;
	return G->TRUE_;
}

// dwell/dw_test.qc:100
void DW_BossTest_Think ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_BossTest_Think);
	float over, died, motion, hell, bit, k, before, t0;
	int b, p, ternary, dest, oself, t1;
	// entity b = self.enemy;
	b = E (G->self)->enemy.ofs ();
	// entity p = self.owner;
	p = E (G->self)->owner.ofs ();
	// self.nextthink = time + 0.1;
	t1 = QCPP_ADDRESS (G->self, fld::nextthink, 833163);
	QCPP_STOREP (t1, QI (G->time + 0.100000001f));
	// if(DW_HellSweep_Think()) { return; }
	t0 = qc::DW_HellSweep_Think () != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// float over = !b || b.classname != self.netname || b.health <= 0; // (gone, or another entity in its slot)
	t0 = QCPP_ENOT (b);
	if (!QI (t0))
	{
		t1 = QI (QCPP_SNE (E (b)->classname, E (G->self)->netname));
	}
	t0 = t0 || QF (t1);
	if (!QI (t0))
	{
		t1 = QI (E (b)->health <= 0.0f);
	}
	over = t0 || QF (t1);
	// if(over || time > self.dw_test_started + 600)
	t0 = over != 0.0f;
	if (!QI (t0))
	{
		t0 = G->time > (E (G->self)->dw_test_started + 600.0f);
	}
	if (over || t0)
	{
		// float died = over;
		died = over;
		// float motion = self.netname != "monster_d2boss" || ((self.dw_test_seen & 60) == 60 && self.dw_test_restok);
		t0 = QCPP_SNE (E (G->self)->netname, qstr::monster_d2boss);
		if (!QI (t0))
		{
			t1 = QI (((float)((int)E (G->self)->dw_test_seen & (int)60.0f) == 60.0f) && E (G->self)->dw_test_restok);
		}
		motion = t0 || QF (t1);
		// float hell = !self.dw_test_em || self.dw_test_hellok;
		hell = QCPP_ENOT (E (G->self)->dw_test_em) || E (G->self)->dw_test_hellok;
		// if(b) { bprint(sprintf("dwbosstest: (%s health %g state %g)\n", b.classname, b.health, b.state)); }
		if (b)
		{
			bi::bprint (
			    bi::sprintf (qstr::dwbosstest_s_health_g_state_g, E (b)->classname.bits (), E (b)->health, E (b)->state));
		}
		// bprint(sprintf("dwbosstest: states seen %g, rested at target2 %g\n", self.dw_test_seen, self.dw_test_restok));
		bi::bprint (
		    bi::sprintf (qstr::dwbosstest_states_seen_g_rested_at, E (G->self)->dw_test_seen, E (G->self)->dw_test_restok));
		// died, motion, hell, (died && self.dw_test_phases >= 3 && motion && hell) ? "PASS" : "FAIL"));
		t0 = died != 0.0f;
		if (QI (t0))
		{
			t0 = E (G->self)->dw_test_phases >= 3.0f;
		}
		if (((died && t0) && motion) && hell)
		{
			ternary = qstr::pass.id ();
		}
		else
		{
			ternary = qstr::fail.id ();
		}
		bi::bprint (bi::sprintf (qstr::dwbosstest_s_phases_g_died_g,
		                         E (G->self)->netname.bits (),
		                         E (G->self)->dw_test_phases,
		                         died,
		                         motion,
		                         hell,
		                         ternary));
		// remove(self);
		bi::remove (G->self);
		// return;
		return;
	}
	// if(b.classname == "monster_d2boss" && b.state < 14)
	t0 = QCPP_SEQ (E (b)->classname, qstr::monster_d2boss);
	if (QI (t0))
	{
		t1 = QI (E (b)->state < 14.0f);
	}
	if (t0 && QF (t1))
	{
		// float bit = 1;
		bit = 1.0f;
		// for(k = 0; k < b.state; k++) { bit = bit * 2; }
		k = 0.0f;
		for (;;)
		{
			frame.loop ();
			if (!(k < E (b)->state))
				break;
			bit = bit * 2.0f;
			k = k + 1.0f;
		}
		// self.dw_test_seen = self.dw_test_seen | bit;
		t1 = QCPP_ADDRESS (G->self, fld::dw_test_seen, 833255);
		QCPP_STOREP (t1, QI ((float)((int)E (G->self)->dw_test_seen | (int)bit)));
		// entity dest = find(world, targetname, b.cu_target2);
		dest = bi::find (G->world, fld::targetname, E (b)->cu_target2).ofs ();
		// if(b.state == 5 && dest && vlen(b.origin - dest.origin) < 1) { self.dw_test_restok = TRUE; }    }
		t0 = (E (b)->state == 5.0f) && QF (dest);
		if (QI (t0))
		{
			t1 = QI (qbi::vlen (E (b)->origin - E (dest)->origin) < 1.0f);
		}
		if (t0 && QF (t1))
		{
			game::self ().set (&qfields::dw_test_restok, G->TRUE_);
		}
		// entity oself = self;
	}
	oself = G->self.ofs ();
	// self = b;
	G->self = Ent (b);
	// activator = p;
	G->activator = Ent (p);
	// if(self.classname == "monster_d2boss" && self.state == 0)
	t0 = QCPP_SEQ (E (G->self)->classname, qstr::monster_d2boss);
	if (QI (t0))
	{
		t1 = QI (E (G->self)->state == 0.0f);
	}
	if (t0 && QF (t1))
	{
		// bprint("dwbosstest: the Sculptor used\n");
		bi::bprint (qstr::dwbosstest_the_sculptor_used_nl);
		// self.use();
		QCALLD (E (G->self)->use);
		// else if(self.classname == "monster_d1boss" && !self.takedamage && self.frame >= 65 && self.frame <= 87)
	}
	else
	{
		t0 = QCPP_SEQ (E (G->self)->classname, qstr::monster_d1boss);
		if (QI (t0))
		{
			t1 = QI (!E (G->self)->takedamage);
		}
		t0 = t0 && QF (t1);
		if (QI (t0))
		{
			t1 = QI (E (G->self)->frame >= 65.0f);
		}
		t0 = t0 && QF (t1);
		if (QI (t0))
		{
			t1 = QI (E (G->self)->frame <= 87.0f);
		}
		if (t0 && QF (t1))
		{
			// self.enemy = p; // (shown its enemy: it stops channelling)
			game::self ().set (&qfields::enemy, Ent (p));
			// self.th_run();
			QCALLD (E (G->self)->th_run);
		}
		// if(self.takedamage && self.health > 0)
	}
	t0 = E (G->self)->takedamage;
	t1 = QI (t0 != 0.0f);
	if (t1)
	{
		t1 = QI (E (G->self)->health > 0.0f);
	}
	if (t0 && QF (t1))
	{
		// float before = self.state & 15;
		before = (float)((int)E (G->self)->state & (int)15.0f);
		// T_Damage(self, p, p, self.health + 1);
		qc::T_Damage (G->self, Ent (p), Ent (p), E (G->self)->health + 1.0f);
		// if(self.health > 0)
		if (E (G->self)->health > 0.0f)
		{
			// oself.dw_test_phases = oself.dw_test_phases + 1;
			Ent (oself).set (&qfields::dw_test_phases, E (oself)->dw_test_phases + 1.0f);
			// bprint(sprintf("dwbosstest: phase %g over (state %g, was %g)\n", oself.dw_test_phases, self.state & 15, before));
			bi::bprint (bi::sprintf (qstr::dwbosstest_phase_g_over_state_g,
			                         E (oself)->dw_test_phases,
			                         (float)((int)E (G->self)->state & (int)15.0f),
			                         before));
		}
		// self = oself;
	}
	G->self = Ent (oself);
	// };
}

// dwell/dw_test.qc:154
void DW_BossTest (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_BossTest);
	int b, t, em;
	// entity b = find(world, classname, "monster_d1boss");
	b = bi::find (G->world, fld::classname, qstr::monster_d1boss).ofs ();
	// if(!b) { b = find(world, classname, "monster_d2boss"); }
	if (!b)
	{
		b = bi::find (G->world, fld::classname, qstr::monster_d2boss).ofs ();
	}
	// if(!b || !p)
	if (QCPP_ENOT (b) || QCPP_ENOT (p))
	{
		// bprint("dwbosstest: no boss (or no player) here: FAIL\n");
		bi::bprint (qstr::dwbosstest_no_boss_or_no_player);
		// return;
		return;
	}
	// bprint(sprintf("dwbosstest: %s health %g fight\n", b.classname, b.health));
	bi::bprint (bi::sprintf (qstr::dwbosstest_s_health_g_fight_nl, E (b)->classname.bits (), E (b)->health));
	// if(b.classname == "monster_d2boss") { b.wait = 3; } // (after the map's killboss, 2 s after a phase)
	if (QCPP_SEQ (E (b)->classname, qstr::monster_d2boss))
	{
		Ent (b).set (&qfields::wait, 3.0f);
	}
	// entity t = spawn();
	t = bi::spawn ().ofs ();
	// t.classname = "dw_bosstest";
	Ent (t).set (&qfields::classname, qstr::dw_bosstest);
	// t.netname = b.classname;
	Ent (t).set (&qfields::netname, E (b)->classname);
	// t.enemy = b;
	Ent (t).set (&qfields::enemy, Ent (b));
	// t.owner = p;
	Ent (t).set (&qfields::owner, p);
	// t.dw_test_started = time;
	Ent (t).set (&qfields::dw_test_started, G->time);
	// entity em = find(world, classname, "target_bullethell");
	em = bi::find (G->world, fld::classname, qstr::target_bullethell).ofs ();
	// if(em) // (the pattern sweep first: its emitter next to the player, at his height)
	if (em)
	{
		// t.dw_test_em = em;
		Ent (t).set (&qfields::dw_test_em, Ent (em));
		// t.dw_test_emorg = em.origin;
		Ent (t).set (&qfields::dw_test_emorg, E (em)->origin);
		// t.dw_test_emstyle = em.style;
		Ent (t).set (&qfields::dw_test_emstyle, E (em)->style);
		// t.dw_test_god = p.flags & FL_GODMODE;
		Ent (t).set (&qfields::dw_test_god, (float)((int)E (p)->flags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_));
		// p.flags = p.flags | FL_GODMODE;
		p.set (&qfields::flags, (float)((int)E (p)->flags | (int)G->QVR_VRBITS0_OFFHAND_RELOADING_));
		// t.dw_test_base = DW_Test_Edicts();
		Ent (t).set (&qfields::dw_test_base, qc::DW_Test_Edicts ());
		// t.dw_test_peak = t.dw_test_base;
		Ent (t).set (&qfields::dw_test_peak, E (t)->dw_test_base);
	}
	// t.think = DW_BossTest_Think;
	Ent (t).set (&qfields::think, G->DW_BossTest_Think);
	// t.nextthink = time + 0.5;
	Ent (t).set (&qfields::nextthink, G->time + 0.5f);
	// };
}

// dwell/dw_test.qc:199
void DW_WeaponsTest_Give (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_WeaponsTest_Give);
	int inst, t0, t1;
	// entity os = self;
	// self = p;
	{
		const SelfScope selfScope (p);
		// VR_WeaponUtil_EntAddWeapon(p, WID_SUPER_SHOTGUN);
		qc::VR_WeaponUtil_EntAddWeapon (p, 5.0f);
		// VR_WeaponUtil_EntAddWeapon(p, WID_LIGHTNING);
		qc::VR_WeaponUtil_EntAddWeapon (p, 11.0f);
		// VR_WeaponUtil_EntAddWeapon(p, WID_SHOTGUN);
		qc::VR_WeaponUtil_EntAddWeapon (p, 4.0f);
		// VRGiveEntWeapon(p, cVR_MainHand, WID_SUPER_SHOTGUN, 0, WeaponIdToBaseClipSize(WID_SUPER_SHOTGUN));
		F (OFS_RETURN) = qc::WeaponIdToBaseClipSize (5.0f);
		qc::VRGiveEntWeapon (p, G->TRUE_, 5.0f, 0.0f, F (OFS_RETURN));
		// p.weaponinst.wi_dwvar = DW_VAR_ROTARY;
		E (p)->weaponinst.set (&qfields::wi_dwvar, G->TRUE_);
		// VRGiveEntWeapon(p, cVR_OffHand, WID_LIGHTNING, 0, WeaponIdToBaseClipSize(WID_LIGHTNING));
		F (OFS_RETURN) = qc::WeaponIdToBaseClipSize (11.0f);
		qc::VRGiveEntWeapon (p, G->cVR_OffHand, 11.0f, 0.0f, F (OFS_RETURN));
		// p.weaponinst2.wi_dwvar = DW_VAR_LANCE;
		E (p)->weaponinst2.set (&qfields::wi_dwvar, G->VR_ATT_DAGGER_);
		// VR_Scene_HoldGiven(p, cVR_MainHand);
		qc::VR_Scene_HoldGiven (p, G->TRUE_);
		// VR_Scene_HoldGiven(p, cVR_OffHand);
		qc::VR_Scene_HoldGiven (p, G->cVR_OffHand);
		// entity inst = WeaponInst_New(WeaponIdToBaseClipSize(WID_SHOTGUN));
		inst = qc::WeaponInst_New (qc::WeaponIdToBaseClipSize (4.0f)).ofs ();
		// inst.wi_dwvar = 3; // (the retired Rifle's: dw_defs.qc)
		Ent (inst).set (&qfields::wi_dwvar, 3.0f);
		// p.holsterweapon0 = WID_SHOTGUN; p.holsterweaponflags0 = 0; p.holsterweaponinst0 = inst;
		p.set (&qfields::holsterweapon0, 4.0f);
		p.set (&qfields::holsterweaponflags0, 0.0f);
		p.set (&qfields::holsterweaponinst0, Ent (inst));
		// p.holsterweaponmodel0 = WeaponIdToModel(WID_SHOTGUN, 0);
		p.set (&qfields::holsterweaponmodel0, qc::WeaponIdToModel (4.0f, 0.0f));
		// p.ammo_shells = 100;
		p.set (&qfields::ammo_shells, 100.0f);
		// p.ammo_cells = 100;
		p.set (&qfields::ammo_cells, 100.0f);
		// updateAmmoCounters(p); // (the hands' counters read the new pools at once, as give's do: vr_scenario runall's
		// SCNCOUNT check found dwell_vrmodels' both at 0 of 100, testclean)
		qc::updateAmmoCounters (p);
		// self = os;
	}
	// p.weaponinst.wi_dwvar, p.weapon2, p.weaponinst2.wi_dwvar, p.holsterweapon0, inst.wi_dwvar, DW_PackWeaponVariants(p)));
	t0 = E (p)->weaponinst.ofs ();
	t1 = E (p)->weaponinst2.ofs ();
	F (OFS_RETURN) = qc::DW_PackWeaponVariants (p);
	bi::bprint (bi::sprintf (qstr::dwweapons_given_main_g_var_g,
	                         E (p)->weapon,
	                         E (t0)->wi_dwvar,
	                         E (p)->weapon2,
	                         E (t1)->wi_dwvar,
	                         E (p)->holsterweapon0,
	                         E (inst)->wi_dwvar,
	                         F (OFS_RETURN)));
	// };
}

// dwell/dw_test.qc:224
void DW_WeaponsTest_Hold (Ent g_, glm::vec3 at)
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_WeaponsTest_Hold);
	// setorigin(g, at - '0 0 8');
	bi::setorigin (g_, at - glm::vec3 (0.0f, 0.0f, 8.0f));
	// g.velocity = '0 0 0';
	g_.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	// g.movetype = MOVETYPE_NONE;
	g_.set (&qfields::movetype, 0.0f);
	// g.think = SUB_Null; // (frozen: no animation, no pain's steps off the line)
	g_.set (&qfields::think, G->SUB_Null);
	// g.th_pain = SUB_NullPain;
	g_.set (&qfields::th_pain, G->SUB_NullPain);
	// g.nextthink = time + 5;
	g_.set (&qfields::nextthink, G->time + 5.0f);
	// g.health = 1000;
	g_.set (&qfields::health, 1000.0f);
	// };
}

// dwell/dw_test.qc:237
void DW_WeaponsTest_Place (Ent p, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_WeaponsTest_Place);
	glm::vec3 src, dir;
	// entity os = self;
	// self = p;
	{
		const SelfScope selfScope (p);
		// vector src = VRGetMuzzlePos(xHand);
		src = (E (G->self)->muzzlepos * float (xHand != G->cVR_OffHand)) +
		      (E (G->self)->offmuzzlepos * float (xHand == G->cVR_OffHand));
		// vector dir = VRGetWeaponFireRotFwd(xHand);
		dir = qc::VRGetWeaponFireRotFwd (game::self (), xHand);
		// self = os;
	}
	// DW_WeaponsTest_Hold(dw_wt_a, src + dir * 64);
	qc::DW_WeaponsTest_Hold (G->dw_wt_a, src + (dir * 64.0f));
	// DW_WeaponsTest_Hold(dw_wt_b, src + dir * 128);
	qc::DW_WeaponsTest_Hold (G->dw_wt_b, src + (dir * 128.0f));
	// };
}

// dwell/dw_test.qc:249
void DW_WeaponsTest_Shoot (Ent p, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_WeaponsTest_Shoot);
	float fired;
	int t0;
	// entity os = self;
	// self = p;
	{
		const SelfScope selfScope (p);
		// dw_wt_a.health = dw_wt_b.health = 1000;
		G->dw_wt_b.set (&qfields::health, 1000.0f);
		G->dw_wt_a.set (&qfields::health, 1000.0f);
		// float fired = DW_FireVariant(xHand, &self.attack_finished);
		t0 = QCPP_ADDRESS (G->self, fld::attack_finished, 833545);
		fired = qc::DW_FireVariant (xHand, t0);
		// self = os;
	}
	// VR_Test_Check(fired, sprintf("hand %g's variant %g fired", xHand, VRGetEntWeaponInst(p, xHand).wi_dwvar));
	bi::sprintf (qstr::hand_g_s_variant_g_fired, xHand, E (qc::VRGetEntWeaponInst (p, xHand))->wi_dwvar);
	qc::VR_Test_Check (fired, Str (QI (F (OFS_RETURN))));
	// };
}

// dwell/dw_test.qc:260
void DW_WeaponsTest_SwapHolster (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_WeaponsTest_SwapHolster);
	float w;
	int keep;
	// entity keep = p.weaponinst;
	keep = E (p)->weaponinst.ofs ();
	// float w = p.weapon;
	w = E (p)->weapon;
	// p.weaponinst = p.holsterweaponinst0;
	p.set (&qfields::weaponinst, E (p)->holsterweaponinst0);
	// p.weapon = p.holsterweapon0;
	p.set (&qfields::weapon, E (p)->holsterweapon0);
	// p.holsterweaponinst0 = keep;
	p.set (&qfields::holsterweaponinst0, Ent (keep));
	// p.holsterweapon0 = w;
	p.set (&qfields::holsterweapon0, w);
	// VRSetEntWeaponClip(p, cVR_MainHand, 1);
	qc::VRSetEntWeaponClip (p, G->TRUE_, 1.0f);
	// };
}

// dwell/dw_test.qc:272
void DW_WeaponsTest_Targets (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_WeaponsTest_Targets);
	// if(dw_wt_a) { remove(dw_wt_a); }
	if (G->dw_wt_a)
	{
		bi::remove (G->dw_wt_a);
	}
	// if(dw_wt_b) { remove(dw_wt_b); }
	if (G->dw_wt_b)
	{
		bi::remove (G->dw_wt_b);
	}
	// makevectors('0 1 0' * p.angles_y);
	bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (p)->angles.y);
	// dw_wt_a = VR_Test_Spawn(world, 0, p.origin + v_forward * 200 + '0 0 64', p.angles_y + 180);
	G->dw_wt_a = qc::VR_Test_Spawn (G->world,
	                                0.0f,
	                                (E (p)->origin + (G->v_forward * 200.0f)) + glm::vec3 (0.0f, 0.0f, 64.0f),
	                                E (p)->angles.y + 180.0f);
	// dw_wt_b = VR_Test_Spawn(world, 0, p.origin + v_forward * 260 + '0 0 64', p.angles_y + 180);
	G->dw_wt_b = qc::VR_Test_Spawn (G->world,
	                                0.0f,
	                                (E (p)->origin + (G->v_forward * 260.0f)) + glm::vec3 (0.0f, 0.0f, 64.0f),
	                                E (p)->angles.y + 180.0f);
	// };
}

// dwell/dw_test.qc:283
void DW_WeaponsTest_Think ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_WeaponsTest_Think);
	float t1 = F (87953); // (read before written on a path: the VM's slot)
	float da, db, before, fired;
	int p, t0;
	// entity p = self.owner;
	p = E (G->self)->owner.ofs ();
	// self.nextthink = time;
	game::self ().set (&qfields::nextthink, G->time);
	// dw_wt_frames++;
	G->dw_wt_frames = G->dw_wt_frames + 1.0f;
	// if(dw_wt_frames > 400)
	if (G->dw_wt_frames > 400.0f)
	{
		// VR_Test_Check(FALSE, "timed out");
		qc::VR_Test_Check (G->cVR_OffHand, qstr::timed_out);
		// VR_Test_Verdict();
		qc::VR_Test_Verdict ();
		// remove(self);
		bi::remove (G->self);
		// return;
		return;
	}
	// if(!dw_wt_a.takedamage || !dw_wt_b.takedamage) { return; } // (their monster start: a frame or two)
	t0 = QI (!E (G->dw_wt_a)->takedamage);
	if (!t0)
	{
		t1 = !E (G->dw_wt_b)->takedamage;
	}
	if (QF (t0) || t1)
	{
		return;
	}
	// float da = 1000 - dw_wt_a.health, db = 1000 - dw_wt_b.health;
	da = 1000.0f - E (G->dw_wt_a)->health;
	db = 1000.0f - E (G->dw_wt_b)->health;
	// if(dw_wt_step == 0)
	switch (qcpp_case (G->dw_wt_step))
	{
		case 0:
			// DW_WeaponsTest_SwapHolster(p);
			qc::DW_WeaponsTest_SwapHolster (Ent (p));
			// entity os = self;
			// self = p;
			{
				const SelfScope selfScope {Ent (p)};
				// float before = dw_variant_shots;
				before = G->dw_variant_shots;
				// float fired = DW_FireVariant(cVR_MainHand, &self.attack_finished);
				t0 = QCPP_ADDRESS (G->self, fld::attack_finished, 833645);
				fired = qc::DW_FireVariant (G->TRUE_, t0);
				// self = os;
			}
			// VR_Test_Check(!fired && dw_variant_shots == before,
			t0 = QI ((!fired) && (G->dw_variant_shots == before));
			// sprintf("the holstered shotgun (the retired Rifle's variant %g): its shot ours, not Dwell's", p.weaponinst.wi_dwvar));
			bi::sprintf (qstr::the_holstered_shotgun_the_retired_rifle, E (E (p)->weaponinst)->wi_dwvar);
			qc::VR_Test_Check (QF (t0), Str (QI (F (OFS_RETURN))));
			// DW_WeaponsTest_SwapHolster(p);
			qc::DW_WeaponsTest_SwapHolster (Ent (p));
			// DW_WeaponsTest_Place(p, cVR_MainHand);
			qc::DW_WeaponsTest_Place (Ent (p), G->TRUE_);
			// else if(dw_wt_step == 1) { DW_WeaponsTest_Shoot(p, cVR_MainHand); }
			break;
		case 1:
			qc::DW_WeaponsTest_Shoot (Ent (p), G->TRUE_);
			// else if(dw_wt_step == 2)
			break;
		case 2:
			// VR_Test_Check(da >= 2 && da <= 50 && db <= 50, sprintf("the Rotary Shotgun: pellets of 2, 20 at most (%g, %g)", da, db));
			t0 = QI ((da >= 2.0f) && (da <= 50.0f));
			t0 = QI (QF (t0) && (db <= 50.0f));
			bi::sprintf (qstr::the_rotary_shotgun_pellets_of_2, da, db);
			qc::VR_Test_Check (QF (t0), Str (QI (F (OFS_RETURN))));
			// DW_WeaponsTest_Targets(p);
			qc::DW_WeaponsTest_Targets (Ent (p));
			// else if(dw_wt_step == 3) { VRSetEntWeaponClip(p, cVR_OffHand, 6); DW_WeaponsTest_Place(p, cVR_OffHand); }
			break;
		case 3:
			qc::VRSetEntWeaponClip (Ent (p), G->cVR_OffHand, 6.0f);
			qc::DW_WeaponsTest_Place (Ent (p), G->cVR_OffHand);
			// else if(dw_wt_step == 4) { DW_WeaponsTest_Shoot(p, cVR_OffHand); }
			break;
		case 4:
			qc::DW_WeaponsTest_Shoot (Ent (p), G->cVR_OffHand);
			// else
			// VR_Test_Check(da >= 150 && da <= 188 && db >= 150 && db <= 188, sprintf("the Crystal Lance: 150 to each, through the first (%g, %g)", da, db));
			break;
		default:
			t0 = QI ((da >= 150.0f) && (da <= 188.0f));
			t0 = QI (QF (t0) && (db >= 150.0f));
			t0 = QI (QF (t0) && (db <= 188.0f));
			bi::sprintf (qstr::the_crystal_lance_150_to_each, da, db);
			qc::VR_Test_Check (QF (t0), Str (QI (F (OFS_RETURN))));
			// VR_Test_Verdict();
			qc::VR_Test_Verdict ();
			// remove(dw_wt_a);
			bi::remove (G->dw_wt_a);
			// remove(dw_wt_b);
			bi::remove (G->dw_wt_b);
			// remove(self);
			bi::remove (G->self);
			// return;
			return;
			// dw_wt_step++;
			break;
	}
	G->dw_wt_step = G->dw_wt_step + 1.0f;
	// };
}

// dwell/dw_test.qc:339
void DW_GruntTest_Think ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_GruntTest_Think);
	float k, before, clip, ternary, t1, d1, t2, d2, t0;
	int g_, pr, inst, p, t1_87953;
	// self.nextthink = time + 0.05;
	game::self ().set (&qfields::nextthink, G->time + 0.0500000007f);
	// self.cnt = self.cnt + 1;
	t1_87953 = QCPP_ADDRESS (G->self, fld::cnt, 833735);
	QCPP_STOREP (t1_87953, QI (E (G->self)->cnt + 1.0f));
	// if(self.cnt < 4) { return; }
	if (E (G->self)->cnt < 4.0f)
	{
		return;
	}
	// for(k = 0; k < 2; k++)
	k = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(k < 2.0f))
			break;
		// entity g = dw_gt_g[k];
		g_ = (qc::ArrayGet_dw_gt_g (k), I (OFS_RETURN));
		// entity pr = g.vr_ag_prop;
		pr = E (g_)->vr_ag_prop.ofs ();
		// entity inst = pr.weaponinst;
		inst = E (pr)->weaponinst.ofs ();
		// float before = dw_variant_shots, clip = inst.wi_clip;
		before = G->dw_variant_shots;
		clip = E (inst)->wi_clip;
		// entity oldself = self;
		// self = g;
		{
			const SelfScope selfScope {Ent (g_)};
			// g.enemy = dw_gt_t[k];
			qc::ArrayGet_dw_gt_t (k);
			Ent (g_).set (&qfields::enemy, Ent (I (OFS_RETURN)));
			// pr.vr_ag_hk = 0;
			Ent (pr).set (&qfields::vr_ag_hk, 0.0f);
			// VR_AG_ShootProp(pr);
			qc::VR_AG_ShootProp (Ent (pr));
			// self = oldself;
		}
		// VR_Test_Check(dw_variant_shots == before + 1 && inst.wi_clip == clip - (k ? 6 : 1),
		t0 = G->dw_variant_shots == (before + 1.0f);
		if (QI (t0))
		{
			t1_87953 = QI (E (inst)->wi_clip);
			if (k != 0.0f)
			{
				ternary = 6.0f;
			}
			else
			{
				ternary = 1.0f;
			}
			t1_87953 = QI (QF (t1_87953) == (clip - ternary));
		}
		t0 = t0 && QF (t1_87953);
		// sprintf("%s: Dwell's shot fired (%g shots, clip %g -> %g)", pr.netname, dw_variant_shots - before, clip, inst.wi_clip));
		t1_87953 = QI (G->dw_variant_shots - before);
		bi::sprintf (qstr::s_dwell_s_shot_fired_g, E (pr)->netname.bits (), t1_87953, clip, E (inst)->wi_clip);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// remove(dw_gt_t[k]);
		bi::remove (Ent (QI ((qc::ArrayGet_dw_gt_t (k), F (OFS_RETURN)))));
		// }
		k = k + 1.0f;
	}
	// entity p = self.owner;
	p = E (G->self)->owner.ofs ();
	// entity os = self;
	// self = p;
	{
		const SelfScope selfScope2 {Ent (p)};
		// p.dw_haste_finished = time + 5;
		Ent (p).set (&qfields::dw_haste_finished, G->time + 5.0f);
		// DW_PowerupFrame();
		qc::DW_PowerupFrame (game::self ());
		// float t1 = p.vr_ad_tint, d1 = p.vr_ad_tintden;
		t1 = E (p)->vr_ad_tint;
		d1 = E (p)->vr_ad_tintden;
		// p.dw_berserk_finished = time + 5;
		Ent (p).set (&qfields::dw_berserk_finished, G->time + 5.0f);
		// DW_PowerupFrame();
		qc::DW_PowerupFrame (game::self ());
		// float t2 = p.vr_ad_tint, d2 = p.vr_ad_tintden;
		t2 = E (p)->vr_ad_tint;
		d2 = E (p)->vr_ad_tintden;
		// p.dw_haste_finished = p.dw_berserk_finished = time - 1;
		t0 = G->time - 1.0f;
		Ent (p).set (&qfields::dw_berserk_finished, t0);
		Ent (p).set (&qfields::dw_haste_finished, t0);
		// DW_PowerupFrame();
		qc::DW_PowerupFrame (game::self ());
		// DW_PowerupFrame();
		qc::DW_PowerupFrame (game::self ());
		// self = os;
	}
	// VR_Test_Check(t1 == 255 * 65536 + 255 * 256 && d1 == 10, sprintf("Haste tints yellow (%g, %g)", t1, d1));
	t0 = (t1 == 16776960.0f) && (d1 == 10.0f);
	bi::sprintf (qstr::haste_tints_yellow_g_g, t1, d1);
	qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
	// VR_Test_Check(t2 == 255 * 65536 + 128 * 256 && d2 == 20, sprintf("Haste and Berserk tint orange (%g, %g)", t2, d2));
	t1_87953 = QI (d2 == 20.0f);
	t0 = (t2 == 16744448.0f) && QF (t1_87953);
	bi::sprintf (qstr::haste_and_berserk_tint_orange_g, t2, d2);
	qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
	// VR_Test_Check(!p.vr_ad_tintden && !p.vr_dw_tinted, sprintf("both ended: no tint (%g)", p.vr_ad_tintden));
	t0 = !E (p)->vr_ad_tintden;
	if (QI (t0))
	{
		t1_87953 = QI (!E (p)->vr_dw_tinted);
	}
	t0 = t0 && QF (t1_87953);
	bi::sprintf (qstr::both_ended_no_tint_g, E (p)->vr_ad_tintden);
	qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
	// VR_Test_Verdict();
	qc::VR_Test_Verdict ();
	// remove(self);
	bi::remove (G->self);
	// };
}

// dwell/dw_test.qc:382
void DW_GruntTest (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_GruntTest);
	float k, wid, ternary, t0;
	int g_, inst, pr, t, t1;
	// VR_Test_BeginFlags("dwgrunt", VR_TEST_LOUD);
	qc::VR_Test_BeginFlags (qstr::dwgrunt, G->TRUE_);
	// p.flags = p.flags | FL_GODMODE | FL_NOTARGET;
	t1 = QCPP_ADDRESS (p, fld::flags, 833855);
	QCPP_STOREP (t1,
	             QI ((float)((int)(float)((int)E (p)->flags | (int)G->QVR_VRBITS0_OFFHAND_RELOADING_) |
	                         (int)G->VR_HANDGUARD_MAIN_)));
	// vr_agt_player = p;
	G->vr_agt_player = p;
	// for(k = 0; k < 2; k++)
	k = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(k < 2.0f))
			break;
		// float wid = k ? WID_LIGHTNING : WID_SUPER_SHOTGUN;
		if (k != 0.0f)
		{
			ternary = 11.0f;
		}
		else
		{
			ternary = 5.0f;
		}
		wid = ternary;
		// makevectors(p.angles);
		bi::makevectors (E (p)->angles);
		// entity g = VR_AGT_Spawn(-1, 220 + 140 * k);
		g_ = qc::VR_AGT_Spawn (-1.0f, 220.0f + (140.0f * k)).ofs ();
		// entity inst = WeaponInst_New(0);
		inst = qc::WeaponInst_New (0.0f).ofs ();
		// inst.wi_dwvar = DW_VariantFor(wid);
		Ent (inst).set (&qfields::wi_dwvar, qc::DW_VariantFor (wid));
		// inst.wi_clip = 30;
		t0 = QF (QCPP_ADDRESS (inst, fld::wi_clip, 833882));
		QCPP_STOREP (QI (t0), I (672));
		// VR_AG_Arm(g, wid, 0, inst);
		qc::VR_AG_Arm (Ent (g_), wid, 0.0f, Ent (inst));
		// entity pr = g.vr_ag_prop;
		pr = E (g_)->vr_ag_prop.ofs ();
		// VR_Test_Check(pr && pr.weaponinst == inst && inst.wi_dwvar == DW_VariantFor(wid),
		if (pr)
		{
			t0 = E (pr)->weaponinst.ofs () == inst;
		}
		t0 = QF (pr) && t0;
		if (QI (t0))
		{
			t1 = QI (E (inst)->wi_dwvar);
			t1 = QI (QF (t1) == qc::DW_VariantFor (wid));
		}
		t0 = t0 && QF (t1);
		// sprintf("%s armed: its record and variant kept (variant %g)", DW_VariantName(DW_VariantFor(wid)), inst.wi_dwvar));
		I (OFS_RETURN) = qc::DW_VariantName (qc::DW_VariantFor (wid)).id ();
		bi::sprintf (qstr::s_armed_its_record_and_variant, F (OFS_RETURN), E (inst)->wi_dwvar);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// VR_Test_Check(pr.netname == DW_VariantName(inst.wi_dwvar), sprintf("named %s", pr.netname));
		t0 = E (pr)->netname.bits ();
		t0 = QCPP_SEQ (QI (t0), qc::DW_VariantName (E (inst)->wi_dwvar));
		bi::sprintf (qstr::named_s, E (pr)->netname.bits ());
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// makevectors(g.angles);
		bi::makevectors (E (g_)->angles);
		// dw_gt_g[k] = g;
		qc::ArraySet_dw_gt_g (k, g_);
		// dw_gt_t[k] = VR_Test_Spawn(world, 0, g.origin + v_forward * 128 + '0 0 8', g.angles_y + 180);
		I (OFS_RETURN) = qc::VR_Test_Spawn (G->world,
		                                    0.0f,
		                                    (E (g_)->origin + (G->v_forward * 128.0f)) + glm::vec3 (0.0f, 0.0f, 8.0f),
		                                    E (g_)->angles.y + 180.0f)
		                     .ofs ();
		qc::ArraySet_dw_gt_t (k, QI (F (OFS_RETURN)));
		// DW_WeaponsTest_Hold(dw_gt_t[k], dw_gt_t[k].origin);
		qc::ArrayGet_dw_gt_t (k);
		t0 = F (OFS_RETURN);
		qc::DW_WeaponsTest_Hold (Ent (QI (t0)), E ((qc::ArrayGet_dw_gt_t (k), I (OFS_RETURN)))->origin);
		// }
		k = k + 1.0f;
	}
	// entity t = spawn();
	t = bi::spawn ().ofs ();
	// t.classname = "dw_grunttest";
	Ent (t).set (&qfields::classname, qstr::dw_grunttest);
	// t.owner = p;
	Ent (t).set (&qfields::owner, p);
	// t.think = DW_GruntTest_Think;
	Ent (t).set (&qfields::think, G->DW_GruntTest_Think);
	// t.nextthink = time;
	Ent (t).set (&qfields::nextthink, G->time);
	// };
}

// dwell/dw_test.qc:419
void DW_ModelsTest_Think (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_ModelsTest_Think);
	float data, adOn, t0;
	int p, rotary, ternary, ternary_77503, lance, ternary_77505, ternary_77506, widow;
	bool t1;
	// entity p = self.owner;
	p = self->owner.ofs ();
	// dw_mt_frames = dw_mt_frames + 1;
	G->dw_mt_frames = G->dw_mt_frames + 1.0f;
	// if(dw_mt_frames < 3)
	if (G->dw_mt_frames < 3.0f)
	{
		// self.nextthink = time;
		self.set (&qfields::nextthink, G->time);
		// return;
		return;
	}
	// float data = DW_Data();
	data = qc::DW_Data ();
	// VR_Test_BeginFlags("dwmodels", VR_TEST_LOUD);
	qc::VR_Test_BeginFlags (qstr::dwmodels, G->TRUE_);
	// VR_Test_Check(data, "Dwell's data found (its folder)");
	qc::VR_Test_Check (data, qstr::dwell_s_data_found_its_folder);
	// string rotary = DW_RotaryGauntlet() ? "progs/dw_rotary.mdl#vr" : "progs/dw_shot3.mdl#vr"; // (vr_dw_rotary_gauntlet)
	t0 = qc::DW_RotaryGauntlet () != 0.0f;
	if (QI (t0))
	{
		ternary = qstr::progs_dw_rotary_mdl_vr.id ();
	}
	else
	{
		ternary = qstr::progs_dw_shot3_mdl_vr.id ();
	}
	rotary = ternary;
	// VR_Test_Check(p.weaponmodel == (data ? rotary : WeaponIdToModel(WID_SUPER_SHOTGUN, 0)),
	t0 = E (p)->weaponmodel.bits ();
	if (data != 0.0f)
	{
		ternary_77503 = rotary;
	}
	else
	{
		ternary_77503 = qc::WeaponIdToModel (5.0f, 0.0f).id ();
	}
	t0 = QCPP_SEQ (QI (t0), ternary_77503);
	// sprintf("the Rotary Shotgun drawn as itself (%s)", p.weaponmodel));
	bi::sprintf (qstr::the_rotary_shotgun_drawn_as_itself, E (p)->weaponmodel.bits ());
	qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
	// string lance = DW_LancePole() ? "progs/dw_lance.mdl#vr" : "progs/dw_rail.mdl#vr"; // (vr_dw_lance_pole)
	t0 = qc::DW_LancePole () != 0.0f;
	if (QI (t0))
	{
		ternary_77505 = qstr::progs_dw_lance_mdl_vr.id ();
	}
	else
	{
		ternary_77505 = qstr::progs_dw_rail_mdl_vr.id ();
	}
	lance = ternary_77505;
	// VR_Test_Check(p.weaponmodel2 == (data ? lance : WeaponIdToModel(WID_LIGHTNING, 0)),
	t0 = E (p)->weaponmodel2.bits ();
	t1 = data != 0.0f;
	if (t1)
	{
		ternary_77506 = lance;
	}
	else
	{
		ternary_77506 = qc::WeaponIdToModel (11.0f, 0.0f).id ();
	}
	t0 = QCPP_SEQ (QI (t0), ternary_77506);
	// sprintf("the Crystal Lance drawn as itself (%s)", p.weaponmodel2));
	bi::sprintf (qstr::the_crystal_lance_drawn_as_itself, E (p)->weaponmodel2.bits ());
	qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
	// VR_Test_Check(p.holsterweaponmodel0 == WeaponIdToModel(WID_SHOTGUN, 0),
	t0 = E (p)->holsterweaponmodel0.bits ();
	t0 = QCPP_SEQ (QI (t0), qc::WeaponIdToModel (4.0f, 0.0f));
	// sprintf("the holstered shotgun (the retired Rifle's variant) drawn as ours (%s)", p.holsterweaponmodel0));
	bi::sprintf (qstr::the_holstered_shotgun_the_retired_rifle_2, E (p)->holsterweaponmodel0.bits ());
	qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
	// VR_Test_Check(AD_WeaponModel(WID_SUPER_SHOTGUN, 0, world) == WeaponIdToModel(WID_SUPER_SHOTGUN, 0),
	I (OFS_RETURN) = qc::AD_WeaponModel (5.0f, 0.0f, G->world).id ();
	t0 = F (OFS_RETURN);
	// "a plain super shotgun drawn as ours");
	qc::VR_Test_Check (float (QCPP_SEQ (QI (t0), qc::WeaponIdToModel (5.0f, 0.0f))), qstr::a_plain_super_shotgun_drawn_as);
	// entity widow = WeaponInst_New(WeaponIdToBaseClipSize(WID_SUPER_SHOTGUN));
	widow = qc::WeaponInst_New (qc::WeaponIdToBaseClipSize (5.0f)).ofs ();
	// widow.wi_adup = ad_IT_UPGRADE_SSG;
	Ent (widow).set (&qfields::wi_adup, G->VR_ATT_DAGGER_);
	// float adOn = vr_ad_data && AD_WeaponUpgraded(world, widow, ad_IT_UPGRADE_SSG);
	if (G->vr_ad_data != 0.0f)
	{
		F (OFS_RETURN) = qc::AD_WeaponUpgraded (G->world, Ent (widow), G->VR_ATT_DAGGER_);
	}
	adOn = G->vr_ad_data && F (OFS_RETURN);
	// VR_Test_Check(!adOn || AD_WeaponModel(WID_SUPER_SHOTGUN, 0, widow) == "progs/v_shot3.mdl#vr",
	t0 = !adOn || QCPP_SEQ (qc::AD_WeaponModel (5.0f, 0.0f, Ent (widow)), qstr::progs_v_shot3_mdl_vr);
	// sprintf("AD's Widowmaker still its own (%s)", AD_WeaponModel(WID_SUPER_SHOTGUN, 0, widow)));
	I (OFS_RETURN) = qc::AD_WeaponModel (5.0f, 0.0f, Ent (widow)).id ();
	bi::sprintf (qstr::ad_s_widowmaker_still_its_own, F (OFS_RETURN));
	qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
	// remove(widow);
	bi::remove (Ent (widow));
	// VR_Test_Verdict();
	qc::VR_Test_Verdict ();
	// remove(self);
	bi::remove (self);
	// };
}

// dwell/dw_test.qc:451
void DW_ModelsTest (Ent p, float xRequest)
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_ModelsTest);
	float wid, ternary, t0;
	int t;
	// if(xRequest == 205)
	if (xRequest == 205.0f)
	{
		// DW_WeaponsTest_Give(p);
		qc::DW_WeaponsTest_Give (p);
		// p.weaponmodel = WeaponIdToModel(WID_SUPER_SHOTGUN, 0);
		p.set (&qfields::weaponmodel, qc::WeaponIdToModel (5.0f, 0.0f));
		// p.weaponmodel2 = WeaponIdToModel(WID_LIGHTNING, 0);
		p.set (&qfields::weaponmodel2, qc::WeaponIdToModel (11.0f, 0.0f));
		// dw_mt_frames = 0;
		G->dw_mt_frames = 0.0f;
		// entity t = spawn();
		t = bi::spawn ().ofs ();
		// t.classname = "dw_modelstest";
		Ent (t).set (&qfields::classname, qstr::dw_modelstest);
		// t.owner = p;
		Ent (t).set (&qfields::owner, p);
		// t.think = DW_ModelsTest_Think;
		Ent (t).set (&qfields::think, G->DW_ModelsTest_Think);
		// t.nextthink = time;
		Ent (t).set (&qfields::nextthink, G->time);
		// return;
		return;
	}
	// float wid = xRequest == 206 ? WID_SUPER_SHOTGUN : WID_LIGHTNING;
	if (xRequest == 206.0f)
	{
		ternary = 5.0f;
	}
	else
	{
		ternary = 11.0f;
	}
	wid = ternary;
	// entity os = self;
	// self = p;
	{
		const SelfScope selfScope (p);
		// VR_WeaponUtil_EntAddWeapon(p, wid);
		qc::VR_WeaponUtil_EntAddWeapon (p, wid);
		// VRGiveEntWeapon(p, cVR_MainHand, wid, 0, WeaponIdToBaseClipSize(wid));
		F (OFS_RETURN) = qc::WeaponIdToBaseClipSize (wid);
		qc::VRGiveEntWeapon (p, G->TRUE_, wid, 0.0f, F (OFS_RETURN));
		// p.weaponinst.wi_dwvar = DW_VariantFor(wid);
		t0 = E (p)->weaponinst.bits ();
		F (OFS_RETURN) = qc::DW_VariantFor (wid);
		Ent (QI (t0)).set (&qfields::wi_dwvar, F (OFS_RETURN));
		// VR_Scene_HoldGiven(p, cVR_MainHand);
		qc::VR_Scene_HoldGiven (p, G->TRUE_);
		// p.weaponmodel = WeaponIdToModel(wid, 0); // (as a hand's draw sets it: swapped for Dwell's by AD_SyncWeaponModels)
		p.set (&qfields::weaponmodel, qc::WeaponIdToModel (wid, 0.0f));
		// p.ammo_shells = 100;
		p.set (&qfields::ammo_shells, 100.0f);
		// p.ammo_cells = 100;
		p.set (&qfields::ammo_cells, 100.0f);
		// W_SetCurrentAmmoFor(cVR_MainHand);
		qc::W_SetCurrentAmmoFor (game::self (), G->TRUE_);
		// self = os;
	}
	// bprint(sprintf("dwmodels: %s in the main hand\n", DW_VariantName(DW_VariantFor(wid))));
	bi::bprint (bi::sprintf (qstr::dwmodels_s_in_the_main_hand, qc::DW_VariantName (qc::DW_VariantFor (wid)).bits ()));
	// };
}

// dwell/dw_test.qc:491
void DW_RifleGoneTest (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_RifleGoneTest);
	float n, picks, shotguns, undecodable, c, armed, dwell, rifle, h, t0, t1;
	int g_, pr, ternary, inst;
	// VR_Test_BeginFlags("dwrifle", VR_TEST_LOUD);
	qc::VR_Test_BeginFlags (qstr::dwrifle, G->TRUE_);
	// float n, picks = 0, shotguns = 0, undecodable = 0;
	picks = 0.0f;
	shotguns = 0.0f;
	undecodable = 0.0f;
	// for(n = 0; n < 4000; n++)
	n = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(n < 4000.0f))
			break;
		// float c = VR_AG_PickWeapon();
		c = qc::VR_AG_PickWeapon ();
		// if(c <= 0) { continue; }
		if (c <= 0.0f)
		{
			// picks++;
		}
		else
		{
			picks = picks + 1.0f;
			// if(!VR_AG_Decode(c)) { undecodable++; continue; }
			t0 = qc::VR_AG_Decode (c);
			if (!QI (t0))
			{
				undecodable = undecodable + 1.0f;
				// if(vr_ag_dec_wid == WID_SHOTGUN) { shotguns++; }
			}
			else if (G->vr_ag_dec_wid == 4.0f)
			{
				shotguns = shotguns + 1.0f;
			}
			// }
		}
		n = n + 1.0f;
	}
	// VR_Test_Check(picks > 0 && undecodable == 0, sprintf("the pool: %g weapons in 4000 picks (%g shotguns), every one decoded (%g not)",
	t1 = undecodable == 0.0f;
	t0 = (picks > 0.0f) && t1;
	// picks, shotguns, undecodable));
	bi::sprintf (qstr::the_pool_g_weapons_in_4000, picks, shotguns, undecodable);
	qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
	// vr_agt_player = p;
	G->vr_agt_player = p;
	// float armed = 0, dwell = 0, rifle = 0;
	armed = 0.0f;
	dwell = 0.0f;
	rifle = 0.0f;
	// for(n = 0; n < 48; n++)
	n = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(n < 48.0f))
			break;
		// entity g = VR_AGT_Spawn(0, 200);
		g_ = qc::VR_AGT_Spawn (0.0f, 200.0f).ofs ();
		// for(float h = 0; h < 2; h++)
		h = 0.0f;
		for (;;)
		{
			frame.loop ();
			if (!(h < 2.0f))
				break;
			// pr = h ? g.vr_ag_prop2 : g.vr_ag_prop;
			if (h != 0.0f)
			{
				ternary = E (g_)->vr_ag_prop2.ofs ();
			}
			else
			{
				ternary = E (g_)->vr_ag_prop.ofs ();
			}
			pr = ternary;
			// if(!pr) { continue; }
			if (!pr)
			{
				// armed++;
			}
			else
			{
				armed = armed + 1.0f;
				// if(pr.weaponinst && pr.weaponinst.wi_dwvar) { dwell++; }
				t0 = E (pr)->weaponinst.bits ();
				if (QI (t0))
				{
					t1 = E (E (pr)->weaponinst)->wi_dwvar;
				}
				if (t0 && t1)
				{
					dwell = dwell + 1.0f;
				}
				// if(pr.netname == "Rifle" || strstrofs(pr.model, "dw_rifle", 0) >= 0) { rifle++; }
				t0 = QCPP_SEQ (E (pr)->netname, qstr::rifle);
				if (!QI (t0))
				{
					t1 = bi::strstrofs (E (pr)->model, qstr::dw_rifle, 0.0f) >= 0.0f;
				}
				if (t0 || t1)
				{
					rifle = rifle + 1.0f;
				}
				// }
			}
			h = h + 1.0f;
		}
		// VR_AGT_Remove(g);
		qc::VR_AGT_Remove (Ent (g_));
		// }
		n = n + 1.0f;
	}
	// VR_Test_Check(armed > 0 && dwell == 0 && rifle == 0,
	t0 = (armed > 0.0f) && (dwell == 0.0f);
	t1 = rifle == 0.0f;
	t0 = t0 && t1;
	// sprintf("48 armed from the pool: %g weapons, %g with a Dwell variant, %g the Rifle", armed, dwell, rifle));
	bi::sprintf (qstr::n48_armed_from_the_pool_g, armed, dwell, rifle);
	qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
	// VR_Test_Check(DW_VariantFor(WID_SHOTGUN) == 0 && DW_VRModelOf(WID_SHOTGUN) == "",
	t0 = qc::DW_VariantFor (4.0f) == 0.0f && QCPP_SEQ (qc::DW_VRModelOf (4.0f), qstr::empty);
	// sprintf("a shotgun has no Dwell variant (%g) nor Dwell model (\"%s\")", DW_VariantFor(WID_SHOTGUN), DW_VRModelOf(WID_SHOTGUN)));
	t1 = qc::DW_VariantFor (4.0f);
	I (OFS_RETURN) = qc::DW_VRModelOf (4.0f).id ();
	bi::sprintf (qstr::a_shotgun_has_no_dwell_variant, t1, F (OFS_RETURN));
	qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
	// entity inst = WeaponInst_New(0);
	inst = qc::WeaponInst_New (0.0f).ofs ();
	// inst.wi_dwvar = 3; // (an older save's Rifle record)
	Ent (inst).set (&qfields::wi_dwvar, 3.0f);
	// VR_Test_Check(DW_WeaponModel(WID_SHOTGUN, inst) == "" && VR_AG_NameOf(WID_SHOTGUN, 0, inst) == WeaponNameOf(WID_SHOTGUN, 0),
	t0 = QCPP_SEQ (qc::DW_WeaponModel (4.0f, Ent (inst)), qstr::empty);
	if (QI (t0))
	{
		t1 = qc::VR_AG_NameOf (4.0f, 0.0f, Ent (inst)).bits ();
		t1 = QCPP_SEQ (QI (t1), qc::WeaponNameOf (4.0f, 0.0f));
	}
	t0 = t0 && t1;
	// sprintf("an older save's Rifle record is a plain shotgun: %s", VR_AG_NameOf(WID_SHOTGUN, 0, inst)));
	I (OFS_RETURN) = qc::VR_AG_NameOf (4.0f, 0.0f, Ent (inst)).id ();
	bi::sprintf (qstr::an_older_save_s_rifle_record, F (OFS_RETURN));
	qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
	// remove(inst);
	bi::remove (Ent (inst));
	// VR_Test_Verdict();
	qc::VR_Test_Verdict ();
	// };
}

// dwell/dw_test.qc:537
Ent DW_PickupTest_Make (Ent p, Str xClass, game::Fn xSpawn)
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_PickupTest_Make);
	int os, e;
	// entity os = self;
	os = G->self.ofs ();
	// makevectors('0 1 0' * p.angles_y);
	bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (p)->angles.y);
	// self = spawn();
	G->self = Ent (bi::spawn ().ofs ());
	// self.classname = xClass;
	game::self ().set (&qfields::classname, xClass);
	// setorigin(self, p.origin + v_forward * 64 + '0 0 16');
	bi::setorigin (G->self, (E (p)->origin + (G->v_forward * 64.0f)) + glm::vec3 (0.0f, 0.0f, 16.0f));
	// vr_grab_made = world;
	G->vr_grab_made = G->world;
	// xSpawn();
	QCALLD (xSpawn);
	// entity e = self;
	e = G->self.ofs ();
	// self = os;
	G->self = Ent (os);
	// return e;
	return Ent (e);
}

// dwell/dw_test.qc:551
void DW_PickupTest (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_PickupTest);
	float t1 = F (77524); // (read before written on a path: the VM's slot)
	float touching, k, wid, ternary_77506, vr, ternary_77508, bits, bwid, ternary_77515, bit, ternary_77517, hand,
	    ternary_77519, shells, t4, t5, t9;
	int os, pk, ternary, ternary_77509, w, ternary_77512, b, wp, fp, t0;
	// VR_Test_BeginFlags("dwpickup", VR_TEST_LOUD);
	qc::VR_Test_BeginFlags (qstr::dwpickup, G->TRUE_);
	// entity os = self;
	os = G->self.ofs ();
	// self = p;
	G->self = p;
	// VRGiveEntWeapon(p, cVR_MainHand, WID_FIST, 0, 0);
	qc::VRGiveEntWeapon (p, G->TRUE_, 0.0f, 0.0f, 0.0f);
	// VRGiveEntWeapon(p, cVR_OffHand, WID_FIST, 0, 0);
	qc::VRGiveEntWeapon (p, G->cVR_OffHand, 0.0f, 0.0f, 0.0f);
	// self = os;
	G->self = Ent (os);
	// float touching = p.touchinghand;
	touching = E (p)->touchinghand;
	// p.touchinghand = cVR_FakeHand; // (the body's touch: the first free hand)
	p.set (&qfields::touchinghand, G->VR_ATT_DAGGER_);
	// entity pk = DW_PickupTest_Make(p, "weapon_quad_shotgun", dw_weapon_quad_shotgun);
	pk = qc::DW_PickupTest_Make (p, qstr::weapon_quad_shotgun, G->dw_weapon_quad_shotgun).ofs ();
	// self = pk; other = p; weapon_touch(); self = os;
	G->self = Ent (pk);
	G->other = p;
	qc::weapon_touch ();
	G->self = Ent (os);
	// VR_Test_Check(pk.model == "" && p.weapon == WID_SUPER_SHOTGUN && p.weaponinst.wi_dwvar == DW_VAR_ROTARY,
	t0 = QI (QCPP_SEQ (E (pk)->model, qstr::empty));
	if (t0)
	{
		t1 = E (p)->weapon == 5.0f;
	}
	t0 = QI (QF (t0) && t1);
	if (t0)
	{
		t1 = E (E (p)->weaponinst)->wi_dwvar == G->TRUE_;
	}
	t0 = QI (QF (t0) && t1);
	// sprintf("the map's Rotary Shotgun taken: weapon %g variant %g, pickup %s", p.weapon, p.weaponinst.wi_dwvar,
	t1 = E (p)->weaponinst.bits ();
	// pk.model == "" ? "gone" : "still there"));
	if (QCPP_SEQ (E (pk)->model, qstr::empty))
	{
		ternary = qstr::gone.id ();
	}
	else
	{
		ternary = qstr::still_there.id ();
	}
	bi::sprintf (qstr::the_map_s_rotary_shotgun_taken, E (p)->weapon, E (QI (t1))->wi_dwvar, ternary);
	qc::VR_Test_Check (QF (t0), Str (QI (F (OFS_RETURN))));
	// pk = DW_PickupTest_Make(p, "weapon_railgun", dw_weapon_railgun);
	pk = qc::DW_PickupTest_Make (p, qstr::weapon_railgun, G->dw_weapon_railgun).ofs ();
	// self = pk; other = p; weapon_touch(); self = os;
	G->self = Ent (pk);
	G->other = p;
	qc::weapon_touch ();
	G->self = Ent (os);
	// VR_Test_Check(pk.model == "" && p.weapon2 == WID_LIGHTNING && p.weaponinst2.wi_dwvar == DW_VAR_LANCE,
	t0 = QI (QCPP_SEQ (E (pk)->model, qstr::empty));
	if (t0)
	{
		t1 = E (p)->weapon2 == 11.0f;
	}
	t0 = QI (QF (t0) && t1);
	if (t0)
	{
		t1 = E (E (p)->weaponinst2)->wi_dwvar == G->VR_ATT_DAGGER_;
	}
	t0 = QI (QF (t0) && t1);
	// sprintf("the map's Crystal Lance taken: off hand weapon %g variant %g", p.weapon2, p.weaponinst2.wi_dwvar));
	t1 = E (p)->weaponinst2.bits ();
	bi::sprintf (qstr::the_map_s_crystal_lance_taken, E (p)->weapon2, E (QI (t1))->wi_dwvar);
	qc::VR_Test_Check (QF (t0), Str (QI (F (OFS_RETURN))));
	// p.touchinghand = touching;
	p.set (&qfields::touchinghand, touching);
	// for(k = 0; k < 2; k++)
	k = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(k < 2.0f))
			break;
		// float wid = k == 0 ? WID_SUPER_SHOTGUN : WID_LIGHTNING;
		if (k == 0.0f)
		{
			ternary_77506 = 5.0f;
		}
		else
		{
			ternary_77506 = 11.0f;
		}
		wid = ternary_77506;
		// float vr = k == 0 ? DW_VAR_ROTARY : DW_VAR_LANCE;
		if (k == 0.0f)
		{
			ternary_77508 = G->TRUE_;
		}
		else
		{
			ternary_77508 = G->VR_ATT_DAGGER_;
		}
		vr = ternary_77508;
		// DW_PickupTest_Make(p, "toolgun", k == 0 ? toolgun_dw_rotary : toolgun_dw_lance);
		if (k == 0.0f)
		{
			ternary_77509 = G->toolgun_dw_rotary.num ();
		}
		else
		{
			ternary_77509 = G->toolgun_dw_lance.num ();
		}
		qc::DW_PickupTest_Make (p, qstr::toolgun, game::Fn (ternary_77509));
		// entity w = vr_grab_made;
		w = G->vr_grab_made.ofs ();
		// VR_Test_Check(w != world && w.classname == "thrown_weapon" && w.weapon == wid && w.weaponinst.wi_dwvar == vr &&
		t0 = QI (w != G->world.ofs ());
		if (t0)
		{
			t1 = QCPP_SEQ (E (w)->classname, qstr::thrown_weapon);
		}
		t0 = QI (QF (t0) && t1);
		if (t0)
		{
			t1 = E (w)->weapon == wid;
		}
		t0 = QI (QF (t0) && t1);
		if (t0)
		{
			t1 = E (E (w)->weaponinst)->wi_dwvar == vr;
		}
		t0 = QI (QF (t0) && t1);
		if (t0)
		{
			// w.model == DW_VRModelOf(wid), sprintf("the toolgun's %s laid as a prop: %s, weapon %g variant %g, model %s",
			t1 = E (w)->model.bits ();
			t1 = QCPP_SEQ (QI (t1), qc::DW_VRModelOf (wid));
		}
		t0 = QI (QF (t0) && t1);
		// DW_VariantName(vr), w.classname, w.weapon, w.weaponinst.wi_dwvar, w.model));
		I (OFS_RETURN) = qc::DW_VariantName (vr).id ();
		bi::sprintf (qstr::the_toolgun_s_s_laid_as,
		             F (OFS_RETURN),
		             E (w)->classname.bits (),
		             E (w)->weapon,
		             E (E (w)->weaponinst)->wi_dwvar,
		             E (w)->model.bits ());
		qc::VR_Test_Check (QF (t0), Str (QI (F (OFS_RETURN))));
		// if(k == 0 && w != world)
		t1 = w != G->world.ofs ();
		if ((k == 0.0f) && t1)
		{
			// VR_Test_Check(w.weaponinst.wi_clip == VR_ClipSizeOf(WID_SUPER_SHOTGUN, w.weaponinst),
			t0 = QI (E (E (w)->weaponinst)->wi_clip);
			t0 = QI (QF (t0) == qc::VR_ClipSizeOf (game::self (), 5.0f, E (w)->weaponinst));
			// sprintf("the toolgun's Rotary Shotgun comes loaded: %g", w.weaponinst.wi_clip));
			t1 = E (w)->weaponinst.bits ();
			bi::sprintf (qstr::the_toolgun_s_rotary_shotgun_comes, E (QI (t1))->wi_clip);
			qc::VR_Test_Check (QF (t0), Str (QI (F (OFS_RETURN))));
		}
		// }
		k = k + 1.0f;
	}
	// float bits = MG3_BloodyBits();
	bits = qc::MG3_BloodyBits ();
	// MG3_SetBloodyBits(0);
	qc::MG3_SetBloodyBits (0.0f);
	// for(k = 0; k < 2; k++)
	k = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(k < 2.0f))
			break;
		// DW_PickupTest_Make(p, "toolgun", k == 0 ? toolgun_bloody_sg : toolgun_bloody_ssg);
		if (k == 0.0f)
		{
			ternary_77512 = G->toolgun_bloody_sg.num ();
		}
		else
		{
			ternary_77512 = G->toolgun_bloody_ssg.num ();
		}
		qc::DW_PickupTest_Make (p, qstr::toolgun, game::Fn (ternary_77512));
		// entity b = vr_grab_made;
		b = G->vr_grab_made.ofs ();
		// float bwid = k == 0 ? WID_SHOTGUN : WID_SUPER_SHOTGUN;
		if (k == 0.0f)
		{
			ternary_77515 = 4.0f;
		}
		else
		{
			ternary_77515 = 5.0f;
		}
		bwid = ternary_77515;
		// float bit = k == 0 ? MG3_BLOODY_SG : MG3_BLOODY_SSG;
		if (k == 0.0f)
		{
			ternary_77517 = G->TRUE_;
		}
		else
		{
			ternary_77517 = G->VR_ATT_DAGGER_;
		}
		bit = ternary_77517;
		// VR_Test_Check(b != world && b.classname == "thrown_weapon" && b.weapon == bwid && b.vr_bloody_bit == bit &&
		t0 = QI (b != G->world.ofs ());
		if (t0)
		{
			t1 = QCPP_SEQ (E (b)->classname, qstr::thrown_weapon);
		}
		t0 = QI (QF (t0) && t1);
		if (t0)
		{
			t1 = E (b)->weapon == bwid;
		}
		t0 = QI (QF (t0) && t1);
		if (t0)
		{
			t1 = E (b)->vr_bloody_bit == bit;
		}
		t0 = QI (QF (t0) && t1);
		if (t0)
		{
			// b.model == WeaponIdToModel(bwid, 0), sprintf("the toolgun's %s laid as a prop: %s, weapon %g, bit %g, model %s",
			t1 = E (b)->model.bits ();
			t1 = QCPP_SEQ (QI (t1), qc::WeaponIdToModel (bwid, 0.0f));
		}
		t0 = QI (QF (t0) && t1);
		// b.netname, b.classname, b.weapon, b.vr_bloody_bit, b.model));
		bi::sprintf (qstr::the_toolgun_s_s_laid_as_2,
		             E (b)->netname.bits (),
		             E (b)->classname.bits (),
		             E (b)->weapon,
		             E (b)->vr_bloody_bit,
		             E (b)->model.bits ());
		qc::VR_Test_Check (QF (t0), Str (QI (F (OFS_RETURN))));
		// if(b == world) { continue; }
		if (b == G->world.ofs ())
		{
			// float hand = k == 0 ? cVR_MainHand : cVR_OffHand;
		}
		else
		{
			if (k == 0.0f)
			{
				ternary_77519 = G->TRUE_;
			}
			else
			{
				ternary_77519 = G->cVR_OffHand;
			}
			hand = ternary_77519;
			// self = p;
			G->self = p;
			// VRGiveEntWeapon(p, hand, WID_FIST, 0, 0);
			qc::VRGiveEntWeapon (p, hand, 0.0f, 0.0f, 0.0f);
			// self = os;
			G->self = Ent (os);
			// float shells = p.ammo_shells;
			shells = E (p)->ammo_shells;
			// float* wp = VRGetEntWeaponPtr(p, hand);
			wp = QI (QF (qc::VRGetEntWeaponPtr (p.ofs (), hand)));
			// float* fp = VRGetEntWeaponFlagsPtr(p, hand);
			fp = QI (QF (qc::VRGetEntWeaponFlagsPtr (p.ofs (), hand)));
			// wpnthrow_handtouch_impl(hand, b, p, wp, fp);
			qc::wpnthrow_handtouch_impl (hand, b, p.ofs (), wp, fp);
			// self = os;
			G->self = Ent (os);
			// VR_Test_Check(VRGetEntWeapon(p, hand) == bwid && (MG3_BloodyBits() & bit) && p.ammo_shells > shells,
			t1 = hand != G->cVR_OffHand;
			t5 = E (p)->weapon2 * (hand == G->cVR_OffHand);
			t4 = ((E (p)->weapon * t1) + t5) == bwid;
			if (QI (t4))
			{
				t5 = (float)((int)qc::MG3_BloodyBits () & (int)bit);
			}
			t4 = t4 && t5;
			if (QI (t4))
			{
				t5 = E (p)->ammo_shells > shells;
			}
			t4 = t4 && t5;
			// sprintf("taken: the hand holds %g, bloody bits %g, shells %g -> %g", VRGetEntWeapon(p, hand), MG3_BloodyBits(),
			t9 = (E (p)->weapon * (hand != G->cVR_OffHand)) + (E (p)->weapon2 * (hand == G->cVR_OffHand));
			F (OFS_RETURN) = qc::MG3_BloodyBits ();
			// shells, p.ammo_shells));
			bi::sprintf (qstr::taken_the_hand_holds_g_bloody, t9, F (OFS_RETURN), shells, E (p)->ammo_shells);
			qc::VR_Test_Check (t4, Str (QI (F (OFS_RETURN))));
			// }
		}
		k = k + 1.0f;
	}
	// MG3_SetBloodyBits(bits);
	qc::MG3_SetBloodyBits (bits);
	// VR_Test_Verdict();
	qc::VR_Test_Verdict ();
	// };
}

// dwell/dw_test.qc:624
Ent DW_GateTest_Find (Str xField, Str xValue, Str xClass)
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_GateTest_Find);
	int e, ternary;
	// entity e = world;
	e = G->world.ofs ();
	// while((e = find(e, classname, xClass)))
s834624:
	frame.loop ();
	e = bi::find (Ent (e), fld::classname, xClass).ofs ();
	if (QI (F (OFS_RETURN)))
	{
		// if((xField == "target" ? e.target : e.targetname) == xValue) { return e; }
		if (QCPP_SEQ (xField, qstr::target))
		{
			ternary = E (e)->target.id ();
		}
		else
		{
			ternary = E (e)->targetname.id ();
		}
		if (!QCPP_SEQ (ternary, xValue))
			goto s834624;
		return Ent (e);
	}
	// return world;
	return G->world;
}

// dwell/dw_test.qc:634
void DW_GateTest_Think ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_GateTest_Think);
	float t3 = F (88003); // (read before written on a path: the VM's slot)
	float open, k, t0;
	int p, w1, w2, dest, ternary, t, sheet, ternary_77508, d;
	glm::vec3 mid, from;
	// entity p = self.owner;
	p = E (G->self)->owner.ofs ();
	// entity w1 = DW_GateTest_Find("targetname", "ep1_fakewall", "func_wall");
	w1 = qc::DW_GateTest_Find (qstr::targetname, qstr::ep1_fakewall, qstr::func_wall).ofs ();
	// entity w2 = DW_GateTest_Find("targetname", "ep2_fakewall", "func_wall");
	w2 = qc::DW_GateTest_Find (qstr::targetname, qstr::ep2_fakewall, qstr::func_wall).ofs ();
	// float open = w1 && w2 && w1.solid == SOLID_NOT && w2.solid == SOLID_NOT && !w1.modelindex && !w2.modelindex &&
	t0 = QF (w1) && QF (w2);
	if (QI (t0))
	{
		t3 = E (w1)->solid == G->cVR_OffHand;
	}
	t0 = t0 && t3;
	if (QI (t0))
	{
		t3 = E (w2)->solid == G->cVR_OffHand;
	}
	t0 = t0 && t3;
	if (QI (t0))
	{
		t3 = !E (w1)->modelindex;
	}
	t0 = t0 && t3;
	if (QI (t0))
	{
		t3 = !E (w2)->modelindex;
	}
	t0 = t0 && t3;
	if (QI (t0))
	{
		// !w1.cu_buddy && !w2.cu_buddy;
		t3 = QCPP_ENOT (E (w1)->cu_buddy);
	}
	t0 = t0 && t3;
	if (QI (t0))
	{
		t3 = QCPP_ENOT (E (w2)->cu_buddy);
	}
	open = t0 && t3;
	// if(!open && time < dw_gt_until)
	if ((!open) && (G->time < G->dw_gt_until))
	{
		// self.nextthink = time + 0.1;
		game::self ().set (&qfields::nextthink, G->time + 0.100000001f);
		// return;
		return;
	}
	// VR_Test_Check(open, sprintf("the corridors' walls toggled away (solid %g, %g)", w1.solid, w2.solid));
	bi::sprintf (qstr::the_corridors_walls_toggled_away_solid, E (w1)->solid, E (w2)->solid);
	qc::VR_Test_Check (open, Str (QI (F (OFS_RETURN))));
	// for(k = 1; k <= 2; k++)
	k = 1.0f;
	for (;;)
	{
		frame.loop ();
		if (!(k <= 2.0f))
			break;
		// string dest = k == 1 ? "ep1_tunneltele" : "ep2_tunneltele";
		if (k == 1.0f)
		{
			ternary = qstr::ep1_tunneltele.id ();
		}
		else
		{
			ternary = qstr::ep2_tunneltele.id ();
		}
		dest = ternary;
		// entity t = DW_GateTest_Find("target", dest, "trigger_teleport");
		t = qc::DW_GateTest_Find (qstr::target, Str (dest), qstr::trigger_teleport).ofs ();
		// entity sheet = DW_GateTest_Find("targetname", k == 1 ? "ep1_portal" : "ep2_portal", "func_fade");
		if (k == 1.0f)
		{
			ternary_77508 = qstr::ep1_portal.id ();
		}
		else
		{
			ternary_77508 = qstr::ep2_portal.id ();
		}
		sheet = qc::DW_GateTest_Find (qstr::targetname, Str (ternary_77508), qstr::func_fade).ofs ();
		// entity d = find(world, targetname, dest);
		d = bi::find (G->world, fld::targetname, Str (dest)).ofs ();
		// if(!t || !sheet || !d)
		t0 = QCPP_ENOT (t) || QCPP_ENOT (sheet);
		if (t0 || QCPP_ENOT (d))
		{
			// VR_Test_Check(FALSE, sprintf("episode %g's teleporter, portal sheet and destination found", k));
			bi::sprintf (qstr::episode_g_s_teleporter_portal_sheet, k);
			qc::VR_Test_Check (G->cVR_OffHand, Str (QI (F (OFS_RETURN))));
			// continue;
			// vector mid = (t.absmin + t.absmax) * 0.5;
		}
		else
		{
			mid = (E (t)->absmin + E (t)->absmax) * 0.5f;
			// vector from = (sheet.absmin + sheet.absmax) * 0.5;
			from = (E (sheet)->absmin + E (sheet)->absmax) * 0.5f;
			// from_z = mid_z = t.absmin_z + 24 + 2; // (standing height: the hull's bottom on the floor)
			mid.z = (E (t)->absmin.z + 24.0f) + 2.0f;
			from.z = mid.z;
			// tracebox(from, VEC_HULL_MIN, VEC_HULL_MAX, mid, FALSE, p);
			bi::tracebox (from, G->VEC_HULL_MIN_, G->VEC_HULL_MAX_, mid, G->cVR_OffHand, Ent (p));
			// VR_Test_Check(trace_fraction >= 1 || trace_ent == t, sprintf("episode %g: walkable from the portal to its "
			t0 = (G->trace_fraction >= 1.0f) || (G->trace_ent.ofs () == t);
			// trace_ent.classname, trace_ent.owner.classname));
			bi::sprintf (qstr::episode_g_walkable_from_the_portal,
			             k,
			             from,
			             mid,
			             G->trace_endpos,
			             E (G->trace_ent)->classname.bits (),
			             E (E (G->trace_ent)->owner)->classname.bits ());
			qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
			// VR_Test_Check(!(t.cu_customflags & cu_CFL_LOCKED), sprintf("episode %g's teleporter unlocked", k));
			t0 = !(float)((int)E (t)->cu_customflags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_);
			bi::sprintf (qstr::episode_g_s_teleporter_unlocked, k);
			qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
			// setorigin(p, mid);
			bi::setorigin (Ent (p), mid);
			// p.velocity = '0 0 0';
			Ent (p).set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
			// entity os = self;
			// self = t; other = p;
			{
				const SelfScope selfScope {Ent (t)};
				G->other = Ent (p);
				// t.touch();
				QCALLD (E (t)->touch);
				// self = os;
			}
			// VR_Test_Check(vlen(p.origin - d.origin) < 64, sprintf("episode %g's teleporter took the player to %v (%v)", k,
			t0 = qbi::vlen (E (p)->origin - E (d)->origin) < 64.0f;
			// d.origin, p.origin));
			bi::sprintf (qstr::episode_g_s_teleporter_took_the, k, E (d)->origin, E (p)->origin);
			qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
			// }
		}
		k = k + 1.0f;
	}
	// VR_Test_Verdict();
	qc::VR_Test_Verdict ();
	// remove(self);
	bi::remove (G->self);
	// };
}

// dwell/dw_test.qc:681
void DW_GateTest (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_GateTest);
	float t1 = F (88003); // (read before written on a path: the VM's slot)
	float k, t0;
	int r1, r2, ped, ternary, t;
	// VR_Test_BeginFlags("dwgate", VR_TEST_LOUD);
	qc::VR_Test_BeginFlags (qstr::dwgate, G->TRUE_);
	// entity r1 = DW_GateTest_Find("targetname", "rune1_set", "trigger_relay");
	r1 = qc::DW_GateTest_Find (qstr::targetname, qstr::rune1_set, qstr::trigger_relay).ofs ();
	// entity r2 = DW_GateTest_Find("targetname", "rune2_set", "trigger_relay");
	r2 = qc::DW_GateTest_Find (qstr::targetname, qstr::rune2_set, qstr::trigger_relay).ofs ();
	// VR_Test_Check(r1 && r2 && !(r1.cu_customflags & cu_CFL_LOCKED) && !(r2.cu_customflags & cu_CFL_LOCKED),
	t0 = QF (r1) && QF (r2);
	if (QI (t0))
	{
		t1 = !(float)((int)E (r1)->cu_customflags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_);
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		t1 = !(float)((int)E (r2)->cu_customflags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_);
	}
	// "the pedestals' relays unlocked by the spawn point's targets (start1_targets)");
	qc::VR_Test_Check (float (t0 && t1), qstr::the_pedestals_relays_unlocked_by_the);
	// for(k = 1; k <= 2; k++)
	k = 1.0f;
	for (;;)
	{
		frame.loop ();
		if (!(k <= 2.0f))
			break;
		// entity ped = DW_GateTest_Find("target", k == 1 ? "rune1_set" : "rune2_set", "trigger_once");
		if (k == 1.0f)
		{
			ternary = qstr::rune1_set.id ();
		}
		else
		{
			ternary = qstr::rune2_set.id ();
		}
		ped = qc::DW_GateTest_Find (qstr::target, Str (ternary), qstr::trigger_once).ofs ();
		// VR_Test_Check(ped != world, sprintf("rune %g's pedestal found", k));
		t0 = ped != G->world.ofs ();
		bi::sprintf (qstr::rune_g_s_pedestal_found, k);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// if(!ped) { continue; }
		if (!ped)
		{
			// entity os = self;
		}
		else
		{
			// self = ped; other = p;
			const SelfScope selfScope {Ent (ped)};
			G->other = p;
			// ped.touch();
			QCALLD (E (ped)->touch);
			// self = os;
			// }
		}
		k = k + 1.0f;
	}
	// dw_gt_until = time + 10;
	G->dw_gt_until = G->time + 10.0f;
	// entity t = spawn();
	t = bi::spawn ().ofs ();
	// t.classname = "dw_gatetest";
	Ent (t).set (&qfields::classname, qstr::dw_gatetest);
	// t.owner = p;
	Ent (t).set (&qfields::owner, p);
	// t.think = DW_GateTest_Think;
	Ent (t).set (&qfields::think, G->DW_GateTest_Think);
	// t.nextthink = time + 0.1;
	Ent (t).set (&qfields::nextthink, G->time + 0.100000001f);
	// };
}

// dwell/dw_test.qc:712
void DW_KamiTest_Think (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_KamiTest_Think);
	float t1 = F (88003); // (read before written on a path: the VM's slot)
	int p, k, t0;
	// entity p = self.owner;
	p = self->owner.ofs ();
	// entity k = dw_kt_kami;
	k = G->dw_kt_kami.ofs ();
	// if(k.classname == "monster_kamikaze" && k.takedamage != DAMAGE_NO && time < dw_kt_born + 15)
	t0 = QI (QCPP_SEQ (E (k)->classname, qstr::monster_kamikaze));
	if (t0)
	{
		t1 = E (k)->takedamage != G->cVR_OffHand;
	}
	t0 = QI (QF (t0) && t1);
	if (t0)
	{
		t1 = G->time < (G->dw_kt_born + 15.0f);
	}
	if (QF (t0) && t1)
	{
		// dw_kt_last = vlen(VR_AI_Origin(p) - k.origin);
		QSETV (OFS_RETURN, qc::VR_AI_Origin (self, Ent (p)));
		G->dw_kt_last = qbi::vlen (QV (OFS_RETURN) - E (k)->origin);
		// self.nextthink = time + 0.05;
		self.set (&qfields::nextthink, G->time + 0.0500000007f);
		// return;
		return;
	}
	// if(!self.cnt) // (dead: its burst follows 0.05 s later, dw_kami_die; the verdict 0.3 s on)
	if (!QI (self->cnt))
	{
		// self.cnt = 1;
		self.set (&qfields::cnt, 1.0f);
		// self.ltime = time;
		self.set (&qfields::ltime, G->time);
		// self.nextthink = time + 0.3;
		self.set (&qfields::nextthink, G->time + 0.300000012f);
		// return;
		return;
	}
	// VR_Test_Check(self.ltime >= dw_kt_born + 0.5, sprintf("it chased first: burst %.2f s after it was made, %g units away",
	t0 = QI (self->ltime >= (G->dw_kt_born + 0.5f));
	// self.ltime - dw_kt_born, dw_kt_far));
	bi::sprintf (qstr::it_chased_first_burst_2f_s, self->ltime - G->dw_kt_born, G->dw_kt_far);
	qc::VR_Test_Check (QF (t0), Str (QI (F (OFS_RETURN))));
	// VR_Test_Check(self.ltime < dw_kt_born + 15, "it burst within 15 s");
	qc::VR_Test_Check (float (self->ltime < (G->dw_kt_born + 15.0f)), qstr::it_burst_within_15_s);
	// VR_Test_Check(dw_kt_last < 100, sprintf("it burst near the player: %.0f units from him", dw_kt_last));
	t0 = QI (G->dw_kt_last < 100.0f);
	bi::sprintf (qstr::it_burst_near_the_player_0f, G->dw_kt_last);
	qc::VR_Test_Check (QF (t0), Str (QI (F (OFS_RETURN))));
	// VR_Test_Check(dw_boom_count > dw_kt_booms, sprintf("its explosion drawn (%g explosions)", dw_boom_count - dw_kt_booms));
	t0 = QI (G->dw_boom_count > G->dw_kt_booms);
	bi::sprintf (qstr::its_explosion_drawn_g_explosions, G->dw_boom_count - G->dw_kt_booms);
	qc::VR_Test_Check (QF (t0), Str (QI (F (OFS_RETURN))));
	// VR_Test_Verdict();
	qc::VR_Test_Verdict ();
	// remove(self);
	bi::remove (self);
	// };
}

// dwell/dw_test.qc:739
void DW_KamiTest (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_KamiTest);
	float yaw, best, bestYaw, t0;
	int os, t;
	glm::vec3 v0, v1;
	// VR_Test_BeginFlags("dwkami", VR_TEST_LOUD);
	qc::VR_Test_BeginFlags (qstr::dwkami, G->TRUE_);
	// float yaw, best = 0, bestYaw = 0;
	best = 0.0f;
	bestYaw = 0.0f;
	// for(yaw = 0; yaw < 360; yaw += 45)
	yaw = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(yaw < 360.0f))
			break;
		// tracebox(p.origin, '-16 -16 -24', '16 16 24', p.origin + DW_Yaw(yaw) * 600, TRUE, p);
		v0 = E (p)->origin;
		v1 = qc::DW_Yaw (yaw) * 600.0f;
		bi::tracebox (E (p)->origin, glm::vec3 (-16.0f, -16.0f, -24.0f), glm::vec3 (16.0f, 16.0f, 24.0f), v0 + v1, G->TRUE_, p);
		// if(trace_fraction * 600 > best) { best = trace_fraction * 600; bestYaw = yaw; }
		if ((G->trace_fraction * 600.0f) > best)
		{
			best = G->trace_fraction * 600.0f;
			bestYaw = yaw;
		}
		// }
		yaw = yaw + 45.0f;
	}
	// dw_kt_far = min(500, best - 32);
	G->dw_kt_far = qbi::min_ (500.0f, best - 32.0f);
	// VR_Test_Check(dw_kt_far >= 250, sprintf("room for the chase: %g units clear at yaw %g", best, bestYaw));
	t0 = G->dw_kt_far >= 250.0f;
	bi::sprintf (qstr::room_for_the_chase_g_units, best, bestYaw);
	qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
	// entity os = self;
	os = G->self.ofs ();
	// self = spawn();
	G->self = Ent (bi::spawn ().ofs ());
	// setorigin(self, p.origin + DW_Yaw(bestYaw) * dw_kt_far);
	v0 = E (p)->origin;
	QSETV (OFS_RETURN, qc::DW_Yaw (bestYaw));
	bi::setorigin (G->self, v0 + (QV (OFS_RETURN) * G->dw_kt_far));
	// self.angles = '0 1 0' * (bestYaw + 180);
	v0 = glm::vec3 (0.0f, 1.0f, 0.0f) * (bestYaw + 180.0f);
	game::self ().set (&qfields::angles, v0);
	// dw_monster_kamikaze();
	qc::dw_monster_kamikaze ();
	// dw_kt_kami = self;
	G->dw_kt_kami = G->self;
	// self = os;
	G->self = Ent (os);
	// dw_kt_born = time;
	G->dw_kt_born = G->time;
	// dw_kt_booms = dw_boom_count;
	G->dw_kt_booms = G->dw_boom_count;
	// dw_kt_last = dw_kt_far;
	G->dw_kt_last = G->dw_kt_far;
	// entity t = spawn();
	t = bi::spawn ().ofs ();
	// t.classname = "dw_kamitest";
	Ent (t).set (&qfields::classname, qstr::dw_kamitest);
	// t.owner = p;
	Ent (t).set (&qfields::owner, p);
	// t.think = DW_KamiTest_Think;
	Ent (t).set (&qfields::think, G->DW_KamiTest_Think);
	// t.nextthink = time + 0.5; // (its start, walkmonster_start's, has given it its damage by then)
	Ent (t).set (&qfields::nextthink, G->time + 0.5f);
	// };
}

// dwell/dw_test.qc:772
void DW_StuckTest_Think (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_StuckTest_Think);
	float inside, t0, t1;
	int p, b;
	// entity p = self.owner;
	p = self->owner.ofs ();
	// entity b = self.enemy;
	b = self->enemy.ofs ();
	// float inside = p.absmin_x < b.absmax_x && p.absmax_x > b.absmin_x && p.absmin_y < b.absmax_y &&
	t1 = E (b)->absmax.x;
	t0 = E (p)->absmin.x < t1;
	if (QI (t0))
	{
		t1 = E (p)->absmax.x > E (b)->absmin.x;
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		t1 = E (p)->absmin.y < E (b)->absmax.y;
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		// p.absmax_y > b.absmin_y && p.absmin_z < b.absmax_z && p.absmax_z > b.absmin_z;
		t1 = E (p)->absmax.y > E (b)->absmin.y;
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		t1 = E (p)->absmin.z < E (b)->absmax.z;
	}
	inside = (t0 && t1) && E (p)->absmax.z > E (b)->absmin.z;
	// if(inside && time < dw_st_until)
	if (inside && (G->time < G->dw_st_until))
	{
		// self.nextthink = time + 0.05;
		self.set (&qfields::nextthink, G->time + 0.0500000007f);
		// return;
		return;
	}
	// VR_Test_Check(!inside, sprintf("the player put out of its box: at %v, its box %v to %v", p.origin, b.absmin, b.absmax));
	t0 = !inside;
	bi::sprintf (qstr::the_player_put_out_of_its, E (p)->origin, E (b)->absmin, E (b)->absmax);
	qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
	// tracebox(p.origin, p.mins, p.maxs, p.origin, FALSE, p);
	bi::tracebox (E (p)->origin, E (p)->mins, E (p)->maxs, E (p)->origin, G->cVR_OffHand, Ent (p));
	// VR_Test_Check(!trace_startsolid, sprintf("he is free there (in %s)", trace_ent.classname));
	t0 = !G->trace_startsolid;
	bi::sprintf (qstr::he_is_free_there_in_s, E (G->trace_ent)->classname.bits ());
	qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
	// VR_Test_Check(vlen(p.origin - dw_st_from) < 240, sprintf("moved %.0f units: just outside it", vlen(p.origin - dw_st_from)));
	t0 = qbi::vlen (E (p)->origin - G->dw_st_from) < 240.0f;
	F (OFS_RETURN) = qbi::vlen (E (p)->origin - G->dw_st_from);
	bi::sprintf (qstr::moved_0f_units_just_outside_it, F (OFS_RETURN));
	qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
	// VR_Test_Verdict();
	qc::VR_Test_Verdict ();
	// remove(self);
	bi::remove (self);
	// };
}

// dwell/dw_test.qc:791
void DW_StuckTest (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_StuckTest);
	int b, t;
	// VR_Test_BeginFlags("dwstuck", VR_TEST_LOUD);
	qc::VR_Test_BeginFlags (qstr::dwstuck, G->TRUE_);
	// entity b = find(world, classname, "monster_d2boss");
	b = bi::find (G->world, fld::classname, qstr::monster_d2boss).ofs ();
	// VR_Test_Check(b != world, "the map's Sculptor found");
	qc::VR_Test_Check (float (b != G->world.ofs ()), qstr::the_map_s_sculptor_found);
	// if(!b) { VR_Test_Verdict(); return; }
	if (!b)
	{
		qc::VR_Test_Verdict ();
		return;
	}
	// DW_D2_FightBox(b);
	qc::DW_D2_FightBox (Ent (b));
	// b.think = dw_d2_think;
	Ent (b).set (&qfields::think, G->dw_d2_think);
	// b.nextthink = time + 0.1;
	Ent (b).set (&qfields::nextthink, G->time + 0.100000001f);
	// dw_st_from = b.origin + '60 0 0';
	G->dw_st_from = E (b)->origin + glm::vec3 (60.0f, 0.0f, 0.0f);
	// setorigin(p, dw_st_from);
	bi::setorigin (p, G->dw_st_from);
	// p.velocity = '0 0 0';
	p.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	// dw_st_until = time + 3;
	G->dw_st_until = G->time + 3.0f;
	// entity t = spawn();
	t = bi::spawn ().ofs ();
	// t.classname = "dw_stucktest";
	Ent (t).set (&qfields::classname, qstr::dw_stucktest);
	// t.owner = p;
	Ent (t).set (&qfields::owner, p);
	// t.enemy = b;
	Ent (t).set (&qfields::enemy, Ent (b));
	// t.think = DW_StuckTest_Think;
	Ent (t).set (&qfields::think, G->DW_StuckTest_Think);
	// t.nextthink = time + 0.05;
	Ent (t).set (&qfields::nextthink, G->time + 0.0500000007f);
	// };
}

// dwell/dw_test.qc:817
void DW_LanceTest_Think ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_LanceTest_Think);
	float t0;
	int p, os;
	// entity p = self.owner;
	p = E (G->self)->owner.ofs ();
	// dw_lt_frames = dw_lt_frames + 1;
	G->dw_lt_frames = G->dw_lt_frames + 1.0f;
	// entity os = self;
	os = G->self.ofs ();
	// if(dw_lt_frames == 3)
	if (G->dw_lt_frames == 3.0f)
	{
		// VR_Test_BeginFlags("dwlance", VR_TEST_LOUD);
		qc::VR_Test_BeginFlags (qstr::dwlance, G->TRUE_);
		// VR_Test_Check(DW_Data(), "Dwell's data found (its folder)");
		qc::VR_Test_Check (qc::DW_Data (), qstr::dwell_s_data_found_its_folder);
		// VR_Test_Check(p.weaponmodel == "progs/dw_lance.mdl#vr", sprintf("the Lance drawn as a lance (%s)", p.weaponmodel));
		t0 = QCPP_SEQ (E (p)->weaponmodel, qstr::progs_dw_lance_mdl_vr);
		bi::sprintf (qstr::the_lance_drawn_as_a_lance, E (p)->weaponmodel.bits ());
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// self = p;
		G->self = Ent (p);
		// VR_Test_Check(DW_LanceHeld(cVR_MainHand), "its blow the crystal head's (DW_LanceMelee)");
		qc::VR_Test_Check (qc::DW_LanceHeld (game::self (), G->TRUE_), qstr::its_blow_the_crystal_head_s);
		// self = os;
		G->self = Ent (os);
		// cvar_set("vr_dw_lance_pole", "0");
		bi::cvar_set (qstr::vr_dw_lance_pole, qstr::n0);
		// p.weaponmodel = WeaponIdToModel(WID_LIGHTNING, 0); // (as a hand's draw sets it: swapped by AD_SyncWeaponModels)
		I (OFS_RETURN) = qc::WeaponIdToModel (11.0f, 0.0f).id ();
		Ent (p).set (&qfields::weaponmodel, game::Str (I (OFS_RETURN)));
		// else if(dw_lt_frames == 6)
	}
	else if (G->dw_lt_frames == 6.0f)
	{
		// VR_Test_Check(p.weaponmodel == "progs/dw_rail.mdl#vr", sprintf("vr_dw_lance_pole 0: the pistol (%s)", p.weaponmodel));
		t0 = QCPP_SEQ (E (p)->weaponmodel, qstr::progs_dw_rail_mdl_vr);
		bi::sprintf (qstr::vr_dw_lance_pole_0_the, E (p)->weaponmodel.bits ());
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// self = p;
		G->self = Ent (p);
		// VR_Test_Check(!DW_LanceHeld(cVR_MainHand), "vr_dw_lance_pole 0: the gun's club");
		qc::VR_Test_Check (float (!qc::DW_LanceHeld (game::self (), G->TRUE_)), qstr::vr_dw_lance_pole_0_the_2);
		// self = os;
		G->self = Ent (os);
		// cvar_set("vr_dw_lance_pole", ftos(dw_lt_was));
		bi::cvar_set (qstr::vr_dw_lance_pole, Str (QI (bi::ftos (G->dw_lt_was).bits ())));
		// VR_Test_Verdict();
		qc::VR_Test_Verdict ();
		// remove(self);
		bi::remove (G->self);
		// return;
		return;
	}
	// self.nextthink = time;
	game::self ().set (&qfields::nextthink, G->time);
	// };
}

// dwell/dw_test.qc:847
void DW_LanceTest (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_LanceTest);
	int t;
	// dw_lt_was = cvar("vr_dw_lance_pole");
	G->dw_lt_was = bi::cvar (qstr::vr_dw_lance_pole);
	// cvar_set("vr_dw_lance_pole", "1");
	bi::cvar_set (qstr::vr_dw_lance_pole, qstr::n1);
	// DW_ModelsTest(p, 207);
	qc::DW_ModelsTest (p, 207.0f);
	// dw_lt_frames = 0;
	G->dw_lt_frames = 0.0f;
	// entity t = spawn();
	t = bi::spawn ().ofs ();
	// t.classname = "dw_lancetest";
	Ent (t).set (&qfields::classname, qstr::dw_lancetest);
	// t.owner = p;
	Ent (t).set (&qfields::owner, p);
	// t.think = DW_LanceTest_Think;
	Ent (t).set (&qfields::think, G->DW_LanceTest_Think);
	// t.nextthink = time;
	Ent (t).set (&qfields::nextthink, G->time);
	// };
}

// dwell/dw_test.qc:871
void DW_ChargeTest_Place (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_ChargeTest_Place);
	glm::vec3 src, dir;
	// entity os = self;
	// self = p;
	{
		const SelfScope selfScope (p);
		// vector src = VRGetMuzzlePos(cVR_MainHand);
		src = (E (G->self)->muzzlepos * 1.0f) + (E (G->self)->offmuzzlepos * 0.0f);
		// vector dir = VRGetWeaponFireRotFwd(cVR_MainHand);
		dir = qc::VRGetWeaponFireRotFwd (game::self (), G->TRUE_);
		// self = os;
	}
	// DW_WeaponsTest_Hold(dw_ct_a, src + dir * 64);
	qc::DW_WeaponsTest_Hold (G->dw_ct_a, src + (dir * 64.0f));
	// };
}

// dwell/dw_test.qc:881
void DW_ChargeTest_End (Ent self, Ent)
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_ChargeTest_End);
	// dw_lc_test = dw_lc_test_press = 0;
	G->dw_lc_test_press = 0.0f;
	G->dw_lc_test = 0.0f;
	// localcmd(sprintf("tune vr_dw_lance_charge %g\n", dw_ct_was)); // (a tunable: set by `tune`)
	bi::localcmd (bi::sprintf (qstr::tune_vr_dw_lance_charge_g, G->dw_ct_was));
	// cvar_set("vr_dw_lance_pole", ftos(dw_lt_was));
	bi::cvar_set (qstr::vr_dw_lance_pole, Str (QI (bi::ftos (G->dw_lt_was).bits ())));
	// VR_Test_Verdict();
	qc::VR_Test_Verdict ();
	// remove(dw_ct_a);
	bi::remove (G->dw_ct_a);
	// remove(self);
	bi::remove (self);
	// };
}

// dwell/dw_test.qc:891
void DW_ChargeTest_Think ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_ChargeTest_Think);
	float t1 = F (88003); // (read before written on a path: the VM's slot)
	float dmg, shots;
	int p, t0;
	// entity p = self.owner;
	p = E (G->self)->owner.ofs ();
	// self.nextthink = time;
	game::self ().set (&qfields::nextthink, G->time);
	// dw_ct_frames++;
	G->dw_ct_frames = G->dw_ct_frames + 1.0f;
	// if(dw_ct_frames > 1500)
	if (G->dw_ct_frames > 1500.0f)
	{
		// VR_Test_Check(FALSE, sprintf("timed out (step %g)", dw_ct_step));
		bi::sprintf (qstr::timed_out_step_g, G->dw_ct_step);
		qc::VR_Test_Check (G->cVR_OffHand, Str (QI (F (OFS_RETURN))));
		// DW_ChargeTest_End(p);
		qc::DW_ChargeTest_End (game::self (), Ent (p));
		// return;
		return;
	}
	// if(!dw_ct_a.takedamage) { return; } // (its monster start: a frame or two)
	if (!QI (E (G->dw_ct_a)->takedamage))
	{
		return;
	}
	// float dmg = 1000 - dw_ct_a.health;
	dmg = 1000.0f - E (G->dw_ct_a)->health;
	// float shots = dw_variant_shots - dw_ct_shots;
	shots = G->dw_variant_shots - G->dw_ct_shots;
	// if(dw_ct_step == 0)
	if (G->dw_ct_step == 0.0f)
	{
		// VR_Test_BeginFlags("dwcharge", VR_TEST_LOUD);
		qc::VR_Test_BeginFlags (qstr::dwcharge, G->TRUE_);
		// entity os = self;
		// self = p;
		{
			const SelfScope selfScope {Ent (p)};
			// VR_Test_Check(DW_LanceCharged(cVR_MainHand), "the Lance in the main hand charges its shots");
			qc::VR_Test_Check (qc::DW_LanceCharged (game::self (), G->TRUE_), qstr::the_lance_in_the_main_hand);
			// self = os;
		}
		// localcmd("tune vr_dw_lance_charge 1\n");
		bi::localcmd (qstr::tune_vr_dw_lance_charge_1);
		// dw_lc_test = 1;
		G->dw_lc_test = 1.0f;
		// dw_lc_test_press = 0;
		G->dw_lc_test_press = 0.0f;
		// DW_ChargeTest_Place(p);
		qc::DW_ChargeTest_Place (Ent (p));
		// dw_ct_cells = p.ammo_cells;
		G->dw_ct_cells = E (p)->ammo_cells;
		// dw_ct_shots = dw_variant_shots;
		G->dw_ct_shots = G->dw_variant_shots;
		// dw_ct_starts = dw_lc_starts;
		G->dw_ct_starts = G->dw_lc_starts;
		// dw_ct_cancels = dw_lc_cancels;
		G->dw_ct_cancels = G->dw_lc_cancels;
		// dw_ct_fires = dw_lc_fires;
		G->dw_ct_fires = G->dw_lc_fires;
		// dw_ct_step = 1;
		G->dw_ct_step = 1.0f;
		// };
		return;
	}
	// else if(dw_ct_step == 1) // (its refire over: it may attack)
	if (G->dw_ct_step == 1.0f)
	{
		// if(time < p.attack_finished || cvar_hget(cvarh_vr_dw_lance_charge) != 1) { return; }
		t0 = QI (G->time < E (p)->attack_finished);
		if (!t0)
		{
			t1 = qbi::cvar_hget (G->cvarh_vr_dw_lance_charge) != 1.0f;
		}
		if (QF (t0) || t1)
		{
			return;
		}
		// dw_lc_test_press = 1;
		G->dw_lc_test_press = 1.0f;
		// dw_ct_step = 2;
		G->dw_ct_step = 2.0f;
		// };
		return;
	}
	// else if(dw_ct_step == 2)
	if (G->dw_ct_step == 2.0f)
	{
		// if(p.dw_lc1 < 0.5) { return; }
		if (E (p)->dw_lc1 < 0.5f)
		{
			return;
		}
		// VR_Test_Check(dw_lc_starts == dw_ct_starts + 1 && fabs(time - p.dw_lc_s1 - 0.5) <= 0.03,
		t0 = QI (G->dw_lc_starts == (G->dw_ct_starts + 1.0f));
		if (t0)
		{
			t1 = qbi::fabs ((G->time - E (p)->dw_lc_s1) - 0.5f) <= 0.0299999993f;
		}
		t0 = QI (QF (t0) && t1);
		// sprintf("charge time 1: half charged %.3f s after it began (0.5; charges begun %g)", time - p.dw_lc_s1,
		// dw_lc_starts - dw_ct_starts));
		bi::sprintf (qstr::charge_time_1_half_charged_3f, G->time - E (p)->dw_lc_s1, G->dw_lc_starts - G->dw_ct_starts);
		qc::VR_Test_Check (QF (t0), Str (QI (F (OFS_RETURN))));
		// dw_lc_test_press = 0;
		G->dw_lc_test_press = 0.0f;
		// dw_ct_step = 3;
		G->dw_ct_step = 3.0f;
		// };
		return;
	}
	// else if(dw_ct_step == 3)
	if (G->dw_ct_step == 3.0f)
	{
		// if(p.dw_lc1 > 0) { return; }
		if (E (p)->dw_lc1 > 0.0f)
		{
			return;
		}
		// VR_Test_Check(dw_lc_cancels == dw_ct_cancels + 1 && dw_lc_fires == dw_ct_fires,
		t0 = QI ((G->dw_lc_cancels == (G->dw_ct_cancels + 1.0f)) && (G->dw_lc_fires == G->dw_ct_fires));
		// sprintf("let go at half charge: a charge let go short (%g), none fired (%g)", dw_lc_cancels - dw_ct_cancels,
		// dw_lc_fires - dw_ct_fires));
		bi::sprintf (qstr::let_go_at_half_charge_a, G->dw_lc_cancels - G->dw_ct_cancels, G->dw_lc_fires - G->dw_ct_fires);
		qc::VR_Test_Check (QF (t0), Str (QI (F (OFS_RETURN))));
		// VR_Test_Check(dmg == 0 && shots == 0 && p.ammo_cells == dw_ct_cells,
		t1 = shots == 0.0f;
		t0 = QI ((dmg == 0.0f) && t1);
		if (t0)
		{
			t1 = E (p)->ammo_cells == G->dw_ct_cells;
		}
		t0 = QI (QF (t0) && t1);
		// sprintf("let go at half charge: no shot (%g), no damage (%g), no cells (%g of %g)", shots, dmg, p.ammo_cells, dw_ct_cells));
		bi::sprintf (qstr::let_go_at_half_charge_no, shots, dmg, E (p)->ammo_cells, G->dw_ct_cells);
		qc::VR_Test_Check (QF (t0), Str (QI (F (OFS_RETURN))));
		// dw_ct_wait = 0;
		G->dw_ct_wait = 0.0f;
		// dw_ct_step = 4;
		G->dw_ct_step = 4.0f;
		// };
		return;
	}
	// else if(dw_ct_step == 4)
	if (G->dw_ct_step == 4.0f)
	{
		// if(++dw_ct_wait < 20) { return; }
		G->dw_ct_wait = G->dw_ct_wait + 1.0f;
		if (G->dw_ct_wait < 20.0f)
		{
			return;
		}
		// VR_Test_Check(dmg == 0 && shots == 0, sprintf("no shot later (%g frames on: %g shots, %g damage)", dw_ct_wait, shots, dmg));
		t0 = QI ((dmg == 0.0f) && (shots == 0.0f));
		bi::sprintf (qstr::no_shot_later_g_frames_on, G->dw_ct_wait, shots, dmg);
		qc::VR_Test_Check (QF (t0), Str (QI (F (OFS_RETURN))));
		// localcmd("tune vr_dw_lance_charge 0.5\n");
		bi::localcmd (qstr::tune_vr_dw_lance_charge_0);
		// DW_ChargeTest_Place(p);
		qc::DW_ChargeTest_Place (Ent (p));
		// dw_ct_step = 10;
		G->dw_ct_step = 10.0f;
		// };
		return;
	}
	// else if(dw_ct_step == 10) // (the setting taken: the next frame's commands)
	if (G->dw_ct_step == 10.0f)
	{
		// if(cvar_hget(cvarh_vr_dw_lance_charge) != 0.5) { return; }
		t0 = QI (qbi::cvar_hget (G->cvarh_vr_dw_lance_charge) != 0.5f);
		if (t0)
		{
			return;
		}
		// dw_lc_test_press = 1;
		G->dw_lc_test_press = 1.0f;
		// dw_ct_step = 5;
		G->dw_ct_step = 5.0f;
		// };
		return;
	}
	// else if(dw_ct_step == 5)
	if (G->dw_ct_step == 5.0f)
	{
		// if(p.dw_lc1 < 1) { return; }
		if (E (p)->dw_lc1 < 1.0f)
		{
			return;
		}
		// VR_Test_Check(fabs(time - p.dw_lc_s1 - 0.5) <= 0.03, sprintf("charge time 0.5: full %.3f s after it began", time - p.dw_lc_s1));
		t0 = QI (qbi::fabs ((G->time - E (p)->dw_lc_s1) - 0.5f) <= 0.0299999993f);
		bi::sprintf (qstr::charge_time_0_5_full_3f, G->time - E (p)->dw_lc_s1);
		qc::VR_Test_Check (QF (t0), Str (QI (F (OFS_RETURN))));
		// dw_ct_wait = 0;
		G->dw_ct_wait = 0.0f;
		// dw_ct_step = 6;
		G->dw_ct_step = 6.0f;
		// };
		return;
	}
	// else if(dw_ct_step == 6)
	if (G->dw_ct_step == 6.0f)
	{
		// if(++dw_ct_wait < 30) { return; }
		G->dw_ct_wait = G->dw_ct_wait + 1.0f;
		if (G->dw_ct_wait < 30.0f)
		{
			return;
		}
		// VR_Test_Check(dmg == 0 && shots == 0 && p.ammo_cells == dw_ct_cells && p.dw_lc1 >= 1,
		t1 = shots == 0.0f;
		t0 = QI ((dmg == 0.0f) && t1);
		if (t0)
		{
			t1 = E (p)->ammo_cells == G->dw_ct_cells;
		}
		t0 = QI (QF (t0) && t1);
		if (t0)
		{
			t1 = E (p)->dw_lc1 >= 1.0f;
		}
		t0 = QI (QF (t0) && t1);
		// sprintf("held charged 30 frames: no shot yet (%g), no cells (%g), still charged (%.2f)", shots, p.ammo_cells, p.dw_lc1));
		bi::sprintf (qstr::held_charged_30_frames_no_shot, shots, E (p)->ammo_cells, E (p)->dw_lc1);
		qc::VR_Test_Check (QF (t0), Str (QI (F (OFS_RETURN))));
		// dw_lc_test_press = 0;
		G->dw_lc_test_press = 0.0f;
		// dw_ct_wait = 0;
		G->dw_ct_wait = 0.0f;
		// dw_ct_step = 7;
		G->dw_ct_step = 7.0f;
		// };
		return;
	}
	// else if(dw_ct_step == 7)
	if (G->dw_ct_step == 7.0f)
	{
		// if(!shots && ++dw_ct_wait < 20) { return; }
		t0 = QI (!shots);
		if (t0)
		{
			G->dw_ct_wait = G->dw_ct_wait + 1.0f;
			t1 = G->dw_ct_wait < 20.0f;
		}
		if (QF (t0) && t1)
		{
			return;
		}
		// VR_Test_Check(shots == 1 && dw_lc_fires == dw_ct_fires + 1, sprintf("let go charged: the shot (%g, a charge fired %g)",
		t0 = QI (shots == 1.0f);
		if (t0)
		{
			t1 = G->dw_lc_fires == (G->dw_ct_fires + 1.0f);
		}
		t0 = QI (QF (t0) && t1);
		// shots, dw_lc_fires - dw_ct_fires));
		bi::sprintf (qstr::let_go_charged_the_shot_g, shots, G->dw_lc_fires - G->dw_ct_fires);
		qc::VR_Test_Check (QF (t0), Str (QI (F (OFS_RETURN))));
		// VR_Test_Check(dmg >= 150 && dmg <= 188 && p.ammo_cells == dw_ct_cells - 6,
		t1 = dmg <= 188.0f;
		t0 = QI ((dmg >= 150.0f) && t1);
		if (t0)
		{
			t1 = E (p)->ammo_cells == (G->dw_ct_cells - 6.0f);
		}
		t0 = QI (QF (t0) && t1);
		// sprintf("let go charged: 150 to the grunt (%g), 6 cells (%g of %g)", dmg, p.ammo_cells, dw_ct_cells));
		bi::sprintf (qstr::let_go_charged_150_to_the, dmg, E (p)->ammo_cells, G->dw_ct_cells);
		qc::VR_Test_Check (QF (t0), Str (QI (F (OFS_RETURN))));
		// dw_ct_step = 8;
		G->dw_ct_step = 8.0f;
		// };
		return;
	}
	// else if(dw_ct_step == 8) // (its refire over)
	if (G->dw_ct_step == 8.0f)
	{
		// if(time < p.attack_finished) { return; }
		if (G->time < E (p)->attack_finished)
		{
			return;
		}
		// p.ammo_cells = 4;
		Ent (p).set (&qfields::ammo_cells, 4.0f);
		// dw_ct_starts = dw_lc_starts;
		G->dw_ct_starts = G->dw_lc_starts;
		// dw_ct_shots = dw_variant_shots;
		G->dw_ct_shots = G->dw_variant_shots;
		// dw_lc_test_press = 1;
		G->dw_lc_test_press = 1.0f;
		// dw_ct_wait = 0;
		G->dw_ct_wait = 0.0f;
		// dw_ct_step = 9;
		G->dw_ct_step = 9.0f;
		// };
		return;
	}
	// else if(dw_ct_step == 9)
	if (G->dw_ct_step == 9.0f)
	{
		// if(++dw_ct_wait < 40) { return; }
		G->dw_ct_wait = G->dw_ct_wait + 1.0f;
		if (G->dw_ct_wait < 40.0f)
		{
			return;
		}
		// VR_Test_Check(dw_lc_starts == dw_ct_starts && p.dw_lc1 == 0 && shots == 0 && p.ammo_cells == 4,
		t0 = QI (G->dw_lc_starts == G->dw_ct_starts);
		if (t0)
		{
			t1 = E (p)->dw_lc1 == 0.0f;
		}
		t0 = QI (QF (t0) && t1);
		t1 = shots == 0.0f;
		t0 = QI (QF (t0) && t1);
		if (t0)
		{
			t1 = E (p)->ammo_cells == 4.0f;
		}
		t0 = QI (QF (t0) && t1);
		// sprintf("4 cells: no charge begun (%g), no shot (%g), the cells kept (%g)", dw_lc_starts - dw_ct_starts, shots,
		// p.ammo_cells));
		bi::sprintf (qstr::n4_cells_no_charge_begun_g, G->dw_lc_starts - G->dw_ct_starts, shots, E (p)->ammo_cells);
		qc::VR_Test_Check (QF (t0), Str (QI (F (OFS_RETURN))));
		// DW_ChargeTest_End(p);
		qc::DW_ChargeTest_End (game::self (), Ent (p));
	}
	// };
}

// dwell/dw_test.qc:1009
void DW_ChargeTest (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_ChargeTest);
	int t;
	// dw_ct_was = cvar_hget(cvarh_vr_dw_lance_charge);
	G->dw_ct_was = qbi::cvar_hget (G->cvarh_vr_dw_lance_charge);
	// dw_lt_was = cvar("vr_dw_lance_pole");
	G->dw_lt_was = bi::cvar (qstr::vr_dw_lance_pole);
	// cvar_set("vr_dw_lance_pole", "1");
	bi::cvar_set (qstr::vr_dw_lance_pole, qstr::n1);
	// DW_ModelsTest(p, 207);
	qc::DW_ModelsTest (p, 207.0f);
	// dw_ct_step = dw_ct_frames = 0;
	G->dw_ct_frames = 0.0f;
	G->dw_ct_step = 0.0f;
	// makevectors('0 1 0' * p.angles_y);
	bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (p)->angles.y);
	// dw_ct_a = VR_Test_Spawn(world, 0, p.origin + v_forward * 200 + '0 0 64', p.angles_y + 180);
	G->dw_ct_a = qc::VR_Test_Spawn (G->world,
	                                0.0f,
	                                (E (p)->origin + (G->v_forward * 200.0f)) + glm::vec3 (0.0f, 0.0f, 64.0f),
	                                E (p)->angles.y + 180.0f);
	// entity t = spawn();
	t = bi::spawn ().ofs ();
	// t.classname = "dw_chargetest";
	Ent (t).set (&qfields::classname, qstr::dw_chargetest);
	// t.owner = p;
	Ent (t).set (&qfields::owner, p);
	// t.think = DW_ChargeTest_Think;
	Ent (t).set (&qfields::think, G->DW_ChargeTest_Think);
	// t.nextthink = time;
	Ent (t).set (&qfields::nextthink, G->time);
	// };
}

// dwell/dw_test.qc:1045
glm::vec3 DW_PushTest_At (Ent t)
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_PushTest_At);
	glm::vec3 ternary, v0;
	bool t0;
	// return isragdoll(t) ? ragdollpoint(t, 0, '0 0 0', 1) : (t.absmin + t.absmax) * 0.5;
	t0 = bi::isragdoll (t) != 0.0f;
	if (t0)
	{
		v0 = bi::ragdollpoint (t, 0.0f, glm::vec3 (0.0f, 0.0f, 0.0f), 1.0f);
		ternary = v0;
		return ternary;
	}
	ternary = (E (t)->absmin + E (t)->absmax) * 0.5f;
	return ternary;
}

// dwell/dw_test.qc:1050
Str DW_PushTest_Name (float xTrial)
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_PushTest_Name);
	// if(xTrial == 0) { return "the Lance's beam"; }
	if (xTrial == 0.0f)
	{
		return qstr::the_lance_s_beam;
	}
	// if(xTrial == 1) { return "a shotgun blast"; }
	if (xTrial == 1.0f)
	{
		return qstr::a_shotgun_blast;
	}
	// if(xTrial == 2) { return "a super shotgun blast"; }
	if (xTrial == 2.0f)
	{
		return qstr::a_super_shotgun_blast;
	}
	// if(xTrial == 3) { return "the lightning gun held 1 s"; }
	if (xTrial == 3.0f)
	{
		return qstr::the_lightning_gun_held_1_s;
	}
	// return "the Lance's beam on the ragdoll";
	return qstr::the_lance_s_beam_on_the;
}

// dwell/dw_test.qc:1060
void DW_PushTest_Fire (Ent p, Ent t, float xTrial)
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_PushTest_Fire);
	float kind, ternary, n, ternary_77509, ternary_77510, i;
	glm::vec3 at, dir;
	// makevectors('0 1 0' * p.angles_y);
	bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (p)->angles.y);
	// vector at = DW_PushTest_At(t);
	at = qc::DW_PushTest_At (t);
	// dw_lance_aim_src = at - v_forward * 64 + '0 0 24';
	G->dw_lance_aim_src = (at - (G->v_forward * 64.0f)) + glm::vec3 (0.0f, 0.0f, 24.0f);
	// dw_lance_aim_dir = at - dw_lance_aim_src;
	G->dw_lance_aim_dir = at - G->dw_lance_aim_src;
	// if(xTrial == 0 || xTrial == 4)
	if ((xTrial == 0.0f) || (xTrial == 4.0f))
	{
		// dw_lance_aim_test = 1;
		G->dw_lance_aim_test = 1.0f;
		// entity os = self;
		// self = p;
		{
			const SelfScope selfScope (p);
			// dw_fire_lance(cVR_MainHand);
			qc::dw_fire_lance (G->TRUE_);
			// self = os;
		}
		// dw_lance_aim_test = 0;
		G->dw_lance_aim_test = 0.0f;
		// return;
		return;
	}
	// float kind = xTrial == 3 ? QVR_SHOTPUSH_LIGHTNING : QVR_SHOTPUSH_PELLET;
	if (xTrial == 3.0f)
	{
		ternary = G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
	}
	else
	{
		ternary = G->TRUE_;
	}
	kind = ternary;
	// float n = xTrial == 1 ? 6 : (xTrial == 2 ? 14 : 1);
	if (xTrial == 1.0f)
	{
		ternary_77509 = 6.0f;
	}
	else
	{
		if (xTrial == 2.0f)
		{
			ternary_77510 = 14.0f;
		}
		else
		{
			ternary_77510 = 1.0f;
		}
		ternary_77509 = ternary_77510;
	}
	n = ternary_77509;
	// vector dir = normalize(dw_lance_aim_dir);
	dir = qbi::normalize (G->dw_lance_aim_dir);
	// for(i = 0; i < n; i++)
	i = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(i < n))
			break;
		// traceline(dw_lance_aim_src, at + dir * 64, MOVE_HITGIBS, p);
		bi::traceline (G->dw_lance_aim_src, at + (dir * 64.0f), G->QVR_VRBITS0_MAINHAND_RELOADING_, p);
		// VR_ShotPush(trace_ent, dw_lance_aim_src, trace_endpos, dir, kind, 1);
		qc::VR_ShotPush (G->trace_ent, G->dw_lance_aim_src, G->trace_endpos, dir, kind, 1.0f);
		// }
		i = i + 1.0f;
	}
	// };
}

// dwell/dw_test.qc:1087
void DW_PushTest_Think ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_PushTest_Think);
	float d, t2;
	int p, t, ternary, ternary_77502, ternary_77507, t0;
	glm::vec3 now;
	// entity p = self.owner;
	p = E (G->self)->owner.ofs ();
	// self.nextthink = time;
	game::self ().set (&qfields::nextthink, G->time);
	// dw_pt_frames++;
	G->dw_pt_frames = G->dw_pt_frames + 1.0f;
	// if(dw_pt_frames > 900)
	if (G->dw_pt_frames > 900.0f)
	{
		// VR_Test_Check(FALSE, sprintf("timed out (trial %g, step %g)", dw_pt_trial, dw_pt_step));
		bi::sprintf (qstr::timed_out_trial_g_step_g, G->dw_pt_trial, G->dw_pt_step);
		qc::VR_Test_Check (G->cVR_OffHand, Str (QI (F (OFS_RETURN))));
		// VR_Test_Verdict();
		qc::VR_Test_Verdict ();
		// remove(self);
		bi::remove (G->self);
		// return;
		return;
	}
	// entity t = dw_pt_trial < 4 ? dw_pt_crate : dw_pt_body;
	if (G->dw_pt_trial < 4.0f)
	{
		ternary = G->dw_pt_crate.ofs ();
	}
	else
	{
		ternary = G->dw_pt_body.ofs ();
	}
	t = ternary;
	// if(dw_pt_step == 0) // a crate on the spot (the ragdoll's trial: the body killed at the start, settled since)
	if (G->dw_pt_step == 0.0f)
	{
		// if(dw_pt_trial == 0 && dw_pt_frames == 3)
		if ((G->dw_pt_trial == 0.0f) && (G->dw_pt_frames == 3.0f))
		{
			// T_Damage(dw_pt_body, p, p, dw_pt_body.health + 10); // (a kill short of a gib: a ragdoll)
			qc::T_Damage (G->dw_pt_body, Ent (p), Ent (p), E (G->dw_pt_body)->health + 10.0f);
		}
		// if(dw_pt_trial < 4 && !dw_pt_crate)
		if ((G->dw_pt_trial < 4.0f) && QCPP_ENOT (G->dw_pt_crate))
		{
			// makevectors('0 1 0' * p.angles_y);
			bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (p)->angles.y);
			// dw_pt_crate = VR_Crate_TestSpawn(p.origin + v_forward * 120 + '0 0 -8', 1, 0, FALSE);
			G->dw_pt_crate = qc::VR_Crate_TestSpawn ((E (p)->origin + (G->v_forward * 120.0f)) + glm::vec3 (0.0f, 0.0f, -8.0f),
			                                         1.0f,
			                                         0.0f,
			                                         G->cVR_OffHand);
			// dw_pt_frames = 0;
			G->dw_pt_frames = 0.0f;
			// return;
			return;
		}
		// if(dw_pt_frames < 40) { return; }
		if (G->dw_pt_frames < 40.0f)
		{
			return;
		}
		// if(dw_pt_trial == 4)
		if (G->dw_pt_trial == 4.0f)
		{
			// VR_Test_Check(isragdoll(dw_pt_body), sprintf("the grunt killed is a ragdoll (%g)", isragdoll(dw_pt_body)));
			t0 = QI (bi::isragdoll (G->dw_pt_body));
			bi::isragdoll (G->dw_pt_body);
			bi::sprintf (qstr::the_grunt_killed_is_a_ragdoll, F (OFS_RETURN));
			qc::VR_Test_Check (QF (t0), Str (QI (F (OFS_RETURN))));
		}
		// t = dw_pt_trial < 4 ? dw_pt_crate : dw_pt_body;
		if (G->dw_pt_trial < 4.0f)
		{
			ternary_77502 = G->dw_pt_crate.ofs ();
		}
		else
		{
			ternary_77502 = G->dw_pt_body.ofs ();
		}
		t = ternary_77502;
		// if(dw_pt_trial < 4)
		if (G->dw_pt_trial < 4.0f)
		{
			// t.takedamage = DAMAGE_NO;
			Ent (t).set (&qfields::takedamage, 0.0f);
			// else
			// dw_pt_overkill = cvar("vr_corpse_gib_overkill");
		}
		else
		{
			G->dw_pt_overkill = bi::cvar (qstr::vr_corpse_gib_overkill);
			// dw_pt_hitmin = cvar("vr_corpse_gib_hit_min");
			G->dw_pt_hitmin = bi::cvar (qstr::vr_corpse_gib_hit_min);
			// dw_pt_restore = 1;
			G->dw_pt_restore = 1.0f;
			// cvar_set("vr_corpse_gib_overkill", "100000");
			bi::cvar_set (qstr::vr_corpse_gib_overkill, qstr::n100000);
			// cvar_set("vr_corpse_gib_hit_min", "100000");
			bi::cvar_set (qstr::vr_corpse_gib_hit_min, qstr::n100000);
			// dw_pt_was = DW_PushTest_At(t);
		}
		G->dw_pt_was = qc::DW_PushTest_At (Ent (t));
		// dw_pt_low = dw_pt_was_z;
		G->dw_pt_low = G->dw_pt_was.z;
		// DW_PushTest_Fire(p, t, dw_pt_trial);
		qc::DW_PushTest_Fire (Ent (p), Ent (t), G->dw_pt_trial);
		// if(dw_pt_restore)
		if (G->dw_pt_restore != 0.0f)
		{
			// cvar_set("vr_corpse_gib_overkill", ftos(dw_pt_overkill));
			bi::cvar_set (qstr::vr_corpse_gib_overkill, Str (QI (bi::ftos (G->dw_pt_overkill).bits ())));
			// cvar_set("vr_corpse_gib_hit_min", ftos(dw_pt_hitmin));
			bi::cvar_set (qstr::vr_corpse_gib_hit_min, Str (QI (bi::ftos (G->dw_pt_hitmin).bits ())));
			// dw_pt_restore = 0;
			G->dw_pt_restore = 0.0f;
		}
		// dw_pt_shots = 1;
		G->dw_pt_shots = 1.0f;
		// dw_pt_frames = 0;
		G->dw_pt_frames = 0.0f;
		// dw_pt_step = 1;
		G->dw_pt_step = 1.0f;
		// return;
		return;
	}
	// vector now = DW_PushTest_At(t);
	now = qc::DW_PushTest_At (Ent (t));
	// dw_pt_low = min(dw_pt_low, now_z);
	G->dw_pt_low = qbi::min_ (G->dw_pt_low, now.z);
	// if(dw_pt_trial == 3 && dw_pt_shots < 10)
	if ((G->dw_pt_trial == 3.0f) && (G->dw_pt_shots < 10.0f))
	{
		// if(dw_pt_frames >= 7)
		if (G->dw_pt_frames >= 7.0f)
		{
			// DW_PushTest_Fire(p, t, dw_pt_trial);
			qc::DW_PushTest_Fire (Ent (p), Ent (t), G->dw_pt_trial);
			// dw_pt_shots++;
			G->dw_pt_shots = G->dw_pt_shots + 1.0f;
			// dw_pt_frames = 0;
			G->dw_pt_frames = 0.0f;
		}
		// return;
		return;
	}
	// if(dw_pt_frames < 90) { return; }
	if (G->dw_pt_frames < 90.0f)
	{
		return;
	}
	// float d = vlen(now - dw_pt_was);
	d = qbi::vlen (now - G->dw_pt_was);
	// dw_pt_moved[dw_pt_trial] = d;
	qc::ArraySet_dw_pt_moved (G->dw_pt_trial, d);
	// DW_PushTest_Name(dw_pt_trial), dw_pt_trial < 4 ? "the crate" : "the ragdoll's root", d, dw_pt_was, now,
	I (OFS_RETURN) = qc::DW_PushTest_Name (G->dw_pt_trial).id ();
	t2 = F (OFS_RETURN);
	if (G->dw_pt_trial < 4.0f)
	{
		ternary_77507 = qstr::the_crate.id ();
	}
	else
	{
		ternary_77507 = qstr::the_ragdoll_s_root.id ();
		// dw_pt_was_z - dw_pt_low));
	}
	bi::dprint (
	    bi::sprintf (qstr::dwpush_s_moved_s_1f_units, t2, ternary_77507, d, G->dw_pt_was, now, G->dw_pt_was.z - G->dw_pt_low));
	// if(dw_pt_trial == 0)
	if (G->dw_pt_trial == 0.0f)
	{
		// VR_Test_Check(d < 64, sprintf("the beam shoved the crate, not flung it: %.1f units", d));
		t0 = QI (d < 64.0f);
		bi::sprintf (qstr::the_beam_shoved_the_crate_not, d);
		qc::VR_Test_Check (QF (t0), Str (QI (F (OFS_RETURN))));
		// VR_Test_Check(dw_pt_was_z - dw_pt_low < 2, sprintf("the crate stayed on the floor (%.1f under)", dw_pt_was_z - dw_pt_low));
		t0 = QI ((G->dw_pt_was.z - G->dw_pt_low) < 2.0f);
		bi::sprintf (qstr::the_crate_stayed_on_the_floor, G->dw_pt_was.z - G->dw_pt_low);
		qc::VR_Test_Check (QF (t0), Str (QI (F (OFS_RETURN))));
	}
	// if(dw_pt_trial < 4)
	if (G->dw_pt_trial < 4.0f)
	{
		// remove(dw_pt_crate);
		bi::remove (G->dw_pt_crate);
		// dw_pt_crate = world;
		G->dw_pt_crate = G->world;
		// dw_pt_trial++;
		G->dw_pt_trial = G->dw_pt_trial + 1.0f;
		// dw_pt_step = 0;
		G->dw_pt_step = 0.0f;
		// dw_pt_frames = 0;
		G->dw_pt_frames = 0.0f;
		// return;
		return;
	}
	// VR_Test_Check(dw_pt_moved[0] > dw_pt_moved[2], sprintf("the Lance's beam shoves a crate further than a super shotgun blast (%.1f; shotgun %.1f, super shotgun %.
	t0 = QI (G->dw_pt_moved[0] > G->dw_pt_moved[2]);
	// dw_pt_moved[0], dw_pt_moved[1], dw_pt_moved[2], dw_pt_moved[3]));
	bi::sprintf (qstr::the_lance_s_beam_shoves_a, G->dw_pt_moved[0], G->dw_pt_moved[1], G->dw_pt_moved[2], G->dw_pt_moved[3]);
	qc::VR_Test_Check (QF (t0), Str (QI (F (OFS_RETURN))));
	// VR_Test_Check(d > 0.5 && d < 96, sprintf("the ragdoll moved by the beam: %.1f units", d));
	t0 = QI ((d > 0.5f) && (d < 96.0f));
	bi::sprintf (qstr::the_ragdoll_moved_by_the_beam, d);
	qc::VR_Test_Check (QF (t0), Str (QI (F (OFS_RETURN))));
	// VR_Test_Check(dw_pt_was_z - dw_pt_low < 8, sprintf("the ragdoll stayed on the floor (its root %.1f under where it lay)", dw_pt_was_z - dw_pt_low));
	t0 = QI ((G->dw_pt_was.z - G->dw_pt_low) < 8.0f);
	bi::sprintf (qstr::the_ragdoll_stayed_on_the_floor, G->dw_pt_was.z - G->dw_pt_low);
	qc::VR_Test_Check (QF (t0), Str (QI (F (OFS_RETURN))));
	// VR_Test_Check(isragdoll(dw_pt_body), "still a ragdoll after the beam (not gibbed)");
	qc::VR_Test_Check (bi::isragdoll (G->dw_pt_body), qstr::still_a_ragdoll_after_the_beam);
	// VR_Test_Verdict();
	qc::VR_Test_Verdict ();
	// remove(self);
	bi::remove (G->self);
	// };
}

// dwell/dw_test.qc:1188
void DW_PushTest (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_PushTest);
	int t;
	// VR_Test_BeginFlags("dwpush", VR_TEST_LOUD);
	qc::VR_Test_BeginFlags (qstr::dwpush, G->TRUE_);
	// DW_ModelsTest(p, 207);
	qc::DW_ModelsTest (p, 207.0f);
	// dw_pt_step = dw_pt_frames = dw_pt_trial = dw_pt_shots = 0;
	G->dw_pt_shots = 0.0f;
	G->dw_pt_trial = 0.0f;
	G->dw_pt_frames = 0.0f;
	G->dw_pt_step = 0.0f;
	// dw_pt_crate = world;
	G->dw_pt_crate = G->world;
	// makevectors('0 1 0' * p.angles_y);
	bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (p)->angles.y);
	// dw_pt_body = VR_Test_Spawn(world, 0, p.origin + v_forward * 200 + '0 0 8', p.angles_y + 180);
	G->dw_pt_body = qc::VR_Test_Spawn (G->world,
	                                   0.0f,
	                                   (E (p)->origin + (G->v_forward * 200.0f)) + glm::vec3 (0.0f, 0.0f, 8.0f),
	                                   E (p)->angles.y + 180.0f);
	// entity t = spawn();
	t = bi::spawn ().ofs ();
	// t.classname = "dw_pushtest";
	Ent (t).set (&qfields::classname, qstr::dw_pushtest);
	// t.owner = p;
	Ent (t).set (&qfields::owner, p);
	// t.think = DW_PushTest_Think;
	Ent (t).set (&qfields::think, G->DW_PushTest_Think);
	// t.nextthink = time;
	Ent (t).set (&qfields::nextthink, G->time);
	// };
}

// dwell/dw_test.qc:1211
void DW_RotaryTest_Think ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_RotaryTest_Think);
	float t1 = F (88003); // (read before written on a path: the VM's slot)
	float h, tube, handful, loads, most, i, was, t0;
	int p, os, r;
	glm::vec3 v0;
	// entity p = self.owner;
	p = E (G->self)->owner.ofs ();
	// entity os = self;
	os = G->self.ofs ();
	// float h = cVR_OffHand;
	h = 0.0f;
	// dw_rt_frames = dw_rt_frames + 1;
	G->dw_rt_frames = G->dw_rt_frames + 1.0f;
	// if(dw_rt_frames < 72 && p.offloadportpos == '0 0 0' && dw_rt_was >= 0)
	t0 = G->dw_rt_frames < 72.0f;
	if (QI (t0))
	{
		t1 = qveq (E (p)->offloadportpos, glm::vec3 (0.0f, 0.0f, 0.0f));
	}
	t0 = t0 && t1;
	if (t0 && (G->dw_rt_was >= 0.0f))
	{
		// self.nextthink = time; // (the engine's load point comes with a move: a frame or two)
		game::self ().set (&qfields::nextthink, G->time);
		// return;
		return;
	}
	// if(dw_rt_was >= 0)
	if (G->dw_rt_was >= 0.0f)
	{
		// VR_Test_BeginFlags("dwrotary", VR_TEST_LOUD);
		qc::VR_Test_BeginFlags (qstr::dwrotary, G->TRUE_);
		// VR_Test_Check(DW_Data(), "Dwell's data found (its folder)");
		qc::VR_Test_Check (qc::DW_Data (), qstr::dwell_s_data_found_its_folder);
		// VR_Test_Check(p.weaponmodel2 == "progs/dw_rotary.mdl#vr", sprintf("the Rotary drawn as a gauntlet (%s)", p.weaponmodel2));
		t0 = QCPP_SEQ (E (p)->weaponmodel2, qstr::progs_dw_rotary_mdl_vr);
		bi::sprintf (qstr::the_rotary_drawn_as_a_gauntlet, E (p)->weaponmodel2.bits ());
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// VR_Test_Check(p.offloadportpos != '0 0 0', sprintf("its shell port found (load point %v after %g frames)",
		t0 = qvne (E (p)->offloadportpos, glm::vec3 (0.0f, 0.0f, 0.0f));
		// p.offloadportpos, dw_rt_frames));
		bi::sprintf (qstr::its_shell_port_found_load_point, E (p)->offloadportpos, G->dw_rt_frames);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// self = p;
		G->self = Ent (p);
		// VR_Test_Check(VR_Reload_ManualInHand(p, h) && !VR_Reload_SsgBreaks(p, h), "it loads by hand (never broken open)");
		t0 = qc::VR_Reload_ManualInHand (Ent (p), h);
		t1 = t0 != 0.0f;
		if (QI (t1))
		{
			t1 = !qc::VR_Reload_SsgBreaks (Ent (p), h);
		}
		qc::VR_Test_Check (float (t0 && t1), qstr::it_loads_by_hand_never_broken);
		// float tube = VR_ClipSizeIn(p, h);
		tube = qc::VR_ClipSizeIn (Ent (p), h);
		// VR_Test_Check(tube == rint(cvar_hget(cvarh_vr_ad_widowmaker_tube)), sprintf("its tube the Widowmaker's (%g)", tube));
		t0 = tube == qbi::rint (qbi::cvar_hget (G->cvarh_vr_ad_widowmaker_tube));
		bi::sprintf (qstr::its_tube_the_widowmaker_s_g, tube);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// float handful = rint(cvar_hget(cvarh_vr_ad_widowmaker_handful));
		handful = qbi::rint (qbi::cvar_hget (G->cvarh_vr_ad_widowmaker_handful));
		// float loads = 0, most = 0;
		loads = 0.0f;
		most = 0.0f;
		// for(float i = 0; i < 12 && VRGetEntWeaponClip(p, h) < tube; i++)
		i = 0.0f;
		for (;;)
		{
			frame.loop ();
			t0 = i < 12.0f;
			if (QI (t0))
			{
				t1 = qc::VRGetEntWeaponClip (Ent (p), h) < tube;
			}
			if (!(t0 && t1))
				break;
			// VR_Reload_PlayerFrame();
			qc::VR_Reload_PlayerFrame ();
			// VR_Reload_Take(cVR_MainHand);
			qc::VR_Reload_Take (G->TRUE_);
			// entity r = VR_Carry_Held(p, cVR_MainHand);
			r = qc::VR_Carry_Held (Ent (p), G->TRUE_).ofs ();
			// if(r == world) { break; }
			if (r == G->world.ofs ())
			{
				break;
			}
			// setorigin(r, r.origin + p.offloadportpos - VR_Reload_RoundRef(r));
			v0 = E (r)->origin + E (p)->offloadportpos;
			v0 = v0 - qc::VR_Reload_RoundRef (Ent (r));
			bi::setorigin (Ent (r), v0);
			// r.vr_ammo_fresh = FALSE;
			Ent (r).set (&qfields::vr_ammo_fresh, 0.0f);
			// float was = VRGetEntWeaponClip(p, h);
			was = qc::VRGetEntWeaponClip (Ent (p), h);
			// VR_Reload_HeldFrame(cVR_MainHand, r);
			qc::VR_Reload_HeldFrame (G->TRUE_, Ent (r));
			// if(VRGetEntWeaponClip(p, h) > was)
			t0 = qc::VRGetEntWeaponClip (Ent (p), h) > was;
			if (QI (t0))
			{
				// loads = loads + 1;
				loads = loads + 1.0f;
				// most = max(most, VRGetEntWeaponClip(p, h) - was);
				t0 = qc::VRGetEntWeaponClip (Ent (p), h) - was;
				most = qbi::max_ (most, t0);
			}
			// }
			i = i + 1.0f;
		}
		// VR_Test_Check(most == handful, sprintf("a pouch handful at its port goes in at once (%g, a handful %g)", most, handful));
		t0 = most == handful;
		bi::sprintf (qstr::a_pouch_handful_at_its_port, most, handful);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// VR_Test_Check(VRGetEntWeaponClip(p, h) == tube && loads == ceil(tube / handful),
		t0 = qc::VRGetEntWeaponClip (Ent (p), h) == tube && loads == qbi::ceil (tube / handful);
		// sprintf("its tube fills at the port (%g of %g after %g inserts)", VRGetEntWeaponClip(p, h), tube, loads));
		F (OFS_RETURN) = qc::VRGetEntWeaponClip (Ent (p), h);
		bi::sprintf (qstr::its_tube_fills_at_the_port, F (OFS_RETURN), tube, loads);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// self = os;
		G->self = Ent (os);
		// cvar_set("vr_dw_rotary_gauntlet", "0");
		bi::cvar_set (qstr::vr_dw_rotary_gauntlet, qstr::n0);
		// p.weaponmodel2 = WeaponIdToModel(WID_SUPER_SHOTGUN, 0); // (as a hand's draw sets it: swapped by AD_SyncWeaponModels)
		I (OFS_RETURN) = qc::WeaponIdToModel (5.0f, 0.0f).id ();
		Ent (p).set (&qfields::weaponmodel2, game::Str (I (OFS_RETURN)));
		// dw_rt_was = -1 - dw_rt_was;
		G->dw_rt_was = -1.0f - G->dw_rt_was;
		// dw_rt_frames = 0;
		G->dw_rt_frames = 0.0f;
		// self.nextthink = time;
		game::self ().set (&qfields::nextthink, G->time);
		// return;
		return;
	}
	// if(dw_rt_frames < 3)
	if (G->dw_rt_frames < 3.0f)
	{
		// self.nextthink = time;
		game::self ().set (&qfields::nextthink, G->time);
		// return;
		return;
	}
	// VR_Test_Check(p.weaponmodel2 == "progs/dw_shot3.mdl#vr", sprintf("vr_dw_rotary_gauntlet 0: the super shotgun's grip (%s)",
	t0 = QCPP_SEQ (E (p)->weaponmodel2, qstr::progs_dw_shot3_mdl_vr);
	// p.weaponmodel2));
	bi::sprintf (qstr::vr_dw_rotary_gauntlet_0_the, E (p)->weaponmodel2.bits ());
	qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
	// cvar_set("vr_dw_rotary_gauntlet", ftos(-1 - dw_rt_was));
	bi::cvar_set (qstr::vr_dw_rotary_gauntlet, Str (QI (bi::ftos (-1.0f - G->dw_rt_was).bits ())));
	// VR_Test_Verdict();
	qc::VR_Test_Verdict ();
	// remove(self);
	bi::remove (G->self);
	// };
}

// dwell/dw_test.qc:1274
void DW_RotaryTest (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_RotaryTest);
	int t;
	// dw_rt_was = cvar("vr_dw_rotary_gauntlet");
	G->dw_rt_was = bi::cvar (qstr::vr_dw_rotary_gauntlet);
	// cvar_set("vr_dw_rotary_gauntlet", "1");
	bi::cvar_set (qstr::vr_dw_rotary_gauntlet, qstr::n1);
	// entity os = self;
	// self = p;
	{
		const SelfScope selfScope (p);
		// VR_WeaponUtil_EntAddWeapon(p, WID_SUPER_SHOTGUN);
		qc::VR_WeaponUtil_EntAddWeapon (p, 5.0f);
		// VRGiveEntWeapon(p, cVR_OffHand, WID_SUPER_SHOTGUN, 0, 0);
		qc::VRGiveEntWeapon (p, G->cVR_OffHand, 5.0f, 0.0f, 0.0f);
		// p.weaponinst2.wi_dwvar = DW_VAR_ROTARY;
		E (p)->weaponinst2.set (&qfields::wi_dwvar, G->TRUE_);
		// p.weaponmodel2 = WeaponIdToModel(WID_SUPER_SHOTGUN, 0); // (as a hand's draw sets it: swapped by AD_SyncWeaponModels)
		p.set (&qfields::weaponmodel2, qc::WeaponIdToModel (5.0f, 0.0f));
		// VRGiveEntWeapon(p, cVR_MainHand, WID_FIST, 0, 0);
		qc::VRGiveEntWeapon (p, G->TRUE_, 0.0f, 0.0f, 0.0f);
		// p.ammo_shells = 100;
		p.set (&qfields::ammo_shells, 100.0f);
		// VR_Scene_HoldGiven(p, cVR_OffHand); // (held, the mock's grip unpressed)
		qc::VR_Scene_HoldGiven (p, G->cVR_OffHand);
		// self = os;
	}
	// bprint("dwrotary: the Rotary in the off hand, its tube empty\n");
	bi::bprint (qstr::dwrotary_the_rotary_in_the_off);
	// dw_rt_frames = 0;
	G->dw_rt_frames = 0.0f;
	// entity t = spawn();
	t = bi::spawn ().ofs ();
	// t.classname = "dw_rotarytest";
	Ent (t).set (&qfields::classname, qstr::dw_rotarytest);
	// t.owner = p;
	Ent (t).set (&qfields::owner, p);
	// t.think = DW_RotaryTest_Think;
	Ent (t).set (&qfields::think, G->DW_RotaryTest_Think);
	// t.nextthink = time;
	Ent (t).set (&qfields::nextthink, G->time);
	// };
}

// dwell/dw_test.qc:1297
void DW_WeaponsTest (Ent p, float xRequest)
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_WeaponsTest);
	float t0, t1;
	int t;
	// if(xRequest >= 205 && xRequest <= 207)
	t1 = xRequest <= 207.0f;
	if ((xRequest >= 205.0f) && t1)
	{
		// DW_ModelsTest(p, xRequest);
		qc::DW_ModelsTest (p, xRequest);
		// return;
		return;
	}
	// if(xRequest == 208)
	if (xRequest == 208.0f)
	{
		// DW_RifleGoneTest(p);
		qc::DW_RifleGoneTest (p);
		// return;
		return;
	}
	// if(xRequest == 204)
	if (xRequest == 204.0f)
	{
		// DW_GruntTest(p);
		qc::DW_GruntTest (p);
		// return;
		return;
	}
	// if(xRequest == 201)
	if (xRequest == 201.0f)
	{
		// DW_WeaponsTest_Give(p);
		qc::DW_WeaponsTest_Give (p);
		// return;
		return;
	}
	// VR_Test_BeginFlags("dwweapons", VR_TEST_LOUD);
	qc::VR_Test_BeginFlags (qstr::dwweapons, G->TRUE_);
	// VR_Test_Check(p.weapon == WID_SUPER_SHOTGUN && p.weaponinst.wi_dwvar == DW_VAR_ROTARY,
	t0 = E (p)->weapon == 5.0f && E (E (p)->weaponinst)->wi_dwvar == G->TRUE_;
	// sprintf("the Rotary Shotgun still in the main hand (weapon %g, variant %g)", p.weapon, p.weaponinst.wi_dwvar));
	t1 = E (p)->weaponinst.bits ();
	bi::sprintf (qstr::the_rotary_shotgun_still_in_the, E (p)->weapon, E (QI (t1))->wi_dwvar);
	qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
	// VR_Test_Check(p.weapon2 == WID_LIGHTNING && p.weaponinst2.wi_dwvar == DW_VAR_LANCE,
	t0 = E (p)->weapon2 == 11.0f && E (E (p)->weaponinst2)->wi_dwvar == G->VR_ATT_DAGGER_;
	// sprintf("the Crystal Lance still in the off hand (weapon %g, variant %g)", p.weapon2, p.weaponinst2.wi_dwvar));
	t1 = E (p)->weaponinst2.bits ();
	bi::sprintf (qstr::the_crystal_lance_still_in_the, E (p)->weapon2, E (QI (t1))->wi_dwvar);
	qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
	// VR_Test_Check(p.holsterweapon0 == WID_SHOTGUN && DW_WeaponModel(WID_SHOTGUN, p.holsterweaponinst0) == "" &&
	t0 = E (p)->holsterweapon0 == 4.0f;
	if (QI (t0))
	{
		t1 = QCPP_SEQ (qc::DW_WeaponModel (4.0f, E (p)->holsterweaponinst0), qstr::empty);
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		// VR_AG_NameOf(WID_SHOTGUN, 0, p.holsterweaponinst0) == WeaponNameOf(WID_SHOTGUN, 0),
		t1 = qc::VR_AG_NameOf (4.0f, 0.0f, E (p)->holsterweaponinst0).bits ();
		t1 = QCPP_SEQ (QI (t1), qc::WeaponNameOf (4.0f, 0.0f));
	}
	t0 = t0 && t1;
	// sprintf("holster 0's shotgun (the retired Rifle's variant: %g) a plain one: %s", p.holsterweaponinst0.wi_dwvar,
	t1 = E (p)->holsterweaponinst0.bits ();
	// VR_AG_NameOf(WID_SHOTGUN, 0, p.holsterweaponinst0)));
	I (OFS_RETURN) = qc::VR_AG_NameOf (4.0f, 0.0f, E (p)->holsterweaponinst0).id ();
	bi::sprintf (qstr::holster_0_s_shotgun_the_retired, E (QI (t1))->wi_dwvar, F (OFS_RETURN));
	qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
	// if(xRequest == 203)
	if (xRequest == 203.0f)
	{
		// VR_Test_Verdict(); // (kept only: e1m2's start has no room for the shots)
		qc::VR_Test_Verdict ();
		// return;
		return;
	}
	// p.flags = p.flags | FL_GODMODE | FL_NOTARGET;
	p.set (&qfields::flags,
	       (float)((int)(float)((int)E (p)->flags | (int)G->QVR_VRBITS0_OFFHAND_RELOADING_) | (int)G->VR_HANDGUARD_MAIN_));
	// p.ammo_shells = 100;
	p.set (&qfields::ammo_shells, 100.0f);
	// p.ammo_cells = 100;
	p.set (&qfields::ammo_cells, 100.0f);
	// dw_wt_a = dw_wt_b = world;
	G->dw_wt_b = G->world;
	G->dw_wt_a = G->world;
	// DW_WeaponsTest_Targets(p);
	qc::DW_WeaponsTest_Targets (p);
	// dw_wt_frames = 0;
	G->dw_wt_frames = 0.0f;
	// dw_wt_step = 0;
	G->dw_wt_step = 0.0f;
	// entity t = spawn();
	t = bi::spawn ().ofs ();
	// t.classname = "dw_weaponstest";
	Ent (t).set (&qfields::classname, qstr::dw_weaponstest);
	// t.owner = p;
	Ent (t).set (&qfields::owner, p);
	// t.think = DW_WeaponsTest_Think;
	Ent (t).set (&qfields::think, G->DW_WeaponsTest_Think);
	// t.nextthink = time;
	Ent (t).set (&qfields::nextthink, G->time);
	// };
}

// dwell/dw_test.qc:1351
void DW_RingHitTest (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_RingHitTest);
	float t1 = F (88003); // (read before written on a path: the VM's slot)
	float yaw, best, bestYaw, dist, k, outer, holes, hits, i, j;
	int e, boss, t0;
	glm::vec3 at, ternary, fw, rt, up, eye, ternary_77525, ternary_77528, to, v0;
	// VR_Test_BeginFlags("dwring", VR_TEST_LOUD);
	qc::VR_Test_BeginFlags (qstr::dwring, G->TRUE_);
	// entity e = spawn();
	e = bi::spawn ().ofs ();
	// e.classname = "dw_ringtest";
	Ent (e).set (&qfields::classname, qstr::dw_ringtest);
	// e.flags = FL_MONSTER;
	Ent (e).set (&qfields::flags, G->FL_MONSTER_);
	// e.movetype = MOVETYPE_NOCLIP;
	Ent (e).set (&qfields::movetype, G->FL_CLIENT_);
	// e.takedamage = DAMAGE_AIM;
	Ent (e).set (&qfields::takedamage, G->VR_ATT_DAGGER_);
	// setmodel(e, "progs/mon_d2bossb.mdl");
	bi::setmodel (Ent (e), qstr::progs_mon_d2bossb_mdl);
	// DW_D2_FightBox(e);
	qc::DW_D2_FightBox (Ent (e));
	// entity boss = find(world, classname, "monster_d2boss");
	boss = bi::find (G->world, fld::classname, qstr::monster_d2boss).ofs ();
	// vector at = boss ? boss.origin : p.origin + p.view_ofs;
	if (boss)
	{
		ternary = E (boss)->origin;
	}
	else
	{
		ternary = E (p)->origin + E (p)->view_ofs;
	}
	at = ternary;
	// float yaw, best = 0, bestYaw = 0;
	best = 0.0f;
	bestYaw = 0.0f;
	// for(yaw = 0; yaw < 360; yaw += 45)
	yaw = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(yaw < 360.0f))
			break;
		// makevectors('0 1 0' * yaw);
		bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * yaw);
		// traceline(at, at - v_forward * 900, TRUE, p); // (no monsters)
		bi::traceline (at, at - (G->v_forward * 900.0f), G->TRUE_, p);
		// if(trace_fraction * 900 > best) { best = trace_fraction * 900; bestYaw = yaw; }
		if ((G->trace_fraction * 900.0f) > best)
		{
			best = G->trace_fraction * 900.0f;
			bestYaw = yaw;
		}
		// }
		yaw = yaw + 45.0f;
	}
	// makevectors('0 1 0' * bestYaw);
	bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * bestYaw);
	// vector fw = v_forward, rt = v_right, up = '0 0 1';
	fw = G->v_forward;
	rt = G->v_right;
	up = glm::vec3 (0.0f, 0.0f, 1.0f);
	// float dist = min(400, best - 16);
	dist = qbi::min_ (400.0f, best - 16.0f);
	// VR_Test_Check(dist >= 200, sprintf("room for the ring: %g units clear at yaw %g", best, bestYaw));
	t0 = QI (dist >= 200.0f);
	bi::sprintf (qstr::room_for_the_ring_g_units, best, bestYaw);
	qc::VR_Test_Check (QF (t0), Str (QI (F (OFS_RETURN))));
	// vector eye = at - fw * dist;
	eye = at - (fw * dist);
	// setorigin(e, at);
	bi::setorigin (Ent (e), at);
	// for(k = 0; k < 3; k++)
	k = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(k < 3.0f))
			break;
		// e.angles = k == 0 ? '0 0 0' : k == 1 ? '0 90 0' : '-60 0 45';
		if (k == 0.0f)
		{
			ternary_77525 = glm::vec3 (0.0f, 0.0f, 0.0f);
		}
		else
		{
			if (k == 1.0f)
			{
				ternary_77528 = glm::vec3 (0.0f, 90.0f, 0.0f);
			}
			else
			{
				ternary_77528 = glm::vec3 (-60.0f, 0.0f, 45.0f);
			}
			ternary_77525 = ternary_77528;
		}
		Ent (e).set (&qfields::angles, ternary_77525);
		// float outer = 0, holes = 0, hits = 0, i, j;
		outer = 0.0f;
		holes = 0.0f;
		hits = 0.0f;
		// for(i = -8; i <= 8; i++)
		i = -8.0f;
		for (;;)
		{
			frame.loop ();
			if (!(i <= 8.0f))
				break;
			// for(j = -8; j <= 8; j++)
			j = -8.0f;
			for (;;)
			{
				frame.loop ();
				if (!(j <= 8.0f))
					break;
				// vector to = e.origin + rt * (i * 16) + up * (j * 16);
				v0 = E (e)->origin + (rt * (i * 16.0f));
				to = v0 + (up * (j * 16.0f));
				// traceline(eye, eye + (to - eye) * 1.5, MOVE_HITMODEL, p);
				bi::traceline (eye, eye + ((to - eye) * 1.5f), G->FL_ONGROUND_, p);
				// if(trace_ent == e)
				if (G->trace_ent.ofs () == e)
				{
					// hits = hits + 1;
					hits = hits + 1.0f;
					// if(fabs(i * 16) > 48 || fabs(j * 16) > 48) outer = outer + 1;
					t0 = QI (qbi::fabs (i * 16.0f) > 48.0f);
					if (!t0)
					{
						t1 = qbi::fabs (j * 16.0f) > 48.0f;
					}
					if (QF (t0) || t1)
					{
						outer = outer + 1.0f;
					}
					// else if((trace_endpos - eye) * fw > dist + 8)
				}
				else
				{
					t1 = dist + 8.0f;
					if (qdot (G->trace_endpos - eye, fw) > t1)
					{
						// holes = holes + 1; // (inside the box's reach, past the ring's plane: between its stones)
						holes = holes + 1.0f;
					}
					// }
				}
				j = j + 1.0f;
			}
			// }
			i = i + 1.0f;
		}
		// VR_Test_Check(outer > 0, sprintf("turned %v: %g of %g hits past the old box", e.angles, outer, hits));
		t0 = QI (outer > 0.0f);
		bi::sprintf (qstr::turned_v_g_of_g_hits, E (e)->angles, outer, hits);
		qc::VR_Test_Check (QF (t0), Str (QI (F (OFS_RETURN))));
		// VR_Test_Check(holes > 0, sprintf("turned %v: %g shots flew on through the box between its stones (its model, not "
		t0 = QI (holes > 0.0f);
		// "its box, is hit)", e.angles, holes));
		bi::sprintf (qstr::turned_v_g_shots_flew_on, E (e)->angles, holes);
		qc::VR_Test_Check (QF (t0), Str (QI (F (OFS_RETURN))));
		// }
		k = k + 1.0f;
	}
	// remove(e);
	bi::remove (Ent (e));
	// VR_Test_Verdict();
	qc::VR_Test_Verdict ();
	// };
}

// dwell/dw_test.qc:1424
void DW_OwnedCheck (Ent p, float xHand, float xWid, float xVar, Str xWhat)
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_OwnedCheck);
	float t4, t5;
	int r;
	// entity r = VRGetEntWeaponInst(p, xHand);
	r = qc::VRGetEntWeaponInst (p, xHand).ofs ();
	// VR_Test_Check(VRGetEntWeapon(p, xHand) == xWid && r != world && r.wi_dwvar == xVar,
	t4 = ((E (p)->weapon * (xHand != G->cVR_OffHand)) + (E (p)->weapon2 * (xHand == G->cVR_OffHand))) == xWid;
	t5 = r != G->world.ofs ();
	t4 = (t4 && t5) && E (r)->wi_dwvar == xVar;
	// sprintf("%s: weapon %g (want %g), its variant %g (want %g)", xWhat, VRGetEntWeapon(p, xHand), xWid, r.wi_dwvar, xVar));
	bi::sprintf (qstr::s_weapon_g_want_g_its,
	             xWhat,
	             (E (p)->weapon * (xHand != G->cVR_OffHand)) + (E (p)->weapon2 * (xHand == G->cVR_OffHand)),
	             xWid,
	             E (r)->wi_dwvar,
	             xVar);
	qc::VR_Test_Check (t4, Str (QI (F (OFS_RETURN))));
	// };
}

// dwell/dw_test.qc:1432
void DW_OwnedHolster (Ent p, float hs, float xWid)
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_OwnedHolster);
	int ternary;
	// entity os = self;
	// self = p;
	const SelfScope selfScope (p);
	// setHolsterWeapon(hs, xWid);
	qc::setHolsterWeapon (game::self (), hs, xWid);
	// setHolsterWeaponFlags(hs, 0);
	qc::setHolsterWeaponFlags (game::self (), hs, 0.0f);
	// setHolsterWeaponModel(hs, WeaponIdToModel(xWid, 0));
	qc::setHolsterWeaponModel (game::self (), hs, Str (QI (qc::WeaponIdToModel (xWid, 0.0f).bits ())));
	// VRSetEntHolsterWeaponInst(p, hs, xWid == WID_FIST ? world : WeaponInst_New(WeaponIdToBaseClipSize(xWid)));
	if (xWid == 0.0f)
	{
		ternary = G->world.ofs ();
	}
	else
	{
		// (weaponident: a new record of his, the last of its kind he had, as every path makes one)
		ternary = qc::WeaponInst_OwnedNew (p.ofs (), xWid, qc::WeaponInst_New (qc::WeaponIdToBaseClipSize (xWid)).ofs ());
	}
	qc::VRSetEntHolsterWeaponInst (p, hs, Ent (ternary));
	// self = os;
	// };
}

// dwell/dw_test.qc:1444
void DW_OwnedPickup (Ent p, float xHand, float xWid, float xVar)
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_OwnedPickup);
	float ternary;
	int pk, t0;
	// entity pk = spawn();
	pk = bi::spawn ().ofs ();
	// pk.vr_dw_var = xVar;
	Ent (pk).set (&qfields::vr_dw_var, xVar);
	// pk.netname = DW_VariantName(xVar);
	Ent (pk).set (&qfields::netname, qc::DW_VariantName (xVar));
	// VR_WeaponUtil_EntAddWeapon(p, xWid);
	qc::VR_WeaponUtil_EntAddWeapon (p, xWid);
	// DW_PickupOwned(pk, p);
	qc::DW_PickupOwned (Ent (pk), p);
	// VRGiveEntWeapon(p, xHand, xWid, 0, WeaponIdToBaseClipSize(xWid));
	qc::VRGiveEntWeapon (p, xHand, xWid, 0.0f, qc::WeaponIdToBaseClipSize (xWid));
	// DW_VariantGiven(pk, p, xHand);
	qc::DW_VariantGiven (Ent (pk), p, xHand);
	// remove(pk);
	bi::remove (Ent (pk));
	// DW_OwnedCheck(p, xHand, xWid, xVar, sprintf("the %s's pickup", DW_VariantName(xVar)));
	I (OFS_RETURN) = qc::DW_VariantName (xVar).id ();
	bi::sprintf (qstr::the_s_s_pickup, F (OFS_RETURN));
	qc::DW_OwnedCheck (p, xHand, xWid, xVar, Str (QI (F (OFS_RETURN))));
	// VR_Test_Check(p.vr_owned_vars & (xVar == 1 ? 1 : 2), sprintf("the %s owned (bits %g)", DW_VariantName(xVar), p.vr_owned_vars));
	t0 = QI (E (p)->vr_owned_vars);
	if (xVar == 1.0f)
	{
		ternary = 1.0f;
	}
	else
	{
		ternary = 2.0f;
	}
	t0 = QI ((float)((int)QF (t0) & (int)ternary));
	I (OFS_RETURN) = qc::DW_VariantName (xVar).id ();
	bi::sprintf (qstr::the_s_owned_bits_g, F (OFS_RETURN), E (p)->vr_owned_vars);
	qc::VR_Test_Check (QF (t0), Str (QI (F (OFS_RETURN))));
	// };
}

// dwell/dw_test.qc:1458
void DW_OwnedTest_Think ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_OwnedTest_Think);
	const Ent self = game::self ();
	float t0;
	int p;
	// entity p = VR_Player();
	p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	// dw_ot_frames++;
	G->dw_ot_frames = G->dw_ot_frames + 1.0f;
	// if(dw_ot_frames < 4)
	if (G->dw_ot_frames < 4.0f)
	{
		// self.nextthink = time + 0.001; // (the next frame)
		self.set (&qfields::nextthink, G->time + 0.00100000005f);
		// return;
		return;
	}
	// VR_Test_Check(wi_owned_late == dw_ot_late0 + 1, sprintf("no path left a record to PlayerPostThink's sync, the one "
	// (weaponident: the guard's count of identity changes with no event, 0; the plain record stays plain)
	t0 = (float)qc::WeaponInst_IdentChanges () == G->dw_ot_late0;
	// "put in bypassing every path made by it: %g late (want 1)", wi_owned_late - dw_ot_late0));
	bi::sprintf (qstr::no_path_left_a_record_to, (float)qc::WeaponInst_IdentChanges () - G->dw_ot_late0);
	qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
	// DW_OwnedCheck(p, cVR_OffHand, WID_LIGHTNING, DW_VAR_LANCE, "a plain record put in the off hand, 4 frames on");
	qc::DW_OwnedCheck (Ent (p), G->cVR_OffHand, 11.0f, 0.0f, qstr::a_plain_record_put_in_the);
	// VRGiveEntWeapon(p, cVR_OffHand, WID_FIST, 0, 0);
	qc::VRGiveEntWeapon (Ent (p), G->cVR_OffHand, 0.0f, 0.0f, 0.0f);
	// (weaponident: the Lance his again, the last lightning gun he had, for 232)
	qc::DW_OwnedPickup (Ent (p), G->TRUE_, 11.0f, G->VR_ATT_DAGGER_);
	qc::VRGiveEntWeapon (Ent (p), G->TRUE_, 0.0f, 0.0f, 0.0f);
	// DW_OwnedHolster(p, VR_FlatHolster_Hotspot(0), WID_SUPER_SHOTGUN); // (for 232: plain, made the Rotary by the sync)
	qc::DW_OwnedHolster (Ent (p), qc::VR_FlatHolster_Hotspot (0.0f), 5.0f);
	// remove(self);
	bi::remove (G->self);
	// VR_Test_Verdict();
	qc::VR_Test_Verdict ();
	// };
}

// dwell/dw_test.qc:1476
void DW_OwnedTest (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_OwnedTest);
	float t1 = F (88020); // (read before written on a path: the VM's slot)
	float flat, hs, mode, n, ssg;
	int os, ternary, pk, d, prop, t, t0;
	// VR_Test_BeginFlags("dwowned", VR_TEST_LOUD);
	qc::VR_Test_BeginFlags (qstr::dwowned, G->TRUE_);
	// entity os = self;
	os = G->self.ofs ();
	// self = p;
	G->self = p;
	// float flat = VR_FlatPlay(p);
	flat = qc::VR_FlatPlay (p);
	// float hs = VR_FlatHolster_Hotspot(0);
	hs = qc::VR_FlatHolster_Hotspot (0.0f);
	// float mode = cvar_hget(cvarh_vr_holster_mode);
	mode = qbi::cvar_hget (G->cvarh_vr_holster_mode);
	// cvar_set("vr_holster_mode", ftos(QVR_WEAPONMODE_IMMERSIVE));
	bi::cvar_set (qstr::vr_holster_mode, Str (QI (bi::ftos (G->cVR_OffHand).bits ())));
	// p.vr_owned_vars = 0;
	p.set (&qfields::vr_owned_vars, 0.0f);
	// VR_WeaponUtil_EntAddWeapon(p, WID_SHOTGUN);
	qc::VR_WeaponUtil_EntAddWeapon (p, 4.0f);
	// p.ammo_shells = 100;
	p.set (&qfields::ammo_shells, 100.0f);
	// p.ammo_cells = 100;
	p.set (&qfields::ammo_cells, 100.0f);
	// VRGiveEntWeapon(p, cVR_MainHand, WID_FIST, 0, 0);
	qc::VRGiveEntWeapon (p, G->TRUE_, 0.0f, 0.0f, 0.0f);
	// VRGiveEntWeapon(p, cVR_OffHand, WID_FIST, 0, 0);
	qc::VRGiveEntWeapon (p, G->cVR_OffHand, 0.0f, 0.0f, 0.0f);
	// DW_OwnedHolster(p, hs, WID_FIST);
	qc::DW_OwnedHolster (p, hs, 0.0f);
	// DW_OwnedPickup(p, cVR_MainHand, WID_LIGHTNING, DW_VAR_LANCE);
	qc::DW_OwnedPickup (p, G->TRUE_, 11.0f, G->VR_ATT_DAGGER_);
	// DW_OwnedPickup(p, cVR_OffHand, WID_SUPER_SHOTGUN, DW_VAR_ROTARY);
	qc::DW_OwnedPickup (p, G->cVR_OffHand, 5.0f, G->TRUE_);
	// VRGiveEntWeapon(p, cVR_MainHand, WID_FIST, 0, 0);
	qc::VRGiveEntWeapon (p, G->TRUE_, 0.0f, 0.0f, 0.0f);
	// VRGiveEntWeapon(p, cVR_OffHand, WID_FIST, 0, 0);
	qc::VRGiveEntWeapon (p, G->cVR_OffHand, 0.0f, 0.0f, 0.0f);
	// self.impulse = 8;
	game::self ().set (&qfields::impulse, 8.0f);
	// if(flat) { ImpulseCommands(); } else { W_ChangeWeapon(); }
	if (flat != 0.0f)
	{
		qc::ImpulseCommands ();
	}
	else
	{
		qc::W_ChangeWeapon (game::self ());
		// self.impulse = 0;
	}
	game::self ().set (&qfields::impulse, 0.0f);
	// DW_OwnedCheck(p, cVR_MainHand, WID_LIGHTNING, DW_VAR_LANCE, flat ? "the weapon key (8, flat)" : "the weapon key (8, W_ChangeWeapon)");
	if (flat != 0.0f)
	{
		ternary = qstr::the_weapon_key_8_flat.id ();
	}
	else
	{
		ternary = qstr::the_weapon_key_8_w_changeweapon.id ();
	}
	qc::DW_OwnedCheck (p, G->TRUE_, 11.0f, G->VR_ATT_DAGGER_, Str (ternary));
	// VRGiveEntWeapon(p, cVR_MainHand, WID_SHOTGUN, 0, WeaponIdToBaseClipSize(WID_SHOTGUN));
	F (OFS_RETURN) = qc::WeaponIdToBaseClipSize (4.0f);
	qc::VRGiveEntWeapon (p, G->TRUE_, 4.0f, 0.0f, F (OFS_RETURN));
	// float n, ssg = FALSE;
	ssg = 0.0f;
	// for(n = 0; n < 12 && p.weapon != WID_LIGHTNING; n++)
	n = 0.0f;
	for (;;)
	{
		frame.loop ();
		t0 = QI (n < 12.0f);
		if (t0)
		{
			t1 = E (p)->weapon != 11.0f;
		}
		if (!(QF (t0) && t1))
			break;
		// CycleWeaponCommand(cVR_MainHand, p.weapon, VRGetEntWeaponPtr(p, cVR_MainHand), p.weaponflags,
		// VRGetEntWeaponFlagsPtr(p, cVR_MainHand));
		t0 = QI (QF (qc::VRGetEntWeaponPtr (p.ofs (), G->TRUE_)));
		I (OFS_RETURN) = qc::VRGetEntWeaponFlagsPtr (p.ofs (), G->TRUE_);
		qc::CycleWeaponCommand (game::self (), G->TRUE_, E (p)->weapon, t0, E (p)->weaponflags, QI (F (OFS_RETURN)));
		// if(p.weapon == WID_SUPER_SHOTGUN && !ssg)
		t1 = !ssg;
		if ((E (p)->weapon == 5.0f) && t1)
		{
			// ssg = TRUE;
			ssg = G->TRUE_;
			// DW_OwnedCheck(p, cVR_MainHand, WID_SUPER_SHOTGUN, DW_VAR_ROTARY, "next weapon: the super shotgun");
			qc::DW_OwnedCheck (p, G->TRUE_, 5.0f, G->TRUE_, qstr::next_weapon_the_super_shotgun);
		}
		// }
		n = n + 1.0f;
	}
	// VR_Test_Check(ssg, "next weapon went through the super shotgun");
	qc::VR_Test_Check (ssg, qstr::next_weapon_went_through_the_super);
	// DW_OwnedCheck(p, cVR_MainHand, WID_LIGHTNING, DW_VAR_LANCE, "next weapon: the lightning gun");
	qc::DW_OwnedCheck (p, G->TRUE_, 11.0f, G->VR_ATT_DAGGER_, qstr::next_weapon_the_lightning_gun);
	// VRGiveEntWeapon(p, cVR_MainHand, WID_FIST, 0, 0);
	qc::VRGiveEntWeapon (p, G->TRUE_, 0.0f, 0.0f, 0.0f);
	// entity pk = spawn();
	pk = bi::spawn ().ofs ();
	// pk.netname = "Thunderbolt";
	Ent (pk).set (&qfields::netname, qstr::thunderbolt);
	// DW_PickupOwned(pk, p);
	qc::DW_PickupOwned (Ent (pk), p);
	// VRGiveEntWeapon(p, cVR_MainHand, WID_LIGHTNING, 0, WeaponIdToBaseClipSize(WID_LIGHTNING));
	F (OFS_RETURN) = qc::WeaponIdToBaseClipSize (11.0f);
	qc::VRGiveEntWeapon (p, G->TRUE_, 11.0f, 0.0f, F (OFS_RETURN));
	// DW_VariantGiven(pk, p, cVR_MainHand);
	qc::DW_VariantGiven (Ent (pk), p, G->TRUE_);
	// remove(pk);
	bi::remove (Ent (pk));
	// DW_OwnedCheck(p, cVR_MainHand, WID_LIGHTNING, DW_VAR_LANCE, "a plain lightning gun's pickup");
	// (weaponident: a plain pickup is a plain gun, never the Lance he had; then the Lance taken again)
	qc::DW_OwnedCheck (p, G->TRUE_, 11.0f, 0.0f, qstr::a_plain_lightning_gun_s_pickup);
	// VRGiveEntWeapon(p, cVR_MainHand, WID_FIST, 0, 0);
	qc::VRGiveEntWeapon (p, G->TRUE_, 0.0f, 0.0f, 0.0f);
	qc::DW_OwnedPickup (p, G->TRUE_, 11.0f, G->VR_ATT_DAGGER_);
	qc::VRGiveEntWeapon (p, G->TRUE_, 0.0f, 0.0f, 0.0f);
	// self.impulse = 150 + WID_LIGHTNING;
	game::self ().set (&qfields::impulse, 161.0f);
	// ImpulseCommands();
	qc::ImpulseCommands ();
	// self.impulse = 0;
	game::self ().set (&qfields::impulse, 0.0f);
	// DW_OwnedCheck(p, cVR_MainHand, WID_LIGHTNING, DW_VAR_LANCE, "the cheat impulse 150 + id");
	qc::DW_OwnedCheck (p, G->TRUE_, 11.0f, G->VR_ATT_DAGGER_, qstr::the_cheat_impulse_150_id);
	// VRGiveEntWeapon(p, cVR_MainHand, WID_FIST, 0, 0);
	qc::VRGiveEntWeapon (p, G->TRUE_, 0.0f, 0.0f, 0.0f);
	// DW_OwnedHolster(p, hs, WID_LIGHTNING);
	qc::DW_OwnedHolster (p, hs, 11.0f);
	// VRDrawHolsterWeapon(p, cVR_MainHand, hs);
	qc::VRDrawHolsterWeapon (game::self (), p, G->TRUE_, hs);
	// DW_OwnedCheck(p, cVR_MainHand, WID_LIGHTNING, DW_VAR_LANCE, "a holster's draw (immersive)");
	qc::DW_OwnedCheck (p, G->TRUE_, 11.0f, G->VR_ATT_DAGGER_, qstr::a_holster_s_draw_immersive);
	// VRGiveEntWeapon(p, cVR_MainHand, WID_FIST, 0, 0);
	qc::VRGiveEntWeapon (p, G->TRUE_, 0.0f, 0.0f, 0.0f);
	// cvar_set("vr_holster_mode", ftos(QVR_WEAPONMODE_CYCLEQUICKSLOT));
	bi::cvar_set (qstr::vr_holster_mode, Str (QI (bi::ftos (G->TRUE_).bits ())));
	// DW_OwnedHolster(p, hs, WID_LIGHTNING);
	qc::DW_OwnedHolster (p, hs, 11.0f);
	// VRDrawHolsterWeapon(p, cVR_MainHand, hs);
	qc::VRDrawHolsterWeapon (game::self (), p, G->TRUE_, hs);
	// DW_OwnedCheck(p, cVR_MainHand, WID_LIGHTNING, DW_VAR_LANCE, "a holster's draw (quick slot: its copy)");
	qc::DW_OwnedCheck (p, G->TRUE_, 11.0f, G->VR_ATT_DAGGER_, qstr::a_holster_s_draw_quick_slot);
	// cvar_set("vr_holster_mode", ftos(QVR_WEAPONMODE_IMMERSIVE));
	bi::cvar_set (qstr::vr_holster_mode, Str (QI (bi::ftos (G->cVR_OffHand).bits ())));
	// VRGiveEntWeapon(p, cVR_MainHand, WID_FIST, 0, 0);
	qc::VRGiveEntWeapon (p, G->TRUE_, 0.0f, 0.0f, 0.0f);
	// DW_OwnedHolster(p, hs, WID_LIGHTNING);
	qc::DW_OwnedHolster (p, hs, 11.0f);
	// VR_Wheel_Pick(cVR_MainHand, 0);
	qc::VR_Wheel_Pick (G->TRUE_, 0.0f);
	// self = p;
	G->self = p;
	// DW_OwnedCheck(p, cVR_MainHand, WID_LIGHTNING, DW_VAR_LANCE, "the weapon wheel's pick");
	qc::DW_OwnedCheck (p, G->TRUE_, 11.0f, G->VR_ATT_DAGGER_, qstr::the_weapon_wheel_s_pick);
	// DW_OwnedHolster(p, hs, WID_FIST);
	qc::DW_OwnedHolster (p, hs, 0.0f);
	// VRGiveEntWeapon(p, cVR_MainHand, WID_FIST, 0, 0);
	qc::VRGiveEntWeapon (p, G->TRUE_, 0.0f, 0.0f, 0.0f);
	// entity d = spawn();
	d = bi::spawn ().ofs ();
	// setorigin(d, p.origin);
	bi::setorigin (Ent (d), E (p)->origin);
	// entity prop = VR_DeathDropOf(d, WID_LIGHTNING, 0, world, cVR_MainHand);
	prop = qc::VR_DeathDropOf (Ent (d), 11.0f, 0.0f, G->world, G->TRUE_).ofs ();
	// remove(d);
	bi::remove (Ent (d));
	// VR_Test_Check(prop != world && prop.weaponinst.wi_dwvar == 0, "a plain lightning gun prop made (its record plain)");
	t0 = QI (prop != G->world.ofs ());
	if (t0)
	{
		t1 = E (E (prop)->weaponinst)->wi_dwvar == 0.0f;
	}
	qc::VR_Test_Check (float (QF (t0) && t1), qstr::a_plain_lightning_gun_prop_made);
	// wpnthrow_handtouch_impl(cVR_MainHand, prop, p, VRGetEntWeaponPtr(p, cVR_MainHand), VRGetEntWeaponFlagsPtr(p, cVR_MainHand));
	t0 = QI (QF (qc::VRGetEntWeaponPtr (p.ofs (), G->TRUE_)));
	I (OFS_RETURN) = qc::VRGetEntWeaponFlagsPtr (p.ofs (), G->TRUE_);
	qc::wpnthrow_handtouch_impl (G->TRUE_, prop, p.ofs (), t0, QI (F (OFS_RETURN)));
	// self = p;
	G->self = p;
	// DW_OwnedCheck(p, cVR_MainHand, WID_LIGHTNING, DW_VAR_LANCE, "a plain lightning gun prop taken");
	// (weaponident: a plain prop taken stays plain; the Lance taken again before his own drop)
	qc::DW_OwnedCheck (p, G->TRUE_, 11.0f, 0.0f, qstr::a_plain_lightning_gun_prop_taken);
	qc::VRGiveEntWeapon (p, G->TRUE_, 0.0f, 0.0f, 0.0f);
	qc::DW_OwnedPickup (p, G->TRUE_, 11.0f, G->VR_ATT_DAGGER_);
	G->self = p;
	// prop = VR_DeathDropOf(p, WID_LIGHTNING, 0, world, cVR_MainHand);
	prop = qc::VR_DeathDropOf (p, 11.0f, 0.0f, G->world, G->TRUE_).ofs ();
	// VR_Test_Check(prop != world && prop.weaponinst.wi_dwvar == DW_VAR_LANCE, sprintf("his own drop of a lightning gun: "
	t0 = QI (prop != G->world.ofs ());
	if (t0)
	{
		t1 = E (E (prop)->weaponinst)->wi_dwvar == G->VR_ATT_DAGGER_;
	}
	t0 = QI (QF (t0) && t1);
	// "its record's variant %g", prop.weaponinst.wi_dwvar));
	bi::sprintf (qstr::his_own_drop_of_a_lightning, E (E (prop)->weaponinst)->wi_dwvar);
	qc::VR_Test_Check (QF (t0), Str (QI (F (OFS_RETURN))));
	// if(prop) { remove(prop); }
	if (prop)
	{
		bi::remove (Ent (prop));
	}
	// VRGiveEntWeapon(p, cVR_MainHand, WID_FIST, 0, 0);
	qc::VRGiveEntWeapon (p, G->TRUE_, 0.0f, 0.0f, 0.0f);
	// W_SetCurrentAmmoFor(cVR_MainHand);
	qc::W_SetCurrentAmmoFor (game::self (), G->TRUE_);
	// dw_ot_late0 = wi_owned_late;
	G->dw_ot_late0 = (float)qc::WeaponInst_IdentChanges (); // (weaponident: the guard's count)
	// p.weapon2 = WID_LIGHTNING;
	p.set (&qfields::weapon2, 11.0f);
	// p.weaponinst2 = WeaponInst_New(WeaponIdToBaseClipSize(WID_LIGHTNING));
	p.set (&qfields::weaponinst2, qc::WeaponInst_New (qc::WeaponIdToBaseClipSize (11.0f)));
	// cvar_set("vr_holster_mode", ftos(mode));
	bi::cvar_set (qstr::vr_holster_mode, Str (QI (bi::ftos (mode).bits ())));
	// self = os;
	G->self = Ent (os);
	// dw_ot_frames = 0;
	G->dw_ot_frames = 0.0f;
	// entity t = spawn();
	t = bi::spawn ().ofs ();
	// t.think = DW_OwnedTest_Think;
	Ent (t).set (&qfields::think, G->DW_OwnedTest_Think);
	// t.nextthink = time + 0.001;
	Ent (t).set (&qfields::nextthink, G->time + 0.00100000005f);
	// };
}

// dwell/dw_test.qc:1580
void DW_OwnedTest2 (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_OwnedTest2);
	float hs, t0;
	int r;
	// VR_Test_BeginFlags("dwowned2", VR_TEST_LOUD | VR_TEST_ECHO);
	qc::VR_Test_BeginFlags (qstr::dwowned2, 5.0f);
	// entity os = self;
	// self = p;
	{
		const SelfScope selfScope (p);
		// VR_Test_Check(p.vr_owned_vars == 3, sprintf("both still owned (bits %g, want 3)", p.vr_owned_vars));
		t0 = E (p)->vr_owned_vars == 3.0f;
		bi::sprintf (qstr::both_still_owned_bits_g_want, E (p)->vr_owned_vars);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// float hs = VR_FlatHolster_Hotspot(0);
		hs = qc::VR_FlatHolster_Hotspot (0.0f);
		// entity r = VRGetEntHolsterWeaponInst(p, hs);
		r = qc::VRGetEntHolsterWeaponInst (p, hs).ofs ();
		// VR_Test_Check(getHolsterWeapon(hs) == WID_SUPER_SHOTGUN && r.wi_dwvar == DW_VAR_ROTARY,
		t0 = qc::getHolsterWeapon (game::self (), hs) == 5.0f && E (r)->wi_dwvar == G->TRUE_;
		// sprintf("holster 0's super shotgun the Rotary (weapon %g, variant %g)", getHolsterWeapon(hs), r.wi_dwvar));
		F (OFS_RETURN) = qc::getHolsterWeapon (game::self (), hs);
		bi::sprintf (qstr::holster_0_s_super_shotgun_the, F (OFS_RETURN), E (r)->wi_dwvar);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// VRGiveEntWeapon(p, cVR_MainHand, WID_FIST, 0, 0);
		qc::VRGiveEntWeapon (p, G->TRUE_, 0.0f, 0.0f, 0.0f);
		// self.impulse = 8;
		game::self ().set (&qfields::impulse, 8.0f);
		// if(VR_FlatPlay(p)) { ImpulseCommands(); } else { W_ChangeWeapon(); }
		t0 = qc::VR_FlatPlay (p) != 0.0f;
		if (QI (t0))
		{
			qc::ImpulseCommands ();
		}
		else
		{
			qc::W_ChangeWeapon (game::self ());
			// self.impulse = 0;
		}
		game::self ().set (&qfields::impulse, 0.0f);
		// DW_OwnedCheck(p, cVR_MainHand, WID_LIGHTNING, DW_VAR_LANCE, "the weapon key's lightning gun");
		qc::DW_OwnedCheck (p, G->TRUE_, 11.0f, G->VR_ATT_DAGGER_, qstr::the_weapon_key_s_lightning_gun);
		// self = os;
	}
	// VR_Test_Verdict();
	qc::VR_Test_Verdict ();
	// };
}

// dwell/dw_test.qc:1600
void DW_OwnedMP_Setup ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_OwnedMP_Setup);
	float n;
	int os, p;
	// VR_Test_BeginFlags("dwowned_mp", VR_TEST_LOUD | VR_TEST_ECHO);
	qc::VR_Test_BeginFlags (qstr::dwowned_mp, 5.0f);
	// entity os = self;
	os = G->self.ofs ();
	// float n = 0;
	n = 0.0f;
	// for(entity p = VR_Player(); p; p = VR_NextPlayer(p))
	p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	for (;;)
	{
		frame.loop ();
		if (!p)
			break;
		// self = p;
		G->self = Ent (p);
		// p.ammo_cells = 100;
		Ent (p).set (&qfields::ammo_cells, 100.0f);
		// DW_OwnedPickup(p, cVR_MainHand, WID_LIGHTNING, DW_VAR_LANCE);
		qc::DW_OwnedPickup (Ent (p), G->TRUE_, 11.0f, G->VR_ATT_DAGGER_);
		// VRGiveEntWeapon(p, cVR_MainHand, WID_FIST, 0, 0);
		qc::VRGiveEntWeapon (Ent (p), G->TRUE_, 0.0f, 0.0f, 0.0f);
		// W_SetCurrentAmmoFor(cVR_MainHand);
		qc::W_SetCurrentAmmoFor (game::self (), G->TRUE_);
		// n++;
		n = n + 1.0f;
		// }
		p = bi::find (Ent (p), fld::classname, qstr::player).ofs ();
	}
	// self = os;
	G->self = Ent (os);
	// localcmd(sprintf("echo \"dwowned_mp: ready, %g players own the Crystal Lance\"\n", n));
	bi::localcmd (bi::sprintf (qstr::echo_dwowned_mp_ready_g_players, n));
	// };
}

// dwell/dw_test.qc:1619
void DW_OwnedMP_Think ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_OwnedMP_Think);
	float t0;
	int os, got, p, q;
	// entity os = self;
	os = G->self.ofs ();
	// entity got = world;
	got = G->world.ofs ();
	// for(entity p = VR_Player(); p; p = VR_NextPlayer(p))
	p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	for (;;)
	{
		frame.loop ();
		if (!p)
			break;
		// if(p.weapon == WID_LIGHTNING) { got = p; }
		if (E (p)->weapon == 11.0f)
		{
			got = p;
		}
		// }
		p = bi::find (Ent (p), fld::classname, qstr::player).ofs ();
	}
	// dw_ot_frames++;
	G->dw_ot_frames = G->dw_ot_frames + 1.0f;
	// if(got == world && dw_ot_frames < 720)
	if ((got == G->world.ofs ()) && (G->dw_ot_frames < 720.0f))
	{
		// self.nextthink = time + 0.001;
		game::self ().set (&qfields::nextthink, G->time + 0.00100000005f);
		// return;
		return;
	}
	// VR_Test_Check(got != world, "a client's weapon key (8) reached the server (timed out after 720 frames otherwise)");
	qc::VR_Test_Check (float (got != G->world.ofs ()), qstr::a_client_s_weapon_key_8);
	// if(got)
	if (got)
	{
		// DW_OwnedCheck(got, cVR_MainHand, WID_LIGHTNING, DW_VAR_LANCE, sprintf("%s's weapon key, from his client", got.netname));
		bi::sprintf (qstr::s_s_weapon_key_from_his, E (got)->netname.bits ());
		qc::DW_OwnedCheck (Ent (got), G->TRUE_, 11.0f, G->VR_ATT_DAGGER_, Str (QI (F (OFS_RETURN))));
	}
	// for(entity q = VR_Player(); q; q = VR_NextPlayer(q))
	q = bi::find (G->world, fld::classname, qstr::player).ofs ();
	for (;;)
	{
		frame.loop ();
		if (!q)
			break;
		// self = q;
		G->self = Ent (q);
		// q.movetype = MOVETYPE_TOSS; // (as a dead player is: his body's copy must not walk, SV_Physics' "bad movetype 3")
		Ent (q).set (&qfields::movetype, G->QVR_HS_RIGHT_HIP_HOLSTER_);
		// q.deadflag = DEAD_DEAD;
		Ent (q).set (&qfields::deadflag, G->VR_ATT_DAGGER_);
		// respawn(); // (coop: the level's parms, his edict kept)
		qc::respawn ();
		// self = q;
		G->self = Ent (q);
		// VR_Test_Check(q.vr_owned_vars & 2, sprintf("%s respawned still owns the Lance (bits %g)", q.netname, q.vr_owned_vars));
		t0 = (float)((int)E (q)->vr_owned_vars & (int)2.0f);
		bi::sprintf (qstr::s_respawned_still_owns_the_lance, E (q)->netname.bits (), E (q)->vr_owned_vars);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// VR_WeaponUtil_EntAddWeapon(q, WID_LIGHTNING);
		qc::VR_WeaponUtil_EntAddWeapon (Ent (q), 11.0f);
		// q.ammo_cells = 100;
		Ent (q).set (&qfields::ammo_cells, 100.0f);
		// VRGiveEntWeapon(q, cVR_MainHand, WID_FIST, 0, 0);
		qc::VRGiveEntWeapon (Ent (q), G->TRUE_, 0.0f, 0.0f, 0.0f);
		// self.impulse = 8;
		game::self ().set (&qfields::impulse, 8.0f);
		// W_ChangeWeapon();
		qc::W_ChangeWeapon (game::self ());
		// self.impulse = 0;
		game::self ().set (&qfields::impulse, 0.0f);
		// DW_OwnedCheck(q, cVR_MainHand, WID_LIGHTNING, DW_VAR_LANCE, sprintf("%s respawned: the weapon key's lightning gun", q.netname));
		bi::sprintf (qstr::s_respawned_the_weapon_key_s, E (q)->netname.bits ());
		qc::DW_OwnedCheck (Ent (q), G->TRUE_, 11.0f, G->VR_ATT_DAGGER_, Str (QI (F (OFS_RETURN))));
		// }
		q = bi::find (Ent (q), fld::classname, qstr::player).ofs ();
	}
	// self = os;
	G->self = Ent (os);
	// remove(self);
	bi::remove (G->self);
	// VR_Test_Verdict();
	qc::VR_Test_Verdict ();
	// };
}

// dwell/dw_test.qc:1659
void DW_OwnedTests (Ent p, float xRequest)
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_OwnedTests);
	int t;
	// if(xRequest == 231) { DW_OwnedTest(p); }
	if (xRequest == 231.0f)
	{
		qc::DW_OwnedTest (p);
	}
	// if(xRequest == 232) { DW_OwnedTest2(p); }
	if (xRequest == 232.0f)
	{
		qc::DW_OwnedTest2 (p);
	}
	// if(xRequest == 233) { DW_OwnedMP_Setup(); }
	if (xRequest == 233.0f)
	{
		qc::DW_OwnedMP_Setup ();
	}
	// if(xRequest == 234)
	if (xRequest == 234.0f)
	{
		// dw_ot_frames = 0;
		G->dw_ot_frames = 0.0f;
		// entity t = spawn();
		t = bi::spawn ().ofs ();
		// t.think = DW_OwnedMP_Think;
		Ent (t).set (&qfields::think, G->DW_OwnedMP_Think);
		// t.nextthink = time + 0.001;
		Ent (t).set (&qfields::nextthink, G->time + 0.00100000005f);
	}
	// };
}

// dwell/dw_test.qc:1683
void DW_CoexistTake (int p, float xHand, int xSpawn, int xWhat)
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_CoexistTake);
	float ternary, t0;
	int os, w;
	// entity os = self;
	os = G->self.ofs ();
	// self = p;
	G->self = Ent (p);
	// VRGiveEntWeapon(p, xHand, WID_FIST, 0, 0);
	qc::VRGiveEntWeapon (Ent (p), xHand, 0.0f, 0.0f, 0.0f);
	// self = os;
	G->self = Ent (os);
	// DW_PickupTest_Make(p, "toolgun", xSpawn);
	qc::DW_PickupTest_Make (Ent (p), qstr::toolgun, game::Fn (xSpawn));
	// entity w = vr_grab_made;
	w = G->vr_grab_made.ofs ();
	// VR_Test_Check(w != world && w.weapon == WID_LIGHTNING, sprintf("the toolgun's %s laid (weapon %g)", xWhat,
	t0 = w != G->world.ofs () && E (w)->weapon == 11.0f;
	// w != world ? w.weapon : -1));
	if (w != G->world.ofs ())
	{
		ternary = E (w)->weapon;
	}
	else
	{
		ternary = -1.0f;
	}
	bi::sprintf (qstr::the_toolgun_s_s_laid_weapon, xWhat, ternary);
	qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
	// if(w == world) { return; }
	if (w == G->world.ofs ())
	{
		return;
	}
	// wpnthrow_handtouch_impl(xHand, w, p, VRGetEntWeaponPtr(p, xHand), VRGetEntWeaponFlagsPtr(p, xHand));
	t0 = QF (qc::VRGetEntWeaponPtr (p, xHand));
	qc::wpnthrow_handtouch_impl (xHand, w, p, QI (t0), QI (QF (qc::VRGetEntWeaponFlagsPtr (p, xHand))));
	// self = os;
	G->self = Ent (os);
	// };
}

// dwell/dw_test.qc:1699
void DW_CoexistCheck (int p, float xHand, float xLance, float xModels, int xWhat)
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_CoexistCheck);
	float ternary = F (77508); // (read before written on a path: the VM's slot)
	float wid, lance, plasma, ternary_77510, ternary_77511, t4, t5;
	int r, ternary_77509, ternary_77512, m, ternary_77514, want, ternary_77516, ternary_77517;
	// entity r = VRGetEntWeaponInst(p, xHand);
	r = qc::VRGetEntWeaponInst (Ent (p), xHand).ofs ();
	// float wid = VRGetEntWeapon(p, xHand);
	t5 = E (p)->weapon2 * (xHand == G->cVR_OffHand);
	wid = (E (p)->weapon * (xHand != G->cVR_OffHand)) + t5;
	// float lance = r != world && r.wi_dwvar == DW_VAR_LANCE && !(r.wi_adup & ad_IT_UPGRADE_LG);
	t4 = r != G->world.ofs ();
	if (QI (t4))
	{
		t5 = E (r)->wi_dwvar == G->VR_ATT_DAGGER_;
	}
	t4 = t4 && t5;
	if (QI (t4))
	{
		t5 = !(float)((int)E (r)->wi_adup & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_);
	}
	lance = t4 && t5;
	// float plasma = r != world && r.wi_dwvar == 0 && (r.wi_adup & ad_IT_UPGRADE_LG);
	t4 = r != G->world.ofs ();
	if (QI (t4))
	{
		t5 = E (r)->wi_dwvar == 0.0f;
	}
	plasma = (t4 && t5) && (float)((int)E (r)->wi_adup & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_);
	// VR_Test_Check(wid == WID_LIGHTNING && (xLance ? lance : plasma), sprintf("%s: the %s hand's weapon %g, variant %g, "
	t4 = wid == 11.0f;
	if (QI (t4))
	{
		if (xLance != 0.0f)
		{
			ternary = lance;
		}
		else
		{
			ternary = plasma;
		}
	}
	t4 = t4 && ternary;
	// "upgrade %g (want the %s)", xWhat, xHand == cVR_OffHand ? "off" : "main", wid, r != world ? r.wi_dwvar : -1,
	if (xHand == G->cVR_OffHand)
	{
		ternary_77509 = qstr::off.id ();
	}
	else
	{
		ternary_77509 = qstr::main.id ();
	}
	if (r != G->world.ofs ())
	{
		ternary_77510 = E (r)->wi_dwvar;
	}
	else
	{
		ternary_77510 = -1.0f;
		// r != world ? r.wi_adup : -1, xLance ? "Crystal Lance" : "Plasma Gun"));
	}
	if (r != G->world.ofs ())
	{
		ternary_77511 = E (r)->wi_adup;
	}
	else
	{
		ternary_77511 = -1.0f;
	}
	if (xLance != 0.0f)
	{
		ternary_77512 = qstr::crystal_lance.id ();
	}
	else
	{
		ternary_77512 = qstr::plasma_gun.id ();
	}
	bi::sprintf (qstr::s_the_s_hand_s_weapon, xWhat, ternary_77509, wid, ternary_77510, ternary_77511, ternary_77512);
	qc::VR_Test_Check (t4, Str (QI (F (OFS_RETURN))));
	// if(!xModels) { return; }
	if (!QI (xModels))
	{
		return;
	}
	// string m = xHand == cVR_OffHand ? p.weaponmodel2 : p.weaponmodel;
	if (xHand == G->cVR_OffHand)
	{
		ternary_77514 = E (p)->weaponmodel2.id ();
	}
	else
	{
		ternary_77514 = E (p)->weaponmodel.id ();
	}
	m = ternary_77514;
	// string want = xLance ? DW_VRModelOf(WID_LIGHTNING) : "progs/v_plasma.mdl#vr";
	if (xLance != 0.0f)
	{
		t4 = qc::DW_VRModelOf (11.0f).bits ();
		ternary_77516 = QI (t4);
	}
	else
	{
		ternary_77516 = qstr::progs_v_plasma_mdl_vr.id ();
	}
	want = ternary_77516;
	// VR_Test_Check(m == want, sprintf("%s: the %s hand drawn with %s (want %s)", xWhat, xHand == cVR_OffHand ? "off" : "main",
	t4 = QCPP_SEQ (m, want);
	if (xHand == G->cVR_OffHand)
	{
		ternary_77517 = qstr::off.id ();
	}
	else
	{
		ternary_77517 = qstr::main.id ();
		// m, want));
	}
	bi::sprintf (qstr::s_the_s_hand_drawn_with, xWhat, ternary_77517, m, want);
	qc::VR_Test_Check (t4, Str (QI (F (OFS_RETURN))));
	// };
}

// dwell/dw_test.qc:1717
void DW_CoexistRound (int p, float xLanceFirst)
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_CoexistRound);
	float lanceHand, ternary_77504, plasmaHand, ternary_77506, hs, t0;
	int ord, ternary, rec;
	// string ord = xLanceFirst ? "A" : "B";
	if (xLanceFirst != 0.0f)
	{
		ternary = qstr::a.id ();
	}
	else
	{
		ternary = qstr::b.id ();
	}
	ord = ternary;
	// float lanceHand = xLanceFirst ? cVR_MainHand : cVR_OffHand;
	if (xLanceFirst != 0.0f)
	{
		ternary_77504 = G->TRUE_;
	}
	else
	{
		ternary_77504 = G->cVR_OffHand;
	}
	lanceHand = ternary_77504;
	// float plasmaHand = xLanceFirst ? cVR_OffHand : cVR_MainHand;
	if (xLanceFirst != 0.0f)
	{
		ternary_77506 = G->cVR_OffHand;
	}
	else
	{
		ternary_77506 = G->TRUE_;
	}
	plasmaHand = ternary_77506;
	// p.vr_owned_vars = 0;
	Ent (p).set (&qfields::vr_owned_vars, 0.0f);
	// if(xLanceFirst)
	if (xLanceFirst != 0.0f)
	{
		// DW_CoexistTake(p, lanceHand, toolgun_dw_lance, "Crystal Lance");
		qc::DW_CoexistTake (p, lanceHand, G->toolgun_dw_lance.num (), qstr::crystal_lance.id ());
		// DW_CoexistTake(p, plasmaHand, toolgun_upgrade_lg, "Plasma Gun");
		qc::DW_CoexistTake (p, plasmaHand, G->toolgun_upgrade_lg.num (), qstr::plasma_gun.id ());
		// else
		// DW_CoexistTake(p, plasmaHand, toolgun_upgrade_lg, "Plasma Gun");
	}
	else
	{
		qc::DW_CoexistTake (p, plasmaHand, G->toolgun_upgrade_lg.num (), qstr::plasma_gun.id ());
		// DW_CoexistTake(p, lanceHand, toolgun_dw_lance, "Crystal Lance");
		qc::DW_CoexistTake (p, lanceHand, G->toolgun_dw_lance.num (), qstr::crystal_lance.id ());
		// DW_CoexistCheck(p, lanceHand, TRUE, FALSE, sprintf("%s, both taken", ord));
	}
	bi::sprintf (qstr::s_both_taken, ord);
	qc::DW_CoexistCheck (p, lanceHand, G->TRUE_, G->cVR_OffHand, QI (F (OFS_RETURN)));
	// DW_CoexistCheck(p, plasmaHand, FALSE, FALSE, sprintf("%s, both taken", ord));
	bi::sprintf (qstr::s_both_taken, ord);
	qc::DW_CoexistCheck (p, plasmaHand, G->cVR_OffHand, G->cVR_OffHand, QI (F (OFS_RETURN)));
	// VR_Test_Check(p.vr_owned_vars & 2, sprintf("%s: the Lance owned (bits %g)", ord, p.vr_owned_vars));
	// (weaponident: no ownership rule; a new lightning gun of his, a weapon key's, is the last one he took: the Plasma Gun
	// in order A, the Lance in B)
	{
		const int fresh = qc::WeaponInst_OwnedNew (p, 11.0f, qc::WeaponInst_New (0.0f).ofs ());
		const int got = qc::WeaponInst_Ident (11.0f, fresh);
		const int want = xLanceFirst != 0.0f ? 11 * 8 + 1 : 11 * 8 + 2 * 2;
		bi::remove (Ent (fresh));
		t0 = got == want;
		bi::sprintf (Str (PR_SetEngineString (
		                 "%s: a weapon key's new lightning gun is the last one taken (identity %g, want %g; bits %g)")),
		             ord,
		             (float)got,
		             (float)want,
		             E (p)->vr_owned_vars);
	}
	qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
	// entity os = self;
	// self = p;
	{
		const SelfScope selfScope {Ent (p)};
		// float hs = VR_FlatHolster_Hotspot(0);
		hs = qc::VR_FlatHolster_Hotspot (0.0f);
		// entity rec = VRGetEntWeaponInst(p, plasmaHand);
		rec = qc::VRGetEntWeaponInst (Ent (p), plasmaHand).ofs ();
		// setHolsterWeapon(hs, WID_LIGHTNING);
		qc::setHolsterWeapon (game::self (), hs, 11.0f);
		// setHolsterWeaponFlags(hs, 0);
		qc::setHolsterWeaponFlags (game::self (), hs, 0.0f);
		// setHolsterWeaponModel(hs, WeaponIdToModel(WID_LIGHTNING, 0));
		I (OFS_RETURN) = qc::WeaponIdToModel (11.0f, 0.0f).id ();
		qc::setHolsterWeaponModel (game::self (), hs, Str (QI (F (OFS_RETURN))));
		// VRSetEntHolsterWeaponInst(p, hs, rec);
		qc::VRSetEntHolsterWeaponInst (Ent (p), hs, Ent (rec));
		// VRSetEntWeaponInst(p, plasmaHand, world);
		qc::VRSetEntWeaponInst (Ent (p), plasmaHand, G->world);
		// VRGiveEntWeapon(p, plasmaHand, WID_FIST, 0, 0);
		qc::VRGiveEntWeapon (Ent (p), plasmaHand, 0.0f, 0.0f, 0.0f);
		// VRDrawHolsterWeapon(p, plasmaHand, hs);
		qc::VRDrawHolsterWeapon (game::self (), Ent (p), plasmaHand, hs);
		// self = os;
	}
	// DW_CoexistCheck(p, plasmaHand, FALSE, FALSE, sprintf("%s, the Plasma Gun holstered and drawn", ord));
	bi::sprintf (qstr::s_the_plasma_gun_holstered_and, ord);
	qc::DW_CoexistCheck (p, plasmaHand, G->cVR_OffHand, G->cVR_OffHand, QI (F (OFS_RETURN)));
	// };
}

// dwell/dw_test.qc:1752
void DW_CoexistTest_Think ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_CoexistTest_Think);
	float lanceFirst, ternary_77503, ternary_77504;
	int p, ord, ternary;
	// entity p = VR_Player();
	p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	// dw_cx_frames++;
	G->dw_cx_frames = G->dw_cx_frames + 1.0f;
	// if(dw_cx_frames < 4)
	if (G->dw_cx_frames < 4.0f)
	{
		// self.nextthink = time + 0.001; // (the next frame)
		game::self ().set (&qfields::nextthink, G->time + 0.00100000005f);
		// return;
		return;
	}
	// float lanceFirst = dw_cx_phase == 0;
	lanceFirst = G->dw_cx_phase == 0.0f;
	// string ord = lanceFirst ? "A" : "B";
	if (lanceFirst != 0.0f)
	{
		ternary = qstr::a.id ();
	}
	else
	{
		ternary = qstr::b.id ();
	}
	ord = ternary;
	// DW_CoexistCheck(p, lanceFirst ? cVR_MainHand : cVR_OffHand, TRUE, TRUE, sprintf("%s, 4 frames on", ord));
	if (lanceFirst != 0.0f)
	{
		ternary_77503 = G->TRUE_;
	}
	else
	{
		ternary_77503 = G->cVR_OffHand;
	}
	bi::sprintf (qstr::s_4_frames_on, ord);
	qc::DW_CoexistCheck (p, ternary_77503, G->TRUE_, G->TRUE_, QI (F (OFS_RETURN)));
	// DW_CoexistCheck(p, lanceFirst ? cVR_OffHand : cVR_MainHand, FALSE, TRUE, sprintf("%s, 4 frames on", ord));
	if (lanceFirst != 0.0f)
	{
		ternary_77504 = G->cVR_OffHand;
	}
	else
	{
		ternary_77504 = G->TRUE_;
	}
	bi::sprintf (qstr::s_4_frames_on, ord);
	qc::DW_CoexistCheck (p, ternary_77504, G->cVR_OffHand, G->TRUE_, QI (F (OFS_RETURN)));
	// if(dw_cx_phase == 0)
	if (G->dw_cx_phase == 0.0f)
	{
		// dw_cx_phase = 1;
		G->dw_cx_phase = 1.0f;
		// dw_cx_frames = 0;
		G->dw_cx_frames = 0.0f;
		// DW_CoexistRound(p, FALSE);
		qc::DW_CoexistRound (p, G->cVR_OffHand);
		// self.nextthink = time + 0.001;
		game::self ().set (&qfields::nextthink, G->time + 0.00100000005f);
		// return;
		return;
	}
	// entity os = self;
	// self = p;
	{
		const SelfScope selfScope {Ent (p)};
		// VRGiveEntWeapon(p, cVR_MainHand, WID_FIST, 0, 0);
		qc::VRGiveEntWeapon (Ent (p), G->TRUE_, 0.0f, 0.0f, 0.0f);
		// VRGiveEntWeapon(p, cVR_OffHand, WID_FIST, 0, 0);
		qc::VRGiveEntWeapon (Ent (p), G->cVR_OffHand, 0.0f, 0.0f, 0.0f);
		// self = os;
	}
	// cvar_set("vr_holster_mode", ftos(self.cnt));
	bi::cvar_set (qstr::vr_holster_mode, Str (QI (bi::ftos (E (G->self)->cnt).bits ())));
	// remove(self);
	bi::remove (G->self);
	// VR_Test_Verdict();
	qc::VR_Test_Verdict ();
	// };
}

// dwell/dw_test.qc:1783
void DW_CoexistTest (int p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_CoexistTest);
	float t1 = F (88024); // (read before written on a path: the VM's slot)
	float t0;
	int t;
	// VR_Test_BeginFlags("dwcoexist", VR_TEST_LOUD);
	qc::VR_Test_BeginFlags (qstr::dwcoexist, G->TRUE_);
	// if(!DW_Data() || !VR_Has("progs/v_plasma.mdl"))
	t0 = !qc::DW_Data ();
	if (!QI (t0))
	{
		t1 = !qc::VR_Has (qstr::progs_v_plasma_mdl);
	}
	if (t0 || t1)
	{
		// VR_Test_Check(FALSE, sprintf("Dwell's data (%g) and AD's Plasma Gun model (%g) here", DW_Data(),
		// VR_Has("progs/v_plasma.mdl")));
		t0 = qc::DW_Data ();
		F (OFS_RETURN) = qc::VR_Has (qstr::progs_v_plasma_mdl);
		bi::sprintf (qstr::dwell_s_data_g_and_ad, t0, F (OFS_RETURN));
		qc::VR_Test_Check (G->cVR_OffHand, Str (QI (F (OFS_RETURN))));
		// VR_Test_Verdict();
		qc::VR_Test_Verdict ();
		// return;
		return;
	}
	// VR_WeaponUtil_EntAddWeapon(p, WID_LIGHTNING);
	qc::VR_WeaponUtil_EntAddWeapon (Ent (p), 11.0f);
	// p.ammo_cells = 100;
	Ent (p).set (&qfields::ammo_cells, 100.0f);
	// entity t = spawn();
	t = bi::spawn ().ofs ();
	// t.cnt = cvar_hget(cvarh_vr_holster_mode);
	Ent (t).set (&qfields::cnt, qbi::cvar_hget (G->cvarh_vr_holster_mode));
	// cvar_set("vr_holster_mode", ftos(QVR_WEAPONMODE_IMMERSIVE));
	bi::cvar_set (qstr::vr_holster_mode, Str (QI (bi::ftos (G->cVR_OffHand).bits ())));
	// dw_cx_phase = 0;
	G->dw_cx_phase = 0.0f;
	// dw_cx_frames = 0;
	G->dw_cx_frames = 0.0f;
	// DW_CoexistRound(p, TRUE);
	qc::DW_CoexistRound (p, G->TRUE_);
	// t.think = DW_CoexistTest_Think;
	Ent (t).set (&qfields::think, G->DW_CoexistTest_Think);
	// t.nextthink = time + 0.001;
	Ent (t).set (&qfields::nextthink, G->time + 0.00100000005f);
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ArrayGet_dw_gt_g ()
{
	float* const qg = qcvm->globals;
	qc::ArrayGet_dw_gt_g (F (OFS_PARM0));
}
void ArrayGet_dw_gt_t ()
{
	float* const qg = qcvm->globals;
	qc::ArrayGet_dw_gt_t (F (OFS_PARM0));
}
void ArraySet_dw_gt_g ()
{
	float* const qg = qcvm->globals;
	qc::ArraySet_dw_gt_g (F (OFS_PARM0), I (OFS_PARM1));
	QCPP_DONEG ();
}
void ArraySet_dw_gt_t ()
{
	float* const qg = qcvm->globals;
	qc::ArraySet_dw_gt_t (F (OFS_PARM0), I (OFS_PARM1));
	QCPP_DONEG ();
}
void ArraySet_dw_pt_moved ()
{
	float* const qg = qcvm->globals;
	qc::ArraySet_dw_pt_moved (F (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void DW_Test_Edicts ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::DW_Test_Edicts ();
}
void DW_HellSweep_Place ()
{
	float* const qg = qcvm->globals;
	qc::DW_HellSweep_Place (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)));
	QCPP_DONEG ();
}
void DW_HellSweep_Think ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::DW_HellSweep_Think ();
}
void DW_BossTest_Think ()
{
	float* const qg = qcvm->globals;
	qc::DW_BossTest_Think ();
	QCPP_DONEG ();
}
void DW_BossTest ()
{
	float* const qg = qcvm->globals;
	qc::DW_BossTest (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void DW_WeaponsTest_Give ()
{
	float* const qg = qcvm->globals;
	qc::DW_WeaponsTest_Give (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void DW_WeaponsTest_Hold ()
{
	float* const qg = qcvm->globals;
	qc::DW_WeaponsTest_Hold (Ent (I (OFS_PARM0)), QV (OFS_PARM1));
	QCPP_DONEG ();
}
void DW_WeaponsTest_Place ()
{
	float* const qg = qcvm->globals;
	qc::DW_WeaponsTest_Place (Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void DW_WeaponsTest_Shoot ()
{
	float* const qg = qcvm->globals;
	qc::DW_WeaponsTest_Shoot (Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void DW_WeaponsTest_SwapHolster ()
{
	float* const qg = qcvm->globals;
	qc::DW_WeaponsTest_SwapHolster (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void DW_WeaponsTest_Targets ()
{
	float* const qg = qcvm->globals;
	qc::DW_WeaponsTest_Targets (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void DW_WeaponsTest_Think ()
{
	float* const qg = qcvm->globals;
	qc::DW_WeaponsTest_Think ();
	QCPP_DONEG ();
}
void DW_GruntTest_Think ()
{
	float* const qg = qcvm->globals;
	qc::DW_GruntTest_Think ();
	QCPP_DONEG ();
}
void DW_GruntTest ()
{
	float* const qg = qcvm->globals;
	qc::DW_GruntTest (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void DW_ModelsTest_Think ()
{
	float* const qg = qcvm->globals;
	qc::DW_ModelsTest_Think (game::self ());
	QCPP_DONEG ();
}
void DW_ModelsTest ()
{
	float* const qg = qcvm->globals;
	qc::DW_ModelsTest (Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void DW_RifleGoneTest ()
{
	float* const qg = qcvm->globals;
	qc::DW_RifleGoneTest (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void DW_PickupTest_Make ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::DW_PickupTest_Make (Ent (I (OFS_PARM0)), Str (I (OFS_PARM1)), game::Fn (I (OFS_PARM2))).ofs ();
}
void DW_PickupTest ()
{
	float* const qg = qcvm->globals;
	qc::DW_PickupTest (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void DW_GateTest_Find ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::DW_GateTest_Find (Str (I (OFS_PARM0)), Str (I (OFS_PARM1)), Str (I (OFS_PARM2))).ofs ();
}
void DW_GateTest_Think ()
{
	float* const qg = qcvm->globals;
	qc::DW_GateTest_Think ();
	QCPP_DONEG ();
}
void DW_GateTest ()
{
	float* const qg = qcvm->globals;
	qc::DW_GateTest (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void DW_KamiTest_Think ()
{
	float* const qg = qcvm->globals;
	qc::DW_KamiTest_Think (game::self ());
	QCPP_DONEG ();
}
void DW_KamiTest ()
{
	float* const qg = qcvm->globals;
	qc::DW_KamiTest (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void DW_StuckTest_Think ()
{
	float* const qg = qcvm->globals;
	qc::DW_StuckTest_Think (game::self ());
	QCPP_DONEG ();
}
void DW_StuckTest ()
{
	float* const qg = qcvm->globals;
	qc::DW_StuckTest (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void DW_LanceTest_Think ()
{
	float* const qg = qcvm->globals;
	qc::DW_LanceTest_Think ();
	QCPP_DONEG ();
}
void DW_LanceTest ()
{
	float* const qg = qcvm->globals;
	qc::DW_LanceTest (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void DW_ChargeTest_Place ()
{
	float* const qg = qcvm->globals;
	qc::DW_ChargeTest_Place (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void DW_ChargeTest_End ()
{
	float* const qg = qcvm->globals;
	qc::DW_ChargeTest_End (game::self (), Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void DW_ChargeTest_Think ()
{
	float* const qg = qcvm->globals;
	qc::DW_ChargeTest_Think ();
	QCPP_DONEG ();
}
void DW_ChargeTest ()
{
	float* const qg = qcvm->globals;
	qc::DW_ChargeTest (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void DW_PushTest_At ()
{
	float* const qg = qcvm->globals;
	const glm::vec3 r = qc::DW_PushTest_At (Ent (I (OFS_PARM0)));
	QSETV (OFS_RETURN, r);
}
void DW_PushTest_Name ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::DW_PushTest_Name (F (OFS_PARM0)).id ();
}
void DW_PushTest_Fire ()
{
	float* const qg = qcvm->globals;
	qc::DW_PushTest_Fire (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), F (OFS_PARM2));
	QCPP_DONEG ();
}
void DW_PushTest_Think ()
{
	float* const qg = qcvm->globals;
	qc::DW_PushTest_Think ();
	QCPP_DONEG ();
}
void DW_PushTest ()
{
	float* const qg = qcvm->globals;
	qc::DW_PushTest (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void DW_RotaryTest_Think ()
{
	float* const qg = qcvm->globals;
	qc::DW_RotaryTest_Think ();
	QCPP_DONEG ();
}
void DW_RotaryTest ()
{
	float* const qg = qcvm->globals;
	qc::DW_RotaryTest (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void DW_WeaponsTest ()
{
	float* const qg = qcvm->globals;
	qc::DW_WeaponsTest (Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void DW_RingHitTest ()
{
	float* const qg = qcvm->globals;
	qc::DW_RingHitTest (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void DW_OwnedCheck ()
{
	float* const qg = qcvm->globals;
	qc::DW_OwnedCheck (Ent (I (OFS_PARM0)), F (OFS_PARM1), F (OFS_PARM2), F (OFS_PARM3), Str (I (OFS_PARM4)));
	QCPP_DONEG ();
}
void DW_OwnedHolster ()
{
	float* const qg = qcvm->globals;
	qc::DW_OwnedHolster (Ent (I (OFS_PARM0)), F (OFS_PARM1), F (OFS_PARM2));
	QCPP_DONEG ();
}
void DW_OwnedPickup ()
{
	float* const qg = qcvm->globals;
	qc::DW_OwnedPickup (Ent (I (OFS_PARM0)), F (OFS_PARM1), F (OFS_PARM2), F (OFS_PARM3));
	QCPP_DONEG ();
}
void DW_OwnedTest_Think ()
{
	float* const qg = qcvm->globals;
	qc::DW_OwnedTest_Think ();
	QCPP_DONEG ();
}
void DW_OwnedTest ()
{
	float* const qg = qcvm->globals;
	qc::DW_OwnedTest (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void DW_OwnedTest2 ()
{
	float* const qg = qcvm->globals;
	qc::DW_OwnedTest2 (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void DW_OwnedMP_Setup ()
{
	float* const qg = qcvm->globals;
	qc::DW_OwnedMP_Setup ();
	QCPP_DONEG ();
}
void DW_OwnedMP_Think ()
{
	float* const qg = qcvm->globals;
	qc::DW_OwnedMP_Think ();
	QCPP_DONEG ();
}
void DW_OwnedTests ()
{
	float* const qg = qcvm->globals;
	qc::DW_OwnedTests (Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void DW_CoexistTake ()
{
	float* const qg = qcvm->globals;
	qc::DW_CoexistTake (I (OFS_PARM0), F (OFS_PARM1), I (OFS_PARM2), I (OFS_PARM3));
	QCPP_DONEG ();
}
void DW_CoexistCheck ()
{
	float* const qg = qcvm->globals;
	qc::DW_CoexistCheck (I (OFS_PARM0), F (OFS_PARM1), F (OFS_PARM2), F (OFS_PARM3), I (OFS_PARM4));
	QCPP_DONEG ();
}
void DW_CoexistRound ()
{
	float* const qg = qcvm->globals;
	qc::DW_CoexistRound (I (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void DW_CoexistTest_Think ()
{
	float* const qg = qcvm->globals;
	qc::DW_CoexistTest_Think ();
	QCPP_DONEG ();
}
void DW_CoexistTest ()
{
	float* const qg = qcvm->globals;
	qc::DW_CoexistTest (I (OFS_PARM0));
	QCPP_DONEG ();
}
} // namespace qct

#endif // QVR_TESTS
