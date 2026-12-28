// vr_attach_test.cpp -- the game code of QuakeC's vr_attach_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "game_entry.h"
#include "game_consts.h"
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
#include "vr/vr_weapon_ids.h"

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


// vr_attach_test.qc:44
void VR_AT_To (float xS)
{
	QCPP_FN (VR_AT_To);
	G->vr_at_s = xS;
	G->vr_at_t0 = G->time;
	G->vr_at_n = 0.0f;
}

// vr_attach_test.qc:52
Ent VR_AT_Bayonet (float xHand)
{
	QCPP_FN (VR_AT_Bayonet);
	int e = bi::spawn ().ofs ();
	bi::setorigin (Ent (e),
	               (E (G->self)->handpos * float (xHand != qk::cVR_OffHand)) +
	                   (E (G->self)->offhandpos * float (xHand == qk::cVR_OffHand)));
	{
		const SelfScope selfScope {Ent (e)};
		qc::vr_bayonet (game::self ());
	}
	bi::setorigin (Ent (e),
	               (E (G->self)->handpos * float (xHand != qk::cVR_OffHand)) +
	                   (E (G->self)->offhandpos * float (xHand == qk::cVR_OffHand)));
	qc::VR_Carry_Start (G->self, xHand, Ent (e));
	return Ent (e);
}

// vr_attach_test.qc:71
Str VR_AT_Name ()
{
	QCPP_FN (VR_AT_Name);
	int ternary, ternary_77500, ternary_77501, ternary_77502, ternary_77503;
	if (G->vr_at_guns != 0.0f)
	{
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
	if (G->vr_at_anim != 0.0f)
	{
		if (G->vr_at_kind == qk::VR_ATT_DAGGER)
		{
			ternary_77501 = qstr::attachanimdagger.id ();
			return Str (ternary_77501);
		}
		ternary_77501 = qstr::attachanim.id ();
		return Str (ternary_77501);
	}
	if (G->vr_at_kind == qk::VR_ATT_DAGGER)
	{
		if (G->vr_at_flat != 0.0f)
		{
			ternary_77502 = qstr::attachdaggerflat.id ();
			return Str (ternary_77502);
		}
		ternary_77502 = qstr::attachdagger.id ();
		return Str (ternary_77502);
	}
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
	QCPP_FN (VR_AT_Attachment);
	if (G->vr_at_kind == qk::VR_ATT_DAGGER)
	{
		float t90 = qc::VR_ADMelee_Flags (qk::VR_SWORDKIND_DAGGER);
		qc::VRGiveEntWeapon (G->self, xHand, WID_SWORD, t90, 0.0f);
		G->vr_at_dg = qc::VRGetEntWeaponInst (G->self, xHand);
		qc::W_SetCurrentAmmo (game::self ());
		return;
	}
	qc::VR_AT_Bayonet (xHand);
}

// vr_attach_test.qc:102
float VR_AT_OffHolds (Ent p)
{
	QCPP_FN (VR_AT_OffHolds);
	int t7 = I (85408); // (read before written on a path: the VM's slot)
	if (G->vr_at_kind == qk::VR_ATT_DAGGER)
	{
		// return VRGetEntWeapon(p, cVR_OffHand) == WID_SWORD && VR_ADMelee_Kind(VRGetEntWeaponFlags(p, cVR_OffHand)) == VR_SWORDKIND_DAGGER &&
		int t3 = QI (((E (p)->weapon * 0.0f) + E (p)->weapon2) == 13.0f);
		if (t3)
		{
			float t90 = qc::VR_ADMelee_Kind ((E (p)->weaponflags * 0.0f) + E (p)->weaponflags2);
			t7 = QI (t90 == qk::VR_SWORDKIND_DAGGER);
		}
		t3 = QI (QF (t3) && QF (t7));
		if (t3)
		{
			// (the same dagger: its record kept on the gun)
			int t91 = qc::VRGetEntWeaponInst (p, qk::cVR_OffHand).ofs ();
			t7 = QI (t91 == G->vr_at_dg.ofs ());
		}
		return QF (t3) && QF (t7) && (G->vr_at_dg != G->world);
	}
	int c = qc::VR_Carry_Held (p, qk::cVR_OffHand).ofs ();
	return (c != G->world.ofs ()) && QCPP_SEQ (E (c)->classname, qstr::vr_bayonet);
}

// vr_attach_test.qc:112
float VR_AT_OffEmpty (Ent p)
{
	QCPP_FN (VR_AT_OffEmpty);
	I (OFS_RETURN) = qc::VR_Carry_Held (p, qk::cVR_OffHand).ofs ();
	return (I (OFS_RETURN) == G->world.ofs ()) &&
	       (G->vr_at_kind != qk::VR_ATT_DAGGER || qc::VRIsHandEmpty (p, qk::cVR_OffHand));
}

// vr_attach_test.qc:119
float VR_AT_SnapGap (Ent p)
{
	QCPP_FN (VR_AT_SnapGap);
	glm::vec3 v0;
	if (G->vr_at_kind == qk::VR_ATT_DAGGER)
	{
		if (qc::VR_AT_OffHolds (p) != 0.0f)
		{
			v0 = qc::VR_Attach_MuzzleOf (p, qk::cVR_OffHand);
			return qbi::vlen (v0 - qc::VR_Attach_HandPoint (p, qk::cVR_MainHand, G->vr_at_kind, 2.0f));
		}
		return -1.0f;
	}
	int c = qc::VR_Carry_Held (p, qk::cVR_OffHand).ofs ();
	if (c != G->world.ofs ())
	{
		v0 = E (c)->origin;
		return qbi::vlen (v0 - qc::VR_Attach_HandPoint (p, qk::cVR_MainHand, G->vr_at_kind, 1.0f));
	}
	return -1.0f;
}

// vr_attach_test.qc:130
void VR_AT_Give (Ent self, float xWid, float xOn)
{
	QCPP_FN (VR_AT_Give);
	qc::VR_EH_Give (self, xWid, 0.0f);
	G->vr_at_rec = qc::VRGetEntWeaponInst (self, qk::cVR_MainHand);
	G->vr_at_rec.set (&qfields::wi_attach, xOn != 0.0f ? G->vr_at_kind : 0.0f);
	self.set (&qfields::ammo_shells, 60.0f);
	float t90 = qc::VR_ClipSizeIn (self, qk::cVR_MainHand);
	G->vr_at_rec.set (&qfields::wi_clip, t90);
	qc::W_SetCurrentAmmoFor (self, qk::cVR_MainHand);
	qc::VRSetAttackFinished (self, qk::cVR_MainHand, 0.0f);
}

// vr_attach_test.qc:141
void VR_AT_Finish ()
{
	QCPP_FN (VR_AT_Finish);
	bi::localcmd (qstr::grabmain_nl_graboff_nl_attack_nl);
	if (!QI (G->vr_at_flat))
	{
		bi::localcmd (qstr::vr_mock_button_off_secondary_0);
		Cbuf_AddText ("vr_mock_button off grip 0\n");
	}
	bi::cvar_set (qstr::vr_attach_probe, qstr::n0);
	qc::VR_PE_Finish ();
}

// vr_attach_test.qc:154
float VR_AT_Snap (Ent self)
{
	QCPP_FN (VR_AT_Snap);
	int p = self.ofs ();
	if (E (G->vr_at_rec)->wi_attach == G->vr_at_kind)
	{
		return 1.0f;
	}
	int c = qc::VR_Carry_Held (Ent (p), qk::cVR_OffHand).ofs ();
	float dg = G->vr_at_kind == qk::VR_ATT_DAGGER;
	if (dg != 0.0f ? QI (!qc::VR_AT_OffHolds (Ent (p))) : QI (c == G->world.ofs ()))
	{
		return 0.0f;
	}
	if ((G->vr_at_n == 0.0f) ||
	    (qbi::floor (((G->time - G->vr_at_t0) * 72.0f) + 0.5f) >= (G->vr_at_n * qk::VR_AT_SNAP_FRAMES)))
	{
		glm::vec3 at = qc::VR_Attach_HandPoint (Ent (p), qk::cVR_MainHand, G->vr_at_kind, dg != 0.0f ? 2.0f : 1.0f);
		glm::vec3 src = dg != 0.0f ? qc::VR_Attach_MuzzleOf (Ent (p), qk::cVR_OffHand) : E (c)->origin;
		glm::vec3 want = qc::VR_Attach_Way (Ent (p), qk::cVR_MainHand, G->vr_at_kind);
		glm::vec3 ca = E (c)->angles;
		ca.x = 0.0f - ca.x;
		bi::makevectors (ca);
		// vector bf = dg ? normalize(src - VRGetEntHandPos(p, cVR_OffHand)) : v_forward;
		glm::vec3 bf = dg != 0.0f ? qbi::normalize (src - ((E (p)->handpos * 0.0f) + (E (p)->offhandpos * 1.0f)))
		                          : G->v_forward;
		glm::vec3 k = qc::VR_Cross (bf, want);
		if (qbi::vlen (k) < 0.00999999978f)
		{
			k = qc::VR_Cross (bf, glm::vec3 (0.0f, 0.0f, 1.0f));
		}
		k = qbi::normalize (k);
		float cosA = qbi::max_ (-1.0f, qbi::min_ (1.0f, qdot (bf, want)));
		float sinA = qbi::sqrt (qbi::max_ (0.0f, 1.0f - (cosA * cosA)));
		// makevectors(VRGetEntHandRot(p, cVR_OffHand));
		bi::makevectors ((E (p)->handrot * 0.0f) + (E (p)->offhandrot * 1.0f));
		glm::vec3 a0 = G->vr_at_n == 0.0f ? G->v_forward : G->vr_at_aim;
		glm::vec3 v6 = a0 * cosA;
		v6 = v6 + (qc::VR_Cross (k, a0) * sinA);
		G->vr_at_aim = qbi::normalize (v6 + (k * (qdot (k, a0) * (1.0f - cosA))));
		// localcmd(sprintf("vr_mock_hand_aim off %v\nvr_mock_hand_to off by %v\n", VRGetEntHandPos(p, cVR_OffHand) + vr_at_aim * 8000,
		glm::vec3 v9 = ((E (p)->handpos * 0.0f) + (E (p)->offhandpos * 1.0f)) + (G->vr_at_aim * 8000.0f);
		bi::localcmd (bi::sprintf (qstr::vr_mock_hand_aim_off_v, v9, at - src));
		if (qbi::cvar_hget (G->cvarh_developer) && !(float)((int)G->vr_at_n & (int)7.0f))
		{
			bi::dprint (
			    bi::sprintf (qstr::attach_snap_nudge_g_attachment_v, G->vr_at_n, src, at, qbi::vlen (at - src), qdot (bf, want)));
			// dprint(sprintf("its angles %v, gun hand %v, off hand %v\n", c.angles, VRGetEntHandRot(p, cVR_MainHand), VRGetEntHandRot(p, cVR_OffHand)));
			glm::vec3 v15 = (E (p)->handrot * 1.0f) + (E (p)->offhandrot * 0.0f);
			bi::dprint (bi::sprintf (qstr::its_angles_v_gun_hand_v,
			                         E (c)->angles,
			                         v15,
			                         (E (p)->handrot * 0.0f) + (E (p)->offhandrot * 1.0f)));
		}
		G->vr_at_n = G->vr_at_n + 1.0f;
	}
	return 0.0f;
}

// vr_attach_test.qc:204
void VR_AT_TipCheck (Ent self, Str xWhat)
{
	QCPP_FN (VR_AT_TipCheck);
	glm::vec3 v6;
	float on = qbi::cvar_hget (G->cvarh_vr_attach_probe_drawn);
	float t0 = qbi::cvar_hget (G->cvarh_vr_attach_probe_x);
	float t1 = qbi::cvar_hget (G->cvarh_vr_attach_probe_y);
	F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_attach_probe_z);
	v6.x = t0;
	v6.y = t1;
	v6.z = F (OFS_RETURN);
	glm::vec3 drawn = v6;
	glm::vec3 server = qc::VR_Attach_TipOf (self, qk::cVR_MainHand);
	if (qbi::cvar_hget (G->cvarh_developer) != 0.0f)
	{
		v6 = qc::VR_Attach_HandPoint (self, qk::cVR_MainHand, G->vr_at_kind, 1.0f);
		glm::vec3 v7 = (self->handpos * 1.0f) + (self->offhandpos * 0.0f);
		// VRGetEntHandRot(self, cVR_MainHand)));
		bi::dprint (bi::sprintf (qstr::attach_tip_drawn_v_server_v,
		                         drawn,
		                         server,
		                         v6,
		                         self->muzzlepos,
		                         v7,
		                         (self->handrot * 1.0f) + (self->offhandrot * 0.0f)));
	}
	t0 = on && (qbi::vlen (drawn - server) <= qk::VR_AT_TIP_OFF);
	bi::sprintf (qstr::s_the_drawn_bayonet_s_tip, xWhat, on != 0.0f ? qbi::vlen (drawn - server) : -1.0f);
	qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
}

// vr_attach_test.qc:220
Ent VR_AT_Lying (Ent r)
{
	QCPP_FN (VR_AT_Lying);
	int e = bi::find (G->world, fld::classname, qstr::thrown_weapon).ofs ();
	while (frame.turn () && e)
	{
		if (E (e)->weaponinst == r)
		{
			return Ent (e);
		}
		e = bi::find (Ent (e), fld::classname, qstr::thrown_weapon).ofs ();
	}
	return G->world;
}

// vr_attach_test.qc:232
void VR_AT_Begin (float xAsk)
{
	QCPP_FN (VR_AT_Begin);
	float ternary, ternary_77501, ternary_77503;
	// (97 embedfire2's embedrate: the guns of 96 and the shotguns fired stuck)
	if ((xAsk == 97.0f) || (xAsk == 89.0f))
	{
		ternary = 2.0f;
	}
	else
	{
		ternary = xAsk == 96.0f;
	}
	G->vr_at_guns = ternary;
	// (89 embedbay's embedsettle: the shotguns, the nailgun and the thunderbolt let go of as they fire)
	G->vr_aer_settle = xAsk == 89.0f;
	G->vr_atg_i = 0.0f;
	if (G->vr_aer_settle != 0.0f)
	{
		ternary_77501 = 4.0f;
	}
	else
	{
		ternary_77501 = qk::VR_AER_COUNT;
	}
	G->vr_aer_to = ternary_77501;
	float few = qbi::cvar_hget (G->cvarh_scratch1);
	if ((xAsk == 97.0f) && (few > 0.0f))
	{
		G->vr_aer_to = qbi::floor (few / 1000.0f);
		G->vr_atg_i = few - (1000.0f * G->vr_aer_to);
		G->vr_aer_to = G->vr_aer_to + 1.0f;
	}
	G->vr_at_flat = (xAsk == 80.0f) || (xAsk == 85.0f) || (xAsk == 86.0f) || (xAsk == 87.0f) || (xAsk == 96.0f) ||
	                (xAsk == 97.0f) || (xAsk == 89.0f);
	G->vr_at_anim = (xAsk == 86.0f) || (xAsk == 87.0f);
	if ((xAsk == 84.0f) || (xAsk == 85.0f) || (xAsk == 87.0f))
	{
		ternary_77503 = qk::VR_ATT_DAGGER;
	}
	else
	{
		ternary_77503 = qk::VR_ATT_BAYONET;
	}
	G->vr_at_kind = ternary_77503;
	bi::cvar_set (qstr::vr_attach_daggers, qstr::n1);
	F (OFS_PARM0) = qc::VR_AT_Name ().bits ();
	F (OFS_PARM1) = qk::VR_TEST_LOUD;
	QCPP_CALL (310730, 2, game::entry<qc::VR_Test_BeginFlags>);
	G->vr_pe_saved_kd = qbi::cvar_hget (G->cvarh_vr_knockdown);
	G->vr_pe_saved_stag = qbi::cvar_hget (G->cvarh_vr_hit_stagger);
	G->vr_pe_saved_push = qbi::cvar_hget (G->cvarh_vr_melee_push);
	bi::cvar_set (qstr::vr_knockdown, qstr::n0);
	bi::cvar_set (qstr::vr_hit_stagger, qstr::n0);
	bi::cvar_set (qstr::vr_melee_push, qstr::n0);
	bi::cvar_set (qstr::vr_embed, qstr::n1);
	bi::cvar_set (qstr::vr_embed_fire, qstr::n1);
	if (!QI (G->vr_at_flat))
	{
		bi::localcmd (qstr::vr_mock_hand_to_absolute_1);
		bi::cvar_set (qstr::vr_attach_probe, qstr::n1);
	}
	G->vr_eh_home = E (bi::find (G->world, fld::classname, qstr::player).ofs ())->origin;
	G->vr_et_on = xAsk;
	G->vr_et_case = 0.0f;
	qc::VR_ET_To (0.0f);
	qc::VR_AT_To (0.0f);
}

// vr_attach_test.qc:274
void VR_AT_ShotCheck (Str xWhat)
{
	QCPP_FN (VR_AT_ShotCheck);
	float shots = G->vr_pfire_shots - G->vr_at_count;
	float hurt = G->vr_et_m != G->world ? G->vr_at_health - E (G->vr_et_m)->health : 0.0f;
	float t0 = (shots >= 1.0f) && (hurt > 0.0f);
	bi::sprintf (qstr::s_fired_where_it_is_stuck, xWhat, shots, hurt);
	qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
}

// vr_attach_test.qc:284
void VR_AT_HudCheck (Ent self, Str xWhat)
{
	QCPP_FN (VR_AT_HudCheck);
	float t1 = F (77504); // (read before written on a path: the VM's slot)
	int p = self.ofs ();
	float aid = qc::WeaponIdToAmmoId (G->vr_at_wid, 0.0f);
	float main_ = qbi::floor (E (p)->vr_pfire_hud / 256.0f);
	float t0 = main_ == G->vr_at_wid;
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
	t0 = t0 && t1 && ((E (p)->weapon + (E (p)->weapon2 * 0.0f)) == 0.0f);
	bi::sprintf (qstr::s_stuck_the_hud_shows_its,
	             xWhat,
	             main_,
	             E (p)->currentammo,
	             E (p)->ammocounter,
	             E (p)->weaponclipsize,
	             E (G->vr_at_rec)->wi_clip);
	qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
	int t90 = qc::VR_AT_Name ().id ();
	bi::bprint (bi::sprintf (qstr::s_hud_probe_weapon_g_clip, QF (t90), G->vr_at_wid, E (G->vr_at_rec)->wi_clip));
	bi::localcmd (qstr::vr_flathud_report_nl);
}

// vr_attach_test.qc:298
void VR_AT_HeldProbe (Ent self)
{
	QCPP_FN (VR_AT_HeldProbe);
	int c = qc::VR_Carry_Held (self, qk::cVR_OffHand).ofs ();
	float t1 = qc::VR_AT_Name ().bits ();
	bi::bprint (bi::sprintf (qstr::s_held_probe_the_off_hand,
	                         t1,
	                         c != G->world.ofs () ? E (c)->classname.id () : qstr::nothing.id ()));
	bi::localcmd (qstr::vr_held_report_nl);
}

// vr_attach_test.qc:305
void VR_AT_Trigger (float xOn)
{
	QCPP_FN (VR_AT_Trigger);
	int ternary;
	if (G->vr_at_flat != 0.0f)
	{
		if (xOn != 0.0f)
		{
			ternary = qstr::attack_nl.id ();
		}
		else
		{
			ternary = qstr::attack_nl_2.id ();
		}
		bi::localcmd (Str (ternary));
		return;
	}
	bi::localcmd (bi::sprintf (qstr::vr_mock_button_main_trigger_g, xOn));
}

// vr_attach_test.qc:317
void VR_AT_HoldGrunt ()
{
	QCPP_FN (VR_AT_HoldGrunt);
	glm::vec3 v0;
	if (((G->vr_at_s == 22.0f) || (G->vr_at_s == 23.0f)) && (G->vr_et_m != G->world))
	{
		float t1 = E (G->vr_et_m)->velocity.y;
		v0.x = E (G->vr_et_m)->velocity.x;
		v0.y = t1;
		v0.z = 0.0f;
		G->vr_at_push = qbi::max_ (G->vr_at_push, qbi::vlen (v0));
	}
	qc::VR_PE_HoldStill ();
	// (low: a spawned grunt may stand at 4000, and a hit reads against it)
	if (((G->vr_et_m != G->world) && (E (G->vr_et_m)->health > 0.0f)) && E (G->vr_et_m)->health < 1000.0f)
	{
		G->vr_et_m.set (&qfields::health, qk::VR_AT_HEALTH);
	}
}

// vr_attach_test.qc:332
void VR_AT_Frame ()
{
	QCPP_FN (VR_AT_Frame);
	float t10 = F (77566); // (read before written on a path: the VM's slot)
	float t13 = F (77569); // (read before written on a path: the VM's slot)
	float t18 = F (77589); // (read before written on a path: the VM's slot)
	float t7, t9;
	glm::vec3 v0, v4;
	int p = G->self.ofs ();
	float u = G->time - G->vr_at_t0;
	float h = qk::cVR_MainHand;
	if ((u > qk::VR_ET_GIVEUP) && (G->vr_at_s != 99.0f))
	{
		bi::sprintf (qstr::timed_out_state_g_g, G->vr_at_s, G->vr_et_s);
		qc::VR_Test_Check (0.0f, Str (QI (F (OFS_RETURN))));
		qc::VR_AT_To (99.0f);
	}
	qc::VR_AT_HoldGrunt ();
	if (G->vr_at_s == 0.0f)
	{
		bi::setorigin (Ent (p), G->vr_eh_home);
		qc::VRSetHandEmpty (Ent (p), qk::cVR_OffHand);
		qc::VRSetHandEmpty (Ent (p), qk::cVR_MainHand);
		bi::localcmd (qstr::grabmain_nl_graboff_nl);
		qc::VR_AT_To (1.0f);
		return;
	}
	float t0 = (G->vr_at_s == 1.0f) && (u > 0.100000001f);
	if (QI (t0))
	{
		t10 = !(!(float)((int)E (p)->vrbits0 & (int)qk::QVR_VRBITS0_OFFHAND_GRABBING));
		t13 = ((!(!(float)((int)E (p)->vrbits0 & (int)qk::QVR_VRBITS0_MAINHAND_GRABBING))) * (h != qk::cVR_OffHand)) +
		      (t10 * (h == qk::cVR_OffHand));
	}
	t0 = t0 && t13;
	if (QI (t0))
	{
		t9 = !(!(float)((int)E (p)->vrbits0 & (int)qk::QVR_VRBITS0_OFFHAND_GRABBING));
		t10 = ((!(!(float)((int)E (p)->vrbits0 & (int)qk::QVR_VRBITS0_MAINHAND_GRABBING))) * 0.0f) + t9;
	}
	if (t0 && t10)
	{
		qc::VR_AT_Give (game::self (), WID_SHOTGUN, 0.0f);
		qc::VR_AT_Attachment (qk::cVR_OffHand);
		G->vr_at_count = G->vr_att_attached;
		G->vr_at_after = 3.0f;
		qc::VR_AT_To (2.0f);
		return;
	}
	t0 = (G->vr_at_s == 2.0f) && float (u > 0.150000006f);
	if (QI (t0))
	{
		F (OFS_RETURN) = qc::VR_AT_Snap (game::self ());
	}
	if (t0 && F (OFS_RETURN))
	{
		t0 = (E (G->vr_at_rec)->wi_attach == G->vr_at_kind && qc::VR_AT_OffEmpty (Ent (p))) &&
		     G->vr_att_attached == (G->vr_at_count + 1.0f);
		bi::sprintf (qstr::brought_to_the_shotgun_s_mount, E (G->vr_at_rec)->wi_attach, G->vr_at_n);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		qc::VR_AT_To (G->vr_at_after);
		return;
	}
	if ((G->vr_at_s == 2.0f) && (G->vr_at_n > qk::VR_AT_SNAP_TRIES))
	{
		F (OFS_RETURN) = qc::VR_AT_SnapGap (Ent (p));
		bi::sprintf (qstr::the_attachment_never_snapped_on_1f, F (OFS_RETURN));
		qc::VR_Test_Check (0.0f, Str (QI (F (OFS_RETURN))));
		qc::VR_AT_To (99.0f);
		return;
	}
	// Extra pull probes for test 79. 1 reaches for the tip with the left hand, 2 pulls with the right.
	const float probe = qbi::cvar_hget (G->cvarh_scratch1);
	const bool right = probe == 2.0f && G->vr_at_kind != qk::VR_ATT_DAGGER;
	if ((G->vr_at_s == 3.0f) && (u > 0.200000003f))
	{
		qc::VR_AT_TipCheck (game::self (), qstr::the_shotgun_in_the_hand);
		if (right)
		{
			qc::VRSwitchWeaponHands (Ent (p), h);
			Cbuf_AddText ("-grabmain\nvr_mock_hand_aim off off\nvr_mock_hand off -0.15 1.2 -0.45 70 0 0\n");
		}
		else
			bi::localcmd (qstr::graboff_nl_vr_mock_hand_aim);
		qc::VR_AT_To (4.0f);
		return;
	}
	if ((G->vr_at_s == 4.0f) && (u > 0.100000001f))
	{
		// Also try the blade's tip, beyond the default pull radius from the mount.
		const float point = probe == 1.0f ? 2.0f : 1.0f;
		const glm::vec3 at = qc::VR_Attach_HandPoint (Ent (p), right ? qk::cVR_OffHand : h, G->vr_at_kind, point);
		bi::localcmd (bi::sprintf (right ? qstr::vr_mock_hand_to_main_v : qstr::vr_mock_hand_to_off_v, at));
		qc::VR_AT_To (5.0f);
		return;
	}
	if ((G->vr_at_s == 5.0f) && (u > 0.150000006f))
	{
		bi::bprint (qstr::attach_the_pull_begins_nl);
		G->vr_at_count = G->vr_att_detached;
		// Send the grip through the controller dispatcher. A typed +graboff bypasses recording shortcuts.
		const bool needButton = Cvar_VariableValue ("vr_attach_pull_button") != 0.0f;
		const bool buttonFirst = needButton && G->vr_at_kind == qk::VR_ATT_DAGGER;
		Cbuf_AddText (right         ? "vr_mock_button main grip 1\n"
		              : buttonFirst ? "vr_mock_button off secondary 1\n"
		                            : "vr_mock_button off grip 1\n");
		qc::VR_AT_To (needButton ? 60.0f : 6.0f);
		return;
	}
	if ((G->vr_at_s == 60.0f) && ((G->vr_att_detached > G->vr_at_count) || (u > 0.300000012f)))
	{
		t0 = (E (G->vr_at_rec)->wi_attach == G->vr_at_kind) && (G->vr_att_detached == G->vr_at_count);
		bi::sprintf (qstr::one_button_at_mount, E (G->vr_at_rec)->wi_attach);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		Cbuf_AddText (right                                ? "vr_mock_button main secondary 1\n"
		              : G->vr_at_kind == qk::VR_ATT_DAGGER ? "vr_mock_button off grip 1\n"
		                                                   : "vr_mock_button off secondary 1\n");
		qc::VR_AT_To (6.0f);
		return;
	}
	if ((G->vr_at_s == 6.0f) && ((G->vr_att_detached > G->vr_at_count) || (u > 0.5f)))
	{
		const Ent held = qc::VR_Carry_Held (Ent (p), right ? h : qk::cVR_OffHand);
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
	if ((G->vr_at_s == 7.0f) && (u > 0.300000012f))
	{
		bi::bprint (qstr::attach_the_pull_ends_nl);
		qc::VR_AT_HeldProbe (game::self ());
		qc::VR_Test_Check (float (E (G->vr_at_rec)->wi_attach == 0.0f), qstr::held_at_the_mount_just_after);
		// (taken away from the mount first: then it may go on again)
		bi::localcmd (qstr::vr_mock_hand_to_off_by);
		qc::VR_AT_To (70.0f);
		return;
	}
	if ((G->vr_at_s == 70.0f) && (u > 0.300000012f))
	{
		G->vr_at_count = G->vr_att_attached;
		G->vr_at_after = 8.0f;
		// (on again)
		qc::VR_AT_To (2.0f);
		return;
	}
	if ((G->vr_at_s == 8.0f) && (u > 0.100000001f))
	{
		float hs = qk::QVR_HS_RIGHT_HIP_HOLSTER;
		// (empty: the map's start may have put a gun there)
		qc::setHolsterWeapon (game::self (), hs, WID_FIST);
		// setHolsterWeaponModel(hs, WeaponIdToModel(WID_FIST, 0));
		I (OFS_RETURN) = qc::WeaponIdToModel (0.0f, 0.0f).id ();
		qc::setHolsterWeaponModel (game::self (), hs, Str (QI (F (OFS_RETURN))));
		qc::setHolsterWeaponFlags (game::self (), hs, 0.0f);
		qc::VRSetEntHolsterWeaponInst (Ent (p), hs, G->world);
		qc::VRLetGoAtHolster (game::self (), Ent (p), h, hs, WID_SHOTGUN, 0.0f, 1.0f);
		int hr = qc::VRGetEntHolsterWeaponInst (Ent (p), hs).ofs ();
		t0 = (qc::getHolsterWeapon (game::self (), hs) == WID_SHOTGUN) && (hr == G->vr_at_rec.ofs ()) &&
		     (E (hr)->wi_attach == G->vr_at_kind);
		bi::sprintf (qstr::holstered_the_same_record_the_bayonet, hr != G->world.ofs () ? E (hr)->wi_attach : -1.0f);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		qc::VRDrawHolsterWeapon (game::self (), Ent (p), h, hs);
		int dr = qc::VRGetEntWeaponInst (Ent (p), h).ofs ();
		t7 = ((((E (p)->weapon * (h != qk::cVR_OffHand)) + (E (p)->weapon2 * (h == qk::cVR_OffHand))) == WID_SHOTGUN) &&
		      (dr == G->vr_at_rec.ofs ())) &&
		     E (dr)->wi_attach == G->vr_at_kind;
		bi::sprintf (qstr::drawn_again_the_bayonet_on_it, dr != G->world.ofs () ? E (dr)->wi_attach : -1.0f);
		qc::VR_Test_Check (t7, Str (QI (F (OFS_RETURN))));
		qc::VRLetGoAtHolster (game::self (), Ent (p), h, hs, WID_SHOTGUN, 0.0f, 1.0f);
		qc::VR_FlatHolster_Drop (game::self (), hs);
		G->vr_at_w = qc::VR_AT_Lying (G->vr_at_rec);
		t7 = G->vr_at_w != G->world && E (G->vr_at_rec)->wi_attach == G->vr_at_kind;
		bi::sprintf (qstr::dropped_lying_with_its_record_the,
		             G->vr_at_w != G->world ? qstr::lying.id () : qstr::not_found.id ());
		qc::VR_Test_Check (t7, Str (QI (F (OFS_RETURN))));
		bi::localcmd (qstr::grabmain_nl);
		qc::VR_AT_To (9.0f);
		return;
	}
	float t8 = u > 1.0f;
	if ((G->vr_at_s == 9.0f) && t8)
	{
		G->vr_at_n = 0.0f;
		qc::VR_AT_To (10.0f);
		return;
	}
	if (G->vr_at_s == 10.0f)
	{
		G->vr_at_n = G->vr_at_n + 1.0f;
		if (qc::mod (G->vr_at_n, 3.0f) == 1.0f)
		{
			// (bugsweep2: the bayonet's gun rolls off too: dropped from 42 up it lay 50 units out, 29 from the mock's
			// shortest reach; the player steps up to it whatever its attachment, the mock's arm being short)
			if (G->vr_at_w != G->world) // (every try: a gun still rolling is followed)
			{
				v0.x = E (G->vr_at_w)->origin.x;
				v0.y = E (G->vr_at_w)->origin.y - 30.0f;
				v0.z = E (p)->origin.z;
				bi::setorigin (Ent (p), v0);
			}
			if ((G->vr_at_kind == qk::VR_ATT_DAGGER) && (G->vr_at_w != G->world))
			{
				glm::vec3 top = (E (G->vr_at_w)->absmin + E (G->vr_at_w)->absmax) * 0.5f;
				top.z = E (G->vr_at_w)->absmax.z + 1.0f;
				bi::localcmd (bi::sprintf (qstr::vr_mock_hand_to_main_v, top));
			}
			else
			{
				bi::localcmd (qstr::vr_mock_hand_to_main_weaponpalm);
			}
		}
		if (!(G->vr_at_n >= 12.0f))
		{
			return;
		}
		bi::localcmd (qstr::vr_test_handcontact_1_1_nl);
		qc::VR_AT_To (11.0f);
		return;
	}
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
		// (waiting for the press's take)
		G->vr_at_n = G->vr_at_n + 1.0f;
		return;
	}
	if (G->vr_at_s == 11.0f)
	{
		t7 = G->vr_at_w != G->world;
		if (QI (t7))
		{
			int t90 = qc::VRGetEntWeaponInst (Ent (p), h).ofs ();
			t8 = t90 != G->vr_at_rec.ofs ();
		}
		if (t7 && t8)
		{
			v4 = (E (p)->handpos * float (h != qk::cVR_OffHand)) + (E (p)->offhandpos * float (h == qk::cVR_OffHand));
			float t91 = qbi::vlen (
			    ((E (p)->handpos * float (h != qk::cVR_OffHand)) + (E (p)->offhandpos * float (h == qk::cVR_OffHand))) -
			    E (G->vr_at_w)->origin);
			bi::dprint (bi::sprintf (qstr::attach_pick_up_missed_gun_at,
			                         E (G->vr_at_w)->origin,
			                         E (G->vr_at_w)->angles,
			                         E (G->vr_at_w)->absmin,
			                         E (G->vr_at_w)->absmax,
			                         v4,
			                         t91));
		}
		I (OFS_RETURN) = qc::VRGetEntWeaponInst (Ent (p), h).ofs ();
		t9 = (I (OFS_RETURN) == G->vr_at_rec.ofs ()) && (E (G->vr_at_rec)->wi_attach == G->vr_at_kind);
		bi::sprintf (qstr::picked_up_by_the_hand_the,
		             (E (p)->weapon * (h != qk::cVR_OffHand)) + (E (p)->weapon2 * (h == qk::cVR_OffHand)));
		qc::VR_Test_Check (t9, Str (QI (F (OFS_RETURN))));
		bi::localcmd (qstr::vr_test_handcontact_1_0_nl);
		bi::setorigin (Ent (p), G->vr_eh_home - glm::vec3 (0.0f, 160.0f, 0.0f));
		G->vr_et_m = qc::VR_ET_Grunt (80.0f);
		bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (p)->v_viewangle.y);
		QSETV (OFS_RETURN, qc::VR_ET_Chest (G->vr_et_m));
		glm::vec3 go = qbi::normalize (QV (OFS_RETURN) - (E (p)->origin + glm::vec3 (0.0f, 0.0f, 16.0f)));
		qc::VRSetHandEmpty (Ent (p), h);
		// vr_at_w = CreateThrownWeapon(p, WID_SHOTGUN, 0, vr_at_rec, p.origin + '0 0 16' + go * 24, vectoangles(go), go * 900, '0 0 0',
		v4 = (E (p)->origin + glm::vec3 (0.0f, 0.0f, 16.0f)) + (go * 24.0f);
		bi::vectoangles (go);
		glm::vec3 v7 = go * 900.0f;
		// FALSE, TRUE, WeaponIdToThrowDamage(WID_SHOTGUN));
		glm::vec3 v8 = QV (OFS_RETURN);
		float t92 = qc::WeaponIdToThrowDamage (4.0f);
		F (54559) = 0.0f;
		F (54562) = 1.0f;
		F (54605) = t92;
		G->vr_at_w = Ent (
		    QCALLI (qc::CreateThrownWeapon, p, 4.0f, 0.0f, G->vr_at_rec, v4, v8, v7, glm::vec3 (0.0f, 0.0f, 0.0f)));
		qc::VR_AT_To (12.0f);
		return;
	}
	if ((G->vr_at_s == 12.0f) && (G->vr_at_w == G->world || E (G->vr_at_w)->vr_stick_kind != 0.0f || (u > 1.5f)))
	{
		float thrownStuck = G->vr_at_w != G->world && qc::VR_AxeStick_IsStuck (G->vr_at_w) &&
		                    (E (G->vr_at_w)->vr_stick_embed == qk::AXESTICK_POINT) &&
		                    (E (G->vr_at_w)->weaponinst == G->vr_at_rec) && (E (G->vr_at_rec)->wi_attach == G->vr_at_kind);
		int thrownWhat = bi::sprintf (qstr::thrown_point_first_stuck_by_the,
		                              G->vr_at_w != G->world ? E (G->vr_at_w)->vr_stick_kind : -1.0f,
		                              G->vr_at_w != G->world ? E (G->vr_at_w)->vr_stick_embed : -1.0f)
		                     .id ();
		// (its Box3D body has the bayonet's hull: vr_box3d_mesh.cpp attachmentHull)
		qc::VR_Test_Check (thrownStuck, Str (thrownWhat));
		if (G->vr_at_w != G->world)
		{
			bi::remove (G->vr_at_w);
		}
		if (G->vr_et_m != G->world)
		{
			bi::remove (G->vr_et_m);
			G->vr_et_m = G->world;
		}
		// vr_at_wid = WID_SHOTGUN;
		G->vr_at_wid = 4.0f;
		// Stab one-handed once the support grip opens.
		Cbuf_AddText ("vr_mock_button off grip 0\n");
		// VR_ET_To(0);
		qc::VR_ET_To (0.0f);
		// (the dagger's mount: its tip reaches less far than the bayonet's; the grunt stands nearer for the stabs)
		if (G->vr_at_kind == qk::VR_ATT_DAGGER)
		{
			G->vr_eh_ahead = 40.0f;
		}
		qc::VR_AT_To (20.0f);
		return;
	}
	if (G->vr_at_s == 20.0f)
	{
		t9 = G->vr_et_s == 2.0f;
		if (QI (t9))
		{
			t18 = ((E (p)->weapon * (h != qk::cVR_OffHand)) + (E (p)->weapon2 * (h == qk::cVR_OffHand))) == G->vr_at_wid;
		}
		t9 = t9 && t18;
		if (QI (t9))
		{
			t18 = E (qc::VRGetEntWeaponInst (Ent (p), h))->wi_attach;
			t18 = t18 == 0.0f;
		}
		if (t9 && t18)
		{
			// (VR_EH_Blow's gun: its bayonet on before the aim lays its line)
			qc::VR_AT_Give (game::self (), G->vr_at_wid, 1.0f);
			G->vr_et_m.set (&qfields::health, qk::VR_AT_HEALTH);
			G->vr_at_health = qk::VR_AT_HEALTH;
		}
		if (!(qc::VR_EH_Blow (G->vr_at_wid, 5.0f, 0.0f, 0.0f, G->time - G->vr_et_t0) != 0.0f))
		{
			return;
		}
		G->vr_at_w = qc::VR_EH_Blade (game::self ());
		int what = G->vr_at_wid == WID_SHOTGUN ? qstr::the_shotgun.id () : qstr::the_super_shotgun.id ();
		float hurt = G->vr_et_m != G->world ? G->vr_at_health - E (G->vr_et_m)->health : 0.0f;
		t9 = ((G->vr_at_w != G->world) && (hurt > 0.0f)) && E (G->vr_at_w)->vr_stick_embed == qk::AXESTICK_POINT;
		t18 = G->vr_at_w != G->world;
		bi::sprintf (qstr::s_stabbed_with_its_bayonet_the, what, hurt, QI (t18) ? E (G->vr_at_w)->vr_stick_embed : -1.0f);
		qc::VR_Test_Check (t9, Str (QI (F (OFS_RETURN))));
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
		bi::sprintf (qstr::s_stuck_the_bayonet_on_it, what);
		qc::VR_Test_Check (t9, Str (QI (F (OFS_RETURN))));
		if (G->vr_at_w == G->world)
		{
			qc::VR_AT_To (29.0f);
			return;
		}
		qc::VR_AT_To (21.0f);
		return;
	}
	if ((G->vr_at_s == 21.0f) && (u > 0.200000003f))
	{
		qc::VR_AT_HudCheck (game::self (),
		                    Str (G->vr_at_wid == WID_SHOTGUN ? qstr::the_shotgun.id () : qstr::the_super_shotgun.id ()));
		G->vr_at_count = G->vr_pfire_shots;
		G->vr_at_health = G->vr_et_m != G->world ? E (G->vr_et_m)->health : 0.0f;
		G->vr_at_push = 0.0f;
		qc::VRSetAttackFinished (game::self (), h, 0.0f);
		qc::VR_AT_Trigger (1.0f);
		qc::VR_AT_To (22.0f);
		return;
	}
	if ((G->vr_at_s == 22.0f) && ((G->vr_pfire_shots != G->vr_at_count) || (u > 0.5f)))
	{
		qc::VR_AT_Trigger (0.0f);
		qc::VR_AT_To (23.0f);
		return;
	}
	t18 = u > 0.100000001f;
	if ((G->vr_at_s == 23.0f) && t18)
	{
		int sw = G->vr_at_wid == WID_SHOTGUN ? qstr::the_shotgun.id () : qstr::the_super_shotgun.id ();
		qc::VR_AT_ShotCheck (Str (sw));
		t9 = G->vr_at_push <= qk::VR_AT_SHOT_PUSH;
		bi::sprintf (qstr::s_stuck_its_shot_barely_shoves, sw, G->vr_at_push, qk::VR_AT_SHOT_PUSH);
		qc::VR_Test_Check (t9, Str (QI (F (OFS_RETURN))));
		float margin = G->vr_at_w != G->world ? qc::VR_Embed_FireMargin (G->vr_at_w) : -1.0f;
		t9 = margin == qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_embed_fire_letgo));
		if (QI (t9))
		{
			I (OFS_RETURN) = qc::VR_PropFire_Held (Ent (p), h).ofs ();
			t18 = I (OFS_RETURN) == G->vr_at_w.ofs ();
		}
		t9 = t9 && t18;
		bi::sprintf (qstr::s_stuck_and_fired_its_hand, sw, margin);
		qc::VR_Test_Check (t9, Str (QI (F (OFS_RETURN))));
		// (the off hand's grip again: it holds the round it brings)
		bi::localcmd (qstr::graboff_nl);
		qc::VR_AT_To ((G->vr_at_w != G->world) && qc::VR_Reload_Immersive () ? 24.0f : 29.0f);
		return;
	}
	// (bugsweep2: and the shot's animation over: B pressed while the stuck super shotgun was still firing (frame 5) was
	// refused, "still firing: not opened", as in play; a 1.5 s give-up)
	if ((G->vr_at_s == 24.0f) && u > 0.100000001f && (G->vr_at_w == G->world || E (G->vr_at_w)->frame == 0.0f || u > 1.5f))
	{
		if ((G->vr_at_wid == WID_SUPER_SHOTGUN) &&
		    !(float)((int)E (G->vr_at_w)->weaponflags & (int)qk::QVR_WPNFLAG_SSG_OPEN))
		{
			bi::localcmd (qstr::vr_mock_button_main_secondary_1);
			qc::VR_AT_To (25.0f);
			return;
		}
		qc::VR_AT_To (26.0f);
		return;
	}
	if ((G->vr_at_s == 25.0f) && ((float)((int)E (G->vr_at_w)->weaponflags & (int)qk::QVR_WPNFLAG_SSG_OPEN) || (u > 0.5f)))
	{
		bi::localcmd (qstr::vr_mock_button_main_secondary_0);
		t9 = (float)((int)E (G->vr_at_w)->weaponflags & (int)qk::QVR_WPNFLAG_SSG_OPEN);
		F (OFS_RETURN) = qc::VR_AxeStick_IsStuck (G->vr_at_w);
		bi::sprintf (qstr::the_super_shotgun_stuck_broken_open, E (G->vr_at_w)->weaponflags, F (OFS_RETURN));
		qc::VR_Test_Check (t9, Str (QI (F (OFS_RETURN))));
		qc::VR_AT_To (26.0f);
		return;
	}
	if ((G->vr_at_s == 26.0f) && (u > 0.400000006f))
	{
		G->vr_at_count = E (E (G->vr_at_w)->weaponinst)->wi_clip;
		int t94 = qc::VR_Carry_Held (Ent (p), qk::cVR_OffHand).ofs ();
		if (t94 == G->world.ofs ())
		{
			qc::VR_Reload_Take (qk::cVR_OffHand);
		}
		G->vr_at_n = 0.0f;
		qc::VR_AT_To (27.0f);
		return;
	}
	t9 = G->vr_at_s == 27.0f && E (E (G->vr_at_w)->weaponinst)->wi_clip == G->vr_at_count;
	t18 = u < 1.5f;
	if (t9 && t18)
	{
		G->vr_at_n = G->vr_at_n + 1.0f;
		int rd = qc::VR_Carry_Held (Ent (p), qk::cVR_OffHand).ofs ();
		float ssgOpen = (G->vr_at_wid == WID_SUPER_SHOTGUN) &&
		                (float)((int)E (G->vr_at_w)->weaponflags & (int)qk::QVR_WPNFLAG_SSG_OPEN);
		t9 = (qc::mod (G->vr_at_n, 3.0f) == 1.0f) && (rd != G->world.ofs ());
		if (QI (t9))
		{
			bi::loadportof (G->vr_at_w, ssgOpen != 0.0f ? qbi::cvar_hget (G->cvarh_vr_reload_ssg_open_angle) : 0.0f);
		}
		if (!(t9 && F (OFS_RETURN)))
		{
			return;
		}
		// vector to = vr_at_w.loadportpos + (VRGetEntHandPos(p, cVR_OffHand) - VR_Reload_RoundRef(rd));
		v4 = E (G->vr_at_w)->loadportpos;
		glm::vec3 v10 = (E (p)->handpos * 0.0f) + (E (p)->offhandpos * 1.0f);
		glm::vec3 to = v4 + (v10 - qc::VR_Reload_RoundRef (Ent (rd)));
		bi::localcmd (bi::sprintf (qstr::vr_mock_hand_to_off_g, to.x, to.y, to.z));
		return;
	}
	if (G->vr_at_s == 27.0f)
	{
		int what_77538 = G->vr_at_wid == WID_SHOTGUN ? qstr::the_shotgun.id () : qstr::the_super_shotgun.id ();
		t9 = E (E (G->vr_at_w)->weaponinst)->wi_clip > G->vr_at_count && qc::VR_AxeStick_IsStuck (G->vr_at_w);
		if (QI (t9))
		{
			int t95 = qc::VR_PropFire_Held (Ent (p), h).ofs ();
			t18 = t95 == G->vr_at_w.ofs ();
		}
		t9 = t9 && t18;
		t18 = E (G->vr_at_w)->weaponinst.bits ();
		float t19 = qc::VR_AxeStick_IsStuck (G->vr_at_w);
		I (OFS_RETURN) = qc::VR_PropFire_Held (Ent (p), h).ofs ();
		bi::sprintf (qstr::s_stuck_the_off_hand_s,
		             what_77538,
		             G->vr_at_count,
		             E (QI (t18))->wi_clip,
		             t19,
		             float (I (OFS_RETURN) == G->vr_at_w.ofs ()));
		qc::VR_Test_Check (t9, Str (QI (F (OFS_RETURN))));
		int t97 = qc::VR_Carry_Held (Ent (p), qk::cVR_OffHand).ofs ();
		if ((t97 != G->world.ofs ()) &&
		    qc::VR_Reload_IsRound (Ent (QI (qc::VR_Carry_Held (Ent (p), qk::cVR_OffHand).bits ()))))
		{
			// (a pair's other shell)
			qc::VR_Reload_Refund (Ent (p), qc::VR_Carry_Held (Ent (p), qk::cVR_OffHand), qk::cVR_OffHand);
		}
		bi::localcmd (qstr::vr_mock_hand_off_0_15);
		qc::VR_AT_To (29.0f);
		return;
	}
	if (G->vr_at_s == 29.0f)
	{
		// (lets go of it, the hand emptied, the grunt cleared)
		qc::VR_EH_NextCase (game::self ());
		if (G->vr_at_wid == WID_SHOTGUN)
		{
			G->vr_at_wid = WID_SUPER_SHOTGUN;
			bi::localcmd (qstr::graboff_nl_2);
			qc::VR_ET_To (0.0f);
			qc::VR_AT_To (20.0f);
			return;
		}
		qc::VR_AT_To (30.0f);
		return;
	}
	if ((G->vr_at_s == 30.0f) && (u > 0.200000003f))
	{
		bi::setorigin (Ent (p), G->vr_eh_home);
		bi::localcmd (qstr::grabmain_nl_vr_mock_hand_aim);
		qc::VR_AT_To (31.0f);
		return;
	}
	if ((G->vr_at_s == 31.0f) && (u > 0.100000001f) &&
	    ((!(!(float)((int)E (p)->vrbits0 & (int)qk::QVR_VRBITS0_MAINHAND_GRABBING))) * (h != qk::cVR_OffHand)) +
	        ((!(!(float)((int)E (p)->vrbits0 & (int)qk::QVR_VRBITS0_OFFHAND_GRABBING))) * (h == qk::cVR_OffHand)))
	{
		qc::VR_AT_Give (game::self (), WID_SHOTGUN, 1.0f);
		t9 = E (p)->ammo_shells;
		G->vr_at_shells = t9 + qc::VRGetEntWeaponClip (Ent (p), h);
		qc::VR_AT_Trigger (1.0f);
		qc::VR_AT_To (32.0f);
		return;
	}
	if ((G->vr_at_s == 32.0f) && (u > 0.100000001f))
	{
		qc::VR_AT_Trigger (0.0f);
		t9 = E (p)->ammo_shells;
		float left = t9 + qc::VRGetEntWeaponClip (Ent (p), h);
		t9 = (left == (G->vr_at_shells - 1.0f)) && (E (G->vr_at_rec)->wi_attach == G->vr_at_kind);
		bi::sprintf (qstr::the_shotgun_with_its_bayonet_fires, G->vr_at_shells - left);
		qc::VR_Test_Check (t9, Str (QI (F (OFS_RETURN))));
		qc::VR_AT_To (99.0f);
		return;
	}
	if (G->vr_at_s == 99.0f)
	{
		qc::VR_AT_Finish ();
	}
}

// vr_attach_test.qc:690
void VR_AT_FlatFrame ()
{
	QCPP_FN (VR_AT_FlatFrame);
	float t0, t1;
	int p = G->self.ofs ();
	float u = G->time - G->vr_at_t0;
	float h = qk::cVR_MainHand;
	int w = qc::VR_EH_Blade (game::self ()).ofs ();
	if ((u > qk::VR_ET_GIVEUP) && (G->vr_at_s != 99.0f))
	{
		bi::sprintf (qstr::timed_out_state_g, G->vr_at_s);
		qc::VR_Test_Check (0.0f, Str (QI (F (OFS_RETURN))));
		qc::VR_AT_To (99.0f);
	}
	qc::VR_AT_HoldGrunt ();
	if (G->vr_at_s == 0.0f)
	{
		bi::setorigin (Ent (p), G->vr_eh_home - glm::vec3 (0.0f, 40.0f, 0.0f));
		Ent (p).set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
		qc::VRSetHandEmpty (Ent (p), qk::cVR_OffHand);
		qc::VRSetHandEmpty (Ent (p), h);
		qc::VR_AT_Give (game::self (), WID_SHOTGUN, 0.0f);
		qc::VR_AT_Attachment (qk::cVR_OffHand);
		G->vr_at_count = G->vr_att_attached;
		if (G->vr_at_kind == qk::VR_ATT_DAGGER)
		{
			// (Daggers as Bayonets off first: J puts nothing on)
			bi::cvar_set (qstr::vr_attach_daggers, qstr::n0);
		}
		// (J: vr_flatplay.cpp sends the same impulse; weapons.qc runs VR_Attach_Key)
		bi::localcmd (qstr::impulse_52_nl);
		qc::VR_AT_To (G->vr_at_kind == qk::VR_ATT_DAGGER ? 40.0f : 1.0f);
		return;
	}
	if ((G->vr_at_s == 40.0f) && (u > 0.100000001f))
	{
		qc::VR_Test_Check (float ((E (G->vr_at_rec)->wi_attach == 0.0f) && qc::VR_AT_OffHolds (Ent (p)) &&
		                          (G->vr_att_attached == G->vr_at_count)),
		                   qstr::daggers_as_bayonets_off_j_leaves);
		bi::cvar_set (qstr::vr_attach_daggers, qstr::n1);
		bi::localcmd (qstr::impulse_52_nl);
		qc::VR_AT_To (1.0f);
		return;
	}
	if ((G->vr_at_s == 1.0f) && (u > 0.100000001f))
	{
		t0 = (E (G->vr_at_rec)->wi_attach == G->vr_at_kind && qc::VR_AT_OffEmpty (Ent (p))) &&
		     G->vr_att_attached == (G->vr_at_count + 1.0f);
		qc::VR_Test_Check (t0,
		                   Str (G->vr_at_kind == qk::VR_ATT_DAGGER ? qstr::j_the_dagger_in_the_off.id ()
		                                                           : qstr::j_the_bayonet_in_the_off.id ()));
		bi::localcmd (qstr::impulse_52_nl);
		qc::VR_AT_To (2.0f);
		return;
	}
	if ((G->vr_at_s == 2.0f) && (u > 0.100000001f))
	{
		qc::VR_Test_Check (float ((E (G->vr_at_rec)->wi_attach == 0.0f) && qc::VR_AT_OffHolds (Ent (p))),
		                   qstr::j_again_taken_off_into_the);
		qc::VR_AT_To (5.0f);
		return;
	}
	if ((G->vr_at_s == 5.0f) && (u > 0.300000012f))
	{
		// (eased into the hand by now: drawn there, blade up, on the screen)
		qc::VR_AT_HeldProbe (game::self ());
		qc::VR_AT_To (6.0f);
		return;
	}
	if ((G->vr_at_s == 6.0f) && (u > 0.100000001f))
	{
		bi::localcmd (qstr::impulse_52_nl);
		qc::VR_AT_To (3.0f);
		return;
	}
	if ((G->vr_at_s == 3.0f) && (u > 0.100000001f))
	{
		qc::VR_Test_Check (float (E (G->vr_at_rec)->wi_attach == G->vr_at_kind), qstr::j_on_again);
		G->vr_at_wid = WID_SHOTGUN;
		qc::VR_AT_To (10.0f);
		return;
	}
	if ((G->vr_at_s == 10.0f) && (u > 0.200000003f))
	{
		if (G->vr_at_wid == WID_SUPER_SHOTGUN)
		{
			qc::VRSetHandEmpty (Ent (p), qk::cVR_OffHand);
			qc::VR_AT_Give (game::self (), WID_SUPER_SHOTGUN, 1.0f);
		}
		qc::VR_PE_Grunt (42.0f);
		G->vr_et_m.set (&qfields::health, qk::VR_AT_HEALTH);
		G->vr_at_health = qk::VR_AT_HEALTH;
		qc::VR_AT_To (11.0f);
		return;
	}
	if ((G->vr_at_s == 11.0f) && (u > 0.600000024f))
	{
		// (now: the spawned grunt's own setup may have changed it since)
		G->vr_at_health = G->vr_et_m != G->world ? E (G->vr_et_m)->health : 0.0f;
		bi::localcmd (qstr::vr_flat_punch_v_nl);
		qc::VR_AT_To (12.0f);
		return;
	}
	if ((G->vr_at_s == 12.0f) && ((w != G->world.ofs ()) || (u > 0.899999976f)))
	{
		int what = G->vr_at_wid == WID_SHOTGUN ? qstr::the_shotgun.id () : qstr::the_super_shotgun.id ();
		float hurt = G->vr_et_m != G->world ? G->vr_at_health - E (G->vr_et_m)->health : 0.0f;
		t1 = hurt > 0.0f;
		t0 = ((w != G->world.ofs ()) && t1) && qc::VR_PropFire_Held (Ent (p), h).ofs () == w;
		bi::sprintf (qstr::v_s_s_bayonet_thrust_in, what, hurt);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		G->vr_at_w = Ent (w);
		qc::VR_AT_To (w != G->world.ofs () ? 13.0f : 29.0f);
		return;
	}
	if ((G->vr_at_s == 13.0f) && (u > 0.200000003f))
	{
		qc::VR_AT_HudCheck (game::self (),
		                    Str (G->vr_at_wid == WID_SHOTGUN ? qstr::the_shotgun.id () : qstr::the_super_shotgun.id ()));
		G->vr_at_count = G->vr_pfire_shots;
		G->vr_at_health = G->vr_et_m != G->world ? E (G->vr_et_m)->health : 0.0f;
		G->vr_at_shells = E (G->vr_at_rec)->wi_clip;
		qc::VRSetAttackFinished (game::self (), h, 0.0f);
		qc::VR_AT_Trigger (1.0f);
		qc::VR_AT_To (14.0f);
		return;
	}
	if ((G->vr_at_s == 14.0f) && ((G->vr_pfire_shots != G->vr_at_count) || (u > 0.5f)))
	{
		qc::VR_AT_Trigger (0.0f);
		qc::VR_AT_To (15.0f);
		return;
	}
	if ((G->vr_at_s == 15.0f) && (u > 0.100000001f))
	{
		int what2 = G->vr_at_wid == WID_SHOTGUN ? qstr::the_shotgun.id () : qstr::the_super_shotgun.id ();
		qc::VR_AT_ShotCheck (Str (what2));
		t0 = (w == G->vr_at_w.ofs ()) && (w != G->world.ofs ());
		bi::sprintf (qstr::s_still_stuck_after_its_shot, what2);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		if ((G->vr_at_wid == WID_SUPER_SHOTGUN) && (w != G->world.ofs ()))
		{
			G->vr_at_count = G->vr_pfire_shots;
			qc::VRSetAttackFinished (game::self (), h, 0.0f);
			qc::VR_AT_Trigger (1.0f);
			qc::VR_AT_To (16.0f);
			return;
		}
		qc::VR_AT_To (18.0f);
		return;
	}
	if ((G->vr_at_s == 16.0f) && ((G->vr_pfire_shots != G->vr_at_count) || (u > 0.5f)))
	{
		qc::VR_AT_Trigger (0.0f);
		qc::VR_AT_To (17.0f);
		return;
	}
	if ((G->vr_at_s == 17.0f) &&
	    ((w != G->world.ofs () && (float)((int)E (w)->weaponflags & (int)qk::QVR_WPNFLAG_SSG_OPEN)) || (u > 1.5f)))
	{
		t0 = ((w != G->world.ofs ()) && (float)((int)E (w)->weaponflags & (int)qk::QVR_WPNFLAG_SSG_OPEN)) &&
		     E (G->vr_at_rec)->wi_clip == 0.0f;
		bi::sprintf (qstr::the_super_shotgun_fired_empty_while, E (G->vr_at_rec)->wi_clip);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		qc::VR_AT_To (18.0f);
		return;
	}
	if ((G->vr_at_s == 18.0f) && (u > 0.100000001f))
	{
		G->vr_at_shells = E (G->vr_at_rec)->wi_clip;
		bi::localcmd (qstr::impulse_55_nl);
		qc::VR_AT_To (19.0f);
		return;
	}
	if ((G->vr_at_s == 19.0f) &&
	    (((E (G->vr_at_rec)->wi_clip > G->vr_at_shells) && !(float)((int)E (p)->vr_flatrl & (int)2.0f)) || (u > 3.0f)))
	{
		int what3 = G->vr_at_wid == WID_SHOTGUN ? qstr::the_shotgun.id () : qstr::the_super_shotgun.id ();
		t0 = (E (G->vr_at_rec)->wi_clip > G->vr_at_shells) && (w == G->vr_at_w.ofs ()) && float (w != G->world.ofs ());
		bi::sprintf (qstr::r_s_reloaded_where_it_is, what3, G->vr_at_shells, E (G->vr_at_rec)->wi_clip);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		if (G->vr_at_wid == WID_SUPER_SHOTGUN)
		{
			qc::VR_Test_Check (float ((w != G->world.ofs ()) &&
			                          !(float)((int)E (w)->weaponflags & (int)qk::QVR_WPNFLAG_SSG_OPEN)),
			                   qstr::and_shut_again);
		}
		qc::VR_AT_To (28.0f);
		return;
	}
	if ((G->vr_at_s == 28.0f) && (u > 0.300000012f))
	{
		t1 = w != G->world.ofs ();
		qc::VR_Test_Check (float ((w == G->vr_at_w.ofs ()) && t1 && (qc::VR_PropFire_Held (Ent (p), h).ofs () == w)),
		                   qstr::and_still_stuck_the_hand_on);
		qc::VR_AT_To (29.0f);
		return;
	}
	if (G->vr_at_s == 29.0f)
	{
		if (w != G->world.ofs ())
		{
			qc::VR_Embed_DropHands (Ent (w), qstr::test);
			bi::remove (Ent (w));
		}
		if (G->vr_et_m != G->world)
		{
			bi::remove (G->vr_et_m);
			G->vr_et_m = G->world;
		}
		if (G->vr_at_wid == WID_SHOTGUN)
		{
			G->vr_at_wid = WID_SUPER_SHOTGUN;
			qc::VR_AT_To (10.0f);
			return;
		}
		qc::VR_AT_To (99.0f);
		return;
	}
	if (G->vr_at_s == 99.0f)
	{
		qc::VR_AT_Finish ();
	}
}

// vr_attach_test.qc:885
float VR_AT_MountGap (Ent p)
{
	QCPP_FN (VR_AT_MountGap);
	// return vlen(VRGetEntHandPos(p, cVR_OffHand) - VR_Attach_HandPoint(p, cVR_MainHand, vr_at_kind, 1));
	glm::vec3 v3 = (E (p)->handpos * 0.0f) + (E (p)->offhandpos * 1.0f);
	return qbi::vlen (v3 - qc::VR_Attach_HandPoint (p, qk::cVR_MainHand, G->vr_at_kind, 1.0f));
}

// vr_attach_test.qc:890
void VR_AT_PressJ (Ent self, float xNext)
{
	QCPP_FN (VR_AT_PressJ);
	bi::localcmd (qstr::vr_mock_key_j_down_nl);
	G->vr_at_press = G->time;
	G->vr_at_gap0 = qc::VR_AT_MountGap (self);
	qc::VR_AT_To (xNext);
}

// vr_attach_test.qc:899
void VR_AT_ArrivalCheck (Ent self, Str xWhat)
{
	QCPP_FN (VR_AT_ArrivalCheck);
	float reach = qbi::cvar_hget (G->cvarh_vr_flat_attach_reach_time);
	float delay = G->time - G->vr_at_press;
	float gap = qc::VR_AT_MountGap (self);
	float t0 = delay >= (reach - 0.0199999996f) && delay <= (reach + 0.100000001f) && (gap < G->vr_at_gap0) &&
	           (gap < 24.0f);
	bi::sprintf (qstr::s_3f_s_after_j_reach, xWhat, delay, reach, gap, G->vr_at_gap0);
	qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
}

// vr_attach_test.qc:909
void VR_AT_AnimFrame ()
{
	QCPP_FN (VR_AT_AnimFrame);
	int p = G->self.ofs ();
	float u = G->time - G->vr_at_t0;
	float reach = qbi::cvar_hget (G->cvarh_vr_flat_attach_reach_time);
	float trip = (reach + qbi::cvar_hget (G->cvarh_vr_flat_attach_slide_time)) +
	             qbi::cvar_hget (G->cvarh_vr_flat_attach_return_time);
	if ((u > qk::VR_ET_GIVEUP) && (G->vr_at_s != 99.0f))
	{
		bi::sprintf (qstr::timed_out_state_g, G->vr_at_s);
		qc::VR_Test_Check (0.0f, Str (QI (F (OFS_RETURN))));
		qc::VR_AT_To (99.0f);
	}
	if (G->vr_at_s == 0.0f)
	{
		bi::setorigin (Ent (p), G->vr_eh_home - glm::vec3 (0.0f, 40.0f, 0.0f));
		Ent (p).set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
		qc::VRSetHandEmpty (Ent (p), qk::cVR_OffHand);
		qc::VRSetHandEmpty (Ent (p), qk::cVR_MainHand);
		qc::VR_AT_Give (game::self (), WID_SHOTGUN, 0.0f);
		qc::VR_AT_Attachment (qk::cVR_OffHand);
		bi::cvar_set (qstr::vr_flat_attach_debug, qstr::n1);
		qc::VR_AT_To (1.0f);
		return;
	}
	// (drawn in the hand by now: the trip measures it there)
	if ((G->vr_at_s == 1.0f) && (u > 0.300000012f))
	{
		G->vr_at_count = G->vr_att_attached;
		qc::VR_AT_PressJ (game::self (), 2.0f);
		return;
	}
	if ((G->vr_at_s == 2.0f) && (u > (reach * 0.5f)))
	{
		qc::VR_Test_Check (float ((E (G->vr_at_rec)->wi_attach == 0.0f) && qc::VR_AT_OffHolds (Ent (p)) &&
		                          (G->vr_att_attached == G->vr_at_count)),
		                   qstr::j_halfway_to_the_gun_nothing);
		bi::localcmd (qstr::vr_mock_key_j_up_nl);
		qc::VR_AT_To (3.0f);
		return;
	}
	if ((G->vr_at_s == 3.0f) && (G->vr_att_attached > G->vr_at_count || u > (reach + 1.0f)))
	{
		qc::VR_AT_ArrivalCheck (game::self (),
		                        Str (G->vr_at_kind == qk::VR_ATT_DAGGER ? qstr::j_the_dagger_goes_on.id ()
		                                                                : qstr::j_the_bayonet_goes_on.id ()));
		qc::VR_AT_To (4.0f);
		return;
	}
	if ((G->vr_at_s == 4.0f) && (u > (trip + 0.150000006f)))
	{
		qc::VR_Test_Check (float ((E (G->vr_at_rec)->wi_attach == G->vr_at_kind) && qc::VR_AT_OffEmpty (Ent (p))),
		                   qstr::the_trip_over_on_the_gun);
		G->vr_at_count = G->vr_att_detached;
		qc::VR_AT_PressJ (game::self (), 5.0f);
		return;
	}
	if ((G->vr_at_s == 5.0f) && (u > (reach * 0.5f)))
	{
		qc::VR_Test_Check (float ((E (G->vr_at_rec)->wi_attach == G->vr_at_kind) && (G->vr_att_detached == G->vr_at_count)),
		                   qstr::j_again_halfway_to_the_mount);
		bi::localcmd (qstr::vr_mock_key_j_up_nl);
		qc::VR_AT_To (6.0f);
		return;
	}
	if ((G->vr_at_s == 6.0f) && (G->vr_att_detached > G->vr_at_count || u > (reach + 1.0f)))
	{
		qc::VR_AT_ArrivalCheck (game::self (), qstr::j_again_taken_off);
		qc::VR_AT_To (7.0f);
		return;
	}
	if ((G->vr_at_s == 7.0f) && (u > (trip + 0.150000006f)))
	{
		qc::VR_Test_Check (float ((E (G->vr_at_rec)->wi_attach == 0.0f) && qc::VR_AT_OffHolds (Ent (p))),
		                   qstr::the_trip_over_in_the_off);
		G->vr_at_count = G->vr_att_attached;
		qc::VR_AT_PressJ (game::self (), 8.0f);
		return;
	}
	if (G->vr_at_s == 8.0f && u > (reach * 0.400000006f))
	{
		bi::localcmd (qstr::vr_mock_key_j_up_nl_2);
		qc::VR_AT_To (9.0f);
		return;
	}
	if ((G->vr_at_s == 9.0f) && (u > 0.0500000007f))
	{
		bi::localcmd (qstr::attack_nl_2);
		qc::VR_AT_To (10.0f);
		return;
	}
	if ((G->vr_at_s == 10.0f) && (u > (trip + 0.200000003f)))
	{
		qc::VR_Test_Check (float ((E (G->vr_at_rec)->wi_attach == 0.0f) && qc::VR_AT_OffHolds (Ent (p)) &&
		                          (G->vr_att_attached == G->vr_at_count)),
		                   qstr::a_shot_mid_reach_cancels_nothing);
		qc::VRSetAttackFinished (game::self (), qk::cVR_MainHand, 0.0f);
		qc::VR_AT_PressJ (game::self (), 11.0f);
		return;
	}
	if ((G->vr_at_s == 11.0f) && (u > 0.0500000007f))
	{
		bi::localcmd (qstr::vr_mock_key_j_up_nl);
		qc::VR_AT_To (12.0f);
		return;
	}
	if ((G->vr_at_s == 12.0f) && (G->vr_att_attached > G->vr_at_count || u > (reach + 1.0f)))
	{
		qc::VR_AT_ArrivalCheck (game::self (), qstr::j_after_the_cancel_on);
		qc::VR_Test_Check (float ((E (G->vr_at_rec)->wi_attach == G->vr_at_kind) && qc::VR_AT_OffEmpty (Ent (p))),
		                   qstr::j_after_the_cancel_on_the);
		qc::VR_AT_To (13.0f);
		return;
	}
	if (G->vr_at_s == 13.0f && u > (trip + 0.150000006f))
	{
		bi::localcmd (qstr::vr_flatattach_report_nl);
		bi::cvar_set (qstr::vr_flat_attach_debug, qstr::n0);
		qc::VR_AT_To (99.0f);
		return;
	}
	if (G->vr_at_s == 99.0f)
	{
		qc::VR_AT_Finish ();
	}
}

// vr_attach_test.qc:1013
void VR_AT_PersistSet ()
{
	QCPP_FN (VR_AT_PersistSet);
	// (StartFrame runs the tests: self is whatever ran last, after a level change not the player)
	int p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	const SelfScope selfScope {Ent (p)};
	qc::VRGiveEntWeapon (Ent (p), qk::cVR_MainHand, WID_SHOTGUN, 0.0f, 0.0f);
	int t90 = qc::VRGetEntWeaponInst (Ent (p), qk::cVR_MainHand).ofs ();
	if (t90 == G->world.ofs ())
	{
		qc::VRSetEntWeaponInst (Ent (p), qk::cVR_MainHand, qc::WeaponInst_New (0.0f));
	}
	int t92 = qc::VRGetEntWeaponInst (Ent (p), qk::cVR_MainHand).ofs ();
	Ent (t92).set (&qfields::wi_attach, qk::VR_ATT_BAYONET);
	Ent (p).set (&qfields::items,
	             (float)((int)(float)((int)E (p)->items | (int)qk::IT_SHOTGUN) | (int)qk::IT_SUPER_SHOTGUN));
	Ent (p).set (&qfields::ammo_shells, qbi::max_ (E (p)->ammo_shells, 20.0f));
	float hs = qk::QVR_HS_LEFT_HIP_HOLSTER;
	qc::setHolsterWeapon (game::self (), hs, WID_SUPER_SHOTGUN);
	// setHolsterWeaponModel(hs, WeaponIdToModel(WID_SUPER_SHOTGUN, 0));
	qc::setHolsterWeaponModel (game::self (), hs, Str (QI (qc::WeaponIdToModel (5.0f, 0.0f).bits ())));
	qc::setHolsterWeaponFlags (game::self (), hs, 0.0f);
	int r = qc::WeaponInst_New (0.0f).ofs ();
	Ent (r).set (&qfields::wi_attach, qk::VR_ATT_BAYONET);
	qc::VRSetEntHolsterWeaponInst (Ent (p), hs, Ent (r));
	bi::cvar_set (qstr::vr_attach_daggers, qstr::n1);
	qc::VRGiveEntWeapon (Ent (p), qk::cVR_OffHand, WID_SWORD, qc::VR_ADMelee_Flags (qk::VR_SWORDKIND_DAGGER), 0.0f);
	int dg = qc::VRGetEntWeaponInst (Ent (p), qk::cVR_OffHand).ofs ();
	qc::VRGiveEntWeapon (Ent (p), qk::cVR_OffHand, WID_SHOTGUN, 0.0f, 0.0f);
	int t94 = qc::VRGetEntWeaponInst (Ent (p), qk::cVR_OffHand).ofs ();
	Ent (t94).set (&qfields::wi_attach, qk::VR_ATT_DAGGER);
	int t95 = qc::VRGetEntWeaponInst (Ent (p), qk::cVR_OffHand).ofs ();
	Ent (t95).set (&qfields::wi_attach_inst, Ent (dg));
	qc::W_SetCurrentAmmoFor (game::self (), qk::cVR_MainHand);
	qc::W_SetCurrentAmmoFor (game::self (), qk::cVR_OffHand);
	bi::bprint (bi::sprintf (qstr::attachpersist_set_the_dagger_g_nl, E (dg)->wi_uid));
}

// vr_attach_test.qc:1046
void VR_AT_PersistCheck ()
{
	QCPP_FN (VR_AT_PersistCheck);
	float t15 = F (77527); // (read before written on a path: the VM's slot)
	int p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	// (getHolsterWeapon reads self)
	const SelfScope selfScope {Ent (p)};
	qc::VR_Test_BeginFlags (qstr::attachpersist, qk::VR_TEST_LOUD);
	int m = qc::VRGetEntWeaponInst (Ent (p), qk::cVR_MainHand).ofs ();
	// VR_Test_Check(VRGetEntWeapon(p, cVR_MainHand) == WID_SHOTGUN && m != world && m.wi_attach == VR_ATT_BAYONET,
	float t2 = (((E (p)->weapon + (E (p)->weapon2 * 0.0f)) == WID_SHOTGUN) && (m != G->world.ofs ())) &&
	           E (m)->wi_attach == qk::VR_ATT_BAYONET;
	// sprintf("the shotgun in the hand still has its bayonet (weapon %g, attach %g)", VRGetEntWeapon(p, cVR_MainHand), m != world ? m.wi_attach : -1));
	bi::sprintf (qstr::the_shotgun_in_the_hand_still,
	             E (p)->weapon + (E (p)->weapon2 * 0.0f),
	             m != G->world.ofs () ? E (m)->wi_attach : -1.0f);
	qc::VR_Test_Check (t2, Str (QI (F (OFS_RETURN))));
	float hs = qk::QVR_HS_LEFT_HIP_HOLSTER;
	int r = qc::VRGetEntHolsterWeaponInst (Ent (p), hs).ofs ();
	t2 = ((qc::getHolsterWeapon (game::self (), hs) == WID_SUPER_SHOTGUN) && (r != G->world.ofs ())) &&
	     E (r)->wi_attach == qk::VR_ATT_BAYONET;
	F (OFS_RETURN) = qc::getHolsterWeapon (game::self (), hs);
	float t5 = r != G->world.ofs ();
	bi::sprintf (qstr::the_super_shotgun_in_the_left, F (OFS_RETURN), QI (t5) ? E (r)->wi_attach : -1.0f);
	qc::VR_Test_Check (t2, Str (QI (F (OFS_RETURN))));
	int o = qc::VRGetEntWeaponInst (Ent (p), qk::cVR_OffHand).ofs ();
	float dgid = o != G->world.ofs () && E (o)->wi_attach_inst != G->world ? E (E (o)->wi_attach_inst)->wi_uid : 0.0f;
	// VR_Test_Check(VRGetEntWeapon(p, cVR_OffHand) == WID_SHOTGUN && o != world && o.wi_attach == VR_ATT_DAGGER,
	int t7 = QI ((((E (p)->weapon * 0.0f) + E (p)->weapon2) == 4.0f) && (o != G->world.ofs ()) &&
	             (E (o)->wi_attach == qk::VR_ATT_DAGGER));
	// VRGetEntWeapon(p, cVR_OffHand), o != world ? o.wi_attach : -1, dgid));
	bi::sprintf (qstr::the_shotgun_in_the_off_hand,
	             QI ((E (p)->weapon * 0.0f) + E (p)->weapon2),
	             o != G->world.ofs () ? E (o)->wi_attach : -1.0f,
	             dgid);
	qc::VR_Test_Check (QF (t7), Str (QI (F (OFS_RETURN))));
	qc::VRSetHandEmpty (Ent (p), qk::cVR_MainHand);
	qc::VR_Attach_Key (Ent (p));
	int d = qc::VRGetEntWeaponInst (Ent (p), qk::cVR_MainHand).ofs ();
	// VR_Test_Check(VRGetEntWeapon(p, cVR_MainHand) == WID_SWORD && VR_ADMelee_Kind(VRGetEntWeaponFlags(p, cVR_MainHand)) == VR_SWORDKIND_DAGGER &&
	float t12 = (E (p)->weapon + (E (p)->weapon2 * 0.0f)) == WID_SWORD;
	if (QI (t12))
	{
		F (OFS_RETURN) = qc::VR_ADMelee_Kind (E (p)->weaponflags + (E (p)->weaponflags2 * 0.0f));
		t15 = F (OFS_RETURN) == qk::VR_SWORDKIND_DAGGER;
	}
	t12 = (t12 && t15 && (d != G->world.ofs ()) && (!dgid || E (d)->wi_uid == dgid) && (E (o)->wi_attach == 0.0f)) &&
	      E (o)->wi_attach_inst == G->world;
	// VRGetEntWeapon(p, cVR_MainHand), d != world ? d.wi_uid : -1, dgid));
	bi::sprintf (qstr::the_attach_key_takes_it_off,
	             E (p)->weapon + (E (p)->weapon2 * 0.0f),
	             d != G->world.ofs () ? E (d)->wi_uid : -1.0f,
	             dgid);
	qc::VR_Test_Check (t12, Str (QI (F (OFS_RETURN))));
	qc::VR_Test_Verdict ();
}

// vr_attach_test.qc:1088
float VR_AREC_Uid (float i)
{
	QCPP_FN (VR_AREC_Uid);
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
	QCPP_FN (VR_AREC_Dg);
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
	QCPP_FN (VR_AREC_Note);
	if (i == 0.0f)
	{
		G->vr_arec_u0 = u;
		G->vr_arec_d0 = d;
		return;
	}
	if (i == 1.0f)
	{
		G->vr_arec_u1 = u;
		G->vr_arec_d1 = d;
		return;
	}
	if (i == 2.0f)
	{
		G->vr_arec_u2 = u;
		G->vr_arec_d2 = d;
		return;
	}
	if (i == 3.0f)
	{
		G->vr_arec_u3 = u;
		G->vr_arec_d3 = d;
		return;
	}
	G->vr_arec_u4 = u;
	G->vr_arec_d4 = d;
}

// vr_attach_test.qc:1104
Ent VR_AREC_DaggerGun (Ent p, float xHand, float xSlot)
{
	QCPP_FN (VR_AREC_DaggerGun);
	qc::VRGiveEntWeapon (p, xHand, WID_SWORD, qc::VR_ADMelee_Flags (qk::VR_SWORDKIND_DAGGER), 0.0f);
	int dg = qc::VRGetEntWeaponInst (p, xHand).ofs ();
	qc::VRGiveEntWeapon (p, xHand, WID_NAILGUN, 0.0f, 24.0f);
	int r = qc::VRGetEntWeaponInst (p, xHand).ofs ();
	Ent (r).set (&qfields::wi_attach, qk::VR_ATT_DAGGER);
	Ent (r).set (&qfields::wi_attach_inst, Ent (dg));
	qc::VR_AREC_Note (xSlot, E (r)->wi_uid, E (dg)->wi_uid);
	return Ent (r);
}

// vr_attach_test.qc:1116
void VR_AREC_Set ()
{
	QCPP_FN (VR_AREC_Set);
	int p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	const SelfScope selfScope {Ent (p)};
	bi::cvar_set (qstr::vr_attach_daggers, qstr::n1);
	Ent (p).set (&qfields::items, (float)((int)E (p)->items | (int)qk::IT_NAILGUN));
	Ent (p).set (&qfields::ammo_nails, qbi::max_ (E (p)->ammo_nails, 100.0f));
	qc::VR_AREC_DaggerGun (Ent (p), qk::cVR_MainHand, 1.0f);
	qc::VRMoveEntWeaponInst (Ent (p), qk::cVR_MainHand, qk::cVR_OffHand);
	Ent (p).set (&qfields::weapon2, WID_NAILGUN);
	Ent (p).set (&qfields::weaponflags2, 0.0f);
	qc::VR_AREC_DaggerGun (Ent (p), qk::cVR_MainHand, 0.0f);
	int keep = qc::VRGetEntWeaponInst (Ent (p), qk::cVR_MainHand).ofs ();
	qc::VRSetEntWeaponInst (Ent (p), qk::cVR_MainHand, G->world);
	int h = qc::VR_AREC_DaggerGun (Ent (p), qk::cVR_MainHand, 2.0f).ofs ();
	float hs = qk::QVR_HS_LEFT_HIP_HOLSTER;
	qc::setHolsterWeapon (game::self (), hs, WID_NAILGUN);
	// setHolsterWeaponModel(hs, WeaponIdToModel(WID_NAILGUN, 0));
	qc::setHolsterWeaponModel (game::self (), hs, Str (QI (qc::WeaponIdToModel (6.0f, 0.0f).bits ())));
	qc::setHolsterWeaponFlags (game::self (), hs, 0.0f);
	qc::VRSetEntHolsterWeaponInst (Ent (p), hs, Ent (h));
	qc::VRSetEntWeaponInst (Ent (p), qk::cVR_MainHand, G->world);
	int l = qc::VR_AREC_DaggerGun (Ent (p), qk::cVR_MainHand, 3.0f).ofs ();
	bi::makevectors (E (p)->angles);
	// vr_arec_lying = CreateThrownWeapon(p, WID_NAILGUN, 0, l, p.origin + v_forward * 64 + '0 0 8', '0 0 0', '0 0 0', '0 0 0',
	F (54559) = 0.0f;
	F (54562) = 0.0f;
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
	qc::VRSetEntWeaponInst (Ent (p), qk::cVR_MainHand, Ent (keep));
	G->vr_arec_stow = Ent (bi::spawn ().ofs ());
	G->vr_arec_stow.set (&qfields::classname, qstr::vr_test_stow);
	int t90 = qc::WeaponInst_New (24.0f).ofs ();
	G->vr_arec_stow.set (&qfields::vr_ag_main_inst, Ent (t90));
	qc::VRGiveEntWeapon (Ent (p), qk::cVR_OffHand, WID_SWORD, qc::VR_ADMelee_Flags (qk::VR_SWORDKIND_DAGGER), 0.0f);
	int bd = qc::VRGetEntWeaponInst (Ent (p), qk::cVR_OffHand).ofs ();
	G->vr_arec_bad = Ent (bi::spawn ().ofs ());
	G->vr_arec_bad.set (&qfields::classname, qstr::weapon_dagger);
	G->vr_arec_bad.set (&qfields::wi_clip, 23.0f);
	G->vr_arec_bad.set (&qfields::wi_attach, qk::VR_ATT_DAGGER);
	G->vr_arec_bad.set (&qfields::wi_attach_inst, Ent (bd));
	qc::VR_AREC_Note (4.0f, E (E (G->vr_arec_stow)->vr_ag_main_inst)->wi_uid, E (bd)->wi_uid);
	float hs2 = qk::QVR_HS_RIGHT_HIP_HOLSTER;
	qc::setHolsterWeapon (game::self (), hs2, WID_NAILGUN);
	// setHolsterWeaponModel(hs2, WeaponIdToModel(WID_NAILGUN, 0));
	qc::setHolsterWeaponModel (game::self (), hs2, Str (QI (qc::WeaponIdToModel (6.0f, 0.0f).bits ())));
	qc::setHolsterWeaponFlags (game::self (), hs2, 0.0f);
	qc::VRSetEntHolsterWeaponInst (Ent (p), hs2, G->vr_arec_bad);
	qc::VRSetEntWeaponInst (Ent (p), qk::cVR_OffHand, qc::WeaponInst_Find (qc::VR_AREC_Uid (1.0f)));
	Ent (p).set (&qfields::weapon2, WID_NAILGUN);
	Ent (p).set (&qfields::weaponflags2, 0.0f);
	qc::W_SetCurrentAmmoFor (game::self (), qk::cVR_MainHand);
	qc::W_SetCurrentAmmoFor (game::self (), qk::cVR_OffHand);
	float t0 = qc::VR_AREC_Uid (0.0f);
	int t1 = QI (qc::VR_AREC_Uid (1.0f));
	float t2 = qc::VR_AREC_Uid (2.0f);
	float t3 = qc::VR_AREC_Uid (3.0f);
	bi::bprint (bi::sprintf (qstr::attachrec_set_guns_g_g_g, t0, t1, t2, t3, qc::VR_AREC_Uid (4.0f)));
}

// vr_attach_test.qc:1176
void VR_AREC_CheckGun (Ent r, float xSlot, Str xWhere)
{
	QCPP_FN (VR_AREC_CheckGun);
	int t1 = I (77504); // (read before written on a path: the VM's slot)
	int d = E (r)->wi_attach_inst.ofs ();
	float t0 = r != G->world;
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
		t1 = QI (E (r)->wi_attach == qk::VR_ATT_DAGGER);
	}
	t0 = t0 && QF (t1);
	if (QI (t0))
	{
		t1 = QI (QCPP_SEQ (E (d)->classname, qstr::weapon_inst));
	}
	t0 = t0 && QF (t1);
	if (QI (t0))
	{
		t1 = QI (E (d)->wi_uid);
		t1 = QI (QF (t1) == qc::VR_AREC_Dg (xSlot));
	}
	t0 = t0 && QF (t1);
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
}

// vr_attach_test.qc:1185
void VR_AREC_Check ()
{
	QCPP_FN (VR_AREC_Check);
	float t1 = F (77505); // (read before written on a path: the VM's slot)
	float t4 = F (77508); // (read before written on a path: the VM's slot)
	int p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	const SelfScope selfScope {Ent (p)};
	qc::VR_Test_BeginFlags (qstr::attachrec, qk::VR_TEST_LOUD);
	qc::VR_AREC_CheckGun (Ent (QI (qc::VRGetEntWeaponInst (Ent (p), qk::cVR_MainHand).bits ())),
	                      0.0f,
	                      qstr::the_main_hand_s_nailgun);
	qc::VR_AREC_CheckGun (Ent (QI (qc::VRGetEntWeaponInst (Ent (p), qk::cVR_OffHand).bits ())),
	                      1.0f,
	                      qstr::the_off_hand_s_nailgun_moved);
	qc::VR_AREC_CheckGun (Ent (QI (qc::VRGetEntHolsterWeaponInst (Ent (p), qk::QVR_HS_LEFT_HIP_HOLSTER).bits ())),
	                      2.0f,
	                      qstr::the_holstered_nailgun);
	qc::VR_AREC_CheckGun (Ent (QI (E (G->vr_arec_lying)->weaponinst.bits ())), 3.0f, qstr::the_lying_nailgun);
	int s = E (G->vr_arec_stow)->vr_ag_main_inst.ofs ();
	int t0 = QI (QCPP_SEQ (E (s)->classname, qstr::weapon_inst));
	if (t0)
	{
		t1 = E (s)->wi_uid;
		t1 = t1 == qc::VR_AREC_Uid (4.0f);
	}
	t0 = QI (QF (t0) && t1);
	F (OFS_RETURN) = qc::VR_AREC_Uid (4.0f);
	bi::sprintf (qstr::an_armed_grunt_s_stowed_gun, E (s)->classname.bits (), E (s)->wi_uid, F (OFS_RETURN));
	qc::VR_Test_Check (QF (t0), Str (QI (F (OFS_RETURN))));
	int b = qc::VRGetEntHolsterWeaponInst (Ent (p), qk::QVR_HS_RIGHT_HIP_HOLSTER).ofs ();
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
		t1 = E (b)->wi_attach == qk::VR_ATT_DAGGER;
	}
	t0 = QI (QF (t0) && t1);
	if (t0)
	{
		t1 = E (E (b)->wi_attach_inst)->wi_uid;
		t1 = t1 == qc::VR_AREC_Dg (4.0f);
	}
	t0 = QI (QF (t0) && t1 && QCPP_SEQ (E (E (b)->wi_attach_inst)->classname, qstr::weapon_inst));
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
	t0 = QI ((E (G->vr_arec_bad)->wi_attach == 0.0f) && (E (G->vr_arec_bad)->wi_attach_inst == G->world) &&
	         (G->wi_repaired >= 1.0f));
	bi::sprintf (qstr::the_entity_it_was_keeps_none, E (G->vr_arec_bad)->wi_attach, G->wi_repaired);
	qc::VR_Test_Check (QF (t0), Str (QI (F (OFS_RETURN))));
	qc::VRSetHandEmpty (Ent (p), qk::cVR_OffHand);
	qc::VR_Attach_Key (Ent (p));
	int d = qc::VRGetEntWeaponInst (Ent (p), qk::cVR_OffHand).ofs ();
	// VR_Test_Check(VRGetEntWeapon(p, cVR_OffHand) == WID_SWORD && d.wi_uid == VR_AREC_Dg(0) &&
	int t3 = QI (((E (p)->weapon * 0.0f) + E (p)->weapon2) == 13.0f);
	if (t3)
	{
		t4 = E (d)->wi_uid;
		t4 = t4 == qc::VR_AREC_Dg (0.0f);
	}
	t3 = QI (QF (t3) && t4);
	if (t3)
	{
		t4 = E (qc::VRGetEntWeaponInst (Ent (p), qk::cVR_MainHand))->wi_attach;
		t4 = t4 == 0.0f;
	}
	t3 = QI (QF (t3) && t4);
	int t7 = QI ((E (p)->weapon * 0.0f) + E (p)->weapon2);
	F (OFS_RETURN) = qc::VR_AREC_Dg (qk::cVR_OffHand);
	bi::sprintf (qstr::the_attach_key_takes_the_main, t7, E (d)->wi_uid, F (OFS_RETURN));
	qc::VR_Test_Check (QF (t3), Str (QI (F (OFS_RETURN))));
	qc::VR_Test_Verdict ();
}

// vr_attach_test.qc:1219
void VR_AT_HolsterOne (Ent self, float xHs, float xWid, float xFlags)
{
	QCPP_FN (VR_AT_HolsterOne);
	int p = self.ofs ();
	qc::setHolsterWeapon (self, xHs, xWid);
	qc::setHolsterWeaponModel (self, xHs, Str (QI (qc::WeaponIdToModel (xWid, 0.0f).bits ())));
	qc::setHolsterWeaponFlags (self, xHs, xFlags);
	int r = qc::WeaponInst_New (0.0f).ofs ();
	Ent (r).set (&qfields::wi_attach, qk::VR_ATT_BAYONET);
	qc::VRSetEntHolsterWeaponInst (Ent (p), xHs, Ent (r));
}

// vr_attach_test.qc:1230
void VR_AT_HolsterSet ()
{
	QCPP_FN (VR_AT_HolsterSet);
	int p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	// (setHolsterWeapon reads self)
	const SelfScope selfScope {Ent (p)};
	qc::VRSetHandEmpty (Ent (p), qk::cVR_MainHand);
	qc::VRSetHandEmpty (Ent (p), qk::cVR_OffHand);
	Ent (p).set (&qfields::items,
	             (float)((int)(float)((int)E (p)->items | (int)qk::IT_SHOTGUN) | (int)qk::IT_SUPER_SHOTGUN));
	qc::VR_AT_HolsterOne (game::self (), qk::QVR_HS_RIGHT_HIP_HOLSTER, WID_SHOTGUN, 0.0f);
	qc::VR_AT_HolsterOne (game::self (), qk::QVR_HS_LEFT_HIP_HOLSTER, WID_SUPER_SHOTGUN, qk::QVR_WPNFLAG_SSG_OPEN);
	bi::bprint (qstr::attachholster_set_nl);
}

// vr_attach_test.qc:1256
float VR_AT_EntNum (Ent e)
{
	QCPP_FN (VR_AT_EntNum);
	float n = 0.0f;
	int f = G->world.ofs ();
	while (frame.turn () && (f != e.ofs ()) && (n < 8192.0f))
	{
		n = n + 1.0f;
		f = bi::nextent (Ent (f)).ofs ();
	}
	return n;
}

// vr_attach_test.qc:1266
void VR_AttachMPTest_Frame ()
{
	QCPP_FN (VR_AttachMPTest_Frame);
	float t1 = F (77525); // (read before written on a path: the VM's slot)
	float t2 = F (77526); // (read before written on a path: the VM's slot)
	float t0;
	glm::vec3 v0;
	float ask = qbi::cvar_hget (G->cvarh_vr_dm_test);
	if (ask == 25.0f)
	{
		bi::cvar_set (qstr::vr_dm_test, qstr::n0);
		float who = qbi::cvar_hget (G->cvarh_vr_dm_test_who);
		int oldself = G->self.ofs ();
		int p = bi::find (G->world, fld::classname, qstr::player).ofs ();
		while (frame.turn () && p)
		{
			// if(VR_AT_EntNum(p) == who && p.health > 0 && VRIsHandEmpty(p, cVR_OffHand) && VR_Carry_Held(p, cVR_OffHand) == world)
			t0 = qc::VR_AT_EntNum (Ent (p)) == who;
			if (QI (t0))
			{
				t1 = E (p)->health > 0.0f;
			}
			t0 = (t0 && t1) && qc::VRIsHandEmpty (Ent (p), 0.0f);
			if (QI (t0))
			{
				int t90 = qc::VR_Carry_Held (Ent (p), 0.0f).ofs ();
				t1 = t90 == G->world.ofs ();
			}
			if (t0 && t1)
			{
				G->self = Ent (p);
				qc::VR_AT_Bayonet (qk::cVR_OffHand);
				G->self = Ent (oldself);
				bi::bprint (bi::sprintf (qstr::attachmp_bayonet_in_player_g_s, who));
				return;
			}
			p = bi::find (Ent (p), fld::classname, qstr::player).ofs ();
		}
		bi::bprint (bi::sprintf (qstr::attachmp_no_player_g_with_an, who));
	}
	// (mpsync) a dagger (Daggers as Bayonets) given into the empty off hand, as 25's bayonet
	if (ask == 28.0f)
	{
		bi::cvar_set (qstr::vr_dm_test, qstr::n0);
		float dwho = qbi::cvar_hget (G->cvarh_vr_dm_test_who);
		int dself = G->self.ofs ();
		int dp = bi::find (G->world, fld::classname, qstr::player).ofs ();
		while (frame.turn () && dp)
		{
			// if(VR_AT_EntNum(dp) == dwho && dp.health > 0 && VRIsHandEmpty(dp, cVR_OffHand) && VR_Carry_Held(dp, cVR_OffHand) == world)
			t0 = qc::VR_AT_EntNum (Ent (dp)) == dwho;
			if (QI (t0))
			{
				t1 = E (dp)->health > 0.0f;
			}
			t0 = (t0 && t1) && qc::VRIsHandEmpty (Ent (dp), 0.0f);
			if (QI (t0))
			{
				int t91 = qc::VR_Carry_Held (Ent (dp), 0.0f).ofs ();
				t1 = t91 == G->world.ofs ();
			}
			if (t0 && t1)
			{
				G->self = Ent (dp);
				float t92 = qc::VR_ADMelee_Flags (qk::VR_SWORDKIND_DAGGER);
				qc::VRGiveEntWeapon (G->self, qk::cVR_OffHand, WID_SWORD, t92, 0.0f);
				qc::W_SetCurrentAmmo (game::self ());
				G->self = Ent (dself);
				bi::bprint (bi::sprintf (qstr::attachmp_dagger_in_player_g_s, dwho));
				return;
			}
			dp = bi::find (Ent (dp), fld::classname, qstr::player).ofs ();
		}
		bi::bprint (bi::sprintf (qstr::attachmp_no_player_g_with_an, dwho));
	}
	if (ask == 27.0f)
	{
		bi::cvar_set (qstr::vr_dm_test, qstr::n0);
		float mover = qbi::cvar_hget (G->cvarh_vr_dm_test_who);
		t0 = qbi::cvar_hget (G->cvarh_vr_dm_test_x);
		t1 = qbi::cvar_hget (G->cvarh_vr_dm_test_y);
		F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_dm_test_z);
		v0.x = t0;
		v0.y = t1;
		v0.z = F (OFS_RETURN);
		glm::vec3 to = v0;
		int pm = bi::find (G->world, fld::classname, qstr::player).ofs ();
		while (frame.turn () && pm)
		{
			t0 = qc::VR_AT_EntNum (Ent (pm)) == mover;
			if (QI (t0))
			{
				t1 = E (pm)->health > 0.0f;
			}
			if (t0 && t1)
			{
				int near_ = G->world.ofs ();
				int po = bi::find (G->world, fld::classname, qstr::player).ofs ();
				while (frame.turn () && po)
				{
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
						near_ = po;
					}
					po = bi::find (Ent (po), fld::classname, qstr::player).ofs ();
				}
				bi::setorigin (Ent (pm), to);
				Ent (pm).set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
				Ent (pm).set (&qfields::flags, E (pm)->flags - (float)((int)E (pm)->flags & (int)qk::FL_ONGROUND));
				if (near_ != G->world.ofs ())
				{
					glm::vec3 look = E (near_)->origin - to;
					look.z = 0.0f;
					Ent (pm).set (&qfields::angles, bi::vectoangles (look));
					Ent (pm).set (&qfields::v_angle, QV (OFS_RETURN));
					Ent (pm).set (&qfields::fixangle, 1.0f);
				}
				bi::bprint (bi::sprintf (qstr::attachmp_player_g_put_at_v, mover, to));
				return;
			}
			pm = bi::find (Ent (pm), fld::classname, qstr::player).ofs ();
		}
		bi::bprint (bi::sprintf (qstr::attachmp_no_player_g_to_put, mover));
	}
	if (ask == 26.0f)
	{
		bi::cvar_set (qstr::vr_dm_test, qstr::n0);
		int q = bi::find (G->world, fld::classname, qstr::player).ofs ();
		while (frame.turn () && q)
		{
			int hol = qstr::empty.id ();
			float i = 2.0f;
			while (frame.turn () && (i < 8.0f))
			{
				int ternary = i > 2.0f ? qstr::comma.id () : qstr::empty.id ();
				float t93 = qc::VR_Attach_Of (Ent (QI (qc::VR_Attach_Carried (Ent (q), i).bits ())));
				hol = bi::sprintf (qstr::s_s_g, hol, ternary, t93).id ();
				i = i + 1.0f;
			}
			// bprint(sprintf("attachmp: player ent=%g main=%g,%g off=%g,%g holsters=%s\n", VR_AT_EntNum(q), VRGetEntWeapon(q, cVR_MainHand),
			t0 = qc::VR_AT_EntNum (Ent (q));
			float t4 = E (q)->weapon + (E (q)->weapon2 * 0.0f);
			// VR_Attach_Of(VRGetEntWeaponInst(q, cVR_MainHand)), VRGetEntWeapon(q, cVR_OffHand),
			float t3 = qc::VR_Attach_Of (Ent (QI (qc::VRGetEntWeaponInst (Ent (q), qk::cVR_MainHand).bits ())));
			int t8 = QI ((E (q)->weapon * 0.0f) + E (q)->weapon2);
			bi::bprint (
			    bi::sprintf (qstr::attachmp_player_ent_g_main_g,
			                 t0,
			                 t4,
			                 t3,
			                 t8,
			                 qc::VR_Attach_Of (Ent (QI (qc::VRGetEntWeaponInst (Ent (q), qk::cVR_OffHand).bits ()))),
			                 hol));
			q = bi::find (Ent (q), fld::classname, qstr::player).ofs ();
		}
		int w = bi::find (G->world, fld::classname, qstr::thrown_weapon).ofs ();
		while (frame.turn () && w)
		{
			t0 = qc::VR_Attach_Of (E (w)->weaponinst);
			float ternary_77521 = qc::VR_AxeStick_IsStuck (Ent (w)) != 0.0f ? 1.0f : 0.0f;
			bi::bprint (bi::sprintf (qstr::attachmp_lying_wid_g_attach_g,
			                         E (w)->weapon,
			                         t0,
			                         ternary_77521,
			                         qbi::vlen (E (w)->velocity),
			                         E (w)->origin.x,
			                         E (w)->origin.y,
			                         E (w)->origin.z));
			w = bi::find (Ent (w), fld::classname, qstr::thrown_weapon).ofs ();
		}
		int mo = bi::nextent (G->world).ofs ();
		while (frame.turn () && mo)
		{
			if ((float)((int)E (mo)->flags & (int)qk::FL_MONSTER) && (E (mo)->health > 0.0f))
			{
				int pp = bi::find (G->world, fld::classname, qstr::player).ofs ();
				while (frame.turn () && pp)
				{
					t0 = qbi::vlen (E (mo)->origin - E (pp)->origin) < 160.0f;
					if (QI (t0))
					{
						float t94 = qc::VR_AT_EntNum (Ent (mo));
						bi::bprint (
						    bi::sprintf (qstr::attachmp_monster_ent_g_class_s, t94, E (mo)->classname.bits (), E (mo)->health));
						break;
					}
					pp = bi::find (Ent (pp), fld::classname, qstr::player).ofs ();
				}
			}
			mo = bi::nextent (Ent (mo)).ofs ();
		}
		// (mpsync: the shots stuck guns fired)
		bi::bprint (bi::sprintf (qstr::attachmp_propshots_g_nl, G->vr_wfired_propshots));
		bi::bprint (qstr::attachmp_report_done_nl);
	}
}

// vr_attach_test.qc:1389
float VR_ATG_Wid (float i)
{
	const FnFrame frame (fnum::VR_ATG_Wid);
	if (i == 0.0f)
	{
		return WID_NAILGUN;
	}
	if (i == 1.0f)
	{
		return WID_GRENADE_LAUNCHER;
	}
	if (i == 2.0f)
	{
		return WID_PROXIMITY_GUN;
	}
	if (i == 3.0f)
	{
		return WID_ROCKET_LAUNCHER;
	}
	if (i == 4.0f)
	{
		return WID_LIGHTNING;
	}
	// (the AD Plasma Gun: the lightning gun's upgrade)
	if (i == 5.0f)
	{
		return WID_LIGHTNING;
	}
	if (i == 6.0f)
	{
		return WID_GRUNTGUN;
	}
	if (i == 7.0f)
	{
		return WID_ENFRIFLE;
	}
	return WID_REVOLVER;
}

// vr_attach_test.qc:1403
void VR_ATG_Give (Ent self, float i, float xOn)
{
	QCPP_FN (VR_ATG_Give);
	int p = self.ofs ();
	qc::VR_EH_Give (self, qc::VR_ATG_Wid (i), 0.0f);
	G->vr_at_rec = qc::VRGetEntWeaponInst (Ent (p), qk::cVR_MainHand);
	G->vr_at_rec.set (&qfields::wi_adup, i == 5.0f ? qk::ad_IT_UPGRADE_LG : 0.0f);
	Ent (p).set (&qfields::weaponmodel, qc::VR_Attach_HandModel (Ent (p), qk::cVR_MainHand));
	G->vr_at_rec.set (&qfields::wi_attach, xOn != 0.0f ? G->vr_at_kind : 0.0f);
	Ent (p).set (&qfields::ammo_cells, 100.0f);
	Ent (p).set (&qfields::ammo_rockets, 100.0f);
	Ent (p).set (&qfields::ammo_nails, 100.0f);
	Ent (p).set (&qfields::ammo_shells, 100.0f);
	float t90 = qc::VR_ClipSizeIn (Ent (p), qk::cVR_MainHand);
	G->vr_at_rec.set (&qfields::wi_clip, t90);
	qc::W_SetCurrentAmmoFor (self, qk::cVR_MainHand);
	qc::VRSetAttackFinished (self, qk::cVR_MainHand, 0.0f);
}

// vr_attach_test.qc:1417
void VR_ATG_Report (Ent self, Str xWhere)
{
	QCPP_FN (VR_ATG_Report);
	bi::localcmd (
	    bi::sprintf (qstr::echo_attachguns_mark_s_s_nl, xWhere, qc::VR_Attach_HandModel (self, qk::cVR_MainHand).bits ()));
}

// vr_attach_test.qc:1422
void VR_ATG_Frame ()
{
	QCPP_FN (VR_ATG_Frame);
	float t5;
	float t0, t3;
	int p = G->self.ofs ();
	float u = G->time - G->vr_at_t0;
	float h = qk::cVR_MainHand;
	int w = qc::VR_EH_Blade (game::self ()).ofs ();
	int what = qc::VR_Attach_HandModel (Ent (p), h).id ();
	if ((u > qk::VR_ET_GIVEUP) && (G->vr_at_s != 99.0f))
	{
		bi::sprintf (qstr::timed_out_gun_g_state_g, G->vr_atg_i, G->vr_at_s);
		qc::VR_Test_Check (0.0f, Str (QI (F (OFS_RETURN))));
		qc::VR_AT_To (99.0f);
	}
	qc::VR_AT_HoldGrunt ();
	if (G->vr_at_s == 0.0f)
	{
		bi::setorigin (Ent (p), G->vr_eh_home - glm::vec3 (0.0f, 40.0f, 0.0f));
		Ent (p).set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
		Ent (p).set (&qfields::flags, (float)((int)E (p)->flags | (int)qk::FL_GODMODE));
		qc::VRSetHandEmpty (Ent (p), qk::cVR_OffHand);
		qc::VRSetHandEmpty (Ent (p), h);
		qc::VR_ATG_Give (game::self (), G->vr_atg_i, 0.0f);
		qc::VR_AT_Attachment (qk::cVR_OffHand);
		G->vr_at_count = G->vr_att_attached;
		F (OFS_PARM0) = qc::VR_Attach_HandModel (Ent (p), h).bits ();
		F (OFS_PARM1) = G->vr_at_kind;
		F (OFS_PARM2) = 0.0f;
		QCPP_BUILTIN (314105, 3, 126); // attachinfo
		glm::vec3 fits = QV (OFS_RETURN);
		t0 = fits.x > 0.0f;
		I (OFS_RETURN) = qc::VR_Attach_HandModel (Ent (p), h).id ();
		bi::sprintf (qstr::s_a_bayonet_fits_it, F (OFS_RETURN));
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		bi::localcmd (qstr::impulse_52_nl);
		qc::VR_AT_To (1.0f);
		return;
	}
	if ((G->vr_at_s == 1.0f) && (u > 0.100000001f))
	{
		t0 = E (G->vr_at_rec)->wi_attach == G->vr_at_kind && qc::VR_AT_OffEmpty (Ent (p)) &&
		     (G->vr_att_attached == (G->vr_at_count + 1.0f));
		bi::sprintf (qstr::s_j_puts_the_bayonet_in, what);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		bi::localcmd (qstr::impulse_52_nl);
		qc::VR_AT_To (2.0f);
		return;
	}
	if ((G->vr_at_s == 2.0f) && (u > 0.100000001f))
	{
		t0 = E (G->vr_at_rec)->wi_attach == 0.0f && qc::VR_AT_OffHolds (Ent (p));
		bi::sprintf (qstr::s_j_again_takes_it_off, what);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		qc::VR_AT_To (3.0f);
		return;
	}
	if ((G->vr_at_s == 3.0f) && (u > 0.300000012f))
	{
		bi::localcmd (qstr::impulse_52_nl);
		qc::VR_AT_To (4.0f);
		return;
	}
	if ((G->vr_at_s == 4.0f) && (u > 0.300000012f))
	{
		t0 = E (G->vr_at_rec)->wi_attach == G->vr_at_kind;
		bi::sprintf (qstr::s_j_on_again, what);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		qc::VR_ATG_Report (game::self (), qstr::hand);
		qc::VR_PE_Grunt (42.0f);
		G->vr_et_m.set (&qfields::health, qk::VR_AT_HEALTH);
		qc::VR_AT_To (5.0f);
		return;
	}
	if ((G->vr_at_s == 5.0f) && (u > 0.600000024f))
	{
		G->vr_at_health = G->vr_et_m != G->world ? E (G->vr_et_m)->health : 0.0f;
		G->vr_atg_2h = !(!(float)((int)E (p)->vrbits0 & (int)qk::QVR_VRBITS0_2H_AIMING));
		G->vr_atg_model = game::Str (what);
		bi::localcmd (qstr::vr_flat_punch_v_nl);
		qc::VR_AT_To (6.0f);
		return;
	}
	if ((G->vr_at_s == 6.0f) && ((w != G->world.ofs ()) || (u > 0.899999976f)))
	{
		float hurt = G->vr_et_m != G->world ? G->vr_at_health - E (G->vr_et_m)->health : 0.0f;
		float wid6 = qc::VR_ATG_Wid (G->vr_atg_i);
		if ((wid6 == WID_GRENADE_LAUNCHER) || (wid6 == WID_PROXIMITY_GUN) || (wid6 == WID_ROCKET_LAUNCHER))
		{
			bi::sprintf (qstr::s_held_in_both_hands_as, G->vr_atg_model);
			qc::VR_Test_Check (G->vr_atg_2h, Str (QI (F (OFS_RETURN))));
		}
		t5 = hurt > 0.0f;
		t3 = ((w != G->world.ofs ()) && t5) && qc::VR_PropFire_Held (Ent (p), h).ofs () == w;
		bi::sprintf (qstr::s_v_thrusts_its_bayonet_in,
		             G->vr_atg_model,
		             G->vr_atg_2h != 0.0f ? qstr::two_handed.id () : qstr::empty.id (),
		             hurt);
		qc::VR_Test_Check (t3, Str (QI (F (OFS_RETURN))));
		G->vr_at_w = Ent (w);
		qc::VR_AT_To (w != G->world.ofs () ? 7.0f : 10.0f);
		return;
	}
	if ((G->vr_at_s == 7.0f) && (u > 0.200000003f))
	{
		G->vr_at_count = G->vr_pfire_shots;
		G->vr_at_health = G->vr_et_m != G->world ? E (G->vr_et_m)->health : 0.0f;
		qc::VRSetAttackFinished (game::self (), h, 0.0f);
		qc::VR_AT_Trigger (1.0f);
		qc::VR_AT_To (8.0f);
		return;
	}
	if ((G->vr_at_s == 8.0f) && ((G->vr_pfire_shots != G->vr_at_count) || (u > 0.5f)))
	{
		qc::VR_AT_Trigger (0.0f);
		qc::VR_AT_To (9.0f);
		return;
	}
	if ((G->vr_at_s == 9.0f) && (u > 0.300000012f))
	{
		int sw = E (G->vr_at_w)->model.id ();
		float shots = G->vr_pfire_shots - G->vr_at_count;
		float hurt2 = G->vr_et_m != G->world ? G->vr_at_health - E (G->vr_et_m)->health : 0.0f;
		float delayed = (qc::VR_ATG_Wid (G->vr_atg_i) == WID_GRENADE_LAUNCHER) ||
		                (qc::VR_ATG_Wid (G->vr_atg_i) == WID_PROXIMITY_GUN);
		t3 = (shots >= 1.0f) && ((hurt2 > 0.0f) || delayed);
		bi::sprintf (qstr::s_fired_where_it_is_stuck_2,
		             sw,
		             shots,
		             hurt2,
		             delayed != 0.0f ? qstr::a_delayed_blast_not_required.id () : qstr::empty.id ());
		qc::VR_Test_Check (t3, Str (QI (F (OFS_RETURN))));
		qc::VR_AT_To (10.0f);
		return;
	}
	if (G->vr_at_s == 10.0f)
	{
		if (w != G->world.ofs ())
		{
			qc::VR_Embed_DropHands (Ent (w), qstr::test);
			bi::remove (Ent (w));
		}
		if (G->vr_et_m != G->world)
		{
			bi::remove (G->vr_et_m);
			G->vr_et_m = G->world;
		}
		qc::VRSetHandEmpty (Ent (p), qk::cVR_OffHand);
		qc::VR_ATG_Give (game::self (), G->vr_atg_i, 0.0f);
		float hs = qk::QVR_HS_RIGHT_HIP_HOLSTER;
		qc::setHolsterWeapon (game::self (), hs, WID_FIST);
		// setHolsterWeaponModel(hs, WeaponIdToModel(WID_FIST, 0));
		int t90 = qc::WeaponIdToModel (0.0f, 0.0f).id ();
		qc::setHolsterWeaponModel (game::self (), hs, Str (t90));
		qc::setHolsterWeaponFlags (game::self (), hs, 0.0f);
		qc::VRSetEntHolsterWeaponInst (Ent (p), hs, G->world);
		int t91 = qc::VR_Attach_HandModel (Ent (p), h).id ();
		bi::localcmd (bi::sprintf (qstr::echo_attachguns_mark_holster_s_nl, QF (t91)));
		float t92 = qc::VR_ATG_Wid (G->vr_atg_i);
		qc::VRLetGoAtHolster (game::self (), Ent (p), h, hs, t92, 0.0f, 1.0f);
		qc::VR_AT_To (11.0f);
		return;
	}
	if ((G->vr_at_s == 11.0f) && (u > 0.200000003f))
	{
		bi::localcmd (qstr::vr_attach_report_nl);
		qc::VR_AT_To (12.0f);
		return;
	}
	if ((G->vr_at_s == 12.0f) && (u > 0.100000001f))
	{
		float hs2 = qk::QVR_HS_RIGHT_HIP_HOLSTER;
		qc::VR_FlatHolster_Drop (game::self (), hs2);
		G->vr_at_w = qc::VR_AT_Lying (G->vr_at_rec);
		t3 = G->vr_at_w != G->world;
		bi::sprintf (qstr::s_dropped_from_the_holster_lying,
		             G->vr_at_w != G->world ? E (G->vr_at_w)->model.id () : qstr::the_gun.id ());
		qc::VR_Test_Check (t3, Str (QI (F (OFS_RETURN))));
		if (G->vr_at_w != G->world)
		{
			bi::localcmd (bi::sprintf (qstr::echo_attachguns_mark_world_s_nl, E (G->vr_at_w)->model.bits ()));
		}
		qc::VR_AT_To (13.0f);
		return;
	}
	if ((G->vr_at_s == 13.0f) && (u > 0.400000006f))
	{
		bi::localcmd (qstr::vr_attach_report_nl);
		qc::VR_AT_To (14.0f);
		return;
	}
	if ((G->vr_at_s == 14.0f) && (u > 0.100000001f))
	{
		if (G->vr_at_w != G->world)
		{
			bi::remove (G->vr_at_w);
		}
		G->vr_atg_i = G->vr_atg_i + 1.0f;
		qc::VR_AT_To (G->vr_atg_i < qk::VR_ATG_COUNT ? 0.0f : 20.0f);
		return;
	}
	if (G->vr_at_s == 20.0f)
	{
		bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (p)->v_viewangle.y);
		int oldSelf = G->self.ofs ();
		float k = 0.0f;
		while (frame.turn () && (k < 5.0f))
		{
			int e = bi::spawn ().ofs ();
			bi::setorigin (Ent (e), (E (oldSelf)->origin + (G->v_forward * 60.0f)) + ((G->v_right * (k - 2.0f)) * 40.0f));
			game::ref (G->vr_atg_pks, k) = e;
			G->self = Ent (e);
			if (k == 0.0f)
			{
				qc::weapon_nailgun (game::self ());
			}
			if (k == 1.0f)
			{
				qc::weapon_grenadelauncher (game::self ());
			}
			if (k == 2.0f)
			{
				qc::weapon_rocketlauncher (game::self ());
			}
			if (k == 3.0f)
			{
				qc::weapon_lightning (game::self ());
			}
			if (k == 4.0f)
			{
				qc::weapon_proximity_gun (game::self ());
			}
			G->self = Ent (oldSelf);
			k = k + 1.0f;
		}
		bi::localcmd (qstr::echo_attachguns_mark_pickup_progs_g);
		qc::VR_AT_To (21.0f);
		return;
	}
	if ((G->vr_at_s == 21.0f) && (u > 0.5f))
	{
		bi::localcmd (qstr::vr_attach_report_nl);
		qc::VR_AT_To (22.0f);
		return;
	}
	t5 = u > 0.200000003f;
	if ((G->vr_at_s == 22.0f) && t5)
	{
		float k2 = 0.0f;
		while (frame.turn () && (k2 < 5.0f))
		{
			t3 = game::at (G->vr_atg_pks, k2) != G->world.ofs ();
			if (QI (t3))
			{
				t5 = E (game::at (G->vr_atg_pks, k2))->model.bits ();
				t5 = QCPP_SNE (QI (t5), qstr::empty);
			}
			if (t3 && t5)
			{
				bi::remove (Ent (QI (F (g::vr_atg_pks + game::arrayIndex (k2, 5)))));
			}
			game::ref (G->vr_atg_pks, k2) = G->world.ofs ();
			k2 = k2 + 1.0f;
		}
		qc::VR_AT_To (99.0f);
		return;
	}
	if (G->vr_at_s == 99.0f)
	{
		qc::VR_AT_Finish ();
	}
}

// vr_attach_test.qc:1645
float VR_AER_Wid (float i)
{
	const FnFrame frame (fnum::VR_AER_Wid);
	if (i == 0.0f)
	{
		return WID_SHOTGUN;
	}
	if (i == 1.0f)
	{
		return WID_SUPER_SHOTGUN;
	}
	if (i == 2.0f)
	{
		return WID_NAILGUN;
	}
	// (the GL, prox and RL, held in both hands: bayofix, V drives them with both)
	if (i >= 8.0f)
	{
		return qc::VR_ATG_Wid (i - 7.0f);
	}
	// (the thunderbolt .. the revolver: test 96's; 4 the AD Plasma Gun)
	return qc::VR_ATG_Wid (i + 1.0f);
}

// vr_attach_test.qc:1654
float VR_AER_Heavy ()
{
	QCPP_FN (VR_AER_Heavy);
	float wid = qc::VR_AER_Wid (G->vr_atg_i);
	return (wid == WID_GRENADE_LAUNCHER) || (wid == WID_PROXIMITY_GUN) || (wid == WID_ROCKET_LAUNCHER);
}

// vr_attach_test.qc:1661
void VR_AER_Fire (Ent self, float u, Ent r)
{
	QCPP_FN (VR_AER_Fire);
	int p = self.ofs ();
	float want = u < qk::VR_AER_FOR;
	if (want && (qc::VR_AER_Wid (G->vr_atg_i) == WID_REVOLVER))
	{
		want = (u - (qbi::floor (u / qk::VR_AER_PULSE) * qk::VR_AER_PULSE)) < qk::VR_AER_ON;
	}
	if (want != G->vr_aer_press)
	{
		G->vr_aer_press = want;
		qc::VR_AT_Trigger (want);
	}
	Ent (p).set (&qfields::ammo_cells, 200.0f);
	Ent (p).set (&qfields::ammo_rockets, 200.0f);
	Ent (p).set (&qfields::ammo_nails, 200.0f);
	Ent (p).set (&qfields::ammo_shells, 200.0f);
	if (r != G->world)
	{
		r.set (&qfields::wi_clip, qc::VR_ClipSizeOf (self, qc::VR_AER_Wid (G->vr_atg_i), r));
	}
}

// vr_attach_test.qc:1681
void VR_AER_PhaseStart (Ent self)
{
	QCPP_FN (VR_AER_PhaseStart);
	G->vr_aer_n0 = G->vr_wfired_shots;
	G->vr_aer_p0 = G->vr_wfired_propshots;
	G->vr_aer_s0 = G->vr_lg_starts;
	G->vr_aer_fc = 0.0f;
	G->vr_aer_flast = -1.0f;
	G->vr_aer_press = 0.0f;
	qc::VRSetAttackFinished (self, qk::cVR_MainHand, 0.0f);
}

// vr_attach_test.qc:1692
void VR_AER_FrameSeen (float xFrame)
{
	QCPP_FN (VR_AER_FrameSeen);
	if ((G->vr_aer_flast >= 0.0f) && (xFrame != G->vr_aer_flast))
	{
		G->vr_aer_fc = G->vr_aer_fc + 1.0f;
	}
	G->vr_aer_flast = xFrame;
}

// vr_attach_test.qc:1701
void VR_AER_Frame ()
{
	QCPP_ENTERF (4349);
	float ternary_77519, t7;
	int p = G->self.ofs ();
	float u = G->time - G->vr_at_t0;
	float h = qk::cVR_MainHand;
	int w = qc::VR_EH_Blade (game::self ()).ofs ();
	int what = qc::VR_Attach_HandModel (Ent (p), h).id ();
	if (G->vr_aer_settle != 0.0f)
	{
		// (89: the hand is empty once it lets go)
		what = qc::WeaponIdToWeaponName (qc::VR_AER_Wid (G->vr_atg_i)).id ();
	}
	if ((u > qk::VR_ET_GIVEUP) && (G->vr_at_s != 99.0f))
	{
		bi::sprintf (qstr::timed_out_gun_g_state_g, G->vr_atg_i, G->vr_at_s);
		qc::VR_Test_Check (0.0f, Str (QI (F (OFS_RETURN))));
		qc::VR_AT_To (99.0f);
	}
	qc::VR_AT_HoldGrunt ();
	if (G->vr_at_s == 0.0f)
	{
		bi::setorigin (Ent (p), G->vr_eh_home - glm::vec3 (0.0f, 40.0f, 0.0f));
		QSETV3 (p, fld::velocity, 314680, glm::vec3 (0.0f, 0.0f, 0.0f));
		// (the launchers' blasts at the grunt: VR_ATG_Frame's note)
		QSETF (p, fld::flags, 314684, (float)((int)E (p)->flags | (int)qk::FL_GODMODE));
		qc::VRSetHandEmpty (Ent (p), qk::cVR_OffHand);
		qc::VRSetHandEmpty (Ent (p), h);
		qc::VR_EH_Give (game::self (), qc::VR_AER_Wid (G->vr_atg_i), 0.0f);
		G->vr_at_rec = qc::VRGetEntWeaponInst (Ent (p), h);
		QSETF (G->vr_at_rec, fld::wi_adup, 314706, G->vr_atg_i == 4.0f ? qk::ad_IT_UPGRADE_LG : 0.0f);
		I (OFS_RETURN) = qc::VR_Attach_HandModel (Ent (p), h).id ();
		QSETI (p, fld::weaponmodel, 314711, I (OFS_RETURN));
		QSETF (G->vr_at_rec, fld::wi_attach, 314713, G->vr_at_kind);
		qc::W_SetCurrentAmmoFor (game::self (), h);
		float t0 = qc::VR_AER_Heavy ();
		if (t0 != 0.0f)
		{
			F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_scratch2);
		}
		if (t0 && F (OFS_RETURN))
		{
			qc::VRGiveEntWeapon (Ent (p), qk::cVR_OffHand, WID_AXE, 0.0f, 0.0f);
			qc::W_SetCurrentAmmoFor (game::self (), qk::cVR_OffHand);
		}
		qc::VR_PE_Grunt (42.0f);
		QSETF (G->vr_et_m, fld::health, 314735, qk::VR_AT_HEALTH);
		qc::VR_AER_Fire (game::self (), qk::VR_AER_FOR, G->vr_at_rec);
		qc::VR_AT_To (1.0f);
		QCPP_LEAVE ();
		return;
	}
	if ((G->vr_at_s == 1.0f) && (u > 0.400000006f))
	{
		qc::VR_AER_PhaseStart (game::self ());
		qc::VR_AT_To (2.0f);
		QCPP_LEAVE ();
		return;
	}
	if (G->vr_at_s == 2.0f)
	{
		qc::VR_AER_Fire (game::self (), u, G->vr_at_rec);
		qc::VR_AER_FrameSeen (
		    (E (G->self)->weaponframe * (h != qk::cVR_OffHand)) + (E (G->self)->weaponframe2 * (h == qk::cVR_OffHand)));
		// if(u >= VR_AER_FOR + 0.5)
		if (!(u >= 2.04999995f))
		{
			QCPP_LEAVE ();
			return;
		}
		G->vr_aer_shots = G->vr_wfired_shots - G->vr_aer_n0;
		G->vr_aer_frames = G->vr_aer_fc;
		G->vr_aer_starts = G->vr_lg_starts - G->vr_aer_s0;
		bi::dprint (
		    bi::sprintf (qstr::embedrate_s_in_the_hand_g, what, G->vr_aer_shots, G->vr_aer_frames, G->vr_aer_starts));
		if (G->vr_et_m != G->world)
		{
			// (a fresh grunt to stab: the shots' pain frames may have it bent off the thrust's line)
			bi::remove (G->vr_et_m);
		}
		qc::VR_PE_Grunt (42.0f);
		QSETF (G->vr_et_m, fld::health, 314783, qk::VR_AT_HEALTH);
		qc::VR_AT_To (6.0f);
		QCPP_LEAVE ();
		return;
	}
	if ((G->vr_at_s == 6.0f) && (u > 0.600000024f))
	{
		if (qc::VR_AER_Heavy () != 0.0f)
		{
			t7 = !(!(float)((int)E (p)->vrbits0 & (int)qk::QVR_VRBITS0_2H_AIMING));
			t7 = t7 == float (!qbi::cvar_hget (G->cvarh_scratch2));
			bi::sprintf (qstr::s_held_in_s_hands_as,
			             what,
			             qbi::cvar_hget (G->cvarh_scratch2) != 0.0f ? qstr::one_of_its.id () : qstr::both.id ());
			qc::VR_Test_Check (t7, Str (QI (F (OFS_RETURN))));
		}
		bi::localcmd (qstr::vr_flat_punch_v_nl);
		qc::VR_AT_To (3.0f);
		QCPP_LEAVE ();
		return;
	}
	if ((G->vr_at_s == 3.0f) && ((w != G->world.ofs ()) || (u > 0.899999976f)))
	{
		t7 = (w != G->world.ofs ()) && (qc::VR_PropFire_Held (Ent (p), h).ofs () == w);
		bi::sprintf (qstr::s_v_sticks_it_the_hand, what);
		qc::VR_Test_Check (t7, Str (QI (F (OFS_RETURN))));
		G->vr_at_w = Ent (w);
		qc::VR_AT_To (w != G->world.ofs () ? (G->vr_aer_settle != 0.0f ? 20.0f : 4.0f) : 10.0f);
		QCPP_LEAVE ();
		return;
	}
	if ((G->vr_at_s == 20.0f) && (u > 0.300000012f))
	{
		qc::VR_AER_Fire (game::self (), 0.0f, Ent (QI (E (G->vr_at_w)->weaponinst.bits ())));
		if (E (G->vr_at_w)->frame != 0.0f)
		{
			G->vr_aer_n0 = G->vr_wfired_shots;
			G->vr_aer_s0 = G->vr_pfire_settles;
			G->vr_aer_fc = 0.0f;
			G->vr_aer_flast = E (G->vr_at_w)->frame;
			bi::dprint (bi::sprintf (qstr::embedsettle_s_let_go_of_on, what, E (G->vr_at_w)->frame));
			qc::VR_Embed_DropHands (G->vr_at_w, qstr::test);
			qc::VR_AT_To (21.0f);
			QCPP_LEAVE ();
			return;
		}
		if (!(u > 1.79999995f))
		{
			QCPP_LEAVE ();
			return;
		}
		bi::sprintf (qstr::s_the_stuck_gun_fired_its, what, E (G->vr_at_w)->frame);
		qc::VR_Test_Check (0.0f, Str (QI (F (OFS_RETURN))));
		qc::VR_AT_To (10.0f);
		QCPP_LEAVE ();
		return;
	}
	if (G->vr_at_s == 21.0f)
	{
		qc::VR_AER_Fire (game::self (), 0.0f, Ent (QI (E (G->vr_at_w)->weaponinst.bits ())));
		qc::VR_AER_FrameSeen (E (G->vr_at_w)->frame);
		if (!((E (G->vr_at_w)->frame == 0.0f) || (u > 1.20000005f)))
		{
			QCPP_LEAVE ();
			return;
		}
		float more = G->vr_wfired_shots - G->vr_aer_n0;
		float wid2 = qc::VR_AER_Wid (G->vr_atg_i);
		float shots2 = (wid2 == WID_SHOTGUN) || (wid2 == WID_SUPER_SHOTGUN);
		bi::dprint (
		    bi::sprintf (qstr::embedsettle_s_at_rest_in_g, what, u, G->vr_aer_fc, G->vr_pfire_settles - G->vr_aer_s0, more));
		t7 = E (G->vr_at_w)->frame == 0.0f;
		bi::sprintf (qstr::s_let_go_of_mid_animation, what, E (G->vr_at_w)->frame, u);
		qc::VR_Test_Check (t7, Str (QI (F (OFS_RETURN))));
		t7 = more == 0.0f;
		bi::sprintf (qstr::s_let_go_of_the_trigger, what, more);
		qc::VR_Test_Check (t7, Str (QI (F (OFS_RETURN))));
		t7 = (!shots2) || (G->vr_aer_fc >= 4.0f);
		bi::sprintf (qstr::s_its_shot_s_frames_run, what, G->vr_aer_fc);
		qc::VR_Test_Check (t7, Str (QI (F (OFS_RETURN))));
		I (OFS_RETURN) = qc::VR_PropFire_Held (Ent (p), h).ofs ();
		t7 = I (OFS_RETURN) == G->world.ofs ();
		bi::sprintf (qstr::s_the_hand_let_go_of, what);
		qc::VR_Test_Check (t7, Str (QI (F (OFS_RETURN))));
		qc::VR_AT_To (10.0f);
		QCPP_LEAVE ();
		return;
	}
	if ((G->vr_at_s == 4.0f) && (u > 0.300000012f))
	{
		qc::VR_AER_PhaseStart (game::self ());
		G->vr_at_health = G->vr_et_m != G->world ? E (G->vr_et_m)->health : 0.0f;
		qc::VR_AT_To (5.0f);
		QCPP_LEAVE ();
		return;
	}
	if (G->vr_at_s == 5.0f)
	{
		qc::VR_AER_Fire (game::self (), u, Ent (QI (E (G->vr_at_w)->weaponinst.bits ())));
		qc::VR_AER_FrameSeen (E (G->vr_at_w)->frame);
		// if(u >= VR_AER_FOR + 0.5)
		if (!(u >= 2.04999995f))
		{
			QCPP_LEAVE ();
			return;
		}
		float shots = G->vr_wfired_shots - G->vr_aer_n0;
		float fromProp = G->vr_wfired_propshots - G->vr_aer_p0;
		float starts = G->vr_lg_starts - G->vr_aer_s0;
		float hurt = G->vr_et_m != G->world ? G->vr_at_health - E (G->vr_et_m)->health : 0.0f;
		float wid = qc::VR_AER_Wid (G->vr_atg_i);
		float delayed = (wid == WID_GRENADE_LAUNCHER) || float (wid == WID_PROXIMITY_GUN);
		bi::dprint (bi::sprintf (qstr::embedrate_s_stuck_g_shots_g, what, shots, fromProp, G->vr_aer_fc, starts, hurt));
		t7 = G->vr_aer_shots >= 1.0f && qbi::fabs (shots - G->vr_aer_shots) <= (G->vr_aer_shots * 0.0500000007f);
		bi::sprintf (qstr::s_stuck_fires_as_fast_as, what, shots, G->vr_aer_shots);
		qc::VR_Test_Check (t7, Str (QI (F (OFS_RETURN))));
		t7 = (shots >= 1.0f) && float (fromProp == shots);
		bi::sprintf (qstr::s_stuck_every_shot_s_flash, what, fromProp, shots);
		qc::VR_Test_Check (t7, Str (QI (F (OFS_RETURN))));
		if (G->vr_aer_frames == 0.0f)
		{
			ternary_77519 = 1.0f;
		}
		else
		{
			F (OFS_RETURN) = qbi::fabs (G->vr_aer_fc - G->vr_aer_frames);
			F (OFS_PARM0) = 1.0f;
			F (OFS_PARM1) = G->vr_aer_frames * 0.100000001f;
			t7 = F (OFS_RETURN);
			QCPP_BUILTIN (315049, 2, 58); // max
			ternary_77519 = t7 <= F (OFS_RETURN);
		}
		bi::sprintf (qstr::s_stuck_its_frames_go_on, what, G->vr_aer_fc, G->vr_aer_frames);
		qc::VR_Test_Check (ternary_77519, Str (QI (F (OFS_RETURN))));
		t7 = (starts == G->vr_aer_starts) && ((wid != WID_LIGHTNING) || (G->vr_atg_i == 4.0f) || (starts == 1.0f));
		bi::sprintf (qstr::s_stuck_its_start_sound_as, what, starts, G->vr_aer_starts);
		qc::VR_Test_Check (t7, Str (QI (F (OFS_RETURN))));
		t7 = (hurt > 0.0f) || delayed;
		bi::sprintf (qstr::s_stuck_the_grunt_hurt_g,
		             what,
		             hurt,
		             delayed != 0.0f ? qstr::a_delayed_blast_not_required.id () : qstr::empty.id ());
		qc::VR_Test_Check (t7, Str (QI (F (OFS_RETURN))));
		qc::VR_AT_To (10.0f);
		QCPP_LEAVE ();
		return;
	}
	if (G->vr_at_s == 10.0f)
	{
		if (w != G->world.ofs ())
		{
			qc::VR_Embed_DropHands (Ent (w), qstr::test);
			bi::remove (Ent (w));
		}
		else
		{
			if (G->vr_aer_settle && (G->vr_at_w != G->world) && QCPP_SNE (E (G->vr_at_w)->model, G->string_null))
			{
				// (89: let go of, still stuck)
				bi::remove (G->vr_at_w);
			}
		}
		G->vr_at_w = G->world;
		if (G->vr_et_m != G->world)
		{
			bi::remove (G->vr_et_m);
			G->vr_et_m = G->world;
		}
		qc::VRSetHandEmpty (Ent (p), qk::cVR_OffHand);
		G->vr_atg_i = G->vr_atg_i + 1.0f;
		qc::VR_AT_To ((G->vr_atg_i < qk::VR_AER_COUNT) && (G->vr_atg_i < G->vr_aer_to) ? 0.0f : 99.0f);
		QCPP_LEAVE ();
		return;
	}
	if (G->vr_at_s == 99.0f)
	{
		qc::VR_AT_Finish ();
	}
	QCPP_LEAVE ();
	return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).

#endif // QVR_TESTS
