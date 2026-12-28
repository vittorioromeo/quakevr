// vr_attach_test.cpp -- the game code of QuakeC's vr_attach_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "decls/vr.h"
#include "decls/hip.h"
#include "decls/honey.h"
#include "decls/items.h"
#include "decls/vr_ad.h"
#include "decls/vr_carry.h"
#include "decls/vr_embed.h"
#include "decls/vr_reload.h"
#include "decls/vr_util.h"
#include "decls/vr_wpnholster.h"
#include "decls/weapons.h"
#include "gview/vr_attach_test.h"
#include "game_fields.h"
#include "game_ent.h"
#include "common.h"
#include "cmd.h"
#include "cvar.h"

#ifdef QVR_TESTS

namespace
{
namespace g
{
constexpr int vr_atg_pks = 17286;
} // namespace g
namespace fld
{
constexpr int wi_attach = 723;
constexpr int classname = 28;
constexpr int health = 48;
constexpr int velocity = 16;
constexpr int flags = 76;
constexpr int wi_adup = 716;
constexpr int weaponmodel = 51;
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_AT_To = 4303;
constexpr int VR_AT_Bayonet = 4304;
constexpr int VR_AT_Name = 4305;
constexpr int VR_AT_Attachment = 4306;
constexpr int VR_AT_OffHolds = 4307;
constexpr int VR_AT_OffEmpty = 4308;
constexpr int VR_AT_SnapGap = 4309;
constexpr int VR_AT_Give = 4310;
constexpr int VR_AT_Finish = 4311;
constexpr int VR_AT_Snap = 4312;
constexpr int VR_AT_TipCheck = 4313;
constexpr int VR_AT_Lying = 4314;
constexpr int VR_AT_Begin = 4315;
constexpr int VR_AT_ShotCheck = 4316;
constexpr int VR_AT_HudCheck = 4317;
constexpr int VR_AT_HeldProbe = 4318;
constexpr int VR_AT_Trigger = 4319;
constexpr int VR_AT_HoldGrunt = 4320;
constexpr int VR_AT_Frame = 4321;
constexpr int VR_AT_FlatFrame = 4322;
constexpr int VR_AT_MountGap = 4323;
constexpr int VR_AT_PressJ = 4324;
constexpr int VR_AT_ArrivalCheck = 4325;
constexpr int VR_AT_AnimFrame = 4326;
constexpr int VR_AT_PersistSet = 4327;
constexpr int VR_AT_PersistCheck = 4328;
constexpr int VR_AREC_Uid = 4329;
constexpr int VR_AREC_Dg = 4330;
constexpr int VR_AREC_Note = 4331;
constexpr int VR_AREC_DaggerGun = 4332;
constexpr int VR_AREC_Set = 4333;
constexpr int VR_AREC_CheckGun = 4334;
constexpr int VR_AREC_Check = 4335;
constexpr int VR_AT_HolsterOne = 4336;
constexpr int VR_AT_HolsterSet = 4337;
constexpr int VR_AT_EntNum = 4338;
constexpr int VR_AttachMPTest_Frame = 4339;
constexpr int VR_ATG_Wid = 4340;
constexpr int VR_ATG_Give = 4341;
constexpr int VR_ATG_Report = 4342;
constexpr int VR_ATG_Frame = 4343;
constexpr int VR_AER_Wid = 4344;
constexpr int VR_AER_Heavy = 4345;
constexpr int VR_AER_Fire = 4346;
constexpr int VR_AER_PhaseStart = 4347;
constexpr int VR_AER_FrameSeen = 4348;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm a_delayed_blast_not_required {60173}; // ", a delayed blast: not required"
constexpr game::StrImm a_shot_mid_reach_cancels_nothing {60129}; // "a shot mid-reach cancels: nothing put on, the attachment ..."
constexpr game::StrImm an_armed_grunt_s_stowed_gun {60147}; // "an armed grunt's stowed gun's record kept by the sweep (%..."
constexpr game::StrImm and_shut_again {60115}; // "and shut again"
constexpr game::StrImm and_still_stuck_the_hand_on {60116}; // "and still stuck, the hand on it, after the reload"
constexpr game::StrImm attach {60049}; // "attach"
constexpr game::StrImm attach_pick_up_missed_gun_at {60083}; // "attach: pick-up missed: gun at %v angles %v box %v %v, ha..."
constexpr game::StrImm attach_snap_nudge_g_attachment_v {60054}; // "attach: snap nudge %g: attachment %v, target %v (%.1f off..."
constexpr game::StrImm attach_the_pull_begins_nl {60070}; // "attach: the pull begins\n"
constexpr game::StrImm attach_the_pull_ends_nl {60075}; // "attach: the pull ends\n"
constexpr game::StrImm attach_tip_drawn_v_server_v {60056}; // "attach: tip drawn %v, server %v; mount %v; muzzle %v; han..."
constexpr game::StrImm attachanim {60045}; // "attachanim"
constexpr game::StrImm attachanimdagger {60044}; // "attachanimdagger"
constexpr game::StrImm attachdagger {60047}; // "attachdagger"
constexpr game::StrImm attachdaggerflat {60046}; // "attachdaggerflat"
constexpr game::StrImm attachflat {60048}; // "attachflat"
constexpr game::StrImm attachguns {60043}; // "attachguns"
constexpr game::StrImm attachholster_set_nl {60151}; // "attachholster: set\n"
constexpr game::StrImm attachmp_bayonet_in_player_g_s {60152}; // "attachmp: bayonet in player %g's off hand\n"
constexpr game::StrImm attachmp_dagger_in_player_g_s {60154}; // "attachmp: dagger in player %g's off hand\n"
constexpr game::StrImm attachmp_lying_wid_g_attach_g {60160}; // "attachmp: lying wid=%g attach=%g stuck=%g speed=%.0f at=%..."
constexpr game::StrImm attachmp_monster_ent_g_class_s {60161}; // "attachmp: monster ent=%g class=%s health=%g\n"
constexpr game::StrImm attachmp_no_player_g_to_put {60156}; // "attachmp: no player %g to put\n"
constexpr game::StrImm attachmp_no_player_g_with_an {60153}; // "attachmp: no player %g with an empty off hand\n"
constexpr game::StrImm attachmp_player_ent_g_main_g {60159}; // "attachmp: player ent=%g main=%g,%g off=%g,%g holsters=%s\n"
constexpr game::StrImm attachmp_player_g_put_at_v {60155}; // "attachmp: player %g put at %v\n"
constexpr game::StrImm attachmp_propshots_g_nl {60162}; // "attachmp: propshots=%g\n"
constexpr game::StrImm attachmp_report_done_nl {60163}; // "attachmp: report done\n"
constexpr game::StrImm attachpersist {60134}; // "attachpersist"
constexpr game::StrImm attachpersist_set_the_dagger_g_nl {60133}; // "attachpersist: set (the dagger #%g)\n"
constexpr game::StrImm attachrec {60142}; // "attachrec"
constexpr game::StrImm attachrec_set_guns_g_g_g {60140}; // "attachrec: set (guns #%g #%g #%g #%g, stowed #%g)\n"
constexpr game::StrImm attack_nl {58719}; // "+attack\n"
constexpr game::StrImm attack_nl_2 {58720}; // "-attack\n"
constexpr game::StrImm both {60186}; // "both"
constexpr game::StrImm bounds_check_failed_0_g_g {76598}; // "bounds check failed (0 <= %g < %g is false)\n"
constexpr game::StrImm bounds_check_failed_nl {76599}; // "bounds check failed\n"
constexpr game::StrImm brought_to_the_shotgun_s_mount {60066}; // "brought to the shotgun's mount, the bayonet snaps on (att..."
constexpr game::StrImm comma {60158}; // ","
constexpr game::StrImm daggers_as_bayonets_off_j_leaves {60105}; // "Daggers as Bayonets off: J leaves the dagger in the off h..."
constexpr game::StrImm drawn_again_the_bayonet_on_it {60079}; // "drawn again: the bayonet on it (attach %g)"
constexpr game::StrImm dropped_lying_with_its_record_the {60080}; // "dropped: lying with its record, the bayonet on it (%s)"
constexpr game::StrImm echo_attachguns_mark_holster_s_nl {60174}; // "echo attachguns_mark holster %s\n"
constexpr game::StrImm echo_attachguns_mark_pickup_progs_g {60180}; // "echo attachguns_mark pickup progs/g_nail.mdl progs/g_rock..."
constexpr game::StrImm echo_attachguns_mark_s_s_nl {60164}; // "echo attachguns_mark %s %s\nvr_attach_report\n"
constexpr game::StrImm echo_attachguns_mark_world_s_nl {60178}; // "echo attachguns_mark world %s\n"
constexpr game::StrImm embedrate {60042}; // "embedrate"
constexpr game::StrImm embedrate_s_in_the_hand_g {60183}; // "embedrate: %s in the hand: %g shots, %g frame changes, %g..."
constexpr game::StrImm embedrate_s_stuck_g_shots_g {60195}; // "embedrate: %s stuck: %g shots (%g from the prop), %g fram..."
constexpr game::StrImm embedsettle {60041}; // "embedsettle"
constexpr game::StrImm embedsettle_s_at_rest_in_g {60190}; // "embedsettle: %s at rest in %g s: %g frame changes, %g set..."
constexpr game::StrImm embedsettle_s_let_go_of_on {60188}; // "embedsettle: %s let go of on its frame %g\n"
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm grabmain_nl {59186}; // "-grabmain\n"
constexpr game::StrImm grabmain_nl_graboff_nl {60065}; // "+grabmain\n+graboff\n"
constexpr game::StrImm grabmain_nl_graboff_nl_attack_nl {60050}; // "-grabmain\n-graboff\n-attack\nvr_test_handcontact 1 0\nvr..."
constexpr game::StrImm grabmain_nl_vr_mock_hand_aim {60102}; // "+grabmain\nvr_mock_hand_aim main off\n"
constexpr game::StrImm graboff_nl {59093}; // "+graboff\n"
constexpr game::StrImm graboff_nl_2 {59096}; // "-graboff\n"
constexpr game::StrImm graboff_nl_vr_mock_hand_aim {60069}; // "-graboff\nvr_mock_hand_aim off off\n"
constexpr game::StrImm grip_and_secondary_at_mount {60074}; // "grip and B/Y at the mount pull it off into that hand..."
constexpr game::StrImm hand {57368}; // "hand"
constexpr game::StrImm held_at_the_mount_just_after {60076}; // "held at the mount just after the pull, it doesn't snap st..."
constexpr game::StrImm holstered_the_same_record_the_bayonet {60078}; // "holstered: the same record, the bayonet on it (attach %g)"
constexpr game::StrImm impulse_52_nl {60104}; // "impulse 52\n"
constexpr game::StrImm impulse_55_nl {60113}; // "impulse 55\n"
constexpr game::StrImm its_angles_v_gun_hand_v {60055}; // "its angles %v, gun hand %v, off hand %v\n"
constexpr game::StrImm j_after_the_cancel_on {60130}; // "J after the cancel: on"
constexpr game::StrImm j_after_the_cancel_on_the {60131}; // "J after the cancel: on the gun, the off hand empty"
constexpr game::StrImm j_again_halfway_to_the_mount {60125}; // "J again: halfway to the mount, still on"
constexpr game::StrImm j_again_taken_off {60126}; // "J again: taken off"
constexpr game::StrImm j_again_taken_off_into_the {60108}; // "J again: taken off into the empty off hand"
constexpr game::StrImm j_halfway_to_the_gun_nothing {60120}; // "J: halfway to the gun, nothing on yet (the impulse held w..."
constexpr game::StrImm j_on_again {60109}; // "J: on again"
constexpr game::StrImm j_the_bayonet_goes_on {60123}; // "J: the bayonet goes on"
constexpr game::StrImm j_the_bayonet_in_the_off {60107}; // "J: the bayonet in the off hand goes on the shotgun"
constexpr game::StrImm j_the_dagger_goes_on {60122}; // "J: the dagger goes on"
constexpr game::StrImm j_the_dagger_in_the_off {60106}; // "J: the dagger in the off hand goes on the shotgun as its ..."
constexpr game::StrImm lying {58570}; // "lying"
constexpr game::StrImm n0 {53525}; // "0"
constexpr game::StrImm n1 {54853}; // "1"
constexpr game::StrImm not_found {58826}; // "not found"
constexpr game::StrImm nothing {54842}; // "nothing"
constexpr game::StrImm one_of_its {60185}; // "one of its"
constexpr game::StrImm picked_up_by_the_hand_the {60084}; // "picked up by the hand: the same record, the bayonet on it..."
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm r_s_reloaded_where_it_is {60114}; // "R: %s reloaded where it is stuck (clip %g -> %g), still s..."
constexpr game::StrImm s_3f_s_after_j_reach {60118}; // "%s %.3f s after J (reach time %.2f), the off hand %.1f un..."
constexpr game::StrImm s_a_bayonet_fits_it {60166}; // "%s: a bayonet fits it"
constexpr game::StrImm s_dropped_from_the_holster_lying {60176}; // "%s: dropped from the holster, lying"
constexpr game::StrImm s_fired_where_it_is_stuck {60058}; // "%s: fired where it is stuck (shots from the prop %g, the ..."
constexpr game::StrImm s_fired_where_it_is_stuck_2 {60172}; // "%s: fired where it is stuck (shots from the prop %g, the ..."
constexpr game::StrImm s_held_in_both_hands_as {60170}; // "%s: held in both hands as V was pressed"
constexpr game::StrImm s_held_in_s_hands_as {60184}; // "%s: held in %s hands as V is pressed"
constexpr game::StrImm s_held_probe_the_off_hand {60062}; // "%s: held probe: the off hand carries %s\n"
constexpr game::StrImm s_hud_probe_weapon_g_clip {60060}; // "%s: hud probe: weapon %g clip %g\n"
constexpr game::StrImm s_its_shot_s_frames_run {60193}; // "%s: its shot's frames run out on it (%g changes)"
constexpr game::StrImm s_j_again_takes_it_off {60168}; // "%s: J again takes it off into the off hand"
constexpr game::StrImm s_j_on_again {60169}; // "%s: J: on again"
constexpr game::StrImm s_j_puts_the_bayonet_in {60167}; // "%s: J puts the bayonet in the off hand on"
constexpr game::StrImm s_let_go_of_mid_animation {60191}; // "%s let go of mid-animation: back at rest (frame %g, %g s)"
constexpr game::StrImm s_let_go_of_the_trigger {60192}; // "%s let go of, the trigger held: nothing more fires (%g)"
constexpr game::StrImm s_s_g {60157}; // "%s%s%g"
constexpr game::StrImm s_stabbed_with_its_bayonet_the {60092}; // "%s stabbed with its bayonet: the grunt hurt (%g) and the ..."
constexpr game::StrImm s_still_stuck_after_its_shot {60111}; // "%s: still stuck after its shot (no pull)"
constexpr game::StrImm s_stuck_and_fired_its_hand {60095}; // "%s stuck and fired: its hand still on it, with %g cm more..."
constexpr game::StrImm s_stuck_every_shot_s_flash {60197}; // "%s stuck: every shot's flash and effects on the prop (%g ..."
constexpr game::StrImm s_stuck_fires_as_fast_as {60196}; // "%s stuck: fires as fast as in the hand (%g shots, %g in t..."
constexpr game::StrImm s_stuck_its_frames_go_on {60198}; // "%s stuck: its frames go on as in the hand (%g changes, %g..."
constexpr game::StrImm s_stuck_its_shot_barely_shoves {60094}; // "%s stuck: its shot barely shoves the grunt it is in (%.0f..."
constexpr game::StrImm s_stuck_its_start_sound_as {60199}; // "%s stuck: its start sound as in the hand (%g, %g in the h..."
constexpr game::StrImm s_stuck_the_bayonet_on_it {60093}; // "%s stuck: the bayonet on it, its hand drives it"
constexpr game::StrImm s_stuck_the_grunt_hurt_g {60200}; // "%s stuck: the grunt hurt (%g%s)"
constexpr game::StrImm s_stuck_the_hud_shows_its {60059}; // "%s stuck: the HUD shows its ammo (prop weapon %g, ammo ty..."
constexpr game::StrImm s_stuck_the_off_hand_s {60100}; // "%s stuck: the off hand's round goes in where it is (clip ..."
constexpr game::StrImm s_the_drawn_bayonet_s_tip {60057}; // "%s: the drawn bayonet's tip where the server's is (%.2f u..."
constexpr game::StrImm s_the_hand_let_go_of {60194}; // "%s: the hand let go of it"
constexpr game::StrImm s_the_same_record_s_g {60141}; // "%s: the same record (%s #%g, was #%g), its dagger on it (..."
constexpr game::StrImm s_the_stuck_gun_fired_its {60189}; // "%s: the stuck gun fired (its frame %g)"
constexpr game::StrImm s_v_sticks_it_the_hand {60187}; // "%s: V sticks it, the hand drives it"
constexpr game::StrImm s_v_thrusts_its_bayonet_in {60171}; // "%s: V thrusts its bayonet in%s: hurt %g, stuck by its poi..."
constexpr game::StrImm test {54850}; // "test"
constexpr game::StrImm the_attach_key_takes_it_off {60138}; // "the Attach key takes it off into the empty main hand: the..."
constexpr game::StrImm the_attach_key_takes_the_main {60150}; // "the Attach key takes the main hand's dagger off into the ..."
constexpr game::StrImm the_attachment_never_snapped_on_1f {60067}; // "the attachment never snapped on (%.1f units off the mount)"
constexpr game::StrImm the_broken_record_made_a_record {60148}; // "the broken record made a record at the load (%s #%g, clip..."
constexpr game::StrImm one_button_at_mount {60071}; // "one button alone at the mount leaves the attachment on..."
constexpr game::StrImm the_entity_it_was_keeps_none {60149}; // "... the entity it was keeps none of it (attachment %g; %g..."
constexpr game::StrImm the_gun {60177}; // "the gun"
constexpr game::StrImm the_holstered_nailgun {60145}; // "the holstered nailgun"
constexpr game::StrImm the_lying_nailgun {60146}; // "the lying nailgun"
constexpr game::StrImm the_main_hand_s_nailgun {60143}; // "the main hand's nailgun"
constexpr game::StrImm the_off_hand_s_nailgun_moved {60144}; // "the off hand's nailgun (moved there)"
constexpr game::StrImm the_shotgun {60090}; // "the shotgun"
constexpr game::StrImm the_shotgun_in_the_hand {60068}; // "the shotgun in the hand"
constexpr game::StrImm the_shotgun_in_the_hand_still {60135}; // "the shotgun in the hand still has its bayonet (weapon %g,..."
constexpr game::StrImm the_shotgun_in_the_off_hand {60137}; // "the shotgun in the off hand still has its dagger (weapon ..."
constexpr game::StrImm the_shotgun_with_its_bayonet_fires {60103}; // "the shotgun with its bayonet fires in the hand (%g shell ..."
constexpr game::StrImm the_super_shotgun {60091}; // "the super shotgun"
constexpr game::StrImm the_super_shotgun_fired_empty_while {60112}; // "the super shotgun fired empty while stuck breaks open the..."
constexpr game::StrImm the_super_shotgun_in_the_left {60136}; // "the super shotgun in the left hip holster still has its b..."
constexpr game::StrImm the_super_shotgun_stuck_broken_open {60098}; // "the super shotgun stuck: broken open where it is by its B..."
constexpr game::StrImm the_trip_over_in_the_off {60127}; // "the trip over: in the off hand, the gun bare (not snapped..."
constexpr game::StrImm the_trip_over_on_the_gun {60124}; // "the trip over: on the gun, the off hand empty"
constexpr game::StrImm thrown_point_first_stuck_by_the {60089}; // "thrown point first: stuck by the bayonet's point, the bay..."
constexpr game::StrImm thrown_weapon {53762}; // "thrown_weapon"
constexpr game::StrImm timed_out_gun_g_state_g {60165}; // "timed out: gun %g state %g"
constexpr game::StrImm timed_out_state_g {59522}; // "timed out: state %g"
constexpr game::StrImm timed_out_state_g_g {60064}; // "timed out: state %g/%g"
constexpr game::StrImm two_handed {57527}; // " (two-handed)"
constexpr game::StrImm v_s_s_bayonet_thrust_in {60110}; // "V: %s's bayonet thrust in: hurt %g, stuck, the hand drive..."
constexpr game::StrImm vr_attach_daggers {51599}; // "vr_attach_daggers"
constexpr game::StrImm vr_attach_probe {60052}; // "vr_attach_probe"
constexpr game::StrImm vr_attach_report_nl {60175}; // "vr_attach_report\n"
constexpr game::StrImm vr_bayonet {55084}; // "vr_bayonet"
constexpr game::StrImm vr_dm_test {51903}; // "vr_dm_test"
constexpr game::StrImm vr_embed {51991}; // "vr_embed"
constexpr game::StrImm vr_embed_fire {52001}; // "vr_embed_fire"
constexpr game::StrImm vr_flat_attach_debug {60119}; // "vr_flat_attach_debug"
constexpr game::StrImm vr_flat_punch_v_nl {59889}; // "vr_flat_punch v\n"
constexpr game::StrImm vr_flatattach_report_nl {60132}; // "vr_flatattach_report\n"
constexpr game::StrImm vr_flathud_report_nl {60061}; // "vr_flathud_report\n"
constexpr game::StrImm vr_held_report_nl {60063}; // "vr_held_report\n"
constexpr game::StrImm vr_hit_stagger {52436}; // "vr_hit_stagger"
constexpr game::StrImm vr_knockdown {52552}; // "vr_knockdown"
constexpr game::StrImm vr_melee_push {52651}; // "vr_melee_push"
constexpr game::StrImm vr_mock_button_main_secondary_0 {60097}; // "vr_mock_button main secondary 0\n"
constexpr game::StrImm vr_mock_button_main_secondary_1 {60096}; // "vr_mock_button main secondary 1\n"
constexpr game::StrImm vr_mock_button_main_trigger_g {60014}; // "vr_mock_button main trigger %g\n"
constexpr game::StrImm vr_mock_button_off_secondary_0 {60051}; // "vr_mock_button off secondary 0\nvr_mock_hand_to_absolute 0\n"
constexpr game::StrImm vr_mock_button_off_secondary_0_2 {60073}; // "vr_mock_button off secondary 0\n"
constexpr game::StrImm vr_mock_hand_aim_off_v {60053}; // "vr_mock_hand_aim off %v\nvr_mock_hand_to off by %v\n"
constexpr game::StrImm vr_mock_hand_off_0_15 {60101}; // "vr_mock_hand off -0.15 1.2 -0.45 70 0 0\n"
constexpr game::StrImm vr_mock_hand_to_absolute_1 {59510}; // "vr_mock_hand_to_absolute 1\n"
constexpr game::StrImm vr_mock_hand_to_main_v {58884}; // "vr_mock_hand_to main %v\n"
constexpr game::StrImm vr_mock_hand_to_main_weaponpalm {60081}; // "vr_mock_hand_to main weaponpalm 0.5\n"
constexpr game::StrImm vr_mock_hand_to_off_by {60077}; // "vr_mock_hand_to off by 0 0 -16\n"
constexpr game::StrImm vr_mock_hand_to_off_g {60099}; // "vr_mock_hand_to off %g %g %g\n"
constexpr game::StrImm vr_mock_hand_to_off_v {59450}; // "vr_mock_hand_to off %v\n"
constexpr game::StrImm vr_mock_key_j_down_nl {60117}; // "vr_mock_key j down\n"
constexpr game::StrImm vr_mock_key_j_up_nl {60121}; // "vr_mock_key j up\n"
constexpr game::StrImm vr_mock_key_j_up_nl_2 {60128}; // "vr_mock_key j up\n+attack\n"
constexpr game::StrImm vr_test_handcontact_1_0_nl {60085}; // "vr_test_handcontact 1 0\n"
constexpr game::StrImm vr_test_handcontact_1_1_nl {60082}; // "vr_test_handcontact 1 1\n+grabmain\n"
constexpr game::StrImm vr_test_stow {60139}; // "vr_test_stow"
constexpr game::StrImm weapon_dagger {56871}; // "weapon_dagger"
constexpr game::StrImm weapon_inst {53470}; // "weapon_inst"
} // namespace qstr
using game::Ent;
using game::FnFrame;
using game::SelfScope;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// vr_attach_test.qc:1384
void ArraySet_vr_atg_pks (float indexs___, int value___)
{
	QCPP_ENTERF (24904);
	// entity vr_atg_pks[5]; // the pickups (removed at the end)
	if (!(indexs___ < 0.0f))
	{
		if (!(indexs___ >= 5.0f))
		{
			if (indexs___ < 3.0f)
			{
				if (indexs___ < 1.0f)
				{
					G->vr_atg_pks[0] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 2.0f)
				{
					G->vr_atg_pks[1] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 3.0f)
			{
				G->vr_atg_pks[2] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 4.0f)
			{
				G->vr_atg_pks[3] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 5.0f)
			{
				G->vr_atg_pks[4] = value___;
				QCPP_LEAVE ();
				return;
			}
		}
	}
	bi::error (qstr::bounds_check_failed_nl);
	QCPP_LEAVE ();
	return;
}

// vr_attach_test.qc:1384
void ArrayGet_vr_atg_pks (float __indexg)
{
	QCPP_ENTERF (24905);
	// entity vr_atg_pks[5]; // the pickups (removed at the end)
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 3.0f)
		{
			if (__indexg < 1.0f)
			{
				QCPP_RETURNG (g::vr_atg_pks);
				return;
			}
			if (__indexg < 2.0f)
			{
				QCPP_RETURNG (g::vr_atg_pks + 1);
				return;
			}
		}
		if (__indexg < 3.0f)
		{
			QCPP_RETURNG (g::vr_atg_pks + 2);
			return;
		}
		if (__indexg < 4.0f)
		{
			QCPP_RETURNG (g::vr_atg_pks + 3);
			return;
		}
		if (__indexg < 5.0f)
		{
			QCPP_RETURNG (g::vr_atg_pks + 4);
			return;
		}
	}
	bi::error (bi::sprintf (qstr::bounds_check_failed_0_g_g, __indexg, 5.0f));
	QCPP_RETURNG (g::vr_atg_pks + 4);
	return;
}


// vr_attach_test.qc:44
void VR_AT_To (float xS)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT_To);
	// vr_at_s = xS;
	G->vr_at_s = xS;
	// vr_at_t0 = time;
	G->vr_at_t0 = G->time;
	// vr_at_n = 0;
	G->vr_at_n = 0.0f;
	// };
}

// vr_attach_test.qc:52
Ent VR_AT_Bayonet (float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT_Bayonet);
	int e;
	// entity e = spawn();
	e = bi::spawn ().ofs ();
	// setorigin(e, VRGetEntHandPos(self, xHand));
	bi::setorigin (Ent (e),
	               (E (G->self)->handpos * float (xHand != G->cVR_OffHand)) +
	                   (E (G->self)->offhandpos * float (xHand == G->cVR_OffHand)));
	// entity oldSelf = self;
	// self = e;
	{
		const SelfScope selfScope {Ent (e)};
		// vr_bayonet();
		qc::vr_bayonet (game::self ());
		// self = oldSelf;
	}
	// setorigin(e, VRGetEntHandPos(self, xHand));
	bi::setorigin (Ent (e),
	               (E (G->self)->handpos * float (xHand != G->cVR_OffHand)) +
	                   (E (G->self)->offhandpos * float (xHand == G->cVR_OffHand)));
	// VR_Carry_Start(self, xHand, e);
	qc::VR_Carry_Start (G->self, xHand, Ent (e));
	// return e;
	return Ent (e);
}

// vr_attach_test.qc:71
Str VR_AT_Name ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT_Name);
	int ternary, ternary_77500, ternary_77501, ternary_77502, ternary_77503;
	// if(vr_at_guns)
	if (G->vr_at_guns != 0.0f)
	{
		// return vr_at_guns == 2 ? (vr_aer_settle ? "embedsettle" : "embedrate") : "attachguns";
		if (G->vr_at_guns == 2.0f)
		{
			if (G->vr_aer_settle != 0.0f)
			{
				ternary = qstr::embedsettle.id ();
			}
			else
			{
				ternary = qstr::embedrate.id ();
			}
			ternary_77500 = ternary;
			return Str (ternary_77500);
		}
		ternary_77500 = qstr::attachguns.id ();
		return Str (ternary_77500);
	}
	// if(vr_at_anim)
	if (G->vr_at_anim != 0.0f)
	{
		// return vr_at_kind == VR_ATT_DAGGER ? "attachanimdagger" : "attachanim";
		if (G->vr_at_kind == G->VR_ATT_DAGGER_)
		{
			ternary_77501 = qstr::attachanimdagger.id ();
			return Str (ternary_77501);
		}
		ternary_77501 = qstr::attachanim.id ();
		return Str (ternary_77501);
	}
	// if(vr_at_kind == VR_ATT_DAGGER)
	if (G->vr_at_kind == G->VR_ATT_DAGGER_)
	{
		// return vr_at_flat ? "attachdaggerflat" : "attachdagger";
		if (G->vr_at_flat != 0.0f)
		{
			ternary_77502 = qstr::attachdaggerflat.id ();
			return Str (ternary_77502);
		}
		ternary_77502 = qstr::attachdagger.id ();
		return Str (ternary_77502);
	}
	// return vr_at_flat ? "attachflat" : "attach";
	if (G->vr_at_flat != 0.0f)
	{
		ternary_77503 = qstr::attachflat.id ();
		return Str (ternary_77503);
	}
	ternary_77503 = qstr::attach.id ();
	return Str (ternary_77503);
}

// vr_attach_test.qc:89
void VR_AT_Attachment (float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT_Attachment);
	// if(vr_at_kind == VR_ATT_DAGGER)
	if (G->vr_at_kind == G->VR_ATT_DAGGER_)
	{
		// VRGiveEntWeapon(self, xHand, WID_SWORD, VR_ADMelee_Flags(VR_SWORDKIND_DAGGER), 0);
		F (OFS_RETURN) = qc::VR_ADMelee_Flags (G->IID_EMPATHY_SHIELDS_);
		qc::VRGiveEntWeapon (G->self, xHand, 13.0f, F (OFS_RETURN), 0.0f);
		// vr_at_dg = VRGetEntWeaponInst(self, xHand);
		G->vr_at_dg = qc::VRGetEntWeaponInst (G->self, xHand);
		// W_SetCurrentAmmo();
		qc::W_SetCurrentAmmo (game::self ());
		// return;
		return;
	}
	// VR_AT_Bayonet(xHand);
	qc::VR_AT_Bayonet (xHand);
	// };
}

// vr_attach_test.qc:102
float VR_AT_OffHolds (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT_OffHolds);
	float t2, t6;
	int t7 = I (85408); // (read before written on a path: the VM's slot)
	int c, t3;
	// if(vr_at_kind == VR_ATT_DAGGER)
	if (G->vr_at_kind == G->VR_ATT_DAGGER_)
	{
		// return VRGetEntWeapon(p, cVR_OffHand) == WID_SWORD && VR_ADMelee_Kind(VRGetEntWeaponFlags(p, cVR_OffHand)) == VR_SWORDKIND_DAGGER &&
		t2 = E (p)->weapon2;
		t3 = QI (((E (p)->weapon * 0.0f) + t2) == 13.0f);
		if (t3)
		{
			t6 = E (p)->weaponflags2;
			F (OFS_RETURN) = qc::VR_ADMelee_Kind ((E (p)->weaponflags * 0.0f) + t6);
			t7 = QI (F (OFS_RETURN) == G->IID_EMPATHY_SHIELDS_);
		}
		t3 = QI (QF (t3) && QF (t7));
		if (t3)
		{
			// VRGetEntWeaponInst(p, cVR_OffHand) == vr_at_dg && vr_at_dg != world; // (the same dagger: its record kept on the gun)
			I (OFS_RETURN) = qc::VRGetEntWeaponInst (p, G->cVR_OffHand).ofs ();
			t7 = QI (I (OFS_RETURN) == G->vr_at_dg.ofs ());
		}
		t3 = QI (QF (t3) && QF (t7));
		return QF (t3) && (G->vr_at_dg != G->world);
	}
	// entity c = VR_Carry_Held(p, cVR_OffHand);
	c = qc::VR_Carry_Held (p, G->cVR_OffHand).ofs ();
	// return c != world && c.classname == "vr_bayonet";
	t3 = QI (c != G->world.ofs ());
	if (t3)
	{
		t7 = QI (QCPP_SEQ (E (c)->classname, qstr::vr_bayonet));
	}
	return QF (t3) && QF (t7);
}

// vr_attach_test.qc:112
float VR_AT_OffEmpty (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT_OffEmpty);
	float t1 = F (77501); // (read before written on a path: the VM's slot)
	float t0;
	// return VR_Carry_Held(p, cVR_OffHand) == world && (vr_at_kind != VR_ATT_DAGGER || VRIsHandEmpty(p, cVR_OffHand));
	I (OFS_RETURN) = qc::VR_Carry_Held (p, G->cVR_OffHand).ofs ();
	t0 = I (OFS_RETURN) == G->world.ofs ();
	if (QI (t0))
	{
		t1 = G->vr_at_kind != G->VR_ATT_DAGGER_ || qc::VRIsHandEmpty (p, G->cVR_OffHand);
	}
	return t0 && t1;
}

// vr_attach_test.qc:119
float VR_AT_SnapGap (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT_SnapGap);
	float ternary, ternary_77502, t0;
	int c;
	glm::vec3 v0;
	// if(vr_at_kind == VR_ATT_DAGGER)
	if (G->vr_at_kind == G->VR_ATT_DAGGER_)
	{
		// return VR_AT_OffHolds(p) ? vlen(VR_Attach_MuzzleOf(p, cVR_OffHand) - VR_Attach_HandPoint(p, cVR_MainHand, vr_at_kind, 2)) : -1;
		t0 = qc::VR_AT_OffHolds (p) != 0.0f;
		if (QI (t0))
		{
			v0 = qc::VR_Attach_MuzzleOf (p, G->cVR_OffHand);
			t0 = qbi::vlen (v0 - qc::VR_Attach_HandPoint (p, G->TRUE_, G->vr_at_kind, 2.0f));
			ternary = t0;
			return ternary;
		}
		ternary = -1.0f;
		return ternary;
	}
	// entity c = VR_Carry_Held(p, cVR_OffHand);
	c = qc::VR_Carry_Held (p, G->cVR_OffHand).ofs ();
	// return c != world ? vlen(c.origin - VR_Attach_HandPoint(p, cVR_MainHand, vr_at_kind, 1)) : -1;
	if (c != G->world.ofs ())
	{
		v0 = E (c)->origin;
		t0 = qbi::vlen (v0 - qc::VR_Attach_HandPoint (p, G->TRUE_, G->vr_at_kind, 1.0f));
		ternary_77502 = t0;
		return ternary_77502;
	}
	ternary_77502 = -1.0f;
	return ternary_77502;
}

// vr_attach_test.qc:130
void VR_AT_Give (Ent self, float xWid, float xOn)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT_Give);
	float ternary;
	// VR_EH_Give(xWid, 0);
	qc::VR_EH_Give (self, xWid, 0.0f);
	// vr_at_rec = VRGetEntWeaponInst(self, cVR_MainHand);
	G->vr_at_rec = qc::VRGetEntWeaponInst (self, G->TRUE_);
	// vr_at_rec.wi_attach = xOn ? vr_at_kind : 0;
	if (xOn != 0.0f)
	{
		ternary = G->vr_at_kind;
	}
	else
	{
		ternary = 0.0f;
	}
	G->vr_at_rec.set (&qfields::wi_attach, ternary);
	// self.ammo_shells = 60;
	self.set (&qfields::ammo_shells, 60.0f);
	// vr_at_rec.wi_clip = VR_ClipSizeIn(self, cVR_MainHand);
	F (OFS_RETURN) = qc::VR_ClipSizeIn (self, G->TRUE_);
	G->vr_at_rec.set (&qfields::wi_clip, F (OFS_RETURN));
	// W_SetCurrentAmmoFor(cVR_MainHand);
	qc::W_SetCurrentAmmoFor (self, G->TRUE_);
	// VRSetAttackFinished(cVR_MainHand, 0);
	qc::VRSetAttackFinished (self, G->TRUE_, 0.0f);
	// };
}

// vr_attach_test.qc:141
void VR_AT_Finish ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT_Finish);
	// localcmd("-grabmain\n-graboff\n-attack\nvr_test_handcontact 1 0\nvr_mock_button main trigger 0\nvr_mock_hand_aim off off\nvr_mock_hand_aim main off\n");
	bi::localcmd (qstr::grabmain_nl_graboff_nl_attack_nl);
	// if(!vr_at_flat)
	if (!QI (G->vr_at_flat))
	{
		// localcmd("vr_mock_button off secondary 0\nvr_mock_hand_to_absolute 0\n");
		bi::localcmd (qstr::vr_mock_button_off_secondary_0);
		Cbuf_AddText ("vr_mock_button off grip 0\n");
	}
	// cvar_set("vr_attach_probe", "0");
	bi::cvar_set (qstr::vr_attach_probe, qstr::n0);
	// VR_PE_Finish();
	qc::VR_PE_Finish ();
	// };
}

// vr_attach_test.qc:154
float VR_AT_Snap (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT_Snap);
	float t2 = F (85408); // (read before written on a path: the VM's slot)
	float dg, ternary_77506, cosA, sinA, t0;
	int p, c, ternary;
	glm::vec3 at, src, ternary_77510, want, ca, bf, ternary_77522, k, a0, ternary_77533, v0, v3, v6, v7, v9, v10, v15;
	// entity p = self;
	p = self.ofs ();
	// if(vr_at_rec.wi_attach == vr_at_kind)
	if (E (G->vr_at_rec)->wi_attach == G->vr_at_kind)
	{
		// return TRUE;
		return G->TRUE_;
	}
	// entity c = VR_Carry_Held(p, cVR_OffHand);
	c = qc::VR_Carry_Held (Ent (p), G->cVR_OffHand).ofs ();
	// float dg = vr_at_kind == VR_ATT_DAGGER;
	dg = G->vr_at_kind == G->VR_ATT_DAGGER_;
	// if(dg ? !VR_AT_OffHolds(p) : c == world)
	if (dg != 0.0f)
	{
		ternary = QI (!qc::VR_AT_OffHolds (Ent (p)));
	}
	else
	{
		ternary = QI (c == G->world.ofs ());
	}
	if (ternary)
	{
		// return FALSE;
		return 0.0f;
	}
	// if(vr_at_n == 0 || floor((time - vr_at_t0) * 72 + 0.5) >= vr_at_n * VR_AT_SNAP_FRAMES)
	t0 = G->vr_at_n == 0.0f;
	if (!QI (t0))
	{
		t2 = qbi::floor (((G->time - G->vr_at_t0) * 72.0f) + 0.5f) >= (G->vr_at_n * G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	}
	if (t0 || t2)
	{
		// vector at = VR_Attach_HandPoint(p, cVR_MainHand, vr_at_kind, dg ? 2 : 1);
		if (dg != 0.0f)
		{
			ternary_77506 = 2.0f;
		}
		else
		{
			ternary_77506 = 1.0f;
		}
		at = qc::VR_Attach_HandPoint (Ent (p), G->TRUE_, G->vr_at_kind, ternary_77506);
		// vector src = dg ? VR_Attach_MuzzleOf(p, cVR_OffHand) : c.origin;
		if (dg != 0.0f)
		{
			v0 = qc::VR_Attach_MuzzleOf (Ent (p), G->cVR_OffHand);
			ternary_77510 = v0;
		}
		else
		{
			ternary_77510 = E (c)->origin;
		}
		src = ternary_77510;
		// vector want = VR_Attach_Way(p, cVR_MainHand, vr_at_kind);
		want = qc::VR_Attach_Way (Ent (p), G->TRUE_, G->vr_at_kind);
		// vector ca = c.angles;
		ca = E (c)->angles;
		// ca_x = -ca_x;
		ca.x = 0.0f - ca.x;
		// makevectors(ca);
		bi::makevectors (ca);
		// vector bf = dg ? normalize(src - VRGetEntHandPos(p, cVR_OffHand)) : v_forward;
		if (dg != 0.0f)
		{
			v3 = qbi::normalize (src - ((E (p)->handpos * 0.0f) + (E (p)->offhandpos * 1.0f)));
			ternary_77522 = v3;
		}
		else
		{
			ternary_77522 = G->v_forward;
		}
		bf = ternary_77522;
		// vector k = VR_Cross(bf, want);
		k = qc::VR_Cross (bf, want);
		// if(vlen(k) < 0.01)
		t0 = qbi::vlen (k) < 0.00999999978f;
		if (QI (t0))
		{
			// k = VR_Cross(bf, '0 0 1');
			k = qc::VR_Cross (bf, glm::vec3 (0.0f, 0.0f, 1.0f));
		}
		// k = normalize(k);
		k = qbi::normalize (k);
		// float cosA = max(-1, min(1, bf * want));
		cosA = qbi::max_ (-1.0f, qbi::min_ (1.0f, qdot (bf, want)));
		// float sinA = sqrt(max(0, 1 - cosA * cosA));
		sinA = qbi::sqrt (qbi::max_ (0.0f, 1.0f - (cosA * cosA)));
		// makevectors(VRGetEntHandRot(p, cVR_OffHand));
		bi::makevectors ((E (p)->handrot * 0.0f) + (E (p)->offhandrot * 1.0f));
		// vector a0 = vr_at_n == 0 ? v_forward : vr_at_aim;
		if (G->vr_at_n == 0.0f)
		{
			ternary_77533 = G->v_forward;
		}
		else
		{
			ternary_77533 = G->vr_at_aim;
		}
		a0 = ternary_77533;
		// vr_at_aim = normalize(a0 * cosA + VR_Cross(k, a0) * sinA + k * ((k * a0) * (1 - cosA)));
		v6 = a0 * cosA;
		v7 = qc::VR_Cross (k, a0) * sinA;
		v6 = v6 + v7;
		G->vr_at_aim = qbi::normalize (v6 + (k * (qdot (k, a0) * (1.0f - cosA))));
		// localcmd(sprintf("vr_mock_hand_aim off %v\nvr_mock_hand_to off by %v\n", VRGetEntHandPos(p, cVR_OffHand) + vr_at_aim * 8000,
		v10 = (E (p)->handpos * 0.0f) + (E (p)->offhandpos * 1.0f);
		v9 = v10 + (G->vr_at_aim * 8000.0f);
		// at - src));
		bi::localcmd (bi::sprintf (qstr::vr_mock_hand_aim_off_v, v9, at - src));
		// if(cvar_hget(cvarh_developer) && !(vr_at_n & 7))
		t0 = qbi::cvar_hget (G->cvarh_developer);
		t2 = t0 != 0.0f;
		if (QI (t2))
		{
			t2 = !(float)((int)G->vr_at_n & (int)7.0f);
		}
		if (t0 && t2)
		{
			// dprint(sprintf("attach: snap nudge %g: attachment %v, target %v (%.1f off, %.2f along); ", vr_at_n, src, at, vlen(at - src), bf * want));
			F (OFS_RETURN) = qbi::vlen (at - src);
			bi::dprint (
			    bi::sprintf (qstr::attach_snap_nudge_g_attachment_v, G->vr_at_n, src, at, F (OFS_RETURN), qdot (bf, want)));
			// dprint(sprintf("its angles %v, gun hand %v, off hand %v\n", c.angles, VRGetEntHandRot(p, cVR_MainHand), VRGetEntHandRot(p, cVR_OffHand)));
			v15 = (E (p)->handrot * 1.0f) + (E (p)->offhandrot * 0.0f);
			bi::dprint (bi::sprintf (qstr::its_angles_v_gun_hand_v,
			                         E (c)->angles,
			                         v15,
			                         (E (p)->handrot * 0.0f) + (E (p)->offhandrot * 1.0f)));
		}
		// vr_at_n = vr_at_n + 1;
		G->vr_at_n = G->vr_at_n + 1.0f;
	}
	// return FALSE;
	return 0.0f;
}

// vr_attach_test.qc:204
void VR_AT_TipCheck (Ent self, Str xWhat)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT_TipCheck);
	float on, ternary, t0, t1;
	glm::vec3 drawn, server, v6, v7;
	// float on = cvar_hget(cvarh_vr_attach_probe_drawn);
	on = qbi::cvar_hget (G->cvarh_vr_attach_probe_drawn);
	// vector drawn = [cvar_hget(cvarh_vr_attach_probe_x), cvar_hget(cvarh_vr_attach_probe_y), cvar_hget(cvarh_vr_attach_probe_z)];
	t0 = qbi::cvar_hget (G->cvarh_vr_attach_probe_x);
	t1 = qbi::cvar_hget (G->cvarh_vr_attach_probe_y);
	F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_attach_probe_z);
	v6.x = t0;
	v6.y = t1;
	v6.z = F (OFS_RETURN);
	drawn = v6;
	// vector server = VR_Attach_TipOf(self, cVR_MainHand);
	server = qc::VR_Attach_TipOf (self, G->TRUE_);
	// if(cvar_hget(cvarh_developer))
	t0 = qbi::cvar_hget (G->cvarh_developer) != 0.0f;
	if (QI (t0))
	{
		// VR_Attach_HandPoint(self, cVR_MainHand, vr_at_kind, 1), self.muzzlepos, VRGetEntHandPos(self, cVR_MainHand),
		v6 = qc::VR_Attach_HandPoint (self, G->TRUE_, G->vr_at_kind, 1.0f);
		v7 = (self->handpos * 1.0f) + (self->offhandpos * 0.0f);
		// VRGetEntHandRot(self, cVR_MainHand)));
		bi::dprint (bi::sprintf (qstr::attach_tip_drawn_v_server_v,
		                         drawn,
		                         server,
		                         v6,
		                         self->muzzlepos,
		                         v7,
		                         (self->handrot * 1.0f) + (self->offhandrot * 0.0f)));
	}
	// VR_Test_Check(on && vlen(drawn - server) <= VR_AT_TIP_OFF, sprintf("%s: the drawn bayonet's tip where the server's is (%.2f units off)",
	t0 = on != 0.0f;
	if (QI (t0))
	{
		t0 = qbi::vlen (drawn - server) <= G->VR_MELEE_GUN_LAND_;
	}
	t0 = on && t0;
	// xWhat, on ? vlen(drawn - server) : -1));
	if (on != 0.0f)
	{
		t1 = qbi::vlen (drawn - server);
		ternary = t1;
	}
	else
	{
		ternary = -1.0f;
	}
	bi::sprintf (qstr::s_the_drawn_bayonet_s_tip, xWhat, ternary);
	qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
	// };
}

// vr_attach_test.qc:220
Ent VR_AT_Lying (Ent r)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT_Lying);
	int e;
	// for(entity e = find(world, classname, "thrown_weapon"); e; e = find(e, classname, "thrown_weapon"))
	e = bi::find (G->world, fld::classname, qstr::thrown_weapon).ofs ();
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		// if(e.weaponinst == r)
		if (E (e)->weaponinst == r)
		{
			// return e;
			return Ent (e);
		}
		// }
		e = bi::find (Ent (e), fld::classname, qstr::thrown_weapon).ofs ();
	}
	// return world;
	return G->world;
}

// vr_attach_test.qc:232
void VR_AT_Begin (float xAsk)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT_Begin);
	float ternary, ternary_77501, few, ternary_77503, t0;
	// vr_at_guns = (xAsk == 97 || xAsk == 89) ? 2 : (xAsk == 96); // (97 embedfire2's embedrate: the guns of 96 and the shotguns fired stuck)
	if ((xAsk == 97.0f) || (xAsk == 89.0f))
	{
		ternary = 2.0f;
	}
	else
	{
		ternary = xAsk == 96.0f;
	}
	G->vr_at_guns = ternary;
	// vr_aer_settle = xAsk == 89; // (89 embedbay's embedsettle: the shotguns, the nailgun and the thunderbolt let go of as they fire)
	G->vr_aer_settle = xAsk == 89.0f;
	// vr_atg_i = 0;
	G->vr_atg_i = 0.0f;
	// vr_aer_to = vr_aer_settle ? 4 : VR_AER_COUNT;
	if (G->vr_aer_settle != 0.0f)
	{
		ternary_77501 = 4.0f;
	}
	else
	{
		ternary_77501 = G->IID_WETSUIT_;
	}
	G->vr_aer_to = ternary_77501;
	// float few = cvar_hget(cvarh_scratch1);
	few = qbi::cvar_hget (G->cvarh_scratch1);
	// if(xAsk == 97 && few > 0)
	if ((xAsk == 97.0f) && (few > 0.0f))
	{
		// vr_aer_to = floor(few / 1000);
		G->vr_aer_to = qbi::floor (few / 1000.0f);
		// vr_atg_i = few - 1000 * vr_aer_to;
		G->vr_atg_i = few - (1000.0f * G->vr_aer_to);
		// vr_aer_to = vr_aer_to + 1;
		G->vr_aer_to = G->vr_aer_to + 1.0f;
	}
	// vr_at_flat = (xAsk == 80 || xAsk == 85 || xAsk == 86 || xAsk == 87 || xAsk == 96 || xAsk == 97 || xAsk == 89);
	t0 = (xAsk == 80.0f) || (xAsk == 85.0f);
	t0 = t0 || (xAsk == 86.0f);
	t0 = t0 || (xAsk == 87.0f);
	t0 = t0 || (xAsk == 96.0f);
	t0 = t0 || (xAsk == 97.0f);
	G->vr_at_flat = t0 || (xAsk == 89.0f);
	// vr_at_anim = (xAsk == 86 || xAsk == 87);
	G->vr_at_anim = (xAsk == 86.0f) || (xAsk == 87.0f);
	// vr_at_kind = (xAsk == 84 || xAsk == 85 || xAsk == 87) ? VR_ATT_DAGGER : VR_ATT_BAYONET;
	t0 = (xAsk == 84.0f) || (xAsk == 85.0f);
	if (t0 || (xAsk == 87.0f))
	{
		ternary_77503 = G->VR_ATT_DAGGER_;
	}
	else
	{
		ternary_77503 = G->TRUE_;
	}
	G->vr_at_kind = ternary_77503;
	// cvar_set("vr_attach_daggers", "1");
	bi::cvar_set (qstr::vr_attach_daggers, qstr::n1);
	// VR_Test_BeginFlags(VR_AT_Name(), VR_TEST_LOUD);
	F (OFS_PARM0) = qc::VR_AT_Name ().bits ();
	F (OFS_PARM1) = G->TRUE_;
	QCPP_CALL (310730, 2, qct::VR_Test_BeginFlags);
	// vr_pe_saved_kd = cvar_hget(cvarh_vr_knockdown);
	G->vr_pe_saved_kd = qbi::cvar_hget (G->cvarh_vr_knockdown);
	// vr_pe_saved_stag = cvar_hget(cvarh_vr_hit_stagger);
	G->vr_pe_saved_stag = qbi::cvar_hget (G->cvarh_vr_hit_stagger);
	// vr_pe_saved_push = cvar_hget(cvarh_vr_melee_push);
	G->vr_pe_saved_push = qbi::cvar_hget (G->cvarh_vr_melee_push);
	// cvar_set("vr_knockdown", "0");
	bi::cvar_set (qstr::vr_knockdown, qstr::n0);
	// cvar_set("vr_hit_stagger", "0");
	bi::cvar_set (qstr::vr_hit_stagger, qstr::n0);
	// cvar_set("vr_melee_push", "0");
	bi::cvar_set (qstr::vr_melee_push, qstr::n0);
	// cvar_set("vr_embed", "1");
	bi::cvar_set (qstr::vr_embed, qstr::n1);
	// cvar_set("vr_embed_fire", "1");
	bi::cvar_set (qstr::vr_embed_fire, qstr::n1);
	// if(!vr_at_flat)
	if (!QI (G->vr_at_flat))
	{
		// localcmd("vr_mock_hand_to_absolute 1\n");
		bi::localcmd (qstr::vr_mock_hand_to_absolute_1);
		// cvar_set("vr_attach_probe", "1");
		bi::cvar_set (qstr::vr_attach_probe, qstr::n1);
	}
	// vr_eh_home = VR_Player().origin;
	G->vr_eh_home = E (bi::find (G->world, fld::classname, qstr::player).ofs ())->origin;
	// vr_et_on = xAsk;
	G->vr_et_on = xAsk;
	// vr_et_case = 0;
	G->vr_et_case = 0.0f;
	// VR_ET_To(0);
	qc::VR_ET_To (0.0f);
	// VR_AT_To(0);
	qc::VR_AT_To (0.0f);
	// };
}

// vr_attach_test.qc:274
void VR_AT_ShotCheck (Str xWhat)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT_ShotCheck);
	float shots, hurt, ternary, t0;
	// float shots = vr_pfire_shots - vr_at_count;
	shots = G->vr_pfire_shots - G->vr_at_count;
	// float hurt = vr_et_m != world ? vr_at_health - vr_et_m.health : 0;
	if (G->vr_et_m != G->world)
	{
		ternary = G->vr_at_health - E (G->vr_et_m)->health;
	}
	else
	{
		ternary = 0.0f;
	}
	hurt = ternary;
	// VR_Test_Check(shots >= 1 && hurt > 0, sprintf("%s: fired where it is stuck (shots from the prop %g, the grunt hurt %g)", xWhat, shots, hurt));
	t0 = (shots >= 1.0f) && (hurt > 0.0f);
	bi::sprintf (qstr::s_fired_where_it_is_stuck, xWhat, shots, hurt);
	qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
	// };
}

// vr_attach_test.qc:284
void VR_AT_HudCheck (Ent self, Str xWhat)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT_HudCheck);
	float t1 = F (77504); // (read before written on a path: the VM's slot)
	float t5 = F (85481); // (read before written on a path: the VM's slot)
	float aid, main_, t0;
	int p;
	// entity p = self;
	p = self.ofs ();
	// float aid = WeaponIdToAmmoId(vr_at_wid, 0);
	aid = qc::WeaponIdToAmmoId (G->vr_at_wid, 0.0f);
	// float main = floor(p.vr_pfire_hud / 256);
	main_ = qbi::floor (E (p)->vr_pfire_hud / 256.0f);
	// VR_Test_Check(main == vr_at_wid && p.currentammo == aid && p.ammocounter == VR_AmmoUtil_GetAmmoCountByAmmoId(p, aid) &&
	t0 = main_ == G->vr_at_wid;
	if (QI (t0))
	{
		t1 = E (p)->currentammo == aid;
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		t1 = E (p)->ammocounter;
		t1 = t1 == qc::VR_AmmoUtil_GetAmmoCountByAmmoId (Ent (p), aid);
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		// p.ammocounter > 0 && p.weaponclipsize == VR_ClipSizeOf(vr_at_wid, vr_at_rec) && VRIsHandWeaponless(p, cVR_MainHand),
		t1 = E (p)->ammocounter > 0.0f;
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		t1 = E (p)->weaponclipsize;
		t1 = t1 == qc::VR_ClipSizeOf (self, G->vr_at_wid, G->vr_at_rec);
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		t1 = E (p)->weapon;
		t5 = (t1 + (E (p)->weapon2 * 0.0f)) == 0.0f;
	}
	t0 = t0 && t5;
	// p.currentammo, p.ammocounter, p.weaponclipsize, vr_at_rec.wi_clip));
	bi::sprintf (qstr::s_stuck_the_hud_shows_its,
	             xWhat,
	             main_,
	             E (p)->currentammo,
	             E (p)->ammocounter,
	             E (p)->weaponclipsize,
	             E (G->vr_at_rec)->wi_clip);
	qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
	// bprint(sprintf("%s: hud probe: weapon %g clip %g\n", VR_AT_Name(), vr_at_wid, vr_at_rec.wi_clip));
	I (OFS_RETURN) = qc::VR_AT_Name ().id ();
	bi::bprint (bi::sprintf (qstr::s_hud_probe_weapon_g_clip, F (OFS_RETURN), G->vr_at_wid, E (G->vr_at_rec)->wi_clip));
	// localcmd("vr_flathud_report\n");
	bi::localcmd (qstr::vr_flathud_report_nl);
	// };
}

// vr_attach_test.qc:298
void VR_AT_HeldProbe (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT_HeldProbe);
	float t1;
	int c, ternary;
	// entity c = VR_Carry_Held(self, cVR_OffHand);
	c = qc::VR_Carry_Held (self, G->cVR_OffHand).ofs ();
	// bprint(sprintf("%s: held probe: the off hand carries %s\n", VR_AT_Name(), c != world ? c.classname : "nothing"));
	t1 = qc::VR_AT_Name ().bits ();
	if (c != G->world.ofs ())
	{
		ternary = E (c)->classname.id ();
	}
	else
	{
		ternary = qstr::nothing.id ();
	}
	bi::bprint (bi::sprintf (qstr::s_held_probe_the_off_hand, t1, ternary));
	// localcmd("vr_held_report\n");
	bi::localcmd (qstr::vr_held_report_nl);
	// };
}

// vr_attach_test.qc:305
void VR_AT_Trigger (float xOn)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT_Trigger);
	int ternary;
	// if(vr_at_flat)
	if (G->vr_at_flat != 0.0f)
	{
		// localcmd(xOn ? "+attack\n" : "-attack\n");
		if (xOn != 0.0f)
		{
			ternary = qstr::attack_nl.id ();
		}
		else
		{
			ternary = qstr::attack_nl_2.id ();
		}
		bi::localcmd (Str (ternary));
		// };
		return;
	}
	// localcmd(sprintf("vr_mock_button main trigger %g\n", xOn));
	bi::localcmd (bi::sprintf (qstr::vr_mock_button_main_trigger_g, xOn));
	// };
}

// vr_attach_test.qc:317
void VR_AT_HoldGrunt ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT_HoldGrunt);
	float t0, t1;
	glm::vec3 v0;
	// if((vr_at_s == 22 || vr_at_s == 23) && vr_et_m != world)
	t0 = (G->vr_at_s == 22.0f) || (G->vr_at_s == 23.0f);
	t1 = G->vr_et_m != G->world;
	if (t0 && t1)
	{
		// vr_at_push = max(vr_at_push, vlen([vr_et_m.velocity_x, vr_et_m.velocity_y, 0]));
		t1 = E (G->vr_et_m)->velocity.y;
		v0.x = E (G->vr_et_m)->velocity.x;
		v0.y = t1;
		v0.z = 0.0f;
		G->vr_at_push = qbi::max_ (G->vr_at_push, qbi::vlen (v0));
	}
	// VR_PE_HoldStill();
	qc::VR_PE_HoldStill ();
	// if(vr_et_m != world && vr_et_m.health > 0 && vr_et_m.health < 1000) // (low: a spawned grunt may stand at 4000, and a hit reads against it)
	t0 = G->vr_et_m != G->world;
	if (QI (t0))
	{
		t1 = E (G->vr_et_m)->health > 0.0f;
	}
	if ((t0 && t1) && E (G->vr_et_m)->health < 1000.0f)
	{
		// vr_et_m.health = VR_AT_HEALTH;
		G->vr_et_m.set (&qfields::health, G->VR_EF_HEALTH_);
	}
	// };
}

// vr_attach_test.qc:332
void VR_AT_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT_Frame);
	float t10 = F (77566); // (read before written on a path: the VM's slot)
	float t13 = F (77569); // (read before written on a path: the VM's slot)
	float t14 = F (77570); // (read before written on a path: the VM's slot)
	float t18 = F (77589); // (read before written on a path: the VM's slot)
	float t34 = F (85533); // (read before written on a path: the VM's slot)
	float u, h, hs, ternary_77506, ternary_77508, thrownStuck, ternary_77518, ternary_77519, hurt, ternary_77523,
	    ternary_77524, ternary_77526, margin, ternary_77530, ternary_77531, ssgOpen, ternary_77534, left, t0, t1, t4,
	    t7, t8, t9, t19;
	int p, hr, dr, ternary_77509, thrownWhat, what, ternary_77521, ternary_77525, sw, ternary_77528, rd, what_77538,
	    ternary_77539;
	glm::vec3 top, go, to, v0, v4, v7, v8, v10, v11;
	// entity p = self;
	p = G->self.ofs ();
	// float u = time - vr_at_t0;
	u = G->time - G->vr_at_t0;
	// float h = cVR_MainHand;
	h = G->TRUE_;
	// if(u > VR_ET_GIVEUP && vr_at_s != 99)
	if ((u > G->MOVETYPE_BOUNCE_) && (G->vr_at_s != 99.0f))
	{
		// VR_Test_Check(FALSE, sprintf("timed out: state %g/%g", vr_at_s, vr_et_s));
		bi::sprintf (qstr::timed_out_state_g_g, G->vr_at_s, G->vr_et_s);
		qc::VR_Test_Check (G->cVR_OffHand, Str (QI (F (OFS_RETURN))));
		// VR_AT_To(99);
		qc::VR_AT_To (99.0f);
	}
	// VR_AT_HoldGrunt();
	qc::VR_AT_HoldGrunt ();
	// if(vr_at_s == 0)
	if (G->vr_at_s == 0.0f)
	{
		// setorigin(p, vr_eh_home);
		bi::setorigin (Ent (p), G->vr_eh_home);
		// VRSetHandEmpty(p, cVR_OffHand);
		qc::VRSetHandEmpty (Ent (p), G->cVR_OffHand);
		// VRSetHandEmpty(p, cVR_MainHand);
		qc::VRSetHandEmpty (Ent (p), G->TRUE_);
		// localcmd("+grabmain\n+graboff\n");
		bi::localcmd (qstr::grabmain_nl_graboff_nl);
		// VR_AT_To(1);
		qc::VR_AT_To (1.0f);
		// };
		return;
	}
	// else if(vr_at_s == 1 && u > 0.1 && VR_HandGrabUtil_IsHandGrabbing(p, h) && VR_HandGrabUtil_IsHandGrabbing(p, cVR_OffHand))
	t0 = (G->vr_at_s == 1.0f) && (u > 0.100000001f);
	if (QI (t0))
	{
		t10 = !(!(float)((int)E (p)->vrbits0 & (int)G->VR_ATT_DAGGER_));
		t13 = ((!(!(float)((int)E (p)->vrbits0 & (int)G->FL_CLIENT_))) * (h != G->cVR_OffHand)) +
		      (t10 * (h == G->cVR_OffHand));
	}
	t0 = t0 && t13;
	if (QI (t0))
	{
		t9 = !(!(float)((int)E (p)->vrbits0 & (int)G->VR_ATT_DAGGER_));
		t10 = ((!(!(float)((int)E (p)->vrbits0 & (int)G->FL_CLIENT_))) * 0.0f) + t9;
	}
	if (t0 && t10)
	{
		// VR_AT_Give(WID_SHOTGUN, FALSE);
		qc::VR_AT_Give (game::self (), 4.0f, G->cVR_OffHand);
		// VR_AT_Attachment(cVR_OffHand);
		qc::VR_AT_Attachment (G->cVR_OffHand);
		// vr_at_count = vr_att_attached;
		G->vr_at_count = G->vr_att_attached;
		// vr_at_after = 3;
		G->vr_at_after = 3.0f;
		// VR_AT_To(2);
		qc::VR_AT_To (2.0f);
		// };
		return;
	}
	// else if(vr_at_s == 2 && u > 0.15 && VR_AT_Snap())
	t1 = u > 0.150000006f;
	t0 = (G->vr_at_s == 2.0f) && t1;
	if (QI (t0))
	{
		F (OFS_RETURN) = qc::VR_AT_Snap (game::self ());
	}
	if (t0 && F (OFS_RETURN))
	{
		// VR_Test_Check(vr_at_rec.wi_attach == vr_at_kind && VR_AT_OffEmpty(p) && vr_att_attached == vr_at_count + 1,
		t0 = (E (G->vr_at_rec)->wi_attach == G->vr_at_kind && qc::VR_AT_OffEmpty (Ent (p))) &&
		     G->vr_att_attached == (G->vr_at_count + 1.0f);
		// sprintf("brought to the shotgun's mount, the bayonet snaps on (attach %g, after %g nudges)", vr_at_rec.wi_attach, vr_at_n));
		bi::sprintf (qstr::brought_to_the_shotgun_s_mount, E (G->vr_at_rec)->wi_attach, G->vr_at_n);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// VR_AT_To(vr_at_after);
		qc::VR_AT_To (G->vr_at_after);
		// };
		return;
	}
	// else if(vr_at_s == 2 && vr_at_n > VR_AT_SNAP_TRIES)
	if ((G->vr_at_s == 2.0f) && (G->vr_at_n > G->IID_ANTIGRAV_))
	{
		// VR_Test_Check(FALSE, sprintf("the attachment never snapped on (%.1f units off the mount)", VR_AT_SnapGap(p)));
		F (OFS_RETURN) = qc::VR_AT_SnapGap (Ent (p));
		bi::sprintf (qstr::the_attachment_never_snapped_on_1f, F (OFS_RETURN));
		qc::VR_Test_Check (G->cVR_OffHand, Str (QI (F (OFS_RETURN))));
		// VR_AT_To(99);
		qc::VR_AT_To (99.0f);
		// };
		return;
	}
	// Extra pull probes for test 79. 1 reaches for the tip with the left hand, 2 pulls with the right.
	const float probe = qbi::cvar_hget (G->cvarh_scratch1);
	const bool right = probe == 2.0f && G->vr_at_kind != G->VR_ATT_DAGGER_;
	if ((G->vr_at_s == 3.0f) && (u > 0.200000003f))
	{
		// VR_AT_TipCheck("the shotgun in the hand");
		qc::VR_AT_TipCheck (game::self (), qstr::the_shotgun_in_the_hand);
		if (right)
		{
			qc::VRSwitchWeaponHands (Ent (p), h);
			Cbuf_AddText ("-grabmain\nvr_mock_hand_aim off off\nvr_mock_hand off -0.15 1.2 -0.45 70 0 0\n");
		}
		else
			bi::localcmd (qstr::graboff_nl_vr_mock_hand_aim);
		// VR_AT_To(4);
		qc::VR_AT_To (4.0f);
		// };
		return;
	}
	// else if(vr_at_s == 4 && u > 0.1)
	if ((G->vr_at_s == 4.0f) && (u > 0.100000001f))
	{
		// Also try the blade's tip, beyond the default pull radius from the mount.
		const float point = probe == 1.0f ? 2.0f : 1.0f;
		const glm::vec3 at = qc::VR_Attach_HandPoint (Ent (p), right ? G->cVR_OffHand : h, G->vr_at_kind, point);
		bi::localcmd (bi::sprintf (right ? qstr::vr_mock_hand_to_main_v : qstr::vr_mock_hand_to_off_v, at));
		// VR_AT_To(5);
		qc::VR_AT_To (5.0f);
		// };
		return;
	}
	// else if(vr_at_s == 5 && u > 0.15)
	t1 = u > 0.150000006f;
	if ((G->vr_at_s == 5.0f) && t1)
	{
		// bprint("attach: the pull begins\n");
		bi::bprint (qstr::attach_the_pull_begins_nl);
		// vr_at_count = vr_att_detached;
		G->vr_at_count = G->vr_att_detached;
		// Send the grip through the controller dispatcher. A typed +graboff bypasses recording shortcuts.
		const bool needButton = Cvar_VariableValue ("vr_attach_pull_button") != 0.0f;
		const bool buttonFirst = needButton && G->vr_at_kind == G->VR_ATT_DAGGER_;
		Cbuf_AddText (right         ? "vr_mock_button main grip 1\n"
		              : buttonFirst ? "vr_mock_button off secondary 1\n"
		                            : "vr_mock_button off grip 1\n");
		qc::VR_AT_To (needButton ? 60.0f : 6.0f);
		return;
	}
	// else if(vr_at_s == 60 && (vr_att_detached > vr_at_count || u > 0.3))
	t0 = G->vr_at_s == 60.0f;
	if (QI (t0))
	{
		t1 = (G->vr_att_detached > G->vr_at_count) || (u > 0.300000012f);
	}
	if (t0 && t1)
	{
		// VR_Test_Check(vr_at_rec.wi_attach == vr_at_kind && vr_att_detached == vr_at_count,
		t0 = (E (G->vr_at_rec)->wi_attach == G->vr_at_kind) && (G->vr_att_detached == G->vr_at_count);
		// sprintf("one button alone at the mount leaves the attachment on (attach %g)", vr_at_rec.wi_attach));
		bi::sprintf (qstr::one_button_at_mount, E (G->vr_at_rec)->wi_attach);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		Cbuf_AddText (right                                ? "vr_mock_button main secondary 1\n"
		              : G->vr_at_kind == G->VR_ATT_DAGGER_ ? "vr_mock_button off grip 1\n"
		                                                   : "vr_mock_button off secondary 1\n");
		// VR_AT_To(6);
		qc::VR_AT_To (6.0f);
		// };
		return;
	}
	// else if(vr_at_s == 6 && (vr_att_detached > vr_at_count || u > 0.5))
	t0 = G->vr_at_s == 6.0f;
	if (QI (t0))
	{
		t1 = (G->vr_att_detached > G->vr_at_count) || (u > 0.5f);
	}
	if (t0 && t1)
	{
		const Ent held = qc::VR_Carry_Held (Ent (p), right ? h : G->cVR_OffHand);
		const bool pulled = right ? held != G->world && QCPP_SEQ (E (held)->classname, qstr::vr_bayonet)
		                          : qc::VR_AT_OffHolds (Ent (p)) != 0.0f;
		const bool ok = pulled && E (G->vr_at_rec)->wi_attach == 0.0f && G->vr_att_detached == G->vr_at_count + 1.0f;
		if (Cvar_VariableValue ("vr_attach_pull_button") == 0.0f)
			qc::VR_Test_Check (ok, Str::engine ("grip alone pulls the blade into the empty hand"));
		else
		{
			bi::sprintf (qstr::grip_and_secondary_at_mount,
			             E (G->vr_at_rec)->wi_attach,
			             held == G->world ? qstr::nothing.id () : E (held)->classname.id (),
			             right ? E (p)->weapon : E (p)->weapon2);
			qc::VR_Test_Check (ok, Str (QI (F (OFS_RETURN))));
		}
		if (right)
			Cbuf_AddText ("vr_mock_button main secondary 0\nvr_mock_button main grip 0\n");
		else
			bi::localcmd (qstr::vr_mock_button_off_secondary_0_2);
		qc::VR_AT_To (right ? 99.0f : 7.0f);
		return;
	}
	// else if(vr_at_s == 7 && u > 0.3)
	if ((G->vr_at_s == 7.0f) && (u > 0.300000012f))
	{
		// bprint("attach: the pull ends\n");
		bi::bprint (qstr::attach_the_pull_ends_nl);
		// VR_AT_HeldProbe();
		qc::VR_AT_HeldProbe (game::self ());
		// VR_Test_Check(vr_at_rec.wi_attach == 0, "held at the mount just after the pull, it doesn't snap straight back on");
		qc::VR_Test_Check (float (E (G->vr_at_rec)->wi_attach == 0.0f), qstr::held_at_the_mount_just_after);
		// localcmd("vr_mock_hand_to off by 0 0 -16\n"); // (taken away from the mount first: then it may go on again)
		bi::localcmd (qstr::vr_mock_hand_to_off_by);
		// VR_AT_To(70);
		qc::VR_AT_To (70.0f);
		// };
		return;
	}
	// else if(vr_at_s == 70 && u > 0.3)
	if ((G->vr_at_s == 70.0f) && (u > 0.300000012f))
	{
		// vr_at_count = vr_att_attached;
		G->vr_at_count = G->vr_att_attached;
		// vr_at_after = 8;
		G->vr_at_after = 8.0f;
		// VR_AT_To(2); // (on again)
		qc::VR_AT_To (2.0f);
		// };
		return;
	}
	// else if(vr_at_s == 8 && u > 0.1)
	if ((G->vr_at_s == 8.0f) && (u > 0.100000001f))
	{
		// float hs = QVR_HS_RIGHT_HIP_HOLSTER;
		hs = G->QVR_HS_RIGHT_HIP_HOLSTER_;
		// setHolsterWeapon(hs, WID_FIST); // (empty: the map's start may have put a gun there)
		qc::setHolsterWeapon (game::self (), hs, 0.0f);
		// setHolsterWeaponModel(hs, WeaponIdToModel(WID_FIST, 0));
		I (OFS_RETURN) = qc::WeaponIdToModel (0.0f, 0.0f).id ();
		qc::setHolsterWeaponModel (game::self (), hs, Str (QI (F (OFS_RETURN))));
		// setHolsterWeaponFlags(hs, 0);
		qc::setHolsterWeaponFlags (game::self (), hs, 0.0f);
		// VRSetEntHolsterWeaponInst(p, hs, world);
		qc::VRSetEntHolsterWeaponInst (Ent (p), hs, G->world);
		// VRLetGoAtHolster(p, h, hs, WID_SHOTGUN, 0, TRUE);
		qc::VRLetGoAtHolster (game::self (), Ent (p), h, hs, 4.0f, 0.0f, G->TRUE_);
		// entity hr = VRGetEntHolsterWeaponInst(p, hs);
		hr = qc::VRGetEntHolsterWeaponInst (Ent (p), hs).ofs ();
		// VR_Test_Check(getHolsterWeapon(hs) == WID_SHOTGUN && hr == vr_at_rec && hr.wi_attach == vr_at_kind,
		t0 = qc::getHolsterWeapon (game::self (), hs) == 4.0f;
		t4 = hr == G->vr_at_rec.ofs ();
		t0 = t0 && t4;
		if (QI (t0))
		{
			t4 = E (hr)->wi_attach == G->vr_at_kind;
		}
		t0 = t0 && t4;
		// sprintf("holstered: the same record, the bayonet on it (attach %g)", hr != world ? hr.wi_attach : -1));
		if (hr != G->world.ofs ())
		{
			ternary_77506 = E (hr)->wi_attach;
		}
		else
		{
			ternary_77506 = -1.0f;
		}
		bi::sprintf (qstr::holstered_the_same_record_the_bayonet, ternary_77506);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// VRDrawHolsterWeapon(p, h, hs);
		qc::VRDrawHolsterWeapon (game::self (), Ent (p), h, hs);
		// entity dr = VRGetEntWeaponInst(p, h);
		dr = qc::VRGetEntWeaponInst (Ent (p), h).ofs ();
		// VR_Test_Check(VRGetEntWeapon(p, h) == WID_SHOTGUN && dr == vr_at_rec && dr.wi_attach == vr_at_kind,
		t7 = ((E (p)->weapon * (h != G->cVR_OffHand)) + (E (p)->weapon2 * (h == G->cVR_OffHand))) == 4.0f;
		t8 = dr == G->vr_at_rec.ofs ();
		t7 = (t7 && t8) && E (dr)->wi_attach == G->vr_at_kind;
		// sprintf("drawn again: the bayonet on it (attach %g)", dr != world ? dr.wi_attach : -1));
		t8 = dr != G->world.ofs ();
		if (QI (t8))
		{
			ternary_77508 = E (dr)->wi_attach;
		}
		else
		{
			ternary_77508 = -1.0f;
		}
		bi::sprintf (qstr::drawn_again_the_bayonet_on_it, ternary_77508);
		qc::VR_Test_Check (t7, Str (QI (F (OFS_RETURN))));
		// VRLetGoAtHolster(p, h, hs, WID_SHOTGUN, 0, TRUE);
		qc::VRLetGoAtHolster (game::self (), Ent (p), h, hs, 4.0f, 0.0f, G->TRUE_);
		// VR_FlatHolster_Drop(hs);
		qc::VR_FlatHolster_Drop (game::self (), hs);
		// vr_at_w = VR_AT_Lying(vr_at_rec);
		G->vr_at_w = qc::VR_AT_Lying (G->vr_at_rec);
		// VR_Test_Check(vr_at_w != world && vr_at_rec.wi_attach == vr_at_kind, sprintf("dropped: lying with its record, the bayonet on it (%s)",
		t7 = G->vr_at_w != G->world && E (G->vr_at_rec)->wi_attach == G->vr_at_kind;
		// vr_at_w != world ? "lying" : "not found"));
		if (G->vr_at_w != G->world)
		{
			ternary_77509 = qstr::lying.id ();
		}
		else
		{
			ternary_77509 = qstr::not_found.id ();
		}
		bi::sprintf (qstr::dropped_lying_with_its_record_the, ternary_77509);
		qc::VR_Test_Check (t7, Str (QI (F (OFS_RETURN))));
		// localcmd("-grabmain\n");
		bi::localcmd (qstr::grabmain_nl);
		// VR_AT_To(9);
		qc::VR_AT_To (9.0f);
		// };
		return;
	}
	// else if(vr_at_s == 9 && u > 1)
	t8 = u > 1.0f;
	if ((G->vr_at_s == 9.0f) && t8)
	{
		// vr_at_n = 0;
		G->vr_at_n = 0.0f;
		// VR_AT_To(10);
		qc::VR_AT_To (10.0f);
		// };
		return;
	}
	// else if(vr_at_s == 10)
	if (G->vr_at_s == 10.0f)
	{
		// vr_at_n = vr_at_n + 1;
		G->vr_at_n = G->vr_at_n + 1.0f;
		// if(vr_at_n % 3 == 1)
		t7 = qc::mod (G->vr_at_n, 3.0f) == 1.0f;
		if (QI (t7))
		{
			// (bugsweep2: the bayonet's gun rolls off too: dropped from 42 up it lay 50 units out, 29 from the mock's
			// shortest reach; the player steps up to it whatever its attachment, the mock's arm being short)
			if (G->vr_at_w != G->world) // (every try: a gun still rolling is followed)
			{
				// setorigin(p, [vr_at_w.origin_x, vr_at_w.origin_y - 30, p.origin_z]);
				v0.x = E (G->vr_at_w)->origin.x;
				v0.y = E (G->vr_at_w)->origin.y - 30.0f;
				v0.z = E (p)->origin.z;
				bi::setorigin (Ent (p), v0);
			}
			// if(vr_at_kind == VR_ATT_DAGGER && vr_at_w != world)
			if ((G->vr_at_kind == G->VR_ATT_DAGGER_) && (G->vr_at_w != G->world))
			{
				// vector top = (vr_at_w.absmin + vr_at_w.absmax) * 0.5;
				top = (E (G->vr_at_w)->absmin + E (G->vr_at_w)->absmax) * 0.5f;
				// top_z = vr_at_w.absmax_z + 1;
				top.z = E (G->vr_at_w)->absmax.z + 1.0f;
				// localcmd(sprintf("vr_mock_hand_to main %v\n", top));
				bi::localcmd (bi::sprintf (qstr::vr_mock_hand_to_main_v, top));
				// else
				// localcmd("vr_mock_hand_to main weaponpalm 0.5\n");
			}
			else
			{
				bi::localcmd (qstr::vr_mock_hand_to_main_weaponpalm);
				// if(vr_at_n >= 12)
			}
		}
		if (!(G->vr_at_n >= 12.0f))
		{
			return;
		}
		// localcmd("vr_test_handcontact 1 1\n+grabmain\n");
		bi::localcmd (qstr::vr_test_handcontact_1_1_nl);
		// VR_AT_To(11);
		qc::VR_AT_To (11.0f);
		// };
		return;
	}
	// else if(vr_at_s == 11 && VRGetEntWeaponInst(p, h) != vr_at_rec && u <= 1)
	t7 = G->vr_at_s == 11.0f;
	if (QI (t7))
	{
		I (OFS_RETURN) = qc::VRGetEntWeaponInst (Ent (p), h).ofs ();
		t8 = I (OFS_RETURN) != G->vr_at_rec.ofs ();
	}
	t7 = t7 && t8;
	t8 = u <= 1.0f;
	if (t7 && t8)
	{
		// vr_at_n = vr_at_n + 1; // (waiting for the press's take)
		G->vr_at_n = G->vr_at_n + 1.0f;
		// };
		return;
	}
	// else if(vr_at_s == 11)
	if (G->vr_at_s == 11.0f)
	{
		// if(vr_at_w != world && VRGetEntWeaponInst(p, h) != vr_at_rec)
		t7 = G->vr_at_w != G->world;
		if (QI (t7))
		{
			I (OFS_RETURN) = qc::VRGetEntWeaponInst (Ent (p), h).ofs ();
			t8 = I (OFS_RETURN) != G->vr_at_rec.ofs ();
		}
		if (t7 && t8)
		{
			// vr_at_w.absmin, vr_at_w.absmax, VRGetEntHandPos(p, h), vlen(VRGetEntHandPos(p, h) - vr_at_w.origin)));
			v4 = (E (p)->handpos * float (h != G->cVR_OffHand)) + (E (p)->offhandpos * float (h == G->cVR_OffHand));
			v8 = (E (p)->handpos * float (h != G->cVR_OffHand)) + (E (p)->offhandpos * float (h == G->cVR_OffHand));
			F (OFS_RETURN) = qbi::vlen (v8 - E (G->vr_at_w)->origin);
			bi::dprint (bi::sprintf (qstr::attach_pick_up_missed_gun_at,
			                         E (G->vr_at_w)->origin,
			                         E (G->vr_at_w)->angles,
			                         E (G->vr_at_w)->absmin,
			                         E (G->vr_at_w)->absmax,
			                         v4,
			                         F (OFS_RETURN)));
		}
		// VR_Test_Check(VRGetEntWeaponInst(p, h) == vr_at_rec && vr_at_rec.wi_attach == vr_at_kind,
		I (OFS_RETURN) = qc::VRGetEntWeaponInst (Ent (p), h).ofs ();
		t9 = I (OFS_RETURN) == G->vr_at_rec.ofs ();
		if (QI (t9))
		{
			t10 = E (G->vr_at_rec)->wi_attach == G->vr_at_kind;
		}
		t9 = t9 && t10;
		// sprintf("picked up by the hand: the same record, the bayonet on it (weapon %g)", VRGetEntWeapon(p, h)));
		bi::sprintf (qstr::picked_up_by_the_hand_the,
		             (E (p)->weapon * (h != G->cVR_OffHand)) + (E (p)->weapon2 * (h == G->cVR_OffHand)));
		qc::VR_Test_Check (t9, Str (QI (F (OFS_RETURN))));
		// localcmd("vr_test_handcontact 1 0\n");
		bi::localcmd (qstr::vr_test_handcontact_1_0_nl);
		// setorigin(p, vr_eh_home - '0 160 0');
		bi::setorigin (Ent (p), G->vr_eh_home - glm::vec3 (0.0f, 160.0f, 0.0f));
		// vr_et_m = VR_ET_Grunt(80);
		G->vr_et_m = qc::VR_ET_Grunt (80.0f);
		// makevectors('0 1 0' * p.v_viewangle_y);
		bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (p)->v_viewangle.y);
		// vector go = normalize(VR_ET_Chest(vr_et_m) - (p.origin + '0 0 16'));
		QSETV (OFS_RETURN, qc::VR_ET_Chest (G->vr_et_m));
		go = qbi::normalize (QV (OFS_RETURN) - (E (p)->origin + glm::vec3 (0.0f, 0.0f, 16.0f)));
		// VRSetHandEmpty(p, h);
		qc::VRSetHandEmpty (Ent (p), h);
		// vr_at_w = CreateThrownWeapon(p, WID_SHOTGUN, 0, vr_at_rec, p.origin + '0 0 16' + go * 24, vectoangles(go), go * 900, '0 0 0',
		v4 = (E (p)->origin + glm::vec3 (0.0f, 0.0f, 16.0f)) + (go * 24.0f);
		bi::vectoangles (go);
		v7 = go * 900.0f;
		// FALSE, TRUE, WeaponIdToThrowDamage(WID_SHOTGUN));
		v8 = QV (OFS_RETURN);
		F (OFS_RETURN) = qc::WeaponIdToThrowDamage (4.0f);
		F (54559) = G->cVR_OffHand;
		F (54562) = G->TRUE_;
		F (54605) = F (OFS_RETURN);
		G->vr_at_w = Ent (
		    QCALLI (qc::CreateThrownWeapon, p, 4.0f, 0.0f, G->vr_at_rec, v4, v8, v7, glm::vec3 (0.0f, 0.0f, 0.0f)));
		// VR_AT_To(12);
		qc::VR_AT_To (12.0f);
		// };
		return;
	}
	// else if(vr_at_s == 12 && (vr_at_w == world || vr_at_w.vr_stick_kind != 0 || u > 1.5))
	t9 = G->vr_at_s == 12.0f;
	if (QI (t9))
	{
		t14 = G->vr_at_w == G->world || E (G->vr_at_w)->vr_stick_kind != 0.0f;
		t14 = t14 || (u > 1.5f);
	}
	if (t9 && t14)
	{
		// float thrownStuck = vr_at_w != world && VR_AxeStick_IsStuck(vr_at_w) && vr_at_w.vr_stick_embed == AXESTICK_POINT &&
		t9 = G->vr_at_w != G->world && qc::VR_AxeStick_IsStuck (G->vr_at_w);
		if (QI (t9))
		{
			t14 = E (G->vr_at_w)->vr_stick_embed == G->TRUE_;
		}
		t9 = t9 && t14;
		if (QI (t9))
		{
			// vr_at_w.weaponinst == vr_at_rec && vr_at_rec.wi_attach == vr_at_kind;
			t14 = E (G->vr_at_w)->weaponinst == G->vr_at_rec;
		}
		t9 = t9 && t14;
		if (QI (t9))
		{
			t14 = E (G->vr_at_rec)->wi_attach == G->vr_at_kind;
		}
		thrownStuck = t9 && t14;
		// vr_at_w != world ? vr_at_w.vr_stick_kind : -1, vr_at_w != world ? vr_at_w.vr_stick_embed : -1);
		if (G->vr_at_w != G->world)
		{
			ternary_77518 = E (G->vr_at_w)->vr_stick_kind;
		}
		else
		{
			ternary_77518 = -1.0f;
		}
		if (G->vr_at_w != G->world)
		{
			ternary_77519 = E (G->vr_at_w)->vr_stick_embed;
		}
		else
		{
			ternary_77519 = -1.0f;
		}
		thrownWhat = bi::sprintf (qstr::thrown_point_first_stuck_by_the, ternary_77518, ternary_77519).id ();
		// VR_Test_Check(thrownStuck, thrownWhat); // (its Box3D body has the bayonet's hull: vr_box3d_mesh.cpp attachmentHull)
		qc::VR_Test_Check (thrownStuck, Str (thrownWhat));
		// if(vr_at_w != world)
		if (G->vr_at_w != G->world)
		{
			// remove(vr_at_w);
			bi::remove (G->vr_at_w);
		}
		// if(vr_et_m != world)
		if (G->vr_et_m != G->world)
		{
			// remove(vr_et_m);
			bi::remove (G->vr_et_m);
			// vr_et_m = world;
			G->vr_et_m = G->world;
		}
		// vr_at_wid = WID_SHOTGUN;
		G->vr_at_wid = 4.0f;
		// Stab one-handed once the support grip opens.
		Cbuf_AddText ("vr_mock_button off grip 0\n");
		// VR_ET_To(0);
		qc::VR_ET_To (0.0f);
		// (the dagger's mount: its tip reaches less far than the bayonet's; the grunt stands nearer for the stabs)
		if (G->vr_at_kind == G->VR_ATT_DAGGER_)
		{
			G->vr_eh_ahead = 40.0f;
		}
		// VR_AT_To(20);
		qc::VR_AT_To (20.0f);
		// };
		return;
	}
	// else if(vr_at_s == 20)
	if (G->vr_at_s == 20.0f)
	{
		// if(vr_et_s == 2 && VRGetEntWeapon(p, h) == vr_at_wid && VRGetEntWeaponInst(p, h).wi_attach == 0)
		t9 = G->vr_et_s == 2.0f;
		if (QI (t9))
		{
			t18 = ((E (p)->weapon * (h != G->cVR_OffHand)) + (E (p)->weapon2 * (h == G->cVR_OffHand))) == G->vr_at_wid;
		}
		t9 = t9 && t18;
		if (QI (t9))
		{
			t18 = E (qc::VRGetEntWeaponInst (Ent (p), h))->wi_attach;
			t18 = t18 == 0.0f;
		}
		if (t9 && t18)
		{
			// VR_AT_Give(vr_at_wid, TRUE); // (VR_EH_Blow's gun: its bayonet on before the aim lays its line)
			qc::VR_AT_Give (game::self (), G->vr_at_wid, G->TRUE_);
			// vr_et_m.health = VR_AT_HEALTH;
			G->vr_et_m.set (&qfields::health, G->VR_EF_HEALTH_);
			// vr_at_health = VR_AT_HEALTH;
			G->vr_at_health = G->VR_EF_HEALTH_;
		}
		// if(VR_EH_Blow(vr_at_wid, 5, 0, FALSE, time - vr_et_t0))
		t9 = qc::VR_EH_Blow (G->vr_at_wid, 5.0f, 0.0f, G->cVR_OffHand, G->time - G->vr_et_t0) != 0.0f;
		if (!QI (t9))
		{
			return;
		}
		// vr_at_w = VR_EH_Blade();
		G->vr_at_w = qc::VR_EH_Blade (game::self ());
		// string what = vr_at_wid == WID_SHOTGUN ? "the shotgun" : "the super shotgun";
		if (G->vr_at_wid == 4.0f)
		{
			ternary_77521 = qstr::the_shotgun.id ();
		}
		else
		{
			ternary_77521 = qstr::the_super_shotgun.id ();
		}
		what = ternary_77521;
		// float hurt = vr_et_m != world ? vr_at_health - vr_et_m.health : 0;
		if (G->vr_et_m != G->world)
		{
			ternary_77523 = G->vr_at_health - E (G->vr_et_m)->health;
		}
		else
		{
			ternary_77523 = 0.0f;
		}
		hurt = ternary_77523;
		// VR_Test_Check(vr_at_w != world && hurt > 0 && vr_at_w.vr_stick_embed == AXESTICK_POINT,
		t18 = hurt > 0.0f;
		t9 = ((G->vr_at_w != G->world) && t18) && E (G->vr_at_w)->vr_stick_embed == G->TRUE_;
		// vr_at_w != world ? vr_at_w.vr_stick_embed : -1));
		t18 = G->vr_at_w != G->world;
		if (QI (t18))
		{
			ternary_77524 = E (G->vr_at_w)->vr_stick_embed;
		}
		else
		{
			ternary_77524 = -1.0f;
		}
		bi::sprintf (qstr::s_stabbed_with_its_bayonet_the, what, hurt, ternary_77524);
		qc::VR_Test_Check (t9, Str (QI (F (OFS_RETURN))));
		// VR_Test_Check(vr_at_w != world && vr_at_w.weaponinst.wi_attach == vr_at_kind && VR_PropFire_Held(p, h) == vr_at_w,
		t9 = G->vr_at_w != G->world;
		if (QI (t9))
		{
			t18 = E (E (G->vr_at_w)->weaponinst)->wi_attach == G->vr_at_kind;
		}
		t9 = t9 && t18;
		if (QI (t9))
		{
			I (OFS_RETURN) = qc::VR_PropFire_Held (Ent (p), h).ofs ();
			t18 = I (OFS_RETURN) == G->vr_at_w.ofs ();
		}
		t9 = t9 && t18;
		// sprintf("%s stuck: the bayonet on it, its hand drives it", what));
		bi::sprintf (qstr::s_stuck_the_bayonet_on_it, what);
		qc::VR_Test_Check (t9, Str (QI (F (OFS_RETURN))));
		// if(vr_at_w == world)
		if (G->vr_at_w == G->world)
		{
			// VR_AT_To(29);
			qc::VR_AT_To (29.0f);
			// else
			return;
		}
		// VR_AT_To(21);
		qc::VR_AT_To (21.0f);
		// };
		return;
	}
	// else if(vr_at_s == 21 && u > 0.2)
	t18 = u > 0.200000003f;
	if ((G->vr_at_s == 21.0f) && t18)
	{
		// VR_AT_HudCheck(vr_at_wid == WID_SHOTGUN ? "the shotgun" : "the super shotgun");
		if (G->vr_at_wid == 4.0f)
		{
			ternary_77525 = qstr::the_shotgun.id ();
		}
		else
		{
			ternary_77525 = qstr::the_super_shotgun.id ();
		}
		qc::VR_AT_HudCheck (game::self (), Str (ternary_77525));
		// vr_at_count = vr_pfire_shots;
		G->vr_at_count = G->vr_pfire_shots;
		// vr_at_health = vr_et_m != world ? vr_et_m.health : 0;
		if (G->vr_et_m != G->world)
		{
			ternary_77526 = E (G->vr_et_m)->health;
		}
		else
		{
			ternary_77526 = 0.0f;
		}
		G->vr_at_health = ternary_77526;
		// vr_at_push = 0;
		G->vr_at_push = 0.0f;
		// VRSetAttackFinished(h, 0);
		qc::VRSetAttackFinished (game::self (), h, 0.0f);
		// VR_AT_Trigger(TRUE);
		qc::VR_AT_Trigger (G->TRUE_);
		// VR_AT_To(22);
		qc::VR_AT_To (22.0f);
		// };
		return;
	}
	// else if(vr_at_s == 22 && (vr_pfire_shots != vr_at_count || u > 0.5))
	t9 = G->vr_at_s == 22.0f;
	if (QI (t9))
	{
		t18 = (G->vr_pfire_shots != G->vr_at_count) || (u > 0.5f);
	}
	if (t9 && t18)
	{
		// VR_AT_Trigger(FALSE);
		qc::VR_AT_Trigger (G->cVR_OffHand);
		// VR_AT_To(23);
		qc::VR_AT_To (23.0f);
		// };
		return;
	}
	// else if(vr_at_s == 23 && u > 0.1)
	t18 = u > 0.100000001f;
	if ((G->vr_at_s == 23.0f) && t18)
	{
		// string sw = vr_at_wid == WID_SHOTGUN ? "the shotgun" : "the super shotgun";
		if (G->vr_at_wid == 4.0f)
		{
			ternary_77528 = qstr::the_shotgun.id ();
		}
		else
		{
			ternary_77528 = qstr::the_super_shotgun.id ();
		}
		sw = ternary_77528;
		// VR_AT_ShotCheck(sw);
		qc::VR_AT_ShotCheck (Str (sw));
		// VR_Test_Check(vr_at_push <= VR_AT_SHOT_PUSH, sprintf("%s stuck: its shot barely shoves the grunt it is in (%.0f u/s, at most %g)",
		t9 = G->vr_at_push <= G->VR_MELEE_TIPJUMP_;
		// sw, vr_at_push, VR_AT_SHOT_PUSH));
		bi::sprintf (qstr::s_stuck_its_shot_barely_shoves, sw, G->vr_at_push, G->VR_MELEE_TIPJUMP_);
		qc::VR_Test_Check (t9, Str (QI (F (OFS_RETURN))));
		// float margin = vr_at_w != world ? VR_Embed_FireMargin(vr_at_w) : -1;
		if (G->vr_at_w != G->world)
		{
			t9 = qc::VR_Embed_FireMargin (G->vr_at_w);
			ternary_77530 = t9;
		}
		else
		{
			ternary_77530 = -1.0f;
		}
		margin = ternary_77530;
		// VR_Test_Check(margin == max(0, cvar_hget(cvarh_vr_embed_fire_letgo)) && VR_PropFire_Held(p, h) == vr_at_w,
		t9 = margin == qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_embed_fire_letgo));
		if (QI (t9))
		{
			I (OFS_RETURN) = qc::VR_PropFire_Held (Ent (p), h).ofs ();
			t18 = I (OFS_RETURN) == G->vr_at_w.ofs ();
		}
		t9 = t9 && t18;
		// sprintf("%s stuck and fired: its hand still on it, with %g cm more to let go", sw, margin));
		bi::sprintf (qstr::s_stuck_and_fired_its_hand, sw, margin);
		qc::VR_Test_Check (t9, Str (QI (F (OFS_RETURN))));
		// localcmd("+graboff\n"); // (the off hand's grip again: it holds the round it brings)
		bi::localcmd (qstr::graboff_nl);
		// VR_AT_To((vr_at_w != world && VR_Reload_Immersive()) ? 24 : 29);
		t9 = G->vr_at_w != G->world;
		if (QI (t9))
		{
			F (OFS_RETURN) = qc::VR_Reload_Immersive ();
		}
		if (t9 && F (OFS_RETURN))
		{
			ternary_77531 = 24.0f;
		}
		else
		{
			ternary_77531 = 29.0f;
		}
		qc::VR_AT_To (ternary_77531);
		// };
		return;
	}
	// else if(vr_at_s == 24 && u > 0.1)
	// (bugsweep2: and the shot's animation over: B pressed while the stuck super shotgun was still firing (frame 5) was
	// refused, "still firing: not opened", as in play; a 1.5 s give-up)
	t18 = u > 0.100000001f && (G->vr_at_w == G->world || E (G->vr_at_w)->frame == 0.0f || u > 1.5f);
	if ((G->vr_at_s == 24.0f) && t18)
	{
		// if(vr_at_wid == WID_SUPER_SHOTGUN && !(vr_at_w.weaponflags & QVR_WPNFLAG_SSG_OPEN))
		t9 = G->vr_at_wid == 5.0f;
		if (QI (t9))
		{
			t18 = !(float)((int)E (G->vr_at_w)->weaponflags & (int)G->FL_MONSTER_);
		}
		if (t9 && t18)
		{
			// localcmd("vr_mock_button main secondary 1\n");
			bi::localcmd (qstr::vr_mock_button_main_secondary_1);
			// VR_AT_To(25);
			qc::VR_AT_To (25.0f);
			// else
			return;
		}
		// VR_AT_To(26);
		qc::VR_AT_To (26.0f);
		// };
		return;
	}
	// else if(vr_at_s == 25 && ((vr_at_w.weaponflags & QVR_WPNFLAG_SSG_OPEN) || u > 0.5))
	t9 = G->vr_at_s == 25.0f;
	if (QI (t9))
	{
		t18 = (float)((int)E (G->vr_at_w)->weaponflags & (int)G->FL_MONSTER_);
		t18 = t18 || (u > 0.5f);
	}
	if (t9 && t18)
	{
		// localcmd("vr_mock_button main secondary 0\n");
		bi::localcmd (qstr::vr_mock_button_main_secondary_0);
		// VR_Test_Check(vr_at_w.weaponflags & QVR_WPNFLAG_SSG_OPEN, sprintf("the super shotgun stuck: broken open where it is by "
		t9 = (float)((int)E (G->vr_at_w)->weaponflags & (int)G->FL_MONSTER_);
		// "its B (flags %g, still stuck %g)", vr_at_w.weaponflags, VR_AxeStick_IsStuck(vr_at_w)));
		F (OFS_RETURN) = qc::VR_AxeStick_IsStuck (G->vr_at_w);
		bi::sprintf (qstr::the_super_shotgun_stuck_broken_open, E (G->vr_at_w)->weaponflags, F (OFS_RETURN));
		qc::VR_Test_Check (t9, Str (QI (F (OFS_RETURN))));
		// VR_AT_To(26);
		qc::VR_AT_To (26.0f);
		// };
		return;
	}
	// else if(vr_at_s == 26 && u > 0.4)
	t18 = u > 0.400000006f;
	if ((G->vr_at_s == 26.0f) && t18)
	{
		// vr_at_count = vr_at_w.weaponinst.wi_clip;
		G->vr_at_count = E (E (G->vr_at_w)->weaponinst)->wi_clip;
		// if(VR_Carry_Held(p, cVR_OffHand) == world)
		I (OFS_RETURN) = qc::VR_Carry_Held (Ent (p), G->cVR_OffHand).ofs ();
		if (I (OFS_RETURN) == G->world.ofs ())
		{
			// VR_Reload_Take(cVR_OffHand);
			qc::VR_Reload_Take (G->cVR_OffHand);
		}
		// vr_at_n = 0;
		G->vr_at_n = 0.0f;
		// VR_AT_To(27);
		qc::VR_AT_To (27.0f);
		// };
		return;
	}
	// else if(vr_at_s == 27 && vr_at_w.weaponinst.wi_clip == vr_at_count && u < 1.5)
	t9 = G->vr_at_s == 27.0f && E (E (G->vr_at_w)->weaponinst)->wi_clip == G->vr_at_count;
	t18 = u < 1.5f;
	if (t9 && t18)
	{
		// vr_at_n = vr_at_n + 1;
		G->vr_at_n = G->vr_at_n + 1.0f;
		// entity rd = VR_Carry_Held(p, cVR_OffHand);
		rd = qc::VR_Carry_Held (Ent (p), G->cVR_OffHand).ofs ();
		// float ssgOpen = vr_at_wid == WID_SUPER_SHOTGUN && (vr_at_w.weaponflags & QVR_WPNFLAG_SSG_OPEN);
		t9 = G->vr_at_wid == 5.0f;
		if (QI (t9))
		{
			t18 = (float)((int)E (G->vr_at_w)->weaponflags & (int)G->FL_MONSTER_);
		}
		ssgOpen = t9 && t18;
		// if(vr_at_n % 3 == 1 && rd != world && loadportof(vr_at_w, ssgOpen ? cvar_hget(cvarh_vr_reload_ssg_open_angle) : 0))
		t9 = qc::mod (G->vr_at_n, 3.0f) == 1.0f;
		t9 = t9 && (rd != G->world.ofs ());
		if (QI (t9))
		{
			if (ssgOpen != 0.0f)
			{
				t18 = qbi::cvar_hget (G->cvarh_vr_reload_ssg_open_angle);
				ternary_77534 = t18;
			}
			else
			{
				ternary_77534 = 0.0f;
			}
			bi::loadportof (G->vr_at_w, ternary_77534);
		}
		if (!(t9 && F (OFS_RETURN)))
		{
			return;
		}
		// vector to = vr_at_w.loadportpos + (VRGetEntHandPos(p, cVR_OffHand) - VR_Reload_RoundRef(rd));
		v4 = E (G->vr_at_w)->loadportpos;
		v10 = (E (p)->handpos * 0.0f) + (E (p)->offhandpos * 1.0f);
		v11 = v10 - qc::VR_Reload_RoundRef (Ent (rd));
		to = v4 + v11;
		// localcmd(sprintf("vr_mock_hand_to off %g %g %g\n", to_x, to_y, to_z));
		bi::localcmd (bi::sprintf (qstr::vr_mock_hand_to_off_g, to.x, to.y, to.z));
		// };
		return;
	}
	// else if(vr_at_s == 27)
	if (G->vr_at_s == 27.0f)
	{
		// string what = vr_at_wid == WID_SHOTGUN ? "the shotgun" : "the super shotgun";
		if (G->vr_at_wid == 4.0f)
		{
			ternary_77539 = qstr::the_shotgun.id ();
		}
		else
		{
			ternary_77539 = qstr::the_super_shotgun.id ();
		}
		what_77538 = ternary_77539;
		// VR_Test_Check(vr_at_w.weaponinst.wi_clip > vr_at_count && VR_AxeStick_IsStuck(vr_at_w) && VR_PropFire_Held(p, h) == vr_at_w,
		t9 = E (E (G->vr_at_w)->weaponinst)->wi_clip > G->vr_at_count && qc::VR_AxeStick_IsStuck (G->vr_at_w);
		if (QI (t9))
		{
			I (OFS_RETURN) = qc::VR_PropFire_Held (Ent (p), h).ofs ();
			t18 = I (OFS_RETURN) == G->vr_at_w.ofs ();
		}
		t9 = t9 && t18;
		// vr_at_count, vr_at_w.weaponinst.wi_clip, VR_AxeStick_IsStuck(vr_at_w), VR_PropFire_Held(p, h) == vr_at_w));
		t18 = E (G->vr_at_w)->weaponinst.bits ();
		F (OFS_RETURN) = qc::VR_AxeStick_IsStuck (G->vr_at_w);
		t19 = F (OFS_RETURN);
		I (OFS_RETURN) = qc::VR_PropFire_Held (Ent (p), h).ofs ();
		bi::sprintf (qstr::s_stuck_the_off_hand_s,
		             what_77538,
		             G->vr_at_count,
		             E (QI (t18))->wi_clip,
		             t19,
		             float (I (OFS_RETURN) == G->vr_at_w.ofs ()));
		qc::VR_Test_Check (t9, Str (QI (F (OFS_RETURN))));
		// if(VR_Carry_Held(p, cVR_OffHand) != world && VR_Reload_IsRound(VR_Carry_Held(p, cVR_OffHand)))
		I (OFS_RETURN) = qc::VR_Carry_Held (Ent (p), G->cVR_OffHand).ofs ();
		t9 = I (OFS_RETURN) != G->world.ofs ();
		if (QI (t9))
		{
			F (OFS_RETURN) = qc::VR_Reload_IsRound (Ent (QI (qc::VR_Carry_Held (Ent (p), G->cVR_OffHand).bits ())));
		}
		if (t9 && F (OFS_RETURN))
		{
			// VR_Reload_Refund(p, VR_Carry_Held(p, cVR_OffHand), cVR_OffHand); // (a pair's other shell)
			I (OFS_RETURN) = qc::VR_Carry_Held (Ent (p), G->cVR_OffHand).ofs ();
			qc::VR_Reload_Refund (Ent (p), Ent (QI (F (OFS_RETURN))), G->cVR_OffHand);
		}
		// localcmd("vr_mock_hand off -0.15 1.2 -0.45 70 0 0\n");
		bi::localcmd (qstr::vr_mock_hand_off_0_15);
		// VR_AT_To(29);
		qc::VR_AT_To (29.0f);
		// };
		return;
	}
	// else if(vr_at_s == 29)
	if (G->vr_at_s == 29.0f)
	{
		// VR_EH_NextCase(); // (lets go of it, the hand emptied, the grunt cleared)
		qc::VR_EH_NextCase (game::self ());
		// if(vr_at_wid == WID_SHOTGUN)
		if (G->vr_at_wid == 4.0f)
		{
			// vr_at_wid = WID_SUPER_SHOTGUN;
			G->vr_at_wid = 5.0f;
			// localcmd("-graboff\n");
			bi::localcmd (qstr::graboff_nl_2);
			// VR_ET_To(0);
			qc::VR_ET_To (0.0f);
			// VR_AT_To(20);
			qc::VR_AT_To (20.0f);
			// else
			return;
		}
		// VR_AT_To(30);
		qc::VR_AT_To (30.0f);
		// };
		return;
	}
	// else if(vr_at_s == 30 && u > 0.2)
	if ((G->vr_at_s == 30.0f) && (u > 0.200000003f))
	{
		// setorigin(p, vr_eh_home);
		bi::setorigin (Ent (p), G->vr_eh_home);
		// localcmd("+grabmain\nvr_mock_hand_aim main off\n");
		bi::localcmd (qstr::grabmain_nl_vr_mock_hand_aim);
		// VR_AT_To(31);
		qc::VR_AT_To (31.0f);
		// };
		return;
	}
	// else if(vr_at_s == 31 && u > 0.1 && VR_HandGrabUtil_IsHandGrabbing(p, h))
	t9 = (G->vr_at_s == 31.0f) && (u > 0.100000001f);
	if (QI (t9))
	{
		t34 = ((!(!(float)((int)E (p)->vrbits0 & (int)G->FL_CLIENT_))) * (h != G->cVR_OffHand)) +
		      ((!(!(float)((int)E (p)->vrbits0 & (int)G->VR_ATT_DAGGER_))) * (h == G->cVR_OffHand));
	}
	if (t9 && t34)
	{
		// VR_AT_Give(WID_SHOTGUN, TRUE);
		qc::VR_AT_Give (game::self (), 4.0f, G->TRUE_);
		// vr_at_shells = p.ammo_shells + VRGetEntWeaponClip(p, h);
		t9 = E (p)->ammo_shells;
		G->vr_at_shells = t9 + qc::VRGetEntWeaponClip (Ent (p), h);
		// VR_AT_Trigger(TRUE);
		qc::VR_AT_Trigger (G->TRUE_);
		// VR_AT_To(32);
		qc::VR_AT_To (32.0f);
		// };
		return;
	}
	// else if(vr_at_s == 32 && u > 0.1)
	t18 = u > 0.100000001f;
	if ((G->vr_at_s == 32.0f) && t18)
	{
		// VR_AT_Trigger(FALSE);
		qc::VR_AT_Trigger (G->cVR_OffHand);
		// float left = p.ammo_shells + VRGetEntWeaponClip(p, h);
		t9 = E (p)->ammo_shells;
		left = t9 + qc::VRGetEntWeaponClip (Ent (p), h);
		// VR_Test_Check(left == vr_at_shells - 1 && vr_at_rec.wi_attach == vr_at_kind,
		t9 = left == (G->vr_at_shells - 1.0f);
		if (QI (t9))
		{
			t18 = E (G->vr_at_rec)->wi_attach == G->vr_at_kind;
		}
		t9 = t9 && t18;
		// sprintf("the shotgun with its bayonet fires in the hand (%g shell spent)", vr_at_shells - left));
		bi::sprintf (qstr::the_shotgun_with_its_bayonet_fires, G->vr_at_shells - left);
		qc::VR_Test_Check (t9, Str (QI (F (OFS_RETURN))));
		// VR_AT_To(99);
		qc::VR_AT_To (99.0f);
		// };
		return;
	}
	// else if(vr_at_s == 99)
	if (G->vr_at_s == 99.0f)
	{
		// VR_AT_Finish();
		qc::VR_AT_Finish ();
	}
	// };
}

// vr_attach_test.qc:690
void VR_AT_FlatFrame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT_FlatFrame);
	float t2 = F (85513); // (read before written on a path: the VM's slot)
	float u, h, ternary, ternary_77505, hurt, ternary_77509, ternary_77510, ternary_77512, t0, t1;
	int p, w, ternary_77504, what, ternary_77507, ternary_77511, what2, ternary_77514, what3, ternary_77516;
	// entity p = self;
	p = G->self.ofs ();
	// float u = time - vr_at_t0;
	u = G->time - G->vr_at_t0;
	// float h = cVR_MainHand;
	h = G->TRUE_;
	// entity w = VR_EH_Blade();
	w = qc::VR_EH_Blade (game::self ()).ofs ();
	// if(u > VR_ET_GIVEUP && vr_at_s != 99)
	if ((u > G->MOVETYPE_BOUNCE_) && (G->vr_at_s != 99.0f))
	{
		// VR_Test_Check(FALSE, sprintf("timed out: state %g", vr_at_s));
		bi::sprintf (qstr::timed_out_state_g, G->vr_at_s);
		qc::VR_Test_Check (G->cVR_OffHand, Str (QI (F (OFS_RETURN))));
		// VR_AT_To(99);
		qc::VR_AT_To (99.0f);
	}
	// VR_AT_HoldGrunt();
	qc::VR_AT_HoldGrunt ();
	// if(vr_at_s == 0)
	if (G->vr_at_s == 0.0f)
	{
		// setorigin(p, vr_eh_home - '0 40 0');
		bi::setorigin (Ent (p), G->vr_eh_home - glm::vec3 (0.0f, 40.0f, 0.0f));
		// p.velocity = '0 0 0';
		Ent (p).set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
		// VRSetHandEmpty(p, cVR_OffHand);
		qc::VRSetHandEmpty (Ent (p), G->cVR_OffHand);
		// VRSetHandEmpty(p, h);
		qc::VRSetHandEmpty (Ent (p), h);
		// VR_AT_Give(WID_SHOTGUN, FALSE);
		qc::VR_AT_Give (game::self (), 4.0f, G->cVR_OffHand);
		// VR_AT_Attachment(cVR_OffHand);
		qc::VR_AT_Attachment (G->cVR_OffHand);
		// vr_at_count = vr_att_attached;
		G->vr_at_count = G->vr_att_attached;
		// if(vr_at_kind == VR_ATT_DAGGER)
		if (G->vr_at_kind == G->VR_ATT_DAGGER_)
		{
			// cvar_set("vr_attach_daggers", "0"); // (Daggers as Bayonets off first: J puts nothing on)
			bi::cvar_set (qstr::vr_attach_daggers, qstr::n0);
		}
		// localcmd("impulse 52\n"); // (J: vr_flatplay.cpp sends the same impulse; weapons.qc runs VR_Attach_Key)
		bi::localcmd (qstr::impulse_52_nl);
		// VR_AT_To(vr_at_kind == VR_ATT_DAGGER ? 40 : 1);
		if (G->vr_at_kind == G->VR_ATT_DAGGER_)
		{
			ternary = 40.0f;
		}
		else
		{
			ternary = 1.0f;
		}
		qc::VR_AT_To (ternary);
		// };
		return;
	}
	// else if(vr_at_s == 40 && u > 0.1)
	if ((G->vr_at_s == 40.0f) && (u > 0.100000001f))
	{
		// VR_Test_Check(vr_at_rec.wi_attach == 0 && VR_AT_OffHolds(p) && vr_att_attached == vr_at_count,
		t0 = E (G->vr_at_rec)->wi_attach == 0.0f;
		if (QI (t0))
		{
			F (OFS_RETURN) = qc::VR_AT_OffHolds (Ent (p));
		}
		// "Daggers as Bayonets off: J leaves the dagger in the off hand, the shotgun as it was");
		qc::VR_Test_Check (float (float (t0 && F (OFS_RETURN)) && float (G->vr_att_attached == G->vr_at_count)),
		                   qstr::daggers_as_bayonets_off_j_leaves);
		// cvar_set("vr_attach_daggers", "1");
		bi::cvar_set (qstr::vr_attach_daggers, qstr::n1);
		// localcmd("impulse 52\n");
		bi::localcmd (qstr::impulse_52_nl);
		// VR_AT_To(1);
		qc::VR_AT_To (1.0f);
		// };
		return;
	}
	// else if(vr_at_s == 1 && u > 0.1)
	t1 = u > 0.100000001f;
	if ((G->vr_at_s == 1.0f) && t1)
	{
		// VR_Test_Check(vr_at_rec.wi_attach == vr_at_kind && VR_AT_OffEmpty(p) && vr_att_attached == vr_at_count + 1,
		t0 = (E (G->vr_at_rec)->wi_attach == G->vr_at_kind && qc::VR_AT_OffEmpty (Ent (p))) &&
		     G->vr_att_attached == (G->vr_at_count + 1.0f);
		// vr_at_kind == VR_ATT_DAGGER ? "J: the dagger in the off hand goes on the shotgun as its bayonet (its hand empty)" :
		if (G->vr_at_kind == G->VR_ATT_DAGGER_)
		{
			ternary_77504 = qstr::j_the_dagger_in_the_off.id ();
			// "J: the bayonet in the off hand goes on the shotgun");
		}
		else
		{
			ternary_77504 = qstr::j_the_bayonet_in_the_off.id ();
		}
		qc::VR_Test_Check (t0, Str (ternary_77504));
		// localcmd("impulse 52\n");
		bi::localcmd (qstr::impulse_52_nl);
		// VR_AT_To(2);
		qc::VR_AT_To (2.0f);
		// };
		return;
	}
	// else if(vr_at_s == 2 && u > 0.1)
	if ((G->vr_at_s == 2.0f) && (u > 0.100000001f))
	{
		// VR_Test_Check(vr_at_rec.wi_attach == 0 && VR_AT_OffHolds(p), "J again: taken off into the empty off hand");
		t0 = E (G->vr_at_rec)->wi_attach == 0.0f;
		if (QI (t0))
		{
			F (OFS_RETURN) = qc::VR_AT_OffHolds (Ent (p));
		}
		qc::VR_Test_Check (float (t0 && F (OFS_RETURN)), qstr::j_again_taken_off_into_the);
		// VR_AT_To(5);
		qc::VR_AT_To (5.0f);
		// };
		return;
	}
	// else if(vr_at_s == 5 && u > 0.3)
	if ((G->vr_at_s == 5.0f) && (u > 0.300000012f))
	{
		// VR_AT_HeldProbe(); // (eased into the hand by now: drawn there, blade up, on the screen)
		qc::VR_AT_HeldProbe (game::self ());
		// VR_AT_To(6);
		qc::VR_AT_To (6.0f);
		// };
		return;
	}
	// else if(vr_at_s == 6 && u > 0.1)
	if ((G->vr_at_s == 6.0f) && (u > 0.100000001f))
	{
		// localcmd("impulse 52\n");
		bi::localcmd (qstr::impulse_52_nl);
		// VR_AT_To(3);
		qc::VR_AT_To (3.0f);
		// };
		return;
	}
	// else if(vr_at_s == 3 && u > 0.1)
	if ((G->vr_at_s == 3.0f) && (u > 0.100000001f))
	{
		// VR_Test_Check(vr_at_rec.wi_attach == vr_at_kind, "J: on again");
		qc::VR_Test_Check (float (E (G->vr_at_rec)->wi_attach == G->vr_at_kind), qstr::j_on_again);
		// vr_at_wid = WID_SHOTGUN;
		G->vr_at_wid = 4.0f;
		// VR_AT_To(10);
		qc::VR_AT_To (10.0f);
		// };
		return;
	}
	// else if(vr_at_s == 10 && u > 0.2)
	if ((G->vr_at_s == 10.0f) && (u > 0.200000003f))
	{
		// if(vr_at_wid == WID_SUPER_SHOTGUN)
		if (G->vr_at_wid == 5.0f)
		{
			// VRSetHandEmpty(p, cVR_OffHand);
			qc::VRSetHandEmpty (Ent (p), G->cVR_OffHand);
			// VR_AT_Give(WID_SUPER_SHOTGUN, TRUE);
			qc::VR_AT_Give (game::self (), 5.0f, G->TRUE_);
		}
		// VR_PE_Grunt(42);
		qc::VR_PE_Grunt (42.0f);
		// vr_et_m.health = VR_AT_HEALTH;
		G->vr_et_m.set (&qfields::health, G->VR_EF_HEALTH_);
		// vr_at_health = VR_AT_HEALTH;
		G->vr_at_health = G->VR_EF_HEALTH_;
		// VR_AT_To(11);
		qc::VR_AT_To (11.0f);
		// };
		return;
	}
	// else if(vr_at_s == 11 && u > 0.6)
	t1 = u > 0.600000024f;
	if ((G->vr_at_s == 11.0f) && t1)
	{
		// vr_at_health = vr_et_m != world ? vr_et_m.health : 0; // (now: the spawned grunt's own setup may have changed it since)
		if (G->vr_et_m != G->world)
		{
			ternary_77505 = E (G->vr_et_m)->health;
		}
		else
		{
			ternary_77505 = 0.0f;
		}
		G->vr_at_health = ternary_77505;
		// localcmd("vr_flat_punch v\n");
		bi::localcmd (qstr::vr_flat_punch_v_nl);
		// VR_AT_To(12);
		qc::VR_AT_To (12.0f);
		// };
		return;
	}
	// else if(vr_at_s == 12 && (w != world || u > 0.9))
	t0 = G->vr_at_s == 12.0f;
	if (QI (t0))
	{
		t2 = u > 0.899999976f;
		t1 = (w != G->world.ofs ()) || t2;
	}
	if (t0 && t1)
	{
		// string what = vr_at_wid == WID_SHOTGUN ? "the shotgun" : "the super shotgun";
		if (G->vr_at_wid == 4.0f)
		{
			ternary_77507 = qstr::the_shotgun.id ();
		}
		else
		{
			ternary_77507 = qstr::the_super_shotgun.id ();
		}
		what = ternary_77507;
		// float hurt = vr_et_m != world ? vr_at_health - vr_et_m.health : 0;
		if (G->vr_et_m != G->world)
		{
			ternary_77509 = G->vr_at_health - E (G->vr_et_m)->health;
		}
		else
		{
			ternary_77509 = 0.0f;
		}
		hurt = ternary_77509;
		// VR_Test_Check(w != world && hurt > 0 && VR_PropFire_Held(p, h) == w, sprintf("V: %s's bayonet thrust in: hurt %g, stuck, the hand drives it", what, hurt));
		t1 = hurt > 0.0f;
		t0 = ((w != G->world.ofs ()) && t1) && qc::VR_PropFire_Held (Ent (p), h).ofs () == w;
		bi::sprintf (qstr::v_s_s_bayonet_thrust_in, what, hurt);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// vr_at_w = w;
		G->vr_at_w = Ent (w);
		// VR_AT_To(w != world ? 13 : 29);
		if (w != G->world.ofs ())
		{
			ternary_77510 = 13.0f;
		}
		else
		{
			ternary_77510 = 29.0f;
		}
		qc::VR_AT_To (ternary_77510);
		// };
		return;
	}
	// else if(vr_at_s == 13 && u > 0.2)
	t1 = u > 0.200000003f;
	if ((G->vr_at_s == 13.0f) && t1)
	{
		// VR_AT_HudCheck(vr_at_wid == WID_SHOTGUN ? "the shotgun" : "the super shotgun");
		if (G->vr_at_wid == 4.0f)
		{
			ternary_77511 = qstr::the_shotgun.id ();
		}
		else
		{
			ternary_77511 = qstr::the_super_shotgun.id ();
		}
		qc::VR_AT_HudCheck (game::self (), Str (ternary_77511));
		// vr_at_count = vr_pfire_shots;
		G->vr_at_count = G->vr_pfire_shots;
		// vr_at_health = vr_et_m != world ? vr_et_m.health : 0;
		if (G->vr_et_m != G->world)
		{
			ternary_77512 = E (G->vr_et_m)->health;
		}
		else
		{
			ternary_77512 = 0.0f;
		}
		G->vr_at_health = ternary_77512;
		// vr_at_shells = vr_at_rec.wi_clip;
		G->vr_at_shells = E (G->vr_at_rec)->wi_clip;
		// VRSetAttackFinished(h, 0);
		qc::VRSetAttackFinished (game::self (), h, 0.0f);
		// VR_AT_Trigger(TRUE);
		qc::VR_AT_Trigger (G->TRUE_);
		// VR_AT_To(14);
		qc::VR_AT_To (14.0f);
		// };
		return;
	}
	// else if(vr_at_s == 14 && (vr_pfire_shots != vr_at_count || u > 0.5))
	t0 = G->vr_at_s == 14.0f;
	if (QI (t0))
	{
		t2 = u > 0.5f;
		t1 = (G->vr_pfire_shots != G->vr_at_count) || t2;
	}
	if (t0 && t1)
	{
		// VR_AT_Trigger(FALSE);
		qc::VR_AT_Trigger (G->cVR_OffHand);
		// VR_AT_To(15);
		qc::VR_AT_To (15.0f);
		// };
		return;
	}
	// else if(vr_at_s == 15 && u > 0.1)
	t1 = u > 0.100000001f;
	if ((G->vr_at_s == 15.0f) && t1)
	{
		// string what2 = vr_at_wid == WID_SHOTGUN ? "the shotgun" : "the super shotgun";
		if (G->vr_at_wid == 4.0f)
		{
			ternary_77514 = qstr::the_shotgun.id ();
		}
		else
		{
			ternary_77514 = qstr::the_super_shotgun.id ();
		}
		what2 = ternary_77514;
		// VR_AT_ShotCheck(what2);
		qc::VR_AT_ShotCheck (Str (what2));
		// VR_Test_Check(w == vr_at_w && w != world, sprintf("%s: still stuck after its shot (no pull)", what2));
		t0 = (w == G->vr_at_w.ofs ()) && (w != G->world.ofs ());
		bi::sprintf (qstr::s_still_stuck_after_its_shot, what2);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// if(vr_at_wid == WID_SUPER_SHOTGUN && w != world)
		if ((G->vr_at_wid == 5.0f) && (w != G->world.ofs ()))
		{
			// vr_at_count = vr_pfire_shots;
			G->vr_at_count = G->vr_pfire_shots;
			// VRSetAttackFinished(h, 0);
			qc::VRSetAttackFinished (game::self (), h, 0.0f);
			// VR_AT_Trigger(TRUE);
			qc::VR_AT_Trigger (G->TRUE_);
			// VR_AT_To(16);
			qc::VR_AT_To (16.0f);
			// else
			return;
		}
		// VR_AT_To(18);
		qc::VR_AT_To (18.0f);
		// };
		return;
	}
	// else if(vr_at_s == 16 && (vr_pfire_shots != vr_at_count || u > 0.5))
	t0 = G->vr_at_s == 16.0f;
	if (QI (t0))
	{
		t2 = u > 0.5f;
		t1 = (G->vr_pfire_shots != G->vr_at_count) || t2;
	}
	if (t0 && t1)
	{
		// VR_AT_Trigger(FALSE);
		qc::VR_AT_Trigger (G->cVR_OffHand);
		// VR_AT_To(17);
		qc::VR_AT_To (17.0f);
		// };
		return;
	}
	// else if(vr_at_s == 17 && ((w != world && (w.weaponflags & QVR_WPNFLAG_SSG_OPEN)) || u > 1.5))
	t0 = G->vr_at_s == 17.0f;
	if (QI (t0))
	{
		t1 = w != G->world.ofs () && (float)((int)E (w)->weaponflags & (int)G->FL_MONSTER_);
		t2 = u > 1.5f;
		t1 = t1 || t2;
	}
	if (t0 && t1)
	{
		// VR_Test_Check(w != world && (w.weaponflags & QVR_WPNFLAG_SSG_OPEN) && vr_at_rec.wi_clip == 0,
		t0 = w != G->world.ofs ();
		if (QI (t0))
		{
			t1 = (float)((int)E (w)->weaponflags & (int)G->FL_MONSTER_);
		}
		t0 = (t0 && t1) && E (G->vr_at_rec)->wi_clip == 0.0f;
		// sprintf("the super shotgun fired empty while stuck breaks open there (clip %g)", vr_at_rec.wi_clip));
		bi::sprintf (qstr::the_super_shotgun_fired_empty_while, E (G->vr_at_rec)->wi_clip);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// VR_AT_To(18);
		qc::VR_AT_To (18.0f);
		// };
		return;
	}
	// else if(vr_at_s == 18 && u > 0.1)
	t1 = u > 0.100000001f;
	if ((G->vr_at_s == 18.0f) && t1)
	{
		// vr_at_shells = vr_at_rec.wi_clip;
		G->vr_at_shells = E (G->vr_at_rec)->wi_clip;
		// localcmd("impulse 55\n");
		bi::localcmd (qstr::impulse_55_nl);
		// VR_AT_To(19);
		qc::VR_AT_To (19.0f);
		// };
		return;
	}
	// else if(vr_at_s == 19 && ((vr_at_rec.wi_clip > vr_at_shells && !(p.vr_flatrl & 2)) || u > 3))
	t0 = G->vr_at_s == 19.0f;
	if (QI (t0))
	{
		t1 = E (G->vr_at_rec)->wi_clip > G->vr_at_shells;
		if (QI (t1))
		{
			t2 = !(float)((int)E (p)->vr_flatrl & (int)2.0f);
		}
		t1 = t1 && t2;
		t1 = t1 || (u > 3.0f);
	}
	if (t0 && t1)
	{
		// string what3 = vr_at_wid == WID_SHOTGUN ? "the shotgun" : "the super shotgun";
		if (G->vr_at_wid == 4.0f)
		{
			ternary_77516 = qstr::the_shotgun.id ();
		}
		else
		{
			ternary_77516 = qstr::the_super_shotgun.id ();
		}
		what3 = ternary_77516;
		// VR_Test_Check(vr_at_rec.wi_clip > vr_at_shells && w == vr_at_w && w != world,
		t0 = (E (G->vr_at_rec)->wi_clip > G->vr_at_shells) && (w == G->vr_at_w.ofs ());
		t1 = w != G->world.ofs ();
		t0 = t0 && t1;
		// sprintf("R: %s reloaded where it is stuck (clip %g -> %g), still stuck", what3, vr_at_shells, vr_at_rec.wi_clip));
		bi::sprintf (qstr::r_s_reloaded_where_it_is, what3, G->vr_at_shells, E (G->vr_at_rec)->wi_clip);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// if(vr_at_wid == WID_SUPER_SHOTGUN)
		if (G->vr_at_wid == 5.0f)
		{
			// VR_Test_Check(w != world && !(w.weaponflags & QVR_WPNFLAG_SSG_OPEN), "and shut again");
			t0 = w != G->world.ofs ();
			if (QI (t0))
			{
				t1 = !(float)((int)E (w)->weaponflags & (int)G->FL_MONSTER_);
			}
			qc::VR_Test_Check (float (t0 && t1), qstr::and_shut_again);
		}
		// VR_AT_To(28);
		qc::VR_AT_To (28.0f);
		// };
		return;
	}
	// else if(vr_at_s == 28 && u > 0.3)
	if ((G->vr_at_s == 28.0f) && (u > 0.300000012f))
	{
		// VR_Test_Check(w == vr_at_w && w != world && VR_PropFire_Held(p, h) == w, "and still stuck, the hand on it, after the reload");
		t1 = w != G->world.ofs ();
		t0 = (w == G->vr_at_w.ofs ()) && t1;
		if (QI (t0))
		{
			t1 = qc::VR_PropFire_Held (Ent (p), h).ofs () == w;
		}
		qc::VR_Test_Check (float (t0 && t1), qstr::and_still_stuck_the_hand_on);
		// VR_AT_To(29);
		qc::VR_AT_To (29.0f);
		// };
		return;
	}
	// else if(vr_at_s == 29)
	if (G->vr_at_s == 29.0f)
	{
		// if(w != world)
		if (w != G->world.ofs ())
		{
			// VR_Embed_DropHands(w, "test");
			qc::VR_Embed_DropHands (Ent (w), qstr::test);
			// remove(w);
			bi::remove (Ent (w));
		}
		// if(vr_et_m != world)
		if (G->vr_et_m != G->world)
		{
			// remove(vr_et_m);
			bi::remove (G->vr_et_m);
			// vr_et_m = world;
			G->vr_et_m = G->world;
		}
		// if(vr_at_wid == WID_SHOTGUN)
		if (G->vr_at_wid == 4.0f)
		{
			// vr_at_wid = WID_SUPER_SHOTGUN;
			G->vr_at_wid = 5.0f;
			// VR_AT_To(10);
			qc::VR_AT_To (10.0f);
			// else
			return;
		}
		// VR_AT_To(99);
		qc::VR_AT_To (99.0f);
		// };
		return;
	}
	// else if(vr_at_s == 99)
	if (G->vr_at_s == 99.0f)
	{
		// VR_AT_Finish();
		qc::VR_AT_Finish ();
	}
	// };
}

// vr_attach_test.qc:885
float VR_AT_MountGap (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT_MountGap);
	glm::vec3 v3;
	// return vlen(VRGetEntHandPos(p, cVR_OffHand) - VR_Attach_HandPoint(p, cVR_MainHand, vr_at_kind, 1));
	v3 = (E (p)->handpos * 0.0f) + (E (p)->offhandpos * 1.0f);
	return qbi::vlen (v3 - qc::VR_Attach_HandPoint (p, G->TRUE_, G->vr_at_kind, 1.0f));
}

// vr_attach_test.qc:890
void VR_AT_PressJ (Ent self, float xNext)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT_PressJ);
	// localcmd("vr_mock_key j down\n");
	bi::localcmd (qstr::vr_mock_key_j_down_nl);
	// vr_at_press = time;
	G->vr_at_press = G->time;
	// vr_at_gap0 = VR_AT_MountGap(self);
	G->vr_at_gap0 = qc::VR_AT_MountGap (self);
	// VR_AT_To(xNext);
	qc::VR_AT_To (xNext);
	// };
}

// vr_attach_test.qc:899
void VR_AT_ArrivalCheck (Ent self, Str xWhat)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT_ArrivalCheck);
	float reach, delay, gap, t0;
	// float reach = cvar_hget(cvarh_vr_flat_attach_reach_time);
	reach = qbi::cvar_hget (G->cvarh_vr_flat_attach_reach_time);
	// float delay = time - vr_at_press;
	delay = G->time - G->vr_at_press;
	// float gap = VR_AT_MountGap(self);
	gap = qc::VR_AT_MountGap (self);
	// VR_Test_Check(delay >= reach - 0.02 && delay <= reach + 0.1 && gap < vr_at_gap0 && gap < 24,
	t0 = delay >= (reach - 0.0199999996f) && delay <= (reach + 0.100000001f);
	t0 = t0 && (gap < G->vr_at_gap0);
	t0 = t0 && (gap < 24.0f);
	// vr_at_gap0));
	bi::sprintf (qstr::s_3f_s_after_j_reach, xWhat, delay, reach, gap, G->vr_at_gap0);
	qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
	// };
}

// vr_attach_test.qc:909
void VR_AT_AnimFrame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT_AnimFrame);
	float u, reach, trip, t0, t1;
	int p, ternary;
	// entity p = self;
	p = G->self.ofs ();
	// float u = time - vr_at_t0;
	u = G->time - G->vr_at_t0;
	// float reach = cvar_hget(cvarh_vr_flat_attach_reach_time);
	reach = qbi::cvar_hget (G->cvarh_vr_flat_attach_reach_time);
	// float trip = reach + cvar_hget(cvarh_vr_flat_attach_slide_time) + cvar_hget(cvarh_vr_flat_attach_return_time);
	t0 = reach + qbi::cvar_hget (G->cvarh_vr_flat_attach_slide_time);
	trip = t0 + qbi::cvar_hget (G->cvarh_vr_flat_attach_return_time);
	// if(u > VR_ET_GIVEUP && vr_at_s != 99)
	if ((u > G->MOVETYPE_BOUNCE_) && (G->vr_at_s != 99.0f))
	{
		// VR_Test_Check(FALSE, sprintf("timed out: state %g", vr_at_s));
		bi::sprintf (qstr::timed_out_state_g, G->vr_at_s);
		qc::VR_Test_Check (G->cVR_OffHand, Str (QI (F (OFS_RETURN))));
		// VR_AT_To(99);
		qc::VR_AT_To (99.0f);
	}
	// if(vr_at_s == 0)
	if (G->vr_at_s == 0.0f)
	{
		// setorigin(p, vr_eh_home - '0 40 0');
		bi::setorigin (Ent (p), G->vr_eh_home - glm::vec3 (0.0f, 40.0f, 0.0f));
		// p.velocity = '0 0 0';
		Ent (p).set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
		// VRSetHandEmpty(p, cVR_OffHand);
		qc::VRSetHandEmpty (Ent (p), G->cVR_OffHand);
		// VRSetHandEmpty(p, cVR_MainHand);
		qc::VRSetHandEmpty (Ent (p), G->TRUE_);
		// VR_AT_Give(WID_SHOTGUN, FALSE);
		qc::VR_AT_Give (game::self (), 4.0f, G->cVR_OffHand);
		// VR_AT_Attachment(cVR_OffHand);
		qc::VR_AT_Attachment (G->cVR_OffHand);
		// cvar_set("vr_flat_attach_debug", "1");
		bi::cvar_set (qstr::vr_flat_attach_debug, qstr::n1);
		// VR_AT_To(1);
		qc::VR_AT_To (1.0f);
		// };
		return;
	}
	// else if(vr_at_s == 1 && u > 0.3) // (drawn in the hand by now: the trip measures it there)
	t1 = u > 0.300000012f;
	if ((G->vr_at_s == 1.0f) && t1)
	{
		// vr_at_count = vr_att_attached;
		G->vr_at_count = G->vr_att_attached;
		// VR_AT_PressJ(2);
		qc::VR_AT_PressJ (game::self (), 2.0f);
		// };
		return;
	}
	// else if(vr_at_s == 2 && u > reach * 0.5)
	t0 = G->vr_at_s == 2.0f;
	if (QI (t0))
	{
		t1 = u > (reach * 0.5f);
	}
	if (t0 && t1)
	{
		// VR_Test_Check(vr_at_rec.wi_attach == 0 && VR_AT_OffHolds(p) && vr_att_attached == vr_at_count,
		t0 = E (G->vr_at_rec)->wi_attach == 0.0f;
		if (QI (t0))
		{
			F (OFS_RETURN) = qc::VR_AT_OffHolds (Ent (p));
		}
		// "J: halfway to the gun, nothing on yet (the impulse held while the hand reaches)");
		qc::VR_Test_Check (float (float (t0 && F (OFS_RETURN)) && float (G->vr_att_attached == G->vr_at_count)),
		                   qstr::j_halfway_to_the_gun_nothing);
		// localcmd("vr_mock_key j up\n");
		bi::localcmd (qstr::vr_mock_key_j_up_nl);
		// VR_AT_To(3);
		qc::VR_AT_To (3.0f);
		// };
		return;
	}
	// else if(vr_at_s == 3 && (vr_att_attached > vr_at_count || u > reach + 1))
	t0 = G->vr_at_s == 3.0f;
	if (QI (t0))
	{
		t1 = G->vr_att_attached > G->vr_at_count || u > (reach + 1.0f);
	}
	if (t0 && t1)
	{
		// VR_AT_ArrivalCheck(vr_at_kind == VR_ATT_DAGGER ? "J: the dagger goes on" : "J: the bayonet goes on");
		if (G->vr_at_kind == G->VR_ATT_DAGGER_)
		{
			ternary = qstr::j_the_dagger_goes_on.id ();
		}
		else
		{
			ternary = qstr::j_the_bayonet_goes_on.id ();
		}
		qc::VR_AT_ArrivalCheck (game::self (), Str (ternary));
		// VR_AT_To(4);
		qc::VR_AT_To (4.0f);
		// };
		return;
	}
	// else if(vr_at_s == 4 && u > trip + 0.15)
	t0 = G->vr_at_s == 4.0f;
	if (QI (t0))
	{
		t1 = u > (trip + 0.150000006f);
	}
	if (t0 && t1)
	{
		// VR_Test_Check(vr_at_rec.wi_attach == vr_at_kind && VR_AT_OffEmpty(p), "the trip over: on the gun, the off hand empty");
		t0 = E (G->vr_at_rec)->wi_attach == G->vr_at_kind;
		if (QI (t0))
		{
			F (OFS_RETURN) = qc::VR_AT_OffEmpty (Ent (p));
		}
		qc::VR_Test_Check (float (t0 && F (OFS_RETURN)), qstr::the_trip_over_on_the_gun);
		// vr_at_count = vr_att_detached;
		G->vr_at_count = G->vr_att_detached;
		// VR_AT_PressJ(5);
		qc::VR_AT_PressJ (game::self (), 5.0f);
		// };
		return;
	}
	// else if(vr_at_s == 5 && u > reach * 0.5)
	t0 = G->vr_at_s == 5.0f;
	if (QI (t0))
	{
		t1 = u > (reach * 0.5f);
	}
	if (t0 && t1)
	{
		// VR_Test_Check(vr_at_rec.wi_attach == vr_at_kind && vr_att_detached == vr_at_count, "J again: halfway to the mount, still on");
		qc::VR_Test_Check (float (float (E (G->vr_at_rec)->wi_attach == G->vr_at_kind) &&
		                          float (G->vr_att_detached == G->vr_at_count)),
		                   qstr::j_again_halfway_to_the_mount);
		// localcmd("vr_mock_key j up\n");
		bi::localcmd (qstr::vr_mock_key_j_up_nl);
		// VR_AT_To(6);
		qc::VR_AT_To (6.0f);
		// };
		return;
	}
	// else if(vr_at_s == 6 && (vr_att_detached > vr_at_count || u > reach + 1))
	t0 = G->vr_at_s == 6.0f;
	if (QI (t0))
	{
		t1 = G->vr_att_detached > G->vr_at_count || u > (reach + 1.0f);
	}
	if (t0 && t1)
	{
		// VR_AT_ArrivalCheck("J again: taken off");
		qc::VR_AT_ArrivalCheck (game::self (), qstr::j_again_taken_off);
		// VR_AT_To(7);
		qc::VR_AT_To (7.0f);
		// };
		return;
	}
	// else if(vr_at_s == 7 && u > trip + 0.15)
	t0 = G->vr_at_s == 7.0f;
	if (QI (t0))
	{
		t1 = u > (trip + 0.150000006f);
	}
	if (t0 && t1)
	{
		// VR_Test_Check(vr_at_rec.wi_attach == 0 && VR_AT_OffHolds(p), "the trip over: in the off hand, the gun bare (not snapped back on)");
		t0 = E (G->vr_at_rec)->wi_attach == 0.0f;
		if (QI (t0))
		{
			F (OFS_RETURN) = qc::VR_AT_OffHolds (Ent (p));
		}
		qc::VR_Test_Check (float (t0 && F (OFS_RETURN)), qstr::the_trip_over_in_the_off);
		// vr_at_count = vr_att_attached;
		G->vr_at_count = G->vr_att_attached;
		// VR_AT_PressJ(8);
		qc::VR_AT_PressJ (game::self (), 8.0f);
		// };
		return;
	}
	// else if(vr_at_s == 8 && u > reach * 0.4)
	if (G->vr_at_s == 8.0f && u > (reach * 0.400000006f))
	{
		// localcmd("vr_mock_key j up\n+attack\n");
		bi::localcmd (qstr::vr_mock_key_j_up_nl_2);
		// VR_AT_To(9);
		qc::VR_AT_To (9.0f);
		// };
		return;
	}
	// else if(vr_at_s == 9 && u > 0.05)
	t1 = u > 0.0500000007f;
	if ((G->vr_at_s == 9.0f) && t1)
	{
		// localcmd("-attack\n");
		bi::localcmd (qstr::attack_nl_2);
		// VR_AT_To(10);
		qc::VR_AT_To (10.0f);
		// };
		return;
	}
	// else if(vr_at_s == 10 && u > trip + 0.2)
	t0 = G->vr_at_s == 10.0f;
	if (QI (t0))
	{
		t1 = u > (trip + 0.200000003f);
	}
	if (t0 && t1)
	{
		// VR_Test_Check(vr_at_rec.wi_attach == 0 && VR_AT_OffHolds(p) && vr_att_attached == vr_at_count,
		t0 = E (G->vr_at_rec)->wi_attach == 0.0f;
		if (QI (t0))
		{
			F (OFS_RETURN) = qc::VR_AT_OffHolds (Ent (p));
		}
		// "a shot mid-reach cancels: nothing put on, the attachment still in the off hand");
		qc::VR_Test_Check (float (float (t0 && F (OFS_RETURN)) && float (G->vr_att_attached == G->vr_at_count)),
		                   qstr::a_shot_mid_reach_cancels_nothing);
		// VRSetAttackFinished(cVR_MainHand, 0);
		qc::VRSetAttackFinished (game::self (), G->TRUE_, 0.0f);
		// VR_AT_PressJ(11);
		qc::VR_AT_PressJ (game::self (), 11.0f);
		// };
		return;
	}
	// else if(vr_at_s == 11 && u > 0.05)
	t1 = u > 0.0500000007f;
	if ((G->vr_at_s == 11.0f) && t1)
	{
		// localcmd("vr_mock_key j up\n");
		bi::localcmd (qstr::vr_mock_key_j_up_nl);
		// VR_AT_To(12);
		qc::VR_AT_To (12.0f);
		// };
		return;
	}
	// else if(vr_at_s == 12 && (vr_att_attached > vr_at_count || u > reach + 1))
	t0 = G->vr_at_s == 12.0f;
	if (QI (t0))
	{
		t1 = G->vr_att_attached > G->vr_at_count || u > (reach + 1.0f);
	}
	if (t0 && t1)
	{
		// VR_AT_ArrivalCheck("J after the cancel: on");
		qc::VR_AT_ArrivalCheck (game::self (), qstr::j_after_the_cancel_on);
		// VR_Test_Check(vr_at_rec.wi_attach == vr_at_kind && VR_AT_OffEmpty(p), "J after the cancel: on the gun, the off hand empty");
		t0 = E (G->vr_at_rec)->wi_attach == G->vr_at_kind;
		if (QI (t0))
		{
			F (OFS_RETURN) = qc::VR_AT_OffEmpty (Ent (p));
		}
		qc::VR_Test_Check (float (t0 && F (OFS_RETURN)), qstr::j_after_the_cancel_on_the);
		// VR_AT_To(13);
		qc::VR_AT_To (13.0f);
		// };
		return;
	}
	// else if(vr_at_s == 13 && u > trip + 0.15)
	if (G->vr_at_s == 13.0f && u > (trip + 0.150000006f))
	{
		// localcmd("vr_flatattach_report\n");
		bi::localcmd (qstr::vr_flatattach_report_nl);
		// cvar_set("vr_flat_attach_debug", "0");
		bi::cvar_set (qstr::vr_flat_attach_debug, qstr::n0);
		// VR_AT_To(99);
		qc::VR_AT_To (99.0f);
		// };
		return;
	}
	// else if(vr_at_s == 99)
	if (G->vr_at_s == 99.0f)
	{
		// VR_AT_Finish();
		qc::VR_AT_Finish ();
	}
	// };
}

// vr_attach_test.qc:1013
void VR_AT_PersistSet ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT_PersistSet);
	float hs;
	int p, r, dg;
	// entity p = VR_Player(); // (StartFrame runs the tests: self is whatever ran last, after a level change not the player)
	p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	// entity oldself = self;
	// self = p;
	const SelfScope selfScope {Ent (p)};
	// VRGiveEntWeapon(p, cVR_MainHand, WID_SHOTGUN, 0, 0);
	qc::VRGiveEntWeapon (Ent (p), G->TRUE_, 4.0f, 0.0f, 0.0f);
	// if(VRGetEntWeaponInst(p, cVR_MainHand) == world)
	I (OFS_RETURN) = qc::VRGetEntWeaponInst (Ent (p), G->TRUE_).ofs ();
	if (I (OFS_RETURN) == G->world.ofs ())
	{
		// VRSetEntWeaponInst(p, cVR_MainHand, WeaponInst_New(0));
		I (OFS_RETURN) = qc::WeaponInst_New (0.0f).ofs ();
		qc::VRSetEntWeaponInst (Ent (p), G->TRUE_, Ent (QI (F (OFS_RETURN))));
	}
	// VRGetEntWeaponInst(p, cVR_MainHand).wi_attach = VR_ATT_BAYONET;
	I (OFS_RETURN) = qc::VRGetEntWeaponInst (Ent (p), G->TRUE_).ofs ();
	Ent (I (OFS_RETURN)).set (&qfields::wi_attach, G->TRUE_);
	// p.items = p.items | IT_SHOTGUN | IT_SUPER_SHOTGUN;
	Ent (p).set (&qfields::items, (float)((int)(float)((int)E (p)->items | (int)G->TRUE_) | (int)G->VR_ATT_DAGGER_));
	// p.ammo_shells = max(p.ammo_shells, 20);
	Ent (p).set (&qfields::ammo_shells, qbi::max_ (E (p)->ammo_shells, 20.0f));
	// float hs = QVR_HS_LEFT_HIP_HOLSTER;
	hs = G->AID_LAVA_NAILS_;
	// setHolsterWeapon(hs, WID_SUPER_SHOTGUN);
	qc::setHolsterWeapon (game::self (), hs, 5.0f);
	// setHolsterWeaponModel(hs, WeaponIdToModel(WID_SUPER_SHOTGUN, 0));
	qc::setHolsterWeaponModel (game::self (), hs, Str (QI (qc::WeaponIdToModel (5.0f, 0.0f).bits ())));
	// setHolsterWeaponFlags(hs, 0);
	qc::setHolsterWeaponFlags (game::self (), hs, 0.0f);
	// entity r = WeaponInst_New(0);
	r = qc::WeaponInst_New (0.0f).ofs ();
	// r.wi_attach = VR_ATT_BAYONET;
	Ent (r).set (&qfields::wi_attach, G->TRUE_);
	// VRSetEntHolsterWeaponInst(p, hs, r);
	qc::VRSetEntHolsterWeaponInst (Ent (p), hs, Ent (r));
	// cvar_set("vr_attach_daggers", "1");
	bi::cvar_set (qstr::vr_attach_daggers, qstr::n1);
	// VRGiveEntWeapon(p, cVR_OffHand, WID_SWORD, VR_ADMelee_Flags(VR_SWORDKIND_DAGGER), 0);
	F (OFS_RETURN) = qc::VR_ADMelee_Flags (G->IID_EMPATHY_SHIELDS_);
	qc::VRGiveEntWeapon (Ent (p), G->cVR_OffHand, 13.0f, F (OFS_RETURN), 0.0f);
	// entity dg = VRGetEntWeaponInst(p, cVR_OffHand);
	dg = qc::VRGetEntWeaponInst (Ent (p), G->cVR_OffHand).ofs ();
	// VRGiveEntWeapon(p, cVR_OffHand, WID_SHOTGUN, 0, 0);
	qc::VRGiveEntWeapon (Ent (p), G->cVR_OffHand, 4.0f, 0.0f, 0.0f);
	// VRGetEntWeaponInst(p, cVR_OffHand).wi_attach = VR_ATT_DAGGER;
	I (OFS_RETURN) = qc::VRGetEntWeaponInst (Ent (p), G->cVR_OffHand).ofs ();
	Ent (I (OFS_RETURN)).set (&qfields::wi_attach, G->VR_ATT_DAGGER_);
	// VRGetEntWeaponInst(p, cVR_OffHand).wi_attach_inst = dg;
	I (OFS_RETURN) = qc::VRGetEntWeaponInst (Ent (p), G->cVR_OffHand).ofs ();
	Ent (I (OFS_RETURN)).set (&qfields::wi_attach_inst, Ent (dg));
	// W_SetCurrentAmmoFor(cVR_MainHand);
	qc::W_SetCurrentAmmoFor (game::self (), G->TRUE_);
	// W_SetCurrentAmmoFor(cVR_OffHand);
	qc::W_SetCurrentAmmoFor (game::self (), G->cVR_OffHand);
	// bprint(sprintf("attachpersist: set (the dagger #%g)\n", dg.wi_uid));
	bi::bprint (bi::sprintf (qstr::attachpersist_set_the_dagger_g_nl, E (dg)->wi_uid));
	// self = oldself;
	// };
}

// vr_attach_test.qc:1046
void VR_AT_PersistCheck ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT_PersistCheck);
	float t15 = F (77527); // (read before written on a path: the VM's slot)
	float ternary, hs, ternary_77505, dgid, ternary_77508, ternary_77509, ternary_77511, t0, t2, t3, t5, t6, t8, t10,
	    t12, t13, t18;
	int p, m, r, o, d, t7, t11;
	// entity p = VR_Player();
	p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	// entity oldself = self;
	// self = p; // (getHolsterWeapon reads self)
	const SelfScope selfScope {Ent (p)};
	// VR_Test_BeginFlags("attachpersist", VR_TEST_LOUD);
	qc::VR_Test_BeginFlags (qstr::attachpersist, G->TRUE_);
	// entity m = VRGetEntWeaponInst(p, cVR_MainHand);
	m = qc::VRGetEntWeaponInst (Ent (p), G->TRUE_).ofs ();
	// VR_Test_Check(VRGetEntWeapon(p, cVR_MainHand) == WID_SHOTGUN && m != world && m.wi_attach == VR_ATT_BAYONET,
	t0 = E (p)->weapon;
	t2 = (t0 + (E (p)->weapon2 * 0.0f)) == 4.0f;
	t3 = m != G->world.ofs ();
	t2 = (t2 && t3) && E (m)->wi_attach == G->TRUE_;
	// sprintf("the shotgun in the hand still has its bayonet (weapon %g, attach %g)", VRGetEntWeapon(p, cVR_MainHand), m != world ? m.wi_attach : -1));
	t3 = E (p)->weapon;
	t6 = t3 + (E (p)->weapon2 * 0.0f);
	if (m != G->world.ofs ())
	{
		ternary = E (m)->wi_attach;
	}
	else
	{
		ternary = -1.0f;
	}
	bi::sprintf (qstr::the_shotgun_in_the_hand_still, t6, ternary);
	qc::VR_Test_Check (t2, Str (QI (F (OFS_RETURN))));
	// float hs = QVR_HS_LEFT_HIP_HOLSTER;
	hs = G->AID_LAVA_NAILS_;
	// entity r = VRGetEntHolsterWeaponInst(p, hs);
	r = qc::VRGetEntHolsterWeaponInst (Ent (p), hs).ofs ();
	// VR_Test_Check(getHolsterWeapon(hs) == WID_SUPER_SHOTGUN && r != world && r.wi_attach == VR_ATT_BAYONET,
	t2 = qc::getHolsterWeapon (game::self (), hs) == 5.0f;
	t5 = r != G->world.ofs ();
	t2 = (t2 && t5) && E (r)->wi_attach == G->TRUE_;
	// sprintf("the super shotgun in the left hip holster still has its bayonet (weapon %g, attach %g)", getHolsterWeapon(hs), r != world ? r.wi_attach : -1));
	F (OFS_RETURN) = qc::getHolsterWeapon (game::self (), hs);
	t5 = r != G->world.ofs ();
	t6 = F (OFS_RETURN);
	if (QI (t5))
	{
		ternary_77505 = E (r)->wi_attach;
	}
	else
	{
		ternary_77505 = -1.0f;
	}
	bi::sprintf (qstr::the_super_shotgun_in_the_left, t6, ternary_77505);
	qc::VR_Test_Check (t2, Str (QI (F (OFS_RETURN))));
	// entity o = VRGetEntWeaponInst(p, cVR_OffHand);
	o = qc::VRGetEntWeaponInst (Ent (p), G->cVR_OffHand).ofs ();
	// float dgid = (o != world && o.wi_attach_inst != world) ? o.wi_attach_inst.wi_uid : 0;
	if (o != G->world.ofs () && E (o)->wi_attach_inst != G->world)
	{
		ternary_77508 = E (E (o)->wi_attach_inst)->wi_uid;
	}
	else
	{
		ternary_77508 = 0.0f;
	}
	dgid = ternary_77508;
	// VR_Test_Check(VRGetEntWeapon(p, cVR_OffHand) == WID_SHOTGUN && o != world && o.wi_attach == VR_ATT_DAGGER,
	t6 = E (p)->weapon2;
	t8 = o != G->world.ofs ();
	t7 = QI ((((E (p)->weapon * 0.0f) + t6) == 4.0f) && t8);
	if (t7)
	{
		t8 = E (o)->wi_attach == G->VR_ATT_DAGGER_;
	}
	t7 = QI (QF (t7) && t8);
	// VRGetEntWeapon(p, cVR_OffHand), o != world ? o.wi_attach : -1, dgid));
	t10 = E (p)->weapon2;
	t11 = QI ((E (p)->weapon * 0.0f) + t10);
	if (o != G->world.ofs ())
	{
		ternary_77509 = E (o)->wi_attach;
	}
	else
	{
		ternary_77509 = -1.0f;
	}
	bi::sprintf (qstr::the_shotgun_in_the_off_hand, t11, ternary_77509, dgid);
	qc::VR_Test_Check (QF (t7), Str (QI (F (OFS_RETURN))));
	// VRSetHandEmpty(p, cVR_MainHand);
	qc::VRSetHandEmpty (Ent (p), G->TRUE_);
	// VR_Attach_Key(p);
	qc::VR_Attach_Key (Ent (p));
	// entity d = VRGetEntWeaponInst(p, cVR_MainHand);
	d = qc::VRGetEntWeaponInst (Ent (p), G->TRUE_).ofs ();
	// VR_Test_Check(VRGetEntWeapon(p, cVR_MainHand) == WID_SWORD && VR_ADMelee_Kind(VRGetEntWeaponFlags(p, cVR_MainHand)) == VR_SWORDKIND_DAGGER &&
	t7 = QI (E (p)->weapon);
	t12 = (QF (t7) + (E (p)->weapon2 * 0.0f)) == 13.0f;
	if (QI (t12))
	{
		t13 = E (p)->weaponflags;
		F (OFS_RETURN) = qc::VR_ADMelee_Kind (t13 + (E (p)->weaponflags2 * 0.0f));
		t15 = F (OFS_RETURN) == G->IID_EMPATHY_SHIELDS_;
	}
	t12 = t12 && t15;
	// d != world && (!dgid || d.wi_uid == dgid) && o.wi_attach == 0 && o.wi_attach_inst == world,
	t15 = d != G->world.ofs ();
	t12 = t12 && t15;
	if (QI (t12))
	{
		t15 = !dgid || E (d)->wi_uid == dgid;
	}
	t12 = t12 && t15;
	if (QI (t12))
	{
		t15 = E (o)->wi_attach == 0.0f;
	}
	t12 = (t12 && t15) && E (o)->wi_attach_inst == G->world;
	// VRGetEntWeapon(p, cVR_MainHand), d != world ? d.wi_uid : -1, dgid));
	t15 = E (p)->weapon;
	t18 = t15 + (E (p)->weapon2 * 0.0f);
	if (d != G->world.ofs ())
	{
		ternary_77511 = E (d)->wi_uid;
	}
	else
	{
		ternary_77511 = -1.0f;
	}
	bi::sprintf (qstr::the_attach_key_takes_it_off, t18, ternary_77511, dgid);
	qc::VR_Test_Check (t12, Str (QI (F (OFS_RETURN))));
	// VR_Test_Verdict();
	qc::VR_Test_Verdict ();
	// self = oldself;
	// };
}

// vr_attach_test.qc:1088
float VR_AREC_Uid (float i)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AREC_Uid);
	float ternary, ternary_77501, ternary_77502, ternary_77503;
	// float(float i) VR_AREC_Uid = { return i == 0 ? vr_arec_u0 : i == 1 ? vr_arec_u1 : i == 2 ? vr_arec_u2 : i == 3 ? vr_arec_u3 : vr_arec_u4; };
	if (i == 0.0f)
	{
		ternary = G->vr_arec_u0;
		return ternary;
	}
	if (i == 1.0f)
	{
		ternary_77501 = G->vr_arec_u1;
	}
	else
	{
		if (i == 2.0f)
		{
			ternary_77502 = G->vr_arec_u2;
		}
		else
		{
			if (i == 3.0f)
			{
				ternary_77503 = G->vr_arec_u3;
			}
			else
			{
				ternary_77503 = G->vr_arec_u4;
			}
			ternary_77502 = ternary_77503;
		}
		ternary_77501 = ternary_77502;
	}
	ternary = ternary_77501;
	return ternary;
}

// vr_attach_test.qc:1089
float VR_AREC_Dg (float i)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AREC_Dg);
	float ternary, ternary_77501, ternary_77502, ternary_77503;
	// float(float i) VR_AREC_Dg = { return i == 0 ? vr_arec_d0 : i == 1 ? vr_arec_d1 : i == 2 ? vr_arec_d2 : i == 3 ? vr_arec_d3 : vr_arec_d4; };
	if (i == 0.0f)
	{
		ternary = G->vr_arec_d0;
		return ternary;
	}
	if (i == 1.0f)
	{
		ternary_77501 = G->vr_arec_d1;
	}
	else
	{
		if (i == 2.0f)
		{
			ternary_77502 = G->vr_arec_d2;
		}
		else
		{
			if (i == 3.0f)
			{
				ternary_77503 = G->vr_arec_d3;
			}
			else
			{
				ternary_77503 = G->vr_arec_d4;
			}
			ternary_77502 = ternary_77503;
		}
		ternary_77501 = ternary_77502;
	}
	ternary = ternary_77501;
	return ternary;
}

// vr_attach_test.qc:1091
void VR_AREC_Note (float i, float u, float d)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AREC_Note);
	// if(i == 0) { vr_arec_u0 = u; vr_arec_d0 = d; }
	if (i == 0.0f)
	{
		G->vr_arec_u0 = u;
		G->vr_arec_d0 = d;
		// };
		return;
	}
	// else if(i == 1) { vr_arec_u1 = u; vr_arec_d1 = d; }
	if (i == 1.0f)
	{
		G->vr_arec_u1 = u;
		G->vr_arec_d1 = d;
		// };
		return;
	}
	// else if(i == 2) { vr_arec_u2 = u; vr_arec_d2 = d; }
	if (i == 2.0f)
	{
		G->vr_arec_u2 = u;
		G->vr_arec_d2 = d;
		// };
		return;
	}
	// else if(i == 3) { vr_arec_u3 = u; vr_arec_d3 = d; }
	if (i == 3.0f)
	{
		G->vr_arec_u3 = u;
		G->vr_arec_d3 = d;
		// };
		return;
	}
	// else { vr_arec_u4 = u; vr_arec_d4 = d; }
	G->vr_arec_u4 = u;
	G->vr_arec_d4 = d;
	// };
}

// vr_attach_test.qc:1104
Ent VR_AREC_DaggerGun (Ent p, float xHand, float xSlot)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AREC_DaggerGun);
	int dg, r;
	// VRGiveEntWeapon(p, xHand, WID_SWORD, VR_ADMelee_Flags(VR_SWORDKIND_DAGGER), 0);
	qc::VRGiveEntWeapon (p, xHand, 13.0f, qc::VR_ADMelee_Flags (G->IID_EMPATHY_SHIELDS_), 0.0f);
	// entity dg = VRGetEntWeaponInst(p, xHand);
	dg = qc::VRGetEntWeaponInst (p, xHand).ofs ();
	// VRGiveEntWeapon(p, xHand, WID_NAILGUN, 0, 24);
	qc::VRGiveEntWeapon (p, xHand, 6.0f, 0.0f, 24.0f);
	// entity r = VRGetEntWeaponInst(p, xHand);
	r = qc::VRGetEntWeaponInst (p, xHand).ofs ();
	// r.wi_attach = VR_ATT_DAGGER;
	Ent (r).set (&qfields::wi_attach, G->VR_ATT_DAGGER_);
	// r.wi_attach_inst = dg;
	Ent (r).set (&qfields::wi_attach_inst, Ent (dg));
	// VR_AREC_Note(xSlot, r.wi_uid, dg.wi_uid);
	qc::VR_AREC_Note (xSlot, E (r)->wi_uid, E (dg)->wi_uid);
	// return r;
	return Ent (r);
}

// vr_attach_test.qc:1116
void VR_AREC_Set ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AREC_Set);
	float hs, hs2, t0, t2, t3;
	int p, keep, h, l, bd, t1;
	// entity p = VR_Player();
	p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	// entity oldself = self;
	// self = p;
	const SelfScope selfScope {Ent (p)};
	// cvar_set("vr_attach_daggers", "1");
	bi::cvar_set (qstr::vr_attach_daggers, qstr::n1);
	// p.items = p.items | IT_NAILGUN;
	Ent (p).set (&qfields::items, (float)((int)E (p)->items | (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_));
	// p.ammo_nails = max(p.ammo_nails, 100);
	Ent (p).set (&qfields::ammo_nails, qbi::max_ (E (p)->ammo_nails, 100.0f));
	// VR_AREC_DaggerGun(p, cVR_MainHand, 1);
	qc::VR_AREC_DaggerGun (Ent (p), G->TRUE_, 1.0f);
	// VRMoveEntWeaponInst(p, cVR_MainHand, cVR_OffHand);
	qc::VRMoveEntWeaponInst (Ent (p), G->TRUE_, G->cVR_OffHand);
	// p.weapon2 = WID_NAILGUN;
	Ent (p).set (&qfields::weapon2, 6.0f);
	// p.weaponflags2 = 0;
	Ent (p).set (&qfields::weaponflags2, 0.0f);
	// VR_AREC_DaggerGun(p, cVR_MainHand, 0);
	qc::VR_AREC_DaggerGun (Ent (p), G->TRUE_, 0.0f);
	// entity keep = VRGetEntWeaponInst(p, cVR_MainHand);
	keep = qc::VRGetEntWeaponInst (Ent (p), G->TRUE_).ofs ();
	// VRSetEntWeaponInst(p, cVR_MainHand, world);
	qc::VRSetEntWeaponInst (Ent (p), G->TRUE_, G->world);
	// entity h = VR_AREC_DaggerGun(p, cVR_MainHand, 2);
	h = qc::VR_AREC_DaggerGun (Ent (p), G->TRUE_, 2.0f).ofs ();
	// float hs = QVR_HS_LEFT_HIP_HOLSTER;
	hs = G->AID_LAVA_NAILS_;
	// setHolsterWeapon(hs, WID_NAILGUN);
	qc::setHolsterWeapon (game::self (), hs, 6.0f);
	// setHolsterWeaponModel(hs, WeaponIdToModel(WID_NAILGUN, 0));
	qc::setHolsterWeaponModel (game::self (), hs, Str (QI (qc::WeaponIdToModel (6.0f, 0.0f).bits ())));
	// setHolsterWeaponFlags(hs, 0);
	qc::setHolsterWeaponFlags (game::self (), hs, 0.0f);
	// VRSetEntHolsterWeaponInst(p, hs, h);
	qc::VRSetEntHolsterWeaponInst (Ent (p), hs, Ent (h));
	// VRSetEntWeaponInst(p, cVR_MainHand, world);
	qc::VRSetEntWeaponInst (Ent (p), G->TRUE_, G->world);
	// entity l = VR_AREC_DaggerGun(p, cVR_MainHand, 3);
	l = qc::VR_AREC_DaggerGun (Ent (p), G->TRUE_, 3.0f).ofs ();
	// makevectors(p.angles);
	bi::makevectors (E (p)->angles);
	// vr_arec_lying = CreateThrownWeapon(p, WID_NAILGUN, 0, l, p.origin + v_forward * 64 + '0 0 8', '0 0 0', '0 0 0', '0 0 0',
	// FALSE, FALSE, 0);
	F (54559) = G->cVR_OffHand;
	F (54562) = G->cVR_OffHand;
	F (54605) = 0.0f;
	G->vr_arec_lying = Ent (
	    QCALLI (qc::CreateThrownWeapon,
	            p,
	            6.0f,
	            0.0f,
	            l,
	            (E (p)->origin + (G->v_forward * 64.0f)) + glm::vec3 (0.0f, 0.0f, 8.0f),
	            glm::vec3 (0.0f, 0.0f, 0.0f),
	            glm::vec3 (0.0f, 0.0f, 0.0f),
	            glm::vec3 (0.0f, 0.0f, 0.0f)));
	// VRSetEntWeaponInst(p, cVR_MainHand, keep);
	qc::VRSetEntWeaponInst (Ent (p), G->TRUE_, Ent (keep));
	// vr_arec_stow = spawn();
	G->vr_arec_stow = Ent (bi::spawn ().ofs ());
	// vr_arec_stow.classname = "vr_test_stow";
	G->vr_arec_stow.set (&qfields::classname, qstr::vr_test_stow);
	// vr_arec_stow.vr_ag_main_inst = WeaponInst_New(24);
	I (OFS_RETURN) = qc::WeaponInst_New (24.0f).ofs ();
	G->vr_arec_stow.set (&qfields::vr_ag_main_inst, Ent (I (OFS_RETURN)));
	// VRGiveEntWeapon(p, cVR_OffHand, WID_SWORD, VR_ADMelee_Flags(VR_SWORDKIND_DAGGER), 0);
	F (OFS_RETURN) = qc::VR_ADMelee_Flags (G->IID_EMPATHY_SHIELDS_);
	qc::VRGiveEntWeapon (Ent (p), G->cVR_OffHand, 13.0f, F (OFS_RETURN), 0.0f);
	// entity bd = VRGetEntWeaponInst(p, cVR_OffHand);
	bd = qc::VRGetEntWeaponInst (Ent (p), G->cVR_OffHand).ofs ();
	// vr_arec_bad = spawn();
	G->vr_arec_bad = Ent (bi::spawn ().ofs ());
	// vr_arec_bad.classname = "weapon_dagger";
	G->vr_arec_bad.set (&qfields::classname, qstr::weapon_dagger);
	// vr_arec_bad.wi_clip = 23;
	G->vr_arec_bad.set (&qfields::wi_clip, 23.0f);
	// vr_arec_bad.wi_attach = VR_ATT_DAGGER;
	G->vr_arec_bad.set (&qfields::wi_attach, G->VR_ATT_DAGGER_);
	// vr_arec_bad.wi_attach_inst = bd;
	G->vr_arec_bad.set (&qfields::wi_attach_inst, Ent (bd));
	// VR_AREC_Note(4, vr_arec_stow.vr_ag_main_inst.wi_uid, bd.wi_uid);
	qc::VR_AREC_Note (4.0f, E (E (G->vr_arec_stow)->vr_ag_main_inst)->wi_uid, E (bd)->wi_uid);
	// float hs2 = QVR_HS_RIGHT_HIP_HOLSTER;
	hs2 = G->QVR_HS_RIGHT_HIP_HOLSTER_;
	// setHolsterWeapon(hs2, WID_NAILGUN);
	qc::setHolsterWeapon (game::self (), hs2, 6.0f);
	// setHolsterWeaponModel(hs2, WeaponIdToModel(WID_NAILGUN, 0));
	qc::setHolsterWeaponModel (game::self (), hs2, Str (QI (qc::WeaponIdToModel (6.0f, 0.0f).bits ())));
	// setHolsterWeaponFlags(hs2, 0);
	qc::setHolsterWeaponFlags (game::self (), hs2, 0.0f);
	// VRSetEntHolsterWeaponInst(p, hs2, vr_arec_bad);
	qc::VRSetEntHolsterWeaponInst (Ent (p), hs2, G->vr_arec_bad);
	// VRSetEntWeaponInst(p, cVR_OffHand, WeaponInst_Find(VR_AREC_Uid(1)));
	I (OFS_RETURN) = qc::WeaponInst_Find (qc::VR_AREC_Uid (1.0f)).ofs ();
	qc::VRSetEntWeaponInst (Ent (p), G->cVR_OffHand, Ent (QI (F (OFS_RETURN))));
	// p.weapon2 = WID_NAILGUN;
	Ent (p).set (&qfields::weapon2, 6.0f);
	// p.weaponflags2 = 0;
	Ent (p).set (&qfields::weaponflags2, 0.0f);
	// W_SetCurrentAmmoFor(cVR_MainHand);
	qc::W_SetCurrentAmmoFor (game::self (), G->TRUE_);
	// W_SetCurrentAmmoFor(cVR_OffHand);
	qc::W_SetCurrentAmmoFor (game::self (), G->cVR_OffHand);
	// bprint(sprintf("attachrec: set (guns #%g #%g #%g #%g, stowed #%g)\n", VR_AREC_Uid(0), VR_AREC_Uid(1), VR_AREC_Uid(2),
	t0 = qc::VR_AREC_Uid (0.0f);
	t1 = QI (qc::VR_AREC_Uid (1.0f));
	// VR_AREC_Uid(3), VR_AREC_Uid(4)));
	t2 = qc::VR_AREC_Uid (2.0f);
	t3 = qc::VR_AREC_Uid (3.0f);
	F (OFS_RETURN) = qc::VR_AREC_Uid (4.0f);
	bi::bprint (bi::sprintf (qstr::attachrec_set_guns_g_g_g, t0, t1, t2, t3, F (OFS_RETURN)));
	// self = oldself;
	// };
}

// vr_attach_test.qc:1176
void VR_AREC_CheckGun (Ent r, float xSlot, Str xWhere)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AREC_CheckGun);
	float t0;
	int t1 = I (77504); // (read before written on a path: the VM's slot)
	int d;
	// entity d = r.wi_attach_inst;
	d = E (r)->wi_attach_inst.ofs ();
	// VR_Test_Check(r != world && r.classname == "weapon_inst" && r.wi_uid == VR_AREC_Uid(xSlot) && r.wi_attach == VR_ATT_DAGGER &&
	t0 = r != G->world;
	if (QI (t0))
	{
		t1 = QI (QCPP_SEQ (E (r)->classname, qstr::weapon_inst));
	}
	t0 = t0 && QF (t1);
	if (QI (t0))
	{
		t1 = QI (E (r)->wi_uid);
		t1 = QI (QF (t1) == qc::VR_AREC_Uid (xSlot));
	}
	t0 = t0 && QF (t1);
	if (QI (t0))
	{
		t1 = QI (E (r)->wi_attach == G->VR_ATT_DAGGER_);
	}
	t0 = t0 && QF (t1);
	if (QI (t0))
	{
		// d.classname == "weapon_inst" && d.wi_uid == VR_AREC_Dg(xSlot),
		t1 = QI (QCPP_SEQ (E (d)->classname, qstr::weapon_inst));
	}
	t0 = t0 && QF (t1);
	if (QI (t0))
	{
		t1 = QI (E (d)->wi_uid);
		t1 = QI (QF (t1) == qc::VR_AREC_Dg (xSlot));
	}
	t0 = t0 && QF (t1);
	// xWhere, r.classname, r.wi_uid, VR_AREC_Uid(xSlot), r.wi_attach, d.wi_uid, VR_AREC_Dg(xSlot)));
	t1 = QI (qc::VR_AREC_Uid (xSlot));
	F (OFS_RETURN) = qc::VR_AREC_Dg (xSlot);
	bi::sprintf (qstr::s_the_same_record_s_g,
	             xWhere,
	             E (r)->classname.bits (),
	             E (r)->wi_uid,
	             t1,
	             E (r)->wi_attach,
	             E (d)->wi_uid,
	             F (OFS_RETURN));
	qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
	// };
}

// vr_attach_test.qc:1185
void VR_AREC_Check ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AREC_Check);
	float t1 = F (77505); // (read before written on a path: the VM's slot)
	float t4 = F (77508); // (read before written on a path: the VM's slot)
	float t2, t6;
	int p, s, b, d, t0, t3, t7;
	// entity p = VR_Player();
	p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	// entity oldself = self;
	// self = p;
	const SelfScope selfScope {Ent (p)};
	// VR_Test_BeginFlags("attachrec", VR_TEST_LOUD);
	qc::VR_Test_BeginFlags (qstr::attachrec, G->TRUE_);
	// VR_AREC_CheckGun(VRGetEntWeaponInst(p, cVR_MainHand), 0, "the main hand's nailgun");
	qc::VR_AREC_CheckGun (Ent (QI (qc::VRGetEntWeaponInst (Ent (p), G->TRUE_).bits ())), 0.0f, qstr::the_main_hand_s_nailgun);
	// VR_AREC_CheckGun(VRGetEntWeaponInst(p, cVR_OffHand), 1, "the off hand's nailgun (moved there)");
	qc::VR_AREC_CheckGun (Ent (QI (qc::VRGetEntWeaponInst (Ent (p), G->cVR_OffHand).bits ())),
	                      1.0f,
	                      qstr::the_off_hand_s_nailgun_moved);
	// VR_AREC_CheckGun(VRGetEntHolsterWeaponInst(p, QVR_HS_LEFT_HIP_HOLSTER), 2, "the holstered nailgun");
	qc::VR_AREC_CheckGun (Ent (QI (qc::VRGetEntHolsterWeaponInst (Ent (p), G->AID_LAVA_NAILS_).bits ())),
	                      2.0f,
	                      qstr::the_holstered_nailgun);
	// VR_AREC_CheckGun(vr_arec_lying.weaponinst, 3, "the lying nailgun");
	qc::VR_AREC_CheckGun (Ent (QI (E (G->vr_arec_lying)->weaponinst.bits ())), 3.0f, qstr::the_lying_nailgun);
	// entity s = vr_arec_stow.vr_ag_main_inst;
	s = E (G->vr_arec_stow)->vr_ag_main_inst.ofs ();
	// VR_Test_Check(s.classname == "weapon_inst" && s.wi_uid == VR_AREC_Uid(4),
	t0 = QI (QCPP_SEQ (E (s)->classname, qstr::weapon_inst));
	if (t0)
	{
		t1 = E (s)->wi_uid;
		t1 = t1 == qc::VR_AREC_Uid (4.0f);
	}
	t0 = QI (QF (t0) && t1);
	// sprintf("an armed grunt's stowed gun's record kept by the sweep (%s #%g, was #%g)", s.classname, s.wi_uid, VR_AREC_Uid(4)));
	F (OFS_RETURN) = qc::VR_AREC_Uid (4.0f);
	bi::sprintf (qstr::an_armed_grunt_s_stowed_gun, E (s)->classname.bits (), E (s)->wi_uid, F (OFS_RETURN));
	qc::VR_Test_Check (QF (t0), Str (QI (F (OFS_RETURN))));
	// entity b = VRGetEntHolsterWeaponInst(p, QVR_HS_RIGHT_HIP_HOLSTER);
	b = qc::VRGetEntHolsterWeaponInst (Ent (p), G->QVR_HS_RIGHT_HIP_HOLSTER_).ofs ();
	// VR_Test_Check(b.classname == "weapon_inst" && b.wi_uid > 0 && b.wi_clip == 23 && b.wi_attach == VR_ATT_DAGGER &&
	t0 = QI (QCPP_SEQ (E (b)->classname, qstr::weapon_inst));
	if (t0)
	{
		t1 = E (b)->wi_uid > 0.0f;
	}
	t0 = QI (QF (t0) && t1);
	if (t0)
	{
		t1 = E (b)->wi_clip == 23.0f;
	}
	t0 = QI (QF (t0) && t1);
	if (t0)
	{
		t1 = E (b)->wi_attach == G->VR_ATT_DAGGER_;
	}
	t0 = QI (QF (t0) && t1);
	if (t0)
	{
		// b.wi_attach_inst.wi_uid == VR_AREC_Dg(4) && b.wi_attach_inst.classname == "weapon_inst",
		t1 = E (E (b)->wi_attach_inst)->wi_uid;
		t1 = t1 == qc::VR_AREC_Dg (4.0f);
	}
	t0 = QI (QF (t0) && t1);
	if (t0)
	{
		t1 = QCPP_SEQ (E (E (b)->wi_attach_inst)->classname, qstr::weapon_inst);
	}
	t0 = QI (QF (t0) && t1);
	// b.classname, b.wi_uid, b.wi_clip, b.wi_attach, b.wi_attach_inst.wi_uid, VR_AREC_Dg(4)));
	t1 = E (b)->wi_attach_inst.bits ();
	F (OFS_RETURN) = qc::VR_AREC_Dg (4.0f);
	bi::sprintf (qstr::the_broken_record_made_a_record,
	             E (b)->classname.bits (),
	             E (b)->wi_uid,
	             E (b)->wi_clip,
	             E (b)->wi_attach,
	             E (QI (t1))->wi_uid,
	             F (OFS_RETURN));
	qc::VR_Test_Check (QF (t0), Str (QI (F (OFS_RETURN))));
	// VR_Test_Check(vr_arec_bad.wi_attach == 0 && vr_arec_bad.wi_attach_inst == world && wi_repaired >= 1,
	t0 = QI (E (G->vr_arec_bad)->wi_attach == 0.0f);
	if (t0)
	{
		t1 = E (G->vr_arec_bad)->wi_attach_inst == G->world;
	}
	t0 = QI (QF (t0) && t1);
	t0 = QI (QF (t0) && (G->wi_repaired >= 1.0f));
	// sprintf("... the entity it was keeps none of it (attachment %g; %g repaired)", vr_arec_bad.wi_attach, wi_repaired));
	bi::sprintf (qstr::the_entity_it_was_keeps_none, E (G->vr_arec_bad)->wi_attach, G->wi_repaired);
	qc::VR_Test_Check (QF (t0), Str (QI (F (OFS_RETURN))));
	// VRSetHandEmpty(p, cVR_OffHand);
	qc::VRSetHandEmpty (Ent (p), G->cVR_OffHand);
	// VR_Attach_Key(p);
	qc::VR_Attach_Key (Ent (p));
	// entity d = VRGetEntWeaponInst(p, cVR_OffHand);
	d = qc::VRGetEntWeaponInst (Ent (p), G->cVR_OffHand).ofs ();
	// VR_Test_Check(VRGetEntWeapon(p, cVR_OffHand) == WID_SWORD && d.wi_uid == VR_AREC_Dg(0) &&
	t2 = E (p)->weapon2;
	t3 = QI (((E (p)->weapon * 0.0f) + t2) == 13.0f);
	if (t3)
	{
		t4 = E (d)->wi_uid;
		t4 = t4 == qc::VR_AREC_Dg (0.0f);
	}
	t3 = QI (QF (t3) && t4);
	if (t3)
	{
		// VRGetEntWeaponInst(p, cVR_MainHand).wi_attach == 0,
		t4 = E (qc::VRGetEntWeaponInst (Ent (p), G->TRUE_))->wi_attach;
		t4 = t4 == 0.0f;
	}
	t3 = QI (QF (t3) && t4);
	// VRGetEntWeapon(p, cVR_OffHand), d.wi_uid, VR_AREC_Dg(0)));
	t6 = E (p)->weapon2;
	t7 = QI ((E (p)->weapon * 0.0f) + t6);
	F (OFS_RETURN) = qc::VR_AREC_Dg (0.0f);
	bi::sprintf (qstr::the_attach_key_takes_the_main, t7, E (d)->wi_uid, F (OFS_RETURN));
	qc::VR_Test_Check (QF (t3), Str (QI (F (OFS_RETURN))));
	// VR_Test_Verdict();
	qc::VR_Test_Verdict ();
	// self = oldself;
	// };
}

// vr_attach_test.qc:1219
void VR_AT_HolsterOne (Ent self, float xHs, float xWid, float xFlags)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT_HolsterOne);
	int p, r;
	// entity p = self;
	p = self.ofs ();
	// setHolsterWeapon(xHs, xWid);
	qc::setHolsterWeapon (self, xHs, xWid);
	// setHolsterWeaponModel(xHs, WeaponIdToModel(xWid, 0));
	qc::setHolsterWeaponModel (self, xHs, Str (QI (qc::WeaponIdToModel (xWid, 0.0f).bits ())));
	// setHolsterWeaponFlags(xHs, xFlags);
	qc::setHolsterWeaponFlags (self, xHs, xFlags);
	// entity r = WeaponInst_New(0);
	r = qc::WeaponInst_New (0.0f).ofs ();
	// r.wi_attach = VR_ATT_BAYONET;
	Ent (r).set (&qfields::wi_attach, G->TRUE_);
	// VRSetEntHolsterWeaponInst(p, xHs, r);
	qc::VRSetEntHolsterWeaponInst (Ent (p), xHs, Ent (r));
	// };
}

// vr_attach_test.qc:1230
void VR_AT_HolsterSet ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT_HolsterSet);
	int p;
	// entity p = VR_Player();
	p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	// entity oldself = self;
	// self = p; // (setHolsterWeapon reads self)
	const SelfScope selfScope {Ent (p)};
	// VRSetHandEmpty(p, cVR_MainHand);
	qc::VRSetHandEmpty (Ent (p), G->TRUE_);
	// VRSetHandEmpty(p, cVR_OffHand);
	qc::VRSetHandEmpty (Ent (p), G->cVR_OffHand);
	// p.items = p.items | IT_SHOTGUN | IT_SUPER_SHOTGUN;
	Ent (p).set (&qfields::items, (float)((int)(float)((int)E (p)->items | (int)G->TRUE_) | (int)G->VR_ATT_DAGGER_));
	// VR_AT_HolsterOne(QVR_HS_RIGHT_HIP_HOLSTER, WID_SHOTGUN, 0);
	qc::VR_AT_HolsterOne (game::self (), G->QVR_HS_RIGHT_HIP_HOLSTER_, 4.0f, 0.0f);
	// VR_AT_HolsterOne(QVR_HS_LEFT_HIP_HOLSTER, WID_SUPER_SHOTGUN, QVR_WPNFLAG_SSG_OPEN);
	qc::VR_AT_HolsterOne (game::self (), G->AID_LAVA_NAILS_, 5.0f, G->FL_MONSTER_);
	// bprint("attachholster: set\n");
	bi::bprint (qstr::attachholster_set_nl);
	// self = oldself;
	// };
}

// vr_attach_test.qc:1256
float VR_AT_EntNum (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AT_EntNum);
	float n;
	int f;
	// float n = 0;
	n = 0.0f;
	// for(entity f = world; f != e && n < 8192; f = nextent(f))
	f = G->world.ofs ();
	for (;;)
	{
		frame.loop ();
		if (!((f != e.ofs ()) && (n < 8192.0f)))
			break;
		// n++;
		n = n + 1.0f;
		// }
		f = bi::nextent (Ent (f)).ofs ();
	}
	// return n;
	return n;
}

// vr_attach_test.qc:1266
void VR_AttachMPTest_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AttachMPTest_Frame);
	float t1 = F (77525); // (read before written on a path: the VM's slot)
	float t2 = F (77526); // (read before written on a path: the VM's slot)
	float ask, who, dwho, mover, i, ternary_77521, t0, t3, t4, t7;
	int oldself, p, dself, dp, pm, near_, po, q, hol, ternary, w, mo, pp, t8;
	glm::vec3 to, look, v0;
	// float ask = cvar_hget(cvarh_vr_dm_test);
	ask = qbi::cvar_hget (G->cvarh_vr_dm_test);
	// if(ask == 25)
	if (ask == 25.0f)
	{
		// cvar_set("vr_dm_test", "0");
		bi::cvar_set (qstr::vr_dm_test, qstr::n0);
		// float who = cvar_hget(cvarh_vr_dm_test_who);
		who = qbi::cvar_hget (G->cvarh_vr_dm_test_who);
		// entity oldself = self;
		oldself = G->self.ofs ();
		// for(entity p = VR_Player(); p; p = VR_NextPlayer(p))
		p = bi::find (G->world, fld::classname, qstr::player).ofs ();
		for (;;)
		{
			frame.loop ();
			if (!p)
				break;
			// if(VR_AT_EntNum(p) == who && p.health > 0 && VRIsHandEmpty(p, cVR_OffHand) && VR_Carry_Held(p, cVR_OffHand) == world)
			t0 = qc::VR_AT_EntNum (Ent (p)) == who;
			if (QI (t0))
			{
				t1 = E (p)->health > 0.0f;
			}
			t0 = (t0 && t1) && qc::VRIsHandEmpty (Ent (p), G->cVR_OffHand);
			if (QI (t0))
			{
				I (OFS_RETURN) = qc::VR_Carry_Held (Ent (p), G->cVR_OffHand).ofs ();
				t1 = I (OFS_RETURN) == G->world.ofs ();
			}
			if (t0 && t1)
			{
				// self = p;
				G->self = Ent (p);
				// VR_AT_Bayonet(cVR_OffHand);
				qc::VR_AT_Bayonet (G->cVR_OffHand);
				// self = oldself;
				G->self = Ent (oldself);
				// bprint(sprintf("attachmp: bayonet in player %g's off hand\n", who));
				bi::bprint (bi::sprintf (qstr::attachmp_bayonet_in_player_g_s, who));
				// return;
				return;
			}
			// }
			p = bi::find (Ent (p), fld::classname, qstr::player).ofs ();
		}
		// bprint(sprintf("attachmp: no player %g with an empty off hand\n", who));
		bi::bprint (bi::sprintf (qstr::attachmp_no_player_g_with_an, who));
	}
	// if(ask == 28) // (mpsync) a dagger (Daggers as Bayonets) given into the empty off hand, as 25's bayonet
	if (ask == 28.0f)
	{
		// cvar_set("vr_dm_test", "0");
		bi::cvar_set (qstr::vr_dm_test, qstr::n0);
		// float dwho = cvar_hget(cvarh_vr_dm_test_who);
		dwho = qbi::cvar_hget (G->cvarh_vr_dm_test_who);
		// entity dself = self;
		dself = G->self.ofs ();
		// for(entity dp = VR_Player(); dp; dp = VR_NextPlayer(dp))
		dp = bi::find (G->world, fld::classname, qstr::player).ofs ();
		for (;;)
		{
			frame.loop ();
			if (!dp)
				break;
			// if(VR_AT_EntNum(dp) == dwho && dp.health > 0 && VRIsHandEmpty(dp, cVR_OffHand) && VR_Carry_Held(dp, cVR_OffHand) == world)
			t0 = qc::VR_AT_EntNum (Ent (dp)) == dwho;
			if (QI (t0))
			{
				t1 = E (dp)->health > 0.0f;
			}
			t0 = (t0 && t1) && qc::VRIsHandEmpty (Ent (dp), G->cVR_OffHand);
			if (QI (t0))
			{
				I (OFS_RETURN) = qc::VR_Carry_Held (Ent (dp), G->cVR_OffHand).ofs ();
				t1 = I (OFS_RETURN) == G->world.ofs ();
			}
			if (t0 && t1)
			{
				// self = dp;
				G->self = Ent (dp);
				// VRGiveEntWeapon(self, cVR_OffHand, WID_SWORD, VR_ADMelee_Flags(VR_SWORDKIND_DAGGER), 0);
				F (OFS_RETURN) = qc::VR_ADMelee_Flags (G->IID_EMPATHY_SHIELDS_);
				qc::VRGiveEntWeapon (G->self, G->cVR_OffHand, 13.0f, F (OFS_RETURN), 0.0f);
				// W_SetCurrentAmmo();
				qc::W_SetCurrentAmmo (game::self ());
				// self = dself;
				G->self = Ent (dself);
				// bprint(sprintf("attachmp: dagger in player %g's off hand\n", dwho));
				bi::bprint (bi::sprintf (qstr::attachmp_dagger_in_player_g_s, dwho));
				// return;
				return;
			}
			// }
			dp = bi::find (Ent (dp), fld::classname, qstr::player).ofs ();
		}
		// bprint(sprintf("attachmp: no player %g with an empty off hand\n", dwho));
		bi::bprint (bi::sprintf (qstr::attachmp_no_player_g_with_an, dwho));
	}
	// if(ask == 27)
	if (ask == 27.0f)
	{
		// cvar_set("vr_dm_test", "0");
		bi::cvar_set (qstr::vr_dm_test, qstr::n0);
		// float mover = cvar_hget(cvarh_vr_dm_test_who);
		mover = qbi::cvar_hget (G->cvarh_vr_dm_test_who);
		// vector to = [cvar_hget(cvarh_vr_dm_test_x), cvar_hget(cvarh_vr_dm_test_y), cvar_hget(cvarh_vr_dm_test_z)];
		t0 = qbi::cvar_hget (G->cvarh_vr_dm_test_x);
		t1 = qbi::cvar_hget (G->cvarh_vr_dm_test_y);
		F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_dm_test_z);
		v0.x = t0;
		v0.y = t1;
		v0.z = F (OFS_RETURN);
		to = v0;
		// for(entity pm = VR_Player(); pm; pm = VR_NextPlayer(pm))
		pm = bi::find (G->world, fld::classname, qstr::player).ofs ();
		for (;;)
		{
			frame.loop ();
			if (!pm)
				break;
			// if(VR_AT_EntNum(pm) == mover && pm.health > 0)
			t0 = qc::VR_AT_EntNum (Ent (pm)) == mover;
			if (QI (t0))
			{
				t1 = E (pm)->health > 0.0f;
			}
			if (t0 && t1)
			{
				// entity near = world;
				near_ = G->world.ofs ();
				// for(entity po = VR_Player(); po; po = VR_NextPlayer(po))
				po = bi::find (G->world, fld::classname, qstr::player).ofs ();
				for (;;)
				{
					frame.loop ();
					if (!po)
						break;
					// if(po != pm && po.health > 0 && (near == world || vlen(po.origin - to) < vlen(near.origin - to)))
					t0 = po != pm;
					if (QI (t0))
					{
						t1 = E (po)->health > 0.0f;
					}
					t0 = t0 && t1;
					if (QI (t0))
					{
						t1 = near_ == G->world.ofs ();
						if (!QI (t1))
						{
							t2 = qbi::vlen (E (po)->origin - to);
							t2 = t2 < qbi::vlen (E (near_)->origin - to);
						}
						t1 = t1 || t2;
					}
					if (t0 && t1)
					{
						// near = po;
						near_ = po;
					}
					// }
					po = bi::find (Ent (po), fld::classname, qstr::player).ofs ();
				}
				// setorigin(pm, to);
				bi::setorigin (Ent (pm), to);
				// pm.velocity = '0 0 0';
				Ent (pm).set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
				// pm.flags = pm.flags - (pm.flags & FL_ONGROUND);
				t0 = E (pm)->flags - (float)((int)E (pm)->flags & (int)G->FL_ONGROUND_);
				Ent (pm).set (&qfields::flags, t0);
				// if(near != world)
				if (near_ != G->world.ofs ())
				{
					// vector look = near.origin - to;
					look = E (near_)->origin - to;
					// look_z = 0;
					look.z = 0.0f;
					// pm.v_angle = pm.angles = vectoangles(look);
					Ent (pm).set (&qfields::angles, bi::vectoangles (look));
					Ent (pm).set (&qfields::v_angle, QV (OFS_RETURN));
					// pm.fixangle = TRUE;
					Ent (pm).set (&qfields::fixangle, G->TRUE_);
				}
				// bprint(sprintf("attachmp: player %g put at %v\n", mover, to));
				bi::bprint (bi::sprintf (qstr::attachmp_player_g_put_at_v, mover, to));
				// return;
				return;
			}
			// }
			pm = bi::find (Ent (pm), fld::classname, qstr::player).ofs ();
		}
		// bprint(sprintf("attachmp: no player %g to put\n", mover));
		bi::bprint (bi::sprintf (qstr::attachmp_no_player_g_to_put, mover));
	}
	// if(ask == 26)
	if (ask == 26.0f)
	{
		// cvar_set("vr_dm_test", "0");
		bi::cvar_set (qstr::vr_dm_test, qstr::n0);
		// for(entity q = VR_Player(); q; q = VR_NextPlayer(q))
		q = bi::find (G->world, fld::classname, qstr::player).ofs ();
		for (;;)
		{
			frame.loop ();
			if (!q)
				break;
			// string hol = "";
			hol = qstr::empty.id ();
			// for(float i = 2; i < 8; i++)
			i = 2.0f;
			for (;;)
			{
				frame.loop ();
				if (!(i < 8.0f))
					break;
				// hol = sprintf("%s%s%g", hol, i > 2 ? "," : "", VR_Attach_Of(VR_Attach_Carried(q, i)));
				if (i > 2.0f)
				{
					ternary = qstr::comma.id ();
				}
				else
				{
					ternary = qstr::empty.id ();
				}
				F (OFS_RETURN) = qc::VR_Attach_Of (Ent (QI (qc::VR_Attach_Carried (Ent (q), i).bits ())));
				hol = bi::sprintf (qstr::s_s_g, hol, ternary, F (OFS_RETURN)).id ();
				// }
				i = i + 1.0f;
			}
			// bprint(sprintf("attachmp: player ent=%g main=%g,%g off=%g,%g holsters=%s\n", VR_AT_EntNum(q), VRGetEntWeapon(q, cVR_MainHand),
			t0 = qc::VR_AT_EntNum (Ent (q));
			t1 = E (q)->weapon;
			t4 = t1 + (E (q)->weapon2 * 0.0f);
			// VR_Attach_Of(VRGetEntWeaponInst(q, cVR_MainHand)), VRGetEntWeapon(q, cVR_OffHand),
			t3 = qc::VR_Attach_Of (Ent (QI (qc::VRGetEntWeaponInst (Ent (q), G->TRUE_).bits ())));
			t7 = E (q)->weapon2;
			t8 = QI ((E (q)->weapon * 0.0f) + t7);
			// VR_Attach_Of(VRGetEntWeaponInst(q, cVR_OffHand)), hol));
			bi::bprint (
			    bi::sprintf (qstr::attachmp_player_ent_g_main_g,
			                 t0,
			                 t4,
			                 t3,
			                 t8,
			                 qc::VR_Attach_Of (Ent (QI (qc::VRGetEntWeaponInst (Ent (q), G->cVR_OffHand).bits ()))),
			                 hol));
			// }
			q = bi::find (Ent (q), fld::classname, qstr::player).ofs ();
		}
		// for(entity w = find(world, classname, "thrown_weapon"); w; w = find(w, classname, "thrown_weapon"))
		w = bi::find (G->world, fld::classname, qstr::thrown_weapon).ofs ();
		for (;;)
		{
			frame.loop ();
			if (!w)
				break;
			// VR_Attach_Of(w.weaponinst), VR_AxeStick_IsStuck(w) ? 1 : 0, vlen(w.velocity), w.origin_x, w.origin_y, w.origin_z));
			t0 = qc::VR_Attach_Of (E (w)->weaponinst);
			t3 = qc::VR_AxeStick_IsStuck (Ent (w)) != 0.0f;
			if (QI (t3))
			{
				ternary_77521 = 1.0f;
			}
			else
			{
				ternary_77521 = 0.0f;
			}
			bi::bprint (bi::sprintf (qstr::attachmp_lying_wid_g_attach_g,
			                         E (w)->weapon,
			                         t0,
			                         ternary_77521,
			                         qbi::vlen (E (w)->velocity),
			                         E (w)->origin.x,
			                         E (w)->origin.y,
			                         E (w)->origin.z));
			// }
			w = bi::find (Ent (w), fld::classname, qstr::thrown_weapon).ofs ();
		}
		// for(entity mo = nextent(world); mo; mo = nextent(mo))
		mo = bi::nextent (G->world).ofs ();
		for (;;)
		{
			frame.loop ();
			if (!mo)
				break;
			// if((mo.flags & FL_MONSTER) && mo.health > 0)
			t0 = (float)((int)E (mo)->flags & (int)G->FL_MONSTER_);
			t3 = t0 != 0.0f;
			if (QI (t3))
			{
				t3 = E (mo)->health > 0.0f;
			}
			if (t0 && t3)
			{
				// for(entity pp = VR_Player(); pp; pp = VR_NextPlayer(pp))
				pp = bi::find (G->world, fld::classname, qstr::player).ofs ();
				for (;;)
				{
					frame.loop ();
					if (!pp)
						break;
					// if(vlen(mo.origin - pp.origin) < 160)
					t0 = qbi::vlen (E (mo)->origin - E (pp)->origin) < 160.0f;
					if (QI (t0))
					{
						// bprint(sprintf("attachmp: monster ent=%g class=%s health=%g\n", VR_AT_EntNum(mo), mo.classname, mo.health));
						F (OFS_RETURN) = qc::VR_AT_EntNum (Ent (mo));
						bi::bprint (bi::sprintf (qstr::attachmp_monster_ent_g_class_s,
						                         F (OFS_RETURN),
						                         E (mo)->classname.bits (),
						                         E (mo)->health));
						// break;
						break;
					}
					// }
					pp = bi::find (Ent (pp), fld::classname, qstr::player).ofs ();
				}
			}
			// }
			mo = bi::nextent (Ent (mo)).ofs ();
		}
		// bprint(sprintf("attachmp: propshots=%g\n", vr_wfired_propshots)); // (mpsync: the shots stuck guns fired)
		bi::bprint (bi::sprintf (qstr::attachmp_propshots_g_nl, G->vr_wfired_propshots));
		// bprint("attachmp: report done\n");
		bi::bprint (qstr::attachmp_report_done_nl);
	}
	// };
}

// vr_attach_test.qc:1389
float VR_ATG_Wid (float i)
{
	const FnFrame frame (fnum::VR_ATG_Wid);
	// if(i == 0) return WID_NAILGUN;
	if (i == 0.0f)
	{
		return 6.0f;
	}
	// if(i == 1) return WID_GRENADE_LAUNCHER;
	if (i == 1.0f)
	{
		return 8.0f;
	}
	// if(i == 2) return WID_PROXIMITY_GUN;
	if (i == 2.0f)
	{
		return 9.0f;
	}
	// if(i == 3) return WID_ROCKET_LAUNCHER;
	if (i == 3.0f)
	{
		return 10.0f;
	}
	// if(i == 4) return WID_LIGHTNING;
	if (i == 4.0f)
	{
		return 11.0f;
	}
	// if(i == 5) return WID_LIGHTNING; // (the AD Plasma Gun: the lightning gun's upgrade)
	if (i == 5.0f)
	{
		return 11.0f;
	}
	// if(i == 6) return WID_GRUNTGUN;
	if (i == 6.0f)
	{
		return 15.0f;
	}
	// if(i == 7) return WID_ENFRIFLE;
	if (i == 7.0f)
	{
		return 16.0f;
	}
	// return WID_REVOLVER;
	return 31.0f;
}

// vr_attach_test.qc:1403
void VR_ATG_Give (Ent self, float i, float xOn)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ATG_Give);
	float ternary, ternary_77503;
	int p;
	// entity p = self;
	p = self.ofs ();
	// VR_EH_Give(VR_ATG_Wid(i), 0);
	qc::VR_EH_Give (self, qc::VR_ATG_Wid (i), 0.0f);
	// vr_at_rec = VRGetEntWeaponInst(p, cVR_MainHand);
	G->vr_at_rec = qc::VRGetEntWeaponInst (Ent (p), G->TRUE_);
	// vr_at_rec.wi_adup = i == 5 ? ad_IT_UPGRADE_LG : 0;
	if (i == 5.0f)
	{
		ternary = G->QVR_VRBITS0_OFFHAND_RELOADING_;
	}
	else
	{
		ternary = 0.0f;
	}
	G->vr_at_rec.set (&qfields::wi_adup, ternary);
	// p.weaponmodel = VR_Attach_HandModel(p, cVR_MainHand);
	Ent (p).set (&qfields::weaponmodel, qc::VR_Attach_HandModel (Ent (p), G->TRUE_));
	// vr_at_rec.wi_attach = xOn ? vr_at_kind : 0;
	if (xOn != 0.0f)
	{
		ternary_77503 = G->vr_at_kind;
	}
	else
	{
		ternary_77503 = 0.0f;
	}
	G->vr_at_rec.set (&qfields::wi_attach, ternary_77503);
	// p.ammo_shells = p.ammo_nails = p.ammo_rockets = p.ammo_cells = 100;
	Ent (p).set (&qfields::ammo_cells, 100.0f);
	Ent (p).set (&qfields::ammo_rockets, 100.0f);
	Ent (p).set (&qfields::ammo_nails, 100.0f);
	Ent (p).set (&qfields::ammo_shells, 100.0f);
	// vr_at_rec.wi_clip = VR_ClipSizeIn(p, cVR_MainHand);
	F (OFS_RETURN) = qc::VR_ClipSizeIn (Ent (p), G->TRUE_);
	G->vr_at_rec.set (&qfields::wi_clip, F (OFS_RETURN));
	// W_SetCurrentAmmoFor(cVR_MainHand);
	qc::W_SetCurrentAmmoFor (self, G->TRUE_);
	// VRSetAttackFinished(cVR_MainHand, 0);
	qc::VRSetAttackFinished (self, G->TRUE_, 0.0f);
	// };
}

// vr_attach_test.qc:1417
void VR_ATG_Report (Ent self, Str xWhere)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ATG_Report);
	// localcmd(sprintf("echo attachguns_mark %s %s\nvr_attach_report\n", xWhere, VR_Attach_HandModel(self, cVR_MainHand)));
	bi::localcmd (bi::sprintf (qstr::echo_attachguns_mark_s_s_nl, xWhere, qc::VR_Attach_HandModel (self, G->TRUE_).bits ()));
	// };
}

// vr_attach_test.qc:1422
void VR_ATG_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ATG_Frame);
	float t5 = F (85557); // (read before written on a path: the VM's slot)
	float u, h, ternary, hurt, ternary_77509, wid6, ternary_77512, ternary_77513, shots, hurt2, ternary_77517, delayed,
	    hs, hs2, ternary_77523, k, k2, t0, t1, t3;
	int p, w, what, ternary_77511, sw, ternary_77519, ternary_77522, oldSelf, e;
	glm::vec3 fits, v0;
	// entity p = self;
	p = G->self.ofs ();
	// float u = time - vr_at_t0;
	u = G->time - G->vr_at_t0;
	// float h = cVR_MainHand;
	h = G->TRUE_;
	// entity w = VR_EH_Blade();
	w = qc::VR_EH_Blade (game::self ()).ofs ();
	// string what = VR_Attach_HandModel(p, h);
	what = qc::VR_Attach_HandModel (Ent (p), h).id ();
	// if(u > VR_ET_GIVEUP && vr_at_s != 99)
	if ((u > G->MOVETYPE_BOUNCE_) && (G->vr_at_s != 99.0f))
	{
		// VR_Test_Check(FALSE, sprintf("timed out: gun %g state %g", vr_atg_i, vr_at_s));
		bi::sprintf (qstr::timed_out_gun_g_state_g, G->vr_atg_i, G->vr_at_s);
		qc::VR_Test_Check (G->cVR_OffHand, Str (QI (F (OFS_RETURN))));
		// VR_AT_To(99);
		qc::VR_AT_To (99.0f);
	}
	// VR_AT_HoldGrunt();
	qc::VR_AT_HoldGrunt ();
	// if(vr_at_s == 0)
	if (G->vr_at_s == 0.0f)
	{
		// setorigin(p, vr_eh_home - '0 40 0');
		bi::setorigin (Ent (p), G->vr_eh_home - glm::vec3 (0.0f, 40.0f, 0.0f));
		// p.velocity = '0 0 0';
		Ent (p).set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
		// p.flags = p.flags | FL_GODMODE;
		Ent (p).set (&qfields::flags, (float)((int)E (p)->flags | (int)G->QVR_VRBITS0_OFFHAND_RELOADING_));
		// VRSetHandEmpty(p, cVR_OffHand);
		qc::VRSetHandEmpty (Ent (p), G->cVR_OffHand);
		// VRSetHandEmpty(p, h);
		qc::VRSetHandEmpty (Ent (p), h);
		// VR_ATG_Give(vr_atg_i, FALSE);
		qc::VR_ATG_Give (game::self (), G->vr_atg_i, G->cVR_OffHand);
		// VR_AT_Attachment(cVR_OffHand);
		qc::VR_AT_Attachment (G->cVR_OffHand);
		// vr_at_count = vr_att_attached;
		G->vr_at_count = G->vr_att_attached;
		// vector fits = attachinfo(VR_Attach_HandModel(p, h), vr_at_kind, 0);
		F (OFS_PARM0) = qc::VR_Attach_HandModel (Ent (p), h).bits ();
		F (OFS_PARM1) = G->vr_at_kind;
		F (OFS_PARM2) = 0.0f;
		QCPP_BUILTIN (314105, 3, 126); // attachinfo
		fits = QV (OFS_RETURN);
		// VR_Test_Check(fits_x > 0, sprintf("%s: a bayonet fits it", VR_Attach_HandModel(p, h)));
		t0 = fits.x > 0.0f;
		I (OFS_RETURN) = qc::VR_Attach_HandModel (Ent (p), h).id ();
		bi::sprintf (qstr::s_a_bayonet_fits_it, F (OFS_RETURN));
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// localcmd("impulse 52\n");
		bi::localcmd (qstr::impulse_52_nl);
		// VR_AT_To(1);
		qc::VR_AT_To (1.0f);
		// };
		return;
	}
	// else if(vr_at_s == 1 && u > 0.1)
	t1 = u > 0.100000001f;
	if ((G->vr_at_s == 1.0f) && t1)
	{
		// VR_Test_Check(vr_at_rec.wi_attach == vr_at_kind && VR_AT_OffEmpty(p) && vr_att_attached == vr_at_count + 1,
		t0 = E (G->vr_at_rec)->wi_attach == G->vr_at_kind && qc::VR_AT_OffEmpty (Ent (p));
		if (QI (t0))
		{
			t1 = G->vr_att_attached == (G->vr_at_count + 1.0f);
		}
		t0 = t0 && t1;
		// sprintf("%s: J puts the bayonet in the off hand on", what));
		bi::sprintf (qstr::s_j_puts_the_bayonet_in, what);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// localcmd("impulse 52\n");
		bi::localcmd (qstr::impulse_52_nl);
		// VR_AT_To(2);
		qc::VR_AT_To (2.0f);
		// };
		return;
	}
	// else if(vr_at_s == 2 && u > 0.1)
	if ((G->vr_at_s == 2.0f) && (u > 0.100000001f))
	{
		// VR_Test_Check(vr_at_rec.wi_attach == 0 && VR_AT_OffHolds(p), sprintf("%s: J again takes it off into the off hand", what));
		t0 = E (G->vr_at_rec)->wi_attach == 0.0f && qc::VR_AT_OffHolds (Ent (p));
		bi::sprintf (qstr::s_j_again_takes_it_off, what);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// VR_AT_To(3);
		qc::VR_AT_To (3.0f);
		// };
		return;
	}
	// else if(vr_at_s == 3 && u > 0.3)
	if ((G->vr_at_s == 3.0f) && (u > 0.300000012f))
	{
		// localcmd("impulse 52\n");
		bi::localcmd (qstr::impulse_52_nl);
		// VR_AT_To(4);
		qc::VR_AT_To (4.0f);
		// };
		return;
	}
	// else if(vr_at_s == 4 && u > 0.3)
	if ((G->vr_at_s == 4.0f) && (u > 0.300000012f))
	{
		// VR_Test_Check(vr_at_rec.wi_attach == vr_at_kind, sprintf("%s: J: on again", what));
		t0 = E (G->vr_at_rec)->wi_attach == G->vr_at_kind;
		bi::sprintf (qstr::s_j_on_again, what);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// VR_ATG_Report("hand");
		qc::VR_ATG_Report (game::self (), qstr::hand);
		// VR_PE_Grunt(42);
		qc::VR_PE_Grunt (42.0f);
		// vr_et_m.health = VR_AT_HEALTH;
		G->vr_et_m.set (&qfields::health, G->VR_EF_HEALTH_);
		// VR_AT_To(5);
		qc::VR_AT_To (5.0f);
		// };
		return;
	}
	// else if(vr_at_s == 5 && u > 0.6)
	if ((G->vr_at_s == 5.0f) && (u > 0.600000024f))
	{
		// vr_at_health = vr_et_m != world ? vr_et_m.health : 0;
		if (G->vr_et_m != G->world)
		{
			ternary = E (G->vr_et_m)->health;
		}
		else
		{
			ternary = 0.0f;
		}
		G->vr_at_health = ternary;
		// vr_atg_2h = VRGet2HAiming(p);
		G->vr_atg_2h = !(!(float)((int)E (p)->vrbits0 & (int)G->FL_MONSTER_));
		// vr_atg_model = what;
		G->vr_atg_model = game::Str (what);
		// localcmd("vr_flat_punch v\n");
		bi::localcmd (qstr::vr_flat_punch_v_nl);
		// VR_AT_To(6);
		qc::VR_AT_To (6.0f);
		// };
		return;
	}
	// else if(vr_at_s == 6 && (w != world || u > 0.9))
	t3 = G->vr_at_s == 6.0f;
	if (QI (t3))
	{
		t5 = (w != G->world.ofs ()) || (u > 0.899999976f);
	}
	if (t3 && t5)
	{
		// float hurt = vr_et_m != world ? vr_at_health - vr_et_m.health : 0;
		if (G->vr_et_m != G->world)
		{
			ternary_77509 = G->vr_at_health - E (G->vr_et_m)->health;
		}
		else
		{
			ternary_77509 = 0.0f;
		}
		hurt = ternary_77509;
		// float wid6 = VR_ATG_Wid(vr_atg_i);
		wid6 = qc::VR_ATG_Wid (G->vr_atg_i);
		// if(wid6 == WID_GRENADE_LAUNCHER || wid6 == WID_PROXIMITY_GUN || wid6 == WID_ROCKET_LAUNCHER)
		t3 = (wid6 == 8.0f) || (wid6 == 9.0f);
		if (t3 || (wid6 == 10.0f))
		{
			// VR_Test_Check(vr_atg_2h, sprintf("%s: held in both hands as V was pressed", vr_atg_model));
			bi::sprintf (qstr::s_held_in_both_hands_as, G->vr_atg_model);
			qc::VR_Test_Check (G->vr_atg_2h, Str (QI (F (OFS_RETURN))));
		}
		// VR_Test_Check(w != world && hurt > 0 && VR_PropFire_Held(p, h) == w,
		t5 = hurt > 0.0f;
		t3 = ((w != G->world.ofs ()) && t5) && qc::VR_PropFire_Held (Ent (p), h).ofs () == w;
		// vr_atg_2h ? " (two-handed)" : "", hurt));
		if (G->vr_atg_2h != 0.0f)
		{
			ternary_77511 = qstr::two_handed.id ();
		}
		else
		{
			ternary_77511 = qstr::empty.id ();
		}
		bi::sprintf (qstr::s_v_thrusts_its_bayonet_in, G->vr_atg_model, ternary_77511, hurt);
		qc::VR_Test_Check (t3, Str (QI (F (OFS_RETURN))));
		// vr_at_w = w;
		G->vr_at_w = Ent (w);
		// VR_AT_To(w != world ? 7 : 10);
		if (w != G->world.ofs ())
		{
			ternary_77512 = 7.0f;
		}
		else
		{
			ternary_77512 = 10.0f;
		}
		qc::VR_AT_To (ternary_77512);
		// };
		return;
	}
	// else if(vr_at_s == 7 && u > 0.2)
	t5 = u > 0.200000003f;
	if ((G->vr_at_s == 7.0f) && t5)
	{
		// vr_at_count = vr_pfire_shots;
		G->vr_at_count = G->vr_pfire_shots;
		// vr_at_health = vr_et_m != world ? vr_et_m.health : 0;
		if (G->vr_et_m != G->world)
		{
			ternary_77513 = E (G->vr_et_m)->health;
		}
		else
		{
			ternary_77513 = 0.0f;
		}
		G->vr_at_health = ternary_77513;
		// VRSetAttackFinished(h, 0);
		qc::VRSetAttackFinished (game::self (), h, 0.0f);
		// VR_AT_Trigger(TRUE);
		qc::VR_AT_Trigger (G->TRUE_);
		// VR_AT_To(8);
		qc::VR_AT_To (8.0f);
		// };
		return;
	}
	// else if(vr_at_s == 8 && (vr_pfire_shots != vr_at_count || u > 0.5))
	t3 = G->vr_at_s == 8.0f;
	if (QI (t3))
	{
		t5 = (G->vr_pfire_shots != G->vr_at_count) || (u > 0.5f);
	}
	if (t3 && t5)
	{
		// VR_AT_Trigger(FALSE);
		qc::VR_AT_Trigger (G->cVR_OffHand);
		// VR_AT_To(9);
		qc::VR_AT_To (9.0f);
		// };
		return;
	}
	// else if(vr_at_s == 9 && u > 0.3)
	t5 = u > 0.300000012f;
	if ((G->vr_at_s == 9.0f) && t5)
	{
		// string sw = vr_at_w.model;
		sw = E (G->vr_at_w)->model.id ();
		// float shots = vr_pfire_shots - vr_at_count;
		shots = G->vr_pfire_shots - G->vr_at_count;
		// float hurt2 = vr_et_m != world ? vr_at_health - vr_et_m.health : 0;
		if (G->vr_et_m != G->world)
		{
			ternary_77517 = G->vr_at_health - E (G->vr_et_m)->health;
		}
		else
		{
			ternary_77517 = 0.0f;
		}
		hurt2 = ternary_77517;
		// float delayed = VR_ATG_Wid(vr_atg_i) == WID_GRENADE_LAUNCHER || VR_ATG_Wid(vr_atg_i) == WID_PROXIMITY_GUN;
		t3 = qc::VR_ATG_Wid (G->vr_atg_i) == 8.0f;
		if (!QI (t3))
		{
			t5 = qc::VR_ATG_Wid (G->vr_atg_i) == 9.0f;
		}
		delayed = t3 || t5;
		// VR_Test_Check(shots >= 1 && (hurt2 > 0 || delayed),
		t3 = shots >= 1.0f;
		if (QI (t3))
		{
			t5 = (hurt2 > 0.0f) || delayed;
		}
		t3 = t3 && t5;
		// delayed ? ", a delayed blast: not required" : ""));
		if (delayed != 0.0f)
		{
			ternary_77519 = qstr::a_delayed_blast_not_required.id ();
		}
		else
		{
			ternary_77519 = qstr::empty.id ();
		}
		bi::sprintf (qstr::s_fired_where_it_is_stuck_2, sw, shots, hurt2, ternary_77519);
		qc::VR_Test_Check (t3, Str (QI (F (OFS_RETURN))));
		// VR_AT_To(10);
		qc::VR_AT_To (10.0f);
		// };
		return;
	}
	// else if(vr_at_s == 10)
	if (G->vr_at_s == 10.0f)
	{
		// if(w != world)
		if (w != G->world.ofs ())
		{
			// VR_Embed_DropHands(w, "test");
			qc::VR_Embed_DropHands (Ent (w), qstr::test);
			// remove(w);
			bi::remove (Ent (w));
		}
		// if(vr_et_m != world)
		if (G->vr_et_m != G->world)
		{
			// remove(vr_et_m);
			bi::remove (G->vr_et_m);
			// vr_et_m = world;
			G->vr_et_m = G->world;
		}
		// VRSetHandEmpty(p, cVR_OffHand);
		qc::VRSetHandEmpty (Ent (p), G->cVR_OffHand);
		// VR_ATG_Give(vr_atg_i, FALSE);
		qc::VR_ATG_Give (game::self (), G->vr_atg_i, G->cVR_OffHand);
		// float hs = QVR_HS_RIGHT_HIP_HOLSTER;
		hs = G->QVR_HS_RIGHT_HIP_HOLSTER_;
		// setHolsterWeapon(hs, WID_FIST);
		qc::setHolsterWeapon (game::self (), hs, 0.0f);
		// setHolsterWeaponModel(hs, WeaponIdToModel(WID_FIST, 0));
		I (OFS_RETURN) = qc::WeaponIdToModel (0.0f, 0.0f).id ();
		qc::setHolsterWeaponModel (game::self (), hs, Str (QI (F (OFS_RETURN))));
		// setHolsterWeaponFlags(hs, 0);
		qc::setHolsterWeaponFlags (game::self (), hs, 0.0f);
		// VRSetEntHolsterWeaponInst(p, hs, world);
		qc::VRSetEntHolsterWeaponInst (Ent (p), hs, G->world);
		// localcmd(sprintf("echo attachguns_mark holster %s\n", VR_Attach_HandModel(p, h)));
		I (OFS_RETURN) = qc::VR_Attach_HandModel (Ent (p), h).id ();
		bi::localcmd (bi::sprintf (qstr::echo_attachguns_mark_holster_s_nl, F (OFS_RETURN)));
		// VRLetGoAtHolster(p, h, hs, VR_ATG_Wid(vr_atg_i), 0, TRUE);
		F (OFS_RETURN) = qc::VR_ATG_Wid (G->vr_atg_i);
		qc::VRLetGoAtHolster (game::self (), Ent (p), h, hs, F (OFS_RETURN), 0.0f, G->TRUE_);
		// VR_AT_To(11);
		qc::VR_AT_To (11.0f);
		// };
		return;
	}
	// else if(vr_at_s == 11 && u > 0.2)
	if ((G->vr_at_s == 11.0f) && (u > 0.200000003f))
	{
		// localcmd("vr_attach_report\n");
		bi::localcmd (qstr::vr_attach_report_nl);
		// VR_AT_To(12);
		qc::VR_AT_To (12.0f);
		// };
		return;
	}
	// else if(vr_at_s == 12 && u > 0.1)
	if ((G->vr_at_s == 12.0f) && (u > 0.100000001f))
	{
		// float hs2 = QVR_HS_RIGHT_HIP_HOLSTER;
		hs2 = G->QVR_HS_RIGHT_HIP_HOLSTER_;
		// VR_FlatHolster_Drop(hs2);
		qc::VR_FlatHolster_Drop (game::self (), hs2);
		// vr_at_w = VR_AT_Lying(vr_at_rec);
		G->vr_at_w = qc::VR_AT_Lying (G->vr_at_rec);
		// VR_Test_Check(vr_at_w != world, sprintf("%s: dropped from the holster, lying", vr_at_w != world ? vr_at_w.model : "the gun"));
		t3 = G->vr_at_w != G->world;
		if (G->vr_at_w != G->world)
		{
			ternary_77522 = E (G->vr_at_w)->model.id ();
		}
		else
		{
			ternary_77522 = qstr::the_gun.id ();
		}
		bi::sprintf (qstr::s_dropped_from_the_holster_lying, ternary_77522);
		qc::VR_Test_Check (t3, Str (QI (F (OFS_RETURN))));
		// if(vr_at_w != world)
		if (G->vr_at_w != G->world)
		{
			// localcmd(sprintf("echo attachguns_mark world %s\n", vr_at_w.model));
			bi::localcmd (bi::sprintf (qstr::echo_attachguns_mark_world_s_nl, E (G->vr_at_w)->model.bits ()));
		}
		// VR_AT_To(13);
		qc::VR_AT_To (13.0f);
		// };
		return;
	}
	// else if(vr_at_s == 13 && u > 0.4)
	if ((G->vr_at_s == 13.0f) && (u > 0.400000006f))
	{
		// localcmd("vr_attach_report\n");
		bi::localcmd (qstr::vr_attach_report_nl);
		// VR_AT_To(14);
		qc::VR_AT_To (14.0f);
		// };
		return;
	}
	// else if(vr_at_s == 14 && u > 0.1)
	if ((G->vr_at_s == 14.0f) && (u > 0.100000001f))
	{
		// if(vr_at_w != world)
		if (G->vr_at_w != G->world)
		{
			// remove(vr_at_w);
			bi::remove (G->vr_at_w);
		}
		// vr_atg_i = vr_atg_i + 1;
		G->vr_atg_i = G->vr_atg_i + 1.0f;
		// VR_AT_To(vr_atg_i < VR_ATG_COUNT ? 0 : 20);
		if (G->vr_atg_i < G->QVR_HS_RIGHT_UPPER_HOLSTER_)
		{
			ternary_77523 = 0.0f;
		}
		else
		{
			ternary_77523 = 20.0f;
		}
		qc::VR_AT_To (ternary_77523);
		// };
		return;
	}
	// else if(vr_at_s == 20)
	if (G->vr_at_s == 20.0f)
	{
		// makevectors('0 1 0' * p.v_viewangle_y);
		bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (p)->v_viewangle.y);
		// entity oldSelf = self;
		oldSelf = G->self.ofs ();
		// for(float k = 0; k < 5; k++)
		k = 0.0f;
		for (;;)
		{
			frame.loop ();
			if (!(k < 5.0f))
				break;
			// entity e = spawn();
			e = bi::spawn ().ofs ();
			// setorigin(e, oldSelf.origin + v_forward * 60 + v_right * (k - 2) * 40);
			v0 = E (oldSelf)->origin + (G->v_forward * 60.0f);
			bi::setorigin (Ent (e), v0 + ((G->v_right * (k - 2.0f)) * 40.0f));
			// vr_atg_pks[k] = e;
			qc::ArraySet_vr_atg_pks (k, e);
			// self = e;
			G->self = Ent (e);
			// if(k == 0) weapon_nailgun();
			if (k == 0.0f)
			{
				qc::weapon_nailgun (game::self ());
			}
			// if(k == 1) weapon_grenadelauncher();
			if (k == 1.0f)
			{
				qc::weapon_grenadelauncher (game::self ());
			}
			// if(k == 2) weapon_rocketlauncher();
			if (k == 2.0f)
			{
				qc::weapon_rocketlauncher (game::self ());
			}
			// if(k == 3) weapon_lightning();
			if (k == 3.0f)
			{
				qc::weapon_lightning (game::self ());
			}
			// if(k == 4) weapon_proximity_gun();
			if (k == 4.0f)
			{
				qc::weapon_proximity_gun (game::self ());
			}
			// self = oldSelf;
			G->self = Ent (oldSelf);
			// }
			k = k + 1.0f;
		}
		// localcmd("echo attachguns_mark pickup progs/g_nail.mdl progs/g_rock.mdl progs/g_rock2.mdl progs/g_light.mdl progs/g_prox.mdl\n");
		bi::localcmd (qstr::echo_attachguns_mark_pickup_progs_g);
		// VR_AT_To(21);
		qc::VR_AT_To (21.0f);
		// };
		return;
	}
	// else if(vr_at_s == 21 && u > 0.5)
	if ((G->vr_at_s == 21.0f) && (u > 0.5f))
	{
		// localcmd("vr_attach_report\n");
		bi::localcmd (qstr::vr_attach_report_nl);
		// VR_AT_To(22);
		qc::VR_AT_To (22.0f);
		// };
		return;
	}
	// else if(vr_at_s == 22 && u > 0.2)
	t5 = u > 0.200000003f;
	if ((G->vr_at_s == 22.0f) && t5)
	{
		// for(float k2 = 0; k2 < 5; k2++)
		k2 = 0.0f;
		for (;;)
		{
			frame.loop ();
			if (!(k2 < 5.0f))
				break;
			// if(vr_atg_pks[k2] != world && vr_atg_pks[k2].model != "")
			qc::ArrayGet_vr_atg_pks (k2);
			t3 = I (OFS_RETURN) != G->world.ofs ();
			if (QI (t3))
			{
				t5 = E ((qc::ArrayGet_vr_atg_pks (k2), I (OFS_RETURN)))->model.bits ();
				t5 = QCPP_SNE (QI (t5), qstr::empty);
			}
			if (t3 && t5)
			{
				// remove(vr_atg_pks[k2]);
				bi::remove (Ent (QI ((qc::ArrayGet_vr_atg_pks (k2), F (OFS_RETURN)))));
			}
			// vr_atg_pks[k2] = world;
			qc::ArraySet_vr_atg_pks (k2, G->world.ofs ());
			// }
			k2 = k2 + 1.0f;
		}
		// VR_AT_To(99);
		qc::VR_AT_To (99.0f);
		// };
		return;
	}
	// else if(vr_at_s == 99)
	if (G->vr_at_s == 99.0f)
	{
		// VR_AT_Finish();
		qc::VR_AT_Finish ();
	}
	// };
}

// vr_attach_test.qc:1645
float VR_AER_Wid (float i)
{
	const FnFrame frame (fnum::VR_AER_Wid);
	// if(i == 0) return WID_SHOTGUN;
	if (i == 0.0f)
	{
		return 4.0f;
	}
	// if(i == 1) return WID_SUPER_SHOTGUN;
	if (i == 1.0f)
	{
		return 5.0f;
	}
	// if(i == 2) return WID_NAILGUN;
	if (i == 2.0f)
	{
		return 6.0f;
	}
	// if(i >= 8) return VR_ATG_Wid(i - 7); // (the GL, prox and RL, held in both hands: bayofix, V drives them with both)
	if (i >= 8.0f)
	{
		return qc::VR_ATG_Wid (i - 7.0f);
	}
	// return VR_ATG_Wid(i + 1); // (the thunderbolt .. the revolver: test 96's; 4 the AD Plasma Gun)
	return qc::VR_ATG_Wid (i + 1.0f);
}

// vr_attach_test.qc:1654
float VR_AER_Heavy ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AER_Heavy);
	float wid, t0;
	// float wid = VR_AER_Wid(vr_atg_i);
	wid = qc::VR_AER_Wid (G->vr_atg_i);
	// return wid == WID_GRENADE_LAUNCHER || wid == WID_PROXIMITY_GUN || wid == WID_ROCKET_LAUNCHER;
	t0 = (wid == 8.0f) || (wid == 9.0f);
	return t0 || (wid == 10.0f);
}

// vr_attach_test.qc:1661
void VR_AER_Fire (Ent self, float u, Ent r)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AER_Fire);
	float want, t0;
	int p;
	// entity p = self;
	p = self.ofs ();
	// float want = u < VR_AER_FOR;
	want = u < G->VR_AER_FOR_;
	// if(want && VR_AER_Wid(vr_atg_i) == WID_REVOLVER)
	t0 = want != 0.0f;
	if (QI (t0))
	{
		t0 = qc::VR_AER_Wid (G->vr_atg_i) == 31.0f;
	}
	if (want && t0)
	{
		// want = (u - floor(u / VR_AER_PULSE) * VR_AER_PULSE) < VR_AER_ON;
		want = (u - (qbi::floor (u / G->VR_RAGDOLL_LETGO_SPARE_) * G->VR_RAGDOLL_LETGO_SPARE_)) < G->VR_COUNTER_PULSE_EVERY_;
	}
	// if(want != vr_aer_press)
	if (want != G->vr_aer_press)
	{
		// vr_aer_press = want;
		G->vr_aer_press = want;
		// VR_AT_Trigger(want);
		qc::VR_AT_Trigger (want);
	}
	// p.ammo_shells = p.ammo_nails = p.ammo_rockets = p.ammo_cells = 200;
	Ent (p).set (&qfields::ammo_cells, 200.0f);
	Ent (p).set (&qfields::ammo_rockets, 200.0f);
	Ent (p).set (&qfields::ammo_nails, 200.0f);
	Ent (p).set (&qfields::ammo_shells, 200.0f);
	// if(r != world)
	if (r != G->world)
	{
		// r.wi_clip = VR_ClipSizeOf(VR_AER_Wid(vr_atg_i), r);
		r.set (&qfields::wi_clip, qc::VR_ClipSizeOf (self, qc::VR_AER_Wid (G->vr_atg_i), r));
	}
	// };
}

// vr_attach_test.qc:1681
void VR_AER_PhaseStart (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AER_PhaseStart);
	// vr_aer_n0 = vr_wfired_shots;
	G->vr_aer_n0 = G->vr_wfired_shots;
	// vr_aer_p0 = vr_wfired_propshots;
	G->vr_aer_p0 = G->vr_wfired_propshots;
	// vr_aer_s0 = vr_lg_starts;
	G->vr_aer_s0 = G->vr_lg_starts;
	// vr_aer_fc = 0;
	G->vr_aer_fc = 0.0f;
	// vr_aer_flast = -1;
	G->vr_aer_flast = -1.0f;
	// vr_aer_press = 0;
	G->vr_aer_press = 0.0f;
	// VRSetAttackFinished(cVR_MainHand, 0);
	qc::VRSetAttackFinished (self, G->TRUE_, 0.0f);
	// };
}

// vr_attach_test.qc:1692
void VR_AER_FrameSeen (float xFrame)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AER_FrameSeen);
	// if(vr_aer_flast >= 0 && xFrame != vr_aer_flast)
	if ((G->vr_aer_flast >= 0.0f) && (xFrame != G->vr_aer_flast))
	{
		// vr_aer_fc++;
		G->vr_aer_fc = G->vr_aer_fc + 1.0f;
	}
	// vr_aer_flast = xFrame;
	G->vr_aer_flast = xFrame;
	// };
}

// vr_attach_test.qc:1701
void VR_AER_Frame ()
{
	QCPP_ENTERF (4349);
	float t8 = F (85564); // (read before written on a path: the VM's slot)
	float u, h, ternary, ternary_77506, ternary_77507, more, wid2, shots2, ternary_77511, shots, fromProp, starts, hurt,
	    ternary_77516, wid, delayed, ternary_77519, ternary_77521, t0, t4, t7;
	int p, w, what, ternary_77505, ternary_77520;
	// entity p = self;
	p = G->self.ofs ();
	// float u = time - vr_at_t0;
	u = G->time - G->vr_at_t0;
	// float h = cVR_MainHand;
	h = G->TRUE_;
	// entity w = VR_EH_Blade();
	w = qc::VR_EH_Blade (game::self ()).ofs ();
	// string what = VR_Attach_HandModel(p, h);
	what = qc::VR_Attach_HandModel (Ent (p), h).id ();
	// if(vr_aer_settle)
	if (G->vr_aer_settle != 0.0f)
	{
		// what = WeaponIdToWeaponName(VR_AER_Wid(vr_atg_i)); // (89: the hand is empty once it lets go)
		what = qc::WeaponIdToWeaponName (qc::VR_AER_Wid (G->vr_atg_i)).id ();
	}
	// if(u > VR_ET_GIVEUP && vr_at_s != 99)
	if ((u > G->MOVETYPE_BOUNCE_) && (G->vr_at_s != 99.0f))
	{
		// VR_Test_Check(FALSE, sprintf("timed out: gun %g state %g", vr_atg_i, vr_at_s));
		bi::sprintf (qstr::timed_out_gun_g_state_g, G->vr_atg_i, G->vr_at_s);
		qc::VR_Test_Check (G->cVR_OffHand, Str (QI (F (OFS_RETURN))));
		// VR_AT_To(99);
		qc::VR_AT_To (99.0f);
	}
	// VR_AT_HoldGrunt();
	qc::VR_AT_HoldGrunt ();
	// if(vr_at_s == 0)
	if (G->vr_at_s == 0.0f)
	{
		// setorigin(p, vr_eh_home - '0 40 0');
		bi::setorigin (Ent (p), G->vr_eh_home - glm::vec3 (0.0f, 40.0f, 0.0f));
		// p.velocity = '0 0 0';
		QSETV3 (p, fld::velocity, 314680, glm::vec3 (0.0f, 0.0f, 0.0f));
		// p.flags = p.flags | FL_GODMODE; // (the launchers' blasts at the grunt: VR_ATG_Frame's note)
		QSETF (p, fld::flags, 314684, (float)((int)E (p)->flags | (int)G->QVR_VRBITS0_OFFHAND_RELOADING_));
		// VRSetHandEmpty(p, cVR_OffHand);
		qc::VRSetHandEmpty (Ent (p), G->cVR_OffHand);
		// VRSetHandEmpty(p, h);
		qc::VRSetHandEmpty (Ent (p), h);
		// VR_EH_Give(VR_AER_Wid(vr_atg_i), 0);
		qc::VR_EH_Give (game::self (), qc::VR_AER_Wid (G->vr_atg_i), 0.0f);
		// vr_at_rec = VRGetEntWeaponInst(p, h);
		G->vr_at_rec = qc::VRGetEntWeaponInst (Ent (p), h);
		// vr_at_rec.wi_adup = vr_atg_i == 4 ? ad_IT_UPGRADE_LG : 0;
		if (G->vr_atg_i == 4.0f)
		{
			ternary = G->QVR_VRBITS0_OFFHAND_RELOADING_;
		}
		else
		{
			ternary = 0.0f;
		}
		QSETF (G->vr_at_rec, fld::wi_adup, 314706, ternary);
		// p.weaponmodel = VR_Attach_HandModel(p, h);
		I (OFS_RETURN) = qc::VR_Attach_HandModel (Ent (p), h).id ();
		QSETI (p, fld::weaponmodel, 314711, I (OFS_RETURN));
		// vr_at_rec.wi_attach = vr_at_kind;
		QSETF (G->vr_at_rec, fld::wi_attach, 314713, G->vr_at_kind);
		// W_SetCurrentAmmoFor(h);
		qc::W_SetCurrentAmmoFor (game::self (), h);
		// if(VR_AER_Heavy() && cvar_hget(cvarh_scratch2))
		t0 = qc::VR_AER_Heavy ();
		if (t0 != 0.0f)
		{
			F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_scratch2);
		}
		if (t0 && F (OFS_RETURN))
		{
			// VRGiveEntWeapon(p, cVR_OffHand, WID_AXE, 0, 0);
			qc::VRGiveEntWeapon (Ent (p), G->cVR_OffHand, 2.0f, 0.0f, 0.0f);
			// W_SetCurrentAmmoFor(cVR_OffHand);
			qc::W_SetCurrentAmmoFor (game::self (), G->cVR_OffHand);
		}
		// VR_PE_Grunt(42);
		qc::VR_PE_Grunt (42.0f);
		// vr_et_m.health = VR_AT_HEALTH;
		QSETF (G->vr_et_m, fld::health, 314735, G->VR_EF_HEALTH_);
		// VR_AER_Fire(VR_AER_FOR, vr_at_rec);
		qc::VR_AER_Fire (game::self (), G->VR_AER_FOR_, G->vr_at_rec);
		// VR_AT_To(1);
		qc::VR_AT_To (1.0f);
		// };
		QCPP_LEAVE ();
		return;
	}
	// else if(vr_at_s == 1 && u > 0.4)
	if ((G->vr_at_s == 1.0f) && (u > 0.400000006f))
	{
		// VR_AER_PhaseStart();
		qc::VR_AER_PhaseStart (game::self ());
		// VR_AT_To(2);
		qc::VR_AT_To (2.0f);
		// };
		QCPP_LEAVE ();
		return;
	}
	// else if(vr_at_s == 2)
	if (G->vr_at_s == 2.0f)
	{
		// VR_AER_Fire(u, vr_at_rec);
		qc::VR_AER_Fire (game::self (), u, G->vr_at_rec);
		// VR_AER_FrameSeen(VRGetWeaponFrame(h));
		qc::VR_AER_FrameSeen (
		    (E (G->self)->weaponframe * (h != G->cVR_OffHand)) + (E (G->self)->weaponframe2 * (h == G->cVR_OffHand)));
		// if(u >= VR_AER_FOR + 0.5)
		if (!(u >= 2.04999995f))
		{
			QCPP_LEAVE ();
			return;
		}
		// vr_aer_shots = vr_wfired_shots - vr_aer_n0;
		G->vr_aer_shots = G->vr_wfired_shots - G->vr_aer_n0;
		// vr_aer_frames = vr_aer_fc;
		G->vr_aer_frames = G->vr_aer_fc;
		// vr_aer_starts = vr_lg_starts - vr_aer_s0;
		G->vr_aer_starts = G->vr_lg_starts - G->vr_aer_s0;
		// vr_aer_starts));
		bi::dprint (
		    bi::sprintf (qstr::embedrate_s_in_the_hand_g, what, G->vr_aer_shots, G->vr_aer_frames, G->vr_aer_starts));
		// if(vr_et_m != world)
		if (G->vr_et_m != G->world)
		{
			// remove(vr_et_m); // (a fresh grunt to stab: the shots' pain frames may have it bent off the thrust's line)
			bi::remove (G->vr_et_m);
		}
		// VR_PE_Grunt(42);
		qc::VR_PE_Grunt (42.0f);
		// vr_et_m.health = VR_AT_HEALTH;
		QSETF (G->vr_et_m, fld::health, 314783, G->VR_EF_HEALTH_);
		// VR_AT_To(6);
		qc::VR_AT_To (6.0f);
		// };
		QCPP_LEAVE ();
		return;
	}
	// else if(vr_at_s == 6 && u > 0.6)
	if ((G->vr_at_s == 6.0f) && (u > 0.600000024f))
	{
		// if(VR_AER_Heavy())
		t4 = qc::VR_AER_Heavy () != 0.0f;
		if (QI (t4))
		{
			// VR_Test_Check(VRGet2HAiming(p) == !cvar_hget(cvarh_scratch2), sprintf("%s: held in %s hands as V is pressed", what,
			t7 = !(!(float)((int)E (p)->vrbits0 & (int)G->FL_MONSTER_));
			t8 = !qbi::cvar_hget (G->cvarh_scratch2);
			t7 = t7 == t8;
			// cvar_hget(cvarh_scratch2) ? "one of its" : "both"));
			t8 = qbi::cvar_hget (G->cvarh_scratch2) != 0.0f;
			if (QI (t8))
			{
				ternary_77505 = qstr::one_of_its.id ();
			}
			else
			{
				ternary_77505 = qstr::both.id ();
			}
			bi::sprintf (qstr::s_held_in_s_hands_as, what, ternary_77505);
			qc::VR_Test_Check (t7, Str (QI (F (OFS_RETURN))));
		}
		// localcmd("vr_flat_punch v\n");
		bi::localcmd (qstr::vr_flat_punch_v_nl);
		// VR_AT_To(3);
		qc::VR_AT_To (3.0f);
		// };
		QCPP_LEAVE ();
		return;
	}
	// else if(vr_at_s == 3 && (w != world || u > 0.9))
	t7 = G->vr_at_s == 3.0f;
	if (QI (t7))
	{
		t8 = (w != G->world.ofs ()) || (u > 0.899999976f);
	}
	if (t7 && t8)
	{
		// VR_Test_Check(w != world && VR_PropFire_Held(p, h) == w, sprintf("%s: V sticks it, the hand drives it", what));
		t7 = w != G->world.ofs ();
		if (QI (t7))
		{
			t8 = qc::VR_PropFire_Held (Ent (p), h).ofs () == w;
		}
		t7 = t7 && t8;
		bi::sprintf (qstr::s_v_sticks_it_the_hand, what);
		qc::VR_Test_Check (t7, Str (QI (F (OFS_RETURN))));
		// vr_at_w = w;
		G->vr_at_w = Ent (w);
		// VR_AT_To(w != world ? (vr_aer_settle ? 20 : 4) : 10);
		if (w != G->world.ofs ())
		{
			if (G->vr_aer_settle != 0.0f)
			{
				ternary_77506 = 20.0f;
			}
			else
			{
				ternary_77506 = 4.0f;
			}
			ternary_77507 = ternary_77506;
		}
		else
		{
			ternary_77507 = 10.0f;
		}
		qc::VR_AT_To (ternary_77507);
		// };
		QCPP_LEAVE ();
		return;
	}
	// else if(vr_at_s == 20 && u > 0.3)
	if ((G->vr_at_s == 20.0f) && (u > 0.300000012f))
	{
		// VR_AER_Fire(0, vr_at_w.weaponinst);
		qc::VR_AER_Fire (game::self (), 0.0f, Ent (QI (E (G->vr_at_w)->weaponinst.bits ())));
		// if(vr_at_w.frame != 0)
		if (E (G->vr_at_w)->frame != 0.0f)
		{
			// vr_aer_n0 = vr_wfired_shots;
			G->vr_aer_n0 = G->vr_wfired_shots;
			// vr_aer_s0 = vr_pfire_settles;
			G->vr_aer_s0 = G->vr_pfire_settles;
			// vr_aer_fc = 0;
			G->vr_aer_fc = 0.0f;
			// vr_aer_flast = vr_at_w.frame;
			G->vr_aer_flast = E (G->vr_at_w)->frame;
			// dprint(sprintf("embedsettle: %s let go of on its frame %g\n", what, vr_at_w.frame));
			bi::dprint (bi::sprintf (qstr::embedsettle_s_let_go_of_on, what, E (G->vr_at_w)->frame));
			// VR_Embed_DropHands(vr_at_w, "test");
			qc::VR_Embed_DropHands (G->vr_at_w, qstr::test);
			// VR_AT_To(21);
			qc::VR_AT_To (21.0f);
			// else if(u > 1.8)
			QCPP_LEAVE ();
			return;
		}
		if (!(u > 1.79999995f))
		{
			QCPP_LEAVE ();
			return;
		}
		// VR_Test_Check(FALSE, sprintf("%s: the stuck gun fired (its frame %g)", what, vr_at_w.frame));
		bi::sprintf (qstr::s_the_stuck_gun_fired_its, what, E (G->vr_at_w)->frame);
		qc::VR_Test_Check (G->cVR_OffHand, Str (QI (F (OFS_RETURN))));
		// VR_AT_To(10);
		qc::VR_AT_To (10.0f);
		// };
		QCPP_LEAVE ();
		return;
	}
	// else if(vr_at_s == 21)
	if (G->vr_at_s == 21.0f)
	{
		// VR_AER_Fire(0, vr_at_w.weaponinst);
		qc::VR_AER_Fire (game::self (), 0.0f, Ent (QI (E (G->vr_at_w)->weaponinst.bits ())));
		// VR_AER_FrameSeen(vr_at_w.frame);
		qc::VR_AER_FrameSeen (E (G->vr_at_w)->frame);
		// if(vr_at_w.frame == 0 || u > 1.2)
		if (!((E (G->vr_at_w)->frame == 0.0f) || (u > 1.20000005f)))
		{
			QCPP_LEAVE ();
			return;
		}
		// float more = vr_wfired_shots - vr_aer_n0;
		more = G->vr_wfired_shots - G->vr_aer_n0;
		// float wid2 = VR_AER_Wid(vr_atg_i);
		wid2 = qc::VR_AER_Wid (G->vr_atg_i);
		// float shots2 = wid2 == WID_SHOTGUN || wid2 == WID_SUPER_SHOTGUN;
		shots2 = (wid2 == 4.0f) || (wid2 == 5.0f);
		// vr_aer_fc, vr_pfire_settles - vr_aer_s0, more));
		bi::dprint (
		    bi::sprintf (qstr::embedsettle_s_at_rest_in_g, what, u, G->vr_aer_fc, G->vr_pfire_settles - G->vr_aer_s0, more));
		// VR_Test_Check(vr_at_w.frame == 0, sprintf("%s let go of mid-animation: back at rest (frame %g, %g s)", what,
		t7 = E (G->vr_at_w)->frame == 0.0f;
		// vr_at_w.frame, u));
		bi::sprintf (qstr::s_let_go_of_mid_animation, what, E (G->vr_at_w)->frame, u);
		qc::VR_Test_Check (t7, Str (QI (F (OFS_RETURN))));
		// VR_Test_Check(more == 0, sprintf("%s let go of, the trigger held: nothing more fires (%g)", what, more));
		t7 = more == 0.0f;
		bi::sprintf (qstr::s_let_go_of_the_trigger, what, more);
		qc::VR_Test_Check (t7, Str (QI (F (OFS_RETURN))));
		// VR_Test_Check(!shots2 || vr_aer_fc >= 4, sprintf("%s: its shot's frames run out on it (%g changes)", what, vr_aer_fc));
		t7 = (!shots2) || (G->vr_aer_fc >= 4.0f);
		bi::sprintf (qstr::s_its_shot_s_frames_run, what, G->vr_aer_fc);
		qc::VR_Test_Check (t7, Str (QI (F (OFS_RETURN))));
		// VR_Test_Check(VR_PropFire_Held(p, h) == world, sprintf("%s: the hand let go of it", what));
		I (OFS_RETURN) = qc::VR_PropFire_Held (Ent (p), h).ofs ();
		t7 = I (OFS_RETURN) == G->world.ofs ();
		bi::sprintf (qstr::s_the_hand_let_go_of, what);
		qc::VR_Test_Check (t7, Str (QI (F (OFS_RETURN))));
		// VR_AT_To(10);
		qc::VR_AT_To (10.0f);
		// };
		QCPP_LEAVE ();
		return;
	}
	// else if(vr_at_s == 4 && u > 0.3)
	t8 = u > 0.300000012f;
	if ((G->vr_at_s == 4.0f) && t8)
	{
		// VR_AER_PhaseStart();
		qc::VR_AER_PhaseStart (game::self ());
		// vr_at_health = vr_et_m != world ? vr_et_m.health : 0;
		if (G->vr_et_m != G->world)
		{
			ternary_77511 = E (G->vr_et_m)->health;
		}
		else
		{
			ternary_77511 = 0.0f;
		}
		G->vr_at_health = ternary_77511;
		// VR_AT_To(5);
		qc::VR_AT_To (5.0f);
		// };
		QCPP_LEAVE ();
		return;
	}
	// else if(vr_at_s == 5)
	if (G->vr_at_s == 5.0f)
	{
		// VR_AER_Fire(u, vr_at_w.weaponinst);
		qc::VR_AER_Fire (game::self (), u, Ent (QI (E (G->vr_at_w)->weaponinst.bits ())));
		// VR_AER_FrameSeen(vr_at_w.frame);
		qc::VR_AER_FrameSeen (E (G->vr_at_w)->frame);
		// if(u >= VR_AER_FOR + 0.5)
		if (!(u >= 2.04999995f))
		{
			QCPP_LEAVE ();
			return;
		}
		// float shots = vr_wfired_shots - vr_aer_n0;
		shots = G->vr_wfired_shots - G->vr_aer_n0;
		// float fromProp = vr_wfired_propshots - vr_aer_p0;
		fromProp = G->vr_wfired_propshots - G->vr_aer_p0;
		// float starts = vr_lg_starts - vr_aer_s0;
		starts = G->vr_lg_starts - G->vr_aer_s0;
		// float hurt = vr_et_m != world ? vr_at_health - vr_et_m.health : 0;
		if (G->vr_et_m != G->world)
		{
			ternary_77516 = G->vr_at_health - E (G->vr_et_m)->health;
		}
		else
		{
			ternary_77516 = 0.0f;
		}
		hurt = ternary_77516;
		// float wid = VR_AER_Wid(vr_atg_i);
		wid = qc::VR_AER_Wid (G->vr_atg_i);
		// float delayed = wid == WID_GRENADE_LAUNCHER || wid == WID_PROXIMITY_GUN;
		t8 = wid == 9.0f;
		delayed = (wid == 8.0f) || t8;
		// what, shots, fromProp, vr_aer_fc, starts, hurt));
		bi::dprint (bi::sprintf (qstr::embedrate_s_stuck_g_shots_g, what, shots, fromProp, G->vr_aer_fc, starts, hurt));
		// VR_Test_Check(vr_aer_shots >= 1 && fabs(shots - vr_aer_shots) <= vr_aer_shots * 0.05,
		t7 = G->vr_aer_shots >= 1.0f && qbi::fabs (shots - G->vr_aer_shots) <= (G->vr_aer_shots * 0.0500000007f);
		// sprintf("%s stuck: fires as fast as in the hand (%g shots, %g in the hand)", what, shots, vr_aer_shots));
		bi::sprintf (qstr::s_stuck_fires_as_fast_as, what, shots, G->vr_aer_shots);
		qc::VR_Test_Check (t7, Str (QI (F (OFS_RETURN))));
		// VR_Test_Check(shots >= 1 && fromProp == shots,
		t8 = fromProp == shots;
		t7 = (shots >= 1.0f) && t8;
		// sprintf("%s stuck: every shot's flash and effects on the prop (%g of %g)", what, fromProp, shots));
		bi::sprintf (qstr::s_stuck_every_shot_s_flash, what, fromProp, shots);
		qc::VR_Test_Check (t7, Str (QI (F (OFS_RETURN))));
		// VR_Test_Check(vr_aer_frames == 0 ? TRUE : fabs(vr_aer_fc - vr_aer_frames) <= max(1, vr_aer_frames * 0.1),
		if (G->vr_aer_frames == 0.0f)
		{
			ternary_77519 = G->TRUE_;
		}
		else
		{
			F (OFS_RETURN) = qbi::fabs (G->vr_aer_fc - G->vr_aer_frames);
			F (OFS_PARM0) = 1.0f;
			F (OFS_PARM1) = G->vr_aer_frames * 0.100000001f;
			t7 = F (OFS_RETURN);
			QCPP_BUILTIN (315049, 2, 58); // max
			ternary_77519 = t7 <= F (OFS_RETURN);
			// sprintf("%s stuck: its frames go on as in the hand (%g changes, %g in the hand)", what, vr_aer_fc, vr_aer_frames));
		}
		bi::sprintf (qstr::s_stuck_its_frames_go_on, what, G->vr_aer_fc, G->vr_aer_frames);
		qc::VR_Test_Check (ternary_77519, Str (QI (F (OFS_RETURN))));
		// VR_Test_Check(starts == vr_aer_starts && (wid != WID_LIGHTNING || vr_atg_i == 4 || starts == 1),
		t7 = starts == G->vr_aer_starts;
		if (QI (t7))
		{
			t8 = (wid != 11.0f) || (G->vr_atg_i == 4.0f);
			t8 = t8 || (starts == 1.0f);
		}
		t7 = t7 && t8;
		// sprintf("%s stuck: its start sound as in the hand (%g, %g in the hand)", what, starts, vr_aer_starts));
		bi::sprintf (qstr::s_stuck_its_start_sound_as, what, starts, G->vr_aer_starts);
		qc::VR_Test_Check (t7, Str (QI (F (OFS_RETURN))));
		// VR_Test_Check(hurt > 0 || delayed, sprintf("%s stuck: the grunt hurt (%g%s)", what, hurt, delayed ? ", a delayed blast: not required" : ""));
		t7 = (hurt > 0.0f) || delayed;
		if (delayed != 0.0f)
		{
			ternary_77520 = qstr::a_delayed_blast_not_required.id ();
		}
		else
		{
			ternary_77520 = qstr::empty.id ();
		}
		bi::sprintf (qstr::s_stuck_the_grunt_hurt_g, what, hurt, ternary_77520);
		qc::VR_Test_Check (t7, Str (QI (F (OFS_RETURN))));
		// VR_AT_To(10);
		qc::VR_AT_To (10.0f);
		// };
		QCPP_LEAVE ();
		return;
	}
	// else if(vr_at_s == 10)
	if (G->vr_at_s == 10.0f)
	{
		// if(w != world)
		if (w != G->world.ofs ())
		{
			// VR_Embed_DropHands(w, "test");
			qc::VR_Embed_DropHands (Ent (w), qstr::test);
			// remove(w);
			bi::remove (Ent (w));
			// else if(vr_aer_settle && vr_at_w != world && vr_at_w.model != string_null)
		}
		else
		{
			t7 = G->vr_aer_settle && (G->vr_at_w != G->world);
			if (QI (t7))
			{
				t8 = QCPP_SNE (E (G->vr_at_w)->model, G->string_null);
			}
			if (t7 && t8)
			{
				// remove(vr_at_w); // (89: let go of, still stuck)
				bi::remove (G->vr_at_w);
			}
			// vr_at_w = world;
		}
		G->vr_at_w = G->world;
		// if(vr_et_m != world)
		if (G->vr_et_m != G->world)
		{
			// remove(vr_et_m);
			bi::remove (G->vr_et_m);
			// vr_et_m = world;
			G->vr_et_m = G->world;
		}
		// VRSetHandEmpty(p, cVR_OffHand);
		qc::VRSetHandEmpty (Ent (p), G->cVR_OffHand);
		// vr_atg_i = vr_atg_i + 1;
		G->vr_atg_i = G->vr_atg_i + 1.0f;
		// VR_AT_To((vr_atg_i < VR_AER_COUNT && vr_atg_i < vr_aer_to) ? 0 : 99);
		if ((G->vr_atg_i < G->IID_WETSUIT_) && (G->vr_atg_i < G->vr_aer_to))
		{
			ternary_77521 = 0.0f;
		}
		else
		{
			ternary_77521 = 99.0f;
		}
		qc::VR_AT_To (ternary_77521);
		// };
		QCPP_LEAVE ();
		return;
	}
	// else if(vr_at_s == 99)
	if (G->vr_at_s == 99.0f)
	{
		// VR_AT_Finish();
		qc::VR_AT_Finish ();
	}
	// };
	QCPP_LEAVE ();
	return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ArraySet_vr_atg_pks ()
{
	float* const qg = qcvm->globals;
	qc::ArraySet_vr_atg_pks (F (OFS_PARM0), I (OFS_PARM1));
	QCPP_DONEG ();
}
void ArrayGet_vr_atg_pks ()
{
	float* const qg = qcvm->globals;
	qc::ArrayGet_vr_atg_pks (F (OFS_PARM0));
}
void VR_AT_To ()
{
	float* const qg = qcvm->globals;
	qc::VR_AT_To (F (OFS_PARM0));
	QCPP_DONEG ();
}
void VR_AT_Bayonet ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_AT_Bayonet (F (OFS_PARM0)).ofs ();
}
void VR_AT_Name ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_AT_Name ().id ();
}
void VR_AT_Attachment ()
{
	float* const qg = qcvm->globals;
	qc::VR_AT_Attachment (F (OFS_PARM0));
	QCPP_DONEG ();
}
void VR_AT_OffHolds ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AT_OffHolds (Ent (I (OFS_PARM0)));
}
void VR_AT_OffEmpty ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AT_OffEmpty (Ent (I (OFS_PARM0)));
}
void VR_AT_SnapGap ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AT_SnapGap (Ent (I (OFS_PARM0)));
}
void VR_AT_Give ()
{
	float* const qg = qcvm->globals;
	qc::VR_AT_Give (game::self (), F (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void VR_AT_Finish ()
{
	float* const qg = qcvm->globals;
	qc::VR_AT_Finish ();
	QCPP_DONEG ();
}
void VR_AT_Snap ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AT_Snap (game::self ());
}
void VR_AT_TipCheck ()
{
	float* const qg = qcvm->globals;
	qc::VR_AT_TipCheck (game::self (), Str (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_AT_Lying ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_AT_Lying (Ent (I (OFS_PARM0))).ofs ();
}
void VR_AT_Begin ()
{
	float* const qg = qcvm->globals;
	qc::VR_AT_Begin (F (OFS_PARM0));
	QCPP_DONEG ();
}
void VR_AT_ShotCheck ()
{
	float* const qg = qcvm->globals;
	qc::VR_AT_ShotCheck (Str (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_AT_HudCheck ()
{
	float* const qg = qcvm->globals;
	qc::VR_AT_HudCheck (game::self (), Str (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_AT_HeldProbe ()
{
	float* const qg = qcvm->globals;
	qc::VR_AT_HeldProbe (game::self ());
	QCPP_DONEG ();
}
void VR_AT_Trigger ()
{
	float* const qg = qcvm->globals;
	qc::VR_AT_Trigger (F (OFS_PARM0));
	QCPP_DONEG ();
}
void VR_AT_HoldGrunt ()
{
	float* const qg = qcvm->globals;
	qc::VR_AT_HoldGrunt ();
	QCPP_DONEG ();
}
void VR_AT_Frame ()
{
	float* const qg = qcvm->globals;
	qc::VR_AT_Frame ();
	QCPP_DONEG ();
}
void VR_AT_FlatFrame ()
{
	float* const qg = qcvm->globals;
	qc::VR_AT_FlatFrame ();
	QCPP_DONEG ();
}
void VR_AT_MountGap ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AT_MountGap (Ent (I (OFS_PARM0)));
}
void VR_AT_PressJ ()
{
	float* const qg = qcvm->globals;
	qc::VR_AT_PressJ (game::self (), F (OFS_PARM0));
	QCPP_DONEG ();
}
void VR_AT_ArrivalCheck ()
{
	float* const qg = qcvm->globals;
	qc::VR_AT_ArrivalCheck (game::self (), Str (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_AT_AnimFrame ()
{
	float* const qg = qcvm->globals;
	qc::VR_AT_AnimFrame ();
	QCPP_DONEG ();
}
void VR_AT_PersistSet ()
{
	float* const qg = qcvm->globals;
	qc::VR_AT_PersistSet ();
	QCPP_DONEG ();
}
void VR_AT_PersistCheck ()
{
	float* const qg = qcvm->globals;
	qc::VR_AT_PersistCheck ();
	QCPP_DONEG ();
}
void VR_AREC_Uid ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AREC_Uid (F (OFS_PARM0));
}
void VR_AREC_Dg ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AREC_Dg (F (OFS_PARM0));
}
void VR_AREC_Note ()
{
	float* const qg = qcvm->globals;
	qc::VR_AREC_Note (F (OFS_PARM0), F (OFS_PARM1), F (OFS_PARM2));
	QCPP_DONEG ();
}
void VR_AREC_DaggerGun ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_AREC_DaggerGun (Ent (I (OFS_PARM0)), F (OFS_PARM1), F (OFS_PARM2)).ofs ();
}
void VR_AREC_Set ()
{
	float* const qg = qcvm->globals;
	qc::VR_AREC_Set ();
	QCPP_DONEG ();
}
void VR_AREC_CheckGun ()
{
	float* const qg = qcvm->globals;
	qc::VR_AREC_CheckGun (Ent (I (OFS_PARM0)), F (OFS_PARM1), Str (I (OFS_PARM2)));
	QCPP_DONEG ();
}
void VR_AREC_Check ()
{
	float* const qg = qcvm->globals;
	qc::VR_AREC_Check ();
	QCPP_DONEG ();
}
void VR_AT_HolsterOne ()
{
	float* const qg = qcvm->globals;
	qc::VR_AT_HolsterOne (game::self (), F (OFS_PARM0), F (OFS_PARM1), F (OFS_PARM2));
	QCPP_DONEG ();
}
void VR_AT_HolsterSet ()
{
	float* const qg = qcvm->globals;
	qc::VR_AT_HolsterSet ();
	QCPP_DONEG ();
}
void VR_AT_EntNum ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AT_EntNum (Ent (I (OFS_PARM0)));
}
void VR_AttachMPTest_Frame ()
{
	float* const qg = qcvm->globals;
	qc::VR_AttachMPTest_Frame ();
	QCPP_DONEG ();
}
void VR_ATG_Wid ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_ATG_Wid (F (OFS_PARM0));
}
void VR_ATG_Give ()
{
	float* const qg = qcvm->globals;
	qc::VR_ATG_Give (game::self (), F (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void VR_ATG_Report ()
{
	float* const qg = qcvm->globals;
	qc::VR_ATG_Report (game::self (), Str (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_ATG_Frame ()
{
	float* const qg = qcvm->globals;
	qc::VR_ATG_Frame ();
	QCPP_DONEG ();
}
void VR_AER_Wid ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AER_Wid (F (OFS_PARM0));
}
void VR_AER_Heavy ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AER_Heavy ();
}
void VR_AER_Fire ()
{
	float* const qg = qcvm->globals;
	qc::VR_AER_Fire (game::self (), F (OFS_PARM0), Ent (I (OFS_PARM1)));
	QCPP_DONEG ();
}
void VR_AER_PhaseStart ()
{
	float* const qg = qcvm->globals;
	qc::VR_AER_PhaseStart (game::self ());
	QCPP_DONEG ();
}
void VR_AER_FrameSeen ()
{
	float* const qg = qcvm->globals;
	qc::VR_AER_FrameSeen (F (OFS_PARM0));
	QCPP_DONEG ();
}
void VR_AER_Frame ()
{
	float* const qg = qcvm->globals;
	qc::VR_AER_Frame ();
	QCPP_DONEG ();
}
} // namespace qct

#endif // QVR_TESTS
