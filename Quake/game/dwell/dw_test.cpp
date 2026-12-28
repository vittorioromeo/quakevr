// dw_test.cpp -- the game code of QuakeC's dwell/dw_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "world.h" // (MOVE_)
#include "game_consts.h"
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
#include "vr/vr_weapon_ids.h"

#ifdef QVR_TESTS

namespace
{
namespace g
{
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
constexpr int SUB_Null = 879;
constexpr int SUB_NullPain = 880;
constexpr int toolgun_bloody_sg = 3653;
constexpr int toolgun_bloody_ssg = 3654;
constexpr int toolgun_upgrade_lg = 19466;
constexpr int dw_weapon_quad_shotgun = 24521;
constexpr int dw_weapon_railgun = 24522;
constexpr int toolgun_dw_rotary = 24524;
constexpr int toolgun_dw_lance = 24525;
constexpr int dw_d2_think = 24614;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm a {56272}; // "A"
constexpr game::StrImm a_client_s_weapon_key_8 {76451}; // "a client's weapon key (8) reached the server (timed out a..."
constexpr game::StrImm a_holster_s_draw_immersive {76439}; // "a holster's draw (immersive)"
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


// dwell/dw_test.qc:20
float DW_Test_Edicts ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_Test_Edicts);
	float n = 0.0f;
	int e = bi::nextent (G->world).ofs ();
	while (frame.turn () && e)
	{
		n = n + 1.0f;
		e = bi::nextent (Ent (e)).ofs ();
	}
	return n;
}

// dwell/dw_test.qc:34
void DW_HellSweep_Place (Ent em, Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_HellSweep_Place);
	float best = -1.0f;
	glm::vec3 at = E (p)->origin;
	float k = 0.0f;
	while (frame.turn () && (k < 8.0f))
	{
		glm::vec3 v0 = E (p)->origin;
		glm::vec3 v1 = qc::DW_Yaw (k * 45.0f) * 320.0f;
		bi::traceline (E (p)->origin, v0 + v1, 0.0f, p);
		if (G->trace_fraction > best)
		{
			best = G->trace_fraction;
			v0 = qc::DW_Yaw (k * 45.0f) * 32.0f;
			at = G->trace_endpos - v0;
		}
		k = k + 1.0f;
	}
	bi::setorigin (em, at);
	bi::bprint (bi::sprintf (qstr::dwhelltest_emitter_g_units_from_the, qbi::vlen (at - E (p)->origin), E (p)->origin));
}

// dwell/dw_test.qc:52
float DW_HellSweep_Think ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_HellSweep_Think);
	int em = E (G->self)->dw_test_em.ofs ();
	int p = E (G->self)->owner.ofs ();
	if (QCPP_ENOT (em) || (E (G->self)->dw_test_style > 8.0f))
	{
		return 0.0f;
	}
	float t90 = qc::DW_Test_Edicts ();
	F (OFS_RETURN) = qbi::max_ (E (G->self)->dw_test_peak, t90);
	game::self ().set (&qfields::dw_test_peak, F (OFS_RETURN));
	float t0 = bi::find (G->world, fld::classname, qstr::dw_helltask).bits ();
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
		return 1.0f;
	}
	// (d2end drops him in: on his feet first)
	if (!E (G->self)->dw_test_style && !(float)((int)E (p)->flags & (int)qk::FL_ONGROUND))
	{
		return 1.0f;
	}
	if (E (G->self)->dw_test_style > 0.0f)
	{
		float n = G->dw_hell_shots - E (G->self)->dw_test_shots0;
		// (aimed at him)
		if (E (G->self)->dw_test_style == 1.0f)
		{
			game::self ().set (&qfields::dw_test_linehits, G->dw_hell_hits - E (G->self)->dw_test_hits);
		}
		bi::bprint (bi::sprintf (qstr::dwhelltest_style_g_shots_g_hits,
		                         E (G->self)->dw_test_style,
		                         n,
		                         G->dw_hell_hits - E (G->self)->dw_test_hits,
		                         E (G->self)->dw_test_peak - E (G->self)->dw_test_base));
		if (n > 0.0f)
		{
			game::self ().set (&qfields::dw_test_fired, E (G->self)->dw_test_fired + 1.0f);
		}
	}
	game::self ().set (&qfields::dw_test_style, E (G->self)->dw_test_style + 1.0f);
	if (E (G->self)->dw_test_style > 8.0f)
	{
		float t91 = qc::DW_Test_Edicts ();
		float left = t91 - E (G->self)->dw_test_base;
		float peak = E (G->self)->dw_test_peak - E (G->self)->dw_test_base;
		bi::setorigin (Ent (em), E (G->self)->dw_test_emorg);
		Ent (em).set (&qfields::style, E (G->self)->dw_test_emstyle);
		QSETF (p,
		       fld::flags,
		       833112,
		       (float)((int)(E (p)->flags - (float)((int)E (p)->flags & (int)qk::FL_GODMODE)) |
		               (int)E (G->self)->dw_test_god));
		float fine = E (G->self)->dw_test_fired == 8.0f && E (G->self)->dw_test_linehits > 0.0f;
		float tidy = (left <= 2.0f) && (peak < 400.0f);
		game::self ().set (&qfields::dw_test_hellok, fine && tidy);
		int word = qstr::bad.id ();
		if (E (G->self)->dw_test_hellok != 0.0f)
		{
			word = qstr::ok.id ();
		}
		bi::bprint (bi::sprintf (qstr::dwhelltest_patterns_g_8_fired_the,
		                         E (G->self)->dw_test_fired,
		                         E (G->self)->dw_test_linehits,
		                         G->dw_hell_hits,
		                         peak,
		                         left,
		                         word));
		return 0.0f;
	}
	game::self ().set (&qfields::dw_test_shots0, G->dw_hell_shots);
	game::self ().set (&qfields::dw_test_hits, G->dw_hell_hits);
	Ent (em).set (&qfields::style, E (G->self)->dw_test_style);
	qc::DW_HellSweep_Place (Ent (em), Ent (p));
	{
		const SelfScope selfScope {Ent (em)};
		G->activator = Ent (p);
		QCALLD (E (em)->use);
	}
	return 1.0f;
}

// dwell/dw_test.qc:100
void DW_BossTest_Think ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_BossTest_Think);
	int b = E (G->self)->enemy.ofs ();
	int p = E (G->self)->owner.ofs ();
	QSETF (G->self, fld::nextthink, 833163, G->time + 0.100000001f);
	if (qc::DW_HellSweep_Think () != 0.0f)
	{
		return;
	}
	// (gone, or another entity in its slot)
	float over = QCPP_ENOT (b) || QCPP_SNE (E (b)->classname, E (G->self)->netname) || (E (b)->health <= 0.0f);
	if (over || (G->time > (E (G->self)->dw_test_started + 600.0f)))
	{
		float died = over;
		float motion = QCPP_SNE (E (G->self)->netname, qstr::monster_d2boss) ||
		               (((float)((int)E (G->self)->dw_test_seen & (int)60.0f) == 60.0f) && E (G->self)->dw_test_restok);
		float hell = QCPP_ENOT (E (G->self)->dw_test_em) || E (G->self)->dw_test_hellok;
		if (b)
		{
			bi::bprint (
			    bi::sprintf (qstr::dwbosstest_s_health_g_state_g, E (b)->classname.bits (), E (b)->health, E (b)->state));
		}
		bi::bprint (
		    bi::sprintf (qstr::dwbosstest_states_seen_g_rested_at, E (G->self)->dw_test_seen, E (G->self)->dw_test_restok));
		int ternary = ((died && (E (G->self)->dw_test_phases >= 3.0f)) && motion) && hell
		                  ? qstr::pass.id ()
		                  : qstr::fail.id ();
		bi::bprint (bi::sprintf (qstr::dwbosstest_s_phases_g_died_g,
		                         E (G->self)->netname.bits (),
		                         E (G->self)->dw_test_phases,
		                         died,
		                         motion,
		                         hell,
		                         ternary));
		bi::remove (G->self);
		return;
	}
	if (QCPP_SEQ (E (b)->classname, qstr::monster_d2boss) && (E (b)->state < 14.0f))
	{
		float bit = 1.0f;
		float k = 0.0f;
		while (frame.turn () && (k < E (b)->state))
		{
			bit = bit * 2.0f;
			k = k + 1.0f;
		}
		QSETF (G->self, fld::dw_test_seen, 833255, (float)((int)E (G->self)->dw_test_seen | (int)bit));
		int dest = bi::find (G->world, fld::targetname, E (b)->cu_target2).ofs ();
		if ((E (b)->state == 5.0f) && QF (dest) && (qbi::vlen (E (b)->origin - E (dest)->origin) < 1.0f))
		{
			game::self ().set (&qfields::dw_test_restok, 1.0f);
		}
	}
	int oself = G->self.ofs ();
	G->self = Ent (b);
	G->activator = Ent (p);
	if (QCPP_SEQ (E (G->self)->classname, qstr::monster_d2boss) && (E (G->self)->state == 0.0f))
	{
		bi::bprint (qstr::dwbosstest_the_sculptor_used_nl);
		QCALLD (E (G->self)->use);
	}
	else
	{
		if (QCPP_SEQ (E (G->self)->classname, qstr::monster_d1boss) && !E (G->self)->takedamage &&
		    (E (G->self)->frame >= 65.0f) && (E (G->self)->frame <= 87.0f))
		{
			// (shown its enemy: it stops channelling)
			game::self ().set (&qfields::enemy, Ent (p));
			QCALLD (E (G->self)->th_run);
		}
	}
	if (E (G->self)->takedamage && (E (G->self)->health > 0.0f))
	{
		float before = (float)((int)E (G->self)->state & (int)15.0f);
		qc::T_Damage (G->self, Ent (p), Ent (p), E (G->self)->health + 1.0f);
		if (E (G->self)->health > 0.0f)
		{
			Ent (oself).set (&qfields::dw_test_phases, E (oself)->dw_test_phases + 1.0f);
			bi::bprint (bi::sprintf (qstr::dwbosstest_phase_g_over_state_g,
			                         E (oself)->dw_test_phases,
			                         (float)((int)E (G->self)->state & (int)15.0f),
			                         before));
		}
	}
	G->self = Ent (oself);
}

// dwell/dw_test.qc:154
void DW_BossTest (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_BossTest);
	int b = bi::find (G->world, fld::classname, qstr::monster_d1boss).ofs ();
	if (!b)
	{
		b = bi::find (G->world, fld::classname, qstr::monster_d2boss).ofs ();
	}
	if (QCPP_ENOT (b) || QCPP_ENOT (p))
	{
		bi::bprint (qstr::dwbosstest_no_boss_or_no_player);
		return;
	}
	bi::bprint (bi::sprintf (qstr::dwbosstest_s_health_g_fight_nl, E (b)->classname.bits (), E (b)->health));
	// (after the map's killboss, 2 s after a phase)
	if (QCPP_SEQ (E (b)->classname, qstr::monster_d2boss))
	{
		Ent (b).set (&qfields::wait, 3.0f);
	}
	int t = bi::spawn ().ofs ();
	Ent (t).set (&qfields::classname, qstr::dw_bosstest);
	Ent (t).set (&qfields::netname, E (b)->classname);
	Ent (t).set (&qfields::enemy, Ent (b));
	Ent (t).set (&qfields::owner, p);
	Ent (t).set (&qfields::dw_test_started, G->time);
	int em = bi::find (G->world, fld::classname, qstr::target_bullethell).ofs ();
	// (the pattern sweep first: its emitter next to the player, at his height)
	if (em)
	{
		Ent (t).set (&qfields::dw_test_em, Ent (em));
		Ent (t).set (&qfields::dw_test_emorg, E (em)->origin);
		Ent (t).set (&qfields::dw_test_emstyle, E (em)->style);
		Ent (t).set (&qfields::dw_test_god, (float)((int)E (p)->flags & (int)qk::FL_GODMODE));
		p.set (&qfields::flags, (float)((int)E (p)->flags | (int)qk::FL_GODMODE));
		Ent (t).set (&qfields::dw_test_base, qc::DW_Test_Edicts ());
		Ent (t).set (&qfields::dw_test_peak, E (t)->dw_test_base);
	}
	Ent (t).set (&qfields::think, game::Fn (fnum::DW_BossTest_Think));
	Ent (t).set (&qfields::nextthink, G->time + 0.5f);
}

// dwell/dw_test.qc:199
void DW_WeaponsTest_Give (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_WeaponsTest_Give);
	int inst;
	{
		const SelfScope selfScope (p);
		qc::VR_WeaponUtil_EntAddWeapon (p, WID_SUPER_SHOTGUN);
		qc::VR_WeaponUtil_EntAddWeapon (p, WID_LIGHTNING);
		qc::VR_WeaponUtil_EntAddWeapon (p, WID_SHOTGUN);
		qc::VRGiveEntWeapon (p, qk::cVR_MainHand, WID_SUPER_SHOTGUN, 0.0f, qc::WeaponIdToBaseClipSize (WID_SUPER_SHOTGUN));
		E (p)->weaponinst.set (&qfields::wi_dwvar, qk::DW_VAR_ROTARY);
		qc::VRGiveEntWeapon (p, qk::cVR_OffHand, WID_LIGHTNING, 0.0f, qc::WeaponIdToBaseClipSize (WID_LIGHTNING));
		E (p)->weaponinst2.set (&qfields::wi_dwvar, qk::DW_VAR_LANCE);
		qc::VR_Scene_HoldGiven (p, qk::cVR_MainHand);
		qc::VR_Scene_HoldGiven (p, qk::cVR_OffHand);
		inst = qc::WeaponInst_New (qc::WeaponIdToBaseClipSize (WID_SHOTGUN)).ofs ();
		// (the retired Rifle's: dw_defs.qc)
		Ent (inst).set (&qfields::wi_dwvar, 3.0f);
		p.set (&qfields::holsterweapon0, WID_SHOTGUN);
		p.set (&qfields::holsterweaponflags0, 0.0f);
		p.set (&qfields::holsterweaponinst0, Ent (inst));
		p.set (&qfields::holsterweaponmodel0, qc::WeaponIdToModel (WID_SHOTGUN, 0.0f));
		p.set (&qfields::ammo_shells, 100.0f);
		p.set (&qfields::ammo_cells, 100.0f);
		// updateAmmoCounters(p); // (the hands' counters read the new pools at once, as give's do: vr_scenario runall's
		// SCNCOUNT check found dwell_vrmodels' both at 0 of 100, testclean)
		qc::updateAmmoCounters (p);
	}
	int t0 = E (p)->weaponinst.ofs ();
	int t1 = E (p)->weaponinst2.ofs ();
	float t92 = qc::DW_PackWeaponVariants (p);
	bi::bprint (bi::sprintf (qstr::dwweapons_given_main_g_var_g,
	                         E (p)->weapon,
	                         E (t0)->wi_dwvar,
	                         E (p)->weapon2,
	                         E (t1)->wi_dwvar,
	                         E (p)->holsterweapon0,
	                         E (inst)->wi_dwvar,
	                         t92));
}

// dwell/dw_test.qc:224
void DW_WeaponsTest_Hold (Ent g_, glm::vec3 at)
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_WeaponsTest_Hold);
	bi::setorigin (g_, at - glm::vec3 (0.0f, 0.0f, 8.0f));
	g_.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	g_.set (&qfields::movetype, qk::MOVETYPE_NONE);
	// (frozen: no animation, no pain's steps off the line)
	g_.set (&qfields::think, game::Fn (fnum::SUB_Null));
	g_.set (&qfields::th_pain, game::Fn (fnum::SUB_NullPain));
	g_.set (&qfields::nextthink, G->time + 5.0f);
	g_.set (&qfields::health, 1000.0f);
}

// dwell/dw_test.qc:237
void DW_WeaponsTest_Place (Ent p, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_WeaponsTest_Place);
	glm::vec3 src, dir;
	{
		const SelfScope selfScope (p);
		src = (E (G->self)->muzzlepos * float (xHand != qk::cVR_OffHand)) +
		      (E (G->self)->offmuzzlepos * float (xHand == qk::cVR_OffHand));
		dir = qc::VRGetWeaponFireRotFwd (game::self (), xHand);
	}
	qc::DW_WeaponsTest_Hold (G->dw_wt_a, src + (dir * 64.0f));
	qc::DW_WeaponsTest_Hold (G->dw_wt_b, src + (dir * 128.0f));
}

// dwell/dw_test.qc:249
void DW_WeaponsTest_Shoot (Ent p, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_WeaponsTest_Shoot);
	float fired;
	{
		const SelfScope selfScope (p);
		G->dw_wt_b.set (&qfields::health, 1000.0f);
		G->dw_wt_a.set (&qfields::health, 1000.0f);
		int t0 = QCPP_ADDRESS (G->self, fld::attack_finished, 833545);
		fired = qc::DW_FireVariant (xHand, t0);
	}
	bi::sprintf (qstr::hand_g_s_variant_g_fired, xHand, E (qc::VRGetEntWeaponInst (p, xHand))->wi_dwvar);
	qc::VR_Test_Check (fired, Str (QI (F (OFS_RETURN))));
}

// dwell/dw_test.qc:260
void DW_WeaponsTest_SwapHolster (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_WeaponsTest_SwapHolster);
	int keep = E (p)->weaponinst.ofs ();
	float w = E (p)->weapon;
	p.set (&qfields::weaponinst, E (p)->holsterweaponinst0);
	p.set (&qfields::weapon, E (p)->holsterweapon0);
	p.set (&qfields::holsterweaponinst0, Ent (keep));
	p.set (&qfields::holsterweapon0, w);
	qc::VRSetEntWeaponClip (p, qk::cVR_MainHand, 1.0f);
}

// dwell/dw_test.qc:272
void DW_WeaponsTest_Targets (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_WeaponsTest_Targets);
	if (G->dw_wt_a)
	{
		bi::remove (G->dw_wt_a);
	}
	if (G->dw_wt_b)
	{
		bi::remove (G->dw_wt_b);
	}
	bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (p)->angles.y);
	G->dw_wt_a = qc::VR_Test_Spawn (G->world,
	                                0.0f,
	                                (E (p)->origin + (G->v_forward * 200.0f)) + glm::vec3 (0.0f, 0.0f, 64.0f),
	                                E (p)->angles.y + 180.0f);
	G->dw_wt_b = qc::VR_Test_Spawn (G->world,
	                                0.0f,
	                                (E (p)->origin + (G->v_forward * 260.0f)) + glm::vec3 (0.0f, 0.0f, 64.0f),
	                                E (p)->angles.y + 180.0f);
}

// dwell/dw_test.qc:283
void DW_WeaponsTest_Think ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_WeaponsTest_Think);
	float before, fired;
	int t0;
	int p = E (G->self)->owner.ofs ();
	game::self ().set (&qfields::nextthink, G->time);
	G->dw_wt_frames = G->dw_wt_frames + 1.0f;
	if (G->dw_wt_frames > 400.0f)
	{
		qc::VR_Test_Check (0.0f, qstr::timed_out);
		qc::VR_Test_Verdict ();
		bi::remove (G->self);
		return;
	}
	// (their monster start: a frame or two)
	if (!E (G->dw_wt_a)->takedamage || !E (G->dw_wt_b)->takedamage)
	{
		return;
	}
	float da = 1000.0f - E (G->dw_wt_a)->health;
	float db = 1000.0f - E (G->dw_wt_b)->health;
	switch (qcpp_case (G->dw_wt_step))
	{
		case 0:
			qc::DW_WeaponsTest_SwapHolster (Ent (p));
			{
				const SelfScope selfScope {Ent (p)};
				before = G->dw_variant_shots;
				t0 = QCPP_ADDRESS (G->self, fld::attack_finished, 833645);
				fired = qc::DW_FireVariant (qk::cVR_MainHand, t0);
			}
			t0 = QI ((!fired) && (G->dw_variant_shots == before));
			bi::sprintf (qstr::the_holstered_shotgun_the_retired_rifle, E (E (p)->weaponinst)->wi_dwvar);
			qc::VR_Test_Check (QF (t0), Str (QI (F (OFS_RETURN))));
			qc::DW_WeaponsTest_SwapHolster (Ent (p));
			qc::DW_WeaponsTest_Place (Ent (p), qk::cVR_MainHand);
			break;
		case 1:
			qc::DW_WeaponsTest_Shoot (Ent (p), qk::cVR_MainHand);
			break;
		case 2:
			t0 = QI ((da >= 2.0f) && (da <= 50.0f) && (db <= 50.0f));
			bi::sprintf (qstr::the_rotary_shotgun_pellets_of_2, da, db);
			qc::VR_Test_Check (QF (t0), Str (QI (F (OFS_RETURN))));
			qc::DW_WeaponsTest_Targets (Ent (p));
			break;
		case 3:
			qc::VRSetEntWeaponClip (Ent (p), qk::cVR_OffHand, 6.0f);
			qc::DW_WeaponsTest_Place (Ent (p), qk::cVR_OffHand);
			break;
		case 4:
			qc::DW_WeaponsTest_Shoot (Ent (p), qk::cVR_OffHand);
			break;
		default:
			t0 = QI ((da >= 150.0f) && (da <= 188.0f) && (db >= 150.0f) && (db <= 188.0f));
			bi::sprintf (qstr::the_crystal_lance_150_to_each, da, db);
			qc::VR_Test_Check (QF (t0), Str (QI (F (OFS_RETURN))));
			qc::VR_Test_Verdict ();
			bi::remove (G->dw_wt_a);
			bi::remove (G->dw_wt_b);
			bi::remove (G->self);
			return;
			break;
	}
	G->dw_wt_step = G->dw_wt_step + 1.0f;
}

// dwell/dw_test.qc:339
void DW_GruntTest_Think ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_GruntTest_Think);
	float t1, d1, t2, d2, t0;
	game::self ().set (&qfields::nextthink, G->time + 0.0500000007f);
	int t1_87953 = QCPP_ADDRESS (G->self, fld::cnt, 833735);
	QCPP_STOREP (t1_87953, QI (E (G->self)->cnt + 1.0f));
	if (E (G->self)->cnt < 4.0f)
	{
		return;
	}
	float k = 0.0f;
	while (frame.turn () && (k < 2.0f))
	{
		int g_ = game::at (G->dw_gt_g, k);
		int pr = E (g_)->vr_ag_prop.ofs ();
		int inst = E (pr)->weaponinst.ofs ();
		float before = G->dw_variant_shots;
		float clip = E (inst)->wi_clip;
		{
			const SelfScope selfScope {Ent (g_)};
			Ent (g_).set (&qfields::enemy, Ent (game::at (G->dw_gt_t, k)));
			Ent (pr).set (&qfields::vr_ag_hk, 0.0f);
			qc::VR_AG_ShootProp (Ent (pr));
		}
		t0 = G->dw_variant_shots == (before + 1.0f);
		if (QI (t0))
		{
			t1_87953 = QI (E (inst)->wi_clip);
			t1_87953 = QI (QF (t1_87953) == (clip - (k != 0.0f ? 6.0f : 1.0f)));
		}
		t0 = t0 && QF (t1_87953);
		t1_87953 = QI (G->dw_variant_shots - before);
		bi::sprintf (qstr::s_dwell_s_shot_fired_g, E (pr)->netname.bits (), t1_87953, clip, E (inst)->wi_clip);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		bi::remove (Ent (QI (F (g::dw_gt_t + game::arrayIndex (k, 2)))));
		k = k + 1.0f;
	}
	int p = E (G->self)->owner.ofs ();
	{
		const SelfScope selfScope2 {Ent (p)};
		Ent (p).set (&qfields::dw_haste_finished, G->time + 5.0f);
		qc::DW_PowerupFrame (game::self ());
		t1 = E (p)->vr_ad_tint;
		d1 = E (p)->vr_ad_tintden;
		Ent (p).set (&qfields::dw_berserk_finished, G->time + 5.0f);
		qc::DW_PowerupFrame (game::self ());
		t2 = E (p)->vr_ad_tint;
		d2 = E (p)->vr_ad_tintden;
		t0 = G->time - 1.0f;
		Ent (p).set (&qfields::dw_berserk_finished, t0);
		Ent (p).set (&qfields::dw_haste_finished, t0);
		qc::DW_PowerupFrame (game::self ());
		qc::DW_PowerupFrame (game::self ());
	}
	t0 = (t1 == 16776960.0f) && (d1 == 10.0f);
	bi::sprintf (qstr::haste_tints_yellow_g_g, t1, d1);
	qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
	t1_87953 = QI (d2 == 20.0f);
	t0 = (t2 == 16744448.0f) && QF (t1_87953);
	bi::sprintf (qstr::haste_and_berserk_tint_orange_g, t2, d2);
	qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
	t0 = !E (p)->vr_ad_tintden;
	if (QI (t0))
	{
		t1_87953 = QI (!E (p)->vr_dw_tinted);
	}
	t0 = t0 && QF (t1_87953);
	bi::sprintf (qstr::both_ended_no_tint_g, E (p)->vr_ad_tintden);
	qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
	qc::VR_Test_Verdict ();
	bi::remove (G->self);
}

// dwell/dw_test.qc:382
void DW_GruntTest (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_GruntTest);
	qc::VR_Test_BeginFlags (qstr::dwgrunt, qk::VR_TEST_LOUD);
	int t1 = QCPP_ADDRESS (p, fld::flags, 833855);
	QCPP_STOREP (t1, QI ((float)((int)(float)((int)E (p)->flags | (int)qk::FL_GODMODE) | (int)qk::FL_NOTARGET)));
	G->vr_agt_player = p;
	float k = 0.0f;
	while (frame.turn () && (k < 2.0f))
	{
		float wid = k != 0.0f ? WID_LIGHTNING : WID_SUPER_SHOTGUN;
		bi::makevectors (E (p)->angles);
		int g_ = qc::VR_AGT_Spawn (-1.0f, 220.0f + (140.0f * k)).ofs ();
		int inst = qc::WeaponInst_New (0.0f).ofs ();
		Ent (inst).set (&qfields::wi_dwvar, qc::DW_VariantFor (wid));
		float t0 = QF (QCPP_ADDRESS (inst, fld::wi_clip, 833882));
		QCPP_STOREP (QI (t0), I (672));
		qc::VR_AG_Arm (Ent (g_), wid, 0.0f, Ent (inst));
		int pr = E (g_)->vr_ag_prop.ofs ();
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
		I (OFS_RETURN) = qc::DW_VariantName (qc::DW_VariantFor (wid)).id ();
		bi::sprintf (qstr::s_armed_its_record_and_variant, F (OFS_RETURN), E (inst)->wi_dwvar);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		t0 = E (pr)->netname.bits ();
		t0 = QCPP_SEQ (QI (t0), qc::DW_VariantName (E (inst)->wi_dwvar));
		bi::sprintf (qstr::named_s, E (pr)->netname.bits ());
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		bi::makevectors (E (g_)->angles);
		game::ref (G->dw_gt_g, k) = g_;
		I (OFS_RETURN) = qc::VR_Test_Spawn (G->world,
		                                    0.0f,
		                                    (E (g_)->origin + (G->v_forward * 128.0f)) + glm::vec3 (0.0f, 0.0f, 8.0f),
		                                    E (g_)->angles.y + 180.0f)
		                     .ofs ();
		game::ref (G->dw_gt_t, k) = QI (F (OFS_RETURN));
		int t90 = game::at (G->dw_gt_t, k);
		qc::DW_WeaponsTest_Hold (Ent (t90), E (game::at (G->dw_gt_t, k))->origin);
		k = k + 1.0f;
	}
	int t = bi::spawn ().ofs ();
	Ent (t).set (&qfields::classname, qstr::dw_grunttest);
	Ent (t).set (&qfields::owner, p);
	Ent (t).set (&qfields::think, game::Fn (fnum::DW_GruntTest_Think));
	Ent (t).set (&qfields::nextthink, G->time);
}

// dwell/dw_test.qc:419
void DW_ModelsTest_Think (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_ModelsTest_Think);
	int p = self->owner.ofs ();
	G->dw_mt_frames = G->dw_mt_frames + 1.0f;
	if (G->dw_mt_frames < 3.0f)
	{
		self.set (&qfields::nextthink, G->time);
		return;
	}
	float data = qc::DW_Data ();
	qc::VR_Test_BeginFlags (qstr::dwmodels, qk::VR_TEST_LOUD);
	qc::VR_Test_Check (data, qstr::dwell_s_data_found_its_folder);
	// (vr_dw_rotary_gauntlet)
	int rotary = qc::DW_RotaryGauntlet () != 0.0f ? qstr::progs_dw_rotary_mdl_vr.id () : qstr::progs_dw_shot3_mdl_vr.id ();
	float t0 = E (p)->weaponmodel.bits ();
	int ternary_77503 = data != 0.0f ? rotary : qc::WeaponIdToModel (WID_SUPER_SHOTGUN, 0.0f).id ();
	t0 = QCPP_SEQ (QI (t0), ternary_77503);
	bi::sprintf (qstr::the_rotary_shotgun_drawn_as_itself, E (p)->weaponmodel.bits ());
	qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
	// (vr_dw_lance_pole)
	int lance = qc::DW_LancePole () != 0.0f ? qstr::progs_dw_lance_mdl_vr.id () : qstr::progs_dw_rail_mdl_vr.id ();
	t0 = E (p)->weaponmodel2.bits ();
	int ternary_77506 = data != 0.0f ? lance : qc::WeaponIdToModel (WID_LIGHTNING, 0.0f).id ();
	t0 = QCPP_SEQ (QI (t0), ternary_77506);
	bi::sprintf (qstr::the_crystal_lance_drawn_as_itself, E (p)->weaponmodel2.bits ());
	qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
	// VR_Test_Check(p.holsterweaponmodel0 == WeaponIdToModel(WID_SHOTGUN, 0),
	t0 = E (p)->holsterweaponmodel0.bits ();
	t0 = QCPP_SEQ (QI (t0), qc::WeaponIdToModel (4.0f, 0.0f));
	bi::sprintf (qstr::the_holstered_shotgun_the_retired_rifle_2, E (p)->holsterweaponmodel0.bits ());
	qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
	// VR_Test_Check(AD_WeaponModel(WID_SUPER_SHOTGUN, 0, world) == WeaponIdToModel(WID_SUPER_SHOTGUN, 0),
	I (OFS_RETURN) = qc::AD_WeaponModel (5.0f, 0.0f, G->world).id ();
	t0 = F (OFS_RETURN);
	qc::VR_Test_Check (float (QCPP_SEQ (QI (t0), qc::WeaponIdToModel (5.0f, 0.0f))), qstr::a_plain_super_shotgun_drawn_as);
	int widow = qc::WeaponInst_New (qc::WeaponIdToBaseClipSize (WID_SUPER_SHOTGUN)).ofs ();
	Ent (widow).set (&qfields::wi_adup, qk::ad_IT_UPGRADE_SSG);
	if (G->vr_ad_data != 0.0f)
	{
		F (OFS_RETURN) = qc::AD_WeaponUpgraded (G->world, Ent (widow), qk::ad_IT_UPGRADE_SSG);
	}
	float adOn = G->vr_ad_data && F (OFS_RETURN);
	t0 = !adOn || QCPP_SEQ (qc::AD_WeaponModel (WID_SUPER_SHOTGUN, 0.0f, Ent (widow)), qstr::progs_v_shot3_mdl_vr);
	I (OFS_RETURN) = qc::AD_WeaponModel (WID_SUPER_SHOTGUN, 0.0f, Ent (widow)).id ();
	bi::sprintf (qstr::ad_s_widowmaker_still_its_own, F (OFS_RETURN));
	qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
	bi::remove (Ent (widow));
	qc::VR_Test_Verdict ();
	bi::remove (self);
}

// dwell/dw_test.qc:451
void DW_ModelsTest (Ent p, float xRequest)
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_ModelsTest);
	if (xRequest == 205.0f)
	{
		qc::DW_WeaponsTest_Give (p);
		p.set (&qfields::weaponmodel, qc::WeaponIdToModel (WID_SUPER_SHOTGUN, 0.0f));
		p.set (&qfields::weaponmodel2, qc::WeaponIdToModel (WID_LIGHTNING, 0.0f));
		G->dw_mt_frames = 0.0f;
		int t = bi::spawn ().ofs ();
		Ent (t).set (&qfields::classname, qstr::dw_modelstest);
		Ent (t).set (&qfields::owner, p);
		Ent (t).set (&qfields::think, game::Fn (fnum::DW_ModelsTest_Think));
		Ent (t).set (&qfields::nextthink, G->time);
		return;
	}
	float wid = xRequest == 206.0f ? WID_SUPER_SHOTGUN : WID_LIGHTNING;
	{
		const SelfScope selfScope (p);
		qc::VR_WeaponUtil_EntAddWeapon (p, wid);
		qc::VRGiveEntWeapon (p, qk::cVR_MainHand, wid, 0.0f, qc::WeaponIdToBaseClipSize (wid));
		float t0 = E (p)->weaponinst.bits ();
		float t91 = qc::DW_VariantFor (wid);
		Ent (QI (t0)).set (&qfields::wi_dwvar, t91);
		qc::VR_Scene_HoldGiven (p, qk::cVR_MainHand);
		// (as a hand's draw sets it: swapped for Dwell's by AD_SyncWeaponModels)
		p.set (&qfields::weaponmodel, qc::WeaponIdToModel (wid, 0.0f));
		p.set (&qfields::ammo_shells, 100.0f);
		p.set (&qfields::ammo_cells, 100.0f);
		qc::W_SetCurrentAmmoFor (game::self (), qk::cVR_MainHand);
	}
	bi::bprint (bi::sprintf (qstr::dwmodels_s_in_the_main_hand, qc::DW_VariantName (qc::DW_VariantFor (wid)).bits ()));
	// (Without Dwell's data the gun stays the game's own, and every check of the Lance after this fails as if the Lance were at
	// fault: say so)
	if (!qc::DW_Data ())
	{
		bi::bprint (Str::engine (
		    "dwmodels: FAIL Dwell's data isn't here (dwellv2p2 in the game's folder): this is the game's own gun\n"));
	}
}

// dwell/dw_test.qc:491
void DW_RifleGoneTest (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_RifleGoneTest);
	qc::VR_Test_BeginFlags (qstr::dwrifle, qk::VR_TEST_LOUD);
	float picks = 0.0f;
	float shotguns = 0.0f;
	float undecodable = 0.0f;
	float n = 0.0f;
	while (frame.turn () && (n < 4000.0f))
	{
		float c = qc::VR_AG_PickWeapon ();
		if (c <= 0.0f)
		{
		}
		else
		{
			picks = picks + 1.0f;
			if (!QI (qc::VR_AG_Decode (c)))
			{
				undecodable = undecodable + 1.0f;
			}
			else if (G->vr_ag_dec_wid == WID_SHOTGUN)
			{
				shotguns = shotguns + 1.0f;
			}
		}
		n = n + 1.0f;
	}
	float t1 = undecodable == 0.0f;
	float t0 = (picks > 0.0f) && t1;
	bi::sprintf (qstr::the_pool_g_weapons_in_4000, picks, shotguns, undecodable);
	qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
	G->vr_agt_player = p;
	float armed = 0.0f;
	float dwell = 0.0f;
	float rifle = 0.0f;
	n = 0.0f;
	while (frame.turn () && (n < 48.0f))
	{
		int g_ = qc::VR_AGT_Spawn (0.0f, 200.0f).ofs ();
		float h = 0.0f;
		while (frame.turn () && (h < 2.0f))
		{
			int pr = h != 0.0f ? E (g_)->vr_ag_prop2.ofs () : E (g_)->vr_ag_prop.ofs ();
			if (!pr)
			{
			}
			else
			{
				armed = armed + 1.0f;
				t0 = E (pr)->weaponinst.bits ();
				if (QI (t0))
				{
					t1 = E (E (pr)->weaponinst)->wi_dwvar;
				}
				if (t0 && t1)
				{
					dwell = dwell + 1.0f;
				}
				t0 = QCPP_SEQ (E (pr)->netname, qstr::rifle);
				if (!QI (t0))
				{
					t1 = bi::strstrofs (E (pr)->model, qstr::dw_rifle, 0.0f) >= 0.0f;
				}
				if (t0 || t1)
				{
					rifle = rifle + 1.0f;
				}
			}
			h = h + 1.0f;
		}
		qc::VR_AGT_Remove (Ent (g_));
		n = n + 1.0f;
	}
	t0 = (armed > 0.0f) && (dwell == 0.0f) && float (rifle == 0.0f);
	bi::sprintf (qstr::n48_armed_from_the_pool_g, armed, dwell, rifle);
	qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
	// VR_Test_Check(DW_VariantFor(WID_SHOTGUN) == 0 && DW_VRModelOf(WID_SHOTGUN) == "",
	t0 = qc::DW_VariantFor (4.0f) == 0.0f && QCPP_SEQ (qc::DW_VRModelOf (4.0f), qstr::empty);
	t1 = qc::DW_VariantFor (WID_SHOTGUN);
	I (OFS_RETURN) = qc::DW_VRModelOf (WID_SHOTGUN).id ();
	bi::sprintf (qstr::a_shotgun_has_no_dwell_variant, t1, F (OFS_RETURN));
	qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
	int inst = qc::WeaponInst_New (0.0f).ofs ();
	// (an older save's Rifle record)
	Ent (inst).set (&qfields::wi_dwvar, 3.0f);
	// VR_Test_Check(DW_WeaponModel(WID_SHOTGUN, inst) == "" && VR_AG_NameOf(WID_SHOTGUN, 0, inst) == WeaponNameOf(WID_SHOTGUN, 0),
	t0 = QCPP_SEQ (qc::DW_WeaponModel (4.0f, Ent (inst)), qstr::empty);
	if (QI (t0))
	{
		t1 = qc::VR_AG_NameOf (4.0f, 0.0f, Ent (inst)).bits ();
		t1 = QCPP_SEQ (QI (t1), qc::WeaponNameOf (4.0f, 0.0f));
	}
	t0 = t0 && t1;
	I (OFS_RETURN) = qc::VR_AG_NameOf (WID_SHOTGUN, 0.0f, Ent (inst)).id ();
	bi::sprintf (qstr::an_older_save_s_rifle_record, F (OFS_RETURN));
	qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
	bi::remove (Ent (inst));
	qc::VR_Test_Verdict ();
}

// dwell/dw_test.qc:537
Ent DW_PickupTest_Make (Ent p, Str xClass, game::Fn xSpawn)
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_PickupTest_Make);
	int os = G->self.ofs ();
	bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (p)->angles.y);
	G->self = Ent (bi::spawn ().ofs ());
	game::self ().set (&qfields::classname, xClass);
	bi::setorigin (G->self, (E (p)->origin + (G->v_forward * 64.0f)) + glm::vec3 (0.0f, 0.0f, 16.0f));
	G->vr_grab_made = G->world;
	QCALLD (xSpawn);
	int e = G->self.ofs ();
	G->self = Ent (os);
	return Ent (e);
}

// dwell/dw_test.qc:551
void DW_PickupTest (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_PickupTest);
	qc::VR_Test_BeginFlags (qstr::dwpickup, qk::VR_TEST_LOUD);
	int os = G->self.ofs ();
	G->self = p;
	// VRGiveEntWeapon(p, cVR_MainHand, WID_FIST, 0, 0);
	qc::VRGiveEntWeapon (p, qk::cVR_MainHand, 0.0f, 0.0f, 0.0f);
	// VRGiveEntWeapon(p, cVR_OffHand, WID_FIST, 0, 0);
	qc::VRGiveEntWeapon (p, qk::cVR_OffHand, 0.0f, 0.0f, 0.0f);
	G->self = Ent (os);
	float touching = E (p)->touchinghand;
	// (the body's touch: the first free hand)
	p.set (&qfields::touchinghand, qk::cVR_FakeHand);
	int pk = qc::DW_PickupTest_Make (p, qstr::weapon_quad_shotgun, game::Fn (fnum::dw_weapon_quad_shotgun)).ofs ();
	G->self = Ent (pk);
	G->other = p;
	qc::weapon_touch ();
	G->self = Ent (os);
	// VR_Test_Check(pk.model == "" && p.weapon == WID_SUPER_SHOTGUN && p.weaponinst.wi_dwvar == DW_VAR_ROTARY,
	int t0 = QI (QCPP_SEQ (E (pk)->model, qstr::empty) && (E (p)->weapon == 5.0f) &&
	             (E (E (p)->weaponinst)->wi_dwvar == qk::DW_VAR_ROTARY));
	bi::sprintf (qstr::the_map_s_rotary_shotgun_taken,
	             E (p)->weapon,
	             E (QI (E (p)->weaponinst.bits ()))->wi_dwvar,
	             QCPP_SEQ (E (pk)->model, qstr::empty) ? qstr::gone.id () : qstr::still_there.id ());
	qc::VR_Test_Check (QF (t0), Str (QI (F (OFS_RETURN))));
	pk = qc::DW_PickupTest_Make (p, qstr::weapon_railgun, game::Fn (fnum::dw_weapon_railgun)).ofs ();
	G->self = Ent (pk);
	G->other = p;
	qc::weapon_touch ();
	G->self = Ent (os);
	// VR_Test_Check(pk.model == "" && p.weapon2 == WID_LIGHTNING && p.weaponinst2.wi_dwvar == DW_VAR_LANCE,
	t0 = QI (QCPP_SEQ (E (pk)->model, qstr::empty) && (E (p)->weapon2 == 11.0f) &&
	         (E (E (p)->weaponinst2)->wi_dwvar == qk::DW_VAR_LANCE));
	float t1 = E (p)->weaponinst2.bits ();
	bi::sprintf (qstr::the_map_s_crystal_lance_taken, E (p)->weapon2, E (QI (t1))->wi_dwvar);
	qc::VR_Test_Check (QF (t0), Str (QI (F (OFS_RETURN))));
	p.set (&qfields::touchinghand, touching);
	float k = 0.0f;
	while (frame.turn () && (k < 2.0f))
	{
		float wid = k == 0.0f ? WID_SUPER_SHOTGUN : WID_LIGHTNING;
		float vr = k == 0.0f ? qk::DW_VAR_ROTARY : qk::DW_VAR_LANCE;
		qc::DW_PickupTest_Make (p,
		                        qstr::toolgun,
		                        game::Fn (k == 0.0f ? game::Fn (fnum::toolgun_dw_rotary).num ()
		                                            : game::Fn (fnum::toolgun_dw_lance).num ()));
		int w = G->vr_grab_made.ofs ();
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
			t1 = E (w)->model.bits ();
			t1 = QCPP_SEQ (QI (t1), qc::DW_VRModelOf (wid));
		}
		t0 = QI (QF (t0) && t1);
		I (OFS_RETURN) = qc::DW_VariantName (vr).id ();
		bi::sprintf (qstr::the_toolgun_s_s_laid_as,
		             F (OFS_RETURN),
		             E (w)->classname.bits (),
		             E (w)->weapon,
		             E (E (w)->weaponinst)->wi_dwvar,
		             E (w)->model.bits ());
		qc::VR_Test_Check (QF (t0), Str (QI (F (OFS_RETURN))));
		t1 = w != G->world.ofs ();
		if ((k == 0.0f) && t1)
		{
			// VR_Test_Check(w.weaponinst.wi_clip == VR_ClipSizeOf(WID_SUPER_SHOTGUN, w.weaponinst),
			t0 = QI (E (E (w)->weaponinst)->wi_clip);
			t0 = QI (QF (t0) == qc::VR_ClipSizeOf (game::self (), 5.0f, E (w)->weaponinst));
			t1 = E (w)->weaponinst.bits ();
			bi::sprintf (qstr::the_toolgun_s_rotary_shotgun_comes, E (QI (t1))->wi_clip);
			qc::VR_Test_Check (QF (t0), Str (QI (F (OFS_RETURN))));
		}
		k = k + 1.0f;
	}
	float bits = qc::MG3_BloodyBits ();
	qc::MG3_SetBloodyBits (0.0f);
	k = 0.0f;
	while (frame.turn () && (k < 2.0f))
	{
		qc::DW_PickupTest_Make (p,
		                        qstr::toolgun,
		                        game::Fn (k == 0.0f ? game::Fn (fnum::toolgun_bloody_sg).num ()
		                                            : game::Fn (fnum::toolgun_bloody_ssg).num ()));
		int b = G->vr_grab_made.ofs ();
		float bwid = k == 0.0f ? WID_SHOTGUN : WID_SUPER_SHOTGUN;
		float bit = k == 0.0f ? qk::MG3_BLOODY_SG : qk::MG3_BLOODY_SSG;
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
			t1 = E (b)->model.bits ();
			t1 = QCPP_SEQ (QI (t1), qc::WeaponIdToModel (bwid, 0.0f));
		}
		t0 = QI (QF (t0) && t1);
		bi::sprintf (qstr::the_toolgun_s_s_laid_as_2,
		             E (b)->netname.bits (),
		             E (b)->classname.bits (),
		             E (b)->weapon,
		             E (b)->vr_bloody_bit,
		             E (b)->model.bits ());
		qc::VR_Test_Check (QF (t0), Str (QI (F (OFS_RETURN))));
		if (b == G->world.ofs ())
		{
		}
		else
		{
			float hand = k == 0.0f ? qk::cVR_MainHand : qk::cVR_OffHand;
			G->self = p;
			// VRGiveEntWeapon(p, hand, WID_FIST, 0, 0);
			qc::VRGiveEntWeapon (p, hand, 0.0f, 0.0f, 0.0f);
			G->self = Ent (os);
			float shells = E (p)->ammo_shells;
			int wp = QI (QF (qc::VRGetEntWeaponPtr (p.ofs (), hand)));
			int fp = QI (QF (qc::VRGetEntWeaponFlagsPtr (p.ofs (), hand)));
			qc::wpnthrow_handtouch_impl (hand, b, p.ofs (), wp, fp);
			G->self = Ent (os);
			t1 = hand != qk::cVR_OffHand;
			float t5 = E (p)->weapon2 * (hand == qk::cVR_OffHand);
			float t4 = (((E (p)->weapon * t1) + t5) == bwid) && (float)((int)qc::MG3_BloodyBits () & (int)bit) &&
			           (E (p)->ammo_shells > shells);
			float t9 = (E (p)->weapon * (hand != qk::cVR_OffHand)) + (E (p)->weapon2 * (hand == qk::cVR_OffHand));
			F (OFS_RETURN) = qc::MG3_BloodyBits ();
			bi::sprintf (qstr::taken_the_hand_holds_g_bloody, t9, F (OFS_RETURN), shells, E (p)->ammo_shells);
			qc::VR_Test_Check (t4, Str (QI (F (OFS_RETURN))));
		}
		k = k + 1.0f;
	}
	qc::MG3_SetBloodyBits (bits);
	qc::VR_Test_Verdict ();
}

// dwell/dw_test.qc:624
Ent DW_GateTest_Find (Str xField, Str xValue, Str xClass)
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_GateTest_Find);
	int e, ternary;
	e = G->world.ofs ();
s834624:
	frame.loop ();
	e = bi::find (Ent (e), fld::classname, xClass).ofs ();
	if (QI (F (OFS_RETURN)))
	{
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
	return G->world;
}

// dwell/dw_test.qc:634
void DW_GateTest_Think ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_GateTest_Think);
	int p = E (G->self)->owner.ofs ();
	int w1 = qc::DW_GateTest_Find (qstr::targetname, qstr::ep1_fakewall, qstr::func_wall).ofs ();
	int w2 = qc::DW_GateTest_Find (qstr::targetname, qstr::ep2_fakewall, qstr::func_wall).ofs ();
	float open = QF (w1) && QF (w2) && (E (w1)->solid == qk::SOLID_NOT) && (E (w2)->solid == qk::SOLID_NOT) &&
	             !E (w1)->modelindex && !E (w2)->modelindex && QCPP_ENOT (E (w1)->cu_buddy) &&
	             QCPP_ENOT (E (w2)->cu_buddy);
	if ((!open) && (G->time < G->dw_gt_until))
	{
		game::self ().set (&qfields::nextthink, G->time + 0.100000001f);
		return;
	}
	bi::sprintf (qstr::the_corridors_walls_toggled_away_solid, E (w1)->solid, E (w2)->solid);
	qc::VR_Test_Check (open, Str (QI (F (OFS_RETURN))));
	float k = 1.0f;
	while (frame.turn () && (k <= 2.0f))
	{
		int dest = k == 1.0f ? qstr::ep1_tunneltele.id () : qstr::ep2_tunneltele.id ();
		int t = qc::DW_GateTest_Find (qstr::target, Str (dest), qstr::trigger_teleport).ofs ();
		int sheet = qc::DW_GateTest_Find (qstr::targetname,
		                                  Str (k == 1.0f ? qstr::ep1_portal.id () : qstr::ep2_portal.id ()),
		                                  qstr::func_fade)
		                .ofs ();
		int d = bi::find (G->world, fld::targetname, Str (dest)).ofs ();
		if (QCPP_ENOT (t) || QCPP_ENOT (sheet) || QCPP_ENOT (d))
		{
			bi::sprintf (qstr::episode_g_s_teleporter_portal_sheet, k);
			qc::VR_Test_Check (0.0f, Str (QI (F (OFS_RETURN))));
		}
		else
		{
			glm::vec3 mid = (E (t)->absmin + E (t)->absmax) * 0.5f;
			glm::vec3 from = (E (sheet)->absmin + E (sheet)->absmax) * 0.5f;
			// (standing height: the hull's bottom on the floor)
			mid.z = (E (t)->absmin.z + 24.0f) + 2.0f;
			from.z = mid.z;
			bi::tracebox (from, qk::VEC_HULL_MIN, qk::VEC_HULL_MAX, mid, 0.0f, Ent (p));
			float t0 = (G->trace_fraction >= 1.0f) || (G->trace_ent.ofs () == t);
			bi::sprintf (qstr::episode_g_walkable_from_the_portal,
			             k,
			             from,
			             mid,
			             G->trace_endpos,
			             E (G->trace_ent)->classname.bits (),
			             E (E (G->trace_ent)->owner)->classname.bits ());
			qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
			t0 = !(float)((int)E (t)->cu_customflags & (int)qk::cu_CFL_LOCKED);
			bi::sprintf (qstr::episode_g_s_teleporter_unlocked, k);
			qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
			bi::setorigin (Ent (p), mid);
			Ent (p).set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
			{
				const SelfScope selfScope {Ent (t)};
				G->other = Ent (p);
				QCALLD (E (t)->touch);
			}
			t0 = qbi::vlen (E (p)->origin - E (d)->origin) < 64.0f;
			bi::sprintf (qstr::episode_g_s_teleporter_took_the, k, E (d)->origin, E (p)->origin);
			qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		}
		k = k + 1.0f;
	}
	qc::VR_Test_Verdict ();
	bi::remove (G->self);
}

// dwell/dw_test.qc:681
void DW_GateTest (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_GateTest);
	qc::VR_Test_BeginFlags (qstr::dwgate, qk::VR_TEST_LOUD);
	int r1 = qc::DW_GateTest_Find (qstr::targetname, qstr::rune1_set, qstr::trigger_relay).ofs ();
	int r2 = qc::DW_GateTest_Find (qstr::targetname, qstr::rune2_set, qstr::trigger_relay).ofs ();
	qc::VR_Test_Check (float (QF (r1) && QF (r2) && !(float)((int)E (r1)->cu_customflags & (int)qk::cu_CFL_LOCKED) &&
	                          !(float)((int)E (r2)->cu_customflags & (int)qk::cu_CFL_LOCKED)),
	                   qstr::the_pedestals_relays_unlocked_by_the);
	float k = 1.0f;
	while (frame.turn () && (k <= 2.0f))
	{
		int ped = qc::DW_GateTest_Find (qstr::target,
		                                Str (k == 1.0f ? qstr::rune1_set.id () : qstr::rune2_set.id ()),
		                                qstr::trigger_once)
		              .ofs ();
		float t0 = ped != G->world.ofs ();
		bi::sprintf (qstr::rune_g_s_pedestal_found, k);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		if (!ped)
		{
		}
		else
		{
			const SelfScope selfScope {Ent (ped)};
			G->other = p;
			QCALLD (E (ped)->touch);
		}
		k = k + 1.0f;
	}
	G->dw_gt_until = G->time + 10.0f;
	int t = bi::spawn ().ofs ();
	Ent (t).set (&qfields::classname, qstr::dw_gatetest);
	Ent (t).set (&qfields::owner, p);
	Ent (t).set (&qfields::think, game::Fn (fnum::DW_GateTest_Think));
	Ent (t).set (&qfields::nextthink, G->time + 0.100000001f);
}

// dwell/dw_test.qc:712
void DW_KamiTest_Think (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_KamiTest_Think);
	int p = self->owner.ofs ();
	int k = G->dw_kt_kami.ofs ();
	if (QCPP_SEQ (E (k)->classname, qstr::monster_kamikaze) && (E (k)->takedamage != qk::DAMAGE_NO) &&
	    (G->time < (G->dw_kt_born + 15.0f)))
	{
		QSETV (OFS_RETURN, qc::VR_AI_Origin (self, Ent (p)));
		G->dw_kt_last = qbi::vlen (QV (OFS_RETURN) - E (k)->origin);
		self.set (&qfields::nextthink, G->time + 0.0500000007f);
		return;
	}
	// (dead: its burst follows 0.05 s later, dw_kami_die; the verdict 0.3 s on)
	if (!QI (self->cnt))
	{
		self.set (&qfields::cnt, 1.0f);
		self.set (&qfields::ltime, G->time);
		self.set (&qfields::nextthink, G->time + 0.300000012f);
		return;
	}
	int t0 = QI (self->ltime >= (G->dw_kt_born + 0.5f));
	bi::sprintf (qstr::it_chased_first_burst_2f_s, self->ltime - G->dw_kt_born, G->dw_kt_far);
	qc::VR_Test_Check (QF (t0), Str (QI (F (OFS_RETURN))));
	qc::VR_Test_Check (float (self->ltime < (G->dw_kt_born + 15.0f)), qstr::it_burst_within_15_s);
	t0 = QI (G->dw_kt_last < 100.0f);
	bi::sprintf (qstr::it_burst_near_the_player_0f, G->dw_kt_last);
	qc::VR_Test_Check (QF (t0), Str (QI (F (OFS_RETURN))));
	t0 = QI (G->dw_boom_count > G->dw_kt_booms);
	bi::sprintf (qstr::its_explosion_drawn_g_explosions, G->dw_boom_count - G->dw_kt_booms);
	qc::VR_Test_Check (QF (t0), Str (QI (F (OFS_RETURN))));
	qc::VR_Test_Verdict ();
	bi::remove (self);
}

// dwell/dw_test.qc:739
void DW_KamiTest (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_KamiTest);
	glm::vec3 v0;
	qc::VR_Test_BeginFlags (qstr::dwkami, qk::VR_TEST_LOUD);
	float best = 0.0f;
	float bestYaw = 0.0f;
	float yaw = 0.0f;
	while (frame.turn () && (yaw < 360.0f))
	{
		v0 = E (p)->origin;
		glm::vec3 v1 = qc::DW_Yaw (yaw) * 600.0f;
		bi::tracebox (E (p)->origin, glm::vec3 (-16.0f, -16.0f, -24.0f), glm::vec3 (16.0f, 16.0f, 24.0f), v0 + v1, 1.0f, p);
		if ((G->trace_fraction * 600.0f) > best)
		{
			best = G->trace_fraction * 600.0f;
			bestYaw = yaw;
		}
		yaw = yaw + 45.0f;
	}
	G->dw_kt_far = qbi::min_ (500.0f, best - 32.0f);
	float t0 = G->dw_kt_far >= 250.0f;
	bi::sprintf (qstr::room_for_the_chase_g_units, best, bestYaw);
	qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
	int os = G->self.ofs ();
	G->self = Ent (bi::spawn ().ofs ());
	v0 = E (p)->origin;
	QSETV (OFS_RETURN, qc::DW_Yaw (bestYaw));
	bi::setorigin (G->self, v0 + (QV (OFS_RETURN) * G->dw_kt_far));
	game::self ().set (&qfields::angles, glm::vec3 (0.0f, 1.0f, 0.0f) * (bestYaw + 180.0f));
	qc::dw_monster_kamikaze ();
	G->dw_kt_kami = G->self;
	G->self = Ent (os);
	G->dw_kt_born = G->time;
	G->dw_kt_booms = G->dw_boom_count;
	G->dw_kt_last = G->dw_kt_far;
	int t = bi::spawn ().ofs ();
	Ent (t).set (&qfields::classname, qstr::dw_kamitest);
	Ent (t).set (&qfields::owner, p);
	Ent (t).set (&qfields::think, game::Fn (fnum::DW_KamiTest_Think));
	// (its start, walkmonster_start's, has given it its damage by then)
	Ent (t).set (&qfields::nextthink, G->time + 0.5f);
}

// dwell/dw_test.qc:772
void DW_StuckTest_Think (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_StuckTest_Think);
	int p = self->owner.ofs ();
	int b = self->enemy.ofs ();
	float inside = ((E (p)->absmin.x < E (b)->absmax.x) && (E (p)->absmax.x > E (b)->absmin.x) &&
	                (E (p)->absmin.y < E (b)->absmax.y) && (E (p)->absmax.y > E (b)->absmin.y) &&
	                (E (p)->absmin.z < E (b)->absmax.z)) &&
	               E (p)->absmax.z > E (b)->absmin.z;
	if (inside && (G->time < G->dw_st_until))
	{
		self.set (&qfields::nextthink, G->time + 0.0500000007f);
		return;
	}
	float t0 = !inside;
	bi::sprintf (qstr::the_player_put_out_of_its, E (p)->origin, E (b)->absmin, E (b)->absmax);
	qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
	bi::tracebox (E (p)->origin, E (p)->mins, E (p)->maxs, E (p)->origin, 0.0f, Ent (p));
	t0 = !G->trace_startsolid;
	bi::sprintf (qstr::he_is_free_there_in_s, E (G->trace_ent)->classname.bits ());
	qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
	t0 = qbi::vlen (E (p)->origin - G->dw_st_from) < 240.0f;
	F (OFS_RETURN) = qbi::vlen (E (p)->origin - G->dw_st_from);
	bi::sprintf (qstr::moved_0f_units_just_outside_it, F (OFS_RETURN));
	qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
	qc::VR_Test_Verdict ();
	bi::remove (self);
}

// dwell/dw_test.qc:791
void DW_StuckTest (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_StuckTest);
	qc::VR_Test_BeginFlags (qstr::dwstuck, qk::VR_TEST_LOUD);
	int b = bi::find (G->world, fld::classname, qstr::monster_d2boss).ofs ();
	qc::VR_Test_Check (float (b != G->world.ofs ()), qstr::the_map_s_sculptor_found);
	if (!b)
	{
		qc::VR_Test_Verdict ();
		return;
	}
	qc::DW_D2_FightBox (Ent (b));
	Ent (b).set (&qfields::think, game::Fn (fnum::dw_d2_think));
	Ent (b).set (&qfields::nextthink, G->time + 0.100000001f);
	G->dw_st_from = E (b)->origin + glm::vec3 (60.0f, 0.0f, 0.0f);
	bi::setorigin (p, G->dw_st_from);
	p.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	G->dw_st_until = G->time + 3.0f;
	int t = bi::spawn ().ofs ();
	Ent (t).set (&qfields::classname, qstr::dw_stucktest);
	Ent (t).set (&qfields::owner, p);
	Ent (t).set (&qfields::enemy, Ent (b));
	Ent (t).set (&qfields::think, game::Fn (fnum::DW_StuckTest_Think));
	Ent (t).set (&qfields::nextthink, G->time + 0.0500000007f);
}

// dwell/dw_test.qc:817
void DW_LanceTest_Think ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_LanceTest_Think);
	float t0;
	int p = E (G->self)->owner.ofs ();
	G->dw_lt_frames = G->dw_lt_frames + 1.0f;
	int os = G->self.ofs ();
	if (G->dw_lt_frames == 3.0f)
	{
		qc::VR_Test_BeginFlags (qstr::dwlance, qk::VR_TEST_LOUD);
		qc::VR_Test_Check (qc::DW_Data (), qstr::dwell_s_data_found_its_folder);
		t0 = QCPP_SEQ (E (p)->weaponmodel, qstr::progs_dw_lance_mdl_vr);
		bi::sprintf (qstr::the_lance_drawn_as_a_lance, E (p)->weaponmodel.bits ());
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		G->self = Ent (p);
		qc::VR_Test_Check (qc::DW_LanceHeld (game::self (), qk::cVR_MainHand), qstr::its_blow_the_crystal_head_s);
		G->self = Ent (os);
		bi::cvar_set (qstr::vr_dw_lance_pole, qstr::n0);
		// (as a hand's draw sets it: swapped by AD_SyncWeaponModels)
		Ent (p).set (&qfields::weaponmodel, qc::WeaponIdToModel (WID_LIGHTNING, 0.0f));
	}
	else if (G->dw_lt_frames == 6.0f)
	{
		t0 = QCPP_SEQ (E (p)->weaponmodel, qstr::progs_dw_rail_mdl_vr);
		bi::sprintf (qstr::vr_dw_lance_pole_0_the, E (p)->weaponmodel.bits ());
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		G->self = Ent (p);
		qc::VR_Test_Check (float (!qc::DW_LanceHeld (game::self (), qk::cVR_MainHand)), qstr::vr_dw_lance_pole_0_the_2);
		G->self = Ent (os);
		bi::cvar_set (qstr::vr_dw_lance_pole, Str (QI (bi::ftos (G->dw_lt_was).bits ())));
		qc::VR_Test_Verdict ();
		bi::remove (G->self);
		return;
	}
	game::self ().set (&qfields::nextthink, G->time);
}

// dwell/dw_test.qc:847
void DW_LanceTest (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_LanceTest);
	G->dw_lt_was = bi::cvar (qstr::vr_dw_lance_pole);
	bi::cvar_set (qstr::vr_dw_lance_pole, qstr::n1);
	qc::DW_ModelsTest (p, 207.0f);
	G->dw_lt_frames = 0.0f;
	int t = bi::spawn ().ofs ();
	Ent (t).set (&qfields::classname, qstr::dw_lancetest);
	Ent (t).set (&qfields::owner, p);
	Ent (t).set (&qfields::think, game::Fn (fnum::DW_LanceTest_Think));
	Ent (t).set (&qfields::nextthink, G->time);
}

// dwell/dw_test.qc:871
void DW_ChargeTest_Place (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_ChargeTest_Place);
	glm::vec3 src, dir;
	{
		const SelfScope selfScope (p);
		// vector src = VRGetMuzzlePos(cVR_MainHand);
		src = (E (G->self)->muzzlepos * 1.0f) + (E (G->self)->offmuzzlepos * 0.0f);
		dir = qc::VRGetWeaponFireRotFwd (game::self (), qk::cVR_MainHand);
	}
	qc::DW_WeaponsTest_Hold (G->dw_ct_a, src + (dir * 64.0f));
}

// dwell/dw_test.qc:881
void DW_ChargeTest_End (Ent self, Ent)
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_ChargeTest_End);
	G->dw_lc_test_press = 0.0f;
	G->dw_lc_test = 0.0f;
	// (a tunable: set by `tune`)
	bi::localcmd (bi::sprintf (qstr::tune_vr_dw_lance_charge_g, G->dw_ct_was));
	bi::cvar_set (qstr::vr_dw_lance_pole, Str (QI (bi::ftos (G->dw_lt_was).bits ())));
	qc::VR_Test_Verdict ();
	bi::remove (G->dw_ct_a);
	bi::remove (self);
}

// dwell/dw_test.qc:891
void DW_ChargeTest_Think ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_ChargeTest_Think);
	float t1 = F (88003); // (read before written on a path: the VM's slot)
	int t0;
	int p = E (G->self)->owner.ofs ();
	game::self ().set (&qfields::nextthink, G->time);
	G->dw_ct_frames = G->dw_ct_frames + 1.0f;
	if (G->dw_ct_frames > 1500.0f)
	{
		bi::sprintf (qstr::timed_out_step_g, G->dw_ct_step);
		qc::VR_Test_Check (0.0f, Str (QI (F (OFS_RETURN))));
		qc::DW_ChargeTest_End (game::self (), Ent (p));
		return;
	}
	// (its monster start: a frame or two)
	if (!QI (E (G->dw_ct_a)->takedamage))
	{
		return;
	}
	float dmg = 1000.0f - E (G->dw_ct_a)->health;
	float shots = G->dw_variant_shots - G->dw_ct_shots;
	if (G->dw_ct_step == 0.0f)
	{
		qc::VR_Test_BeginFlags (qstr::dwcharge, qk::VR_TEST_LOUD);
		{
			const SelfScope selfScope {Ent (p)};
			qc::VR_Test_Check (qc::DW_LanceCharged (game::self (), qk::cVR_MainHand), qstr::the_lance_in_the_main_hand);
		}
		bi::localcmd (qstr::tune_vr_dw_lance_charge_1);
		G->dw_lc_test = 1.0f;
		G->dw_lc_test_press = 0.0f;
		qc::DW_ChargeTest_Place (Ent (p));
		G->dw_ct_cells = E (p)->ammo_cells;
		G->dw_ct_shots = G->dw_variant_shots;
		G->dw_ct_starts = G->dw_lc_starts;
		G->dw_ct_cancels = G->dw_lc_cancels;
		G->dw_ct_fires = G->dw_lc_fires;
		G->dw_ct_step = 1.0f;
		return;
	}
	// (its refire over: it may attack)
	if (G->dw_ct_step == 1.0f)
	{
		if ((G->time < E (p)->attack_finished) || (qbi::cvar_hget (G->cvarh_vr_dw_lance_charge) != 1.0f))
		{
			return;
		}
		G->dw_lc_test_press = 1.0f;
		G->dw_ct_step = 2.0f;
		return;
	}
	if (G->dw_ct_step == 2.0f)
	{
		if (E (p)->dw_lc1 < 0.5f)
		{
			return;
		}
		t0 = QI ((G->dw_lc_starts == (G->dw_ct_starts + 1.0f)) &&
		         (qbi::fabs ((G->time - E (p)->dw_lc_s1) - 0.5f) <= 0.0299999993f));
		bi::sprintf (qstr::charge_time_1_half_charged_3f, G->time - E (p)->dw_lc_s1, G->dw_lc_starts - G->dw_ct_starts);
		qc::VR_Test_Check (QF (t0), Str (QI (F (OFS_RETURN))));
		G->dw_lc_test_press = 0.0f;
		G->dw_ct_step = 3.0f;
		return;
	}
	if (G->dw_ct_step == 3.0f)
	{
		if (E (p)->dw_lc1 > 0.0f)
		{
			return;
		}
		t0 = QI ((G->dw_lc_cancels == (G->dw_ct_cancels + 1.0f)) && (G->dw_lc_fires == G->dw_ct_fires));
		bi::sprintf (qstr::let_go_at_half_charge_a, G->dw_lc_cancels - G->dw_ct_cancels, G->dw_lc_fires - G->dw_ct_fires);
		qc::VR_Test_Check (QF (t0), Str (QI (F (OFS_RETURN))));
		t0 = QI ((dmg == 0.0f) && (shots == 0.0f) && (E (p)->ammo_cells == G->dw_ct_cells));
		bi::sprintf (qstr::let_go_at_half_charge_no, shots, dmg, E (p)->ammo_cells, G->dw_ct_cells);
		qc::VR_Test_Check (QF (t0), Str (QI (F (OFS_RETURN))));
		G->dw_ct_wait = 0.0f;
		G->dw_ct_step = 4.0f;
		return;
	}
	if (G->dw_ct_step == 4.0f)
	{
		G->dw_ct_wait = G->dw_ct_wait + 1.0f;
		if (G->dw_ct_wait < 20.0f)
		{
			return;
		}
		t0 = QI ((dmg == 0.0f) && (shots == 0.0f));
		bi::sprintf (qstr::no_shot_later_g_frames_on, G->dw_ct_wait, shots, dmg);
		qc::VR_Test_Check (QF (t0), Str (QI (F (OFS_RETURN))));
		bi::localcmd (qstr::tune_vr_dw_lance_charge_0);
		qc::DW_ChargeTest_Place (Ent (p));
		G->dw_ct_step = 10.0f;
		return;
	}
	// (the setting taken: the next frame's commands)
	if (G->dw_ct_step == 10.0f)
	{
		if (qbi::cvar_hget (G->cvarh_vr_dw_lance_charge) != 0.5f)
		{
			return;
		}
		G->dw_lc_test_press = 1.0f;
		G->dw_ct_step = 5.0f;
		return;
	}
	if (G->dw_ct_step == 5.0f)
	{
		if (E (p)->dw_lc1 < 1.0f)
		{
			return;
		}
		t0 = QI (qbi::fabs ((G->time - E (p)->dw_lc_s1) - 0.5f) <= 0.0299999993f);
		bi::sprintf (qstr::charge_time_0_5_full_3f, G->time - E (p)->dw_lc_s1);
		qc::VR_Test_Check (QF (t0), Str (QI (F (OFS_RETURN))));
		G->dw_ct_wait = 0.0f;
		G->dw_ct_step = 6.0f;
		return;
	}
	if (G->dw_ct_step == 6.0f)
	{
		G->dw_ct_wait = G->dw_ct_wait + 1.0f;
		if (G->dw_ct_wait < 30.0f)
		{
			return;
		}
		t0 = QI ((dmg == 0.0f) && (shots == 0.0f) && (E (p)->ammo_cells == G->dw_ct_cells) && (E (p)->dw_lc1 >= 1.0f));
		bi::sprintf (qstr::held_charged_30_frames_no_shot, shots, E (p)->ammo_cells, E (p)->dw_lc1);
		qc::VR_Test_Check (QF (t0), Str (QI (F (OFS_RETURN))));
		G->dw_lc_test_press = 0.0f;
		G->dw_ct_wait = 0.0f;
		G->dw_ct_step = 7.0f;
		return;
	}
	if (G->dw_ct_step == 7.0f)
	{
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
		t0 = QI ((shots == 1.0f) && (G->dw_lc_fires == (G->dw_ct_fires + 1.0f)));
		bi::sprintf (qstr::let_go_charged_the_shot_g, shots, G->dw_lc_fires - G->dw_ct_fires);
		qc::VR_Test_Check (QF (t0), Str (QI (F (OFS_RETURN))));
		t0 = QI ((dmg >= 150.0f) && (dmg <= 188.0f) && (E (p)->ammo_cells == (G->dw_ct_cells - 6.0f)));
		bi::sprintf (qstr::let_go_charged_150_to_the, dmg, E (p)->ammo_cells, G->dw_ct_cells);
		qc::VR_Test_Check (QF (t0), Str (QI (F (OFS_RETURN))));
		G->dw_ct_step = 8.0f;
		return;
	}
	// (its refire over)
	if (G->dw_ct_step == 8.0f)
	{
		if (G->time < E (p)->attack_finished)
		{
			return;
		}
		Ent (p).set (&qfields::ammo_cells, 4.0f);
		G->dw_ct_starts = G->dw_lc_starts;
		G->dw_ct_shots = G->dw_variant_shots;
		G->dw_lc_test_press = 1.0f;
		G->dw_ct_wait = 0.0f;
		G->dw_ct_step = 9.0f;
		return;
	}
	if (G->dw_ct_step == 9.0f)
	{
		G->dw_ct_wait = G->dw_ct_wait + 1.0f;
		if (G->dw_ct_wait < 40.0f)
		{
			return;
		}
		t0 = QI ((G->dw_lc_starts == G->dw_ct_starts) && (E (p)->dw_lc1 == 0.0f) && (shots == 0.0f) &&
		         (E (p)->ammo_cells == 4.0f));
		bi::sprintf (qstr::n4_cells_no_charge_begun_g, G->dw_lc_starts - G->dw_ct_starts, shots, E (p)->ammo_cells);
		qc::VR_Test_Check (QF (t0), Str (QI (F (OFS_RETURN))));
		qc::DW_ChargeTest_End (game::self (), Ent (p));
	}
}

// dwell/dw_test.qc:1009
void DW_ChargeTest (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_ChargeTest);
	G->dw_ct_was = qbi::cvar_hget (G->cvarh_vr_dw_lance_charge);
	G->dw_lt_was = bi::cvar (qstr::vr_dw_lance_pole);
	bi::cvar_set (qstr::vr_dw_lance_pole, qstr::n1);
	qc::DW_ModelsTest (p, 207.0f);
	G->dw_ct_frames = 0.0f;
	G->dw_ct_step = 0.0f;
	bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (p)->angles.y);
	G->dw_ct_a = qc::VR_Test_Spawn (G->world,
	                                0.0f,
	                                (E (p)->origin + (G->v_forward * 200.0f)) + glm::vec3 (0.0f, 0.0f, 64.0f),
	                                E (p)->angles.y + 180.0f);
	int t = bi::spawn ().ofs ();
	Ent (t).set (&qfields::classname, qstr::dw_chargetest);
	Ent (t).set (&qfields::owner, p);
	Ent (t).set (&qfields::think, game::Fn (fnum::DW_ChargeTest_Think));
	Ent (t).set (&qfields::nextthink, G->time);
}

// dwell/dw_test.qc:1045
glm::vec3 DW_PushTest_At (Ent t)
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_PushTest_At);
	glm::vec3 ternary;
	if (bi::isragdoll (t) != 0.0f)
	{
		glm::vec3 v0 = bi::ragdollpoint (t, 0.0f, glm::vec3 (0.0f, 0.0f, 0.0f), 1.0f);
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
	if (xTrial == 0.0f)
	{
		return qstr::the_lance_s_beam;
	}
	if (xTrial == 1.0f)
	{
		return qstr::a_shotgun_blast;
	}
	if (xTrial == 2.0f)
	{
		return qstr::a_super_shotgun_blast;
	}
	if (xTrial == 3.0f)
	{
		return qstr::the_lightning_gun_held_1_s;
	}
	return qstr::the_lance_s_beam_on_the;
}

// dwell/dw_test.qc:1060
void DW_PushTest_Fire (Ent p, Ent t, float xTrial)
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_PushTest_Fire);
	float ternary, ternary_77509, ternary_77510;
	bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (p)->angles.y);
	glm::vec3 at = qc::DW_PushTest_At (t);
	G->dw_lance_aim_src = (at - (G->v_forward * 64.0f)) + glm::vec3 (0.0f, 0.0f, 24.0f);
	G->dw_lance_aim_dir = at - G->dw_lance_aim_src;
	if ((xTrial == 0.0f) || (xTrial == 4.0f))
	{
		G->dw_lance_aim_test = 1.0f;
		{
			const SelfScope selfScope (p);
			qc::dw_fire_lance (qk::cVR_MainHand);
		}
		G->dw_lance_aim_test = 0.0f;
		return;
	}
	if (xTrial == 3.0f)
	{
		ternary = qk::QVR_SHOTPUSH_LIGHTNING;
	}
	else
	{
		ternary = qk::QVR_SHOTPUSH_PELLET;
	}
	float kind = ternary;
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
	float n = ternary_77509;
	glm::vec3 dir = qbi::normalize (G->dw_lance_aim_dir);
	float i = 0.0f;
	while (frame.turn () && (i < n))
	{
		bi::traceline (G->dw_lance_aim_src, at + (dir * 64.0f), MOVE_HITGIBS, p);
		qc::VR_ShotPush (G->trace_ent, G->dw_lance_aim_src, G->trace_endpos, dir, kind, 1.0f);
		i = i + 1.0f;
	}
}

// dwell/dw_test.qc:1087
void DW_PushTest_Think ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_PushTest_Think);
	int t0;
	int p = E (G->self)->owner.ofs ();
	game::self ().set (&qfields::nextthink, G->time);
	G->dw_pt_frames = G->dw_pt_frames + 1.0f;
	if (G->dw_pt_frames > 900.0f)
	{
		bi::sprintf (qstr::timed_out_trial_g_step_g, G->dw_pt_trial, G->dw_pt_step);
		qc::VR_Test_Check (0.0f, Str (QI (F (OFS_RETURN))));
		qc::VR_Test_Verdict ();
		bi::remove (G->self);
		return;
	}
	int t = G->dw_pt_trial < 4.0f ? G->dw_pt_crate.ofs () : G->dw_pt_body.ofs ();
	// a crate on the spot (the ragdoll's trial: the body killed at the start, settled since)
	if (G->dw_pt_step == 0.0f)
	{
		if ((G->dw_pt_trial == 0.0f) && (G->dw_pt_frames == 3.0f))
		{
			// (a kill short of a gib: a ragdoll)
			qc::T_Damage (G->dw_pt_body, Ent (p), Ent (p), E (G->dw_pt_body)->health + 10.0f);
		}
		if ((G->dw_pt_trial < 4.0f) && QCPP_ENOT (G->dw_pt_crate))
		{
			bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (p)->angles.y);
			G->dw_pt_crate = qc::VR_Crate_TestSpawn ((E (p)->origin + (G->v_forward * 120.0f)) + glm::vec3 (0.0f, 0.0f, -8.0f),
			                                         1.0f,
			                                         0.0f,
			                                         0.0f);
			G->dw_pt_frames = 0.0f;
			return;
		}
		if (G->dw_pt_frames < 40.0f)
		{
			return;
		}
		if (G->dw_pt_trial == 4.0f)
		{
			t0 = QI (bi::isragdoll (G->dw_pt_body));
			bi::isragdoll (G->dw_pt_body);
			bi::sprintf (qstr::the_grunt_killed_is_a_ragdoll, F (OFS_RETURN));
			qc::VR_Test_Check (QF (t0), Str (QI (F (OFS_RETURN))));
		}
		t = G->dw_pt_trial < 4.0f ? G->dw_pt_crate.ofs () : G->dw_pt_body.ofs ();
		if (G->dw_pt_trial < 4.0f)
		{
			Ent (t).set (&qfields::takedamage, qk::DAMAGE_NO);
		}
		else
		{
			G->dw_pt_overkill = bi::cvar (qstr::vr_corpse_gib_overkill);
			G->dw_pt_hitmin = bi::cvar (qstr::vr_corpse_gib_hit_min);
			G->dw_pt_restore = 1.0f;
			bi::cvar_set (qstr::vr_corpse_gib_overkill, qstr::n100000);
			bi::cvar_set (qstr::vr_corpse_gib_hit_min, qstr::n100000);
		}
		G->dw_pt_was = qc::DW_PushTest_At (Ent (t));
		G->dw_pt_low = G->dw_pt_was.z;
		qc::DW_PushTest_Fire (Ent (p), Ent (t), G->dw_pt_trial);
		if (G->dw_pt_restore != 0.0f)
		{
			bi::cvar_set (qstr::vr_corpse_gib_overkill, Str (QI (bi::ftos (G->dw_pt_overkill).bits ())));
			bi::cvar_set (qstr::vr_corpse_gib_hit_min, Str (QI (bi::ftos (G->dw_pt_hitmin).bits ())));
			G->dw_pt_restore = 0.0f;
		}
		G->dw_pt_shots = 1.0f;
		G->dw_pt_frames = 0.0f;
		G->dw_pt_step = 1.0f;
		return;
	}
	glm::vec3 now = qc::DW_PushTest_At (Ent (t));
	G->dw_pt_low = qbi::min_ (G->dw_pt_low, now.z);
	if ((G->dw_pt_trial == 3.0f) && (G->dw_pt_shots < 10.0f))
	{
		if (G->dw_pt_frames >= 7.0f)
		{
			qc::DW_PushTest_Fire (Ent (p), Ent (t), G->dw_pt_trial);
			G->dw_pt_shots = G->dw_pt_shots + 1.0f;
			G->dw_pt_frames = 0.0f;
		}
		return;
	}
	if (G->dw_pt_frames < 90.0f)
	{
		return;
	}
	float d = qbi::vlen (now - G->dw_pt_was);
	game::ref (G->dw_pt_moved, G->dw_pt_trial) = d;
	I (OFS_RETURN) = qc::DW_PushTest_Name (G->dw_pt_trial).id ();
	bi::dprint (bi::sprintf (qstr::dwpush_s_moved_s_1f_units,
	                         F (OFS_RETURN),
	                         G->dw_pt_trial < 4.0f ? qstr::the_crate.id () : qstr::the_ragdoll_s_root.id (),
	                         d,
	                         G->dw_pt_was,
	                         now,
	                         G->dw_pt_was.z - G->dw_pt_low));
	if (G->dw_pt_trial == 0.0f)
	{
		t0 = QI (d < 64.0f);
		bi::sprintf (qstr::the_beam_shoved_the_crate_not, d);
		qc::VR_Test_Check (QF (t0), Str (QI (F (OFS_RETURN))));
		t0 = QI ((G->dw_pt_was.z - G->dw_pt_low) < 2.0f);
		bi::sprintf (qstr::the_crate_stayed_on_the_floor, G->dw_pt_was.z - G->dw_pt_low);
		qc::VR_Test_Check (QF (t0), Str (QI (F (OFS_RETURN))));
	}
	if (G->dw_pt_trial < 4.0f)
	{
		bi::remove (G->dw_pt_crate);
		G->dw_pt_crate = G->world;
		G->dw_pt_trial = G->dw_pt_trial + 1.0f;
		G->dw_pt_step = 0.0f;
		G->dw_pt_frames = 0.0f;
		return;
	}
	// VR_Test_Check(dw_pt_moved[0] > dw_pt_moved[2], sprintf("the Lance's beam shoves a crate further than a super shotgun blast (%.1f; shotgun %.1f, super shotgun %.
	t0 = QI (G->dw_pt_moved[0] > G->dw_pt_moved[2]);
	bi::sprintf (qstr::the_lance_s_beam_shoves_a, G->dw_pt_moved[0], G->dw_pt_moved[1], G->dw_pt_moved[2], G->dw_pt_moved[3]);
	qc::VR_Test_Check (QF (t0), Str (QI (F (OFS_RETURN))));
	t0 = QI ((d > 0.5f) && (d < 96.0f));
	bi::sprintf (qstr::the_ragdoll_moved_by_the_beam, d);
	qc::VR_Test_Check (QF (t0), Str (QI (F (OFS_RETURN))));
	t0 = QI ((G->dw_pt_was.z - G->dw_pt_low) < 8.0f);
	bi::sprintf (qstr::the_ragdoll_stayed_on_the_floor, G->dw_pt_was.z - G->dw_pt_low);
	qc::VR_Test_Check (QF (t0), Str (QI (F (OFS_RETURN))));
	qc::VR_Test_Check (bi::isragdoll (G->dw_pt_body), qstr::still_a_ragdoll_after_the_beam);
	qc::VR_Test_Verdict ();
	bi::remove (G->self);
}

// dwell/dw_test.qc:1188
void DW_PushTest (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_PushTest);
	qc::VR_Test_BeginFlags (qstr::dwpush, qk::VR_TEST_LOUD);
	qc::DW_ModelsTest (p, 207.0f);
	G->dw_pt_shots = 0.0f;
	G->dw_pt_trial = 0.0f;
	G->dw_pt_frames = 0.0f;
	G->dw_pt_step = 0.0f;
	G->dw_pt_crate = G->world;
	bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (p)->angles.y);
	G->dw_pt_body = qc::VR_Test_Spawn (G->world,
	                                   0.0f,
	                                   (E (p)->origin + (G->v_forward * 200.0f)) + glm::vec3 (0.0f, 0.0f, 8.0f),
	                                   E (p)->angles.y + 180.0f);
	int t = bi::spawn ().ofs ();
	Ent (t).set (&qfields::classname, qstr::dw_pushtest);
	Ent (t).set (&qfields::owner, p);
	Ent (t).set (&qfields::think, game::Fn (fnum::DW_PushTest_Think));
	Ent (t).set (&qfields::nextthink, G->time);
}

// dwell/dw_test.qc:1211
void DW_RotaryTest_Think ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_RotaryTest_Think);
	float t0;
	int p = E (G->self)->owner.ofs ();
	int os = G->self.ofs ();
	float h = qk::cVR_OffHand;
	G->dw_rt_frames = G->dw_rt_frames + 1.0f;
	if ((G->dw_rt_frames < 72.0f) && qveq (E (p)->offloadportpos, glm::vec3 (0.0f, 0.0f, 0.0f)) && (G->dw_rt_was >= 0.0f))
	{
		// (the engine's load point comes with a move: a frame or two)
		game::self ().set (&qfields::nextthink, G->time);
		return;
	}
	if (G->dw_rt_was >= 0.0f)
	{
		qc::VR_Test_BeginFlags (qstr::dwrotary, qk::VR_TEST_LOUD);
		qc::VR_Test_Check (qc::DW_Data (), qstr::dwell_s_data_found_its_folder);
		t0 = QCPP_SEQ (E (p)->weaponmodel2, qstr::progs_dw_rotary_mdl_vr);
		bi::sprintf (qstr::the_rotary_drawn_as_a_gauntlet, E (p)->weaponmodel2.bits ());
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		t0 = qvne (E (p)->offloadportpos, glm::vec3 (0.0f, 0.0f, 0.0f));
		bi::sprintf (qstr::its_shell_port_found_load_point, E (p)->offloadportpos, G->dw_rt_frames);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		G->self = Ent (p);
		t0 = qc::VR_Reload_ManualInHand (Ent (p), h);
		float t1 = (t0 != 0.0f) && !qc::VR_Reload_SsgBreaks (Ent (p), h);
		qc::VR_Test_Check (float (t0 && t1), qstr::it_loads_by_hand_never_broken);
		float tube = qc::VR_ClipSizeIn (Ent (p), h);
		t0 = tube == qbi::rint (qbi::cvar_hget (G->cvarh_vr_ad_widowmaker_tube));
		bi::sprintf (qstr::its_tube_the_widowmaker_s_g, tube);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		float handful = qbi::rint (qbi::cvar_hget (G->cvarh_vr_ad_widowmaker_handful));
		float loads = 0.0f;
		float most = 0.0f;
		float i = 0.0f;
		while (frame.turn ())
		{
			t0 = i < 12.0f;
			if (QI (t0))
			{
				t1 = qc::VRGetEntWeaponClip (Ent (p), h) < tube;
			}
			if (!(t0 && t1))
				break;
			qc::VR_Reload_PlayerFrame ();
			qc::VR_Reload_Take (qk::cVR_MainHand);
			int r = qc::VR_Carry_Held (Ent (p), qk::cVR_MainHand).ofs ();
			if (r == G->world.ofs ())
			{
				break;
			}
			glm::vec3 v0 = E (r)->origin + E (p)->offloadportpos;
			bi::setorigin (Ent (r), v0 - qc::VR_Reload_RoundRef (Ent (r)));
			Ent (r).set (&qfields::vr_ammo_fresh, 0.0f);
			float was = qc::VRGetEntWeaponClip (Ent (p), h);
			qc::VR_Reload_HeldFrame (qk::cVR_MainHand, Ent (r));
			if (qc::VRGetEntWeaponClip (Ent (p), h) > was)
			{
				loads = loads + 1.0f;
				most = qbi::max_ (most, qc::VRGetEntWeaponClip (Ent (p), h) - was);
			}
			i = i + 1.0f;
		}
		t0 = most == handful;
		bi::sprintf (qstr::a_pouch_handful_at_its_port, most, handful);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		t0 = qc::VRGetEntWeaponClip (Ent (p), h) == tube && loads == qbi::ceil (tube / handful);
		F (OFS_RETURN) = qc::VRGetEntWeaponClip (Ent (p), h);
		bi::sprintf (qstr::its_tube_fills_at_the_port, F (OFS_RETURN), tube, loads);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		G->self = Ent (os);
		bi::cvar_set (qstr::vr_dw_rotary_gauntlet, qstr::n0);
		// (as a hand's draw sets it: swapped by AD_SyncWeaponModels)
		Ent (p).set (&qfields::weaponmodel2, qc::WeaponIdToModel (WID_SUPER_SHOTGUN, 0.0f));
		G->dw_rt_was = -1.0f - G->dw_rt_was;
		G->dw_rt_frames = 0.0f;
		game::self ().set (&qfields::nextthink, G->time);
		return;
	}
	if (G->dw_rt_frames < 3.0f)
	{
		game::self ().set (&qfields::nextthink, G->time);
		return;
	}
	t0 = QCPP_SEQ (E (p)->weaponmodel2, qstr::progs_dw_shot3_mdl_vr);
	bi::sprintf (qstr::vr_dw_rotary_gauntlet_0_the, E (p)->weaponmodel2.bits ());
	qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
	bi::cvar_set (qstr::vr_dw_rotary_gauntlet, Str (QI (bi::ftos (-1.0f - G->dw_rt_was).bits ())));
	qc::VR_Test_Verdict ();
	bi::remove (G->self);
}

// dwell/dw_test.qc:1274
void DW_RotaryTest (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_RotaryTest);
	G->dw_rt_was = bi::cvar (qstr::vr_dw_rotary_gauntlet);
	bi::cvar_set (qstr::vr_dw_rotary_gauntlet, qstr::n1);
	{
		const SelfScope selfScope (p);
		qc::VR_WeaponUtil_EntAddWeapon (p, WID_SUPER_SHOTGUN);
		qc::VRGiveEntWeapon (p, qk::cVR_OffHand, WID_SUPER_SHOTGUN, 0.0f, 0.0f);
		E (p)->weaponinst2.set (&qfields::wi_dwvar, qk::DW_VAR_ROTARY);
		// (as a hand's draw sets it: swapped by AD_SyncWeaponModels)
		p.set (&qfields::weaponmodel2, qc::WeaponIdToModel (WID_SUPER_SHOTGUN, 0.0f));
		// VRGiveEntWeapon(p, cVR_MainHand, WID_FIST, 0, 0);
		qc::VRGiveEntWeapon (p, qk::cVR_MainHand, 0.0f, 0.0f, 0.0f);
		p.set (&qfields::ammo_shells, 100.0f);
		// (held, the mock's grip unpressed)
		qc::VR_Scene_HoldGiven (p, qk::cVR_OffHand);
	}
	bi::bprint (qstr::dwrotary_the_rotary_in_the_off);
	G->dw_rt_frames = 0.0f;
	int t = bi::spawn ().ofs ();
	Ent (t).set (&qfields::classname, qstr::dw_rotarytest);
	Ent (t).set (&qfields::owner, p);
	Ent (t).set (&qfields::think, game::Fn (fnum::DW_RotaryTest_Think));
	Ent (t).set (&qfields::nextthink, G->time);
}

// dwell/dw_test.qc:1297
void DW_WeaponsTest (Ent p, float xRequest)
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_WeaponsTest);
	if ((xRequest >= 205.0f) && (xRequest <= 207.0f))
	{
		qc::DW_ModelsTest (p, xRequest);
		return;
	}
	if (xRequest == 208.0f)
	{
		qc::DW_RifleGoneTest (p);
		return;
	}
	if (xRequest == 204.0f)
	{
		qc::DW_GruntTest (p);
		return;
	}
	if (xRequest == 201.0f)
	{
		qc::DW_WeaponsTest_Give (p);
		return;
	}
	qc::VR_Test_BeginFlags (qstr::dwweapons, qk::VR_TEST_LOUD);
	float t0 = E (p)->weapon == WID_SUPER_SHOTGUN && E (E (p)->weaponinst)->wi_dwvar == qk::DW_VAR_ROTARY;
	bi::sprintf (qstr::the_rotary_shotgun_still_in_the, E (p)->weapon, E (QI (E (p)->weaponinst.bits ()))->wi_dwvar);
	qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
	t0 = E (p)->weapon2 == WID_LIGHTNING && E (E (p)->weaponinst2)->wi_dwvar == qk::DW_VAR_LANCE;
	float t1 = E (p)->weaponinst2.bits ();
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
	t1 = E (p)->holsterweaponinst0.bits ();
	I (OFS_RETURN) = qc::VR_AG_NameOf (WID_SHOTGUN, 0.0f, E (p)->holsterweaponinst0).id ();
	bi::sprintf (qstr::holster_0_s_shotgun_the_retired, E (QI (t1))->wi_dwvar, F (OFS_RETURN));
	qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
	if (xRequest == 203.0f)
	{
		// (kept only: e1m2's start has no room for the shots)
		qc::VR_Test_Verdict ();
		return;
	}
	p.set (&qfields::flags, (float)((int)(float)((int)E (p)->flags | (int)qk::FL_GODMODE) | (int)qk::FL_NOTARGET));
	p.set (&qfields::ammo_shells, 100.0f);
	p.set (&qfields::ammo_cells, 100.0f);
	G->dw_wt_b = G->world;
	G->dw_wt_a = G->world;
	qc::DW_WeaponsTest_Targets (p);
	G->dw_wt_frames = 0.0f;
	G->dw_wt_step = 0.0f;
	int t = bi::spawn ().ofs ();
	Ent (t).set (&qfields::classname, qstr::dw_weaponstest);
	Ent (t).set (&qfields::owner, p);
	Ent (t).set (&qfields::think, game::Fn (fnum::DW_WeaponsTest_Think));
	Ent (t).set (&qfields::nextthink, G->time);
}

// dwell/dw_test.qc:1351
void DW_RingHitTest (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_RingHitTest);
	float t1 = F (88003); // (read before written on a path: the VM's slot)
	qc::VR_Test_BeginFlags (qstr::dwring, qk::VR_TEST_LOUD);
	int e = bi::spawn ().ofs ();
	Ent (e).set (&qfields::classname, qstr::dw_ringtest);
	Ent (e).set (&qfields::flags, qk::FL_MONSTER);
	Ent (e).set (&qfields::movetype, qk::MOVETYPE_NOCLIP);
	Ent (e).set (&qfields::takedamage, qk::DAMAGE_AIM);
	bi::setmodel (Ent (e), qstr::progs_mon_d2bossb_mdl);
	qc::DW_D2_FightBox (Ent (e));
	int boss = bi::find (G->world, fld::classname, qstr::monster_d2boss).ofs ();
	glm::vec3 at = boss ? E (boss)->origin : E (p)->origin + E (p)->view_ofs;
	float best = 0.0f;
	float bestYaw = 0.0f;
	float yaw = 0.0f;
	while (frame.turn () && (yaw < 360.0f))
	{
		bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * yaw);
		// (no monsters)
		bi::traceline (at, at - (G->v_forward * 900.0f), 1.0f, p);
		if ((G->trace_fraction * 900.0f) > best)
		{
			best = G->trace_fraction * 900.0f;
			bestYaw = yaw;
		}
		yaw = yaw + 45.0f;
	}
	bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * bestYaw);
	glm::vec3 fw = G->v_forward;
	glm::vec3 rt = G->v_right;
	glm::vec3 up = glm::vec3 (0.0f, 0.0f, 1.0f);
	float dist = qbi::min_ (400.0f, best - 16.0f);
	int t0 = QI (dist >= 200.0f);
	bi::sprintf (qstr::room_for_the_ring_g_units, best, bestYaw);
	qc::VR_Test_Check (QF (t0), Str (QI (F (OFS_RETURN))));
	glm::vec3 eye = at - (fw * dist);
	bi::setorigin (Ent (e), at);
	float k = 0.0f;
	while (frame.turn () && (k < 3.0f))
	{
		Ent (e).set (&qfields::angles,
		             k == 0.0f ? glm::vec3 (0.0f, 0.0f, 0.0f)
		                       : (k == 1.0f ? glm::vec3 (0.0f, 90.0f, 0.0f) : glm::vec3 (-60.0f, 0.0f, 45.0f)));
		float outer = 0.0f;
		float holes = 0.0f;
		float hits = 0.0f;
		float i = -8.0f;
		while (frame.turn () && (i <= 8.0f))
		{
			float j = -8.0f;
			while (frame.turn () && (j <= 8.0f))
			{
				glm::vec3 to = (E (e)->origin + (rt * (i * 16.0f))) + (up * (j * 16.0f));
				bi::traceline (eye, eye + ((to - eye) * 1.5f), MOVE_HITMODEL, p);
				if (G->trace_ent.ofs () == e)
				{
					hits = hits + 1.0f;
					t0 = QI (qbi::fabs (i * 16.0f) > 48.0f);
					if (!t0)
					{
						t1 = qbi::fabs (j * 16.0f) > 48.0f;
					}
					if (QF (t0) || t1)
					{
						outer = outer + 1.0f;
					}
				}
				else
				{
					t1 = dist + 8.0f;
					if (qdot (G->trace_endpos - eye, fw) > t1)
					{
						// (inside the box's reach, past the ring's plane: between its stones)
						holes = holes + 1.0f;
					}
				}
				j = j + 1.0f;
			}
			i = i + 1.0f;
		}
		t0 = QI (outer > 0.0f);
		bi::sprintf (qstr::turned_v_g_of_g_hits, E (e)->angles, outer, hits);
		qc::VR_Test_Check (QF (t0), Str (QI (F (OFS_RETURN))));
		t0 = QI (holes > 0.0f);
		bi::sprintf (qstr::turned_v_g_shots_flew_on, E (e)->angles, holes);
		qc::VR_Test_Check (QF (t0), Str (QI (F (OFS_RETURN))));
		k = k + 1.0f;
	}
	bi::remove (Ent (e));
	qc::VR_Test_Verdict ();
}

// dwell/dw_test.qc:1424
void DW_OwnedCheck (Ent p, float xHand, float xWid, float xVar, Str xWhat)
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_OwnedCheck);
	int r = qc::VRGetEntWeaponInst (p, xHand).ofs ();
	float t4 = ((((E (p)->weapon * (xHand != qk::cVR_OffHand)) + (E (p)->weapon2 * (xHand == qk::cVR_OffHand))) == xWid) &&
	            (r != G->world.ofs ())) &&
	           E (r)->wi_dwvar == xVar;
	bi::sprintf (qstr::s_weapon_g_want_g_its,
	             xWhat,
	             (E (p)->weapon * (xHand != qk::cVR_OffHand)) + (E (p)->weapon2 * (xHand == qk::cVR_OffHand)),
	             xWid,
	             E (r)->wi_dwvar,
	             xVar);
	qc::VR_Test_Check (t4, Str (QI (F (OFS_RETURN))));
}

// dwell/dw_test.qc:1432
void DW_OwnedHolster (Ent p, float hs, float xWid)
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_OwnedHolster);
	int ternary;
	const SelfScope selfScope (p);
	qc::setHolsterWeapon (game::self (), hs, xWid);
	qc::setHolsterWeaponFlags (game::self (), hs, 0.0f);
	qc::setHolsterWeaponModel (game::self (), hs, Str (QI (qc::WeaponIdToModel (xWid, 0.0f).bits ())));
	if (xWid == WID_FIST)
	{
		ternary = G->world.ofs ();
	}
	else
	{
		// (weaponident: a new record of his, the last of its kind he had, as every path makes one)
		ternary = qc::WeaponInst_OwnedNew (p.ofs (), xWid, qc::WeaponInst_New (qc::WeaponIdToBaseClipSize (xWid)).ofs ());
	}
	qc::VRSetEntHolsterWeaponInst (p, hs, Ent (ternary));
}

// dwell/dw_test.qc:1444
void DW_OwnedPickup (Ent p, float xHand, float xWid, float xVar)
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_OwnedPickup);
	int pk = bi::spawn ().ofs ();
	Ent (pk).set (&qfields::vr_dw_var, xVar);
	Ent (pk).set (&qfields::netname, qc::DW_VariantName (xVar));
	qc::VR_WeaponUtil_EntAddWeapon (p, xWid);
	qc::DW_PickupOwned (Ent (pk), p);
	qc::VRGiveEntWeapon (p, xHand, xWid, 0.0f, qc::WeaponIdToBaseClipSize (xWid));
	qc::DW_VariantGiven (Ent (pk), p, xHand);
	bi::remove (Ent (pk));
	I (OFS_RETURN) = qc::DW_VariantName (xVar).id ();
	bi::sprintf (qstr::the_s_s_pickup, F (OFS_RETURN));
	qc::DW_OwnedCheck (p, xHand, xWid, xVar, Str (QI (F (OFS_RETURN))));
	int t0 = QI (E (p)->vr_owned_vars);
	t0 = QI ((float)((int)QF (t0) & (int)(xVar == 1.0f ? 1.0f : 2.0f)));
	I (OFS_RETURN) = qc::DW_VariantName (xVar).id ();
	bi::sprintf (qstr::the_s_owned_bits_g, F (OFS_RETURN), E (p)->vr_owned_vars);
	qc::VR_Test_Check (QF (t0), Str (QI (F (OFS_RETURN))));
}

// dwell/dw_test.qc:1458
void DW_OwnedTest_Think ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_OwnedTest_Think);
	const Ent self = game::self ();
	int p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	G->dw_ot_frames = G->dw_ot_frames + 1.0f;
	if (G->dw_ot_frames < 4.0f)
	{
		// (the next frame)
		self.set (&qfields::nextthink, G->time + 0.00100000005f);
		return;
	}
	// (weaponident: the guard's count of identity changes with no event, 0; the plain record stays plain)
	float t0 = (float)qc::WeaponInst_IdentChanges () == G->dw_ot_late0;
	bi::sprintf (qstr::no_path_left_a_record_to, (float)qc::WeaponInst_IdentChanges () - G->dw_ot_late0);
	qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
	// DW_OwnedCheck(p, cVR_OffHand, WID_LIGHTNING, DW_VAR_LANCE, "a plain record put in the off hand, 4 frames on");
	qc::DW_OwnedCheck (Ent (p), 0.0f, WID_LIGHTNING, 0.0f, qstr::a_plain_record_put_in_the);
	// VRGiveEntWeapon(p, cVR_OffHand, WID_FIST, 0, 0);
	qc::VRGiveEntWeapon (Ent (p), qk::cVR_OffHand, 0.0f, 0.0f, 0.0f);
	// (weaponident: the Lance his again, the last lightning gun he had, for 232)
	qc::DW_OwnedPickup (Ent (p), 1.0f, 11.0f, 2.0f);
	qc::VRGiveEntWeapon (Ent (p), 1.0f, 0.0f, 0.0f, 0.0f);
	// (for 232: plain, made the Rotary by the sync)
	qc::DW_OwnedHolster (Ent (p), qc::VR_FlatHolster_Hotspot (0.0f), WID_SUPER_SHOTGUN);
	bi::remove (G->self);
	qc::VR_Test_Verdict ();
}

// dwell/dw_test.qc:1476
void DW_OwnedTest (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_OwnedTest);
	float t1 = F (88020); // (read before written on a path: the VM's slot)
	int t0;
	qc::VR_Test_BeginFlags (qstr::dwowned, qk::VR_TEST_LOUD);
	int os = G->self.ofs ();
	G->self = p;
	float flat = qc::VR_FlatPlay (p);
	float hs = qc::VR_FlatHolster_Hotspot (0.0f);
	p.set (&qfields::vr_owned_vars, 0.0f);
	qc::VR_WeaponUtil_EntAddWeapon (p, WID_SHOTGUN);
	p.set (&qfields::ammo_shells, 100.0f);
	p.set (&qfields::ammo_cells, 100.0f);
	// VRGiveEntWeapon(p, cVR_MainHand, WID_FIST, 0, 0);
	qc::VRGiveEntWeapon (p, qk::cVR_MainHand, 0.0f, 0.0f, 0.0f);
	// VRGiveEntWeapon(p, cVR_OffHand, WID_FIST, 0, 0);
	qc::VRGiveEntWeapon (p, qk::cVR_OffHand, 0.0f, 0.0f, 0.0f);
	qc::DW_OwnedHolster (p, hs, WID_FIST);
	qc::DW_OwnedPickup (p, qk::cVR_MainHand, WID_LIGHTNING, qk::DW_VAR_LANCE);
	qc::DW_OwnedPickup (p, qk::cVR_OffHand, WID_SUPER_SHOTGUN, qk::DW_VAR_ROTARY);
	// VRGiveEntWeapon(p, cVR_MainHand, WID_FIST, 0, 0);
	qc::VRGiveEntWeapon (p, qk::cVR_MainHand, 0.0f, 0.0f, 0.0f);
	// VRGiveEntWeapon(p, cVR_OffHand, WID_FIST, 0, 0);
	qc::VRGiveEntWeapon (p, qk::cVR_OffHand, 0.0f, 0.0f, 0.0f);
	game::self ().set (&qfields::impulse, 8.0f);
	if (flat != 0.0f)
	{
		qc::ImpulseCommands ();
	}
	else
	{
		qc::W_ChangeWeapon (game::self ());
	}
	game::self ().set (&qfields::impulse, 0.0f);
	qc::DW_OwnedCheck (p,
	                   qk::cVR_MainHand,
	                   WID_LIGHTNING,
	                   qk::DW_VAR_LANCE,
	                   Str (flat != 0.0f ? qstr::the_weapon_key_8_flat.id () : qstr::the_weapon_key_8_w_changeweapon.id ()));
	qc::VRGiveEntWeapon (p, qk::cVR_MainHand, WID_SHOTGUN, 0.0f, qc::WeaponIdToBaseClipSize (WID_SHOTGUN));
	float ssg = 0.0f;
	float n = 0.0f;
	while (frame.turn ())
	{
		t0 = QI (n < 12.0f);
		if (t0)
		{
			t1 = E (p)->weapon != WID_LIGHTNING;
		}
		if (!(QF (t0) && t1))
			break;
		t0 = QI (QF (qc::VRGetEntWeaponPtr (p.ofs (), qk::cVR_MainHand)));
		int t91 = qc::VRGetEntWeaponFlagsPtr (p.ofs (), qk::cVR_MainHand);
		qc::CycleWeaponCommand (game::self (), qk::cVR_MainHand, E (p)->weapon, t0, E (p)->weaponflags, t91);
		t1 = !ssg;
		if ((E (p)->weapon == WID_SUPER_SHOTGUN) && t1)
		{
			ssg = 1.0f;
			qc::DW_OwnedCheck (p, qk::cVR_MainHand, WID_SUPER_SHOTGUN, qk::DW_VAR_ROTARY, qstr::next_weapon_the_super_shotgun);
		}
		n = n + 1.0f;
	}
	qc::VR_Test_Check (ssg, qstr::next_weapon_went_through_the_super);
	qc::DW_OwnedCheck (p, qk::cVR_MainHand, WID_LIGHTNING, qk::DW_VAR_LANCE, qstr::next_weapon_the_lightning_gun);
	// VRGiveEntWeapon(p, cVR_MainHand, WID_FIST, 0, 0);
	qc::VRGiveEntWeapon (p, qk::cVR_MainHand, 0.0f, 0.0f, 0.0f);
	int pk = bi::spawn ().ofs ();
	Ent (pk).set (&qfields::netname, qstr::thunderbolt);
	qc::DW_PickupOwned (Ent (pk), p);
	qc::VRGiveEntWeapon (p, qk::cVR_MainHand, WID_LIGHTNING, 0.0f, qc::WeaponIdToBaseClipSize (WID_LIGHTNING));
	qc::DW_VariantGiven (Ent (pk), p, qk::cVR_MainHand);
	bi::remove (Ent (pk));
	// DW_OwnedCheck(p, cVR_MainHand, WID_LIGHTNING, DW_VAR_LANCE, "a plain lightning gun's pickup");
	// (weaponident: a plain pickup is a plain gun, never the Lance he had; then the Lance taken again)
	qc::DW_OwnedCheck (p, qk::cVR_MainHand, WID_LIGHTNING, 0.0f, qstr::a_plain_lightning_gun_s_pickup);
	// VRGiveEntWeapon(p, cVR_MainHand, WID_FIST, 0, 0);
	qc::VRGiveEntWeapon (p, 1.0f, 0.0f, 0.0f, 0.0f);
	qc::DW_OwnedPickup (p, 1.0f, 11.0f, 2.0f);
	qc::VRGiveEntWeapon (p, 1.0f, 0.0f, 0.0f, 0.0f);
	// self.impulse = 150 + WID_LIGHTNING;
	game::self ().set (&qfields::impulse, 161.0f);
	qc::ImpulseCommands ();
	game::self ().set (&qfields::impulse, 0.0f);
	qc::DW_OwnedCheck (p, qk::cVR_MainHand, WID_LIGHTNING, qk::DW_VAR_LANCE, qstr::the_cheat_impulse_150_id);
	// VRGiveEntWeapon(p, cVR_MainHand, WID_FIST, 0, 0);
	qc::VRGiveEntWeapon (p, qk::cVR_MainHand, 0.0f, 0.0f, 0.0f);
	qc::DW_OwnedHolster (p, hs, WID_LIGHTNING);
	qc::VRDrawHolsterWeapon (game::self (), p, qk::cVR_MainHand, hs);
	qc::DW_OwnedCheck (p, qk::cVR_MainHand, WID_LIGHTNING, qk::DW_VAR_LANCE, qstr::a_holster_s_draw_immersive);
	// VRGiveEntWeapon(p, cVR_MainHand, WID_FIST, 0, 0);
	qc::VRGiveEntWeapon (p, qk::cVR_MainHand, 0.0f, 0.0f, 0.0f);
	qc::DW_OwnedHolster (p, hs, WID_LIGHTNING);
	qc::VR_Wheel_Pick (qk::cVR_MainHand, 0.0f);
	G->self = p;
	qc::DW_OwnedCheck (p, qk::cVR_MainHand, WID_LIGHTNING, qk::DW_VAR_LANCE, qstr::the_weapon_wheel_s_pick);
	qc::DW_OwnedHolster (p, hs, WID_FIST);
	// VRGiveEntWeapon(p, cVR_MainHand, WID_FIST, 0, 0);
	qc::VRGiveEntWeapon (p, qk::cVR_MainHand, 0.0f, 0.0f, 0.0f);
	int d = bi::spawn ().ofs ();
	bi::setorigin (Ent (d), E (p)->origin);
	int prop = qc::VR_DeathDropOf (Ent (d), WID_LIGHTNING, 0.0f, G->world, qk::cVR_MainHand).ofs ();
	bi::remove (Ent (d));
	qc::VR_Test_Check (float ((prop != G->world.ofs ()) && (E (E (prop)->weaponinst)->wi_dwvar == 0.0f)),
	                   qstr::a_plain_lightning_gun_prop_made);
	t0 = QI (QF (qc::VRGetEntWeaponPtr (p.ofs (), qk::cVR_MainHand)));
	I (OFS_RETURN) = qc::VRGetEntWeaponFlagsPtr (p.ofs (), qk::cVR_MainHand);
	qc::wpnthrow_handtouch_impl (qk::cVR_MainHand, prop, p.ofs (), t0, QI (F (OFS_RETURN)));
	G->self = p;
	// DW_OwnedCheck(p, cVR_MainHand, WID_LIGHTNING, DW_VAR_LANCE, "a plain lightning gun prop taken");
	// (weaponident: a plain prop taken stays plain; the Lance taken again before his own drop)
	qc::DW_OwnedCheck (p, 1.0f, 11.0f, 0.0f, qstr::a_plain_lightning_gun_prop_taken);
	qc::VRGiveEntWeapon (p, 1.0f, 0.0f, 0.0f, 0.0f);
	qc::DW_OwnedPickup (p, 1.0f, 11.0f, qk::DW_VAR_LANCE);
	G->self = p;
	prop = qc::VR_DeathDropOf (p, WID_LIGHTNING, 0.0f, G->world, qk::cVR_MainHand).ofs ();
	t0 = QI ((prop != G->world.ofs ()) && (E (E (prop)->weaponinst)->wi_dwvar == qk::DW_VAR_LANCE));
	bi::sprintf (qstr::his_own_drop_of_a_lightning, E (E (prop)->weaponinst)->wi_dwvar);
	qc::VR_Test_Check (QF (t0), Str (QI (F (OFS_RETURN))));
	if (prop)
	{
		bi::remove (Ent (prop));
	}
	// VRGiveEntWeapon(p, cVR_MainHand, WID_FIST, 0, 0);
	qc::VRGiveEntWeapon (p, qk::cVR_MainHand, 0.0f, 0.0f, 0.0f);
	qc::W_SetCurrentAmmoFor (game::self (), qk::cVR_MainHand);
	G->dw_ot_late0 = (float)qc::WeaponInst_IdentChanges (); // (weaponident: the guard's count)
	p.set (&qfields::weapon2, WID_LIGHTNING);
	p.set (&qfields::weaponinst2, qc::WeaponInst_New (qc::WeaponIdToBaseClipSize (WID_LIGHTNING)));
	G->self = Ent (os);
	G->dw_ot_frames = 0.0f;
	int t = bi::spawn ().ofs ();
	Ent (t).set (&qfields::think, game::Fn (fnum::DW_OwnedTest_Think));
	Ent (t).set (&qfields::nextthink, G->time + 0.00100000005f);
}

// dwell/dw_test.qc:1580
void DW_OwnedTest2 (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_OwnedTest2);
	// VR_Test_BeginFlags("dwowned2", VR_TEST_LOUD | VR_TEST_ECHO);
	qc::VR_Test_BeginFlags (qstr::dwowned2, 5.0f);
	{
		const SelfScope selfScope (p);
		float t0 = E (p)->vr_owned_vars == 3.0f;
		bi::sprintf (qstr::both_still_owned_bits_g_want, E (p)->vr_owned_vars);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		float hs = qc::VR_FlatHolster_Hotspot (0.0f);
		int r = qc::VRGetEntHolsterWeaponInst (p, hs).ofs ();
		t0 = qc::getHolsterWeapon (game::self (), hs) == WID_SUPER_SHOTGUN && E (r)->wi_dwvar == qk::DW_VAR_ROTARY;
		F (OFS_RETURN) = qc::getHolsterWeapon (game::self (), hs);
		bi::sprintf (qstr::holster_0_s_super_shotgun_the, F (OFS_RETURN), E (r)->wi_dwvar);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// VRGiveEntWeapon(p, cVR_MainHand, WID_FIST, 0, 0);
		qc::VRGiveEntWeapon (p, qk::cVR_MainHand, 0.0f, 0.0f, 0.0f);
		game::self ().set (&qfields::impulse, 8.0f);
		if (qc::VR_FlatPlay (p) != 0.0f)
		{
			qc::ImpulseCommands ();
		}
		else
		{
			qc::W_ChangeWeapon (game::self ());
		}
		game::self ().set (&qfields::impulse, 0.0f);
		qc::DW_OwnedCheck (p, qk::cVR_MainHand, WID_LIGHTNING, qk::DW_VAR_LANCE, qstr::the_weapon_key_s_lightning_gun);
	}
	qc::VR_Test_Verdict ();
}

// dwell/dw_test.qc:1600
void DW_OwnedMP_Setup ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_OwnedMP_Setup);
	// VR_Test_BeginFlags("dwowned_mp", VR_TEST_LOUD | VR_TEST_ECHO);
	qc::VR_Test_BeginFlags (qstr::dwowned_mp, 5.0f);
	int os = G->self.ofs ();
	float n = 0.0f;
	int p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	while (frame.turn () && p)
	{
		G->self = Ent (p);
		Ent (p).set (&qfields::ammo_cells, 100.0f);
		qc::DW_OwnedPickup (Ent (p), qk::cVR_MainHand, WID_LIGHTNING, qk::DW_VAR_LANCE);
		// VRGiveEntWeapon(p, cVR_MainHand, WID_FIST, 0, 0);
		qc::VRGiveEntWeapon (Ent (p), qk::cVR_MainHand, 0.0f, 0.0f, 0.0f);
		qc::W_SetCurrentAmmoFor (game::self (), qk::cVR_MainHand);
		n = n + 1.0f;
		p = bi::find (Ent (p), fld::classname, qstr::player).ofs ();
	}
	G->self = Ent (os);
	bi::localcmd (bi::sprintf (qstr::echo_dwowned_mp_ready_g_players, n));
}

// dwell/dw_test.qc:1619
void DW_OwnedMP_Think ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_OwnedMP_Think);
	int os = G->self.ofs ();
	int got = G->world.ofs ();
	int p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	while (frame.turn () && p)
	{
		if (E (p)->weapon == WID_LIGHTNING)
		{
			got = p;
		}
		p = bi::find (Ent (p), fld::classname, qstr::player).ofs ();
	}
	G->dw_ot_frames = G->dw_ot_frames + 1.0f;
	if ((got == G->world.ofs ()) && (G->dw_ot_frames < 720.0f))
	{
		game::self ().set (&qfields::nextthink, G->time + 0.00100000005f);
		return;
	}
	qc::VR_Test_Check (float (got != G->world.ofs ()), qstr::a_client_s_weapon_key_8);
	if (got)
	{
		// DW_OwnedCheck(got, cVR_MainHand, WID_LIGHTNING, DW_VAR_LANCE, sprintf("%s's weapon key, from his client", got.netname));
		bi::sprintf (qstr::s_s_weapon_key_from_his, E (got)->netname.bits ());
		qc::DW_OwnedCheck (Ent (got), qk::cVR_MainHand, 11.0f, qk::DW_VAR_LANCE, Str (QI (F (OFS_RETURN))));
	}
	int q = bi::find (G->world, fld::classname, qstr::player).ofs ();
	while (frame.turn () && q)
	{
		G->self = Ent (q);
		// (as a dead player is: his body's copy must not walk, SV_Physics' "bad movetype 3")
		Ent (q).set (&qfields::movetype, qk::MOVETYPE_TOSS);
		Ent (q).set (&qfields::deadflag, qk::DEAD_DEAD);
		// (coop: the level's parms, his edict kept)
		qc::respawn ();
		G->self = Ent (q);
		float t0 = (float)((int)E (q)->vr_owned_vars & (int)2.0f);
		bi::sprintf (qstr::s_respawned_still_owns_the_lance, E (q)->netname.bits (), E (q)->vr_owned_vars);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		qc::VR_WeaponUtil_EntAddWeapon (Ent (q), WID_LIGHTNING);
		Ent (q).set (&qfields::ammo_cells, 100.0f);
		// VRGiveEntWeapon(q, cVR_MainHand, WID_FIST, 0, 0);
		qc::VRGiveEntWeapon (Ent (q), qk::cVR_MainHand, 0.0f, 0.0f, 0.0f);
		game::self ().set (&qfields::impulse, 8.0f);
		qc::W_ChangeWeapon (game::self ());
		game::self ().set (&qfields::impulse, 0.0f);
		// DW_OwnedCheck(q, cVR_MainHand, WID_LIGHTNING, DW_VAR_LANCE, sprintf("%s respawned: the weapon key's lightning gun", q.netname));
		bi::sprintf (qstr::s_respawned_the_weapon_key_s, E (q)->netname.bits ());
		qc::DW_OwnedCheck (Ent (q), qk::cVR_MainHand, 11.0f, qk::DW_VAR_LANCE, Str (QI (F (OFS_RETURN))));
		q = bi::find (Ent (q), fld::classname, qstr::player).ofs ();
	}
	G->self = Ent (os);
	bi::remove (G->self);
	qc::VR_Test_Verdict ();
}

// dwell/dw_test.qc:1659
void DW_OwnedTests (Ent p, float xRequest)
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_OwnedTests);
	if (xRequest == 231.0f)
	{
		qc::DW_OwnedTest (p);
	}
	if (xRequest == 232.0f)
	{
		qc::DW_OwnedTest2 (p);
	}
	if (xRequest == 233.0f)
	{
		qc::DW_OwnedMP_Setup ();
	}
	if (xRequest == 234.0f)
	{
		G->dw_ot_frames = 0.0f;
		int t = bi::spawn ().ofs ();
		Ent (t).set (&qfields::think, game::Fn (fnum::DW_OwnedMP_Think));
		Ent (t).set (&qfields::nextthink, G->time + 0.00100000005f);
	}
}

// dwell/dw_test.qc:1683
void DW_CoexistTake (int p, float xHand, int xSpawn, int xWhat)
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_CoexistTake);
	int os = G->self.ofs ();
	G->self = Ent (p);
	// VRGiveEntWeapon(p, xHand, WID_FIST, 0, 0);
	qc::VRGiveEntWeapon (Ent (p), xHand, 0.0f, 0.0f, 0.0f);
	G->self = Ent (os);
	// DW_PickupTest_Make(p, "toolgun", xSpawn);
	qc::DW_PickupTest_Make (Ent (p), qstr::toolgun, game::Fn (xSpawn));
	int w = G->vr_grab_made.ofs ();
	// VR_Test_Check(w != world && w.weapon == WID_LIGHTNING, sprintf("the toolgun's %s laid (weapon %g)", xWhat,
	float t0 = w != G->world.ofs () && E (w)->weapon == WID_LIGHTNING;
	// w != world ? w.weapon : -1));
	bi::sprintf (qstr::the_toolgun_s_s_laid_weapon, xWhat, w != G->world.ofs () ? E (w)->weapon : -1.0f);
	qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
	// if(w == world) { return; }
	if (w == G->world.ofs ())
	{
		return;
	}
	// wpnthrow_handtouch_impl(xHand, w, p, VRGetEntWeaponPtr(p, xHand), VRGetEntWeaponFlagsPtr(p, xHand));
	t0 = QF (qc::VRGetEntWeaponPtr (p, xHand));
	qc::wpnthrow_handtouch_impl (xHand, w, p, QI (t0), QI (QF (qc::VRGetEntWeaponFlagsPtr (p, xHand))));
	G->self = Ent (os);
}

// dwell/dw_test.qc:1699
void DW_CoexistCheck (int p, float xHand, float xLance, float xModels, int xWhat)
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_CoexistCheck);
	int ternary_77516;
	int r = qc::VRGetEntWeaponInst (Ent (p), xHand).ofs ();
	float wid = (E (p)->weapon * (xHand != qk::cVR_OffHand)) + (E (p)->weapon2 * (xHand == qk::cVR_OffHand));
	// float lance = r != world && r.wi_dwvar == DW_VAR_LANCE && !(r.wi_adup & ad_IT_UPGRADE_LG);
	float lance = (r != G->world.ofs ()) && (E (r)->wi_dwvar == qk::DW_VAR_LANCE) &&
	              !(float)((int)E (r)->wi_adup & (int)qk::ad_IT_UPGRADE_LG);
	// float plasma = r != world && r.wi_dwvar == 0 && (r.wi_adup & ad_IT_UPGRADE_LG);
	float plasma = ((r != G->world.ofs ()) && (E (r)->wi_dwvar == 0.0f)) &&
	               (float)((int)E (r)->wi_adup & (int)qk::ad_IT_UPGRADE_LG);
	// VR_Test_Check(wid == WID_LIGHTNING && (xLance ? lance : plasma), sprintf("%s: the %s hand's weapon %g, variant %g, "
	float t4 = (wid == WID_LIGHTNING) && (xLance != 0.0f ? lance : plasma);
	// "upgrade %g (want the %s)", xWhat, xHand == cVR_OffHand ? "off" : "main", wid, r != world ? r.wi_dwvar : -1,
	int ternary_77509 = xHand == qk::cVR_OffHand ? qstr::off.id () : qstr::main.id ();
	// r != world ? r.wi_adup : -1, xLance ? "Crystal Lance" : "Plasma Gun"));
	bi::sprintf (qstr::s_the_s_hand_s_weapon,
	             xWhat,
	             ternary_77509,
	             wid,
	             r != G->world.ofs () ? E (r)->wi_dwvar : -1.0f,
	             r != G->world.ofs () ? E (r)->wi_adup : -1.0f,
	             xLance != 0.0f ? qstr::crystal_lance.id () : qstr::plasma_gun.id ());
	qc::VR_Test_Check (t4, Str (QI (F (OFS_RETURN))));
	// if(!xModels) { return; }
	if (!QI (xModels))
	{
		return;
	}
	// string m = xHand == cVR_OffHand ? p.weaponmodel2 : p.weaponmodel;
	int m = xHand == qk::cVR_OffHand ? E (p)->weaponmodel2.id () : E (p)->weaponmodel.id ();
	// string want = xLance ? DW_VRModelOf(WID_LIGHTNING) : "progs/v_plasma.mdl#vr";
	if (xLance != 0.0f)
	{
		t4 = qc::DW_VRModelOf (WID_LIGHTNING).bits ();
		ternary_77516 = QI (t4);
	}
	else
	{
		ternary_77516 = qstr::progs_v_plasma_mdl_vr.id ();
	}
	int want = ternary_77516;
	// VR_Test_Check(m == want, sprintf("%s: the %s hand drawn with %s (want %s)", xWhat, xHand == cVR_OffHand ? "off" : "main",
	t4 = QCPP_SEQ (m, want);
	// m, want));
	bi::sprintf (qstr::s_the_s_hand_drawn_with, xWhat, xHand == qk::cVR_OffHand ? qstr::off.id () : qstr::main.id (), m, want);
	qc::VR_Test_Check (t4, Str (QI (F (OFS_RETURN))));
}

// dwell/dw_test.qc:1717
void DW_CoexistRound (int p, float xLanceFirst)
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_CoexistRound);
	float t0;
	// string ord = xLanceFirst ? "A" : "B";
	int ord = xLanceFirst != 0.0f ? qstr::a.id () : qstr::b.id ();
	// float lanceHand = xLanceFirst ? cVR_MainHand : cVR_OffHand;
	float lanceHand = xLanceFirst != 0.0f ? qk::cVR_MainHand : qk::cVR_OffHand;
	// float plasmaHand = xLanceFirst ? cVR_OffHand : cVR_MainHand;
	float plasmaHand = xLanceFirst != 0.0f ? qk::cVR_OffHand : qk::cVR_MainHand;
	Ent (p).set (&qfields::vr_owned_vars, 0.0f);
	// if(xLanceFirst)
	if (xLanceFirst != 0.0f)
	{
		// DW_CoexistTake(p, lanceHand, toolgun_dw_lance, "Crystal Lance");
		qc::DW_CoexistTake (p, lanceHand, game::Fn (fnum::toolgun_dw_lance).num (), qstr::crystal_lance.id ());
		// DW_CoexistTake(p, plasmaHand, toolgun_upgrade_lg, "Plasma Gun");
		qc::DW_CoexistTake (p, plasmaHand, game::Fn (fnum::toolgun_upgrade_lg).num (), qstr::plasma_gun.id ());
		// DW_CoexistTake(p, plasmaHand, toolgun_upgrade_lg, "Plasma Gun");
	}
	else
	{
		qc::DW_CoexistTake (p, plasmaHand, game::Fn (fnum::toolgun_upgrade_lg).num (), qstr::plasma_gun.id ());
		// DW_CoexistTake(p, lanceHand, toolgun_dw_lance, "Crystal Lance");
		qc::DW_CoexistTake (p, lanceHand, game::Fn (fnum::toolgun_dw_lance).num (), qstr::crystal_lance.id ());
		// DW_CoexistCheck(p, lanceHand, TRUE, FALSE, sprintf("%s, both taken", ord));
	}
	bi::sprintf (qstr::s_both_taken, ord);
	qc::DW_CoexistCheck (p, lanceHand, 1.0f, 0.0f, QI (F (OFS_RETURN)));
	// DW_CoexistCheck(p, plasmaHand, FALSE, FALSE, sprintf("%s, both taken", ord));
	bi::sprintf (qstr::s_both_taken, ord);
	qc::DW_CoexistCheck (p, plasmaHand, 0.0f, 0.0f, QI (F (OFS_RETURN)));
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
	{
		const SelfScope selfScope {Ent (p)};
		float hs = qc::VR_FlatHolster_Hotspot (0.0f);
		// entity rec = VRGetEntWeaponInst(p, plasmaHand);
		int rec = qc::VRGetEntWeaponInst (Ent (p), plasmaHand).ofs ();
		// setHolsterWeapon(hs, WID_LIGHTNING);
		qc::setHolsterWeapon (game::self (), hs, WID_LIGHTNING);
		qc::setHolsterWeaponFlags (game::self (), hs, 0.0f);
		// setHolsterWeaponModel(hs, WeaponIdToModel(WID_LIGHTNING, 0));
		I (OFS_RETURN) = qc::WeaponIdToModel (WID_LIGHTNING, 0.0f).id ();
		qc::setHolsterWeaponModel (game::self (), hs, Str (QI (F (OFS_RETURN))));
		// VRSetEntHolsterWeaponInst(p, hs, rec);
		qc::VRSetEntHolsterWeaponInst (Ent (p), hs, Ent (rec));
		// VRSetEntWeaponInst(p, plasmaHand, world);
		qc::VRSetEntWeaponInst (Ent (p), plasmaHand, G->world);
		// VRGiveEntWeapon(p, plasmaHand, WID_FIST, 0, 0);
		qc::VRGiveEntWeapon (Ent (p), plasmaHand, 0.0f, 0.0f, 0.0f);
		// VRDrawHolsterWeapon(p, plasmaHand, hs);
		qc::VRDrawHolsterWeapon (game::self (), Ent (p), plasmaHand, hs);
	}
	// DW_CoexistCheck(p, plasmaHand, FALSE, FALSE, sprintf("%s, the Plasma Gun holstered and drawn", ord));
	bi::sprintf (qstr::s_the_plasma_gun_holstered_and, ord);
	qc::DW_CoexistCheck (p, plasmaHand, 0.0f, 0.0f, QI (F (OFS_RETURN)));
}

// dwell/dw_test.qc:1752
void DW_CoexistTest_Think ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_CoexistTest_Think);
	float ternary_77503, ternary_77504;
	int ternary;
	int p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	// dw_cx_frames++;
	G->dw_cx_frames = G->dw_cx_frames + 1.0f;
	// if(dw_cx_frames < 4)
	if (G->dw_cx_frames < 4.0f)
	{
		// (the next frame)
		game::self ().set (&qfields::nextthink, G->time + 0.00100000005f);
		return;
	}
	// float lanceFirst = dw_cx_phase == 0;
	float lanceFirst = G->dw_cx_phase == 0.0f;
	// string ord = lanceFirst ? "A" : "B";
	if (lanceFirst != 0.0f)
	{
		ternary = qstr::a.id ();
	}
	else
	{
		ternary = qstr::b.id ();
	}
	int ord = ternary;
	// DW_CoexistCheck(p, lanceFirst ? cVR_MainHand : cVR_OffHand, TRUE, TRUE, sprintf("%s, 4 frames on", ord));
	if (lanceFirst != 0.0f)
	{
		ternary_77503 = qk::cVR_MainHand;
	}
	else
	{
		ternary_77503 = qk::cVR_OffHand;
	}
	bi::sprintf (qstr::s_4_frames_on, ord);
	qc::DW_CoexistCheck (p, ternary_77503, 1.0f, 1.0f, QI (F (OFS_RETURN)));
	// DW_CoexistCheck(p, lanceFirst ? cVR_OffHand : cVR_MainHand, FALSE, TRUE, sprintf("%s, 4 frames on", ord));
	if (lanceFirst != 0.0f)
	{
		ternary_77504 = qk::cVR_OffHand;
	}
	else
	{
		ternary_77504 = qk::cVR_MainHand;
	}
	bi::sprintf (qstr::s_4_frames_on, ord);
	qc::DW_CoexistCheck (p, ternary_77504, 0.0f, 1.0f, QI (F (OFS_RETURN)));
	// if(dw_cx_phase == 0)
	if (G->dw_cx_phase == 0.0f)
	{
		// dw_cx_phase = 1;
		G->dw_cx_phase = 1.0f;
		// dw_cx_frames = 0;
		G->dw_cx_frames = 0.0f;
		// DW_CoexistRound(p, FALSE);
		qc::DW_CoexistRound (p, 0.0f);
		game::self ().set (&qfields::nextthink, G->time + 0.00100000005f);
		return;
	}
	{
		const SelfScope selfScope {Ent (p)};
		// VRGiveEntWeapon(p, cVR_MainHand, WID_FIST, 0, 0);
		qc::VRGiveEntWeapon (Ent (p), qk::cVR_MainHand, 0.0f, 0.0f, 0.0f);
		// VRGiveEntWeapon(p, cVR_OffHand, WID_FIST, 0, 0);
		qc::VRGiveEntWeapon (Ent (p), qk::cVR_OffHand, 0.0f, 0.0f, 0.0f);
	}
	bi::remove (G->self);
	qc::VR_Test_Verdict ();
}

// dwell/dw_test.qc:1783
void DW_CoexistTest (int p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::DW_CoexistTest);
	// VR_Test_BeginFlags("dwcoexist", VR_TEST_LOUD);
	qc::VR_Test_BeginFlags (qstr::dwcoexist, qk::VR_TEST_LOUD);
	// if(!DW_Data() || !VR_Has("progs/v_plasma.mdl"))
	if (!qc::DW_Data () || !qc::VR_Has (qstr::progs_v_plasma_mdl))
	{
		// VR_Test_Check(FALSE, sprintf("Dwell's data (%g) and AD's Plasma Gun model (%g) here", DW_Data(),
		// VR_Has("progs/v_plasma.mdl")));
		float t0 = qc::DW_Data ();
		F (OFS_RETURN) = qc::VR_Has (qstr::progs_v_plasma_mdl);
		bi::sprintf (qstr::dwell_s_data_g_and_ad, t0, F (OFS_RETURN));
		qc::VR_Test_Check (0.0f, Str (QI (F (OFS_RETURN))));
		qc::VR_Test_Verdict ();
		return;
	}
	qc::VR_WeaponUtil_EntAddWeapon (Ent (p), WID_LIGHTNING);
	Ent (p).set (&qfields::ammo_cells, 100.0f);
	int t = bi::spawn ().ofs ();
	// dw_cx_phase = 0;
	G->dw_cx_phase = 0.0f;
	// dw_cx_frames = 0;
	G->dw_cx_frames = 0.0f;
	// DW_CoexistRound(p, TRUE);
	qc::DW_CoexistRound (p, 1.0f);
	// t.think = DW_CoexistTest_Think;
	Ent (t).set (&qfields::think, game::Fn (fnum::DW_CoexistTest_Think));
	Ent (t).set (&qfields::nextthink, G->time + 0.00100000005f);
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).

#endif // QVR_TESTS
