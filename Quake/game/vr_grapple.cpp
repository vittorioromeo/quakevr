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
	F (OFS_PARM0) = G->cvarh_vr_grapple_debug;
	QCPP_BUILTIN (155526, 1, 241); // cvar_hget
	return F (OFS_RETURN);
}

// vr_grapple.qc:197
float VR_Grapple_RopeMode ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Grapple_RopeMode);
	F (OFS_PARM0) = G->cvarh_vr_grapple_rope;
	QCPP_BUILTIN (155529, 1, 241); // cvar_hget
	return F (OFS_RETURN);
}

// vr_grapple.qc:203
float VR_Grapple_MaxLen ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Grapple_MaxLen);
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
	if (xHand < 0.0f)
	{
		return;
	}
	float k = qbi::min_ (1.0f, qbi::max_ (0.0f, bi::clientpref (self, G->cvarh_vr_grapple_haptics)));
	if ((k > 0.0f) && (xAmplitude > 0.0f))
	{
		qc::VRGunHaptic (self, xHand, xDuration, xFrequency, qbi::min_ (1.0f, xAmplitude * k));
	}
}

// vr_grapple.qc:224
float VR_Grapple_MonsterMass (Ent m)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Grapple_MonsterMass);
	int c = E (m)->classname.id ();
	if (QCPP_SEQ (c, qstr::monster_fish))
	{
		return 15.0f;
	}
	if (QCPP_SEQ (c, qstr::monster_spikemine))
	{
		return 20.0f;
	}
	if (QCPP_SEQ (c, qstr::monster_tarbaby))
	{
		return 25.0f;
	}
	if (QCPP_SEQ (c, qstr::monster_gremlin))
	{
		return 30.0f;
	}
	if (QCPP_SEQ (c, qstr::monster_dog))
	{
		return 35.0f;
	}
	if (QCPP_SEQ (c, qstr::monster_eel))
	{
		return 40.0f;
	}
	if (QCPP_SEQ (c, qstr::monster_wizard))
	{
		return 50.0f;
	}
	// (Dawn of the Machine's flying eye: as big as a shambler, hollow)
	if (QCPP_SEQ (c, qstr::monster_orb))
	{
		return 120.0f;
	}
	if (QCPP_SEQ (c, qstr::monster_zombie))
	{
		return 70.0f;
	}
	if (QCPP_SEQ (c, qstr::monster_army))
	{
		return 80.0f;
	}
	if (QCPP_SEQ (c, qstr::monster_knight))
	{
		return 90.0f;
	}
	if (QCPP_SEQ (c, qstr::monster_wrath))
	{
		return 90.0f;
	}
	if (QCPP_SEQ (c, qstr::monster_enforcer))
	{
		return 100.0f;
	}
	if (QCPP_SEQ (c, qstr::monster_mummy))
	{
		return 140.0f;
	}
	if (QCPP_SEQ (c, qstr::monster_hell_knight))
	{
		return 150.0f;
	}
	// (Dawn of the Machine's: a death knight's build)
	if (QCPP_SEQ (c, qstr::monster_ranged_knight))
	{
		return 150.0f;
	}
	if (QCPP_SEQ (c, qstr::monster_sknight))
	{
		return 150.0f;
	}
	if (QCPP_SEQ (c, qstr::monster_sword))
	{
		return 150.0f;
	}
	if (QCPP_SEQ (c, qstr::monster_ogre))
	{
		return 250.0f;
	}
	if (QCPP_SEQ (c, qstr::monster_ogre_marksman))
	{
		return 250.0f;
	}
	if (QCPP_SEQ (c, qstr::monster_demon1))
	{
		return 250.0f;
	}
	if (QCPP_SEQ (c, qstr::monster_shalrath))
	{
		return 250.0f;
	}
	if (QCPP_SEQ (c, qstr::monster_morph))
	{
		return 300.0f;
	}
	if (QCPP_SEQ (c, qstr::monster_scourge))
	{
		return 300.0f;
	}
	if (QCPP_SEQ (c, qstr::monster_super_wrath))
	{
		return 450.0f;
	}
	if (QCPP_SEQ (c, qstr::monster_shambler))
	{
		return 600.0f;
	}
	// (Dawn of the Machine's: bigger)
	if (QCPP_SEQ (c, qstr::monster_super_shambler))
	{
		return 800.0f;
	}
	if (QCPP_SEQ (c, qstr::monster_kamikaze))
	{
		return 90.0f;
	}
	if (QCPP_SEQ (c, qstr::monster_brute))
	{
		return 600.0f;
	}
	if (QCPP_SEQ (c, qstr::monster_excavator))
	{
		return 600.0f;
	}
	if (QCPP_SEQ (c, qstr::monster_d1boss))
	{
		return 5000.0f;
	}
	if (QCPP_SEQ (c, qstr::monster_d2boss))
	{
		return 5000.0f;
	}
	if (QCPP_SEQ (c, qstr::monster_lava_man))
	{
		return 3000.0f;
	}
	if (QCPP_SEQ (c, qstr::monster_dragon))
	{
		return 3000.0f;
	}
	if (QCPP_SEQ (c, qstr::monster_armagon))
	{
		return 3000.0f;
	}
	if (QCPP_SEQ (c, qstr::monster_boss))
	{
		return 5000.0f;
	}
	if (QCPP_SEQ (c, qstr::monster_oldone))
	{
		return 10000.0f;
	}
	// (Dawn of the Machine's)
	if (QCPP_SEQ (c, qstr::monster_oldone_new))
	{
		return 10000.0f;
	}
	return qbi::max_ (10.0f, ((E (m)->size.x * E (m)->size.y) * E (m)->size.z) * 0.00272331154f);
}

// vr_grapple.qc:274
float VR_Grapple_IsPlainPickup (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Grapple_IsPlainPickup);
	if ((G->deathmatch || G->coop || !(float)((int)E (e)->flags & (int)qk::FL_ITEM) || (E (e)->solid != qk::SOLID_TRIGGER)) ||
	    QCPP_SEQ (E (e)->model, G->string_null))
	{
		return 0.0f;
	}
	if (!(E (e)->handtouch) || E (e)->handtouch == game::Fn (fnum::SUB_Null))
	{
		return 0.0f;
	}
	return 1.0f;
}

// vr_grapple.qc:289
float VR_Grapple_IsProp (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Grapple_IsProp);
	// (e.flags & (FL_MONSTER | FL_CLIENT)))
	if ((e == G->world) || QCPP_SEQ (E (e)->model, G->string_null) || (E (e)->solid == qk::SOLID_NOT) ||
	    (E (e)->solid == qk::SOLID_BSP) || (float)((int)E (e)->flags & (int)40.0f))
	{
		return 0.0f;
	}
	// (a loose hook: not bitten by another)
	if ((E (e)->carry_player != G->world) || (E (e)->fg_state != 0.0f) || QCPP_SEQ (E (e)->classname, qstr::hook))
	{
		return 0.0f;
	}
	if (qc::VR_WallTorch_IsTorch (e) != 0.0f)
	{
		return E (e)->wt_state != 0.0f;
	}
	if (E (e)->vr_rigid && ((E (e)->movetype == qk::MOVETYPE_TOSS) || (E (e)->movetype == qk::MOVETYPE_BOUNCE)))
	{
		return 1.0f;
	}
	if ((float)((int)E (e)->flags & (int)qk::FL_FORCEGRABBABLE) != 0.0f)
	{
		return 1.0f;
	}
	if (QCPP_SEQ (E (e)->classname, qstr::thrown_weapon))
	{
		return 1.0f;
	}
	return qc::VR_Grapple_IsPlainPickup (e);
}

// vr_grapple.qc:320
float VR_Grapple_Movable (Ent t)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Grapple_Movable);
	return (E (t)->carry_player == G->world) && (E (t)->fg_state == 0.0f);
}

// vr_grapple.qc:328
Ent VR_Grapple_PropHolder (Ent xProp)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Grapple_PropHolder);
	float t1 = F (80529); // (read before written on a path: the VM's slot)
	int h = bi::find (G->world, fld::classname, qstr::hook).ofs ();
	while (frame.turn () && (h != G->world.ofs ()))
	{
		float t0 = E (h)->enemy == xProp;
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
			if (qc::VR_Grapple_FindGun (Ent (h)) && (G->gg_player != G->world))
			{
				return G->gg_player;
			}
			return E (h)->owner;
		}
		h = bi::find (Ent (h), fld::classname, qstr::hook).ofs ();
	}
	return G->world;
}

// vr_grapple.qc:346
float VR_Grapple_Turned (Ent h)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Grapple_Turned);
	return (E (h)->gh_kind == qk::GH_PROP) || E (h)->gh_turned;
}

// vr_grapple.qc:353
glm::vec3 VR_Grapple_Local (Ent h, Ent t, glm::vec3 xAt)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Grapple_Local);
	glm::vec3 l;
	glm::vec3 d = xAt - E (t)->origin;
	if (qc::VR_Grapple_Turned (h) != 0.0f)
	{
		glm::vec3 o = bi::modelpoint (t, E (t)->angles, glm::vec3 (0.0f, 0.0f, 0.0f));
		glm::vec3 bx = bi::modelpoint (t, E (t)->angles, glm::vec3 (1.0f, 0.0f, 0.0f)) - o;
		glm::vec3 by = bi::modelpoint (t, E (t)->angles, glm::vec3 (0.0f, 1.0f, 0.0f)) - o;
		glm::vec3 bz = bi::modelpoint (t, E (t)->angles, glm::vec3 (0.0f, 0.0f, 1.0f)) - o;
		d = d - o;
		float t0 = qdot (d, bx);
		l.x = t0 / qbi::max_ (9.99999975e-05f, qdot (bx, bx));
		t0 = qdot (d, by);
		l.y = t0 / qbi::max_ (9.99999975e-05f, qdot (by, by));
		t0 = qdot (d, bz);
		l.z = t0 / qbi::max_ (9.99999975e-05f, qdot (bz, bz));
		return l;
	}
	if (t != G->world && E (t)->solid != qk::SOLID_BSP)
	{
		bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (t)->angles.y);
		glm::vec3 v0 = glm::vec3 (1.0f, 0.0f, 0.0f) * qdot (d, G->v_forward);
		v0 = v0 + (glm::vec3 (0.0f, 1.0f, 0.0f) * qdot (d, G->v_right));
		return v0 + (glm::vec3 (0.0f, 0.0f, 1.0f) * qdot (d, G->v_up));
	}
	return d;
}

// vr_grapple.qc:379
float VR_Grapple_HookScale (Ent h)
{
	const FnFrame frame (fnum::VR_Grapple_HookScale);
	if (E (h)->scale > 0.0f)
	{
		return E (h)->scale;
	}
	return 1.0f;
}

// vr_grapple.qc:389
float VR_Grapple_NewHookScale ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Grapple_NewHookScale);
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
	return qbi::max_ (0.0f, qc::VR_Grapple_HookHome () - qk::GH_HOME);
}

// vr_grapple.qc:408
glm::vec3 VR_Grapple_HookPoint (Ent h)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Grapple_HookPoint);
	glm::vec3 v0;
	int t = E (h)->enemy.ofs ();
	if (qc::VR_Grapple_Turned (h) != 0.0f)
	{
		v0 = E (t)->origin;
		v0 = v0 + bi::modelpoint (Ent (t), E (t)->angles, E (h)->gh_ofs);
		return v0;
	}
	if (t != G->world.ofs () && E (t)->solid != qk::SOLID_BSP)
	{
		bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (t)->angles.y);
		v0 = E (t)->origin + (G->v_forward * E (h)->gh_ofs.x);
		v0 = v0 + (G->v_right * E (h)->gh_ofs.y);
		return v0 + (G->v_up * E (h)->gh_ofs.z);
	}
	return E (t)->origin + E (h)->gh_ofs;
}

// vr_grapple.qc:425
glm::vec3 VR_Grapple_RopeEnd (Ent h)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Grapple_RopeEnd);
	if ((E (h)->gh_kind == qk::GH_PROP) || (G->gg_player == G->world))
	{
		return G->gg_at;
	}
	return E (G->gg_player)->origin;
}

// vr_grapple.qc:445
void VR_Grapple_RopeShape (Ent h)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Grapple_RopeShape);
	glm::vec3 game = qc::VR_Grapple_RopeEnd (h);
	glm::vec3 end = qc::VR_Grapple_HookPoint (h);
	G->gr_sim = G->world;
	if (qbi::cvar_hget (G->cvarh_vr_grapple_rope_sim) &&
	    (E (h)->gh_state == qk::GS_BITTEN || E (h)->gh_state == qk::GS_LOOSE))
	{
		int skipB = E (h)->enemy.ofs ();
		if (skipB == G->world.ofs ())
		{
			skipB = h.ofs ();
		}
		G->gr_path = bi::ropestep (h, G->gg_at, game, end, E (h)->gh_len, G->gg_ent, Ent (skipB));
		G->gr_pa = bi::ropepivot (h, 0.0f);
		G->gr_pb = bi::ropepivot (h, 1.0f);
		glm::vec3 beyond = bi::ropepivot (h, 2.0f);
		G->gr_ba = beyond.x;
		G->gr_bb = beyond.y;
		G->gr_sim = h;
		return;
	}
	G->gr_path = qbi::vlen (end - game);
	G->gr_pa = end;
	G->gr_ba = 0.0f;
	G->gr_pb = game;
	G->gr_bb = 0.0f;
}

// vr_grapple.qc:480
float VR_Grapple_TagOf (float xFlags)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Grapple_TagOf);
	return (xFlags - (float)((int)xFlags & (int)255.0f)) / qk::GH_TAG_UNIT;
}

// vr_grapple.qc:485
float VR_Grapple_WithTag (float xFlags, float xTag)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Grapple_WithTag);
	return (float)((int)xFlags & (int)255.0f) + (xTag * qk::GH_TAG_UNIT);
}

// vr_grapple.qc:491
float VR_Grapple_StripTag (float xFlags)
{
	const FnFrame frame (fnum::VR_Grapple_StripTag);
	return qc::VR_Grapple_WithTag (xFlags, 0.0f);
}

// vr_grapple.qc:497
float VR_Grapple_StripTagOf (float wid, float xFlags)
{
	const FnFrame frame (fnum::VR_Grapple_StripTagOf);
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
	if (xTag <= 0.0f)
	{
		return G->world;
	}
	int h = bi::find (G->world, fld::classname, qstr::hook).ofs ();
	while (frame.turn () && h)
	{
		if (E (h)->gh_tag == xTag)
		{
			return Ent (h);
		}
		h = bi::find (Ent (h), fld::classname, qstr::hook).ofs ();
	}
	return G->world;
}

// vr_grapple.qc:522
float VR_Grapple_NewTag ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Grapple_NewTag);
	float n = 0.0f;
	while (frame.turn () && (n < 16.0f))
	{
		G->gh_nexttag = G->gh_nexttag + 1.0f;
		if (G->gh_nexttag > qk::GH_TAG_MAX)
		{
			G->gh_nexttag = 1.0f;
		}
		int t90 = qc::VR_Grapple_HookOf (G->gh_nexttag).ofs ();
		if (t90 == G->world.ofs ())
		{
			return G->gh_nexttag;
		}
		n = n + 1.0f;
	}
	return G->gh_nexttag;
}

// vr_grapple.qc:542
float VR_Grapple_HolsterWeapon (Ent p, float s)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Grapple_HolsterWeapon);
	if (s == qk::QVR_HS_LEFT_SHOULDER_HOLSTER)
	{
		return E (p)->holsterweapon0;
	}
	if (s == qk::QVR_HS_RIGHT_SHOULDER_HOLSTER)
	{
		return E (p)->holsterweapon1;
	}
	if (s == qk::QVR_HS_LEFT_HIP_HOLSTER)
	{
		return E (p)->holsterweapon2;
	}
	if (s == qk::QVR_HS_RIGHT_HIP_HOLSTER)
	{
		return E (p)->holsterweapon3;
	}
	if (s == qk::QVR_HS_LEFT_UPPER_HOLSTER)
	{
		return E (p)->holsterweapon4;
	}
	if (s == qk::QVR_HS_RIGHT_UPPER_HOLSTER)
	{
		return E (p)->holsterweapon5;
	}
	return 0.0f;
}

// vr_grapple.qc:553
float VR_Grapple_HolsterFlags (Ent p, float s)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Grapple_HolsterFlags);
	if (s == qk::QVR_HS_LEFT_SHOULDER_HOLSTER)
	{
		return E (p)->holsterweaponflags0;
	}
	if (s == qk::QVR_HS_RIGHT_SHOULDER_HOLSTER)
	{
		return E (p)->holsterweaponflags1;
	}
	if (s == qk::QVR_HS_LEFT_HIP_HOLSTER)
	{
		return E (p)->holsterweaponflags2;
	}
	if (s == qk::QVR_HS_RIGHT_HIP_HOLSTER)
	{
		return E (p)->holsterweaponflags3;
	}
	if (s == qk::QVR_HS_LEFT_UPPER_HOLSTER)
	{
		return E (p)->holsterweaponflags4;
	}
	if (s == qk::QVR_HS_RIGHT_UPPER_HOLSTER)
	{
		return E (p)->holsterweaponflags5;
	}
	return 0.0f;
}

// vr_grapple.qc:564
void VR_Grapple_SetHolsterFlags (Ent p, float s, float v)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Grapple_SetHolsterFlags);
	if (s == qk::QVR_HS_LEFT_SHOULDER_HOLSTER)
	{
		p.set (&qfields::holsterweaponflags0, v);
	}
	if (s == qk::QVR_HS_RIGHT_SHOULDER_HOLSTER)
	{
		p.set (&qfields::holsterweaponflags1, v);
	}
	if (s == qk::QVR_HS_LEFT_HIP_HOLSTER)
	{
		p.set (&qfields::holsterweaponflags2, v);
	}
	if (s == qk::QVR_HS_RIGHT_HIP_HOLSTER)
	{
		p.set (&qfields::holsterweaponflags3, v);
	}
	if (s == qk::QVR_HS_LEFT_UPPER_HOLSTER)
	{
		p.set (&qfields::holsterweaponflags4, v);
	}
	if (s == qk::QVR_HS_RIGHT_UPPER_HOLSTER)
	{
		p.set (&qfields::holsterweaponflags5, v);
	}
}

// vr_grapple.qc:576
glm::vec3 VR_Grapple_HolsterPos (Ent p, float s)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Grapple_HolsterPos);
	glm::vec3 v0;
	bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (p)->v_angle.y);
	float side = 1.0f;
	if ((s == qk::QVR_HS_LEFT_SHOULDER_HOLSTER) || (s == qk::QVR_HS_LEFT_HIP_HOLSTER) ||
	    (s == qk::QVR_HS_LEFT_UPPER_HOLSTER))
	{
		side = -1.0f;
	}
	if ((s == qk::QVR_HS_LEFT_HIP_HOLSTER) || (s == qk::QVR_HS_RIGHT_HIP_HOLSTER))
	{
		return (E (p)->origin + ((G->v_right * side) * 9.0f)) - glm::vec3 (0.0f, 0.0f, 2.0f);
	}
	if ((s == qk::QVR_HS_LEFT_UPPER_HOLSTER) || (s == qk::QVR_HS_RIGHT_UPPER_HOLSTER))
	{
		v0 = E (p)->origin + ((G->v_right * side) * 6.0f);
		return (v0 + (G->v_forward * 4.0f)) + glm::vec3 (0.0f, 0.0f, 12.0f);
	}
	v0 = E (p)->origin + ((G->v_right * side) * 7.0f);
	return (v0 - (G->v_forward * 6.0f)) + glm::vec3 (0.0f, 0.0f, 18.0f);
}

// vr_grapple.qc:595
float VR_Grapple_HandHas (Ent p, float xHand, float xTag)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Grapple_HandHas);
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
	return QCPP_SEQ (E (p)->classname, qstr::player) && (qc::VR_Grapple_HolsterWeapon (p, s) == WID_GRAPPLE) &&
	       (qc::VR_Grapple_TagOf (qc::VR_Grapple_HolsterFlags (p, s)) == xTag);
}

// vr_grapple.qc:607
float VR_Grapple_PropHas (Ent e, float xTag)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Grapple_PropHas);
	return QCPP_SEQ (E (e)->classname, qstr::thrown_weapon) && QCPP_SNE (E (e)->model, G->string_null) &&
	       (E (e)->weapon == WID_GRAPPLE) && (qc::VR_Grapple_TagOf (E (e)->weaponflags) == xTag);
}

// vr_grapple.qc:615
float VR_Grapple_NextHolster (float s)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Grapple_NextHolster);
	if (s < qk::QVR_HS_LEFT_SHOULDER_HOLSTER)
	{
		return qk::QVR_HS_LEFT_SHOULDER_HOLSTER;
	}
	if (s < qk::QVR_HS_RIGHT_HIP_HOLSTER)
	{
		return s + 1.0f;
	}
	if (s < qk::QVR_HS_LEFT_UPPER_HOLSTER)
	{
		return qk::QVR_HS_LEFT_UPPER_HOLSTER;
	}
	if (s < qk::QVR_HS_RIGHT_UPPER_HOLSTER)
	{
		return s + 1.0f;
	}
	return 0.0f;
}

// vr_grapple.qc:624
void VR_Grapple_GunInHand (Ent p, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Grapple_GunInHand);
	G->gg_where = qk::GW_HAND;
	G->gg_player = p;
	G->gg_hand = xHand;
	const SelfScope selfScope (p);
	bi::makevectors ((E (G->self)->handrot * float (xHand != qk::cVR_OffHand)) +
	                 (E (G->self)->offhandrot * float (xHand == qk::cVR_OffHand)));
	glm::vec3 v7 = (E (G->self)->muzzlepos * float (xHand != qk::cVR_OffHand)) +
	               (E (G->self)->offmuzzlepos * float (xHand == qk::cVR_OffHand));
	G->gg_at = v7 + (G->v_forward * 1.5f);
}

// vr_grapple.qc:638
float VR_Grapple_FindGun (Ent h)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Grapple_FindGun);
	float tag = E (h)->gh_tag;
	G->gg_where = qk::GW_NONE;
	G->gg_player = G->world;
	G->gg_ent = G->world;
	G->gg_hand = 0.0f;
	G->gg_slot = 0.0f;
	G->gg_at = E (h)->origin;
	if ((E (h)->gh_where == qk::GW_HAND) && qc::VR_Grapple_HandHas (E (h)->gh_wplayer, E (h)->gh_whand, tag))
	{
		qc::VR_Grapple_GunInHand (E (h)->gh_wplayer, E (h)->gh_whand);
	}
	else
	{
		if ((E (h)->gh_where == qk::GW_HOLSTER) && qc::VR_Grapple_HolsterHas (E (h)->gh_wplayer, E (h)->gh_wslot, tag))
		{
			G->gg_where = qk::GW_HOLSTER;
			G->gg_player = E (h)->gh_wplayer;
			G->gg_slot = E (h)->gh_wslot;
		}
		else
		{
			if ((E (h)->gh_where == qk::GW_PROP) && qc::VR_Grapple_PropHas (E (h)->gh_went, tag))
			{
				G->gg_where = qk::GW_PROP;
				G->gg_ent = E (h)->gh_went;
			}
			else
			{
				int p = bi::find (G->world, fld::classname, qstr::player).ofs ();
				while (frame.turn () && QF (p) && (G->gg_where == qk::GW_NONE))
				{
					if (qc::VR_Grapple_HandHas (Ent (p), qk::cVR_MainHand, tag) != 0.0f)
					{
						qc::VR_Grapple_GunInHand (Ent (p), qk::cVR_MainHand);
					}
					else
					{
						if (qc::VR_Grapple_HandHas (Ent (p), qk::cVR_OffHand, tag) != 0.0f)
						{
							qc::VR_Grapple_GunInHand (Ent (p), qk::cVR_OffHand);
						}
						else
						{
							float s = qc::VR_Grapple_NextHolster (0.0f);
							while (frame.turn () && s && (G->gg_where == qk::GW_NONE))
							{
								if (qc::VR_Grapple_HolsterHas (Ent (p), s, tag) != 0.0f)
								{
									G->gg_where = qk::GW_HOLSTER;
									G->gg_player = Ent (p);
									G->gg_slot = s;
								}
								s = qc::VR_Grapple_NextHolster (s);
							}
						}
					}
					p = bi::find (Ent (p), fld::classname, qstr::player).ofs ();
				}
				int e = bi::find (G->world, fld::classname, qstr::thrown_weapon).ofs ();
				while (frame.turn () && QF (e) && (G->gg_where == qk::GW_NONE))
				{
					if (qc::VR_Grapple_PropHas (Ent (e), tag) != 0.0f)
					{
						G->gg_where = qk::GW_PROP;
						G->gg_ent = Ent (e);
					}
					e = bi::find (Ent (e), fld::classname, qstr::thrown_weapon).ofs ();
				}
			}
		}
	}
	if (G->gg_where == qk::GW_HOLSTER)
	{
		G->gg_at = qc::VR_Grapple_HolsterPos (G->gg_player, G->gg_slot);
	}
	else if (G->gg_where == qk::GW_PROP)
	{
		glm::vec3 v0 = E (G->gg_ent)->origin;
		G->gg_at = v0 + bi::modelpoint (G->gg_ent, E (G->gg_ent)->angles, qk::GH_GUN_MUZZLE);
	}
	G->gg_moved = (G->gg_where != E (h)->gh_where) || (G->gg_player != E (h)->gh_wplayer) ||
	              (G->gg_ent != E (h)->gh_went) || ((G->gg_where == qk::GW_HAND) && (G->gg_hand != E (h)->gh_whand)) ||
	              ((G->gg_where == qk::GW_HOLSTER) && (G->gg_slot != E (h)->gh_wslot));
	if (G->gg_where == qk::GW_NONE)
	{
		return 0.0f;
	}
	return 1.0f;
}

// vr_grapple.qc:721
void VR_Grapple_Commit (Ent h)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Grapple_Commit);
	h.set (&qfields::gh_where, G->gg_where);
	h.set (&qfields::gh_wplayer, G->gg_player);
	h.set (&qfields::gh_whand, G->gg_hand);
	h.set (&qfields::gh_wslot, G->gg_slot);
	h.set (&qfields::gh_went, G->gg_ent);
	h.set (&qfields::gh_lost_at, 0.0f);
}

// vr_grapple.qc:732
Ent getHook (Ent self, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::getHook);
	if (((self->weapon * (xHand != qk::cVR_OffHand)) + (self->weapon2 * (xHand == qk::cVR_OffHand))) != WID_GRAPPLE)
	{
		return G->world;
	}
	return qc::VR_Grapple_HookOf (qc::VR_Grapple_TagOf (
	    (self->weaponflags * (xHand != qk::cVR_OffHand)) + (self->weaponflags2 * (xHand == qk::cVR_OffHand))));
}

// vr_grapple.qc:742
float getHookOut (Ent self, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::getHookOut);
	int t90 = qc::getHook (self, xHand).ofs ();
	return t90 != G->world.ofs ();
}

// vr_grapple.qc:748
float getOnHook (Ent self, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::getOnHook);
	return E (qc::getHook (self, xHand))->gh_state == qk::GS_BITTEN;
}

// vr_grapple.qc:755
float VR_Grapple_ButtonsBusy (float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Grapple_ButtonsBusy);
	float t0 = qc::getHookOut (game::self (), xHand);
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
	if (E (h)->gh_trail_owner != G->world)
	{
		if (qc::VR_Grapple_Debug () >= 2.0f)
		{
			bi::dprint (bi::sprintf (qstr::grapple_hook_g_s_rope_beam,
			                         E (h)->gh_tag,
			                         E (E (h)->gh_trail_owner)->classname.bits (),
			                         E (h)->gh_trail_id));
		}
		bi::ropeend (E (h)->gh_trail_owner, E (h)->gh_trail_id);
	}
	h.set (&qfields::gh_trail_owner, G->world);
	h.set (&qfields::gh_trail_id, 0.0f);
}

// vr_grapple.qc:783
void GrappleTrail (Ent h, glm::vec3 hookPos, float xSlack)
{
	QCPP_VM ();
	const FnFrame frame (fnum::GrappleTrail);
	int owner = h.ofs ();
	float hand = 0.0f;
	if (G->gg_where == qk::GW_HAND)
	{
		owner = G->gg_player.ofs ();
		hand = G->gg_hand;
	}
	if (E (h)->gh_trail_owner.ofs () != owner || E (h)->gh_trail_id != (2.0f + hand))
	{
		qc::VR_Grapple_EndTrail (h);
		h.set (&qfields::gh_trail_owner, Ent (owner));
		h.set (&qfields::gh_trail_id, 2.0f + hand);
	}
	if (G->gr_sim == h)
	{
		// (its corners, when they change: the client draws the slack hanging between them)
		bi::ropesend (h, Ent (owner), 2.0f + hand);
	}
	float k = qbi::rint (qbi::min_ (1.0f, qbi::max_ (0.0f, xSlack)) * 125.0f);
	qc::WriteByte (to::everyoneLossy (), qk::SVC_TEMPENTITY);
	qc::WriteByte (to::everyoneLossy (), TE_BEAM);
	qc::WriteEntity (to::everyoneLossy (), Ent (owner));
	if (k >= 1.0f)
	{
		qc::WriteByte (to::everyoneLossy (), (4.0f + hand) + (2.0f * k));
		// WriteByte(MSG_BROADCAST, 2 + hand); /* disambiguator ./
	}
	else
	{
		qc::WriteByte (to::everyoneLossy (), 2.0f + hand);
	}
	qc::WriteVec3 (to::everyoneLossy (), G->gg_at);
	qc::WriteVec3 (to::everyoneLossy (), hookPos);
}

// vr_grapple.qc:825
game::Str VR_Grapple_StateName (float s)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Grapple_StateName);
	if (s == qk::GS_FLYING)
	{
		return qstr::flying;
	}
	if (s == qk::GS_BITTEN)
	{
		return qstr::in;
	}
	if (s == qk::GS_LOOSE)
	{
		return qstr::loose;
	}
	return qstr::coming_back;
}

// vr_grapple.qc:836
void VR_Grapple_SetShootable (Ent h, float xOn)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Grapple_SetShootable);
	if (xOn != 0.0f)
	{
		h.set (&qfields::owner, G->world);
		h.set (&qfields::solid, qk::SOLID_BBOX);
		h.set (&qfields::takedamage, qk::DAMAGE_YES);
		h.set (&qfields::health, 1000000.0f);
		h.set (&qfields::th_pain, game::Fn (fnum::VR_Grapple_Shot));
		bi::setsize (h, glm::vec3 (-2.0f, -2.0f, -2.0f), glm::vec3 (2.0f, 2.0f, 2.0f));
		bi::setorigin (h, E (h)->origin);
		return;
	}
	if (E (h)->th_pain == game::Fn (fnum::VR_Grapple_Shot))
	{
		h.set (&qfields::takedamage, qk::DAMAGE_NO);
		h.set (&qfields::th_pain, game::Fn (fnum::SUB_NullPain));
		h.set (&qfields::solid, qk::SOLID_NOT);
		bi::setsize (h, glm::vec3 (0.0f, 0.0f, 0.0f), glm::vec3 (0.0f, 0.0f, 0.0f));
	}
}

// vr_grapple.qc:857
void VR_Grapple_SetState (Ent h, float xState, game::Str xWhy)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Grapple_SetState);
	qc::VR_Grapple_SetShootable (h, 0.0f);
	if (qc::VR_Grapple_Debug () != 0.0f)
	{
		float t0 = qc::VR_Grapple_StateName (E (h)->gh_state).bits ();
		int t90 = qc::VR_Grapple_StateName (xState).id ();
		bi::dprint (bi::sprintf (qstr::grapple_hook_g_s_s_s,
		                         E (h)->gh_tag,
		                         t0,
		                         QF (t90),
		                         xWhy,
		                         G->time - E (h)->gh_state_at,
		                         E (h)->gh_len,
		                         E (h)->origin));
	}
	h.set (&qfields::gh_state, xState);
	h.set (&qfields::gh_state_at, G->time);
	h.set (&qfields::gh_reel, 0.0f);
	h.set (&qfields::gh_unreel, 0.0f);
	h.set (&qfields::gh_payout, 0.0f);
	// (a trigger let go in flight still takes the hook off once it bites: gh_release_at kept)
	h.set (&qfields::gh_taut, 0.0f);
}

// vr_grapple.qc:876
float VR_Grapple_MustRelease (Ent self, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Grapple_MustRelease);
	return (self->gh_rearm * (xHand != qk::cVR_OffHand)) + (self->gh_rearm2 * (xHand == qk::cVR_OffHand));
}

// vr_grapple.qc:882
void VR_Grapple_Rearm (Ent self, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Grapple_Rearm);
	if (!QI ((self->button0 * (xHand != qk::cVR_OffHand)) + (self->button3 * (xHand == qk::cVR_OffHand))))
	{
		if (xHand == qk::cVR_OffHand)
		{
			self.set (&qfields::gh_rearm2, 0.0f);
			return;
		}
		self.set (&qfields::gh_rearm, 0.0f);
	}
}

// vr_grapple.qc:893
void VR_Grapple_Home (Ent h, game::Str xWhy)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Grapple_Home);
	if (qc::VR_Grapple_Debug () != 0.0f)
	{
		int t90 = qc::VR_Grapple_StateName (E (h)->gh_state).id ();
		bi::dprint (bi::sprintf (qstr::grapple_hook_g_back_in_the, E (h)->gh_tag, xWhy, QF (t90)));
	}
	if (qc::VR_Grapple_FindGun (h) != 0.0f)
	{
		if (G->gg_where == qk::GW_HAND)
		{
			const SelfScope selfScope (G->gg_player);
			float t91 = qc::VR_Grapple_StripTag (
			    (E (G->self)->weaponflags * (G->gg_hand != 0.0f)) + (E (G->self)->weaponflags2 * (G->gg_hand == 0.0f)));
			qc::VRSetEntWeaponFlags (G->self, G->gg_hand, t91);
			qc::VRSetWeaponFrame (game::self (), G->gg_hand, 0.0f);
			qc::VRSetAttackFinished (game::self (), G->gg_hand, G->time + 0.25f);
			if (((E (G->self)->button0 * (G->gg_hand != 0.0f)) + (E (G->self)->button3 * (G->gg_hand == 0.0f))) != 0.0f)
			{
				if (G->gg_hand == qk::cVR_OffHand)
				{
					game::self ().set (&qfields::gh_rearm2, 1.0f);
				}
				else
				{
					game::self ().set (&qfields::gh_rearm, 1.0f);
				}
			}
			qc::VR_SoundVaried (G->self,
			                    (qk::FL_CLIENT * (G->gg_hand != 0.0f)) +
			                        (qk::QVR_HS_RIGHT_UPPER_HOLSTER * (G->gg_hand == 0.0f)),
			                    qstr::weapons_tink1_wav,
			                    0.600000024f,
			                    qk::ATTN_NORM);
			qc::VR_Grapple_Haptic (game::self (), G->gg_hand, 0.0799999982f, 120.0f, 0.600000024f);
		}
		else if (G->gg_where == qk::GW_HOLSTER)
		{
			float t92 = qc::VR_Grapple_StripTag (qc::VR_Grapple_HolsterFlags (G->gg_player, G->gg_slot));
			qc::VR_Grapple_SetHolsterFlags (G->gg_player, G->gg_slot, t92);
		}
		else
		{
			float t93 = qc::VR_Grapple_StripTag (E (G->gg_ent)->weaponflags);
			G->gg_ent.set (&qfields::weaponflags, t93);
			G->gg_ent.set (&qfields::frame, 0.0f);
			qc::VR_SoundVaried (G->gg_ent, qk::CHAN_AUTO, qstr::weapons_tink1_wav, 0.600000024f, qk::ATTN_NORM);
		}
	}
	qc::VR_Carry_Forget (h);
	qc::VR_Grapple_EndTrail (h);
	h.set (&qfields::gh_tag, 0.0f);
	bi::remove (h);
}

// vr_grapple.qc:937
void VR_Grapple_Loosen (Ent h, game::Str xWhy)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Grapple_Loosen);
	glm::vec3 vel = E (h)->velocity * 0.25f;
	if (E (h)->gh_state == qk::GS_BITTEN)
	{
		vel = glm::vec3 (0.0f, 0.0f, 0.0f);
		if ((E (h)->enemy != G->world) && QCPP_SNE (E (E (h)->enemy)->model, G->string_null))
		{
			vel = E (E (h)->enemy)->velocity;
		}
	}
	qc::VR_Grapple_SetState (h, qk::GS_LOOSE, xWhy);
	h.set (&qfields::enemy, h);
	h.set (&qfields::gh_kind, qk::GH_PROP);
	// h.gh_ofs = '1 0 0' * GH_HOOK_TAIL * VR_Grapple_HookScale(h); // (the rope pulls it by its tail: it trails prongs last)
	h.set (&qfields::gh_ofs, glm::vec3 (-5.5f, -0.0f, -0.0f) * qc::VR_Grapple_HookScale (h));
	h.set (&qfields::gh_class, 0.0f);
	h.set (&qfields::gh_mass, qk::GH_HOOK_MASS);
	h.set (&qfields::gh_speed, qbi::cvar_hget (G->cvarh_vr_grapple_prop_speed));
	h.set (&qfields::movetype, qk::MOVETYPE_TOSS);
	h.set (&qfields::solid, qk::SOLID_NOT_BUT_TOUCHABLE);
	h.set (&qfields::touch, game::Fn (fnum::SUB_Null));
	h.set (&qfields::think, game::Fn (fnum::SUB_Null));
	h.set (&qfields::nextthink, 0.0f);
	// nothing to take: carried only (VR_Carry_Setup keeps it as carry_use)
	h.set (&qfields::handtouch, game::Fn (fnum::SUB_Null));
	// a rigid body (Box3D) a hand can carry
	qc::VR_Carry_Setup (h);
	h.set (&qfields::vr_spin, glm::vec3 (0.0f, 0.0f, 0.0f));
	h.set (&qfields::frame, 1.0f);
	// setsize(h, '-1 -1 -1' * GH_HOOK_HALF, '1 1 1' * GH_HOOK_HALF);
	bi::setsize (h, glm::vec3 (-3.0f, -3.0f, -3.0f), glm::vec3 (3.0f, 3.0f, 3.0f));
	bi::setorigin (h, E (h)->origin);
	h.set (&qfields::velocity, vel);
	h.set (&qfields::avelocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	h.set (&qfields::flags, E (h)->flags - (float)((int)E (h)->flags & (int)qk::FL_ONGROUND));
	if (qc::VR_Grapple_FindGun (h) != 0.0f)
	{
		float slack = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_grapple_loose_slack));
		float t0 = qc::VR_Grapple_MaxLen ();
		QSETV (OFS_RETURN, qc::VR_Grapple_HookPoint (h));
		h.set (&qfields::gh_len, qbi::min_ (t0, qbi::max_ (E (h)->gh_len, qbi::vlen (QV (OFS_RETURN) - G->gg_at)) + slack));
	}
}

// vr_grapple.qc:978
void VR_Grapple_Retract (Ent h, game::Str xWhy)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Grapple_Retract);
	if (E (h)->gh_state == qk::GS_RETRACT)
	{
		return;
	}
	qc::VR_Carry_Forget (h);
	float t0 = qbi::cvar_hget (G->cvarh_vr_grapple_rope_sim) &&
	           (E (h)->gh_state == qk::GS_BITTEN || E (h)->gh_state == qk::GS_LOOSE);
	h.set (&qfields::gh_retract_rope, t0);
	qc::VR_Grapple_SetState (h, qk::GS_RETRACT, xWhy);
	h.set (&qfields::gh_retract_at, G->time);
	// (VR_Grapple_ServiceRetract: how far it was, then)
	h.set (&qfields::gh_retract_from, 0.0f);
	h.set (&qfields::gh_retract_span, 0.0f);
	h.set (&qfields::enemy, G->world);
	h.set (&qfields::movetype, qk::MOVETYPE_NONE);
	h.set (&qfields::solid, qk::SOLID_NOT);
	h.set (&qfields::vr_rigid, 0.0f);
	h.set (&qfields::touch, game::Fn (fnum::SUB_Null));
	h.set (&qfields::handtouch, game::Fn (fnum::SUB_Null));
	h.set (&qfields::vr_wpntouch, game::Fn (fnum::SUB_Null));
	h.set (&qfields::think, game::Fn (fnum::SUB_Null));
	h.set (&qfields::nextthink, 0.0f);
	h.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	h.set (&qfields::avelocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	h.set (&qfields::frame, 1.0f);
	qc::sound (h, qk::CHAN_WEAPON, qstr::weapons_chain1_wav, 0.699999988f, qk::ATTN_NORM);
}

// vr_grapple.qc:1011
void VR_Grapple_Free (Ent h, game::Str xWhy, float xTrigger)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Grapple_Free);
	float back = 0.0f;
	if (!QI (qc::VR_Grapple_RopeMode ()))
	{
		back = 1.0f;
	}
	else
	{
		if (qc::VR_Grapple_FindGun (h) && (G->gg_player != G->world) &&
		    !(!(!(float)((int)E (G->gg_player)->vrbits0 & (int)qk::QVR_VRBITS0_HANDSTRACKED))))
		{
			back = 1.0f;
		}
		else
		{
			if (xTrigger && (qbi::cvar_hget (G->cvarh_vr_grapple_trigger_release) == 1.0f))
			{
				back = 1.0f;
			}
		}
	}
	if (back != 0.0f)
	{
		qc::VR_Grapple_Retract (h, xWhy);
		return;
	}
	qc::VR_Grapple_Loosen (h, xWhy);
}

// vr_grapple.qc:1038
void VR_Grapple_QuickRelease (Ent self, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Grapple_QuickRelease);
	int h = qc::getHook (self, xHand).ofs ();
	qc::VR_Grapple_Haptic (self, xHand, 0.0500000007f, 160.0f, 0.5f);
	if (h == G->world.ofs ())
	{
		// (nothing out: a click)
		qc::VR_SoundVaried (self,
		                    (qk::CHAN_HAND * (xHand != qk::cVR_OffHand)) + (qk::CHAN_HAND2 * (xHand == qk::cVR_OffHand)),
		                    qstr::weapons_tink1_wav,
		                    0.300000012f,
		                    qk::ATTN_NORM);
		if (qc::VR_Grapple_Debug () != 0.0f)
		{
			bi::dprint (bi::sprintf (qstr::grapple_hand_g_reel_in_button, xHand));
		}
		return;
	}
	qc::VR_Grapple_Retract (Ent (h), qstr::the_quick_release);
}

// vr_grapple.qc:1056
void VR_Grapple_Detach (float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Grapple_Detach);
	int ternary;
	int h = qc::getHook (game::self (), xHand).ofs ();
	qc::VR_Grapple_Haptic (game::self (), xHand, 0.0500000007f, 160.0f, 0.5f);
	if (h == G->world.ofs () || (E (h)->gh_state != qk::GS_BITTEN && E (h)->gh_state != qk::GS_FLYING))
	{
		// (nothing in: a click)
		qc::VR_SoundVaried (G->self,
		                    (qk::CHAN_HAND * (xHand != qk::cVR_OffHand)) + (qk::CHAN_HAND2 * (xHand == qk::cVR_OffHand)),
		                    qstr::weapons_tink1_wav,
		                    0.300000012f,
		                    qk::ATTN_NORM);
		if (qc::VR_Grapple_Debug () != 0.0f)
		{
			if (h == G->world.ofs ())
			{
				ternary = qstr::no_hook_out.id ();
			}
			else
			{
				int t90 = qc::VR_Grapple_StateName (E (h)->gh_state).id ();
				ternary = bi::sprintf (qstr::hook_s, QF (t90)).id ();
			}
			bi::dprint (bi::sprintf (qstr::grapple_hand_g_detach_button_s, xHand, ternary));
		}
		return;
	}
	qc::VR_Grapple_Loosen (Ent (h), qstr::the_detach_button);
}

// vr_grapple.qc:1074
void VR_Grapple_Shot (Ent xAttacker, float)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Grapple_Shot);
	const Ent self = game::self ();
	if (self->gh_state == qk::GS_BITTEN)
	{
		qc::VR_SoundVaried (G->self, qk::CHAN_AUTO, qstr::weapons_tink1_wav, 0.800000012f, qk::ATTN_NORM);
		bi::sprintf (qstr::shot_off_by_s, E (xAttacker)->classname.bits ());
		qc::VR_Grapple_Loosen (G->self, game::Str (QI (F (OFS_RETURN))));
	}
}

// vr_grapple.qc:1088
void VR_Grapple_FlightOver ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Grapple_FlightOver);
	const Ent self = game::self ();
	if (self->gh_state == qk::GS_FLYING)
	{
		qc::VR_Grapple_Free (G->self, qstr::missed, 0.0f);
	}
}

// vr_grapple.qc:1098
void VR_Grapple_Bite (Ent h, Ent t, glm::vec3 xAt)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Grapple_Bite);
	int t0;
	glm::vec3 flight = qbi::normalize (E (h)->velocity);
	qc::VR_Grapple_SetState (h, qk::GS_BITTEN, qstr::bit);
	h.set (&qfields::think, game::Fn (fnum::SUB_Null));
	h.set (&qfields::nextthink, 0.0f);
	h.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	h.set (&qfields::avelocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	h.set (&qfields::movetype, qk::MOVETYPE_NONE);
	h.set (&qfields::solid, qk::SOLID_NOT);
	h.set (&qfields::touch, game::Fn (fnum::SUB_Null));
	// anchored
	h.set (&qfields::frame, 2.0f);
	h.set (&qfields::enemy, t);
	h.set (&qfields::gh_class, 0.0f);
	h.set (&qfields::gh_mass, 0.0f);
	h.set (&qfields::gh_speed, qbi::cvar_hget (G->cvarh_vr_grapple_reel_speed));
	h.set (&qfields::gh_reel, 0.0f);
	h.set (&qfields::gh_taut, 0.0f);
	h.set (&qfields::gh_turned, 0.0f);
	h.set (&qfields::gh_stamina_mult, 1.0f);
	bi::setorigin (h, xAt);
	int what = qstr::the_world.id ();
	if ((t != G->world) && (float)((int)E (t)->flags & (int)qk::FL_MONSTER))
	{
		h.set (&qfields::gh_mass, qc::VR_Grapple_MonsterMass (t));
		what = E (t)->classname.id ();
		if (E (h)->gh_mass >= qbi::cvar_hget (G->cvarh_vr_grapple_huge_mass))
		{
			h.set (&qfields::gh_class, qk::GH_HUGE);
		}
		else
		{
			if (E (h)->gh_mass <= qbi::cvar_hget (G->cvarh_vr_grapple_small_mass))
			{
				h.set (&qfields::gh_class, qk::GH_SMALL);
			}
			else
			{
				h.set (&qfields::gh_class, qk::GH_MEDIUM);
				// float movable = t.movetype == MOVETYPE_STEP || t.movetype == MOVETYPE_WALK || t.movetype == MOVETYPE_TOSS ||
			}
		}
		float movable = (E (t)->movetype == qk::MOVETYPE_STEP) || (E (t)->movetype == qk::MOVETYPE_WALK) ||
		                (E (t)->movetype == qk::MOVETYPE_TOSS) || (E (t)->movetype == qk::MOVETYPE_BOUNCE) ||
		                (E (t)->movetype == qk::MOVETYPE_FLY);
		if ((E (h)->gh_class == qk::GH_HUGE) || (!movable))
		{
			h.set (&qfields::gh_kind, qk::GH_ANCHOR);
		}
		else
		{
			h.set (&qfields::gh_kind, qk::GH_MONSTER);
			// (the highlight log: vr_highlights.qc)
			bi::highlight (qstr::grapplepull, 0.0f, t, qstr::empty, 0.0f);
			if (E (h)->gh_class == qk::GH_SMALL)
			{
				h.set (&qfields::gh_speed, qbi::cvar_hget (G->cvarh_vr_grapple_small_speed));
			}
			else
			{
				h.set (&qfields::gh_speed, qbi::cvar_hget (G->cvarh_vr_grapple_medium_speed));
			}
		}
	}
	else
	{
		if (qc::VR_Grapple_IsProp (t) || (E (t)->vr_rigid && (E (t)->solid == qk::SOLID_BBOX)))
		{
			bi::propvalue (t, qstr::mass);
			h.set (&qfields::gh_mass, qbi::max_ (0.0500000007f, F (OFS_RETURN)));
			what = E (t)->classname.id ();
			if (QCPP_SEQ (what, G->string_null))
			{
				// (ammo and health boxes have none)
				what = E (t)->model.id ();
			}
			if (E (h)->gh_mass >= qbi::cvar_hget (G->cvarh_vr_grapple_prop_anchor))
			{
				h.set (&qfields::gh_kind, qk::GH_ANCHOR);
				// (it stays on its surface as it turns)
				h.set (&qfields::gh_turned, 1.0f);
			}
			else
			{
				h.set (&qfields::gh_kind, qk::GH_PROP);
				float light = qbi::max_ (0.00999999978f, qbi::cvar_hget (G->cvarh_vr_grapple_prop_light));
				F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_grapple_prop_speed);
				F (OFS_PARM0) = 1.0f;
				F (OFS_PARM1) = light / E (h)->gh_mass;
				t0 = QI (F (OFS_RETURN));
				QCPP_BUILTIN (157278, 2, 57); // min
				h.set (&qfields::gh_speed, QF (t0) * F (OFS_RETURN));
				if (qc::VR_Grapple_IsPlainPickup (t) != 0.0f)
				{
					t.set (&qfields::movetype, qk::MOVETYPE_FLY);
					t.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
					t.set (&qfields::flags, E (t)->flags - (float)((int)E (t)->flags & (int)qk::FL_ONGROUND));
				}
				else if (E (t)->movetype == qk::MOVETYPE_NONE)
				{
					qc::VR_Carry_Loose (t);
					t.set (&qfields::velocity, E (t)->velocity + (flight * 60.0f));
				}
			}
		}
		else
		{
			h.set (&qfields::gh_kind, qk::GH_ANCHOR);
			if (t != G->world)
			{
				what = E (t)->classname.id ();
			}
		}
	}
	h.set (&qfields::gh_ofs, qc::VR_Grapple_Local (h, t, xAt));
	if (qbi::cvar_hget (G->cvarh_vr_grapple_shootable) && (t == G->world || E (t)->solid == qk::SOLID_BSP))
	{
		qc::VR_Grapple_SetShootable (h, 1.0f);
	}
	qc::VR_Grapple_FindGun (h);
	t0 = QI (qc::VR_Grapple_MaxLen ());
	glm::vec3 v0 = qc::VR_Grapple_HookPoint (h);
	float t91 = qbi::vlen (v0 - qc::VR_Grapple_RopeEnd (h));
	h.set (&qfields::gh_len, qbi::min_ (QF (t0), t91));
	float xHand = -1.0f;
	int oldSelf = G->self.ofs ();
	if (G->gg_where == qk::GW_HAND)
	{
		xHand = G->gg_hand;
		G->self = G->gg_player;
	}
	qc::VR_Grapple_Haptic (game::self (), xHand, 0.100000001f, 120.0f, 0.800000012f);
	if (qc::VR_Grapple_Debug () != 0.0f)
	{
		int kind = qstr::stays_the_reel_pulls_you.id ();
		if (E (h)->gh_kind == qk::GH_PROP)
		{
			kind = bi::sprintf (qstr::comes_to_the_gun_at_0f, E (h)->gh_speed).id ();
		}
		else if (E (h)->gh_kind == qk::GH_MONSTER)
		{
			kind = bi::sprintf (qstr::s_comes_to_you_at_0f,
			                    E (h)->gh_class == qk::GH_SMALL ? qstr::small_.id () : qstr::medium.id (),
			                    E (h)->gh_speed)
			           .id ();
		}
		else if (E (h)->gh_class == qk::GH_HUGE)
		{
			kind = qstr::huge_the_reel_pulls_you.id ();
		}
		bi::dprint (bi::sprintf (qstr::grapple_hook_g_hand_g_bit, E (h)->gh_tag, xHand, what, E (h)->gh_mass, xAt));
		bi::dprint (bi::sprintf (qstr::the_gun_at_v_s_rope, G->gg_at, kind, E (h)->gh_len));
		if ((qc::VR_Grapple_Debug () >= 2.0f) && (t != G->world) && (E (t)->solid != qk::SOLID_BSP) &&
		    !(float)((int)E (t)->flags & (int)qk::FL_MONSTER))
		{
			glm::vec3 o = bi::modelpoint (t, E (t)->angles, glm::vec3 (0.0f, 0.0f, 0.0f));
			bi::dprint (bi::sprintf (qstr::grapple_bitten_box_origin_v_nl, E (t)->origin + o));
			bi::dprint (bi::sprintf (qstr::grapple_bitten_box_x_v_nl,
			                         bi::modelpoint (t, E (t)->angles, glm::vec3 (1.0f, 0.0f, 0.0f)) - o));
			bi::dprint (bi::sprintf (qstr::grapple_bitten_box_y_v_nl,
			                         bi::modelpoint (t, E (t)->angles, glm::vec3 (0.0f, 1.0f, 0.0f)) - o));
			bi::dprint (bi::sprintf (qstr::grapple_bitten_box_z_v_nl,
			                         bi::modelpoint (t, E (t)->angles, glm::vec3 (0.0f, 0.0f, 1.0f)) - o));
		}
	}
	G->self = Ent (oldSelf);
}

// vr_grapple.qc:1249
void GrappleAnchor ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::GrappleAnchor);
	if (E (G->self)->gh_state != qk::GS_FLYING)
	{
		return;
	}
	// don't hook the guy that fired it (nor another hook)
	if ((G->other == E (G->self)->owner) || QCPP_SEQ (E (G->other)->classname, qstr::hook))
	{
		return;
	}
	qc::VR_Grapple_FindGun (G->self);
	// nor who holds its gun now
	if ((G->other == G->gg_player) && (G->gg_player != G->world))
	{
		return;
	}
	int holder = G->self.ofs ();
	if (G->gg_player != G->world)
	{
		holder = G->gg_player.ofs ();
	}
	if (bi::pointcontents (E (G->self)->origin) == qk::CONTENT_SKY)
	{
		bi::setorigin (G->self, E (G->self)->origin - (qbi::normalize (E (G->self)->velocity) * 8.0f));
		qc::VR_Grapple_Free (G->self, qstr::the_sky, 0.0f);
		return;
	}
	if (QCPP_SEQ (E (G->other)->classname, qstr::player))
	{
		if (E (G->other)->steam == E (E (G->self)->owner)->steam)
		{
			// PGM - fix drift after teammate hit  01/20/97
			qc::VR_Grapple_Free (G->self, qstr::glanced_off_a_teammate, 0.0f);
			return;
		}
		qc::VR_SoundVaried (G->self, qk::CHAN_WEAPON, qstr::vr_blade_flesh_in_wav, 1.0f, qk::ATTN_NORM);
		if (qc::T_Damage (G->other, G->self, Ent (QI (E (G->self)->owner.bits ())), 10.0f) != 0.0f)
		{
			qc::VR_QuadSound (Ent (QI (E (G->self)->owner.bits ())), qstr::the_hook_bit);
		}
	}
	else
	{
		qc::VR_SoundVaried (G->self, qk::CHAN_WEAPON, qstr::player_axhit2_wav, 1.0f, qk::ATTN_NORM);
		if (E (G->other)->takedamage != 0.0f)
		{
			qc::T_Damage (G->other, G->self, Ent (QI (E (G->self)->owner.bits ())), 1.0f);
		}
	}
	qc::VR_SoundVaried (Ent (holder), qk::CHAN_WEAPON, qstr::weapons_tink1_wav, 1.0f, qk::ATTN_NORM);
	// particle2(self.origin, '0 0 0', QVR_PARTICLE_PRESET_BULLETPUFF, 48);
	bi::particle2 (E (G->self)->origin, glm::vec3 (0.0f, 0.0f, 0.0f), 0.0f, 48.0f);
	if ((G->other != G->world) && (E (G->other)->health <= 0.0f) && (float)((int)E (G->other)->flags & (int)qk::FL_MONSTER))
	{
		qc::VR_Grapple_Free (G->self, qstr::what_it_hit_is_dead, 0.0f);
		return;
	}
	qc::VR_Grapple_Bite (G->self, G->other, E (G->self)->origin);
}

// vr_grapple.qc:1319
float VR_Grapple_FlightProps (Ent h)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Grapple_FlightProps);
	float t90;
	glm::vec3 a = E (h)->origin;
	glm::vec3 b = a + (E (h)->velocity * G->frametime);
	float len = qbi::vlen (b - a);
	if (len < 0.100000001f)
	{
		return 0.0f;
	}
	bi::traceline (a, b, 0.0f, h);
	float before = G->trace_fraction;
	int best = G->world.ofs ();
	float bestT = before;
	RadiusList inRange ((a + b) * 0.5f, (len * 0.5f) + 64.0f);
	int e = inRange.next ();
	while (frame.turn () && e)
	{
		float t0 = (e != h.ofs ()) && (e != G->gg_ent.ofs ()) && (e != G->gg_player.ofs ());
		if (QI (t0))
		{
			t90 = qc::VR_Grapple_IsProp (Ent (e));
		}
		if (t0 && t90)
		{
			float m = -3.0f;
			float t = -1.0f;
			if (QCPP_SEQ (E (e)->classname, qstr::thrown_weapon) || E (e)->vr_rigid)
			{
				m = bi::hitmodel_any (Ent (e), a, b, 0.5f);
				if ((qc::VR_Grapple_Debug () >= 2.0f) && (m != -1.0f))
				{
					int ternary = QI (QCPP_SNE (E (e)->classname, G->string_null))
					                  ? E (e)->classname.id ()
					                  : E (e)->model.id ();
					int ternary_77514 = m == -2.0f ? qstr::none_its_box.id () : bi::sprintf (qstr::hit_at_2f, m).id ();
					bi::dprint (
					    bi::sprintf (qstr::grapple_flight_past_s_at_v, ternary, E (e)->origin, E (e)->angles, ternary_77514));
				}
				t = m;
			}
			if ((m == -2.0f) || (m == -3.0f))
			{
				t = qc::VR_SegmentBox (a,
				                       b,
				                       E (e)->absmin - glm::vec3 (0.5f, 0.5f, 0.5f),
				                       E (e)->absmax + glm::vec3 (0.5f, 0.5f, 0.5f));
				if ((t >= 0.0f) && (t < bestT) && (m == -3.0f))
				{
					m = bi::hitmodel_any (Ent (e), a, b, 0.5f);
					if (qc::VR_Grapple_Debug () >= 2.0f)
					{
						int ternary_77515 = QI (QCPP_SNE (E (e)->classname, G->string_null)) ? E (e)->classname.id ()
						                                                                     : E (e)->model.id ();
						int ternary_77516 = m == -2.0f ? qstr::none_the_box.id ()
						                               : (m == -1.0f ? qstr::missed.id ()
						                                             : bi::sprintf (qstr::hit_at_2f, m).id ());
						bi::dprint (bi::sprintf (qstr::grapple_flight_through_s_s_box,
						                         ternary_77515,
						                         E (e)->absmin,
						                         E (e)->absmax,
						                         E (e)->model.bits (),
						                         t,
						                         ternary_77516));
					}
					if (m != -2.0f)
					{
						t = m;
					}
				}
			}
			if ((t >= 0.0f) && (t < bestT))
			{
				bestT = t;
				best = e;
			}
		}
		e = inRange.next ();
	}
	if (best == G->world.ofs ())
	{
		return 0.0f;
	}
	float exact = bi::hitmodel_any (Ent (best), a, b, 0.0f);
	if (exact == -2.0f)
	{
		exact = qc::VR_SegmentBox (a, b, E (best)->absmin, E (best)->absmax);
	}
	if ((exact >= 0.0f) && (exact >= bestT) && (exact <= before))
	{
		bestT = exact;
	}
	glm::vec3 at = a + ((b - a) * bestT);
	qc::VR_SoundVaried (h, qk::CHAN_WEAPON, qstr::player_axhit2_wav, 0.699999988f, qk::ATTN_NORM);
	if (G->gg_player != G->world)
	{
		qc::VR_SoundVaried (G->gg_player, qk::CHAN_WEAPON, qstr::weapons_tink1_wav, 1.0f, qk::ATTN_NORM);
	}
	// particle2(at, '0 0 0', QVR_PARTICLE_PRESET_BULLETPUFF, 16);
	bi::particle2 (at, glm::vec3 (0.0f, 0.0f, 0.0f), 0.0f, 16.0f);
	qc::VR_Grapple_Bite (h, Ent (best), at);
	return 1.0f;
}

// vr_grapple.qc:1410
void W_FireGrapple (Ent self, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::W_FireGrapple);
	// (its hook out: it fires only once the hook is back)
	if (qc::getHookOut (self, xHand) != 0.0f)
	{
		return;
	}
	qc::VRGunHaptic (self, xHand, 0.550000012f, 75.0f, 1.0f);
	bi::particle2 ((self->muzzlepos * float (xHand != qk::cVR_OffHand)) +
	                   (self->offmuzzlepos * float (xHand == qk::cVR_OffHand)),
	               glm::vec3 (0.0f, 0.0f, 0.0f),
	               qk::QVR_PARTICLE_PRESET_SPARKS,
	               8.0f);
	bi::particle2 ((self->muzzlepos * float (xHand != qk::cVR_OffHand)) +
	                   (self->offmuzzlepos * float (xHand == qk::cVR_OffHand)),
	               glm::vec3 (0.0f, 0.0f, 0.0f),
	               qk::QVR_PARTICLE_PRESET_GUNSMOKE,
	               1.0f);
	// bump him
	QSETF (self, fld::punchangle_x, 157811, -2.0f);
	qc::sound (self, qk::CHAN_WEAPON, qstr::weapons_chain1_wav, 1.0f, qk::ATTN_NORM);
	float tag = qc::VR_Grapple_NewTag ();
	float t90 = qc::VR_Grapple_WithTag ((self->weaponflags * (xHand != qk::cVR_OffHand)) +
	                                        (self->weaponflags2 * (xHand == qk::cVR_OffHand)),
	                                    tag);
	qc::VRSetEntWeaponFlags (self, xHand, t90);
	int newmis = bi::spawn ().ofs ();
	Ent (newmis).set (&qfields::movetype, qk::MOVETYPE_FLYMISSILE);
	Ent (newmis).set (&qfields::solid, qk::SOLID_BBOX);
	// newmis belongs to me
	Ent (newmis).set (&qfields::owner, self);
	Ent (newmis).set (&qfields::classname, qstr::hook);
	// hooks only on a monster's model (vr_hit_tolerance_grapple)
	Ent (newmis).set (&qfields::vr_hitclass, qk::HITCLASS_GRAPPLE);
	Ent (newmis).set (&qfields::gh_tag, tag);
	Ent (newmis).set (&qfields::gh_state, qk::GS_FLYING);
	Ent (newmis).set (&qfields::gh_state_at, G->time);
	// newmis.gh_kind = GH_FLYING;
	Ent (newmis).set (&qfields::gh_kind, 0.0f);
	Ent (newmis).set (&qfields::gh_where, qk::GW_HAND);
	Ent (newmis).set (&qfields::gh_wplayer, self);
	Ent (newmis).set (&qfields::gh_whand, xHand);
	Ent (newmis).set (&qfields::gh_trig,
	                  (self->button0 * (xHand != qk::cVR_OffHand)) + (self->button3 * (xHand == qk::cVR_OffHand)));
	// (held already: not a press for the unreel)
	float t18 = !(!(float)((int)self->vrbits0 &
	                       (int)((4194304.0f * (xHand != qk::cVR_OffHand)) + (2097152.0f * (xHand == qk::cVR_OffHand)))));
	Ent (newmis).set (&qfields::gh_unreel_held, t18);
	bi::makevectors (qc::VRGetWeaponFireRot (self, xHand));
	Ent (newmis).set (&qfields::velocity, G->v_forward * 1500.0f);
	QSETV (OFS_RETURN, qc::vrProjectileVelocity (self, xHand, qk::VR_PROJK_FAST));
	Ent (newmis).set (&qfields::velocity, E (newmis)->velocity + QV (OFS_RETURN));
	Ent (newmis).set (&qfields::angles, bi::vectoangles (G->v_forward));
	Ent (newmis).set (&qfields::touch, game::Fn (fnum::GrappleAnchor));
	Ent (newmis).set (&qfields::think, game::Fn (fnum::VR_Grapple_FlightOver));
	Ent (newmis).set (&qfields::nextthink, G->time + 1.79999995f);
	// hook spread
	Ent (newmis).set (&qfields::frame, 1.0f);
	bi::setmodel (Ent (newmis), qstr::progs_hook_mdl);
	// (the rope's end on it follows: VR_Grapple_HookScale)
	Ent (newmis).set (&qfields::scale, qc::VR_Grapple_NewHookScale ());
	glm::vec3 v10 = (self->muzzlepos * float (xHand != qk::cVR_OffHand)) +
	                (self->offmuzzlepos * float (xHand == qk::cVR_OffHand));
	bi::setorigin (Ent (newmis), v10 + (G->v_forward * 6.0f));
	bi::setsize (Ent (newmis), glm::vec3 (0.0f, 0.0f, 0.0f), glm::vec3 (0.0f, 0.0f, 0.0f));
	if (qc::VR_Grapple_Debug () != 0.0f)
	{
		bi::dprint (bi::sprintf (qstr::grapple_hand_g_fires_hook_g, xHand, tag));
	}
}

// vr_grapple.qc:1477
void VR_Grapple_Taut (Ent self, Ent, float xHand, float xSpeed)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Grapple_Taut);
	if (xSpeed < 120.0f)
	{
		return;
	}
	float k = qbi::min_ (1.0f, (xSpeed - 120.0f) / 500.0f);
	float t4 = (qk::CHAN_HAND * (xHand != qk::cVR_OffHand)) + (qk::CHAN_HAND2 * (xHand == qk::cVR_OffHand));
	qc::sound (self, t4, qstr::vr_grapple_taut_wav, 0.349999994f + (0.649999976f * k), qk::ATTN_NORM);
	qc::VR_Grapple_Haptic (self, xHand, 0.0799999982f, 70.0f, 0.300000012f + (0.699999988f * k));
	if (qc::VR_Grapple_Debug () != 0.0f)
	{
		bi::dprint (bi::sprintf (qstr::grapple_rope_taut_at_0f_u, xSpeed));
	}
}

// vr_grapple.qc:1498
void VR_Grapple_PullProp (Ent t, glm::vec3 xAt, glm::vec3 xVel)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Grapple_PullProp);
	float speed = qbi::vlen (xVel);
	if (speed < 0.5f)
	{
		return;
	}
	if (bi::physicspush (t, xAt, xVel) != 0.0f)
	{
		return;
	}
	glm::vec3 dir = xVel * (1.0f / speed);
	float along = qdot (E (t)->velocity, dir);
	if (along < speed)
	{
		t.set (&qfields::velocity, E (t)->velocity + (dir * (speed - along)));
	}
	t.set (&qfields::flags, E (t)->flags - (float)((int)E (t)->flags & (int)qk::FL_ONGROUND));
}

// vr_grapple.qc:1522
void VR_Grapple_MoveMonster (Ent h, Ent m, glm::vec3 xDir, float xSpeed)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Grapple_MoveMonster);
	// if(m.flags & (FL_FLY | FL_SWIM))
	if ((float)((int)E (m)->flags & (int)3.0f) != 0.0f)
	{
		bi::tracebox (E (m)->origin, E (m)->mins, E (m)->maxs, E (m)->origin + ((xDir * xSpeed) * G->frametime), 0.0f, m);
		if (G->trace_startsolid || G->trace_allsolid)
		{
			return;
		}
		// (the sky is not)
		if ((float)((int)E (m)->flags & (int)qk::FL_SWIM) && !qc::VR_IsLiquid (bi::pointcontents (G->trace_endpos)))
		{
			return;
		}
		bi::setorigin (m, G->trace_endpos);
		return;
	}
	float g_ = (qbi::cvar_hget (G->cvarh_sv_gravity) * (E (m)->gravity != 0.0f ? E (m)->gravity : 1.0f)) * G->frametime;
	if ((E (h)->gh_class == qk::GH_SMALL) && (xDir.z > 0.600000024f))
	{
		m.set (&qfields::velocity, (xDir * xSpeed) + (glm::vec3 (0.0f, 0.0f, 1.0f) * g_));
		m.set (&qfields::flags, E (m)->flags - (float)((int)E (m)->flags & (int)qk::FL_ONGROUND));
		return;
	}
	glm::vec3 flat = xDir;
	flat.z = 0.0f;
	float f = qbi::vlen (flat);
	if (f < 0.0500000007f)
	{
		return;
	}
	flat = flat * (1.0f / f);
	float speed = xSpeed * f;
	QSETF (m, fld::velocity, 158084, flat.x * speed);
	QSETF (m, fld::velocity_y, 158087, flat.y * speed);
	if ((float)((int)E (m)->flags & (int)qk::FL_ONGROUND) != 0.0f)
	{
		// its feet off the floor this frame (as the slide keeps them)
		QSETF (m, fld::velocity_z, 158093, g_);
		m.set (&qfields::flags, E (m)->flags - qk::FL_ONGROUND);
	}
	if (E (m)->movetype == qk::MOVETYPE_STEP)
	{
		qc::VR_Shove_Start (m, flat, speed);
	}
}

// vr_grapple.qc:1570
void VR_Grapple_Stagger (Ent m)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Grapple_Stagger);
	if ((E (m)->health <= 0.0f) || !(E (m)->th_pain))
	{
		return;
	}
	// over every pain's chance to shrug it off (a scrag's is random() * 70)
	float amount = 70.0f;
	if (QCPP_SEQ (E (m)->classname, qstr::monster_zombie))
	{
		amount = 20.0f;
	}
	int oldSelf = G->self.ofs ();
	G->self = m;
	m.set (&qfields::pain_finished, 0.0f);
	QCALLD (E (m)->th_pain, oldSelf, amount);
	m.set (&qfields::attack_finished, G->time + 1.0f);
	G->self = Ent (oldSelf);
	if (qc::VR_Grapple_Debug () != 0.0f)
	{
		bi::dprint (bi::sprintf (qstr::grapple_s_staggered_nl, E (m)->classname.bits ()));
	}
}

// vr_grapple.qc:1598
float VR_Grapple_TargetGone (Ent h)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Grapple_TargetGone);
	int t = E (h)->enemy.ofs ();
	if (t == G->world.ofs ())
	{
		return 0.0f;
	}
	if (QCPP_SEQ (E (t)->model, G->string_null))
	{
		// freed, or taken (a pickup's model goes)
		return 1.0f;
	}
	if (QCPP_SEQ (E (t)->classname, qstr::player))
	{
		return (E (t)->health <= 0.0f) || (E (t)->teleport_time > G->time);
	}
	if ((E (h)->gh_kind == qk::GH_MONSTER) || E (h)->gh_class)
	{
		return (E (t)->health <= 0.0f) || !(float)((int)E (t)->flags & (int)qk::FL_MONSTER);
	}
	if (E (h)->gh_mass > 0.0f)
	{
		return (E (t)->solid == qk::SOLID_NOT) && qc::VR_Grapple_Movable (Ent (t));
	}
	return 0.0f;
}

// vr_grapple.qc:1626
void VR_Grapple_AutoPull (Ent self, Ent h, float)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Grapple_AutoPull);
	QSETV (OFS_RETURN, qc::VR_Grapple_HookPoint (h));
	glm::vec3 vel = QV (OFS_RETURN) - G->gg_at;
	float v = qbi::vlen (vel);
	if (v >= 350.0f)
	{
		vel = qbi::normalize (vel) * 350.0f;
	}
	float dot = qdot (vel, self->velocity);
	if (dot < 0.0f || qbi::vlen (self->velocity) < 800.0f)
	{
		self.set (&qfields::velocity, self->velocity + ((vel * 8.0f) * G->frametime));
	}
	self.set (&qfields::flags, self->flags - (float)((int)self->flags & (int)qk::FL_ONGROUND));
}

// vr_grapple.qc:1643
void VR_Grapple_ReelFeel (Ent self, Ent h, float xHand, float xLoad, float xMoving)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Grapple_ReelFeel);
	if (G->time >= E (h)->gh_sound_at)
	{
		if (xMoving != 0.0f)
		{
			qc::sound (self,
			           (qk::CHAN_HAND * (xHand != qk::cVR_OffHand)) + (qk::CHAN_HAND2 * (xHand == qk::cVR_OffHand)),
			           qstr::vr_grapple_reel_wav,
			           0.550000012f,
			           qk::ATTN_NORM);
		}
		h.set (&qfields::gh_sound_at, G->time + (0.25f * (1.0f + (0.600000024f * xLoad))));
	}
	if (G->time >= E (h)->gh_haptic_at)
	{
		float amp = 0.119999997f + (0.349999994f * xLoad);
		if (!QI (xMoving))
		{
			amp = 0.550000012f;
		}
		qc::VR_Grapple_Haptic (self, xHand, 0.0599999987f, 90.0f + (60.0f * (1.0f - xLoad)), amp);
		h.set (&qfields::gh_haptic_at, G->time + 0.0500000007f);
	}
}

// vr_grapple.qc:1667
void VR_Grapple_Stamina (Ent self, Ent h)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Grapple_Stamina);
	float cost = qbi::cvar_hget (G->cvarh_vr_grapple_stamina);
	if (cost <= 0.0f || !qc::VR_Stamina_On ())
	{
		h.set (&qfields::gh_stamina_mult, 1.0f);
		return;
	}
	if (G->time < E (h)->gh_stamina_at)
	{
		return;
	}
	h.set (&qfields::gh_stamina_at, G->time + 0.25f);
	float share = qc::VR_Stamina_Effort (self, cost * 0.25f, qstr::grapple_reel);
	h.set (&qfields::gh_stamina_mult, 1.0f);
	if (share < 1.0f)
	{
		h.set (&qfields::gh_stamina_mult, 0.25f);
	}
}

// vr_grapple.qc:1692
void VR_Grapple_Log (Ent h, float xHand, float xDist, float xSpeed, game::Str xWho)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Grapple_Log);
	if (!qc::VR_Grapple_Debug () || G->time < E (h)->gh_log_at)
	{
		return;
	}
	float rate = 0.0f;
	if (E (h)->gh_log_at > 0.0f && E (h)->gh_log_d > 0.0f)
	{
		rate = (E (h)->gh_log_d - xDist) / (G->time - (E (h)->gh_log_at - 0.25f));
	}
	h.set (&qfields::gh_log_at, G->time + 0.25f);
	h.set (&qfields::gh_log_d, xDist);
	bi::dprint (bi::sprintf (qstr::grapple_hand_g_reels_s_0f,
	                         xHand,
	                         xWho,
	                         xDist,
	                         E (h)->gh_len,
	                         rate,
	                         xSpeed,
	                         E (h)->gh_speed * E (h)->gh_stamina_mult));
}

// vr_grapple.qc:1717
float VR_Grapple_UnreelButton (Ent self, Ent h, float xHand, float xHeld, float xReeling)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Grapple_UnreelButton);
	float held = xHeld;
	// (jumping: the jump key's press jumped, or it is held on the ground or swimming)
	float grounded = 0.0f;
	if (qbi::cvar_hget (G->cvarh_vr_grapple_unreel_airborne) != 0.0f)
	{
		if (!QI ((float)((int)self->flags & (int)qk::FL_JUMPRELEASED)))
		{
			// (PlayerJump cleared .button2 as it jumped)
			grounded = 1.0f;
		}
		else
		{
			float t0 = self->button2;
			float t1 = t0 != 0.0f;
			if (QI (t1))
			{
				t1 = (float)((int)self->flags & (int)qk::FL_ONGROUND);
			}
			if (t0 && t1)
			{
				grounded = 1.0f;
			}
			else
			{
				if (self->button2 && (self->waterlevel >= 2.0f))
				{
					// (A swims up)
					grounded = 1.0f;
				}
			}
		}
	}
	if (!QI (held))
	{
		h.set (&qfields::gh_unreel_armed, 0.0f);
	}
	else if (!QI (E (h)->gh_unreel_held))
	{
		h.set (&qfields::gh_unreel_armed, 0.0f);
		if (!QI (grounded))
		{
			h.set (&qfields::gh_unreel_armed, 1.0f);
		}
		if (qc::VR_Grapple_Debug () && grounded)
		{
			bi::dprint (bi::sprintf (qstr::grapple_hand_g_unreel_button_on, xHand));
		}
	}
	else if (grounded != 0.0f)
	{
		// (the jump key came a frame after the button: it jumped)
		h.set (&qfields::gh_unreel_armed, 0.0f);
	}
	h.set (&qfields::gh_unreel_held, held);
	if ((((!held || !E (h)->gh_unreel_armed) || grounded) || xReeling) ||
	    qbi::cvar_hget (G->cvarh_vr_grapple_unreel_speed) <= 0.0f)
	{
		return 0.0f;
	}
	return 1.0f;
}

// vr_grapple.qc:1767
void VR_Grapple_Payout (Ent h, float xUnreeling, float xReeling)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Grapple_Payout);
	float full = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_grapple_unreel_speed));
	if (xReeling != 0.0f)
	{
		h.set (&qfields::gh_payout, 0.0f);
		return;
	}
	if (xUnreeling != 0.0f)
	{
		float t91 = qbi::max_ (0.200000003f * full,
		                       qbi::min_ (full, E (h)->gh_payout + (((0.800000012f * full) / qk::GH_RAMP) * G->frametime)));
		h.set (&qfields::gh_payout, t91);
		return;
	}
	h.set (&qfields::gh_payout, qbi::max_ (0.0f, E (h)->gh_payout - (qk::GH_BRAKE * G->frametime)));
}

// vr_grapple.qc:1788
float VR_Grapple_LoadRests (Ent self, Ent h)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Grapple_LoadRests);
	if ((E (h)->gh_kind == qk::GH_PROP) || (E (h)->gh_kind == qk::GH_MONSTER))
	{
		int t = E (h)->enemy.ofs ();
		if (t == G->world.ofs ())
		{
			t = h.ofs ();
		}
		if (E (h)->gh_kind == qk::GH_MONSTER)
		{
			return (float)((int)E (t)->flags & (int)qk::FL_ONGROUND) != 0.0f;
		}
		return float (!qc::VR_Grapple_Hangs (Ent (t)));
	}
	return (float)((int)self->flags & (int)qk::FL_ONGROUND) != 0.0f;
}

// vr_grapple.qc:1812
void VR_Grapple_Unwind (Ent self, Ent h, float xHand, float xUnreeling)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Grapple_Unwind);
	float d = G->gr_path;
	float speed = E (h)->gh_payout;
	float was = E (h)->gh_len;
	float room = qk::GH_PAYOUT_SLACK;
	if (qc::VR_Grapple_LoadRests (self, h) != 0.0f)
	{
		room = qbi::max_ (qk::GH_PAYOUT_SLACK, qbi::cvar_hget (G->cvarh_vr_grapple_unreel_slack));
	}
	float len = qbi::min_ (E (h)->gh_len + (speed * G->frametime), qbi::max_ (E (h)->gh_len, d + room));
	float t90 = qc::VR_Grapple_MaxLen ();
	h.set (&qfields::gh_len, qbi::max_ (E (h)->gh_len, qbi::min_ (len, t90)));
	// paid out now (units/s)
	float rate = (E (h)->gh_len - was) / qbi::max_ (0.00100000005f, G->frametime);
	float moving = 0.0f;
	if ((xUnreeling && (rate > (0.25f * speed))) && (rate > 10.0f))
	{
		moving = 1.0f;
	}
	// you
	float load = 0.600000024f;
	if (E (h)->gh_kind == qk::GH_PROP)
	{
		load = 0.200000003f +
		       (0.800000012f *
		        qbi::min_ (1.0f, E (h)->gh_mass / qbi::max_ (1.0f, qbi::cvar_hget (G->cvarh_vr_grapple_prop_anchor))));
	}
	else if (E (h)->gh_kind == qk::GH_MONSTER)
	{
		load = 0.449999988f;
		if (E (h)->gh_class == qk::GH_MEDIUM)
		{
			load = 0.850000024f;
		}
	}
	if (G->time >= E (h)->gh_sound_at)
	{
		if (moving != 0.0f)
		{
			qc::sound (self,
			           (qk::CHAN_HAND * (xHand != qk::cVR_OffHand)) + (qk::CHAN_HAND2 * (xHand == qk::cVR_OffHand)),
			           qstr::vr_grapple_unreel_wav,
			           0.5f,
			           qk::ATTN_NORM);
		}
		h.set (&qfields::gh_sound_at, G->time + 0.25f);
	}
	if (G->time >= E (h)->gh_haptic_at)
	{
		if (moving != 0.0f)
		{
			qc::VR_Grapple_Haptic (self, xHand, 0.0250000004f, 200.0f + (60.0f * (1.0f - load)), 0.0799999982f + (0.25f * load));
		}
		h.set (&qfields::gh_haptic_at, G->time + 0.0350000001f);
	}
	if (qc::VR_Grapple_Debug () && (G->time >= E (h)->gh_log_at || (!xUnreeling && E (h)->gh_payout <= 0.0f)))
	{
		h.set (&qfields::gh_log_at, G->time + 0.25f);
		bi::dprint (bi::sprintf (qstr::grapple_hand_g_unreels_rope_1f,
		                         xHand,
		                         E (h)->gh_len,
		                         d,
		                         rate,
		                         speed,
		                         (float)((int)self->flags & (int)qk::FL_ONGROUND),
		                         self->origin));
	}
}

// vr_grapple.qc:1871
float VR_Grapple_Hangs (Ent t)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Grapple_Hangs);
	glm::vec3 c = (E (t)->absmin + E (t)->absmax) * 0.5f;
	// (the world, doors, props: not you)
	bi::traceline (c, c - (glm::vec3 (0.0f, 0.0f, 1.0f) * ((0.5f * (E (t)->absmax.z - E (t)->absmin.z)) + 3.0f)), 1.0f, t);
	return G->trace_fraction >= 1.0f;
}

// vr_grapple.qc:1883
void VR_Grapple_LoadMotion (Ent self, Ent h, Ent t)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Grapple_LoadMotion);
	glm::vec3 pv = self->velocity;
	pv.z = 0.0f;
	glm::vec3 dv = pv - E (h)->gh_pvel;
	if ((G->time - E (h)->gh_pvel_at) > 0.100000001f)
	{
		// (the first frame, or after a while: nothing to share)
		dv = glm::vec3 (0.0f, 0.0f, 0.0f);
	}
	h.set (&qfields::gh_pvel, pv);
	h.set (&qfields::gh_pvel_at, G->time);
	if (!QI (qc::VR_Grapple_Movable (t)))
	{
		return;
	}
	float hangs = qc::VR_Grapple_Hangs (t);
	glm::vec3 add = glm::vec3 (0.0f, 0.0f, 0.0f);
	float share = qbi::min_ (1.0f, qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_grapple_move_share)));
	if ((hangs && (share > 0.0f) && (float)((int)self->flags & (int)qk::FL_ONGROUND)) && qbi::vlen (dv) < 600.0f)
	{
		add = dv * share;
	}
	float keep = 1.0f;
	if (hangs != 0.0f)
	{
		keep = qbi::max_ (0.0f, 1.0f - (qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_grapple_load_drag)) * G->frametime));
	}
	float cap = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_grapple_load_max_speed));
	if (((qc::VR_Grapple_Debug () >= 2.0f) && (cap > 0.0f)) && qbi::vlen (E (t)->velocity - self->velocity) > cap)
	{
		bi::dprint (
		    bi::sprintf (qstr::grapple_hook_g_s_load_at, E (h)->gh_tag, qbi::vlen (E (t)->velocity - self->velocity), cap));
	}
	if (bi::physicsdamp (t, self->velocity, keep, keep, cap, add) != 0.0f)
	{
		// (on its body: the rope's pull this frame adds to it)
		return;
	}
	glm::vec3 rel = (E (t)->velocity - self->velocity) * keep;
	float rs = qbi::vlen (rel);
	if ((cap > 0.0f) && (rs > cap))
	{
		rel = rel * (cap / rs);
	}
	glm::vec3 v = (self->velocity + rel) + add;
	if (qbi::vlen (v - E (t)->velocity) > 0.25f)
	{
		t.set (&qfields::velocity, v);
	}
}

// vr_grapple.qc:1936
void VR_Grapple_Settle (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Grapple_Settle);
	if (!qc::VR_Grapple_Movable (e) || !qc::VR_Grapple_Hangs (e))
	{
		return;
	}
	float k = qbi::max_ (0.0f, 1.0f - (qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_grapple_hang_drag)) * G->frametime));
	float cap = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_grapple_load_max_speed));
	if (bi::physicsdamp (e, glm::vec3 (0.0f, 0.0f, 0.0f), k, k, cap, glm::vec3 (0.0f, 0.0f, 0.0f)) != 0.0f)
	{
		return;
	}
	glm::vec3 v = E (e)->velocity * k;
	float sp = qbi::vlen (v);
	if ((cap > 0.0f) && (sp > cap))
	{
		v = v * (cap / sp);
	}
	if (qbi::vlen (v - E (e)->velocity) > 0.0500000007f)
	{
		e.set (&qfields::velocity, v);
	}
	e.set (&qfields::avelocity, E (e)->avelocity * k);
}

// vr_grapple.qc:1966
float VR_Grapple_HoldBack (Ent h, float xOver, float xLoadComing)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Grapple_HoldBack);
	const Ent self = game::self ();
	if (xOver <= qk::GH_STUCK_OVER)
	{
		return 0.0f;
	}
	glm::vec3 toC = G->gr_pa - self->origin;
	float dc = qbi::vlen (toC);
	if (dc > 1.0f)
	{
		glm::vec3 n = toC * (1.0f / dc);
		float away = 0.0f - qdot (self->velocity, n);
		float free = qbi::max_ (0.0f, xLoadComing);
		if (away > free)
		{
			self.set (&qfields::velocity, self->velocity + (n * (away - free)));
			if (qc::VR_Grapple_Debug () && (G->time >= E (h)->gh_haptic_at))
			{
				h.set (&qfields::gh_haptic_at, G->time + 0.25f);
				bi::dprint (
				    bi::sprintf (qstr::grapple_hook_g_s_load_doesn, E (h)->gh_tag, xOver, xLoadComing, away, self->origin));
			}
		}
	}
	if (xOver <= qk::GH_SNAP_OVER)
	{
		return 0.0f;
	}
	if (E (h)->gh_state == qk::GS_LOOSE)
	{
		float t90 = qc::VR_Grapple_MaxLen ();
		if (G->gr_path >= t90)
		{
			qc::VR_Grapple_Retract (h, qstr::the_rope_at_its_longest);
			return 1.0f;
		}
		if (qc::VR_Grapple_Debug () != 0.0f)
		{
			bi::dprint (
			    bi::sprintf (qstr::grapple_hook_g_s_rope_gives, E (h)->gh_tag, E (h)->gh_len, G->gr_path - qk::GH_STUCK_OVER));
		}
		// (it gives)
		h.set (&qfields::gh_len, G->gr_path - qk::GH_STUCK_OVER);
		return 1.0f;
	}
	qc::VR_Grapple_Loosen (h, qstr::the_rope_overstretched);
	return 1.0f;
}

// vr_grapple.qc:2021
void VR_Grapple_ServicePlain (Ent h, float xHand, float xReeling)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Grapple_ServicePlain);
	int t = E (h)->enemy.ofs ();
	glm::vec3 at = qc::VR_Grapple_HookPoint (h);
	// (the rope's first corner from it: the gun, nothing in the way)
	glm::vec3 toGun = G->gr_pb - at;
	float d = qbi::vlen (toGun);
	glm::vec3 n = toGun * (1.0f / qbi::max_ (0.5f, d));
	d = d + G->gr_bb;
	float shortest = qk::GH_PROP_GAP + (0.5f * qbi::max_ (E (t)->size.x, qbi::max_ (E (t)->size.y, E (t)->size.z)));
	float want = 0.0f;
	if (xReeling != 0.0f)
	{
		want = bi::grapplereel (h, d, shortest);
		qc::VR_Grapple_ReelFeel (game::self (), h, xHand, 0.200000003f, 1.0f);
		qc::VR_Grapple_Log (h, xHand, d, qdot (E (t)->velocity, n), E (t)->classname);
	}
	float over = (d - E (h)->gh_len) - qk::GH_HOLD_SLACK;
	if (over > 0.0f)
	{
		want = qbi::max_ (want, qbi::min_ (qk::GH_HOLD_SPEED, over * 8.0f));
	}
	Ent (t).set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	if (want > 0.0f)
	{
		Ent (t).set (&qfields::velocity, E (G->self)->velocity + (n * want));
	}
	if (d <= (shortest + 8.0f))
	{
		bi::dprint (bi::sprintf (qstr::grapple_s_reeled_in_taken_nl, E (t)->classname.bits ()));
		int oldSelf = G->self.ofs ();
		int oldOther = G->other.ofs ();
		Ent (t).set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
		game::self ().set (&qfields::touchinghand, qk::cVR_FakeHand);
		Ent (t).set (&qfields::handtouch_hand, qk::cVR_FakeHand);
		Ent (t).set (&qfields::handtouch_ent, G->self);
		G->other = G->self;
		G->self = Ent (t);
		QCALLD (E (G->self)->handtouch);
		G->self = Ent (oldSelf);
		G->other = Ent (oldOther);
	}
}

// vr_grapple.qc:2069
float VR_Grapple_TowSpeed (Ent h)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Grapple_TowSpeed);
	float speed = qbi::cvar_hget (G->cvarh_vr_grapple_tow_speed);
	float light = qbi::max_ (0.100000001f, qbi::cvar_hget (G->cvarh_vr_grapple_tow_light));
	if (speed <= 0.0f || E (h)->gh_mass <= light)
	{
		return -1.0f;
	}
	return (speed * light) / E (h)->gh_mass;
}

// vr_grapple.qc:2082
void VR_Grapple_Tow (Ent self, Ent h, float xHand, glm::vec3 n)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Grapple_Tow);
	int ternary;
	float tow = qc::VR_Grapple_TowSpeed (h);
	if (tow < 0.0f || !(float)((int)self->flags & (int)qk::FL_ONGROUND))
	{
		return;
	}
	float away = qdot (self->velocity, n);
	if (away <= tow)
	{
		return;
	}
	glm::vec3 v0 = self->velocity - (n * (away - tow));
	self.set (&qfields::velocity, v0);
	if (qc::VR_Grapple_Debug () >= 2.0f && G->time >= E (h)->gh_log_at)
	{
		h.set (&qfields::gh_log_at, G->time + 0.25f);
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
}

// vr_grapple.qc:2103
void VR_Grapple_ServiceProp (Ent h, float xHand, float xReeling)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Grapple_ServiceProp);
	const Ent self = game::self ();
	int t = E (h)->enemy.ofs ();
	if (!QI (qc::VR_Grapple_Movable (Ent (t))))
	{
		float t90 = qc::VR_Grapple_MaxLen ();
		h.set (&qfields::gh_len, qbi::min_ (t90, qbi::max_ (E (h)->gh_len, G->gr_path)));
		return;
	}
	if (E (t)->movetype == qk::MOVETYPE_FLY && qc::VR_Grapple_IsPlainPickup (Ent (t)))
	{
		qc::VR_Grapple_ServicePlain (h, xHand, xReeling);
		return;
	}
	glm::vec3 at = qc::VR_Grapple_HookPoint (h);
	// (the rope's first corner from it: the gun, nothing in the way)
	glm::vec3 toGun = G->gr_pb - at;
	float d = qbi::vlen (toGun);
	if (d < 0.5f)
	{
		return;
	}
	glm::vec3 n = toGun * (1.0f / d);
	d = d + G->gr_bb;
	float shortest = qk::GH_PROP_GAP + (0.5f * qbi::max_ (E (t)->size.x, qbi::max_ (E (t)->size.y, E (t)->size.z)));
	if (t == h.ofs ())
	{
		shortest = qc::VR_Grapple_HookShortest ();
	}
	// how fast it comes, the player's own motion aside
	float closing = qdot (E (t)->velocity - self->velocity, n);
	float want = 0.0f;
	if (xReeling != 0.0f)
	{
		want = bi::grapplereel (h, d, shortest);
	}
	float over = (d - E (h)->gh_len) - qk::GH_HOLD_SLACK;
	if (over > 0.0f)
	{
		if (!QI (E (h)->gh_taut))
		{
			qc::VR_Grapple_Taut (self, h, xHand, 0.0f - closing);
		}
		h.set (&qfields::gh_taut, 1.0f);
		want = qbi::max_ (want, qbi::min_ (qk::GH_HOLD_SPEED, over * 8.0f));
	}
	else if (d < E (h)->gh_len)
	{
		h.set (&qfields::gh_taut, 0.0f);
	}
	if (qc::VR_Grapple_HoldBack (h, over, qdot (E (t)->velocity, n)) != 0.0f)
	{
		return;
	}
	if (qbi::cvar_hget (G->cvarh_vr_grapple_test_stuck) != 0.0f)
	{
		bi::physicsdamp (Ent (t), glm::vec3 (0.0f, 0.0f, 0.0f), 0.0f, 0.0f, 0.0f, glm::vec3 (0.0f, 0.0f, 0.0f));
		return;
	}
	qc::VR_Grapple_LoadMotion (self, h, Ent (t));
	if (((over > 0.0f) && !xReeling) || ((xReeling && (want > 0.0f)) && d > (shortest + 1.0f)))
	{
		qc::VR_Grapple_Tow (self, h, xHand, n);
	}
	closing = qdot (E (t)->velocity - self->velocity, n);
	// (a slack rope pulls nothing: going away from it doesn't drag it along)
	if ((want > 0.0f) && (closing < want))
	{
		float absWant = want + qdot (self->velocity, n);
		if (absWant > 0.0f)
		{
			qc::VR_Grapple_PullProp (Ent (t), at, n * absWant);
		}
	}
	else
	{
		if (xReeling && (closing > (want + 40.0f)))
		{
			Ent (t).set (&qfields::velocity, E (t)->velocity - (n * (closing - want)));
		}
		else
		{
			if ((E (h)->gh_len <= (shortest + 1.0f)) && (d <= (E (h)->gh_len + qk::GH_HOLD_SLACK)) &&
			    (E (h)->gh_payout <= 0.0f))
			{
				Ent (t).set (&qfields::velocity,
				             E (t)->velocity + ((self->velocity - E (t)->velocity) * qbi::min_ (1.0f, 3.0f * G->frametime)));
			}
		}
	}
	if (xReeling != 0.0f)
	{
		float load = qbi::min_ (1.0f, E (h)->gh_mass / qbi::max_ (1.0f, qbi::cvar_hget (G->cvarh_vr_grapple_prop_anchor)));
		// (not `x = a || b`: see the fteqcc notes)
		float moving = 0.0f;
		if (closing > 20.0f || d < (shortest + 8.0f))
		{
			moving = 1.0f;
		}
		qc::VR_Grapple_ReelFeel (self, h, xHand, 0.200000003f + (0.800000012f * load), moving);
		bi::sprintf (qstr::s_1f_kg,
		             QI (QCPP_SNE (E (t)->classname, G->string_null)) ? E (t)->classname.id () : E (t)->model.id (),
		             E (h)->gh_mass);
		qc::VR_Grapple_Log (h, xHand, d, closing, game::Str (QI (F (OFS_RETURN))));
	}
}

// vr_grapple.qc:2210
void VR_Grapple_ServiceMonster (Ent h, float xHand, float xReeling)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Grapple_ServiceMonster);
	const Ent self = game::self ();
	int m = E (h)->enemy.ofs ();
	// the rope: from the hook on it to your body (its first corner)
	QSETV (OFS_RETURN, qc::VR_Grapple_HookPoint (h));
	glm::vec3 toP = G->gr_pb - QV (OFS_RETURN);
	float d = qbi::vlen (toP);
	if (d < 0.5f)
	{
		return;
	}
	glm::vec3 n = toP * (1.0f / d);
	d = d + G->gr_bb;
	float apart = 24.0f;
	float shortest = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_grapple_min_length)) + apart;
	float closing = qdot (E (m)->velocity - self->velocity, n);
	float want = 0.0f;
	if (xReeling != 0.0f)
	{
		qc::VR_Grapple_Stamina (self, h);
		want = bi::grapplereel (h, d, shortest);
		if ((E (h)->gh_class == qk::GH_SMALL && qbi::cvar_hget (G->cvarh_vr_grapple_stagger)) &&
		    G->time >= E (h)->gh_stagger_at && (want > 40.0f))
		{
			qc::VR_Grapple_Stagger (Ent (m));
			QSETF (h, fld::gh_stagger_at, 159333, G->time + 1.0f);
		}
	}
	float over = (d - E (h)->gh_len) - qk::GH_HOLD_SLACK;
	if (over > 0.0f)
	{
		if (!QI (E (h)->gh_taut))
		{
			qc::VR_Grapple_Taut (self, h, xHand, 0.0f - closing);
		}
		h.set (&qfields::gh_taut, 1.0f);
		want = qbi::max_ (want, qbi::min_ (qk::GH_HOLD_SPEED, over * 6.0f));
	}
	else if (d < E (h)->gh_len)
	{
		h.set (&qfields::gh_taut, 0.0f);
	}
	if (qc::VR_Grapple_HoldBack (h, over, qdot (E (m)->velocity, n)) != 0.0f)
	{
		return;
	}
	if (want > 1.0f)
	{
		qc::VR_Grapple_MoveMonster (h, Ent (m), n, want);
		// else if(xReeling && d <= shortest + 4 && !(m.flags & (FL_FLY | FL_SWIM)))
	}
	else
	{
		if (xReeling && (d <= (shortest + 4.0f)) && !(float)((int)E (m)->flags & (int)3.0f))
		{
			QSETF (m, fld::velocity, 159391, 0.0f);
			QSETF (m, fld::velocity_y, 159393, 0.0f);
			if (E (m)->vr_shove != G->world)
			{
				QSETI (E (m)->vr_shove, fld::speed, 159399, I (616));
			}
		}
	}
	if (xReeling != 0.0f)
	{
		float load = 0.449999988f;
		if (E (h)->gh_class == qk::GH_MEDIUM)
		{
			load = 0.850000024f;
		}
		float moving = 0.0f;
		if (closing > 20.0f || d < (shortest + 8.0f))
		{
			moving = 1.0f;
		}
		qc::VR_Grapple_ReelFeel (self, h, xHand, load, moving);
		bi::sprintf (qstr::s_s_0f_kg,
		             E (m)->classname.bits (),
		             E (h)->gh_class == qk::GH_SMALL ? qstr::small_.id () : qstr::medium.id (),
		             E (h)->gh_mass);
		qc::VR_Grapple_Log (h, xHand, d, closing, game::Str (QI (F (OFS_RETURN))));
	}
}

// vr_grapple.qc:2290
void VR_Grapple_ServiceAnchor (Ent h, float xHand, float xReeling)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Grapple_ServiceAnchor);
	glm::vec3 spray;
	// (the rope's first corner from you: the hook, nothing in the way)
	glm::vec3 at = G->gr_pa;
	if (qc::VR_Grapple_Debug () >= 3.0f)
	{
		bi::dprint (bi::sprintf (qstr::grapple_anchor_corner_v_1f_away,
		                         at,
		                         qbi::vlen (at - E (G->self)->origin),
		                         G->gr_ba,
		                         G->gr_path,
		                         E (h)->gh_len,
		                         E (G->self)->origin));
	}
	float shortest = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_grapple_min_length));
	if ((float)((int)E (G->self)->vr_movetakes & (int)2.0f) && (E (G->self)->vr_movegrapple == G->world))
	{
		float rope = 0.0f;
		if (xHand >= 0.0f)
		{
			rope = (1.0f + xHand) + (4.0f * (xHand + 1.0f));
			float o = qc::VR_Grapple_OtherDriver (xHand);
			if (o >= 0.0f)
			{
				rope = (rope + 1.0f) + o;
			}
		}
		game::self ().set (&qfields::vr_movegrapple, h);
		game::self ().set (&qfields::vr_movegrapple_at, at);
		QSETF (G->self, fld::vr_movegrapple_rope_x, 159488, G->gr_ba);
		QSETF (G->self, fld::vr_movegrapple_rope_y, 159490, shortest);
		QSETF (G->self, fld::vr_movegrapple_rope_z, 159492, rope);
	}
	else
	{
		bi::grapplehold (h, xHand, at, G->gr_ba, xReeling, shortest);
	}
	float t91 = qbi::vlen (at - E (G->self)->origin);
	float t1 = E (h)->gh_len;
	if (((t91 + G->gr_ba) - t1) > qk::GH_SNAP_OVER)
	{
		// (the last resort: carried away where the rope couldn't hold you)
		qc::VR_Grapple_Loosen (h, qstr::the_rope_overstretched);
		return;
	}
	if (xReeling != 0.0f)
	{
		float moving = 0.0f;
		float t0 = qdot (E (G->self)->velocity, qbi::normalize (at - E (G->self)->origin));
		t0 = t0 > 20.0f;
		if (!QI (t0))
		{
			t1 = qbi::vlen (at - E (G->self)->origin);
			t1 = t1 < (qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_grapple_min_length)) + 8.0f);
		}
		if (t0 || t1)
		{
			moving = 1.0f;
		}
		qc::VR_Grapple_ReelFeel (game::self (), h, xHand, 0.600000024f, moving);
		float t92 = qbi::vlen (at - E (G->self)->origin);
		glm::vec3 v0 = E (G->self)->velocity;
		t0 = t92;
		t1 = qdot (v0, qbi::normalize (at - E (G->self)->origin));
		qc::VR_Grapple_Log (h, xHand, t0, t1, qstr::you);
	}
	int t = E (h)->enemy.ofs ();
	if (QCPP_SEQ (E (t)->classname, qstr::player) && (G->time >= E (h)->gh_hurt_at))
	{
		h.set (&qfields::gh_hurt_at, G->time + 0.100000001f);
		qc::sound (h, qk::CHAN_WEAPON, qstr::pendulum_hit_wav, 1.0f, qk::ATTN_NORM);
		qc::T_Damage (Ent (t), h, G->self, 1.0f);
		spray.x = 100.0f * qc::crandom ();
		spray.y = 100.0f * qc::crandom ();
		spray.z = (100.0f * qc::crandom ()) + 50.0f;
		qc::VR_HitBlood (Ent (t), E (h)->origin, spray, 20.0f);
	}
}

// vr_grapple.qc:2363
void VR_Grapple_PullAlong (Ent t, glm::vec3 xAt, glm::vec3 xDir, float xSpeed)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Grapple_PullAlong);
	float along = qdot (E (t)->velocity, xDir);
	if (along >= xSpeed)
	{
		return;
	}
	float t0 = xSpeed > 0.5f;
	if (QI (t0))
	{
		bi::physicspush (t, xAt, xDir * xSpeed);
	}
	if (t0 && F (OFS_RETURN))
	{
		return;
	}
	t.set (&qfields::velocity, E (t)->velocity + (xDir * (xSpeed - along)));
	t.set (&qfields::flags, E (t)->flags - (float)((int)E (t)->flags & (int)qk::FL_ONGROUND));
}

// vr_grapple.qc:2381
void VR_Grapple_HoldTwo (Ent h, Ent a, glm::vec3 xA, float xShareA, Ent b, glm::vec3 xB, float xShareB)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Grapple_HoldTwo);
	float t0;
	float d = G->gr_path;
	if (d < 0.5f)
	{
		return;
	}
	if ((xShareA <= 0.0f) && (xShareB <= 0.0f))
	{
		t0 = qc::VR_Grapple_MaxLen ();
		h.set (&qfields::gh_len, qbi::min_ (t0, qbi::max_ (E (h)->gh_len, d)));
		return;
	}
	glm::vec3 n = qbi::normalize (G->gr_pa - xA);
	glm::vec3 nb = qbi::normalize (G->gr_pb - xB);
	float over = (d - E (h)->gh_len) - qk::GH_HOLD_SLACK;
	if (over <= 0.0f)
	{
		if (d < E (h)->gh_len)
		{
			h.set (&qfields::gh_taut, 0.0f);
		}
		return;
	}
	t0 = qdot (E (a)->velocity, n);
	float closing = t0 + qdot (E (b)->velocity, nb);
	if ((!E (h)->gh_taut) && (closing < -120.0f))
	{
		// sound(h, CHAN_AUTO, "vr/grapple_taut.wav", 0.35 + 0.65 * min(1, (-closing - 120) / 500), ATTN_NORM);
		qc::sound (h,
		           qk::CHAN_AUTO,
		           qstr::vr_grapple_taut_wav,
		           0.349999994f + (0.649999976f * qbi::min_ (1.0f, ((0.0f - closing) - 120.0f) / 500.0f)),
		           1.0f);
	}
	h.set (&qfields::gh_taut, 1.0f);
	float want = qbi::min_ (qk::GH_HOLD_SPEED, over * 8.0f);
	if (closing >= want)
	{
		return;
	}
	float deficit = want - closing;
	if (xShareA > 0.0f)
	{
		qc::VR_Grapple_PullAlong (a, xA, n, qdot (E (a)->velocity, n) + (deficit * xShareA));
	}
	if (xShareB > 0.0f)
	{
		qc::VR_Grapple_PullAlong (b, xB, nb, qdot (E (b)->velocity, nb) + (deficit * xShareB));
	}
}

// vr_grapple.qc:2430
void VR_Grapple_ServiceLying (Ent h)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Grapple_ServiceLying);
	float t1 = F (77510); // (read before written on a path: the VM's slot)
	int g_ = G->gg_ent.ofs ();
	// (the hook out of it)
	Ent (g_).set (&qfields::frame, 2.0f);
	float gm = qbi::max_ (0.100000001f, qc::VR_Thrown_Mass (Ent (g_)));
	float gShare = 1.0f;
	if (!QI (qc::VR_Grapple_Movable (Ent (g_))))
	{
		gShare = 0.0f;
	}
	int t = E (h)->enemy.ofs ();
	glm::vec3 at = E (h)->origin;
	if (E (h)->gh_state == qk::GS_BITTEN)
	{
		at = qc::VR_Grapple_HookPoint (h);
		bi::setorigin (h, at);
	}
	else if (E (h)->gh_state == qk::GS_LOOSE)
	{
		// (its tail)
		at = qc::VR_Grapple_HookPoint (h);
	}
	if (G->gg_moved != 0.0f)
	{
		if (qc::VR_Grapple_Debug () && (E (h)->gh_body_extra > 0.0f))
		{
			bi::dprint (bi::sprintf (qstr::grapple_hook_g_s_rope_from,
			                         E (h)->gh_tag,
			                         E (h)->gh_len,
			                         qbi::max_ (0.0f, E (h)->gh_len - E (h)->gh_body_extra)));
		}
		t1 = E (h)->gh_body_extra;
		h.set (&qfields::gh_len, qbi::max_ (0.0f, E (h)->gh_len - t1));
		h.set (&qfields::gh_body_extra, 0.0f);
		float t93 = qc::VR_Grapple_MaxLen ();
		h.set (&qfields::gh_len, qbi::min_ (t93, qbi::max_ (E (h)->gh_len, qbi::vlen (at - G->gg_at))));
	}
	int t0 = QI (E (h)->gh_state == qk::GS_FLYING);
	if (t0)
	{
		t1 = qbi::vlen (E (h)->origin - G->gg_at);
		t1 = t1 >= qc::VR_Grapple_MaxLen ();
	}
	if (QF (t0) && t1)
	{
		// (it goes no farther)
		qc::VR_Grapple_Free (h, qstr::the_rope_s_end, 0.0f);
	}
	if (E (h)->gh_state == qk::GS_FLYING)
	{
		// (paying out behind it)
		float t97 = qc::VR_Grapple_MaxLen ();
		h.set (&qfields::gh_len, qbi::min_ (t97, qbi::vlen (E (h)->origin - G->gg_at)));
		qc::GrappleTrail (h, E (h)->origin, 0.0f);
		return;
	}
	qc::VR_Grapple_RopeShape (h);
	qc::VR_Grapple_Settle (Ent (g_));
	if (E (h)->gh_state == qk::GS_LOOSE)
	{
		qc::VR_Grapple_Settle (h);
	}
	else
	{
		if ((E (h)->gh_state == qk::GS_BITTEN) && (E (h)->gh_kind == qk::GH_PROP))
		{
			qc::VR_Grapple_Settle (Ent (t));
		}
	}
	if ((E (h)->gh_state == qk::GS_BITTEN) && (E (h)->gh_kind == qk::GH_PROP) && qc::VR_Grapple_Movable (Ent (t)))
	{
		float tm = qbi::max_ (0.0500000007f, E (h)->gh_mass);
		qc::VR_Grapple_HoldTwo (h, Ent (g_), G->gg_at, (gShare * tm) / (gm + tm), Ent (t), at, gm / (gm + tm));
	}
	else
	{
		if ((E (h)->gh_state == qk::GS_LOOSE) && qc::VR_Grapple_Movable (h))
		{
			qc::VR_Grapple_HoldTwo (h,
			                        Ent (g_),
			                        G->gg_at,
			                        (gShare * qk::GH_HOOK_MASS) / (gm + qk::GH_HOOK_MASS),
			                        h,
			                        at,
			                        gm / (gm + qk::GH_HOOK_MASS));
		}
		else
		{
			qc::VR_Grapple_HoldTwo (h, Ent (g_), G->gg_at, gShare, Ent (t), at, 0.0f);
		}
	}
	float slack = 0.0f;
	if (E (h)->gh_len > 1.0f)
	{
		slack = qbi::max_ (0.0f, E (h)->gh_len - G->gr_path) / E (h)->gh_len;
	}
	qc::GrappleTrail (h, at, slack);
	if ((qc::VR_Grapple_Debug () >= 2.0f) && (G->time >= E (h)->gh_log_at))
	{
		h.set (&qfields::gh_log_at, G->time + 0.25f);
		t0 = QI (qc::VR_Grapple_StateName (E (h)->gh_state).bits ());
		bi::dprint (bi::sprintf (qstr::grapple_hook_g_s_holds_the,
		                         E (h)->gh_tag,
		                         t0,
		                         E (h)->gh_len,
		                         qbi::vlen (at - G->gg_at),
		                         E (g_)->origin,
		                         E (g_)->velocity));
	}
}

// vr_grapple.qc:2521
void VR_Grapple_ServiceRetract (Ent h, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Grapple_ServiceRetract);
	float t1 = F (77523); // (read before written on a path: the VM's slot)
	float t0;
	glm::vec3 to = G->gg_at - E (h)->origin;
	float d = qbi::vlen (to);
	if (E (h)->gh_retract_rope != 0.0f)
	{
		// (nothing moved: the path from the gun round the corners)
		bi::roperetract (h, G->gg_at, E (h)->origin, 1000000.0f);
		glm::vec3 path = bi::ropepivot (h, 2.0f);
		d = path.z;
	}
	float fast = qbi::max_ (100.0f, qbi::cvar_hget (G->cvarh_vr_grapple_quick_speed));
	float span = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_grapple_quick_time));
	float step = fast * G->frametime;
	if (span > 0.0f)
	{
		if (E (h)->gh_retract_from <= 0.0f)
		{
			h.set (&qfields::gh_retract_from, qbi::max_ (1.0f, d));
			t0 = span * qbi::min_ (1.0f, qbi::sqrt (E (h)->gh_retract_from / 256.0f));
			h.set (&qfields::gh_retract_span, qbi::max_ (t0, (1.5f * E (h)->gh_retract_from) / fast));
			if (qc::VR_Grapple_Debug () != 0.0f)
			{
				bi::dprint (bi::sprintf (qstr::grapple_hook_g_reeled_in_by,
				                         E (h)->gh_tag,
				                         E (h)->gh_retract_from,
				                         E (h)->gh_retract_span));
			}
		}
		float p = qbi::min_ (1.0f, (G->time - E (h)->gh_retract_at) / qbi::max_ (0.00999999978f, E (h)->gh_retract_span));
		t1 = 1.0f - ((p * p) * (3.0f - (2.0f * p)));
		float want = E (h)->gh_retract_from * t1;
		step = qbi::max_ (0.0f, d - want);
		if (p >= 1.0f)
		{
			step = d;
		}
	}
	t0 = d <= (step + 4.0f);
	if (!QI (t0))
	{
		t1 = G->time - E (h)->gh_retract_at;
		t1 = t1 > qbi::max_ (qk::GH_RETRACT_TIME, E (h)->gh_retract_span + 1.0f);
	}
	if (t0 || t1)
	{
		qc::VR_Grapple_Home (h, qstr::the_quick_release);
		return;
	}
	glm::vec3 dir = to * (1.0f / d);
	G->gr_sim = G->world;
	if (E (h)->gh_retract_rope != 0.0f)
	{
		glm::vec3 was = E (h)->origin;
		bi::setorigin (h, bi::roperetract (h, G->gg_at, E (h)->origin, d - step));
		bi::ropepivot (h, 1.0f);
		glm::vec3 ahead = QV (OFS_RETURN) - E (h)->origin;
		if (qbi::vlen (ahead) < 0.5f)
		{
			ahead = E (h)->origin - was;
		}
		if (qbi::vlen (ahead) > 0.00999999978f)
		{
			dir = qbi::normalize (ahead);
		}
		// (its corners sent as they go)
		G->gr_sim = h;
		if (qc::VR_Grapple_Debug () >= 2.0f)
		{
			bi::dprint (bi::sprintf (qstr::grapple_hook_g_reels_in_along, E (h)->gh_tag, d - step, E (h)->origin));
		}
	}
	else
	{
		bi::setorigin (h, E (h)->origin + (dir * step));
	}
	h.set (&qfields::angles, bi::vectoangles (glm::vec3 (0.0f, 0.0f, 0.0f) - dir));
	h.set (&qfields::gh_len, d - step);
	qc::GrappleTrail (h, E (h)->origin, 0.0f);
	if ((xHand >= 0.0f) && (span > 0.0f))
	{
		qc::VR_Grapple_ReelFeel (game::self (), h, xHand, 0.100000001f, float (step > 0.0f));
	}
}

// vr_grapple.qc:2600
float VR_Grapple_OtherDriver (float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Grapple_OtherDriver);
	if (qc::getHookOut (game::self (), 1.0f - xHand) != 0.0f)
	{
		return -1.0f;
	}
	return 1.0f - xHand;
}

// vr_grapple.qc:2610
float VR_Grapple_ReelHeld (Ent self, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Grapple_ReelHeld);
	if (!((!(float)((int)self->vrbits0 &
	                (int)((1048576.0f * (xHand != qk::cVR_OffHand)) + (524288.0f * (xHand == qk::cVR_OffHand))))) != 0.0f))
	{
		return 1.0f;
	}
	float o = qc::VR_Grapple_OtherDriver (xHand);
	return (o >= 0.0f) && !(!(float)((int)self->vrbits0 & (int)((1048576.0f * (o != 0.0f)) + (524288.0f * (o == 0.0f)))));
}

// vr_grapple.qc:2620
float VR_Grapple_UnreelHeld (Ent self, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Grapple_UnreelHeld);
	if (!((!(float)((int)self->vrbits0 &
	                (int)((4194304.0f * (xHand != qk::cVR_OffHand)) + (2097152.0f * (xHand == qk::cVR_OffHand))))) != 0.0f))
	{
		return 1.0f;
	}
	float o = qc::VR_Grapple_OtherDriver (xHand);
	return (o >= 0.0f) && !(!(float)((int)self->vrbits0 & (int)((4194304.0f * (o != 0.0f)) + (2097152.0f * (o == 0.0f)))));
}

// vr_grapple.qc:2632
float VR_Grapple_Buttons (Ent self, Ent h, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Grapple_Buttons);
	float reeling = qc::VR_Grapple_ReelHeld (self, xHand);
	if (reeling && !E (h)->gh_reel)
	{
		h.set (&qfields::gh_reel, G->time);
		h.set (&qfields::gh_reel_from, E (h)->gh_len);
		h.set (&qfields::gh_sound_at, G->time);
		h.set (&qfields::gh_haptic_at, G->time);
		h.set (&qfields::gh_log_at, G->time);
		h.set (&qfields::gh_log_d, 0.0f);
		h.set (&qfields::gh_stagger_at, G->time);
		if (qc::VR_Grapple_Debug () != 0.0f)
		{
			int t90 = qc::VR_Grapple_StateName (E (h)->gh_state).id ();
			bi::dprint (bi::sprintf (qstr::grapple_hand_g_reel_on_rope, xHand, E (h)->gh_len, QF (t90)));
		}
	}
	else if ((!reeling) && E (h)->gh_reel)
	{
		if (qc::VR_Grapple_Debug () != 0.0f)
		{
			bi::dprint (bi::sprintf (qstr::grapple_hand_g_reel_off_after,
			                         xHand,
			                         G->time - E (h)->gh_reel,
			                         E (h)->gh_reel_from,
			                         E (h)->gh_len));
		}
		h.set (&qfields::gh_reel, 0.0f);
	}
	float unreeling = qc::VR_Grapple_UnreelButton (self, h, xHand, qc::VR_Grapple_UnreelHeld (self, xHand), reeling);
	qc::VR_Grapple_Payout (h, unreeling, reeling);
	if (unreeling && !E (h)->gh_unreel)
	{
		h.set (&qfields::gh_unreel, G->time);
		h.set (&qfields::gh_unreel_from, E (h)->gh_len);
		h.set (&qfields::gh_sound_at, G->time);
		h.set (&qfields::gh_haptic_at, G->time);
		h.set (&qfields::gh_log_at, G->time);
		if (qc::VR_Grapple_Debug () != 0.0f)
		{
			bi::dprint (bi::sprintf (qstr::grapple_hand_g_unreel_on_rope, xHand, E (h)->gh_len));
		}
	}
	else
	{
		if ((!unreeling) && E (h)->gh_unreel && (E (h)->gh_payout <= 0.0f))
		{
			if (qc::VR_Grapple_Debug () != 0.0f)
			{
				bi::dprint (bi::sprintf (qstr::grapple_hand_g_unreel_off_braked,
				                         xHand,
				                         G->time - E (h)->gh_unreel,
				                         E (h)->gh_unreel_from,
				                         E (h)->gh_len));
			}
			h.set (&qfields::gh_unreel, 0.0f);
		}
	}
	if (E (h)->gh_payout > 0.0f)
	{
		qc::VR_Grapple_Unwind (self, h, xHand, unreeling);
	}
	return reeling;
}

// vr_grapple.qc:2697
float VR_Grapple_Trigger (Ent h, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Grapple_Trigger);
	const Ent self = game::self ();
	float t29 = F (80695); // (read before written on a path: the VM's slot)
	float trig = (self->button0 * (xHand != qk::cVR_OffHand)) + (self->button3 * (xHand == qk::cVR_OffHand));
	if (G->gg_moved != 0.0f)
	{
		h.set (&qfields::gh_trig, trig);
		h.set (&qfields::gh_release_at, 0.0f);
		return 0.0f;
	}
	float offs = (qbi::cvar_hget (G->cvarh_vr_grapple_trigger_release) || !qc::VR_Grapple_RopeMode ()) ||
	             !(!(!(float)((int)self->vrbits0 & (int)qk::QVR_VRBITS0_HANDSTRACKED)));
	if ((E (h)->gh_state != qk::GS_FLYING && E (h)->gh_state != qk::GS_BITTEN) || (!offs))
	{
		h.set (&qfields::gh_trig, trig);
		h.set (&qfields::gh_release_at, 0.0f);
		return 0.0f;
	}
	if (trig != 0.0f)
	{
		h.set (&qfields::gh_release_at, 0.0f);
	}
	else if (E (h)->gh_trig != 0.0f)
	{
		F (OFS_RETURN) = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_grapple_drop_grace));
		h.set (&qfields::gh_release_at, G->time + F (OFS_RETURN));
		if (qc::VR_Grapple_Debug () != 0.0f)
		{
			I (OFS_RETURN) = qc::VR_Grapple_StateName (E (h)->gh_state).id ();
			bi::dprint (bi::sprintf (qstr::grapple_hook_g_the_trigger_let, E (h)->gh_tag, F (OFS_RETURN)));
		}
	}
	h.set (&qfields::gh_trig, trig);
	if (E (h)->gh_release_at != 0.0f)
	{
		float o = 1.0f - xHand;
		float t4 = ((bi::clientpref (self, G->cvarh_vr_weapon_grip_mode) != 1.0f) && (!G->vr_grip_sticky_test)) &&
		           !(((!(!(float)((int)self->vrbits0 & (int)qk::QVR_VRBITS0_MAINHAND_GRABBING))) *
		              (xHand != qk::cVR_OffHand)) +
		             ((!(!(float)((int)self->vrbits0 & (int)qk::QVR_VRBITS0_OFFHAND_GRABBING))) *
		              (xHand == qk::cVR_OffHand)));
		if (!QI (t4))
		{
			// (VRIsEntHandGrabbingBit(self, o) && VR_Hand_Free(self, o, VR_HANDFREE_GUNGRIP | VR_HANDFREE_LOCKED))) // (the hand-off's)
			float t28 = ((!(!(float)((int)self->vrbits0 & (int)qk::VR_HANDFREE_GUNGRIP))) * (o != 0.0f)) +
			            ((!(!(float)((int)self->vrbits0 & (int)qk::QVR_VRBITS0_OFFHAND_GRABBING))) * (o == 0.0f));
			if (t28 != 0.0f)
			{
				F (OFS_RETURN) = qc::VR_Hand_Free (G->self, o, 12.0f);
			}
			t29 = t28 && F (OFS_RETURN);
		}
		if (t4 || t29)
		{
			if (qc::VR_Grapple_Debug () != 0.0f)
			{
				bi::dprint (bi::sprintf (qstr::grapple_hook_g_stays_in_the, E (h)->gh_tag));
			}
			h.set (&qfields::gh_release_at, 0.0f);
		}
	}
	if (E (h)->gh_release_at && (qc::VR_Grapple_Debug () >= 3.0f))
	{
		bi::dprint (bi::sprintf (qstr::grapple_hook_g_release_pending_3f, E (h)->gh_tag, E (h)->gh_release_at, G->time));
	}
	if (E (h)->gh_release_at && (G->time >= E (h)->gh_release_at))
	{
		h.set (&qfields::gh_release_at, 0.0f);
		qc::VR_Grapple_Free (h, qstr::the_trigger_let_go, 1.0f);
		return 1.0f;
	}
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
	t0 = xHand >= 0.0f;
	if (QI (t0))
	{
		F (OFS_RETURN) = qc::VR_Grapple_Trigger (h, xHand);
	}
	if (t0 && F (OFS_RETURN))
	{
		t0 = qc::VR_Grapple_FindGun (h);
		if (!QI (t0))
		{
			return;
		}
	}
	if (E (h)->gh_state == qk::GS_RETRACT)
	{
		qc::VR_Grapple_ServiceRetract (h, xHand);
		return;
	}
	hookfwd = glm::vec3 (0.0f, 0.0f, 0.0f);
	t0 = E (h)->gh_state == qk::GS_FLYING;
	if (QI (t0))
	{
		t1 = qbi::vlen (E (h)->origin - G->gg_at);
		t1 = t1 >= qc::VR_Grapple_MaxLen ();
	}
	if (t0 && t1)
	{
		// (it goes no farther)
		qc::VR_Grapple_Free (h, qstr::the_rope_s_end, 0.0f);
	}
	if (E (h)->gh_state == qk::GS_FLYING)
	{
		// (paying out behind it)
		t0 = qc::VR_Grapple_MaxLen ();
		F (OFS_RETURN) = qbi::vlen (E (h)->origin - G->gg_at);
		F (OFS_RETURN) = qbi::min_ (t0, F (OFS_RETURN));
		h.set (&qfields::gh_len, F (OFS_RETURN));
		t0 = qc::VR_Grapple_FlightProps (h);
		if (!QI (t0))
		{
			qc::makevectors_mdl (E (h)->angles);
			v0 = E (h)->origin;
			v1 = G->v_forward * qk::GH_HOOK_BACK;
			v1 = v1 * qc::VR_Grapple_HookScale (h);
			qc::GrappleTrail (h, v0 - v1, 0.0f);
			return;
		}
	}
	if (E (h)->gh_state == qk::GS_BITTEN)
	{
		t0 = qc::VR_Grapple_TargetGone (h) != 0.0f;
		if (QI (t0))
		{
			qc::VR_Grapple_Free (h, qstr::what_it_bit_is_gone, 0.0f);
		}
		else
		{
			bi::setorigin (h, qc::VR_Grapple_HookPoint (h));
			qc::makevectors_mdl (E (h)->angles);
			hookfwd = G->v_forward;
		}
	}
	at = qc::VR_Grapple_HookPoint (h);
	qc::VR_Grapple_RopeShape (h);
	h.set (&qfields::gh_body_extra, 0.0f);
	t0 = G->gg_player != G->world;
	if (QI (t0))
	{
		t1 = E (h)->gh_kind != qk::GH_PROP;
	}
	if (t0 && t1)
	{
		t0 = qbi::vlen (G->gr_pa - E (G->gg_player)->origin);
		t0 = t0 - qbi::vlen (G->gr_pa - G->gg_at);
		h.set (&qfields::gh_body_extra, qbi::max_ (0.0f, t0));
	}
	if (G->gg_moved != 0.0f)
	{
		t0 = qc::VR_Grapple_MaxLen ();
		F (OFS_RETURN) = qbi::vlen (at - qc::VR_Grapple_RopeEnd (h));
		F (OFS_RETURN) = qbi::max_ (G->gr_path, F (OFS_RETURN));
		F (OFS_RETURN) = qbi::max_ (E (h)->gh_len, F (OFS_RETURN));
		F (OFS_RETURN) = qbi::min_ (t0, F (OFS_RETURN));
		h.set (&qfields::gh_len, F (OFS_RETURN));
	}
	t1 = xHand >= 0.0f;
	t0 = (E (h)->gh_state == qk::GS_BITTEN) && t1;
	if (QI (t0))
	{
		t1 = !qc::VR_Grapple_RopeMode () || !(!(!(float)((int)E (G->self)->vrbits0 & (int)qk::QVR_VRBITS0_HANDSTRACKED)));
	}
	if (t0 && t1)
	{
		t0 = qc::VR_Grapple_Debug () >= 2.0f;
		if (QI (t0))
		{
			t1 = G->time >= E (h)->gh_log_at;
		}
		if (t0 && t1)
		{
			h.set (&qfields::gh_log_at, G->time + 0.25f);
			F (OFS_RETURN) = qbi::vlen (at - E (G->self)->origin);
			bi::dprint (bi::sprintf (qstr::grapple_hand_g_pulls_you_rogue,
			                         xHand,
			                         F (OFS_RETURN),
			                         E (G->self)->origin,
			                         E (G->self)->velocity));
		}
		qc::VR_Grapple_AutoPull (game::self (), h, xHand);
		v0 = hookfwd * qk::GH_HOOK_BACK;
		v0 = v0 * qc::VR_Grapple_HookScale (h);
		qc::GrappleTrail (h, at - v0, 0.0f);
		return;
	}
	reeling = 0.0f;
	if (xHand >= 0.0f)
	{
		reeling = qc::VR_Grapple_Buttons (game::self (), h, xHand);
	}
	if (E (h)->gh_state == qk::GS_LOOSE)
	{
		d = qbi::vlen (at - G->gg_at);
		home = qc::VR_Grapple_HookHome ();
		t0 = qc::VR_Grapple_Movable (h);
		if (!QI (t0))
		{
			t0 = qc::VR_Grapple_MaxLen ();
			F (OFS_RETURN) = qbi::max_ (E (h)->gh_len, G->gr_path);
			F (OFS_RETURN) = qbi::min_ (t0, F (OFS_RETURN));
			h.set (&qfields::gh_len, F (OFS_RETURN));
		}
		else
		{
			qc::VR_Grapple_ServiceProp (h, xHand, reeling);
		}
		if (reeling && (d <= home))
		{
			t0 = qc::VR_Grapple_Debug () != 0.0f;
			if (QI (t0))
			{
				bi::dprint (bi::sprintf (qstr::grapple_hook_g_reeled_home_1f, E (h)->gh_tag, d));
			}
			qc::VR_Grapple_Home (h, qstr::reeled_in);
			return;
		}
		t0 = reeling != 0.0f;
		if (QI (t0))
		{
			t1 = 20.0f * G->frametime;
			t0 = (E (h)->gh_prev_d - d) < t1;
		}
		if (reeling && t0)
		{
			if (!QI (E (h)->gh_stall_at))
			{
				h.set (&qfields::gh_stall_at, G->time);
			}
			t0 = d <= (home + qk::GH_HOME);
			if (QI (t0))
			{
				t1 = (G->time - E (h)->gh_stall_at) >= 0.0500000007f;
			}
			if (t0 && t1)
			{
				t0 = qc::VR_Grapple_Debug () != 0.0f;
				if (QI (t0))
				{
					bi::dprint (bi::sprintf (qstr::grapple_hook_g_reeled_home_1f_2, E (h)->gh_tag, d));
				}
				h.set (&qfields::gh_stall_at, 0.0f);
				qc::VR_Grapple_Home (h, qstr::reeled_in);
				return;
			}
			yankAfter = qk::GH_YANK_TIME;
			if (d <= (home + qk::GH_NEAR_GUN))
			{
				yankAfter = 0.100000001f;
			}
			if (!((G->time - E (h)->gh_stall_at) >= yankAfter))
				goto s160778;
			h.set (&qfields::gh_stall_at, 0.0f);
			t0 = qc::VR_Grapple_Debug () != 0.0f;
			if (QI (t0))
			{
				bi::dprint (bi::sprintf (qstr::grapple_hook_g_stuck_1f_units, E (h)->gh_tag, d, G->gr_path));
			}
			if (yankAfter < qk::GH_YANK_TIME)
			{
				qc::VR_Grapple_Retract (h, qstr::stopped_short_at_the_gun);
			}
			else
			{
				qc::VR_Grapple_Retract (h, qstr::the_reel_yanks_it_free);
			}
			h.set (&qfields::gh_prev_d, 0.0f);
			qc::GrappleTrail (h, E (h)->origin, 0.0f);
			return;
		}
		h.set (&qfields::gh_stall_at, 0.0f);
	s160778:
		h.set (&qfields::gh_prev_d, d);
	}
	else if (E (h)->gh_kind == qk::GH_PROP)
	{
		qc::VR_Grapple_ServiceProp (h, xHand, reeling);
	}
	else if (E (h)->gh_kind == qk::GH_MONSTER)
	{
		qc::VR_Grapple_ServiceMonster (h, xHand, reeling);
	}
	else
	{
		qc::VR_Grapple_ServiceAnchor (h, xHand, reeling);
	}
	if (E (h)->gh_state == qk::GS_BITTEN && qc::VR_Grapple_TargetGone (h))
	{
		// (a pickup reeled in, taken)
		qc::VR_Grapple_Free (h, qstr::what_it_bit_is_gone, 0.0f);
	}
	at = qc::VR_Grapple_HookPoint (h);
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
		h.set (&qfields::gh_log_at, G->time + 0.25f);
		load = E (h)->enemy.ofs ();
		loadAt = E (load)->origin;
		if (E (h)->gh_kind == qk::GH_ANCHOR)
		{
			load = G->self.ofs ();
			loadAt = E (G->self)->origin;
		}
		t0 = qc::VR_Grapple_StateName (E (h)->gh_state).bits ();
		F (OFS_RETURN) = qbi::vlen (at - qc::VR_Grapple_RopeEnd (h));
		bi::dprint (
		    bi::sprintf (qstr::grapple_hand_g_holds_hook_g, xHand, E (h)->gh_tag, t0, E (h)->gh_len, F (OFS_RETURN)));
		bi::dprint (bi::sprintf (qstr::s_at_v_moving_v_nl, E (load)->classname.bits (), loadAt, E (load)->velocity));
	}
	slack = 0.0f;
	if (E (h)->gh_len > 1.0f)
	{
		slack = qbi::max_ (0.0f, E (h)->gh_len - G->gr_path) / E (h)->gh_len;
	}
	v0 = hookfwd * qk::GH_HOOK_BACK;
	v0 = v0 * qc::VR_Grapple_HookScale (h);
	qc::GrappleTrail (h, at - v0, slack);
}

// vr_grapple.qc:2963
void VR_Grapple_Service (Ent h)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Grapple_Service);
	if (E (h)->gh_served == G->time)
	{
		return;
	}
	h.set (&qfields::gh_served, G->time);
	float found = qc::VR_Grapple_FindGun (h);
	float moved = G->gg_moved;
	if (G->gg_moved != 0.0f)
	{
		F (OFS_RETURN) = qc::VR_Grapple_Debug ();
	}
	if (G->gg_moved && F (OFS_RETURN))
	{
		int where = qstr::nowhere.id ();
		if (G->gg_where == qk::GW_HAND)
		{
			where = G->gg_hand == qk::cVR_OffHand ? qstr::in_the_off_hand.id () : qstr::in_the_main_hand.id ();
		}
		else if (G->gg_where == qk::GW_HOLSTER)
		{
			where = bi::sprintf (qstr::in_holster_g, G->gg_slot).id ();
		}
		else if (G->gg_where == qk::GW_PROP)
		{
			where = qstr::lying_about.id ();
		}
		int t90 = qc::VR_Grapple_StateName (E (h)->gh_state).id ();
		bi::dprint (bi::sprintf (qstr::grapple_hook_g_s_gun_is, E (h)->gh_tag, where, QF (t90), E (h)->gh_len));
	}
	if (found != 0.0f)
	{
		qc::VR_Grapple_Commit (h);
		int holder = G->gg_player != G->world ? G->gg_player.ofs () : E (h)->owner.ofs ();
		if ((E (h)->gh_state == qk::GS_BITTEN) && (E (h)->gh_kind == qk::GH_PROP) && (E (h)->enemy != G->world) &&
		    QCPP_SEQ (E (holder)->classname, qstr::player))
		{
			E (h)->enemy.set (&qfields::carry_letgo, Ent (holder));
			QSETF (E (h)->enemy, fld::carry_letgo_time, 160956, G->time);
		}
	}
	if (!QI (found))
	{
		if (!QI (E (h)->gh_lost_at))
		{
			h.set (&qfields::gh_lost_at, G->time);
		}
		if ((G->time - E (h)->gh_lost_at) >= qk::GH_LOST_TIME)
		{
			qc::VR_Grapple_Home (h, qstr::its_gun_is_gone);
		}
		return;
	}
	if (G->gg_player != G->world)
	{
		if ((E (G->gg_player)->health <= 0.0f) || (E (G->gg_player)->teleport_time > G->time))
		{
			qc::VR_Grapple_Home (h, qstr::its_holder_died_or_was_teleported);
			return;
		}
		const SelfScope selfScope (G->gg_player);
		if (G->gg_where == qk::GW_HAND)
		{
			qc::VR_Grapple_ServiceHeld (h, G->gg_hand);
		}
		else
		{
			qc::VR_Grapple_ServiceHeld (h, -1.0f);
		}
		return;
	}
	const SelfScope selfScope2 (h);
	if (E (h)->gh_state == qk::GS_RETRACT)
	{
		qc::VR_Grapple_ServiceRetract (h, -1.0f);
	}
	else
	{
		if (E (h)->gh_state == qk::GS_FLYING)
		{
			qc::VR_Grapple_FlightProps (h);
		}
		else
		{
			if (E (h)->gh_state == qk::GS_BITTEN && qc::VR_Grapple_TargetGone (h))
			{
				qc::VR_Grapple_Free (h, qstr::what_it_bit_is_gone, 0.0f);
			}
		}
		if (qc::VR_Grapple_FindGun (h) != 0.0f)
		{
			// (the first FindGun above kept its place: this one's is where it was)
			G->gg_moved = moved;
			qc::VR_Grapple_ServiceLying (h);
		}
	}
}

// vr_grapple.qc:3062
void VR_Grapple_PlayerFrame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Grapple_PlayerFrame);
	const Ent self = game::self ();
	qc::VR_Grapple_Rearm (self, qk::cVR_OffHand);
	qc::VR_Grapple_Rearm (self, qk::cVR_MainHand);
	float hand = qk::cVR_OffHand;
	// (a hook holds the player from something that stays: the highlight log's swing)
	float hooked = 0.0f;
	while (frame.turn () && (hand <= qk::cVR_MainHand))
	{
		int h = qc::getHook (self, hand).ofs ();
		if (h)
		{
			if (((self->weaponframe * (hand != qk::cVR_OffHand)) + (self->weaponframe2 * (hand == qk::cVR_OffHand))) == 0.0f)
			{
				// (a gun taken with its hook out)
				qc::VRSetWeaponFrame (self, hand, 2.0f);
			}
			qc::VR_Grapple_Service (Ent (h));
			if ((E (h)->gh_state == qk::GS_BITTEN) && (E (h)->gh_kind == qk::GH_ANCHOR))
			{
				hooked = 1.0f;
			}
		}
		hand = hand + 1.0f;
	}
	qc::VR_Highlight_SwingFrame (self, hooked);
	float s = qc::VR_Grapple_NextHolster (0.0f);
	while (frame.turn () && (s != 0.0f))
	{
		if (qc::VR_Grapple_HolsterWeapon (G->self, s) == WID_GRAPPLE)
		{
			int h2 = qc::VR_Grapple_HookOf (qc::VR_Grapple_TagOf (qc::VR_Grapple_HolsterFlags (G->self, s))).ofs ();
			if (h2)
			{
				qc::VR_Grapple_Service (Ent (h2));
			}
		}
		s = qc::VR_Grapple_NextHolster (s);
	}
}

// vr_grapple.qc:3104
void VR_Grapple_GunFrames (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Grapple_GunFrames);
	float hand = qk::cVR_OffHand;
	while (frame.turn () && (hand <= qk::cVR_MainHand))
	{
		if ((((self->weapon * (hand != qk::cVR_OffHand)) + (self->weapon2 * (hand == qk::cVR_OffHand))) == WID_GRAPPLE &&
		     qc::getHookOut (self, hand)) &&
		    ((self->weaponframe * (hand != qk::cVR_OffHand)) + (self->weaponframe2 * (hand == qk::cVR_OffHand))) == 0.0f)
		{
			qc::VRSetWeaponFrame (self, hand, 2.0f);
		}
		hand = hand + 1.0f;
	}
}

// vr_grapple.qc:3119
void VR_Grapple_WorldFrame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Grapple_WorldFrame);
	int h = bi::find (G->world, fld::classname, qstr::hook).ofs ();
	while (frame.turn () && h)
	{
		int next = bi::find (Ent (h), fld::classname, qstr::hook).ofs ();
		if (E (h)->gh_tag > 0.0f)
		{
			float found = qc::VR_Grapple_FindGun (Ent (h));
			if ((!found) || (G->gg_player == G->world) || (E (G->gg_player)->health <= 0.0f))
			{
				qc::VR_Grapple_Service (Ent (h));
			}
		}
		h = next;
	}
}

// vr_grapple.qc:3138
void VR_Grapple_Report ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Grapple_Report);
	const Ent self = game::self ();
	float n = 0.0f;
	int h = bi::find (G->world, fld::classname, qstr::hook).ofs ();
	while (frame.turn () && h)
	{
		n = n + 1.0f;
		float found = qc::VR_Grapple_FindGun (Ent (h));
		int where = qstr::nowhere.id ();
		if (G->gg_where == qk::GW_HAND)
		{
			where = G->gg_hand == qk::cVR_OffHand ? qstr::off_hand.id () : qstr::main_hand.id ();
		}
		else if (G->gg_where == qk::GW_HOLSTER)
		{
			where = bi::sprintf (qstr::holster_g, G->gg_slot).id ();
		}
		else if (G->gg_where == qk::GW_PROP)
		{
			where = bi::sprintf (qstr::lying_at_v, E (G->gg_ent)->origin).id ();
		}
		glm::vec3 at = E (h)->origin;
		if (E (h)->gh_state == qk::GS_BITTEN)
		{
			at = qc::VR_Grapple_HookPoint (Ent (h));
		}
		float t1 = qc::VR_Grapple_StateName (E (h)->gh_state).bits ();
		bi::dprint (bi::sprintf (qstr::grapple_report_hook_g_s_s,
		                         E (h)->gh_tag,
		                         t1,
		                         E (h)->enemy == G->world
		                             ? qstr::the_world.id ()
		                             : (E (h)->enemy.ofs () == h ? qstr::itself.id () : E (E (h)->enemy)->classname.id ()),
		                         where));
		qc::VR_Grapple_RopeShape (Ent (h));
		bi::dprint (bi::sprintf (qstr::path_1f, G->gr_path));
		float ternary_77509 = found != 0.0f ? qbi::vlen (at - G->gg_at) : -1.0f;
		float t90 = qc::VR_Grapple_HookScale (Ent (h));
		bi::dprint (bi::sprintf (qstr::rope_1f_gun_to_hook_1f, E (h)->gh_len, ternary_77509, at, t90));
		qc::makevectors_mdl (E (h)->angles);
		float t0 = qbi::vlen (E (h)->velocity);
		t1 = qdot (G->v_forward, qbi::normalize (E (h)->origin - G->gg_at));
		bi::dprint (bi::sprintf (qstr::grapple_report_hook_g_motion_time, E (h)->gh_tag, G->time, E (h)->velocity, t0, t1));
		if (G->gg_where == qk::GW_PROP)
		{
			bi::dprint (
			    bi::sprintf (qstr::the_gun_moving_v_1f_u, E (G->gg_ent)->velocity, qbi::vlen (E (G->gg_ent)->velocity)));
		}
		if ((E (h)->gh_state == qk::GS_BITTEN) && (E (h)->gh_kind == qk::GH_PROP) && (E (h)->enemy != G->world))
		{
			t0 = E (h)->enemy.bits ();
			t1 = E (h)->enemy.bits ();
			F (OFS_RETURN) = qbi::vlen (E (E (h)->enemy)->velocity);
			QSETV (OFS_PARM0, E (E (h)->enemy)->velocity - self->velocity);
			int t2 = QI (F (OFS_RETURN));
			QCPP_BUILTIN (161297, 1, 11); // vlen
			bi::dprint (
			    bi::sprintf (qstr::the_load_at_v_moving_v, E (QI (t0))->origin, E (QI (t1))->velocity, t2, F (OFS_RETURN)));
		}
		else if (E (h)->gh_state == qk::GS_LOOSE)
		{
			bi::dprint (bi::sprintf (qstr::n1f_u_s_relative_to_you, qbi::vlen (E (h)->velocity - self->velocity)));
		}
		if (E (h)->takedamage != 0.0f)
		{
			bi::traceline (self->origin + self->view_ofs,
			               at + (qbi::normalize ((at - self->origin) - self->view_ofs) * 4.0f),
			               0.0f,
			               G->self);
			bi::dprint (bi::sprintf (qstr::a_shot_at_it_meets_s,
			                         G->trace_ent == G->world ? qstr::the_world.id () : E (G->trace_ent)->classname.id ()));
		}
		bi::dprint (qstr::nl);
		h = bi::find (Ent (h), fld::classname, qstr::hook).ofs ();
	}
	bi::dprint (
	    bi::sprintf (qstr::grapple_report_g_hooks_main_hand, n, self->weapon, self->weaponflags, self->weapon2, self->weaponflags2));
	bi::dprint (bi::sprintf (qstr::grapple_report_you_at_v_the, self->origin, self->handpos, self->offhandpos));
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
