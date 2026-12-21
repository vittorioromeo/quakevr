// combat.cpp -- the game code of QuakeC's combat.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "vr/vr_server_counter.hpp"
#include "vr/vr_tracy.h" // (QVR_TRACY_SCOPE: the game functions' zones)
#include "vr/vr_blastcarve.hpp" // (the explosions' world carve: qvr::blastcarve::blast)
#include "vr/vr_shootlights.hpp" // (shootlights: the lamps a blast breaks)
#include "decls/combat.h"
#include "vr/vr_hull.hpp"
extern "C" void Con_Printf (const char* fmt, ...); // AQPROBE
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
#include "vr_dynamite.h"
#include "game_consts.h"
#include "vr_dmgflags.h"
#include "vr_radiuslist.h"

namespace
{
namespace g
{
constexpr int hit_s_kind = 4897;
constexpr int hit_s_hand = 4905;
constexpr int hit_s_weapon = 4913;
constexpr int hit_s_proj = 4921;
constexpr int hit_s_pos = 4929;
constexpr int hit_s_dir = 4953;
constexpr int hit_s_nobleed = 4977;
constexpr int hit_s_core = 4985;
} // namespace g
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
namespace qb
{
} // namespace qb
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
constexpr game::StrImm bounds_check_failed_0_g_g {76598}; // "bounds check failed (0 <= %g < %g is false)\n"
constexpr game::StrImm bounds_check_failed_nl {76599}; // "bounds check failed\n"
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

// combat.qc:186
void ArraySet_hit_s_kind (float indexs___, float value___)
{
	QCPP_ENTERF (24763);
	// float hit_s_kind[8];       // the outer records: kind,
	if (!(indexs___ < 0.0f))
	{
		if (!(indexs___ >= 8.0f))
		{
			if (indexs___ < 5.0f)
			{
				if (indexs___ < 1.0f)
				{
					G->hit_s_kind[0] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 2.0f)
				{
					G->hit_s_kind[1] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 3.0f)
				{
					G->hit_s_kind[2] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 4.0f)
				{
					G->hit_s_kind[3] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 5.0f)
			{
				G->hit_s_kind[4] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 6.0f)
			{
				G->hit_s_kind[5] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 7.0f)
			{
				G->hit_s_kind[6] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 8.0f)
			{
				G->hit_s_kind[7] = value___;
				QCPP_LEAVE ();
				return;
			}
		}
	}
	bi::error (qstr::bounds_check_failed_nl);
	QCPP_LEAVE ();
	return;
}

// combat.qc:187
void ArraySet_hit_s_hand (float indexs___, float value___)
{
	QCPP_ENTERF (24764);
	// float hit_s_hand[8];       // hand,
	if (!(indexs___ < 0.0f))
	{
		if (!(indexs___ >= 8.0f))
		{
			if (indexs___ < 5.0f)
			{
				if (indexs___ < 1.0f)
				{
					G->hit_s_hand[0] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 2.0f)
				{
					G->hit_s_hand[1] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 3.0f)
				{
					G->hit_s_hand[2] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 4.0f)
				{
					G->hit_s_hand[3] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 5.0f)
			{
				G->hit_s_hand[4] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 6.0f)
			{
				G->hit_s_hand[5] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 7.0f)
			{
				G->hit_s_hand[6] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 8.0f)
			{
				G->hit_s_hand[7] = value___;
				QCPP_LEAVE ();
				return;
			}
		}
	}
	bi::error (qstr::bounds_check_failed_nl);
	QCPP_LEAVE ();
	return;
}

// combat.qc:188
void ArraySet_hit_s_weapon (float indexs___, int value___)
{
	QCPP_ENTERF (24765);
	// string hit_s_weapon[8];    // what fired,
	if (!(indexs___ < 0.0f))
	{
		if (!(indexs___ >= 8.0f))
		{
			if (indexs___ < 5.0f)
			{
				if (indexs___ < 1.0f)
				{
					G->hit_s_weapon[0] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 2.0f)
				{
					G->hit_s_weapon[1] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 3.0f)
				{
					G->hit_s_weapon[2] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 4.0f)
				{
					G->hit_s_weapon[3] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 5.0f)
			{
				G->hit_s_weapon[4] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 6.0f)
			{
				G->hit_s_weapon[5] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 7.0f)
			{
				G->hit_s_weapon[6] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 8.0f)
			{
				G->hit_s_weapon[7] = value___;
				QCPP_LEAVE ();
				return;
			}
		}
	}
	bi::error (qstr::bounds_check_failed_nl);
	QCPP_LEAVE ();
	return;
}

// combat.qc:189
void ArraySet_hit_s_proj (float indexs___, float value___)
{
	QCPP_ENTERF (24766);
	// float hit_s_proj[8];       // projectile,
	if (!(indexs___ < 0.0f))
	{
		if (!(indexs___ >= 8.0f))
		{
			if (indexs___ < 5.0f)
			{
				if (indexs___ < 1.0f)
				{
					G->hit_s_proj[0] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 2.0f)
				{
					G->hit_s_proj[1] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 3.0f)
				{
					G->hit_s_proj[2] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 4.0f)
				{
					G->hit_s_proj[3] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 5.0f)
			{
				G->hit_s_proj[4] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 6.0f)
			{
				G->hit_s_proj[5] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 7.0f)
			{
				G->hit_s_proj[6] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 8.0f)
			{
				G->hit_s_proj[7] = value___;
				QCPP_LEAVE ();
				return;
			}
		}
	}
	bi::error (qstr::bounds_check_failed_nl);
	QCPP_LEAVE ();
	return;
}

// combat.qc:190
void ArraySet_hit_s_pos (float indexs___, glm::vec3 value___)
{
	QCPP_ENTERF (24767);
	// vector hit_s_pos[8];       // point,
	if (!(indexs___ < 0.0f))
	{
		if (!(indexs___ >= 8.0f))
		{
			if (indexs___ < 5.0f)
			{
				if (indexs___ < 1.0f)
				{
					G->hit_s_pos[0] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 2.0f)
				{
					G->hit_s_pos[1] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 3.0f)
				{
					G->hit_s_pos[2] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 4.0f)
				{
					G->hit_s_pos[3] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 5.0f)
			{
				G->hit_s_pos[4] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 6.0f)
			{
				G->hit_s_pos[5] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 7.0f)
			{
				G->hit_s_pos[6] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 8.0f)
			{
				G->hit_s_pos[7] = value___;
				QCPP_LEAVE ();
				return;
			}
		}
	}
	bi::error (qstr::bounds_check_failed_nl);
	QCPP_LEAVE ();
	return;
}

// combat.qc:191
void ArraySet_hit_s_dir (float indexs___, glm::vec3 value___)
{
	QCPP_ENTERF (24768);
	// vector hit_s_dir[8];       // direction,
	if (!(indexs___ < 0.0f))
	{
		if (!(indexs___ >= 8.0f))
		{
			if (indexs___ < 5.0f)
			{
				if (indexs___ < 1.0f)
				{
					G->hit_s_dir[0] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 2.0f)
				{
					G->hit_s_dir[1] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 3.0f)
				{
					G->hit_s_dir[2] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 4.0f)
				{
					G->hit_s_dir[3] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 5.0f)
			{
				G->hit_s_dir[4] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 6.0f)
			{
				G->hit_s_dir[5] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 7.0f)
			{
				G->hit_s_dir[6] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 8.0f)
			{
				G->hit_s_dir[7] = value___;
				QCPP_LEAVE ();
				return;
			}
		}
	}
	bi::error (qstr::bounds_check_failed_nl);
	QCPP_LEAVE ();
	return;
}

// combat.qc:192
void ArraySet_hit_s_nobleed (float indexs___, float value___)
{
	QCPP_ENTERF (24769);
	// float hit_s_nobleed[8];    // bloodless,
	if (!(indexs___ < 0.0f))
	{
		if (!(indexs___ >= 8.0f))
		{
			if (indexs___ < 5.0f)
			{
				if (indexs___ < 1.0f)
				{
					G->hit_s_nobleed[0] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 2.0f)
				{
					G->hit_s_nobleed[1] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 3.0f)
				{
					G->hit_s_nobleed[2] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 4.0f)
				{
					G->hit_s_nobleed[3] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 5.0f)
			{
				G->hit_s_nobleed[4] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 6.0f)
			{
				G->hit_s_nobleed[5] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 7.0f)
			{
				G->hit_s_nobleed[6] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 8.0f)
			{
				G->hit_s_nobleed[7] = value___;
				QCPP_LEAVE ();
				return;
			}
		}
	}
	bi::error (qstr::bounds_check_failed_nl);
	QCPP_LEAVE ();
	return;
}

// combat.qc:193
void ArraySet_hit_s_core (float indexs___, float value___)
{
	QCPP_ENTERF (24770);
	// float hit_s_core[8];       // and its priced blow's strength
	if (!(indexs___ < 0.0f))
	{
		if (!(indexs___ >= 8.0f))
		{
			if (indexs___ < 5.0f)
			{
				if (indexs___ < 1.0f)
				{
					G->hit_s_core[0] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 2.0f)
				{
					G->hit_s_core[1] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 3.0f)
				{
					G->hit_s_core[2] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 4.0f)
				{
					G->hit_s_core[3] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 5.0f)
			{
				G->hit_s_core[4] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 6.0f)
			{
				G->hit_s_core[5] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 7.0f)
			{
				G->hit_s_core[6] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 8.0f)
			{
				G->hit_s_core[7] = value___;
				QCPP_LEAVE ();
				return;
			}
		}
	}
	bi::error (qstr::bounds_check_failed_nl);
	QCPP_LEAVE ();
	return;
}

// combat.qc:186
void ArrayGet_hit_s_kind (float __indexg)
{
	QCPP_ENTERF (24771);
	// float hit_s_kind[8];       // the outer records: kind,
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 5.0f)
		{
			if (__indexg < 1.0f)
			{
				QCPP_RETURNG (g::hit_s_kind);
				return;
			}
			if (__indexg < 2.0f)
			{
				QCPP_RETURNG (g::hit_s_kind + 1);
				return;
			}
			if (__indexg < 3.0f)
			{
				QCPP_RETURNG (g::hit_s_kind + 2);
				return;
			}
			if (__indexg < 4.0f)
			{
				QCPP_RETURNG (g::hit_s_kind + 3);
				return;
			}
		}
		if (__indexg < 5.0f)
		{
			QCPP_RETURNG (g::hit_s_kind + 4);
			return;
		}
		if (__indexg < 6.0f)
		{
			QCPP_RETURNG (g::hit_s_kind + 5);
			return;
		}
		if (__indexg < 7.0f)
		{
			QCPP_RETURNG (g::hit_s_kind + 6);
			return;
		}
		if (__indexg < 8.0f)
		{
			QCPP_RETURNG (g::hit_s_kind + 7);
			return;
		}
	}
	bi::error (bi::sprintf (qstr::bounds_check_failed_0_g_g, __indexg, 8.0f));
	QCPP_RETURNG (g::hit_s_kind + 7);
	return;
}

// combat.qc:187
void ArrayGet_hit_s_hand (float __indexg)
{
	QCPP_ENTERF (24772);
	// float hit_s_hand[8];       // hand,
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 5.0f)
		{
			if (__indexg < 1.0f)
			{
				QCPP_RETURNG (g::hit_s_hand);
				return;
			}
			if (__indexg < 2.0f)
			{
				QCPP_RETURNG (g::hit_s_hand + 1);
				return;
			}
			if (__indexg < 3.0f)
			{
				QCPP_RETURNG (g::hit_s_hand + 2);
				return;
			}
			if (__indexg < 4.0f)
			{
				QCPP_RETURNG (g::hit_s_hand + 3);
				return;
			}
		}
		if (__indexg < 5.0f)
		{
			QCPP_RETURNG (g::hit_s_hand + 4);
			return;
		}
		if (__indexg < 6.0f)
		{
			QCPP_RETURNG (g::hit_s_hand + 5);
			return;
		}
		if (__indexg < 7.0f)
		{
			QCPP_RETURNG (g::hit_s_hand + 6);
			return;
		}
		if (__indexg < 8.0f)
		{
			QCPP_RETURNG (g::hit_s_hand + 7);
			return;
		}
	}
	bi::error (bi::sprintf (qstr::bounds_check_failed_0_g_g, __indexg, 8.0f));
	QCPP_RETURNG (g::hit_s_hand + 7);
	return;
}

// combat.qc:188
void ArrayGet_hit_s_weapon (float __indexg)
{
	QCPP_ENTERF (24773);
	// string hit_s_weapon[8];    // what fired,
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 5.0f)
		{
			if (__indexg < 1.0f)
			{
				QCPP_RETURNG (g::hit_s_weapon);
				return;
			}
			if (__indexg < 2.0f)
			{
				QCPP_RETURNG (g::hit_s_weapon + 1);
				return;
			}
			if (__indexg < 3.0f)
			{
				QCPP_RETURNG (g::hit_s_weapon + 2);
				return;
			}
			if (__indexg < 4.0f)
			{
				QCPP_RETURNG (g::hit_s_weapon + 3);
				return;
			}
		}
		if (__indexg < 5.0f)
		{
			QCPP_RETURNG (g::hit_s_weapon + 4);
			return;
		}
		if (__indexg < 6.0f)
		{
			QCPP_RETURNG (g::hit_s_weapon + 5);
			return;
		}
		if (__indexg < 7.0f)
		{
			QCPP_RETURNG (g::hit_s_weapon + 6);
			return;
		}
		if (__indexg < 8.0f)
		{
			QCPP_RETURNG (g::hit_s_weapon + 7);
			return;
		}
	}
	bi::error (bi::sprintf (qstr::bounds_check_failed_0_g_g, __indexg, 8.0f));
	QCPP_RETURNG (g::hit_s_weapon + 7);
	return;
}

// combat.qc:189
void ArrayGet_hit_s_proj (float __indexg)
{
	QCPP_ENTERF (24774);
	// float hit_s_proj[8];       // projectile,
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 5.0f)
		{
			if (__indexg < 1.0f)
			{
				QCPP_RETURNG (g::hit_s_proj);
				return;
			}
			if (__indexg < 2.0f)
			{
				QCPP_RETURNG (g::hit_s_proj + 1);
				return;
			}
			if (__indexg < 3.0f)
			{
				QCPP_RETURNG (g::hit_s_proj + 2);
				return;
			}
			if (__indexg < 4.0f)
			{
				QCPP_RETURNG (g::hit_s_proj + 3);
				return;
			}
		}
		if (__indexg < 5.0f)
		{
			QCPP_RETURNG (g::hit_s_proj + 4);
			return;
		}
		if (__indexg < 6.0f)
		{
			QCPP_RETURNG (g::hit_s_proj + 5);
			return;
		}
		if (__indexg < 7.0f)
		{
			QCPP_RETURNG (g::hit_s_proj + 6);
			return;
		}
		if (__indexg < 8.0f)
		{
			QCPP_RETURNG (g::hit_s_proj + 7);
			return;
		}
	}
	bi::error (bi::sprintf (qstr::bounds_check_failed_0_g_g, __indexg, 8.0f));
	QCPP_RETURNG (g::hit_s_proj + 7);
	return;
}

// combat.qc:190
void ArrayGet_hit_s_pos (float __indexg)
{
	QCPP_ENTERF (24775);
	// vector hit_s_pos[8];       // point,
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 5.0f)
		{
			if (__indexg < 1.0f)
			{
				QCPP_RETURNG (g::hit_s_pos);
				return;
			}
			if (__indexg < 2.0f)
			{
				QCPP_RETURNG (g::hit_s_pos + 3);
				return;
			}
			if (__indexg < 3.0f)
			{
				QCPP_RETURNG (g::hit_s_pos + 6);
				return;
			}
			if (__indexg < 4.0f)
			{
				QCPP_RETURNG (g::hit_s_pos + 9);
				return;
			}
		}
		if (__indexg < 5.0f)
		{
			QCPP_RETURNG (g::hit_s_pos + 12);
			return;
		}
		if (__indexg < 6.0f)
		{
			QCPP_RETURNG (g::hit_s_pos + 15);
			return;
		}
		if (__indexg < 7.0f)
		{
			QCPP_RETURNG (g::hit_s_pos + 18);
			return;
		}
		if (__indexg < 8.0f)
		{
			QCPP_RETURNG (g::hit_s_pos + 21);
			return;
		}
	}
	bi::error (bi::sprintf (qstr::bounds_check_failed_0_g_g, __indexg, 8.0f));
	QCPP_RETURNG (g::hit_s_pos + 21);
	return;
}

// combat.qc:191
void ArrayGet_hit_s_dir (float __indexg)
{
	QCPP_ENTERF (24776);
	// vector hit_s_dir[8];       // direction,
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 5.0f)
		{
			if (__indexg < 1.0f)
			{
				QCPP_RETURNG (g::hit_s_dir);
				return;
			}
			if (__indexg < 2.0f)
			{
				QCPP_RETURNG (g::hit_s_dir + 3);
				return;
			}
			if (__indexg < 3.0f)
			{
				QCPP_RETURNG (g::hit_s_dir + 6);
				return;
			}
			if (__indexg < 4.0f)
			{
				QCPP_RETURNG (g::hit_s_dir + 9);
				return;
			}
		}
		if (__indexg < 5.0f)
		{
			QCPP_RETURNG (g::hit_s_dir + 12);
			return;
		}
		if (__indexg < 6.0f)
		{
			QCPP_RETURNG (g::hit_s_dir + 15);
			return;
		}
		if (__indexg < 7.0f)
		{
			QCPP_RETURNG (g::hit_s_dir + 18);
			return;
		}
		if (__indexg < 8.0f)
		{
			QCPP_RETURNG (g::hit_s_dir + 21);
			return;
		}
	}
	bi::error (bi::sprintf (qstr::bounds_check_failed_0_g_g, __indexg, 8.0f));
	QCPP_RETURNG (g::hit_s_dir + 21);
	return;
}

// combat.qc:192
void ArrayGet_hit_s_nobleed (float __indexg)
{
	QCPP_ENTERF (24777);
	// float hit_s_nobleed[8];    // bloodless,
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 5.0f)
		{
			if (__indexg < 1.0f)
			{
				QCPP_RETURNG (g::hit_s_nobleed);
				return;
			}
			if (__indexg < 2.0f)
			{
				QCPP_RETURNG (g::hit_s_nobleed + 1);
				return;
			}
			if (__indexg < 3.0f)
			{
				QCPP_RETURNG (g::hit_s_nobleed + 2);
				return;
			}
			if (__indexg < 4.0f)
			{
				QCPP_RETURNG (g::hit_s_nobleed + 3);
				return;
			}
		}
		if (__indexg < 5.0f)
		{
			QCPP_RETURNG (g::hit_s_nobleed + 4);
			return;
		}
		if (__indexg < 6.0f)
		{
			QCPP_RETURNG (g::hit_s_nobleed + 5);
			return;
		}
		if (__indexg < 7.0f)
		{
			QCPP_RETURNG (g::hit_s_nobleed + 6);
			return;
		}
		if (__indexg < 8.0f)
		{
			QCPP_RETURNG (g::hit_s_nobleed + 7);
			return;
		}
	}
	bi::error (bi::sprintf (qstr::bounds_check_failed_0_g_g, __indexg, 8.0f));
	QCPP_RETURNG (g::hit_s_nobleed + 7);
	return;
}

// combat.qc:193
void ArrayGet_hit_s_core (float __indexg)
{
	QCPP_ENTERF (24778);
	// float hit_s_core[8];       // and its priced blow's strength
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 5.0f)
		{
			if (__indexg < 1.0f)
			{
				QCPP_RETURNG (g::hit_s_core);
				return;
			}
			if (__indexg < 2.0f)
			{
				QCPP_RETURNG (g::hit_s_core + 1);
				return;
			}
			if (__indexg < 3.0f)
			{
				QCPP_RETURNG (g::hit_s_core + 2);
				return;
			}
			if (__indexg < 4.0f)
			{
				QCPP_RETURNG (g::hit_s_core + 3);
				return;
			}
		}
		if (__indexg < 5.0f)
		{
			QCPP_RETURNG (g::hit_s_core + 4);
			return;
		}
		if (__indexg < 6.0f)
		{
			QCPP_RETURNG (g::hit_s_core + 5);
			return;
		}
		if (__indexg < 7.0f)
		{
			QCPP_RETURNG (g::hit_s_core + 6);
			return;
		}
		if (__indexg < 8.0f)
		{
			QCPP_RETURNG (g::hit_s_core + 7);
			return;
		}
	}
	bi::error (bi::sprintf (qstr::bounds_check_failed_0_g_g, __indexg, 8.0f));
	QCPP_RETURNG (g::hit_s_core + 7);
	return;
}


// combat.qc:29
float VR_Hit_Bloodless ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Hit_Bloodless);
	float t0;
	bool t1;
	// return hit_nobleed || hit_kind == QVR_HITKIND_BASH || hit_kind == QVR_HITKIND_SHOVE ||
	t1 = G->hit_kind == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
	t0 = (G->hit_nobleed || (G->hit_kind == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)) || t1;
	if (!QI (t0))
	{
		// (hit_kind == QVR_HITKIND_MELEE && vr_melee_slap);
		t1 = (G->hit_kind == G->TRUE_) && G->vr_melee_slap;
	}
	return t0 || t1;
}

// combat.qc:60
void VR_Hit_SetZone (Ent xTarg, float xZone, glm::vec3 xAt)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Hit_SetZone);
	// hit_targ = xTarg;
	G->hit_targ = xTarg;
	// hit_time = time;
	G->hit_time = G->time;
	// hit_zone = xZone;
	G->hit_zone = xZone;
	// hit_at = xAt;
	G->hit_at = xAt;
	// };
}

// combat.qc:69
float VR_Hit_On (Ent xTarg)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Hit_On);
	// return hit_targ == xTarg && hit_time == time;
	return (G->hit_targ == xTarg) && (G->hit_time == G->time);
}

// combat.qc:75
float VR_Hit_Zone (Ent xTarg)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Hit_Zone);
	float ternary;
	bool t0;
	// return VR_Hit_On(xTarg) ? hit_zone : -1;
	t0 = qc::VR_Hit_On (xTarg) != 0.0f;
	if (t0)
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
	// return hit_blast ? hit_pellets : 0;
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
	float t0;
	// if(hit_pelparts_x * 2 >= hit_pellets)
	if ((G->hit_pelparts.x * 2.0f) >= G->hit_pellets)
	{
		// return 1;
		return 1.0f;
	}
	// if(hit_pelparts_z * 2 > hit_pellets)
	if ((G->hit_pelparts.z * 2.0f) > G->hit_pellets)
	{
		// return 3;
		return 3.0f;
	}
	// if(xLimbs && hit_pelparts_y * 2 > hit_pellets)
	t0 = xLimbs != 0.0f;
	if (QI (t0))
	{
		t0 = (G->hit_pelparts.y * 2.0f) > G->hit_pellets;
	}
	if (xLimbs && t0)
	{
		// return 2;
		return 2.0f;
	}
	// return 0;
	return 0.0f;
}

// combat.qc:107
float VR_Hit_Discharge (Ent xInflictor, Ent xAttacker)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Hit_Discharge);
	float t0, t1;
	// return hit_kind == QVR_HITKIND_SPLASH && xInflictor == xAttacker && (xAttacker.flags & FL_CLIENT);
	t1 = xInflictor == xAttacker;
	t0 = (G->hit_kind == G->QVR_HS_RIGHT_HIP_HOLSTER_) && t1;
	if (QI (t0))
	{
		t1 = (float)((int)E (xAttacker)->flags & (int)G->FL_CLIENT_);
	}
	return t0 && t1;
}

// combat.qc:113
float VR_Hit_Blast (Ent xInflictor, Ent xAttacker)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Hit_Blast);
	float t1 = F (77998); // (read before written on a path: the VM's slot)
	float t0;
	// return (hit_kind == QVR_HITKIND_SPLASH || IsExplosionDamage) && !VR_Hit_Discharge(xInflictor, xAttacker);
	t0 = (G->hit_kind == G->QVR_HS_RIGHT_HIP_HOLSTER_) || G->IsExplosionDamage;
	if (QI (t0))
	{
		t1 = !qc::VR_Hit_Discharge (xInflictor, xAttacker);
	}
	return t0 && t1;
}

// combat.qc:127
void VR_Hit_Where (Ent xTarg, Ent xInflictor, Ent xAttacker, glm::vec3 xDir)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Hit_Where);
	float missile, t4;
	glm::vec3 mid, at, p, ternary;
	bool t0;
	// vector mid = (xTarg.absmin + xTarg.absmax) * 0.5;
	mid = (E (xTarg)->absmin + E (xTarg)->absmax) * 0.5f;
	// if(VR_Hit_Blast(xInflictor, xAttacker))
	t0 = qc::VR_Hit_Blast (xInflictor, xAttacker) != 0.0f;
	if (t0)
	{
		// vector at = xInflictor.origin;
		at = E (xInflictor)->origin;
		// at_x = min(max(at_x, xTarg.absmin_x), xTarg.absmax_x);
		at.x = qbi::min_ (qbi::max_ (at.x, E (xTarg)->absmin.x), E (xTarg)->absmax.x);
		// at_y = min(max(at_y, xTarg.absmin_y), xTarg.absmax_y);
		at.y = qbi::min_ (qbi::max_ (at.y, E (xTarg)->absmin.y), E (xTarg)->absmax.y);
		// at_z = min(max(at_z, xTarg.absmin_z), xTarg.absmax_z);
		at.z = qbi::min_ (qbi::max_ (at.z, E (xTarg)->absmin.z), E (xTarg)->absmax.z);
		// hit_where = at;
		G->hit_where = at;
		// hit_whereway = mid - xInflictor.origin;
		G->hit_whereway = mid - E (xInflictor)->origin;
		// return;
		return;
	}
	// float missile = xInflictor != xTarg && xInflictor != world && !(xInflictor.flags & (FL_MONSTER | FL_CLIENT));
	t4 = xInflictor != G->world;
	t0 = (xInflictor != xTarg) && t4;
	if (t0)
	{
		t4 = !(float)((int)E (xInflictor)->flags & (int)40.0f);
	}
	missile = t0 && t4;
	// vector p = '0 0 0';
	p = glm::vec3 (0.0f, 0.0f, 0.0f);
	// if(VR_Hit_On(xTarg))
	t0 = qc::VR_Hit_On (xTarg) != 0.0f;
	if (t0)
	{
		// p = hit_at != '0 0 0' ? hit_at : hit_pos;
		if (qvne (G->hit_at, glm::vec3 (0.0f, 0.0f, 0.0f)))
		{
			ternary = G->hit_at;
		}
		else
		{
			ternary = G->hit_pos;
		}
		p = ternary;
	}
	// hit_where = mid;
	G->hit_where = mid;
	// if(p != '0 0 0' && vlen(p - mid) < HIT_NEAR)
	t0 = qvne (p, glm::vec3 (0.0f, 0.0f, 0.0f));
	if (t0)
	{
		t4 = qbi::vlen (p - mid) < G->HIT_NEAR_;
	}
	if (t0 && t4)
	{
		// hit_where = p;
		G->hit_where = p;
		// else if(missile && vlen(xInflictor.origin - mid) < HIT_NEAR)
	}
	else
	{
		t0 = missile != 0.0f;
		if (t0)
		{
			t0 = qbi::vlen (E (xInflictor)->origin - mid) < G->HIT_NEAR_;
		}
		if (missile && t0)
		{
			// hit_where = xInflictor.origin;
			G->hit_where = E (xInflictor)->origin;
		}
		// hit_whereway = xDir;
	}
	G->hit_whereway = xDir;
	// if(hit_whereway != '0 0 0')
	if (qvne (G->hit_whereway, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		// return;
		return;
	}
	// if(missile && xInflictor.velocity != '0 0 0')
	t0 = missile != 0.0f;
	if (t0)
	{
		t0 = qvne (E (xInflictor)->velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	}
	if (missile && t0)
	{
		// hit_whereway = xInflictor.velocity; // a missile's flight
		G->hit_whereway = E (xInflictor)->velocity;
		// };
		return;
	}
	// else if(xAttacker != xTarg && xAttacker != world)
	if ((xAttacker != xTarg) && (xAttacker != G->world))
	{
		// hit_whereway = mid - (xAttacker.absmin + xAttacker.absmax) * 0.5;
		G->hit_whereway = mid - ((E (xAttacker)->absmin + E (xAttacker)->absmax) * 0.5f);
		// };
		return;
	}
	// else if(xInflictor != xTarg && xInflictor != world)
	if ((xInflictor != xTarg) && (xInflictor != G->world))
	{
		// hit_whereway = mid - (xInflictor.absmin + xInflictor.absmax) * 0.5;
		G->hit_whereway = mid - ((E (xInflictor)->absmin + E (xInflictor)->absmax) * 0.5f);
	}
	// };
}

// combat.qc:196
void VR_Hit_Push ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Hit_Push);
	float i;
	// if(hit_depth > 0 && hit_begun != time)
	if ((G->hit_depth > 0.0f) && (G->hit_begun != G->time))
	{
		// hit_depth = 0;
		G->hit_depth = 0.0f;
	}
	// if(hit_depth > 0 && hit_depth <= HIT_STACK)
	if ((G->hit_depth > 0.0f) && (G->hit_depth <= G->FL_CLIENT_))
	{
		// float i = hit_depth - 1;
		i = G->hit_depth - 1.0f;
		// hit_s_kind[i] = hit_kind;
		qc::ArraySet_hit_s_kind (i, G->hit_kind);
		// hit_s_hand[i] = hit_hand;
		qc::ArraySet_hit_s_hand (i, G->hit_hand);
		// hit_s_weapon[i] = hit_weapon;
		qc::ArraySet_hit_s_weapon (i, G->hit_weapon.id ());
		// hit_s_proj[i] = hit_proj;
		qc::ArraySet_hit_s_proj (i, G->hit_proj);
		// hit_s_pos[i] = hit_pos;
		qc::ArraySet_hit_s_pos ((i * 3.0f) / 3.0f, G->hit_pos);
		// hit_s_dir[i] = hit_dir;
		qc::ArraySet_hit_s_dir ((i * 3.0f) / 3.0f, G->hit_dir);
		// hit_s_nobleed[i] = hit_nobleed;
		qc::ArraySet_hit_s_nobleed (i, G->hit_nobleed);
		// hit_s_core[i] = vr_mdmg_core;
		qc::ArraySet_hit_s_core (i, G->vr_mdmg_core);
	}
	// hit_depth = hit_depth + 1;
	G->hit_depth = G->hit_depth + 1.0f;
	// hit_begun = time;
	G->hit_begun = G->time;
	// };
}

// combat.qc:220
void VR_Hit_Begin (float xKind, float xHand, glm::vec3 xPos, glm::vec3 xDir)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Hit_Begin);
	// VR_Hit_Push();
	qc::VR_Hit_Push ();
	// hit_kind = xKind;
	G->hit_kind = xKind;
	// hit_hand = xHand;
	G->hit_hand = xHand;
	// hit_pos = xPos;
	G->hit_pos = xPos;
	// hit_dir = xDir;
	G->hit_dir = xDir;
	// hit_proj = FALSE;
	G->hit_proj = G->cVR_OffHand;
	// };
}

// combat.qc:231
void VR_Hit_BeginProjectile (glm::vec3 xPos, glm::vec3 xDir)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Hit_BeginProjectile);
	// VR_Hit_Begin(QVR_HITKIND_SHOT, -1, xPos, xDir);
	qc::VR_Hit_Begin (G->AID_LAVA_NAILS_, -1.0f, xPos, xDir);
	// hit_proj = TRUE;
	G->hit_proj = G->TRUE_;
	// };
}

// combat.qc:238
void VR_Hit_BeginBloodless (glm::vec3 xPos, glm::vec3 xDir)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Hit_BeginBloodless);
	// VR_Hit_Begin(QVR_HITKIND_NONE, -1, xPos, xDir);
	qc::VR_Hit_Begin (G->cVR_OffHand, -1.0f, xPos, xDir);
	// hit_nobleed = TRUE;
	G->hit_nobleed = G->TRUE_;
	// };
}

// combat.qc:246
void VR_Hit_BeginAs (float xKind, float xBloodless)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Hit_BeginAs);
	// VR_Hit_Push();
	qc::VR_Hit_Push ();
	// if(xKind >= 0)
	if (xKind >= 0.0f)
	{
		// hit_kind = xKind;
		G->hit_kind = xKind;
	}
	// if(xBloodless)
	if (xBloodless != 0.0f)
	{
		// hit_nobleed = TRUE;
		G->hit_nobleed = G->TRUE_;
	}
	// };
}

// combat.qc:260
void VR_Hit_At (glm::vec3 xPos, glm::vec3 xDir)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Hit_At);
	// hit_pos = xPos;
	G->hit_pos = xPos;
	// hit_dir = xDir;
	G->hit_dir = xDir;
	// };
}

// combat.qc:268
float VR_Hit_Hitscan ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Hit_Hitscan);
	// return hit_kind == QVR_HITKIND_SHOT && !hit_proj;
	return (G->hit_kind == G->AID_LAVA_NAILS_) && (!G->hit_proj);
}

// combat.qc:278
float VR_Melee_CapDamage (float xDamage, float xZone)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Melee_CapDamage);
	float c, lo, hi, capped, t0;
	bool t1;
	// float c = vr_mdmg_core * xZone;
	c = G->vr_mdmg_core * xZone;
	// if(hit_kind != QVR_HITKIND_MELEE || hit_hand != vr_mdmg_hand || c <= 0)
	t0 = (G->hit_kind != G->TRUE_) || (G->hit_hand != G->vr_mdmg_hand);
	t1 = c <= 0.0f;
	if (t0 || t1)
	{
		// return xDamage;
		return xDamage;
	}
	// float lo = max(0, cvar_hget(cvarh_vr_melee_dmg_min));
	lo = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_melee_dmg_min));
	// float hi = max(lo, cvar_hget(cvarh_vr_melee_dmg_max));
	hi = qbi::max_ (lo, qbi::cvar_hget (G->cvarh_vr_melee_dmg_max));
	// float capped = min(hi, max(lo, c));
	capped = qbi::min_ (hi, qbi::max_ (lo, c));
	// if(capped != c && cvar_hget(cvarh_developer) >= 2)
	if (capped != c && qbi::cvar_hget (G->cvarh_developer) >= 2.0f)
	{
		// dprint(sprintf("melee debug: strength x zone %.2f capped to %.2f (vr_melee_dmg_min/max)\n", c, capped));
		bi::dprint (bi::sprintf (qstr::melee_debug_strength_x_zone_2f, c, capped));
	}
	// return xDamage * capped / c;
	return (xDamage * capped) / c;
}

// combat.qc:296
void VR_Hit_End ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Hit_End);
	float i;
	// if(hit_depth > 1 && hit_begun == time)
	if ((G->hit_depth > 1.0f) && (G->hit_begun == G->time))
	{
		// hit_depth = hit_depth - 1;
		G->hit_depth = G->hit_depth - 1.0f;
		// if(hit_depth <= HIT_STACK)
		if (G->hit_depth <= G->FL_CLIENT_)
		{
			// float i = hit_depth - 1;
			i = G->hit_depth - 1.0f;
			// hit_kind = hit_s_kind[i];
			G->hit_kind = (qc::ArrayGet_hit_s_kind (i), F (OFS_RETURN));
			// hit_hand = hit_s_hand[i];
			G->hit_hand = (qc::ArrayGet_hit_s_hand (i), F (OFS_RETURN));
			// hit_weapon = hit_s_weapon[i];
			G->hit_weapon = game::Str ((qc::ArrayGet_hit_s_weapon (i), I (OFS_RETURN)));
			// hit_proj = hit_s_proj[i];
			G->hit_proj = (qc::ArrayGet_hit_s_proj (i), F (OFS_RETURN));
			// hit_pos = hit_s_pos[i];
			G->hit_pos = (qc::ArrayGet_hit_s_pos ((i * 3.0f) / 3.0f), QV (OFS_RETURN));
			// hit_dir = hit_s_dir[i];
			G->hit_dir = (qc::ArrayGet_hit_s_dir ((i * 3.0f) / 3.0f), QV (OFS_RETURN));
			// hit_nobleed = hit_s_nobleed[i];
			G->hit_nobleed = (qc::ArrayGet_hit_s_nobleed (i), F (OFS_RETURN));
			// vr_mdmg_core = hit_s_core[i];
			G->vr_mdmg_core = (qc::ArrayGet_hit_s_core (i), F (OFS_RETURN));
			// return;
			return;
		}
		// hit_depth = 0;
	}
	G->hit_depth = 0.0f;
	// vr_mdmg_core = 0;
	G->vr_mdmg_core = 0.0f;
	// hit_kind = QVR_HITKIND_NONE;
	G->hit_kind = G->cVR_OffHand;
	// hit_hand = -1;
	G->hit_hand = -1.0f;
	// hit_weapon = "";
	G->hit_weapon = qstr::empty;
	// hit_proj = FALSE;
	G->hit_proj = G->cVR_OffHand;
	// hit_pos = '0 0 0';
	G->hit_pos = glm::vec3 (0.0f, 0.0f, 0.0f);
	// hit_dir = '0 0 0';
	G->hit_dir = glm::vec3 (0.0f, 0.0f, 0.0f);
	// hit_nobleed = FALSE;
	G->hit_nobleed = G->cVR_OffHand;
	// };
}

// combat.qc:336
float CanDamage (Ent self, Ent targ, Ent inflictor)
{
	QCPP_VM ();
	const FnFrame frame (fnum::CanDamage);
	// if(targ.movetype == MOVETYPE_PUSH)
	if (E (targ)->movetype == G->AID_PLASMA_)
	{
		// traceline(inflictor.origin, 0.5 * (targ.absmin + targ.absmax), TRUE, self);
		bi::traceline (E (inflictor)->origin, 0.5f * (E (targ)->absmin + E (targ)->absmax), G->TRUE_, self);
		// if(trace_fraction == 1)
		if (G->trace_fraction == 1.0f)
		{
			// return TRUE;
			return G->TRUE_;
		}
		// if(trace_ent == targ)
		if (G->trace_ent == targ)
		{
			// return TRUE;
			return G->TRUE_;
		}
		// return FALSE;
		return 0.0f;
	}
	// traceline(inflictor.origin, targ.origin, TRUE, self);
	bi::traceline (E (inflictor)->origin, E (targ)->origin, G->TRUE_, self);
	// if(trace_fraction == 1)
	if (G->trace_fraction == 1.0f)
	{
		// return TRUE;
		return G->TRUE_;
	}
	// traceline(inflictor.origin, targ.origin + '15 15 0', TRUE, self);
	bi::traceline (E (inflictor)->origin, E (targ)->origin + glm::vec3 (15.0f, 15.0f, 0.0f), G->TRUE_, self);
	// if(trace_fraction == 1)
	if (G->trace_fraction == 1.0f)
	{
		// return TRUE;
		return G->TRUE_;
	}
	// traceline(inflictor.origin, targ.origin + '-15 -15 0', TRUE, self);
	bi::traceline (E (inflictor)->origin, E (targ)->origin + glm::vec3 (-15.0f, -15.0f, 0.0f), G->TRUE_, self);
	// if(trace_fraction == 1)
	if (G->trace_fraction == 1.0f)
	{
		// return TRUE;
		return G->TRUE_;
	}
	// traceline(inflictor.origin, targ.origin + '-15 15 0', TRUE, self);
	bi::traceline (E (inflictor)->origin, E (targ)->origin + glm::vec3 (-15.0f, 15.0f, 0.0f), G->TRUE_, self);
	// if(trace_fraction == 1)
	if (G->trace_fraction == 1.0f)
	{
		// return TRUE;
		return G->TRUE_;
	}
	// traceline(inflictor.origin, targ.origin + '15 -15 0', TRUE, self);
	bi::traceline (E (inflictor)->origin, E (targ)->origin + glm::vec3 (15.0f, -15.0f, 0.0f), G->TRUE_, self);
	// if(trace_fraction == 1)
	if (G->trace_fraction == 1.0f)
	{
		// return TRUE;
		return G->TRUE_;
	}
	// return FALSE;
	return 0.0f;
}

// combat.qc:387
void Killed (Ent targ, Ent attacker)
{
	QCPP_VM ();
	const FnFrame frame (fnum::Killed);
	float kept, kdDown, kdModel, t1;
	int t2 = I (78001); // (read before written on a path: the VM's slot)
	int oself, t0;
	// if(targ.th_survive) // (a monster's own refusal to die: a Dwell boss's phase ends instead, dw_bosses.qc)
	if (E (targ)->th_survive)
	{
		// oself = self;
		oself = G->self.ofs ();
		// self = targ;
		G->self = targ;
		// float kept = self.th_survive();
		kept = QCALLDF (E (G->self)->th_survive);
		// self = oself;
		G->self = Ent (oself);
		// if(kept) { return; }
		if (kept != 0.0f)
		{
			return;
		}
		// VR_Stealth_Died(targ); // QVR: its body may be noticed (vr_stealth.qc)
	}
	qc::VR_Stealth_Died (targ);
	// AD_MonsterKilled(targ, attacker); // AD support: AD's keys on our monsters (deathtarget) in an AD map
	qc::AD_MonsterKilled (targ, attacker);
	// oself = self;
	oself = G->self.ofs ();
	// self = targ;
	G->self = targ;
	// if(VR_IsDummy(self) && !VR_Dummy_Killed(self))
	t0 = QI (qc::VR_IsDummy (G->self));
	t1 = QF (t0) != 0.0f;
	if (QI (t1))
	{
		t1 = !qc::VR_Dummy_Killed (G->self);
	}
	if (QF (t0) && t1)
	{
		// self = oself;
		G->self = Ent (oself);
		// return;
		return;
	}
	// VR_Stealth_Killed(targ, attacker); // QVR: killed unawares: the others near it turn on him, its cry heard (vr_stealth.qc)
	qc::VR_Stealth_Killed (targ, attacker);
	// targ.vr_ai_gate = 0; // (a dead monster's, its head's or its gibs': no gate route left for portal tosses)
	targ.set (&qfields::vr_ai_gate, 0.0f);
	// VR_Parry_Unsway(targ); // (killed staggered: it dies upright)
	qc::VR_Parry_Unsway (targ);
	// if(self.health < -99)
	if (E (G->self)->health < -99.0f)
	{
		// self.health = -99;        // don't let sbar look bad if a player
		game::self ().set (&qfields::health, -99.0f);
	}
	// if(self.charmed)
	if (E (G->self)->charmed != 0.0f)
	{
		// self.effects = self.effects - (self.effects & EF_DIMLIGHT);
		t0 = QI (E (G->self)->effects - (float)((int)E (G->self)->effects & (int)G->FL_CLIENT_));
		t1 = QF (QCPP_ADDRESS (G->self, fld::effects, 89131));
		QCPP_STOREP (QI (t1), t0);
	}
	// if(self.movetype == MOVETYPE_PUSH || self.movetype == MOVETYPE_NONE)
	t0 = QI (E (G->self)->movetype == G->AID_PLASMA_);
	if (!t0)
	{
		t1 = E (G->self)->movetype == G->cVR_OffHand;
		// VR: or the rerelease's brush box as a loose prop (MOVETYPE_TOSS: vr_explobox_physics): its detonation fires its
		// targets, not monster_death_use too (vr_mg_world_test 2's "fires its target once")
		t1 = t1 || E (G->self)->th_die == G->MG_func_explode_die;
	}
	if (QF (t0) || t1)
	{
		// if(MG_WorldCampaign() && self.classname == "func_explode") self.enemy = attacker;
		t0 = QI (qc::MG_WorldCampaign ());
		t1 = QF (t0) != 0.0f;
		if (QI (t1))
		{
			t1 = QCPP_SEQ (E (G->self)->classname, qstr::func_explode);
		}
		if (QF (t0) && t1)
		{
			game::self ().set (&qfields::enemy, attacker);
		}
		// self.th_die();
		QCALLD (E (G->self)->th_die);
		// self = oself;
		G->self = Ent (oself);
		// return;
		return;
	}
	// self.enemy = attacker;
	game::self ().set (&qfields::enemy, attacker);
	// if(self.vr_mg3_infected && (self.flags & FL_MONSTER))
	t0 = QI (E (G->self)->vr_mg3_infected);
	t1 = QF (t0) != 0.0f;
	if (QI (t1))
	{
		t1 = (float)((int)E (G->self)->flags & (int)G->FL_MONSTER_);
	}
	// mpgame: only a living monster turns as it dies, never its corpse struck again (a dead body's turn rose a monster
	// with the corpse's death and ragdoll: AD's, before AD's death turned them, vr_ad_monsters.cpp VR_AD_InfectedTurn)
	t1 = t1 && E (G->self)->vr_corpse == 0.0f && E (G->self)->deadflag == 0.0f;
	if (QF (t0) && t1)
	{
		// MG3_Infected_Turn(attacker);
		qc::MG3_Infected_Turn (attacker);
		// self = oself;
		G->self = Ent (oself);
		// return;
		return;
	}
	// infectdog: whatever dies its own death here is no longer infected: its body never turns later (a corpse's blow:
	// Killed again, the dog risen with the corpse's death, its ragdoll and no damage taken; mpgame's case)
	game::self ().set (&qfields::vr_mg3_infected, 0.0f);
	// if((self.flags & FL_MONSTER) && !self.vr_dummy_dead && (!MGH_Active() || self.classname != "monster_zombie"))
	t0 = QI ((float)((int)E (G->self)->flags & (int)G->FL_MONSTER_));
	t1 = QF (t0) != 0.0f;
	if (QI (t1))
	{
		t1 = !E (G->self)->vr_dummy_dead;
	}
	t0 = QI (QF (t0) && t1);
	if (t0)
	{
		t1 = !qc::MGH_Active ();
		if (!QI (t1))
		{
			t2 = QI (QCPP_SNE (E (G->self)->classname, qstr::monster_zombie));
		}
		t1 = t1 || QF (t2);
	}
	if (QF (t0) && t1)
	{
		// killed_monsters = killed_monsters + 1;
		G->killed_monsters = G->killed_monsters + 1.0f;
		// WriteByte(MSG_ALL, SVC_KILLEDMONSTER);
		qc::WriteByte (G->VR_ATT_DAGGER_, G->SVC_KILLEDMONSTER_);
	}
	// if(attacker.classname == "buzzsaw" ||
	t0 = QI (QCPP_SEQ (E (attacker)->classname, qstr::buzzsaw));
	if (!t0)
	{
		// attacker.classname == "Vengeance" ||
		t1 = QCPP_SEQ (E (attacker)->classname, qstr::vengeance);
	}
	t0 = QI (QF (t0) || t1);
	if (!t0)
	{
		// attacker.classname == "pendulum")
		t1 = QCPP_SEQ (E (attacker)->classname, qstr::pendulum);
	}
	if (QF (t0) || t1)
	{
		// self.health = -99;
		game::self ().set (&qfields::health, -99.0f);
	}
	// self.gravity = 1.0;
	game::self ().set (&qfields::gravity, 1.0f);
	// ClientObituary(self, attacker);
	qc::ClientObituary (game::self (), G->self, attacker);
	// self.takedamage = DAMAGE_NO;
	game::self ().set (&qfields::takedamage, 0.0f);
	// MGH_Kill(attacker);
	qc::MGH_Kill (attacker);
	// VR_ARENA_MonsterDie(); // QVR: Survival Arena: one of its wave's monsters fell, and what that is worth (vr_arena.qc)
	qc::VR_ARENA_MonsterDie (game::self ());
	// VR_ARK_Kill(self, attacker); // QVR: Survival Arena's perks: a foe's fall, by whom (vr_arena_perks.qc)
	qc::VR_ARK_Kill (G->self, attacker);
	// self.touch = SUB_Null;
	game::self ().set (&qfields::touch, G->SUB_Null);
	// monster_death_use();
	qc::monster_death_use ();
	// VR_Corpse_DieWhole(self); // VR: never gibbed (vr_corpse_nogib 2: testing ragdolls with explosions)
	qc::VR_Corpse_DieWhole (G->self);
	// VR_Decap_Killed(self); // VR: beheaded by the blow (vr_decap.qc): its ragdoll headless at once, its head flying; dies whole
	qc::VR_Decap_Killed (G->self);
	// VR_Shock_Killed(self); // VR: a living one's lasting shock (shorter) carried on as a body's (vr_shock.qc)
	qc::VR_Shock_Killed (G->self);
	// float kdDown = self.vr_knockdown == 1; // VR: knocked down (vr_knockdown.qc): already a ragdoll
	kdDown = E (G->self)->vr_knockdown == 1.0f;
	// float kdModel = self.modelindex;
	kdModel = E (G->self)->modelindex;
	// self.vr_knockdown = 0;
	game::self ().set (&qfields::vr_knockdown, 0.0f);
	// self.th_die();
	QCALLD (E (G->self)->th_die);
	// if(kdDown && self.modelindex == kdModel && !self.vr_gib)
	t0 = QI (kdDown != 0.0f);
	if (t0)
	{
		t0 = QI (E (G->self)->modelindex == kdModel);
	}
	t0 = QI (kdDown && QF (t0));
	if (t0)
	{
		t1 = !E (G->self)->vr_gib;
	}
	if (QF (t0) && t1)
	{
		// VR_Knockdown_FastForwardDeath(); // its death code at once: its scream, its drops; its ragdoll stays as it lies
		qc::VR_Knockdown_FastForwardDeath ();
	}
	// if(self.vr_gib)
	if (E (G->self)->vr_gib != 0.0f)
	{
		// self.solid = SOLID_NOT_BUT_TOUCHABLE;
		game::self ().set (&qfields::solid, G->AID_LAVA_NAILS_);
	}
	// VR_Corpse_Watch(self);
	qc::VR_Corpse_Watch (G->self);
	// VR_Gore_Killed(self);
	qc::VR_Gore_Killed (G->self);
	// self = oself;
	G->self = Ent (oself);
	// };
}

// combat.qc:653
float VR_Corpse_Parts (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Corpse_Parts);
	float ternary_77501, ternary_77502, t0;
	int t1 = I (77998); // (read before written on a path: the VM's slot)
	int ternary;
	// vr_corpse_healthh = cvarh_vr_corpse_health_grunt;
	G->vr_corpse_healthh = G->cvarh_vr_corpse_health_grunt;
	// vr_corpse_head = "";
	G->vr_corpse_head = qstr::empty;
	// vr_corpse_gib1 = "progs/gib1.mdl";
	G->vr_corpse_gib1 = qstr::progs_gib1_mdl;
	// vr_corpse_gib2 = "progs/gib2.mdl";
	G->vr_corpse_gib2 = qstr::progs_gib2_mdl;
	// vr_corpse_gib3 = "progs/gib3.mdl";
	G->vr_corpse_gib3 = qstr::progs_gib3_mdl;
	// if(e.vr_ad_mon)
	if (E (e)->vr_ad_mon != 0.0f)
	{
		// return VR_AD_CorpseParts(e); // AD support: AD's monsters' heads and gibs (vr_ad_monsters.qc)
		return qc::VR_AD_CorpseParts (e);
	}
	// if(e.th_die == army_die)
	if (E (e)->th_die == G->army_die)
	{
		// vr_corpse_head = "progs/h_guard.mdl";
		G->vr_corpse_head = qstr::progs_h_guard_mdl;
		// return TRUE;
		return G->TRUE_;
	}
	// else if(e.th_die == enf_die)
	if (E (e)->th_die == G->enf_die)
	{
		// vr_corpse_head = "progs/h_mega.mdl";
		G->vr_corpse_head = qstr::progs_h_mega_mdl;
		// vr_corpse_healthh = cvarh_vr_corpse_health_enforcer;
		G->vr_corpse_healthh = G->cvarh_vr_corpse_health_enforcer;
		// return TRUE;
		return G->TRUE_;
	}
	// else if(e.th_die == dog_die)
	if (E (e)->th_die == G->dog_die)
	{
		// vr_corpse_head = "progs/h_dog.mdl";
		G->vr_corpse_head = qstr::progs_h_dog_mdl;
		// vr_corpse_healthh = cvarh_vr_corpse_health_dog;
		G->vr_corpse_healthh = G->cvarh_vr_corpse_health_dog;
		// vr_corpse_gib1 = "progs/gib3.mdl";
		G->vr_corpse_gib1 = qstr::progs_gib3_mdl;
		// vr_corpse_gib2 = "progs/gib3.mdl";
		G->vr_corpse_gib2 = qstr::progs_gib3_mdl;
		// return TRUE;
		return G->TRUE_;
	}
	// else if(e.th_die == demon_die)
	if (E (e)->th_die == G->demon_die)
	{
		// vr_corpse_head = "progs/h_demon.mdl";
		G->vr_corpse_head = qstr::progs_h_demon_mdl;
		// vr_corpse_healthh = cvarh_vr_corpse_health_fiend;
		G->vr_corpse_healthh = G->cvarh_vr_corpse_health_fiend;
		// vr_corpse_gib2 = "progs/gib1.mdl";
		G->vr_corpse_gib2 = qstr::progs_gib1_mdl;
		// vr_corpse_gib3 = "progs/gib1.mdl";
		G->vr_corpse_gib3 = qstr::progs_gib1_mdl;
		// return TRUE;
		return G->TRUE_;
	}
	// else if(e.th_die == ogre_die)
	if (E (e)->th_die == G->ogre_die)
	{
		// vr_corpse_head = "progs/h_ogre.mdl";
		G->vr_corpse_head = qstr::progs_h_ogre_mdl;
		// vr_corpse_healthh = cvarh_vr_corpse_health_ogre;
		G->vr_corpse_healthh = G->cvarh_vr_corpse_health_ogre;
		// vr_corpse_gib1 = "progs/gib3.mdl";
		G->vr_corpse_gib1 = qstr::progs_gib3_mdl;
		// vr_corpse_gib2 = "progs/gib3.mdl";
		G->vr_corpse_gib2 = qstr::progs_gib3_mdl;
		// return TRUE;
		return G->TRUE_;
	}
	// else if(e.th_die == rknight_die) // (Dawn of the Machine's ranged knight: the death knight's head and corpse health)
	if (E (e)->th_die == G->rknight_die)
	{
		// vr_corpse_head = "progs/h_hellkn.mdl";
		G->vr_corpse_head = qstr::progs_h_hellkn_mdl;
		// vr_corpse_healthh = cvarh_vr_corpse_health_hellknight;
		G->vr_corpse_healthh = G->cvarh_vr_corpse_health_hellknight;
		// return TRUE;
		return G->TRUE_;
	}
	// else if(e.th_die == knight_die || e.th_die == hknight_die)
	t0 = E (e)->th_die == G->knight_die;
	if (!QI (t0))
	{
		t1 = QI (E (e)->th_die == G->hknight_die);
	}
	if (t0 || QF (t1))
	{
		// vr_corpse_head = e.th_die == knight_die ? "progs/h_knight.mdl" : "progs/h_hellkn.mdl";
		if (E (e)->th_die == G->knight_die)
		{
			ternary = qstr::progs_h_knight_mdl.id ();
		}
		else
		{
			ternary = qstr::progs_h_hellkn_mdl.id ();
		}
		G->vr_corpse_head = qc::VR_AM_HeadOf (e, game::Str (ternary)); // (adhead: an armed AD knight's own head)
		// vr_corpse_healthh = e.th_die == knight_die ? cvarh_vr_corpse_health_knight : cvarh_vr_corpse_health_hellknight;
		if (E (e)->th_die == G->knight_die)
		{
			ternary_77501 = G->cvarh_vr_corpse_health_knight;
		}
		else
		{
			ternary_77501 = G->cvarh_vr_corpse_health_hellknight;
		}
		G->vr_corpse_healthh = ternary_77501;
		// if(e.spawnflags & 2) // a statue
		if (!((float)((int)E (e)->spawnflags & (int)2.0f) != 0.0f))
		{
			return G->TRUE_;
		}
		// vr_corpse_gib1 = VR_StatueFile("progs/statgib1.mdl", "progs/vr_rock1.mdl");
		G->vr_corpse_gib1 = qc::VR_StatueFile (qstr::progs_statgib1_mdl, qstr::progs_vr_rock1_mdl);
		// vr_corpse_gib2 = VR_StatueFile("progs/statgib2.mdl", "progs/vr_rock2.mdl");
		G->vr_corpse_gib2 = qc::VR_StatueFile (qstr::progs_statgib2_mdl, qstr::progs_vr_rock2_mdl);
		// vr_corpse_gib3 = VR_StatueFile("progs/statgib3.mdl", "progs/vr_rock3.mdl");
		G->vr_corpse_gib3 = qc::VR_StatueFile (qstr::progs_statgib3_mdl, qstr::progs_vr_rock3_mdl);
		// return TRUE;
		return G->TRUE_;
	}
	// else if(e.th_die == shalrath_die)
	if (E (e)->th_die == G->shalrath_die)
	{
		// vr_corpse_head = "progs/h_shal.mdl";
		G->vr_corpse_head = qstr::progs_h_shal_mdl;
		// vr_corpse_healthh = cvarh_vr_corpse_health_vore;
		G->vr_corpse_healthh = G->cvarh_vr_corpse_health_vore;
		// return TRUE;
		return G->TRUE_;
	}
	// else if(e.th_die == sham_die)
	if (E (e)->th_die == G->sham_die)
	{
		// vr_corpse_head = "progs/h_shams.mdl";
		G->vr_corpse_head = qstr::progs_h_shams_mdl;
		// vr_corpse_healthh = cvarh_vr_corpse_health_shambler;
		G->vr_corpse_healthh = G->cvarh_vr_corpse_health_shambler;
		// return TRUE;
		return G->TRUE_;
	}
	// else if(e.th_die == wiz_die)
	if (E (e)->th_die == G->wiz_die)
	{
		// vr_corpse_head = "progs/h_wizard.mdl";
		G->vr_corpse_head = qstr::progs_h_wizard_mdl;
		// vr_corpse_healthh = cvarh_vr_corpse_health_scrag;
		G->vr_corpse_healthh = G->cvarh_vr_corpse_health_scrag;
		// vr_corpse_gib1 = "progs/gib2.mdl";
		G->vr_corpse_gib1 = qstr::progs_gib2_mdl;
		// vr_corpse_gib3 = "progs/gib2.mdl";
		G->vr_corpse_gib3 = qstr::progs_gib2_mdl;
		// return TRUE;
		return G->TRUE_;
	}
	// else if(e.th_die == fish_die || e.th_die == f_death1)
	t0 = E (e)->th_die == G->fish_die;
	if (!QI (t0))
	{
		t1 = QI (E (e)->th_die == G->f_death1);
	}
	if (t0 || QF (t1))
	{
		// vr_corpse_head = "";
		G->vr_corpse_head = qstr::empty;
		// vr_corpse_healthh = cvarh_vr_corpse_health_fish;
		G->vr_corpse_healthh = G->cvarh_vr_corpse_health_fish;
		// return TRUE;
		return G->TRUE_;
	}
	// else if(e.th_die == gremlin_die)
	if (E (e)->th_die == G->gremlin_die)
	{
		// vr_corpse_head = "progs/h_grem.mdl";
		G->vr_corpse_head = qstr::progs_h_grem_mdl;
		// vr_corpse_healthh = cvarh_vr_corpse_health_gremlin;
		G->vr_corpse_healthh = G->cvarh_vr_corpse_health_gremlin;
		// vr_corpse_gib2 = "progs/gib1.mdl";
		G->vr_corpse_gib2 = qstr::progs_gib1_mdl;
		// vr_corpse_gib3 = "progs/gib1.mdl";
		G->vr_corpse_gib3 = qstr::progs_gib1_mdl;
		// return TRUE;
		return G->TRUE_;
	}
	// else if(e.th_die == scourge_die)
	if (E (e)->th_die == G->scourge_die)
	{
		// vr_corpse_head = "progs/h_scourg.mdl";
		G->vr_corpse_head = qstr::progs_h_scourg_mdl;
		// vr_corpse_healthh = cvarh_vr_corpse_health_scourge;
		G->vr_corpse_healthh = G->cvarh_vr_corpse_health_scourge;
		// return TRUE;
		return G->TRUE_;
	}
	// else if(e.th_die == supsham_die)
	if (E (e)->th_die == G->supsham_die)
	{
		// vr_corpse_head = "progs/h_shams.mdl"; // (Dawn of the Machine's super shambler: as the shambler)
		G->vr_corpse_head = qstr::progs_h_shams_mdl;
		// vr_corpse_healthh = cvarh_vr_corpse_health_shambler;
		G->vr_corpse_healthh = G->cvarh_vr_corpse_health_shambler;
		// return TRUE;
		return G->TRUE_;
	}
	// else if(e.th_die == VR_Decap_ZombieDie)
	if (E (e)->th_die == G->VR_Decap_ZombieDie)
	{
		// vr_corpse_head = "progs/h_zombie.mdl";
		G->vr_corpse_head = qstr::progs_h_zombie_mdl;
		// vr_corpse_healthh = e.classname == "monster_mummy" ? cvarh_vr_corpse_health_mummy : cvarh_vr_corpse_health_zombie;
		if (QCPP_SEQ (E (e)->classname, qstr::monster_mummy))
		{
			ternary_77502 = G->cvarh_vr_corpse_health_mummy;
		}
		else
		{
			ternary_77502 = G->cvarh_vr_corpse_health_zombie;
		}
		G->vr_corpse_healthh = ternary_77502;
		// return TRUE;
		return G->TRUE_;
	}
	// else if(e.vr_deathdoll)
	if (E (e)->vr_deathdoll)
	{
		// vr_corpse_head = "progs/h_player.mdl"; // (a player's ragdoll body, vr_deathdoll.qc: a grunt's corpse health)
		G->vr_corpse_head = qstr::progs_h_player_mdl;
		// return TRUE;
		return G->TRUE_;
	}
	// else if(e.th_die == eel_death)
	if (E (e)->th_die == G->eel_death)
	{
		// vr_corpse_head = "progs/eelgib.mdl";
		G->vr_corpse_head = qstr::progs_eelgib_mdl;
		// vr_corpse_healthh = cvarh_vr_corpse_health_eel;
		G->vr_corpse_healthh = G->cvarh_vr_corpse_health_eel;
		// vr_corpse_gib2 = "progs/gib1.mdl";
		G->vr_corpse_gib2 = qstr::progs_gib1_mdl;
		// vr_corpse_gib3 = "progs/gib1.mdl";
		G->vr_corpse_gib3 = qstr::progs_gib1_mdl;
		// return TRUE;
		return G->TRUE_;
	}
	// return FALSE;
	return 0.0f;
	// return TRUE;
	return G->TRUE_;
}

// combat.qc:776
float VR_Corpse_Health ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Corpse_Health);
	float t0;
	// return max(1, cvar_hget(vr_corpse_healthh) * cvar_hget(cvarh_vr_corpse_health_mult));
	t0 = qbi::cvar_hget (G->vr_corpse_healthh);
	t0 = t0 * qbi::cvar_hget (G->cvarh_vr_corpse_health_mult);
	return qbi::max_ (1.0f, t0);
}

// combat.qc:783
float VR_Corpse_NoGib (float xLevel)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Corpse_NoGib);
	float t0;
	// return cvar_hget(cvarh_vr_corpse_nogib) >= xLevel;
	t0 = qbi::cvar_hget (G->cvarh_vr_corpse_nogib) >= xLevel;
	return t0;
}

// combat.qc:790
void VR_Corpse_DieWhole (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Corpse_DieWhole);
	float t0, t1;
	// if(VR_Corpse_NoGib(2) && (e.flags & FL_MONSTER) && e.health < -1 && VR_Corpse_Parts(e))
	t0 = qc::VR_Corpse_NoGib (2.0f);
	t1 = t0 != 0.0f;
	if (QI (t1))
	{
		t1 = (float)((int)E (e)->flags & (int)G->FL_MONSTER_);
	}
	if (((t0 && t1) && E (e)->health < -1.0f) && qc::VR_Corpse_Parts (e))
	{
		// dprint(sprintf("corpse: %s dies whole (vr_corpse_nogib 2; health %.0f)\n", e.classname, e.health));
		bi::dprint (bi::sprintf (qstr::corpse_s_dies_whole_vr_corpse, E (e)->classname.bits (), E (e)->health));
		// e.health = -1;
		e.set (&qfields::health, -1.0f);
	}
	// };
}

// combat.qc:800
void VR_Corpse_Watch (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Corpse_Watch);
	float t1 = F (77998); // (read before written on a path: the VM's slot)
	float t0;
	// if(!cvar_hget(cvarh_vr_corpse_gib) || !(e.flags & FL_MONSTER) || e.vr_gib || e.movetype == MOVETYPE_BOUNCE ||
	t0 = !qbi::cvar_hget (G->cvarh_vr_corpse_gib) || !(float)((int)E (e)->flags & (int)G->FL_MONSTER_);
	t1 = E (e)->vr_gib;
	t0 = t0 || t1;
	if (!QI (t0))
	{
		t1 = E (e)->movetype == G->MOVETYPE_BOUNCE_;
	}
	t0 = t0 || t1;
	if (!QI (t0))
	{
		// e.model == string_null || !VR_Corpse_Parts(e) || e.model == vr_corpse_head)
		t1 = QCPP_SEQ (E (e)->model, G->string_null);
	}
	t0 = t0 || t1;
	if (!QI (t0))
	{
		t1 = !qc::VR_Corpse_Parts (e);
	}
	if ((t0 || t1) || QCPP_SEQ (E (e)->model, G->vr_corpse_head))
	{
		// return;
		return;
	}
	// e.vr_corpse = 1;
	e.set (&qfields::vr_corpse, 1.0f);
	// e.vr_corpse_since = time;
	e.set (&qfields::vr_corpse_since, G->time);
	// e.vr_corpse_frame = -1;
	e.set (&qfields::vr_corpse_frame, -1.0f);
	// e.vr_corpse_model = e.modelindex;
	e.set (&qfields::vr_corpse_model, E (e)->modelindex);
	// e.think2 = VR_Corpse_Think2;
	e.set (&qfields::think2, G->VR_Corpse_Think2);
	// e.nextthink2 = time + 0.3;
	e.set (&qfields::nextthink2, G->time + 0.300000012f);
	// };
}

// combat.qc:815
void VR_Corpse_Unwatch (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Corpse_Unwatch);
	// if(e.vr_corpse_dying)
	if (E (e)->vr_corpse_dying != 0.0f)
	{
		// e.vr_corpse_dying = 0;
		e.set (&qfields::vr_corpse_dying, 0.0f);
		// if(e.health <= 0 && !e.vr_gib)
		if (E (e)->health <= 0.0f && !E (e)->vr_gib)
		{
			// e.takedamage = DAMAGE_NO;
			e.set (&qfields::takedamage, 0.0f);
			// e.solid = SOLID_NOT;
			e.set (&qfields::solid, 0.0f);
			// setorigin(e, e.origin);
			bi::setorigin (e, E (e)->origin);
		}
		// e.vr_corpse = 0;
	}
	e.set (&qfields::vr_corpse, 0.0f);
	// if(e.think2 == VR_Corpse_Think2)
	if (E (e)->think2 == G->VR_Corpse_Think2)
	{
		// e.think2 = SUB_Null;
		e.set (&qfields::think2, G->SUB_Null);
		// e.nextthink2 = 0;
		e.set (&qfields::nextthink2, 0.0f);
	}
	// };
}

// combat.qc:839
void VR_Corpse_ArmDying (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Corpse_ArmDying);
	// if(!e.vr_corpse_dying)
	if (!QI (E (e)->vr_corpse_dying))
	{
		// VR_Corpse_Parts(e);
		qc::VR_Corpse_Parts (e);
		// e.vr_corpse_dying = 1;
		e.set (&qfields::vr_corpse_dying, 1.0f);
		// e.vr_corpse_hp = VR_Corpse_Health();
		e.set (&qfields::vr_corpse_hp, qc::VR_Corpse_Health ());
		// if(e.health >= 0)
		if (E (e)->health >= 0.0f)
		{
			// e.health = -1; // dead meat (as VR_Corpse_Arm)
			e.set (&qfields::health, -1.0f);
		}
		// e.takedamage = DAMAGE_YES; // not DAMAGE_AIM: no autoaim at it
		e.set (&qfields::takedamage, G->TRUE_);
		// dprint("corpse: "); dprint(e.classname); dprint(" dying, "); dprint(ftos(e.vr_corpse_hp)); dprint(" to gib\n");
		game::dprint (qstr::corpse, E (e)->classname, qstr::dying, E (e)->vr_corpse_hp, qstr::to_gib_nl);
	}
	// e.solid = SOLID_NOT_BUT_TOUCHABLE;
	e.set (&qfields::solid, G->AID_LAVA_NAILS_);
	// setorigin(e, e.origin);
	bi::setorigin (e, E (e)->origin);
	// };
}

// combat.qc:859
void VR_Corpse_Think2 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Corpse_Think2);
	float t1 = F (77998); // (read before written on a path: the VM's slot)
	float still, resting, t0;
	// if(self.vr_corpse != 1 || !cvar_hget(cvarh_vr_corpse_gib) || self.vr_gib || self.health > 0 ||
	t0 = self->vr_corpse != 1.0f || !qbi::cvar_hget (G->cvarh_vr_corpse_gib);
	t1 = self->vr_gib;
	t0 = t0 || t1;
	if (!QI (t0))
	{
		t1 = self->health > 0.0f;
	}
	t0 = t0 || t1;
	if (!QI (t0))
	{
		// self.movetype == MOVETYPE_BOUNCE || self.modelindex != self.vr_corpse_model || time > self.vr_corpse_since + 15)
		t1 = self->movetype == G->MOVETYPE_BOUNCE_;
	}
	t0 = t0 || t1;
	if (!QI (t0))
	{
		t1 = self->modelindex != self->vr_corpse_model;
	}
	if ((t0 || t1) || G->time > (self->vr_corpse_since + 15.0f))
	{
		// VR_Corpse_Unwatch(self);
		qc::VR_Corpse_Unwatch (self);
		// return;
		return;
	}
	// if(self.solid == SOLID_NOT && cvar_hget(cvarh_vr_corpse_dying))
	if (self->solid == G->cVR_OffHand && qbi::cvar_hget (G->cvarh_vr_corpse_dying))
	{
		// VR_Corpse_ArmDying(self);
		qc::VR_Corpse_ArmDying (self);
	}
	// float still = self.frame == self.vr_corpse_frame;
	still = self->frame == self->vr_corpse_frame;
	// self.vr_corpse_frame = self.frame;
	self.set (&qfields::vr_corpse_frame, self->frame);
	// float resting = (self.flags & FL_ONGROUND) || self.velocity == '0 0 0' || time > self.vr_corpse_since + 3;
	t0 = (float)((int)self->flags & (int)G->FL_ONGROUND_);
	t1 = t0 != 0.0f;
	if (!QI (t1))
	{
		t1 = qveq (self->velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	}
	resting = (t0 || t1) || G->time > (self->vr_corpse_since + 3.0f);
	// if((self.solid == SOLID_NOT || self.vr_corpse_dying) && still && resting)
	if ((((self->solid == G->cVR_OffHand) || self->vr_corpse_dying) && still) && resting)
	{
		// VR_Corpse_Arm(self);
		qc::VR_Corpse_Arm (self);
		// return;
		return;
	}
	// self.nextthink2 = time + 0.1;
	self.set (&qfields::nextthink2, G->time + 0.100000001f);
	// };
}

// combat.qc:888
float VR_Corpse_Clear (Ent e, glm::vec3 xFrom, glm::vec3 xDir, float xMax)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Corpse_Clear);
	float ternary;
	// traceline(xFrom, xFrom + xDir * xMax, TRUE, e);
	bi::traceline (xFrom, xFrom + (xDir * xMax), G->TRUE_, e);
	// return trace_fraction < 1 ? xMax * trace_fraction - 1 : xMax;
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
	float dyingHp, ternary, height, r, half, t7;
	glm::vec3 lo, hi, mid;
	// float dyingHp = e.vr_corpse_dying ? e.vr_corpse_hp : -1; // the damage it took dying counts
	if (E (e)->vr_corpse_dying != 0.0f)
	{
		ternary = E (e)->vr_corpse_hp;
	}
	else
	{
		ternary = -1.0f;
	}
	dyingHp = ternary;
	// e.vr_corpse_dying = 0; // (before VR_Corpse_Unwatch: it is a corpse now, not undone)
	e.set (&qfields::vr_corpse_dying, 0.0f);
	// VR_Corpse_Unwatch(e);
	qc::VR_Corpse_Unwatch (e);
	// vector lo = e.mins;
	lo = E (e)->mins;
	// vector hi = e.maxs;
	hi = E (e)->maxs;
	// float height = max(12, hi_z - lo_z);
	height = qbi::max_ (12.0f, hi.z - lo.z);
	// float r = max(12, min(max(hi_x, height * 0.4), hi_x + 16));
	r = qbi::max_ (12.0f, qbi::min_ (qbi::max_ (hi.x, height * 0.400000006f), hi.x + 16.0f));
	// lo_x = -r;
	lo.x = 0.0f - r;
	// lo_y = -r;
	lo.y = 0.0f - r;
	// hi_x = r;
	hi.x = r;
	// hi_y = r;
	hi.y = r;
	// if(e.flags & FL_SWIM)
	if ((float)((int)E (e)->flags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// float half = min(16, max(8, height * 0.25));
		half = qbi::min_ (16.0f, qbi::max_ (8.0f, height * 0.25f));
		// lo_z = -half;
		lo.z = 0.0f - half;
		// hi_z = half;
		hi.z = half;
		// else
		// hi_z = lo_z + min(24, max(12, height * 0.3));
	}
	else
	{
		hi.z = lo.z + qbi::min_ (24.0f, qbi::max_ (12.0f, height * 0.300000012f));
		// vector mid = e.origin;
	}
	mid = E (e)->origin;
	// mid_z = mid_z + (lo_z + hi_z) * 0.5;
	mid.z = mid.z + ((lo.z + hi.z) * 0.5f);
	// hi_x = max(e.maxs_x, VR_Corpse_Clear(e, mid, '1 0 0', r));
	F (OFS_RETURN) = qc::VR_Corpse_Clear (e, mid, glm::vec3 (1.0f, 0.0f, 0.0f), r);
	hi.x = qbi::max_ (E (e)->maxs.x, F (OFS_RETURN));
	// lo_x = min(e.mins_x, -VR_Corpse_Clear(e, mid, '-1 0 0', r));
	t7 = 0.0f - qc::VR_Corpse_Clear (e, mid, glm::vec3 (-1.0f, 0.0f, 0.0f), r);
	lo.x = qbi::min_ (E (e)->mins.x, t7);
	// hi_y = max(e.maxs_y, VR_Corpse_Clear(e, mid, '0 1 0', r));
	F (OFS_RETURN) = qc::VR_Corpse_Clear (e, mid, glm::vec3 (0.0f, 1.0f, 0.0f), r);
	hi.y = qbi::max_ (E (e)->maxs.y, F (OFS_RETURN));
	// lo_y = min(e.mins_y, -VR_Corpse_Clear(e, mid, '0 -1 0', r));
	t7 = 0.0f - qc::VR_Corpse_Clear (e, mid, glm::vec3 (0.0f, -1.0f, 0.0f), r);
	lo.y = qbi::min_ (E (e)->mins.y, t7);
	// VR_Corpse_Parts(e);
	qc::VR_Corpse_Parts (e);
	// e.vr_corpse = 2;
	e.set (&qfields::vr_corpse, 2.0f);
	// e.vr_corpse_hp = VR_Corpse_Health();
	e.set (&qfields::vr_corpse_hp, qc::VR_Corpse_Health ());
	// if(dyingHp >= 0)
	if (dyingHp >= 0.0f)
	{
		// e.vr_corpse_hp = min(e.vr_corpse_hp, dyingHp);
		e.set (&qfields::vr_corpse_hp, qbi::min_ (E (e)->vr_corpse_hp, dyingHp));
	}
	// if(e.health >= 0)
	if (E (e)->health >= 0.0f)
	{
		// e.health = -1; // dead meat: a rocket's direct hit looks for some health (T_MissileTouch)
		e.set (&qfields::health, -1.0f);
	}
	// e.solid = SOLID_NOT_BUT_TOUCHABLE;
	e.set (&qfields::solid, G->AID_LAVA_NAILS_);
	// e.takedamage = DAMAGE_YES; // not DAMAGE_AIM: no autoaim at it
	e.set (&qfields::takedamage, G->TRUE_);
	// setsize(e, lo, hi);
	bi::setsize (e, lo, hi);
	// if(e.think == eel_death16)
	if (E (e)->think == G->eel_death16)
	{
		// e.think = SUB_Null;
		e.set (&qfields::think, G->SUB_Null);
		// e.nextthink = 0;
		e.set (&qfields::nextthink, 0.0f);
	}
	// dprint("corpse: "); dprint(e.classname); dprint(" lies still, "); dprint(ftos(e.vr_corpse_hp));
	// dprint(" to gib, box "); dprint(vtos(lo)); dprint(" "); dprint(vtos(hi)); dprint("\n");
	game::dprint (qstr::corpse,
	              E (e)->classname,
	              qstr::lies_still,
	              E (e)->vr_corpse_hp,
	              qstr::to_gib_box,
	              lo,
	              qstr::space,
	              hi,
	              qstr::nl);
	// };
}

// combat.qc:960
float VR_Corpse_PositionalFactor (Ent targ)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Corpse_PositionalFactor);
	float head, limb, leg, f, body, t0;
	// if(cvar_hget(cvarh_vr_positional_damage) == 0)
	t0 = qbi::cvar_hget (G->cvarh_vr_positional_damage) == 0.0f;
	if (QI (t0))
	{
		// return 1;
		return 1.0f;
	}
	// float head = cvar_hget(cvarh_vr_headshot_mult);
	head = qbi::cvar_hget (G->cvarh_vr_headshot_mult);
	// float limb = cvar_hget(cvarh_vr_limbshot_mult);
	limb = qbi::cvar_hget (G->cvarh_vr_limbshot_mult);
	// float leg = cvar_hget(cvarh_vr_legshot_mult);
	leg = qbi::cvar_hget (G->cvarh_vr_legshot_mult);
	// float f = 1;
	f = 1.0f;
	// if(VR_Hit_Pellets() > 0)
	t0 = qc::VR_Hit_Pellets () > 0.0f;
	if (QI (t0))
	{
		// float body = VR_Hit_Pellets() - hit_pelparts_x - hit_pelparts_y - hit_pelparts_z;
		F (OFS_RETURN) = qc::VR_Hit_Pellets ();
		body = ((F (OFS_RETURN) - G->hit_pelparts.x) - G->hit_pelparts.y) - G->hit_pelparts.z;
		// f = (body + hit_pelparts_x * head + hit_pelparts_y * limb + hit_pelparts_z * leg) / VR_Hit_Pellets();
		t0 = (body + (G->hit_pelparts.x * head)) + (G->hit_pelparts.y * limb);
		t0 = t0 + (G->hit_pelparts.z * leg);
		f = t0 / qc::VR_Hit_Pellets ();
		// else if(VR_Hit_On(targ))
	}
	else
	{
		t0 = qc::VR_Hit_On (targ) != 0.0f;
		if (QI (t0))
		{
			// if(hit_zone == VR_REGION_HEAD)
			switch (qcpp_case (G->hit_zone))
			{
				case 1:
					// f = head;
					f = head;
					// else if(hit_zone == VR_REGION_ARM)
					break;
				case 2:
					// f = limb;
					f = limb;
					// else if(hit_zone == VR_REGION_LEG)
					break;
				case 3:
					// f = leg;
					f = leg;
					break;
			}
			// return max(0.1, f);
		}
	}
	return qbi::max_ (0.100000001f, f);
}

// combat.qc:1033
float VR_Hit_Class (Ent inflictor, Ent attacker)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Hit_Class);
	float c;
	bool t0;
	// if(inflictor == world)
	if (inflictor == G->world)
	{
		// return QVR_HITCLASS_SLAM;
		return G->QVR_HS_RIGHT_HIP_HOLSTER_;
	}
	// float c = VR_Corpse_DamageKind(inflictor, attacker);
	c = qc::VR_Corpse_DamageKind (inflictor, attacker);
	// if(c == QVR_CDMG_SHOTS || c == QVR_CDMG_NAILS) { return QVR_HITCLASS_PIERCE; }
	if ((c == G->TRUE_) || (c == G->VR_ATT_DAGGER_))
	{
		return G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
	}
	// if(c == QVR_CDMG_EXPLOSIONS) { return QVR_HITCLASS_BLAST; }
	if (c == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		return G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
	}
	// if(c == QVR_CDMG_LIGHTNING) { return QVR_HITCLASS_SHOCK; }
	if (c == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
	{
		return G->AID_PLASMA_;
	}
	// if(c == QVR_CDMG_BLADES || c == QVR_CDMG_CHAINSAW) { return QVR_HITCLASS_BLADE; }
	if ((c == G->AID_PLASMA_) || (c == G->FL_CLIENT_))
	{
		return G->VR_ATT_DAGGER_;
	}
	// if(c == QVR_CDMG_FIRE) { return QVR_HITCLASS_BURN; }
	if (c == G->MOVETYPE_BOUNCE_)
	{
		return G->AID_LAVA_NAILS_;
	}
	// if(c == QVR_CDMG_BLUNT || c == QVR_CDMG_FISTS || c == QVR_CDMG_PROPS || c == QVR_CDMG_BASH)
	t0 = (c == G->AID_LAVA_NAILS_) || (c == G->QVR_HS_RIGHT_HIP_HOLSTER_);
	t0 = t0 || (c == G->QVR_HS_RIGHT_UPPER_HOLSTER_);
	if (t0 || (c == G->IID_WETSUIT_))
	{
		// return QVR_HITCLASS_BLUNT;
		return G->TRUE_;
	}
	// return QVR_HITCLASS_NONE;
	return 0.0f;
}

// combat.qc:1055
float VR_Hit_Bleeds (Ent inflictor, Ent attacker)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Hit_Bleeds);
	float t1 = F (77998); // (read before written on a path: the VM's slot)
	float t0;
	// return inflictor != world && !VR_Hit_Bloodless() && VR_Hit_Class(inflictor, attacker) != QVR_HITCLASS_BURN;
	t0 = inflictor != G->world;
	if (QI (t0))
	{
		t1 = !qc::VR_Hit_Bloodless ();
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		F (OFS_RETURN) = qc::VR_Hit_Class (inflictor, attacker);
		t1 = F (OFS_RETURN) != G->AID_LAVA_NAILS_;
	}
	// (sysdmg: and not a bloodless inflictor's: the laser's sear, a flame)
	return t0 && t1 && !(VR_Hit_InflictorFlags (inflictor) & dmgf::bloodless);
}

// combat.qc:1065
float VR_Hit_TargetBleeds (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Hit_TargetBleeds);
	float t0, t1;
	// if(!(e.flags & (FL_MONSTER | FL_CLIENT)) || e.vr_gib || e.model == string_null || VR_Dummy_Clean(e))
	t1 = E (e)->vr_gib;
	t0 = (!(float)((int)E (e)->flags & (int)40.0f)) || t1;
	if (!QI (t0))
	{
		t1 = QCPP_SEQ (E (e)->model, G->string_null);
	}
	if ((t0 || t1) || qc::VR_Dummy_Clean (e))
	{
		// return FALSE;
		return 0.0f;
	}
	// return !((e.th_die == knight_die || e.th_die == hknight_die) && (e.spawnflags & 2));
	return qc::VR_Hit_Statue (e) == 0.0f;
}

// sysaudit2: a statue: Rogue's stone knights (a knight's or a death knight's death, spawnflags 2). The one rule: it
// bleeds for no hit (VR_Hit_TargetBleeds) and is stone to every hit's effects (VR_MaterialOf).
float VR_Hit_Statue (Ent e)
{
	QCPP_VM ();
	return ((E (e)->th_die == G->knight_die || E (e)->th_die == G->hknight_die) && ((int)E (e)->spawnflags & 2) != 0)
	           ? 1.0f
	           : 0.0f;
}

// combat.qc:1078
float VR_Hit_ShotKind (Ent inflictor, Ent attacker, float xElse)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Hit_ShotKind);
	float t1 = F (77998); // (read before written on a path: the VM's slot)
	float ternary;
	bool t0;
	// if(hit_kind == QVR_HITKIND_SHOT && VR_Hit_Class(inflictor, attacker) == QVR_HITCLASS_PIERCE)
	t0 = G->hit_kind == G->AID_LAVA_NAILS_;
	if (t0)
	{
		F (OFS_RETURN) = qc::VR_Hit_Class (inflictor, attacker);
		t1 = F (OFS_RETURN) == G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
	}
	if (t0 && t1)
	{
		// return hit_proj ? VR_HIT_NAIL : VR_HIT_BULLET;
		if (G->hit_proj != 0.0f)
		{
			ternary = 1.0f;
			return ternary;
		}
		ternary = 0.0f;
		return ternary;
	}
	// return xElse;
	return xElse;
}

// combat.qc:1089
float VR_Hit_BlowKind (Ent inflictor, Ent attacker, float xElse)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Hit_BlowKind);
	float c;
	// float c = VR_Hit_Class(inflictor, attacker);
	c = qc::VR_Hit_Class (inflictor, attacker);
	// if(c == QVR_HITCLASS_BLADE)
	if (c == G->VR_ATT_DAGGER_)
	{
		// return VR_HIT_BLADE;
		return 6.0f;
	}
	// if(c == QVR_HITCLASS_BLUNT)
	if (c == G->TRUE_)
	{
		// return VR_HIT_BASH;
		return 9.0f;
	}
	// return xElse;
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
	// if(!cvar_hget(cvarh_vr_corpse_gib))
	t0 = qbi::cvar_hget (G->cvarh_vr_corpse_gib);
	if (!QI (t0))
	{
		// targ.vr_corpse = 0;
		targ.set (&qfields::vr_corpse, 0.0f);
		// targ.vr_corpse_dying = 0;
		targ.set (&qfields::vr_corpse_dying, 0.0f);
		// targ.takedamage = DAMAGE_NO;
		targ.set (&qfields::takedamage, 0.0f);
		// targ.solid = SOLID_NOT;
		targ.set (&qfields::solid, 0.0f);
		// setorigin(targ, targ.origin);
		bi::setorigin (targ, E (targ)->origin);
		// return FALSE;
		return 0.0f;
	}
	// if(damage <= 0)
	if (damage <= 0.0f)
	{
		// return FALSE;
		return 0.0f;
	}
	// if(attacker.super_damage_finished > time)
	if (E (attacker)->super_damage_finished > G->time)
	{
		// damage = damage * 4;
		damage = damage * 4.0f;
	}
	// VR_Wound_Hit(targ, inflictor, attacker, ceil(damage));
	F (OFS_RETURN) = qbi::ceil (damage);
	qc::VR_Wound_Hit (targ, inflictor, attacker, F (OFS_RETURN));
	// damage = damage / VR_Corpse_PositionalFactor(targ);
	damage = damage / qc::VR_Corpse_PositionalFactor (targ);
	// VR_AgArmor_Guard(targ); // (no cut or pop under a corpse's unbroken plate: vr_agarmor.qc)
	qc::VR_AgArmor_Guard (targ);
	// if(targ.vr_ar_type > 0)
	if (E (targ)->vr_ar_type > 0.0f)
	{
		// damage = VR_AgArmor_Damage(targ, inflictor, attacker, damage, FALSE);
		damage = qc::VR_AgArmor_Damage (targ, inflictor, attacker, damage, G->cVR_OffHand);
		// if(damage <= 0)
		if (damage <= 0.0f)
		{
			// return TRUE;
			return G->TRUE_;
		}
		// if(vr_decap_ent == targ && vr_decap_time == time && (vr_decap_limb >= 0 || !targ.vr_headless))
	}
	t1 = G->vr_decap_time == G->time;
	t0 = (G->vr_decap_ent == targ) && t1;
	if (QI (t0))
	{
		t1 = G->vr_decap_limb >= 0.0f || !E (targ)->vr_headless;
	}
	if (t0 && t1)
	{
		// vr_decap_ent = world;
		G->vr_decap_ent = G->world;
		// if(vr_decap_limb >= 0)
		if (G->vr_decap_limb >= 0.0f)
		{
			// if(VR_Decap_Roll(targ) && VR_Limb_Cut(targ, vr_decap_by, vr_decap_vel, vr_decap_how, vr_decap_limb, FALSE))
			t0 = qc::VR_Decap_Roll (targ);
			if (t0 != 0.0f)
			{
				F (OFS_RETURN) = qc::VR_Limb_Cut (targ, G->vr_decap_by, G->vr_decap_vel, G->vr_decap_how, G->vr_decap_limb, G->cVR_OffHand);
			}
			if (!(t0 && F (OFS_RETURN)))
				goto s90050;
			// return TRUE;
			return G->TRUE_;
		}
		// else if(VR_Decap_Roll(targ) && VR_Decap_Cut(targ, vr_decap_by, vr_decap_vel, vr_decap_how))
		t0 = qc::VR_Decap_Roll (targ);
		if (t0 != 0.0f)
		{
			F (OFS_RETURN) = qc::VR_Decap_Cut (targ, G->vr_decap_by, G->vr_decap_vel, G->vr_decap_how);
		}
		if (t0 && F (OFS_RETURN))
		{
			// return TRUE;
			return G->TRUE_;
		}
		// if(hit_kind == QVR_HITKIND_SPLASH)
	}
s90050:
	if (G->hit_kind == G->QVR_HS_RIGHT_HIP_HOLSTER_)
	{
		// VR_Limb_BlastPops(targ, FALSE);
		qc::VR_Limb_BlastPops (targ, G->cVR_OffHand);
	}
	// VR_SmallGib_Hit(targ, inflictor, attacker, damage); // (the chainsaw always; Quad always)
	qc::VR_SmallGib_Hit (targ, inflictor, attacker, damage);
	// float kind = VR_Corpse_DamageKind(inflictor, attacker);
	kind = qc::VR_Corpse_DamageKind (inflictor, attacker);
	// float kindMult = VR_Corpse_DamageKindMult(kind);
	kindMult = qc::VR_Corpse_DamageKindMult (kind);
	// damage = damage * kindMult;
	damage = damage * kindMult;
	// string kindName = VR_Corpse_DamageKindName(kind);
	kindName = qc::VR_Corpse_DamageKindName (kind).id ();
	// damage = VR_Limb_CorpseWear(targ, inflictor, attacker, damage, kind);
	damage = qc::VR_Limb_CorpseWear (targ, inflictor, attacker, damage, kind);
	// if(damage <= 0)
	if (damage <= 0.0f)
	{
		// return TRUE;
		return G->TRUE_;
	}
	// if(vr_corpse_bodyscale > 0)
	if (G->vr_corpse_bodyscale > 0.0f)
	{
		// damage = damage * vr_corpse_bodyscale;
		damage = damage * G->vr_corpse_bodyscale;
	}
	// if(VR_Corpse_NoGib(1))
	t0 = qc::VR_Corpse_NoGib (1.0f) != 0.0f;
	if (QI (t0))
	{
		// inflictor.classname, kindName, kindMult, damage));
		bi::dprint (bi::sprintf (qstr::corpse_s_hit_by_s_s,
		                         E (targ)->classname.bits (),
		                         E (inflictor)->classname.bits (),
		                         kindName,
		                         kindMult,
		                         damage));
		// return TRUE;
		return G->TRUE_;
	}
	// targ.vr_corpse_hp = targ.vr_corpse_hp - damage;
	targ.set (&qfields::vr_corpse_hp, E (targ)->vr_corpse_hp - damage);
	// float overkill = cvar_hget(cvarh_vr_corpse_gib_overkill);
	overkill = qbi::cvar_hget (G->cvarh_vr_corpse_gib_overkill);
	// float blast = ((kind == QVR_CDMG_EXPLOSIONS) || (hit_kind == QVR_HITKIND_SPLASH));
	blast = (kind == G->QVR_HS_LEFT_SHOULDER_HOLSTER_) || (G->hit_kind == G->QVR_HS_RIGHT_HIP_HOLSTER_);
	// float gibs = (targ.vr_corpse_hp <= 0);
	gibs = E (targ)->vr_corpse_hp <= 0.0f;
	// if((overkill > 0) && !blast)
	t1 = !blast;
	if ((overkill > 0.0f) && t1)
	{
		// float hitMin = max(0, cvar_hget(cvarh_vr_corpse_gib_hit_min));
		hitMin = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_corpse_gib_hit_min));
		// gibs = ((damage >= overkill) || (gibs && (damage >= hitMin)));
		gibs = damage >= overkill || (gibs && (damage >= hitMin));
	}
	// vr_corpse_last_hit = damage;
	G->vr_corpse_last_hit = damage;
	// vr_corpse_last_gibbed = gibs;
	G->vr_corpse_last_gibbed = gibs;
	// inflictor.classname != "" ? inflictor.classname : inflictor.model, kindName, kindMult, damage,
	if (QI (QCPP_SNE (E (inflictor)->classname, qstr::empty)))
	{
		ternary = E (inflictor)->classname.id ();
	}
	else
	{
		ternary = E (inflictor)->model.id ();
		// max(0, targ.vr_corpse_hp), ((targ.vr_corpse_hp <= 0) && !gibs) ? " (worn out, but too small a hit to gib it)" : ""));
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
	// if(gibs)
	if (gibs != 0.0f)
	{
		// VR_Corpse_Gib(targ, inflictor, attacker, damage);
		qc::VR_Corpse_Gib (targ, inflictor, attacker, damage);
	}
	// return TRUE;
	return G->TRUE_;
}

// combat.qc:1234
void VR_Corpse_Gib (Ent c, Ent inflictor, Ent attacker, float damage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Corpse_Gib);
	float ternary, dm, ternary_77509, t0, t1;
	glm::vec3 dir, v0;
	// VR_Highlight_CorpseGib(c, inflictor, attacker);
	qc::VR_Highlight_CorpseGib (c, inflictor, attacker);
	// VR_Corpse_Parts(c);
	qc::VR_Corpse_Parts (c);
	// vector dir = '0 0 0';
	dir = glm::vec3 (0.0f, 0.0f, 0.0f);
	// if(inflictor != world && inflictor != c)
	t1 = inflictor != c;
	if ((inflictor != G->world) && t1)
	{
		// dir = normalize((c.absmin + c.absmax) * 0.5 - (inflictor.absmin + inflictor.absmax) * 0.5);
		v0 = (E (c)->absmin + E (c)->absmax) * 0.5f;
		dir = qbi::normalize (v0 - ((E (inflictor)->absmin + E (inflictor)->absmax) * 0.5f));
	}
	// dprint("corpse: "); dprint(c.classname); dprint(" gibbed (kills: "); dprint(ftos(killed_monsters));
	game::dprint (qstr::corpse, E (c)->classname, qstr::gibbed_kills, G->killed_monsters);
	// dprint(sprintf(", gib speed x%.2f)\n", vr_gib_speed > 0 ? vr_gib_speed : 1));
	if (G->vr_gib_speed > 0.0f)
	{
		ternary = G->vr_gib_speed;
	}
	else
	{
		ternary = 1.0f;
	}
	bi::dprint (bi::sprintf (qstr::gib_speed_x_2f_nl, ternary));
	// entity oldSelf = self;
	// self = c;
	const SelfScope selfScope (c);
	// vr_sgib_corpsegib = TRUE;
	G->vr_sgib_corpsegib = G->TRUE_;
	// self.vr_corpse = 0;
	game::self ().set (&qfields::vr_corpse, 0.0f);
	// self.vr_corpse_placed = 0; // (a mapper's corpse no more: vr_mg_corpses.qc)
	game::self ().set (&qfields::vr_corpse_placed, 0.0f);
	// self.vr_corpse_dying = 0; // (gibbed dying: its death code stops, ThrowHead's think instead)
	game::self ().set (&qfields::vr_corpse_dying, 0.0f);
	// self.vr_corpse_hp = 0;
	game::self ().set (&qfields::vr_corpse_hp, 0.0f);
	// self.takedamage = DAMAGE_NO;
	game::self ().set (&qfields::takedamage, 0.0f);
	// damage_inflictor = inflictor; // the gibs fly away from it (VelocityForDamage)
	G->damage_inflictor = inflictor;
	// damage_attacker = attacker;
	G->damage_attacker = attacker;
	// float dm = damage >= 60 ? -100 : -40; // a hard blow throws them further
	if (damage >= 60.0f)
	{
		ternary_77509 = -100.0f;
	}
	else
	{
		ternary_77509 = -40.0f;
	}
	dm = ternary_77509;
	// VR_BloodMist((self.absmin + self.absmax) * 0.5, dir, 1.5);
	qc::VR_BloodMist ((E (G->self)->absmin + E (G->self)->absmax) * 0.5f, dir, 1.5f);
	// sound(self, CHAN_VOICE, "player/udeath.wav", 1, ATTN_NORM);
	qc::sound (G->self, G->VR_ATT_DAGGER_, qstr::player_udeath_wav, 1.0f, G->TRUE_);
	// ThrowGib(vr_corpse_gib1, dm);
	qc::ThrowGib (game::self (), G->vr_corpse_gib1, dm);
	// ThrowGib(vr_corpse_gib2, dm);
	qc::ThrowGib (game::self (), G->vr_corpse_gib2, dm);
	// ThrowGib(vr_corpse_gib3, dm);
	qc::ThrowGib (game::self (), G->vr_corpse_gib3, dm);
	// if(vr_corpse_head != "" && !self.vr_headless) // (beheaded: its head is gone already, vr_decap.qc)
	t0 = QCPP_SNE (G->vr_corpse_head, qstr::empty);
	if (QI (t0))
	{
		t1 = !E (G->self)->vr_headless;
	}
	if (t0 && t1)
	{
		// ThrowHead(vr_corpse_head, dm);
		qc::ThrowHead (game::self (), G->vr_corpse_head, dm);
		// if(self.vr_gib)
		if (E (G->self)->vr_gib != 0.0f)
		{
			// self.solid = SOLID_NOT_BUT_TOUCHABLE; // grabbable (VR_MakeGibGrabbable)
			game::self ().set (&qfields::solid, G->AID_LAVA_NAILS_);
		}
		// else
		// VR_SmallGib_Gibbed(dm); // (ThrowHead's, with a head)
	}
	else
	{
		qc::VR_SmallGib_Gibbed (game::self (), dm);
		// if(self.vr_ar_type > 0)
		if (E (G->self)->vr_ar_type > 0.0f)
		{
			// VR_AgArmor_Shed(self, dm); // (and its armour's plates left: vr_agarmor.qc)
			qc::VR_AgArmor_Shed (game::self (), G->self, dm);
		}
		// VR_Limb_GibAll(dm); // (and its own limbs: vr_gib_limbs, vr_limbs.qc)
		qc::VR_Limb_GibAll (game::self (), dm);
		// self.solid = SOLID_NOT;
		game::self ().set (&qfields::solid, 0.0f);
		// self.model = string_null;
		game::self ().set (&qfields::model, G->string_null);
		// self.modelindex = 0;
		game::self ().set (&qfields::modelindex, 0.0f);
		// setorigin(self, self.origin);
		bi::setorigin (G->self, E (G->self)->origin);
		// self.think = SUB_Remove;
		game::self ().set (&qfields::think, G->SUB_Remove);
		// self.nextthink = time + 0.1;
		game::self ().set (&qfields::nextthink, G->time + 0.100000001f);
		// vr_sgib_corpsegib = FALSE;
	}
	G->vr_sgib_corpsegib = G->cVR_OffHand;
	// self = oldSelf;
	// };
}

// combat.qc:1314
void VR_Corpse_Struck (float xHand, Ent c, glm::vec3 at, glm::vec3 dir, float speed, float xBlunt)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Corpse_Struck);
	float t1 = F (77512); // (read before written on a path: the VM's slot)
	float dmg, t0, t4, t9;
	int ternary;
	// if(c == world || !c.takedamage || time < c.vr_corpse_struck + 0.35)
	t0 = c == G->world;
	if (!QI (t0))
	{
		t1 = !E (c)->takedamage;
	}
	if ((t0 || t1) || G->time < (E (c)->vr_corpse_struck + 0.349999994f))
	{
		// return;
		return;
	}
	// if(VR_Ragdoll_HandSpares(c, self, xHand) || VR_Throw_SparedBlows(c, self) || !VR_Throw_HandMayStrike(self, xHand))
	t0 = qc::VR_Ragdoll_HandSpares (c, G->self, xHand);
	t1 = t0 != 0.0f;
	if (!QI (t1))
	{
		F (OFS_RETURN) = qc::VR_Throw_SparedBlows (c, G->self);
	}
	if ((t0 || F (OFS_RETURN)) || !qc::VR_Throw_HandMayStrike (G->self, xHand))
	{
		// return;
		return;
	}
	// c.vr_corpse_struck = time;
	c.set (&qfields::vr_corpse_struck, G->time);
	// if(!xBlunt && VR_Decap_CorpseBlow(c, xHand, at))
	if (!xBlunt && qc::VR_Decap_CorpseBlow (c, xHand, at))
	{
		// haptic(xHand, 0.0, 0.15, 60, 0.9);
		bi::haptic (xHand, 0.0f, 0.150000006f, 60.0f, 0.899999976f);
		// return;
		return;
	}
	// float dmg = VR_Gib_StrikeDamage(speed);
	dmg = qc::VR_Gib_StrikeDamage (speed);
	// if(!VRIsHandWeaponless(self, xHand))
	if (!(((E (G->self)->weapon * (xHand != G->cVR_OffHand)) + (E (G->self)->weapon2 * (xHand == G->cVR_OffHand))) == 0.0f))
	{
		// dmg = dmg * 1.5;
		dmg = dmg * 1.5f;
	}
	// vr_corpse_bodyscale = VR_Corpse_BlowDamage(xHand, speed, VR_Melee_Thing(self, xHand)) / max(0.01, dmg);
	F (OFS_RETURN) = qc::VR_Melee_Thing (G->self, xHand);
	F (OFS_RETURN) = qc::VR_Corpse_BlowDamage (game::self (), xHand, speed, F (OFS_RETURN));
	t4 = F (OFS_RETURN);
	G->vr_corpse_bodyscale = t4 / qbi::max_ (0.00999999978f, dmg);
	// VR_Teeth_CorpseBlow(c, xHand, at, dir, speed, dmg); // VR: a punch to its ragdoll's face knocks teeth out (vr_teeth.qc)
	qc::VR_Teeth_CorpseBlow (game::self (), c, xHand, at, dir, speed, dmg);
	// VR_SoundVaried(self, VRGetHandChannel(xHand), VRIsHandWeaponless(self, xHand) ? "fisthit.wav" : "player/axhit2.wav", 0.8, ATTN_NORM);
	t9 = (G->FL_CLIENT_ * (xHand != G->cVR_OffHand)) + (G->QVR_HS_RIGHT_UPPER_HOLSTER_ * (xHand == G->cVR_OffHand));
	if ((((E (G->self)->weapon * (xHand != G->cVR_OffHand)) + (E (G->self)->weapon2 * (xHand == G->cVR_OffHand))) ==
	     0.0f) != 0.0f)
	{
		ternary = qstr::fisthit_wav.id ();
	}
	else
	{
		ternary = qstr::player_axhit2_wav.id ();
	}
	qc::VR_SoundVaried (G->self, t9, Str (ternary), 0.800000012f, G->TRUE_);
	// VR_Blunt_HitLayer(self, VRGetHandChannel(xHand), c);
	qc::VR_Blunt_HitLayer (G->self,
	                       (G->FL_CLIENT_ * (xHand != G->cVR_OffHand)) +
	                           (G->QVR_HS_RIGHT_UPPER_HOLSTER_ * (xHand == G->cVR_OffHand)),
	                       c);
	// haptic(xHand, 0.0, 0.1, 60, 0.7);
	bi::haptic (xHand, 0.0f, 0.100000001f, 60.0f, 0.699999988f);
	// SpawnBlood(at, dir * 40, dmg);
	qc::SpawnBlood (at, dir * 40.0f, dmg);
	// VR_Hit_Begin(QVR_HITKIND_MELEE, xHand, at, dir);
	qc::VR_Hit_Begin (G->TRUE_, xHand, at, dir);
	// VR_Hit_SetZone(c, -1, at);
	qc::VR_Hit_SetZone (c, -1.0f, at);
	// vr_melee_blunt = xBlunt; // a blunt blow: its corpse damage kind (VR_Corpse_DamageKind), its round dent (VR_Wound_Hit)
	G->vr_melee_blunt = xBlunt;
	// T_Damage(c, self, self, dmg);
	qc::T_Damage (c, G->self, G->self, dmg);
	// vr_melee_blunt = FALSE;
	G->vr_melee_blunt = G->cVR_OffHand;
	// vr_corpse_bodyscale = 0;
	G->vr_corpse_bodyscale = 0.0f;
	// VR_Hit_End();
	qc::VR_Hit_End ();
	// VR_Burn_FromThing(c, VR_Carry_Held(self, xHand), self, at, dir);
	I (OFS_RETURN) = qc::VR_Carry_Held (G->self, xHand).ofs ();
	qc::VR_Burn_FromThing (c, Ent (QI (F (OFS_RETURN))), G->self, at, dir);
	// VR_HotBlade_Struck(self, xHand, c, FALSE, at, dir);
	qc::VR_HotBlade_Struck (G->self, xHand, c, G->cVR_OffHand, at, dir);
	// };
}

// combat.qc:1371
void VR_Corpse_StrikeFrame (float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Corpse_StrikeFrame);
	float t1 = F (77537); // (read before written on a path: the VM's slot)
	float speed, thing, bodyHit, ternary, least, blunt, dealt, toward, t0;
	int c;
	glm::vec3 vel, bodyV, dir, hand, at, to, v3, v6;
	// if(!cvar_hget(cvarh_vr_corpse_gib) || !self.ishuman || self.health <= 0)
	t0 = !qbi::cvar_hget (G->cvarh_vr_corpse_gib);
	if (!QI (t0))
	{
		t1 = !E (G->self)->ishuman;
	}
	if ((t0 || t1) || E (G->self)->health <= 0.0f)
	{
		// return;
		return;
	}
	// vector vel = VRGetHandVel(xHand);
	vel = (E (G->self)->handvel * float (xHand != G->cVR_OffHand)) +
	      (E (G->self)->offhandvel * float (xHand == G->cVR_OffHand));
	// float speed = vlen(vel);
	speed = qbi::vlen (vel);
	// float thing = VR_Melee_Thing(self, xHand);
	thing = qc::VR_Melee_Thing (G->self, xHand);
	// float bodyHit = VR_Melee_BodyCarries(xHand, thing) ? max(0, cvar_hget(cvarh_vr_melee_body_speed)) : 0;
	t1 = qc::VR_Melee_BodyCarries (game::self (), xHand, thing) != 0.0f;
	if (QI (t1))
	{
		t1 = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_melee_body_speed));
		ternary = t1;
	}
	else
	{
		ternary = 0.0f;
	}
	bodyHit = ternary;
	// vector bodyV = self.velocity * (1 / VRMetersToUnits());
	v3 = E (G->self)->velocity;
	t1 = 1.0f / qc::VRMetersToUnits ();
	bodyV = v3 * t1;
	// float least = max(0.1, cvar_hget(cvarh_vr_melee_speed));
	least = qbi::max_ (0.100000001f, qbi::cvar_hget (G->cvarh_vr_melee_speed));
	// if(speed + vlen(bodyV) * bodyHit < least)
	t1 = qbi::vlen (bodyV) * bodyHit;
	if ((speed + t1) < least)
	{
		// return;
		return;
	}
	// if(thing == VR_MTHING_NONE)
	if (thing == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
	{
		// return;
		return;
	}
	// vector dir = normalize(vel + bodyV * bodyHit);
	dir = qbi::normalize (vel + (bodyV * bodyHit));
	// vector hand = VRGetHandPos(xHand);
	hand = (E (G->self)->handpos * float (xHand != G->cVR_OffHand)) +
	       (E (G->self)->offhandpos * float (xHand == G->cVR_OffHand));
	// entity c = world;
	c = G->world.ofs ();
	// vector at = hand;
	at = hand;
	// float blunt = FALSE;
	blunt = 0.0f;
	// traceline(hand - dir * 6, hand + dir * 8, MOVE_HITGIBS | MOVE_HITMODEL_MELEE, self); // VR: the corpse's model (precise hits)
	bi::traceline (hand - (dir * 6.0f),
	               hand + (dir * 8.0f),
	               (float)((int)G->QVR_VRBITS0_MAINHAND_RELOADING_ | (int)G->MOVE_HITMODEL_MELEE_),
	               G->self);
	// if(trace_ent.vr_corpse == 2 || trace_ent.vr_corpse_dying)
	if ((E (G->trace_ent)->vr_corpse == 2.0f) || E (G->trace_ent)->vr_corpse_dying)
	{
		// c = trace_ent;
		c = G->trace_ent.ofs ();
		// at = trace_endpos;
		at = G->trace_endpos;
		// else
		// c = VR_Corpse_StrikeLine(self, xHand, dir);
	}
	else
	{
		c = qc::VR_Corpse_StrikeLine (G->self, xHand, dir).ofs ();
		// at = vr_cstrike_at;
		at = G->vr_cstrike_at;
		// blunt = vr_cstrike_blunt;
		blunt = G->vr_cstrike_blunt;
		// float dealt = speed;
	}
	dealt = speed;
	// if(bodyHit > 0)
	if (bodyHit > 0.0f)
	{
		// vector to = normalize(at - self.origin);
		to = qbi::normalize (at - E (G->self)->origin);
		// float toward = max(0, bodyV * to);
		toward = qbi::max_ (0.0f, qdot (bodyV, to));
		// dealt = vlen(vel + to * toward * max(0, cvar_hget(cvarh_vr_melee_body_damage)));
		v6 = to * toward;
		v6 = v6 * qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_melee_body_damage));
		dealt = qbi::vlen (vel + v6);
		// speed = vlen(vel + to * toward * bodyHit);
		speed = qbi::vlen (vel + ((to * toward) * bodyHit));
		// if(speed < least)
		if (speed < least)
		{
			// return;
			return;
		}
		// VR_Embed_Blow(xHand, VR_Blow(xHand), c, at, dir, speed, -1); // (it may stay in: vr_embedhold.qc)
	}
	qc::VR_Embed_Blow (game::self (), xHand, Ent (QI (qc::VR_Blow (game::self (), xHand).bits ())), Ent (c), at, dir, speed, -1.0f);
	// VR_Corpse_Struck(xHand, c, at, dir, dealt, blunt);
	qc::VR_Corpse_Struck (xHand, Ent (c), at, dir, dealt, blunt);
	// VR_Embed_BlowsDone(xHand);
	qc::VR_Embed_BlowsDone (xHand);
	// };
}

// combat.qc:1440
float getVRMeleeBloodlust ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::getVRMeleeBloodlust);
	// return cvar_hget(cvarh_vr_melee_bloodlust);
	F (OFS_PARM0) = G->cvarh_vr_melee_bloodlust;
	QCPP_BUILTIN (90603, 1, 241); // cvar_hget
	return F (OFS_RETURN);
}

// combat.qc:1474
void VR_Monster_Fall (Ent m, float xSpeed)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Monster_Fall);
	float t1 = F (78030); // (read before written on a path: the VM's slot)
	float drop, dmg, t0;
	int ternary;
	// if(m.health <= 0 || !(m.flags & FL_MONSTER) || !m.takedamage || time < m.vr_fall_time)
	t0 = E (m)->health <= 0.0f;
	if (!QI (t0))
	{
		t1 = !(float)((int)E (m)->flags & (int)G->FL_MONSTER_);
	}
	t0 = t0 || t1;
	if (!QI (t0))
	{
		t1 = !E (m)->takedamage;
	}
	if ((t0 || t1) || G->time < E (m)->vr_fall_time)
	{
		// return;
		return;
	}
	// float drop = xSpeed * xSpeed / (2 * max(1, cvar_hget(cvarh_sv_gravity)));
	t0 = xSpeed * xSpeed;
	t1 = 2.0f * qbi::max_ (1.0f, qbi::cvar_hget (G->cvarh_sv_gravity));
	drop = t0 / t1;
	// if(drop <= VR_SHOVE_SAFEFALL)
	if (drop <= G->MIN_CHARMER_DISTANCE_)
	{
		// return;
		return;
	}
	// m.vr_fall_time = time + 0.5;
	m.set (&qfields::vr_fall_time, G->time + 0.5f);
	// float dmg = (drop - VR_SHOVE_SAFEFALL) * 0.4;
	dmg = (drop - G->MIN_CHARMER_DISTANCE_) * 0.400000006f;
	// m.vr_knockdown ? " (knocked down)" : ""));
	if (E (m)->vr_knockdown != 0.0f)
	{
		ternary = qstr::knocked_down.id ();
	}
	else
	{
		ternary = qstr::empty.id ();
	}
	bi::dprint (bi::sprintf (qstr::fall_s_landed_at_g_u, E (m)->classname.bits (), xSpeed, drop, dmg, ternary));
	// T_Damage(m, world, world, dmg);
	qc::T_Damage (m, G->world, G->world, dmg);
	// VR_AG_FallLanded(m, xSpeed);
	qc::VR_AG_FallLanded (m, xSpeed);
	// };
}

// combat.qc:1498
void VR_Shove_Start (Ent e, glm::vec3 xDir, float xSpeed)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Shove_Start);
	float t0, t1;
	int s;
	// if(VR_IsDummy(e) && cvar_hget(cvarh_vr_dummy_anchored))
	t0 = qc::VR_IsDummy (e);
	t1 = t0 != 0.0f;
	if (QI (t1))
	{
		F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_dummy_anchored);
	}
	if (t0 && F (OFS_RETURN))
	{
		// return; // (vr_dummy_anchored: it stays where it stands)
		return;
	}
	// entity s = e.vr_shove;
	s = E (e)->vr_shove.ofs ();
	// if(s == world || s.classname != "vr_shove" || s.owner != e)
	t0 = s == G->world.ofs ();
	if (!QI (t0))
	{
		t1 = QCPP_SNE (E (s)->classname, qstr::vr_shove);
	}
	if ((t0 || t1) || E (s)->owner != e)
	{
		// s = spawn();
		s = bi::spawn ().ofs ();
		// s.classname = "vr_shove";
		Ent (s).set (&qfields::classname, qstr::vr_shove);
		// s.owner = e;
		Ent (s).set (&qfields::owner, e);
		// s.pos1 = e.origin; // the highest it has been since it was last on the ground
		Ent (s).set (&qfields::pos1, E (e)->origin);
		// s.oldorigin = e.origin; // where it was shoved from (vr_knockdown_debug: how far it went, VR_Shove_End)
		Ent (s).set (&qfields::oldorigin, E (e)->origin);
		// e.vr_shove = s;
		e.set (&qfields::vr_shove, Ent (s));
	}
	// s.movedir = xDir;
	Ent (s).set (&qfields::movedir, xDir);
	// s.speed = xSpeed;
	Ent (s).set (&qfields::speed, xSpeed);
	// s.ltime = time + 3;
	Ent (s).set (&qfields::ltime, G->time + 3.0f);
	// s.think = VR_Shove_Think;
	Ent (s).set (&qfields::think, G->VR_Shove_Think);
	// s.nextthink = time;
	Ent (s).set (&qfields::nextthink, G->time);
	// };
}

// combat.qc:1522
void VR_Shove_Landed (Ent m, float xDrop)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Shove_Landed);
	float dmg;
	// float dmg = VR_Liquid_LandDamage(VR_Liquid_AtFeet(m)); // (vr_liquids.qc)
	dmg = qc::VR_Liquid_LandDamage (qc::VR_Liquid_AtFeet (m));
	// if(xDrop > 24 || dmg > 0)
	if ((xDrop > 24.0f) || (dmg > 0.0f))
	{
		// dprint("shove: "); dprint(m.classname); dprint(" landed from "); dprint(ftos(xDrop)); dprint(" units, ");
		// dprint(ftos(dmg)); dprint(" damage\n");
		game::dprint (qstr::shove, E (m)->classname, qstr::landed_from, xDrop, qstr::units, dmg, qstr::damage_nl);
	}
	// if(dmg > 0)
	if (dmg > 0.0f)
	{
		// T_Damage(m, world, world, dmg);
		qc::T_Damage (m, G->world, G->world, dmg);
	}
	// };
}

// combat.qc:1538
void VR_Shove_End (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Shove_End);
	float t0, t2;
	glm::vec3 went;
	// if(cvar_hget(cvarh_vr_knockdown_debug) && self.owner.vr_shove == self && !self.owner.vr_knockdown)
	t0 = qbi::cvar_hget (G->cvarh_vr_knockdown_debug);
	t2 = t0 != 0.0f;
	if (QI (t2))
	{
		t2 = E (self->owner)->vr_shove == self;
	}
	t0 = t0 && t2;
	if (QI (t0))
	{
		t2 = !E (self->owner)->vr_knockdown;
	}
	if (t0 && t2)
	{
		// vector went = self.owner.origin - self.oldorigin;
		went = E (self->owner)->origin - self->oldorigin;
		// went_z = 0;
		went.z = 0.0f;
		// dprint(sprintf("shove slide: %s went %.1f units standing\n", self.owner.classname, vlen(went)));
		t0 = self->owner.bits ();
		bi::dprint (bi::sprintf (qstr::shove_slide_s_went_1f_units, E (QI (t0))->classname.bits (), qbi::vlen (went)));
	}
	// if(self.owner.vr_shove == self)
	if (E (self->owner)->vr_shove == self)
	{
		// self.owner.vr_shove = world;
		self->owner.set (&qfields::vr_shove, G->world);
	}
	// remove(self);
	bi::remove (self);
	// };
}

// combat.qc:1554
void VR_Shove_Think ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Shove_Think);
	float t2 = F (78030); // (read before written on a path: the VM's slot)
	float supported, gap, ternary, t3;
	int m, t1;
	glm::vec3 foot, v0;
	// entity m = self.owner;
	m = E (G->self)->owner.ofs ();
	// if(m.vr_shove != self || m.health <= 0 || m.movetype != MOVETYPE_STEP || (m.flags & (FL_FLY | FL_SWIM)) ||
	t1 = QI (E (m)->vr_shove != G->self);
	if (!t1)
	{
		t2 = E (m)->health <= 0.0f;
	}
	t1 = QI (QF (t1) || t2);
	if (!t1)
	{
		t2 = E (m)->movetype != G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
	}
	t1 = QI (QF (t1) || t2);
	if (!t1)
	{
		t2 = (float)((int)E (m)->flags & (int)3.0f);
	}
	t1 = QI (QF (t1) || t2);
	if (!t1)
	{
		// !(m.flags & FL_MONSTER) || time > self.ltime + 3)
		t2 = !(float)((int)E (m)->flags & (int)G->FL_MONSTER_);
	}
	t1 = QI (QF (t1) || t2);
	if (!t1)
	{
		t2 = G->time > (E (G->self)->ltime + 3.0f);
	}
	if (QF (t1) || t2)
	{
		// VR_Shove_End();
		qc::VR_Shove_End (game::self ());
		// return;
		return;
	}
	// self.nextthink = time;
	game::self ().set (&qfields::nextthink, G->time);
	// vector foot = m.origin;
	foot = E (m)->origin;
	// foot_z = foot_z + m.mins_z;
	foot.z = foot.z + E (m)->mins.z;
	// traceline(foot + '0 0 1', foot - '0 0 4', TRUE, m);
	bi::traceline (foot + glm::vec3 (0.0f, 0.0f, 1.0f), foot - glm::vec3 (0.0f, 0.0f, 4.0f), G->TRUE_, Ent (m));
	// float supported = trace_fraction < 1 && trace_plane_normal_z > 0.7;
	t2 = G->trace_plane_normal.z > 0.699999988f;
	supported = (G->trace_fraction < 1.0f) && t2;
	// float gap = foot_z - trace_endpos_z;
	gap = foot.z - G->trace_endpos.z;
	// if(!(m.flags & FL_ONGROUND) && (!supported || gap > 0.5 || m.velocity_z > 1))
	t1 = QI (!(float)((int)E (m)->flags & (int)G->FL_ONGROUND_));
	if (t1)
	{
		t3 = gap > 0.5f;
		t2 = ((!supported) || t3) || E (m)->velocity.z > 1.0f;
	}
	if (QF (t1) && t2)
	{
		// self.pos1_z = max(self.pos1_z, m.origin_z);
		F (OFS_RETURN) = qbi::max_ (E (G->self)->pos1.z, E (m)->origin.z);
		QSETF (G->self, fld::pos1_z, 90843, F (OFS_RETURN));
		// self.cnt = 1;
		game::self ().set (&qfields::cnt, 1.0f);
		// return;
		return;
	}
	// if(self.cnt && (m.flags & FL_ONGROUND))
	t1 = QI (E (G->self)->cnt);
	t2 = QF (t1) != 0.0f;
	if (QI (t2))
	{
		t2 = (float)((int)E (m)->flags & (int)G->FL_ONGROUND_);
	}
	if (QF (t1) && t2)
	{
		// self.cnt = 0;
		game::self ().set (&qfields::cnt, 0.0f);
		// VR_Shove_Landed(m, self.pos1_z - m.origin_z);
		qc::VR_Shove_Landed (Ent (m), E (G->self)->pos1.z - E (m)->origin.z);
		// if(m.health <= 0)
		if (E (m)->health <= 0.0f)
		{
			// VR_Shove_End();
			qc::VR_Shove_End (game::self ());
			// return;
			return;
		}
		// self.pos1 = m.origin;
	}
	game::self ().set (&qfields::pos1, E (m)->origin);
	// self.speed = min(self.speed, max(0, m.velocity_x * self.movedir_x + m.velocity_y * self.movedir_y));
	t1 = QI (E (m)->velocity.x * E (G->self)->movedir.x);
	t2 = E (m)->velocity.y * E (G->self)->movedir.y;
	F (OFS_RETURN) = qbi::max_ (0.0f, QF (t1) + t2);
	F (OFS_RETURN) = qbi::min_ (E (G->self)->speed, F (OFS_RETURN));
	game::self ().set (&qfields::speed, F (OFS_RETURN));
	// if(!supported)
	if (!QI (supported))
	{
		// m.flags = m.flags - (m.flags & FL_ONGROUND);
		t1 = QI (E (m)->flags - (float)((int)E (m)->flags & (int)G->FL_ONGROUND_));
		Ent (m).set (&qfields::flags, QF (t1));
		// self.speed = max(self.speed, 80);
		game::self ().set (&qfields::speed, qbi::max_ (E (G->self)->speed, 80.0f));
		// m.velocity = self.movedir * self.speed;
		v0 = E (G->self)->movedir * E (G->self)->speed;
		Ent (m).set (&qfields::velocity, v0);
		// return;
		return;
	}
	// if(self.speed < 20 || time > self.ltime)
	t1 = QI (E (G->self)->speed < 20.0f);
	if (!t1)
	{
		t2 = G->time > E (G->self)->ltime;
	}
	if (QF (t1) || t2)
	{
		// m.velocity_x = 0;
		QSETF (m, fld::velocity, 90911, 0.0f);
		// m.velocity_y = 0; // it settles on the floor (its velocity is no longer the slide)
		QSETF (m, fld::velocity_y, 90913, 0.0f);
		// VR_Shove_End();
		qc::VR_Shove_End (game::self ());
		// return;
		return;
	}
	// self.speed = max(0, self.speed - VR_SHOVE_FRICTION * frametime);
	game::self ().set (&qfields::speed, qbi::max_ (0.0f, E (G->self)->speed - (G->VR_SHOVE_FRICTION_ * G->frametime)));
	// m.flags = m.flags - (m.flags & FL_ONGROUND);
	t1 = QI (E (m)->flags - (float)((int)E (m)->flags & (int)G->FL_ONGROUND_));
	Ent (m).set (&qfields::flags, QF (t1));
	// m.velocity = self.movedir * self.speed + '0 0 1' * (cvar_hget(cvarh_sv_gravity) * (m.gravity ? m.gravity : 1) *
	v0 = E (G->self)->movedir * E (G->self)->speed;
	t2 = qbi::cvar_hget (G->cvarh_sv_gravity);
	if (E (m)->gravity != 0.0f)
	{
		ternary = E (m)->gravity;
	}
	else
	{
		ternary = 1.0f;
	}
	// frametime);
	v0 = v0 + (glm::vec3 (0.0f, 0.0f, 1.0f) * ((t2 * ternary) * G->frametime));
	Ent (m).set (&qfields::velocity, v0);
	// };
}

// combat.qc:1623
float VR_Push_Mass (Ent e)
{
	const FnFrame frame (fnum::VR_Push_Mass);
	float t0;
	// return max(0.6, vlen(e.size) / vlen('32 32 56'));
	t0 = qbi::vlen (E (e)->size);
	t0 = t0 / qbi::vlen (glm::vec3 (32.0f, 32.0f, 56.0f));
	return qbi::max_ (0.600000024f, t0);
}

// combat.qc:1631
void VR_Push (Ent e, glm::vec3 dir, float speed, float up)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Push);
	float mass, t0, t1;
	glm::vec3 v0;
	// speed = speed * cvar_hget(cvarh_vr_push);
	speed = speed * qbi::cvar_hget (G->cvarh_vr_push);
	// up = up * cvar_hget(cvarh_vr_push);
	up = up * qbi::cvar_hget (G->cvarh_vr_push);
	// dir_z = 0;
	dir.z = 0.0f;
	// dir = normalize(dir);
	dir = qbi::normalize (dir);
	// if(speed <= 0 || dir == '0 0 0' || e.solid == SOLID_BSP)
	t1 = qveq (dir, glm::vec3 (0.0f, 0.0f, 0.0f));
	t0 = (speed <= 0.0f) || t1;
	if (!QI (t0))
	{
		t1 = E (e)->solid == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
	}
	if (t0 || t1)
	{
		// return;
		return;
	}
	// if(MG3_Shub_Is(e))
	t0 = qc::MG3_Shub_Is (e) != 0.0f;
	if (QI (t0))
	{
		// return; // (Dawn of the Machine's Shub: rooted, as upstream)
		return;
	}
	// if(e.flags & FL_MONSTER)
	if ((float)((int)E (e)->flags & (int)G->FL_MONSTER_) != 0.0f)
	{
		// float mass = VR_Push_Mass(e);
		mass = qc::VR_Push_Mass (e);
		// speed = speed / mass;
		speed = speed / mass;
		// up = up / mass;
		up = up / mass;
		// if(e.flags & (FL_FLY | FL_SWIM))
		if ((float)((int)E (e)->flags & (int)3.0f) != 0.0f)
		{
			// entity oldSelf = self;
			// self = e;
			const SelfScope selfScope (e);
			// walkmove(vectoyaw(dir), speed * 0.08);
			bi::walkmove (bi::vectoyaw (dir), speed * 0.0799999982f);
			// self = oldSelf;
			// return;
			return;
		}
		// e.velocity = dir * speed + '0 0 1' * up;
		e.set (&qfields::velocity, (dir * speed) + (glm::vec3 (0.0f, 0.0f, 1.0f) * up));
		// e.flags = e.flags - (e.flags & FL_ONGROUND);
		t0 = E (e)->flags - (float)((int)E (e)->flags & (int)G->FL_ONGROUND_);
		e.set (&qfields::flags, t0);
		// if(e.health > 0 && speed >= VR_SHOVE_MINSPEED && e.movetype == MOVETYPE_STEP && !e.vr_knockdown)
		t1 = speed >= G->VR_SHOVE_MINSPEED_;
		t0 = (E (e)->health > 0.0f) && t1;
		if (QI (t0))
		{
			t1 = E (e)->movetype == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
		}
		t0 = t0 && t1;
		if (QI (t0))
		{
			t1 = !E (e)->vr_knockdown;
		}
		if (t0 && t1)
		{
			// VR_Shove_Start(e, dir, speed);
			qc::VR_Shove_Start (e, dir, speed);
		}
		// return;
		return;
	}
	// if(e.movetype == MOVETYPE_WALK)
	if (E (e)->movetype == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		// e.velocity = e.velocity + dir * speed + '0 0 1' * up;
		v0 = E (e)->velocity + (dir * speed);
		e.set (&qfields::velocity, v0 + (glm::vec3 (0.0f, 0.0f, 1.0f) * up));
		// e.flags = e.flags - (e.flags & FL_ONGROUND);
		t0 = E (e)->flags - (float)((int)E (e)->flags & (int)G->FL_ONGROUND_);
		e.set (&qfields::flags, t0);
	}
	// };
}

// combat.qc:1692
float VR_GibKind (Ent inflictor, Ent attacker, float isVRMelee)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_GibKind);
	float k, r, ternary, c, t0;
	bool t1;
	// float k = hit_kind;
	k = G->hit_kind;
	// float r = QVR_GIBKIND_HEAVY;
	r = 0.0f;
	// if(k == QVR_HITKIND_SPLASH)
	if (k == G->QVR_HS_RIGHT_HIP_HOLSTER_)
	{
		// r = QVR_GIBKIND_HEAVY;
		r = G->cVR_OffHand;
		// return r;
		return r;
	}
	// else if(isVRMelee || k == QVR_HITKIND_MELEE || k == QVR_HITKIND_HEADBUTT || k == QVR_HITKIND_BASH ||
	t0 = (isVRMelee || (k == G->TRUE_)) || (k == G->VR_ATT_DAGGER_);
	t0 = t0 || (k == G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// k == QVR_HITKIND_SHOVE)
	t1 = k == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
	if (t0 || t1)
	{
		// r = QVR_GIBKIND_MELEE;
		r = G->TRUE_;
		// return r;
		return r;
	}
	// else if(k == QVR_HITKIND_BLEED)
	if (k == G->AID_PLASMA_)
	{
		// r = QVR_GIBKIND_LIGHT;
		r = G->VR_ATT_DAGGER_;
		// return r;
		return r;
	}
	// else if(!VR_Hit_Hitscan() && (inflictor == world || inflictor == attacker))
	if (!qc::VR_Hit_Hitscan () && ((inflictor == G->world) || (inflictor == attacker)))
	{
		// r = (attacker.flags & FL_CLIENT) ? QVR_GIBKIND_LIGHT : QVR_GIBKIND_HEAVY;
		if ((float)((int)E (attacker)->flags & (int)G->FL_CLIENT_) != 0.0f)
		{
			ternary = G->VR_ATT_DAGGER_;
		}
		else
		{
			ternary = G->cVR_OffHand;
		}
		r = ternary;
		// return r;
		return r;
	}
	// float c = VR_Hit_Class(inflictor, attacker);
	c = qc::VR_Hit_Class (inflictor, attacker);
	// if(c == QVR_HITCLASS_SHOCK || c == QVR_HITCLASS_BLAST)
	if ((c == G->AID_PLASMA_) || (c == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_))
	{
		// r = QVR_GIBKIND_HEAVY;
		r = G->cVR_OffHand;
		// return r;
		return r;
	}
	// else if(c == QVR_HITCLASS_PIERCE || c == QVR_HITCLASS_BLADE || c == QVR_HITCLASS_BLUNT)
	t0 = (c == G->QVR_HS_LEFT_SHOULDER_HOLSTER_) || (c == G->VR_ATT_DAGGER_);
	if (t0 || (c == G->TRUE_))
	{
		// r = QVR_GIBKIND_LIGHT; // shots, nails, an enforcer's bolt; thrown, flung or deflected things
		r = G->VR_ATT_DAGGER_;
	}
	// return r;
	return r;
}

// combat.qc:1746
float VR_KillPush_Mult (Ent inflictor)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_KillPush_Mult);
	float t1 = F (78030); // (read before written on a path: the VM's slot)
	int t0;
	// if(inflictor.classname == "thrown_weapon" && VR_Attach_Embed(inflictor.model, inflictor.weaponinst) > 0)
	t0 = QI (QCPP_SEQ (E (inflictor)->classname, qstr::thrown_weapon));
	if (t0)
	{
		t1 = qc::VR_Attach_Embed (E (inflictor)->model, E (inflictor)->weaponinst) > 0.0f;
	}
	if (QF (t0) && t1)
	{
		// return cvar_hget(cvarh_vr_throw_kill_push);
		return qbi::cvar_hget (G->cvarh_vr_throw_kill_push);
	}
	// return 1;
	return 1.0f;
}

// combat.qc:1754
void VR_Gib_Overkill (Ent targ, Ent inflictor, Ent attacker, float isVRMelee)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Gib_Overkill);
	float t1 = F (78030); // (read before written on a path: the VM's slot)
	float share, t0;
	int t2 = I (78037); // (read before written on a path: the VM's slot)
	int ternary;
	// if(!(targ.flags & FL_MONSTER) || targ.health >= -1)
	t0 = !(float)((int)E (targ)->flags & (int)G->FL_MONSTER_);
	if (!QI (t0))
	{
		t1 = E (targ)->health >= -1.0f;
	}
	if (t0 || t1)
	{
		// return;
		return;
	}
	// float share = 1;
	share = 1.0f;
	// if(isVRMelee && vr_melee_slap)
	if (isVRMelee && G->vr_melee_slap)
	{
		// share = 0;
		share = 0.0f;
		// else if(attacker.super_damage_finished > time)
	}
	else
	{
		if (E (attacker)->super_damage_finished > G->time)
		{
			// return;
			return;
		}
		// else if(inflictor.classname == "thrown_weapon" && (vr_throw_bladein || VR_Attach_Embed(inflictor.model, inflictor.weaponinst) == 1))
		t0 = QCPP_SEQ (E (inflictor)->classname, qstr::thrown_weapon);
		if (QI (t0))
		{
			t1 = G->vr_throw_bladein != 0.0f;
			if (!QI (t1))
			{
				t1 = qc::VR_Attach_Embed (E (inflictor)->model, E (inflictor)->weaponinst) == 1.0f;
			}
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
			// share = cvar_hget(cvarh_vr_gib_overkill_blade);
			share = qbi::cvar_hget (G->cvarh_vr_gib_overkill_blade);
			// vr_throw_bladein_count = vr_throw_bladein_count + (vr_throw_bladein != 0);
			G->vr_throw_bladein_count = G->vr_throw_bladein_count + (G->vr_throw_bladein != 0.0f);
			// targ.classname, vr_throw_bladein ? "blade first" : "not blade first", targ.health, share));
			if (G->vr_throw_bladein != 0.0f)
			{
				ternary = qstr::blade_first.id ();
			}
			else
			{
				ternary = qstr::not_blade_first.id ();
			}
			bi::dprint (
			    bi::sprintf (qstr::throw_gib_s_struck_by_a, E (targ)->classname.bits (), ternary, E (targ)->health, share));
			// else if(VR_GibKind(inflictor, attacker, isVRMelee) == QVR_GIBKIND_MELEE || (inflictor.carry_player != world && inflictor.carry_player == attacker))
		}
		else
		{
			F (OFS_RETURN) = qc::VR_GibKind (inflictor, attacker, isVRMelee);
			t0 = F (OFS_RETURN) == G->TRUE_;
			if (!QI (t0))
			{
				t1 = E (inflictor)->carry_player != G->world;
				if (QI (t1))
				{
					t2 = QI (E (inflictor)->carry_player == attacker);
				}
				t1 = t1 && QF (t2);
			}
			if (t0 || t1)
			{
				// share = cvar_hget(cvarh_vr_gib_overkill_melee);
				share = qbi::cvar_hget (G->cvarh_vr_gib_overkill_melee);
				// else if(VR_Corpse_DamageKind(inflictor, attacker) == QVR_CDMG_PROPS)
			}
			else
			{
				F (OFS_RETURN) = qc::VR_Corpse_DamageKind (inflictor, attacker);
				if (F (OFS_RETURN) == G->QVR_HS_RIGHT_UPPER_HOLSTER_)
				{
					// share = cvar_hget(cvarh_vr_gib_overkill_prop);
					share = qbi::cvar_hget (G->cvarh_vr_gib_overkill_prop);
				}
				// targ.health = min(-1, targ.health * max(0, share));
			}
		}
	}
	t0 = E (targ)->health;
	t0 = t0 * qbi::max_ (0.0f, share);
	targ.set (&qfields::health, qbi::min_ (-1.0f, t0));
	// };
}

// combat.qc:1789
float VR_GibSpeedScale (Ent inflictor, Ent attacker, float isVRMelee)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_GibSpeedScale);
	float k, h;
	// float k = VR_GibKind(inflictor, attacker, isVRMelee);
	k = qc::VR_GibKind (inflictor, attacker, isVRMelee);
	// float h = cvarh_vr_gib_speed_heavy;
	h = G->cvarh_vr_gib_speed_heavy;
	// if(k == QVR_GIBKIND_MELEE)
	if (k == G->TRUE_)
	{
		// h = cvarh_vr_gib_speed_melee;
		h = G->cvarh_vr_gib_speed_melee;
		// else if(k == QVR_GIBKIND_LIGHT)
	}
	else if (k == G->VR_ATT_DAGGER_)
	{
		// h = cvarh_vr_gib_speed_light;
		h = G->cvarh_vr_gib_speed_light;
	}
	// return min(3, max(0.05, cvar_hget(h)));
	F (OFS_RETURN) = qbi::cvar_hget (h);
	F (OFS_RETURN) = qbi::max_ (0.0500000007f, F (OFS_RETURN));
	return qbi::min_ (3.0f, F (OFS_RETURN));
}

// combat.qc:1812
void VR_Climb_KnockOff (Ent p, Str xWhy)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Climb_KnockOff);
	float t6 = F (78041); // (read before written on a path: the VM's slot)
	float t5;
	// if(p.classname != "player")
	if (QI (QCPP_SNE (E (p)->classname, qstr::player)))
	{
		// return;
		return;
	}
	// p.vr_climb_knockoff = 1; // (the engine lets go only of holds it has: none, nothing happens)
	p.set (&qfields::vr_climb_knockoff, 1.0f);
	// if(VRHasBit(p.vrbits0, QVR_VRBITS0_MAINHAND_CLIMBING) || VRHasBit(p.vrbits0, QVR_VRBITS0_OFFHAND_CLIMBING))
	t5 = !(!(float)((int)E (p)->vrbits0 & (int)65536.0f));
	if (!(t5 != 0.0f))
	{
		t6 = !(!(float)((int)E (p)->vrbits0 & (int)32768.0f));
	}
	if (t5 || t6)
	{
		// dprint(sprintf("climb: knocked off the hold by %s\n", xWhy));
		bi::dprint (bi::sprintf (qstr::climb_knocked_off_the_hold_by, xWhy));
	}
	// };
}

// combat.qc:1835
void VR_Ragdoll_NoteDeathHit (Ent targ)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Ragdoll_NoteDeathHit);
	float part, t0;
	glm::vec3 at;
	bool t1;
	// float part = -1;
	part = -1.0f;
	// vector at = '0 0 0';
	at = glm::vec3 (0.0f, 0.0f, 0.0f);
	// if(VR_Hit_On(targ))
	t0 = qc::VR_Hit_On (targ) != 0.0f;
	if (QI (t0))
	{
		// part = hit_zone;
		part = G->hit_zone;
		// at = hit_at;
		at = G->hit_at;
	}
	// if(VR_Hit_Pellets() > 0)
	t0 = qc::VR_Hit_Pellets () > 0.0f;
	if (QI (t0))
	{
		// part = VR_Hit_PelletPart(FALSE);
		part = qc::VR_Hit_PelletPart (G->cVR_OffHand);
	}
	// if(at == '0 0 0' && hit_pos != '0 0 0' && vlen(hit_pos - targ.origin) < 96)
	t1 = qvne (G->hit_pos, glm::vec3 (0.0f, 0.0f, 0.0f));
	if ((qveq (at, glm::vec3 (0.0f, 0.0f, 0.0f)) && t1) && qbi::vlen (G->hit_pos - E (targ)->origin) < 96.0f)
	{
		// at = hit_pos;
		at = G->hit_pos;
		// if(part < 0)
		if (part < 0.0f)
		{
			// part = 0;
			part = 0.0f;
		}
		// targ.vr_death_hit = part;
	}
	targ.set (&qfields::vr_death_hit, part);
	// targ.vr_death_hitpos = '0 0 0';
	targ.set (&qfields::vr_death_hitpos, glm::vec3 (0.0f, 0.0f, 0.0f));
	// if(at != '0 0 0')
	if (qvne (at, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		// targ.vr_death_hitpos = at - targ.origin;
		targ.set (&qfields::vr_death_hitpos, at - E (targ)->origin);
	}
	// };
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
	float t0, t1;
	// if(deathmatch || coop || take <= 0 || healthBefore <= 0 || !(targ.flags & FL_MONSTER) || targ.vr_corpse ||
	t0 = (G->deathmatch || G->coop) || (take <= 0.0f);
	t1 = healthBefore <= 0.0f;
	t0 = (t0 || t1) || !(float)((int)E (targ)->flags & (int)G->FL_MONSTER_);
	t0 = t0 || E (targ)->vr_corpse;
	// targ.vr_corpse_dying)
	if (t0 || E (targ)->vr_corpse_dying)
	{
		// return;
		return;
	}
	// if(!(attacker.flags & FL_CLIENT))
	if (!QI ((float)((int)E (attacker)->flags & (int)G->FL_CLIENT_)))
	{
		// attacker = attacker.owner;
		attacker = E (attacker)->owner;
		// if(!(attacker.flags & FL_CLIENT))
		if (!QI ((float)((int)E (attacker)->flags & (int)G->FL_CLIENT_)))
		{
			// return;
			return;
		}
		// attacker.vr_bullettime_earned = attacker.vr_bullettime_earned + min(take, healthBefore);
	}
	t0 = E (attacker)->vr_bullettime_earned;
	t0 = t0 + qbi::min_ (take, healthBefore);
	attacker.set (&qfields::vr_bullettime_earned, t0);
	// };
}

// combat.qc:1897
void VR_Provoke (Ent m, Ent by)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Provoke);
	float t0, t1;
	// if(!(m.flags & FL_MONSTER) || !by)
	t1 = QCPP_ENOT (by);
	if ((!(float)((int)E (m)->flags & (int)G->FL_MONSTER_)) || t1)
	{
		// return;
		return;
	}
	// m.vr_oblivious = 0; // QVR: oblivious until hurt (vr_oblivious): it notices you now
	m.set (&qfields::vr_oblivious, 0.0f);
	// if(m == by || by == m.enemy || m.charmer == by || VR_AG_Freed(by))
	t0 = m == by;
	if (!QI (t0))
	{
		t1 = by == E (m)->enemy;
	}
	if (((t0 || t1) || E (m)->charmer == by) || qc::VR_AG_Freed (by))
	{
		// return;
		return;
	}
	// if(m.classname == by.classname && m.classname != "monster_army" && m.classname != "monster_armagon")
	t1 = E (by)->classname.bits ();
	t0 = QCPP_SEQ (E (m)->classname, QI (t1));
	if (QI (t0))
	{
		t1 = QCPP_SNE (E (m)->classname, qstr::monster_army);
	}
	if ((t0 && t1) && QCPP_SNE (E (m)->classname, qstr::monster_armagon))
	{
		// return;
		return;
	}
	// if(m.classname == "monster_dragon")
	if (QCPP_SEQ (E (m)->classname, qstr::monster_dragon))
	{
		// return;
		return;
	}
	// entity was = self;
	// self = m;
	{
		const SelfScope selfScope (m);
		// if(self.enemy.classname == "player")
		if (QCPP_SEQ (E (E (G->self)->enemy)->classname, qstr::player))
		{
			// self.oldenemy = self.enemy;
			game::self ().set (&qfields::oldenemy, E (G->self)->enemy);
		}
		// self.enemy = by;
		game::self ().set (&qfields::enemy, by);
		// FoundTarget();
		qc::FoundTarget (game::self ());
		// self = was;
	}
	// VR_Stealth_Cry(m, by); // QVR: hurt by a player unawares: its cry heard round walls (vr_stealth.qc)
	qc::VR_Stealth_Cry (m, by);
	// };
}

// combat.qc:1929
float T_DamageDeal (Ent targ, Ent inflictor, Ent attacker, float damage, float isVRMelee)
{
	QCPP_VM ();
	const FnFrame frame (fnum::T_DamageDeal);
	float t1 = F (78038); // (read before written on a path: the VM's slot)
	float save, take, ternary, plated, blastLetGo, healthBefore, bloodlustAmount, hlScore, kdState, kdFrame, kdNext, t0;
	int hlWhat, kdThink;
	glm::vec3 dir;
	// if(!targ.takedamage)
	if (!QI (E (targ)->takedamage))
	{
		// return FALSE;
		return 0.0f;
	}
	// if(!MG3_DamageFilter(targ, inflictor, attacker, damage))
	t0 = qc::MG3_DamageFilter (targ, inflictor, attacker, damage);
	if (!QI (t0))
	{
		// return FALSE;
		return 0.0f;
	}
	// damage = mg3_damage;
	damage = G->mg3_damage;
	// damage = VR_AG_DamageScale(targ, inflictor, attacker, damage); // VR: an armed grunt's weapon on a player (vr_armedgrunt.qc)
	damage = qc::VR_AG_DamageScale (targ, inflictor, attacker, damage);
	// if(targ.classname == "trigger_explosion")
	if (QCPP_SEQ (E (targ)->classname, qstr::trigger_explosion))
	{
		// if(IsExplosionDamage != 1)
		if (G->IsExplosionDamage != 1.0f)
		{
			// return FALSE;
			return 0.0f;
		}
		// IsExplosionDamage = 0;
	}
	G->IsExplosionDamage = 0.0f;
	// if(targ.th_die == VR_Gib_Die || targ.vr_cratekind == 3 || targ.vr_corpse == 2 || targ.vr_corpse_dying)
	t0 = E (targ)->th_die == G->VR_Gib_Die;
	if (!QI (t0))
	{
		t1 = E (targ)->vr_cratekind == 3.0f;
	}
	t0 = t0 || t1;
	if (!QI (t0))
	{
		t1 = E (targ)->vr_corpse == 2.0f;
	}
	t0 = t0 || t1;
	if (t0 || E (targ)->vr_corpse_dying)
	{
		// VR_DamageNumber(targ, inflictor, attacker, damage, 0, isVRMelee);
		qc::VR_DamageNumber (targ, inflictor, attacker, damage, 0.0f, isVRMelee);
	}
	// if(targ.th_die == VR_Gib_Die)
	if (E (targ)->th_die == G->VR_Gib_Die)
	{
		// return VR_Gib_Damage(targ, inflictor, attacker, damage);
		return qc::VR_Gib_Damage (targ, inflictor, attacker, damage);
	}
	// if(targ.vr_cratekind == 3)
	if (E (targ)->vr_cratekind == 3.0f)
	{
		// return VR_CratePiece_Damage(targ, inflictor, attacker, damage);
		return qc::VR_CratePiece_Damage (targ, inflictor, attacker, damage);
	}
	// if(targ.vr_corpse == 2 || targ.vr_corpse_dying)
	if ((E (targ)->vr_corpse == 2.0f) || E (targ)->vr_corpse_dying)
	{
		// return VR_Corpse_Damage(targ, inflictor, attacker, damage);
		return qc::VR_Corpse_Damage (targ, inflictor, attacker, damage);
	}
	// if(VR_ItemUtil_EntHasItem(targ, IID_SHIELD))
	t0 = qc::VR_ItemUtil_EntHasItem (targ, G->IID_SHIELD_) != 0.0f;
	if (QI (t0))
	{
		// damage = shield_hit(targ, inflictor, attacker, damage);
		damage = qc::shield_hit (targ, inflictor, attacker, damage);
		// if(damage == 0)
		if (damage == 0.0f)
		{
			// return FALSE;
			return 0.0f;
		}
		// if(discharged && targ.wetsuit_finished)
	}
	if (G->discharged && E (targ)->wetsuit_finished)
	{
		// return FALSE;
		return 0.0f;
	}
	// if(!VR_DamageCredit_Accepts(targ, inflictor))
	t0 = qc::VR_DamageCredit_Accepts (targ, inflictor);
	if (!QI (t0))
	{
		// return FALSE;
		return 0.0f;
	}
	// if(attacker.super_damage_finished > time)
	if (E (attacker)->super_damage_finished > G->time)
	{
		// damage = damage * 4;
		damage = damage * 4.0f;
	}
	// if(targ == attacker)
	if (targ == attacker)
	{
		// if(targ.flags & FL_CLIENT)
		if ((float)((int)E (targ)->flags & (int)G->FL_CLIENT_) != 0.0f)
		{
			// damage = damage * cvar_hget(VR_SelfShot_Live(targ) ? cvarh_vr_selfshot_damage : cvarh_vr_damage_self);
			t0 = qc::VR_SelfShot_Live (targ) != 0.0f;
			if (QI (t0))
			{
				ternary = G->cvarh_vr_selfshot_damage;
			}
			else
			{
				ternary = G->cvarh_vr_damage_self;
			}
			damage = damage * qbi::cvar_hget (ternary);
		}
		// else if((targ.flags & FL_CLIENT) && !(attacker.flags & FL_CLIENT))
	}
	else
	{
		t0 = (float)((int)E (targ)->flags & (int)G->FL_CLIENT_);
		t1 = t0 != 0.0f;
		if (QI (t1))
		{
			t1 = !(float)((int)E (attacker)->flags & (int)G->FL_CLIENT_);
		}
		if (t0 && t1)
		{
			// damage = damage * cvar_hget(cvarh_vr_damage_to_player);
			damage = damage * qbi::cvar_hget (G->cvarh_vr_damage_to_player);
			// else if((attacker.flags & FL_CLIENT) && (targ.flags & FL_MONSTER))
		}
		else
		{
			t0 = (float)((int)E (attacker)->flags & (int)G->FL_CLIENT_);
			t1 = t0 != 0.0f;
			if (QI (t1))
			{
				t1 = (float)((int)E (targ)->flags & (int)G->FL_MONSTER_);
			}
			if (t0 && t1)
			{
				// damage = damage * cvar_hget(cvarh_vr_damage_to_enemies);
				damage = damage * qbi::cvar_hget (G->cvarh_vr_damage_to_enemies);
				// damage = damage * VR_Stealth_SneakMult(targ, attacker); // QVR: a sneak attack (vr_stealth.qc)
				damage = damage * qc::VR_Stealth_SneakMult (targ, attacker);
			}
			// if(deathmatch)
		}
	}
	if (G->deathmatch != 0.0f)
	{
		// damage = RuneApplyBlack(damage, attacker);
		damage = qc::RuneApplyBlack (damage, attacker);
	}
	// damage = AD_ArtifactDamage(targ, inflictor, damage);
	damage = qc::AD_ArtifactDamage (targ, inflictor, damage);
	// if(damage < 0)
	if (damage < 0.0f)
	{
		// return FALSE;
		return 0.0f;
	}
	// if(VR_ItemUtil_EntHasItem(targ, IID_EMPATHY_SHIELDS) &&
	t0 = qc::VR_ItemUtil_EntHasItem (targ, G->IID_EMPATHY_SHIELDS_);
	t1 = t0 != 0.0f;
	if (QI (t1))
	{
		// !VR_ItemUtil_EntHasItem(inflictor, IID_EMPATHY_SHIELDS) &&
		t1 = !qc::VR_ItemUtil_EntHasItem (inflictor, G->IID_EMPATHY_SHIELDS_);
	}
	t0 = t0 && t1;
	// (targ != attacker))
	if (t0 && (targ != attacker))
	{
		// empathyused = 1;
		G->empathyused = 1.0f;
		// damage = damage/2;
		damage = damage / 2.0f;
		// T_DamageImpl (attacker,targ,targ,damage,isVRMelee);
		qc::T_DamageImpl (attacker, targ, targ, damage, isVRMelee);
		// empathyused = 0;
		G->empathyused = 0.0f;
	}
	// damage_attacker = attacker;
	G->damage_attacker = attacker;
	// damage_inflictor = inflictor;
	G->damage_inflictor = inflictor;
	// VR_Motion_Hit(targ, attacker, damage, isVRMelee);
	qc::VR_Motion_Hit (targ, attacker, damage, isVRMelee);
	// float plated = 0; // (what the plates took: the blow still pushes by vr_agarmor_impulse of it, below)
	plated = 0.0f;
	// if(targ.vr_ar_type > 0)
	if (E (targ)->vr_ar_type > 0.0f)
	{
		// damage = VR_AgArmor_Damage(targ, inflictor, attacker, damage, isVRMelee);
		damage = qc::VR_AgArmor_Damage (targ, inflictor, attacker, damage, isVRMelee);
		// plated = vr_ar_last_save;
		plated = G->vr_ar_last_save;
	}
	// if(TeamArmorDam(targ, inflictor, attacker, damage))
	t0 = qc::TeamArmorDam (targ, inflictor, attacker, damage) != 0.0f;
	if (QI (t0))
	{
		// save = ceil(targ.armortype * damage);
		save = qbi::ceil (E (targ)->armortype * damage);
		// else
		// save = 0;
	}
	else
	{
		save = 0.0f;
		// if(save >= targ.armorvalue)
	}
	if (save >= E (targ)->armorvalue)
	{
		// save = targ.armorvalue;
		save = E (targ)->armorvalue;
		// targ.armortype = 0;    // lost all armor
		targ.set (&qfields::armortype, 0.0f);
		// VR_ItemUtil_EntDelItem(targ, IID_ARMOR1);
		qc::VR_ItemUtil_EntDelItem (targ, G->TRUE_);
		// VR_ItemUtil_EntDelItem(targ, IID_ARMOR2);
		qc::VR_ItemUtil_EntDelItem (targ, G->VR_ATT_DAGGER_);
		// VR_ItemUtil_EntDelItem(targ, IID_ARMOR3);
		qc::VR_ItemUtil_EntDelItem (targ, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	}
	// targ.armorvalue = targ.armorvalue - save;
	t1 = QF (QCPP_ADDRESS (targ, fld::armorvalue, 91620));
	QCPP_STOREP (QI (t1), QI (E (targ)->armorvalue - save));
	// take = ceil(damage-save);
	take = qbi::ceil (damage - save);
	// if(targ.flags & FL_CLIENT)
	if ((float)((int)E (targ)->flags & (int)G->FL_CLIENT_) != 0.0f)
	{
		// targ.dmg_take = targ.dmg_take + take;
		targ.set (&qfields::dmg_take, E (targ)->dmg_take + take);
		// targ.dmg_save = targ.dmg_save + save;
		t1 = QF (QCPP_ADDRESS (targ, fld::dmg_save, 91635));
		QCPP_STOREP (QI (t1), QI (E (targ)->dmg_save + save));
		// targ.dmg_inflictor = inflictor;
		targ.set (&qfields::dmg_inflictor, inflictor);
		// if(inflictor != world) // (for the armour's plates to shed the piece nearest the hit: vr_playerplates.qc)
		if (inflictor != G->world)
		{
			// targ.vr_pp_hit = (inflictor.absmin + inflictor.absmax) * 0.5;
			targ.set (&qfields::vr_pp_hit, (E (inflictor)->absmin + E (inflictor)->absmax) * 0.5f);
			// targ.vr_pp_hit_time = time;
			targ.set (&qfields::vr_pp_hit_time, G->time);
		}
		// if(VR_SelfShot_Live(targ)) // your own shot: where it struck (vr_selfshot.qc), and the hand struck buzzes
		t0 = qc::VR_SelfShot_Live (targ) != 0.0f;
		if (QI (t0))
		{
			// targ.vr_pp_hit = vr_ss_at;
			targ.set (&qfields::vr_pp_hit, G->vr_ss_at);
			// targ.vr_pp_hit_time = time;
			targ.set (&qfields::vr_pp_hit_time, G->time);
			// VR_SelfShot_Felt(targ, take, save);
			qc::VR_SelfShot_Felt (targ, take, save);
		}
		// if((inflictor != world) && (targ.movetype == MOVETYPE_WALK))
	}
	t0 = inflictor != G->world;
	if (QI (t0))
	{
		t1 = E (targ)->movetype == G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
	}
	if (t0 && t1)
	{
		// dir = targ.origin - (inflictor.absmin + inflictor.absmax) * 0.5;
		dir = E (targ)->origin - ((E (inflictor)->absmin + E (inflictor)->absmax) * 0.5f);
		// dir = normalize(dir);
		dir = qbi::normalize (dir);
		// targ.velocity = targ.velocity + dir*damage*8;
		targ.set (&qfields::velocity, E (targ)->velocity + ((dir * damage) * 8.0f));
		// if(targ.flags & FL_CLIENT)
		if ((float)((int)E (targ)->flags & (int)G->FL_CLIENT_) != 0.0f)
		{
			// targ.vr_deathdoll_push = dir*damage*8; // VR: a killing blow's push goes to his ragdoll body (vr_deathdoll.qc)
			targ.set (&qfields::vr_deathdoll_push, (dir * damage) * 8.0f);
			// targ.vr_deathdoll_pushtime = time;
			targ.set (&qfields::vr_deathdoll_pushtime, G->time);
		}
		// float blastLetGo = cvar_hget(cvarh_vr_climb_blast_letgo);
		blastLetGo = qbi::cvar_hget (G->cvarh_vr_climb_blast_letgo);
		// if(hit_kind == QVR_HITKIND_SPLASH && blastLetGo > 0 && damage >= blastLetGo)
		t0 = (G->hit_kind == G->QVR_HS_RIGHT_HIP_HOLSTER_) && (blastLetGo > 0.0f);
		if (t0 && (damage >= blastLetGo))
		{
			// VR_Climb_KnockOff(targ, sprintf("a blast of %g (%s)", damage, inflictor.classname));
			bi::sprintf (qstr::a_blast_of_g_s, damage, E (inflictor)->classname.bits ());
			qc::VR_Climb_KnockOff (targ, Str (QI (F (OFS_RETURN))));
		}
		// if(targ.flags & FL_GODMODE)
	}
	if ((float)((int)E (targ)->flags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_) != 0.0f)
	{
		// return FALSE;
		return 0.0f;
	}
	// if(targ.invincible_finished >= time)
	if (E (targ)->invincible_finished >= G->time)
	{
		// if(targ.invincible_sound < time)
		if (E (targ)->invincible_sound < G->time)
		{
			// sound(targ, CHAN_ITEM, "items/protect3.wav", 1, ATTN_NORM);
			qc::sound (targ, G->QVR_HS_LEFT_SHOULDER_HOLSTER_, qstr::items_protect3_wav, 1.0f, G->TRUE_);
			// targ.invincible_sound = time + 2;
			targ.set (&qfields::invincible_sound, G->time + 2.0f);
		}
		// return TRUE;
		return G->TRUE_;
	}
	// if(VR_ItemUtil_EntHasItem(targ, IID_EMPATHY_SHIELDS))
	t0 = qc::VR_ItemUtil_EntHasItem (targ, G->IID_EMPATHY_SHIELDS_) != 0.0f;
	if (QI (t0))
	{
		// if(targ.empathy_sound < time)
		if (E (targ)->empathy_sound < G->time)
		{
			// sound(targ, CHAN_ITEM, "hipitems/empathy2.wav", 1, ATTN_NORM);
			qc::sound (targ, G->QVR_HS_LEFT_SHOULDER_HOLSTER_, qstr::hipitems_empathy2_wav, 1.0f, G->TRUE_);
			// targ.empathy_sound = time + 0.5;
			targ.set (&qfields::empathy_sound, G->time + 0.5f);
		}
		// if(!TeamHealthDam(targ, inflictor, attacker, damage))
	}
	t0 = qc::TeamHealthDam (targ, inflictor, attacker, damage);
	if (!QI (t0))
	{
		// return TRUE; // same team
		return G->TRUE_;
	}
	// if(targ.classname == "player")
	// sysdmg (A top 7 / A Damage 1): a player bleeds once a real hit: VR gore's spray (VR_Gore_Hit, below), or with gore
	// off these splashes; nothing for the environment's (a fall, drowning, lava, slime, a burn's ticks: VR_Hit_Bleeds)
	// (the screen's flash and the sounds are svc_damage's: unchanged)
	if (QCPP_SEQ (E (targ)->classname, qstr::player) && qc::VR_Hit_Bleeds (inflictor, attacker) != 0.0f &&
	    qc::VR_Gore_Bleeds (targ) == 0.0f)
	{
		// SpawnBloodSplash(targ.origin, take / 2.0);
		qc::SpawnBloodSplash (E (targ)->origin, take / 2.0f);
		// SpawnBloodSplash(targ.handpos, take / 2.0);
		qc::SpawnBloodSplash (E (targ)->handpos, take / 2.0f);
		// SpawnBloodSplash(targ.offhandpos, take / 2.0);
		qc::SpawnBloodSplash (E (targ)->offhandpos, take / 2.0f);
	}
	// if(deathmatch)
	if (G->deathmatch != 0.0f)
	{
		// take = RuneApplyEarth(take, targ);
		take = qc::RuneApplyEarth (take, targ);
	}
	// VR_DamageNumber(targ, inflictor, attacker, take, save, isVRMelee); // VR: Debug: Show Damage Numbers
	qc::VR_DamageNumber (targ, inflictor, attacker, take, save, isVRMelee);
	// VR_Gore_Hit(targ, inflictor, attacker, take);
	qc::VR_Gore_Hit (targ, inflictor, attacker, take);
	// VR_SmallGib_Hit(targ, inflictor, attacker, damage); // VR: small gibs torn out (vr_smallgibs.qc)
	qc::VR_SmallGib_Hit (targ, inflictor, attacker, damage);
	// VR_Wound_Hit(targ, inflictor, attacker, take); // VR: painted on its model (vr_wounds.qc)
	qc::VR_Wound_Hit (targ, inflictor, attacker, take);
	VR_Teeth_BluntHit (targ, inflictor, attacker, take); // sysdmg: a blunt hit on the face from anything (A Damage 13)
	// if(VR_IsDummy(targ) && !VR_Dummy_Hit(targ, inflictor, attacker, damage, isVRMelee))
	t0 = qc::VR_IsDummy (targ);
	t1 = t0 != 0.0f;
	if (QI (t1))
	{
		t1 = !qc::VR_Dummy_Hit (targ, inflictor, attacker, damage, isVRMelee);
	}
	if (t0 && t1)
	{
		// return TRUE;
		return G->TRUE_;
	}
	// if(targ.health_target != string_null)
	if (QI (QCPP_SNE (E (targ)->health_target, G->string_null)))
	{
		// MG3_HealthTarget(targ, attacker);
		qc::MG3_HealthTarget (targ, attacker);
	}
	// take = VR_Trailer_Take(targ, attacker, take); // QVR: an oblivious one's beheading cut kills it (vr_trailer.qc)
	take = qc::VR_Trailer_Take (targ, attacker, take);
	// float healthBefore = targ.health;
	healthBefore = E (targ)->health;
	// targ.health = targ.health - take;
	t1 = QF (QCPP_ADDRESS (targ, fld::health, 91826));
	QCPP_STOREP (QI (t1), QI (E (targ)->health - take));
	// VR_BulletTime_Earn(targ, attacker, take, healthBefore); // VR: earned bullet time's meter
	qc::VR_BulletTime_Earn (targ, attacker, take, healthBefore);
	// VR_Gib_Overkill(targ, inflictor, attacker, isVRMelee); // VR: how much of a blow's or a prop's overkill counts to gib it
	qc::VR_Gib_Overkill (targ, inflictor, attacker, isVRMelee);
	// if(targ.health <= 0)
	if (E (targ)->health <= 0.0f)
	{
		// if(isVRMelee && (targ.flags & FL_MONSTER)) // (enemies only: never crates, props or breakables)
		t0 = isVRMelee != 0.0f;
		if (QI (t0))
		{
			t0 = (float)((int)E (targ)->flags & (int)G->FL_MONSTER_);
		}
		if (isVRMelee && t0)
		{
			// if(getVRMeleeBloodlust() == QVR_MELEEBLOODLUST_ENABLED)
			F (OFS_RETURN) = qc::getVRMeleeBloodlust ();
			if (F (OFS_RETURN) == G->cVR_OffHand)
			{
				// float bloodlustAmount = ceil(1 + take / 12) *
				// cvar_hget(cvarh_vr_melee_bloodlust_mult) * 0.75;
				t0 = qbi::ceil (1.0f + (take / 12.0f));
				t0 = t0 * qbi::cvar_hget (G->cvarh_vr_melee_bloodlust_mult);
				bloodlustAmount = t0 * 0.75f;
				// T_Heal(attacker, bloodlustAmount, 1);
				qc::T_Heal (attacker, bloodlustAmount, 1.0f);
			}
			// float hlScore = VR_Highlight_Kill(targ, inflictor, attacker, isVRMelee); // VR: the highlight log (vr_highlights.qc)
		}
		hlScore = qc::VR_Highlight_Kill (targ, inflictor, attacker, isVRMelee);
		// string hlWhat = vr_hl_what;
		hlWhat = G->vr_hl_what.id ();
		// VR_Ragdoll_NoteDeathHit(targ); // VR: active ragdolls: where it was struck
		qc::VR_Ragdoll_NoteDeathHit (targ);
		qc::VR_Ragdoll_NoteDeathBlow (targ, inflictor, attacker, take); // (deathproc: the blow's kind, damage, way)
		// Killed (targ, attacker);
		qc::Killed (targ, attacker);
		// VR_Highlight_Killed(targ, hlScore, hlWhat);
		qc::VR_Highlight_Killed (targ, hlScore, Str (hlWhat));
		// return TRUE;
		return G->TRUE_;
	}
	// if(isVRMelee && (targ.flags & FL_MONSTER)) // (enemies only)
	t0 = isVRMelee != 0.0f;
	if (QI (t0))
	{
		t0 = (float)((int)E (targ)->flags & (int)G->FL_MONSTER_);
	}
	if (isVRMelee && t0)
	{
		// if(getVRMeleeBloodlust() == QVR_MELEEBLOODLUST_ENABLED)
		F (OFS_RETURN) = qc::getVRMeleeBloodlust ();
		if (F (OFS_RETURN) == G->cVR_OffHand)
		{
			// T_Heal(attacker, ceil(take / 12), 1);
			qc::T_Heal (attacker, qbi::ceil (take / 12.0f), 1.0f);
		}
		// VR_HitReact_Hit(targ, inflictor, attacker, take + plated * max(0, cvar_hget(cvarh_vr_agarmor_impulse)));
	}
	t0 = plated * qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_agarmor_impulse));
	qc::VR_HitReact_Hit (targ, inflictor, attacker, take + t0);
	// if(!VR_AGS_Hit(targ, inflictor, attacker, take))
	t0 = qc::VR_AGS_Hit (targ, inflictor, attacker, take);
	if (!QI (t0))
	{
		// VR_AG_Hit(targ, inflictor, attacker, take);
		qc::VR_AG_Hit (targ, inflictor, attacker, take);
	}
	// VR_WP_Hit(targ, inflictor, attacker, take); // VR: a hit on a worn backpack may tear it off (vr_wornpack.qc)
	qc::VR_WP_Hit (targ, inflictor, attacker, take);
	// VR_KdTrig_Hit(targ, inflictor, attacker, take);
	qc::VR_KdTrig_Hit (targ, inflictor, attacker, take);
	// oldself = self;
	// self = targ;
	{
		const SelfScope selfScope (targ);
		// float kdState = self.vr_knockdown;
		kdState = E (G->self)->vr_knockdown;
		// float kdFrame = self.frame;
		kdFrame = E (G->self)->frame;
		// void() kdThink = self.think;
		kdThink = E (G->self)->think.num ();
		// float kdNext = self.nextthink;
		kdNext = E (G->self)->nextthink;
		// VR_Provoke(self, attacker);
		qc::VR_Provoke (G->self, attacker);
		// if(self.th_pain && !VR_Attr_ShrugsPain(self))
		t0 = E (G->self)->th_pain.bits ();
		if (QI (t0))
		{
			t1 = !qc::VR_Attr_ShrugsPain (G->self);
		}
		if (t0 && t1)
		{
			// self.th_pain (attacker, take);
			QCALLD (E (G->self)->th_pain, attacker, take);
			// if(skill == 3 && MG3_NightmarePainRest(self)) // (Dawn of the Machine spares zombies and Chthon: vr_mg3_bn.qc)
			if (G->skill == 3.0f && qc::MG3_NightmarePainRest (G->self))
			{
				// self.pain_finished = time + 5;
				game::self ().set (&qfields::pain_finished, G->time + 5.0f);
			}
			// if(kdState && self.health > 0)
		}
		t0 = kdState != 0.0f;
		if (QI (t0))
		{
			t0 = E (G->self)->health > 0.0f;
		}
		if (kdState && t0)
		{
			// self.frame = kdFrame;
			game::self ().set (&qfields::frame, kdFrame);
			// self.think = kdThink;
			game::self ().set (&qfields::think, game::Fn (kdThink));
			// self.nextthink = kdNext;
			game::self ().set (&qfields::nextthink, kdNext);
			// if(kdState == 1)
			if (kdState == 1.0f)
			{
				// VR_Knockdown_Keep(self, cvar_hget(cvarh_vr_knockdown_hit_time), "hit");
				qc::VR_Knockdown_Keep (G->self, qbi::cvar_hget (G->cvarh_vr_knockdown_hit_time), qstr::hit);
			}
			// self = oldself;
		}
	}
	// return TRUE;
	return G->TRUE_;
}

// combat.qc:2312
float T_DamageImpl (Ent targ, Ent inflictor, Ent attacker, float damage, float isVRMelee)
{
	QCPP_VM ();
	const FnFrame frame (fnum::T_DamageImpl);
	if (targ->vr_debris >= 3.f)
		return damage > 0.f && targ != inflictor ? dynamite::hit (targ, inflictor, attacker, isVRMelee != 0.f) : 0.f;
	float t1 = F (78038); // (read before written on a path: the VM's slot)
	float oldGibSpeed, r;
	int t0;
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
	// damage = VR_Run_Damage(targ, attacker, damage);
	damage = qc::VR_Run_Damage (targ, attacker, damage);
	// if(targ.classname == "func_axe_button" && !MG3_AxeButton_Struck(targ, inflictor, attacker, isVRMelee))
	t0 = QI (QCPP_SEQ (E (targ)->classname, qstr::func_axe_button));
	if (t0)
	{
		t1 = !qc::MG3_AxeButton_Struck (targ, inflictor, attacker, isVRMelee);
	}
	if (QF (t0) && t1)
	{
		// return FALSE; // only a melee blow opens it (vr_mg3_weapons.qc)
		return 0.0f;
	}
	// damage = AD_Resist(targ, inflictor, attacker, damage, isVRMelee); // AD support: AD's ammo resistance (vr_ad_player.qc)
	damage = qc::AD_Resist (targ, inflictor, attacker, damage, isVRMelee);
	// damage = DW_DamageScale(targ, attacker, damage, isVRMelee); // Dwell's Berserk (dw_common.qc)
	damage = qc::DW_DamageScale (targ, attacker, damage, isVRMelee);
	// if(AD_Run(targ))
	t0 = QI (qc::AD_Run (targ) != 0.0f);
	if (t0)
	{
		// return AD_Damage(targ, inflictor, attacker, damage, isVRMelee); // AD support: AD's entities by AD's T_Damage (vr_ad_bridge.qc)
		return qc::AD_Damage (targ, inflictor, attacker, damage, isVRMelee);
	}
	// if(CU_Run(targ))
	t0 = QI (qc::CU_Run (targ) != 0.0f);
	if (t0)
	{
		// return CU_Damage(targ, inflictor, attacker, damage); // Copper's entities by Copper's T_Damage (vr_copper_bridge.qc)
		return qc::CU_Damage (targ, inflictor, attacker, damage);
	}
	// if(targ.vr_shootnade)
	if (E (targ)->vr_shootnade != 0.0f)
	{
		// return VR_GrenShot_Damage(targ, inflictor, attacker, damage, isVRMelee);
		return qc::VR_GrenShot_Damage (game::self (), targ, inflictor, attacker, damage, isVRMelee);
	}
	// QVR: a crucified zombie on its wall (vr_crucified.cpp): its hits summed until they tear it off, then this one dealt
	// to it as an active zombie
	if (qc::VR_Cruc_OnWall (targ.ofs ()) && !qc::VR_Cruc_Damage (targ.ofs (), inflictor.ofs (), attacker.ofs (), damage))
	{
		return G->TRUE_;
	}
	// if(VR_WallTorch_OnWall(targ))
	t0 = QI (qc::VR_WallTorch_OnWall (targ) != 0.0f);
	if (t0)
	{
		// return VR_WallTorch_Shot(targ, inflictor, attacker, damage, isVRMelee); // (its coming off is what the damage does)
		return qc::VR_WallTorch_Shot (targ, inflictor, attacker, damage, isVRMelee);
	}
	// if(VR_Rope_Is(targ))
	t0 = QI (qc::VR_Rope_Is (targ) != 0.0f);
	if (t0)
	{
		// return FALSE; // (ropes8a: a climbing pole takes no damage, ropes8c: nor a chain; its hit's sparks or splinters are the hit's own)
		return 0.0f;
	}
	// float oldGibSpeed = vr_gib_speed;
	oldGibSpeed = G->vr_gib_speed;
	// vr_gib_speed = VR_GibSpeedScale(inflictor, attacker, isVRMelee);
	G->vr_gib_speed = qc::VR_GibSpeedScale (inflictor, attacker, isVRMelee);
	// float r = T_DamageDeal(targ, inflictor, attacker, damage, isVRMelee);
	r = qc::T_DamageDeal (targ, inflictor, attacker, damage, isVRMelee);
	// vr_gib_speed = oldGibSpeed;
	G->vr_gib_speed = oldGibSpeed;
	// return r;
	return r;
}

// combat.qc:2378
float VR_Parry_MeleeMonster (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Parry_MeleeMonster);
	float t0, t1;
	int c;
	// string c = e.classname;
	c = E (e)->classname.id ();
	// return c == "monster_knight" || c == "monster_hell_knight" || c == "monster_ogre" || c == "monster_demon1" ||
	t0 = QCPP_SEQ (c, qstr::monster_knight) || QCPP_SEQ (c, qstr::monster_hell_knight);
	t0 = t0 || QCPP_SEQ (c, qstr::monster_ogre);
	t0 = t0 || QCPP_SEQ (c, qstr::monster_demon1);
	// c == "monster_dog" || c == "monster_shambler" || c == "monster_super_shambler" || c == "monster_fish" || c == "monster_gremlin" ||
	t0 = t0 || QCPP_SEQ (c, qstr::monster_dog);
	t0 = t0 || QCPP_SEQ (c, qstr::monster_shambler);
	t0 = t0 || QCPP_SEQ (c, qstr::monster_super_shambler);
	t0 = t0 || QCPP_SEQ (c, qstr::monster_fish);
	t0 = t0 || QCPP_SEQ (c, qstr::monster_gremlin);
	// c == "monster_mummy" || c == "monster_super_wrath" || c == "monster_sword" || c == "monster_morph" ||
	t0 = t0 || QCPP_SEQ (c, qstr::monster_mummy);
	t0 = t0 || QCPP_SEQ (c, qstr::monster_super_wrath);
	t0 = t0 || QCPP_SEQ (c, qstr::monster_sword);
	t0 = t0 || QCPP_SEQ (c, qstr::monster_morph);
	// c == "monster_dragon" || c == "monster_scourge" || c == "monster_ogre_marksman" || c == "monster_tarbaby" ||
	t0 = t0 || QCPP_SEQ (c, qstr::monster_dragon);
	t0 = t0 || QCPP_SEQ (c, qstr::monster_scourge);
	t0 = t0 || QCPP_SEQ (c, qstr::monster_ogre_marksman);
	t0 = t0 || QCPP_SEQ (c, qstr::monster_tarbaby);
	// e.vr_dummy_striking || e.vr_eshove_striking ||
	t0 = t0 || E (e)->vr_dummy_striking;
	t1 = E (e)->vr_eshove_striking;
	t0 = t0 || t1;
	if (!QI (t0))
	{
		// (e.vr_ag && VR_AG_Striking(e)) || // an armed grunt's punch, swing or thrust (vr_armedgrunt_play.qc)
		t1 = E (e)->vr_ag;
		if (t1 != 0.0f)
		{
			F (OFS_RETURN) = qc::VR_AG_Striking (e);
		}
		t1 = t1 && F (OFS_RETURN);
	}
	t0 = t0 || t1;
	if (!QI (t0))
	{
		// (e.vr_ad_mon & VR_ADM_MELEE) || e.vr_ad_parried; // AD support: AD's monsters that strike in melee (vr_ad_monsters.qc)
		t1 = (float)((int)E (e)->vr_ad_mon & (int)G->VR_ATT_DAGGER_);
	}
	t0 = t0 || t1;
	return t0 || E (e)->vr_ad_parried;
}

// combat.qc:2401
float VR_Parry_Range (Ent e, float usual)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Parry_Range);
	// if(e.vr_melee_blow_time == time && e.vr_melee_blow_reach > usual)
	if (E (e)->vr_melee_blow_time == G->time && E (e)->vr_melee_blow_reach > usual)
	{
		// return e.vr_melee_blow_reach;
		return E (e)->vr_melee_blow_reach;
	}
	// return usual;
	return usual;
}

// combat.qc:2421
float VR_Parry_WeaponLine (Ent p, float hand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Parry_WeaponLine);
	float thing, t6;
	// if(VRIsHandWeaponless(p, hand))
	if ((((E (p)->weapon * (hand != G->cVR_OffHand)) + (E (p)->weapon2 * (hand == G->cVR_OffHand))) == 0.0f) != 0.0f)
	{
		// return FALSE;
		return 0.0f;
	}
	// float thing = VR_Melee_Thing(p, hand);
	thing = qc::VR_Melee_Thing (p, hand);
	// if(thing == VR_MTHING_NONE || thing == VR_MTHING_FIST || !VR_Melee_Line(p, hand, thing))
	t6 = thing == G->cVR_OffHand;
	if (((thing == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) || t6) || !qc::VR_Melee_Line (p, hand, thing))
	{
		// return FALSE;
		return 0.0f;
	}
	// vr_parry_butt = vr_mline_near;
	G->vr_parry_butt = G->vr_mline_near;
	// vr_parry_end = vr_mline_far;
	G->vr_parry_end = G->vr_mline_far;
	// return TRUE;
	return G->TRUE_;
}

// combat.qc:2444
float VR_Parry_LineBlocks (Ent p, glm::vec3 butt, glm::vec3 end, glm::vec3 toAttacker)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Parry_LineBlocks);
	float t1 = F (77533); // (read before written on a path: the VM's slot)
	float len, mu, reach, i, aheadBody, aheadHead, lateral, dz, t0;
	glm::vec3 a, flat, head, side, pt;
	// vector a = end - butt;
	a = end - butt;
	// float len = vlen(a);
	len = qbi::vlen (a);
	// if(len < 1 || fabs(a_z) / len > sin(min(89, max(5, cvar_hget(cvarh_vr_parry_angle))) * 0.0174533))
	t0 = len < 1.0f;
	if (!QI (t0))
	{
		t1 = qbi::fabs (a.z) / len;
		t1 = t1 > qbi::sin (qbi::min_ (89.0f, qbi::max_ (5.0f, qbi::cvar_hget (G->cvarh_vr_parry_angle))) * 0.0174532998f);
	}
	if (t0 || t1)
	{
		// return FALSE;
		return 0.0f;
	}
	// vector flat = a;
	flat = a;
	// flat_z = 0;
	flat.z = 0.0f;
	// if(fabs(normalize(flat) * toAttacker) > 0.866) // cos(30 degrees)
	t0 = qbi::fabs (qdot (qbi::normalize (flat), toAttacker)) > 0.865999997f;
	if (QI (t0))
	{
		// return FALSE;
		return 0.0f;
	}
	// float mu = VRMetersToUnits();
	mu = qc::VRMetersToUnits ();
	// float reach = max(0.3, cvar_hget(cvarh_vr_parry_reach)) * mu;
	reach = qbi::max_ (0.300000012f, qbi::cvar_hget (G->cvarh_vr_parry_reach)) * mu;
	// vector head = VRGetHeadPos(p);
	head = qc::VRGetHeadPos (p);
	// side_x = toAttacker_y;
	side.x = toAttacker.y;
	// side_y = -toAttacker_x;
	side.y = 0.0f - toAttacker.x;
	// side_z = 0;
	side.z = 0.0f;
	// if(fabs((butt + a * 0.5 - (p.origin + head) * 0.5) * side) > 0.5 * mu)
	if (qbi::fabs (qdot ((butt + (a * 0.5f)) - ((E (p)->origin + head) * 0.5f), side)) > (0.5f * mu))
	{
		// return FALSE;
		return 0.0f;
	}
	// for(float i = 0; i <= 4; i++)
	i = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(i <= 4.0f))
			break;
		// vector pt = butt + a * (i * 0.25);
		pt = butt + (a * (i * 0.25f));
		// float aheadBody = (pt - p.origin) * toAttacker;
		aheadBody = qdot (pt - E (p)->origin, toAttacker);
		// float aheadHead = (pt - head) * toAttacker;
		aheadHead = qdot (pt - head, toAttacker);
		// float lateral = fabs((pt - (p.origin + head) * 0.5) * side);
		lateral = qbi::fabs (qdot (pt - ((E (p)->origin + head) * 0.5f), side));
		// float dz = (pt_z - head_z) / mu;
		dz = (pt.z - head.z) / mu;
		// if(max(aheadBody, aheadHead) > 0 && min(aheadBody, aheadHead) < reach && lateral < 0.9 * mu && dz > -1 &&
		t0 = qbi::max_ (aheadBody, aheadHead) > 0.0f;
		if (QI (t0))
		{
			t1 = qbi::min_ (aheadBody, aheadHead) < reach;
		}
		t0 = (t0 && t1) && lateral < (0.899999976f * mu);
		t0 = t0 && (dz > -1.0f);
		// dz < 0.45)
		t1 = dz < 0.449999988f;
		if (t0 && t1)
		{
			// vr_parry_at = pt;
			G->vr_parry_at = pt;
			// return TRUE;
			return G->TRUE_;
		}
		// }
		i = i + 1.0f;
	}
	// return FALSE;
	return 0.0f;
}

// combat.qc:2493
float VR_Parry_Blocks (Ent p, float hand, glm::vec3 toAttacker)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Parry_Blocks);
	float t0, t3;
	glm::vec3 toward, ternary, h, o, v0;
	// if(!VR_Parry_WeaponLine(p, hand))
	t0 = qc::VR_Parry_WeaponLine (p, hand);
	if (!QI (t0))
	{
		// return FALSE;
		return 0.0f;
	}
	// vector toward = toAttacker;
	toward = toAttacker;
	// if(vr_parry_from != '0 0 0')
	if (qvne (G->vr_parry_from, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		// toward = vr_parry_from - (vr_parry_butt + vr_parry_end) * 0.5;
		toward = G->vr_parry_from - ((G->vr_parry_butt + G->vr_parry_end) * 0.5f);
		// toward_z = 0;
		toward.z = 0.0f;
		// toward = vlen(toward) > 1 ? normalize(toward) : toAttacker;
		t0 = qbi::vlen (toward) > 1.0f;
		if (QI (t0))
		{
			v0 = qbi::normalize (toward);
			ternary = v0;
		}
		else
		{
			ternary = toAttacker;
		}
		toward = ternary;
	}
	// if(normalize(vr_parry_end - vr_parry_butt) * toward >
	t0 = qdot (qbi::normalize (G->vr_parry_end - G->vr_parry_butt), toward);
	// cos(min(90, max(0, cvar_hget(cvarh_vr_parry_muzzle_angle))) * 0.0174533))
	F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_parry_muzzle_angle);
	t0 = t0 > qbi::cos (qbi::min_ (90.0f, qbi::max_ (0.0f, F (OFS_RETURN))) * 0.0174532998f);
	if (QI (t0))
	{
		// return FALSE;
		return 0.0f;
	}
	// if(VR_Parry_LineBlocks(p, vr_parry_butt, vr_parry_end, toAttacker))
	t0 = qc::VR_Parry_LineBlocks (p, G->vr_parry_butt, G->vr_parry_end, toAttacker) != 0.0f;
	if (QI (t0))
	{
		// return TRUE;
		return G->TRUE_;
	}
	// if(VRGet2HAiming(p) && VRIsHandEmpty(p, VRGetOtherHand(hand)))
	t3 = !(!(float)((int)E (p)->vrbits0 & (int)G->FL_MONSTER_));
	if (t3 != 0.0f)
	{
		F (OFS_RETURN) = qc::VRIsHandEmpty (p, (G->cVR_OffHand * (hand != G->cVR_OffHand)) + (hand == G->cVR_OffHand));
	}
	if (t3 && F (OFS_RETURN))
	{
		// vector h = VRGetEntHandPos(p, hand);
		h = (E (p)->handpos * float (hand != G->cVR_OffHand)) + (E (p)->offhandpos * float (hand == G->cVR_OffHand));
		// vector o = VR_Melee_HelpGrip(p, VRGetOtherHand(hand)); // where the helping hand holds it
		o = qc::VR_Melee_HelpGrip (p, (G->cVR_OffHand * (hand != G->cVR_OffHand)) + (hand == G->cVR_OffHand));
		// return VR_Parry_LineBlocks(p, o - (h - o) * 0.5, h + (h - o) * 0.5, toAttacker);
		return qc::VR_Parry_LineBlocks (p, o - ((h - o) * 0.5f), h + ((h - o) * 0.5f), toAttacker);
	}
	// return FALSE;
	return 0.0f;
}

// combat.qc:2531
void VR_Parry_Probe (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Parry_Probe);
	float hand, lvl, off, blocks, t0;
	int ternary, ternary_77516;
	glm::vec3 to, a, flat, side, u;
	// vector to = '0 0 0';
	to = glm::vec3 (0.0f, 0.0f, 0.0f);
	// to_x = cos(self.v_viewangle_y * 0.0174533); // the head's yaw (v_angle is the main hand's aim)
	to.x = qbi::cos (self->v_viewangle.y * 0.0174532998f);
	// to_y = sin(self.v_viewangle_y * 0.0174533);
	to.y = qbi::sin (self->v_viewangle.y * 0.0174532998f);
	// for(float hand = 0; hand < 2; hand++)
	hand = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(hand < 2.0f))
			break;
		// if(!VR_Parry_WeaponLine(self, hand))
		t0 = qc::VR_Parry_WeaponLine (self, hand);
		if (!QI (t0))
		{
			// continue;
			// vector a = vr_parry_end - vr_parry_butt;
		}
		else
		{
			a = G->vr_parry_end - G->vr_parry_butt;
			// vector flat = a;
			flat = a;
			// flat_z = 0;
			flat.z = 0.0f;
			// vector side = '0 0 0';
			side = glm::vec3 (0.0f, 0.0f, 0.0f);
			// side_x = to_y;
			side.x = to.y;
			// side_y = -to_x;
			side.y = 0.0f - to.x;
			// float lvl = atan2(fabs(a_z), vlen(flat)) * 57.29578;
			t0 = qbi::fabs (a.z);
			F (OFS_RETURN) = qbi::vlen (flat);
			lvl = bi::atan2 (t0, F (OFS_RETURN)) * 57.2957802f;
			// float off = atan2(fabs(flat * side), fabs(flat * to)) * 57.29578;
			t0 = qbi::fabs (qdot (flat, side));
			F (OFS_RETURN) = qbi::fabs (qdot (flat, to));
			off = bi::atan2 (t0, F (OFS_RETURN)) * 57.2957802f;
			// float blocks = VR_Parry_Blocks(self, hand, to);
			blocks = qc::VR_PoseParries (self) ? qc::VR_Parry_Blocks (self, hand, to) : 0.0f;
			// dprint("parry probe: hand "); dprint(ftos(hand)); dprint(" weapon "); dprint(ftos(VRGetEntWeapon(self, hand)));
			bi::dprint (qstr::parry_probe_hand);
			bi::dprint (bi::ftos (hand));
			bi::dprint (qstr::weapon);
			bi::dprint (bi::ftos ((self->weapon * (hand != G->cVR_OffHand)) + (self->weapon2 * (hand == G->cVR_OffHand))));
			// dprint(": off level "); dprint(ftos(lvl)); dprint(", off the attacker's line "); dprint(ftos(off));
			bi::dprint (qstr::off_level);
			bi::dprint (bi::ftos (lvl));
			bi::dprint (qstr::off_the_attacker_s_line);
			bi::dprint (bi::ftos (off));
			// dprint(", ahead "); dprint(ftos((vr_parry_end - self.origin) * to));
			bi::dprint (qstr::ahead);
			bi::dprint (bi::ftos (qdot (G->vr_parry_end - self->origin, to)));
			// dprint(blocks ? ": PARRIES" : ": no parry");
			if (blocks != 0.0f)
			{
				ternary = qstr::parries.id ();
			}
			else
			{
				ternary = qstr::no_parry.id ();
			}
			bi::dprint (Str (ternary));
			// dprint(VRGet2HAiming(self) ? ", two hands" : ""); dprint(", health "); dprint(ftos(self.health));
			if (!((!(float)((int)self->vrbits0 & (int)G->FL_MONSTER_)) != 0.0f))
			{
				ternary_77516 = qstr::two_hands.id ();
			}
			else
			{
				ternary_77516 = qstr::empty.id ();
			}
			game::dprint (Str (ternary_77516), qstr::health, self->health);
			// vector u = normalize(a);
			u = qbi::normalize (a);
			// dprint(", along (ahead left up) "); dprint(ftos(u * to)); dprint(" "); dprint(ftos(u * side * -1)); dprint(" ");
			bi::dprint (qstr::along_ahead_left_up);
			bi::dprint (bi::ftos (qdot (u, to)));
			bi::dprint (qstr::space);
			bi::dprint (bi::ftos (qdot (u, side) * -1.0f));
			bi::dprint (qstr::space);
			// dprint(ftos(u_z));
			bi::dprint (bi::ftos (u.z));
			// dprint("\n");
			bi::dprint (qstr::nl);
			// }
		}
		hand = hand + 1.0f;
	}
	// };
}

// combat.qc:2566
float VR_Parry_ArmsCrossed (Ent p, glm::vec3 toAttacker)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Parry_ArmsCrossed);
	float t2 = F (77531); // (read before written on a path: the VM's slot)
	float t12 = F (78076); // (read before written on a path: the VM's slot)
	float i, ahead, t0, t5, t11;
	glm::vec3 m, o, rel, ternary, right, v4, v7;
	// if(!cvar_hget(cvarh_vr_parry_unarmed) || !VRIsHandWeaponless(p, cVR_MainHand) || !VRIsHandWeaponless(p, cVR_OffHand))
	t11 = !qbi::cvar_hget (G->cvarh_vr_parry_unarmed);
	if (!QI (t11))
	{
		t0 = E (p)->weapon;
		t2 = !((t0 + (E (p)->weapon2 * 0.0f)) == 0.0f);
	}
	t11 = t11 || t2;
	if (!QI (t11))
	{
		t5 = E (p)->weapon2;
		t12 = !(((E (p)->weapon * 0.0f) + t5) == 0.0f);
	}
	if (t11 || t12)
	{
		// return FALSE;
		return 0.0f;
	}
	// vector m = VRGetEntHandPos(p, cVR_MainHand) - p.origin;
	v4 = (E (p)->handpos * 1.0f) + (E (p)->offhandpos * 0.0f);
	m = v4 - E (p)->origin;
	// vector o = VRGetEntHandPos(p, cVR_OffHand) - p.origin;
	v7 = (E (p)->handpos * 0.0f) + (E (p)->offhandpos * 1.0f);
	o = v7 - E (p)->origin;
	// if(vlen(m - o) > 16)
	t11 = qbi::vlen (m - o) > 16.0f;
	if (QI (t11))
	{
		// return FALSE;
		return 0.0f;
	}
	// for(float i = 0; i < 2; i++)
	i = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(i < 2.0f))
			break;
		// vector rel = i == 0 ? m : o;
		if (i == 0.0f)
		{
			ternary = m;
		}
		else
		{
			ternary = o;
		}
		rel = ternary;
		// float ahead = rel * toAttacker;
		ahead = qdot (rel, toAttacker);
		// if(ahead < 2 || ahead > 40 || rel_z < -4 || rel_z > 50)
		t11 = (ahead < 2.0f) || (ahead > 40.0f);
		t11 = t11 || (rel.z < -4.0f);
		if (t11 || (rel.z > 50.0f))
		{
			// return FALSE;
			return 0.0f;
		}
		// }
		i = i + 1.0f;
	}
	// right_x = toAttacker_y;
	right.x = toAttacker.y;
	// right_y = -toAttacker_x;
	right.y = 0.0f - toAttacker.x;
	// right_z = 0;
	right.z = 0.0f;
	// return m * right - o * right < -1;
	return (qdot (m, right) - qdot (o, right)) < -1.0f;
}

// combat.qc:2602
float VR_Parry_Guard (Ent p, float hand, glm::vec3 xForward)
{
	const FnFrame frame (fnum::VR_Parry_Guard);
	// return VR_Parry_Blocks(p, hand, xForward);
	return qc::VR_Parry_Blocks (p, hand, xForward);
}

// combat.qc:2627
void VR_Parry_Hold (Ent m)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Parry_Hold);
	float t1 = F (78076); // (read before written on a path: the VM's slot)
	float rocking, ternary;
	int t0;
	// m.think = VR_Parry_Recover;
	m.set (&qfields::think, G->VR_Parry_Recover);
	// float rocking = m.vr_parry_frames >= 2 && m.vr_parry_step >= m.vr_parry_frames - 1;
	t0 = QI (E (m)->vr_parry_frames >= 2.0f);
	if (t0)
	{
		t1 = E (m)->vr_parry_step >= (E (m)->vr_parry_frames - 1.0f);
	}
	rocking = QF (t0) && t1;
	// m.nextthink = min(m.vr_parry_stagger_until, time + (rocking ? VR_PARRY_ROCK : 0.1));
	if (rocking != 0.0f)
	{
		ternary = G->VR_PARRY_ROCK_;
	}
	else
	{
		ternary = 0.100000001f;
	}
	m.set (&qfields::nextthink, qbi::min_ (E (m)->vr_parry_stagger_until, G->time + ternary));
	// };
}

// combat.qc:2635
void VR_Parry_Unsway (Ent m)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Parry_Unsway);
	// if(m.vr_parry_sway)
	if (E (m)->vr_parry_sway != 0.0f)
	{
		// m.angles_x = 0;
		QSETF (m, fld::angles_x, 92593, 0.0f);
		// m.angles_z = 0;
		QSETF (m, fld::angles_z, 92595, 0.0f);
		// m.vr_parry_sway = 0;
		m.set (&qfields::vr_parry_sway, 0.0f);
	}
	// };
}

// combat.qc:2647
void VR_Parry_Pose (Ent m)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Parry_Pose);
	float n, s, ternary, t, t0;
	// float n = m.vr_parry_frames;
	n = E (m)->vr_parry_frames;
	// if(n >= 2)
	if (n >= 2.0f)
	{
		// float s = m.vr_parry_step + 1;
		s = E (m)->vr_parry_step + 1.0f;
		// m.vr_parry_step = s;
		m.set (&qfields::vr_parry_step, s);
		// m.frame = m.vr_parry_frame0 + (s < n ? s : n - 2 + ((s - n) & 1));
		t0 = E (m)->vr_parry_frame0;
		if (s < n)
		{
			ternary = s;
		}
		else
		{
			ternary = (n - 2.0f) + (float)((int)(s - n) & (int)1.0f);
		}
		m.set (&qfields::frame, t0 + ternary);
	}
	// if(m.vr_parry_sway)
	if (E (m)->vr_parry_sway != 0.0f)
	{
		// float t = time - m.vr_parry_stagger_start;
		t = G->time - E (m)->vr_parry_stagger_start;
		// m.angles_z = m.vr_parry_sway * sin(t * 6.9);
		t0 = E (m)->vr_parry_sway;
		t0 = t0 * qbi::sin (t * 6.9000001f);
		QSETF (m, fld::angles_z, 92628, t0);
		// m.angles_x = m.vr_parry_sway * 0.6 * sin(t * 4.4 + 1.3);
		t0 = E (m)->vr_parry_sway * 0.600000024f;
		t0 = t0 * qbi::sin ((t * 4.4000001f) + 1.29999995f);
		QSETF (m, fld::angles_x, 92636, t0);
	}
	// };
}

// combat.qc:2668
float VR_Leap_BlowEnded (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Leap_BlowEnded);
	float t1 = F (78076); // (read before written on a path: the VM's slot)
	float t0;
	// return self.health <= 0 || self.vr_parry_stagger_until > time;
	t0 = self->health <= 0.0f;
	if (!QI (t0))
	{
		t1 = self->vr_parry_stagger_until > G->time;
	}
	return t0 || t1;
}

// combat.qc:2673
void VR_Parry_Recover ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Parry_Recover);
	// if(self.health <= 0 || self.vr_knockdown)
	if ((E (G->self)->health <= 0.0f) || E (G->self)->vr_knockdown)
	{
		// return;
		return;
	}
	// if(time < self.vr_parry_stagger_until)
	if (G->time < E (G->self)->vr_parry_stagger_until)
	{
		// VR_Parry_Pose(self);
		qc::VR_Parry_Pose (G->self);
		// VR_Parry_Hold(self);
		qc::VR_Parry_Hold (G->self);
		// return;
		return;
	}
	// VR_Parry_Unsway(self);
	qc::VR_Parry_Unsway (G->self);
	// self.vr_parry_stagger_until = 0;
	game::self ().set (&qfields::vr_parry_stagger_until, 0.0f);
	// self.vr_melee_begun = 0;
	game::self ().set (&qfields::vr_melee_begun, 0.0f);
	// self.attack_state = AS_STRAIGHT;
	game::self ().set (&qfields::attack_state, G->TRUE_);
	// time - self.vr_parry_stagger_start));
	bi::dprint (bi::sprintf (qstr::parry_interrupt_s_recovered_its_pose,
	                         E (G->self)->classname.bits (),
	                         G->time - E (G->self)->vr_parry_stagger_start));
	// self.th_run();
	QCALLD (E (G->self)->th_run);
	// };
}

// combat.qc:2718
float VR_Parry_TimingShare ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Parry_TimingShare);
	float t0;
	// float() VR_Parry_TimingShare = { return 1 - min(1, max(0, vr_parry_timing_cut)); };
	t0 = 1.0f - qbi::min_ (1.0f, qbi::max_ (0.0f, G->vr_parry_timing_cut));
	return t0;
}

// combat.qc:2728
float VR_Poise (Ent m)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Poise);
	// return monstergroupget(m, MGP_POISE);
	return bi::monstergroupget (m, G->MGP_POISE_);
}

// combat.qc:2735
float VR_Poise_Factor (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Poise_Factor);
	float k, poise, ternary, t0;
	// float k = max(0, cvar_hget(cvarh_vr_poise_chances));
	k = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_poise_chances));
	// float poise = VR_Poise(e);
	poise = qc::VR_Poise (e);
	// if(poise < 0)
	if (poise < 0.0f)
	{
		// poise = VR_POISE_OFF;
		poise = G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
	}
	// return (k > 0 && poise > 1) ? pow(poise, -k) : 1;
	if ((k > 0.0f) && (poise > 1.0f))
	{
		t0 = bi::pow (poise, 0.0f - k);
		ternary = t0;
		return ternary;
	}
	ternary = 1.0f;
	return ternary;
}

// combat.qc:2748
void VR_Parry_GuardFrame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Parry_GuardFrame);
	const Ent self = game::self ();
	float yaw, up, ternary, ternary_77514, ternary_77515, ternary_77516, ternary_77517, ternary_77518, t0, t1;
	glm::vec3 fwd, oldForward, oldRight, oldUp, v0, v1;
	// if(cvar_hget(cvarh_vr_parry) && VR_HandLinesKept(self))
	t0 = qbi::cvar_hget (G->cvarh_vr_parry);
	t1 = t0 != 0.0f;
	if (QI (t1))
	{
		F (OFS_RETURN) = qc::VR_HandLinesKept (G->self);
	}
	if (t0 && F (OFS_RETURN))
	{
		// VR_DRP_HandLines(self); // (a directional parry's timing: vr_dirparry.qc VR_DRP_BecameValid; a bot's swing's line)
		qc::VR_DRP_HandLines (G->self);
	}
	// if(!cvar_hget(cvarh_vr_parry) || !cvar_hget(cvarh_vr_parry_balance) || !VRHandsTracked(self))
	if ((!qbi::cvar_hget (G->cvarh_vr_parry) || !qbi::cvar_hget (G->cvarh_vr_parry_balance)) ||
	    !(!(!(float)((int)self->vrbits0 & (int)G->QVR_VRBITS0_HANDSTRACKED_))))
	{
		// self.vr_guard_up_m = 0;
		self.set (&qfields::vr_guard_up_m, 0.0f);
		// self.vr_guard_up_o = 0;
		self.set (&qfields::vr_guard_up_o, 0.0f);
		// self.vr_guard_up_x = 0;
		self.set (&qfields::vr_guard_up_x, 0.0f);
		// return;
		return;
	}
	// float yaw = self.v_viewangle_y * 0.0174533;
	yaw = self->v_viewangle.y * 0.0174532998f;
	// vector fwd = '1 0 0' * cos(yaw) + '0 1 0' * sin(yaw);
	v0 = glm::vec3 (1.0f, 0.0f, 0.0f) * qbi::cos (yaw);
	v1 = glm::vec3 (0.0f, 1.0f, 0.0f) * qbi::sin (yaw);
	fwd = v0 + v1;
	// vector oldForward = v_forward;
	oldForward = G->v_forward;
	// vector oldRight = v_right;
	oldRight = G->v_right;
	// vector oldUp = v_up;
	oldUp = G->v_up;
	const bool poseParries = qc::VR_PoseParries (self); // (flatparry: a flat guard is up from its key, not its pose)
	// float up = VR_Parry_Guard(self, cVR_MainHand, fwd);
	up = poseParries ? qc::VR_Parry_Guard (G->self, G->TRUE_, fwd) : 0.0f;
	// self.vr_guard_up_m = !up ? 0 : self.vr_guard_up_m ? self.vr_guard_up_m : time;
	if (!QI (up))
	{
		ternary = 0.0f;
	}
	else
	{
		if (self->vr_guard_up_m != 0.0f)
		{
			ternary_77514 = self->vr_guard_up_m;
		}
		else
		{
			ternary_77514 = G->time;
		}
		ternary = ternary_77514;
	}
	self.set (&qfields::vr_guard_up_m, ternary);
	// up = VR_Parry_Guard(self, cVR_OffHand, fwd);
	up = poseParries ? qc::VR_Parry_Guard (G->self, G->cVR_OffHand, fwd) : 0.0f;
	// self.vr_guard_up_o = !up ? 0 : self.vr_guard_up_o ? self.vr_guard_up_o : time;
	if (!QI (up))
	{
		ternary_77515 = 0.0f;
	}
	else
	{
		if (self->vr_guard_up_o != 0.0f)
		{
			ternary_77516 = self->vr_guard_up_o;
		}
		else
		{
			ternary_77516 = G->time;
		}
		ternary_77515 = ternary_77516;
	}
	self.set (&qfields::vr_guard_up_o, ternary_77515);
	// up = VR_Parry_ArmsCrossed(self, fwd);
	up = poseParries ? qc::VR_Parry_ArmsCrossed (G->self, fwd) : 0.0f;
	// self.vr_guard_up_x = !up ? 0 : self.vr_guard_up_x ? self.vr_guard_up_x : time;
	if (!QI (up))
	{
		ternary_77517 = 0.0f;
	}
	else
	{
		if (self->vr_guard_up_x != 0.0f)
		{
			ternary_77518 = self->vr_guard_up_x;
		}
		else
		{
			ternary_77518 = G->time;
		}
		ternary_77517 = ternary_77518;
	}
	self.set (&qfields::vr_guard_up_x, ternary_77517);
	// v_forward = oldForward;
	G->v_forward = oldForward;
	// v_right = oldRight;
	G->v_right = oldRight;
	// v_up = oldUp;
	G->v_up = oldUp;
	// };
}

// combat.qc:2778
float VR_Parry_Strength (Ent p, float hand, float xCrossed)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Parry_Strength);
	float t17 = F (77533); // (read before written on a path: the VM's slot)
	float f, tool, twoHands, heft, ternary, light, since, ternary_77510, ternary_77511, ternary_77513, ternary_77514,
	    ternary_77515, t0, t11, t16;
	int ternary_77508, ternary_77512;
	// float f = vr_parry_test_force - 10 * floor(vr_parry_test_force / 10); // (a test's: 1 bare, 2 one hand, 3 two)
	t0 = 10.0f * qbi::floor (G->vr_parry_test_force / 10.0f);
	f = G->vr_parry_test_force - t0;
	// if(xCrossed)
	if (xCrossed != 0.0f)
	{
		// tool = max(0, cvar_hget(cvarh_vr_parry_tool_hand));
		tool = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_parry_tool_hand));
		// twoHands = TRUE;
		twoHands = G->TRUE_;
		// else
		// float heft = VRIsHandWeaponless(p, hand) ? 0 :
	}
	else
	{
		if ((((E (p)->weapon * (hand != G->cVR_OffHand)) + (E (p)->weapon2 * (hand == G->cVR_OffHand))) == 0.0f) != 0.0f)
		{
			ternary = 0.0f;
			// min(1, max(0, weaponheft(WeaponIdToModel(VRGetEntWeapon(p, hand), VRGetEntWeaponFlags(p, hand)))));
		}
		else
		{
			t11 = (E (p)->weapon * (hand != G->cVR_OffHand)) + (E (p)->weapon2 * (hand == G->cVR_OffHand));
			ternary = qbi::min_ (1.0f,
			                     qbi::max_ (0.0f,
			                                bi::weaponheft (Str (QI (
			                                    qc::WeaponIdToModel (t11,
			                                                         (E (p)->weaponflags * (hand != G->cVR_OffHand)) +
			                                                             (E (p)->weaponflags2 * (hand == G->cVR_OffHand)))
			                                        .bits ())))));
		}
		heft = ternary;
		// float light = max(0, cvar_hget(cvarh_vr_parry_tool_weapon));
		light = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_parry_tool_weapon));
		// tool = light + (max(0, cvar_hget(cvarh_vr_parry_tool_heavy)) - light) * heft;
		t11 = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_parry_tool_heavy)) - light;
		tool = light + (t11 * heft);
		// twoHands = vr_parry_test_force ? f == 3 : VRGet2HAiming(p);
		if (G->vr_parry_test_force != 0.0f)
		{
			ternary_77508 = QI (f == 3.0f);
		}
		else
		{
			ternary_77508 = QI (!(!(float)((int)E (p)->vrbits0 & (int)G->FL_MONSTER_)));
		}
		twoHands = QF (ternary_77508);
		// float since = xCrossed ? p.vr_guard_up_x : VR_HAND_FIELD(p, hand, vr_guard_up_m, vr_guard_up_o);
	}
	if (xCrossed != 0.0f)
	{
		ternary_77510 = E (p)->vr_guard_up_x;
	}
	else
	{
		if (hand == G->TRUE_)
		{
			ternary_77511 = E (p)->vr_guard_up_m;
		}
		else
		{
			ternary_77511 = E (p)->vr_guard_up_o;
		}
		ternary_77510 = ternary_77511;
	}
	since = ternary_77510;
	// vr_parry_welltimed = vr_parry_test_force ? vr_parry_test_force >= 10 :
	if (G->vr_parry_test_force != 0.0f)
	{
		ternary_77512 = QI (G->vr_parry_test_force >= 10.0f);
		// vr_parry_dir_timed >= 0 ? vr_parry_dir_timed :
	}
	else
	{
		if (G->vr_parry_dir_timed >= 0.0f)
		{
			ternary_77513 = G->vr_parry_dir_timed;
			// since > 0 && time - since <= max(0, cvar_hget(cvarh_vr_parry_timed_window));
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
	// return tool * (twoHands ? max(0, cvar_hget(cvarh_vr_parry_grip_2h)) : 1) *
	if (twoHands != 0.0f)
	{
		t16 = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_parry_grip_2h));
		ternary_77514 = t16;
	}
	else
	{
		ternary_77514 = 1.0f;
	}
	t16 = tool * ternary_77514;
	// (vr_parry_welltimed ? max(0, cvar_hget(cvarh_vr_parry_timed)) : 1);
	if (G->vr_parry_welltimed != 0.0f)
	{
		t17 = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_parry_timed));
		ternary_77515 = t17;
	}
	else
	{
		ternary_77515 = 1.0f;
	}
	return t16 * ternary_77515;
}

// combat.qc:2808
void VR_Parry_InterruptFor (Ent m, Ent p, float xStagger)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Parry_InterruptFor);
	float stagger, ragdollOk, ragged, frameBefore, ternary, t0, t1;
	int oldSelf;
	// if(m.health <= 0 || m.vr_knockdown || m.vr_dummy_striking || !m.th_run)
	t0 = (E (m)->health <= 0.0f) || E (m)->vr_knockdown;
	t1 = E (m)->vr_dummy_striking;
	if ((t0 || t1) || !(E (m)->th_run))
	{
		// return;
		return;
	}
	// float stagger = xStagger / VR_Attr_Mult(m, VR_ATTR_ST_RECOVER); // (an elite back sooner: vr_elite_recover)
	stagger = xStagger / qc::VR_Attr_Mult (m, G->MOVETYPE_BOUNCE_);
	// float ragdollOk = !vr_parry_noragdoll; // (parry balance's flinch: VR_Parry_Interrupt)
	ragdollOk = !G->vr_parry_noragdoll;
	// m.vr_parry_stagger_until = time + stagger;
	t1 = QF (QCPP_ADDRESS (m, fld::vr_parry_stagger_until, 92966));
	QCPP_STOREP (QI (t1), QI (G->time + stagger));
	// vr_parry_last_stagger = stagger;
	G->vr_parry_last_stagger = stagger;
	// m.attack_finished = max(m.attack_finished, m.vr_parry_stagger_until);
	m.set (&qfields::attack_finished, qbi::max_ (E (m)->attack_finished, E (m)->vr_parry_stagger_until));
	// m.attack_state = AS_STRAIGHT;
	m.set (&qfields::attack_state, G->TRUE_);
	// m.vr_melee_begun = 0;
	m.set (&qfields::vr_melee_begun, 0.0f);
	// entity oldSelf = self;
	oldSelf = G->self.ofs ();
	// self = m;
	G->self = m;
	// if(m.classname == "monster_demon1" || m.classname == "monster_dog" || m.classname == "monster_tarbaby")
	t0 = QCPP_SEQ (E (m)->classname, qstr::monster_demon1);
	if (!QI (t0))
	{
		t1 = QCPP_SEQ (E (m)->classname, qstr::monster_dog);
	}
	t0 = t0 || t1;
	if (!QI (t0))
	{
		t1 = QCPP_SEQ (E (m)->classname, qstr::monster_tarbaby);
	}
	if (t0 || t1)
	{
		// m.touch = SUB_Null;
		m.set (&qfields::touch, G->SUB_Null);
		// m.movetype = MOVETYPE_STEP;
		m.set (&qfields::movetype, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	}
	// float ragged = FALSE;
	ragged = 0.0f;
	// if(ragdollOk && m.classname != "monster_dragon")
	t0 = ragdollOk != 0.0f;
	if (QI (t0))
	{
		t0 = QCPP_SNE (E (m)->classname, qstr::monster_dragon);
	}
	if (ragdollOk && t0)
	{
		// ragged = VR_Parry_Ragdoll(m, p, stagger);
		ragged = qc::VR_Parry_Ragdoll (m, p, stagger);
	}
	// vr_parry_rag_nofall = FALSE;
	G->vr_parry_rag_nofall = G->cVR_OffHand;
	// if(ragged)
	if (ragged != 0.0f)
	{
		// self = oldSelf;
		G->self = Ent (oldSelf);
		// dprint(sprintf("parry interrupt: %s staggered %.2f s (an active ragdoll)\n", m.classname, stagger));
		bi::dprint (bi::sprintf (qstr::parry_interrupt_s_staggered_2f_s, E (m)->classname.bits (), stagger));
		// return;
		return;
	}
	// m.vr_parry_frames = 0;
	m.set (&qfields::vr_parry_frames, 0.0f);
	// m.vr_parry_step = 0;
	m.set (&qfields::vr_parry_step, 0.0f);
	// m.vr_parry_stagger_start = time;
	m.set (&qfields::vr_parry_stagger_start, G->time);
	// float frameBefore = m.frame;
	frameBefore = E (m)->frame;
	// if(m.classname == "monster_dragon")
	if (QCPP_SEQ (E (m)->classname, qstr::monster_dragon))
	{
		// VR_Dragon_ParryInterrupt();
		qc::VR_Dragon_ParryInterrupt (game::self ());
		// else if((m.th_pain || m.vr_ad_mon) && m.classname != "monster_tarbaby" && m.classname != "monster_morph")
	}
	else
	{
		t1 = E (m)->vr_ad_mon;
		t0 = E (m)->th_pain.bits () || t1;
		if (QI (t0))
		{
			t1 = QCPP_SNE (E (m)->classname, qstr::monster_tarbaby);
		}
		t0 = t0 && t1;
		if (QI (t0))
		{
			t1 = QCPP_SNE (E (m)->classname, qstr::monster_morph);
		}
		if (t0 && t1)
		{
			// m.pain_finished = 0;
			m.set (&qfields::pain_finished, 0.0f);
			// if(VR_AD_Code(m))
			t0 = qc::VR_AD_Code (m) != 0.0f;
			if (QI (t0))
			{
				// VR_AD_Pain(m, p, 1000, 0); // AD support: AD's pain function (vr_ad_monsters.qc)
				qc::VR_AD_Pain (m, p, 1000.0f, 0.0f);
				// else
				// m.th_pain(p, 1000);
			}
			else
			{
				QCALLD (E (m)->th_pain, p, 1000.0f);
				// if(m.frame != frameBefore)
			}
			if (E (m)->frame != frameBefore)
			{
				// m.vr_parry_frame0 = m.frame;
				m.set (&qfields::vr_parry_frame0, E (m)->frame);
				// m.vr_parry_frames = floor(min(4, max(1, cvar_hget(cvarh_vr_parry_stagger_frames))));
				F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_parry_stagger_frames);
				F (OFS_RETURN) = qbi::max_ (1.0f, F (OFS_RETURN));
				F (OFS_RETURN) = qbi::floor (qbi::min_ (4.0f, F (OFS_RETURN)));
				m.set (&qfields::vr_parry_frames, F (OFS_RETURN));
			}
			// VR_Parry_Unsway(m);
		}
	}
	qc::VR_Parry_Unsway (m);
	// if(m.classname != "monster_dragon")
	if (QI (QCPP_SNE (E (m)->classname, qstr::monster_dragon)))
	{
		// m.vr_parry_sway = min(15, max(0, cvar_hget(cvarh_vr_parry_stagger_sway)));
		F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_parry_stagger_sway);
		F (OFS_RETURN) = qbi::max_ (0.0f, F (OFS_RETURN));
		F (OFS_RETURN) = qbi::min_ (15.0f, F (OFS_RETURN));
		m.set (&qfields::vr_parry_sway, F (OFS_RETURN));
	}
	// VR_Parry_Hold(m);
	qc::VR_Parry_Hold (m);
	// self = oldSelf;
	G->self = Ent (oldSelf);
	// stagger, m.vr_parry_frames, m.vr_parry_frames ? m.vr_parry_frame0 : m.frame, frameBefore, m.vr_parry_sway));
	if (E (m)->vr_parry_frames != 0.0f)
	{
		ternary = E (m)->vr_parry_frame0;
	}
	else
	{
		ternary = E (m)->frame;
	}
	bi::dprint (bi::sprintf (qstr::parry_interrupt_s_staggered_2f_s_2,
	                         E (m)->classname.bits (),
	                         stagger,
	                         E (m)->vr_parry_frames,
	                         ternary,
	                         frameBefore,
	                         E (m)->vr_parry_sway));
	// };
}

// combat.qc:2886
void VR_Parry_Interrupt (Ent m, Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Parry_Interrupt);
	float stagger, ragdollOk, poise, ratio, ternary, lo, hi, flinch, window, ternary_77513, shorter, t0, t1;
	int how, ternary_77507, ternary_77508, ternary_77515, ternary_77516;
	// if(m.health <= 0 || m.vr_knockdown || m.vr_dummy_striking || !m.th_run)
	t0 = (E (m)->health <= 0.0f) || E (m)->vr_knockdown;
	t1 = E (m)->vr_dummy_striking;
	t0 = t0 || t1;
	if (!QI (t0))
	{
		t1 = !(E (m)->th_run);
	}
	if (t0 || t1)
	{
		// return;
		return;
	}
	// float stagger = min(3, max(0.1, cvar_hget(cvarh_vr_parry_stagger)));
	stagger = qbi::min_ (3.0f, qbi::max_ (0.100000001f, qbi::cvar_hget (G->cvarh_vr_parry_stagger)));
	// float ragdollOk = TRUE;
	ragdollOk = G->TRUE_;
	// vr_parry_rag_nofall = FALSE;
	G->vr_parry_rag_nofall = G->cVR_OffHand;
	// if(cvar_hget(cvarh_vr_parry_balance))
	t0 = qbi::cvar_hget (G->cvarh_vr_parry_balance) != 0.0f;
	if (QI (t0))
	{
		// float poise = VR_Poise(m);
		poise = qc::VR_Poise (m);
		// float ratio = poise < 0 ? 0 : vr_parry_strength / max(0.05, poise);
		if (poise < 0.0f)
		{
			ternary = 0.0f;
		}
		else
		{
			ternary = G->vr_parry_strength / qbi::max_ (0.0500000007f, poise);
		}
		ratio = ternary;
		// string how = "";
		how = qstr::empty.id ();
		// if(poise < 0 || ratio < max(0, cvar_hget(cvarh_vr_parry_block_below)))
		t0 = poise < 0.0f;
		if (!QI (t0))
		{
			t1 = ratio < qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_parry_block_below));
		}
		if (t0 || t1)
		{
			// vr_parry_strength, vr_parry_welltimed ? " (well timed)" : "", poise < 0 ? "off" : ftos(poise), ratio));
			if (G->vr_parry_welltimed != 0.0f)
			{
				ternary_77507 = qstr::well_timed.id ();
			}
			else
			{
				ternary_77507 = qstr::empty.id ();
			}
			if (poise < 0.0f)
			{
				ternary_77508 = qstr::off.id ();
			}
			else
			{
				ternary_77508 = bi::ftos (poise).id ();
			}
			bi::dprint (bi::sprintf (qstr::parry_outcome_s_strength_2f_s,
			                         E (m)->classname.bits (),
			                         G->vr_parry_strength,
			                         ternary_77507,
			                         ternary_77508,
			                         ratio));
			// return;
			return;
		}
		// float lo = max(0.1, cvar_hget(cvarh_vr_parry_stagger_min));
		lo = qbi::max_ (0.100000001f, qbi::cvar_hget (G->cvarh_vr_parry_stagger_min));
		// float hi = max(lo, cvar_hget(cvarh_vr_parry_stagger_max));
		hi = qbi::max_ (lo, qbi::cvar_hget (G->cvarh_vr_parry_stagger_max));
		// float flinch = min(3, max(0.1, cvar_hget(cvarh_vr_parry_flinch)));
		flinch = qbi::min_ (3.0f, qbi::max_ (0.100000001f, qbi::cvar_hget (G->cvarh_vr_parry_flinch)));
		// if(ratio < 1)
		if (ratio < 1.0f)
		{
			// stagger = flinch;
			stagger = flinch;
			// ragdollOk = FALSE;
			ragdollOk = G->cVR_OffHand;
			// how = "flinch";
			how = qstr::flinch.id ();
			// else if(ratio <= 2)
		}
		else if (ratio <= 2.0f)
		{
			// stagger = lo + (hi - lo) * (ratio - 1);
			t1 = ratio - 1.0f;
			stagger = lo + ((hi - lo) * t1);
			// vr_parry_rag_nofall = TRUE;
			G->vr_parry_rag_nofall = G->TRUE_;
			// how = "stagger";
			how = qstr::stagger.id ();
			// else
			// stagger = hi + (max(hi, cvar_hget(cvarh_vr_parry_stagger_heavy)) - hi) * min(1, ratio - 2);
		}
		else
		{
			t0 = qbi::max_ (hi, qbi::cvar_hget (G->cvarh_vr_parry_stagger_heavy)) - hi;
			t1 = ratio - 2.0f;
			t0 = t0 * qbi::min_ (1.0f, t1);
			stagger = hi + t0;
			// how = "heavy stagger";
			how = qstr::heavy_stagger.id ();
			// float window = max(0, cvar_hget(cvarh_vr_parry_repeat_window));
		}
		window = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_parry_repeat_window));
		// m.vr_parry_rep_n = (m.vr_parry_rep_time > 0 && time - m.vr_parry_rep_time < window) ? m.vr_parry_rep_n + 1 : 0;
		if (E (m)->vr_parry_rep_time > 0.0f && (G->time - E (m)->vr_parry_rep_time) < window)
		{
			ternary_77513 = E (m)->vr_parry_rep_n + 1.0f;
		}
		else
		{
			ternary_77513 = 0.0f;
		}
		m.set (&qfields::vr_parry_rep_n, ternary_77513);
		// m.vr_parry_rep_time = time;
		m.set (&qfields::vr_parry_rep_time, G->time);
		// float shorter = pow(min(1, max(0.05, cvar_hget(cvarh_vr_parry_repeat))), m.vr_parry_rep_n * max(1, poise));
		F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_parry_repeat);
		F (OFS_RETURN) = qbi::max_ (0.0500000007f, F (OFS_RETURN));
		F (OFS_RETURN) = qbi::min_ (1.0f, F (OFS_RETURN));
		t0 = E (m)->vr_parry_rep_n;
		t1 = F (OFS_RETURN);
		t0 = t0 * qbi::max_ (1.0f, poise);
		shorter = bi::pow (t1, t0);
		// stagger = min(3, max(0.1, stagger * shorter * VR_Parry_TimingShare()));
		t0 = stagger * shorter;
		t0 = t0 * qc::VR_Parry_TimingShare ();
		stagger = qbi::min_ (3.0f, qbi::max_ (0.100000001f, t0));
		// if(ragdollOk && stagger < flinch)
		if (ragdollOk && (stagger < flinch))
		{
			// ragdollOk = FALSE; // (cut that short, a flinch)
			ragdollOk = G->cVR_OffHand;
		}
		// vr_parry_welltimed ? " (well timed)" : "", poise, ratio)); // (sprintf: 8 arguments at most)
		if (G->vr_parry_welltimed != 0.0f)
		{
			ternary_77515 = qstr::well_timed.id ();
		}
		else
		{
			ternary_77515 = qstr::empty.id ();
		}
		bi::dprint (bi::sprintf (qstr::parry_outcome_s_strength_2f_s_2,
		                         E (m)->classname.bits (),
		                         G->vr_parry_strength,
		                         ternary_77515,
		                         poise,
		                         ratio));
		// dprint(sprintf("%s %.2f s%s (repeat %g, x%.2f, timing x%.2f)\n", how, stagger, ragdollOk ? "" : " (no ragdoll)",
		if (ragdollOk != 0.0f)
		{
			ternary_77516 = qstr::empty.id ();
		}
		else
		{
			ternary_77516 = qstr::no_ragdoll.id ();
			// m.vr_parry_rep_n, shorter, VR_Parry_TimingShare()));
		}
		F (OFS_RETURN) = qc::VR_Parry_TimingShare ();
		bi::dprint (
		    bi::sprintf (qstr::s_2f_s_s_repeat_g, how, stagger, ternary_77516, E (m)->vr_parry_rep_n, shorter, F (OFS_RETURN)));
		// else
		// stagger = max(0.1, stagger * VR_Parry_TimingShare());
	}
	else
	{
		t0 = stagger * qc::VR_Parry_TimingShare ();
		stagger = qbi::max_ (0.100000001f, t0);
		// vr_parry_noragdoll = !ragdollOk;
	}
	G->vr_parry_noragdoll = !ragdollOk;
	// VR_Parry_InterruptFor(m, p, stagger);
	qc::VR_Parry_InterruptFor (m, p, stagger);
	// vr_parry_noragdoll = FALSE;
	G->vr_parry_noragdoll = G->cVR_OffHand;
	// vr_parry_rag_nofall = FALSE;
	G->vr_parry_rag_nofall = G->cVR_OffHand;
	// };
}

// combat.qc:2956
float VR_Parry_HandFor (Ent targ, glm::vec3 to)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Parry_HandFor);
	float h;
	bool t0;
	if (!qc::VR_PoseParries (targ))
	{
		return -1.0f;
	}
	// entity was = self;
	// self = targ;
	const SelfScope selfScope (targ);
	// float h = -1;
	h = -1.0f;
	// if(VR_Parry_Blocks(targ, cVR_MainHand, to))
	t0 = qc::VR_Parry_Blocks (targ, G->TRUE_, to) != 0.0f;
	if (t0)
	{
		// h = cVR_MainHand;
		h = G->TRUE_;
		// else if(VR_Parry_Blocks(targ, cVR_OffHand, to))
	}
	else
	{
		t0 = qc::VR_Parry_Blocks (targ, G->cVR_OffHand, to) != 0.0f;
		if (t0)
		{
			// h = cVR_OffHand;
			h = G->cVR_OffHand;
		}
		// self = was;
	}
	// return h;
	return h;
}

// combat.qc:2980
float VR_Parry_FlatGuard (Ent p, glm::vec3 to)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Parry_FlatGuard);
	float h, cone, off, t0;
	glm::vec3 ternary;
	// float h = VR_FlatGuardHand(p);
	h = qc::VR_FlatGuardHand (p);
	// float cone = cvar_hget(cvarh_vr_flat_parry_cone);
	cone = qbi::cvar_hget (G->cvarh_vr_flat_parry_cone);
	// if(h < 0 || cone <= 0 || VRIsHandWeaponless(p, h))
	if (((h < 0.0f) || (cone <= 0.0f)) ||
	    ((E (p)->weapon * (h != G->cVR_OffHand)) + (E (p)->weapon2 * (h == G->cVR_OffHand))) == 0.0f)
	{
		// return -1;
		return -1.0f;
	}
	// float off = fabs(anglemod(vectoyaw(to) - p.v_viewangle_y + 180) - 180);
	bi::vectoyaw (to);
	off = qbi::fabs (bi::anglemod ((F (OFS_RETURN) - E (p)->v_viewangle.y) + 180.0f) - 180.0f);
	// if(off > min(180, cone * 0.5))
	t0 = off > qbi::min_ (180.0f, cone * 0.5f);
	if (QI (t0))
	{
		// dprint(sprintf("parry: flat guard: the blow from %g degrees off the view (the cone %g): not in front\n", rint(off), cone));
		F (OFS_RETURN) = qbi::rint (off);
		bi::dprint (bi::sprintf (qstr::parry_flat_guard_the_blow_from, F (OFS_RETURN), cone));
		// return -1;
		return -1.0f;
	}
	// entity was = self;
	// self = p;
	{
		const SelfScope selfScope (p);
		// vr_parry_at = VR_Parry_WeaponLine(p, h) ? (vr_parry_butt + vr_parry_end) * 0.5 : VRGetEntHandPos(p, h);
		t0 = qc::VR_Parry_WeaponLine (p, h) != 0.0f;
		if (QI (t0))
		{
			ternary = (G->vr_parry_butt + G->vr_parry_end) * 0.5f;
		}
		else
		{
			ternary = (E (p)->handpos * float (h != G->cVR_OffHand)) + (E (p)->offhandpos * float (h == G->cVR_OffHand));
		}
		G->vr_parry_at = ternary;
		// self = was;
	}
	// dprint(sprintf("parry: flat guard: hand %g, the blow from %g degrees off the view\n", h, rint(off)));
	bi::dprint (bi::sprintf (qstr::parry_flat_guard_hand_g_the, h, qbi::rint (off)));
	// return h;
	return h;
}

// combat.qc:3009
float VR_Parry_FlatFists (Ent p, glm::vec3 to)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Parry_FlatFists);
	float cone, off, t0;
	// float cone = cvar_hget(cvarh_vr_flat_fist_guard_cone);
	cone = qbi::cvar_hget (G->cvarh_vr_flat_fist_guard_cone);
	// if(cone <= 0 || !VR_FlatFistGuard(p))
	if (cone <= 0.0f || !qc::VR_FlatFistGuard (p))
	{
		// return FALSE;
		return 0.0f;
	}
	// float off = fabs(anglemod(vectoyaw(to) - p.v_viewangle_y + 180) - 180);
	bi::vectoyaw (to);
	off = qbi::fabs (bi::anglemod ((F (OFS_RETURN) - E (p)->v_viewangle.y) + 180.0f) - 180.0f);
	// if(off > min(180, cone * 0.5))
	t0 = off > qbi::min_ (180.0f, cone * 0.5f);
	if (QI (t0))
	{
		// dprint(sprintf("parry: flat fists: the blow from %g degrees off the view (the cone %g): not in front\n", rint(off), cone));
		F (OFS_RETURN) = qbi::rint (off);
		bi::dprint (bi::sprintf (qstr::parry_flat_fists_the_blow_from, F (OFS_RETURN), cone));
		// return FALSE;
		return 0.0f;
	}
	// dprint(sprintf("parry: flat fists: crossed arms, the blow from %g degrees off the view\n", rint(off)));
	bi::dprint (bi::sprintf (qstr::parry_flat_fists_crossed_arms_the, qbi::rint (off)));
	// return TRUE;
	return G->TRUE_;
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
	    armsCrossed, armsCut, ternary_77530, armsPush, ternary_77532, forced, ternary_77534, ternary_77535, ternary_77536,
	    ternary_77537, ternary_77538, quiet, cooldown, sameAttack, ternary_77543, pushE, ternary_77546, liftE,
	    ternary_77548, pushK, pushP, ternary_77551, ternary_77553, cut, ternary_77558, ternary_77559, armsIn, parrySound,
	    twoHanded, other, pushT, knocked, ternary_77574, ternary_77575, t0, t8, t9, t12, t14, t15, t19, t20, t25, t29;
	int ternary_77542, ternary_77552, oldSelf, ternary_77570, ternary_77571, ternary_77573;
	glm::vec3 to, oldForward, oldRight, oldUp, ternary_77554, at, v6, v12, v13, v15;
	// vr_parried = 0;
	G->vr_parried = 0.0f;
	// if(inflictor == attacker && (attacker.flags & FL_MONSTER) && attacker.vr_parry_stagger_until > time)
	t0 = inflictor == attacker;
	if (QI (t0))
	{
		t1 = (float)((int)E (attacker)->flags & (int)G->FL_MONSTER_);
	}
	if ((t0 && t1) && E (attacker)->vr_parry_stagger_until > G->time)
	{
		// dprint(sprintf("parry interrupt: %s remaining melee hit cancelled\n", attacker.classname));
		bi::dprint (bi::sprintf (qstr::parry_interrupt_s_remaining_melee_hit, E (attacker)->classname.bits ()));
		// return 0;
		return 0.0f;
	}
	// float pvp = vr_parry_pvp && (attacker.flags & FL_CLIENT) && attacker != targ;
	t0 = G->vr_parry_pvp != 0.0f;
	if (QI (t0))
	{
		t0 = (float)((int)E (attacker)->flags & (int)G->FL_CLIENT_);
	}
	t1 = attacker != targ;
	pvp = (G->vr_parry_pvp && t0) && t1;
	// vr_drp_pvp = 0;
	G->vr_drp_pvp = 0.0f;
	// float pvpLine = FALSE;
	pvpLine = 0.0f;
	// if(pvp && inflictor == attacker)
	if (pvp && (inflictor == attacker))
	{
		// pvpLine = VR_DRP_PvpApplies(attacker, vr_melee_blowhand);
		pvpLine = qc::VR_DRP_PvpApplies (attacker, G->vr_melee_blowhand);
	}
	// if(inflictor != attacker || (!pvp && (!(attacker.flags & FL_MONSTER) || !VR_Parry_MeleeMonster(attacker))) ||
	t0 = inflictor != attacker;
	if (!QI (t0))
	{
		t1 = !pvp;
		if (QI (t1))
		{
			t2 = !(float)((int)E (attacker)->flags & (int)G->FL_MONSTER_);
			if (!QI (t2))
			{
				t3 = !qc::VR_Parry_MeleeMonster (attacker);
			}
			t2 = t2 || t3;
		}
		t1 = t1 && t2;
	}
	t0 = t0 || t1;
	// damage <= 0 || !cvar_hget(cvarh_vr_parry) || targ.classname != "player" || !VR_HandLinesKept(targ)) // (a bot's guard too)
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
		// return damage;
		return damage;
	}
	// vector to = attacker.origin - targ.origin;
	to = E (attacker)->origin - E (targ)->origin;
	// to_z = 0;
	to.z = 0.0f;
	// if(vlen(to) > VR_Parry_Range(attacker, VR_IsShambler(attacker) ? 110 : 150))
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
		// return damage;
		return damage;
	}
	// to = normalize(to);
	to = qbi::normalize (to);
	// vector oldForward = v_forward;
	oldForward = G->v_forward;
	// vector oldRight = v_right;
	oldRight = G->v_right;
	// vector oldUp = v_up;
	oldUp = G->v_up;
	// float hand = -1;
	hand = -1.0f;
	// float pdHand = -1; // a blow that landed on your weapon (VR_PD_Blow): its hand, its gap
	pdHand = -1.0f;
	// float pdGap = 999;
	pdGap = 999.0f;
	// float drp = pvpLine || (!pvp && (vr_drp_release || vr_drp_forced || VR_DRP_Applies(attacker))); // (a player's fist: the guard's)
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
	// float baked = drp && !attacker.vr_ag && !pvpLine;
	t0 = drp != 0.0f;
	if (QI (t0))
	{
		t0 = !E (attacker)->vr_ag;
	}
	baked = (drp && t0) && (!pvpLine);
	// vr_drp_cut = 0;
	G->vr_drp_cut = 0.0f;
	// float flatGuard = FALSE;
	flatGuard = 0.0f;
	// float flatFists = FALSE; // (the crossed-arms guard of flat play's empty hands: VR_Parry_FlatFists)
	flatFists = 0.0f;
	// if(drp && VR_DRP_Done(attacker) && !vr_drp_forced)
	if (drp != 0.0f)
	{
		F (OFS_RETURN) = qc::VR_DRP_Done (attacker);
	}
	if ((drp && F (OFS_RETURN)) && (!G->vr_drp_forced))
	{
		// if(!baked)
		if (!QI (baked))
		{
			// dprint(sprintf("dirparry: %s's swing already stopped: nothing lands\n", attacker.classname));
			bi::dprint (bi::sprintf (qstr::dirparry_s_s_swing_already_stopped, E (attacker)->classname.bits ()));
			// return 0;
			return 0.0f;
		}
		// hand = attacker.vr_drp_by;
		hand = E (attacker)->vr_drp_by;
		// vr_parry_at = VRGetEntHandPos(targ, hand);
		G->vr_parry_at = (E (targ)->handpos * float (hand != G->cVR_OffHand)) +
		                 (E (targ)->offhandpos * float (hand == G->cVR_OffHand));
		// else if(!vr_parry_test_force && VR_Parry_FlatGuard(targ, to) >= 0)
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
			// flatGuard = TRUE;
			flatGuard = G->TRUE_;
			// hand = VR_FlatGuardHand(targ);
			hand = qc::VR_FlatGuardHand (targ);
			// else if(!vr_parry_test_force && VR_Parry_FlatFists(targ, to))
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
				// flatFists = TRUE; // (no hand: the crossed arms, below)
				flatFists = G->TRUE_;
				// else if(drp)
			}
			else
			{
				if (drp != 0.0f)
				{
					// hand = VR_DRP_Blow(targ, attacker, damage);
					hand = qc::VR_DRP_Blow (targ, attacker, damage);
					// pdHand = hand < 0 ? vr_drp_hand : -1; // (landed: its reading's weapon met, not across: vr_playerdisarm.qc)
					if (hand < 0.0f)
					{
						ternary_77525 = G->vr_drp_hand;
					}
					else
					{
						ternary_77525 = -1.0f;
					}
					pdHand = ternary_77525;
					// pdGap = vr_drp_gap;
					pdGap = G->vr_drp_gap;
					// if(vr_drp_deferred)
					if (!(G->vr_drp_deferred != 0.0f))
						goto s93663;
					// v_forward = oldForward;
					G->v_forward = oldForward;
					// v_right = oldRight;
					G->v_right = oldRight;
					// v_up = oldUp;
					G->v_up = oldUp;
					// return 0; // (held back: its blade followed on, VR_DRP_Frame, VR_DRP_HeldThink)
					return 0.0f;
				}
				// vr_parry_from = attacker.origin;
				G->vr_parry_from = E (attacker)->origin;
				// float lc = lagcompbegin(attacker);
				lc = bi::lagcompbegin (attacker);
				// hand = VR_Parry_HandFor(targ, to);
				hand = qc::VR_Parry_HandFor (targ, to);
				// if(lc)
				if (lc != 0.0f)
				{
					// lagcompend();
					bi::lagcompend ();
				}
				// if(hand < 0 && !flatFists)
			}
		}
	}
s93663:
	t2 = !flatFists;
	if ((hand < 0.0f) && t2)
	{
		// float fromYaw = anglemod(vectoyaw(to) - targ.v_viewangle_y + 180) - 180;
		bi::vectoyaw (to);
		fromYaw = bi::anglemod ((F (OFS_RETURN) - E (targ)->v_viewangle.y) + 180.0f) - 180.0f;
		// dprint("parry: none: "); dprint(attacker.classname); dprint(" at "); dprint(ftos(rint(fromYaw)));
		bi::dprint (qstr::parry_none);
		bi::dprint (E (attacker)->classname);
		bi::dprint (qstr::at);
		bi::dprint (bi::ftos (qbi::rint (fromYaw)));
		// dprint(" degrees, "); dprint(ftos(rint(vlen(attacker.origin - targ.origin)))); dprint(" units\n");
		bi::dprint (qstr::degrees);
		bi::dprint (bi::ftos (qbi::rint (qbi::vlen (E (attacker)->origin - E (targ)->origin))));
		bi::dprint (qstr::units_nl);
	}
	// vr_parry_from = '0 0 0';
	G->vr_parry_from = glm::vec3 (0.0f, 0.0f, 0.0f);
	// float armsCrossed = FALSE;
	armsCrossed = 0.0f;
	// if(hand < 0)
	if (hand < 0.0f)
	{
		// armsCrossed = (flatFists || VR_Parry_ArmsCrossed(targ, to));
		if (!(flatFists != 0.0f))
		{
			F (OFS_RETURN) = qc::VR_PoseParries (targ) ? qc::VR_Parry_ArmsCrossed (targ, to) : 0.0f;
		}
		armsCrossed = flatFists || F (OFS_RETURN);
	}
	// float armsCut = flatFists ? cvar_hget(cvarh_vr_flat_fist_guard_reduction) : cvar_hget(cvarh_vr_parry_unarmed_reduction);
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
	// float armsPush = flatFists ? max(0, cvar_hget(cvarh_vr_flat_fist_guard_push)) : 1;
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
	// if(vr_parry_test_force)
	if (G->vr_parry_test_force != 0.0f)
	{
		// float forced = vr_parry_test_force - 10 * floor(vr_parry_test_force / 10);
		t1 = 10.0f * qbi::floor (G->vr_parry_test_force / 10.0f);
		forced = G->vr_parry_test_force - t1;
		// armsCrossed = forced == 1;
		armsCrossed = forced == 1.0f;
		// hand = forced == 1 ? -1 : cVR_MainHand;
		if (forced == 1.0f)
		{
			ternary_77534 = -1.0f;
		}
		else
		{
			ternary_77534 = G->TRUE_;
		}
		hand = ternary_77534;
		// vr_parry_at = VRGetEntHandPos(targ, cVR_MainHand);
		G->vr_parry_at = (E (targ)->handpos * 1.0f) + (E (targ)->offhandpos * 0.0f);
	}
	// vr_parry_strength = 0;
	G->vr_parry_strength = 0.0f;
	// vr_parry_welltimed = FALSE;
	G->vr_parry_welltimed = G->cVR_OffHand;
	// if(hand >= 0 || armsCrossed)
	if ((hand >= 0.0f) || armsCrossed)
	{
		// vr_parry_dir_timed = (drp && !flatGuard && hand >= 0 && !armsCrossed) ? (baked ? attacker.vr_drp_timed : vr_drp_ag_timed) : -1;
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
		// vr_parry_strength = VR_Parry_Strength(targ, hand, armsCrossed);
		G->vr_parry_strength = qc::VR_Parry_Strength (targ, hand, armsCrossed);
		// vr_parry_timing_cut = (vr_parry_dir_timed >= 0 && !vr_parry_test_force) ?
		t2 = !G->vr_parry_test_force;
		if ((G->vr_parry_dir_timed >= 0.0f) && t2)
		{
			// 1 - (baked ? attacker.vr_drp_timing : vr_drp_ag_timing) : 0;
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
	// float quiet = FALSE;
	quiet = 0.0f;
	// if((hand >= 0) || armsCrossed)
	if ((hand >= 0.0f) || armsCrossed)
	{
		// float cooldown = max(0, cvar_hget(cvarh_vr_parry_cooldown));
		cooldown = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_parry_cooldown));
		// float sameAttack = (cooldown > 0 && cvar_hget(cvarh_vr_parry_cooldown_attack) && attacker.vr_melee_begun > 0 &&
		t1 = cooldown > 0.0f && qbi::cvar_hget (G->cvarh_vr_parry_cooldown_attack);
		if (QI (t1))
		{
			t2 = E (attacker)->vr_melee_begun > 0.0f;
		}
		t1 = t1 && t2;
		if (QI (t1))
		{
			// time - attacker.vr_melee_begun < 2 && attacker.vr_parry_last >= attacker.vr_melee_begun);
			t2 = (G->time - E (attacker)->vr_melee_begun) < 2.0f;
		}
		t1 = t1 && t2;
		if (QI (t1))
		{
			t2 = E (attacker)->vr_parry_last >= E (attacker)->vr_melee_begun;
		}
		sameAttack = t1 && t2;
		// quiet = ((cooldown > 0 && attacker.vr_parry_last > 0 && time - attacker.vr_parry_last < cooldown) || sameAttack);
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
		// if(quiet)
		if (quiet != 0.0f)
		{
			// "counter)\n", attacker.classname, time - attacker.vr_parry_last, sameAttack ? ", same attack" : ""));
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
		// attacker.vr_parry_last = time;
		attacker.set (&qfields::vr_parry_last, G->time);
	}
	// if(quiet)
	if (quiet != 0.0f)
	{
		// vr_parried = armsCrossed ? 2 : 1;
		if (armsCrossed != 0.0f)
		{
			ternary_77543 = 2.0f;
		}
		else
		{
			ternary_77543 = 1.0f;
		}
		G->vr_parried = ternary_77543;
		// entity oldSelfQ = self;
		// self = targ;
		{
			const SelfScope selfScope (targ);
			// if(armsCrossed)
			if (armsCrossed != 0.0f)
			{
				// haptic(cVR_MainHand, 0.0, 0.3, 60, 1.0);
				bi::haptic (G->TRUE_, 0.0f, 0.300000012f, 60.0f, 1.0f);
				// haptic(cVR_OffHand, 0.0, 0.3, 60, 1.0);
				bi::haptic (G->cVR_OffHand, 0.0f, 0.300000012f, 60.0f, 1.0f);
				// handimpact(cVR_MainHand, 4, to * -1);
				bi::handimpact (G->TRUE_, 4.0f, to * -1.0f);
				// handimpact(cVR_OffHand, 4, to * -1);
				bi::handimpact (G->cVR_OffHand, 4.0f, to * -1.0f);
				// else
				// haptic(hand, 0.0, 0.3, 90, 1.0);
			}
			else
			{
				bi::haptic (hand, 0.0f, 0.300000012f, 90.0f, 1.0f);
				// handimpact(hand, 5, to * -1);
				bi::handimpact (hand, 5.0f, to * -1.0f);
				// if(VRGet2HAiming(self))
				if (!((!(float)((int)E (G->self)->vrbits0 & (int)G->FL_MONSTER_)) != 0.0f))
				{
					// haptic(VRGetOtherHand(hand), 0.0, 0.25, 90, 0.8);
					bi::haptic ((G->cVR_OffHand * (hand != G->cVR_OffHand)) + float (hand == G->cVR_OffHand),
					            0.0f,
					            0.25f,
					            90.0f,
					            0.800000012f);
					// handimpact(VRGetOtherHand(hand), 3, to * -1);
					bi::handimpact ((G->cVR_OffHand * (hand != G->cVR_OffHand)) + (hand == G->cVR_OffHand), 3.0f, to * -1.0f);
				}
				// self = oldSelfQ;
			}
		}
		// float pushE = armsCrossed ? 260 : 320;
		if (armsCrossed != 0.0f)
		{
			ternary_77546 = 260.0f;
		}
		else
		{
			ternary_77546 = 320.0f;
		}
		pushE = ternary_77546;
		// float liftE = armsCrossed ? 90 : 120;
		if (armsCrossed != 0.0f)
		{
			ternary_77548 = 90.0f;
		}
		else
		{
			ternary_77548 = 120.0f;
		}
		liftE = ternary_77548;
		// float pushK = cvar_hget(cvarh_vr_parry_push_enemy) * VR_Parry_TimingShare();
		t8 = qbi::cvar_hget (G->cvarh_vr_parry_push_enemy);
		pushK = t8 * qc::VR_Parry_TimingShare ();
		// VR_Push(attacker, to, pushE * pushK, liftE * pushK);
		qc::VR_Push (attacker, to, pushE * pushK, liftE * pushK);
		// if(!attacker.vr_eshove_striking) // (a shove pushes you its own way: VR_EnemyShove_Hit)
		if (!QI (E (attacker)->vr_eshove_striking))
		{
			// float pushP = armsCrossed ? 200 * armsPush : 180;
			if (armsCrossed != 0.0f)
			{
				ternary_77551 = 200.0f * armsPush;
			}
			else
			{
				ternary_77551 = 180.0f;
			}
			pushP = ternary_77551;
			// VR_Push(targ, to * -1, pushP * cvar_hget(cvarh_vr_parry_push_player), 40 * cvar_hget(cvarh_vr_parry_push_player));
			v6 = to * -1.0f;
			t8 = pushP * qbi::cvar_hget (G->cvarh_vr_parry_push_player);
			t9 = 40.0f * qbi::cvar_hget (G->cvarh_vr_parry_push_player);
			qc::VR_Push (targ, v6, t8, t9);
		}
		// VR_Motion_Event("parry", armsCrossed ? "arms" : VR_Motion_HandSub(hand), armsCrossed ? -1 : hand, damage,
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
		// VR_Parry_Interrupt(attacker, targ);
		qc::VR_Parry_Interrupt (attacker, targ);
		// v_forward = oldForward;
		G->v_forward = oldForward;
		// v_right = oldRight;
		G->v_right = oldRight;
		// v_up = oldUp;
		G->v_up = oldUp;
		// float cut = armsCrossed ? armsCut : cvar_hget(cvarh_vr_parry_reduction);
		if (armsCrossed != 0.0f)
		{
			ternary_77558 = armsCut;
		}
		else
		{
			ternary_77558 = qbi::cvar_hget (G->cvarh_vr_parry_reduction);
		}
		cut = ternary_77558;
		// if(drp && hand >= 0)
		if (drp && (hand >= 0.0f))
		{
			// if(!baked && !flatGuard)
			if ((!baked) && (!flatGuard))
			{
				// VR_DRP_Effects(targ, attacker, hand); // (its own meeting: sparks there, the clang)
				qc::VR_DRP_Effects (targ, attacker, hand);
			}
			// cut = 1 - cvar_hget(baked ? cvarh_vr_dirparry_through_monster : cvarh_vr_dirparry_through_armed);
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
		// vr_parry_timing_cut = 0;
		G->vr_parry_timing_cut = 0.0f;
		// return damage * (1 - min(1, max(0, cut)));
		t8 = 1.0f - qbi::min_ (1.0f, qbi::max_ (0.0f, cut));
		return damage * t8;
	}
	// if(armsCrossed)
	if (armsCrossed != 0.0f)
	{
		// entity oldSelfX = self;
		// self = targ;
		{
			const SelfScope selfScope2 (targ);
			// VR_SoundVaried(self, CHAN_AUTO, "fisthit.wav", 1, ATTN_NORM);
			qc::VR_SoundVaried (G->self, G->cVR_OffHand, qstr::fisthit_wav, 1.0f, G->TRUE_);
			// sound(self, CHAN_AUTO, "demon/dland2.wav", 0.5, ATTN_NORM);
			qc::sound (G->self, G->cVR_OffHand, qstr::demon_dland2_wav, 0.5f, G->TRUE_);
			// haptic(cVR_MainHand, 0.0, 0.3, 60, 1.0);
			bi::haptic (G->TRUE_, 0.0f, 0.300000012f, 60.0f, 1.0f);
			// haptic(cVR_OffHand, 0.0, 0.3, 60, 1.0);
			bi::haptic (G->cVR_OffHand, 0.0f, 0.300000012f, 60.0f, 1.0f);
			// handimpact(cVR_MainHand, 4, to * -1);
			bi::handimpact (G->TRUE_, 4.0f, to * -1.0f);
			// handimpact(cVR_OffHand, 4, to * -1);
			bi::handimpact (G->cVR_OffHand, 4.0f, to * -1.0f);
			// particle2(VRGetHandPos(cVR_MainHand) + to * 4, (to * -1 + '0 0 0.5') * 60, QVR_PARTICLE_PRESET_BULLETPUFF, 12);
			v13 = (E (G->self)->handpos * 1.0f) + (E (G->self)->offhandpos * 0.0f);
			v12 = v13 + (to * 4.0f);
			bi::particle2 (v12, ((to * -1.0f) + glm::vec3 (0.0f, 0.0f, 0.5f)) * 60.0f, G->cVR_OffHand, 12.0f);
			// self = oldSelfX;
		}
		// VR_Push(attacker, to, 260 * cvar_hget(cvarh_vr_parry_push_enemy), 90 * cvar_hget(cvarh_vr_parry_push_enemy));
		t8 = 260.0f * qbi::cvar_hget (G->cvarh_vr_parry_push_enemy);
		t9 = 90.0f * qbi::cvar_hget (G->cvarh_vr_parry_push_enemy);
		qc::VR_Push (attacker, to, t8, t9);
		// if(!attacker.vr_eshove_striking) // (a shove pushes you its own way: VR_EnemyShove_Hit)
		if (!QI (E (attacker)->vr_eshove_striking))
		{
			// VR_Push(targ, to * -1, 200 * armsPush * cvar_hget(cvarh_vr_parry_push_player),
			v12 = to * -1.0f;
			t8 = 200.0f * armsPush;
			t8 = t8 * qbi::cvar_hget (G->cvarh_vr_parry_push_player);
			// 40 * armsPush * cvar_hget(cvarh_vr_parry_push_player));
			t9 = 40.0f * armsPush;
			t9 = t9 * qbi::cvar_hget (G->cvarh_vr_parry_push_player);
			qc::VR_Push (targ, v12, t8, t9);
		}
		// dprint("parry: "); dprint(attacker.classname); dprint(" with crossed arms\n");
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
		// vr_parried = 2;
		G->vr_parried = 2.0f;
		// VR_Highlight_Parry(targ, attacker, -1);
		qc::VR_Highlight_Parry (targ, attacker, -1.0f);
		// VR_Counter_Open(targ, -1);
		qc::VR_Counter_Open (targ, -1.0f);
		// float armsIn = damage;
		armsIn = damage;
		// damage = damage * (1 - min(1, max(0, armsCut)));
		t8 = 1.0f - qbi::min_ (1.0f, qbi::max_ (0.0f, armsCut));
		damage = damage * t8;
		// if(flatFists)
		if (flatFists != 0.0f)
		{
			// vr_flatfists_parries = vr_flatfists_parries + 1;
			G->vr_flatfists_parries = G->vr_flatfists_parries + 1.0f;
			// damage)); // (flatfists_test.sh)
			bi::dprint (bi::sprintf (qstr::flatfists_parry_g_s_damage_g,
			                         G->vr_flatfists_parries,
			                         E (attacker)->classname.bits (),
			                         armsIn,
			                         damage));
		}
		// if(hand >= 0)
	}
	if (hand >= 0.0f)
	{
		// entity oldSelf = self;
		oldSelf = G->self.ofs ();
		// self = targ;
		G->self = targ;
		// vector at = vr_parry_at + to * 4;
		at = G->vr_parry_at + (to * 4.0f);
		// float parrySound = cvar_hget(cvarh_vr_bash_sound);
		parrySound = qbi::cvar_hget (G->cvarh_vr_bash_sound);
		// if(parrySound > 0)
		if (parrySound > 0.0f)
		{
			// sound(self, VRGetHandChannel(hand), "vr/parry.wav", min(1, parrySound), ATTN_NORM);
			t12 = (G->FL_CLIENT_ * (hand != G->cVR_OffHand)) + (G->QVR_HS_RIGHT_UPPER_HOLSTER_ * (hand == G->cVR_OffHand));
			F (OFS_RETURN) = qbi::min_ (1.0f, parrySound);
			qc::sound (G->self, t12, qstr::vr_parry_wav, F (OFS_RETURN), G->TRUE_);
			// VR_SoundVaried(self, VRGetHandChannel(hand), "player/axhit2.wav", 0.35 * min(1, parrySound), ATTN_NORM);
			t15 = (G->FL_CLIENT_ * (hand != G->cVR_OffHand)) + (G->QVR_HS_RIGHT_UPPER_HOLSTER_ * (hand == G->cVR_OffHand));
			t14 = 0.349999994f * qbi::min_ (1.0f, parrySound);
			qc::VR_SoundVaried (G->self, t15, qstr::player_axhit2_wav, t14, G->TRUE_);
		}
		// if(drp && !flatGuard)
		if (drp && (!flatGuard))
		{
			// VR_DRP_Effects(targ, attacker, hand); // (the sparks where the two weapons met, the clang)
			qc::VR_DRP_Effects (targ, attacker, hand);
			// else
			// particle2(at, (to * -1 + '0 0 0.5') * 80, QVR_PARTICLE_PRESET_SPARKS, 24);
		}
		else
		{
			bi::particle2 (at, ((to * -1.0f) + glm::vec3 (0.0f, 0.0f, 0.5f)) * 80.0f, G->AID_LAVA_NAILS_, 24.0f);
			// haptic(hand, 0.0, 0.3, 90, 1.0);
		}
		bi::haptic (hand, 0.0f, 0.300000012f, 90.0f, 1.0f);
		// handimpact(hand, 5, to * -1);
		bi::handimpact (hand, 5.0f, to * -1.0f);
		// float twoHanded = VRGet2HAiming(self);
		twoHanded = !(!(float)((int)E (G->self)->vrbits0 & (int)G->FL_MONSTER_));
		// if(twoHanded)
		if (twoHanded != 0.0f)
		{
			// float other = VRGetOtherHand(hand);
			other = (G->cVR_OffHand * (hand != G->cVR_OffHand)) + (hand == G->cVR_OffHand);
			// haptic(other, 0.0, 0.25, 90, 0.8);
			bi::haptic (other, 0.0f, 0.25f, 90.0f, 0.800000012f);
			// handimpact(other, 3, to * -1);
			bi::handimpact (other, 3.0f, to * -1.0f);
		}
		// self = oldSelf;
		G->self = Ent (oldSelf);
		// float pushT = cvar_hget(cvarh_vr_parry_push_enemy) * VR_Parry_TimingShare();
		t19 = qbi::cvar_hget (G->cvarh_vr_parry_push_enemy);
		pushT = t19 * qc::VR_Parry_TimingShare ();
		// VR_Push(attacker, to, 320 * pushT, 120 * pushT);
		qc::VR_Push (attacker, to, 320.0f * pushT, 120.0f * pushT);
		// if(!attacker.vr_eshove_striking) // (a shove pushes you its own way: VR_EnemyShove_Hit)
		if (!QI (E (attacker)->vr_eshove_striking))
		{
			// VR_Push(targ, to * -1, 180 * cvar_hget(cvarh_vr_parry_push_player), 40 * cvar_hget(cvarh_vr_parry_push_player));
			v15 = to * -1.0f;
			t19 = 180.0f * qbi::cvar_hget (G->cvarh_vr_parry_push_player);
			t20 = 40.0f * qbi::cvar_hget (G->cvarh_vr_parry_push_player);
			qc::VR_Push (targ, v15, t19, t20);
		}
		// dprint("parry: "); dprint(attacker.classname); dprint(" with hand "); dprint(ftos(hand));
		bi::dprint (qstr::parry_2);
		bi::dprint (E (attacker)->classname);
		bi::dprint (qstr::with_hand);
		bi::dprint (bi::ftos (hand));
		// dprint(twoHanded ? " (two hands)\n" : "\n");
		if (twoHanded != 0.0f)
		{
			ternary_77570 = qstr::two_hands_nl.id ();
		}
		else
		{
			ternary_77570 = qstr::nl.id ();
		}
		bi::dprint (Str (ternary_77570));
		// VR_Motion_Event("parry", VR_Motion_HandSub(hand), hand, damage, vr_parry_at, attacker, twoHanded ? "two hands" : "");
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
		// vr_parried = 1;
		G->vr_parried = 1.0f;
		// if(flatGuard)
		if (flatGuard != 0.0f)
		{
			// vr_flatguard_parries = vr_flatguard_parries + 1;
			G->vr_flatguard_parries = G->vr_flatguard_parries + 1.0f;
			// dprint(sprintf("flatguard: parry %g (%s)\n", vr_flatguard_parries, attacker.classname)); // (flatparry_test.sh)
			bi::dprint (
			    bi::sprintf (qstr::flatguard_parry_g_s_nl, G->vr_flatguard_parries, E (attacker)->classname.bits ()));
		}
		// VR_AG_Parried(attacker, targ); // VR: an armed grunt's weapon may be knocked out of its hand (vr_armedgrunt_play.qc)
		qc::VR_AG_Parried (attacker, targ);
		// float knocked = FALSE;
		knocked = 0.0f;
		// if(cvar_hget(cvarh_vr_parry_stamina))
		t19 = qbi::cvar_hget (G->cvarh_vr_parry_stamina) != 0.0f;
		if (QI (t19))
		{
			// knocked = VR_Stamina_Parry(targ, hand, twoHanded);
			knocked = qc::VR_Stamina_Parry (targ, hand, twoHanded);
			// else if(!twoHanded)
		}
		else if (!QI (twoHanded))
		{
			// knocked = random() < cvar_hget(cvarh_vr_parry_drop_chance);
			F (OFS_RETURN) = qbi::random ();
			t19 = F (OFS_RETURN);
			knocked = t19 < qbi::cvar_hget (G->cvarh_vr_parry_drop_chance);
		}
		// if(knocked)
		if (knocked != 0.0f)
		{
			// self = targ;
			G->self = targ;
			// DropWeaponInHand(self, hand, VRGetEntWeapon(self, hand), VRGetEntWeaponFlags(self, hand));
			t25 = (E (G->self)->weapon * (hand != G->cVR_OffHand)) + (E (G->self)->weapon2 * (hand == G->cVR_OffHand));
			qc::DropWeaponInHand (game::self (),
			                      G->self,
			                      hand,
			                      t25,
			                      (E (G->self)->weaponflags * (hand != G->cVR_OffHand)) +
			                          (E (G->self)->weaponflags2 * (hand == G->cVR_OffHand)));
			// sprint(self, cvar_hget(cvarh_vr_parry_stamina) ? "Exhausted: the blow knocks the weapon out of your hand!\n" :
			t25 = qbi::cvar_hget (G->cvarh_vr_parry_stamina) != 0.0f;
			if (QI (t25))
			{
				ternary_77573 = qstr::exhausted_the_blow_knocks_the_weapon.id ();
				// "The blow knocks the weapon out of your hand!\n");
			}
			else
			{
				ternary_77573 = qstr::the_blow_knocks_the_weapon_out.id ();
			}
			qc::sprint (G->self, Str (ternary_77573));
			// self = oldSelf;
			G->self = Ent (oldSelf);
		}
		// VR_Highlight_Parry(targ, attacker, hand);
		qc::VR_Highlight_Parry (targ, attacker, hand);
		// VR_Counter_Open(targ, hand);
		qc::VR_Counter_Open (targ, hand);
		// damage = damage * (1 - min(1, max(0, !drp ? cvar_hget(cvarh_vr_parry_reduction) :
		if (!QI (drp))
		{
			t25 = qbi::cvar_hget (G->cvarh_vr_parry_reduction);
			ternary_77574 = t25;
			// 1 - cvar_hget(baked ? cvarh_vr_dirparry_through_monster : cvarh_vr_dirparry_through_armed))));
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
		// else if(drp && !armsCrossed && vr_drp_cut > 0)
	}
	else if ((drp && (!armsCrossed)) && (G->vr_drp_cut > 0.0f))
	{
		// damage = damage * (1 - min(1, vr_drp_cut)); // (a partial directional parry: vr_dirparry_partial)
		t25 = 1.0f - qbi::min_ (1.0f, G->vr_drp_cut);
		damage = damage * t25;
	}
	// if(hand < 0 && !armsCrossed)
	if ((hand < 0.0f) && (!armsCrossed))
	{
		// VR_PD_Blow(targ, attacker, pdHand, damage, pdGap, drp);
		// (sysdmg, A Armed 11: the blow's kind decides the grip's loosening, not who struck)
		qc::VR_PD_Blow (targ, attacker, pdHand, damage, pdGap, drp, VR_Hit_BodyBlow (targ, inflictor, attacker) ? 1.0f : 0.0f);
	}
	// if(vr_parried)
	if (G->vr_parried != 0.0f)
	{
		// VR_Parry_Interrupt(attacker, targ);
		qc::VR_Parry_Interrupt (attacker, targ);
		// if(drp && !baked && hand >= 0 && attacker.vr_parry_stagger_until <= time && attacker.health > 0)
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
			// vr_parry_noragdoll = TRUE;
			G->vr_parry_noragdoll = G->TRUE_;
			// VR_Parry_InterruptFor(attacker, targ, min(3, max(0.05, cvar_hget(cvarh_vr_dirparry_opening) * VR_Parry_TimingShare())));
			t25 = qbi::cvar_hget (G->cvarh_vr_dirparry_opening);
			t25 = t25 * qc::VR_Parry_TimingShare ();
			F (OFS_RETURN) = qbi::max_ (0.0500000007f, t25);
			F (OFS_RETURN) = qbi::min_ (3.0f, F (OFS_RETURN));
			qc::VR_Parry_InterruptFor (attacker, targ, F (OFS_RETURN));
			// vr_parry_noragdoll = FALSE;
			G->vr_parry_noragdoll = G->cVR_OffHand;
		}
		// vr_parry_timing_cut = 0;
	}
	G->vr_parry_timing_cut = 0.0f;
	// v_forward = oldForward;
	G->v_forward = oldForward;
	// v_right = oldRight;
	G->v_right = oldRight;
	// v_up = oldUp;
	G->v_up = oldUp;
	// return damage;
	return damage;
}

// combat.qc:3387
float T_Damage (Ent targ, Ent inflictor, Ent attacker, float damage)
{
	QVR_TRACY_SCOPE (tracyZone, "game: T_Damage");
	QCPP_VM ();
	const FnFrame frame (fnum::T_Damage);
	float parried, agp, agpPain, corpse, qpop, r, ternary, stuckShot, ternary_77517, hitPush, killPush, t0, t1;
	glm::vec3 from, ternary_77513, v0;
	// if(vr_dmg_dealonly)
	if (G->vr_dmg_dealonly != 0.0f)
	{
		// vr_dmg_dealonly = FALSE;
		G->vr_dmg_dealonly = G->cVR_OffHand;
		// return T_DamageImpl(targ, inflictor, attacker, damage, 1);
		return qc::T_DamageImpl (targ, inflictor, attacker, damage, 1.0f);
	}
	// float parried = VR_Parry(targ, inflictor, attacker, damage);
	parried = qc::VR_Parry (targ, inflictor, attacker, damage);
	// if(vr_parried)
	if (G->vr_parried != 0.0f)
	{
		// vr_parry_count = vr_parry_count + 1; // (the tests: vr_meleerules_test.qc)
		G->vr_parry_count = G->vr_parry_count + 1.0f;
		// vr_parry_count_by = attacker;
		G->vr_parry_count_by = attacker;
	}
	// float agp = FALSE;
	agp = 0.0f;
	// float agpPain = 0;
	agpPain = 0.0f;
	// if(targ.vr_ag && !(attacker.flags & FL_CLIENT))
	t0 = E (targ)->vr_ag;
	t1 = t0 != 0.0f;
	if (QI (t1))
	{
		t1 = !(float)((int)E (attacker)->flags & (int)G->FL_CLIENT_);
	}
	if (t0 && t1)
	{
		// parried = VR_AGPar_Blow(targ, inflictor, attacker, parried);
		parried = qc::VR_AGPar_Blow (targ, inflictor, attacker, parried);
		// agp = vr_agpar_now;
		agp = G->vr_agpar_now;
	}
	// float corpse = targ.vr_corpse == 2 || targ.vr_corpse_dying;
	corpse = (E (targ)->vr_corpse == 2.0f) || E (targ)->vr_corpse_dying;
	// float qpop = VR_Decap_QuadArm(targ, inflictor, attacker, parried); // VR: with Quad, any headshot kill pops (vr_decap.qc)
	qpop = qc::VR_Decap_QuadArm (targ, inflictor, attacker, parried);
	// if(agp)
	if (agp != 0.0f)
	{
		// agpPain = targ.pain_finished;
		agpPain = E (targ)->pain_finished;
		// targ.pain_finished = time + 0.1;
		targ.set (&qfields::pain_finished, G->time + 0.100000001f);
	}
	// float r = T_DamageImpl(targ, inflictor, attacker, parried, 0);
	r = qc::T_DamageImpl (targ, inflictor, attacker, parried, 0.0f);
	// if(agp)
	if (agp != 0.0f)
	{
		// targ.pain_finished = agpPain;
		targ.set (&qfields::pain_finished, agpPain);
		// vr_agpar_now = FALSE;
		G->vr_agpar_now = G->cVR_OffHand;
	}
	// if(qpop)
	if (qpop != 0.0f)
	{
		// VR_Decap_After(targ);
		qc::VR_Decap_After (targ);
	}
	// if(cvar_hget(cvarh_vr_debug_shots) && (attacker.flags & FL_CLIENT) && targ != attacker)
	t0 = qbi::cvar_hget (G->cvarh_vr_debug_shots);
	t1 = t0 != 0.0f;
	if (QI (t1))
	{
		t1 = (float)((int)E (attacker)->flags & (int)G->FL_CLIENT_);
	}
	t0 = t0 && t1;
	t1 = targ != attacker;
	if (t0 && t1)
	{
		// hit_time == time ? hit_zone : -1, hit_at, targ.health));
		if (G->hit_time == G->time)
		{
			ternary = G->hit_zone;
		}
		else
		{
			ternary = -1.0f;
		}
		bi::dprint (bi::sprintf (qstr::damage_s_g_by_s_part,
		                         E (targ)->classname.bits (),
		                         parried,
		                         E (inflictor)->classname.bits (),
		                         ternary,
		                         G->hit_at,
		                         E (targ)->health));
	}
	// if(r && !corpse && (targ.flags & FL_MONSTER) && (attacker.flags & FL_CLIENT))
	t0 = r && (!corpse);
	if (QI (t0))
	{
		t1 = (float)((int)E (targ)->flags & (int)G->FL_MONSTER_);
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		t1 = (float)((int)E (attacker)->flags & (int)G->FL_CLIENT_);
	}
	if (t0 && t1)
	{
		// vector from = inflictor == attacker ? attacker.origin : (inflictor.absmin + inflictor.absmax) * 0.5;
		if (inflictor == attacker)
		{
			ternary_77513 = E (attacker)->origin;
		}
		else
		{
			ternary_77513 = (E (inflictor)->absmin + E (inflictor)->absmax) * 0.5f;
		}
		from = ternary_77513;
		// float stuckShot = (vr_fire_prop != world && vr_fire_prop.vr_stick_ent == targ) ? max(0, cvar_hget(cvarh_vr_embed_fire_push)) : 1;
		t0 = G->vr_fire_prop != G->world;
		if (QI (t0))
		{
			t1 = E (G->vr_fire_prop)->vr_stick_ent == targ;
		}
		if (t0 && t1)
		{
			t0 = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_embed_fire_push));
			ternary_77517 = t0;
		}
		else
		{
			ternary_77517 = 1.0f;
		}
		stuckShot = ternary_77517;
		// float hitPush = cvar_hget(cvarh_vr_hit_push) * stuckShot;
		hitPush = qbi::cvar_hget (G->cvarh_vr_hit_push) * stuckShot;
		// if(targ.health <= 0)
		if (E (targ)->health <= 0.0f)
		{
			// float killPush = cvar_hget(cvarh_vr_kill_push) * VR_KillPush_Mult(inflictor) * stuckShot;
			t0 = qbi::cvar_hget (G->cvarh_vr_kill_push);
			t0 = t0 * qc::VR_KillPush_Mult (inflictor);
			killPush = t0 * stuckShot;
			// if(cvar_hget(cvarh_vr_debug_shots))
			t0 = qbi::cvar_hget (G->cvarh_vr_debug_shots) != 0.0f;
			if (QI (t0))
			{
				// dprint(sprintf("kill push: %s by %s (%g damage): x%.2f\n", targ.classname, inflictor.classname, damage, killPush));
				bi::dprint (bi::sprintf (qstr::kill_push_s_by_s_g,
				                         E (targ)->classname.bits (),
				                         E (inflictor)->classname.bits (),
				                         damage,
				                         killPush));
			}
			// VR_Push(targ, targ.origin - from, min(700, damage * 14) * killPush, min(260, damage * 5) * killPush);
			v0 = E (targ)->origin - from;
			t0 = qbi::min_ (700.0f, damage * 14.0f) * killPush;
			t1 = qbi::min_ (260.0f, damage * 5.0f) * killPush;
			qc::VR_Push (targ, v0, t0, t1);
			// else if(damage >= 15)
		}
		else if (damage >= 15.0f)
		{
			// VR_Push(targ, targ.origin - from, min(350, damage * 6) * hitPush, min(80, damage * 1.5) * hitPush);
			v0 = E (targ)->origin - from;
			t0 = qbi::min_ (350.0f, damage * 6.0f) * hitPush;
			t1 = qbi::min_ (80.0f, damage * 1.5f) * hitPush;
			qc::VR_Push (targ, v0, t0, t1);
		}
		// if(r && parried == damage && inflictor == attacker && (attacker.flags & FL_MONSTER) &&
	}
	t1 = inflictor == attacker;
	t0 = (r && (parried == damage)) && t1;
	if (QI (t0))
	{
		t1 = (float)((int)E (attacker)->flags & (int)G->FL_MONSTER_);
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		// targ.classname == "player" && VR_Parry_MeleeMonster(attacker) && !attacker.vr_eshove_striking &&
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
		// vlen(attacker.origin - targ.origin) < VR_Parry_Range(attacker, 150))
		t1 = qbi::vlen (E (attacker)->origin - E (targ)->origin);
		t1 = t1 < qc::VR_Parry_Range (attacker, 150.0f);
	}
	if (t0 && t1)
	{
		// VR_Push(targ, targ.origin - attacker.origin, damage * 12 * cvar_hget(cvarh_vr_melee_push_player),
		v0 = E (targ)->origin - E (attacker)->origin;
		t0 = damage * 12.0f;
		t0 = t0 * qbi::cvar_hget (G->cvarh_vr_melee_push_player);
		// damage * 3 * cvar_hget(cvarh_vr_melee_push_player));
		t1 = damage * 3.0f;
		t1 = t1 * qbi::cvar_hget (G->cvarh_vr_melee_push_player);
		qc::VR_Push (targ, v0, t0, t1);
	}
	// return r;
	return r;
}

// combat.qc:3473
void VR_QuadSound (Ent xPlayer, Str xWhy)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_QuadSound);
	float t0;
	// if(xPlayer.super_damage_finished <= time || xPlayer.super_sound >= time)
	if (E (xPlayer)->super_damage_finished <= G->time || E (xPlayer)->super_sound >= G->time)
	{
		// return;
		return;
	}
	// xPlayer.super_sound = time + 1;
	xPlayer.set (&qfields::super_sound, G->time + 1.0f);
	// sound(xPlayer, CHAN_BODY, "items/damage3.wav", 1, ATTN_NORM);
	qc::sound (xPlayer, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, qstr::items_damage3_wav, 1.0f, G->TRUE_);
	// if(cvar_hget(cvarh_vr_debug_shots))
	t0 = qbi::cvar_hget (G->cvarh_vr_debug_shots) != 0.0f;
	if (QI (t0))
	{
		// dprint(sprintf("quad sound: %s\n", xWhy));
		bi::dprint (bi::sprintf (qstr::quad_sound_s_nl, xWhy));
	}
	// };
}

// combat.qc:3490
float T_Damage_VRMelee (Ent targ, Ent inflictor, Ent attacker, float damage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::T_Damage_VRMelee);
	float agp, agpPain, prop, mult, pushTwoFist, pushDamage, decap, alive, hotHand, ternary, head, ternary_77520, r,
	    ternary_77522, t0, t1;
	glm::vec3 hotAt, hotDir, v0;
	// if(attacker.vr_ag && (attacker.flags & FL_MONSTER) && (targ.flags & FL_CLIENT))
	t0 = E (attacker)->vr_ag;
	t1 = t0 != 0.0f;
	if (QI (t1))
	{
		t1 = (float)((int)E (attacker)->flags & (int)G->FL_MONSTER_);
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		t1 = (float)((int)E (targ)->flags & (int)G->FL_CLIENT_);
	}
	if (t0 && t1)
	{
		// damage = VR_Parry(targ, inflictor, attacker, damage);
		damage = qc::VR_Parry (targ, inflictor, attacker, damage);
		// if(damage <= 0)
		if (!(damage <= 0.0f))
			goto s94790;
		// return FALSE;
		return 0.0f;
	}
	// else if((attacker.flags & FL_CLIENT) && (targ.flags & FL_CLIENT) && targ != attacker && (coop || deathmatch))
	t0 = (float)((int)E (attacker)->flags & (int)G->FL_CLIENT_);
	t1 = t0 != 0.0f;
	if (QI (t1))
	{
		t1 = (float)((int)E (targ)->flags & (int)G->FL_CLIENT_);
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
		// vr_parry_pvp = TRUE;
		G->vr_parry_pvp = G->TRUE_;
		// damage = VR_Parry(targ, inflictor, attacker, damage);
		damage = qc::VR_Parry (targ, inflictor, attacker, damage);
		// vr_parry_pvp = FALSE;
		G->vr_parry_pvp = G->cVR_OffHand;
		// if(vr_parried)
		if (G->vr_parried != 0.0f)
		{
			// vr_parry_count = vr_parry_count + 1; // (the tests: vr_dmrules_test.qc's parry of a bot's swing)
			G->vr_parry_count = G->vr_parry_count + 1.0f;
			// vr_parry_count_by = attacker;
			G->vr_parry_count_by = attacker;
		}
		// if(damage <= 0)
		if (damage <= 0.0f)
		{
			// return FALSE;
			return 0.0f;
		}
		// float agp = FALSE;
	}
s94790:
	agp = 0.0f;
	// float agpPain = 0;
	agpPain = 0.0f;
	// if(targ.vr_ag && targ != attacker)
	t0 = E (targ)->vr_ag;
	t1 = targ != attacker;
	if (t0 && t1)
	{
		// damage = VR_AGPar_Blow(targ, inflictor, attacker, damage);
		damage = qc::VR_AGPar_Blow (targ, inflictor, attacker, damage);
		// agp = vr_agpar_now;
		agp = G->vr_agpar_now;
		// if(vr_agbc_stopped)
		if (G->vr_agbc_stopped != 0.0f)
		{
			// vr_agbc_stopped = FALSE;
			G->vr_agbc_stopped = G->cVR_OffHand;
			// vr_agpar_now = FALSE;
			G->vr_agpar_now = G->cVR_OffHand;
			// return FALSE;
			return 0.0f;
		}
		// float prop = -1;
	}
	prop = -1.0f;
	// if(hit_kind == QVR_HITKIND_MELEE && vr_melee_blowhand == hit_hand + 1 && attacker == self &&
	t0 = G->hit_kind == G->TRUE_ && G->vr_melee_blowhand == (G->hit_hand + 1.0f);
	t1 = attacker == G->self;
	t0 = t0 && t1;
	if (QI (t0))
	{
		// (attacker.flags & FL_CLIENT))
		t1 = (float)((int)E (attacker)->flags & (int)G->FL_CLIENT_);
	}
	if (t0 && t1)
	{
		// prop = VR_Prop_BlowDamage(targ, damage, hit_hand);
		prop = qc::VR_Prop_BlowDamage (game::self (), targ, damage, G->hit_hand);
	}
	// float mult = 1;
	mult = 1.0f;
	// float pushTwoFist = 1;
	pushTwoFist = 1.0f;
	// if(hit_kind == QVR_HITKIND_MELEE && attacker == self && (attacker.flags & FL_CLIENT) && VR_HandTwoFisted(attacker, hit_hand))
	t1 = attacker == G->self;
	t0 = (G->hit_kind == G->TRUE_) && t1;
	if (QI (t0))
	{
		t1 = (float)((int)E (attacker)->flags & (int)G->FL_CLIENT_);
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		F (OFS_RETURN) = qc::VR_HandTwoFisted (attacker, G->hit_hand);
	}
	if (t0 && F (OFS_RETURN))
	{
		// pushTwoFist = max(0, cvar_hget(cvarh_vr_flat_overhand_2h_push));
		pushTwoFist = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_flat_overhand_2h_push));
	}
	// float pushDamage = damage * pushTwoFist;
	pushDamage = damage * pushTwoFist;
	// if(prop >= 0)
	if (prop >= 0.0f)
	{
		// damage = prop;
		damage = prop;
		// if(damage <= 0)
		if (!(damage <= 0.0f))
			goto s94894;
		// if(targ.takedamage)
		if (E (targ)->takedamage != 0.0f)
		{
			// VR_Push(targ, targ.origin - attacker.origin, min(600, pushDamage * 10) * cvar_hget(cvarh_vr_melee_push),
			v0 = E (targ)->origin - E (attacker)->origin;
			t0 = qbi::min_ (600.0f, pushDamage * 10.0f);
			t0 = t0 * qbi::cvar_hget (G->cvarh_vr_melee_push);
			// min(200, pushDamage * 3) * cvar_hget(cvarh_vr_melee_push));
			t1 = qbi::min_ (200.0f, pushDamage * 3.0f);
			t1 = t1 * qbi::cvar_hget (G->cvarh_vr_melee_push);
			qc::VR_Push (targ, v0, t0, t1);
		}
		// return FALSE;
		return 0.0f;
	}
	// else if(!agp)
	if (!QI (agp))
	{
		// mult = VR_Melee_Positional(targ, hit_pos, hit_dir);
		mult = qc::VR_Melee_Positional (targ, G->hit_pos, G->hit_dir);
		// damage = VR_Melee_CapDamage(damage * mult, mult);
		damage = qc::VR_Melee_CapDamage (damage * mult, mult);
		// pushDamage = damage * pushTwoFist;
		pushDamage = damage * pushTwoFist;
	}
	// float decap = FALSE;
s94894:
	decap = 0.0f;
	// if(!agp)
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
		// VR_Teeth_Blow(targ, attacker, damage); // VR: a punch to the face knocks teeth out (vr_teeth.qc)
		qc::VR_Teeth_Blow (game::self (), targ, attacker, damage);
		// VR_GoreSnd_FaceBlow(targ, attacker, damage); // VR: a heavy blow to the face: a choke, not a cry (vr_teeth.qc)
		qc::VR_GoreSnd_FaceBlow (game::self (), targ, attacker, damage);
		// decap = VR_Decap_Blow(targ, attacker, damage); // VR: a beheading cut (vr_decap.qc): Killed cuts the head off
		decap = qc::VR_Decap_Blow (game::self (), targ, attacker, damage);
	}
	// float alive = targ.health > 0 && !targ.vr_corpse && !targ.vr_corpse_dying; // (a corpse keeps its own health to gib)
	t0 = E (targ)->health > 0.0f;
	if (QI (t0))
	{
		t1 = !E (targ)->vr_corpse;
	}
	alive = (t0 && t1) && !E (targ)->vr_corpse_dying;
	// float hotHand = hit_kind == QVR_HITKIND_MELEE ? hit_hand : -1;
	if (G->hit_kind == G->TRUE_)
	{
		ternary = G->hit_hand;
	}
	else
	{
		ternary = -1.0f;
	}
	hotHand = ternary;
	// vector hotAt = hit_pos;
	hotAt = G->hit_pos;
	// vector hotDir = hit_dir;
	hotDir = G->hit_dir;
	// float head = agp ? FALSE : VR_HitStagger_Head(targ, hit_pos);
	if (agp != 0.0f)
	{
		ternary_77520 = G->cVR_OffHand;
	}
	else
	{
		ternary_77520 = qc::VR_HitStagger_Head (targ, G->hit_pos);
	}
	head = ternary_77520;
	// if(agp)
	if (agp != 0.0f)
	{
		// agpPain = targ.pain_finished;
		agpPain = E (targ)->pain_finished;
		// targ.pain_finished = time + 0.1;
		targ.set (&qfields::pain_finished, G->time + 0.100000001f);
	}
	// float r = T_DamageImpl(targ, inflictor, attacker, damage, 1);
	r = qc::T_DamageImpl (targ, inflictor, attacker, damage, 1.0f);
	// if(agp)
	if (agp != 0.0f)
	{
		// targ.pain_finished = agpPain;
		targ.set (&qfields::pain_finished, agpPain);
		// vr_agpar_now = FALSE;
		G->vr_agpar_now = G->cVR_OffHand;
	}
	// if(decap)
	if (decap != 0.0f)
	{
		// VR_Decap_After(targ);
		qc::VR_Decap_After (targ);
	}
	// if(hotHand >= 0 && cvar_hget(cvarh_vr_debug_melee_blades))
	if (hotHand >= 0.0f && qbi::cvar_hget (G->cvarh_vr_debug_melee_blades))
	{
		// meleeshow(hotHand, 6, hotAt, '0 0 0', damage); // VR: Show Melee Blades: the blow's damage (vr_meleeshow.hpp)
		bi::meleeshow (hotHand, 6.0f, hotAt, glm::vec3 (0.0f, 0.0f, 0.0f), damage);
	}
	// if(hotHand >= 0 && damage > 0)
	if ((hotHand >= 0.0f) && (damage > 0.0f))
	{
		// VR_HotBlade_Struck(attacker, hotHand, targ, alive, hotAt, hotDir);
		qc::VR_HotBlade_Struck (attacker, hotHand, targ, alive, hotAt, hotDir);
	}
	// if(r && damage > 0 && targ != attacker && (attacker.flags & FL_CLIENT))
	t1 = targ != attacker;
	if (((r && (damage > 0.0f)) && t1) && (float)((int)E (attacker)->flags & (int)G->FL_CLIENT_))
	{
		// VR_QuadSound(attacker, "a blow landed");
		qc::VR_QuadSound (attacker, qstr::a_blow_landed);
	}
	// if((attacker.flags & FL_CLIENT) && targ != attacker)
	t0 = (float)((int)E (attacker)->flags & (int)G->FL_CLIENT_);
	if (t0 && (targ != attacker))
	{
		// vr_melee_blows = vr_melee_blows + 1;
		G->vr_melee_blows = G->vr_melee_blows + 1.0f;
		// vr_melee_blow_dmg = damage;
		G->vr_melee_blow_dmg = damage;
		// vr_melee_blow_by = attacker;
		G->vr_melee_blow_by = attacker;
		// vr_melee_blow_on = targ;
		G->vr_melee_blow_on = targ;
		// vr_melee_blow_hand = vr_melee_blowhand;
		G->vr_melee_blow_hand = G->vr_melee_blowhand;
	}
	// if(cvar_hget(cvarh_vr_debug_shots) && (attacker.flags & FL_CLIENT) && targ != attacker)
	t0 = qbi::cvar_hget (G->cvarh_vr_debug_shots);
	t1 = t0 != 0.0f;
	if (QI (t1))
	{
		t1 = (float)((int)E (attacker)->flags & (int)G->FL_CLIENT_);
	}
	t0 = t0 && t1;
	if (t0 && (targ != attacker))
	{
		// hit_time == time ? hit_zone : -1, mult, hit_pos, targ.health));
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
	// if(targ != attacker && targ.takedamage && !VR_Melee_RagdollPush(targ, attacker))
	t1 = E (targ)->takedamage;
	t0 = (targ != attacker) && t1;
	t0 = t0 && G->hit_hand != qc::VR_HAND_FOOT; // (kickmelee2: the kick's foot pushes by its shove: VR_Bash_Hit)
	if (QI (t0))
	{
		t1 = !qc::VR_Melee_RagdollPush (targ, attacker);
	}
	if (t0 && t1)
	{
		// VR_Push(targ, targ.origin - attacker.origin, min(600, pushDamage * 10) * cvar_hget(cvarh_vr_melee_push),
		v0 = E (targ)->origin - E (attacker)->origin;
		t0 = qbi::min_ (600.0f, pushDamage * 10.0f);
		t0 = t0 * qbi::cvar_hget (G->cvarh_vr_melee_push);
		// min(200, pushDamage * 3) * cvar_hget(cvarh_vr_melee_push));
		t1 = qbi::min_ (200.0f, pushDamage * 3.0f);
		t1 = t1 * qbi::cvar_hget (G->cvarh_vr_melee_push);
		qc::VR_Push (targ, v0, t0, t1);
	}
	// if(r && alive && damage > 0 && !agp) // (a parried blow: its weapon took it)
	t0 = (r && alive) && (damage > 0.0f);
	if (t0 && (!agp))
	{
		// VR_HitStagger_Melee(targ, attacker, targ.origin - attacker.origin, damage, head);
		qc::VR_HitStagger_Melee (targ, attacker, E (targ)->origin - E (attacker)->origin, damage, head);
	}
	// return r;
	return r;
}

// combat.qc:3651
void VR_ExplosionRumble (glm::vec3 xOrigin, float xPower)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ExplosionRumble);
	float reach, d, a, t0;
	int oldSelf, p;
	// if(!cvar_hget(cvarh_vr_explosion_rumble))
	t0 = qbi::cvar_hget (G->cvarh_vr_explosion_rumble);
	if (!QI (t0))
	{
		// return;
		return;
	}
	// float reach = 300 + xPower * 3;
	reach = 300.0f + (xPower * 3.0f);
	// entity oldSelf = self;
	oldSelf = G->self.ofs ();
	// entity p = VR_Player();
	p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	// while(p)
	for (;;)
	{
		frame.loop ();
		if (!p)
			break;
		// float d = vlen(p.origin - xOrigin);
		d = qbi::vlen (E (p)->origin - xOrigin);
		// if(p.ishuman && d < reach)
		t0 = E (p)->ishuman;
		if (t0 && (d < reach))
		{
			// float a = 1 - d / reach;
			a = 1.0f - (d / reach);
			// self = p;
			G->self = Ent (p);
			// haptic(cVR_MainHand, 0.0, 0.2 + 0.3 * a, 45, a);
			bi::haptic (G->TRUE_, 0.0f, 0.200000003f + (0.300000012f * a), 45.0f, a);
			// haptic(cVR_OffHand, 0.0, 0.2 + 0.3 * a, 45, a);
			bi::haptic (G->cVR_OffHand, 0.0f, 0.200000003f + (0.300000012f * a), 45.0f, a);
		}
		// p = VR_NextPlayer(p);
		p = bi::find (Ent (p), fld::classname, qstr::player).ofs ();
	}
	// }
	// self = oldSelf;
	G->self = Ent (oldSelf);
	// };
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
	bi::traceline (sample, source, G->TRUE_, victim);
	return G->trace_fraction == 1.f && !G->trace_startsolid && !G->trace_allsolid;
}

void T_RadiusDamage (Ent inflictor, Ent attacker, float damage, Ent ignore)
{
	QVR_TRACY_SCOPE (tracyZone, "game: T_RadiusDamage");
	QCPP_VM ();
	const FnFrame frame (fnum::T_RadiusDamage);
	float points, hlKills, t0;
	int head;
	glm::vec3 org;
	const double aqT0 = Sys_DoubleTime (); // AQPROBE
	double aqT[8] = {}; // AQPROBE
	// VR_ExplosionRumble(inflictor.origin, damage);
	qc::VR_ExplosionRumble (E (inflictor)->origin, damage);
	aqT[0] = Sys_DoubleTime (); // AQPROBE
	// physicsblast(inflictor.origin, damage);
	bi::physicsblast (E (inflictor)->origin, damage);
	aqT[1] = Sys_DoubleTime (); // AQPROBE
	// VR_Stealth_Blast(inflictor.origin, damage); // QVR: heard far, by its size (vr_stealth.qc)
	qc::VR_Stealth_Blast (E (inflictor)->origin, damage);
	aqT[2] = Sys_DoubleTime (); // AQPROBE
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
	aqT[3] = Sys_DoubleTime (); // AQPROBE
	// QVR: the lamps of light textures near it broken (shootlights, vr_shootlights.cpp)
	qvr::shootlights::splash (E (inflictor)->origin, damage, damage + 40.0f);
	aqT[4] = Sys_DoubleTime (); // AQPROBE
	// IsExplosionDamage = 1;
	G->IsExplosionDamage = 1.0f;
	// vr_limb_blast_at = inflictor.origin; // VR: the limbs near it may pop (vr_limbs.qc, vr_limbs_blast_chance)
	G->vr_limb_blast_at = E (inflictor)->origin;
	// vr_limb_blast_by = attacker;
	G->vr_limb_blast_by = attacker;
	// vr_limb_blast_time = time;
	G->vr_limb_blast_time = G->time;
	// float hlKills = vr_hl_kills; // VR: the highlight log: the kills it makes (vr_highlights.qc)
	hlKills = G->vr_hl_kills;
	// vr_hl_blast_depth = vr_hl_blast_depth + 1;
	G->vr_hl_blast_depth = G->vr_hl_blast_depth + 1.0f;
	// head = findradius(inflictor.origin, damage+40);
	RadiusList victims (E (inflictor)->origin, damage + 40.0f); // (listed first: a victim's own blast links .chain anew)
	head = victims.next ();
	aqT[5] = Sys_DoubleTime (); // AQPROBE
	double aqV = Sys_DoubleTime (); // AQPROBE
	int aqPrev = 0; // AQPROBE
	// while(head)
	for (;;)
	{
		frame.loop ();
		if (aqPrev && Sys_DoubleTime () - aqV > 0.001) // AQPROBE: the last victim took over 1 ms
			Con_Printf ("AQPROBE victim %s: %.2f ms\n", E (aqPrev)->classname.c_str (), (Sys_DoubleTime () - aqV) * 1000.0);
		aqV = Sys_DoubleTime (); // AQPROBE
		aqPrev = head; // AQPROBE
		if (!head)
			break;
		// if(head != ignore)
		if (head != ignore.ofs ())
		{
			// VR_Burn_Blast(head, inflictor, attacker, damage); // VR: flammable things near it catch fire
			qc::VR_Burn_Blast (Ent (head), inflictor, attacker, damage);
			if (Sys_DoubleTime () - aqV > 0.0005) // AQPROBE
				Con_Printf ("AQPROBE   burn %s %.2f ms\n", E (head)->classname.c_str (), (Sys_DoubleTime () - aqV) * 1000.0);
			// head.vr_impulse_by = attacker; // VR: what it flings hits on its attacker's account
			Ent (head).set (&qfields::vr_impulse_by, attacker);
			// head.vr_impulse_t = time;
			Ent (head).set (&qfields::vr_impulse_t, G->time);
			// if(head.takedamage)
			if (E (head)->takedamage != 0.0f)
			{
				// org = head.origin + (head.mins + head.maxs)*0.5;
				org = E (head)->origin + ((E (head)->mins + E (head)->maxs) * 0.5f);
				// points = 0.5*vlen(inflictor.origin - org);
				points = 0.5f * qbi::vlen (E (inflictor)->origin - org);
				// if(points < 0)
				if (points < 0.0f)
				{
					// points = 0;
					points = 0.0f;
				}
				// points = damage - points;
				points = damage - points;
				// if(head == attacker)
				if (head == attacker.ofs ())
				{
					// points = points * 0.5;
					points = points * 0.5f;
				}
				// if(points > 0)
				if (points > 0.0f)
				{
					// if(CanDamage(head, inflictor))
					const double aqC = Sys_DoubleTime (); // AQPROBE
					t0 = qc::CanDamage (game::self (), Ent (head), inflictor) != 0.0f;
					if (t0)
						t0 = blastTraceClear (inflictor, Ent (head), damage);
					if (Sys_DoubleTime () - aqC > 0.0005) // AQPROBE
						Con_Printf ("AQPROBE   reach %s %.2f ms\n",
						            E (head)->classname.c_str (),
						            (Sys_DoubleTime () - aqC) * 1000.0);
					if (QI (t0))
					{
						// VR_Hit_BeginAs(QVR_HITKIND_SPLASH, FALSE);
						qc::VR_Hit_BeginAs (G->QVR_HS_RIGHT_HIP_HOLSTER_, G->cVR_OffHand);
						// (sysaudit: set for each victim: T_DamageDeal clears it, so a trigger_explosion after the first
						// victim was never hurt; one routed past T_DamageDeal (AD's) left it set for the next bullet,
						// which then counted as a blast)
						G->IsExplosionDamage = 1.0f;
						// if(VR_IsShambler(head))
						t0 = qc::VR_IsShambler (Ent (head)) != 0.0f;
						if (QI (t0))
						{
							// T_Damage(head, inflictor, attacker, points*0.5);
							qc::T_Damage (Ent (head), inflictor, attacker, points * 0.5f);
							// else
							// T_Damage(head, inflictor, attacker, points);
						}
						else
						{
							qc::T_Damage (Ent (head), inflictor, attacker, points);
							// VR_Hit_End();
						}
						qc::VR_Hit_End ();
					}
					// head = head.chain;
				}
			}
		}
		head = victims.next ();
	}
	// }
	G->IsExplosionDamage = 0.0f; // (sysaudit: the blast over, nothing after it counts as one)
	// vr_hl_blast_depth = vr_hl_blast_depth - 1;
	G->vr_hl_blast_depth = G->vr_hl_blast_depth - 1.0f;
	aqT[6] = Sys_DoubleTime (); // AQPROBE
	// VR_Highlight_Blast(inflictor, attacker, vr_hl_kills - hlKills);
	qc::VR_Highlight_Blast (inflictor, attacker, G->vr_hl_kills - hlKills);
	aqT[7] = Sys_DoubleTime (); // AQPROBE
	if (aqT[7] - aqT0 > 0.001) // AQPROBE
		Con_Printf ("AQPROBE T_RadiusDamage %.2f ms: rumble %.2f physics %.2f stealth %.2f carve %.2f splash %.2f list %.2f victims %.2f highlight %.2f\n",
		            (aqT[7] - aqT0) * 1e3,
		            (aqT[0] - aqT0) * 1e3,
		            (aqT[1] - aqT[0]) * 1e3,
		            (aqT[2] - aqT[1]) * 1e3,
		            (aqT[3] - aqT[2]) * 1e3,
		            (aqT[4] - aqT[3]) * 1e3,
		            (aqT[5] - aqT[4]) * 1e3,
		            (aqT[6] - aqT[5]) * 1e3,
		            (aqT[7] - aqT[6]) * 1e3);
	// };
}

} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ArraySet_hit_s_kind ()
{
	float* const qg = qcvm->globals;
	qc::ArraySet_hit_s_kind (F (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void ArraySet_hit_s_hand ()
{
	float* const qg = qcvm->globals;
	qc::ArraySet_hit_s_hand (F (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void ArraySet_hit_s_weapon ()
{
	float* const qg = qcvm->globals;
	qc::ArraySet_hit_s_weapon (F (OFS_PARM0), I (OFS_PARM1));
	QCPP_DONEG ();
}
void ArraySet_hit_s_proj ()
{
	float* const qg = qcvm->globals;
	qc::ArraySet_hit_s_proj (F (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void ArraySet_hit_s_pos ()
{
	float* const qg = qcvm->globals;
	qc::ArraySet_hit_s_pos (F (OFS_PARM0), QV (OFS_PARM1));
	QCPP_DONEG ();
}
void ArraySet_hit_s_dir ()
{
	float* const qg = qcvm->globals;
	qc::ArraySet_hit_s_dir (F (OFS_PARM0), QV (OFS_PARM1));
	QCPP_DONEG ();
}
void ArraySet_hit_s_nobleed ()
{
	float* const qg = qcvm->globals;
	qc::ArraySet_hit_s_nobleed (F (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void ArraySet_hit_s_core ()
{
	float* const qg = qcvm->globals;
	qc::ArraySet_hit_s_core (F (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void ArrayGet_hit_s_kind ()
{
	float* const qg = qcvm->globals;
	qc::ArrayGet_hit_s_kind (F (OFS_PARM0));
}
void ArrayGet_hit_s_hand ()
{
	float* const qg = qcvm->globals;
	qc::ArrayGet_hit_s_hand (F (OFS_PARM0));
}
void ArrayGet_hit_s_weapon ()
{
	float* const qg = qcvm->globals;
	qc::ArrayGet_hit_s_weapon (F (OFS_PARM0));
}
void ArrayGet_hit_s_proj ()
{
	float* const qg = qcvm->globals;
	qc::ArrayGet_hit_s_proj (F (OFS_PARM0));
}
void ArrayGet_hit_s_pos ()
{
	float* const qg = qcvm->globals;
	qc::ArrayGet_hit_s_pos (F (OFS_PARM0));
}
void ArrayGet_hit_s_dir ()
{
	float* const qg = qcvm->globals;
	qc::ArrayGet_hit_s_dir (F (OFS_PARM0));
}
void ArrayGet_hit_s_nobleed ()
{
	float* const qg = qcvm->globals;
	qc::ArrayGet_hit_s_nobleed (F (OFS_PARM0));
}
void ArrayGet_hit_s_core ()
{
	float* const qg = qcvm->globals;
	qc::ArrayGet_hit_s_core (F (OFS_PARM0));
}
void VR_Hit_Bloodless ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Hit_Bloodless ();
}
void VR_Hit_SetZone ()
{
	float* const qg = qcvm->globals;
	qc::VR_Hit_SetZone (Ent (I (OFS_PARM0)), F (OFS_PARM1), QV (OFS_PARM2));
	QCPP_DONEG ();
}
void VR_Hit_On ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Hit_On (Ent (I (OFS_PARM0)));
}
void VR_Hit_Zone ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Hit_Zone (Ent (I (OFS_PARM0)));
}
void VR_Hit_Pellets ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Hit_Pellets ();
}
void VR_Hit_PelletPart ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Hit_PelletPart (F (OFS_PARM0));
}
void VR_Hit_Discharge ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Hit_Discharge (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)));
}
void VR_Hit_Blast ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Hit_Blast (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)));
}
void VR_Hit_Where ()
{
	float* const qg = qcvm->globals;
	qc::VR_Hit_Where (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), Ent (I (OFS_PARM2)), QV (OFS_PARM3));
	QCPP_DONEG ();
}
void VR_Hit_Push ()
{
	float* const qg = qcvm->globals;
	qc::VR_Hit_Push ();
	QCPP_DONEG ();
}
void VR_Hit_Begin ()
{
	float* const qg = qcvm->globals;
	qc::VR_Hit_Begin (F (OFS_PARM0), F (OFS_PARM1), QV (OFS_PARM2), QV (OFS_PARM3));
	QCPP_DONEG ();
}
void VR_Hit_BeginProjectile ()
{
	float* const qg = qcvm->globals;
	qc::VR_Hit_BeginProjectile (QV (OFS_PARM0), QV (OFS_PARM1));
	QCPP_DONEG ();
}
void VR_Hit_BeginBloodless ()
{
	float* const qg = qcvm->globals;
	qc::VR_Hit_BeginBloodless (QV (OFS_PARM0), QV (OFS_PARM1));
	QCPP_DONEG ();
}
void VR_Hit_BeginAs ()
{
	float* const qg = qcvm->globals;
	qc::VR_Hit_BeginAs (F (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void VR_Hit_At ()
{
	float* const qg = qcvm->globals;
	qc::VR_Hit_At (QV (OFS_PARM0), QV (OFS_PARM1));
	QCPP_DONEG ();
}
void VR_Hit_Hitscan ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Hit_Hitscan ();
}
void VR_Melee_CapDamage ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Melee_CapDamage (F (OFS_PARM0), F (OFS_PARM1));
}
void VR_Hit_End ()
{
	float* const qg = qcvm->globals;
	qc::VR_Hit_End ();
	QCPP_DONEG ();
}
void CanDamage ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::CanDamage (game::self (), Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)));
}
void Killed ()
{
	float* const qg = qcvm->globals;
	qc::Killed (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)));
	QCPP_DONEG ();
}
void VR_Corpse_Parts ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Corpse_Parts (Ent (I (OFS_PARM0)));
}
void VR_Corpse_Health ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Corpse_Health ();
}
void VR_Corpse_NoGib ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Corpse_NoGib (F (OFS_PARM0));
}
void VR_Corpse_DieWhole ()
{
	float* const qg = qcvm->globals;
	qc::VR_Corpse_DieWhole (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_Corpse_Watch ()
{
	float* const qg = qcvm->globals;
	qc::VR_Corpse_Watch (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_Corpse_Unwatch ()
{
	float* const qg = qcvm->globals;
	qc::VR_Corpse_Unwatch (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_Corpse_ArmDying ()
{
	float* const qg = qcvm->globals;
	qc::VR_Corpse_ArmDying (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_Corpse_Think2 ()
{
	float* const qg = qcvm->globals;
	qc::VR_Corpse_Think2 (game::self ());
	QCPP_DONEG ();
}
void VR_Corpse_Clear ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Corpse_Clear (Ent (I (OFS_PARM0)), QV (OFS_PARM1), QV (OFS_PARM2), F (OFS_PARM3));
}
void VR_Corpse_Arm ()
{
	float* const qg = qcvm->globals;
	qc::VR_Corpse_Arm (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_Corpse_PositionalFactor ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Corpse_PositionalFactor (Ent (I (OFS_PARM0)));
}
void VR_Hit_Class ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Hit_Class (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)));
}
void VR_Hit_Bleeds ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Hit_Bleeds (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)));
}
void VR_Hit_TargetBleeds ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Hit_TargetBleeds (Ent (I (OFS_PARM0)));
}
void VR_Hit_ShotKind ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Hit_ShotKind (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), F (OFS_PARM2));
}
void VR_Hit_BlowKind ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Hit_BlowKind (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), F (OFS_PARM2));
}
void VR_Corpse_Damage ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Corpse_Damage (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), Ent (I (OFS_PARM2)), F (OFS_PARM3));
}
void VR_Corpse_Gib ()
{
	float* const qg = qcvm->globals;
	qc::VR_Corpse_Gib (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), Ent (I (OFS_PARM2)), F (OFS_PARM3));
	QCPP_DONEG ();
}
void VR_Corpse_Struck ()
{
	float* const qg = qcvm->globals;
	qc::VR_Corpse_Struck (F (OFS_PARM0), Ent (I (OFS_PARM1)), QV (OFS_PARM2), QV (OFS_PARM3), F (OFS_PARM4), F (OFS_PARM5));
	QCPP_DONEG ();
}
void VR_Corpse_StrikeFrame ()
{
	float* const qg = qcvm->globals;
	qc::VR_Corpse_StrikeFrame (F (OFS_PARM0));
	QCPP_DONEG ();
}
void getVRMeleeBloodlust ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::getVRMeleeBloodlust ();
}
void VR_Monster_Fall ()
{
	float* const qg = qcvm->globals;
	qc::VR_Monster_Fall (Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void VR_Shove_Start ()
{
	float* const qg = qcvm->globals;
	qc::VR_Shove_Start (Ent (I (OFS_PARM0)), QV (OFS_PARM1), F (OFS_PARM2));
	QCPP_DONEG ();
}
void VR_Shove_Landed ()
{
	float* const qg = qcvm->globals;
	qc::VR_Shove_Landed (Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void VR_Shove_End ()
{
	float* const qg = qcvm->globals;
	qc::VR_Shove_End (game::self ());
	QCPP_DONEG ();
}
void VR_Shove_Think ()
{
	float* const qg = qcvm->globals;
	qc::VR_Shove_Think ();
	QCPP_DONEG ();
}
void VR_Push_Mass ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Push_Mass (Ent (I (OFS_PARM0)));
}
void VR_Push ()
{
	float* const qg = qcvm->globals;
	qc::VR_Push (Ent (I (OFS_PARM0)), QV (OFS_PARM1), F (OFS_PARM2), F (OFS_PARM3));
	QCPP_DONEG ();
}
void VR_GibKind ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_GibKind (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), F (OFS_PARM2));
}
void VR_KillPush_Mult ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_KillPush_Mult (Ent (I (OFS_PARM0)));
}
void VR_Gib_Overkill ()
{
	float* const qg = qcvm->globals;
	qc::VR_Gib_Overkill (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), Ent (I (OFS_PARM2)), F (OFS_PARM3));
	QCPP_DONEG ();
}
void VR_GibSpeedScale ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_GibSpeedScale (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), F (OFS_PARM2));
}
void VR_Climb_KnockOff ()
{
	float* const qg = qcvm->globals;
	qc::VR_Climb_KnockOff (Ent (I (OFS_PARM0)), Str (I (OFS_PARM1)));
	QCPP_DONEG ();
}
void VR_Ragdoll_NoteDeathHit ()
{
	float* const qg = qcvm->globals;
	qc::VR_Ragdoll_NoteDeathHit (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_BulletTime_Earn ()
{
	float* const qg = qcvm->globals;
	qc::VR_BulletTime_Earn (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), F (OFS_PARM2), F (OFS_PARM3));
	QCPP_DONEG ();
}
void VR_Provoke ()
{
	float* const qg = qcvm->globals;
	qc::VR_Provoke (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)));
	QCPP_DONEG ();
}
void T_DamageDeal ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::T_DamageDeal (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), Ent (I (OFS_PARM2)), F (OFS_PARM3), F (OFS_PARM4));
}
void T_DamageImpl ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::T_DamageImpl (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), Ent (I (OFS_PARM2)), F (OFS_PARM3), F (OFS_PARM4));
}
void VR_Parry_MeleeMonster ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Parry_MeleeMonster (Ent (I (OFS_PARM0)));
}
void VR_Parry_Range ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Parry_Range (Ent (I (OFS_PARM0)), F (OFS_PARM1));
}
void VR_Parry_WeaponLine ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Parry_WeaponLine (Ent (I (OFS_PARM0)), F (OFS_PARM1));
}
void VR_Parry_LineBlocks ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Parry_LineBlocks (Ent (I (OFS_PARM0)), QV (OFS_PARM1), QV (OFS_PARM2), QV (OFS_PARM3));
}
void VR_Parry_Blocks ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Parry_Blocks (Ent (I (OFS_PARM0)), F (OFS_PARM1), QV (OFS_PARM2));
}
void VR_Parry_Probe ()
{
	float* const qg = qcvm->globals;
	qc::VR_Parry_Probe (game::self ());
	QCPP_DONEG ();
}
void VR_Parry_ArmsCrossed ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Parry_ArmsCrossed (Ent (I (OFS_PARM0)), QV (OFS_PARM1));
}
void VR_Parry_Guard ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Parry_Guard (Ent (I (OFS_PARM0)), F (OFS_PARM1), QV (OFS_PARM2));
}
void VR_Parry_Hold ()
{
	float* const qg = qcvm->globals;
	qc::VR_Parry_Hold (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_Parry_Unsway ()
{
	float* const qg = qcvm->globals;
	qc::VR_Parry_Unsway (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_Parry_Pose ()
{
	float* const qg = qcvm->globals;
	qc::VR_Parry_Pose (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_Leap_BlowEnded ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Leap_BlowEnded (game::self ());
}
void VR_Parry_Recover ()
{
	float* const qg = qcvm->globals;
	qc::VR_Parry_Recover ();
	QCPP_DONEG ();
}
void VR_Parry_TimingShare ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Parry_TimingShare ();
}
void VR_Poise ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Poise (Ent (I (OFS_PARM0)));
}
void VR_Poise_Factor ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Poise_Factor (Ent (I (OFS_PARM0)));
}
void VR_Parry_GuardFrame ()
{
	float* const qg = qcvm->globals;
	qc::VR_Parry_GuardFrame ();
	QCPP_DONEG ();
}
void VR_Parry_Strength ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Parry_Strength (Ent (I (OFS_PARM0)), F (OFS_PARM1), F (OFS_PARM2));
}
void VR_Parry_InterruptFor ()
{
	float* const qg = qcvm->globals;
	qc::VR_Parry_InterruptFor (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), F (OFS_PARM2));
	QCPP_DONEG ();
}
void VR_Parry_Interrupt ()
{
	float* const qg = qcvm->globals;
	qc::VR_Parry_Interrupt (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)));
	QCPP_DONEG ();
}
void VR_Parry_HandFor ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Parry_HandFor (Ent (I (OFS_PARM0)), QV (OFS_PARM1));
}
void VR_Parry_FlatGuard ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Parry_FlatGuard (Ent (I (OFS_PARM0)), QV (OFS_PARM1));
}
void VR_Parry_FlatFists ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Parry_FlatFists (Ent (I (OFS_PARM0)), QV (OFS_PARM1));
}
void VR_Parry ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Parry (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), Ent (I (OFS_PARM2)), F (OFS_PARM3));
}
void T_Damage ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::T_Damage (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), Ent (I (OFS_PARM2)), F (OFS_PARM3));
}
void VR_QuadSound ()
{
	float* const qg = qcvm->globals;
	qc::VR_QuadSound (Ent (I (OFS_PARM0)), Str (I (OFS_PARM1)));
	QCPP_DONEG ();
}
void T_Damage_VRMelee ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::T_Damage_VRMelee (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), Ent (I (OFS_PARM2)), F (OFS_PARM3));
}
void VR_ExplosionRumble ()
{
	float* const qg = qcvm->globals;
	qc::VR_ExplosionRumble (QV (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void T_RadiusDamage ()
{
	float* const qg = qcvm->globals;
	qc::T_RadiusDamage (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), F (OFS_PARM2), Ent (I (OFS_PARM3)));
	QCPP_DONEG ();
}
} // namespace qct
