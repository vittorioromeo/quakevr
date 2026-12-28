// combat.cpp -- the game code of QuakeC's combat.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "world.h" // (MOVE_)
#include "vr/vr_server_counter.hpp"
#include "vr/vr_tracy.h" // (QVR_TRACY_SCOPE: the game functions' zones)
#include "vr/vr_blastcarve.hpp" // (the explosions' world carve: qvr::blastcarve::blast)
#include "vr/vr_shootlights.hpp" // (shootlights: the lamps a blast breaks)
#include "decls/combat.h"
#include "vr/vr_hull.hpp"
#include "vr/vr_ownvolume_wire.hpp" // (the sounds each player has a volume of his own for)
#include "decls/base.h"
#include "decls/dwell.h"
#include "decls/frikbot.h"
#include "decls/items.h"
#include "decls/player.h"
#include "decls/rogue.h"
#include "decls/rogue_dragon.h"
#include "decls/vr.h"
#include "decls/vr_ad.h"
#include "decls/vr_agarmor.h"
#include "decls/vr_arena.h"
#include "decls/vr_armedgrunt.h"
#include "decls/vr_armedgrunt_play.h"
#include "decls/vr_carry.h"
#include "decls/vr_melee.h"
#include "decls/vr_mg.h"
#include "decls/vr_mg3.h"
#include "decls/vr_mg3_shub.h"
#include "decls/vr_mg3_supershambler.h"
#include "decls/vr_run.h"
#include "decls/vr_smallgibs.h"
#include "decls/vr_stealth.h"
#include "decls/vr_util.h"
#include "decls/vr_wpnholster.h"
#include "decls/weapons.h"
#include "gview/combat.h"
#include "game_fields.h"
#include "game_ent.h"
#include "vr_achieve.h"
#include "vr_to.h"
#include "vr_dynamite.h"
#include "vr_gibblast.h"
#include "game_consts.h"
#include "vr_dmgflags.h"
#include "vr_radiuslist.h"

namespace
{
namespace fld
{
constexpr int health = 48;
constexpr int effects = 32;
constexpr int classname = 28;
constexpr int pos1_z = 532;
constexpr int velocity = 16;
constexpr int velocity_y = 17;
constexpr int armorvalue = 82;
constexpr int dmg_save = 93;
constexpr int angles_x = 19;
constexpr int angles_z = 21;
constexpr int vr_parry_stagger_until = 675;
} // namespace fld
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_Hit_Bloodless = 647;
constexpr int VR_Hit_SetZone = 648;
constexpr int VR_Hit_On = 649;
constexpr int VR_Hit_Zone = 650;
constexpr int VR_Hit_Pellets = 651;
constexpr int VR_Hit_PelletPart = 652;
constexpr int VR_Hit_Discharge = 653;
constexpr int VR_Hit_Blast = 654;
constexpr int VR_Hit_Where = 655;
constexpr int VR_Hit_Push = 656;
constexpr int VR_Hit_Begin = 657;
constexpr int VR_Hit_BeginProjectile = 658;
constexpr int VR_Hit_BeginBloodless = 659;
constexpr int VR_Hit_BeginAs = 660;
constexpr int VR_Hit_At = 661;
constexpr int VR_Hit_Hitscan = 662;
constexpr int VR_Melee_CapDamage = 663;
constexpr int VR_Hit_End = 664;
constexpr int CanDamage = 665;
constexpr int Killed = 666;
constexpr int VR_Corpse_Parts = 667;
constexpr int VR_Corpse_Health = 668;
constexpr int VR_Corpse_NoGib = 669;
constexpr int VR_Corpse_DieWhole = 670;
constexpr int VR_Corpse_Watch = 671;
constexpr int VR_Corpse_Unwatch = 672;
constexpr int VR_Corpse_ArmDying = 673;
constexpr int VR_Corpse_Think2 = 674;
constexpr int VR_Corpse_Clear = 675;
constexpr int VR_Corpse_Arm = 676;
constexpr int VR_Corpse_PositionalFactor = 677;
constexpr int VR_Hit_Class = 678;
constexpr int VR_Hit_Bleeds = 679;
constexpr int VR_Hit_TargetBleeds = 680;
constexpr int VR_Hit_ShotKind = 681;
constexpr int VR_Hit_BlowKind = 682;
constexpr int VR_Corpse_Damage = 683;
constexpr int VR_Corpse_Gib = 684;
constexpr int VR_Corpse_Struck = 685;
constexpr int VR_Corpse_StrikeFrame = 686;
constexpr int getVRMeleeBloodlust = 687;
constexpr int VR_Monster_Fall = 688;
constexpr int VR_Shove_Start = 689;
constexpr int VR_Shove_Landed = 690;
constexpr int VR_Shove_End = 691;
constexpr int VR_Shove_Think = 692;
constexpr int VR_Push_Mass = 693;
constexpr int VR_Push = 694;
constexpr int VR_GibKind = 695;
constexpr int VR_KillPush_Mult = 696;
constexpr int VR_Gib_Overkill = 697;
constexpr int VR_GibSpeedScale = 698;
constexpr int VR_Climb_KnockOff = 699;
constexpr int VR_Ragdoll_NoteDeathHit = 700;
constexpr int VR_BulletTime_Earn = 701;
constexpr int VR_Provoke = 702;
constexpr int T_DamageDeal = 703;
constexpr int T_DamageImpl = 704;
constexpr int VR_Parry_MeleeMonster = 705;
constexpr int VR_Parry_Range = 706;
constexpr int VR_Parry_WeaponLine = 707;
constexpr int VR_Parry_LineBlocks = 708;
constexpr int VR_Parry_Blocks = 709;
constexpr int VR_Parry_Probe = 710;
constexpr int VR_Parry_ArmsCrossed = 711;
constexpr int VR_Parry_Guard = 712;
constexpr int VR_Parry_Hold = 713;
constexpr int VR_Parry_Unsway = 714;
constexpr int VR_Parry_Pose = 715;
constexpr int VR_Leap_BlowEnded = 716;
constexpr int VR_Parry_Recover = 717;
constexpr int VR_Parry_TimingShare = 718;
constexpr int VR_Poise = 719;
constexpr int VR_Poise_Factor = 720;
constexpr int VR_Parry_GuardFrame = 721;
constexpr int VR_Parry_Strength = 722;
constexpr int VR_Parry_InterruptFor = 723;
constexpr int VR_Parry_Interrupt = 724;
constexpr int VR_Parry_HandFor = 725;
constexpr int VR_Parry_FlatGuard = 726;
constexpr int VR_Parry_FlatFists = 727;
constexpr int VR_Parry = 728;
constexpr int T_Damage = 729;
constexpr int VR_QuadSound = 730;
constexpr int T_Damage_VRMelee = 731;
constexpr int VR_ExplosionRumble = 732;
constexpr int T_RadiusDamage = 733;
constexpr int SUB_Null = 879;
constexpr int SUB_Remove = 881;
constexpr int VR_Gib_Die = 1100;
constexpr int MG_func_explode_die = 1777;
constexpr int VR_Decap_ZombieDie = 3376;
constexpr int demon_die = 5008;
constexpr int dog_die = 5105;
constexpr int enf_die = 5227;
constexpr int f_death1 = 5293;
constexpr int fish_die = 5314;
constexpr int hknight_die = 5392;
constexpr int knight_die = 5601;
constexpr int ogre_die = 5749;
constexpr int shalrath_die = 5882;
constexpr int sham_die = 5985;
constexpr int army_die = 6102;
constexpr int wiz_die = 6247;
constexpr int gremlin_die = 6931;
constexpr int scourge_die = 7032;
constexpr int eel_death16 = 7300;
constexpr int eel_death = 7301;
constexpr int rknight_die = 8626;
constexpr int supsham_die = 8922;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
// sysdmg: VR_Hit_InflictorFlags' inflictors made before .vr_dmgflags (saves) or by code that does not set it
constexpr game::StrImm vr_burn {55234}; // "vr_burn"
constexpr game::StrImm vr_adflame {70654}; // "vr_adflame"
constexpr game::StrImm proj_flame {67620}; // "proj_flame"
constexpr game::StrImm lava_spike {55219}; // "lava_spike"
constexpr game::StrImm progs_laser_mdl {55587}; // "progs/laser.mdl"
constexpr game::StrImm progs_lavaball_mdl {56721}; // "progs/lavaball.mdl"
constexpr game::StrImm a_blast_of_g_s {53768}; // "a blast of %g (%s)"
constexpr game::StrImm a_blow_landed {53836}; // "a blow landed"
constexpr game::StrImm ahead {53784}; // ", ahead "
constexpr game::StrImm along_ahead_left_up {53789}; // ", along (ahead left up) "
constexpr game::StrImm arms {53816}; // "arms"
constexpr game::StrImm at {53810}; // " at "
constexpr game::StrImm blade_first {53764}; // "blade first"
constexpr game::StrImm buzzsaw {53699}; // "buzzsaw"
constexpr game::StrImm climb_knocked_off_the_hold_by {53766}; // "climb: knocked off the hold by %s\n"
constexpr game::StrImm cooldown {53817}; // "cooldown"
constexpr game::StrImm corpse {53725}; // "corpse: "
constexpr game::StrImm corpse_s_dies_whole_vr_corpse {53724}; // "corpse: %s dies whole (vr_corpse_nogib 2; health %.0f)\n"
constexpr game::StrImm corpse_s_hit_by_s_s {53740}; // "corpse: %s hit by %s (%s x%.2f) for %.1f, never gibbed (v..."
constexpr game::StrImm corpse_s_hit_by_s_s_2 {53741}; // "corpse: %s hit by %s (%s x%.2f) for %.1f, %.1f left%s\n"
constexpr game::StrImm damage_nl {53754}; // " damage\n"
constexpr game::StrImm damage_s_g_by_a_melee {53837}; // "damage: %s %g by a melee blow (part %g x%.2f at %v), heal..."
constexpr game::StrImm damage_s_g_by_s_part {53832}; // "damage: %s %g by %s (part %g at %v), health %g\n"
constexpr game::StrImm degrees {53811}; // " degrees, "
constexpr game::StrImm demon_dland2_wav {53818}; // "demon/dland2.wav"
constexpr game::StrImm dirparry_s_s_swing_already_stopped {53808}; // "dirparry: %s's swing already stopped: nothing lands\n"
constexpr game::StrImm dying {53726}; // " dying, "
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm exhausted_the_blow_knocks_the_weapon {53830}; // "Exhausted: the blow knocks the weapon out of your hand!\n"
constexpr game::StrImm fall_s_landed_at_g_u {53748}; // "fall: %s landed at %g u/s (a %g unit drop): %g damage%s\n"
constexpr game::StrImm fisthit_wav {53746}; // "fisthit.wav"
constexpr game::StrImm flatfists_parry_g_s_damage_g {53824}; // "flatfists: parry %g (%s), damage %g -> %g\n"
constexpr game::StrImm flatguard_parry_g_s_nl {53829}; // "flatguard: parry %g (%s)\n"
constexpr game::StrImm flinch {53796}; // "flinch"
constexpr game::StrImm func_axe_button {53772}; // "func_axe_button"
constexpr game::StrImm func_explode {53698}; // "func_explode"
constexpr game::StrImm gib_speed_x_2f_nl {53744}; // ", gib speed x%.2f)\n"
constexpr game::StrImm gibbed_kills {53743}; // " gibbed (kills: "
constexpr game::StrImm health {53788}; // ", health "
constexpr game::StrImm heavy_stagger {53798}; // "heavy stagger"
constexpr game::StrImm hipitems_empathy2_wav {53770}; // "hipitems/empathy2.wav"
constexpr game::StrImm hit {53771}; // "hit"
constexpr game::StrImm items_damage3_wav {53834}; // "items/damage3.wav"
constexpr game::StrImm items_protect3_wav {53769}; // "items/protect3.wav"
constexpr game::StrImm kill_push_s_by_s_g {53833}; // "kill push: %s by %s (%g damage): x%.2f\n"
constexpr game::StrImm knocked_down {53749}; // " (knocked down)"
constexpr game::StrImm landed_from {53752}; // " landed from "
constexpr game::StrImm lies_still {53737}; // " lies still, "
constexpr game::StrImm melee_debug_strength_x_zone_2f {53676}; // "melee debug: strength x zone %.2f capped to %.2f (vr_mele..."
constexpr game::StrImm monster_armagon {53658}; // "monster_armagon"
constexpr game::StrImm monster_army {53651}; // "monster_army"
constexpr game::StrImm monster_demon1 {53520}; // "monster_demon1"
constexpr game::StrImm monster_dog {53519}; // "monster_dog"
constexpr game::StrImm monster_dragon {53660}; // "monster_dragon"
constexpr game::StrImm monster_fish {53523}; // "monster_fish"
constexpr game::StrImm monster_gremlin {53518}; // "monster_gremlin"
constexpr game::StrImm monster_hell_knight {53638}; // "monster_hell_knight"
constexpr game::StrImm monster_knight {53524}; // "monster_knight"
constexpr game::StrImm monster_morph {53776}; // "monster_morph"
constexpr game::StrImm monster_mummy {53721}; // "monster_mummy"
constexpr game::StrImm monster_ogre {53624}; // "monster_ogre"
constexpr game::StrImm monster_ogre_marksman {53665}; // "monster_ogre_marksman"
constexpr game::StrImm monster_scourge {53656}; // "monster_scourge"
constexpr game::StrImm monster_shambler {53630}; // "monster_shambler"
constexpr game::StrImm monster_super_shambler {53773}; // "monster_super_shambler"
constexpr game::StrImm monster_super_wrath {53774}; // "monster_super_wrath"
constexpr game::StrImm monster_sword {53775}; // "monster_sword"
constexpr game::StrImm monster_tarbaby {53521}; // "monster_tarbaby"
constexpr game::StrImm monster_zombie {53635}; // "monster_zombie"
constexpr game::StrImm nl {53510}; // "\n"
constexpr game::StrImm no_parry {53786}; // ": no parry"
constexpr game::StrImm no_ragdoll {53801}; // " (no ragdoll)"
constexpr game::StrImm not_blade_first {53765}; // "not blade first"
constexpr game::StrImm off {53501}; // "off"
constexpr game::StrImm off_level {53782}; // ": off level "
constexpr game::StrImm off_the_attacker_s_line {53783}; // ", off the attacker's line "
constexpr game::StrImm parries {53785}; // ": PARRIES"
constexpr game::StrImm parry {53815}; // "parry"
constexpr game::StrImm parry_2 {53822}; // "parry: "
constexpr game::StrImm parry_flat_fists_crossed_arms_the {53805}; // "parry: flat fists: crossed arms, the blow from %g degrees..."
constexpr game::StrImm parry_flat_fists_the_blow_from {53804}; // "parry: flat fists: the blow from %g degrees off the view ..."
constexpr game::StrImm parry_flat_guard_hand_g_the {53803}; // "parry: flat guard: hand %g, the blow from %g degrees off ..."
constexpr game::StrImm parry_flat_guard_the_blow_from {53802}; // "parry: flat guard: the blow from %g degrees off the view ..."
constexpr game::StrImm parry_interrupt_s_recovered_its_pose {53791}; // "parry interrupt: %s recovered (its pose's stagger, %.2f s)\n"
constexpr game::StrImm parry_interrupt_s_remaining_melee_hit {53806}; // "parry interrupt: %s remaining melee hit cancelled\n"
constexpr game::StrImm parry_interrupt_s_staggered_2f_s {53792}; // "parry interrupt: %s staggered %.2f s (an active ragdoll)\n"
constexpr game::StrImm parry_interrupt_s_staggered_2f_s_2 {53793}; // "parry interrupt: %s staggered %.2f s (pain frames %g from..."
constexpr game::StrImm parry_none {53809}; // "parry: none: "
constexpr game::StrImm parry_outcome_s_strength_2f_s {53794}; // "parry outcome: %s strength %.2f%s poise %s ratio %.2f: bl..."
constexpr game::StrImm parry_outcome_s_strength_2f_s_2 {53799}; // "parry outcome: %s strength %.2f%s poise %g ratio %.2f: "
constexpr game::StrImm parry_probe_hand {53780}; // "parry probe: hand "
constexpr game::StrImm parry_s_again_2f_s_after {53813}; // "parry: %s again %.2f s after its last parried blow%s: coo..."
constexpr game::StrImm pendulum {53701}; // "pendulum"
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm player_axhit2_wav {53747}; // "player/axhit2.wav"
constexpr game::StrImm player_udeath_wav {53745}; // "player/udeath.wav"
constexpr game::StrImm progs_eelgib_mdl {53723}; // "progs/eelgib.mdl"
constexpr game::StrImm progs_gib1_mdl {53702}; // "progs/gib1.mdl"
constexpr game::StrImm progs_gib2_mdl {53703}; // "progs/gib2.mdl"
constexpr game::StrImm progs_gib3_mdl {53704}; // "progs/gib3.mdl"
constexpr game::StrImm progs_h_demon_mdl {53708}; // "progs/h_demon.mdl"
constexpr game::StrImm progs_h_dog_mdl {53707}; // "progs/h_dog.mdl"
constexpr game::StrImm progs_h_grem_mdl {53718}; // "progs/h_grem.mdl"
constexpr game::StrImm progs_h_guard_mdl {53705}; // "progs/h_guard.mdl"
constexpr game::StrImm progs_h_hellkn_mdl {53710}; // "progs/h_hellkn.mdl"
constexpr game::StrImm progs_h_knight_mdl {53711}; // "progs/h_knight.mdl"
constexpr game::StrImm progs_h_mega_mdl {53706}; // "progs/h_mega.mdl"
constexpr game::StrImm progs_h_ogre_mdl {53709}; // "progs/h_ogre.mdl"
constexpr game::StrImm progs_h_player_mdl {53722}; // "progs/h_player.mdl"
constexpr game::StrImm progs_h_scourg_mdl {53719}; // "progs/h_scourg.mdl"
constexpr game::StrImm progs_h_shal_mdl {53715}; // "progs/h_shal.mdl"
constexpr game::StrImm progs_h_shams_mdl {53716}; // "progs/h_shams.mdl"
constexpr game::StrImm progs_h_wizard_mdl {53717}; // "progs/h_wizard.mdl"
constexpr game::StrImm progs_h_zombie_mdl {53720}; // "progs/h_zombie.mdl"
constexpr game::StrImm progs_statgib1_mdl {53452}; // "progs/statgib1.mdl"
constexpr game::StrImm progs_statgib2_mdl {53453}; // "progs/statgib2.mdl"
constexpr game::StrImm progs_statgib3_mdl {53454}; // "progs/statgib3.mdl"
constexpr game::StrImm progs_vr_rock1_mdl {53712}; // "progs/vr_rock1.mdl"
constexpr game::StrImm progs_vr_rock2_mdl {53713}; // "progs/vr_rock2.mdl"
constexpr game::StrImm progs_vr_rock3_mdl {53714}; // "progs/vr_rock3.mdl"
constexpr game::StrImm quad_sound_s_nl {53835}; // "quad sound: %s\n"
constexpr game::StrImm s_2f_s_s_repeat_g {53800}; // "%s %.2f s%s (repeat %g, x%.2f, timing x%.2f)\n"
constexpr game::StrImm same_attack {53814}; // ", same attack"
constexpr game::StrImm shove {53751}; // "shove: "
constexpr game::StrImm shove_slide_s_went_1f_units {53755}; // "shove slide: %s went %.1f units standing\n"
constexpr game::StrImm space {53739}; // " "
constexpr game::StrImm stagger {53797}; // "stagger"
constexpr game::StrImm the_blow_knocks_the_weapon_out {53831}; // "The blow knocks the weapon out of your hand!\n"
constexpr game::StrImm throw_gib_s_struck_by_a {53763}; // "throw gib: %s struck by a thrown blade (%s): %.0f health,..."
constexpr game::StrImm thrown_weapon {53762}; // "thrown_weapon"
constexpr game::StrImm to_gib_box {53738}; // " to gib, box "
constexpr game::StrImm to_gib_nl {53727}; // " to gib\n"
constexpr game::StrImm trigger_explosion {53767}; // "trigger_explosion"
constexpr game::StrImm two_hands {53787}; // ", two hands"
constexpr game::StrImm two_hands_2 {53828}; // "two hands"
constexpr game::StrImm two_hands_nl {53827}; // " (two hands)\n"
constexpr game::StrImm units {53753}; // " units, "
constexpr game::StrImm units_nl {53812}; // " units\n"
constexpr game::StrImm vengeance {53700}; // "Vengeance"
constexpr game::StrImm vr_parry_wav {53825}; // "vr/parry.wav"
constexpr game::StrImm vr_shove {53750}; // "vr_shove"
constexpr game::StrImm weapon {53781}; // " weapon "
constexpr game::StrImm well_timed {53795}; // " (well timed)"
constexpr game::StrImm with_crossed_arms_nl {53823}; // " with crossed arms\n"
constexpr game::StrImm with_hand {53826}; // " with hand "
constexpr game::StrImm worn_out_but_too_small_a {53742}; // " (worn out, but too small a hit to gib it)"
} // namespace qstr
using game::Ent;
using game::FnFrame;
using game::SelfScope;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{


// combat.qc:29
float VR_Hit_Bloodless ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Hit_Bloodless);
	// return hit_nobleed || hit_kind == QVR_HITKIND_BASH || hit_kind == QVR_HITKIND_SHOVE ||
	bool t1 = G->hit_kind == qk::QVR_HITKIND_SHOVE;
	return (G->hit_nobleed || (G->hit_kind == qk::QVR_HITKIND_BASH)) || t1 ||
	       ((G->hit_kind == qk::QVR_HITKIND_MELEE) && G->vr_melee_slap);
}

// combat.qc:60
void VR_Hit_SetZone (Ent xTarg, float xZone, glm::vec3 xAt)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Hit_SetZone);
	G->hit_targ = xTarg;
	G->hit_time = G->time;
	G->hit_zone = xZone;
	G->hit_at = xAt;
}

// combat.qc:69
float VR_Hit_On (Ent xTarg)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Hit_On);
	return (G->hit_targ == xTarg) && (G->hit_time == G->time);
}

// combat.qc:75
float VR_Hit_Zone (Ent xTarg)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Hit_Zone);
	float ternary;
	if (qc::VR_Hit_On (xTarg) != 0.0f)
	{
		ternary = G->hit_zone;
		return ternary;
	}
	ternary = -1.0f;
	return ternary;
}

// combat.qc:81
float VR_Hit_Pellets ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Hit_Pellets);
	float ternary;
	if (G->hit_blast != 0.0f)
	{
		ternary = G->hit_pellets;
		return ternary;
	}
	ternary = 0.0f;
	return ternary;
}

// combat.qc:88
float VR_Hit_PelletPart (float xLimbs)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Hit_PelletPart);
	if ((G->hit_pelparts.x * 2.0f) >= G->hit_pellets)
	{
		return 1.0f;
	}
	if ((G->hit_pelparts.z * 2.0f) > G->hit_pellets)
	{
		return 3.0f;
	}
	if (xLimbs && ((G->hit_pelparts.y * 2.0f) > G->hit_pellets))
	{
		return 2.0f;
	}
	return 0.0f;
}

// combat.qc:107
float VR_Hit_Discharge (Ent xInflictor, Ent xAttacker)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Hit_Discharge);
	return (G->hit_kind == qk::QVR_HITKIND_SPLASH) && (xInflictor == xAttacker) &&
	       (float)((int)E (xAttacker)->flags & (int)qk::FL_CLIENT);
}

// combat.qc:113
float VR_Hit_Blast (Ent xInflictor, Ent xAttacker)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Hit_Blast);
	return ((G->hit_kind == qk::QVR_HITKIND_SPLASH) || G->IsExplosionDamage) &&
	       !qc::VR_Hit_Discharge (xInflictor, xAttacker);
}

// A blast's hit on `targ`: VR_Hit_Blast's, or the rocket's or grenade's own that went off on it.
static bool blastOn (Ent targ, Ent inflictor, Ent attacker)
{
	return gibblast::direct (targ) || qc::VR_Hit_Blast (inflictor, attacker) != 0.0f;
}

// combat.qc:127
void VR_Hit_Where (Ent xTarg, Ent xInflictor, Ent xAttacker, glm::vec3 xDir)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Hit_Where);
	glm::vec3 mid = (E (xTarg)->absmin + E (xTarg)->absmax) * 0.5f;
	if (blastOn (xTarg, xInflictor, xAttacker))
	{
		glm::vec3 at = E (xInflictor)->origin;
		at.x = qbi::min_ (qbi::max_ (at.x, E (xTarg)->absmin.x), E (xTarg)->absmax.x);
		at.y = qbi::min_ (qbi::max_ (at.y, E (xTarg)->absmin.y), E (xTarg)->absmax.y);
		at.z = qbi::min_ (qbi::max_ (at.z, E (xTarg)->absmin.z), E (xTarg)->absmax.z);
		G->hit_where = at;
		G->hit_whereway = mid - E (xInflictor)->origin;
		return;
	}
	// float missile = xInflictor != xTarg && xInflictor != world && !(xInflictor.flags & (FL_MONSTER | FL_CLIENT));
	float missile = (xInflictor != xTarg) && (xInflictor != G->world) && !(float)((int)E (xInflictor)->flags & (int)40.0f);
	glm::vec3 p = glm::vec3 (0.0f, 0.0f, 0.0f);
	if (qc::VR_Hit_On (xTarg) != 0.0f)
	{
		glm::vec3 ternary = qvne (G->hit_at, glm::vec3 (0.0f, 0.0f, 0.0f)) ? G->hit_at : G->hit_pos;
		p = ternary;
	}
	G->hit_where = mid;
	if (qvne (p, glm::vec3 (0.0f, 0.0f, 0.0f)) && (qbi::vlen (p - mid) < qk::HIT_NEAR))
	{
		G->hit_where = p;
	}
	else
	{
		if (missile && (qbi::vlen (E (xInflictor)->origin - mid) < qk::HIT_NEAR))
		{
			G->hit_where = E (xInflictor)->origin;
		}
	}
	G->hit_whereway = xDir;
	if (qvne (G->hit_whereway, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		return;
	}
	if (missile && qvne (E (xInflictor)->velocity, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		// a missile's flight
		G->hit_whereway = E (xInflictor)->velocity;
		return;
	}
	if ((xAttacker != xTarg) && (xAttacker != G->world))
	{
		G->hit_whereway = mid - ((E (xAttacker)->absmin + E (xAttacker)->absmax) * 0.5f);
		return;
	}
	if ((xInflictor != xTarg) && (xInflictor != G->world))
	{
		G->hit_whereway = mid - ((E (xInflictor)->absmin + E (xInflictor)->absmax) * 0.5f);
	}
}

// combat.qc:196
void VR_Hit_Push ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Hit_Push);
	if ((G->hit_depth > 0.0f) && (G->hit_begun != G->time))
	{
		G->hit_depth = 0.0f;
	}
	if ((G->hit_depth > 0.0f) && (G->hit_depth <= qk::HIT_STACK))
	{
		float i = G->hit_depth - 1.0f;
		game::ref (G->hit_s_kind, i) = G->hit_kind;
		game::ref (G->hit_s_hand, i) = G->hit_hand;
		game::ref (G->hit_s_weapon, i) = G->hit_weapon.id ();
		game::ref (G->hit_s_proj, i) = G->hit_proj;
		game::ref (G->hit_s_pos, (i * 3.0f) / 3.0f) = G->hit_pos;
		game::ref (G->hit_s_dir, (i * 3.0f) / 3.0f) = G->hit_dir;
		game::ref (G->hit_s_nobleed, i) = G->hit_nobleed;
		game::ref (G->hit_s_core, i) = G->vr_mdmg_core;
	}
	G->hit_depth = G->hit_depth + 1.0f;
	G->hit_begun = G->time;
}

// combat.qc:220
void VR_Hit_Begin (float xKind, float xHand, glm::vec3 xPos, glm::vec3 xDir)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Hit_Begin);
	qc::VR_Hit_Push ();
	G->hit_kind = xKind;
	G->hit_hand = xHand;
	G->hit_pos = xPos;
	G->hit_dir = xDir;
	G->hit_proj = 0.0f;
}

// combat.qc:231
void VR_Hit_BeginProjectile (glm::vec3 xPos, glm::vec3 xDir)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Hit_BeginProjectile);
	qc::VR_Hit_Begin (qk::QVR_HITKIND_SHOT, -1.0f, xPos, xDir);
	G->hit_proj = 1.0f;
}

// combat.qc:238
void VR_Hit_BeginBloodless (glm::vec3 xPos, glm::vec3 xDir)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Hit_BeginBloodless);
	qc::VR_Hit_Begin (qk::QVR_HITKIND_NONE, -1.0f, xPos, xDir);
	G->hit_nobleed = 1.0f;
}

// combat.qc:246
void VR_Hit_BeginAs (float xKind, float xBloodless)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Hit_BeginAs);
	qc::VR_Hit_Push ();
	if (xKind >= 0.0f)
	{
		G->hit_kind = xKind;
	}
	if (xBloodless != 0.0f)
	{
		G->hit_nobleed = 1.0f;
	}
}

// combat.qc:260
void VR_Hit_At (glm::vec3 xPos, glm::vec3 xDir)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Hit_At);
	G->hit_pos = xPos;
	G->hit_dir = xDir;
}

// combat.qc:268
float VR_Hit_Hitscan ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Hit_Hitscan);
	return (G->hit_kind == qk::QVR_HITKIND_SHOT) && (!G->hit_proj);
}

// combat.qc:278
float VR_Melee_CapDamage (float xDamage, float xZone)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Melee_CapDamage);
	float c = G->vr_mdmg_core * xZone;
	float t0 = (G->hit_kind != qk::QVR_HITKIND_MELEE) || (G->hit_hand != G->vr_mdmg_hand);
	bool t1 = c <= 0.0f;
	if (t0 || t1)
	{
		return xDamage;
	}
	float lo = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_melee_dmg_min));
	float hi = qbi::max_ (lo, qbi::cvar_hget (G->cvarh_vr_melee_dmg_max));
	float capped = qbi::min_ (hi, qbi::max_ (lo, c));
	if (capped != c && qbi::cvar_hget (G->cvarh_developer) >= 2.0f)
	{
		bi::dprint (bi::sprintf (qstr::melee_debug_strength_x_zone_2f, c, capped));
	}
	return (xDamage * capped) / c;
}

// combat.qc:296
void VR_Hit_End ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Hit_End);
	if ((G->hit_depth > 1.0f) && (G->hit_begun == G->time))
	{
		G->hit_depth = G->hit_depth - 1.0f;
		if (G->hit_depth <= qk::HIT_STACK)
		{
			float i = G->hit_depth - 1.0f;
			G->hit_kind = game::at (G->hit_s_kind, i);
			G->hit_hand = game::at (G->hit_s_hand, i);
			G->hit_weapon = game::Str (game::at (G->hit_s_weapon, i));
			G->hit_proj = game::at (G->hit_s_proj, i);
			G->hit_pos = game::at (G->hit_s_pos, (i * 3.0f) / 3.0f);
			G->hit_dir = game::at (G->hit_s_dir, (i * 3.0f) / 3.0f);
			G->hit_nobleed = game::at (G->hit_s_nobleed, i);
			G->vr_mdmg_core = game::at (G->hit_s_core, i);
			return;
		}
	}
	G->hit_depth = 0.0f;
	G->vr_mdmg_core = 0.0f;
	G->hit_kind = qk::QVR_HITKIND_NONE;
	G->hit_hand = -1.0f;
	G->hit_weapon = qstr::empty;
	G->hit_proj = 0.0f;
	G->hit_pos = glm::vec3 (0.0f, 0.0f, 0.0f);
	G->hit_dir = glm::vec3 (0.0f, 0.0f, 0.0f);
	G->hit_nobleed = 0.0f;
}

// combat.qc:336
float CanDamage (Ent self, Ent targ, Ent inflictor)
{
	QCPP_VM ();
	const FnFrame frame (fnum::CanDamage);
	if (E (targ)->movetype == qk::MOVETYPE_PUSH)
	{
		bi::traceline (E (inflictor)->origin, 0.5f * (E (targ)->absmin + E (targ)->absmax), 1.0f, self);
		if (G->trace_fraction == 1.0f)
		{
			return 1.0f;
		}
		if (G->trace_ent == targ)
		{
			return 1.0f;
		}
		return 0.0f;
	}
	bi::traceline (E (inflictor)->origin, E (targ)->origin, 1.0f, self);
	if (G->trace_fraction == 1.0f)
	{
		return 1.0f;
	}
	bi::traceline (E (inflictor)->origin, E (targ)->origin + glm::vec3 (15.0f, 15.0f, 0.0f), 1.0f, self);
	if (G->trace_fraction == 1.0f)
	{
		return 1.0f;
	}
	bi::traceline (E (inflictor)->origin, E (targ)->origin + glm::vec3 (-15.0f, -15.0f, 0.0f), 1.0f, self);
	if (G->trace_fraction == 1.0f)
	{
		return 1.0f;
	}
	bi::traceline (E (inflictor)->origin, E (targ)->origin + glm::vec3 (-15.0f, 15.0f, 0.0f), 1.0f, self);
	if (G->trace_fraction == 1.0f)
	{
		return 1.0f;
	}
	bi::traceline (E (inflictor)->origin, E (targ)->origin + glm::vec3 (15.0f, -15.0f, 0.0f), 1.0f, self);
	if (G->trace_fraction == 1.0f)
	{
		return 1.0f;
	}
	return 0.0f;
}

// combat.qc:387
void Killed (Ent targ, Ent attacker)
{
	QCPP_VM ();
	const FnFrame frame (fnum::Killed);
	int oself;
	// (a monster's own refusal to die: a Dwell boss's phase ends instead, dw_bosses.qc)
	if (E (targ)->th_survive)
	{
		oself = G->self.ofs ();
		G->self = targ;
		float kept = QCALLDF (E (G->self)->th_survive);
		G->self = Ent (oself);
		if (kept != 0.0f)
		{
			return;
		}
		// QVR: its body may be noticed (vr_stealth.qc)
	}
	qc::VR_Stealth_Died (targ);
	// AD support: AD's keys on our monsters (deathtarget) in an AD map
	qc::AD_MonsterKilled (targ, attacker);
	oself = G->self.ofs ();
	G->self = targ;
	int t0 = QI (qc::VR_IsDummy (G->self));
	float t1 = (QF (t0) != 0.0f) && !qc::VR_Dummy_Killed (G->self);
	if (QF (t0) && t1)
	{
		G->self = Ent (oself);
		return;
	}
	// QVR: killed unawares: the others near it turn on him, its cry heard (vr_stealth.qc)
	qc::VR_Stealth_Killed (targ, attacker);
	// (a dead monster's, its head's or its gibs': no gate route left for portal tosses)
	targ.set (&qfields::vr_ai_gate, 0.0f);
	// (killed staggered: it dies upright)
	qc::VR_Parry_Unsway (targ);
	if (E (G->self)->health < -99.0f)
	{
		// don't let sbar look bad if a player
		game::self ().set (&qfields::health, -99.0f);
	}
	if (E (G->self)->charmed != 0.0f)
	{
		QSETI (G->self,
		       fld::effects,
		       89131,
		       QI (E (G->self)->effects - (float)((int)E (G->self)->effects & (int)qk::EF_DIMLIGHT)));
	}
	// VR: or the rerelease's brush box as a loose prop (MOVETYPE_TOSS: vr_explobox_physics): its detonation fires its
	// targets, not monster_death_use too (vr_mg_world_test 2's "fires its target once")
	if ((E (G->self)->movetype == qk::MOVETYPE_PUSH) || (E (G->self)->movetype == qk::MOVETYPE_NONE) ||
	    E (G->self)->th_die == game::Fn (fnum::MG_func_explode_die))
	{
		if (qc::MG_WorldCampaign () && QCPP_SEQ (E (G->self)->classname, qstr::func_explode))
		{
			game::self ().set (&qfields::enemy, attacker);
		}
		QCALLD (E (G->self)->th_die);
		G->self = Ent (oself);
		return;
	}
	game::self ().set (&qfields::enemy, attacker);
	achieve::monsterKilled (targ, attacker);
	t0 = QI (E (G->self)->vr_mg3_infected);
	t1 = QF (t0) != 0.0f;
	if (QI (t1))
	{
		t1 = (float)((int)E (G->self)->flags & (int)qk::FL_MONSTER);
	}
	// mpgame: only a living monster turns as it dies, never its corpse struck again (a dead body's turn rose a monster
	// with the corpse's death and ragdoll: AD's, before AD's death turned them, vr_ad_monsters.cpp VR_AD_InfectedTurn)
	if (QF (t0) && t1 && E (G->self)->vr_corpse == 0.0f && E (G->self)->deadflag == 0.0f)
	{
		qc::MG3_Infected_Turn (attacker);
		G->self = Ent (oself);
		return;
	}
	// infectdog: whatever dies its own death here is no longer infected: its body never turns later (a corpse's blow:
	// Killed again, the dog risen with the corpse's death, its ragdoll and no damage taken; mpgame's case)
	game::self ().set (&qfields::vr_mg3_infected, 0.0f);
	t0 = QI ((float)((int)E (G->self)->flags & (int)qk::FL_MONSTER));
	t1 = (QF (t0) != 0.0f) && !E (G->self)->vr_dummy_dead;
	if (QF (t0) && t1 && (!qc::MGH_Active () || QCPP_SNE (E (G->self)->classname, qstr::monster_zombie)))
	{
		G->killed_monsters = G->killed_monsters + 1.0f;
		qc::WriteByte (to::everyone (), qk::SVC_KILLEDMONSTER);
	}
	if (QCPP_SEQ (E (attacker)->classname, qstr::buzzsaw) || QCPP_SEQ (E (attacker)->classname, qstr::vengeance) ||
	    QCPP_SEQ (E (attacker)->classname, qstr::pendulum))
	{
		game::self ().set (&qfields::health, -99.0f);
	}
	game::self ().set (&qfields::gravity, 1.0f);
	qc::ClientObituary (game::self (), G->self, attacker);
	game::self ().set (&qfields::takedamage, qk::DAMAGE_NO);
	qc::MGH_Kill (attacker);
	// QVR: Survival Arena: one of its wave's monsters fell, and what that is worth (vr_arena.qc)
	qc::VR_ARENA_MonsterDie (game::self ());
	// QVR: Survival Arena's perks: a foe's fall, by whom (vr_arena_perks.qc)
	qc::VR_ARK_Kill (G->self, attacker);
	game::self ().set (&qfields::touch, game::Fn (fnum::SUB_Null));
	qc::monster_death_use ();
	// VR: never gibbed (vr_corpse_nogib 2: testing ragdolls with explosions)
	qc::VR_Corpse_DieWhole (G->self);
	// VR: beheaded by the blow (vr_decap.qc): its ragdoll headless at once, its head flying; dies whole
	qc::VR_Decap_Killed (G->self);
	// VR: a living one's lasting shock (shorter) carried on as a body's (vr_shock.qc)
	qc::VR_Shock_Killed (G->self);
	// VR: knocked down (vr_knockdown.qc): already a ragdoll
	float kdDown = E (G->self)->vr_knockdown == 1.0f;
	float kdModel = E (G->self)->modelindex;
	game::self ().set (&qfields::vr_knockdown, 0.0f);
	QCALLD (E (G->self)->th_die);
	if (kdDown && (E (G->self)->modelindex == kdModel) && !E (G->self)->vr_gib)
	{
		// its death code at once: its scream, its drops; its ragdoll stays as it lies
		qc::VR_Knockdown_FastForwardDeath ();
	}
	if (E (G->self)->vr_gib != 0.0f)
	{
		game::self ().set (&qfields::solid, qk::SOLID_NOT_BUT_TOUCHABLE);
	}
	qc::VR_Corpse_Watch (G->self);
	qc::VR_Gore_Killed (G->self);
	G->self = Ent (oself);
}

// combat.qc:653
float VR_Corpse_Parts (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Corpse_Parts);
	float ternary_77501, ternary_77502;
	int ternary;
	G->vr_corpse_healthh = G->cvarh_vr_corpse_health_grunt;
	G->vr_corpse_head = qstr::empty;
	G->vr_corpse_gib1 = qstr::progs_gib1_mdl;
	G->vr_corpse_gib2 = qstr::progs_gib2_mdl;
	G->vr_corpse_gib3 = qstr::progs_gib3_mdl;
	if (E (e)->vr_ad_mon != 0.0f)
	{
		// AD support: AD's monsters' heads and gibs (vr_ad_monsters.qc)
		return qc::VR_AD_CorpseParts (e);
	}
	if (E (e)->th_die == game::Fn (fnum::army_die))
	{
		G->vr_corpse_head = qstr::progs_h_guard_mdl;
		return 1.0f;
	}
	if (E (e)->th_die == game::Fn (fnum::enf_die))
	{
		G->vr_corpse_head = qstr::progs_h_mega_mdl;
		G->vr_corpse_healthh = G->cvarh_vr_corpse_health_enforcer;
		return 1.0f;
	}
	if (E (e)->th_die == game::Fn (fnum::dog_die))
	{
		G->vr_corpse_head = qstr::progs_h_dog_mdl;
		G->vr_corpse_healthh = G->cvarh_vr_corpse_health_dog;
		G->vr_corpse_gib1 = qstr::progs_gib3_mdl;
		G->vr_corpse_gib2 = qstr::progs_gib3_mdl;
		return 1.0f;
	}
	if (E (e)->th_die == game::Fn (fnum::demon_die))
	{
		G->vr_corpse_head = qstr::progs_h_demon_mdl;
		G->vr_corpse_healthh = G->cvarh_vr_corpse_health_fiend;
		G->vr_corpse_gib2 = qstr::progs_gib1_mdl;
		G->vr_corpse_gib3 = qstr::progs_gib1_mdl;
		return 1.0f;
	}
	if (E (e)->th_die == game::Fn (fnum::ogre_die))
	{
		G->vr_corpse_head = qstr::progs_h_ogre_mdl;
		G->vr_corpse_healthh = G->cvarh_vr_corpse_health_ogre;
		G->vr_corpse_gib1 = qstr::progs_gib3_mdl;
		G->vr_corpse_gib2 = qstr::progs_gib3_mdl;
		return 1.0f;
	}
	// (Dawn of the Machine's ranged knight: the death knight's head and corpse health)
	if (E (e)->th_die == game::Fn (fnum::rknight_die))
	{
		G->vr_corpse_head = qstr::progs_h_hellkn_mdl;
		G->vr_corpse_healthh = G->cvarh_vr_corpse_health_hellknight;
		return 1.0f;
	}
	if ((E (e)->th_die == game::Fn (fnum::knight_die)) || (E (e)->th_die == game::Fn (fnum::hknight_die)))
	{
		if (E (e)->th_die == game::Fn (fnum::knight_die))
		{
			ternary = qstr::progs_h_knight_mdl.id ();
		}
		else
		{
			ternary = qstr::progs_h_hellkn_mdl.id ();
		}
		G->vr_corpse_head = qc::VR_AM_HeadOf (e, game::Str (ternary)); // (adhead: an armed AD knight's own head)
		if (E (e)->th_die == game::Fn (fnum::knight_die))
		{
			ternary_77501 = G->cvarh_vr_corpse_health_knight;
		}
		else
		{
			ternary_77501 = G->cvarh_vr_corpse_health_hellknight;
		}
		G->vr_corpse_healthh = ternary_77501;
		// a statue
		if (!((float)((int)E (e)->spawnflags & (int)2.0f) != 0.0f))
		{
			return 1.0f;
		}
		G->vr_corpse_gib1 = qc::VR_StatueFile (qstr::progs_statgib1_mdl, qstr::progs_vr_rock1_mdl);
		G->vr_corpse_gib2 = qc::VR_StatueFile (qstr::progs_statgib2_mdl, qstr::progs_vr_rock2_mdl);
		G->vr_corpse_gib3 = qc::VR_StatueFile (qstr::progs_statgib3_mdl, qstr::progs_vr_rock3_mdl);
		return 1.0f;
	}
	if (E (e)->th_die == game::Fn (fnum::shalrath_die))
	{
		G->vr_corpse_head = qstr::progs_h_shal_mdl;
		G->vr_corpse_healthh = G->cvarh_vr_corpse_health_vore;
		return 1.0f;
	}
	if (E (e)->th_die == game::Fn (fnum::sham_die))
	{
		G->vr_corpse_head = qstr::progs_h_shams_mdl;
		G->vr_corpse_healthh = G->cvarh_vr_corpse_health_shambler;
		return 1.0f;
	}
	if (E (e)->th_die == game::Fn (fnum::wiz_die))
	{
		G->vr_corpse_head = qstr::progs_h_wizard_mdl;
		G->vr_corpse_healthh = G->cvarh_vr_corpse_health_scrag;
		G->vr_corpse_gib1 = qstr::progs_gib2_mdl;
		G->vr_corpse_gib3 = qstr::progs_gib2_mdl;
		return 1.0f;
	}
	if ((E (e)->th_die == game::Fn (fnum::fish_die)) || (E (e)->th_die == game::Fn (fnum::f_death1)))
	{
		G->vr_corpse_head = qstr::empty;
		G->vr_corpse_healthh = G->cvarh_vr_corpse_health_fish;
		return 1.0f;
	}
	if (E (e)->th_die == game::Fn (fnum::gremlin_die))
	{
		G->vr_corpse_head = qstr::progs_h_grem_mdl;
		G->vr_corpse_healthh = G->cvarh_vr_corpse_health_gremlin;
		G->vr_corpse_gib2 = qstr::progs_gib1_mdl;
		G->vr_corpse_gib3 = qstr::progs_gib1_mdl;
		return 1.0f;
	}
	if (E (e)->th_die == game::Fn (fnum::scourge_die))
	{
		G->vr_corpse_head = qstr::progs_h_scourg_mdl;
		G->vr_corpse_healthh = G->cvarh_vr_corpse_health_scourge;
		return 1.0f;
	}
	if (E (e)->th_die == game::Fn (fnum::supsham_die))
	{
		// (Dawn of the Machine's super shambler: as the shambler)
		G->vr_corpse_head = qstr::progs_h_shams_mdl;
		G->vr_corpse_healthh = G->cvarh_vr_corpse_health_shambler;
		return 1.0f;
	}
	if (E (e)->th_die == game::Fn (fnum::VR_Decap_ZombieDie))
	{
		G->vr_corpse_head = qstr::progs_h_zombie_mdl;
		if (QCPP_SEQ (E (e)->classname, qstr::monster_mummy))
		{
			ternary_77502 = G->cvarh_vr_corpse_health_mummy;
		}
		else
		{
			ternary_77502 = G->cvarh_vr_corpse_health_zombie;
		}
		G->vr_corpse_healthh = ternary_77502;
		return 1.0f;
	}
	if (E (e)->vr_deathdoll)
	{
		// (a player's ragdoll body, vr_deathdoll.qc: a grunt's corpse health)
		G->vr_corpse_head = qstr::progs_h_player_mdl;
		return 1.0f;
	}
	if (E (e)->th_die == game::Fn (fnum::eel_death))
	{
		G->vr_corpse_head = qstr::progs_eelgib_mdl;
		G->vr_corpse_healthh = G->cvarh_vr_corpse_health_eel;
		G->vr_corpse_gib2 = qstr::progs_gib1_mdl;
		G->vr_corpse_gib3 = qstr::progs_gib1_mdl;
		return 1.0f;
	}
	return 0.0f;
	return 1.0f;
}

// combat.qc:776
float VR_Corpse_Health ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Corpse_Health);
	return qbi::max_ (1.0f, qbi::cvar_hget (G->vr_corpse_healthh) * qbi::cvar_hget (G->cvarh_vr_corpse_health_mult));
}

// combat.qc:783
float VR_Corpse_NoGib (float xLevel)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Corpse_NoGib);
	return float (qbi::cvar_hget (G->cvarh_vr_corpse_nogib) >= xLevel);
}

// combat.qc:790
void VR_Corpse_DieWhole (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Corpse_DieWhole);
	float t0 = qc::VR_Corpse_NoGib (2.0f);
	float t1 = t0 != 0.0f;
	if (QI (t1))
	{
		t1 = (float)((int)E (e)->flags & (int)qk::FL_MONSTER);
	}
	if (((t0 && t1) && E (e)->health < -1.0f) && qc::VR_Corpse_Parts (e))
	{
		bi::dprint (bi::sprintf (qstr::corpse_s_dies_whole_vr_corpse, E (e)->classname.bits (), E (e)->health));
		e.set (&qfields::health, -1.0f);
	}
}

// combat.qc:800
void VR_Corpse_Watch (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Corpse_Watch);
	// if(!cvar_hget(cvarh_vr_corpse_gib) || !(e.flags & FL_MONSTER) || e.vr_gib || e.movetype == MOVETYPE_BOUNCE ||
	float t0 = !qbi::cvar_hget (G->cvarh_vr_corpse_gib) || !(float)((int)E (e)->flags & (int)qk::FL_MONSTER);
	float t1 = E (e)->vr_gib;
	if ((t0 || t1 || (E (e)->movetype == qk::MOVETYPE_BOUNCE) || QCPP_SEQ (E (e)->model, G->string_null) ||
	     !qc::VR_Corpse_Parts (e)) ||
	    QCPP_SEQ (E (e)->model, G->vr_corpse_head))
	{
		return;
	}
	e.set (&qfields::vr_corpse, 1.0f);
	e.set (&qfields::vr_corpse_since, G->time);
	e.set (&qfields::vr_corpse_frame, -1.0f);
	e.set (&qfields::vr_corpse_model, E (e)->modelindex);
	e.set (&qfields::think2, game::Fn (fnum::VR_Corpse_Think2));
	e.set (&qfields::nextthink2, G->time + 0.300000012f);
}

// combat.qc:815
void VR_Corpse_Unwatch (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Corpse_Unwatch);
	if (E (e)->vr_corpse_dying != 0.0f)
	{
		e.set (&qfields::vr_corpse_dying, 0.0f);
		if (E (e)->health <= 0.0f && !E (e)->vr_gib)
		{
			e.set (&qfields::takedamage, qk::DAMAGE_NO);
			e.set (&qfields::solid, qk::SOLID_NOT);
			bi::setorigin (e, E (e)->origin);
		}
	}
	e.set (&qfields::vr_corpse, 0.0f);
	if (E (e)->think2 == game::Fn (fnum::VR_Corpse_Think2))
	{
		e.set (&qfields::think2, game::Fn (fnum::SUB_Null));
		e.set (&qfields::nextthink2, 0.0f);
	}
}

// combat.qc:839
void VR_Corpse_ArmDying (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Corpse_ArmDying);
	if (!QI (E (e)->vr_corpse_dying))
	{
		qc::VR_Corpse_Parts (e);
		e.set (&qfields::vr_corpse_dying, 1.0f);
		e.set (&qfields::vr_corpse_hp, qc::VR_Corpse_Health ());
		if (E (e)->health >= 0.0f)
		{
			// dead meat (as VR_Corpse_Arm)
			e.set (&qfields::health, -1.0f);
		}
		// not DAMAGE_AIM: no autoaim at it
		e.set (&qfields::takedamage, qk::DAMAGE_YES);
		game::dprint (qstr::corpse, E (e)->classname, qstr::dying, E (e)->vr_corpse_hp, qstr::to_gib_nl);
	}
	e.set (&qfields::solid, qk::SOLID_NOT_BUT_TOUCHABLE);
	bi::setorigin (e, E (e)->origin);
}

// combat.qc:859
void VR_Corpse_Think2 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Corpse_Think2);
	if ((self->vr_corpse != 1.0f || !qbi::cvar_hget (G->cvarh_vr_corpse_gib) || self->vr_gib || (self->health > 0.0f) ||
	     (self->movetype == qk::MOVETYPE_BOUNCE) || (self->modelindex != self->vr_corpse_model)) ||
	    G->time > (self->vr_corpse_since + 15.0f))
	{
		qc::VR_Corpse_Unwatch (self);
		return;
	}
	if (self->solid == qk::SOLID_NOT && qbi::cvar_hget (G->cvarh_vr_corpse_dying))
	{
		qc::VR_Corpse_ArmDying (self);
	}
	float still = self->frame == self->vr_corpse_frame;
	self.set (&qfields::vr_corpse_frame, self->frame);
	float resting = ((float)((int)self->flags & (int)qk::FL_ONGROUND) ||
	                 qveq (self->velocity, glm::vec3 (0.0f, 0.0f, 0.0f))) ||
	                G->time > (self->vr_corpse_since + 3.0f);
	if ((((self->solid == qk::SOLID_NOT) || self->vr_corpse_dying) && still) && resting)
	{
		qc::VR_Corpse_Arm (self);
		return;
	}
	self.set (&qfields::nextthink2, G->time + 0.100000001f);
}

// combat.qc:888
float VR_Corpse_Clear (Ent e, glm::vec3 xFrom, glm::vec3 xDir, float xMax)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Corpse_Clear);
	float ternary;
	bi::traceline (xFrom, xFrom + (xDir * xMax), 1.0f, e);
	if (G->trace_fraction < 1.0f)
	{
		ternary = (xMax * G->trace_fraction) - 1.0f;
		return ternary;
	}
	ternary = xMax;
	return ternary;
}

// combat.qc:895
void VR_Corpse_Arm (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Corpse_Arm);
	// the damage it took dying counts
	float dyingHp = E (e)->vr_corpse_dying != 0.0f ? E (e)->vr_corpse_hp : -1.0f;
	// (before VR_Corpse_Unwatch: it is a corpse now, not undone)
	e.set (&qfields::vr_corpse_dying, 0.0f);
	qc::VR_Corpse_Unwatch (e);
	glm::vec3 lo = E (e)->mins;
	glm::vec3 hi = E (e)->maxs;
	float height = qbi::max_ (12.0f, hi.z - lo.z);
	float r = qbi::max_ (12.0f, qbi::min_ (qbi::max_ (hi.x, height * 0.400000006f), hi.x + 16.0f));
	lo.x = 0.0f - r;
	lo.y = 0.0f - r;
	hi.x = r;
	hi.y = r;
	if ((float)((int)E (e)->flags & (int)qk::FL_SWIM) != 0.0f)
	{
		float half = qbi::min_ (16.0f, qbi::max_ (8.0f, height * 0.25f));
		lo.z = 0.0f - half;
		hi.z = half;
	}
	else
	{
		hi.z = lo.z + qbi::min_ (24.0f, qbi::max_ (12.0f, height * 0.300000012f));
	}
	glm::vec3 mid = E (e)->origin;
	mid.z = mid.z + ((lo.z + hi.z) * 0.5f);
	float t90 = qc::VR_Corpse_Clear (e, mid, glm::vec3 (1.0f, 0.0f, 0.0f), r);
	hi.x = qbi::max_ (E (e)->maxs.x, t90);
	float t7 = 0.0f - qc::VR_Corpse_Clear (e, mid, glm::vec3 (-1.0f, 0.0f, 0.0f), r);
	lo.x = qbi::min_ (E (e)->mins.x, t7);
	float t91 = qc::VR_Corpse_Clear (e, mid, glm::vec3 (0.0f, 1.0f, 0.0f), r);
	hi.y = qbi::max_ (E (e)->maxs.y, t91);
	t7 = 0.0f - qc::VR_Corpse_Clear (e, mid, glm::vec3 (0.0f, -1.0f, 0.0f), r);
	lo.y = qbi::min_ (E (e)->mins.y, t7);
	qc::VR_Corpse_Parts (e);
	e.set (&qfields::vr_corpse, 2.0f);
	e.set (&qfields::vr_corpse_hp, qc::VR_Corpse_Health ());
	if (dyingHp >= 0.0f)
	{
		e.set (&qfields::vr_corpse_hp, qbi::min_ (E (e)->vr_corpse_hp, dyingHp));
	}
	if (E (e)->health >= 0.0f)
	{
		// dead meat: a rocket's direct hit looks for some health (T_MissileTouch)
		e.set (&qfields::health, -1.0f);
	}
	e.set (&qfields::solid, qk::SOLID_NOT_BUT_TOUCHABLE);
	// not DAMAGE_AIM: no autoaim at it
	e.set (&qfields::takedamage, qk::DAMAGE_YES);
	bi::setsize (e, lo, hi);
	if (E (e)->think == game::Fn (fnum::eel_death16))
	{
		e.set (&qfields::think, game::Fn (fnum::SUB_Null));
		e.set (&qfields::nextthink, 0.0f);
	}
	game::dprint (qstr::corpse,
	              E (e)->classname,
	              qstr::lies_still,
	              E (e)->vr_corpse_hp,
	              qstr::to_gib_box,
	              lo,
	              qstr::space,
	              hi,
	              qstr::nl);
}

// combat.qc:960
float VR_Corpse_PositionalFactor (Ent targ)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Corpse_PositionalFactor);
	if (qbi::cvar_hget (G->cvarh_vr_positional_damage) == 0.0f)
	{
		return 1.0f;
	}
	float head = qbi::cvar_hget (G->cvarh_vr_headshot_mult);
	float limb = qbi::cvar_hget (G->cvarh_vr_limbshot_mult);
	float leg = qbi::cvar_hget (G->cvarh_vr_legshot_mult);
	float f = 1.0f;
	if (qc::VR_Hit_Pellets () > 0.0f)
	{
		float t90 = qc::VR_Hit_Pellets ();
		float body = ((t90 - G->hit_pelparts.x) - G->hit_pelparts.y) - G->hit_pelparts.z;
		float t0 = (body + (G->hit_pelparts.x * head)) + (G->hit_pelparts.y * limb);
		t0 = t0 + (G->hit_pelparts.z * leg);
		f = t0 / qc::VR_Hit_Pellets ();
	}
	else
	{
		if (qc::VR_Hit_On (targ) != 0.0f)
		{
			// if(hit_zone == VR_REGION_HEAD)
			switch (qcpp_case (G->hit_zone))
			{
				case 1:
					f = head;
					// else if(hit_zone == VR_REGION_ARM)
					break;
				case 2:
					f = limb;
					// else if(hit_zone == VR_REGION_LEG)
					break;
				case 3:
					f = leg;
					break;
			}
		}
	}
	return qbi::max_ (0.100000001f, f);
}

// combat.qc:1033
float VR_Hit_Class (Ent inflictor, Ent attacker)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Hit_Class);
	if (inflictor == G->world)
	{
		return qk::QVR_HITCLASS_SLAM;
	}
	float c = qc::VR_Corpse_DamageKind (inflictor, attacker);
	if ((c == qk::QVR_CDMG_SHOTS) || (c == qk::QVR_CDMG_NAILS))
	{
		return qk::QVR_HITCLASS_PIERCE;
	}
	if (c == qk::QVR_CDMG_EXPLOSIONS)
	{
		return qk::QVR_HITCLASS_BLAST;
	}
	if (c == qk::QVR_CDMG_LIGHTNING)
	{
		return qk::QVR_HITCLASS_SHOCK;
	}
	if ((c == qk::QVR_CDMG_BLADES) || (c == qk::QVR_CDMG_CHAINSAW))
	{
		return qk::QVR_HITCLASS_BLADE;
	}
	if (c == qk::QVR_CDMG_FIRE)
	{
		return qk::QVR_HITCLASS_BURN;
	}
	if ((c == qk::QVR_CDMG_BLUNT) || (c == qk::QVR_CDMG_FISTS) || (c == qk::QVR_CDMG_PROPS) || (c == qk::QVR_CDMG_BASH))
	{
		return qk::QVR_HITCLASS_BLUNT;
	}
	// return QVR_HITCLASS_NONE;
	return 0.0f;
}

// combat.qc:1055
float VR_Hit_Bleeds (Ent inflictor, Ent attacker)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Hit_Bleeds);
	// (sysdmg: and not a bloodless inflictor's: the laser's sear, a flame)
	return (inflictor != G->world) && !qc::VR_Hit_Bloodless () &&
	       (qc::VR_Hit_Class (inflictor, attacker) != qk::QVR_HITCLASS_BURN) &&
	       !(VR_Hit_InflictorFlags (inflictor) & dmgf::bloodless);
}

// combat.qc:1065
float VR_Hit_TargetBleeds (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Hit_TargetBleeds);
	// if(!(e.flags & (FL_MONSTER | FL_CLIENT)) || e.vr_gib || e.model == string_null || VR_Dummy_Clean(e))
	float t1 = E (e)->vr_gib;
	if (((!(float)((int)E (e)->flags & (int)40.0f)) || t1 || QCPP_SEQ (E (e)->model, G->string_null)) ||
	    qc::VR_Dummy_Clean (e))
	{
		return 0.0f;
	}
	return qc::VR_Hit_Statue (e) == 0.0f;
}

// sysaudit2: a statue: Rogue's stone knights (a knight's or a death knight's death, spawnflags 2). The one rule: it
// bleeds for no hit (VR_Hit_TargetBleeds) and is stone to every hit's effects (VR_MaterialOf).
float VR_Hit_Statue (Ent e)
{
	QCPP_VM ();
	return ((E (e)->th_die == game::Fn (fnum::knight_die) || E (e)->th_die == game::Fn (fnum::hknight_die)) &&
	        ((int)E (e)->spawnflags & 2) != 0)
	           ? 1.0f
	           : 0.0f;
}

// combat.qc:1078
float VR_Hit_ShotKind (Ent inflictor, Ent attacker, float xElse)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Hit_ShotKind);
	if ((G->hit_kind == qk::QVR_HITKIND_SHOT) && (qc::VR_Hit_Class (inflictor, attacker) == qk::QVR_HITCLASS_PIERCE))
	{
		// return hit_proj ? VR_HIT_NAIL : VR_HIT_BULLET;
		if (G->hit_proj != 0.0f)
		{
			return 1.0f;
		}
		return 0.0f;
	}
	return xElse;
}

// combat.qc:1089
float VR_Hit_BlowKind (Ent inflictor, Ent attacker, float xElse)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Hit_BlowKind);
	float c = qc::VR_Hit_Class (inflictor, attacker);
	if (c == qk::QVR_HITCLASS_BLADE)
	{
		// return VR_HIT_BLADE;
		return 6.0f;
	}
	if (c == qk::QVR_HITCLASS_BLUNT)
	{
		// return VR_HIT_BASH;
		return 9.0f;
	}
	return xElse;
}

// sysdmg (systems audit A Damage 4/5): an inflictor's own flags (dmgf::, vr_dmgflags.h). Its .vr_dmgflags, set where it
// is made (a burn, AD's flame in a hand); else, for what was made without it (a save from before, AD's and id's code),
// the same flags by its classname or model. The world's hit (a fall, drowning, lava, slime) is the environment's: no
// blood, no flinch.
int VR_Hit_InflictorFlags (Ent inflictor)
{
	QCPP_VM ();
	if (inflictor == G->world)
	{
		return dmgf::env | dmgf::bloodless | dmgf::noImpulse;
	}
	const int own = (int)E (inflictor)->vr_dmgflags;
	if (own != 0)
	{
		return own;
	}
	if (QCPP_SEQ (E (inflictor)->classname, qstr::vr_burn))
	{
		return dmgf::fire | dmgf::dot | dmgf::noImpulse | dmgf::bloodless; // a burn's ticks (vr_burning.cpp)
	}
	if (QCPP_SEQ (E (inflictor)->classname, qstr::vr_adflame) || QCPP_SEQ (E (inflictor)->classname, qstr::proj_flame))
	{
		return dmgf::fire | dmgf::noImpulse | dmgf::bloodless; // AD's flame: a player's, a pyro's
	}
	if (QCPP_SEQ (E (inflictor)->model, qstr::progs_laser_mdl))
	{
		return dmgf::fire | dmgf::bloodless; // the enforcer's laser sears (a burn wound, no blood spray)
	}
	if (QCPP_SEQ (E (inflictor)->model, qstr::progs_lavaball_mdl) || QCPP_SEQ (E (inflictor)->classname, qstr::lava_spike))
	{
		return dmgf::fire; // a lava ball, a lava nail: a burn wound (a nail still bleeds)
	}
	return 0;
}

// sysdmg: all of a hit's flags: the inflictor's, its class's (VR_Hit_Class), its kind's (a stuck blade's bleeding)
int VR_Hit_Flags (Ent inflictor, Ent attacker)
{
	QCPP_VM ();
	int f = VR_Hit_InflictorFlags (inflictor);
	const float c = VR_Hit_Class (inflictor, attacker);
	if (c == dmgf::classBlunt)
	{
		f |= dmgf::blunt;
	}
	else if (c == dmgf::classBlade)
	{
		f |= dmgf::blade;
	}
	else if (c == dmgf::classPierce)
	{
		f |= dmgf::pierce;
	}
	else if (c == dmgf::classBlast)
	{
		f |= dmgf::blast;
	}
	else if (c == dmgf::classBurn)
	{
		f |= dmgf::fire;
	}
	else if (c == dmgf::classShock)
	{
		f |= dmgf::shock;
	}
	if (VR_Hit_Discharge (inflictor, attacker) != 0.0f)
	{
		f |= dmgf::shock;
	}
	if (VR_Hit_Bloodless () != 0.0f)
	{
		f |= dmgf::bloodless;
	}
	if (G->hit_kind == dmgf::kindBleed)
	{
		f |= dmgf::dot | dmgf::noImpulse;
	}
	return f;
}

// sysdmg: a hit that moves nothing: no flinch, no knockdown, no knocked-out gun (the world's, a burn's tick, a stuck
// blade's bleeding)
bool VR_Hit_NoImpulse (Ent inflictor)
{
	QCPP_VM ();
	return inflictor == G->world || G->hit_kind == dmgf::kindBleed ||
	       (VR_Hit_InflictorFlags (inflictor) & dmgf::noImpulse) != 0;
}

// sysdmg (A Armed 11): a body blow: a monster's own blow on what it struck (a claw, a punch, a butt, a bite, a blade),
// not its shots, its fire or the shambler's bolt from afar; it loosens a grip as a fist does, whoever struck it
bool VR_Hit_BodyBlow (Ent targ, Ent inflictor, Ent attacker)
{
	QCPP_VM ();
	if (inflictor != attacker || attacker == G->world || !((int)E (attacker)->flags & (int)qk::FL_MONSTER))
	{
		return false;
	}
	if (G->hit_kind == dmgf::kindShot || G->hit_kind == dmgf::kindSplash || G->hit_kind == dmgf::kindBleed ||
	    VR_Hit_Hitscan () != 0.0f)
	{
		return false;
	}
	if ((VR_Hit_Flags (inflictor, attacker) & (dmgf::fire | dmgf::shock | dmgf::dot | dmgf::blast | dmgf::pierce)) != 0)
	{
		return false;
	}
	return !(VR_IsShambler (inflictor) != 0.0f && qbi::vlen (E (inflictor)->origin - E (targ)->origin) > 120.0f);
}

namespace
{
constexpr float instigatorCredit = 10.0f; // VR_FLING_CREDIT: how long what you set off counts as yours
constexpr int instigatorHops = 4; // (a barrel's blast, a crate's fire, a grunt: a chain this long at most)
constexpr int livingFlags = (int)qk::FL_CLIENT | (int)qk::FL_MONSTER;
qvr::mem::ServerCounter teethBluntHits {}; // VR_Teeth_BluntHit's hits on a face (VR_Teeth_BluntHits: the systems test reads it)
} // namespace

// sysdmg (A Damage 11): who set this off: a thing (a barrel, a crate, a prop) hit or flung lately counts for whoever hit
// or flung it (.vr_impulse_by, the fling credit's), through a chain; a player or a monster acts for itself
Ent VR_Instigator (Ent e)
{
	QCPP_VM ();
	for (int i = 0; i < instigatorHops && e && !((int)E (e)->flags & livingFlags); ++i)
	{
		const Ent by = E (e)->vr_impulse_by;
		if (!by || by == e || G->time >= E (e)->vr_impulse_t + instigatorCredit)
		{
			break;
		}
		e = by;
	}
	return e;
}

// sysdmg: a thing `by` hurt counts for `by`'s instigator a while (a living one only)
void VR_Instigator_Note (Ent e, Ent by)
{
	QCPP_VM ();
	if (!e || ((int)E (e)->flags & livingFlags))
	{
		return;
	}
	by = VR_Instigator (by);
	if (!by || by == e || !((int)E (by)->flags & livingFlags))
	{
		return;
	}
	e.set (&qfields::vr_impulse_by, by);
	e.set (&qfields::vr_impulse_t, G->time);
}

// sysdmg (A top 2 / A Damage 2): the VR damage hooks after another ruleset's damage took `take` off a monster (AD's
// ad_T_Damage, Copper's cu_T_DamageApply), as T_DamageDeal runs them for ours: bullet time, the damage number, gore,
// small gibs, wounds, the flinch; the knockdown when asked. Returns TRUE when it knocked it down.
float VR_PostHit (Ent targ, Ent inflictor, Ent attacker, float take, float isVRMelee, bool knockdowns)
{
	QCPP_VM ();
	if (take <= 0.0f || !((int)E (targ)->flags & (int)qk::FL_MONSTER))
	{
		return 0.0f;
	}
	qc::VR_BulletTime_Earn (targ, attacker, take, E (targ)->health + take); // (the health it had: taken already)
	qc::VR_DamageNumber (targ, inflictor, attacker, take, 0.0f, isVRMelee);
	qc::VR_Gore_Hit (targ, inflictor, attacker, take);
	qc::VR_SmallGib_Hit (targ, inflictor, attacker, take);
	qc::VR_Wound_Hit (targ, inflictor, attacker, take);
	qc::VR_HitReact_Hit (targ, inflictor, attacker, take);
	return (knockdowns && E (targ)->health > 0.0f && qc::VR_KdTrig_Hit (targ, inflictor, attacker, take) != 0.0f)
	           ? 1.0f
	           : 0.0f;
}

// sysdmg (A Damage 12): one way to kill outright, past T_Damage (a beheading, a neck snap, the room cull): the kill
// T_DamageDeal's tail makes (the highlight's kill, Killed, its credit), its health at -1 at most
void T_Kill (Ent targ, Ent inflictor, Ent attacker, float isVRMelee)
{
	QCPP_VM ();
	if (E (targ)->health > -1.0f)
	{
		targ.set (&qfields::health, -1.0f);
	}
	const float hlScore = qc::VR_Highlight_Kill (targ, inflictor, attacker, isVRMelee);
	const game::Str hlWhat = G->vr_hl_what;
	qc::Killed (targ, attacker);
	qc::VR_Highlight_Killed (targ, hlScore, hlWhat);
}

// sysdmg (A Damage 13): a blunt hit on a humanoid's face from anything but your own hand's blow (VR_Teeth_Blow has
// those): a thrown prop, a grunt's rifle butt, a club: teeth out (vr_teeth_blunt), a choke when it is hard enough
void VR_Teeth_BluntHit (Ent targ, Ent inflictor, Ent attacker, float take)
{
	QCPP_VM ();
	if (take <= 0.0f || !qbi::cvar_hget (G->cvarh_vr_teeth) || !qbi::cvar_hget (G->cvarh_vr_teeth_blunt) ||
	    E (targ)->health <= 0.0f || !((int)E (targ)->flags & (int)qk::FL_MONSTER) || inflictor == G->world)
	{
		return;
	}
	if (G->hit_kind == dmgf::kindMelee && ((int)E (attacker)->flags & (int)qk::FL_CLIENT))
	{
		return; // (your hand's blow: VR_Teeth_Blow, by the blow's own contact)
	}
	if (!(VR_Hit_Flags (inflictor, attacker) & dmgf::blunt) || qc::VR_Teeth_Humanoid (targ) == 0.0f)
	{
		return;
	}
	glm::vec3 dir = G->hit_dir;
	if (qbi::vlen (dir) <= 0.0f)
	{
		dir = qbi::vlen (E (inflictor)->velocity) > 0.0f ? E (inflictor)->velocity : E (targ)->origin - E (inflictor)->origin;
	}
	if (qbi::vlen (dir) <= 0.0f)
	{
		return;
	}
	dir = qbi::normalize (dir);
	const glm::vec3 at = qbi::vlen (G->hit_pos) > 0.0f ? G->hit_pos : E (inflictor)->origin;
	if (qc::VR_Teeth_OnFace (targ, at, dir) == 0.0f)
	{
		return;
	}
	const float hard = qc::VR_Decap_BluntHardness (qbi::vlen (E (inflictor)->velocity), take);
	qc::VR_Teeth_Hard (targ, dir, hard);
	teethBluntHits.record ();
	if (qc::VR_GoreSnd_Mouthed (targ) != 0.0f &&
	    (hard >= qbi::max_ (0.5f, qbi::cvar_hget (G->cvarh_vr_teeth_hardness)) || take >= E (targ)->health))
	{
		qc::VR_GoreSnd_Choke (targ, G->vr_teeth_mouth, qbi::min_ (1.0f, 0.6f + 0.4f * hard));
	}
}
int VR_Teeth_BluntHits ()
{
	return teethBluntHits.value ();
}

// combat.qc:1116
float VR_Corpse_Damage (Ent targ, Ent inflictor, Ent attacker, float damage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Corpse_Damage);
	float kind, kindMult, overkill, blast, gibs, hitMin, t0, t1;
	int kindName, ternary, ternary_77511;
	t0 = qbi::cvar_hget (G->cvarh_vr_corpse_gib);
	if (!QI (t0))
	{
		targ.set (&qfields::vr_corpse, 0.0f);
		targ.set (&qfields::vr_corpse_dying, 0.0f);
		targ.set (&qfields::takedamage, qk::DAMAGE_NO);
		targ.set (&qfields::solid, qk::SOLID_NOT);
		bi::setorigin (targ, E (targ)->origin);
		return 0.0f;
	}
	if (damage <= 0.0f)
	{
		return 0.0f;
	}
	if (E (attacker)->super_damage_finished > G->time)
	{
		damage = damage * 4.0f;
	}
	F (OFS_RETURN) = qbi::ceil (damage);
	qc::VR_Wound_Hit (targ, inflictor, attacker, F (OFS_RETURN));
	damage = damage / qc::VR_Corpse_PositionalFactor (targ);
	// (no cut or pop under a corpse's unbroken plate: vr_agarmor.qc)
	qc::VR_AgArmor_Guard (targ);
	if (E (targ)->vr_ar_type > 0.0f)
	{
		damage = qc::VR_AgArmor_Damage (targ, inflictor, attacker, damage, 0.0f);
		if (damage <= 0.0f)
		{
			return 1.0f;
		}
	}
	t1 = G->vr_decap_time == G->time;
	t0 = (G->vr_decap_ent == targ) && t1;
	if (QI (t0))
	{
		t1 = G->vr_decap_limb >= 0.0f || !E (targ)->vr_headless;
	}
	if (t0 && t1)
	{
		G->vr_decap_ent = G->world;
		if (G->vr_decap_limb >= 0.0f)
		{
			t0 = qc::VR_Decap_Roll (targ);
			if (t0 != 0.0f)
			{
				F (OFS_RETURN) = qc::VR_Limb_Cut (targ, G->vr_decap_by, G->vr_decap_vel, G->vr_decap_how, G->vr_decap_limb, 0.0f);
			}
			if (!(t0 && F (OFS_RETURN)))
				goto s90050;
			return 1.0f;
		}
		t0 = qc::VR_Decap_Roll (targ);
		if (t0 != 0.0f)
		{
			F (OFS_RETURN) = qc::VR_Decap_Cut (targ, G->vr_decap_by, G->vr_decap_vel, G->vr_decap_how);
		}
		if (t0 && F (OFS_RETURN))
		{
			return 1.0f;
		}
	}
s90050:
	if (G->hit_kind == qk::QVR_HITKIND_SPLASH || gibblast::direct (targ))
	{
		qc::VR_Limb_BlastPops (targ, 0.0f);
	}
	// (the chainsaw always; Quad always)
	qc::VR_SmallGib_Hit (targ, inflictor, attacker, damage);
	kind = qc::VR_Corpse_DamageKind (inflictor, attacker);
	kindMult = qc::VR_Corpse_DamageKindMult (kind);
	damage = damage * kindMult;
	kindName = qc::VR_Corpse_DamageKindName (kind).id ();
	damage = qc::VR_Limb_CorpseWear (targ, inflictor, attacker, damage, kind);
	if (damage <= 0.0f)
	{
		return 1.0f;
	}
	if (G->vr_corpse_bodyscale > 0.0f)
	{
		damage = damage * G->vr_corpse_bodyscale;
	}
	t0 = qc::VR_Corpse_NoGib (1.0f) != 0.0f;
	if (QI (t0))
	{
		bi::dprint (bi::sprintf (qstr::corpse_s_hit_by_s_s,
		                         E (targ)->classname.bits (),
		                         E (inflictor)->classname.bits (),
		                         kindName,
		                         kindMult,
		                         damage));
		return 1.0f;
	}
	targ.set (&qfields::vr_corpse_hp, E (targ)->vr_corpse_hp - damage);
	overkill = qbi::cvar_hget (G->cvarh_vr_corpse_gib_overkill);
	blast = (kind == qk::QVR_CDMG_EXPLOSIONS) || (G->hit_kind == qk::QVR_HITKIND_SPLASH);
	gibs = E (targ)->vr_corpse_hp <= 0.0f;
	t1 = !blast;
	if ((overkill > 0.0f) && t1)
	{
		hitMin = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_corpse_gib_hit_min));
		gibs = damage >= overkill || (gibs && (damage >= hitMin));
	}
	G->vr_corpse_last_hit = damage;
	G->vr_corpse_last_gibbed = gibs;
	if (QI (QCPP_SNE (E (inflictor)->classname, qstr::empty)))
	{
		ternary = E (inflictor)->classname.id ();
	}
	else
	{
		ternary = E (inflictor)->model.id ();
	}
	t1 = qbi::max_ (0.0f, E (targ)->vr_corpse_hp);
	if ((E (targ)->vr_corpse_hp <= 0.0f) && (!gibs))
	{
		ternary_77511 = qstr::worn_out_but_too_small_a.id ();
	}
	else
	{
		ternary_77511 = qstr::empty.id ();
	}
	bi::dprint (
	    bi::sprintf (qstr::corpse_s_hit_by_s_s_2, E (targ)->classname.bits (), ternary, kindName, kindMult, damage, t1, ternary_77511));
	if (gibs != 0.0f)
	{
		qc::VR_Corpse_Gib (targ, inflictor, attacker, damage);
	}
	return 1.0f;
}

// combat.qc:1234
void VR_Corpse_Gib (Ent c, Ent inflictor, Ent attacker, float damage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Corpse_Gib);
	qc::VR_Highlight_CorpseGib (c, inflictor, attacker);
	qc::VR_Corpse_Parts (c);
	glm::vec3 dir = glm::vec3 (0.0f, 0.0f, 0.0f);
	if ((inflictor != G->world) && (inflictor != c))
	{
		dir = qbi::normalize (
		    ((E (c)->absmin + E (c)->absmax) * 0.5f) - ((E (inflictor)->absmin + E (inflictor)->absmax) * 0.5f));
	}
	game::dprint (qstr::corpse, E (c)->classname, qstr::gibbed_kills, G->killed_monsters);
	bi::dprint (bi::sprintf (qstr::gib_speed_x_2f_nl, G->vr_gib_speed > 0.0f ? G->vr_gib_speed : 1.0f));
	const SelfScope selfScope (c);
	G->vr_sgib_corpsegib = 1.0f;
	game::self ().set (&qfields::vr_corpse, 0.0f);
	// (a mapper's corpse no more: vr_mg_corpses.qc)
	game::self ().set (&qfields::vr_corpse_placed, 0.0f);
	// (gibbed dying: its death code stops, ThrowHead's think instead)
	game::self ().set (&qfields::vr_corpse_dying, 0.0f);
	game::self ().set (&qfields::vr_corpse_hp, 0.0f);
	game::self ().set (&qfields::takedamage, qk::DAMAGE_NO);
	// the gibs fly away from it (VelocityForDamage)
	G->damage_inflictor = inflictor;
	G->damage_attacker = attacker;
	// a hard blow throws them further
	float dm = damage >= 60.0f ? -100.0f : -40.0f;
	qc::VR_BloodMist ((E (G->self)->absmin + E (G->self)->absmax) * 0.5f, dir, 1.5f);
	qc::sound (G->self, qk::CHAN_VOICE, qstr::player_udeath_wav, 1.0f, qk::ATTN_NORM);
	qc::ThrowGib (game::self (), G->vr_corpse_gib1, dm);
	qc::ThrowGib (game::self (), G->vr_corpse_gib2, dm);
	qc::ThrowGib (game::self (), G->vr_corpse_gib3, dm);
	// (beheaded: its head is gone already, vr_decap.qc)
	if (QCPP_SNE (G->vr_corpse_head, qstr::empty) && !E (G->self)->vr_headless)
	{
		qc::ThrowHead (game::self (), G->vr_corpse_head, dm);
		if (E (G->self)->vr_gib != 0.0f)
		{
			// grabbable (VR_MakeGibGrabbable)
			game::self ().set (&qfields::solid, qk::SOLID_NOT_BUT_TOUCHABLE);
		}
		// (ThrowHead's, with a head)
	}
	else
	{
		qc::VR_SmallGib_Gibbed (game::self (), dm);
		if (E (G->self)->vr_ar_type > 0.0f)
		{
			// (and its armour's plates left: vr_agarmor.qc)
			qc::VR_AgArmor_Shed (game::self (), G->self, dm);
		}
		// (and its own limbs: vr_gib_limbs, vr_limbs.qc)
		qc::VR_Limb_GibAll (game::self (), dm);
		game::self ().set (&qfields::solid, qk::SOLID_NOT);
		game::self ().set (&qfields::model, G->string_null);
		game::self ().set (&qfields::modelindex, 0.0f);
		bi::setorigin (G->self, E (G->self)->origin);
		game::self ().set (&qfields::think, game::Fn (fnum::SUB_Remove));
		game::self ().set (&qfields::nextthink, G->time + 0.100000001f);
	}
	G->vr_sgib_corpsegib = 0.0f;
}

// combat.qc:1314
void VR_Corpse_Struck (float xHand, Ent c, glm::vec3 at, glm::vec3 dir, float speed, float xBlunt)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Corpse_Struck);
	if (((c == G->world) || !E (c)->takedamage) || G->time < (E (c)->vr_corpse_struck + 0.349999994f))
	{
		return;
	}
	float t0 = qc::VR_Ragdoll_HandSpares (c, G->self, xHand);
	if (!(t0 != 0.0f))
	{
		F (OFS_RETURN) = qc::VR_Throw_SparedBlows (c, G->self);
	}
	if ((t0 || F (OFS_RETURN)) || !qc::VR_Throw_HandMayStrike (G->self, xHand))
	{
		return;
	}
	c.set (&qfields::vr_corpse_struck, G->time);
	if (!xBlunt && qc::VR_Decap_CorpseBlow (c, xHand, at))
	{
		bi::haptic (xHand, 0.0f, 0.150000006f, 60.0f, 0.899999976f);
		return;
	}
	float dmg = qc::VR_Gib_StrikeDamage (speed);
	if (!(((E (G->self)->weapon * (xHand != qk::cVR_OffHand)) + (E (G->self)->weapon2 * (xHand == qk::cVR_OffHand))) == 0.0f))
	{
		dmg = dmg * 1.5f;
	}
	float t90 = qc::VR_Melee_Thing (G->self, xHand);
	float t91 = qc::VR_Corpse_BlowDamage (game::self (), xHand, speed, t90);
	G->vr_corpse_bodyscale = t91 / qbi::max_ (0.00999999978f, dmg);
	// VR: a punch to its ragdoll's face knocks teeth out (vr_teeth.qc)
	qc::VR_Teeth_CorpseBlow (game::self (), c, xHand, at, dir, speed, dmg);
	float t9 = (qk::CHAN_HAND * (xHand != qk::cVR_OffHand)) + (qk::CHAN_HAND2 * (xHand == qk::cVR_OffHand));
	int ternary = (((E (G->self)->weapon * (xHand != qk::cVR_OffHand)) +
	                (E (G->self)->weapon2 * (xHand == qk::cVR_OffHand))) == 0.0f) != 0.0f
	                  ? qstr::fisthit_wav.id ()
	                  : qstr::player_axhit2_wav.id ();
	qc::VR_SoundVaried (G->self, t9, Str (ternary), 0.800000012f, qk::ATTN_NORM);
	qc::VR_Blunt_HitLayer (G->self,
	                       (qk::CHAN_HAND * (xHand != qk::cVR_OffHand)) + (qk::CHAN_HAND2 * (xHand == qk::cVR_OffHand)),
	                       c);
	bi::haptic (xHand, 0.0f, 0.100000001f, 60.0f, 0.699999988f);
	qc::SpawnBlood (at, dir * 40.0f, dmg);
	qc::VR_Hit_Begin (qk::QVR_HITKIND_MELEE, xHand, at, dir);
	qc::VR_Hit_SetZone (c, -1.0f, at);
	// a blunt blow: its corpse damage kind (VR_Corpse_DamageKind), its round dent (VR_Wound_Hit)
	G->vr_melee_blunt = xBlunt;
	qc::T_Damage (c, G->self, G->self, dmg);
	G->vr_melee_blunt = 0.0f;
	G->vr_corpse_bodyscale = 0.0f;
	qc::VR_Hit_End ();
	int t92 = qc::VR_Carry_Held (G->self, xHand).ofs ();
	qc::VR_Burn_FromThing (c, Ent (t92), G->self, at, dir);
	qc::VR_HotBlade_Struck (G->self, xHand, c, 0.0f, at, dir);
}

// combat.qc:1371
void VR_Corpse_StrikeFrame (float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Corpse_StrikeFrame);
	if ((!qbi::cvar_hget (G->cvarh_vr_corpse_gib) || !E (G->self)->ishuman) || E (G->self)->health <= 0.0f)
	{
		return;
	}
	glm::vec3 vel = (E (G->self)->handvel * float (xHand != qk::cVR_OffHand)) +
	                (E (G->self)->offhandvel * float (xHand == qk::cVR_OffHand));
	float speed = qbi::vlen (vel);
	float thing = qc::VR_Melee_Thing (G->self, xHand);
	float bodyHit = qc::VR_Melee_BodyCarries (game::self (), xHand, thing) != 0.0f
	                    ? qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_melee_body_speed))
	                    : 0.0f;
	glm::vec3 v3 = E (G->self)->velocity;
	glm::vec3 bodyV = v3 * (1.0f / qc::VRMetersToUnits ());
	float least = qbi::max_ (0.100000001f, qbi::cvar_hget (G->cvarh_vr_melee_speed));
	if ((speed + (qbi::vlen (bodyV) * bodyHit)) < least)
	{
		return;
	}
	if (thing == qk::VR_MTHING_NONE)
	{
		return;
	}
	glm::vec3 dir = qbi::normalize (vel + (bodyV * bodyHit));
	glm::vec3 hand = (E (G->self)->handpos * float (xHand != qk::cVR_OffHand)) +
	                 (E (G->self)->offhandpos * float (xHand == qk::cVR_OffHand));
	int c = G->world.ofs ();
	glm::vec3 at = hand;
	float blunt = 0.0f;
	// VR: the corpse's model (precise hits)
	bi::traceline (hand - (dir * 6.0f), hand + (dir * 8.0f), (float)((int)MOVE_HITGIBS | (int)qk::MOVE_HITMODEL_MELEE), G->self);
	if ((E (G->trace_ent)->vr_corpse == 2.0f) || E (G->trace_ent)->vr_corpse_dying)
	{
		c = G->trace_ent.ofs ();
		at = G->trace_endpos;
	}
	else
	{
		c = qc::VR_Corpse_StrikeLine (G->self, xHand, dir).ofs ();
		at = G->vr_cstrike_at;
		blunt = G->vr_cstrike_blunt;
	}
	float dealt = speed;
	if (bodyHit > 0.0f)
	{
		glm::vec3 to = qbi::normalize (at - E (G->self)->origin);
		float toward = qbi::max_ (0.0f, qdot (bodyV, to));
		dealt = qbi::vlen (vel + ((to * toward) * qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_melee_body_damage))));
		speed = qbi::vlen (vel + ((to * toward) * bodyHit));
		if (speed < least)
		{
			return;
		}
		// (it may stay in: vr_embedhold.qc)
	}
	qc::VR_Embed_Blow (game::self (), xHand, Ent (QI (qc::VR_Blow (game::self (), xHand).bits ())), Ent (c), at, dir, speed, -1.0f);
	qc::VR_Corpse_Struck (xHand, Ent (c), at, dir, dealt, blunt);
	qc::VR_Embed_BlowsDone (xHand);
}

// combat.qc:1440
float getVRMeleeBloodlust ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::getVRMeleeBloodlust);
	F (OFS_PARM0) = G->cvarh_vr_melee_bloodlust;
	QCPP_BUILTIN (90603, 1, 241); // cvar_hget
	return F (OFS_RETURN);
}

// combat.qc:1474
void VR_Monster_Fall (Ent m, float xSpeed)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Monster_Fall);
	if (((E (m)->health <= 0.0f) || !(float)((int)E (m)->flags & (int)qk::FL_MONSTER) || !E (m)->takedamage) ||
	    G->time < E (m)->vr_fall_time)
	{
		return;
	}
	float drop = (xSpeed * xSpeed) / (2.0f * qbi::max_ (1.0f, qbi::cvar_hget (G->cvarh_sv_gravity)));
	if (drop <= qk::VR_SHOVE_SAFEFALL)
	{
		return;
	}
	m.set (&qfields::vr_fall_time, G->time + 0.5f);
	float dmg = (drop - qk::VR_SHOVE_SAFEFALL) * 0.400000006f;
	bi::dprint (bi::sprintf (qstr::fall_s_landed_at_g_u,
	                         E (m)->classname.bits (),
	                         xSpeed,
	                         drop,
	                         dmg,
	                         E (m)->vr_knockdown != 0.0f ? qstr::knocked_down.id () : qstr::empty.id ()));
	qc::T_Damage (m, G->world, G->world, dmg);
	qc::VR_AG_FallLanded (m, xSpeed);
}

// combat.qc:1498
void VR_Shove_Start (Ent e, glm::vec3 xDir, float xSpeed)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Shove_Start);
	float t0 = qc::VR_IsDummy (e);
	if (t0 != 0.0f)
	{
		F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_dummy_anchored);
	}
	if (t0 && F (OFS_RETURN))
	{
		// (vr_dummy_anchored: it stays where it stands)
		return;
	}
	int s = E (e)->vr_shove.ofs ();
	if (((s == G->world.ofs ()) || QCPP_SNE (E (s)->classname, qstr::vr_shove)) || E (s)->owner != e)
	{
		s = bi::spawn ().ofs ();
		Ent (s).set (&qfields::classname, qstr::vr_shove);
		Ent (s).set (&qfields::owner, e);
		// the highest it has been since it was last on the ground
		Ent (s).set (&qfields::pos1, E (e)->origin);
		// where it was shoved from (vr_knockdown_debug: how far it went, VR_Shove_End)
		Ent (s).set (&qfields::oldorigin, E (e)->origin);
		e.set (&qfields::vr_shove, Ent (s));
	}
	Ent (s).set (&qfields::movedir, xDir);
	Ent (s).set (&qfields::speed, xSpeed);
	Ent (s).set (&qfields::ltime, G->time + 3.0f);
	Ent (s).set (&qfields::think, game::Fn (fnum::VR_Shove_Think));
	Ent (s).set (&qfields::nextthink, G->time);
}

// combat.qc:1522
void VR_Shove_Landed (Ent m, float xDrop)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Shove_Landed);
	// (vr_liquids.qc)
	float dmg = qc::VR_Liquid_LandDamage (qc::VR_Liquid_AtFeet (m));
	if ((xDrop > 24.0f) || (dmg > 0.0f))
	{
		game::dprint (qstr::shove, E (m)->classname, qstr::landed_from, xDrop, qstr::units, dmg, qstr::damage_nl);
	}
	if (dmg > 0.0f)
	{
		qc::T_Damage (m, G->world, G->world, dmg);
	}
}

// combat.qc:1538
void VR_Shove_End (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Shove_End);
	float t0 = qbi::cvar_hget (G->cvarh_vr_knockdown_debug);
	if (t0 && (t0 != 0.0f) && (E (self->owner)->vr_shove == self) && !E (self->owner)->vr_knockdown)
	{
		glm::vec3 went = E (self->owner)->origin - self->oldorigin;
		went.z = 0.0f;
		bi::dprint (bi::sprintf (qstr::shove_slide_s_went_1f_units,
		                         E (QI (self->owner.bits ()))->classname.bits (),
		                         qbi::vlen (went)));
	}
	if (E (self->owner)->vr_shove == self)
	{
		self->owner.set (&qfields::vr_shove, G->world);
	}
	bi::remove (self);
}

// combat.qc:1554
void VR_Shove_Think ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Shove_Think);
	int m = E (G->self)->owner.ofs ();
	// if(m.vr_shove != self || m.health <= 0 || m.movetype != MOVETYPE_STEP || (m.flags & (FL_FLY | FL_SWIM)) ||
	if ((E (m)->vr_shove != G->self) || (E (m)->health <= 0.0f) || (E (m)->movetype != qk::MOVETYPE_STEP) ||
	    (float)((int)E (m)->flags & (int)3.0f) || !(float)((int)E (m)->flags & (int)qk::FL_MONSTER) ||
	    (G->time > (E (G->self)->ltime + 3.0f)))
	{
		qc::VR_Shove_End (game::self ());
		return;
	}
	game::self ().set (&qfields::nextthink, G->time);
	glm::vec3 foot = E (m)->origin;
	foot.z = foot.z + E (m)->mins.z;
	bi::traceline (foot + glm::vec3 (0.0f, 0.0f, 1.0f), foot - glm::vec3 (0.0f, 0.0f, 4.0f), 1.0f, Ent (m));
	float supported = (G->trace_fraction < 1.0f) && float (G->trace_plane_normal.z > 0.699999988f);
	float gap = foot.z - G->trace_endpos.z;
	if (!(float)((int)E (m)->flags & (int)qk::FL_ONGROUND) && (((!supported) || (gap > 0.5f)) || E (m)->velocity.z > 1.0f))
	{
		QSETF (G->self, fld::pos1_z, 90843, qbi::max_ (E (G->self)->pos1.z, E (m)->origin.z));
		game::self ().set (&qfields::cnt, 1.0f);
		return;
	}
	int t1 = QI (E (G->self)->cnt);
	float t2 = QF (t1) != 0.0f;
	if (QI (t2))
	{
		t2 = (float)((int)E (m)->flags & (int)qk::FL_ONGROUND);
	}
	if (QF (t1) && t2)
	{
		game::self ().set (&qfields::cnt, 0.0f);
		qc::VR_Shove_Landed (Ent (m), E (G->self)->pos1.z - E (m)->origin.z);
		if (E (m)->health <= 0.0f)
		{
			qc::VR_Shove_End (game::self ());
			return;
		}
	}
	game::self ().set (&qfields::pos1, E (m)->origin);
	float t92 = qbi::min_ (E (G->self)->speed,
	                       qbi::max_ (0.0f,
	                                  (E (m)->velocity.x * E (G->self)->movedir.x) +
	                                      (E (m)->velocity.y * E (G->self)->movedir.y)));
	game::self ().set (&qfields::speed, t92);
	if (!QI (supported))
	{
		Ent (m).set (&qfields::flags, E (m)->flags - (float)((int)E (m)->flags & (int)qk::FL_ONGROUND));
		game::self ().set (&qfields::speed, qbi::max_ (E (G->self)->speed, 80.0f));
		Ent (m).set (&qfields::velocity, E (G->self)->movedir * E (G->self)->speed);
		return;
	}
	if ((E (G->self)->speed < 20.0f) || (G->time > E (G->self)->ltime))
	{
		QSETF (m, fld::velocity, 90911, 0.0f);
		// it settles on the floor (its velocity is no longer the slide)
		QSETF (m, fld::velocity_y, 90913, 0.0f);
		qc::VR_Shove_End (game::self ());
		return;
	}
	game::self ().set (&qfields::speed, qbi::max_ (0.0f, E (G->self)->speed - (qk::VR_SHOVE_FRICTION * G->frametime)));
	Ent (m).set (&qfields::flags, E (m)->flags - (float)((int)E (m)->flags & (int)qk::FL_ONGROUND));
	glm::vec3 v0 = E (G->self)->movedir * E (G->self)->speed;
	v0 = v0 + (glm::vec3 (0.0f, 0.0f, 1.0f) *
	           ((qbi::cvar_hget (G->cvarh_sv_gravity) * (E (m)->gravity != 0.0f ? E (m)->gravity : 1.0f)) * G->frametime));
	Ent (m).set (&qfields::velocity, v0);
}

// combat.qc:1623
float VR_Push_Mass (Ent e)
{
	const FnFrame frame (fnum::VR_Push_Mass);
	return qbi::max_ (0.600000024f, qbi::vlen (E (e)->size) / qbi::vlen (glm::vec3 (32.0f, 32.0f, 56.0f)));
}

// combat.qc:1631
void VR_Push (Ent e, glm::vec3 dir, float speed, float up)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Push);
	speed = speed * qbi::cvar_hget (G->cvarh_vr_push);
	up = up * qbi::cvar_hget (G->cvarh_vr_push);
	dir.z = 0.0f;
	dir = qbi::normalize (dir);
	if ((speed <= 0.0f) || qveq (dir, glm::vec3 (0.0f, 0.0f, 0.0f)) || (E (e)->solid == qk::SOLID_BSP))
	{
		return;
	}
	if (qc::MG3_Shub_Is (e) != 0.0f)
	{
		// (Dawn of the Machine's Shub: rooted, as upstream)
		return;
	}
	if ((float)((int)E (e)->flags & (int)qk::FL_MONSTER) != 0.0f)
	{
		float mass = qc::VR_Push_Mass (e);
		speed = speed / mass;
		up = up / mass;
		// if(e.flags & (FL_FLY | FL_SWIM))
		if ((float)((int)E (e)->flags & (int)3.0f) != 0.0f)
		{
			const SelfScope selfScope (e);
			bi::walkmove (bi::vectoyaw (dir), speed * 0.0799999982f);
			return;
		}
		e.set (&qfields::velocity, (dir * speed) + (glm::vec3 (0.0f, 0.0f, 1.0f) * up));
		e.set (&qfields::flags, E (e)->flags - (float)((int)E (e)->flags & (int)qk::FL_ONGROUND));
		if ((E (e)->health > 0.0f) && (speed >= qk::VR_SHOVE_MINSPEED) && (E (e)->movetype == qk::MOVETYPE_STEP) &&
		    !E (e)->vr_knockdown)
		{
			qc::VR_Shove_Start (e, dir, speed);
		}
		return;
	}
	if (E (e)->movetype == qk::MOVETYPE_WALK)
	{
		e.set (&qfields::velocity, (E (e)->velocity + (dir * speed)) + (glm::vec3 (0.0f, 0.0f, 1.0f) * up));
		e.set (&qfields::flags, E (e)->flags - (float)((int)E (e)->flags & (int)qk::FL_ONGROUND));
	}
}

// combat.qc:1692
float VR_GibKind (Ent inflictor, Ent attacker, float isVRMelee)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_GibKind);
	float k = G->hit_kind;
	float r = qk::QVR_GIBKIND_HEAVY;
	if (k == qk::QVR_HITKIND_SPLASH)
	{
		r = qk::QVR_GIBKIND_HEAVY;
		return r;
	}
	float t0 = (isVRMelee || (k == qk::QVR_HITKIND_MELEE)) || (k == qk::QVR_HITKIND_HEADBUTT) ||
	           (k == qk::QVR_HITKIND_BASH);
	bool t1 = k == qk::QVR_HITKIND_SHOVE;
	if (t0 || t1)
	{
		r = qk::QVR_GIBKIND_MELEE;
		return r;
	}
	if (k == qk::QVR_HITKIND_BLEED)
	{
		r = qk::QVR_GIBKIND_LIGHT;
		return r;
	}
	if (!qc::VR_Hit_Hitscan () && ((inflictor == G->world) || (inflictor == attacker)))
	{
		r = (float)((int)E (attacker)->flags & (int)qk::FL_CLIENT) != 0.0f ? qk::QVR_GIBKIND_LIGHT : qk::QVR_GIBKIND_HEAVY;
		return r;
	}
	float c = qc::VR_Hit_Class (inflictor, attacker);
	if ((c == qk::QVR_HITCLASS_SHOCK) || (c == qk::QVR_HITCLASS_BLAST))
	{
		r = qk::QVR_GIBKIND_HEAVY;
		return r;
	}
	if ((c == qk::QVR_HITCLASS_PIERCE) || (c == qk::QVR_HITCLASS_BLADE) || (c == qk::QVR_HITCLASS_BLUNT))
	{
		// shots, nails, an enforcer's bolt; thrown, flung or deflected things
		r = qk::QVR_GIBKIND_LIGHT;
	}
	return r;
}

// combat.qc:1746
float VR_KillPush_Mult (Ent inflictor)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_KillPush_Mult);
	if (QCPP_SEQ (E (inflictor)->classname, qstr::thrown_weapon) &&
	    (qc::VR_Attach_Embed (E (inflictor)->model, E (inflictor)->weaponinst) > 0.0f))
	{
		return qbi::cvar_hget (G->cvarh_vr_throw_kill_push);
	}
	return 1.0f;
}

// combat.qc:1754
void VR_Gib_Overkill (Ent targ, Ent inflictor, Ent attacker, float isVRMelee)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Gib_Overkill);
	float t1 = F (78030); // (read before written on a path: the VM's slot)
	float t0 = !(float)((int)E (targ)->flags & (int)qk::FL_MONSTER);
	if (!QI (t0))
	{
		t1 = E (targ)->health >= -1.0f;
	}
	if (t0 || t1)
	{
		return;
	}
	float share = 1.0f;
	if (isVRMelee && G->vr_melee_slap)
	{
		share = 0.0f;
	}
	else
	{
		if (E (attacker)->super_damage_finished > G->time)
		{
			return;
		}
		t0 = QCPP_SEQ (E (inflictor)->classname, qstr::thrown_weapon);
		if (QI (t0))
		{
			t1 = (G->vr_throw_bladein != 0.0f) ||
			     (qc::VR_Attach_Embed (E (inflictor)->model, E (inflictor)->weaponinst) == 1.0f);
			t1 = G->vr_throw_bladein || t1;
		}
		// sysauditB2: or any thrown blade that went in point first or stuck (a loose bayonet: vr_throw_bladein is set only by
		// a thrown thing's impact, VR_Throw_PointFirst or its stick), not only a weapon
		if (!t0)
		{
			t1 = G->vr_throw_bladein != 0.0f;
			t0 = t1;
		}
		if (t0 && t1)
		{
			share = qbi::cvar_hget (G->cvarh_vr_gib_overkill_blade);
			G->vr_throw_bladein_count = G->vr_throw_bladein_count + (G->vr_throw_bladein != 0.0f);
			bi::dprint (bi::sprintf (qstr::throw_gib_s_struck_by_a,
			                         E (targ)->classname.bits (),
			                         G->vr_throw_bladein != 0.0f ? qstr::blade_first.id () : qstr::not_blade_first.id (),
			                         E (targ)->health,
			                         share));
		}
		else
		{
			float t90 = qc::VR_GibKind (inflictor, attacker, isVRMelee);
			if ((t90 == qk::QVR_GIBKIND_MELEE) ||
			    ((E (inflictor)->carry_player != G->world) && (E (inflictor)->carry_player == attacker)))
			{
				share = qbi::cvar_hget (G->cvarh_vr_gib_overkill_melee);
			}
			else
			{
				if (qc::VR_Corpse_DamageKind (inflictor, attacker) == qk::QVR_CDMG_PROPS)
				{
					share = qbi::cvar_hget (G->cvarh_vr_gib_overkill_prop);
				}
			}
		}
	}
	targ.set (&qfields::health, qbi::min_ (-1.0f, E (targ)->health * qbi::max_ (0.0f, share)));
}

// combat.qc:1789
float VR_GibSpeedScale (Ent inflictor, Ent attacker, float isVRMelee)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_GibSpeedScale);
	float k = qc::VR_GibKind (inflictor, attacker, isVRMelee);
	float h = G->cvarh_vr_gib_speed_heavy;
	if (k == qk::QVR_GIBKIND_MELEE)
	{
		h = G->cvarh_vr_gib_speed_melee;
	}
	else if (k == qk::QVR_GIBKIND_LIGHT)
	{
		h = G->cvarh_vr_gib_speed_light;
	}
	return qbi::min_ (3.0f, qbi::max_ (0.0500000007f, qbi::cvar_hget (h)));
}

// combat.qc:1812
void VR_Climb_KnockOff (Ent p, Str xWhy)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Climb_KnockOff);
	if (QI (QCPP_SNE (E (p)->classname, qstr::player)))
	{
		return;
	}
	// (the engine lets go only of holds it has: none, nothing happens)
	p.set (&qfields::vr_climb_knockoff, 1.0f);
	// if(VRHasBit(p.vrbits0, QVR_VRBITS0_MAINHAND_CLIMBING) || VRHasBit(p.vrbits0, QVR_VRBITS0_OFFHAND_CLIMBING))
	if (!(!(float)((int)E (p)->vrbits0 & (int)65536.0f)) || !(!(float)((int)E (p)->vrbits0 & (int)32768.0f)))
	{
		bi::dprint (bi::sprintf (qstr::climb_knocked_off_the_hold_by, xWhy));
	}
}

// combat.qc:1835
void VR_Ragdoll_NoteDeathHit (Ent targ)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Ragdoll_NoteDeathHit);
	float part = -1.0f;
	glm::vec3 at = glm::vec3 (0.0f, 0.0f, 0.0f);
	if (qc::VR_Hit_On (targ) != 0.0f)
	{
		part = G->hit_zone;
		at = G->hit_at;
	}
	if (qc::VR_Hit_Pellets () > 0.0f)
	{
		part = qc::VR_Hit_PelletPart (0.0f);
	}
	bool t1 = qvne (G->hit_pos, glm::vec3 (0.0f, 0.0f, 0.0f));
	if ((qveq (at, glm::vec3 (0.0f, 0.0f, 0.0f)) && t1) && qbi::vlen (G->hit_pos - E (targ)->origin) < 96.0f)
	{
		at = G->hit_pos;
		if (part < 0.0f)
		{
			part = 0.0f;
		}
	}
	targ.set (&qfields::vr_death_hit, part);
	targ.set (&qfields::vr_death_hitpos, glm::vec3 (0.0f, 0.0f, 0.0f));
	if (qvne (at, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		targ.set (&qfields::vr_death_hitpos, at - E (targ)->origin);
	}
}

// deathproc: the blow that killed `targ` for an active death's reel (the engine's vr_ragactive_death.cpp): its kind
// (VR_Corpse_DamageKind's: 1 shots, 2 nails, 3 explosions, 4 lightning, 5 blunt, 6 fists, 7 blades, 8 chainsaw, 9 props,
// 10 fire, 11 bash, 0 other; 12 its poison's, 13 the world's: a fall, lava, drowning), the damage it took, and where it
// came from (the attacker, or the inflictor's middle: a rocket's blast, a nail) from its origin.
void VR_Ragdoll_NoteDeathBlow (Ent targ, Ent inflictor, Ent attacker, float take)
{
	QCPP_VM ();
	float kind = -1.0f;
	if (inflictor == G->world)
	{
		kind = 13.0f;
	}
	else if (E (targ)->vr_adpoison == inflictor)
	{
		kind = 12.0f;
	}
	else
	{
		kind = qc::VR_Corpse_DamageKind (inflictor, attacker);
	}
	const glm::vec3 from = inflictor == attacker || inflictor == G->world
	                           ? E (attacker)->origin
	                           : (E (inflictor)->absmin + E (inflictor)->absmax) * 0.5f;
	targ.set (&qfields::vr_death_kind, kind);
	targ.set (&qfields::vr_death_dmg, take);
	targ.set (&qfields::vr_death_from, from - E (targ)->origin);
}

// combat.qc:1875
void VR_BulletTime_Earn (Ent targ, Ent attacker, float take, float healthBefore)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_BulletTime_Earn);
	if (((G->deathmatch || G->coop) || (take <= 0.0f) || (healthBefore <= 0.0f)) ||
	    !(float)((int)E (targ)->flags & (int)qk::FL_MONSTER) || E (targ)->vr_corpse || E (targ)->vr_corpse_dying)
	{
		return;
	}
	if (!QI ((float)((int)E (attacker)->flags & (int)qk::FL_CLIENT)))
	{
		attacker = E (attacker)->owner;
		if (!QI ((float)((int)E (attacker)->flags & (int)qk::FL_CLIENT)))
		{
			return;
		}
	}
	attacker.set (&qfields::vr_bullettime_earned, E (attacker)->vr_bullettime_earned + qbi::min_ (take, healthBefore));
}

// combat.qc:1897
void VR_Provoke (Ent m, Ent by)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Provoke);
	if ((!(float)((int)E (m)->flags & (int)qk::FL_MONSTER)) || QCPP_ENOT (by))
	{
		return;
	}
	// QVR: oblivious until hurt (vr_oblivious): it notices you now
	m.set (&qfields::vr_oblivious, 0.0f);
	if ((((m == by) || (by == E (m)->enemy)) || E (m)->charmer == by) || qc::VR_AG_Freed (by))
	{
		return;
	}
	if ((QCPP_SEQ (E (m)->classname, QI (E (by)->classname.bits ())) && QCPP_SNE (E (m)->classname, qstr::monster_army)) &&
	    QCPP_SNE (E (m)->classname, qstr::monster_armagon))
	{
		return;
	}
	if (QCPP_SEQ (E (m)->classname, qstr::monster_dragon))
	{
		return;
	}
	{
		const SelfScope selfScope (m);
		if (QCPP_SEQ (E (E (G->self)->enemy)->classname, qstr::player))
		{
			game::self ().set (&qfields::oldenemy, E (G->self)->enemy);
		}
		game::self ().set (&qfields::enemy, by);
		qc::FoundTarget (game::self ());
	}
	// QVR: hurt by a player unawares: its cry heard round walls (vr_stealth.qc)
	qc::VR_Stealth_Cry (m, by);
}

// combat.qc:1929
float T_DamageDeal (Ent targ, Ent inflictor, Ent attacker, float damage, float isVRMelee)
{
	QCPP_VM ();
	const FnFrame frame (fnum::T_DamageDeal);
	float t1;
	float save, t0;
	if (!QI (E (targ)->takedamage))
	{
		return 0.0f;
	}
	if (!QI (qc::MG3_DamageFilter (targ, inflictor, attacker, damage)))
	{
		return 0.0f;
	}
	damage = G->mg3_damage;
	// VR: an armed grunt's weapon on a player (vr_armedgrunt.qc)
	damage = qc::VR_AG_DamageScale (targ, inflictor, attacker, damage);
	if (QCPP_SEQ (E (targ)->classname, qstr::trigger_explosion))
	{
		if (G->IsExplosionDamage != 1.0f)
		{
			return 0.0f;
		}
	}
	G->IsExplosionDamage = 0.0f;
	if ((E (targ)->th_die == game::Fn (fnum::VR_Gib_Die)) || (E (targ)->vr_cratekind == 3.0f) ||
	    (E (targ)->vr_corpse == 2.0f) || E (targ)->vr_corpse_dying)
	{
		qc::VR_DamageNumber (targ, inflictor, attacker, damage, 0.0f, isVRMelee);
	}
	if (E (targ)->th_die == game::Fn (fnum::VR_Gib_Die))
	{
		return qc::VR_Gib_Damage (targ, inflictor, attacker, damage);
	}
	if (E (targ)->vr_cratekind == 3.0f)
	{
		return qc::VR_CratePiece_Damage (targ, inflictor, attacker, damage);
	}
	if ((E (targ)->vr_corpse == 2.0f) || E (targ)->vr_corpse_dying)
	{
		return qc::VR_Corpse_Damage (targ, inflictor, attacker, damage);
	}
	if (qc::VR_ItemUtil_EntHasItem (targ, qk::IID_SHIELD) != 0.0f)
	{
		damage = qc::shield_hit (targ, inflictor, attacker, damage);
		if (damage == 0.0f)
		{
			return 0.0f;
		}
	}
	if (G->discharged && E (targ)->wetsuit_finished)
	{
		return 0.0f;
	}
	if (!QI (qc::VR_DamageCredit_Accepts (targ, inflictor)))
	{
		return 0.0f;
	}
	if (E (attacker)->super_damage_finished > G->time)
	{
		damage = damage * 4.0f;
	}
	if (targ == attacker)
	{
		if ((float)((int)E (targ)->flags & (int)qk::FL_CLIENT) != 0.0f)
		{
			damage = damage * qbi::cvar_hget (qc::VR_SelfShot_Live (targ) != 0.0f ? G->cvarh_vr_selfshot_damage
			                                                                      : G->cvarh_vr_damage_self);
		}
	}
	else
	{
		if ((float)((int)E (targ)->flags & (int)qk::FL_CLIENT) && !(float)((int)E (attacker)->flags & (int)qk::FL_CLIENT))
		{
			damage = damage * qbi::cvar_hget (G->cvarh_vr_damage_to_player);
		}
		else
		{
			t0 = (float)((int)E (attacker)->flags & (int)qk::FL_CLIENT);
			t1 = t0 != 0.0f;
			if (QI (t1))
			{
				t1 = (float)((int)E (targ)->flags & (int)qk::FL_MONSTER);
			}
			if (t0 && t1)
			{
				damage = damage * qbi::cvar_hget (G->cvarh_vr_damage_to_enemies);
				// QVR: a sneak attack (vr_stealth.qc)
				damage = damage * qc::VR_Stealth_SneakMult (targ, attacker);
			}
		}
	}
	if (G->deathmatch != 0.0f)
	{
		damage = qc::RuneApplyBlack (damage, attacker);
	}
	damage = qc::AD_ArtifactDamage (targ, inflictor, damage);
	if (damage < 0.0f)
	{
		return 0.0f;
	}
	if (qc::VR_ItemUtil_EntHasItem (targ, qk::IID_EMPATHY_SHIELDS) &&
	    !qc::VR_ItemUtil_EntHasItem (inflictor, qk::IID_EMPATHY_SHIELDS) && (targ != attacker))
	{
		G->empathyused = 1.0f;
		damage = damage / 2.0f;
		qc::T_DamageImpl (attacker, targ, targ, damage, isVRMelee);
		G->empathyused = 0.0f;
	}
	G->damage_attacker = attacker;
	G->damage_inflictor = inflictor;
	qc::VR_Motion_Hit (targ, attacker, damage, isVRMelee);
	// (what the plates took: the blow still pushes by vr_agarmor_impulse of it, below)
	float plated = 0.0f;
	if (E (targ)->vr_ar_type > 0.0f)
	{
		damage = qc::VR_AgArmor_Damage (targ, inflictor, attacker, damage, isVRMelee);
		plated = G->vr_ar_last_save;
	}
	if (qc::TeamArmorDam (targ, inflictor, attacker, damage) != 0.0f)
	{
		save = qbi::ceil (E (targ)->armortype * damage);
	}
	else
	{
		save = 0.0f;
	}
	if (save >= E (targ)->armorvalue)
	{
		save = E (targ)->armorvalue;
		// lost all armor
		targ.set (&qfields::armortype, 0.0f);
		qc::VR_ItemUtil_EntDelItem (targ, qk::IID_ARMOR1);
		qc::VR_ItemUtil_EntDelItem (targ, qk::IID_ARMOR2);
		qc::VR_ItemUtil_EntDelItem (targ, qk::IID_ARMOR3);
	}
	QSETF (targ, fld::armorvalue, 91620, E (targ)->armorvalue - save);
	float take = qbi::ceil (damage - save);
	if ((float)((int)E (targ)->flags & (int)qk::FL_CLIENT) != 0.0f)
	{
		targ.set (&qfields::dmg_take, E (targ)->dmg_take + take);
		QSETF (targ, fld::dmg_save, 91635, E (targ)->dmg_save + save);
		targ.set (&qfields::dmg_inflictor, inflictor);
		// (for the armour's plates to shed the piece nearest the hit: vr_playerplates.qc)
		if (inflictor != G->world)
		{
			targ.set (&qfields::vr_pp_hit, (E (inflictor)->absmin + E (inflictor)->absmax) * 0.5f);
			targ.set (&qfields::vr_pp_hit_time, G->time);
		}
		// your own shot: where it struck (vr_selfshot.qc), and the hand struck buzzes
		if (qc::VR_SelfShot_Live (targ) != 0.0f)
		{
			targ.set (&qfields::vr_pp_hit, G->vr_ss_at);
			targ.set (&qfields::vr_pp_hit_time, G->time);
			qc::VR_SelfShot_Felt (targ, take, save);
		}
	}
	if ((inflictor != G->world) && (E (targ)->movetype == qk::MOVETYPE_WALK))
	{
		glm::vec3 dir = E (targ)->origin - ((E (inflictor)->absmin + E (inflictor)->absmax) * 0.5f);
		dir = qbi::normalize (dir);
		targ.set (&qfields::velocity, E (targ)->velocity + ((dir * damage) * 8.0f));
		if ((float)((int)E (targ)->flags & (int)qk::FL_CLIENT) != 0.0f)
		{
			// VR: a killing blow's push goes to his ragdoll body (vr_deathdoll.qc)
			targ.set (&qfields::vr_deathdoll_push, (dir * damage) * 8.0f);
			targ.set (&qfields::vr_deathdoll_pushtime, G->time);
		}
		float blastLetGo = qbi::cvar_hget (G->cvarh_vr_climb_blast_letgo);
		if ((G->hit_kind == qk::QVR_HITKIND_SPLASH) && (blastLetGo > 0.0f) && (damage >= blastLetGo))
		{
			bi::sprintf (qstr::a_blast_of_g_s, damage, E (inflictor)->classname.bits ());
			qc::VR_Climb_KnockOff (targ, Str (QI (F (OFS_RETURN))));
		}
	}
	if ((float)((int)E (targ)->flags & (int)qk::FL_GODMODE) != 0.0f)
	{
		return 0.0f;
	}
	if (E (targ)->invincible_finished >= G->time)
	{
		if (E (targ)->invincible_sound < G->time)
		{
			qc::sound (targ, qk::CHAN_ITEM, qstr::items_protect3_wav, 1.0f, qk::ATTN_NORM);
			targ.set (&qfields::invincible_sound, G->time + 2.0f);
		}
		return 1.0f;
	}
	if (qc::VR_ItemUtil_EntHasItem (targ, qk::IID_EMPATHY_SHIELDS) != 0.0f)
	{
		if (E (targ)->empathy_sound < G->time)
		{
			qc::sound (targ, qk::CHAN_ITEM, qstr::hipitems_empathy2_wav, 1.0f, qk::ATTN_NORM);
			targ.set (&qfields::empathy_sound, G->time + 0.5f);
		}
	}
	if (!QI (qc::TeamHealthDam (targ, inflictor, attacker, damage)))
	{
		// same team
		return 1.0f;
	}
	// sysdmg (A top 7 / A Damage 1): a player bleeds once a real hit: VR gore's spray (VR_Gore_Hit, below), or with gore
	// off these splashes; nothing for the environment's (a fall, drowning, lava, slime, a burn's ticks: VR_Hit_Bleeds)
	// (the screen's flash and the sounds are svc_damage's: unchanged)
	if (QCPP_SEQ (E (targ)->classname, qstr::player) && qc::VR_Hit_Bleeds (inflictor, attacker) != 0.0f &&
	    qc::VR_Gore_Bleeds (targ) == 0.0f)
	{
		qc::SpawnBloodSplash (E (targ)->origin, take / 2.0f);
		qc::SpawnBloodSplash (E (targ)->handpos, take / 2.0f);
		qc::SpawnBloodSplash (E (targ)->offhandpos, take / 2.0f);
	}
	if (G->deathmatch != 0.0f)
	{
		take = qc::RuneApplyEarth (take, targ);
	}
	// VR: Debug: Show Damage Numbers
	qc::VR_DamageNumber (targ, inflictor, attacker, take, save, isVRMelee);
	qc::VR_Gore_Hit (targ, inflictor, attacker, take);
	// VR: small gibs torn out (vr_smallgibs.qc)
	qc::VR_SmallGib_Hit (targ, inflictor, attacker, damage);
	// VR: painted on its model (vr_wounds.qc)
	qc::VR_Wound_Hit (targ, inflictor, attacker, take);
	VR_Teeth_BluntHit (targ, inflictor, attacker, take); // sysdmg: a blunt hit on the face from anything (A Damage 13)
	if (qc::VR_IsDummy (targ) && !qc::VR_Dummy_Hit (targ, inflictor, attacker, damage, isVRMelee))
	{
		return 1.0f;
	}
	if (QI (QCPP_SNE (E (targ)->health_target, G->string_null)))
	{
		qc::MG3_HealthTarget (targ, attacker);
	}
	// QVR: an oblivious one's beheading cut kills it (vr_trailer.qc)
	take = qc::VR_Trailer_Take (targ, attacker, take);
	float healthBefore = E (targ)->health;
	achieve::hurt (targ, take);
	t1 = QF (QCPP_ADDRESS (targ, fld::health, 91826));
	QCPP_STOREP (QI (t1), QI (E (targ)->health - take));
	// VR: earned bullet time's meter
	qc::VR_BulletTime_Earn (targ, attacker, take, healthBefore);
	// VR: how much of a blow's or a prop's overkill counts to gib it
	qc::VR_Gib_Overkill (targ, inflictor, attacker, isVRMelee);
	if (E (targ)->health <= 0.0f)
	{
		// (enemies only: never crates, props or breakables)
		t0 = isVRMelee != 0.0f;
		if (QI (t0))
		{
			t0 = (float)((int)E (targ)->flags & (int)qk::FL_MONSTER);
		}
		if (isVRMelee && t0)
		{
			if (qc::getVRMeleeBloodlust () == qk::QVR_MELEEBLOODLUST_ENABLED)
			{
				float bloodlustAmount = (qbi::ceil (1.0f + (take / 12.0f)) *
				                         qbi::cvar_hget (G->cvarh_vr_melee_bloodlust_mult)) *
				                        0.75f;
				qc::T_Heal (attacker, bloodlustAmount, 1.0f);
			}
			// VR: the highlight log (vr_highlights.qc)
		}
		float hlScore = qc::VR_Highlight_Kill (targ, inflictor, attacker, isVRMelee);
		int hlWhat = G->vr_hl_what.id ();
		// VR: active ragdolls: where it was struck
		qc::VR_Ragdoll_NoteDeathHit (targ);
		qc::VR_Ragdoll_NoteDeathBlow (targ, inflictor, attacker, take); // (deathproc: the blow's kind, damage, way)
		qc::Killed (targ, attacker);
		qc::VR_Highlight_Killed (targ, hlScore, Str (hlWhat));
		return 1.0f;
	}
	// (enemies only)
	t0 = isVRMelee != 0.0f;
	if (QI (t0))
	{
		t0 = (float)((int)E (targ)->flags & (int)qk::FL_MONSTER);
	}
	if (isVRMelee && t0)
	{
		if (qc::getVRMeleeBloodlust () == qk::QVR_MELEEBLOODLUST_ENABLED)
		{
			qc::T_Heal (attacker, qbi::ceil (take / 12.0f), 1.0f);
		}
	}
	qc::VR_HitReact_Hit (targ,
	                     inflictor,
	                     attacker,
	                     take + (plated * qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_agarmor_impulse))));
	if (!QI (qc::VR_AGS_Hit (targ, inflictor, attacker, take)))
	{
		qc::VR_AG_Hit (targ, inflictor, attacker, take);
	}
	// VR: a hit on a worn backpack may tear it off (vr_wornpack.qc)
	qc::VR_WP_Hit (targ, inflictor, attacker, take);
	qc::VR_KdTrig_Hit (targ, inflictor, attacker, take);
	achieve::shamblerHit (targ, inflictor, attacker, take, isVRMelee != 0.0f);
	{
		const SelfScope selfScope (targ);
		float kdState = E (G->self)->vr_knockdown;
		float kdFrame = E (G->self)->frame;
		int kdThink = E (G->self)->think.num ();
		float kdNext = E (G->self)->nextthink;
		qc::VR_Provoke (G->self, attacker);
		t0 = E (G->self)->th_pain.bits ();
		if (QI (t0))
		{
			t1 = !qc::VR_Attr_ShrugsPain (G->self);
		}
		if (t0 && t1)
		{
			QCALLD (E (G->self)->th_pain, attacker, take);
			// (Dawn of the Machine spares zombies and Chthon: vr_mg3_bn.qc)
			if (G->skill == 3.0f && qc::MG3_NightmarePainRest (G->self))
			{
				game::self ().set (&qfields::pain_finished, G->time + 5.0f);
			}
		}
		if (kdState && (E (G->self)->health > 0.0f))
		{
			game::self ().set (&qfields::frame, kdFrame);
			game::self ().set (&qfields::think, game::Fn (kdThink));
			game::self ().set (&qfields::nextthink, kdNext);
			if (kdState == 1.0f)
			{
				qc::VR_Knockdown_Keep (G->self, qbi::cvar_hget (G->cvarh_vr_knockdown_hit_time), qstr::hit);
			}
		}
	}
	return 1.0f;
}

// combat.qc:2312
float T_DamageImpl (Ent targ, Ent inflictor, Ent attacker, float damage, float isVRMelee)
{
	QCPP_VM ();
	const FnFrame frame (fnum::T_DamageImpl);
	if (targ->vr_debris >= 3.f)
		return damage > 0.f && targ != inflictor ? dynamite::hit (targ, inflictor, attacker, isVRMelee != 0.f) : 0.f;
	// sysdmg (A Damage 11): a chain reaction's hit counts for whoever set it off (a barrel you shot blows up a crate, its
	// fire burns a grunt: yours: damage scaling, sneak bonus, kill push, highlights, frags), never for its own victim
	// (your own barrel still hurts you as the barrel's); a thing hurt now counts for its hurter a while (VR_Instigator)
	if (!((int)E (attacker)->flags & livingFlags))
	{
		const Ent by = VR_Instigator (attacker);
		if (by != targ)
		{
			attacker = by;
		}
	}
	VR_Instigator_Note (targ, attacker);
	damage = qc::VR_Run_Damage (targ, attacker, damage);
	if (QCPP_SEQ (E (targ)->classname, qstr::func_axe_button) &&
	    !qc::MG3_AxeButton_Struck (targ, inflictor, attacker, isVRMelee))
	{
		// only a melee blow opens it (vr_mg3_weapons.qc)
		return 0.0f;
	}
	// AD support: AD's ammo resistance (vr_ad_player.qc)
	damage = qc::AD_Resist (targ, inflictor, attacker, damage, isVRMelee);
	// Dwell's Berserk (dw_common.qc)
	damage = qc::DW_DamageScale (targ, attacker, damage, isVRMelee);
	if (qc::AD_Run (targ) != 0.0f)
	{
		// AD support: AD's entities by AD's T_Damage (vr_ad_bridge.qc)
		return qc::AD_Damage (targ, inflictor, attacker, damage, isVRMelee);
	}
	if (qc::CU_Run (targ) != 0.0f)
	{
		// Copper's entities by Copper's T_Damage (vr_copper_bridge.qc)
		return qc::CU_Damage (targ, inflictor, attacker, damage);
	}
	if (E (targ)->vr_shootnade != 0.0f)
	{
		return qc::VR_GrenShot_Damage (game::self (), targ, inflictor, attacker, damage, isVRMelee);
	}
	// QVR: a crucified zombie on its wall (vr_crucified.cpp): its hits summed until they tear it off, then this one dealt
	// to it as an active zombie
	if (qc::VR_Cruc_OnWall (targ.ofs ()) && !qc::VR_Cruc_Damage (targ.ofs (), inflictor.ofs (), attacker.ofs (), damage))
	{
		return 1.0f;
	}
	if (qc::VR_WallTorch_OnWall (targ) != 0.0f)
	{
		// (its coming off is what the damage does)
		return qc::VR_WallTorch_Shot (targ, inflictor, attacker, damage, isVRMelee);
	}
	if (qc::VR_Rope_Is (targ) != 0.0f)
	{
		// (ropes8a: a climbing pole takes no damage, ropes8c: nor a chain; its hit's sparks or splinters are the hit's own)
		return 0.0f;
	}
	float oldGibSpeed = G->vr_gib_speed;
	G->vr_gib_speed = qc::VR_GibSpeedScale (inflictor, attacker, isVRMelee);
	float r = qc::T_DamageDeal (targ, inflictor, attacker, damage, isVRMelee);
	G->vr_gib_speed = oldGibSpeed;
	return r;
}

// combat.qc:2378
float VR_Parry_MeleeMonster (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Parry_MeleeMonster);
	int c = E (e)->classname.id ();
	float t0 = QCPP_SEQ (c, qstr::monster_knight) || QCPP_SEQ (c, qstr::monster_hell_knight) ||
	           QCPP_SEQ (c, qstr::monster_ogre) || QCPP_SEQ (c, qstr::monster_demon1) ||
	           QCPP_SEQ (c, qstr::monster_dog) || QCPP_SEQ (c, qstr::monster_shambler) ||
	           QCPP_SEQ (c, qstr::monster_super_shambler) || QCPP_SEQ (c, qstr::monster_fish) ||
	           QCPP_SEQ (c, qstr::monster_gremlin) || QCPP_SEQ (c, qstr::monster_mummy) ||
	           QCPP_SEQ (c, qstr::monster_super_wrath) || QCPP_SEQ (c, qstr::monster_sword) ||
	           QCPP_SEQ (c, qstr::monster_morph) || QCPP_SEQ (c, qstr::monster_dragon) ||
	           QCPP_SEQ (c, qstr::monster_scourge) || QCPP_SEQ (c, qstr::monster_ogre_marksman) ||
	           QCPP_SEQ (c, qstr::monster_tarbaby) || E (e)->vr_dummy_striking;
	float t1 = E (e)->vr_eshove_striking;
	t0 = t0 || t1;
	if (!QI (t0))
	{
		// an armed grunt's punch, swing or thrust (vr_armedgrunt_play.qc)
		t1 = E (e)->vr_ag;
		if (t1 != 0.0f)
		{
			F (OFS_RETURN) = qc::VR_AG_Striking (e);
		}
		t1 = t1 && F (OFS_RETURN);
	}
	// AD support: AD's monsters that strike in melee (vr_ad_monsters.qc)
	return t0 || t1 || (float)((int)E (e)->vr_ad_mon & (int)qk::VR_ADM_MELEE) || E (e)->vr_ad_parried;
}

// combat.qc:2401
float VR_Parry_Range (Ent e, float usual)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Parry_Range);
	if (E (e)->vr_melee_blow_time == G->time && E (e)->vr_melee_blow_reach > usual)
	{
		return E (e)->vr_melee_blow_reach;
	}
	return usual;
}

// combat.qc:2421
float VR_Parry_WeaponLine (Ent p, float hand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Parry_WeaponLine);
	if ((((E (p)->weapon * (hand != qk::cVR_OffHand)) + (E (p)->weapon2 * (hand == qk::cVR_OffHand))) == 0.0f) != 0.0f)
	{
		return 0.0f;
	}
	float thing = qc::VR_Melee_Thing (p, hand);
	float t6 = thing == qk::VR_MTHING_FIST;
	if (((thing == qk::VR_MTHING_NONE) || t6) || !qc::VR_Melee_Line (p, hand, thing))
	{
		return 0.0f;
	}
	G->vr_parry_butt = G->vr_mline_near;
	G->vr_parry_end = G->vr_mline_far;
	return 1.0f;
}

// combat.qc:2444
float VR_Parry_LineBlocks (Ent p, glm::vec3 butt, glm::vec3 end, glm::vec3 toAttacker)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Parry_LineBlocks);
	float t1 = F (77533); // (read before written on a path: the VM's slot)
	glm::vec3 side;
	glm::vec3 a = end - butt;
	float len = qbi::vlen (a);
	float t0 = len < 1.0f;
	if (!QI (t0))
	{
		t1 = qbi::fabs (a.z) / len;
		t1 = t1 > qbi::sin (qbi::min_ (89.0f, qbi::max_ (5.0f, qbi::cvar_hget (G->cvarh_vr_parry_angle))) * 0.0174532998f);
	}
	if (t0 || t1)
	{
		return 0.0f;
	}
	glm::vec3 flat = a;
	flat.z = 0.0f;
	// cos(30 degrees)
	if (qbi::fabs (qdot (qbi::normalize (flat), toAttacker)) > 0.865999997f)
	{
		return 0.0f;
	}
	float mu = qc::VRMetersToUnits ();
	float reach = qbi::max_ (0.300000012f, qbi::cvar_hget (G->cvarh_vr_parry_reach)) * mu;
	glm::vec3 head = qc::VRGetHeadPos (p);
	side.x = toAttacker.y;
	side.y = 0.0f - toAttacker.x;
	side.z = 0.0f;
	if (qbi::fabs (qdot ((butt + (a * 0.5f)) - ((E (p)->origin + head) * 0.5f), side)) > (0.5f * mu))
	{
		return 0.0f;
	}
	float i = 0.0f;
	while (frame.turn () && (i <= 4.0f))
	{
		glm::vec3 pt = butt + (a * (i * 0.25f));
		float aheadBody = qdot (pt - E (p)->origin, toAttacker);
		float aheadHead = qdot (pt - head, toAttacker);
		float lateral = qbi::fabs (qdot (pt - ((E (p)->origin + head) * 0.5f), side));
		float dz = (pt.z - head.z) / mu;
		if (((qbi::max_ (aheadBody, aheadHead) > 0.0f) && (qbi::min_ (aheadBody, aheadHead) < reach)) &&
		    lateral < (0.899999976f * mu) && (dz > -1.0f) && (dz < 0.449999988f))
		{
			G->vr_parry_at = pt;
			return 1.0f;
		}
		i = i + 1.0f;
	}
	return 0.0f;
}

// combat.qc:2493
float VR_Parry_Blocks (Ent p, float hand, glm::vec3 toAttacker)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Parry_Blocks);
	if (!QI (qc::VR_Parry_WeaponLine (p, hand)))
	{
		return 0.0f;
	}
	glm::vec3 toward = toAttacker;
	if (qvne (G->vr_parry_from, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		toward = G->vr_parry_from - ((G->vr_parry_butt + G->vr_parry_end) * 0.5f);
		toward.z = 0.0f;
		toward = qbi::vlen (toward) > 1.0f ? qbi::normalize (toward) : toAttacker;
	}
	float t0 = qdot (qbi::normalize (G->vr_parry_end - G->vr_parry_butt), toward);
	F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_parry_muzzle_angle);
	if (t0 > qbi::cos (qbi::min_ (90.0f, qbi::max_ (0.0f, F (OFS_RETURN))) * 0.0174532998f))
	{
		return 0.0f;
	}
	if (qc::VR_Parry_LineBlocks (p, G->vr_parry_butt, G->vr_parry_end, toAttacker) != 0.0f)
	{
		return 1.0f;
	}
	float t3 = !(!(float)((int)E (p)->vrbits0 & (int)qk::QVR_VRBITS0_2H_AIMING));
	if (t3 != 0.0f)
	{
		F (OFS_RETURN) = qc::VRIsHandEmpty (p, (0.0f * (hand != qk::cVR_OffHand)) + (hand == qk::cVR_OffHand));
	}
	if (t3 && F (OFS_RETURN))
	{
		glm::vec3 h = (E (p)->handpos * float (hand != qk::cVR_OffHand)) +
		              (E (p)->offhandpos * float (hand == qk::cVR_OffHand));
		// where the helping hand holds it
		glm::vec3 o = qc::VR_Melee_HelpGrip (p, (0.0f * (hand != qk::cVR_OffHand)) + (hand == qk::cVR_OffHand));
		return qc::VR_Parry_LineBlocks (p, o - ((h - o) * 0.5f), h + ((h - o) * 0.5f), toAttacker);
	}
	return 0.0f;
}

// combat.qc:2531
void VR_Parry_Probe (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Parry_Probe);
	glm::vec3 to = glm::vec3 (0.0f, 0.0f, 0.0f);
	// the head's yaw (v_angle is the main hand's aim)
	to.x = qbi::cos (self->v_viewangle.y * 0.0174532998f);
	to.y = qbi::sin (self->v_viewangle.y * 0.0174532998f);
	float hand = 0.0f;
	while (frame.turn () && (hand < 2.0f))
	{
		if (!QI (qc::VR_Parry_WeaponLine (self, hand)))
		{
		}
		else
		{
			glm::vec3 a = G->vr_parry_end - G->vr_parry_butt;
			glm::vec3 flat = a;
			flat.z = 0.0f;
			glm::vec3 side = glm::vec3 (0.0f, 0.0f, 0.0f);
			side.x = to.y;
			side.y = 0.0f - to.x;
			float lvl = bi::atan2 (qbi::fabs (a.z), qbi::vlen (flat)) * 57.2957802f;
			float off = bi::atan2 (qbi::fabs (qdot (flat, side)), qbi::fabs (qdot (flat, to))) * 57.2957802f;
			float blocks = qc::VR_PoseParries (self) ? qc::VR_Parry_Blocks (self, hand, to) : 0.0f;
			bi::dprint (qstr::parry_probe_hand);
			bi::dprint (bi::ftos (hand));
			bi::dprint (qstr::weapon);
			bi::dprint (bi::ftos ((self->weapon * (hand != qk::cVR_OffHand)) + (self->weapon2 * (hand == qk::cVR_OffHand))));
			bi::dprint (qstr::off_level);
			bi::dprint (bi::ftos (lvl));
			bi::dprint (qstr::off_the_attacker_s_line);
			bi::dprint (bi::ftos (off));
			bi::dprint (qstr::ahead);
			bi::dprint (bi::ftos (qdot (G->vr_parry_end - self->origin, to)));
			bi::dprint (Str (blocks != 0.0f ? qstr::parries.id () : qstr::no_parry.id ()));
			game::dprint (Str (!((!(float)((int)self->vrbits0 & (int)qk::QVR_VRBITS0_2H_AIMING)) != 0.0f)
			                       ? qstr::two_hands.id ()
			                       : qstr::empty.id ()),
			              qstr::health,
			              self->health);
			glm::vec3 u = qbi::normalize (a);
			bi::dprint (qstr::along_ahead_left_up);
			bi::dprint (bi::ftos (qdot (u, to)));
			bi::dprint (qstr::space);
			bi::dprint (bi::ftos (qdot (u, side) * -1.0f));
			bi::dprint (qstr::space);
			bi::dprint (bi::ftos (u.z));
			bi::dprint (qstr::nl);
		}
		hand = hand + 1.0f;
	}
}

// combat.qc:2566
float VR_Parry_ArmsCrossed (Ent p, glm::vec3 toAttacker)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Parry_ArmsCrossed);
	glm::vec3 right;
	// if(!cvar_hget(cvarh_vr_parry_unarmed) || !VRIsHandWeaponless(p, cVR_MainHand) || !VRIsHandWeaponless(p, cVR_OffHand))
	if (!qbi::cvar_hget (G->cvarh_vr_parry_unarmed) || !((E (p)->weapon + (E (p)->weapon2 * 0.0f)) == 0.0f) ||
	    !(((E (p)->weapon * 0.0f) + E (p)->weapon2) == 0.0f))
	{
		return 0.0f;
	}
	// vector m = VRGetEntHandPos(p, cVR_MainHand) - p.origin;
	glm::vec3 m = ((E (p)->handpos * 1.0f) + (E (p)->offhandpos * 0.0f)) - E (p)->origin;
	// vector o = VRGetEntHandPos(p, cVR_OffHand) - p.origin;
	glm::vec3 o = ((E (p)->handpos * 0.0f) + (E (p)->offhandpos * 1.0f)) - E (p)->origin;
	if (qbi::vlen (m - o) > 16.0f)
	{
		return 0.0f;
	}
	float i = 0.0f;
	while (frame.turn () && (i < 2.0f))
	{
		glm::vec3 rel = i == 0.0f ? m : o;
		float ahead = qdot (rel, toAttacker);
		if ((ahead < 2.0f) || (ahead > 40.0f) || (rel.z < -4.0f) || (rel.z > 50.0f))
		{
			return 0.0f;
		}
		i = i + 1.0f;
	}
	right.x = toAttacker.y;
	right.y = 0.0f - toAttacker.x;
	right.z = 0.0f;
	return (qdot (m, right) - qdot (o, right)) < -1.0f;
}

// combat.qc:2602
float VR_Parry_Guard (Ent p, float hand, glm::vec3 xForward)
{
	const FnFrame frame (fnum::VR_Parry_Guard);
	return qc::VR_Parry_Blocks (p, hand, xForward);
}

// combat.qc:2627
void VR_Parry_Hold (Ent m)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Parry_Hold);
	float ternary;
	m.set (&qfields::think, game::Fn (fnum::VR_Parry_Recover));
	float rocking = (E (m)->vr_parry_frames >= 2.0f) && (E (m)->vr_parry_step >= (E (m)->vr_parry_frames - 1.0f));
	if (rocking != 0.0f)
	{
		ternary = qk::VR_PARRY_ROCK;
	}
	else
	{
		ternary = 0.100000001f;
	}
	m.set (&qfields::nextthink, qbi::min_ (E (m)->vr_parry_stagger_until, G->time + ternary));
}

// combat.qc:2635
void VR_Parry_Unsway (Ent m)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Parry_Unsway);
	if (E (m)->vr_parry_sway != 0.0f)
	{
		QSETF (m, fld::angles_x, 92593, 0.0f);
		QSETF (m, fld::angles_z, 92595, 0.0f);
		m.set (&qfields::vr_parry_sway, 0.0f);
	}
}

// combat.qc:2647
void VR_Parry_Pose (Ent m)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Parry_Pose);
	float n = E (m)->vr_parry_frames;
	if (n >= 2.0f)
	{
		float s = E (m)->vr_parry_step + 1.0f;
		m.set (&qfields::vr_parry_step, s);
		float t0 = E (m)->vr_parry_frame0;
		m.set (&qfields::frame, t0 + (s < n ? s : (n - 2.0f) + (float)((int)(s - n) & (int)1.0f)));
	}
	if (E (m)->vr_parry_sway != 0.0f)
	{
		float t = G->time - E (m)->vr_parry_stagger_start;
		QSETF (m, fld::angles_z, 92628, E (m)->vr_parry_sway * qbi::sin (t * 6.9000001f));
		QSETF (m, fld::angles_x, 92636, (E (m)->vr_parry_sway * 0.600000024f) * qbi::sin ((t * 4.4000001f) + 1.29999995f));
	}
}

// combat.qc:2668
float VR_Leap_BlowEnded (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Leap_BlowEnded);
	return (self->health <= 0.0f) || (self->vr_parry_stagger_until > G->time);
}

// combat.qc:2673
void VR_Parry_Recover ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Parry_Recover);
	if ((E (G->self)->health <= 0.0f) || E (G->self)->vr_knockdown)
	{
		return;
	}
	if (G->time < E (G->self)->vr_parry_stagger_until)
	{
		qc::VR_Parry_Pose (G->self);
		qc::VR_Parry_Hold (G->self);
		return;
	}
	qc::VR_Parry_Unsway (G->self);
	game::self ().set (&qfields::vr_parry_stagger_until, 0.0f);
	game::self ().set (&qfields::vr_melee_begun, 0.0f);
	game::self ().set (&qfields::attack_state, qk::AS_STRAIGHT);
	bi::dprint (bi::sprintf (qstr::parry_interrupt_s_recovered_its_pose,
	                         E (G->self)->classname.bits (),
	                         G->time - E (G->self)->vr_parry_stagger_start));
	QCALLD (E (G->self)->th_run);
}

// combat.qc:2718
float VR_Parry_TimingShare ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Parry_TimingShare);
	// float() VR_Parry_TimingShare = { return 1 - min(1, max(0, vr_parry_timing_cut)); };
	return 1.0f - qbi::min_ (1.0f, qbi::max_ (0.0f, G->vr_parry_timing_cut));
}

// combat.qc:2728
float VR_Poise (Ent m)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Poise);
	return bi::monstergroupget (m, qk::MGP_POISE);
}

// combat.qc:2735
float VR_Poise_Factor (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Poise_Factor);
	float k = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_poise_chances));
	float poise = qc::VR_Poise (e);
	if (poise < 0.0f)
	{
		poise = qk::VR_POISE_OFF;
	}
	if ((k > 0.0f) && (poise > 1.0f))
	{
		return bi::pow (poise, 0.0f - k);
	}
	return 1.0f;
}

// combat.qc:2748
void VR_Parry_GuardFrame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Parry_GuardFrame);
	const Ent self = game::self ();
	float t0 = qbi::cvar_hget (G->cvarh_vr_parry);
	if (t0 != 0.0f)
	{
		F (OFS_RETURN) = qc::VR_HandLinesKept (G->self);
	}
	if (t0 && F (OFS_RETURN))
	{
		// (a directional parry's timing: vr_dirparry.qc VR_DRP_BecameValid; a bot's swing's line)
		qc::VR_DRP_HandLines (G->self);
	}
	if ((!qbi::cvar_hget (G->cvarh_vr_parry) || !qbi::cvar_hget (G->cvarh_vr_parry_balance)) ||
	    !(!(!(float)((int)self->vrbits0 & (int)qk::QVR_VRBITS0_HANDSTRACKED))))
	{
		self.set (&qfields::vr_guard_up_m, 0.0f);
		self.set (&qfields::vr_guard_up_o, 0.0f);
		self.set (&qfields::vr_guard_up_x, 0.0f);
		return;
	}
	float yaw = self->v_viewangle.y * 0.0174532998f;
	glm::vec3 fwd = (glm::vec3 (1.0f, 0.0f, 0.0f) * qbi::cos (yaw)) + (glm::vec3 (0.0f, 1.0f, 0.0f) * qbi::sin (yaw));
	glm::vec3 oldForward = G->v_forward;
	glm::vec3 oldRight = G->v_right;
	glm::vec3 oldUp = G->v_up;
	const bool poseParries = qc::VR_PoseParries (self); // (flatparry: a flat guard is up from its key, not its pose)
	float up = poseParries ? qc::VR_Parry_Guard (G->self, qk::cVR_MainHand, fwd) : 0.0f;
	self.set (&qfields::vr_guard_up_m, !QI (up) ? 0.0f : (self->vr_guard_up_m != 0.0f ? self->vr_guard_up_m : G->time));
	up = poseParries ? qc::VR_Parry_Guard (G->self, qk::cVR_OffHand, fwd) : 0.0f;
	self.set (&qfields::vr_guard_up_o, !QI (up) ? 0.0f : (self->vr_guard_up_o != 0.0f ? self->vr_guard_up_o : G->time));
	up = poseParries ? qc::VR_Parry_ArmsCrossed (G->self, fwd) : 0.0f;
	self.set (&qfields::vr_guard_up_x, !QI (up) ? 0.0f : (self->vr_guard_up_x != 0.0f ? self->vr_guard_up_x : G->time));
	G->v_forward = oldForward;
	G->v_right = oldRight;
	G->v_up = oldUp;
}

// combat.qc:2778
float VR_Parry_Strength (Ent p, float hand, float xCrossed)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Parry_Strength);
	float t17 = F (77533); // (read before written on a path: the VM's slot)
	float tool, twoHands, ternary, ternary_77513, t16;
	int ternary_77512;
	// (a test's: 1 bare, 2 one hand, 3 two)
	float f = G->vr_parry_test_force - (10.0f * qbi::floor (G->vr_parry_test_force / 10.0f));
	if (xCrossed != 0.0f)
	{
		tool = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_parry_tool_hand));
		twoHands = 1.0f;
	}
	else
	{
		if ((((E (p)->weapon * (hand != qk::cVR_OffHand)) + (E (p)->weapon2 * (hand == qk::cVR_OffHand))) == 0.0f) != 0.0f)
		{
			ternary = 0.0f;
		}
		else
		{
			float t11 = (E (p)->weapon * (hand != qk::cVR_OffHand)) + (E (p)->weapon2 * (hand == qk::cVR_OffHand));
			ternary = qbi::min_ (1.0f,
			                     qbi::max_ (0.0f,
			                                bi::weaponheft (Str (QI (
			                                    qc::WeaponIdToModel (t11,
			                                                         (E (p)->weaponflags * (hand != qk::cVR_OffHand)) +
			                                                             (E (p)->weaponflags2 * (hand == qk::cVR_OffHand)))
			                                        .bits ())))));
		}
		float heft = ternary;
		float light = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_parry_tool_weapon));
		tool = light + ((qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_parry_tool_heavy)) - light) * heft);
		int ternary_77508 = G->vr_parry_test_force != 0.0f
		                        ? QI (f == 3.0f)
		                        : QI (!(!(float)((int)E (p)->vrbits0 & (int)qk::QVR_VRBITS0_2H_AIMING)));
		twoHands = QF (ternary_77508);
	}
	float since = xCrossed != 0.0f ? E (p)->vr_guard_up_x
	                               : (hand == qk::VR_HAND_FIELD ? E (p)->vr_guard_up_m : E (p)->vr_guard_up_o);
	if (G->vr_parry_test_force != 0.0f)
	{
		ternary_77512 = QI (G->vr_parry_test_force >= 10.0f);
	}
	else
	{
		if (G->vr_parry_dir_timed >= 0.0f)
		{
			ternary_77513 = G->vr_parry_dir_timed;
		}
		else
		{
			t16 = since > 0.0f;
			if (QI (t16))
			{
				t17 = G->time - since;
				t17 = t17 <= qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_parry_timed_window));
			}
			ternary_77513 = t16 && t17;
		}
		ternary_77512 = QI (ternary_77513);
	}
	G->vr_parry_welltimed = QF (ternary_77512);
	t16 = tool * (twoHands != 0.0f ? qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_parry_grip_2h)) : 1.0f);
	return t16 * (G->vr_parry_welltimed != 0.0f ? qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_parry_timed)) : 1.0f);
}

// combat.qc:2808
void VR_Parry_InterruptFor (Ent m, Ent p, float xStagger)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Parry_InterruptFor);
	if (((E (m)->health <= 0.0f) || E (m)->vr_knockdown || E (m)->vr_dummy_striking) || !(E (m)->th_run))
	{
		return;
	}
	// (an elite back sooner: vr_elite_recover)
	float stagger = xStagger / qc::VR_Attr_Mult (m, qk::VR_ATTR_ST_RECOVER);
	// (parry balance's flinch: VR_Parry_Interrupt)
	float ragdollOk = !G->vr_parry_noragdoll;
	QSETF (m, fld::vr_parry_stagger_until, 92966, G->time + stagger);
	G->vr_parry_last_stagger = stagger;
	m.set (&qfields::attack_finished, qbi::max_ (E (m)->attack_finished, E (m)->vr_parry_stagger_until));
	m.set (&qfields::attack_state, qk::AS_STRAIGHT);
	m.set (&qfields::vr_melee_begun, 0.0f);
	int oldSelf = G->self.ofs ();
	G->self = m;
	if (QCPP_SEQ (E (m)->classname, qstr::monster_demon1) || QCPP_SEQ (E (m)->classname, qstr::monster_dog) ||
	    QCPP_SEQ (E (m)->classname, qstr::monster_tarbaby))
	{
		m.set (&qfields::touch, game::Fn (fnum::SUB_Null));
		m.set (&qfields::movetype, qk::MOVETYPE_STEP);
	}
	float ragged = 0.0f;
	float t0 = ragdollOk != 0.0f;
	if (QI (t0))
	{
		t0 = QCPP_SNE (E (m)->classname, qstr::monster_dragon);
	}
	if (ragdollOk && t0)
	{
		ragged = qc::VR_Parry_Ragdoll (m, p, stagger);
	}
	G->vr_parry_rag_nofall = 0.0f;
	if (ragged != 0.0f)
	{
		G->self = Ent (oldSelf);
		bi::dprint (bi::sprintf (qstr::parry_interrupt_s_staggered_2f_s, E (m)->classname.bits (), stagger));
		return;
	}
	m.set (&qfields::vr_parry_frames, 0.0f);
	m.set (&qfields::vr_parry_step, 0.0f);
	m.set (&qfields::vr_parry_stagger_start, G->time);
	float frameBefore = E (m)->frame;
	if (QCPP_SEQ (E (m)->classname, qstr::monster_dragon))
	{
		qc::VR_Dragon_ParryInterrupt (game::self ());
	}
	else
	{
		if ((E (m)->th_pain.bits () || E (m)->vr_ad_mon) && QCPP_SNE (E (m)->classname, qstr::monster_tarbaby) &&
		    QCPP_SNE (E (m)->classname, qstr::monster_morph))
		{
			m.set (&qfields::pain_finished, 0.0f);
			if (qc::VR_AD_Code (m) != 0.0f)
			{
				// AD support: AD's pain function (vr_ad_monsters.qc)
				qc::VR_AD_Pain (m, p, 1000.0f, 0.0f);
			}
			else
			{
				QCALLD (E (m)->th_pain, p, 1000.0f);
			}
			if (E (m)->frame != frameBefore)
			{
				m.set (&qfields::vr_parry_frame0, E (m)->frame);
				m.set (&qfields::vr_parry_frames,
				       qbi::floor (qbi::min_ (4.0f, qbi::max_ (1.0f, qbi::cvar_hget (G->cvarh_vr_parry_stagger_frames)))));
			}
		}
	}
	qc::VR_Parry_Unsway (m);
	if (QI (QCPP_SNE (E (m)->classname, qstr::monster_dragon)))
	{
		m.set (&qfields::vr_parry_sway,
		       qbi::min_ (15.0f, qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_parry_stagger_sway))));
	}
	qc::VR_Parry_Hold (m);
	G->self = Ent (oldSelf);
	float ternary = E (m)->vr_parry_frames != 0.0f ? E (m)->vr_parry_frame0 : E (m)->frame;
	bi::dprint (bi::sprintf (qstr::parry_interrupt_s_staggered_2f_s_2,
	                         E (m)->classname.bits (),
	                         stagger,
	                         E (m)->vr_parry_frames,
	                         ternary,
	                         frameBefore,
	                         E (m)->vr_parry_sway));
}

// combat.qc:2886
void VR_Parry_Interrupt (Ent m, Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Parry_Interrupt);
	if ((E (m)->health <= 0.0f) || E (m)->vr_knockdown || E (m)->vr_dummy_striking || !(E (m)->th_run))
	{
		return;
	}
	float stagger = qbi::min_ (3.0f, qbi::max_ (0.100000001f, qbi::cvar_hget (G->cvarh_vr_parry_stagger)));
	float ragdollOk = 1.0f;
	G->vr_parry_rag_nofall = 0.0f;
	if (qbi::cvar_hget (G->cvarh_vr_parry_balance) != 0.0f)
	{
		float poise = qc::VR_Poise (m);
		float ratio = poise < 0.0f ? 0.0f : G->vr_parry_strength / qbi::max_ (0.0500000007f, poise);
		int how = qstr::empty.id ();
		if ((poise < 0.0f) || (ratio < qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_parry_block_below))))
		{
			int ternary_77507 = G->vr_parry_welltimed != 0.0f ? qstr::well_timed.id () : qstr::empty.id ();
			int ternary_77508 = poise < 0.0f ? qstr::off.id () : bi::ftos (poise).id ();
			bi::dprint (bi::sprintf (qstr::parry_outcome_s_strength_2f_s,
			                         E (m)->classname.bits (),
			                         G->vr_parry_strength,
			                         ternary_77507,
			                         ternary_77508,
			                         ratio));
			return;
		}
		float lo = qbi::max_ (0.100000001f, qbi::cvar_hget (G->cvarh_vr_parry_stagger_min));
		float hi = qbi::max_ (lo, qbi::cvar_hget (G->cvarh_vr_parry_stagger_max));
		float flinch = qbi::min_ (3.0f, qbi::max_ (0.100000001f, qbi::cvar_hget (G->cvarh_vr_parry_flinch)));
		if (ratio < 1.0f)
		{
			stagger = flinch;
			ragdollOk = 0.0f;
			how = qstr::flinch.id ();
		}
		else if (ratio <= 2.0f)
		{
			stagger = lo + ((hi - lo) * (ratio - 1.0f));
			G->vr_parry_rag_nofall = 1.0f;
			how = qstr::stagger.id ();
		}
		else
		{
			stagger = hi + ((qbi::max_ (hi, qbi::cvar_hget (G->cvarh_vr_parry_stagger_heavy)) - hi) *
			                qbi::min_ (1.0f, ratio - 2.0f));
			how = qstr::heavy_stagger.id ();
		}
		float window = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_parry_repeat_window));
		m.set (&qfields::vr_parry_rep_n,
		       E (m)->vr_parry_rep_time > 0.0f && (G->time - E (m)->vr_parry_rep_time) < window
		           ? E (m)->vr_parry_rep_n + 1.0f
		           : 0.0f);
		m.set (&qfields::vr_parry_rep_time, G->time);
		float t92 = qbi::min_ (1.0f, qbi::max_ (0.0500000007f, qbi::cvar_hget (G->cvarh_vr_parry_repeat)));
		float shorter = bi::pow (t92, E (m)->vr_parry_rep_n * qbi::max_ (1.0f, poise));
		float t0 = stagger * shorter;
		stagger = qbi::min_ (3.0f, qbi::max_ (0.100000001f, t0 * qc::VR_Parry_TimingShare ()));
		if (ragdollOk && (stagger < flinch))
		{
			// (cut that short, a flinch)
			ragdollOk = 0.0f;
		}
		// (sprintf: 8 arguments at most)
		bi::dprint (bi::sprintf (qstr::parry_outcome_s_strength_2f_s_2,
		                         E (m)->classname.bits (),
		                         G->vr_parry_strength,
		                         G->vr_parry_welltimed != 0.0f ? qstr::well_timed.id () : qstr::empty.id (),
		                         poise,
		                         ratio));
		int ternary_77516 = ragdollOk != 0.0f ? qstr::empty.id () : qstr::no_ragdoll.id ();
		float t93 = qc::VR_Parry_TimingShare ();
		bi::dprint (bi::sprintf (qstr::s_2f_s_s_repeat_g, how, stagger, ternary_77516, E (m)->vr_parry_rep_n, shorter, t93));
	}
	else
	{
		stagger = qbi::max_ (0.100000001f, stagger * qc::VR_Parry_TimingShare ());
	}
	G->vr_parry_noragdoll = !ragdollOk;
	qc::VR_Parry_InterruptFor (m, p, stagger);
	G->vr_parry_noragdoll = 0.0f;
	G->vr_parry_rag_nofall = 0.0f;
}

// combat.qc:2956
float VR_Parry_HandFor (Ent targ, glm::vec3 to)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Parry_HandFor);
	if (!qc::VR_PoseParries (targ))
	{
		return -1.0f;
	}
	const SelfScope selfScope (targ);
	float h = -1.0f;
	if (qc::VR_Parry_Blocks (targ, qk::cVR_MainHand, to) != 0.0f)
	{
		h = qk::cVR_MainHand;
	}
	else
	{
		if (qc::VR_Parry_Blocks (targ, qk::cVR_OffHand, to) != 0.0f)
		{
			h = qk::cVR_OffHand;
		}
	}
	return h;
}

// combat.qc:2980
float VR_Parry_FlatGuard (Ent p, glm::vec3 to)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Parry_FlatGuard);
	float h = qc::VR_FlatGuardHand (p);
	float cone = qbi::cvar_hget (G->cvarh_vr_flat_parry_cone);
	if (((h < 0.0f) || (cone <= 0.0f)) ||
	    ((E (p)->weapon * (h != qk::cVR_OffHand)) + (E (p)->weapon2 * (h == qk::cVR_OffHand))) == 0.0f)
	{
		return -1.0f;
	}
	bi::vectoyaw (to);
	float off = qbi::fabs (bi::anglemod ((F (OFS_RETURN) - E (p)->v_viewangle.y) + 180.0f) - 180.0f);
	if (off > qbi::min_ (180.0f, cone * 0.5f))
	{
		bi::dprint (bi::sprintf (qstr::parry_flat_guard_the_blow_from, qbi::rint (off), cone));
		return -1.0f;
	}
	{
		const SelfScope selfScope (p);
		glm::vec3 ternary = qc::VR_Parry_WeaponLine (p, h) != 0.0f
		                        ? (G->vr_parry_butt + G->vr_parry_end) * 0.5f
		                        : (E (p)->handpos * float (h != qk::cVR_OffHand)) +
		                              (E (p)->offhandpos * float (h == qk::cVR_OffHand));
		G->vr_parry_at = ternary;
	}
	bi::dprint (bi::sprintf (qstr::parry_flat_guard_hand_g_the, h, qbi::rint (off)));
	return h;
}

// combat.qc:3009
float VR_Parry_FlatFists (Ent p, glm::vec3 to)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Parry_FlatFists);
	float cone = qbi::cvar_hget (G->cvarh_vr_flat_fist_guard_cone);
	if (cone <= 0.0f || !qc::VR_FlatFistGuard (p))
	{
		return 0.0f;
	}
	bi::vectoyaw (to);
	float off = qbi::fabs (bi::anglemod ((F (OFS_RETURN) - E (p)->v_viewangle.y) + 180.0f) - 180.0f);
	if (off > qbi::min_ (180.0f, cone * 0.5f))
	{
		bi::dprint (bi::sprintf (qstr::parry_flat_fists_the_blow_from, qbi::rint (off), cone));
		return 0.0f;
	}
	bi::dprint (bi::sprintf (qstr::parry_flat_fists_crossed_arms_the, qbi::rint (off)));
	return 1.0f;
}

// combat.qc:3028
float VR_Parry (Ent targ, Ent inflictor, Ent attacker, float damage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Parry);
	float t1 = F (77577); // (read before written on a path: the VM's slot)
	float t2 = F (77578); // (read before written on a path: the VM's slot)
	float t3 = F (77579); // (read before written on a path: the VM's slot)
	float pvp, pvpLine, ternary, hand, pdHand, pdGap, drp, baked, flatGuard, flatFists, ternary_77525, lc, fromYaw,
	    armsCrossed, armsCut, ternary_77530, armsPush, ternary_77532, forced, ternary_77534, ternary_77535,
	    ternary_77536, ternary_77537, ternary_77538, quiet, cooldown, sameAttack, ternary_77543, pushE, ternary_77546,
	    liftE, ternary_77548, pushK, pushP, ternary_77551, ternary_77553, cut, ternary_77558, ternary_77559, armsIn,
	    twoHanded, other, pushT, knocked, ternary_77574, ternary_77575, t0, t8, t9, t12, t14, t15, t19, t20, t25, t29;
	int ternary_77542, ternary_77552, oldSelf, ternary_77570, ternary_77571, ternary_77573;
	glm::vec3 to, oldForward, oldRight, oldUp, ternary_77554, at, v6, v12, v13, v15;
	G->vr_parried = 0.0f;
	t0 = inflictor == attacker;
	if (QI (t0))
	{
		t1 = (float)((int)E (attacker)->flags & (int)qk::FL_MONSTER);
	}
	if ((t0 && t1) && E (attacker)->vr_parry_stagger_until > G->time)
	{
		bi::dprint (bi::sprintf (qstr::parry_interrupt_s_remaining_melee_hit, E (attacker)->classname.bits ()));
		return 0.0f;
	}
	t0 = G->vr_parry_pvp != 0.0f;
	if (QI (t0))
	{
		t0 = (float)((int)E (attacker)->flags & (int)qk::FL_CLIENT);
	}
	t1 = attacker != targ;
	pvp = (G->vr_parry_pvp && t0) && t1;
	G->vr_drp_pvp = 0.0f;
	pvpLine = 0.0f;
	if (pvp && (inflictor == attacker))
	{
		pvpLine = qc::VR_DRP_PvpApplies (attacker, G->vr_melee_blowhand);
	}
	t0 = inflictor != attacker;
	if (!QI (t0))
	{
		t1 = !pvp;
		if (QI (t1))
		{
			t2 = !(float)((int)E (attacker)->flags & (int)qk::FL_MONSTER);
			if (!QI (t2))
			{
				t3 = !qc::VR_Parry_MeleeMonster (attacker);
			}
			t2 = t2 || t3;
		}
		t1 = t1 && t2;
	}
	t0 = t0 || t1;
	// (a bot's guard too)
	t1 = damage <= 0.0f;
	t0 = t0 || t1;
	if (!QI (t0))
	{
		t1 = !qbi::cvar_hget (G->cvarh_vr_parry);
	}
	t0 = t0 || t1;
	if (!QI (t0))
	{
		t1 = QCPP_SNE (E (targ)->classname, qstr::player);
	}
	if ((t0 || t1) || !qc::VR_HandLinesKept (targ))
	{
		return damage;
	}
	to = E (attacker)->origin - E (targ)->origin;
	to.z = 0.0f;
	t0 = qbi::vlen (to);
	t1 = qc::VR_IsShambler (attacker) != 0.0f;
	if (QI (t1))
	{
		ternary = 110.0f;
	}
	else
	{
		ternary = 150.0f;
	}
	t0 = t0 > qc::VR_Parry_Range (attacker, ternary);
	if (QI (t0))
	{
		return damage;
	}
	to = qbi::normalize (to);
	oldForward = G->v_forward;
	oldRight = G->v_right;
	oldUp = G->v_up;
	hand = -1.0f;
	// a blow that landed on your weapon (VR_PD_Blow): its hand, its gap
	pdHand = -1.0f;
	pdGap = 999.0f;
	// (a player's fist: the guard's)
	t0 = pvpLine != 0.0f;
	if (!QI (t0))
	{
		t0 = !pvp;
		if (QI (t0))
		{
			t1 = (G->vr_drp_release || G->vr_drp_forced) || qc::VR_DRP_Applies (attacker);
		}
		t0 = t0 && t1;
	}
	drp = pvpLine || t0;
	t0 = drp != 0.0f;
	if (QI (t0))
	{
		t0 = !E (attacker)->vr_ag;
	}
	baked = (drp && t0) && (!pvpLine);
	G->vr_drp_cut = 0.0f;
	flatGuard = 0.0f;
	// (the crossed-arms guard of flat play's empty hands: VR_Parry_FlatFists)
	flatFists = 0.0f;
	if (drp != 0.0f)
	{
		F (OFS_RETURN) = qc::VR_DRP_Done (attacker);
	}
	if ((drp && F (OFS_RETURN)) && (!G->vr_drp_forced))
	{
		if (!QI (baked))
		{
			bi::dprint (bi::sprintf (qstr::dirparry_s_s_swing_already_stopped, E (attacker)->classname.bits ()));
			return 0.0f;
		}
		hand = E (attacker)->vr_drp_by;
		G->vr_parry_at = (E (targ)->handpos * float (hand != qk::cVR_OffHand)) +
		                 (E (targ)->offhandpos * float (hand == qk::cVR_OffHand));
	}
	else
	{
		t1 = !G->vr_parry_test_force;
		if (QI (t1))
		{
			t2 = qc::VR_Parry_FlatGuard (targ, to) >= 0.0f;
		}
		if (t1 && t2)
		{
			flatGuard = 1.0f;
			hand = qc::VR_FlatGuardHand (targ);
		}
		else
		{
			t1 = !G->vr_parry_test_force;
			if (QI (t1))
			{
				F (OFS_RETURN) = qc::VR_Parry_FlatFists (targ, to);
			}
			if (t1 && F (OFS_RETURN))
			{
				// (no hand: the crossed arms, below)
				flatFists = 1.0f;
			}
			else
			{
				if (drp != 0.0f)
				{
					hand = qc::VR_DRP_Blow (targ, attacker, damage);
					// (landed: its reading's weapon met, not across: vr_playerdisarm.qc)
					if (hand < 0.0f)
					{
						ternary_77525 = G->vr_drp_hand;
					}
					else
					{
						ternary_77525 = -1.0f;
					}
					pdHand = ternary_77525;
					pdGap = G->vr_drp_gap;
					if (!(G->vr_drp_deferred != 0.0f))
						goto s93663;
					G->v_forward = oldForward;
					G->v_right = oldRight;
					G->v_up = oldUp;
					// (held back: its blade followed on, VR_DRP_Frame, VR_DRP_HeldThink)
					return 0.0f;
				}
				G->vr_parry_from = E (attacker)->origin;
				lc = bi::lagcompbegin (attacker);
				hand = qc::VR_Parry_HandFor (targ, to);
				if (lc != 0.0f)
				{
					bi::lagcompend ();
				}
			}
		}
	}
s93663:
	t2 = !flatFists;
	if ((hand < 0.0f) && t2)
	{
		bi::vectoyaw (to);
		fromYaw = bi::anglemod ((F (OFS_RETURN) - E (targ)->v_viewangle.y) + 180.0f) - 180.0f;
		bi::dprint (qstr::parry_none);
		bi::dprint (E (attacker)->classname);
		bi::dprint (qstr::at);
		bi::dprint (bi::ftos (qbi::rint (fromYaw)));
		bi::dprint (qstr::degrees);
		bi::dprint (bi::ftos (qbi::rint (qbi::vlen (E (attacker)->origin - E (targ)->origin))));
		bi::dprint (qstr::units_nl);
	}
	G->vr_parry_from = glm::vec3 (0.0f, 0.0f, 0.0f);
	armsCrossed = 0.0f;
	if (hand < 0.0f)
	{
		if (!(flatFists != 0.0f))
		{
			F (OFS_RETURN) = qc::VR_PoseParries (targ) ? qc::VR_Parry_ArmsCrossed (targ, to) : 0.0f;
		}
		armsCrossed = flatFists || F (OFS_RETURN);
	}
	if (flatFists != 0.0f)
	{
		t1 = qbi::cvar_hget (G->cvarh_vr_flat_fist_guard_reduction);
		ternary_77530 = t1;
	}
	else
	{
		ternary_77530 = qbi::cvar_hget (G->cvarh_vr_parry_unarmed_reduction);
	}
	armsCut = ternary_77530;
	if (flatFists != 0.0f)
	{
		t1 = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_flat_fist_guard_push));
		ternary_77532 = t1;
	}
	else
	{
		ternary_77532 = 1.0f;
	}
	armsPush = ternary_77532;
	if (G->vr_parry_test_force != 0.0f)
	{
		t1 = 10.0f * qbi::floor (G->vr_parry_test_force / 10.0f);
		forced = G->vr_parry_test_force - t1;
		armsCrossed = forced == 1.0f;
		// hand = forced == 1 ? -1 : cVR_MainHand;
		if (forced == 1.0f)
		{
			ternary_77534 = -1.0f;
		}
		else
		{
			ternary_77534 = 1.0f;
		}
		hand = ternary_77534;
		// vr_parry_at = VRGetEntHandPos(targ, cVR_MainHand);
		G->vr_parry_at = (E (targ)->handpos * 1.0f) + (E (targ)->offhandpos * 0.0f);
	}
	G->vr_parry_strength = 0.0f;
	G->vr_parry_welltimed = 0.0f;
	if ((hand >= 0.0f) || armsCrossed)
	{
		t1 = (drp && (!flatGuard)) && (hand >= 0.0f);
		if (t1 && (!armsCrossed))
		{
			if (baked != 0.0f)
			{
				ternary_77535 = E (attacker)->vr_drp_timed;
			}
			else
			{
				ternary_77535 = G->vr_drp_ag_timed;
			}
			ternary_77536 = ternary_77535;
		}
		else
		{
			ternary_77536 = -1.0f;
		}
		G->vr_parry_dir_timed = ternary_77536;
		G->vr_parry_strength = qc::VR_Parry_Strength (targ, hand, armsCrossed);
		t2 = !G->vr_parry_test_force;
		if ((G->vr_parry_dir_timed >= 0.0f) && t2)
		{
			if (baked != 0.0f)
			{
				ternary_77537 = E (attacker)->vr_drp_timing;
			}
			else
			{
				ternary_77537 = G->vr_drp_ag_timing;
			}
			ternary_77538 = 1.0f - ternary_77537;
		}
		else
		{
			ternary_77538 = 0.0f;
		}
		G->vr_parry_timing_cut = ternary_77538;
	}
	quiet = 0.0f;
	if ((hand >= 0.0f) || armsCrossed)
	{
		cooldown = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_parry_cooldown));
		t1 = cooldown > 0.0f && qbi::cvar_hget (G->cvarh_vr_parry_cooldown_attack);
		if (QI (t1))
		{
			t2 = E (attacker)->vr_melee_begun > 0.0f;
		}
		t1 = t1 && t2;
		if (QI (t1))
		{
			t2 = (G->time - E (attacker)->vr_melee_begun) < 2.0f;
		}
		t1 = t1 && t2;
		if (QI (t1))
		{
			t2 = E (attacker)->vr_parry_last >= E (attacker)->vr_melee_begun;
		}
		sameAttack = t1 && t2;
		t1 = cooldown > 0.0f;
		if (QI (t1))
		{
			t2 = E (attacker)->vr_parry_last > 0.0f;
		}
		t1 = t1 && t2;
		if (QI (t1))
		{
			t2 = (G->time - E (attacker)->vr_parry_last) < cooldown;
		}
		quiet = (t1 && t2) || sameAttack;
		if (quiet != 0.0f)
		{
			t1 = G->time - E (attacker)->vr_parry_last;
			if (sameAttack != 0.0f)
			{
				ternary_77542 = qstr::same_attack.id ();
			}
			else
			{
				ternary_77542 = qstr::empty.id ();
			}
			bi::dprint (bi::sprintf (qstr::parry_s_again_2f_s_after, E (attacker)->classname.bits (), t1, ternary_77542));
		}
		attacker.set (&qfields::vr_parry_last, G->time);
	}
	if (quiet != 0.0f)
	{
		if (armsCrossed != 0.0f)
		{
			ternary_77543 = 2.0f;
		}
		else
		{
			ternary_77543 = 1.0f;
		}
		G->vr_parried = ternary_77543;
		{
			const SelfScope selfScope (targ);
			if (armsCrossed != 0.0f)
			{
				bi::haptic (qk::cVR_MainHand, 0.0f, 0.300000012f, 60.0f, 1.0f);
				bi::haptic (qk::cVR_OffHand, 0.0f, 0.300000012f, 60.0f, 1.0f);
				bi::handimpact (qk::cVR_MainHand, 4.0f, to * -1.0f);
				bi::handimpact (qk::cVR_OffHand, 4.0f, to * -1.0f);
			}
			else
			{
				bi::haptic (hand, 0.0f, 0.300000012f, 90.0f, 1.0f);
				bi::handimpact (hand, 5.0f, to * -1.0f);
				if (!((!(float)((int)E (G->self)->vrbits0 & (int)qk::QVR_VRBITS0_2H_AIMING)) != 0.0f))
				{
					bi::haptic ((0.0f * (hand != qk::cVR_OffHand)) + float (hand == qk::cVR_OffHand),
					            0.0f,
					            0.25f,
					            90.0f,
					            0.800000012f);
					bi::handimpact ((0.0f * (hand != qk::cVR_OffHand)) + (hand == qk::cVR_OffHand), 3.0f, to * -1.0f);
				}
			}
		}
		if (armsCrossed != 0.0f)
		{
			ternary_77546 = 260.0f;
		}
		else
		{
			ternary_77546 = 320.0f;
		}
		pushE = ternary_77546;
		if (armsCrossed != 0.0f)
		{
			ternary_77548 = 90.0f;
		}
		else
		{
			ternary_77548 = 120.0f;
		}
		liftE = ternary_77548;
		t8 = qbi::cvar_hget (G->cvarh_vr_parry_push_enemy);
		pushK = t8 * qc::VR_Parry_TimingShare ();
		qc::VR_Push (attacker, to, pushE * pushK, liftE * pushK);
		// (a shove pushes you its own way: VR_EnemyShove_Hit)
		if (!QI (E (attacker)->vr_eshove_striking))
		{
			if (armsCrossed != 0.0f)
			{
				ternary_77551 = 200.0f * armsPush;
			}
			else
			{
				ternary_77551 = 180.0f;
			}
			pushP = ternary_77551;
			v6 = to * -1.0f;
			t8 = pushP * qbi::cvar_hget (G->cvarh_vr_parry_push_player);
			t9 = 40.0f * qbi::cvar_hget (G->cvarh_vr_parry_push_player);
			qc::VR_Push (targ, v6, t8, t9);
		}
		if (armsCrossed != 0.0f)
		{
			ternary_77552 = qstr::arms.id ();
		}
		else
		{
			ternary_77552 = qc::VR_Motion_HandSub (hand).id ();
		}
		if (armsCrossed != 0.0f)
		{
			ternary_77553 = -1.0f;
		}
		else
		{
			ternary_77553 = hand;
			// armsCrossed ? VRGetEntHandPos(targ, cVR_MainHand) : vr_parry_at, attacker, "cooldown");
		}
		if (armsCrossed != 0.0f)
		{
			ternary_77554 = (E (targ)->handpos * 1.0f) + (E (targ)->offhandpos * 0.0f);
		}
		else
		{
			ternary_77554 = G->vr_parry_at;
		}
		qc::VR_Motion_Event (qstr::parry, Str (ternary_77552), ternary_77553, damage, ternary_77554, attacker, qstr::cooldown);
		qc::VR_Parry_Interrupt (attacker, targ);
		G->v_forward = oldForward;
		G->v_right = oldRight;
		G->v_up = oldUp;
		if (armsCrossed != 0.0f)
		{
			ternary_77558 = armsCut;
		}
		else
		{
			ternary_77558 = qbi::cvar_hget (G->cvarh_vr_parry_reduction);
		}
		cut = ternary_77558;
		if (drp && (hand >= 0.0f))
		{
			if ((!baked) && (!flatGuard))
			{
				// (its own meeting: sparks there, the clang)
				qc::VR_DRP_Effects (targ, attacker, hand);
			}
			if (baked != 0.0f)
			{
				ternary_77559 = G->cvarh_vr_dirparry_through_monster;
			}
			else
			{
				ternary_77559 = G->cvarh_vr_dirparry_through_armed;
			}
			cut = 1.0f - qbi::cvar_hget (ternary_77559);
		}
		G->vr_parry_timing_cut = 0.0f;
		t8 = 1.0f - qbi::min_ (1.0f, qbi::max_ (0.0f, cut));
		return damage * t8;
	}
	if (armsCrossed != 0.0f)
	{
		{
			const SelfScope selfScope2 (targ);
			qc::VR_SoundVaried (G->self, qk::CHAN_AUTO, qstr::fisthit_wav, 1.0f, qk::ATTN_NORM);
			qc::sound (G->self, qk::CHAN_AUTO, qstr::demon_dland2_wav, 0.5f, qk::ATTN_NORM);
			bi::haptic (qk::cVR_MainHand, 0.0f, 0.300000012f, 60.0f, 1.0f);
			bi::haptic (qk::cVR_OffHand, 0.0f, 0.300000012f, 60.0f, 1.0f);
			bi::handimpact (qk::cVR_MainHand, 4.0f, to * -1.0f);
			bi::handimpact (qk::cVR_OffHand, 4.0f, to * -1.0f);
			// particle2(VRGetHandPos(cVR_MainHand) + to * 4, (to * -1 + '0 0 0.5') * 60, QVR_PARTICLE_PRESET_BULLETPUFF, 12);
			v13 = (E (G->self)->handpos * 1.0f) + (E (G->self)->offhandpos * 0.0f);
			v12 = v13 + (to * 4.0f);
			bi::particle2 (v12, ((to * -1.0f) + glm::vec3 (0.0f, 0.0f, 0.5f)) * 60.0f, 0.0f, 12.0f);
		}
		t8 = 260.0f * qbi::cvar_hget (G->cvarh_vr_parry_push_enemy);
		t9 = 90.0f * qbi::cvar_hget (G->cvarh_vr_parry_push_enemy);
		qc::VR_Push (attacker, to, t8, t9);
		// (a shove pushes you its own way: VR_EnemyShove_Hit)
		if (!QI (E (attacker)->vr_eshove_striking))
		{
			v12 = to * -1.0f;
			t8 = 200.0f * armsPush;
			t8 = t8 * qbi::cvar_hget (G->cvarh_vr_parry_push_player);
			t9 = 40.0f * armsPush;
			t9 = t9 * qbi::cvar_hget (G->cvarh_vr_parry_push_player);
			qc::VR_Push (targ, v12, t8, t9);
		}
		bi::dprint (qstr::parry_2);
		bi::dprint (E (attacker)->classname);
		bi::dprint (qstr::with_crossed_arms_nl);
		// VR_Motion_Event("parry", "arms", -1, damage, VRGetHandPos(cVR_MainHand), attacker, "");
		qc::VR_Motion_Event (qstr::parry,
		                     qstr::arms,
		                     -1.0f,
		                     damage,
		                     (E (G->self)->handpos * 1.0f) + (E (G->self)->offhandpos * 0.0f),
		                     attacker,
		                     qstr::empty);
		G->vr_parried = 2.0f;
		qc::VR_Highlight_Parry (targ, attacker, -1.0f);
		qc::VR_Counter_Open (targ, -1.0f);
		armsIn = damage;
		t8 = 1.0f - qbi::min_ (1.0f, qbi::max_ (0.0f, armsCut));
		damage = damage * t8;
		if (flatFists != 0.0f)
		{
			G->vr_flatfists_parries = G->vr_flatfists_parries + 1.0f;
			// (flatfists_test.sh)
			bi::dprint (bi::sprintf (qstr::flatfists_parry_g_s_damage_g,
			                         G->vr_flatfists_parries,
			                         E (attacker)->classname.bits (),
			                         armsIn,
			                         damage));
		}
	}
	if (hand >= 0.0f)
	{
		oldSelf = G->self.ofs ();
		G->self = targ;
		at = G->vr_parry_at + (to * 4.0f);
		// sound(self, VRGetHandChannel(hand), "vr/parry.wav", ...); // (each player's own volume, applied by his client: vr/vr_ownvolume_wire.hpp)
		t12 = (qk::CHAN_HAND * (hand != qk::cVR_OffHand)) + (qk::CHAN_HAND2 * (hand == qk::cVR_OffHand));
		qc::sound (G->self, t12, qstr::vr_parry_wav, qvr::ownvolume::bashSent, 1.0f + qvr::ownvolume::mark);
		// VR_SoundVaried(self, VRGetHandChannel(hand), "player/axhit2.wav", 0.35 * ..., ATTN_NORM);
		t15 = (qk::CHAN_HAND * (hand != qk::cVR_OffHand)) + (qk::CHAN_HAND2 * (hand == qk::cVR_OffHand));
		t14 = 0.349999994f * qvr::ownvolume::bashSent;
		qc::VR_SoundVaried (G->self, t15, qstr::player_axhit2_wav, t14, qk::ATTN_NORM + qvr::ownvolume::mark);
		if (drp && (!flatGuard))
		{
			// (the sparks where the two weapons met, the clang)
			qc::VR_DRP_Effects (targ, attacker, hand);
		}
		else
		{
			bi::particle2 (at, ((to * -1.0f) + glm::vec3 (0.0f, 0.0f, 0.5f)) * 80.0f, qk::QVR_PARTICLE_PRESET_SPARKS, 24.0f);
		}
		bi::haptic (hand, 0.0f, 0.300000012f, 90.0f, 1.0f);
		bi::handimpact (hand, 5.0f, to * -1.0f);
		twoHanded = !(!(float)((int)E (G->self)->vrbits0 & (int)qk::QVR_VRBITS0_2H_AIMING));
		if (twoHanded != 0.0f)
		{
			other = (0.0f * (hand != qk::cVR_OffHand)) + (hand == qk::cVR_OffHand);
			bi::haptic (other, 0.0f, 0.25f, 90.0f, 0.800000012f);
			bi::handimpact (other, 3.0f, to * -1.0f);
		}
		G->self = Ent (oldSelf);
		t19 = qbi::cvar_hget (G->cvarh_vr_parry_push_enemy);
		pushT = t19 * qc::VR_Parry_TimingShare ();
		qc::VR_Push (attacker, to, 320.0f * pushT, 120.0f * pushT);
		// (a shove pushes you its own way: VR_EnemyShove_Hit)
		if (!QI (E (attacker)->vr_eshove_striking))
		{
			v15 = to * -1.0f;
			t19 = 180.0f * qbi::cvar_hget (G->cvarh_vr_parry_push_player);
			t20 = 40.0f * qbi::cvar_hget (G->cvarh_vr_parry_push_player);
			qc::VR_Push (targ, v15, t19, t20);
		}
		bi::dprint (qstr::parry_2);
		bi::dprint (E (attacker)->classname);
		bi::dprint (qstr::with_hand);
		bi::dprint (bi::ftos (hand));
		if (twoHanded != 0.0f)
		{
			ternary_77570 = qstr::two_hands_nl.id ();
		}
		else
		{
			ternary_77570 = qstr::nl.id ();
		}
		bi::dprint (Str (ternary_77570));
		I (OFS_RETURN) = qc::VR_Motion_HandSub (hand).id ();
		t20 = F (OFS_RETURN);
		if (twoHanded != 0.0f)
		{
			ternary_77571 = qstr::two_hands_2.id ();
		}
		else
		{
			ternary_77571 = qstr::empty.id ();
		}
		qc::VR_Motion_Event (qstr::parry, Str (QI (t20)), hand, damage, G->vr_parry_at, attacker, Str (ternary_77571));
		G->vr_parried = 1.0f;
		if (flatGuard != 0.0f)
		{
			G->vr_flatguard_parries = G->vr_flatguard_parries + 1.0f;
			// (flatparry_test.sh)
			bi::dprint (
			    bi::sprintf (qstr::flatguard_parry_g_s_nl, G->vr_flatguard_parries, E (attacker)->classname.bits ()));
		}
		// VR: an armed grunt's weapon may be knocked out of its hand (vr_armedgrunt_play.qc)
		qc::VR_AG_Parried (attacker, targ);
		knocked = 0.0f;
		t19 = qbi::cvar_hget (G->cvarh_vr_parry_stamina) != 0.0f;
		if (QI (t19))
		{
			knocked = qc::VR_Stamina_Parry (targ, hand, twoHanded);
		}
		else if (!QI (twoHanded))
		{
			F (OFS_RETURN) = qbi::random ();
			t19 = F (OFS_RETURN);
			knocked = t19 < qbi::cvar_hget (G->cvarh_vr_parry_drop_chance);
		}
		if (knocked != 0.0f)
		{
			G->self = targ;
			t25 = (E (G->self)->weapon * (hand != qk::cVR_OffHand)) + (E (G->self)->weapon2 * (hand == qk::cVR_OffHand));
			qc::DropWeaponInHand (game::self (),
			                      G->self,
			                      hand,
			                      t25,
			                      (E (G->self)->weaponflags * (hand != qk::cVR_OffHand)) +
			                          (E (G->self)->weaponflags2 * (hand == qk::cVR_OffHand)));
			t25 = qbi::cvar_hget (G->cvarh_vr_parry_stamina) != 0.0f;
			if (QI (t25))
			{
				ternary_77573 = qstr::exhausted_the_blow_knocks_the_weapon.id ();
			}
			else
			{
				ternary_77573 = qstr::the_blow_knocks_the_weapon_out.id ();
			}
			qc::sprint (G->self, Str (ternary_77573));
			G->self = Ent (oldSelf);
		}
		qc::VR_Highlight_Parry (targ, attacker, hand);
		qc::VR_Counter_Open (targ, hand);
		if (!QI (drp))
		{
			t25 = qbi::cvar_hget (G->cvarh_vr_parry_reduction);
			ternary_77574 = t25;
		}
		else
		{
			if (baked != 0.0f)
			{
				ternary_77575 = G->cvarh_vr_dirparry_through_monster;
			}
			else
			{
				ternary_77575 = G->cvarh_vr_dirparry_through_armed;
			}
			ternary_77574 = 1.0f - qbi::cvar_hget (ternary_77575);
		}
		t25 = 1.0f - qbi::min_ (1.0f, qbi::max_ (0.0f, ternary_77574));
		damage = damage * t25;
	}
	else if ((drp && (!armsCrossed)) && (G->vr_drp_cut > 0.0f))
	{
		// (a partial directional parry: vr_dirparry_partial)
		t25 = 1.0f - qbi::min_ (1.0f, G->vr_drp_cut);
		damage = damage * t25;
	}
	if ((hand < 0.0f) && (!armsCrossed))
	{
		// (sysdmg, A Armed 11: the blow's kind decides the grip's loosening, not who struck)
		qc::VR_PD_Blow (targ, attacker, pdHand, damage, pdGap, drp, VR_Hit_BodyBlow (targ, inflictor, attacker) ? 1.0f : 0.0f);
	}
	if (G->vr_parried != 0.0f)
	{
		qc::VR_Parry_Interrupt (attacker, targ);
		t29 = hand >= 0.0f;
		t25 = (drp && (!baked)) && t29;
		if (QI (t25))
		{
			t29 = E (attacker)->vr_parry_stagger_until <= G->time;
		}
		t25 = t25 && t29;
		if (QI (t25))
		{
			t29 = E (attacker)->health > 0.0f;
		}
		if (t25 && t29)
		{
			G->vr_parry_noragdoll = 1.0f;
			t25 = qbi::cvar_hget (G->cvarh_vr_dirparry_opening);
			t25 = t25 * qc::VR_Parry_TimingShare ();
			F (OFS_RETURN) = qbi::max_ (0.0500000007f, t25);
			F (OFS_RETURN) = qbi::min_ (3.0f, F (OFS_RETURN));
			qc::VR_Parry_InterruptFor (attacker, targ, F (OFS_RETURN));
			G->vr_parry_noragdoll = 0.0f;
		}
	}
	G->vr_parry_timing_cut = 0.0f;
	G->v_forward = oldForward;
	G->v_right = oldRight;
	G->v_up = oldUp;
	return damage;
}

// combat.qc:3387
float T_Damage (Ent targ, Ent inflictor, Ent attacker, float damage)
{
	QVR_TRACY_SCOPE (tracyZone, "game: T_Damage");
	QCPP_VM ();
	const FnFrame frame (fnum::T_Damage);
	if (G->vr_dmg_dealonly != 0.0f)
	{
		G->vr_dmg_dealonly = 0.0f;
		return qc::T_DamageImpl (targ, inflictor, attacker, damage, 1.0f);
	}
	float parried = qc::VR_Parry (targ, inflictor, attacker, damage);
	if (G->vr_parried != 0.0f)
	{
		// (the tests: vr_meleerules_test.qc)
		G->vr_parry_count = G->vr_parry_count + 1.0f;
		G->vr_parry_count_by = attacker;
	}
	float agp = 0.0f;
	float agpPain = 0.0f;
	if (E (targ)->vr_ag && !(float)((int)E (attacker)->flags & (int)qk::FL_CLIENT))
	{
		parried = qc::VR_AGPar_Blow (targ, inflictor, attacker, parried);
		agp = G->vr_agpar_now;
	}
	float corpse = (E (targ)->vr_corpse == 2.0f) || E (targ)->vr_corpse_dying;
	// VR: with Quad, any headshot kill pops (vr_decap.qc)
	float qpop = qc::VR_Decap_QuadArm (targ, inflictor, attacker, parried);
	if (agp != 0.0f)
	{
		agpPain = E (targ)->pain_finished;
		targ.set (&qfields::pain_finished, G->time + 0.100000001f);
	}
	float r = qc::T_DamageImpl (targ, inflictor, attacker, parried, 0.0f);
	if (agp != 0.0f)
	{
		targ.set (&qfields::pain_finished, agpPain);
		G->vr_agpar_now = 0.0f;
	}
	if (qpop != 0.0f)
	{
		qc::VR_Decap_After (targ);
	}
	float t0 = qbi::cvar_hget (G->cvarh_vr_debug_shots);
	float t1 = t0 != 0.0f;
	if (QI (t1))
	{
		t1 = (float)((int)E (attacker)->flags & (int)qk::FL_CLIENT);
	}
	if (t0 && t1 && (targ != attacker))
	{
		bi::dprint (bi::sprintf (qstr::damage_s_g_by_s_part,
		                         E (targ)->classname.bits (),
		                         parried,
		                         E (inflictor)->classname.bits (),
		                         G->hit_time == G->time ? G->hit_zone : -1.0f,
		                         G->hit_at,
		                         E (targ)->health));
	}
	if (r && (!corpse) && (float)((int)E (targ)->flags & (int)qk::FL_MONSTER) &&
	    (float)((int)E (attacker)->flags & (int)qk::FL_CLIENT))
	{
		glm::vec3 from = inflictor == attacker ? E (attacker)->origin : (E (inflictor)->absmin + E (inflictor)->absmax) * 0.5f;
		float stuckShot = (G->vr_fire_prop != G->world) && (E (G->vr_fire_prop)->vr_stick_ent == targ)
		                      ? qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_embed_fire_push))
		                      : 1.0f;
		float hitPush = qbi::cvar_hget (G->cvarh_vr_hit_push) * stuckShot;
		if (E (targ)->health <= 0.0f)
		{
			t0 = qbi::cvar_hget (G->cvarh_vr_kill_push);
			float killPush = (t0 * qc::VR_KillPush_Mult (inflictor)) * stuckShot;
			if (qbi::cvar_hget (G->cvarh_vr_debug_shots) != 0.0f)
			{
				bi::dprint (bi::sprintf (qstr::kill_push_s_by_s_g,
				                         E (targ)->classname.bits (),
				                         E (inflictor)->classname.bits (),
				                         damage,
				                         killPush));
			}
			qc::VR_Push (targ,
			             E (targ)->origin - from,
			             qbi::min_ (700.0f, damage * 14.0f) * killPush,
			             qbi::min_ (260.0f, damage * 5.0f) * killPush);
		}
		else if (damage >= 15.0f)
		{
			qc::VR_Push (targ,
			             E (targ)->origin - from,
			             qbi::min_ (350.0f, damage * 6.0f) * hitPush,
			             qbi::min_ (80.0f, damage * 1.5f) * hitPush);
		}
	}
	t1 = inflictor == attacker;
	t0 = (r && (parried == damage)) && t1;
	if (QI (t0))
	{
		t1 = (float)((int)E (attacker)->flags & (int)qk::FL_MONSTER);
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		t1 = QCPP_SEQ (E (targ)->classname, qstr::player);
	}
	t0 = (t0 && t1) && qc::VR_Parry_MeleeMonster (attacker);
	if (QI (t0))
	{
		t1 = !E (attacker)->vr_eshove_striking;
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		t1 = qbi::vlen (E (attacker)->origin - E (targ)->origin);
		t1 = t1 < qc::VR_Parry_Range (attacker, 150.0f);
	}
	if (t0 && t1)
	{
		qc::VR_Push (targ,
		             E (targ)->origin - E (attacker)->origin,
		             (damage * 12.0f) * qbi::cvar_hget (G->cvarh_vr_melee_push_player),
		             (damage * 3.0f) * qbi::cvar_hget (G->cvarh_vr_melee_push_player));
	}
	return r;
}

// combat.qc:3473
void VR_QuadSound (Ent xPlayer, Str xWhy)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_QuadSound);
	if (E (xPlayer)->super_damage_finished <= G->time || E (xPlayer)->super_sound >= G->time)
	{
		return;
	}
	xPlayer.set (&qfields::super_sound, G->time + 1.0f);
	qc::sound (xPlayer, qk::CHAN_BODY, qstr::items_damage3_wav, 1.0f, qk::ATTN_NORM);
	if (qbi::cvar_hget (G->cvarh_vr_debug_shots) != 0.0f)
	{
		bi::dprint (bi::sprintf (qstr::quad_sound_s_nl, xWhy));
	}
}

// combat.qc:3490
float T_Damage_VRMelee (Ent targ, Ent inflictor, Ent attacker, float damage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::T_Damage_VRMelee);
	float agp, agpPain, prop, mult, pushTwoFist, pushDamage, decap, alive, hotHand, ternary, head, ternary_77520, r,
	    ternary_77522, t0, t1;
	glm::vec3 hotAt, hotDir, v0;
	t0 = E (attacker)->vr_ag;
	t1 = t0 != 0.0f;
	if (QI (t1))
	{
		t1 = (float)((int)E (attacker)->flags & (int)qk::FL_MONSTER);
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		t1 = (float)((int)E (targ)->flags & (int)qk::FL_CLIENT);
	}
	if (t0 && t1)
	{
		damage = qc::VR_Parry (targ, inflictor, attacker, damage);
		if (!(damage <= 0.0f))
			goto s94790;
		return 0.0f;
	}
	t0 = (float)((int)E (attacker)->flags & (int)qk::FL_CLIENT);
	t1 = t0 != 0.0f;
	if (QI (t1))
	{
		t1 = (float)((int)E (targ)->flags & (int)qk::FL_CLIENT);
	}
	t0 = t0 && t1;
	t1 = targ != attacker;
	t0 = t0 && t1;
	if (QI (t0))
	{
		t1 = G->coop || G->deathmatch;
	}
	if (t0 && t1)
	{
		G->vr_parry_pvp = 1.0f;
		damage = qc::VR_Parry (targ, inflictor, attacker, damage);
		G->vr_parry_pvp = 0.0f;
		if (G->vr_parried != 0.0f)
		{
			// (the tests: vr_dmrules_test.qc's parry of a bot's swing)
			G->vr_parry_count = G->vr_parry_count + 1.0f;
			G->vr_parry_count_by = attacker;
		}
		if (damage <= 0.0f)
		{
			return 0.0f;
		}
	}
s94790:
	agp = 0.0f;
	agpPain = 0.0f;
	t0 = E (targ)->vr_ag;
	t1 = targ != attacker;
	if (t0 && t1)
	{
		damage = qc::VR_AGPar_Blow (targ, inflictor, attacker, damage);
		agp = G->vr_agpar_now;
		if (G->vr_agbc_stopped != 0.0f)
		{
			G->vr_agbc_stopped = 0.0f;
			G->vr_agpar_now = 0.0f;
			return 0.0f;
		}
	}
	prop = -1.0f;
	t0 = G->hit_kind == qk::QVR_HITKIND_MELEE && G->vr_melee_blowhand == (G->hit_hand + 1.0f);
	t1 = attacker == G->self;
	t0 = t0 && t1;
	if (QI (t0))
	{
		t1 = (float)((int)E (attacker)->flags & (int)qk::FL_CLIENT);
	}
	if (t0 && t1)
	{
		prop = qc::VR_Prop_BlowDamage (game::self (), targ, damage, G->hit_hand);
	}
	mult = 1.0f;
	pushTwoFist = 1.0f;
	t1 = attacker == G->self;
	t0 = (G->hit_kind == qk::QVR_HITKIND_MELEE) && t1;
	if (QI (t0))
	{
		t1 = (float)((int)E (attacker)->flags & (int)qk::FL_CLIENT);
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		F (OFS_RETURN) = qc::VR_HandTwoFisted (attacker, G->hit_hand);
	}
	if (t0 && F (OFS_RETURN))
	{
		pushTwoFist = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_flat_overhand_2h_push));
	}
	pushDamage = damage * pushTwoFist;
	if (prop >= 0.0f)
	{
		damage = prop;
		if (!(damage <= 0.0f))
			goto s94894;
		if (E (targ)->takedamage != 0.0f)
		{
			v0 = E (targ)->origin - E (attacker)->origin;
			t0 = qbi::min_ (600.0f, pushDamage * 10.0f);
			t0 = t0 * qbi::cvar_hget (G->cvarh_vr_melee_push);
			t1 = qbi::min_ (200.0f, pushDamage * 3.0f);
			t1 = t1 * qbi::cvar_hget (G->cvarh_vr_melee_push);
			qc::VR_Push (targ, v0, t0, t1);
		}
		return 0.0f;
	}
	if (!QI (agp))
	{
		mult = qc::VR_Melee_Positional (targ, G->hit_pos, G->hit_dir);
		damage = qc::VR_Melee_CapDamage (damage * mult, mult);
		pushDamage = damage * pushTwoFist;
	}
s94894:
	decap = 0.0f;
	if (!QI (agp))
	{
		// sysdmg (A Damage 14): your blow's credit (a button that only a weapon opens) is what struck: a gun's butt that
		// gun's, a blade its own; a fist, a kick or a prop in the fist none (they kept the last shot gun's)
		if ((int)E (attacker)->flags & (int)qk::FL_CLIENT)
		{
			if (G->hit_hand >= 0.0f)
			{
				qc::VR_DamageCredit_FromHand (attacker, attacker, G->hit_hand);
			}
			else if (G->hit_hand == qc::VR_HAND_FOOT)
			{
				qc::VR_DamageCredit_SetWeapon (attacker, 0.0f);
			}
		}
		// VR: a punch to the face knocks teeth out (vr_teeth.qc)
		qc::VR_Teeth_Blow (game::self (), targ, attacker, damage);
		// VR: a heavy blow to the face: a choke, not a cry (vr_teeth.qc)
		qc::VR_GoreSnd_FaceBlow (game::self (), targ, attacker, damage);
		// VR: a beheading cut (vr_decap.qc): Killed cuts the head off
		decap = qc::VR_Decap_Blow (game::self (), targ, attacker, damage);
	}
	// (a corpse keeps its own health to gib)
	t0 = E (targ)->health > 0.0f;
	if (QI (t0))
	{
		t1 = !E (targ)->vr_corpse;
	}
	alive = (t0 && t1) && !E (targ)->vr_corpse_dying;
	if (G->hit_kind == qk::QVR_HITKIND_MELEE)
	{
		ternary = G->hit_hand;
	}
	else
	{
		ternary = -1.0f;
	}
	hotHand = ternary;
	hotAt = G->hit_pos;
	hotDir = G->hit_dir;
	if (agp != 0.0f)
	{
		ternary_77520 = 0.0f;
	}
	else
	{
		ternary_77520 = qc::VR_HitStagger_Head (targ, G->hit_pos);
	}
	head = ternary_77520;
	if (agp != 0.0f)
	{
		agpPain = E (targ)->pain_finished;
		targ.set (&qfields::pain_finished, G->time + 0.100000001f);
	}
	r = qc::T_DamageImpl (targ, inflictor, attacker, damage, 1.0f);
	if (agp != 0.0f)
	{
		targ.set (&qfields::pain_finished, agpPain);
		G->vr_agpar_now = 0.0f;
	}
	if (decap != 0.0f)
	{
		qc::VR_Decap_After (targ);
	}
	if (hotHand >= 0.0f && qbi::cvar_hget (G->cvarh_vr_debug_melee_blades))
	{
		// VR: Show Melee Blades: the blow's damage (vr_meleeshow.hpp)
		bi::meleeshow (hotHand, 6.0f, hotAt, glm::vec3 (0.0f, 0.0f, 0.0f), damage);
	}
	if ((hotHand >= 0.0f) && (damage > 0.0f))
	{
		qc::VR_HotBlade_Struck (attacker, hotHand, targ, alive, hotAt, hotDir);
	}
	t1 = targ != attacker;
	if (((r && (damage > 0.0f)) && t1) && (float)((int)E (attacker)->flags & (int)qk::FL_CLIENT))
	{
		qc::VR_QuadSound (attacker, qstr::a_blow_landed);
	}
	t0 = (float)((int)E (attacker)->flags & (int)qk::FL_CLIENT);
	if (t0 && (targ != attacker))
	{
		G->vr_melee_blows = G->vr_melee_blows + 1.0f;
		G->vr_melee_blow_dmg = damage;
		G->vr_melee_blow_by = attacker;
		G->vr_melee_blow_on = targ;
		G->vr_melee_blow_hand = G->vr_melee_blowhand;
	}
	t0 = qbi::cvar_hget (G->cvarh_vr_debug_shots);
	t1 = t0 != 0.0f;
	if (QI (t1))
	{
		t1 = (float)((int)E (attacker)->flags & (int)qk::FL_CLIENT);
	}
	t0 = t0 && t1;
	if (t0 && (targ != attacker))
	{
		if (G->hit_time == G->time)
		{
			ternary_77522 = G->hit_zone;
		}
		else
		{
			ternary_77522 = -1.0f;
		}
		bi::dprint (bi::sprintf (qstr::damage_s_g_by_a_melee,
		                         E (targ)->classname.bits (),
		                         damage,
		                         ternary_77522,
		                         mult,
		                         G->hit_pos,
		                         E (targ)->health));
	}
	t1 = E (targ)->takedamage;
	t0 = (targ != attacker) && t1;
	t0 = t0 && G->hit_hand != qc::VR_HAND_FOOT; // (kickmelee2: the kick's foot pushes by its shove: VR_Bash_Hit)
	if (QI (t0))
	{
		t1 = !qc::VR_Melee_RagdollPush (targ, attacker);
	}
	if (t0 && t1)
	{
		v0 = E (targ)->origin - E (attacker)->origin;
		t0 = qbi::min_ (600.0f, pushDamage * 10.0f);
		t0 = t0 * qbi::cvar_hget (G->cvarh_vr_melee_push);
		t1 = qbi::min_ (200.0f, pushDamage * 3.0f);
		t1 = t1 * qbi::cvar_hget (G->cvarh_vr_melee_push);
		qc::VR_Push (targ, v0, t0, t1);
	}
	// (a parried blow: its weapon took it)
	t0 = (r && alive) && (damage > 0.0f);
	if (t0 && (!agp))
	{
		qc::VR_HitStagger_Melee (targ, attacker, E (targ)->origin - E (attacker)->origin, damage, head);
	}
	return r;
}

// combat.qc:3651
void VR_ExplosionRumble (glm::vec3 xOrigin, float xPower)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ExplosionRumble);
	if (!QI (qbi::cvar_hget (G->cvarh_vr_explosion_rumble)))
	{
		return;
	}
	float reach = 300.0f + (xPower * 3.0f);
	int oldSelf = G->self.ofs ();
	int p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	while (frame.turn () && p)
	{
		float d = qbi::vlen (E (p)->origin - xOrigin);
		if (E (p)->ishuman && (d < reach))
		{
			float a = 1.0f - (d / reach);
			G->self = Ent (p);
			bi::haptic (qk::cVR_MainHand, 0.0f, 0.200000003f + (0.300000012f * a), 45.0f, a);
			bi::haptic (qk::cVR_OffHand, 0.0f, 0.200000003f + (0.300000012f * a), 45.0f, a);
		}
		p = bi::find (Ent (p), fld::classname, qstr::player).ofs ();
	}
	G->self = Ent (oldSelf);
}

// combat.qc:3679
// Immediately after a successful line check. Quake can leave solid with
// fraction 1, so a blast embedded in a carved shell can see through cover.
// Verify that exceptional path from the same exposed sample back to the source.
bool blastTraceClear (Ent inflictor, Ent victim, float damage)
{
	QCPP_VM ();
	if (!G->trace_startsolid && !G->trace_allsolid)
		return true;
	const glm::vec3 source = inflictor->origin;
	const glm::vec3 reach (damage + 40.f);
	if (!qvr::hull::carvedReach (source - reach, source + reach))
		return true;
	const glm::vec3 sample = G->trace_endpos;
	bi::traceline (sample, source, 1.0f, victim);
	return G->trace_fraction == 1.f && !G->trace_startsolid && !G->trace_allsolid;
}

void T_RadiusDamage (Ent inflictor, Ent attacker, float damage, Ent ignore)
{
	QVR_TRACY_SCOPE (tracyZone, "game: T_RadiusDamage");
	QCPP_VM ();
	const FnFrame frame (fnum::T_RadiusDamage);
	qc::VR_ExplosionRumble (E (inflictor)->origin, damage);
	bi::physicsblast (E (inflictor)->origin, damage);
	// QVR: heard far, by its size (vr_stealth.qc)
	qc::VR_Stealth_Blast (E (inflictor)->origin, damage);
	// QVR: the blast carves the world (vr_blastcarve.cpp, vr_geomod_explosions): a rough crater in the wall, floor or
	// ceiling it went off by (none on doors, lifts or with sky), its rubble thrown out (DEFORMATION.md, Path 3 stage C).
	if (inflictor->vr_debris >= 3.f)
	{
		const auto result = qvr::blastcarve::blast (inflictor.ed (),
		                                            dynamite::carveDamage (inflictor),
		                                            ignore.ed (),
		                                            {qvr::blastcarve::Kind::Rocket});
		if (qbi::cvar_hget (G->cvarh_developer))
			bi::dprint (bi::sprintf (Str::engine ("dynamite: carve %s radius %.1f\n"),
			                         Str::engine (qvr::blastcarve::outcomeName (result)).bits (),
			                         result == qvr::blastcarve::Outcome::Queued
			                             ? static_cast<float> (qvr::blastcarve::stats ().lastRadius)
			                             : 0.f));
	}
	else
		qvr::blastcarve::blast (inflictor.ed (), damage, ignore.ed ());
	// QVR: the lamps of light textures near it broken (shootlights, vr_shootlights.cpp)
	qvr::shootlights::splash (E (inflictor)->origin, damage, damage + 40.0f);
	G->IsExplosionDamage = 1.0f;
	// VR: the limbs near it may pop (vr_limbs.qc, vr_limbs_blast_chance)
	G->vr_limb_blast_at = E (inflictor)->origin;
	G->vr_limb_blast_by = attacker;
	G->vr_limb_blast_time = G->time;
	// VR: the highlight log: the kills it makes (vr_highlights.qc)
	float hlKills = G->vr_hl_kills;
	G->vr_hl_blast_depth = G->vr_hl_blast_depth + 1.0f;
	RadiusList victims (E (inflictor)->origin, damage + 40.0f); // (listed first: a victim's own blast links .chain anew)
	int head = victims.next ();
	while (frame.turn () && head)
	{
		if (head != ignore.ofs ())
		{
			// VR: flammable things near it catch fire
			qc::VR_Burn_Blast (Ent (head), inflictor, attacker, damage);
			// VR: what it flings hits on its attacker's account
			Ent (head).set (&qfields::vr_impulse_by, attacker);
			Ent (head).set (&qfields::vr_impulse_t, G->time);
			if (E (head)->takedamage != 0.0f)
			{
				glm::vec3 org = E (head)->origin + ((E (head)->mins + E (head)->maxs) * 0.5f);
				float points = 0.5f * qbi::vlen (E (inflictor)->origin - org);
				if (points < 0.0f)
				{
					points = 0.0f;
				}
				points = damage - points;
				if (head == attacker.ofs ())
				{
					points = points * 0.5f;
				}
				if (points > 0.0f)
				{
					float t0 = qc::CanDamage (game::self (), Ent (head), inflictor) != 0.0f;
					if (t0)
						t0 = blastTraceClear (inflictor, Ent (head), damage);
					if (QI (t0))
					{
						qc::VR_Hit_BeginAs (qk::QVR_HITKIND_SPLASH, 0.0f);
						// (sysaudit: set for each victim: T_DamageDeal clears it, so a trigger_explosion after the first
						// victim was never hurt; one routed past T_DamageDeal (AD's) left it set for the next bullet,
						// which then counted as a blast)
						G->IsExplosionDamage = 1.0f;
						// (again for each: the blast of a victim before it, an explosive box's, left its own)
						G->vr_limb_blast_at = inflictor->origin;
						G->vr_limb_blast_by = attacker;
						const gibblast::Scope gibScope (inflictor->origin);
						if (qc::VR_IsShambler (Ent (head)) != 0.0f)
						{
							qc::T_Damage (Ent (head), inflictor, attacker, points * 0.5f);
						}
						else
						{
							qc::T_Damage (Ent (head), inflictor, attacker, points);
						}
						qc::VR_Hit_End ();
					}
				}
			}
		}
		head = victims.next ();
	}
	G->IsExplosionDamage = 0.0f; // (sysaudit: the blast over, nothing after it counts as one)
	G->vr_hl_blast_depth = G->vr_hl_blast_depth - 1.0f;
	qc::VR_Highlight_Blast (inflictor, attacker, G->vr_hl_kills - hlKills);
}

} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
