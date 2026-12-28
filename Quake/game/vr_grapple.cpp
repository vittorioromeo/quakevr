// vr_grapple.cpp -- the game code of QuakeC's vr_grapple.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/vr_grapple.h"
#include "decls/combat.h"
#include "decls/frikbot.h"
#include "decls/vr.h"
#include "decls/vr_carry.h"
#include "decls/vr_melee.h"
#include "decls/vr_util.h"
#include "decls/weapons.h"
#include "gview/vr_grapple.h"
#include "game_fields.h"
#include "game_ent.h"
#include "vr_to.h"
#include "vr_radiuslist.h"
#include "vr/vr_weapon_ids.h"

namespace
{
namespace fld
{
constexpr int classname = 28;
constexpr int velocity = 16;
constexpr int punchangle_x = 25;
constexpr int velocity_y = 17;
constexpr int velocity_z = 18;
constexpr int gh_stagger_at = 2033;
constexpr int speed = 470;
constexpr int vr_movegrapple_rope_x = 207;
constexpr int vr_movegrapple_rope_y = 208;
constexpr int vr_movegrapple_rope_z = 209;
constexpr int carry_letgo_time = 1112;
} // namespace fld
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_Grapple_Debug = 1932;
constexpr int VR_Grapple_RopeMode = 1933;
constexpr int VR_Grapple_MaxLen = 1934;
constexpr int VR_Grapple_Haptic = 1935;
constexpr int VR_Grapple_MonsterMass = 1936;
constexpr int VR_Grapple_IsPlainPickup = 1937;
constexpr int VR_Grapple_IsProp = 1938;
constexpr int VR_Grapple_Movable = 1939;
constexpr int VR_Grapple_PropHolder = 1940;
constexpr int VR_Grapple_Turned = 1941;
constexpr int VR_Grapple_Local = 1942;
constexpr int VR_Grapple_HookScale = 1943;
constexpr int VR_Grapple_NewHookScale = 1944;
constexpr int VR_Grapple_HookHome = 1945;
constexpr int VR_Grapple_HookShortest = 1946;
constexpr int VR_Grapple_HookPoint = 1947;
constexpr int VR_Grapple_RopeEnd = 1948;
constexpr int VR_Grapple_RopeShape = 1949;
constexpr int VR_Grapple_TagOf = 1950;
constexpr int VR_Grapple_WithTag = 1951;
constexpr int VR_Grapple_StripTag = 1952;
constexpr int VR_Grapple_StripTagOf = 1953;
constexpr int VR_Grapple_HookOf = 1954;
constexpr int VR_Grapple_NewTag = 1955;
constexpr int VR_Grapple_HolsterWeapon = 1956;
constexpr int VR_Grapple_HolsterFlags = 1957;
constexpr int VR_Grapple_SetHolsterFlags = 1958;
constexpr int VR_Grapple_HolsterPos = 1959;
constexpr int VR_Grapple_HandHas = 1960;
constexpr int VR_Grapple_HolsterHas = 1961;
constexpr int VR_Grapple_PropHas = 1962;
constexpr int VR_Grapple_NextHolster = 1963;
constexpr int VR_Grapple_GunInHand = 1964;
constexpr int VR_Grapple_FindGun = 1965;
constexpr int VR_Grapple_Commit = 1966;
constexpr int getHook = 1967;
constexpr int getHookOut = 1968;
constexpr int getOnHook = 1969;
constexpr int VR_Grapple_ButtonsBusy = 1970;
constexpr int VR_Grapple_EndTrail = 1971;
constexpr int GrappleTrail = 1972;
constexpr int VR_Grapple_StateName = 1973;
constexpr int VR_Grapple_SetShootable = 1974;
constexpr int VR_Grapple_SetState = 1975;
constexpr int VR_Grapple_MustRelease = 1976;
constexpr int VR_Grapple_Rearm = 1977;
constexpr int VR_Grapple_Home = 1978;
constexpr int VR_Grapple_Loosen = 1979;
constexpr int VR_Grapple_Retract = 1980;
constexpr int VR_Grapple_Free = 1981;
constexpr int VR_Grapple_QuickRelease = 1982;
constexpr int VR_Grapple_Detach = 1983;
constexpr int VR_Grapple_Shot = 1984;
constexpr int VR_Grapple_FlightOver = 1985;
constexpr int VR_Grapple_Bite = 1986;
constexpr int GrappleAnchor = 1987;
constexpr int VR_Grapple_FlightProps = 1988;
constexpr int W_FireGrapple = 1989;
constexpr int VR_Grapple_Taut = 1990;
constexpr int VR_Grapple_PullProp = 1991;
constexpr int VR_Grapple_MoveMonster = 1992;
constexpr int VR_Grapple_Stagger = 1993;
constexpr int VR_Grapple_TargetGone = 1994;
constexpr int VR_Grapple_AutoPull = 1995;
constexpr int VR_Grapple_ReelFeel = 1996;
constexpr int VR_Grapple_Stamina = 1997;
constexpr int VR_Grapple_Log = 1998;
constexpr int VR_Grapple_UnreelButton = 1999;
constexpr int VR_Grapple_Payout = 2000;
constexpr int VR_Grapple_LoadRests = 2001;
constexpr int VR_Grapple_Unwind = 2002;
constexpr int VR_Grapple_Hangs = 2003;
constexpr int VR_Grapple_LoadMotion = 2004;
constexpr int VR_Grapple_Settle = 2005;
constexpr int VR_Grapple_HoldBack = 2006;
constexpr int VR_Grapple_ServicePlain = 2007;
constexpr int VR_Grapple_TowSpeed = 2008;
constexpr int VR_Grapple_Tow = 2009;
constexpr int VR_Grapple_ServiceProp = 2010;
constexpr int VR_Grapple_ServiceMonster = 2011;
constexpr int VR_Grapple_ServiceAnchor = 2012;
constexpr int VR_Grapple_PullAlong = 2013;
constexpr int VR_Grapple_HoldTwo = 2014;
constexpr int VR_Grapple_ServiceLying = 2015;
constexpr int VR_Grapple_ServiceRetract = 2016;
constexpr int VR_Grapple_OtherDriver = 2017;
constexpr int VR_Grapple_ReelHeld = 2018;
constexpr int VR_Grapple_UnreelHeld = 2019;
constexpr int VR_Grapple_Buttons = 2020;
constexpr int VR_Grapple_Trigger = 2021;
constexpr int VR_Grapple_ServiceHeld = 2022;
constexpr int VR_Grapple_Service = 2023;
constexpr int VR_Grapple_PlayerFrame = 2024;
constexpr int VR_Grapple_GunFrames = 2025;
constexpr int VR_Grapple_WorldFrame = 2026;
constexpr int VR_Grapple_Report = 2027;
constexpr int SUB_Null = 879;
constexpr int SUB_NullPain = 880;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm a_shot_at_it_meets_s {55908}; // ", a shot at it meets %s"
constexpr game::StrImm bit {55812}; // "bit"
constexpr game::StrImm comes_to_the_gun_at_0f {55816}; // "comes to the gun at %.0f u/s"
constexpr game::StrImm coming_back {55794}; // "coming back"
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm flying {55791}; // "flying"
constexpr game::StrImm glanced_off_a_teammate {55828}; // "glanced off a teammate"
constexpr game::StrImm grapple_anchor_corner_v_1f_away {55861}; // "grapple: anchor: corner %v, %.1f away and %.1f beyond (pa..."
constexpr game::StrImm grapple_bitten_box_origin_v_nl {55823}; // "grapple: bitten box: origin %v\n"
constexpr game::StrImm grapple_bitten_box_x_v_nl {55824}; // "grapple: bitten box: x %v\n"
constexpr game::StrImm grapple_bitten_box_y_v_nl {55825}; // "grapple: bitten box: y %v\n"
constexpr game::StrImm grapple_bitten_box_z_v_nl {55826}; // "grapple: bitten box: z %v\n"
constexpr game::StrImm grapple_flight_past_s_at_v {55832}; // "grapple: flight past %s (at %v, angles %v): its body %s\n"
constexpr game::StrImm grapple_flight_through_s_s_box {55838}; // "grapple: flight through %s's box (%v .. %v, %s) at %.2f: ..."
constexpr game::StrImm grapple_hand_g_detach_button_s {55806}; // "grapple: hand %g detach button: %s\n"
constexpr game::StrImm grapple_hand_g_fires_hook_g {55841}; // "grapple: hand %g fires hook %g\n"
constexpr game::StrImm grapple_hand_g_holds_hook_g {55886}; // "grapple: hand %g holds (hook %g %s): rope %.0f, %.0f away, "
constexpr game::StrImm grapple_hand_g_pulls_you_rogue {55879}; // "grapple: hand %g pulls you (Rogue's): %.0f away, at %v mo..."
constexpr game::StrImm grapple_hand_g_reel_in_button {55804}; // "grapple: hand %g reel-in button: no hook out\n"
constexpr game::StrImm grapple_hand_g_reel_off_after {55871}; // "grapple: hand %g reel off after %.2f s: rope %.0f -> %.0f\n"
constexpr game::StrImm grapple_hand_g_reel_on_rope {55870}; // "grapple: hand %g reel on, rope %.0f (hook %s)\n"
constexpr game::StrImm grapple_hand_g_reels_s_0f {55847}; // "grapple: hand %g reels %s: %.0f away, rope %.0f, closing ..."
constexpr game::StrImm grapple_hand_g_tows_s_1f {55858}; // "grapple: hand %g tows %s (%.1f kg): you held back from %...."
constexpr game::StrImm grapple_hand_g_unreel_button_on {55848}; // "grapple: hand %g unreel button on the ground: its key (ju..."
constexpr game::StrImm grapple_hand_g_unreel_off_braked {55873}; // "grapple: hand %g unreel off (braked) after %.2f s: rope %..."
constexpr game::StrImm grapple_hand_g_unreel_on_rope {55872}; // "grapple: hand %g unreel on, rope %.0f\n"
constexpr game::StrImm grapple_hand_g_unreels_rope_1f {55851}; // "grapple: hand %g unreels: rope %.1f, %.1f away, paying ou..."
constexpr game::StrImm grapple_hook_g_back_in_the {55796}; // "grapple: hook %g back in the gun (%s), was %s\n"
constexpr game::StrImm grapple_hook_g_hand_g_bit {55821}; // "grapple: hook %g (hand %g) bit %s (%.1f kg) at %v, "
constexpr game::StrImm grapple_hook_g_reeled_home_1f {55880}; // "grapple: hook %g reeled home %.1f units from the rope's e..."
constexpr game::StrImm grapple_hook_g_reeled_home_1f_2 {55882}; // "grapple: hook %g reeled home %.1f units from the rope's e..."
constexpr game::StrImm grapple_hook_g_reeled_in_by {55868}; // "grapple: hook %g reeled in by the button: %.0f units in %..."
constexpr game::StrImm grapple_hook_g_reels_in_along {55869}; // "grapple: hook %g reels in along its rope: %.1f units left..."
constexpr game::StrImm grapple_hook_g_release_pending_3f {55876}; // "grapple: hook %g release pending: %.3f, now %.3f\n"
constexpr game::StrImm grapple_hook_g_s_gun_is {55893}; // "grapple: hook %g's gun is %s now (hook %s, rope %.0f)\n"
constexpr game::StrImm grapple_hook_g_s_holds_the {55867}; // "grapple: hook %g (%s) holds the gun lying about: rope %.0..."
constexpr game::StrImm grapple_hook_g_s_load_at {55852}; // "grapple: hook %g's load at %.0f u/s relative to you: kept..."
constexpr game::StrImm grapple_hook_g_s_load_doesn {55853}; // "grapple: hook %g's load doesn't come (%.0f over, coming a..."
constexpr game::StrImm grapple_hook_g_s_rope_beam {55790}; // "grapple: hook %g's rope beam (%s, id %g) ended\n"
constexpr game::StrImm grapple_hook_g_s_rope_from {55865}; // "grapple: hook %g's rope from the gun now, not your body: ..."
constexpr game::StrImm grapple_hook_g_s_rope_gives {55855}; // "grapple: hook %g's rope gives (the last resort): %.0f -> ..."
constexpr game::StrImm grapple_hook_g_s_s_s {55795}; // "grapple: hook %g %s -> %s (%s) after %.2f s, rope %.0f, a..."
constexpr game::StrImm grapple_hook_g_stays_in_the {55875}; // "grapple: hook %g stays in: the trigger let go with the gu..."
constexpr game::StrImm grapple_hook_g_stuck_1f_units {55883}; // "grapple: hook %g stuck %.1f units from the rope's end in ..."
constexpr game::StrImm grapple_hook_g_the_trigger_let {55874}; // "grapple: hook %g: the trigger let go (%s)\n"
constexpr game::StrImm grapple_reel {55846}; // "grapple reel"
constexpr game::StrImm grapple_report_g_hooks_main_hand {55909}; // "grapple report: %g hooks; main hand %g flags %g, off hand..."
constexpr game::StrImm grapple_report_hook_g_motion_time {55904}; // "grapple report: hook %g motion: time %.2f, hook moving %v..."
constexpr game::StrImm grapple_report_hook_g_s_s {55900}; // "grapple report: hook %g %s (%s), gun %s, "
constexpr game::StrImm grapple_report_you_at_v_the {55910}; // "grapple report: you at %v, the main hand at %v, the off h..."
constexpr game::StrImm grapple_rope_taut_at_0f_u {55843}; // "grapple: rope taut at %.0f u/s\n"
constexpr game::StrImm grapple_s_reeled_in_taken_nl {55857}; // "grapple: %s reeled in: taken\n"
constexpr game::StrImm grapple_s_staggered_nl {55844}; // "grapple: %s staggered\n"
constexpr game::StrImm grapplepull {55814}; // "grapplepull"
constexpr game::StrImm hit_at_2f {55834}; // "hit at %.2f"
constexpr game::StrImm holster_g {55898}; // "holster %g"
constexpr game::StrImm hook {54432}; // "hook"
constexpr game::StrImm hook_s {55808}; // "hook %s"
constexpr game::StrImm huge_the_reel_pulls_you {55820}; // "huge: the reel pulls you"
constexpr game::StrImm in {55792}; // "in"
constexpr game::StrImm in_holster_g {55891}; // "in holster %g"
constexpr game::StrImm in_the_main_hand {55890}; // "in the main hand"
constexpr game::StrImm in_the_off_hand {55889}; // "in the off hand"
constexpr game::StrImm its_gun_is_gone {55894}; // "its gun is gone"
constexpr game::StrImm its_holder_died_or_was_teleported {55895}; // "its holder died or was teleported"
constexpr game::StrImm itself {55901}; // "itself"
constexpr game::StrImm loose {55793}; // "loose"
constexpr game::StrImm lying_about {55892}; // "lying about"
constexpr game::StrImm lying_at_v {55899}; // "lying at %v"
constexpr game::StrImm main_hand {55897}; // "main hand"
constexpr game::StrImm mass {54238}; // "mass"
constexpr game::StrImm medium {55819}; // "medium"
constexpr game::StrImm missed {55811}; // "missed"
constexpr game::StrImm monster_armagon {53658}; // "monster_armagon"
constexpr game::StrImm monster_army {53651}; // "monster_army"
constexpr game::StrImm monster_boss {53517}; // "monster_boss"
constexpr game::StrImm monster_brute {55780}; // "monster_brute"
constexpr game::StrImm monster_d1boss {55782}; // "monster_d1boss"
constexpr game::StrImm monster_d2boss {55783}; // "monster_d2boss"
constexpr game::StrImm monster_demon1 {53520}; // "monster_demon1"
constexpr game::StrImm monster_dog {53519}; // "monster_dog"
constexpr game::StrImm monster_dragon {53660}; // "monster_dragon"
constexpr game::StrImm monster_eel {53522}; // "monster_eel"
constexpr game::StrImm monster_enforcer {53646}; // "monster_enforcer"
constexpr game::StrImm monster_excavator {55781}; // "monster_excavator"
constexpr game::StrImm monster_fish {53523}; // "monster_fish"
constexpr game::StrImm monster_gremlin {53518}; // "monster_gremlin"
constexpr game::StrImm monster_hell_knight {53638}; // "monster_hell_knight"
constexpr game::StrImm monster_kamikaze {55779}; // "monster_kamikaze"
constexpr game::StrImm monster_knight {53524}; // "monster_knight"
constexpr game::StrImm monster_lava_man {53859}; // "monster_lava_man"
constexpr game::StrImm monster_morph {53776}; // "monster_morph"
constexpr game::StrImm monster_mummy {53721}; // "monster_mummy"
constexpr game::StrImm monster_ogre {53624}; // "monster_ogre"
constexpr game::StrImm monster_ogre_marksman {53665}; // "monster_ogre_marksman"
constexpr game::StrImm monster_oldone {53858}; // "monster_oldone"
constexpr game::StrImm monster_oldone_new {53860}; // "monster_oldone_new"
constexpr game::StrImm monster_orb {53627}; // "monster_orb"
constexpr game::StrImm monster_ranged_knight {53640}; // "monster_ranged_knight"
constexpr game::StrImm monster_scourge {53656}; // "monster_scourge"
constexpr game::StrImm monster_shalrath {53653}; // "monster_shalrath"
constexpr game::StrImm monster_shambler {53630}; // "monster_shambler"
constexpr game::StrImm monster_sknight {55778}; // "monster_sknight"
constexpr game::StrImm monster_spikemine {55777}; // "monster_spikemine"
constexpr game::StrImm monster_super_shambler {53773}; // "monster_super_shambler"
constexpr game::StrImm monster_super_wrath {53774}; // "monster_super_wrath"
constexpr game::StrImm monster_sword {53775}; // "monster_sword"
constexpr game::StrImm monster_tarbaby {53521}; // "monster_tarbaby"
constexpr game::StrImm monster_wizard {53633}; // "monster_wizard"
constexpr game::StrImm monster_wrath {53644}; // "monster_wrath"
constexpr game::StrImm monster_zombie {53635}; // "monster_zombie"
constexpr game::StrImm n1f_u_s_relative_to_you {55907}; // ", %.1f u/s relative to you"
constexpr game::StrImm nl {53510}; // "\n"
constexpr game::StrImm no_hook_out {55807}; // "no hook out"
constexpr game::StrImm none_its_box {55833}; // "none (its box)"
constexpr game::StrImm none_the_box {55839}; // "none (the box)"
constexpr game::StrImm nowhere {55888}; // "nowhere"
constexpr game::StrImm off_hand {55896}; // "off hand"
constexpr game::StrImm path_1f {55902}; // "path %.1f, "
constexpr game::StrImm pendulum_hit_wav {55863}; // "pendulum/hit.wav"
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm player_axhit2_wav {53747}; // "player/axhit2.wav"
constexpr game::StrImm progs_hook_mdl {55840}; // "progs/hook.mdl"
constexpr game::StrImm reeled_in {55881}; // "reeled in"
constexpr game::StrImm rope_1f_gun_to_hook_1f {55903}; // "rope %.1f, gun to hook %.1f, hook at %v, size %.2f\n"
constexpr game::StrImm s_1f_kg {55859}; // "%s (%.1f kg)"
constexpr game::StrImm s_at_v_moving_v_nl {55887}; // "%s at %v moving %v\n"
constexpr game::StrImm s_comes_to_you_at_0f {55817}; // "%s, comes to you at %.0f u/s"
constexpr game::StrImm s_s_0f_kg {55860}; // "%s (%s, %.0f kg)"
constexpr game::StrImm shot_off_by_s {55810}; // "shot off by %s"
constexpr game::StrImm small_ {55818}; // "small"
constexpr game::StrImm stays_the_reel_pulls_you {55815}; // "stays: the reel pulls you"
constexpr game::StrImm stopped_short_at_the_gun {55884}; // "stopped short at the gun"
constexpr game::StrImm the_detach_button {55809}; // "the detach button"
constexpr game::StrImm the_gun_at_v_s_rope {55822}; // "the gun at %v: %s; rope %.0f\n"
constexpr game::StrImm the_gun_moving_v_1f_u {55905}; // ", the gun moving %v (%.1f u/s)"
constexpr game::StrImm the_hook_bit {55830}; // "the hook bit"
constexpr game::StrImm the_load_at_v_moving_v {55906}; // ", the load at %v moving %v (%.1f u/s; %.1f relative to you)"
constexpr game::StrImm the_quick_release {55805}; // "the quick release"
constexpr game::StrImm the_reel_yanks_it_free {55885}; // "the reel yanks it free"
constexpr game::StrImm the_rope_at_its_longest {55854}; // "the rope at its longest"
constexpr game::StrImm the_rope_overstretched {55856}; // "the rope overstretched"
constexpr game::StrImm the_rope_s_end {55866}; // "the rope's end"
constexpr game::StrImm the_sky {55827}; // "the sky"
constexpr game::StrImm the_trigger_let_go {55877}; // "the trigger let go"
constexpr game::StrImm the_world {55813}; // "the world"
constexpr game::StrImm thrown_weapon {53762}; // "thrown_weapon"
constexpr game::StrImm vr_blade_flesh_in_wav {55829}; // "vr/blade_flesh_in.wav"
constexpr game::StrImm vr_grapple_reel_wav {55845}; // "vr/grapple_reel.wav"
constexpr game::StrImm vr_grapple_taut_wav {55842}; // "vr/grapple_taut.wav"
constexpr game::StrImm vr_grapple_unreel_wav {55849}; // "vr/grapple_unreel.wav"
constexpr game::StrImm weapons_chain1_wav {55803}; // "weapons/chain1.wav"
constexpr game::StrImm weapons_tink1_wav {54603}; // "weapons/tink1.wav"
constexpr game::StrImm what_it_bit_is_gone {55878}; // "what it bit is gone"
constexpr game::StrImm what_it_hit_is_dead {55831}; // "what it hit is dead"
constexpr game::StrImm you {55862}; // "you"
} // namespace qstr
using game::Ent;
using game::FnFrame;
using game::SelfScope;
namespace bi = game::bi;
} // namespace

namespace qc
{

// vr_grapple.qc:192
float VR_Grapple_Debug ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Grapple_Debug);
	// return cvar_hget(cvarh_vr_grapple_debug);
	F (OFS_PARM0) = G->cvarh_vr_grapple_debug;
	QCPP_BUILTIN (155526, 1, 241); // cvar_hget
	return F (OFS_RETURN);
}

// vr_grapple.qc:197
float VR_Grapple_RopeMode ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Grapple_RopeMode);
	// return cvar_hget(cvarh_vr_grapple_rope);
	F (OFS_PARM0) = G->cvarh_vr_grapple_rope;
	QCPP_BUILTIN (155529, 1, 241); // cvar_hget
	return F (OFS_RETURN);
}

// vr_grapple.qc:203
float VR_Grapple_MaxLen ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Grapple_MaxLen);
	// return max(64, cvar_hget(cvarh_vr_grapple_max_length));
	F (OFS_PARM0) = G->cvarh_vr_grapple_max_length;
	QCPP_BUILTIN (155532, 1, 241); // cvar_hget
	F (OFS_PARM0) = 64.0f;
	F (OFS_PARM1) = F (OFS_RETURN);
	QCPP_BUILTIN (155535, 2, 58); // max
	return F (OFS_RETURN);
}

// vr_grapple.qc:209
void VR_Grapple_Haptic (Ent self, float xHand, float xDuration, float xFrequency, float xAmplitude)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Grapple_Haptic);
	float k;
	// if(xHand < 0)
	if (xHand < 0.0f)
	{
		// return;
		return;
	}
	// float k = min(1, max(0, cvar_hget(cvarh_vr_grapple_haptics)));
	k = qbi::min_ (1.0f, qbi::max_ (0.0f, bi::clientpref (self, G->cvarh_vr_grapple_haptics)));
	// if(k > 0 && xAmplitude > 0)
	if ((k > 0.0f) && (xAmplitude > 0.0f))
	{
		// VRGunHaptic(xHand, xDuration, xFrequency, min(1, xAmplitude * k));
		qc::VRGunHaptic (self, xHand, xDuration, xFrequency, qbi::min_ (1.0f, xAmplitude * k));
	}
	// };
}

// vr_grapple.qc:224
float VR_Grapple_MonsterMass (Ent m)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Grapple_MonsterMass);
	int c;
	// string c = m.classname;
	c = E (m)->classname.id ();
	// if(c == "monster_fish")          { return 15; }
	if (QCPP_SEQ (c, qstr::monster_fish))
	{
		return 15.0f;
	}
	// if(c == "monster_spikemine")     { return 20; }
	if (QCPP_SEQ (c, qstr::monster_spikemine))
	{
		return 20.0f;
	}
	// if(c == "monster_tarbaby")       { return 25; }
	if (QCPP_SEQ (c, qstr::monster_tarbaby))
	{
		return 25.0f;
	}
	// if(c == "monster_gremlin")       { return 30; }
	if (QCPP_SEQ (c, qstr::monster_gremlin))
	{
		return 30.0f;
	}
	// if(c == "monster_dog")           { return 35; }
	if (QCPP_SEQ (c, qstr::monster_dog))
	{
		return 35.0f;
	}
	// if(c == "monster_eel")           { return 40; }
	if (QCPP_SEQ (c, qstr::monster_eel))
	{
		return 40.0f;
	}
	// if(c == "monster_wizard")        { return 50; }
	if (QCPP_SEQ (c, qstr::monster_wizard))
	{
		return 50.0f;
	}
	// if(c == "monster_orb")           { return 120; } // (Dawn of the Machine's flying eye: as big as a shambler, hollow)
	if (QCPP_SEQ (c, qstr::monster_orb))
	{
		return 120.0f;
	}
	// if(c == "monster_zombie")        { return 70; }
	if (QCPP_SEQ (c, qstr::monster_zombie))
	{
		return 70.0f;
	}
	// if(c == "monster_army")          { return 80; }
	if (QCPP_SEQ (c, qstr::monster_army))
	{
		return 80.0f;
	}
	// if(c == "monster_knight")        { return 90; }
	if (QCPP_SEQ (c, qstr::monster_knight))
	{
		return 90.0f;
	}
	// if(c == "monster_wrath")         { return 90; }
	if (QCPP_SEQ (c, qstr::monster_wrath))
	{
		return 90.0f;
	}
	// if(c == "monster_enforcer")      { return 100; }
	if (QCPP_SEQ (c, qstr::monster_enforcer))
	{
		return 100.0f;
	}
	// if(c == "monster_mummy")         { return 140; }
	if (QCPP_SEQ (c, qstr::monster_mummy))
	{
		return 140.0f;
	}
	// if(c == "monster_hell_knight")   { return 150; }
	if (QCPP_SEQ (c, qstr::monster_hell_knight))
	{
		return 150.0f;
	}
	// if(c == "monster_ranged_knight") { return 150; } // (Dawn of the Machine's: a death knight's build)
	if (QCPP_SEQ (c, qstr::monster_ranged_knight))
	{
		return 150.0f;
	}
	// if(c == "monster_sknight")       { return 150; }
	if (QCPP_SEQ (c, qstr::monster_sknight))
	{
		return 150.0f;
	}
	// if(c == "monster_sword")         { return 150; }
	if (QCPP_SEQ (c, qstr::monster_sword))
	{
		return 150.0f;
	}
	// if(c == "monster_ogre")          { return 250; }
	if (QCPP_SEQ (c, qstr::monster_ogre))
	{
		return 250.0f;
	}
	// if(c == "monster_ogre_marksman") { return 250; }
	if (QCPP_SEQ (c, qstr::monster_ogre_marksman))
	{
		return 250.0f;
	}
	// if(c == "monster_demon1")        { return 250; }
	if (QCPP_SEQ (c, qstr::monster_demon1))
	{
		return 250.0f;
	}
	// if(c == "monster_shalrath")      { return 250; }
	if (QCPP_SEQ (c, qstr::monster_shalrath))
	{
		return 250.0f;
	}
	// if(c == "monster_morph")         { return 300; }
	if (QCPP_SEQ (c, qstr::monster_morph))
	{
		return 300.0f;
	}
	// if(c == "monster_scourge")       { return 300; }
	if (QCPP_SEQ (c, qstr::monster_scourge))
	{
		return 300.0f;
	}
	// if(c == "monster_super_wrath")   { return 450; }
	if (QCPP_SEQ (c, qstr::monster_super_wrath))
	{
		return 450.0f;
	}
	// if(c == "monster_shambler")      { return 600; }
	if (QCPP_SEQ (c, qstr::monster_shambler))
	{
		return 600.0f;
	}
	// if(c == "monster_super_shambler") { return 800; } // (Dawn of the Machine's: bigger)
	if (QCPP_SEQ (c, qstr::monster_super_shambler))
	{
		return 800.0f;
	}
	// if(c == "monster_kamikaze")      { return 90; }
	if (QCPP_SEQ (c, qstr::monster_kamikaze))
	{
		return 90.0f;
	}
	// if(c == "monster_brute")         { return 600; }
	if (QCPP_SEQ (c, qstr::monster_brute))
	{
		return 600.0f;
	}
	// if(c == "monster_excavator")     { return 600; }
	if (QCPP_SEQ (c, qstr::monster_excavator))
	{
		return 600.0f;
	}
	// if(c == "monster_d1boss")        { return 5000; }
	if (QCPP_SEQ (c, qstr::monster_d1boss))
	{
		return 5000.0f;
	}
	// if(c == "monster_d2boss")        { return 5000; }
	if (QCPP_SEQ (c, qstr::monster_d2boss))
	{
		return 5000.0f;
	}
	// if(c == "monster_lava_man")      { return 3000; }
	if (QCPP_SEQ (c, qstr::monster_lava_man))
	{
		return 3000.0f;
	}
	// if(c == "monster_dragon")        { return 3000; }
	if (QCPP_SEQ (c, qstr::monster_dragon))
	{
		return 3000.0f;
	}
	// if(c == "monster_armagon")       { return 3000; }
	if (QCPP_SEQ (c, qstr::monster_armagon))
	{
		return 3000.0f;
	}
	// if(c == "monster_boss")          { return 5000; }
	if (QCPP_SEQ (c, qstr::monster_boss))
	{
		return 5000.0f;
	}
	// if(c == "monster_oldone")        { return 10000; }
	if (QCPP_SEQ (c, qstr::monster_oldone))
	{
		return 10000.0f;
	}
	// if(c == "monster_oldone_new")    { return 10000; } // (Dawn of the Machine's)
	if (QCPP_SEQ (c, qstr::monster_oldone_new))
	{
		return 10000.0f;
	}
	// return max(10, m.size_x * m.size_y * m.size_z * (80 / (24 * 24 * 51)));
	return qbi::max_ (10.0f, ((E (m)->size.x * E (m)->size.y) * E (m)->size.z) * 0.00272331154f);
}

// vr_grapple.qc:274
float VR_Grapple_IsPlainPickup (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Grapple_IsPlainPickup);
	// if(deathmatch || coop || !(e.flags & FL_ITEM) || e.solid != SOLID_TRIGGER || e.model == string_null)
	if ((G->deathmatch || G->coop || !(float)((int)E (e)->flags & (int)qk::FL_ITEM) || (E (e)->solid != qk::SOLID_TRIGGER)) ||
	    QCPP_SEQ (E (e)->model, G->string_null))
	{
		// return FALSE;
		return 0.0f;
	}
	// if(!e.handtouch || e.handtouch == SUB_Null)
	if (!(E (e)->handtouch) || E (e)->handtouch == game::Fn (fnum::SUB_Null))
	{
		// return FALSE;
		return 0.0f;
	}
	// return TRUE;
	return 1.0f;
}

// vr_grapple.qc:289
float VR_Grapple_IsProp (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Grapple_IsProp);
	// if(e == world || e.model == string_null || e.solid == SOLID_NOT || e.solid == SOLID_BSP ||
	// (e.flags & (FL_MONSTER | FL_CLIENT)))
	if ((e == G->world) || QCPP_SEQ (E (e)->model, G->string_null) || (E (e)->solid == qk::SOLID_NOT) ||
	    (E (e)->solid == qk::SOLID_BSP) || (float)((int)E (e)->flags & (int)40.0f))
	{
		// return FALSE;
		return 0.0f;
	}
	// if(e.carry_player != world || e.fg_state != 0 || e.classname == "hook") // (a loose hook: not bitten by another)
	if ((E (e)->carry_player != G->world) || (E (e)->fg_state != 0.0f) || QCPP_SEQ (E (e)->classname, qstr::hook))
	{
		// return FALSE;
		return 0.0f;
	}
	// if(VR_WallTorch_IsTorch(e))
	if (qc::VR_WallTorch_IsTorch (e) != 0.0f)
	{
		// return e.wt_state != 0;
		return E (e)->wt_state != 0.0f;
	}
	// if(e.vr_rigid && (e.movetype == MOVETYPE_TOSS || e.movetype == MOVETYPE_BOUNCE))
	if (E (e)->vr_rigid && ((E (e)->movetype == qk::MOVETYPE_TOSS) || (E (e)->movetype == qk::MOVETYPE_BOUNCE)))
	{
		// return TRUE;
		return 1.0f;
	}
	// if(e.flags & FL_FORCEGRABBABLE)
	if ((float)((int)E (e)->flags & (int)qk::FL_FORCEGRABBABLE) != 0.0f)
	{
		// return TRUE;
		return 1.0f;
	}
	// if(e.classname == "thrown_weapon")
	if (QCPP_SEQ (E (e)->classname, qstr::thrown_weapon))
	{
		// return TRUE;
		return 1.0f;
	}
	// return VR_Grapple_IsPlainPickup(e);
	return qc::VR_Grapple_IsPlainPickup (e);
}

// vr_grapple.qc:320
float VR_Grapple_Movable (Ent t)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Grapple_Movable);
	// return t.carry_player == world && t.fg_state == 0;
	return (E (t)->carry_player == G->world) && (E (t)->fg_state == 0.0f);
}

// vr_grapple.qc:328
Ent VR_Grapple_PropHolder (Ent xProp)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Grapple_PropHolder);
	float t1 = F (80529); // (read before written on a path: the VM's slot)
	float t0;
	int h;
	// for(entity h = find(world, classname, "hook"); h != world; h = find(h, classname, "hook"))
	h = bi::find (G->world, fld::classname, qstr::hook).ofs ();
	for (;;)
	{
		frame.loop ();
		if (!(h != G->world.ofs ()))
			break;
		// if(h.enemy == xProp && h.gh_state == GS_BITTEN && h.gh_kind == GH_PROP)
		t0 = E (h)->enemy == xProp;
		if (QI (t0))
		{
			t1 = E (h)->gh_state == qk::GS_BITTEN;
		}
		t0 = t0 && t1;
		if (QI (t0))
		{
			t1 = E (h)->gh_kind == qk::GH_PROP;
		}
		if (t0 && t1)
		{
			// if(VR_Grapple_FindGun(h) && gg_player != world)
			if (qc::VR_Grapple_FindGun (Ent (h)) && (G->gg_player != G->world))
			{
				// return gg_player;
				return G->gg_player;
			}
			// return h.owner;
			return E (h)->owner;
		}
		// }
		h = bi::find (Ent (h), fld::classname, qstr::hook).ofs ();
	}
	// return world;
	return G->world;
}

// vr_grapple.qc:346
float VR_Grapple_Turned (Ent h)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Grapple_Turned);
	// return h.gh_kind == GH_PROP || h.gh_turned;
	return (E (h)->gh_kind == qk::GH_PROP) || E (h)->gh_turned;
}

// vr_grapple.qc:353
glm::vec3 VR_Grapple_Local (Ent h, Ent t, glm::vec3 xAt)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Grapple_Local);
	float t0;
	glm::vec3 d, o, bx, by, bz, l, v0;
	// vector d = xAt - t.origin;
	d = xAt - E (t)->origin;
	// if(VR_Grapple_Turned(h))
	if (qc::VR_Grapple_Turned (h) != 0.0f)
	{
		// vector o = modelpoint(t, t.angles, '0 0 0');
		o = bi::modelpoint (t, E (t)->angles, glm::vec3 (0.0f, 0.0f, 0.0f));
		// vector bx = modelpoint(t, t.angles, '1 0 0') - o;
		bx = bi::modelpoint (t, E (t)->angles, glm::vec3 (1.0f, 0.0f, 0.0f)) - o;
		// vector by = modelpoint(t, t.angles, '0 1 0') - o;
		by = bi::modelpoint (t, E (t)->angles, glm::vec3 (0.0f, 1.0f, 0.0f)) - o;
		// vector bz = modelpoint(t, t.angles, '0 0 1') - o;
		bz = bi::modelpoint (t, E (t)->angles, glm::vec3 (0.0f, 0.0f, 1.0f)) - o;
		// d = d - o;
		d = d - o;
		// l_x = (d * bx) / max(0.0001, bx * bx);
		t0 = qdot (d, bx);
		l.x = t0 / qbi::max_ (9.99999975e-05f, qdot (bx, bx));
		// l_y = (d * by) / max(0.0001, by * by);
		t0 = qdot (d, by);
		l.y = t0 / qbi::max_ (9.99999975e-05f, qdot (by, by));
		// l_z = (d * bz) / max(0.0001, bz * bz);
		t0 = qdot (d, bz);
		l.z = t0 / qbi::max_ (9.99999975e-05f, qdot (bz, bz));
		// return l;
		return l;
	}
	// if(t != world && t.solid != SOLID_BSP)
	if (t != G->world && E (t)->solid != qk::SOLID_BSP)
	{
		// makevectors('0 1 0' * t.angles_y);
		bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (t)->angles.y);
		// return '1 0 0' * (d * v_forward) + '0 1 0' * (d * v_right) + '0 0 1' * (d * v_up);
		v0 = glm::vec3 (1.0f, 0.0f, 0.0f) * qdot (d, G->v_forward);
		v0 = v0 + (glm::vec3 (0.0f, 1.0f, 0.0f) * qdot (d, G->v_right));
		return v0 + (glm::vec3 (0.0f, 0.0f, 1.0f) * qdot (d, G->v_up));
	}
	// return d;
	return d;
}

// vr_grapple.qc:379
float VR_Grapple_HookScale (Ent h)
{
	const FnFrame frame (fnum::VR_Grapple_HookScale);
	// if(h.scale > 0)
	if (E (h)->scale > 0.0f)
	{
		// return h.scale;
		return E (h)->scale;
	}
	// return 1;
	return 1.0f;
}

// vr_grapple.qc:389
float VR_Grapple_NewHookScale ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Grapple_NewHookScale);
	// return min(2, max(0.2, cvar_hget(cvarh_vr_grapple_hook_scale)));
	F (OFS_PARM0) = G->cvarh_vr_grapple_hook_scale;
	QCPP_BUILTIN (155895, 1, 241); // cvar_hget
	F (OFS_PARM0) = 0.200000003f;
	F (OFS_PARM1) = F (OFS_RETURN);
	QCPP_BUILTIN (155898, 2, 58); // max
	F (OFS_PARM0) = 2.0f;
	F (OFS_PARM1) = F (OFS_RETURN);
	QCPP_BUILTIN (155901, 2, 57); // min
	return F (OFS_RETURN);
}

// vr_grapple.qc:397
float VR_Grapple_HookHome ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Grapple_HookHome);
	// return max(0.5, cvar_hget(cvarh_vr_grapple_reel_home));
	F (OFS_PARM0) = G->cvarh_vr_grapple_reel_home;
	QCPP_BUILTIN (155904, 1, 241); // cvar_hget
	F (OFS_PARM0) = 0.5f;
	F (OFS_PARM1) = F (OFS_RETURN);
	QCPP_BUILTIN (155907, 2, 58); // max
	return F (OFS_RETURN);
}

// vr_grapple.qc:402
float VR_Grapple_HookShortest ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Grapple_HookShortest);
	// return max(0, VR_Grapple_HookHome() - GH_HOME);
	return qbi::max_ (0.0f, qc::VR_Grapple_HookHome () - qk::GH_HOME);
}

// vr_grapple.qc:408
glm::vec3 VR_Grapple_HookPoint (Ent h)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Grapple_HookPoint);
	int t;
	glm::vec3 v0;
	// entity t = h.enemy;
	t = E (h)->enemy.ofs ();
	// if(VR_Grapple_Turned(h))
	if (qc::VR_Grapple_Turned (h) != 0.0f)
	{
		// return t.origin + modelpoint(t, t.angles, h.gh_ofs);
		v0 = E (t)->origin;
		v0 = v0 + bi::modelpoint (Ent (t), E (t)->angles, E (h)->gh_ofs);
		return v0;
	}
	// if(t != world && t.solid != SOLID_BSP)
	if (t != G->world.ofs () && E (t)->solid != qk::SOLID_BSP)
	{
		// makevectors('0 1 0' * t.angles_y);
		bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (t)->angles.y);
		// return t.origin + v_forward * h.gh_ofs_x + v_right * h.gh_ofs_y + v_up * h.gh_ofs_z;
		v0 = E (t)->origin + (G->v_forward * E (h)->gh_ofs.x);
		v0 = v0 + (G->v_right * E (h)->gh_ofs.y);
		return v0 + (G->v_up * E (h)->gh_ofs.z);
	}
	// return t.origin + h.gh_ofs;
	return E (t)->origin + E (h)->gh_ofs;
}

// vr_grapple.qc:425
glm::vec3 VR_Grapple_RopeEnd (Ent h)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Grapple_RopeEnd);
	// if(h.gh_kind == GH_PROP || gg_player == world)
	if ((E (h)->gh_kind == qk::GH_PROP) || (G->gg_player == G->world))
	{
		// return gg_at;
		return G->gg_at;
	}
	// return gg_player.origin;
	return E (G->gg_player)->origin;
}

// vr_grapple.qc:445
void VR_Grapple_RopeShape (Ent h)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Grapple_RopeShape);
	int skipB;
	glm::vec3 game, end, beyond;
	// vector game = VR_Grapple_RopeEnd(h);
	game = qc::VR_Grapple_RopeEnd (h);
	// vector end = VR_Grapple_HookPoint(h);
	end = qc::VR_Grapple_HookPoint (h);
	// gr_sim = world;
	G->gr_sim = G->world;
	// if(cvar_hget(cvarh_vr_grapple_rope_sim) && (h.gh_state == GS_BITTEN || h.gh_state == GS_LOOSE))
	if (qbi::cvar_hget (G->cvarh_vr_grapple_rope_sim) &&
	    (E (h)->gh_state == qk::GS_BITTEN || E (h)->gh_state == qk::GS_LOOSE))
	{
		// entity skipB = h.enemy;
		skipB = E (h)->enemy.ofs ();
		// if(skipB == world)
		if (skipB == G->world.ofs ())
		{
			// skipB = h;
			skipB = h.ofs ();
		}
		// gr_path = ropestep(h, gg_at, game, end, h.gh_len, gg_ent, skipB);
		G->gr_path = bi::ropestep (h, G->gg_at, game, end, E (h)->gh_len, G->gg_ent, Ent (skipB));
		// gr_pa = ropepivot(h, 0);
		G->gr_pa = bi::ropepivot (h, 0.0f);
		// gr_pb = ropepivot(h, 1);
		G->gr_pb = bi::ropepivot (h, 1.0f);
		// vector beyond = ropepivot(h, 2);
		beyond = bi::ropepivot (h, 2.0f);
		// gr_ba = beyond_x;
		G->gr_ba = beyond.x;
		// gr_bb = beyond_y;
		G->gr_bb = beyond.y;
		// gr_sim = h;
		G->gr_sim = h;
		// return;
		return;
	}
	// gr_path = vlen(end - game);
	G->gr_path = qbi::vlen (end - game);
	// gr_pa = end;
	G->gr_pa = end;
	// gr_ba = 0;
	G->gr_ba = 0.0f;
	// gr_pb = game;
	G->gr_pb = game;
	// gr_bb = 0;
	G->gr_bb = 0.0f;
	// };
}

// vr_grapple.qc:480
float VR_Grapple_TagOf (float xFlags)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Grapple_TagOf);
	// return (xFlags - (xFlags & (GH_TAG_UNIT - 1))) / GH_TAG_UNIT;
	return (xFlags - (float)((int)xFlags & (int)255.0f)) / qk::GH_TAG_UNIT;
}

// vr_grapple.qc:485
float VR_Grapple_WithTag (float xFlags, float xTag)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Grapple_WithTag);
	// return (xFlags & (GH_TAG_UNIT - 1)) + xTag * GH_TAG_UNIT;
	return (float)((int)xFlags & (int)255.0f) + (xTag * qk::GH_TAG_UNIT);
}

// vr_grapple.qc:491
float VR_Grapple_StripTag (float xFlags)
{
	const FnFrame frame (fnum::VR_Grapple_StripTag);
	// return VR_Grapple_WithTag(xFlags, 0);
	return qc::VR_Grapple_WithTag (xFlags, 0.0f);
}

// vr_grapple.qc:497
float VR_Grapple_StripTagOf (float wid, float xFlags)
{
	const FnFrame frame (fnum::VR_Grapple_StripTagOf);
	// return wid == WID_GRAPPLE ? VR_Grapple_StripTag(xFlags) : xFlags;
	if (wid == WID_GRAPPLE)
	{
		return qc::VR_Grapple_StripTag (xFlags);
	}
	return xFlags;
}

// vr_grapple.qc:503
Ent VR_Grapple_HookOf (float xTag)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Grapple_HookOf);
	int h;
	// if(xTag <= 0)
	if (xTag <= 0.0f)
	{
		// return world;
		return G->world;
	}
	// entity h = find(world, classname, "hook");
	h = bi::find (G->world, fld::classname, qstr::hook).ofs ();
	// while(h)
	for (;;)
	{
		frame.loop ();
		if (!h)
			break;
		// if(h.gh_tag == xTag)
		if (E (h)->gh_tag == xTag)
		{
			// return h;
			return Ent (h);
		}
		// h = find(h, classname, "hook");
		h = bi::find (Ent (h), fld::classname, qstr::hook).ofs ();
	}
	// }
	// return world;
	return G->world;
}

// vr_grapple.qc:522
float VR_Grapple_NewTag ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Grapple_NewTag);
	int t90;
	float n;
	// float n = 0;
	n = 0.0f;
	// while(n < 16)
	for (;;)
	{
		frame.loop ();
		if (!(n < 16.0f))
			break;
		// gh_nexttag = gh_nexttag + 1;
		G->gh_nexttag = G->gh_nexttag + 1.0f;
		// if(gh_nexttag > GH_TAG_MAX)
		if (G->gh_nexttag > qk::GH_TAG_MAX)
		{
			// gh_nexttag = 1;
			G->gh_nexttag = 1.0f;
		}
		// if(VR_Grapple_HookOf(gh_nexttag) == world)
		t90 = qc::VR_Grapple_HookOf (G->gh_nexttag).ofs ();
		if (t90 == G->world.ofs ())
		{
			// return gh_nexttag;
			return G->gh_nexttag;
		}
		// n = n + 1;
		n = n + 1.0f;
	}
	// }
	// return gh_nexttag;
	return G->gh_nexttag;
}

// vr_grapple.qc:542
float VR_Grapple_HolsterWeapon (Ent p, float s)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Grapple_HolsterWeapon);
	// if(s == QVR_HS_LEFT_SHOULDER_HOLSTER)  { return p.holsterweapon0; }
	if (s == qk::QVR_HS_LEFT_SHOULDER_HOLSTER)
	{
		return E (p)->holsterweapon0;
	}
	// if(s == QVR_HS_RIGHT_SHOULDER_HOLSTER) { return p.holsterweapon1; }
	if (s == qk::QVR_HS_RIGHT_SHOULDER_HOLSTER)
	{
		return E (p)->holsterweapon1;
	}
	// if(s == QVR_HS_LEFT_HIP_HOLSTER)       { return p.holsterweapon2; }
	if (s == qk::QVR_HS_LEFT_HIP_HOLSTER)
	{
		return E (p)->holsterweapon2;
	}
	// if(s == QVR_HS_RIGHT_HIP_HOLSTER)      { return p.holsterweapon3; }
	if (s == qk::QVR_HS_RIGHT_HIP_HOLSTER)
	{
		return E (p)->holsterweapon3;
	}
	// if(s == QVR_HS_LEFT_UPPER_HOLSTER)     { return p.holsterweapon4; }
	if (s == qk::QVR_HS_LEFT_UPPER_HOLSTER)
	{
		return E (p)->holsterweapon4;
	}
	// if(s == QVR_HS_RIGHT_UPPER_HOLSTER)    { return p.holsterweapon5; }
	if (s == qk::QVR_HS_RIGHT_UPPER_HOLSTER)
	{
		return E (p)->holsterweapon5;
	}
	// return 0;
	return 0.0f;
}

// vr_grapple.qc:553
float VR_Grapple_HolsterFlags (Ent p, float s)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Grapple_HolsterFlags);
	// if(s == QVR_HS_LEFT_SHOULDER_HOLSTER)  { return p.holsterweaponflags0; }
	if (s == qk::QVR_HS_LEFT_SHOULDER_HOLSTER)
	{
		return E (p)->holsterweaponflags0;
	}
	// if(s == QVR_HS_RIGHT_SHOULDER_HOLSTER) { return p.holsterweaponflags1; }
	if (s == qk::QVR_HS_RIGHT_SHOULDER_HOLSTER)
	{
		return E (p)->holsterweaponflags1;
	}
	// if(s == QVR_HS_LEFT_HIP_HOLSTER)       { return p.holsterweaponflags2; }
	if (s == qk::QVR_HS_LEFT_HIP_HOLSTER)
	{
		return E (p)->holsterweaponflags2;
	}
	// if(s == QVR_HS_RIGHT_HIP_HOLSTER)      { return p.holsterweaponflags3; }
	if (s == qk::QVR_HS_RIGHT_HIP_HOLSTER)
	{
		return E (p)->holsterweaponflags3;
	}
	// if(s == QVR_HS_LEFT_UPPER_HOLSTER)     { return p.holsterweaponflags4; }
	if (s == qk::QVR_HS_LEFT_UPPER_HOLSTER)
	{
		return E (p)->holsterweaponflags4;
	}
	// if(s == QVR_HS_RIGHT_UPPER_HOLSTER)    { return p.holsterweaponflags5; }
	if (s == qk::QVR_HS_RIGHT_UPPER_HOLSTER)
	{
		return E (p)->holsterweaponflags5;
	}
	// return 0;
	return 0.0f;
}

// vr_grapple.qc:564
void VR_Grapple_SetHolsterFlags (Ent p, float s, float v)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Grapple_SetHolsterFlags);
	// if(s == QVR_HS_LEFT_SHOULDER_HOLSTER)  { p.holsterweaponflags0 = v; }
	if (s == qk::QVR_HS_LEFT_SHOULDER_HOLSTER)
	{
		p.set (&qfields::holsterweaponflags0, v);
	}
	// if(s == QVR_HS_RIGHT_SHOULDER_HOLSTER) { p.holsterweaponflags1 = v; }
	if (s == qk::QVR_HS_RIGHT_SHOULDER_HOLSTER)
	{
		p.set (&qfields::holsterweaponflags1, v);
	}
	// if(s == QVR_HS_LEFT_HIP_HOLSTER)       { p.holsterweaponflags2 = v; }
	if (s == qk::QVR_HS_LEFT_HIP_HOLSTER)
	{
		p.set (&qfields::holsterweaponflags2, v);
	}
	// if(s == QVR_HS_RIGHT_HIP_HOLSTER)      { p.holsterweaponflags3 = v; }
	if (s == qk::QVR_HS_RIGHT_HIP_HOLSTER)
	{
		p.set (&qfields::holsterweaponflags3, v);
	}
	// if(s == QVR_HS_LEFT_UPPER_HOLSTER)     { p.holsterweaponflags4 = v; }
	if (s == qk::QVR_HS_LEFT_UPPER_HOLSTER)
	{
		p.set (&qfields::holsterweaponflags4, v);
	}
	// if(s == QVR_HS_RIGHT_UPPER_HOLSTER)    { p.holsterweaponflags5 = v; }
	if (s == qk::QVR_HS_RIGHT_UPPER_HOLSTER)
	{
		p.set (&qfields::holsterweaponflags5, v);
	}
	// };
}

// vr_grapple.qc:576
glm::vec3 VR_Grapple_HolsterPos (Ent p, float s)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Grapple_HolsterPos);
	float side;
	glm::vec3 v0;
	// makevectors('0 1 0' * p.v_angle_y);
	bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (p)->v_angle.y);
	// float side = 1;
	side = 1.0f;
	// if(s == QVR_HS_LEFT_SHOULDER_HOLSTER || s == QVR_HS_LEFT_HIP_HOLSTER || s == QVR_HS_LEFT_UPPER_HOLSTER)
	if ((s == qk::QVR_HS_LEFT_SHOULDER_HOLSTER) || (s == qk::QVR_HS_LEFT_HIP_HOLSTER) ||
	    (s == qk::QVR_HS_LEFT_UPPER_HOLSTER))
	{
		// side = -1;
		side = -1.0f;
	}
	// if(s == QVR_HS_LEFT_HIP_HOLSTER || s == QVR_HS_RIGHT_HIP_HOLSTER)
	if ((s == qk::QVR_HS_LEFT_HIP_HOLSTER) || (s == qk::QVR_HS_RIGHT_HIP_HOLSTER))
	{
		// return p.origin + v_right * side * 9 - '0 0 2';
		return (E (p)->origin + ((G->v_right * side) * 9.0f)) - glm::vec3 (0.0f, 0.0f, 2.0f);
	}
	// if(s == QVR_HS_LEFT_UPPER_HOLSTER || s == QVR_HS_RIGHT_UPPER_HOLSTER)
	if ((s == qk::QVR_HS_LEFT_UPPER_HOLSTER) || (s == qk::QVR_HS_RIGHT_UPPER_HOLSTER))
	{
		// return p.origin + v_right * side * 6 + v_forward * 4 + '0 0 12';
		v0 = E (p)->origin + ((G->v_right * side) * 6.0f);
		return (v0 + (G->v_forward * 4.0f)) + glm::vec3 (0.0f, 0.0f, 12.0f);
	}
	// return p.origin + v_right * side * 7 - v_forward * 6 + '0 0 18';
	v0 = E (p)->origin + ((G->v_right * side) * 7.0f);
	return (v0 - (G->v_forward * 6.0f)) + glm::vec3 (0.0f, 0.0f, 18.0f);
}

// vr_grapple.qc:595
float VR_Grapple_HandHas (Ent p, float xHand, float xTag)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Grapple_HandHas);
	// return p.classname == "player" && VRGetEntWeapon(p, xHand) == WID_GRAPPLE &&
	// VR_Grapple_TagOf(VRGetEntWeaponFlags(p, xHand)) == xTag;
	return QCPP_SEQ (E (p)->classname, qstr::player) &&
	       (((E (p)->weapon * (xHand != qk::cVR_OffHand)) + (E (p)->weapon2 * (xHand == qk::cVR_OffHand))) == WID_GRAPPLE) &&
	       (qc::VR_Grapple_TagOf ((E (p)->weaponflags * (xHand != qk::cVR_OffHand)) +
	                              (E (p)->weaponflags2 * (xHand == qk::cVR_OffHand))) == xTag);
}

// vr_grapple.qc:601
float VR_Grapple_HolsterHas (Ent p, float s, float xTag)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Grapple_HolsterHas);
	// return p.classname == "player" && VR_Grapple_HolsterWeapon(p, s) == WID_GRAPPLE &&
	// VR_Grapple_TagOf(VR_Grapple_HolsterFlags(p, s)) == xTag;
	return QCPP_SEQ (E (p)->classname, qstr::player) && (qc::VR_Grapple_HolsterWeapon (p, s) == WID_GRAPPLE) &&
	       (qc::VR_Grapple_TagOf (qc::VR_Grapple_HolsterFlags (p, s)) == xTag);
}

// vr_grapple.qc:607
float VR_Grapple_PropHas (Ent e, float xTag)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Grapple_PropHas);
	// return e.classname == "thrown_weapon" && e.model != string_null && e.weapon == WID_GRAPPLE &&
	// VR_Grapple_TagOf(e.weaponflags) == xTag;
	return QCPP_SEQ (E (e)->classname, qstr::thrown_weapon) && QCPP_SNE (E (e)->model, G->string_null) &&
	       (E (e)->weapon == WID_GRAPPLE) && (qc::VR_Grapple_TagOf (E (e)->weaponflags) == xTag);
}

// vr_grapple.qc:615
float VR_Grapple_NextHolster (float s)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Grapple_NextHolster);
	// if(s < QVR_HS_LEFT_SHOULDER_HOLSTER) { return QVR_HS_LEFT_SHOULDER_HOLSTER; }
	if (s < qk::QVR_HS_LEFT_SHOULDER_HOLSTER)
	{
		return qk::QVR_HS_LEFT_SHOULDER_HOLSTER;
	}
	// if(s < QVR_HS_RIGHT_HIP_HOLSTER)     { return s + 1; }
	if (s < qk::QVR_HS_RIGHT_HIP_HOLSTER)
	{
		return s + 1.0f;
	}
	// if(s < QVR_HS_LEFT_UPPER_HOLSTER)    { return QVR_HS_LEFT_UPPER_HOLSTER; }
	if (s < qk::QVR_HS_LEFT_UPPER_HOLSTER)
	{
		return qk::QVR_HS_LEFT_UPPER_HOLSTER;
	}
	// if(s < QVR_HS_RIGHT_UPPER_HOLSTER)   { return s + 1; }
	if (s < qk::QVR_HS_RIGHT_UPPER_HOLSTER)
	{
		return s + 1.0f;
	}
	// return 0;
	return 0.0f;
}

// vr_grapple.qc:624
void VR_Grapple_GunInHand (Ent p, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Grapple_GunInHand);
	glm::vec3 v7;
	// gg_where = GW_HAND;
	G->gg_where = qk::GW_HAND;
	// gg_player = p;
	G->gg_player = p;
	// gg_hand = xHand;
	G->gg_hand = xHand;
	// entity oldSelf = self;
	// self = p;
	const SelfScope selfScope (p);
	// makevectors(VRGetHandRot(xHand));
	bi::makevectors ((E (G->self)->handrot * float (xHand != qk::cVR_OffHand)) +
	                 (E (G->self)->offhandrot * float (xHand == qk::cVR_OffHand)));
	// gg_at = VRGetMuzzlePos(xHand) + v_forward * 1.5;
	v7 = (E (G->self)->muzzlepos * float (xHand != qk::cVR_OffHand)) +
	     (E (G->self)->offmuzzlepos * float (xHand == qk::cVR_OffHand));
	G->gg_at = v7 + (G->v_forward * 1.5f);
	// self = oldSelf;
	// };
}

// vr_grapple.qc:638
float VR_Grapple_FindGun (Ent h)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Grapple_FindGun);
	float tag, s;
	int p, e;
	glm::vec3 v0;
	// float tag = h.gh_tag;
	tag = E (h)->gh_tag;
	// gg_where = GW_NONE;
	G->gg_where = qk::GW_NONE;
	// gg_player = world;
	G->gg_player = G->world;
	// gg_ent = world;
	G->gg_ent = G->world;
	// gg_hand = 0;
	G->gg_hand = 0.0f;
	// gg_slot = 0;
	G->gg_slot = 0.0f;
	// gg_at = h.origin;
	G->gg_at = E (h)->origin;
	// if(h.gh_where == GW_HAND && VR_Grapple_HandHas(h.gh_wplayer, h.gh_whand, tag))
	if ((E (h)->gh_where == qk::GW_HAND) && qc::VR_Grapple_HandHas (E (h)->gh_wplayer, E (h)->gh_whand, tag))
	{
		// VR_Grapple_GunInHand(h.gh_wplayer, h.gh_whand);
		qc::VR_Grapple_GunInHand (E (h)->gh_wplayer, E (h)->gh_whand);
		// else if(h.gh_where == GW_HOLSTER && VR_Grapple_HolsterHas(h.gh_wplayer, h.gh_wslot, tag))
	}
	else
	{
		if ((E (h)->gh_where == qk::GW_HOLSTER) && qc::VR_Grapple_HolsterHas (E (h)->gh_wplayer, E (h)->gh_wslot, tag))
		{
			// gg_where = GW_HOLSTER;
			G->gg_where = qk::GW_HOLSTER;
			// gg_player = h.gh_wplayer;
			G->gg_player = E (h)->gh_wplayer;
			// gg_slot = h.gh_wslot;
			G->gg_slot = E (h)->gh_wslot;
			// else if(h.gh_where == GW_PROP && VR_Grapple_PropHas(h.gh_went, tag))
		}
		else
		{
			if ((E (h)->gh_where == qk::GW_PROP) && qc::VR_Grapple_PropHas (E (h)->gh_went, tag))
			{
				// gg_where = GW_PROP;
				G->gg_where = qk::GW_PROP;
				// gg_ent = h.gh_went;
				G->gg_ent = E (h)->gh_went;
				// else
				// entity p = VR_Player();
			}
			else
			{
				p = bi::find (G->world, fld::classname, qstr::player).ofs ();
				// while(p && gg_where == GW_NONE)
				for (;;)
				{
					frame.loop ();
					if (!(QF (p) && (G->gg_where == qk::GW_NONE)))
						break;
					// if(VR_Grapple_HandHas(p, cVR_MainHand, tag))
					if (qc::VR_Grapple_HandHas (Ent (p), qk::cVR_MainHand, tag) != 0.0f)
					{
						// VR_Grapple_GunInHand(p, cVR_MainHand);
						qc::VR_Grapple_GunInHand (Ent (p), qk::cVR_MainHand);
						// else if(VR_Grapple_HandHas(p, cVR_OffHand, tag))
					}
					else
					{
						if (qc::VR_Grapple_HandHas (Ent (p), qk::cVR_OffHand, tag) != 0.0f)
						{
							// VR_Grapple_GunInHand(p, cVR_OffHand);
							qc::VR_Grapple_GunInHand (Ent (p), qk::cVR_OffHand);
							// else
							// float s = VR_Grapple_NextHolster(0);
						}
						else
						{
							s = qc::VR_Grapple_NextHolster (0.0f);
							// while(s && gg_where == GW_NONE)
							for (;;)
							{
								frame.loop ();
								if (!(s && (G->gg_where == qk::GW_NONE)))
									break;
								// if(VR_Grapple_HolsterHas(p, s, tag))
								if (qc::VR_Grapple_HolsterHas (Ent (p), s, tag) != 0.0f)
								{
									// gg_where = GW_HOLSTER;
									G->gg_where = qk::GW_HOLSTER;
									// gg_player = p;
									G->gg_player = Ent (p);
									// gg_slot = s;
									G->gg_slot = s;
								}
								// s = VR_Grapple_NextHolster(s);
								s = qc::VR_Grapple_NextHolster (s);
							}
							// }
							// p = VR_NextPlayer(p);
						}
					}
					p = bi::find (Ent (p), fld::classname, qstr::player).ofs ();
				}
				// }
				// entity e = find(world, classname, "thrown_weapon");
				e = bi::find (G->world, fld::classname, qstr::thrown_weapon).ofs ();
				// while(e && gg_where == GW_NONE)
				for (;;)
				{
					frame.loop ();
					if (!(QF (e) && (G->gg_where == qk::GW_NONE)))
						break;
					// if(VR_Grapple_PropHas(e, tag))
					if (qc::VR_Grapple_PropHas (Ent (e), tag) != 0.0f)
					{
						// gg_where = GW_PROP;
						G->gg_where = qk::GW_PROP;
						// gg_ent = e;
						G->gg_ent = Ent (e);
					}
					// e = find(e, classname, "thrown_weapon");
					e = bi::find (Ent (e), fld::classname, qstr::thrown_weapon).ofs ();
				}
				// }
				// if(gg_where == GW_HOLSTER)
			}
		}
	}
	if (G->gg_where == qk::GW_HOLSTER)
	{
		// gg_at = VR_Grapple_HolsterPos(gg_player, gg_slot);
		G->gg_at = qc::VR_Grapple_HolsterPos (G->gg_player, G->gg_slot);
		// else if(gg_where == GW_PROP)
	}
	else if (G->gg_where == qk::GW_PROP)
	{
		// gg_at = gg_ent.origin + modelpoint(gg_ent, gg_ent.angles, GH_GUN_MUZZLE);
		v0 = E (G->gg_ent)->origin;
		G->gg_at = v0 + bi::modelpoint (G->gg_ent, E (G->gg_ent)->angles, qk::GH_GUN_MUZZLE);
	}
	// gg_moved = (gg_where != h.gh_where || gg_player != h.gh_wplayer || gg_ent != h.gh_went ||
	// (gg_where == GW_HAND && gg_hand != h.gh_whand) || (gg_where == GW_HOLSTER && gg_slot != h.gh_wslot));
	G->gg_moved = (G->gg_where != E (h)->gh_where) || (G->gg_player != E (h)->gh_wplayer) ||
	              (G->gg_ent != E (h)->gh_went) || ((G->gg_where == qk::GW_HAND) && (G->gg_hand != E (h)->gh_whand)) ||
	              ((G->gg_where == qk::GW_HOLSTER) && (G->gg_slot != E (h)->gh_wslot));
	// if(gg_where == GW_NONE)
	if (G->gg_where == qk::GW_NONE)
	{
		// return FALSE;
		return 0.0f;
	}
	// return TRUE;
	return 1.0f;
}

// vr_grapple.qc:721
void VR_Grapple_Commit (Ent h)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Grapple_Commit);
	// h.gh_where = gg_where;
	h.set (&qfields::gh_where, G->gg_where);
	// h.gh_wplayer = gg_player;
	h.set (&qfields::gh_wplayer, G->gg_player);
	// h.gh_whand = gg_hand;
	h.set (&qfields::gh_whand, G->gg_hand);
	// h.gh_wslot = gg_slot;
	h.set (&qfields::gh_wslot, G->gg_slot);
	// h.gh_went = gg_ent;
	h.set (&qfields::gh_went, G->gg_ent);
	// h.gh_lost_at = 0;
	h.set (&qfields::gh_lost_at, 0.0f);
	// };
}

// vr_grapple.qc:732
Ent getHook (Ent self, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::getHook);
	// if(VRGetWeapon(xHand) != WID_GRAPPLE)
	if (((self->weapon * (xHand != qk::cVR_OffHand)) + (self->weapon2 * (xHand == qk::cVR_OffHand))) != WID_GRAPPLE)
	{
		// return world;
		return G->world;
	}
	// return VR_Grapple_HookOf(VR_Grapple_TagOf(VRGetWeaponFlags(xHand)));
	return qc::VR_Grapple_HookOf (qc::VR_Grapple_TagOf (
	    (self->weaponflags * (xHand != qk::cVR_OffHand)) + (self->weaponflags2 * (xHand == qk::cVR_OffHand))));
}

// vr_grapple.qc:742
float getHookOut (Ent self, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::getHookOut);
	int t90;
	// return getHook(xHand) != world;
	t90 = qc::getHook (self, xHand).ofs ();
	return t90 != G->world.ofs ();
}

// vr_grapple.qc:748
float getOnHook (Ent self, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::getOnHook);
	// return getHook(xHand).gh_state == GS_BITTEN;
	return E (qc::getHook (self, xHand))->gh_state == qk::GS_BITTEN;
}

// vr_grapple.qc:755
float VR_Grapple_ButtonsBusy (float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Grapple_ButtonsBusy);
	float t0;
	// return getHookOut(xHand) || getHookOut(1 - xHand);
	t0 = qc::getHookOut (game::self (), xHand);
	if (!(t0 != 0.0f))
	{
		F (OFS_RETURN) = qc::getHookOut (game::self (), 1.0f - xHand);
	}
	return t0 || F (OFS_RETURN);
}

// vr_grapple.qc:765
void VR_Grapple_EndTrail (Ent h)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Grapple_EndTrail);
	// if(h.gh_trail_owner != world)
	if (E (h)->gh_trail_owner != G->world)
	{
		// if(VR_Grapple_Debug() >= 2)
		if (qc::VR_Grapple_Debug () >= 2.0f)
		{
			// dprint(sprintf("grapple: hook %g's rope beam (%s, id %g) ended\n", h.gh_tag, h.gh_trail_owner.classname,
			// h.gh_trail_id));
			bi::dprint (bi::sprintf (qstr::grapple_hook_g_s_rope_beam,
			                         E (h)->gh_tag,
			                         E (E (h)->gh_trail_owner)->classname.bits (),
			                         E (h)->gh_trail_id));
		}
		// ropeend(h.gh_trail_owner, h.gh_trail_id);
		bi::ropeend (E (h)->gh_trail_owner, E (h)->gh_trail_id);
	}
	// h.gh_trail_owner = world;
	h.set (&qfields::gh_trail_owner, G->world);
	// h.gh_trail_id = 0;
	h.set (&qfields::gh_trail_id, 0.0f);
	// };
}

// vr_grapple.qc:783
void GrappleTrail (Ent h, glm::vec3 hookPos, float xSlack)
{
	QCPP_VM ();
	const FnFrame frame (fnum::GrappleTrail);
	float hand, k;
	int owner;
	// entity owner = h;
	owner = h.ofs ();
	// float hand = 0;
	hand = 0.0f;
	// if(gg_where == GW_HAND)
	if (G->gg_where == qk::GW_HAND)
	{
		// owner = gg_player;
		owner = G->gg_player.ofs ();
		// hand = gg_hand;
		hand = G->gg_hand;
	}
	// if(h.gh_trail_owner != owner || h.gh_trail_id != 2 + hand)
	if (E (h)->gh_trail_owner.ofs () != owner || E (h)->gh_trail_id != (2.0f + hand))
	{
		// VR_Grapple_EndTrail(h);
		qc::VR_Grapple_EndTrail (h);
		// h.gh_trail_owner = owner;
		h.set (&qfields::gh_trail_owner, Ent (owner));
		// h.gh_trail_id = 2 + hand;
		h.set (&qfields::gh_trail_id, 2.0f + hand);
	}
	// if(gr_sim == h)
	if (G->gr_sim == h)
	{
		// ropesend(h, owner, 2 + hand); // (its corners, when they change: the client draws the slack hanging between them)
		bi::ropesend (h, Ent (owner), 2.0f + hand);
	}
	// float k = rint(min(1, max(0, xSlack)) * 125);
	k = qbi::rint (qbi::min_ (1.0f, qbi::max_ (0.0f, xSlack)) * 125.0f);
	// WriteByte(MSG_BROADCAST, SVC_TEMPENTITY);
	qc::WriteByte (to::everyoneLossy (), qk::SVC_TEMPENTITY);
	// WriteByte(MSG_BROADCAST, TE_BEAM);
	qc::WriteByte (to::everyoneLossy (), TE_BEAM);
	// WriteEntity(MSG_BROADCAST, owner);
	qc::WriteEntity (to::everyoneLossy (), Ent (owner));
	// if(k >= 1)
	if (k >= 1.0f)
	{
		// WriteByte(MSG_BROADCAST, 4 + hand + 2 * k);
		qc::WriteByte (to::everyoneLossy (), (4.0f + hand) + (2.0f * k));
		// else
		// WriteByte(MSG_BROADCAST, 2 + hand); /* disambiguator ./
	}
	else
	{
		qc::WriteByte (to::everyoneLossy (), 2.0f + hand);
		// WriteVec3(MSG_BROADCAST, gg_at);
	}
	qc::WriteVec3 (to::everyoneLossy (), G->gg_at);
	// WriteVec3(MSG_BROADCAST, hookPos);
	qc::WriteVec3 (to::everyoneLossy (), hookPos);
	// };
}

// vr_grapple.qc:825
game::Str VR_Grapple_StateName (float s)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Grapple_StateName);
	// if(s == GS_FLYING) { return "flying"; }
	if (s == qk::GS_FLYING)
	{
		return qstr::flying;
	}
	// if(s == GS_BITTEN) { return "in"; }
	if (s == qk::GS_BITTEN)
	{
		return qstr::in;
	}
	// if(s == GS_LOOSE)  { return "loose"; }
	if (s == qk::GS_LOOSE)
	{
		return qstr::loose;
	}
	// return "coming back";
	return qstr::coming_back;
}

// vr_grapple.qc:836
void VR_Grapple_SetShootable (Ent h, float xOn)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Grapple_SetShootable);
	// if(xOn)
	if (xOn != 0.0f)
	{
		// h.owner = world;
		h.set (&qfields::owner, G->world);
		// h.solid = SOLID_BBOX;
		h.set (&qfields::solid, qk::SOLID_BBOX);
		// h.takedamage = DAMAGE_YES;
		h.set (&qfields::takedamage, qk::DAMAGE_YES);
		// h.health = 1000000;
		h.set (&qfields::health, 1000000.0f);
		// h.th_pain = VR_Grapple_Shot;
		h.set (&qfields::th_pain, game::Fn (fnum::VR_Grapple_Shot));
		// setsize(h, '-2 -2 -2', '2 2 2');
		bi::setsize (h, glm::vec3 (-2.0f, -2.0f, -2.0f), glm::vec3 (2.0f, 2.0f, 2.0f));
		// setorigin(h, h.origin);
		bi::setorigin (h, E (h)->origin);
		// };
		return;
	}
	// else if(h.th_pain == VR_Grapple_Shot)
	if (E (h)->th_pain == game::Fn (fnum::VR_Grapple_Shot))
	{
		// h.takedamage = DAMAGE_NO;
		h.set (&qfields::takedamage, qk::DAMAGE_NO);
		// h.th_pain = SUB_NullPain;
		h.set (&qfields::th_pain, game::Fn (fnum::SUB_NullPain));
		// h.solid = SOLID_NOT;
		h.set (&qfields::solid, qk::SOLID_NOT);
		// setsize(h, '0 0 0', '0 0 0');
		bi::setsize (h, glm::vec3 (0.0f, 0.0f, 0.0f), glm::vec3 (0.0f, 0.0f, 0.0f));
	}
	// };
}

// vr_grapple.qc:857
void VR_Grapple_SetState (Ent h, float xState, game::Str xWhy)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Grapple_SetState);
	int t90;
	float t0;
	// VR_Grapple_SetShootable(h, FALSE);
	qc::VR_Grapple_SetShootable (h, 0.0f);
	// if(VR_Grapple_Debug())
	if (qc::VR_Grapple_Debug () != 0.0f)
	{
		// VR_Grapple_StateName(h.gh_state), VR_Grapple_StateName(xState), xWhy, time - h.gh_state_at, h.gh_len,
		t0 = qc::VR_Grapple_StateName (E (h)->gh_state).bits ();
		t90 = qc::VR_Grapple_StateName (xState).id ();
		// h.origin));
		bi::dprint (bi::sprintf (qstr::grapple_hook_g_s_s_s,
		                         E (h)->gh_tag,
		                         t0,
		                         QF (t90),
		                         xWhy,
		                         G->time - E (h)->gh_state_at,
		                         E (h)->gh_len,
		                         E (h)->origin));
	}
	// h.gh_state = xState;
	h.set (&qfields::gh_state, xState);
	// h.gh_state_at = time;
	h.set (&qfields::gh_state_at, G->time);
	// h.gh_reel = 0;
	h.set (&qfields::gh_reel, 0.0f);
	// h.gh_unreel = 0;
	h.set (&qfields::gh_unreel, 0.0f);
	// h.gh_payout = 0;
	h.set (&qfields::gh_payout, 0.0f);
	// h.gh_taut = FALSE; // (a trigger let go in flight still takes the hook off once it bites: gh_release_at kept)
	h.set (&qfields::gh_taut, 0.0f);
	// };
}

// vr_grapple.qc:876
float VR_Grapple_MustRelease (Ent self, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Grapple_MustRelease);
	// return VR_IMPL_SELECT(xHand, self.gh_rearm2, self.gh_rearm);
	return (self->gh_rearm * (xHand != qk::cVR_OffHand)) + (self->gh_rearm2 * (xHand == qk::cVR_OffHand));
}

// vr_grapple.qc:882
void VR_Grapple_Rearm (Ent self, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Grapple_Rearm);
	// if(!VRGetFireButtonPressed(xHand))
	if (!QI ((self->button0 * (xHand != qk::cVR_OffHand)) + (self->button3 * (xHand == qk::cVR_OffHand))))
	{
		// if(xHand == cVR_OffHand) self.gh_rearm2 = FALSE;
		if (xHand == qk::cVR_OffHand)
		{
			self.set (&qfields::gh_rearm2, 0.0f);
			// };
			return;
		}
		// else                     self.gh_rearm = FALSE;
		self.set (&qfields::gh_rearm, 0.0f);
	}
	// };
}

// vr_grapple.qc:893
void VR_Grapple_Home (Ent h, game::Str xWhy)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Grapple_Home);
	float t91, t92, t93;
	int t90;
	// if(VR_Grapple_Debug())
	if (qc::VR_Grapple_Debug () != 0.0f)
	{
		// dprint(sprintf("grapple: hook %g back in the gun (%s), was %s\n", h.gh_tag, xWhy, VR_Grapple_StateName(h.gh_state)));
		t90 = qc::VR_Grapple_StateName (E (h)->gh_state).id ();
		bi::dprint (bi::sprintf (qstr::grapple_hook_g_back_in_the, E (h)->gh_tag, xWhy, QF (t90)));
	}
	// if(VR_Grapple_FindGun(h))
	if (qc::VR_Grapple_FindGun (h) != 0.0f)
	{
		// if(gg_where == GW_HAND)
		if (G->gg_where == qk::GW_HAND)
		{
			// entity oldSelf = self;
			// self = gg_player;
			const SelfScope selfScope (G->gg_player);
			// VRSetEntWeaponFlags(self, gg_hand, VR_Grapple_StripTag(VRGetWeaponFlags(gg_hand)));
			t91 = qc::VR_Grapple_StripTag (
			    (E (G->self)->weaponflags * (G->gg_hand != 0.0f)) + (E (G->self)->weaponflags2 * (G->gg_hand == 0.0f)));
			qc::VRSetEntWeaponFlags (G->self, G->gg_hand, t91);
			// VRSetWeaponFrame(gg_hand, 0);
			qc::VRSetWeaponFrame (game::self (), G->gg_hand, 0.0f);
			// VRSetAttackFinished(gg_hand, time + 0.25);
			qc::VRSetAttackFinished (game::self (), G->gg_hand, G->time + 0.25f);
			// if(VRGetFireButtonPressed(gg_hand))
			if (((E (G->self)->button0 * (G->gg_hand != 0.0f)) + (E (G->self)->button3 * (G->gg_hand == 0.0f))) != 0.0f)
			{
				// if(gg_hand == cVR_OffHand) self.gh_rearm2 = TRUE;
				if (G->gg_hand == qk::cVR_OffHand)
				{
					game::self ().set (&qfields::gh_rearm2, 1.0f);
					// else                       self.gh_rearm = TRUE;
				}
				else
				{
					game::self ().set (&qfields::gh_rearm, 1.0f);
					// VR_SoundVaried(self, VRGetHandChannel(gg_hand), "weapons/tink1.wav", 0.6, ATTN_NORM);
				}
			}
			qc::VR_SoundVaried (G->self,
			                    (qk::FL_CLIENT * (G->gg_hand != 0.0f)) +
			                        (qk::QVR_HS_RIGHT_UPPER_HOLSTER * (G->gg_hand == 0.0f)),
			                    qstr::weapons_tink1_wav,
			                    0.600000024f,
			                    qk::ATTN_NORM);
			// VR_Grapple_Haptic(gg_hand, 0.08, 120, 0.6);
			qc::VR_Grapple_Haptic (game::self (), G->gg_hand, 0.0799999982f, 120.0f, 0.600000024f);
			// self = oldSelf;
			// else if(gg_where == GW_HOLSTER)
		}
		else if (G->gg_where == qk::GW_HOLSTER)
		{
			// VR_Grapple_SetHolsterFlags(gg_player, gg_slot, VR_Grapple_StripTag(VR_Grapple_HolsterFlags(gg_player, gg_slot)));
			t92 = qc::VR_Grapple_StripTag (qc::VR_Grapple_HolsterFlags (G->gg_player, G->gg_slot));
			qc::VR_Grapple_SetHolsterFlags (G->gg_player, G->gg_slot, t92);
			// else
			// gg_ent.weaponflags = VR_Grapple_StripTag(gg_ent.weaponflags);
		}
		else
		{
			t93 = qc::VR_Grapple_StripTag (E (G->gg_ent)->weaponflags);
			G->gg_ent.set (&qfields::weaponflags, t93);
			// gg_ent.frame = 0;
			G->gg_ent.set (&qfields::frame, 0.0f);
			// VR_SoundVaried(gg_ent, CHAN_AUTO, "weapons/tink1.wav", 0.6, ATTN_NORM);
			qc::VR_SoundVaried (G->gg_ent, qk::CHAN_AUTO, qstr::weapons_tink1_wav, 0.600000024f, qk::ATTN_NORM);
			// VR_Carry_Forget(h);
		}
	}
	qc::VR_Carry_Forget (h);
	// VR_Grapple_EndTrail(h);
	qc::VR_Grapple_EndTrail (h);
	// h.gh_tag = 0;
	h.set (&qfields::gh_tag, 0.0f);
	// remove(h);
	bi::remove (h);
	// };
}

// vr_grapple.qc:937
void VR_Grapple_Loosen (Ent h, game::Str xWhy)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Grapple_Loosen);
	float slack, t0;
	glm::vec3 vel;
	// vector vel = h.velocity * 0.25;
	vel = E (h)->velocity * 0.25f;
	// if(h.gh_state == GS_BITTEN)
	if (E (h)->gh_state == qk::GS_BITTEN)
	{
		// vel = '0 0 0';
		vel = glm::vec3 (0.0f, 0.0f, 0.0f);
		// if(h.enemy != world && h.enemy.model != string_null)
		if ((E (h)->enemy != G->world) && QCPP_SNE (E (E (h)->enemy)->model, G->string_null))
		{
			// vel = h.enemy.velocity;
			vel = E (E (h)->enemy)->velocity;
		}
		// VR_Grapple_SetState(h, GS_LOOSE, xWhy);
	}
	qc::VR_Grapple_SetState (h, qk::GS_LOOSE, xWhy);
	// h.enemy = h;
	h.set (&qfields::enemy, h);
	// h.gh_kind = GH_PROP;
	h.set (&qfields::gh_kind, qk::GH_PROP);
	// h.gh_ofs = '1 0 0' * GH_HOOK_TAIL * VR_Grapple_HookScale(h); // (the rope pulls it by its tail: it trails prongs last)
	h.set (&qfields::gh_ofs, glm::vec3 (-5.5f, -0.0f, -0.0f) * qc::VR_Grapple_HookScale (h));
	// h.gh_class = 0;
	h.set (&qfields::gh_class, 0.0f);
	// h.gh_mass = GH_HOOK_MASS;
	h.set (&qfields::gh_mass, qk::GH_HOOK_MASS);
	// h.gh_speed = cvar_hget(cvarh_vr_grapple_prop_speed);
	h.set (&qfields::gh_speed, qbi::cvar_hget (G->cvarh_vr_grapple_prop_speed));
	// h.movetype = MOVETYPE_TOSS;
	h.set (&qfields::movetype, qk::MOVETYPE_TOSS);
	// h.solid = SOLID_NOT_BUT_TOUCHABLE;
	h.set (&qfields::solid, qk::SOLID_NOT_BUT_TOUCHABLE);
	// h.touch = SUB_Null;
	h.set (&qfields::touch, game::Fn (fnum::SUB_Null));
	// h.think = SUB_Null;
	h.set (&qfields::think, game::Fn (fnum::SUB_Null));
	// h.nextthink = 0;
	h.set (&qfields::nextthink, 0.0f);
	// h.handtouch = SUB_Null; // nothing to take: carried only (VR_Carry_Setup keeps it as carry_use)
	h.set (&qfields::handtouch, game::Fn (fnum::SUB_Null));
	// VR_Carry_Setup(h);      // a rigid body (Box3D) a hand can carry
	qc::VR_Carry_Setup (h);
	// h.vr_spin = '0 0 0';
	h.set (&qfields::vr_spin, glm::vec3 (0.0f, 0.0f, 0.0f));
	// h.frame = 1;
	h.set (&qfields::frame, 1.0f);
	// setsize(h, '-1 -1 -1' * GH_HOOK_HALF, '1 1 1' * GH_HOOK_HALF);
	bi::setsize (h, glm::vec3 (-3.0f, -3.0f, -3.0f), glm::vec3 (3.0f, 3.0f, 3.0f));
	// setorigin(h, h.origin);
	bi::setorigin (h, E (h)->origin);
	// h.velocity = vel;
	h.set (&qfields::velocity, vel);
	// h.avelocity = '0 0 0';
	h.set (&qfields::avelocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	// h.flags = h.flags - (h.flags & FL_ONGROUND);
	h.set (&qfields::flags, E (h)->flags - (float)((int)E (h)->flags & (int)qk::FL_ONGROUND));
	// if(VR_Grapple_FindGun(h))
	if (qc::VR_Grapple_FindGun (h) != 0.0f)
	{
		// float slack = max(0, cvar_hget(cvarh_vr_grapple_loose_slack));
		slack = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_grapple_loose_slack));
		// h.gh_len = min(VR_Grapple_MaxLen(), max(h.gh_len, vlen(VR_Grapple_HookPoint(h) - gg_at)) + slack);
		t0 = qc::VR_Grapple_MaxLen ();
		QSETV (OFS_RETURN, qc::VR_Grapple_HookPoint (h));
		h.set (&qfields::gh_len, qbi::min_ (t0, qbi::max_ (E (h)->gh_len, qbi::vlen (QV (OFS_RETURN) - G->gg_at)) + slack));
	}
	// };
}

// vr_grapple.qc:978
void VR_Grapple_Retract (Ent h, game::Str xWhy)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Grapple_Retract);
	float t0;
	// if(h.gh_state == GS_RETRACT)
	if (E (h)->gh_state == qk::GS_RETRACT)
	{
		// return;
		return;
	}
	// VR_Carry_Forget(h);
	qc::VR_Carry_Forget (h);
	// h.gh_retract_rope = (cvar_hget(cvarh_vr_grapple_rope_sim) &&
	// (h.gh_state == GS_BITTEN || h.gh_state == GS_LOOSE));
	t0 = qbi::cvar_hget (G->cvarh_vr_grapple_rope_sim) &&
	     (E (h)->gh_state == qk::GS_BITTEN || E (h)->gh_state == qk::GS_LOOSE);
	h.set (&qfields::gh_retract_rope, t0);
	// VR_Grapple_SetState(h, GS_RETRACT, xWhy);
	qc::VR_Grapple_SetState (h, qk::GS_RETRACT, xWhy);
	// h.gh_retract_at = time;
	h.set (&qfields::gh_retract_at, G->time);
	// h.gh_retract_from = 0; // (VR_Grapple_ServiceRetract: how far it was, then)
	h.set (&qfields::gh_retract_from, 0.0f);
	// h.gh_retract_span = 0;
	h.set (&qfields::gh_retract_span, 0.0f);
	// h.enemy = world;
	h.set (&qfields::enemy, G->world);
	// h.movetype = MOVETYPE_NONE;
	h.set (&qfields::movetype, qk::MOVETYPE_NONE);
	// h.solid = SOLID_NOT;
	h.set (&qfields::solid, qk::SOLID_NOT);
	// h.vr_rigid = 0;
	h.set (&qfields::vr_rigid, 0.0f);
	// h.touch = SUB_Null;
	h.set (&qfields::touch, game::Fn (fnum::SUB_Null));
	// h.handtouch = SUB_Null;
	h.set (&qfields::handtouch, game::Fn (fnum::SUB_Null));
	// h.vr_wpntouch = SUB_Null;
	h.set (&qfields::vr_wpntouch, game::Fn (fnum::SUB_Null));
	// h.think = SUB_Null;
	h.set (&qfields::think, game::Fn (fnum::SUB_Null));
	// h.nextthink = 0;
	h.set (&qfields::nextthink, 0.0f);
	// h.velocity = '0 0 0';
	h.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	// h.avelocity = '0 0 0';
	h.set (&qfields::avelocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	// h.frame = 1;
	h.set (&qfields::frame, 1.0f);
	// sound(h, CHAN_WEAPON, "weapons/chain1.wav", 0.7, ATTN_NORM);
	qc::sound (h, qk::CHAN_WEAPON, qstr::weapons_chain1_wav, 0.699999988f, qk::ATTN_NORM);
	// };
}

// vr_grapple.qc:1011
void VR_Grapple_Free (Ent h, game::Str xWhy, float xTrigger)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Grapple_Free);
	float back;
	// float back = FALSE;
	back = 0.0f;
	// if(!VR_Grapple_RopeMode())
	if (!QI (qc::VR_Grapple_RopeMode ()))
	{
		// back = TRUE;
		back = 1.0f;
		// else if(VR_Grapple_FindGun(h) && gg_player != world && !VRHandsTracked(gg_player))
	}
	else
	{
		if (qc::VR_Grapple_FindGun (h) && (G->gg_player != G->world) &&
		    !(!(!(float)((int)E (G->gg_player)->vrbits0 & (int)qk::QVR_VRBITS0_HANDSTRACKED))))
		{
			// back = TRUE;
			back = 1.0f;
			// else if(xTrigger && cvar_hget(cvarh_vr_grapple_trigger_release) == 1)
		}
		else
		{
			if (xTrigger && (qbi::cvar_hget (G->cvarh_vr_grapple_trigger_release) == 1.0f))
			{
				// back = TRUE;
				back = 1.0f;
			}
			// if(back)
		}
	}
	if (back != 0.0f)
	{
		// VR_Grapple_Retract(h, xWhy);
		qc::VR_Grapple_Retract (h, xWhy);
		// };
		return;
	}
	// VR_Grapple_Loosen(h, xWhy);
	qc::VR_Grapple_Loosen (h, xWhy);
	// };
}

// vr_grapple.qc:1038
void VR_Grapple_QuickRelease (Ent self, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Grapple_QuickRelease);
	int h;
	// entity h = getHook(xHand);
	h = qc::getHook (self, xHand).ofs ();
	// VR_Grapple_Haptic(xHand, 0.05, 160, 0.5);
	qc::VR_Grapple_Haptic (self, xHand, 0.0500000007f, 160.0f, 0.5f);
	// if(h == world)
	if (h == G->world.ofs ())
	{
		// VR_SoundVaried(self, VRGetHandChannel(xHand), "weapons/tink1.wav", 0.3, ATTN_NORM); // (nothing out: a click)
		qc::VR_SoundVaried (self,
		                    (qk::CHAN_HAND * (xHand != qk::cVR_OffHand)) + (qk::CHAN_HAND2 * (xHand == qk::cVR_OffHand)),
		                    qstr::weapons_tink1_wav,
		                    0.300000012f,
		                    qk::ATTN_NORM);
		// if(VR_Grapple_Debug())
		if (qc::VR_Grapple_Debug () != 0.0f)
		{
			// dprint(sprintf("grapple: hand %g reel-in button: no hook out\n", xHand));
			bi::dprint (bi::sprintf (qstr::grapple_hand_g_reel_in_button, xHand));
		}
		// return;
		return;
	}
	// VR_Grapple_Retract(h, "the quick release");
	qc::VR_Grapple_Retract (Ent (h), qstr::the_quick_release);
	// };
}

// vr_grapple.qc:1056
void VR_Grapple_Detach (float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Grapple_Detach);
	int t90;
	int h, ternary;
	// entity h = getHook(xHand);
	h = qc::getHook (game::self (), xHand).ofs ();
	// VR_Grapple_Haptic(xHand, 0.05, 160, 0.5);
	qc::VR_Grapple_Haptic (game::self (), xHand, 0.0500000007f, 160.0f, 0.5f);
	// if(h == world || (h.gh_state != GS_BITTEN && h.gh_state != GS_FLYING))
	if (h == G->world.ofs () || (E (h)->gh_state != qk::GS_BITTEN && E (h)->gh_state != qk::GS_FLYING))
	{
		// VR_SoundVaried(self, VRGetHandChannel(xHand), "weapons/tink1.wav", 0.3, ATTN_NORM); // (nothing in: a click)
		qc::VR_SoundVaried (G->self,
		                    (qk::CHAN_HAND * (xHand != qk::cVR_OffHand)) + (qk::CHAN_HAND2 * (xHand == qk::cVR_OffHand)),
		                    qstr::weapons_tink1_wav,
		                    0.300000012f,
		                    qk::ATTN_NORM);
		// if(VR_Grapple_Debug())
		if (qc::VR_Grapple_Debug () != 0.0f)
		{
			// dprint(sprintf("grapple: hand %g detach button: %s\n", xHand, h == world ? "no hook out" :
			if (h == G->world.ofs ())
			{
				ternary = qstr::no_hook_out.id ();
				// sprintf("hook %s", VR_Grapple_StateName(h.gh_state))));
			}
			else
			{
				t90 = qc::VR_Grapple_StateName (E (h)->gh_state).id ();
				ternary = bi::sprintf (qstr::hook_s, QF (t90)).id ();
			}
			bi::dprint (bi::sprintf (qstr::grapple_hand_g_detach_button_s, xHand, ternary));
		}
		// return;
		return;
	}
	// VR_Grapple_Loosen(h, "the detach button");
	qc::VR_Grapple_Loosen (Ent (h), qstr::the_detach_button);
	// };
}

// vr_grapple.qc:1074
void VR_Grapple_Shot (Ent xAttacker, float)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Grapple_Shot);
	const Ent self = game::self ();
	// if(self.gh_state == GS_BITTEN)
	if (self->gh_state == qk::GS_BITTEN)
	{
		// VR_SoundVaried(self, CHAN_AUTO, "weapons/tink1.wav", 0.8, ATTN_NORM);
		qc::VR_SoundVaried (G->self, qk::CHAN_AUTO, qstr::weapons_tink1_wav, 0.800000012f, qk::ATTN_NORM);
		// VR_Grapple_Loosen(self, sprintf("shot off by %s", xAttacker.classname));
		bi::sprintf (qstr::shot_off_by_s, E (xAttacker)->classname.bits ());
		qc::VR_Grapple_Loosen (G->self, game::Str (QI (F (OFS_RETURN))));
	}
	// };
}

// vr_grapple.qc:1088
void VR_Grapple_FlightOver ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Grapple_FlightOver);
	const Ent self = game::self ();
	// if(self.gh_state == GS_FLYING)
	if (self->gh_state == qk::GS_FLYING)
	{
		// VR_Grapple_Free(self, "missed", FALSE);
		qc::VR_Grapple_Free (G->self, qstr::missed, 0.0f);
	}
	// };
}

// vr_grapple.qc:1098
void VR_Grapple_Bite (Ent h, Ent t, glm::vec3 xAt)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Grapple_Bite);
	float t91;
	float movable, light, xHand;
	int what, oldSelf, kind, t0;
	glm::vec3 flight, o, v0;
	// vector flight = normalize(h.velocity);
	flight = qbi::normalize (E (h)->velocity);
	// VR_Grapple_SetState(h, GS_BITTEN, "bit");
	qc::VR_Grapple_SetState (h, qk::GS_BITTEN, qstr::bit);
	// h.think = SUB_Null;
	h.set (&qfields::think, game::Fn (fnum::SUB_Null));
	// h.nextthink = 0;
	h.set (&qfields::nextthink, 0.0f);
	// h.velocity = '0 0 0';
	h.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	// h.avelocity = '0 0 0';
	h.set (&qfields::avelocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	// h.movetype = MOVETYPE_NONE;
	h.set (&qfields::movetype, qk::MOVETYPE_NONE);
	// h.solid = SOLID_NOT;
	h.set (&qfields::solid, qk::SOLID_NOT);
	// h.touch = SUB_Null;
	h.set (&qfields::touch, game::Fn (fnum::SUB_Null));
	// h.frame = 2; // anchored
	h.set (&qfields::frame, 2.0f);
	// h.enemy = t;
	h.set (&qfields::enemy, t);
	// h.gh_class = 0;
	h.set (&qfields::gh_class, 0.0f);
	// h.gh_mass = 0;
	h.set (&qfields::gh_mass, 0.0f);
	// h.gh_speed = cvar_hget(cvarh_vr_grapple_reel_speed);
	h.set (&qfields::gh_speed, qbi::cvar_hget (G->cvarh_vr_grapple_reel_speed));
	// h.gh_reel = 0;
	h.set (&qfields::gh_reel, 0.0f);
	// h.gh_taut = FALSE;
	h.set (&qfields::gh_taut, 0.0f);
	// h.gh_turned = FALSE;
	h.set (&qfields::gh_turned, 0.0f);
	// h.gh_stamina_mult = 1;
	h.set (&qfields::gh_stamina_mult, 1.0f);
	// setorigin(h, xAt);
	bi::setorigin (h, xAt);
	// string what = "the world";
	what = qstr::the_world.id ();
	// if(t != world && (t.flags & FL_MONSTER))
	if ((t != G->world) && (float)((int)E (t)->flags & (int)qk::FL_MONSTER))
	{
		// h.gh_mass = VR_Grapple_MonsterMass(t);
		h.set (&qfields::gh_mass, qc::VR_Grapple_MonsterMass (t));
		// what = t.classname;
		what = E (t)->classname.id ();
		// if(h.gh_mass >= cvar_hget(cvarh_vr_grapple_huge_mass))
		if (E (h)->gh_mass >= qbi::cvar_hget (G->cvarh_vr_grapple_huge_mass))
		{
			// h.gh_class = GH_HUGE;
			h.set (&qfields::gh_class, qk::GH_HUGE);
			// else if(h.gh_mass <= cvar_hget(cvarh_vr_grapple_small_mass))
		}
		else
		{
			if (E (h)->gh_mass <= qbi::cvar_hget (G->cvarh_vr_grapple_small_mass))
			{
				// h.gh_class = GH_SMALL;
				h.set (&qfields::gh_class, qk::GH_SMALL);
				// else
				// h.gh_class = GH_MEDIUM;
			}
			else
			{
				h.set (&qfields::gh_class, qk::GH_MEDIUM);
				// float movable = t.movetype == MOVETYPE_STEP || t.movetype == MOVETYPE_WALK || t.movetype == MOVETYPE_TOSS ||
			}
		}
		// t.movetype == MOVETYPE_BOUNCE || t.movetype == MOVETYPE_FLY;
		movable = (E (t)->movetype == qk::MOVETYPE_STEP) || (E (t)->movetype == qk::MOVETYPE_WALK) ||
		          (E (t)->movetype == qk::MOVETYPE_TOSS) || (E (t)->movetype == qk::MOVETYPE_BOUNCE) ||
		          (E (t)->movetype == qk::MOVETYPE_FLY);
		// if(h.gh_class == GH_HUGE || !movable)
		if ((E (h)->gh_class == qk::GH_HUGE) || (!movable))
		{
			// h.gh_kind = GH_ANCHOR;
			h.set (&qfields::gh_kind, qk::GH_ANCHOR);
			// else
			// h.gh_kind = GH_MONSTER;
		}
		else
		{
			h.set (&qfields::gh_kind, qk::GH_MONSTER);
			// highlight("grapplepull", 0, t, "", 0); // (the highlight log: vr_highlights.qc)
			bi::highlight (qstr::grapplepull, 0.0f, t, qstr::empty, 0.0f);
			// if(h.gh_class == GH_SMALL)
			if (E (h)->gh_class == qk::GH_SMALL)
			{
				// h.gh_speed = cvar_hget(cvarh_vr_grapple_small_speed);
				h.set (&qfields::gh_speed, qbi::cvar_hget (G->cvarh_vr_grapple_small_speed));
				// else
				// h.gh_speed = cvar_hget(cvarh_vr_grapple_medium_speed);
			}
			else
			{
				h.set (&qfields::gh_speed, qbi::cvar_hget (G->cvarh_vr_grapple_medium_speed));
				// else if(VR_Grapple_IsProp(t) || (t.vr_rigid && t.solid == SOLID_BBOX))
			}
		}
	}
	else
	{
		if (qc::VR_Grapple_IsProp (t) || (E (t)->vr_rigid && (E (t)->solid == qk::SOLID_BBOX)))
		{
			// h.gh_mass = max(0.05, propvalue(t, "mass"));
			bi::propvalue (t, qstr::mass);
			h.set (&qfields::gh_mass, qbi::max_ (0.0500000007f, F (OFS_RETURN)));
			// what = t.classname;
			what = E (t)->classname.id ();
			// if(what == string_null)
			if (QCPP_SEQ (what, G->string_null))
			{
				// what = t.model; // (ammo and health boxes have none)
				what = E (t)->model.id ();
			}
			// if(h.gh_mass >= cvar_hget(cvarh_vr_grapple_prop_anchor))
			if (E (h)->gh_mass >= qbi::cvar_hget (G->cvarh_vr_grapple_prop_anchor))
			{
				// h.gh_kind = GH_ANCHOR;
				h.set (&qfields::gh_kind, qk::GH_ANCHOR);
				// h.gh_turned = TRUE; // (it stays on its surface as it turns)
				h.set (&qfields::gh_turned, 1.0f);
				// else
				// h.gh_kind = GH_PROP;
			}
			else
			{
				h.set (&qfields::gh_kind, qk::GH_PROP);
				// float light = max(0.01, cvar_hget(cvarh_vr_grapple_prop_light));
				light = qbi::max_ (0.00999999978f, qbi::cvar_hget (G->cvarh_vr_grapple_prop_light));
				// h.gh_speed = cvar_hget(cvarh_vr_grapple_prop_speed) * min(1, light / h.gh_mass);
				F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_grapple_prop_speed);
				F (OFS_PARM0) = 1.0f;
				F (OFS_PARM1) = light / E (h)->gh_mass;
				t0 = QI (F (OFS_RETURN));
				QCPP_BUILTIN (157278, 2, 57); // min
				h.set (&qfields::gh_speed, QF (t0) * F (OFS_RETURN));
				// if(VR_Grapple_IsPlainPickup(t))
				if (qc::VR_Grapple_IsPlainPickup (t) != 0.0f)
				{
					// t.movetype = MOVETYPE_FLY;
					t.set (&qfields::movetype, qk::MOVETYPE_FLY);
					// t.velocity = '0 0 0';
					t.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
					// t.flags = t.flags - (t.flags & FL_ONGROUND);
					t.set (&qfields::flags, E (t)->flags - (float)((int)E (t)->flags & (int)qk::FL_ONGROUND));
					// else if(t.movetype == MOVETYPE_NONE)
				}
				else if (E (t)->movetype == qk::MOVETYPE_NONE)
				{
					// VR_Carry_Loose(t);
					qc::VR_Carry_Loose (t);
					// t.velocity = t.velocity + flight * 60;
					t.set (&qfields::velocity, E (t)->velocity + (flight * 60.0f));
				}
				// else
				// h.gh_kind = GH_ANCHOR;
			}
		}
		else
		{
			h.set (&qfields::gh_kind, qk::GH_ANCHOR);
			// if(t != world)
			if (t != G->world)
			{
				// what = t.classname;
				what = E (t)->classname.id ();
			}
			// h.gh_ofs = VR_Grapple_Local(h, t, xAt);
		}
	}
	h.set (&qfields::gh_ofs, qc::VR_Grapple_Local (h, t, xAt));
	// if(cvar_hget(cvarh_vr_grapple_shootable) && (t == world || t.solid == SOLID_BSP))
	if (qbi::cvar_hget (G->cvarh_vr_grapple_shootable) && (t == G->world || E (t)->solid == qk::SOLID_BSP))
	{
		// VR_Grapple_SetShootable(h, TRUE);
		qc::VR_Grapple_SetShootable (h, 1.0f);
	}
	// VR_Grapple_FindGun(h);
	qc::VR_Grapple_FindGun (h);
	// h.gh_len = min(VR_Grapple_MaxLen(), vlen(VR_Grapple_HookPoint(h) - VR_Grapple_RopeEnd(h)));
	t0 = QI (qc::VR_Grapple_MaxLen ());
	v0 = qc::VR_Grapple_HookPoint (h);
	t91 = qbi::vlen (v0 - qc::VR_Grapple_RopeEnd (h));
	h.set (&qfields::gh_len, qbi::min_ (QF (t0), t91));
	// float xHand = -1;
	xHand = -1.0f;
	// entity oldSelf = self;
	oldSelf = G->self.ofs ();
	// if(gg_where == GW_HAND)
	if (G->gg_where == qk::GW_HAND)
	{
		// xHand = gg_hand;
		xHand = G->gg_hand;
		// self = gg_player;
		G->self = G->gg_player;
	}
	// VR_Grapple_Haptic(xHand, 0.1, 120, 0.8);
	qc::VR_Grapple_Haptic (game::self (), xHand, 0.100000001f, 120.0f, 0.800000012f);
	// if(VR_Grapple_Debug())
	if (qc::VR_Grapple_Debug () != 0.0f)
	{
		// string kind = "stays: the reel pulls you";
		kind = qstr::stays_the_reel_pulls_you.id ();
		// if(h.gh_kind == GH_PROP)
		if (E (h)->gh_kind == qk::GH_PROP)
		{
			// kind = sprintf("comes to the gun at %.0f u/s", h.gh_speed);
			kind = bi::sprintf (qstr::comes_to_the_gun_at_0f, E (h)->gh_speed).id ();
			// else if(h.gh_kind == GH_MONSTER)
		}
		else if (E (h)->gh_kind == qk::GH_MONSTER)
		{
			// kind = sprintf("%s, comes to you at %.0f u/s", h.gh_class == GH_SMALL ? "small" : "medium", h.gh_speed);
			kind = bi::sprintf (qstr::s_comes_to_you_at_0f,
			                    E (h)->gh_class == qk::GH_SMALL ? qstr::small_.id () : qstr::medium.id (),
			                    E (h)->gh_speed)
			           .id ();
			// else if(h.gh_class == GH_HUGE)
		}
		else if (E (h)->gh_class == qk::GH_HUGE)
		{
			// kind = "huge: the reel pulls you";
			kind = qstr::huge_the_reel_pulls_you.id ();
		}
		// dprint(sprintf("grapple: hook %g (hand %g) bit %s (%.1f kg) at %v, ", h.gh_tag, xHand, what, h.gh_mass, xAt));
		bi::dprint (bi::sprintf (qstr::grapple_hook_g_hand_g_bit, E (h)->gh_tag, xHand, what, E (h)->gh_mass, xAt));
		// dprint(sprintf("the gun at %v: %s; rope %.0f\n", gg_at, kind, h.gh_len));
		bi::dprint (bi::sprintf (qstr::the_gun_at_v_s_rope, G->gg_at, kind, E (h)->gh_len));
		// if(VR_Grapple_Debug() >= 2 && t != world && t.solid != SOLID_BSP && !(t.flags & FL_MONSTER))
		if ((qc::VR_Grapple_Debug () >= 2.0f) && (t != G->world) && (E (t)->solid != qk::SOLID_BSP) &&
		    !(float)((int)E (t)->flags & (int)qk::FL_MONSTER))
		{
			// vector o = modelpoint(t, t.angles, '0 0 0');
			o = bi::modelpoint (t, E (t)->angles, glm::vec3 (0.0f, 0.0f, 0.0f));
			// dprint(sprintf("grapple: bitten box: origin %v\n", t.origin + o));
			bi::dprint (bi::sprintf (qstr::grapple_bitten_box_origin_v_nl, E (t)->origin + o));
			// dprint(sprintf("grapple: bitten box: x %v\n", modelpoint(t, t.angles, '1 0 0') - o));
			bi::dprint (bi::sprintf (qstr::grapple_bitten_box_x_v_nl,
			                         bi::modelpoint (t, E (t)->angles, glm::vec3 (1.0f, 0.0f, 0.0f)) - o));
			// dprint(sprintf("grapple: bitten box: y %v\n", modelpoint(t, t.angles, '0 1 0') - o));
			bi::dprint (bi::sprintf (qstr::grapple_bitten_box_y_v_nl,
			                         bi::modelpoint (t, E (t)->angles, glm::vec3 (0.0f, 1.0f, 0.0f)) - o));
			// dprint(sprintf("grapple: bitten box: z %v\n", modelpoint(t, t.angles, '0 0 1') - o));
			bi::dprint (bi::sprintf (qstr::grapple_bitten_box_z_v_nl,
			                         bi::modelpoint (t, E (t)->angles, glm::vec3 (0.0f, 0.0f, 1.0f)) - o));
		}
		// self = oldSelf;
	}
	G->self = Ent (oldSelf);
	// };
}

// vr_grapple.qc:1249
void GrappleAnchor ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::GrappleAnchor);
	int holder;
	// if(self.gh_state != GS_FLYING)
	if (E (G->self)->gh_state != qk::GS_FLYING)
	{
		// return;
		return;
	}
	// if(other == self.owner || other.classname == "hook") // don't hook the guy that fired it (nor another hook)
	if ((G->other == E (G->self)->owner) || QCPP_SEQ (E (G->other)->classname, qstr::hook))
	{
		// return;
		return;
	}
	// VR_Grapple_FindGun(self);
	qc::VR_Grapple_FindGun (G->self);
	// if(other == gg_player && gg_player != world) // nor who holds its gun now
	if ((G->other == G->gg_player) && (G->gg_player != G->world))
	{
		// return;
		return;
	}
	// entity holder = self;
	holder = G->self.ofs ();
	// if(gg_player != world)
	if (G->gg_player != G->world)
	{
		// holder = gg_player;
		holder = G->gg_player.ofs ();
	}
	// if(pointcontents(self.origin) == CONTENT_SKY)
	if (bi::pointcontents (E (G->self)->origin) == qk::CONTENT_SKY)
	{
		// setorigin(self, self.origin - normalize(self.velocity) * 8);
		bi::setorigin (G->self, E (G->self)->origin - (qbi::normalize (E (G->self)->velocity) * 8.0f));
		// VR_Grapple_Free(self, "the sky", FALSE);
		qc::VR_Grapple_Free (G->self, qstr::the_sky, 0.0f);
		// return;
		return;
	}
	// if(other.classname == "player")
	if (QCPP_SEQ (E (G->other)->classname, qstr::player))
	{
		// if(other.steam == self.owner.steam)
		if (E (G->other)->steam == E (E (G->self)->owner)->steam)
		{
			// VR_Grapple_Free(self, "glanced off a teammate", FALSE); // PGM - fix drift after teammate hit  01/20/97
			qc::VR_Grapple_Free (G->self, qstr::glanced_off_a_teammate, 0.0f);
			// return;
			return;
		}
		// VR_SoundVaried(self, CHAN_WEAPON, "vr/blade_flesh_in.wav", 1, ATTN_NORM);
		qc::VR_SoundVaried (G->self, qk::CHAN_WEAPON, qstr::vr_blade_flesh_in_wav, 1.0f, qk::ATTN_NORM);
		// if(T_Damage(other, self, self.owner, 10))
		if (qc::T_Damage (G->other, G->self, Ent (QI (E (G->self)->owner.bits ())), 10.0f) != 0.0f)
		{
			// VR_QuadSound(self.owner, "the hook bit");
			qc::VR_QuadSound (Ent (QI (E (G->self)->owner.bits ())), qstr::the_hook_bit);
		}
		// } else {
		// VR_SoundVaried(self, CHAN_WEAPON, "player/axhit2.wav", 1, ATTN_NORM);
	}
	else
	{
		qc::VR_SoundVaried (G->self, qk::CHAN_WEAPON, qstr::player_axhit2_wav, 1.0f, qk::ATTN_NORM);
		// if(other.takedamage)
		if (E (G->other)->takedamage != 0.0f)
		{
			// T_Damage(other, self, self.owner, 1);
			qc::T_Damage (G->other, G->self, Ent (QI (E (G->self)->owner.bits ())), 1.0f);
		}
		// VR_SoundVaried(holder, CHAN_WEAPON, "weapons/tink1.wav", 1, ATTN_NORM);
	}
	qc::VR_SoundVaried (Ent (holder), qk::CHAN_WEAPON, qstr::weapons_tink1_wav, 1.0f, qk::ATTN_NORM);
	// particle2(self.origin, '0 0 0', QVR_PARTICLE_PRESET_BULLETPUFF, 48);
	bi::particle2 (E (G->self)->origin, glm::vec3 (0.0f, 0.0f, 0.0f), 0.0f, 48.0f);
	// if(other != world && other.health <= 0 && (other.flags & FL_MONSTER))
	if ((G->other != G->world) && (E (G->other)->health <= 0.0f) && (float)((int)E (G->other)->flags & (int)qk::FL_MONSTER))
	{
		// VR_Grapple_Free(self, "what it hit is dead", FALSE);
		qc::VR_Grapple_Free (G->self, qstr::what_it_hit_is_dead, 0.0f);
		// return;
		return;
	}
	// VR_Grapple_Bite(self, other, self.origin);
	qc::VR_Grapple_Bite (G->self, G->other, E (G->self)->origin);
	// };
}

// vr_grapple.qc:1319
float VR_Grapple_FlightProps (Ent h)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Grapple_FlightProps);
	float t90;
	float len, before, bestT, m, t, exact, t0;
	int best, e, ternary, ternary_77514, ternary_77515, ternary_77516;
	glm::vec3 a, b, at;
	// vector a = h.origin;
	a = E (h)->origin;
	// vector b = a + h.velocity * frametime;
	b = a + (E (h)->velocity * G->frametime);
	// float len = vlen(b - a);
	len = qbi::vlen (b - a);
	// if(len < 0.1)
	if (len < 0.100000001f)
	{
		// return FALSE;
		return 0.0f;
	}
	// traceline(a, b, FALSE, h);
	bi::traceline (a, b, 0.0f, h);
	// float before = trace_fraction;
	before = G->trace_fraction;
	// entity best = world;
	best = G->world.ofs ();
	// float bestT = before;
	bestT = before;
	// entity e = findradius((a + b) * 0.5, len * 0.5 + 64);
	RadiusList inRange ((a + b) * 0.5f, (len * 0.5f) + 64.0f);
	e = inRange.next ();
	// while(e)
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		// if(e != h && e != gg_ent && e != gg_player && VR_Grapple_IsProp(e))
		t0 = (e != h.ofs ()) && (e != G->gg_ent.ofs ()) && (e != G->gg_player.ofs ());
		if (QI (t0))
		{
			t90 = qc::VR_Grapple_IsProp (Ent (e));
		}
		if (t0 && t90)
		{
			// float m = -3;
			m = -3.0f;
			// float t = -1;
			t = -1.0f;
			// if(e.classname == "thrown_weapon" || e.vr_rigid)
			if (QCPP_SEQ (E (e)->classname, qstr::thrown_weapon) || E (e)->vr_rigid)
			{
				// m = hitmodel_any(e, a, b, 0.5);
				m = bi::hitmodel_any (Ent (e), a, b, 0.5f);
				// if(VR_Grapple_Debug() >= 2 && m != -1)
				if ((qc::VR_Grapple_Debug () >= 2.0f) && (m != -1.0f))
				{
					// e.classname != string_null ? e.classname : e.model, e.origin, e.angles,
					// m == -2 ? "none (its box)" : sprintf("hit at %.2f", m)));
					ternary = QI (QCPP_SNE (E (e)->classname, G->string_null)) ? E (e)->classname.id () : E (e)->model.id ();
					ternary_77514 = m == -2.0f ? qstr::none_its_box.id () : bi::sprintf (qstr::hit_at_2f, m).id ();
					bi::dprint (
					    bi::sprintf (qstr::grapple_flight_past_s_at_v, ternary, E (e)->origin, E (e)->angles, ternary_77514));
				}
				// t = m;
				t = m;
			}
			// if(m == -2 || m == -3)
			if ((m == -2.0f) || (m == -3.0f))
			{
				// t = VR_SegmentBox(a, b, e.absmin - '0.5 0.5 0.5', e.absmax + '0.5 0.5 0.5');
				t = qc::VR_SegmentBox (a,
				                       b,
				                       E (e)->absmin - glm::vec3 (0.5f, 0.5f, 0.5f),
				                       E (e)->absmax + glm::vec3 (0.5f, 0.5f, 0.5f));
				// if(t >= 0 && t < bestT && m == -3)
				if ((t >= 0.0f) && (t < bestT) && (m == -3.0f))
				{
					// m = hitmodel_any(e, a, b, 0.5);
					m = bi::hitmodel_any (Ent (e), a, b, 0.5f);
					// if(VR_Grapple_Debug() >= 2)
					if (qc::VR_Grapple_Debug () >= 2.0f)
					{
						// e.classname != string_null ? e.classname : e.model, e.absmin, e.absmax, e.model, t,
						// m == -2 ? "none (the box)" : m == -1 ? "missed" : sprintf("hit at %.2f", m)));
						ternary_77515 = QI (QCPP_SNE (E (e)->classname, G->string_null))
						                    ? E (e)->classname.id ()
						                    : E (e)->model.id ();
						ternary_77516 = m == -2.0f
						                    ? qstr::none_the_box.id ()
						                    : (m == -1.0f ? qstr::missed.id () : bi::sprintf (qstr::hit_at_2f, m).id ());
						bi::dprint (bi::sprintf (qstr::grapple_flight_through_s_s_box,
						                         ternary_77515,
						                         E (e)->absmin,
						                         E (e)->absmax,
						                         E (e)->model.bits (),
						                         t,
						                         ternary_77516));
					}
					// if(m != -2)
					if (m != -2.0f)
					{
						// t = m;
						t = m;
					}
					// if(t >= 0 && t < bestT)
				}
			}
			if ((t >= 0.0f) && (t < bestT))
			{
				// bestT = t;
				bestT = t;
				// best = e;
				best = e;
			}
			// e = e.chain;
		}
		e = inRange.next ();
	}
	// }
	// if(best == world)
	if (best == G->world.ofs ())
	{
		// return FALSE;
		return 0.0f;
	}
	// float exact = hitmodel_any(best, a, b, 0);
	exact = bi::hitmodel_any (Ent (best), a, b, 0.0f);
	// if(exact == -2)
	if (exact == -2.0f)
	{
		// exact = VR_SegmentBox(a, b, best.absmin, best.absmax);
		exact = qc::VR_SegmentBox (a, b, E (best)->absmin, E (best)->absmax);
	}
	// if(exact >= 0 && exact >= bestT && exact <= before)
	if ((exact >= 0.0f) && (exact >= bestT) && (exact <= before))
	{
		// bestT = exact;
		bestT = exact;
	}
	// vector at = a + (b - a) * bestT;
	at = a + ((b - a) * bestT);
	// VR_SoundVaried(h, CHAN_WEAPON, "player/axhit2.wav", 0.7, ATTN_NORM);
	qc::VR_SoundVaried (h, qk::CHAN_WEAPON, qstr::player_axhit2_wav, 0.699999988f, qk::ATTN_NORM);
	// if(gg_player != world)
	if (G->gg_player != G->world)
	{
		// VR_SoundVaried(gg_player, CHAN_WEAPON, "weapons/tink1.wav", 1, ATTN_NORM);
		qc::VR_SoundVaried (G->gg_player, qk::CHAN_WEAPON, qstr::weapons_tink1_wav, 1.0f, qk::ATTN_NORM);
	}
	// particle2(at, '0 0 0', QVR_PARTICLE_PRESET_BULLETPUFF, 16);
	bi::particle2 (at, glm::vec3 (0.0f, 0.0f, 0.0f), 0.0f, 16.0f);
	// VR_Grapple_Bite(h, best, at);
	qc::VR_Grapple_Bite (h, Ent (best), at);
	// return TRUE;
	return 1.0f;
}

// vr_grapple.qc:1410
void W_FireGrapple (Ent self, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::W_FireGrapple);
	float t90;
	float tag, t18;
	int newmis;
	glm::vec3 v10;
	// if(getHookOut(xHand)) // (its hook out: it fires only once the hook is back)
	if (qc::getHookOut (self, xHand) != 0.0f)
	{
		// return;
		return;
	}
	// VRGunHaptic(xHand, 0.55, 75, 1.0);
	qc::VRGunHaptic (self, xHand, 0.550000012f, 75.0f, 1.0f);
	// particle2(VRGetMuzzlePos(xHand), '0 0 0', QVR_PARTICLE_PRESET_SPARKS, 8);
	bi::particle2 ((self->muzzlepos * float (xHand != qk::cVR_OffHand)) +
	                   (self->offmuzzlepos * float (xHand == qk::cVR_OffHand)),
	               glm::vec3 (0.0f, 0.0f, 0.0f),
	               qk::QVR_PARTICLE_PRESET_SPARKS,
	               8.0f);
	// particle2(VRGetMuzzlePos(xHand), '0 0 0', QVR_PARTICLE_PRESET_GUNSMOKE, 1);
	bi::particle2 ((self->muzzlepos * float (xHand != qk::cVR_OffHand)) +
	                   (self->offmuzzlepos * float (xHand == qk::cVR_OffHand)),
	               glm::vec3 (0.0f, 0.0f, 0.0f),
	               qk::QVR_PARTICLE_PRESET_GUNSMOKE,
	               1.0f);
	// self.punchangle_x = -2; // bump him
	QSETF (self, fld::punchangle_x, 157811, -2.0f);
	// sound(self, CHAN_WEAPON, "weapons/chain1.wav", 1, ATTN_NORM);
	qc::sound (self, qk::CHAN_WEAPON, qstr::weapons_chain1_wav, 1.0f, qk::ATTN_NORM);
	// float tag = VR_Grapple_NewTag();
	tag = qc::VR_Grapple_NewTag ();
	// VRSetEntWeaponFlags(self, xHand, VR_Grapple_WithTag(VRGetWeaponFlags(xHand), tag));
	t90 = qc::VR_Grapple_WithTag ((self->weaponflags * (xHand != qk::cVR_OffHand)) +
	                                  (self->weaponflags2 * (xHand == qk::cVR_OffHand)),
	                              tag);
	qc::VRSetEntWeaponFlags (self, xHand, t90);
	// newmis = spawn();
	newmis = bi::spawn ().ofs ();
	// newmis.movetype = MOVETYPE_FLYMISSILE;
	Ent (newmis).set (&qfields::movetype, qk::MOVETYPE_FLYMISSILE);
	// newmis.solid = SOLID_BBOX;
	Ent (newmis).set (&qfields::solid, qk::SOLID_BBOX);
	// newmis.owner = self;        // newmis belongs to me
	Ent (newmis).set (&qfields::owner, self);
	// newmis.classname = "hook";
	Ent (newmis).set (&qfields::classname, qstr::hook);
	// newmis.vr_hitclass = HITCLASS_GRAPPLE; // hooks only on a monster's model (vr_hit_tolerance_grapple)
	Ent (newmis).set (&qfields::vr_hitclass, qk::HITCLASS_GRAPPLE);
	// newmis.gh_tag = tag;
	Ent (newmis).set (&qfields::gh_tag, tag);
	// newmis.gh_state = GS_FLYING;
	Ent (newmis).set (&qfields::gh_state, qk::GS_FLYING);
	// newmis.gh_state_at = time;
	Ent (newmis).set (&qfields::gh_state_at, G->time);
	// newmis.gh_kind = GH_FLYING;
	Ent (newmis).set (&qfields::gh_kind, 0.0f);
	// newmis.gh_where = GW_HAND;
	Ent (newmis).set (&qfields::gh_where, qk::GW_HAND);
	// newmis.gh_wplayer = self;
	Ent (newmis).set (&qfields::gh_wplayer, self);
	// newmis.gh_whand = xHand;
	Ent (newmis).set (&qfields::gh_whand, xHand);
	// newmis.gh_trig = VRGetFireButtonPressed(xHand);
	Ent (newmis).set (&qfields::gh_trig,
	                  (self->button0 * (xHand != qk::cVR_OffHand)) + (self->button3 * (xHand == qk::cVR_OffHand)));
	// newmis.gh_unreel_held = VRGetEntPrimaryPressed(self, xHand); // (held already: not a press for the unreel)
	t18 = !(!(float)((int)self->vrbits0 &
	                 (int)((4194304.0f * (xHand != qk::cVR_OffHand)) + (2097152.0f * (xHand == qk::cVR_OffHand)))));
	Ent (newmis).set (&qfields::gh_unreel_held, t18);
	// makevectors(VRGetWeaponFireRot(xHand));
	bi::makevectors (qc::VRGetWeaponFireRot (self, xHand));
	// newmis.velocity = v_forward * 1500;
	Ent (newmis).set (&qfields::velocity, G->v_forward * 1500.0f);
	// newmis.velocity += vrProjectileVelocity(xHand, VR_PROJK_FAST);
	QSETV (OFS_RETURN, qc::vrProjectileVelocity (self, xHand, qk::VR_PROJK_FAST));
	Ent (newmis).set (&qfields::velocity, E (newmis)->velocity + QV (OFS_RETURN));
	// newmis.angles = vectoangles(v_forward);
	Ent (newmis).set (&qfields::angles, bi::vectoangles (G->v_forward));
	// newmis.touch = GrappleAnchor;
	Ent (newmis).set (&qfields::touch, game::Fn (fnum::GrappleAnchor));
	// newmis.think = VR_Grapple_FlightOver;
	Ent (newmis).set (&qfields::think, game::Fn (fnum::VR_Grapple_FlightOver));
	// newmis.nextthink = time + 1.8;
	Ent (newmis).set (&qfields::nextthink, G->time + 1.79999995f);
	// newmis.frame = 1; // hook spread
	Ent (newmis).set (&qfields::frame, 1.0f);
	// setmodel(newmis,"progs/hook.mdl");
	bi::setmodel (Ent (newmis), qstr::progs_hook_mdl);
	// newmis.scale = VR_Grapple_NewHookScale(); // (the rope's end on it follows: VR_Grapple_HookScale)
	Ent (newmis).set (&qfields::scale, qc::VR_Grapple_NewHookScale ());
	// setorigin(newmis, VRGetMuzzlePos(xHand) + v_forward * 6);
	v10 = (self->muzzlepos * float (xHand != qk::cVR_OffHand)) + (self->offmuzzlepos * float (xHand == qk::cVR_OffHand));
	bi::setorigin (Ent (newmis), v10 + (G->v_forward * 6.0f));
	// setsize(newmis, '0 0 0' , '0 0 0 ');
	bi::setsize (Ent (newmis), glm::vec3 (0.0f, 0.0f, 0.0f), glm::vec3 (0.0f, 0.0f, 0.0f));
	// if(VR_Grapple_Debug())
	if (qc::VR_Grapple_Debug () != 0.0f)
	{
		// dprint(sprintf("grapple: hand %g fires hook %g\n", xHand, tag));
		bi::dprint (bi::sprintf (qstr::grapple_hand_g_fires_hook_g, xHand, tag));
	}
	// };
}

// vr_grapple.qc:1477
void VR_Grapple_Taut (Ent self, Ent, float xHand, float xSpeed)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Grapple_Taut);
	float k, t4;
	// if(xSpeed < 120)
	if (xSpeed < 120.0f)
	{
		// return;
		return;
	}
	// float k = min(1, (xSpeed - 120) / 500);
	k = qbi::min_ (1.0f, (xSpeed - 120.0f) / 500.0f);
	// sound(self, VRGetHandChannel(xHand), "vr/grapple_taut.wav", 0.35 + 0.65 * k, ATTN_NORM);
	t4 = (qk::CHAN_HAND * (xHand != qk::cVR_OffHand)) + (qk::CHAN_HAND2 * (xHand == qk::cVR_OffHand));
	qc::sound (self, t4, qstr::vr_grapple_taut_wav, 0.349999994f + (0.649999976f * k), qk::ATTN_NORM);
	// VR_Grapple_Haptic(xHand, 0.08, 70, 0.3 + 0.7 * k);
	qc::VR_Grapple_Haptic (self, xHand, 0.0799999982f, 70.0f, 0.300000012f + (0.699999988f * k));
	// if(VR_Grapple_Debug())
	if (qc::VR_Grapple_Debug () != 0.0f)
	{
		// dprint(sprintf("grapple: rope taut at %.0f u/s\n", xSpeed));
		bi::dprint (bi::sprintf (qstr::grapple_rope_taut_at_0f_u, xSpeed));
	}
	// };
}

// vr_grapple.qc:1498
void VR_Grapple_PullProp (Ent t, glm::vec3 xAt, glm::vec3 xVel)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Grapple_PullProp);
	float speed, along;
	glm::vec3 dir;
	// float speed = vlen(xVel);
	speed = qbi::vlen (xVel);
	// if(speed < 0.5)
	if (speed < 0.5f)
	{
		// return;
		return;
	}
	// if(physicspush(t, xAt, xVel))
	if (bi::physicspush (t, xAt, xVel) != 0.0f)
	{
		// return;
		return;
	}
	// vector dir = xVel * (1 / speed);
	dir = xVel * (1.0f / speed);
	// float along = t.velocity * dir;
	along = qdot (E (t)->velocity, dir);
	// if(along < speed)
	if (along < speed)
	{
		// t.velocity = t.velocity + dir * (speed - along);
		t.set (&qfields::velocity, E (t)->velocity + (dir * (speed - along)));
	}
	// t.flags = t.flags - (t.flags & FL_ONGROUND);
	t.set (&qfields::flags, E (t)->flags - (float)((int)E (t)->flags & (int)qk::FL_ONGROUND));
	// };
}

// vr_grapple.qc:1522
void VR_Grapple_MoveMonster (Ent h, Ent m, glm::vec3 xDir, float xSpeed)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Grapple_MoveMonster);
	float g_, f, speed;
	glm::vec3 flat;
	// if(m.flags & (FL_FLY | FL_SWIM))
	if ((float)((int)E (m)->flags & (int)3.0f) != 0.0f)
	{
		// tracebox(m.origin, m.mins, m.maxs, m.origin + xDir * xSpeed * frametime, FALSE, m);
		bi::tracebox (E (m)->origin, E (m)->mins, E (m)->maxs, E (m)->origin + ((xDir * xSpeed) * G->frametime), 0.0f, m);
		// if(trace_startsolid || trace_allsolid)
		if (G->trace_startsolid || G->trace_allsolid)
		{
			// return;
			return;
		}
		// if((m.flags & FL_SWIM) && !VR_IsLiquid(pointcontents(trace_endpos))) // (the sky is not)
		if ((float)((int)E (m)->flags & (int)qk::FL_SWIM) && !qc::VR_IsLiquid (bi::pointcontents (G->trace_endpos)))
		{
			// return;
			return;
		}
		// setorigin(m, trace_endpos);
		bi::setorigin (m, G->trace_endpos);
		// return;
		return;
	}
	// float g = cvar_hget(cvarh_sv_gravity) * (m.gravity ? m.gravity : 1) * frametime;
	g_ = (qbi::cvar_hget (G->cvarh_sv_gravity) * (E (m)->gravity != 0.0f ? E (m)->gravity : 1.0f)) * G->frametime;
	// if(h.gh_class == GH_SMALL && xDir_z > 0.6)
	if ((E (h)->gh_class == qk::GH_SMALL) && (xDir.z > 0.600000024f))
	{
		// m.velocity = xDir * xSpeed + '0 0 1' * g;
		m.set (&qfields::velocity, (xDir * xSpeed) + (glm::vec3 (0.0f, 0.0f, 1.0f) * g_));
		// m.flags = m.flags - (m.flags & FL_ONGROUND);
		m.set (&qfields::flags, E (m)->flags - (float)((int)E (m)->flags & (int)qk::FL_ONGROUND));
		// return;
		return;
	}
	// vector flat = xDir;
	flat = xDir;
	// flat_z = 0;
	flat.z = 0.0f;
	// float f = vlen(flat);
	f = qbi::vlen (flat);
	// if(f < 0.05)
	if (f < 0.0500000007f)
	{
		// return;
		return;
	}
	// flat = flat * (1 / f);
	flat = flat * (1.0f / f);
	// float speed = xSpeed * f;
	speed = xSpeed * f;
	// m.velocity_x = flat_x * speed;
	QSETF (m, fld::velocity, 158084, flat.x * speed);
	// m.velocity_y = flat_y * speed;
	QSETF (m, fld::velocity_y, 158087, flat.y * speed);
	// if(m.flags & FL_ONGROUND)
	if ((float)((int)E (m)->flags & (int)qk::FL_ONGROUND) != 0.0f)
	{
		// m.velocity_z = g; // its feet off the floor this frame (as the slide keeps them)
		QSETF (m, fld::velocity_z, 158093, g_);
		// m.flags = m.flags - FL_ONGROUND;
		m.set (&qfields::flags, E (m)->flags - qk::FL_ONGROUND);
	}
	// if(m.movetype == MOVETYPE_STEP)
	if (E (m)->movetype == qk::MOVETYPE_STEP)
	{
		// VR_Shove_Start(m, flat, speed);
		qc::VR_Shove_Start (m, flat, speed);
	}
	// };
}

// vr_grapple.qc:1570
void VR_Grapple_Stagger (Ent m)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Grapple_Stagger);
	float amount;
	int oldSelf;
	// if(m.health <= 0 || !m.th_pain)
	if ((E (m)->health <= 0.0f) || !(E (m)->th_pain))
	{
		// return;
		return;
	}
	// float amount = 70; // over every pain's chance to shrug it off (a scrag's is random() * 70)
	amount = 70.0f;
	// if(m.classname == "monster_zombie")
	if (QCPP_SEQ (E (m)->classname, qstr::monster_zombie))
	{
		// amount = 20;
		amount = 20.0f;
	}
	// entity oldSelf = self;
	oldSelf = G->self.ofs ();
	// self = m;
	G->self = m;
	// m.pain_finished = 0;
	m.set (&qfields::pain_finished, 0.0f);
	// m.th_pain(oldSelf, amount);
	QCALLD (E (m)->th_pain, oldSelf, amount);
	// m.attack_finished = time + 1;
	m.set (&qfields::attack_finished, G->time + 1.0f);
	// self = oldSelf;
	G->self = Ent (oldSelf);
	// if(VR_Grapple_Debug())
	if (qc::VR_Grapple_Debug () != 0.0f)
	{
		// dprint(sprintf("grapple: %s staggered\n", m.classname));
		bi::dprint (bi::sprintf (qstr::grapple_s_staggered_nl, E (m)->classname.bits ()));
	}
	// };
}

// vr_grapple.qc:1598
float VR_Grapple_TargetGone (Ent h)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Grapple_TargetGone);
	int t;
	// entity t = h.enemy;
	t = E (h)->enemy.ofs ();
	// if(t == world)
	if (t == G->world.ofs ())
	{
		// return FALSE;
		return 0.0f;
	}
	// if(t.model == string_null)
	if (QCPP_SEQ (E (t)->model, G->string_null))
	{
		// return TRUE; // freed, or taken (a pickup's model goes)
		return 1.0f;
	}
	// if(t.classname == "player")
	if (QCPP_SEQ (E (t)->classname, qstr::player))
	{
		// return t.health <= 0 || t.teleport_time > time;
		return (E (t)->health <= 0.0f) || (E (t)->teleport_time > G->time);
	}
	// if(h.gh_kind == GH_MONSTER || h.gh_class)
	if ((E (h)->gh_kind == qk::GH_MONSTER) || E (h)->gh_class)
	{
		// return t.health <= 0 || !(t.flags & FL_MONSTER);
		return (E (t)->health <= 0.0f) || !(float)((int)E (t)->flags & (int)qk::FL_MONSTER);
	}
	// if(h.gh_mass > 0)
	if (E (h)->gh_mass > 0.0f)
	{
		// return t.solid == SOLID_NOT && VR_Grapple_Movable(t);
		return (E (t)->solid == qk::SOLID_NOT) && qc::VR_Grapple_Movable (Ent (t));
	}
	// return FALSE;
	return 0.0f;
}

// vr_grapple.qc:1626
void VR_Grapple_AutoPull (Ent self, Ent h, float)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Grapple_AutoPull);
	float v, dot;
	glm::vec3 vel;
	// vector vel = VR_Grapple_HookPoint(h) - gg_at;
	QSETV (OFS_RETURN, qc::VR_Grapple_HookPoint (h));
	vel = QV (OFS_RETURN) - G->gg_at;
	// float v = vlen(vel);
	v = qbi::vlen (vel);
	// if(v >= 350)
	if (v >= 350.0f)
	{
		// vel = normalize(vel) * 350;
		vel = qbi::normalize (vel) * 350.0f;
	}
	// float dot = vel * self.velocity;
	dot = qdot (vel, self->velocity);
	// if(dot < 0 || vlen(self.velocity) < 800)
	if (dot < 0.0f || qbi::vlen (self->velocity) < 800.0f)
	{
		// self.velocity = self.velocity + (vel * 8 * frametime);
		self.set (&qfields::velocity, self->velocity + ((vel * 8.0f) * G->frametime));
	}
	// self.flags = self.flags - (self.flags & FL_ONGROUND);
	self.set (&qfields::flags, self->flags - (float)((int)self->flags & (int)qk::FL_ONGROUND));
	// };
}

// vr_grapple.qc:1643
void VR_Grapple_ReelFeel (Ent self, Ent h, float xHand, float xLoad, float xMoving)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Grapple_ReelFeel);
	float amp;
	// if(time >= h.gh_sound_at)
	if (G->time >= E (h)->gh_sound_at)
	{
		// if(xMoving)
		if (xMoving != 0.0f)
		{
			// sound(self, VRGetHandChannel(xHand), "vr/grapple_reel.wav", 0.55, ATTN_NORM);
			qc::sound (self,
			           (qk::CHAN_HAND * (xHand != qk::cVR_OffHand)) + (qk::CHAN_HAND2 * (xHand == qk::cVR_OffHand)),
			           qstr::vr_grapple_reel_wav,
			           0.550000012f,
			           qk::ATTN_NORM);
		}
		// h.gh_sound_at = time + 0.25 * (1 + 0.6 * xLoad);
		h.set (&qfields::gh_sound_at, G->time + (0.25f * (1.0f + (0.600000024f * xLoad))));
	}
	// if(time >= h.gh_haptic_at)
	if (G->time >= E (h)->gh_haptic_at)
	{
		// float amp = 0.12 + 0.35 * xLoad;
		amp = 0.119999997f + (0.349999994f * xLoad);
		// if(!xMoving)
		if (!QI (xMoving))
		{
			// amp = 0.55;
			amp = 0.550000012f;
		}
		// VR_Grapple_Haptic(xHand, 0.06, 90 + 60 * (1 - xLoad), amp);
		qc::VR_Grapple_Haptic (self, xHand, 0.0599999987f, 90.0f + (60.0f * (1.0f - xLoad)), amp);
		// h.gh_haptic_at = time + 0.05;
		h.set (&qfields::gh_haptic_at, G->time + 0.0500000007f);
	}
	// };
}

// vr_grapple.qc:1667
void VR_Grapple_Stamina (Ent self, Ent h)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Grapple_Stamina);
	float cost, share;
	// float cost = cvar_hget(cvarh_vr_grapple_stamina);
	cost = qbi::cvar_hget (G->cvarh_vr_grapple_stamina);
	// if(cost <= 0 || !VR_Stamina_On())
	if (cost <= 0.0f || !qc::VR_Stamina_On ())
	{
		// h.gh_stamina_mult = 1;
		h.set (&qfields::gh_stamina_mult, 1.0f);
		// return;
		return;
	}
	// if(time < h.gh_stamina_at)
	if (G->time < E (h)->gh_stamina_at)
	{
		// return;
		return;
	}
	// h.gh_stamina_at = time + 0.25;
	h.set (&qfields::gh_stamina_at, G->time + 0.25f);
	// float share = VR_Stamina_Effort(cost * 0.25, "grapple reel");
	share = qc::VR_Stamina_Effort (self, cost * 0.25f, qstr::grapple_reel);
	// h.gh_stamina_mult = 1;
	h.set (&qfields::gh_stamina_mult, 1.0f);
	// if(share < 1)
	if (share < 1.0f)
	{
		// h.gh_stamina_mult = 0.25;
		h.set (&qfields::gh_stamina_mult, 0.25f);
	}
	// };
}

// vr_grapple.qc:1692
void VR_Grapple_Log (Ent h, float xHand, float xDist, float xSpeed, game::Str xWho)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Grapple_Log);
	float rate;
	// if(!VR_Grapple_Debug() || time < h.gh_log_at)
	if (!qc::VR_Grapple_Debug () || G->time < E (h)->gh_log_at)
	{
		// return;
		return;
	}
	// float rate = 0;
	rate = 0.0f;
	// if(h.gh_log_at > 0 && h.gh_log_d > 0)
	if (E (h)->gh_log_at > 0.0f && E (h)->gh_log_d > 0.0f)
	{
		// rate = (h.gh_log_d - xDist) / (time - (h.gh_log_at - 0.25));
		rate = (E (h)->gh_log_d - xDist) / (G->time - (E (h)->gh_log_at - 0.25f));
	}
	// h.gh_log_at = time + 0.25;
	h.set (&qfields::gh_log_at, G->time + 0.25f);
	// h.gh_log_d = xDist;
	h.set (&qfields::gh_log_d, xDist);
	// xWho, xDist, h.gh_len, rate, xSpeed, h.gh_speed * h.gh_stamina_mult));
	bi::dprint (bi::sprintf (qstr::grapple_hand_g_reels_s_0f,
	                         xHand,
	                         xWho,
	                         xDist,
	                         E (h)->gh_len,
	                         rate,
	                         xSpeed,
	                         E (h)->gh_speed * E (h)->gh_stamina_mult));
	// };
}

// vr_grapple.qc:1717
float VR_Grapple_UnreelButton (Ent self, Ent h, float xHand, float xHeld, float xReeling)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Grapple_UnreelButton);
	float t1;
	float held, grounded, t0;
	// float held = xHeld;
	held = xHeld;
	// float grounded = FALSE; // (jumping: the jump key's press jumped, or it is held on the ground or swimming)
	grounded = 0.0f;
	// if(cvar_hget(cvarh_vr_grapple_unreel_airborne))
	if (qbi::cvar_hget (G->cvarh_vr_grapple_unreel_airborne) != 0.0f)
	{
		// if(!(self.flags & FL_JUMPRELEASED))
		if (!QI ((float)((int)self->flags & (int)qk::FL_JUMPRELEASED)))
		{
			// grounded = TRUE; // (PlayerJump cleared .button2 as it jumped)
			grounded = 1.0f;
			// else if(self.button2 && (self.flags & FL_ONGROUND))
		}
		else
		{
			t0 = self->button2;
			t1 = t0 != 0.0f;
			if (QI (t1))
			{
				t1 = (float)((int)self->flags & (int)qk::FL_ONGROUND);
			}
			if (t0 && t1)
			{
				// grounded = TRUE;
				grounded = 1.0f;
				// else if(self.button2 && self.waterlevel >= 2)
			}
			else
			{
				if (self->button2 && (self->waterlevel >= 2.0f))
				{
					// grounded = TRUE; // (A swims up)
					grounded = 1.0f;
				}
				// if(!held)
			}
		}
	}
	if (!QI (held))
	{
		// h.gh_unreel_armed = FALSE;
		h.set (&qfields::gh_unreel_armed, 0.0f);
		// else if(!h.gh_unreel_held)
	}
	else if (!QI (E (h)->gh_unreel_held))
	{
		// h.gh_unreel_armed = FALSE;
		h.set (&qfields::gh_unreel_armed, 0.0f);
		// if(!grounded)
		if (!QI (grounded))
		{
			// h.gh_unreel_armed = TRUE;
			h.set (&qfields::gh_unreel_armed, 1.0f);
		}
		// if(VR_Grapple_Debug() && grounded)
		if (qc::VR_Grapple_Debug () && grounded)
		{
			// dprint(sprintf("grapple: hand %g unreel button on the ground: its key (jump), no unreel\n", xHand));
			bi::dprint (bi::sprintf (qstr::grapple_hand_g_unreel_button_on, xHand));
		}
		// else if(grounded)
	}
	else if (grounded != 0.0f)
	{
		// h.gh_unreel_armed = FALSE; // (the jump key came a frame after the button: it jumped)
		h.set (&qfields::gh_unreel_armed, 0.0f);
	}
	// h.gh_unreel_held = held;
	h.set (&qfields::gh_unreel_held, held);
	// if(!held || !h.gh_unreel_armed || grounded || xReeling || cvar_hget(cvarh_vr_grapple_unreel_speed) <= 0)
	if ((((!held || !E (h)->gh_unreel_armed) || grounded) || xReeling) ||
	    qbi::cvar_hget (G->cvarh_vr_grapple_unreel_speed) <= 0.0f)
	{
		// return FALSE;
		return 0.0f;
	}
	// return TRUE;
	return 1.0f;
}

// vr_grapple.qc:1767
void VR_Grapple_Payout (Ent h, float xUnreeling, float xReeling)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Grapple_Payout);
	float t91;
	float full;
	// float full = max(0, cvar_hget(cvarh_vr_grapple_unreel_speed));
	full = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_grapple_unreel_speed));
	// if(xReeling)
	if (xReeling != 0.0f)
	{
		// h.gh_payout = 0;
		h.set (&qfields::gh_payout, 0.0f);
		// };
		return;
	}
	// else if(xUnreeling)
	if (xUnreeling != 0.0f)
	{
		// h.gh_payout = max(0.2 * full, min(full, h.gh_payout + 0.8 * full / GH_RAMP * frametime));
		t91 = qbi::max_ (0.200000003f * full,
		                 qbi::min_ (full, E (h)->gh_payout + (((0.800000012f * full) / qk::GH_RAMP) * G->frametime)));
		h.set (&qfields::gh_payout, t91);
		// };
		return;
	}
	// h.gh_payout = max(0, h.gh_payout - GH_BRAKE * frametime);
	h.set (&qfields::gh_payout, qbi::max_ (0.0f, E (h)->gh_payout - (qk::GH_BRAKE * G->frametime)));
	// };
}

// vr_grapple.qc:1788
float VR_Grapple_LoadRests (Ent self, Ent h)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Grapple_LoadRests);
	int t;
	// if(h.gh_kind == GH_PROP || h.gh_kind == GH_MONSTER)
	if ((E (h)->gh_kind == qk::GH_PROP) || (E (h)->gh_kind == qk::GH_MONSTER))
	{
		// entity t = h.enemy;
		t = E (h)->enemy.ofs ();
		// if(t == world)
		if (t == G->world.ofs ())
		{
			// t = h;
			t = h.ofs ();
		}
		// if(h.gh_kind == GH_MONSTER)
		if (E (h)->gh_kind == qk::GH_MONSTER)
		{
			// return (t.flags & FL_ONGROUND) != 0;
			return (float)((int)E (t)->flags & (int)qk::FL_ONGROUND) != 0.0f;
		}
		// return !VR_Grapple_Hangs(t);
		return float (!qc::VR_Grapple_Hangs (Ent (t)));
	}
	// return (self.flags & FL_ONGROUND) != 0;
	return (float)((int)self->flags & (int)qk::FL_ONGROUND) != 0.0f;
}

// vr_grapple.qc:1812
void VR_Grapple_Unwind (Ent self, Ent h, float xHand, float xUnreeling)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Grapple_Unwind);
	float t90;
	float d, speed, was, room, len, rate, moving, load;
	// float d = gr_path;
	d = G->gr_path;
	// float speed = h.gh_payout;
	speed = E (h)->gh_payout;
	// float was = h.gh_len;
	was = E (h)->gh_len;
	// float room = GH_PAYOUT_SLACK;
	room = qk::GH_PAYOUT_SLACK;
	// if(VR_Grapple_LoadRests(h))
	if (qc::VR_Grapple_LoadRests (self, h) != 0.0f)
	{
		// room = max(GH_PAYOUT_SLACK, cvar_hget(cvarh_vr_grapple_unreel_slack));
		room = qbi::max_ (qk::GH_PAYOUT_SLACK, qbi::cvar_hget (G->cvarh_vr_grapple_unreel_slack));
	}
	// float len = min(h.gh_len + speed * frametime, max(h.gh_len, d + room));
	len = qbi::min_ (E (h)->gh_len + (speed * G->frametime), qbi::max_ (E (h)->gh_len, d + room));
	// h.gh_len = max(h.gh_len, min(len, VR_Grapple_MaxLen()));
	t90 = qc::VR_Grapple_MaxLen ();
	h.set (&qfields::gh_len, qbi::max_ (E (h)->gh_len, qbi::min_ (len, t90)));
	// float rate = (h.gh_len - was) / max(0.001, frametime); // paid out now (units/s)
	rate = (E (h)->gh_len - was) / qbi::max_ (0.00100000005f, G->frametime);
	// float moving = FALSE;
	moving = 0.0f;
	// if(xUnreeling && rate > 0.25 * speed && rate > 10)
	if ((xUnreeling && (rate > (0.25f * speed))) && (rate > 10.0f))
	{
		// moving = TRUE;
		moving = 1.0f;
	}
	// float load = 0.6; // you
	load = 0.600000024f;
	// if(h.gh_kind == GH_PROP)
	if (E (h)->gh_kind == qk::GH_PROP)
	{
		// load = 0.2 + 0.8 * min(1, h.gh_mass / max(1, cvar_hget(cvarh_vr_grapple_prop_anchor)));
		load = 0.200000003f +
		       (0.800000012f *
		        qbi::min_ (1.0f, E (h)->gh_mass / qbi::max_ (1.0f, qbi::cvar_hget (G->cvarh_vr_grapple_prop_anchor))));
		// else if(h.gh_kind == GH_MONSTER)
	}
	else if (E (h)->gh_kind == qk::GH_MONSTER)
	{
		// load = 0.45;
		load = 0.449999988f;
		// if(h.gh_class == GH_MEDIUM)
		if (E (h)->gh_class == qk::GH_MEDIUM)
		{
			// load = 0.85;
			load = 0.850000024f;
		}
		// if(time >= h.gh_sound_at)
	}
	if (G->time >= E (h)->gh_sound_at)
	{
		// if(moving)
		if (moving != 0.0f)
		{
			// sound(self, VRGetHandChannel(xHand), "vr/grapple_unreel.wav", 0.5, ATTN_NORM);
			qc::sound (self,
			           (qk::CHAN_HAND * (xHand != qk::cVR_OffHand)) + (qk::CHAN_HAND2 * (xHand == qk::cVR_OffHand)),
			           qstr::vr_grapple_unreel_wav,
			           0.5f,
			           qk::ATTN_NORM);
		}
		// h.gh_sound_at = time + 0.25;
		h.set (&qfields::gh_sound_at, G->time + 0.25f);
	}
	// if(time >= h.gh_haptic_at)
	if (G->time >= E (h)->gh_haptic_at)
	{
		// if(moving)
		if (moving != 0.0f)
		{
			// VR_Grapple_Haptic(xHand, 0.025, 200 + 60 * (1 - load), 0.08 + 0.25 * load);
			qc::VR_Grapple_Haptic (self, xHand, 0.0250000004f, 200.0f + (60.0f * (1.0f - load)), 0.0799999982f + (0.25f * load));
		}
		// h.gh_haptic_at = time + 0.035;
		h.set (&qfields::gh_haptic_at, G->time + 0.0350000001f);
	}
	// if(VR_Grapple_Debug() && (time >= h.gh_log_at || (!xUnreeling && h.gh_payout <= 0)))
	if (qc::VR_Grapple_Debug () && (G->time >= E (h)->gh_log_at || (!xUnreeling && E (h)->gh_payout <= 0.0f)))
	{
		// h.gh_log_at = time + 0.25;
		h.set (&qfields::gh_log_at, G->time + 0.25f);
		// "at %v\n", xHand, h.gh_len, d, rate, speed, self.flags & FL_ONGROUND, self.origin));
		bi::dprint (bi::sprintf (qstr::grapple_hand_g_unreels_rope_1f,
		                         xHand,
		                         E (h)->gh_len,
		                         d,
		                         rate,
		                         speed,
		                         (float)((int)self->flags & (int)qk::FL_ONGROUND),
		                         self->origin));
	}
	// };
}

// vr_grapple.qc:1871
float VR_Grapple_Hangs (Ent t)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Grapple_Hangs);
	glm::vec3 c;
	// vector c = (t.absmin + t.absmax) * 0.5;
	c = (E (t)->absmin + E (t)->absmax) * 0.5f;
	// traceline(c, c - '0 0 1' * (0.5 * (t.absmax_z - t.absmin_z) + 3), TRUE, t); // (the world, doors, props: not you)
	bi::traceline (c, c - (glm::vec3 (0.0f, 0.0f, 1.0f) * ((0.5f * (E (t)->absmax.z - E (t)->absmin.z)) + 3.0f)), 1.0f, t);
	// return trace_fraction >= 1;
	return G->trace_fraction >= 1.0f;
}

// vr_grapple.qc:1883
void VR_Grapple_LoadMotion (Ent self, Ent h, Ent t)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Grapple_LoadMotion);
	float hangs, share, keep, cap, rs;
	glm::vec3 pv, dv, add, rel, v;
	// vector pv = self.velocity;
	pv = self->velocity;
	// pv_z = 0;
	pv.z = 0.0f;
	// vector dv = pv - h.gh_pvel;
	dv = pv - E (h)->gh_pvel;
	// if(time - h.gh_pvel_at > 0.1)
	if ((G->time - E (h)->gh_pvel_at) > 0.100000001f)
	{
		// dv = '0 0 0'; // (the first frame, or after a while: nothing to share)
		dv = glm::vec3 (0.0f, 0.0f, 0.0f);
	}
	// h.gh_pvel = pv;
	h.set (&qfields::gh_pvel, pv);
	// h.gh_pvel_at = time;
	h.set (&qfields::gh_pvel_at, G->time);
	// if(!VR_Grapple_Movable(t))
	if (!QI (qc::VR_Grapple_Movable (t)))
	{
		// return;
		return;
	}
	// float hangs = VR_Grapple_Hangs(t);
	hangs = qc::VR_Grapple_Hangs (t);
	// vector add = '0 0 0';
	add = glm::vec3 (0.0f, 0.0f, 0.0f);
	// float share = min(1, max(0, cvar_hget(cvarh_vr_grapple_move_share)));
	share = qbi::min_ (1.0f, qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_grapple_move_share)));
	// if(hangs && share > 0 && (self.flags & FL_ONGROUND) && vlen(dv) < 600)
	if ((hangs && (share > 0.0f) && (float)((int)self->flags & (int)qk::FL_ONGROUND)) && qbi::vlen (dv) < 600.0f)
	{
		// add = dv * share;
		add = dv * share;
	}
	// float keep = 1;
	keep = 1.0f;
	// if(hangs)
	if (hangs != 0.0f)
	{
		// keep = max(0, 1 - max(0, cvar_hget(cvarh_vr_grapple_load_drag)) * frametime);
		keep = qbi::max_ (0.0f, 1.0f - (qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_grapple_load_drag)) * G->frametime));
	}
	// float cap = max(0, cvar_hget(cvarh_vr_grapple_load_max_speed));
	cap = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_grapple_load_max_speed));
	// if(VR_Grapple_Debug() >= 2 && cap > 0 && vlen(t.velocity - self.velocity) > cap)
	if (((qc::VR_Grapple_Debug () >= 2.0f) && (cap > 0.0f)) && qbi::vlen (E (t)->velocity - self->velocity) > cap)
	{
		// vlen(t.velocity - self.velocity), cap));
		bi::dprint (
		    bi::sprintf (qstr::grapple_hook_g_s_load_at, E (h)->gh_tag, qbi::vlen (E (t)->velocity - self->velocity), cap));
	}
	// if(physicsdamp(t, self.velocity, keep, keep, cap, add))
	if (bi::physicsdamp (t, self->velocity, keep, keep, cap, add) != 0.0f)
	{
		// return; // (on its body: the rope's pull this frame adds to it)
		return;
	}
	// vector rel = (t.velocity - self.velocity) * keep;
	rel = (E (t)->velocity - self->velocity) * keep;
	// float rs = vlen(rel);
	rs = qbi::vlen (rel);
	// if(cap > 0 && rs > cap)
	if ((cap > 0.0f) && (rs > cap))
	{
		// rel = rel * (cap / rs);
		rel = rel * (cap / rs);
	}
	// vector v = self.velocity + rel + add;
	v = (self->velocity + rel) + add;
	// if(vlen(v - t.velocity) > 0.25)
	if (qbi::vlen (v - E (t)->velocity) > 0.25f)
	{
		// t.velocity = v;
		t.set (&qfields::velocity, v);
	}
	// };
}

// vr_grapple.qc:1936
void VR_Grapple_Settle (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Grapple_Settle);
	float k, cap, sp;
	glm::vec3 v;
	// if(!VR_Grapple_Movable(e) || !VR_Grapple_Hangs(e))
	if (!qc::VR_Grapple_Movable (e) || !qc::VR_Grapple_Hangs (e))
	{
		// return;
		return;
	}
	// float k = max(0, 1 - max(0, cvar_hget(cvarh_vr_grapple_hang_drag)) * frametime);
	k = qbi::max_ (0.0f, 1.0f - (qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_grapple_hang_drag)) * G->frametime));
	// float cap = max(0, cvar_hget(cvarh_vr_grapple_load_max_speed));
	cap = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_grapple_load_max_speed));
	// if(physicsdamp(e, '0 0 0', k, k, cap, '0 0 0'))
	if (bi::physicsdamp (e, glm::vec3 (0.0f, 0.0f, 0.0f), k, k, cap, glm::vec3 (0.0f, 0.0f, 0.0f)) != 0.0f)
	{
		// return;
		return;
	}
	// vector v = e.velocity * k;
	v = E (e)->velocity * k;
	// float sp = vlen(v);
	sp = qbi::vlen (v);
	// if(cap > 0 && sp > cap)
	if ((cap > 0.0f) && (sp > cap))
	{
		// v = v * (cap / sp);
		v = v * (cap / sp);
	}
	// if(vlen(v - e.velocity) > 0.05)
	if (qbi::vlen (v - E (e)->velocity) > 0.0500000007f)
	{
		// e.velocity = v;
		e.set (&qfields::velocity, v);
	}
	// e.avelocity = e.avelocity * k;
	e.set (&qfields::avelocity, E (e)->avelocity * k);
	// };
}

// vr_grapple.qc:1966
float VR_Grapple_HoldBack (Ent h, float xOver, float xLoadComing)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Grapple_HoldBack);
	float t90;
	const Ent self = game::self ();
	float dc, away, free;
	glm::vec3 toC, n;
	// if(xOver <= GH_STUCK_OVER)
	if (xOver <= qk::GH_STUCK_OVER)
	{
		// return FALSE;
		return 0.0f;
	}
	// vector toC = gr_pa - self.origin;
	toC = G->gr_pa - self->origin;
	// float dc = vlen(toC);
	dc = qbi::vlen (toC);
	// if(dc > 1)
	if (dc > 1.0f)
	{
		// vector n = toC * (1 / dc);
		n = toC * (1.0f / dc);
		// float away = -(self.velocity * n);
		away = 0.0f - qdot (self->velocity, n);
		// float free = max(0, xLoadComing);
		free = qbi::max_ (0.0f, xLoadComing);
		// if(away > free)
		if (away > free)
		{
			// self.velocity = self.velocity + n * (away - free);
			self.set (&qfields::velocity, self->velocity + (n * (away - free)));
			// if(VR_Grapple_Debug() && time >= h.gh_haptic_at)
			if (qc::VR_Grapple_Debug () && (G->time >= E (h)->gh_haptic_at))
			{
				// h.gh_haptic_at = time + 0.25;
				h.set (&qfields::gh_haptic_at, G->time + 0.25f);
				// "away at %.0f), at %v\n", h.gh_tag, xOver, xLoadComing, away, self.origin));
				bi::dprint (
				    bi::sprintf (qstr::grapple_hook_g_s_load_doesn, E (h)->gh_tag, xOver, xLoadComing, away, self->origin));
			}
			// if(xOver <= GH_SNAP_OVER)
		}
	}
	if (xOver <= qk::GH_SNAP_OVER)
	{
		// return FALSE;
		return 0.0f;
	}
	// if(h.gh_state == GS_LOOSE)
	if (E (h)->gh_state == qk::GS_LOOSE)
	{
		// if(gr_path >= VR_Grapple_MaxLen())
		t90 = qc::VR_Grapple_MaxLen ();
		if (G->gr_path >= t90)
		{
			// VR_Grapple_Retract(h, "the rope at its longest");
			qc::VR_Grapple_Retract (h, qstr::the_rope_at_its_longest);
			// else
			return 1.0f;
		}
		// if(VR_Grapple_Debug())
		if (qc::VR_Grapple_Debug () != 0.0f)
		{
			// gr_path - GH_STUCK_OVER));
			bi::dprint (
			    bi::sprintf (qstr::grapple_hook_g_s_rope_gives, E (h)->gh_tag, E (h)->gh_len, G->gr_path - qk::GH_STUCK_OVER));
		}
		// h.gh_len = gr_path - GH_STUCK_OVER; // (it gives)
		h.set (&qfields::gh_len, G->gr_path - qk::GH_STUCK_OVER);
		// return TRUE;
		return 1.0f;
	}
	// VR_Grapple_Loosen(h, "the rope overstretched");
	qc::VR_Grapple_Loosen (h, qstr::the_rope_overstretched);
	// return TRUE;
	return 1.0f;
}

// vr_grapple.qc:2021
void VR_Grapple_ServicePlain (Ent h, float xHand, float xReeling)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Grapple_ServicePlain);
	float d, shortest, want, over;
	int t, oldSelf, oldOther;
	glm::vec3 at, toGun, n;
	// entity t = h.enemy;
	t = E (h)->enemy.ofs ();
	// vector at = VR_Grapple_HookPoint(h);
	at = qc::VR_Grapple_HookPoint (h);
	// vector toGun = gr_pb - at; // (the rope's first corner from it: the gun, nothing in the way)
	toGun = G->gr_pb - at;
	// float d = vlen(toGun);
	d = qbi::vlen (toGun);
	// vector n = toGun * (1 / max(0.5, d));
	n = toGun * (1.0f / qbi::max_ (0.5f, d));
	// d = d + gr_bb;
	d = d + G->gr_bb;
	// float shortest = GH_PROP_GAP + 0.5 * max(t.size_x, max(t.size_y, t.size_z));
	shortest = qk::GH_PROP_GAP + (0.5f * qbi::max_ (E (t)->size.x, qbi::max_ (E (t)->size.y, E (t)->size.z)));
	// float want = 0;
	want = 0.0f;
	// if(xReeling)
	if (xReeling != 0.0f)
	{
		// want = grapplereel(h, d, shortest);
		want = bi::grapplereel (h, d, shortest);
		// VR_Grapple_ReelFeel(h, xHand, 0.2, TRUE);
		qc::VR_Grapple_ReelFeel (game::self (), h, xHand, 0.200000003f, 1.0f);
		// VR_Grapple_Log(h, xHand, d, t.velocity * n, t.classname);
		qc::VR_Grapple_Log (h, xHand, d, qdot (E (t)->velocity, n), E (t)->classname);
	}
	// float over = d - h.gh_len - GH_HOLD_SLACK;
	over = (d - E (h)->gh_len) - qk::GH_HOLD_SLACK;
	// if(over > 0)
	if (over > 0.0f)
	{
		// want = max(want, min(GH_HOLD_SPEED, over * 8));
		want = qbi::max_ (want, qbi::min_ (qk::GH_HOLD_SPEED, over * 8.0f));
	}
	// t.velocity = '0 0 0';
	Ent (t).set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	// if(want > 0)
	if (want > 0.0f)
	{
		// t.velocity = self.velocity + n * want;
		Ent (t).set (&qfields::velocity, E (G->self)->velocity + (n * want));
	}
	// if(d <= shortest + 8)
	if (d <= (shortest + 8.0f))
	{
		// dprint(sprintf("grapple: %s reeled in: taken\n", t.classname));
		bi::dprint (bi::sprintf (qstr::grapple_s_reeled_in_taken_nl, E (t)->classname.bits ()));
		// entity oldSelf = self;
		oldSelf = G->self.ofs ();
		// entity oldOther = other;
		oldOther = G->other.ofs ();
		// t.velocity = '0 0 0';
		Ent (t).set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
		// self.touchinghand = cVR_FakeHand;
		game::self ().set (&qfields::touchinghand, qk::cVR_FakeHand);
		// t.handtouch_hand = cVR_FakeHand;
		Ent (t).set (&qfields::handtouch_hand, qk::cVR_FakeHand);
		// t.handtouch_ent = self;
		Ent (t).set (&qfields::handtouch_ent, G->self);
		// other = self;
		G->other = G->self;
		// self = t;
		G->self = Ent (t);
		// self.handtouch();
		QCALLD (E (G->self)->handtouch);
		// self = oldSelf;
		G->self = Ent (oldSelf);
		// other = oldOther;
		G->other = Ent (oldOther);
	}
	// };
}

// vr_grapple.qc:2069
float VR_Grapple_TowSpeed (Ent h)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Grapple_TowSpeed);
	float speed, light;
	// float speed = cvar_hget(cvarh_vr_grapple_tow_speed);
	speed = qbi::cvar_hget (G->cvarh_vr_grapple_tow_speed);
	// float light = max(0.1, cvar_hget(cvarh_vr_grapple_tow_light));
	light = qbi::max_ (0.100000001f, qbi::cvar_hget (G->cvarh_vr_grapple_tow_light));
	// if(speed <= 0 || h.gh_mass <= light)
	if (speed <= 0.0f || E (h)->gh_mass <= light)
	{
		// return -1;
		return -1.0f;
	}
	// return speed * light / h.gh_mass;
	return (speed * light) / E (h)->gh_mass;
}

// vr_grapple.qc:2082
void VR_Grapple_Tow (Ent self, Ent h, float xHand, glm::vec3 n)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Grapple_Tow);
	float tow, away;
	int ternary;
	glm::vec3 v0;
	// float tow = VR_Grapple_TowSpeed(h);
	tow = qc::VR_Grapple_TowSpeed (h);
	// if(tow < 0 || !(self.flags & FL_ONGROUND))
	if (tow < 0.0f || !(float)((int)self->flags & (int)qk::FL_ONGROUND))
	{
		// return;
		return;
	}
	// float away = self.velocity * n;
	away = qdot (self->velocity, n);
	// if(away <= tow)
	if (away <= tow)
	{
		// return;
		return;
	}
	// self.velocity = self.velocity - n * (away - tow);
	v0 = self->velocity - (n * (away - tow));
	self.set (&qfields::velocity, v0);
	// if(VR_Grapple_Debug() >= 2 && time >= h.gh_log_at)
	if (qc::VR_Grapple_Debug () >= 2.0f && G->time >= E (h)->gh_log_at)
	{
		// h.gh_log_at = time + 0.25;
		h.set (&qfields::gh_log_at, G->time + 0.25f);
		// h.enemy.classname != string_null ? h.enemy.classname : h.enemy.model, h.gh_mass, away, tow));
		if (QI (QCPP_SNE (E (E (h)->enemy)->classname, G->string_null)))
		{
			ternary = E (E (h)->enemy)->classname.id ();
		}
		else
		{
			ternary = E (E (h)->enemy)->model.id ();
		}
		bi::dprint (bi::sprintf (qstr::grapple_hand_g_tows_s_1f, xHand, ternary, E (h)->gh_mass, away, tow));
	}
	// };
}

// vr_grapple.qc:2103
void VR_Grapple_ServiceProp (Ent h, float xHand, float xReeling)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Grapple_ServiceProp);
	float t90;
	const Ent self = game::self ();
	float d, shortest, closing, want, over, absWant, load, moving;
	int t;
	glm::vec3 at, toGun, n;
	// entity t = h.enemy;
	t = E (h)->enemy.ofs ();
	// if(!VR_Grapple_Movable(t))
	if (!QI (qc::VR_Grapple_Movable (Ent (t))))
	{
		// h.gh_len = min(VR_Grapple_MaxLen(), max(h.gh_len, gr_path));
		t90 = qc::VR_Grapple_MaxLen ();
		h.set (&qfields::gh_len, qbi::min_ (t90, qbi::max_ (E (h)->gh_len, G->gr_path)));
		// return;
		return;
	}
	// if(t.movetype == MOVETYPE_FLY && VR_Grapple_IsPlainPickup(t))
	if (E (t)->movetype == qk::MOVETYPE_FLY && qc::VR_Grapple_IsPlainPickup (Ent (t)))
	{
		// VR_Grapple_ServicePlain(h, xHand, xReeling);
		qc::VR_Grapple_ServicePlain (h, xHand, xReeling);
		// return;
		return;
	}
	// vector at = VR_Grapple_HookPoint(h);
	at = qc::VR_Grapple_HookPoint (h);
	// vector toGun = gr_pb - at; // (the rope's first corner from it: the gun, nothing in the way)
	toGun = G->gr_pb - at;
	// float d = vlen(toGun);
	d = qbi::vlen (toGun);
	// if(d < 0.5)
	if (d < 0.5f)
	{
		// return;
		return;
	}
	// vector n = toGun * (1 / d);
	n = toGun * (1.0f / d);
	// d = d + gr_bb;
	d = d + G->gr_bb;
	// float shortest = GH_PROP_GAP + 0.5 * max(t.size_x, max(t.size_y, t.size_z));
	shortest = qk::GH_PROP_GAP + (0.5f * qbi::max_ (E (t)->size.x, qbi::max_ (E (t)->size.y, E (t)->size.z)));
	// if(t == h)
	if (t == h.ofs ())
	{
		// shortest = VR_Grapple_HookShortest();
		shortest = qc::VR_Grapple_HookShortest ();
	}
	// float closing = (t.velocity - self.velocity) * n; // how fast it comes, the player's own motion aside
	closing = qdot (E (t)->velocity - self->velocity, n);
	// float want = 0;
	want = 0.0f;
	// if(xReeling)
	if (xReeling != 0.0f)
	{
		// want = grapplereel(h, d, shortest);
		want = bi::grapplereel (h, d, shortest);
	}
	// float over = d - h.gh_len - GH_HOLD_SLACK;
	over = (d - E (h)->gh_len) - qk::GH_HOLD_SLACK;
	// if(over > 0)
	if (over > 0.0f)
	{
		// if(!h.gh_taut)
		if (!QI (E (h)->gh_taut))
		{
			// VR_Grapple_Taut(h, xHand, -closing);
			qc::VR_Grapple_Taut (self, h, xHand, 0.0f - closing);
		}
		// h.gh_taut = TRUE;
		h.set (&qfields::gh_taut, 1.0f);
		// want = max(want, min(GH_HOLD_SPEED, over * 8));
		want = qbi::max_ (want, qbi::min_ (qk::GH_HOLD_SPEED, over * 8.0f));
		// else if(d < h.gh_len)
	}
	else if (d < E (h)->gh_len)
	{
		// h.gh_taut = FALSE;
		h.set (&qfields::gh_taut, 0.0f);
	}
	// if(VR_Grapple_HoldBack(h, over, t.velocity * n))
	if (qc::VR_Grapple_HoldBack (h, over, qdot (E (t)->velocity, n)) != 0.0f)
	{
		// return;
		return;
	}
	// if(cvar_hget(cvarh_vr_grapple_test_stuck))
	if (qbi::cvar_hget (G->cvarh_vr_grapple_test_stuck) != 0.0f)
	{
		// physicsdamp(t, '0 0 0', 0, 0, 0, '0 0 0');
		bi::physicsdamp (Ent (t), glm::vec3 (0.0f, 0.0f, 0.0f), 0.0f, 0.0f, 0.0f, glm::vec3 (0.0f, 0.0f, 0.0f));
		// return;
		return;
	}
	// VR_Grapple_LoadMotion(h, t);
	qc::VR_Grapple_LoadMotion (self, h, Ent (t));
	// if((over > 0 && !xReeling) || (xReeling && want > 0 && d > shortest + 1))
	if (((over > 0.0f) && !xReeling) || ((xReeling && (want > 0.0f)) && d > (shortest + 1.0f)))
	{
		// VR_Grapple_Tow(h, xHand, n);
		qc::VR_Grapple_Tow (self, h, xHand, n);
	}
	// closing = (t.velocity - self.velocity) * n;
	closing = qdot (E (t)->velocity - self->velocity, n);
	// if(want > 0 && closing < want) // (a slack rope pulls nothing: going away from it doesn't drag it along)
	if ((want > 0.0f) && (closing < want))
	{
		// float absWant = want + self.velocity * n;
		absWant = want + qdot (self->velocity, n);
		// if(absWant > 0)
		if (absWant > 0.0f)
		{
			// VR_Grapple_PullProp(t, at, n * absWant);
			qc::VR_Grapple_PullProp (Ent (t), at, n * absWant);
		}
		// else if(xReeling && closing > want + 40)
	}
	else
	{
		if (xReeling && (closing > (want + 40.0f)))
		{
			// t.velocity = t.velocity - n * (closing - want);
			Ent (t).set (&qfields::velocity, E (t)->velocity - (n * (closing - want)));
			// else if(h.gh_len <= shortest + 1 && d <= h.gh_len + GH_HOLD_SLACK && h.gh_payout <= 0)
		}
		else
		{
			if ((E (h)->gh_len <= (shortest + 1.0f)) && (d <= (E (h)->gh_len + qk::GH_HOLD_SLACK)) &&
			    (E (h)->gh_payout <= 0.0f))
			{
				// t.velocity = t.velocity + (self.velocity - t.velocity) * min(1, 3 * frametime);
				Ent (t).set (&qfields::velocity,
				             E (t)->velocity + ((self->velocity - E (t)->velocity) * qbi::min_ (1.0f, 3.0f * G->frametime)));
			}
			// if(xReeling)
		}
	}
	if (xReeling != 0.0f)
	{
		// float load = min(1, h.gh_mass / max(1, cvar_hget(cvarh_vr_grapple_prop_anchor)));
		load = qbi::min_ (1.0f, E (h)->gh_mass / qbi::max_ (1.0f, qbi::cvar_hget (G->cvarh_vr_grapple_prop_anchor)));
		// float moving = FALSE; // (not `x = a || b`: see the fteqcc notes)
		moving = 0.0f;
		// if(closing > 20 || d < shortest + 8)
		if (closing > 20.0f || d < (shortest + 8.0f))
		{
			// moving = TRUE;
			moving = 1.0f;
		}
		// VR_Grapple_ReelFeel(h, xHand, 0.2 + 0.8 * load, moving);
		qc::VR_Grapple_ReelFeel (self, h, xHand, 0.200000003f + (0.800000012f * load), moving);
		// VR_Grapple_Log(h, xHand, d, closing, sprintf("%s (%.1f kg)", t.classname != string_null ? t.classname : t.model,
		// h.gh_mass));
		bi::sprintf (qstr::s_1f_kg,
		             QI (QCPP_SNE (E (t)->classname, G->string_null)) ? E (t)->classname.id () : E (t)->model.id (),
		             E (h)->gh_mass);
		qc::VR_Grapple_Log (h, xHand, d, closing, game::Str (QI (F (OFS_RETURN))));
	}
	// };
}

// vr_grapple.qc:2210
void VR_Grapple_ServiceMonster (Ent h, float xHand, float xReeling)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Grapple_ServiceMonster);
	const Ent self = game::self ();
	float t1;
	float d, apart, shortest, closing, want, over, load, moving;
	int m;
	glm::vec3 toP, n;
	// entity m = h.enemy;
	m = E (h)->enemy.ofs ();
	// vector toP = gr_pb - VR_Grapple_HookPoint(h); // the rope: from the hook on it to your body (its first corner)
	QSETV (OFS_RETURN, qc::VR_Grapple_HookPoint (h));
	toP = G->gr_pb - QV (OFS_RETURN);
	// float d = vlen(toP);
	d = qbi::vlen (toP);
	// if(d < 0.5)
	if (d < 0.5f)
	{
		// return;
		return;
	}
	// vector n = toP * (1 / d);
	n = toP * (1.0f / d);
	// d = d + gr_bb;
	d = d + G->gr_bb;
	// float apart = 24;
	apart = 24.0f;
	// float shortest = max(0, cvar_hget(cvarh_vr_grapple_min_length)) + apart;
	shortest = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_grapple_min_length)) + apart;
	// float closing = (m.velocity - self.velocity) * n;
	closing = qdot (E (m)->velocity - self->velocity, n);
	// float want = 0;
	want = 0.0f;
	// if(xReeling)
	if (xReeling != 0.0f)
	{
		// VR_Grapple_Stamina(h);
		qc::VR_Grapple_Stamina (self, h);
		// want = grapplereel(h, d, shortest);
		want = bi::grapplereel (h, d, shortest);
		// if(h.gh_class == GH_SMALL && cvar_hget(cvarh_vr_grapple_stagger) && time >= h.gh_stagger_at && want > 40)
		if ((E (h)->gh_class == qk::GH_SMALL && qbi::cvar_hget (G->cvarh_vr_grapple_stagger)) &&
		    G->time >= E (h)->gh_stagger_at && (want > 40.0f))
		{
			// VR_Grapple_Stagger(m);
			qc::VR_Grapple_Stagger (Ent (m));
			// h.gh_stagger_at = time + 1;
			t1 = QF (QCPP_ADDRESS (h, fld::gh_stagger_at, 159333));
			QCPP_STOREP (QI (t1), QI (G->time + 1.0f));
		}
		// float over = d - h.gh_len - GH_HOLD_SLACK;
	}
	over = (d - E (h)->gh_len) - qk::GH_HOLD_SLACK;
	// if(over > 0)
	if (over > 0.0f)
	{
		// if(!h.gh_taut)
		if (!QI (E (h)->gh_taut))
		{
			// VR_Grapple_Taut(h, xHand, -closing);
			qc::VR_Grapple_Taut (self, h, xHand, 0.0f - closing);
		}
		// h.gh_taut = TRUE;
		h.set (&qfields::gh_taut, 1.0f);
		// want = max(want, min(GH_HOLD_SPEED, over * 6));
		want = qbi::max_ (want, qbi::min_ (qk::GH_HOLD_SPEED, over * 6.0f));
		// else if(d < h.gh_len)
	}
	else if (d < E (h)->gh_len)
	{
		// h.gh_taut = FALSE;
		h.set (&qfields::gh_taut, 0.0f);
	}
	// if(VR_Grapple_HoldBack(h, over, m.velocity * n))
	if (qc::VR_Grapple_HoldBack (h, over, qdot (E (m)->velocity, n)) != 0.0f)
	{
		// return;
		return;
	}
	// if(want > 1)
	if (want > 1.0f)
	{
		// VR_Grapple_MoveMonster(h, m, n, want);
		qc::VR_Grapple_MoveMonster (h, Ent (m), n, want);
		// else if(xReeling && d <= shortest + 4 && !(m.flags & (FL_FLY | FL_SWIM)))
	}
	else
	{
		if (xReeling && (d <= (shortest + 4.0f)) && !(float)((int)E (m)->flags & (int)3.0f))
		{
			// m.velocity_x = 0;
			QSETF (m, fld::velocity, 159391, 0.0f);
			// m.velocity_y = 0;
			QSETF (m, fld::velocity_y, 159393, 0.0f);
			// if(m.vr_shove != world)
			if (E (m)->vr_shove != G->world)
			{
				// m.vr_shove.speed = 0;
				t1 = QF (QCPP_ADDRESS (E (m)->vr_shove, fld::speed, 159399));
				QCPP_STOREP (QI (t1), I (616));
			}
			// if(xReeling)
		}
	}
	if (xReeling != 0.0f)
	{
		// float load = 0.45;
		load = 0.449999988f;
		// if(h.gh_class == GH_MEDIUM)
		if (E (h)->gh_class == qk::GH_MEDIUM)
		{
			// load = 0.85;
			load = 0.850000024f;
		}
		// float moving = FALSE;
		moving = 0.0f;
		// if(closing > 20 || d < shortest + 8)
		if (closing > 20.0f || d < (shortest + 8.0f))
		{
			// moving = TRUE;
			moving = 1.0f;
		}
		// VR_Grapple_ReelFeel(h, xHand, load, moving);
		qc::VR_Grapple_ReelFeel (self, h, xHand, load, moving);
		// VR_Grapple_Log(h, xHand, d, closing, sprintf("%s (%s, %.0f kg)", m.classname, h.gh_class == GH_SMALL ? "small" :
		// "medium", h.gh_mass));
		bi::sprintf (qstr::s_s_0f_kg,
		             E (m)->classname.bits (),
		             E (h)->gh_class == qk::GH_SMALL ? qstr::small_.id () : qstr::medium.id (),
		             E (h)->gh_mass);
		qc::VR_Grapple_Log (h, xHand, d, closing, game::Str (QI (F (OFS_RETURN))));
	}
	// };
}

// vr_grapple.qc:2290
void VR_Grapple_ServiceAnchor (Ent h, float xHand, float xReeling)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Grapple_ServiceAnchor);
	float t91, t92;
	float shortest, rope, o, moving, t0, t1;
	int t;
	glm::vec3 at, spray, v0;
	// vector at = gr_pa; // (the rope's first corner from you: the hook, nothing in the way)
	at = G->gr_pa;
	// if(VR_Grapple_Debug() >= 3)
	if (qc::VR_Grapple_Debug () >= 3.0f)
	{
		// vlen(at - self.origin), gr_ba, gr_path, h.gh_len, self.origin));
		bi::dprint (bi::sprintf (qstr::grapple_anchor_corner_v_1f_away,
		                         at,
		                         qbi::vlen (at - E (G->self)->origin),
		                         G->gr_ba,
		                         G->gr_path,
		                         E (h)->gh_len,
		                         E (G->self)->origin));
	}
	// float shortest = max(0, cvar_hget(cvarh_vr_grapple_min_length));
	shortest = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_grapple_min_length));
	// if((self.vr_movetakes & 2) && self.vr_movegrapple == world)
	if ((float)((int)E (G->self)->vr_movetakes & (int)2.0f) && (E (G->self)->vr_movegrapple == G->world))
	{
		// float rope = 0;
		rope = 0.0f;
		// if(xHand >= 0)
		if (xHand >= 0.0f)
		{
			// rope = 1 + xHand + 4 * (xHand + 1);
			rope = (1.0f + xHand) + (4.0f * (xHand + 1.0f));
			// float o = VR_Grapple_OtherDriver(xHand);
			o = qc::VR_Grapple_OtherDriver (xHand);
			// if(o >= 0)
			if (o >= 0.0f)
			{
				// rope = rope + 1 + o;
				rope = (rope + 1.0f) + o;
			}
			// self.vr_movegrapple = h;
		}
		game::self ().set (&qfields::vr_movegrapple, h);
		// self.vr_movegrapple_at = at;
		game::self ().set (&qfields::vr_movegrapple_at, at);
		// self.vr_movegrapple_rope_x = gr_ba;
		QSETF (G->self, fld::vr_movegrapple_rope_x, 159488, G->gr_ba);
		// self.vr_movegrapple_rope_y = shortest;
		QSETF (G->self, fld::vr_movegrapple_rope_y, 159490, shortest);
		// self.vr_movegrapple_rope_z = rope;
		QSETF (G->self, fld::vr_movegrapple_rope_z, 159492, rope);
		// else
		// grapplehold(h, xHand, at, gr_ba, xReeling, shortest);
	}
	else
	{
		bi::grapplehold (h, xHand, at, G->gr_ba, xReeling, shortest);
		// if(vlen(at - self.origin) + gr_ba - h.gh_len > GH_SNAP_OVER)
	}
	t91 = qbi::vlen (at - E (G->self)->origin);
	t1 = E (h)->gh_len;
	if (((t91 + G->gr_ba) - t1) > qk::GH_SNAP_OVER)
	{
		// VR_Grapple_Loosen(h, "the rope overstretched"); // (the last resort: carried away where the rope couldn't hold you)
		qc::VR_Grapple_Loosen (h, qstr::the_rope_overstretched);
		// return;
		return;
	}
	// if(xReeling)
	if (xReeling != 0.0f)
	{
		// float moving = FALSE;
		moving = 0.0f;
		// if(self.velocity * normalize(at - self.origin) > 20 ||
		t0 = qdot (E (G->self)->velocity, qbi::normalize (at - E (G->self)->origin));
		t0 = t0 > 20.0f;
		if (!QI (t0))
		{
			// vlen(at - self.origin) < max(0, cvar_hget(cvarh_vr_grapple_min_length)) + 8)
			t1 = qbi::vlen (at - E (G->self)->origin);
			t1 = t1 < (qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_grapple_min_length)) + 8.0f);
		}
		if (t0 || t1)
		{
			// moving = TRUE;
			moving = 1.0f;
		}
		// VR_Grapple_ReelFeel(h, xHand, 0.6, moving);
		qc::VR_Grapple_ReelFeel (game::self (), h, xHand, 0.600000024f, moving);
		// VR_Grapple_Log(h, xHand, vlen(at - self.origin), self.velocity * normalize(at - self.origin), "you");
		t92 = qbi::vlen (at - E (G->self)->origin);
		v0 = E (G->self)->velocity;
		t0 = t92;
		t1 = qdot (v0, qbi::normalize (at - E (G->self)->origin));
		qc::VR_Grapple_Log (h, xHand, t0, t1, qstr::you);
	}
	// entity t = h.enemy;
	t = E (h)->enemy.ofs ();
	// if(t.classname == "player" && time >= h.gh_hurt_at)
	if (QCPP_SEQ (E (t)->classname, qstr::player) && (G->time >= E (h)->gh_hurt_at))
	{
		// h.gh_hurt_at = time + 0.1;
		h.set (&qfields::gh_hurt_at, G->time + 0.100000001f);
		// sound(h, CHAN_WEAPON, "pendulum/hit.wav", 1, ATTN_NORM);
		qc::sound (h, qk::CHAN_WEAPON, qstr::pendulum_hit_wav, 1.0f, qk::ATTN_NORM);
		// T_Damage(t, h, self, 1);
		qc::T_Damage (Ent (t), h, G->self, 1.0f);
		// spray_x = 100 * crandom();
		spray.x = 100.0f * qc::crandom ();
		// spray_y = 100 * crandom();
		spray.y = 100.0f * qc::crandom ();
		// spray_z = 100 * crandom() + 50;
		spray.z = (100.0f * qc::crandom ()) + 50.0f;
		// VR_HitBlood(t, h.origin, spray, 20);
		qc::VR_HitBlood (Ent (t), E (h)->origin, spray, 20.0f);
	}
	// };
}

// vr_grapple.qc:2363
void VR_Grapple_PullAlong (Ent t, glm::vec3 xAt, glm::vec3 xDir, float xSpeed)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Grapple_PullAlong);
	float along, t0;
	// float along = t.velocity * xDir;
	along = qdot (E (t)->velocity, xDir);
	// if(along >= xSpeed)
	if (along >= xSpeed)
	{
		// return;
		return;
	}
	// if(xSpeed > 0.5 && physicspush(t, xAt, xDir * xSpeed))
	t0 = xSpeed > 0.5f;
	if (QI (t0))
	{
		bi::physicspush (t, xAt, xDir * xSpeed);
	}
	if (t0 && F (OFS_RETURN))
	{
		// return;
		return;
	}
	// t.velocity = t.velocity + xDir * (xSpeed - along);
	t.set (&qfields::velocity, E (t)->velocity + (xDir * (xSpeed - along)));
	// t.flags = t.flags - (t.flags & FL_ONGROUND);
	t.set (&qfields::flags, E (t)->flags - (float)((int)E (t)->flags & (int)qk::FL_ONGROUND));
	// };
}

// vr_grapple.qc:2381
void VR_Grapple_HoldTwo (Ent h, Ent a, glm::vec3 xA, float xShareA, Ent b, glm::vec3 xB, float xShareB)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Grapple_HoldTwo);
	float d, over, closing, want, deficit, t0;
	glm::vec3 n, nb;
	// float d = gr_path;
	d = G->gr_path;
	// if(d < 0.5)
	if (d < 0.5f)
	{
		// return;
		return;
	}
	// if(xShareA <= 0 && xShareB <= 0)
	if ((xShareA <= 0.0f) && (xShareB <= 0.0f))
	{
		// h.gh_len = min(VR_Grapple_MaxLen(), max(h.gh_len, d));
		t0 = qc::VR_Grapple_MaxLen ();
		h.set (&qfields::gh_len, qbi::min_ (t0, qbi::max_ (E (h)->gh_len, d)));
		// return;
		return;
	}
	// vector n = normalize(gr_pa - xA);
	n = qbi::normalize (G->gr_pa - xA);
	// vector nb = normalize(gr_pb - xB);
	nb = qbi::normalize (G->gr_pb - xB);
	// float over = d - h.gh_len - GH_HOLD_SLACK;
	over = (d - E (h)->gh_len) - qk::GH_HOLD_SLACK;
	// if(over <= 0)
	if (over <= 0.0f)
	{
		// if(d < h.gh_len)
		if (d < E (h)->gh_len)
		{
			// h.gh_taut = FALSE;
			h.set (&qfields::gh_taut, 0.0f);
		}
		// return;
		return;
	}
	// float closing = a.velocity * n + b.velocity * nb;
	t0 = qdot (E (a)->velocity, n);
	closing = t0 + qdot (E (b)->velocity, nb);
	// if(!h.gh_taut && closing < -120)
	if ((!E (h)->gh_taut) && (closing < -120.0f))
	{
		// sound(h, CHAN_AUTO, "vr/grapple_taut.wav", 0.35 + 0.65 * min(1, (-closing - 120) / 500), ATTN_NORM);
		qc::sound (h,
		           qk::CHAN_AUTO,
		           qstr::vr_grapple_taut_wav,
		           0.349999994f + (0.649999976f * qbi::min_ (1.0f, ((0.0f - closing) - 120.0f) / 500.0f)),
		           1.0f);
	}
	// h.gh_taut = TRUE;
	h.set (&qfields::gh_taut, 1.0f);
	// float want = min(GH_HOLD_SPEED, over * 8);
	want = qbi::min_ (qk::GH_HOLD_SPEED, over * 8.0f);
	// if(closing >= want)
	if (closing >= want)
	{
		// return;
		return;
	}
	// float deficit = want - closing;
	deficit = want - closing;
	// if(xShareA > 0)
	if (xShareA > 0.0f)
	{
		// VR_Grapple_PullAlong(a, xA, n, a.velocity * n + deficit * xShareA);
		qc::VR_Grapple_PullAlong (a, xA, n, qdot (E (a)->velocity, n) + (deficit * xShareA));
	}
	// if(xShareB > 0)
	if (xShareB > 0.0f)
	{
		// VR_Grapple_PullAlong(b, xB, nb, b.velocity * nb + deficit * xShareB);
		qc::VR_Grapple_PullAlong (b, xB, nb, qdot (E (b)->velocity, nb) + (deficit * xShareB));
	}
	// };
}

// vr_grapple.qc:2430
void VR_Grapple_ServiceLying (Ent h)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Grapple_ServiceLying);
	float t93, t97;
	float t1 = F (77510); // (read before written on a path: the VM's slot)
	float gm, gShare, tm, slack;
	int g_, t, t0;
	glm::vec3 at;
	// entity g = gg_ent;
	g_ = G->gg_ent.ofs ();
	// g.frame = 2; // (the hook out of it)
	Ent (g_).set (&qfields::frame, 2.0f);
	// float gm = max(0.1, VR_Thrown_Mass(g));
	gm = qbi::max_ (0.100000001f, qc::VR_Thrown_Mass (Ent (g_)));
	// float gShare = 1;
	gShare = 1.0f;
	// if(!VR_Grapple_Movable(g))
	if (!QI (qc::VR_Grapple_Movable (Ent (g_))))
	{
		// gShare = 0;
		gShare = 0.0f;
	}
	// entity t = h.enemy;
	t = E (h)->enemy.ofs ();
	// vector at = h.origin;
	at = E (h)->origin;
	// if(h.gh_state == GS_BITTEN)
	if (E (h)->gh_state == qk::GS_BITTEN)
	{
		// at = VR_Grapple_HookPoint(h);
		at = qc::VR_Grapple_HookPoint (h);
		// setorigin(h, at);
		bi::setorigin (h, at);
		// else if(h.gh_state == GS_LOOSE)
	}
	else if (E (h)->gh_state == qk::GS_LOOSE)
	{
		// at = VR_Grapple_HookPoint(h); // (its tail)
		at = qc::VR_Grapple_HookPoint (h);
	}
	// if(gg_moved)
	if (G->gg_moved != 0.0f)
	{
		// if(VR_Grapple_Debug() && h.gh_body_extra > 0)
		if (qc::VR_Grapple_Debug () && (E (h)->gh_body_extra > 0.0f))
		{
			// max(0, h.gh_len - h.gh_body_extra)));
			bi::dprint (bi::sprintf (qstr::grapple_hook_g_s_rope_from,
			                         E (h)->gh_tag,
			                         E (h)->gh_len,
			                         qbi::max_ (0.0f, E (h)->gh_len - E (h)->gh_body_extra)));
		}
		// h.gh_len = max(0, h.gh_len - h.gh_body_extra);
		t1 = E (h)->gh_body_extra;
		h.set (&qfields::gh_len, qbi::max_ (0.0f, E (h)->gh_len - t1));
		// h.gh_body_extra = 0;
		h.set (&qfields::gh_body_extra, 0.0f);
		// h.gh_len = min(VR_Grapple_MaxLen(), max(h.gh_len, vlen(at - gg_at)));
		t93 = qc::VR_Grapple_MaxLen ();
		h.set (&qfields::gh_len, qbi::min_ (t93, qbi::max_ (E (h)->gh_len, qbi::vlen (at - G->gg_at))));
	}
	// if(h.gh_state == GS_FLYING && vlen(h.origin - gg_at) >= VR_Grapple_MaxLen())
	t0 = QI (E (h)->gh_state == qk::GS_FLYING);
	if (t0)
	{
		t1 = qbi::vlen (E (h)->origin - G->gg_at);
		t1 = t1 >= qc::VR_Grapple_MaxLen ();
	}
	if (QF (t0) && t1)
	{
		// VR_Grapple_Free(h, "the rope's end", FALSE); // (it goes no farther)
		qc::VR_Grapple_Free (h, qstr::the_rope_s_end, 0.0f);
	}
	// if(h.gh_state == GS_FLYING)
	if (E (h)->gh_state == qk::GS_FLYING)
	{
		// h.gh_len = min(VR_Grapple_MaxLen(), vlen(h.origin - gg_at)); // (paying out behind it)
		t97 = qc::VR_Grapple_MaxLen ();
		h.set (&qfields::gh_len, qbi::min_ (t97, qbi::vlen (E (h)->origin - G->gg_at)));
		// GrappleTrail(h, h.origin, 0);
		qc::GrappleTrail (h, E (h)->origin, 0.0f);
		// return;
		return;
	}
	// VR_Grapple_RopeShape(h);
	qc::VR_Grapple_RopeShape (h);
	// VR_Grapple_Settle(g);
	qc::VR_Grapple_Settle (Ent (g_));
	// if(h.gh_state == GS_LOOSE)
	if (E (h)->gh_state == qk::GS_LOOSE)
	{
		// VR_Grapple_Settle(h);
		qc::VR_Grapple_Settle (h);
		// else if(h.gh_state == GS_BITTEN && h.gh_kind == GH_PROP)
	}
	else
	{
		if ((E (h)->gh_state == qk::GS_BITTEN) && (E (h)->gh_kind == qk::GH_PROP))
		{
			// VR_Grapple_Settle(t);
			qc::VR_Grapple_Settle (Ent (t));
		}
		// if(h.gh_state == GS_BITTEN && h.gh_kind == GH_PROP && VR_Grapple_Movable(t))
	}
	if ((E (h)->gh_state == qk::GS_BITTEN) && (E (h)->gh_kind == qk::GH_PROP) && qc::VR_Grapple_Movable (Ent (t)))
	{
		// float tm = max(0.05, h.gh_mass);
		tm = qbi::max_ (0.0500000007f, E (h)->gh_mass);
		// VR_Grapple_HoldTwo(h, g, gg_at, gShare * tm / (gm + tm), t, at, gm / (gm + tm));
		qc::VR_Grapple_HoldTwo (h, Ent (g_), G->gg_at, (gShare * tm) / (gm + tm), Ent (t), at, gm / (gm + tm));
		// else if(h.gh_state == GS_LOOSE && VR_Grapple_Movable(h))
	}
	else
	{
		if ((E (h)->gh_state == qk::GS_LOOSE) && qc::VR_Grapple_Movable (h))
		{
			// VR_Grapple_HoldTwo(h, g, gg_at, gShare * GH_HOOK_MASS / (gm + GH_HOOK_MASS), h, at, gm / (gm + GH_HOOK_MASS));
			qc::VR_Grapple_HoldTwo (h,
			                        Ent (g_),
			                        G->gg_at,
			                        (gShare * qk::GH_HOOK_MASS) / (gm + qk::GH_HOOK_MASS),
			                        h,
			                        at,
			                        gm / (gm + qk::GH_HOOK_MASS));
			// else
			// VR_Grapple_HoldTwo(h, g, gg_at, gShare, t, at, 0);
		}
		else
		{
			qc::VR_Grapple_HoldTwo (h, Ent (g_), G->gg_at, gShare, Ent (t), at, 0.0f);
			// float slack = 0;
		}
	}
	slack = 0.0f;
	// if(h.gh_len > 1)
	if (E (h)->gh_len > 1.0f)
	{
		// slack = max(0, h.gh_len - gr_path) / h.gh_len;
		slack = qbi::max_ (0.0f, E (h)->gh_len - G->gr_path) / E (h)->gh_len;
	}
	// GrappleTrail(h, at, slack);
	qc::GrappleTrail (h, at, slack);
	// if(VR_Grapple_Debug() >= 2 && time >= h.gh_log_at)
	if ((qc::VR_Grapple_Debug () >= 2.0f) && (G->time >= E (h)->gh_log_at))
	{
		// h.gh_log_at = time + 0.25;
		h.set (&qfields::gh_log_at, G->time + 0.25f);
		// h.gh_tag, VR_Grapple_StateName(h.gh_state), h.gh_len, vlen(at - gg_at), g.origin, g.velocity));
		t0 = QI (qc::VR_Grapple_StateName (E (h)->gh_state).bits ());
		bi::dprint (bi::sprintf (qstr::grapple_hook_g_s_holds_the,
		                         E (h)->gh_tag,
		                         t0,
		                         E (h)->gh_len,
		                         qbi::vlen (at - G->gg_at),
		                         E (g_)->origin,
		                         E (g_)->velocity));
	}
	// };
}

// vr_grapple.qc:2521
void VR_Grapple_ServiceRetract (Ent h, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Grapple_ServiceRetract);
	float t1 = F (77523); // (read before written on a path: the VM's slot)
	float d, fast, span, step, p, want, t0;
	glm::vec3 to, path, dir, was, ahead;
	// vector to = gg_at - h.origin;
	to = G->gg_at - E (h)->origin;
	// float d = vlen(to);
	d = qbi::vlen (to);
	// if(h.gh_retract_rope)
	if (E (h)->gh_retract_rope != 0.0f)
	{
		// roperetract(h, gg_at, h.origin, 1000000); // (nothing moved: the path from the gun round the corners)
		bi::roperetract (h, G->gg_at, E (h)->origin, 1000000.0f);
		// vector path = ropepivot(h, 2);
		path = bi::ropepivot (h, 2.0f);
		// d = path_z;
		d = path.z;
	}
	// float fast = max(100, cvar_hget(cvarh_vr_grapple_quick_speed));
	fast = qbi::max_ (100.0f, qbi::cvar_hget (G->cvarh_vr_grapple_quick_speed));
	// float span = max(0, cvar_hget(cvarh_vr_grapple_quick_time));
	span = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_grapple_quick_time));
	// float step = fast * frametime;
	step = fast * G->frametime;
	// if(span > 0)
	if (span > 0.0f)
	{
		// if(h.gh_retract_from <= 0)
		if (E (h)->gh_retract_from <= 0.0f)
		{
			// h.gh_retract_from = max(1, d);
			h.set (&qfields::gh_retract_from, qbi::max_ (1.0f, d));
			// h.gh_retract_span = max(span * min(1, sqrt(h.gh_retract_from / 256)), 1.5 * h.gh_retract_from / fast);
			t0 = span * qbi::min_ (1.0f, qbi::sqrt (E (h)->gh_retract_from / 256.0f));
			h.set (&qfields::gh_retract_span, qbi::max_ (t0, (1.5f * E (h)->gh_retract_from) / fast));
			// if(VR_Grapple_Debug())
			if (qc::VR_Grapple_Debug () != 0.0f)
			{
				// h.gh_retract_from, h.gh_retract_span));
				bi::dprint (bi::sprintf (qstr::grapple_hook_g_reeled_in_by,
				                         E (h)->gh_tag,
				                         E (h)->gh_retract_from,
				                         E (h)->gh_retract_span));
			}
			// float p = min(1, (time - h.gh_retract_at) / max(0.01, h.gh_retract_span));
		}
		p = qbi::min_ (1.0f, (G->time - E (h)->gh_retract_at) / qbi::max_ (0.00999999978f, E (h)->gh_retract_span));
		// float want = h.gh_retract_from * (1 - p * p * (3 - 2 * p));
		t1 = 1.0f - ((p * p) * (3.0f - (2.0f * p)));
		want = E (h)->gh_retract_from * t1;
		// step = max(0, d - want);
		step = qbi::max_ (0.0f, d - want);
		// if(p >= 1)
		if (p >= 1.0f)
		{
			// step = d;
			step = d;
		}
		// if(d <= step + 4 || time - h.gh_retract_at > max(GH_RETRACT_TIME, h.gh_retract_span + 1))
	}
	t0 = d <= (step + 4.0f);
	if (!QI (t0))
	{
		t1 = G->time - E (h)->gh_retract_at;
		t1 = t1 > qbi::max_ (qk::GH_RETRACT_TIME, E (h)->gh_retract_span + 1.0f);
	}
	if (t0 || t1)
	{
		// VR_Grapple_Home(h, "the quick release");
		qc::VR_Grapple_Home (h, qstr::the_quick_release);
		// return;
		return;
	}
	// vector dir = to * (1 / d);
	dir = to * (1.0f / d);
	// gr_sim = world;
	G->gr_sim = G->world;
	// if(h.gh_retract_rope)
	if (E (h)->gh_retract_rope != 0.0f)
	{
		// vector was = h.origin;
		was = E (h)->origin;
		// setorigin(h, roperetract(h, gg_at, h.origin, d - step));
		bi::setorigin (h, bi::roperetract (h, G->gg_at, E (h)->origin, d - step));
		// vector ahead = ropepivot(h, 1) - h.origin;
		bi::ropepivot (h, 1.0f);
		ahead = QV (OFS_RETURN) - E (h)->origin;
		// if(vlen(ahead) < 0.5)
		if (qbi::vlen (ahead) < 0.5f)
		{
			// ahead = h.origin - was;
			ahead = E (h)->origin - was;
		}
		// if(vlen(ahead) > 0.01)
		if (qbi::vlen (ahead) > 0.00999999978f)
		{
			// dir = normalize(ahead);
			dir = qbi::normalize (ahead);
		}
		// gr_sim = h; // (its corners sent as they go)
		G->gr_sim = h;
		// if(VR_Grapple_Debug() >= 2)
		if (qc::VR_Grapple_Debug () >= 2.0f)
		{
			// dprint(sprintf("grapple: hook %g reels in along its rope: %.1f units left, at %v\n", h.gh_tag, d - step,
			// h.origin));
			bi::dprint (bi::sprintf (qstr::grapple_hook_g_reels_in_along, E (h)->gh_tag, d - step, E (h)->origin));
		}
		// else
		// setorigin(h, h.origin + dir * step);
	}
	else
	{
		bi::setorigin (h, E (h)->origin + (dir * step));
		// h.angles = vectoangles('0 0 0' - dir);
	}
	h.set (&qfields::angles, bi::vectoangles (glm::vec3 (0.0f, 0.0f, 0.0f) - dir));
	// h.gh_len = d - step;
	h.set (&qfields::gh_len, d - step);
	// GrappleTrail(h, h.origin, 0);
	qc::GrappleTrail (h, E (h)->origin, 0.0f);
	// if(xHand >= 0 && span > 0)
	if ((xHand >= 0.0f) && (span > 0.0f))
	{
		// VR_Grapple_ReelFeel(h, xHand, 0.1, step > 0);
		qc::VR_Grapple_ReelFeel (game::self (), h, xHand, 0.100000001f, float (step > 0.0f));
	}
	// };
}

// vr_grapple.qc:2600
float VR_Grapple_OtherDriver (float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Grapple_OtherDriver);
	// if(getHookOut(1 - xHand))
	if (qc::getHookOut (game::self (), 1.0f - xHand) != 0.0f)
	{
		// return -1;
		return -1.0f;
	}
	// return 1 - xHand;
	return 1.0f - xHand;
}

// vr_grapple.qc:2610
float VR_Grapple_ReelHeld (Ent self, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Grapple_ReelHeld);
	float o;
	// if(VRGetEntSecondaryPressed(self, xHand))
	if (!((!(float)((int)self->vrbits0 &
	                (int)((1048576.0f * (xHand != qk::cVR_OffHand)) + (524288.0f * (xHand == qk::cVR_OffHand))))) != 0.0f))
	{
		// return TRUE;
		return 1.0f;
	}
	// float o = VR_Grapple_OtherDriver(xHand);
	o = qc::VR_Grapple_OtherDriver (xHand);
	// return o >= 0 && VRGetEntSecondaryPressed(self, o);
	return (o >= 0.0f) && !(!(float)((int)self->vrbits0 & (int)((1048576.0f * (o != 0.0f)) + (524288.0f * (o == 0.0f)))));
}

// vr_grapple.qc:2620
float VR_Grapple_UnreelHeld (Ent self, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Grapple_UnreelHeld);
	float o;
	// if(VRGetEntPrimaryPressed(self, xHand))
	if (!((!(float)((int)self->vrbits0 &
	                (int)((4194304.0f * (xHand != qk::cVR_OffHand)) + (2097152.0f * (xHand == qk::cVR_OffHand))))) != 0.0f))
	{
		// return TRUE;
		return 1.0f;
	}
	// float o = VR_Grapple_OtherDriver(xHand);
	o = qc::VR_Grapple_OtherDriver (xHand);
	// return o >= 0 && VRGetEntPrimaryPressed(self, o);
	return (o >= 0.0f) && !(!(float)((int)self->vrbits0 & (int)((4194304.0f * (o != 0.0f)) + (2097152.0f * (o == 0.0f)))));
}

// vr_grapple.qc:2632
float VR_Grapple_Buttons (Ent self, Ent h, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Grapple_Buttons);
	int t90;
	float reeling, unreeling;
	// float reeling = VR_Grapple_ReelHeld(xHand);
	reeling = qc::VR_Grapple_ReelHeld (self, xHand);
	// if(reeling && !h.gh_reel)
	if (reeling && !E (h)->gh_reel)
	{
		// h.gh_reel = time;
		h.set (&qfields::gh_reel, G->time);
		// h.gh_reel_from = h.gh_len;
		h.set (&qfields::gh_reel_from, E (h)->gh_len);
		// h.gh_sound_at = time;
		h.set (&qfields::gh_sound_at, G->time);
		// h.gh_haptic_at = time;
		h.set (&qfields::gh_haptic_at, G->time);
		// h.gh_log_at = time;
		h.set (&qfields::gh_log_at, G->time);
		// h.gh_log_d = 0;
		h.set (&qfields::gh_log_d, 0.0f);
		// h.gh_stagger_at = time;
		h.set (&qfields::gh_stagger_at, G->time);
		// if(VR_Grapple_Debug())
		if (qc::VR_Grapple_Debug () != 0.0f)
		{
			// VR_Grapple_StateName(h.gh_state)));
			t90 = qc::VR_Grapple_StateName (E (h)->gh_state).id ();
			bi::dprint (bi::sprintf (qstr::grapple_hand_g_reel_on_rope, xHand, E (h)->gh_len, QF (t90)));
		}
		// else if(!reeling && h.gh_reel)
	}
	else if ((!reeling) && E (h)->gh_reel)
	{
		// if(VR_Grapple_Debug())
		if (qc::VR_Grapple_Debug () != 0.0f)
		{
			// dprint(sprintf("grapple: hand %g reel off after %.2f s: rope %.0f -> %.0f\n", xHand, time - h.gh_reel,
			// h.gh_reel_from, h.gh_len));
			bi::dprint (bi::sprintf (qstr::grapple_hand_g_reel_off_after,
			                         xHand,
			                         G->time - E (h)->gh_reel,
			                         E (h)->gh_reel_from,
			                         E (h)->gh_len));
		}
		// h.gh_reel = 0;
		h.set (&qfields::gh_reel, 0.0f);
	}
	// float unreeling = VR_Grapple_UnreelButton(h, xHand, VR_Grapple_UnreelHeld(xHand), reeling);
	unreeling = qc::VR_Grapple_UnreelButton (self, h, xHand, qc::VR_Grapple_UnreelHeld (self, xHand), reeling);
	// VR_Grapple_Payout(h, unreeling, reeling);
	qc::VR_Grapple_Payout (h, unreeling, reeling);
	// if(unreeling && !h.gh_unreel)
	if (unreeling && !E (h)->gh_unreel)
	{
		// h.gh_unreel = time;
		h.set (&qfields::gh_unreel, G->time);
		// h.gh_unreel_from = h.gh_len;
		h.set (&qfields::gh_unreel_from, E (h)->gh_len);
		// h.gh_sound_at = time;
		h.set (&qfields::gh_sound_at, G->time);
		// h.gh_haptic_at = time;
		h.set (&qfields::gh_haptic_at, G->time);
		// h.gh_log_at = time;
		h.set (&qfields::gh_log_at, G->time);
		// if(VR_Grapple_Debug())
		if (qc::VR_Grapple_Debug () != 0.0f)
		{
			// dprint(sprintf("grapple: hand %g unreel on, rope %.0f\n", xHand, h.gh_len));
			bi::dprint (bi::sprintf (qstr::grapple_hand_g_unreel_on_rope, xHand, E (h)->gh_len));
		}
		// else if(!unreeling && h.gh_unreel && h.gh_payout <= 0)
	}
	else
	{
		if ((!unreeling) && E (h)->gh_unreel && (E (h)->gh_payout <= 0.0f))
		{
			// if(VR_Grapple_Debug())
			if (qc::VR_Grapple_Debug () != 0.0f)
			{
				// time - h.gh_unreel, h.gh_unreel_from, h.gh_len));
				bi::dprint (bi::sprintf (qstr::grapple_hand_g_unreel_off_braked,
				                         xHand,
				                         G->time - E (h)->gh_unreel,
				                         E (h)->gh_unreel_from,
				                         E (h)->gh_len));
			}
			// h.gh_unreel = 0;
			h.set (&qfields::gh_unreel, 0.0f);
		}
		// if(h.gh_payout > 0)
	}
	if (E (h)->gh_payout > 0.0f)
	{
		// VR_Grapple_Unwind(h, xHand, unreeling);
		qc::VR_Grapple_Unwind (self, h, xHand, unreeling);
	}
	// return reeling;
	return reeling;
}

// vr_grapple.qc:2697
float VR_Grapple_Trigger (Ent h, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Grapple_Trigger);
	const Ent self = game::self ();
	float t29 = F (80695); // (read before written on a path: the VM's slot)
	float trig, offs, o, t4, t28;
	// float trig = VRGetFireButtonPressed(xHand);
	trig = (self->button0 * (xHand != qk::cVR_OffHand)) + (self->button3 * (xHand == qk::cVR_OffHand));
	// if(gg_moved)
	if (G->gg_moved != 0.0f)
	{
		// h.gh_trig = trig;
		h.set (&qfields::gh_trig, trig);
		// h.gh_release_at = 0;
		h.set (&qfields::gh_release_at, 0.0f);
		// return FALSE;
		return 0.0f;
	}
	// float offs = cvar_hget(cvarh_vr_grapple_trigger_release) || !VR_Grapple_RopeMode() || !VRHandsTracked(self);
	offs = (qbi::cvar_hget (G->cvarh_vr_grapple_trigger_release) || !qc::VR_Grapple_RopeMode ()) ||
	       !(!(!(float)((int)self->vrbits0 & (int)qk::QVR_VRBITS0_HANDSTRACKED)));
	// if((h.gh_state != GS_FLYING && h.gh_state != GS_BITTEN) || !offs)
	if ((E (h)->gh_state != qk::GS_FLYING && E (h)->gh_state != qk::GS_BITTEN) || (!offs))
	{
		// h.gh_trig = trig;
		h.set (&qfields::gh_trig, trig);
		// h.gh_release_at = 0;
		h.set (&qfields::gh_release_at, 0.0f);
		// return FALSE;
		return 0.0f;
	}
	// if(trig)
	if (trig != 0.0f)
	{
		// h.gh_release_at = 0;
		h.set (&qfields::gh_release_at, 0.0f);
		// else if(h.gh_trig)
	}
	else if (E (h)->gh_trig != 0.0f)
	{
		// h.gh_release_at = time + max(0, cvar_hget(cvarh_vr_grapple_drop_grace));
		F (OFS_RETURN) = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_grapple_drop_grace));
		h.set (&qfields::gh_release_at, G->time + F (OFS_RETURN));
		// if(VR_Grapple_Debug())
		if (qc::VR_Grapple_Debug () != 0.0f)
		{
			// dprint(sprintf("grapple: hook %g: the trigger let go (%s)\n", h.gh_tag, VR_Grapple_StateName(h.gh_state)));
			I (OFS_RETURN) = qc::VR_Grapple_StateName (E (h)->gh_state).id ();
			bi::dprint (bi::sprintf (qstr::grapple_hook_g_the_trigger_let, E (h)->gh_tag, F (OFS_RETURN)));
		}
		// h.gh_trig = trig;
	}
	h.set (&qfields::gh_trig, trig);
	// if(h.gh_release_at)
	if (E (h)->gh_release_at != 0.0f)
	{
		// float o = 1 - xHand;
		o = 1.0f - xHand;
		// if((cvar_hget(cvarh_vr_weapon_grip_mode) != 1 && !vr_grip_sticky_test && !VRIsEntHandGrabbingBit(self, xHand)) ||
		t4 = ((bi::clientpref (self, G->cvarh_vr_weapon_grip_mode) != 1.0f) && (!G->vr_grip_sticky_test)) &&
		     !(((!(!(float)((int)self->vrbits0 & (int)qk::QVR_VRBITS0_MAINHAND_GRABBING))) * (xHand != qk::cVR_OffHand)) +
		       ((!(!(float)((int)self->vrbits0 & (int)qk::QVR_VRBITS0_OFFHAND_GRABBING))) * (xHand == qk::cVR_OffHand)));
		if (!QI (t4))
		{
			// (VRIsEntHandGrabbingBit(self, o) && VR_Hand_Free(self, o, VR_HANDFREE_GUNGRIP | VR_HANDFREE_LOCKED))) // (the hand-off's)
			t28 = ((!(!(float)((int)self->vrbits0 & (int)qk::VR_HANDFREE_GUNGRIP))) * (o != 0.0f)) +
			      ((!(!(float)((int)self->vrbits0 & (int)qk::QVR_VRBITS0_OFFHAND_GRABBING))) * (o == 0.0f));
			if (t28 != 0.0f)
			{
				F (OFS_RETURN) = qc::VR_Hand_Free (G->self, o, 12.0f);
			}
			t29 = t28 && F (OFS_RETURN);
		}
		if (t4 || t29)
		{
			// if(VR_Grapple_Debug())
			if (qc::VR_Grapple_Debug () != 0.0f)
			{
				// dprint(sprintf("grapple: hook %g stays in: the trigger let go with the gun (a drop or a pass)\n", h.gh_tag));
				bi::dprint (bi::sprintf (qstr::grapple_hook_g_stays_in_the, E (h)->gh_tag));
			}
			// h.gh_release_at = 0;
			h.set (&qfields::gh_release_at, 0.0f);
		}
		// if(h.gh_release_at && VR_Grapple_Debug() >= 3)
	}
	if (E (h)->gh_release_at && (qc::VR_Grapple_Debug () >= 3.0f))
	{
		// dprint(sprintf("grapple: hook %g release pending: %.3f, now %.3f\n", h.gh_tag, h.gh_release_at, time));
		bi::dprint (bi::sprintf (qstr::grapple_hook_g_release_pending_3f, E (h)->gh_tag, E (h)->gh_release_at, G->time));
	}
	// if(h.gh_release_at && time >= h.gh_release_at)
	if (E (h)->gh_release_at && (G->time >= E (h)->gh_release_at))
	{
		// h.gh_release_at = 0;
		h.set (&qfields::gh_release_at, 0.0f);
		// VR_Grapple_Free(h, "the trigger let go", TRUE);
		qc::VR_Grapple_Free (h, qstr::the_trigger_let_go, 1.0f);
		// return TRUE;
		return 1.0f;
	}
	// return FALSE;
	return 0.0f;
}

// vr_grapple.qc:2758
void VR_Grapple_ServiceHeld (Ent h, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Grapple_ServiceHeld);
	float t1 = F (77523); // (read before written on a path: the VM's slot)
	float reeling, d, home, yankAfter, slack, t0;
	int load;
	glm::vec3 hookfwd, at, loadAt, v0, v1;
	// if(xHand >= 0 && VR_Grapple_Trigger(h, xHand))
	t0 = xHand >= 0.0f;
	if (QI (t0))
	{
		F (OFS_RETURN) = qc::VR_Grapple_Trigger (h, xHand);
	}
	if (t0 && F (OFS_RETURN))
	{
		// if(!VR_Grapple_FindGun(h))
		t0 = qc::VR_Grapple_FindGun (h);
		if (!QI (t0))
		{
			// return;
			return;
		}
		// if(h.gh_state == GS_RETRACT)
	}
	if (E (h)->gh_state == qk::GS_RETRACT)
	{
		// VR_Grapple_ServiceRetract(h, xHand);
		qc::VR_Grapple_ServiceRetract (h, xHand);
		// return;
		return;
	}
	// vector hookfwd = '0 0 0';
	hookfwd = glm::vec3 (0.0f, 0.0f, 0.0f);
	// if(h.gh_state == GS_FLYING && vlen(h.origin - gg_at) >= VR_Grapple_MaxLen())
	t0 = E (h)->gh_state == qk::GS_FLYING;
	if (QI (t0))
	{
		t1 = qbi::vlen (E (h)->origin - G->gg_at);
		t1 = t1 >= qc::VR_Grapple_MaxLen ();
	}
	if (t0 && t1)
	{
		// VR_Grapple_Free(h, "the rope's end", FALSE); // (it goes no farther)
		qc::VR_Grapple_Free (h, qstr::the_rope_s_end, 0.0f);
	}
	// if(h.gh_state == GS_FLYING)
	if (E (h)->gh_state == qk::GS_FLYING)
	{
		// h.gh_len = min(VR_Grapple_MaxLen(), vlen(h.origin - gg_at)); // (paying out behind it)
		t0 = qc::VR_Grapple_MaxLen ();
		F (OFS_RETURN) = qbi::vlen (E (h)->origin - G->gg_at);
		F (OFS_RETURN) = qbi::min_ (t0, F (OFS_RETURN));
		h.set (&qfields::gh_len, F (OFS_RETURN));
		// if(!VR_Grapple_FlightProps(h))
		t0 = qc::VR_Grapple_FlightProps (h);
		if (!QI (t0))
		{
			// makevectors_mdl(h.angles);
			qc::makevectors_mdl (E (h)->angles);
			// GrappleTrail(h, h.origin - v_forward * GH_HOOK_BACK * VR_Grapple_HookScale(h), 0);
			v0 = E (h)->origin;
			v1 = G->v_forward * qk::GH_HOOK_BACK;
			v1 = v1 * qc::VR_Grapple_HookScale (h);
			qc::GrappleTrail (h, v0 - v1, 0.0f);
			// return;
			return;
		}
		// if(h.gh_state == GS_BITTEN)
	}
	if (E (h)->gh_state == qk::GS_BITTEN)
	{
		// if(VR_Grapple_TargetGone(h))
		t0 = qc::VR_Grapple_TargetGone (h) != 0.0f;
		if (QI (t0))
		{
			// VR_Grapple_Free(h, "what it bit is gone", FALSE);
			qc::VR_Grapple_Free (h, qstr::what_it_bit_is_gone, 0.0f);
			// else
			// setorigin(h, VR_Grapple_HookPoint(h));
		}
		else
		{
			bi::setorigin (h, qc::VR_Grapple_HookPoint (h));
			// makevectors_mdl(h.angles);
			qc::makevectors_mdl (E (h)->angles);
			// hookfwd = v_forward;
			hookfwd = G->v_forward;
			// vector at = VR_Grapple_HookPoint(h);
		}
	}
	at = qc::VR_Grapple_HookPoint (h);
	// VR_Grapple_RopeShape(h);
	qc::VR_Grapple_RopeShape (h);
	// h.gh_body_extra = 0;
	h.set (&qfields::gh_body_extra, 0.0f);
	// if(gg_player != world && h.gh_kind != GH_PROP)
	t0 = G->gg_player != G->world;
	if (QI (t0))
	{
		t1 = E (h)->gh_kind != qk::GH_PROP;
	}
	if (t0 && t1)
	{
		// h.gh_body_extra = max(0, vlen(gr_pa - gg_player.origin) - vlen(gr_pa - gg_at));
		t0 = qbi::vlen (G->gr_pa - E (G->gg_player)->origin);
		t0 = t0 - qbi::vlen (G->gr_pa - G->gg_at);
		h.set (&qfields::gh_body_extra, qbi::max_ (0.0f, t0));
	}
	// if(gg_moved)
	if (G->gg_moved != 0.0f)
	{
		// h.gh_len = min(VR_Grapple_MaxLen(), max(h.gh_len, max(gr_path, vlen(at - VR_Grapple_RopeEnd(h)))));
		t0 = qc::VR_Grapple_MaxLen ();
		F (OFS_RETURN) = qbi::vlen (at - qc::VR_Grapple_RopeEnd (h));
		F (OFS_RETURN) = qbi::max_ (G->gr_path, F (OFS_RETURN));
		F (OFS_RETURN) = qbi::max_ (E (h)->gh_len, F (OFS_RETURN));
		F (OFS_RETURN) = qbi::min_ (t0, F (OFS_RETURN));
		h.set (&qfields::gh_len, F (OFS_RETURN));
	}
	// if(h.gh_state == GS_BITTEN && xHand >= 0 && (!VR_Grapple_RopeMode() || !VRHandsTracked(self)))
	t1 = xHand >= 0.0f;
	t0 = (E (h)->gh_state == qk::GS_BITTEN) && t1;
	if (QI (t0))
	{
		t1 = !qc::VR_Grapple_RopeMode () || !(!(!(float)((int)E (G->self)->vrbits0 & (int)qk::QVR_VRBITS0_HANDSTRACKED)));
	}
	if (t0 && t1)
	{
		// if(VR_Grapple_Debug() >= 2 && time >= h.gh_log_at)
		t0 = qc::VR_Grapple_Debug () >= 2.0f;
		if (QI (t0))
		{
			t1 = G->time >= E (h)->gh_log_at;
		}
		if (t0 && t1)
		{
			// h.gh_log_at = time + 0.25;
			h.set (&qfields::gh_log_at, G->time + 0.25f);
			// dprint(sprintf("grapple: hand %g pulls you (Rogue's): %.0f away, at %v moving %v\n", xHand, vlen(at - self.origin),
			F (OFS_RETURN) = qbi::vlen (at - E (G->self)->origin);
			// self.origin, self.velocity));
			bi::dprint (bi::sprintf (qstr::grapple_hand_g_pulls_you_rogue,
			                         xHand,
			                         F (OFS_RETURN),
			                         E (G->self)->origin,
			                         E (G->self)->velocity));
		}
		// VR_Grapple_AutoPull(h, xHand);
		qc::VR_Grapple_AutoPull (game::self (), h, xHand);
		// GrappleTrail(h, at - hookfwd * GH_HOOK_BACK * VR_Grapple_HookScale(h), 0);
		v0 = hookfwd * qk::GH_HOOK_BACK;
		v0 = v0 * qc::VR_Grapple_HookScale (h);
		qc::GrappleTrail (h, at - v0, 0.0f);
		// return;
		return;
	}
	// float reeling = FALSE;
	reeling = 0.0f;
	// if(xHand >= 0)
	if (xHand >= 0.0f)
	{
		// reeling = VR_Grapple_Buttons(h, xHand);
		reeling = qc::VR_Grapple_Buttons (game::self (), h, xHand);
	}
	// if(h.gh_state == GS_LOOSE)
	if (E (h)->gh_state == qk::GS_LOOSE)
	{
		// float d = vlen(at - gg_at);
		d = qbi::vlen (at - G->gg_at);
		// float home = VR_Grapple_HookHome();
		home = qc::VR_Grapple_HookHome ();
		// if(!VR_Grapple_Movable(h))
		t0 = qc::VR_Grapple_Movable (h);
		if (!QI (t0))
		{
			// h.gh_len = min(VR_Grapple_MaxLen(), max(h.gh_len, gr_path));
			t0 = qc::VR_Grapple_MaxLen ();
			F (OFS_RETURN) = qbi::max_ (E (h)->gh_len, G->gr_path);
			F (OFS_RETURN) = qbi::min_ (t0, F (OFS_RETURN));
			h.set (&qfields::gh_len, F (OFS_RETURN));
			// else
			// VR_Grapple_ServiceProp(h, xHand, reeling);
		}
		else
		{
			qc::VR_Grapple_ServiceProp (h, xHand, reeling);
			// if(reeling && d <= home)
		}
		if (reeling && (d <= home))
		{
			// if(VR_Grapple_Debug())
			t0 = qc::VR_Grapple_Debug () != 0.0f;
			if (QI (t0))
			{
				// dprint(sprintf("grapple: hook %g reeled home %.1f units from the rope's end in the gun\n", h.gh_tag, d));
				bi::dprint (bi::sprintf (qstr::grapple_hook_g_reeled_home_1f, E (h)->gh_tag, d));
			}
			// VR_Grapple_Home(h, "reeled in");
			qc::VR_Grapple_Home (h, qstr::reeled_in);
			// return;
			return;
		}
		// if(reeling && h.gh_prev_d - d < 20 * frametime)
		t0 = reeling != 0.0f;
		if (QI (t0))
		{
			t1 = 20.0f * G->frametime;
			t0 = (E (h)->gh_prev_d - d) < t1;
		}
		if (reeling && t0)
		{
			// if(!h.gh_stall_at)
			if (!QI (E (h)->gh_stall_at))
			{
				// h.gh_stall_at = time;
				h.set (&qfields::gh_stall_at, G->time);
			}
			// if(d <= home + GH_HOME && time - h.gh_stall_at >= 0.05)
			t0 = d <= (home + qk::GH_HOME);
			if (QI (t0))
			{
				t1 = (G->time - E (h)->gh_stall_at) >= 0.0500000007f;
			}
			if (t0 && t1)
			{
				// if(VR_Grapple_Debug())
				t0 = qc::VR_Grapple_Debug () != 0.0f;
				if (QI (t0))
				{
					// h.gh_tag, d));
					bi::dprint (bi::sprintf (qstr::grapple_hook_g_reeled_home_1f_2, E (h)->gh_tag, d));
				}
				// h.gh_stall_at = 0;
				h.set (&qfields::gh_stall_at, 0.0f);
				// VR_Grapple_Home(h, "reeled in");
				qc::VR_Grapple_Home (h, qstr::reeled_in);
				// return;
				return;
			}
			// float yankAfter = GH_YANK_TIME;
			yankAfter = qk::GH_YANK_TIME;
			// if(d <= home + GH_NEAR_GUN)
			if (d <= (home + qk::GH_NEAR_GUN))
			{
				// yankAfter = 0.1;
				yankAfter = 0.100000001f;
			}
			// if(time - h.gh_stall_at >= yankAfter)
			if (!((G->time - E (h)->gh_stall_at) >= yankAfter))
				goto s160778;
			// h.gh_stall_at = 0;
			h.set (&qfields::gh_stall_at, 0.0f);
			// if(VR_Grapple_Debug())
			t0 = qc::VR_Grapple_Debug () != 0.0f;
			if (QI (t0))
			{
				// h.gh_tag, d, gr_path));
				bi::dprint (bi::sprintf (qstr::grapple_hook_g_stuck_1f_units, E (h)->gh_tag, d, G->gr_path));
			}
			// if(yankAfter < GH_YANK_TIME)
			if (yankAfter < qk::GH_YANK_TIME)
			{
				// VR_Grapple_Retract(h, "stopped short at the gun");
				qc::VR_Grapple_Retract (h, qstr::stopped_short_at_the_gun);
				// else
				// VR_Grapple_Retract(h, "the reel yanks it free");
			}
			else
			{
				qc::VR_Grapple_Retract (h, qstr::the_reel_yanks_it_free);
				// h.gh_prev_d = 0;
			}
			h.set (&qfields::gh_prev_d, 0.0f);
			// GrappleTrail(h, h.origin, 0);
			qc::GrappleTrail (h, E (h)->origin, 0.0f);
			// return;
			return;
		}
		// h.gh_stall_at = 0;
		h.set (&qfields::gh_stall_at, 0.0f);
		// h.gh_prev_d = d;
	s160778:
		h.set (&qfields::gh_prev_d, d);
		// else if(h.gh_kind == GH_PROP)
	}
	else if (E (h)->gh_kind == qk::GH_PROP)
	{
		// VR_Grapple_ServiceProp(h, xHand, reeling);
		qc::VR_Grapple_ServiceProp (h, xHand, reeling);
		// else if(h.gh_kind == GH_MONSTER)
	}
	else if (E (h)->gh_kind == qk::GH_MONSTER)
	{
		// VR_Grapple_ServiceMonster(h, xHand, reeling);
		qc::VR_Grapple_ServiceMonster (h, xHand, reeling);
		// else
		// VR_Grapple_ServiceAnchor(h, xHand, reeling);
	}
	else
	{
		qc::VR_Grapple_ServiceAnchor (h, xHand, reeling);
		// if(h.gh_state == GS_BITTEN && VR_Grapple_TargetGone(h))
	}
	if (E (h)->gh_state == qk::GS_BITTEN && qc::VR_Grapple_TargetGone (h))
	{
		// VR_Grapple_Free(h, "what it bit is gone", FALSE); // (a pickup reeled in, taken)
		qc::VR_Grapple_Free (h, qstr::what_it_bit_is_gone, 0.0f);
	}
	// at = VR_Grapple_HookPoint(h);
	at = qc::VR_Grapple_HookPoint (h);
	// if(VR_Grapple_Debug() >= 2 && !reeling && h.gh_payout <= 0 && time >= h.gh_log_at)
	t0 = qc::VR_Grapple_Debug () >= 2.0f;
	t1 = !reeling;
	t0 = t0 && t1;
	if (QI (t0))
	{
		t1 = E (h)->gh_payout <= 0.0f;
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		t1 = G->time >= E (h)->gh_log_at;
	}
	if (t0 && t1)
	{
		// h.gh_log_at = time + 0.25;
		h.set (&qfields::gh_log_at, G->time + 0.25f);
		// entity load = h.enemy;
		load = E (h)->enemy.ofs ();
		// vector loadAt = load.origin;
		loadAt = E (load)->origin;
		// if(h.gh_kind == GH_ANCHOR)
		if (E (h)->gh_kind == qk::GH_ANCHOR)
		{
			// load = self;
			load = G->self.ofs ();
			// loadAt = self.origin;
			loadAt = E (G->self)->origin;
		}
		// VR_Grapple_StateName(h.gh_state), h.gh_len, vlen(at - VR_Grapple_RopeEnd(h))));
		t0 = qc::VR_Grapple_StateName (E (h)->gh_state).bits ();
		F (OFS_RETURN) = qbi::vlen (at - qc::VR_Grapple_RopeEnd (h));
		bi::dprint (
		    bi::sprintf (qstr::grapple_hand_g_holds_hook_g, xHand, E (h)->gh_tag, t0, E (h)->gh_len, F (OFS_RETURN)));
		// dprint(sprintf("%s at %v moving %v\n", load.classname, loadAt, load.velocity));
		bi::dprint (bi::sprintf (qstr::s_at_v_moving_v_nl, E (load)->classname.bits (), loadAt, E (load)->velocity));
	}
	// float slack = 0;
	slack = 0.0f;
	// if(h.gh_len > 1)
	if (E (h)->gh_len > 1.0f)
	{
		// slack = max(0, h.gh_len - gr_path) / h.gh_len;
		slack = qbi::max_ (0.0f, E (h)->gh_len - G->gr_path) / E (h)->gh_len;
	}
	// GrappleTrail(h, at - hookfwd * GH_HOOK_BACK * VR_Grapple_HookScale(h), slack);
	v0 = hookfwd * qk::GH_HOOK_BACK;
	v0 = v0 * qc::VR_Grapple_HookScale (h);
	qc::GrappleTrail (h, at - v0, slack);
	// };
}

// vr_grapple.qc:2963
void VR_Grapple_Service (Ent h)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Grapple_Service);
	int t90;
	float t1;
	float found, moved;
	int where, holder;
	// if(h.gh_served == time)
	if (E (h)->gh_served == G->time)
	{
		// return;
		return;
	}
	// h.gh_served = time;
	h.set (&qfields::gh_served, G->time);
	// float found = VR_Grapple_FindGun(h);
	found = qc::VR_Grapple_FindGun (h);
	// float moved = gg_moved;
	moved = G->gg_moved;
	// if(gg_moved && VR_Grapple_Debug())
	if (G->gg_moved != 0.0f)
	{
		F (OFS_RETURN) = qc::VR_Grapple_Debug ();
	}
	if (G->gg_moved && F (OFS_RETURN))
	{
		// string where = "nowhere";
		where = qstr::nowhere.id ();
		// if(gg_where == GW_HAND)
		if (G->gg_where == qk::GW_HAND)
		{
			// where = gg_hand == cVR_OffHand ? "in the off hand" : "in the main hand";
			where = G->gg_hand == qk::cVR_OffHand ? qstr::in_the_off_hand.id () : qstr::in_the_main_hand.id ();
			// else if(gg_where == GW_HOLSTER)
		}
		else if (G->gg_where == qk::GW_HOLSTER)
		{
			// where = sprintf("in holster %g", gg_slot);
			where = bi::sprintf (qstr::in_holster_g, G->gg_slot).id ();
			// else if(gg_where == GW_PROP)
		}
		else if (G->gg_where == qk::GW_PROP)
		{
			// where = "lying about";
			where = qstr::lying_about.id ();
		}
		// VR_Grapple_StateName(h.gh_state), h.gh_len));
		t90 = qc::VR_Grapple_StateName (E (h)->gh_state).id ();
		bi::dprint (bi::sprintf (qstr::grapple_hook_g_s_gun_is, E (h)->gh_tag, where, QF (t90), E (h)->gh_len));
	}
	// if(found)
	if (found != 0.0f)
	{
		// VR_Grapple_Commit(h);
		qc::VR_Grapple_Commit (h);
		// entity holder = gg_player != world ? gg_player : h.owner;
		holder = G->gg_player != G->world ? G->gg_player.ofs () : E (h)->owner.ofs ();
		// if(h.gh_state == GS_BITTEN && h.gh_kind == GH_PROP && h.enemy != world && holder.classname == "player")
		if ((E (h)->gh_state == qk::GS_BITTEN) && (E (h)->gh_kind == qk::GH_PROP) && (E (h)->enemy != G->world) &&
		    QCPP_SEQ (E (holder)->classname, qstr::player))
		{
			// h.enemy.carry_letgo = holder;
			E (h)->enemy.set (&qfields::carry_letgo, Ent (holder));
			// h.enemy.carry_letgo_time = time;
			t1 = QF (QCPP_ADDRESS (E (h)->enemy, fld::carry_letgo_time, 160956));
			QCPP_STOREP (QI (t1), QI (G->time));
		}
		// if(!found)
	}
	if (!QI (found))
	{
		// if(!h.gh_lost_at)
		if (!QI (E (h)->gh_lost_at))
		{
			// h.gh_lost_at = time;
			h.set (&qfields::gh_lost_at, G->time);
		}
		// if(time - h.gh_lost_at >= GH_LOST_TIME)
		if ((G->time - E (h)->gh_lost_at) >= qk::GH_LOST_TIME)
		{
			// VR_Grapple_Home(h, "its gun is gone");
			qc::VR_Grapple_Home (h, qstr::its_gun_is_gone);
		}
		// return;
		return;
	}
	// if(gg_player != world)
	if (G->gg_player != G->world)
	{
		// if(gg_player.health <= 0 || gg_player.teleport_time > time)
		if ((E (G->gg_player)->health <= 0.0f) || (E (G->gg_player)->teleport_time > G->time))
		{
			// VR_Grapple_Home(h, "its holder died or was teleported");
			qc::VR_Grapple_Home (h, qstr::its_holder_died_or_was_teleported);
			// return;
			return;
		}
		// entity oldSelf = self;
		// self = gg_player;
		const SelfScope selfScope (G->gg_player);
		// if(gg_where == GW_HAND)
		if (G->gg_where == qk::GW_HAND)
		{
			// VR_Grapple_ServiceHeld(h, gg_hand);
			qc::VR_Grapple_ServiceHeld (h, G->gg_hand);
			// else
			// VR_Grapple_ServiceHeld(h, -1);
		}
		else
		{
			qc::VR_Grapple_ServiceHeld (h, -1.0f);
			// self = oldSelf;
		}
		// return;
		return;
	}
	// entity oldSelf2 = self;
	// self = h;
	const SelfScope selfScope2 (h);
	// if(h.gh_state == GS_RETRACT)
	if (E (h)->gh_state == qk::GS_RETRACT)
	{
		// VR_Grapple_ServiceRetract(h, -1);
		qc::VR_Grapple_ServiceRetract (h, -1.0f);
		// else
		// if(h.gh_state == GS_FLYING)
	}
	else
	{
		if (E (h)->gh_state == qk::GS_FLYING)
		{
			// VR_Grapple_FlightProps(h);
			qc::VR_Grapple_FlightProps (h);
			// else if(h.gh_state == GS_BITTEN && VR_Grapple_TargetGone(h))
		}
		else
		{
			if (E (h)->gh_state == qk::GS_BITTEN && qc::VR_Grapple_TargetGone (h))
			{
				// VR_Grapple_Free(h, "what it bit is gone", FALSE);
				qc::VR_Grapple_Free (h, qstr::what_it_bit_is_gone, 0.0f);
			}
			// if(VR_Grapple_FindGun(h))
		}
		if (qc::VR_Grapple_FindGun (h) != 0.0f)
		{
			// gg_moved = moved; // (the first FindGun above kept its place: this one's is where it was)
			G->gg_moved = moved;
			// VR_Grapple_ServiceLying(h);
			qc::VR_Grapple_ServiceLying (h);
		}
		// self = oldSelf2;
	}
	// };
}

// vr_grapple.qc:3062
void VR_Grapple_PlayerFrame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Grapple_PlayerFrame);
	const Ent self = game::self ();
	float hand, hooked, s;
	int h, h2;
	// VR_Grapple_Rearm(cVR_OffHand);
	qc::VR_Grapple_Rearm (self, qk::cVR_OffHand);
	// VR_Grapple_Rearm(cVR_MainHand);
	qc::VR_Grapple_Rearm (self, qk::cVR_MainHand);
	// float hand = cVR_OffHand;
	hand = qk::cVR_OffHand;
	// float hooked = FALSE; // (a hook holds the player from something that stays: the highlight log's swing)
	hooked = 0.0f;
	// while(hand <= cVR_MainHand)
	for (;;)
	{
		frame.loop ();
		if (!(hand <= qk::cVR_MainHand))
			break;
		// entity h = getHook(hand);
		h = qc::getHook (self, hand).ofs ();
		// if(h)
		if (h)
		{
			// if(VRGetWeaponFrame(hand) == 0)
			if (((self->weaponframe * (hand != qk::cVR_OffHand)) + (self->weaponframe2 * (hand == qk::cVR_OffHand))) == 0.0f)
			{
				// VRSetWeaponFrame(hand, 2); // (a gun taken with its hook out)
				qc::VRSetWeaponFrame (self, hand, 2.0f);
			}
			// VR_Grapple_Service(h);
			qc::VR_Grapple_Service (Ent (h));
			// if(h.gh_state == GS_BITTEN && h.gh_kind == GH_ANCHOR)
			if ((E (h)->gh_state == qk::GS_BITTEN) && (E (h)->gh_kind == qk::GH_ANCHOR))
			{
				// hooked = TRUE;
				hooked = 1.0f;
			}
			// hand = hand + 1;
		}
		hand = hand + 1.0f;
	}
	// }
	// VR_Highlight_SwingFrame(hooked);
	qc::VR_Highlight_SwingFrame (self, hooked);
	// float s = VR_Grapple_NextHolster(0);
	s = qc::VR_Grapple_NextHolster (0.0f);
	// while(s)
	for (;;)
	{
		frame.loop ();
		if (!(s != 0.0f))
			break;
		// if(VR_Grapple_HolsterWeapon(self, s) == WID_GRAPPLE)
		if (qc::VR_Grapple_HolsterWeapon (G->self, s) == WID_GRAPPLE)
		{
			// entity h2 = VR_Grapple_HookOf(VR_Grapple_TagOf(VR_Grapple_HolsterFlags(self, s)));
			h2 = qc::VR_Grapple_HookOf (qc::VR_Grapple_TagOf (qc::VR_Grapple_HolsterFlags (G->self, s))).ofs ();
			// if(h2)
			if (h2)
			{
				// VR_Grapple_Service(h2);
				qc::VR_Grapple_Service (Ent (h2));
			}
			// s = VR_Grapple_NextHolster(s);
		}
		s = qc::VR_Grapple_NextHolster (s);
	}
	// }
	// };
}

// vr_grapple.qc:3104
void VR_Grapple_GunFrames (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Grapple_GunFrames);
	float hand;
	// float hand = cVR_OffHand;
	hand = qk::cVR_OffHand;
	// while(hand <= cVR_MainHand)
	for (;;)
	{
		frame.loop ();
		if (!(hand <= qk::cVR_MainHand))
			break;
		// if(VRGetWeapon(hand) == WID_GRAPPLE && getHookOut(hand) && VRGetWeaponFrame(hand) == 0)
		if ((((self->weapon * (hand != qk::cVR_OffHand)) + (self->weapon2 * (hand == qk::cVR_OffHand))) == WID_GRAPPLE &&
		     qc::getHookOut (self, hand)) &&
		    ((self->weaponframe * (hand != qk::cVR_OffHand)) + (self->weaponframe2 * (hand == qk::cVR_OffHand))) == 0.0f)
		{
			// VRSetWeaponFrame(hand, 2);
			qc::VRSetWeaponFrame (self, hand, 2.0f);
		}
		// hand = hand + 1;
		hand = hand + 1.0f;
	}
	// }
	// };
}

// vr_grapple.qc:3119
void VR_Grapple_WorldFrame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Grapple_WorldFrame);
	float found;
	int h, next;
	// entity h = find(world, classname, "hook");
	h = bi::find (G->world, fld::classname, qstr::hook).ofs ();
	// while(h)
	for (;;)
	{
		frame.loop ();
		if (!h)
			break;
		// entity next = find(h, classname, "hook");
		next = bi::find (Ent (h), fld::classname, qstr::hook).ofs ();
		// if(h.gh_tag > 0)
		if (E (h)->gh_tag > 0.0f)
		{
			// float found = VR_Grapple_FindGun(h);
			found = qc::VR_Grapple_FindGun (Ent (h));
			// if(!found || gg_player == world || gg_player.health <= 0)
			if ((!found) || (G->gg_player == G->world) || (E (G->gg_player)->health <= 0.0f))
			{
				// VR_Grapple_Service(h);
				qc::VR_Grapple_Service (Ent (h));
			}
			// h = next;
		}
		h = next;
	}
	// }
	// };
}

// vr_grapple.qc:3138
void VR_Grapple_Report ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Grapple_Report);
	float t90;
	const Ent self = game::self ();
	float n, found, ternary_77509, t0, t1;
	int h, where, t2;
	glm::vec3 at;
	// float n = 0;
	n = 0.0f;
	// entity h = find(world, classname, "hook");
	h = bi::find (G->world, fld::classname, qstr::hook).ofs ();
	// while(h)
	for (;;)
	{
		frame.loop ();
		if (!h)
			break;
		// n = n + 1;
		n = n + 1.0f;
		// float found = VR_Grapple_FindGun(h);
		found = qc::VR_Grapple_FindGun (Ent (h));
		// string where = "nowhere";
		where = qstr::nowhere.id ();
		// if(gg_where == GW_HAND)
		if (G->gg_where == qk::GW_HAND)
		{
			// where = gg_hand == cVR_OffHand ? "off hand" : "main hand";
			where = G->gg_hand == qk::cVR_OffHand ? qstr::off_hand.id () : qstr::main_hand.id ();
			// else if(gg_where == GW_HOLSTER)
		}
		else if (G->gg_where == qk::GW_HOLSTER)
		{
			// where = sprintf("holster %g", gg_slot);
			where = bi::sprintf (qstr::holster_g, G->gg_slot).id ();
			// else if(gg_where == GW_PROP)
		}
		else if (G->gg_where == qk::GW_PROP)
		{
			// where = sprintf("lying at %v", gg_ent.origin);
			where = bi::sprintf (qstr::lying_at_v, E (G->gg_ent)->origin).id ();
		}
		// vector at = h.origin;
		at = E (h)->origin;
		// if(h.gh_state == GS_BITTEN)
		if (E (h)->gh_state == qk::GS_BITTEN)
		{
			// at = VR_Grapple_HookPoint(h);
			at = qc::VR_Grapple_HookPoint (Ent (h));
		}
		// dprint(sprintf("grapple report: hook %g %s (%s), gun %s, ", h.gh_tag, VR_Grapple_StateName(h.gh_state),
		// h.enemy == world ? "the world" : h.enemy == h ? "itself" : h.enemy.classname, where));
		t1 = qc::VR_Grapple_StateName (E (h)->gh_state).bits ();
		bi::dprint (bi::sprintf (qstr::grapple_report_hook_g_s_s,
		                         E (h)->gh_tag,
		                         t1,
		                         E (h)->enemy == G->world
		                             ? qstr::the_world.id ()
		                             : (E (h)->enemy.ofs () == h ? qstr::itself.id () : E (E (h)->enemy)->classname.id ()),
		                         where));
		// VR_Grapple_RopeShape(h);
		qc::VR_Grapple_RopeShape (Ent (h));
		// dprint(sprintf("path %.1f, ", gr_path));
		bi::dprint (bi::sprintf (qstr::path_1f, G->gr_path));
		// dprint(sprintf("rope %.1f, gun to hook %.1f, hook at %v, size %.2f\n", h.gh_len, found ? vlen(at - gg_at) : -1, at,
		// VR_Grapple_HookScale(h)));
		ternary_77509 = found != 0.0f ? qbi::vlen (at - G->gg_at) : -1.0f;
		t90 = qc::VR_Grapple_HookScale (Ent (h));
		bi::dprint (bi::sprintf (qstr::rope_1f_gun_to_hook_1f, E (h)->gh_len, ternary_77509, at, t90));
		// makevectors_mdl(h.angles);
		qc::makevectors_mdl (E (h)->angles);
		// time, h.velocity, vlen(h.velocity), v_forward * normalize(h.origin - gg_at)));
		t0 = qbi::vlen (E (h)->velocity);
		t1 = qdot (G->v_forward, qbi::normalize (E (h)->origin - G->gg_at));
		bi::dprint (bi::sprintf (qstr::grapple_report_hook_g_motion_time, E (h)->gh_tag, G->time, E (h)->velocity, t0, t1));
		// if(gg_where == GW_PROP)
		if (G->gg_where == qk::GW_PROP)
		{
			// dprint(sprintf(", the gun moving %v (%.1f u/s)", gg_ent.velocity, vlen(gg_ent.velocity)));
			bi::dprint (
			    bi::sprintf (qstr::the_gun_moving_v_1f_u, E (G->gg_ent)->velocity, qbi::vlen (E (G->gg_ent)->velocity)));
		}
		// if(h.gh_state == GS_BITTEN && h.gh_kind == GH_PROP && h.enemy != world)
		if ((E (h)->gh_state == qk::GS_BITTEN) && (E (h)->gh_kind == qk::GH_PROP) && (E (h)->enemy != G->world))
		{
			// dprint(sprintf(", the load at %v moving %v (%.1f u/s; %.1f relative to you)", h.enemy.origin, h.enemy.velocity,
			t0 = E (h)->enemy.bits ();
			t1 = E (h)->enemy.bits ();
			// vlen(h.enemy.velocity), vlen(h.enemy.velocity - self.velocity)));
			F (OFS_RETURN) = qbi::vlen (E (E (h)->enemy)->velocity);
			QSETV (OFS_PARM0, E (E (h)->enemy)->velocity - self->velocity);
			t2 = QI (F (OFS_RETURN));
			QCPP_BUILTIN (161297, 1, 11); // vlen
			bi::dprint (
			    bi::sprintf (qstr::the_load_at_v_moving_v, E (QI (t0))->origin, E (QI (t1))->velocity, t2, F (OFS_RETURN)));
			// else if(h.gh_state == GS_LOOSE)
		}
		else if (E (h)->gh_state == qk::GS_LOOSE)
		{
			// dprint(sprintf(", %.1f u/s relative to you", vlen(h.velocity - self.velocity)));
			bi::dprint (bi::sprintf (qstr::n1f_u_s_relative_to_you, qbi::vlen (E (h)->velocity - self->velocity)));
		}
		// if(h.takedamage)
		if (E (h)->takedamage != 0.0f)
		{
			// traceline(self.origin + self.view_ofs, at + normalize(at - self.origin - self.view_ofs) * 4, FALSE, self);
			bi::traceline (self->origin + self->view_ofs,
			               at + (qbi::normalize ((at - self->origin) - self->view_ofs) * 4.0f),
			               0.0f,
			               G->self);
			// dprint(sprintf(", a shot at it meets %s", trace_ent == world ? "the world" : trace_ent.classname));
			bi::dprint (bi::sprintf (qstr::a_shot_at_it_meets_s,
			                         G->trace_ent == G->world ? qstr::the_world.id () : E (G->trace_ent)->classname.id ()));
		}
		// dprint("\n");
		bi::dprint (qstr::nl);
		// h = find(h, classname, "hook");
		h = bi::find (Ent (h), fld::classname, qstr::hook).ofs ();
	}
	// }
	// self.weapon2, self.weaponflags2));
	bi::dprint (
	    bi::sprintf (qstr::grapple_report_g_hooks_main_hand, n, self->weapon, self->weaponflags, self->weapon2, self->weaponflags2));
	// self.offhandpos));
	bi::dprint (bi::sprintf (qstr::grapple_report_you_at_v_the, self->origin, self->handpos, self->offhandpos));
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
