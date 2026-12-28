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

namespace
{
// VR_Gib_TriggerRemove's burst: no sound, no small gibs (fixes1206; never saved: set and cleared within one call)
qvr::seat::SharedWorld<bool, qvr::seat::Replication::Authoritative> gibBurstQuiet {"quiet burst"};
namespace g
{
} // namespace g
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
namespace qb
{
} // namespace qb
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
	// if(!vr_skewer_listgen)
	if (!QI (G->vr_skewer_listgen))
	{
		// vr_skewer_listgen = 1;
		G->vr_skewer_listgen = 1.0f;
	}
	// if(g.vr_skewer_listed == vr_skewer_listgen)
	if (E (g_)->vr_skewer_listed == G->vr_skewer_listgen)
	{
		// return;
		return;
	}
	// g.vr_skewer_listed = vr_skewer_listgen;
	g_.set (&qfields::vr_skewer_listed, G->vr_skewer_listgen);
	// g.vr_skewer_chain = vr_skewer_head;
	g_.set (&qfields::vr_skewer_chain, G->vr_skewer_head);
	// vr_skewer_head = g;
	G->vr_skewer_head = g_;
	// };
}

// vr_carry.qc:92
void VR_Skewer_ListRebuild ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Skewer_ListRebuild);
	float t0, t1;
	int e;
	// vr_skewer_listgen = vr_skewer_listgen + 1;
	G->vr_skewer_listgen = G->vr_skewer_listgen + 1.0f;
	// vr_skewer_head = world;
	G->vr_skewer_head = G->world;
	// vr_skewer_rebuilds = vr_skewer_rebuilds + 1;
	G->vr_skewer_rebuilds = G->vr_skewer_rebuilds + 1.0f;
	// for(entity e = nextent(world); e; e = nextent(e))
	e = bi::nextent (G->world).ofs ();
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		// if(e.vr_gib && e.vr_skewer_p != world && e.modelindex)
		t0 = E (e)->vr_gib;
		t1 = t0 != 0.0f;
		if (QI (t1))
		{
			t1 = E (e)->vr_skewer_p != G->world;
		}
		t0 = t0 && t1;
		if (t0 && E (e)->modelindex)
		{
			// VR_Skewer_Link(e);
			qc::VR_Skewer_Link (Ent (e));
		}
		// }
		e = bi::nextent (Ent (e)).ofs ();
	}
	// };
}

// vr_carry.qc:110
Ent VR_Skewer_ListFrom (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Skewer_ListFrom);
	float t1 = F (78431); // (read before written on a path: the VM's slot)
	float t0;
	int found, next;
	// entity found = world;
	found = G->world.ofs ();
	// while(e && found == world)
	for (;;)
	{
		frame.loop ();
		if (!(e.bits () && (found == G->world.ofs ())))
			break;
		// if(e.vr_skewer_listed != vr_skewer_listgen || e.vr_skewer_seen == vr_skewer_walk)
		t0 = E (e)->vr_skewer_listed != G->vr_skewer_listgen;
		if (!QI (t0))
		{
			t1 = E (e)->vr_skewer_seen == G->vr_skewer_walk;
		}
		if (t0 || t1)
		{
			// dprint("skewer: the list broken (a gib removed and its edict used again): made again\n");
			bi::dprint (qstr::skewer_the_list_broken_a_gib);
			// VR_Skewer_ListRebuild();
			qc::VR_Skewer_ListRebuild ();
			// vr_skewer_walk = vr_skewer_walk + 1;
			G->vr_skewer_walk = G->vr_skewer_walk + 1.0f;
			// vr_skewer_walked = 0;
			G->vr_skewer_walked = 0.0f;
			// vr_skewer_prev = world;
			G->vr_skewer_prev = G->world;
			// e = vr_skewer_head;
			e = G->vr_skewer_head;
			// else
			continue;
		}
		// e.vr_skewer_seen = vr_skewer_walk;
		e.set (&qfields::vr_skewer_seen, G->vr_skewer_walk);
		// entity next = e.vr_skewer_chain;
		next = E (e)->vr_skewer_chain.ofs ();
		// if(!e.modelindex || !e.vr_gib || e.vr_skewer_p == world)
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
			// if(vr_skewer_prev == world) { vr_skewer_head = next; } else { vr_skewer_prev.vr_skewer_chain = next; }
			if (G->vr_skewer_prev == G->world)
			{
				G->vr_skewer_head = Ent (next);
			}
			else
			{
				G->vr_skewer_prev.set (&qfields::vr_skewer_chain, Ent (next));
				// e.vr_skewer_listed = 0;
			}
			e.set (&qfields::vr_skewer_listed, 0.0f);
			// e = next;
			e = Ent (next);
			// else
			continue;
		}
		// vr_skewer_walked = vr_skewer_walked + 1;
		G->vr_skewer_walked = G->vr_skewer_walked + 1.0f;
		// found = e;
		found = e.ofs ();
	}
	// }
	// return found;
	return Ent (found);
}

// vr_carry.qc:144
Ent VR_Skewer_ListFirst ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Skewer_ListFirst);
	// vr_skewer_walk = vr_skewer_walk + 1;
	G->vr_skewer_walk = G->vr_skewer_walk + 1.0f;
	// vr_skewer_walked = 0;
	G->vr_skewer_walked = 0.0f;
	// vr_skewer_prev = world;
	G->vr_skewer_prev = G->world;
	// return VR_Skewer_ListFrom(vr_skewer_head);
	return qc::VR_Skewer_ListFrom (G->vr_skewer_head);
}

// vr_carry.qc:152
Ent VR_Skewer_ListNext (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Skewer_ListNext);
	// vr_skewer_prev = e;
	G->vr_skewer_prev = e;
	// return VR_Skewer_ListFrom(e.vr_skewer_chain);
	return qc::VR_Skewer_ListFrom (E (e)->vr_skewer_chain);
}

// vr_carry.qc:159
void VR_Skewer_Gone (Ent g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Skewer_Gone);
	// if(g.vr_skewer_w.classname == "thrown_weapon")
	if (QCPP_SEQ (E (E (g_)->vr_skewer_w)->classname, qstr::thrown_weapon))
	{
		// g.vr_skewer_w.vr_skewer_gen = g.vr_skewer_w.vr_skewer_gen + 1;
		E (g_)->vr_skewer_w.set (&qfields::vr_skewer_gen, E (E (g_)->vr_skewer_w)->vr_skewer_gen + 1.0f);
	}
	// g.vr_skewer_w = world;
	g_.set (&qfields::vr_skewer_w, G->world);
	// g.vr_skewer_p = world;
	g_.set (&qfields::vr_skewer_p, G->world);
	// };
}

// vr_carry.qc:170
void VR_Skewer_Frame (Ent self)
{
	const FnFrame frame (fnum::VR_Skewer_Frame);
	// self.vr_skewer_load_off = self.vr_skewer_sum_off;
	self.set (&qfields::vr_skewer_load_off, self->vr_skewer_sum_off);
	// self.vr_skewer_load_main = self.vr_skewer_sum_main;
	self.set (&qfields::vr_skewer_load_main, self->vr_skewer_sum_main);
	// self.vr_skewer_sum_off = '0 0 0';
	self.set (&qfields::vr_skewer_sum_off, glm::vec3 (0.0f, 0.0f, 0.0f));
	// self.vr_skewer_sum_main = '0 0 0';
	self.set (&qfields::vr_skewer_sum_main, glm::vec3 (0.0f, 0.0f, 0.0f));
	// };
}

// vr_carry.qc:192
Ent VR_Carry_Held (Ent xPlayer, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Carry_Held);
	int ternary;
	// return VR_Hand_Thing(xPlayer, xHand);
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
	bool t0;
	// if(t == world)                return VR_HOLD_NONE;
	if (t == G->world)
	{
		return 0.0f;
	}
	// if(isragdoll(t))              return VR_HOLD_RAGDOLL;
	t0 = bi::isragdoll (t) != 0.0f;
	if (t0)
	{
		return qk::VR_HOLD_RAGDOLL;
	}
	// if(VR_WallTorch_IsTorch(t))   return VR_HOLD_TORCH;
	t0 = qc::VR_WallTorch_IsTorch (t) != 0.0f;
	if (t0)
	{
		return G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
	}
	// if(VR_Reload_IsRound(t))      return VR_HOLD_ROUND;
	t0 = qc::VR_Reload_IsRound (t) != 0.0f;
	if (t0)
	{
		return qk::VR_HOLD_ROUND;
	}
	// if(VR_Grenade_Is(t))          return VR_HOLD_GRENADE;
	t0 = qc::VR_Grenade_Is (t) != 0.0f;
	if (t0)
	{
		return qk::VR_HOLD_GRENADE;
	}
	// return VR_HOLD_PROP;
	return qk::VR_HOLD_PROP;
}

// vr_carry.qc:216
void VR_Hand_Set (Ent xPlayer, float xHand, Ent xThing, float xKind)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Hand_Set);
	// if(xHand == cVR_OffHand)
	if (xHand == qk::cVR_OffHand)
	{
		// xPlayer.offhand_held = xThing;
		xPlayer.set (&qfields::offhand_held, xThing);
		// xPlayer.vr_hold_kind_off = xKind;
		xPlayer.set (&qfields::vr_hold_kind_off, xKind);
		// };
		return;
	}
	// xPlayer.mainhand_held = xThing;
	xPlayer.set (&qfields::mainhand_held, xThing);
	// xPlayer.vr_hold_kind_main = xKind;
	xPlayer.set (&qfields::vr_hold_kind_main, xKind);
	// };
}

// vr_carry.qc:231
void VR_Hand_Take (Ent xPlayer, float xHand, Ent xThing)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Hand_Take);
	float kind, was, ternary;
	int ternary_77505, ternary_77506, ternary_77507;
	bool t0, t1;
	// float kind = VR_Hand_KindOf(xThing);
	kind = qc::VR_Hand_KindOf (xThing);
	// float was = VR_Hand_Kind(xPlayer, xHand);
	if (xHand == qk::cVR_OffHand)
	{
		ternary = E (xPlayer)->vr_hold_kind_off;
	}
	else
	{
		ternary = E (xPlayer)->vr_hold_kind_main;
	}
	was = ternary;
	// if(xThing != world && VR_Hand_IsBusyKind(was) && was != VR_HOLD_FOE)
	t0 = (xThing != G->world) && (was >= qk::VR_HOLD_FOE);
	t1 = was != qk::VR_HOLD_FOE;
	if (t0 && t1)
	{
		// bprint(sprintf("handslot: clash: %s hand takes %s over busy kind %g\n", xHand == cVR_OffHand ? "off" : "main",
		if (xHand == qk::cVR_OffHand)
		{
			ternary_77505 = qstr::off.id ();
		}
		else
		{
			ternary_77505 = qstr::main.id ();
			// xThing.classname, was));
		}
		bi::bprint (bi::sprintf (qstr::handslot_clash_s_hand_takes_s, ternary_77505, E (xThing)->classname.bits (), was));
	}
	// if(cvar_hget(cvarh_vr_debug_carry) >= 2 && VR_Hand_Thing(xPlayer, xHand) != xThing)
	t0 = qbi::cvar_hget (G->cvarh_vr_debug_carry) >= 2.0f;
	if (t0)
	{
		if (xHand == qk::cVR_OffHand)
		{
			ternary_77506 = E (xPlayer)->offhand_held.ofs ();
		}
		else
		{
			ternary_77506 = E (xPlayer)->mainhand_held.ofs ();
		}
		t1 = ternary_77506 != xThing.ofs ();
	}
	if (t0 && t1)
	{
		// bprint(sprintf("handslot: %s hand takes %s (kind %g)\n", xHand == cVR_OffHand ? "off" : "main",
		if (xHand == qk::cVR_OffHand)
		{
			ternary_77507 = qstr::off.id ();
		}
		else
		{
			ternary_77507 = qstr::main.id ();
			// xThing.classname, kind));
		}
		bi::bprint (bi::sprintf (qstr::handslot_s_hand_takes_s_kind, ternary_77507, E (xThing)->classname.bits (), kind));
	}
	// VR_Hand_Set(xPlayer, xHand, xThing, kind);
	qc::VR_Hand_Set (xPlayer, xHand, xThing, kind);
	// Includes both VR and flat grabs of a monster already on the ground.
	if (xThing && xThing->vr_knockdown == 1.f && xThing->health > 0.f)
		qc::noticeHolder (xThing, xPlayer);
	// };
}

// vr_carry.qc:252
void VR_Hand_Release (Ent xPlayer, float xHand, Str xWhy)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Hand_Release);
	float t1 = F (78431); // (read before written on a path: the VM's slot)
	float ternary_77503;
	int ternary, ternary_77504, ternary_77505, ternary_77506;
	bool t0;
	// if(VR_Hand_Thing(xPlayer, xHand) == world && VR_Hand_IsBusyKind(VR_Hand_Kind(xPlayer, xHand)))
	if (xHand == qk::cVR_OffHand)
	{
		ternary = E (xPlayer)->offhand_held.ofs ();
	}
	else
	{
		ternary = E (xPlayer)->mainhand_held.ofs ();
	}
	t0 = ternary == G->world.ofs ();
	if (t0)
	{
		// // vr_carry.qc -- carrying and nudging physics items (ammo and health boxes, backpacks, gibs) with
		if (xHand == qk::cVR_OffHand)
		{
			ternary_77503 = E (xPlayer)->vr_hold_kind_off;
		}
		else
		{
			ternary_77503 = E (xPlayer)->vr_hold_kind_main;
			// if(VR_Hand_Thing(xPlayer, xHand) == world && VR_Hand_IsBusyKind(VR_Hand_Kind(xPlayer, xHand)))
		}
		t1 = ternary_77503 >= 6.0f;
	}
	if (t0 && t1)
	{
		// return;
		return;
	}
	// if(cvar_hget(cvarh_vr_debug_carry) >= 2 &&VR_Hand_Thing(xPlayer, xHand) != world)
	t0 = qbi::cvar_hget (G->cvarh_vr_debug_carry) >= 2.0f;
	if (t0)
	{
		if (xHand == qk::cVR_OffHand)
		{
			ternary_77504 = E (xPlayer)->offhand_held.ofs ();
		}
		else
		{
			ternary_77504 = E (xPlayer)->mainhand_held.ofs ();
		}
		t1 = ternary_77504 != G->world.ofs ();
	}
	if (t0 && t1)
	{
		// bprint(sprintf("handslot: %s hand lets go of %s (%s)\n", xHand == cVR_OffHand ? "off" : "main",
		if (xHand == qk::cVR_OffHand)
		{
			ternary_77505 = qstr::off.id ();
		}
		else
		{
			ternary_77505 = qstr::main.id ();
			// VR_Hand_Thing(xPlayer, xHand).classname, xWhy));
		}
		if (xHand == qk::cVR_OffHand)
		{
			ternary_77506 = E (xPlayer)->offhand_held.ofs ();
		}
		else
		{
			ternary_77506 = E (xPlayer)->mainhand_held.ofs ();
		}
		bi::bprint (
		    bi::sprintf (qstr::handslot_s_hand_lets_go_of, ternary_77505, E (ternary_77506)->classname.bits (), xWhy));
	}
	// VR_Hand_Set(xPlayer, xHand, world, VR_HOLD_NONE);
	qc::VR_Hand_Set (xPlayer, xHand, G->world, qk::VR_HOLD_NONE);
	// };
}

// vr_carry.qc:266
void VR_Hand_SetBusyEnt (Ent xPlayer, float xHand, Ent xEnt)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Hand_SetBusyEnt);
	// if(xHand == cVR_OffHand)
	if (xHand == qk::cVR_OffHand)
	{
		// xPlayer.vr_hold_ent_off = xEnt;
		xPlayer.set (&qfields::vr_hold_ent_off, xEnt);
		// };
		return;
	}
	// xPlayer.vr_hold_ent_main = xEnt;
	xPlayer.set (&qfields::vr_hold_ent_main, xEnt);
	// };
}

// vr_carry.qc:280
void VR_Hand_Busy (Ent xPlayer, float xHand, float xKind, Ent xEnt, Str xWhy)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Hand_Busy);
	float t1 = F (78431); // (read before written on a path: the VM's slot)
	float was, ternary;
	int ternary_77506, ternary_77507, ternary_77508, ternary_77509, ternary_77510;
	bool t0;
	// float was = VR_Hand_Kind(xPlayer, xHand);
	if (xHand == qk::cVR_OffHand)
	{
		ternary = E (xPlayer)->vr_hold_kind_off;
	}
	else
	{
		ternary = E (xPlayer)->vr_hold_kind_main;
	}
	was = ternary;
	// if(was == xKind && VR_Hand_BusyEnt(xPlayer, xHand) == xEnt)
	t0 = was == xKind;
	if (t0)
	{
		if (xHand == qk::cVR_OffHand)
		{
			ternary_77506 = E (xPlayer)->vr_hold_ent_off.ofs ();
		}
		else
		{
			ternary_77506 = E (xPlayer)->vr_hold_ent_main.ofs ();
		}
		t1 = ternary_77506 == xEnt.ofs ();
	}
	if (t0 && t1)
	{
		// return;
		return;
	}
	// if(VR_Hand_Thing(xPlayer, xHand) != world || (VR_Hand_IsBusyKind(was) && was != xKind))
	if (xHand == qk::cVR_OffHand)
	{
		ternary_77507 = E (xPlayer)->offhand_held.ofs ();
	}
	else
	{
		ternary_77507 = E (xPlayer)->mainhand_held.ofs ();
	}
	if (ternary_77507 != G->world.ofs () || ((was >= 6.0f) && (was != xKind)))
	{
		// bprint(sprintf("handslot: clash: %s hand busy (kind %g, %s) while kind %g\n", xHand == cVR_OffHand ? "off" : "main",
		if (xHand == qk::cVR_OffHand)
		{
			ternary_77508 = qstr::off.id ();
		}
		else
		{
			ternary_77508 = qstr::main.id ();
			// xKind, xWhy, was));
		}
		bi::bprint (bi::sprintf (qstr::handslot_clash_s_hand_busy_kind, ternary_77508, xKind, xWhy, was));
		// if(VR_Hand_Thing(xPlayer, xHand) != world)
		if (xHand == qk::cVR_OffHand)
		{
			ternary_77509 = E (xPlayer)->offhand_held.ofs ();
		}
		else
		{
			ternary_77509 = E (xPlayer)->mainhand_held.ofs ();
		}
		if (ternary_77509 != G->world.ofs ())
		{
			// return;
			return;
		}
		// if(cvar_hget(cvarh_vr_debug_carry) >= 2)
	}
	t0 = qbi::cvar_hget (G->cvarh_vr_debug_carry) >= 2.0f;
	if (t0)
	{
		// bprint(sprintf("handslot: %s hand busy (kind %g, %s)\n", xHand == cVR_OffHand ? "off" : "main", xKind, xWhy));
		if (xHand == qk::cVR_OffHand)
		{
			ternary_77510 = qstr::off.id ();
		}
		else
		{
			ternary_77510 = qstr::main.id ();
		}
		bi::bprint (bi::sprintf (qstr::handslot_s_hand_busy_kind_g, ternary_77510, xKind, xWhy));
	}
	// VR_Hand_Set(xPlayer, xHand, world, xKind);
	qc::VR_Hand_Set (xPlayer, xHand, G->world, xKind);
	// VR_Hand_SetBusyEnt(xPlayer, xHand, xEnt);
	qc::VR_Hand_SetBusyEnt (xPlayer, xHand, xEnt);
	// };
}

// vr_carry.qc:305
void VR_Hand_Unbusy (Ent xPlayer, float xHand, float xKind, Str xWhy)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Hand_Unbusy);
	float t1 = F (78431); // (read before written on a path: the VM's slot)
	float ternary;
	int ternary_77504, ternary_77505;
	bool t0;
	// if(VR_Hand_Kind(xPlayer, xHand) != xKind || VR_Hand_Thing(xPlayer, xHand) != world)
	if (xHand == qk::cVR_OffHand)
	{
		ternary = E (xPlayer)->vr_hold_kind_off;
	}
	else
	{
		ternary = E (xPlayer)->vr_hold_kind_main;
	}
	t0 = ternary != xKind;
	if (!t0)
	{
		if (xHand == qk::cVR_OffHand)
		{
			ternary_77504 = E (xPlayer)->offhand_held.ofs ();
		}
		else
		{
			ternary_77504 = E (xPlayer)->mainhand_held.ofs ();
		}
		t1 = ternary_77504 != G->world.ofs ();
	}
	if (t0 || t1)
	{
		// return;
		return;
	}
	// if(cvar_hget(cvarh_vr_debug_carry) >= 2)
	t0 = qbi::cvar_hget (G->cvarh_vr_debug_carry) >= 2.0f;
	if (t0)
	{
		// bprint(sprintf("handslot: %s hand free (kind %g, %s)\n", xHand == cVR_OffHand ? "off" : "main", xKind, xWhy));
		if (xHand == qk::cVR_OffHand)
		{
			ternary_77505 = qstr::off.id ();
		}
		else
		{
			ternary_77505 = qstr::main.id ();
		}
		bi::bprint (bi::sprintf (qstr::handslot_s_hand_free_kind_g, ternary_77505, xKind, xWhy));
	}
	// VR_Hand_Set(xPlayer, xHand, world, VR_HOLD_NONE);
	qc::VR_Hand_Set (xPlayer, xHand, G->world, qk::VR_HOLD_NONE);
	// VR_Hand_SetBusyEnt(xPlayer, xHand, world);
	qc::VR_Hand_SetBusyEnt (xPlayer, xHand, G->world);
	// };
}

// vr_carry.qc:322
void VR_Hand_DeriveHand (Ent xPlayer, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Hand_DeriveHand);
	float t3 = F (78454); // (read before written on a path: the VM's slot)
	float foe, ternary, lamp, ternary_77504, k, ternary_77506, want, ternary_77509, ternary_77510, t2;
	int ternary_77507;
	// float foe = (xPlayer.vr_foegrab_hands & (xHand == cVR_MainHand ? 2 : 1)) != 0;
	t2 = E (xPlayer)->vr_foegrab_hands;
	if (xHand == qk::cVR_MainHand)
	{
		ternary = 2.0f;
	}
	else
	{
		ternary = 1.0f;
	}
	foe = (float)((int)t2 & (int)ternary) != 0.0f;
	// float lamp = VRHasBit(xPlayer.vrbits0, xHand == cVR_MainHand ? QVR_VRBITS0_MAINHAND_BUSY : QVR_VRBITS0_OFFHAND_BUSY);
	if (xHand == qk::cVR_MainHand)
	{
		ternary_77504 = qk::QVR_VRBITS0_MAINHAND_BUSY;
	}
	else
	{
		ternary_77504 = qk::QVR_VRBITS0_OFFHAND_BUSY;
	}
	lamp = !(!(float)((int)E (xPlayer)->vrbits0 & (int)ternary_77504));
	// float k = VR_Hand_Kind(xPlayer, xHand);
	if (xHand == qk::cVR_OffHand)
	{
		ternary_77506 = E (xPlayer)->vr_hold_kind_off;
	}
	else
	{
		ternary_77506 = E (xPlayer)->vr_hold_kind_main;
	}
	k = ternary_77506;
	// The lighter changes hands at contact, before this move's swap impulse.
	// Keep the incoming hand's carried entity until VR_FlatSwapHands moves
	// it across, then derive this hand's new reservation there.
	if (lamp && !foe && (xHand == qk::cVR_OffHand ? xPlayer->offhand_held : xPlayer->mainhand_held) &&
	    qc::flatLighterIn (xPlayer, xHand))
		return;
	// if(foe && lamp)
	if (foe && lamp)
	{
		// bprint(sprintf("handslot: clash: %s hand holds an enemy and the flashlight\n", xHand == cVR_OffHand ? "off" : "main"));
		if (xHand == qk::cVR_OffHand)
		{
			ternary_77507 = qstr::off.id ();
		}
		else
		{
			ternary_77507 = qstr::main.id ();
		}
		bi::bprint (bi::sprintf (qstr::handslot_clash_s_hand_holds_an, ternary_77507));
	}
	// float want = foe ? VR_HOLD_FOE : lamp ? VR_HOLD_FLASHLIGHT : VR_HOLD_NONE;
	if (foe != 0.0f)
	{
		ternary_77509 = qk::VR_HOLD_FOE;
	}
	else
	{
		if (lamp != 0.0f)
		{
			ternary_77510 = qk::VR_HOLD_FLASHLIGHT;
		}
		else
		{
			ternary_77510 = 0.0f;
		}
		ternary_77509 = ternary_77510;
	}
	want = ternary_77509;
	// if(want != VR_HOLD_NONE)
	if (want != qk::VR_HOLD_NONE)
	{
		// if(k != want && !(want == VR_HOLD_FOE && k == VR_HOLD_RAGDOLL))
		t2 = k != want;
		if (QI (t2))
		{
			t3 = !((want == qk::VR_HOLD_FOE) && (k == qk::VR_HOLD_RAGDOLL));
		}
		if (!(t2 && t3))
		{
			return;
		}
		// if(k == VR_HOLD_FOE || k == VR_HOLD_FLASHLIGHT)
		if ((k == qk::VR_HOLD_FOE) || (k == qk::VR_HOLD_FLASHLIGHT))
		{
			// VR_Hand_Unbusy(xPlayer, xHand, k, "the engine"); // (the one engine kind for the other: no clash)
			qc::VR_Hand_Unbusy (xPlayer, xHand, k, qstr::the_engine);
		}
		// VR_Hand_Busy(xPlayer, xHand, want, world, "the engine");
		qc::VR_Hand_Busy (xPlayer, xHand, want, G->world, qstr::the_engine);
		// };
		return;
	}
	// else if(k == VR_HOLD_FOE || k == VR_HOLD_FLASHLIGHT)
	if ((k == qk::VR_HOLD_FOE) || (k == qk::VR_HOLD_FLASHLIGHT))
	{
		// VR_Hand_Unbusy(xPlayer, xHand, k, "the engine");
		qc::VR_Hand_Unbusy (xPlayer, xHand, k, qstr::the_engine);
	}
	// };
}

// vr_carry.qc:358
float VR_Hand_HeldOff (Ent p, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Hand_HeldOff);
	float t5 = F (78458); // (read before written on a path: the VM's slot)
	float ternary, k, ternary_77503, t0;
	int t, ternary_77505, ternary_77506;
	// if(VRHasBit(p.vrbits0, xHand == cVR_MainHand ? QVR_VRBITS0_MAINHAND_CLIMBING : QVR_VRBITS0_OFFHAND_CLIMBING))
	if (xHand == qk::cVR_MainHand)
	{
		ternary = qk::QVR_VRBITS0_MAINHAND_CLIMBING;
	}
	else
	{
		ternary = qk::QVR_VRBITS0_OFFHAND_CLIMBING;
	}
	if (!((!(float)((int)E (p)->vrbits0 & (int)ternary)) != 0.0f))
	{
		// return TRUE; // drawn on its hold (vr_climb.cpp)
		return 1.0f;
	}
	// float k = VR_Hand_Kind(p, xHand);
	if (xHand == qk::cVR_OffHand)
	{
		ternary_77503 = E (p)->vr_hold_kind_off;
	}
	else
	{
		ternary_77503 = E (p)->vr_hold_kind_main;
	}
	k = ternary_77503;
	// if(k == VR_HOLD_FOE || k == VR_HOLD_RAGDOLL || k == VR_HOLD_TUG || k == VR_HOLD_SSGGRIP || k == VR_HOLD_EMBED || k == VR_HOLD_DRAG)
	t0 = (k == qk::VR_HOLD_FOE) || (k == qk::VR_HOLD_RAGDOLL);
	t0 = t0 || (k == qk::VR_HOLD_TUG);
	t0 = t0 || (k == qk::VR_HOLD_SSGGRIP);
	t0 = t0 || (k == qk::VR_HOLD_EMBED);
	if (t0 || (k == qk::VR_HOLD_DRAG))
	{
		// return TRUE; // drawn on the spot it holds (vr_foegrab.cpp, the limb or the dragged prop: vr_view_hands.cpp limbDrawnHand), on the gun, on the blade
		return 1.0f;
	}
	// entity t = VR_Hand_Thing(p, xHand);
	if (xHand == qk::cVR_OffHand)
	{
		ternary_77505 = E (p)->offhand_held.ofs ();
	}
	else
	{
		ternary_77505 = E (p)->mainhand_held.ofs ();
	}
	t = ternary_77505;
	// return t != world && t == VR_Hand_Thing(p, VRGetOtherHand(xHand)); // drawn on its grip on it (vr_held.cpp drawnHand)
	t0 = t != G->world.ofs ();
	if (QI (t0))
	{
		if (((0.0f * (xHand != qk::cVR_OffHand)) + (xHand == qk::cVR_OffHand)) == 0.0f)
		{
			ternary_77506 = E (p)->offhand_held.ofs ();
		}
		else
		{
			ternary_77506 = E (p)->mainhand_held.ofs ();
		}
		t5 = t == ternary_77506;
	}
	return t0 && t5;
}

// vr_carry.qc:376
void VR_Hand_Derive (Ent xPlayer)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Hand_Derive);
	float heldOff, ternary, ternary_77502, t0;
	// VR_Hand_DeriveHand(xPlayer, cVR_OffHand);
	qc::VR_Hand_DeriveHand (xPlayer, qk::cVR_OffHand);
	// VR_Hand_DeriveHand(xPlayer, cVR_MainHand);
	qc::VR_Hand_DeriveHand (xPlayer, qk::cVR_MainHand);
	// VR_Embed_Derive(xPlayer);
	qc::VR_Embed_Derive (xPlayer);
	// VR_PropFire_HudFrame(xPlayer); // (after the blades: the props the hands drive, the HUD's readouts on them)
	qc::VR_PropFire_HudFrame (xPlayer);
	// float heldOff = (VR_Hand_HeldOff(xPlayer, cVR_OffHand) ? 1 : 0) + (VR_Hand_HeldOff(xPlayer, cVR_MainHand) ? 2 : 0);
	t0 = qc::VR_Hand_HeldOff (xPlayer, 0.0f) != 0.0f;
	if (QI (t0))
	{
		ternary = 1.0f;
	}
	else
	{
		ternary = 0.0f;
	}
	t0 = qc::VR_Hand_HeldOff (xPlayer, qk::cVR_MainHand) != 0.0f;
	if (QI (t0))
	{
		ternary_77502 = 2.0f;
	}
	else
	{
		ternary_77502 = 0.0f;
	}
	heldOff = ternary + ternary_77502;
	// if(heldOff != xPlayer.vr_hand_heldoff)
	if (heldOff != E (xPlayer)->vr_hand_heldoff)
	{
		// xPlayer.vr_hold_kind_off, xPlayer.vr_hold_kind_main));
		bi::dprint (
		    bi::sprintf (qstr::handslot_held_off_g_1_the, heldOff, E (xPlayer)->vr_hold_kind_off, E (xPlayer)->vr_hold_kind_main));
	}
	// xPlayer.vr_hand_heldoff = heldOff;
	xPlayer.set (&qfields::vr_hand_heldoff, heldOff);
	// };
}

// vr_carry.qc:398
float VR_Hand_BusyHolds (Ent xPlayer, float xHand, float xKind)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Hand_BusyHolds);
	float t0;
	int e, ternary;
	// entity e = VR_Hand_BusyEnt(xPlayer, xHand);
	if (xHand == qk::cVR_OffHand)
	{
		ternary = E (xPlayer)->vr_hold_ent_off.ofs ();
	}
	else
	{
		ternary = E (xPlayer)->vr_hold_ent_main.ofs ();
	}
	e = ternary;
	// if(xKind == VR_HOLD_TUG)
	if (xKind == qk::VR_HOLD_TUG)
	{
		// return VR_AxeStick_TuggedBy(e, xPlayer, xHand);
		return qc::VR_AxeStick_TuggedBy (Ent (e), xPlayer, xHand);
	}
	// if(xKind == VR_HOLD_EMBED)
	if (xKind == qk::VR_HOLD_EMBED)
	{
		// return VR_Embed_HeldBy(e, xPlayer, xHand);
		return qc::VR_Embed_HeldBy (Ent (e), xPlayer, xHand);
	}
	// if(xKind == VR_HOLD_DRAG)
	if (xKind == qk::VR_HOLD_DRAG)
	{
		// return VR_FlatGrab_DragHeldBy(e, xPlayer, xHand);
		return qc::VR_FlatGrab_DragHeldBy (Ent (e), xPlayer, xHand);
	}
	// if(xKind == VR_HOLD_SSGGRIP)
	if (xKind == qk::VR_HOLD_SSGGRIP)
	{
		// return xPlayer.health > 0 && VR_Reload_SsgBreaks(xPlayer, VRGetOtherHand(xHand));
		t0 = E (xPlayer)->health > 0.0f;
		if (QI (t0))
		{
			F (OFS_RETURN) = qc::VR_Reload_SsgBreaks (xPlayer,
			                                          (0.0f * (xHand != qk::cVR_OffHand)) + (xHand == qk::cVR_OffHand));
		}
		return t0 && F (OFS_RETURN);
	}
	// return TRUE;
	return 1.0f;
}

// vr_carry.qc:421
void VR_Hand_ReleaseThing (Ent xPlayer, Ent xThing, Str xWhy)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Hand_ReleaseThing);
	// if(xPlayer.mainhand_held == xThing)
	if (E (xPlayer)->mainhand_held == xThing)
	{
		// VR_Hand_Release(xPlayer, cVR_MainHand, xWhy);
		qc::VR_Hand_Release (xPlayer, qk::cVR_MainHand, xWhy);
	}
	// if(xPlayer.offhand_held == xThing)
	if (E (xPlayer)->offhand_held == xThing)
	{
		// VR_Hand_Release(xPlayer, cVR_OffHand, xWhy);
		qc::VR_Hand_Release (xPlayer, qk::cVR_OffHand, xWhy);
	}
	// };
}

// vr_carry.qc:436
void VR_Hand_RekindHand (Ent xPlayer, float xHand, Ent xThing)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Hand_RekindHand);
	float t1 = F (78460); // (read before written on a path: the VM's slot)
	float want, ternary_77504, ternary_77506;
	int ternary, ternary_77505;
	bool t0;
	// float want = VR_Hand_KindOf(xThing);
	want = qc::VR_Hand_KindOf (xThing);
	// if(VR_Hand_Thing(xPlayer, xHand) != xThing || VR_Hand_Kind(xPlayer, xHand) == want)
	if (xHand == qk::cVR_OffHand)
	{
		ternary = E (xPlayer)->offhand_held.ofs ();
	}
	else
	{
		ternary = E (xPlayer)->mainhand_held.ofs ();
	}
	t0 = ternary != xThing.ofs ();
	if (!t0)
	{
		if (xHand == qk::cVR_OffHand)
		{
			ternary_77504 = E (xPlayer)->vr_hold_kind_off;
		}
		else
		{
			ternary_77504 = E (xPlayer)->vr_hold_kind_main;
		}
		t1 = ternary_77504 == want;
	}
	if (t0 || t1)
	{
		// return;
		return;
	}
	// if(cvar_hget(cvarh_vr_debug_carry) >= 2)
	t0 = qbi::cvar_hget (G->cvarh_vr_debug_carry) >= 2.0f;
	if (t0)
	{
		// bprint(sprintf("handslot: %s hand's %s now kind %g (was %g)\n", xHand == cVR_OffHand ? "off" : "main",
		if (xHand == qk::cVR_OffHand)
		{
			ternary_77505 = qstr::off.id ();
		}
		else
		{
			ternary_77505 = qstr::main.id ();
			// xThing.classname, want, VR_Hand_Kind(xPlayer, xHand)));
		}
		if (xHand == qk::cVR_OffHand)
		{
			ternary_77506 = E (xPlayer)->vr_hold_kind_off;
		}
		else
		{
			ternary_77506 = E (xPlayer)->vr_hold_kind_main;
		}
		bi::bprint (
		    bi::sprintf (qstr::handslot_s_hand_s_s_now, ternary_77505, E (xThing)->classname.bits (), want, ternary_77506));
	}
	// VR_Hand_Take(xPlayer, xHand, xThing);
	qc::VR_Hand_Take (xPlayer, xHand, xThing);
	// };
}

// vr_carry.qc:451
void VR_Hand_Rekind (Ent xThing)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Hand_Rekind);
	int p;
	// entity p = xThing.carry_player;
	p = E (xThing)->carry_player.ofs ();
	// if(p != world)
	if (p != G->world.ofs ())
	{
		// VR_Hand_RekindHand(p, cVR_OffHand, xThing);
		qc::VR_Hand_RekindHand (Ent (p), qk::cVR_OffHand, xThing);
		// VR_Hand_RekindHand(p, cVR_MainHand, xThing);
		qc::VR_Hand_RekindHand (Ent (p), qk::cVR_MainHand, xThing);
	}
	// };
}

// vr_carry.qc:463
void VR_Hand_Check (Ent xPlayer, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Hand_Check);
	float want, k, ternary_77505, ternary_77508, t0;
	int t, ternary, ternary_77506, ternary_77507;
	// entity t = VR_Hand_Thing(xPlayer, xHand);
	if (xHand == qk::cVR_OffHand)
	{
		ternary = E (xPlayer)->offhand_held.ofs ();
	}
	else
	{
		ternary = E (xPlayer)->mainhand_held.ofs ();
	}
	t = ternary;
	// float want = VR_Hand_KindOf(t);
	want = qc::VR_Hand_KindOf (Ent (t));
	// float k = VR_Hand_Kind(xPlayer, xHand);
	if (xHand == qk::cVR_OffHand)
	{
		ternary_77505 = E (xPlayer)->vr_hold_kind_off;
	}
	else
	{
		ternary_77505 = E (xPlayer)->vr_hold_kind_main;
	}
	k = ternary_77505;
	// if(t == world && VR_Hand_IsBusyKind(k))
	if ((t == G->world.ofs ()) && (k >= 6.0f))
	{
		// if(!VR_Hand_BusyHolds(xPlayer, xHand, k))
		t0 = qc::VR_Hand_BusyHolds (xPlayer, xHand, k);
		if (!QI (t0))
		{
			// bprint(sprintf("handslot: stale: %s hand busy (kind %g) no longer\n", xHand == cVR_OffHand ? "off" : "main", k));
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
			// VR_Hand_Unbusy(xPlayer, xHand, k, "stale");
			qc::VR_Hand_Unbusy (xPlayer, xHand, k, qstr::stale);
		}
		// return;
		return;
	}
	// if(k != want)
	if (k != want)
	{
		// bprint(sprintf("handslot: mismatch: %s hand holds %s, kind %g, its kind %g\n", xHand == cVR_OffHand ? "off" : "main",
		if (xHand == qk::cVR_OffHand)
		{
			ternary_77507 = qstr::off.id ();
		}
		else
		{
			ternary_77507 = qstr::main.id ();
			// t.classname, VR_Hand_Kind(xPlayer, xHand), want));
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
		// VR_Hand_Set(xPlayer, xHand, t, want);
		qc::VR_Hand_Set (xPlayer, xHand, Ent (t), want);
	}
	// };
}

// vr_carry.qc:485
void VR_Hand_Frame (Ent xPlayer)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Hand_Frame);
	// VR_Hand_Check(xPlayer, cVR_OffHand);
	qc::VR_Hand_Check (xPlayer, qk::cVR_OffHand);
	// VR_Hand_Check(xPlayer, cVR_MainHand);
	qc::VR_Hand_Check (xPlayer, qk::cVR_MainHand);
	// };
}

// vr_carry.qc:491
float VR_Carry_IsHolding (Ent xPlayer, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Carry_IsHolding);
	// return VR_Carry_Held(xPlayer, xHand) != world;
	I (OFS_RETURN) = qc::VR_Carry_Held (xPlayer, xHand).ofs ();
	return I (OFS_RETURN) != G->world.ofs ();
}

// vr_carry.qc:497
void VR_Carry_Loose (Ent xBox)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Carry_Loose);
	float ternary, ternary_77501;
	int t0;
	// if(xBox.carry_player != world)
	if (E (xBox)->carry_player != G->world)
	{
		// xBox.carry_letgo = xBox.carry_player;
		xBox.set (&qfields::carry_letgo, E (xBox)->carry_player);
		// xBox.carry_letgo_time = time;
		xBox.set (&qfields::carry_letgo_time, G->time);
	}
	// xBox.carry_player = world;
	xBox.set (&qfields::carry_player, G->world);
	// xBox.carry_2h = FALSE;
	xBox.set (&qfields::carry_2h, 0.0f);
	// xBox.movetype = MOVETYPE_TOSS;
	xBox.set (&qfields::movetype, qk::MOVETYPE_TOSS);
	// xBox.solid = xBox.carry_solid ? xBox.carry_solid : SOLID_NOT_BUT_TOUCHABLE;
	if (E (xBox)->carry_solid != 0.0f)
	{
		ternary = E (xBox)->carry_solid;
	}
	else
	{
		ternary = qk::SOLID_NOT_BUT_TOUCHABLE;
	}
	xBox.set (&qfields::solid, ternary);
	// xBox.vr_rigid = xBox.carry_rigid ? xBox.carry_rigid : 1;
	if (E (xBox)->carry_rigid != 0.0f)
	{
		ternary_77501 = E (xBox)->carry_rigid;
	}
	else
	{
		ternary_77501 = 1.0f;
	}
	xBox.set (&qfields::vr_rigid, ternary_77501);
	// xBox.flags = xBox.flags - (xBox.flags & FL_ONGROUND);
	t0 = QI (E (xBox)->flags - (float)((int)E (xBox)->flags & (int)qk::FL_ONGROUND));
	xBox.set (&qfields::flags, QF (t0));
	// if(xBox.carry_rigid == 2)
	if (E (xBox)->carry_rigid == 2.0f)
	{
		// xBox.owner = world;
		xBox.set (&qfields::owner, G->world);
	}
	// setorigin(xBox, xBox.origin);
	bi::setorigin (xBox, E (xBox)->origin);
	// };
}

// vr_carry.qc:520
void VR_Carry_Forget (Ent xBox)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Carry_Forget);
	int p;
	// entity p = xBox.carry_player;
	p = E (xBox)->carry_player.ofs ();
	// if(p == world)
	if (p == G->world.ofs ())
	{
		// return;
		return;
	}
	// VR_Hand_ReleaseThing(p, xBox, "forget");
	qc::VR_Hand_ReleaseThing (Ent (p), xBox, qstr::forget);
	// xBox.carry_player = world;
	xBox.set (&qfields::carry_player, G->world);
	// xBox.carry_2h = FALSE;
	xBox.set (&qfields::carry_2h, 0.0f);
	// };
}

// vr_carry.qc:536
float VR_Carry_PunchMult (Ent xPlayer, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Carry_PunchMult);
	float ternary;
	// return VR_Carry_Held(xPlayer, xHand) == world ? 1 : cvar_hget(cvarh_vr_carry_melee_mult);
	I (OFS_RETURN) = qc::VR_Carry_Held (xPlayer, xHand).ofs ();
	if (I (OFS_RETURN) == G->world.ofs ())
	{
		ternary = 1.0f;
		return ternary;
	}
	ternary = qbi::cvar_hget (G->cvarh_vr_carry_melee_mult);
	return ternary;
}

// vr_carry.qc:548
float VR_Carry_BodyPushes (Ent xPlayer, float xHand, Ent xBox)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Carry_BodyPushes);
	float t8, t9;
	// if(xBox.vr_rigid != 1 || !xPlayer.ishuman || !VRHandsTracked(xPlayer))
	if ((E (xBox)->vr_rigid != 1.0f || !E (xPlayer)->ishuman) ||
	    !(!(!(float)((int)E (xPlayer)->vrbits0 & (int)qk::QVR_VRBITS0_HANDSTRACKED))))
	{
		// return FALSE;
		return 0.0f;
	}
	// if(VRIsHandWeaponless(xPlayer, xHand))
	if ((((E (xPlayer)->weapon * (xHand != qk::cVR_OffHand)) + (E (xPlayer)->weapon2 * (xHand == qk::cVR_OffHand))) ==
	     0.0f) != 0.0f)
	{
		// return cvar_hget(cvarh_vr_box3d_hand_props) && xBox.model != "progs/grenade.mdl" && xBox.model != "progs/mervup.mdl" &&
		t8 = qbi::cvar_hget (G->cvarh_vr_box3d_hand_props);
		t9 = t8 != 0.0f;
		if (QI (t9))
		{
			t9 = QCPP_SNE (E (xBox)->model, qstr::progs_grenade_mdl);
		}
		t8 = t8 && t9;
		if (QI (t8))
		{
			t9 = QCPP_SNE (E (xBox)->model, qstr::progs_mervup_mdl);
		}
		t8 = t8 && t9;
		if (QI (t8))
		{
			// xBox.model != "progs/proxbomb.mdl";
			t9 = QCPP_SNE (E (xBox)->model, qstr::progs_proxbomb_mdl);
		}
		return t8 && t9;
	}
	// return cvar_hget(cvarh_vr_box3d_weapon_push) != 0;
	t8 = qbi::cvar_hget (G->cvarh_vr_box3d_weapon_push) != 0.0f;
	return t8;
}

// vr_carry.qc:563
float VR_Carry_Hanging (Ent xBox)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Carry_Hanging);
	float t0, t1;
	// return xBox.vr_pickup_obj && xBox.vr_wear_floats && xBox.movetype == MOVETYPE_NONE && !xBox.vr_rigid &&
	t0 = E (xBox)->vr_pickup_obj;
	t1 = E (xBox)->vr_wear_floats;
	t0 = t0 && t1;
	if (QI (t0))
	{
		t1 = E (xBox)->movetype == qk::MOVETYPE_NONE;
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		t1 = !E (xBox)->vr_rigid;
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		// xBox.carry_player == world;
		t1 = E (xBox)->carry_player == G->world;
	}
	return t0 && t1;
}

// vr_carry.qc:574
float VR_Carry_FloatGrace (Ent xPlayer, float xHand, Ent xBox)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Carry_FloatGrace);
	float t4 = F (77519); // (read before written on a path: the VM's slot)
	float from, ternary, speed, t0;
	int ternary_77505;
	// if(!VR_Carry_Hanging(xBox) || !xPlayer.ishuman ||
	t0 = !qc::VR_Carry_Hanging (xBox) || !E (xPlayer)->ishuman;
	if (!QI (t0))
	{
		// !VRHandsTracked(xPlayer) || !VRIsHandEmpty(xPlayer, xHand))
		t4 = !(!(!(float)((int)E (xPlayer)->vrbits0 & (int)qk::QVR_VRBITS0_HANDSTRACKED)));
	}
	if ((t0 || t4) || !qc::VRIsHandEmpty (xPlayer, xHand))
	{
		// return FALSE;
		return 0.0f;
	}
	// if(xBox.carry_grace_player != xPlayer)
	if (E (xBox)->carry_grace_player != xPlayer)
	{
		// xBox.carry_grace_player = xPlayer;
		xBox.set (&qfields::carry_grace_player, xPlayer);
		// xBox.carry_grace_from_off = 0;
		xBox.set (&qfields::carry_grace_from_off, 0.0f);
		// xBox.carry_grace_from_main = 0;
		xBox.set (&qfields::carry_grace_from_main, 0.0f);
	}
	// float from = xHand == cVR_OffHand ? xBox.carry_grace_from_off : xBox.carry_grace_from_main;
	if (xHand == qk::cVR_OffHand)
	{
		ternary = E (xBox)->carry_grace_from_off;
	}
	else
	{
		ternary = E (xBox)->carry_grace_from_main;
	}
	from = ternary;
	// float speed = vlen(VRGetEntHandVel(xPlayer, xHand));
	speed = qbi::vlen ((E (xPlayer)->handvel * float (xHand != qk::cVR_OffHand)) +
	                   (E (xPlayer)->offhandvel * float (xHand == qk::cVR_OffHand)));
	// if(!from)
	if (!QI (from))
	{
		// from = time;
		from = G->time;
		// if(xHand == cVR_OffHand)
		if (xHand == qk::cVR_OffHand)
		{
			// xBox.carry_grace_from_off = from;
			xBox.set (&qfields::carry_grace_from_off, from);
			// else
			// xBox.carry_grace_from_main = from;
		}
		else
		{
			xBox.set (&qfields::carry_grace_from_main, from);
			// xHand == cVR_OffHand ? "off" : "main", speed));
		}
		if (xHand == qk::cVR_OffHand)
		{
			ternary_77505 = qstr::off.id ();
		}
		else
		{
			ternary_77505 = qstr::main.id ();
		}
		bi::dprint (
		    bi::sprintf (qstr::floatgrab_2f_s_s_reached_by, G->time, E (xBox)->classname.bits (), ternary_77505, speed));
	}
	// if(speed > cvar_hget(cvarh_vr_pickup_float_grace_swat))
	t4 = speed > qbi::cvar_hget (G->cvarh_vr_pickup_float_grace_swat);
	if (QI (t4))
	{
		// return FALSE; // a swat
		return 0.0f;
	}
	// return time - from < cvar_hget(cvarh_vr_pickup_float_grace_time);
	t4 = G->time - from;
	t4 = t4 < qbi::cvar_hget (G->cvarh_vr_pickup_float_grace_time);
	return t4;
}

// vr_carry.qc:620
float VR_Carry_FloatGraceGrip (Ent xPlayer, float xHand, Ent xBox)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Carry_FloatGraceGrip);
	float from, ternary, pressed, t0, t4, t5;
	int t1 = I (77506); // (read before written on a path: the VM's slot)
	// if(!VR_Carry_Hanging(xBox) || xBox.carry_grace_player != xPlayer ||
	t0 = !qc::VR_Carry_Hanging (xBox);
	if (!QI (t0))
	{
		t1 = QI (E (xBox)->carry_grace_player != xPlayer);
	}
	t0 = t0 || QF (t1);
	if (!QI (t0))
	{
		// !VR_HandGrabUtil_IsHandGrabbing(xPlayer, xHand))
		t1 = QI (!(((!(!(float)((int)E (xPlayer)->vrbits0 & (int)qk::QVR_VRBITS0_MAINHAND_GRABBING))) *
		            (xHand != qk::cVR_OffHand)) +
		           ((!(!(float)((int)E (xPlayer)->vrbits0 & (int)qk::QVR_VRBITS0_OFFHAND_GRABBING))) *
		            (xHand == qk::cVR_OffHand))));
	}
	if (t0 || QF (t1))
	{
		// return FALSE;
		return 0.0f;
	}
	// float from = xHand == cVR_OffHand ? xBox.carry_grace_from_off : xBox.carry_grace_from_main;
	if (xHand == qk::cVR_OffHand)
	{
		ternary = E (xBox)->carry_grace_from_off;
	}
	else
	{
		ternary = E (xBox)->carry_grace_from_main;
	}
	from = ternary;
	// if(!from)
	if (!QI (from))
	{
		// return FALSE;
		return 0.0f;
	}
	// float pressed = VR_HandGrabUtil_Impl_GetLastGrabTime(xPlayer, xHand);
	pressed = (E (xPlayer)->mainhand_lastgrabtime * (xHand != qk::cVR_OffHand)) +
	          (E (xPlayer)->offhand_lastgrabtime * (xHand == qk::cVR_OffHand));
	// if(!VR_HandGrabUtil_IsHandPrevGrabbing(xPlayer, xHand))
	t5 = (float)((int)E (xPlayer)->vrbits0 & (int)qk::QVR_VRBITS0_MAINHAND_PREVGRABBING);
	if (!QI (((!(!t5)) * (xHand != qk::cVR_OffHand)) +
	         ((!(!(float)((int)E (xPlayer)->vrbits0 & (int)qk::QVR_VRBITS0_OFFHAND_PREVGRABBING))) *
	          (xHand == qk::cVR_OffHand))))
	{
		// pressed = time; // pressed this frame (its time is recorded after the touches)
		pressed = G->time;
	}
	// return pressed >= from - VR_CARRY_GRIP_WINDOW && pressed <= from + cvar_hget(cvarh_vr_pickup_float_grace_time);
	t4 = pressed >= (from - qk::VR_CARRY_GRIP_WINDOW);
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
	float t1 = F (78482); // (read before written on a path: the VM's slot)
	float r, t0;
	int p;
	glm::vec3 v4, v7;
	// entity p = xBox.carry_grace_player;
	p = E (xBox)->carry_grace_player.ofs ();
	// if(p == world || (!xBox.carry_grace_from_off && !xBox.carry_grace_from_main))
	if (p == G->world.ofs () || (!E (xBox)->carry_grace_from_off && !E (xBox)->carry_grace_from_main))
	{
		// return;
		return;
	}
	// float r = max(vlen(xBox.mins), vlen(xBox.maxs)) + 8;
	t0 = qbi::vlen (E (xBox)->mins);
	r = qbi::max_ (t0, qbi::vlen (E (xBox)->maxs)) + 8.0f;
	// if(xBox.carry_grace_from_off && vlen(VRGetEntHandPos(p, cVR_OffHand) - xBox.origin) > r)
	t0 = E (xBox)->carry_grace_from_off;
	t1 = t0 != 0.0f;
	if (QI (t1))
	{
		v4 = (E (p)->handpos * 0.0f) + (E (p)->offhandpos * 1.0f);
		t1 = qbi::vlen (v4 - E (xBox)->origin) > r;
	}
	if (t0 && t1)
	{
		// xBox.carry_grace_from_off = 0;
		xBox.set (&qfields::carry_grace_from_off, 0.0f);
	}
	// if(xBox.carry_grace_from_main && vlen(VRGetEntHandPos(p, cVR_MainHand) - xBox.origin) > r)
	t0 = E (xBox)->carry_grace_from_main;
	t1 = t0 != 0.0f;
	if (QI (t1))
	{
		v7 = (E (p)->handpos * 1.0f) + (E (p)->offhandpos * 0.0f);
		t1 = qbi::vlen (v7 - E (xBox)->origin) > r;
	}
	if (t0 && t1)
	{
		// xBox.carry_grace_from_main = 0;
		xBox.set (&qfields::carry_grace_from_main, 0.0f);
	}
	// };
}

// vr_carry.qc:662
void VR_Carry_Nudge (Ent xPlayer, float xHand, Ent xBox)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Carry_Nudge);
	float t17 = F (77562); // (read before written on a path: the VM's slot)
	float speed, pushMass, along, t0, t2, t3, t6, t14, t18;
	int t1 = I (77519); // (read before written on a path: the VM's slot)
	int ternary, ternary_77503, ternary_77504, ternary_77515, ternary_77516;
	glm::vec3 v, d, v6, v7, v15;
	// if(time < xBox.carry_nudgetime || xBox.carry_player != world)
	t0 = G->time < E (xBox)->carry_nudgetime;
	if (!QI (t0))
	{
		t1 = QI (E (xBox)->carry_player != G->world);
	}
	if (t0 || QF (t1))
	{
		// return;
		return;
	}
	// if(VR_Carry_FloatGrace(xPlayer, xHand, xBox))
	t0 = qc::VR_Carry_FloatGrace (xPlayer, xHand, xBox) != 0.0f;
	if (QI (t0))
	{
		// return;
		return;
	}
	// if(VR_Throw_SparedBlows(xBox, xPlayer))
	t0 = qc::VR_Throw_SparedBlows (xBox, xPlayer) != 0.0f;
	if (QI (t0))
	{
		// return;
		return;
	}
	// if(VR_SmallGib_BlowSpared(xBox))
	t0 = qc::VR_SmallGib_BlowSpared (xBox) != 0.0f;
	if (QI (t0))
	{
		// if(VR_SmallGib_BlowBursts(xBox))
		t0 = qc::VR_SmallGib_BlowBursts (xBox) != 0.0f;
		if (QI (t0))
		{
			// VR_Gib_Struck(xPlayer, xHand, xBox);
			qc::VR_Gib_Struck (xPlayer, xHand, xBox);
			// if(cvar_hget(cvarh_vr_smallgibs_trace))
			t0 = qbi::cvar_hget (G->cvarh_vr_smallgibs_trace) != 0.0f;
			if (QI (t0))
			{
				// xBox.vr_sgib_id, time - xBox.vr_sgib, xHand == cVR_MainHand ? "main" : "off",
				t0 = G->time - E (xBox)->vr_sgib;
				if (xHand == qk::cVR_MainHand)
				{
					ternary = qstr::main.id ();
				}
				else
				{
					ternary = qstr::off.id ();
					// vlen(VRGetEntHandVel(xPlayer, xHand)), xBox.vr_gib ? "not burst" : "burst"));
				}
				t3 = qbi::vlen ((E (xPlayer)->handvel * float (xHand != qk::cVR_OffHand)) +
				                (E (xPlayer)->offhandvel * float (xHand == qk::cVR_OffHand)));
				if (E (xBox)->vr_gib != 0.0f)
				{
					ternary_77503 = qstr::not_burst.id ();
				}
				else
				{
					ternary_77503 = qstr::burst.id ();
				}
				bi::bprint (
				    bi::sprintf (qstr::sgibtrace_g_3f_s_struck_by, E (xBox)->vr_sgib_id, t0, ternary, t3, ternary_77503));
			}
			// return;
		}
		return;
	}
	// if(xBox.vr_gib)
	if (E (xBox)->vr_gib != 0.0f)
	{
		// VR_Gib_Struck(xPlayer, xHand, xBox);
		qc::VR_Gib_Struck (xPlayer, xHand, xBox);
		// if(xBox.vr_gib && xBox.vr_gib_hittime == time)
		t0 = E (xBox)->vr_gib;
		t2 = t0 != 0.0f;
		if (QI (t2))
		{
			t2 = E (xBox)->vr_gib_hittime == G->time;
		}
		if (t0 && t2)
		{
			// xBox.carry_nudgetime = time + 0.05;
			xBox.set (&qfields::carry_nudgetime, G->time + 0.0500000007f);
			// return; // bounced (not pushed as well)
			return;
		}
		// if(!xBox.vr_gib)
		if (!QI (E (xBox)->vr_gib))
		{
			// if(xBox.vr_sgib && cvar_hget(cvarh_vr_smallgibs_trace))
			t0 = E (xBox)->vr_sgib;
			if (t0 != 0.0f)
			{
				F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_smallgibs_trace);
			}
			if (t0 && F (OFS_RETURN))
			{
				// bprint(sprintf("sgibtrace: #%g %.3f s: struck by the %s hand: burst\n", xBox.vr_sgib_id, time - xBox.vr_sgib,
				t0 = G->time - E (xBox)->vr_sgib;
				// xHand == cVR_MainHand ? "main" : "off"));
				if (xHand == qk::cVR_MainHand)
				{
					ternary_77504 = qstr::main.id ();
				}
				else
				{
					ternary_77504 = qstr::off.id ();
				}
				bi::bprint (bi::sprintf (qstr::sgibtrace_g_3f_s_struck_by_2, E (xBox)->vr_sgib_id, t0, ternary_77504));
			}
			// return;
			return;
		}
		// if(xBox.vr_cratekind == 3)
	}
	if (E (xBox)->vr_cratekind == 3.0f)
	{
		// VR_CratePiece_Struck(xPlayer, xHand, xBox);
		qc::VR_CratePiece_Struck (xPlayer, xHand, xBox);
		// if(xBox.vr_cratekind != 3)
		if (E (xBox)->vr_cratekind != 3.0f)
		{
			// return;
			return;
		}
		// if(VR_Carry_BodyPushes(xPlayer, xHand, xBox))
	}
	t0 = qc::VR_Carry_BodyPushes (xPlayer, xHand, xBox) != 0.0f;
	if (QI (t0))
	{
		// return;
		return;
	}
	// vector v = VRGetEntHandVel(xPlayer, xHand) * VRMetersToUnits() * cvar_hget(cvarh_vr_carry_nudge);
	v7 = (E (xPlayer)->handvel * float (xHand != qk::cVR_OffHand)) +
	     (E (xPlayer)->offhandvel * float (xHand == qk::cVR_OffHand));
	v6 = v7 * qc::VRMetersToUnits ();
	v = v6 * qbi::cvar_hget (G->cvarh_vr_carry_nudge);
	// float speed = vlen(v);
	speed = qbi::vlen (v);
	// if(speed < 10)
	if (speed < 10.0f)
	{
		// return;
		return;
	}
	// float pushMass = cvar_hget(cvarh_vr_box3d_hand_mass);
	pushMass = qbi::cvar_hget (G->cvarh_vr_box3d_hand_mass);
	// if(!VRIsHandWeaponless(xPlayer, xHand))
	if (!(((E (xPlayer)->weapon * (xHand != qk::cVR_OffHand)) + (E (xPlayer)->weapon2 * (xHand == qk::cVR_OffHand))) == 0.0f))
	{
		// pushMass = max(0, cvar_hget(cvarh_vr_box3d_weapon_arm_mass)) +
		F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_box3d_weapon_arm_mass);
		// weaponvalue(WeaponIdToModel(VRGetEntWeapon(xPlayer, xHand), VRGetEntWeaponFlags(xPlayer, xHand)), "w_mass");
		t6 = qbi::max_ (0.0f, F (OFS_RETURN));
		t14 = (E (xPlayer)->weapon * (xHand != qk::cVR_OffHand)) + (E (xPlayer)->weapon2 * (xHand == qk::cVR_OffHand));
		t17 = xHand == qk::cVR_OffHand;
		pushMass = t6 +
		           bi::weaponvalue (Str (QI (qc::WeaponIdToModel (t14,
		                                                          (E (xPlayer)->weaponflags * (xHand != qk::cVR_OffHand)) +
		                                                              (E (xPlayer)->weaponflags2 * t17))
		                                         .bits ())),
		                            qstr::w_mass);
	}
	// if(xBox.vr_rigid == 2 && cvar_hget(cvarh_vr_box3d_press_back) &&
	t6 = E (xBox)->vr_rigid == 2.0f && qbi::cvar_hget (G->cvarh_vr_box3d_press_back);
	if (QI (t6))
	{
		// ((xBox.absmin + xBox.absmax) * 0.5 - VRGetEntHandPos(xPlayer, xHand)) * v <= 0)
		v6 = (E (xBox)->absmin + E (xBox)->absmax) * 0.5f;
		t17 = qdot (v6 - ((E (xPlayer)->handpos * float (xHand != qk::cVR_OffHand)) +
		                  (E (xPlayer)->offhandpos * float (xHand == qk::cVR_OffHand))),
		            v) <= 0.0f;
	}
	if (t6 && t17)
	{
		// return;
		return;
	}
	// if(xBox.vr_rigid == 2 && physicspush(xBox, VRGetEntHandPos(xPlayer, xHand), v, pushMass))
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
		// xBox.carry_nudgetime = time + 0.05;
		xBox.set (&qfields::carry_nudgetime, G->time + 0.0500000007f);
		// if(xPlayer.ishuman)
		if (E (xPlayer)->ishuman != 0.0f)
		{
			// entity pushSelf = self;
			// self = xPlayer;
			const SelfScope selfScope (xPlayer);
			// VR_Haptic_SoftKnock(xHand);
			qc::VR_Haptic_SoftKnock (xHand);
			// self = pushSelf;
		}
		// return;
		return;
	}
	// vector d = v * (1 / speed);
	d = v * (1.0f / speed);
	// float along = xBox.velocity * d;
	along = qdot (E (xBox)->velocity, d);
	// if(along >= speed)
	if (along >= speed)
	{
		// return;
		return;
	}
	// if(xBox.vr_sgib && cvar_hget(cvarh_vr_smallgibs_trace))
	t6 = E (xBox)->vr_sgib;
	if (t6 != 0.0f)
	{
		F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_smallgibs_trace);
	}
	if (t6 && F (OFS_RETURN))
	{
		// xBox.vr_sgib_id, time - xBox.vr_sgib, xHand == cVR_MainHand ? "main" : "off", xBox.vr_rigid, vlen(xBox.velocity),
		t6 = G->time - E (xBox)->vr_sgib;
		if (xHand == qk::cVR_MainHand)
		{
			ternary_77515 = qstr::main.id ();
		}
		else
		{
			ternary_77515 = qstr::off.id ();
		}
		F (OFS_RETURN) = qbi::vlen (E (xBox)->velocity);
		// vlen(xBox.velocity + d * (speed - along))));
		QSETV (OFS_PARM0, E (xBox)->velocity + (d * (speed - along)));
		t18 = F (OFS_RETURN);
		QCPP_BUILTIN (105728, 1, 11); // vlen
		bi::bprint (bi::sprintf (qstr::sgibtrace_g_3f_s_nudged_by,
		                         E (xBox)->vr_sgib_id,
		                         t6,
		                         ternary_77515,
		                         E (xBox)->vr_rigid,
		                         t18,
		                         F (OFS_RETURN)));
	}
	// if(VR_Carry_Hanging(xBox))
	t6 = qc::VR_Carry_Hanging (xBox) != 0.0f;
	if (QI (t6))
	{
		// xHand == cVR_OffHand ? "off" : "main", vlen(VRGetEntHandVel(xPlayer, xHand))));
		if (xHand == qk::cVR_OffHand)
		{
			ternary_77516 = qstr::off.id ();
		}
		else
		{
			ternary_77516 = qstr::main.id ();
		}
		bi::dprint (bi::sprintf (qstr::floatgrab_2f_s_s_knocked_loose,
		                         G->time,
		                         E (xBox)->classname.bits (),
		                         ternary_77516,
		                         qbi::vlen ((E (xPlayer)->handvel * float (xHand != qk::cVR_OffHand)) +
		                                    (E (xPlayer)->offhandvel * float (xHand == qk::cVR_OffHand)))));
	}
	// xBox.velocity = xBox.velocity + d * (speed - along);
	v15 = E (xBox)->velocity + (d * (speed - along));
	xBox.set (&qfields::velocity, v15);
	// VR_Carry_Loose(xBox);
	qc::VR_Carry_Loose (xBox);
	// xBox.carry_nudgetime = time + 0.05;
	xBox.set (&qfields::carry_nudgetime, G->time + 0.0500000007f);
	// if(xPlayer.ishuman)
	if (E (xPlayer)->ishuman != 0.0f)
	{
		// entity oldSelf = self;
		// self = xPlayer;
		const SelfScope selfScope2 (xPlayer);
		// VR_Haptic_SoftKnock(xHand);
		qc::VR_Haptic_SoftKnock (xHand);
		// self = oldSelf;
	}
	// };
}

// vr_carry.qc:808
Str VR_Carry_GrabSound (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Carry_GrabSound);
	float k, t0;
	int ternary, ternary_77502, ternary_77503, ternary_77504, ternary_77505, ternary_77506;
	// float k = floor(random() * 3);
	k = qbi::floor (qbi::random () * 3.0f);
	// if(e.vr_gib)
	if (E (e)->vr_gib != 0.0f)
	{
		// return VR_Gib_SquishSound(TRUE);
		return qc::VR_Gib_SquishSound (1.0f);
	}
	// if(VR_Prop_Metal(e))
	t0 = qc::VR_Prop_Metal (e) != 0.0f;
	if (QI (t0))
	{
		// return k < 1 ? "vr/phys/grab_metal1.wav" : (k < 2 ? "vr/phys/grab_metal2.wav" : "vr/phys/grab_metal3.wav");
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
	// if(VR_Debris_Is(e))
	t0 = qc::VR_Debris_Is (e) != 0.0f;
	if (QI (t0))
	{
		// return k < 1 ? "vr/phys/grab_stone1.wav" : (k < 2 ? "vr/phys/grab_stone2.wav" : "vr/phys/grab_stone3.wav");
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
	// if(VR_Crate_Wooden(e))
	t0 = qc::VR_Crate_Wooden (e) != 0.0f;
	if (QI (t0))
	{
		// return k < 1 ? "vr/phys/grab_wood1.wav" : (k < 2 ? "vr/phys/grab_wood2.wav" : "vr/phys/grab_wood3.wav");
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
	// return "";
	return qstr::empty;
}

// vr_carry.qc:832
void VR_Carry_FitToHand (Ent xPlayer, float xHand, Ent xBox)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Carry_FitToHand);
	float rightHand, t6, t8;
	glm::vec3 handPos, handRot, palm, ternary, d, ternary_77518, v6;
	// vector handPos = VRGetEntHandPos(xPlayer, xHand);
	handPos = (E (xPlayer)->handpos * float (xHand != qk::cVR_OffHand)) +
	          (E (xPlayer)->offhandpos * float (xHand == qk::cVR_OffHand));
	// vector handRot = VRGetEntHandRot(xPlayer, xHand);
	handRot = (E (xPlayer)->handrot * float (xHand != qk::cVR_OffHand)) +
	          (E (xPlayer)->offhandrot * float (xHand == qk::cVR_OffHand));
	// makevectors(handRot);
	bi::makevectors (handRot);
	// float rightHand = xHand == cVR_MainHand; // (the right controller, left-handed too)
	rightHand = xHand == qk::cVR_MainHand;
	// vector palm = rightHand ? v_right * -1 : v_right;
	if (rightHand != 0.0f)
	{
		ternary = G->v_right * -1.0f;
	}
	else
	{
		ternary = G->v_right;
	}
	palm = ternary;
	// vector d = xBox.origin + (vr_carry_asheld ? '0 0 0' : carryfit(xBox, handPos, palm)) - handPos;
	v6 = E (xBox)->origin;
	if (G->vr_carry_asheld != 0.0f)
	{
		ternary_77518 = glm::vec3 (0.0f, 0.0f, 0.0f);
	}
	else
	{
		ternary_77518 = bi::carryfit (xBox, handPos, palm, G->v_forward, G->v_up);
	}
	d = (v6 + ternary_77518) - handPos;
	// xBox.carry_offset_x = d * v_forward;
	QSETF (xBox, fld::carry_offset_x, 105876, qdot (d, G->v_forward));
	// xBox.carry_offset_y = d * v_right;
	QSETF (xBox, fld::carry_offset_y, 105879, qdot (d, G->v_right));
	// xBox.carry_offset_z = d * v_up;
	QSETF (xBox, fld::carry_offset_z, 105882, qdot (d, G->v_up));
	// xBox.carry_offset = carrygrip(xBox, xPlayer, xHand, !rightHand, handRot, xBox.carry_offset, vr_carry_asheld);
	// (a force grab's catch: 2, a thing with a handle taken by it however it flew in; his VR note
	// vrtesthall_2026-12-02_17-34-59, a caught bayonet hung off the fist)
	const float how = G->vr_carry_asheld != 0.0f ? G->vr_carry_asheld : G->forcegrabCatching != 0.0f ? 2.0f : 0.0f;
	bi::carrygrip (xBox, xPlayer, xHand, float (!rightHand), handRot, E (xBox)->carry_offset, how);
	QSETV3 (xBox, fld::carry_offset_x, 105893, QV (OFS_RETURN));
	// xBox.carry_trigger = VRGetEntFireButtonPressed(xPlayer, xHand);
	t8 = (E (xPlayer)->button0 * (xHand != qk::cVR_OffHand)) + (E (xPlayer)->button3 * (xHand == qk::cVR_OffHand));
	xBox.set (&qfields::carry_trigger, t8);
	// if(cvar_hget(cvarh_developer))
	t6 = qbi::cvar_hget (G->cvarh_developer) != 0.0f;
	if (QI (t6))
	{
		// xBox.carry_offset, xBox.angles));
		bi::dprint (
		    bi::sprintf (qstr::carry_s_held_at_v_forward, E (xBox)->classname.bits (), E (xBox)->carry_offset, E (xBox)->angles));
	}
	// };
}

// vr_carry.qc:860
void VR_Carry_Start (Ent xPlayer, float xHand, Ent xBox)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Carry_Start);
	float ternary;
	int grab, t0;
	// dprint("carry: taken\n");
	bi::dprint (qstr::carry_taken_nl);
	// VR_WP_Taken(xBox); // (a dead one's worn backpack: off its back, vr_wornpack.qc)
	qc::VR_WP_Taken (xBox);
	// xBox.carry_player = xPlayer;
	xBox.set (&qfields::carry_player, xPlayer);
	// xBox.vr_ammo_ejected_by = world; // (a hand has it: no longer falling into a pouch by itself)
	xBox.set (&qfields::vr_ammo_ejected_by, G->world);
	// VR_AgArmor_DebrisGrabbed(xBox); // (a plate's debris: its fade put off, vr_agarmor.qc)
	qc::VR_AgArmor_DebrisGrabbed (xBox);
	// xBox.vr_slam_armed = 0;
	xBox.set (&qfields::vr_slam_armed, 0.0f);
	// xBox.vr_slam_thrown = 0;
	xBox.set (&qfields::vr_slam_thrown, 0.0f);
	// portal_carry(xBox, xPlayer, xHand, TRUE);
	bi::portal_carry (xBox, xPlayer, xHand, 1.0f);
	// VR_Head_StopFlies(xBox); // (they would buzz on where it lay)
	qc::VR_Head_StopFlies (xBox);
	// (limbsys: a jointed limb is held by the part at the hand, the rest hanging from it)
	if (E (xPlayer)->vr_flatscreen != 0.0f && G->vr_carry_asheld == 0.0f)
		qvr::box3d::limbGripStraight (PROG_TO_EDICT (xBox.ofs ()));
	else
		qvr::box3d::limbGrip (PROG_TO_EDICT (xBox.ofs ()),
		                      qvr::grip::fistPoint (PROG_TO_EDICT (xPlayer.ofs ()), xHand != qk::cVR_OffHand ? 1 : 0));
	// VR_Carry_FitToHand(xPlayer, xHand, xBox);
	qc::VR_Carry_FitToHand (xPlayer, xHand, xBox);
	// xBox.movetype = MOVETYPE_NONE;
	xBox.set (&qfields::movetype, 0.0f);
	// xBox.solid = SOLID_NOT;
	xBox.set (&qfields::solid, 0.0f);
	// xBox.velocity = '0 0 0';
	xBox.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	// xBox.avelocity = '0 0 0';
	xBox.set (&qfields::avelocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	// xBox.vr_spin = '0 0 0';
	xBox.set (&qfields::vr_spin, glm::vec3 (0.0f, 0.0f, 0.0f));
	// xBox.throwhit = QVR_THROWHIT_HIT;
	xBox.set (&qfields::throwhit, qk::QVR_THROWHIT_HIT);
	// xBox.owner = xPlayer;
	xBox.set (&qfields::owner, xPlayer);
	// xBox.carry_2h = FALSE;
	xBox.set (&qfields::carry_2h, 0.0f);
	// xBox.carry_autotried = FALSE; // (vr_carry_autocollect: tried once a carry)
	xBox.set (&qfields::carry_autotried, 0.0f);
	// xBox.carry_fgcaught = forcegrabCatching; // (vr_forcegrab_pack_collect: a force grab's catch)
	xBox.set (&qfields::carry_fgcaught, G->forcegrabCatching);
	// VR_Hand_Take(xPlayer, xHand, xBox);
	qc::VR_Hand_Take (xPlayer, xHand, xBox);
	// entity oldSelf = self;
	// self = xPlayer;
	const SelfScope selfScope (xPlayer);
	// if(VR_WallTorch_IsTorch(xBox))
	t0 = QI (qc::VR_WallTorch_IsTorch (xBox) != 0.0f);
	if (t0)
	{
		// if(!vr_carry_quiet)
		if (!QI (G->vr_carry_quiet))
		{
			// sound(self, VRGetHandChannel(xHand), "vr/pommel2.wav", 0.35, ATTN_NORM); // a wooden stick taken up: a soft knock
			qc::sound (G->self,
			           (qk::CHAN_HAND * (xHand != qk::cVR_OffHand)) + (qk::CHAN_HAND2 * (xHand == qk::cVR_OffHand)),
			           qstr::vr_pommel2_wav,
			           0.349999994f,
			           qk::ATTN_NORM);
		}
		// else if(!vr_carry_quiet)
	}
	else if (!QI (G->vr_carry_quiet))
	{
		// string grab = VR_Carry_GrabSound(xBox);
		grab = qc::VR_Carry_GrabSound (xBox).id ();
		// if(grab != "")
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
			// else
			// VR_SoundVaried(self, VRGetHandChannel(xHand), "knight/sword2.wav", 0.4, ATTN_NORM);
		}
		else
		{
			qc::VR_SoundVaried (G->self,
			                    (qk::CHAN_HAND * (xHand != qk::cVR_OffHand)) + (qk::CHAN_HAND2 * (xHand == qk::cVR_OffHand)),
			                    qstr::knight_sword2_wav,
			                    0.400000006f,
			                    qk::ATTN_NORM);
			// VR_Haptic_GrabProp(xHand);
		}
	}
	qc::VR_Haptic_GrabProp (xHand);
	// self = oldSelf;
	// };
}

// vr_carry.qc:915
void VR_Carry_Regrip (Ent self, float xHand, Ent xBox)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Carry_Regrip);
	float t8;
	glm::vec3 handRot, d;
	// vector handRot = VRGetHandRot(xHand);
	handRot = (self->handrot * float (xHand != qk::cVR_OffHand)) + (self->offhandrot * float (xHand == qk::cVR_OffHand));
	// makevectors(handRot);
	bi::makevectors (handRot);
	// vector d = xBox.origin - VRGetHandPos(xHand);
	d = E (xBox)->origin -
	    ((self->handpos * float (xHand != qk::cVR_OffHand)) + (self->offhandpos * float (xHand == qk::cVR_OffHand)));
	// xBox.carry_offset_x = d * v_forward;
	QSETF (xBox, fld::carry_offset_x, 106037, qdot (d, G->v_forward));
	// xBox.carry_offset_y = d * v_right;
	QSETF (xBox, fld::carry_offset_y, 106040, qdot (d, G->v_right));
	// xBox.carry_offset_z = d * v_up;
	QSETF (xBox, fld::carry_offset_z, 106043, qdot (d, G->v_up));
	// carryangles(xBox, handRot, TRUE);
	bi::carryangles (xBox, handRot, 1.0f);
	// xBox.carry_trigger = VRGetFireButtonPressed(xHand);
	t8 = (self->button0 * (xHand != qk::cVR_OffHand)) + (self->button3 * (xHand == qk::cVR_OffHand));
	xBox.set (&qfields::carry_trigger, t8);
	// };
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
	// return throwweight(0, VR_Thrown_Mass(e));
	return bi::throwweight (0.0f, qc::VR_Thrown_Mass (e));
}

// vr_carry.qc:958
float VR_Thrown_HitSpeed (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Thrown_HitSpeed);
	float t0;
	// return throwweight(1, VR_Thrown_Mass(e), VR_Thrown_Own(e, "w_throwmin"));
	t0 = qc::VR_Thrown_Mass (e);
	return bi::throwweight (1.0f, t0, thrownValue (e, ThrownKey::ThrowMin));
}

// vr_carry.qc:968
float VR_Thrown_HeavyMult (Ent e, float xMass)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Thrown_HeavyMult);
	float from;
	int t0;
	// float from = cvar_hget(cvarh_vr_throw_heavy_from);
	from = qbi::cvar_hget (G->cvarh_vr_throw_heavy_from);
	// if(e.classname == "thrown_weapon" || from <= 0 || xMass <= from)
	t0 = QI ((thrownValue (e, ThrownKey::HeavyBonus) == 0.0f) || (from <= 0.0f));
	if (QF (t0) || (xMass <= from))
	{
		// return 1;
		return 1.0f;
	}
	// return min(pow(xMass / from, max(0, cvar_hget(cvarh_vr_throw_heavy_exp))), max(1, cvar_hget(cvarh_vr_throw_heavy_max)));
	t0 = QI (xMass / from);
	F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_throw_heavy_exp);
	F (OFS_RETURN) = qbi::max_ (0.0f, F (OFS_RETURN));
	t0 = QI (bi::pow (QF (t0), F (OFS_RETURN)));
	F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_throw_heavy_max);
	F (OFS_RETURN) = qbi::max_ (1.0f, F (OFS_RETURN));
	return qbi::min_ (QF (t0), F (OFS_RETURN));
}

// vr_carry.qc:985
float VR_Thrown_2hMult (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Thrown_2hMult);
	float ternary, t0;
	// return e.vr_throw_2h ? max(0, cvar_hget(cvarh_vr_throw_2h_damage)) : 1;
	if (E (e)->vr_throw_2h != 0.0f)
	{
		t0 = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_throw_2h_damage));
		ternary = t0;
		return ternary;
	}
	ternary = 1.0f;
	return ternary;
}

// vr_carry.qc:990
float VR_Thrown_Damage (Ent e, float xSpeed)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Thrown_Damage);
	float dmgSpeed, own, mass, curve, bySpeed;
	int t0;
	// float dmgSpeed = e.throwdmgspeed;
	dmgSpeed = E (e)->throwdmgspeed;
	// if(!dmgSpeed) dmgSpeed = 700;
	if (!QI (dmgSpeed))
	{
		dmgSpeed = 700.0f;
	}
	// float own = weapon ? weaponvalue(e.model, "w_throwdmg") : propvalue(e, "throw_dmg"); (sysauditB2: thrownValue)
	own = thrownValue (e, ThrownKey::Damage);
	// float mass = VR_Thrown_Mass(e);
	mass = qc::VR_Thrown_Mass (e);
	// float curve = weightdamage(mass);
	curve = bi::weightdamage (mass);
	// float bySpeed = throwweight(2, mass, VR_Thrown_Own(e, "w_throwmin"), VR_Thrown_Own(e, "w_throwcurve"), xSpeed, dmgSpeed);
	t0 = QI (thrownValue (e, ThrownKey::ThrowMin));
	bySpeed = bi::throwweight (2.0f, mass, QF (t0), thrownValue (e, ThrownKey::ThrowCurve), xSpeed, dmgSpeed);
	// return bySpeed * (GetThrownWeaponBaseDamage(e) + VR_HotBlade_ThrownExtra(e)) * own * curve * VR_Thrown_HeavyMult(e, mass) *
	t0 = QI (qc::GetThrownWeaponBaseDamage (e));
	t0 = QI (QF (t0) + qc::VR_HotBlade_ThrownExtra (e));
	t0 = QI (((bySpeed * QF (t0)) * own) * curve);
	t0 = QI (QF (t0) * qc::VR_Thrown_HeavyMult (e, mass));
	// cvar_hget(cvarh_vr_weapon_throw_damage_mult) * VR_Thrown_2hMult(e);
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
	float rate, t0;
	// float rate = vlen(xAVel);
	rate = qbi::vlen (xAVel);
	// if(rate <= 0)
	if (rate <= 0.0f)
	{
		// return xAVel;
		return xAVel;
	}
	// return xAVel * (throwweight(3, xMass, xHands, rate) / rate);
	t0 = bi::throwweight (3.0f, xMass, xHands, rate) / rate;
	return xAVel * t0;
}

// vr_carry.qc:1026
void VR_Throw_TwoHanded (Ent p, Ent xThing)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Throw_TwoHanded);
	float ternary_77502, t1;
	int ternary, t0;
	// p.vr_2h_nomelee = time + max(0, cvar_hget(cvarh_vr_throw_2h_nomelee));
	F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_throw_2h_nomelee);
	F (OFS_RETURN) = qbi::max_ (0.0f, F (OFS_RETURN));
	p.set (&qfields::vr_2h_nomelee, G->time + F (OFS_RETURN));
	// p.vr_2h_letgo_hand = 0;
	p.set (&qfields::vr_2h_letgo_hand, 0.0f);
	// if(xThing != world)
	if (xThing != G->world)
	{
		// xThing.vr_2h_thrower = p;
		xThing.set (&qfields::vr_2h_thrower, p);
		// xThing.vr_2h_thrown = time;
		xThing.set (&qfields::vr_2h_thrown, G->time);
	}
	// xThing != world ? xThing.classname : "a weapon", max(0, cvar_hget(cvarh_vr_throw_2h_nomelee)),
	if (xThing != G->world)
	{
		ternary = E (xThing)->classname.id ();
	}
	else
	{
		ternary = qstr::a_weapon.id ();
	}
	F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_throw_2h_nomelee);
	F (OFS_RETURN) = qbi::max_ (0.0f, F (OFS_RETURN));
	// xThing != world ? max(0, cvar_hget(cvarh_vr_throw_2h_melee_immune)) : 0));
	t0 = QI (F (OFS_RETURN));
	if (xThing != G->world)
	{
		t1 = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_throw_2h_melee_immune));
		ternary_77502 = t1;
	}
	else
	{
		ternary_77502 = 0.0f;
	}
	bi::dprint (bi::sprintf (qstr::throw_two_handed_s_no_blows, ternary, t0, ternary_77502));
	// };
}

// vr_carry.qc:1051
float VR_Throw_2hRecent (float xBothEnd)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Throw_2hRecent);
	float t1 = F (77501); // (read before written on a path: the VM's slot)
	float t0;
	// return xBothEnd > 0 && time - xBothEnd <= max(0, cvar_hget(cvarh_vr_throw_2h_window));
	t0 = xBothEnd > 0.0f;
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
	// if(!(xThrower.flags & FL_CLIENT))
	if (!QI ((float)((int)E (xThrower)->flags & (int)qk::FL_CLIENT)))
	{
		// return 1;
		return 1.0f;
	}
	// return max(0, cvar_hget(cvarh_vr_throw_inherit));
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
	float age, t7;
	glm::vec3 from, origin, v6, v7;
	// vr_throw_vel = xVel;
	G->vr_throw_vel = xVel;
	if (qc::VR_Throw_Stale (self, xHand) != 0.0f) // (no release now: from where it is, not where the hand last let go)
	{
		G->vr_throw_age = 0.0f;
		return xAt;
	}
	// vr_throw_age = min(0.3, VRGetHandThrowAge(xHand));
	G->vr_throw_age = qbi::min_ (0.300000012f,
	                             (self->handthrowage * (xHand != qk::cVR_OffHand)) +
	                                 (self->offhandthrowage * (xHand == qk::cVR_OffHand)));
	// if(VRGetHandThrowPos(xHand) == '0 0 0' || vr_throw_age < 0)
	if (qveq ((self->handthrowpos * float (xHand != qk::cVR_OffHand)) +
	              (self->offhandthrowpos * float (xHand == qk::cVR_OffHand)),
	          glm::vec3 (0.0f, 0.0f, 0.0f)) ||
	    (G->vr_throw_age < 0.0f))
	{
		// return xAt;
		return xAt;
	}
	// float age = vr_throw_age;
	age = G->vr_throw_age;
	// vector from = VRGetHandThrowPos(xHand) + (xAt - xRefNow);
	v7 = (self->handthrowpos * float (xHand != qk::cVR_OffHand)) +
	     (self->offhandthrowpos * float (xHand == qk::cVR_OffHand));
	from = v7 + (xAt - xRefNow);
	// vector origin = from + xVel * age;
	origin = from + (xVel * age);
	// origin_z = origin_z - 0.5 * xGravity * age * age;
	origin.z = origin.z - (((0.5f * xGravity) * age) * age);
	// vr_throw_vel_z = xVel_z - xGravity * age;
	G->vr_throw_vel.z = xVel.z - (xGravity * age);
	// traceline(from, origin, MOVE_HITMODEL_THROWN, xThrower);
	bi::traceline (from, origin, qk::MOVE_HITMODEL_THROWN, xThrower);
	// if(trace_fraction < 1 && trace_ent.takedamage && trace_ent != world)
	t7 = (G->trace_fraction < 1.0f) && E (G->trace_ent)->takedamage;
	if (t7 && (G->trace_ent != G->world))
	{
		// origin = trace_endpos - normalize(origin - from) * 2; // a monster on the way: hit it next
		v6 = qbi::normalize (origin - from) * 2.0f;
		origin = G->trace_endpos - v6;
	}
	// if(xMins == '0 0 0' && xMaxs == '0 0 0')
	if (qveq (xMins, glm::vec3 (0.0f, 0.0f, 0.0f)) && qveq (xMaxs, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		// traceline(xAt, origin, TRUE, xThrower);
		bi::traceline (xAt, origin, 1.0f, xThrower);
		// else
		// tracebox(xAt, xMins, xMaxs, origin, TRUE, xThrower);
	}
	else
	{
		bi::tracebox (xAt, xMins, xMaxs, origin, 1.0f, xThrower);
		// if(trace_startsolid)
		if (G->trace_startsolid != 0.0f)
		{
			// return xAt;
			return xAt;
		}
		// origin = trace_endpos;
	}
	origin = G->trace_endpos;
	// if(trace_fraction < 1)
	if (G->trace_fraction < 1.0f)
	{
		// origin = origin - normalize(origin - xAt) * 2;
		v6 = qbi::normalize (origin - xAt) * 2.0f;
		origin = origin - v6;
	}
	// return origin;
	return origin;
}

// vr_carry.qc:1119
float VR_Throw_HandMayStrike (Ent p, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Throw_HandMayStrike);
	float t0, t1;
	// if(time < p.vr_2h_nomelee)
	if (G->time < E (p)->vr_2h_nomelee)
	{
		// return FALSE;
		return 0.0f;
	}
	// return !(p.vr_2h_letgo_hand == xHand + 1 && cvar_hget(cvarh_vr_throw_2h_nomelee) > 0 &&
	t1 = xHand + 1.0f;
	t0 = E (p)->vr_2h_letgo_hand == t1 && qbi::cvar_hget (G->cvarh_vr_throw_2h_nomelee) > 0.0f;
	if (QI (t0))
	{
		// VR_Throw_2hRecent(p.vr_2h_letgo_time));
		F (OFS_RETURN) = qc::VR_Throw_2hRecent (E (p)->vr_2h_letgo_time);
	}
	return !(t0 && F (OFS_RETURN));
}

// vr_carry.qc:1132
float VR_SmallGib_BlowSpared (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_SmallGib_BlowSpared);
	float t1 = F (77501); // (read before written on a path: the VM's slot)
	float t0;
	// return e.vr_sgib > 0 && time < e.vr_sgib + max(0, cvar_hget(cvarh_vr_smallgibs_blow_grace));
	t0 = E (e)->vr_sgib > 0.0f;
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
	int t0;
	// return e.vr_2h_thrower == p && time - e.vr_2h_thrown < cvar_hget(cvarh_vr_throw_2h_melee_immune);
	t0 = QI (E (e)->vr_2h_thrower == p);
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
	// e.vr_throw_self = 0;
	e.set (&qfields::vr_throw_self, 0.0f);
	// if(!(xThrower.flags & FL_CLIENT) || e.vr_shootnade)
	if ((!(float)((int)E (xThrower)->flags & (int)qk::FL_CLIENT)) || E (e)->vr_shootnade)
	{
		// return;
		return;
	}
	// e.vr_throw_self = 1;
	e.set (&qfields::vr_throw_self, 1.0f);
	// e.vr_throw_self_at = time + max(0, cvar_hget(cvarh_vr_throw_self_grace));
	F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_throw_self_grace);
	F (OFS_RETURN) = qbi::max_ (0.0f, F (OFS_RETURN));
	e.set (&qfields::vr_throw_self_at, G->time + F (OFS_RETURN));
	// e.carry_letgo = xThrower;
	e.set (&qfields::carry_letgo, xThrower);
	// e.carry_letgo_time = time;
	e.set (&qfields::carry_letgo_time, G->time);
	// };
}

// vr_carry.qc:1170
Ent VR_Throw_Thrower (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Throw_Thrower);
	// if(e.owner != world)
	if (E (e)->owner != G->world)
	{
		// return e.owner;
		return E (e)->owner;
	}
	// if(e.vr_throw_self == 2)
	if (E (e)->vr_throw_self == 2.0f)
	{
		// return e.carry_letgo;
		return E (e)->carry_letgo;
	}
	// return world;
	return G->world;
}

// vr_carry.qc:1188
void VR_Throw_SelfFrame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Throw_SelfFrame);
	float t1 = F (77503); // (read before written on a path: the VM's slot)
	float fell, t0;
	int f, e;
	// for(entity f = findflags(world, vr_letgo_fall, 1); f; f = findflags(f, vr_letgo_fall, 1))
	f = bi::findflags (G->world, fld::vr_letgo_fall, 1.0f).ofs ();
	for (;;)
	{
		frame.loop ();
		if (!f)
			break;
		// float fell = time - f.carry_letgo_time;
		fell = G->time - E (f)->carry_letgo_time;
		// if(f.carry_player != world || f.fg_state != 0 || VR_Grapple_PropHolder(f) != world || fell > VR_LETGO_FALL_MAX ||
		t0 = E (f)->carry_player != G->world;
		if (!QI (t0))
		{
			t1 = E (f)->fg_state != 0.0f;
		}
		t0 = t0 || t1;
		if (!QI (t0))
		{
			I (OFS_RETURN) = qc::VR_Grapple_PropHolder (Ent (f)).ofs ();
			t1 = I (OFS_RETURN) != G->world.ofs ();
		}
		t0 = t0 || t1;
		t1 = fell > G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
		t0 = t0 || t1;
		if (!QI (t0))
		{
			// (fell > 0.1 && f.velocity_z > -10))
			t1 = fell > 0.100000001f && E (f)->velocity.z > -10.0f;
		}
		if (t0 || t1)
		{
			// f.classname, fell, vlen(f.velocity), f.carry_letgo.netname));
			F (OFS_RETURN) = qbi::vlen (E (f)->velocity);
			bi::dprint (bi::sprintf (qstr::letgo_s_s_first_fall_over,
			                         E (f)->classname.bits (),
			                         fell,
			                         F (OFS_RETURN),
			                         E (E (f)->carry_letgo)->netname.bits ()));
			// f.vr_letgo_fall = 0;
			Ent (f).set (&qfields::vr_letgo_fall, 0.0f);
		}
		// }
		f = bi::findflags (Ent (f), fld::vr_letgo_fall, 1.0f).ofs ();
	}
	// for(entity e = findflags(world, vr_throw_self, 1); e; e = findflags(e, vr_throw_self, 1))
	e = bi::findflags (G->world, fld::vr_throw_self, 1.0f).ofs ();
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		// if(time < e.vr_throw_self_at)
		if (G->time < E (e)->vr_throw_self_at)
		{
			// continue;
			// if(e.carry_player != world || e.fg_state != 0 || e.owner == world || e.owner != e.carry_letgo)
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
				// e.vr_throw_self = 0;
				Ent (e).set (&qfields::vr_throw_self, 0.0f);
				// continue;
				// time - e.carry_letgo_time, e.owner.netname, vlen(e.velocity)));
			}
			else
			{
				t0 = G->time - E (e)->carry_letgo_time;
				t1 = E (e)->owner.bits ();
				F (OFS_RETURN) = qbi::vlen (E (e)->velocity);
				bi::dprint (bi::sprintf (qstr::throw_s_2f_s_after_s,
				                         E (e)->classname.bits (),
				                         t0,
				                         E (QI (t1))->netname.bits (),
				                         F (OFS_RETURN)));
				// e.owner = world;
				Ent (e).set (&qfields::owner, G->world);
				// e.vr_throw_self = 2;
				Ent (e).set (&qfields::vr_throw_self, 2.0f);
				// }
			}
		}
		e = bi::findflags (Ent (e), fld::vr_throw_self, 1.0f).ofs ();
	}
	// };
}

// vr_carry.qc:1252
float VR_Prop_Approach (Ent xProp, Ent xOther, glm::vec3 xVel)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Prop_Approach);
	float speed, towards, t6;
	glm::vec3 c, n, d;
	// vector c = 0.5 * (xProp.absmin + xProp.absmax);
	c = 0.5f * (E (xProp)->absmin + E (xProp)->absmax);
	// n_x = min(max(c_x, xOther.absmin_x), xOther.absmax_x);
	n.x = qbi::min_ (qbi::max_ (c.x, E (xOther)->absmin.x), E (xOther)->absmax.x);
	// n_y = min(max(c_y, xOther.absmin_y), xOther.absmax_y);
	n.y = qbi::min_ (qbi::max_ (c.y, E (xOther)->absmin.y), E (xOther)->absmax.y);
	// n_z = min(max(c_z, xOther.absmin_z), xOther.absmax_z);
	n.z = qbi::min_ (qbi::max_ (c.z, E (xOther)->absmin.z), E (xOther)->absmax.z);
	// vector d = n - c;
	d = n - c;
	// if(vlen(d) < 1)
	t6 = qbi::vlen (d) < 1.0f;
	if (QI (t6))
	{
		// d = 0.5 * (xOther.absmin + xOther.absmax) - c;
		d = (0.5f * (E (xOther)->absmin + E (xOther)->absmax)) - c;
	}
	// if(vlen(d) < 0.001)
	t6 = qbi::vlen (d) < 0.00100000005f;
	if (QI (t6))
	{
		// return vlen(xVel);
		return qbi::vlen (xVel);
	}
	// float speed = vlen(xVel);
	speed = qbi::vlen (xVel);
	// float towards = xVel * normalize(d);
	towards = qdot (xVel, qbi::normalize (d));
	// if(towards <= 0 || speed <= 0)
	if ((towards <= 0.0f) || (speed <= 0.0f))
	{
		// return towards;
		return towards;
	}
	// return speed * (0.5 + 0.5 * towards / speed);
	return speed * (0.5f + ((0.5f * towards) / speed));
}

// vr_carry.qc:1279
float VR_Prop_ImpactWeight (float xMass)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Prop_ImpactWeight);
	float k, ref, t0;
	// float k = max(0, cvar_hget(cvarh_vr_prop_impact_weight_curve));
	k = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_prop_impact_weight_curve));
	// if(k == 0 || xMass <= 0)
	if ((k == 0.0f) || (xMass <= 0.0f))
	{
		// return 1;
		return 1.0f;
	}
	// float ref = max(0.01, cvar_hget(cvarh_vr_prop_impact_weight_ref));
	ref = qbi::max_ (0.00999999978f, qbi::cvar_hget (G->cvarh_vr_prop_impact_weight_ref));
	// return min(pow(xMass / ref, k), max(0.01, cvar_hget(cvarh_vr_prop_impact_weight_max)));
	t0 = bi::pow (xMass / ref, k);
	F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_prop_impact_weight_max);
	F (OFS_RETURN) = qbi::max_ (0.00999999978f, F (OFS_RETURN));
	return qbi::min_ (t0, F (OFS_RETURN));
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
	float freshTouch, mass, least, threshold, falling, weapon, base, ternary, ternary_77518, own, ternary_77520,
	    speedMult, weightMult, dmg, ternary_77524, t0, t1;
	int t3 = I (77534); // (read before written on a path: the VM's slot)
	int holder, attacker, ternary_77525;
	glm::vec3 relative, flat;
	// QVR: a crucified zombie on its wall hit hard enough comes off it (vr_crucified.cpp); then struck as any monster
	if (qc::VR_Cruc_OnWall (G->other.ofs ()))
	{
		qc::VR_Cruc_PropHit (xSpeed, xOwnSpeed, xTouch);
	}
	// if(!cvar_hget(cvarh_vr_prop_impact_damage) || other == world || !other.takedamage || other == self ||
	t0 = !qbi::cvar_hget (G->cvarh_vr_prop_impact_damage);
	t1 = G->other == G->world;
	t0 = (t0 || t1) || !E (G->other)->takedamage;
	t1 = G->other == G->self;
	t0 = t0 || t1;
	if (!QI (t0))
	{
		// systhrow (sysaudit Props 3): anything that takes damage, as a thrown thing hits (a shootable button, AD glass,
		// a breakable wall, an explosive box); a player only with vr_prop_impact_players. Was monsters, players and crates.
		t1 = QCPP_SEQ (E (G->other)->classname, qstr::player) && !qbi::cvar_hget (G->cvarh_vr_prop_impact_players);
	}
	if (t0 || t1)
	{
		// return FALSE;
		return 0.0f;
	}
	// float freshTouch = other == self.vr_gib_bornin &&
	t0 = G->other == E (G->self)->vr_gib_bornin;
	if (QI (t0))
	{
		// (time < self.vr_gib_bornin_t + 0.1 || (time < self.vr_gib_made + VR_GIB_BORNIN_FLIGHT && self.carry_letgo == world));
		t1 = G->time < (E (G->self)->vr_gib_bornin_t + 0.100000001f);
		if (!QI (t1))
		{
			t2 = G->time < (E (G->self)->vr_gib_made + qk::VR_GIB_BORNIN_FLIGHT);
			if (QI (t2))
			{
				t3 = QI (E (G->self)->carry_letgo == G->world);
			}
			t2 = t2 && QF (t3);
		}
		t1 = t1 || t2;
	}
	freshTouch = t0 && t1;
	// if(self.vr_gib && (time < self.vr_gib_made + max(0, cvar_hget(cvarh_vr_gib_spawn_harmless)) || freshTouch))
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
		// if(other == self.vr_gib_bornin || self.vr_gib_bornin == world || (other.flags & FL_CLIENT))
		t0 = G->other == E (G->self)->vr_gib_bornin;
		if (!QI (t0))
		{
			t1 = E (G->self)->vr_gib_bornin == G->world;
		}
		t0 = t0 || t1;
		if (!QI (t0))
		{
			t1 = (float)((int)E (G->other)->flags & (int)qk::FL_CLIENT);
		}
		if (t0 || t1)
		{
			// self.vr_gib_bornin = other; // (one: a player before a monster)
			game::self ().set (&qfields::vr_gib_bornin, G->other);
			// self.vr_gib_bornin_t = time;
			game::self ().set (&qfields::vr_gib_bornin_t, G->time);
		}
		// if(cvar_hget(cvarh_developer)) dprint(sprintf("prop: %s made %.2f s ago met %s: no harm yet (vr_gib_spawn_harmless)\n", self.classname,
		t0 = qbi::cvar_hget (G->cvarh_developer) != 0.0f;
		if (QI (t0))
		{
			// time - self.vr_gib_made, other.classname));
			bi::dprint (bi::sprintf (qstr::prop_s_made_2f_s_ago,
			                         E (G->self)->classname.bits (),
			                         G->time - E (G->self)->vr_gib_made,
			                         E (G->other)->classname.bits ()));
		}
		// vr_fling_gibspared++;
		G->vr_fling_gibspared = G->vr_fling_gibspared + 1.0f;
		// return FALSE;
		return 0.0f;
	}
	// if((self.throwhit == QVR_THROWHIT_NEVER_HIT && VR_Throw_Thrower(self) != world) || self.carry_player != world ||
	t0 = E (G->self)->throwhit == qk::QVR_THROWHIT_NEVER_HIT;
	if (QI (t0))
	{
		I (OFS_RETURN) = qc::VR_Throw_Thrower (G->self).ofs ();
		t1 = I (OFS_RETURN) != G->world.ofs ();
	}
	t0 = t0 && t1;
	if (!QI (t0))
	{
		t1 = E (G->self)->carry_player != G->world;
	}
	t0 = t0 || t1;
	if (!QI (t0))
	{
		// self.fg_state != 0 ||
		t1 = E (G->self)->fg_state != 0.0f;
	}
	t0 = t0 || t1;
	if (!QI (t0))
	{
		// (self.vr_gib && !self.vr_rigid) || time < self.vr_fling_hit + VR_FLING_REHIT)
		t1 = E (G->self)->vr_gib;
		t2 = t1 != 0.0f;
		if (QI (t2))
		{
			t2 = !E (G->self)->vr_rigid;
		}
		t1 = t1 && t2;
	}
	t0 = t0 || t1;
	if (!QI (t0))
	{
		t1 = G->time < (E (G->self)->vr_fling_hit + qk::VR_FLING_REHIT);
	}
	if (t0 || t1)
	{
		// return FALSE;
		return 0.0f;
	}
	// float mass = VR_Thrown_Mass(self);
	mass = qc::VR_Thrown_Mass (G->self);
	// float least = max(1, cvar_hget(cvarh_vr_prop_impact_min_speed) * VRMetersToUnits());
	t0 = qbi::cvar_hget (G->cvarh_vr_prop_impact_min_speed);
	t0 = t0 * qc::VRMetersToUnits ();
	least = qbi::max_ (1.0f, t0);
	// if(mass < cvar_hget(cvarh_vr_prop_impact_min_mass))
	t0 = mass < qbi::cvar_hget (G->cvarh_vr_prop_impact_min_mass);
	if (QI (t0))
	{
		// return FALSE;
		return 0.0f;
	}
	// float threshold = least * VR_Thrown_Lenient(self);
	threshold = least * qc::VR_Thrown_Lenient (G->self);
	// if(xTouch)
	if (xTouch != 0.0f)
	{
		// vector relative = self.velocity - other.velocity;
		relative = E (G->self)->velocity - E (G->other)->velocity;
		// if(vlen(self.velocity) < threshold * 0.99 || vlen(relative) < threshold * 0.99)
		t0 = qbi::vlen (E (G->self)->velocity) < (threshold * 0.99000001f);
		if (!QI (t0))
		{
			t1 = qbi::vlen (relative) < (threshold * 0.99000001f);
		}
		if (t0 || t1)
		{
			// return FALSE;
			return 0.0f;
		}
		// xSpeed = VR_Prop_Approach(self, other, relative);
		xSpeed = qc::VR_Prop_Approach (G->self, G->other, relative);
		// xOwnSpeed = VR_Prop_Approach(self, other, self.velocity);
		xOwnSpeed = qc::VR_Prop_Approach (G->self, G->other, E (G->self)->velocity);
	}
	// if(min(xSpeed, xOwnSpeed) < threshold)
	t0 = qbi::min_ (xSpeed, xOwnSpeed) < threshold;
	if (QI (t0))
	{
		// return FALSE;
		return 0.0f;
	}
	// entity holder = VR_Grapple_PropHolder(self);
	holder = qc::VR_Grapple_PropHolder (G->self).ofs ();
	// if(self.vr_wp_wearer && other == self.vr_wp_wearer && time < self.vr_monster_drop + 1)
	t0 = E (G->self)->vr_wp_wearer.bits ();
	if (QI (t0))
	{
		t1 = G->other == E (G->self)->vr_wp_wearer;
	}
	if ((t0 && t1) && G->time < (E (G->self)->vr_monster_drop + 1.0f))
	{
		// return FALSE; // (a worn backpack just torn off its wearer, vr_wornpack.qc: not flung into it)
		return 0.0f;
	}
	// if((other.flags & FL_CLIENT) && self.vr_monster_drop > 0)
	t0 = (float)((int)E (G->other)->flags & (int)qk::FL_CLIENT);
	t1 = t0 != 0.0f;
	if (QI (t1))
	{
		t1 = E (G->self)->vr_monster_drop > 0.0f;
	}
	if (t0 && t1)
	{
		// if(time < self.vr_monster_drop + max(0, cvar_hget(cvarh_vr_prop_drop_grace)))
		t0 = E (G->self)->vr_monster_drop;
		t0 = t0 + qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_prop_drop_grace));
		if (G->time < t0)
		{
			// if(cvar_hget(cvarh_developer)) dprint(sprintf("prop: %s a monster dropped %.2f s ago met %s: no harm yet (vr_prop_drop_grace)\n", self.classname,
			t0 = qbi::cvar_hget (G->cvarh_developer) != 0.0f;
			if (QI (t0))
			{
				// time - self.vr_monster_drop, other.netname));
				bi::dprint (bi::sprintf (qstr::prop_s_a_monster_dropped_2f,
				                         E (G->self)->classname.bits (),
				                         G->time - E (G->self)->vr_monster_drop,
				                         E (G->other)->netname.bits ()));
			}
			// vr_fling_dropspared++;
			G->vr_fling_dropspared = G->vr_fling_dropspared + 1.0f;
			// return FALSE;
			return 0.0f;
		}
		// vector flat = self.velocity;
		flat = E (G->self)->velocity;
		// flat_z = 0;
		flat.z = 0.0f;
		// float falling = self.velocity_z < 0 && -self.velocity_z >= vlen(flat);
		t0 = E (G->self)->velocity.z < 0.0f;
		if (QI (t0))
		{
			t1 = 0.0f - E (G->self)->velocity.z;
			t1 = t1 >= qbi::vlen (flat);
		}
		falling = t0 && t1;
		// if(cvar_hget(cvarh_vr_prop_drop_falls_only) && !falling && self.carry_letgo == world && holder == world)
		t0 = qbi::cvar_hget (G->cvarh_vr_prop_drop_falls_only);
		t1 = !falling;
		t0 = (t0 && t1) && E (G->self)->carry_letgo == G->world;
		t1 = holder == G->world.ofs ();
		if (t0 && t1)
		{
			// if(cvar_hget(cvarh_developer)) dprint(sprintf("prop: %s a monster dropped met %s at %v, not falling nor thrown: no harm (vr_prop_drop_falls_only)\n",
			t0 = qbi::cvar_hget (G->cvarh_developer) != 0.0f;
			if (QI (t0))
			{
				// self.classname, other.netname, self.velocity));
				bi::dprint (bi::sprintf (qstr::prop_s_a_monster_dropped_met,
				                         E (G->self)->classname.bits (),
				                         E (G->other)->netname.bits (),
				                         E (G->self)->velocity));
			}
			// vr_fling_dropspared++;
			G->vr_fling_dropspared = G->vr_fling_dropspared + 1.0f;
			// return FALSE;
			return 0.0f;
		}
		// if(other == holder || (other == self.carry_letgo &&
	}
	t0 = G->other.ofs () == holder;
	if (!QI (t0))
	{
		t1 = G->other == E (G->self)->carry_letgo;
		if (QI (t1))
		{
			// (self.vr_letgo_fall || time < self.carry_letgo_time + max(0, cvar_hget(cvarh_vr_throw_self_grace)))))
			t2 = E (G->self)->vr_letgo_fall;
			t3 = QI (t2 != 0.0f);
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
		// return FALSE;
		return 0.0f;
	}
	// entity attacker = holder;
	attacker = holder;
	// if(attacker == world && (self.owner.flags & FL_MONSTER) && self.owner.health > 0)
	t0 = attacker == G->world.ofs ();
	if (QI (t0))
	{
		t1 = (float)((int)E (E (G->self)->owner)->flags & (int)qk::FL_MONSTER);
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		t1 = E (E (G->self)->owner)->health > 0.0f;
	}
	if (t0 && t1)
	{
		// attacker = self.owner; // (a monster threw it: a grunt's thrown thing, its own credit for infighting)
		attacker = E (G->self)->owner.ofs ();
	}
	// if(attacker == world && self.vr_impulse_by != world && time < self.vr_impulse_t + VR_FLING_CREDIT)
	t0 = attacker == G->world.ofs ();
	if (QI (t0))
	{
		t1 = E (G->self)->vr_impulse_by != G->world;
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		t1 = G->time < (E (G->self)->vr_impulse_t + qk::VR_FLING_CREDIT);
	}
	if (t0 && t1)
	{
		// attacker = self.vr_impulse_by; // (a blast flung it: its owner's, for kills and infighting)
		attacker = E (G->self)->vr_impulse_by.ofs ();
	}
	// if(attacker == world && self.carry_letgo != world && time < self.carry_letgo_time + VR_FLING_CREDIT)
	t0 = attacker == G->world.ofs ();
	if (QI (t0))
	{
		t1 = E (G->self)->carry_letgo != G->world;
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		t1 = G->time < (E (G->self)->carry_letgo_time + qk::VR_FLING_CREDIT);
	}
	if (t0 && t1)
	{
		// attacker = self.carry_letgo;
		attacker = E (G->self)->carry_letgo.ofs ();
	}
	// float weapon = self.classname == "thrown_weapon";
	weapon = QCPP_SEQ (E (G->self)->classname, qstr::thrown_weapon);
	// float base = weapon ? GetThrownWeaponBaseDamage(self) : 0;
	if (weapon != 0.0f)
	{
		t0 = qc::GetThrownWeaponBaseDamage (G->self);
		ternary = t0;
	}
	else
	{
		ternary = 0.0f;
	}
	base = ternary;
	// if(!base)
	if (!QI (base))
	{
		// base = cvar_hget(self.vr_gib ? cvarh_vr_gib_throw_damage : cvarh_vr_carry_throw_damage);
		if (E (G->self)->vr_gib != 0.0f)
		{
			ternary_77518 = G->cvarh_vr_gib_throw_damage;
		}
		else
		{
			ternary_77518 = G->cvarh_vr_carry_throw_damage;
		}
		base = qbi::cvar_hget (ternary_77518);
	}
	// float own = weapon ? weaponvalue(self.model, "w_throwdmg") : propvalue(self, "throw_dmg");
	if (weapon != 0.0f)
	{
		t0 = bi::weaponvalue (E (G->self)->model, qstr::w_throwdmg);
		ternary_77520 = t0;
	}
	else
	{
		ternary_77520 = bi::propvalue (G->self, qstr::throw_dmg);
	}
	own = ternary_77520;
	// float speedMult = min(xSpeed / least, max(0, cvar_hget(cvarh_vr_prop_impact_speed_max)));
	t0 = xSpeed / least;
	speedMult = qbi::min_ (t0, qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_prop_impact_speed_max)));
	// float weightMult = VR_Prop_ImpactWeight(mass);
	weightMult = qc::VR_Prop_ImpactWeight (mass);
	// float dmg = base * own * cvar_hget(cvarh_vr_prop_impact_mult) * speedMult * weightMult;
	t0 = base * own;
	t0 = t0 * qbi::cvar_hget (G->cvarh_vr_prop_impact_mult);
	dmg = (t0 * speedMult) * weightMult;
	// if(dmg <= 0)
	if (dmg <= 0.0f)
	{
		// return FALSE;
		return 0.0f;
	}
	// self.vr_fling_hit = time;
	game::self ().set (&qfields::vr_fling_hit, G->time);
	// if(self.vr_monster_drop > 0 && (other.flags & FL_CLIENT))
	if (E (G->self)->vr_monster_drop > 0.0f && (float)((int)E (G->other)->flags & (int)qk::FL_CLIENT))
	{
		// vr_fling_drophits++;
		G->vr_fling_drophits = G->vr_fling_drophits + 1.0f;
	}
	// if(self.vr_gib)
	if (E (G->self)->vr_gib != 0.0f)
	{
		// vr_fling_gibhits++;
		G->vr_fling_gibhits = G->vr_fling_gibhits + 1.0f;
	}
	// if(cvar_hget(cvarh_developer)) dprint(sprintf("prop: flung %s (%.1f kg, a gib made %.2f s ago) into %s at %.0f u/s (its own %.0f): %.1f damage", self.classname,
	t0 = qbi::cvar_hget (G->cvarh_developer) != 0.0f;
	if (QI (t0))
	{
		// self.vr_gib ? time - self.vr_gib_made : -1,
		if (E (G->self)->vr_gib != 0.0f)
		{
			ternary_77524 = G->time - E (G->self)->vr_gib_made;
		}
		else
		{
			ternary_77524 = -1.0f;
			// other.classname, xSpeed, xOwnSpeed, dmg));
		}
		bi::dprint (bi::sprintf (qstr::prop_flung_s_1f_kg_a,
		                         E (G->self)->classname.bits (),
		                         mass,
		                         ternary_77524,
		                         E (G->other)->classname.bits (),
		                         xSpeed,
		                         xOwnSpeed,
		                         dmg));
	}
	// if(cvar_hget(cvarh_developer)) dprint(sprintf(" (base %.1f x%.2f, speed x%.2f, weight x%.2f), by %s\n", base, own, speedMult, weightMult,
	t0 = qbi::cvar_hget (G->cvarh_developer) != 0.0f;
	if (QI (t0))
	{
		// attacker == world ? "nobody" : attacker.netname));
		if (attacker == G->world.ofs ())
		{
			ternary_77525 = qstr::nobody.id ();
		}
		else
		{
			ternary_77525 = E (attacker)->netname.id ();
		}
		bi::dprint (bi::sprintf (qstr::base_1f_x_2f_speed_x, base, own, speedMult, weightMult, ternary_77525));
	}
	// systhrow (sysauditB top 3): the one strike of a thrown, flung or dropped thing (VR_Thrown_Strike): the zone, the
	// target's material (its sound, no blood off what never bleeds), dismember and decap, the stagger by its momentum
	qc::VR_Thrown_Strike (G->self, G->other, Ent (attacker), dmg, 9.0f, mass, xSpeed); // VR_HIT_BASH
	// return TRUE;
	return 1.0f;
}

// vr_carry.qc:1446
void VR_Carry_Throw (Ent self, Ent xBox, glm::vec3 v)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Carry_Throw);
	float t1 = F (78626); // (read before written on a path: the VM's slot)
	float ternary;
	int t0;
	// xBox.velocity = v;
	xBox.set (&qfields::velocity, v);
	// xBox.vr_throw_2h = 0; // (VR_Carry_Release: 1 thrown with both hands)
	xBox.set (&qfields::vr_throw_2h, 0.0f);
	// dprint("carry: thrown at "); dprint(vtos(v)); dprint(" ("); dprint(ftos(vlen(v))); dprint(" u/s), spin ");
	bi::dprint (qstr::carry_thrown_at);
	bi::dprint (bi::vtos (v));
	bi::dprint (qstr::space_lp);
	bi::dprint (bi::ftos (qbi::vlen (v)));
	bi::dprint (qstr::u_s_spin);
	// dprint(vtos(xBox.vr_spin)); dprint("\n");
	bi::dprint (bi::vtos (E (xBox)->vr_spin));
	bi::dprint (qstr::nl);
	// if(cvar_hget(cvarh_vr_throw_gravity) > 0 && cvar_hget(cvarh_sv_gravity) > 0)
	t0 = QI (qbi::cvar_hget (G->cvarh_vr_throw_gravity) > 0.0f);
	if (t0)
	{
		t1 = qbi::cvar_hget (G->cvarh_sv_gravity) > 0.0f;
	}
	if (QF (t0) && t1)
	{
		// xBox.gravity = VR_Throw_GravityScale();
		xBox.set (&qfields::gravity, qc::VR_Throw_GravityScale ());
	}
	// if(vlen(v) > VR_THROW_MISSILE_SPEED * VR_Thrown_Lenient(xBox))
	t0 = QI (qbi::vlen (v));
	F (OFS_RETURN) = qc::VR_Thrown_Lenient (xBox);
	const bool missile = QF (t0) > (qk::VR_THROW_MISSILE_SPEED * F (OFS_RETURN));
	// bayothrow (his VR note 2026-12-04 17:11: a thrown loose bayonet stuck in nothing): a blade carried as a prop (an
	// engine blade: the loose bayonet) is thrown as a weapon is (CreateThrownWeapon): its thrower's however fast it
	// leaves the hand, so its point may stick (vr_axestick.cpp beforeStep looks only at a player's throws; under
	// VR_THROW_MISSILE_SPEED, 6.4 m/s, it was the world's and never looked at, a dagger thrown alike sticking) and its
	// hits hurt by their speed. The missile speed starts only its grace sparing the thrower, as a weapon's.
	const bool blade = !missile && qbi::vlen (v) > 0.0f && qvr::axestick::bladeHow (xBox.ed ()) > 0;
	if (missile || blade)
	{
		// xBox.throwhit = QVR_THROWHIT_NEVER_HIT;
		xBox.set (&qfields::throwhit, 0.0f);
		// xBox.throwdmgspeed = VR_Throw_DmgSpeed();
		xBox.set (&qfields::throwdmgspeed, qc::VR_Throw_DmgSpeed ());
		// xBox.carry_thrown = time;
		xBox.set (&qfields::carry_thrown, G->time);
		// if(xBox.takedamage == DAMAGE_NO)
		if (E (xBox)->takedamage == qk::DAMAGE_NO)
		{
			// SetThrownWeaponDealDamage(xBox, TRUE); // (.health: not of a thing with health of its own, an explosive box)
			qc::SetThrownWeaponDealDamage (xBox, 1.0f);
		}
		// SetThrownWeaponBaseDamage(xBox, cvar_hget(xBox.vr_gib ? cvarh_vr_gib_throw_damage : cvarh_vr_carry_throw_damage));
		if (E (xBox)->vr_gib != 0.0f)
		{
			ternary = G->cvarh_vr_gib_throw_damage;
		}
		else
		{
			ternary = G->cvarh_vr_carry_throw_damage;
		}
		qc::SetThrownWeaponBaseDamage (xBox, qbi::cvar_hget (ternary));
		// xBox.owner = self;
		xBox.set (&qfields::owner, self);
		// xBox.vr_letgo_fall = 0;
		xBox.set (&qfields::vr_letgo_fall, 0.0f);
		// VR_Throw_SelfStart(xBox, self); // (it spares you only for vr_throw_self_grace)
		if (missile)
			qc::VR_Throw_SelfStart (xBox, self);
		else
			xBox.set (&qfields::vr_throw_self, 0.0f);
		// };
		return;
	}
	// xBox.owner = world;
	xBox.set (&qfields::owner, G->world);
	// xBox.vr_throw_self = 0;
	xBox.set (&qfields::vr_throw_self, 0.0f);
	// xBox.vr_letgo_fall = (xBox.carry_letgo != world);
	xBox.set (&qfields::vr_letgo_fall, E (xBox)->carry_letgo != G->world);
	// };
}

// vr_carry.qc:1489
glm::vec3 VR_Carry_ThrowVel (Ent xBox, glm::vec3 xVel, glm::vec3 xFlick, float xHands)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Carry_ThrowVel);
	glm::vec3 v, v0;
	// vector v = throwvelocity(xVel, xFlick, propvalue(xBox, "mass"), xHands) * VRMetersToUnits() * cvar_hget(cvarh_vr_carry_throw_mult);
	v0 = bi::throwvelocity (xVel, xFlick, bi::propvalue (xBox, qstr::mass), xHands);
	v0 = v0 * qc::VRMetersToUnits ();
	v = v0 * qbi::cvar_hget (G->cvarh_vr_carry_throw_mult);
	// return v * propvalue(xBox, "throw"); // a heavy thing leaves the hand slower
	v0 = v * bi::propvalue (xBox, qstr::throw_);
	return v0;
}

// vr_carry.qc:1495
void VR_Carry_Release (float xHand, Ent xBox)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Carry_Release);
	const Ent self = game::self ();
	float t1 = F (77519); // (read before written on a path: the VM's slot)
	float hands, throwGravity, t0, t4;
	glm::vec3 refNow, ternary, throwVel, v, startAt, v12, v13;
	// float hands = 1;
	hands = 1.0f;
	// if(!xBox.carry_2h && xBox.carry_2h_end > 0 && time - xBox.carry_2h_end < 1)
	t0 = !E (xBox)->carry_2h;
	if (QI (t0))
	{
		t1 = E (xBox)->carry_2h_end > 0.0f;
	}
	if ((t0 && t1) && (G->time - E (xBox)->carry_2h_end) < 1.0f)
	{
		// dprint(sprintf("throw: a prop held in both hands until %.3f s ago\n", time - xBox.carry_2h_end));
		bi::dprint (bi::sprintf (qstr::throw_a_prop_held_in_both, G->time - E (xBox)->carry_2h_end));
	}
	// if(xBox.carry_2h || VR_Throw_2hRecent(xBox.carry_2h_end))
	t0 = E (xBox)->carry_2h;
	if (!(t0 != 0.0f))
	{
		F (OFS_RETURN) = qc::VR_Throw_2hRecent (E (xBox)->carry_2h_end);
	}
	if (t0 || F (OFS_RETURN))
	{
		// hands = 2;
		hands = 2.0f;
	}
	// vector refNow = hands == 2 ? (xBox.absmin + xBox.absmax) * 0.5 : VRGetHandPos(xHand);
	if (hands == 2.0f)
	{
		ternary = (E (xBox)->absmin + E (xBox)->absmax) * 0.5f;
	}
	else
	{
		ternary = (self->handpos * float (xHand != qk::cVR_OffHand)) +
		          (self->offhandpos * float (xHand == qk::cVR_OffHand));
	}
	refNow = ternary;
	// VR_Hand_Release(self, xHand, "letgo");
	qc::VR_Hand_Release (G->self, xHand, qstr::letgo);
	// vector throwVel = VRGetHandThrowVel(xHand);
	// systhrow (sysauditB Thrown 5): two hands: both hands' averaged, as a weapon's (VR_Throw_HandsVel; a prop's x1)
	glm::vec3 throwFlick;
	throwVel = qc::VR_Throw_HandsVel (self, xHand, hands, 1.0f, throwFlick);
	// vector v = VR_Carry_ThrowVel(xBox, throwVel, VRGetHandThrowFlick(xHand), hands);
	v = qc::VR_Carry_ThrowVel (xBox, throwVel, throwFlick, hands);
	// float throwGravity = VR_Throw_Gravity();
	throwGravity = qc::VR_Throw_Gravity ();
	// vector startAt = VR_Throw_BackProject(self, xHand, xBox.origin, refNow, v, xBox.mins, xBox.maxs, throwGravity);
	startAt = qc::VR_Throw_BackProject (self, G->self, xHand, E (xBox)->origin, refNow, v, E (xBox)->mins, E (xBox)->maxs, throwGravity);
	// if(startAt != xBox.origin)
	if (qvne (startAt, E (xBox)->origin))
	{
		// vr_throw_vel, vlen(vr_throw_vel)));
		F (OFS_RETURN) = qbi::vlen (G->vr_throw_vel);
		bi::dprint (
		    bi::sprintf (qstr::carry_released_3f_s_ago_from, G->vr_throw_age, startAt, G->vr_throw_vel, F (OFS_RETURN)));
	}
	// v = vr_throw_vel;
	v = G->vr_throw_vel;
	// setorigin(xBox, startAt);
	bi::setorigin (xBox, startAt);
	// VR_Carry_Loose(xBox);
	qc::VR_Carry_Loose (xBox);
	// v = VRThrowAssist(self, xBox.origin, v, throwGravity);
	v = qc::VRThrowAssist (G->self, E (xBox)->origin, v, throwGravity);
	// xBox.vr_spin = VR_Throw_Spin(VRThrowSpinCapped(VRGetHandAVel(xHand)), propvalue(xBox, "mass"), hands);
	v12 = qc::VRThrowSpinCapped (
	    (self->handavel * float (xHand != qk::cVR_OffHand)) + (self->offhandavel * float (xHand == qk::cVR_OffHand)));
	bi::propvalue (xBox, qstr::mass);
	QSETV (OFS_RETURN, qc::VR_Throw_Spin (v12, F (OFS_RETURN), hands));
	xBox.set (&qfields::vr_spin, QV (OFS_RETURN));
	// VR_Carry_Throw(xBox, v);
	qc::VR_Carry_Throw (self, xBox, v);
	// xBox.vr_throw_2h = hands == 2; // (its hits hurt vr_throw_2h_damage times more)
	xBox.set (&qfields::vr_throw_2h, hands == 2.0f);
	// xBox.velocity = xBox.velocity + self.velocity * VR_Throw_Inherit(self);
	v12 = E (xBox)->velocity;
	v13 = self->velocity;
	v13 = v13 * qc::VR_Throw_Inherit (G->self);
	xBox.set (&qfields::velocity, v12 + v13);
	// if(self.velocity != '0 0 0')
	if (qvne (self->velocity, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		// dprint(sprintf("carry: with your motion (%.0f u/s): %v (%.0f u/s)\n", vlen(self.velocity), xBox.velocity,
		// vlen(xBox.velocity)));
		t4 = qbi::vlen (self->velocity);
		F (OFS_RETURN) = qbi::vlen (E (xBox)->velocity);
		bi::dprint (bi::sprintf (qstr::carry_with_your_motion_0f_u, t4, E (xBox)->velocity, F (OFS_RETURN)));
	}
	// if(hands == 2)
	if (hands == 2.0f)
	{
		// VR_Throw_TwoHanded(self, xBox);
		qc::VR_Throw_TwoHanded (G->self, xBox);
	}
	// VR_Crate_SlamReleased(xBox, hands); // a crate or barrel let go of from over the head (vr_crates.qc)
	qc::VR_Crate_SlamReleased (xBox, hands);
	// xBox.vr_gib_handspeed = vlen(throwVel); // (a hard throw bursts it on a wall, however heavy: VR_Gib_HardThrow)
	xBox.set (&qfields::vr_gib_handspeed, qbi::vlen (throwVel));
	// VR_Gib_Released(xBox, vlen(v), xHand); // a gib or head thrown hard bursts on a wall, softer may stick
	qc::VR_Gib_Released (xBox, qbi::vlen (v), xHand);
	// VR_Grenade_Released(xBox, xHand); // a live grenade is the player's (vr_grenade.qc)
	qc::VR_Grenade_Released (xBox, xHand);
	// };
}

// vr_carry.qc:1561
void VR_CollectFx_Note (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_CollectFx_Note);
	// vr_cfx_ent = e;
	G->vr_cfx_ent = e;
	// vr_cfx_model = e.modelindex;
	G->vr_cfx_model = E (e)->modelindex;
	// vr_cfx_org = e.origin;
	G->vr_cfx_org = E (e)->origin;
	// vr_cfx_ang = e.angles;
	G->vr_cfx_ang = E (e)->angles;
	// };
}

// vr_carry.qc:1570
void VR_CollectFx_Send (Ent self, float xHand, Ent e, float hotspot)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_CollectFx_Send);
	float t4 = F (78684); // (read before written on a path: the VM's slot)
	float ternary, t5;
	bool t3;
	// if(!hotspot)
	if (!QI (hotspot))
	{
		// hotspot = xHand == cVR_OffHand ? self.offhand_hotspot : self.mainhand_hotspot;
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
	// if(e != vr_cfx_ent || !vr_cfx_model ||
	t3 = (e != G->vr_cfx_ent) || (!G->vr_cfx_model);
	if (!t3)
	{
		// !(isHolsterHotspot(hotspot) || hotspot == QVR_HS_GRENADE_POUCH || hotspot == QVR_HS_AMMO_POUCH ||
		t5 = ((hotspot >= G->QVR_HS_LEFT_SHOULDER_HOLSTER_) * (hotspot <= 9.0f)) * (hotspot != 7.0f);
		t4 = t5 || (hotspot == qk::QVR_HS_GRENADE_POUCH);
		t4 = t4 || (hotspot == qk::QVR_HS_AMMO_POUCH);
		// hotspot == QVR_CFX_INTO_HAND))
		t4 = !(t4 || (hotspot == qk::QVR_CFX_INTO_HAND));
	}
	if (t3 || t4)
	{
		// return;
		return;
	}
	// collectfx(xHand, e, hotspot, vr_cfx_model, vr_cfx_org, vr_cfx_ang);
	bi::collectfx (xHand, e, hotspot, G->vr_cfx_model, G->vr_cfx_org, G->vr_cfx_ang);
	// vr_cfx_ent = world;
	G->vr_cfx_ent = G->world;
	// };
}

// vr_carry.qc:1590
float VR_Carry_IsCollectable (Ent e, float xBackpack)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Carry_IsCollectable);
	float t0;
	int t1 = I (78684); // (read before written on a path: the VM's slot)
	// if(e == world || e.model == string_null || e.vr_wearable || e.vr_pickup_obj || e.vr_gib)
	t0 = e == G->world;
	if (!QI (t0))
	{
		t1 = QI (QCPP_SEQ (E (e)->model, G->string_null));
	}
	t0 = t0 || QF (t1);
	t0 = t0 || E (e)->vr_wearable;
	t0 = t0 || E (e)->vr_pickup_obj;
	if (t0 || E (e)->vr_gib)
	{
		// return FALSE;
		return 0.0f;
	}
	// if(e.carry_use == BackpackTouch)
	if (E (e)->carry_use == G->BackpackTouch)
	{
		// return xBackpack;
		return xBackpack;
	}
	// return VR_Reload_IsAmmoBox(e) || e.classname == "item_health" || e.carry_use == health_touch ||
	t0 = qc::VR_Reload_IsAmmoBox (e);
	t1 = QI (t0 != 0.0f);
	if (!t1)
	{
		t1 = QI (QCPP_SEQ (E (e)->classname, qstr::item_health));
	}
	t0 = t0 || QF (t1);
	if (!QI (t0))
	{
		t1 = QI (E (e)->carry_use == G->health_touch);
	}
	t0 = t0 || QF (t1);
	if (!QI (t0))
	{
		// e.carry_use == MGH_horde_health_touch;
		t1 = QI (E (e)->carry_use == G->MGH_horde_health_touch);
	}
	return t0 || QF (t1);
}

// vr_carry.qc:1605
void VR_Carry_ItemsFrame (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Carry_ItemsFrame);
	float ternary, ternary_77502;
	int a, b;
	// entity a = self.offhand_held;
	a = self->offhand_held.ofs ();
	// entity b = self.mainhand_held;
	b = self->mainhand_held.ofs ();
	// self.vr_carry_items = ((a != b && VR_Carry_IsCollectable(a, TRUE)) ? 1 : 0) +
	if (a != b && qc::VR_Carry_IsCollectable (Ent (a), 1.0f))
	{
		ternary = 1.0f;
	}
	else
	{
		ternary = 0.0f;
		// ((a != b && VR_Carry_IsCollectable(b, TRUE)) ? 2 : 0);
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
	// };
}

// vr_carry.qc:1615
void VR_Carry_FullCue (Ent self, float xHand, Ent xBox)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Carry_FullCue);
	// dprint(sprintf("carry: full up (%s, hand %g)\n", xBox.classname, xHand));
	bi::dprint (bi::sprintf (qstr::carry_full_up_s_hand_g, E (xBox)->classname.bits (), xHand));
	// if(!cvar_hget(cvarh_vr_carry_full_cue) || time < self.vr_carry_fullcue)
	if (!qbi::cvar_hget (G->cvarh_vr_carry_full_cue) || G->time < self->vr_carry_fullcue)
	{
		// return;
		return;
	}
	// self.vr_carry_fullcue = time + 0.4;
	self.set (&qfields::vr_carry_fullcue, G->time + 0.400000006f);
	// sound(self, VRGetHandChannel(xHand), "vr/pack_full.wav", 0.9, ATTN_NORM);
	qc::sound (self,
	           (qk::CHAN_HAND * (xHand != qk::cVR_OffHand)) + (qk::CHAN_HAND2 * (xHand == qk::cVR_OffHand)),
	           qstr::vr_pack_full_wav,
	           0.899999976f,
	           qk::ATTN_NORM);
	// VR_Haptic_PackFull(xHand);
	qc::VR_Haptic_PackFull (xHand);
	// };
}

// vr_carry.qc:1632
void VR_Carry_Take (float xHand, Ent xBox)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Carry_Take);
	int oldSelf, oldOther;
	// VR_CollectFx_Note(xBox);
	qc::VR_CollectFx_Note (xBox);
	// entity oldSelf = self;
	oldSelf = G->self.ofs ();
	// entity oldOther = other;
	oldOther = G->other.ofs ();
	// self.touchinghand = xHand;
	game::self ().set (&qfields::touchinghand, xHand);
	// xBox.handtouch_hand = xHand;
	xBox.set (&qfields::handtouch_hand, xHand);
	// xBox.handtouch_ent = self;
	xBox.set (&qfields::handtouch_ent, G->self);
	// other = self;
	G->other = G->self;
	// self = xBox;
	G->self = xBox;
	// xBox.solid = SOLID_NOT_BUT_TOUCHABLE; // pickups ignore non-solid items; it is held as one
	xBox.set (&qfields::solid, qk::SOLID_NOT_BUT_TOUCHABLE);
	// xBox.carry_use();
	QCALLD (E (xBox)->carry_use);
	// if(xBox.model != string_null)
	if (QI (QCPP_SNE (E (xBox)->model, G->string_null)))
	{
		// xBox.solid = SOLID_NOT; // not taken (full up): still held
		xBox.set (&qfields::solid, 0.0f);
	}
	// self = oldSelf;
	G->self = Ent (oldSelf);
	// other = oldOther;
	G->other = Ent (oldOther);
	// if(xBox.model == string_null) // taken (else: full up, still held)
	if (QCPP_SEQ (E (xBox)->model, G->string_null))
	{
		// VR_Hand_Release(self, xHand, "letgo");
		qc::VR_Hand_Release (G->self, xHand, qstr::letgo);
		// xBox.carry_player = world; // (a deathmatch item comes back: carried by no one)
		xBox.set (&qfields::carry_player, G->world);
		// VR_CollectFx_Send(xHand, xBox, vr_carry_take_into);
		qc::VR_CollectFx_Send (game::self (), xHand, xBox, G->vr_carry_take_into);
	}
	// };
}

// vr_carry.qc:1663
float VR_Carry_On (Ent xBox)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Carry_On);
	float t0, t1;
	// return cvar_hget(cvarh_vr_carry) || !(xBox.flags & FL_ITEM);
	t0 = qbi::cvar_hget (G->cvarh_vr_carry);
	t1 = t0 != 0.0f;
	if (!QI (t1))
	{
		t1 = !(float)((int)E (xBox)->flags & (int)qk::FL_ITEM);
	}
	return t0 || t1;
}

// vr_carry.qc:1672
float VR_Carry_AutoCollect (float xHand, Ent xBox)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Carry_AutoCollect);
	float t2 = F (78688); // (read before written on a path: the VM's slot)
	float mode, flatObject, packs, t0, t1;
	// float mode = cvar_hget(cvarh_vr_carry_autocollect);
	mode = qbi::cvar_hget (G->cvarh_vr_carry_autocollect);
	// if(VR_FlatPlay(self) && mode < 1)
	t0 = qc::VR_FlatPlay (G->self);
	if (t0 && (mode < 1.0f))
	{
		// mode = 1;
		mode = 1.0f;
	}
	// float flatObject = VR_FlatPlay(self) && xBox.model != string_null && xBox.vr_pickup_obj && xBox.vr_pickup_obj != QVR_PICKUPOBJ_WEAPON;
	t0 = qc::VR_FlatPlay (G->self);
	t1 = t0 != 0.0f;
	if (QI (t1))
	{
		t1 = QCPP_SNE (E (xBox)->model, G->string_null);
	}
	t0 = t0 && t1;
	t1 = E (xBox)->vr_pickup_obj;
	t0 = t0 && t1;
	if (QI (t0))
	{
		t1 = E (xBox)->vr_pickup_obj != qk::QVR_PICKUPOBJ_WEAPON;
	}
	flatObject = t0 && t1;
	// float packs = mode >= 2 || (xBox.carry_fgcaught && cvar_hget(cvarh_vr_forcegrab_pack_collect) != 0);
	t0 = mode >= 2.0f;
	if (!QI (t0))
	{
		t1 = E (xBox)->carry_fgcaught;
		t2 = t1 != 0.0f;
		if (QI (t2))
		{
			t2 = qbi::cvar_hget (G->cvarh_vr_forcegrab_pack_collect) != 0.0f;
		}
		t1 = t1 && t2;
	}
	packs = t0 || t1;
	// if(!mode || xBox.carry_autotried || xBox.carry_2h || (!flatObject && !VR_Carry_IsCollectable(xBox, packs)))
	t0 = (!mode) || E (xBox)->carry_autotried;
	t1 = E (xBox)->carry_2h;
	if ((t0 || t1) || (!flatObject && !qc::VR_Carry_IsCollectable (xBox, packs)))
	{
		// return FALSE;
		return 0.0f;
	}
	// xBox.carry_autotried = TRUE;
	xBox.set (&qfields::carry_autotried, 1.0f);
	// vr_carry_take_into = QVR_CFX_INTO_HAND;
	G->vr_carry_take_into = qk::QVR_CFX_INTO_HAND;
	// VR_Carry_Take(xHand, xBox);
	qc::VR_Carry_Take (xHand, xBox);
	// vr_carry_take_into = 0;
	G->vr_carry_take_into = 0.0f;
	// if(xBox.model == string_null)
	if (QCPP_SEQ (E (xBox)->model, G->string_null))
	{
		// dprint(sprintf("carry: taken at once (hand %g)\n", xHand));
		bi::dprint (bi::sprintf (qstr::carry_taken_at_once_hand_g, xHand));
		// return TRUE;
		return 1.0f;
	}
	// VR_Carry_FullCue(xHand, xBox);
	qc::VR_Carry_FullCue (game::self (), xHand, xBox);
	// return FALSE;
	return 0.0f;
}

// vr_carry.qc:1709
float VR_Carry_AtHolster (Ent self, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Carry_AtHolster);
	float hotspot, ternary, t3, t4;
	// float hotspot = xHand == cVR_OffHand ? self.offhand_hotspot : self.mainhand_hotspot;
	if (xHand == qk::cVR_OffHand)
	{
		ternary = self->offhand_hotspot;
	}
	else
	{
		ternary = self->mainhand_hotspot;
	}
	hotspot = ternary;
	// return isHolsterHotspot(hotspot) || hotspot == QVR_HS_GRENADE_POUCH || hotspot == QVR_HS_AMMO_POUCH;
	t4 = ((hotspot >= G->QVR_HS_LEFT_SHOULDER_HOLSTER_) * (hotspot <= 9.0f)) * (hotspot != 7.0f);
	t3 = t4 || (hotspot == qk::QVR_HS_GRENADE_POUCH);
	return t3 || (hotspot == qk::QVR_HS_AMMO_POUCH);
}

// vr_carry.qc:1722
void VR_Carry_HoldGiven (Ent p, float xHand, Ent xBox)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Carry_HoldGiven);
	// if(xHand == cVR_MainHand)
	if (xHand == qk::cVR_MainHand)
	{
		// p.vr_carry_given_main = xBox;
		p.set (&qfields::vr_carry_given_main, xBox);
		// };
		return;
	}
	// p.vr_carry_given_off = xBox;
	p.set (&qfields::vr_carry_given_off, xBox);
	// };
}

// vr_carry.qc:1736
float VR_Carry_GivenHeld (Ent self, float xHand, Ent xBox)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Carry_GivenHeld);
	int given, ternary;
	// entity given = xHand == cVR_MainHand ? self.vr_carry_given_main : self.vr_carry_given_off;
	if (xHand == qk::cVR_MainHand)
	{
		ternary = self->vr_carry_given_main.ofs ();
	}
	else
	{
		ternary = self->vr_carry_given_off.ofs ();
	}
	given = ternary;
	// if(given == world)
	if (given == G->world.ofs ())
	{
		// return FALSE;
		return 0.0f;
	}
	// if(given == xBox && !VR_HandGrabUtil_IsHandGrabbing(self, xHand))
	if (given == xBox.ofs () &&
	    !(((!(!(float)((int)self->vrbits0 & (int)qk::QVR_VRBITS0_MAINHAND_GRABBING))) * (xHand != qk::cVR_OffHand)) +
	      ((!(!(float)((int)self->vrbits0 & (int)qk::QVR_VRBITS0_OFFHAND_GRABBING))) * (xHand == qk::cVR_OffHand))))
	{
		// return TRUE;
		return 1.0f;
	}
	// VR_Carry_HoldGiven(self, xHand, world);
	qc::VR_Carry_HoldGiven (self, xHand, G->world);
	// return FALSE;
	return 0.0f;
}

// A carried thing stowed at a holster (sysaudit A Holsters 2), one answer for the headset's let-go at a holster and
// flat's holster keys: a holster pickup (a key, a powerup) into its holster; anything else into the pack, or (the
// pack full: the full cue) let go loose there. False: not stowed (Take Mode 1, a grenade): the caller lets it go or
// refuses. Runs with self the player.
bool VR_Hand_StowAt (Ent p, float xHand, Ent box)
{
	QCPP_VM ();
	if (E (box)->vr_pickup_obj == G->QVR_HS_LEFT_SHOULDER_HOLSTER_) // QVR_PICKUPOBJ_HOLSTER
	{
		qc::VR_PickupObj_Holster (xHand, box);
		return true;
	}
	if (qbi::cvar_hget (G->cvarh_vr_carry_take) == 1.0f || qc::VR_Grenade_Is (box) != 0.0f)
	{
		return false;
	}
	// dprint("carry: into the pack\n");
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
	float t1 = F (77520); // (read before written on a path: the VM's slot)
	float t4 = F (77523); // (read before written on a path: the VM's slot)
	float takeMode, given, trigger, t0, t6, t7, t8;
	int box;
	glm::vec3 handRot, target, v6, v7;
	// VR_Corpse_StrikeFrame(xHand); // a blow on a corpse (vr_corpse_gib, combat.qc)
	qc::VR_Corpse_StrikeFrame (xHand);
	// entity box = VR_Carry_Held(self, xHand);
	box = qc::VR_Carry_Held (G->self, xHand).ofs ();
	// if(box != world && VR_Ragdoll_HandFrame(xHand, box))
	if (box != G->world.ofs () && qc::VR_Ragdoll_HandFrame (game::self (), xHand, Ent (box)))
	{
		// return; // (a ragdoll's limb: the engine moves it)
		return;
	}
	// if(box == world || (box.carry_2h && box == VR_Carry_Held(self, VRGetOtherHand(xHand))))
	t0 = box == G->world.ofs ();
	if (!QI (t0))
	{
		t1 = E (box)->carry_2h;
		if (t1 != 0.0f)
		{
			t4 = box ==
			     qc::VR_Carry_Held (G->self, (0.0f * (xHand != qk::cVR_OffHand)) + (xHand == qk::cVR_OffHand)).ofs ();
		}
		t1 = t1 && t4;
	}
	if (t0 || t1)
	{
		// return; // (held in both hands: VR_Carry_TwoHandFrame)
		return;
	}
	// if(box.model == string_null || box.carry_player != self || self.health <= 0 || !VR_Carry_On(box))
	t0 = QCPP_SEQ (E (box)->model, G->string_null);
	if (!QI (t0))
	{
		t1 = E (box)->carry_player != G->self;
	}
	t0 = t0 || t1;
	if (!QI (t0))
	{
		t1 = E (G->self)->health <= 0.0f;
	}
	t0 = t0 || t1;
	if (!QI (t0))
	{
		t1 = !qc::VR_Carry_On (Ent (box));
	}
	if (t0 || t1)
	{
		// dprint("carry: lost\n");
		bi::dprint (qstr::carry_lost_nl);
		// VR_Hand_Release(self, xHand, "letgo");
		qc::VR_Hand_Release (G->self, xHand, qstr::letgo);
		// if(box.carry_player == self)
		if (E (box)->carry_player == G->self)
		{
			// VR_Carry_Loose(box);
			qc::VR_Carry_Loose (Ent (box));
		}
		// return;
		return;
	}
	// VR_Carry_KeepAlive(box);
	qc::VR_Carry_KeepAlive (Ent (box));
	// portal_carry(box, self, xHand, FALSE); // also before a release in this frame
	bi::portal_carry (Ent (box), G->self, xHand, 0.0f);
	// if(VR_Carry_AutoCollect(xHand, box))
	t0 = qc::VR_Carry_AutoCollect (xHand, Ent (box)) != 0.0f;
	if (QI (t0))
	{
		// return;
		return;
	}
	// VR_Tips_Grabbed(box); // (still held: its GRABBED tips on it, once; the tutorial's keycard)
	qc::VR_Tips_Grabbed (Ent (box));
	// float takeMode = cvar_hget(cvarh_vr_carry_take);
	takeMode = qbi::cvar_hget (G->cvarh_vr_carry_take);
	// float given = VR_Carry_GivenHeld(xHand, box); // (every frame: the grip's press forgets it)
	given = qc::VR_Carry_GivenHeld (game::self (), xHand, Ent (box));
	// if(!VR_HandGrabUtil_IsHandGrabbing(self, xHand) && !given)
	// (pouchtrigger: or the trigger that took it from a pouch, held: VR_PouchTrig_Holding)
	t0 = !qc::VR_PouchTrig_Holding (G->self, xHand);
	if (t0 && (!given))
	{
		// if(VR_HandGrenade_LetGo(xHand, box))
		t0 = qc::VR_HandGrenade_LetGo (xHand, Ent (box)) != 0.0f;
		if (QI (t0))
		{
			// return;
			return;
		}
		// if(VR_Reload_LetGo(xHand, box) || VR_Reload_PouchTakesBox(xHand, box))
		t0 = qc::VR_Reload_LetGo (xHand, Ent (box));
		t1 = t0 != 0.0f;
		if (!QI (t1))
		{
			F (OFS_RETURN) = qc::VR_Reload_PouchTakesBox (xHand, Ent (box));
		}
		if (t0 || F (OFS_RETURN))
		{
			// return;
			return;
		}
		// if(box.vr_wearable)
		if (E (box)->vr_wearable != 0.0f)
		{
			// if(!VR_Armor_LetGo(xHand, box))
			t0 = qc::VR_Armor_LetGo (xHand, Ent (box));
			if (!QI (t0))
			{
				// dprint("carry: let go\n");
				bi::dprint (qstr::carry_let_go_nl);
				// VR_Carry_Release(xHand, box);
				qc::VR_Carry_Release (xHand, Ent (box));
			}
			// return;
			return;
		}
		// let go at a holster (not just out of a two-hand hold): stowed as flat's holster keys stow it (VR_Hand_StowAt)
		t0 = qc::VR_Carry_AtHolster (game::self (), xHand);
		if (QI (t0) && !qc::VR_Throw_2hRecent (E (box)->carry_2h_end) && qc::VR_Hand_StowAt (G->self, xHand, Ent (box)))
		{
			return;
		}
		// dprint("carry: let go\n");
		bi::dprint (qstr::carry_let_go_nl);
		// VR_Carry_Release(xHand, box);
		qc::VR_Carry_Release (xHand, Ent (box));
		// return;
		return;
	}
	// float trigger = VRGetFireButtonPressed(xHand);
	t7 = E (G->self)->button3 * (xHand == qk::cVR_OffHand);
	trigger = (E (G->self)->button0 * (xHand != qk::cVR_OffHand)) + t7;
	// if(box.vr_wearable)
	if (E (box)->vr_wearable != 0.0f)
	{
		// VR_Armor_HeldFrame(xHand, box); // over the torso: a haptic hint
		qc::VR_Armor_HeldFrame (game::self (), xHand, Ent (box));
		// else if(VR_HandGrenade_Trigger(xHand, box, trigger && !box.carry_trigger))
	}
	else
	{
		t6 = trigger != 0.0f;
		if (QI (t6))
		{
			t6 = !E (box)->carry_trigger;
		}
		t6 = qc::VR_HandGrenade_Trigger (xHand, Ent (box), float (trigger && t6)) != 0.0f;
		if (QI (t6))
		{
			// else if(takeMode != 0 && trigger && !box.carry_trigger && !box.vr_pickup_obj)
		}
		else
		{
			t6 = (takeMode != 0.0f) && trigger;
			if (QI (t6))
			{
				t7 = !E (box)->carry_trigger;
			}
			if ((t6 && t7) && !E (box)->vr_pickup_obj)
			{
				// box.carry_trigger = trigger;
				Ent (box).set (&qfields::carry_trigger, trigger);
				// VR_Carry_Take(xHand, box);
				qc::VR_Carry_Take (xHand, Ent (box));
				// if(box.model == string_null)
				if (QCPP_SEQ (E (box)->model, G->string_null))
				{
					// return; // taken (VR_Carry_Take let go of it)
					return;
				}
				// VR_Carry_FullCue(xHand, box); // (full up: still held)
				qc::VR_Carry_FullCue (game::self (), xHand, Ent (box));
			}
			// box.carry_trigger = trigger;
		}
	}
	Ent (box).set (&qfields::carry_trigger, trigger);
	// vector handRot = VRGetHandRot(xHand);
	handRot = (E (G->self)->handrot * float (xHand != qk::cVR_OffHand)) +
	          (E (G->self)->offhandrot * float (xHand == qk::cVR_OffHand));
	// box.carry_offset = carryplace(box, handRot, box.carry_offset);
	bi::carryplace (Ent (box), handRot, E (box)->carry_offset);
	QSETV3 (box, fld::carry_offset_x, 107938, QV (OFS_RETURN));
	// makevectors(handRot);
	bi::makevectors (handRot);
	// vector target = VRGetHandPos(xHand) + v_forward * box.carry_offset_x + v_right * box.carry_offset_y +
	v7 = (E (G->self)->handpos * float (xHand != qk::cVR_OffHand)) +
	     (E (G->self)->offhandpos * float (xHand == qk::cVR_OffHand));
	v6 = v7 + (G->v_forward * E (box)->carry_offset.x);
	v6 = v6 + (G->v_right * E (box)->carry_offset.y);
	// v_up * box.carry_offset_z;
	target = v6 + (G->v_up * E (box)->carry_offset.z);
	// if(!VR_Carry_Follow(box, target))
	t8 = qc::VR_Carry_Follow (Ent (box), target);
	if (!QI (t8))
	{
		// VR_Carry_Release(xHand, box); // stuck behind something
		qc::VR_Carry_Release (xHand, Ent (box));
		// return;
		return;
	}
	// VR_Reload_HeldFrame(xHand, box);
	qc::VR_Reload_HeldFrame (xHand, Ent (box));
	// };
}

// vr_carry.qc:1900
float VR_Carry_FollowTeleported (Ent self, Ent box, glm::vec3 target, glm::vec3 mid, float clearance)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Carry_FollowTeleported);
	float t0;
	glm::vec3 flat, dest, v0;
	// vector flat = target - self.origin;
	flat = target - self->origin;
	// flat_z = 0;
	flat.z = 0.0f;
	// if(vlen(flat) > 64)
	t0 = qbi::vlen (flat) > 64.0f;
	if (QI (t0))
	{
		// return TRUE; // (the hands not yet moved with the player)
		return 1.0f;
	}
	// traceline(self.origin + self.view_ofs, target + mid, TRUE, box); // (the walls: not the player's box, not the thing)
	v0 = self->origin + self->view_ofs;
	bi::traceline (v0, target + mid, 1.0f, box);
	// vector dest = trace_endpos;
	dest = G->trace_endpos;
	// if(trace_fraction < 1)
	if (G->trace_fraction < 1.0f)
	{
		// dest = dest + trace_plane_normal * clearance;
		dest = dest + (G->trace_plane_normal * clearance);
	}
	// dest = dest - mid;
	dest = dest - mid;
	// box.velocity = '0 0 0';
	box.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	// if(frametime > 0 && vlen(dest - box.origin) < 32)
	if (G->frametime > 0.0f && qbi::vlen (dest - E (box)->origin) < 32.0f)
	{
		// box.velocity = (dest - box.origin) * (1 / frametime);
		v0 = (dest - E (box)->origin) * (1.0f / G->frametime);
		box.set (&qfields::velocity, v0);
	}
	// setorigin(box, dest);
	bi::setorigin (box, dest);
	// return TRUE;
	return 1.0f;
}

// vr_carry.qc:1927
void VR_Carry_Teleported (Ent p, glm::vec3 xFrom)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Carry_Teleported);
	float t1;
	int a, b;
	glm::vec3 d;
	qc::VR_Embed_TakeBack (p, Str::engine ("you are teleported")); // (player11: a near exit left the hand on the body)
	// vector d = p.origin - xFrom;
	d = E (p)->origin - xFrom;
	// entity a = p.mainhand_held;
	a = E (p)->mainhand_held.ofs ();
	// entity b = p.offhand_held;
	b = E (p)->offhand_held.ofs ();
	// if(a == world && b == world)
	if ((a == G->world.ofs ()) && (b == G->world.ofs ()))
	{
		// return;
		return;
	}
	// p.carry_teleported = time + 0.3;
	t1 = QF (QCPP_ADDRESS (p, fld::carry_teleported, 108024));
	QCPP_STOREP (QI (t1), QI (G->time + 0.300000012f));
	// if(a != world && a.carry_player == p)
	if (a != G->world.ofs () && E (a)->carry_player == p)
	{
		// if(a.carry_portal > 0) { a.carry_portal = 0; }
		if (E (a)->carry_portal > 0.0f)
		{
			Ent (a).set (&qfields::carry_portal, 0.0f);
			// else { setorigin(a, a.origin + d); }
		}
		else
		{
			bi::setorigin (Ent (a), E (a)->origin + d);
			// if(b != world && b != a && b.carry_player == p)
		}
	}
	t1 = b != a;
	if (((b != G->world.ofs ()) && t1) && E (b)->carry_player == p)
	{
		// if(b.carry_portal > 0) { b.carry_portal = 0; }
		if (E (b)->carry_portal > 0.0f)
		{
			Ent (b).set (&qfields::carry_portal, 0.0f);
			// else { setorigin(b, b.origin + d); }
		}
		else
		{
			bi::setorigin (Ent (b), E (b)->origin + d);
			// dprint(sprintf("carry: teleported with the player, moved by %v\n", d));
		}
	}
	bi::dprint (bi::sprintf (qstr::carry_teleported_with_the_player_moved, d));
	// };
}

// vr_carry.qc:1959
float VR_Carry_Follow (Ent box, glm::vec3 target)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Carry_Follow);
	float clearance, t0;
	glm::vec3 wanted, from, mid, half, dest, v0;
	// vector wanted = target;
	wanted = target;
	// if(VR_FlatReload_ProcHolds(self, box))
	t0 = qc::VR_FlatReload_ProcHolds (G->self, box) != 0.0f;
	if (QI (t0))
	{
		// if(frametime > 0)
		if (G->frametime > 0.0f)
		{
			// box.velocity = (target - box.origin) * (1 / frametime);
			v0 = (target - E (box)->origin) * (1.0f / G->frametime);
			box.set (&qfields::velocity, v0);
		}
		// setorigin(box, target);
		bi::setorigin (box, target);
		// return TRUE;
		return 1.0f;
	}
	// target = carrybody(box, self, target);
	target = bi::carrybody (box, G->self, target);
	// if(trace_allsolid || carry2h::pulledOff(...)) (a large thing's middle is over 32 from its place with the hand on it)
	t0 = G->trace_allsolid != 0.0f;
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
			// dprint("carry: stopped at the body, let go\n");
			bi::dprint (qstr::carry_stopped_at_the_body_let);
			// return FALSE;
			return 0.0f;
		}
		Con_DPrintf ("carry: stopped at the body, kept: the flat throw has it\n");
		if (G->trace_allsolid != 0.0f)
		{
			target = E (box)->origin;
		}
	}
	// vector from = box.origin;
	from = E (box)->origin;
	// vector mid = '0 0 0';
	mid = glm::vec3 (0.0f, 0.0f, 0.0f);
	// float clearance = max(1, box.maxs_x);
	clearance = qbi::max_ (1.0f, E (box)->maxs.x);
	// if(box.carry_rigid == 2)
	if (E (box)->carry_rigid == 2.0f)
	{
		// mid = modelcentre(box) - box.origin;
		bi::modelcentre (box);
		mid = QV (OFS_RETURN) - E (box)->origin;
		// from = box.origin + mid;
		from = E (box)->origin + mid;
		// target = target + mid;
		target = target + mid;
		// vector half = (box.maxs - box.mins) * 0.5;
		half = (E (box)->maxs - E (box)->mins) * 0.5f;
		// clearance = max(1, min(half_x, min(half_y, half_z)));
		F (OFS_RETURN) = qbi::min_ (half.y, half.z);
		clearance = qbi::max_ (1.0f, qbi::min_ (half.x, F (OFS_RETURN)));
	}
	// if(time < self.carry_teleported)
	if (G->time < E (G->self)->carry_teleported)
	{
		// return VR_Carry_FollowTeleported(box, target - mid, mid, clearance);
		return qc::VR_Carry_FollowTeleported (game::self (), box, target - mid, mid, clearance);
	}
	// traceline(from, target, TRUE, self);
	bi::traceline (from, target, 1.0f, G->self);
	// if(VR_Prop_Kind(box) && VR_Prop_HeldSmash(box, from, target))
	t0 = qc::VR_Prop_Kind (box);
	if (t0 != 0.0f)
	{
		F (OFS_RETURN) = qc::VR_Prop_HeldSmash (box, from, target);
	}
	if (t0 && F (OFS_RETURN))
	{
		// return TRUE; // (no longer held: nothing to let go of)
		return 1.0f;
	}
	// vector dest = trace_endpos;
	dest = G->trace_endpos;
	// if(trace_fraction < 1)
	if (G->trace_fraction < 1.0f)
	{
		// dest = dest + trace_plane_normal * clearance;
		dest = dest + (G->trace_plane_normal * clearance);
	}
	// dest = dest - mid;
	dest = dest - mid;
	// target = target - mid;
	target = target - mid;
	// if(vlen(dest - target) > 32)
	t0 = qbi::vlen (dest - target) > 32.0f;
	if (QI (t0))
	{
		// dprint("carry: stuck at "); dprint(vtos(dest)); dprint(", the hand wants "); dprint(vtos(target)); dprint("\n");
		game::dprint (qstr::carry_stuck_at, dest, qstr::the_hand_wants, target, qstr::nl);
		// return FALSE;
		return 0.0f;
	}
	// if(frametime > 0)
	if (G->frametime > 0.0f)
	{
		// box.velocity = (dest - box.origin) * (1 / frametime);
		v0 = (dest - E (box)->origin) * (1.0f / G->frametime);
		box.set (&qfields::velocity, v0);
	}
	// setorigin(box, dest);
	bi::setorigin (box, dest);
	// return TRUE;
	return 1.0f;
}

// vr_carry.qc:2033
void VR_Carry_Dead (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Carry_Dead);
	float t1;
	int a, b;
	// entity a = self.mainhand_held;
	a = self->mainhand_held.ofs ();
	// entity b = self.offhand_held;
	b = self->offhand_held.ofs ();
	// if(a == world && b == world)
	t1 = b == G->world.ofs ();
	if ((a == G->world.ofs ()) && t1)
	{
		// return;
		return;
	}
	// dprint("carry: dead, let go\n");
	bi::dprint (qstr::carry_dead_let_go_nl);
	// VR_Hand_Release(self, cVR_MainHand, "letgo");
	qc::VR_Hand_Release (self, qk::cVR_MainHand, qstr::letgo);
	// VR_Hand_Release(self, cVR_OffHand, "letgo");
	qc::VR_Hand_Release (self, qk::cVR_OffHand, qstr::letgo);
	// if(a != world && a.carry_player == self)
	if (a != G->world.ofs () && E (a)->carry_player == self)
	{
		// VR_Carry_Loose(a);
		qc::VR_Carry_Loose (Ent (a));
		// a.owner = world;
		Ent (a).set (&qfields::owner, G->world);
	}
	// if(b != world && b != a && b.carry_player == self)
	t1 = b != a;
	if (((b != G->world.ofs ()) && t1) && E (b)->carry_player == self)
	{
		// VR_Carry_Loose(b);
		qc::VR_Carry_Loose (Ent (b));
		// b.owner = world;
		Ent (b).set (&qfields::owner, G->world);
	}
	// };
}

// vr_carry.qc:2060
void VR_Carry_KeepAlive (Ent box)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Carry_KeepAlive);
	float t1 = F (78698); // (read before written on a path: the VM's slot)
	int t0;
	// if(box.think == SUB_Remove && box.nextthink < time + 5)
	t0 = QI (E (box)->think == G->SUB_Remove);
	if (t0)
	{
		t1 = E (box)->nextthink < (G->time + 5.0f);
	}
	if (QF (t0) && t1)
	{
		// box.nextthink = time + 5;
		t1 = QF (QCPP_ADDRESS (box, fld::nextthink, 108245));
		QCPP_STOREP (QI (t1), QI (G->time + 5.0f));
	}
	// if(box.think2 == SUB_Remove && box.nextthink2 < time + 5)
	t0 = QI (E (box)->think2 == G->SUB_Remove);
	if (t0)
	{
		t1 = E (box)->nextthink2 < (G->time + 5.0f);
	}
	if (QF (t0) && t1)
	{
		// box.nextthink2 = time + 5;
		box.set (&qfields::nextthink2, G->time + 5.0f);
	}
	// };
}

// vr_carry.qc:2077
void VR_Carry_TrySecondHand (Ent self, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Carry_TrySecondHand);
	float other, t0;
	int t1 = I (77503); // (read before written on a path: the VM's slot)
	int box;
	// float other = cVR_MainHand;
	other = qk::cVR_MainHand;
	// if(xHand == cVR_MainHand)
	if (xHand == qk::cVR_MainHand)
	{
		// other = cVR_OffHand;
		other = qk::cVR_OffHand;
	}
	// entity box = VR_Carry_Held(self, other);
	box = qc::VR_Carry_Held (self, other).ofs ();
	// if(box == world || box.carry_player != self || box.model == string_null || VR_Carry_IsHolding(self, xHand))
	t0 = box == G->world.ofs ();
	if (!QI (t0))
	{
		t1 = QI (E (box)->carry_player != self);
	}
	t0 = t0 || QF (t1);
	if (!QI (t0))
	{
		t1 = QI (QCPP_SEQ (E (box)->model, G->string_null));
	}
	if ((t0 || QF (t1)) || qc::VR_Carry_IsHolding (self, xHand))
	{
		// return;
		return;
	}
	// if(!VR_Carry_GripPressed(self, xHand) || !VR_Hand_Free(self, xHand, 0) || !VR_HandGrabUtil_IsHandGrabbing(self, other))
	t0 = !qc::VR_Carry_GripPressed (self, xHand);
	if (!QI (t0))
	{
		t1 = QI (!qc::VR_Hand_Free (self, xHand, 0.0f));
	}
	t0 = t0 || QF (t1);
	if (!QI (t0))
	{
		t1 = QI (!(((!(!(float)((int)self->vrbits0 & (int)qk::QVR_VRBITS0_MAINHAND_GRABBING))) * (other != 0.0f)) +
		           ((!(!(float)((int)self->vrbits0 & (int)qk::QVR_VRBITS0_OFFHAND_GRABBING))) * (other == 0.0f))));
	}
	if (t0 || QF (t1))
	{
		// return;
		return;
	}
	// if(!carryreach(box, VRGetHandPos(xHand), xHand))
	t1 = QI (bi::carryreach (Ent (box),
	                         (self->handpos * float (xHand != qk::cVR_OffHand)) +
	                             (self->offhandpos * float (xHand == qk::cVR_OffHand)),
	                         xHand));
	if (!t1)
	{
		// dprint("carry: the other hand is not within reach\n");
		bi::dprint (qstr::carry_the_other_hand_is_not);
		// return;
		return;
	}
	// if(!propvalue(box, "two_hands"))
	t1 = QI (bi::propvalue (Ent (box), qstr::two_hands));
	if (!t1)
	{
		// return; // one hand only (Held Object Offsets: Two Hands)
		return;
	}
	// if(VR_FlatThrow_WindsUp(box))
	t1 = QI (qc::VR_FlatThrow_WindsUp (self, Ent (box)) != 0.0f);
	if (t1)
	{
		// return; // (flat play's throw key winds it up in one hand: the other let go for it, vr_flatgrenade.qc)
		return;
	}
	// dprint("carry: both hands\n");
	bi::dprint (qstr::carry_both_hands_nl);
	// VR_Hand_Take(self, xHand, box);
	qc::VR_Hand_Take (self, xHand, Ent (box));
	// box.carry_2h = TRUE;
	Ent (box).set (&qfields::carry_2h, 1.0f);
	// carry2h(box, self, TRUE); // the grips are kept
	bi::carry2h (Ent (box), self, 1.0f);
	// VR_SoundVaried(self, VRGetHandChannel(xHand), "knight/sword2.wav", 0.25, ATTN_NORM);
	qc::VR_SoundVaried (self,
	                    (qk::CHAN_HAND * (xHand != qk::cVR_OffHand)) + (qk::CHAN_HAND2 * (xHand == qk::cVR_OffHand)),
	                    qstr::knight_sword2_wav,
	                    0.25f,
	                    qk::ATTN_NORM);
	// VR_Haptic_GrabProp(xHand);
	qc::VR_Haptic_GrabProp (xHand);
	// };
}

// vr_carry.qc:2119
void VR_Carry_EndTwoHands (Ent self, Ent box)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Carry_EndTwoHands);
	// box.carry_2h = FALSE;
	box.set (&qfields::carry_2h, 0.0f);
	// box.carry_2h_end = time;
	box.set (&qfields::carry_2h_end, G->time);
	// VR_Hand_Release(self, cVR_OffHand, "letgo");
	qc::VR_Hand_Release (self, qk::cVR_OffHand, qstr::letgo);
	// };
}

// vr_carry.qc:2128
void VR_Carry_TwoHandFrame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Carry_TwoHandFrame);
	float gripMain, gripOff, pulledOff, letGo, keep, trigger, triggerHand, t0, t2, t4, t5, t6, t8;
	int t1 = I (77520); // (read before written on a path: the VM's slot)
	int box, ternary, ternary_77517, ternary_77518;
	glm::vec3 keptFrom, to, wanted, v0;
	// entity box = self.mainhand_held;
	box = E (G->self)->mainhand_held.ofs ();
	// if(box == world || box != self.offhand_held)
	t0 = box == G->world.ofs ();
	if (!QI (t0))
	{
		t1 = QI (box != E (G->self)->offhand_held.ofs ());
	}
	if (t0 || QF (t1))
	{
		// if(cvar_hget(cvarh_vr_carry_two_hands) && self.health > 0)
		t0 = qbi::cvar_hget (G->cvarh_vr_carry_two_hands);
		t1 = QI (t0 != 0.0f);
		if (t1)
		{
			t1 = QI (E (G->self)->health > 0.0f);
		}
		if (t0 && QF (t1))
		{
			// VR_Carry_TrySecondHand(cVR_MainHand);
			qc::VR_Carry_TrySecondHand (game::self (), qk::cVR_MainHand);
			// VR_Carry_TrySecondHand(cVR_OffHand);
			qc::VR_Carry_TrySecondHand (game::self (), qk::cVR_OffHand);
		}
		// return;
		return;
	}
	// if(box.carry_player != self && isragdoll(box))
	t0 = E (box)->carry_player != G->self;
	if (QI (t0))
	{
		bi::isragdoll (Ent (box));
	}
	if (t0 && F (OFS_RETURN))
	{
		// return; // (a ragdoll's limbs in both hands: each hand its own, VR_Ragdoll_HandFrame)
		return;
	}
	// if(box.model == string_null || box.carry_player != self || self.health <= 0 || !VR_Carry_On(box))
	t0 = QCPP_SEQ (E (box)->model, G->string_null);
	if (!QI (t0))
	{
		t1 = QI (E (box)->carry_player != G->self);
	}
	t0 = t0 || QF (t1);
	if (!QI (t0))
	{
		t1 = QI (E (G->self)->health <= 0.0f);
	}
	t0 = t0 || QF (t1);
	if (!QI (t0))
	{
		t1 = QI (!qc::VR_Carry_On (Ent (box)));
	}
	if (t0 || QF (t1))
	{
		// dprint("carry: lost (both hands)\n");
		bi::dprint (qstr::carry_lost_both_hands_nl);
		// VR_Hand_Release(self, cVR_MainHand, "letgo");
		qc::VR_Hand_Release (G->self, qk::cVR_MainHand, qstr::letgo);
		// VR_Hand_Release(self, cVR_OffHand, "letgo");
		qc::VR_Hand_Release (G->self, qk::cVR_OffHand, qstr::letgo);
		// if(box.carry_player == self)
		if (E (box)->carry_player == G->self)
		{
			// VR_Carry_Loose(box);
			qc::VR_Carry_Loose (Ent (box));
		}
		// return;
		return;
	}
	// VR_Carry_KeepAlive(box);
	qc::VR_Carry_KeepAlive (Ent (box));
	// portal_carry(box, self, cVR_MainHand, FALSE);
	bi::portal_carry (Ent (box), G->self, qk::cVR_MainHand, 0.0f);
	// box.carry_2h = TRUE;
	Ent (box).set (&qfields::carry_2h, 1.0f);
	// float gripMain = VR_HandGrabUtil_IsHandGrabbing(self, cVR_MainHand);
	t2 = !(!(float)((int)E (G->self)->vrbits0 & (int)qk::QVR_VRBITS0_MAINHAND_GRABBING));
	gripMain = t2 + ((!(!(float)((int)E (G->self)->vrbits0 & (int)qk::QVR_VRBITS0_OFFHAND_GRABBING))) * 0.0f);
	// float gripOff = VR_HandGrabUtil_IsHandGrabbing(self, cVR_OffHand);
	t6 = (float)((int)E (G->self)->vrbits0 & (int)qk::QVR_VRBITS0_OFFHAND_GRABBING);
	t8 = !(!t6);
	gripOff = ((!(!(float)((int)E (G->self)->vrbits0 & (int)qk::QVR_VRBITS0_MAINHAND_GRABBING))) * 0.0f) + t8;
	// if(!gripMain && !gripOff)
	t1 = QI (!gripOff);
	if ((!gripMain) && QF (t1))
	{
		// dprint("carry: both hands let go\n");
		bi::dprint (qstr::carry_both_hands_let_go_nl);
		// VR_Carry_EndTwoHands(box); // the main hand's frame throws it
		qc::VR_Carry_EndTwoHands (game::self (), Ent (box));
		// return;
		return;
	}
	// float pulledOff = 0;
	pulledOff = 0.0f;
	// if(time >= self.carry_teleported && !VR_FlatPlay(self))
	t0 = G->time >= E (G->self)->carry_teleported;
	if (QI (t0))
	{
		t1 = QI (!qc::VR_FlatPlay (G->self));
	}
	if (t0 && QF (t1))
	{
		// pulledOff = carry2hoff(box, self);
		pulledOff = bi::carry2hoff (Ent (box), G->self);
	}
	// if(pulledOff == 3)
	if (pulledOff == 3.0f)
	{
		// dprint("carry: both hands pulled off it, dropped\n");
		bi::dprint (qstr::carry_both_hands_pulled_off_it);
		// VR_Carry_EndTwoHands(box);
		qc::VR_Carry_EndTwoHands (game::self (), Ent (box));
		// VR_Hand_Release(self, cVR_MainHand, "letgo");
		qc::VR_Hand_Release (G->self, qk::cVR_MainHand, qstr::letgo);
		// VR_Carry_Loose(box); // its velocity: the last frame's follow
		qc::VR_Carry_Loose (Ent (box));
		// box.owner = world;
		Ent (box).set (&qfields::owner, G->world);
		// VR_Haptic_SoftKnock(cVR_MainHand);
		qc::VR_Haptic_SoftKnock (qk::cVR_MainHand);
		// VR_Haptic_SoftKnock(cVR_OffHand);
		qc::VR_Haptic_SoftKnock (qk::cVR_OffHand);
		// return;
		return;
	}
	// if(pulledOff == 1)
	if (pulledOff == 1.0f)
	{
		// gripOff = FALSE;
		gripOff = 0.0f;
		// else if(pulledOff == 2)
	}
	else if (pulledOff == 2.0f)
	{
		// gripMain = FALSE;
		gripMain = 0.0f;
	}
	// if(!gripMain || !gripOff)
	if ((!gripMain) || (!gripOff))
	{
		// float letGo = cVR_MainHand;
		letGo = qk::cVR_MainHand;
		// float keep = cVR_OffHand;
		keep = 0.0f;
		// if(gripMain)
		if (gripMain != 0.0f)
		{
			// letGo = cVR_OffHand;
			letGo = qk::cVR_OffHand;
			// keep = cVR_MainHand;
			keep = qk::cVR_MainHand;
		}
		// dprint(pulledOff ? "carry: one hand pulled off it, held in the other\n" : "carry: one hand let go, held in the other\n");
		if (pulledOff != 0.0f)
		{
			ternary = qstr::carry_one_hand_pulled_off_it.id ();
		}
		else
		{
			ternary = qstr::carry_one_hand_let_go_held.id ();
		}
		bi::dprint (Str (ternary));
		// box.carry_2h = FALSE;
		Ent (box).set (&qfields::carry_2h, 0.0f);
		// box.carry_2h_end = time;
		Ent (box).set (&qfields::carry_2h_end, G->time);
		// self.vr_2h_letgo_hand = letGo + 1; // (it strikes nothing while the other may yet throw it with both)
		game::self ().set (&qfields::vr_2h_letgo_hand, letGo + 1.0f);
		// self.vr_2h_letgo_time = time;
		game::self ().set (&qfields::vr_2h_letgo_time, G->time);
		// VR_Hand_Release(self, letGo, "letgo");
		qc::VR_Hand_Release (G->self, letGo, qstr::letgo);
		// portal_carry(box, self, keep, FALSE);
		bi::portal_carry (Ent (box), G->self, keep, 0.0f);
		// vector keptFrom = box.origin;
		keptFrom = E (box)->origin;
		// carry2hkeep(box, self, keep); // onto its grip in that hand (pulled off: carry2hoff has done it)
		bi::carry2hkeep (Ent (box), G->self, keep);
		// VR_Carry_Regrip(keep, box);
		qc::VR_Carry_Regrip (game::self (), keep, Ent (box));
		// if(cvar_hget(cvarh_developer))
		t0 = qbi::cvar_hget (G->cvarh_developer) != 0.0f;
		if (QI (t0))
		{
			// dprint(sprintf("carry: kept by hand %g, moved %.2f units by the let-go\n", keep, vlen(box.origin - keptFrom)));
			bi::dprint (bi::sprintf (qstr::carry_kept_by_hand_g_moved, keep, qbi::vlen (E (box)->origin - keptFrom)));
		}
		// VR_Haptic_SoftKnock(letGo);
		qc::VR_Haptic_SoftKnock (letGo);
		// return;
		return;
	}
	// float trigger = VRGetFireButtonPressed(cVR_MainHand);
	t0 = E (G->self)->button0;
	trigger = t0 + (E (G->self)->button3 * 0.0f);
	// float triggerHand = cVR_MainHand;
	triggerHand = qk::cVR_MainHand;
	// if(!trigger && VRGetFireButtonPressed(cVR_OffHand))
	t5 = !trigger;
	if (QI (t5))
	{
		t4 = E (G->self)->button3;
		t6 = (E (G->self)->button0 * 0.0f) + t4;
	}
	if (t5 && t6)
	{
		// trigger = TRUE;
		trigger = 1.0f;
		// triggerHand = cVR_OffHand;
		triggerHand = qk::cVR_OffHand;
	}
	// if(box.vr_wearable)
	if (E (box)->vr_wearable != 0.0f)
	{
		// VR_Armor_HeldFrame(cVR_MainHand, box); // over the torso: a haptic hint
		qc::VR_Armor_HeldFrame (game::self (), qk::cVR_MainHand, Ent (box));
		// else if(VR_HandGrenade_Trigger(triggerHand, box, trigger && !box.carry_trigger))
	}
	else
	{
		t5 = trigger != 0.0f;
		if (QI (t5))
		{
			t5 = !E (box)->carry_trigger;
		}
		t5 = qc::VR_HandGrenade_Trigger (triggerHand, Ent (box), float (trigger && t5)) != 0.0f;
		if (QI (t5))
		{
			// else if(cvar_hget(cvarh_vr_carry_take) != 0 && trigger && !box.carry_trigger)
		}
		else
		{
			t5 = qbi::cvar_hget (G->cvarh_vr_carry_take) != 0.0f;
			if ((t5 && trigger) && !E (box)->carry_trigger)
			{
				// box.carry_trigger = trigger;
				Ent (box).set (&qfields::carry_trigger, trigger);
				// VR_Carry_Take(triggerHand, box);
				qc::VR_Carry_Take (triggerHand, Ent (box));
				// if(box.model == string_null)
				if (QCPP_SEQ (E (box)->model, G->string_null))
				{
					// VR_Hand_Release(self, cVR_MainHand, "letgo");
					qc::VR_Hand_Release (G->self, qk::cVR_MainHand, qstr::letgo);
					// VR_Hand_Release(self, cVR_OffHand, "letgo");
					qc::VR_Hand_Release (G->self, qk::cVR_OffHand, qstr::letgo);
					// return; // taken
					return;
				}
				// box.carry_trigger = trigger;
			}
		}
	}
	Ent (box).set (&qfields::carry_trigger, trigger);
	// vector to = carry2h(box, self, FALSE);
	to = bi::carry2h (Ent (box), G->self, 0.0f);
	// vector wanted = to;
	wanted = to;
	// to = carrybody(box, self, to);
	to = bi::carrybody (Ent (box), G->self, to);
	// if(trace_allsolid || carry2h::pulledOff(...))
	t5 = G->trace_allsolid != 0.0f;
	if (!QI (t5))
	{
		t5 = qvr::carry2h::pulledOff (PROG_TO_EDICT (box), PROG_TO_EDICT (G->self.ofs ()), wanted, to);
	}
	if (G->trace_allsolid || t5)
	{
		// trace_allsolid ? "in solid" : "the body", vlen(to - wanted)));
		if (G->trace_allsolid != 0.0f)
		{
			ternary_77517 = qstr::in_solid.id ();
		}
		else
		{
			ternary_77517 = qstr::the_body.id ();
		}
		F (OFS_RETURN) = qbi::vlen (to - wanted);
		bi::dprint (bi::sprintf (qstr::carry_both_hands_place_kept_from, ternary_77517, F (OFS_RETURN)));
		// VR_Carry_EndTwoHands(box);
		qc::VR_Carry_EndTwoHands (game::self (), Ent (box));
		// VR_Carry_Release(cVR_MainHand, box);
		qc::VR_Carry_Release (qk::cVR_MainHand, Ent (box));
		// return;
		return;
	}
	// if(cvar_hget(cvarh_vr_carry_two_hands_solid) && time >= self.carry_teleported)
	t5 = qbi::cvar_hget (G->cvarh_vr_carry_two_hands_solid);
	t6 = t5 != 0.0f;
	if (QI (t6))
	{
		t6 = G->time >= E (G->self)->carry_teleported;
	}
	if (t5 && t6)
	{
		// if(frametime > 0)
		if (G->frametime > 0.0f)
		{
			// box.velocity = (to - box.origin) * (1 / frametime);
			v0 = (to - E (box)->origin) * (1.0f / G->frametime);
			Ent (box).set (&qfields::velocity, v0);
		}
		// setorigin(box, to);
		bi::setorigin (Ent (box), to);
		// else if(!VR_Carry_Follow(box, to))
	}
	else
	{
		t5 = qc::VR_Carry_Follow (Ent (box), to);
		if (!QI (t5))
		{
			// dprint(sprintf("carry: held in both hands, stuck behind %s\n", trace_ent ? trace_ent.classname : "the level"));
			if (G->trace_ent)
			{
				ternary_77518 = E (G->trace_ent)->classname.id ();
			}
			else
			{
				ternary_77518 = qstr::the_level.id ();
			}
			bi::dprint (bi::sprintf (qstr::carry_held_in_both_hands_stuck, ternary_77518));
			// VR_Carry_EndTwoHands(box);
			qc::VR_Carry_EndTwoHands (game::self (), Ent (box));
			// VR_Carry_Release(cVR_MainHand, box); // stuck behind something
			qc::VR_Carry_Release (qk::cVR_MainHand, Ent (box));
			// return;
			return;
		}
		// VR_Crate_SlamFrame(box); // a crate or barrel swung down from over the head onto something breaks (vr_crates.qc)
	}
	qc::VR_Crate_SlamFrame (Ent (box));
	// };
}

// vr_carry.qc:2292
float VR_Carry_GripPressed (Ent xPlayer, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Carry_GripPressed);
	// if(!VR_HandGrabUtil_IsHandGrabbing(xPlayer, xHand))
	if (!QI (((!(!(float)((int)E (xPlayer)->vrbits0 & (int)qk::QVR_VRBITS0_MAINHAND_GRABBING))) * (xHand != qk::cVR_OffHand)) +
	         ((!(!(float)((int)E (xPlayer)->vrbits0 & (int)qk::QVR_VRBITS0_OFFHAND_GRABBING))) * (xHand == qk::cVR_OffHand))))
	{
		// return FALSE;
		return 0.0f;
	}
	// if(!VR_HandGrabUtil_IsHandPrevGrabbing(xPlayer, xHand))
	if (!QI (((!(!(float)((int)E (xPlayer)->vrbits0 & (int)qk::QVR_VRBITS0_MAINHAND_PREVGRABBING))) *
	          (xHand != qk::cVR_OffHand)) +
	         ((!(!(float)((int)E (xPlayer)->vrbits0 & (int)qk::QVR_VRBITS0_OFFHAND_PREVGRABBING))) *
	          (xHand == qk::cVR_OffHand))))
	{
		// return TRUE; // pressed this frame (the press's time is recorded after the touches)
		return 1.0f;
	}
	// return time - VR_HandGrabUtil_Impl_GetLastGrabTime(xPlayer, xHand) <= VR_CARRY_GRIP_WINDOW;
	return (G->time - ((E (xPlayer)->mainhand_lastgrabtime * (xHand != qk::cVR_OffHand)) +
	                   (E (xPlayer)->offhand_lastgrabtime * (xHand == qk::cVR_OffHand)))) <= qk::VR_CARRY_GRIP_WINDOW;
}

// vr_carry.qc:2309
void VR_Ragdoll_Handtouch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Ragdoll_Handtouch);
	float t1 = F (78729); // (read before written on a path: the VM's slot)
	float hand, took;
	int t0;
	// if(other.classname != "player" || VRIsTouchingHandFake(other) || !isragdoll(self))
	t0 = QI (QCPP_SNE (E (G->other)->classname, qstr::player));
	if (!t0)
	{
		F (OFS_RETURN) = qc::VRIsTouchingHandFake (G->other);
	}
	t0 = QI (QF (t0) || F (OFS_RETURN));
	if (!t0)
	{
		t1 = !bi::isragdoll (G->self);
	}
	if (QF (t0) || t1)
	{
		// return;
		return;
	}
	// float hand = VRGetTouchingHand(other);
	hand = qc::VRGetTouchingHand (G->other);
	// if(VR_WP_HandOnPack(self, other, hand))
	t0 = QI (qc::VR_WP_HandOnPack (G->self, G->other, hand) != 0.0f);
	if (t0)
	{
		// return; // (a dead one's worn backpack: the pack's own touch takes it, vr_wornpack.qc)
		return;
	}
	// if(!VR_Carry_GripPressed(other, hand) || !VR_Hand_Free(other, hand, 0))
	t0 = QI (!qc::VR_Carry_GripPressed (G->other, hand));
	if (!t0)
	{
		t1 = !qc::VR_Hand_Free (G->other, hand, 0.0f);
	}
	if (QF (t0) || t1)
	{
		// return;
		return;
	}
	// if(self.vr_ag_tug_pl == other && (self.vr_ag_tug_hand == hand || self.vr_ag_tug_two))
	t0 = QI (E (G->self)->vr_ag_tug_pl == G->other);
	if (t0)
	{
		t1 = (E (G->self)->vr_ag_tug_hand == hand) || E (G->self)->vr_ag_tug_two;
	}
	if (QF (t0) && t1)
	{
		// return; // (the hand tugs at its weapon already: the grip's later frames take no limb)
		return;
	}
	// float took = ragdollgrab(self, other, hand);
	took = bi::ragdollgrab (G->self, G->other, hand);
	// if(took == 2)
	if (took == 2.0f)
	{
		// VR_AG_RagWeaponGrab(self, other, hand);
		qc::VR_AG_RagWeaponGrab (G->self, G->other, hand);
		// return;
		return;
	}
	// if(took)
	if (took != 0.0f)
	{
		// VR_Hand_Take(other, hand, self);
		qc::VR_Hand_Take (G->other, hand, G->self);
		// dprint("ragdoll: a limb taken by hand ");
		bi::dprint (qstr::ragdoll_a_limb_taken_by_hand);
		// dprint(ftos(hand));
		bi::dprint (bi::ftos (hand));
		// dprint("\n");
		bi::dprint (qstr::nl);
		// entity oldSelf = self;
		// self = other;
		const SelfScope selfScope (G->other);
		// VR_Haptic_RagdollTouch(hand);
		qc::VR_Haptic_RagdollTouch (hand);
		// self = oldSelf;
	}
	// };
}

// vr_carry.qc:2364
void VR_Ragdoll_LetGo (Ent self, float xHand, Ent xBox)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Ragdoll_LetGo);
	float other, twoHanded, t2, t4;
	int ternary, t3;
	// float other = VRGetOtherHand(xHand);
	other = (0.0f * (xHand != qk::cVR_OffHand)) + (xHand == qk::cVR_OffHand);
	// float twoHanded = FALSE;
	twoHanded = 0.0f;
	// if(VR_Carry_Held(self, other) == xBox)
	t2 = qc::VR_Carry_Held (self, other) == xBox;
	if (QI (t2))
	{
		// self.vr_2h_letgo_hand = xHand + 1;
		self.set (&qfields::vr_2h_letgo_hand, xHand + 1.0f);
		// self.vr_2h_letgo_time = time;
		self.set (&qfields::vr_2h_letgo_time, G->time);
		// else if(self.vr_2h_letgo_hand == other + 1 && xBox.vr_rag_letgo == self && xBox.vr_rag_letgo_hand == other + 1 &&
	}
	else
	{
		t3 = QI (other + 1.0f);
		t2 = self->vr_2h_letgo_hand == QF (t3);
		if (QI (t2))
		{
			t3 = QI (E (xBox)->vr_rag_letgo == self);
		}
		t2 = t2 && QF (t3);
		if (QI (t2))
		{
			t3 = QI (E (xBox)->vr_rag_letgo_hand == (other + 1.0f));
		}
		t2 = t2 && QF (t3);
		if (QI (t2))
		{
			// VR_Throw_2hRecent(xBox.vr_rag_letgo_time))
			F (OFS_RETURN) = qc::VR_Throw_2hRecent (E (xBox)->vr_rag_letgo_time);
		}
		if (t2 && F (OFS_RETURN))
		{
			// twoHanded = TRUE; // the other let go of it a moment ago: thrown with both
			twoHanded = 1.0f;
		}
		// xBox.vr_rag_letgo = self;
	}
	xBox.set (&qfields::vr_rag_letgo, self);
	// xBox.vr_rag_letgo_hand = xHand + 1;
	xBox.set (&qfields::vr_rag_letgo_hand, xHand + 1.0f);
	// xBox.vr_rag_letgo_time = time;
	xBox.set (&qfields::vr_rag_letgo_time, G->time);
	// dprint(sprintf("ragdoll: limb let go of by hand %g at %.2f m/s%s\n", xHand, vlen(VRGetHandThrowVel(xHand)),
	// twoHanded ? " (a two-handed throw)" : ""));
	t4 = qbi::vlen ((self->handthrowvel * float (xHand != qk::cVR_OffHand)) +
	                (self->offhandthrowvel * float (xHand == qk::cVR_OffHand)));
	if (twoHanded != 0.0f)
	{
		ternary = qstr::a_two_handed_throw.id ();
	}
	else
	{
		ternary = qstr::empty.id ();
	}
	bi::dprint (bi::sprintf (qstr::ragdoll_limb_let_go_of_by, xHand, t4, ternary));
	// if(twoHanded)
	if (twoHanded != 0.0f)
	{
		// VR_Throw_TwoHanded(self, xBox);
		qc::VR_Throw_TwoHanded (self, xBox);
	}
	// };
}

// vr_carry.qc:2391
float VR_Ragdoll_HandSpares (Ent e, Ent p, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Ragdoll_HandSpares);
	float t0, t1;
	// if(VR_Carry_Held(p, xHand) == e && e != world)
	t0 = qc::VR_Carry_Held (p, xHand) == e;
	t1 = e != G->world;
	if (t0 && t1)
	{
		// return TRUE;
		return 1.0f;
	}
	// return e.vr_rag_letgo == p && e.vr_rag_letgo_hand == xHand + 1 && time < e.vr_rag_letgo_time + VR_RAGDOLL_LETGO_SPARE;
	t0 = E (e)->vr_rag_letgo == p;
	if (QI (t0))
	{
		t1 = E (e)->vr_rag_letgo_hand == (xHand + 1.0f);
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		t1 = G->time < (E (e)->vr_rag_letgo_time + qk::VR_RAGDOLL_LETGO_SPARE);
	}
	return t0 && t1;
}

// vr_carry.qc:2403
float VR_Ragdoll_HandFrame (Ent self, float xHand, Ent xBox)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Ragdoll_HandFrame);
	float t1 = F (78741); // (read before written on a path: the VM's slot)
	int t0;
	glm::vec3 v3, v4;
	// if(xBox.carry_player == self)
	if (E (xBox)->carry_player == self)
	{
		// return FALSE;
		return 0.0f;
	}
	// if(ragdollheld(self, xHand) != 1 || self.health <= 0)
	t0 = QI (bi::ragdollheld (self, xHand) != 1.0f);
	if (!t0)
	{
		t1 = self->health <= 0.0f;
	}
	if (QF (t0) || t1)
	{
		// if(isragdoll(xBox) || ragdollheld(self, xHand) == 0)
		t0 = QI (bi::isragdoll (xBox));
		t1 = QF (t0) != 0.0f;
		if (!QI (t1))
		{
			t1 = bi::ragdollheld (self, xHand) == 0.0f;
		}
		if (QF (t0) || t1)
		{
			// dprint("ragdoll: limb lost\n");
			bi::dprint (qstr::ragdoll_limb_lost_nl);
		}
		// ragdollrelease(self, xHand, '0 0 0');
		bi::ragdollrelease (self, xHand, glm::vec3 (0.0f, 0.0f, 0.0f));
		// VR_Hand_Release(self, xHand, "letgo");
		qc::VR_Hand_Release (self, xHand, qstr::letgo);
		// return TRUE;
		return 1.0f;
	}
	// if(!VR_HandGrabUtil_IsHandGrabbing(self, xHand))
	if (!QI (((!(!(float)((int)self->vrbits0 & (int)qk::QVR_VRBITS0_MAINHAND_GRABBING))) * (xHand != qk::cVR_OffHand)) +
	         ((!(!(float)((int)self->vrbits0 & (int)qk::QVR_VRBITS0_OFFHAND_GRABBING))) * (xHand == qk::cVR_OffHand))))
	{
		// VR_Hand_Release(self, xHand, "letgo");
		qc::VR_Hand_Release (self, xHand, qstr::letgo);
		// ragdollrelease(self, xHand, VRGetHandThrowVel(xHand) * VRMetersToUnits());
		v3 = (self->handthrowvel * float (xHand != qk::cVR_OffHand)) +
		     (self->offhandthrowvel * float (xHand == qk::cVR_OffHand));
		v4 = v3 * qc::VRMetersToUnits ();
		bi::ragdollrelease (self, xHand, v4);
		// VR_Ragdoll_LetGo(xHand, xBox);
		qc::VR_Ragdoll_LetGo (self, xHand, xBox);
	}
	// return TRUE;
	return 1.0f;
}

// vr_carry.qc:2429
void VR_Carry_Handtouch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Carry_Handtouch);
	float hand, t0;
	int t1 = I (78742); // (read before written on a path: the VM's slot)
	// if(!VR_Carry_On(self) || other.classname != "player" || VRIsTouchingHandFake(other))
	t0 = !qc::VR_Carry_On (G->self);
	if (!QI (t0))
	{
		t1 = QI (QCPP_SNE (E (G->other)->classname, qstr::player));
	}
	if ((t0 || QF (t1)) || qc::VRIsTouchingHandFake (G->other))
	{
		// self.carry_use(); // the old way: touching takes it
		QCALLD (E (G->self)->carry_use);
		// return;
		return;
	}
	// if(!VR_Grab_CanTake(other, self, VR_GRAB_HAND)) (sysitems2: carried by anyone, or gone; the one set of grab rules)
	if (qc::VR_Grab_CanTake (G->other, G->self, VR_GRAB_HAND) == 0.0f)
	{
		// return;
		return;
	}
	// float hand = VRGetTouchingHand(other);
	hand = qc::VRGetTouchingHand (G->other);
	// if(!forcegrabCatching && VR_Grenade_HandTouch(other, hand))
	if (!G->forcegrabCatching && qc::VR_Grenade_HandTouch (G->other, hand))
	{
		// return;
		return;
	}
	// if(VR_Run_RefusesEnt(self))
	t0 = qc::VR_Run_RefusesEnt (G->self) != 0.0f;
	if (QI (t0))
	{
		// VR_Carry_Nudge(other, hand, self);
		qc::VR_Carry_Nudge (G->other, hand, G->self);
		// return;
		return;
	}
	// if((forcegrabCatching || ((VR_Carry_GripPressed(other, hand) || VR_Carry_FloatGraceGrip(other, hand, self)) &&
	t0 = G->forcegrabCatching != 0.0f;
	if (!QI (t0))
	{
		t0 = qc::VR_Carry_GripPressed (G->other, hand);
		t1 = QI (t0 != 0.0f);
		if (!t1)
		{
			F (OFS_RETURN) = qc::VR_Carry_FloatGraceGrip (G->other, hand, G->self);
		}
		t0 = t0 || F (OFS_RETURN);
		if (QI (t0))
		{
			// !VR_FlatThrow_Guides(other, hand))) &&
			t1 = QI (!qc::VR_FlatThrow_Guides (G->other, hand));
		}
		t0 = t0 && QF (t1);
	}
	t0 = G->forcegrabCatching || t0;
	if (QI (t0))
	{
		// VR_Hand_Free(other, hand, 0))
		F (OFS_RETURN) = qc::VR_Hand_Free (G->other, hand, 0.0f);
	}
	if (t0 && F (OFS_RETURN))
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
		// VR_Carry_Start(other, hand, self);
		qc::VR_Carry_Start (G->other, hand, G->self);
		// return;
		return;
	}
	// if(self.vr_rigid == 2 && cvar_hget(cvarh_vr_box3d_hand_push))
	if (E (G->self)->vr_rigid == 2.0f && qbi::cvar_hget (G->cvarh_vr_box3d_hand_push))
	{
		// return;
		return;
	}
	// VR_Carry_Nudge(other, hand, self);
	qc::VR_Carry_Nudge (G->other, hand, G->self);
	// };
}

// vr_carry.qc:2474
void VR_Carry_Weapontouch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Carry_Weapontouch);
	int t1 = I (78742); // (read before written on a path: the VM's slot)
	bool t0;
	// if(!VR_Carry_On(self) || other.classname != "player")
	t0 = !qc::VR_Carry_On (G->self);
	if (!t0)
	{
		t1 = QI (QCPP_SNE (E (G->other)->classname, qstr::player));
	}
	if (t0 || QF (t1))
	{
		// return;
		return;
	}
	// if(VR_Grenade_InFlight(self))
	t0 = qc::VR_Grenade_InFlight (G->self) != 0.0f;
	if (t0)
	{
		// return; // (a live grenade in flight: batted by a swing fast enough, VR_Deflect, not nudged)
		return;
	}
	// VR_Carry_Nudge(other, VRGetTouchingHand(other), self);
	F (OFS_RETURN) = qc::VRGetTouchingHand (G->other);
	qc::VR_Carry_Nudge (G->other, F (OFS_RETURN), G->self);
	// };
}

// vr_carry.qc:2497
void VR_Gib_Touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Gib_Touch);
	float speed, fast, thrown, t0, t1;
	glm::vec3 dir;
	// if(other.vr_gib && self.throwhit != QVR_THROWHIT_NEVER_HIT)
	t0 = E (G->other)->vr_gib;
	t1 = t0 != 0.0f;
	if (QI (t1))
	{
		t1 = E (G->self)->throwhit != 0.0f;
	}
	if (t0 && t1)
	{
		// return;
		return;
	}
	// float speed = vlen(self.velocity);
	speed = qbi::vlen (E (G->self)->velocity);
	// float fast = speed > 220;
	fast = speed > 220.0f;
	// if(fast && other.solid == SOLID_BSP)
	t0 = fast != 0.0f;
	if (QI (t0))
	{
		t0 = E (G->other)->solid == qk::SOLID_BSP;
	}
	if (fast && t0)
	{
		// if(!self.vr_rigid)
		if (!QI (E (G->self)->vr_rigid))
		{
			// VR_Gib_Squish(self, 0.7); // a squish (a small gib's smaller)
			qc::VR_Gib_Squish (G->self, 0.699999988f);
		}
		// if(!cvar_hget(cvarh_vr_gib_blood) || other != world)
		t0 = !qbi::cvar_hget (G->cvarh_vr_gib_blood);
		t1 = G->other != G->world;
		if (t0 || t1)
		{
			// particle2(self.origin, self.velocity * -0.1, QVR_PARTICLE_PRESET_BLOOD, 12);
			bi::particle2 (E (G->self)->origin, E (G->self)->velocity * -0.100000001f, qk::QVR_PARTICLE_PRESET_BLOOD, 12.0f);
		}
		// if(!self.vr_rigid && other.solid == SOLID_BSP)
	}
	if (!E (G->self)->vr_rigid && E (G->other)->solid == qk::SOLID_BSP)
	{
		// self.vr_rigid = 1;
		game::self ().set (&qfields::vr_rigid, 1.0f);
		// self.vr_spin = VRThrowSpinCapped(self.avelocity * 0.0087); // half its tumble, in radians
		QSETV (OFS_RETURN, qc::VRThrowSpinCapped (E (G->self)->avelocity * 0.00870000012f));
		QSETV3 (G->self, fld::vr_spin, 109152, QV (OFS_RETURN));
		// self.avelocity = '0 0 0';
		game::self ().set (&qfields::avelocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	}
	// float thrown = self.throwhit == QVR_THROWHIT_NEVER_HIT;
	thrown = E (G->self)->throwhit == qk::QVR_THROWHIT_NEVER_HIT;
	// vector dir = self.velocity;
	dir = E (G->self)->velocity;
	// forcegrabbable_touch();
	qc::forcegrabbable_touch ();
	// if(thrown && self.throwhit != QVR_THROWHIT_NEVER_HIT && other.takedamage &&
	t0 = thrown != 0.0f;
	if (QI (t0))
	{
		t0 = E (G->self)->throwhit != qk::QVR_THROWHIT_NEVER_HIT;
	}
	t1 = E (G->other)->takedamage;
	t0 = (thrown && t0) && t1;
	if (QI (t0))
	{
		// speed >= cvar_hget(cvarh_vr_gib_splat_speed) && VR_Gib_IsDestroyable(self))
		t1 = speed >= qbi::cvar_hget (G->cvarh_vr_gib_splat_speed);
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		F (OFS_RETURN) = qc::VR_Gib_IsDestroyable (G->self);
	}
	if (t0 && F (OFS_RETURN))
	{
		// dprint("gib: struck "); dprint(other.classname); dprint(" at "); dprint(ftos(speed)); dprint("\n");
		game::dprint (qstr::gib_struck, E (G->other)->classname, qstr::at, speed, qstr::nl);
		// VR_Gib_Impact(self, speed / max(1, cvar_hget(cvarh_vr_gib_splat_speed)), dir, "thrown into a monster");
		t0 = speed / qbi::max_ (1.0f, qbi::cvar_hget (G->cvarh_vr_gib_splat_speed));
		qc::VR_Gib_Impact (G->self, t0, dir, qstr::thrown_into_a_monster);
	}
	// };
}

// vr_carry.qc:2549
void VR_Gib_FadeAnew (Ent xGib)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Gib_FadeAnew);
	float t0, t1;
	// xGib.nextthink = time + 30 + random() * 15;
	t0 = G->time + 30.0f;
	t1 = qbi::random () * 15.0f;
	t0 = t0 + t1;
	xGib.set (&qfields::nextthink, t0);
	// };
}

// vr_carry.qc:2554
void VR_MakeGibGrabbable (Ent xGib)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_MakeGibGrabbable);
	float t0;
	int t1 = I (78742); // (read before written on a path: the VM's slot)
	glm::vec3 v0;
	// if(!cvar_hget(cvarh_vr_grab_gibs) || xGib.model == string_null)
	t0 = !qbi::cvar_hget (G->cvarh_vr_grab_gibs);
	if (!QI (t0))
	{
		t1 = QI (QCPP_SEQ (E (xGib)->model, G->string_null));
	}
	if (t0 || QF (t1))
	{
		// return;
		return;
	}
	// setsize(xGib, modelbounds(xGib, 0), modelbounds(xGib, 1));
	v0 = bi::modelbounds (xGib, 0.0f);
	bi::setsize (xGib, v0, bi::modelbounds (xGib, 1.0f));
	// xGib.solid = SOLID_NOT_BUT_TOUCHABLE;
	xGib.set (&qfields::solid, qk::SOLID_NOT_BUT_TOUCHABLE);
	// xGib.touch = VR_Gib_Touch;
	xGib.set (&qfields::touch, G->VR_Gib_Touch);
	// xGib.handtouch = SUB_Null; // nothing to take: VR_Carry_Setup keeps it as carry_use
	xGib.set (&qfields::handtouch, G->SUB_Null);
	// if(xGib.flags & FL_MONSTER)
	if ((float)((int)E (xGib)->flags & (int)qk::FL_MONSTER) != 0.0f)
	{
		// xGib.vr_was_monster = TRUE; // (what it drops after: still a monster's, .vr_monster_drop)
		xGib.set (&qfields::vr_was_monster, 1.0f);
	}
	// xGib.flags = (xGib.flags - (xGib.flags & FL_MONSTER)) | FL_FORCEGRABBABLE;
	t0 = (float)((int)(E (xGib)->flags - (float)((int)E (xGib)->flags & (int)qk::FL_MONSTER)) | (int)qk::FL_FORCEGRABBABLE);
	xGib.set (&qfields::flags, t0);
	// xGib.vr_gib = TRUE;
	xGib.set (&qfields::vr_gib, 1.0f);
	// xGib.vr_gib_made = time; // (harmless as a flung prop for vr_gib_spawn_harmless: VR_Prop_Flung)
	xGib.set (&qfields::vr_gib_made, G->time);
	// xGib.throwhit = QVR_THROWHIT_HIT;
	xGib.set (&qfields::throwhit, qk::QVR_THROWHIT_HIT);
	// xGib.owner = world;
	xGib.set (&qfields::owner, G->world);
	// SetThrownWeaponDealDamage(xGib, FALSE);
	qc::SetThrownWeaponDealDamage (xGib, 0.0f);
	// SetThrownWeaponDisappearOnHit(xGib, FALSE);
	qc::SetThrownWeaponDisappearOnHit (xGib, 0.0f);
	// VR_Carry_Setup(xGib);
	qc::VR_Carry_Setup (xGib);
	// xGib.vr_rigid = 0; // Quake's bounce until it first lands (VR_Gib_Touch) or is picked up; then a rigid body
	xGib.set (&qfields::vr_rigid, 0.0f);
	// if(xGib.think == SUB_Remove)
	if (E (xGib)->think == G->SUB_Remove)
	{
		// VR_Gib_FadeAnew(xGib);
		qc::VR_Gib_FadeAnew (xGib);
	}
	// };
}

// vr_carry.qc:2610
float VR_Gib_IsDestroyable (Ent xGib)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Gib_IsDestroyable);
	int t0;
	// return xGib.th_die == VR_Gib_Die && cvar_hget(cvarh_vr_gib_destroy);
	t0 = QI (E (xGib)->th_die == G->VR_Gib_Die);
	if (t0)
	{
		F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_gib_destroy);
	}
	return QF (t0) && F (OFS_RETURN);
}

// vr_carry.qc:2618
float VR_SmallGib_BlowBursts (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_SmallGib_BlowBursts);
	float t0, t1;
	// return VR_SmallGib_BlowSpared(e) && cvar_hget(cvarh_vr_smallgibs_blow_burst) && cvar_hget(cvarh_vr_smallgibs_destroy) &&
	t0 = qc::VR_SmallGib_BlowSpared (e);
	t1 = t0 != 0.0f;
	if (QI (t1))
	{
		F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_smallgibs_blow_burst);
	}
	t0 = (t0 && F (OFS_RETURN)) && qbi::cvar_hget (G->cvarh_vr_smallgibs_destroy);
	if (QI (t0))
	{
		// VR_Gib_IsDestroyable(e) && e.carry_player == world;
		F (OFS_RETURN) = qc::VR_Gib_IsDestroyable (e);
	}
	t0 = t0 && F (OFS_RETURN);
	if (QI (t0))
	{
		t1 = E (e)->carry_player == G->world;
	}
	return t0 && t1;
}

// vr_carry.qc:2629
void VR_Gib_Hit (Ent xGib, Ent, float xSpeed, glm::vec3 xStriker, Str xHow)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Gib_Hit);
	// VR_Gib_HandImpact(xGib, xSpeed, xStriker, VR_SmallGib_BlowBursts(xGib), xHow);
	qc::VR_Gib_HandImpact (xGib, xSpeed, xStriker, qc::VR_SmallGib_BlowBursts (xGib), xHow);
	// };
}

// vr_carry.qc:2635
void VR_Gib_MakeDestroyable (Ent xGib, float xHealthMult)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Gib_MakeDestroyable);
	float t1 = F (78742); // (read before written on a path: the VM's slot)
	float t0;
	// if(!xGib.vr_gib || (xGib.flags & FL_CLIENT) || !cvar_hget(cvarh_vr_gib_destroy))
	t0 = !E (xGib)->vr_gib;
	if (!QI (t0))
	{
		t1 = (float)((int)E (xGib)->flags & (int)qk::FL_CLIENT);
	}
	if ((t0 || t1) || !qbi::cvar_hget (G->cvarh_vr_gib_destroy))
	{
		// return;
		return;
	}
	// xGib.vr_gib_healthmult = xHealthMult;
	xGib.set (&qfields::vr_gib_healthmult, xHealthMult);
	// xGib.vr_gib_hp = max(1, cvar_hget(cvarh_vr_gib_health) * xHealthMult);
	t0 = qbi::cvar_hget (G->cvarh_vr_gib_health) * xHealthMult;
	xGib.set (&qfields::vr_gib_hp, qbi::max_ (1.0f, t0));
	// if(xGib.health >= 0)
	if (E (xGib)->health >= 0.0f)
	{
		// xGib.health = -1; // dead meat: a rocket's direct hit looks for some health (T_MissileTouch), a headbutt for more
		xGib.set (&qfields::health, -1.0f);
	}
	// xGib.th_die = VR_Gib_Die; // a head's own death code (it is the monster) never runs again
	xGib.set (&qfields::th_die, G->VR_Gib_Die);
	// xGib.th_pain = SUB_NullPain;
	xGib.set (&qfields::th_pain, G->SUB_NullPain);
	// xGib.takedamage = DAMAGE_NO; // until armed: VR_Gib_Think2
	xGib.set (&qfields::takedamage, 0.0f);
	// xGib.vr_gib_armtime = time + 0.2;
	xGib.set (&qfields::vr_gib_armtime, G->time + 0.200000003f);
	// xGib.think2 = VR_Gib_Think2;
	xGib.set (&qfields::think2, G->VR_Gib_Think2);
	// xGib.nextthink2 = xGib.vr_gib_armtime;
	xGib.set (&qfields::nextthink2, E (xGib)->vr_gib_armtime);
	// };
}

// vr_carry.qc:2664
float VR_Gib_TurnedByThrower (Ent g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Gib_TurnedByThrower);
	float t7 = F (78742); // (read before written on a path: the VM's slot)
	float at, ahead, t0;
	int p;
	glm::vec3 m, o, v6;
	// entity p = g.carry_letgo;
	p = E (g_)->carry_letgo.ofs ();
	// if(p == world || !(p.flags & FL_CLIENT) || cvar_hget(cvarh_vr_gib_burst_on_thrower))
	t0 = p == G->world.ofs ();
	if (!QI (t0))
	{
		t7 = !(float)((int)E (p)->flags & (int)qk::FL_CLIENT);
	}
	if ((t0 || t7) || qbi::cvar_hget (G->cvarh_vr_gib_burst_on_thrower))
	{
		// return FALSE;
		return 0.0f;
	}
	// vector m = '12 12 12';
	m = glm::vec3 (12.0f, 12.0f, 12.0f);
	// vector o = g.origin;
	o = E (g_)->origin;
	// float at = o_x >= p.absmin_x - m_x && o_y >= p.absmin_y - m_y && o_z >= p.absmin_z - m_z &&
	t0 = o.x >= (E (p)->absmin.x - m.x);
	if (QI (t0))
	{
		t7 = o.y >= (E (p)->absmin.y - m.y);
	}
	t0 = t0 && t7;
	if (QI (t0))
	{
		t7 = o.z >= (E (p)->absmin.z - m.z);
	}
	t0 = t0 && t7;
	if (QI (t0))
	{
		// o_x <= p.absmax_x + m_x && o_y <= p.absmax_y + m_y && o_z <= p.absmax_z + m_z;
		t7 = o.x <= (E (p)->absmax.x + m.x);
	}
	t0 = t0 && t7;
	if (QI (t0))
	{
		t7 = o.y <= (E (p)->absmax.y + m.y);
	}
	t0 = t0 && t7;
	if (QI (t0))
	{
		t7 = o.z <= (E (p)->absmax.z + m.z);
	}
	at = t0 && t7;
	// if(!at && vlen(o - VRGetEntHandPos(p, cVR_MainHand)) > 16 && vlen(o - VRGetEntHandPos(p, cVR_OffHand)) > 16)
	t0 = !at;
	if (QI (t0))
	{
		t7 = qbi::vlen (o - ((E (p)->handpos * 1.0f) + (E (p)->offhandpos * 0.0f))) > 16.0f;
	}
	if ((t0 && t7) && qbi::vlen (o - ((E (p)->handpos * 0.0f) + (E (p)->offhandpos * 1.0f))) > 16.0f)
	{
		// return FALSE;
		return 0.0f;
	}
	// float ahead = vlen(g.vr_gib_lastvel) * 0.03 + 12;
	t0 = qbi::vlen (E (g_)->vr_gib_lastvel) * 0.0299999993f;
	ahead = t0 + 12.0f;
	// traceline(o, o + normalize(g.vr_gib_lastvel) * ahead, TRUE, g);
	v6 = qbi::normalize (E (g_)->vr_gib_lastvel) * ahead;
	bi::traceline (o, o + v6, 1.0f, g_);
	// return trace_fraction >= 1 && !trace_startsolid;
	return (G->trace_fraction >= 1.0f) && (!G->trace_startsolid);
}

// vr_carry.qc:2688
float VR_Gib_HardThrow (Ent g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Gib_HardThrow);
	float hard, t0;
	// float hard = cvar_hget(cvarh_vr_gib_splat_throw);
	hard = qbi::cvar_hget (G->cvarh_vr_gib_splat_throw);
	// return hard > 0 && g.vr_gib_handspeed >= hard && VR_Gib_IsDestroyable(g);
	t0 = hard > 0.0f && E (g_)->vr_gib_handspeed >= hard;
	if (QI (t0))
	{
		F (OFS_RETURN) = qc::VR_Gib_IsDestroyable (g_);
	}
	return t0 && F (OFS_RETURN);
}

// vr_carry.qc:2712
float VR_Gib_BurstSpeed (Ent g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Gib_BurstSpeed);
	float mult, t0;
	// float mult = 1;
	mult = 1.0f;
	// if(g.vr_sgib)
	if (E (g_)->vr_sgib != 0.0f)
	{
		// mult = cvar_hget(cvarh_vr_gib_burst_small);
		mult = qbi::cvar_hget (G->cvarh_vr_gib_burst_small);
		// else if(g.vr_gib_healthmult >= 1.5)
	}
	else if (E (g_)->vr_gib_healthmult >= 1.5f)
	{
		// mult = cvar_hget(cvarh_vr_gib_burst_head);
		mult = qbi::cvar_hget (G->cvarh_vr_gib_burst_head);
	}
	// return max(0.1, cvar_hget(cvarh_vr_gib_burst_speed) * max(0.01, mult));
	t0 = qbi::cvar_hget (G->cvarh_vr_gib_burst_speed);
	t0 = t0 * qbi::max_ (0.00999999978f, mult);
	return qbi::max_ (0.100000001f, t0);
}

// vr_carry.qc:2729
float VR_Gib_Impact (Ent g_, float xIntensity, glm::vec3 xDir, Str xHow)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Gib_Impact);
	float t1 = F (78742); // (read before written on a path: the VM's slot)
	float full, wear, burst, t0;
	int ternary, ternary_77509;
	// if(!g.vr_gib || !VR_Gib_IsDestroyable(g))
	if (!E (g_)->vr_gib || !qc::VR_Gib_IsDestroyable (g_))
	{
		// return FALSE;
		return 0.0f;
	}
	// float full = max(1, cvar_hget(cvarh_vr_gib_health) * g.vr_gib_healthmult);
	full = qbi::max_ (1.0f, qbi::cvar_hget (G->cvarh_vr_gib_health) * E (g_)->vr_gib_healthmult);
	// float wear = 0;
	wear = 0.0f;
	// if(xIntensity >= 1)
	if (xIntensity >= 1.0f)
	{
		// wear = max(full, g.vr_gib_hp);
		wear = qbi::max_ (full, E (g_)->vr_gib_hp);
		// else if(xIntensity >= 0.5)
	}
	else if (xIntensity >= 0.5f)
	{
		// wear = full * (xIntensity * 2 - 1);
		wear = full * ((xIntensity * 2.0f) - 1.0f);
	}
	// g.vr_gib_hp = g.vr_gib_hp - wear;
	t1 = QF (QCPP_ADDRESS (g_, fld::vr_gib_hp, 109504));
	QCPP_STOREP (QI (t1), QI (E (g_)->vr_gib_hp - wear));
	// float burst = wear > 0 && g.vr_gib_hp <= 0;
	t0 = wear > 0.0f;
	if (QI (t0))
	{
		t1 = E (g_)->vr_gib_hp <= 0.0f;
	}
	burst = t0 && t1;
	// burst ? "burst" : (wear > 0 ? sprintf("worn, %.1f left", g.vr_gib_hp) : "unhurt")));
	if (burst != 0.0f)
	{
		ternary = qstr::burst.id ();
	}
	else
	{
		if (wear > 0.0f)
		{
			t0 = bi::sprintf (qstr::worn_1f_left, E (g_)->vr_gib_hp).bits ();
			ternary_77509 = QI (t0);
		}
		else
		{
			ternary_77509 = qstr::unhurt.id ();
		}
		ternary = ternary_77509;
	}
	bi::dprint (bi::sprintf (qstr::gib_impact_s_at_2f_of, xHow, xIntensity, ternary));
	// if(burst)
	if (burst != 0.0f)
	{
		// if(g.carry_player != world)
		if (E (g_)->carry_player != G->world)
		{
			// VR_Gib_KnockOut(g.carry_player, g);
			qc::VR_Gib_KnockOut (E (g_)->carry_player, g_);
		}
		// VR_Gib_Burst(g, xDir);
		qc::VR_Gib_Burst (g_, xDir);
	}
	// return burst;
	return burst;
}

// vr_carry.qc:2796
float VR_Prop_Kind (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Prop_Kind);
	float t1 = F (78742); // (read before written on a path: the VM's slot)
	float ternary, t0;
	// if(e.vr_gib)
	if (E (e)->vr_gib != 0.0f)
	{
		// return VR_Gib_IsDestroyable(e) ? VR_PROPK_GIB : VR_PROPK_NONE;
		t0 = qc::VR_Gib_IsDestroyable (e) != 0.0f;
		if (QI (t0))
		{
			ternary = qk::VR_PROPK_GIB;
			return ternary;
		}
		ternary = qk::VR_PROPK_NONE;
		return ternary;
	}
	// if(!e.takedamage || e.health <= 0 || (e.flags & (FL_MONSTER | FL_CLIENT)) || e.vr_corpse)
	t0 = !E (e)->takedamage;
	if (!QI (t0))
	{
		t1 = E (e)->health <= 0.0f;
	}
	t0 = (t0 || t1) || (float)((int)E (e)->flags & (int)40.0f);
	t1 = E (e)->vr_corpse;
	if (t0 || t1)
	{
		// return VR_PROPK_NONE;
		return 0.0f;
	}
	// if(e.vr_cratekind == 3)
	if (E (e)->vr_cratekind == 3.0f)
	{
		// return VR_PROPK_PIECE;
		return qk::VR_PROPK_PIECE;
	}
	// if(e.vr_cratekind == 1 || e.vr_cratekind == 2)
	if (E (e)->vr_cratekind == 1.0f || E (e)->vr_cratekind == 2.0f)
	{
		// return VR_PROPK_WOOD;
		return G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
	}
	// if(e.th_die == barrel_explode || e.classname == "func_explode")
	// (or Arcane Dimensions' explosive box, ad_misc_explobox*: its explobox class)
	if (E (e)->th_die == G->barrel_explode || QCPP_SEQ (E (e)->classname, qstr::func_explode) ||
	    (6650.0f != 0.0f && E (e)->ad_classtype == 6650.0f))
	{
		// return VR_PROPK_EXPLOSIVE;
		return qk::VR_PROPK_EXPLOSIVE;
	}
	// if(e.classname == "breakablewallwithrubble")
	if (QCPP_SEQ (E (e)->classname, qstr::breakablewallwithrubble))
	{
		// return VR_PROPK_STONE;
		return qk::VR_PROPK_STONE;
	}
	// return AD_BreakKind(e);
	return qc::AD_BreakKind (e);
}

// vr_carry.qc:2825
Str VR_Prop_KindName (float xKind)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Prop_KindName);
	int ternary;
	// if(xKind == VR_PROPK_GIB)
	if (xKind == qk::VR_PROPK_GIB)
	{
		// return "gib";
		return qstr::gib;
	}
	// if(xKind == VR_PROPK_PIECE)
	if (xKind == qk::VR_PROPK_PIECE)
	{
		// return "piece";
		return qstr::piece;
	}
	// if(xKind == VR_PROPK_WOOD)
	if (xKind == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		// return "wood";
		return qstr::wood;
	}
	// if(xKind == VR_PROPK_GLASS)
	if (xKind == qk::VR_PROPK_GLASS)
	{
		// return "glass";
		return qstr::glass;
	}
	// if(xKind == VR_PROPK_STONE)
	if (xKind == qk::VR_PROPK_STONE)
	{
		// return "stone";
		return qstr::stone;
	}
	// if(xKind == VR_PROPK_METAL)
	if (xKind == qk::VR_PROPK_METAL)
	{
		// return "metal";
		return qstr::metal;
	}
	// return xKind == VR_PROPK_EXPLOSIVE ? "explosive" : "none";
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
	// if(e.max_health > 0)
	if (E (e)->max_health > 0.0f)
	{
		// return e.max_health;
		return E (e)->max_health;
	}
	// if(e.vr_prop_full <= 0)
	if (E (e)->vr_prop_full <= 0.0f)
	{
		// e.vr_prop_full = max(1, e.health);
		e.set (&qfields::vr_prop_full, qbi::max_ (1.0f, E (e)->health));
	}
	// return e.vr_prop_full;
	return E (e)->vr_prop_full;
}

// vr_carry.qc:2869
float VR_Prop_BreakSpeed (Ent e, float xKind)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Prop_BreakSpeed);
	float mult, scale, t0;
	// if(xKind == VR_PROPK_GIB)
	if (xKind == qk::VR_PROPK_GIB)
	{
		// return VR_Gib_BurstSpeed(e);
		return qc::VR_Gib_BurstSpeed (e);
	}
	// if(xKind == VR_PROPK_PIECE)
	if (xKind == qk::VR_PROPK_PIECE)
	{
		// return max(0.1, cvar_hget(cvarh_vr_prop_break_piece));
		return qbi::max_ (0.100000001f, qbi::cvar_hget (G->cvarh_vr_prop_break_piece));
	}
	// float mult = cvar_hget(cvarh_vr_prop_break_wood);
	mult = qbi::cvar_hget (G->cvarh_vr_prop_break_wood);
	// if(xKind == VR_PROPK_GLASS)
	if (xKind == qk::VR_PROPK_GLASS)
	{
		// mult = cvar_hget(cvarh_vr_prop_break_glass);
		mult = qbi::cvar_hget (G->cvarh_vr_prop_break_glass);
		// else if(xKind == VR_PROPK_STONE)
	}
	else if (xKind == qk::VR_PROPK_STONE)
	{
		// mult = cvar_hget(cvarh_vr_prop_break_stone);
		mult = qbi::cvar_hget (G->cvarh_vr_prop_break_stone);
		// else if(xKind == VR_PROPK_METAL)
	}
	else if (xKind == qk::VR_PROPK_METAL)
	{
		// mult = cvar_hget(cvarh_vr_prop_break_metal);
		mult = qbi::cvar_hget (G->cvarh_vr_prop_break_metal);
		// else if(xKind == VR_PROPK_EXPLOSIVE)
	}
	else if (xKind == qk::VR_PROPK_EXPLOSIVE)
	{
		// mult = cvar_hget(cvarh_vr_prop_break_explosive);
		mult = qbi::cvar_hget (G->cvarh_vr_prop_break_explosive);
	}
	// float scale = min(2.5, max(0.5, sqrt(VR_Prop_Full(e) / VR_PROP_BREAK_HEALTH)));
	F (OFS_RETURN) = qc::VR_Prop_Full (e);
	F (OFS_RETURN) = qbi::sqrt (F (OFS_RETURN) / qk::VR_PROP_BREAK_HEALTH);
	scale = qbi::min_ (2.5f, qbi::max_ (0.5f, F (OFS_RETURN)));
	// return max(0.1, cvar_hget(cvarh_vr_prop_break_speed) * max(0.01, mult) * scale);
	t0 = qbi::cvar_hget (G->cvarh_vr_prop_break_speed);
	t0 = t0 * qbi::max_ (0.00999999978f, mult);
	return qbi::max_ (0.100000001f, t0 * scale);
}

// vr_carry.qc:2902
float VR_Prop_HandWearFrom (float xKind)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Prop_HandWearFrom);
	// if(xKind == VR_PROPK_PIECE || xKind == VR_PROPK_GIB)
	if ((xKind == qk::VR_PROPK_PIECE) || (xKind == qk::VR_PROPK_GIB))
	{
		// return 0.5;
		return 0.5f;
	}
	// return min(0.95, max(0.05, cvar_hget(cvarh_vr_prop_blow_wear)));
	F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_prop_blow_wear);
	F (OFS_RETURN) = qbi::max_ (0.0500000007f, F (OFS_RETURN));
	return qbi::min_ (0.949999988f, F (OFS_RETURN));
}

// vr_carry.qc:2914
float VR_Prop_WearFrom (Ent e, float xKind, float xIntensity, float xFrom, Str xHow)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Prop_WearFrom);
	float full, wear, t0, t1;
	int ternary, ternary_77507;
	// float full = VR_Prop_Full(e);
	full = qc::VR_Prop_Full (e);
	// float wear = 0;
	wear = 0.0f;
	// if(xIntensity >= 1)
	if (xIntensity >= 1.0f)
	{
		// wear = max(full, e.health);
		wear = qbi::max_ (full, E (e)->health);
		// else if(xIntensity >= xFrom)
	}
	else if (xIntensity >= xFrom)
	{
		// wear = full * (xIntensity - xFrom) / (1 - xFrom);
		wear = (full * (xIntensity - xFrom)) / (1.0f - xFrom);
	}
	// VR_Prop_KindName(xKind), xHow, xIntensity, VR_Prop_BreakSpeed(e, xKind), wear <= 0 ? "unhurt" :
	t0 = qc::VR_Prop_KindName (xKind).bits ();
	t1 = qc::VR_Prop_BreakSpeed (e, xKind);
	if (wear <= 0.0f)
	{
		ternary = qstr::unhurt.id ();
		// (wear >= e.health ? "broken" : sprintf("damaged by %.1f, %.1f of %.0f left", wear, e.health - wear, full))));
	}
	else
	{
		if (wear >= E (e)->health)
		{
			ternary_77507 = qstr::broken.id ();
		}
		else
		{
			ternary_77507 = bi::sprintf (qstr::damaged_by_1f_1f_of_0f, wear, E (e)->health - wear, full).id ();
		}
		ternary = ternary_77507;
	}
	bi::dprint (bi::sprintf (qstr::prop_s_s_impact_s_at, E (e)->classname.bits (), t0, xHow, xIntensity, t1, ternary));
	// return wear;
	return wear;
}

// vr_carry.qc:2933
float VR_Prop_Wear (Ent e, float xKind, float xIntensity, Str xHow)
{
	const FnFrame frame (fnum::VR_Prop_Wear);
	// return VR_Prop_WearFrom(e, xKind, xIntensity, 0.5, xHow);
	return qc::VR_Prop_WearFrom (e, xKind, xIntensity, 0.5f, xHow);
}

// vr_carry.qc:2940
float VR_Prop_Impact (Ent e, float xIntensity, glm::vec3 xDir, Str xHow, Ent xBy)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Prop_Impact);
	float t1 = F (78742); // (read before written on a path: the VM's slot)
	float kind, wear, ternary, t0;
	// float kind = VR_Prop_Kind(e);
	kind = qc::VR_Prop_Kind (e);
	// if(kind == VR_PROPK_GIB)
	if (kind == qk::VR_PROPK_GIB)
	{
		// return VR_Gib_Impact(e, xIntensity, xDir, xHow);
		return qc::VR_Gib_Impact (e, xIntensity, xDir, xHow);
	}
	// if(kind == VR_PROPK_NONE)
	if (kind == qk::VR_PROPK_NONE)
	{
		// return FALSE;
		return 0.0f;
	}
	// float wear = VR_Prop_WearFrom(e, kind, xIntensity, vr_prop_held_hit ? VR_Prop_HandWearFrom(kind) : 0.5, xHow);
	if (G->vr_prop_held_hit != 0.0f)
	{
		t0 = qc::VR_Prop_HandWearFrom (kind);
		ternary = t0;
	}
	else
	{
		ternary = 0.5f;
	}
	wear = qc::VR_Prop_WearFrom (e, kind, xIntensity, ternary, xHow);
	// if(wear <= 0)
	if (wear <= 0.0f)
	{
		// return FALSE;
		return 0.0f;
	}
	// T_Damage(e, xBy, xBy, wear);
	qc::T_Damage (e, xBy, xBy, wear);
	// return e.takedamage == DAMAGE_NO || e.health <= 0 || (kind == VR_PROPK_PIECE && e.vr_cratekind != 3);
	t0 = E (e)->takedamage == qk::DAMAGE_NO;
	if (!QI (t0))
	{
		t1 = E (e)->health <= 0.0f;
	}
	t0 = t0 || t1;
	if (!QI (t0))
	{
		t1 = kind == qk::VR_PROPK_PIECE && E (e)->vr_cratekind != 3.0f;
	}
	return t0 || t1;
}

// vr_carry.qc:2970
float VR_Prop_BlowDamage (Ent self, Ent targ, float xDamage, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Prop_BlowDamage);
	float t4 = F (77513); // (read before written on a path: the VM's slot)
	float kind, punch, heft, ternary, speed, intensity, t0;
	int ternary_77508;
	// float kind = VR_Prop_Kind(targ);
	kind = qc::VR_Prop_Kind (targ);
	// if(kind == VR_PROPK_NONE || kind == VR_PROPK_GIB || !VRHandsTracked(self) || !self.ishuman)
	t0 = (kind == qk::VR_PROPK_NONE) || (kind == qk::VR_PROPK_GIB);
	if (!QI (t0))
	{
		t4 = !(!(!(float)((int)self->vrbits0 & (int)qk::QVR_VRBITS0_HANDSTRACKED)));
	}
	if ((t0 || t4) || !self->ishuman)
	{
		// return -1;
		return -1.0f;
	}
	// if(time < targ.vr_gib_hittime + VR_GIB_HIT_GAP)
	if (G->time < (E (targ)->vr_gib_hittime + qk::VR_GIB_HIT_GAP))
	{
		// return 0;
		return 0.0f;
	}
	// targ.vr_gib_hittime = time;
	targ.set (&qfields::vr_gib_hittime, G->time);
	// float punch = cvar_hget(cvarh_vr_dmg_fist) * VR_Blow_Strength(xHand) * VR_Blow_Counter(xHand) * VR_Blow_Exhaust(xHand) *
	t0 = qbi::cvar_hget (G->cvarh_vr_dmg_fist);
	t0 = t0 * qc::VR_Blow_Strength (self, xHand);
	t0 = t0 * qc::VR_Blow_Counter (self, xHand);
	t0 = t0 * qc::VR_Blow_Exhaust (self, xHand);
	// cvar_hget(cvarh_vr_melee_dmg_multiplier) * VRMeleeDmgQuadMult();
	t0 = t0 * qbi::cvar_hget (G->cvarh_vr_melee_dmg_multiplier);
	punch = t0 * qc::VRMeleeDmgQuadMult (self);
	// float heft = punch > 0 ? sqrt(min(4, max(0.25, xDamage / punch))) : 1;
	if (punch > 0.0f)
	{
		t0 = qbi::sqrt (qbi::min_ (4.0f, qbi::max_ (0.25f, xDamage / punch)));
		ternary = t0;
	}
	else
	{
		ternary = 1.0f;
	}
	heft = ternary;
	// float speed = VR_Blow(xHand).mh_speed;
	speed = E (qc::VR_Blow (self, xHand))->mh_speed;
	// float intensity = speed * VR_Blow_Exhaust(xHand) * heft / VR_Prop_BreakSpeed(targ, kind);
	t0 = speed * qc::VR_Blow_Exhaust (self, xHand);
	t0 = t0 * heft;
	intensity = t0 / qc::VR_Prop_BreakSpeed (targ, kind);
	// return VR_Prop_WearFrom(targ, kind, intensity, VR_Prop_HandWearFrom(kind), sprintf("the %s hand's blow at %.2f m/s, heft %.2f",
	F (OFS_RETURN) = qc::VR_Prop_HandWearFrom (kind);
	// xHand == cVR_MainHand ? "main" : "off", speed, heft));
	t4 = F (OFS_RETURN);
	if (xHand == qk::cVR_MainHand)
	{
		ternary_77508 = qstr::main.id ();
	}
	else
	{
		ternary_77508 = qstr::off.id ();
	}
	bi::sprintf (qstr::the_s_hand_s_blow_at, ternary_77508, speed, heft);
	return qc::VR_Prop_WearFrom (targ, kind, intensity, t4, Str (QI (F (OFS_RETURN))));
}

// vr_carry.qc:3000
float VR_Prop_HeldSmash (Ent box, glm::vec3 xFrom, glm::vec3 xTo)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Prop_HeldSmash);
	float t5 = F (78746); // (read before written on a path: the VM's slot)
	float kind, retrace, burst, hand, ternary, into, intensity, t0;
	int t1 = I (77528); // (read before written on a path: the VM's slot)
	int what, e;
	glm::vec3 n, otherVel, to, half, v0;
	// float kind = VR_Prop_Kind(box);
	kind = qc::VR_Prop_Kind (box);
	// if(kind == VR_PROPK_NONE || box.carry_player != self || box.velocity == '0 0 0')
	t0 = kind == 0.0f;
	if (!QI (t0))
	{
		t1 = QI (E (box)->carry_player != G->self);
	}
	t0 = t0 || QF (t1);
	if (!QI (t0))
	{
		t1 = QI (qveq (E (box)->velocity, glm::vec3 (0.0f, 0.0f, 0.0f)));
	}
	if (t0 || QF (t1))
	{
		// return FALSE;
		return 0.0f;
	}
	// vector n = '0 0 0';
	n = glm::vec3 (0.0f, 0.0f, 0.0f);
	// vector otherVel = '0 0 0';
	otherVel = glm::vec3 (0.0f, 0.0f, 0.0f);
	// string what = "the level";
	what = qstr::the_level.id ();
	// float retrace = FALSE;
	retrace = 0.0f;
	// vector to = xTo;
	to = xTo;
	// if(kind != VR_PROPK_GIB && (trace_fraction >= 1 || trace_startsolid) && xTo != xFrom)
	t0 = kind != qk::VR_PROPK_GIB;
	if (QI (t0))
	{
		t1 = QI ((G->trace_fraction >= 1.0f) || G->trace_startsolid);
	}
	t0 = t0 && QF (t1);
	if (t0 && qvne (xTo, xFrom))
	{
		// vector half = (box.maxs - box.mins) * 0.5;
		half = (E (box)->maxs - E (box)->mins) * 0.5f;
		// to = xTo + normalize(xTo - xFrom) * max(1, min(half_x, min(half_y, half_z)));
		QSETV (OFS_RETURN, qbi::normalize (xTo - xFrom));
		v0 = QV (OFS_RETURN);
		F (OFS_RETURN) = qbi::min_ (half.y, half.z);
		v0 = v0 * qbi::max_ (1.0f, qbi::min_ (half.x, F (OFS_RETURN)));
		to = xTo + v0;
		// traceline(xFrom, to, TRUE, self);
		bi::traceline (xFrom, to, 1.0f, G->self);
		// retrace = TRUE;
		retrace = 1.0f;
	}
	// if(trace_fraction < 1 && !trace_startsolid)
	if ((G->trace_fraction < 1.0f) && (!G->trace_startsolid))
	{
		// n = trace_plane_normal;
		n = G->trace_plane_normal;
		// otherVel = trace_ent.velocity; // (a door, a lift)
		otherVel = E (G->trace_ent)->velocity;
		// else
		// traceline(xFrom, to, FALSE, self); // (held, it is not solid: the line passes it)
	}
	else
	{
		bi::traceline (xFrom, to, 0.0f, G->self);
		// retrace = TRUE;
		retrace = 1.0f;
		// entity e = trace_ent;
		e = G->trace_ent.ofs ();
		// if(trace_fraction < 1 && !trace_startsolid && e != world && e != box &&
		t0 = (G->trace_fraction < 1.0f) && (!G->trace_startsolid);
		t0 = t0 && (e != G->world.ofs ());
		t1 = QI (e != box.ofs ());
		t0 = t0 && QF (t1);
		if (QI (t0))
		{
			// (e.solid == SOLID_BBOX || e.solid == SOLID_SLIDEBOX || e.solid == SOLID_BSP))
			t1 = QI (E (e)->solid == qk::SOLID_BBOX);
			if (!t1)
			{
				t5 = E (e)->solid == G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
			}
			t1 = QI (QF (t1) || t5);
			if (!t1)
			{
				t5 = E (e)->solid == qk::SOLID_BSP;
			}
			t1 = QI (QF (t1) || t5);
		}
		if (t0 && QF (t1))
		{
			// n = trace_plane_normal;
			n = G->trace_plane_normal;
			// otherVel = e.velocity;
			otherVel = E (e)->velocity;
			// what = e.classname;
			what = E (e)->classname.id ();
		}
		// float burst = FALSE;
	}
	burst = 0.0f;
	// if(n != '0 0 0')
	if (qvne (n, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		// float hand = self.mainhand_held == box ? cVR_MainHand : cVR_OffHand;
		if (E (G->self)->mainhand_held == box)
		{
			ternary = qk::cVR_MainHand;
		}
		else
		{
			ternary = qk::cVR_OffHand;
		}
		hand = ternary;
		// float into = min(-((box.velocity - otherVel) * n) * (1 / VRMetersToUnits()), -(VRGetEntHandVel(self, hand) * n));
		t0 = 0.0f - qdot (E (box)->velocity - otherVel, n);
		t1 = QI (1.0f / qc::VRMetersToUnits ());
		t0 = t0 * QF (t1);
		into = qbi::min_ (t0,
		                  0.0f - qdot ((E (G->self)->handvel * float (hand != qk::cVR_OffHand)) +
		                                   (E (G->self)->offhandvel * float (hand == qk::cVR_OffHand)),
		                               n));
		// float intensity = into / VR_Prop_BreakSpeed(box, kind);
		intensity = into / qc::VR_Prop_BreakSpeed (box, kind);
		// if(intensity >= VR_Prop_HandWearFrom(kind))
		t0 = intensity >= qc::VR_Prop_HandWearFrom (kind);
		if (QI (t0))
		{
			// vr_prop_held_hit = TRUE;
			G->vr_prop_held_hit = 1.0f;
			// burst = VR_Prop_Impact(box, intensity, box.velocity, sprintf("held, smashed into %s at %.2f m/s", what, into), self);
			bi::sprintf (qstr::held_smashed_into_s_at_2f, what, into);
			burst = qc::VR_Prop_Impact (box, intensity, E (box)->velocity, Str (QI (F (OFS_RETURN))), G->self);
			// vr_prop_held_hit = FALSE;
			G->vr_prop_held_hit = 0.0f;
		}
		// if(retrace && !burst)
	}
	if (retrace && (!burst))
	{
		// traceline(xFrom, xTo, TRUE, self);
		bi::traceline (xFrom, xTo, 1.0f, G->self);
	}
	// return burst;
	return burst;
}

// vr_carry.qc:3063
float VR_Gib_HandImpact (Ent g_, float xSpeed, glm::vec3 xStriker, float xStill, Str xHow)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Gib_HandImpact);
	float into, cap, t0, t1;
	glm::vec3 rel, dir, v, v0;
	// if(time < g.vr_gib_hittime + VR_GIB_HIT_GAP)
	if (G->time < (E (g_)->vr_gib_hittime + qk::VR_GIB_HIT_GAP))
	{
		// return FALSE;
		return 0.0f;
	}
	// g.vr_gib_hittime = time;
	g_.set (&qfields::vr_gib_hittime, G->time);
	// vector rel = xStriker - g.velocity;
	rel = xStriker - E (g_)->velocity;
	// vector dir = normalize(rel);
	dir = qbi::normalize (rel);
	// if(VR_Gib_Impact(g, xSpeed / VR_Gib_BurstSpeed(g), dir, xHow) || xStill || !g.vr_gib)
	t0 = xSpeed / qc::VR_Gib_BurstSpeed (g_);
	t0 = qc::VR_Gib_Impact (g_, t0, dir, xHow);
	t1 = t0 != 0.0f;
	t0 = t0 || xStill;
	if (!QI (t0))
	{
		t1 = !E (g_)->vr_gib;
	}
	if (t0 || t1)
	{
		// return TRUE;
		return 1.0f;
	}
	// float into = rel * dir;
	into = qdot (rel, dir);
	// if(into > 0)
	if (into > 0.0f)
	{
		// vector v = g.velocity + dir * (into * (1 + max(0, min(1, cvar_hget(cvarh_vr_gib_bounce)))));
		v0 = E (g_)->velocity;
		t0 = 1.0f + qbi::max_ (0.0f, qbi::min_ (1.0f, qbi::cvar_hget (G->cvarh_vr_gib_bounce)));
		v = v0 + (dir * (into * t0));
		// float cap = 15 * VRMetersToUnits();
		cap = 15.0f * qc::VRMetersToUnits ();
		// if(vlen(v) > cap)
		t0 = qbi::vlen (v) > cap;
		if (QI (t0))
		{
			// v = normalize(v) * cap;
			v = qbi::normalize (v) * cap;
		}
		// dprint(sprintf("gib: bounced off the hit: %v to %v\n", g.velocity, v));
		bi::dprint (bi::sprintf (qstr::gib_bounced_off_the_hit_v, E (g_)->velocity, v));
		// g.velocity = v;
		g_.set (&qfields::velocity, v);
		// g.flags = g.flags - (g.flags & FL_ONGROUND);
		t0 = E (g_)->flags - (float)((int)E (g_)->flags & (int)qk::FL_ONGROUND);
		g_.set (&qfields::flags, t0);
	}
	// return TRUE;
	return 1.0f;
}

// vr_carry.qc:3095
void VR_Gib_Think2 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Gib_Think2);
	float destroyable, hardThrow, next, splat, lastSpeed, stickSpeed, into, stuck;
	int t1 = I (77515); // (read before written on a path: the VM's slot)
	int t2 = I (77516); // (read before written on a path: the VM's slot)
	int ternary, t0;
	glm::vec3 change, across, v0, v1;
	// float destroyable = VR_Gib_IsDestroyable(self);
	destroyable = qc::VR_Gib_IsDestroyable (self);
	// float hardThrow = VR_Gib_HardThrow(self);
	hardThrow = qc::VR_Gib_HardThrow (self);
	// if(!destroyable)
	if (!QI (destroyable))
	{
		// self.takedamage = DAMAGE_NO;
		self.set (&qfields::takedamage, 0.0f);
		// if(cvar_hget(cvarh_vr_gore_stick_thrown) <= 0)
		t0 = QI (qbi::cvar_hget (G->cvarh_vr_gore_stick_thrown) <= 0.0f);
		if (t0)
		{
			// self.vr_gib_flight = 0;
			self.set (&qfields::vr_gib_flight, 0.0f);
			// return;
			return;
		}
		// float next = 0;
	}
	next = 0.0f;
	// if(destroyable && !self.takedamage)
	t0 = QI (destroyable != 0.0f);
	if (t0)
	{
		t0 = QI (!self->takedamage);
	}
	if (destroyable && QF (t0))
	{
		// if(time >= self.vr_gib_armtime && self.carry_player == world)
		t0 = QI (G->time >= self->vr_gib_armtime);
		if (t0)
		{
			t1 = QI (self->carry_player == G->world);
		}
		if (QF (t0) && QF (t1))
		{
			// self.takedamage = DAMAGE_YES; // not DAMAGE_AIM: no autoaim at it
			self.set (&qfields::takedamage, qk::DAMAGE_YES);
			// else
			// next = time + 0.1; // picked up at once: armed once let go of
		}
		else
		{
			next = G->time + 0.100000001f;
			// if(self.vr_gib_flight && (time >= self.vr_gib_flight || self.carry_player != world))
		}
	}
	t0 = QI (self->vr_gib_flight);
	t1 = QI (QF (t0) != 0.0f);
	if (t1)
	{
		t1 = QI (G->time >= self->vr_gib_flight);
		if (!t1)
		{
			t2 = QI (self->carry_player != G->world);
		}
		t1 = QI (QF (t1) || QF (t2));
	}
	if (QF (t0) && QF (t1))
	{
		// self.vr_gib_flight = 0;
		self.set (&qfields::vr_gib_flight, 0.0f);
	}
	// if(self.vr_gib_flight)
	if (self->vr_gib_flight != 0.0f)
	{
		// float splat = cvar_hget(cvarh_vr_gib_splat_speed);
		splat = qbi::cvar_hget (G->cvarh_vr_gib_splat_speed);
		// vector change = self.velocity - self.vr_gib_lastvel;
		change = self->velocity - self->vr_gib_lastvel;
		// float lastSpeed = vlen(self.vr_gib_lastvel);
		lastSpeed = qbi::vlen (self->vr_gib_lastvel);
		// if(vlen(change) >= min(splat, lastSpeed * 0.5) && VR_Gib_TurnedByThrower(self))
		F (OFS_RETURN) = qbi::vlen (change);
		F (OFS_PARM0) = splat;
		F (OFS_PARM1) = lastSpeed * 0.5f;
		t0 = QI (F (OFS_RETURN));
		QCPP_BUILTIN (110195, 2, 57); // min
		t0 = QI (QF (t0) >= F (OFS_RETURN));
		if (t0)
		{
			F (OFS_RETURN) = qc::VR_Gib_TurnedByThrower (self);
		}
		if (QF (t0) && F (OFS_RETURN))
		{
			// lastSpeed, time - self.vr_gib_releasetime));
			bi::dprint (bi::sprintf (qstr::gib_turned_by_its_thrower_s, lastSpeed, G->time - self->vr_gib_releasetime));
			// self.vr_gib_lastvel = self.velocity;
			self.set (&qfields::vr_gib_lastvel, self->velocity);
			// self.nextthink2 = time + 0.01;
			self.set (&qfields::nextthink2, G->time + 0.00999999978f);
			// return;
			return;
		}
		// if(destroyable && lastSpeed >= splat && vlen(change) >= splat)
		t0 = QI (destroyable && (lastSpeed >= splat));
		if (t0)
		{
			t1 = QI (qbi::vlen (change) >= splat);
		}
		if (QF (t0) && QF (t1))
		{
			// lastSpeed, time - self.vr_gib_releasetime, vlen(self.origin - self.carry_letgo.origin), self.velocity));
			t0 = QI (G->time - self->vr_gib_releasetime);
			bi::dprint (bi::sprintf (qstr::gib_struck_the_world_at_1f,
			                         lastSpeed,
			                         t0,
			                         qbi::vlen (self->origin - E (self->carry_letgo)->origin),
			                         self->velocity));
			// VR_Gib_Impact(self, vlen(change) / max(1, splat), self.vr_gib_lastvel, "thrown into the world");
			t0 = QI (qbi::vlen (change));
			t0 = QI (QF (t0) / qbi::max_ (1.0f, splat));
			qc::VR_Gib_Impact (self, QF (t0), self->vr_gib_lastvel, qstr::thrown_into_the_world);
			// return;
			return;
		}
		// float stickSpeed = cvar_hget(cvarh_vr_gore_stick_speed);
		stickSpeed = qbi::cvar_hget (G->cvarh_vr_gore_stick_speed);
		// if(lastSpeed >= stickSpeed && vlen(change) >= max(stickSpeed, lastSpeed * 0.25) &&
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
		t0 = QI (QF (t0) && QF (t1));
		if (t0)
		{
			// (cvar_hget(cvarh_vr_gore_stick_thrown) > 0 || hardThrow))
			t1 = QI (qbi::cvar_hget (G->cvarh_vr_gore_stick_thrown) > 0.0f);
			t1 = QI (QF (t1) || hardThrow);
		}
		if (QF (t0) && QF (t1))
		{
			// traceline(self.origin, self.origin + normalize(self.vr_gib_lastvel) * 40, TRUE, self);
			v0 = self->origin;
			v1 = qbi::normalize (self->vr_gib_lastvel) * 40.0f;
			bi::traceline (self->origin, v0 + v1, 1.0f, self);
			// vector across = self.vr_gib_lastvel;
			across = self->vr_gib_lastvel;
			// across_z = 0;
			across.z = 0.0f;
			// if((trace_fraction >= 1 || trace_startsolid || trace_plane_normal_z > 0.7) && vlen(across) > 1)
			t1 = QI (G->trace_plane_normal.z > 0.699999988f);
			t0 = QI (((G->trace_fraction >= 1.0f) || G->trace_startsolid) || QF (t1));
			if (t0)
			{
				t1 = QI (qbi::vlen (across) > 1.0f);
			}
			if (QF (t0) && QF (t1))
			{
				// traceline(self.origin, self.origin + normalize(across) * 24, TRUE, self);
				v0 = self->origin;
				v1 = qbi::normalize (across) * 24.0f;
				bi::traceline (self->origin, v0 + v1, 1.0f, self);
			}
			// float into = -(self.vr_gib_lastvel * trace_plane_normal);
			into = 0.0f - qdot (self->vr_gib_lastvel, G->trace_plane_normal);
			// if(trace_fraction < 1 && !trace_startsolid && into >= stickSpeed && change * trace_plane_normal >= into * 0.25)
			t0 = QI ((G->trace_fraction < 1.0f) && (!G->trace_startsolid));
			t1 = QI (into >= stickSpeed);
			t0 = QI (QF (t0) && QF (t1));
			if (t0)
			{
				t1 = QI (qdot (change, G->trace_plane_normal) >= (into * 0.25f));
			}
			if (QF (t0) && QF (t1))
			{
				// if(hardThrow)
				if (hardThrow != 0.0f)
				{
					// "it was let go of: burst\n", self.vr_gib_handspeed, lastSpeed, into, time - self.vr_gib_releasetime));
					bi::dprint (bi::sprintf (qstr::gib_thrown_hard_the_hand_at,
					                         self->vr_gib_handspeed,
					                         lastSpeed,
					                         into,
					                         G->time - self->vr_gib_releasetime));
					// VR_Gib_Impact(self, self.vr_gib_handspeed / max(0.1, cvar_hget(cvarh_vr_gib_splat_throw)),
					t0 = QI (self->vr_gib_handspeed);
					t0 = QI (QF (t0) / qbi::max_ (0.100000001f, qbi::cvar_hget (G->cvarh_vr_gib_splat_throw)));
					// self.vr_gib_lastvel, "thrown hard into the world");
					qc::VR_Gib_Impact (self, QF (t0), self->vr_gib_lastvel, qstr::thrown_hard_into_the_world);
					// return;
					return;
				}
				// vr_gore_stick_thrown = min(1, cvar_hget(cvarh_vr_gore_stick_thrown));
				G->vr_gore_stick_thrown = qbi::min_ (1.0f, qbi::cvar_hget (G->cvarh_vr_gore_stick_thrown));
				// float stuck = VR_Gore_Stick(self, trace_endpos, trace_plane_normal, lastSpeed);
				stuck = qc::VR_Gore_Stick (self, G->trace_endpos, G->trace_plane_normal, lastSpeed);
				// vr_gore_stick_thrown = 0;
				G->vr_gore_stick_thrown = 0.0f;
				// if(stuck)
				if (stuck != 0.0f)
				{
					// self.vr_gib_flight = 0;
					self.set (&qfields::vr_gib_flight, 0.0f);
					// return; // (VR_Gib_StuckThink2 has it now)
					return;
				}
				// lastSpeed, vlen(change), time - self.vr_gib_releasetime, trace_fraction >= 1 ? " (no wall ahead)" :
			}
			F (OFS_RETURN) = qbi::vlen (change);
			t0 = QI (G->time - self->vr_gib_releasetime);
			t2 = QI (F (OFS_RETURN));
			if (G->trace_fraction >= 1.0f)
			{
				ternary = qstr::no_wall_ahead.id ();
				// sprintf(" (a surface facing %.2f up, %.0f into it)", trace_plane_normal_z, into)));
			}
			else
			{
				ternary = bi::sprintf (qstr::a_surface_facing_2f_up_0f, G->trace_plane_normal.z, into).id ();
			}
			bi::dprint (bi::sprintf (qstr::gib_struck_the_world_at_1f_2, lastSpeed, t2, t0, ternary));
		}
		// self.vr_gib_lastvel = self.velocity;
		self.set (&qfields::vr_gib_lastvel, self->velocity);
		// next = time + 0.01; // the next frame
		next = G->time + 0.00999999978f;
	}
	// if(next)
	if (next != 0.0f)
	{
		// self.nextthink2 = next;
		self.set (&qfields::nextthink2, next);
	}
	// };
}

// vr_carry.qc:3203
void VR_Gib_Released (Ent xGib, float xSpeed, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Gib_Released);
	float stick, destroyable, watch, ternary, t0, t1;
	// float stick = xGib.vr_gib && cvar_hget(cvarh_vr_gore_stick_thrown) > 0 && cvar_hget(cvarh_vr_gore) > 0 &&
	t0 = E (xGib)->vr_gib;
	t1 = t0 != 0.0f;
	if (QI (t1))
	{
		t1 = qbi::cvar_hget (G->cvarh_vr_gore_stick_thrown) > 0.0f;
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		t1 = qbi::cvar_hget (G->cvarh_vr_gore) > 0.0f;
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		// cvar_hget(cvarh_vr_gore_stick) > 0;
		t1 = qbi::cvar_hget (G->cvarh_vr_gore_stick) > 0.0f;
	}
	stick = t0 && t1;
	// float destroyable = VR_Gib_IsDestroyable(xGib);
	destroyable = qc::VR_Gib_IsDestroyable (xGib);
	// if(!destroyable && !stick)
	if ((!destroyable) && (!stick))
	{
		// return;
		return;
	}
	// xGib.vr_gib_releasetime = time;
	xGib.set (&qfields::vr_gib_releasetime, G->time);
	// xGib.vr_gib_releasehand = xHand;
	xGib.set (&qfields::vr_gib_releasehand, xHand);
	// float watch = destroyable ? cvar_hget(cvarh_vr_gib_splat_speed) : 100000;
	if (destroyable != 0.0f)
	{
		t0 = qbi::cvar_hget (G->cvarh_vr_gib_splat_speed);
		ternary = t0;
	}
	else
	{
		ternary = 100000.0f;
	}
	watch = ternary;
	// if(stick || VR_Gib_HardThrow(xGib))
	if (!(stick != 0.0f))
	{
		F (OFS_RETURN) = qc::VR_Gib_HardThrow (xGib);
	}
	if (stick || F (OFS_RETURN))
	{
		// watch = min(watch, cvar_hget(cvarh_vr_gore_stick_speed));
		watch = qbi::min_ (watch, qbi::cvar_hget (G->cvarh_vr_gore_stick_speed));
	}
	// if(xSpeed < max(1, watch))
	t0 = xSpeed < qbi::max_ (1.0f, watch);
	if (QI (t0))
	{
		// return;
		return;
	}
	// dprint("gib: thrown at "); dprint(vtos(xGib.velocity)); dprint("\n");
	game::dprint (qstr::gib_thrown_at, E (xGib)->velocity, qstr::nl);
	// xGib.vr_gib_flight = time + 3;
	xGib.set (&qfields::vr_gib_flight, G->time + 3.0f);
	// xGib.vr_gib_lastvel = xGib.velocity;
	xGib.set (&qfields::vr_gib_lastvel, E (xGib)->velocity);
	// xGib.think2 = VR_Gib_Think2;
	xGib.set (&qfields::think2, G->VR_Gib_Think2);
	// xGib.nextthink2 = time + 0.01;
	xGib.set (&qfields::nextthink2, G->time + 0.00999999978f);
	// };
}

// vr_carry.qc:3232
float VR_Gib_Damage (Ent targ, Ent inflictor, Ent, float damage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Gib_Damage);
	float t0;
	glm::vec3 dir, v0, v1;
	// if(!cvar_hget(cvarh_vr_gib_destroy))
	t0 = qbi::cvar_hget (G->cvarh_vr_gib_destroy);
	if (!QI (t0))
	{
		// targ.takedamage = DAMAGE_NO;
		targ.set (&qfields::takedamage, 0.0f);
		// return FALSE;
		return 0.0f;
	}
	// if(targ.carry_player != world || damage <= 0)
	if ((E (targ)->carry_player != G->world) || (damage <= 0.0f))
	{
		// return FALSE;
		return 0.0f;
	}
	// vector dir = '0 0 0';
	dir = glm::vec3 (0.0f, 0.0f, 0.0f);
	// if(inflictor != world && inflictor != targ)
	if ((inflictor != G->world) && (inflictor != targ))
	{
		// dir = normalize((targ.absmin + targ.absmax) * 0.5 - (inflictor.absmin + inflictor.absmax) * 0.5);
		v0 = (E (targ)->absmin + E (targ)->absmax) * 0.5f;
		dir = qbi::normalize (v0 - ((E (inflictor)->absmin + E (inflictor)->absmax) * 0.5f));
	}
	// targ.vr_gib_hp = targ.vr_gib_hp - damage;
	targ.set (&qfields::vr_gib_hp, E (targ)->vr_gib_hp - damage);
	// dprint("gib: hit by "); dprint(inflictor.classname); dprint(" for "); dprint(ftos(damage)); dprint(", ");
	// dprint(ftos(max(0, targ.vr_gib_hp))); dprint(" left\n");
	game::dprint (qstr::gib_hit_by,
	              E (inflictor)->classname,
	              qstr::for_,
	              damage,
	              qstr::comma_space,
	              qbi::max_ (0.0f, E (targ)->vr_gib_hp),
	              qstr::left_nl);
	// if(targ.vr_gib_hp <= 0)
	if (E (targ)->vr_gib_hp <= 0.0f)
	{
		// VR_Gib_Burst(targ, dir);
		qc::VR_Gib_Burst (targ, dir);
		// return TRUE;
		return 1.0f;
	}
	// targ.velocity = targ.velocity + dir * min(400, damage * 12) + '0 0 1' * min(150, damage * 4);
	v0 = E (targ)->velocity;
	v1 = dir * qbi::min_ (400.0f, damage * 12.0f);
	v0 = v0 + v1;
	v1 = glm::vec3 (0.0f, 0.0f, 1.0f) * qbi::min_ (150.0f, damage * 4.0f);
	targ.set (&qfields::velocity, v0 + v1);
	// targ.flags = targ.flags - (targ.flags & FL_ONGROUND);
	t0 = E (targ)->flags - (float)((int)E (targ)->flags & (int)qk::FL_ONGROUND);
	targ.set (&qfields::flags, t0);
	// return TRUE;
	return 1.0f;
}

// vr_carry.qc:3265
void VR_Gib_Die (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Gib_Die);
	// VR_Gib_Burst(self, '0 0 0');
	qc::VR_Gib_Burst (self, glm::vec3 (0.0f, 0.0f, 0.0f));
	// };
}

// A gib, a head or a small gib that touched a trigger_hurt (hurt_touch): gone at once in a quiet burst (its blood, no
// sound, no small gibs), the trigger left armed. fixes1206: a monster gibbed in a deadly pit left its gibs there, each
// hurt in turn (the trigger off a second after each) and burst with its sound and its small gibs, those again: the
// gib sound went on for a minute. True when it was one (hurt_touch then does nothing else).
bool VR_Gib_TriggerRemove (Ent xGib)
{
	QCPP_VM ();
	if (E (xGib)->th_die != G->VR_Gib_Die && !QI (E (xGib)->vr_sgib))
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
	// if(xHead.vr_flies)
	if (E (xHead)->vr_flies != 0.0f)
	{
		// xHead.vr_flies = FALSE;
		xHead.set (&qfields::vr_flies, 0.0f);
		// sound(xHead, 6, "misc/null.wav", 1, ATTN_STATIC);
		qc::sound (xHead, 6.0f, qstr::misc_null_wav, 1.0f, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// dprint("head: flies stopped at "); dprint(vtos(xHead.origin)); dprint("\n");
		game::dprint (qstr::head_flies_stopped_at, E (xHead)->origin, qstr::nl);
	}
	// };
}

// vr_carry.qc:3285
void VR_Head_RemoveSilenced (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Head_RemoveSilenced);
	// sound(self, 6, "misc/null.wav", 1, ATTN_STATIC);
	qc::sound (self, 6.0f, qstr::misc_null_wav, 1.0f, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// remove(self);
	bi::remove (self);
	// };
}

// vr_carry.qc:3297
void VR_BloodMist (glm::vec3 org, glm::vec3 xDir, float size)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_BloodMist);
	float i;
	glm::vec3 d, v0;
	// for(i = 0; i < 3; i++)
	i = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(i < 3.0f))
			break;
		// d_x = crandom() * 6;
		d.x = qc::crandom () * 6.0f;
		// d_y = crandom() * 6;
		d.y = qc::crandom () * 6.0f;
		// d_z = crandom() * 6;
		d.z = qc::crandom () * 6.0f;
		// particle2(org + d, d * 0.5, QVR_PARTICLE_PRESET_BLOOD, 12 * size);
		bi::particle2 (org + d, d * 0.5f, qk::QVR_PARTICLE_PRESET_BLOOD, 12.0f * size);
		// }
		i = i + 1.0f;
	}
	// for(i = 0; i < 4; i++)
	i = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(i < 4.0f))
			break;
		// d_x = crandom();
		d.x = qc::crandom ();
		// d_y = crandom();
		d.y = qc::crandom ();
		// d_z = crandom() * 0.7;
		d.z = qc::crandom () * 0.699999988f;
		// particle2(org, normalize(d) * 22, QVR_PARTICLE_PRESET_BLOOD, 8 * size);
		v0 = qbi::normalize (d) * 22.0f;
		bi::particle2 (org, v0, qk::QVR_PARTICLE_PRESET_BLOOD, 8.0f * size);
		// }
		i = i + 1.0f;
	}
	// if(xDir != '0 0 0')
	if (qvne (xDir, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		// particle2(org, normalize(xDir) * 30, QVR_PARTICLE_PRESET_BLOOD, 16 * size);
		v0 = qbi::normalize (xDir) * 30.0f;
		bi::particle2 (org, v0, qk::QVR_PARTICLE_PRESET_BLOOD, 16.0f * size);
	}
	// };
}

// vr_carry.qc:3329
glm::vec3 VR_Gib_Middle (Ent g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Gib_Middle);
	glm::vec3 f0, r0, u0, a, mid, at, v0;
	// vector f0 = v_forward, r0 = v_right, u0 = v_up; // (the caller's kept)
	f0 = G->v_forward;
	r0 = G->v_right;
	u0 = G->v_up;
	// vector a = g.angles;
	a = E (g_)->angles;
	// a_x = -a_x;
	a.x = 0.0f - a.x;
	// makevectors(a);
	bi::makevectors (a);
	// vector mid = (g.mins + g.maxs) * 0.5;
	mid = (E (g_)->mins + E (g_)->maxs) * 0.5f;
	// vector at = g.origin + v_forward * mid_x - v_right * mid_y + v_up * mid_z;
	v0 = E (g_)->origin + (G->v_forward * mid.x);
	v0 = v0 - (G->v_right * mid.y);
	at = v0 + (G->v_up * mid.z);
	// v_forward = f0;
	G->v_forward = f0;
	// v_right = r0;
	G->v_right = r0;
	// v_up = u0;
	G->v_up = u0;
	// return at;
	return at;
}

// vr_carry.qc:3344
void VR_Gib_Burst (Ent xGib, glm::vec3 xDir)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Gib_Burst);
	float size;
	int ternary, t0;
	glm::vec3 org;
	// if(xGib.vr_skewer_p != world)
	if (E (xGib)->vr_skewer_p != G->world)
	{
		// VR_Skewer_Gone(xGib); // (its think is the burst's from here)
		qc::VR_Skewer_Gone (xGib);
	}
	// vector org = VR_Gib_Middle(xGib);
	org = qc::VR_Gib_Middle (xGib);
	// dprint(sprintf("gib: burst at %v (its origin %v)\n", org, xGib.origin));
	bi::dprint (bi::sprintf (qstr::gib_burst_at_v_its_origin, org, E (xGib)->origin));
	// vr_gib_burst_at = org;
	G->vr_gib_burst_at = org;
	// float size = max(1, xGib.vr_gib_healthmult);
	size = qbi::max_ (1.0f, E (xGib)->vr_gib_healthmult);
	// if(xGib.vr_sgib)
	if (E (xGib)->vr_sgib != 0.0f)
	{
		// size = 0.35; // a small gib (vr_smallgibs_destroy): a puff
		size = 0.349999994f;
		// if(xGib.vr_sgib_id)
		if (E (xGib)->vr_sgib_id != 0.0f)
		{
			// vr_sgib_live = max(0, vr_sgib_live - 1);
			G->vr_sgib_live = qbi::max_ (0.0f, G->vr_sgib_live - 1.0f);
		}
		// xGib.vr_sgib_id = 0;
		xGib.set (&qfields::vr_sgib_id, 0.0f);
	}
	// VR_BloodMist(org, xDir, size);
	qc::VR_BloodMist (org, xDir, size);
	// VR_Gore_Burst(org, xDir, size);
	qc::VR_Gore_Burst (org, xDir, size);
	// if(!xGib.vr_sgib)
	if (!QI (E (xGib)->vr_sgib) && !gibBurstQuiet.get ()) // (a trigger's: no small gibs, VR_Gib_TriggerRemove)
	{
		// VR_SmallGib_Burst(org, xDir, size, xGib); // broken into small ones (vr_smallgibs.qc)
		qc::VR_SmallGib_Burst (org, xDir, size, xGib);
		// if(xGib.vr_gib_healthmult >= 1.5)
		if (E (xGib)->vr_gib_healthmult >= 1.5f)
		{
			// VR_SmallGib_Brains(org, xDir, FALSE, xGib); // a head: its brain too
			qc::VR_SmallGib_Brains (org, xDir, 0.0f, xGib);
		}
		// if(vr_gib_burstsoundtime != time)
	}
	if (G->vr_gib_burstsoundtime != G->time && !gibBurstQuiet.get ()) // (a trigger's: silent)
	{
		// vr_gib_burstsoundtime = time;
		G->vr_gib_burstsoundtime = G->time;
		// sound(xGib, CHAN_AUTO, "player/udeath.wav", min(1, 0.55 * size), ATTN_NORM);
		qc::sound (xGib, qk::CHAN_AUTO, qstr::player_udeath_wav, qbi::min_ (1.0f, 0.550000012f * size), qk::ATTN_NORM);
	}
	// xGib.think = xGib.vr_flies ? VR_Head_RemoveSilenced : SUB_Remove;
	if (E (xGib)->vr_flies != 0.0f)
	{
		ternary = G->VR_Head_RemoveSilenced.num ();
	}
	else
	{
		ternary = G->SUB_Remove.num ();
	}
	xGib.set (&qfields::think, game::Fn (ternary));
	// VR_Head_StopFlies(xGib);
	qc::VR_Head_StopFlies (xGib);
	// xGib.takedamage = DAMAGE_NO;
	xGib.set (&qfields::takedamage, 0.0f);
	// xGib.th_die = SUB_Null;
	xGib.set (&qfields::th_die, G->SUB_Null);
	// xGib.vr_gib_hp = 0;
	xGib.set (&qfields::vr_gib_hp, 0.0f);
	// xGib.touch = SUB_Null;
	xGib.set (&qfields::touch, G->SUB_Null);
	// xGib.handtouch = SUB_Null;
	xGib.set (&qfields::handtouch, G->SUB_Null);
	// xGib.vr_wpntouch = SUB_Null;
	xGib.set (&qfields::vr_wpntouch, G->SUB_Null);
	// xGib.vr_gib = FALSE;
	xGib.set (&qfields::vr_gib, 0.0f);
	// xGib.vr_gib_flight = 0;
	xGib.set (&qfields::vr_gib_flight, 0.0f);
	// xGib.flags = xGib.flags - (xGib.flags & FL_FORCEGRABBABLE);
	t0 = QI (E (xGib)->flags - (float)((int)E (xGib)->flags & (int)qk::FL_FORCEGRABBABLE));
	xGib.set (&qfields::flags, QF (t0));
	// xGib.movetype = MOVETYPE_NONE;
	xGib.set (&qfields::movetype, 0.0f);
	// xGib.solid = SOLID_NOT;
	xGib.set (&qfields::solid, 0.0f);
	// xGib.velocity = '0 0 0';
	xGib.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	// xGib.avelocity = '0 0 0';
	xGib.set (&qfields::avelocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	// xGib.vr_spin = '0 0 0';
	xGib.set (&qfields::vr_spin, glm::vec3 (0.0f, 0.0f, 0.0f));
	// xGib.vr_rigid = 0;
	xGib.set (&qfields::vr_rigid, 0.0f);
	// xGib.effects = 0;
	xGib.set (&qfields::effects, 0.0f);
	// xGib.model = string_null;
	xGib.set (&qfields::model, G->string_null);
	// xGib.modelindex = 0;
	xGib.set (&qfields::modelindex, 0.0f);
	// setorigin(xGib, xGib.origin);
	bi::setorigin (xGib, E (xGib)->origin);
	// xGib.nextthink = time + 0.1;
	xGib.set (&qfields::nextthink, G->time + 0.100000001f);
	// xGib.think2 = SUB_Null;
	xGib.set (&qfields::think2, G->SUB_Null);
	// xGib.nextthink2 = 0;
	xGib.set (&qfields::nextthink2, 0.0f);
	// };
}

// vr_carry.qc:3426
float VR_Dummy_Clean (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Dummy_Clean);
	float t0;
	bool t1;
	// return VR_IsDummy(e) && !cvar_hget(cvarh_vr_dummy_gore);
	t0 = qc::VR_IsDummy (e);
	t1 = t0 != 0.0f;
	if (t1)
	{
		t1 = !qbi::cvar_hget (G->cvarh_vr_dummy_gore);
	}
	return t0 && t1;
}

// vr_carry.qc:3433
float VR_Gore_Bleeds (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Gore_Bleeds);
	float t0;
	bool t1;
	// return VR_Hit_TargetBleeds(e) && cvar_hget(cvarh_vr_gore) > 0;
	t0 = qc::VR_Hit_TargetBleeds (e);
	t1 = t0 != 0.0f;
	if (t1)
	{
		t1 = qbi::cvar_hget (G->cvarh_vr_gore) > 0.0f;
	}
	return t0 && t1;
}

// vr_carry.qc:3441
void VR_Gore_Hit (Ent targ, Ent inflictor, Ent attacker, float take)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Gore_Hit);
	float t1 = F (78746); // (read before written on a path: the VM's slot)
	float kind, t0;
	glm::vec3 org, dir, v0;
	// if(take <= 0 || !VR_Gore_Bleeds(targ) || !VR_Hit_Bleeds(inflictor, attacker))
	t0 = take <= 0.0f;
	if (!QI (t0))
	{
		t1 = !qc::VR_Gore_Bleeds (targ);
	}
	if ((t0 || t1) || !qc::VR_Hit_Bleeds (inflictor, attacker))
	{
		// return;
		return;
	}
	// float kind = 0;
	kind = 0.0f;
	// if(VR_Hit_Blast(inflictor, attacker))
	t0 = gibblast::direct (targ) || qc::VR_Hit_Blast (inflictor, attacker) != 0.0f;
	if (QI (t0))
	{
		// kind = 2;
		kind = 2.0f;
		// else if(hit_kind == QVR_HITKIND_MELEE || hit_kind == QVR_HITKIND_HEADBUTT || hit_kind == QVR_HITKIND_BASH ||
	}
	else
	{
		t0 = (G->hit_kind == qk::QVR_HITKIND_MELEE) || (G->hit_kind == qk::QVR_HITKIND_HEADBUTT);
		t0 = t0 || (G->hit_kind == G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// hit_kind == QVR_HITKIND_SHOVE)
		if (t0 || (G->hit_kind == qk::QVR_HITKIND_SHOVE))
		{
			// kind = 3;
			kind = 3.0f;
			// else if(VR_Hit_Pellets() > 1)
		}
		else
		{
			t0 = qc::VR_Hit_Pellets () > 1.0f;
			if (QI (t0))
			{
				// kind = 1;
				kind = 1.0f;
			}
			// VR_Hit_Where(targ, inflictor, attacker, hit_dir); // (VR_Hit_Where: the one rule)
		}
	}
	qc::VR_Hit_Where (targ, inflictor, attacker, G->hit_dir);
	// vector org = hit_where;
	org = G->hit_where;
	// vector dir = hit_whereway;
	dir = G->hit_whereway;
	// if(dir == '0 0 0')
	if (qveq (dir, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		// return;
		return;
	}
	// vr_gore_sent++;
	G->vr_gore_sent = G->vr_gore_sent + 1.0f;
	// particle2(org, normalize(dir) * 7, QVR_GORE_HIT, min(999, ceil(take)) + kind * 1000);
	v0 = qbi::normalize (dir) * 7.0f;
	F (OFS_RETURN) = qbi::ceil (take);
	F (OFS_RETURN) = qbi::min_ (999.0f, F (OFS_RETURN));
	bi::particle2 (org, v0, qk::QVR_GORE_HIT, F (OFS_RETURN) + (kind * 1000.0f));
	// };
}

// vr_carry.qc:3475
void VR_Gore_Burst (glm::vec3 org, glm::vec3 xDir, float xSize)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Gore_Burst);
	glm::vec3 d;
	bool t0;
	// if(cvar_hget(cvarh_vr_gore) <= 0)
	t0 = qbi::cvar_hget (G->cvarh_vr_gore) <= 0.0f;
	if (t0)
	{
		// return;
		return;
	}
	// vector d = '0 0 0';
	d = glm::vec3 (0.0f, 0.0f, 0.0f);
	// if(xDir != '0 0 0')
	if (qvne (xDir, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		// d = normalize(xDir) * 7;
		d = qbi::normalize (xDir) * 7.0f;
	}
	// particle2(org, d, QVR_GORE_BURST, rint(xSize * 10));
	bi::particle2 (org, d, qk::QVR_GORE_BURST, qbi::rint (xSize * 10.0f));
	// };
}

// vr_carry.qc:3490
void VR_Gore_Gibbed (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Gore_Gibbed);
	glm::vec3 dir;
	// vector dir = '0 0 0';
	dir = glm::vec3 (0.0f, 0.0f, 0.0f);
	// if(damage_inflictor != world && damage_inflictor != self)
	if ((G->damage_inflictor != G->world) && (G->damage_inflictor != self))
	{
		// dir = self.origin - (damage_inflictor.absmin + damage_inflictor.absmax) * 0.5;
		dir = self->origin - ((E (G->damage_inflictor)->absmin + E (G->damage_inflictor)->absmax) * 0.5f);
	}
	// VR_Gore_Burst(self.origin, dir, 2);
	qc::VR_Gore_Burst (self->origin, dir, 2.0f);
	// };
}

// vr_carry.qc:3501
void VR_Gore_Killed (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Gore_Killed);
	float t0, t1;
	glm::vec3 v0;
	// if(!VR_Gore_Bleeds(e) || e.vr_gib || e.movetype == MOVETYPE_BOUNCE || e.model == string_null ||
	t0 = !qc::VR_Gore_Bleeds (e);
	t1 = E (e)->vr_gib;
	t0 = t0 || t1;
	if (!QI (t0))
	{
		t1 = E (e)->movetype == qk::MOVETYPE_BOUNCE;
	}
	t0 = t0 || t1;
	if (!QI (t0))
	{
		t1 = QCPP_SEQ (E (e)->model, G->string_null);
	}
	t0 = t0 || t1;
	if (!QI (t0))
	{
		// (e.flags & FL_SWIM))
		t1 = (float)((int)E (e)->flags & (int)qk::FL_SWIM);
	}
	if (t0 || t1)
	{
		// return;
		return;
	}
	// particle2(e.origin, '1 0 0' * min(7.9, max(16, e.maxs_x) / 8), QVR_GORE_CORPSE, 1);
	t0 = qbi::max_ (16.0f, E (e)->maxs.x) / 8.0f;
	v0 = glm::vec3 (1.0f, 0.0f, 0.0f) * qbi::min_ (7.9000001f, t0);
	bi::particle2 (E (e)->origin, v0, qk::QVR_GORE_CORPSE, 1.0f);
	// };
}

// vr_carry.qc:3512
glm::vec3 VR_Gore_Fling (glm::vec3 v)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Gore_Fling);
	float lvl, t0, t1;
	// float lvl = cvar_hget(cvarh_vr_gore);
	lvl = qbi::cvar_hget (G->cvarh_vr_gore);
	// (gibblast: a blast's gibs harder too, but along their way from it, not up)
	if (gibblast::active ())
		return lvl >= 2.0f ? v * 1.3f : v;
	// if(lvl >= 2)
	if (lvl >= 2.0f)
	{
		// v = v * 1.3;
		v = v * 1.29999995f;
		// v_z = v_z + 150 + random() * 100;
		t0 = v.z + 150.0f;
		t1 = qbi::random () * 100.0f;
		v.z = t0 + t1;
		// return v;
		return v;
	}
	// else if(lvl >= 1)
	if (lvl >= 1.0f)
	{
		// v_z = v_z + 50;
		v.z = v.z + 50.0f;
	}
	// return v;
	return v;
}

// vr_carry.qc:3534
float VR_Gore_Stick (Ent g_, glm::vec3 at, glm::vec3 normal, float xSpeed)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Gore_Stick);
	float lvl, stick, chance, ternary, ternary_77511, t0, t1;
	// float lvl = cvar_hget(cvarh_vr_gore);
	lvl = qbi::cvar_hget (G->cvarh_vr_gore);
	// float stick = cvar_hget(cvarh_vr_gore_stick);
	stick = qbi::cvar_hget (G->cvarh_vr_gore_stick);
	// if(lvl <= 0 || stick <= 0 || xSpeed < cvar_hget(cvarh_vr_gore_stick_speed) || g.carry_player != world || g.vr_gib_stuck)
	t1 = stick <= 0.0f;
	t0 = (lvl <= 0.0f) || t1;
	if (!QI (t0))
	{
		t1 = xSpeed < qbi::cvar_hget (G->cvarh_vr_gore_stick_speed);
	}
	t0 = (t0 || t1) || E (g_)->carry_player != G->world;
	if (t0 || E (g_)->vr_gib_stuck)
	{
		// return FALSE;
		return 0.0f;
	}
	// if(normal_z < -0.7)
	if (normal.z < -0.699999988f)
	{
		// chance = lvl >= 2 ? 0.75 : 0.3; // a ceiling
		if (lvl >= 2.0f)
		{
			ternary = 0.75f;
		}
		else
		{
			ternary = 0.300000012f;
		}
		chance = ternary;
		// else if(normal_z > -0.3 && normal_z < 0.3)
	}
	else if ((normal.z > -0.300000012f) && (normal.z < 0.300000012f))
	{
		// chance = lvl >= 2 ? 0.35 : 0.1; // a wall
		if (lvl >= 2.0f)
		{
			ternary_77511 = 0.349999994f;
		}
		else
		{
			ternary_77511 = 0.100000001f;
		}
		chance = ternary_77511;
		// else
		// return FALSE;
	}
	else
	{
		return 0.0f;
		// if(vr_gore_stick_thrown > 0)
	}
	if (G->vr_gore_stick_thrown > 0.0f)
	{
		// chance = vr_gore_stick_thrown;
		chance = G->vr_gore_stick_thrown;
	}
	// if(random() >= chance)
	t0 = qbi::random () >= chance;
	if (QI (t0))
	{
		// return FALSE;
		return 0.0f;
	}
	// dprint("gib: stuck at "); dprint(vtos(at)); dprint("\n");
	game::dprint (qstr::gib_stuck_at, at, qstr::nl);
	// VR_Gib_Squish(g, 0.8);
	qc::VR_Gib_Squish (g_, 0.800000012f);
	// g.vr_gib_stuck = time + stick * (0.5 + random());
	t0 = 0.5f + qbi::random ();
	g_.set (&qfields::vr_gib_stuck, G->time + (stick * t0));
	// g.movetype = MOVETYPE_NONE;
	g_.set (&qfields::movetype, 0.0f);
	// g.vr_rigid = 0; // not the rigid bodies' any more (vr_rigid.cpp) until it lands again
	g_.set (&qfields::vr_rigid, 0.0f);
	// g.vr_spin = '0 0 0';
	g_.set (&qfields::vr_spin, glm::vec3 (0.0f, 0.0f, 0.0f));
	// g.velocity = '0 0 0';
	g_.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	// g.avelocity = '0 0 0';
	g_.set (&qfields::avelocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	// g.flags = g.flags - (g.flags & FL_ONGROUND);
	t0 = E (g_)->flags - (float)((int)E (g_)->flags & (int)qk::FL_ONGROUND);
	g_.set (&qfields::flags, t0);
	// setorigin(g, at + normal * 3);
	bi::setorigin (g_, at + (normal * 3.0f));
	// g.vr_gib_stuckat = time;
	g_.set (&qfields::vr_gib_stuckat, G->time);
	// g.vr_gib_stuckpos = g.origin;
	g_.set (&qfields::vr_gib_stuckpos, E (g_)->origin);
	// g.think2 = VR_Gib_StuckThink2;
	g_.set (&qfields::think2, G->VR_Gib_StuckThink2);
	// g.nextthink2 = time + 0.1;
	g_.set (&qfields::nextthink2, G->time + 0.100000001f);
	// return TRUE;
	return 1.0f;
}

// vr_carry.qc:3583
void VR_Gore_Handover (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Gore_Handover);
	float t0;
	// if(VR_Gib_IsDestroyable(self))
	t0 = qc::VR_Gib_IsDestroyable (self) != 0.0f;
	if (QI (t0))
	{
		// self.think2 = VR_Gib_Think2;
		self.set (&qfields::think2, G->VR_Gib_Think2);
		// self.nextthink2 = time + 0.01;
		self.set (&qfields::nextthink2, G->time + 0.00999999978f);
		// };
		return;
	}
	// self.think2 = SUB_Null;
	self.set (&qfields::think2, G->SUB_Null);
	// self.nextthink2 = 0;
	self.set (&qfields::nextthink2, 0.0f);
	// };
}

// vr_carry.qc:3601
void VR_Gib_FlingThink2 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Gib_FlingThink2);
	float t1 = F (77510); // (read before written on a path: the VM's slot)
	float speed, t5;
	int t0;
	glm::vec3 v0, v, across, v0_77511, v1;
	// if(self.carry_player != world || time > self.vr_gib_flingtill || self.vr_gib_stuck || !self.vr_gib)
	t0 = QI (self->carry_player != G->world);
	if (!t0)
	{
		t1 = G->time > self->vr_gib_flingtill;
	}
	t0 = QI (QF (t0) || t1);
	t1 = self->vr_gib_stuck;
	t0 = QI (QF (t0) || t1);
	if (!t0)
	{
		t1 = !self->vr_gib;
	}
	if (QF (t0) || t1)
	{
		// self.vr_gib_flingtill = 0;
		self.set (&qfields::vr_gib_flingtill, 0.0f);
		// VR_Gore_Handover();
		qc::VR_Gore_Handover (self);
		// return;
		return;
	}
	// if(VR_Gib_IsDestroyable(self) && !self.takedamage && time >= self.vr_gib_armtime)
	t0 = QI (qc::VR_Gib_IsDestroyable (self));
	t1 = QF (t0) != 0.0f;
	if (QI (t1))
	{
		t1 = !self->takedamage;
	}
	t0 = QI (QF (t0) && t1);
	if (t0)
	{
		t1 = G->time >= self->vr_gib_armtime;
	}
	if (QF (t0) && t1)
	{
		// self.takedamage = DAMAGE_YES;
		self.set (&qfields::takedamage, qk::DAMAGE_YES);
	}
	// vector v0 = self.vr_gib_lastvel;
	v0 = self->vr_gib_lastvel;
	// vector v = self.velocity;
	v = self->velocity;
	// self.vr_gib_lastvel = v;
	self.set (&qfields::vr_gib_lastvel, v);
	// self.nextthink2 = time + 0.01;
	t1 = QF (QCPP_ADDRESS (self, fld::nextthink2, 111107));
	QCPP_STOREP (QI (t1), QI (G->time + 0.00999999978f));
	// float speed = vlen(v0);
	speed = qbi::vlen (v0);
	// if(speed < cvar_hget(cvarh_vr_gore_stick_speed))
	t0 = QI (speed < qbi::cvar_hget (G->cvarh_vr_gore_stick_speed));
	if (t0)
	{
		// return;
		return;
	}
	// vector across = v0;
	across = v0;
	// across_z = 0;
	across.z = 0.0f;
	// if(v0_z > 120 && v_z < v0_z * 0.3)
	t0 = QI (v0.z > 120.0f);
	if (t0)
	{
		t1 = v.z < (v0.z * 0.300000012f);
	}
	if (QF (t0) && t1)
	{
		// traceline(self.origin, self.origin + '0 0 40', TRUE, self); // a ceiling?
		bi::traceline (self->origin, self->origin + glm::vec3 (0.0f, 0.0f, 40.0f), 1.0f, self);
		// else if(vlen(across) > 150 && v * normalize(across) < vlen(across) * 0.3)
	}
	else
	{
		t0 = QI (qbi::vlen (across) > 150.0f);
		if (t0)
		{
			t1 = qdot (v, qbi::normalize (across));
			t5 = qbi::vlen (across) * 0.300000012f;
			t1 = t1 < t5;
		}
		if (QF (t0) && t1)
		{
			// traceline(self.origin, self.origin + normalize(across) * 40, TRUE, self); // a wall?
			v0_77511 = self->origin;
			v1 = qbi::normalize (across) * 40.0f;
			bi::traceline (self->origin, v0_77511 + v1, 1.0f, self);
			// else
			// return;
		}
		else
		{
			return;
			// if(trace_fraction < 1 && !trace_startsolid && VR_Gore_Stick(self, trace_endpos, trace_plane_normal, speed))
		}
	}
	t0 = QI ((G->trace_fraction < 1.0f) && (!G->trace_startsolid));
	if (t0)
	{
		F (OFS_RETURN) = qc::VR_Gore_Stick (self, G->trace_endpos, G->trace_plane_normal, speed);
	}
	if (QF (t0) && F (OFS_RETURN))
	{
		// self.vr_gib_flingtill = 0;
		self.set (&qfields::vr_gib_flingtill, 0.0f);
	}
	// };
}

// vr_carry.qc:3644
void VR_Gore_WatchFling (Ent g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Gore_WatchFling);
	float t1 = F (78746); // (read before written on a path: the VM's slot)
	float t0;
	// if(!g.vr_gib || cvar_hget(cvarh_vr_gore) <= 0 || cvar_hget(cvarh_vr_gore_stick) <= 0)
	t0 = !E (g_)->vr_gib;
	if (!QI (t0))
	{
		t1 = qbi::cvar_hget (G->cvarh_vr_gore) <= 0.0f;
	}
	if ((t0 || t1) || qbi::cvar_hget (G->cvarh_vr_gore_stick) <= 0.0f)
	{
		// return;
		return;
	}
	// g.vr_gib_flingtill = time + 2.5;
	g_.set (&qfields::vr_gib_flingtill, G->time + 2.5f);
	// g.vr_gib_lastvel = g.velocity;
	g_.set (&qfields::vr_gib_lastvel, E (g_)->velocity);
	// g.think2 = VR_Gib_FlingThink2;
	g_.set (&qfields::think2, G->VR_Gib_FlingThink2);
	// g.nextthink2 = time + 0.01;
	g_.set (&qfields::nextthink2, G->time + 0.00999999978f);
	// };
}

// vr_carry.qc:3660
void VR_Gib_StuckThink2 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Gib_StuckThink2);
	float t1 = F (78746); // (read before written on a path: the VM's slot)
	int ternary, t0;
	// if(self.carry_player == world && self.movetype == MOVETYPE_NONE && time < self.vr_gib_stuckat + 0.25)
	t0 = QI (self->carry_player == G->world);
	if (t0)
	{
		t1 = self->movetype == qk::MOVETYPE_NONE;
	}
	t0 = QI (QF (t0) && t1);
	if (t0)
	{
		t1 = G->time < (self->vr_gib_stuckat + 0.25f);
	}
	if (QF (t0) && t1)
	{
		// self.velocity = '0 0 0';
		self.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
		// self.avelocity = '0 0 0';
		self.set (&qfields::avelocity, glm::vec3 (0.0f, 0.0f, 0.0f));
		// self.vr_rigid = 0;
		self.set (&qfields::vr_rigid, 0.0f);
		// if(self.origin != self.vr_gib_stuckpos)
		if (qvne (self->origin, self->vr_gib_stuckpos))
		{
			// setorigin(self, self.vr_gib_stuckpos);
			bi::setorigin (self, self->vr_gib_stuckpos);
		}
		// if(self.carry_player != world || self.movetype != MOVETYPE_NONE)
	}
	t0 = QI (self->carry_player != G->world);
	if (!t0)
	{
		t1 = self->movetype != qk::MOVETYPE_NONE;
	}
	if (QF (t0) || t1)
	{
		// self.vr_gib_stuck = 0;
		self.set (&qfields::vr_gib_stuck, 0.0f);
		// else if(time >= self.vr_gib_stuck || self.velocity != '0 0 0')
	}
	else
	{
		t0 = QI (G->time >= self->vr_gib_stuck);
		if (!t0)
		{
			t1 = qvne (self->velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
		}
		if (QF (t0) || t1)
		{
			// dprint(sprintf("gib: falls at %v (%s)%s", self.origin, self.velocity != '0 0 0' ? vtos(self.velocity) : "its time", "\n"));
			if (qvne (self->velocity, glm::vec3 (0.0f, 0.0f, 0.0f)))
			{
				t0 = QI (bi::vtos (self->velocity).bits ());
				ternary = t0;
			}
			else
			{
				ternary = qstr::its_time.id ();
			}
			bi::dprint (bi::sprintf (qstr::gib_falls_at_v_s_s, self->origin, ternary, qstr::nl.id ()));
			// self.vr_gib_stuck = 0;
			self.set (&qfields::vr_gib_stuck, 0.0f);
			// self.movetype = MOVETYPE_BOUNCE; // falls; a rigid body again from its landing (VR_Gib_Touch)
			self.set (&qfields::movetype, qk::MOVETYPE_BOUNCE);
			// if(self.velocity == '0 0 0')
			if (qveq (self->velocity, glm::vec3 (0.0f, 0.0f, 0.0f)))
			{
				// self.velocity = '0 0 -20';
				self.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, -20.0f));
			}
			// setorigin(self, self.origin);
			bi::setorigin (self, self->origin);
		}
		// if(VR_Gib_IsDestroyable(self) && !self.takedamage && time >= self.vr_gib_armtime && self.carry_player == world)
	}
	t0 = QI (qc::VR_Gib_IsDestroyable (self));
	t1 = QF (t0) != 0.0f;
	if (QI (t1))
	{
		t1 = !self->takedamage;
	}
	t0 = QI (QF (t0) && t1);
	if (t0)
	{
		t1 = G->time >= self->vr_gib_armtime;
	}
	t0 = QI (QF (t0) && t1);
	if (t0)
	{
		t1 = self->carry_player == G->world;
	}
	if (QF (t0) && t1)
	{
		// self.takedamage = DAMAGE_YES;
		self.set (&qfields::takedamage, qk::DAMAGE_YES);
	}
	// if(self.vr_gib_stuck)
	if (self->vr_gib_stuck != 0.0f)
	{
		// self.nextthink2 = time + 0.1;
		self.set (&qfields::nextthink2, G->time + 0.100000001f);
		// };
		return;
	}
	// VR_Gore_Handover();
	qc::VR_Gore_Handover (self);
	// };
}

// vr_carry.qc:3704
float VR_Gib_StrikeDamage (float xSpeed)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Gib_StrikeDamage);
	float threshold, t0;
	// float threshold = max(0.1, cvar_hget(cvarh_vr_melee_speed));
	threshold = qbi::max_ (0.100000001f, qbi::cvar_hget (G->cvarh_vr_melee_speed));
	// return 20 * min(3, xSpeed / threshold) * cvar_hget(cvarh_vr_melee_dmg_multiplier);
	t0 = 20.0f * qbi::min_ (3.0f, xSpeed / threshold);
	t0 = t0 * qbi::cvar_hget (G->cvarh_vr_melee_dmg_multiplier);
	return t0;
}

// vr_carry.qc:3715
void VR_Gib_Blow (Ent self, float xHand, Ent xGib, float xSpeed, glm::vec3 xAt, glm::vec3 xDir)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Gib_Blow);
	float sgib, sgibId, grace, against, t5, t6, t7;
	int ternary, ternary_77516;
	glm::vec3 striker, v0, v3;
	// dprint("gib: struck by a blow at "); dprint(ftos(xSpeed)); dprint("\n");
	game::dprint (qstr::gib_struck_by_a_blow_at, xSpeed, qstr::nl);
	// VRSetMeleeHitSoundPlayed(xHand, TRUE);
	qc::VRSetMeleeHitSoundPlayed (self, xHand, 1.0f);
	// VRMeleeHapticByHand(xHand);
	qc::VRMeleeHapticByHand (self, xHand);
	// VR_SoundVaried(self, VRGetGunChannel(xHand), "fisthit.wav", 1.0, ATTN_NORM);
	qc::VR_SoundVaried (self,
	                    (xHand != qk::cVR_OffHand) + (qk::CHAN_WEAPON2 * (xHand == qk::cVR_OffHand)),
	                    qstr::fisthit_wav,
	                    1.0f,
	                    qk::ATTN_NORM);
	// VR_Blunt_HitLayer(self, VRGetHandChannel(xHand), xGib);
	qc::VR_Blunt_HitLayer (self,
	                       (qk::CHAN_HAND * (xHand != qk::cVR_OffHand)) + (qk::CHAN_HAND2 * (xHand == qk::cVR_OffHand)),
	                       xGib);
	// VR_Hit_Begin(QVR_HITKIND_MELEE, xHand, xAt, xDir);
	qc::VR_Hit_Begin (qk::QVR_HITKIND_MELEE, xHand, xAt, xDir);
	// float sgib = xGib.vr_sgib;
	sgib = E (xGib)->vr_sgib;
	// float sgibId = xGib.vr_sgib_id;
	sgibId = E (xGib)->vr_sgib_id;
	// float grace = VR_SmallGib_BlowSpared(xGib);
	grace = qc::VR_SmallGib_BlowSpared (xGib);
	// vector striker = normalize(xDir) * (xSpeed * VRMetersToUnits());
	v0 = qbi::normalize (xDir);
	t5 = xSpeed * qc::VRMetersToUnits ();
	striker = v0 * t5;
	// if(xDir == '0 0 0')
	if (qveq (xDir, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		// striker = VRGetEntHandVel(self, xHand) * VRMetersToUnits();
		v3 = (self->handvel * float (xHand != qk::cVR_OffHand)) + (self->offhandvel * float (xHand == qk::cVR_OffHand));
		striker = v3 * qc::VRMetersToUnits ();
	}
	// float against = min(xSpeed, vlen(striker - xGib.velocity) * (1 / VRMetersToUnits()));
	t6 = qbi::vlen (striker - E (xGib)->velocity);
	t7 = 1.0f / qc::VRMetersToUnits ();
	against = qbi::min_ (xSpeed, t6 * t7);
	// VR_Gib_Hit(xGib, self, against * VR_Blow_Exhaust(xHand), striker, "a blow");
	t6 = against * qc::VR_Blow_Exhaust (self, xHand);
	qc::VR_Gib_Hit (xGib, self, t6, striker, qstr::a_blow);
	// VR_Hit_End();
	qc::VR_Hit_End ();
	// if(sgib > 0 && cvar_hget(cvarh_vr_smallgibs_trace))
	t6 = sgib > 0.0f;
	if (QI (t6))
	{
		F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_smallgibs_trace);
	}
	if (t6 && F (OFS_RETURN))
	{
		// bprint(sprintf("sgibtrace: #%g %.3f s: struck by a blow at %.2f m/s%s: %s\n", sgibId, time - sgib, xSpeed,
		t6 = G->time - sgib;
		// grace ? " in its blow grace" : "", xGib.vr_gib ? "not burst" : "burst"));
		if (grace != 0.0f)
		{
			ternary = qstr::in_its_blow_grace.id ();
		}
		else
		{
			ternary = qstr::empty.id ();
		}
		if (E (xGib)->vr_gib != 0.0f)
		{
			ternary_77516 = qstr::not_burst.id ();
		}
		else
		{
			ternary_77516 = qstr::burst.id ();
		}
		bi::bprint (bi::sprintf (qstr::sgibtrace_g_3f_s_struck_by_3, sgibId, t6, xSpeed, ternary, ternary_77516));
	}
	// };
}

// vr_carry.qc:3747
void VR_Gib_Struck (Ent xPlayer, float xHand, Ent xGib)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Gib_Struck);
	float t3 = F (77523); // (read before written on a path: the VM's slot)
	float speed, t1, t2;
	int ternary, ternary_77507;
	glm::vec3 handVel, v3;
	// if(!xGib.vr_sgib && VR_Skewer_Thrust(xPlayer, xHand))
	if (!E (xGib)->vr_sgib && qc::VR_Skewer_Thrust (xPlayer, xHand))
	{
		// return; // (a blade driven at it: the blow's to judge, a stab puts it on the blade)
		return;
	}
	// vector handVel = VRGetEntHandVel(xPlayer, xHand);
	handVel = (E (xPlayer)->handvel * float (xHand != qk::cVR_OffHand)) +
	          (E (xPlayer)->offhandvel * float (xHand == qk::cVR_OffHand));
	// float speed = min(vlen(handVel), vlen(handVel - xGib.velocity * (1 / VRMetersToUnits())));
	F (OFS_RETURN) = qbi::vlen (handVel);
	v3 = E (xGib)->velocity;
	t1 = F (OFS_RETURN);
	t2 = 1.0f / qc::VRMetersToUnits ();
	speed = qbi::min_ (t1, qbi::vlen (handVel - (v3 * t2)));
	// if(speed < max(0.1, cvar_hget(cvarh_vr_melee_speed)) || !VR_Gib_IsDestroyable(xGib) ||
	t1 = speed < qbi::max_ (0.100000001f, qbi::cvar_hget (G->cvarh_vr_melee_speed));
	if (!QI (t1))
	{
		t2 = !qc::VR_Gib_IsDestroyable (xGib);
	}
	t1 = t1 || t2;
	if (!QI (t1))
	{
		// (!xGib.takedamage && !VR_SmallGib_BlowBursts(xGib)) ||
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
		// (time < xGib.vr_gib_releasetime + 0.4 && xHand == xGib.vr_gib_releasehand) ||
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
		// (xGib.carry_letgo == xPlayer && time < xGib.carry_letgo_time + cvar_hget(cvarh_vr_gib_letgo_spare)) ||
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
		// VR_Throw_SparedBlows(xGib, xPlayer) || !VR_Throw_HandMayStrike(xPlayer, xHand))
		F (OFS_RETURN) = qc::VR_Throw_SparedBlows (xGib, xPlayer);
	}
	if ((t1 || F (OFS_RETURN)) || !qc::VR_Throw_HandMayStrike (xPlayer, xHand))
	{
		// return;
		return;
	}
	// xHand == cVR_MainHand ? "main" : "off", speed, time - xGib.vr_gib_releasetime,
	if (xHand == qk::cVR_MainHand)
	{
		ternary = qstr::main.id ();
	}
	else
	{
		ternary = qstr::off.id ();
	}
	t1 = G->time - E (xGib)->vr_gib_releasetime;
	// xGib.vr_gib_releasehand == cVR_MainHand ? "main" : "off"));
	if (E (xGib)->vr_gib_releasehand == qk::cVR_MainHand)
	{
		ternary_77507 = qstr::main.id ();
	}
	else
	{
		ternary_77507 = qstr::off.id ();
	}
	bi::dprint (bi::sprintf (qstr::gib_struck_by_the_s_hand, ternary, speed, t1, ternary_77507));
	// VR_Gib_Hit(xGib, xPlayer, speed, handVel * VRMetersToUnits(), "a hand's touch");
	v3 = handVel * qc::VRMetersToUnits ();
	qc::VR_Gib_Hit (xGib, xPlayer, speed, v3, qstr::a_hand_s_touch);
	// };
}

// vr_carry.qc:3778
float VR_Slab (float xA, float xD, float xLo, float xHi)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Slab);
	float u, v, t, t0;
	// if(fabs(xD) < 0.0001)
	t0 = qbi::fabs (xD) < 9.99999975e-05f;
	if (QI (t0))
	{
		// return xA >= xLo && xA <= xHi;
		return (xA >= xLo) && (xA <= xHi);
	}
	// float u = (xLo - xA) / xD;
	u = (xLo - xA) / xD;
	// float v = (xHi - xA) / xD;
	v = (xHi - xA) / xD;
	// if(u > v)
	if (u > v)
	{
		// float t = u;
		t = u;
		// u = v;
		u = v;
		// v = t;
		v = t;
	}
	// vr_slab_t0 = max(vr_slab_t0, u);
	G->vr_slab_t0 = qbi::max_ (G->vr_slab_t0, u);
	// vr_slab_t1 = min(vr_slab_t1, v);
	G->vr_slab_t1 = qbi::min_ (G->vr_slab_t1, v);
	// return vr_slab_t0 <= vr_slab_t1;
	return G->vr_slab_t0 <= G->vr_slab_t1;
}

// vr_carry.qc:3798
float VR_SegmentBox (glm::vec3 xA, glm::vec3 xB, glm::vec3 xLo, glm::vec3 xHi)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_SegmentBox);
	float t4 = F (78762); // (read before written on a path: the VM's slot)
	glm::vec3 d;
	bool t0;
	// vector d = xB - xA;
	d = xB - xA;
	// vr_slab_t0 = 0;
	G->vr_slab_t0 = 0.0f;
	// vr_slab_t1 = 1;
	G->vr_slab_t1 = 1.0f;
	// if(!VR_Slab(xA_x, d_x, xLo_x, xHi_x) || !VR_Slab(xA_y, d_y, xLo_y, xHi_y) || !VR_Slab(xA_z, d_z, xLo_z, xHi_z))
	t0 = !qc::VR_Slab (xA.x, d.x, xLo.x, xHi.x);
	if (!t0)
	{
		t4 = !qc::VR_Slab (xA.y, d.y, xLo.y, xHi.y);
	}
	if ((t0 || t4) || !qc::VR_Slab (xA.z, d.z, xLo.z, xHi.z))
	{
		// return -1;
		return -1.0f;
	}
	// return vr_slab_t0;
	return G->vr_slab_t0;
}

// vr_carry.qc:3812
Ent VR_Gib_HeldByOther (Ent xPlayer, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Gib_HeldByOther);
	float t1 = F (78762); // (read before written on a path: the VM's slot)
	float ternary;
	int g_;
	bool t0;
	// entity g = VR_Carry_Held(xPlayer, xHand == cVR_OffHand ? cVR_MainHand : cVR_OffHand);
	if (xHand == qk::cVR_OffHand)
	{
		ternary = qk::cVR_MainHand;
	}
	else
	{
		ternary = qk::cVR_OffHand;
	}
	g_ = qc::VR_Carry_Held (xPlayer, ternary).ofs ();
	// if(g == world || !g.vr_gib || g.carry_player != xPlayer || !VR_Gib_IsDestroyable(g) || VR_Carry_Held(xPlayer, xHand) == g)
	t0 = g_ == G->world.ofs ();
	if (!t0)
	{
		t1 = !E (g_)->vr_gib;
	}
	t0 = t0 || t1;
	if (!t0)
	{
		t1 = E (g_)->carry_player != xPlayer;
	}
	t0 = t0 || t1;
	if (!t0)
	{
		t1 = !qc::VR_Gib_IsDestroyable (Ent (g_));
	}
	if ((t0 || t1) || qc::VR_Carry_Held (xPlayer, xHand).ofs () == g_)
	{
		// return world;
		return G->world;
	}
	// return g;
	return Ent (g_);
}

// vr_carry.qc:3823
float VR_Gib_OnLine (Ent xGib, glm::vec3 xA, glm::vec3 xB, float xPad)
{
	const FnFrame frame (fnum::VR_Gib_OnLine);
	glm::vec3 pad, v0;
	// vector pad = '1 1 1' * xPad;
	pad = glm::vec3 (1.0f, 1.0f, 1.0f) * xPad;
	// return VR_SegmentBox(xA, xB, xGib.origin + xGib.mins - pad, xGib.origin + xGib.maxs + pad);
	v0 = (E (xGib)->origin + E (xGib)->mins) - pad;
	return qc::VR_SegmentBox (xA, xB, v0, (E (xGib)->origin + E (xGib)->maxs) + pad);
}

// vr_carry.qc:3833
void VR_Gib_KnockOut (Ent xPlayer, Ent xGib)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Gib_KnockOut);
	float t0;
	// vr_gib_knocked = xGib;
	G->vr_gib_knocked = xGib;
	// vr_gib_knocktime = time;
	G->vr_gib_knocktime = G->time;
	// if(VR_Carry_Held(xPlayer, cVR_MainHand) == xGib)
	t0 = qc::VR_Carry_Held (xPlayer, qk::cVR_MainHand) == xGib;
	if (QI (t0))
	{
		// VR_Hand_Release(xPlayer, cVR_MainHand, "letgo");
		qc::VR_Hand_Release (xPlayer, qk::cVR_MainHand, qstr::letgo);
	}
	// if(VR_Carry_Held(xPlayer, cVR_OffHand) == xGib)
	t0 = qc::VR_Carry_Held (xPlayer, qk::cVR_OffHand) == xGib;
	if (QI (t0))
	{
		// VR_Hand_Release(xPlayer, cVR_OffHand, "letgo");
		qc::VR_Hand_Release (xPlayer, qk::cVR_OffHand, qstr::letgo);
	}
	// VR_Carry_Loose(xGib);
	qc::VR_Carry_Loose (xGib);
	// xGib.velocity = '0 0 0';
	xGib.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	// xGib.owner = world;
	xGib.set (&qfields::owner, G->world);
	// xGib.throwhit = QVR_THROWHIT_HIT;
	xGib.set (&qfields::throwhit, qk::QVR_THROWHIT_HIT);
	// xGib.takedamage = DAMAGE_YES;
	xGib.set (&qfields::takedamage, qk::DAMAGE_YES);
	// xGib.vr_gib_releasetime = 0;
	xGib.set (&qfields::vr_gib_releasetime, 0.0f);
	// };
}

// vr_carry.qc:3857
void VR_Gib_TraceHeld (Ent self, glm::vec3 xA, glm::vec3 xB)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Gib_TraceHeld);
	float best, te, t, t0, t1;
	int sk, e, g_;
	// if(!(self.flags & FL_CLIENT))
	if (!QI ((float)((int)self->flags & (int)qk::FL_CLIENT)))
	{
		// return;
		return;
	}
	// float best = trace_fraction;
	best = G->trace_fraction;
	// entity sk = world;
	sk = G->world.ofs ();
	// for(entity e = VR_Skewer_ListFirst(); e; e = VR_Skewer_ListNext(e))
	e = qc::VR_Skewer_ListFirst ().ofs ();
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		// float te = VR_Gib_OnLine(e, xA, xB, 1);
		te = qc::VR_Gib_OnLine (Ent (e), xA, xB, 1.0f);
		// if(te >= 0 && te < best)
		if ((te >= 0.0f) && (te < best))
		{
			// best = te;
			best = te;
			// sk = e;
			sk = e;
		}
		// }
		e = qc::VR_Skewer_ListNext (Ent (e)).ofs ();
	}
	// if(sk != world)
	if (sk != G->world.ofs ())
	{
		// dprint(sprintf("skewer: %s shot on the blade\n", sk.classname));
		bi::dprint (bi::sprintf (qstr::skewer_s_shot_on_the_blade, E (sk)->classname.bits ()));
		// VR_Skewer_Off(sk);
		qc::VR_Skewer_Off (Ent (sk));
		// sk.takedamage = DAMAGE_YES;
		Ent (sk).set (&qfields::takedamage, qk::DAMAGE_YES);
		// trace_ent = sk;
		G->trace_ent = Ent (sk);
		// trace_fraction = best;
		G->trace_fraction = best;
		// trace_endpos = xA + (xB - xA) * best;
		G->trace_endpos = xA + ((xB - xA) * best);
		// trace_plane_normal = normalize(xA - xB);
		G->trace_plane_normal = qbi::normalize (xA - xB);
		// trace_allsolid = FALSE;
		G->trace_allsolid = 0.0f;
		// trace_startsolid = FALSE;
		G->trace_startsolid = 0.0f;
		// return;
		return;
	}
	// if(hit_hand < 0)
	if (G->hit_hand < 0.0f)
	{
		// return;
		return;
	}
	// entity g = VR_Gib_HeldByOther(self, hit_hand);
	g_ = qc::VR_Gib_HeldByOther (self, G->hit_hand).ofs ();
	// if(g == world && vr_gib_knocked.vr_gib && vr_gib_knocktime == time && vr_gib_knocked.carry_player == world)
	t0 = (g_ == G->world.ofs ()) && E (G->vr_gib_knocked)->vr_gib;
	t1 = G->vr_gib_knocktime == G->time;
	if ((t0 && t1) && E (G->vr_gib_knocked)->carry_player == G->world)
	{
		// g = vr_gib_knocked; // knocked out by this shot's first pellets: the rest hit it too (they start in it)
		g_ = G->vr_gib_knocked.ofs ();
	}
	// if(g == world)
	if (g_ == G->world.ofs ())
	{
		// return;
		return;
	}
	// float t = VR_Gib_OnLine(g, xA, xB, 1);
	t = qc::VR_Gib_OnLine (Ent (g_), xA, xB, 1.0f);
	// if(t < 0 || t >= trace_fraction)
	if ((t < 0.0f) || (t >= G->trace_fraction))
	{
		// return;
		return;
	}
	// dprint("gib: shot in the other hand\n");
	bi::dprint (qstr::gib_shot_in_the_other_hand);
	// VR_Gib_KnockOut(self, g);
	qc::VR_Gib_KnockOut (self, Ent (g_));
	// trace_ent = g;
	G->trace_ent = Ent (g_);
	// trace_fraction = t;
	G->trace_fraction = t;
	// trace_endpos = xA + (xB - xA) * t;
	G->trace_endpos = xA + ((xB - xA) * t);
	// trace_plane_normal = normalize(xA - xB);
	G->trace_plane_normal = qbi::normalize (xA - xB);
	// trace_allsolid = FALSE;
	G->trace_allsolid = 0.0f;
	// trace_startsolid = FALSE;
	G->trace_startsolid = 0.0f;
	// };
}

// vr_carry.qc:3920
void VR_Gib_HeldFrameHand (float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Gib_HeldFrameHand);
	float t1 = F (77527); // (read before written on a path: the VM's slot)
	float t2 = F (77537); // (read before written on a path: the VM's slot)
	float t5 = F (77573); // (read before written on a path: the VM's slot)
	float t6 = F (77580); // (read before written on a path: the VM's slot)
	float t10 = F (77590); // (read before written on a path: the VM's slot)
	float t19 = F (78906); // (read before written on a path: the VM's slot)
	float holder, ternary, skewered, ternary_77504, near_, m2u, speed, t, at, t0, t4, t17;
	int g_, s, e, oldSelf, oldOther, t18;
	glm::vec3 rel, hand, mid, from, v10, v18, v21, v24, v25;
	// entity g = VR_Gib_HeldByOther(self, xHand);
	g_ = qc::VR_Gib_HeldByOther (G->self, xHand).ofs ();
	// float holder = xHand == cVR_OffHand ? cVR_MainHand : cVR_OffHand;
	if (xHand == qk::cVR_OffHand)
	{
		ternary = qk::cVR_MainHand;
	}
	else
	{
		ternary = qk::cVR_OffHand;
	}
	holder = ternary;
	// float skewered = FALSE;
	skewered = 0.0f;
	// if(g == world && (holder == cVR_MainHand ? self.vr_skewer_load_main_x : self.vr_skewer_load_off_x) > 0)
	t0 = g_ == G->world.ofs ();
	if (QI (t0))
	{
		if (holder == qk::cVR_MainHand)
		{
			ternary_77504 = E (G->self)->vr_skewer_load_main.x;
		}
		else
		{
			ternary_77504 = E (G->self)->vr_skewer_load_off.x;
		}
		t1 = ternary_77504 > 0.0f;
	}
	if (t0 && t1)
	{
		// float near = 1000000;
		near_ = 1000000.0f;
		// for(entity s = nextent(world); s; s = nextent(s))
		s = bi::findflags (G->world, fld::vr_gib, 1.0f).ofs ();
		for (;;)
		{
			frame.loop ();
			if (!s)
				break;
			// if(s.vr_gib && s.vr_skewer_p == self && s.vr_skewer_hand == holder && s.vr_skewer_w == world && s.vr_skewer_grip != xHand + 1 &&
			t0 = E (s)->vr_gib;
			t1 = t0 != 0.0f;
			if (QI (t1))
			{
				t1 = E (s)->vr_skewer_p == G->self;
			}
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
				// vlen(s.vr_skewer_c - VRGetHandPos(xHand)) < near)
				t2 = qbi::vlen (E (s)->vr_skewer_c - ((E (G->self)->handpos * float (xHand != qk::cVR_OffHand)) +
				                                      (E (G->self)->offhandpos * float (xHand == qk::cVR_OffHand)))) < near_;
			}
			if (t0 && t2)
			{
				// g = s; // (the nearest to the striking hand)
				g_ = s;
				// near = vlen(s.vr_skewer_c - VRGetHandPos(xHand));
				t2 = xHand == qk::cVR_OffHand;
				near_ = qbi::vlen (E (s)->vr_skewer_c - ((E (G->self)->handpos * float (xHand != qk::cVR_OffHand)) +
				                                         (E (G->self)->offhandpos * t2)));
			}
			// }
			s = bi::findflags (Ent (s), fld::vr_gib, 1.0f).ofs ();
		}
		// skewered = g != world;
		skewered = g_ != G->world.ofs ();
	}
	// if(g == world)
	if (g_ == G->world.ofs ())
	{
		// return;
		return;
	}
	// float m2u = VRMetersToUnits();
	m2u = qc::VRMetersToUnits ();
	// vector rel = VRGetHandVel(xHand) - VRGetHandVel(holder);
	v10 = (E (G->self)->handvel * float (xHand != qk::cVR_OffHand)) +
	      (E (G->self)->offhandvel * float (xHand == qk::cVR_OffHand));
	rel = v10 - ((E (G->self)->handvel * float (holder != 0.0f)) + (E (G->self)->offhandvel * float (holder == 0.0f)));
	// float speed = vlen(rel);
	speed = qbi::vlen (rel);
	// if(speed >= max(0.1, cvar_hget(cvarh_vr_melee_speed)) && !(skewered && speed > 15) &&
	t4 = speed >= qbi::max_ (0.100000001f, qbi::cvar_hget (G->cvarh_vr_melee_speed));
	if (QI (t4))
	{
		t5 = !(skewered && (speed > 15.0f));
		// (flatgrab: flat play's blow with the held thing takes it past the resting other hand, which strikes nothing)
		if (G->self->vr_flatscreen != 0.0f && qbi::vlen (v10) < qbi::vlen (v10 - rel))
			t5 = 0.0f;
	}
	t4 = t4 && t5;
	if (QI (t4))
	{
		// !(time < g.vr_gib_releasetime + 0.4 && xHand == g.vr_gib_releasehand) && VR_Throw_HandMayStrike(self, xHand))
		t5 = G->time < (E (g_)->vr_gib_releasetime + 0.400000006f);
		if (QI (t5))
		{
			t6 = xHand == E (g_)->vr_gib_releasehand;
		}
		t5 = !(t5 && t6);
	}
	t4 = t4 && t5;
	if (QI (t4))
	{
		F (OFS_RETURN) = qc::VR_Throw_HandMayStrike (G->self, xHand);
	}
	if (t4 && F (OFS_RETURN))
	{
		// vector hand = VRGetHandPos(xHand);
		hand = (E (G->self)->handpos * float (xHand != qk::cVR_OffHand)) +
		       (E (G->self)->offhandpos * float (xHand == qk::cVR_OffHand));
		// float t = VR_Gib_OnLine(g, hand - rel * (m2u * max(frametime, 0.011)), hand, 2.5);
		t5 = m2u * qbi::max_ (G->frametime, 0.0109999999f);
		t = qc::VR_Gib_OnLine (Ent (g_), hand - (rel * t5), hand, 2.5f);
		// if(skewered && t == 0)
		if (skewered && (t == 0.0f))
		{
			// t = -1; // (the hand was in it already)
			t = -1.0f;
		}
		// if(t < 0 && VRGetEntWeapon(self, xHand) != WID_FIST)
		t5 = t < 0.0f;
		if (QI (t5))
		{
			t10 = ((E (G->self)->weapon * (xHand != qk::cVR_OffHand)) +
			       (E (G->self)->weapon2 * (xHand == qk::cVR_OffHand))) != 0.0f;
		}
		if (t5 && t10)
		{
			// t = VR_Gib_OnLine(g, hand, VRGetMuzzlePos(xHand), 1);
			t = qc::VR_Gib_OnLine (Ent (g_),
			                       hand,
			                       (E (G->self)->muzzlepos * float (xHand != qk::cVR_OffHand)) +
			                           (E (G->self)->offmuzzlepos * float (xHand == qk::cVR_OffHand)),
			                       1.0f);
		}
		// if(t >= 0)
		if (t >= 0.0f)
		{
			// dprint("gib: struck by the other hand at "); dprint(ftos(speed)); dprint("\n");
			bi::dprint (qstr::gib_struck_by_the_other_hand);
			bi::dprint (bi::ftos (speed));
			bi::dprint (qstr::nl);
			// if(skewered) { VR_Skewer_Off(g); g.takedamage = DAMAGE_YES; } else { VR_Gib_KnockOut(self, g); }
			if (skewered != 0.0f)
			{
				qc::VR_Skewer_Off (Ent (g_));
				Ent (g_).set (&qfields::takedamage, qk::DAMAGE_YES);
			}
			else
			{
				qc::VR_Gib_KnockOut (G->self, Ent (g_));
				// VRSetMeleeHitSoundPlayed(xHand, TRUE); // the blow landed (no punch as well)
			}
			qc::VRSetMeleeHitSoundPlayed (game::self (), xHand, 1.0f);
			// VRMeleeHapticByHand(xHand);
			qc::VRMeleeHapticByHand (game::self (), xHand);
			// VR_SoundVaried(self, VRGetGunChannel(xHand), "fisthit.wav", 1.0, ATTN_NORM);
			qc::VR_SoundVaried (G->self,
			                    (xHand != qk::cVR_OffHand) + (qk::CHAN_WEAPON2 * (xHand == qk::cVR_OffHand)),
			                    qstr::fisthit_wav,
			                    1.0f,
			                    qk::ATTN_NORM);
			// VR_Blunt_HitLayer(self, VRGetHandChannel(xHand), g);
			qc::VR_Blunt_HitLayer (G->self,
			                       (qk::CHAN_HAND * (xHand != qk::cVR_OffHand)) +
			                           (qk::CHAN_HAND2 * (xHand == qk::cVR_OffHand)),
			                       Ent (g_));
			// VR_Hit_Begin(QVR_HITKIND_MELEE, xHand, (g.absmin + g.absmax) * 0.5, normalize(rel));
			v18 = (E (g_)->absmin + E (g_)->absmax) * 0.5f;
			qc::VR_Hit_Begin (qk::QVR_HITKIND_MELEE, xHand, v18, qbi::normalize (rel));
			// g.velocity = VRGetHandVel(holder) * m2u; // (moving with the hand that held it: it bounces off the other)
			v21 = ((E (G->self)->handvel * float (holder != 0.0f)) + (E (G->self)->offhandvel * float (holder == 0.0f))) *
			      m2u;
			Ent (g_).set (&qfields::velocity, v21);
			// VR_Gib_HandImpact(g, speed, VRGetHandVel(xHand) * m2u, FALSE, "a hand's blow, held in the other");
			qc::VR_Gib_HandImpact (Ent (g_),
			                       speed,
			                       ((E (G->self)->handvel * float (xHand != qk::cVR_OffHand)) +
			                        (E (G->self)->offhandvel * float (xHand == qk::cVR_OffHand))) *
			                           m2u,
			                       0.0f,
			                       qstr::a_hand_s_blow_held_in);
			// VR_Hit_End();
			qc::VR_Hit_End ();
			// return;
			return;
		}
		// vector mid = g.origin + (g.mins + g.maxs) * 0.5;
	}
	mid = E (g_)->origin + ((E (g_)->mins + E (g_)->maxs) * 0.5f);
	// entity e = findradius(mid, 96);
	RadiusList inRange (mid, 96.0f);
	e = inRange.next ();
	// while(e)
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		// if(e.owner == self && e.touch && e != g && (e.solid == SOLID_BBOX || e.solid == SOLID_SLIDEBOX) &&
		t17 = (E (e)->owner == G->self) && E (e)->touch.bits ();
		t18 = QI (e != g_);
		t17 = t17 && QF (t18);
		if (QI (t17))
		{
			t18 = QI (E (e)->solid == qk::SOLID_BBOX);
			if (!t18)
			{
				t19 = E (e)->solid == G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
			}
			t18 = QI (QF (t18) || t19);
		}
		t17 = t17 && QF (t18);
		if (QI (t17))
		{
			// (e.movetype == MOVETYPE_FLYMISSILE || e.movetype == MOVETYPE_BOUNCEMISSILE || e.movetype == MOVETYPE_FLY))
			t18 = QI (E (e)->movetype == qk::MOVETYPE_FLYMISSILE);
			if (!t18)
			{
				t19 = E (e)->movetype == qk::MOVETYPE_BOUNCEMISSILE;
			}
			t18 = QI (QF (t18) || t19);
			if (!t18)
			{
				t19 = E (e)->movetype == qk::MOVETYPE_FLY;
			}
			t18 = QI (QF (t18) || t19);
		}
		if (t17 && QF (t18))
		{
			// vector from = e.origin - e.velocity * max(frametime, 0.011);
			v24 = E (e)->origin;
			v25 = E (e)->velocity;
			v25 = v25 * qbi::max_ (G->frametime, 0.0109999999f);
			from = v24 - v25;
			// float at = VR_Gib_OnLine(g, from, e.origin, max(1, e.maxs_x));
			at = qc::VR_Gib_OnLine (Ent (g_), from, E (e)->origin, qbi::max_ (1.0f, E (e)->maxs.x));
			// if(at >= 0)
			if (at >= 0.0f)
			{
				// dprint("gib: "); dprint(e.classname); dprint(" through the other hand's\n");
				bi::dprint (qstr::gib_2);
				bi::dprint (E (e)->classname);
				bi::dprint (qstr::through_the_other_hand_s_nl);
				// if(skewered) { VR_Skewer_Off(g); g.takedamage = DAMAGE_YES; } else { VR_Gib_KnockOut(self, g); }
				if (skewered != 0.0f)
				{
					qc::VR_Skewer_Off (Ent (g_));
					Ent (g_).set (&qfields::takedamage, qk::DAMAGE_YES);
				}
				else
				{
					qc::VR_Gib_KnockOut (G->self, Ent (g_));
					// setorigin(e, from + (e.origin - from) * at);
				}
				bi::setorigin (Ent (e), from + ((E (e)->origin - from) * at));
				// entity oldSelf = self;
				oldSelf = G->self.ofs ();
				// entity oldOther = other;
				oldOther = G->other.ofs ();
				// self = e;
				G->self = Ent (e);
				// other = g;
				G->other = Ent (g_);
				// e.touch();
				QCALLD (E (e)->touch);
				// self = oldSelf;
				G->self = Ent (oldSelf);
				// other = oldOther;
				G->other = Ent (oldOther);
				// return;
				return;
			}
			// e = e.chain;
		}
		e = inRange.next ();
	}
	// }
	// };
}

// vr_carry.qc:4014
void VR_Gib_HeldFrame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Gib_HeldFrame);
	const Ent self = game::self ();
	// if(!cvar_hget(cvarh_vr_gib_destroy) || self.health <= 0)
	if (!qbi::cvar_hget (G->cvarh_vr_gib_destroy) || self->health <= 0.0f)
	{
		// return;
		return;
	}
	// VR_Gib_HeldFrameHand(cVR_MainHand);
	qc::VR_Gib_HeldFrameHand (qk::cVR_MainHand);
	// VR_Gib_HeldFrameHand(cVR_OffHand);
	qc::VR_Gib_HeldFrameHand (qk::cVR_OffHand);
	// };
}

// vr_carry.qc:4025
void VR_Carry_Setup (Ent xBox)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Carry_Setup);
	// if(xBox.handtouch != VR_Carry_Handtouch)
	if (E (xBox)->handtouch != G->VR_Carry_Handtouch)
	{
		// xBox.carry_use = xBox.handtouch;
		xBox.set (&qfields::carry_use, E (xBox)->handtouch);
	}
	// xBox.handtouch = VR_Carry_Handtouch;
	xBox.set (&qfields::handtouch, G->VR_Carry_Handtouch);
	// xBox.vr_wpntouch = VR_Carry_Weapontouch;
	xBox.set (&qfields::vr_wpntouch, G->VR_Carry_Weapontouch);
	// xBox.vr_rigid = 1;
	xBox.set (&qfields::vr_rigid, 1.0f);
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_Skewer_Link ()
{
	float* const qg = qcvm->globals;
	qc::VR_Skewer_Link (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_Skewer_ListRebuild ()
{
	float* const qg = qcvm->globals;
	qc::VR_Skewer_ListRebuild ();
	QCPP_DONEG ();
}
void VR_Skewer_ListFrom ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_Skewer_ListFrom (Ent (I (OFS_PARM0))).ofs ();
}
void VR_Skewer_ListFirst ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_Skewer_ListFirst ().ofs ();
}
void VR_Skewer_ListNext ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_Skewer_ListNext (Ent (I (OFS_PARM0))).ofs ();
}
void VR_Skewer_Gone ()
{
	float* const qg = qcvm->globals;
	qc::VR_Skewer_Gone (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_Skewer_Frame ()
{
	float* const qg = qcvm->globals;
	qc::VR_Skewer_Frame (game::self ());
	QCPP_DONEG ();
}
void VR_Carry_Held ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_Carry_Held (Ent (I (OFS_PARM0)), F (OFS_PARM1)).ofs ();
}
void VR_Hand_KindOf ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Hand_KindOf (Ent (I (OFS_PARM0)));
}
void VR_Hand_Set ()
{
	float* const qg = qcvm->globals;
	qc::VR_Hand_Set (Ent (I (OFS_PARM0)), F (OFS_PARM1), Ent (I (OFS_PARM2)), F (OFS_PARM3));
	QCPP_DONEG ();
}
void VR_Hand_Take ()
{
	float* const qg = qcvm->globals;
	qc::VR_Hand_Take (Ent (I (OFS_PARM0)), F (OFS_PARM1), Ent (I (OFS_PARM2)));
	QCPP_DONEG ();
}
void VR_Hand_Release ()
{
	float* const qg = qcvm->globals;
	qc::VR_Hand_Release (Ent (I (OFS_PARM0)), F (OFS_PARM1), Str (I (OFS_PARM2)));
	QCPP_DONEG ();
}
void VR_Hand_SetBusyEnt ()
{
	float* const qg = qcvm->globals;
	qc::VR_Hand_SetBusyEnt (Ent (I (OFS_PARM0)), F (OFS_PARM1), Ent (I (OFS_PARM2)));
	QCPP_DONEG ();
}
void VR_Hand_Busy ()
{
	float* const qg = qcvm->globals;
	qc::VR_Hand_Busy (Ent (I (OFS_PARM0)), F (OFS_PARM1), F (OFS_PARM2), Ent (I (OFS_PARM3)), Str (I (OFS_PARM4)));
	QCPP_DONEG ();
}
void VR_Hand_Unbusy ()
{
	float* const qg = qcvm->globals;
	qc::VR_Hand_Unbusy (Ent (I (OFS_PARM0)), F (OFS_PARM1), F (OFS_PARM2), Str (I (OFS_PARM3)));
	QCPP_DONEG ();
}
void VR_Hand_DeriveHand ()
{
	float* const qg = qcvm->globals;
	qc::VR_Hand_DeriveHand (Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void VR_Hand_HeldOff ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Hand_HeldOff (Ent (I (OFS_PARM0)), F (OFS_PARM1));
}
void VR_Hand_Derive ()
{
	float* const qg = qcvm->globals;
	qc::VR_Hand_Derive (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_Hand_BusyHolds ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Hand_BusyHolds (Ent (I (OFS_PARM0)), F (OFS_PARM1), F (OFS_PARM2));
}
void VR_Hand_ReleaseThing ()
{
	float* const qg = qcvm->globals;
	qc::VR_Hand_ReleaseThing (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), Str (I (OFS_PARM2)));
	QCPP_DONEG ();
}
void VR_Hand_RekindHand ()
{
	float* const qg = qcvm->globals;
	qc::VR_Hand_RekindHand (Ent (I (OFS_PARM0)), F (OFS_PARM1), Ent (I (OFS_PARM2)));
	QCPP_DONEG ();
}
void VR_Hand_Rekind ()
{
	float* const qg = qcvm->globals;
	qc::VR_Hand_Rekind (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_Hand_Check ()
{
	float* const qg = qcvm->globals;
	qc::VR_Hand_Check (Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void VR_Hand_Frame ()
{
	float* const qg = qcvm->globals;
	qc::VR_Hand_Frame (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_Carry_IsHolding ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Carry_IsHolding (Ent (I (OFS_PARM0)), F (OFS_PARM1));
}
void VR_Carry_Loose ()
{
	float* const qg = qcvm->globals;
	qc::VR_Carry_Loose (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_Carry_Forget ()
{
	float* const qg = qcvm->globals;
	qc::VR_Carry_Forget (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_Carry_PunchMult ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Carry_PunchMult (Ent (I (OFS_PARM0)), F (OFS_PARM1));
}
void VR_Carry_BodyPushes ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Carry_BodyPushes (Ent (I (OFS_PARM0)), F (OFS_PARM1), Ent (I (OFS_PARM2)));
}
void VR_Carry_Hanging ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Carry_Hanging (Ent (I (OFS_PARM0)));
}
void VR_Carry_FloatGrace ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Carry_FloatGrace (Ent (I (OFS_PARM0)), F (OFS_PARM1), Ent (I (OFS_PARM2)));
}
void VR_Carry_FloatGraceGrip ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Carry_FloatGraceGrip (Ent (I (OFS_PARM0)), F (OFS_PARM1), Ent (I (OFS_PARM2)));
}
void VR_Carry_FloatGraceFrame ()
{
	float* const qg = qcvm->globals;
	qc::VR_Carry_FloatGraceFrame (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_Carry_Nudge ()
{
	float* const qg = qcvm->globals;
	qc::VR_Carry_Nudge (Ent (I (OFS_PARM0)), F (OFS_PARM1), Ent (I (OFS_PARM2)));
	QCPP_DONEG ();
}
void VR_Carry_GrabSound ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_Carry_GrabSound (Ent (I (OFS_PARM0))).id ();
}
void VR_Carry_FitToHand ()
{
	float* const qg = qcvm->globals;
	qc::VR_Carry_FitToHand (Ent (I (OFS_PARM0)), F (OFS_PARM1), Ent (I (OFS_PARM2)));
	QCPP_DONEG ();
}
void VR_Carry_Start ()
{
	float* const qg = qcvm->globals;
	qc::VR_Carry_Start (Ent (I (OFS_PARM0)), F (OFS_PARM1), Ent (I (OFS_PARM2)));
	QCPP_DONEG ();
}
void VR_Carry_Regrip ()
{
	float* const qg = qcvm->globals;
	qc::VR_Carry_Regrip (game::self (), F (OFS_PARM0), Ent (I (OFS_PARM1)));
	QCPP_DONEG ();
}
void VR_Thrown_Mass ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Thrown_Mass (Ent (I (OFS_PARM0)));
}
void VR_Thrown_Lenient ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Thrown_Lenient (Ent (I (OFS_PARM0)));
}
void VR_Thrown_HitSpeed ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Thrown_HitSpeed (Ent (I (OFS_PARM0)));
}
void VR_Thrown_HeavyMult ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Thrown_HeavyMult (Ent (I (OFS_PARM0)), F (OFS_PARM1));
}
void VR_Thrown_2hMult ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Thrown_2hMult (Ent (I (OFS_PARM0)));
}
void VR_Thrown_Damage ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Thrown_Damage (Ent (I (OFS_PARM0)), F (OFS_PARM1));
}
void VR_Throw_Spin ()
{
	float* const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_Throw_Spin (QV (OFS_PARM0), F (OFS_PARM1), F (OFS_PARM2));
	QSETV (OFS_RETURN, r);
}
void VR_Throw_TwoHanded ()
{
	float* const qg = qcvm->globals;
	qc::VR_Throw_TwoHanded (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)));
	QCPP_DONEG ();
}
void VR_Throw_2hRecent ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Throw_2hRecent (F (OFS_PARM0));
}
void VR_Throw_Inherit ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Throw_Inherit (Ent (I (OFS_PARM0)));
}
void VR_Throw_BackProject ()
{
	float* const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_Throw_BackProject (game::self (),
	                                              Ent (I (OFS_PARM0)),
	                                              F (OFS_PARM1),
	                                              QV (OFS_PARM2),
	                                              QV (OFS_PARM3),
	                                              QV (OFS_PARM4),
	                                              QV (OFS_PARM5),
	                                              QV (OFS_PARM6),
	                                              F (OFS_PARM7));
	QSETV (OFS_RETURN, r);
}
void VR_Throw_HandMayStrike ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Throw_HandMayStrike (Ent (I (OFS_PARM0)), F (OFS_PARM1));
}
void VR_SmallGib_BlowSpared ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_SmallGib_BlowSpared (Ent (I (OFS_PARM0)));
}
void VR_Throw_SparedBlows ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Throw_SparedBlows (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)));
}
void VR_Throw_SelfStart ()
{
	float* const qg = qcvm->globals;
	qc::VR_Throw_SelfStart (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)));
	QCPP_DONEG ();
}
void VR_Throw_Thrower ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_Throw_Thrower (Ent (I (OFS_PARM0))).ofs ();
}
void VR_Throw_SelfFrame ()
{
	float* const qg = qcvm->globals;
	qc::VR_Throw_SelfFrame ();
	QCPP_DONEG ();
}
void VR_Prop_Approach ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Prop_Approach (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), QV (OFS_PARM2));
}
void VR_Prop_ImpactWeight ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Prop_ImpactWeight (F (OFS_PARM0));
}
void VR_Prop_Flung ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Prop_Flung (F (OFS_PARM0), F (OFS_PARM1), F (OFS_PARM2));
}
void VR_Carry_Throw ()
{
	float* const qg = qcvm->globals;
	qc::VR_Carry_Throw (game::self (), Ent (I (OFS_PARM0)), QV (OFS_PARM1));
	QCPP_DONEG ();
}
void VR_Carry_ThrowVel ()
{
	float* const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_Carry_ThrowVel (Ent (I (OFS_PARM0)), QV (OFS_PARM1), QV (OFS_PARM2), F (OFS_PARM3));
	QSETV (OFS_RETURN, r);
}
void VR_Carry_Release ()
{
	float* const qg = qcvm->globals;
	qc::VR_Carry_Release (F (OFS_PARM0), Ent (I (OFS_PARM1)));
	QCPP_DONEG ();
}
void VR_CollectFx_Note ()
{
	float* const qg = qcvm->globals;
	qc::VR_CollectFx_Note (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_CollectFx_Send ()
{
	float* const qg = qcvm->globals;
	qc::VR_CollectFx_Send (game::self (), F (OFS_PARM0), Ent (I (OFS_PARM1)), F (OFS_PARM2));
	QCPP_DONEG ();
}
void VR_Carry_IsCollectable ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Carry_IsCollectable (Ent (I (OFS_PARM0)), F (OFS_PARM1));
}
void VR_Carry_ItemsFrame ()
{
	float* const qg = qcvm->globals;
	qc::VR_Carry_ItemsFrame (game::self ());
	QCPP_DONEG ();
}
void VR_Carry_FullCue ()
{
	float* const qg = qcvm->globals;
	qc::VR_Carry_FullCue (game::self (), F (OFS_PARM0), Ent (I (OFS_PARM1)));
	QCPP_DONEG ();
}
void VR_Carry_Take ()
{
	float* const qg = qcvm->globals;
	qc::VR_Carry_Take (F (OFS_PARM0), Ent (I (OFS_PARM1)));
	QCPP_DONEG ();
}
void VR_Carry_On ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Carry_On (Ent (I (OFS_PARM0)));
}
void VR_Carry_AutoCollect ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Carry_AutoCollect (F (OFS_PARM0), Ent (I (OFS_PARM1)));
}
void VR_Carry_AtHolster ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Carry_AtHolster (game::self (), F (OFS_PARM0));
}
void VR_Carry_HoldGiven ()
{
	float* const qg = qcvm->globals;
	qc::VR_Carry_HoldGiven (Ent (I (OFS_PARM0)), F (OFS_PARM1), Ent (I (OFS_PARM2)));
	QCPP_DONEG ();
}
void VR_Carry_GivenHeld ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Carry_GivenHeld (game::self (), F (OFS_PARM0), Ent (I (OFS_PARM1)));
}
void VR_Carry_HandFrame ()
{
	float* const qg = qcvm->globals;
	qc::VR_Carry_HandFrame (F (OFS_PARM0));
	QCPP_DONEG ();
}
void VR_Carry_FollowTeleported ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Carry_FollowTeleported (game::self (), Ent (I (OFS_PARM0)), QV (OFS_PARM1), QV (OFS_PARM2), F (OFS_PARM3));
}
void VR_Carry_Teleported ()
{
	float* const qg = qcvm->globals;
	qc::VR_Carry_Teleported (Ent (I (OFS_PARM0)), QV (OFS_PARM1));
	QCPP_DONEG ();
}
void VR_Carry_Follow ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Carry_Follow (Ent (I (OFS_PARM0)), QV (OFS_PARM1));
}
void VR_Carry_Dead ()
{
	float* const qg = qcvm->globals;
	qc::VR_Carry_Dead (game::self ());
	QCPP_DONEG ();
}
void VR_Carry_KeepAlive ()
{
	float* const qg = qcvm->globals;
	qc::VR_Carry_KeepAlive (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_Carry_TrySecondHand ()
{
	float* const qg = qcvm->globals;
	qc::VR_Carry_TrySecondHand (game::self (), F (OFS_PARM0));
	QCPP_DONEG ();
}
void VR_Carry_EndTwoHands ()
{
	float* const qg = qcvm->globals;
	qc::VR_Carry_EndTwoHands (game::self (), Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_Carry_TwoHandFrame ()
{
	float* const qg = qcvm->globals;
	qc::VR_Carry_TwoHandFrame ();
	QCPP_DONEG ();
}
void VR_Carry_GripPressed ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Carry_GripPressed (Ent (I (OFS_PARM0)), F (OFS_PARM1));
}
void VR_Ragdoll_Handtouch ()
{
	float* const qg = qcvm->globals;
	qc::VR_Ragdoll_Handtouch ();
	QCPP_DONEG ();
}
void VR_Ragdoll_LetGo ()
{
	float* const qg = qcvm->globals;
	qc::VR_Ragdoll_LetGo (game::self (), F (OFS_PARM0), Ent (I (OFS_PARM1)));
	QCPP_DONEG ();
}
void VR_Ragdoll_HandSpares ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Ragdoll_HandSpares (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), F (OFS_PARM2));
}
void VR_Ragdoll_HandFrame ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Ragdoll_HandFrame (game::self (), F (OFS_PARM0), Ent (I (OFS_PARM1)));
}
void VR_Carry_Handtouch ()
{
	float* const qg = qcvm->globals;
	qc::VR_Carry_Handtouch ();
	QCPP_DONEG ();
}
void VR_Carry_Weapontouch ()
{
	float* const qg = qcvm->globals;
	qc::VR_Carry_Weapontouch ();
	QCPP_DONEG ();
}
void VR_Gib_Touch ()
{
	float* const qg = qcvm->globals;
	qc::VR_Gib_Touch ();
	QCPP_DONEG ();
}
void VR_Gib_FadeAnew ()
{
	float* const qg = qcvm->globals;
	qc::VR_Gib_FadeAnew (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_MakeGibGrabbable ()
{
	float* const qg = qcvm->globals;
	qc::VR_MakeGibGrabbable (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_Gib_IsDestroyable ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Gib_IsDestroyable (Ent (I (OFS_PARM0)));
}
void VR_SmallGib_BlowBursts ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_SmallGib_BlowBursts (Ent (I (OFS_PARM0)));
}
void VR_Gib_Hit ()
{
	float* const qg = qcvm->globals;
	qc::VR_Gib_Hit (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), F (OFS_PARM2), QV (OFS_PARM3), Str (I (OFS_PARM4)));
	QCPP_DONEG ();
}
void VR_Gib_MakeDestroyable ()
{
	float* const qg = qcvm->globals;
	qc::VR_Gib_MakeDestroyable (Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void VR_Gib_TurnedByThrower ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Gib_TurnedByThrower (Ent (I (OFS_PARM0)));
}
void VR_Gib_HardThrow ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Gib_HardThrow (Ent (I (OFS_PARM0)));
}
void VR_Gib_BurstSpeed ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Gib_BurstSpeed (Ent (I (OFS_PARM0)));
}
void VR_Gib_Impact ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Gib_Impact (Ent (I (OFS_PARM0)), F (OFS_PARM1), QV (OFS_PARM2), Str (I (OFS_PARM3)));
}
void VR_Prop_Kind ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Prop_Kind (Ent (I (OFS_PARM0)));
}
void VR_Prop_KindName ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_Prop_KindName (F (OFS_PARM0)).id ();
}
void VR_Prop_Full ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Prop_Full (Ent (I (OFS_PARM0)));
}
void VR_Prop_BreakSpeed ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Prop_BreakSpeed (Ent (I (OFS_PARM0)), F (OFS_PARM1));
}
void VR_Prop_HandWearFrom ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Prop_HandWearFrom (F (OFS_PARM0));
}
void VR_Prop_WearFrom ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Prop_WearFrom (Ent (I (OFS_PARM0)), F (OFS_PARM1), F (OFS_PARM2), F (OFS_PARM3), Str (I (OFS_PARM4)));
}
void VR_Prop_Wear ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Prop_Wear (Ent (I (OFS_PARM0)), F (OFS_PARM1), F (OFS_PARM2), Str (I (OFS_PARM3)));
}
void VR_Prop_Impact ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Prop_Impact (Ent (I (OFS_PARM0)),
	                                     F (OFS_PARM1),
	                                     QV (OFS_PARM2),
	                                     Str (I (OFS_PARM3)),
	                                     Ent (I (OFS_PARM4)));
}
void VR_Prop_BlowDamage ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Prop_BlowDamage (game::self (), Ent (I (OFS_PARM0)), F (OFS_PARM1), F (OFS_PARM2));
}
void VR_Prop_HeldSmash ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Prop_HeldSmash (Ent (I (OFS_PARM0)), QV (OFS_PARM1), QV (OFS_PARM2));
}
void VR_Gib_HandImpact ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Gib_HandImpact (Ent (I (OFS_PARM0)), F (OFS_PARM1), QV (OFS_PARM2), F (OFS_PARM3), Str (I (OFS_PARM4)));
}
void VR_Gib_Think2 ()
{
	float* const qg = qcvm->globals;
	qc::VR_Gib_Think2 (game::self ());
	QCPP_DONEG ();
}
void VR_Gib_Released ()
{
	float* const qg = qcvm->globals;
	qc::VR_Gib_Released (Ent (I (OFS_PARM0)), F (OFS_PARM1), F (OFS_PARM2));
	QCPP_DONEG ();
}
void VR_Gib_Damage ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Gib_Damage (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), Ent (I (OFS_PARM2)), F (OFS_PARM3));
}
void VR_Gib_Die ()
{
	float* const qg = qcvm->globals;
	qc::VR_Gib_Die (game::self ());
	QCPP_DONEG ();
}
void VR_Head_StopFlies ()
{
	float* const qg = qcvm->globals;
	qc::VR_Head_StopFlies (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_Head_RemoveSilenced ()
{
	float* const qg = qcvm->globals;
	qc::VR_Head_RemoveSilenced (game::self ());
	QCPP_DONEG ();
}
void VR_BloodMist ()
{
	float* const qg = qcvm->globals;
	qc::VR_BloodMist (QV (OFS_PARM0), QV (OFS_PARM1), F (OFS_PARM2));
	QCPP_DONEG ();
}
void VR_Gib_Middle ()
{
	float* const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_Gib_Middle (Ent (I (OFS_PARM0)));
	QSETV (OFS_RETURN, r);
}
void VR_Gib_Burst ()
{
	float* const qg = qcvm->globals;
	qc::VR_Gib_Burst (Ent (I (OFS_PARM0)), QV (OFS_PARM1));
	QCPP_DONEG ();
}
void VR_Dummy_Clean ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Dummy_Clean (Ent (I (OFS_PARM0)));
}
void VR_Gore_Bleeds ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Gore_Bleeds (Ent (I (OFS_PARM0)));
}
void VR_Gore_Hit ()
{
	float* const qg = qcvm->globals;
	qc::VR_Gore_Hit (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), Ent (I (OFS_PARM2)), F (OFS_PARM3));
	QCPP_DONEG ();
}
void VR_Gore_Burst ()
{
	float* const qg = qcvm->globals;
	qc::VR_Gore_Burst (QV (OFS_PARM0), QV (OFS_PARM1), F (OFS_PARM2));
	QCPP_DONEG ();
}
void VR_Gore_Gibbed ()
{
	float* const qg = qcvm->globals;
	qc::VR_Gore_Gibbed (game::self ());
	QCPP_DONEG ();
}
void VR_Gore_Killed ()
{
	float* const qg = qcvm->globals;
	qc::VR_Gore_Killed (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_Gore_Fling ()
{
	float* const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_Gore_Fling (QV (OFS_PARM0));
	QSETV (OFS_RETURN, r);
}
void VR_Gore_Stick ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Gore_Stick (Ent (I (OFS_PARM0)), QV (OFS_PARM1), QV (OFS_PARM2), F (OFS_PARM3));
}
void VR_Gore_Handover ()
{
	float* const qg = qcvm->globals;
	qc::VR_Gore_Handover (game::self ());
	QCPP_DONEG ();
}
void VR_Gib_FlingThink2 ()
{
	float* const qg = qcvm->globals;
	qc::VR_Gib_FlingThink2 (game::self ());
	QCPP_DONEG ();
}
void VR_Gore_WatchFling ()
{
	float* const qg = qcvm->globals;
	qc::VR_Gore_WatchFling (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_Gib_StuckThink2 ()
{
	float* const qg = qcvm->globals;
	qc::VR_Gib_StuckThink2 (game::self ());
	QCPP_DONEG ();
}
void VR_Gib_StrikeDamage ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Gib_StrikeDamage (F (OFS_PARM0));
}
void VR_Gib_Blow ()
{
	float* const qg = qcvm->globals;
	qc::VR_Gib_Blow (game::self (), F (OFS_PARM0), Ent (I (OFS_PARM1)), F (OFS_PARM2), QV (OFS_PARM3), QV (OFS_PARM4));
	QCPP_DONEG ();
}
void VR_Gib_Struck ()
{
	float* const qg = qcvm->globals;
	qc::VR_Gib_Struck (Ent (I (OFS_PARM0)), F (OFS_PARM1), Ent (I (OFS_PARM2)));
	QCPP_DONEG ();
}
void VR_Slab ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Slab (F (OFS_PARM0), F (OFS_PARM1), F (OFS_PARM2), F (OFS_PARM3));
}
void VR_SegmentBox ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_SegmentBox (QV (OFS_PARM0), QV (OFS_PARM1), QV (OFS_PARM2), QV (OFS_PARM3));
}
void VR_Gib_HeldByOther ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_Gib_HeldByOther (Ent (I (OFS_PARM0)), F (OFS_PARM1)).ofs ();
}
void VR_Gib_OnLine ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Gib_OnLine (Ent (I (OFS_PARM0)), QV (OFS_PARM1), QV (OFS_PARM2), F (OFS_PARM3));
}
void VR_Gib_KnockOut ()
{
	float* const qg = qcvm->globals;
	qc::VR_Gib_KnockOut (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)));
	QCPP_DONEG ();
}
void VR_Gib_TraceHeld ()
{
	float* const qg = qcvm->globals;
	qc::VR_Gib_TraceHeld (game::self (), QV (OFS_PARM0), QV (OFS_PARM1));
	QCPP_DONEG ();
}
void VR_Gib_HeldFrameHand ()
{
	float* const qg = qcvm->globals;
	qc::VR_Gib_HeldFrameHand (F (OFS_PARM0));
	QCPP_DONEG ();
}
void VR_Gib_HeldFrame ()
{
	float* const qg = qcvm->globals;
	qc::VR_Gib_HeldFrame ();
	QCPP_DONEG ();
}
void VR_Carry_Setup ()
{
	float* const qg = qcvm->globals;
	qc::VR_Carry_Setup (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
} // namespace qct
