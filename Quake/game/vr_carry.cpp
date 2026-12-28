// vr_carry.cpp -- the game code of QuakeC's vr_carry.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "vr/vr_shared_world.hpp"
#include "vr_foegrab_notice.h"
#include "decls/vr_carry.h"
#include "decls/combat.h"
#include "vr_gibblast.h"
#include "decls/frikbot.h"
#include "decls/items.h"
#include "decls/vr.h"
#include "decls/vr_ad.h"
#include "decls/vr_agarmor.h"
#include "decls/vr_armedgrunt.h"
#include "decls/vr_grapple.h"
#include "decls/vr_melee.h"
#include "decls/vr_reload.h"
#include "decls/vr_run.h"
#include "decls/vr_smallgibs.h"
#include "decls/vr_util.h"
#include "decls/vr_wpnholster.h"
#include "decls/weapons.h"
#include "gview/vr_carry.h"
#include "../vr/tunables/vr_tunables_misc_p.hpp"
#include "../console.h"
#include "../vr/vr_axestick.hpp"
#include "game_fields.h"
#include "game_ent.h"
#include "../vr/vr_box3d.hpp"
#include "../vr/vr_grip.hpp"
#include "../vr/vr_carry2h.hpp"
#include "vr_radiuslist.h"
#include "vr_flatlighter.h"
#include "vr/vr_weapon_ids.h"

namespace
{
// VR_Gib_TriggerRemove's burst: no sound, no small gibs (fixes1206; never saved: set and cleared within one call)
qvr::seat::SharedWorld<bool, qvr::seat::Replication::Authoritative> gibBurstQuiet {"quiet burst"};
namespace fld
{
constexpr int carry_offset_x = 1097;
constexpr int carry_offset_y = 1098;
constexpr int carry_offset_z = 1099;
constexpr int vr_spin = 351;
constexpr int vr_gib = 554;
constexpr int vr_throw_self = 683;
constexpr int vr_letgo_fall = 685;
constexpr int carry_teleported = 1108;
constexpr int nextthink = 46;
constexpr int nextthink2 = 123;
constexpr int vr_gib_hp = 1159;
} // namespace fld
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_Skewer_Link = 986;
constexpr int VR_Skewer_ListRebuild = 987;
constexpr int VR_Skewer_ListFrom = 988;
constexpr int VR_Skewer_ListFirst = 989;
constexpr int VR_Skewer_ListNext = 990;
constexpr int VR_Skewer_Gone = 991;
constexpr int VR_Skewer_Frame = 992;
constexpr int VR_Carry_Held = 993;
constexpr int VR_Hand_KindOf = 994;
constexpr int VR_Hand_Set = 995;
constexpr int VR_Hand_Take = 996;
constexpr int VR_Hand_Release = 997;
constexpr int VR_Hand_SetBusyEnt = 998;
constexpr int VR_Hand_Busy = 999;
constexpr int VR_Hand_Unbusy = 1000;
constexpr int VR_Hand_DeriveHand = 1001;
constexpr int VR_Hand_HeldOff = 1002;
constexpr int VR_Hand_Derive = 1003;
constexpr int VR_Hand_BusyHolds = 1004;
constexpr int VR_Hand_ReleaseThing = 1005;
constexpr int VR_Hand_RekindHand = 1006;
constexpr int VR_Hand_Rekind = 1007;
constexpr int VR_Hand_Check = 1008;
constexpr int VR_Hand_Frame = 1009;
constexpr int VR_Carry_IsHolding = 1010;
constexpr int VR_Carry_Loose = 1011;
constexpr int VR_Carry_Forget = 1012;
constexpr int VR_Carry_PunchMult = 1013;
constexpr int VR_Carry_BodyPushes = 1014;
constexpr int VR_Carry_Hanging = 1015;
constexpr int VR_Carry_FloatGrace = 1016;
constexpr int VR_Carry_FloatGraceGrip = 1017;
constexpr int VR_Carry_FloatGraceFrame = 1018;
constexpr int VR_Carry_Nudge = 1019;
constexpr int VR_Carry_GrabSound = 1020;
constexpr int VR_Carry_FitToHand = 1021;
constexpr int VR_Carry_Start = 1022;
constexpr int VR_Carry_Regrip = 1023;
constexpr int VR_Thrown_Mass = 1024;
constexpr int VR_Thrown_Lenient = 1025;
constexpr int VR_Thrown_HitSpeed = 1027;
constexpr int VR_Thrown_HeavyMult = 1028;
constexpr int VR_Thrown_2hMult = 1029;
constexpr int VR_Thrown_Damage = 1030;
constexpr int VR_Throw_Spin = 1031;
constexpr int VR_Throw_TwoHanded = 1032;
constexpr int VR_Throw_2hRecent = 1033;
constexpr int VR_Throw_Inherit = 1034;
constexpr int VR_Throw_BackProject = 1035;
constexpr int VR_Throw_HandMayStrike = 1036;
constexpr int VR_SmallGib_BlowSpared = 1037;
constexpr int VR_Throw_SparedBlows = 1038;
constexpr int VR_Throw_SelfStart = 1039;
constexpr int VR_Throw_Thrower = 1040;
constexpr int VR_Throw_SelfFrame = 1041;
constexpr int VR_Prop_Approach = 1042;
constexpr int VR_Prop_ImpactWeight = 1043;
constexpr int VR_Prop_Flung = 1044;
constexpr int VR_Carry_Throw = 1045;
constexpr int VR_Carry_ThrowVel = 1046;
constexpr int VR_Carry_Release = 1047;
constexpr int VR_CollectFx_Note = 1048;
constexpr int VR_CollectFx_Send = 1049;
constexpr int VR_Carry_IsCollectable = 1050;
constexpr int VR_Carry_ItemsFrame = 1051;
constexpr int VR_Carry_FullCue = 1052;
constexpr int VR_Carry_Take = 1053;
constexpr int VR_Carry_On = 1054;
constexpr int VR_Carry_AutoCollect = 1055;
constexpr int VR_Carry_AtHolster = 1056;
constexpr int VR_Carry_HoldGiven = 1057;
constexpr int VR_Carry_GivenHeld = 1058;
constexpr int VR_Carry_HandFrame = 1059;
constexpr int VR_Carry_FollowTeleported = 1060;
constexpr int VR_Carry_Teleported = 1061;
constexpr int VR_Carry_Follow = 1062;
constexpr int VR_Carry_Dead = 1063;
constexpr int VR_Carry_KeepAlive = 1064;
constexpr int VR_Carry_TrySecondHand = 1065;
constexpr int VR_Carry_EndTwoHands = 1066;
constexpr int VR_Carry_TwoHandFrame = 1067;
constexpr int VR_Carry_GripPressed = 1068;
constexpr int VR_Ragdoll_Handtouch = 1069;
constexpr int VR_Ragdoll_LetGo = 1070;
constexpr int VR_Ragdoll_HandSpares = 1071;
constexpr int VR_Ragdoll_HandFrame = 1072;
constexpr int VR_Carry_Handtouch = 1073;
constexpr int VR_Carry_Weapontouch = 1074;
constexpr int VR_Gib_Touch = 1075;
constexpr int VR_Gib_FadeAnew = 1076;
constexpr int VR_MakeGibGrabbable = 1077;
constexpr int VR_Gib_IsDestroyable = 1078;
constexpr int VR_SmallGib_BlowBursts = 1079;
constexpr int VR_Gib_Hit = 1080;
constexpr int VR_Gib_MakeDestroyable = 1081;
constexpr int VR_Gib_TurnedByThrower = 1082;
constexpr int VR_Gib_HardThrow = 1083;
constexpr int VR_Gib_BurstSpeed = 1084;
constexpr int VR_Gib_Impact = 1085;
constexpr int VR_Prop_Kind = 1086;
constexpr int VR_Prop_KindName = 1087;
constexpr int VR_Prop_Full = 1088;
constexpr int VR_Prop_BreakSpeed = 1089;
constexpr int VR_Prop_HandWearFrom = 1090;
constexpr int VR_Prop_WearFrom = 1091;
constexpr int VR_Prop_Wear = 1092;
constexpr int VR_Prop_Impact = 1093;
constexpr int VR_Prop_BlowDamage = 1094;
constexpr int VR_Prop_HeldSmash = 1095;
constexpr int VR_Gib_HandImpact = 1096;
constexpr int VR_Gib_Think2 = 1097;
constexpr int VR_Gib_Released = 1098;
constexpr int VR_Gib_Damage = 1099;
constexpr int VR_Gib_Die = 1100;
constexpr int VR_Head_StopFlies = 1101;
constexpr int VR_Head_RemoveSilenced = 1102;
constexpr int VR_BloodMist = 1103;
constexpr int VR_Gib_Middle = 1104;
constexpr int VR_Gib_Burst = 1105;
constexpr int VR_Dummy_Clean = 1106;
constexpr int VR_Gore_Bleeds = 1107;
constexpr int VR_Gore_Hit = 1108;
constexpr int VR_Gore_Burst = 1109;
constexpr int VR_Gore_Gibbed = 1110;
constexpr int VR_Gore_Killed = 1111;
constexpr int VR_Gore_Fling = 1112;
constexpr int VR_Gore_Stick = 1113;
constexpr int VR_Gore_Handover = 1114;
constexpr int VR_Gib_FlingThink2 = 1115;
constexpr int VR_Gore_WatchFling = 1116;
constexpr int VR_Gib_StuckThink2 = 1117;
constexpr int VR_Gib_StrikeDamage = 1118;
constexpr int VR_Gib_Blow = 1119;
constexpr int VR_Gib_Struck = 1120;
constexpr int VR_Slab = 1121;
constexpr int VR_SegmentBox = 1122;
constexpr int VR_Gib_HeldByOther = 1123;
constexpr int VR_Gib_OnLine = 1124;
constexpr int VR_Gib_KnockOut = 1125;
constexpr int VR_Gib_TraceHeld = 1126;
constexpr int VR_Gib_HeldFrameHand = 1127;
constexpr int VR_Gib_HeldFrame = 1128;
constexpr int VR_Carry_Setup = 1129;
constexpr int health_touch = 809;
constexpr int BackpackTouch = 875;
constexpr int SUB_Null = 879;
constexpr int SUB_NullPain = 880;
constexpr int SUB_Remove = 881;
constexpr int MGH_horde_health_touch = 1853;
constexpr int barrel_explode = 2417;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm a_blow {54339}; // "a blow"
constexpr game::StrImm a_hand_s_blow_held_in {54349}; // "a hand's blow, held in the other"
constexpr game::StrImm a_hand_s_touch {54343}; // "a hand's touch"
constexpr game::StrImm a_surface_facing_2f_up_0f {54321}; // " (a surface facing %.2f up, %.0f into it)"
constexpr game::StrImm a_two_handed_throw {54291}; // " (a two-handed throw)"
constexpr game::StrImm a_weapon {54244}; // "a weapon"
constexpr game::StrImm at {53810}; // " at "
constexpr game::StrImm base_1f_x_2f_speed_x {54253}; // " (base %.1f x%.2f, speed x%.2f, weight x%.2f), by %s\n"
constexpr game::StrImm breakablewallwithrubble {54300}; // "breakablewallwithrubble"
constexpr game::StrImm broken {54309}; // "broken"
constexpr game::StrImm burst {54220}; // "burst"
constexpr game::StrImm carry_both_hands_let_go_nl {54279}; // "carry: both hands let go\n"
constexpr game::StrImm carry_both_hands_nl {54277}; // "carry: both hands\n"
constexpr game::StrImm carry_both_hands_place_kept_from {54284}; // "carry: both hands' place kept from it (%s, %.0f units off..."
constexpr game::StrImm carry_both_hands_pulled_off_it {54280}; // "carry: both hands pulled off it, dropped\n"
constexpr game::StrImm carry_dead_let_go_nl {54274}; // "carry: dead, let go\n"
constexpr game::StrImm carry_full_up_s_hand_g {54264}; // "carry: full up (%s, hand %g)\n"
constexpr game::StrImm carry_held_in_both_hands_stuck {54287}; // "carry: held in both hands, stuck behind %s\n"
constexpr game::StrImm carry_into_the_pack_nl {54269}; // "carry: into the pack\n"
constexpr game::StrImm carry_kept_by_hand_g_moved {54283}; // "carry: kept by hand %g, moved %.2f units by the let-go\n"
constexpr game::StrImm carry_let_go_nl {54268}; // "carry: let go\n"
constexpr game::StrImm carry_lost_both_hands_nl {54278}; // "carry: lost (both hands)\n"
constexpr game::StrImm carry_lost_nl {54267}; // "carry: lost\n"
constexpr game::StrImm carry_one_hand_let_go_held {54282}; // "carry: one hand let go, held in the other\n"
constexpr game::StrImm carry_one_hand_pulled_off_it {54281}; // "carry: one hand pulled off it, held in the other\n"
constexpr game::StrImm carry_released_3f_s_ago_from {54261}; // "carry: released %.3f s ago: from %v, %v (%.0f u/s) by now\n"
constexpr game::StrImm carry_s_held_at_v_forward {54234}; // "carry: %s held at %v (forward, right, up) of the hand, tu..."
constexpr game::StrImm carry_stopped_at_the_body_let {54271}; // "carry: stopped at the body, let go\n"
constexpr game::StrImm carry_stuck_at {54272}; // "carry: stuck at "
constexpr game::StrImm carry_taken_at_once_hand_g {54266}; // "carry: taken at once (hand %g)\n"
constexpr game::StrImm carry_taken_nl {54235}; // "carry: taken\n"
constexpr game::StrImm carry_teleported_with_the_player_moved {54270}; // "carry: teleported with the player, moved by %v\n"
constexpr game::StrImm carry_the_other_hand_is_not {54275}; // "carry: the other hand is not within reach\n"
constexpr game::StrImm carry_thrown_at {54255}; // "carry: thrown at "
constexpr game::StrImm carry_with_your_motion_0f_u {54262}; // "carry: with your motion (%.0f u/s): %v (%.0f u/s)\n"
constexpr game::StrImm comma_space {54021}; // ", "
constexpr game::StrImm damaged_by_1f_1f_of_0f {54310}; // "damaged by %.1f, %.1f of %.0f left"
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm explosive {54307}; // "explosive"
constexpr game::StrImm fisthit_wav {53746}; // "fisthit.wav"
constexpr game::StrImm floatgrab_2f_s_s_knocked_loose {54224}; // "floatgrab: %.2f s: %s knocked loose by the %s hand at %.2..."
constexpr game::StrImm floatgrab_2f_s_s_reached_by {54217}; // "floatgrab: %.2f s: %s reached by the %s hand at %.2f m/s\n"
constexpr game::StrImm for_ {54324}; // " for "
constexpr game::StrImm forget {54213}; // "forget"
constexpr game::StrImm func_explode {53698}; // "func_explode"
constexpr game::StrImm gib {54301}; // "gib"
constexpr game::StrImm gib_2 {54350}; // "gib: "
constexpr game::StrImm gib_bounced_off_the_hit_v {54313}; // "gib: bounced off the hit: %v to %v\n"
constexpr game::StrImm gib_burst_at_v_its_origin {54328}; // "gib: burst at %v (its origin %v)\n"
constexpr game::StrImm gib_falls_at_v_s_s {54333}; // "gib: falls at %v (%s)%s"
constexpr game::StrImm gib_hit_by {54323}; // "gib: hit by "
constexpr game::StrImm gib_impact_s_at_2f_of {54297}; // "gib: impact (%s) at %.2f of its burst speed: %s\n"
constexpr game::StrImm gib_shot_in_the_other_hand {54345}; // "gib: shot in the other hand\n"
constexpr game::StrImm gib_struck {54295}; // "gib: struck "
constexpr game::StrImm gib_struck_by_a_blow_at {54338}; // "gib: struck by a blow at "
constexpr game::StrImm gib_struck_by_the_other_hand {54348}; // "gib: struck by the other hand at "
constexpr game::StrImm gib_struck_by_the_s_hand {54342}; // "gib: struck by the %s hand's touch at %.2f m/s, %.2f s af..."
constexpr game::StrImm gib_struck_the_world_at_1f {54315}; // "gib: struck the world at %.1f, %.2f s after it was let go..."
constexpr game::StrImm gib_struck_the_world_at_1f_2 {54319}; // "gib: struck the world at %.1f (turned by %.1f), %.2f s af..."
constexpr game::StrImm gib_stuck_at {54332}; // "gib: stuck at "
constexpr game::StrImm gib_thrown_at {54322}; // "gib: thrown at "
constexpr game::StrImm gib_thrown_hard_the_hand_at {54317}; // "gib: thrown hard (the hand at %.1f m/s) into the world at..."
constexpr game::StrImm gib_turned_by_its_thrower_s {54314}; // "gib: turned by its thrower's body or hands at %.1f, %.2f ..."
constexpr game::StrImm glass {54304}; // "glass"
constexpr game::StrImm handslot_clash_s_hand_busy_kind {54203}; // "handslot: clash: %s hand busy (kind %g, %s) while kind %g\n"
constexpr game::StrImm handslot_clash_s_hand_holds_an {54206}; // "handslot: clash: %s hand holds an enemy and the flashlight\n"
constexpr game::StrImm handslot_clash_s_hand_takes_s {54200}; // "handslot: clash: %s hand takes %s over busy kind %g\n"
constexpr game::StrImm handslot_held_off_g_1_the {54208}; // "handslot: held off %g (1 the off hand, 2 the main): kinds..."
constexpr game::StrImm handslot_mismatch_s_hand_holds_s {54212}; // "handslot: mismatch: %s hand holds %s, kind %g, its kind %g\n"
constexpr game::StrImm handslot_s_hand_busy_kind_g {54204}; // "handslot: %s hand busy (kind %g, %s)\n"
constexpr game::StrImm handslot_s_hand_free_kind_g {54205}; // "handslot: %s hand free (kind %g, %s)\n"
constexpr game::StrImm handslot_s_hand_lets_go_of {54202}; // "handslot: %s hand lets go of %s (%s)\n"
constexpr game::StrImm handslot_s_hand_s_s_now {54209}; // "handslot: %s hand's %s now kind %g (was %g)\n"
constexpr game::StrImm handslot_s_hand_takes_s_kind {54201}; // "handslot: %s hand takes %s (kind %g)\n"
constexpr game::StrImm handslot_stale_s_hand_busy_kind {54210}; // "handslot: stale: %s hand busy (kind %g) no longer\n"
constexpr game::StrImm head_flies_stopped_at {54327}; // "head: flies stopped at "
constexpr game::StrImm held_smashed_into_s_at_2f {54312}; // "held, smashed into %s at %.2f m/s"
constexpr game::StrImm in_its_blow_grace {54341}; // " in its blow grace"
constexpr game::StrImm in_solid {54285}; // "in solid"
constexpr game::StrImm item_health {54263}; // "item_health"
constexpr game::StrImm its_time {54334}; // "its time"
constexpr game::StrImm knight_sword2_wav {54237}; // "knight/sword2.wav"
constexpr game::StrImm left_nl {54325}; // " left\n"
constexpr game::StrImm letgo {54260}; // "letgo"
constexpr game::StrImm letgo_s_s_first_fall_over {54246}; // "letgo: %s's first fall over %.2f s after it was let go (%..."
constexpr game::StrImm main {53500}; // "main"
constexpr game::StrImm mass {54238}; // "mass"
constexpr game::StrImm metal {54306}; // "metal"
constexpr game::StrImm misc_null_wav {54326}; // "misc/null.wav"
constexpr game::StrImm nl {53510}; // "\n"
constexpr game::StrImm no_wall_ahead {54320}; // " (no wall ahead)"
constexpr game::StrImm nobody {54254}; // "nobody"
constexpr game::StrImm none {53498}; // "none"
constexpr game::StrImm not_burst {54219}; // "not burst"
constexpr game::StrImm off {53501}; // "off"
constexpr game::StrImm piece {54302}; // "piece"
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm player_udeath_wav {53745}; // "player/udeath.wav"
constexpr game::StrImm progs_grenade_mdl {54214}; // "progs/grenade.mdl"
constexpr game::StrImm progs_mervup_mdl {54215}; // "progs/mervup.mdl"
constexpr game::StrImm progs_proxbomb_mdl {54216}; // "progs/proxbomb.mdl"
constexpr game::StrImm prop_flung_s_1f_kg_a {54252}; // "prop: flung %s (%.1f kg, a gib made %.2f s ago) into %s a..."
constexpr game::StrImm prop_s_a_monster_dropped_2f {54250}; // "prop: %s a monster dropped %.2f s ago met %s: no harm yet..."
constexpr game::StrImm prop_s_a_monster_dropped_met {54251}; // "prop: %s a monster dropped met %s at %v, not falling nor ..."
constexpr game::StrImm prop_s_made_2f_s_ago {54248}; // "prop: %s made %.2f s ago met %s: no harm yet (vr_gib_spaw..."
constexpr game::StrImm prop_s_s_impact_s_at {54308}; // "prop: %s (%s) impact (%s) at %.2f of its break speed (%.2..."
constexpr game::StrImm ragdoll_a_limb_taken_by_hand {54289}; // "ragdoll: a limb taken by hand "
constexpr game::StrImm ragdoll_limb_let_go_of_by {54290}; // "ragdoll: limb let go of by hand %g at %.2f m/s%s\n"
constexpr game::StrImm ragdoll_limb_lost_nl {54292}; // "ragdoll: limb lost\n"
constexpr game::StrImm sgibtrace_g_3f_s_nudged_by {54223}; // "sgibtrace: #%g %.3f s: nudged by the %s hand (VR_Carry_Nu..."
constexpr game::StrImm sgibtrace_g_3f_s_struck_by {54218}; // "sgibtrace: #%g %.3f s: struck by the %s hand in its blow ..."
constexpr game::StrImm sgibtrace_g_3f_s_struck_by_2 {54221}; // "sgibtrace: #%g %.3f s: struck by the %s hand: burst\n"
constexpr game::StrImm sgibtrace_g_3f_s_struck_by_3 {54340}; // "sgibtrace: #%g %.3f s: struck by a blow at %.2f m/s%s: %s\n"
constexpr game::StrImm skewer_s_shot_on_the_blade {54344}; // "skewer: %s shot on the blade\n"
constexpr game::StrImm skewer_the_list_broken_a_gib {54199}; // "skewer: the list broken (a gib removed and its edict used..."
constexpr game::StrImm space_lp {54256}; // " ("
constexpr game::StrImm stale {54211}; // "stale"
constexpr game::StrImm stone {54305}; // "stone"
constexpr game::StrImm the_body {54286}; // "the body"
constexpr game::StrImm the_engine {54207}; // "the engine"
constexpr game::StrImm the_hand_wants {54273}; // ", the hand wants "
constexpr game::StrImm the_level {54288}; // "the level"
constexpr game::StrImm the_s_hand_s_blow_at {54311}; // "the %s hand's blow at %.2f m/s, heft %.2f"
constexpr game::StrImm through_the_other_hand_s_nl {54351}; // " through the other hand's\n"
constexpr game::StrImm throw_ {54258}; // "throw"
constexpr game::StrImm throw_a_prop_held_in_both {54259}; // "throw: a prop held in both hands until %.3f s ago\n"
constexpr game::StrImm throw_dmg {54241}; // "throw_dmg"
constexpr game::StrImm throw_s_2f_s_after_s {54247}; // "throw: %s %.2f s after %s threw it (%.0f u/s): it can hur..."
constexpr game::StrImm throw_two_handed_s_no_blows {54243}; // "throw: two-handed, %s: no blows for %.2f s, it spared the..."
constexpr game::StrImm thrown_hard_into_the_world {54318}; // "thrown hard into the world"
constexpr game::StrImm thrown_into_a_monster {54296}; // "thrown into a monster"
constexpr game::StrImm thrown_into_the_world {54316}; // "thrown into the world"
constexpr game::StrImm thrown_weapon {53762}; // "thrown_weapon"
constexpr game::StrImm two_hands {54276}; // "two_hands"
constexpr game::StrImm u_s_spin {54257}; // " u/s), spin "
constexpr game::StrImm unhurt {54299}; // "unhurt"
constexpr game::StrImm vr_pack_full_wav {54265}; // "vr/pack_full.wav"
constexpr game::StrImm vr_phys_grab_metal1_wav {54225}; // "vr/phys/grab_metal1.wav"
constexpr game::StrImm vr_phys_grab_metal2_wav {54226}; // "vr/phys/grab_metal2.wav"
constexpr game::StrImm vr_phys_grab_metal3_wav {54227}; // "vr/phys/grab_metal3.wav"
constexpr game::StrImm vr_phys_grab_stone1_wav {54228}; // "vr/phys/grab_stone1.wav"
constexpr game::StrImm vr_phys_grab_stone2_wav {54229}; // "vr/phys/grab_stone2.wav"
constexpr game::StrImm vr_phys_grab_stone3_wav {54230}; // "vr/phys/grab_stone3.wav"
constexpr game::StrImm vr_phys_grab_wood1_wav {54231}; // "vr/phys/grab_wood1.wav"
constexpr game::StrImm vr_phys_grab_wood2_wav {54232}; // "vr/phys/grab_wood2.wav"
constexpr game::StrImm vr_phys_grab_wood3_wav {54233}; // "vr/phys/grab_wood3.wav"
constexpr game::StrImm vr_pommel2_wav {54236}; // "vr/pommel2.wav"
constexpr game::StrImm w_mass {54222}; // "w_mass"
constexpr game::StrImm w_throwcurve {54242}; // "w_throwcurve"
constexpr game::StrImm w_throwdmg {54240}; // "w_throwdmg"
constexpr game::StrImm w_throwmin {54239}; // "w_throwmin"
constexpr game::StrImm wood {54303}; // "wood"
constexpr game::StrImm worn_1f_left {54298}; // "worn, %.1f left"
} // namespace qstr
using game::Ent;
using game::FnFrame;
using game::SelfScope;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// vr_carry.qc:77
void VR_Skewer_Link (Ent g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Skewer_Link);
	if (!QI (G->vr_skewer_listgen))
	{
		G->vr_skewer_listgen = 1.0f;
	}
	if (E (g_)->vr_skewer_listed == G->vr_skewer_listgen)
	{
		return;
	}
	g_.set (&qfields::vr_skewer_listed, G->vr_skewer_listgen);
	g_.set (&qfields::vr_skewer_chain, G->vr_skewer_head);
	G->vr_skewer_head = g_;
}

// vr_carry.qc:92
void VR_Skewer_ListRebuild ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Skewer_ListRebuild);
	G->vr_skewer_listgen = G->vr_skewer_listgen + 1.0f;
	G->vr_skewer_head = G->world;
	G->vr_skewer_rebuilds = G->vr_skewer_rebuilds + 1.0f;
	int e = bi::nextent (G->world).ofs ();
	while (frame.turn () && e)
	{
		if (E (e)->vr_gib && (E (e)->vr_skewer_p != G->world) && E (e)->modelindex)
		{
			qc::VR_Skewer_Link (Ent (e));
		}
		e = bi::nextent (Ent (e)).ofs ();
	}
}

// vr_carry.qc:110
Ent VR_Skewer_ListFrom (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Skewer_ListFrom);
	float t1 = F (78431); // (read before written on a path: the VM's slot)
	int found = G->world.ofs ();
	while (frame.turn () && e.bits () && (found == G->world.ofs ()))
	{
		float t0 = E (e)->vr_skewer_listed != G->vr_skewer_listgen;
		if (!QI (t0))
		{
			t1 = E (e)->vr_skewer_seen == G->vr_skewer_walk;
		}
		if (t0 || t1)
		{
			bi::dprint (qstr::skewer_the_list_broken_a_gib);
			qc::VR_Skewer_ListRebuild ();
			G->vr_skewer_walk = G->vr_skewer_walk + 1.0f;
			G->vr_skewer_walked = 0.0f;
			G->vr_skewer_prev = G->world;
			e = G->vr_skewer_head;
			continue;
		}
		e.set (&qfields::vr_skewer_seen, G->vr_skewer_walk);
		int next = E (e)->vr_skewer_chain.ofs ();
		t0 = !E (e)->modelindex;
		if (!QI (t0))
		{
			t1 = !E (e)->vr_gib;
		}
		t0 = t0 || t1;
		if (!QI (t0))
		{
			t1 = E (e)->vr_skewer_p == G->world;
		}
		if (t0 || t1)
		{
			if (G->vr_skewer_prev == G->world)
			{
				G->vr_skewer_head = Ent (next);
			}
			else
			{
				G->vr_skewer_prev.set (&qfields::vr_skewer_chain, Ent (next));
			}
			e.set (&qfields::vr_skewer_listed, 0.0f);
			e = Ent (next);
			continue;
		}
		G->vr_skewer_walked = G->vr_skewer_walked + 1.0f;
		found = e.ofs ();
	}
	return Ent (found);
}

// vr_carry.qc:144
Ent VR_Skewer_ListFirst ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Skewer_ListFirst);
	G->vr_skewer_walk = G->vr_skewer_walk + 1.0f;
	G->vr_skewer_walked = 0.0f;
	G->vr_skewer_prev = G->world;
	return qc::VR_Skewer_ListFrom (G->vr_skewer_head);
}

// vr_carry.qc:152
Ent VR_Skewer_ListNext (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Skewer_ListNext);
	G->vr_skewer_prev = e;
	return qc::VR_Skewer_ListFrom (E (e)->vr_skewer_chain);
}

// vr_carry.qc:159
void VR_Skewer_Gone (Ent g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Skewer_Gone);
	if (QCPP_SEQ (E (E (g_)->vr_skewer_w)->classname, qstr::thrown_weapon))
	{
		E (g_)->vr_skewer_w.set (&qfields::vr_skewer_gen, E (E (g_)->vr_skewer_w)->vr_skewer_gen + 1.0f);
	}
	g_.set (&qfields::vr_skewer_w, G->world);
	g_.set (&qfields::vr_skewer_p, G->world);
}

// vr_carry.qc:170
void VR_Skewer_Frame (Ent self)
{
	const FnFrame frame (fnum::VR_Skewer_Frame);
	self.set (&qfields::vr_skewer_load_off, self->vr_skewer_sum_off);
	self.set (&qfields::vr_skewer_load_main, self->vr_skewer_sum_main);
	self.set (&qfields::vr_skewer_sum_off, glm::vec3 (0.0f, 0.0f, 0.0f));
	self.set (&qfields::vr_skewer_sum_main, glm::vec3 (0.0f, 0.0f, 0.0f));
}

// vr_carry.qc:192
Ent VR_Carry_Held (Ent xPlayer, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Carry_Held);
	int ternary;
	if (xHand == qk::cVR_OffHand)
	{
		ternary = E (xPlayer)->offhand_held.ofs ();
		return Ent (ternary);
	}
	ternary = E (xPlayer)->mainhand_held.ofs ();
	return Ent (ternary);
}

// vr_carry.qc:206
float VR_Hand_KindOf (Ent t)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Hand_KindOf);
	if (t == G->world)
	{
		return qk::VR_HOLD_NONE;
	}
	if (bi::isragdoll (t) != 0.0f)
	{
		return qk::VR_HOLD_RAGDOLL;
	}
	if (qc::VR_WallTorch_IsTorch (t) != 0.0f)
	{
		return qk::VR_HOLD_TORCH;
	}
	if (qc::VR_Reload_IsRound (t) != 0.0f)
	{
		return qk::VR_HOLD_ROUND;
	}
	if (qc::VR_Grenade_Is (t) != 0.0f)
	{
		return qk::VR_HOLD_GRENADE;
	}
	return qk::VR_HOLD_PROP;
}

// vr_carry.qc:216
void VR_Hand_Set (Ent xPlayer, float xHand, Ent xThing, float xKind)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Hand_Set);
	if (xHand == qk::cVR_OffHand)
	{
		xPlayer.set (&qfields::offhand_held, xThing);
		xPlayer.set (&qfields::vr_hold_kind_off, xKind);
		return;
	}
	xPlayer.set (&qfields::mainhand_held, xThing);
	xPlayer.set (&qfields::vr_hold_kind_main, xKind);
}

// vr_carry.qc:231
void VR_Hand_Take (Ent xPlayer, float xHand, Ent xThing)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Hand_Take);
	float kind = qc::VR_Hand_KindOf (xThing);
	float was = xHand == qk::cVR_OffHand ? E (xPlayer)->vr_hold_kind_off : E (xPlayer)->vr_hold_kind_main;
	bool t0 = (xThing != G->world) && (was >= qk::VR_HOLD_FOE);
	bool t1 = was != qk::VR_HOLD_FOE;
	if (t0 && t1)
	{
		bi::bprint (bi::sprintf (qstr::handslot_clash_s_hand_takes_s,
		                         xHand == qk::cVR_OffHand ? qstr::off.id () : qstr::main.id (),
		                         E (xThing)->classname.bits (),
		                         was));
	}
	if ((qbi::cvar_hget (G->cvarh_vr_debug_carry) >= 2.0f) &&
	    ((xHand == qk::cVR_OffHand ? E (xPlayer)->offhand_held.ofs () : E (xPlayer)->mainhand_held.ofs ()) != xThing.ofs ()))
	{
		bi::bprint (bi::sprintf (qstr::handslot_s_hand_takes_s_kind,
		                         xHand == qk::cVR_OffHand ? qstr::off.id () : qstr::main.id (),
		                         E (xThing)->classname.bits (),
		                         kind));
	}
	qc::VR_Hand_Set (xPlayer, xHand, xThing, kind);
	// Includes both VR and flat grabs of a monster already on the ground.
	if (xThing && xThing->vr_knockdown == 1.f && xThing->health > 0.f)
		qc::noticeHolder (xThing, xPlayer);
}

// vr_carry.qc:252
void VR_Hand_Release (Ent xPlayer, float xHand, Str xWhy)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Hand_Release);
	// // vr_carry.qc -- carrying and nudging physics items (ammo and health boxes, backpacks, gibs) with
	if (((xHand == qk::cVR_OffHand ? E (xPlayer)->offhand_held.ofs () : E (xPlayer)->mainhand_held.ofs ()) ==
	     G->world.ofs ()) &&
	    ((xHand == qk::cVR_OffHand ? E (xPlayer)->vr_hold_kind_off : E (xPlayer)->vr_hold_kind_main) >= 6.0f))
	{
		return;
	}
	if ((qbi::cvar_hget (G->cvarh_vr_debug_carry) >= 2.0f) &&
	    ((xHand == qk::cVR_OffHand ? E (xPlayer)->offhand_held.ofs () : E (xPlayer)->mainhand_held.ofs ()) !=
	     G->world.ofs ()))
	{
		int ternary_77505 = xHand == qk::cVR_OffHand ? qstr::off.id () : qstr::main.id ();
		bi::bprint (
		    bi::sprintf (qstr::handslot_s_hand_lets_go_of,
		                 ternary_77505,
		                 E (xHand == qk::cVR_OffHand ? E (xPlayer)->offhand_held.ofs () : E (xPlayer)->mainhand_held.ofs ())
		                     ->classname.bits (),
		                 xWhy));
	}
	qc::VR_Hand_Set (xPlayer, xHand, G->world, qk::VR_HOLD_NONE);
}

// vr_carry.qc:266
void VR_Hand_SetBusyEnt (Ent xPlayer, float xHand, Ent xEnt)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Hand_SetBusyEnt);
	if (xHand == qk::cVR_OffHand)
	{
		xPlayer.set (&qfields::vr_hold_ent_off, xEnt);
		return;
	}
	xPlayer.set (&qfields::vr_hold_ent_main, xEnt);
}

// vr_carry.qc:280
void VR_Hand_Busy (Ent xPlayer, float xHand, float xKind, Ent xEnt, Str xWhy)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Hand_Busy);
	float was = xHand == qk::cVR_OffHand ? E (xPlayer)->vr_hold_kind_off : E (xPlayer)->vr_hold_kind_main;
	if ((was == xKind) && ((xHand == qk::cVR_OffHand ? E (xPlayer)->vr_hold_ent_off.ofs ()
	                                                 : E (xPlayer)->vr_hold_ent_main.ofs ()) == xEnt.ofs ()))
	{
		return;
	}
	if ((xHand == qk::cVR_OffHand ? E (xPlayer)->offhand_held.ofs () : E (xPlayer)->mainhand_held.ofs ()) !=
	        G->world.ofs () ||
	    ((was >= 6.0f) && (was != xKind)))
	{
		bi::bprint (bi::sprintf (qstr::handslot_clash_s_hand_busy_kind,
		                         xHand == qk::cVR_OffHand ? qstr::off.id () : qstr::main.id (),
		                         xKind,
		                         xWhy,
		                         was));
		if ((xHand == qk::cVR_OffHand ? E (xPlayer)->offhand_held.ofs () : E (xPlayer)->mainhand_held.ofs ()) !=
		    G->world.ofs ())
		{
			return;
		}
	}
	if (qbi::cvar_hget (G->cvarh_vr_debug_carry) >= 2.0f)
	{
		bi::bprint (bi::sprintf (qstr::handslot_s_hand_busy_kind_g,
		                         xHand == qk::cVR_OffHand ? qstr::off.id () : qstr::main.id (),
		                         xKind,
		                         xWhy));
	}
	qc::VR_Hand_Set (xPlayer, xHand, G->world, xKind);
	qc::VR_Hand_SetBusyEnt (xPlayer, xHand, xEnt);
}

// vr_carry.qc:305
void VR_Hand_Unbusy (Ent xPlayer, float xHand, float xKind, Str xWhy)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Hand_Unbusy);
	if (((xHand == qk::cVR_OffHand ? E (xPlayer)->vr_hold_kind_off : E (xPlayer)->vr_hold_kind_main) != xKind) ||
	    ((xHand == qk::cVR_OffHand ? E (xPlayer)->offhand_held.ofs () : E (xPlayer)->mainhand_held.ofs ()) !=
	     G->world.ofs ()))
	{
		return;
	}
	if (qbi::cvar_hget (G->cvarh_vr_debug_carry) >= 2.0f)
	{
		bi::bprint (bi::sprintf (qstr::handslot_s_hand_free_kind_g,
		                         xHand == qk::cVR_OffHand ? qstr::off.id () : qstr::main.id (),
		                         xKind,
		                         xWhy));
	}
	qc::VR_Hand_Set (xPlayer, xHand, G->world, qk::VR_HOLD_NONE);
	qc::VR_Hand_SetBusyEnt (xPlayer, xHand, G->world);
}

// vr_carry.qc:322
void VR_Hand_DeriveHand (Ent xPlayer, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Hand_DeriveHand);
	float foe = (float)((int)E (xPlayer)->vr_foegrab_hands & (int)(xHand == qk::cVR_MainHand ? 2.0f : 1.0f)) != 0.0f;
	float lamp = !(
	    !(float)((int)E (xPlayer)->vrbits0 &
	             (int)(xHand == qk::cVR_MainHand ? qk::QVR_VRBITS0_MAINHAND_BUSY : qk::QVR_VRBITS0_OFFHAND_BUSY)));
	float k = xHand == qk::cVR_OffHand ? E (xPlayer)->vr_hold_kind_off : E (xPlayer)->vr_hold_kind_main;
	// The lighter changes hands at contact, before this move's swap impulse.
	// Keep the incoming hand's carried entity until VR_FlatSwapHands moves
	// it across, then derive this hand's new reservation there.
	if (lamp && !foe && (xHand == qk::cVR_OffHand ? xPlayer->offhand_held : xPlayer->mainhand_held) &&
	    qc::flatLighterIn (xPlayer, xHand))
		return;
	if (foe && lamp)
	{
		bi::bprint (bi::sprintf (qstr::handslot_clash_s_hand_holds_an,
		                         xHand == qk::cVR_OffHand ? qstr::off.id () : qstr::main.id ()));
	}
	float want = foe != 0.0f ? qk::VR_HOLD_FOE : (lamp != 0.0f ? qk::VR_HOLD_FLASHLIGHT : qk::VR_HOLD_NONE);
	if (want != qk::VR_HOLD_NONE)
	{
		if (!((k != want) && !((want == qk::VR_HOLD_FOE) && (k == qk::VR_HOLD_RAGDOLL))))
		{
			return;
		}
		if ((k == qk::VR_HOLD_FOE) || (k == qk::VR_HOLD_FLASHLIGHT))
		{
			// (the one engine kind for the other: no clash)
			qc::VR_Hand_Unbusy (xPlayer, xHand, k, qstr::the_engine);
		}
		qc::VR_Hand_Busy (xPlayer, xHand, want, G->world, qstr::the_engine);
		return;
	}
	if ((k == qk::VR_HOLD_FOE) || (k == qk::VR_HOLD_FLASHLIGHT))
	{
		qc::VR_Hand_Unbusy (xPlayer, xHand, k, qstr::the_engine);
	}
}

// vr_carry.qc:358
float VR_Hand_HeldOff (Ent p, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Hand_HeldOff);
	if (!((!(float)((int)E (p)->vrbits0 & (int)(xHand == qk::cVR_MainHand ? qk::QVR_VRBITS0_MAINHAND_CLIMBING
	                                                                      : qk::QVR_VRBITS0_OFFHAND_CLIMBING))) != 0.0f))
	{
		// drawn on its hold (vr_climb.cpp)
		return 1.0f;
	}
	float k = xHand == qk::cVR_OffHand ? E (p)->vr_hold_kind_off : E (p)->vr_hold_kind_main;
	if ((k == qk::VR_HOLD_FOE) || (k == qk::VR_HOLD_RAGDOLL) || (k == qk::VR_HOLD_TUG) || (k == qk::VR_HOLD_SSGGRIP) ||
	    (k == qk::VR_HOLD_EMBED) || (k == qk::VR_HOLD_DRAG))
	{
		// drawn on the spot it holds (vr_foegrab.cpp, the limb or the dragged prop: vr_view_hands.cpp limbDrawnHand), on the gun, on the blade
		return 1.0f;
	}
	int t = xHand == qk::cVR_OffHand ? E (p)->offhand_held.ofs () : E (p)->mainhand_held.ofs ();
	// drawn on its grip on it (vr_held.cpp drawnHand)
	return (t != G->world.ofs ()) &&
	       (t == (((0.0f * (xHand != qk::cVR_OffHand)) + (xHand == qk::cVR_OffHand)) == 0.0f
	                  ? E (p)->offhand_held.ofs ()
	                  : E (p)->mainhand_held.ofs ()));
}

// vr_carry.qc:376
void VR_Hand_Derive (Ent xPlayer)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Hand_Derive);
	float ternary, ternary_77502;
	qc::VR_Hand_DeriveHand (xPlayer, qk::cVR_OffHand);
	qc::VR_Hand_DeriveHand (xPlayer, qk::cVR_MainHand);
	qc::VR_Embed_Derive (xPlayer);
	// (after the blades: the props the hands drive, the HUD's readouts on them)
	qc::VR_PropFire_HudFrame (xPlayer);
	// float heldOff = (VR_Hand_HeldOff(xPlayer, cVR_OffHand) ? 1 : 0) + (VR_Hand_HeldOff(xPlayer, cVR_MainHand) ? 2 : 0);
	if (qc::VR_Hand_HeldOff (xPlayer, 0.0f) != 0.0f)
	{
		ternary = 1.0f;
	}
	else
	{
		ternary = 0.0f;
	}
	if (qc::VR_Hand_HeldOff (xPlayer, qk::cVR_MainHand) != 0.0f)
	{
		ternary_77502 = 2.0f;
	}
	else
	{
		ternary_77502 = 0.0f;
	}
	float heldOff = ternary + ternary_77502;
	if (heldOff != E (xPlayer)->vr_hand_heldoff)
	{
		bi::dprint (
		    bi::sprintf (qstr::handslot_held_off_g_1_the, heldOff, E (xPlayer)->vr_hold_kind_off, E (xPlayer)->vr_hold_kind_main));
	}
	xPlayer.set (&qfields::vr_hand_heldoff, heldOff);
}

// vr_carry.qc:398
float VR_Hand_BusyHolds (Ent xPlayer, float xHand, float xKind)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Hand_BusyHolds);
	int ternary;
	if (xHand == qk::cVR_OffHand)
	{
		ternary = E (xPlayer)->vr_hold_ent_off.ofs ();
	}
	else
	{
		ternary = E (xPlayer)->vr_hold_ent_main.ofs ();
	}
	int e = ternary;
	if (xKind == qk::VR_HOLD_TUG)
	{
		return qc::VR_AxeStick_TuggedBy (Ent (e), xPlayer, xHand);
	}
	if (xKind == qk::VR_HOLD_EMBED)
	{
		return qc::VR_Embed_HeldBy (Ent (e), xPlayer, xHand);
	}
	if (xKind == qk::VR_HOLD_DRAG)
	{
		return qc::VR_FlatGrab_DragHeldBy (Ent (e), xPlayer, xHand);
	}
	if (xKind == qk::VR_HOLD_SSGGRIP)
	{
		return (E (xPlayer)->health > 0.0f) &&
		       qc::VR_Reload_SsgBreaks (xPlayer, (0.0f * (xHand != qk::cVR_OffHand)) + (xHand == qk::cVR_OffHand));
	}
	return 1.0f;
}

// vr_carry.qc:421
void VR_Hand_ReleaseThing (Ent xPlayer, Ent xThing, Str xWhy)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Hand_ReleaseThing);
	if (E (xPlayer)->mainhand_held == xThing)
	{
		qc::VR_Hand_Release (xPlayer, qk::cVR_MainHand, xWhy);
	}
	if (E (xPlayer)->offhand_held == xThing)
	{
		qc::VR_Hand_Release (xPlayer, qk::cVR_OffHand, xWhy);
	}
}

// vr_carry.qc:436
void VR_Hand_RekindHand (Ent xPlayer, float xHand, Ent xThing)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Hand_RekindHand);
	float want = qc::VR_Hand_KindOf (xThing);
	if (((xHand == qk::cVR_OffHand ? E (xPlayer)->offhand_held.ofs () : E (xPlayer)->mainhand_held.ofs ()) != xThing.ofs ()) ||
	    ((xHand == qk::cVR_OffHand ? E (xPlayer)->vr_hold_kind_off : E (xPlayer)->vr_hold_kind_main) == want))
	{
		return;
	}
	if (qbi::cvar_hget (G->cvarh_vr_debug_carry) >= 2.0f)
	{
		int ternary_77505 = xHand == qk::cVR_OffHand ? qstr::off.id () : qstr::main.id ();
		bi::bprint (
		    bi::sprintf (qstr::handslot_s_hand_s_s_now,
		                 ternary_77505,
		                 E (xThing)->classname.bits (),
		                 want,
		                 xHand == qk::cVR_OffHand ? E (xPlayer)->vr_hold_kind_off : E (xPlayer)->vr_hold_kind_main));
	}
	qc::VR_Hand_Take (xPlayer, xHand, xThing);
}

// vr_carry.qc:451
void VR_Hand_Rekind (Ent xThing)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Hand_Rekind);
	int p = E (xThing)->carry_player.ofs ();
	if (p != G->world.ofs ())
	{
		qc::VR_Hand_RekindHand (Ent (p), qk::cVR_OffHand, xThing);
		qc::VR_Hand_RekindHand (Ent (p), qk::cVR_MainHand, xThing);
	}
}

// vr_carry.qc:463
void VR_Hand_Check (Ent xPlayer, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Hand_Check);
	float ternary_77505, ternary_77508;
	int ternary, ternary_77506, ternary_77507;
	if (xHand == qk::cVR_OffHand)
	{
		ternary = E (xPlayer)->offhand_held.ofs ();
	}
	else
	{
		ternary = E (xPlayer)->mainhand_held.ofs ();
	}
	int t = ternary;
	float want = qc::VR_Hand_KindOf (Ent (t));
	if (xHand == qk::cVR_OffHand)
	{
		ternary_77505 = E (xPlayer)->vr_hold_kind_off;
	}
	else
	{
		ternary_77505 = E (xPlayer)->vr_hold_kind_main;
	}
	float k = ternary_77505;
	if ((t == G->world.ofs ()) && (k >= 6.0f))
	{
		if (!QI (qc::VR_Hand_BusyHolds (xPlayer, xHand, k)))
		{
			if (xHand == qk::cVR_OffHand)
			{
				ternary_77506 = qstr::off.id ();
			}
			else
			{
				ternary_77506 = qstr::main.id ();
			}
			bi::bprint (bi::sprintf (qstr::handslot_stale_s_hand_busy_kind, ternary_77506, k));
			if (k == 11.0f) // (player11: VR_HOLD_EMBED: its spring on the body goes too, else the body followed the hand)
				qc::VR_Embed_DropHand (xHand == qk::cVR_OffHand ? E (xPlayer)->vr_hold_ent_off : E (xPlayer)->vr_hold_ent_main,
				                       xHand,
				                       qstr::stale);
			qc::VR_Hand_Unbusy (xPlayer, xHand, k, qstr::stale);
		}
		return;
	}
	if (k != want)
	{
		if (xHand == qk::cVR_OffHand)
		{
			ternary_77507 = qstr::off.id ();
		}
		else
		{
			ternary_77507 = qstr::main.id ();
		}
		if (xHand == qk::cVR_OffHand)
		{
			ternary_77508 = E (xPlayer)->vr_hold_kind_off;
		}
		else
		{
			ternary_77508 = E (xPlayer)->vr_hold_kind_main;
		}
		bi::bprint (
		    bi::sprintf (qstr::handslot_mismatch_s_hand_holds_s, ternary_77507, E (t)->classname.bits (), ternary_77508, want));
		qc::VR_Hand_Set (xPlayer, xHand, Ent (t), want);
	}
}

// vr_carry.qc:485
void VR_Hand_Frame (Ent xPlayer)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Hand_Frame);
	qc::VR_Hand_Check (xPlayer, qk::cVR_OffHand);
	qc::VR_Hand_Check (xPlayer, qk::cVR_MainHand);
}

// vr_carry.qc:491
float VR_Carry_IsHolding (Ent xPlayer, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Carry_IsHolding);
	int t90 = qc::VR_Carry_Held (xPlayer, xHand).ofs ();
	return t90 != G->world.ofs ();
}

// vr_carry.qc:497
void VR_Carry_Loose (Ent xBox)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Carry_Loose);
	if (E (xBox)->carry_player != G->world)
	{
		xBox.set (&qfields::carry_letgo, E (xBox)->carry_player);
		xBox.set (&qfields::carry_letgo_time, G->time);
	}
	xBox.set (&qfields::carry_player, G->world);
	xBox.set (&qfields::carry_2h, 0.0f);
	xBox.set (&qfields::movetype, qk::MOVETYPE_TOSS);
	xBox.set (&qfields::solid, E (xBox)->carry_solid != 0.0f ? E (xBox)->carry_solid : qk::SOLID_NOT_BUT_TOUCHABLE);
	xBox.set (&qfields::vr_rigid, E (xBox)->carry_rigid != 0.0f ? E (xBox)->carry_rigid : 1.0f);
	xBox.set (&qfields::flags, E (xBox)->flags - (float)((int)E (xBox)->flags & (int)qk::FL_ONGROUND));
	if (E (xBox)->carry_rigid == 2.0f)
	{
		xBox.set (&qfields::owner, G->world);
	}
	bi::setorigin (xBox, E (xBox)->origin);
}

// vr_carry.qc:520
void VR_Carry_Forget (Ent xBox)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Carry_Forget);
	int p = E (xBox)->carry_player.ofs ();
	if (p == G->world.ofs ())
	{
		return;
	}
	qc::VR_Hand_ReleaseThing (Ent (p), xBox, qstr::forget);
	xBox.set (&qfields::carry_player, G->world);
	xBox.set (&qfields::carry_2h, 0.0f);
}

// vr_carry.qc:536
float VR_Carry_PunchMult (Ent xPlayer, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Carry_PunchMult);
	int t90 = qc::VR_Carry_Held (xPlayer, xHand).ofs ();
	if (t90 == G->world.ofs ())
	{
		return 1.0f;
	}
	return qbi::cvar_hget (G->cvarh_vr_carry_melee_mult);
}

// vr_carry.qc:548
float VR_Carry_BodyPushes (Ent xPlayer, float xHand, Ent xBox)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Carry_BodyPushes);
	if ((E (xBox)->vr_rigid != 1.0f || !E (xPlayer)->ishuman) ||
	    !(!(!(float)((int)E (xPlayer)->vrbits0 & (int)qk::QVR_VRBITS0_HANDSTRACKED))))
	{
		return 0.0f;
	}
	if ((((E (xPlayer)->weapon * (xHand != qk::cVR_OffHand)) + (E (xPlayer)->weapon2 * (xHand == qk::cVR_OffHand))) ==
	     0.0f) != 0.0f)
	{
		float t8 = qbi::cvar_hget (G->cvarh_vr_box3d_hand_props);
		float t9 = t8 != 0.0f;
		if (QI (t9))
		{
			t9 = QCPP_SNE (E (xBox)->model, qstr::progs_grenade_mdl);
		}
		return t8 && t9 && QCPP_SNE (E (xBox)->model, qstr::progs_mervup_mdl) &&
		       QCPP_SNE (E (xBox)->model, qstr::progs_proxbomb_mdl);
	}
	return float (qbi::cvar_hget (G->cvarh_vr_box3d_weapon_push) != 0.0f);
}

// vr_carry.qc:563
float VR_Carry_Hanging (Ent xBox)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Carry_Hanging);
	return E (xBox)->vr_pickup_obj && E (xBox)->vr_wear_floats && (E (xBox)->movetype == qk::MOVETYPE_NONE) &&
	       !E (xBox)->vr_rigid && (E (xBox)->carry_player == G->world);
}

// vr_carry.qc:574
float VR_Carry_FloatGrace (Ent xPlayer, float xHand, Ent xBox)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Carry_FloatGrace);
	if ((!qc::VR_Carry_Hanging (xBox) || !E (xPlayer)->ishuman ||
	     !(!(!(float)((int)E (xPlayer)->vrbits0 & (int)qk::QVR_VRBITS0_HANDSTRACKED)))) ||
	    !qc::VRIsHandEmpty (xPlayer, xHand))
	{
		return 0.0f;
	}
	if (E (xBox)->carry_grace_player != xPlayer)
	{
		xBox.set (&qfields::carry_grace_player, xPlayer);
		xBox.set (&qfields::carry_grace_from_off, 0.0f);
		xBox.set (&qfields::carry_grace_from_main, 0.0f);
	}
	float from = xHand == qk::cVR_OffHand ? E (xBox)->carry_grace_from_off : E (xBox)->carry_grace_from_main;
	float speed = qbi::vlen ((E (xPlayer)->handvel * float (xHand != qk::cVR_OffHand)) +
	                         (E (xPlayer)->offhandvel * float (xHand == qk::cVR_OffHand)));
	if (!QI (from))
	{
		from = G->time;
		if (xHand == qk::cVR_OffHand)
		{
			xBox.set (&qfields::carry_grace_from_off, from);
		}
		else
		{
			xBox.set (&qfields::carry_grace_from_main, from);
		}
		bi::dprint (bi::sprintf (qstr::floatgrab_2f_s_s_reached_by,
		                         G->time,
		                         E (xBox)->classname.bits (),
		                         xHand == qk::cVR_OffHand ? qstr::off.id () : qstr::main.id (),
		                         speed));
	}
	if (speed > qbi::cvar_hget (G->cvarh_vr_pickup_float_grace_swat))
	{
		// a swat
		return 0.0f;
	}
	return float ((G->time - from) < qbi::cvar_hget (G->cvarh_vr_pickup_float_grace_time));
}

// vr_carry.qc:620
float VR_Carry_FloatGraceGrip (Ent xPlayer, float xHand, Ent xBox)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Carry_FloatGraceGrip);
	if (!qc::VR_Carry_Hanging (xBox) || (E (xBox)->carry_grace_player != xPlayer) ||
	    !(((!(!(float)((int)E (xPlayer)->vrbits0 & (int)qk::QVR_VRBITS0_MAINHAND_GRABBING))) * (xHand != qk::cVR_OffHand)) +
	      ((!(!(float)((int)E (xPlayer)->vrbits0 & (int)qk::QVR_VRBITS0_OFFHAND_GRABBING))) * (xHand == qk::cVR_OffHand))))
	{
		return 0.0f;
	}
	float from = xHand == qk::cVR_OffHand ? E (xBox)->carry_grace_from_off : E (xBox)->carry_grace_from_main;
	if (!QI (from))
	{
		return 0.0f;
	}
	float pressed = (E (xPlayer)->mainhand_lastgrabtime * (xHand != qk::cVR_OffHand)) +
	                (E (xPlayer)->offhand_lastgrabtime * (xHand == qk::cVR_OffHand));
	float t5 = (float)((int)E (xPlayer)->vrbits0 & (int)qk::QVR_VRBITS0_MAINHAND_PREVGRABBING);
	if (!QI (((!(!t5)) * (xHand != qk::cVR_OffHand)) +
	         ((!(!(float)((int)E (xPlayer)->vrbits0 & (int)qk::QVR_VRBITS0_OFFHAND_PREVGRABBING))) *
	          (xHand == qk::cVR_OffHand))))
	{
		// pressed this frame (its time is recorded after the touches)
		pressed = G->time;
	}
	float t4 = pressed >= (from - qk::VR_CARRY_GRIP_WINDOW);
	if (QI (t4))
	{
		t5 = from + qbi::cvar_hget (G->cvarh_vr_pickup_float_grace_time);
		t5 = pressed <= t5;
	}
	return t4 && t5;
}

// vr_carry.qc:642
void VR_Carry_FloatGraceFrame (Ent xBox)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Carry_FloatGraceFrame);
	int p = E (xBox)->carry_grace_player.ofs ();
	if (p == G->world.ofs () || (!E (xBox)->carry_grace_from_off && !E (xBox)->carry_grace_from_main))
	{
		return;
	}
	float r = qbi::max_ (qbi::vlen (E (xBox)->mins), qbi::vlen (E (xBox)->maxs)) + 8.0f;
	// if(xBox.carry_grace_from_off && vlen(VRGetEntHandPos(p, cVR_OffHand) - xBox.origin) > r)
	if (E (xBox)->carry_grace_from_off &&
	    (qbi::vlen (((E (p)->handpos * 0.0f) + (E (p)->offhandpos * 1.0f)) - E (xBox)->origin) > r))
	{
		xBox.set (&qfields::carry_grace_from_off, 0.0f);
	}
	// if(xBox.carry_grace_from_main && vlen(VRGetEntHandPos(p, cVR_MainHand) - xBox.origin) > r)
	if (E (xBox)->carry_grace_from_main &&
	    (qbi::vlen (((E (p)->handpos * 1.0f) + (E (p)->offhandpos * 0.0f)) - E (xBox)->origin) > r))
	{
		xBox.set (&qfields::carry_grace_from_main, 0.0f);
	}
}

// vr_carry.qc:662
void VR_Carry_Nudge (Ent xPlayer, float xHand, Ent xBox)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Carry_Nudge);
	float t17 = F (77562); // (read before written on a path: the VM's slot)
	float t0, t6;
	if ((G->time < E (xBox)->carry_nudgetime) || (E (xBox)->carry_player != G->world))
	{
		return;
	}
	if (qc::VR_Carry_FloatGrace (xPlayer, xHand, xBox) != 0.0f)
	{
		return;
	}
	if (qc::VR_Throw_SparedBlows (xBox, xPlayer) != 0.0f)
	{
		return;
	}
	if (qc::VR_SmallGib_BlowSpared (xBox) != 0.0f)
	{
		if (qc::VR_SmallGib_BlowBursts (xBox) != 0.0f)
		{
			qc::VR_Gib_Struck (xPlayer, xHand, xBox);
			if (qbi::cvar_hget (G->cvarh_vr_smallgibs_trace) != 0.0f)
			{
				// xBox.vr_sgib_id, time - xBox.vr_sgib, xHand == cVR_MainHand ? "main" : "off",
				t0 = G->time - E (xBox)->vr_sgib;
				int ternary = xHand == qk::cVR_MainHand ? qstr::main.id () : qstr::off.id ();
				float t3 = qbi::vlen ((E (xPlayer)->handvel * float (xHand != qk::cVR_OffHand)) +
				                      (E (xPlayer)->offhandvel * float (xHand == qk::cVR_OffHand)));
				bi::bprint (bi::sprintf (qstr::sgibtrace_g_3f_s_struck_by,
				                         E (xBox)->vr_sgib_id,
				                         t0,
				                         ternary,
				                         t3,
				                         E (xBox)->vr_gib != 0.0f ? qstr::not_burst.id () : qstr::burst.id ()));
			}
		}
		return;
	}
	if (E (xBox)->vr_gib != 0.0f)
	{
		qc::VR_Gib_Struck (xPlayer, xHand, xBox);
		if (E (xBox)->vr_gib && (E (xBox)->vr_gib_hittime == G->time))
		{
			xBox.set (&qfields::carry_nudgetime, G->time + 0.0500000007f);
			// bounced (not pushed as well)
			return;
		}
		if (!QI (E (xBox)->vr_gib))
		{
			t0 = E (xBox)->vr_sgib;
			if (t0 != 0.0f)
			{
				F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_smallgibs_trace);
			}
			if (t0 && F (OFS_RETURN))
			{
				bi::bprint (bi::sprintf (qstr::sgibtrace_g_3f_s_struck_by_2,
				                         E (xBox)->vr_sgib_id,
				                         G->time - E (xBox)->vr_sgib,
				                         xHand == qk::cVR_MainHand ? qstr::main.id () : qstr::off.id ()));
			}
			return;
		}
	}
	if (E (xBox)->vr_cratekind == 3.0f)
	{
		qc::VR_CratePiece_Struck (xPlayer, xHand, xBox);
		if (E (xBox)->vr_cratekind != 3.0f)
		{
			return;
		}
	}
	if (qc::VR_Carry_BodyPushes (xPlayer, xHand, xBox) != 0.0f)
	{
		return;
	}
	glm::vec3 v7 = (E (xPlayer)->handvel * float (xHand != qk::cVR_OffHand)) +
	               (E (xPlayer)->offhandvel * float (xHand == qk::cVR_OffHand));
	glm::vec3 v6 = v7 * qc::VRMetersToUnits ();
	glm::vec3 v = v6 * qbi::cvar_hget (G->cvarh_vr_carry_nudge);
	float speed = qbi::vlen (v);
	if (speed < 10.0f)
	{
		return;
	}
	float pushMass = qbi::cvar_hget (G->cvarh_vr_box3d_hand_mass);
	if (!(((E (xPlayer)->weapon * (xHand != qk::cVR_OffHand)) + (E (xPlayer)->weapon2 * (xHand == qk::cVR_OffHand))) == 0.0f))
	{
		F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_box3d_weapon_arm_mass);
		t6 = qbi::max_ (0.0f, F (OFS_RETURN));
		float t14 = (E (xPlayer)->weapon * (xHand != qk::cVR_OffHand)) +
		            (E (xPlayer)->weapon2 * (xHand == qk::cVR_OffHand));
		t17 = xHand == qk::cVR_OffHand;
		pushMass = t6 +
		           bi::weaponvalue (Str (QI (qc::WeaponIdToModel (t14,
		                                                          (E (xPlayer)->weaponflags * (xHand != qk::cVR_OffHand)) +
		                                                              (E (xPlayer)->weaponflags2 * t17))
		                                         .bits ())),
		                            qstr::w_mass);
	}
	t6 = E (xBox)->vr_rigid == 2.0f && qbi::cvar_hget (G->cvarh_vr_box3d_press_back);
	if (QI (t6))
	{
		v6 = (E (xBox)->absmin + E (xBox)->absmax) * 0.5f;
		t17 = qdot (v6 - ((E (xPlayer)->handpos * float (xHand != qk::cVR_OffHand)) +
		                  (E (xPlayer)->offhandpos * float (xHand == qk::cVR_OffHand))),
		            v) <= 0.0f;
	}
	if (t6 && t17)
	{
		return;
	}
	t6 = E (xBox)->vr_rigid == 2.0f;
	if (QI (t6))
	{
		bi::physicspush (xBox,
		                 (E (xPlayer)->handpos * float (xHand != qk::cVR_OffHand)) +
		                     (E (xPlayer)->offhandpos * float (xHand == qk::cVR_OffHand)),
		                 v,
		                 pushMass);
	}
	if (t6 && F (OFS_RETURN))
	{
		xBox.set (&qfields::carry_nudgetime, G->time + 0.0500000007f);
		if (E (xPlayer)->ishuman != 0.0f)
		{
			const SelfScope selfScope (xPlayer);
			qc::VR_Haptic_SoftKnock (xHand);
		}
		return;
	}
	glm::vec3 d = v * (1.0f / speed);
	float along = qdot (E (xBox)->velocity, d);
	if (along >= speed)
	{
		return;
	}
	t6 = E (xBox)->vr_sgib;
	if (t6 != 0.0f)
	{
		F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_smallgibs_trace);
	}
	if (t6 && F (OFS_RETURN))
	{
		t6 = G->time - E (xBox)->vr_sgib;
		int ternary_77515 = xHand == qk::cVR_MainHand ? qstr::main.id () : qstr::off.id ();
		F (OFS_RETURN) = qbi::vlen (E (xBox)->velocity);
		QSETV (OFS_PARM0, E (xBox)->velocity + (d * (speed - along)));
		float t18 = F (OFS_RETURN);
		QCPP_BUILTIN (105728, 1, 11); // vlen
		bi::bprint (bi::sprintf (qstr::sgibtrace_g_3f_s_nudged_by,
		                         E (xBox)->vr_sgib_id,
		                         t6,
		                         ternary_77515,
		                         E (xBox)->vr_rigid,
		                         t18,
		                         F (OFS_RETURN)));
	}
	if (qc::VR_Carry_Hanging (xBox) != 0.0f)
	{
		int ternary_77516 = xHand == qk::cVR_OffHand ? qstr::off.id () : qstr::main.id ();
		bi::dprint (bi::sprintf (qstr::floatgrab_2f_s_s_knocked_loose,
		                         G->time,
		                         E (xBox)->classname.bits (),
		                         ternary_77516,
		                         qbi::vlen ((E (xPlayer)->handvel * float (xHand != qk::cVR_OffHand)) +
		                                    (E (xPlayer)->offhandvel * float (xHand == qk::cVR_OffHand)))));
	}
	xBox.set (&qfields::velocity, E (xBox)->velocity + (d * (speed - along)));
	qc::VR_Carry_Loose (xBox);
	xBox.set (&qfields::carry_nudgetime, G->time + 0.0500000007f);
	if (E (xPlayer)->ishuman != 0.0f)
	{
		const SelfScope selfScope2 (xPlayer);
		qc::VR_Haptic_SoftKnock (xHand);
	}
}

// vr_carry.qc:808
Str VR_Carry_GrabSound (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Carry_GrabSound);
	int ternary, ternary_77502, ternary_77503, ternary_77504, ternary_77505, ternary_77506;
	float k = qbi::floor (qbi::random () * 3.0f);
	if (E (e)->vr_gib != 0.0f)
	{
		return qc::VR_Gib_SquishSound (1.0f);
	}
	if (qc::VR_Prop_Metal (e) != 0.0f)
	{
		if (k < 1.0f)
		{
			ternary = qstr::vr_phys_grab_metal1_wav.id ();
			return Str (ternary);
		}
		if (k < 2.0f)
		{
			ternary_77502 = qstr::vr_phys_grab_metal2_wav.id ();
		}
		else
		{
			ternary_77502 = qstr::vr_phys_grab_metal3_wav.id ();
		}
		ternary = ternary_77502;
		return Str (ternary);
	}
	if (qc::VR_Debris_Is (e) != 0.0f)
	{
		if (k < 1.0f)
		{
			ternary_77503 = qstr::vr_phys_grab_stone1_wav.id ();
			return Str (ternary_77503);
		}
		if (k < 2.0f)
		{
			ternary_77504 = qstr::vr_phys_grab_stone2_wav.id ();
		}
		else
		{
			ternary_77504 = qstr::vr_phys_grab_stone3_wav.id ();
		}
		ternary_77503 = ternary_77504;
		return Str (ternary_77503);
	}
	if (qc::VR_Crate_Wooden (e) != 0.0f)
	{
		if (k < 1.0f)
		{
			ternary_77505 = qstr::vr_phys_grab_wood1_wav.id ();
			return Str (ternary_77505);
		}
		if (k < 2.0f)
		{
			ternary_77506 = qstr::vr_phys_grab_wood2_wav.id ();
		}
		else
		{
			ternary_77506 = qstr::vr_phys_grab_wood3_wav.id ();
		}
		ternary_77505 = ternary_77506;
		return Str (ternary_77505);
	}
	return qstr::empty;
}

// vr_carry.qc:832
void VR_Carry_FitToHand (Ent xPlayer, float xHand, Ent xBox)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Carry_FitToHand);
	glm::vec3 handPos = (E (xPlayer)->handpos * float (xHand != qk::cVR_OffHand)) +
	                    (E (xPlayer)->offhandpos * float (xHand == qk::cVR_OffHand));
	glm::vec3 handRot = (E (xPlayer)->handrot * float (xHand != qk::cVR_OffHand)) +
	                    (E (xPlayer)->offhandrot * float (xHand == qk::cVR_OffHand));
	bi::makevectors (handRot);
	// (the right controller, left-handed too)
	float rightHand = xHand == qk::cVR_MainHand;
	glm::vec3 palm = rightHand != 0.0f ? G->v_right * -1.0f : G->v_right;
	glm::vec3 v6 = E (xBox)->origin;
	glm::vec3 ternary_77518 = G->vr_carry_asheld != 0.0f ? glm::vec3 (0.0f, 0.0f, 0.0f)
	                                                     : bi::carryfit (xBox, handPos, palm, G->v_forward, G->v_up);
	glm::vec3 d = (v6 + ternary_77518) - handPos;
	QSETF (xBox, fld::carry_offset_x, 105876, qdot (d, G->v_forward));
	QSETF (xBox, fld::carry_offset_y, 105879, qdot (d, G->v_right));
	QSETF (xBox, fld::carry_offset_z, 105882, qdot (d, G->v_up));
	// (a force grab's catch: 2, a thing with a handle taken by it however it flew in; his VR note
	// vrtesthall_2026-12-02_17-34-59, a caught bayonet hung off the fist)
	const float how = G->vr_carry_asheld != 0.0f ? G->vr_carry_asheld : G->forcegrabCatching != 0.0f ? 2.0f : 0.0f;
	bi::carrygrip (xBox, xPlayer, xHand, float (!rightHand), handRot, E (xBox)->carry_offset, how);
	QSETV3 (xBox, fld::carry_offset_x, 105893, QV (OFS_RETURN));
	xBox.set (&qfields::carry_trigger,
	          (E (xPlayer)->button0 * (xHand != qk::cVR_OffHand)) + (E (xPlayer)->button3 * (xHand == qk::cVR_OffHand)));
	if (qbi::cvar_hget (G->cvarh_developer) != 0.0f)
	{
		bi::dprint (
		    bi::sprintf (qstr::carry_s_held_at_v_forward, E (xBox)->classname.bits (), E (xBox)->carry_offset, E (xBox)->angles));
	}
}

// vr_carry.qc:860
void VR_Carry_Start (Ent xPlayer, float xHand, Ent xBox)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Carry_Start);
	float ternary;
	bi::dprint (qstr::carry_taken_nl);
	// (a dead one's worn backpack: off its back, vr_wornpack.qc)
	qc::VR_WP_Taken (xBox);
	xBox.set (&qfields::carry_player, xPlayer);
	// (a hand has it: no longer falling into a pouch by itself)
	xBox.set (&qfields::vr_ammo_ejected_by, G->world);
	// (a plate's debris: its fade put off, vr_agarmor.qc)
	qc::VR_AgArmor_DebrisGrabbed (xBox);
	xBox.set (&qfields::vr_slam_armed, 0.0f);
	xBox.set (&qfields::vr_slam_thrown, 0.0f);
	bi::portal_carry (xBox, xPlayer, xHand, 1.0f);
	// (they would buzz on where it lay)
	qc::VR_Head_StopFlies (xBox);
	// (limbsys: a jointed limb is held by the part at the hand, the rest hanging from it)
	if (E (xPlayer)->vr_flatscreen != 0.0f && G->vr_carry_asheld == 0.0f)
		qvr::box3d::limbGripStraight (PROG_TO_EDICT (xBox.ofs ()));
	else
		qvr::box3d::limbGrip (PROG_TO_EDICT (xBox.ofs ()),
		                      qvr::grip::fistPoint (PROG_TO_EDICT (xPlayer.ofs ()), xHand != qk::cVR_OffHand ? 1 : 0));
	qc::VR_Carry_FitToHand (xPlayer, xHand, xBox);
	xBox.set (&qfields::movetype, qk::MOVETYPE_NONE);
	xBox.set (&qfields::solid, qk::SOLID_NOT);
	xBox.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	xBox.set (&qfields::avelocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	xBox.set (&qfields::vr_spin, glm::vec3 (0.0f, 0.0f, 0.0f));
	xBox.set (&qfields::throwhit, qk::QVR_THROWHIT_HIT);
	xBox.set (&qfields::owner, xPlayer);
	xBox.set (&qfields::carry_2h, 0.0f);
	// (vr_carry_autocollect: tried once a carry)
	xBox.set (&qfields::carry_autotried, 0.0f);
	// (vr_forcegrab_pack_collect: a force grab's catch)
	xBox.set (&qfields::carry_fgcaught, G->forcegrabCatching);
	qc::VR_Hand_Take (xPlayer, xHand, xBox);
	const SelfScope selfScope (xPlayer);
	if (qc::VR_WallTorch_IsTorch (xBox) != 0.0f)
	{
		if (!QI (G->vr_carry_quiet))
		{
			// a wooden stick taken up: a soft knock
			qc::sound (G->self,
			           (qk::CHAN_HAND * (xHand != qk::cVR_OffHand)) + (qk::CHAN_HAND2 * (xHand == qk::cVR_OffHand)),
			           qstr::vr_pommel2_wav,
			           0.349999994f,
			           qk::ATTN_NORM);
		}
	}
	else if (!QI (G->vr_carry_quiet))
	{
		int grab = qc::VR_Carry_GrabSound (xBox).id ();
		if (QI (QCPP_SNE (grab, qstr::empty)))
		{
			// sound(xBox, CHAN_AUTO, grab, xBox.vr_gib ? 0.7 : 1, ATTN_NORM);
			if (E (xBox)->vr_gib != 0.0f)
			{
				ternary = 0.699999988f;
			}
			else
			{
				ternary = 1.0f;
			}
			qc::sound (xBox, qk::CHAN_AUTO, Str (grab), ternary, 1.0f);
		}
		else
		{
			qc::VR_SoundVaried (G->self,
			                    (qk::CHAN_HAND * (xHand != qk::cVR_OffHand)) + (qk::CHAN_HAND2 * (xHand == qk::cVR_OffHand)),
			                    qstr::knight_sword2_wav,
			                    0.400000006f,
			                    qk::ATTN_NORM);
		}
	}
	qc::VR_Haptic_GrabProp (xHand);
}

// vr_carry.qc:915
void VR_Carry_Regrip (Ent self, float xHand, Ent xBox)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Carry_Regrip);
	glm::vec3 handRot = (self->handrot * float (xHand != qk::cVR_OffHand)) +
	                    (self->offhandrot * float (xHand == qk::cVR_OffHand));
	bi::makevectors (handRot);
	glm::vec3 d = E (xBox)->origin - ((self->handpos * float (xHand != qk::cVR_OffHand)) +
	                                  (self->offhandpos * float (xHand == qk::cVR_OffHand)));
	QSETF (xBox, fld::carry_offset_x, 106037, qdot (d, G->v_forward));
	QSETF (xBox, fld::carry_offset_y, 106040, qdot (d, G->v_right));
	QSETF (xBox, fld::carry_offset_z, 106043, qdot (d, G->v_up));
	bi::carryangles (xBox, handRot, 1.0f);
	xBox.set (&qfields::carry_trigger,
	          (self->button0 * (xHand != qk::cVR_OffHand)) + (self->button3 * (xHand == qk::cVR_OffHand)));
}

namespace
{
qvr::seat::SharedWorld<ThrownStrikeNote, qvr::seat::Replication::Authoritative> thrownStrikeLast {
    "last strike"}; // VR_Thrown_Strike's last strike (the tests read it: VR_Thrown_StrikeLast)

// (sysauditB2, part A Props 9) What a thrown thing's tuning is, one lookup by what it is: a thrown weapon's from
// weapons.txt (w_mass, w_throwdmg, w_throwmin, w_throwcurve), anything else's from props.txt (mass, throw_dmg). A prop has
// no throw_min / throw_curve keys yet: 1, as before; HeavyBonus 0 (a weapon: no heavy throw's bonus, as before) or 1.
enum class ThrownKey
{
	Mass,
	Damage,
	ThrowMin,
	ThrowCurve,
	HeavyBonus,
};

[[nodiscard]] float thrownValue (Ent e, ThrownKey key)
{
	QCPP_VM ();
	if (QCPP_SEQ (E (e)->classname, qstr::thrown_weapon))
	{
		switch (key)
		{
			case ThrownKey::Mass:
				return bi::weaponvalue (E (e)->model, qstr::w_mass);
			case ThrownKey::Damage:
				return bi::weaponvalue (E (e)->model, qstr::w_throwdmg);
			case ThrownKey::ThrowMin:
				return bi::weaponvalue (E (e)->model, qstr::w_throwmin);
			case ThrownKey::ThrowCurve:
				return bi::weaponvalue (E (e)->model, qstr::w_throwcurve);
			case ThrownKey::HeavyBonus:
				return 0.0f;
		}
		return 0.0f;
	}
	switch (key)
	{
		case ThrownKey::Mass:
			return bi::propvalue (e, qstr::mass);
		case ThrownKey::Damage:
			return bi::propvalue (e, qstr::throw_dmg);
		case ThrownKey::ThrowMin:
		case ThrownKey::ThrowCurve:
		case ThrownKey::HeavyBonus:
			return 1.0f;
	}
	return 1.0f;
}
} // namespace

// vr_carry.qc:929
float VR_Thrown_Mass (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Thrown_Mass);
	// if(e.classname == "thrown_weapon") return weaponvalue(e.model, "w_mass"); return propvalue(e, "mass");
	return thrownValue (e, ThrownKey::Mass);
}

// vr_carry.qc:940
float VR_Thrown_Lenient (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Thrown_Lenient);
	return bi::throwweight (0.0f, qc::VR_Thrown_Mass (e));
}

// vr_carry.qc:958
float VR_Thrown_HitSpeed (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Thrown_HitSpeed);
	float t0 = qc::VR_Thrown_Mass (e);
	return bi::throwweight (1.0f, t0, thrownValue (e, ThrownKey::ThrowMin));
}

// vr_carry.qc:968
float VR_Thrown_HeavyMult (Ent e, float xMass)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Thrown_HeavyMult);
	float from = qbi::cvar_hget (G->cvarh_vr_throw_heavy_from);
	if ((thrownValue (e, ThrownKey::HeavyBonus) == 0.0f) || (from <= 0.0f) || (xMass <= from))
	{
		return 1.0f;
	}
	int t0 = QI (xMass / from);
	t0 = QI (bi::pow (QF (t0), qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_throw_heavy_exp))));
	return qbi::min_ (QF (t0), qbi::max_ (1.0f, qbi::cvar_hget (G->cvarh_vr_throw_heavy_max)));
}

// vr_carry.qc:985
float VR_Thrown_2hMult (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Thrown_2hMult);
	if (E (e)->vr_throw_2h != 0.0f)
	{
		return qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_throw_2h_damage));
	}
	return 1.0f;
}

// vr_carry.qc:990
float VR_Thrown_Damage (Ent e, float xSpeed)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Thrown_Damage);
	float dmgSpeed = E (e)->throwdmgspeed;
	if (!QI (dmgSpeed))
	{
		dmgSpeed = 700.0f;
	}
	// float own = weapon ? weaponvalue(e.model, "w_throwdmg") : propvalue(e, "throw_dmg"); (sysauditB2: thrownValue)
	float own = thrownValue (e, ThrownKey::Damage);
	float mass = qc::VR_Thrown_Mass (e);
	float curve = bi::weightdamage (mass);
	int t0 = QI (thrownValue (e, ThrownKey::ThrowMin));
	float bySpeed = bi::throwweight (2.0f, mass, QF (t0), thrownValue (e, ThrownKey::ThrowCurve), xSpeed, dmgSpeed);
	t0 = QI (qc::GetThrownWeaponBaseDamage (e));
	t0 = QI (QF (t0) + qc::VR_HotBlade_ThrownExtra (e));
	t0 = QI (((bySpeed * QF (t0)) * own) * curve);
	t0 = QI (QF (t0) * qc::VR_Thrown_HeavyMult (e, mass));
	// (sysprefs, part B Thrown 10: a thrown weapon by vr_weapon_throw_damage_mult, a prop, box or gib by its own)
	t0 = QI (QF (t0) * (QCPP_SEQ (E (e)->classname, qstr::thrown_weapon)
	                        ? qbi::cvar_hget (G->cvarh_vr_weapon_throw_damage_mult)
	                        : qvr::vr_prop_throw_damage_mult.value));
	t0 = QI (QF (t0) * qc::VR_Thrown_2hMult (e));
	return QF (t0);
}

// vr_carry.qc:1015
glm::vec3 VR_Throw_Spin (glm::vec3 xAVel, float xMass, float xHands)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Throw_Spin);
	float rate = qbi::vlen (xAVel);
	if (rate <= 0.0f)
	{
		return xAVel;
	}
	return xAVel * (bi::throwweight (3.0f, xMass, xHands, rate) / rate);
}

// vr_carry.qc:1026
void VR_Throw_TwoHanded (Ent p, Ent xThing)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Throw_TwoHanded);
	p.set (&qfields::vr_2h_nomelee, G->time + qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_throw_2h_nomelee)));
	p.set (&qfields::vr_2h_letgo_hand, 0.0f);
	if (xThing != G->world)
	{
		xThing.set (&qfields::vr_2h_thrower, p);
		xThing.set (&qfields::vr_2h_thrown, G->time);
	}
	int ternary = xThing != G->world ? E (xThing)->classname.id () : qstr::a_weapon.id ();
	int t0 = QI (qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_throw_2h_nomelee)));
	bi::dprint (
	    bi::sprintf (qstr::throw_two_handed_s_no_blows,
	                 ternary,
	                 t0,
	                 xThing != G->world ? qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_throw_2h_melee_immune)) : 0.0f));
}

// vr_carry.qc:1051
float VR_Throw_2hRecent (float xBothEnd)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Throw_2hRecent);
	float t1 = F (77501); // (read before written on a path: the VM's slot)
	float t0 = xBothEnd > 0.0f;
	if (QI (t0))
	{
		t1 = G->time - xBothEnd;
		t1 = t1 <= qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_throw_2h_window));
	}
	return t0 && t1;
}

// systhrow (sysauditB Thrown 5): the hand velocity and flick a throw takes (decls/vr_carry.h). Two hands: both hands'
// averaged, times `xMult` (a weapon's vr_2h_throw_velocity_mult, a prop's 1); one: the hand's own. Was two models: the
// weapon's averaged both hands (DropWeaponInHandScaled), the prop's took the releasing hand's alone (VR_Carry_Release).
glm::vec3 VR_Throw_HandsVel (Ent p, float xHand, float xHands, float xMult, glm::vec3& xFlick)
{
	QCPP_VM ();
	const bool off = xHand == qk::cVR_OffHand;
	const glm::vec3 vel = off ? p->offhandthrowvel : p->handthrowvel;
	const glm::vec3 flick = off ? p->offhandthrowflick : p->handthrowflick;
	if (xHands < 2.0f)
	{
		xFlick = flick;
		return vel;
	}
	const glm::vec3 otherVel = off ? p->handthrowvel : p->offhandthrowvel;
	const glm::vec3 otherFlick = off ? p->handthrowflick : p->offhandthrowflick;
	xFlick = (flick + otherFlick) * 0.5f * xMult;
	return (vel + otherVel) * 0.5f * xMult;
}

// vr_carry.qc:1057
float VR_Throw_Inherit (Ent xThrower)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Throw_Inherit);
	if (!QI ((float)((int)E (xThrower)->flags & (int)qk::FL_CLIENT)))
	{
		return 1.0f;
	}
	return qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_throw_inherit));
}

// wpnstate2: a hand's throw estimate (its velocity, flick and place when it last let go: the client latches it at the
// release, vr_client.cpp throwEstimateFor) older than a release's. A weapon dropped then (taken from it by a pickup's
// swap, a disarm, a scripted drop) was not let go of: thrown with that old release's velocity from where the hand was
// then it flew hundreds of units (vr_systems_test 41's nailgun).
float VR_Throw_Stale (Ent self, float xHand)
{
	QCPP_VM ();
	constexpr float releaseAge = 0.5f; // s: a release's estimate reaches the server well within this (vr_throw_age's 0.3 cap)
	const float age = xHand != qk::cVR_OffHand ? self->handthrowage : self->offhandthrowage;
	return age > releaseAge ? 1.0f : 0.0f;
}

// vr_carry.qc:1077
glm::vec3 VR_Throw_BackProject (
    Ent self,
    Ent xThrower,
    float xHand,
    glm::vec3 xAt,
    glm::vec3 xRefNow,
    glm::vec3 xVel,
    glm::vec3 xMins,
    glm::vec3 xMaxs,
    float xGravity)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Throw_BackProject);
	glm::vec3 v6;
	G->vr_throw_vel = xVel;
	if (qc::VR_Throw_Stale (self, xHand) != 0.0f) // (no release now: from where it is, not where the hand last let go)
	{
		G->vr_throw_age = 0.0f;
		return xAt;
	}
	G->vr_throw_age = qbi::min_ (0.300000012f,
	                             (self->handthrowage * (xHand != qk::cVR_OffHand)) +
	                                 (self->offhandthrowage * (xHand == qk::cVR_OffHand)));
	if (qveq ((self->handthrowpos * float (xHand != qk::cVR_OffHand)) +
	              (self->offhandthrowpos * float (xHand == qk::cVR_OffHand)),
	          glm::vec3 (0.0f, 0.0f, 0.0f)) ||
	    (G->vr_throw_age < 0.0f))
	{
		return xAt;
	}
	float age = G->vr_throw_age;
	glm::vec3 v7 = (self->handthrowpos * float (xHand != qk::cVR_OffHand)) +
	               (self->offhandthrowpos * float (xHand == qk::cVR_OffHand));
	glm::vec3 from = v7 + (xAt - xRefNow);
	glm::vec3 origin = from + (xVel * age);
	origin.z = origin.z - (((0.5f * xGravity) * age) * age);
	G->vr_throw_vel.z = xVel.z - (xGravity * age);
	bi::traceline (from, origin, qk::MOVE_HITMODEL_THROWN, xThrower);
	if ((G->trace_fraction < 1.0f) && E (G->trace_ent)->takedamage && (G->trace_ent != G->world))
	{
		// a monster on the way: hit it next
		v6 = qbi::normalize (origin - from) * 2.0f;
		origin = G->trace_endpos - v6;
	}
	if (qveq (xMins, glm::vec3 (0.0f, 0.0f, 0.0f)) && qveq (xMaxs, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		bi::traceline (xAt, origin, 1.0f, xThrower);
	}
	else
	{
		bi::tracebox (xAt, xMins, xMaxs, origin, 1.0f, xThrower);
		if (G->trace_startsolid != 0.0f)
		{
			return xAt;
		}
	}
	origin = G->trace_endpos;
	if (G->trace_fraction < 1.0f)
	{
		v6 = qbi::normalize (origin - xAt) * 2.0f;
		origin = origin - v6;
	}
	return origin;
}

// vr_carry.qc:1119
float VR_Throw_HandMayStrike (Ent p, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Throw_HandMayStrike);
	if (G->time < E (p)->vr_2h_nomelee)
	{
		return 0.0f;
	}
	float t1 = xHand + 1.0f;
	return !(E (p)->vr_2h_letgo_hand == t1 && qbi::cvar_hget (G->cvarh_vr_throw_2h_nomelee) > 0.0f &&
	         qc::VR_Throw_2hRecent (E (p)->vr_2h_letgo_time));
}

// vr_carry.qc:1132
float VR_SmallGib_BlowSpared (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_SmallGib_BlowSpared);
	float t1 = F (77501); // (read before written on a path: the VM's slot)
	float t0 = E (e)->vr_sgib > 0.0f;
	if (QI (t0))
	{
		t1 = E (e)->vr_sgib;
		t1 = t1 + qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_smallgibs_blow_grace));
		t1 = G->time < t1;
	}
	return t0 && t1;
}

// vr_carry.qc:1139
float VR_Throw_SparedBlows (Ent e, Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Throw_SparedBlows);
	float t1 = F (77502); // (read before written on a path: the VM's slot)
	int t0 = QI (E (e)->vr_2h_thrower == p);
	if (t0)
	{
		t1 = G->time - E (e)->vr_2h_thrown;
		t1 = t1 < qbi::cvar_hget (G->cvarh_vr_throw_2h_melee_immune);
	}
	return QF (t0) && t1;
}

// vr_carry.qc:1156
void VR_Throw_SelfStart (Ent e, Ent xThrower)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Throw_SelfStart);
	e.set (&qfields::vr_throw_self, 0.0f);
	if ((!(float)((int)E (xThrower)->flags & (int)qk::FL_CLIENT)) || E (e)->vr_shootnade)
	{
		return;
	}
	e.set (&qfields::vr_throw_self, 1.0f);
	e.set (&qfields::vr_throw_self_at, G->time + qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_throw_self_grace)));
	e.set (&qfields::carry_letgo, xThrower);
	e.set (&qfields::carry_letgo_time, G->time);
}

// vr_carry.qc:1170
Ent VR_Throw_Thrower (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Throw_Thrower);
	if (E (e)->owner != G->world)
	{
		return E (e)->owner;
	}
	if (E (e)->vr_throw_self == 2.0f)
	{
		return E (e)->carry_letgo;
	}
	return G->world;
}

// vr_carry.qc:1188
void VR_Throw_SelfFrame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Throw_SelfFrame);
	float t1 = F (77503); // (read before written on a path: the VM's slot)
	float t0;
	int f = bi::findflags (G->world, fld::vr_letgo_fall, 1.0f).ofs ();
	while (frame.turn () && f)
	{
		float fell = G->time - E (f)->carry_letgo_time;
		t0 = E (f)->carry_player != G->world;
		if (!QI (t0))
		{
			t1 = E (f)->fg_state != 0.0f;
		}
		t0 = t0 || t1;
		if (!QI (t0))
		{
			int t90 = qc::VR_Grapple_PropHolder (Ent (f)).ofs ();
			t1 = t90 != G->world.ofs ();
		}
		t0 = t0 || t1;
		t1 = fell > qk::VR_LETGO_FALL_MAX;
		t0 = t0 || t1;
		if (!QI (t0))
		{
			t1 = fell > 0.100000001f && E (f)->velocity.z > -10.0f;
		}
		if (t0 || t1)
		{
			bi::dprint (bi::sprintf (qstr::letgo_s_s_first_fall_over,
			                         E (f)->classname.bits (),
			                         fell,
			                         qbi::vlen (E (f)->velocity),
			                         E (E (f)->carry_letgo)->netname.bits ()));
			Ent (f).set (&qfields::vr_letgo_fall, 0.0f);
		}
		f = bi::findflags (Ent (f), fld::vr_letgo_fall, 1.0f).ofs ();
	}
	int e = bi::findflags (G->world, fld::vr_throw_self, 1.0f).ofs ();
	while (frame.turn () && e)
	{
		if (G->time < E (e)->vr_throw_self_at)
		{
		}
		else
		{
			t0 = E (e)->carry_player != G->world;
			if (!QI (t0))
			{
				t1 = E (e)->fg_state != 0.0f;
			}
			t0 = t0 || t1;
			if (!QI (t0))
			{
				t1 = E (e)->owner == G->world;
			}
			t0 = t0 || t1;
			if (!QI (t0))
			{
				t1 = E (e)->owner != E (e)->carry_letgo;
			}
			if (t0 || t1)
			{
				Ent (e).set (&qfields::vr_throw_self, 0.0f);
			}
			else
			{
				t0 = G->time - E (e)->carry_letgo_time;
				t1 = E (e)->owner.bits ();
				bi::dprint (bi::sprintf (qstr::throw_s_2f_s_after_s,
				                         E (e)->classname.bits (),
				                         t0,
				                         E (QI (t1))->netname.bits (),
				                         qbi::vlen (E (e)->velocity)));
				Ent (e).set (&qfields::owner, G->world);
				Ent (e).set (&qfields::vr_throw_self, 2.0f);
			}
		}
		e = bi::findflags (Ent (e), fld::vr_throw_self, 1.0f).ofs ();
	}
}

// vr_carry.qc:1252
float VR_Prop_Approach (Ent xProp, Ent xOther, glm::vec3 xVel)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Prop_Approach);
	glm::vec3 n;
	glm::vec3 c = 0.5f * (E (xProp)->absmin + E (xProp)->absmax);
	n.x = qbi::min_ (qbi::max_ (c.x, E (xOther)->absmin.x), E (xOther)->absmax.x);
	n.y = qbi::min_ (qbi::max_ (c.y, E (xOther)->absmin.y), E (xOther)->absmax.y);
	n.z = qbi::min_ (qbi::max_ (c.z, E (xOther)->absmin.z), E (xOther)->absmax.z);
	glm::vec3 d = n - c;
	if (qbi::vlen (d) < 1.0f)
	{
		d = (0.5f * (E (xOther)->absmin + E (xOther)->absmax)) - c;
	}
	if (qbi::vlen (d) < 0.00100000005f)
	{
		return qbi::vlen (xVel);
	}
	float speed = qbi::vlen (xVel);
	float towards = qdot (xVel, qbi::normalize (d));
	if ((towards <= 0.0f) || (speed <= 0.0f))
	{
		return towards;
	}
	return speed * (0.5f + ((0.5f * towards) / speed));
}

// vr_carry.qc:1279
float VR_Prop_ImpactWeight (float xMass)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Prop_ImpactWeight);
	float k = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_prop_impact_weight_curve));
	if ((k == 0.0f) || (xMass <= 0.0f))
	{
		return 1.0f;
	}
	float ref = qbi::max_ (0.00999999978f, qbi::cvar_hget (G->cvarh_vr_prop_impact_weight_ref));
	float t0 = bi::pow (xMass / ref, k);
	return qbi::min_ (t0, qbi::max_ (0.00999999978f, qbi::cvar_hget (G->cvarh_vr_prop_impact_weight_max)));
}

// systhrow (sysauditB top 3, sysaudit Props 3): the one strike of a thrown, flung or dropped thing `xThing` (a weapon or a
// prop) into `xTarg`, by `xBy` (its thrower, or whoever moved it; world: nobody), `xDmg` its damage before the zone,
// `xKind` VR_HIT_BLADE or VR_HIT_BASH, `xMass` kg and `xSpeed` u/s its blow's. Every path the same (they were three:
// forcegrabbable_touch, VR_SolidProp_Impact, VR_Prop_Flung): damage zones (a head hit's factor, PositionalDamage); the
// target's material for the sound and the effect, blood only on a target that bleeds (a crate splinters, a button or AD
// glass with no material of its own is stone: no blood); the dismember and decap rules; a stagger by its momentum on a
// living target (VR_HitStagger_Throw: real throws never staggered). Returns the damage dealt (after the zone).
float VR_Thrown_Strike (Ent xThing, Ent xTarg, Ent xBy, float xDmg, float xKind, float xMass, float xSpeed)
{
	QCPP_VM ();
	constexpr float chanAuto = 0.0f, attnNorm = 1.0f; // CHAN_AUTO, ATTN_NORM
	constexpr float matStone = 1.0f, matMetal = 3.0f; // VR_MAT_STONE, VR_MAT_METAL
	const glm::vec3 org = xThing->origin, flight = xThing->velocity;
	const glm::vec3 dir = qbi::normalize (flight);
	const float zone = qc::PositionalDamage (xThing, xTarg, org, dir);
	const float dmg = xDmg * qc::PositionalDamageFactor (zone);
	const float own = qc::VR_MaterialOf (xTarg);
	const bool bleeds = qc::VR_Hit_TargetBleeds (xTarg) != 0.0f;
	const float m = (qc::VR_Material_Fleshy (own) != 0.0f && !bleeds) ? matStone : own;
	const bool fleshy = qc::VR_Material_Fleshy (m) != 0.0f;
	const float kind = qc::VR_Hit_BlowKind (xThing, xBy, xKind);
	const bool metal = qc::VR_Prop_Metal (xThing) != 0.0f || m == matMetal;
	thrownStrikeLast.get () = ThrownStrikeNote {xTarg.ofs (), zone, m, 0.0f, 0, thrownStrikeLast.get ().count + 1}; // (vr_systhrow_test.cpp)
	if (metal)
	{
		qc::VR_SoundVaried (xThing, chanAuto, bi::impactsound (matMetal, kind, 0.0f), 1.0f, attnNorm);
	}
	else if (fleshy)
	{
		qc::VR_SoundVaried (xThing, chanAuto, qstr::fisthit_wav, 1.0f, attnNorm);
	}
	if (!metal)
	{
		qc::VR_Blunt_HitLayer (xThing, chanAuto, xTarg);
	}
	if (fleshy)
	{
		const float bleed = qc::VR_AgArmor_HitFx (xTarg, org, flight, dmg); // (armour plates: theirs)
		if (bleed > 0.0f)
		{
			qc::VR_ImpactFx (m, kind, xTarg, org, flight, dmg * bleed);
		}
	}
	else
	{
		qc::VR_ImpactFx (m, kind, xTarg, org, flight, dmg); // (its material's sound when this thing has none)
	}
	const float pop = qc::VR_Dismember_ThrownArm (xTarg, xThing, xBy, dmg); // (a heavy blunt thing at the head pops it)
	const bool alive = xTarg->health > 0.0f;
	// (a blade point first counts as blade-in: a weapon's or a prop's, the loose bayonet)
	G->vr_throw_bladein = G->vr_throw_bladestuck || qc::VR_Throw_PointFirst (xThing, xTarg);
	qc::VR_Decap_Damage (xTarg, xThing, xBy, dmg, pop);
	G->vr_throw_bladein = 0.0f;
	thrownStrikeLast.get ().dmg = dmg;
	if (alive && xTarg->health > 0.0f && xMass > 0.0f) // (whoever moved it, or nothing: a drop's momentum as a throw's)
	{
		qc::VR_HitStagger_Throw (xTarg, xBy, flight, xMass, xSpeed, dmg);
		thrownStrikeLast.get ().staggered = 1;
	}
	return dmg;
}
const ThrownStrikeNote& VR_Thrown_StrikeLast ()
{
	return thrownStrikeLast.get ();
}

// vr_carry.qc:1292
float VR_Prop_Flung (float xSpeed, float xOwnSpeed, float xTouch)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Prop_Flung);
	float t2 = F (77533); // (read before written on a path: the VM's slot)
	// QVR: a crucified zombie on its wall hit hard enough comes off it (vr_crucified.cpp); then struck as any monster
	if (qc::VR_Cruc_OnWall (G->other.ofs ()))
	{
		qc::VR_Cruc_PropHit (xSpeed, xOwnSpeed, xTouch);
	}
	float t0 = (!qbi::cvar_hget (G->cvarh_vr_prop_impact_damage) || (G->other == G->world)) || !E (G->other)->takedamage;
	float t1 = G->other == G->self;
	t0 = t0 || t1;
	if (!QI (t0))
	{
		// systhrow (sysaudit Props 3): anything that takes damage, as a thrown thing hits (a shootable button, AD glass,
		// a breakable wall, an explosive box); a player only with vr_prop_impact_players. Was monsters, players and crates.
		t1 = QCPP_SEQ (E (G->other)->classname, qstr::player) && !qbi::cvar_hget (G->cvarh_vr_prop_impact_players);
	}
	if (t0 || t1)
	{
		return 0.0f;
	}
	t0 = G->other == E (G->self)->vr_gib_bornin;
	if (QI (t0))
	{
		t1 = G->time < (E (G->self)->vr_gib_bornin_t + 0.100000001f);
		if (!QI (t1))
		{
			t2 = (G->time < (E (G->self)->vr_gib_made + qk::VR_GIB_BORNIN_FLIGHT)) &&
			     (E (G->self)->carry_letgo == G->world);
		}
		t1 = t1 || t2;
	}
	float freshTouch = t0 && t1;
	t0 = E (G->self)->vr_gib;
	t1 = t0 != 0.0f;
	if (QI (t1))
	{
		t1 = E (G->self)->vr_gib_made;
		t1 = t1 + qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_gib_spawn_harmless));
		t1 = (G->time < t1) || freshTouch;
	}
	if (t0 && t1)
	{
		if ((G->other == E (G->self)->vr_gib_bornin) || (E (G->self)->vr_gib_bornin == G->world) ||
		    (float)((int)E (G->other)->flags & (int)qk::FL_CLIENT))
		{
			// (one: a player before a monster)
			game::self ().set (&qfields::vr_gib_bornin, G->other);
			game::self ().set (&qfields::vr_gib_bornin_t, G->time);
		}
		if (qbi::cvar_hget (G->cvarh_developer) != 0.0f)
		{
			bi::dprint (bi::sprintf (qstr::prop_s_made_2f_s_ago,
			                         E (G->self)->classname.bits (),
			                         G->time - E (G->self)->vr_gib_made,
			                         E (G->other)->classname.bits ()));
		}
		G->vr_fling_gibspared = G->vr_fling_gibspared + 1.0f;
		return 0.0f;
	}
	t0 = E (G->self)->throwhit == qk::QVR_THROWHIT_NEVER_HIT;
	if (QI (t0))
	{
		int t90 = qc::VR_Throw_Thrower (G->self).ofs ();
		t1 = t90 != G->world.ofs ();
	}
	t0 = t0 && t1;
	if (!QI (t0))
	{
		t1 = E (G->self)->carry_player != G->world;
	}
	t0 = t0 || t1;
	if (!QI (t0))
	{
		t1 = E (G->self)->fg_state != 0.0f;
	}
	t0 = t0 || t1;
	if (!QI (t0))
	{
		t1 = E (G->self)->vr_gib;
		t2 = (t1 != 0.0f) && !E (G->self)->vr_rigid;
		t1 = t1 && t2;
	}
	t0 = t0 || t1;
	if (!QI (t0))
	{
		t1 = G->time < (E (G->self)->vr_fling_hit + qk::VR_FLING_REHIT);
	}
	if (t0 || t1)
	{
		return 0.0f;
	}
	float mass = qc::VR_Thrown_Mass (G->self);
	t0 = qbi::cvar_hget (G->cvarh_vr_prop_impact_min_speed);
	float least = qbi::max_ (1.0f, t0 * qc::VRMetersToUnits ());
	if (mass < qbi::cvar_hget (G->cvarh_vr_prop_impact_min_mass))
	{
		return 0.0f;
	}
	float threshold = least * qc::VR_Thrown_Lenient (G->self);
	if (xTouch != 0.0f)
	{
		glm::vec3 relative = E (G->self)->velocity - E (G->other)->velocity;
		t0 = qbi::vlen (E (G->self)->velocity) < (threshold * 0.99000001f);
		if (!QI (t0))
		{
			t1 = qbi::vlen (relative) < (threshold * 0.99000001f);
		}
		if (t0 || t1)
		{
			return 0.0f;
		}
		xSpeed = qc::VR_Prop_Approach (G->self, G->other, relative);
		xOwnSpeed = qc::VR_Prop_Approach (G->self, G->other, E (G->self)->velocity);
	}
	if (qbi::min_ (xSpeed, xOwnSpeed) < threshold)
	{
		return 0.0f;
	}
	int holder = qc::VR_Grapple_PropHolder (G->self).ofs ();
	t0 = E (G->self)->vr_wp_wearer.bits ();
	if (QI (t0))
	{
		t1 = G->other == E (G->self)->vr_wp_wearer;
	}
	if ((t0 && t1) && G->time < (E (G->self)->vr_monster_drop + 1.0f))
	{
		// (a worn backpack just torn off its wearer, vr_wornpack.qc: not flung into it)
		return 0.0f;
	}
	t0 = (float)((int)E (G->other)->flags & (int)qk::FL_CLIENT);
	t1 = (t0 != 0.0f) && (E (G->self)->vr_monster_drop > 0.0f);
	if (t0 && t1)
	{
		if (G->time < (E (G->self)->vr_monster_drop + qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_prop_drop_grace))))
		{
			if (qbi::cvar_hget (G->cvarh_developer) != 0.0f)
			{
				bi::dprint (bi::sprintf (qstr::prop_s_a_monster_dropped_2f,
				                         E (G->self)->classname.bits (),
				                         G->time - E (G->self)->vr_monster_drop,
				                         E (G->other)->netname.bits ()));
			}
			G->vr_fling_dropspared = G->vr_fling_dropspared + 1.0f;
			return 0.0f;
		}
		glm::vec3 flat = E (G->self)->velocity;
		flat.z = 0.0f;
		t0 = E (G->self)->velocity.z < 0.0f;
		if (QI (t0))
		{
			t1 = 0.0f - E (G->self)->velocity.z;
			t1 = t1 >= qbi::vlen (flat);
		}
		float falling = t0 && t1;
		t0 = (qbi::cvar_hget (G->cvarh_vr_prop_drop_falls_only) && !falling) && E (G->self)->carry_letgo == G->world;
		t1 = holder == G->world.ofs ();
		if (t0 && t1)
		{
			if (qbi::cvar_hget (G->cvarh_developer) != 0.0f)
			{
				bi::dprint (bi::sprintf (qstr::prop_s_a_monster_dropped_met,
				                         E (G->self)->classname.bits (),
				                         E (G->other)->netname.bits (),
				                         E (G->self)->velocity));
			}
			G->vr_fling_dropspared = G->vr_fling_dropspared + 1.0f;
			return 0.0f;
		}
	}
	t0 = G->other.ofs () == holder;
	if (!QI (t0))
	{
		t1 = G->other == E (G->self)->carry_letgo;
		if (QI (t1))
		{
			t2 = E (G->self)->vr_letgo_fall;
			int t3 = QI (t2 != 0.0f);
			if (!t3)
			{
				t3 = QI (E (G->self)->carry_letgo_time);
				t3 = QI (QF (t3) + qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_throw_self_grace)));
				t3 = QI (G->time < QF (t3));
			}
			t2 = t2 || QF (t3);
		}
		t1 = t1 && t2;
	}
	if (t0 || t1)
	{
		return 0.0f;
	}
	int attacker = holder;
	if ((attacker == G->world.ofs ()) && (float)((int)E (E (G->self)->owner)->flags & (int)qk::FL_MONSTER) &&
	    (E (E (G->self)->owner)->health > 0.0f))
	{
		// (a monster threw it: a grunt's thrown thing, its own credit for infighting)
		attacker = E (G->self)->owner.ofs ();
	}
	if ((attacker == G->world.ofs ()) && (E (G->self)->vr_impulse_by != G->world) &&
	    (G->time < (E (G->self)->vr_impulse_t + qk::VR_FLING_CREDIT)))
	{
		// (a blast flung it: its owner's, for kills and infighting)
		attacker = E (G->self)->vr_impulse_by.ofs ();
	}
	if ((attacker == G->world.ofs ()) && (E (G->self)->carry_letgo != G->world) &&
	    (G->time < (E (G->self)->carry_letgo_time + qk::VR_FLING_CREDIT)))
	{
		attacker = E (G->self)->carry_letgo.ofs ();
	}
	float weapon = QCPP_SEQ (E (G->self)->classname, qstr::thrown_weapon);
	float base = weapon != 0.0f ? qc::GetThrownWeaponBaseDamage (G->self) : 0.0f;
	if (!QI (base))
	{
		base = qbi::cvar_hget (E (G->self)->vr_gib != 0.0f ? G->cvarh_vr_gib_throw_damage : G->cvarh_vr_carry_throw_damage);
	}
	float own = weapon != 0.0f ? bi::weaponvalue (E (G->self)->model, qstr::w_throwdmg)
	                           : bi::propvalue (G->self, qstr::throw_dmg);
	float speedMult = qbi::min_ (xSpeed / least, qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_prop_impact_speed_max)));
	float weightMult = qc::VR_Prop_ImpactWeight (mass);
	float dmg = (((base * own) * qbi::cvar_hget (G->cvarh_vr_prop_impact_mult)) * speedMult) * weightMult;
	if (dmg <= 0.0f)
	{
		return 0.0f;
	}
	game::self ().set (&qfields::vr_fling_hit, G->time);
	if (E (G->self)->vr_monster_drop > 0.0f && (float)((int)E (G->other)->flags & (int)qk::FL_CLIENT))
	{
		G->vr_fling_drophits = G->vr_fling_drophits + 1.0f;
	}
	if (E (G->self)->vr_gib != 0.0f)
	{
		G->vr_fling_gibhits = G->vr_fling_gibhits + 1.0f;
	}
	// if(cvar_hget(cvarh_developer)) dprint(sprintf("prop: flung %s (%.1f kg, a gib made %.2f s ago) into %s at %.0f u/s (its own %.0f): %.1f damage", self.classname,
	if (qbi::cvar_hget (G->cvarh_developer) != 0.0f)
	{
		bi::dprint (bi::sprintf (qstr::prop_flung_s_1f_kg_a,
		                         E (G->self)->classname.bits (),
		                         mass,
		                         E (G->self)->vr_gib != 0.0f ? G->time - E (G->self)->vr_gib_made : -1.0f,
		                         E (G->other)->classname.bits (),
		                         xSpeed,
		                         xOwnSpeed,
		                         dmg));
	}
	if (qbi::cvar_hget (G->cvarh_developer) != 0.0f)
	{
		bi::dprint (bi::sprintf (qstr::base_1f_x_2f_speed_x,
		                         base,
		                         own,
		                         speedMult,
		                         weightMult,
		                         attacker == G->world.ofs () ? qstr::nobody.id () : E (attacker)->netname.id ()));
	}
	// systhrow (sysauditB top 3): the one strike of a thrown, flung or dropped thing (VR_Thrown_Strike): the zone, the
	// target's material (its sound, no blood off what never bleeds), dismember and decap, the stagger by its momentum
	qc::VR_Thrown_Strike (G->self, G->other, Ent (attacker), dmg, 9.0f, mass, xSpeed); // VR_HIT_BASH
	return 1.0f;
}

// vr_carry.qc:1446
void VR_Carry_Throw (Ent self, Ent xBox, glm::vec3 v)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Carry_Throw);
	xBox.set (&qfields::velocity, v);
	// (VR_Carry_Release: 1 thrown with both hands)
	xBox.set (&qfields::vr_throw_2h, 0.0f);
	bi::dprint (qstr::carry_thrown_at);
	bi::dprint (bi::vtos (v));
	bi::dprint (qstr::space_lp);
	bi::dprint (bi::ftos (qbi::vlen (v)));
	bi::dprint (qstr::u_s_spin);
	bi::dprint (bi::vtos (E (xBox)->vr_spin));
	bi::dprint (qstr::nl);
	if ((qbi::cvar_hget (G->cvarh_vr_throw_gravity) > 0.0f) && (qbi::cvar_hget (G->cvarh_sv_gravity) > 0.0f))
	{
		xBox.set (&qfields::gravity, qc::VR_Throw_GravityScale ());
	}
	int t0 = QI (qbi::vlen (v));
	float t90 = qc::VR_Thrown_Lenient (xBox);
	const bool missile = QF (t0) > (qk::VR_THROW_MISSILE_SPEED * t90);
	// bayothrow (his VR note 2026-12-04 17:11: a thrown loose bayonet stuck in nothing): a blade carried as a prop (an
	// engine blade: the loose bayonet) is thrown as a weapon is (CreateThrownWeapon): its thrower's however fast it
	// leaves the hand, so its point may stick (vr_axestick.cpp beforeStep looks only at a player's throws; under
	// VR_THROW_MISSILE_SPEED, 6.4 m/s, it was the world's and never looked at, a dagger thrown alike sticking) and its
	// hits hurt by their speed. The missile speed starts only its grace sparing the thrower, as a weapon's.
	const bool blade = !missile && qbi::vlen (v) > 0.0f && qvr::axestick::bladeHow (xBox.ed ()) > 0;
	if (missile || blade)
	{
		xBox.set (&qfields::throwhit, qk::QVR_THROWHIT_NEVER_HIT);
		xBox.set (&qfields::throwdmgspeed, qc::VR_Throw_DmgSpeed ());
		xBox.set (&qfields::carry_thrown, G->time);
		if (E (xBox)->takedamage == qk::DAMAGE_NO)
		{
			// (.health: not of a thing with health of its own, an explosive box)
			qc::SetThrownWeaponDealDamage (xBox, 1.0f);
		}
		qc::SetThrownWeaponBaseDamage (xBox,
		                               qbi::cvar_hget (E (xBox)->vr_gib != 0.0f ? G->cvarh_vr_gib_throw_damage
		                                                                        : G->cvarh_vr_carry_throw_damage));
		xBox.set (&qfields::owner, self);
		xBox.set (&qfields::vr_letgo_fall, 0.0f);
		// (it spares you only for vr_throw_self_grace)
		if (missile)
			qc::VR_Throw_SelfStart (xBox, self);
		else
			xBox.set (&qfields::vr_throw_self, 0.0f);
		return;
	}
	xBox.set (&qfields::owner, G->world);
	xBox.set (&qfields::vr_throw_self, 0.0f);
	xBox.set (&qfields::vr_letgo_fall, E (xBox)->carry_letgo != G->world);
}

// vr_carry.qc:1489
glm::vec3 VR_Carry_ThrowVel (Ent xBox, glm::vec3 xVel, glm::vec3 xFlick, float xHands)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Carry_ThrowVel);
	glm::vec3 v0 = bi::throwvelocity (xVel, xFlick, bi::propvalue (xBox, qstr::mass), xHands);
	v0 = v0 * qc::VRMetersToUnits ();
	glm::vec3 v = v0 * qbi::cvar_hget (G->cvarh_vr_carry_throw_mult);
	// a heavy thing leaves the hand slower
	v0 = v * bi::propvalue (xBox, qstr::throw_);
	return v0;
}

// vr_carry.qc:1495
void VR_Carry_Release (float xHand, Ent xBox)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Carry_Release);
	const Ent self = game::self ();
	float hands = 1.0f;
	if ((!E (xBox)->carry_2h && (E (xBox)->carry_2h_end > 0.0f)) && (G->time - E (xBox)->carry_2h_end) < 1.0f)
	{
		bi::dprint (bi::sprintf (qstr::throw_a_prop_held_in_both, G->time - E (xBox)->carry_2h_end));
	}
	float t0 = E (xBox)->carry_2h;
	if (!(t0 != 0.0f))
	{
		F (OFS_RETURN) = qc::VR_Throw_2hRecent (E (xBox)->carry_2h_end);
	}
	if (t0 || F (OFS_RETURN))
	{
		hands = 2.0f;
	}
	glm::vec3 refNow = hands == 2.0f ? (E (xBox)->absmin + E (xBox)->absmax) * 0.5f
	                                 : (self->handpos * float (xHand != qk::cVR_OffHand)) +
	                                       (self->offhandpos * float (xHand == qk::cVR_OffHand));
	qc::VR_Hand_Release (G->self, xHand, qstr::letgo);
	// systhrow (sysauditB Thrown 5): two hands: both hands' averaged, as a weapon's (VR_Throw_HandsVel; a prop's x1)
	glm::vec3 throwFlick;
	glm::vec3 throwVel = qc::VR_Throw_HandsVel (self, xHand, hands, 1.0f, throwFlick);
	glm::vec3 v = qc::VR_Carry_ThrowVel (xBox, throwVel, throwFlick, hands);
	float throwGravity = qc::VR_Throw_Gravity ();
	glm::vec3
	    startAt = qc::VR_Throw_BackProject (self, G->self, xHand, E (xBox)->origin, refNow, v, E (xBox)->mins, E (xBox)->maxs, throwGravity);
	if (qvne (startAt, E (xBox)->origin))
	{
		F (OFS_RETURN) = qbi::vlen (G->vr_throw_vel);
		bi::dprint (
		    bi::sprintf (qstr::carry_released_3f_s_ago_from, G->vr_throw_age, startAt, G->vr_throw_vel, F (OFS_RETURN)));
	}
	v = G->vr_throw_vel;
	bi::setorigin (xBox, startAt);
	qc::VR_Carry_Loose (xBox);
	v = qc::VRThrowAssist (G->self, E (xBox)->origin, v, throwGravity);
	glm::vec3 v12 = qc::VRThrowSpinCapped (
	    (self->handavel * float (xHand != qk::cVR_OffHand)) + (self->offhandavel * float (xHand == qk::cVR_OffHand)));
	bi::propvalue (xBox, qstr::mass);
	QSETV (OFS_RETURN, qc::VR_Throw_Spin (v12, F (OFS_RETURN), hands));
	xBox.set (&qfields::vr_spin, QV (OFS_RETURN));
	qc::VR_Carry_Throw (self, xBox, v);
	// (its hits hurt vr_throw_2h_damage times more)
	xBox.set (&qfields::vr_throw_2h, hands == 2.0f);
	v12 = E (xBox)->velocity;
	glm::vec3 v13 = self->velocity;
	xBox.set (&qfields::velocity, v12 + (v13 * qc::VR_Throw_Inherit (G->self)));
	if (qvne (self->velocity, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		bi::dprint (bi::sprintf (qstr::carry_with_your_motion_0f_u,
		                         qbi::vlen (self->velocity),
		                         E (xBox)->velocity,
		                         qbi::vlen (E (xBox)->velocity)));
	}
	if (hands == 2.0f)
	{
		qc::VR_Throw_TwoHanded (G->self, xBox);
	}
	// a crate or barrel let go of from over the head (vr_crates.qc)
	qc::VR_Crate_SlamReleased (xBox, hands);
	// (a hard throw bursts it on a wall, however heavy: VR_Gib_HardThrow)
	xBox.set (&qfields::vr_gib_handspeed, qbi::vlen (throwVel));
	// a gib or head thrown hard bursts on a wall, softer may stick
	qc::VR_Gib_Released (xBox, qbi::vlen (v), xHand);
	// a live grenade is the player's (vr_grenade.qc)
	qc::VR_Grenade_Released (xBox, xHand);
}

// vr_carry.qc:1561
void VR_CollectFx_Note (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_CollectFx_Note);
	G->vr_cfx_ent = e;
	G->vr_cfx_model = E (e)->modelindex;
	G->vr_cfx_org = E (e)->origin;
	G->vr_cfx_ang = E (e)->angles;
}

// vr_carry.qc:1570
void VR_CollectFx_Send (Ent self, float xHand, Ent e, float hotspot)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_CollectFx_Send);
	float ternary;
	if (!QI (hotspot))
	{
		if (xHand == qk::cVR_OffHand)
		{
			ternary = self->offhand_hotspot;
		}
		else
		{
			ternary = self->mainhand_hotspot;
		}
		hotspot = ternary;
	}
	if ((e != G->vr_cfx_ent) || (!G->vr_cfx_model) ||
	    !(((hotspot >= 3.0f) * (hotspot <= 9.0f)) * (hotspot != 7.0f) || (hotspot == qk::QVR_HS_GRENADE_POUCH) ||
	      (hotspot == qk::QVR_HS_AMMO_POUCH) || (hotspot == qk::QVR_CFX_INTO_HAND)))
	{
		return;
	}
	bi::collectfx (xHand, e, hotspot, G->vr_cfx_model, G->vr_cfx_org, G->vr_cfx_ang);
	G->vr_cfx_ent = G->world;
}

// vr_carry.qc:1590
float VR_Carry_IsCollectable (Ent e, float xBackpack)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Carry_IsCollectable);
	if ((e == G->world) || QCPP_SEQ (E (e)->model, G->string_null) || E (e)->vr_wearable || E (e)->vr_pickup_obj ||
	    E (e)->vr_gib)
	{
		return 0.0f;
	}
	if (E (e)->carry_use == game::Fn (fnum::BackpackTouch))
	{
		return xBackpack;
	}
	return qc::VR_Reload_IsAmmoBox (e) || QCPP_SEQ (E (e)->classname, qstr::item_health) ||
	       (E (e)->carry_use == game::Fn (fnum::health_touch)) ||
	       (E (e)->carry_use == game::Fn (fnum::MGH_horde_health_touch));
}

// vr_carry.qc:1605
void VR_Carry_ItemsFrame (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Carry_ItemsFrame);
	float ternary, ternary_77502;
	int a = self->offhand_held.ofs ();
	int b = self->mainhand_held.ofs ();
	if (a != b && qc::VR_Carry_IsCollectable (Ent (a), 1.0f))
	{
		ternary = 1.0f;
	}
	else
	{
		ternary = 0.0f;
	}
	if (a != b && qc::VR_Carry_IsCollectable (Ent (b), 1.0f))
	{
		ternary_77502 = 2.0f;
	}
	else
	{
		ternary_77502 = 0.0f;
	}
	self.set (&qfields::vr_carry_items, ternary + ternary_77502);
}

// vr_carry.qc:1615
void VR_Carry_FullCue (Ent self, float xHand, Ent xBox)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Carry_FullCue);
	bi::dprint (bi::sprintf (qstr::carry_full_up_s_hand_g, E (xBox)->classname.bits (), xHand));
	if (!qbi::cvar_hget (G->cvarh_vr_carry_full_cue) || G->time < self->vr_carry_fullcue)
	{
		return;
	}
	self.set (&qfields::vr_carry_fullcue, G->time + 0.400000006f);
	qc::sound (self,
	           (qk::CHAN_HAND * (xHand != qk::cVR_OffHand)) + (qk::CHAN_HAND2 * (xHand == qk::cVR_OffHand)),
	           qstr::vr_pack_full_wav,
	           0.899999976f,
	           qk::ATTN_NORM);
	qc::VR_Haptic_PackFull (xHand);
}

// vr_carry.qc:1632
void VR_Carry_Take (float xHand, Ent xBox)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Carry_Take);
	qc::VR_CollectFx_Note (xBox);
	int oldSelf = G->self.ofs ();
	int oldOther = G->other.ofs ();
	game::self ().set (&qfields::touchinghand, xHand);
	xBox.set (&qfields::handtouch_hand, xHand);
	xBox.set (&qfields::handtouch_ent, G->self);
	G->other = G->self;
	G->self = xBox;
	// pickups ignore non-solid items; it is held as one
	xBox.set (&qfields::solid, qk::SOLID_NOT_BUT_TOUCHABLE);
	QCALLD (E (xBox)->carry_use);
	if (QI (QCPP_SNE (E (xBox)->model, G->string_null)))
	{
		// not taken (full up): still held
		xBox.set (&qfields::solid, qk::SOLID_NOT);
	}
	G->self = Ent (oldSelf);
	G->other = Ent (oldOther);
	// taken (else: full up, still held)
	if (QCPP_SEQ (E (xBox)->model, G->string_null))
	{
		qc::VR_Hand_Release (G->self, xHand, qstr::letgo);
		// (a deathmatch item comes back: carried by no one)
		xBox.set (&qfields::carry_player, G->world);
		qc::VR_CollectFx_Send (game::self (), xHand, xBox, G->vr_carry_take_into);
	}
}

// vr_carry.qc:1663
float VR_Carry_On (Ent xBox)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Carry_On);
	return qbi::cvar_hget (G->cvarh_vr_carry) || !(float)((int)E (xBox)->flags & (int)qk::FL_ITEM);
}

// vr_carry.qc:1672
float VR_Carry_AutoCollect (float xHand, Ent xBox)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Carry_AutoCollect);
	float mode = qbi::cvar_hget (G->cvarh_vr_carry_autocollect);
	if (qc::VR_FlatPlay (G->self) && (mode < 1.0f))
	{
		mode = 1.0f;
	}
	float t0 = qc::VR_FlatPlay (G->self);
	float t1 = t0 != 0.0f;
	if (QI (t1))
	{
		t1 = QCPP_SNE (E (xBox)->model, G->string_null);
	}
	float flatObject = float (t0 && t1) && E (xBox)->vr_pickup_obj && (E (xBox)->vr_pickup_obj != qk::QVR_PICKUPOBJ_WEAPON);
	float packs = (mode >= 2.0f) ||
	              (E (xBox)->carry_fgcaught && (qbi::cvar_hget (G->cvarh_vr_forcegrab_pack_collect) != 0.0f));
	t0 = (!mode) || E (xBox)->carry_autotried;
	t1 = E (xBox)->carry_2h;
	if ((t0 || t1) || (!flatObject && !qc::VR_Carry_IsCollectable (xBox, packs)))
	{
		return 0.0f;
	}
	xBox.set (&qfields::carry_autotried, 1.0f);
	G->vr_carry_take_into = qk::QVR_CFX_INTO_HAND;
	qc::VR_Carry_Take (xHand, xBox);
	G->vr_carry_take_into = 0.0f;
	if (QCPP_SEQ (E (xBox)->model, G->string_null))
	{
		bi::dprint (bi::sprintf (qstr::carry_taken_at_once_hand_g, xHand));
		return 1.0f;
	}
	qc::VR_Carry_FullCue (game::self (), xHand, xBox);
	return 0.0f;
}

// vr_carry.qc:1709
float VR_Carry_AtHolster (Ent self, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Carry_AtHolster);
	float ternary;
	if (xHand == qk::cVR_OffHand)
	{
		ternary = self->offhand_hotspot;
	}
	else
	{
		ternary = self->mainhand_hotspot;
	}
	float hotspot = ternary;
	return ((hotspot >= 3.0f) * (hotspot <= 9.0f)) * (hotspot != 7.0f) || (hotspot == qk::QVR_HS_GRENADE_POUCH) ||
	       (hotspot == qk::QVR_HS_AMMO_POUCH);
}

// vr_carry.qc:1722
void VR_Carry_HoldGiven (Ent p, float xHand, Ent xBox)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Carry_HoldGiven);
	if (xHand == qk::cVR_MainHand)
	{
		p.set (&qfields::vr_carry_given_main, xBox);
		return;
	}
	p.set (&qfields::vr_carry_given_off, xBox);
}

// vr_carry.qc:1736
float VR_Carry_GivenHeld (Ent self, float xHand, Ent xBox)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Carry_GivenHeld);
	int ternary;
	if (xHand == qk::cVR_MainHand)
	{
		ternary = self->vr_carry_given_main.ofs ();
	}
	else
	{
		ternary = self->vr_carry_given_off.ofs ();
	}
	int given = ternary;
	if (given == G->world.ofs ())
	{
		return 0.0f;
	}
	if (given == xBox.ofs () &&
	    !(((!(!(float)((int)self->vrbits0 & (int)qk::QVR_VRBITS0_MAINHAND_GRABBING))) * (xHand != qk::cVR_OffHand)) +
	      ((!(!(float)((int)self->vrbits0 & (int)qk::QVR_VRBITS0_OFFHAND_GRABBING))) * (xHand == qk::cVR_OffHand))))
	{
		return 1.0f;
	}
	qc::VR_Carry_HoldGiven (self, xHand, G->world);
	return 0.0f;
}

// A carried thing stowed at a holster (sysaudit A Holsters 2), one answer for the headset's let-go at a holster and
// flat's holster keys: a holster pickup (a key, a powerup) into its holster; anything else into the pack, or (the
// pack full: the full cue) let go loose there. False: not stowed (Take Mode 1, a grenade): the caller lets it go or
// refuses. Runs with self the player.
bool VR_Hand_StowAt (Ent p, float xHand, Ent box)
{
	QCPP_VM ();
	if (E (box)->vr_pickup_obj == 3.0f) // QVR_PICKUPOBJ_HOLSTER
	{
		qc::VR_PickupObj_Holster (xHand, box);
		return true;
	}
	if (qbi::cvar_hget (G->cvarh_vr_carry_take) == 1.0f || qc::VR_Grenade_Is (box) != 0.0f)
	{
		return false;
	}
	bi::dprint (qstr::carry_into_the_pack_nl);
	qc::VR_Carry_Take (xHand, box);
	if (QCPP_SEQ (E (box)->model, G->string_null))
	{
		return true;
	}
	qc::VR_Carry_FullCue (p, xHand, box);
	qc::VR_Hand_Release (p, xHand, qstr::letgo);
	qc::VR_Carry_Loose (box);
	box.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	return true;
}

// vr_carry.qc:1751
void VR_Carry_HandFrame (float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Carry_HandFrame);
	// a blow on a corpse (vr_corpse_gib, combat.qc)
	qc::VR_Corpse_StrikeFrame (xHand);
	int box = qc::VR_Carry_Held (G->self, xHand).ofs ();
	if (box != G->world.ofs () && qc::VR_Ragdoll_HandFrame (game::self (), xHand, Ent (box)))
	{
		// (a ragdoll's limb: the engine moves it)
		return;
	}
	if ((box == G->world.ofs ()) ||
	    (E (box)->carry_2h &&
	     (box == qc::VR_Carry_Held (G->self, (0.0f * (xHand != qk::cVR_OffHand)) + (xHand == qk::cVR_OffHand)).ofs ())))
	{
		// (held in both hands: VR_Carry_TwoHandFrame)
		return;
	}
	if (QCPP_SEQ (E (box)->model, G->string_null) || (E (box)->carry_player != G->self) ||
	    (E (G->self)->health <= 0.0f) || !qc::VR_Carry_On (Ent (box)))
	{
		bi::dprint (qstr::carry_lost_nl);
		qc::VR_Hand_Release (G->self, xHand, qstr::letgo);
		if (E (box)->carry_player == G->self)
		{
			qc::VR_Carry_Loose (Ent (box));
		}
		return;
	}
	qc::VR_Carry_KeepAlive (Ent (box));
	// also before a release in this frame
	bi::portal_carry (Ent (box), G->self, xHand, 0.0f);
	if (qc::VR_Carry_AutoCollect (xHand, Ent (box)) != 0.0f)
	{
		return;
	}
	// (still held: its GRABBED tips on it, once; the tutorial's keycard)
	qc::VR_Tips_Grabbed (Ent (box));
	float takeMode = qbi::cvar_hget (G->cvarh_vr_carry_take);
	// (every frame: the grip's press forgets it)
	float given = qc::VR_Carry_GivenHeld (game::self (), xHand, Ent (box));
	// (pouchtrigger: or the trigger that took it from a pouch, held: VR_PouchTrig_Holding)
	if (!qc::VR_PouchTrig_Holding (G->self, xHand) && (!given))
	{
		if (qc::VR_HandGrenade_LetGo (xHand, Ent (box)) != 0.0f)
		{
			return;
		}
		float t0 = qc::VR_Reload_LetGo (xHand, Ent (box));
		if (!(t0 != 0.0f))
		{
			F (OFS_RETURN) = qc::VR_Reload_PouchTakesBox (xHand, Ent (box));
		}
		if (t0 || F (OFS_RETURN))
		{
			return;
		}
		if (E (box)->vr_wearable != 0.0f)
		{
			if (!QI (qc::VR_Armor_LetGo (xHand, Ent (box))))
			{
				bi::dprint (qstr::carry_let_go_nl);
				qc::VR_Carry_Release (xHand, Ent (box));
			}
			return;
		}
		// let go at a holster (not just out of a two-hand hold): stowed as flat's holster keys stow it (VR_Hand_StowAt)
		if (QI (qc::VR_Carry_AtHolster (game::self (), xHand)) && !qc::VR_Throw_2hRecent (E (box)->carry_2h_end) &&
		    qc::VR_Hand_StowAt (G->self, xHand, Ent (box)))
		{
			return;
		}
		bi::dprint (qstr::carry_let_go_nl);
		qc::VR_Carry_Release (xHand, Ent (box));
		return;
	}
	float trigger = (E (G->self)->button0 * (xHand != qk::cVR_OffHand)) +
	                (E (G->self)->button3 * (xHand == qk::cVR_OffHand));
	if (E (box)->vr_wearable != 0.0f)
	{
		// over the torso: a haptic hint
		qc::VR_Armor_HeldFrame (game::self (), xHand, Ent (box));
	}
	else
	{
		if (qc::VR_HandGrenade_Trigger (xHand, Ent (box), float (trigger && (trigger != 0.0f) && !E (box)->carry_trigger)) !=
		    0.0f)
		{
		}
		else
		{
			if (((takeMode != 0.0f) && trigger && !E (box)->carry_trigger) && !E (box)->vr_pickup_obj)
			{
				Ent (box).set (&qfields::carry_trigger, trigger);
				qc::VR_Carry_Take (xHand, Ent (box));
				if (QCPP_SEQ (E (box)->model, G->string_null))
				{
					// taken (VR_Carry_Take let go of it)
					return;
				}
				// (full up: still held)
				qc::VR_Carry_FullCue (game::self (), xHand, Ent (box));
			}
		}
	}
	Ent (box).set (&qfields::carry_trigger, trigger);
	glm::vec3 handRot = (E (G->self)->handrot * float (xHand != qk::cVR_OffHand)) +
	                    (E (G->self)->offhandrot * float (xHand == qk::cVR_OffHand));
	bi::carryplace (Ent (box), handRot, E (box)->carry_offset);
	QSETV3 (box, fld::carry_offset_x, 107938, QV (OFS_RETURN));
	bi::makevectors (handRot);
	glm::vec3 v7 = (E (G->self)->handpos * float (xHand != qk::cVR_OffHand)) +
	               (E (G->self)->offhandpos * float (xHand == qk::cVR_OffHand));
	glm::vec3 target = ((v7 + (G->v_forward * E (box)->carry_offset.x)) + (G->v_right * E (box)->carry_offset.y)) +
	                   (G->v_up * E (box)->carry_offset.z);
	if (!QI (qc::VR_Carry_Follow (Ent (box), target)))
	{
		// stuck behind something
		qc::VR_Carry_Release (xHand, Ent (box));
		return;
	}
	qc::VR_Reload_HeldFrame (xHand, Ent (box));
}

// vr_carry.qc:1900
float VR_Carry_FollowTeleported (Ent self, Ent box, glm::vec3 target, glm::vec3 mid, float clearance)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Carry_FollowTeleported);
	glm::vec3 flat = target - self->origin;
	flat.z = 0.0f;
	if (qbi::vlen (flat) > 64.0f)
	{
		// (the hands not yet moved with the player)
		return 1.0f;
	}
	// (the walls: not the player's box, not the thing)
	glm::vec3 v0 = self->origin + self->view_ofs;
	bi::traceline (v0, target + mid, 1.0f, box);
	glm::vec3 dest = G->trace_endpos;
	if (G->trace_fraction < 1.0f)
	{
		dest = dest + (G->trace_plane_normal * clearance);
	}
	dest = dest - mid;
	box.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	if (G->frametime > 0.0f && qbi::vlen (dest - E (box)->origin) < 32.0f)
	{
		v0 = (dest - E (box)->origin) * (1.0f / G->frametime);
		box.set (&qfields::velocity, v0);
	}
	bi::setorigin (box, dest);
	return 1.0f;
}

// vr_carry.qc:1927
void VR_Carry_Teleported (Ent p, glm::vec3 xFrom)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Carry_Teleported);
	qc::VR_Embed_TakeBack (p, Str::engine ("you are teleported")); // (player11: a near exit left the hand on the body)
	glm::vec3 d = E (p)->origin - xFrom;
	int a = E (p)->mainhand_held.ofs ();
	int b = E (p)->offhand_held.ofs ();
	if ((a == G->world.ofs ()) && (b == G->world.ofs ()))
	{
		return;
	}
	QSETF (p, fld::carry_teleported, 108024, G->time + 0.300000012f);
	if (a != G->world.ofs () && E (a)->carry_player == p)
	{
		if (E (a)->carry_portal > 0.0f)
		{
			Ent (a).set (&qfields::carry_portal, 0.0f);
		}
		else
		{
			bi::setorigin (Ent (a), E (a)->origin + d);
		}
	}
	if (((b != G->world.ofs ()) && (b != a)) && E (b)->carry_player == p)
	{
		if (E (b)->carry_portal > 0.0f)
		{
			Ent (b).set (&qfields::carry_portal, 0.0f);
		}
		else
		{
			bi::setorigin (Ent (b), E (b)->origin + d);
		}
	}
	bi::dprint (bi::sprintf (qstr::carry_teleported_with_the_player_moved, d));
}

// vr_carry.qc:1959
float VR_Carry_Follow (Ent box, glm::vec3 target)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Carry_Follow);
	glm::vec3 wanted = target;
	if (qc::VR_FlatReload_ProcHolds (G->self, box) != 0.0f)
	{
		if (G->frametime > 0.0f)
		{
			box.set (&qfields::velocity, (target - E (box)->origin) * (1.0f / G->frametime));
		}
		bi::setorigin (box, target);
		return 1.0f;
	}
	target = bi::carrybody (box, G->self, target);
	// if(trace_allsolid || carry2h::pulledOff(...)) (a large thing's middle is over 32 from its place with the hand on it)
	float t0 = G->trace_allsolid != 0.0f;
	if (!QI (t0))
	{
		t0 = qvr::carry2h::pulledOff (PROG_TO_EDICT (box.ofs ()), PROG_TO_EDICT (G->self.ofs ()), wanted, target);
	}
	if (G->trace_allsolid || t0)
	{
		// doorgrab4: flat play's throw (the B key) swings the hand back past the shoulder and forward again: a wide
		// thing in one hand (a door's panel: 72 units across at 9 kg) met the body there and was let go mid wind-up,
		// nothing thrown ("the wind-up is over: what it held is gone"). The throw keeps it: out of the body where
		// carrybody found room, else where it is; it leaves the hand at the throw's own speed.
		if (qc::VR_FlatThrow_Has (G->self, box) == 0.0f)
		{
			bi::dprint (qstr::carry_stopped_at_the_body_let);
			return 0.0f;
		}
		Con_DPrintf ("carry: stopped at the body, kept: the flat throw has it\n");
		if (G->trace_allsolid != 0.0f)
		{
			target = E (box)->origin;
		}
	}
	glm::vec3 from = E (box)->origin;
	glm::vec3 mid = glm::vec3 (0.0f, 0.0f, 0.0f);
	float clearance = qbi::max_ (1.0f, E (box)->maxs.x);
	if (E (box)->carry_rigid == 2.0f)
	{
		bi::modelcentre (box);
		mid = QV (OFS_RETURN) - E (box)->origin;
		from = E (box)->origin + mid;
		target = target + mid;
		glm::vec3 half = (E (box)->maxs - E (box)->mins) * 0.5f;
		F (OFS_RETURN) = qbi::min_ (half.y, half.z);
		clearance = qbi::max_ (1.0f, qbi::min_ (half.x, F (OFS_RETURN)));
	}
	if (G->time < E (G->self)->carry_teleported)
	{
		return qc::VR_Carry_FollowTeleported (game::self (), box, target - mid, mid, clearance);
	}
	bi::traceline (from, target, 1.0f, G->self);
	t0 = qc::VR_Prop_Kind (box);
	if (t0 != 0.0f)
	{
		F (OFS_RETURN) = qc::VR_Prop_HeldSmash (box, from, target);
	}
	if (t0 && F (OFS_RETURN))
	{
		// (no longer held: nothing to let go of)
		return 1.0f;
	}
	glm::vec3 dest = G->trace_endpos;
	if (G->trace_fraction < 1.0f)
	{
		dest = dest + (G->trace_plane_normal * clearance);
	}
	dest = dest - mid;
	target = target - mid;
	if (qbi::vlen (dest - target) > 32.0f)
	{
		game::dprint (qstr::carry_stuck_at, dest, qstr::the_hand_wants, target, qstr::nl);
		return 0.0f;
	}
	if (G->frametime > 0.0f)
	{
		box.set (&qfields::velocity, (dest - E (box)->origin) * (1.0f / G->frametime));
	}
	bi::setorigin (box, dest);
	return 1.0f;
}

// vr_carry.qc:2033
void VR_Carry_Dead (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Carry_Dead);
	int a = self->mainhand_held.ofs ();
	int b = self->offhand_held.ofs ();
	if ((a == G->world.ofs ()) && (b == G->world.ofs ()))
	{
		return;
	}
	bi::dprint (qstr::carry_dead_let_go_nl);
	qc::VR_Hand_Release (self, qk::cVR_MainHand, qstr::letgo);
	qc::VR_Hand_Release (self, qk::cVR_OffHand, qstr::letgo);
	if (a != G->world.ofs () && E (a)->carry_player == self)
	{
		qc::VR_Carry_Loose (Ent (a));
		Ent (a).set (&qfields::owner, G->world);
	}
	if (((b != G->world.ofs ()) && (b != a)) && E (b)->carry_player == self)
	{
		qc::VR_Carry_Loose (Ent (b));
		Ent (b).set (&qfields::owner, G->world);
	}
}

// vr_carry.qc:2060
void VR_Carry_KeepAlive (Ent box)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Carry_KeepAlive);
	if ((E (box)->think == game::Fn (fnum::SUB_Remove)) && (E (box)->nextthink < (G->time + 5.0f)))
	{
		QSETF (box, fld::nextthink, 108245, G->time + 5.0f);
	}
	if ((E (box)->think2 == game::Fn (fnum::SUB_Remove)) && (E (box)->nextthink2 < (G->time + 5.0f)))
	{
		box.set (&qfields::nextthink2, G->time + 5.0f);
	}
}

// vr_carry.qc:2077
void VR_Carry_TrySecondHand (Ent self, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Carry_TrySecondHand);
	float other = qk::cVR_MainHand;
	if (xHand == qk::cVR_MainHand)
	{
		other = qk::cVR_OffHand;
	}
	int box = qc::VR_Carry_Held (self, other).ofs ();
	if (((box == G->world.ofs ()) || (E (box)->carry_player != self) || QCPP_SEQ (E (box)->model, G->string_null)) ||
	    qc::VR_Carry_IsHolding (self, xHand))
	{
		return;
	}
	if (!qc::VR_Carry_GripPressed (self, xHand) || !qc::VR_Hand_Free (self, xHand, 0.0f) ||
	    !(((!(!(float)((int)self->vrbits0 & (int)qk::QVR_VRBITS0_MAINHAND_GRABBING))) * (other != 0.0f)) +
	      ((!(!(float)((int)self->vrbits0 & (int)qk::QVR_VRBITS0_OFFHAND_GRABBING))) * (other == 0.0f))))
	{
		return;
	}
	if (!QI (bi::carryreach (Ent (box),
	                         (self->handpos * float (xHand != qk::cVR_OffHand)) +
	                             (self->offhandpos * float (xHand == qk::cVR_OffHand)),
	                         xHand)))
	{
		bi::dprint (qstr::carry_the_other_hand_is_not);
		return;
	}
	if (!QI (bi::propvalue (Ent (box), qstr::two_hands)))
	{
		// one hand only (Held Object Offsets: Two Hands)
		return;
	}
	if (qc::VR_FlatThrow_WindsUp (self, Ent (box)) != 0.0f)
	{
		// (flat play's throw key winds it up in one hand: the other let go for it, vr_flatgrenade.qc)
		return;
	}
	bi::dprint (qstr::carry_both_hands_nl);
	qc::VR_Hand_Take (self, xHand, Ent (box));
	Ent (box).set (&qfields::carry_2h, 1.0f);
	// the grips are kept
	bi::carry2h (Ent (box), self, 1.0f);
	qc::VR_SoundVaried (self,
	                    (qk::CHAN_HAND * (xHand != qk::cVR_OffHand)) + (qk::CHAN_HAND2 * (xHand == qk::cVR_OffHand)),
	                    qstr::knight_sword2_wav,
	                    0.25f,
	                    qk::ATTN_NORM);
	qc::VR_Haptic_GrabProp (xHand);
}

// vr_carry.qc:2119
void VR_Carry_EndTwoHands (Ent self, Ent box)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Carry_EndTwoHands);
	box.set (&qfields::carry_2h, 0.0f);
	box.set (&qfields::carry_2h_end, G->time);
	qc::VR_Hand_Release (self, qk::cVR_OffHand, qstr::letgo);
}

// vr_carry.qc:2128
void VR_Carry_TwoHandFrame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Carry_TwoHandFrame);
	int box = E (G->self)->mainhand_held.ofs ();
	if ((box == G->world.ofs ()) || (box != E (G->self)->offhand_held.ofs ()))
	{
		if (qbi::cvar_hget (G->cvarh_vr_carry_two_hands) && (E (G->self)->health > 0.0f))
		{
			qc::VR_Carry_TrySecondHand (game::self (), qk::cVR_MainHand);
			qc::VR_Carry_TrySecondHand (game::self (), qk::cVR_OffHand);
		}
		return;
	}
	float t0 = E (box)->carry_player != G->self;
	if (QI (t0))
	{
		bi::isragdoll (Ent (box));
	}
	if (t0 && F (OFS_RETURN))
	{
		// (a ragdoll's limbs in both hands: each hand its own, VR_Ragdoll_HandFrame)
		return;
	}
	if (QCPP_SEQ (E (box)->model, G->string_null) || (E (box)->carry_player != G->self) ||
	    (E (G->self)->health <= 0.0f) || !qc::VR_Carry_On (Ent (box)))
	{
		bi::dprint (qstr::carry_lost_both_hands_nl);
		qc::VR_Hand_Release (G->self, qk::cVR_MainHand, qstr::letgo);
		qc::VR_Hand_Release (G->self, qk::cVR_OffHand, qstr::letgo);
		if (E (box)->carry_player == G->self)
		{
			qc::VR_Carry_Loose (Ent (box));
		}
		return;
	}
	qc::VR_Carry_KeepAlive (Ent (box));
	bi::portal_carry (Ent (box), G->self, qk::cVR_MainHand, 0.0f);
	Ent (box).set (&qfields::carry_2h, 1.0f);
	// float gripMain = VR_HandGrabUtil_IsHandGrabbing(self, cVR_MainHand);
	float t2 = !(!(float)((int)E (G->self)->vrbits0 & (int)qk::QVR_VRBITS0_MAINHAND_GRABBING));
	float gripMain = t2 + ((!(!(float)((int)E (G->self)->vrbits0 & (int)qk::QVR_VRBITS0_OFFHAND_GRABBING))) * 0.0f);
	// float gripOff = VR_HandGrabUtil_IsHandGrabbing(self, cVR_OffHand);
	float t6 = (float)((int)E (G->self)->vrbits0 & (int)qk::QVR_VRBITS0_OFFHAND_GRABBING);
	float gripOff = ((!(!(float)((int)E (G->self)->vrbits0 & (int)qk::QVR_VRBITS0_MAINHAND_GRABBING))) * 0.0f) +
	                float (!(!t6));
	if ((!gripMain) && !gripOff)
	{
		bi::dprint (qstr::carry_both_hands_let_go_nl);
		// the main hand's frame throws it
		qc::VR_Carry_EndTwoHands (game::self (), Ent (box));
		return;
	}
	float pulledOff = 0.0f;
	if ((G->time >= E (G->self)->carry_teleported) && !qc::VR_FlatPlay (G->self))
	{
		pulledOff = bi::carry2hoff (Ent (box), G->self);
	}
	if (pulledOff == 3.0f)
	{
		bi::dprint (qstr::carry_both_hands_pulled_off_it);
		qc::VR_Carry_EndTwoHands (game::self (), Ent (box));
		qc::VR_Hand_Release (G->self, qk::cVR_MainHand, qstr::letgo);
		// its velocity: the last frame's follow
		qc::VR_Carry_Loose (Ent (box));
		Ent (box).set (&qfields::owner, G->world);
		qc::VR_Haptic_SoftKnock (qk::cVR_MainHand);
		qc::VR_Haptic_SoftKnock (qk::cVR_OffHand);
		return;
	}
	if (pulledOff == 1.0f)
	{
		gripOff = 0.0f;
	}
	else if (pulledOff == 2.0f)
	{
		gripMain = 0.0f;
	}
	if ((!gripMain) || (!gripOff))
	{
		float letGo = qk::cVR_MainHand;
		float keep = qk::cVR_OffHand;
		if (gripMain != 0.0f)
		{
			letGo = qk::cVR_OffHand;
			keep = qk::cVR_MainHand;
		}
		bi::dprint (
		    Str (pulledOff != 0.0f ? qstr::carry_one_hand_pulled_off_it.id () : qstr::carry_one_hand_let_go_held.id ()));
		Ent (box).set (&qfields::carry_2h, 0.0f);
		Ent (box).set (&qfields::carry_2h_end, G->time);
		// (it strikes nothing while the other may yet throw it with both)
		game::self ().set (&qfields::vr_2h_letgo_hand, letGo + 1.0f);
		game::self ().set (&qfields::vr_2h_letgo_time, G->time);
		qc::VR_Hand_Release (G->self, letGo, qstr::letgo);
		bi::portal_carry (Ent (box), G->self, keep, 0.0f);
		glm::vec3 keptFrom = E (box)->origin;
		// onto its grip in that hand (pulled off: carry2hoff has done it)
		bi::carry2hkeep (Ent (box), G->self, keep);
		qc::VR_Carry_Regrip (game::self (), keep, Ent (box));
		if (qbi::cvar_hget (G->cvarh_developer) != 0.0f)
		{
			bi::dprint (bi::sprintf (qstr::carry_kept_by_hand_g_moved, keep, qbi::vlen (E (box)->origin - keptFrom)));
		}
		qc::VR_Haptic_SoftKnock (letGo);
		return;
	}
	// float trigger = VRGetFireButtonPressed(cVR_MainHand);
	float trigger = E (G->self)->button0 + (E (G->self)->button3 * 0.0f);
	float triggerHand = qk::cVR_MainHand;
	// if(!trigger && VRGetFireButtonPressed(cVR_OffHand))
	if (!trigger && (E (G->self)->button0 * 0.0f) + E (G->self)->button3)
	{
		trigger = 1.0f;
		triggerHand = qk::cVR_OffHand;
	}
	if (E (box)->vr_wearable != 0.0f)
	{
		// over the torso: a haptic hint
		qc::VR_Armor_HeldFrame (game::self (), qk::cVR_MainHand, Ent (box));
	}
	else
	{
		if (qc::VR_HandGrenade_Trigger (triggerHand,
		                                Ent (box),
		                                float (trigger && (trigger != 0.0f) && !E (box)->carry_trigger)) != 0.0f)
		{
		}
		else
		{
			if (((qbi::cvar_hget (G->cvarh_vr_carry_take) != 0.0f) && trigger) && !E (box)->carry_trigger)
			{
				Ent (box).set (&qfields::carry_trigger, trigger);
				qc::VR_Carry_Take (triggerHand, Ent (box));
				if (QCPP_SEQ (E (box)->model, G->string_null))
				{
					qc::VR_Hand_Release (G->self, qk::cVR_MainHand, qstr::letgo);
					qc::VR_Hand_Release (G->self, qk::cVR_OffHand, qstr::letgo);
					// taken
					return;
				}
			}
		}
	}
	Ent (box).set (&qfields::carry_trigger, trigger);
	glm::vec3 to = bi::carry2h (Ent (box), G->self, 0.0f);
	glm::vec3 wanted = to;
	to = bi::carrybody (Ent (box), G->self, to);
	// if(trace_allsolid || carry2h::pulledOff(...))
	float t5 = G->trace_allsolid != 0.0f;
	if (!QI (t5))
	{
		t5 = qvr::carry2h::pulledOff (PROG_TO_EDICT (box), PROG_TO_EDICT (G->self.ofs ()), wanted, to);
	}
	if (G->trace_allsolid || t5)
	{
		bi::dprint (bi::sprintf (qstr::carry_both_hands_place_kept_from,
		                         G->trace_allsolid != 0.0f ? qstr::in_solid.id () : qstr::the_body.id (),
		                         qbi::vlen (to - wanted)));
		qc::VR_Carry_EndTwoHands (game::self (), Ent (box));
		qc::VR_Carry_Release (qk::cVR_MainHand, Ent (box));
		return;
	}
	if (qbi::cvar_hget (G->cvarh_vr_carry_two_hands_solid) && (G->time >= E (G->self)->carry_teleported))
	{
		if (G->frametime > 0.0f)
		{
			Ent (box).set (&qfields::velocity, (to - E (box)->origin) * (1.0f / G->frametime));
		}
		bi::setorigin (Ent (box), to);
	}
	else
	{
		if (!QI (qc::VR_Carry_Follow (Ent (box), to)))
		{
			bi::dprint (bi::sprintf (qstr::carry_held_in_both_hands_stuck,
			                         G->trace_ent ? E (G->trace_ent)->classname.id () : qstr::the_level.id ()));
			qc::VR_Carry_EndTwoHands (game::self (), Ent (box));
			// stuck behind something
			qc::VR_Carry_Release (qk::cVR_MainHand, Ent (box));
			return;
		}
		// a crate or barrel swung down from over the head onto something breaks (vr_crates.qc)
	}
	qc::VR_Crate_SlamFrame (Ent (box));
}

// vr_carry.qc:2292
float VR_Carry_GripPressed (Ent xPlayer, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Carry_GripPressed);
	if (!QI (((!(!(float)((int)E (xPlayer)->vrbits0 & (int)qk::QVR_VRBITS0_MAINHAND_GRABBING))) * (xHand != qk::cVR_OffHand)) +
	         ((!(!(float)((int)E (xPlayer)->vrbits0 & (int)qk::QVR_VRBITS0_OFFHAND_GRABBING))) * (xHand == qk::cVR_OffHand))))
	{
		return 0.0f;
	}
	if (!QI (((!(!(float)((int)E (xPlayer)->vrbits0 & (int)qk::QVR_VRBITS0_MAINHAND_PREVGRABBING))) *
	          (xHand != qk::cVR_OffHand)) +
	         ((!(!(float)((int)E (xPlayer)->vrbits0 & (int)qk::QVR_VRBITS0_OFFHAND_PREVGRABBING))) *
	          (xHand == qk::cVR_OffHand))))
	{
		// pressed this frame (the press's time is recorded after the touches)
		return 1.0f;
	}
	return (G->time - ((E (xPlayer)->mainhand_lastgrabtime * (xHand != qk::cVR_OffHand)) +
	                   (E (xPlayer)->offhand_lastgrabtime * (xHand == qk::cVR_OffHand)))) <= qk::VR_CARRY_GRIP_WINDOW;
}

// vr_carry.qc:2309
void VR_Ragdoll_Handtouch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Ragdoll_Handtouch);
	int t0 = QI (QCPP_SNE (E (G->other)->classname, qstr::player));
	if (!t0)
	{
		F (OFS_RETURN) = qc::VRIsTouchingHandFake (G->other);
	}
	if (QF (t0) || F (OFS_RETURN) || !bi::isragdoll (G->self))
	{
		return;
	}
	float hand = qc::VRGetTouchingHand (G->other);
	if (qc::VR_WP_HandOnPack (G->self, G->other, hand) != 0.0f)
	{
		// (a dead one's worn backpack: the pack's own touch takes it, vr_wornpack.qc)
		return;
	}
	if (!qc::VR_Carry_GripPressed (G->other, hand) || !qc::VR_Hand_Free (G->other, hand, 0.0f))
	{
		return;
	}
	if ((E (G->self)->vr_ag_tug_pl == G->other) && ((E (G->self)->vr_ag_tug_hand == hand) || E (G->self)->vr_ag_tug_two))
	{
		// (the hand tugs at its weapon already: the grip's later frames take no limb)
		return;
	}
	float took = bi::ragdollgrab (G->self, G->other, hand);
	if (took == 2.0f)
	{
		qc::VR_AG_RagWeaponGrab (G->self, G->other, hand);
		return;
	}
	if (took != 0.0f)
	{
		qc::VR_Hand_Take (G->other, hand, G->self);
		bi::dprint (qstr::ragdoll_a_limb_taken_by_hand);
		bi::dprint (bi::ftos (hand));
		bi::dprint (qstr::nl);
		const SelfScope selfScope (G->other);
		qc::VR_Haptic_RagdollTouch (hand);
	}
}

// vr_carry.qc:2364
void VR_Ragdoll_LetGo (Ent self, float xHand, Ent xBox)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Ragdoll_LetGo);
	float other = (0.0f * (xHand != qk::cVR_OffHand)) + (xHand == qk::cVR_OffHand);
	float twoHanded = 0.0f;
	if (qc::VR_Carry_Held (self, other) == xBox)
	{
		self.set (&qfields::vr_2h_letgo_hand, xHand + 1.0f);
		self.set (&qfields::vr_2h_letgo_time, G->time);
	}
	else
	{
		int t3 = QI (other + 1.0f);
		if ((self->vr_2h_letgo_hand == QF (t3)) && (E (xBox)->vr_rag_letgo == self) &&
		    (E (xBox)->vr_rag_letgo_hand == (other + 1.0f)) && qc::VR_Throw_2hRecent (E (xBox)->vr_rag_letgo_time))
		{
			// the other let go of it a moment ago: thrown with both
			twoHanded = 1.0f;
		}
	}
	xBox.set (&qfields::vr_rag_letgo, self);
	xBox.set (&qfields::vr_rag_letgo_hand, xHand + 1.0f);
	xBox.set (&qfields::vr_rag_letgo_time, G->time);
	float t4 = qbi::vlen ((self->handthrowvel * float (xHand != qk::cVR_OffHand)) +
	                      (self->offhandthrowvel * float (xHand == qk::cVR_OffHand)));
	bi::dprint (bi::sprintf (qstr::ragdoll_limb_let_go_of_by,
	                         xHand,
	                         t4,
	                         twoHanded != 0.0f ? qstr::a_two_handed_throw.id () : qstr::empty.id ()));
	if (twoHanded != 0.0f)
	{
		qc::VR_Throw_TwoHanded (self, xBox);
	}
}

// vr_carry.qc:2391
float VR_Ragdoll_HandSpares (Ent e, Ent p, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Ragdoll_HandSpares);
	if ((qc::VR_Carry_Held (p, xHand) == e) && (e != G->world))
	{
		return 1.0f;
	}
	return (E (e)->vr_rag_letgo == p) && (E (e)->vr_rag_letgo_hand == (xHand + 1.0f)) &&
	       (G->time < (E (e)->vr_rag_letgo_time + qk::VR_RAGDOLL_LETGO_SPARE));
}

// vr_carry.qc:2403
float VR_Ragdoll_HandFrame (Ent self, float xHand, Ent xBox)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Ragdoll_HandFrame);
	if (E (xBox)->carry_player == self)
	{
		return 0.0f;
	}
	if ((bi::ragdollheld (self, xHand) != 1.0f) || (self->health <= 0.0f))
	{
		if (bi::isragdoll (xBox) || (bi::ragdollheld (self, xHand) == 0.0f))
		{
			bi::dprint (qstr::ragdoll_limb_lost_nl);
		}
		bi::ragdollrelease (self, xHand, glm::vec3 (0.0f, 0.0f, 0.0f));
		qc::VR_Hand_Release (self, xHand, qstr::letgo);
		return 1.0f;
	}
	if (!QI (((!(!(float)((int)self->vrbits0 & (int)qk::QVR_VRBITS0_MAINHAND_GRABBING))) * (xHand != qk::cVR_OffHand)) +
	         ((!(!(float)((int)self->vrbits0 & (int)qk::QVR_VRBITS0_OFFHAND_GRABBING))) * (xHand == qk::cVR_OffHand))))
	{
		qc::VR_Hand_Release (self, xHand, qstr::letgo);
		glm::vec3 v3 = (self->handthrowvel * float (xHand != qk::cVR_OffHand)) +
		               (self->offhandthrowvel * float (xHand == qk::cVR_OffHand));
		glm::vec3 v4 = v3 * qc::VRMetersToUnits ();
		bi::ragdollrelease (self, xHand, v4);
		qc::VR_Ragdoll_LetGo (self, xHand, xBox);
	}
	return 1.0f;
}

// vr_carry.qc:2429
void VR_Carry_Handtouch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Carry_Handtouch);
	if ((!qc::VR_Carry_On (G->self) || QCPP_SNE (E (G->other)->classname, qstr::player)) ||
	    qc::VRIsTouchingHandFake (G->other))
	{
		// the old way: touching takes it
		QCALLD (E (G->self)->carry_use);
		return;
	}
	// if(!VR_Grab_CanTake(other, self, VR_GRAB_HAND)) (sysitems2: carried by anyone, or gone; the one set of grab rules)
	if (qc::VR_Grab_CanTake (G->other, G->self, VR_GRAB_HAND) == 0.0f)
	{
		return;
	}
	float hand = qc::VRGetTouchingHand (G->other);
	if (!G->forcegrabCatching && qc::VR_Grenade_HandTouch (G->other, hand))
	{
		return;
	}
	if (qc::VR_Run_RefusesEnt (G->self) != 0.0f)
	{
		qc::VR_Carry_Nudge (G->other, hand, G->self);
		return;
	}
	float t0 = G->forcegrabCatching != 0.0f;
	if (!QI (t0))
	{
		t0 = qc::VR_Carry_GripPressed (G->other, hand);
		if (!(t0 != 0.0f))
		{
			F (OFS_RETURN) = qc::VR_Carry_FloatGraceGrip (G->other, hand, G->self);
		}
		t0 = (t0 || F (OFS_RETURN)) && !qc::VR_FlatThrow_Guides (G->other, hand);
	}
	if ((G->forcegrabCatching || t0) && qc::VR_Hand_Free (G->other, hand, 0.0f))
	{
		// sysauditB: a stuck thing (a loose bayonet thrown or stabbed in) gripped as a stuck weapon is (wpnthrow_handtouch_ent_hand):
		// in a body or a crate the hand holds it stuck (VR_Embed_Grip: out by its pull, into the hand carried, VR_Embed_Free);
		// else (the level) it comes out as it is taken. It was taken stuck, the engine still pinning it where it went in.
		if (qc::VR_AxeStick_IsStuck (G->self) != 0.0f)
		{
			const Ent stuckThing = G->self;
			if (!G->forcegrabCatching && qc::VR_Embed_Grip (stuckThing, G->other, hand) != 0.0f)
			{
				G->self = stuckThing;
				return;
			}
			G->self = stuckThing;
			qc::VR_AxeStick_TakeOut (stuckThing, Str::engine ("taken in a hand"));
		}
		qc::VR_Carry_Start (G->other, hand, G->self);
		return;
	}
	if (E (G->self)->vr_rigid == 2.0f && qbi::cvar_hget (G->cvarh_vr_box3d_hand_push))
	{
		return;
	}
	qc::VR_Carry_Nudge (G->other, hand, G->self);
}

// vr_carry.qc:2474
void VR_Carry_Weapontouch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Carry_Weapontouch);
	if (!qc::VR_Carry_On (G->self) || QCPP_SNE (E (G->other)->classname, qstr::player))
	{
		return;
	}
	if (qc::VR_Grenade_InFlight (G->self) != 0.0f)
	{
		// (a live grenade in flight: batted by a swing fast enough, VR_Deflect, not nudged)
		return;
	}
	float t90 = qc::VRGetTouchingHand (G->other);
	qc::VR_Carry_Nudge (G->other, t90, G->self);
}

// vr_carry.qc:2497
void VR_Gib_Touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Gib_Touch);
	if (E (G->other)->vr_gib && (E (G->self)->throwhit != qk::QVR_THROWHIT_NEVER_HIT))
	{
		return;
	}
	float speed = qbi::vlen (E (G->self)->velocity);
	float fast = speed > 220.0f;
	if (fast && (E (G->other)->solid == qk::SOLID_BSP))
	{
		if (!QI (E (G->self)->vr_rigid))
		{
			// a squish (a small gib's smaller)
			qc::VR_Gib_Squish (G->self, 0.699999988f);
		}
		if (!qbi::cvar_hget (G->cvarh_vr_gib_blood) || (G->other != G->world))
		{
			bi::particle2 (E (G->self)->origin, E (G->self)->velocity * -0.100000001f, qk::QVR_PARTICLE_PRESET_BLOOD, 12.0f);
		}
	}
	if (!E (G->self)->vr_rigid && E (G->other)->solid == qk::SOLID_BSP)
	{
		game::self ().set (&qfields::vr_rigid, 1.0f);
		// half its tumble, in radians
		QSETV (OFS_RETURN, qc::VRThrowSpinCapped (E (G->self)->avelocity * 0.00870000012f));
		QSETV3 (G->self, fld::vr_spin, 109152, QV (OFS_RETURN));
		game::self ().set (&qfields::avelocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	}
	float thrown = E (G->self)->throwhit == qk::QVR_THROWHIT_NEVER_HIT;
	glm::vec3 dir = E (G->self)->velocity;
	qc::forcegrabbable_touch ();
	float t0 = (thrown != 0.0f) && (E (G->self)->throwhit != qk::QVR_THROWHIT_NEVER_HIT);
	float t1 = E (G->other)->takedamage;
	if ((thrown && t0) && t1 && (speed >= qbi::cvar_hget (G->cvarh_vr_gib_splat_speed)) &&
	    qc::VR_Gib_IsDestroyable (G->self))
	{
		game::dprint (qstr::gib_struck, E (G->other)->classname, qstr::at, speed, qstr::nl);
		qc::VR_Gib_Impact (G->self,
		                   speed / qbi::max_ (1.0f, qbi::cvar_hget (G->cvarh_vr_gib_splat_speed)),
		                   dir,
		                   qstr::thrown_into_a_monster);
	}
}

// vr_carry.qc:2549
void VR_Gib_FadeAnew (Ent xGib)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Gib_FadeAnew);
	xGib.set (&qfields::nextthink, (G->time + 30.0f) + (qbi::random () * 15.0f));
}

// vr_carry.qc:2554
void VR_MakeGibGrabbable (Ent xGib)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_MakeGibGrabbable);
	if (!qbi::cvar_hget (G->cvarh_vr_grab_gibs) || QCPP_SEQ (E (xGib)->model, G->string_null))
	{
		return;
	}
	glm::vec3 v0 = bi::modelbounds (xGib, 0.0f);
	bi::setsize (xGib, v0, bi::modelbounds (xGib, 1.0f));
	xGib.set (&qfields::solid, qk::SOLID_NOT_BUT_TOUCHABLE);
	xGib.set (&qfields::touch, game::Fn (fnum::VR_Gib_Touch));
	// nothing to take: VR_Carry_Setup keeps it as carry_use
	xGib.set (&qfields::handtouch, game::Fn (fnum::SUB_Null));
	if ((float)((int)E (xGib)->flags & (int)qk::FL_MONSTER) != 0.0f)
	{
		// (what it drops after: still a monster's, .vr_monster_drop)
		xGib.set (&qfields::vr_was_monster, 1.0f);
	}
	xGib.set (&qfields::flags,
	          (float)((int)(E (xGib)->flags - (float)((int)E (xGib)->flags & (int)qk::FL_MONSTER)) |
	                  (int)qk::FL_FORCEGRABBABLE));
	xGib.set (&qfields::vr_gib, 1.0f);
	// (harmless as a flung prop for vr_gib_spawn_harmless: VR_Prop_Flung)
	xGib.set (&qfields::vr_gib_made, G->time);
	xGib.set (&qfields::throwhit, qk::QVR_THROWHIT_HIT);
	xGib.set (&qfields::owner, G->world);
	qc::SetThrownWeaponDealDamage (xGib, 0.0f);
	qc::SetThrownWeaponDisappearOnHit (xGib, 0.0f);
	qc::VR_Carry_Setup (xGib);
	// Quake's bounce until it first lands (VR_Gib_Touch) or is picked up; then a rigid body
	xGib.set (&qfields::vr_rigid, 0.0f);
	if (E (xGib)->think == game::Fn (fnum::SUB_Remove))
	{
		qc::VR_Gib_FadeAnew (xGib);
	}
}

// vr_carry.qc:2610
float VR_Gib_IsDestroyable (Ent xGib)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Gib_IsDestroyable);
	return (E (xGib)->th_die == game::Fn (fnum::VR_Gib_Die)) && qbi::cvar_hget (G->cvarh_vr_gib_destroy);
}

// vr_carry.qc:2618
float VR_SmallGib_BlowBursts (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_SmallGib_BlowBursts);
	float t0 = qc::VR_SmallGib_BlowSpared (e);
	if (t0 != 0.0f)
	{
		F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_smallgibs_blow_burst);
	}
	return (t0 && F (OFS_RETURN)) && qbi::cvar_hget (G->cvarh_vr_smallgibs_destroy) && qc::VR_Gib_IsDestroyable (e) &&
	       (E (e)->carry_player == G->world);
}

// vr_carry.qc:2629
void VR_Gib_Hit (Ent xGib, Ent, float xSpeed, glm::vec3 xStriker, Str xHow)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Gib_Hit);
	qc::VR_Gib_HandImpact (xGib, xSpeed, xStriker, qc::VR_SmallGib_BlowBursts (xGib), xHow);
}

// vr_carry.qc:2635
void VR_Gib_MakeDestroyable (Ent xGib, float xHealthMult)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Gib_MakeDestroyable);
	if ((!E (xGib)->vr_gib || (float)((int)E (xGib)->flags & (int)qk::FL_CLIENT)) ||
	    !qbi::cvar_hget (G->cvarh_vr_gib_destroy))
	{
		return;
	}
	xGib.set (&qfields::vr_gib_healthmult, xHealthMult);
	xGib.set (&qfields::vr_gib_hp, qbi::max_ (1.0f, qbi::cvar_hget (G->cvarh_vr_gib_health) * xHealthMult));
	if (E (xGib)->health >= 0.0f)
	{
		// dead meat: a rocket's direct hit looks for some health (T_MissileTouch), a headbutt for more
		xGib.set (&qfields::health, -1.0f);
	}
	// a head's own death code (it is the monster) never runs again
	xGib.set (&qfields::th_die, game::Fn (fnum::VR_Gib_Die));
	xGib.set (&qfields::th_pain, game::Fn (fnum::SUB_NullPain));
	// until armed: VR_Gib_Think2
	xGib.set (&qfields::takedamage, qk::DAMAGE_NO);
	xGib.set (&qfields::vr_gib_armtime, G->time + 0.200000003f);
	xGib.set (&qfields::think2, game::Fn (fnum::VR_Gib_Think2));
	xGib.set (&qfields::nextthink2, E (xGib)->vr_gib_armtime);
}

// vr_carry.qc:2664
float VR_Gib_TurnedByThrower (Ent g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Gib_TurnedByThrower);
	int p = E (g_)->carry_letgo.ofs ();
	if (((p == G->world.ofs ()) || !(float)((int)E (p)->flags & (int)qk::FL_CLIENT)) ||
	    qbi::cvar_hget (G->cvarh_vr_gib_burst_on_thrower))
	{
		return 0.0f;
	}
	glm::vec3 m = glm::vec3 (12.0f, 12.0f, 12.0f);
	glm::vec3 o = E (g_)->origin;
	float at = (o.x >= (E (p)->absmin.x - m.x)) && (o.y >= (E (p)->absmin.y - m.y)) && (o.z >= (E (p)->absmin.z - m.z)) &&
	           (o.x <= (E (p)->absmax.x + m.x)) && (o.y <= (E (p)->absmax.y + m.y)) && (o.z <= (E (p)->absmax.z + m.z));
	// if(!at && vlen(o - VRGetEntHandPos(p, cVR_MainHand)) > 16 && vlen(o - VRGetEntHandPos(p, cVR_OffHand)) > 16)
	if ((!at && (qbi::vlen (o - ((E (p)->handpos * 1.0f) + (E (p)->offhandpos * 0.0f))) > 16.0f)) &&
	    qbi::vlen (o - ((E (p)->handpos * 0.0f) + (E (p)->offhandpos * 1.0f))) > 16.0f)
	{
		return 0.0f;
	}
	float ahead = (qbi::vlen (E (g_)->vr_gib_lastvel) * 0.0299999993f) + 12.0f;
	bi::traceline (o, o + (qbi::normalize (E (g_)->vr_gib_lastvel) * ahead), 1.0f, g_);
	return (G->trace_fraction >= 1.0f) && (!G->trace_startsolid);
}

// vr_carry.qc:2688
float VR_Gib_HardThrow (Ent g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Gib_HardThrow);
	float hard = qbi::cvar_hget (G->cvarh_vr_gib_splat_throw);
	return hard > 0.0f && E (g_)->vr_gib_handspeed >= hard && qc::VR_Gib_IsDestroyable (g_);
}

// vr_carry.qc:2712
float VR_Gib_BurstSpeed (Ent g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Gib_BurstSpeed);
	float mult = 1.0f;
	if (E (g_)->vr_sgib != 0.0f)
	{
		mult = qbi::cvar_hget (G->cvarh_vr_gib_burst_small);
	}
	else if (E (g_)->vr_gib_healthmult >= 1.5f)
	{
		mult = qbi::cvar_hget (G->cvarh_vr_gib_burst_head);
	}
	return qbi::max_ (0.100000001f, qbi::cvar_hget (G->cvarh_vr_gib_burst_speed) * qbi::max_ (0.00999999978f, mult));
}

// vr_carry.qc:2729
float VR_Gib_Impact (Ent g_, float xIntensity, glm::vec3 xDir, Str xHow)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Gib_Impact);
	int ternary, ternary_77509;
	if (!E (g_)->vr_gib || !qc::VR_Gib_IsDestroyable (g_))
	{
		return 0.0f;
	}
	float full = qbi::max_ (1.0f, qbi::cvar_hget (G->cvarh_vr_gib_health) * E (g_)->vr_gib_healthmult);
	float wear = 0.0f;
	if (xIntensity >= 1.0f)
	{
		wear = qbi::max_ (full, E (g_)->vr_gib_hp);
	}
	else if (xIntensity >= 0.5f)
	{
		wear = full * ((xIntensity * 2.0f) - 1.0f);
	}
	QSETF (g_, fld::vr_gib_hp, 109504, E (g_)->vr_gib_hp - wear);
	float burst = (wear > 0.0f) && (E (g_)->vr_gib_hp <= 0.0f);
	if (burst != 0.0f)
	{
		ternary = qstr::burst.id ();
	}
	else
	{
		if (wear > 0.0f)
		{
			float t0 = bi::sprintf (qstr::worn_1f_left, E (g_)->vr_gib_hp).bits ();
			ternary_77509 = QI (t0);
		}
		else
		{
			ternary_77509 = qstr::unhurt.id ();
		}
		ternary = ternary_77509;
	}
	bi::dprint (bi::sprintf (qstr::gib_impact_s_at_2f_of, xHow, xIntensity, ternary));
	if (burst != 0.0f)
	{
		if (E (g_)->carry_player != G->world)
		{
			qc::VR_Gib_KnockOut (E (g_)->carry_player, g_);
		}
		qc::VR_Gib_Burst (g_, xDir);
	}
	return burst;
}

// vr_carry.qc:2796
float VR_Prop_Kind (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Prop_Kind);
	if (E (e)->vr_gib != 0.0f)
	{
		if (qc::VR_Gib_IsDestroyable (e) != 0.0f)
		{
			return qk::VR_PROPK_GIB;
		}
		return qk::VR_PROPK_NONE;
	}
	// if(!e.takedamage || e.health <= 0 || (e.flags & (FL_MONSTER | FL_CLIENT)) || e.vr_corpse)
	if ((!E (e)->takedamage || (E (e)->health <= 0.0f)) || (float)((int)E (e)->flags & (int)40.0f) || E (e)->vr_corpse)
	{
		return qk::VR_PROPK_NONE;
	}
	if (E (e)->vr_cratekind == 3.0f)
	{
		return qk::VR_PROPK_PIECE;
	}
	if (E (e)->vr_cratekind == 1.0f || E (e)->vr_cratekind == 2.0f)
	{
		return qk::VR_PROPK_WOOD;
	}
	// (or Arcane Dimensions' explosive box, ad_misc_explobox*: its explobox class)
	if (E (e)->th_die == game::Fn (fnum::barrel_explode) || QCPP_SEQ (E (e)->classname, qstr::func_explode) ||
	    (6650.0f != 0.0f && E (e)->ad_classtype == 6650.0f))
	{
		return qk::VR_PROPK_EXPLOSIVE;
	}
	if (QCPP_SEQ (E (e)->classname, qstr::breakablewallwithrubble))
	{
		return qk::VR_PROPK_STONE;
	}
	return qc::AD_BreakKind (e);
}

// vr_carry.qc:2825
Str VR_Prop_KindName (float xKind)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Prop_KindName);
	int ternary;
	if (xKind == qk::VR_PROPK_GIB)
	{
		return qstr::gib;
	}
	if (xKind == qk::VR_PROPK_PIECE)
	{
		return qstr::piece;
	}
	if (xKind == qk::VR_PROPK_WOOD)
	{
		return qstr::wood;
	}
	if (xKind == qk::VR_PROPK_GLASS)
	{
		return qstr::glass;
	}
	if (xKind == qk::VR_PROPK_STONE)
	{
		return qstr::stone;
	}
	if (xKind == qk::VR_PROPK_METAL)
	{
		return qstr::metal;
	}
	if (xKind == qk::VR_PROPK_EXPLOSIVE)
	{
		ternary = qstr::explosive.id ();
		return Str (ternary);
	}
	ternary = qstr::none.id ();
	return Str (ternary);
}

// vr_carry.qc:2855
float VR_Prop_Full (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Prop_Full);
	if (E (e)->max_health > 0.0f)
	{
		return E (e)->max_health;
	}
	if (E (e)->vr_prop_full <= 0.0f)
	{
		e.set (&qfields::vr_prop_full, qbi::max_ (1.0f, E (e)->health));
	}
	return E (e)->vr_prop_full;
}

// vr_carry.qc:2869
float VR_Prop_BreakSpeed (Ent e, float xKind)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Prop_BreakSpeed);
	if (xKind == qk::VR_PROPK_GIB)
	{
		return qc::VR_Gib_BurstSpeed (e);
	}
	if (xKind == qk::VR_PROPK_PIECE)
	{
		return qbi::max_ (0.100000001f, qbi::cvar_hget (G->cvarh_vr_prop_break_piece));
	}
	float mult = qbi::cvar_hget (G->cvarh_vr_prop_break_wood);
	if (xKind == qk::VR_PROPK_GLASS)
	{
		mult = qbi::cvar_hget (G->cvarh_vr_prop_break_glass);
	}
	else if (xKind == qk::VR_PROPK_STONE)
	{
		mult = qbi::cvar_hget (G->cvarh_vr_prop_break_stone);
	}
	else if (xKind == qk::VR_PROPK_METAL)
	{
		mult = qbi::cvar_hget (G->cvarh_vr_prop_break_metal);
	}
	else if (xKind == qk::VR_PROPK_EXPLOSIVE)
	{
		mult = qbi::cvar_hget (G->cvarh_vr_prop_break_explosive);
	}
	float scale = qbi::min_ (2.5f, qbi::max_ (0.5f, qbi::sqrt (qc::VR_Prop_Full (e) / qk::VR_PROP_BREAK_HEALTH)));
	return qbi::max_ (0.100000001f,
	                  (qbi::cvar_hget (G->cvarh_vr_prop_break_speed) * qbi::max_ (0.00999999978f, mult)) * scale);
}

// vr_carry.qc:2902
float VR_Prop_HandWearFrom (float xKind)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Prop_HandWearFrom);
	if ((xKind == qk::VR_PROPK_PIECE) || (xKind == qk::VR_PROPK_GIB))
	{
		return 0.5f;
	}
	return qbi::min_ (0.949999988f, qbi::max_ (0.0500000007f, qbi::cvar_hget (G->cvarh_vr_prop_blow_wear)));
}

// vr_carry.qc:2914
float VR_Prop_WearFrom (Ent e, float xKind, float xIntensity, float xFrom, Str xHow)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Prop_WearFrom);
	float full = qc::VR_Prop_Full (e);
	float wear = 0.0f;
	if (xIntensity >= 1.0f)
	{
		wear = qbi::max_ (full, E (e)->health);
	}
	else if (xIntensity >= xFrom)
	{
		wear = (full * (xIntensity - xFrom)) / (1.0f - xFrom);
	}
	float t0 = qc::VR_Prop_KindName (xKind).bits ();
	float t1 = qc::VR_Prop_BreakSpeed (e, xKind);
	int ternary = wear <= 0.0f
	                  ? qstr::unhurt.id ()
	                  : (wear >= E (e)->health
	                         ? qstr::broken.id ()
	                         : bi::sprintf (qstr::damaged_by_1f_1f_of_0f, wear, E (e)->health - wear, full).id ());
	bi::dprint (bi::sprintf (qstr::prop_s_s_impact_s_at, E (e)->classname.bits (), t0, xHow, xIntensity, t1, ternary));
	return wear;
}

// vr_carry.qc:2933
float VR_Prop_Wear (Ent e, float xKind, float xIntensity, Str xHow)
{
	const FnFrame frame (fnum::VR_Prop_Wear);
	return qc::VR_Prop_WearFrom (e, xKind, xIntensity, 0.5f, xHow);
}

// vr_carry.qc:2940
float VR_Prop_Impact (Ent e, float xIntensity, glm::vec3 xDir, Str xHow, Ent xBy)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Prop_Impact);
	float kind = qc::VR_Prop_Kind (e);
	if (kind == qk::VR_PROPK_GIB)
	{
		return qc::VR_Gib_Impact (e, xIntensity, xDir, xHow);
	}
	if (kind == qk::VR_PROPK_NONE)
	{
		return 0.0f;
	}
	float wear = qc::VR_Prop_WearFrom (e,
	                                   kind,
	                                   xIntensity,
	                                   G->vr_prop_held_hit != 0.0f ? qc::VR_Prop_HandWearFrom (kind) : 0.5f,
	                                   xHow);
	if (wear <= 0.0f)
	{
		return 0.0f;
	}
	qc::T_Damage (e, xBy, xBy, wear);
	return (E (e)->takedamage == qk::DAMAGE_NO) || (E (e)->health <= 0.0f) ||
	       (kind == qk::VR_PROPK_PIECE && E (e)->vr_cratekind != 3.0f);
}

// vr_carry.qc:2970
float VR_Prop_BlowDamage (Ent self, Ent targ, float xDamage, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Prop_BlowDamage);
	float kind = qc::VR_Prop_Kind (targ);
	if (((kind == qk::VR_PROPK_NONE) || (kind == qk::VR_PROPK_GIB) ||
	     !(!(!(float)((int)self->vrbits0 & (int)qk::QVR_VRBITS0_HANDSTRACKED)))) ||
	    !self->ishuman)
	{
		return -1.0f;
	}
	if (G->time < (E (targ)->vr_gib_hittime + qk::VR_GIB_HIT_GAP))
	{
		return 0.0f;
	}
	targ.set (&qfields::vr_gib_hittime, G->time);
	float t0 = qbi::cvar_hget (G->cvarh_vr_dmg_fist);
	t0 = t0 * qc::VR_Blow_Strength (self, xHand);
	t0 = t0 * qc::VR_Blow_Counter (self, xHand);
	t0 = t0 * qc::VR_Blow_Exhaust (self, xHand);
	t0 = t0 * qbi::cvar_hget (G->cvarh_vr_melee_dmg_multiplier);
	float punch = t0 * qc::VRMeleeDmgQuadMult (self);
	float heft = punch > 0.0f ? qbi::sqrt (qbi::min_ (4.0f, qbi::max_ (0.25f, xDamage / punch))) : 1.0f;
	float speed = E (qc::VR_Blow (self, xHand))->mh_speed;
	t0 = speed * qc::VR_Blow_Exhaust (self, xHand);
	t0 = t0 * heft;
	float intensity = t0 / qc::VR_Prop_BreakSpeed (targ, kind);
	F (OFS_RETURN) = qc::VR_Prop_HandWearFrom (kind);
	float t4 = F (OFS_RETURN);
	bi::sprintf (qstr::the_s_hand_s_blow_at, xHand == qk::cVR_MainHand ? qstr::main.id () : qstr::off.id (), speed, heft);
	return qc::VR_Prop_WearFrom (targ, kind, intensity, t4, Str (QI (F (OFS_RETURN))));
}

// vr_carry.qc:3000
float VR_Prop_HeldSmash (Ent box, glm::vec3 xFrom, glm::vec3 xTo)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Prop_HeldSmash);
	float kind = qc::VR_Prop_Kind (box);
	if ((kind == qk::VR_PROPK_NONE) || (E (box)->carry_player != G->self) ||
	    qveq (E (box)->velocity, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		return 0.0f;
	}
	glm::vec3 n = glm::vec3 (0.0f, 0.0f, 0.0f);
	glm::vec3 otherVel = glm::vec3 (0.0f, 0.0f, 0.0f);
	int what = qstr::the_level.id ();
	float retrace = 0.0f;
	glm::vec3 to = xTo;
	if ((kind != qk::VR_PROPK_GIB) && ((G->trace_fraction >= 1.0f) || G->trace_startsolid) && qvne (xTo, xFrom))
	{
		glm::vec3 half = (E (box)->maxs - E (box)->mins) * 0.5f;
		QSETV (OFS_RETURN, qbi::normalize (xTo - xFrom));
		glm::vec3 v0 = QV (OFS_RETURN);
		F (OFS_RETURN) = qbi::min_ (half.y, half.z);
		to = xTo + (v0 * qbi::max_ (1.0f, qbi::min_ (half.x, F (OFS_RETURN))));
		bi::traceline (xFrom, to, 1.0f, G->self);
		retrace = 1.0f;
	}
	if ((G->trace_fraction < 1.0f) && (!G->trace_startsolid))
	{
		n = G->trace_plane_normal;
		// (a door, a lift)
		otherVel = E (G->trace_ent)->velocity;
		// (held, it is not solid: the line passes it)
	}
	else
	{
		bi::traceline (xFrom, to, 0.0f, G->self);
		retrace = 1.0f;
		int e = G->trace_ent.ofs ();
		if ((G->trace_fraction < 1.0f) && (!G->trace_startsolid) && (e != G->world.ofs ()) && (e != box.ofs ()) &&
		    ((E (e)->solid == qk::SOLID_BBOX) || (E (e)->solid == qk::SOLID_SLIDEBOX) || (E (e)->solid == qk::SOLID_BSP)))
		{
			n = G->trace_plane_normal;
			otherVel = E (e)->velocity;
			what = E (e)->classname.id ();
		}
	}
	float burst = 0.0f;
	if (qvne (n, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		float hand = E (G->self)->mainhand_held == box ? qk::cVR_MainHand : qk::cVR_OffHand;
		float t0 = 0.0f - qdot (E (box)->velocity - otherVel, n);
		int t1 = QI (1.0f / qc::VRMetersToUnits ());
		float into = qbi::min_ (t0 * QF (t1),
		                        0.0f - qdot ((E (G->self)->handvel * float (hand != qk::cVR_OffHand)) +
		                                         (E (G->self)->offhandvel * float (hand == qk::cVR_OffHand)),
		                                     n));
		float intensity = into / qc::VR_Prop_BreakSpeed (box, kind);
		if (intensity >= qc::VR_Prop_HandWearFrom (kind))
		{
			G->vr_prop_held_hit = 1.0f;
			bi::sprintf (qstr::held_smashed_into_s_at_2f, what, into);
			burst = qc::VR_Prop_Impact (box, intensity, E (box)->velocity, Str (QI (F (OFS_RETURN))), G->self);
			G->vr_prop_held_hit = 0.0f;
		}
	}
	if (retrace && (!burst))
	{
		bi::traceline (xFrom, xTo, 1.0f, G->self);
	}
	return burst;
}

// vr_carry.qc:3063
float VR_Gib_HandImpact (Ent g_, float xSpeed, glm::vec3 xStriker, float xStill, Str xHow)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Gib_HandImpact);
	if (G->time < (E (g_)->vr_gib_hittime + qk::VR_GIB_HIT_GAP))
	{
		return 0.0f;
	}
	g_.set (&qfields::vr_gib_hittime, G->time);
	glm::vec3 rel = xStriker - E (g_)->velocity;
	glm::vec3 dir = qbi::normalize (rel);
	float t0 = xSpeed / qc::VR_Gib_BurstSpeed (g_);
	if (qc::VR_Gib_Impact (g_, t0, dir, xHow) || xStill || !E (g_)->vr_gib)
	{
		return 1.0f;
	}
	float into = qdot (rel, dir);
	if (into > 0.0f)
	{
		glm::vec3 v = E (g_)->velocity +
		              (dir * (into * (1.0f + qbi::max_ (0.0f, qbi::min_ (1.0f, qbi::cvar_hget (G->cvarh_vr_gib_bounce))))));
		float cap = 15.0f * qc::VRMetersToUnits ();
		if (qbi::vlen (v) > cap)
		{
			v = qbi::normalize (v) * cap;
		}
		bi::dprint (bi::sprintf (qstr::gib_bounced_off_the_hit_v, E (g_)->velocity, v));
		g_.set (&qfields::velocity, v);
		g_.set (&qfields::flags, E (g_)->flags - (float)((int)E (g_)->flags & (int)qk::FL_ONGROUND));
	}
	return 1.0f;
}

// vr_carry.qc:3095
void VR_Gib_Think2 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Gib_Think2);
	float destroyable = qc::VR_Gib_IsDestroyable (self);
	float hardThrow = qc::VR_Gib_HardThrow (self);
	if (!QI (destroyable))
	{
		self.set (&qfields::takedamage, qk::DAMAGE_NO);
		if (qbi::cvar_hget (G->cvarh_vr_gore_stick_thrown) <= 0.0f)
		{
			self.set (&qfields::vr_gib_flight, 0.0f);
			return;
		}
	}
	float next = 0.0f;
	if (destroyable && !self->takedamage)
	{
		if ((G->time >= self->vr_gib_armtime) && (self->carry_player == G->world))
		{
			// not DAMAGE_AIM: no autoaim at it
			self.set (&qfields::takedamage, qk::DAMAGE_YES);
			// picked up at once: armed once let go of
		}
		else
		{
			next = G->time + 0.100000001f;
		}
	}
	int t0 = QI (self->vr_gib_flight);
	int t1 = QI ((QF (t0) != 0.0f) && ((G->time >= self->vr_gib_flight) || (self->carry_player != G->world)));
	if (QF (t0) && QF (t1))
	{
		self.set (&qfields::vr_gib_flight, 0.0f);
	}
	if (self->vr_gib_flight != 0.0f)
	{
		float splat = qbi::cvar_hget (G->cvarh_vr_gib_splat_speed);
		glm::vec3 change = self->velocity - self->vr_gib_lastvel;
		float lastSpeed = qbi::vlen (self->vr_gib_lastvel);
		F (OFS_RETURN) = qbi::vlen (change);
		F (OFS_PARM0) = splat;
		F (OFS_PARM1) = lastSpeed * 0.5f;
		t0 = QI (F (OFS_RETURN));
		QCPP_BUILTIN (110195, 2, 57); // min
		if ((QF (t0) >= F (OFS_RETURN)) && qc::VR_Gib_TurnedByThrower (self))
		{
			bi::dprint (bi::sprintf (qstr::gib_turned_by_its_thrower_s, lastSpeed, G->time - self->vr_gib_releasetime));
			self.set (&qfields::vr_gib_lastvel, self->velocity);
			self.set (&qfields::nextthink2, G->time + 0.00999999978f);
			return;
		}
		t0 = QI (destroyable && (lastSpeed >= splat));
		if (t0)
		{
			t1 = QI (qbi::vlen (change) >= splat);
		}
		if (QF (t0) && QF (t1))
		{
			bi::dprint (bi::sprintf (qstr::gib_struck_the_world_at_1f,
			                         lastSpeed,
			                         QI (G->time - self->vr_gib_releasetime),
			                         qbi::vlen (self->origin - E (self->carry_letgo)->origin),
			                         self->velocity));
			qc::VR_Gib_Impact (self, qbi::vlen (change) / qbi::max_ (1.0f, splat), self->vr_gib_lastvel, qstr::thrown_into_the_world);
			return;
		}
		float stickSpeed = qbi::cvar_hget (G->cvarh_vr_gore_stick_speed);
		t0 = QI (lastSpeed >= stickSpeed);
		if (t0)
		{
			F (OFS_RETURN) = qbi::vlen (change);
			F (OFS_PARM0) = stickSpeed;
			F (OFS_PARM1) = lastSpeed * 0.25f;
			t1 = QI (F (OFS_RETURN));
			QCPP_BUILTIN (110265, 2, 58); // max
			t1 = QI (QF (t1) >= F (OFS_RETURN));
		}
		if (QF (t0) && QF (t1) && ((qbi::cvar_hget (G->cvarh_vr_gore_stick_thrown) > 0.0f) || hardThrow))
		{
			bi::traceline (self->origin, self->origin + (qbi::normalize (self->vr_gib_lastvel) * 40.0f), 1.0f, self);
			glm::vec3 across = self->vr_gib_lastvel;
			across.z = 0.0f;
			if ((((G->trace_fraction >= 1.0f) || G->trace_startsolid) || (G->trace_plane_normal.z > 0.699999988f)) &&
			    (qbi::vlen (across) > 1.0f))
			{
				bi::traceline (self->origin, self->origin + (qbi::normalize (across) * 24.0f), 1.0f, self);
			}
			float into = 0.0f - qdot (self->vr_gib_lastvel, G->trace_plane_normal);
			if ((G->trace_fraction < 1.0f) && (!G->trace_startsolid) && (into >= stickSpeed) &&
			    (qdot (change, G->trace_plane_normal) >= (into * 0.25f)))
			{
				if (hardThrow != 0.0f)
				{
					bi::dprint (bi::sprintf (qstr::gib_thrown_hard_the_hand_at,
					                         self->vr_gib_handspeed,
					                         lastSpeed,
					                         into,
					                         G->time - self->vr_gib_releasetime));
					t0 = QI (self->vr_gib_handspeed);
					t0 = QI (QF (t0) / qbi::max_ (0.100000001f, qbi::cvar_hget (G->cvarh_vr_gib_splat_throw)));
					qc::VR_Gib_Impact (self, QF (t0), self->vr_gib_lastvel, qstr::thrown_hard_into_the_world);
					return;
				}
				G->vr_gore_stick_thrown = qbi::min_ (1.0f, qbi::cvar_hget (G->cvarh_vr_gore_stick_thrown));
				float stuck = qc::VR_Gore_Stick (self, G->trace_endpos, G->trace_plane_normal, lastSpeed);
				G->vr_gore_stick_thrown = 0.0f;
				if (stuck != 0.0f)
				{
					self.set (&qfields::vr_gib_flight, 0.0f);
					// (VR_Gib_StuckThink2 has it now)
					return;
				}
			}
			float t91 = qbi::vlen (change);
			t0 = QI (G->time - self->vr_gib_releasetime);
			int t2 = QI (t91);
			bi::dprint (
			    bi::sprintf (qstr::gib_struck_the_world_at_1f_2,
			                 lastSpeed,
			                 t2,
			                 t0,
			                 G->trace_fraction >= 1.0f
			                     ? qstr::no_wall_ahead.id ()
			                     : bi::sprintf (qstr::a_surface_facing_2f_up_0f, G->trace_plane_normal.z, into).id ()));
		}
		self.set (&qfields::vr_gib_lastvel, self->velocity);
		// the next frame
		next = G->time + 0.00999999978f;
	}
	if (next != 0.0f)
	{
		self.set (&qfields::nextthink2, next);
	}
}

// vr_carry.qc:3203
void VR_Gib_Released (Ent xGib, float xSpeed, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Gib_Released);
	float stick = E (xGib)->vr_gib && (qbi::cvar_hget (G->cvarh_vr_gore_stick_thrown) > 0.0f) &&
	              (qbi::cvar_hget (G->cvarh_vr_gore) > 0.0f) && (qbi::cvar_hget (G->cvarh_vr_gore_stick) > 0.0f);
	float destroyable = qc::VR_Gib_IsDestroyable (xGib);
	if ((!destroyable) && (!stick))
	{
		return;
	}
	xGib.set (&qfields::vr_gib_releasetime, G->time);
	xGib.set (&qfields::vr_gib_releasehand, xHand);
	float watch = destroyable != 0.0f ? qbi::cvar_hget (G->cvarh_vr_gib_splat_speed) : 100000.0f;
	if (!(stick != 0.0f))
	{
		F (OFS_RETURN) = qc::VR_Gib_HardThrow (xGib);
	}
	if (stick || F (OFS_RETURN))
	{
		watch = qbi::min_ (watch, qbi::cvar_hget (G->cvarh_vr_gore_stick_speed));
	}
	if (xSpeed < qbi::max_ (1.0f, watch))
	{
		return;
	}
	game::dprint (qstr::gib_thrown_at, E (xGib)->velocity, qstr::nl);
	xGib.set (&qfields::vr_gib_flight, G->time + 3.0f);
	xGib.set (&qfields::vr_gib_lastvel, E (xGib)->velocity);
	xGib.set (&qfields::think2, game::Fn (fnum::VR_Gib_Think2));
	xGib.set (&qfields::nextthink2, G->time + 0.00999999978f);
}

// vr_carry.qc:3232
float VR_Gib_Damage (Ent targ, Ent inflictor, Ent, float damage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Gib_Damage);
	if (!QI (qbi::cvar_hget (G->cvarh_vr_gib_destroy)))
	{
		targ.set (&qfields::takedamage, qk::DAMAGE_NO);
		return 0.0f;
	}
	if ((E (targ)->carry_player != G->world) || (damage <= 0.0f))
	{
		return 0.0f;
	}
	glm::vec3 dir = glm::vec3 (0.0f, 0.0f, 0.0f);
	if ((inflictor != G->world) && (inflictor != targ))
	{
		dir = qbi::normalize (
		    ((E (targ)->absmin + E (targ)->absmax) * 0.5f) - ((E (inflictor)->absmin + E (inflictor)->absmax) * 0.5f));
	}
	targ.set (&qfields::vr_gib_hp, E (targ)->vr_gib_hp - damage);
	game::dprint (qstr::gib_hit_by,
	              E (inflictor)->classname,
	              qstr::for_,
	              damage,
	              qstr::comma_space,
	              qbi::max_ (0.0f, E (targ)->vr_gib_hp),
	              qstr::left_nl);
	if (E (targ)->vr_gib_hp <= 0.0f)
	{
		qc::VR_Gib_Burst (targ, dir);
		return 1.0f;
	}
	targ.set (&qfields::velocity,
	          (E (targ)->velocity + (dir * qbi::min_ (400.0f, damage * 12.0f))) +
	              (glm::vec3 (0.0f, 0.0f, 1.0f) * qbi::min_ (150.0f, damage * 4.0f)));
	targ.set (&qfields::flags, E (targ)->flags - (float)((int)E (targ)->flags & (int)qk::FL_ONGROUND));
	return 1.0f;
}

// vr_carry.qc:3265
void VR_Gib_Die (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Gib_Die);
	qc::VR_Gib_Burst (self, glm::vec3 (0.0f, 0.0f, 0.0f));
}

// A gib, a head or a small gib that touched a trigger_hurt (hurt_touch): gone at once in a quiet burst (its blood, no
// sound, no small gibs), the trigger left armed. fixes1206: a monster gibbed in a deadly pit left its gibs there, each
// hurt in turn (the trigger off a second after each) and burst with its sound and its small gibs, those again: the
// gib sound went on for a minute. True when it was one (hurt_touch then does nothing else).
bool VR_Gib_TriggerRemove (Ent xGib)
{
	QCPP_VM ();
	if (E (xGib)->th_die != game::Fn (fnum::VR_Gib_Die) && !QI (E (xGib)->vr_sgib))
	{
		return false;
	}
	gibBurstQuiet.get () = true;
	qc::VR_Gib_Burst (xGib, glm::vec3 (0.0f, 0.0f, 0.0f));
	gibBurstQuiet.get () = false;
	return true;
}

// vr_carry.qc:3273
void VR_Head_StopFlies (Ent xHead)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Head_StopFlies);
	if (E (xHead)->vr_flies != 0.0f)
	{
		xHead.set (&qfields::vr_flies, 0.0f);
		qc::sound (xHead, 6.0f, qstr::misc_null_wav, 1.0f, qk::ATTN_STATIC);
		game::dprint (qstr::head_flies_stopped_at, E (xHead)->origin, qstr::nl);
	}
}

// vr_carry.qc:3285
void VR_Head_RemoveSilenced (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Head_RemoveSilenced);
	qc::sound (self, 6.0f, qstr::misc_null_wav, 1.0f, qk::ATTN_STATIC);
	bi::remove (self);
}

// vr_carry.qc:3297
void VR_BloodMist (glm::vec3 org, glm::vec3 xDir, float size)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_BloodMist);
	glm::vec3 d, v0;
	float i = 0.0f;
	while (frame.turn () && (i < 3.0f))
	{
		d.x = qc::crandom () * 6.0f;
		d.y = qc::crandom () * 6.0f;
		d.z = qc::crandom () * 6.0f;
		bi::particle2 (org + d, d * 0.5f, qk::QVR_PARTICLE_PRESET_BLOOD, 12.0f * size);
		i = i + 1.0f;
	}
	i = 0.0f;
	while (frame.turn () && (i < 4.0f))
	{
		d.x = qc::crandom ();
		d.y = qc::crandom ();
		d.z = qc::crandom () * 0.699999988f;
		v0 = qbi::normalize (d) * 22.0f;
		bi::particle2 (org, v0, qk::QVR_PARTICLE_PRESET_BLOOD, 8.0f * size);
		i = i + 1.0f;
	}
	if (qvne (xDir, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		v0 = qbi::normalize (xDir) * 30.0f;
		bi::particle2 (org, v0, qk::QVR_PARTICLE_PRESET_BLOOD, 16.0f * size);
	}
}

// vr_carry.qc:3329
glm::vec3 VR_Gib_Middle (Ent g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Gib_Middle);
	// (the caller's kept)
	glm::vec3 f0 = G->v_forward;
	glm::vec3 r0 = G->v_right;
	glm::vec3 u0 = G->v_up;
	glm::vec3 a = E (g_)->angles;
	a.x = 0.0f - a.x;
	bi::makevectors (a);
	glm::vec3 mid = (E (g_)->mins + E (g_)->maxs) * 0.5f;
	glm::vec3 v0 = E (g_)->origin + (G->v_forward * mid.x);
	v0 = v0 - (G->v_right * mid.y);
	glm::vec3 at = v0 + (G->v_up * mid.z);
	G->v_forward = f0;
	G->v_right = r0;
	G->v_up = u0;
	return at;
}

// vr_carry.qc:3344
void VR_Gib_Burst (Ent xGib, glm::vec3 xDir)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Gib_Burst);
	if (E (xGib)->vr_skewer_p != G->world)
	{
		// (its think is the burst's from here)
		qc::VR_Skewer_Gone (xGib);
	}
	glm::vec3 org = qc::VR_Gib_Middle (xGib);
	bi::dprint (bi::sprintf (qstr::gib_burst_at_v_its_origin, org, E (xGib)->origin));
	G->vr_gib_burst_at = org;
	float size = qbi::max_ (1.0f, E (xGib)->vr_gib_healthmult);
	if (E (xGib)->vr_sgib != 0.0f)
	{
		// a small gib (vr_smallgibs_destroy): a puff
		size = 0.349999994f;
		if (E (xGib)->vr_sgib_id != 0.0f)
		{
			G->vr_sgib_live = qbi::max_ (0.0f, G->vr_sgib_live - 1.0f);
		}
		xGib.set (&qfields::vr_sgib_id, 0.0f);
	}
	qc::VR_BloodMist (org, xDir, size);
	qc::VR_Gore_Burst (org, xDir, size);
	if (!QI (E (xGib)->vr_sgib) && !gibBurstQuiet.get ()) // (a trigger's: no small gibs, VR_Gib_TriggerRemove)
	{
		// broken into small ones (vr_smallgibs.qc)
		qc::VR_SmallGib_Burst (org, xDir, size, xGib);
		if (E (xGib)->vr_gib_healthmult >= 1.5f)
		{
			// a head: its brain too
			qc::VR_SmallGib_Brains (org, xDir, 0.0f, xGib);
		}
	}
	if (G->vr_gib_burstsoundtime != G->time && !gibBurstQuiet.get ()) // (a trigger's: silent)
	{
		G->vr_gib_burstsoundtime = G->time;
		qc::sound (xGib, qk::CHAN_AUTO, qstr::player_udeath_wav, qbi::min_ (1.0f, 0.550000012f * size), qk::ATTN_NORM);
	}
	xGib.set (&qfields::think,
	          game::Fn (E (xGib)->vr_flies != 0.0f ? game::Fn (fnum::VR_Head_RemoveSilenced).num ()
	                                               : game::Fn (fnum::SUB_Remove).num ()));
	qc::VR_Head_StopFlies (xGib);
	xGib.set (&qfields::takedamage, qk::DAMAGE_NO);
	xGib.set (&qfields::th_die, game::Fn (fnum::SUB_Null));
	xGib.set (&qfields::vr_gib_hp, 0.0f);
	xGib.set (&qfields::touch, game::Fn (fnum::SUB_Null));
	xGib.set (&qfields::handtouch, game::Fn (fnum::SUB_Null));
	xGib.set (&qfields::vr_wpntouch, game::Fn (fnum::SUB_Null));
	xGib.set (&qfields::vr_gib, 0.0f);
	xGib.set (&qfields::vr_gib_flight, 0.0f);
	xGib.set (&qfields::flags, E (xGib)->flags - (float)((int)E (xGib)->flags & (int)qk::FL_FORCEGRABBABLE));
	xGib.set (&qfields::movetype, qk::MOVETYPE_NONE);
	xGib.set (&qfields::solid, qk::SOLID_NOT);
	xGib.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	xGib.set (&qfields::avelocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	xGib.set (&qfields::vr_spin, glm::vec3 (0.0f, 0.0f, 0.0f));
	xGib.set (&qfields::vr_rigid, 0.0f);
	xGib.set (&qfields::effects, 0.0f);
	xGib.set (&qfields::model, G->string_null);
	xGib.set (&qfields::modelindex, 0.0f);
	bi::setorigin (xGib, E (xGib)->origin);
	xGib.set (&qfields::nextthink, G->time + 0.100000001f);
	xGib.set (&qfields::think2, game::Fn (fnum::SUB_Null));
	xGib.set (&qfields::nextthink2, 0.0f);
}

// vr_carry.qc:3426
float VR_Dummy_Clean (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Dummy_Clean);
	return qc::VR_IsDummy (e) && !qbi::cvar_hget (G->cvarh_vr_dummy_gore);
}

// vr_carry.qc:3433
float VR_Gore_Bleeds (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Gore_Bleeds);
	return qc::VR_Hit_TargetBleeds (e) && (qbi::cvar_hget (G->cvarh_vr_gore) > 0.0f);
}

// vr_carry.qc:3441
void VR_Gore_Hit (Ent targ, Ent inflictor, Ent attacker, float take)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Gore_Hit);
	if (((take <= 0.0f) || !qc::VR_Gore_Bleeds (targ)) || !qc::VR_Hit_Bleeds (inflictor, attacker))
	{
		return;
	}
	float kind = 0.0f;
	if (gibblast::direct (targ) || qc::VR_Hit_Blast (inflictor, attacker) != 0.0f)
	{
		kind = 2.0f;
		// else if(hit_kind == QVR_HITKIND_MELEE || hit_kind == QVR_HITKIND_HEADBUTT || hit_kind == QVR_HITKIND_BASH ||
	}
	else
	{
		if ((G->hit_kind == qk::QVR_HITKIND_MELEE) || (G->hit_kind == qk::QVR_HITKIND_HEADBUTT) ||
		    (G->hit_kind == qk::QVR_HITKIND_BASH) || (G->hit_kind == qk::QVR_HITKIND_SHOVE))
		{
			kind = 3.0f;
		}
		else
		{
			if (qc::VR_Hit_Pellets () > 1.0f)
			{
				kind = 1.0f;
			}
			// (VR_Hit_Where: the one rule)
		}
	}
	qc::VR_Hit_Where (targ, inflictor, attacker, G->hit_dir);
	glm::vec3 org = G->hit_where;
	glm::vec3 dir = G->hit_whereway;
	if (qveq (dir, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		return;
	}
	G->vr_gore_sent = G->vr_gore_sent + 1.0f;
	bi::particle2 (org, qbi::normalize (dir) * 7.0f, qk::QVR_GORE_HIT, qbi::min_ (999.0f, qbi::ceil (take)) + (kind * 1000.0f));
}

// vr_carry.qc:3475
void VR_Gore_Burst (glm::vec3 org, glm::vec3 xDir, float xSize)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Gore_Burst);
	if (qbi::cvar_hget (G->cvarh_vr_gore) <= 0.0f)
	{
		return;
	}
	glm::vec3 d = glm::vec3 (0.0f, 0.0f, 0.0f);
	if (qvne (xDir, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		d = qbi::normalize (xDir) * 7.0f;
	}
	bi::particle2 (org, d, qk::QVR_GORE_BURST, qbi::rint (xSize * 10.0f));
}

// vr_carry.qc:3490
void VR_Gore_Gibbed (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Gore_Gibbed);
	glm::vec3 dir = glm::vec3 (0.0f, 0.0f, 0.0f);
	if ((G->damage_inflictor != G->world) && (G->damage_inflictor != self))
	{
		dir = self->origin - ((E (G->damage_inflictor)->absmin + E (G->damage_inflictor)->absmax) * 0.5f);
	}
	qc::VR_Gore_Burst (self->origin, dir, 2.0f);
}

// vr_carry.qc:3501
void VR_Gore_Killed (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Gore_Killed);
	if (!qc::VR_Gore_Bleeds (e) || E (e)->vr_gib || (E (e)->movetype == qk::MOVETYPE_BOUNCE) ||
	    QCPP_SEQ (E (e)->model, G->string_null) || (float)((int)E (e)->flags & (int)qk::FL_SWIM))
	{
		return;
	}
	glm::vec3 v0 = glm::vec3 (1.0f, 0.0f, 0.0f) * qbi::min_ (7.9000001f, qbi::max_ (16.0f, E (e)->maxs.x) / 8.0f);
	bi::particle2 (E (e)->origin, v0, qk::QVR_GORE_CORPSE, 1.0f);
}

// vr_carry.qc:3512
glm::vec3 VR_Gore_Fling (glm::vec3 v)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Gore_Fling);
	float lvl = qbi::cvar_hget (G->cvarh_vr_gore);
	// (gibblast: a blast's gibs harder too, but along their way from it, not up)
	if (gibblast::active ())
		return lvl >= 2.0f ? v * 1.3f : v;
	if (lvl >= 2.0f)
	{
		v = v * 1.29999995f;
		v.z = (v.z + 150.0f) + (qbi::random () * 100.0f);
		return v;
	}
	if (lvl >= 1.0f)
	{
		v.z = v.z + 50.0f;
	}
	return v;
}

// vr_carry.qc:3534
float VR_Gore_Stick (Ent g_, glm::vec3 at, glm::vec3 normal, float xSpeed)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Gore_Stick);
	float chance;
	float lvl = qbi::cvar_hget (G->cvarh_vr_gore);
	float stick = qbi::cvar_hget (G->cvarh_vr_gore_stick);
	if (((lvl <= 0.0f) || (stick <= 0.0f) || (xSpeed < qbi::cvar_hget (G->cvarh_vr_gore_stick_speed))) ||
	    E (g_)->carry_player != G->world || E (g_)->vr_gib_stuck)
	{
		return 0.0f;
	}
	if (normal.z < -0.699999988f)
	{
		// a ceiling
		chance = lvl >= 2.0f ? 0.75f : 0.300000012f;
	}
	else if ((normal.z > -0.300000012f) && (normal.z < 0.300000012f))
	{
		// a wall
		chance = lvl >= 2.0f ? 0.349999994f : 0.100000001f;
	}
	else
	{
		return 0.0f;
	}
	if (G->vr_gore_stick_thrown > 0.0f)
	{
		chance = G->vr_gore_stick_thrown;
	}
	if (qbi::random () >= chance)
	{
		return 0.0f;
	}
	game::dprint (qstr::gib_stuck_at, at, qstr::nl);
	qc::VR_Gib_Squish (g_, 0.800000012f);
	g_.set (&qfields::vr_gib_stuck, G->time + (stick * (0.5f + qbi::random ())));
	g_.set (&qfields::movetype, qk::MOVETYPE_NONE);
	// not the rigid bodies' any more (vr_rigid.cpp) until it lands again
	g_.set (&qfields::vr_rigid, 0.0f);
	g_.set (&qfields::vr_spin, glm::vec3 (0.0f, 0.0f, 0.0f));
	g_.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	g_.set (&qfields::avelocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	g_.set (&qfields::flags, E (g_)->flags - (float)((int)E (g_)->flags & (int)qk::FL_ONGROUND));
	bi::setorigin (g_, at + (normal * 3.0f));
	g_.set (&qfields::vr_gib_stuckat, G->time);
	g_.set (&qfields::vr_gib_stuckpos, E (g_)->origin);
	g_.set (&qfields::think2, game::Fn (fnum::VR_Gib_StuckThink2));
	g_.set (&qfields::nextthink2, G->time + 0.100000001f);
	return 1.0f;
}

// vr_carry.qc:3583
void VR_Gore_Handover (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Gore_Handover);
	if (qc::VR_Gib_IsDestroyable (self) != 0.0f)
	{
		self.set (&qfields::think2, game::Fn (fnum::VR_Gib_Think2));
		self.set (&qfields::nextthink2, G->time + 0.00999999978f);
		return;
	}
	self.set (&qfields::think2, game::Fn (fnum::SUB_Null));
	self.set (&qfields::nextthink2, 0.0f);
}

// vr_carry.qc:3601
void VR_Gib_FlingThink2 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Gib_FlingThink2);
	if ((self->carry_player != G->world) || (G->time > self->vr_gib_flingtill) || self->vr_gib_stuck || !self->vr_gib)
	{
		self.set (&qfields::vr_gib_flingtill, 0.0f);
		qc::VR_Gore_Handover (self);
		return;
	}
	int t0 = QI (qc::VR_Gib_IsDestroyable (self));
	if (QF (t0) && (QF (t0) != 0.0f) && !self->takedamage && (G->time >= self->vr_gib_armtime))
	{
		self.set (&qfields::takedamage, qk::DAMAGE_YES);
	}
	glm::vec3 v0 = self->vr_gib_lastvel;
	glm::vec3 v = self->velocity;
	self.set (&qfields::vr_gib_lastvel, v);
	float t1 = QF (QCPP_ADDRESS (self, fld::nextthink2, 111107));
	QCPP_STOREP (QI (t1), QI (G->time + 0.00999999978f));
	float speed = qbi::vlen (v0);
	if (speed < qbi::cvar_hget (G->cvarh_vr_gore_stick_speed))
	{
		return;
	}
	glm::vec3 across = v0;
	across.z = 0.0f;
	t0 = QI (v0.z > 120.0f);
	if (t0)
	{
		t1 = v.z < (v0.z * 0.300000012f);
	}
	if (QF (t0) && t1)
	{
		// a ceiling?
		bi::traceline (self->origin, self->origin + glm::vec3 (0.0f, 0.0f, 40.0f), 1.0f, self);
	}
	else
	{
		t0 = QI (qbi::vlen (across) > 150.0f);
		if (t0)
		{
			t1 = qdot (v, qbi::normalize (across));
			t1 = t1 < (qbi::vlen (across) * 0.300000012f);
		}
		if (QF (t0) && t1)
		{
			// a wall?
			glm::vec3 v0_77511 = self->origin;
			bi::traceline (self->origin, v0_77511 + (qbi::normalize (across) * 40.0f), 1.0f, self);
		}
		else
		{
			return;
		}
	}
	if ((G->trace_fraction < 1.0f) && (!G->trace_startsolid) &&
	    qc::VR_Gore_Stick (self, G->trace_endpos, G->trace_plane_normal, speed))
	{
		self.set (&qfields::vr_gib_flingtill, 0.0f);
	}
}

// vr_carry.qc:3644
void VR_Gore_WatchFling (Ent g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Gore_WatchFling);
	if ((!E (g_)->vr_gib || (qbi::cvar_hget (G->cvarh_vr_gore) <= 0.0f)) || qbi::cvar_hget (G->cvarh_vr_gore_stick) <= 0.0f)
	{
		return;
	}
	g_.set (&qfields::vr_gib_flingtill, G->time + 2.5f);
	g_.set (&qfields::vr_gib_lastvel, E (g_)->velocity);
	g_.set (&qfields::think2, game::Fn (fnum::VR_Gib_FlingThink2));
	g_.set (&qfields::nextthink2, G->time + 0.00999999978f);
}

// vr_carry.qc:3660
void VR_Gib_StuckThink2 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Gib_StuckThink2);
	if ((self->carry_player == G->world) && (self->movetype == qk::MOVETYPE_NONE) &&
	    (G->time < (self->vr_gib_stuckat + 0.25f)))
	{
		self.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
		self.set (&qfields::avelocity, glm::vec3 (0.0f, 0.0f, 0.0f));
		self.set (&qfields::vr_rigid, 0.0f);
		if (qvne (self->origin, self->vr_gib_stuckpos))
		{
			bi::setorigin (self, self->vr_gib_stuckpos);
		}
	}
	if ((self->carry_player != G->world) || (self->movetype != qk::MOVETYPE_NONE))
	{
		self.set (&qfields::vr_gib_stuck, 0.0f);
	}
	else
	{
		if ((G->time >= self->vr_gib_stuck) || qvne (self->velocity, glm::vec3 (0.0f, 0.0f, 0.0f)))
		{
			int ternary = qvne (self->velocity, glm::vec3 (0.0f, 0.0f, 0.0f))
			                  ? QI (bi::vtos (self->velocity).bits ())
			                  : qstr::its_time.id ();
			bi::dprint (bi::sprintf (qstr::gib_falls_at_v_s_s, self->origin, ternary, qstr::nl.id ()));
			self.set (&qfields::vr_gib_stuck, 0.0f);
			// falls; a rigid body again from its landing (VR_Gib_Touch)
			self.set (&qfields::movetype, qk::MOVETYPE_BOUNCE);
			if (qveq (self->velocity, glm::vec3 (0.0f, 0.0f, 0.0f)))
			{
				self.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, -20.0f));
			}
			bi::setorigin (self, self->origin);
		}
	}
	int t0 = QI (qc::VR_Gib_IsDestroyable (self));
	if (QF (t0) && (QF (t0) != 0.0f) && !self->takedamage && (G->time >= self->vr_gib_armtime) &&
	    (self->carry_player == G->world))
	{
		self.set (&qfields::takedamage, qk::DAMAGE_YES);
	}
	if (self->vr_gib_stuck != 0.0f)
	{
		self.set (&qfields::nextthink2, G->time + 0.100000001f);
		return;
	}
	qc::VR_Gore_Handover (self);
}

// vr_carry.qc:3704
float VR_Gib_StrikeDamage (float xSpeed)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Gib_StrikeDamage);
	float threshold = qbi::max_ (0.100000001f, qbi::cvar_hget (G->cvarh_vr_melee_speed));
	return (20.0f * qbi::min_ (3.0f, xSpeed / threshold)) * qbi::cvar_hget (G->cvarh_vr_melee_dmg_multiplier);
}

// vr_carry.qc:3715
void VR_Gib_Blow (Ent self, float xHand, Ent xGib, float xSpeed, glm::vec3 xAt, glm::vec3 xDir)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Gib_Blow);
	game::dprint (qstr::gib_struck_by_a_blow_at, xSpeed, qstr::nl);
	qc::VRSetMeleeHitSoundPlayed (self, xHand, 1.0f);
	qc::VRMeleeHapticByHand (self, xHand);
	qc::VR_SoundVaried (self,
	                    (xHand != qk::cVR_OffHand) + (qk::CHAN_WEAPON2 * (xHand == qk::cVR_OffHand)),
	                    qstr::fisthit_wav,
	                    1.0f,
	                    qk::ATTN_NORM);
	qc::VR_Blunt_HitLayer (self,
	                       (qk::CHAN_HAND * (xHand != qk::cVR_OffHand)) + (qk::CHAN_HAND2 * (xHand == qk::cVR_OffHand)),
	                       xGib);
	qc::VR_Hit_Begin (qk::QVR_HITKIND_MELEE, xHand, xAt, xDir);
	float sgib = E (xGib)->vr_sgib;
	float sgibId = E (xGib)->vr_sgib_id;
	float grace = qc::VR_SmallGib_BlowSpared (xGib);
	glm::vec3 v0 = qbi::normalize (xDir);
	glm::vec3 striker = v0 * (xSpeed * qc::VRMetersToUnits ());
	if (qveq (xDir, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		glm::vec3 v3 = (self->handvel * float (xHand != qk::cVR_OffHand)) +
		               (self->offhandvel * float (xHand == qk::cVR_OffHand));
		striker = v3 * qc::VRMetersToUnits ();
	}
	float t6 = qbi::vlen (striker - E (xGib)->velocity);
	float against = qbi::min_ (xSpeed, t6 * (1.0f / qc::VRMetersToUnits ()));
	qc::VR_Gib_Hit (xGib, self, against * qc::VR_Blow_Exhaust (self, xHand), striker, qstr::a_blow);
	qc::VR_Hit_End ();
	if ((sgib > 0.0f) && qbi::cvar_hget (G->cvarh_vr_smallgibs_trace))
	{
		bi::bprint (bi::sprintf (qstr::sgibtrace_g_3f_s_struck_by_3,
		                         sgibId,
		                         G->time - sgib,
		                         xSpeed,
		                         grace != 0.0f ? qstr::in_its_blow_grace.id () : qstr::empty.id (),
		                         E (xGib)->vr_gib != 0.0f ? qstr::not_burst.id () : qstr::burst.id ()));
	}
}

// vr_carry.qc:3747
void VR_Gib_Struck (Ent xPlayer, float xHand, Ent xGib)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Gib_Struck);
	float t3 = F (77523); // (read before written on a path: the VM's slot)
	if (!E (xGib)->vr_sgib && qc::VR_Skewer_Thrust (xPlayer, xHand))
	{
		// (a blade driven at it: the blow's to judge, a stab puts it on the blade)
		return;
	}
	glm::vec3 handVel = (E (xPlayer)->handvel * float (xHand != qk::cVR_OffHand)) +
	                    (E (xPlayer)->offhandvel * float (xHand == qk::cVR_OffHand));
	float t90 = qbi::vlen (handVel);
	glm::vec3 v3 = E (xGib)->velocity;
	float t1 = t90;
	float t2 = 1.0f / qc::VRMetersToUnits ();
	float speed = qbi::min_ (t1, qbi::vlen (handVel - (v3 * t2)));
	t1 = speed < qbi::max_ (0.100000001f, qbi::cvar_hget (G->cvarh_vr_melee_speed));
	if (!QI (t1))
	{
		t2 = !qc::VR_Gib_IsDestroyable (xGib);
	}
	t1 = t1 || t2;
	if (!QI (t1))
	{
		t2 = !E (xGib)->takedamage;
		if (QI (t2))
		{
			t3 = !qc::VR_SmallGib_BlowBursts (xGib);
		}
		t2 = t2 && t3;
	}
	t1 = t1 || t2;
	if (!QI (t1))
	{
		t2 = G->time < (E (xGib)->vr_gib_releasetime + 0.400000006f);
		if (QI (t2))
		{
			t3 = xHand == E (xGib)->vr_gib_releasehand;
		}
		t2 = t2 && t3;
	}
	t1 = t1 || t2;
	if (!QI (t1))
	{
		t2 = E (xGib)->carry_letgo == xPlayer;
		if (QI (t2))
		{
			t3 = E (xGib)->carry_letgo_time;
			t3 = t3 + qbi::cvar_hget (G->cvarh_vr_gib_letgo_spare);
			t3 = G->time < t3;
		}
		t2 = t2 && t3;
	}
	t1 = t1 || t2;
	if (!QI (t1))
	{
		F (OFS_RETURN) = qc::VR_Throw_SparedBlows (xGib, xPlayer);
	}
	if ((t1 || F (OFS_RETURN)) || !qc::VR_Throw_HandMayStrike (xPlayer, xHand))
	{
		return;
	}
	int ternary = xHand == qk::cVR_MainHand ? qstr::main.id () : qstr::off.id ();
	bi::dprint (bi::sprintf (qstr::gib_struck_by_the_s_hand,
	                         ternary,
	                         speed,
	                         G->time - E (xGib)->vr_gib_releasetime,
	                         E (xGib)->vr_gib_releasehand == qk::cVR_MainHand ? qstr::main.id () : qstr::off.id ()));
	qc::VR_Gib_Hit (xGib, xPlayer, speed, handVel * qc::VRMetersToUnits (), qstr::a_hand_s_touch);
}

// vr_carry.qc:3778
float VR_Slab (float xA, float xD, float xLo, float xHi)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Slab);
	if (qbi::fabs (xD) < 9.99999975e-05f)
	{
		return (xA >= xLo) && (xA <= xHi);
	}
	float u = (xLo - xA) / xD;
	float v = (xHi - xA) / xD;
	if (u > v)
	{
		float t = u;
		u = v;
		v = t;
	}
	G->vr_slab_t0 = qbi::max_ (G->vr_slab_t0, u);
	G->vr_slab_t1 = qbi::min_ (G->vr_slab_t1, v);
	return G->vr_slab_t0 <= G->vr_slab_t1;
}

// vr_carry.qc:3798
float VR_SegmentBox (glm::vec3 xA, glm::vec3 xB, glm::vec3 xLo, glm::vec3 xHi)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_SegmentBox);
	glm::vec3 d = xB - xA;
	G->vr_slab_t0 = 0.0f;
	G->vr_slab_t1 = 1.0f;
	if ((!qc::VR_Slab (xA.x, d.x, xLo.x, xHi.x) || !qc::VR_Slab (xA.y, d.y, xLo.y, xHi.y)) ||
	    !qc::VR_Slab (xA.z, d.z, xLo.z, xHi.z))
	{
		return -1.0f;
	}
	return G->vr_slab_t0;
}

// vr_carry.qc:3812
Ent VR_Gib_HeldByOther (Ent xPlayer, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Gib_HeldByOther);
	float ternary;
	if (xHand == qk::cVR_OffHand)
	{
		ternary = qk::cVR_MainHand;
	}
	else
	{
		ternary = qk::cVR_OffHand;
	}
	int g_ = qc::VR_Carry_Held (xPlayer, ternary).ofs ();
	if (((g_ == G->world.ofs ()) || !E (g_)->vr_gib || (E (g_)->carry_player != xPlayer) ||
	     !qc::VR_Gib_IsDestroyable (Ent (g_))) ||
	    qc::VR_Carry_Held (xPlayer, xHand).ofs () == g_)
	{
		return G->world;
	}
	return Ent (g_);
}

// vr_carry.qc:3823
float VR_Gib_OnLine (Ent xGib, glm::vec3 xA, glm::vec3 xB, float xPad)
{
	const FnFrame frame (fnum::VR_Gib_OnLine);
	glm::vec3 pad = glm::vec3 (1.0f, 1.0f, 1.0f) * xPad;
	glm::vec3 v0 = (E (xGib)->origin + E (xGib)->mins) - pad;
	return qc::VR_SegmentBox (xA, xB, v0, (E (xGib)->origin + E (xGib)->maxs) + pad);
}

// vr_carry.qc:3833
void VR_Gib_KnockOut (Ent xPlayer, Ent xGib)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Gib_KnockOut);
	G->vr_gib_knocked = xGib;
	G->vr_gib_knocktime = G->time;
	if (qc::VR_Carry_Held (xPlayer, qk::cVR_MainHand) == xGib)
	{
		qc::VR_Hand_Release (xPlayer, qk::cVR_MainHand, qstr::letgo);
	}
	if (qc::VR_Carry_Held (xPlayer, qk::cVR_OffHand) == xGib)
	{
		qc::VR_Hand_Release (xPlayer, qk::cVR_OffHand, qstr::letgo);
	}
	qc::VR_Carry_Loose (xGib);
	xGib.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	xGib.set (&qfields::owner, G->world);
	xGib.set (&qfields::throwhit, qk::QVR_THROWHIT_HIT);
	xGib.set (&qfields::takedamage, qk::DAMAGE_YES);
	xGib.set (&qfields::vr_gib_releasetime, 0.0f);
}

// vr_carry.qc:3857
void VR_Gib_TraceHeld (Ent self, glm::vec3 xA, glm::vec3 xB)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Gib_TraceHeld);
	if (!QI ((float)((int)self->flags & (int)qk::FL_CLIENT)))
	{
		return;
	}
	float best = G->trace_fraction;
	int sk = G->world.ofs ();
	int e = qc::VR_Skewer_ListFirst ().ofs ();
	while (frame.turn () && e)
	{
		float te = qc::VR_Gib_OnLine (Ent (e), xA, xB, 1.0f);
		if ((te >= 0.0f) && (te < best))
		{
			best = te;
			sk = e;
		}
		e = qc::VR_Skewer_ListNext (Ent (e)).ofs ();
	}
	if (sk != G->world.ofs ())
	{
		bi::dprint (bi::sprintf (qstr::skewer_s_shot_on_the_blade, E (sk)->classname.bits ()));
		qc::VR_Skewer_Off (Ent (sk));
		Ent (sk).set (&qfields::takedamage, qk::DAMAGE_YES);
		G->trace_ent = Ent (sk);
		G->trace_fraction = best;
		G->trace_endpos = xA + ((xB - xA) * best);
		G->trace_plane_normal = qbi::normalize (xA - xB);
		G->trace_allsolid = 0.0f;
		G->trace_startsolid = 0.0f;
		return;
	}
	if (G->hit_hand < 0.0f)
	{
		return;
	}
	int g_ = qc::VR_Gib_HeldByOther (self, G->hit_hand).ofs ();
	if (((g_ == G->world.ofs ()) && E (G->vr_gib_knocked)->vr_gib && (G->vr_gib_knocktime == G->time)) &&
	    E (G->vr_gib_knocked)->carry_player == G->world)
	{
		// knocked out by this shot's first pellets: the rest hit it too (they start in it)
		g_ = G->vr_gib_knocked.ofs ();
	}
	if (g_ == G->world.ofs ())
	{
		return;
	}
	float t = qc::VR_Gib_OnLine (Ent (g_), xA, xB, 1.0f);
	if ((t < 0.0f) || (t >= G->trace_fraction))
	{
		return;
	}
	bi::dprint (qstr::gib_shot_in_the_other_hand);
	qc::VR_Gib_KnockOut (self, Ent (g_));
	G->trace_ent = Ent (g_);
	G->trace_fraction = t;
	G->trace_endpos = xA + ((xB - xA) * t);
	G->trace_plane_normal = qbi::normalize (xA - xB);
	G->trace_allsolid = 0.0f;
	G->trace_startsolid = 0.0f;
}

// vr_carry.qc:3920
void VR_Gib_HeldFrameHand (float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Gib_HeldFrameHand);
	float t2 = F (77537); // (read before written on a path: the VM's slot)
	float t5 = F (77573); // (read before written on a path: the VM's slot)
	int g_ = qc::VR_Gib_HeldByOther (G->self, xHand).ofs ();
	float holder = xHand == qk::cVR_OffHand ? qk::cVR_MainHand : qk::cVR_OffHand;
	float skewered = 0.0f;
	if ((g_ == G->world.ofs ()) &&
	    ((holder == qk::cVR_MainHand ? E (G->self)->vr_skewer_load_main.x : E (G->self)->vr_skewer_load_off.x) > 0.0f))
	{
		float near_ = 1000000.0f;
		int s = bi::findflags (G->world, fld::vr_gib, 1.0f).ofs ();
		while (frame.turn () && s)
		{
			float t0 = E (s)->vr_gib;
			float t1 = (t0 != 0.0f) && (E (s)->vr_skewer_p == G->self);
			t0 = t0 && t1;
			if (QI (t0))
			{
				t1 = E (s)->vr_skewer_hand == holder;
			}
			t0 = t0 && t1;
			if (QI (t0))
			{
				t1 = E (s)->vr_skewer_w == G->world;
			}
			t0 = t0 && t1;
			if (QI (t0))
			{
				t2 = xHand + 1.0f;
				t1 = E (s)->vr_skewer_grip != t2;
			}
			t0 = t0 && t1;
			if (QI (t0))
			{
				t2 = qbi::vlen (E (s)->vr_skewer_c - ((E (G->self)->handpos * float (xHand != qk::cVR_OffHand)) +
				                                      (E (G->self)->offhandpos * float (xHand == qk::cVR_OffHand)))) < near_;
			}
			if (t0 && t2)
			{
				// (the nearest to the striking hand)
				g_ = s;
				t2 = xHand == qk::cVR_OffHand;
				near_ = qbi::vlen (E (s)->vr_skewer_c - ((E (G->self)->handpos * float (xHand != qk::cVR_OffHand)) +
				                                         (E (G->self)->offhandpos * t2)));
			}
			s = bi::findflags (Ent (s), fld::vr_gib, 1.0f).ofs ();
		}
		skewered = g_ != G->world.ofs ();
	}
	if (g_ == G->world.ofs ())
	{
		return;
	}
	float m2u = qc::VRMetersToUnits ();
	glm::vec3 v10 = (E (G->self)->handvel * float (xHand != qk::cVR_OffHand)) +
	                (E (G->self)->offhandvel * float (xHand == qk::cVR_OffHand));
	glm::vec3 rel = v10 - ((E (G->self)->handvel * float (holder != 0.0f)) +
	                       (E (G->self)->offhandvel * float (holder == 0.0f)));
	float speed = qbi::vlen (rel);
	float t4 = speed >= qbi::max_ (0.100000001f, qbi::cvar_hget (G->cvarh_vr_melee_speed));
	if (QI (t4))
	{
		t5 = !(skewered && (speed > 15.0f));
		// (flatgrab: flat play's blow with the held thing takes it past the resting other hand, which strikes nothing)
		if (G->self->vr_flatscreen != 0.0f && qbi::vlen (v10) < qbi::vlen (v10 - rel))
			t5 = 0.0f;
	}
	if (t4 && t5 && !((G->time < (E (g_)->vr_gib_releasetime + 0.400000006f)) && (xHand == E (g_)->vr_gib_releasehand)) &&
	    qc::VR_Throw_HandMayStrike (G->self, xHand))
	{
		glm::vec3 hand = (E (G->self)->handpos * float (xHand != qk::cVR_OffHand)) +
		                 (E (G->self)->offhandpos * float (xHand == qk::cVR_OffHand));
		float t = qc::VR_Gib_OnLine (Ent (g_), hand - (rel * (m2u * qbi::max_ (G->frametime, 0.0109999999f))), hand, 2.5f);
		if (skewered && (t == 0.0f))
		{
			// (the hand was in it already)
			t = -1.0f;
		}
		if ((t < 0.0f) && (((E (G->self)->weapon * (xHand != qk::cVR_OffHand)) +
		                    (E (G->self)->weapon2 * (xHand == qk::cVR_OffHand))) != WID_FIST))
		{
			t = qc::VR_Gib_OnLine (Ent (g_),
			                       hand,
			                       (E (G->self)->muzzlepos * float (xHand != qk::cVR_OffHand)) +
			                           (E (G->self)->offmuzzlepos * float (xHand == qk::cVR_OffHand)),
			                       1.0f);
		}
		if (t >= 0.0f)
		{
			bi::dprint (qstr::gib_struck_by_the_other_hand);
			bi::dprint (bi::ftos (speed));
			bi::dprint (qstr::nl);
			if (skewered != 0.0f)
			{
				qc::VR_Skewer_Off (Ent (g_));
				Ent (g_).set (&qfields::takedamage, qk::DAMAGE_YES);
			}
			else
			{
				qc::VR_Gib_KnockOut (G->self, Ent (g_));
				// the blow landed (no punch as well)
			}
			qc::VRSetMeleeHitSoundPlayed (game::self (), xHand, 1.0f);
			qc::VRMeleeHapticByHand (game::self (), xHand);
			qc::VR_SoundVaried (G->self,
			                    (xHand != qk::cVR_OffHand) + (qk::CHAN_WEAPON2 * (xHand == qk::cVR_OffHand)),
			                    qstr::fisthit_wav,
			                    1.0f,
			                    qk::ATTN_NORM);
			qc::VR_Blunt_HitLayer (G->self,
			                       (qk::CHAN_HAND * (xHand != qk::cVR_OffHand)) +
			                           (qk::CHAN_HAND2 * (xHand == qk::cVR_OffHand)),
			                       Ent (g_));
			qc::VR_Hit_Begin (qk::QVR_HITKIND_MELEE, xHand, (E (g_)->absmin + E (g_)->absmax) * 0.5f, qbi::normalize (rel));
			// (moving with the hand that held it: it bounces off the other)
			Ent (g_).set (&qfields::velocity,
			              ((E (G->self)->handvel * float (holder != 0.0f)) +
			               (E (G->self)->offhandvel * float (holder == 0.0f))) *
			                  m2u);
			qc::VR_Gib_HandImpact (Ent (g_),
			                       speed,
			                       ((E (G->self)->handvel * float (xHand != qk::cVR_OffHand)) +
			                        (E (G->self)->offhandvel * float (xHand == qk::cVR_OffHand))) *
			                           m2u,
			                       0.0f,
			                       qstr::a_hand_s_blow_held_in);
			qc::VR_Hit_End ();
			return;
		}
	}
	glm::vec3 mid = E (g_)->origin + ((E (g_)->mins + E (g_)->maxs) * 0.5f);
	RadiusList inRange (mid, 96.0f);
	int e = inRange.next ();
	while (frame.turn () && e)
	{
		if ((E (e)->owner == G->self) && E (e)->touch.bits () && (e != g_) &&
		    ((E (e)->solid == qk::SOLID_BBOX) || (E (e)->solid == qk::SOLID_SLIDEBOX)) &&
		    ((E (e)->movetype == qk::MOVETYPE_FLYMISSILE) || (E (e)->movetype == qk::MOVETYPE_BOUNCEMISSILE) ||
		     (E (e)->movetype == qk::MOVETYPE_FLY)))
		{
			glm::vec3 from = E (e)->origin - (E (e)->velocity * qbi::max_ (G->frametime, 0.0109999999f));
			float at = qc::VR_Gib_OnLine (Ent (g_), from, E (e)->origin, qbi::max_ (1.0f, E (e)->maxs.x));
			if (at >= 0.0f)
			{
				bi::dprint (qstr::gib_2);
				bi::dprint (E (e)->classname);
				bi::dprint (qstr::through_the_other_hand_s_nl);
				if (skewered != 0.0f)
				{
					qc::VR_Skewer_Off (Ent (g_));
					Ent (g_).set (&qfields::takedamage, qk::DAMAGE_YES);
				}
				else
				{
					qc::VR_Gib_KnockOut (G->self, Ent (g_));
				}
				bi::setorigin (Ent (e), from + ((E (e)->origin - from) * at));
				int oldSelf = G->self.ofs ();
				int oldOther = G->other.ofs ();
				G->self = Ent (e);
				G->other = Ent (g_);
				QCALLD (E (e)->touch);
				G->self = Ent (oldSelf);
				G->other = Ent (oldOther);
				return;
			}
		}
		e = inRange.next ();
	}
}

// vr_carry.qc:4014
void VR_Gib_HeldFrame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Gib_HeldFrame);
	const Ent self = game::self ();
	if (!qbi::cvar_hget (G->cvarh_vr_gib_destroy) || self->health <= 0.0f)
	{
		return;
	}
	qc::VR_Gib_HeldFrameHand (qk::cVR_MainHand);
	qc::VR_Gib_HeldFrameHand (qk::cVR_OffHand);
}

// vr_carry.qc:4025
void VR_Carry_Setup (Ent xBox)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Carry_Setup);
	if (E (xBox)->handtouch != game::Fn (fnum::VR_Carry_Handtouch))
	{
		xBox.set (&qfields::carry_use, E (xBox)->handtouch);
	}
	xBox.set (&qfields::handtouch, game::Fn (fnum::VR_Carry_Handtouch));
	xBox.set (&qfields::vr_wpntouch, game::Fn (fnum::VR_Carry_Weapontouch));
	xBox.set (&qfields::vr_rigid, 1.0f);
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
