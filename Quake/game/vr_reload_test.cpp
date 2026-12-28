// vr_reload_test.cpp -- the game code of QuakeC's vr_reload_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/vr_reload.h"
#include "decls/combat.h"
#include "decls/vr.h"
#include "decls/vr_carry.h"
#include "decls/vr_util.h"
#include "decls/vr_wpnholster.h"
#include "gview/vr_reload_test.h"
#include "game_fields.h"
#include "game_ent.h"
#include "vr_mpwpnhands.h"

#ifdef QVR_TESTS

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int classname = 28;
constexpr int vr_mag_seated0 = 1856;
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_Reload_Check = 1490;
constexpr int VR_Reload_TestHeld = 1491;
constexpr int VR_Reload_TestReport = 1492;
constexpr int VR_Reload_TestSetup = 1493;
constexpr int VR_Reload_TestTakeMag = 1494;
constexpr int VR_Reload_TestTake = 1495;
constexpr int VR_Reload_TestLoose = 1496;
constexpr int VR_Reload_SsgSelfTest = 1497;
constexpr int VR_Reload_MagSelfTest = 1498;
constexpr int VR_Reload_SelfTest = 1499;
constexpr int VR_Reload_TestLoosePlace = 1500;
constexpr int VR_Reload_TestLooseReport = 1501;
constexpr int VR_Reload_TestLyingGun = 1502;
constexpr int VR_Reload_TestLying = 1503;
constexpr int VR_Reload_TestBoxNearest = 1504;
constexpr int VR_Reload_TestSegDist = 1505;
constexpr int VR_Reload_TestHeldShape = 1506;
constexpr int VR_Reload_TestHeldAt = 1507;
constexpr int VR_Reload_TestReinsert = 1508;
constexpr int VR_Reload_TestMagNailsLayout = 1511;
constexpr int VR_Reload_MagNailsLayout = 1512;
constexpr int VR_Reload_TestMagForceGrab = 1514;
constexpr int VR_Reload_TestPouchCatchWatch = 1515;
constexpr int VR_Reload_TestPouchCatchNext = 1516;
constexpr int VR_Reload_TestPouchCatchEject = 1517;
constexpr int VR_Reload_TestPouchCatch = 1518;
constexpr int VR_Reload_TestStartGun = 1519;
constexpr int VR_Reload_Test = 1520;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm a_hard_bump_only_knocks_the {54881}; // "a hard bump only knocks the old one out (the new one stil..."
constexpr game::StrImm a_nailgun_s_magazine {54921}; // "a nailgun's magazine"
constexpr game::StrImm a_pair_into_a_gun_with {54909}; // "a pair into a gun with two places: magazine %g (want 8), ..."
constexpr game::StrImm a_pair_into_a_gun_with_2 {54911}; // "a pair into a gun with one place: magazine %g (want 8), o..."
constexpr game::StrImm a_pair_with_two_places {54910}; // "a pair with two places"
constexpr game::StrImm a_part_used_magazine_put_back {54873}; // "a part-used magazine put back: %g nails (want 36)"
constexpr game::StrImm a_round_of_g {54843}; // "a round of %g"
constexpr game::StrImm an_axe_in_the_other_hand {54922}; // "an axe in the other hand: the last kind still"
constexpr game::StrImm and_put_back_g_shells_want {54903}; // "and put back: %g shells (want 12)"
constexpr game::StrImm another_pair {54913}; // "another pair"
constexpr game::StrImm back_to_shells_kind_g_g {54923}; // "back to shells: kind %g, %g shells"
constexpr game::StrImm both_barrels_fired_two_spent_shells {54855}; // "both barrels fired: two spent shells stay in (no reload)"
constexpr game::StrImm both_hands_empty {55028}; // "both hands empty"
constexpr game::StrImm both_into_the_gun_magazine_g {54914}; // "both into the gun: magazine %g (want 2)"
constexpr game::StrImm break_open_off_it_reloads_as {54865}; // "Break Open off: it reloads as before (magazine %g, %g she..."
constexpr game::StrImm broken_open_open_empty_the_live {54859}; // "broken open: open, empty, the live shell thrown out (%g l..."
constexpr game::StrImm brought_back_to_the_well_seated {54883}; // "brought back to the well: seated (the gun holds %g, want 24)"
constexpr game::StrImm changelevel {55039}; // "changelevel:"
constexpr game::StrImm clearance_g_held_just_inside_stays {54978}; // "clearance %g: held just inside stays fresh"
constexpr game::StrImm clearance_g_held_just_outside_rearms {54979}; // "clearance %g: held just outside rearms"
constexpr game::StrImm clearance_g_loose_inside_stays_fresh {54980}; // "clearance %g: loose inside stays fresh"
constexpr game::StrImm clearance_g_loose_outside_rearms {54981}; // "clearance %g: loose outside rearms"
constexpr game::StrImm closed_two_loaded {54861}; // "closed: two loaded"
constexpr game::StrImm delay_g_out_g_s_ago {54992}; // "delay %g, out %g s ago, kept close: %s"
constexpr game::StrImm drawn {55034}; // "drawn:"
constexpr game::StrImm drawn_loaded_g_of_g {55031}; // "drawn loaded: %g of %g"
constexpr game::StrImm dropped_from_above {54963}; // "dropped from above"
constexpr game::StrImm dropped_lying_about_force_grabbable_g {54900}; // "dropped: lying about (force grabbable), %g shells (want 1..."
constexpr game::StrImm ejected_the_gun_empty_no_magazine {54867}; // "ejected: the gun empty, no magazine; a magazine of %g lyi..."
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm empty_falls_past_past_g_reserve {55011}; // "empty: falls past (past %g), reserve %g -> %g"
constexpr game::StrImm empty_hands_after_the_super_shotgun {54924}; // "empty hands after the super shotgun: a shell"
constexpr game::StrImm empty_hands_the_last_kind_a {54920}; // "empty hands: the last kind, a nailgun magazine"
constexpr game::StrImm fired {55036}; // "fired:"
constexpr game::StrImm g {54991}; // "%g"
constexpr game::StrImm hip_holsters_the_holster_reload_fills {54927}; // "hip holsters: the holster reload fills it (magazine %g, %..."
constexpr game::StrImm hip_holsters_the_nailgun_reloads_at {54931}; // "hip holsters: the nailgun reloads at a holster as before ..."
constexpr game::StrImm hip_holsters_the_shotgun_doesn_t {54926}; // "hip holsters: the shotgun doesn't load by hand"
constexpr game::StrImm holster_3_weapon_g_clip_g {55024}; // "holster 3 weapon %g clip %g; main hand weapon %g clip %g;..."
constexpr game::StrImm immersive_no_holster_or_button_reload {54928}; // "immersive: no holster or button reload for the shotgun"
constexpr game::StrImm immersive_no_holster_or_button_reload_2 {
    54930}; // "immersive: no holster or button reload for the nailgun (m..."
constexpr game::StrImm immersive_the_shotgun_loads_by_hand {54891}; // "immersive: the shotgun loads by hand, the super shotgun d..."
constexpr game::StrImm immersive_the_super_shotgun_loads_by {54854}; // "immersive: the super shotgun loads by hand (shut)"
constexpr game::StrImm immersive_the_super_shotgun_reloads_as {
    54929}; // "immersive: the super shotgun reloads as before (magazine ..."
constexpr game::StrImm it_doesn_t_fit_the_nailgun {54887}; // "it doesn't fit the nailgun"
constexpr game::StrImm its_own_magazine {54886}; // "its own magazine"
constexpr game::StrImm its_own_magazine_is_full_g {55026}; // "its own magazine is full: %g of %g"
constexpr game::StrImm load_magazine_g_want_1_the {54894}; // "load: magazine %g (want 1), the hand empty, 19 shells"
constexpr game::StrImm load_point_v_way_in_v {54954}; // "load point %v (way in %v, opening %v)\n"
constexpr game::StrImm loaded {54971}; // "loaded"
constexpr game::StrImm loaded_until_full_magazine_g_want {54895}; // "loaded until full: magazine %g (want 8), %g shells (want 12)"
constexpr game::StrImm loose_clearing_one_gun_cannot_rearm {54985}; // "loose: clearing one gun cannot rearm inside the other gun"
constexpr game::StrImm loose_spatial_clearance_does_not_bypass {54989}; // "loose: spatial clearance does not bypass eject cooldown"
constexpr game::StrImm main_hand_weapon_g_clip_g {54849}; // "main hand weapon %g clip %g holds %s, main mag %g\n"
constexpr game::StrImm may_seat {54993}; // "may seat"
constexpr game::StrImm n0 {53525}; // "0"
constexpr game::StrImm n1 {54853}; // "1"
constexpr game::StrImm n1_2 {54936}; // "-1"
constexpr game::StrImm n2 {54925}; // "2"
constexpr game::StrImm n3 {54890}; // "3"
constexpr game::StrImm n4 {54990}; // "4"
constexpr game::StrImm n40_units_aside_falls_past_past {55014}; // "40 units aside: falls past (past %g), reserve %g -> %g"
constexpr game::StrImm nailgun_a_magazine_in_loaded_by {54866}; // "nailgun: a magazine in, loaded by hand"
constexpr game::StrImm newgame {55029}; // "newgame:"
constexpr game::StrImm not_loaded {54972}; // "not loaded"
constexpr game::StrImm not_seated_in_the_same_touch {54882}; // "not seated in the same touch"
constexpr game::StrImm nothing {54842}; // "nothing"
constexpr game::StrImm off_no_magazines {54932}; // "off: no magazines"
constexpr game::StrImm one_chamber_free_a_pair_one {54864}; // "one chamber free, a pair: one in, the other stays in the ..."
constexpr game::StrImm one_chamber_loaded_the_pouch_gives {54862}; // "one chamber loaded: the pouch gives a single shell"
constexpr game::StrImm one_place_left_in_the_tube {54904}; // "one place left in the tube: a single shell, not a pair"
constexpr game::StrImm one_shell_left_a_single_one {54915}; // "one shell left: a single one, not a pair"
constexpr game::StrImm one_shot_fired_from_the_magazine {55035}; // "one shot fired from the magazine: %g of %g"
constexpr game::StrImm open_the_pair_in_the_chambers {54860}; // "open, the pair in the chambers: both loaded"
constexpr game::StrImm option_off_falls_past_past_g {55012}; // "option off: falls past (past %g), reserve %g -> %g"
constexpr game::StrImm override_global_3_the_shotgun_follows {54937}; // "override: global 3, the shotgun follows it, the nailgun (..."
constexpr game::StrImm override_no_holster_reload_for_the {54935}; // "override: no holster reload for the shotgun (by hand)"
constexpr game::StrImm override_the_nailgun_2_reloads_at {54938}; // "override: the nailgun (2) reloads at the hip, no magazine..."
constexpr game::StrImm override_the_nailgun_reloads_at_the {54934}; // "override: the nailgun reloads at the hip (magazine %g, wa..."
constexpr game::StrImm override_the_shotgun_3_loads_by {54933}; // "override: the shotgun (3) loads by hand, the nailgun foll..."
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm pouchcatch {55020}; // "pouchcatch"
constexpr game::StrImm progs_vr_mag_light_mdl {54698}; // "progs/vr_mag_light.mdl"
constexpr game::StrImm progs_vr_mag_nail_mdl {54696}; // "progs/vr_mag_nail.mdl"
constexpr game::StrImm progs_vr_mag_snail_mdl {54697}; // "progs/vr_mag_snail.mdl"
constexpr game::StrImm proximity_grenade {54665}; // "proximity_grenade"
constexpr game::StrImm pulled_out_into_the_hand_10 {54872}; // "pulled out into the hand: 10 in it"
constexpr game::StrImm put_back_g_shells_want_12 {54898}; // "put back: %g shells (want 12), the hand empty"
constexpr game::StrImm reload {54733}; // "reload"
constexpr game::StrImm reload_fail_reinsertion_test_needs {54974}; // "reload: FAIL reinsertion test needs immersive reloading\n"
constexpr game::StrImm reload_fail_s_nl {54841}; // "reload: FAIL %s\n"
constexpr game::StrImm reload_laid_out_a_s_magazine {55002}; // "reload: laid out a %s magazine of %g (frame %g)\n"
constexpr game::StrImm reload_loose_s_1f_units_from {54948}; // "reload: loose %s %.1f units from the load point (%.1f out..."
constexpr game::StrImm reload_lying_s_g_clip_g {54953}; // "reload: lying %s (%g): clip %g mag %g open %g, "
constexpr game::StrImm reload_lying_s_g_rounds_frame {55006}; // "reload: lying %s, %g rounds, frame %g (want %g)\n"
constexpr game::StrImm reload_magforcegrab {55008}; // "reload magforcegrab"
constexpr game::StrImm reload_magnails {54995}; // "reload magnails"
constexpr game::StrImm reload_magnails_lying_g_magazines_g {55007}; // "reload magnails lying: %g magazines, %g wrong\n"
constexpr game::StrImm reload_mode_g_immersive_g_shells {54844}; // "reload: mode %g (immersive %g), shells %g nails %g cells ..."
constexpr game::StrImm reload_no_gun_lying_about_that {54951}; // "reload: no gun lying about that loads by hand\n"
constexpr game::StrImm reload_off_hand_weapon_g_clip {54848}; // "reload: off hand weapon %g clip %g mag %g holds %s | "
constexpr game::StrImm reload_pass_s_nl {54840}; // "reload: PASS %s\n"
constexpr game::StrImm reload_reinsertion {54973}; // "reload reinsertion"
constexpr game::StrImm reload_rockets_g_multi_rockets_g {54846}; // "reload: rockets %g multi-rockets %g, %g rounds lying abou..."
constexpr game::StrImm reload_s_held_at_the_load {54968}; // "reload: %s held at the load point %s: %s\n"
constexpr game::StrImm reload_s_held_at_the_lying {54957}; // "reload: %s held at the lying %s's load point\n"
constexpr game::StrImm reload_s_placed_loose_at_the {54961}; // "reload: %s placed loose at the lying %s (%s)\n"
constexpr game::StrImm reload_s_placed_loose_way_g {54947}; // "reload: %s placed loose (way %g): %.1f units from the loa..."
constexpr game::StrImm reload_s_shot_shots_meet_it {55046}; // "reload: %s shot (shots meet it %g)\n"
constexpr game::StrImm reload_the_held_s_from_the {54966}; // "reload: the held %s from the magazine: shape %.2f box %.2..."
constexpr game::StrImm reload_the_lying_s_s_body {54952}; // "reload: the lying %s's body %g units from a point in its ..."
constexpr game::StrImm reload_the_main_hand_holds_no {54956}; // "reload: the main hand holds no round\n"
constexpr game::StrImm reload_the_main_hand_holds_no_2 {54965}; // "reload: the main hand holds no prop\n"
constexpr game::StrImm reload_the_main_hand_holds_no_3 {54967}; // "reload: the main hand holds no round (or the off hand no ..."
constexpr game::StrImm reload_the_main_hand_isn_t {55040}; // "reload: the main hand isn't empty\n"
constexpr game::StrImm reload_the_main_hand_took_a {54955}; // "reload: the main hand took a round from the pouch\n"
constexpr game::StrImm reload_the_off_hand_holds_no {54939}; // "reload: the off hand holds no gun that loads by hand (or ..."
constexpr game::StrImm reload_the_off_hand_holds_no_2 {55041}; // "reload: the off hand holds no gun that loads by hand (imm..."
constexpr game::StrImm reload_the_off_hand_holds_no_3 {55042}; // "reload: the off hand holds no gun for it\n"
constexpr game::StrImm reload_the_off_hand_holds_no_4 {55048}; // "reload: the off hand holds no super shotgun shut (immersi..."
constexpr game::StrImm reload_the_off_hand_holds_no_5 {55049}; // "reload: the off hand holds no nailgun, super nailgun or t..."
constexpr game::StrImm reload_the_off_hand_s_gun {54950}; // "reload: the off hand's gun (%g) let go of\n"
constexpr game::StrImm reload_the_off_hand_s_gun_2 {55045}; // "reload: the off hand's gun has no magazine in (immersive ..."
constexpr game::StrImm reload_the_off_hand_s_gun_3 {55050}; // "reload: the off hand's gun on its other ammo (%g), its ma..."
constexpr game::StrImm reload_the_off_hand_s_load {54949}; // "reload: the off hand's load point %v, its axis %v, its op..."
constexpr game::StrImm reload_the_player_reloads_g_flatscreen {54845}; // "reload: the player reloads %g (flatscreen %g)\n"
constexpr game::StrImm reload_the_super_shotgun_open_g {54847}; // "reload: the super shotgun open %g spent %g\n"
constexpr game::StrImm reserve_full_falls_past_past_g {55013}; // "reserve full: falls past (past %g), reserve %g -> %g"
constexpr game::StrImm s_g_left_want_g_a {54851}; // "%s: %g left (want %g), a magazine of %g in the hand (want..."
constexpr game::StrImm s_g_shells_left_want_g {54852}; // "%s: %g shells left (want %g), a round of %g in the hand (..."
constexpr game::StrImm s_magazine_of_g_lying_force {55009}; // "%s magazine of %g lying: force grab %g, picked when aimed..."
constexpr game::StrImm s_s_magazine_of_g_ejected {55001}; // "%s's magazine of %g ejected loose: frame %g (want %g)"
constexpr game::StrImm s_s_magazine_of_g_in {54997}; // "%s's magazine of %g: in the hand frame %g, let go of %g (..."
constexpr game::StrImm seated_5 {54875}; // "seated: 5"
constexpr game::StrImm seated_the_gun_holds_g_want {54870}; // "seated: the gun holds %g (want 24), the hand empty"
constexpr game::StrImm shut_its_chambers_take_nothing_the {54857}; // "shut, its chambers take nothing (the can't click)"
constexpr game::StrImm sideways {54964}; // "sideways"
constexpr game::StrImm startgun {55022}; // "startgun"
constexpr game::StrImm startgun_step_g_flat_g_holsters {55023}; // "startgun: step %g: flat %g holsters %g; "
constexpr game::StrImm stays_fresh {54994}; // "stays fresh"
constexpr game::StrImm super_nailgun_a_magazine_of_36 {54885}; // "super nailgun: a magazine of 36"
constexpr game::StrImm take {54893}; // "take"
constexpr game::StrImm take_a_magazine {54869}; // "take a magazine"
constexpr game::StrImm take_a_magazine_for_the_bump {54876}; // "take a magazine for the bump"
constexpr game::StrImm take_a_taped_pair {54907}; // "take a taped pair"
constexpr game::StrImm take_to_drop {54899}; // "take to drop"
constexpr game::StrImm take_with_the_gun_full {54896}; // "take with the gun full"
constexpr game::StrImm taken_again_by_hand {54902}; // "taken again by hand"
constexpr game::StrImm taken_by_a_hand_no_longer {55015}; // "taken by a hand: no longer falling in (gone %g)"
constexpr game::StrImm test {54850}; // "test"
constexpr game::StrImm test_nails {54996}; // "test nails"
constexpr game::StrImm test_pull {54871}; // "test pull"
constexpr game::StrImm test_step_15 {55047}; // "test step 15"
constexpr game::StrImm test_step_30 {55043}; // "test step 30"
constexpr game::StrImm test_step_6 {55044}; // "test step 6"
constexpr game::StrImm the_cell_seated_36_cells_in {54889}; // "the cell seated: 36 cells in the thunderbolt"
constexpr game::StrImm the_ejected_magazine_can_be_force {54868}; // "the ejected magazine can be force grabbed"
constexpr game::StrImm the_empty_pouch_gives_nothing {54916}; // "the empty pouch gives nothing"
constexpr game::StrImm the_force_grab_finds_it_eligible {54901}; // "the force grab finds it eligible"
constexpr game::StrImm the_full_gun_takes_nothing_the {54897}; // "the full gun takes nothing: the shell stays in the hand"
constexpr game::StrImm the_holster_is_empty {55032}; // "the holster is empty"
constexpr game::StrImm the_level_change_kept_the_magazine {55037}; // "the level change kept the magazine: %g of %g"
constexpr game::StrImm the_main_hand_drew_the_shotgun {55030}; // "the main hand drew the shotgun"
constexpr game::StrImm the_old_magazine_5_knocked_out {54884}; // "the old magazine (5) knocked out, lying about"
constexpr game::StrImm the_pair_s_model {54908}; // "the pair's model"
constexpr game::StrImm the_pair_s_other_shell_put {54912}; // "the pair's other shell put back: %g shells (want 9)"
constexpr game::StrImm the_pouch_gives_shells_for_the {54892}; // "the pouch gives shells for the off hand's shotgun"
constexpr game::StrImm the_pouch_is_reported {55021}; // "the pouch is reported"
constexpr game::StrImm the_pouch_shows_nailgun_magazines_kind {
    54919}; // "the pouch shows nailgun magazines (kind %g, want 2), 30 n..."
constexpr game::StrImm the_reserve_as_it_was_g {55033}; // "the reserve as it was: %g shells"
constexpr game::StrImm the_reserve_holds_the_rest_g {55027}; // "the reserve holds the rest: %g shells (%g)"
constexpr game::StrImm the_reserve_short_a_magazine_of {54874}; // "the reserve short: a magazine of 5"
constexpr game::StrImm the_reserve_topped_up_to_25 {55038}; // "the reserve topped up to 25 as Quake's: %g shells"
constexpr game::StrImm the_right_hip_holster_holds_the {55025}; // "the right hip holster holds the shotgun"
constexpr game::StrImm the_right_way {54969}; // "the right way"
constexpr game::StrImm the_single_shell_into_the_free {54863}; // "the single shell into the free chamber: both loaded"
constexpr game::StrImm the_single_shell_into_the_gun {54906}; // "the single shell into the gun with one place: magazine %g..."
constexpr game::StrImm the_single_shell_s_model {54905}; // "the single shell's model"
constexpr game::StrImm the_super_shotgun_always_a_taped {54856}; // "the super shotgun: always a taped pair"
constexpr game::StrImm the_super_shotgun_doesn_t_take {54918}; // "the super shotgun doesn't take them by hand"
constexpr game::StrImm the_super_shotgun_shells_all_the {54917}; // "the super shotgun: shells all the same"
constexpr game::StrImm the_test {54858}; // "the test"
constexpr game::StrImm the_wrong_way_round {54970}; // "the wrong way round"
constexpr game::StrImm thrown_weapon {53762}; // "thrown_weapon"
constexpr game::StrImm thunderbolt_a_cell_of_36 {54888}; // "thunderbolt: a cell of 36"
constexpr game::StrImm too_slow_for_a_bump_nothing {54877}; // "too slow for a bump: nothing changes"
constexpr game::StrImm tossed_in {54962}; // "tossed in"
constexpr game::StrImm vr_mock_hand_to_main_g {55019}; // "vr_mock_hand_to main %g %g %g\n"
constexpr game::StrImm vr_reload_mode {52933}; // "vr_reload_mode"
constexpr game::StrImm vr_reload_mode_nail {52937}; // "vr_reload_mode_nail"
constexpr game::StrImm vr_reload_mode_shot {52942}; // "vr_reload_mode_shot"
constexpr game::StrImm vr_reload_mode_sshot {52944}; // "vr_reload_mode_sshot"
constexpr game::StrImm vr_reload_pouch_catch {52959}; // "vr_reload_pouch_catch"
constexpr game::StrImm vr_reload_reinsert_clearance {52978}; // "vr_reload_reinsert_clearance"
constexpr game::StrImm vr_reload_reinsert_time {52979}; // "vr_reload_reinsert_time"
constexpr game::StrImm vr_reload_shell_pairs {52980}; // "vr_reload_shell_pairs"
constexpr game::StrImm vr_reload_ssg_break {52982}; // "vr_reload_ssg_break"
constexpr game::StrImm with_rounds_into_the_pouch_gone {55010}; // "with rounds: into the pouch (gone %g), reserve %g -> %g; ..."
} // namespace qstr
using game::Ent;
using game::FnFrame;
using game::SelfScope;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// vr_reload_test.qc:19
void VR_Reload_Check (float xOk, Str xWhat)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_Check);
	// if(xOk)
	if (xOk != 0.0f)
	{
		// VR_Test_Count(TRUE);
		qc::VR_Test_Count (1.0f);
		// bprint(sprintf("reload: PASS %s\n", xWhat));
		bi::bprint (bi::sprintf (qstr::reload_pass_s_nl, xWhat));
		// };
		return;
	}
	// VR_Test_Count(FALSE);
	qc::VR_Test_Count (0.0f);
	// bprint(sprintf("reload: FAIL %s\n", xWhat));
	bi::bprint (bi::sprintf (qstr::reload_fail_s_nl, xWhat));
	// };
}

// vr_reload_test.qc:33
Str VR_Reload_TestHeld (Ent self, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_TestHeld);
	float t0;
	int r;
	// entity r = VR_Carry_Held(self, xHand);
	r = qc::VR_Carry_Held (self, xHand).ofs ();
	// if(r == world)
	if (r == G->world.ofs ())
	{
		// return "nothing";
		return qstr::nothing;
	}
	// if(VR_Reload_IsRound(r))
	t0 = qc::VR_Reload_IsRound (Ent (r)) != 0.0f;
	if (QI (t0))
	{
		// return sprintf("a round of %g", r.vr_ammo_count);
		return bi::sprintf (qstr::a_round_of_g, E (r)->vr_ammo_count);
	}
	// return r.classname;
	return E (r)->classname;
}

// vr_reload_test.qc:49
void VR_Reload_TestReport (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_TestReport);
	float loose, ternary, mines, f, t2, t5, t8, t10, t11, t12, t13, t15;
	int e, ssg, ternary_77505, t0, t6, t9;
	// float loose = 0;
	loose = 0.0f;
	// entity e = find(world, classname, VR_RELOAD_CLASS);
	e = bi::find (G->world, fld::classname, Str (G->VR_RELOAD_CLASS_)).ofs ();
	// while(e)
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		// loose = loose + (e.carry_player == world ? 1 : 0);
		if (E (e)->carry_player == G->world)
		{
			ternary = 1.0f;
		}
		else
		{
			ternary = 0.0f;
		}
		loose = loose + ternary;
		// e = find(e, classname, VR_RELOAD_CLASS);
		e = bi::find (Ent (e), fld::classname, Str (G->VR_RELOAD_CLASS_)).ofs ();
	}
	// }
	// cvar_hget(cvarh_vr_reload_mode), VR_Reload_Immersive(), self.ammo_shells, self.ammo_nails, self.ammo_cells, loose));
	t0 = QI (qbi::cvar_hget (G->cvarh_vr_reload_mode));
	F (OFS_RETURN) = qc::VR_Reload_Immersive ();
	bi::bprint (bi::sprintf (qstr::reload_mode_g_immersive_g_shells,
	                         t0,
	                         F (OFS_RETURN),
	                         self->ammo_shells,
	                         self->ammo_nails,
	                         self->ammo_cells,
	                         loose));
	// bprint(sprintf("reload: the player reloads %g (flatscreen %g)\n", VRIsWeaponReloadingEnabled(self), VR_FlatPlay(self)));
	t0 = QI (qc::VRIsWeaponReloadingEnabled (self));
	F (OFS_RETURN) = qc::VR_FlatPlay (self);
	bi::bprint (bi::sprintf (qstr::reload_the_player_reloads_g_flatscreen, t0, F (OFS_RETURN)));
	// float mines = 0; // (Hipnotic's proximity mines out: a pouch's proximity grenade let go of armed is one)
	mines = 0.0f;
	// e = find(world, classname, "proximity_grenade");
	e = bi::find (G->world, fld::classname, qstr::proximity_grenade).ofs ();
	// while(e)
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		// mines++;
		mines = mines + 1.0f;
		// e = find(e, classname, "proximity_grenade");
		e = bi::find (Ent (e), fld::classname, qstr::proximity_grenade).ofs ();
	}
	// }
	// self.ammo_rockets, self.ammo_multi_rockets, VR_Reload_TestLoose(), self.vr_pouch_kind, self.vr_pouch_count, mines,
	F (OFS_RETURN) = qc::VR_Reload_TestLoose ();
	// self.health));
	bi::bprint (bi::sprintf (qstr::reload_rockets_g_multi_rockets_g,
	                         self->ammo_rockets,
	                         self->ammo_multi_rockets,
	                         F (OFS_RETURN),
	                         self->vr_pouch_kind,
	                         self->vr_pouch_count,
	                         mines,
	                         self->health));
	// float f = VRGetEntWeaponFlags(self, cVR_OffHand);
	t2 = self->weaponflags2;
	f = (self->weaponflags * 0.0f) + t2;
	// string ssg = VRGetEntWeapon(self, cVR_OffHand) == WID_SUPER_SHOTGUN ? sprintf("reload: the super shotgun open %g spent %g\n",
	t5 = self->weapon2;
	if (((self->weapon * 0.0f) + t5) == 5.0f)
	{
		// !!(f & QVR_WPNFLAG_SSG_OPEN), VR_Reload_SsgSpentOf(f)) : "";
		t6 = QI (!(!(float)((int)f & (int)qk::QVR_WPNFLAG_SSG_OPEN)));
		F (OFS_RETURN) = qc::VR_Reload_SsgSpentOf (f);
		t6 = QI (bi::sprintf (qstr::reload_the_super_shotgun_open_g, t6, F (OFS_RETURN)).bits ());
		ternary_77505 = t6;
	}
	else
	{
		ternary_77505 = qstr::empty.id ();
	}
	ssg = ternary_77505;
	// VRGetEntWeapon(self, cVR_OffHand), VRGetEntWeaponClip(self, cVR_OffHand),
	t8 = self->weapon2;
	t9 = QI ((self->weapon * 0.0f) + t8);
	F (OFS_RETURN) = qc::VRGetEntWeaponClip (self, qk::cVR_OffHand);
	// !(f & QVR_WPNFLAG_NOMAG), VR_Reload_TestHeld(cVR_OffHand)));
	t10 = !(float)((int)f & (int)qk::QVR_WPNFLAG_NOMAG);
	t11 = F (OFS_RETURN);
	bi::bprint (
	    bi::sprintf (qstr::reload_off_hand_weapon_g_clip, t9, t11, t10, qc::VR_Reload_TestHeld (self, qk::cVR_OffHand).bits ()));
	// VRGetEntWeapon(self, cVR_MainHand), VRGetEntWeaponClip(self, cVR_MainHand), VR_Reload_TestHeld(cVR_MainHand),
	t9 = QI (self->weapon);
	t12 = QF (t9) + (self->weapon2 * 0.0f);
	t11 = qc::VRGetEntWeaponClip (self, qk::cVR_MainHand);
	// !(VRGetEntWeaponFlags(self, cVR_MainHand) & QVR_WPNFLAG_NOMAG)));
	t15 = qc::VR_Reload_TestHeld (self, qk::cVR_MainHand).bits ();
	t13 = self->weaponflags;
	bi::bprint (bi::sprintf (qstr::main_hand_weapon_g_clip_g,
	                         t12,
	                         t11,
	                         t15,
	                         float (!(float)((int)(t13 + (self->weaponflags2 * 0.0f)) & (int)qk::QVR_WPNFLAG_NOMAG))));
	// bprint(ssg);
	bi::bprint (Str (ssg));
	// };
}

// vr_reload_test.qc:87
void VR_Reload_TestSetup (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_TestSetup);
	float t2;
	int held, t3;
	// if(VRGetEntWeapon(self, cVR_OffHand) != WID_SHOTGUN)
	t2 = self->weapon2;
	if (((self->weapon * 0.0f) + t2) != 4.0f)
	{
		// VR_WeaponUtil_EntAddWeapon(self, WID_SHOTGUN);
		qc::VR_WeaponUtil_EntAddWeapon (self, 4.0f);
		// VRGiveEntWeapon(self, cVR_OffHand, WID_SHOTGUN, 0, 0);
		qc::VRGiveEntWeapon (self, qk::cVR_OffHand, 4.0f, 0.0f, 0.0f);
	}
	// entity held = VR_Carry_Held(self, cVR_MainHand);
	held = qc::VR_Carry_Held (self, qk::cVR_MainHand).ofs ();
	// if(held != world)
	if (held != G->world.ofs ())
	{
		// VR_Hand_Release(self, cVR_MainHand, "test");
		qc::VR_Hand_Release (self, qk::cVR_MainHand, qstr::test);
		// held.carry_player = world;
		Ent (held).set (&qfields::carry_player, G->world);
		// remove(held);
		bi::remove (Ent (held));
	}
	// if(VRGetEntWeapon(self, cVR_MainHand) != WID_FIST)
	t3 = QI (self->weapon);
	if ((QF (t3) + (self->weapon2 * 0.0f)) != 0.0f)
	{
		// VRGiveEntWeapon(self, cVR_MainHand, WID_FIST, 0, 0);
		qc::VRGiveEntWeapon (self, qk::cVR_MainHand, 0.0f, 0.0f, 0.0f);
	}
	// };
}

// vr_reload_test.qc:108
Ent VR_Reload_TestTakeMag (float xLeft, float xCount, Str xWhat)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_TestTakeMag);
	float count, ternary, left, ternary_77506, t0;
	int r;
	// VR_Reload_Take(cVR_MainHand);
	qc::VR_Reload_Take (qk::cVR_MainHand);
	// entity r = VR_Carry_Held(self, cVR_MainHand);
	r = qc::VR_Carry_Held (G->self, qk::cVR_MainHand).ofs ();
	// float count = (r != world && r.vr_ammo_wid) ? r.vr_ammo_count : -1;
	if ((r != G->world.ofs ()) && E (r)->vr_ammo_wid)
	{
		ternary = E (r)->vr_ammo_count;
	}
	else
	{
		ternary = -1.0f;
	}
	count = ternary;
	// float left = r != world ? VR_AmmoUtil_GetAmmoCountByAmmoId(self, r.vr_ammo_aid) : -1;
	if (r != G->world.ofs ())
	{
		t0 = qc::VR_AmmoUtil_GetAmmoCountByAmmoId (G->self, E (r)->vr_ammo_aid);
		ternary_77506 = t0;
	}
	else
	{
		ternary_77506 = -1.0f;
	}
	left = ternary_77506;
	// VR_Reload_Check(left == xLeft && count == xCount,
	t0 = (left == xLeft) && (count == xCount);
	// sprintf("%s: %g left (want %g), a magazine of %g in the hand (want %g)", xWhat, left, xLeft, count, xCount));
	bi::sprintf (qstr::s_g_left_want_g_a, xWhat, left, xLeft, count, xCount);
	qc::VR_Reload_Check (t0, Str (QI (F (OFS_RETURN))));
	// return r;
	return Ent (r);
}

// vr_reload_test.qc:120
Ent VR_Reload_TestTake (float xShells, float xCount, Str xWhat)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_TestTake);
	const Ent self = game::self ();
	float count, ternary, t0;
	int r;
	// VR_Reload_Take(cVR_MainHand);
	qc::VR_Reload_Take (qk::cVR_MainHand);
	// entity r = VR_Carry_Held(self, cVR_MainHand);
	r = qc::VR_Carry_Held (G->self, qk::cVR_MainHand).ofs ();
	// float count = (r != world && VR_Reload_IsRound(r)) ? r.vr_ammo_count : 0;
	if (r != G->world.ofs () && qc::VR_Reload_IsRound (Ent (r)))
	{
		ternary = E (r)->vr_ammo_count;
	}
	else
	{
		ternary = 0.0f;
	}
	count = ternary;
	// VR_Reload_Check(self.ammo_shells == xShells && count == xCount,
	t0 = (self->ammo_shells == xShells) && (count == xCount);
	// count, xCount));
	bi::sprintf (qstr::s_g_shells_left_want_g, xWhat, self->ammo_shells, xShells, count, xCount);
	qc::VR_Reload_Check (t0, Str (QI (F (OFS_RETURN))));
	// return r;
	return Ent (r);
}

// vr_reload_test.qc:132
float VR_Reload_TestLoose ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_TestLoose);
	float n, ternary;
	int e;
	// float n = 0;
	n = 0.0f;
	// entity e = VR_Reload_NextRound(world);
	e = qc::VR_Reload_NextRound (G->world).ofs ();
	// while(e)
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		// n = n + (e.carry_player == world ? 1 : 0);
		if (E (e)->carry_player == G->world)
		{
			ternary = 1.0f;
		}
		else
		{
			ternary = 0.0f;
		}
		n = n + ternary;
		// e = VR_Reload_NextRound(e);
		e = qc::VR_Reload_NextRound (Ent (e)).ofs ();
	}
	// }
	// return n;
	return n;
}

// vr_reload_test.qc:147
void VR_Reload_SsgSelfTest ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_SsgSelfTest);
	const Ent self = game::self ();
	float t4 = F (77518); // (read before written on a path: the VM's slot)
	float f, loose, t1, t2, t5, t8, t10, t11, t13;
	int r, t0, t3, t9, t12;
	glm::vec3 v6;
	// cvar_set("vr_reload_ssg_break", "1");
	bi::cvar_set (qstr::vr_reload_ssg_break, qstr::n1);
	// VR_WeaponUtil_EntAddWeapon(self, WID_SUPER_SHOTGUN);
	qc::VR_WeaponUtil_EntAddWeapon (G->self, 5.0f);
	// VRGiveEntWeapon(self, cVR_OffHand, WID_SUPER_SHOTGUN, 0, 0);
	qc::VRGiveEntWeapon (G->self, qk::cVR_OffHand, 5.0f, 0.0f, 0.0f);
	// VRSetEntWeaponClip(self, cVR_OffHand, 2);
	qc::VRSetEntWeaponClip (G->self, qk::cVR_OffHand, 2.0f);
	// self.ammo_shells = 10;
	self.set (&qfields::ammo_shells, 10.0f);
	// VR_Reload_AmmoChanged(self);
	qc::VR_Reload_AmmoChanged (G->self);
	// VR_Reload_Check(VR_Reload_ManualFor(WID_SUPER_SHOTGUN) && VR_Reload_AmmoFor(self, cVR_OffHand) == AID_SHELLS &&
	t0 = QI (qc::VR_Reload_ManualFor (5.0f));
	t1 = QF (t0) != 0.0f;
	if (QI (t1))
	{
		F (OFS_RETURN) = qc::VR_Reload_AmmoFor (G->self, qk::cVR_OffHand);
		t1 = F (OFS_RETURN) == qk::AID_SHELLS;
	}
	t0 = QI (QF (t0) && t1);
	if (t0)
	{
		// !VR_Reload_SsgIsOpen(self, cVR_OffHand), "immersive: the super shotgun loads by hand (shut)");
		t1 = !qc::VR_Reload_SsgIsOpen (G->self, qk::cVR_OffHand);
	}
	qc::VR_Reload_Check (float (QF (t0) && t1), qstr::immersive_the_super_shotgun_loads_by);
	// VRTryReloadWeapon(self, cVR_OffHand, WID_SUPER_SHOTGUN, 0);
	qc::VRTryReloadWeapon (G->self, qk::cVR_OffHand, 5.0f, 0.0f);
	// VRSetEntWeaponClip(self, cVR_OffHand, 0);
	qc::VRSetEntWeaponClip (G->self, qk::cVR_OffHand, 0.0f);
	// VR_Reload_SsgFired(cVR_OffHand, 2);
	qc::VR_Reload_SsgFired (self, qk::cVR_OffHand, 2.0f);
	// VR_Reload_Check(VR_Reload_SsgSpentOf(VRGetEntWeaponFlags(self, cVR_OffHand)) == 2 && self.ammo_shells == 10,
	t2 = self->weaponflags2;
	t3 = QI (qc::VR_Reload_SsgSpentOf ((self->weaponflags * 0.0f) + t2) == 2.0f);
	if (t3)
	{
		t4 = self->ammo_shells == 10.0f;
	}
	// "both barrels fired: two spent shells stay in (no reload)");
	qc::VR_Reload_Check (float (QF (t3) && t4), qstr::both_barrels_fired_two_spent_shells);
	// r = VR_Reload_TestTake(8, 2, "the super shotgun: always a taped pair");
	r = qc::VR_Reload_TestTake (8.0f, 2.0f, qstr::the_super_shotgun_always_a_taped).ofs ();
	// VR_Reload_Check(!VR_Reload_Load(cVR_MainHand, r) && VRGetEntWeaponClip(self, cVR_OffHand) == 0 && r.vr_ammo_full,
	t3 = QI (!qc::VR_Reload_Load (qk::cVR_MainHand, Ent (r)));
	if (t3)
	{
		t4 = qc::VRGetEntWeaponClip (G->self, qk::cVR_OffHand) == 0.0f;
	}
	t3 = QI (QF (t3) && t4);
	// "shut, its chambers take nothing (the can't click)");
	qc::VR_Reload_Check (float (QF (t3) && E (r)->vr_ammo_full), qstr::shut_its_chambers_take_nothing_the);
	// r.vr_ammo_full = FALSE;
	Ent (r).set (&qfields::vr_ammo_full, 0.0f);
	// VRSetEntWeaponClip(self, cVR_OffHand, 1);
	qc::VRSetEntWeaponClip (G->self, qk::cVR_OffHand, 1.0f);
	// float f = VRGetEntWeaponFlags(self, cVR_OffHand);
	t5 = self->weaponflags2;
	f = (self->weaponflags * 0.0f) + t5;
	// VRSetEntWeaponFlags(self, cVR_OffHand, (f - (f & QVR_WPNFLAG_SSG_SPENT)) | QVR_WPNFLAG_SSG_SPENT_ONE);
	qc::VRSetEntWeaponFlags (G->self,
	                         qk::cVR_OffHand,
	                         (float)((int)(f - (float)((int)f & (int)qk::QVR_WPNFLAG_SSG_SPENT)) |
	                                 (int)qk::QVR_WPNFLAG_SSG_SPENT_ONE));
	// float loose = VR_Reload_TestLoose();
	loose = qc::VR_Reload_TestLoose ();
	// VR_Reload_SsgBreak(self, cVR_OffHand, "the test");
	qc::VR_Reload_SsgBreak (G->self, qk::cVR_OffHand, qstr::the_test);
	// f = VRGetEntWeaponFlags(self, cVR_OffHand);
	t8 = self->weaponflags2;
	f = (self->weaponflags * 0.0f) + t8;
	// VR_Reload_Check(VR_Reload_SsgIsOpen(self, cVR_OffHand) && VR_Reload_SsgSpentOf(f) == 0 &&
	t9 = QI (qc::VR_Reload_SsgIsOpen (G->self, 0.0f));
	t10 = QF (t9) != 0.0f;
	if (QI (t10))
	{
		t10 = qc::VR_Reload_SsgSpentOf (f) == 0.0f;
	}
	t9 = QI (QF (t9) && t10);
	if (t9)
	{
		// VRGetEntWeaponClip(self, cVR_OffHand) == 0 && VR_Reload_TestLoose() == loose + 1,
		t10 = qc::VRGetEntWeaponClip (G->self, qk::cVR_OffHand) == 0.0f;
	}
	t9 = QI (QF (t9) && t10);
	if (t9)
	{
		t10 = qc::VR_Reload_TestLoose () == (loose + 1.0f);
	}
	t9 = QI (QF (t9) && t10);
	// sprintf("broken open: open, empty, the live shell thrown out (%g lying about, want %g)", VR_Reload_TestLoose(),
	F (OFS_RETURN) = qc::VR_Reload_TestLoose ();
	// loose + 1));
	bi::sprintf (qstr::broken_open_open_empty_the_live, F (OFS_RETURN), loose + 1.0f);
	qc::VR_Reload_Check (QF (t9), Str (QI (F (OFS_RETURN))));
	// VR_Reload_Check(VR_Reload_Load(cVR_MainHand, r) && VRGetEntWeaponClip(self, cVR_OffHand) == 2 &&
	t9 = QI (qc::VR_Reload_Load (qk::cVR_MainHand, Ent (r)));
	t10 = QF (t9) != 0.0f;
	if (QI (t10))
	{
		t10 = qc::VRGetEntWeaponClip (G->self, 0.0f) == 2.0f;
	}
	t9 = QI (QF (t9) && t10);
	if (t9)
	{
		// VR_Carry_Held(self, cVR_MainHand) == world, "open, the pair in the chambers: both loaded");
		I (OFS_RETURN) = qc::VR_Carry_Held (G->self, qk::cVR_MainHand).ofs ();
		t10 = I (OFS_RETURN) == G->world.ofs ();
	}
	qc::VR_Reload_Check (float (QF (t9) && t10), qstr::open_the_pair_in_the_chambers);
	// VR_Reload_SsgClose(self, cVR_OffHand, "the test");
	qc::VR_Reload_SsgClose (G->self, qk::cVR_OffHand, qstr::the_test);
	// VR_Reload_Check(!VR_Reload_SsgIsOpen(self, cVR_OffHand) && VRGetEntWeaponClip(self, cVR_OffHand) == 2,
	t9 = QI (!qc::VR_Reload_SsgIsOpen (G->self, qk::cVR_OffHand));
	if (t9)
	{
		t10 = qc::VRGetEntWeaponClip (G->self, qk::cVR_OffHand) == 2.0f;
	}
	// "closed: two loaded");
	qc::VR_Reload_Check (float (QF (t9) && t10), qstr::closed_two_loaded);
	// f = VRGetEntWeaponFlags(self, cVR_OffHand);
	t11 = self->weaponflags2;
	f = (self->weaponflags * 0.0f) + t11;
	// VRSetEntWeaponFlags(self, cVR_OffHand, f | QVR_WPNFLAG_SSG_OPEN);
	qc::VRSetEntWeaponFlags (G->self, qk::cVR_OffHand, (float)((int)f | (int)qk::QVR_WPNFLAG_SSG_OPEN));
	// VRSetEntWeaponClip(self, cVR_OffHand, 1);
	qc::VRSetEntWeaponClip (G->self, qk::cVR_OffHand, 1.0f);
	// r = VR_Reload_TestTake(7, 1, "one chamber loaded: the pouch gives a single shell");
	r = qc::VR_Reload_TestTake (7.0f, 1.0f, qstr::one_chamber_loaded_the_pouch_gives).ofs ();
	// VR_Reload_Check(VR_Reload_Load(cVR_MainHand, r) && VRGetEntWeaponClip(self, cVR_OffHand) == 2,
	t12 = QI (qc::VR_Reload_Load (qk::cVR_MainHand, Ent (r)));
	t13 = QF (t12) != 0.0f;
	if (QI (t13))
	{
		t13 = qc::VRGetEntWeaponClip (G->self, 0.0f) == 2.0f;
	}
	// "the single shell into the free chamber: both loaded");
	qc::VR_Reload_Check (float (QF (t12) && t13), qstr::the_single_shell_into_the_free);
	// VRSetEntWeaponClip(self, cVR_OffHand, 1);
	qc::VRSetEntWeaponClip (G->self, qk::cVR_OffHand, 1.0f);
	// r = VR_Reload_MakeRound(0, AID_SHELLS, 2, VRGetEntHandPos(self, cVR_MainHand), VRGetEntHandRot(self, cVR_MainHand));
	v6 = (self->handpos * 1.0f) + (self->offhandpos * 0.0f);
	r = qc::VR_Reload_MakeRound (0.0f, 1.0f, 2.0f, v6, (self->handrot * 1.0f) + (self->offhandrot * 0.0f)).ofs ();
	// vr_carry_quiet = TRUE;
	G->vr_carry_quiet = 1.0f;
	// VR_Carry_Start(self, cVR_MainHand, r);
	qc::VR_Carry_Start (G->self, qk::cVR_MainHand, Ent (r));
	// vr_carry_quiet = FALSE;
	G->vr_carry_quiet = 0.0f;
	// VR_Reload_Check(!VR_Reload_Load(cVR_MainHand, r) && VRGetEntWeaponClip(self, cVR_OffHand) == 2 &&
	t12 = QI (!qc::VR_Reload_Load (qk::cVR_MainHand, Ent (r)));
	if (t12)
	{
		t13 = qc::VRGetEntWeaponClip (G->self, qk::cVR_OffHand) == 2.0f;
	}
	t12 = QI (QF (t12) && t13);
	if (t12)
	{
		// r.vr_ammo_count == 1 && VR_Carry_Held(self, cVR_MainHand) == r,
		t13 = E (r)->vr_ammo_count == 1.0f;
	}
	t12 = QI (QF (t12) && t13);
	if (t12)
	{
		t13 = qc::VR_Carry_Held (G->self, 1.0f).ofs () == r;
	}
	t12 = QI (QF (t12) && t13);
	// sprintf("one chamber free, a pair: one in, the other stays in the hand (a round of %g)", r.vr_ammo_count));
	bi::sprintf (qstr::one_chamber_free_a_pair_one, E (r)->vr_ammo_count);
	qc::VR_Reload_Check (QF (t12), Str (QI (F (OFS_RETURN))));
	// VR_Reload_Refund(self, r, cVR_MainHand);
	qc::VR_Reload_Refund (G->self, Ent (r), qk::cVR_MainHand);
	// VR_Reload_SsgClose(self, cVR_OffHand, "the test");
	qc::VR_Reload_SsgClose (G->self, qk::cVR_OffHand, qstr::the_test);
	// cvar_set("vr_reload_ssg_break", "0");
	bi::cvar_set (qstr::vr_reload_ssg_break, qstr::n0);
	// VRSetEntWeaponClip(self, cVR_OffHand, 0);
	qc::VRSetEntWeaponClip (G->self, qk::cVR_OffHand, 0.0f);
	// self.ammo_shells = 10;
	self.set (&qfields::ammo_shells, 10.0f);
	// VRTryReloadWeapon(self, cVR_OffHand, WID_SUPER_SHOTGUN, 0);
	qc::VRTryReloadWeapon (G->self, qk::cVR_OffHand, 5.0f, 0.0f);
	// VR_Reload_Check(!VR_Reload_ManualFor(WID_SUPER_SHOTGUN) && VRGetEntWeaponClip(self, cVR_OffHand) == 2 &&
	t12 = QI (!qc::VR_Reload_ManualFor (5.0f));
	if (t12)
	{
		t13 = qc::VRGetEntWeaponClip (G->self, qk::cVR_OffHand) == 2.0f;
	}
	t12 = QI (QF (t12) && t13);
	if (t12)
	{
		// self.ammo_shells == 8, sprintf("Break Open off: it reloads as before (magazine %g, %g shells; want 2, 8)",
		t13 = self->ammo_shells == 8.0f;
	}
	t12 = QI (QF (t12) && t13);
	// VRGetEntWeaponClip(self, cVR_OffHand), self.ammo_shells));
	F (OFS_RETURN) = qc::VRGetEntWeaponClip (G->self, qk::cVR_OffHand);
	bi::sprintf (qstr::break_open_off_it_reloads_as, F (OFS_RETURN), self->ammo_shells);
	qc::VR_Reload_Check (QF (t12), Str (QI (F (OFS_RETURN))));
	// VRSetEntWeaponFlags(self, cVR_OffHand, 0);
	qc::VRSetEntWeaponFlags (G->self, qk::cVR_OffHand, 0.0f);
	// VRGiveEntWeapon(self, cVR_OffHand, WID_SHOTGUN, 0, 0);
	qc::VRGiveEntWeapon (G->self, qk::cVR_OffHand, 4.0f, 0.0f, 0.0f);
	// self.ammo_shells = 10;
	self.set (&qfields::ammo_shells, 10.0f);
	// VR_Reload_AmmoChanged(self);
	qc::VR_Reload_AmmoChanged (G->self);
	// };
}

// vr_reload_test.qc:218
void VR_Reload_MagSelfTest ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_MagSelfTest);
	const Ent self = game::self ();
	float t1, t3;
	int t4 = I (80284); // (read before written on a path: the VM's slot)
	int r, old, e, t0;
	glm::vec3 v0;
	// VR_WeaponUtil_EntAddWeapon(self, WID_NAILGUN);
	qc::VR_WeaponUtil_EntAddWeapon (G->self, 6.0f);
	// VRGiveEntWeapon(self, cVR_OffHand, WID_NAILGUN, 0, 24);
	qc::VRGiveEntWeapon (G->self, qk::cVR_OffHand, 6.0f, 0.0f, 24.0f);
	// self.ammo_nails = 50;
	self.set (&qfields::ammo_nails, 50.0f);
	// VR_Reload_Check(VR_Reload_MagIn(self, cVR_OffHand) && VR_Reload_ManualFor(WID_NAILGUN),
	t0 = QI (qc::VR_Reload_MagIn (G->self, 0.0f));
	t1 = QF (t0) != 0.0f;
	if (QI (t1))
	{
		F (OFS_RETURN) = qc::VR_Reload_ManualFor (6.0f);
	}
	// "nailgun: a magazine in, loaded by hand");
	qc::VR_Reload_Check (float (QF (t0) && F (OFS_RETURN)), qstr::nailgun_a_magazine_in_loaded_by);
	// entity r = VR_Reload_Eject(self, cVR_OffHand, '0 0 0', -1, "test");
	r = qc::VR_Reload_Eject (G->self, 0.0f, glm::vec3 (0.0f, 0.0f, 0.0f), -1.0f, qstr::test).ofs ();
	// VR_Reload_Check(!VR_Reload_MagIn(self, cVR_OffHand) && VRGetEntWeaponClip(self, cVR_OffHand) == 0 &&
	t0 = QI (!qc::VR_Reload_MagIn (G->self, qk::cVR_OffHand));
	if (t0)
	{
		t1 = qc::VRGetEntWeaponClip (G->self, qk::cVR_OffHand) == 0.0f;
	}
	t0 = QI (QF (t0) && t1);
	if (t0)
	{
		// (VRGetEntWeaponFlags(self, cVR_OffHand) & QVR_WPNFLAG_NOMAG) && r.classname == VR_RELOAD_MAGCLASS &&
		t3 = self->weaponflags2;
		t4 = QI ((float)((int)((self->weaponflags * 0.0f) + t3) & (int)qk::QVR_WPNFLAG_NOMAG));
	}
	t0 = QI (QF (t0) && QF (t4));
	if (t0)
	{
		t4 = QI (QCPP_SEQ (E (r)->classname, G->VR_RELOAD_MAGCLASS_));
	}
	t0 = QI (QF (t0) && QF (t4));
	if (t0)
	{
		// r.vr_ammo_count == 24 && r.vr_ammo_wid == WID_NAILGUN && r.model == "progs/vr_mag_nail.mdl",
		t4 = QI (E (r)->vr_ammo_count == 24.0f);
	}
	t0 = QI (QF (t0) && QF (t4));
	if (t0)
	{
		t4 = QI (E (r)->vr_ammo_wid == 6.0f);
	}
	t0 = QI (QF (t0) && QF (t4));
	if (t0)
	{
		t4 = QI (QCPP_SEQ (E (r)->model, qstr::progs_vr_mag_nail_mdl));
	}
	t0 = QI (QF (t0) && QF (t4));
	// sprintf("ejected: the gun empty, no magazine; a magazine of %g lying about", r.vr_ammo_count));
	bi::sprintf (qstr::ejected_the_gun_empty_no_magazine, E (r)->vr_ammo_count);
	qc::VR_Reload_Check (QF (t0), Str (QI (F (OFS_RETURN))));
	// VR_Reload_Check(VR_Forcegrab_IsEligible(r), "the ejected magazine can be force grabbed");
	qc::VR_Reload_Check (qc::VR_Forcegrab_IsEligible (Ent (r)), qstr::the_ejected_magazine_can_be_force);
	// remove(r);
	bi::remove (Ent (r));
	// r = VR_Reload_TestTakeMag(26, 24, "take a magazine");
	r = qc::VR_Reload_TestTakeMag (26.0f, 24.0f, qstr::take_a_magazine).ofs ();
	// VR_Reload_Check(VR_Reload_MagAtWell(cVR_MainHand, r) && VR_Reload_MagIn(self, cVR_OffHand) &&
	t0 = QI (qc::VR_Reload_MagAtWell (qk::cVR_MainHand, Ent (r)));
	t4 = QI (QF (t0) != 0.0f);
	if (t4)
	{
		F (OFS_RETURN) = qc::VR_Reload_MagIn (G->self, 0.0f);
	}
	t0 = QI (QF (t0) && F (OFS_RETURN));
	if (t0)
	{
		// VRGetEntWeaponClip(self, cVR_OffHand) == 24 && VR_Carry_Held(self, cVR_MainHand) == world,
		t4 = QI (qc::VRGetEntWeaponClip (G->self, qk::cVR_OffHand) == 24.0f);
	}
	t0 = QI (QF (t0) && QF (t4));
	if (t0)
	{
		I (OFS_RETURN) = qc::VR_Carry_Held (G->self, qk::cVR_MainHand).ofs ();
		t4 = QI (I (OFS_RETURN) == G->world.ofs ());
	}
	t0 = QI (QF (t0) && QF (t4));
	// sprintf("seated: the gun holds %g (want 24), the hand empty", VRGetEntWeaponClip(self, cVR_OffHand)));
	F (OFS_RETURN) = qc::VRGetEntWeaponClip (G->self, qk::cVR_OffHand);
	bi::sprintf (qstr::seated_the_gun_holds_g_want, F (OFS_RETURN));
	qc::VR_Reload_Check (QF (t0), Str (QI (F (OFS_RETURN))));
	// VRSetEntWeaponClip(self, cVR_OffHand, 10);
	qc::VRSetEntWeaponClip (G->self, qk::cVR_OffHand, 10.0f);
	// r = VR_Reload_Eject(self, cVR_OffHand, '0 0 0', cVR_MainHand, "test pull");
	r = qc::VR_Reload_Eject (G->self, 0.0f, glm::vec3 (0.0f, 0.0f, 0.0f), qk::cVR_MainHand, qstr::test_pull).ofs ();
	// VR_Reload_Check(VR_Carry_Held(self, cVR_MainHand) == r && r.vr_ammo_count == 10, "pulled out into the hand: 10 in it");
	t0 = QI (qc::VR_Carry_Held (G->self, qk::cVR_MainHand).ofs () == r);
	if (t0)
	{
		t4 = QI (E (r)->vr_ammo_count == 10.0f);
	}
	qc::VR_Reload_Check (float (QF (t0) && QF (t4)), qstr::pulled_out_into_the_hand_10);
	// VR_Reload_Refund(self, r, cVR_MainHand);
	qc::VR_Reload_Refund (G->self, Ent (r), qk::cVR_MainHand);
	// VR_Reload_Check(self.ammo_nails == 36, sprintf("a part-used magazine put back: %g nails (want 36)", self.ammo_nails));
	t0 = QI (self->ammo_nails == 36.0f);
	bi::sprintf (qstr::a_part_used_magazine_put_back, self->ammo_nails);
	qc::VR_Reload_Check (QF (t0), Str (QI (F (OFS_RETURN))));
	// self.ammo_nails = 5;
	self.set (&qfields::ammo_nails, 5.0f);
	// r = VR_Reload_TestTakeMag(0, 5, "the reserve short: a magazine of 5");
	r = qc::VR_Reload_TestTakeMag (0.0f, 5.0f, qstr::the_reserve_short_a_magazine_of).ofs ();
	// VR_Reload_Check(VR_Reload_MagAtWell(cVR_MainHand, r) && VRGetEntWeaponClip(self, cVR_OffHand) == 5, "seated: 5");
	t0 = QI (qc::VR_Reload_MagAtWell (qk::cVR_MainHand, Ent (r)));
	t4 = QI (QF (t0) != 0.0f);
	if (t4)
	{
		t4 = QI (qc::VRGetEntWeaponClip (G->self, 0.0f) == 5.0f);
	}
	qc::VR_Reload_Check (float (QF (t0) && QF (t4)), qstr::seated_5);
	// self.ammo_nails = 30;
	self.set (&qfields::ammo_nails, 30.0f);
	// r = VR_Reload_TestTakeMag(6, 24, "take a magazine for the bump");
	r = qc::VR_Reload_TestTakeMag (6.0f, 24.0f, qstr::take_a_magazine_for_the_bump).ofs ();
	// self.vr_mag_seated0 = time - 1; // (seated a while ago: a hit just after one seats does nothing)
	t4 = QCPP_ADDRESS (G->self, fld::vr_mag_seated0, 135645);
	QCPP_STOREP (t4, QI (G->time - 1.0f));
	// self.offloadportpos = VR_Reload_MagRef(r); // (its top at the well)
	self.set (&qfields::offloadportpos, qc::VR_Reload_MagRef (Ent (r)));
	// VR_Reload_HitFrame(cVR_OffHand);
	qc::VR_Reload_HitFrame (qk::cVR_OffHand);
	// VR_Reload_Check(!VR_Reload_HeldFrame(cVR_MainHand, r) && VRGetEntWeaponClip(self, cVR_OffHand) == 5 &&
	t0 = QI (!qc::VR_Reload_HeldFrame (qk::cVR_MainHand, Ent (r)));
	if (t0)
	{
		t4 = QI (qc::VRGetEntWeaponClip (G->self, qk::cVR_OffHand) == 5.0f);
	}
	t0 = QI (QF (t0) && QF (t4));
	if (t0)
	{
		// VR_Carry_Held(self, cVR_MainHand) == r, "too slow for a bump: nothing changes");
		t4 = QI (qc::VR_Carry_Held (G->self, qk::cVR_MainHand).ofs () == r);
	}
	qc::VR_Reload_Check (float (QF (t0) && QF (t4)), qstr::too_slow_for_a_bump_nothing);
	// self.handvel = '0 0 3'; // (the main hand meets the gun at 3 m/s; the engine sets it again next frame)
	self.set (&qfields::handvel, glm::vec3 (0.0f, 0.0f, 3.0f));
	// VR_Reload_HitFrame(cVR_OffHand);
	qc::VR_Reload_HitFrame (qk::cVR_OffHand);
	// self.handvel = '0 0 0';
	self.set (&qfields::handvel, glm::vec3 (0.0f, 0.0f, 0.0f));
	// VR_Reload_Check(!VR_Reload_MagIn(self, cVR_OffHand) && VRGetEntWeaponClip(self, cVR_OffHand) == 0 &&
	t0 = QI (!qc::VR_Reload_MagIn (G->self, qk::cVR_OffHand));
	if (t0)
	{
		t4 = QI (qc::VRGetEntWeaponClip (G->self, qk::cVR_OffHand) == 0.0f);
	}
	t0 = QI (QF (t0) && QF (t4));
	if (t0)
	{
		// VR_Carry_Held(self, cVR_MainHand) == r, "a hard bump only knocks the old one out (the new one still in the hand)");
		t4 = QI (qc::VR_Carry_Held (G->self, qk::cVR_MainHand).ofs () == r);
	}
	qc::VR_Reload_Check (float (QF (t0) && QF (t4)), qstr::a_hard_bump_only_knocks_the);
	// VR_Reload_Check(!VR_Reload_HeldFrame(cVR_MainHand, r) && !VR_Reload_MagIn(self, cVR_OffHand),
	t0 = QI (!qc::VR_Reload_HeldFrame (qk::cVR_MainHand, Ent (r)));
	if (t0)
	{
		t4 = QI (!qc::VR_Reload_MagIn (G->self, qk::cVR_OffHand));
	}
	// "not seated in the same touch");
	qc::VR_Reload_Check (float (QF (t0) && QF (t4)), qstr::not_seated_in_the_same_touch);
	// self.offloadportpos = VR_Reload_MagRef(r) + '0 0 40'; // (taken away from the well)
	v0 = qc::VR_Reload_MagRef (Ent (r)) + glm::vec3 (0.0f, 0.0f, 40.0f);
	self.set (&qfields::offloadportpos, v0);
	// VR_Reload_HeldFrame(cVR_MainHand, r);
	qc::VR_Reload_HeldFrame (qk::cVR_MainHand, Ent (r));
	// self.offloadportpos = VR_Reload_MagRef(r); // (and back)
	self.set (&qfields::offloadportpos, qc::VR_Reload_MagRef (Ent (r)));
	// VR_Reload_Check(VR_Reload_HeldFrame(cVR_MainHand, r) && VRGetEntWeaponClip(self, cVR_OffHand) == 24,
	t0 = QI (qc::VR_Reload_HeldFrame (qk::cVR_MainHand, Ent (r)));
	t4 = QI (QF (t0) != 0.0f);
	if (t4)
	{
		t4 = QI (qc::VRGetEntWeaponClip (G->self, 0.0f) == 24.0f);
	}
	t0 = QI (QF (t0) && QF (t4));
	// sprintf("brought back to the well: seated (the gun holds %g, want 24)", VRGetEntWeaponClip(self, cVR_OffHand)));
	F (OFS_RETURN) = qc::VRGetEntWeaponClip (G->self, qk::cVR_OffHand);
	bi::sprintf (qstr::brought_back_to_the_well_seated, F (OFS_RETURN));
	qc::VR_Reload_Check (QF (t0), Str (QI (F (OFS_RETURN))));
	// entity old = world;
	old = G->world.ofs ();
	// entity e = find(world, classname, VR_RELOAD_MAGCLASS);
	e = bi::find (G->world, fld::classname, Str (G->VR_RELOAD_MAGCLASS_)).ofs ();
	// while(e)
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		// if(e.carry_player == world && e.vr_ammo_count == 5)
		t0 = QI (E (e)->carry_player == G->world);
		if (t0)
		{
			t4 = QI (E (e)->vr_ammo_count == 5.0f);
		}
		if (QF (t0) && QF (t4))
		{
			// old = e;
			old = e;
		}
		// e = find(e, classname, VR_RELOAD_MAGCLASS);
		e = bi::find (Ent (e), fld::classname, Str (G->VR_RELOAD_MAGCLASS_)).ofs ();
	}
	// }
	// VR_Reload_Check(old != world, "the old magazine (5) knocked out, lying about");
	qc::VR_Reload_Check (float (old != G->world.ofs ()), qstr::the_old_magazine_5_knocked_out);
	// if(old)
	if (old)
	{
		// remove(old);
		bi::remove (Ent (old));
	}
	// VR_WeaponUtil_EntAddWeapon(self, WID_SUPER_NAILGUN);
	qc::VR_WeaponUtil_EntAddWeapon (G->self, 7.0f);
	// VRGiveEntWeapon(self, cVR_OffHand, WID_SUPER_NAILGUN, QVR_WPNFLAG_NOMAG, 0);
	qc::VRGiveEntWeapon (G->self, qk::cVR_OffHand, 7.0f, qk::QVR_WPNFLAG_NOMAG, 0.0f);
	// self.ammo_nails = 100;
	self.set (&qfields::ammo_nails, 100.0f);
	// r = VR_Reload_TestTakeMag(64, 36, "super nailgun: a magazine of 36");
	r = qc::VR_Reload_TestTakeMag (64.0f, 36.0f, qstr::super_nailgun_a_magazine_of_36).ofs ();
	// VR_Reload_Check(r.model == "progs/vr_mag_snail.mdl", "its own magazine");
	qc::VR_Reload_Check (float (QCPP_SEQ (E (r)->model, qstr::progs_vr_mag_snail_mdl)), qstr::its_own_magazine);
	// VR_WeaponUtil_EntAddWeapon(self, WID_NAILGUN);
	qc::VR_WeaponUtil_EntAddWeapon (G->self, 6.0f);
	// VRGiveEntWeapon(self, cVR_OffHand, WID_NAILGUN, QVR_WPNFLAG_NOMAG, 0);
	qc::VRGiveEntWeapon (G->self, qk::cVR_OffHand, 6.0f, qk::QVR_WPNFLAG_NOMAG, 0.0f);
	// VR_Reload_Check(!VR_Reload_MagFits(self, cVR_OffHand, r), "it doesn't fit the nailgun");
	qc::VR_Reload_Check (float (!qc::VR_Reload_MagFits (G->self, qk::cVR_OffHand, Ent (r))),
	                     qstr::it_doesn_t_fit_the_nailgun);
	// VR_Reload_Refund(self, r, cVR_MainHand);
	qc::VR_Reload_Refund (G->self, Ent (r), qk::cVR_MainHand);
	// VR_WeaponUtil_EntAddWeapon(self, WID_LIGHTNING);
	qc::VR_WeaponUtil_EntAddWeapon (G->self, 11.0f);
	// VRGiveEntWeapon(self, cVR_OffHand, WID_LIGHTNING, QVR_WPNFLAG_NOMAG, 0);
	qc::VRGiveEntWeapon (G->self, qk::cVR_OffHand, 11.0f, qk::QVR_WPNFLAG_NOMAG, 0.0f);
	// self.ammo_cells = 40;
	self.set (&qfields::ammo_cells, 40.0f);
	// r = VR_Reload_TestTakeMag(4, 36, "thunderbolt: a cell of 36");
	r = qc::VR_Reload_TestTakeMag (4.0f, 36.0f, qstr::thunderbolt_a_cell_of_36).ofs ();
	// VR_Reload_Check(r.vr_ammo_aid == AID_CELLS && r.model == "progs/vr_mag_light.mdl" &&
	t0 = QI (E (r)->vr_ammo_aid == qk::AID_CELLS);
	if (t0)
	{
		t4 = QI (QCPP_SEQ (E (r)->model, qstr::progs_vr_mag_light_mdl));
	}
	t0 = QI (QF (t0) && QF (t4));
	if (t0)
	{
		// VR_Reload_MagAtWell(cVR_MainHand, r) && VRGetEntWeaponClip(self, cVR_OffHand) == 36,
		F (OFS_RETURN) = qc::VR_Reload_MagAtWell (qk::cVR_MainHand, Ent (r));
	}
	t0 = QI (QF (t0) && F (OFS_RETURN));
	if (t0)
	{
		t4 = QI (qc::VRGetEntWeaponClip (G->self, qk::cVR_OffHand) == 36.0f);
	}
	// "the cell seated: 36 cells in the thunderbolt");
	qc::VR_Reload_Check (float (QF (t0) && QF (t4)), qstr::the_cell_seated_36_cells_in);
	// };
}

// vr_reload_test.qc:303
void VR_Reload_SelfTest ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_SelfTest);
	const Ent self = game::self ();
	float mode, pairs, ssgBreak, k, t0, t1;
	int r;
	// VR_Test_BeginFlags("reload", VR_TEST_LOUD);
	qc::VR_Test_BeginFlags (qstr::reload, qk::VR_TEST_LOUD);
	// float mode = cvar_hget(cvarh_vr_reload_mode);
	mode = qbi::cvar_hget (G->cvarh_vr_reload_mode);
	// float pairs = cvar_hget(cvarh_vr_reload_shell_pairs);
	pairs = qbi::cvar_hget (G->cvarh_vr_reload_shell_pairs);
	// float ssgBreak = cvar_hget(cvarh_vr_reload_ssg_break);
	ssgBreak = bi::hostpref (G->cvarh_vr_reload_ssg_break);
	// cvar_set("vr_reload_mode", "3");
	bi::cvar_set (qstr::vr_reload_mode, qstr::n3);
	// cvar_set("vr_reload_shell_pairs", "0");
	bi::cvar_set (qstr::vr_reload_shell_pairs, qstr::n0);
	// cvar_set("vr_reload_ssg_break", "0"); // (phases 1 and 2: the super shotgun as before; its own section below)
	bi::cvar_set (qstr::vr_reload_ssg_break, qstr::n0);
	// VR_Reload_TestSetup();
	qc::VR_Reload_TestSetup (self);
	// VR_Reload_Check(VR_Reload_Immersive() && VR_Reload_ManualFor(WID_SHOTGUN) && !VR_Reload_ManualFor(WID_SUPER_SHOTGUN),
	t0 = qc::VR_Reload_Immersive ();
	t1 = t0 != 0.0f;
	if (QI (t1))
	{
		F (OFS_RETURN) = qc::VR_Reload_ManualFor (4.0f);
	}
	t0 = t0 && F (OFS_RETURN);
	if (QI (t0))
	{
		t1 = !qc::VR_Reload_ManualFor (5.0f);
	}
	// "immersive: the shotgun loads by hand, the super shotgun does not");
	qc::VR_Reload_Check (float (t0 && t1), qstr::immersive_the_shotgun_loads_by_hand);
	// VR_Reload_Check(VR_Reload_AmmoFor(self, cVR_OffHand) == AID_SHELLS, "the pouch gives shells for the off hand's shotgun");
	F (OFS_RETURN) = qc::VR_Reload_AmmoFor (G->self, qk::cVR_OffHand);
	qc::VR_Reload_Check (float (F (OFS_RETURN) == qk::AID_SHELLS), qstr::the_pouch_gives_shells_for_the);
	// VRSetEntWeaponClip(self, cVR_OffHand, 0);
	qc::VRSetEntWeaponClip (G->self, qk::cVR_OffHand, 0.0f);
	// self.ammo_shells = 20;
	self.set (&qfields::ammo_shells, 20.0f);
	// VR_Reload_AmmoChanged(self);
	qc::VR_Reload_AmmoChanged (G->self);
	// r = VR_Reload_TestTake(19, 1, "take");
	r = qc::VR_Reload_TestTake (19.0f, 1.0f, qstr::take).ofs ();
	// VR_Reload_Check(VR_Reload_Load(cVR_MainHand, r) && VRGetEntWeaponClip(self, cVR_OffHand) == 1 &&
	t0 = qc::VR_Reload_Load (qk::cVR_MainHand, Ent (r));
	t1 = t0 != 0.0f;
	if (QI (t1))
	{
		t1 = qc::VRGetEntWeaponClip (G->self, 0.0f) == 1.0f;
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		// VR_Carry_Held(self, cVR_MainHand) == world && self.ammo_shells == 19,
		I (OFS_RETURN) = qc::VR_Carry_Held (G->self, qk::cVR_MainHand).ofs ();
		t1 = I (OFS_RETURN) == G->world.ofs ();
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		t1 = self->ammo_shells == 19.0f;
	}
	t0 = t0 && t1;
	// sprintf("load: magazine %g (want 1), the hand empty, 19 shells", VRGetEntWeaponClip(self, cVR_OffHand)));
	F (OFS_RETURN) = qc::VRGetEntWeaponClip (G->self, qk::cVR_OffHand);
	bi::sprintf (qstr::load_magazine_g_want_1_the, F (OFS_RETURN));
	qc::VR_Reload_Check (t0, Str (QI (F (OFS_RETURN))));
	// for(k = 0; k < 7; k++)
	k = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(k < 7.0f))
			break;
		// VR_Reload_Take(cVR_MainHand);
		qc::VR_Reload_Take (qk::cVR_MainHand);
		// r = VR_Carry_Held(self, cVR_MainHand);
		r = qc::VR_Carry_Held (G->self, qk::cVR_MainHand).ofs ();
		// if(r != world)
		if (r != G->world.ofs ())
		{
			// VR_Reload_Load(cVR_MainHand, r);
			qc::VR_Reload_Load (qk::cVR_MainHand, Ent (r));
		}
		// }
		k = k + 1.0f;
	}
	// VR_Reload_Check(VRGetEntWeaponClip(self, cVR_OffHand) == 8 && self.ammo_shells == 12,
	t0 = qc::VRGetEntWeaponClip (G->self, qk::cVR_OffHand) == 8.0f;
	if (QI (t0))
	{
		t1 = self->ammo_shells == 12.0f;
	}
	t0 = t0 && t1;
	// sprintf("loaded until full: magazine %g (want 8), %g shells (want 12)", VRGetEntWeaponClip(self, cVR_OffHand),
	F (OFS_RETURN) = qc::VRGetEntWeaponClip (G->self, qk::cVR_OffHand);
	// self.ammo_shells));
	bi::sprintf (qstr::loaded_until_full_magazine_g_want, F (OFS_RETURN), self->ammo_shells);
	qc::VR_Reload_Check (t0, Str (QI (F (OFS_RETURN))));
	// r = VR_Reload_TestTake(11, 1, "take with the gun full");
	r = qc::VR_Reload_TestTake (11.0f, 1.0f, qstr::take_with_the_gun_full).ofs ();
	// VR_Reload_Check(!VR_Reload_Load(cVR_MainHand, r) && VRGetEntWeaponClip(self, cVR_OffHand) == 8 &&
	t0 = !qc::VR_Reload_Load (qk::cVR_MainHand, Ent (r));
	if (QI (t0))
	{
		t1 = qc::VRGetEntWeaponClip (G->self, qk::cVR_OffHand) == 8.0f;
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		// VR_Carry_Held(self, cVR_MainHand) == r,
		t1 = qc::VR_Carry_Held (G->self, qk::cVR_MainHand).ofs () == r;
	}
	// "the full gun takes nothing: the shell stays in the hand");
	qc::VR_Reload_Check (float (t0 && t1), qstr::the_full_gun_takes_nothing_the);
	// VR_Reload_Check(VR_Reload_Refund(self, r, cVR_MainHand) && self.ammo_shells == 12 &&
	t0 = qc::VR_Reload_Refund (G->self, Ent (r), qk::cVR_MainHand);
	t1 = t0 != 0.0f;
	if (QI (t1))
	{
		t1 = self->ammo_shells == 12.0f;
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		// VR_Carry_Held(self, cVR_MainHand) == world,
		I (OFS_RETURN) = qc::VR_Carry_Held (G->self, qk::cVR_MainHand).ofs ();
		t1 = I (OFS_RETURN) == G->world.ofs ();
	}
	t0 = t0 && t1;
	// sprintf("put back: %g shells (want 12), the hand empty", self.ammo_shells));
	bi::sprintf (qstr::put_back_g_shells_want_12, self->ammo_shells);
	qc::VR_Reload_Check (t0, Str (QI (F (OFS_RETURN))));
	// r = VR_Reload_TestTake(11, 1, "take to drop");
	r = qc::VR_Reload_TestTake (11.0f, 1.0f, qstr::take_to_drop).ofs ();
	// VR_Carry_Release(cVR_MainHand, r);
	qc::VR_Carry_Release (qk::cVR_MainHand, Ent (r));
	// VR_Reload_Check(VR_Carry_Held(self, cVR_MainHand) == world && r.classname == VR_RELOAD_CLASS &&
	I (OFS_RETURN) = qc::VR_Carry_Held (G->self, qk::cVR_MainHand).ofs ();
	t0 = I (OFS_RETURN) == G->world.ofs ();
	if (QI (t0))
	{
		t1 = QCPP_SEQ (E (r)->classname, G->VR_RELOAD_CLASS_);
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		// r.carry_player == world && self.ammo_shells == 11 && (r.flags & FL_FORCEGRABBABLE) && r.solid != SOLID_NOT,
		t1 = E (r)->carry_player == G->world;
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		t1 = self->ammo_shells == 11.0f;
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		t1 = (float)((int)E (r)->flags & (int)qk::FL_FORCEGRABBABLE);
	}
	t0 = (t0 && t1) && E (r)->solid != qk::SOLID_NOT;
	// sprintf("dropped: lying about (force grabbable), %g shells (want 11: it is out of the pouch)", self.ammo_shells));
	bi::sprintf (qstr::dropped_lying_about_force_grabbable_g, self->ammo_shells);
	qc::VR_Reload_Check (t0, Str (QI (F (OFS_RETURN))));
	// VR_Reload_Check(VR_Forcegrab_IsEligible(r), "the force grab finds it eligible");
	qc::VR_Reload_Check (qc::VR_Forcegrab_IsEligible (Ent (r)), qstr::the_force_grab_finds_it_eligible);
	// VR_Carry_Start(self, cVR_MainHand, r);
	qc::VR_Carry_Start (G->self, qk::cVR_MainHand, Ent (r));
	// VR_Reload_Check(VR_Carry_Held(self, cVR_MainHand) == r, "taken again by hand");
	qc::VR_Reload_Check (float (qc::VR_Carry_Held (G->self, qk::cVR_MainHand).ofs () == r), qstr::taken_again_by_hand);
	// VR_Reload_Refund(self, r, cVR_MainHand);
	qc::VR_Reload_Refund (G->self, Ent (r), qk::cVR_MainHand);
	// VR_Reload_Check(self.ammo_shells == 12, sprintf("and put back: %g shells (want 12)", self.ammo_shells));
	t0 = self->ammo_shells == 12.0f;
	bi::sprintf (qstr::and_put_back_g_shells_want, self->ammo_shells);
	qc::VR_Reload_Check (t0, Str (QI (F (OFS_RETURN))));
	// cvar_set("vr_reload_shell_pairs", "1");
	bi::cvar_set (qstr::vr_reload_shell_pairs, qstr::n1);
	// VRSetEntWeaponClip(self, cVR_OffHand, 7);
	qc::VRSetEntWeaponClip (G->self, qk::cVR_OffHand, 7.0f);
	// r = VR_Reload_TestTake(11, 1, "one place left in the tube: a single shell, not a pair");
	r = qc::VR_Reload_TestTake (11.0f, 1.0f, qstr::one_place_left_in_the_tube).ofs ();
	// VR_Reload_Check(r.model == VR_RELOAD_SHELL, "the single shell's model");
	qc::VR_Reload_Check (float (QCPP_SEQ (E (r)->model, G->VR_RELOAD_SHELL_)), qstr::the_single_shell_s_model);
	// VR_Reload_Check(VR_Reload_Load(cVR_MainHand, r) && VRGetEntWeaponClip(self, cVR_OffHand) == 8,
	t0 = qc::VR_Reload_Load (qk::cVR_MainHand, Ent (r));
	t1 = t0 != 0.0f;
	if (QI (t1))
	{
		t1 = qc::VRGetEntWeaponClip (G->self, 0.0f) == 8.0f;
	}
	t0 = t0 && t1;
	// sprintf("the single shell into the gun with one place: magazine %g (want 8)", VRGetEntWeaponClip(self, cVR_OffHand)));
	F (OFS_RETURN) = qc::VRGetEntWeaponClip (G->self, qk::cVR_OffHand);
	bi::sprintf (qstr::the_single_shell_into_the_gun, F (OFS_RETURN));
	qc::VR_Reload_Check (t0, Str (QI (F (OFS_RETURN))));
	// self.ammo_shells = 12;
	self.set (&qfields::ammo_shells, 12.0f);
	// VRSetEntWeaponClip(self, cVR_OffHand, 6);
	qc::VRSetEntWeaponClip (G->self, qk::cVR_OffHand, 6.0f);
	// r = VR_Reload_TestTake(10, 2, "take a taped pair");
	r = qc::VR_Reload_TestTake (10.0f, 2.0f, qstr::take_a_taped_pair).ofs ();
	// VR_Reload_Check(r.model == VR_RELOAD_PAIR, "the pair's model");
	qc::VR_Reload_Check (float (QCPP_SEQ (E (r)->model, G->VR_RELOAD_PAIR_)), qstr::the_pair_s_model);
	// VR_Reload_Check(VR_Reload_Load(cVR_MainHand, r) && VRGetEntWeaponClip(self, cVR_OffHand) == 8 &&
	t0 = qc::VR_Reload_Load (qk::cVR_MainHand, Ent (r));
	t1 = t0 != 0.0f;
	if (QI (t1))
	{
		t1 = qc::VRGetEntWeaponClip (G->self, 0.0f) == 8.0f;
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		// VR_Carry_Held(self, cVR_MainHand) == world,
		I (OFS_RETURN) = qc::VR_Carry_Held (G->self, qk::cVR_MainHand).ofs ();
		t1 = I (OFS_RETURN) == G->world.ofs ();
	}
	t0 = t0 && t1;
	// sprintf("a pair into a gun with two places: magazine %g (want 8), the hand empty", VRGetEntWeaponClip(self, cVR_OffHand)));
	F (OFS_RETURN) = qc::VRGetEntWeaponClip (G->self, qk::cVR_OffHand);
	bi::sprintf (qstr::a_pair_into_a_gun_with, F (OFS_RETURN));
	qc::VR_Reload_Check (t0, Str (QI (F (OFS_RETURN))));
	// VRSetEntWeaponClip(self, cVR_OffHand, 0);
	qc::VRSetEntWeaponClip (G->self, qk::cVR_OffHand, 0.0f);
	// r = VR_Reload_TestTake(8, 2, "a pair with two places");
	r = qc::VR_Reload_TestTake (8.0f, 2.0f, qstr::a_pair_with_two_places).ofs ();
	// VRSetEntWeaponClip(self, cVR_OffHand, 7);
	qc::VRSetEntWeaponClip (G->self, qk::cVR_OffHand, 7.0f);
	// VR_Reload_Check(!VR_Reload_Load(cVR_MainHand, r) && VRGetEntWeaponClip(self, cVR_OffHand) == 8 &&
	t0 = !qc::VR_Reload_Load (qk::cVR_MainHand, Ent (r));
	if (QI (t0))
	{
		t1 = qc::VRGetEntWeaponClip (G->self, qk::cVR_OffHand) == 8.0f;
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		// r.vr_ammo_count == 1 && r.model == VR_RELOAD_SHELL,
		t1 = E (r)->vr_ammo_count == 1.0f;
	}
	t0 = (t0 && t1) && QCPP_SEQ (E (r)->model, G->VR_RELOAD_SHELL_);
	// VRGetEntWeaponClip(self, cVR_OffHand)));
	F (OFS_RETURN) = qc::VRGetEntWeaponClip (G->self, qk::cVR_OffHand);
	bi::sprintf (qstr::a_pair_into_a_gun_with_2, F (OFS_RETURN));
	qc::VR_Reload_Check (t0, Str (QI (F (OFS_RETURN))));
	// VR_Reload_Refund(self, r, cVR_MainHand);
	qc::VR_Reload_Refund (G->self, Ent (r), qk::cVR_MainHand);
	// VR_Reload_Check(self.ammo_shells == 9, sprintf("the pair's other shell put back: %g shells (want 9)", self.ammo_shells));
	t0 = self->ammo_shells == 9.0f;
	bi::sprintf (qstr::the_pair_s_other_shell_put, self->ammo_shells);
	qc::VR_Reload_Check (t0, Str (QI (F (OFS_RETURN))));
	// self.ammo_shells = 11;
	self.set (&qfields::ammo_shells, 11.0f);
	// VRSetEntWeaponClip(self, cVR_OffHand, 0);
	qc::VRSetEntWeaponClip (G->self, qk::cVR_OffHand, 0.0f);
	// r = VR_Reload_TestTake(9, 2, "another pair");
	r = qc::VR_Reload_TestTake (9.0f, 2.0f, qstr::another_pair).ofs ();
	// VR_Reload_Check(VR_Reload_Load(cVR_MainHand, r) && VRGetEntWeaponClip(self, cVR_OffHand) == 2,
	t0 = qc::VR_Reload_Load (qk::cVR_MainHand, Ent (r));
	t1 = t0 != 0.0f;
	if (QI (t1))
	{
		t1 = qc::VRGetEntWeaponClip (G->self, 0.0f) == 2.0f;
	}
	t0 = t0 && t1;
	// sprintf("both into the gun: magazine %g (want 2)", VRGetEntWeaponClip(self, cVR_OffHand)));
	F (OFS_RETURN) = qc::VRGetEntWeaponClip (G->self, qk::cVR_OffHand);
	bi::sprintf (qstr::both_into_the_gun_magazine_g, F (OFS_RETURN));
	qc::VR_Reload_Check (t0, Str (QI (F (OFS_RETURN))));
	// self.ammo_shells = 1;
	self.set (&qfields::ammo_shells, 1.0f);
	// r = VR_Reload_TestTake(0, 1, "one shell left: a single one, not a pair");
	r = qc::VR_Reload_TestTake (0.0f, 1.0f, qstr::one_shell_left_a_single_one).ofs ();
	// VR_Reload_Load(cVR_MainHand, r);
	qc::VR_Reload_Load (qk::cVR_MainHand, Ent (r));
	// cvar_set("vr_reload_shell_pairs", "0");
	bi::cvar_set (qstr::vr_reload_shell_pairs, qstr::n0);
	// VR_Reload_TestTake(0, 0, "the empty pouch gives nothing");
	qc::VR_Reload_TestTake (0.0f, 0.0f, qstr::the_empty_pouch_gives_nothing);
	// VRSetEntWeaponClip(self, cVR_OffHand, 0);
	qc::VRSetEntWeaponClip (G->self, qk::cVR_OffHand, 0.0f);
	// self.ammo_shells = 10;
	self.set (&qfields::ammo_shells, 10.0f);
	// VR_WeaponUtil_EntAddWeapon(self, WID_SUPER_SHOTGUN);
	qc::VR_WeaponUtil_EntAddWeapon (G->self, 5.0f);
	// VRGiveEntWeapon(self, cVR_OffHand, WID_SUPER_SHOTGUN, 0, 0);
	qc::VRGiveEntWeapon (G->self, qk::cVR_OffHand, 5.0f, 0.0f, 0.0f);
	// r = VR_Reload_TestTake(9, 1, "the super shotgun: shells all the same");
	r = qc::VR_Reload_TestTake (9.0f, 1.0f, qstr::the_super_shotgun_shells_all_the).ofs ();
	// VR_Reload_Check(!VR_Reload_HeldFrame(cVR_MainHand, r) && VRGetEntWeaponClip(self, cVR_OffHand) == 0,
	t0 = !qc::VR_Reload_HeldFrame (qk::cVR_MainHand, Ent (r));
	if (QI (t0))
	{
		t1 = qc::VRGetEntWeaponClip (G->self, qk::cVR_OffHand) == 0.0f;
	}
	// "the super shotgun doesn't take them by hand");
	qc::VR_Reload_Check (float (t0 && t1), qstr::the_super_shotgun_doesn_t_take);
	// VR_Reload_Refund(self, r, cVR_MainHand);
	qc::VR_Reload_Refund (G->self, Ent (r), qk::cVR_MainHand);
	// VR_WeaponUtil_EntAddWeapon(self, WID_NAILGUN);
	qc::VR_WeaponUtil_EntAddWeapon (G->self, 6.0f);
	// VRGiveEntWeapon(self, cVR_OffHand, WID_NAILGUN, 0, 0);
	qc::VRGiveEntWeapon (G->self, qk::cVR_OffHand, 6.0f, 0.0f, 0.0f);
	// self.ammo_nails = 30;
	self.set (&qfields::ammo_nails, 30.0f);
	// VR_Reload_PlayerFrame();
	qc::VR_Reload_PlayerFrame ();
	// VR_Reload_Check(self.vr_pouch_kind == 2 && self.vr_pouch_count == 30,
	t0 = self->vr_pouch_kind == 2.0f;
	if (QI (t0))
	{
		t1 = self->vr_pouch_count == 30.0f;
	}
	t0 = t0 && t1;
	// self.vr_pouch_count));
	bi::sprintf (qstr::the_pouch_shows_nailgun_magazines_kind, self->vr_pouch_kind, self->vr_pouch_count);
	qc::VR_Reload_Check (t0, Str (QI (F (OFS_RETURN))));
	// VRGiveEntWeapon(self, cVR_OffHand, WID_FIST, 0, 0);
	qc::VRGiveEntWeapon (G->self, qk::cVR_OffHand, 0.0f, 0.0f, 0.0f);
	// VR_Reload_PlayerFrame();
	qc::VR_Reload_PlayerFrame ();
	// r = VR_Reload_TestTakeMag(6, 24, "empty hands: the last kind, a nailgun magazine");
	r = qc::VR_Reload_TestTakeMag (6.0f, 24.0f, qstr::empty_hands_the_last_kind_a).ofs ();
	// VR_Reload_Check(r.vr_ammo_wid == WID_NAILGUN, "a nailgun's magazine");
	qc::VR_Reload_Check (float (E (r)->vr_ammo_wid == 6.0f), qstr::a_nailgun_s_magazine);
	// VR_Reload_Refund(self, r, cVR_MainHand);
	qc::VR_Reload_Refund (G->self, Ent (r), qk::cVR_MainHand);
	// VRGiveEntWeapon(self, cVR_OffHand, WID_AXE, 0, 0);
	qc::VRGiveEntWeapon (G->self, qk::cVR_OffHand, 2.0f, 0.0f, 0.0f);
	// VR_Reload_PlayerFrame();
	qc::VR_Reload_PlayerFrame ();
	// r = VR_Reload_TestTakeMag(6, 24, "an axe in the other hand: the last kind still");
	r = qc::VR_Reload_TestTakeMag (6.0f, 24.0f, qstr::an_axe_in_the_other_hand).ofs ();
	// VR_Reload_Refund(self, r, cVR_MainHand);
	qc::VR_Reload_Refund (G->self, Ent (r), qk::cVR_MainHand);
	// VRGiveEntWeapon(self, cVR_OffHand, WID_SUPER_SHOTGUN, 0, 0);
	qc::VRGiveEntWeapon (G->self, qk::cVR_OffHand, 5.0f, 0.0f, 0.0f);
	// VR_Reload_PlayerFrame();
	qc::VR_Reload_PlayerFrame ();
	// VR_Reload_Check(self.vr_pouch_kind == 1 && self.vr_pouch_count == 10, sprintf("back to shells: kind %g, %g shells",
	t0 = self->vr_pouch_kind == 1.0f;
	if (QI (t0))
	{
		t1 = self->vr_pouch_count == 10.0f;
	}
	t0 = t0 && t1;
	// self.vr_pouch_kind, self.vr_pouch_count));
	bi::sprintf (qstr::back_to_shells_kind_g_g, self->vr_pouch_kind, self->vr_pouch_count);
	qc::VR_Reload_Check (t0, Str (QI (F (OFS_RETURN))));
	// VRGiveEntWeapon(self, cVR_OffHand, WID_FIST, 0, 0);
	qc::VRGiveEntWeapon (G->self, qk::cVR_OffHand, 0.0f, 0.0f, 0.0f);
	// VR_Reload_PlayerFrame();
	qc::VR_Reload_PlayerFrame ();
	// r = VR_Reload_TestTake(9, 1, "empty hands after the super shotgun: a shell");
	r = qc::VR_Reload_TestTake (9.0f, 1.0f, qstr::empty_hands_after_the_super_shotgun).ofs ();
	// VR_Reload_Refund(self, r, cVR_MainHand);
	qc::VR_Reload_Refund (G->self, Ent (r), qk::cVR_MainHand);
	// self.ammo_shells = 10;
	self.set (&qfields::ammo_shells, 10.0f);
	// VR_Reload_MagSelfTest();
	qc::VR_Reload_MagSelfTest ();
	// VR_Reload_SsgSelfTest();
	qc::VR_Reload_SsgSelfTest ();
	// cvar_set("vr_reload_ssg_break", "0");
	bi::cvar_set (qstr::vr_reload_ssg_break, qstr::n0);
	// VRGiveEntWeapon(self, cVR_OffHand, WID_SHOTGUN, 0, 0);
	qc::VRGiveEntWeapon (G->self, qk::cVR_OffHand, 4.0f, 0.0f, 0.0f);
	// cvar_set("vr_reload_mode", "2");
	bi::cvar_set (qstr::vr_reload_mode, qstr::n2);
	// VR_Reload_Check(!VR_Reload_ManualFor(WID_SHOTGUN) && VR_Reload_AmmoFor(self, cVR_OffHand) < 0,
	t0 = !qc::VR_Reload_ManualFor (4.0f);
	if (QI (t0))
	{
		t1 = qc::VR_Reload_AmmoFor (G->self, qk::cVR_OffHand) < 0.0f;
	}
	// "hip holsters: the shotgun doesn't load by hand");
	qc::VR_Reload_Check (float (t0 && t1), qstr::hip_holsters_the_shotgun_doesn_t);
	// VRTryReloadWeapon(self, cVR_OffHand, WID_SHOTGUN, 0);
	qc::VRTryReloadWeapon (G->self, qk::cVR_OffHand, 4.0f, 0.0f);
	// VR_Reload_Check(VRGetEntWeaponClip(self, cVR_OffHand) == 8 && self.ammo_shells == 2,
	t0 = qc::VRGetEntWeaponClip (G->self, qk::cVR_OffHand) == 8.0f;
	if (QI (t0))
	{
		t1 = self->ammo_shells == 2.0f;
	}
	t0 = t0 && t1;
	// VRGetEntWeaponClip(self, cVR_OffHand), self.ammo_shells));
	F (OFS_RETURN) = qc::VRGetEntWeaponClip (G->self, qk::cVR_OffHand);
	bi::sprintf (qstr::hip_holsters_the_holster_reload_fills, F (OFS_RETURN), self->ammo_shells);
	qc::VR_Reload_Check (t0, Str (QI (F (OFS_RETURN))));
	{
		// noreloadbtn (his words 2026-12-03: "We want the simple reload mode to basically require the players to bring
		// their weapons to their holsters to reload them ... there should be no manual reload button whatsoever"): the
		// hand's frame (DoHandImpl) with both grips held and the off hand's old reload bit (1 << 6) set, as a reload
		// button held did: away from any holster nothing reloads; at the left hip holster it does; Immersive's shotgun
		// never (loaded by hand).
		const float bitsWas = self->vrbits0;
		const float held = 2.0f + 4.0f + 8.0f + 16.0f + 64.0f; // both grips held and before, the old reload bit
		const auto handAt = [&] (float hotspot)
		{
			self.set (&qfields::vrbits0, held);
			qc::VRSetEntWeaponClip (G->self, 0.0f, 0.0f);
			self.set (&qfields::ammo_shells, 10.0f);
			qc::DoHandImpl (G->self, 0.0f, 4.0f, 0.0f, 0.0f, hotspot, 0.0f);
			self.set (&qfields::vrbits0, bitsWas);
		};
		handAt (0.0f);
		qc::VR_Reload_Check (float (qc::VRGetEntWeaponClip (G->self, 0.0f) == 0.0f && self->ammo_shells == 10.0f &&
		                            self->weapon2 == 4.0f),
		                     Str::engine ("simple: the old reload button's bit held away from a holster reloads nothing"));
		handAt (5.0f);
		qc::VR_Reload_Check (float (qc::VRGetEntWeaponClip (G->self, 0.0f) == 8.0f && self->ammo_shells == 2.0f),
		                     Str::engine ("simple: the shotgun held at the left hip holster reloads"));
		bi::cvar_set (qstr::vr_reload_mode, qstr::n3);
		handAt (5.0f);
		qc::VR_Reload_Check (float (qc::VRGetEntWeaponClip (G->self, 0.0f) == 0.0f && self->ammo_shells == 10.0f),
		                     Str::engine ("immersive: the shotgun at the hip holster with the old bit held stays empty"));
	}
	// cvar_set("vr_reload_mode", "3");
	bi::cvar_set (qstr::vr_reload_mode, qstr::n3);
	// VRSetEntWeaponClip(self, cVR_OffHand, 0);
	qc::VRSetEntWeaponClip (G->self, qk::cVR_OffHand, 0.0f);
	// self.ammo_shells = 10;
	self.set (&qfields::ammo_shells, 10.0f);
	// VRTryReloadWeapon(self, cVR_OffHand, WID_SHOTGUN, 0);
	qc::VRTryReloadWeapon (G->self, qk::cVR_OffHand, 4.0f, 0.0f);
	// VR_Reload_Check(VRGetEntWeaponClip(self, cVR_OffHand) == 0 && self.ammo_shells == 10,
	t0 = qc::VRGetEntWeaponClip (G->self, qk::cVR_OffHand) == 0.0f;
	if (QI (t0))
	{
		t1 = self->ammo_shells == 10.0f;
	}
	// "immersive: no holster or button reload for the shotgun");
	qc::VR_Reload_Check (float (t0 && t1), qstr::immersive_no_holster_or_button_reload);
	// VRGiveEntWeapon(self, cVR_OffHand, WID_SUPER_SHOTGUN, 0, 0);
	qc::VRGiveEntWeapon (G->self, qk::cVR_OffHand, 5.0f, 0.0f, 0.0f);
	// VRTryReloadWeapon(self, cVR_OffHand, WID_SUPER_SHOTGUN, 0);
	qc::VRTryReloadWeapon (G->self, qk::cVR_OffHand, 5.0f, 0.0f);
	// VR_Reload_Check(VRGetEntWeaponClip(self, cVR_OffHand) == 2, sprintf("immersive: the super shotgun reloads as "
	t0 = qc::VRGetEntWeaponClip (G->self, qk::cVR_OffHand) == 2.0f;
	// "before (magazine %g, want 2)", VRGetEntWeaponClip(self, cVR_OffHand)));
	F (OFS_RETURN) = qc::VRGetEntWeaponClip (G->self, qk::cVR_OffHand);
	bi::sprintf (qstr::immersive_the_super_shotgun_reloads_as, F (OFS_RETURN));
	qc::VR_Reload_Check (t0, Str (QI (F (OFS_RETURN))));
	// VRGiveEntWeapon(self, cVR_OffHand, WID_NAILGUN, 0, 0);
	qc::VRGiveEntWeapon (G->self, qk::cVR_OffHand, 6.0f, 0.0f, 0.0f);
	// VRSetEntWeaponClip(self, cVR_OffHand, 0);
	qc::VRSetEntWeaponClip (G->self, qk::cVR_OffHand, 0.0f);
	// self.ammo_nails = 50;
	self.set (&qfields::ammo_nails, 50.0f);
	// VRTryReloadWeapon(self, cVR_OffHand, WID_NAILGUN, 0);
	qc::VRTryReloadWeapon (G->self, qk::cVR_OffHand, 6.0f, 0.0f);
	// VR_Reload_Check(VRGetEntWeaponClip(self, cVR_OffHand) == 0 && self.ammo_nails == 50,
	t0 = qc::VRGetEntWeaponClip (G->self, qk::cVR_OffHand) == 0.0f;
	if (QI (t0))
	{
		t1 = self->ammo_nails == 50.0f;
	}
	// "immersive: no holster or button reload for the nailgun (magazines)");
	qc::VR_Reload_Check (float (t0 && t1), qstr::immersive_no_holster_or_button_reload_2);
	// cvar_set("vr_reload_mode", "2");
	bi::cvar_set (qstr::vr_reload_mode, qstr::n2);
	// VRTryReloadWeapon(self, cVR_OffHand, WID_NAILGUN, 0);
	qc::VRTryReloadWeapon (G->self, qk::cVR_OffHand, 6.0f, 0.0f);
	// VR_Reload_Check(VRGetEntWeaponClip(self, cVR_OffHand) == 24 && !VR_Reload_MagIn(self, cVR_OffHand),
	t0 = qc::VRGetEntWeaponClip (G->self, qk::cVR_OffHand) == 24.0f;
	if (QI (t0))
	{
		t1 = !qc::VR_Reload_MagIn (G->self, qk::cVR_OffHand);
	}
	t0 = t0 && t1;
	// VRGetEntWeaponClip(self, cVR_OffHand)));
	F (OFS_RETURN) = qc::VRGetEntWeaponClip (G->self, qk::cVR_OffHand);
	bi::sprintf (qstr::hip_holsters_the_nailgun_reloads_at, F (OFS_RETURN));
	qc::VR_Reload_Check (t0, Str (QI (F (OFS_RETURN))));
	// cvar_set("vr_reload_mode", "0");
	bi::cvar_set (qstr::vr_reload_mode, qstr::n0);
	// VR_Reload_Check(!VRIsWeaponReloadingEnabledFor(self, cVR_OffHand) && !VR_Reload_Immersive(), "off: no magazines");
	t0 = !qc::VRIsWeaponReloadingEnabledFor (self, G->self, qk::cVR_OffHand);
	if (QI (t0))
	{
		t1 = !qc::VR_Reload_Immersive ();
	}
	qc::VR_Reload_Check (float (t0 && t1), qstr::off_no_magazines);
	// cvar_set("vr_reload_mode", "2");
	bi::cvar_set (qstr::vr_reload_mode, qstr::n2);
	// cvar_set("vr_reload_mode_shot", "3");
	bi::cvar_set (qstr::vr_reload_mode_shot, qstr::n3);
	// VR_Reload_Check(VR_Reload_ManualFor(WID_SHOTGUN) && !VR_Reload_ManualFor(WID_NAILGUN) && VR_Reload_Immersive(),
	t0 = qc::VR_Reload_ManualFor (4.0f);
	t1 = t0 != 0.0f;
	if (QI (t1))
	{
		t1 = !qc::VR_Reload_ManualFor (6.0f);
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		F (OFS_RETURN) = qc::VR_Reload_Immersive ();
	}
	// "override: the shotgun (3) loads by hand, the nailgun follows the global (2)");
	qc::VR_Reload_Check (float (t0 && F (OFS_RETURN)), qstr::override_the_shotgun_3_loads_by);
	// VRGiveEntWeapon(self, cVR_OffHand, WID_NAILGUN, 0, 0);
	qc::VRGiveEntWeapon (G->self, qk::cVR_OffHand, 6.0f, 0.0f, 0.0f);
	// VRSetEntWeaponClip(self, cVR_OffHand, 0);
	qc::VRSetEntWeaponClip (G->self, qk::cVR_OffHand, 0.0f);
	// self.ammo_nails = 50;
	self.set (&qfields::ammo_nails, 50.0f);
	// VRTryReloadWeapon(self, cVR_OffHand, WID_NAILGUN, 0);
	qc::VRTryReloadWeapon (G->self, qk::cVR_OffHand, 6.0f, 0.0f);
	// VR_Reload_Check(VRGetEntWeaponClip(self, cVR_OffHand) == 24, sprintf("override: the nailgun reloads at the hip "
	t0 = qc::VRGetEntWeaponClip (G->self, qk::cVR_OffHand) == 24.0f;
	// "(magazine %g, want 24)", VRGetEntWeaponClip(self, cVR_OffHand)));
	F (OFS_RETURN) = qc::VRGetEntWeaponClip (G->self, qk::cVR_OffHand);
	bi::sprintf (qstr::override_the_nailgun_reloads_at_the, F (OFS_RETURN));
	qc::VR_Reload_Check (t0, Str (QI (F (OFS_RETURN))));
	// VRGiveEntWeapon(self, cVR_OffHand, WID_SHOTGUN, 0, 0);
	qc::VRGiveEntWeapon (G->self, qk::cVR_OffHand, 4.0f, 0.0f, 0.0f);
	// VRSetEntWeaponClip(self, cVR_OffHand, 0);
	qc::VRSetEntWeaponClip (G->self, qk::cVR_OffHand, 0.0f);
	// self.ammo_shells = 10;
	self.set (&qfields::ammo_shells, 10.0f);
	// VRTryReloadWeapon(self, cVR_OffHand, WID_SHOTGUN, 0);
	qc::VRTryReloadWeapon (G->self, qk::cVR_OffHand, 4.0f, 0.0f);
	// VR_Reload_Check(VRGetEntWeaponClip(self, cVR_OffHand) == 0 && self.ammo_shells == 10,
	t0 = qc::VRGetEntWeaponClip (G->self, qk::cVR_OffHand) == 0.0f;
	if (QI (t0))
	{
		t1 = self->ammo_shells == 10.0f;
	}
	// "override: no holster reload for the shotgun (by hand)");
	qc::VR_Reload_Check (float (t0 && t1), qstr::override_no_holster_reload_for_the);
	// cvar_set("vr_reload_mode", "3");
	bi::cvar_set (qstr::vr_reload_mode, qstr::n3);
	// cvar_set("vr_reload_mode_shot", "-1");
	bi::cvar_set (qstr::vr_reload_mode_shot, qstr::n1_2);
	// cvar_set("vr_reload_mode_nail", "2");
	bi::cvar_set (qstr::vr_reload_mode_nail, qstr::n2);
	// cvar_set("vr_reload_mode_sshot", "0");
	bi::cvar_set (qstr::vr_reload_mode_sshot, qstr::n0);
	// VR_Reload_Check(VR_Reload_ManualFor(WID_SHOTGUN) && !VR_Reload_ManualFor(WID_NAILGUN) && !VRIsWeaponReloadingEnabledForWeapon(self, WID_SUPER_SHOTGUN),
	t0 = qc::VR_Reload_ManualFor (4.0f);
	t1 = t0 != 0.0f;
	if (QI (t1))
	{
		t1 = !qc::VR_Reload_ManualFor (6.0f);
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		t1 = !qc::VRIsWeaponReloadingEnabledForWeapon (G->self, 5.0f);
	}
	// "override: global 3, the shotgun follows it, the nailgun (2) at the hip, the super shotgun (0) off");
	qc::VR_Reload_Check (float (t0 && t1), qstr::override_global_3_the_shotgun_follows);
	// VRGiveEntWeapon(self, cVR_OffHand, WID_NAILGUN, 0, 0);
	qc::VRGiveEntWeapon (G->self, qk::cVR_OffHand, 6.0f, 0.0f, 0.0f);
	// VRSetEntWeaponClip(self, cVR_OffHand, 0);
	qc::VRSetEntWeaponClip (G->self, qk::cVR_OffHand, 0.0f);
	// VRTryReloadWeapon(self, cVR_OffHand, WID_NAILGUN, 0);
	qc::VRTryReloadWeapon (G->self, qk::cVR_OffHand, 6.0f, 0.0f);
	// VR_Reload_Check(VRGetEntWeaponClip(self, cVR_OffHand) == 24 && !VR_Reload_MagIn(self, cVR_OffHand),
	t0 = qc::VRGetEntWeaponClip (G->self, qk::cVR_OffHand) == 24.0f && !qc::VR_Reload_MagIn (G->self, qk::cVR_OffHand);
	// sprintf("override: the nailgun (2) reloads at the hip, no magazine (magazine %g)", VRGetEntWeaponClip(self, cVR_OffHand)));
	F (OFS_RETURN) = qc::VRGetEntWeaponClip (G->self, qk::cVR_OffHand);
	bi::sprintf (qstr::override_the_nailgun_2_reloads_at, F (OFS_RETURN));
	qc::VR_Reload_Check (t0, Str (QI (F (OFS_RETURN))));
	// cvar_set("vr_reload_mode_nail", "-1");
	bi::cvar_set (qstr::vr_reload_mode_nail, qstr::n1_2);
	// cvar_set("vr_reload_mode_sshot", "-1");
	bi::cvar_set (qstr::vr_reload_mode_sshot, qstr::n1_2);
	// cvar_set("vr_reload_mode", "0");
	bi::cvar_set (qstr::vr_reload_mode, qstr::n0);
	// VRGiveEntWeapon(self, cVR_OffHand, WID_SHOTGUN, 0, 0);
	qc::VRGiveEntWeapon (G->self, qk::cVR_OffHand, 4.0f, 0.0f, 0.0f);
	// VRSetEntWeaponClip(self, cVR_OffHand, 0);
	qc::VRSetEntWeaponClip (G->self, qk::cVR_OffHand, 0.0f);
	// self.ammo_shells = 20;
	self.set (&qfields::ammo_shells, 20.0f);
	// VR_Reload_AmmoChanged(self);
	qc::VR_Reload_AmmoChanged (G->self);
	// cvar_set("vr_reload_mode", ftos(mode));
	bi::cvar_set (qstr::vr_reload_mode, Str (QI (bi::ftos (mode).bits ())));
	// cvar_set("vr_reload_shell_pairs", ftos(pairs));
	bi::cvar_set (qstr::vr_reload_shell_pairs, Str (QI (bi::ftos (pairs).bits ())));
	// cvar_set("vr_reload_ssg_break", ftos(ssgBreak));
	bi::cvar_set (qstr::vr_reload_ssg_break, Str (QI (bi::ftos (ssgBreak).bits ())));
	// VR_Test_Verdict();
	qc::VR_Test_Verdict ();
	// };
}

// vr_reload_test.qc:522
void VR_Reload_TestLoosePlace (float xHow)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_TestLoosePlace);
	const Ent self = game::self ();
	float t6 = F (80287); // (read before written on a path: the VM's slot)
	float w, aid, wid, ternary, front, ternary_77505, n, ternary_77507, lies, t2;
	int r, t3;
	glm::vec3 axis, face, port, perp, ternary_77520, ang, at, ref, v0, v1;
	// float w = VRGetEntWeapon(self, cVR_OffHand);
	t2 = self->weapon2;
	w = (self->weapon * 0.0f) + t2;
	// float aid = VR_Reload_AmmoFor(self, cVR_OffHand);
	aid = qc::VR_Reload_AmmoFor (G->self, qk::cVR_OffHand);
	// if(aid < 0 || self.offloadportaxis == '0 0 0')
	t3 = QI (aid < 0.0f);
	if (!t3)
	{
		t6 = qveq (self->offloadportaxis, glm::vec3 (0.0f, 0.0f, 0.0f));
	}
	if (QF (t3) || t6)
	{
		// bprint("reload: the off hand holds no gun that loads by hand (or no load point from the engine)\n");
		bi::bprint (qstr::reload_the_off_hand_holds_no);
		// return;
		return;
	}
	// float wid = VR_Reload_UsesMag(w) ? w : 0;
	t3 = QI (qc::VR_Reload_UsesMag (w) != 0.0f);
	if (t3)
	{
		ternary = w;
	}
	else
	{
		ternary = 0.0f;
	}
	wid = ternary;
	// float front = VR_Reload_IsFront(w) ? w : 0;
	t3 = QI (qc::VR_Reload_IsFront (game::self (), w) != 0.0f);
	if (t3)
	{
		ternary_77505 = w;
	}
	else
	{
		ternary_77505 = 0.0f;
	}
	front = ternary_77505;
	// float n = w == WID_SUPER_SHOTGUN ? 2 : 1;
	if (w == 5.0f)
	{
		ternary_77507 = 2.0f;
	}
	else
	{
		ternary_77507 = 1.0f;
	}
	n = ternary_77507;
	// if(wid)
	if (wid != 0.0f)
	{
		// n = min(WeaponIdToBaseClipSize(w), VR_AmmoUtil_GetAmmoCountByAmmoId(self, aid));
		t3 = QI (qc::WeaponIdToBaseClipSize (w));
		n = qbi::min_ (QF (t3), qc::VR_AmmoUtil_GetAmmoCountByAmmoId (G->self, aid));
	}
	// VR_AmmoUtil_AddAmmoCountByAmmoId(self, aid, -n);
	qc::VR_AmmoUtil_AddAmmoCountByAmmoId (G->self, aid, 0.0f - n);
	// VR_Reload_AmmoChanged(self);
	qc::VR_Reload_AmmoChanged (G->self);
	// vector axis = self.offloadportaxis;
	axis = self->offloadportaxis;
	// vector face = self.offloadportface;
	face = self->offloadportface;
	// vector port = self.offloadportpos;
	port = self->offloadportpos;
	// vector perp = '0 0 0';
	perp = glm::vec3 (0.0f, 0.0f, 0.0f);
	// if(xHow == 1)
	if (xHow == 1.0f)
	{
		// perp = VR_Cross(axis, face);
		perp = qc::VR_Cross (axis, face);
		// if(vlen(perp) < 0.2)
		t3 = QI (qbi::vlen (perp) < 0.200000003f);
		if (t3)
		{
			// perp = VR_Cross(axis, '0 0 1');
			perp = qc::VR_Cross (axis, glm::vec3 (0.0f, 0.0f, 1.0f));
		}
		// if(vlen(perp) < 0.2)
		t3 = QI (qbi::vlen (perp) < 0.200000003f);
		if (t3)
		{
			// perp = VR_Cross(axis, '1 0 0');
			perp = qc::VR_Cross (axis, glm::vec3 (1.0f, 0.0f, 0.0f));
		}
		// axis = normalize(perp);
		axis = qbi::normalize (perp);
	}
	// if(xHow == 4)
	if (xHow == 4.0f)
	{
		// axis = axis * -1;
		axis = axis * -1.0f;
	}
	// if(xHow == 2)
	if (xHow == 2.0f)
	{
		// axis_z = 0;
		axis.z = 0.0f;
		// axis = wid ? '0 0 1' : normalize(axis);
		if (wid != 0.0f)
		{
			ternary_77520 = glm::vec3 (0.0f, 0.0f, 1.0f);
		}
		else
		{
			ternary_77520 = qbi::normalize (axis);
		}
		axis = ternary_77520;
	}
	// vector ang = vectoangles(axis);
	ang = bi::vectoangles (axis);
	// if(wid)
	if (wid != 0.0f)
	{
		// ang_x = ang_x - 90; // (a magazine's feed end is its +z)
		ang.x = ang.x - 90.0f;
	}
	// vector at = port + face * 8;
	at = port + (face * 8.0f);
	// if(xHow == 1)
	switch (qcpp_case (xHow))
	{
		case 1:
			// at = port + face; // (right at the load point, still: only the way it lies keeps it out)
			at = port + face;
			// else if(xHow == 2)
			break;
		case 2:
			// traceline(port, port - '0 0 300', TRUE, self);
			bi::traceline (port, port - glm::vec3 (0.0f, 0.0f, 300.0f), 1.0f, G->self);
			// at = trace_endpos + '0 0 4';
			at = G->trace_endpos + glm::vec3 (0.0f, 0.0f, 4.0f);
			// else if(xHow == 3)
			break;
		case 3:
			// at = port + '0 0 8';
			at = port + glm::vec3 (0.0f, 0.0f, 8.0f);
			break;
	}
	// if(xHow == 4)
	if (xHow == 4.0f)
	{
		// at = port + face * 8;
		at = port + (face * 8.0f);
	}
	// vr_reload_make_front = front;
	G->vr_reload_make_front = front;
	// entity r = VR_Reload_MakeRound(wid, aid, n, at, ang);
	r = qc::VR_Reload_MakeRound (wid, aid, n, at, ang).ofs ();
	// if((wid && xHow != 2) || front)
	if ((wid && (xHow != 2.0f)) || front)
	{
		// setorigin(r, r.origin + (at - VR_Reload_RoundRef(r))); // (placed by its top, its butt)
		v0 = E (r)->origin;
		v1 = at - qc::VR_Reload_RoundRef (Ent (r));
		bi::setorigin (Ent (r), v0 + v1);
	}
	// if(xHow == 0 || xHow == 4)
	if ((xHow == 0.0f) || (xHow == 4.0f))
	{
		// r.velocity = face * -200;
		Ent (r).set (&qfields::velocity, face * -200.0f);
	}
	// r.flags = r.flags - (r.flags & FL_ONGROUND);
	t3 = QI (E (r)->flags - (float)((int)E (r)->flags & (int)qk::FL_ONGROUND));
	Ent (r).set (&qfields::flags, QF (t3));
	// vector ref = VR_Reload_RoundRef(r);
	ref = qc::VR_Reload_RoundRef (Ent (r));
	// float lies = VR_Reload_RoundAxis(r) * self.offloadportaxis;
	QSETV (OFS_RETURN, qc::VR_Reload_RoundAxis (Ent (r)));
	lies = qdot (QV (OFS_RETURN), self->offloadportaxis);
	// VR_Reload_Desc(r), xHow, vlen(ref - port), lies));
	t3 = QI (qc::VR_Reload_Desc (Ent (r)).bits ());
	F (OFS_RETURN) = qbi::vlen (ref - port);
	bi::bprint (bi::sprintf (qstr::reload_s_placed_loose_way_g, t3, xHow, F (OFS_RETURN), lies));
	// };
}

// vr_reload_test.qc:608
void VR_Reload_TestLooseReport (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_TestLooseReport);
	float t1, t2;
	int r, t0;
	glm::vec3 ref, ternary, v0;
	// entity r = VR_Reload_NextRound(world);
	r = qc::VR_Reload_NextRound (G->world).ofs ();
	// while(r)
	for (;;)
	{
		frame.loop ();
		if (!r)
			break;
		// if(r.carry_player == world)
		if (E (r)->carry_player == G->world)
		{
			// vector ref = r.vr_ammo_wid ? VR_Reload_MagRef(r) : r.origin;
			if (E (r)->vr_ammo_wid != 0.0f)
			{
				v0 = qc::VR_Reload_MagRef (Ent (r));
				ternary = v0;
			}
			else
			{
				ternary = E (r)->origin;
			}
			ref = ternary;
			// "its axis, passing %g\n", VR_Reload_Desc(r), vlen(ref - self.offloadportpos),
			t0 = QI (qc::VR_Reload_Desc (Ent (r)).bits ());
			F (OFS_RETURN) = qbi::vlen (ref - self->offloadportpos);
			// (ref - self.offloadportpos) * self.offloadportface, VR_Reload_RoundAxis(r) * self.offloadportaxis,
			t1 = qdot (ref - self->offloadportpos, self->offloadportface);
			t2 = F (OFS_RETURN);
			QSETV (OFS_RETURN, qc::VR_Reload_RoundAxis (Ent (r)));
			// r.vr_ammo_pass));
			bi::bprint (bi::sprintf (qstr::reload_loose_s_1f_units_from,
			                         t0,
			                         t2,
			                         t1,
			                         qdot (QV (OFS_RETURN), self->offloadportaxis),
			                         E (r)->vr_ammo_pass));
		}
		// r = VR_Reload_NextRound(r);
		r = qc::VR_Reload_NextRound (Ent (r)).ofs ();
	}
	// }
	// self.offloadportaxis, self.offloadportface));
	bi::bprint (
	    bi::sprintf (qstr::reload_the_off_hand_s_load, self->offloadportpos, self->offloadportaxis, self->offloadportface));
	// };
}

// vr_reload_test.qc:634
Ent VR_Reload_TestLyingGun (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_TestLyingGun);
	float t1 = F (80287); // (read before written on a path: the VM's slot)
	float bestDist, ssgOpen, ternary, t0;
	int best, g_;
	// entity best = world;
	best = G->world.ofs ();
	// float bestDist = 100000;
	bestDist = 100000.0f;
	// for(entity g = find(world, classname, "thrown_weapon"); g; g = find(g, classname, "thrown_weapon"))
	g_ = bi::find (G->world, fld::classname, qstr::thrown_weapon).ofs ();
	for (;;)
	{
		frame.loop ();
		if (!g_)
			break;
		// float ssgOpen = g.weapon == WID_SUPER_SHOTGUN && (g.weaponflags & QVR_WPNFLAG_SSG_OPEN);
		t0 = E (g_)->weapon == 5.0f;
		if (QI (t0))
		{
			t1 = (float)((int)E (g_)->weaponflags & (int)qk::QVR_WPNFLAG_SSG_OPEN);
		}
		ssgOpen = t0 && t1;
		// if(VR_Reload_PropAmmoFor(g) >= 0 && loadportof(g, ssgOpen ? cvar_hget(cvarh_vr_reload_ssg_open_angle) : 0) &&
		t0 = qc::VR_Reload_PropAmmoFor (Ent (g_)) >= 0.0f;
		if (QI (t0))
		{
			t1 = ssgOpen != 0.0f;
			if (QI (t1))
			{
				t1 = qbi::cvar_hget (G->cvarh_vr_reload_ssg_open_angle);
				ternary = t1;
			}
			else
			{
				ternary = 0.0f;
			}
			bi::loadportof (Ent (g_), ternary);
		}
		t0 = t0 && F (OFS_RETURN);
		if (QI (t0))
		{
			// vlen(g.origin - self.origin) < bestDist)
			t1 = qbi::vlen (E (g_)->origin - self->origin) < bestDist;
		}
		if (t0 && t1)
		{
			// best = g;
			best = g_;
			// bestDist = vlen(g.origin - self.origin);
			bestDist = qbi::vlen (E (g_)->origin - self->origin);
		}
		// }
		g_ = bi::find (Ent (g_), fld::classname, qstr::thrown_weapon).ofs ();
	}
	// return best;
	return Ent (best);
}

// vr_reload_test.qc:651
void VR_Reload_TestLying (float xStep)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_TestLying);
	const Ent self = game::self ();
	float t9 = F (80293); // (read before written on a path: the VM's slot)
	float ow, w, aid, wid, ternary, n, ternary_77515, ternary_77525, ternary_77526, t2, t5;
	int g_, e, h, r, ternary_77528, ternary_77529, t6;
	glm::vec3 inMag, hang, axis, ang, at, v0, v1;
	// if(xStep == 20)
	if (xStep == 20.0f)
	{
		// float ow = VRGetEntWeapon(self, cVR_OffHand);
		t2 = self->weapon2;
		ow = (self->weapon * 0.0f) + t2;
		// DropWeaponInHand(self, cVR_OffHand, ow, VRGetEntWeaponFlags(self, cVR_OffHand));
		t5 = self->weaponflags2;
		qc::DropWeaponInHand (self, G->self, qk::cVR_OffHand, ow, (self->weaponflags * 0.0f) + t5);
		// bprint(sprintf("reload: the off hand's gun (%g) let go of\n", ow));
		bi::bprint (bi::sprintf (qstr::reload_the_off_hand_s_gun, ow));
		// return;
		return;
	}
	// entity g = VR_Reload_TestLyingGun();
	g_ = qc::VR_Reload_TestLyingGun (self).ofs ();
	// if(!g)
	if (!g_)
	{
		// bprint("reload: no gun lying about that loads by hand\n");
		bi::bprint (qstr::reload_no_gun_lying_about_that);
		// return;
		return;
	}
	// if(xStep == 27)
	if (xStep == 27.0f)
	{
		// vector inMag = g.loadportpos - g.loadportaxis * 1.8;
		inMag = E (g_)->loadportpos - (E (g_)->loadportaxis * 1.79999995f);
		// vlen(shapenearest(g, inMag, inMag) - inMag), !(g.weaponflags & QVR_WPNFLAG_NOMAG)));
		F (OFS_RETURN) = qbi::vlen (bi::shapenearest (Ent (g_), inMag, inMag) - inMag);
		bi::bprint (bi::sprintf (qstr::reload_the_lying_s_s_body,
		                         E (g_)->netname.bits (),
		                         F (OFS_RETURN),
		                         float (!(float)((int)E (g_)->weaponflags & (int)qk::QVR_WPNFLAG_NOMAG))));
		// return;
		return;
	}
	// if(xStep == 23)
	if (xStep == 23.0f)
	{
		// for(entity e = find(world, classname, "thrown_weapon"); e; e = find(e, classname, "thrown_weapon"))
		e = bi::find (G->world, fld::classname, qstr::thrown_weapon).ofs ();
		for (;;)
		{
			frame.loop ();
			if (!e)
				break;
			// bprint(sprintf("reload: lying %s (%g): clip %g mag %g open %g, ", e.netname, e.weapon, e.weaponinst.wi_clip,
			// !(e.weaponflags & QVR_WPNFLAG_NOMAG), (e.weaponflags & QVR_WPNFLAG_SSG_OPEN) != 0));
			bi::bprint (bi::sprintf (qstr::reload_lying_s_g_clip_g,
			                         E (e)->netname.bits (),
			                         E (e)->weapon,
			                         E (E (e)->weaponinst)->wi_clip,
			                         float (!(float)((int)E (e)->weaponflags & (int)qk::QVR_WPNFLAG_NOMAG)),
			                         float ((float)((int)E (e)->weaponflags & (int)qk::QVR_WPNFLAG_SSG_OPEN) != 0.0f)));
			// bprint(sprintf("load point %v (way in %v, opening %v)\n", e.loadportpos, e.loadportaxis, e.loadportface));
			bi::bprint (
			    bi::sprintf (qstr::load_point_v_way_in_v, E (e)->loadportpos, E (e)->loadportaxis, E (e)->loadportface));
			// }
			e = bi::find (Ent (e), fld::classname, qstr::thrown_weapon).ofs ();
		}
		// return;
		return;
	}
	// if(xStep == 22)
	if (xStep == 22.0f)
	{
		// entity h = VR_Carry_Held(self, cVR_MainHand);
		h = qc::VR_Carry_Held (G->self, qk::cVR_MainHand).ofs ();
		// if(!h && VRIsHandEmpty(self, cVR_MainHand))
		t6 = QI (QCPP_ENOT (h));
		if (t6)
		{
			F (OFS_RETURN) = qc::VRIsHandEmpty (G->self, qk::cVR_MainHand);
		}
		if (QF (t6) && F (OFS_RETURN))
		{
			// VR_Reload_Take(cVR_MainHand); // (the pouch's last kind: run the step again to place it)
			qc::VR_Reload_Take (qk::cVR_MainHand);
			// bprint("reload: the main hand took a round from the pouch\n");
			bi::bprint (qstr::reload_the_main_hand_took_a);
			// return;
			return;
		}
		// if(!h || !VR_Reload_IsRound(h))
		t6 = QI (QCPP_ENOT (h));
		if (!t6)
		{
			t9 = !qc::VR_Reload_IsRound (Ent (h));
		}
		if (QF (t6) || t9)
		{
			// bprint("reload: the main hand holds no round\n");
			bi::bprint (qstr::reload_the_main_hand_holds_no);
			// return;
			return;
		}
		// vector hang = vectoangles(g.loadportaxis);
		hang = bi::vectoangles (E (g_)->loadportaxis);
		// if(h.vr_ammo_wid)
		if (E (h)->vr_ammo_wid != 0.0f)
		{
			// hang_x = hang_x - 90; // (a magazine's feed end is its +z)
			hang.x = hang.x - 90.0f;
		}
		// h.angles = hang;
		Ent (h).set (&qfields::angles, hang);
		// setorigin(h, h.origin + (g.loadportpos - VR_Reload_RoundRef(h)));
		v0 = E (h)->origin;
		v1 = E (g_)->loadportpos;
		v1 = v1 - qc::VR_Reload_RoundRef (Ent (h));
		bi::setorigin (Ent (h), v0 + v1);
		// bprint(sprintf("reload: %s held at the lying %s's load point\n", VR_Reload_Desc(h), g.netname));
		I (OFS_RETURN) = qc::VR_Reload_Desc (Ent (h)).id ();
		bi::bprint (bi::sprintf (qstr::reload_s_held_at_the_lying, F (OFS_RETURN), E (g_)->netname.bits ()));
		// (sysweap2: a round in a hand loads by the one free-gun loader, the in-hand code with that gun on the other hand)
		qc::reloadFreeLoad (1.0f, Ent (h));
		// return;
		return;
	}
	// float w = g.weapon;
	w = E (g_)->weapon;
	// float aid = VR_Reload_PropAmmoFor(g);
	aid = qc::VR_Reload_PropAmmoFor (Ent (g_));
	// float wid = VR_Reload_UsesMag(w) ? w : 0;
	t6 = QI (qc::VR_Reload_UsesMag (w) != 0.0f);
	if (t6)
	{
		ternary = w;
	}
	else
	{
		ternary = 0.0f;
	}
	wid = ternary;
	// float n = w == WID_SUPER_SHOTGUN ? 2 : 1;
	if (w == 5.0f)
	{
		ternary_77515 = 2.0f;
	}
	else
	{
		ternary_77515 = 1.0f;
	}
	n = ternary_77515;
	// if(wid)
	if (wid != 0.0f)
	{
		// n = min(WeaponIdToBaseClipSize(w), VR_AmmoUtil_GetAmmoCountByAmmoId(self, aid));
		t6 = QI (qc::WeaponIdToBaseClipSize (w));
		n = qbi::min_ (QF (t6), qc::VR_AmmoUtil_GetAmmoCountByAmmoId (G->self, aid));
	}
	// VR_AmmoUtil_AddAmmoCountByAmmoId(self, aid, -n);
	qc::VR_AmmoUtil_AddAmmoCountByAmmoId (G->self, aid, 0.0f - n);
	// VR_Reload_AmmoChanged(self);
	qc::VR_Reload_AmmoChanged (G->self);
	// vector axis = g.loadportaxis;
	axis = E (g_)->loadportaxis;
	// if(xStep == 24)
	if (xStep == 24.0f)
	{
		// axis = VR_Cross(axis, g.loadportface);
		axis = qc::VR_Cross (axis, E (g_)->loadportface);
		// if(vlen(axis) < 0.2)
		t6 = QI (qbi::vlen (axis) < 0.200000003f);
		if (t6)
		{
			// axis = VR_Cross(g.loadportaxis, '0 0 1');
			axis = qc::VR_Cross (E (g_)->loadportaxis, glm::vec3 (0.0f, 0.0f, 1.0f));
		}
		// axis = normalize(axis);
		axis = qbi::normalize (axis);
	}
	// vector ang = vectoangles(axis);
	ang = bi::vectoangles (axis);
	// if(wid)
	if (wid != 0.0f)
	{
		// ang_x = ang_x - 90;
		ang.x = ang.x - 90.0f;
	}
	// vector at = g.loadportpos + g.loadportface * (xStep == 24 ? 1 : 8);
	v0 = E (g_)->loadportpos;
	v1 = E (g_)->loadportface;
	if (xStep == 24.0f)
	{
		ternary_77525 = 1.0f;
	}
	else
	{
		ternary_77525 = 8.0f;
	}
	at = v0 + (v1 * ternary_77525);
	// if(xStep == 26)
	if (xStep == 26.0f)
	{
		// at = g.loadportpos + '0 0 6';
		at = E (g_)->loadportpos + glm::vec3 (0.0f, 0.0f, 6.0f);
	}
	// vr_reload_make_front = VR_Reload_IsFront(w) ? w : 0;
	t6 = QI (qc::VR_Reload_IsFront (game::self (), w) != 0.0f);
	if (t6)
	{
		ternary_77526 = w;
	}
	else
	{
		ternary_77526 = 0.0f;
	}
	G->vr_reload_make_front = ternary_77526;
	// entity r = VR_Reload_MakeRound(wid, aid, n, at, ang);
	r = qc::VR_Reload_MakeRound (wid, aid, n, at, ang).ofs ();
	// setorigin(r, r.origin + (at - VR_Reload_RoundRef(r)));
	v0 = E (r)->origin;
	v1 = at - qc::VR_Reload_RoundRef (Ent (r));
	bi::setorigin (Ent (r), v0 + v1);
	// if(xStep == 21)
	if (xStep == 21.0f)
	{
		// r.velocity = g.loadportface * -200;
		Ent (r).set (&qfields::velocity, E (g_)->loadportface * -200.0f);
	}
	// r.flags = r.flags - (r.flags & FL_ONGROUND);
	t6 = QI (E (r)->flags - (float)((int)E (r)->flags & (int)qk::FL_ONGROUND));
	Ent (r).set (&qfields::flags, QF (t6));
	// bprint(sprintf("reload: %s placed loose at the lying %s (%s)\n", VR_Reload_Desc(r), g.netname,
	// xStep == 21 ? "tossed in" : xStep == 26 ? "dropped from above" : "sideways"));
	t9 = qc::VR_Reload_Desc (Ent (r)).bits ();
	if (xStep == 21.0f)
	{
		ternary_77528 = qstr::tossed_in.id ();
	}
	else
	{
		if (xStep == 26.0f)
		{
			ternary_77529 = qstr::dropped_from_above.id ();
		}
		else
		{
			ternary_77529 = qstr::sideways.id ();
		}
		ternary_77528 = ternary_77529;
	}
	bi::bprint (bi::sprintf (qstr::reload_s_placed_loose_at_the, t9, E (g_)->netname.bits (), ternary_77528));
	// };
}

// vr_reload_test.qc:755
glm::vec3 VR_Reload_TestBoxNearest (Ent e, glm::vec3 xA, glm::vec3 xB)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_TestBoxNearest);
	float bestDist, i, t12;
	glm::vec3 lo, hi, best, p, q;
	// vector lo = e.origin + e.mins;
	lo = E (e)->origin + E (e)->mins;
	// vector hi = e.origin + e.maxs;
	hi = E (e)->origin + E (e)->maxs;
	// vector best = e.origin;
	best = E (e)->origin;
	// float bestDist = 100000;
	bestDist = 100000.0f;
	// for(float i = 0; i <= 8; i++)
	i = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(i <= 8.0f))
			break;
		// vector p = xA + (xB - xA) * (i / 8);
		p = xA + ((xB - xA) * (i / 8.0f));
		// vector q = p;
		q = p;
		// q_x = max(lo_x, min(hi_x, p_x));
		q.x = qbi::max_ (lo.x, qbi::min_ (hi.x, p.x));
		// q_y = max(lo_y, min(hi_y, p_y));
		q.y = qbi::max_ (lo.y, qbi::min_ (hi.y, p.y));
		// q_z = max(lo_z, min(hi_z, p_z));
		q.z = qbi::max_ (lo.z, qbi::min_ (hi.z, p.z));
		// if(vlen(q - p) < bestDist)
		t12 = qbi::vlen (q - p) < bestDist;
		if (QI (t12))
		{
			// bestDist = vlen(q - p);
			bestDist = qbi::vlen (q - p);
			// best = q;
			best = q;
		}
		// }
		i = i + 1.0f;
	}
	// return best;
	return best;
}

// vr_reload_test.qc:777
float VR_Reload_TestSegDist (glm::vec3 xA, glm::vec3 xB, glm::vec3 xP)
{
	const FnFrame frame (fnum::VR_Reload_TestSegDist);
	float t, t0;
	// float t = max(0, min(1, ((xP - xA) * (xB - xA)) / max(0.001, (xB - xA) * (xB - xA))));
	t0 = qdot (xP - xA, xB - xA);
	t0 = t0 / qbi::max_ (0.00100000005f, qdot (xB - xA, xB - xA));
	t = qbi::max_ (0.0f, qbi::min_ (1.0f, t0));
	// return vlen(xA + (xB - xA) * t - xP);
	return qbi::vlen ((xA + ((xB - xA) * t)) - xP);
}

// vr_reload_test.qc:783
void VR_Reload_TestHeldShape (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_TestHeldShape);
	float magShape, magBox, barrelShape, barrelBox;
	int held;
	glm::vec3 m0, m1, b, m, p0, v0;
	bool t0;
	// entity held = VR_Carry_Held(self, cVR_MainHand);
	held = qc::VR_Carry_Held (self, qk::cVR_MainHand).ofs ();
	// if(!held)
	if (!held)
	{
		// bprint("reload: the main hand holds no prop\n");
		bi::bprint (qstr::reload_the_main_hand_holds_no_2);
		// return;
		return;
	}
	// vector m0 = self.offloadportpos;
	m0 = self->offloadportpos;
	// vector m1 = m0;
	m1 = m0;
	// if(VR_Reload_HasMagBox(self, cVR_OffHand))
	t0 = qc::VR_Reload_HasMagBox (self, 0.0f) != 0.0f;
	if (t0)
	{
		// m0 = VR_Reload_MagBoxPos(self, cVR_OffHand) - VR_Reload_MagBoxUp(self, cVR_OffHand);
		v0 = qc::VR_Reload_MagBoxPos (self, qk::cVR_OffHand);
		m0 = v0 - qc::VR_Reload_MagBoxUp (self, qk::cVR_OffHand);
		// m1 = VR_Reload_MagBoxPos(self, cVR_OffHand) + VR_Reload_MagBoxUp(self, cVR_OffHand);
		v0 = qc::VR_Reload_MagBoxPos (self, qk::cVR_OffHand);
		m1 = v0 + qc::VR_Reload_MagBoxUp (self, qk::cVR_OffHand);
	}
	// float magShape = VR_Reload_MagDist(self, cVR_OffHand, shapenearest(held, m0, m1));
	bi::shapenearest (Ent (held), m0, m1);
	magShape = qc::VR_Reload_MagDist (self, qk::cVR_OffHand, QV (OFS_RETURN));
	// float magBox = VR_Reload_MagDist(self, cVR_OffHand, VR_Reload_TestBoxNearest(held, m0, m1));
	QSETV (OFS_RETURN, qc::VR_Reload_TestBoxNearest (Ent (held), m0, m1));
	magBox = qc::VR_Reload_MagDist (self, qk::cVR_OffHand, QV (OFS_RETURN));
	// vector b = self.offloadportpos;
	b = self->offloadportpos;
	// vector m = self.offmuzzlepos;
	m = self->offmuzzlepos;
	// vector p0 = b + (m - b) * 0.6;
	p0 = b + ((m - b) * 0.600000024f);
	// float barrelShape = VR_Reload_TestSegDist(p0, m, shapenearest(held, p0, m));
	barrelShape = qc::VR_Reload_TestSegDist (p0, m, bi::shapenearest (Ent (held), p0, m));
	// float barrelBox = VR_Reload_TestSegDist(p0, m, VR_Reload_TestBoxNearest(held, p0, m));
	barrelBox = qc::VR_Reload_TestSegDist (p0, m, qc::VR_Reload_TestBoxNearest (Ent (held), p0, m));
	// "%.2f\n", held.model, magShape, magBox, barrelShape, barrelBox));
	bi::bprint (
	    bi::sprintf (qstr::reload_the_held_s_from_the, E (held)->model.bits (), magShape, magBox, barrelShape, barrelBox));
	// };
}

// vr_reload_test.qc:814
void VR_Reload_TestHeldAt (float xRight)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_TestHeldAt);
	const Ent self = game::self ();
	float t2 = F (80293); // (read before written on a path: the VM's slot)
	float ternary, gone, t0;
	int r, what, ternary_77510, ternary_77511;
	glm::vec3 axis, ang, v0, v1;
	// entity r = VR_Carry_Held(self, cVR_MainHand);
	r = qc::VR_Carry_Held (G->self, qk::cVR_MainHand).ofs ();
	// if(r == world || !VR_Reload_IsRound(r) || self.offloadportaxis == '0 0 0')
	t0 = r == G->world.ofs ();
	if (!QI (t0))
	{
		t2 = !qc::VR_Reload_IsRound (Ent (r));
	}
	if ((t0 || t2) || qveq (self->offloadportaxis, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		// bprint("reload: the main hand holds no round (or the off hand no gun with a load point)\n");
		bi::bprint (qstr::reload_the_main_hand_holds_no_3);
		// return;
		return;
	}
	// vector axis = self.offloadportaxis * (xRight ? 1 : -1);
	v0 = self->offloadportaxis;
	if (xRight != 0.0f)
	{
		ternary = 1.0f;
	}
	else
	{
		ternary = -1.0f;
	}
	axis = v0 * ternary;
	// vector ang = vectoangles(axis);
	ang = bi::vectoangles (axis);
	// if(r.vr_ammo_wid || r.model == VR_RELOAD_MULTI)
	t0 = E (r)->vr_ammo_wid;
	t2 = t0 != 0.0f;
	if (!QI (t2))
	{
		t2 = QCPP_SEQ (E (r)->model, G->VR_RELOAD_MULTI_);
	}
	if (t0 || t2)
	{
		// ang_x = ang_x - 90; // (a magazine's feed end is its +z; the multi-grenade's nose, progs/mervup.mdl's top)
		ang.x = ang.x - 90.0f;
	}
	// r.angles = ang;
	Ent (r).set (&qfields::angles, ang);
	// setorigin(r, r.origin + (self.offloadportpos - VR_Reload_RoundRef(r)));
	v0 = E (r)->origin;
	v1 = self->offloadportpos;
	v1 = v1 - qc::VR_Reload_RoundRef (Ent (r));
	bi::setorigin (Ent (r), v0 + v1);
	// r.vr_ammo_full = FALSE;
	Ent (r).set (&qfields::vr_ammo_full, 0.0f);
	// string what = VR_Reload_Desc(r);
	what = qc::VR_Reload_Desc (Ent (r)).id ();
	// float gone = VR_Reload_HeldFrame(cVR_MainHand, r);
	gone = qc::VR_Reload_HeldFrame (qk::cVR_MainHand, Ent (r));
	// bprint(sprintf("reload: %s held at the load point %s: %s\n", what, xRight ? "the right way" : "the wrong way round",
	if (xRight != 0.0f)
	{
		ternary_77510 = qstr::the_right_way.id ();
	}
	else
	{
		ternary_77510 = qstr::the_wrong_way_round.id ();
		// gone ? "loaded" : "not loaded"));
	}
	if (gone != 0.0f)
	{
		ternary_77511 = qstr::loaded.id ();
	}
	else
	{
		ternary_77511 = qstr::not_loaded.id ();
	}
	bi::bprint (bi::sprintf (qstr::reload_s_held_at_the_load, what, ternary_77510, ternary_77511));
	// };
}

// vr_reload_test.qc:838
void VR_Reload_TestReinsert ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_TestReinsert);
	const Ent self = game::self ();
	float old, oldTime, k, extra, ternary, ternary_77505, ternary_77506, reach, boundary, lenient, reach2, j, delay,
	    ternary_77516, ago, ternary_77518, rearmed;
	int r, ternary_77520, t0;
	glm::vec3 desired, v0;
	// float old = cvar_hget(cvarh_vr_reload_reinsert_clearance);
	old = qbi::cvar_hget (G->cvarh_vr_reload_reinsert_clearance);
	// float oldTime = cvar_hget(cvarh_vr_reload_reinsert_time);
	oldTime = qbi::cvar_hget (G->cvarh_vr_reload_reinsert_time);
	// VR_Test_BeginFlags("reload reinsertion", VR_TEST_LOUD);
	qc::VR_Test_BeginFlags (qstr::reload_reinsertion, qk::VR_TEST_LOUD);
	// VR_Reload_TestSetup();
	qc::VR_Reload_TestSetup (self);
	// VR_WeaponUtil_EntAddWeapon(self, WID_NAILGUN);
	qc::VR_WeaponUtil_EntAddWeapon (G->self, 6.0f);
	// VRGiveEntWeapon(self, cVR_OffHand, WID_NAILGUN, QVR_WPNFLAG_NOMAG, 0);
	qc::VRGiveEntWeapon (G->self, qk::cVR_OffHand, 6.0f, qk::QVR_WPNFLAG_NOMAG, 0.0f);
	// self.ammo_nails = 100;
	self.set (&qfields::ammo_nails, 100.0f);
	// VR_Reload_PlayerFrame();
	qc::VR_Reload_PlayerFrame ();
	// VR_Reload_Take(cVR_MainHand);
	qc::VR_Reload_Take (qk::cVR_MainHand);
	// entity r = VR_Carry_Held(self, cVR_MainHand);
	r = qc::VR_Carry_Held (G->self, qk::cVR_MainHand).ofs ();
	// if(r == world)
	if (r == G->world.ofs ())
	{
		// bprint("reload: FAIL reinsertion test needs immersive reloading\n");
		bi::bprint (qstr::reload_fail_reinsertion_test_needs);
		// return;
		return;
	}
	// self.offloadportpos = self.origin + '0 0 80';
	self.set (&qfields::offloadportpos, self->origin + glm::vec3 (0.0f, 0.0f, 80.0f));
	// for(float k = 0; k < 4; k++)
	k = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(k < 4.0f))
			break;
		// float extra = k == 0 ? -2 : k == 1 ? 0 : k == 2 ? 4 : 10;
		if (k == 0.0f)
		{
			ternary = -2.0f;
		}
		else
		{
			if (k == 1.0f)
			{
				ternary_77505 = 0.0f;
			}
			else
			{
				if (k == 2.0f)
				{
					ternary_77506 = 4.0f;
				}
				else
				{
					ternary_77506 = 10.0f;
				}
				ternary_77505 = ternary_77506;
			}
			ternary = ternary_77505;
		}
		extra = ternary;
		// cvar_set("vr_reload_reinsert_clearance", ftos(extra));
		bi::cvar_set (qstr::vr_reload_reinsert_clearance, Str (QI (bi::ftos (extra).bits ())));
		// float reach = VR_Reload_PortRadius(WID_NAILGUN) + VR_Reload_MagRadius(r.vr_ammo_wid);
		F (OFS_RETURN) = qc::VR_Reload_PortRadius (6.0f);
		t0 = QI (F (OFS_RETURN));
		reach = QF (t0) + qc::VR_Reload_MagRadius (E (r)->vr_ammo_wid);
		// float boundary = reach + max(0, extra);
		boundary = reach + qbi::max_ (0.0f, extra);
		// vector desired = self.offloadportpos + '1 0 0' * (boundary - 0.01);
		desired = self->offloadportpos + (glm::vec3 (1.0f, 0.0f, 0.0f) * (boundary - 0.00999999978f));
		// setorigin(r, r.origin + desired - VR_Reload_RoundRef(r));
		v0 = E (r)->origin + desired;
		v0 = v0 - qc::VR_Reload_RoundRef (Ent (r));
		bi::setorigin (Ent (r), v0);
		// r.vr_ammo_fresh = TRUE;
		Ent (r).set (&qfields::vr_ammo_fresh, 1.0f);
		// r.vr_ammo_fresh_at = time; // (just out: Reinsertion Delay not gone)
		Ent (r).set (&qfields::vr_ammo_fresh_at, G->time);
		// VR_Reload_HeldFrame(cVR_MainHand, r);
		qc::VR_Reload_HeldFrame (qk::cVR_MainHand, Ent (r));
		// VR_Reload_Check(r.vr_ammo_fresh, sprintf("clearance %g: held just inside stays fresh", extra));
		bi::sprintf (qstr::clearance_g_held_just_inside_stays, extra);
		qc::VR_Reload_Check (E (r)->vr_ammo_fresh, Str (QI (F (OFS_RETURN))));
		// desired = self.offloadportpos + '1 0 0' * (boundary + 0.01);
		desired = self->offloadportpos + (glm::vec3 (1.0f, 0.0f, 0.0f) * (boundary + 0.00999999978f));
		// setorigin(r, r.origin + desired - VR_Reload_RoundRef(r));
		v0 = E (r)->origin + desired;
		v0 = v0 - qc::VR_Reload_RoundRef (Ent (r));
		bi::setorigin (Ent (r), v0);
		// VR_Reload_HeldFrame(cVR_MainHand, r);
		qc::VR_Reload_HeldFrame (qk::cVR_MainHand, Ent (r));
		// VR_Reload_Check(!r.vr_ammo_fresh, sprintf("clearance %g: held just outside rearms", extra));
		t0 = QI (!E (r)->vr_ammo_fresh);
		bi::sprintf (qstr::clearance_g_held_just_outside_rearms, extra);
		qc::VR_Reload_Check (QF (t0), Str (QI (F (OFS_RETURN))));
		// float lenient = max(0, cvar_hget(cvarh_vr_reload_contact_leniency)) * VRMetersToUnits() / 100;
		t0 = QI (qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_reload_contact_leniency)));
		t0 = QI (QF (t0) * qc::VRMetersToUnits ());
		lenient = QF (t0) / 100.0f;
		// boundary = reach + 2 * lenient + max(0, extra);
		t0 = QI (reach + (2.0f * lenient));
		boundary = QF (t0) + qbi::max_ (0.0f, extra);
		// r.vr_ammo_fresh_from = self;
		Ent (r).set (&qfields::vr_ammo_fresh_from, G->self);
		// r.vr_ammo_fresh_at = time - max(0, cvar_hget(cvarh_vr_reload_eject_cooldown)) - 1;
		F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_reload_eject_cooldown);
		F (OFS_RETURN) = qbi::max_ (0.0f, F (OFS_RETURN));
		Ent (r).set (&qfields::vr_ammo_fresh_at, (G->time - F (OFS_RETURN)) - 1.0f);
		// desired = self.offloadportpos + '1 0 0' * (boundary - 0.01);
		desired = self->offloadportpos + (glm::vec3 (1.0f, 0.0f, 0.0f) * (boundary - 0.00999999978f));
		// setorigin(r, r.origin + desired - VR_Reload_RoundRef(r));
		v0 = E (r)->origin + desired;
		v0 = v0 - qc::VR_Reload_RoundRef (Ent (r));
		bi::setorigin (Ent (r), v0);
		// VR_Reload_Check(!VR_Reload_FreshLeft(r), sprintf("clearance %g: loose inside stays fresh", extra));
		t0 = QI (!qc::VR_Reload_FreshLeft (self, Ent (r)));
		bi::sprintf (qstr::clearance_g_loose_inside_stays_fresh, extra);
		qc::VR_Reload_Check (QF (t0), Str (QI (F (OFS_RETURN))));
		// desired = self.offloadportpos + '1 0 0' * (boundary + 0.01);
		desired = self->offloadportpos + (glm::vec3 (1.0f, 0.0f, 0.0f) * (boundary + 0.00999999978f));
		// setorigin(r, r.origin + desired - VR_Reload_RoundRef(r));
		v0 = E (r)->origin + desired;
		v0 = v0 - qc::VR_Reload_RoundRef (Ent (r));
		bi::setorigin (Ent (r), v0);
		// VR_Reload_Check(VR_Reload_FreshLeft(r), sprintf("clearance %g: loose outside rearms", extra));
		F (OFS_RETURN) = qc::VR_Reload_FreshLeft (self, Ent (r));
		t0 = QI (F (OFS_RETURN));
		bi::sprintf (qstr::clearance_g_loose_outside_rearms, extra);
		qc::VR_Reload_Check (QF (t0), Str (QI (F (OFS_RETURN))));
		// }
		k = k + 1.0f;
	}
	// VR_WeaponUtil_EntAddWeapon(self, WID_SUPER_NAILGUN);
	qc::VR_WeaponUtil_EntAddWeapon (G->self, 7.0f);
	// VRGiveEntWeapon(self, cVR_MainHand, WID_SUPER_NAILGUN, QVR_WPNFLAG_NOMAG, 0);
	qc::VRGiveEntWeapon (G->self, qk::cVR_MainHand, 7.0f, qk::QVR_WPNFLAG_NOMAG, 0.0f);
	// self.loadportpos = self.offloadportpos + '120 0 0';
	self.set (&qfields::loadportpos, self->offloadportpos + glm::vec3 (120.0f, 0.0f, 0.0f));
	// setorigin(r, r.origin + self.loadportpos - VR_Reload_RoundRef(r));
	v0 = E (r)->origin + self->loadportpos;
	v0 = v0 - qc::VR_Reload_RoundRef (Ent (r));
	bi::setorigin (Ent (r), v0);
	// VR_Reload_Check(!VR_Reload_FreshLeft(r), "loose: clearing one gun cannot rearm inside the other gun");
	qc::VR_Reload_Check (float (!qc::VR_Reload_FreshLeft (self, Ent (r))), qstr::loose_clearing_one_gun_cannot_rearm);
	// setorigin(r, r.origin + '0 0 120');
	bi::setorigin (Ent (r), E (r)->origin + glm::vec3 (0.0f, 0.0f, 120.0f));
	// r.vr_ammo_fresh_at = time + 1;
	Ent (r).set (&qfields::vr_ammo_fresh_at, G->time + 1.0f);
	// VR_Reload_Check(!VR_Reload_FreshLeft(r), "loose: spatial clearance does not bypass eject cooldown");
	qc::VR_Reload_Check (float (!qc::VR_Reload_FreshLeft (self, Ent (r))), qstr::loose_spatial_clearance_does_not_bypass);
	// cvar_set("vr_reload_reinsert_clearance", "4");
	bi::cvar_set (qstr::vr_reload_reinsert_clearance, qstr::n4);
	// float reach2 = VR_Reload_PortRadius(WID_NAILGUN) + VR_Reload_MagRadius(r.vr_ammo_wid);
	F (OFS_RETURN) = qc::VR_Reload_PortRadius (6.0f);
	t0 = QI (F (OFS_RETURN));
	reach2 = QF (t0) + qc::VR_Reload_MagRadius (E (r)->vr_ammo_wid);
	// setorigin(r, r.origin + self.offloadportpos + '1 0 0' * (reach2 + 2) - VR_Reload_RoundRef(r));
	v0 = E (r)->origin + self->offloadportpos;
	v0 = v0 + (glm::vec3 (1.0f, 0.0f, 0.0f) * (reach2 + 2.0f));
	v0 = v0 - qc::VR_Reload_RoundRef (Ent (r));
	bi::setorigin (Ent (r), v0);
	// for(float j = 0; j < 3; j++)
	j = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(j < 3.0f))
			break;
		// float delay = j == 2 ? 0 : 0.25;
		if (j == 2.0f)
		{
			ternary_77516 = 0.0f;
		}
		else
		{
			ternary_77516 = 0.25f;
		}
		delay = ternary_77516;
		// float ago = j == 0 ? 0.2 : 0.3;
		if (j == 0.0f)
		{
			ternary_77518 = 0.200000003f;
		}
		else
		{
			ternary_77518 = 0.300000012f;
		}
		ago = ternary_77518;
		// cvar_set("vr_reload_reinsert_time", sprintf("%g", delay)); // (not ftos: one decimal, 0.25 -> 0.2)
		bi::sprintf (qstr::g, delay);
		bi::cvar_set (qstr::vr_reload_reinsert_time, Str (QI (F (OFS_RETURN))));
		// r.vr_ammo_fresh = TRUE;
		Ent (r).set (&qfields::vr_ammo_fresh, 1.0f);
		// r.vr_ammo_fresh_at = time - ago;
		Ent (r).set (&qfields::vr_ammo_fresh_at, G->time - ago);
		// VR_Reload_HeldFrame(cVR_MainHand, r);
		qc::VR_Reload_HeldFrame (qk::cVR_MainHand, Ent (r));
		// float rearmed = !r.vr_ammo_fresh;
		rearmed = !E (r)->vr_ammo_fresh;
		// VR_Reload_Check(rearmed == (j == 1), sprintf("delay %g, out %g s ago, kept close: %s", delay, ago,
		t0 = QI (rearmed == (j == 1.0f));
		// rearmed ? "may seat" : "stays fresh"));
		if (rearmed != 0.0f)
		{
			ternary_77520 = qstr::may_seat.id ();
		}
		else
		{
			ternary_77520 = qstr::stays_fresh.id ();
		}
		bi::sprintf (qstr::delay_g_out_g_s_ago, delay, ago, ternary_77520);
		qc::VR_Reload_Check (QF (t0), Str (QI (F (OFS_RETURN))));
		// }
		j = j + 1.0f;
	}
	// cvar_set("vr_reload_reinsert_time", sprintf("%g", oldTime));
	bi::sprintf (qstr::g, oldTime);
	bi::cvar_set (qstr::vr_reload_reinsert_time, Str (QI (F (OFS_RETURN))));
	// cvar_set("vr_reload_reinsert_clearance", ftos(old));
	bi::cvar_set (qstr::vr_reload_reinsert_clearance, Str (QI (bi::ftos (old).bits ())));
	// VR_Hand_Release(self, cVR_MainHand, "test");
	qc::VR_Hand_Release (G->self, qk::cVR_MainHand, qstr::test);
	// r.carry_player = world;
	Ent (r).set (&qfields::carry_player, G->world);
	// remove(r);
	bi::remove (Ent (r));
	// VR_Test_Verdict();
	qc::VR_Test_Verdict ();
	// };
}

// vr_reload_test.qc:923
void VR_Reload_TestMagNails ()
{
	QCPP_ENTERF (1509);
	float t1 = F (80293); // (read before written on a path: the VM's slot)
	float i, w, ternary, ternary_77502, ternary_77503, full, k, n, ternary_77507, ternary_77508, want, ternary_77510,
	    held, inHand, t0;
	int r;
	// VR_Test_BeginFlags("reload magnails", VR_TEST_LOUD);
	qc::VR_Test_BeginFlags (qstr::reload_magnails, qk::VR_TEST_LOUD);
	// VR_Reload_TestSetup();
	qc::VR_Reload_TestSetup (game::self ());
	// float i = 0;
	i = 0.0f;
	// while(i < 4)
	for (;;)
	{
		QCPP_LOOP ();
		if (!(i < 4.0f))
			break;
		// float w = i == 0 ? WID_NAILPISTOL : (i == 1 ? WID_NAILGUN : (i == 2 ? WID_SUPER_NAILGUN : WID_LIGHTNING));
		if (i == 0.0f)
		{
			ternary = 29.0f;
		}
		else
		{
			if (i == 1.0f)
			{
				ternary_77502 = 6.0f;
			}
			else
			{
				if (i == 2.0f)
				{
					ternary_77503 = 7.0f;
				}
				else
				{
					ternary_77503 = 11.0f;
				}
				ternary_77502 = ternary_77503;
			}
			ternary = ternary_77502;
		}
		w = ternary;
		// VR_WeaponUtil_EntAddWeapon(self, w);
		qc::VR_WeaponUtil_EntAddWeapon (G->self, w);
		// float full = WeaponIdToBaseClipSize(w);
		full = qc::WeaponIdToBaseClipSize (w);
		// float k = 0;
		k = 0.0f;
		// while(k < 3)
		for (;;)
		{
			QCPP_LOOP ();
			if (!(k < 3.0f))
				break;
			// float n = k == 0 ? 0 : (k == 1 ? 1 : full);
			if (k == 0.0f)
			{
				ternary_77507 = 0.0f;
			}
			else
			{
				if (k == 1.0f)
				{
					ternary_77508 = 1.0f;
				}
				else
				{
					ternary_77508 = full;
				}
				ternary_77507 = ternary_77508;
			}
			n = ternary_77507;
			// float want = w == WID_LIGHTNING ? 0 : 2 - k;
			if (w == 11.0f)
			{
				ternary_77510 = 0.0f;
			}
			else
			{
				ternary_77510 = 2.0f - k;
			}
			want = ternary_77510;
			// VRGiveEntWeapon(self, cVR_OffHand, w, 0, n);
			qc::VRGiveEntWeapon (G->self, qk::cVR_OffHand, w, 0.0f, n);
			// entity r = VR_Reload_Eject(self, cVR_OffHand, '0 0 0', cVR_MainHand, "test nails");
			r = qc::VR_Reload_Eject (G->self, 0.0f, glm::vec3 (0.0f, 0.0f, 0.0f), qk::cVR_MainHand, qstr::test_nails).ofs ();
			// float held = VR_Carry_Held(self, cVR_MainHand) == r;
			held = qc::VR_Carry_Held (G->self, qk::cVR_MainHand).ofs () == r;
			// float inHand = r.frame;
			inHand = E (r)->frame;
			// VR_Carry_Release(cVR_MainHand, r); // (as letting go anywhere: step 3)
			qc::VR_Carry_Release (qk::cVR_MainHand, Ent (r));
			// VR_Reload_Check(held && inHand == want && r.frame == want && r.vr_ammo_count == n,
			t0 = held && (inHand == want);
			if (QI (t0))
			{
				t1 = E (r)->frame == want;
			}
			t0 = t0 && t1;
			if (QI (t0))
			{
				t1 = E (r)->vr_ammo_count == n;
			}
			t0 = t0 && t1;
			// sprintf("%s's magazine of %g: in the hand frame %g, let go of %g (want %g)", WeaponIdToWeaponName(w), n, inHand,
			I (OFS_RETURN) = qc::WeaponIdToWeaponName (w).id ();
			// r.frame, want));
			bi::sprintf (qstr::s_s_magazine_of_g_in, F (OFS_RETURN), n, inHand, E (r)->frame, want);
			qc::VR_Reload_Check (t0, Str (QI (F (OFS_RETURN))));
			// remove(r);
			bi::remove (Ent (r));
			// VRGiveEntWeapon(self, cVR_OffHand, w, 0, n);
			qc::VRGiveEntWeapon (G->self, qk::cVR_OffHand, w, 0.0f, n);
			// r = VR_Reload_Eject(self, cVR_OffHand, '0 0 -40', -1, "test nails");
			r = qc::VR_Reload_Eject (G->self, 0.0f, glm::vec3 (0.0f, 0.0f, -40.0f), -1.0f, qstr::test_nails).ofs ();
			// VR_Reload_Check(r.frame == want, sprintf("%s's magazine of %g ejected loose: frame %g (want %g)",
			t0 = E (r)->frame == want;
			// WeaponIdToWeaponName(w), n, r.frame, want));
			I (OFS_RETURN) = qc::WeaponIdToWeaponName (w).id ();
			bi::sprintf (qstr::s_s_magazine_of_g_ejected, F (OFS_RETURN), n, E (r)->frame, want);
			qc::VR_Reload_Check (t0, Str (QI (F (OFS_RETURN))));
			// remove(r);
			bi::remove (Ent (r));
			// k++;
			k = k + 1.0f;
		}
		// }
		// i++;
		i = i + 1.0f;
	}
	// }
	// VR_Reload_TestSetup();
	qc::VR_Reload_TestSetup (game::self ());
	// VR_Test_Verdict();
	qc::VR_Test_Verdict ();
	// };
	QCPP_LEAVE ();
	return;
}

// vr_reload_test.qc:962
void VR_Reload_MagNailsLayAt (glm::vec3 xAt, float xYaw)
{
	QCPP_ENTERF (1510);
	float i, w, ternary, ternary_77512, k, n, ternary_77515, t0;
	int r;
	glm::vec3 fwd, right, v0;
	// makevectors(xYaw * '0 1 0');
	bi::makevectors (xYaw * glm::vec3 (0.0f, 1.0f, 0.0f));
	// vector fwd = v_forward;
	fwd = G->v_forward;
	// vector right = v_right;
	right = G->v_right;
	// float i = 0;
	i = 0.0f;
	// while(i < 3)
	for (;;)
	{
		QCPP_LOOP ();
		if (!(i < 3.0f))
			break;
		// float w = i == 0 ? WID_NAILPISTOL : (i == 1 ? WID_NAILGUN : WID_SUPER_NAILGUN);
		if (i == 0.0f)
		{
			ternary = 29.0f;
		}
		else
		{
			if (i == 1.0f)
			{
				ternary_77512 = 6.0f;
			}
			else
			{
				ternary_77512 = 7.0f;
			}
			ternary = ternary_77512;
		}
		w = ternary;
		// float k = 0;
		k = 0.0f;
		// while(k < 3)
		for (;;)
		{
			QCPP_LOOP ();
			if (!(k < 3.0f))
				break;
			// float n = k == 0 ? WeaponIdToBaseClipSize(w) : 1 - (k - 1);
			if (k == 0.0f)
			{
				t0 = qc::WeaponIdToBaseClipSize (w);
				ternary_77515 = t0;
			}
			else
			{
				ternary_77515 = 1.0f - (k - 1.0f);
			}
			n = ternary_77515;
			// entity r = VR_Reload_MakeRound(w, AID_NAILS, n, xAt + right * (i - 1) * 10 + fwd * k * 8, xYaw * '0 1 0');
			v0 = (xAt + ((right * (i - 1.0f)) * 10.0f)) + ((fwd * k) * 8.0f);
			r = qc::VR_Reload_MakeRound (w, qk::AID_NAILS, n, v0, xYaw * glm::vec3 (0.0f, 1.0f, 0.0f)).ofs ();
			// bprint(sprintf("reload: laid out a %s magazine of %g (frame %g)\n", WeaponIdToWeaponName(w), n, r.frame));
			I (OFS_RETURN) = qc::WeaponIdToWeaponName (w).id ();
			bi::bprint (bi::sprintf (qstr::reload_laid_out_a_s_magazine, F (OFS_RETURN), n, E (r)->frame));
			// k++;
			k = k + 1.0f;
		}
		// }
		// i++;
		i = i + 1.0f;
	}
	// }
	// };
	QCPP_LEAVE ();
	return;
}

// vr_reload_test.qc:984
void VR_Reload_TestMagNailsLayout (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_TestMagNailsLayout);
	// makevectors(self.v_angle_y * '0 1 0');
	bi::makevectors (self->v_angle.y * glm::vec3 (0.0f, 1.0f, 0.0f));
	// VR_Reload_MagNailsLayAt(self.origin + v_forward * 36 + '0 0 -12', self.v_angle_y);
	qc::VR_Reload_MagNailsLayAt ((self->origin + (G->v_forward * 36.0f)) + glm::vec3 (0.0f, 0.0f, -12.0f), self->v_angle.y);
	// };
}

// vr_reload_test.qc:993
void VR_Reload_MagNailsLayout (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_MagNailsLayout);
	float ternary;
	int p;
	glm::vec3 v0;
	// entity p = VR_Player();
	p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	// VR_Reload_MagNailsLayAt(self.origin + '0 0 12', p ? p.v_angle_y : self.angles_y);
	v0 = self->origin + glm::vec3 (0.0f, 0.0f, 12.0f);
	if (p)
	{
		ternary = E (p)->v_angle.y;
	}
	else
	{
		ternary = self->angles.y;
	}
	qc::VR_Reload_MagNailsLayAt (v0, ternary);
	// self.solid = SOLID_NOT;
	self.set (&qfields::solid, 0.0f);
	// self.movetype = MOVETYPE_NONE;
	self.set (&qfields::movetype, 0.0f);
	// self.think = SUB_Remove;
	self.set (&qfields::think, G->SUB_Remove);
	// self.nextthink = time + 0.1;
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	// };
}

// vr_reload_test.qc:1005
void VR_Reload_TestMagNailsLying ()
{
	QCPP_ENTERF (1513);
	float n, wrong, want, ternary;
	int r;
	// float n = 0;
	n = 0.0f;
	// float wrong = 0;
	wrong = 0.0f;
	// entity r = find(world, classname, VR_RELOAD_MAGCLASS);
	r = bi::find (G->world, fld::classname, Str (G->VR_RELOAD_MAGCLASS_)).ofs ();
	// while(r)
	for (;;)
	{
		QCPP_LOOP ();
		if (!r)
			break;
		// n++;
		n = n + 1.0f;
		// float want = VR_Reload_MagNailFrame(r.vr_ammo_wid, r.vr_ammo_count);
		want = qc::VR_Reload_MagNailFrame (E (r)->vr_ammo_wid, E (r)->vr_ammo_count);
		// wrong = wrong + (r.frame != want ? 1 : 0);
		if (E (r)->frame != want)
		{
			ternary = 1.0f;
		}
		else
		{
			ternary = 0.0f;
		}
		wrong = wrong + ternary;
		// bprint(sprintf("reload: lying %s, %g rounds, frame %g (want %g)\n", r.model, r.vr_ammo_count, r.frame, want));
		bi::bprint (
		    bi::sprintf (qstr::reload_lying_s_g_rounds_frame, E (r)->model.bits (), E (r)->vr_ammo_count, E (r)->frame, want));
		// r = find(r, classname, VR_RELOAD_MAGCLASS);
		r = bi::find (Ent (r), fld::classname, Str (G->VR_RELOAD_MAGCLASS_)).ofs ();
	}
	// }
	// bprint(sprintf("reload magnails lying: %g magazines, %g wrong\n", n, wrong));
	bi::bprint (bi::sprintf (qstr::reload_magnails_lying_g_magazines_g, n, wrong));
	// };
	QCPP_LEAVE ();
	return;
}

// vr_reload_test.qc:1026
void VR_Reload_TestMagForceGrab (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_TestMagForceGrab);
	float t1 = F (80293); // (read before written on a path: the VM's slot)
	float eligible, want, t0;
	int r, picked;
	glm::vec3 spot, was, v7;
	// VR_Test_BeginFlags("reload magforcegrab", VR_TEST_LOUD);
	qc::VR_Test_BeginFlags (qstr::reload_magforcegrab, qk::VR_TEST_LOUD);
	// makeforward(VRGetHandRot(cVR_MainHand));
	bi::makeforward ((self->handrot * 1.0f) + (self->offhandrot * 0.0f));
	// vector spot = VRGetHandPos(cVR_MainHand) + v_forward * 48;
	v7 = (self->handpos * 1.0f) + (self->offhandpos * 0.0f);
	spot = v7 + (G->v_forward * 48.0f);
	// entity r = find(world, classname, VR_RELOAD_MAGCLASS);
	r = bi::find (G->world, fld::classname, Str (G->VR_RELOAD_MAGCLASS_)).ofs ();
	// while(r)
	for (;;)
	{
		frame.loop ();
		if (!r)
			break;
		// float eligible = VR_Forcegrab_IsEligible(r);
		eligible = qc::VR_Forcegrab_IsEligible (Ent (r));
		// vector was = r.origin;
		was = E (r)->origin;
		// setorigin(r, spot);
		bi::setorigin (Ent (r), spot);
		// entity picked = VR_Forcegrab_FindTarget(cVR_MainHand);
		picked = qc::VR_Forcegrab_FindTarget (self, qk::cVR_MainHand).ofs ();
		// setorigin(r, was);
		bi::setorigin (Ent (r), was);
		// float want = r.vr_ammo_count > 0;
		want = E (r)->vr_ammo_count > 0.0f;
		// VR_Reload_Check(eligible == want && (picked == r) == want, sprintf("%s magazine of %g lying: force grab %g, "
		t0 = eligible == want && (picked == r) == want;
		// "picked when aimed at %g (want %g)", WeaponIdToWeaponName(r.vr_ammo_wid), r.vr_ammo_count, eligible,
		I (OFS_RETURN) = qc::WeaponIdToWeaponName (E (r)->vr_ammo_wid).id ();
		// picked == r, want));
		t1 = picked == r;
		bi::sprintf (qstr::s_magazine_of_g_lying_force, F (OFS_RETURN), E (r)->vr_ammo_count, eligible, t1, want);
		qc::VR_Reload_Check (t0, Str (QI (F (OFS_RETURN))));
		// r = find(r, classname, VR_RELOAD_MAGCLASS);
		r = bi::find (Ent (r), fld::classname, Str (G->VR_RELOAD_MAGCLASS_)).ofs ();
	}
	// }
	// VR_Test_Verdict();
	qc::VR_Test_Verdict ();
	// };
}

// vr_reload_test.qc:1068
void VR_Reload_TestPouchCatchWatch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_TestPouchCatchWatch);
	float t1 = F (80293); // (read before written on a path: the VM's slot)
	float c, gone, past, late, now, t0, t2;
	int p, r;
	// entity p = self.owner;
	p = E (G->self)->owner.ofs ();
	// if(vr_rt_pc_settle > 0)
	if (G->vr_rt_pc_settle > 0.0f)
	{
		// vr_rt_pc_settle--;
		G->vr_rt_pc_settle = G->vr_rt_pc_settle + -1.0f;
		// if(vr_rt_pc_settle == 0)
		if (G->vr_rt_pc_settle == 0.0f)
		{
			// entity w = self;
			// self = p;
			const SelfScope selfScope {Ent (p)};
			// VR_Reload_TestPouchCatchEject();
			qc::VR_Reload_TestPouchCatchEject ();
			// self = w;
		}
		// self.nextthink = time;
		game::self ().set (&qfields::nextthink, G->time);
		// return;
		return;
	}
	// entity r = vr_rt_pc_mag;
	r = G->vr_rt_pc_mag.ofs ();
	// float c = vr_rt_pc_case;
	c = G->vr_rt_pc_case;
	// float gone = !r.modelindex; // (removed)
	gone = !E (r)->modelindex;
	// float past = !gone && (r.origin_z < p.ammopouchpos_z - 12 || (r.flags & FL_ONGROUND));
	t0 = !gone;
	if (QI (t0))
	{
		t2 = E (p)->ammopouchpos.z - 12.0f;
		t1 = E (r)->origin.z < t2 || (float)((int)E (r)->flags & (int)qk::FL_ONGROUND);
	}
	past = t0 && t1;
	// float late = time > vr_rt_pc_at + 3;
	late = G->time > (G->vr_rt_pc_at + 3.0f);
	// if(c == 5)
	if (c == 5.0f)
	{
		// past = FALSE;
		past = 0.0f;
		// late = time > vr_rt_pc_at + 0.2; // (held: a counted moment for the frames to see the hand has it)
		late = G->time > (G->vr_rt_pc_at + 0.200000003f);
	}
	// if(!gone)
	if (!QI (gone))
	{
		// vr_rt_pc_near = min(vr_rt_pc_near, VR_Reload_PouchDist(p, r.origin));
		F (OFS_RETURN) = qc::VR_Reload_PouchDist (Ent (p), E (r)->origin);
		G->vr_rt_pc_near = qbi::min_ (G->vr_rt_pc_near, F (OFS_RETURN));
		// vr_rt_pc_vz = min(vr_rt_pc_vz, r.velocity_z);
		G->vr_rt_pc_vz = qbi::min_ (G->vr_rt_pc_vz, E (r)->velocity.z);
	}
	// if(!gone && !past && !late)
	t0 = (!gone) && (!past);
	t1 = !late;
	if (t0 && t1)
	{
		// self.nextthink = time;
		game::self ().set (&qfields::nextthink, G->time);
		// return;
		return;
	}
	// float now = p.ammo_nails;
	now = E (p)->ammo_nails;
	// if(c == 0)
	switch (qcpp_case (c))
	{
		case 0:
			// VR_Reload_Check(gone && now == vr_rt_pc_before + 24, sprintf("with rounds: into the pouch (gone %g), reserve %g -> %g; "
			t0 = gone != 0.0f;
			if (QI (t0))
			{
				t0 = now == (G->vr_rt_pc_before + 24.0f);
			}
			t0 = gone && t0;
			// "out %.1f from it, came within %.1f, fell at %.0f", gone, vr_rt_pc_before, now, vr_rt_pc_from, vr_rt_pc_near, vr_rt_pc_vz));
			bi::sprintf (qstr::with_rounds_into_the_pouch_gone,
			             gone,
			             G->vr_rt_pc_before,
			             now,
			             G->vr_rt_pc_from,
			             G->vr_rt_pc_near,
			             G->vr_rt_pc_vz);
			qc::VR_Reload_Check (t0, Str (QI (F (OFS_RETURN))));
			// else if(c == 1)
			break;
		case 1:
			// VR_Reload_Check(past && now == vr_rt_pc_before, sprintf("empty: falls past (past %g), reserve %g -> %g", past, vr_rt_pc_before, now));
			t0 = past && (now == G->vr_rt_pc_before);
			bi::sprintf (qstr::empty_falls_past_past_g_reserve, past, G->vr_rt_pc_before, now);
			qc::VR_Reload_Check (t0, Str (QI (F (OFS_RETURN))));
			// else if(c == 2)
			break;
		case 2:
			// VR_Reload_Check(past && now == vr_rt_pc_before, sprintf("option off: falls past (past %g), reserve %g -> %g", past, vr_rt_pc_before, now));
			t0 = past && (now == G->vr_rt_pc_before);
			bi::sprintf (qstr::option_off_falls_past_past_g, past, G->vr_rt_pc_before, now);
			qc::VR_Reload_Check (t0, Str (QI (F (OFS_RETURN))));
			// cvar_set("vr_reload_pouch_catch", "1");
			bi::cvar_set (qstr::vr_reload_pouch_catch, qstr::n1);
			// else if(c == 3)
			break;
		case 3:
			// VR_Reload_Check(past && now == vr_rt_pc_before, sprintf("reserve full: falls past (past %g), reserve %g -> %g", past, vr_rt_pc_before, now));
			t0 = past && (now == G->vr_rt_pc_before);
			bi::sprintf (qstr::reserve_full_falls_past_past_g, past, G->vr_rt_pc_before, now);
			qc::VR_Reload_Check (t0, Str (QI (F (OFS_RETURN))));
			// else if(c == 4)
			break;
		case 4:
			// VR_Reload_Check(past && now == vr_rt_pc_before, sprintf("40 units aside: falls past (past %g), reserve %g -> %g", past, vr_rt_pc_before, now));
			t0 = past && (now == G->vr_rt_pc_before);
			bi::sprintf (qstr::n40_units_aside_falls_past_past, past, G->vr_rt_pc_before, now);
			qc::VR_Reload_Check (t0, Str (QI (F (OFS_RETURN))));
			// else
			// VR_Reload_Check(!gone && r.vr_ammo_ejected_by == world, sprintf("taken by a hand: no longer falling in (gone %g)", gone));
			break;
		default:
			t0 = !gone && E (r)->vr_ammo_ejected_by == G->world;
			bi::sprintf (qstr::taken_by_a_hand_no_longer, gone);
			qc::VR_Reload_Check (t0, Str (QI (F (OFS_RETURN))));
			// if(!gone && VR_Carry_Held(p, cVR_OffHand) == r)
			if (!gone && qc::VR_Carry_Held (Ent (p), qk::cVR_OffHand).ofs () == r)
			{
				// VR_Hand_Release(p, cVR_OffHand, "test");
				qc::VR_Hand_Release (Ent (p), qk::cVR_OffHand, qstr::test);
			}
			// if(!gone)
			break;
	}
	if (!QI (gone))
	{
		// VR_Carry_Forget(r);
		qc::VR_Carry_Forget (Ent (r));
		// remove(r);
		bi::remove (Ent (r));
	}
	// vr_rt_pc_case = c + 1;
	G->vr_rt_pc_case = c + 1.0f;
	// entity os = self;
	// self = p;
	{
		const SelfScope selfScope2 {Ent (p)};
		// VR_Reload_TestPouchCatchNext();
		qc::VR_Reload_TestPouchCatchNext ();
		// self = os;
	}
	// if(vr_rt_pc_watch != world)
	if (G->vr_rt_pc_watch != G->world)
	{
		// vr_rt_pc_watch.nextthink = time;
		G->vr_rt_pc_watch.set (&qfields::nextthink, G->time);
	}
	// };
}

// vr_reload_test.qc:1152
void VR_Reload_TestPouchCatchNext ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_TestPouchCatchNext);
	const Ent self = game::self ();
	float c, ternary, ternary_77501, t3;
	glm::vec3 above, v0;
	// float c = vr_rt_pc_case;
	c = G->vr_rt_pc_case;
	// if(c > 5)
	if (c > 5.0f)
	{
		// remove(vr_rt_pc_watch);
		bi::remove (G->vr_rt_pc_watch);
		// vr_rt_pc_watch = world;
		G->vr_rt_pc_watch = G->world;
		// VR_Test_Verdict();
		qc::VR_Test_Verdict ();
		// return;
		return;
	}
	// VR_WeaponUtil_EntAddWeapon(self, WID_NAILGUN);
	qc::VR_WeaponUtil_EntAddWeapon (G->self, 6.0f);
	// VRGiveEntWeapon(self, cVR_MainHand, WID_NAILGUN, 0, c == 1 ? 0 : 24);
	if (c == 1.0f)
	{
		ternary = 0.0f;
	}
	else
	{
		ternary = 24.0f;
	}
	qc::VRGiveEntWeapon (G->self, 1.0f, 6.0f, 0.0f, ternary);
	// self.ammo_nails = c == 3 ? VR_MaxAmmo(self, WeaponIdToAmmoId(WID_NAILGUN, 0)) : 50;
	if (c == 3.0f)
	{
		F (OFS_RETURN) = qc::WeaponIdToAmmoId (6.0f, 0.0f);
		t3 = qc::VR_MaxAmmo (G->self, F (OFS_RETURN));
		ternary_77501 = t3;
	}
	else
	{
		ternary_77501 = 50.0f;
	}
	self.set (&qfields::ammo_nails, ternary_77501);
	// VR_Reload_AmmoChanged(self);
	qc::VR_Reload_AmmoChanged (G->self);
	// if(c == 2)
	if (c == 2.0f)
	{
		// cvar_set("vr_reload_pouch_catch", "0");
		bi::cvar_set (qstr::vr_reload_pouch_catch, qstr::n0);
	}
	// vr_rt_pc_before = self.ammo_nails;
	G->vr_rt_pc_before = self->ammo_nails;
	// vector above = self.ammopouchpos + self.ammopouchz + '0 0 14';
	above = (self->ammopouchpos + self->ammopouchz) + glm::vec3 (0.0f, 0.0f, 14.0f);
	// if(c == 4)
	if (c == 4.0f)
	{
		// above = above + normalize(self.ammopouchy) * 40;
		v0 = qbi::normalize (self->ammopouchy) * 40.0f;
		above = above + v0;
	}
	// localcmd(sprintf("vr_mock_hand_to main %g %g %g\n", above_x, above_y, above_z));
	bi::localcmd (bi::sprintf (qstr::vr_mock_hand_to_main_g, above.x, above.y, above.z));
	// vr_rt_pc_mag = world;
	G->vr_rt_pc_mag = G->world;
	// vr_rt_pc_settle = 12; // (frames for the mock hand to be there)
	G->vr_rt_pc_settle = 12.0f;
	// };
}

// vr_reload_test.qc:1182
void VR_Reload_TestPouchCatchEject ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_TestPouchCatchEject);
	const Ent self = game::self ();
	int r;
	// vr_rt_pc_at = time;
	G->vr_rt_pc_at = G->time;
	// vr_rt_pc_near = 999999;
	G->vr_rt_pc_near = 999999.0f;
	// vr_rt_pc_vz = 0;
	G->vr_rt_pc_vz = 0.0f;
	// entity r = VR_Reload_Eject(self, cVR_MainHand, '0 0 -1', -1, "test");
	r = qc::VR_Reload_Eject (G->self, qk::cVR_MainHand, glm::vec3 (0.0f, 0.0f, -1.0f), -1.0f, qstr::test).ofs ();
	// vr_rt_pc_mag = r;
	G->vr_rt_pc_mag = Ent (r);
	// vr_rt_pc_from = vlen(r.origin - self.ammopouchpos);
	G->vr_rt_pc_from = qbi::vlen (E (r)->origin - self->ammopouchpos);
	// if(vr_rt_pc_case == 5)
	if (G->vr_rt_pc_case == 5.0f)
	{
		// VRGiveEntWeapon(self, cVR_OffHand, WID_FIST, 0, 0);
		qc::VRGiveEntWeapon (G->self, qk::cVR_OffHand, 0.0f, 0.0f, 0.0f);
		// VR_Carry_Start(self, cVR_OffHand, r);
		qc::VR_Carry_Start (G->self, qk::cVR_OffHand, Ent (r));
	}
	// };
}

// vr_reload_test.qc:1197
void VR_Reload_TestPouchCatch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_TestPouchCatch);
	const Ent self = game::self ();
	// VR_Test_BeginFlags("pouchcatch", VR_TEST_LOUD);
	qc::VR_Test_BeginFlags (qstr::pouchcatch, qk::VR_TEST_LOUD);
	// VR_Reload_Check(self.ammopouchz != '0 0 0', "the pouch is reported");
	qc::VR_Reload_Check (float (qvne (self->ammopouchz, glm::vec3 (0.0f, 0.0f, 0.0f))), qstr::the_pouch_is_reported);
	// vr_rt_pc_case = 0;
	G->vr_rt_pc_case = 0.0f;
	// vr_rt_pc_watch = spawn();
	G->vr_rt_pc_watch = Ent (bi::spawn ().ofs ());
	// vr_rt_pc_watch.owner = self;
	G->vr_rt_pc_watch.set (&qfields::owner, G->self);
	// vr_rt_pc_watch.think = VR_Reload_TestPouchCatchWatch;
	G->vr_rt_pc_watch.set (&qfields::think, G->VR_Reload_TestPouchCatchWatch);
	// vr_rt_pc_watch.nextthink = time;
	G->vr_rt_pc_watch.set (&qfields::nextthink, G->time);
	// VR_Reload_TestPouchCatchNext();
	qc::VR_Reload_TestPouchCatchNext ();
	// };
}

// vr_reload_test.qc:1216
void VR_Reload_TestStartGun (Ent self, float xStep)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_TestStartGun);
	float t13 = F (80320); // (read before written on a path: the VM's slot)
	float full, reserve, hw, hclip, ternary, mw, mclip, t0, t2, t4, t9, t11;
	int p, hinst, t5;
	// entity p = self;
	p = self.ofs ();
	// float full = WeaponIdToBaseClipSize(WID_SHOTGUN);
	full = qc::WeaponIdToBaseClipSize (4.0f);
	// float reserve = 25 - full;
	reserve = 25.0f - full;
	// VR_Test_BeginFlags("startgun", VR_TEST_LOUD);
	qc::VR_Test_BeginFlags (qstr::startgun, qk::VR_TEST_LOUD);
	// float hw = getHolsterWeapon(QVR_HS_RIGHT_HIP_HOLSTER);
	hw = qc::getHolsterWeapon (self, qk::QVR_HS_RIGHT_HIP_HOLSTER);
	// entity hinst = VRGetEntHolsterWeaponInst(p, QVR_HS_RIGHT_HIP_HOLSTER);
	hinst = qc::VRGetEntHolsterWeaponInst (Ent (p), qk::QVR_HS_RIGHT_HIP_HOLSTER).ofs ();
	// float hclip = hinst ? hinst.wi_clip : -1;
	if (hinst)
	{
		ternary = E (hinst)->wi_clip;
	}
	else
	{
		ternary = -1.0f;
	}
	hclip = ternary;
	// float mw = VRGetEntWeapon(p, cVR_MainHand);
	t0 = E (p)->weapon;
	mw = t0 + (E (p)->weapon2 * 0.0f);
	// float mclip = VRGetEntWeaponClip(p, cVR_MainHand);
	mclip = qc::VRGetEntWeaponClip (Ent (p), qk::cVR_MainHand);
	// VR_Test_Print(sprintf("startgun: step %g: flat %g holsters %g; ", xStep, VR_FlatPlay(p), cvar_hget(cvarh_vr_flat_holsters)));
	t2 = qc::VR_FlatPlay (Ent (p));
	F (OFS_RETURN) = bi::clientpref (Ent (p), G->cvarh_vr_flat_holsters);
	qc::VR_Test_Print (Str (QI (bi::sprintf (qstr::startgun_step_g_flat_g_holsters, xStep, t2, F (OFS_RETURN)).bits ())));
	// mw, mclip, VRGetEntWeapon(p, cVR_OffHand), p.ammo_shells));
	t4 = E (p)->weapon2;
	qc::VR_Test_Print (Str (QI (
	    bi::sprintf (qstr::holster_3_weapon_g_clip_g, hw, hclip, mw, mclip, (E (p)->weapon * 0.0f) + t4, E (p)->ammo_shells)
	        .bits ())));
	// if(xStep == 45)
	if (xStep == 45.0f)
	{
		// VR_Test_Check(hw == WID_SHOTGUN, "the right hip holster holds the shotgun");
		qc::VR_Test_Check (float (hw == 4.0f), qstr::the_right_hip_holster_holds_the);
		// VR_Test_Check(hclip == full, sprintf("its own magazine is full: %g of %g", hclip, full));
		t5 = QI (hclip == full);
		bi::sprintf (qstr::its_own_magazine_is_full_g, hclip, full);
		qc::VR_Test_Check (QF (t5), Str (QI (F (OFS_RETURN))));
		// VR_Test_Check(p.ammo_shells == reserve, sprintf("the reserve holds the rest: %g shells (%g)", p.ammo_shells, reserve));
		t5 = QI (E (p)->ammo_shells == reserve);
		bi::sprintf (qstr::the_reserve_holds_the_rest_g, E (p)->ammo_shells, reserve);
		qc::VR_Test_Check (QF (t5), Str (QI (F (OFS_RETURN))));
		// VR_Test_Check(VRIsHandWeaponless(p, cVR_MainHand) && VRIsHandWeaponless(p, cVR_OffHand), "both hands empty");
		t5 = QI (E (p)->weapon);
		t9 = (QF (t5) + (E (p)->weapon2 * 0.0f)) == 0.0f;
		if (t9 != 0.0f)
		{
			t11 = E (p)->weapon2;
			t13 = ((E (p)->weapon * 0.0f) + t11) == 0.0f;
		}
		qc::VR_Test_Check (float (t9 && t13), qstr::both_hands_empty);
		// VR_Test_VerdictPart("newgame:");
		qc::VR_Test_VerdictPart (qstr::newgame);
		// };
		return;
	}
	// else if(xStep == 46)
	if (xStep == 46.0f)
	{
		// VR_Test_Check(mw == WID_SHOTGUN, "the main hand drew the shotgun");
		qc::VR_Test_Check (float (mw == 4.0f), qstr::the_main_hand_drew_the_shotgun);
		// VR_Test_Check(mclip == full, sprintf("drawn loaded: %g of %g", mclip, full));
		t9 = mclip == full;
		bi::sprintf (qstr::drawn_loaded_g_of_g, mclip, full);
		qc::VR_Test_Check (t9, Str (QI (F (OFS_RETURN))));
		// VR_Test_Check(hw == WID_FIST, "the holster is empty");
		qc::VR_Test_Check (float (hw == 0.0f), qstr::the_holster_is_empty);
		// VR_Test_Check(p.ammo_shells == reserve, sprintf("the reserve as it was: %g shells", p.ammo_shells));
		t9 = E (p)->ammo_shells == reserve;
		bi::sprintf (qstr::the_reserve_as_it_was_g, E (p)->ammo_shells);
		qc::VR_Test_Check (t9, Str (QI (F (OFS_RETURN))));
		// VR_Test_VerdictPart("drawn:");
		qc::VR_Test_VerdictPart (qstr::drawn);
		// };
		return;
	}
	// else if(xStep == 47)
	if (xStep == 47.0f)
	{
		// VR_Test_Check(mw == WID_SHOTGUN && mclip == full - 1, sprintf("one shot fired from the magazine: %g of %g", mclip, full));
		t9 = mw == 4.0f && mclip == (full - 1.0f);
		bi::sprintf (qstr::one_shot_fired_from_the_magazine, mclip, full);
		qc::VR_Test_Check (t9, Str (QI (F (OFS_RETURN))));
		// VR_Test_Check(p.ammo_shells == reserve, sprintf("the reserve as it was: %g shells", p.ammo_shells));
		t9 = E (p)->ammo_shells == reserve;
		bi::sprintf (qstr::the_reserve_as_it_was_g, E (p)->ammo_shells);
		qc::VR_Test_Check (t9, Str (QI (F (OFS_RETURN))));
		// VR_Test_VerdictPart("fired:");
		qc::VR_Test_VerdictPart (qstr::fired);
		// };
		return;
	}
	// VR_Test_Check(mw == WID_SHOTGUN && mclip == full - 1, sprintf("the level change kept the magazine: %g of %g", mclip, full));
	t9 = mw == 4.0f && mclip == (full - 1.0f);
	bi::sprintf (qstr::the_level_change_kept_the_magazine, mclip, full);
	qc::VR_Test_Check (t9, Str (QI (F (OFS_RETURN))));
	// VR_Test_Check(p.ammo_shells == 25, sprintf("the reserve topped up to 25 as Quake's: %g shells", p.ammo_shells));
	t9 = E (p)->ammo_shells == 25.0f;
	bi::sprintf (qstr::the_reserve_topped_up_to_25, E (p)->ammo_shells);
	qc::VR_Test_Check (t9, Str (QI (F (OFS_RETURN))));
	// VR_Test_VerdictPart("changelevel:");
	qc::VR_Test_VerdictPart (qstr::changelevel);
	// };
}

// vr_reload_test.qc:1265
void VR_Reload_Test ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Reload_Test);
	float t11 = F (77518); // (read before written on a path: the VM's slot)
	float t17 = F (77524); // (read before written on a path: the VM's slot)
	float step, w, mw, tw, ta, t0, t1, t2, t5, t8, t10, t13, t15, t18, t21, t24;
	int r, e, next, t6, t14, t16, t19;
	// float step = cvar_hget(cvarh_vr_reload_test);
	step = qbi::cvar_hget (G->cvarh_vr_reload_test);
	// entity r = VR_Carry_Held(self, cVR_MainHand);
	r = qc::VR_Carry_Held (G->self, qk::cVR_MainHand).ofs ();
	// if(step >= 45 && step <= 48)
	if ((step >= 45.0f) && (step <= 48.0f))
	{
		// VR_Reload_TestStartGun(step);
		qc::VR_Reload_TestStartGun (game::self (), step);
		// else if(step == 49)
	}
	else if (step == 49.0f)
	{
		// VR_HolsterAmmo_Test(); // (a holstered gun keeps its rounds: vr_holsterammo_test.qc)
		qc::VR_HolsterAmmo_Test ();
		// else if(step == 50)
	}
	else if (step == 50.0f)
	{
		// VR_AmmoSwitch_Test(); // (ammo type switch ejects old magazine first: vr_holsterammo_test.qc)
		qc::VR_AmmoSwitch_Test ();
		// else if(step >= 51 && step <= 55)
	}
	else
	{
		t1 = step <= 55.0f;
		if ((step >= 51.0f) && t1)
		{
			// VR_AmmoMags_Test(); // (the ammo follows the rounds loaded: vr_ammomags_test.qc)
			qc::VR_AmmoMags_Test ();
			// else if(step == 56)
		}
		else if (step == 56.0f)
		{
			// VR_PouchKinds_Test(); // (pouch: halves only with both kinds; the magazine reload's leniency)
			qc::VR_PouchKinds_Test ();
			// else if(step == 44)
		}
		else if (step == 44.0f)
		{
			// VR_Reload_TestPouchCatch();
			qc::VR_Reload_TestPouchCatch ();
			// else if(step == 1)
		}
		else if (step == 1.0f)
		{
			// if(r != world || !VRIsHandEmpty(self, cVR_MainHand))
			t0 = r != G->world.ofs ();
			if (!QI (t0))
			{
				t1 = !qc::VRIsHandEmpty (G->self, qk::cVR_MainHand);
			}
			if (t0 || t1)
			{
				// bprint("reload: the main hand isn't empty\n");
				bi::bprint (qstr::reload_the_main_hand_isn_t);
				// else if(VR_Reload_AmmoFor(self, cVR_OffHand) < 0)
			}
			else
			{
				t0 = qc::VR_Reload_AmmoFor (G->self, qk::cVR_OffHand) < 0.0f;
				if (QI (t0))
				{
					// bprint("reload: the off hand holds no gun that loads by hand (immersive reloading on?)\n");
					bi::bprint (qstr::reload_the_off_hand_holds_no_2);
					// else
					// VR_Reload_Take(cVR_MainHand);
				}
				else
				{
					qc::VR_Reload_Take (qk::cVR_MainHand);
					// else if(step == 2 || step == 3 || step == 4)
				}
			}
		}
		else
		{
			t0 = (step == 2.0f) || (step == 3.0f);
			t1 = step == 4.0f;
			if (t0 || t1)
			{
				// if(r == world || !VR_Reload_IsRound(r))
				t0 = r == G->world.ofs ();
				if (!QI (t0))
				{
					t1 = !qc::VR_Reload_IsRound (Ent (r));
				}
				if (t0 || t1)
				{
					// bprint("reload: the main hand holds no round\n");
					bi::bprint (qstr::reload_the_main_hand_holds_no);
					// else if(step == 2)
				}
				else if (step == 2.0f)
				{
					// if(VR_Reload_AmmoFor(self, cVR_OffHand) != r.vr_ammo_aid)
					F (OFS_RETURN) = qc::VR_Reload_AmmoFor (G->self, qk::cVR_OffHand);
					if (F (OFS_RETURN) != E (r)->vr_ammo_aid)
					{
						// bprint("reload: the off hand holds no gun for it\n");
						bi::bprint (qstr::reload_the_off_hand_holds_no_3);
						// else
						// VR_Reload_Load(cVR_MainHand, r);
					}
					else
					{
						qc::VR_Reload_Load (qk::cVR_MainHand, Ent (r));
						// else if(step == 3)
					}
				}
				else if (step == 3.0f)
				{
					// VR_Carry_Release(cVR_MainHand, r);
					qc::VR_Carry_Release (qk::cVR_MainHand, Ent (r));
					// else
					// VR_Reload_Refund(self, r, cVR_MainHand);
				}
				else
				{
					qc::VR_Reload_Refund (G->self, Ent (r), qk::cVR_MainHand);
					// else if(step == 5)
				}
			}
			else if (step == 5.0f)
			{
				// float w = VRGetEntWeapon(self, cVR_OffHand);
				t2 = E (G->self)->weapon2;
				w = (E (G->self)->weapon * 0.0f) + t2;
				// if(w != WID_FIST)
				if (w != 0.0f)
				{
					// VR_AmmoUtil_AddAmmoCountByAmmoId(self, WeaponIdToAmmoId(w, VRGetEntWeaponFlags(self, cVR_OffHand)),
					t5 = E (G->self)->weaponflags2;
					F (OFS_RETURN) = qc::WeaponIdToAmmoId (w, (E (G->self)->weaponflags * 0.0f) + t5);
					// VRGetEntWeaponClip(self, cVR_OffHand));
					t6 = QI (F (OFS_RETURN));
					F (OFS_RETURN) = qc::VRGetEntWeaponClip (G->self, qk::cVR_OffHand);
					qc::VR_AmmoUtil_AddAmmoCountByAmmoId (G->self, QF (t6), F (OFS_RETURN));
					// VRSetEntWeaponClip(self, cVR_OffHand, 0);
					qc::VRSetEntWeaponClip (G->self, qk::cVR_OffHand, 0.0f);
					// VR_Reload_AmmoChanged(self);
					qc::VR_Reload_AmmoChanged (G->self);
				}
				// else if(step == 30)
			}
			else if (step == 30.0f)
			{
				// float mw = VRGetEntWeapon(self, cVR_MainHand);
				t6 = QI (E (G->self)->weapon);
				mw = QF (t6) + (E (G->self)->weapon2 * 0.0f);
				// if(mw != WID_FIST)
				if (mw != 0.0f)
				{
					// VR_AmmoUtil_AddAmmoCountByAmmoId(self, WeaponIdToAmmoId(mw, VRGetEntWeaponFlags(self, cVR_MainHand)),
					t8 = E (G->self)->weaponflags;
					t11 = t8 + (E (G->self)->weaponflags2 * 0.0f);
					F (OFS_RETURN) = qc::WeaponIdToAmmoId (mw, t11);
					// VRGetEntWeaponClip(self, cVR_MainHand));
					t10 = F (OFS_RETURN);
					F (OFS_RETURN) = qc::VRGetEntWeaponClip (G->self, qk::cVR_MainHand);
					qc::VR_AmmoUtil_AddAmmoCountByAmmoId (G->self, t10, F (OFS_RETURN));
					// VRSetEntWeaponClip(self, cVR_MainHand, 0);
					qc::VRSetEntWeaponClip (G->self, qk::cVR_MainHand, 0.0f);
					// VR_Reload_AmmoChanged(self);
					qc::VR_Reload_AmmoChanged (G->self);
				}
				// if(mw == WID_SUPER_SHOTGUN && VR_Reload_ManualInHand(self, cVR_MainHand) && !VR_Reload_SsgIsOpen(self, cVR_MainHand))
				t10 = mw == 5.0f && qc::VR_Reload_ManualInHand (G->self, qk::cVR_MainHand);
				if (QI (t10))
				{
					t11 = !qc::VR_Reload_SsgIsOpen (G->self, qk::cVR_MainHand);
				}
				if (t10 && t11)
				{
					// VR_Reload_SsgBreak(self, cVR_MainHand, "test step 30");
					qc::VR_Reload_SsgBreak (G->self, qk::cVR_MainHand, qstr::test_step_30);
				}
				// else if(step == 6)
			}
			else if (step == 6.0f)
			{
				// if(VR_Reload_MagIn(self, cVR_OffHand))
				t10 = qc::VR_Reload_MagIn (G->self, 0.0f) != 0.0f;
				if (QI (t10))
				{
					// VR_Reload_Eject(self, cVR_OffHand, '0 0 -40', -1, "test step 6");
					qc::VR_Reload_Eject (G->self, 0.0f, glm::vec3 (0.0f, 0.0f, -40.0f), -1.0f, qstr::test_step_6);
					// else
					// bprint("reload: the off hand's gun has no magazine in (immersive reloading on?)\n");
				}
				else
				{
					bi::bprint (qstr::reload_the_off_hand_s_gun_2);
					// else if(step == 9)
				}
			}
			else if (step == 9.0f)
			{
				// VR_Reload_SelfTest();
				qc::VR_Reload_SelfTest ();
				// else if(step == 28)
			}
			else if (step == 28.0f)
			{
				// VR_Reload_TestReinsert();
				qc::VR_Reload_TestReinsert ();
				// else if(step == 40)
			}
			else if (step == 40.0f)
			{
				// VR_Reload_TestMagNails();
				qc::VR_Reload_TestMagNails ();
				// else if(step == 41)
			}
			else if (step == 41.0f)
			{
				// VR_Reload_TestMagNailsLayout();
				qc::VR_Reload_TestMagNailsLayout (game::self ());
				// else if(step == 42)
			}
			else if (step == 42.0f)
			{
				// VR_Reload_TestMagNailsLying();
				qc::VR_Reload_TestMagNailsLying ();
				// else if(step == 43)
			}
			else if (step == 43.0f)
			{
				// VR_Reload_TestMagForceGrab();
				qc::VR_Reload_TestMagForceGrab (game::self ());
				// else if(step >= 10 && step <= 13)
			}
			else if ((step >= 10.0f) && (step <= 13.0f))
			{
				// VR_Reload_TestLoosePlace(step - 10);
				qc::VR_Reload_TestLoosePlace (step - 10.0f);
				// else if(step == 14)
			}
			else if (step == 14.0f)
			{
				// VR_Reload_TestLooseReport();
				qc::VR_Reload_TestLooseReport (game::self ());
				// else if((step >= 20 && step <= 24) || step == 26 || step == 27)
			}
			else
			{
				t10 = (step >= 20.0f) && (step <= 24.0f);
				t10 = t10 || (step == 26.0f);
				if (t10 || (step == 27.0f))
				{
					// VR_Reload_TestLying(step);
					qc::VR_Reload_TestLying (step);
					// else if(step == 25)
				}
				else if (step == 25.0f)
				{
					// VR_Reload_TestHeldShape();
					qc::VR_Reload_TestHeldShape (game::self ());
					// else if(step == 16 && VR_Reload_IsFront(VRGetEntWeapon(self, cVR_OffHand)))
				}
				else
				{
					t10 = step == 16.0f;
					if (QI (t10))
					{
						t13 = E (G->self)->weapon2;
						F (OFS_RETURN) = qc::VR_Reload_IsFront (G->self, (E (G->self)->weapon * 0.0f) + t13);
					}
					if (t10 && F (OFS_RETURN))
					{
						// VR_Reload_TestLoosePlace(4);
						qc::VR_Reload_TestLoosePlace (4.0f);
						// else if(step == 17 || step == 18)
					}
					else if ((step == 17.0f) || (step == 18.0f))
					{
						// VR_Reload_TestHeldAt(step == 17);
						qc::VR_Reload_TestHeldAt (float (step == 17.0f));
						// else if(step == 19)
					}
					else
					{
						if (step == 19.0f)
						{
							// entity e = VR_Reload_NextRound(world);
							e = qc::VR_Reload_NextRound (G->world).ofs ();
							// while(e)
							for (;;)
							{
								frame.loop ();
								if (!e)
									goto s138999;
								// entity next = VR_Reload_NextRound(e);
								next = qc::VR_Reload_NextRound (Ent (e)).ofs ();
								// if(e.vr_ammo_front && e.carry_player == world)
								t10 = E (e)->vr_ammo_front;
								t14 = QI (t10 != 0.0f);
								if (t14)
								{
									t14 = QI (E (e)->carry_player == G->world);
								}
								if (t10 && QF (t14))
								{
									// bprint(sprintf("reload: %s shot (shots meet it %g)\n", VR_Reload_Desc(e), e.takedamage != DAMAGE_NO));
									I (OFS_RETURN) = qc::VR_Reload_Desc (Ent (e)).id ();
									bi::bprint (bi::sprintf (qstr::reload_s_shot_shots_meet_it,
									                         F (OFS_RETURN),
									                         float (E (e)->takedamage != qk::DAMAGE_NO)));
									// T_Damage(e, self, self, 4);
									qc::T_Damage (Ent (e), G->self, G->self, 4.0f);
								}
								// e = next;
								e = next;
							}
							// }
						}
						// else if(step == 15)
						if (step == 15.0f)
						{
							// if(VRGetEntWeapon(self, cVR_OffHand) == WID_SUPER_SHOTGUN && !VR_Reload_SsgIsOpen(self, cVR_OffHand))
							t15 = E (G->self)->weapon2;
							t16 = QI (((E (G->self)->weapon * 0.0f) + t15) == 5.0f);
							if (t16)
							{
								t17 = !qc::VR_Reload_SsgIsOpen (G->self, qk::cVR_OffHand);
							}
							if (QF (t16) && t17)
							{
								// VR_Reload_SsgBreak(self, cVR_OffHand, "test step 15");
								qc::VR_Reload_SsgBreak (G->self, qk::cVR_OffHand, qstr::test_step_15);
								// else
								// bprint("reload: the off hand holds no super shotgun shut (immersive reloading on?)\n");
							}
							else
							{
								bi::bprint (qstr::reload_the_off_hand_holds_no_4);
								// else if(step == 16)
							}
						}
						else if (step == 16.0f)
						{
							// float tw = VRGetEntWeapon(self, cVR_OffHand);
							t18 = E (G->self)->weapon2;
							tw = (E (G->self)->weapon * 0.0f) + t18;
							// if(tw != WID_NAILGUN && tw != WID_SUPER_NAILGUN && tw != WID_LIGHTNING)
							t19 = QI ((tw != 6.0f) && (tw != 7.0f));
							if (QF (t19) && (tw != 11.0f))
							{
								// bprint("reload: the off hand holds no nailgun, super nailgun or thunderbolt\n");
								bi::bprint (qstr::reload_the_off_hand_holds_no_5);
								// else
								// VRSetEntWeaponFlags(self, cVR_OffHand, VRGetEntWeaponFlags(self, cVR_OffHand) | QVR_WPNFLAG_USE_SECONDARY_AMMO);
							}
							else
							{
								t21 = E (G->self)->weaponflags2;
								qc::VRSetEntWeaponFlags (G->self,
								                         qk::cVR_OffHand,
								                         (float)((int)((E (G->self)->weaponflags * 0.0f) + t21) |
								                                 (int)qk::QVR_WPNFLAG_USE_SECONDARY_AMMO));
								// float ta = WeaponIdToAmmoId(tw, VRGetEntWeaponFlags(self, cVR_OffHand));
								t24 = E (G->self)->weaponflags2;
								ta = qc::WeaponIdToAmmoId (tw, (E (G->self)->weaponflags * 0.0f) + t24);
								// VR_AmmoUtil_AddAmmoCountByAmmoId(self, ta, 100);
								qc::VR_AmmoUtil_AddAmmoCountByAmmoId (G->self, ta, 100.0f);
								// VRSetEntWeaponClip(self, cVR_OffHand, 0);
								qc::VRSetEntWeaponClip (G->self, qk::cVR_OffHand, 0.0f);
								// VR_Reload_AmmoChanged(self);
								qc::VR_Reload_AmmoChanged (G->self);
								// bprint(sprintf("reload: the off hand's gun on its other ammo (%g), its magazine spent\n", ta));
								bi::bprint (bi::sprintf (qstr::reload_the_off_hand_s_gun_3, ta));
								// VR_Reload_TestReport();
							}
						}
					}
				}
			}
		}
	}
s138999:
	qc::VR_Reload_TestReport (game::self ());
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_Reload_Check ()
{
	float* const qg = qcvm->globals;
	qc::VR_Reload_Check (F (OFS_PARM0), Str (I (OFS_PARM1)));
	QCPP_DONEG ();
}
void VR_Reload_TestHeld ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_Reload_TestHeld (game::self (), F (OFS_PARM0)).id ();
}
void VR_Reload_TestReport ()
{
	float* const qg = qcvm->globals;
	qc::VR_Reload_TestReport (game::self ());
	QCPP_DONEG ();
}
void VR_Reload_TestSetup ()
{
	float* const qg = qcvm->globals;
	qc::VR_Reload_TestSetup (game::self ());
	QCPP_DONEG ();
}
void VR_Reload_TestTakeMag ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_Reload_TestTakeMag (F (OFS_PARM0), F (OFS_PARM1), Str (I (OFS_PARM2))).ofs ();
}
void VR_Reload_TestTake ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_Reload_TestTake (F (OFS_PARM0), F (OFS_PARM1), Str (I (OFS_PARM2))).ofs ();
}
void VR_Reload_TestLoose ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Reload_TestLoose ();
}
void VR_Reload_SsgSelfTest ()
{
	float* const qg = qcvm->globals;
	qc::VR_Reload_SsgSelfTest ();
	QCPP_DONEG ();
}
void VR_Reload_MagSelfTest ()
{
	float* const qg = qcvm->globals;
	qc::VR_Reload_MagSelfTest ();
	QCPP_DONEG ();
}
void VR_Reload_SelfTest ()
{
	float* const qg = qcvm->globals;
	qc::VR_Reload_SelfTest ();
	QCPP_DONEG ();
}
void VR_Reload_TestLoosePlace ()
{
	float* const qg = qcvm->globals;
	qc::VR_Reload_TestLoosePlace (F (OFS_PARM0));
	QCPP_DONEG ();
}
void VR_Reload_TestLooseReport ()
{
	float* const qg = qcvm->globals;
	qc::VR_Reload_TestLooseReport (game::self ());
	QCPP_DONEG ();
}
void VR_Reload_TestLyingGun ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_Reload_TestLyingGun (game::self ()).ofs ();
}
void VR_Reload_TestLying ()
{
	float* const qg = qcvm->globals;
	qc::VR_Reload_TestLying (F (OFS_PARM0));
	QCPP_DONEG ();
}
void VR_Reload_TestBoxNearest ()
{
	float* const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_Reload_TestBoxNearest (Ent (I (OFS_PARM0)), QV (OFS_PARM1), QV (OFS_PARM2));
	QSETV (OFS_RETURN, r);
}
void VR_Reload_TestSegDist ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Reload_TestSegDist (QV (OFS_PARM0), QV (OFS_PARM1), QV (OFS_PARM2));
}
void VR_Reload_TestHeldShape ()
{
	float* const qg = qcvm->globals;
	qc::VR_Reload_TestHeldShape (game::self ());
	QCPP_DONEG ();
}
void VR_Reload_TestHeldAt ()
{
	float* const qg = qcvm->globals;
	qc::VR_Reload_TestHeldAt (F (OFS_PARM0));
	QCPP_DONEG ();
}
void VR_Reload_TestReinsert ()
{
	float* const qg = qcvm->globals;
	qc::VR_Reload_TestReinsert ();
	QCPP_DONEG ();
}
void VR_Reload_TestMagNails ()
{
	float* const qg = qcvm->globals;
	qc::VR_Reload_TestMagNails ();
	QCPP_DONEG ();
}
void VR_Reload_MagNailsLayAt ()
{
	float* const qg = qcvm->globals;
	qc::VR_Reload_MagNailsLayAt (QV (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void VR_Reload_TestMagNailsLayout ()
{
	float* const qg = qcvm->globals;
	qc::VR_Reload_TestMagNailsLayout (game::self ());
	QCPP_DONEG ();
}
void VR_Reload_MagNailsLayout ()
{
	float* const qg = qcvm->globals;
	qc::VR_Reload_MagNailsLayout (game::self ());
	QCPP_DONEG ();
}
void VR_Reload_TestMagNailsLying ()
{
	float* const qg = qcvm->globals;
	qc::VR_Reload_TestMagNailsLying ();
	QCPP_DONEG ();
}
void VR_Reload_TestMagForceGrab ()
{
	float* const qg = qcvm->globals;
	qc::VR_Reload_TestMagForceGrab (game::self ());
	QCPP_DONEG ();
}
void VR_Reload_TestPouchCatchWatch ()
{
	float* const qg = qcvm->globals;
	qc::VR_Reload_TestPouchCatchWatch ();
	QCPP_DONEG ();
}
void VR_Reload_TestPouchCatchNext ()
{
	float* const qg = qcvm->globals;
	qc::VR_Reload_TestPouchCatchNext ();
	QCPP_DONEG ();
}
void VR_Reload_TestPouchCatchEject ()
{
	float* const qg = qcvm->globals;
	qc::VR_Reload_TestPouchCatchEject ();
	QCPP_DONEG ();
}
void VR_Reload_TestPouchCatch ()
{
	float* const qg = qcvm->globals;
	qc::VR_Reload_TestPouchCatch ();
	QCPP_DONEG ();
}
void VR_Reload_TestStartGun ()
{
	float* const qg = qcvm->globals;
	qc::VR_Reload_TestStartGun (game::self (), F (OFS_PARM0));
	QCPP_DONEG ();
}
void VR_Reload_Test ()
{
	float* const qg = qcvm->globals;
	qc::VR_Reload_Test ();
	QCPP_DONEG ();
}
} // namespace qct

#endif // QVR_TESTS
