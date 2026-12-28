// weapons.cpp -- the game code of QuakeC's weapons.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_entry.h"
#include "world.h" // (MOVE_)
#include "game_consts.h"
#include "vr/vr_ownvolume_wire.hpp" // (the sounds each player has a volume of his own for)
#include "vr/vr_shootlights.hpp" // (shootlights: a lamp of a light texture hit)
#include "decls/weapons.h"
#include "vr_gibblast.h"
#include "decls/base.h"
#include "decls/combat.h"
#include "decls/dwell.h"
#include "decls/frikbot.h"
#include "decls/hip.h"
#include "decls/player.h"
#include "decls/rogue.h"
#include "decls/vr.h"
#include "decls/vr_ad.h"
#include "decls/vr_agarmor.h"
#include "decls/vr_armedgrunt.h"
#include "decls/vr_carry.h"
#include "decls/vr_grapple.h"
#include "decls/vr_melee.h"
#include "../vr/tunables/vr_tunables_misc_m.hpp"
#include "decls/vr_mg3.h"
#include "decls/vr_mg3_shub.h"
#include "decls/vr_mg3_supershambler.h"
#include "decls/vr_reload.h"
#include "decls/vr_run.h"
#include "decls/vr_smallgibs.h"
#include "decls/vr_stealth.h"
#include "decls/vr_util.h"
#include "decls/vr_wpnholster.h"
#include "gview/weapons.h"
#include "game_fields.h"
#include "game_ent.h"
#include "vr_to.h"
#include "vr_radiuslist.h"
#include "console.h"
#include "../vr/vr_flatlegsweep.hpp"
#include "../vr/vr_flatkick.hpp"
#include "../vr/vr_axestick.hpp"
#include "../vr/vr_box3d.hpp"
#include "vr/vr_weapon_ids.h"

namespace
{
namespace fld
{
constexpr int cnt = 519;
constexpr int velocity = 16;
constexpr int attack_finished = 475;
constexpr int punchangle_x = 25;
constexpr int velocity_z = 18;
constexpr int v_angle = 70;
constexpr int v_angle_z = 72;
constexpr int wad = 456;
constexpr int currentammo = 53;
constexpr int weaponmodel = 51;
constexpr int weaponframe = 52;
constexpr int currentammo2 = 215;
constexpr int weaponmodel2 = 126;
constexpr int weaponframe2 = 127;
constexpr int weapon = 50;
constexpr int weapon2 = 125;
constexpr int offhand_attack_finished = 620;
constexpr int weaponflags = 124;
constexpr int super_time = 485;
constexpr int super_damage_finished = 479;
constexpr int invisible_time = 483;
constexpr int invisible_finished = 478;
constexpr int weaponflags2 = 128;
#ifdef QVR_TESTS
#endif
constexpr int invincible_finished = 477;
constexpr int invincible_time = 481;
constexpr int radsuit_finished = 480;
constexpr int rad_time = 487;
} // namespace fld
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int crandom = 2762;
constexpr int VRGunHaptic = 2763;
constexpr int BroadcastGunshotEffect = 2764;
constexpr int vrProjectileVelocity = 2765;
constexpr int updateAmmoCounter = 2766;
constexpr int getCurrentAmmoCount = 2767;
constexpr int getCurrentAmmoOrClip = 2768;
constexpr int updateAmmoCounters = 2769;
constexpr int addAmmoAndUpdateCounter = 2770;
constexpr int delAmmoAndUpdateCounter = 2771;
constexpr int delAmmoOrClipAndUpdateCounter = 2772;
constexpr int VR_WpnDmg = 2773;
constexpr int VR_WpnDmgScale = 2774;
constexpr int VRMeleeDmgQuadMult = 2775;
constexpr int VR_AG_WeaponBlowDmg = 2776;
constexpr int VRMeleeDmg = 2777;
constexpr int VR_Corpse_BlowDamage = 2778;
constexpr int VRMeleeRange = 2779;
constexpr int VRMeleeHaptic = 2780;
constexpr int VRMeleeHapticByHand = 2781;
constexpr int PositionalDamageFactor = 2782;
constexpr int VR_HeadSide = 2783;
constexpr int PositionalHead = 2784;
constexpr int VR_HeadCentre = 2785;
constexpr int VR_HeadHolds = 2786;
constexpr int VR_HeadOnRay = 2787;
constexpr int VR_RegionPick = 2788;
constexpr int PositionalPointRegion = 2789;
constexpr int PositionalRegion = 2790;
constexpr int VR_Melee_Positional = 2791;
constexpr int PositionalDamage = 2792;
constexpr int PositionalHeadshotFeedback = 2793;
constexpr int HIP_LaserTouch = 2794;
constexpr int HIP_LaserThink = 2795;
constexpr int VR_ShotBackPoint = 2796;
constexpr int VR_HitModelFlags = 2797;
constexpr int VR_ShotPlace = 2798;
constexpr int VR_ShotLaunched = 2799;
constexpr int VR_ShotImpacts = 2800;
constexpr int VR_TouchTrace = 2801;
constexpr int VR_LaserBoltDamage = 2802;
constexpr int HIP_LaunchLaser = 2803;
constexpr int HIP_FireLaser = 2804;
constexpr int HIP_HammerDamage = 2805;
constexpr int LightningParticles = 2806;
constexpr int HIP_LightningThink = 2807;
constexpr int HIP_SpawnMjolnirLightning = 2808;
constexpr int HIP_SpawnMjolnirBase = 2809;
constexpr int HIP_FireMjolnirLightning = 2810;
constexpr int VRMeleeHitAt = 2811;
constexpr int VRMeleeTraceHit = 2812;
constexpr int VRDoMeleeAttackTracelineFor = 2813;
constexpr int HIP_FireMjolnir = 2814;
constexpr int W_Precache = 2815;
constexpr int W_FireAxe = 2816;
constexpr int W_GunMelee = 2817;
constexpr int W_SwordMelee = 2818;
constexpr int W_ChainsawMelee = 2819;
constexpr int VR_DropKnightSword = 2820;
constexpr int W_FistMelee = 2821;
constexpr int wall_velocity = 2822;
constexpr int SpawnMeatSpray = 2823;
constexpr int SpawnBlood = 2824;
constexpr int SpawnBloodSplash = 2825;
constexpr int spawn_touchblood = 2826;
constexpr int SpawnChunk = 2827;
constexpr int ClearMultiDamagePellets = 2828;
constexpr int ClearMultiDamage = 2829;
constexpr int ApplyMultiDamage = 2830;
constexpr int AddMultiDamage = 2831;
constexpr int VR_ShotPush_Momentum = 2832;
constexpr int VR_ShotPush = 2833;
constexpr int VR_ShotPush_Fly = 2834;
constexpr int VR_ShotPush_Launch = 2835;
constexpr int VR_ShotPush_Laser = 2836;
constexpr int VR_ShotPush_Touch = 2837;
constexpr int VR_Proj_Mark = 2838;
constexpr int VR_BodyShield_Take = 2839;
constexpr int VR_Proj_Begin = 2840;
constexpr int VR_Proj_End = 2841;
constexpr int TraceAttack = 2842;
constexpr int VR_WaterShotSplash = 2843;
constexpr int FireBulletsImpl = 2844;
constexpr int FireBullets = 2845;
constexpr int EnemyFireBullets = 2846;
constexpr int W_FireShotgun = 2847;
constexpr int W_FireSuperShotgun = 2848;
constexpr int s_explode1 = 2849;
constexpr int s_explode2 = 2850;
constexpr int s_explode3 = 2851;
constexpr int s_explode4 = 2852;
constexpr int s_explode5 = 2853;
constexpr int s_explode6 = 2854;
constexpr int BecomeExplosion = 2855;
constexpr int T_MissileTouch = 2856;
constexpr int VR_LaunchRocket = 2857;
constexpr int VR_FireRocketMissile = 2858;
constexpr int W_FireRocket = 2859;
constexpr int VR_LightningHit = 2860;
constexpr int LightningDamage = 2861;
constexpr int VR_LGWater_Zap = 2862;
constexpr int VR_Lightning_Burn = 2863;
constexpr int VR_LGWater_ZapBelow = 2864;
constexpr int VR_LGWater_Spread = 2865;
constexpr int VR_LGWater_DropAll = 2866;
constexpr int VR_LGWater_ShockAt = 2867;
constexpr int VR_LGWater_Shock = 2868;
constexpr int VR_LGWater_Beam = 2869;
constexpr int VR_LGWater_Splash = 2870;
constexpr int W_FireLightning = 2871;
constexpr int GrenadeExplode = 2872;
constexpr int GrenadeTouch = 2873;
constexpr int VR_FireGrenadeMissile = 2874;
constexpr int W_FireGrenade = 2875;
constexpr int ProximityExplode = 2876;
constexpr int ProximityGrenadeExplode = 2877;
constexpr int ProximityGrenadeTouch = 2878;
constexpr int ProximityBomb = 2879;
constexpr int W_FireProximityGrenade = 2880;
constexpr int VR_NailSpeed = 2881;
constexpr int launch_spike = 2882;
constexpr int W_FireSuperSpikes = 2883;
constexpr int W_FireSpikes = 2884;
constexpr int spike_bullethole = 2885;
constexpr int makevectors_mdl = 2886;
constexpr int makeforward_mdl = 2887;
constexpr int spike_touch = 2888;
constexpr int superspike_touch = 2889;
constexpr int W_SetCurrentAmmoImpl = 2890;
constexpr int W_SetCurrentAmmoForImpl = 2891;
constexpr int W_SetCurrentAmmoFor = 2892;
constexpr int W_SetCurrentAmmo = 2893;
constexpr int W_CheckNoAmmo = 2894;
constexpr int W_Fire_Melee = 2895;
constexpr int W_Fire_Shotgun = 2896;
constexpr int W_Fire_SuperShotgun = 2897;
constexpr int W_Fire_Nailgun = 2898;
constexpr int W_Fire_GrenadeLauncher = 2899;
constexpr int W_Fire_RocketLauncher = 2900;
constexpr int W_Fire_Lightning = 2901;
constexpr int W_Fire_Mjolnir = 2902;
constexpr int W_Fire_ProximityGun = 2903;
constexpr int W_Fire_Grapple = 2904;
constexpr int W_AttackImpl_Fire = 2905;
constexpr int W_AttackImpl = 2906;
constexpr int W_Attack = 2907;
constexpr int W_OffHandAttack = 2908;
constexpr int W_ChangeWeapon = 2909;
constexpr int CheatCommand = 2910;
constexpr int GetCycledWeapon = 2911;
constexpr int getWeaponCycleMode = 2912;
constexpr int CycleWeaponCommandImpl = 2913;
constexpr int CycleWeaponCommand = 2914;
constexpr int CycleWeaponReverseCommand = 2915;
constexpr int ServerflagsCommand = 2916;
constexpr int QuadCheat = 2917;
constexpr int InvisibilityCheat = 2918;
constexpr int WetsuitCheat = 2919;
constexpr int EmpathyShieldsCheat = 2920;
constexpr int DumpEntities = 2921;
constexpr int DumpLiveEntities = 2922;
constexpr int Genocide = 2923;
constexpr int ToggleDump = 2924;
constexpr int DumpCoordinates = 2925;
constexpr int CheatSpawnAllWeaponDrops = 2926;
constexpr int CheatSpawnWeaponDrop = 2927;
constexpr int VR_HasOtherAmmo = 2928;
constexpr int ToggleSecondaryAmmo = 2929;
constexpr int VR_Impulse_HandReady = 2930;
constexpr int VR_Impulse_CycleHand = 2931;
constexpr int VR_Impulse_WeaponButton = 2932;
constexpr int VR_FlatToolgun_Toggle = 2933;
constexpr int ImpulseCommands = 2934;
constexpr int PlayerLightningGunEffect = 2935;
constexpr int FrameDrawLightningTrail = 2936;
constexpr int W_TriggerFrame = 2937;
constexpr int W_WeaponFrameImpl = 2938;
constexpr int W_HandFireFrame = 2939;
constexpr int SUB_Remove = 881;
constexpr int SUB_Null = 879;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm a_dry_click_the_super_shotgun {57020}; // "a dry click: the super shotgun (hand %g) is open"
constexpr game::StrImm a_quick_melee_a_bash {57049}; // "a quick melee (a bash)"
constexpr game::StrImm a_quick_melee_a_shove {57048}; // "a quick melee (a shove)"
constexpr game::StrImm ammo_hand_g_s_s_ammo {57038}; // "ammo: hand %g, %s: %s ammo\n"
constexpr game::StrImm ammo_switch_no_other_ammo_hand {57041}; // "ammo switch: no other ammo, hand %g's grip flipped (if it..."
constexpr game::StrImm ammo_switch_refused_the_crystal_lance {57031}; // "ammo switch: refused, the Crystal Lance has no other ammo\n"
constexpr game::StrImm ammo_switch_refused_the_other_hand {57033}; // "ammo switch: refused, the other hand is full\n"
constexpr game::StrImm ammo_switch_refused_the_rounds_loaded {57032}; // "ammo switch: refused, the rounds loaded set the ammo (imm..."
constexpr game::StrImm ammo_switch_toggled_other_hand_weapon {57034}; // "ammo switch: toggled (other hand: weapon %d, %s)\n"
constexpr game::StrImm at {53810}; // " at "
constexpr game::StrImm bias {57070}; // " bias "
constexpr game::StrImm biosuit {54009}; // "Biosuit"
constexpr game::StrImm buttons_switch02_wav {56436}; // "buttons/switch02.wav"
constexpr game::StrImm clip {56952}; // "clip"
constexpr game::StrImm dumping_player_location_nl {57029}; // "Dumping Player Location\n"
constexpr game::StrImm empathy_shields_cheat_nl {57026}; // "empathy shields cheat\n"
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm empty_2 {57035}; // "empty"
constexpr game::StrImm empty_click_hand_g_weapon_g {57021}; // "empty click: hand %g, weapon %g\n"
constexpr game::StrImm enforcer_enfstop_wav {55590}; // "enforcer/enfstop.wav"
constexpr game::StrImm error_shot_refused_hand_g_weapon {56951}; // "ERROR: shot refused: hand %g, weapon %g, %s %g, it costs ..."
constexpr game::StrImm exploding {57016}; // "exploding"
constexpr game::StrImm fired {57317}; // "fired"
constexpr game::StrImm fisthit_wav {53746}; // "fisthit.wav"
constexpr game::StrImm flat_toolgun_in_the_main_hand {57043}; // "flat toolgun: in the main hand (weapon %g kept)\n"
constexpr game::StrImm flat_toolgun_put_away_back_to {57042}; // "flat toolgun: put away, back to weapon %g\n"
constexpr game::StrImm full {57036}; // "full"
constexpr game::StrImm genocide_nl {57028}; // "Genocide!\n"
constexpr game::StrImm grenade {53559}; // "grenade"
constexpr game::StrImm gunclick_wav {54712}; // "gunclick.wav"
constexpr game::StrImm headshot_sound_s_by_s_nl {56959}; // "headshot sound: %s by %s\n"
constexpr game::StrImm hiplaser {55221}; // "hiplaser"
constexpr game::StrImm hipweap_laserg_wav {56962}; // "hipweap/laserg.wav"
constexpr game::StrImm hipweap_laserric_wav {56960}; // "hipweap/laserric.wav"
constexpr game::StrImm hipweap_mjolhit_wav {56968}; // "hipweap/mjolhit.wav"
constexpr game::StrImm hipweap_mjolslap_wav {56967}; // "hipweap/mjolslap.wav"
constexpr game::StrImm hipweap_mjoltink_wav {56969}; // "hipweap/mjoltink.wav"
constexpr game::StrImm hipweap_proxbomb_wav {56976}; // "hipweap/proxbomb.wav"
constexpr game::StrImm hipweap_proxwarn_wav {56975}; // "hipweap/proxwarn.wav"
constexpr game::StrImm holster_give_s_every_holster_emptied {57047}; // "holster give: %s every holster emptied\n"
constexpr game::StrImm holster_give_s_holster_g_a {57045}; // "holster give: %s holster %g a shotgun\n"
constexpr game::StrImm hook {54432}; // "hook"
constexpr game::StrImm hotspot_hand {57068}; // "hotspot: hand "
constexpr game::StrImm its_other {57039}; // "its other"
constexpr game::StrImm its_own {57040}; // "its own"
constexpr game::StrImm knight_sword1_wav {54513}; // "knight/sword1.wav"
constexpr game::StrImm knight_sword2_wav {54237}; // "knight/sword2.wav"
constexpr game::StrImm knightspike {55222}; // "knightspike"
constexpr game::StrImm laser_bolt_stopped_touch_g_on {56961}; // "laser bolt stopped: touch %g on %s (health %g)\n"
constexpr game::StrImm lavagun_snail_wav {56740}; // "lavagun/snail.wav"
constexpr game::StrImm lgsplash_at_v_s_nl {57014}; // "lgsplash: at %v%s\n"
constexpr game::StrImm lgwater_electrified_at_v_nl {57006}; // "lgwater: electrified at %v\n"
constexpr game::StrImm lgwater_s_takes_g_at_g {57010}; // "lgwater: %s takes %g at %g units\n"
constexpr game::StrImm lgwater_shock_hand_g_in_g {57011}; // "lgwater: shock (hand %g in %g, body %g, waterlevel %g, we..."
constexpr game::StrImm lgwater_you_take_g_health_g {57013}; // "lgwater: you take %g: health %g -> %g\n"
constexpr game::StrImm misc_power_wav {55499}; // "misc/power.wav"
constexpr game::StrImm missile {55215}; // "missile"
constexpr game::StrImm mjolnir_s_lightning {56966}; // "Mjolnir's lightning"
constexpr game::StrImm monster_army {53651}; // "monster_army"
constexpr game::StrImm monster_boss {53517}; // "monster_boss"
constexpr game::StrImm monster_demon1 {53520}; // "monster_demon1"
constexpr game::StrImm monster_dog {53519}; // "monster_dog"
constexpr game::StrImm monster_enforcer {53646}; // "monster_enforcer"
constexpr game::StrImm monster_gremlin {53518}; // "monster_gremlin"
constexpr game::StrImm monster_hell_knight {53638}; // "monster_hell_knight"
constexpr game::StrImm monster_knight {53524}; // "monster_knight"
constexpr game::StrImm monster_lava_man {53859}; // "monster_lava_man"
constexpr game::StrImm monster_mummy {53721}; // "monster_mummy"
constexpr game::StrImm monster_ogre {53624}; // "monster_ogre"
constexpr game::StrImm monster_ogre_marksman {53665}; // "monster_ogre_marksman"
constexpr game::StrImm monster_scourge {53656}; // "monster_scourge"
constexpr game::StrImm monster_shalrath {53653}; // "monster_shalrath"
constexpr game::StrImm monster_shambler {53630}; // "monster_shambler"
constexpr game::StrImm monster_super_shambler {53773}; // "monster_super_shambler"
constexpr game::StrImm monster_wizard {53633}; // "monster_wizard"
constexpr game::StrImm monster_zombie {53635}; // "monster_zombie"
constexpr game::StrImm nl {53510}; // "\n"
constexpr game::StrImm nl_2 {57027}; // "--------------------\n"
constexpr game::StrImm no_weapon_nl {57023}; // "no weapon.\n"
constexpr game::StrImm not_enough_ammo_nl {57024}; // "not enough ammo.\n"
constexpr game::StrImm nothing {54842}; // "nothing"
constexpr game::StrImm pendulum_hit_wav {55863}; // "pendulum/hit.wav"
constexpr game::StrImm pentagram_of_protection {54005}; // "Pentagram of Protection"
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm player_2 {57030}; // "Player: "
constexpr game::StrImm player_axhit2_wav {53747}; // "player/axhit2.wav"
constexpr game::StrImm plip {57015}; // ", plip"
constexpr game::StrImm progs_grenade_mdl {54214}; // "progs/grenade.mdl"
constexpr game::StrImm progs_lasrspik_mdl {56963}; // "progs/lasrspik.mdl"
constexpr game::StrImm progs_missile_mdl {56739}; // "progs/missile.mdl"
constexpr game::StrImm progs_proxbomb_mdl {54216}; // "progs/proxbomb.mdl"
constexpr game::StrImm progs_s_explod_spr {57005}; // "progs/s_explod.spr"
constexpr game::StrImm progs_s_spike_mdl {57018}; // "progs/s_spike.mdl"
constexpr game::StrImm progs_spike_mdl {57017}; // "progs/spike.mdl"
constexpr game::StrImm progs_zom_gib_mdl {55616}; // "progs/zom_gib.mdl"
constexpr game::StrImm projectile_hit_s_s_at_s {56994}; // "projectile hit: %s (%s) at %s at %v, part factor %.2f, po..."
constexpr game::StrImm proximity_grenade {54665}; // "proximity_grenade"
constexpr game::StrImm quad_damage {54018}; // "Quad Damage"
constexpr game::StrImm reserve {56953}; // "reserve"
constexpr game::StrImm ring_of_shadows {54014}; // "Ring of Shadows"
constexpr game::StrImm share {57071}; // " share "
constexpr game::StrImm shot_body_shield_s_from_v {56992}; // "shot: body shield: %s from %v to %v (his middle): %g\n"
constexpr game::StrImm shot_from_v_dir_v_d {56995}; // "shot: from %v dir %v: %d on %s (%d head), %d world, %d no..."
constexpr game::StrImm shot_push_kind_d_1f_n {56990}; // "shot push: kind %d, %.1f N s, from %v to %v: %s\n"
constexpr game::StrImm shot_push_kind_d_met_s {56991}; // "shot push: kind %d met %s at %v: nothing pushed\n"
constexpr game::StrImm shot_s_held_by_s_takes {56993}; // "shot: %s held by %s takes it (body shield) at %v\n"
constexpr game::StrImm sound_lavagun_snail_wav {56977}; // "sound/lavagun/snail.wav"
constexpr game::StrImm space {53739}; // " "
constexpr game::StrImm space_hash {57069}; // " #"
constexpr game::StrImm spike {55218}; // "spike"
constexpr game::StrImm the_ammo_changed {57037}; // "the ammo changed"
constexpr game::StrImm the_client_s_cancel {57050}; // "the client's cancel"
constexpr game::StrImm type {53908}; // " type "
constexpr game::StrImm vr_blade_hot_wav {56985}; // "vr/blade_hot.wav"
constexpr game::StrImm vr_blade_quench_wav {56986}; // "vr/blade_quench.wav"
constexpr game::StrImm vr_blade_sizzle_wav {56984}; // "vr/blade_sizzle.wav"
constexpr game::StrImm vr_flashlight_attach_wav {56980}; // "vr/flashlight_attach.wav"
constexpr game::StrImm vr_flashlight_detach_wav {56981}; // "vr/flashlight_detach.wav"
constexpr game::StrImm vr_grapple_reel_wav {55845}; // "vr/grapple_reel.wav"
constexpr game::StrImm vr_grapple_taut_wav {55842}; // "vr/grapple_taut.wav"
constexpr game::StrImm vr_grapple_unreel_wav {55849}; // "vr/grapple_unreel.wav"
constexpr game::StrImm vr_headshot_wav {56958}; // "vr/headshot.wav"
constexpr game::StrImm vr_magholster_draw_wav {56983}; // "vr/magholster_draw.wav"
constexpr game::StrImm vr_magholster_zip_wav {56982}; // "vr/magholster_zip.wav"
constexpr game::StrImm weapons_ax1_wav {54512}; // "weapons/ax1.wav"
constexpr game::StrImm weapons_bounce_wav {54643}; // "weapons/bounce.wav"
constexpr game::StrImm weapons_chain1_wav {55803}; // "weapons/chain1.wav"
constexpr game::StrImm weapons_grenade_wav {56878}; // "weapons/grenade.wav"
constexpr game::StrImm weapons_guncock_wav {56970}; // "weapons/guncock.wav"
constexpr game::StrImm weapons_holster0_wav {56978}; // "weapons/holster0.wav"
constexpr game::StrImm weapons_holster1_wav {56979}; // "weapons/holster1.wav"
constexpr game::StrImm weapons_lhit_wav {57012}; // "weapons/lhit.wav"
constexpr game::StrImm weapons_lock4_wav {53947}; // "weapons/lock4.wav"
constexpr game::StrImm weapons_lstart_wav {57019}; // "weapons/lstart.wav"
constexpr game::StrImm weapons_r_exp3_wav {55486}; // "weapons/r_exp3.wav"
constexpr game::StrImm weapons_ric1_wav {56971}; // "weapons/ric1.wav"
constexpr game::StrImm weapons_ric2_wav {56972}; // "weapons/ric2.wav"
constexpr game::StrImm weapons_ric3_wav {56973}; // "weapons/ric3.wav"
constexpr game::StrImm weapons_rocket1i_wav {56741}; // "weapons/rocket1i.wav"
constexpr game::StrImm weapons_sgun1_wav {56737}; // "weapons/sgun1.wav"
constexpr game::StrImm weapons_shotgn2_wav {56974}; // "weapons/shotgn2.wav"
constexpr game::StrImm weapons_spike2_wav {56731}; // "weapons/spike2.wav"
constexpr game::StrImm weapons_tink1_wav {54603}; // "weapons/tink1.wav"
constexpr game::StrImm wetsuit_cheat_nl {57025}; // "wetsuit cheat\n"
constexpr game::StrImm wizspike {55223}; // "wizspike"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// weapons.qc:3
float crandom ()
{
	const FnFrame frame (fnum::crandom);
	return 2.0f * (qbi::random () - 0.5f);
}

// weapons.qc:9
void VRGunHaptic (Ent self, float xHand, float xduration, float frequency, float amplitude)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VRGunHaptic);
	if (!QI (self->ishuman))
	{
		return;
	}
	bi::haptic (xHand, 0.0f, xduration, frequency, amplitude);
}

// weapons.qc:19
void BroadcastGunshotEffect (glm::vec3 org)
{
	QCPP_VM ();
	const FnFrame frame (fnum::BroadcastGunshotEffect);
	qc::WriteByte (to::everyoneLossy (), qk::SVC_TEMPENTITY);
	qc::WriteByte (to::everyoneLossy (), TE_GUNSHOT);
	qc::WriteVec3 (to::everyoneLossy (), org);
}

// weapons.qc:41
glm::vec3 vrProjectileVelocity (Ent self, float xHand, float xKind)
{
	QCPP_VM ();
	const FnFrame frame (fnum::vrProjectileVelocity);
	if (!(float)((int)self->vrbits0 & (int)qk::QVR_VRBITS0_HANDSTRACKED))
	{
		return qk::VEC_ORIGIN;
	}
	float along = qbi::cvar_hget (G->cvarh_vr_proj_inherit_fast_along);
	float across = qbi::cvar_hget (G->cvarh_vr_proj_inherit_fast_across);
	float hand = qbi::cvar_hget (G->cvarh_vr_proj_inherit_fast_hand);
	if (xKind == qk::VR_PROJK_ROCKET)
	{
		along = qbi::cvar_hget (G->cvarh_vr_proj_inherit_rocket_along);
		across = qbi::cvar_hget (G->cvarh_vr_proj_inherit_rocket_across);
		hand = qbi::cvar_hget (G->cvarh_vr_proj_inherit_rocket_hand);
	}
	else if (xKind == qk::VR_PROJK_LOBBED)
	{
		along = qbi::cvar_hget (G->cvarh_vr_proj_inherit_lobbed_along);
		across = qbi::cvar_hget (G->cvarh_vr_proj_inherit_lobbed_across);
		hand = qbi::cvar_hget (G->cvarh_vr_proj_inherit_lobbed_hand);
	}
	else if (xKind == qk::VR_PROJK_SPRAY)
	{
		along = qbi::cvar_hget (G->cvarh_vr_proj_inherit_spray_along);
		across = qbi::cvar_hget (G->cvarh_vr_proj_inherit_spray_across);
		hand = qbi::cvar_hget (G->cvarh_vr_proj_inherit_spray_hand);
	}
	glm::vec3 aim = qc::VRGetWeaponFireRotFwd (self, xHand);
	glm::vec3 vAlong = aim * qdot (self->velocity, aim);
	glm::vec3 out = (vAlong * qbi::max_ (0.0f, along)) + ((self->velocity - vAlong) * qbi::max_ (0.0f, across));
	if (qc::VR_HandMotionTracked (self, xHand) != 0.0f)
	{
		glm::vec3 v3 = (self->handvel * float (xHand != qk::cVR_OffHand)) +
		               (self->offhandvel * float (xHand == qk::cVR_OffHand));
		float t4 = qc::VRMetersToUnits ();
		out = out + (v3 * (t4 * qbi::max_ (0.0f, hand)));
	}
	return out;
}

// weapons.qc:82
void updateAmmoCounter (Ent self, float xHand, float xAid)
{
	QCPP_VM ();
	const FnFrame frame (fnum::updateAmmoCounter);
	float ternary;
	// the hand empty on a weapon prop it drives (a gun stuck by its bayonet): the prop's
	if (qc::VR_PropFire_HudCounter (self, xHand) != 0.0f)
	{
		return;
	}
	// a grunt's shotgun, an enforcer's rifle: its clip (vr_enemyguns.qc)
	if (qc::VR_EnemyGun_Counter (self, xHand) != 0.0f)
	{
		return;
	}
	// the flare gun: its flares left (vr_flaregun.qc)
	if (qc::VR_FlareGun_Counter (self, xHand) != 0.0f)
	{
		return;
	}
	// A fuel tool (the chainsaw, the drill: one weapon id, 14): its fuel left, as its own frame shows it
	// (VR_Chainsaw_Frame: ceil of the tank in its clip). No pool feeds it, so this refresh (every pickup's) wrote 0 over
	// the 100 in hand until the next PlayerPostThink: a pickup made after it (a tossed backpack landing on the player)
	// showed 0 for a frame (small1213b; vr_scenario runall's SCNCOUNT read it as stale).
	if (qc::VRGetEntWeapon (self, xHand) == 14.0f)
	{
		qc::VRSetAmmoCounter (self, xHand, qbi::ceil (qc::VRGetWeaponClip (self, xHand)));
		qc::VRSetWeaponClipSize (self, xHand, 0.0f);
		return;
	}
	if (xAid == qk::AID_NONE)
	{
		qc::VRSetAmmoCounter (self, xHand, 0.0f);
		qc::VRSetWeaponClipSize (self, xHand, 0.0f);
		return;
	}
	qc::VRSetAmmoCounter (self, xHand, qc::VR_AmmoUtil_GetAmmoCountByAmmoId (self, xAid));
	if (qc::DW_LanceFedFromPouch (Ent (QI (qc::VRGetEntWeaponInst (self, xHand).bits ()))) != 0.0f)
	{
		ternary = 0.0f;
	}
	else
	{
		ternary = qc::VR_ClipSizeIn (self, xHand);
	}
	qc::VRSetWeaponClipSize (self, xHand, ternary);
}

// weapons.qc:131
float getCurrentAmmoCount (Ent self, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::getCurrentAmmoCount);
	float t8 = (self->weapon * (xHand != qk::cVR_OffHand)) + (self->weapon2 * (xHand == qk::cVR_OffHand));
	float ammoId = qc::WeaponIdToAmmoId (t8,
	                                     (self->weaponflags * (xHand != qk::cVR_OffHand)) +
	                                         (self->weaponflags2 * (xHand == qk::cVR_OffHand)));
	if (ammoId == qk::AID_NONE)
	{
		return 0.0f;
	}
	return qc::VR_AmmoUtil_GetAmmoCountByAmmoId (self, ammoId);
}

// weapons.qc:137
float getCurrentAmmoOrClip (Ent self, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::getCurrentAmmoOrClip);
	if (qc::VRIsWeaponReloadingEnabledFor (self, self, xHand) != 0.0f)
	{
		return qc::VRGetWeaponClip (self, xHand);
	}
	return qc::getCurrentAmmoCount (self, xHand);
}

// weapons.qc:149
void updateAmmoCounters (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::updateAmmoCounters);
	// (tutfix3: the ammo as the calls return it; the conversion read a stale OFS_RETURN)
	qc::updateAmmoCounter (self, qk::cVR_OffHand, qc::VRGetCurrentAmmo (self, qk::cVR_OffHand));
	qc::updateAmmoCounter (self, qk::cVR_MainHand, qc::VRGetCurrentAmmo (self, qk::cVR_MainHand));
}

// weapons.qc:155
void addAmmoAndUpdateCounter (Ent self, float, float xAid, float xValue)
{
	QCPP_VM ();
	const FnFrame frame (fnum::addAmmoAndUpdateCounter);
	qc::VR_AmmoUtil_AddAmmoCountByAmmoId (self, xAid, xValue);
	qc::updateAmmoCounters (self);
}

// weapons.qc:162
void delAmmoAndUpdateCounter (Ent self, float, float xAid, float xValue)
{
	QCPP_VM ();
	const FnFrame frame (fnum::delAmmoAndUpdateCounter);
	qc::VR_AmmoUtil_DelAmmoCountByAmmoId (self, xAid, xValue);
	qc::updateAmmoCounters (self);
}

// weapons.qc:174
float delAmmoOrClipAndUpdateCounter (Ent self, float xHand, float xAid, float xValue)
{
	QCPP_VM ();
	const FnFrame frame (fnum::delAmmoOrClipAndUpdateCounter);
	float clipped = qc::VRIsWeaponReloadingEnabledFor (self, self, xHand);
	float have = clipped != 0.0f ? qc::VRGetWeaponClip (self, xHand) : qc::VR_AmmoUtil_GetAmmoCountByAmmoId (self, xAid);
	if (have < xValue)
	{
		G->vr_clip_short = G->vr_clip_short + 1.0f;
		float t6 = (self->weapon * (xHand != qk::cVR_OffHand)) + (self->weapon2 * (xHand == qk::cVR_OffHand));
		bi::dprint (bi::sprintf (qstr::error_shot_refused_hand_g_weapon,
		                         xHand,
		                         t6,
		                         clipped != 0.0f ? qstr::clip.id () : qstr::reserve.id (),
		                         have,
		                         xValue));
		xValue = qbi::max_ (0.0f, have);
		if (xValue <= 0.0f)
		{
			return 0.0f;
		}
		if (clipped != 0.0f)
		{
			qc::VRSetWeaponClip (self, xHand, 0.0f);
			return 0.0f;
		}
		qc::delAmmoAndUpdateCounter (self, xHand, xAid, xValue);
		return 0.0f;
	}
	if (clipped != 0.0f)
	{
		qc::VRSetWeaponClip (self, xHand, have - xValue);
		return 1.0f;
	}
	qc::delAmmoAndUpdateCounter (self, xHand, xAid, xValue);
	return 1.0f;
}

// weapons.qc:208
float VR_WpnDmg (Ent xOwner, float xCvarh, float xStock)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_WpnDmg);
	if ((float)((int)E (xOwner)->flags & (int)qk::FL_CLIENT) || E (xOwner)->vr_ag)
	{
		return qbi::cvar_hget (xCvarh);
	}
	return xStock;
}

// weapons.qc:220
float VR_WpnDmgScale (Ent xOwner, float xCvarh, float xStock)
{
	const FnFrame frame (fnum::VR_WpnDmgScale);
	return qc::VR_WpnDmg (xOwner, xCvarh, xStock) / xStock;
}

// weapons.qc:226
float VRMeleeDmgQuadMult (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VRMeleeDmgQuadMult);
	if (self->super_damage_finished > G->time)
	{
		return qbi::cvar_hget (G->cvarh_vr_quad_melee_damage);
	}
	return 1.0f;
}

// weapons.qc:245
float VR_AG_WeaponBlowDmg (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_WeaponBlowDmg);
	float ternary_77501, ternary_77502;
	float w = self->weapon;
	float ternary = w == WID_SWORD ? qc::VR_SwordKind_DamageMult (self->weaponflags) : 1.0f;
	if (w == WID_FIST)
	{
		ternary_77501 = G->cvarh_vr_agrunt_melee_dmg_fist;
		// (w == WID_AXE || w == WID_CROWBAR || w == WID_SUPERAXE) ? cvarh_vr_agrunt_melee_dmg_axe :
	}
	else
	{
		if ((w == WID_AXE) || (w == WID_CROWBAR) || (w == 18.0f))
		{
			ternary_77502 = G->cvarh_vr_agrunt_melee_dmg_axe;
			// w == WID_SWORD ? cvarh_vr_agrunt_melee_dmg_sword :
		}
		else
		{
			ternary_77502 = w == 13.0f ? G->cvarh_vr_agrunt_melee_dmg_sword
			                           : (w == WID_MJOLNIR ? G->cvarh_vr_agrunt_melee_dmg_hammer
			                                               : (w == WID_CHAINSAW ? G->cvarh_vr_agrunt_melee_dmg_chainsaw
			                                                                    : G->cvarh_vr_agrunt_melee_dmg_gunbutt));
		}
		ternary_77501 = ternary_77502;
	}
	return ternary * qbi::cvar_hget (ternary_77501);
}

// weapons.qc:255
float VRMeleeDmg (Ent self, float xHand, float xBase)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VRMeleeDmg);
	xBase = xBase + qc::VR_HotBlade_Extra (self, xHand);
	if (!(!(!(float)((int)self->vrbits0 & (int)qk::QVR_VRBITS0_HANDSTRACKED))) || !self->ishuman)
	{
		float ternary = self->vr_ag != 0.0f ? qc::VR_AG_WeaponBlowDmg (self) : 20.0f;
		return ternary + qc::VR_HotBlade_Extra (self, xHand);
	}
	G->vr_mdmg_core = E (qc::VR_Blow (self, xHand))->mh_core;
	G->vr_mdmg_hand = xHand;
	float twoFist = qc::VR_HandTwoFisted (self, xHand) != 0.0f
	                    ? qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_flat_overhand_2h_damage))
	                    : 1.0f;
	float t3 = xBase * qc::VR_Blow_Strength (self, xHand);
	t3 = t3 * qc::VR_Blow_Counter (self, xHand);
	t3 = t3 * qc::VR_Blow_Exhaust (self, xHand);
	t3 = t3 * qc::VR_Weight_MeleeMult (self, xHand);
	t3 = t3 * qbi::cvar_hget (G->cvarh_vr_melee_dmg_multiplier);
	return (t3 * qc::VRMeleeDmgQuadMult (self)) * twoFist;
}

// weapons.qc:281
float VR_Corpse_BlowDamage (Ent self, float xHand, float xSpeed, float xThing)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Corpse_BlowDamage);
	float t4;
	float wid = (self->weapon * (xHand != qk::cVR_OffHand)) + (self->weapon2 * (xHand == qk::cVR_OffHand));
	// (a gun, anything else held swung)
	float base = qbi::cvar_hget (G->cvarh_vr_dmg_gun_bash);
	if (xThing == qk::VR_MTHING_FIST)
	{
		base = qbi::cvar_hget (G->cvarh_vr_dmg_fist);
	}
	else if (xThing == qk::VR_MTHING_SWORD && wid != 0.0f) // (no weapon: a carried blade's, as a carried club's below: bayonet7b)
	{
		t4 = 20.0f * qbi::cvar_hget (G->cvarh_vr_sword_damage_mult);
		base = t4 * qc::VR_SwordKind_DamageMult ((self->weaponflags * (xHand != qk::cVR_OffHand)) +
		                                         (self->weaponflags2 * (xHand == qk::cVR_OffHand)));
	}
	else if (xThing == qk::VR_MTHING_CROWBAR)
	{
		base = qbi::cvar_hget (G->cvarh_vr_crowbar_damage);
	}
	else if (xThing == qk::VR_MTHING_CLUB || xThing == 1.0f)
	{
		base = qbi::cvar_hget (G->cvarh_vr_walltorch_damage);
		// else if(wid == WID_AXE) { base = cvar_hget(cvarh_vr_dmg_axe) * AD_AxeScale(xHand); }
	}
	else
	{
		switch (qcpp_case (wid))
		{
			case 2:
				t4 = qbi::cvar_hget (G->cvarh_vr_dmg_axe);
				base = t4 * qc::AD_AxeScale (xHand);
				// else if(wid == WID_SUPERAXE) { base = cvar_hget(cvarh_vr_dmg_superaxe); }
				break;
			case 18:
				base = qbi::cvar_hget (G->cvarh_vr_dmg_superaxe);
				// else if(wid == WID_MJOLNIR) { base = cvar_hget(cvarh_vr_dmg_mjolnir); }
				break;
			case 3:
				base = qbi::cvar_hget (G->cvarh_vr_dmg_mjolnir);
				// else if(wid == WID_CHAINSAW) { base = cvar_hget(cvarh_vr_dmg_chainsaw_swing); }
				break;
			case 14:
				base = qbi::cvar_hget (G->cvarh_vr_dmg_chainsaw_swing);
				break;
		}
	}
	base = base + qc::VR_HotBlade_Extra (self, xHand);
	float need = qbi::max_ (0.100000001f, qbi::cvar_hget (G->cvarh_vr_melee_speed));
	// float s = VR_MELEE_WEAKEST + (1 - VR_MELEE_WEAKEST) * (xSpeed - need) / (need * (VR_MELEE_GOOD - 1));
	float s = qk::VR_MELEE_WEAKEST + ((0.5f * (xSpeed - need)) / need);
	s = qbi::min_ (qk::VR_MELEE_STRONGEST, qbi::max_ (qk::VR_MELEE_WEAKEST, s));
	t4 = base * s;
	t4 = t4 * qc::VR_Weight_MeleeMult (self, xHand);
	t4 = t4 * qbi::cvar_hget (G->cvarh_vr_melee_dmg_multiplier);
	return t4 * qc::VRMeleeDmgQuadMult (self);
}

// weapons.qc:303
float VRMeleeRange (Ent self, float v)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VRMeleeRange);
	float mult = 1.10000002f;
	if (self->super_damage_finished > G->time)
	{
		// Quad's extra reach (vr_quad_melee_range)
		mult = mult * qbi::cvar_hget (G->cvarh_vr_quad_melee_range);
	}
	if (!(!(!(float)((int)self->vrbits0 & (int)qk::QVR_VRBITS0_HANDSTRACKED))) || !self->ishuman)
	{
		mult = mult * 3.5f;
	}
	return (v * qbi::cvar_hget (G->cvarh_vr_melee_range_multiplier)) * mult;
}

// weapons.qc:322
void VRMeleeHaptic (Ent self, float hand, float power)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VRMeleeHaptic);
	if (!QI (self->ishuman))
	{
		return;
	}
	power = qbi::max_ (0.5f, power);
	float amplitude = qbi::min_ (1.0f, 0.349999994f + (0.25f * power));
	float xduration = qbi::min_ (0.899999976f, 0.25f + (0.150000006f * power));
	qc::VRGunHaptic (self, hand, xduration, 75.0f, amplitude);
}

// weapons.qc:336
void VRMeleeHapticByHand (Ent self, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VRMeleeHapticByHand);
	qc::VRMeleeHaptic (self, xHand, qc::VR_Blow_Strength (self, xHand));
}

// weapons.qc:341
float PositionalDamageFactor (float positionalDamageType)
{
	QCPP_VM ();
	const FnFrame frame (fnum::PositionalDamageFactor);
	// standard
	if (positionalDamageType == 0.0f)
	{
		return 1.0f;
	}
	// headshot
	if (positionalDamageType == 1.0f)
	{
		return qbi::cvar_hget (G->cvarh_vr_headshot_mult);
	}
	// extremities
	if (positionalDamageType == 2.0f)
	{
		return qbi::cvar_hget (G->cvarh_vr_limbshot_mult);
	}
	// legs
	if (positionalDamageType == 3.0f)
	{
		return qbi::cvar_hget (G->cvarh_vr_legshot_mult);
	}
	return 1.0f;
}

// weapons.qc:375
glm::vec3 VR_HeadSide (glm::vec3 xFacing)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_HeadSide);
	glm::vec3 s = glm::vec3 (0.0f, 0.0f, 0.0f);
	s.x = 0.0f - xFacing.y;
	s.y = xFacing.x;
	return s * G->xHeadLeft;
}

// weapons.qc:382
float PositionalHead (Ent xTarget)
{
	QCPP_VM ();
	const FnFrame frame (fnum::PositionalHead);
	int c = E (xTarget)->classname.id ();
	G->xHeadLeft = 0.0f;
	// (QVR: Dawn of the Machine's own models: vr_mg3_ogre.qc)
	float t0 = E (xTarget)->vr_mg3_mon;
	if (t0 != 0.0f)
	{
		F (OFS_RETURN) = qc::MG3_PositionalHead (xTarget);
	}
	if (t0 && F (OFS_RETURN))
	{
		return 1.0f;
	}
	// AD support: AD's monsters' heads (vr_ad_monsters.qc)
	if (E (xTarget)->vr_ad_mon != 0.0f)
	{
		return qc::VR_AD_PositionalHead (xTarget);
	}
	if (QCPP_SEQ (c, qstr::monster_army))
	{
		G->xHeadForward = 3.0f;
		G->xHeadUp = 23.0f;
		G->xHeadRadius = 7.19999981f;
		return 1.0f;
	}
	if (QCPP_SEQ (c, qstr::monster_ogre) || QCPP_SEQ (c, qstr::monster_ogre_marksman))
	{
		G->xHeadForward = 9.0f;
		G->xHeadUp = 33.0f;
		G->xHeadRadius = 10.0f;
		return 1.0f;
	}
	if (QCPP_SEQ (c, qstr::monster_enforcer))
	{
		G->xHeadForward = 2.0f;
		G->xHeadUp = 27.0f;
		G->xHeadRadius = 7.4000001f;
		return 1.0f;
	}
	if (QCPP_SEQ (c, qstr::monster_gremlin))
	{
		G->xHeadForward = 7.0f;
		G->xHeadUp = 12.0f;
		G->xHeadRadius = 6.4000001f;
		return 1.0f;
	}
	if (QCPP_SEQ (c, qstr::monster_hell_knight))
	{
		G->xHeadForward = 6.0f;
		G->xHeadUp = 33.0f;
		G->xHeadRadius = 7.19999981f;
		return 1.0f;
	}
	if (QCPP_SEQ (c, qstr::monster_knight))
	{
		G->xHeadForward = 4.0f;
		G->xHeadUp = 22.0f;
		G->xHeadRadius = 6.19999981f;
		return 1.0f;
	}
	if (QCPP_SEQ (c, qstr::monster_shambler))
	{
		G->xHeadForward = 14.0f;
		G->xHeadUp = 57.0f;
		G->xHeadRadius = 12.0f;
		return 1.0f;
	}
	if (QCPP_SEQ (c, qstr::monster_super_shambler))
	{
		G->xHeadForward = 30.0f;
		G->xHeadUp = 53.0f;
		G->xHeadRadius = 13.0f;
		return 1.0f;
	}
	if (QCPP_SEQ (c, qstr::monster_shalrath))
	{
		G->xHeadForward = 0.0f;
		G->xHeadUp = 45.0f;
		G->xHeadRadius = 8.0f;
		return 1.0f;
	}
	if (QCPP_SEQ (c, qstr::monster_zombie))
	{
		G->xHeadForward = 0.0f;
		G->xHeadUp = 22.0f;
		G->xHeadRadius = 6.0f;
		return 1.0f;
	}
	if (QCPP_SEQ (c, qstr::monster_wizard))
	{
		G->xHeadForward = 6.0f;
		G->xHeadUp = 25.0f;
		G->xHeadRadius = 7.0f;
		return 1.0f;
	}
	if (QCPP_SEQ (c, qstr::monster_mummy))
	{
		G->xHeadForward = 0.0f;
		G->xHeadUp = 30.0f;
		G->xHeadRadius = 6.5f;
		return 1.0f;
	}
	if (QCPP_SEQ (c, qstr::monster_demon1))
	{
		G->xHeadForward = 27.0f;
		G->xHeadUp = -5.0f;
		G->xHeadRadius = 8.0f;
		return 1.0f;
	}
	if (QCPP_SEQ (c, qstr::monster_scourge))
	{
		G->xHeadForward = 11.0f;
		G->xHeadUp = -9.0f;
		G->xHeadRadius = 8.0f;
		return 1.0f;
	}
	if (QCPP_SEQ (c, qstr::monster_dog))
	{
		G->xHeadForward = 23.0f;
		G->xHeadUp = 1.0f;
		G->xHeadRadius = 7.0f;
		return 1.0f;
	}
	if (QCPP_SEQ (c, qstr::player))
	{
		G->xHeadForward = 4.0f;
		G->xHeadUp = 23.0f;
		G->xHeadRadius = 7.19999981f;
		return 1.0f;
	}
	if (QCPP_SEQ (c, qstr::monster_lava_man) && E (xTarget)->mg3_lavaman)
	{
		G->xHeadForward = 31.0f;
		G->xHeadUp = 70.0f;
		G->xHeadRadius = 13.0f;
		return 1.0f;
	}
	if (QCPP_SEQ (c, qstr::monster_boss) && E (xTarget)->mg3_chthon)
	{
		G->xHeadForward = 80.0f;
		G->xHeadUp = 240.0f;
		G->xHeadRadius = 45.0f;
		return 1.0f;
	}
	return 0.0f;
}

// weapons.qc:424
glm::vec3 VR_HeadCentre (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_HeadCentre);
	float yaw = E (e)->angles.y * 0.0174532924f;
	glm::vec3 facing = glm::vec3 (0.0f, 0.0f, 0.0f);
	facing.x = qbi::cos (yaw);
	facing.y = qbi::sin (yaw);
	glm::vec3 v0 = E (e)->origin + (facing * G->xHeadForward);
	v0 = v0 + qc::VR_HeadSide (facing);
	return v0 + (glm::vec3 (0.0f, 0.0f, 1.0f) * G->xHeadUp);
}

// weapons.qc:434
float VR_HeadHolds (Ent e, glm::vec3 rest)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_HeadHolds);
	float t90 = qbi::vlen (rest - qc::VR_HeadCentre (e));
	return t90 < (G->xHeadRadius + qk::VR_HEAD_MARGIN);
}

// weapons.qc:441
float VR_HeadOnRay (Ent e, glm::vec3 xAt, glm::vec3 xDir)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_HeadOnRay);
	glm::vec3 head = qc::VR_HeadCentre (e);
	float t = qbi::max_ (0.0f, qdot (head - xAt, xDir));
	return qbi::vlen (head - (xAt + (xDir * t))) < G->xHeadRadius;
}

// weapons.qc:452
float VR_RegionPick (float inHead, float outLateral, float belowOrigin)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RegionPick);
	if (qbi::cvar_hget (G->cvarh_vr_hit_head_priority) != 0.0f)
	{
		if (inHead != 0.0f)
		{
			// return VR_REGION_HEAD; // headshot
			return 1.0f;
		}
		if (outLateral != 0.0f)
		{
			// return VR_REGION_ARM; // extremities
			return 2.0f;
		}
		if (belowOrigin != 0.0f)
		{
			// return VR_REGION_LEG; // legs
			return 3.0f;
		}
		// return VR_REGION_BODY; // standard
		return 0.0f;
	}
	if (outLateral != 0.0f)
	{
		// return VR_REGION_ARM; // extremities
		return 2.0f;
	}
	if (belowOrigin != 0.0f)
	{
		// return VR_REGION_LEG; // legs
		return 3.0f;
	}
	if (inHead != 0.0f)
	{
		// return VR_REGION_HEAD; // headshot
		return 1.0f;
	}
	// return VR_REGION_BODY; // standard
	return 0.0f;
}

// weapons.qc:493
float PositionalPointRegion (Ent xTarget, glm::vec3 rest, float part)
{
	QCPP_VM ();
	const FnFrame frame (fnum::PositionalPointRegion);
	// if(!PositionalHead(xTarget)) { return VR_REGION_NONE; }
	if (!QI (qc::PositionalHead (xTarget)))
	{
		return -1.0f;
	}
	float inHead = qc::VR_HeadHolds (xTarget, rest);
	// if(part != VR_REGION_NONE)
	if (part != -1.0f)
	{
		// return VR_RegionPick(inHead, part == VR_REGION_ARM, part == VR_REGION_LEG);
		return qc::VR_RegionPick (inHead, float (part == 2.0f), float (part == 3.0f));
	}
	float yaw = E (xTarget)->angles.y * 0.0174532924f;
	glm::vec3 side = glm::vec3 (0.0f, 0.0f, 0.0f);
	side.x = 0.0f - qbi::sin (yaw);
	side.y = qbi::cos (yaw);
	float lateral = qbi::fabs (qdot (rest - E (xTarget)->origin, side)) >
	                ((E (xTarget)->maxs.x - E (xTarget)->mins.x) * 0.349999994f);
	return qc::VR_RegionPick (inHead, lateral, float (rest.z < E (xTarget)->origin.z));
}

// weapons.qc:514
float PositionalRegion (Ent xTarget, glm::vec3 xEndpos, glm::vec3 xDirection)
{
	QCPP_VM ();
	const FnFrame frame (fnum::PositionalRegion);
	if (qbi::cvar_hget (G->cvarh_vr_positional_damage) != 0.0f && qc::VR_SelfShot_Head (xTarget, xEndpos))
	{
		// return VR_REGION_HEAD;
		return 1.0f;
	}
	if ((qbi::cvar_hget (G->cvarh_vr_positional_damage) == 0.0f) ||
	    (E (xTarget)->vr_gib && !(float)((int)E (xTarget)->flags & (int)qk::FL_CLIENT)) || !qc::PositionalHead (xTarget))
	{
		// return VR_REGION_NONE;
		return -1.0f;
	}
	glm::vec3 d = qbi::normalize (xDirection);
	if (qveq (d, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		// return VR_REGION_NONE;
		return -1.0f;
	}
	if (bi::hitmodel_target (xTarget) != 0.0f)
	{
		glm::vec3 rest = bi::hitmodel_rest (xTarget, xEndpos);
		return qc::PositionalPointRegion (xTarget, rest, bi::hitmodel_part (xTarget, xEndpos));
	}
	if ((float)((int)E (xTarget)->flags & (int)qk::FL_CLIENT) != 0.0f)
	{
		float part = bi::playerhitzone (xTarget, xEndpos, d);
		// if(part != VR_REGION_NONE)
		if (part != -1.0f)
		{
			return part;
		}
	}
	float inHead = qc::VR_HeadOnRay (xTarget, xEndpos, d);
	glm::vec3 dh = d;
	dh.z = 0.0f;
	float th = 0.0f;
	if (qbi::vlen (dh) > 0.00999999978f)
	{
		glm::vec3 toAxis = E (xTarget)->origin - xEndpos;
		toAxis.z = 0.0f;
		th = qbi::max_ (0.0f, qdot (toAxis, dh) / qdot (dh, dh));
	}
	glm::vec3 q = xEndpos + (d * th);
	glm::vec3 off = q - E (xTarget)->origin;
	off.z = 0.0f;
	float t0 = qbi::vlen (off) > ((E (xTarget)->maxs.x - E (xTarget)->mins.x) * 0.349999994f);
	return qc::VR_RegionPick (inHead, t0, float (q.z < E (xTarget)->origin.z));
}

// weapons.qc:582
float VR_Melee_Positional (Ent xTarget, glm::vec3 xTo, glm::vec3 xDir)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Melee_Positional);
	if (qbi::cvar_hget (G->cvarh_vr_positional_damage) == 0.0f)
	{
		return 1.0f;
	}
	float region = qc::PositionalRegion (xTarget, xTo, xDir);
	if (region < 0.0f)
	{
		return 1.0f;
	}
	qc::VR_Hit_SetZone (xTarget, region, xTo);
	return qc::PositionalDamageFactor (region);
}

// weapons.qc:602
float PositionalDamage (Ent self, Ent xTarget, glm::vec3 xEndpos, glm::vec3 xDirection)
{
	const FnFrame frame (fnum::PositionalDamage);
	float region = qc::PositionalRegion (xTarget, xEndpos, xDirection);
	// if(region == VR_REGION_HEAD)
	if (region == 1.0f)
	{
		qc::PositionalHeadshotFeedback (self, xTarget);
	}
	qc::VR_Hit_SetZone (xTarget, region, xEndpos);
	// (armour: the plate its line met first, vr_agarmor.qc)
	qc::VR_AgArmor_Shot (xTarget, xEndpos, xDirection);
	return qbi::max_ (0.0f, region);
}

// weapons.qc:619
void PositionalHeadshotFeedback (Ent self, Ent xTarget)
{
	QCPP_VM ();
	const FnFrame frame (fnum::PositionalHeadshotFeedback);
	// if(time == positionalHeadshotTime)
	if (G->time == G->positionalHeadshotTime)
	{
		return;
	}
	G->positionalHeadshotTime = G->time;
	int shooter = self.ofs ();
	if (QI (QCPP_SNE (E (shooter)->classname, qstr::player)))
	{
		shooter = self->owner.ofs ();
	}
	if (QCPP_SNE (E (shooter)->classname, qstr::player) && QCPP_SEQ (self->classname, qstr::hiplaser))
	{
		// a laser cannon's bolt: its owner is cleared as it touches (it may bounce back)
		shooter = self->lastvictim.ofs ();
	}
	if (QCPP_SNE (E (shooter)->classname, qstr::player) || (shooter == xTarget.ofs ()))
	{
		return;
	}
	// VR_SoundVaried(shooter, CHAN_AUTO, "vr/headshot.wav", ..., ATTN_NORM);
	// (each player's own volume, applied by his client: vr/vr_ownvolume_wire.hpp)
	qc::VR_SoundVaried (Ent (shooter),
	                    qk::CHAN_AUTO,
	                    qstr::vr_headshot_wav,
	                    qvr::ownvolume::headshotSent,
	                    qk::ATTN_NORM + qvr::ownvolume::mark);
	if (qbi::cvar_hget (G->cvarh_vr_debug_shots) != 0.0f)
	{
		bi::dprint (bi::sprintf (qstr::headshot_sound_s_by_s_nl, E (xTarget)->classname.bits (), self->classname.bits ()));
	}
}

// weapons.qc:658
void HIP_LaserTouch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::HIP_LaserTouch);
	[[maybe_unused]] float r;
	game::self ().set (&qfields::owner, G->world);
	QSETF (G->self, fld::cnt, 194567, E (G->self)->cnt + 1.0f);
	if (bi::pointcontents (E (G->self)->origin) == qk::CONTENT_SKY)
	{
		bi::remove (G->self);
		return;
	}
	glm::vec3 oldvel = qbi::normalize (E (G->self)->old_velocity);
	glm::vec3 spot1 = E (G->self)->origin - (16.0f * oldvel);
	glm::vec3 spot2 = E (G->self)->origin + (16.0f * oldvel);
	// see through other monsters
	qc::VR_TouchTrace (game::self (), spot1, spot2);
	game::self ().set (&qfields::origin, G->trace_endpos);
	// VR: a prop it hits pushed (vr_shot_push)
	qc::VR_ShotPush_Laser (G->other, E (G->self)->origin, oldvel);
	glm::vec3 org = E (G->self)->origin;
	if (E (G->other)->health != 0.0f)
	{
		if (E (G->self)->lastvictim == G->other)
		{
			game::self ().set (&qfields::dmg, E (G->self)->dmg / 2.0f);
		}
		qc::spawn_touchblood (game::self (), E (G->self)->dmg);
		bi::makeforward (E (G->self)->angles);
		glm::vec3 at = G->trace_ent == G->other ? G->trace_endpos : E (G->self)->origin;
		float posDmgType = qc::PositionalDamage (game::self (), G->other, at, G->v_forward);
		int t0 = QI (E (G->self)->dmg);
		float adjDmg = QF (t0) * qc::PositionalDamageFactor (posDmgType);
		qc::VR_Hit_BeginProjectile (at, oldvel);
		float pop = qc::VR_Decap_ProjArm (G->other, Ent (QI (E (G->self)->lastvictim.bits ())), at, oldvel, adjDmg, qk::QVR_PROJ_LASER);
		qc::T_Damage (G->other, G->self, Ent (QI (E (G->self)->lastvictim.bits ())), adjDmg);
		if (pop != 0.0f)
		{
			qc::VR_Decap_After (G->other);
		}
		qc::VR_Hit_End ();
	}
	else
	{
		if ((E (G->self)->cnt == 3.0f) || (qbi::random () < 0.150000006f))
		{
			qc::WriteByte (to::everyoneLossy (), qk::SVC_TEMPENTITY);
			qc::WriteByte (to::everyoneLossy (), TE_GUNSHOT);
			qc::WriteVec3 (to::everyoneLossy (), org);
			// (tests: vr_mg3_weapons_test.qc)
		}
		else
		{
			G->vr_laser_bounces = G->vr_laser_bounces + 1.0f;
			G->vr_laser_bounce_ratio = 0.899999976f;
			game::self ().set (&qfields::dmg, 0.899999976f * E (G->self)->dmg);
			game::self ().set (&qfields::velocity, oldvel + (2.0f * G->trace_plane_normal));
			QSETV (OFS_RETURN, qbi::normalize (E (G->self)->velocity));
			QSETV3 (G->self, fld::velocity, 194675, QV (OFS_RETURN));
			game::self ().set (&qfields::velocity, E (G->self)->speed * E (G->self)->velocity);
			game::self ().set (&qfields::old_velocity, E (G->self)->velocity);
			if ((float)((int)E (G->self)->flags & (int)qk::FL_ONGROUND) != 0.0f)
			{
				game::self ().set (&qfields::flags, E (G->self)->flags - qk::FL_ONGROUND);
			}
			r = qbi::random ();
			qc::sound (G->self, qk::CHAN_WEAPON, qstr::hipweap_laserric_wav, 1.0f, qk::ATTN_STATIC);
			return;
		}
	}
	G->vr_laser_stops = G->vr_laser_stops + 1.0f;
	if (qbi::cvar_hget (G->cvarh_developer) > 1.0f)
	{
		bi::dprint (bi::sprintf (qstr::laser_bolt_stopped_touch_g_on,
		                         E (G->self)->cnt,
		                         E (G->other)->classname.bits (),
		                         E (G->other)->health));
	}
	qc::sound (G->self, qk::CHAN_WEAPON, qstr::enforcer_enfstop_wav, 1.0f, qk::ATTN_STATIC);
	bi::remove (G->self);
}

// weapons.qc:736
void HIP_LaserThink (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::HIP_LaserThink);
	if (G->time > self->attack_finished)
	{
		bi::remove (self);
		return;
	}
	if ((float)((int)self->flags & (int)qk::FL_ONGROUND) != 0.0f)
	{
		self.set (&qfields::flags, self->flags - qk::FL_ONGROUND);
	}
	self.set (&qfields::velocity, self->old_velocity);
	self.set (&qfields::angles, bi::vectoangles (self->velocity));
	self.set (&qfields::nextthink, G->time + 0.100000001f);
}

// weapons.qc:764
glm::vec3 VR_ShotBackPoint (Ent self, float xHand, glm::vec3 xFrom, glm::vec3 xDir)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ShotBackPoint);
	glm::vec3 hand = (self->handpos * float (xHand != qk::cVR_OffHand)) +
	                 (self->offhandpos * float (xHand == qk::cVR_OffHand));
	float back = qdot (xFrom - hand, xDir);
	if (back <= 0.0f || qbi::vlen (xFrom - hand) > 96.0f)
	{
		return xFrom;
	}
	glm::vec3 at = xFrom - (xDir * back);
	bi::traceline (hand, at, 1.0f, self);
	if ((G->trace_fraction < 1.0f) || G->trace_startsolid)
	{
		return hand;
	}
	return at;
}

// weapons.qc:794
float VR_HitModelFlags (Ent xMissile)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_HitModelFlags);
	if (E (xMissile)->vr_hitclass < 0.0f)
	{
		return 0.0f;
	}
	return MOVE_HITMODEL + (1024.0f * E (xMissile)->vr_hitclass);
}

// weapons.qc:803
void VR_ShotPlace (Ent self, Ent xMissile, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ShotPlace);
	glm::vec3 at = E (xMissile)->origin;
	glm::vec3 from = qc::VR_ShotBackPoint (self, xHand, at, qc::VRForwardOf (qc::VRGetWeaponFireRot (self, xHand)));
	if (qveq (from, at))
	{
		return;
	}
	bi::traceline (from, at, qc::VR_HitModelFlags (xMissile), self);
	if (G->trace_fraction < 1.0f || (G->trace_startsolid && (G->trace_ent != G->world)))
	{
		bi::setorigin (xMissile, from);
		if ((G->trace_ent != G->world) && E (G->trace_ent)->takedamage)
		{
			xMissile.set (&qfields::vr_shot_to, at);
			xMissile.set (&qfields::vr_shot_time, G->time);
			xMissile.set (&qfields::vr_shot_next, G->vr_shot_pending);
			G->vr_shot_pending = xMissile;
		}
	}
}

// weapons.qc:827
void VR_ShotLaunched (Ent self, Ent xMissile, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ShotLaunched);
	qc::VR_DamageCredit_FromHand (xMissile, self, xHand);
	qc::VR_ShotPlace (self, xMissile, xHand);
	// (it may strike your own body: vr_selfshot.qc)
	qc::VR_SelfShot_Launched (self, xMissile, xHand);
}

// weapons.qc:837
void VR_ShotImpacts ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ShotImpacts);
	int player = G->self.ofs ();
	int oldOther = G->other.ofs ();
	int m = G->vr_shot_pending.ofs ();
	G->vr_shot_pending = G->world;
	while (frame.turn () && (m != G->world.ofs ()))
	{
		int next = E (m)->vr_shot_next.ofs ();
		Ent (m).set (&qfields::vr_shot_next, G->world);
		int t1 = E (m)->touch.num ();
		if ((E (m)->vr_shot_time == G->time) && QF (t1) && (E (m)->solid != qk::SOLID_NOT))
		{
			float t90 = qc::VR_HitModelFlags (Ent (m));
			bi::traceline (E (m)->origin, E (m)->vr_shot_to, t90, Ent (player));
			if (((G->trace_fraction < 1.0f) || G->trace_startsolid) && (G->trace_ent != G->world) &&
			    E (G->trace_ent)->takedamage && (E (G->trace_ent)->solid != qk::SOLID_NOT))
			{
				int target = G->trace_ent.ofs ();
				if (G->trace_fraction < 1.0f)
				{
					// just before it
					bi::setorigin (Ent (m), G->trace_endpos - (qbi::normalize (E (m)->vr_shot_to - E (m)->origin) * 0.25f));
				}
				G->self = Ent (m);
				G->other = Ent (target);
				QCALLD (E (G->self)->touch);
			}
		}
		m = next;
	}
	G->self = Ent (player);
	G->other = Ent (oldOther);
}

// weapons.qc:872
void VR_TouchTrace (Ent self, glm::vec3 xFrom, glm::vec3 xTo)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_TouchTrace);
	float t90 = qc::VR_HitModelFlags (self);
	bi::traceline (xFrom, xTo, (float)((int)t90 | (int)MOVE_HITGIBS), self);
	if ((G->trace_startsolid && (G->trace_ent != G->other)) && (G->trace_ent != G->world))
	{
		float t91 = qc::VR_HitModelFlags (self);
		bi::traceline (self->origin, xTo, (float)((int)t91 | (int)MOVE_HITGIBS), self);
	}
}

// weapons.qc:884
float VR_LaserBoltDamage (Ent self, float xLit)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_LaserBoltDamage);
	float t0;
	if (xLit != 0.0f)
	{
		t0 = 25.0f * qc::VR_WpnDmgScale (self, G->cvarh_vr_dmg_laser, 18.0f);
		return t0 * qc::MG3_LaserScale (1.0f);
	}
	t0 = qc::VR_WpnDmg (self, G->cvarh_vr_dmg_laser, 18.0f);
	return t0 * qc::MG3_LaserScale (0.0f);
}

// weapons.qc:893
Ent HIP_LaunchLaser (Ent self, glm::vec3 org, glm::vec3 vec, glm::vec3 extraVel, float light)
{
	QCPP_VM ();
	const FnFrame frame (fnum::HIP_LaunchLaser);
	qc::sound (self, qk::CHAN_WEAPON, qstr::hipweap_laserg_wav, 1.0f, qk::ATTN_NORM);
	// QVR: a monster's bent to its facing's aim cone (vr_aimcone.qc)
	vec = qc::VR_AimCone_Bend (self, qbi::normalize (vec), qk::VR_AIM_NARROW);
	int newmis = bi::spawn ().ofs ();
	Ent (newmis).set (&qfields::owner, self);
	qc::VR_AI_Tag (self, Ent (newmis));
	Ent (newmis).set (&qfields::classname, qstr::hiplaser);
	Ent (newmis).set (&qfields::lastvictim, self);
	Ent (newmis).set (&qfields::movetype, qk::MOVETYPE_FLYMISSILE);
	Ent (newmis).set (&qfields::solid, qk::SOLID_BBOX);
	if (light != 0.0f)
	{
		Ent (newmis).set (&qfields::effects, qk::EF_DIMLIGHT);
	}
	bi::setmodel (Ent (newmis), qstr::progs_lasrspik_mdl);
	bi::setsize (Ent (newmis), glm::vec3 (0.0f, 0.0f, 0.0f), glm::vec3 (0.0f, 0.0f, 0.0f));
	bi::setorigin (Ent (newmis), org);
	// The cannon also uses this speed on ricochets.
	Ent (newmis).set (&qfields::speed, 2100.0f);
	Ent (newmis).set (&qfields::dmg, qc::VR_LaserBoltDamage (self, 0.0f));
	glm::vec3 v0 = (vec * E (newmis)->speed) + extraVel;
	Ent (newmis).set (&qfields::velocity, v0);
	Ent (newmis).set (&qfields::old_velocity, E (newmis)->velocity);
	Ent (newmis).set (&qfields::angles, bi::vectoangles (E (newmis)->velocity));
	Ent (newmis).set (&qfields::avelocity, glm::vec3 (0.0f, 0.0f, 400.0f));
	Ent (newmis).set (&qfields::nextthink, G->time);
	Ent (newmis).set (&qfields::attack_finished, G->time + 5.0f);
	Ent (newmis).set (&qfields::think, game::Fn (fnum::HIP_LaserThink));
	Ent (newmis).set (&qfields::touch, game::Fn (fnum::HIP_LaserTouch));
	Ent (newmis).set (&qfields::count, 0.0f);
	return Ent (newmis);
}

// weapons.qc:936
void HIP_FireLaser (Ent self, float xHand, float stat)
{
	QCPP_VM ();
	const FnFrame frame (fnum::HIP_FireLaser);
	int newmis;
	if (!QI ((self->button0 * (xHand != qk::cVR_OffHand)) + (self->button3 * (xHand == qk::cVR_OffHand))))
	{
		qc::player_run (self, xHand);
		return;
	}
	if (qc::getCurrentAmmoOrClip (self, xHand) < 1.0f)
	{
		return;
	}
	qc::SuperDamageSound (self);
	self.set (&qfields::effects, (float)((int)self->effects | (int)qk::EF_MUZZLEFLASH));
	bi::makevectors (qc::VRGetWeaponFireRot (self, xHand));
	float ofs = 6.0f;
	glm::vec3 out = G->v_forward;
	out.z = 0.0f;
	out = qbi::normalize (out);
	glm::vec3 v4 = (self->muzzlepos * float (xHand != qk::cVR_OffHand)) +
	               (self->offmuzzlepos * float (xHand == qk::cVR_OffHand));
	glm::vec3 v3 = v4 + (-1.0f * G->v_up);
	glm::vec3 org = v3 + (2.0f * out);
	glm::vec3 dir = qc::VRGetWeaponFireRotFwd (self, xHand);
	float aofs = ofs * 0.150000006f;
	glm::vec3 extraVel = qc::vrProjectileVelocity (self, xHand, qk::VR_PROJK_FAST);
	if (stat == 0.0f)
	{
		qc::delAmmoOrClipAndUpdateCounter (self, xHand, qk::AID_CELLS, 1.0f);
		org = org + (aofs * G->v_right);
		newmis = qc::HIP_LaunchLaser (self, org, dir, extraVel, 0.0f).ofs ();
		// behind what the muzzle is inside (VR_ShotPlace)
		qc::VR_ShotLaunched (self, Ent (newmis), xHand);
		org = org - ((2.0f * aofs) * G->v_right);
		newmis = qc::HIP_LaunchLaser (self, org, dir, extraVel, 0.0f).ofs ();
		// behind what the muzzle is inside (VR_ShotPlace)
		qc::VR_ShotLaunched (self, Ent (newmis), xHand);
	}
	else if (stat == 1.0f)
	{
		qc::delAmmoOrClipAndUpdateCounter (self, xHand, qk::AID_CELLS, 1.0f);
		org = org + (ofs * (G->v_up * 0.400000006f));
		if (qbi::random () < 0.100000001f)
		{
			newmis = qc::HIP_LaunchLaser (self, org, dir, extraVel, 1.0f).ofs ();
			// behind what the muzzle is inside (VR_ShotPlace)
			qc::VR_ShotLaunched (self, Ent (newmis), xHand);
			Ent (newmis).set (&qfields::dmg, qc::VR_LaserBoltDamage (self, 1.0f));
		}
		else
		{
			newmis = qc::HIP_LaunchLaser (self, org, dir, extraVel, 0.0f).ofs ();
			// behind what the muzzle is inside (VR_ShotPlace)
			qc::VR_ShotLaunched (self, Ent (newmis), xHand);
		}
	}
	QSETF (self, fld::punchangle_x, 195125, -1.0f);
	// VR: its drawn kick and muzzle flash (vr_weaponfx.cpp)
	qc::VR_WeaponFired (self, xHand);
	qc::VRGunHaptic (self, xHand, 0.0500000007f, 150.0f, 1.0f);
	bi::particle2 ((self->muzzlepos * float (xHand != qk::cVR_OffHand)) +
	                   (self->offmuzzlepos * float (xHand == qk::cVR_OffHand)),
	               glm::vec3 (0.0f, 0.0f, 0.0f),
	               qk::QVR_PARTICLE_PRESET_GUNSMOKE,
	               1.0f);
}

// weapons.qc:1013
void HIP_HammerDamage (glm::vec3 p1, glm::vec3 p2, Ent from, float damage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::HIP_HammerDamage);
	glm::vec3 f = p2 - p1;
	qbi::normalize (f);
	f.x = 0.0f - f.y;
	f.y = f.x;
	f.z = 0.0f;
	f = f * 16.0f;
	int e2 = G->world.ofs ();
	int e1 = G->world.ofs ();
	bi::traceline (p1, p2, MOVE_HITMODEL, G->self);
	if (E (G->trace_ent)->takedamage && !E (G->trace_ent)->wetsuit_finished)
	{
		bi::particle (G->trace_endpos, glm::vec3 (0.0f, 0.0f, 100.0f), 225.0f, damage * 4.0f);
		qc::T_Damage (G->trace_ent, from, from, damage);
		if (QCPP_SEQ (E (G->self)->classname, qstr::player))
		{
			if (QCPP_SEQ (E (G->other)->classname, qstr::player))
			{
				QSETF (G->trace_ent, fld::velocity_z, 195186, E (G->trace_ent)->velocity.z + 400.0f);
			}
		}
	}
	e1 = G->trace_ent.ofs ();
	bi::traceline (p1 + f, p2 + f, MOVE_HITMODEL, G->self);
	if ((G->trace_ent.ofs () != e1) && E (G->trace_ent)->takedamage && !E (G->trace_ent)->wetsuit_finished)
	{
		bi::particle (G->trace_endpos, glm::vec3 (0.0f, 0.0f, 100.0f), 225.0f, damage * 4.0f);
		qc::T_Damage (G->trace_ent, from, from, damage);
	}
	e2 = G->trace_ent.ofs ();
	bi::traceline (p1 - f, p2 - f, MOVE_HITMODEL, G->self);
	if ((G->trace_ent.ofs () != e1) && (G->trace_ent.ofs () != e2) && E (G->trace_ent)->takedamage &&
	    !E (G->trace_ent)->wetsuit_finished)
	{
		bi::particle (G->trace_endpos, glm::vec3 (0.0f, 0.0f, 100.0f), 225.0f, damage * 4.0f);
		qc::T_Damage (G->trace_ent, from, from, damage);
	}
}

// weapons.qc:1061
void LightningParticles (glm::vec3 vStart, glm::vec3 vEnd)
{
	QCPP_VM ();
	const FnFrame frame (fnum::LightningParticles);
	bi::particle2 (vStart, glm::vec3 (0.0f, 0.0f, 0.0f), qk::QVR_PARTICLE_PRESET_LIGHTNING, 20.0f);
	bi::particle2 (vStart, glm::vec3 (0.0f, 0.0f, 0.0f), qk::QVR_PARTICLE_PRESET_SMOKE, 1.0f);
	bi::particle2 (vStart, glm::vec3 (0.0f, 0.0f, 0.0f), qk::QVR_PARTICLE_PRESET_SPARKS, 4.0f);
	bi::particle2 (vEnd, glm::vec3 (0.0f, 0.0f, 0.0f), qk::QVR_PARTICLE_PRESET_LIGHTNING, 60.0f);
	bi::particle2 (vEnd, glm::vec3 (0.0f, 0.0f, 0.0f), qk::QVR_PARTICLE_PRESET_SMOKE, 1.0f);
	bi::particle2 (vEnd, glm::vec3 (0.0f, 0.0f, 0.0f), qk::QVR_PARTICLE_PRESET_SPARKS, 12.0f);
}

// weapons.qc:1072
void HIP_LightningThink ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::HIP_LightningThink);
	int t1 = I (80845); // (read before written on a path: the VM's slot)
	int head;
	glm::vec3 org;
	if (G->time > E (G->self)->delay)
	{
		if (E (G->self)->enemy != G->world)
		{
			Ent (E (G->self)->enemy).set (&qfields::struck_by_mjolnir, 0.0f);
		}
		bi::remove (G->self);
		return;
	}
	float oldstate = E (G->self)->state;
	if (E (G->self)->state == 0.0f)
	{
		game::self ().set (&qfields::enemy, G->world);
		int selected = G->world.ofs ();
		float cur_dist = E (G->self)->distance;
		RadiusList inRange (E (E (G->self)->owner)->origin, E (G->self)->distance);
		head = inRange.next ();
		while (frame.turn () && head)
		{
			float t0 = !(float)((int)E (head)->flags & (int)qk::FL_NOTARGET);
			if (QI (t0))
			{
				t1 = QI ((float)((int)E (head)->flags & (int)qk::FL_MONSTER));
				float t2 = QF (t1) != 0.0f;
				if (!QI (t2))
				{
					t2 = (float)((int)E (head)->flags & (int)qk::FL_CLIENT);
				}
				t1 = QI (QF (t1) || t2);
			}
			if (t0 && QF (t1))
			{
				t0 = qc::visible (game::self (), Ent (head));
				t1 = QI ((t0 != 0.0f) && (head != E (E (G->self)->owner)->owner.ofs ()));
				t0 = t0 && QF (t1);
				if (QI (t0))
				{
					t1 = QI (E (head)->health > 0.0f);
				}
				if (t0 && QF (t1))
				{
					float head_dist = qbi::vlen (E (head)->origin - E (E (G->self)->lastvictim)->origin);
					t0 = head_dist < cur_dist;
					if (QI (t0))
					{
						t1 = QI (E (head)->struck_by_mjolnir == 0.0f);
					}
					if (t0 && QF (t1))
					{
						selected = head;
						cur_dist = head_dist;
					}
				}
			}
			head = inRange.next ();
		}
		if (selected != G->world.ofs ())
		{
			game::self ().set (&qfields::state, 1.0f);
			game::self ().set (&qfields::enemy, Ent (selected));
			Ent (E (G->self)->enemy).set (&qfields::struck_by_mjolnir, 1.0f);
		}
		else
		{
			bi::makevectors (E (G->self)->v_angle);
			org = E (E (G->self)->owner)->origin;
			glm::vec3 end = org + (G->v_forward * 200.0f);
			end = end + (((400.0f * qbi::random ()) - 200.0f) * G->v_right);
			bi::traceline (org, end, 1.0f, G->self);
			qc::WriteByte (to::everyoneLossy (), qk::SVC_TEMPENTITY);
			qc::WriteByte (to::everyoneLossy (), TE_LIGHTNING2);
			qc::WriteEntity (to::everyoneLossy (), G->self);
			// WriteByte(MSG_BROADCAST, 0); /* disambiguator ./
			qc::WriteByte (to::everyoneLossy (), 0.0f);
			qc::WriteVec3 (to::everyoneLossy (), org);
			qc::WriteVec3 (to::everyoneLossy (), G->trace_endpos);
			qc::LightningParticles (org, G->trace_endpos);
			// VR: an arc over water electrifies it
			qc::VR_LGWater_ZapBelow (G->trace_endpos);
			game::self ().set (&qfields::nextthink, G->time + 0.100000001f);
			return;
		}
	}
	org = E (E (G->self)->lastvictim)->origin;
	glm::vec3 dst = E (E (G->self)->enemy)->absmin +
	                (0.25f * (E (E (G->self)->enemy)->absmax - E (E (G->self)->enemy)->absmin));
	dst = dst + ((qbi::random () * 0.5f) * (E (E (G->self)->enemy)->absmax - E (E (G->self)->enemy)->absmin));
	bi::traceline (org, dst, 1.0f, E (E (G->self)->owner)->owner);
	if ((G->trace_fraction != 1.0f) || (E (E (G->self)->enemy)->health <= 0.0f))
	{
		Ent (E (G->self)->enemy).set (&qfields::struck_by_mjolnir, 0.0f);
		game::self ().set (&qfields::state, 0.0f);
		game::self ().set (&qfields::nextthink, G->time + 0.100000001f);
		return;
	}
	qc::WriteByte (to::everyoneLossy (), qk::SVC_TEMPENTITY);
	qc::WriteByte (to::everyoneLossy (), TE_LIGHTNING2);
	qc::WriteEntity (to::everyoneLossy (), G->self);
	// WriteByte(MSG_BROADCAST, 0); /* disambiguator ./
	qc::WriteByte (to::everyoneLossy (), 0.0f);
	qc::WriteVec3 (to::everyoneLossy (), org);
	qc::WriteVec3 (to::everyoneLossy (), G->trace_endpos);
	qc::LightningParticles (org, G->trace_endpos);
	// VR: an arc into water (at what wades there)
	qc::VR_LGWater_Zap (org, G->trace_endpos);
	glm::vec3 vec = qbi::normalize (E (E (G->self)->enemy)->origin - E (E (G->self)->owner)->origin);
	float dot = qdot (vec, E (E (G->self)->owner)->movedir);
	head = G->self.ofs ();
	G->self = E (E (G->self)->owner)->owner;
	// (self: the player now)
	float dam = qc::VR_WpnDmg (G->self, G->cvarh_vr_dmg_mjolnir_lightning, 80.0f);
	if (oldstate != 0.0f)
	{
		dam = dam * 0.375f;
	}
	qc::VR_Hit_Begin (qk::QVR_HITKIND_SHOT, -1.0f, G->trace_endpos, qbi::normalize (G->trace_endpos - org));
	G->hit_weapon = qstr::mjolnir_s_lightning;
	if (dot > 0.300000012f)
	{
		qc::HIP_HammerDamage (org, G->trace_endpos, G->self, dam);
	}
	else
	{
		qc::HIP_HammerDamage (org, G->trace_endpos, G->self, dam * 0.5f);
	}
	qc::VR_Hit_End ();
	G->self = Ent (head);
	game::self ().set (&qfields::nextthink, G->time + 0.200000003f);
}

// weapons.qc:1189
void HIP_SpawnMjolnirLightning (Ent self, Ent prev, Ent own, float dst)
{
	QCPP_VM ();
	const FnFrame frame (fnum::HIP_SpawnMjolnirLightning);
	int light = bi::spawn ().ofs ();
	Ent (light).set (&qfields::delay, G->time + 0.800000012f);
	Ent (light).set (&qfields::state, 0.0f);
	Ent (light).set (&qfields::lastvictim, prev);
	Ent (light).set (&qfields::distance, dst);
	Ent (light).set (&qfields::owner, own);
	// (the chain's credit: its base's)
	qc::VR_DamageCredit_Inherit (Ent (light), own);
	Ent (light).set (&qfields::v_angle, self->angles);
	QSETF (light, fld::v_angle, 195532, 0.0f);
	QSETF (light, fld::v_angle_z, 195534, 0.0f);
	Ent (light).set (&qfields::origin, E (own)->origin);
	Ent (light).set (&qfields::think, game::Fn (fnum::HIP_LightningThink));
	Ent (light).set (&qfields::nextthink, G->time);
}

// weapons.qc:1209
void HIP_SpawnMjolnirBase (Ent self, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::HIP_SpawnMjolnirBase);
	int light = bi::spawn ().ofs ();
	Ent (light).set (&qfields::origin, G->trace_endpos);
	Ent (light).set (&qfields::flags, 0.0f);
	Ent (light).set (&qfields::owner, self);
	qc::VR_DamageCredit_FromHand (Ent (light), self, xHand);
	Ent (light).set (&qfields::struck_by_mjolnir, 1.0f);
	Ent (light).set (&qfields::think, game::Fn (fnum::SUB_Remove));
	Ent (light).set (&qfields::nextthink, G->time + 1.0f);
	qc::sound (Ent (light), qk::CHAN_AUTO, qstr::hipweap_mjolslap_wav, 1.0f, qk::ATTN_NORM);
	qc::sound (Ent (light), qk::CHAN_WEAPON, qstr::hipweap_mjolhit_wav, 1.0f, qk::ATTN_NORM);
	bi::makevectors (self->v_angle);
	Ent (light).set (&qfields::movedir, G->v_forward);
	qc::HIP_SpawnMjolnirLightning (self, Ent (light), Ent (light), 350.0f);
	qc::HIP_SpawnMjolnirLightning (self, Ent (light), Ent (light), 350.0f);
	qc::HIP_SpawnMjolnirLightning (self, Ent (light), Ent (light), 350.0f);
	qc::HIP_SpawnMjolnirLightning (self, Ent (light), Ent (light), 350.0f);
}

// weapons.qc:1238
void HIP_FireMjolnirLightning (float xHand, glm::vec3 xAt)
{
	QCPP_VM ();
	const FnFrame frame (fnum::HIP_FireMjolnirLightning);
	float t0 = qbi::cvar_hget (G->cvarh_vr_lg_water);
	if (t0 != 0.0f)
	{
		F (OFS_RETURN) = qc::VR_LGWater_ShockAt (xHand, xAt, 15.0f, qk::IT_MJOLNIR);
	}
	if (t0 && F (OFS_RETURN))
	{
		return;
	}
	if (E (G->self)->waterlevel > 1.0f)
	{
		float cells = E (G->self)->ammo_cells;
		game::self ().set (&qfields::ammo_cells, 0.0f);
		G->discharged = 1.0f;
		// (the discharge's inflictor: the player)
		qc::VR_DamageCredit_FromHand (G->self, G->self, xHand);
		qc::T_RadiusDamage (G->self, G->self, 35.0f * cells, G->world);
		G->discharged = 0.0f;
		qc::W_SetCurrentAmmo (game::self ());
		return;
	}
	qc::delAmmoOrClipAndUpdateCounter (game::self (), xHand, qk::AID_CELLS, 15.0f);
	// VR: struck just over water: its surface electrified
	qc::VR_LGWater_ZapBelow (xAt);
	qc::HIP_SpawnMjolnirBase (game::self (), xHand);
}

// weapons.qc:1270
void VRMeleeHitAt (glm::vec3 xDir)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VRMeleeHitAt);
	if (G->hit_kind == qk::QVR_HITKIND_MELEE)
	{
		qc::VR_Hit_At (G->trace_endpos, xDir);
	}
}

// weapons.qc:1281
float VRMeleeTraceHit (glm::vec3 xAt, float xAnything)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VRMeleeTraceHit);
	if (((G->trace_fraction == 1.0f) && G->trace_startsolid) && (G->trace_ent != G->world) && E (G->trace_ent)->takedamage)
	{
		G->trace_fraction = 0.0f;
		G->trace_endpos = xAt;
		return 1.0f;
	}
	return (G->trace_fraction != 1.0f) && (xAnything || E (G->trace_ent)->takedamage);
}

// weapons.qc:1296
float VRDoMeleeAttackTracelineFor (Ent self, float xHand, float xRange, float xMuzzleRange)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VRDoMeleeAttackTracelineFor);
	if (!(!(float)((int)self->vrbits0 & (int)qk::QVR_VRBITS0_HANDSTRACKED)) && self->ishuman)
	{
		if (!QI (qc::VR_Blow_Contact (self, xHand)))
		{
			return 0.0f;
		}
		qc::VRMeleeHitAt (G->v_forward);
		return 1.0f;
	}
	float range = qc::VRMeleeRange (self, xRange);
	float muzzleRange = qc::VRMeleeRange (self, xRange + xMuzzleRange);
	glm::vec3 handPos = (self->handpos * float (xHand != qk::cVR_OffHand)) +
	                    (self->offhandpos * float (xHand == qk::cVR_OffHand));
	glm::vec3 muzzlePos = (self->muzzlepos * float (xHand != qk::cVR_OffHand)) +
	                      (self->offmuzzlepos * float (xHand == qk::cVR_OffHand));
	glm::vec3 dir = qbi::normalize (
	    (self->handvel * float (xHand != qk::cVR_OffHand)) + (self->offhandvel * float (xHand == qk::cVR_OffHand)));
	if (qveq (dir, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		bi::makevectors (
		    (self->handrot * float (xHand != qk::cVR_OffHand)) + (self->offhandrot * float (xHand == qk::cVR_OffHand)));
		dir = G->v_forward;
	}
	float passes = 2.0f;
	if (dir.z < -0.349999994f)
	{
		passes = 1.0f;
	}
	float anything = 0.0f;
	while (frame.turn () && (anything < passes))
	{
		bi::traceline (handPos - (dir * 6.0f), handPos + (dir * range), qk::MOVE_HITMODEL_MELEE, self);
		if (qc::VRMeleeTraceHit (handPos, anything) != 0.0f)
		{
			G->v_forward = dir;
			qc::VRMeleeHitAt (dir);
			return 1.0f;
		}
		bi::traceline (muzzlePos - (dir * 6.0f), muzzlePos + (dir * muzzleRange), qk::MOVE_HITMODEL_MELEE, self);
		if (qc::VRMeleeTraceHit (muzzlePos, anything) != 0.0f)
		{
			G->v_forward = dir;
			qc::VRMeleeHitAt (dir);
			return 1.0f;
		}
		anything = anything + 1.0f;
	}
	G->v_forward = dir;
	return 0.0f;
}

// weapons.qc:1351
void HIP_FireMjolnir (float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::HIP_FireMjolnir);
	F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_dmg_mjolnir);
	float xdmg = qc::VRMeleeDmg (game::self (), xHand, F (OFS_RETURN));
	if (!QI (qc::VRDoMeleeAttackTracelineFor (game::self (), xHand, 22.0f, 12.0f)))
	{
		return;
	}
	glm::vec3 org = G->trace_endpos - (G->v_forward * 4.0f);
	if (E (G->trace_ent)->takedamage != 0.0f)
	{
		qc::VRMeleeHapticByHand (game::self (), xHand);
		float t5 = E (G->self)->offhand_attack_finished * (xHand == qk::cVR_OffHand);
		if ((G->time >= ((E (G->self)->attack_finished * (xHand != qk::cVR_OffHand)) + t5)) &&
		    (E (G->self)->ammo_cells >= 15.0f))
		{
			qc::HIP_FireMjolnirLightning (xHand, org);
			qc::VRSetAttackFinished (game::self (), xHand, G->time + 0.5f);
		}
		if (QCPP_SEQ (E (G->trace_ent)->classname, qstr::monster_zombie))
		{
			xdmg = xdmg * 1.25f;
		}
		G->trace_ent.set (&qfields::axhitme, 1.0f);
		// (T_Damage may trace: an explosive box blowing up)
		int victim = G->trace_ent.ofs ();
		qc::VR_HitBlood (G->trace_ent, org, G->v_forward, xdmg);
		qc::T_Damage_VRMelee (G->trace_ent, G->self, G->self, xdmg);
		if (!(G->vr_melee_blunt != 0.0f))
		{
			F (OFS_RETURN) = qc::VR_Hit_Metal (Ent (victim));
		}
		if ((G->vr_melee_blunt || F (OFS_RETURN)) &&
		    (((E (G->self)->melee_hit_sound_played * (xHand != qk::cVR_OffHand)) +
		      (E (G->self)->offhand_melee_hit_sound_played * (xHand == qk::cVR_OffHand))) == 0.0f))
		{
			// the head's hit has none
			float t11 = (xHand != qk::cVR_OffHand) + (qk::CHAN_WEAPON2 * (xHand == qk::cVR_OffHand));
			int t90 = qc::VR_Melee_HitSoundOn (game::self (), Ent (victim), qstr::empty, 0.0f).id ();
			qc::VR_SoundVaried (G->self, t11, Str (t90), 1.0f, qk::ATTN_NORM);
		}
		qc::VRSetMeleeHitSoundPlayed (game::self (), xHand, 1.0f);
		return;
	}
	if (G->trace_fraction != 1.0f)
	{
		// a hammer's dent (vr_decal_melee)
		qc::VR_Melee_WallMark (game::self (), xHand, xdmg, 1.0f);
		float t15 = E (G->self)->offhand_attack_finished * (xHand == qk::cVR_OffHand);
		if ((G->time >= ((E (G->self)->attack_finished * (xHand != qk::cVR_OffHand)) + t15)) &&
		    (E (G->self)->ammo_cells >= 15.0f))
		{
			qc::HIP_FireMjolnirLightning (xHand, org);
			qc::VRSetAttackFinished (game::self (), xHand, G->time + 0.5f);
		}
		if (!(((E (G->self)->melee_hit_sound_played * (xHand != qk::cVR_OffHand)) +
		       (E (G->self)->offhand_melee_hit_sound_played * (xHand == qk::cVR_OffHand))) == 0.0f))
		{
			return;
		}
		qc::VRMeleeHapticByHand (game::self (), xHand);
		qc::sound (G->self,
		           (xHand != qk::cVR_OffHand) + (qk::CHAN_WEAPON2 * (xHand == qk::cVR_OffHand)),
		           qstr::hipweap_mjoltink_wav,
		           1.0f,
		           qk::ATTN_NORM);
		qc::BroadcastGunshotEffect (org);
		qc::VRSetMeleeHitSoundPlayed (game::self (), xHand, 1.0f);
		return;
	}
	if (((E (G->self)->melee_hit_sound_played * (xHand != qk::cVR_OffHand)) +
	     (E (G->self)->offhand_melee_hit_sound_played * (xHand == qk::cVR_OffHand))) == 0.0f)
	{
		qc::VRMeleeHapticByHand (game::self (), xHand);
		qc::VR_SoundVaried (G->self,
		                    (xHand != qk::cVR_OffHand) + (qk::CHAN_WEAPON2 * (xHand == qk::cVR_OffHand)),
		                    qstr::knight_sword1_wav,
		                    1.0f,
		                    qk::ATTN_NORM);
		qc::VRSetMeleeHitSoundPlayed (game::self (), xHand, 1.0f);
	}
}

// weapons.qc:1420
void W_Precache ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::W_Precache);
	// new rocket explosion
	bi::precache_sound (qstr::weapons_r_exp3_wav);
	// spike gun
	bi::precache_sound (qstr::weapons_rocket1i_wav);
	bi::precache_sound (qstr::weapons_sgun1_wav);
	// player shotgun
	bi::precache_sound (qstr::weapons_guncock_wav);
	// ricochet (used in c code)
	bi::precache_sound (qstr::weapons_ric1_wav);
	// ricochet (used in c code)
	bi::precache_sound (qstr::weapons_ric2_wav);
	// ricochet (used in c code)
	bi::precache_sound (qstr::weapons_ric3_wav);
	// super spikes
	bi::precache_sound (qstr::weapons_spike2_wav);
	// spikes tink (used in c code)
	bi::precache_sound (qstr::weapons_tink1_wav);
	// grenade launcher
	bi::precache_sound (qstr::weapons_grenade_wav);
	// grenade bounce
	bi::precache_sound (qstr::weapons_bounce_wav);
	// super shotgun
	bi::precache_sound (qstr::weapons_shotgn2_wav);
	// gun melee
	bi::precache_sound (qstr::knight_sword1_wav);
	// laser cannon
	bi::precache_sound (qstr::enforcer_enfstop_wav);
	// laser cannon
	bi::precache_sound (qstr::hipweap_laserg_wav);
	// laser cannon ricochet
	bi::precache_sound (qstr::hipweap_laserric_wav);
	// proximity bomb
	bi::precache_sound (qstr::hipweap_proxwarn_wav);
	// proximity bomb
	bi::precache_sound (qstr::hipweap_proxbomb_wav);
	// mjolnir
	bi::precache_sound (qstr::hipweap_mjolhit_wav);
	// mjolnir
	bi::precache_sound (qstr::hipweap_mjolslap_wav);
	// mjolnir
	bi::precache_sound (qstr::hipweap_mjoltink_wav);
	bi::precache_sound (qstr::weapons_chain1_wav);
	bi::precache_sound (qstr::pendulum_hit_wav);
	// the reel winding in (vr_grapple.qc)
	bi::precache_sound (qstr::vr_grapple_reel_wav);
	// the unreel paying out (vr_grapple.qc)
	bi::precache_sound (qstr::vr_grapple_unreel_wav);
	// the rope snapping taut
	bi::precache_sound (qstr::vr_grapple_taut_wav);
	// lava nail gun cooldown
	if (qc::VR_Has (qstr::sound_lavagun_snail_wav) != 0.0f)
	{
		bi::precache_sound (qstr::lavagun_snail_wav);
	}
	bi::precache_sound (qstr::knight_sword1_wav);
	bi::precache_sound (qstr::knight_sword2_wav);
	bi::precache_sound (qstr::weapons_holster0_wav);
	bi::precache_sound (qstr::weapons_holster1_wav);
	// (a magnetic holster bound, unbound: vr_magholster.qc)
	bi::precache_sound (qstr::vr_flashlight_attach_wav);
	bi::precache_sound (qstr::vr_flashlight_detach_wav);
	// (a bound weapon reeled home, drawn: vr_magholster.qc)
	bi::precache_sound (qstr::vr_magholster_zip_wav);
	bi::precache_sound (qstr::vr_magholster_draw_wav);
	// incandescent blades (vr_hotblade.qc)
	bi::precache_sound (qstr::vr_blade_sizzle_wav);
	bi::precache_sound (qstr::vr_blade_hot_wav);
	bi::precache_sound (qstr::vr_blade_quench_wav);
}

// weapons.qc:1472
void W_FireAxe (float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::W_FireAxe);
	float bleed = 0.0f;
	// AD support: the Shadow Axe (vr_ad_bridge.qc)
	float t0 = qbi::cvar_hget (G->cvarh_vr_dmg_axe);
	t0 = t0 * qc::AD_AxeScale (xHand);
	float xdmg = qc::VRMeleeDmg (game::self (), xHand, t0);
	if (qc::VR_GameUtil_EnableHoneyExtensions () != 0.0f)
	{
		// zombie = find(world, wad, ZOMBIE_ONGROUND);
		int zombie = bi::find (G->world, fld::wad, Str (G->ZOMBIE_ONGROUND_)).ofs ();
		while (frame.turn () && zombie)
		{
			if (QCPP_SEQ (E (zombie)->classname, qstr::monster_zombie))
			{
				float zombie_dist = qbi::vlen (E (G->self)->origin - E (zombie)->origin);
				if (zombie_dist <= 64.0f)
				{
					if (qc::infront (game::self (), Ent (zombie)) != 0.0f)
					{
						Ent (zombie).set (&qfields::wad, qstr::empty);
						qc::SpawnBloodSplash (E (zombie)->origin, 20.0f);
						Ent (zombie).set (&qfields::health, 0.0f);
						qc::Killed (Ent (zombie), G->self);
						bleed = 1.0f;
					}
					// zombie = find(zombie, wad, ZOMBIE_ONGROUND);
				}
			}
			zombie = bi::find (Ent (zombie), fld::wad, Str (G->ZOMBIE_ONGROUND_)).ofs ();
		}
	}
	if (!QI (qc::VRDoMeleeAttackTracelineFor (game::self (), xHand, 22.0f, 13.0f)))
	{
		return;
	}
	glm::vec3 org = G->trace_endpos - (G->v_forward * 4.0f);
	if (E (G->trace_ent)->takedamage != 0.0f)
	{
		G->trace_ent.set (&qfields::axhitme, 1.0f);
		// AD support: the Shadow Axe's mark, for AD's monsters (vr_ad_bridge.qc)
		qc::AD_AxeMark (xHand, G->trace_ent);
		// (T_Damage may trace: an explosive box blowing up)
		int victim = G->trace_ent.ofs ();
		qc::VR_DamageCredit_SetWeapon (G->self, WID_AXE);
		float blowWas = G->vr_melee_blowhand;
		if ((!blowWas && (float)((int)E (victim)->flags & (int)qk::FL_CLIENT)) && qc::VR_HandLinesKept (G->self))
		{
			G->vr_melee_blowhand = xHand + 1.0f;
		}
		if (qc::T_Damage_VRMelee (G->trace_ent, G->self, G->self, xdmg) != 0.0f)
		{
			qc::VR_HitBloodSplash (Ent (victim), org, xdmg);
			bleed = 1.0f;
		}
		G->vr_melee_blowhand = blowWas;
		if (((E (G->self)->melee_hit_sound_played * (xHand != qk::cVR_OffHand)) +
		     (E (G->self)->offhand_melee_hit_sound_played * (xHand == qk::cVR_OffHand))) == 0.0f)
		{
			qc::VRMeleeHapticByHand (game::self (), xHand);
			float t8 = (qk::CHAN_HAND * (xHand != qk::cVR_OffHand)) + (qk::CHAN_HAND2 * (xHand == qk::cVR_OffHand));
			int t90 = qc::VR_Melee_HitSoundOn (game::self (), Ent (victim), qstr::fisthit_wav, 1.0f).id ();
			qc::VR_SoundVaried (G->self, t8, Str (t90), 1.0f, qk::ATTN_NORM);
			qc::VR_Blunt_HitLayer (G->self,
			                       (qk::CHAN_HAND * (xHand != qk::cVR_OffHand)) +
			                           (qk::CHAN_HAND2 * (xHand == qk::cVR_OffHand)),
			                       Ent (victim));
			qc::VRSetMeleeHitSoundPlayed (game::self (), xHand, 1.0f);
		}
	}
	if (!QI (bleed))
	{
		// its head's chop, its handle's dent (vr_decal_melee)
		qc::VR_Melee_WallMark (game::self (), xHand, xdmg, 0.0f);
		if (((E (G->self)->melee_hit_sound_played * (xHand != qk::cVR_OffHand)) +
		     (E (G->self)->offhand_melee_hit_sound_played * (xHand == qk::cVR_OffHand))) == 0.0f)
		{
			qc::VRMeleeHapticByHand (game::self (), xHand);
			qc::VR_SoundVaried (G->self,
			                    (qk::CHAN_HAND * (xHand != qk::cVR_OffHand)) + (qk::CHAN_HAND2 * (xHand == qk::cVR_OffHand)),
			                    qstr::player_axhit2_wav,
			                    1.0f,
			                    qk::ATTN_NORM);
			qc::VRSetMeleeHitSoundPlayed (game::self (), xHand, 1.0f);
		}
		qc::BroadcastGunshotEffect (org);
	}
}

// weapons.qc:1576
void W_GunMelee (float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::W_GunMelee);
	float xdmg = qc::VRMeleeDmg (game::self (), xHand, qbi::cvar_hget (G->cvarh_vr_dmg_gun_bash));
	if (!QI (qc::VRDoMeleeAttackTracelineFor (game::self (), xHand, 22.0f, 12.0f)))
	{
		return;
	}
	glm::vec3 org = G->trace_endpos - (G->v_forward * 4.0f);
	if (E (G->trace_ent)->takedamage != 0.0f)
	{
		G->trace_ent.set (&qfields::axhitme, 1.0f);
		// (T_Damage may trace: an explosive box blowing up)
		int victim = G->trace_ent.ofs ();
		const bool wallBlow = qc::VR_Melee_WallSound (xHand, true); // (wallsound; before the damage: it may trace)
		qc::VR_HitBloodSplash (G->trace_ent, org, xdmg);
		qc::T_Damage_VRMelee (G->trace_ent, G->self, G->self, xdmg);
		if (!(((E (G->self)->melee_hit_sound_played * (xHand != qk::cVR_OffHand)) +
		       (E (G->self)->offhand_melee_hit_sound_played * (xHand == qk::cVR_OffHand))) == 0.0f))
		{
			return;
		}
		qc::VRMeleeHapticByHand (game::self (), xHand);
		if (wallBlow)
		{
			qc::VRSetMeleeHitSoundPlayed (game::self (), xHand, 1.0f);
			return;
		}
		float t8 = (qk::CHAN_HAND * (xHand != qk::cVR_OffHand)) + (qk::CHAN_HAND2 * (xHand == qk::cVR_OffHand));
		int t90 = qc::VR_Melee_HitSoundOn (game::self (), Ent (victim), qstr::fisthit_wav, 0.0f).id ();
		qc::VR_SoundVaried (G->self, t8, Str (t90), 1.0f, qk::ATTN_NORM);
		qc::VR_Blunt_HitLayer (G->self,
		                       (qk::CHAN_HAND * (xHand != qk::cVR_OffHand)) + (qk::CHAN_HAND2 * (xHand == qk::cVR_OffHand)),
		                       Ent (victim));
		qc::VRSetMeleeHitSoundPlayed (game::self (), xHand, 1.0f);
		return;
	}
	// a gun's dent (vr_decal_melee)
	qc::VR_Melee_WallMark (game::self (), xHand, xdmg, 1.0f);
	if (((E (G->self)->melee_hit_sound_played * (xHand != qk::cVR_OffHand)) +
	     (E (G->self)->offhand_melee_hit_sound_played * (xHand == qk::cVR_OffHand))) == 0.0f)
	{
		qc::VRMeleeHapticByHand (game::self (), xHand);
		if (!qc::VR_Melee_WallSound (xHand, true)) // (wallsound)
		{
			qc::VR_SoundVaried (G->self,
			                    (qk::CHAN_HAND * (xHand != qk::cVR_OffHand)) + (qk::CHAN_HAND2 * (xHand == qk::cVR_OffHand)),
			                    qstr::player_axhit2_wav,
			                    1.0f,
			                    qk::ATTN_NORM);
		}
		qc::VRSetMeleeHitSoundPlayed (game::self (), xHand, 1.0f);
	}
	qc::BroadcastGunshotEffect (org);
}

// weapons.qc:1631
void W_SwordMelee (float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::W_SwordMelee);
	F (OFS_RETURN) = qc::VRMeleeDmg (game::self (), xHand, 20.0f);
	float xdmg = F (OFS_RETURN) * qbi::cvar_hget (G->cvarh_vr_sword_damage_mult);
	float kind = qc::VR_ADMelee_Kind ((E (G->self)->weaponflags * (xHand != qk::cVR_OffHand)) +
	                                  (E (G->self)->weaponflags2 * (xHand == qk::cVR_OffHand)));
	if (qc::VR_ADMelee_Flail (kind) != 0.0f)
	{
		// (its head's blow: VR_Flail_Hit)
		xdmg = G->vr_flail_damage;
	}
	else
	{
		if (qc::VR_ADMelee_Heavy (kind) != 0.0f)
		{
			float t7 = !(!(float)((int)E (G->self)->vrbits0 & (int)qk::QVR_VRBITS0_2H_AIMING));
			if (t7 != 0.0f)
			{
				F (OFS_RETURN) = qc::VRIsHandEmpty (G->self,
				                                    (0.0f * (xHand != qk::cVR_OffHand)) + (xHand == qk::cVR_OffHand));
			}
			float both = t7 && F (OFS_RETURN);
			xdmg = (xdmg * qbi::cvar_hget (G->cvarh_vr_admelee_heavy_damage)) *
			       (both != 0.0f ? 1.0f : qbi::cvar_hget (G->cvarh_vr_admelee_heavy_1h));
		}
		else if (kind == qk::VR_SWORDKIND_DAGGER)
		{
			// (Quake VR's dagger: vr_dagger_damage)
			xdmg = xdmg * qc::VR_SwordKind_DamageMult ((E (G->self)->weaponflags * (xHand != qk::cVR_OffHand)) +
			                                           (E (G->self)->weaponflags2 * (xHand == qk::cVR_OffHand)));
		}
		else if (kind != 0.0f)
		{
			xdmg = xdmg * qbi::cvar_hget (G->cvarh_vr_admelee_sword_damage);
			// else if(VRHasBit(VRGetWeaponFlags(xHand), QVR_WPNFLAG_USE_SECONDARY_AMMO))
		}
		else if (!((!(float)((int)((E (G->self)->weaponflags * (xHand != qk::cVR_OffHand)) +
		                           (E (G->self)->weaponflags2 * (xHand == qk::cVR_OffHand))) &
		                     (int)1.0f)) != 0.0f))
		{
			xdmg = xdmg * 1.25f;
		}
	}
	if (!QI (qc::VRDoMeleeAttackTracelineFor (game::self (), xHand, 22.0f, 30.0f)))
	{
		return;
	}
	glm::vec3 org = G->trace_endpos - (G->v_forward * 4.0f);
	if (E (G->trace_ent)->takedamage != 0.0f)
	{
		G->trace_ent.set (&qfields::axhitme, 1.0f);
		// (T_Damage may trace: an explosive box blowing up)
		int victim = G->trace_ent.ofs ();
		qc::VR_DamageCredit_SetWeapon (G->self, WID_SWORD);
		if (qc::T_Damage_VRMelee (G->trace_ent, G->self, G->self, xdmg) != 0.0f)
		{
			qc::VR_HitBloodSplash (Ent (victim), org, xdmg);
		}
		if (((E (G->self)->melee_hit_sound_played * (xHand != qk::cVR_OffHand)) +
		     (E (G->self)->offhand_melee_hit_sound_played * (xHand == qk::cVR_OffHand))) == 0.0f)
		{
			qc::VRMeleeHapticByHand (game::self (), xHand);
			float t27 = (qk::CHAN_HAND * (xHand != qk::cVR_OffHand)) + (qk::CHAN_HAND2 * (xHand == qk::cVR_OffHand));
			I (OFS_RETURN) = qc::VR_Melee_HitSoundOn (game::self (), Ent (victim), qstr::knight_sword2_wav, 1.0f).id ();
			qc::VR_SoundVaried (G->self, t27, Str (QI (F (OFS_RETURN))), 1.0f, qk::ATTN_NORM);
			float t26 = qc::VR_ADMelee_Blunt (kind);
			if (!(t26 != 0.0f))
			{
				F (OFS_RETURN) = qc::VR_ADMelee_Flail (kind);
			}
			if (t26 || F (OFS_RETURN))
			{
				// (a hammer's, a mace's weight: the chainsaw's)
				qc::VR_Blunt_HitLayer (G->self,
				                       (qk::CHAN_HAND * (xHand != qk::cVR_OffHand)) +
				                           (qk::CHAN_HAND2 * (xHand == qk::cVR_OffHand)),
				                       Ent (victim));
			}
			qc::VRSetMeleeHitSoundPlayed (game::self (), xHand, 1.0f);
		}
		return;
	}
	qc::VR_Melee_WallMark (game::self (), xHand, xdmg, 0.0f);
	if (((E (G->self)->melee_hit_sound_played * (xHand != qk::cVR_OffHand)) +
	     (E (G->self)->offhand_melee_hit_sound_played * (xHand == qk::cVR_OffHand))) == 0.0f)
	{
		qc::VRMeleeHapticByHand (game::self (), xHand);
		qc::VR_SoundVaried (G->self,
		                    (qk::CHAN_HAND * (xHand != qk::cVR_OffHand)) + (qk::CHAN_HAND2 * (xHand == qk::cVR_OffHand)),
		                    qstr::player_axhit2_wav,
		                    1.0f,
		                    qk::ATTN_NORM);
		qc::VRSetMeleeHitSoundPlayed (game::self (), xHand, 1.0f);
	}
	bi::particle2 (org, G->trace_plane_normal * 60.0f, qk::QVR_PARTICLE_PRESET_SPARKS, 8.0f);
}

// weapons.qc:1699
void W_ChainsawMelee (float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::W_ChainsawMelee);
	float xdmg = qc::VRMeleeDmg (game::self (), xHand, qbi::cvar_hget (G->cvarh_vr_dmg_chainsaw_swing));
	if (!QI (qc::VRDoMeleeAttackTracelineFor (game::self (), xHand, 22.0f, 30.0f)))
	{
		return;
	}
	glm::vec3 org = G->trace_endpos - (G->v_forward * 4.0f);
	if (E (G->trace_ent)->takedamage != 0.0f)
	{
		G->trace_ent.set (&qfields::axhitme, 1.0f);
		// (T_Damage may trace: an explosive box blowing up)
		int victim = G->trace_ent.ofs ();
		qc::VR_DamageCredit_SetWeapon (G->self, WID_CHAINSAW);
		float t4 = (float)((int)((E (G->self)->weaponflags * (xHand != qk::cVR_OffHand)) +
		                         (E (G->self)->weaponflags2 * (xHand == qk::cVR_OffHand))) &
		                   (int)qk::QVR_WPNFLAG_SAW_RUNNING);
		float t5 = t4 != 0.0f;
		if (QI (t5))
		{
			t5 = E (qc::VR_Blow (game::self (), xHand))->mh_kind;
			t5 = t5 != qk::VR_MKIND_POMMEL;
		}
		G->vr_grenshot_saw = t4 && t5;
		float hurt = qc::T_Damage_VRMelee (G->trace_ent, G->self, G->self, xdmg);
		G->vr_grenshot_saw = 0.0f;
		if (hurt != 0.0f)
		{
			qc::VR_HitBloodSplash (Ent (victim), org, xdmg);
		}
		if (((E (G->self)->melee_hit_sound_played * (xHand != qk::cVR_OffHand)) +
		     (E (G->self)->offhand_melee_hit_sound_played * (xHand == qk::cVR_OffHand))) == 0.0f)
		{
			qc::VRMeleeHapticByHand (game::self (), xHand);
			float t12 = (qk::CHAN_HAND * (xHand != qk::cVR_OffHand)) + (qk::CHAN_HAND2 * (xHand == qk::cVR_OffHand));
			int t90 = qc::VR_Melee_HitSoundOn (game::self (), Ent (victim), qstr::fisthit_wav, 1.0f).id ();
			qc::VR_SoundVaried (G->self, t12, Str (t90), 1.0f, qk::ATTN_NORM);
			qc::VR_Blunt_HitLayer (G->self,
			                       (qk::CHAN_HAND * (xHand != qk::cVR_OffHand)) +
			                           (qk::CHAN_HAND2 * (xHand == qk::cVR_OffHand)),
			                       Ent (victim));
			qc::VRSetMeleeHitSoundPlayed (game::self (), xHand, 1.0f);
		}
		return;
	}
	qc::VR_Melee_WallMark (game::self (), xHand, xdmg, 0.0f);
	if (((E (G->self)->melee_hit_sound_played * (xHand != qk::cVR_OffHand)) +
	     (E (G->self)->offhand_melee_hit_sound_played * (xHand == qk::cVR_OffHand))) == 0.0f)
	{
		qc::VRMeleeHapticByHand (game::self (), xHand);
		qc::VR_SoundVaried (G->self,
		                    (qk::CHAN_HAND * (xHand != qk::cVR_OffHand)) + (qk::CHAN_HAND2 * (xHand == qk::cVR_OffHand)),
		                    qstr::player_axhit2_wav,
		                    1.0f,
		                    qk::ATTN_NORM);
		qc::VRSetMeleeHitSoundPlayed (game::self (), xHand, 1.0f);
	}
	bi::particle2 (org, G->trace_plane_normal * 60.0f, qk::QVR_PARTICLE_PRESET_SPARKS, 8.0f);
}

// weapons.qc:1747
void VR_DropKnightSword (Ent self, float xHellKnight)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DropKnightSword);
	bi::makevectors (self->angles);
	glm::vec3 at = ((self->origin + (G->v_forward * 10.0f)) + (G->v_right * 8.0f)) + glm::vec3 (0.0f, 0.0f, 8.0f);
	glm::vec3 vel = ((G->v_forward * 60.0f) + (G->v_right * (qc::crandom () * 40.0f))) + glm::vec3 (0.0f, 0.0f, 120.0f);
	// VR_EnemyHeld_Scenery(CreateThrownWeapon(self, WID_SWORD, xHellKnight ? QVR_WPNFLAG_USE_SECONDARY_AMMO : 0,
	float ternary = xHellKnight != 0.0f ? qk::QVR_WPNFLAG_USE_SECONDARY_AMMO : 0.0f;
	float t0 = qc::WeaponInst_New (0.0f).bits ();
	// WeaponIdToThrowDamage(WID_SWORD)));
	glm::vec3 v0 = qc::randomVec (60.0f);
	float t90 = qc::WeaponIdToThrowDamage (13.0f);
	F (54559) = 0.0f;
	F (54562) = 0.0f;
	F (54605) = t90;
	qc::VR_EnemyHeld_Scenery (
	    Ent (QI (QCALLF (qc::CreateThrownWeapon, self, 13.0f, ternary, t0, at, self->angles, vel, v0))));
}

// weapons.qc:1759
void W_FistMelee (float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::W_FistMelee);
	float xdmg, playedsound, t0, t11, t17, t18, t24;
	int held, ternary, ternary_77507;
	glm::vec3 org;
	xdmg = qc::VRMeleeDmg (game::self (), xHand, qbi::cvar_hget (G->cvarh_vr_dmg_fist));
	playedsound = 0.0f;
	t0 = qc::VR_WallTorch_Melee (xHand) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	held = qc::VR_Carry_Held (G->self, xHand).ofs ();
	// bayonet7b (his flat note vrtesthall_2026-12-04_10-38-30: "it's like getting registered as a punch"): a blade carried
	// in the fist (the loose bayonet; VR_Melee_Thing reads it as a blade) strikes as a blade: a blade's hit sound on him,
	// no punch's thud (VR_Blunt_HitLayer); its blow's damage stays the carried thing's (VR_Carry_PunchMult below).
	const bool bladeHeld = held != G->world.ofs () && qvr::axestick::bladeHow (Ent (held).ed ()) > 0;
	if (held != G->world.ofs () &&
	    (!(!(!(float)((int)E (G->self)->vrbits0 & (int)qk::QVR_VRBITS0_HANDSTRACKED))) || !E (G->self)->ishuman))
	{
		xdmg = xdmg * qc::VR_Carry_PunchMult (G->self, xHand);
	}
	// vrblade: a carried blade's VR stab (tracked hands: VR_Melee_Decide's tip stab) about half the dagger's, as its
	// throw is (test 56, 92); its slash stays the fist's blow's (about 0.6 of the dagger's slash)
	else if (bladeHeld && qc::VR_FlatPlay (G->self) == 0.0f && E (qc::VR_Blow (G->self, xHand))->mh_kind == 1.0f)
	{
		xdmg = xdmg * qvr::vr_melee_carried_blade_stab.value; // (a tunable: Combat > Other)
	}
	t0 = qc::VRDoMeleeAttackTracelineFor (game::self (), xHand, 16.0f, 8.0f);
	if (!QI (t0))
	{
		return;
	}
	org = G->trace_endpos - (G->v_forward * 4.0f);
	// (wallsound: a bare hand's, or a carried thing's without a sound of its own, on the level: its material's)
	if (!bladeHeld && qc::VR_Debris_Is (Ent (held)) == 0.0f && qc::VR_Melee_WallSound (xHand, false))
	{
		playedsound = 1.0f;
	}
	else if ((((E (G->self)->melee_hit_sound_played * (xHand != qk::cVR_OffHand)) +
	           (E (G->self)->offhand_melee_hit_sound_played * (xHand == qk::cVR_OffHand))) == 0.0f) &&
	         G->vr_melee_slap)
	{
		t11 = (qk::CHAN_HAND * (xHand != qk::cVR_OffHand)) + (qk::CHAN_HAND2 * (xHand == qk::cVR_OffHand));
		I (OFS_RETURN) = qc::VR_Melee_HitSound (qstr::empty).id ();
		qc::VR_SoundVaried (G->self, t11, Str (QI (F (OFS_RETURN))), 1.0f, qk::ATTN_NORM);
		playedsound = 1.0f;
	}
	else if (bladeHeld && ((E (G->self)->melee_hit_sound_played * (xHand != qk::cVR_OffHand)) +
	                       (E (G->self)->offhand_melee_hit_sound_played * (xHand == qk::cVR_OffHand))) == 0.0f)
	{
		// (bayonet7b: the carried blade's: W_SwordMelee's sound, no blunt layer)
		t18 = (qk::CHAN_HAND * (xHand != qk::cVR_OffHand)) + (qk::CHAN_HAND2 * (xHand == qk::cVR_OffHand));
		const Str hitSound = qc::VR_Melee_HitSoundOn (game::self (), G->trace_ent, qstr::knight_sword2_wav, 1.0f);
		qc::VR_SoundVaried (G->self, t18, hitSound, 1.0f, 1.0f);
		playedsound = 1.0f;
	}
	else if (((E (G->self)->melee_hit_sound_played * (xHand != qk::cVR_OffHand)) +
	          (E (G->self)->offhand_melee_hit_sound_played * (xHand == qk::cVR_OffHand))) == 0.0f)
	{
		t18 = (qk::CHAN_HAND * (xHand != qk::cVR_OffHand)) + (qk::CHAN_HAND2 * (xHand == qk::cVR_OffHand));
		t17 = qc::VR_Debris_Is (Ent (held)) != 0.0f;
		if (QI (t17))
		{
			t17 = qc::VR_Debris_Sound (Ent (held)).bits ();
			ternary = QI (t17);
		}
		else
		{
			t17 = qc::VR_Hit_Metal (G->trace_ent) != 0.0f;
			if (QI (t17))
			{
				t17 = qc::VR_Melee_HitSoundOn (game::self (), G->trace_ent, qstr::fisthit_wav, 0.0f).bits ();
				ternary_77507 = QI (t17);
			}
			else
			{
				ternary_77507 = qstr::fisthit_wav.id ();
			}
			ternary = ternary_77507;
		}
		qc::VR_SoundVaried (G->self, t18, Str (ternary), 1.0f, qk::ATTN_NORM);
		t17 = qc::VR_Debris_Is (Ent (held));
		if (!QI (t17))
		{
			qc::VR_Blunt_HitLayer (G->self,
			                       (qk::CHAN_HAND * (xHand != qk::cVR_OffHand)) +
			                           (qk::CHAN_HAND2 * (xHand == qk::cVR_OffHand)),
			                       G->trace_ent);
		}
		playedsound = 1.0f;
	}
	if (E (G->trace_ent)->takedamage != 0.0f)
	{
		qc::VRMeleeHapticByHand (game::self (), xHand);
		G->trace_ent.set (&qfields::axhitme, 1.0f);
		if (!QI (G->vr_melee_slap))
		{
			// (a slap draws no blood)
			qc::VR_HitBloodSplash (G->trace_ent, org, xdmg);
		}
		qc::T_Damage_VRMelee (G->trace_ent, G->self, G->self, xdmg);
		// a held prop's dent; a bare fist none (vr_decal_melee)
	}
	else
	{
		qc::VR_Melee_WallMark (game::self (), xHand, xdmg, 1.0f);
		if (((E (G->self)->melee_hit_sound_played * (xHand != qk::cVR_OffHand)) +
		     (E (G->self)->offhand_melee_hit_sound_played * (xHand == qk::cVR_OffHand))) == 0.0f)
		{
			qc::VRMeleeHapticByHand (game::self (), xHand);
			t24 = qc::VR_Hit_Metal (G->trace_ent) != 0.0f;
			if (QI (t24))
			{
				qc::VR_HitBloodSplash (G->trace_ent, org, xdmg);
			}
			else
			{
				qc::PainSound (game::self ());
				qc::SpawnBloodSplash (org, xdmg);
			}
			playedsound = 1.0f;
		}
		qc::BroadcastGunshotEffect (org);
	}
	if (playedsound != 0.0f)
	{
		qc::VRSetMeleeHitSoundPlayed (game::self (), xHand, 1.0f);
	}
}

// weapons.qc:1846
glm::vec3 wall_velocity (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::wall_velocity);
	glm::vec3 vel = qbi::normalize (self->velocity);
	glm::vec3 v0 = vel + (G->v_up * (qbi::random () - 0.5f));
	vel = qbi::normalize (v0 + (G->v_right * (qbi::random () - 0.5f)));
	vel = vel + (2.0f * G->trace_plane_normal);
	vel = vel * 200.0f;
	return vel;
}

// weapons.qc:1863
void SpawnMeatSpray (Ent self, glm::vec3 org, glm::vec3 vel)
{
	QCPP_VM ();
	const FnFrame frame (fnum::SpawnMeatSpray);
	int missile = bi::spawn ().ofs ();
	Ent (missile).set (&qfields::owner, self);
	Ent (missile).set (&qfields::movetype, qk::MOVETYPE_BOUNCE);
	Ent (missile).set (&qfields::solid, qk::SOLID_NOT);
	bi::makevectors (self->angles);
	Ent (missile).set (&qfields::velocity, vel);
	QSETF (missile, fld::velocity_z, 196859, (E (missile)->velocity.z + 250.0f) + (50.0f * qbi::random ()));
	Ent (missile).set (&qfields::avelocity, glm::vec3 (3000.0f, 1000.0f, 2000.0f));
	Ent (missile).set (&qfields::nextthink, G->time + 1.0f);
	Ent (missile).set (&qfields::think, game::Fn (fnum::SUB_Remove));
	bi::setmodel (Ent (missile), qstr::progs_zom_gib_mdl);
	bi::setsize (Ent (missile), glm::vec3 (0.0f, 0.0f, 0.0f), glm::vec3 (0.0f, 0.0f, 0.0f));
	bi::setorigin (Ent (missile), org);
}

// weapons.qc:1894
void SpawnBlood (glm::vec3 org, glm::vec3 vel, float damage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::SpawnBlood);
	// VR_ImpactFx(VR_MAT_FLESH, VR_HIT_BLOW, world, org, vel, damage);
	qc::VR_ImpactFx (5.0f, 5.0f, G->world, org, vel, damage);
}

// weapons.qc:1906
void SpawnBloodSplash (glm::vec3 org, float damage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::SpawnBloodSplash);
	// VR_ImpactFx(VR_MAT_FLESH, VR_HIT_SPLASH, world, org, '0 0 0', damage);
	qc::VR_ImpactFx (5.0f, 7.0f, G->world, org, glm::vec3 (0.0f, 0.0f, 0.0f), damage);
}

// weapons.qc:1916
void spawn_touchblood (Ent self, float damage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::spawn_touchblood);
	glm::vec3 vel = qc::wall_velocity (self);
	float m = qc::VR_MaterialOf (G->other);
	float bleed = 1.0f;
	if (qc::VR_Material_Fleshy (m) != 0.0f)
	{
		bleed = qc::VR_AgArmor_HitFx (G->other, self->origin, vel, damage);
	}
	if (bleed > 0.0f)
	{
		// VR_ImpactFx(m, VR_Hit_ShotKind(self, self.owner, VR_HIT_NAIL), other, self.origin, vel, damage * bleed);
		float t90 = qc::VR_Hit_ShotKind (self, self->owner, 1.0f);
		qc::VR_ImpactFx (m, t90, G->other, self->origin, vel, damage * bleed);
	}
}

// weapons.qc:1942
void SpawnChunk (glm::vec3 org, glm::vec3 vel)
{
	QCPP_VM ();
	const FnFrame frame (fnum::SpawnChunk);
	bi::particle (org, vel * 0.0199999996f, 0.0f, 10.0f);
}

// weapons.qc:1962
void ClearMultiDamagePellets ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ClearMultiDamagePellets);
	G->hit_pellets = 0.0f;
	G->hit_pelparts = glm::vec3 (0.0f, 0.0f, 0.0f);
	G->hit_pelhits = 0.0f;
	G->hit_pelsum = glm::vec3 (0.0f, 0.0f, 0.0f);
	G->hit_peldir = glm::vec3 (0.0f, 0.0f, 0.0f);
	// (armour: each pellet's piece, vr_agarmor.qc)
	qc::VR_AgArmor_PelletsClear ();
}

// weapons.qc:1972
void ClearMultiDamage ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ClearMultiDamage);
	G->multi_ent = G->world;
	G->multi_damage = 0.0f;
	qc::ClearMultiDamagePellets ();
}

// weapons.qc:1979
void ApplyMultiDamage ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ApplyMultiDamage);
	if (!G->multi_ent)
	{
		return;
	}
	G->hit_blast = 1.0f;
	int t = G->multi_ent.ofs ();
	// VR: a headshot blast pops the head if it kills (vr_decap.qc, "Head pops")
	float pop = qc::VR_Decap_BlastArm (game::self (), Ent (t));
	qc::VR_Decap_Damage (Ent (t), G->self, G->self, G->multi_damage, pop);
	G->hit_blast = 0.0f;
}

// weapons.qc:1991
float AddMultiDamage (Ent hit, float damage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::AddMultiDamage);
	if (!hit)
	{
		return 0.0f;
	}
	if (hit != G->multi_ent)
	{
		qc::ApplyMultiDamage ();
		G->multi_damage = damage;
		G->multi_ent = hit;
		qc::ClearMultiDamagePellets ();
	}
	else
	{
		G->multi_damage = G->multi_damage + damage;
	}
	G->hit_pellets = G->hit_pellets + 1.0f;
	float part = qc::VR_Hit_Zone (hit);
	switch (qcpp_case (part))
	{
		case 1:
			G->hit_pelparts.x = G->hit_pelparts.x + 1.0f;
			break;
		case 2:
			G->hit_pelparts.y = G->hit_pelparts.y + 1.0f;
			break;
		case 3:
			G->hit_pelparts.z = G->hit_pelparts.z + 1.0f;
			break;
	}
	// (armour: the pellet's damage on its piece, vr_agarmor.qc)
	qc::VR_AgArmor_PelletAdd (hit, damage);
	// (the shooter's hitscan shot: FireBullets credited him)
	return qc::VR_DamageCredit_Accepts (hit, G->self);
}

// weapons.qc:2044
float VR_ShotPush_Momentum (float xKind)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ShotPush_Momentum);
	float push = qbi::cvar_hget (G->cvarh_vr_shot_push);
	if (xKind == qk::QVR_SHOTPUSH_PELLET)
	{
		return push * qbi::cvar_hget (G->cvarh_vr_shot_push_pellet);
	}
	if (xKind == qk::QVR_SHOTPUSH_NAIL)
	{
		return push * qbi::cvar_hget (G->cvarh_vr_shot_push_nail);
	}
	if (xKind == qk::QVR_SHOTPUSH_SUPERNAIL)
	{
		return push * qbi::cvar_hget (G->cvarh_vr_shot_push_supernail);
	}
	if (xKind == qk::QVR_SHOTPUSH_LIGHTNING)
	{
		return push * qbi::cvar_hget (G->cvarh_vr_shot_push_lightning);
	}
	return 0.0f;
}

// weapons.qc:2057
Ent VR_ShotPush (Ent xHit, glm::vec3 xFrom, glm::vec3 xAt, glm::vec3 xDir, float xKind, float xScale)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ShotPush);
	float momentum = qc::VR_ShotPush_Momentum (xKind) * xScale;
	if (E (xHit)->vr_ar_type > 0.0f)
	{
		// (an armed humanoid's plate takes it: less push)
		momentum = momentum * qc::VR_AgArmor_PushScale (xHit, xAt, xDir);
	}
	float speed = qbi::cvar_hget (G->cvarh_vr_shot_push_speed);
	if ((momentum <= 0.0f) || (speed <= 0.0f) || qveq (xDir, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		return G->world;
	}
	glm::vec3 v0 = qbi::normalize (xDir);
	glm::vec3 vel = v0 * (speed * qc::VRMetersToUnits ());
	float mass = momentum / speed;
	int pushed = G->world.ofs ();
	float t0 = xHit != G->world;
	if (QI (t0))
	{
		t0 = qvr::box3d::shotPush (xHit.ed (), xAt, vel, mass);
	}
	if (t0 != 0.0f)
	{
		pushed = xHit.ofs ();
	}
	else
	{
		pushed = bi::physicsshot (xFrom, xAt, vel, mass).ofs ();
	}
	if (((pushed != G->world.ofs ()) || (xKind == qk::QVR_SHOTPUSH_LIGHTNING)) && qbi::cvar_hget (G->cvarh_vr_debug_shots))
	{
		bi::dprint (bi::sprintf (qstr::shot_push_kind_d_1f_n,
		                         xKind,
		                         momentum,
		                         xFrom,
		                         xAt,
		                         pushed == G->world.ofs () ? qstr::nothing.id () : E (pushed)->classname.id ()));
	}
	return Ent (pushed);
}

// weapons.qc:2091
void VR_ShotPush_Fly (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ShotPush_Fly);
	if (!QI (self->vr_shot_push_kind))
	{
		return;
	}
	int t90 = qc::VR_ShotPush (G->world, self->vr_shot_from, self->origin, self->velocity, self->vr_shot_push_kind, 1.0f)
	              .ofs ();
	if (t90 != G->world.ofs ())
	{
		self.set (&qfields::vr_shot_push_kind, 0.0f);
		return;
	}
	self.set (&qfields::vr_shot_from, self->origin);
	self.set (&qfields::nextthink2, G->time);
}

// weapons.qc:2107
void VR_ShotPush_Launch (Ent xShot, float xKind)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ShotPush_Launch);
	xShot.set (&qfields::vr_shot_push_kind, xKind);
	xShot.set (&qfields::vr_shot_from, E (xShot)->origin);
	xShot.set (&qfields::think2, game::Fn (fnum::VR_ShotPush_Fly));
	xShot.set (&qfields::nextthink2, G->time);
}

// weapons.qc:2116
void VR_ShotPush_Laser (Ent xHit, glm::vec3 xAt, glm::vec3 xDir)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ShotPush_Laser);
	qc::VR_ShotPush (xHit, xAt, xAt, xDir, qk::QVR_SHOTPUSH_NAIL, 1.0f);
}

// weapons.qc:2122
void VR_ShotPush_Touch (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ShotPush_Touch);
	if (self->vr_shot_push_kind != 0.0f)
	{
		int t90 = qc::VR_ShotPush (G->other, self->vr_shot_from, self->origin, self->velocity, self->vr_shot_push_kind, 1.0f)
		              .ofs ();
		if ((t90 == G->world.ofs ()) && qbi::cvar_hget (G->cvarh_vr_debug_shots))
		{
			bi::dprint (bi::sprintf (qstr::shot_push_kind_d_met_s,
			                         self->vr_shot_push_kind,
			                         E (G->other)->classname.bits (),
			                         self->origin));
		}
		self.set (&qfields::vr_shot_push_kind, 0.0f);
	}
}

// weapons.qc:2168
void VR_Proj_Mark (Ent e)
{
	const FnFrame frame (fnum::VR_Proj_Mark);
	e.set (&qfields::vr_projectile, 1.0f);
}

// weapons.qc:2178
float VR_BodyShield_Take (Ent xP, glm::vec3 xA, glm::vec3 xB)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_BodyShield_Take);
	if (!(float)((int)E (xP)->flags & (int)qk::FL_CLIENT) || (E (xP)->health <= 0.0f))
	{
		return 0.0f;
	}
	int held1 = qc::VR_Carry_Held (xP, qk::cVR_MainHand).ofs ();
	int held2 = qc::VR_Carry_Held (xP, qk::cVR_OffHand).ofs ();
	if (!bi::isragdoll (Ent (held1)) && !bi::isragdoll (Ent (held2)))
	{
		return 0.0f;
	}
	glm::vec3 dir = qbi::normalize (xB - xA);
	// (to his middle)
	float along = qdot (E (xP)->origin - xA, dir);
	float len = qbi::vlen (xB - xA);
	float t1 = len <= 0.0f;
	if ((along <= 0.0f) || t1)
	{
		return 0.0f;
	}
	glm::vec3 mid = xA + (dir * along);
	int best = G->world.ofs ();
	float bestT = 2.0f;
	float i = 0.0f;
	while (frame.turn () && (i < 2.0f))
	{
		int h = i != 0.0f ? held2 : held1;
		// A held shooter cannot shield its holder from its own shot. The shield
		// trace starts at the muzzle, often inside the drawn hand. The other
		// hand can still hold a different body in the way.
		float t0 = h == G->world.ofs () || h == G->self.ofs () || h == E (G->self)->owner.ofs ();
		if (!QI (t0))
		{
			t1 = !bi::isragdoll (Ent (h));
		}
		t0 = t0 || t1;
		if (!QI (t0))
		{
			t1 = !E (h)->takedamage;
		}
		t0 = t0 || t1;
		if (!QI (t0))
		{
			t1 = i && (h == held1);
		}
		if (t0 || t1)
		{
		}
		else
		{
			float t = bi::hitmodel_segment (Ent (h), xA, mid, 0.0f, qk::HITCLASS_GUNS);
			if (qbi::cvar_hget (G->cvarh_vr_debug_shots) >= 2.0f)
			{
				bi::dprint (bi::sprintf (qstr::shot_body_shield_s_from_v, E (h)->classname.bits (), xA, mid, t));
			}
			t1 = t < bestT;
			if ((t >= 0.0f) && t1)
			{
				best = h;
				bestT = t;
			}
		}
		i = i + 1.0f;
	}
	if (best == G->world.ofs ())
	{
		return 0.0f;
	}
	G->trace_ent = Ent (best);
	G->trace_endpos = xA + ((mid - xA) * bestT);
	G->trace_fraction = qbi::vlen (G->trace_endpos - xA) / len;
	G->trace_plane_normal = glm::vec3 (0.0f, 0.0f, 0.0f) - dir;
	G->trace_allsolid = 0.0f;
	G->trace_startsolid = 0.0f;
	if (qbi::cvar_hget (G->cvarh_vr_debug_shots) != 0.0f)
	{
		bi::dprint (
		    bi::sprintf (qstr::shot_s_held_by_s_takes, E (best)->classname.bits (), E (xP)->netname.bits (), G->trace_endpos));
	}
	return 1.0f;
}

// weapons.qc:2237
void VR_Proj_Begin (Ent self, float xKind, float xDamage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Proj_Begin);
	G->vr_proj_hits = G->vr_proj_hits + 1.0f;
	glm::vec3 dir = qbi::normalize (self->velocity);
	if (qveq (dir, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		qc::makeforward_mdl (self->angles);
		dir = G->v_forward;
	}
	float t0 = (float)((int)E (G->other)->flags & (int)qk::FL_CLIENT) &&
	           !(float)((int)E (self->owner)->flags & (int)qk::FL_CLIENT);
	if (QI (t0))
	{
		F (OFS_RETURN) = qc::VR_BodyShield_Take (G->other, self->origin - (dir * 64.0f), self->origin + (dir * 64.0f));
	}
	if (t0 && F (OFS_RETURN))
	{
		G->other = G->trace_ent;
		bi::setorigin (self, G->trace_endpos);
	}
	if (self->vr_shot_push_kind != 0.0f)
	{
		// (its own kind's push, or a prop it flew through)
		qc::VR_ShotPush_Touch (self);
	}
	else if (xKind != qk::QVR_PROJ_BLAST)
	{
		qc::VR_ShotPush (G->other, self->origin, self->origin, dir, qk::QVR_SHOTPUSH_NAIL, 1.0f);
	}
	qc::VR_TouchTrace (self, self->origin - (dir * 8.0f), self->origin + (dir * 8.0f));
	G->vr_proj_target = G->other;
	G->vr_proj_at = G->trace_ent == G->other ? G->trace_endpos : self->origin;
	qc::VR_AgArmor_Flight (G->other, self->origin - (dir * ((qbi::vlen (self->velocity) * G->frametime) + 2.0f)), dir);
	G->vr_proj_dir = dir;
	G->vr_proj_factor = 1.0f;
	G->vr_proj_armed = 0.0f;
	if ((!E (G->other)->takedamage) || (G->other == G->world))
	{
		return;
	}
	G->vr_proj_factor = qc::PositionalDamageFactor (qc::PositionalDamage (self, G->other, G->vr_proj_at, dir));
	if (xKind == qk::QVR_PROJ_BLAST)
	{
		return;
	}
	// (its kind its own: a nail's wound a bullet's, not lightning's: VR_Hit_Hitscan)
	qc::VR_Hit_BeginProjectile (G->vr_proj_at, dir);
	G->vr_proj_armed = qc::VR_Decap_ProjArm (G->other, self->owner, G->vr_proj_at, dir, xDamage, xKind);
	if (qbi::cvar_hget (G->cvarh_vr_debug_shots) != 0.0f)
	{
		bi::ftos (xKind);
		bi::dprint (bi::sprintf (qstr::projectile_hit_s_s_at_s,
		                         self->classname.bits (),
		                         F (OFS_RETURN),
		                         E (G->other)->classname.bits (),
		                         G->vr_proj_at,
		                         G->vr_proj_factor,
		                         G->vr_proj_armed));
	}
}

// weapons.qc:2290
void VR_Proj_End ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Proj_End);
	if (G->vr_proj_armed != 0.0f)
	{
		qc::VR_Decap_After (G->vr_proj_target);
		G->vr_proj_armed = 0.0f;
	}
	if ((G->hit_kind == qk::QVR_HITKIND_SHOT) && (G->hit_hand == -1.0f) && qveq (G->hit_pos, G->vr_proj_at))
	{
		qc::VR_Hit_End ();
	}
}

// weapons.qc:2303
void TraceAttack (float damage, glm::vec3 dir)
{
	QCPP_VM ();
	const FnFrame frame (fnum::TraceAttack);
	float bleed = 0.0f;
	glm::vec3 v0 = dir + (G->v_up * qc::crandom ());
	glm::vec3 vel = qbi::normalize (v0 + (G->v_right * qc::crandom ()));
	vel = vel + (2.0f * G->trace_plane_normal);
	vel = vel * 200.0f;
	glm::vec3 org = G->trace_endpos - (dir * 4.0f);
	if (E (G->trace_ent)->takedamage != 0.0f)
	{
		// VR: the blast's pellets at the head (vr_decap.qc)
		qc::VR_Decap_Pellet (G->trace_ent, damage, G->trace_endpos, dir);
		// (a grappling hook shot off: no blood)
		float t0 = qc::AddMultiDamage (G->trace_ent, damage);
		float t1 = t0 != 0.0f;
		if (QI (t1))
		{
			t1 = QCPP_SNE (E (G->trace_ent)->classname, qstr::hook);
		}
		if (t0 && t1)
		{
			float m = qc::VR_MaterialOf (G->trace_ent);
			if (qc::VR_Material_Fleshy (m) != 0.0f)
			{
				float through = qc::VR_AgArmor_HitFx (G->trace_ent, G->trace_endpos, vel, damage);
				if (through > 0.0f)
				{
					// VR_ImpactFx(m, VR_Hit_ShotKind(self, self, VR_HIT_BULLET), trace_ent, org, vel, damage * through);
					float t92 = qc::VR_Hit_ShotKind (G->self, G->self, 0.0f);
					qc::VR_ImpactFx (m, t92, G->trace_ent, org, vel, damage * through);
					// VR: painted on its model (vr_wounds.qc)
					qc::VR_Wound_Pellet (G->trace_ent, G->trace_endpos, dir, damage);
				}
				// VR: where its flinch is (vr_hitreact.qc)
				qc::VR_HitReact_Pellet (G->trace_ent, G->trace_endpos, dir);
				// VR_ImpactFx(m, VR_Hit_ShotKind(self, self, VR_HIT_BULLET), trace_ent, org, vel, damage);
			}
			else
			{
				float t93 = qc::VR_Hit_ShotKind (G->self, G->self, 0.0f);
				qc::VR_ImpactFx (m, t93, G->trace_ent, org, vel, damage);
			}
			bleed = 1.0f;
		}
	}
	if (!QI (bleed))
	{
		qc::BroadcastGunshotEffect (org);
		// QVR: a lamp of a light texture struck: its glass, its light (shootlights, vr_shootlights.cpp; the world's or
		// a brush model's -- a door, a lift, a rising pillar)
		qvr::shootlights::bullet (G->trace_endpos, dir, damage, G->trace_ent.ed ());
	}
}

// weapons.qc:2353
void VR_WaterShotSplash (glm::vec3 xFrom, glm::vec3 xTo)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_WaterShotSplash);
	glm::vec3 at = bi::liquidentry (xFrom, xTo);
	if (qvne (at, xFrom))
	{
		bi::watersplash (at, qbi::normalize (xTo - xFrom), 4.0f, qk::QVR_SPLASH_SHOT);
	}
}

// weapons.qc:2371
void FireBulletsImpl (float shotcount, glm::vec3 dir, glm::vec3 spread, glm::vec3 src, float xRange, float xStartHits, bool basicShotgun)
{
	QCPP_VM ();
	const FnFrame frame (fnum::FireBulletsImpl);
	const float damage = G->vr_pellet_damage != 0.f ? G->vr_pellet_damage : 4.f;
	// Keep the same disarm odds per blast when trading fire rate for damage (4 -> 5).
	const float disarm = basicShotgun ? damage * (4.f / 5.f) : damage;
	bi::makevectors (bi::vectoangles (dir));
	float debugShots = qbi::cvar_hget (G->cvarh_vr_debug_shots);
	float hitsTarget = 0.0f;
	float hitsHead = 0.0f;
	float hitsWorld = 0.0f;
	float misses = 0.0f;
	int targetName = qstr::empty.id ();
	qc::ClearMultiDamage ();
	// VR: the blast's pellets one hit for the small gibs (vr_smallgibs.qc)
	qc::VR_SmallGib_BlastBegin (game::self ());
	// VR: head pops' chance (vr_decap.qc): the share of the blast at the head, the range
	G->vr_decap_pellets = shotcount;
	G->vr_decap_src = src;
	float lc = bi::lagcompbegin (G->self);
	while (frame.turn () && (shotcount > 0.0f))
	{
		glm::vec3 v0 = dir + ((qc::crandom () * spread.x) * G->v_right);
		glm::vec3 direction = v0 + ((qc::crandom () * spread.y) * G->v_up);
		F (OFS_RETURN) = qbi::vlen (direction - (dir * qdot (direction, dir)));
		float t0 = bi::atan2 (F (OFS_RETURN), qdot (direction, dir)) * 57.2957802f;
		G->vr_fire_dev_sum = G->vr_fire_dev_sum + t0;
		G->vr_fire_dev_n = G->vr_fire_dev_n + 1.0f;
		// traceline(src, src + direction*xRange, MOVE_HITGIBS | MOVE_HITMODEL | MOVE_PORTALS, self); // VR: gibs and heads too (vr_gib_destroy), monsters' models (precise
		bi::traceline (src, src + (direction * xRange), 4864.0f, G->self);
		if ((xStartHits && G->trace_startsolid) && (G->trace_ent != G->world) && E (G->trace_ent)->takedamage)
		{
			// started inside it: hit there
			G->trace_fraction = 0.0f;
			G->trace_endpos = src;
			G->trace_plane_normal = glm::vec3 (0.0f, 0.0f, 0.0f) - direction;
		}
		if (G->vr_ss_armed != 0.0f)
		{
			// your own body first (vr_selfshot.qc)
			qc::VR_SelfShot_Pellet (game::self (), G->vr_ss_armed - 1.0f, G->vr_ss_armed_muzzle, src, direction);
		}
		if (!(float)((int)E (G->self)->flags & (int)qk::FL_CLIENT) &&
		    (float)((int)E (G->trace_ent)->flags & (int)qk::FL_CLIENT))
		{
			// a body the player holds before him takes it
			qc::VR_BodyShield_Take (G->trace_ent, src, src + (direction * xRange));
		}
		glm::vec3 shotFrom = src;
		glm::vec3 shotDir = direction;
		if (bi::portal_crossings () > 0.0f)
		{
			// its tracer into the gate,
			bi::portal_entry (0.0f);
			bi::tracer (G->self, G->vr_tracer_hand, G->vr_tracer_from, QV (OFS_RETURN));
			shotFrom = bi::portal_exit (bi::portal_crossings () - 1.0f);
			shotDir = bi::portal_turn (direction);
			// and out of the far side
			bi::tracer (G->world, 2.0f, shotFrom, G->trace_endpos);
			// a bullet tracer, from the muzzle (vr_weaponfx.cpp)
		}
		else
		{
			bi::tracer (G->self, G->vr_tracer_hand, G->vr_tracer_from, G->trace_endpos);
		}
		if (!QI ((float)((int)E (G->self)->flags & (int)qk::FL_CLIENT)))
		{
			// a crate held up in the way
			qc::VR_Crate_MonsterShot (src, src + (direction * xRange));
		}
		qc::VR_PD_Shot (G->self, shotFrom, G->trace_endpos, shotDir, disarm, 0.0f);
		// the prop it hits or goes through
		qc::VR_ShotPush (G->trace_ent, shotFrom, G->trace_endpos, shotDir, qk::QVR_SHOTPUSH_PELLET, 1.0f);
		// and one held in the other hand
		qc::VR_Gib_TraceHeld (game::self (), src, src + (direction * xRange));
		// a splash where it goes into water
		qc::VR_WaterShotSplash (shotFrom, G->trace_endpos);
		if (debugShots != 0.0f)
		{
			if (G->trace_fraction == 1.0f)
			{
				misses = misses + 1.0f;
			}
			else if (G->trace_ent == G->world)
			{
				hitsWorld = hitsWorld + 1.0f;
			}
			else
			{
				hitsTarget = hitsTarget + 1.0f;
				targetName = E (G->trace_ent)->classname.id ();
			}
		}
		t0 = qc::VR_AGS_Shot (G->self, shotFrom, G->trace_endpos, shotDir, disarm, 0.0f) != 0.0f;
		if (QI (t0))
		{
			shotcount = shotcount - 1.0f;
			continue;
		}
		if (G->trace_fraction != 1.0f)
		{
			float posDmgType = qc::PositionalDamage (game::self (), G->trace_ent, G->trace_endpos, shotDir);
			qc::VR_SmallGib_Pellet (G->trace_ent, G->trace_endpos);
			// if(debugShots && posDmgType == VR_REGION_HEAD) { hitsHead++; }
			if (debugShots && (posDmgType == 1.0f))
			{
				hitsHead = hitsHead + 1.0f;
			}
			float adjDmg = damage * qc::PositionalDamageFactor (posDmgType);
			// VR: a revolver's slug into a big body (vr_revolver.qc)
			adjDmg = qc::VR_PelletHeavy (G->trace_ent, adjDmg, G->vr_pellet_heavy_mult, G->vr_pellet_heavy_health);
			G->vr_pellet_last = adjDmg;
			G->vr_pellet_last_part = posDmgType;
			G->vr_pellet_last_ent = G->trace_ent;
			qc::TraceAttack (adjDmg, shotDir);
			if (G->trace_ent == G->world)
			{
				qc::placebullethole (game::self (), G->trace_endpos);
			}
		}
		shotcount = shotcount - 1.0f;
	}
	if (lc != 0.0f)
	{
		bi::lagcompend ();
	}
	qc::ApplyMultiDamage ();
	qc::VR_SmallGib_BlastEnd ();
	if (debugShots != 0.0f)
	{
		bi::dprint (bi::sprintf (qstr::shot_from_v_dir_v_d, src, dir, hitsTarget, targetName, hitsHead, hitsWorld, misses));
	}
}

// weapons.qc:2481
void FireBullets (float xHand, float shotcount, glm::vec3 dir, glm::vec3 spread, bool basicShotgun)
{
	QCPP_VM ();
	const FnFrame frame (fnum::FireBullets);
	// (a hitscan shot's inflictor: the shooter; vr_dmgcredit.qc)
	qc::VR_DamageCredit_FromHand (G->self, G->self, xHand);
	if (!((!(float)((int)E (G->self)->vrbits0 & (int)qk::QVR_VRBITS0_2H_AIMING)) != 0.0f))
	{
		spread = spread * qbi::cvar_hget (G->cvarh_vr_2h_spread_reduction);
	}
	// VR: an armed monster's dual-wielded gun (vr_armedgrunt.qc VR_AG_ShootProp)
	spread = spread * (1.0f + G->vr_fire_spread_extra);
	// AD support: AD's Sharp Shooter (vr_ad_items.qc)
	spread = qc::AD_SharpSpread (game::self (), spread);
	glm::vec3 muzzle = (E (G->self)->muzzlepos * float (xHand != qk::cVR_OffHand)) +
	                   (E (G->self)->offmuzzlepos * float (xHand == qk::cVR_OffHand));
	glm::vec3 src = qc::VR_ShotBackPoint (game::self (), xHand, muzzle, dir);
	// AD support: AD's projectile pellets (vr_ad_projectiles; vr_ad_bridge.qc)
	if (qc::AD_Pellets (G->self) != 0.0f)
	{
		qc::AD_FirePellets (game::self (), xHand, shotcount, dir, spread, muzzle);
		return;
	}
	qc::VR_Hit_Begin (qk::QVR_HITKIND_SHOT, xHand, glm::vec3 (0.0f, 0.0f, 0.0f), dir);
	G->vr_tracer_hand = xHand;
	G->vr_tracer_from = muzzle;
	// (its pellets may meet your own body: vr_selfshot.qc)
	G->vr_ss_armed = xHand + 1.0f;
	G->vr_ss_armed_muzzle = muzzle;
	qc::FireBulletsImpl (shotcount, dir, spread, src, 2048.0f + qbi::vlen (muzzle - src), 1.0f, basicShotgun);
	G->vr_ss_armed = 0.0f;
	qc::VR_Hit_End ();
	bi::traceline (src, src + (dir * 2048.0f), 0.0f, G->self);
	qc::VR_Stealth_Graze (muzzle, G->trace_endpos, G->self, G->trace_ent);
}

// weapons.qc:2513
void EnemyFireBullets (float shotcount, glm::vec3 dir, glm::vec3 spread)
{
	QCPP_VM ();
	const FnFrame frame (fnum::EnemyFireBullets);
	glm::vec3 src;
	// (testbisect, 2026-11-30: v_forward made from its own facing here. id's FireBullets did makevectors(self.v_angle)
	// first; this split never did, so a vanilla grunt (army_fire: no makevectors) fired from 10 units along whatever
	// makevectors ran last that frame: its pellets left from a stale spot, off its aim's line, and missed a player's drawn
	// body (vr_hit_player_shape 1) more than a replaced grunt's (VR_AGR_NativeShot makes its own first): agrunt_71's
	// vanilla 5.1 damage a shot against 6.6, the same 6.58 with the box. The caller's vectors are kept.)
	{
		const glm::vec3 keepF = G->v_forward, keepR = G->v_right, keepU = G->v_up;
		bi::makevectors (E (G->self)->angles);
		src = E (G->self)->origin + (G->v_forward * 10.0f);
		G->v_forward = keepF;
		G->v_right = keepR;
		G->v_up = keepU;
	}
	src.z = E (G->self)->absmin.z + (E (G->self)->size.z * 0.699999988f);
	if (qvne (G->vr_agr_native_from, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		// QVR: an armed humanoid's own gun, from its drawn muzzle (vr_armedrepl.cpp VR_AGR_NativeShot)
		// (bulletorigin, 2026-12-01: aimed from the muzzle at the point the body's line met at its enemy's distance, so a
		// muzzle a hand's width aside converges on what a vanilla one hits, not a parallel line off by that width.)
		if (E (G->self)->enemy)
		{
			const glm::vec3 at = src + (dir * qbi::vlen (E (E (G->self)->enemy)->origin - src));
			dir = qbi::normalize (at - G->vr_agr_native_from);
		}
		src = G->vr_agr_native_from;
	}
	if (!QI (qc::VR_AI_ShotReady (game::self (), src)))
	{
		return;
	}
	if (qvne (G->vr_ag_rf_dir, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		// QVR: an armed one firing as a ragdoll, its gun's own line (vr_armedgrunt_ragfire.qc)
		dir = G->vr_ag_rf_dir;
	}
	else if (E (G->self)->vr_ai_gate > 0.0f)
	{
		glm::vec3 v0 = E (E (G->self)->enemy)->origin;
		v0 = qc::VR_AI_Point (game::self (), v0 + E (E (G->self)->enemy)->view_ofs);
		glm::vec3 v1 = qc::VR_AI_Vector (game::self (), E (E (G->self)->enemy)->velocity) * 0.200000003f;
		dir = qbi::normalize ((v0 - v1) - src);
	}
	else
	{
		dir = qc::VR_Crate_ShotAim (src, dir, Ent (QI (E (G->self)->enemy.bits ())));
	}
	if (qveq (G->vr_ag_rf_dir, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		// QVR: bent to its facing's aim cone (vr_aimcone.qc)
		dir = qc::VR_AimCone_Bend (game::self (), dir, qk::VR_AIM_NARROW);
	}
	// VR: its gun's muzzle flash (a grunt's: vr_weaponfx.cpp)
	bi::weaponfired (G->self, -1.0f);
	// VR: an armed humanoid's own gun, its accuracy (vr_armedrepl.qc VR_AGR_NativeShot)
	spread = spread * (1.0f + G->vr_fire_spread_extra);
	// AD support: AD's pellets (vr_ad_bridge.qc)
	if (qc::AD_EnemyPellets (game::self (), shotcount, dir, spread, src) != 0.0f)
	{
		return;
	}
	G->vr_tracer_hand = -1.0f;
	// (the clients start a grunt's tracers at its gun's muzzle)
	G->vr_tracer_from = src;
	qc::FireBulletsImpl (shotcount, dir, spread, src, 2048.0f, 0.0f);
}

// weapons.qc:2546
void W_FireShotgun (float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::W_FireShotgun);
	if (!QI (qc::delAmmoOrClipAndUpdateCounter (game::self (), xHand, qk::AID_SHELLS, 1.0f)))
	{
		qc::sound (G->self,
		           (qk::CHAN_HAND * (xHand != qk::cVR_OffHand)) + (qk::CHAN_HAND2 * (xHand == qk::cVR_OffHand)),
		           qstr::gunclick_wav,
		           1.0f,
		           qk::ATTN_NORM);
		return;
	}
	qc::sound (G->self,
	           (xHand != qk::cVR_OffHand) + (qk::CHAN_WEAPON2 * (xHand == qk::cVR_OffHand)),
	           qstr::weapons_guncock_wav,
	           1.0f,
	           qk::ATTN_NORM);
	QSETF (G->self, fld::punchangle_x, 197919, -2.0f);
	glm::vec3 dir = qc::VRGetWeaponFireRotFwd (game::self (), xHand);
	// The double barrel with one shell left fires this pattern with its own pellet damage.
	const float wid = xHand == qk::cVR_OffHand ? E (G->self)->weapon2 : E (G->self)->weapon;
	const bool singleBarrel = wid == 5.0f; // WID_SUPER_SHOTGUN
	G->vr_pellet_damage = qbi::cvar_hget (singleBarrel ? G->cvarh_vr_dmg_super_shotgun : G->cvarh_vr_dmg_shotgun);
	G->vr_decap_weapon = singleBarrel ? qk::AID_LAVA_NAILS : 4.0f;
	qc::FireBullets (xHand, 6.0f, dir, glm::vec3 (0.00999999978f, 0.00999999978f, 0.0f), !singleBarrel);
	G->vr_decap_weapon = 0.0f;
	G->vr_pellet_damage = 0.0f;
	// VR: its drawn kick and muzzle flash (vr_weaponfx.cpp)
	qc::VR_WeaponFired (game::self (), xHand);
	qc::VRGunHaptic (game::self (), xHand, 0.25f, 70.0f, 0.75f);
	if (wid == 4.0f) // WID_SHOTGUN
	{
		bi::ejectcasings (xHand, 0.0f, 1.0f, 0.22f, 0.0f);
	}
	else if (singleBarrel)
	{
		if (qc::VRIsWeaponReloadingEnabledFor (game::self (), G->self, xHand))
			qc::VR_Reload_SsgFired (game::self (), xHand, 1.0f);
		else
			bi::ejectcasings (xHand, 0.0f, 1.0f, 0.45f, 0.0f);
	}
	bi::particle2 ((E (G->self)->muzzlepos * float (xHand != qk::cVR_OffHand)) +
	                   (E (G->self)->offmuzzlepos * float (xHand == qk::cVR_OffHand)),
	               glm::vec3 (0.0f, 0.0f, 0.0f),
	               6.0f,
	               1.0f);
}

// weapons.qc:2595
void W_FireSuperShotgun (float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::W_FireSuperShotgun);
	if (qc::getCurrentAmmoOrClip (game::self (), xHand) < 2.0f)
	{
		// (one barrel: one shell, or none and a dry click)
		qc::W_FireShotgun (xHand);
		return;
	}
	if (!QI (qc::delAmmoOrClipAndUpdateCounter (game::self (), xHand, qk::AID_SHELLS, 2.0f)))
	{
		return;
	}
	qc::sound (G->self,
	           (xHand != qk::cVR_OffHand) + (qk::CHAN_WEAPON2 * (xHand == qk::cVR_OffHand)),
	           qstr::weapons_shotgn2_wav,
	           1.0f,
	           qk::ATTN_NORM);
	QSETF (G->self, fld::punchangle_x, 198040, -4.0f);
	glm::vec3 dir = qc::VRGetWeaponFireRotFwd (game::self (), xHand);
	// (Weapon Damage)
	G->vr_pellet_damage = qbi::cvar_hget (G->cvarh_vr_dmg_super_shotgun);
	// (head pops)
	G->vr_decap_weapon = qk::QVR_DECAP_SSG;
	float t90 = qc::MG3_BloodyBits ();
	if ((float)((int)t90 & (int)qk::MG3_BLOODY_SSG) != 0.0f)
	{
		// Dawn of the Machine's bloody one: twice the pellets, wider (vr_mg3_weapons.qc)
		qc::FireBullets (xHand, 28.0f, dir, glm::vec3 (0.075000003f, 0.0250000004f, 0.0f));
	}
	else
	{
		qc::FireBullets (xHand, 14.0f, dir, glm::vec3 (0.0350000001f, 0.0250000004f, 0.0f));
	}
	G->vr_decap_weapon = 0.0f;
	G->vr_pellet_damage = 0.0f;
	// VR: its drawn kick and muzzle flash (vr_weaponfx.cpp)
	qc::VR_WeaponFired (game::self (), xHand);
	qc::VRGunHaptic (game::self (), xHand, 0.550000012f, 75.0f, 1.0f);
	if (!QI (qc::VRIsWeaponReloadingEnabledFor (game::self (), G->self, xHand)))
	{
		bi::ejectcasings (xHand, qk::QVR_CASING_SHOTGUNSHELL, 2.0f, 0.449999988f, 0.0f);
		// (immersive reloading: spent in its barrels until it is broken open)
	}
	else
	{
		qc::VR_Reload_SsgFired (game::self (), xHand, 2.0f);
	}
	bi::particle2 (((E (G->self)->muzzlepos * float (xHand != qk::cVR_OffHand)) +
	                (E (G->self)->offmuzzlepos * float (xHand == qk::cVR_OffHand))) -
	                   glm::vec3 (0.0f, 2.0f, 0.0f),
	               glm::vec3 (0.0f, 0.0f, 0.0f),
	               qk::QVR_PARTICLE_PRESET_GUNSMOKE,
	               1.0f);
	bi::particle2 (((E (G->self)->muzzlepos * float (xHand != qk::cVR_OffHand)) +
	                (E (G->self)->offmuzzlepos * float (xHand == qk::cVR_OffHand))) +
	                   glm::vec3 (0.0f, 2.0f, 0.0f),
	               glm::vec3 (0.0f, 0.0f, 0.0f),
	               qk::QVR_PARTICLE_PRESET_GUNSMOKE,
	               1.0f);
}

// weapons.qc:2660
void BecomeExplosion (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::BecomeExplosion);
	self.set (&qfields::movetype, qk::MOVETYPE_NONE);
	self.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	self.set (&qfields::touch, game::Fn (fnum::SUB_Null));
	bi::setmodel (self, qstr::progs_s_explod_spr);
	self.set (&qfields::solid, qk::SOLID_NOT);
	game::playFrame (game::Fn (fnum::s_explode1));
}

// weapons.qc:2670
void T_MissileTouch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::T_MissileTouch);
	if (qc::VR_OwnerSpared (game::self (), G->other) != 0.0f)
	{
		// don't explode on owner (QVR: unless through a teleporter)
		return;
	}
	if (bi::pointcontents (E (G->self)->origin) == qk::CONTENT_SKY)
	{
		bi::remove (G->self);
		return;
	}
	// (Weapon Damage)
	float rocketScale = qc::VR_WpnDmgScale (Ent (QI (E (G->self)->owner.bits ())), G->cvarh_vr_dmg_rocket, 100.0f);
	float damg = (100.0f + (qbi::random () * 20.0f)) * rocketScale;
	// VR: every projectile's hit (where it struck; its blast pops and pushes)
	qc::VR_Proj_Begin (game::self (), qk::QVR_PROJ_BLAST, damg);
	if (E (G->other)->health != 0.0f)
	{
		if (qc::VR_IsShambler (G->other) != 0.0f)
		{
			// mostly immune
			damg = damg * 0.5f;
		}
		const gibblast::Scope gibScope (E (G->self)->origin);
		const gibblast::DirectScope directHit (G->other, G->self, Ent (QI (E (G->self)->owner.bits ())));
		qc::T_Damage (G->other, G->self, Ent (QI (E (G->self)->owner.bits ())), damg);
	}
	qc::VR_Proj_End ();
	qc::T_RadiusDamage (G->self, Ent (QI (E (G->self)->owner.bits ())), 120.0f * rocketScale, G->other);
	game::self ().set (&qfields::origin, E (G->self)->origin - (8.0f * qbi::normalize (E (G->self)->velocity)));
	qc::WriteByte (to::everyoneLossy (), qk::SVC_TEMPENTITY);
	qc::WriteByte (to::everyoneLossy (), TE_EXPLOSION);
	qc::WriteVec3 (to::everyoneLossy (), E (G->self)->origin);
	qc::BecomeExplosion (game::self ());
}

// weapons.qc:2716
Ent VR_LaunchRocket (Ent shooter, glm::vec3 org, glm::vec3 dir)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_LaunchRocket);
	int missile = bi::spawn ().ofs ();
	Ent (missile).set (&qfields::owner, shooter);
	Ent (missile).set (&qfields::movetype, qk::MOVETYPE_FLYMISSILE);
	Ent (missile).set (&qfields::solid, qk::SOLID_BBOX);
	Ent (missile).set (&qfields::classname, qstr::missile);
	glm::vec3 v0 = qbi::normalize (dir) * 1000.0f;
	Ent (missile).set (&qfields::velocity, v0);
	Ent (missile).set (&qfields::angles, bi::vectoangles (E (missile)->velocity));
	Ent (missile).set (&qfields::touch, game::Fn (fnum::T_MissileTouch));
	Ent (missile).set (&qfields::nextthink, G->time + 5.0f);
	Ent (missile).set (&qfields::think, game::Fn (fnum::SUB_Remove));
	bi::setmodel (Ent (missile), qstr::progs_missile_mdl);
	bi::setsize (Ent (missile), glm::vec3 (0.0f, 0.0f, 0.0f), glm::vec3 (0.0f, 0.0f, 0.0f));
	bi::setorigin (Ent (missile), org);
	return Ent (missile);
}

// weapons.qc:2737
Ent VR_FireRocketMissile (float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FireRocketMissile);
	const Ent self = game::self ();
	int missile = bi::spawn ().ofs ();
	Ent (missile).set (&qfields::owner, G->self);
	Ent (missile).set (&qfields::movetype, qk::MOVETYPE_FLYMISSILE);
	Ent (missile).set (&qfields::solid, qk::SOLID_BBOX);
	Ent (missile).set (&qfields::classname, qstr::missile);
	glm::vec3 v0 = qc::VRGetWeaponFireRotFwd (self, xHand) * 1000.0f;
	Ent (missile).set (&qfields::velocity, v0);
	Ent (missile).set (&qfields::angles, bi::vectoangles (E (missile)->velocity));
	Ent (missile).set (&qfields::touch, game::Fn (fnum::T_MissileTouch));
	QSETV (OFS_RETURN, qc::vrProjectileVelocity (self, xHand, qk::VR_PROJK_ROCKET));
	Ent (missile).set (&qfields::velocity, E (missile)->velocity + QV (OFS_RETURN));
	Ent (missile).set (&qfields::nextthink, G->time + 5.0f);
	Ent (missile).set (&qfields::think, game::Fn (fnum::SUB_Remove));
	bi::setmodel (Ent (missile), qstr::progs_missile_mdl);
	bi::setsize (Ent (missile), glm::vec3 (0.0f, 0.0f, 0.0f), glm::vec3 (0.0f, 0.0f, 0.0f));
	bi::setorigin (Ent (missile),
	               (self->muzzlepos * float (xHand != qk::cVR_OffHand)) +
	                   (self->offmuzzlepos * float (xHand == qk::cVR_OffHand)));
	// behind what the muzzle is inside (VR_ShotPlace)
	qc::VR_ShotLaunched (self, Ent (missile), xHand);
	// QVR: its line passing near a monster alerts it (vr_stealth.qc)
	qc::VR_Stealth_GrazeMissile (Ent (missile));
	return Ent (missile);
}

// weapons.qc:2764
Ent W_FireRocket (float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::W_FireRocket);
	const Ent self = game::self ();
	qc::delAmmoOrClipAndUpdateCounter (self, xHand, qk::AID_ROCKETS, 1.0f);
	qc::sound (G->self,
	           (xHand != qk::cVR_OffHand) + (qk::CHAN_WEAPON2 * (xHand == qk::cVR_OffHand)),
	           qstr::weapons_sgun1_wav,
	           1.0f,
	           qk::ATTN_NORM);
	QSETF (G->self, fld::punchangle_x, 198307, -2.0f);
	int missile = qc::VR_FireRocketMissile (xHand).ofs ();
	// VR: its drawn kick and muzzle flash (vr_weaponfx.cpp)
	qc::VR_WeaponFired (self, xHand);
	qc::VRGunHaptic (self, xHand, 0.5f, 75.0f, 1.0f);
	bi::particle2 ((self->muzzlepos * float (xHand != qk::cVR_OffHand)) +
	                   (self->offmuzzlepos * float (xHand == qk::cVR_OffHand)),
	               glm::vec3 (0.0f, 0.0f, 0.0f),
	               qk::QVR_PARTICLE_PRESET_GUNSMOKE,
	               3.0f);
	return Ent (missile);
}

// weapons.qc:2796
float VR_LightningHit (Ent t, Ent from, float damage, glm::vec3 xDir)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_LightningHit);
	glm::vec3 at = G->trace_endpos;
	// (killed by it, or struck dead: VR_Shock_Hit)
	float shockAlive = E (t)->health > 0.0f;
	if ((float)((int)E (t)->flags & (int)qk::FL_MONSTER) || E (t)->vr_corpse)
	{
		bi::bodyshock (t, 0.75f);
	}
	if ((float)((int)E (t)->flags & (int)qk::FL_CLIENT) && shockAlive)
	{
		// VR: arcs over the struck player's arms and body (vr_shock_self_time)
		bi::playershock (t, damage, at);
	}
	float pop = qc::VR_Decap_BoltArm (game::self (), t, at, xDir, damage);
	// (a corpse's head or limb struck wears down: VR_Limb_CorpseWear)
	G->vr_limb_wear_at = at;
	G->vr_limb_wear_ent = t;
	G->vr_limb_wear_time = G->time;
	// AD support: lightning is cells to AD's ammo resistance (vr_ad_player.qc)
	G->vr_ad_ammo = qk::AD_AMMO_CELLS;
	float r = qc::T_Damage (t, from, from, damage);
	G->vr_ad_ammo = 0.0f;
	G->vr_limb_wear_ent = G->world;
	// VR: lightning's lasting shock (vr_shock.qc)
	qc::VR_Shock_Hit (t, shockAlive, at, xDir);
	if (pop != 0.0f)
	{
		qc::VR_Decap_After (t);
	}
	G->trace_ent = t;
	G->trace_endpos = at;
	return r;
}

// weapons.qc:2835
void LightningDamage (glm::vec3 p1, glm::vec3 p2, Ent from, float damage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::LightningDamage);
	// QVR: the beam passing near a monster alerts it (vr_stealth.qc)
	qc::VR_Stealth_Graze (p1, p2, from, G->world);
	glm::vec3 f = p2 - p1;
	qbi::normalize (f);
	f.x = 0.0f - f.y;
	f.y = f.x;
	f.z = 0.0f;
	f = f * 16.0f;
	int e2 = G->world.ofs ();
	int e1 = G->world.ofs ();
	// VR: a bolt into water, whoever's, electrifies its surface
	qc::VR_LGWater_Zap (p1, p2);
	// VR: and on a surface leaves a lasting burn
	qc::VR_Lightning_Burn (game::self (), p1, p2);
	float lc = bi::lagcompbegin (G->self);
	// traceline(p1, p2, MOVE_HITGIBS | MOVE_HITMODEL | vr_lightning_hitpass, self); // VR: gibs and heads too (vr_gib_destroy), monsters' models (precise hits),
	bi::traceline (p1, p2, (float)((int)768.0f | (int)G->vr_lightning_hitpass), G->self);
	// QVR: the beam's end on a lamp of a light texture (shootlights, vr_shootlights.cpp)
	if (G->trace_fraction < 1.0f)
		qvr::shootlights::projectile (G->trace_endpos, p2 - p1, damage, G->trace_ent.ed ());
	qc::VR_ShotPush (G->trace_ent, p1, G->trace_endpos, p2 - p1, qk::QVR_SHOTPUSH_LIGHTNING, damage / 30.0f);
	// and one held in the other hand
	qc::VR_Gib_TraceHeld (game::self (), p1, p2);
	// VR: through a held weapon or its hand (vr_armedgrunt_shot.qc)
	qc::VR_AGS_Shot (from, p1, G->trace_endpos, p2 - p1, damage, qk::QVR_AGS_LIGHTNING);
	// ... or a player's (vr_playerdisarm.qc)
	qc::VR_PD_Shot (from, p1, G->trace_endpos, p2 - p1, damage, qk::QVR_AGS_LIGHTNING);
	if (E (G->trace_ent)->takedamage && !E (G->trace_ent)->wetsuit_finished)
	{
		if (qc::VR_LightningHit (G->trace_ent, from, damage, p2 - p1) != 0.0f)
		{
			qc::VR_HitBloodSplash (G->trace_ent, G->trace_endpos, damage * 5.0f);
		}
		if (QCPP_SEQ (E (G->self)->classname, qstr::player))
		{
			if (QCPP_SEQ (E (G->other)->classname, qstr::player))
			{
				QSETF (G->trace_ent, fld::velocity_z, 198467, E (G->trace_ent)->velocity.z + 400.0f);
			}
		}
	}
	e1 = G->trace_ent.ofs ();
	// traceline(p1 + f, p2 + f, MOVE_HITGIBS | MOVE_HITMODEL | vr_lightning_hitpass, self);
	bi::traceline (p1 + f, p2 + f, (float)((int)768.0f | (int)G->vr_lightning_hitpass), G->self);
	if ((G->trace_ent.ofs () != e1) && E (G->trace_ent)->takedamage && !E (G->trace_ent)->wetsuit_finished)
	{
		if (qc::VR_LightningHit (G->trace_ent, from, damage, p2 - p1) != 0.0f)
		{
			qc::VR_HitBloodSplash (G->trace_ent, G->trace_endpos, damage * 5.0f);
		}
	}
	e2 = G->trace_ent.ofs ();
	// traceline(p1 - f, p2 - f, MOVE_HITGIBS | MOVE_HITMODEL | vr_lightning_hitpass, self);
	bi::traceline (p1 - f, p2 - f, (float)((int)768.0f | (int)G->vr_lightning_hitpass), G->self);
	if ((G->trace_ent.ofs () != e1) && (G->trace_ent.ofs () != e2) && E (G->trace_ent)->takedamage &&
	    !E (G->trace_ent)->wetsuit_finished)
	{
		if (qc::VR_LightningHit (G->trace_ent, from, damage, p2 - p1) != 0.0f)
		{
			qc::VR_HitBloodSplash (G->trace_ent, G->trace_endpos, damage * 5.0f);
		}
	}
	if (lc != 0.0f)
	{
		bi::lagcompend ();
	}
}

// weapons.qc:2912
glm::vec3 VR_LGWater_Zap (glm::vec3 xFrom, glm::vec3 xEnd)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_LGWater_Zap);
	glm::vec3 at = bi::liquidentry (xFrom, xEnd);
	if (qvne (at, xFrom) && qbi::cvar_hget (G->cvarh_vr_lg_water))
	{
		bi::dprint (bi::sprintf (qstr::lgwater_electrified_at_v_nl, at));
		// watershock(QVR_SHOCK_SURFACE, at, max(1, cvar_hget(cvarh_vr_lg_water_radius)), 0.3);
		bi::watershock (1.0f, at, qbi::max_ (1.0f, qbi::cvar_hget (G->cvarh_vr_lg_water_radius)), 0.300000012f);
	}
	return at;
}

// weapons.qc:2926
void VR_Lightning_Burn (Ent self, glm::vec3 xFrom, glm::vec3 xEnd)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Lightning_Burn);
	glm::vec3 oldEnd = G->trace_endpos;
	int oldEnt = G->trace_ent.ofs ();
	float oldFraction = G->trace_fraction;
	glm::vec3 along = qbi::normalize (xEnd - xFrom);
	bi::traceline (xFrom, xEnd + (along * 8.0f), 1.0f, self);
	if ((G->trace_fraction < 1.0f) && (!G->trace_startsolid))
	{
		bi::particle2 (G->trace_endpos, along * 2.0f, qk::QVR_PARTICLE_PRESET_LIGHTNING, 0.0f);
	}
	G->trace_endpos = oldEnd;
	G->trace_ent = Ent (oldEnt);
	G->trace_fraction = oldFraction;
}

// weapons.qc:2942
void VR_LGWater_ZapBelow (glm::vec3 xAt)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_LGWater_ZapBelow);
	glm::vec3 ternary;
	float inLiquid = qc::VR_Liquid_Is (bi::pointcontents (xAt));
	if (inLiquid != 0.0f)
	{
		ternary = glm::vec3 (0.0f, 0.0f, 256.0f);
	}
	else
	{
		ternary = glm::vec3 (0.0f, 0.0f, -64.0f);
	}
	qc::VR_LGWater_Zap (xAt, xAt + ternary);
}

// weapons.qc:2960
float VR_LGWater_Spread (glm::vec3 xAt, float xDamage, float xRadius, Ent xSkip)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_LGWater_Spread);
	float t90;
	float falloff = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_lg_water_falloff));
	float hurt = 0.0f;
	// a wetsuit keeps it off (T_DamageImpl)
	G->discharged = 1.0f;
	// (listed first: a victim that blows up, an explosive box, links .chain anew, as in T_RadiusDamage)
	RadiusList victims (xAt, xRadius);
	int head = victims.next ();
	while (frame.turn () && head)
	{
		float t0 = (head != xSkip.ofs ()) && E (head)->takedamage;
		if (QI (t0))
		{
			t90 = qc::VR_Liquid_Touches (Ent (head));
		}
		if (t0 && t90)
		{
			glm::vec3 mid = (E (head)->absmin + E (head)->absmax) * 0.5f;
			float share = 1.0f - qbi::min_ (1.0f, qbi::vlen (mid - xAt) / xRadius);
			float damage = xDamage;
			if (falloff > 0.0f)
			{
				damage = xDamage * bi::pow (share, falloff);
			}
			bi::traceline (xAt, mid, 1.0f, G->world);
			if ((damage >= 1.0f) && (G->trace_fraction == 1.0f))
			{
				bi::dprint (
				    bi::sprintf (qstr::lgwater_s_takes_g_at_g, E (head)->classname.bits (), damage, qbi::vlen (mid - xAt)));
				bi::particle2 (mid, glm::vec3 (0.0f, 0.0f, 0.0f), qk::QVR_PARTICLE_PRESET_SPARKS, 6.0f);
				t0 = (float)((int)E (head)->flags & (int)qk::FL_CLIENT);
				if (t0 && (t0 != 0.0f) && (E (head)->health > 0.0f) && !E (head)->wetsuit_finished)
				{
					// (arcs over that player's arms and body)
					bi::playershock (Ent (head), damage, mid);
				}
				qc::T_Damage (Ent (head), G->self, G->self, damage);
				hurt = hurt + 1.0f;
			}
		}
		head = victims.next ();
	}
	G->discharged = 0.0f;
	return hurt;
}

// weapons.qc:2997
void VR_LGWater_DropAll (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_LGWater_DropAll);
	// what is carried, in one hand or both, drops with the motion it had
	qc::VR_Carry_Dead (self);
	float hand = 0.0f;
	while (frame.turn () && (hand < 2.0f))
	{
		if (!(((self->weapon * (hand != qk::cVR_OffHand)) + (self->weapon2 * (hand == qk::cVR_OffHand))) == 0.0f))
		{
			float t13 = (self->weapon * (hand != qk::cVR_OffHand)) + (self->weapon2 * (hand == qk::cVR_OffHand));
			qc::DropWeaponInHand (self,
			                      self,
			                      hand,
			                      t13,
			                      (self->weaponflags * (hand != qk::cVR_OffHand)) +
			                          (self->weaponflags2 * (hand == qk::cVR_OffHand)));
		}
		// (the lightning gun's loop stops)
		qc::player_run (self, hand);
		hand = hand + 1.0f;
	}
}

// weapons.qc:3012
float VR_LGWater_ShockAt (float xHand, glm::vec3 xAt, float xCells, float xWeapon)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_LGWater_ShockAt);
	glm::vec3 muzzle = xAt;
	float t1 = qc::VR_Liquid_Is (bi::pointcontents ((E (G->self)->handpos * float (xHand != qk::cVR_OffHand)) +
	                                                (E (G->self)->offhandpos * float (xHand == qk::cVR_OffHand))));
	if (!(t1 != 0.0f))
	{
		F (OFS_RETURN) = qc::VR_Liquid_Is (bi::pointcontents (muzzle));
	}
	float handIn = t1 || F (OFS_RETURN);
	float bodyIn = E (G->self)->waterlevel > 1.0f;
	if ((!handIn) && (!bodyIn))
	{
		return 0.0f;
	}
	// the bolt that shorts out
	qc::delAmmoOrClipAndUpdateCounter (game::self (), xHand, qk::AID_CELLS, xCells);
	// (the shock's: the player's, its inflictor)
	qc::VR_DamageCredit_FromHand (G->self, G->self, xHand);
	float radius = qbi::max_ (1.0f, qbi::cvar_hget (G->cvarh_vr_lg_water_radius));
	bi::dprint (bi::sprintf (qstr::lgwater_shock_hand_g_in_g, xHand, handIn, bodyIn, E (G->self)->waterlevel, xWeapon));
	qc::sound (G->self, qk::CHAN_AUTO, qstr::misc_power_wav, 1.0f, qk::ATTN_NORM);
	qc::sound (G->self, qk::CHAN_BODY, qstr::weapons_lhit_wav, 1.0f, qk::ATTN_NORM);
	bi::particle2 (muzzle, glm::vec3 (0.0f, 0.0f, 0.0f), qk::QVR_PARTICLE_PRESET_LIGHTNING, 60.0f);
	bi::particle2 (muzzle, glm::vec3 (0.0f, 0.0f, 0.0f), qk::QVR_PARTICLE_PRESET_SPARKS, 24.0f);
	bi::watershock (qk::QVR_SHOCK_SELF, muzzle, radius, 1.20000005f);
	bi::watershock (qk::QVR_SHOCK_BURST, muzzle, radius, 0.600000024f);
	// (and the water's surface over it)
	qc::VR_LGWater_ZapBelow (muzzle);
	bi::haptic (qk::cVR_MainHand, 0.0f, 0.600000024f, 120.0f, 1.0f);
	bi::haptic (qk::cVR_OffHand, 0.0f, 0.600000024f, 120.0f, 1.0f);
	QSETF (G->self, fld::punchangle_x, 198823, -6.0f);
	qc::VR_LGWater_DropAll (game::self ());
	qc::VR_LGWater_Spread (muzzle, qbi::cvar_hget (G->cvarh_vr_lg_water_damage), radius, G->self);
	float selfDamage = qbi::cvar_hget (G->cvarh_vr_lg_water_self_damage);
	float before = E (G->self)->health;
	G->discharged = 1.0f;
	qc::T_Damage (G->self, G->self, G->self, selfDamage);
	G->discharged = 0.0f;
	bi::dprint (bi::sprintf (qstr::lgwater_you_take_g_health_g, selfDamage, before, E (G->self)->health));
	return 1.0f;
}

// weapons.qc:3051
float VR_LGWater_Shock (float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_LGWater_Shock);
	return qc::VR_LGWater_ShockAt (xHand,
	                               (E (G->self)->muzzlepos * float (xHand != qk::cVR_OffHand)) +
	                                   (E (G->self)->offmuzzlepos * float (xHand == qk::cVR_OffHand)),
	                               1.0f,
	                               qk::IT_LIGHTNING);
}

// weapons.qc:3058
void VR_LGWater_Beam (glm::vec3 xMuzzle, glm::vec3 xEnd)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_LGWater_Beam);
	glm::vec3 at = bi::liquidentry (xMuzzle, xEnd);
	if (qveq (at, xMuzzle))
	{
		return;
	}
	glm::vec3 oldEnd = G->trace_endpos;
	int oldEnt = G->trace_ent.ofs ();
	float oldFraction = G->trace_fraction;
	float radius = qbi::max_ (1.0f, qbi::cvar_hget (G->cvarh_vr_lg_water_radius));
	qc::VR_LGWater_Spread (at, qbi::cvar_hget (G->cvarh_vr_lg_water_tick_damage), radius, G->world);
	G->trace_endpos = oldEnd;
	G->trace_ent = Ent (oldEnt);
	G->trace_fraction = oldFraction;
}

// weapons.qc:3082
void VR_LGWater_Splash (Ent self, glm::vec3 xMuzzle, glm::vec3 xEnd)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_LGWater_Splash);
	int ternary;
	glm::vec3 at = bi::liquidentry (xMuzzle, xEnd);
	if (qveq (at, xMuzzle))
	{
		return;
	}
	float snd = qk::QVR_SPLASH_SILENT;
	if (G->time >= self->vr_lg_splash_time)
	{
		snd = qk::QVR_SPLASH_SHOT;
		self.set (&qfields::vr_lg_splash_time, G->time + 0.300000012f);
	}
	if (snd == qk::QVR_SPLASH_SHOT)
	{
		ternary = qstr::plip.id ();
	}
	else
	{
		ternary = qstr::empty.id ();
	}
	bi::dprint (bi::sprintf (qstr::lgsplash_at_v_s_nl, at, ternary));
	bi::watersplash (at, qbi::normalize (xEnd - xMuzzle), 8.0f, snd);
}

// weapons.qc:3099
void W_FireLightning (float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::W_FireLightning);
	float ternary_77530;
	if (qc::getCurrentAmmoOrClip (game::self (), xHand) < 1.0f)
	{
		return;
	}
	// (the bolt's and the discharge's inflictor: the player; vr_dmgcredit.qc)
	qc::VR_DamageCredit_FromHand (G->self, G->self, xHand);
	float t0 = qbi::cvar_hget (G->cvarh_vr_lg_water);
	if (t0 != 0.0f)
	{
		F (OFS_RETURN) = qc::VR_LGWater_Shock (xHand);
	}
	if (t0 && F (OFS_RETURN))
	{
		return;
	}
	if (E (G->self)->waterlevel > 1.0f)
	{
		float cells = E (G->self)->ammo_cells;
		game::self ().set (&qfields::ammo_cells, 0.0f);
		G->discharged = 1.0f;
		qc::T_RadiusDamage (G->self, G->self, 35.0f * cells, G->world);
		G->discharged = 0.0f;
		qc::W_SetCurrentAmmo (game::self ());
		return;
	}
	if (E (G->self)->t_width < G->time)
	{
		qc::sound (G->self,
		           (xHand != qk::cVR_OffHand) + (qk::CHAN_WEAPON2 * (xHand == qk::cVR_OffHand)),
		           qstr::weapons_lhit_wav,
		           1.0f,
		           qk::ATTN_NORM);
		game::self ().set (&qfields::t_width, G->time + 0.600000024f);
	}
	QSETF (G->self, fld::punchangle_x, 198977, -2.0f);
	qc::delAmmoOrClipAndUpdateCounter (game::self (), xHand, qk::AID_CELLS, 1.0f);
	glm::vec3 org = (E (G->self)->muzzlepos * float (xHand != qk::cVR_OffHand)) +
	                (E (G->self)->offmuzzlepos * float (xHand == qk::cVR_OffHand));
	bi::makeforward (qc::VRGetWeaponFireRot (game::self (), xHand));
	glm::vec3 from = qc::VR_ShotBackPoint (game::self (), xHand, org, G->v_forward);
	// traceline(from, org + v_forward*600, TRUE | MOVE_PORTALS, self);
	bi::traceline (from, org + (G->v_forward * 600.0f), 4097.0f, G->self);
	float through = bi::portal_crossings () > 0.0f;
	// (the gun held through a gate: the bolt may strike you from the start)
	float fromImage = bi::portal_from_image ();
	glm::vec3 boltEnd = G->trace_endpos;
	glm::vec3 gateIn = through != 0.0f ? bi::portal_entry (0.0f) : boltEnd;
	glm::vec3 boltFrom = through != 0.0f ? bi::portal_exit (bi::portal_crossings () - 1.0f) : org;
	glm::vec3 boltDir = through != 0.0f ? bi::portal_turn (G->v_forward) : G->v_forward;
	if (qbi::cvar_hget (G->cvarh_vr_lg_water) != 0.0f)
	{
		// into water from the open: electrified
		qc::VR_LGWater_Beam (boltFrom, boltEnd);
	}
	// and a splash where it goes in
	qc::VR_LGWater_Splash (game::self (), boltFrom, boltEnd);
	bi::particle2 (boltEnd, glm::vec3 (0.0f, 0.0f, 0.0f), qk::QVR_PARTICLE_PRESET_LIGHTNING, 60.0f);
	bi::particle2 (boltEnd, glm::vec3 (0.0f, 0.0f, 0.0f), qk::QVR_PARTICLE_PRESET_SMOKE, 1.0f);
	bi::particle2 (boltEnd, glm::vec3 (0.0f, 0.0f, 0.0f), qk::QVR_PARTICLE_PRESET_SPARKS, 12.0f);
	qc::VR_Hit_Begin (qk::QVR_HITKIND_SHOT, xHand, glm::vec3 (0.0f, 0.0f, 0.0f), boltDir);
	// (head pops)
	G->vr_decap_weapon = qk::QVR_DECAP_LIGHTNING;
	if (fromImage != 0.0f)
	{
		ternary_77530 = MOVE_HITPASS;
	}
	else
	{
		ternary_77530 = 0.0f;
	}
	G->vr_lightning_hitpass = ternary_77530;
	float selfStruck = ((!through) && (!fromImage)) && qc::VR_SelfShot_Segment (G->self, xHand, org, boltEnd);
	if (selfStruck != 0.0f)
	{
		// (LightningDamage's bolt reaches 4 on)
		boltEnd = G->vr_ss_at - (boltDir * 4.0f);
	}
	if (through != 0.0f)
	{
		// the piece on this side
		qc::LightningDamage (from, gateIn, G->self, qbi::cvar_hget (G->cvarh_vr_dmg_lightning));
		from = boltFrom;
		// (the far piece strikes you too: your own image)
		G->vr_lightning_hitpass = MOVE_HITPASS;
	}
	qc::LightningDamage (from, boltEnd + (boltDir * 4.0f), G->self, qbi::cvar_hget (G->cvarh_vr_dmg_lightning));
	if (selfStruck != 0.0f)
	{
		// (VR_LightningHit's point)
		G->trace_endpos = G->vr_ss_at;
		qc::VR_LightningHit (G->self, G->self, qbi::cvar_hget (G->cvarh_vr_dmg_lightning), boltDir);
	}
	G->vr_lightning_hitpass = 0.0f;
	G->vr_decap_weapon = 0.0f;
	qc::VR_Hit_End ();
	// VR: its drawn kick and muzzle flash (vr_weaponfx.cpp)
	qc::VR_WeaponFired (game::self (), xHand);
	qc::VRGunHaptic (game::self (), xHand, 0.400000006f, 175.0f, 1.0f);
	bi::particle2 (org, glm::vec3 (0.0f, 0.0f, 0.0f), qk::QVR_PARTICLE_PRESET_GUNSMOKE, 1.0f);
}

// weapons.qc:3192
void GrenadeExplode ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::GrenadeExplode);
	F (OFS_PARM0) = E (G->self)->owner.bits ();
	F (OFS_PARM1) = G->cvarh_vr_dmg_grenade;
	F (OFS_PARM2) = 120.0f;
	QCPP_CALL (199139, 3, game::entry<qc::VR_WpnDmg>);
	F (OFS_PARM1) = E (G->self)->owner.bits ();
	I (OFS_PARM0) = G->self.ofs ();
	F (OFS_PARM2) = F (OFS_RETURN);
	I (OFS_PARM3) = G->world.ofs ();
	QCPP_CALL (199144, 4, game::entry<qc::T_RadiusDamage>);
	qc::WriteByte (to::everyoneLossy (), qk::SVC_TEMPENTITY);
	qc::WriteByte (to::everyoneLossy (), TE_EXPLOSION);
	qc::WriteVec3 (to::everyoneLossy (), E (G->self)->origin);
	qc::BecomeExplosion (game::self ());
}

// weapons.qc:3203
void GrenadeTouch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::GrenadeTouch);
	if (qc::VR_OwnerSpared (game::self (), G->other) != 0.0f)
	{
		// don't explode on owner (QVR: unless through a teleporter)
		return;
	}
	if (qc::VR_WallTorch_OnWall (G->other) != 0.0f)
	{
		qc::VR_WallTorch_KnockOff (G->other, G->self, qbi::normalize (E (G->self)->velocity));
		// retain the grenade's bounce and its original fuse
		return;
	}
	// VR: every projectile's hit (where it struck: its blast's pops are its own)
	qc::VR_Proj_Begin (game::self (), qk::QVR_PROJ_BLAST, 0.0f);
	qc::VR_Proj_End ();
	if ((E (G->other)->takedamage == qk::DAMAGE_AIM) && E (G->other)->mg3_chthon)
	{
		float gd = qc::VR_WpnDmg (Ent (QI (E (G->self)->owner.bits ())), G->cvarh_vr_dmg_grenade, 120.0f);
		qc::T_Damage (G->other, G->self, Ent (QI (E (G->self)->owner.bits ())), gd);
		qc::T_RadiusDamage (G->self, Ent (QI (E (G->self)->owner.bits ())), gd, G->other);
		qc::WriteByte (to::everyoneLossy (), qk::SVC_TEMPENTITY);
		qc::WriteByte (to::everyoneLossy (), TE_EXPLOSION);
		qc::WriteVec3 (to::everyoneLossy (), E (G->self)->origin);
		qc::BecomeExplosion (game::self ());
		return;
	}
	if (E (G->other)->takedamage == qk::DAMAGE_AIM)
	{
		if (qc::MG3_Shub_Is (G->other) != 0.0f)
		{
			// (Dawn of the Machine's Shub: the hit hers, the blast without her: vr_mg3_shub.qc)
			qc::MG3_Shub_GrenadeHit ();
			return;
		}
		// HONEY: else it bounces off what its weapon can't hurt
		if (qc::VR_DamageCredit_Accepts (G->other, G->self) != 0.0f)
		{
			const gibblast::DirectScope directHit (G->other, G->self, Ent (QI (E (G->self)->owner.bits ())));
			qc::GrenadeExplode ();
		}
		return;
	}
	if (qbi::vlen (E (G->self)->velocity) > 10.0f)
	{
		// bounce sound
		qc::sound (G->self, qk::CHAN_WEAPON, qstr::weapons_bounce_wav, 1.0f, qk::ATTN_NORM);
	}
	if (qveq (E (G->self)->velocity, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		game::self ().set (&qfields::avelocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	}
}

// weapons.qc:3260
Ent VR_FireGrenadeMissile (float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FireGrenadeMissile);
	const Ent self = game::self ();
	glm::vec3 v1;
	int missile = bi::spawn ().ofs ();
	Ent (missile).set (&qfields::owner, G->self);
	Ent (missile).set (&qfields::movetype, qk::MOVETYPE_BOUNCE);
	Ent (missile).set (&qfields::solid, qk::SOLID_BBOX);
	Ent (missile).set (&qfields::classname, qstr::grenade);
	glm::vec3 v0 = qc::VRGetWeaponFireRot (self, xHand);
	bi::makevectors (v0);
	if (!((!(float)((int)self->vrbits0 & (int)qk::QVR_VRBITS0_HANDSTRACKED)) != 0.0f))
	{
		if (v0.x != 0.0f)
		{
			v1 = G->v_forward * 600.0f;
			v1 = v1 + ((qc::crandom () * G->v_right) * 10.0f);
			Ent (missile).set (&qfields::velocity, v1 + ((qc::crandom () * G->v_up) * 10.0f));
		}
		else
		{
			Ent (missile).set (&qfields::velocity, G->v_forward * 600.0f);
		}
		QSETV (OFS_RETURN, qc::vrProjectileVelocity (self, xHand, qk::VR_PROJK_LOBBED));
		Ent (missile).set (&qfields::velocity, E (missile)->velocity + QV (OFS_RETURN));
	}
	else if (v0.x != 0.0f)
	{
		v1 = (G->v_forward * 600.0f) + (G->v_up * 200.0f);
		v1 = v1 + ((qc::crandom () * G->v_right) * 10.0f);
		Ent (missile).set (&qfields::velocity, v1 + ((qc::crandom () * G->v_up) * 10.0f));
	}
	else
	{
		Ent (missile).set (&qfields::velocity, G->v_forward * 600.0f);
		QSETF (missile, fld::velocity_z, 199303, 200.0f);
	}
	Ent (missile).set (&qfields::avelocity, glm::vec3 (300.0f, 300.0f, 300.0f));
	Ent (missile).set (&qfields::angles, bi::vectoangles (E (missile)->velocity));
	Ent (missile).set (&qfields::touch, game::Fn (fnum::GrenadeTouch));
	// (every grenade's: the hand grenade's and the ogre's too)
	float t94 = qc::VR_Grenade_Fuse ();
	Ent (missile).set (&qfields::nextthink, G->time + t94);
	Ent (missile).set (&qfields::think, game::Fn (fnum::GrenadeExplode));
	bi::setmodel (Ent (missile), qstr::progs_grenade_mdl);
	bi::setsize (Ent (missile), glm::vec3 (0.0f, 0.0f, 0.0f), glm::vec3 (0.0f, 0.0f, 0.0f));
	bi::setorigin (Ent (missile),
	               (self->muzzlepos * float (xHand != qk::cVR_OffHand)) +
	                   (self->offmuzzlepos * float (xHand == qk::cVR_OffHand)));
	// behind what the muzzle is inside (VR_ShotPlace)
	qc::VR_ShotLaunched (self, Ent (missile), xHand);
	// QVR: its line passing near a monster alerts it (vr_stealth.qc)
	qc::VR_Stealth_GrazeMissile (Ent (missile));
	// QVR: catchable too with vr_grenade_catch 2
	qc::VR_Grenade_Make (Ent (missile), game::Fn (fnum::GrenadeExplode), E (missile)->nextthink - G->time, 1.0f);
	return Ent (missile);
}

// weapons.qc:3316
void W_FireGrenade (float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::W_FireGrenade);
	const Ent self = game::self ();
	qc::delAmmoOrClipAndUpdateCounter (self, xHand, qk::AID_ROCKETS, 1.0f);
	qc::sound (G->self,
	           (xHand != qk::cVR_OffHand) + (qk::CHAN_WEAPON2 * (xHand == qk::cVR_OffHand)),
	           qstr::weapons_grenade_wav,
	           1.0f,
	           qk::ATTN_NORM);
	QSETF (G->self, fld::punchangle_x, 199363, -2.0f);
	qc::VR_FireGrenadeMissile (xHand);
	// VR: its drawn kick and muzzle flash (vr_weaponfx.cpp)
	qc::VR_WeaponFired (self, xHand);
	qc::VRGunHaptic (self, xHand, 0.400000006f, 75.0f, 1.0f);
	bi::particle2 ((self->muzzlepos * float (xHand != qk::cVR_OffHand)) +
	                   (self->offmuzzlepos * float (xHand == qk::cVR_OffHand)),
	               glm::vec3 (0.0f, 0.0f, 0.0f),
	               qk::QVR_PARTICLE_PRESET_GUNSMOKE,
	               2.0f);
}

// weapons.qc:3331
void ProximityExplode ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ProximityExplode);
	F (OFS_PARM0) = E (G->self)->owner.bits ();
	F (OFS_PARM1) = G->cvarh_vr_dmg_proximity;
	F (OFS_PARM2) = 95.0f;
	QCPP_CALL (199389, 3, game::entry<qc::VR_WpnDmg>);
	F (OFS_PARM1) = E (G->self)->owner.bits ();
	I (OFS_PARM0) = G->self.ofs ();
	F (OFS_PARM2) = F (OFS_RETURN);
	I (OFS_PARM3) = G->world.ofs ();
	QCPP_CALL (199394, 4, game::entry<qc::T_RadiusDamage>);
	qc::WriteByte (to::everyoneLossy (), qk::SVC_TEMPENTITY);
	qc::WriteByte (to::everyoneLossy (), TE_EXPLOSION);
	qc::WriteVec3 (to::everyoneLossy (), E (G->self)->origin);
	qc::BecomeExplosion (game::self ());
}

// weapons.qc:3349
void ProximityGrenadeExplode (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ProximityGrenadeExplode);
	self.set (&qfields::takedamage, qk::DAMAGE_NO);
	G->NumProximityGrenades = G->NumProximityGrenades - 1.0f;
	self.set (&qfields::deathtype, qstr::exploding);
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	self.set (&qfields::owner, self->lastvictim);
	self.set (&qfields::think, game::Fn (fnum::ProximityExplode));
}

// weapons.qc:3364
void ProximityGrenadeTouch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ProximityGrenadeTouch);
	if (G->other == G->self)
	{
		return;
	}
	if (QCPP_SEQ (E (G->other)->classname, E (G->self)->classname))
	{
		return;
	}
	game::self ().set (&qfields::movetype, qk::MOVETYPE_TOSS);
	if (E (G->self)->state == 1.0f)
	{
		return;
	}
	if (qbi::vlen (E (G->other)->velocity) > 0.0f)
	{
		// VR: every projectile's hit (weapons.qc VR_Proj_Begin)
		qc::VR_Proj_Begin (game::self (), qk::QVR_PROJ_BLAST, 0.0f);
		const gibblast::DirectScope directHit (G->other, G->self, Ent (QI (E (G->self)->owner.bits ())));
		qc::ProximityGrenadeExplode (game::self ());
		QCALLD (E (G->self)->think);
		return;
	}
	if (E (G->other)->takedamage == qk::DAMAGE_AIM)
	{
		const gibblast::DirectScope directHit (G->other, G->self, Ent (QI (E (G->self)->owner.bits ())));
		qc::ProximityGrenadeExplode (game::self ());
		QCALLD (E (G->self)->think);
		return;
	}
	// bounce sound
	qc::sound (G->self, qk::CHAN_WEAPON, qstr::weapons_bounce_wav, 1.0f, qk::ATTN_NORM);
	game::self ().set (&qfields::movetype, qk::MOVETYPE_NONE);
	bi::setsize (G->self, glm::vec3 (-8.0f, -8.0f, -8.0f), glm::vec3 (8.0f, 8.0f, 8.0f));
	game::self ().set (&qfields::state, 1.0f);
	game::self ().set (&qfields::spawnmaster, G->other);
}

// weapons.qc:3400
void ProximityBomb ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ProximityBomb);
	if ((G->time > E (G->self)->delay) || (G->NumProximityGrenades > 15.0f) ||
	    (qbi::vlen (E (E (G->self)->spawnmaster)->velocity) > 0.0f))
	{
		qc::ProximityGrenadeExplode (game::self ());
		QCALLD (E (G->self)->think);
		return;
	}
	game::self ().set (&qfields::owner, G->world);
	game::self ().set (&qfields::takedamage, qk::DAMAGE_YES);
	RadiusList inRange (E (G->self)->origin, 140.0f);
	int head = inRange.next ();
	float blowup = 0.0f;
	while (frame.turn () && head)
	{
		// if((head != self) && (head.health > 0) && (head.flags & (FL_CLIENT|FL_MONSTER)) && (head.classname!=self.classname))
		if (((head != G->self.ofs ()) && (E (head)->health > 0.0f) && (float)((int)E (head)->flags & (int)40.0f)) &&
		    QCPP_SNE (E (head)->classname, E (G->self)->classname))
		{
			blowup = 1.0f;
		}
		if (QCPP_SEQ (E (head)->classname, QI (E (G->self)->classname.bits ())) && (E (head)->state == 0.0f))
		{
			blowup = 1.0f;
		}
		bi::traceline (E (G->self)->origin, E (head)->origin, 1.0f, G->self);
		if (G->trace_fraction != 1.0f)
		{
			blowup = 0.0f;
		}
		if (blowup == 1.0f)
		{
			qc::sound (G->self, qk::CHAN_WEAPON, qstr::hipweap_proxwarn_wav, 1.0f, qk::ATTN_NORM);
			qc::ProximityGrenadeExplode (game::self ());
			game::self ().set (&qfields::nextthink, G->time + 0.5f);
			return;
		}
		head = inRange.next ();
	}
	game::self ().set (&qfields::nextthink, G->time + 0.25f);
}

// weapons.qc:3442
void W_FireProximityGrenade (float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::W_FireProximityGrenade);
	const Ent self = game::self ();
	glm::vec3 v1;
	G->NumProximityGrenades = G->NumProximityGrenades + 1.0f;
	qc::delAmmoOrClipAndUpdateCounter (self, xHand, qk::AID_ROCKETS, 1.0f);
	qc::sound (G->self,
	           (xHand != qk::cVR_OffHand) + (qk::CHAN_WEAPON2 * (xHand == qk::cVR_OffHand)),
	           qstr::hipweap_proxbomb_wav,
	           1.0f,
	           qk::ATTN_NORM);
	QSETF (G->self, fld::punchangle_x, 199561, -2.0f);
	int missile = bi::spawn ().ofs ();
	Ent (missile).set (&qfields::owner, G->self);
	Ent (missile).set (&qfields::lastvictim, G->self);
	Ent (missile).set (&qfields::movetype, qk::MOVETYPE_TOSS);
	Ent (missile).set (&qfields::solid, qk::SOLID_BBOX);
	Ent (missile).set (&qfields::classname, qstr::proximity_grenade);
	Ent (missile).set (&qfields::takedamage, qk::DAMAGE_NO);
	Ent (missile).set (&qfields::health, 5.0f);
	Ent (missile).set (&qfields::state, 0.0f);
	glm::vec3 v0 = qc::VRGetWeaponFireRot (self, xHand);
	bi::makevectors (v0);
	if (!((!(float)((int)self->vrbits0 & (int)qk::QVR_VRBITS0_HANDSTRACKED)) != 0.0f))
	{
		if (v0.x != 0.0f)
		{
			v1 = G->v_forward * 600.0f;
			v1 = v1 + ((qc::crandom () * G->v_right) * 10.0f);
			Ent (missile).set (&qfields::velocity, v1 + ((qc::crandom () * G->v_up) * 10.0f));
		}
		else
		{
			Ent (missile).set (&qfields::velocity, G->v_forward * 600.0f);
		}
		QSETV (OFS_RETURN, qc::vrProjectileVelocity (self, xHand, qk::VR_PROJK_LOBBED));
		Ent (missile).set (&qfields::velocity, E (missile)->velocity + QV (OFS_RETURN));
	}
	else if (v0.x != 0.0f)
	{
		v1 = (G->v_forward * 600.0f) + (G->v_up * 200.0f);
		v1 = v1 + ((qc::crandom () * G->v_right) * 10.0f);
		Ent (missile).set (&qfields::velocity, v1 + ((qc::crandom () * G->v_up) * 10.0f));
	}
	else
	{
		Ent (missile).set (&qfields::velocity, G->v_forward * 600.0f);
		QSETF (missile, fld::velocity_z, 199635, 200.0f);
	}
	Ent (missile).set (&qfields::avelocity, glm::vec3 (100.0f, 600.0f, 100.0f));
	Ent (missile).set (&qfields::angles, bi::vectoangles (E (missile)->velocity));
	Ent (missile).set (&qfields::touch, game::Fn (fnum::ProximityGrenadeTouch));
	Ent (missile).set (&qfields::nextthink, G->time + 2.0f);
	Ent (missile).set (&qfields::delay, (G->time + 15.0f) + (10.0f * qbi::random ()));
	Ent (missile).set (&qfields::think, game::Fn (fnum::ProximityBomb));
	Ent (missile).set (&qfields::th_die, game::Fn (fnum::ProximityGrenadeExplode));
	bi::setmodel (Ent (missile), qstr::progs_proxbomb_mdl);
	bi::setorigin (Ent (missile),
	               (self->muzzlepos * float (xHand != qk::cVR_OffHand)) +
	                   (self->offmuzzlepos * float (xHand == qk::cVR_OffHand)));
	// behind what the muzzle is inside (VR_ShotPlace)
	qc::VR_ShotLaunched (self, Ent (missile), xHand);
	// QVR: its line passing near a monster alerts it (vr_stealth.qc)
	qc::VR_Stealth_GrazeMissile (Ent (missile));
	bi::setsize (Ent (missile), glm::vec3 (-1.0f, -1.0f, -1.0f), glm::vec3 (1.0f, 1.0f, 1.0f));
	// VR: its drawn kick and muzzle flash (vr_weaponfx.cpp)
	qc::VR_WeaponFired (self, xHand);
	qc::VRGunHaptic (self, xHand, 0.400000006f, 75.0f, 1.0f);
	bi::particle2 ((self->muzzlepos * float (xHand != qk::cVR_OffHand)) +
	                   (self->offmuzzlepos * float (xHand == qk::cVR_OffHand)),
	               glm::vec3 (0.0f, 0.0f, 0.0f),
	               qk::QVR_PARTICLE_PRESET_GUNSMOKE,
	               2.0f);
}

// weapons.qc:3528
float VR_NailSpeed ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_NailSpeed);
	F (OFS_PARM0) = G->cvarh_vr_nail_speed;
	QCPP_BUILTIN (199700, 1, 241); // cvar_hget
	F (OFS_PARM0) = 100.0f;
	F (OFS_PARM1) = F (OFS_RETURN);
	QCPP_BUILTIN (199703, 2, 58); // max
	return F (OFS_RETURN);
}

// weapons.qc:3536
Ent launch_spike (glm::vec3 org, glm::vec3 dir)
{
	QCPP_VM ();
	const FnFrame frame (fnum::launch_spike);
	int newmis = bi::spawn ().ofs ();
	Ent (newmis).set (&qfields::owner, G->self);
	qc::VR_AI_Tag (game::self (), Ent (newmis));
	Ent (newmis).set (&qfields::movetype, qk::MOVETYPE_FLYMISSILE);
	Ent (newmis).set (&qfields::solid, qk::SOLID_BBOX);
	Ent (newmis).set (&qfields::angles, bi::vectoangles (dir));
	Ent (newmis).set (&qfields::touch, game::Fn (fnum::spike_touch));
	// newmis.vr_ags_kind = QVR_AGS_NAIL + 1; // VR: a nail, whatever touch it gets (vr_armedgrunt_shot.qc VR_AGS_ProjKind)
	Ent (newmis).set (&qfields::vr_ags_kind, 2.0f);
	Ent (newmis).set (&qfields::classname, qstr::spike);
	Ent (newmis).set (&qfields::think, game::Fn (fnum::SUB_Remove));
	Ent (newmis).set (&qfields::nextthink, G->time + 6.0f);
	bi::setmodel (Ent (newmis), qstr::progs_spike_mdl);
	bi::setsize (Ent (newmis), qk::VEC_ORIGIN, qk::VEC_ORIGIN);
	bi::setorigin (Ent (newmis), org);
	// QVR: 1750 until round 23 (id's 1000)
	glm::vec3 v0 = dir * qc::VR_NailSpeed ();
	Ent (newmis).set (&qfields::velocity, v0);
	// VR: pushes the prop it hits or flies through
	qc::VR_ShotPush_Launch (Ent (newmis), qk::QVR_SHOTPUSH_NAIL);
	// QVR: its line passing near a monster alerts it (vr_stealth.qc)
	qc::VR_Stealth_GrazeMissile (Ent (newmis));
	return Ent (newmis);
}

// weapons.qc:3563
void W_FireSuperSpikes (float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::W_FireSuperSpikes);
	const Ent self = game::self ();
	qc::sound (G->self,
	           (xHand != qk::cVR_OffHand) + (qk::CHAN_WEAPON2 * (xHand == qk::cVR_OffHand)),
	           qstr::weapons_spike2_wav,
	           1.0f,
	           qk::ATTN_NORM);
	qc::VRSetAttackFinished (self, xHand, G->time + 0.200000003f);
	qc::delAmmoOrClipAndUpdateCounter (self, xHand, qk::AID_NAILS, 2.0f);
	bi::makeforward (qc::VRGetWeaponFireRot (self, xHand));
	glm::vec3 dir = G->v_forward;
	int newmis = qc::launch_spike ((self->muzzlepos * float (xHand != qk::cVR_OffHand)) +
	                                   (self->offmuzzlepos * float (xHand == qk::cVR_OffHand)),
	                               dir)
	                 .ofs ();
	// behind what the muzzle is inside (VR_ShotPlace)
	qc::VR_ShotLaunched (self, Ent (newmis), xHand);
	Ent (newmis).set (&qfields::touch, game::Fn (fnum::superspike_touch));
	Ent (newmis).set (&qfields::vr_shot_push_kind, qk::QVR_SHOTPUSH_SUPERNAIL);
	bi::setmodel (Ent (newmis), qstr::progs_s_spike_mdl);
	bi::setsize (Ent (newmis), qk::VEC_ORIGIN, qk::VEC_ORIGIN);
	QSETV (OFS_RETURN, qc::vrProjectileVelocity (self, xHand, qk::VR_PROJK_FAST));
	Ent (newmis).set (&qfields::velocity, E (newmis)->velocity + QV (OFS_RETURN));
	// VR: through a torch's flame, a lava nail (vr_burning.qc)
	qc::VR_Burn_NailLaunched (Ent (newmis));
	QSETF (G->self, fld::punchangle_x, 199806, -2.0f);
	// VR: its drawn kick and muzzle flash (vr_weaponfx.cpp)
	qc::VR_WeaponFired (self, xHand);
	qc::VRGunHaptic (self, xHand, 0.0500000007f, 150.0f, 1.0f);
	bi::particle2 ((self->muzzlepos * float (xHand != qk::cVR_OffHand)) +
	                   (self->offmuzzlepos * float (xHand == qk::cVR_OffHand)),
	               glm::vec3 (0.0f, 0.0f, 0.0f),
	               qk::QVR_PARTICLE_PRESET_GUNSMOKE,
	               1.0f);
}

// weapons.qc:3592
void W_FireSpikes (float xHand, float ox)
{
	QCPP_VM ();
	const FnFrame frame (fnum::W_FireSpikes);
	const Ent self = game::self ();
	bi::makevectors (qc::VRGetWeaponFireRot (self, xHand));
	if (qc::getCurrentAmmoOrClip (self, xHand) >= 2.0f &&
	    ((self->weapon * (xHand != qk::cVR_OffHand)) + (self->weapon2 * (xHand == qk::cVR_OffHand))) == WID_SUPER_NAILGUN)
	{
		qc::W_FireSuperSpikes (xHand);
		return;
	}
	if (qc::getCurrentAmmoOrClip (self, xHand) < 1.0f)
	{
		return;
	}
	qc::sound (G->self,
	           (xHand != qk::cVR_OffHand) + (qk::CHAN_WEAPON2 * (xHand == qk::cVR_OffHand)),
	           qstr::weapons_rocket1i_wav,
	           1.0f,
	           qk::ATTN_NORM);
	qc::VRSetAttackFinished (self, xHand, G->time + 0.200000003f);
	qc::delAmmoOrClipAndUpdateCounter (self, xHand, qk::AID_NAILS, 1.0f);
	glm::vec3 dir = G->v_forward;
	glm::vec3 v4 = (self->muzzlepos * float (xHand != qk::cVR_OffHand)) +
	               (self->offmuzzlepos * float (xHand == qk::cVR_OffHand));
	int newmis = qc::launch_spike (v4 + (G->v_right * ox), dir).ofs ();
	// behind what the muzzle is inside (VR_ShotPlace)
	qc::VR_ShotLaunched (self, Ent (newmis), xHand);
	QSETV (OFS_RETURN, qc::vrProjectileVelocity (self, xHand, qk::VR_PROJK_FAST));
	Ent (newmis).set (&qfields::velocity, E (newmis)->velocity + QV (OFS_RETURN));
	// VR: through a torch's flame, a lava nail (vr_burning.qc)
	qc::VR_Burn_NailLaunched (Ent (newmis));
	QSETF (G->self, fld::punchangle_x, 199896, -2.0f);
	// VR: its drawn kick and muzzle flash (vr_weaponfx.cpp)
	qc::VR_WeaponFired (self, xHand);
	qc::VRGunHaptic (self, xHand, 0.0500000007f, 150.0f, 1.0f);
	glm::vec3 v7 = (self->muzzlepos * float (xHand != qk::cVR_OffHand)) +
	               (self->offmuzzlepos * float (xHand == qk::cVR_OffHand));
	bi::particle2 (v7 + (G->v_right * ox), glm::vec3 (0.0f, 0.0f, 0.0f), qk::QVR_PARTICLE_PRESET_GUNSMOKE, 1.0f);
}

// weapons.qc:3627
void spike_bullethole (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::spike_bullethole);
	if (G->trace_ent == G->world)
	{
		qc::placebullethole (self, G->trace_endpos);
	}
}

// weapons.qc:3637
void makevectors_mdl (glm::vec3 ang)
{
	QCPP_VM ();
	const FnFrame frame (fnum::makevectors_mdl);
	ang.x = ang.x * -1.0f;
	bi::makevectors (ang);
}

// weapons.qc:3643
void makeforward_mdl (glm::vec3 ang)
{
	QCPP_VM ();
	const FnFrame frame (fnum::makeforward_mdl);
	ang.x = ang.x * -1.0f;
	bi::makeforward (ang);
}

// weapons.qc:3649
void spike_touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::spike_touch);
	float bleed = 0.0f;
	// (QVR: through a teleporter it hits you)
	if (qc::VR_OwnerSpared (game::self (), G->other) != 0.0f)
	{
		return;
	}
	if (E (G->other)->solid == qk::SOLID_TRIGGER)
	{
		// trigger field, do nothing
		return;
	}
	if (bi::pointcontents (E (G->self)->origin) == qk::CONTENT_SKY)
	{
		bi::remove (G->self);
		return;
	}
	float t90 = qc::VR_WpnDmg (Ent (QI (E (G->self)->owner.bits ())), G->cvarh_vr_dmg_nail, 9.0f);
	qc::VR_Proj_Begin (game::self (), qk::QVR_PROJ_BOLT, t90);
	qc::makeforward_mdl (E (G->self)->angles);
	if (E (G->other)->takedamage != 0.0f)
	{
		// (its part: VR_Proj_Begin)
		F (OFS_RETURN) = qc::VR_WpnDmg (Ent (QI (E (G->self)->owner.bits ())), G->cvarh_vr_dmg_nail, 9.0f);
		float adjDmg = F (OFS_RETURN) * G->vr_proj_factor;
		// (ropes8c: a chain's or a pole's sparks or splinters)
		float t0 = qc::T_Damage (G->other, G->self, Ent (QI (E (G->self)->owner.bits ())), adjDmg);
		if (!(t0 != 0.0f))
		{
			F (OFS_RETURN) = qc::VR_Rope_Is (G->other);
		}
		if (t0 || F (OFS_RETURN))
		{
			qc::spawn_touchblood (game::self (), adjDmg);
			bleed = 1.0f;
		}
		// AD support: AD's Nail Piercer: the nail on through the body (vr_ad_items.qc)
		qc::AD_NailPierce (G->other);
	}
	if (!QI (bleed))
	{
		qc::WriteByte (to::everyoneLossy (), qk::SVC_TEMPENTITY);
		if (QCPP_SEQ (E (G->self)->classname, qstr::wizspike))
		{
			qc::WriteByte (to::everyoneLossy (), TE_WIZSPIKE);
		}
		else if (QCPP_SEQ (E (G->self)->classname, qstr::knightspike))
		{
			qc::WriteByte (to::everyoneLossy (), TE_KNIGHTSPIKE);
		}
		else
		{
			qc::spike_bullethole (game::self ());
			qc::WriteByte (to::everyoneLossy (), TE_SPIKE);
		}
		qc::WriteVec3 (to::everyoneLossy (), E (G->self)->origin);
	}
	qc::VR_Proj_End ();
	bi::remove (G->self);
}

// weapons.qc:3708
void superspike_touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::superspike_touch);
	float bleed = 0.0f;
	// (QVR: through a teleporter it hits you)
	if (qc::VR_OwnerSpared (game::self (), G->other) != 0.0f)
	{
		return;
	}
	if (E (G->other)->solid == qk::SOLID_TRIGGER)
	{
		// trigger field, do nothing
		return;
	}
	if (bi::pointcontents (E (G->self)->origin) == qk::CONTENT_SKY)
	{
		bi::remove (G->self);
		return;
	}
	float t90 = qc::VR_WpnDmg (Ent (QI (E (G->self)->owner.bits ())), G->cvarh_vr_dmg_super_nail, 18.0f);
	qc::VR_Proj_Begin (game::self (), qk::QVR_PROJ_BOLT, t90);
	qc::makeforward_mdl (E (G->self)->angles);
	if (E (G->other)->takedamage != 0.0f)
	{
		// (its part: VR_Proj_Begin)
		F (OFS_RETURN) = qc::VR_WpnDmg (Ent (QI (E (G->self)->owner.bits ())), G->cvarh_vr_dmg_super_nail, 18.0f);
		float adjDmg = F (OFS_RETURN) * G->vr_proj_factor;
		// (ropes8c: a chain's or a pole's sparks or splinters)
		float t0 = qc::T_Damage (G->other, G->self, Ent (QI (E (G->self)->owner.bits ())), adjDmg);
		if (!(t0 != 0.0f))
		{
			F (OFS_RETURN) = qc::VR_Rope_Is (G->other);
		}
		if (t0 || F (OFS_RETURN))
		{
			qc::spawn_touchblood (game::self (), adjDmg);
			bleed = qc::VR_Rope_Is (G->other);
		}
		// AD support: AD's Nail Piercer (vr_ad_items.qc)
		qc::AD_NailPierce (G->other);
	}
	if (!QI (bleed))
	{
		qc::spike_bullethole (game::self ());
		qc::WriteByte (to::everyoneLossy (), qk::SVC_TEMPENTITY);
		qc::WriteByte (to::everyoneLossy (), TE_SUPERSPIKE);
		qc::WriteVec3 (to::everyoneLossy (), E (G->self)->origin);
	}
	qc::VR_Proj_End ();
	bi::remove (G->self);
}

// weapons.qc:3768
void W_SetCurrentAmmoImpl (float xWeapon, float xWeaponFlags, int xCurrentAmmo, int xModel, int xFrame)
{
	QCPP_VM ();
	const FnFrame frame (fnum::W_SetCurrentAmmoImpl);
	float t90 = qc::WeaponIdToAmmoId (xWeapon, xWeaponFlags);
	QCPP_STOREP (xCurrentAmmo, QI (t90));
	int t91 = qc::WeaponIdToModel (xWeapon, xWeaponFlags).id ();
	QCPP_STOREP (xModel, t91);
	QCPP_STOREP (xFrame, I (616));
}

// weapons.qc:3777
void W_SetCurrentAmmoForImpl (Ent self,
                              float xHand,
                              float xWeapon,
                              float xWeaponFlags,
                              int xOutCurrentAmmo,
                              int xOutWeaponModel,
                              int xOutWeaponFrame)
{
	const FnFrame frame (fnum::W_SetCurrentAmmoForImpl);
	// get out of any weapon firing states
	qc::player_run (self, xHand);
	qc::VRSetWeaponFrame (self, xHand, 0.0f);
	qc::W_SetCurrentAmmoImpl (xWeapon, xWeaponFlags, xOutCurrentAmmo, xOutWeaponModel, xOutWeaponFrame);
}

// weapons.qc:3786
void W_SetCurrentAmmoFor (Ent self, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::W_SetCurrentAmmoFor);
	float t0;
	int t1, t2;
	if (xHand == qk::cVR_MainHand)
	{
		t0 = QF (QCPP_ADDRESS (self, fld::currentammo, 200104));
		t1 = QCPP_ADDRESS (self, fld::weaponmodel, 200105);
		t2 = QCPP_ADDRESS (self, fld::weaponframe, 200106);
		qc::W_SetCurrentAmmoForImpl (self, xHand, self->weapon, self->weaponflags, QI (t0), t1, t2);
	}
	else if (xHand == qk::cVR_OffHand)
	{
		t0 = QF (QCPP_ADDRESS (self, fld::currentammo2, 200117));
		t1 = QCPP_ADDRESS (self, fld::weaponmodel2, 200118);
		t2 = QCPP_ADDRESS (self, fld::weaponframe2, 200119);
		qc::W_SetCurrentAmmoForImpl (self, xHand, self->weapon2, self->weaponflags2, QI (t0), t1, t2);
	}
	qc::updateAmmoCounters (self);
}

// weapons.qc:3802
void W_SetCurrentAmmo (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::W_SetCurrentAmmo);
	qc::W_SetCurrentAmmoFor (self, qk::cVR_MainHand);
	qc::W_SetCurrentAmmoFor (self, qk::cVR_OffHand);
}

// weapons.qc:3808
float W_CheckNoAmmo (Ent self, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::W_CheckNoAmmo);
	if (qc::VRIsAmmolessWeapon (self, xHand) != 0.0f)
	{
		return 1.0f;
	}
	if (qc::getCurrentAmmoOrClip (self, xHand) >= 1.0f)
	{
		return 1.0f;
	}
	return 0.0f;
}

// weapons.qc:3829
void W_Fire_Melee (Ent self, float xHand, int xOutAttackFinished)
{
	QCPP_VM ();
	const FnFrame frame (fnum::W_Fire_Melee);
	if (((!self->ishuman) && (xHand == qk::cVR_MainHand)) && (float)((int)self->flags & (int)qk::FL_CLIENT))
	{
		if (self->vr_botparry > 0.0f ||
		    (self->vr_botswing > 0.0f && (G->time - self->vr_botswing) < (qk::BOT_SWING_LEN + self->vr_botwindup)))
		{
			return;
		}
		qc::VR_SoundVaried (self,
		                    (xHand != qk::cVR_OffHand) + (qk::CHAN_WEAPON2 * (xHand == qk::cVR_OffHand)),
		                    qstr::weapons_ax1_wav,
		                    1.0f,
		                    qk::ATTN_NORM);
		self.set (&qfields::vr_botswing, G->time);
		// (held raised that much longer: its telegraph, by its skill)
		self.set (&qfields::vr_botwindup, qc::bot_windup (self));
		QCPP_STOREP (xOutAttackFinished, QI ((G->time + qk::BOT_SWING_LEN) + self->vr_botwindup));
		return;
	}
	if (!(!(!(float)((int)self->vrbits0 & (int)qk::QVR_VRBITS0_HANDSTRACKED))) || !self->ishuman)
	{
		qc::VR_SoundVaried (self,
		                    (xHand != qk::cVR_OffHand) + (qk::CHAN_WEAPON2 * (xHand == qk::cVR_OffHand)),
		                    qstr::weapons_ax1_wav,
		                    1.0f,
		                    qk::ATTN_NORM);
		float r = qbi::random ();
		if (r < 0.25f)
		{
			qc::player_axe1 (self, xHand);
		}
		else if (r < 0.5f)
		{
			qc::player_axeb1 (self, xHand);
		}
		else if (r < 0.75f)
		{
			qc::player_axec1 (self, xHand);
		}
		else
		{
			qc::player_axed1 (self, xHand);
		}
		float t90 = qc::RuneApplyHell (0.5f, self);
		QCPP_STOREP (xOutAttackFinished, QI (G->time + t90));
	}
}

// weapons.qc:3863
void W_Fire_Shotgun (float xHand, int xOutAttackFinished)
{
	QCPP_VM ();
	const FnFrame frame (fnum::W_Fire_Shotgun);
	// Dwell's Rifle (dw_items.qc)
	if (qc::DW_FireVariant (xHand, xOutAttackFinished) != 0.0f)
	{
		return;
	}
	qc::SuperDamageSound (game::self ());
	qc::player_shot1 (game::self (), xHand);
	qc::W_FireShotgun (xHand);
	// Six pellets at 5 every 0.625 s keep the old 6 x 4 / 0.5 = 48 DPS. Apply the usual modifiers.
	F (OFS_PARM0) = qc::MG3_BloodyShotgunRefire (0.625f);
	I (OFS_PARM1) = G->self.ofs ();
	QCPP_CALL (200250, 2, game::entry<qc::RuneApplyHell>);
	QCPP_STOREP (xOutAttackFinished, QI (G->time + F (OFS_RETURN)));
}

// weapons.qc:3872
void W_Fire_SuperShotgun (float xHand, int xOutAttackFinished)
{
	QCPP_VM ();
	const FnFrame frame (fnum::W_Fire_SuperShotgun);
	// Dwell's Rotary Shotgun (dw_items.qc)
	if (qc::DW_FireVariant (xHand, xOutAttackFinished) != 0.0f)
	{
		return;
	}
	float widow = qc::AD_WidowmakerIn (game::self (), G->self, xHand);
	qc::SuperDamageSound (game::self ());
	qc::player_shot1 (game::self (), xHand);
	if (widow != 0.0f)
	{
		qc::AD_FireWidowmaker (xHand);
		F (OFS_PARM0) = qbi::max_ (0.0199999996f, qbi::cvar_hget (G->cvarh_vr_ad_widowmaker_refire));
		I (OFS_PARM1) = G->self.ofs ();
		QCPP_CALL (200278, 2, game::entry<qc::RuneApplyHell>);
		QCPP_STOREP (xOutAttackFinished, QI (G->time + F (OFS_RETURN)));
		return;
	}
	qc::W_FireSuperShotgun (xHand);
	float t90 = qc::RuneApplyHell (0.699999988f, G->self);
	QCPP_STOREP (xOutAttackFinished, QI (G->time + t90));
}

// weapons.qc:3890
void W_Fire_Nailgun (float xHand, float xWeaponFlags)
{
	QCPP_VM ();
	const FnFrame frame (fnum::W_Fire_Nailgun);
	if ((float)((int)xWeaponFlags & (int)qk::QVR_WPNFLAG_USE_SECONDARY_AMMO) != 0.0f)
	{
		qc::VRSetLavaGunFired (game::self (), xHand, 1.0f);
		qc::player_lava_nail1 (xHand);
		return;
	}
	qc::player_nail1 (xHand);
}

// weapons.qc:3903
void W_Fire_GrenadeLauncher (float xHand, float xWeaponFlags, int xOutAttackFinished)
{
	QCPP_VM ();
	const FnFrame frame (fnum::W_Fire_GrenadeLauncher);
	qc::SuperDamageSound (game::self ());
	qc::player_rocket1 (game::self (), xHand);
	if ((float)((int)xWeaponFlags & (int)qk::QVR_WPNFLAG_USE_SECONDARY_AMMO) != 0.0f)
	{
		qc::W_FireMultiGrenade (game::self (), xHand);
	}
	else
	{
		qc::W_FireGrenade (xHand);
	}
	float t90 = qc::RuneApplyHell (0.600000024f, G->self);
	QCPP_STOREP (xOutAttackFinished, QI (G->time + t90));
}

// weapons.qc:3912
void W_Fire_RocketLauncher (float xHand, float xWeaponFlags, int xOutAttackFinished)
{
	QCPP_VM ();
	const FnFrame frame (fnum::W_Fire_RocketLauncher);
	qc::SuperDamageSound (game::self ());
	qc::player_rocket1 (game::self (), xHand);
	if ((float)((int)xWeaponFlags & (int)qk::QVR_WPNFLAG_USE_SECONDARY_AMMO) != 0.0f)
	{
		qc::W_FireMultiRocket (game::self (), xHand);
	}
	else
	{
		qc::W_FireRocket (xHand);
	}
	float t90 = qc::RuneApplyHell (0.800000012f, G->self);
	QCPP_STOREP (xOutAttackFinished, QI (G->time + t90));
}

// weapons.qc:3922
void W_Fire_Lightning (float xHand, float xWeaponFlags, int xOutAttackFinished)
{
	QCPP_VM ();
	const FnFrame frame (fnum::W_Fire_Lightning);
	// Dwell's Crystal Lance (dw_items.qc)
	if (!(float)((int)xWeaponFlags & (int)qk::QVR_WPNFLAG_USE_SECONDARY_AMMO) &&
	    qc::DW_FireVariant (xHand, xOutAttackFinished))
	{
		return;
	}
	// AD support: the Plasma Gun (vr_ad_bridge.qc)
	if (qc::AD_PlasmaGun (game::self (), xHand, xWeaponFlags) != 0.0f)
	{
		qc::AD_FirePlasma (game::self (), xHand);
		float t91 = qc::RuneApplyHell (qk::AD_PLASMAGUN_REFIRE, G->self);
		QCPP_STOREP (xOutAttackFinished, QI (G->time + t91));
		return;
	}
	qc::player_light1 (xHand);
	if ((float)((int)xWeaponFlags & (int)qk::QVR_WPNFLAG_USE_SECONDARY_AMMO) != 0.0f)
	{
		float t92 = qc::RuneApplyHell (1.0f, G->self);
		QCPP_STOREP (xOutAttackFinished, QI (G->time + t92));
	}
	else
	{
		float t93 = qc::RuneApplyHell (0.100000001f, G->self);
		QCPP_STOREP (xOutAttackFinished, QI (G->time + t93));
	}
	qc::sound (G->self,
	           (qk::CHAN_HAND * (xHand != qk::cVR_OffHand)) + (qk::CHAN_HAND2 * (xHand == qk::cVR_OffHand)),
	           qstr::weapons_lstart_wav,
	           1.0f,
	           qk::ATTN_NORM);
	G->vr_lg_starts = G->vr_lg_starts + 1.0f;
}

// weapons.qc:3946
void W_Fire_Mjolnir (Ent self, float xHand, int xOutAttackFinished)
{
	QCPP_VM ();
	const FnFrame frame (fnum::W_Fire_Mjolnir);
	if (!(!(!(float)((int)self->vrbits0 & (int)qk::QVR_VRBITS0_HANDSTRACKED))) || !self->ishuman)
	{
		if (self->ammo_cells < 30.0f)
		{
			qc::player_hammer1 (self, xHand);
		}
		else
		{
			qc::player_mjolnir1 (self, xHand);
		}
		float t90 = qc::RuneApplyHell (0.800000012f, self);
		QCPP_STOREP (xOutAttackFinished, QI (G->time + t90));
	}
}

// weapons.qc:3964
void W_Fire_ProximityGun (float xHand, int xOutAttackFinished)
{
	QCPP_VM ();
	const FnFrame frame (fnum::W_Fire_ProximityGun);
	qc::SuperDamageSound (game::self ());
	qc::player_rocket1 (game::self (), xHand);
	qc::W_FireProximityGrenade (xHand);
	float t90 = qc::RuneApplyHell (0.600000024f, G->self);
	QCPP_STOREP (xOutAttackFinished, QI (G->time + t90));
}

// weapons.qc:3972
void W_Fire_Grapple (Ent self, float xHand, int xOutAttackFinished)
{
	QCPP_VM ();
	const FnFrame frame (fnum::W_Fire_Grapple);
	if (!qc::getHookOut (self, xHand) && qc::VR_Grapple_MustRelease (self, xHand))
	{
		return;
	}
	if (!QI (qc::getHookOut (self, xHand)))
	{
		qc::player_grapple1 (self, xHand);
	}
	else
	{
		qc::player_grapple3 (self, xHand);
	}
	QCPP_STOREP (xOutAttackFinished, QI (G->time + 0.100000001f));
}

// weapons.qc:3986
void W_AttackImpl_Fire (float xHand, float xWeapon, float xWeaponFlags, int xOutAttackFinished)
{
	const FnFrame frame (fnum::W_AttackImpl_Fire);
	// if(xWeapon == WID_AXE || xWeapon == WID_SWORD || xWeapon == WID_CROWBAR || xWeapon == WID_SUPERAXE)
	if ((xWeapon == WID_AXE) || (xWeapon == WID_SWORD) || (xWeapon == WID_CROWBAR) || (xWeapon == 18.0f))
	{
		qc::W_Fire_Melee (game::self (), xHand, xOutAttackFinished);
		return;
	}
	if (xWeapon == WID_SHOTGUN)
	{
		qc::W_Fire_Shotgun (xHand, xOutAttackFinished);
		return;
	}
	if (xWeapon == WID_SUPER_SHOTGUN)
	{
		qc::W_Fire_SuperShotgun (xHand, xOutAttackFinished);
		return;
	}
	if ((xWeapon == WID_NAILGUN) || (xWeapon == WID_SUPER_NAILGUN))
	{
		qc::W_Fire_Nailgun (xHand, xWeaponFlags);
		return;
	}
	if (xWeapon == WID_GRENADE_LAUNCHER)
	{
		qc::W_Fire_GrenadeLauncher (xHand, xWeaponFlags, xOutAttackFinished);
		return;
	}
	if (xWeapon == WID_ROCKET_LAUNCHER)
	{
		qc::W_Fire_RocketLauncher (xHand, xWeaponFlags, xOutAttackFinished);
		return;
	}
	if (xWeapon == WID_LIGHTNING)
	{
		qc::W_Fire_Lightning (xHand, xWeaponFlags, xOutAttackFinished);
		return;
	}
	// HIPNOTIC (MED)
	if (xWeapon == WID_LASER_CANNON)
	{
		qc::player_laser1 (game::self (), xHand);
		return;
	}
	if (xWeapon == WID_MJOLNIR)
	{
		qc::W_Fire_Mjolnir (game::self (), xHand, xOutAttackFinished);
		return;
	}
	if (xWeapon == WID_PROXIMITY_GUN)
	{
		qc::W_Fire_ProximityGun (xHand, xOutAttackFinished);
		return;
	}
	if (xWeapon == WID_GRAPPLE)
	{
		qc::W_Fire_Grapple (game::self (), xHand, xOutAttackFinished);
	}
}

// weapons.qc:4010
void W_AttackImpl (float xHand, float xWeapon, float xWeaponFlags, float xAttackFinished, int, int xOutAttackFinished)
{
	QCPP_VM ();
	const FnFrame frame (fnum::W_AttackImpl);
	float t6 = F (77514); // (read before written on a path: the VM's slot)
	if (qc::VR_Run_RefusesFire (xWeapon) != 0.0f)
	{
		qc::sound (G->self, qk::CHAN_WEAPON, qstr::gunclick_wav, 0.600000024f, qk::ATTN_NORM);
		QCPP_STOREP (xOutAttackFinished, QI (G->time + 0.5f));
		return;
	}
	if (xWeapon == WID_CHAINSAW)
	{
		return;
	}
	if (xWeapon == WID_TOOLGUN)
	{
		return;
	}
	if (xWeapon == WID_NAILPISTOL)
	{
		qc::VR_NailPistol_Attack (xHand, xAttackFinished, xOutAttackFinished);
		return;
	}
	if (xWeapon == WID_FLAREGUN)
	{
		qc::VR_FlareGun_Attack (game::self (), xHand, xAttackFinished, xOutAttackFinished);
		return;
	}
	if (xWeapon == WID_REVOLVER)
	{
		qc::VR_Revolver_Attack (xHand, xAttackFinished, xOutAttackFinished);
		return;
	}
	if (qc::VR_IsEnemyGun (xWeapon) != 0.0f)
	{
		qc::VR_EnemyGun_Attack (xHand, xWeapon, xAttackFinished, xOutAttackFinished);
		return;
	}
	if (qc::VR_Reload_SsgIsOpen (G->self, xHand) != 0.0f)
	{
		if (G->time > xAttackFinished)
		{
			qc::sound (G->self,
			           (qk::CHAN_HAND * (xHand != qk::cVR_OffHand)) + (qk::CHAN_HAND2 * (xHand == qk::cVR_OffHand)),
			           qstr::gunclick_wav,
			           1.0f,
			           qk::ATTN_NORM);
			QCPP_STOREP (xOutAttackFinished, QI (G->time + 0.5f));
			qc::VR_Reload_Log (Str (QI (bi::sprintf (qstr::a_dry_click_the_super_shotgun, xHand).bits ())));
		}
		return;
	}
	// float emptyHammer = (xWeapon == WID_MJOLNIR || xWeapon == WID_SUPERAXE) && !W_CheckNoAmmo(xHand);
	float t4 = xWeapon == 18.0f;
	float emptyHammer = ((xWeapon == WID_MJOLNIR) || t4) && !qc::W_CheckNoAmmo (game::self (), xHand);
	if ((xWeapon == WID_LIGHTNING && !qc::W_CheckNoAmmo (game::self (), xHand)) && qc::DW_LanceInHand (game::self (), xHand))
	{
		return;
	}
	if (emptyHammer != 0.0f)
	{
		t6 = !(!(float)((int)E (G->self)->vrbits0 & (int)qk::QVR_VRBITS0_HANDSTRACKED));
	}
	if ((emptyHammer && t6) && E (G->self)->ishuman)
	{
		return;
	}
	if (!emptyHammer && !qc::W_CheckNoAmmo (game::self (), xHand))
	{
		if (G->time > xAttackFinished)
		{
			qc::sound (G->self,
			           (qk::CHAN_HAND * (xHand != qk::cVR_OffHand)) + (qk::CHAN_HAND2 * (xHand == qk::cVR_OffHand)),
			           qstr::gunclick_wav,
			           1.0f,
			           qk::ATTN_NORM);
			QCPP_STOREP (xOutAttackFinished, QI (G->time + 0.5f));
			if (qbi::cvar_hget (G->cvarh_vr_debug_shots) != 0.0f)
			{
				bi::dprint (bi::sprintf (qstr::empty_click_hand_g_weapon_g, xHand, xWeapon));
			}
		}
		return;
	}
	if ((xWeapon == WID_SUPER_SHOTGUN && qc::AD_WidowmakerIn (game::self (), G->self, xHand)) &&
	    !qc::AD_WidowmakerSpunUp (game::self (), xHand))
	{
		return;
	}
	// calculate forward angle for velocity
	bi::makevectors (qc::VRGetWeaponFireRot (game::self (), xHand));
	float tracked = float (!(!(float)((int)E (G->self)->vrbits0 & (int)qk::QVR_VRBITS0_HANDSTRACKED))) &&
	                E (G->self)->ishuman;
	// xWeapon == WID_CROWBAR || xWeapon == WID_SUPERAXE || xWeapon == WID_MJOLNIR));
	float justClosing = (xWeapon == WID_FIST) ||
	                    (tracked && ((xWeapon == WID_AXE) || (xWeapon == WID_SWORD) || (xWeapon == WID_CROWBAR) ||
	                                 (xWeapon == 18.0f) || (xWeapon == WID_MJOLNIR)));
	if (!QI (justClosing))
	{
		game::self ().set (&qfields::show_hostile, G->time + 1.0f);
		// QVR: heard by its loudness (vr_stealth.qc)
		qc::VR_Stealth_Shot (G->self, xWeapon);
	}
	// make rune noise
	qc::RuneApplyBlackNoise (G->self);
	qc::W_AttackImpl_Fire (xHand, xWeapon, xWeaponFlags, xOutAttackFinished);
}

// weapons.qc:4125
void W_Attack ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::W_Attack);
	int t0 = QCPP_ADDRESS (G->self, fld::weapon, 200713);
	int t1 = QCPP_ADDRESS (G->self, fld::attack_finished, 200714);
	qc::W_AttackImpl (1.0f, E (G->self)->weapon, E (G->self)->weaponflags, E (G->self)->attack_finished, t0, t1);
}

// weapons.qc:4131
void W_OffHandAttack ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::W_OffHandAttack);
	int t0 = QCPP_ADDRESS (G->self, fld::weapon2, 200723);
	int t1 = QCPP_ADDRESS (G->self, fld::offhand_attack_finished, 200724);
	qc::W_AttackImpl (0.0f, E (G->self)->weapon2, E (G->self)->weaponflags2, E (G->self)->offhand_attack_finished, t0, t1);
}

// weapons.qc:4144
void W_ChangeWeapon (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::W_ChangeWeapon);
	float am = 0.0f;
	float wid = WID_FIST;
	switch (qcpp_case (self->impulse))
	{
		case 1:
			wid = WID_AXE;
			break;
		case 2:
			wid = WID_SHOTGUN;
			if (qc::VR_ItemUtil_EntHasItem (self, qk::IID_REVOLVER) &&
			    (self->weapon == WID_SHOTGUN || !qc::VR_ItemUtil_EntHasItem (self, qk::IID_SHOTGUN)))
			{
				wid = WID_REVOLVER;
			}
			if (qc::VR_AmmoUtil_GetAmmoCountByAmmoId (self, qk::AID_SHELLS) < 1.0f)
			{
				am = 1.0f;
			}
			break;
		case 3:
			wid = WID_SUPER_SHOTGUN;
			if (qc::VR_AmmoUtil_GetAmmoCountByAmmoId (self, qk::AID_SHELLS) < 2.0f)
			{
				am = 1.0f;
			}
			break;
		case 4:
			wid = WID_NAILGUN;
			if (qc::VR_ItemUtil_EntHasItem (self, qk::IID_NAILPISTOL) &&
			    (self->weapon == WID_NAILGUN || !qc::VR_ItemUtil_EntHasItem (self, qk::IID_NAILGUN)))
			{
				wid = WID_NAILPISTOL;
			}
			if (qc::VR_AmmoUtil_GetAmmoCountByAmmoId (self, qk::AID_NAILS) < 1.0f)
			{
				am = 1.0f;
			}
			break;
		case 5:
			wid = WID_SUPER_NAILGUN;
			if (qc::VR_AmmoUtil_GetAmmoCountByAmmoId (self, qk::AID_NAILS) < 2.0f)
			{
				am = 1.0f;
			}
			break;
		case 6:
			if (self->weapon == WID_GRENADE_LAUNCHER)
			{
				wid = WID_PROXIMITY_GUN;
			}
			else
			{
				wid = WID_GRENADE_LAUNCHER;
			}
			if (qc::VR_AmmoUtil_GetAmmoCountByAmmoId (self, qk::AID_ROCKETS) < 1.0f)
			{
				am = 1.0f;
			}
			break;
		case 7:
			wid = WID_ROCKET_LAUNCHER;
			if (qc::VR_AmmoUtil_GetAmmoCountByAmmoId (self, qk::AID_ROCKETS) < 1.0f)
			{
				am = 1.0f;
			}
			break;
		case 8:
			wid = WID_LIGHTNING;
			if (qc::VR_AmmoUtil_GetAmmoCountByAmmoId (self, qk::AID_CELLS) < 1.0f)
			{
				am = 1.0f;
			}
			break;
		case 225:
			wid = WID_LASER_CANNON;
			if (qc::VR_AmmoUtil_GetAmmoCountByAmmoId (self, qk::AID_CELLS) < 1.0f)
			{
				am = 1.0f;
			}
			break;
		case 226:
			wid = WID_MJOLNIR;
			break;
	}
	self.set (&qfields::impulse, 0.0f);
	float t90 = qc::WeaponIdToItemId (wid);
	if (!QI (qc::VR_ItemUtil_EntHasItem (self, t90)))
	{
		if (wid == WID_GRENADE_LAUNCHER)
		{
			wid = WID_PROXIMITY_GUN;
			float t91 = qc::WeaponIdToItemId (wid);
			if (!QI (qc::VR_ItemUtil_EntHasItem (self, t91)))
			{
				qc::sprint (self, qstr::no_weapon_nl);
				return;
			}
			if (qc::VR_AmmoUtil_GetAmmoCountByAmmoId (self, qk::AID_ROCKETS) < 1.0f)
			{
				am = 1.0f;
			}
			else
			{
				am = 0.0f;
			}
		}
		else
		{
			qc::sprint (self, qstr::no_weapon_nl);
			return;
		}
	}
	if (am != 0.0f)
	{
		qc::sprint (self, qstr::not_enough_ammo_nl);
		return;
	}
	if (wid != self->weapon)
	{
		qc::VRCycleEntWeaponInst (self, qk::cVR_MainHand, wid);
	}
	self.set (&qfields::weapon, wid);
	self.set (&qfields::weaponflags,
	          self->weaponflags - (float)((int)self->weaponflags & (int)qk::QVR_WPNFLAG_FOREGRIP_CARRIED));
	qc::W_SetCurrentAmmo (self);
}

// weapons.qc:4273
void CheatCommand (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::CheatCommand);
	float ternary, ternary_77500;
	if (G->deathmatch != 0.0f)
	{
		return;
	}
	self.set (&qfields::ammo_rockets, 100.0f);
	self.set (&qfields::ammo_nails, 200.0f);
	self.set (&qfields::ammo_shells, 100.0f);
	self.set (&qfields::ammo_cells, 200.0f);
	if (qc::VR_Pack_AmmoAvailable (qk::AID_LAVA_NAILS) != 0.0f)
	{
		ternary = 200.0f;
	}
	else
	{
		ternary = 0.0f;
	}
	self.set (&qfields::ammo_lava_nails, ternary);
	self.set (&qfields::ammo_multi_rockets, 100.0f);
	if (qc::VR_Pack_AmmoAvailable (qk::AID_PLASMA) != 0.0f)
	{
		ternary_77500 = 100.0f;
	}
	else
	{
		ternary_77500 = 0.0f;
	}
	self.set (&qfields::ammo_plasma, ternary_77500);
	qc::VR_WeaponUtil_EntAddWeapon (self, WID_GRAPPLE);
	qc::VR_WeaponUtil_EntAddWeapon (self, WID_AXE);
	qc::VR_WeaponUtil_EntAddWeapon (self, WID_SHOTGUN);
	qc::VR_WeaponUtil_EntAddWeapon (self, WID_SUPER_SHOTGUN);
	qc::VR_WeaponUtil_EntAddWeapon (self, WID_NAILGUN);
	qc::VR_WeaponUtil_EntAddWeapon (self, WID_SUPER_NAILGUN);
	qc::VR_WeaponUtil_EntAddWeapon (self, WID_GRENADE_LAUNCHER);
	qc::VR_WeaponUtil_EntAddWeapon (self, WID_ROCKET_LAUNCHER);
	qc::VR_WeaponUtil_EntAddWeapon (self, WID_LIGHTNING);
	qc::VR_WeaponUtil_EntAddWeapon (self, WID_LASER_CANNON);
	qc::VR_WeaponUtil_EntAddWeapon (self, WID_MJOLNIR);
	qc::VR_WeaponUtil_EntAddWeapon (self, WID_PROXIMITY_GUN);
	// VR: the nail pistol (vr_nailpistol.qc)
	qc::VR_WeaponUtil_EntAddWeapon (self, WID_NAILPISTOL);
	// VR: the heavy revolver (vr_revolver.qc)
	qc::VR_WeaponUtil_EntAddWeapon (self, WID_REVOLVER);
	qc::VR_ItemUtil_EntAddItem (self, qk::IID_KEY1);
	qc::VR_ItemUtil_EntAddItem (self, qk::IID_KEY2);
	self.set (&qfields::impulse, 0.0f);
	qc::W_SetCurrentAmmo (self);
}

// weapons.qc:4313
float GetCycledWeapon (int xPlayer, float xDir, float xWeapon, float, int xOutWeaponFlags)
{
	QCPP_VM ();
	const FnFrame frame (fnum::GetCycledWeapon);
	float minWeapon = WID_GRAPPLE;
	float maxWeapon = WID_LASER_CANNON;
	if (qc::VR_FlatPlay (Ent (xPlayer)) != 0.0f)
	{
		minWeapon = WID_FIST;
	}
	// (the nail pistol and the heavy revolver too)
	float maxIterations = maxWeapon + 3.0f;
	float skipEmptyWeapons = 0.0f;
	float originalWeapon = xWeapon;
	float resultWeapon = originalWeapon;
	float iterations = 0.0f;
	while (frame.turn () && (iterations < maxIterations))
	{
		xWeapon = qc::VR_Revolver_CycleStep (xWeapon, xDir);
		bool t0 = (xWeapon > maxWeapon) && (xWeapon != WID_NAILPISTOL);
		bool t1 = xWeapon != WID_REVOLVER;
		if (t0 && t1)
		{
			xWeapon = minWeapon;
		}
		else if (xWeapon < minWeapon)
		{
			xWeapon = maxWeapon;
		}
		if (xWeapon == originalWeapon)
		{
			break;
		}
		t0 = xWeapon != WID_FIST;
		if (t0)
		{
			t1 = !qc::VR_WeaponUtil_EntHasWeapon (Ent (xPlayer), xWeapon);
		}
		if (t0 && t1)
		{
		}
		else
		{
			// !PlayerHasAmmoForWeapon(xPlayer, xWeapon, 0 /* weaponflags ./))
			t0 = (skipEmptyWeapons != 0.0f) && !qc::PlayerHasAmmoForWeapon (Ent (xPlayer), xWeapon, 0.0f);
			if (skipEmptyWeapons && t0)
			{
			}
			else
			{
				resultWeapon = xWeapon;
				break;
			}
		}
		iterations = iterations + 1.0f;
	}
	QCPP_STOREP (xOutWeaponFlags, I (616));
	return resultWeapon;
}

// weapons.qc:4369
float getWeaponCycleMode (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::getWeaponCycleMode);
	if (!(!(!(float)((int)self->vrbits0 & (int)qk::QVR_VRBITS0_HANDSTRACKED))) || !self->ishuman)
	{
		return qk::QVR_WEAPONCYCLEMODE_ALLOWED;
	}
	if (qc::VR_FlatPlay (self) != 0.0f)
	{
		return qk::QVR_WEAPONCYCLEMODE_ALLOWED;
	}
	return bi::clientpref (self, G->cvarh_vr_weapon_cycle_mode);
}

// weapons.qc:4389
void CycleWeaponCommandImpl (Ent self, float xHand, float xWeapon, int xOutWeapon, float xWeaponFlags, int xOutWeaponFlags, float xDir)
{
	QCPP_VM ();
	const FnFrame frame (fnum::CycleWeaponCommandImpl);
	self.set (&qfields::impulse, 0.0f);
	float newWeapon = qc::GetCycledWeapon (self.ofs (), xDir, xWeapon, xWeaponFlags, xOutWeaponFlags);
	if (newWeapon != xWeapon)
	{
		qc::VR_FlatReload_CycleOut (self, xHand, xWeapon, xWeaponFlags);
		QCPP_STOREP (xOutWeapon, QI (newWeapon));
		qc::VRCycleEntWeaponInst (self, xHand, newWeapon);
		qc::VR_FlatReload_CycleIn (self, xHand);
		qc::W_SetCurrentAmmoFor (self, xHand);
	}
}

// weapons.qc:4418
void CycleWeaponCommand (Ent self, float xHand, float xWeapon, int xOutWeapon, float xWeaponFlags, int xOutWeaponFlags)
{
	const FnFrame frame (fnum::CycleWeaponCommand);
	qc::CycleWeaponCommandImpl (self, xHand, xWeapon, xOutWeapon, xWeaponFlags, xOutWeaponFlags, 1.0f);
}

// weapons.qc:4435
void CycleWeaponReverseCommand (Ent self, float xHand, float xWeapon, int xOutWeapon, float xWeaponFlags, int xOutWeaponFlags)
{
	const FnFrame frame (fnum::CycleWeaponReverseCommand);
	qc::CycleWeaponCommandImpl (self, xHand, xWeapon, xOutWeapon, xWeaponFlags, xOutWeaponFlags, -1.0f);
}

// weapons.qc:4450
void ServerflagsCommand ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ServerflagsCommand);
	if (G->deathmatch != 0.0f)
	{
		return;
	}
	G->serverflags = (G->serverflags * 2.0f) + 1.0f;
}

// weapons.qc:4457
void QuadCheat (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::QuadCheat);
	if (G->deathmatch != 0.0f)
	{
		return;
	}
	self.set (&qfields::super_time, 1.0f);
	self.set (&qfields::super_damage_finished, G->time + 30.0f);
	qc::VR_ItemUtil_EntAddItem (self, qk::IID_QUAD);
}

// weapons.qc:4467
void InvisibilityCheat (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::InvisibilityCheat);
	if (G->deathmatch != 0.0f)
	{
		return;
	}
	self.set (&qfields::invisible_time, 1.0f);
	self.set (&qfields::invisible_finished, G->time + 30.0f);
	qc::VR_ItemUtil_EntAddItem (self, qk::IID_INVISIBILITY);
}

// weapons.qc:4479
void WetsuitCheat (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::WetsuitCheat);
	if (G->deathmatch || G->coop)
	{
		return;
	}
	qc::VR_ItemUtil_EntAddItem (self, qk::IID_WETSUIT);
	self.set (&qfields::wetsuit_time, 1.0f);
	self.set (&qfields::wetsuit_finished, G->time + 30.0f);
	bi::bprint (qstr::wetsuit_cheat_nl);
}

// weapons.qc:4491
void EmpathyShieldsCheat (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::EmpathyShieldsCheat);
	if (G->deathmatch || G->coop)
	{
		return;
	}
	qc::VR_ItemUtil_EntAddItem (self, qk::IID_EMPATHY_SHIELDS);
	self.set (&qfields::empathy_time, 1.0f);
	self.set (&qfields::empathy_finished, G->time + 30.0f);
	bi::bprint (qstr::empathy_shields_cheat_nl);
}

// weapons.qc:4501
void DumpEntities ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::DumpEntities);
	float i = 1.0f;
	int head = bi::nextent (G->world).ofs ();
	while (frame.turn () && (head != G->world.ofs ()))
	{
		game::dprint (i, qstr::space, E (head)->classname, qstr::nl);
		head = bi::nextent (Ent (head)).ofs ();
		i = i + 1.0f;
	}
}

// weapons.qc:4519
void DumpLiveEntities ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::DumpLiveEntities);
	float i = 1.0f;
	int head = bi::nextent (G->world).ofs ();
	while (frame.turn () && (head != G->world.ofs ()))
	{
		if (E (head)->health > 0.0f)
		{
			game::dprint (i, qstr::space, E (head)->classname, qstr::space, E (head)->origin, qstr::nl, qstr::nl_2);
		}
		head = bi::nextent (Ent (head)).ofs ();
		i = i + 1.0f;
	}
}

// weapons.qc:4543
void Genocide ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::Genocide);
	if (G->deathmatch || G->coop)
	{
		return;
	}
	bi::bprint (qstr::genocide_nl);
	int head = bi::nextent (G->world).ofs ();
	while (frame.turn () && (head != G->world.ofs ()))
	{
		if (E (head)->health > 0.0f && (float)((int)E (head)->flags & (int)qk::FL_MONSTER))
		{
			qc::T_Damage (Ent (head), G->world, G->world, E (head)->health + 10.0f);
		}
		head = bi::nextent (Ent (head)).ofs ();
	}
}

// weapons.qc:4562
void ToggleDump ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ToggleDump);
	G->dump_coord = 1.0f - G->dump_coord;
	if (G->dump_coord == 1.0f)
	{
		bi::bprint (qstr::dumping_player_location_nl);
	}
}

// weapons.qc:4568
void DumpCoordinates ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::DumpCoordinates);
	int pl = bi::checkclient ().ofs ();
	if (pl)
	{
		game::bprint (qstr::player_2, E (pl)->origin, qstr::nl);
	}
}

// weapons.qc:4580
void CheatSpawnAllWeaponDrops ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::CheatSpawnAllWeaponDrops);
	const Ent self = game::self ();
	qc::CheatCommand (self);
	QSETV (OFS_PARM2, self->origin);
	I (OFS_PARM0) = G->self.ofs ();
	F (OFS_PARM1) = WID_GRAPPLE;
	QCPP_CALL (201297, 3, game::entry<qc::CreateWeaponDrop>);
	QSETV (OFS_PARM2, self->origin);
	I (OFS_PARM0) = G->self.ofs ();
	F (OFS_PARM1) = WID_AXE;
	QCPP_CALL (201301, 3, game::entry<qc::CreateWeaponDrop>);
	QSETV (OFS_PARM2, self->origin);
	I (OFS_PARM0) = G->self.ofs ();
	F (OFS_PARM1) = WID_MJOLNIR;
	QCPP_CALL (201305, 3, game::entry<qc::CreateWeaponDrop>);
	QSETV (OFS_PARM2, self->origin);
	I (OFS_PARM0) = G->self.ofs ();
	F (OFS_PARM1) = WID_SHOTGUN;
	QCPP_CALL (201309, 3, game::entry<qc::CreateWeaponDrop>);
	QSETV (OFS_PARM2, self->origin);
	I (OFS_PARM0) = G->self.ofs ();
	F (OFS_PARM1) = WID_SUPER_SHOTGUN;
	QCPP_CALL (201313, 3, game::entry<qc::CreateWeaponDrop>);
	QSETV (OFS_PARM2, self->origin);
	I (OFS_PARM0) = G->self.ofs ();
	F (OFS_PARM1) = WID_NAILGUN;
	QCPP_CALL (201317, 3, game::entry<qc::CreateWeaponDrop>);
	QSETV (OFS_PARM2, self->origin);
	I (OFS_PARM0) = G->self.ofs ();
	F (OFS_PARM1) = WID_SUPER_NAILGUN;
	QCPP_CALL (201321, 3, game::entry<qc::CreateWeaponDrop>);
	QSETV (OFS_PARM2, self->origin);
	I (OFS_PARM0) = G->self.ofs ();
	F (OFS_PARM1) = WID_GRENADE_LAUNCHER;
	QCPP_CALL (201325, 3, game::entry<qc::CreateWeaponDrop>);
	QSETV (OFS_PARM2, self->origin);
	I (OFS_PARM0) = G->self.ofs ();
	F (OFS_PARM1) = WID_PROXIMITY_GUN;
	QCPP_CALL (201329, 3, game::entry<qc::CreateWeaponDrop>);
	QSETV (OFS_PARM2, self->origin);
	I (OFS_PARM0) = G->self.ofs ();
	F (OFS_PARM1) = WID_ROCKET_LAUNCHER;
	QCPP_CALL (201333, 3, game::entry<qc::CreateWeaponDrop>);
	QSETV (OFS_PARM2, self->origin);
	I (OFS_PARM0) = G->self.ofs ();
	F (OFS_PARM1) = WID_LIGHTNING;
	QCPP_CALL (201337, 3, game::entry<qc::CreateWeaponDrop>);
	QSETV (OFS_PARM2, self->origin);
	I (OFS_PARM0) = G->self.ofs ();
	F (OFS_PARM1) = WID_LASER_CANNON;
	QCPP_CALL (201341, 3, game::entry<qc::CreateWeaponDrop>);
}

// weapons.qc:4598
void CheatSpawnWeaponDrop (float wid)
{
	QCPP_VM ();
	const FnFrame frame (fnum::CheatSpawnWeaponDrop);
	const Ent self = game::self ();
	qc::CreateWeaponDrop (G->self, wid, self->origin);
}

// weapons.qc:4610
float VR_HasOtherAmmo (Ent self, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_HasOtherAmmo);
	float weapon = (self->weapon * (xHand != qk::cVR_OffHand)) + (self->weapon2 * (xHand == qk::cVR_OffHand));
	// (its secondary's projectile not here)
	if (!qc::WeaponSupportsSecondaryAmmoFlag (weapon) ||
	    (weapon != WID_SWORD && !qc::VR_Pack_WeaponFlags (weapon, qk::QVR_WPNFLAG_USE_SECONDARY_AMMO)))
	{
		return 0.0f;
	}
	if (weapon == WID_LIGHTNING &&
	    qc::AD_PlasmaGun (self,
	                      xHand,
	                      (self->weaponflags * (xHand != qk::cVR_OffHand)) +
	                          (self->weaponflags2 * (xHand == qk::cVR_OffHand))))
	{
		// AD support: AD's Plasma Gun fires cells only (AD's W_FirePlasma), no button (vr_weapons.inc slot 35)
		return 0.0f;
	}
	return float (!qc::DW_LanceInHand (self, xHand));
}

// weapons.qc:4627
void ToggleSecondaryAmmo (float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ToggleSecondaryAmmo);
	const Ent self = game::self ();
	int ternary_77502;
	float weapon = (self->weapon * (xHand != qk::cVR_OffHand)) + (self->weapon2 * (xHand == qk::cVR_OffHand));
	if (!QI (qc::VR_HasOtherAmmo (self, xHand)))
	{
		if (qc::DW_LanceInHand (self, xHand) != 0.0f)
		{
			// (flatlance_test.sh)
			bi::dprint (qstr::ammo_switch_refused_the_crystal_lance);
		}
		return;
	}
	if (qc::VR_Reload_AmmoByMag (G->self, xHand) != 0.0f)
	{
		// (vr_ammomags_test.qc)
		bi::dprint (qstr::ammo_switch_refused_the_rounds_loaded);
		return;
	}
	// if(cvar_hget(cvarh_vr_ammo_switch_empty_hand) && !VR_FlatPlay(self) && !VRIsHandEmpty(self, VRGetOtherHand(xHand)))
	// (flat-screen play's N key: no other hand to reach for the ammo with, so dual wielding switches too: his words
	// 2026-12-03, flipgrip3)
	if (bi::clientpref (self, G->cvarh_vr_ammo_switch_empty_hand) != 0.0f && qc::VR_FlatPlay (G->self) == 0.0f &&
	    !qc::VRIsHandEmpty (G->self, (0.0f * (xHand != qk::cVR_OffHand)) + (xHand == qk::cVR_OffHand)))
	{
		bi::dprint (qstr::ammo_switch_refused_the_other_hand);
		qc::VRGunHaptic (self,
		                 (0.0f * (xHand != qk::cVR_OffHand)) + float (xHand == qk::cVR_OffHand),
		                 0.150000006f,
		                 40.0f,
		                 0.600000024f);
		qc::sound (G->self,
		           (xHand != qk::cVR_OffHand) + (qk::CHAN_WEAPON2 * (xHand == qk::cVR_OffHand)),
		           qstr::weapons_lock4_wav,
		           0.400000006f,
		           qk::ATTN_NORM);
		return;
	}
	float t13 = (0.0f * (xHand != qk::cVR_OffHand)) + (xHand == qk::cVR_OffHand);
	float t19 = (self->weapon * (t13 != 0.0f)) + (self->weapon2 * (t13 == 0.0f));
	bi::dprint (
	    bi::sprintf (qstr::ammo_switch_toggled_other_hand_weapon,
	                 t19,
	                 qc::VRIsHandEmpty (G->self, (0.0f * (xHand != qk::cVR_OffHand)) + (xHand == qk::cVR_OffHand)) != 0.0f
	                     ? qstr::empty_2.id ()
	                     : qstr::full.id ()));
	if (qc::VR_Reload_MagIn (G->self, xHand) != 0.0f)
	{
		qc::VR_Reload_EjectOut (G->self, xHand, 40.0f, qstr::the_ammo_changed);
	}
	else
	{
		if (qc::VR_FlatPlay (G->self) != 0.0f)
		{
			qc::VR_FlatReload_AmmoSwitch (xHand);
		}
		else
		{
			qc::VRTryUnloadWeapon (self,
			                       G->self,
			                       xHand,
			                       weapon,
			                       (self->weaponflags * (xHand != qk::cVR_OffHand)) +
			                           (self->weaponflags2 * (xHand == qk::cVR_OffHand)));
		}
	}
	qc::VRGunHaptic (self, (0.0f * (xHand != qk::cVR_OffHand)) + float (xHand == qk::cVR_OffHand), 0.300000012f, 75.0f, 1.0f);
	qc::sound (G->self,
	           (xHand != qk::cVR_OffHand) + (qk::CHAN_WEAPON2 * (xHand == qk::cVR_OffHand)),
	           qstr::buttons_switch02_wav,
	           0.5f,
	           qk::ATTN_NORM);
	float t31 = (self->weaponflags * (xHand != qk::cVR_OffHand)) + (self->weaponflags2 * (xHand == qk::cVR_OffHand));
	qc::VRSetWeaponFlags (self,
	                      xHand,
	                      (float)((int)(float)((int)t31 & (int)-2.0f) |
	                              (int)(float)((int)qk::QVR_WPNFLAG_USE_SECONDARY_AMMO & (int)(-1.0f - t31))));
	qc::W_SetCurrentAmmoFor (self, xHand);
	// (flat_ammo_key_test.sh)
	float t34 = qc::WeaponIdToWeaponName (weapon).bits ();
	if ((float)((int)((self->weaponflags * (xHand != qk::cVR_OffHand)) + (self->weaponflags2 * (xHand == qk::cVR_OffHand))) &
	            (int)qk::QVR_WPNFLAG_USE_SECONDARY_AMMO) != 0.0f)
	{
		ternary_77502 = qstr::its_other.id ();
	}
	else
	{
		ternary_77502 = qstr::its_own.id ();
	}
	bi::dprint (bi::sprintf (qstr::ammo_hand_g_s_s_ammo, xHand, t34, ternary_77502));
}

// weapons.qc:4717
float VR_Impulse_HandReady (Ent self, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Impulse_HandReady);
	float ternary;
	if (xHand == qk::cVR_OffHand)
	{
		ternary = self->offhand_attack_finished;
	}
	else
	{
		ternary = self->attack_finished;
	}
	return G->time >= ternary;
}

// weapons.qc:4723
void VR_Impulse_CycleHand (Ent self, float xHand, float xReverse)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Impulse_CycleHand);
	float t0;
	int t1;
	if (qc::getWeaponCycleMode (self) != qk::QVR_WEAPONCYCLEMODE_ALLOWED)
	{
		return;
	}
	if (xHand == qk::cVR_OffHand)
	{
		if (xReverse != 0.0f)
		{
			t0 = QF (QCPP_ADDRESS (self, fld::weapon2, 201582));
			t1 = QCPP_ADDRESS (self, fld::weaponflags2, 201583);
			qc::CycleWeaponReverseCommand (self, qk::cVR_OffHand, self->weapon2, QI (t0), self->weaponflags2, t1);
			return;
		}
		t0 = QF (QCPP_ADDRESS (self, fld::weapon2, 201591));
		t1 = QCPP_ADDRESS (self, fld::weaponflags2, 201592);
		qc::CycleWeaponCommand (self, qk::cVR_OffHand, self->weapon2, QI (t0), self->weaponflags2, t1);
		return;
	}
	if (xReverse != 0.0f)
	{
		t0 = QF (QCPP_ADDRESS (self, fld::weapon, 201602));
		t1 = QCPP_ADDRESS (self, fld::weaponflags, 201603);
		qc::CycleWeaponReverseCommand (self, qk::cVR_MainHand, self->weapon, QI (t0), self->weaponflags, t1);
		return;
	}
	t0 = QF (QCPP_ADDRESS (self, fld::weapon, 201611));
	t1 = QCPP_ADDRESS (self, fld::weaponflags, 201612);
	qc::CycleWeaponCommand (self, qk::cVR_MainHand, self->weapon, QI (t0), self->weaponflags, t1);
}

// weapons.qc:4746
void VR_Impulse_WeaponButton (float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Impulse_WeaponButton);
	const Ent self = game::self ();
	if (((self->weapon * (xHand != qk::cVR_OffHand)) + (self->weapon2 * (xHand == qk::cVR_OffHand))) == WID_GRAPPLE)
	{
		qc::VR_Grapple_Detach (xHand);
		return;
	}
	if ((qc::VR_FlatPlay (G->self) && !qc::VR_HasOtherAmmo (self, xHand)) &&
	    !(((self->weapon * (xHand != qk::cVR_OffHand)) + (self->weapon2 * (xHand == qk::cVR_OffHand))) == 0.0f))
	{
		// (flat_ammo_key_test.sh)
		bi::dprint (bi::sprintf (qstr::ammo_switch_no_other_ammo_hand, xHand));
		qc::VR_RevGrip_Flip (self, xHand);
		return;
	}
	qc::ToggleSecondaryAmmo (xHand);
}

// weapons.qc:4768
void VR_FlatToolgun_Toggle (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlatToolgun_Toggle);
	if (!self->ishuman || self->health <= 0.0f)
	{
		return;
	}
	if ((self->weapon == WID_TOOLGUN) && self->vr_flattg_on)
	{
		// (the weapon kept meanwhile: back as it was)
		qc::VRPassEntWeapon (self, qk::cVR_MainHand, self->vr_flattg_wid);
		qc::VRSetEntWeaponFlags (self, qk::cVR_MainHand, self->vr_flattg_flags);
		qc::VRSetEntWeaponInst (self, qk::cVR_MainHand, qc::WeaponInst_Owned (self, self->vr_flattg_wid, self->vr_flattg_inst));
		self.set (&qfields::vr_flattg_on, 0.0f);
		self.set (&qfields::vr_flattg_inst, G->world);
		qc::W_SetCurrentAmmo (self);
		bi::dprint (bi::sprintf (qstr::flat_toolgun_put_away_back_to, self->weapon));
		return;
	}
	if (self->weapon == WID_TOOLGUN)
	{
		// (a toolgun taken by hand: it stays)
		return;
	}
	// ammosync: a weapon still kept from before (the toolgun left the hand some other way and the kept one found no
	// place: VR_FlatToolgun_Guard) is never written over: it goes to a holster first, or this press is refused
	if (self->vr_flattg_on && !qc::VR_FlatToolgun_Stow (self))
	{
		Con_DPrintf ("flat toolgun: refused: weapon %g still kept and every holster taken\n", self->vr_flattg_wid);
		return;
	}
	self.set (&qfields::vr_flattg_on, 1.0f);
	self.set (&qfields::vr_flattg_wid, self->weapon);
	self.set (&qfields::vr_flattg_flags, self->weaponflags);
	self.set (&qfields::vr_flattg_inst, qc::VRGetEntWeaponInst (self, qk::cVR_MainHand));
	qc::VRSetEntWeapon (self, qk::cVR_MainHand, WID_TOOLGUN);
	qc::VRSetEntWeaponFlags (self, qk::cVR_MainHand, 0.0f);
	qc::VRSetEntWeaponInst (self, qk::cVR_MainHand, qc::WeaponInst_New (0.0f));
	qc::W_SetCurrentAmmo (self);
	bi::dprint (bi::sprintf (qstr::flat_toolgun_in_the_main_hand, self->vr_flattg_wid));
}

// ammosync (2026-12-04): the weapon the flat toolgun (F7) keeps while it is out (.vr_flattg_wid, _flags, _inst) is never
// lost. Its record is one the server's sweep keeps (vr_server.cpp sweepWeaponInsts: .vr_flattg_inst is among the
// fields that hold records; before, the record was freed the frame F7 was pressed, and the shotgun came back with a freed
// record: 0 rounds, a reload that filled nothing, no shot). A weapon key, a flat holster key or the weapon cycle puts the
// toolgun away first (ImpulseCommands: VR_FlatToolgun_PutAway), the level's end too (SetChangeParms); the toolgun leaving
// the hand any other way (dropped, thrown, holstered) gives the kept weapon back (VR_FlatToolgun_Guard, each frame).

// the kept weapon into the first empty holster (the toolgun's order: hips, uppers, shoulders); FALSE: every one taken
float VR_FlatToolgun_Stow (Ent self)
{
	QCPP_VM ();
	if (!self->vr_flattg_on)
	{
		return 1.0f;
	}
	const float order[6] = {6.0f,
	                        qk::AID_LAVA_NAILS, // (QVR_HS_LEFT_HIP_HOLSTER)
	                        9.0f,
	                        qk::FL_CLIENT, // (QVR_HS_LEFT_UPPER_HOLSTER)
	                        4.0f,
	                        3.0f};
	for (const float hs : order)
	{
		if (qc::getHolsterWeapon (self, hs) != 0.0f)
		{
			continue;
		}
		const Ent inst = qc::WeaponInst_Owned (self, self->vr_flattg_wid, self->vr_flattg_inst);
		qc::VR_FlatHolster_Set (self, hs, self->vr_flattg_wid, self->vr_flattg_flags, inst);
		Con_DPrintf ("flat toolgun: the kept weapon %g into holster %g\n", self->vr_flattg_wid, hs);
		self.set (&qfields::vr_flattg_on, 0.0f);
		self.set (&qfields::vr_flattg_inst, G->world);
		return 1.0f;
	}
	return 0.0f;
}

// the toolgun out (F7): put away, the kept weapon back in the main hand, as F7 again does
void VR_FlatToolgun_PutAway (Ent self)
{
	QCPP_VM ();
	if (self->vr_flattg_on && self->weapon == 19.0f && self->health > 0.0f)
	{
		qc::VR_FlatToolgun_Toggle (self);
	}
}

// each frame (PlayerPostThink): the toolgun gone from the main hand by another way than F7: the kept weapon back in the
// empty hand (or a holster, the hand holding another); dead: forgotten (his weapons go as he does)
void VR_FlatToolgun_Guard (Ent self)
{
	QCPP_VM ();
	if (!self->vr_flattg_on || self->weapon == 19.0f)
	{
		return;
	}
	if (self->health <= 0.0f)
	{
		self.set (&qfields::vr_flattg_on, 0.0f);
		self.set (&qfields::vr_flattg_inst, G->world);
		return;
	}
	// (in a headset the toolgun leaves the hand as its grip lets go: a gun put in that open hand would fall too, so the
	// kept one goes to a holster there; flat-screen, back in the hand)
	if (self->weapon == 0.0f && !qc::VR_FlatPlay (self) && qc::VR_FlatToolgun_Stow (self))
	{
		return;
	}
	if (self->weapon == 0.0f)
	{
		qc::VRPassEntWeapon (self, 1.0f, self->vr_flattg_wid);
		qc::VRSetEntWeaponFlags (self, 1.0f, self->vr_flattg_flags);
		qc::VRSetEntWeaponInst (self, 1.0f, qc::WeaponInst_Owned (self, self->vr_flattg_wid, self->vr_flattg_inst));
		self.set (&qfields::vr_flattg_on, 0.0f);
		self.set (&qfields::vr_flattg_inst, G->world);
		qc::W_SetCurrentAmmo (self);
		Con_DPrintf ("flat toolgun: gone from the hand: weapon %g back in it\n", self->weapon);
		return;
	}
	qc::VR_FlatToolgun_Stow (self); // (every holster taken: kept until the hand is empty)
}

// weapons.qc:4800
void ImpulseCommands ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ImpulseCommands);
	float t1 = F (77530); // (read before written on a path: the VM's slot)
	float t2 = F (77531); // (read before written on a path: the VM's slot)
	float t3 = F (77532); // (read before written on a path: the VM's slot)
	float t6 = F (81362); // (read before written on a path: the VM's slot)
	float cheatHand, cheatWid, ternary, cheatFlags, ternary_77503, cheatVar, ternary_77505, adAnyway, fgWant,
	    ternary_77513, ternary_77514, ternary_77515, ternary_77516, throwUp, throwCancel, grabImp, flatHand,
	    ternary_77521, cycleHand, ternary_77523, backHand, ternary_77525, testHand, testIndex, testType, t0;
	int t4 = I (77533); // (read before written on a path: the VM's slot)
	int made;
#ifdef QVR_TESTS
	float hs, hsc; // (the holster gives below: impulses 90-95, 148)
	int hsInst, hsModel;
	// if(!deathmatch && (!coop || self.impulse == 241 || self.impulse == 230) && VR_TestImpulse())
	// (230: the chainsaws and drills in your hands started, for mp_drill)
	t0 = !G->deathmatch;
	if (QI (t0))
	{
		t1 = !G->coop;
		if (!QI (t1))
		{
			t2 = E (G->self)->impulse == 241.0f || E (G->self)->impulse == 230.0f;
		}
		t1 = t1 || t2;
	}
	if ((t0 && t1) && qc::VR_TestImpulse ())
	{
		return;
	}
#endif
	// ammosync: the flat toolgun (F7) out: a weapon key (1-8, 225, 226), the weapon cycle (10, 12), a flat holster key
	// (24-38, 60-79, 81, 86-89) puts it away first: they act on the kept weapon, back in the hand (a key's weapon was a
	// clone of the toolgun's record, 0 rounds; a holster took the toolgun and the kept weapon was lost)
	{
		const float imp = E (G->self)->impulse;
		if ((imp >= 1.0f && imp <= 8.0f) || imp == 10.0f || imp == 12.0f || imp == 225.0f || imp == 226.0f ||
		    (imp >= 24.0f && imp <= 38.0f) || (imp >= 60.0f && imp <= 79.0f) || imp == 81.0f ||
		    (imp >= 86.0f && imp <= 89.0f))
		{
			qc::VR_FlatToolgun_PutAway (game::self ());
		}
	}
	t0 = qc::VR_FlatHolster_Impulses () != 0.0f;
	if (QI (t0))
	{
		return;
	}
	t0 = !G->deathmatch;
	if (QI (t0))
	{
		t1 = E (G->self)->impulse == 149.0f;
		if (!QI (t1))
		{
			t2 = E (G->self)->impulse >= 150.0f;
			if (QI (t2))
			{
				t3 = E (G->self)->impulse < 190.0f;
			}
			t2 = t2 && t3;
		}
		t1 = t1 || t2;
	}
	if (t0 && t1)
	{
		cheatHand = qk::cVR_MainHand;
		if (E (G->self)->impulse == 149.0f)
		{
			t0 = qbi::rint (qbi::cvar_hget (G->cvarh_vr_test_give_wid));
			ternary = t0;
		}
		else
		{
			ternary = E (G->self)->impulse - 150.0f;
		}
		cheatWid = ternary;
		if (E (G->self)->impulse == 149.0f)
		{
			t0 = qbi::rint (qbi::cvar_hget (G->cvarh_vr_test_give_flags));
			ternary_77503 = t0;
		}
		else
		{
			ternary_77503 = 0.0f;
		}
		cheatFlags = ternary_77503;
		if (E (G->self)->impulse == 149.0f)
		{
			t0 = qbi::rint (qbi::cvar_hget (G->cvarh_vr_test_give_variant));
			ternary_77505 = t0;
		}
		else
		{
			ternary_77505 = 0.0f;
		}
		cheatVar = ternary_77505;
		if (E (G->self)->impulse >= 170.0f)
		{
			cheatHand = qk::cVR_OffHand;
			cheatWid = E (G->self)->impulse - 170.0f;
		}
		adAnyway = (E (G->self)->impulse == 149.0f && qbi::cvar_hget (G->cvarh_vr_test_give_ad)) &&
		           qc::VR_IsADGun (cheatWid);
		if (adAnyway != 0.0f)
		{
			// (VR_ADGun_Ensure's, defined later: setmodel makes and precaches it)
			made = bi::spawn ().ofs ();
			bi::setmodel (Ent (made), Str (QI (qc::WeaponIdToModel (cheatWid, 0.0f).bits ())));
			bi::remove (Ent (made));
		}
		// if(cheatWid < 0 || (cheatWid >= WID_ADROCKET && cheatWid <= WID_ADCROSSBOW && !VR_ADGun_Available() && !adAnyway))
		t0 = cheatWid < 0.0f;
		if (!QI (t0))
		{
			t2 = cheatWid <= 28.0f;
			t1 = (cheatWid >= WID_ADROCKET) && t2;
			if (QI (t1))
			{
				t2 = !qc::VR_ADGun_Available ();
			}
			t1 = t1 && t2;
			t1 = t1 && (!adAnyway);
		}
		if (t0 || t1)
		{
			game::self ().set (&qfields::impulse, 0.0f);
			return;
		}
		game::self ().set (&qfields::impulse, 0.0f);
		if (cheatWid > WID_LAST)
		{
			// no such weapon (it broke the hand's weapon state)
			return;
		}
		qc::VR_WeaponUtil_EntAddWeapon (G->self, cheatWid);
		// (a new one: the old is gone)
		F (OFS_RETURN) = qc::WeaponIdToBaseClipSize (cheatWid);
		qc::VRGiveEntWeapon (G->self, cheatHand, cheatWid, cheatFlags, F (OFS_RETURN));
		if (cheatVar == 1.0f)
		{
			t0 = qc::VRGetEntWeaponInst (G->self, cheatHand).bits ();
			F (OFS_RETURN) = qc::AD_UpgradeFor (cheatWid);
			Ent (QI (t0)).set (&qfields::wi_adup, F (OFS_RETURN));
		}
		else if ((cheatVar == 2.0f) && (cheatWid == WID_SUPER_SHOTGUN))
		{
			I (OFS_RETURN) = qc::VRGetEntWeaponInst (G->self, cheatHand).ofs ();
			Ent (I (OFS_RETURN)).set (&qfields::wi_dwvar, qk::DW_VAR_ROTARY);
		}
		if (cheatVar != 0.0f)
		{
			F (OFS_RETURN) = qc::VR_ClipSizeIn (G->self, cheatHand);
			qc::VRSetEntWeaponClip (G->self, cheatHand, F (OFS_RETURN));
		}
		qc::W_SetCurrentAmmoFor (game::self (), cheatHand);
		game::self ().set (&qfields::impulse, 0.0f);
		return;
	}
#ifdef QVR_TESTS
	t0 = !G->deathmatch;
	if (QI (t0))
	{
		t1 = E (G->self)->impulse >= 90.0f;
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		t1 = E (G->self)->impulse < 96.0f;
	}
	if (t0 && t1)
	{
		hs = E (G->self)->impulse - 90.0f;
		game::self ().set (&qfields::impulse, 0.0f);
		qc::VR_WeaponUtil_EntAddWeapon (G->self, WID_SHOTGUN);
		hsInst = qc::WeaponInst_New (qc::WeaponIdToBaseClipSize (WID_SHOTGUN)).ofs ();
		hsModel = qc::WeaponIdToModel (WID_SHOTGUN, 0.0f).id ();
		if (hs == 0.0f)
		{
			game::self ().set (&qfields::holsterweapon0, WID_SHOTGUN);
			game::self ().set (&qfields::holsterweaponflags0, 0.0f);
			game::self ().set (&qfields::holsterweaponinst0, Ent (hsInst));
			game::self ().set (&qfields::holsterweaponmodel0, game::Str (hsModel));
		}
		if (hs == 1.0f)
		{
			game::self ().set (&qfields::holsterweapon1, WID_SHOTGUN);
			game::self ().set (&qfields::holsterweaponflags1, 0.0f);
			game::self ().set (&qfields::holsterweaponinst1, Ent (hsInst));
			game::self ().set (&qfields::holsterweaponmodel1, game::Str (hsModel));
		}
		if (hs == 2.0f)
		{
			game::self ().set (&qfields::holsterweapon2, WID_SHOTGUN);
			game::self ().set (&qfields::holsterweaponflags2, 0.0f);
			game::self ().set (&qfields::holsterweaponinst2, Ent (hsInst));
			game::self ().set (&qfields::holsterweaponmodel2, game::Str (hsModel));
		}
		if (hs == 3.0f)
		{
			game::self ().set (&qfields::holsterweapon3, WID_SHOTGUN);
			game::self ().set (&qfields::holsterweaponflags3, 0.0f);
			game::self ().set (&qfields::holsterweaponinst3, Ent (hsInst));
			game::self ().set (&qfields::holsterweaponmodel3, game::Str (hsModel));
		}
		if (hs == 4.0f)
		{
			game::self ().set (&qfields::holsterweapon4, WID_SHOTGUN);
			game::self ().set (&qfields::holsterweaponflags4, 0.0f);
			game::self ().set (&qfields::holsterweaponinst4, Ent (hsInst));
			game::self ().set (&qfields::holsterweaponmodel4, game::Str (hsModel));
		}
		if (hs == 5.0f)
		{
			game::self ().set (&qfields::holsterweapon5, WID_SHOTGUN);
			game::self ().set (&qfields::holsterweaponflags5, 0.0f);
			game::self ().set (&qfields::holsterweaponinst5, Ent (hsInst));
			game::self ().set (&qfields::holsterweaponmodel5, game::Str (hsModel));
		}
		bi::dprint (bi::sprintf (qstr::holster_give_s_holster_g_a, E (G->self)->netname.bits (), hs));
		return;
	}
	t0 = !G->deathmatch;
	if (QI (t0))
	{
		t1 = E (G->self)->impulse == 148.0f;
	}
	if (t0 && t1)
	{
		game::self ().set (&qfields::impulse, 0.0f);
		hsc = 0.0f;
		for (;;)
		{
			frame.loop ();
			if (!(hsc < 6.0f))
				break;
			// VR_FlatHolster_Set(VR_FlatHolster_Hotspot(hsc), WID_FIST, 0, world);
			F (OFS_PARM0) = qc::VR_FlatHolster_Hotspot (hsc);
			F (OFS_PARM1) = 0.0f;
			F (OFS_PARM2) = 0.0f;
			I (OFS_PARM3) = G->world.ofs ();
			QCPP_CALL (202015, 4, game::entrySelf<qc::VR_FlatHolster_Set>);
			hsc = hsc + 1.0f;
		}
		bi::dprint (bi::sprintf (qstr::holster_give_s_every_holster_emptied, E (G->self)->netname.bits ()));
		return;
	}
#endif
	t0 = E (G->self)->impulse == 46.0f;
	if (!QI (t0))
	{
		t1 = E (G->self)->impulse == 50.0f;
	}
	t0 = t0 || t1;
	if (!QI (t0))
	{
		t1 = E (G->self)->impulse == 51.0f;
	}
	if (t0 || t1)
	{
		if (E (G->self)->impulse == 50.0f)
		{
			ternary_77513 = qk::cVR_OffHand;
		}
		else
		{
			if (E (G->self)->impulse == 51.0f)
			{
				ternary_77514 = qk::cVR_MainHand;
			}
			else
			{
				ternary_77514 = -1.0f;
			}
			ternary_77513 = ternary_77514;
		}
		fgWant = ternary_77513;
		game::self ().set (&qfields::impulse, 0.0f);
		t0 = qc::VR_FlatPlay (G->self) != 0.0f;
		if (QI (t0))
		{
			qc::VR_Forcegrab_FlatGrab (game::self (), fgWant);
		}
		return;
	}
	if (E (G->self)->impulse == 49.0f)
	{
		game::self ().set (&qfields::impulse, 0.0f);
		qc::VR_FlatToolgun_Toggle (game::self ());
		return;
	}
	if (E (G->self)->impulse == 52.0f)
	{
		game::self ().set (&qfields::impulse, 0.0f);
		qc::VR_Attach_Key (G->self);
		return;
	}
	if (E (G->self)->impulse == 47.0f && qc::VR_FlatPlay (G->self))
	{
		game::self ().set (&qfields::impulse, 0.0f);
		qc::VR_Forcegrab_FlatDrop ();
		return;
	}
	// flatkick: impulse 19, the front kick (vr_melee_bash.cpp VR_FlatKick; sent by vr_flatkick.cpp as the leg reaches out)
	if (E (G->self)->impulse == 19.0f) // (vrkick: a headset player's too)
	{
		qc::VR_FlatReload_ProcCancelAll (qstr::a_quick_melee_a_shove);
		qc::VR_FlatKick ();
		game::self ().set (&qfields::impulse, 0.0f);
		return;
	}
	// kickstomp: impulse 114, the kick looking almost straight down: a stomp (vr_melee_bash.cpp VR_FlatStomp; sent by
	// vr_flatkick.cpp as the foot comes down)
	if (E (G->self)->impulse == 114.0f) // (vrkick: a headset player's too)
	{
		qc::VR_FlatReload_ProcCancelAll (qstr::a_quick_melee_a_shove);
		qc::VR_FlatStomp ();
		game::self ().set (&qfields::impulse, 0.0f);
		return;
	}
	// sweepkick: impulse 113, the crouched leg sweep starts (vr_flatlegsweep.cpp gameStart: its stamina, its arc swept on the
	// server's clock; sent by the drawn sweep as its foot reaches the arc)
	if (E (G->self)->impulse == 113.0f && (qc::VR_FlatPlay (G->self) || qvr::flatkick::trackedFlags (G->self.ed ())))
	{
		qc::VR_FlatReload_ProcCancelAll (qstr::a_quick_melee_a_shove);
		qvr::flatlegsweep::gameStart (G->self.ed ());
		qc::VR_Buttons_FootSweep (game::self ());
		game::self ().set (&qfields::impulse, 0.0f);
		return;
	}
	t0 = E (G->self)->impulse == 53.0f;
	if (!QI (t0))
	{
		t1 = E (G->self)->impulse == 54.0f;
	}
	t0 = t0 || t1;
	if (!QI (t0))
	{
		t1 = E (G->self)->impulse == 56.0f;
	}
	if ((t0 || t1) && qc::VR_FlatPlay (G->self))
	{
		// (flatprocreload: its round back in the pouch)
		qc::VR_FlatReload_ProcCancelAll (qstr::a_quick_melee_a_shove);
		if (E (G->self)->impulse == 53.0f)
		{
			ternary_77515 = qk::cVR_OffHand;
		}
		else
		{
			ternary_77515 = qk::cVR_MainHand;
		}
		qc::VR_FlatShove (ternary_77515, float (E (G->self)->impulse == 56.0f));
		game::self ().set (&qfields::impulse, 0.0f);
		return;
	}
	t0 = E (G->self)->impulse == 58.0f;
	if (!QI (t0))
	{
		t1 = E (G->self)->impulse == 59.0f;
	}
	if ((t0 || t1) && qc::VR_FlatPlay (G->self))
	{
		qc::VR_FlatReload_ProcCancelAll (qstr::a_quick_melee_a_bash);
		if (E (G->self)->impulse == 58.0f)
		{
			ternary_77516 = qk::cVR_OffHand;
		}
		else
		{
			ternary_77516 = qk::cVR_MainHand;
		}
		qc::VR_FlatBash (ternary_77516);
		game::self ().set (&qfields::impulse, 0.0f);
		return;
	}
	if (E (G->self)->impulse == 55.0f && qc::VR_FlatPlay (G->self))
	{
		game::self ().set (&qfields::impulse, 0.0f);
		qc::VR_FlatReload_Key ();
		return;
	}
	// if((self.impulse == 99 || (self.impulse >= 106 && self.impulse <= 110)) && VR_FlatPlay(self))
	t0 = E (G->self)->impulse == 99.0f;
	if (!QI (t0))
	{
		t1 = E (G->self)->impulse >= 106.0f;
		if (QI (t1))
		{
			t2 = E (G->self)->impulse <= 110.0f; // (reloadcancel: 110)
		}
		t1 = t1 && t2;
	}
	if ((t0 || t1) && qc::VR_FlatPlay (G->self))
	{
		switch (qcpp_case (E (G->self)->impulse))
		{
			case 99:
				qc::VR_FlatReload_ProcTake ();
				break;
			case 107:
				qc::VR_FlatReload_ProcOpen ();
				break;
			case 108:
				qc::VR_FlatReload_ProcClose ();
				break;
			case 109:
				qc::VR_FlatReload_ProcEject ();
				break;
			case 110:
				// reloadcancel (2026-12-10): the client's cancel by a shot, its fire button held back till the gun is back in
				// its pose (vr_flatprocreload.cpp sendFire): the game's own "fired" cancel, as the button would have.
				qc::VR_FlatReload_ProcCancelAll (qstr::fired);
				break;
			default:
				qc::VR_FlatReload_ProcCancelAll (qstr::the_client_s_cancel);
				break;
		}
		game::self ().set (&qfields::impulse, 0.0f);
		return;
	}
	if (E (G->self)->impulse == 57.0f && qc::VR_FlatPlay (G->self))
	{
		game::self ().set (&qfields::impulse, 0.0f);
		qc::VR_FlatGrenade_Key ();
		return;
	}
	t0 = E (G->self)->impulse == 39.0f;
	if (!QI (t0))
	{
		t1 = E (G->self)->impulse == 40.0f;
	}
	t0 = t0 || t1;
	if (!QI (t0))
	{
		t1 = E (G->self)->impulse == 41.0f;
	}
	if ((t0 || t1) && qc::VR_FlatPlay (G->self))
	{
		throwUp = E (G->self)->impulse == 40.0f;
		throwCancel = E (G->self)->impulse == 41.0f;
		game::self ().set (&qfields::impulse, 0.0f);
		if (throwCancel != 0.0f)
		{
			qc::VR_FlatThrow_Cancel (game::self ());
			return;
		}
		if (throwUp != 0.0f)
		{
			qc::VR_FlatThrow_Release ();
			return;
		}
		qc::VR_FlatThrow_Press (game::self ());
		return;
	}
	t0 = E (G->self)->impulse == 96.0f;
	if (!QI (t0))
	{
		t1 = E (G->self)->impulse == 97.0f;
	}
	t0 = t0 || t1;
	if (!QI (t0))
	{
		t1 = E (G->self)->impulse == 98.0f;
	}
	if ((t0 || t1) && qc::VR_FlatPlay (G->self))
	{
		grabImp = E (G->self)->impulse;
		game::self ().set (&qfields::impulse, 0.0f);
		if (grabImp == 96.0f)
		{
			qc::VR_FlatGrab_Toggle ();
			return;
		}
		if (grabImp == 97.0f)
		{
			qc::VR_FlatGrab_HoldStart ();
			return;
		}
		qc::VR_FlatGrab_HoldEnd ();
		return;
	}
	if (E (G->self)->impulse == 48.0f && qc::VR_FlatPlay (G->self))
	{
		game::self ().set (&qfields::impulse, 0.0f);
		qc::VR_FlatSwapHands (G->self);
		return;
	}
	t0 = E (G->self)->impulse >= 1.0f;
	if (QI (t0))
	{
		t1 = E (G->self)->impulse <= 8.0f;
	}
	if (t0 && t1)
	{
		t0 = qc::VR_FlatPlay (G->self);
		t1 = t0 != 0.0f;
		if (QI (t1))
		{
			t1 = E (G->self)->impulse == 1.0f;
			if (!QI (t1))
			{
				t2 = E (G->self)->impulse == 2.0f;
			}
			t1 = t1 || t2;
		}
		if (t0 && t1)
		{
			if (E (G->self)->impulse == 1.0f)
			{
				ternary_77521 = qk::cVR_OffHand;
			}
			else
			{
				ternary_77521 = qk::cVR_MainHand;
			}
			flatHand = ternary_77521;
			game::self ().set (&qfields::impulse, 0.0f);
			t0 = qc::VR_Impulse_HandReady (game::self (), flatHand);
			t1 = t0 != 0.0f;
			if (QI (t1))
			{
				t1 = !qc::VR_Grapple_ButtonsBusy (flatHand);
			}
			if (t0 && t1)
			{
				qc::VR_Impulse_CycleHand (game::self (), flatHand, 0.0f);
			}
			return;
		}
		F (OFS_RETURN) = qc::getWeaponCycleMode (game::self ());
		if (F (OFS_RETURN) == qk::QVR_WEAPONCYCLEMODE_ALLOWED)
		{
			qc::W_ChangeWeapon (game::self ());
		}
	}
	if (E (G->self)->impulse == 42.0f)
	{
		qc::VR_Impulse_WeaponButton (qk::cVR_OffHand);
	}
	if (E (G->self)->impulse == 43.0f)
	{
		qc::VR_Impulse_WeaponButton (qk::cVR_MainHand);
	}
	// if(self.impulse == 44 && VRGetWeapon(cVR_OffHand) == WID_GRAPPLE) { VR_Grapple_QuickRelease(cVR_OffHand); }
	t0 = E (G->self)->impulse == 44.0f;
	if (QI (t0))
	{
		t3 = E (G->self)->weapon2;
		t4 = QI (((E (G->self)->weapon * 0.0f) + t3) == 1.0f);
	}
	if (t0 && QF (t4))
	{
		qc::VR_Grapple_QuickRelease (game::self (), qk::cVR_OffHand);
	}
	// if(self.impulse == 45 && VRGetWeapon(cVR_MainHand) == WID_GRAPPLE) { VR_Grapple_QuickRelease(cVR_MainHand); }
	t0 = E (G->self)->impulse == 45.0f;
	if (QI (t0))
	{
		t4 = QI (E (G->self)->weapon);
		t6 = (QF (t4) + (E (G->self)->weapon2 * 0.0f)) == 1.0f;
	}
	if (t0 && t6)
	{
		qc::VR_Grapple_QuickRelease (game::self (), 1.0f);
	}
	t0 = E (G->self)->impulse >= 225.0f;
	if (QI (t0))
	{
		t6 = E (G->self)->impulse <= 226.0f;
	}
	if (t0 && t6)
	{
		F (OFS_RETURN) = qc::getWeaponCycleMode (game::self ());
		if (F (OFS_RETURN) == qk::QVR_WEAPONCYCLEMODE_ALLOWED)
		{
			qc::W_ChangeWeapon (game::self ());
		}
	}
	if (E (G->self)->impulse == 9.0f)
	{
		qc::CheatCommand (game::self ());
	}
	if (E (G->self)->impulse == 11.0f)
	{
		qc::ServerflagsCommand ();
	}
	if (E (G->self)->impulse == 14.0f)
	{
		qc::CheatSpawnAllWeaponDrops ();
	}
	if (E (G->self)->impulse == 17.0f)
	{
		qc::CheatSpawnWeaponDrop (WID_GRAPPLE);
	}
	t0 = E (G->self)->impulse == 10.0f;
	if (!QI (t0))
	{
		t6 = E (G->self)->impulse == 12.0f;
	}
	if (t0 || t6)
	{
		if (E (G->self)->impulse == 12.0f)
		{
			ternary_77523 = qk::cVR_OffHand;
		}
		else
		{
			ternary_77523 = qk::cVR_MainHand;
		}
		cycleHand = ternary_77523;
		t0 = qc::VR_Impulse_HandReady (game::self (), cycleHand);
		t6 = t0 != 0.0f;
		if (QI (t6))
		{
			t6 = !qc::VR_Grapple_ButtonsBusy (cycleHand);
		}
		t0 = t0 && t6;
		if (QI (t0))
		{
			t6 = !qc::VR_Reload_MagIn (G->self, cycleHand);
		}
		if (t0 && t6)
		{
			qc::VR_Impulse_CycleHand (game::self (), cycleHand, 0.0f);
		}
	}
	t0 = E (G->self)->impulse == 15.0f;
	if (!QI (t0))
	{
		t6 = E (G->self)->impulse == 16.0f;
	}
	if (t0 || t6)
	{
		if (E (G->self)->impulse == 16.0f)
		{
			ternary_77525 = qk::cVR_OffHand;
		}
		else
		{
			ternary_77525 = qk::cVR_MainHand;
		}
		backHand = ternary_77525;
		t0 = qc::VR_Impulse_HandReady (game::self (), backHand) != 0.0f;
		if (QI (t0))
		{
			qc::VR_Impulse_CycleHand (game::self (), backHand, 1.0f);
		}
	}
	if (E (G->self)->impulse == 200.0f)
	{
		qc::WetsuitCheat (game::self ());
	}
	if (E (G->self)->impulse == 201.0f)
	{
		qc::EmpathyShieldsCheat (game::self ());
	}
	if (E (G->self)->impulse == 205.0f)
	{
		qc::Genocide ();
	}
	if (E (G->self)->impulse == 206.0f)
	{
		qc::ToggleDump ();
	}
	if (E (G->self)->impulse == 202.0f)
	{
		qc::DumpEntities ();
	}
	if (E (G->self)->impulse == 203.0f)
	{
		qc::DumpLiveEntities ();
	}
	if (E (G->self)->impulse == 254.0f)
	{
		qc::InvisibilityCheat (game::self ());
	}
	if (E (G->self)->impulse == 255.0f)
	{
		qc::QuadCheat (game::self ());
	}
	if (E (G->self)->impulse == 190.0f)
	{
		qc::VR_Cheat_TogglePowerup (game::self (), fld::super_damage_finished, fld::super_time, qk::IID_QUAD, qstr::quad_damage);
	}
	if (E (G->self)->impulse == 191.0f)
	{
		qc::VR_Cheat_TogglePowerup (game::self (),
		                            fld::invincible_finished,
		                            fld::invincible_time,
		                            qk::IID_INVULNERABILITY,
		                            qstr::pentagram_of_protection);
	}
	if (E (G->self)->impulse == 192.0f)
	{
		qc::VR_Cheat_TogglePowerup (game::self (),
		                            fld::invisible_finished,
		                            fld::invisible_time,
		                            qk::IID_INVISIBILITY,
		                            qstr::ring_of_shadows);
	}
	if (E (G->self)->impulse == 193.0f)
	{
		qc::VR_Cheat_TogglePowerup (game::self (), fld::radsuit_finished, fld::rad_time, qk::IID_SUIT, qstr::biosuit);
	}
	if (E (G->self)->impulse == 194.0f)
	{
		qc::VR_Cheat_HealthArmor (game::self ());
	}
	if (E (G->self)->impulse == 195.0f)
	{
		qc::VR_Cheat_Die (0.0f);
	}
	if (E (G->self)->impulse == 196.0f)
	{
		qc::VR_Cheat_Die (1.0f);
	}
	if (E (G->self)->impulse == 197.0f)
	{
		qc::VR_Cheat_Die (2.0f);
	}
	// QVR: every grappling hook's state, its gun's place and its rope (vr_grapple.qc)
	if (E (G->self)->impulse == 239.0f)
	{
		qc::VR_Grapple_Report ();
	}
	// QVR: the chainsaws in your hands: fuel, engine, cord (vr_chainsaw.qc)
	if (E (G->self)->impulse == 228.0f)
	{
		qc::VR_Chainsaw_Impulse (game::self (), 0.0f);
	}
	// QVR: each crowbar lying about and in your hands (vr_crowbar.qc)
	if (E (G->self)->impulse == 218.0f)
	{
		qc::VR_Crowbar_Report (game::self ());
	}
	// QVR: the enemy guns in your hands and their ammo (vr_enemyguns.qc)
	if (E (G->self)->impulse == 213.0f)
	{
		qc::VR_EnemyGuns_Impulse (game::self (), 0.0f);
	}
	// QVR test: each thrown axe, stuck or not (vr_axestick.qc)
	if (E (G->self)->impulse == 208.0f)
	{
#ifdef QVR_TESTS
		qc::VR_AxeStick_TestReport ();
#endif
	}
	if (E (G->self)->impulse == 253.0f)
	{
		testHand = 0.0f;
		for (;;)
		{
			frame.loop ();
			if (!(testHand < 2.0f))
				break;
			testIndex = 0.0f;
			for (;;)
			{
				frame.loop ();
				if (!(testIndex < 4.0f))
					break;
				testType = bi::weaponhotspotinfo (G->self, testHand, testIndex, 0.0f);
				if (testType != 0.0f)
				{
					bi::dprint (qstr::hotspot_hand);
					bi::dprint (bi::ftos (testHand));
					bi::dprint (qstr::space_hash);
					bi::dprint (bi::ftos (testIndex));
					bi::dprint (qstr::type);
					bi::dprint (bi::ftos (testType));
					bi::dprint (qstr::at);
					bi::dprint (bi::vtos (bi::weaponhotspot (G->self, testHand, testIndex)));
					bi::dprint (qstr::bias);
					bi::dprint (bi::ftos (bi::weaponhotspotinfo (G->self, testHand, testIndex, 1.0f)));
					bi::dprint (qstr::share);
					bi::dprint (bi::ftos (bi::weaponhotspotinfo (G->self, testHand, testIndex, 2.0f)));
					bi::dprint (qstr::nl);
				}
				testIndex = testIndex + 1.0f;
			}
			testHand = testHand + 1.0f;
		}
	}
	if (G->dump_coord == 1.0f)
	{
		qc::DumpCoordinates ();
	}
	game::self ().set (&qfields::impulse, 0.0f);
}

// weapons.qc:5248
void PlayerLightningGunEffect (Ent self, glm::vec3 xOrigin, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::PlayerLightningGunEffect);
	int ternary;
	bi::makeforward (qc::VRGetWeaponFireRot (self, xHand));
	// traceline(VR_ShotBackPoint(xHand, xOrigin, v_forward), xOrigin + v_forward*600, TRUE | MOVE_PORTALS, self); // as W_FireLightning
	QSETV (OFS_RETURN, qc::VR_ShotBackPoint (self, xHand, xOrigin, G->v_forward));
	bi::traceline (QV (OFS_RETURN), xOrigin + (G->v_forward * 600.0f), 4097.0f, self);
	glm::vec3 beamEnd = G->trace_endpos;
	if (bi::portal_crossings () > 0.0f)
	{
		glm::vec3 farFrom = bi::portal_exit (bi::portal_crossings () - 1.0f);
		beamEnd = bi::portal_entry (0.0f);
		qc::WriteByte (to::everyoneLossy (), qk::SVC_TEMPENTITY);
		qc::WriteByte (to::everyoneLossy (), TE_LIGHTNING2);
		qc::WriteEntity (to::everyoneLossy (), G->world);
		// WriteByte(MSG_BROADCAST, xHand); /* disambiguator ./
		qc::WriteByte (to::everyoneLossy (), xHand);
		qc::WriteVec3 (to::everyoneLossy (), farFrom);
		qc::WriteVec3 (to::everyoneLossy (), G->trace_endpos);
	}
	qc::WriteByte (to::everyoneLossy (), qk::SVC_TEMPENTITY);
	qc::WriteByte (to::everyoneLossy (), TE_LIGHTNING2);
	if (G->vr_fire_prop != G->world && (float)((int)self->flags & (int)qk::FL_CLIENT))
	{
		ternary = G->vr_fire_prop.ofs ();
	}
	else
	{
		ternary = self.ofs ();
	}
	qc::WriteEntity (to::everyoneLossy (), Ent (ternary));
	// WriteByte(MSG_BROADCAST, xHand); /* disambiguator ./
	qc::WriteByte (to::everyoneLossy (), xHand);
	qc::WriteVec3 (to::everyoneLossy (), xOrigin);
	qc::WriteVec3 (to::everyoneLossy (), beamEnd);
}

// weapons.qc:5283
void FrameDrawLightningTrail (Ent self, float xHand, float xButton)
{
	QCPP_VM ();
	const FnFrame frame (fnum::FrameDrawLightningTrail);
	float t4 = F (77514); // (read before written on a path: the VM's slot)
	if (xButton != 0.0f)
	{
		t4 = ((self->weapon * (xHand != qk::cVR_OffHand)) + (self->weapon2 * (xHand == qk::cVR_OffHand))) == WID_LIGHTNING;
	}
	if (((xButton && t4 &&
	      !(float)((int)((self->weaponflags * (xHand != qk::cVR_OffHand)) + (self->weaponflags2 * (xHand == qk::cVR_OffHand))) &
	               (int)qk::QVR_WPNFLAG_USE_SECONDARY_AMMO) &&
	      (qc::getCurrentAmmoOrClip (self, xHand) > 0.0f)) &&
	     !qc::DW_LanceInHand (self, xHand)) &&
	    !qc::AD_PlasmaGun (self,
	                       xHand,
	                       (self->weaponflags * (xHand != qk::cVR_OffHand)) +
	                           (self->weaponflags2 * (xHand == qk::cVR_OffHand))))
	{
		qc::PlayerLightningGunEffect (self,
		                              (self->muzzlepos * float (xHand != qk::cVR_OffHand)) +
		                                  (self->offmuzzlepos * float (xHand == qk::cVR_OffHand)),
		                              xHand);
		G->vr_lg_trail_draws = G->vr_lg_trail_draws + 1.0f;
	}
}

// weapons.qc:5302
void W_TriggerFrame (float xHand, float xPressed)
{
	QCPP_VM ();
	const FnFrame frame (fnum::W_TriggerFrame);
	float ternary;
	if (qc::DW_LanceCharged (game::self (), xHand) != 0.0f)
	{
		if (G->dw_lc_test != 0.0f)
		{
			ternary = G->dw_lc_test_press;
		}
		else
		{
			ternary = xPressed;
		}
		if (!QI (qc::DW_LanceChargeFrame (game::self (), xHand, ternary)))
		{
			return;
		}
		xPressed = 1.0f;
	}
	if (xPressed != 0.0f)
	{
		if (xHand == qk::cVR_OffHand)
		{
			qc::W_OffHandAttack ();
			return;
		}
		qc::W_Attack ();
	}
}

// weapons.qc:5330
void W_WeaponFrameImpl (float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::W_WeaponFrameImpl);
	if (qc::VR_PropFire_Frame (xHand) != 0.0f)
	{
		return;
	}
	if (((((E (G->self)->weapon * (xHand != qk::cVR_OffHand)) + (E (G->self)->weapon2 * (xHand == qk::cVR_OffHand))) != 0.0f) *
	     (!(!(float)((int)((E (G->self)->weaponflags * (xHand != qk::cVR_OffHand)) +
	                       (E (G->self)->weaponflags2 * (xHand == qk::cVR_OffHand))) &
	                 2)))) != 0.0f)
	{
		return;
	}
	if (qc::VRWeaponLeavingHand (game::self (), G->self, xHand) != 0.0f)
	{
		return;
	}
	qc::W_HandFireFrame (xHand, 0.0f);
}

// weapons.qc:5357
void W_HandFireFrame (float xHand, float xProp)
{
	QCPP_VM ();
	const FnFrame frame (fnum::W_HandFireFrame);
	qc::FrameDrawLightningTrail (game::self (),
	                             xHand,
	                             (E (G->self)->button0 * (xHand != qk::cVR_OffHand)) +
	                                 (E (G->self)->button3 * (xHand == qk::cVR_OffHand)));
	float t10 = (E (G->self)->button0 * (xHand != qk::cVR_OffHand)) + (E (G->self)->button3 * (xHand == qk::cVR_OffHand));
	float t8 = (t10 != 0.0f) && (xProp || !qc::VR_Forcegrab_IsHandBusy (G->self, xHand));
	qc::AD_WidowmakerSpinHook (game::self (), xHand, float (t10 && t8));
	if (!G->deathmatch && G->time < E (G->self)->vr_readytime)
	{
		return;
	}
	if (G->time < ((E (G->self)->attack_finished * (xHand != qk::cVR_OffHand)) +
	               (E (G->self)->offhand_attack_finished * (xHand == qk::cVR_OffHand))))
	{
		return;
	}
	if (((E (G->self)->mainHandLavaGunFired * (xHand != qk::cVR_OffHand)) +
	     (E (G->self)->offHandLavaGunFired * (xHand == qk::cVR_OffHand))) != 0.0f)
	{
		if (!((E (G->self)->button0 * (xHand != qk::cVR_OffHand)) + (E (G->self)->button3 * (xHand == qk::cVR_OffHand))) &&
		    (((E (G->self)->weapon * (xHand != qk::cVR_OffHand)) + (E (G->self)->weapon2 * (xHand == qk::cVR_OffHand))) ==
		         WID_NAILGUN ||
		     ((E (G->self)->weapon * (xHand != qk::cVR_OffHand)) + (E (G->self)->weapon2 * (xHand == qk::cVR_OffHand))) ==
		         WID_SUPER_NAILGUN))
		{
			qc::sound (G->self,
			           (qk::CHAN_HAND * (xHand != qk::cVR_OffHand)) + (qk::CHAN_HAND2 * (xHand == qk::cVR_OffHand)),
			           qstr::lavagun_snail_wav,
			           1.0f,
			           qk::ATTN_NORM);
			bi::particle2 ((E (G->self)->muzzlepos * float (xHand != qk::cVR_OffHand)) +
			                   (E (G->self)->offmuzzlepos * float (xHand == qk::cVR_OffHand)),
			               glm::vec3 (0.0f, 0.0f, 0.0f),
			               qk::QVR_PARTICLE_PRESET_SMOKE,
			               6.0f);
			qc::VRSetLavaGunFired (game::self (), xHand, 0.0f);
		}
	}
	float pressed = (E (G->self)->button0 * (xHand != qk::cVR_OffHand)) +
	                (E (G->self)->button3 * (xHand == qk::cVR_OffHand));
	if (xProp != 0.0f)
	{
		qc::W_TriggerFrame (xHand, pressed);
		return;
	}
	float t36 = qc::VR_Forcegrab_IsHandBusy (G->self, xHand);
	if (!(t36 != 0.0f))
	{
		F (OFS_RETURN) = qc::VR_FlatReload_Busy (G->self, xHand);
	}
	if ((t36 || F (OFS_RETURN)) || qc::VR_FlatDual_TripWithGun (G->self, xHand))
	{
		// (dualreload: a gun on its way to or from a holster doesn't fire; the press ends the dual reload)
		pressed = 0.0f;
	}
	if (pressed != 0.0f)
	{
		F (OFS_RETURN) = qc::VR_FlatThrow_WindsUpWeapon (G->self, xHand);
	}
	if (pressed && F (OFS_RETURN))
	{
		pressed = 0.0f;
		// (printed with the throw: the tests)
		G->vr_flatthrow_refused = G->vr_flatthrow_refused + 1.0f;
	}
	qc::W_TriggerFrame (xHand, pressed);
}

// the frames: each shows its model frame for 0.1 s, sets the next one and does its action (game_ent.h's Frame)
// clang-format off
static constexpr game::Frame frames_weapons[] = {
	// weapons.qc:2652
	{fnum::s_explode1, 0, fnum::s_explode2},
	{fnum::s_explode2, 1, fnum::s_explode3},
	{fnum::s_explode3, 2, fnum::s_explode4},
	{fnum::s_explode4, 3, fnum::s_explode5},
	{fnum::s_explode5, 4, fnum::s_explode6},
	{fnum::s_explode6, 5, fnum::SUB_Remove},
};
// clang-format on
extern const game::FrameTable weapons_frames {frames_weapons, (int)Q_COUNTOF (frames_weapons)};

} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void FireBulletsImpl ()
{
	float* const qg = qcvm->globals;
	qc::FireBulletsImpl (F (OFS_PARM0), QV (OFS_PARM1), QV (OFS_PARM2), QV (OFS_PARM3), F (OFS_PARM4), F (OFS_PARM5));
	QCPP_DONEG ();
}
void FireBullets ()
{
	float* const qg = qcvm->globals;
	qc::FireBullets (F (OFS_PARM0), F (OFS_PARM1), QV (OFS_PARM2), QV (OFS_PARM3));
	QCPP_DONEG ();
}
} // namespace qct
