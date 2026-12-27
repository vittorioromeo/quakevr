// weapons.cpp -- the game code of QuakeC's weapons.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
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

namespace
{
namespace g
{
} // namespace g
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
namespace qb
{
} // namespace qb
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
	float t0;
	// return 2 * (random() - 0.5);
	t0 = qbi::random () - 0.5f;
	return 2.0f * t0;
}

// weapons.qc:9
void VRGunHaptic (Ent self, float xHand, float xduration, float frequency, float amplitude)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VRGunHaptic);
	// if(!self.ishuman)
	if (!QI (self->ishuman))
	{
		// return;
		return;
	}
	// haptic(xHand, 0.0, xduration, frequency, amplitude);
	bi::haptic (xHand, 0.0f, xduration, frequency, amplitude);
	// }
}

// weapons.qc:19
void BroadcastGunshotEffect (glm::vec3 org)
{
	QCPP_VM ();
	const FnFrame frame (fnum::BroadcastGunshotEffect);
	// WriteByte(MSG_BROADCAST, SVC_TEMPENTITY);
	qc::WriteByte (to::everyoneLossy (), G->SVC_TEMPENTITY_);
	// WriteByte(MSG_BROADCAST, TE_GUNSHOT);
	qc::WriteByte (to::everyoneLossy (), G->VR_ATT_DAGGER_);
	// WriteVec3(MSG_BROADCAST, org);
	qc::WriteVec3 (to::everyoneLossy (), org);
	// }
}

// weapons.qc:41
glm::vec3 vrProjectileVelocity (Ent self, float xHand, float xKind)
{
	QCPP_VM ();
	const FnFrame frame (fnum::vrProjectileVelocity);
	float along, across, hand, t3, t4;
	glm::vec3 aim, vAlong, out, v0, v1, v3;
	// if(!VRHandsTracked(self))
	if (!(float)((int)self->vrbits0 & (int)G->QVR_VRBITS0_HANDSTRACKED_))
	{
		// return VEC_ORIGIN;
		return G->VEC_ORIGIN_;
	}
	// float along = cvar_hget(cvarh_vr_proj_inherit_fast_along);
	along = qbi::cvar_hget (G->cvarh_vr_proj_inherit_fast_along);
	// float across = cvar_hget(cvarh_vr_proj_inherit_fast_across);
	across = qbi::cvar_hget (G->cvarh_vr_proj_inherit_fast_across);
	// float hand = cvar_hget(cvarh_vr_proj_inherit_fast_hand);
	hand = qbi::cvar_hget (G->cvarh_vr_proj_inherit_fast_hand);
	// if(xKind == VR_PROJK_ROCKET)
	if (xKind == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		// along = cvar_hget(cvarh_vr_proj_inherit_rocket_along);
		along = qbi::cvar_hget (G->cvarh_vr_proj_inherit_rocket_along);
		// across = cvar_hget(cvarh_vr_proj_inherit_rocket_across);
		across = qbi::cvar_hget (G->cvarh_vr_proj_inherit_rocket_across);
		// hand = cvar_hget(cvarh_vr_proj_inherit_rocket_hand);
		hand = qbi::cvar_hget (G->cvarh_vr_proj_inherit_rocket_hand);
		// else if(xKind == VR_PROJK_LOBBED)
	}
	else if (xKind == G->TRUE_)
	{
		// along = cvar_hget(cvarh_vr_proj_inherit_lobbed_along);
		along = qbi::cvar_hget (G->cvarh_vr_proj_inherit_lobbed_along);
		// across = cvar_hget(cvarh_vr_proj_inherit_lobbed_across);
		across = qbi::cvar_hget (G->cvarh_vr_proj_inherit_lobbed_across);
		// hand = cvar_hget(cvarh_vr_proj_inherit_lobbed_hand);
		hand = qbi::cvar_hget (G->cvarh_vr_proj_inherit_lobbed_hand);
		// else if(xKind == VR_PROJK_SPRAY)
	}
	else if (xKind == G->VR_ATT_DAGGER_)
	{
		// along = cvar_hget(cvarh_vr_proj_inherit_spray_along);
		along = qbi::cvar_hget (G->cvarh_vr_proj_inherit_spray_along);
		// across = cvar_hget(cvarh_vr_proj_inherit_spray_across);
		across = qbi::cvar_hget (G->cvarh_vr_proj_inherit_spray_across);
		// hand = cvar_hget(cvarh_vr_proj_inherit_spray_hand);
		hand = qbi::cvar_hget (G->cvarh_vr_proj_inherit_spray_hand);
	}
	// vector aim = VRGetWeaponFireRotFwd(xHand);
	aim = qc::VRGetWeaponFireRotFwd (self, xHand);
	// vector vAlong = aim * (self.velocity * aim);
	vAlong = aim * qdot (self->velocity, aim);
	// vector out = vAlong * max(0, along) + (self.velocity - vAlong) * max(0, across);
	v0 = vAlong * qbi::max_ (0.0f, along);
	v1 = self->velocity - vAlong;
	v1 = v1 * qbi::max_ (0.0f, across);
	out = v0 + v1;
	// if(VR_HandMotionTracked(self, xHand))
	t3 = qc::VR_HandMotionTracked (self, xHand) != 0.0f;
	if (QI (t3))
	{
		// out += VRGetHandVel(xHand) * (VRMetersToUnits() * max(0, hand));
		v3 = (self->handvel * float (xHand != G->cVR_OffHand)) + (self->offhandvel * float (xHand == G->cVR_OffHand));
		t4 = qc::VRMetersToUnits ();
		t4 = t4 * qbi::max_ (0.0f, hand);
		out = out + (v3 * t4);
	}
	// return out;
	return out;
}

// weapons.qc:82
void updateAmmoCounter (Ent self, float xHand, float xAid)
{
	QCPP_VM ();
	const FnFrame frame (fnum::updateAmmoCounter);
	float ternary;
	bool t0;
	// if(VR_PropFire_HudCounter(xHand)) // the hand empty on a weapon prop it drives (a gun stuck by its bayonet): the prop's
	t0 = qc::VR_PropFire_HudCounter (self, xHand) != 0.0f;
	if (t0)
	{
		// return;
		return;
	}
	// if(VR_EnemyGun_Counter(xHand)) // a grunt's shotgun, an enforcer's rifle: its clip (vr_enemyguns.qc)
	t0 = qc::VR_EnemyGun_Counter (self, xHand) != 0.0f;
	if (t0)
	{
		// return;
		return;
	}
	// if(VR_FlareGun_Counter(xHand)) // the flare gun: its flares left (vr_flaregun.qc)
	t0 = qc::VR_FlareGun_Counter (self, xHand) != 0.0f;
	if (t0)
	{
		// return;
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
	// if(xAid == AID_NONE)
	if (xAid == G->cVR_OffHand)
	{
		// VRSetAmmoCounter(xHand, 0);
		qc::VRSetAmmoCounter (self, xHand, 0.0f);
		// VRSetWeaponClipSize(xHand, 0);
		qc::VRSetWeaponClipSize (self, xHand, 0.0f);
		// }
		return;
	}
	// VRSetAmmoCounter(xHand, VR_AmmoUtil_GetAmmoCountByAmmoId(self, xAid));
	qc::VRSetAmmoCounter (self, xHand, qc::VR_AmmoUtil_GetAmmoCountByAmmoId (self, xAid));
	// VRSetWeaponClipSize(xHand, DW_LanceFedFromPouch(VRGetEntWeaponInst(self, xHand)) ? 0 : VR_ClipSizeIn(self, xHand));
	t0 = qc::DW_LanceFedFromPouch (Ent (QI (qc::VRGetEntWeaponInst (self, xHand).bits ()))) != 0.0f;
	if (t0)
	{
		ternary = 0.0f;
	}
	else
	{
		ternary = qc::VR_ClipSizeIn (self, xHand);
	}
	qc::VRSetWeaponClipSize (self, xHand, ternary);
	// }
}

// weapons.qc:131
float getCurrentAmmoCount (Ent self, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::getCurrentAmmoCount);
	float ammoId, ternary, t8;
	// float ammoId = WeaponIdToAmmoId(VRGetWeapon(xHand), VRGetWeaponFlags(xHand));
	t8 = (self->weapon * (xHand != G->cVR_OffHand)) + (self->weapon2 * (xHand == G->cVR_OffHand));
	ammoId = qc::WeaponIdToAmmoId (t8,
	                               (self->weaponflags * (xHand != G->cVR_OffHand)) +
	                                   (self->weaponflags2 * (xHand == G->cVR_OffHand)));
	// return ammoId == AID_NONE ? 0 : VR_AmmoUtil_GetAmmoCountByAmmoId(self, ammoId);
	if (ammoId == G->cVR_OffHand)
	{
		ternary = 0.0f;
		return ternary;
	}
	ternary = qc::VR_AmmoUtil_GetAmmoCountByAmmoId (self, ammoId);
	return ternary;
}

// weapons.qc:137
float getCurrentAmmoOrClip (Ent self, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::getCurrentAmmoOrClip);
	bool t0;
	// if(VRIsWeaponReloadingEnabledFor(self, xHand))
	t0 = qc::VRIsWeaponReloadingEnabledFor (self, self, xHand) != 0.0f;
	if (t0)
	{
		// return VRGetWeaponClip(xHand);
		return qc::VRGetWeaponClip (self, xHand);
	}
	// return getCurrentAmmoCount(xHand);
	return qc::getCurrentAmmoCount (self, xHand);
}

// weapons.qc:149
void updateAmmoCounters (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::updateAmmoCounters);
	// updateAmmoCounter(cVR_OffHand, VRGetCurrentAmmo(cVR_OffHand));
	// (tutfix3: the ammo as the calls return it; the conversion read a stale OFS_RETURN)
	qc::updateAmmoCounter (self, G->cVR_OffHand, qc::VRGetCurrentAmmo (self, G->cVR_OffHand));
	// updateAmmoCounter(cVR_MainHand, VRGetCurrentAmmo(cVR_MainHand));
	qc::updateAmmoCounter (self, G->TRUE_, qc::VRGetCurrentAmmo (self, G->TRUE_));
	// }
}

// weapons.qc:155
void addAmmoAndUpdateCounter (Ent self, float, float xAid, float xValue)
{
	QCPP_VM ();
	const FnFrame frame (fnum::addAmmoAndUpdateCounter);
	// VR_AmmoUtil_AddAmmoCountByAmmoId(self, xAid, xValue);
	qc::VR_AmmoUtil_AddAmmoCountByAmmoId (self, xAid, xValue);
	// updateAmmoCounters();
	qc::updateAmmoCounters (self);
	// }
}

// weapons.qc:162
void delAmmoAndUpdateCounter (Ent self, float, float xAid, float xValue)
{
	QCPP_VM ();
	const FnFrame frame (fnum::delAmmoAndUpdateCounter);
	// VR_AmmoUtil_DelAmmoCountByAmmoId(self, xAid, xValue);
	qc::VR_AmmoUtil_DelAmmoCountByAmmoId (self, xAid, xValue);
	// updateAmmoCounters();
	qc::updateAmmoCounters (self);
	// }
}

// weapons.qc:174
float delAmmoOrClipAndUpdateCounter (Ent self, float xHand, float xAid, float xValue)
{
	QCPP_VM ();
	const FnFrame frame (fnum::delAmmoOrClipAndUpdateCounter);
	float clipped, have, ternary, t0, t6;
	int ternary_77505;
	// float clipped = VRIsWeaponReloadingEnabledFor(self, xHand);
	clipped = qc::VRIsWeaponReloadingEnabledFor (self, self, xHand);
	// float have = clipped ? VRGetWeaponClip(xHand) : VR_AmmoUtil_GetAmmoCountByAmmoId(self, xAid);
	if (clipped != 0.0f)
	{
		t0 = qc::VRGetWeaponClip (self, xHand);
		ternary = t0;
	}
	else
	{
		ternary = qc::VR_AmmoUtil_GetAmmoCountByAmmoId (self, xAid);
	}
	have = ternary;
	// if(have < xValue)
	if (have < xValue)
	{
		// vr_clip_short++;
		G->vr_clip_short = G->vr_clip_short + 1.0f;
		// dprint(sprintf("ERROR: shot refused: hand %g, weapon %g, %s %g, it costs %g\n", xHand, VRGetWeapon(xHand),
		t6 = (self->weapon * (xHand != G->cVR_OffHand)) + (self->weapon2 * (xHand == G->cVR_OffHand));
		// clipped ? "clip" : "reserve", have, xValue));
		if (clipped != 0.0f)
		{
			ternary_77505 = qstr::clip.id ();
		}
		else
		{
			ternary_77505 = qstr::reserve.id ();
		}
		bi::dprint (bi::sprintf (qstr::error_shot_refused_hand_g_weapon, xHand, t6, ternary_77505, have, xValue));
		// xValue = max(0, have);
		xValue = qbi::max_ (0.0f, have);
		// if(xValue <= 0)
		if (xValue <= 0.0f)
		{
			// return FALSE;
			return 0.0f;
		}
		// if(clipped) { VRSetWeaponClip(xHand, 0); }
		if (clipped != 0.0f)
		{
			qc::VRSetWeaponClip (self, xHand, 0.0f);
			// return FALSE;
			return 0.0f;
		}
		// else        { delAmmoAndUpdateCounter(xHand, xAid, xValue); }
		qc::delAmmoAndUpdateCounter (self, xHand, xAid, xValue);
		// return FALSE;
		return 0.0f;
	}
	// if(clipped)
	if (clipped != 0.0f)
	{
		// VRSetWeaponClip(xHand, have - xValue);
		qc::VRSetWeaponClip (self, xHand, have - xValue);
		// return TRUE;
		return G->TRUE_;
	}
	// delAmmoAndUpdateCounter(xHand, xAid, xValue);
	qc::delAmmoAndUpdateCounter (self, xHand, xAid, xValue);
	// return TRUE;
	return G->TRUE_;
}

// weapons.qc:208
float VR_WpnDmg (Ent xOwner, float xCvarh, float xStock)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_WpnDmg);
	float t0;
	// if((xOwner.flags & FL_CLIENT) || xOwner.vr_ag)
	t0 = (float)((int)E (xOwner)->flags & (int)G->FL_CLIENT_);
	if (t0 || E (xOwner)->vr_ag)
	{
		// return cvar_hget(xCvarh);
		return qbi::cvar_hget (xCvarh);
	}
	// return xStock;
	return xStock;
}

// weapons.qc:220
float VR_WpnDmgScale (Ent xOwner, float xCvarh, float xStock)
{
	const FnFrame frame (fnum::VR_WpnDmgScale);
	float t0;
	// return VR_WpnDmg(xOwner, xCvarh, xStock) / xStock;
	t0 = qc::VR_WpnDmg (xOwner, xCvarh, xStock) / xStock;
	return t0;
}

// weapons.qc:226
float VRMeleeDmgQuadMult (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VRMeleeDmgQuadMult);
	// if(self.super_damage_finished > time)
	if (self->super_damage_finished > G->time)
	{
		// return cvar_hget(cvarh_vr_quad_melee_damage);
		return qbi::cvar_hget (G->cvarh_vr_quad_melee_damage);
	}
	// return 1;
	return 1.0f;
}

// weapons.qc:245
float VR_AG_WeaponBlowDmg (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_WeaponBlowDmg);
	float w, ternary, ternary_77501, ternary_77502, ternary_77503, ternary_77504, ternary_77505, t0;
	// float w = self.weapon;
	w = self->weapon;
	// return (w == WID_SWORD ? VR_SwordKind_DamageMult(self.weaponflags) : 1) * cvar_hget(w == WID_FIST ? cvarh_vr_agrunt_melee_dmg_fist :
	if (w == 13.0f)
	{
		t0 = qc::VR_SwordKind_DamageMult (self->weaponflags);
		ternary = t0;
	}
	else
	{
		ternary = 1.0f;
	}
	if (w == 0.0f)
	{
		ternary_77501 = G->cvarh_vr_agrunt_melee_dmg_fist;
		// (w == WID_AXE || w == WID_CROWBAR || w == WID_SUPERAXE) ? cvarh_vr_agrunt_melee_dmg_axe :
	}
	else
	{
		t0 = (w == 2.0f) || (w == 17.0f);
		if (t0 || (w == 18.0f))
		{
			ternary_77502 = G->cvarh_vr_agrunt_melee_dmg_axe;
			// w == WID_SWORD ? cvarh_vr_agrunt_melee_dmg_sword :
		}
		else
		{
			if (w == 13.0f)
			{
				ternary_77503 = G->cvarh_vr_agrunt_melee_dmg_sword;
				// w == WID_MJOLNIR ? cvarh_vr_agrunt_melee_dmg_hammer :
			}
			else
			{
				if (w == 3.0f)
				{
					ternary_77504 = G->cvarh_vr_agrunt_melee_dmg_hammer;
					// w == WID_CHAINSAW ? cvarh_vr_agrunt_melee_dmg_chainsaw : cvarh_vr_agrunt_melee_dmg_gunbutt);
				}
				else
				{
					if (w == 14.0f)
					{
						ternary_77505 = G->cvarh_vr_agrunt_melee_dmg_chainsaw;
					}
					else
					{
						ternary_77505 = G->cvarh_vr_agrunt_melee_dmg_gunbutt;
					}
					ternary_77504 = ternary_77505;
				}
				ternary_77503 = ternary_77504;
			}
			ternary_77502 = ternary_77503;
		}
		ternary_77501 = ternary_77502;
	}
	t0 = ternary * qbi::cvar_hget (ternary_77501);
	return t0;
}

// weapons.qc:255
float VRMeleeDmg (Ent self, float xHand, float xBase)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VRMeleeDmg);
	float t4 = F (80818); // (read before written on a path: the VM's slot)
	float ternary, twoFist, ternary_77503, t3;
	// xBase = xBase + VR_HotBlade_Extra(self, xHand);
	xBase = xBase + qc::VR_HotBlade_Extra (self, xHand);
	// if(!VRHandsTracked(self) || !self.ishuman)
	t3 = !(!(!(float)((int)self->vrbits0 & (int)G->QVR_VRBITS0_HANDSTRACKED_)));
	if (!QI (t3))
	{
		t4 = !self->ishuman;
	}
	if (t3 || t4)
	{
		// return (self.vr_ag ? VR_AG_WeaponBlowDmg() : 20) + VR_HotBlade_Extra(self, xHand);
		if (self->vr_ag != 0.0f)
		{
			t3 = qc::VR_AG_WeaponBlowDmg (self);
			ternary = t3;
		}
		else
		{
			ternary = 20.0f;
		}
		t3 = ternary + qc::VR_HotBlade_Extra (self, xHand);
		return t3;
	}
	// vr_mdmg_core = VR_Blow(xHand).mh_core;
	G->vr_mdmg_core = E (qc::VR_Blow (self, xHand))->mh_core;
	// vr_mdmg_hand = xHand;
	G->vr_mdmg_hand = xHand;
	// float twoFist = VR_HandTwoFisted(self, xHand) ? max(0, cvar_hget(cvarh_vr_flat_overhand_2h_damage)) : 1;
	t3 = qc::VR_HandTwoFisted (self, xHand) != 0.0f;
	if (QI (t3))
	{
		t3 = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_flat_overhand_2h_damage));
		ternary_77503 = t3;
	}
	else
	{
		ternary_77503 = 1.0f;
	}
	twoFist = ternary_77503;
	// return xBase * VR_Blow_Strength(xHand) * VR_Blow_Counter(xHand) * VR_Blow_Exhaust(xHand) *
	t3 = xBase * qc::VR_Blow_Strength (self, xHand);
	t3 = t3 * qc::VR_Blow_Counter (self, xHand);
	t3 = t3 * qc::VR_Blow_Exhaust (self, xHand);
	// VR_Weight_MeleeMult(self, xHand) * cvar_hget(cvarh_vr_melee_dmg_multiplier) * VRMeleeDmgQuadMult() * twoFist;
	t3 = t3 * qc::VR_Weight_MeleeMult (self, xHand);
	t3 = t3 * qbi::cvar_hget (G->cvarh_vr_melee_dmg_multiplier);
	t3 = t3 * qc::VRMeleeDmgQuadMult (self);
	return t3 * twoFist;
}

// weapons.qc:281
float VR_Corpse_BlowDamage (Ent self, float xHand, float xSpeed, float xThing)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Corpse_BlowDamage);
	float wid, base, need, s, t4;
	// float wid = VRGetEntWeapon(self, xHand);
	wid = (self->weapon * (xHand != G->cVR_OffHand)) + (self->weapon2 * (xHand == G->cVR_OffHand));
	// float base = cvar_hget(cvarh_vr_dmg_gun_bash); // (a gun, anything else held swung)
	base = qbi::cvar_hget (G->cvarh_vr_dmg_gun_bash);
	// if(xThing == VR_MTHING_FIST) { base = cvar_hget(cvarh_vr_dmg_fist); }
	if (xThing == G->cVR_OffHand)
	{
		base = qbi::cvar_hget (G->cvarh_vr_dmg_fist);
		// else if(xThing == VR_MTHING_SWORD)
	}
	else if (xThing == G->TRUE_ && wid != 0.0f) // (no weapon: a carried blade's, as a carried club's below: bayonet7b)
	{
		// base = 20 * cvar_hget(cvarh_vr_sword_damage_mult) * VR_SwordKind_DamageMult(VRGetEntWeaponFlags(self, xHand));
		t4 = 20.0f * qbi::cvar_hget (G->cvarh_vr_sword_damage_mult);
		base = t4 * qc::VR_SwordKind_DamageMult ((self->weaponflags * (xHand != G->cVR_OffHand)) +
		                                         (self->weaponflags2 * (xHand == G->cVR_OffHand)));
		// else if(xThing == VR_MTHING_CROWBAR) { base = cvar_hget(cvarh_vr_crowbar_damage); }
	}
	else if (xThing == G->AID_PLASMA_)
	{
		base = qbi::cvar_hget (G->cvarh_vr_crowbar_damage);
		// else if(xThing == VR_MTHING_CLUB) { base = cvar_hget(cvarh_vr_walltorch_damage); }
	}
	else if (xThing == G->AID_LAVA_NAILS_ || xThing == G->TRUE_)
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
	// base = base + VR_HotBlade_Extra(self, xHand);
	base = base + qc::VR_HotBlade_Extra (self, xHand);
	// float need = max(0.1, cvar_hget(cvarh_vr_melee_speed));
	need = qbi::max_ (0.100000001f, qbi::cvar_hget (G->cvarh_vr_melee_speed));
	// float s = VR_MELEE_WEAKEST + (1 - VR_MELEE_WEAKEST) * (xSpeed - need) / (need * (VR_MELEE_GOOD - 1));
	s = G->cVR_Forcegrab_AfterFoe + ((0.5f * (xSpeed - need)) / need);
	// s = min(VR_MELEE_STRONGEST, max(VR_MELEE_WEAKEST, s));
	s = qbi::min_ (G->VR_MELEE_STRONGEST_, qbi::max_ (G->cVR_Forcegrab_AfterFoe, s));
	// return base * s * VR_Weight_MeleeMult(self, xHand) * cvar_hget(cvarh_vr_melee_dmg_multiplier) * VRMeleeDmgQuadMult();
	t4 = base * s;
	t4 = t4 * qc::VR_Weight_MeleeMult (self, xHand);
	t4 = t4 * qbi::cvar_hget (G->cvarh_vr_melee_dmg_multiplier);
	t4 = t4 * qc::VRMeleeDmgQuadMult (self);
	return t4;
}

// weapons.qc:303
float VRMeleeRange (Ent self, float v)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VRMeleeRange);
	float mult, t3;
	// mult = 1.10;
	mult = 1.10000002f;
	// if(self.super_damage_finished > time)
	if (self->super_damage_finished > G->time)
	{
		// mult = mult * cvar_hget(cvarh_vr_quad_melee_range); // Quad's extra reach (vr_quad_melee_range)
		mult = mult * qbi::cvar_hget (G->cvarh_vr_quad_melee_range);
	}
	// if(!VRHandsTracked(self) || !self.ishuman)
	if (!(!(!(float)((int)self->vrbits0 & (int)G->QVR_VRBITS0_HANDSTRACKED_))) || !self->ishuman)
	{
		// mult = mult * 3.5;
		mult = mult * 3.5f;
	}
	// return v * cvar_hget(cvarh_vr_melee_range_multiplier) * mult;
	t3 = v * qbi::cvar_hget (G->cvarh_vr_melee_range_multiplier);
	return t3 * mult;
}

// weapons.qc:322
void VRMeleeHaptic (Ent self, float hand, float power)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VRMeleeHaptic);
	float amplitude, xduration;
	// if(!self.ishuman)
	if (!QI (self->ishuman))
	{
		// return;
		return;
	}
	// power = max(0.5, power);
	power = qbi::max_ (0.5f, power);
	// float amplitude = min(1.0, 0.35 + 0.25 * power);
	amplitude = qbi::min_ (1.0f, 0.349999994f + (0.25f * power));
	// float xduration = min(0.9, 0.25 + 0.15 * power);
	xduration = qbi::min_ (0.899999976f, 0.25f + (0.150000006f * power));
	// VRGunHaptic(hand, xduration, 75.0, amplitude);
	qc::VRGunHaptic (self, hand, xduration, 75.0f, amplitude);
	// }
}

// weapons.qc:336
void VRMeleeHapticByHand (Ent self, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VRMeleeHapticByHand);
	// VRMeleeHaptic(xHand, VR_Blow_Strength(xHand));
	qc::VRMeleeHaptic (self, xHand, qc::VR_Blow_Strength (self, xHand));
	// };
}

// weapons.qc:341
float PositionalDamageFactor (float positionalDamageType)
{
	QCPP_VM ();
	const FnFrame frame (fnum::PositionalDamageFactor);
	// if(positionalDamageType == 0) // standard
	if (positionalDamageType == 0.0f)
	{
		// return 1;
		return 1.0f;
	}
	// if(positionalDamageType == 1) // headshot
	if (positionalDamageType == 1.0f)
	{
		// return cvar_hget(cvarh_vr_headshot_mult);
		return qbi::cvar_hget (G->cvarh_vr_headshot_mult);
	}
	// if(positionalDamageType == 2) // extremities
	if (positionalDamageType == 2.0f)
	{
		// return cvar_hget(cvarh_vr_limbshot_mult);
		return qbi::cvar_hget (G->cvarh_vr_limbshot_mult);
	}
	// if(positionalDamageType == 3) // legs
	if (positionalDamageType == 3.0f)
	{
		// return cvar_hget(cvarh_vr_legshot_mult);
		return qbi::cvar_hget (G->cvarh_vr_legshot_mult);
	}
	// return 1;
	return 1.0f;
}

// weapons.qc:375
glm::vec3 VR_HeadSide (glm::vec3 xFacing)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_HeadSide);
	glm::vec3 s;
	// vector s = '0 0 0';
	s = glm::vec3 (0.0f, 0.0f, 0.0f);
	// s_x = -xFacing_y;
	s.x = 0.0f - xFacing.y;
	// s_y = xFacing_x;
	s.y = xFacing.x;
	// return s * xHeadLeft;
	return s * G->xHeadLeft;
}

// weapons.qc:382
float PositionalHead (Ent xTarget)
{
	QCPP_VM ();
	const FnFrame frame (fnum::PositionalHead);
	float t0;
	int c;
	// string c = xTarget.classname;
	c = E (xTarget)->classname.id ();
	// xHeadLeft = 0;
	G->xHeadLeft = 0.0f;
	// if(xTarget.vr_mg3_mon && MG3_PositionalHead(xTarget)) { return TRUE; } // (QVR: Dawn of the Machine's own models: vr_mg3_ogre.qc)
	t0 = E (xTarget)->vr_mg3_mon;
	if (t0 != 0.0f)
	{
		F (OFS_RETURN) = qc::MG3_PositionalHead (xTarget);
	}
	if (t0 && F (OFS_RETURN))
	{
		return G->TRUE_;
	}
	// if(xTarget.vr_ad_mon) { return VR_AD_PositionalHead(xTarget); } // AD support: AD's monsters' heads (vr_ad_monsters.qc)
	if (E (xTarget)->vr_ad_mon != 0.0f)
	{
		return qc::VR_AD_PositionalHead (xTarget);
	}
	// if(c == "monster_army")             { xHeadForward = 3;  xHeadUp = 23; xHeadRadius = 7.2; return TRUE; }
	if (QCPP_SEQ (c, qstr::monster_army))
	{
		G->xHeadForward = 3.0f;
		G->xHeadUp = 23.0f;
		G->xHeadRadius = 7.19999981f;
		return G->TRUE_;
	}
	// if(c == "monster_ogre" || c == "monster_ogre_marksman") { xHeadForward = 9; xHeadUp = 33; xHeadRadius = 10; return TRUE; }
	if (QCPP_SEQ (c, qstr::monster_ogre) || QCPP_SEQ (c, qstr::monster_ogre_marksman))
	{
		G->xHeadForward = 9.0f;
		G->xHeadUp = 33.0f;
		G->xHeadRadius = 10.0f;
		return G->TRUE_;
	}
	// if(c == "monster_enforcer")         { xHeadForward = 2;  xHeadUp = 27; xHeadRadius = 7.4; return TRUE; }
	if (QCPP_SEQ (c, qstr::monster_enforcer))
	{
		G->xHeadForward = 2.0f;
		G->xHeadUp = 27.0f;
		G->xHeadRadius = 7.4000001f;
		return G->TRUE_;
	}
	// if(c == "monster_gremlin")          { xHeadForward = 7;  xHeadUp = 12; xHeadRadius = 6.4; return TRUE; }
	if (QCPP_SEQ (c, qstr::monster_gremlin))
	{
		G->xHeadForward = 7.0f;
		G->xHeadUp = 12.0f;
		G->xHeadRadius = 6.4000001f;
		return G->TRUE_;
	}
	// if(c == "monster_hell_knight")      { xHeadForward = 6;  xHeadUp = 33; xHeadRadius = 7.2; return TRUE; }
	if (QCPP_SEQ (c, qstr::monster_hell_knight))
	{
		G->xHeadForward = 6.0f;
		G->xHeadUp = 33.0f;
		G->xHeadRadius = 7.19999981f;
		return G->TRUE_;
	}
	// if(c == "monster_knight")           { xHeadForward = 4;  xHeadUp = 22; xHeadRadius = 6.2; return TRUE; }
	if (QCPP_SEQ (c, qstr::monster_knight))
	{
		G->xHeadForward = 4.0f;
		G->xHeadUp = 22.0f;
		G->xHeadRadius = 6.19999981f;
		return G->TRUE_;
	}
	// if(c == "monster_shambler")         { xHeadForward = 14; xHeadUp = 57; xHeadRadius = 12;  return TRUE; }
	if (QCPP_SEQ (c, qstr::monster_shambler))
	{
		G->xHeadForward = 14.0f;
		G->xHeadUp = 57.0f;
		G->xHeadRadius = 12.0f;
		return G->TRUE_;
	}
	// if(c == "monster_super_shambler")   { xHeadForward = 30; xHeadUp = 53; xHeadRadius = 13;  return TRUE; }
	if (QCPP_SEQ (c, qstr::monster_super_shambler))
	{
		G->xHeadForward = 30.0f;
		G->xHeadUp = 53.0f;
		G->xHeadRadius = 13.0f;
		return G->TRUE_;
	}
	// if(c == "monster_shalrath")         { xHeadForward = 0;  xHeadUp = 45; xHeadRadius = 8;   return TRUE; }
	if (QCPP_SEQ (c, qstr::monster_shalrath))
	{
		G->xHeadForward = 0.0f;
		G->xHeadUp = 45.0f;
		G->xHeadRadius = 8.0f;
		return G->TRUE_;
	}
	// if(c == "monster_zombie")           { xHeadForward = 0;  xHeadUp = 22; xHeadRadius = 6;   return TRUE; }
	if (QCPP_SEQ (c, qstr::monster_zombie))
	{
		G->xHeadForward = 0.0f;
		G->xHeadUp = 22.0f;
		G->xHeadRadius = 6.0f;
		return G->TRUE_;
	}
	// if(c == "monster_wizard")           { xHeadForward = 6;  xHeadUp = 25; xHeadRadius = 7;   return TRUE; }
	if (QCPP_SEQ (c, qstr::monster_wizard))
	{
		G->xHeadForward = 6.0f;
		G->xHeadUp = 25.0f;
		G->xHeadRadius = 7.0f;
		return G->TRUE_;
	}
	// if(c == "monster_mummy")            { xHeadForward = 0;  xHeadUp = 30; xHeadRadius = 6.5; return TRUE; }
	if (QCPP_SEQ (c, qstr::monster_mummy))
	{
		G->xHeadForward = 0.0f;
		G->xHeadUp = 30.0f;
		G->xHeadRadius = 6.5f;
		return G->TRUE_;
	}
	// if(c == "monster_demon1")           { xHeadForward = 27; xHeadUp = -5; xHeadRadius = 8;   return TRUE; }
	if (QCPP_SEQ (c, qstr::monster_demon1))
	{
		G->xHeadForward = 27.0f;
		G->xHeadUp = -5.0f;
		G->xHeadRadius = 8.0f;
		return G->TRUE_;
	}
	// if(c == "monster_scourge")          { xHeadForward = 11; xHeadUp = -9; xHeadRadius = 8;   return TRUE; }
	if (QCPP_SEQ (c, qstr::monster_scourge))
	{
		G->xHeadForward = 11.0f;
		G->xHeadUp = -9.0f;
		G->xHeadRadius = 8.0f;
		return G->TRUE_;
	}
	// if(c == "monster_dog")              { xHeadForward = 23; xHeadUp = 1;  xHeadRadius = 7;   return TRUE; }
	if (QCPP_SEQ (c, qstr::monster_dog))
	{
		G->xHeadForward = 23.0f;
		G->xHeadUp = 1.0f;
		G->xHeadRadius = 7.0f;
		return G->TRUE_;
	}
	// if(c == "player")                   { xHeadForward = 4;  xHeadUp = 23; xHeadRadius = 7.2; return TRUE; }
	if (QCPP_SEQ (c, qstr::player))
	{
		G->xHeadForward = 4.0f;
		G->xHeadUp = 23.0f;
		G->xHeadRadius = 7.19999981f;
		return G->TRUE_;
	}
	// if(c == "monster_lava_man" && xTarget.mg3_lavaman) { xHeadForward = 31; xHeadUp = 70; xHeadRadius = 13; return TRUE; }
	if (QCPP_SEQ (c, qstr::monster_lava_man) && E (xTarget)->mg3_lavaman)
	{
		G->xHeadForward = 31.0f;
		G->xHeadUp = 70.0f;
		G->xHeadRadius = 13.0f;
		return G->TRUE_;
	}
	// if(c == "monster_boss" && xTarget.mg3_chthon) { xHeadForward = 80; xHeadUp = 240; xHeadRadius = 45; return TRUE; }
	if (QCPP_SEQ (c, qstr::monster_boss) && E (xTarget)->mg3_chthon)
	{
		G->xHeadForward = 80.0f;
		G->xHeadUp = 240.0f;
		G->xHeadRadius = 45.0f;
		return G->TRUE_;
	}
	// return FALSE;
	return 0.0f;
}

// weapons.qc:424
glm::vec3 VR_HeadCentre (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_HeadCentre);
	float yaw;
	glm::vec3 facing, v0;
	// float yaw = e.angles_y * (3.14159265 / 180);
	yaw = E (e)->angles.y * 0.0174532924f;
	// vector facing = '0 0 0';
	facing = glm::vec3 (0.0f, 0.0f, 0.0f);
	// facing_x = cos(yaw);
	facing.x = qbi::cos (yaw);
	// facing_y = sin(yaw);
	facing.y = qbi::sin (yaw);
	// return e.origin + facing * xHeadForward + VR_HeadSide(facing) + '0 0 1' * xHeadUp;
	v0 = E (e)->origin + (facing * G->xHeadForward);
	v0 = v0 + qc::VR_HeadSide (facing);
	return v0 + (glm::vec3 (0.0f, 0.0f, 1.0f) * G->xHeadUp);
}

// weapons.qc:434
float VR_HeadHolds (Ent e, glm::vec3 rest)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_HeadHolds);
	// return vlen(rest - VR_HeadCentre(e)) < xHeadRadius + VR_HEAD_MARGIN;
	F (OFS_RETURN) = qbi::vlen (rest - qc::VR_HeadCentre (e));
	return F (OFS_RETURN) < (G->xHeadRadius + G->VR_HEAD_MARGIN_);
}

// weapons.qc:441
float VR_HeadOnRay (Ent e, glm::vec3 xAt, glm::vec3 xDir)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_HeadOnRay);
	float t;
	glm::vec3 head;
	// vector head = VR_HeadCentre(e);
	head = qc::VR_HeadCentre (e);
	// float t = max(0, (head - xAt) * xDir);
	t = qbi::max_ (0.0f, qdot (head - xAt, xDir));
	// return vlen(head - (xAt + xDir * t)) < xHeadRadius;
	return qbi::vlen (head - (xAt + (xDir * t))) < G->xHeadRadius;
}

// weapons.qc:452
float VR_RegionPick (float inHead, float outLateral, float belowOrigin)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RegionPick);
	bool t0;
	// if(cvar_hget(cvarh_vr_hit_head_priority))
	t0 = qbi::cvar_hget (G->cvarh_vr_hit_head_priority) != 0.0f;
	if (t0)
	{
		// if(inHead)
		if (inHead != 0.0f)
		{
			// return VR_REGION_HEAD; // headshot
			return 1.0f;
		}
		// if(outLateral)
		if (outLateral != 0.0f)
		{
			// return VR_REGION_ARM; // extremities
			return 2.0f;
		}
		// if(belowOrigin)
		if (belowOrigin != 0.0f)
		{
			// return VR_REGION_LEG; // legs
			return 3.0f;
		}
		// return VR_REGION_BODY; // standard
		return 0.0f;
	}
	// if(outLateral)
	if (outLateral != 0.0f)
	{
		// return VR_REGION_ARM; // extremities
		return 2.0f;
	}
	// if(belowOrigin)
	if (belowOrigin != 0.0f)
	{
		// return VR_REGION_LEG; // legs
		return 3.0f;
	}
	// if(inHead)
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
	float inHead, yaw, lateral, t2;
	glm::vec3 side;
	// if(!PositionalHead(xTarget)) { return VR_REGION_NONE; }
	t2 = qc::PositionalHead (xTarget);
	if (!QI (t2))
	{
		return -1.0f;
	}
	// float inHead = VR_HeadHolds(xTarget, rest);
	inHead = qc::VR_HeadHolds (xTarget, rest);
	// if(part != VR_REGION_NONE)
	if (part != -1.0f)
	{
		// return VR_RegionPick(inHead, part == VR_REGION_ARM, part == VR_REGION_LEG);
		return qc::VR_RegionPick (inHead, float (part == 2.0f), float (part == 3.0f));
	}
	// float yaw = xTarget.angles_y * (3.14159265 / 180);
	yaw = E (xTarget)->angles.y * 0.0174532924f;
	// vector side = '0 0 0';
	side = glm::vec3 (0.0f, 0.0f, 0.0f);
	// side_x = -sin(yaw); side_y = cos(yaw);
	side.x = 0.0f - qbi::sin (yaw);
	side.y = qbi::cos (yaw);
	// float lateral = fabs((rest - xTarget.origin) * side) > (xTarget.maxs_x - xTarget.mins_x) * 0.35;
	lateral = qbi::fabs (qdot (rest - E (xTarget)->origin, side)) >
	          ((E (xTarget)->maxs.x - E (xTarget)->mins.x) * 0.349999994f);
	// return VR_RegionPick(inHead, lateral, rest_z < xTarget.origin_z);
	return qc::VR_RegionPick (inHead, lateral, float (rest.z < E (xTarget)->origin.z));
}

// weapons.qc:514
float PositionalRegion (Ent xTarget, glm::vec3 xEndpos, glm::vec3 xDirection)
{
	QCPP_VM ();
	const FnFrame frame (fnum::PositionalRegion);
	float t5 = F (80829); // (read before written on a path: the VM's slot)
	float part, inHead, th, t0, t6;
	glm::vec3 d, rest, dh, toAxis, q, off;
	// if(cvar_hget(cvarh_vr_positional_damage) != 0 && VR_SelfShot_Head(xTarget, xEndpos))
	if (qbi::cvar_hget (G->cvarh_vr_positional_damage) != 0.0f && qc::VR_SelfShot_Head (xTarget, xEndpos))
	{
		// return VR_REGION_HEAD;
		return 1.0f;
	}
	// if(cvar_hget(cvarh_vr_positional_damage) == 0 || (xTarget.vr_gib && !(xTarget.flags & FL_CLIENT)) ||
	t0 = qbi::cvar_hget (G->cvarh_vr_positional_damage) == 0.0f;
	if (!QI (t0))
	{
		t5 = E (xTarget)->vr_gib;
		t6 = t5 != 0.0f;
		if (QI (t6))
		{
			t6 = !(float)((int)E (xTarget)->flags & (int)G->FL_CLIENT_);
		}
		t5 = t5 && t6;
	}
	t0 = t0 || t5;
	if (!QI (t0))
	{
		// !PositionalHead(xTarget))
		t5 = !qc::PositionalHead (xTarget);
	}
	if (t0 || t5)
	{
		// return VR_REGION_NONE;
		return -1.0f;
	}
	// vector d = normalize(xDirection);
	d = qbi::normalize (xDirection);
	// if(d == '0 0 0')
	if (qveq (d, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		// return VR_REGION_NONE;
		return -1.0f;
	}
	// if(hitmodel_target(xTarget))
	t0 = bi::hitmodel_target (xTarget) != 0.0f;
	if (QI (t0))
	{
		// vector rest = hitmodel_rest(xTarget, xEndpos);
		rest = bi::hitmodel_rest (xTarget, xEndpos);
		// return PositionalPointRegion(xTarget, rest, hitmodel_part(xTarget, xEndpos));
		return qc::PositionalPointRegion (xTarget, rest, bi::hitmodel_part (xTarget, xEndpos));
	}
	// if(xTarget.flags & FL_CLIENT)
	if ((float)((int)E (xTarget)->flags & (int)G->FL_CLIENT_) != 0.0f)
	{
		// float part = playerhitzone(xTarget, xEndpos, d);
		part = bi::playerhitzone (xTarget, xEndpos, d);
		// if(part != VR_REGION_NONE)
		if (part != -1.0f)
		{
			// return part;
			return part;
		}
		// float inHead = VR_HeadOnRay(xTarget, xEndpos, d);
	}
	inHead = qc::VR_HeadOnRay (xTarget, xEndpos, d);
	// vector dh = d;
	dh = d;
	// dh_z = 0;
	dh.z = 0.0f;
	// float th = 0;
	th = 0.0f;
	// if(vlen(dh) > 0.01)
	t0 = qbi::vlen (dh) > 0.00999999978f;
	if (QI (t0))
	{
		// vector toAxis = xTarget.origin - xEndpos;
		toAxis = E (xTarget)->origin - xEndpos;
		// toAxis_z = 0;
		toAxis.z = 0.0f;
		// th = max(0, (toAxis * dh) / (dh * dh));
		th = qbi::max_ (0.0f, qdot (toAxis, dh) / qdot (dh, dh));
	}
	// vector q = xEndpos + d * th;
	q = xEndpos + (d * th);
	// vector off = q - xTarget.origin;
	off = q - E (xTarget)->origin;
	// off_z = 0;
	off.z = 0.0f;
	// return VR_RegionPick(inHead, vlen(off) > (xTarget.maxs_x - xTarget.mins_x) * 0.35, q_z < xTarget.origin_z);
	t0 = qbi::vlen (off) > ((E (xTarget)->maxs.x - E (xTarget)->mins.x) * 0.349999994f);
	return qc::VR_RegionPick (inHead, t0, float (q.z < E (xTarget)->origin.z));
}

// weapons.qc:582
float VR_Melee_Positional (Ent xTarget, glm::vec3 xTo, glm::vec3 xDir)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Melee_Positional);
	float region;
	bool t0;
	// if(cvar_hget(cvarh_vr_positional_damage) == 0)
	t0 = qbi::cvar_hget (G->cvarh_vr_positional_damage) == 0.0f;
	if (t0)
	{
		// return 1;
		return 1.0f;
	}
	// float region = PositionalRegion(xTarget, xTo, xDir);
	region = qc::PositionalRegion (xTarget, xTo, xDir);
	// if(region < 0)
	if (region < 0.0f)
	{
		// return 1;
		return 1.0f;
	}
	// VR_Hit_SetZone(xTarget, region, xTo);
	qc::VR_Hit_SetZone (xTarget, region, xTo);
	// return PositionalDamageFactor(region);
	return qc::PositionalDamageFactor (region);
}

// weapons.qc:602
float PositionalDamage (Ent self, Ent xTarget, glm::vec3 xEndpos, glm::vec3 xDirection)
{
	const FnFrame frame (fnum::PositionalDamage);
	float region;
	// float region = PositionalRegion(xTarget, xEndpos, xDirection);
	region = qc::PositionalRegion (xTarget, xEndpos, xDirection);
	// if(region == VR_REGION_HEAD)
	if (region == 1.0f)
	{
		// PositionalHeadshotFeedback(xTarget);
		qc::PositionalHeadshotFeedback (self, xTarget);
	}
	// VR_Hit_SetZone(xTarget, region, xEndpos);
	qc::VR_Hit_SetZone (xTarget, region, xEndpos);
	// VR_AgArmor_Shot(xTarget, xEndpos, xDirection); // (armour: the plate its line met first, vr_agarmor.qc)
	qc::VR_AgArmor_Shot (xTarget, xEndpos, xDirection);
	// return max(0, region);
	return qbi::max_ (0.0f, region);
}

// weapons.qc:619
void PositionalHeadshotFeedback (Ent self, Ent xTarget)
{
	QCPP_VM ();
	const FnFrame frame (fnum::PositionalHeadshotFeedback);
	float t0, t1;
	int shooter;
	// if(time == positionalHeadshotTime)
	t1 = G->time == G->positionalHeadshotTime;
	if (t1)
	{
		// return;
		return;
	}
	// positionalHeadshotTime = time;
	G->positionalHeadshotTime = G->time;
	// entity shooter = self;
	shooter = self.ofs ();
	// if(shooter.classname != "player")
	if (QI (QCPP_SNE (E (shooter)->classname, qstr::player)))
	{
		// shooter = self.owner;
		shooter = self->owner.ofs ();
	}
	// if(shooter.classname != "player" && self.classname == "hiplaser")
	t0 = QCPP_SNE (E (shooter)->classname, qstr::player);
	if (QI (t0))
	{
		t1 = QCPP_SEQ (self->classname, qstr::hiplaser);
	}
	if (t0 && t1)
	{
		// shooter = self.lastvictim; // a laser cannon's bolt: its owner is cleared as it touches (it may bounce back)
		shooter = self->lastvictim.ofs ();
	}
	// if(shooter.classname != "player" || shooter == xTarget)
	if (QCPP_SNE (E (shooter)->classname, qstr::player) || (shooter == xTarget.ofs ()))
	{
		// return;
		return;
	}
	// VR_SoundVaried(shooter, CHAN_AUTO, "vr/headshot.wav", ..., ATTN_NORM);
	// (each player's own volume, applied by his client: vr/vr_ownvolume_wire.hpp)
	qc::VR_SoundVaried (Ent (shooter),
	                    G->cVR_OffHand,
	                    qstr::vr_headshot_wav,
	                    qvr::ownvolume::headshotSent,
	                    G->TRUE_ + qvr::ownvolume::mark);
	// if(cvar_hget(cvarh_vr_debug_shots))
	t0 = qbi::cvar_hget (G->cvarh_vr_debug_shots) != 0.0f;
	if (QI (t0))
	{
		// dprint(sprintf("headshot sound: %s by %s\n", xTarget.classname, self.classname));
		bi::dprint (bi::sprintf (qstr::headshot_sound_s_by_s_nl, E (xTarget)->classname.bits (), self->classname.bits ()));
	}
	// };
}

// weapons.qc:658
void HIP_LaserTouch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::HIP_LaserTouch);
	[[maybe_unused]] float r;
	float adjDmg, posDmgType, pop;
	int t0, t1;
	glm::vec3 org, spot1, spot2, oldvel, at, ternary, v0;
	// self.owner = world;
	game::self ().set (&qfields::owner, G->world);
	// self.cnt = self.cnt + 1;
	t1 = QCPP_ADDRESS (G->self, fld::cnt, 194567);
	QCPP_STOREP (t1, QI (E (G->self)->cnt + 1.0f));
	// if(pointcontents(self.origin) == CONTENT_SKY)
	if (bi::pointcontents (E (G->self)->origin) == G->CONTENT_SKY_)
	{
		// remove(self);
		bi::remove (G->self);
		// return;
		return;
	}
	// oldvel = normalize(self.old_velocity);
	oldvel = qbi::normalize (E (G->self)->old_velocity);
	// spot1 = self.origin - (16*oldvel);
	spot1 = E (G->self)->origin - (16.0f * oldvel);
	// spot2 = self.origin + (16*oldvel);
	spot2 = E (G->self)->origin + (16.0f * oldvel);
	// VR_TouchTrace(spot1, spot2);  // see through other monsters
	qc::VR_TouchTrace (game::self (), spot1, spot2);
	// self.origin = trace_endpos;
	game::self ().set (&qfields::origin, G->trace_endpos);
	// VR_ShotPush_Laser(other, self.origin, oldvel); // VR: a prop it hits pushed (vr_shot_push)
	qc::VR_ShotPush_Laser (G->other, E (G->self)->origin, oldvel);
	// org = self.origin;
	org = E (G->self)->origin;
	// if(other.health)
	if (E (G->other)->health != 0.0f)
	{
		// if(self.lastvictim == other)
		if (E (G->self)->lastvictim == G->other)
		{
			// self.dmg = self.dmg / 2;
			game::self ().set (&qfields::dmg, E (G->self)->dmg / 2.0f);
		}
		// spawn_touchblood(self.dmg);
		qc::spawn_touchblood (game::self (), E (G->self)->dmg);
		// makeforward(self.angles);
		bi::makeforward (E (G->self)->angles);
		// vector at = trace_ent == other ? trace_endpos : self.origin;
		if (G->trace_ent == G->other)
		{
			ternary = G->trace_endpos;
		}
		else
		{
			ternary = E (G->self)->origin;
		}
		at = ternary;
		// posDmgType = PositionalDamage(other, at, v_forward);
		posDmgType = qc::PositionalDamage (game::self (), G->other, at, G->v_forward);
		// adjDmg = self.dmg * PositionalDamageFactor(posDmgType);
		t0 = QI (E (G->self)->dmg);
		adjDmg = QF (t0) * qc::PositionalDamageFactor (posDmgType);
		// VR_Hit_BeginProjectile(at, oldvel);
		qc::VR_Hit_BeginProjectile (at, oldvel);
		// float pop = VR_Decap_ProjArm(other, self.lastvictim, at, oldvel, adjDmg, QVR_PROJ_LASER);
		pop = qc::VR_Decap_ProjArm (G->other, Ent (QI (E (G->self)->lastvictim.bits ())), at, oldvel, adjDmg, G->VR_ATT_DAGGER_);
		// T_Damage(other, self, self.lastvictim, adjDmg);
		qc::T_Damage (G->other, G->self, Ent (QI (E (G->self)->lastvictim.bits ())), adjDmg);
		// if(pop)
		if (pop != 0.0f)
		{
			// VR_Decap_After(other);
			qc::VR_Decap_After (G->other);
		}
		// VR_Hit_End();
		qc::VR_Hit_End ();
		// else if((self.cnt == 3) || (random()<0.15))
	}
	else
	{
		t0 = QI (E (G->self)->cnt == 3.0f);
		if (!t0)
		{
			t1 = QI (qbi::random () < 0.150000006f);
		}
		if (QF (t0) || QF (t1))
		{
			// WriteByte(MSG_BROADCAST, SVC_TEMPENTITY);
			qc::WriteByte (to::everyoneLossy (), G->SVC_TEMPENTITY_);
			// WriteByte(MSG_BROADCAST, TE_GUNSHOT);
			qc::WriteByte (to::everyoneLossy (), G->VR_ATT_DAGGER_);
			// WriteVec3(MSG_BROADCAST, org);
			qc::WriteVec3 (to::everyoneLossy (), org);
			// else
			// vr_laser_bounces++; // (tests: vr_mg3_weapons_test.qc)
		}
		else
		{
			G->vr_laser_bounces = G->vr_laser_bounces + 1.0f;
			// vr_laser_bounce_ratio = 0.9;
			G->vr_laser_bounce_ratio = 0.899999976f;
			// self.dmg = 0.9 * self.dmg;
			game::self ().set (&qfields::dmg, 0.899999976f * E (G->self)->dmg);
			// self.velocity = oldvel+(2*trace_plane_normal);
			game::self ().set (&qfields::velocity, oldvel + (2.0f * G->trace_plane_normal));
			// self.velocity = normalize(self.velocity);
			QSETV (OFS_RETURN, qbi::normalize (E (G->self)->velocity));
			QSETV3 (G->self, fld::velocity, 194675, QV (OFS_RETURN));
			// self.velocity = self.speed * self.velocity;
			v0 = E (G->self)->speed * E (G->self)->velocity;
			game::self ().set (&qfields::velocity, v0);
			// self.old_velocity = self.velocity;
			game::self ().set (&qfields::old_velocity, E (G->self)->velocity);
			// if(self.flags & FL_ONGROUND)
			if ((float)((int)E (G->self)->flags & (int)G->FL_ONGROUND_) != 0.0f)
			{
				// self.flags = self.flags - FL_ONGROUND;
				game::self ().set (&qfields::flags, E (G->self)->flags - G->FL_ONGROUND_);
			}
			// r = random();
			r = qbi::random ();
			// sound(self, CHAN_WEAPON, "hipweap/laserric.wav", 1, ATTN_STATIC);
			qc::sound (G->self, G->TRUE_, qstr::hipweap_laserric_wav, 1.0f, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
			// return;
			return;
			// vr_laser_stops++;
		}
	}
	G->vr_laser_stops = G->vr_laser_stops + 1.0f;
	// if(cvar_hget(cvarh_developer) > 1) { dprint(sprintf("laser bolt stopped: touch %g on %s (health %g)\n", self.cnt, other.classname, other.health)); }
	t0 = QI (qbi::cvar_hget (G->cvarh_developer) > 1.0f);
	if (t0)
	{
		bi::dprint (bi::sprintf (qstr::laser_bolt_stopped_touch_g_on,
		                         E (G->self)->cnt,
		                         E (G->other)->classname.bits (),
		                         E (G->other)->health));
	}
	// sound(self, CHAN_WEAPON, "enforcer/enfstop.wav", 1, ATTN_STATIC);
	qc::sound (G->self, G->TRUE_, qstr::enforcer_enfstop_wav, 1.0f, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// remove(self);
	bi::remove (G->self);
	// };
}

// weapons.qc:736
void HIP_LaserThink (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::HIP_LaserThink);
	// if(time > self.attack_finished)
	if (G->time > self->attack_finished)
	{
		// remove(self);
		bi::remove (self);
		// return;
		return;
	}
	// if(self.flags & FL_ONGROUND)
	if ((float)((int)self->flags & (int)G->FL_ONGROUND_) != 0.0f)
	{
		// self.flags = self.flags - FL_ONGROUND;
		self.set (&qfields::flags, self->flags - G->FL_ONGROUND_);
	}
	// self.velocity = self.old_velocity;
	self.set (&qfields::velocity, self->old_velocity);
	// self.angles = vectoangles(self.velocity);
	self.set (&qfields::angles, bi::vectoangles (self->velocity));
	// self.nextthink = time + 0.1;
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	// };
}

// weapons.qc:764
glm::vec3 VR_ShotBackPoint (Ent self, float xHand, glm::vec3 xFrom, glm::vec3 xDir)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ShotBackPoint);
	float back;
	glm::vec3 hand, at;
	// vector hand = VRGetHandPos(xHand);
	hand = (self->handpos * float (xHand != G->cVR_OffHand)) + (self->offhandpos * float (xHand == G->cVR_OffHand));
	// float back = (xFrom - hand) * xDir;
	back = qdot (xFrom - hand, xDir);
	// if(back <= 0 || vlen(xFrom - hand) > 96)
	if (back <= 0.0f || qbi::vlen (xFrom - hand) > 96.0f)
	{
		// return xFrom;
		return xFrom;
	}
	// vector at = xFrom - xDir * back;
	at = xFrom - (xDir * back);
	// traceline(hand, at, TRUE, self);
	bi::traceline (hand, at, G->TRUE_, self);
	// if(trace_fraction < 1 || trace_startsolid)
	if ((G->trace_fraction < 1.0f) || G->trace_startsolid)
	{
		// return hand;
		return hand;
	}
	// return at;
	return at;
}

// weapons.qc:794
float VR_HitModelFlags (Ent xMissile)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_HitModelFlags);
	// if(xMissile.vr_hitclass < 0)
	if (E (xMissile)->vr_hitclass < 0.0f)
	{
		// return 0;
		return 0.0f;
	}
	// return MOVE_HITMODEL + 1024 * xMissile.vr_hitclass;
	return G->FL_ONGROUND_ + (1024.0f * E (xMissile)->vr_hitclass);
}

// weapons.qc:803
void VR_ShotPlace (Ent self, Ent xMissile, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ShotPlace);
	glm::vec3 at, from;
	// vector at = xMissile.origin;
	at = E (xMissile)->origin;
	// vector from = VR_ShotBackPoint(xHand, at, VRForwardOf(VRGetWeaponFireRot(xHand)));
	from = qc::VR_ShotBackPoint (self, xHand, at, qc::VRForwardOf (qc::VRGetWeaponFireRot (self, xHand)));
	// if(from == at)
	if (qveq (from, at))
	{
		// return;
		return;
	}
	// traceline(from, at, VR_HitModelFlags(xMissile), self);
	F (OFS_RETURN) = qc::VR_HitModelFlags (xMissile);
	bi::traceline (from, at, F (OFS_RETURN), self);
	// if(trace_fraction < 1 || (trace_startsolid && trace_ent != world))
	if (G->trace_fraction < 1.0f || (G->trace_startsolid && (G->trace_ent != G->world)))
	{
		// setorigin(xMissile, from);
		bi::setorigin (xMissile, from);
		// if(trace_ent != world && trace_ent.takedamage)
		if ((G->trace_ent != G->world) && E (G->trace_ent)->takedamage)
		{
			// xMissile.vr_shot_to = at;
			xMissile.set (&qfields::vr_shot_to, at);
			// xMissile.vr_shot_time = time;
			xMissile.set (&qfields::vr_shot_time, G->time);
			// xMissile.vr_shot_next = vr_shot_pending;
			xMissile.set (&qfields::vr_shot_next, G->vr_shot_pending);
			// vr_shot_pending = xMissile;
			G->vr_shot_pending = xMissile;
		}
		// };
	}
}

// weapons.qc:827
void VR_ShotLaunched (Ent self, Ent xMissile, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ShotLaunched);
	// VR_DamageCredit_FromHand(xMissile, self, xHand);
	qc::VR_DamageCredit_FromHand (xMissile, self, xHand);
	// VR_ShotPlace(xMissile, xHand);
	qc::VR_ShotPlace (self, xMissile, xHand);
	// VR_SelfShot_Launched(xMissile, xHand); // (it may strike your own body: vr_selfshot.qc)
	qc::VR_SelfShot_Launched (self, xMissile, xHand);
	// };
}

// weapons.qc:837
void VR_ShotImpacts ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ShotImpacts);
	float t0;
	int player, oldOther, m, next, target, t1;
	glm::vec3 v0;
	// entity player = self;
	player = G->self.ofs ();
	// entity oldOther = other;
	oldOther = G->other.ofs ();
	// entity m = vr_shot_pending;
	m = G->vr_shot_pending.ofs ();
	// vr_shot_pending = world;
	G->vr_shot_pending = G->world;
	// while(m != world)
	for (;;)
	{
		frame.loop ();
		if (!(m != G->world.ofs ()))
			break;
		// entity next = m.vr_shot_next;
		next = E (m)->vr_shot_next.ofs ();
		// m.vr_shot_next = world;
		Ent (m).set (&qfields::vr_shot_next, G->world);
		// if(m.vr_shot_time == time && m.touch && m.solid != SOLID_NOT)
		t1 = E (m)->touch.num ();
		t0 = (E (m)->vr_shot_time == G->time) && QF (t1);
		if (QI (t0))
		{
			t1 = QI (E (m)->solid != G->cVR_OffHand);
		}
		if (t0 && QF (t1))
		{
			// traceline(m.origin, m.vr_shot_to, VR_HitModelFlags(m), player);
			F (OFS_RETURN) = qc::VR_HitModelFlags (Ent (m));
			bi::traceline (E (m)->origin, E (m)->vr_shot_to, F (OFS_RETURN), Ent (player));
			// if((trace_fraction < 1 || trace_startsolid) && trace_ent != world && trace_ent.takedamage &&
			t0 = ((G->trace_fraction < 1.0f) || G->trace_startsolid) && (G->trace_ent != G->world);
			t1 = QI (E (G->trace_ent)->takedamage);
			t0 = t0 && QF (t1);
			if (QI (t0))
			{
				// trace_ent.solid != SOLID_NOT)
				t1 = QI (E (G->trace_ent)->solid != G->cVR_OffHand);
			}
			if (t0 && QF (t1))
			{
				// entity target = trace_ent;
				target = G->trace_ent.ofs ();
				// if(trace_fraction < 1)
				if (G->trace_fraction < 1.0f)
				{
					// setorigin(m, trace_endpos - normalize(m.vr_shot_to - m.origin) * 0.25); // just before it
					v0 = qbi::normalize (E (m)->vr_shot_to - E (m)->origin) * 0.25f;
					bi::setorigin (Ent (m), G->trace_endpos - v0);
				}
				// self = m;
				G->self = Ent (m);
				// other = target;
				G->other = Ent (target);
				// self.touch();
				QCALLD (E (G->self)->touch);
			}
			// m = next;
		}
		m = next;
	}
	// }
	// self = player;
	G->self = Ent (player);
	// other = oldOther;
	G->other = Ent (oldOther);
	// };
}

// weapons.qc:872
void VR_TouchTrace (Ent self, glm::vec3 xFrom, glm::vec3 xTo)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_TouchTrace);
	// traceline(xFrom, xTo, VR_HitModelFlags(self) | MOVE_HITGIBS, self);
	F (OFS_RETURN) = qc::VR_HitModelFlags (self);
	bi::traceline (xFrom, xTo, (float)((int)F (OFS_RETURN) | (int)G->QVR_VRBITS0_MAINHAND_RELOADING_), self);
	// if(trace_startsolid && trace_ent != other && trace_ent != world)
	if ((G->trace_startsolid && (G->trace_ent != G->other)) && (G->trace_ent != G->world))
	{
		// traceline(self.origin, xTo, VR_HitModelFlags(self) | MOVE_HITGIBS, self);
		F (OFS_RETURN) = qc::VR_HitModelFlags (self);
		bi::traceline (self->origin, xTo, (float)((int)F (OFS_RETURN) | (int)G->QVR_VRBITS0_MAINHAND_RELOADING_), self);
	}
	// };
}

// weapons.qc:884
float VR_LaserBoltDamage (Ent self, float xLit)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_LaserBoltDamage);
	float t0;
	// if(xLit)
	if (xLit != 0.0f)
	{
		// return 25 * VR_WpnDmgScale(self, cvarh_vr_dmg_laser, 18) * MG3_LaserScale(TRUE);
		t0 = 25.0f * qc::VR_WpnDmgScale (self, G->cvarh_vr_dmg_laser, 18.0f);
		t0 = t0 * qc::MG3_LaserScale (G->TRUE_);
		return t0;
	}
	// return VR_WpnDmg(self, cvarh_vr_dmg_laser, 18) * MG3_LaserScale(FALSE);
	t0 = qc::VR_WpnDmg (self, G->cvarh_vr_dmg_laser, 18.0f);
	t0 = t0 * qc::MG3_LaserScale (G->cVR_OffHand);
	return t0;
}

// weapons.qc:893
Ent HIP_LaunchLaser (Ent self, glm::vec3 org, glm::vec3 vec, glm::vec3 extraVel, float light)
{
	QCPP_VM ();
	const FnFrame frame (fnum::HIP_LaunchLaser);
	int newmis;
	glm::vec3 v0;
	// sound(self, CHAN_WEAPON, "hipweap/laserg.wav", 1, ATTN_NORM);
	qc::sound (self, G->TRUE_, qstr::hipweap_laserg_wav, 1.0f, G->TRUE_);
	// vec = VR_AimCone_Bend(normalize(vec), VR_AIM_NARROW); // QVR: a monster's bent to its facing's aim cone (vr_aimcone.qc)
	vec = qc::VR_AimCone_Bend (self, qbi::normalize (vec), G->TRUE_);
	// newmis = spawn();
	newmis = bi::spawn ().ofs ();
	// newmis.owner = self;
	Ent (newmis).set (&qfields::owner, self);
	// VR_AI_Tag(newmis);
	qc::VR_AI_Tag (self, Ent (newmis));
	// newmis.classname = "hiplaser";
	Ent (newmis).set (&qfields::classname, qstr::hiplaser);
	// newmis.lastvictim = self;
	Ent (newmis).set (&qfields::lastvictim, self);
	// newmis.movetype = MOVETYPE_FLYMISSILE;
	Ent (newmis).set (&qfields::movetype, G->QVR_HS_RIGHT_UPPER_HOLSTER_);
	// newmis.solid = SOLID_BBOX;
	Ent (newmis).set (&qfields::solid, G->VR_ATT_DAGGER_);
	// if(light)
	if (light != 0.0f)
	{
		// newmis.effects = EF_DIMLIGHT;
		Ent (newmis).set (&qfields::effects, G->FL_CLIENT_);
	}
	// setmodel(newmis, "progs/lasrspik.mdl");
	bi::setmodel (Ent (newmis), qstr::progs_lasrspik_mdl);
	// setsize(newmis, '0 0 0', '0 0 0');
	bi::setsize (Ent (newmis), glm::vec3 (0.0f, 0.0f, 0.0f), glm::vec3 (0.0f, 0.0f, 0.0f));
	// setorigin(newmis, org);
	bi::setorigin (Ent (newmis), org);
	// The cannon also uses this speed on ricochets.
	Ent (newmis).set (&qfields::speed, 2100.0f);
	// newmis.dmg = VR_LaserBoltDamage(FALSE);
	Ent (newmis).set (&qfields::dmg, qc::VR_LaserBoltDamage (self, G->cVR_OffHand));
	// newmis.velocity = vec * newmis.speed + extraVel;
	v0 = (vec * E (newmis)->speed) + extraVel;
	Ent (newmis).set (&qfields::velocity, v0);
	// newmis.old_velocity = newmis.velocity;
	Ent (newmis).set (&qfields::old_velocity, E (newmis)->velocity);
	// newmis.angles = vectoangles(newmis.velocity);
	Ent (newmis).set (&qfields::angles, bi::vectoangles (E (newmis)->velocity));
	// newmis.avelocity = '0 0 400';
	Ent (newmis).set (&qfields::avelocity, glm::vec3 (0.0f, 0.0f, 400.0f));
	// newmis.nextthink = time;
	Ent (newmis).set (&qfields::nextthink, G->time);
	// newmis.attack_finished = time + 5;
	Ent (newmis).set (&qfields::attack_finished, G->time + 5.0f);
	// newmis.think = HIP_LaserThink;
	Ent (newmis).set (&qfields::think, G->HIP_LaserThink);
	// newmis.touch = HIP_LaserTouch;
	Ent (newmis).set (&qfields::touch, G->HIP_LaserTouch);
	// newmis.count = 0;
	Ent (newmis).set (&qfields::count, 0.0f);
	// return newmis;
	return Ent (newmis);
}

// weapons.qc:936
void HIP_FireLaser (Ent self, float xHand, float stat)
{
	QCPP_VM ();
	const FnFrame frame (fnum::HIP_FireLaser);
	float ofs, aofs, t4, t5;
	int newmis;
	glm::vec3 org, dir, out, extraVel, v3, v4;
	// if(!VRGetFireButtonPressed(xHand))
	if (!QI ((self->button0 * (xHand != G->cVR_OffHand)) + (self->button3 * (xHand == G->cVR_OffHand))))
	{
		// player_run(xHand);
		qc::player_run (self, xHand);
		// return;
		return;
	}
	// if(getCurrentAmmoOrClip(xHand) < 1)
	t4 = qc::getCurrentAmmoOrClip (self, xHand) < 1.0f;
	if (QI (t4))
	{
		// return;
		return;
	}
	// SuperDamageSound();
	qc::SuperDamageSound (self);
	// self.effects = self.effects | EF_MUZZLEFLASH;
	self.set (&qfields::effects, (float)((int)self->effects | (int)G->VR_ATT_DAGGER_));
	// makevectors(VRGetWeaponFireRot(xHand));
	bi::makevectors (qc::VRGetWeaponFireRot (self, xHand));
	// ofs = 6;
	ofs = 6.0f;
	// out = v_forward;
	out = G->v_forward;
	// out_z = 0;
	out.z = 0.0f;
	// out = normalize(out);
	out = qbi::normalize (out);
	// org = VRGetMuzzlePos(xHand) + ((-1) * v_up) + (2*out);
	v4 = (self->muzzlepos * float (xHand != G->cVR_OffHand)) + (self->offmuzzlepos * float (xHand == G->cVR_OffHand));
	v3 = v4 + (-1.0f * G->v_up);
	org = v3 + (2.0f * out);
	// dir = VRGetWeaponFireRotFwd(xHand);
	dir = qc::VRGetWeaponFireRotFwd (self, xHand);
	// aofs = ofs * 0.15;
	aofs = ofs * 0.150000006f;
	// extraVel = vrProjectileVelocity(xHand, VR_PROJK_FAST);
	extraVel = qc::vrProjectileVelocity (self, xHand, G->cVR_OffHand);
	// if(stat == 0)
	if (stat == 0.0f)
	{
		// delAmmoOrClipAndUpdateCounter(xHand, AID_CELLS, 1);
		qc::delAmmoOrClipAndUpdateCounter (self, xHand, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, 1.0f);
		// org = org + (aofs*v_right);
		org = org + (aofs * G->v_right);
		// newmis = HIP_LaunchLaser(org, dir, extraVel, 0);
		newmis = qc::HIP_LaunchLaser (self, org, dir, extraVel, 0.0f).ofs ();
		// VR_ShotLaunched(newmis, xHand); // behind what the muzzle is inside (VR_ShotPlace)
		qc::VR_ShotLaunched (self, Ent (newmis), xHand);
		// org = org - (2*aofs*v_right);
		org = org - ((2.0f * aofs) * G->v_right);
		// newmis = HIP_LaunchLaser(org, dir, extraVel, 0);
		newmis = qc::HIP_LaunchLaser (self, org, dir, extraVel, 0.0f).ofs ();
		// VR_ShotLaunched(newmis, xHand); // behind what the muzzle is inside (VR_ShotPlace)
		qc::VR_ShotLaunched (self, Ent (newmis), xHand);
		// else if(stat == 1)
	}
	else if (stat == 1.0f)
	{
		// delAmmoOrClipAndUpdateCounter(xHand, AID_CELLS, 1);
		qc::delAmmoOrClipAndUpdateCounter (self, xHand, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, 1.0f);
		// org = org + (ofs*(v_up * 0.4));
		org = org + (ofs * (G->v_up * 0.400000006f));
		// if(random() < 0.1)
		t5 = qbi::random () < 0.100000001f;
		if (QI (t5))
		{
			// newmis = HIP_LaunchLaser(org, dir, extraVel, 1);
			newmis = qc::HIP_LaunchLaser (self, org, dir, extraVel, 1.0f).ofs ();
			// VR_ShotLaunched(newmis, xHand); // behind what the muzzle is inside (VR_ShotPlace)
			qc::VR_ShotLaunched (self, Ent (newmis), xHand);
			// newmis.dmg = VR_LaserBoltDamage(TRUE);
			Ent (newmis).set (&qfields::dmg, qc::VR_LaserBoltDamage (self, G->TRUE_));
			// else
			// newmis = HIP_LaunchLaser(org, dir, extraVel, 0);
		}
		else
		{
			newmis = qc::HIP_LaunchLaser (self, org, dir, extraVel, 0.0f).ofs ();
			// VR_ShotLaunched(newmis, xHand); // behind what the muzzle is inside (VR_ShotPlace)
			qc::VR_ShotLaunched (self, Ent (newmis), xHand);
			// self.punchangle_x = -1;
		}
	}
	QSETF (self, fld::punchangle_x, 195125, -1.0f);
	// VR_WeaponFired(xHand); // VR: its drawn kick and muzzle flash (vr_weaponfx.cpp)
	qc::VR_WeaponFired (self, xHand);
	// VRGunHaptic(xHand, 0.05, 150, 1.0);
	qc::VRGunHaptic (self, xHand, 0.0500000007f, 150.0f, 1.0f);
	// particle2(VRGetMuzzlePos(xHand), '0 0 0', QVR_PARTICLE_PRESET_GUNSMOKE, 1);
	bi::particle2 ((self->muzzlepos * float (xHand != G->cVR_OffHand)) +
	                   (self->offmuzzlepos * float (xHand == G->cVR_OffHand)),
	               glm::vec3 (0.0f, 0.0f, 0.0f),
	               G->QVR_HS_RIGHT_HIP_HOLSTER_,
	               1.0f);
	// };
}

// weapons.qc:1013
void HIP_HammerDamage (glm::vec3 p1, glm::vec3 p2, Ent from, float damage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::HIP_HammerDamage);
	float t3, t4;
	int e1, e2;
	glm::vec3 f;
	// f = p2 - p1;
	f = p2 - p1;
	// normalize(f);
	qbi::normalize (f);
	// f_x = 0 - f_y;
	f.x = 0.0f - f.y;
	// f_y = f_x;
	f.y = f.x;
	// f_z = 0;
	f.z = 0.0f;
	// f = f*16;
	f = f * 16.0f;
	// e1 = e2 = world;
	e2 = G->world.ofs ();
	e1 = G->world.ofs ();
	// traceline(p1, p2, MOVE_HITMODEL, self);
	bi::traceline (p1, p2, G->FL_ONGROUND_, G->self);
	// if(trace_ent.takedamage && !trace_ent.wetsuit_finished)
	t3 = E (G->trace_ent)->takedamage;
	t4 = t3 != 0.0f;
	if (QI (t4))
	{
		t4 = !E (G->trace_ent)->wetsuit_finished;
	}
	if (t3 && t4)
	{
		// particle (trace_endpos, '0 0 100', 225, damage*4);
		bi::particle (G->trace_endpos, glm::vec3 (0.0f, 0.0f, 100.0f), 225.0f, damage * 4.0f);
		// T_Damage(trace_ent, from, from, damage);
		qc::T_Damage (G->trace_ent, from, from, damage);
		// if(self.classname == "player")
		if (QCPP_SEQ (E (G->self)->classname, qstr::player))
		{
			// if(other.classname == "player")
			if (QCPP_SEQ (E (G->other)->classname, qstr::player))
			{
				// trace_ent.velocity_z = trace_ent.velocity_z + 400;
				QSETF (G->trace_ent, fld::velocity_z, 195186, E (G->trace_ent)->velocity.z + 400.0f);
			}
			// e1 = trace_ent;
		}
	}
	e1 = G->trace_ent.ofs ();
	// traceline(p1 + f, p2 + f, MOVE_HITMODEL, self);
	bi::traceline (p1 + f, p2 + f, G->FL_ONGROUND_, G->self);
	// if(trace_ent != e1 && trace_ent.takedamage &&
	t4 = E (G->trace_ent)->takedamage;
	t3 = (G->trace_ent.ofs () != e1) && t4;
	if (QI (t3))
	{
		// !trace_ent.wetsuit_finished)
		t4 = !E (G->trace_ent)->wetsuit_finished;
	}
	if (t3 && t4)
	{
		// particle (trace_endpos, '0 0 100', 225, damage*4);
		bi::particle (G->trace_endpos, glm::vec3 (0.0f, 0.0f, 100.0f), 225.0f, damage * 4.0f);
		// T_Damage(trace_ent, from, from, damage);
		qc::T_Damage (G->trace_ent, from, from, damage);
	}
	// e2 = trace_ent;
	e2 = G->trace_ent.ofs ();
	// traceline(p1 - f, p2 - f, MOVE_HITMODEL, self);
	bi::traceline (p1 - f, p2 - f, G->FL_ONGROUND_, G->self);
	// if(trace_ent != e1 && trace_ent != e2 && trace_ent.takedamage &&
	t3 = (G->trace_ent.ofs () != e1) && (G->trace_ent.ofs () != e2);
	t4 = E (G->trace_ent)->takedamage;
	t3 = t3 && t4;
	if (QI (t3))
	{
		// !trace_ent.wetsuit_finished)
		t4 = !E (G->trace_ent)->wetsuit_finished;
	}
	if (t3 && t4)
	{
		// particle (trace_endpos, '0 0 100', 225, damage*4);
		bi::particle (G->trace_endpos, glm::vec3 (0.0f, 0.0f, 100.0f), 225.0f, damage * 4.0f);
		// T_Damage(trace_ent, from, from, damage);
		qc::T_Damage (G->trace_ent, from, from, damage);
	}
	// };
}

// weapons.qc:1061
void LightningParticles (glm::vec3 vStart, glm::vec3 vEnd)
{
	QCPP_VM ();
	const FnFrame frame (fnum::LightningParticles);
	// particle2(vStart, '0 0 0', QVR_PARTICLE_PRESET_LIGHTNING, 20);
	bi::particle2 (vStart, glm::vec3 (0.0f, 0.0f, 0.0f), G->QVR_HS_LEFT_SHOULDER_HOLSTER_, 20.0f);
	// particle2(vStart, '0 0 0', QVR_PARTICLE_PRESET_SMOKE, 1);
	bi::particle2 (vStart, glm::vec3 (0.0f, 0.0f, 0.0f), G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, 1.0f);
	// particle2(vStart, '0 0 0', QVR_PARTICLE_PRESET_SPARKS, 4);
	bi::particle2 (vStart, glm::vec3 (0.0f, 0.0f, 0.0f), G->AID_LAVA_NAILS_, 4.0f);
	// particle2(vEnd, '0 0 0', QVR_PARTICLE_PRESET_LIGHTNING, 60);
	bi::particle2 (vEnd, glm::vec3 (0.0f, 0.0f, 0.0f), G->QVR_HS_LEFT_SHOULDER_HOLSTER_, 60.0f);
	// particle2(vEnd, '0 0 0', QVR_PARTICLE_PRESET_SMOKE, 1);
	bi::particle2 (vEnd, glm::vec3 (0.0f, 0.0f, 0.0f), G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, 1.0f);
	// particle2(vEnd, '0 0 0', QVR_PARTICLE_PRESET_SPARKS, 12);
	bi::particle2 (vEnd, glm::vec3 (0.0f, 0.0f, 0.0f), G->AID_LAVA_NAILS_, 12.0f);
	// }
}

// weapons.qc:1072
void HIP_LightningThink ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::HIP_LightningThink);
	float cur_dist, head_dist, dot, oldstate, dam, t0, t2;
	int t1 = I (80845); // (read before written on a path: the VM's slot)
	int head, selected;
	glm::vec3 org, dst, vec, end, v0, v1;
	// if(time > self.delay)
	if (G->time > E (G->self)->delay)
	{
		// if(self.enemy != world)
		if (E (G->self)->enemy != G->world)
		{
			// self.enemy.struck_by_mjolnir = 0;
			Ent (E (G->self)->enemy).set (&qfields::struck_by_mjolnir, 0.0f);
		}
		// remove(self);
		bi::remove (G->self);
		// return;
		return;
	}
	// oldstate = self.state;
	oldstate = E (G->self)->state;
	// if(self.state==0)
	if (E (G->self)->state == 0.0f)
	{
		// self.enemy = world;
		game::self ().set (&qfields::enemy, G->world);
		// selected = world;
		selected = G->world.ofs ();
		// cur_dist = self.distance;
		cur_dist = E (G->self)->distance;
		// head = findradius(self.owner.origin, self.distance);
		RadiusList inRange (E (E (G->self)->owner)->origin, E (G->self)->distance);
		head = inRange.next ();
		// while(head)
		for (;;)
		{
			frame.loop ();
			if (!head)
				break;
			// if(!(head.flags & FL_NOTARGET) && ((head.flags & FL_MONSTER) || (head.flags & FL_CLIENT)))
			t0 = !(float)((int)E (head)->flags & (int)G->VR_HANDGUARD_MAIN_);
			if (QI (t0))
			{
				t1 = QI ((float)((int)E (head)->flags & (int)G->FL_MONSTER_));
				t2 = QF (t1) != 0.0f;
				if (!QI (t2))
				{
					t2 = (float)((int)E (head)->flags & (int)G->FL_CLIENT_);
				}
				t1 = QI (QF (t1) || t2);
			}
			if (t0 && QF (t1))
			{
				// if((visible(head)) && (head!=self.owner.owner) && (head.health>0))
				t0 = qc::visible (game::self (), Ent (head));
				t1 = QI (t0 != 0.0f);
				if (t1)
				{
					t1 = QI (head != E (E (G->self)->owner)->owner.ofs ());
				}
				t0 = t0 && QF (t1);
				if (QI (t0))
				{
					t1 = QI (E (head)->health > 0.0f);
				}
				if (t0 && QF (t1))
				{
					// head_dist = vlen(head.origin - self.lastvictim.origin);
					head_dist = qbi::vlen (E (head)->origin - E (E (G->self)->lastvictim)->origin);
					// if((head_dist<cur_dist) && (head.struck_by_mjolnir==0))
					t0 = head_dist < cur_dist;
					if (QI (t0))
					{
						t1 = QI (E (head)->struck_by_mjolnir == 0.0f);
					}
					if (t0 && QF (t1))
					{
						// selected = head;
						selected = head;
						// cur_dist = head_dist;
						cur_dist = head_dist;
					}
					// head = head.chain;
				}
			}
			head = inRange.next ();
		}
		// }
		// if(selected != world)
		if (selected != G->world.ofs ())
		{
			// self.state = 1;
			game::self ().set (&qfields::state, 1.0f);
			// self.enemy = selected;
			game::self ().set (&qfields::enemy, Ent (selected));
			// self.enemy.struck_by_mjolnir = 1;
			Ent (E (G->self)->enemy).set (&qfields::struck_by_mjolnir, 1.0f);
			// else
			// makevectors(self.v_angle);
		}
		else
		{
			bi::makevectors (E (G->self)->v_angle);
			// org = self.owner.origin;
			org = E (E (G->self)->owner)->origin;
			// end = org + v_forward*200;
			end = org + (G->v_forward * 200.0f);
			// end = end + (((400*random()) - 200) * v_right);
			t0 = 400.0f * qbi::random ();
			end = end + ((t0 - 200.0f) * G->v_right);
			// traceline(org, end, TRUE, self);
			bi::traceline (org, end, G->TRUE_, G->self);
			// WriteByte(MSG_BROADCAST, SVC_TEMPENTITY);
			qc::WriteByte (to::everyoneLossy (), G->SVC_TEMPENTITY_);
			// WriteByte(MSG_BROADCAST, TE_LIGHTNING2);
			qc::WriteByte (to::everyoneLossy (), G->QVR_HS_RIGHT_HIP_HOLSTER_);
			// WriteEntity(MSG_BROADCAST, self);
			qc::WriteEntity (to::everyoneLossy (), G->self);
			// WriteByte(MSG_BROADCAST, 0); /* disambiguator ./
			qc::WriteByte (to::everyoneLossy (), 0.0f);
			// WriteVec3(MSG_BROADCAST, org);
			qc::WriteVec3 (to::everyoneLossy (), org);
			// WriteVec3(MSG_BROADCAST, trace_endpos);
			qc::WriteVec3 (to::everyoneLossy (), G->trace_endpos);
			// LightningParticles(org, trace_endpos);
			qc::LightningParticles (org, G->trace_endpos);
			// VR_LGWater_ZapBelow(trace_endpos); // VR: an arc over water electrifies it
			qc::VR_LGWater_ZapBelow (G->trace_endpos);
			// self.nextthink = time + 0.1;
			game::self ().set (&qfields::nextthink, G->time + 0.100000001f);
			// return;
			return;
			// org = self.lastvictim.origin;
		}
	}
	org = E (E (G->self)->lastvictim)->origin;
	// dst = self.enemy.absmin + 0.25*(self.enemy.absmax-self.enemy.absmin);
	v0 = E (E (G->self)->enemy)->absmin;
	v1 = E (E (G->self)->enemy)->absmax;
	dst = v0 + (0.25f * (v1 - E (E (G->self)->enemy)->absmin));
	// dst = dst + (random()*0.5*(self.enemy.absmax-self.enemy.absmin));
	t0 = qbi::random () * 0.5f;
	v0 = E (E (G->self)->enemy)->absmax;
	t1 = E (G->self)->enemy.ofs ();
	dst = dst + (t0 * (v0 - E (t1)->absmin));
	// traceline(org, dst, TRUE, self.owner.owner);
	bi::traceline (org, dst, G->TRUE_, E (E (G->self)->owner)->owner);
	// if(trace_fraction != 1.0 || self.enemy.health<=0)
	t0 = G->trace_fraction != 1.0f;
	if (!QI (t0))
	{
		t1 = QI (E (E (G->self)->enemy)->health <= 0.0f);
	}
	if (t0 || QF (t1))
	{
		// self.enemy.struck_by_mjolnir = 0;
		Ent (E (G->self)->enemy).set (&qfields::struck_by_mjolnir, 0.0f);
		// self.state = 0;
		game::self ().set (&qfields::state, 0.0f);
		// self.nextthink = time + 0.1;
		game::self ().set (&qfields::nextthink, G->time + 0.100000001f);
		// return;
		return;
	}
	// WriteByte(MSG_BROADCAST, SVC_TEMPENTITY);
	qc::WriteByte (to::everyoneLossy (), G->SVC_TEMPENTITY_);
	// WriteByte(MSG_BROADCAST, TE_LIGHTNING2);
	qc::WriteByte (to::everyoneLossy (), G->QVR_HS_RIGHT_HIP_HOLSTER_);
	// WriteEntity(MSG_BROADCAST, self);
	qc::WriteEntity (to::everyoneLossy (), G->self);
	// WriteByte(MSG_BROADCAST, 0); /* disambiguator ./
	qc::WriteByte (to::everyoneLossy (), 0.0f);
	// WriteVec3(MSG_BROADCAST, org);
	qc::WriteVec3 (to::everyoneLossy (), org);
	// WriteVec3(MSG_BROADCAST, trace_endpos);
	qc::WriteVec3 (to::everyoneLossy (), G->trace_endpos);
	// LightningParticles(org, trace_endpos);
	qc::LightningParticles (org, G->trace_endpos);
	// VR_LGWater_Zap(org, trace_endpos); // VR: an arc into water (at what wades there)
	qc::VR_LGWater_Zap (org, G->trace_endpos);
	// vec = normalize(self.enemy.origin - self.owner.origin);
	v0 = E (E (G->self)->enemy)->origin;
	vec = qbi::normalize (v0 - E (E (G->self)->owner)->origin);
	// dot = vec * self.owner.movedir;
	dot = qdot (vec, E (E (G->self)->owner)->movedir);
	// head = self;
	head = G->self.ofs ();
	// self = self.owner.owner;
	G->self = E (E (G->self)->owner)->owner;
	// dam = VR_WpnDmg(self, cvarh_vr_dmg_mjolnir_lightning, 80); // (self: the player now)
	dam = qc::VR_WpnDmg (G->self, G->cvarh_vr_dmg_mjolnir_lightning, 80.0f);
	// if(oldstate!=0)
	if (oldstate != 0.0f)
	{
		// dam = dam * (30 / 80);
		dam = dam * 0.375f;
	}
	// VR_Hit_Begin(QVR_HITKIND_SHOT, -1, trace_endpos, normalize(trace_endpos - org));
	qc::VR_Hit_Begin (G->AID_LAVA_NAILS_, -1.0f, G->trace_endpos, qbi::normalize (G->trace_endpos - org));
	// hit_weapon = "Mjolnir's lightning";
	G->hit_weapon = qstr::mjolnir_s_lightning;
	// if(dot>0.3)
	if (dot > 0.300000012f)
	{
		// HIP_HammerDamage(org, trace_endpos, self, dam);
		qc::HIP_HammerDamage (org, G->trace_endpos, G->self, dam);
		// else
		// HIP_HammerDamage(org, trace_endpos, self, dam*0.5);
	}
	else
	{
		qc::HIP_HammerDamage (org, G->trace_endpos, G->self, dam * 0.5f);
		// VR_Hit_End();
	}
	qc::VR_Hit_End ();
	// self = head;
	G->self = Ent (head);
	// self.nextthink = time + 0.2;
	game::self ().set (&qfields::nextthink, G->time + 0.200000003f);
	// };
}

// weapons.qc:1189
void HIP_SpawnMjolnirLightning (Ent self, Ent prev, Ent own, float dst)
{
	QCPP_VM ();
	const FnFrame frame (fnum::HIP_SpawnMjolnirLightning);
	int light;
	// light = spawn();
	light = bi::spawn ().ofs ();
	// light.delay = time + 0.8;
	Ent (light).set (&qfields::delay, G->time + 0.800000012f);
	// light.state = 0;
	Ent (light).set (&qfields::state, 0.0f);
	// light.lastvictim = prev;
	Ent (light).set (&qfields::lastvictim, prev);
	// light.distance = dst;
	Ent (light).set (&qfields::distance, dst);
	// light.owner = own;
	Ent (light).set (&qfields::owner, own);
	// VR_DamageCredit_Inherit(light, own); // (the chain's credit: its base's)
	qc::VR_DamageCredit_Inherit (Ent (light), own);
	// light.v_angle = self.angles;
	Ent (light).set (&qfields::v_angle, self->angles);
	// light.v_angle_x = 0;
	QSETF (light, fld::v_angle, 195532, 0.0f);
	// light.v_angle_z = 0;
	QSETF (light, fld::v_angle_z, 195534, 0.0f);
	// light.origin = own.origin;
	Ent (light).set (&qfields::origin, E (own)->origin);
	// light.think = HIP_LightningThink;
	Ent (light).set (&qfields::think, G->HIP_LightningThink);
	// light.nextthink = time;
	Ent (light).set (&qfields::nextthink, G->time);
	// };
}

// weapons.qc:1209
void HIP_SpawnMjolnirBase (Ent self, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::HIP_SpawnMjolnirBase);
	int light;
	// light = spawn();
	light = bi::spawn ().ofs ();
	// light.origin = trace_endpos;
	Ent (light).set (&qfields::origin, G->trace_endpos);
	// light.flags = 0;
	Ent (light).set (&qfields::flags, 0.0f);
	// light.owner = self;
	Ent (light).set (&qfields::owner, self);
	// VR_DamageCredit_FromHand(light, self, xHand);
	qc::VR_DamageCredit_FromHand (Ent (light), self, xHand);
	// light.struck_by_mjolnir = 1;
	Ent (light).set (&qfields::struck_by_mjolnir, 1.0f);
	// light.think = SUB_Remove;
	Ent (light).set (&qfields::think, G->SUB_Remove);
	// light.nextthink = time + 1;
	Ent (light).set (&qfields::nextthink, G->time + 1.0f);
	// sound(light, CHAN_AUTO, "hipweap/mjolslap.wav", 1, ATTN_NORM);
	qc::sound (Ent (light), G->cVR_OffHand, qstr::hipweap_mjolslap_wav, 1.0f, G->TRUE_);
	// sound(light, CHAN_WEAPON, "hipweap/mjolhit.wav", 1, ATTN_NORM);
	qc::sound (Ent (light), G->TRUE_, qstr::hipweap_mjolhit_wav, 1.0f, G->TRUE_);
	// makevectors(self.v_angle);
	bi::makevectors (self->v_angle);
	// light.movedir = v_forward;
	Ent (light).set (&qfields::movedir, G->v_forward);
	// HIP_SpawnMjolnirLightning(light, light, 350);
	qc::HIP_SpawnMjolnirLightning (self, Ent (light), Ent (light), 350.0f);
	// HIP_SpawnMjolnirLightning(light, light, 350);
	qc::HIP_SpawnMjolnirLightning (self, Ent (light), Ent (light), 350.0f);
	// HIP_SpawnMjolnirLightning(light, light, 350);
	qc::HIP_SpawnMjolnirLightning (self, Ent (light), Ent (light), 350.0f);
	// HIP_SpawnMjolnirLightning(light, light, 350);
	qc::HIP_SpawnMjolnirLightning (self, Ent (light), Ent (light), 350.0f);
	// };
}

// weapons.qc:1238
void HIP_FireMjolnirLightning (float xHand, glm::vec3 xAt)
{
	QCPP_VM ();
	const FnFrame frame (fnum::HIP_FireMjolnirLightning);
	float cells, t0;
	// if(cvar_hget(cvarh_vr_lg_water) && VR_LGWater_ShockAt(xHand, xAt, 15, IT_MJOLNIR))
	t0 = qbi::cvar_hget (G->cvarh_vr_lg_water);
	if (t0 != 0.0f)
	{
		F (OFS_RETURN) = qc::VR_LGWater_ShockAt (xHand, xAt, 15.0f, G->VR_HANDGUARD_MAIN_);
	}
	if (t0 && F (OFS_RETURN))
	{
		// return;
		return;
	}
	// if(self.waterlevel > 1)
	if (E (G->self)->waterlevel > 1.0f)
	{
		// cells = self.ammo_cells;
		cells = E (G->self)->ammo_cells;
		// self.ammo_cells = 0;
		game::self ().set (&qfields::ammo_cells, 0.0f);
		// discharged = 1;
		G->discharged = 1.0f;
		// VR_DamageCredit_FromHand(self, self, xHand); // (the discharge's inflictor: the player)
		qc::VR_DamageCredit_FromHand (G->self, G->self, xHand);
		// T_RadiusDamage(self, self, 35*cells, world);
		qc::T_RadiusDamage (G->self, G->self, 35.0f * cells, G->world);
		// discharged = 0;
		G->discharged = 0.0f;
		// W_SetCurrentAmmo();
		qc::W_SetCurrentAmmo (game::self ());
		// return;
		return;
	}
	// delAmmoOrClipAndUpdateCounter(xHand, AID_CELLS, 15);
	qc::delAmmoOrClipAndUpdateCounter (game::self (), xHand, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, 15.0f);
	// VR_LGWater_ZapBelow(xAt); // VR: struck just over water: its surface electrified
	qc::VR_LGWater_ZapBelow (xAt);
	// HIP_SpawnMjolnirBase(xHand);
	qc::HIP_SpawnMjolnirBase (game::self (), xHand);
	// };
}

// weapons.qc:1270
void VRMeleeHitAt (glm::vec3 xDir)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VRMeleeHitAt);
	// if(hit_kind == QVR_HITKIND_MELEE)
	if (G->hit_kind == G->TRUE_)
	{
		// VR_Hit_At(trace_endpos, xDir);
		qc::VR_Hit_At (G->trace_endpos, xDir);
	}
	// };
}

// weapons.qc:1281
float VRMeleeTraceHit (glm::vec3 xAt, float xAnything)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VRMeleeTraceHit);
	float t0, t1;
	// if(trace_fraction == 1.0 && trace_startsolid && trace_ent != world && trace_ent.takedamage)
	t0 = ((G->trace_fraction == 1.0f) && G->trace_startsolid) && (G->trace_ent != G->world);
	t1 = E (G->trace_ent)->takedamage;
	if (t0 && t1)
	{
		// trace_fraction = 0;
		G->trace_fraction = 0.0f;
		// trace_endpos = xAt;
		G->trace_endpos = xAt;
		// return TRUE;
		return G->TRUE_;
	}
	// return trace_fraction != 1.0 && (xAnything || trace_ent.takedamage);
	t0 = G->trace_fraction != 1.0f;
	if (QI (t0))
	{
		t1 = xAnything || E (G->trace_ent)->takedamage;
	}
	return t0 && t1;
}

// weapons.qc:1296
float VRDoMeleeAttackTracelineFor (Ent self, float xHand, float xRange, float xMuzzleRange)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VRDoMeleeAttackTracelineFor);
	float range, muzzleRange, passes, anything, t3, t8;
	glm::vec3 handPos, muzzlePos, dir;
	// if(VRHandsTracked(self) && self.ishuman)
	t3 = !(!(float)((int)self->vrbits0 & (int)G->QVR_VRBITS0_HANDSTRACKED_));
	if (t3 && self->ishuman)
	{
		// if(!VR_Blow_Contact(xHand))
		t3 = qc::VR_Blow_Contact (self, xHand);
		if (!QI (t3))
		{
			// return FALSE;
			return 0.0f;
		}
		// VRMeleeHitAt(v_forward);
		qc::VRMeleeHitAt (G->v_forward);
		// return TRUE;
		return G->TRUE_;
	}
	// float range = VRMeleeRange(xRange);
	range = qc::VRMeleeRange (self, xRange);
	// float muzzleRange = VRMeleeRange(xRange + xMuzzleRange);
	muzzleRange = qc::VRMeleeRange (self, xRange + xMuzzleRange);
	// vector handPos = VRGetHandPos(xHand);
	handPos = (self->handpos * float (xHand != G->cVR_OffHand)) + (self->offhandpos * float (xHand == G->cVR_OffHand));
	// vector muzzlePos = VRGetMuzzlePos(xHand);
	muzzlePos = (self->muzzlepos * float (xHand != G->cVR_OffHand)) +
	            (self->offmuzzlepos * float (xHand == G->cVR_OffHand));
	// vector dir = normalize(VRGetHandVel(xHand));
	dir = qbi::normalize (
	    (self->handvel * float (xHand != G->cVR_OffHand)) + (self->offhandvel * float (xHand == G->cVR_OffHand)));
	// if(dir == '0 0 0')
	if (qveq (dir, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		// makevectors(VRGetHandRot(xHand));
		bi::makevectors (
		    (self->handrot * float (xHand != G->cVR_OffHand)) + (self->offhandrot * float (xHand == G->cVR_OffHand)));
		// dir = v_forward;
		dir = G->v_forward;
	}
	// float passes = 2;
	passes = 2.0f;
	// if(dir_z < -0.35)
	if (dir.z < -0.349999994f)
	{
		// passes = 1;
		passes = 1.0f;
	}
	// for(float anything = 0; anything < passes; ++anything)
	anything = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(anything < passes))
			break;
		// traceline(handPos - dir * 6, handPos + dir * range, MOVE_HITMODEL_MELEE, self);
		bi::traceline (handPos - (dir * 6.0f), handPos + (dir * range), G->MOVE_HITMODEL_MELEE_, self);
		// if(VRMeleeTraceHit(handPos, anything))
		t8 = qc::VRMeleeTraceHit (handPos, anything) != 0.0f;
		if (QI (t8))
		{
			// v_forward = dir;
			G->v_forward = dir;
			// VRMeleeHitAt(dir);
			qc::VRMeleeHitAt (dir);
			// return TRUE;
			return G->TRUE_;
		}
		// traceline(muzzlePos - dir * 6, muzzlePos + dir * muzzleRange, MOVE_HITMODEL_MELEE, self);
		bi::traceline (muzzlePos - (dir * 6.0f), muzzlePos + (dir * muzzleRange), G->MOVE_HITMODEL_MELEE_, self);
		// if(VRMeleeTraceHit(muzzlePos, anything))
		t8 = qc::VRMeleeTraceHit (muzzlePos, anything) != 0.0f;
		if (QI (t8))
		{
			// v_forward = dir;
			G->v_forward = dir;
			// VRMeleeHitAt(dir);
			qc::VRMeleeHitAt (dir);
			// return TRUE;
			return G->TRUE_;
		}
		// }
		anything = anything + 1.0f;
	}
	// v_forward = dir;
	G->v_forward = dir;
	// return FALSE;
	return 0.0f;
}

// weapons.qc:1351
void HIP_FireMjolnir (float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::HIP_FireMjolnir);
	float t9 = F (77514); // (read before written on a path: the VM's slot)
	float xdmg, t0, t4, t5, t11, t14, t15;
	int victim;
	glm::vec3 org;
	// float xdmg = VRMeleeDmg(xHand, cvar_hget(cvarh_vr_dmg_mjolnir));
	F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_dmg_mjolnir);
	xdmg = qc::VRMeleeDmg (game::self (), xHand, F (OFS_RETURN));
	// if(!VRDoMeleeAttackTracelineFor(xHand, 22, 12))
	t0 = qc::VRDoMeleeAttackTracelineFor (game::self (), xHand, 22.0f, 12.0f);
	if (!QI (t0))
	{
		// return;
		return;
	}
	// vector org = trace_endpos - v_forward*4;
	org = G->trace_endpos - (G->v_forward * 4.0f);
	// if(trace_ent.takedamage)
	if (E (G->trace_ent)->takedamage != 0.0f)
	{
		// VRMeleeHapticByHand(xHand);
		qc::VRMeleeHapticByHand (game::self (), xHand);
		// if(time >= VRGetAttackFinished(xHand) && self.ammo_cells >= 15)
		t5 = E (G->self)->offhand_attack_finished * (xHand == G->cVR_OffHand);
		t4 = G->time >= ((E (G->self)->attack_finished * (xHand != G->cVR_OffHand)) + t5);
		if (QI (t4))
		{
			t5 = E (G->self)->ammo_cells >= 15.0f;
		}
		if (t4 && t5)
		{
			// HIP_FireMjolnirLightning(xHand, org);
			qc::HIP_FireMjolnirLightning (xHand, org);
			// VRSetAttackFinished(xHand, time + 0.5);
			qc::VRSetAttackFinished (game::self (), xHand, G->time + 0.5f);
		}
		// if(trace_ent.classname == "monster_zombie")
		if (QCPP_SEQ (E (G->trace_ent)->classname, qstr::monster_zombie))
		{
			// xdmg *= 1.25;
			xdmg = xdmg * 1.25f;
		}
		// trace_ent.axhitme = 1;
		G->trace_ent.set (&qfields::axhitme, 1.0f);
		// entity victim = trace_ent; // (T_Damage may trace: an explosive box blowing up)
		victim = G->trace_ent.ofs ();
		// VR_HitBlood(trace_ent, org, v_forward, xdmg);
		qc::VR_HitBlood (G->trace_ent, org, G->v_forward, xdmg);
		// T_Damage_VRMelee (trace_ent, self, self, xdmg);
		qc::T_Damage_VRMelee (G->trace_ent, G->self, G->self, xdmg);
		// if((vr_melee_blunt || VR_Hit_Metal(victim)) && VRGetMeleeHitSoundPlayed(xHand) == FALSE)
		if (!(G->vr_melee_blunt != 0.0f))
		{
			F (OFS_RETURN) = qc::VR_Hit_Metal (Ent (victim));
		}
		t4 = G->vr_melee_blunt || F (OFS_RETURN);
		if (QI (t4))
		{
			t9 = ((E (G->self)->melee_hit_sound_played * (xHand != G->cVR_OffHand)) +
			      (E (G->self)->offhand_melee_hit_sound_played * (xHand == G->cVR_OffHand))) == G->cVR_OffHand;
		}
		if (t4 && t9)
		{
			// VR_SoundVaried(self, VRGetGunChannel(xHand), VR_Melee_HitSoundOn(victim, "", FALSE), 1, ATTN_NORM); // the head's hit has none
			t11 = (xHand != G->cVR_OffHand) + (G->AID_LAVA_NAILS_ * (xHand == G->cVR_OffHand));
			I (OFS_RETURN) = qc::VR_Melee_HitSoundOn (game::self (), Ent (victim), qstr::empty, G->cVR_OffHand).id ();
			qc::VR_SoundVaried (G->self, t11, Str (QI (F (OFS_RETURN))), 1.0f, G->TRUE_);
		}
		// VRSetMeleeHitSoundPlayed(xHand, TRUE);
		qc::VRSetMeleeHitSoundPlayed (game::self (), xHand, G->TRUE_);
		// };
		return;
	}
	// if(trace_fraction != 1.0)
	if (G->trace_fraction != 1.0f)
	{
		// VR_Melee_WallMark(xHand, xdmg, TRUE); // a hammer's dent (vr_decal_melee)
		qc::VR_Melee_WallMark (game::self (), xHand, xdmg, G->TRUE_);
		// if(time >= VRGetAttackFinished(xHand) && self.ammo_cells >= 15)
		t15 = E (G->self)->offhand_attack_finished * (xHand == G->cVR_OffHand);
		t14 = G->time >= ((E (G->self)->attack_finished * (xHand != G->cVR_OffHand)) + t15);
		if (QI (t14))
		{
			t15 = E (G->self)->ammo_cells >= 15.0f;
		}
		if (t14 && t15)
		{
			// HIP_FireMjolnirLightning(xHand, org);
			qc::HIP_FireMjolnirLightning (xHand, org);
			// VRSetAttackFinished(xHand, time + 0.5);
			qc::VRSetAttackFinished (game::self (), xHand, G->time + 0.5f);
		}
		// if(VRGetMeleeHitSoundPlayed(xHand) == FALSE)
		if (!(((E (G->self)->melee_hit_sound_played * (xHand != G->cVR_OffHand)) +
		       (E (G->self)->offhand_melee_hit_sound_played * (xHand == G->cVR_OffHand))) == G->cVR_OffHand))
		{
			return;
		}
		// VRMeleeHapticByHand(xHand);
		qc::VRMeleeHapticByHand (game::self (), xHand);
		// sound(self, VRGetGunChannel(xHand), "hipweap/mjoltink.wav", 1, ATTN_NORM);
		qc::sound (G->self,
		           (xHand != G->cVR_OffHand) + (G->AID_LAVA_NAILS_ * (xHand == G->cVR_OffHand)),
		           qstr::hipweap_mjoltink_wav,
		           1.0f,
		           G->TRUE_);
		// BroadcastGunshotEffect(org);
		qc::BroadcastGunshotEffect (org);
		// VRSetMeleeHitSoundPlayed(xHand, TRUE);
		qc::VRSetMeleeHitSoundPlayed (game::self (), xHand, G->TRUE_);
		// };
		return;
	}
	// if(VRGetMeleeHitSoundPlayed(xHand) == FALSE)
	if (((E (G->self)->melee_hit_sound_played * (xHand != G->cVR_OffHand)) +
	     (E (G->self)->offhand_melee_hit_sound_played * (xHand == G->cVR_OffHand))) == G->cVR_OffHand)
	{
		// VRMeleeHapticByHand(xHand);
		qc::VRMeleeHapticByHand (game::self (), xHand);
		// VR_SoundVaried(self, VRGetGunChannel(xHand), "knight/sword1.wav", 1, ATTN_NORM);
		qc::VR_SoundVaried (G->self,
		                    (xHand != G->cVR_OffHand) + (G->AID_LAVA_NAILS_ * (xHand == G->cVR_OffHand)),
		                    qstr::knight_sword1_wav,
		                    1.0f,
		                    G->TRUE_);
		// VRSetMeleeHitSoundPlayed(xHand, TRUE);
		qc::VRSetMeleeHitSoundPlayed (game::self (), xHand, G->TRUE_);
	}
	// };
}

// weapons.qc:1420
void W_Precache ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::W_Precache);
	bool t0;
	// precache_sound("weapons/r_exp3.wav");    // new rocket explosion
	bi::precache_sound (qstr::weapons_r_exp3_wav);
	// precache_sound("weapons/rocket1i.wav");    // spike gun
	bi::precache_sound (qstr::weapons_rocket1i_wav);
	// precache_sound("weapons/sgun1.wav");
	bi::precache_sound (qstr::weapons_sgun1_wav);
	// precache_sound("weapons/guncock.wav");    // player shotgun
	bi::precache_sound (qstr::weapons_guncock_wav);
	// precache_sound("weapons/ric1.wav");    // ricochet (used in c code)
	bi::precache_sound (qstr::weapons_ric1_wav);
	// precache_sound("weapons/ric2.wav");    // ricochet (used in c code)
	bi::precache_sound (qstr::weapons_ric2_wav);
	// precache_sound("weapons/ric3.wav");    // ricochet (used in c code)
	bi::precache_sound (qstr::weapons_ric3_wav);
	// precache_sound("weapons/spike2.wav");    // super spikes
	bi::precache_sound (qstr::weapons_spike2_wav);
	// precache_sound("weapons/tink1.wav");    // spikes tink (used in c code)
	bi::precache_sound (qstr::weapons_tink1_wav);
	// precache_sound("weapons/grenade.wav");    // grenade launcher
	bi::precache_sound (qstr::weapons_grenade_wav);
	// precache_sound("weapons/bounce.wav");        // grenade bounce
	bi::precache_sound (qstr::weapons_bounce_wav);
	// precache_sound("weapons/shotgn2.wav");    // super shotgun
	bi::precache_sound (qstr::weapons_shotgn2_wav);
	// precache_sound("knight/sword1.wav");    // gun melee
	bi::precache_sound (qstr::knight_sword1_wav);
	// precache_sound("enforcer/enfstop.wav");   // laser cannon
	bi::precache_sound (qstr::enforcer_enfstop_wav);
	// precache_sound("hipweap/laserg.wav");   // laser cannon
	bi::precache_sound (qstr::hipweap_laserg_wav);
	// precache_sound("hipweap/laserric.wav");   // laser cannon ricochet
	bi::precache_sound (qstr::hipweap_laserric_wav);
	// precache_sound("hipweap/proxwarn.wav");   // proximity bomb
	bi::precache_sound (qstr::hipweap_proxwarn_wav);
	// precache_sound("hipweap/proxbomb.wav");   // proximity bomb
	bi::precache_sound (qstr::hipweap_proxbomb_wav);
	// precache_sound("hipweap/mjolhit.wav");   // mjolnir
	bi::precache_sound (qstr::hipweap_mjolhit_wav);
	// precache_sound("hipweap/mjolslap.wav");   // mjolnir
	bi::precache_sound (qstr::hipweap_mjolslap_wav);
	// precache_sound("hipweap/mjoltink.wav");   // mjolnir
	bi::precache_sound (qstr::hipweap_mjoltink_wav);
	// precache_sound("weapons/chain1.wav");
	bi::precache_sound (qstr::weapons_chain1_wav);
	// precache_sound("pendulum/hit.wav");
	bi::precache_sound (qstr::pendulum_hit_wav);
	// precache_sound("vr/grapple_reel.wav"); // the reel winding in (vr_grapple.qc)
	bi::precache_sound (qstr::vr_grapple_reel_wav);
	// precache_sound("vr/grapple_unreel.wav"); // the unreel paying out (vr_grapple.qc)
	bi::precache_sound (qstr::vr_grapple_unreel_wav);
	// precache_sound("vr/grapple_taut.wav"); // the rope snapping taut
	bi::precache_sound (qstr::vr_grapple_taut_wav);
	// if(VR_Has("sound/lavagun/snail.wav")) { precache_sound("lavagun/snail.wav"); } // lava nail gun cooldown
	t0 = qc::VR_Has (qstr::sound_lavagun_snail_wav) != 0.0f;
	if (t0)
	{
		bi::precache_sound (qstr::lavagun_snail_wav);
	}
	// precache_sound("knight/sword1.wav");
	bi::precache_sound (qstr::knight_sword1_wav);
	// precache_sound("knight/sword2.wav");
	bi::precache_sound (qstr::knight_sword2_wav);
	// precache_sound("weapons/holster0.wav");
	bi::precache_sound (qstr::weapons_holster0_wav);
	// precache_sound("weapons/holster1.wav");
	bi::precache_sound (qstr::weapons_holster1_wav);
	// precache_sound("vr/flashlight_attach.wav"); // (a magnetic holster bound, unbound: vr_magholster.qc)
	bi::precache_sound (qstr::vr_flashlight_attach_wav);
	// precache_sound("vr/flashlight_detach.wav");
	bi::precache_sound (qstr::vr_flashlight_detach_wav);
	// precache_sound("vr/magholster_zip.wav"); // (a bound weapon reeled home, drawn: vr_magholster.qc)
	bi::precache_sound (qstr::vr_magholster_zip_wav);
	// precache_sound("vr/magholster_draw.wav");
	bi::precache_sound (qstr::vr_magholster_draw_wav);
	// precache_sound("vr/blade_sizzle.wav"); // incandescent blades (vr_hotblade.qc)
	bi::precache_sound (qstr::vr_blade_sizzle_wav);
	// precache_sound("vr/blade_hot.wav");
	bi::precache_sound (qstr::vr_blade_hot_wav);
	// precache_sound("vr/blade_quench.wav");
	bi::precache_sound (qstr::vr_blade_quench_wav);
	// };
}

// weapons.qc:1472
void W_FireAxe (float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::W_FireAxe);
	float xdmg, zombie_dist, bleed, blowWas, t0, t8;
	int zombie, victim;
	glm::vec3 org;
	// bleed = FALSE;
	bleed = G->cVR_OffHand;
	// xdmg = VRMeleeDmg(xHand, cvar_hget(cvarh_vr_dmg_axe) * AD_AxeScale(xHand)); // AD support: the Shadow Axe (vr_ad_bridge.qc)
	t0 = qbi::cvar_hget (G->cvarh_vr_dmg_axe);
	t0 = t0 * qc::AD_AxeScale (xHand);
	xdmg = qc::VRMeleeDmg (game::self (), xHand, t0);
	// if(VR_GameUtil_EnableHoneyExtensions())
	t0 = qc::VR_GameUtil_EnableHoneyExtensions () != 0.0f;
	if (QI (t0))
	{
		// zombie = find(world, wad, ZOMBIE_ONGROUND);
		zombie = bi::find (G->world, fld::wad, Str (G->ZOMBIE_ONGROUND_)).ofs ();
		// while(zombie)
		for (;;)
		{
			frame.loop ();
			if (!zombie)
				break;
			// if(zombie.classname == "monster_zombie")
			if (QCPP_SEQ (E (zombie)->classname, qstr::monster_zombie))
			{
				// zombie_dist = vlen(self.origin  - zombie.origin);
				zombie_dist = qbi::vlen (E (G->self)->origin - E (zombie)->origin);
				// if(zombie_dist <= 64)
				if (zombie_dist <= 64.0f)
				{
					// if(infront(zombie))
					t0 = qc::infront (game::self (), Ent (zombie)) != 0.0f;
					if (QI (t0))
					{
						// zombie.wad = "";
						Ent (zombie).set (&qfields::wad, qstr::empty);
						// SpawnBloodSplash(zombie.origin, 20);
						qc::SpawnBloodSplash (E (zombie)->origin, 20.0f);
						// zombie.health = 0;
						Ent (zombie).set (&qfields::health, 0.0f);
						// Killed(zombie, self);
						qc::Killed (Ent (zombie), G->self);
						// bleed = TRUE;
						bleed = G->TRUE_;
					}
					// zombie = find(zombie, wad, ZOMBIE_ONGROUND);
				}
			}
			zombie = bi::find (Ent (zombie), fld::wad, Str (G->ZOMBIE_ONGROUND_)).ofs ();
		}
		// }
	}
	// if(!VRDoMeleeAttackTracelineFor(xHand, 22, 13))
	t0 = qc::VRDoMeleeAttackTracelineFor (game::self (), xHand, 22.0f, 13.0f);
	if (!QI (t0))
	{
		// return;
		return;
	}
	// org = trace_endpos - v_forward*4;
	org = G->trace_endpos - (G->v_forward * 4.0f);
	// if(trace_ent.takedamage)
	if (E (G->trace_ent)->takedamage != 0.0f)
	{
		// trace_ent.axhitme = 1;
		G->trace_ent.set (&qfields::axhitme, 1.0f);
		// AD_AxeMark(xHand, trace_ent); // AD support: the Shadow Axe's mark, for AD's monsters (vr_ad_bridge.qc)
		qc::AD_AxeMark (xHand, G->trace_ent);
		// entity victim = trace_ent; // (T_Damage may trace: an explosive box blowing up)
		victim = G->trace_ent.ofs ();
		// VR_DamageCredit_SetWeapon(self, WID_AXE);
		qc::VR_DamageCredit_SetWeapon (G->self, 2.0f);
		// float blowWas = vr_melee_blowhand;
		blowWas = G->vr_melee_blowhand;
		// if(!blowWas && (victim.flags & FL_CLIENT) && VR_HandLinesKept(self))
		if ((!blowWas && (float)((int)E (victim)->flags & (int)G->FL_CLIENT_)) && qc::VR_HandLinesKept (G->self))
		{
			// vr_melee_blowhand = xHand + 1;
			G->vr_melee_blowhand = xHand + 1.0f;
		}
		// if(T_Damage_VRMelee(trace_ent, self, self, xdmg))
		t0 = qc::T_Damage_VRMelee (G->trace_ent, G->self, G->self, xdmg) != 0.0f;
		if (QI (t0))
		{
			// VR_HitBloodSplash(victim, org, xdmg);
			qc::VR_HitBloodSplash (Ent (victim), org, xdmg);
			// bleed = TRUE;
			bleed = G->TRUE_;
		}
		// vr_melee_blowhand = blowWas;
		G->vr_melee_blowhand = blowWas;
		// if(VRGetMeleeHitSoundPlayed(xHand) == FALSE)
		if (((E (G->self)->melee_hit_sound_played * (xHand != G->cVR_OffHand)) +
		     (E (G->self)->offhand_melee_hit_sound_played * (xHand == G->cVR_OffHand))) == G->cVR_OffHand)
		{
			// VRMeleeHapticByHand(xHand);
			qc::VRMeleeHapticByHand (game::self (), xHand);
			// VR_SoundVaried(self, VRGetHandChannel(xHand), VR_Melee_HitSoundOn(victim, "fisthit.wav", TRUE), 1.0, ATTN_NORM);
			t8 = (G->FL_CLIENT_ * (xHand != G->cVR_OffHand)) + (G->QVR_HS_RIGHT_UPPER_HOLSTER_ * (xHand == G->cVR_OffHand));
			I (OFS_RETURN) = qc::VR_Melee_HitSoundOn (game::self (), Ent (victim), qstr::fisthit_wav, G->TRUE_).id ();
			qc::VR_SoundVaried (G->self, t8, Str (QI (F (OFS_RETURN))), 1.0f, G->TRUE_);
			// VR_Blunt_HitLayer(self, VRGetHandChannel(xHand), victim);
			qc::VR_Blunt_HitLayer (G->self,
			                       (G->FL_CLIENT_ * (xHand != G->cVR_OffHand)) +
			                           (G->QVR_HS_RIGHT_UPPER_HOLSTER_ * (xHand == G->cVR_OffHand)),
			                       Ent (victim));
			// VRSetMeleeHitSoundPlayed(xHand, TRUE);
			qc::VRSetMeleeHitSoundPlayed (game::self (), xHand, G->TRUE_);
		}
		// if(!bleed)
	}
	if (!QI (bleed))
	{
		// VR_Melee_WallMark(xHand, xdmg, FALSE); // its head's chop, its handle's dent (vr_decal_melee)
		qc::VR_Melee_WallMark (game::self (), xHand, xdmg, G->cVR_OffHand);
		// if(VRGetMeleeHitSoundPlayed(xHand) == FALSE)
		if (((E (G->self)->melee_hit_sound_played * (xHand != G->cVR_OffHand)) +
		     (E (G->self)->offhand_melee_hit_sound_played * (xHand == G->cVR_OffHand))) == G->cVR_OffHand)
		{
			// VRMeleeHapticByHand(xHand);
			qc::VRMeleeHapticByHand (game::self (), xHand);
			// VR_SoundVaried(self, VRGetHandChannel(xHand), "player/axhit2.wav", 1, ATTN_NORM);
			qc::VR_SoundVaried (G->self,
			                    (G->FL_CLIENT_ * (xHand != G->cVR_OffHand)) +
			                        (G->QVR_HS_RIGHT_UPPER_HOLSTER_ * (xHand == G->cVR_OffHand)),
			                    qstr::player_axhit2_wav,
			                    1.0f,
			                    G->TRUE_);
			// VRSetMeleeHitSoundPlayed(xHand, TRUE);
			qc::VRSetMeleeHitSoundPlayed (game::self (), xHand, G->TRUE_);
		}
		// BroadcastGunshotEffect(org);
		qc::BroadcastGunshotEffect (org);
	}
	// };
}

// weapons.qc:1576
void W_GunMelee (float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::W_GunMelee);
	float xdmg, t0, t8;
	int victim;
	glm::vec3 org;
	// xdmg = VRMeleeDmg(xHand, cvar_hget(cvarh_vr_dmg_gun_bash));
	xdmg = qc::VRMeleeDmg (game::self (), xHand, qbi::cvar_hget (G->cvarh_vr_dmg_gun_bash));
	// if(!VRDoMeleeAttackTracelineFor(xHand, 22, 12))
	t0 = qc::VRDoMeleeAttackTracelineFor (game::self (), xHand, 22.0f, 12.0f);
	if (!QI (t0))
	{
		// return;
		return;
	}
	// org = trace_endpos - v_forward*4;
	org = G->trace_endpos - (G->v_forward * 4.0f);
	// if(trace_ent.takedamage)
	if (E (G->trace_ent)->takedamage != 0.0f)
	{
		// trace_ent.axhitme = 1;
		G->trace_ent.set (&qfields::axhitme, 1.0f);
		// entity victim = trace_ent; // (T_Damage may trace: an explosive box blowing up)
		victim = G->trace_ent.ofs ();
		const bool wallBlow = qc::VR_Melee_WallSound (xHand, true); // (wallsound; before the damage: it may trace)
		// VR_HitBloodSplash(trace_ent, org, xdmg);
		qc::VR_HitBloodSplash (G->trace_ent, org, xdmg);
		// T_Damage_VRMelee (trace_ent, self, self, xdmg);
		qc::T_Damage_VRMelee (G->trace_ent, G->self, G->self, xdmg);
		// if(VRGetMeleeHitSoundPlayed(xHand) == FALSE)
		if (!(((E (G->self)->melee_hit_sound_played * (xHand != G->cVR_OffHand)) +
		       (E (G->self)->offhand_melee_hit_sound_played * (xHand == G->cVR_OffHand))) == G->cVR_OffHand))
		{
			return;
		}
		// VRMeleeHapticByHand(xHand);
		qc::VRMeleeHapticByHand (game::self (), xHand);
		if (wallBlow)
		{
			qc::VRSetMeleeHitSoundPlayed (game::self (), xHand, G->TRUE_);
			return;
		}
		// VR_SoundVaried(self, VRGetHandChannel(xHand), VR_Melee_HitSoundOn(victim, "fisthit.wav", FALSE), 1.0, ATTN_NORM);
		t8 = (G->FL_CLIENT_ * (xHand != G->cVR_OffHand)) + (G->QVR_HS_RIGHT_UPPER_HOLSTER_ * (xHand == G->cVR_OffHand));
		I (OFS_RETURN) = qc::VR_Melee_HitSoundOn (game::self (), Ent (victim), qstr::fisthit_wav, G->cVR_OffHand).id ();
		qc::VR_SoundVaried (G->self, t8, Str (QI (F (OFS_RETURN))), 1.0f, G->TRUE_);
		// VR_Blunt_HitLayer(self, VRGetHandChannel(xHand), victim);
		qc::VR_Blunt_HitLayer (G->self,
		                       (G->FL_CLIENT_ * (xHand != G->cVR_OffHand)) +
		                           (G->QVR_HS_RIGHT_UPPER_HOLSTER_ * (xHand == G->cVR_OffHand)),
		                       Ent (victim));
		// VRSetMeleeHitSoundPlayed(xHand, TRUE);
		qc::VRSetMeleeHitSoundPlayed (game::self (), xHand, G->TRUE_);
		// };
		return;
	}
	// VR_Melee_WallMark(xHand, xdmg, TRUE); // a gun's dent (vr_decal_melee)
	qc::VR_Melee_WallMark (game::self (), xHand, xdmg, G->TRUE_);
	// if(VRGetMeleeHitSoundPlayed(xHand) == FALSE)
	if (((E (G->self)->melee_hit_sound_played * (xHand != G->cVR_OffHand)) +
	     (E (G->self)->offhand_melee_hit_sound_played * (xHand == G->cVR_OffHand))) == G->cVR_OffHand)
	{
		// VRMeleeHapticByHand(xHand);
		qc::VRMeleeHapticByHand (game::self (), xHand);
		// VR_SoundVaried(self, VRGetHandChannel(xHand), "player/axhit2.wav", 1, ATTN_NORM);
		if (!qc::VR_Melee_WallSound (xHand, true)) // (wallsound)
		{
			qc::VR_SoundVaried (G->self,
			                    (G->FL_CLIENT_ * (xHand != G->cVR_OffHand)) +
			                        (G->QVR_HS_RIGHT_UPPER_HOLSTER_ * (xHand == G->cVR_OffHand)),
			                    qstr::player_axhit2_wav,
			                    1.0f,
			                    G->TRUE_);
		}
		// VRSetMeleeHitSoundPlayed(xHand, TRUE);
		qc::VRSetMeleeHitSoundPlayed (game::self (), xHand, G->TRUE_);
	}
	// BroadcastGunshotEffect(org);
	qc::BroadcastGunshotEffect (org);
	// };
}

// weapons.qc:1631
void W_SwordMelee (float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::W_SwordMelee);
	float xdmg, kind, both, ternary, t0, t4, t7, t19, t26, t27;
	int victim;
	glm::vec3 org;
	// float xdmg = VRMeleeDmg(xHand, 20) * cvar_hget(cvarh_vr_sword_damage_mult);
	F (OFS_RETURN) = qc::VRMeleeDmg (game::self (), xHand, 20.0f);
	t0 = F (OFS_RETURN);
	xdmg = t0 * qbi::cvar_hget (G->cvarh_vr_sword_damage_mult);
	// float kind = VR_ADMelee_Kind(VRGetWeaponFlags(xHand));
	kind = qc::VR_ADMelee_Kind (
	    (E (G->self)->weaponflags * (xHand != G->cVR_OffHand)) + (E (G->self)->weaponflags2 * (xHand == G->cVR_OffHand)));
	// if(VR_ADMelee_Flail(kind))
	t4 = qc::VR_ADMelee_Flail (kind) != 0.0f;
	if (QI (t4))
	{
		// xdmg = vr_flail_damage; // (its head's blow: VR_Flail_Hit)
		xdmg = G->vr_flail_damage;
		// else if(VR_ADMelee_Heavy(kind))
	}
	else
	{
		t4 = qc::VR_ADMelee_Heavy (kind) != 0.0f;
		if (QI (t4))
		{
			// float both = VRGet2HAiming(self) && VRIsHandEmpty(self, VRGetOtherHand(xHand));
			t7 = !(!(float)((int)E (G->self)->vrbits0 & (int)G->FL_MONSTER_));
			if (t7 != 0.0f)
			{
				F (OFS_RETURN) = qc::VRIsHandEmpty (G->self,
				                                    (G->cVR_OffHand * (xHand != G->cVR_OffHand)) + (xHand == G->cVR_OffHand));
			}
			both = t7 && F (OFS_RETURN);
			// xdmg = xdmg * cvar_hget(cvarh_vr_admelee_heavy_damage) * (both ? 1 : cvar_hget(cvarh_vr_admelee_heavy_1h));
			t7 = xdmg * qbi::cvar_hget (G->cvarh_vr_admelee_heavy_damage);
			if (both != 0.0f)
			{
				ternary = 1.0f;
			}
			else
			{
				ternary = qbi::cvar_hget (G->cvarh_vr_admelee_heavy_1h);
			}
			xdmg = t7 * ternary;
			// else if(kind == VR_SWORDKIND_DAGGER)
		}
		else if (kind == G->IID_EMPATHY_SHIELDS_)
		{
			// xdmg = xdmg * VR_SwordKind_DamageMult(VRGetWeaponFlags(xHand)); // (Quake VR's dagger: vr_dagger_damage)
			xdmg = xdmg * qc::VR_SwordKind_DamageMult ((E (G->self)->weaponflags * (xHand != G->cVR_OffHand)) +
			                                           (E (G->self)->weaponflags2 * (xHand == G->cVR_OffHand)));
			// else if(kind)
		}
		else if (kind != 0.0f)
		{
			// xdmg = xdmg * cvar_hget(cvarh_vr_admelee_sword_damage);
			xdmg = xdmg * qbi::cvar_hget (G->cvarh_vr_admelee_sword_damage);
			// else if(VRHasBit(VRGetWeaponFlags(xHand), QVR_WPNFLAG_USE_SECONDARY_AMMO))
		}
		else if (!((!(float)((int)((E (G->self)->weaponflags * (xHand != G->cVR_OffHand)) +
		                           (E (G->self)->weaponflags2 * (xHand == G->cVR_OffHand))) &
		                     (int)1.0f)) != 0.0f))
		{
			// xdmg = xdmg * 1.25;
			xdmg = xdmg * 1.25f;
		}
		// if(!VRDoMeleeAttackTracelineFor(xHand, 22, 30))
	}
	t19 = qc::VRDoMeleeAttackTracelineFor (game::self (), xHand, 22.0f, 30.0f);
	if (!QI (t19))
	{
		// return;
		return;
	}
	// vector org = trace_endpos - v_forward * 4;
	org = G->trace_endpos - (G->v_forward * 4.0f);
	// if(trace_ent.takedamage)
	if (E (G->trace_ent)->takedamage != 0.0f)
	{
		// trace_ent.axhitme = 1;
		G->trace_ent.set (&qfields::axhitme, 1.0f);
		// entity victim = trace_ent; // (T_Damage may trace: an explosive box blowing up)
		victim = G->trace_ent.ofs ();
		// VR_DamageCredit_SetWeapon(self, WID_SWORD);
		qc::VR_DamageCredit_SetWeapon (G->self, 13.0f);
		// if(T_Damage_VRMelee(trace_ent, self, self, xdmg))
		t19 = qc::T_Damage_VRMelee (G->trace_ent, G->self, G->self, xdmg) != 0.0f;
		if (QI (t19))
		{
			// VR_HitBloodSplash(victim, org, xdmg);
			qc::VR_HitBloodSplash (Ent (victim), org, xdmg);
		}
		// if(VRGetMeleeHitSoundPlayed(xHand) == FALSE)
		if (((E (G->self)->melee_hit_sound_played * (xHand != G->cVR_OffHand)) +
		     (E (G->self)->offhand_melee_hit_sound_played * (xHand == G->cVR_OffHand))) == G->cVR_OffHand)
		{
			// VRMeleeHapticByHand(xHand);
			qc::VRMeleeHapticByHand (game::self (), xHand);
			// VR_SoundVaried(self, VRGetHandChannel(xHand), VR_Melee_HitSoundOn(victim, "knight/sword2.wav", TRUE), 1.0, ATTN_NORM);
			t27 = (G->FL_CLIENT_ * (xHand != G->cVR_OffHand)) +
			      (G->QVR_HS_RIGHT_UPPER_HOLSTER_ * (xHand == G->cVR_OffHand));
			I (OFS_RETURN) = qc::VR_Melee_HitSoundOn (game::self (), Ent (victim), qstr::knight_sword2_wav, G->TRUE_).id ();
			qc::VR_SoundVaried (G->self, t27, Str (QI (F (OFS_RETURN))), 1.0f, G->TRUE_);
			// if(VR_ADMelee_Blunt(kind) || VR_ADMelee_Flail(kind))
			t26 = qc::VR_ADMelee_Blunt (kind);
			if (!(t26 != 0.0f))
			{
				F (OFS_RETURN) = qc::VR_ADMelee_Flail (kind);
			}
			if (t26 || F (OFS_RETURN))
			{
				// VR_Blunt_HitLayer(self, VRGetHandChannel(xHand), victim); // (a hammer's, a mace's weight: the chainsaw's)
				qc::VR_Blunt_HitLayer (G->self,
				                       (G->FL_CLIENT_ * (xHand != G->cVR_OffHand)) +
				                           (G->QVR_HS_RIGHT_UPPER_HOLSTER_ * (xHand == G->cVR_OffHand)),
				                       Ent (victim));
			}
			// VRSetMeleeHitSoundPlayed(xHand, TRUE);
			qc::VRSetMeleeHitSoundPlayed (game::self (), xHand, G->TRUE_);
		}
		// return;
		return;
	}
	// VR_Melee_WallMark(xHand, xdmg, FALSE);
	qc::VR_Melee_WallMark (game::self (), xHand, xdmg, G->cVR_OffHand);
	// if(VRGetMeleeHitSoundPlayed(xHand) == FALSE)
	if (((E (G->self)->melee_hit_sound_played * (xHand != G->cVR_OffHand)) +
	     (E (G->self)->offhand_melee_hit_sound_played * (xHand == G->cVR_OffHand))) == G->cVR_OffHand)
	{
		// VRMeleeHapticByHand(xHand);
		qc::VRMeleeHapticByHand (game::self (), xHand);
		// VR_SoundVaried(self, VRGetHandChannel(xHand), "player/axhit2.wav", 1, ATTN_NORM);
		qc::VR_SoundVaried (G->self,
		                    (G->FL_CLIENT_ * (xHand != G->cVR_OffHand)) +
		                        (G->QVR_HS_RIGHT_UPPER_HOLSTER_ * (xHand == G->cVR_OffHand)),
		                    qstr::player_axhit2_wav,
		                    1.0f,
		                    G->TRUE_);
		// VRSetMeleeHitSoundPlayed(xHand, TRUE);
		qc::VRSetMeleeHitSoundPlayed (game::self (), xHand, G->TRUE_);
	}
	// particle2(org, trace_plane_normal * 60, QVR_PARTICLE_PRESET_SPARKS, 8);
	bi::particle2 (org, G->trace_plane_normal * 60.0f, G->AID_LAVA_NAILS_, 8.0f);
	// };
}

// weapons.qc:1699
void W_ChainsawMelee (float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::W_ChainsawMelee);
	float xdmg, hurt, t0, t4, t5, t12;
	int victim;
	glm::vec3 org;
	// float xdmg = VRMeleeDmg(xHand, cvar_hget(cvarh_vr_dmg_chainsaw_swing));
	xdmg = qc::VRMeleeDmg (game::self (), xHand, qbi::cvar_hget (G->cvarh_vr_dmg_chainsaw_swing));
	// if(!VRDoMeleeAttackTracelineFor(xHand, 22, 30))
	t0 = qc::VRDoMeleeAttackTracelineFor (game::self (), xHand, 22.0f, 30.0f);
	if (!QI (t0))
	{
		// return;
		return;
	}
	// vector org = trace_endpos - v_forward * 4;
	org = G->trace_endpos - (G->v_forward * 4.0f);
	// if(trace_ent.takedamage)
	if (E (G->trace_ent)->takedamage != 0.0f)
	{
		// trace_ent.axhitme = 1;
		G->trace_ent.set (&qfields::axhitme, 1.0f);
		// entity victim = trace_ent; // (T_Damage may trace: an explosive box blowing up)
		victim = G->trace_ent.ofs ();
		// VR_DamageCredit_SetWeapon(self, WID_CHAINSAW);
		qc::VR_DamageCredit_SetWeapon (G->self, 14.0f);
		// vr_grenshot_saw = ((VRGetWeaponFlags(xHand) & QVR_WPNFLAG_SAW_RUNNING) &&
		t4 = (float)((int)((E (G->self)->weaponflags * (xHand != G->cVR_OffHand)) +
		                   (E (G->self)->weaponflags2 * (xHand == G->cVR_OffHand))) &
		             (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		t5 = t4 != 0.0f;
		if (QI (t5))
		{
			// VR_Blow(xHand).mh_kind != VR_MKIND_POMMEL);
			t5 = E (qc::VR_Blow (game::self (), xHand))->mh_kind;
			t5 = t5 != G->VR_ATT_DAGGER_;
		}
		G->vr_grenshot_saw = t4 && t5;
		// float hurt = T_Damage_VRMelee(trace_ent, self, self, xdmg);
		hurt = qc::T_Damage_VRMelee (G->trace_ent, G->self, G->self, xdmg);
		// vr_grenshot_saw = FALSE;
		G->vr_grenshot_saw = G->cVR_OffHand;
		// if(hurt)
		if (hurt != 0.0f)
		{
			// VR_HitBloodSplash(victim, org, xdmg);
			qc::VR_HitBloodSplash (Ent (victim), org, xdmg);
		}
		// if(VRGetMeleeHitSoundPlayed(xHand) == FALSE)
		if (((E (G->self)->melee_hit_sound_played * (xHand != G->cVR_OffHand)) +
		     (E (G->self)->offhand_melee_hit_sound_played * (xHand == G->cVR_OffHand))) == G->cVR_OffHand)
		{
			// VRMeleeHapticByHand(xHand);
			qc::VRMeleeHapticByHand (game::self (), xHand);
			// VR_SoundVaried(self, VRGetHandChannel(xHand), VR_Melee_HitSoundOn(victim, "fisthit.wav", TRUE), 1.0, ATTN_NORM);
			t12 = (G->FL_CLIENT_ * (xHand != G->cVR_OffHand)) +
			      (G->QVR_HS_RIGHT_UPPER_HOLSTER_ * (xHand == G->cVR_OffHand));
			I (OFS_RETURN) = qc::VR_Melee_HitSoundOn (game::self (), Ent (victim), qstr::fisthit_wav, G->TRUE_).id ();
			qc::VR_SoundVaried (G->self, t12, Str (QI (F (OFS_RETURN))), 1.0f, G->TRUE_);
			// VR_Blunt_HitLayer(self, VRGetHandChannel(xHand), victim);
			qc::VR_Blunt_HitLayer (G->self,
			                       (G->FL_CLIENT_ * (xHand != G->cVR_OffHand)) +
			                           (G->QVR_HS_RIGHT_UPPER_HOLSTER_ * (xHand == G->cVR_OffHand)),
			                       Ent (victim));
			// VRSetMeleeHitSoundPlayed(xHand, TRUE);
			qc::VRSetMeleeHitSoundPlayed (game::self (), xHand, G->TRUE_);
		}
		// return;
		return;
	}
	// VR_Melee_WallMark(xHand, xdmg, FALSE);
	qc::VR_Melee_WallMark (game::self (), xHand, xdmg, G->cVR_OffHand);
	// if(VRGetMeleeHitSoundPlayed(xHand) == FALSE)
	if (((E (G->self)->melee_hit_sound_played * (xHand != G->cVR_OffHand)) +
	     (E (G->self)->offhand_melee_hit_sound_played * (xHand == G->cVR_OffHand))) == G->cVR_OffHand)
	{
		// VRMeleeHapticByHand(xHand);
		qc::VRMeleeHapticByHand (game::self (), xHand);
		// VR_SoundVaried(self, VRGetHandChannel(xHand), "player/axhit2.wav", 1, ATTN_NORM);
		qc::VR_SoundVaried (G->self,
		                    (G->FL_CLIENT_ * (xHand != G->cVR_OffHand)) +
		                        (G->QVR_HS_RIGHT_UPPER_HOLSTER_ * (xHand == G->cVR_OffHand)),
		                    qstr::player_axhit2_wav,
		                    1.0f,
		                    G->TRUE_);
		// VRSetMeleeHitSoundPlayed(xHand, TRUE);
		qc::VRSetMeleeHitSoundPlayed (game::self (), xHand, G->TRUE_);
	}
	// particle2(org, trace_plane_normal * 60, QVR_PARTICLE_PRESET_SPARKS, 8);
	bi::particle2 (org, G->trace_plane_normal * 60.0f, G->AID_LAVA_NAILS_, 8.0f);
	// };
}

// weapons.qc:1747
void VR_DropKnightSword (Ent self, float xHellKnight)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DropKnightSword);
	float ternary, t0;
	glm::vec3 at, vel, v0;
	// makevectors(self.angles);
	bi::makevectors (self->angles);
	// vector at = self.origin + v_forward * 10 + v_right * 8 + '0 0 8';
	v0 = self->origin + (G->v_forward * 10.0f);
	at = (v0 + (G->v_right * 8.0f)) + glm::vec3 (0.0f, 0.0f, 8.0f);
	// vector vel = v_forward * 60 + v_right * (crandom() * 40) + '0 0 120';
	v0 = G->v_forward * 60.0f;
	t0 = qc::crandom () * 40.0f;
	vel = (v0 + (G->v_right * t0)) + glm::vec3 (0.0f, 0.0f, 120.0f);
	// VR_EnemyHeld_Scenery(CreateThrownWeapon(self, WID_SWORD, xHellKnight ? QVR_WPNFLAG_USE_SECONDARY_AMMO : 0,
	if (xHellKnight != 0.0f)
	{
		ternary = G->TRUE_;
	}
	else
	{
		ternary = 0.0f;
		// WeaponInst_New(0), at, self.angles, vel, randomVec(60),
	}
	t0 = qc::WeaponInst_New (0.0f).bits ();
	// WeaponIdToThrowDamage(WID_SWORD)));
	v0 = qc::randomVec (60.0f);
	F (OFS_RETURN) = qc::WeaponIdToThrowDamage (13.0f);
	F (54559) = G->cVR_OffHand;
	F (54562) = G->cVR_OffHand;
	F (54605) = F (OFS_RETURN);
	qc::VR_EnemyHeld_Scenery (
	    Ent (QI (QCALLF (qc::CreateThrownWeapon, self, 13.0f, ternary, t0, at, self->angles, vel, v0))));
	// };
}

// weapons.qc:1759
void W_FistMelee (float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::W_FistMelee);
	float xdmg, playedsound, t0, t11, t17, t18, t24;
	int held, ternary, ternary_77507;
	glm::vec3 org;
	// float xdmg = VRMeleeDmg(xHand, cvar_hget(cvarh_vr_dmg_fist));
	xdmg = qc::VRMeleeDmg (game::self (), xHand, qbi::cvar_hget (G->cvarh_vr_dmg_fist));
	// float playedsound = FALSE;
	playedsound = 0.0f;
	// if(VR_WallTorch_Melee(xHand))
	t0 = qc::VR_WallTorch_Melee (xHand) != 0.0f;
	if (QI (t0))
	{
		// return;
		return;
	}
	// entity held = VR_Carry_Held(self, xHand);
	held = qc::VR_Carry_Held (G->self, xHand).ofs ();
	// bayonet7b (his flat note vrtesthall_2026-12-04_10-38-30: "it's like getting registered as a punch"): a blade carried
	// in the fist (the loose bayonet; VR_Melee_Thing reads it as a blade) strikes as a blade: a blade's hit sound on him,
	// no punch's thud (VR_Blunt_HitLayer); its blow's damage stays the carried thing's (VR_Carry_PunchMult below).
	const bool bladeHeld = held != G->world.ofs () && qvr::axestick::bladeHow (Ent (held).ed ()) > 0;
	// if(held != world && (!VRHandsTracked(self) || !self.ishuman))
	if (held != G->world.ofs () &&
	    (!(!(!(float)((int)E (G->self)->vrbits0 & (int)G->QVR_VRBITS0_HANDSTRACKED_))) || !E (G->self)->ishuman))
	{
		// xdmg = xdmg * VR_Carry_PunchMult(self, xHand);
		xdmg = xdmg * qc::VR_Carry_PunchMult (G->self, xHand);
	}
	// vrblade: a carried blade's VR stab (tracked hands: VR_Melee_Decide's tip stab) about half the dagger's, as its
	// throw is (test 56, 92); its slash stays the fist's blow's (about 0.6 of the dagger's slash)
	else if (bladeHeld && qc::VR_FlatPlay (G->self) == 0.0f && E (qc::VR_Blow (G->self, xHand))->mh_kind == G->TRUE_)
	{
		xdmg = xdmg * qvr::vr_melee_carried_blade_stab.value; // (a tunable: Combat > Other)
	}
	// if(!VRDoMeleeAttackTracelineFor(xHand, 16, 8))
	t0 = qc::VRDoMeleeAttackTracelineFor (game::self (), xHand, 16.0f, 8.0f);
	if (!QI (t0))
	{
		// return;
		return;
	}
	// org = trace_endpos - v_forward*4;
	org = G->trace_endpos - (G->v_forward * 4.0f);
	// (wallsound: a bare hand's, or a carried thing's without a sound of its own, on the level: its material's)
	if (!bladeHeld && qc::VR_Debris_Is (Ent (held)) == 0.0f && qc::VR_Melee_WallSound (xHand, false))
	{
		playedsound = G->TRUE_;
	}
	// if(VRGetMeleeHitSoundPlayed(xHand) == FALSE && vr_melee_slap)
	else if ((((E (G->self)->melee_hit_sound_played * (xHand != G->cVR_OffHand)) +
	           (E (G->self)->offhand_melee_hit_sound_played * (xHand == G->cVR_OffHand))) == G->cVR_OffHand) &&
	         G->vr_melee_slap)
	{
		// VR_SoundVaried(self, VRGetHandChannel(xHand), VR_Melee_HitSound(""), 1.0, ATTN_NORM);
		t11 = (G->FL_CLIENT_ * (xHand != G->cVR_OffHand)) + (G->QVR_HS_RIGHT_UPPER_HOLSTER_ * (xHand == G->cVR_OffHand));
		I (OFS_RETURN) = qc::VR_Melee_HitSound (qstr::empty).id ();
		qc::VR_SoundVaried (G->self, t11, Str (QI (F (OFS_RETURN))), 1.0f, G->TRUE_);
		// playedsound = TRUE;
		playedsound = G->TRUE_;
		// else if(VRGetMeleeHitSoundPlayed(xHand) == FALSE)
	}
	else if (bladeHeld && ((E (G->self)->melee_hit_sound_played * (xHand != G->cVR_OffHand)) +
	                       (E (G->self)->offhand_melee_hit_sound_played * (xHand == G->cVR_OffHand))) == G->cVR_OffHand)
	{
		// (bayonet7b: the carried blade's: W_SwordMelee's sound, no blunt layer)
		t18 = (G->FL_CLIENT_ * (xHand != G->cVR_OffHand)) + (G->QVR_HS_RIGHT_UPPER_HOLSTER_ * (xHand == G->cVR_OffHand));
		const Str hitSound = qc::VR_Melee_HitSoundOn (game::self (), G->trace_ent, qstr::knight_sword2_wav, G->TRUE_);
		qc::VR_SoundVaried (G->self, t18, hitSound, 1.0f, G->TRUE_);
		playedsound = G->TRUE_;
	}
	else if (((E (G->self)->melee_hit_sound_played * (xHand != G->cVR_OffHand)) +
	          (E (G->self)->offhand_melee_hit_sound_played * (xHand == G->cVR_OffHand))) == G->cVR_OffHand)
	{
		// VR_SoundVaried(self, VRGetHandChannel(xHand), VR_Debris_Is(held) ? VR_Debris_Sound(held) :
		t18 = (G->FL_CLIENT_ * (xHand != G->cVR_OffHand)) + (G->QVR_HS_RIGHT_UPPER_HOLSTER_ * (xHand == G->cVR_OffHand));
		t17 = qc::VR_Debris_Is (Ent (held)) != 0.0f;
		if (QI (t17))
		{
			t17 = qc::VR_Debris_Sound (Ent (held)).bits ();
			ternary = QI (t17);
			// (VR_Hit_Metal(trace_ent) ? VR_Melee_HitSoundOn(trace_ent, "fisthit.wav", FALSE) : "fisthit.wav"), 1.0, ATTN_NORM);
		}
		else
		{
			t17 = qc::VR_Hit_Metal (G->trace_ent) != 0.0f;
			if (QI (t17))
			{
				t17 = qc::VR_Melee_HitSoundOn (game::self (), G->trace_ent, qstr::fisthit_wav, G->cVR_OffHand).bits ();
				ternary_77507 = QI (t17);
			}
			else
			{
				ternary_77507 = qstr::fisthit_wav.id ();
			}
			ternary = ternary_77507;
		}
		qc::VR_SoundVaried (G->self, t18, Str (ternary), 1.0f, G->TRUE_);
		// if(!VR_Debris_Is(held))
		t17 = qc::VR_Debris_Is (Ent (held));
		if (!QI (t17))
		{
			// VR_Blunt_HitLayer(self, VRGetHandChannel(xHand), trace_ent);
			qc::VR_Blunt_HitLayer (G->self,
			                       (G->FL_CLIENT_ * (xHand != G->cVR_OffHand)) +
			                           (G->QVR_HS_RIGHT_UPPER_HOLSTER_ * (xHand == G->cVR_OffHand)),
			                       G->trace_ent);
		}
		// playedsound = TRUE;
		playedsound = G->TRUE_;
	}
	// if(trace_ent.takedamage)
	if (E (G->trace_ent)->takedamage != 0.0f)
	{
		// VRMeleeHapticByHand(xHand);
		qc::VRMeleeHapticByHand (game::self (), xHand);
		// trace_ent.axhitme = 1;
		G->trace_ent.set (&qfields::axhitme, 1.0f);
		// if(!vr_melee_slap)
		if (!QI (G->vr_melee_slap))
		{
			// VR_HitBloodSplash(trace_ent, org, xdmg); // (a slap draws no blood)
			qc::VR_HitBloodSplash (G->trace_ent, org, xdmg);
		}
		// T_Damage_VRMelee (trace_ent, self, self, xdmg);
		qc::T_Damage_VRMelee (G->trace_ent, G->self, G->self, xdmg);
		// else
		// VR_Melee_WallMark(xHand, xdmg, TRUE); // a held prop's dent; a bare fist none (vr_decal_melee)
	}
	else
	{
		qc::VR_Melee_WallMark (game::self (), xHand, xdmg, G->TRUE_);
		// if(VRGetMeleeHitSoundPlayed(xHand) == FALSE)
		if (((E (G->self)->melee_hit_sound_played * (xHand != G->cVR_OffHand)) +
		     (E (G->self)->offhand_melee_hit_sound_played * (xHand == G->cVR_OffHand))) == G->cVR_OffHand)
		{
			// VRMeleeHapticByHand(xHand);
			qc::VRMeleeHapticByHand (game::self (), xHand);
			// if(VR_Hit_Metal(trace_ent))
			t24 = qc::VR_Hit_Metal (G->trace_ent) != 0.0f;
			if (QI (t24))
			{
				// VR_HitBloodSplash(trace_ent, org, xdmg);
				qc::VR_HitBloodSplash (G->trace_ent, org, xdmg);
				// else
				// PainSound();
			}
			else
			{
				qc::PainSound (game::self ());
				// SpawnBloodSplash (org, xdmg);
				qc::SpawnBloodSplash (org, xdmg);
				// playedsound = TRUE;
			}
			playedsound = G->TRUE_;
		}
		// BroadcastGunshotEffect(org);
		qc::BroadcastGunshotEffect (org);
		// if(playedsound)
	}
	if (playedsound != 0.0f)
	{
		// VRSetMeleeHitSoundPlayed(xHand, TRUE);
		qc::VRSetMeleeHitSoundPlayed (game::self (), xHand, G->TRUE_);
	}
	// };
}

// weapons.qc:1846
glm::vec3 wall_velocity (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::wall_velocity);
	float t0;
	glm::vec3 vel, v0;
	// vel = normalize(self.velocity);
	vel = qbi::normalize (self->velocity);
	// vel = normalize(vel + v_up*(random()- 0.5) + v_right*(random()- 0.5));
	t0 = qbi::random () - 0.5f;
	v0 = vel + (G->v_up * t0);
	t0 = qbi::random () - 0.5f;
	vel = qbi::normalize (v0 + (G->v_right * t0));
	// vel = vel + 2*trace_plane_normal;
	vel = vel + (2.0f * G->trace_plane_normal);
	// vel = vel * 200;
	vel = vel * 200.0f;
	// return vel;
	return vel;
}

// weapons.qc:1863
void SpawnMeatSpray (Ent self, glm::vec3 org, glm::vec3 vel)
{
	QCPP_VM ();
	const FnFrame frame (fnum::SpawnMeatSpray);
	float t1;
	int missile, t0;
	// missile = spawn();
	missile = bi::spawn ().ofs ();
	// missile.owner = self;
	Ent (missile).set (&qfields::owner, self);
	// missile.movetype = MOVETYPE_BOUNCE;
	Ent (missile).set (&qfields::movetype, G->MOVETYPE_BOUNCE_);
	// missile.solid = SOLID_NOT;
	Ent (missile).set (&qfields::solid, 0.0f);
	// makevectors(self.angles);
	bi::makevectors (self->angles);
	// missile.velocity = vel;
	Ent (missile).set (&qfields::velocity, vel);
	// missile.velocity_z = missile.velocity_z + 250 + 50*random();
	t0 = QI (E (missile)->velocity.z + 250.0f);
	t1 = 50.0f * qbi::random ();
	t0 = QI (QF (t0) + t1);
	QSETF (missile, fld::velocity_z, 196859, QF (t0));
	// missile.avelocity = '3000 1000 2000';
	Ent (missile).set (&qfields::avelocity, glm::vec3 (3000.0f, 1000.0f, 2000.0f));
	// missile.nextthink = time + 1;
	Ent (missile).set (&qfields::nextthink, G->time + 1.0f);
	// missile.think = SUB_Remove;
	Ent (missile).set (&qfields::think, G->SUB_Remove);
	// setmodel(missile, "progs/zom_gib.mdl");
	bi::setmodel (Ent (missile), qstr::progs_zom_gib_mdl);
	// setsize(missile, '0 0 0', '0 0 0');
	bi::setsize (Ent (missile), glm::vec3 (0.0f, 0.0f, 0.0f), glm::vec3 (0.0f, 0.0f, 0.0f));
	// setorigin(missile, org);
	bi::setorigin (Ent (missile), org);
	// };
}

// weapons.qc:1894
void SpawnBlood (glm::vec3 org, glm::vec3 vel, float damage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::SpawnBlood);
	// VR_ImpactFx(VR_MAT_FLESH, VR_HIT_BLOW, world, org, vel, damage);
	qc::VR_ImpactFx (5.0f, 5.0f, G->world, org, vel, damage);
	// };
}

// weapons.qc:1906
void SpawnBloodSplash (glm::vec3 org, float damage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::SpawnBloodSplash);
	// VR_ImpactFx(VR_MAT_FLESH, VR_HIT_SPLASH, world, org, '0 0 0', damage);
	qc::VR_ImpactFx (5.0f, 7.0f, G->world, org, glm::vec3 (0.0f, 0.0f, 0.0f), damage);
	// };
}

// weapons.qc:1916
void spawn_touchblood (Ent self, float damage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::spawn_touchblood);
	float m, bleed, t0;
	glm::vec3 vel;
	// vel = wall_velocity ();
	vel = qc::wall_velocity (self);
	// float m = VR_MaterialOf(other);
	m = qc::VR_MaterialOf (G->other);
	// float bleed = 1;
	bleed = 1.0f;
	// if(VR_Material_Fleshy(m))
	t0 = qc::VR_Material_Fleshy (m) != 0.0f;
	if (QI (t0))
	{
		// bleed = VR_AgArmor_HitFx(other, self.origin, vel, damage);
		bleed = qc::VR_AgArmor_HitFx (G->other, self->origin, vel, damage);
	}
	// if(bleed > 0)
	if (bleed > 0.0f)
	{
		// VR_ImpactFx(m, VR_Hit_ShotKind(self, self.owner, VR_HIT_NAIL), other, self.origin, vel, damage * bleed);
		F (OFS_RETURN) = qc::VR_Hit_ShotKind (self, self->owner, 1.0f);
		qc::VR_ImpactFx (m, F (OFS_RETURN), G->other, self->origin, vel, damage * bleed);
	}
	// };
}

// weapons.qc:1942
void SpawnChunk (glm::vec3 org, glm::vec3 vel)
{
	QCPP_VM ();
	const FnFrame frame (fnum::SpawnChunk);
	// particle (org, vel * 0.02, 0, 10);
	bi::particle (org, vel * 0.0199999996f, 0.0f, 10.0f);
	// };
}

// weapons.qc:1962
void ClearMultiDamagePellets ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ClearMultiDamagePellets);
	// hit_pellets = 0;
	G->hit_pellets = 0.0f;
	// hit_pelparts = '0 0 0';
	G->hit_pelparts = glm::vec3 (0.0f, 0.0f, 0.0f);
	// hit_pelhits = 0;
	G->hit_pelhits = 0.0f;
	// hit_pelsum = '0 0 0';
	G->hit_pelsum = glm::vec3 (0.0f, 0.0f, 0.0f);
	// hit_peldir = '0 0 0';
	G->hit_peldir = glm::vec3 (0.0f, 0.0f, 0.0f);
	// VR_AgArmor_PelletsClear(); // (armour: each pellet's piece, vr_agarmor.qc)
	qc::VR_AgArmor_PelletsClear ();
	// };
}

// weapons.qc:1972
void ClearMultiDamage ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ClearMultiDamage);
	// multi_ent = world;
	G->multi_ent = G->world;
	// multi_damage = 0;
	G->multi_damage = 0.0f;
	// ClearMultiDamagePellets();
	qc::ClearMultiDamagePellets ();
	// };
}

// weapons.qc:1979
void ApplyMultiDamage ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ApplyMultiDamage);
	float pop;
	int t;
	// if(!multi_ent)
	if (!G->multi_ent)
	{
		// return;
		return;
	}
	// hit_blast = TRUE;
	G->hit_blast = G->TRUE_;
	// entity t = multi_ent;
	t = G->multi_ent.ofs ();
	// float pop = VR_Decap_BlastArm(t); // VR: a headshot blast pops the head if it kills (vr_decap.qc, "Head pops")
	pop = qc::VR_Decap_BlastArm (game::self (), Ent (t));
	// VR_Decap_Damage(t, self, self, multi_damage, pop);
	qc::VR_Decap_Damage (Ent (t), G->self, G->self, G->multi_damage, pop);
	// hit_blast = FALSE;
	G->hit_blast = G->cVR_OffHand;
	// };
}

// weapons.qc:1991
float AddMultiDamage (Ent hit, float damage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::AddMultiDamage);
	float part;
	// if(!hit)
	if (!hit)
	{
		// return FALSE;
		return 0.0f;
	}
	// if(hit != multi_ent)
	if (hit != G->multi_ent)
	{
		// ApplyMultiDamage();
		qc::ApplyMultiDamage ();
		// multi_damage = damage;
		G->multi_damage = damage;
		// multi_ent = hit;
		G->multi_ent = hit;
		// ClearMultiDamagePellets();
		qc::ClearMultiDamagePellets ();
		// else
		// multi_damage = multi_damage + damage;
	}
	else
	{
		G->multi_damage = G->multi_damage + damage;
		// hit_pellets = hit_pellets + 1;
	}
	G->hit_pellets = G->hit_pellets + 1.0f;
	// float part = VR_Hit_Zone(hit);
	part = qc::VR_Hit_Zone (hit);
	// if(part == 1)      hit_pelparts_x = hit_pelparts_x + 1;
	switch (qcpp_case (part))
	{
		case 1:
			G->hit_pelparts.x = G->hit_pelparts.x + 1.0f;
			// else if(part == 2) hit_pelparts_y = hit_pelparts_y + 1;
			break;
		case 2:
			G->hit_pelparts.y = G->hit_pelparts.y + 1.0f;
			// else if(part == 3) hit_pelparts_z = hit_pelparts_z + 1;
			break;
		case 3:
			G->hit_pelparts.z = G->hit_pelparts.z + 1.0f;
			break;
	}
	// VR_AgArmor_PelletAdd(hit, damage); // (armour: the pellet's damage on its piece, vr_agarmor.qc)
	qc::VR_AgArmor_PelletAdd (hit, damage);
	// return VR_DamageCredit_Accepts(hit, self); // (the shooter's hitscan shot: FireBullets credited him)
	return qc::VR_DamageCredit_Accepts (hit, G->self);
}

// weapons.qc:2044
float VR_ShotPush_Momentum (float xKind)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ShotPush_Momentum);
	float push, t0;
	// float push = cvar_hget(cvarh_vr_shot_push);
	push = qbi::cvar_hget (G->cvarh_vr_shot_push);
	// if(xKind == QVR_SHOTPUSH_PELLET)    { return push * cvar_hget(cvarh_vr_shot_push_pellet); }
	if (xKind == G->TRUE_)
	{
		t0 = push * qbi::cvar_hget (G->cvarh_vr_shot_push_pellet);
		return t0;
	}
	// if(xKind == QVR_SHOTPUSH_NAIL)      { return push * cvar_hget(cvarh_vr_shot_push_nail); }
	if (xKind == G->VR_ATT_DAGGER_)
	{
		t0 = push * qbi::cvar_hget (G->cvarh_vr_shot_push_nail);
		return t0;
	}
	// if(xKind == QVR_SHOTPUSH_SUPERNAIL) { return push * cvar_hget(cvarh_vr_shot_push_supernail); }
	if (xKind == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		t0 = push * qbi::cvar_hget (G->cvarh_vr_shot_push_supernail);
		return t0;
	}
	// if(xKind == QVR_SHOTPUSH_LIGHTNING) { return push * cvar_hget(cvarh_vr_shot_push_lightning); }
	if (xKind == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
	{
		t0 = push * qbi::cvar_hget (G->cvarh_vr_shot_push_lightning);
		return t0;
	}
	// return 0;
	return 0.0f;
}

// weapons.qc:2057
Ent VR_ShotPush (Ent xHit, glm::vec3 xFrom, glm::vec3 xAt, glm::vec3 xDir, float xKind, float xScale)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ShotPush);
	float momentum, speed, mass, t0;
	int pushed, ternary;
	glm::vec3 vel, v0;
	// float momentum = VR_ShotPush_Momentum(xKind) * xScale;
	momentum = qc::VR_ShotPush_Momentum (xKind) * xScale;
	// if(xHit.vr_ar_type > 0)
	if (E (xHit)->vr_ar_type > 0.0f)
	{
		// momentum = momentum * VR_AgArmor_PushScale(xHit, xAt, xDir); // (an armed humanoid's plate takes it: less push)
		momentum = momentum * qc::VR_AgArmor_PushScale (xHit, xAt, xDir);
	}
	// float speed = cvar_hget(cvarh_vr_shot_push_speed);
	speed = qbi::cvar_hget (G->cvarh_vr_shot_push_speed);
	// if(momentum <= 0 || speed <= 0 || xDir == '0 0 0')
	t0 = (momentum <= 0.0f) || (speed <= 0.0f);
	if (t0 || qveq (xDir, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		// return world;
		return G->world;
	}
	// vector vel = normalize(xDir) * (speed * VRMetersToUnits());
	v0 = qbi::normalize (xDir);
	t0 = speed * qc::VRMetersToUnits ();
	vel = v0 * t0;
	// float mass = momentum / speed;
	mass = momentum / speed;
	// entity pushed = world;
	pushed = G->world.ofs ();
	// if(xHit != world && physicspush(xHit, xAt, vel, mass))
	t0 = xHit != G->world;
	if (QI (t0))
	{
		t0 = qvr::box3d::shotPush (xHit.ed (), xAt, vel, mass);
	}
	if (t0 != 0.0f)
	{
		// pushed = xHit;
		pushed = xHit.ofs ();
		// else
		// pushed = physicsshot(xFrom, xAt, vel, mass);
	}
	else
	{
		pushed = bi::physicsshot (xFrom, xAt, vel, mass).ofs ();
		// if((pushed != world || xKind == QVR_SHOTPUSH_LIGHTNING) && cvar_hget(cvarh_vr_debug_shots))
	}
	if (((pushed != G->world.ofs ()) || (xKind == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)) &&
	    qbi::cvar_hget (G->cvarh_vr_debug_shots))
	{
		// pushed == world ? "nothing" : pushed.classname));
		if (pushed == G->world.ofs ())
		{
			ternary = qstr::nothing.id ();
		}
		else
		{
			ternary = E (pushed)->classname.id ();
		}
		bi::dprint (bi::sprintf (qstr::shot_push_kind_d_1f_n, xKind, momentum, xFrom, xAt, ternary));
	}
	// return pushed;
	return Ent (pushed);
}

// weapons.qc:2091
void VR_ShotPush_Fly (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ShotPush_Fly);
	// if(!self.vr_shot_push_kind)
	if (!QI (self->vr_shot_push_kind))
	{
		// return;
		return;
	}
	// if(VR_ShotPush(world, self.vr_shot_from, self.origin, self.velocity, self.vr_shot_push_kind, 1) != world)
	I (OFS_RETURN) = qc::VR_ShotPush (G->world, self->vr_shot_from, self->origin, self->velocity, self->vr_shot_push_kind, 1.0f)
	                     .ofs ();
	if (I (OFS_RETURN) != G->world.ofs ())
	{
		// self.vr_shot_push_kind = 0;
		self.set (&qfields::vr_shot_push_kind, 0.0f);
		// return;
		return;
	}
	// self.vr_shot_from = self.origin;
	self.set (&qfields::vr_shot_from, self->origin);
	// self.nextthink2 = time;
	self.set (&qfields::nextthink2, G->time);
	// };
}

// weapons.qc:2107
void VR_ShotPush_Launch (Ent xShot, float xKind)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ShotPush_Launch);
	// xShot.vr_shot_push_kind = xKind;
	xShot.set (&qfields::vr_shot_push_kind, xKind);
	// xShot.vr_shot_from = xShot.origin;
	xShot.set (&qfields::vr_shot_from, E (xShot)->origin);
	// xShot.think2 = VR_ShotPush_Fly;
	xShot.set (&qfields::think2, G->VR_ShotPush_Fly);
	// xShot.nextthink2 = time;
	xShot.set (&qfields::nextthink2, G->time);
	// };
}

// weapons.qc:2116
void VR_ShotPush_Laser (Ent xHit, glm::vec3 xAt, glm::vec3 xDir)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ShotPush_Laser);
	// VR_ShotPush(xHit, xAt, xAt, xDir, QVR_SHOTPUSH_NAIL, 1);
	qc::VR_ShotPush (xHit, xAt, xAt, xDir, G->VR_ATT_DAGGER_, 1.0f);
	// };
}

// weapons.qc:2122
void VR_ShotPush_Touch (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ShotPush_Touch);
	float t0;
	// if(self.vr_shot_push_kind)
	if (self->vr_shot_push_kind != 0.0f)
	{
		// if(VR_ShotPush(other, self.vr_shot_from, self.origin, self.velocity, self.vr_shot_push_kind, 1) == world &&
		I (OFS_RETURN) = qc::VR_ShotPush (G->other, self->vr_shot_from, self->origin, self->velocity, self->vr_shot_push_kind, 1.0f)
		                     .ofs ();
		t0 = I (OFS_RETURN) == G->world.ofs ();
		if (QI (t0))
		{
			// cvar_hget(cvarh_vr_debug_shots))
			F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_debug_shots);
		}
		if (t0 && F (OFS_RETURN))
		{
			// self.origin));
			bi::dprint (bi::sprintf (qstr::shot_push_kind_d_met_s,
			                         self->vr_shot_push_kind,
			                         E (G->other)->classname.bits (),
			                         self->origin));
		}
		// self.vr_shot_push_kind = 0;
		self.set (&qfields::vr_shot_push_kind, 0.0f);
	}
	// };
}

// weapons.qc:2168
void VR_Proj_Mark (Ent e)
{
	const FnFrame frame (fnum::VR_Proj_Mark);
	// e.vr_projectile = 1;
	e.set (&qfields::vr_projectile, 1.0f);
	// };
}

// weapons.qc:2178
float VR_BodyShield_Take (Ent xP, glm::vec3 xA, glm::vec3 xB)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_BodyShield_Take);
	float t1 = F (81047); // (read before written on a path: the VM's slot)
	float along, len, bestT, i, t, t0;
	int held1, held2, best, h, ternary;
	glm::vec3 dir, mid;
	// if(!(xP.flags & FL_CLIENT) || xP.health <= 0)
	t0 = !(float)((int)E (xP)->flags & (int)G->FL_CLIENT_);
	if (!QI (t0))
	{
		t1 = E (xP)->health <= 0.0f;
	}
	if (t0 || t1)
	{
		// return FALSE;
		return 0.0f;
	}
	// entity held1 = VR_Carry_Held(xP, cVR_MainHand);
	held1 = qc::VR_Carry_Held (xP, G->TRUE_).ofs ();
	// entity held2 = VR_Carry_Held(xP, cVR_OffHand);
	held2 = qc::VR_Carry_Held (xP, G->cVR_OffHand).ofs ();
	// if(!isragdoll(held1) && !isragdoll(held2))
	t0 = !bi::isragdoll (Ent (held1));
	if (QI (t0))
	{
		t1 = !bi::isragdoll (Ent (held2));
	}
	if (t0 && t1)
	{
		// return FALSE;
		return 0.0f;
	}
	// vector dir = normalize(xB - xA);
	dir = qbi::normalize (xB - xA);
	// float along = (xP.origin - xA) * dir; // (to his middle)
	along = qdot (E (xP)->origin - xA, dir);
	// float len = vlen(xB - xA);
	len = qbi::vlen (xB - xA);
	// if(along <= 0 || len <= 0)
	t1 = len <= 0.0f;
	if ((along <= 0.0f) || t1)
	{
		// return FALSE;
		return 0.0f;
	}
	// vector mid = xA + dir * along;
	mid = xA + (dir * along);
	// entity best = world;
	best = G->world.ofs ();
	// float bestT = 2;
	bestT = 2.0f;
	// for(float i = 0; i < 2; i++)
	i = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(i < 2.0f))
			break;
		// entity h = i ? held2 : held1;
		if (i != 0.0f)
		{
			ternary = held2;
		}
		else
		{
			ternary = held1;
		}
		h = ternary;
		// A held shooter cannot shield its holder from its own shot. The shield
		// trace starts at the muzzle, often inside the drawn hand. The other
		// hand can still hold a different body in the way.
		t0 = h == G->world.ofs () || h == G->self.ofs () || h == E (G->self)->owner.ofs ();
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
			// continue;
			// float t = hitmodel_segment(h, xA, mid, 0, HITCLASS_GUNS);
		}
		else
		{
			t = bi::hitmodel_segment (Ent (h), xA, mid, 0.0f, G->cVR_OffHand);
			// if(cvar_hget(cvarh_vr_debug_shots) >= 2)
			t0 = qbi::cvar_hget (G->cvarh_vr_debug_shots) >= 2.0f;
			if (QI (t0))
			{
				// dprint(sprintf("shot: body shield: %s from %v to %v (his middle): %g\n", h.classname, xA, mid, t));
				bi::dprint (bi::sprintf (qstr::shot_body_shield_s_from_v, E (h)->classname.bits (), xA, mid, t));
			}
			// if(t >= 0 && t < bestT)
			t1 = t < bestT;
			if ((t >= 0.0f) && t1)
			{
				// best = h;
				best = h;
				// bestT = t;
				bestT = t;
			}
			// }
		}
		i = i + 1.0f;
	}
	// if(best == world)
	if (best == G->world.ofs ())
	{
		// return FALSE;
		return 0.0f;
	}
	// trace_ent = best;
	G->trace_ent = Ent (best);
	// trace_endpos = xA + (mid - xA) * bestT;
	G->trace_endpos = xA + ((mid - xA) * bestT);
	// trace_fraction = vlen(trace_endpos - xA) / len;
	G->trace_fraction = qbi::vlen (G->trace_endpos - xA) / len;
	// trace_plane_normal = '0 0 0' - dir;
	G->trace_plane_normal = glm::vec3 (0.0f, 0.0f, 0.0f) - dir;
	// trace_allsolid = FALSE;
	G->trace_allsolid = G->cVR_OffHand;
	// trace_startsolid = FALSE;
	G->trace_startsolid = G->cVR_OffHand;
	// if(cvar_hget(cvarh_vr_debug_shots))
	t0 = qbi::cvar_hget (G->cvarh_vr_debug_shots) != 0.0f;
	if (QI (t0))
	{
		// dprint(sprintf("shot: %s held by %s takes it (body shield) at %v\n", best.classname, xP.netname, trace_endpos));
		bi::dprint (
		    bi::sprintf (qstr::shot_s_held_by_s_takes, E (best)->classname.bits (), E (xP)->netname.bits (), G->trace_endpos));
	}
	// return TRUE;
	return G->TRUE_;
}

// weapons.qc:2237
void VR_Proj_Begin (Ent self, float xKind, float xDamage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Proj_Begin);
	float t0, t1;
	glm::vec3 dir, ternary, v0;
	// vr_proj_hits++;
	G->vr_proj_hits = G->vr_proj_hits + 1.0f;
	// vector dir = normalize(self.velocity);
	dir = qbi::normalize (self->velocity);
	// if(dir == '0 0 0')
	if (qveq (dir, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		// makeforward_mdl(self.angles);
		qc::makeforward_mdl (self->angles);
		// dir = v_forward;
		dir = G->v_forward;
	}
	// if((other.flags & FL_CLIENT) && !(self.owner.flags & FL_CLIENT) &&
	t0 = (float)((int)E (G->other)->flags & (int)G->FL_CLIENT_);
	t1 = t0 != 0.0f;
	if (QI (t1))
	{
		t1 = !(float)((int)E (self->owner)->flags & (int)G->FL_CLIENT_);
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		// VR_BodyShield_Take(other, self.origin - dir * 64, self.origin + dir * 64))
		v0 = self->origin - (dir * 64.0f);
		F (OFS_RETURN) = qc::VR_BodyShield_Take (G->other, v0, self->origin + (dir * 64.0f));
	}
	if (t0 && F (OFS_RETURN))
	{
		// other = trace_ent;
		G->other = G->trace_ent;
		// setorigin(self, trace_endpos);
		bi::setorigin (self, G->trace_endpos);
	}
	// if(self.vr_shot_push_kind)
	if (self->vr_shot_push_kind != 0.0f)
	{
		// VR_ShotPush_Touch(); // (its own kind's push, or a prop it flew through)
		qc::VR_ShotPush_Touch (self);
		// else if(xKind != QVR_PROJ_BLAST)
	}
	else if (xKind != G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		// VR_ShotPush(other, self.origin, self.origin, dir, QVR_SHOTPUSH_NAIL, 1);
		qc::VR_ShotPush (G->other, self->origin, self->origin, dir, G->VR_ATT_DAGGER_, 1.0f);
	}
	// VR_TouchTrace(self.origin - dir * 8, self.origin + dir * 8);
	v0 = self->origin - (dir * 8.0f);
	qc::VR_TouchTrace (self, v0, self->origin + (dir * 8.0f));
	// vr_proj_target = other;
	G->vr_proj_target = G->other;
	// vr_proj_at = trace_ent == other ? trace_endpos : self.origin;
	if (G->trace_ent == G->other)
	{
		ternary = G->trace_endpos;
	}
	else
	{
		ternary = self->origin;
	}
	G->vr_proj_at = ternary;
	// VR_AgArmor_Flight(other, self.origin - dir * (vlen(self.velocity) * frametime + 2), dir);
	v0 = self->origin;
	qc::VR_AgArmor_Flight (G->other, v0 - (dir * ((qbi::vlen (self->velocity) * G->frametime) + 2.0f)), dir);
	// vr_proj_dir = dir;
	G->vr_proj_dir = dir;
	// vr_proj_factor = 1;
	G->vr_proj_factor = 1.0f;
	// vr_proj_armed = FALSE;
	G->vr_proj_armed = G->cVR_OffHand;
	// if(!other.takedamage || other == world)
	if ((!E (G->other)->takedamage) || (G->other == G->world))
	{
		// return;
		return;
	}
	// vr_proj_factor = PositionalDamageFactor(PositionalDamage(other, vr_proj_at, dir));
	G->vr_proj_factor = qc::PositionalDamageFactor (qc::PositionalDamage (self, G->other, G->vr_proj_at, dir));
	// if(xKind == QVR_PROJ_BLAST)
	if (xKind == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		// return;
		return;
	}
	// VR_Hit_BeginProjectile(vr_proj_at, dir); // (its kind its own: a nail's wound a bullet's, not lightning's: VR_Hit_Hitscan)
	qc::VR_Hit_BeginProjectile (G->vr_proj_at, dir);
	// vr_proj_armed = VR_Decap_ProjArm(other, self.owner, vr_proj_at, dir, xDamage, xKind);
	G->vr_proj_armed = qc::VR_Decap_ProjArm (G->other, self->owner, G->vr_proj_at, dir, xDamage, xKind);
	// if(cvar_hget(cvarh_vr_debug_shots))
	t0 = qbi::cvar_hget (G->cvarh_vr_debug_shots) != 0.0f;
	if (QI (t0))
	{
		// ftos(xKind), other.classname, vr_proj_at, vr_proj_factor, vr_proj_armed));
		bi::ftos (xKind);
		bi::dprint (bi::sprintf (qstr::projectile_hit_s_s_at_s,
		                         self->classname.bits (),
		                         F (OFS_RETURN),
		                         E (G->other)->classname.bits (),
		                         G->vr_proj_at,
		                         G->vr_proj_factor,
		                         G->vr_proj_armed));
	}
	// };
}

// weapons.qc:2290
void VR_Proj_End ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Proj_End);
	bool t0;
	// if(vr_proj_armed)
	if (G->vr_proj_armed != 0.0f)
	{
		// VR_Decap_After(vr_proj_target);
		qc::VR_Decap_After (G->vr_proj_target);
		// vr_proj_armed = FALSE;
		G->vr_proj_armed = G->cVR_OffHand;
	}
	// if(hit_kind == QVR_HITKIND_SHOT && hit_hand == -1 && hit_pos == vr_proj_at)
	t0 = (G->hit_kind == G->AID_LAVA_NAILS_) && (G->hit_hand == -1.0f);
	if (t0 && qveq (G->hit_pos, G->vr_proj_at))
	{
		// VR_Hit_End();
		qc::VR_Hit_End ();
	}
	// };
}

// weapons.qc:2303
void TraceAttack (float damage, glm::vec3 dir)
{
	QCPP_VM ();
	const FnFrame frame (fnum::TraceAttack);
	float bleed, m, through, t0, t1;
	glm::vec3 vel, org, v0;
	// bleed = FALSE;
	bleed = G->cVR_OffHand;
	// vel = normalize(dir + v_up*crandom() + v_right*crandom());
	F (OFS_RETURN) = qc::crandom ();
	v0 = dir + (G->v_up * F (OFS_RETURN));
	F (OFS_RETURN) = qc::crandom ();
	vel = qbi::normalize (v0 + (G->v_right * F (OFS_RETURN)));
	// vel = vel + 2*trace_plane_normal;
	vel = vel + (2.0f * G->trace_plane_normal);
	// vel = vel * 200;
	vel = vel * 200.0f;
	// org = trace_endpos - dir*4;
	org = G->trace_endpos - (dir * 4.0f);
	// if(trace_ent.takedamage)
	if (E (G->trace_ent)->takedamage != 0.0f)
	{
		// VR_Decap_Pellet(trace_ent, damage, trace_endpos, dir); // VR: the blast's pellets at the head (vr_decap.qc)
		qc::VR_Decap_Pellet (G->trace_ent, damage, G->trace_endpos, dir);
		// if(AddMultiDamage(trace_ent, damage) && trace_ent.classname != "hook") // (a grappling hook shot off: no blood)
		t0 = qc::AddMultiDamage (G->trace_ent, damage);
		t1 = t0 != 0.0f;
		if (QI (t1))
		{
			t1 = QCPP_SNE (E (G->trace_ent)->classname, qstr::hook);
		}
		if (t0 && t1)
		{
			// float m = VR_MaterialOf(trace_ent);
			m = qc::VR_MaterialOf (G->trace_ent);
			// if(VR_Material_Fleshy(m))
			t0 = qc::VR_Material_Fleshy (m) != 0.0f;
			if (QI (t0))
			{
				// float through = VR_AgArmor_HitFx(trace_ent, trace_endpos, vel, damage);
				through = qc::VR_AgArmor_HitFx (G->trace_ent, G->trace_endpos, vel, damage);
				// if(through > 0)
				if (through > 0.0f)
				{
					// VR_ImpactFx(m, VR_Hit_ShotKind(self, self, VR_HIT_BULLET), trace_ent, org, vel, damage * through);
					F (OFS_RETURN) = qc::VR_Hit_ShotKind (G->self, G->self, 0.0f);
					qc::VR_ImpactFx (m, F (OFS_RETURN), G->trace_ent, org, vel, damage * through);
					// VR_Wound_Pellet(trace_ent, trace_endpos, dir, damage); // VR: painted on its model (vr_wounds.qc)
					qc::VR_Wound_Pellet (G->trace_ent, G->trace_endpos, dir, damage);
				}
				// VR_HitReact_Pellet(trace_ent, trace_endpos, dir); // VR: where its flinch is (vr_hitreact.qc)
				qc::VR_HitReact_Pellet (G->trace_ent, G->trace_endpos, dir);
				// else
				// VR_ImpactFx(m, VR_Hit_ShotKind(self, self, VR_HIT_BULLET), trace_ent, org, vel, damage);
			}
			else
			{
				F (OFS_RETURN) = qc::VR_Hit_ShotKind (G->self, G->self, 0.0f);
				qc::VR_ImpactFx (m, F (OFS_RETURN), G->trace_ent, org, vel, damage);
				// bleed = TRUE;
			}
			bleed = G->TRUE_;
		}
		// if(!bleed)
	}
	if (!QI (bleed))
	{
		// BroadcastGunshotEffect(org);
		qc::BroadcastGunshotEffect (org);
		// QVR: a lamp of a light texture struck: its glass, its light (shootlights, vr_shootlights.cpp; the world's or
		// a brush model's -- a door, a lift, a rising pillar)
		qvr::shootlights::bullet (G->trace_endpos, dir, damage, G->trace_ent.ed ());
	}
	// };
}

// weapons.qc:2353
void VR_WaterShotSplash (glm::vec3 xFrom, glm::vec3 xTo)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_WaterShotSplash);
	glm::vec3 at;
	// at = liquidentry(xFrom, xTo);
	at = bi::liquidentry (xFrom, xTo);
	// if(at != xFrom)
	if (qvne (at, xFrom))
	{
		// watersplash(at, normalize(xTo - xFrom), 4, QVR_SPLASH_SHOT);
		bi::watersplash (at, qbi::normalize (xTo - xFrom), 4.0f, G->TRUE_);
	}
	// };
}

// weapons.qc:2371
void FireBulletsImpl (float shotcount, glm::vec3 dir, glm::vec3 spread, glm::vec3 src, float xRange, float xStartHits, bool basicShotgun)
{
	QCPP_VM ();
	const FnFrame frame (fnum::FireBulletsImpl);
	float adjDmg, posDmgType, debugShots, hitsTarget, hitsHead, hitsWorld, misses, lc, t0, t1;
	const float damage = G->vr_pellet_damage != 0.f ? G->vr_pellet_damage : 4.f;
	// Keep the same disarm odds per blast when trading fire rate for damage (4 -> 5).
	const float disarm = basicShotgun ? damage * (4.f / 5.f) : damage;
	int targetName;
	glm::vec3 direction, shotFrom, shotDir, v0;
	// makevectors(vectoangles(dir));
	bi::makevectors (bi::vectoangles (dir));
	// float debugShots = cvar_hget(cvarh_vr_debug_shots);
	debugShots = qbi::cvar_hget (G->cvarh_vr_debug_shots);
	// float hitsTarget = 0, hitsHead = 0, hitsWorld = 0, misses = 0;
	hitsTarget = 0.0f;
	hitsHead = 0.0f;
	hitsWorld = 0.0f;
	misses = 0.0f;
	// string targetName = "";
	targetName = qstr::empty.id ();
	// ClearMultiDamage();
	qc::ClearMultiDamage ();
	// VR_SmallGib_BlastBegin(); // VR: the blast's pellets one hit for the small gibs (vr_smallgibs.qc)
	qc::VR_SmallGib_BlastBegin (game::self ());
	// vr_decap_pellets = shotcount; // VR: head pops' chance (vr_decap.qc): the share of the blast at the head, the range
	G->vr_decap_pellets = shotcount;
	// vr_decap_src = src;
	G->vr_decap_src = src;
	// float lc = lagcompbegin(self);
	lc = bi::lagcompbegin (G->self);
	// while(shotcount > 0)
	for (;;)
	{
		frame.loop ();
		if (!(shotcount > 0.0f))
			break;
		// direction = dir + crandom()*spread_x*v_right + crandom()*spread_y*v_up;
		t0 = qc::crandom () * spread.x;
		v0 = dir + (t0 * G->v_right);
		t0 = qc::crandom () * spread.y;
		direction = v0 + (t0 * G->v_up);
		// vr_fire_dev_sum = vr_fire_dev_sum + atan2(vlen(direction - dir * (direction * dir)), direction * dir) * 57.29578;
		F (OFS_RETURN) = qbi::vlen (direction - (dir * qdot (direction, dir)));
		t0 = bi::atan2 (F (OFS_RETURN), qdot (direction, dir)) * 57.2957802f;
		G->vr_fire_dev_sum = G->vr_fire_dev_sum + t0;
		// vr_fire_dev_n = vr_fire_dev_n + 1;
		G->vr_fire_dev_n = G->vr_fire_dev_n + 1.0f;
		// traceline(src, src + direction*xRange, MOVE_HITGIBS | MOVE_HITMODEL | MOVE_PORTALS, self); // VR: gibs and heads too (vr_gib_destroy), monsters' models (precise
		bi::traceline (src, src + (direction * xRange), 4864.0f, G->self);
		// if(xStartHits && trace_startsolid && trace_ent != world && trace_ent.takedamage)
		t0 = (xStartHits && G->trace_startsolid) && (G->trace_ent != G->world);
		t1 = E (G->trace_ent)->takedamage;
		if (t0 && t1)
		{
			// trace_fraction = 0; // started inside it: hit there
			G->trace_fraction = 0.0f;
			// trace_endpos = src;
			G->trace_endpos = src;
			// trace_plane_normal = -direction;
			G->trace_plane_normal = glm::vec3 (0.0f, 0.0f, 0.0f) - direction;
		}
		// if(vr_ss_armed)
		if (G->vr_ss_armed != 0.0f)
		{
			// VR_SelfShot_Pellet(vr_ss_armed - 1, vr_ss_armed_muzzle, src, direction); // your own body first (vr_selfshot.qc)
			qc::VR_SelfShot_Pellet (game::self (), G->vr_ss_armed - 1.0f, G->vr_ss_armed_muzzle, src, direction);
		}
		// if(!(self.flags & FL_CLIENT) && (trace_ent.flags & FL_CLIENT))
		t0 = !(float)((int)E (G->self)->flags & (int)G->FL_CLIENT_);
		if (QI (t0))
		{
			t1 = (float)((int)E (G->trace_ent)->flags & (int)G->FL_CLIENT_);
		}
		if (t0 && t1)
		{
			// VR_BodyShield_Take(trace_ent, src, src + direction*xRange); // a body the player holds before him takes it
			qc::VR_BodyShield_Take (G->trace_ent, src, src + (direction * xRange));
		}
		// vector shotFrom = src, shotDir = direction;
		shotFrom = src;
		shotDir = direction;
		// if(portal_crossings() > 0)
		t0 = bi::portal_crossings () > 0.0f;
		if (QI (t0))
		{
			// tracer(self, vr_tracer_hand, vr_tracer_from, portal_entry(0)); // its tracer into the gate,
			bi::portal_entry (0.0f);
			bi::tracer (G->self, G->vr_tracer_hand, G->vr_tracer_from, QV (OFS_RETURN));
			// shotFrom = portal_exit(portal_crossings() - 1);
			shotFrom = bi::portal_exit (bi::portal_crossings () - 1.0f);
			// shotDir = portal_turn(direction);
			shotDir = bi::portal_turn (direction);
			// tracer(world, 2, shotFrom, trace_endpos);                   // and out of the far side
			bi::tracer (G->world, 2.0f, shotFrom, G->trace_endpos);
			// else
			// tracer(self, vr_tracer_hand, vr_tracer_from, trace_endpos); // a bullet tracer, from the muzzle (vr_weaponfx.cpp)
		}
		else
		{
			bi::tracer (G->self, G->vr_tracer_hand, G->vr_tracer_from, G->trace_endpos);
			// if(!(self.flags & FL_CLIENT))
		}
		if (!QI ((float)((int)E (G->self)->flags & (int)G->FL_CLIENT_)))
		{
			// VR_Crate_MonsterShot(src, src + direction*xRange); // a crate held up in the way
			qc::VR_Crate_MonsterShot (src, src + (direction * xRange));
		}
		qc::VR_PD_Shot (G->self, shotFrom, G->trace_endpos, shotDir, disarm, G->cVR_OffHand);
		// VR_ShotPush(trace_ent, shotFrom, trace_endpos, shotDir, QVR_SHOTPUSH_PELLET, 1); // the prop it hits or goes through
		qc::VR_ShotPush (G->trace_ent, shotFrom, G->trace_endpos, shotDir, G->TRUE_, 1.0f);
		// VR_Gib_TraceHeld(src, src + direction*xRange);               // and one held in the other hand
		qc::VR_Gib_TraceHeld (game::self (), src, src + (direction * xRange));
		// VR_WaterShotSplash(shotFrom, trace_endpos);                   // a splash where it goes into water
		qc::VR_WaterShotSplash (shotFrom, G->trace_endpos);
		// if(debugShots)
		if (debugShots != 0.0f)
		{
			// if(trace_fraction == 1.0) { misses++; }
			if (G->trace_fraction == 1.0f)
			{
				misses = misses + 1.0f;
				// else if(trace_ent == world) { hitsWorld++; }
			}
			else if (G->trace_ent == G->world)
			{
				hitsWorld = hitsWorld + 1.0f;
				// else { hitsTarget++; targetName = trace_ent.classname; }
			}
			else
			{
				hitsTarget = hitsTarget + 1.0f;
				targetName = E (G->trace_ent)->classname.id ();
			}
		}
		t0 = qc::VR_AGS_Shot (G->self, shotFrom, G->trace_endpos, shotDir, disarm, G->cVR_OffHand) != 0.0f;
		if (QI (t0))
		{
			// shotcount = shotcount - 1;
			shotcount = shotcount - 1.0f;
			// continue;
			continue;
		}
		// if(trace_fraction != 1.0)
		if (G->trace_fraction != 1.0f)
		{
			// posDmgType = PositionalDamage(trace_ent, trace_endpos, shotDir);
			posDmgType = qc::PositionalDamage (game::self (), G->trace_ent, G->trace_endpos, shotDir);
			// VR_SmallGib_Pellet(trace_ent, trace_endpos);
			qc::VR_SmallGib_Pellet (G->trace_ent, G->trace_endpos);
			// if(debugShots && posDmgType == VR_REGION_HEAD) { hitsHead++; }
			if (debugShots && (posDmgType == 1.0f))
			{
				hitsHead = hitsHead + 1.0f;
			}
			adjDmg = damage * qc::PositionalDamageFactor (posDmgType);
			// adjDmg = VR_PelletHeavy(trace_ent, adjDmg, vr_pellet_heavy_mult, vr_pellet_heavy_health); // VR: a revolver's slug into a big body (vr_revolver.qc)
			adjDmg = qc::VR_PelletHeavy (G->trace_ent, adjDmg, G->vr_pellet_heavy_mult, G->vr_pellet_heavy_health);
			// vr_pellet_last = adjDmg;
			G->vr_pellet_last = adjDmg;
			// vr_pellet_last_part = posDmgType;
			G->vr_pellet_last_part = posDmgType;
			// vr_pellet_last_ent = trace_ent;
			G->vr_pellet_last_ent = G->trace_ent;
			// TraceAttack (adjDmg, shotDir);
			qc::TraceAttack (adjDmg, shotDir);
			// if(trace_ent == world)
			if (G->trace_ent == G->world)
			{
				// placebullethole(trace_endpos);
				qc::placebullethole (game::self (), G->trace_endpos);
			}
			// shotcount = shotcount - 1;
		}
		shotcount = shotcount - 1.0f;
	}
	// }
	// if(lc)
	if (lc != 0.0f)
	{
		// lagcompend();
		bi::lagcompend ();
	}
	// ApplyMultiDamage();
	qc::ApplyMultiDamage ();
	// VR_SmallGib_BlastEnd();
	qc::VR_SmallGib_BlastEnd ();
	// if(debugShots)
	if (debugShots != 0.0f)
	{
		// targetName, hitsHead, hitsWorld, misses));
		bi::dprint (bi::sprintf (qstr::shot_from_v_dir_v_d, src, dir, hitsTarget, targetName, hitsHead, hitsWorld, misses));
	}
	// };
}

// weapons.qc:2481
void FireBullets (float xHand, float shotcount, glm::vec3 dir, glm::vec3 spread, bool basicShotgun)
{
	QCPP_VM ();
	const FnFrame frame (fnum::FireBullets);
	float t4;
	glm::vec3 muzzle, src;
	// VR_DamageCredit_FromHand(self, self, xHand); // (a hitscan shot's inflictor: the shooter; vr_dmgcredit.qc)
	qc::VR_DamageCredit_FromHand (G->self, G->self, xHand);
	// if(VRGet2HAiming(self))
	if (!((!(float)((int)E (G->self)->vrbits0 & (int)G->FL_MONSTER_)) != 0.0f))
	{
		// spread *= cvar_hget(cvarh_vr_2h_spread_reduction);
		spread = spread * qbi::cvar_hget (G->cvarh_vr_2h_spread_reduction);
	}
	// spread = spread * (1 + vr_fire_spread_extra); // VR: an armed monster's dual-wielded gun (vr_armedgrunt.qc VR_AG_ShootProp)
	spread = spread * (1.0f + G->vr_fire_spread_extra);
	// spread = AD_SharpSpread(spread); // AD support: AD's Sharp Shooter (vr_ad_items.qc)
	spread = qc::AD_SharpSpread (game::self (), spread);
	// vector muzzle = VRGetMuzzlePos(xHand);
	muzzle = (E (G->self)->muzzlepos * float (xHand != G->cVR_OffHand)) +
	         (E (G->self)->offmuzzlepos * float (xHand == G->cVR_OffHand));
	// vector src = VR_ShotBackPoint(xHand, muzzle, dir);
	src = qc::VR_ShotBackPoint (game::self (), xHand, muzzle, dir);
	// if(AD_Pellets(self)) // AD support: AD's projectile pellets (vr_ad_projectiles; vr_ad_bridge.qc)
	t4 = qc::AD_Pellets (G->self) != 0.0f;
	if (QI (t4))
	{
		// AD_FirePellets(xHand, shotcount, dir, spread, muzzle);
		qc::AD_FirePellets (game::self (), xHand, shotcount, dir, spread, muzzle);
		// return;
		return;
	}
	// VR_Hit_Begin(QVR_HITKIND_SHOT, xHand, '0 0 0', dir);
	qc::VR_Hit_Begin (G->AID_LAVA_NAILS_, xHand, glm::vec3 (0.0f, 0.0f, 0.0f), dir);
	// vr_tracer_hand = xHand;
	G->vr_tracer_hand = xHand;
	// vr_tracer_from = muzzle;
	G->vr_tracer_from = muzzle;
	// vr_ss_armed = xHand + 1; // (its pellets may meet your own body: vr_selfshot.qc)
	G->vr_ss_armed = xHand + 1.0f;
	// vr_ss_armed_muzzle = muzzle;
	G->vr_ss_armed_muzzle = muzzle;
	// FireBulletsImpl(shotcount, dir, spread, src, 2048 + vlen(muzzle - src), TRUE);
	t4 = 2048.0f + qbi::vlen (muzzle - src);
	qc::FireBulletsImpl (shotcount, dir, spread, src, t4, G->TRUE_, basicShotgun);
	// vr_ss_armed = 0;
	G->vr_ss_armed = 0.0f;
	// VR_Hit_End();
	qc::VR_Hit_End ();
	// traceline(src, src + dir * 2048, FALSE, self);
	bi::traceline (src, src + (dir * 2048.0f), G->cVR_OffHand, G->self);
	// VR_Stealth_Graze(muzzle, trace_endpos, self, trace_ent);
	qc::VR_Stealth_Graze (muzzle, G->trace_endpos, G->self, G->trace_ent);
	// }
}

// weapons.qc:2513
void EnemyFireBullets (float shotcount, glm::vec3 dir, glm::vec3 spread)
{
	QCPP_VM ();
	const FnFrame frame (fnum::EnemyFireBullets);
	float t1;
	glm::vec3 src, v0, v1;
	// src = self.origin + v_forward*10;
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
	// src_z = self.absmin_z + self.size_z * 0.7;
	src.z = E (G->self)->absmin.z + (E (G->self)->size.z * 0.699999988f);
	// if(vr_agr_native_from != '0 0 0')
	if (qvne (G->vr_agr_native_from, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		// src = vr_agr_native_from; // QVR: an armed humanoid's own gun, from its drawn muzzle (vr_armedrepl.cpp VR_AGR_NativeShot)
		// (bulletorigin, 2026-12-01: aimed from the muzzle at the point the body's line met at its enemy's distance, so a
		// muzzle a hand's width aside converges on what a vanilla one hits, not a parallel line off by that width.)
		if (E (G->self)->enemy)
		{
			const glm::vec3 at = src + (dir * qbi::vlen (E (E (G->self)->enemy)->origin - src));
			dir = qbi::normalize (at - G->vr_agr_native_from);
		}
		src = G->vr_agr_native_from;
	}
	// if(!VR_AI_ShotReady(src)) { return; }
	t1 = qc::VR_AI_ShotReady (game::self (), src);
	if (!QI (t1))
	{
		return;
	}
	// if(vr_ag_rf_dir != '0 0 0')
	if (qvne (G->vr_ag_rf_dir, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		// dir = vr_ag_rf_dir; // QVR: an armed one firing as a ragdoll, its gun's own line (vr_armedgrunt_ragfire.qc)
		dir = G->vr_ag_rf_dir;
		// else if(self.vr_ai_gate > 0)
	}
	else if (E (G->self)->vr_ai_gate > 0.0f)
	{
		// dir = normalize(VR_AI_Point(self.enemy.origin + self.enemy.view_ofs) - VR_AI_Vector(self.enemy.velocity) * 0.2 - src);
		v0 = E (E (G->self)->enemy)->origin;
		v0 = qc::VR_AI_Point (game::self (), v0 + E (E (G->self)->enemy)->view_ofs);
		v1 = qc::VR_AI_Vector (game::self (), E (E (G->self)->enemy)->velocity) * 0.200000003f;
		dir = qbi::normalize ((v0 - v1) - src);
		// else
		// dir = VR_Crate_ShotAim(src, dir, self.enemy);
	}
	else
	{
		dir = qc::VR_Crate_ShotAim (src, dir, Ent (QI (E (G->self)->enemy.bits ())));
		// if(vr_ag_rf_dir == '0 0 0')
	}
	if (qveq (G->vr_ag_rf_dir, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		// dir = VR_AimCone_Bend(dir, VR_AIM_NARROW); // QVR: bent to its facing's aim cone (vr_aimcone.qc)
		dir = qc::VR_AimCone_Bend (game::self (), dir, G->TRUE_);
	}
	// weaponfired(self, -1); // VR: its gun's muzzle flash (a grunt's: vr_weaponfx.cpp)
	bi::weaponfired (G->self, -1.0f);
	// spread = spread * (1 + vr_fire_spread_extra); // VR: an armed humanoid's own gun, its accuracy (vr_armedrepl.qc VR_AGR_NativeShot)
	spread = spread * (1.0f + G->vr_fire_spread_extra);
	// if(AD_EnemyPellets(shotcount, dir, spread, src)) return; // AD support: AD's pellets (vr_ad_bridge.qc)
	t1 = qc::AD_EnemyPellets (game::self (), shotcount, dir, spread, src) != 0.0f;
	if (QI (t1))
	{
		return;
	}
	// vr_tracer_hand = -1;
	G->vr_tracer_hand = -1.0f;
	// vr_tracer_from = src; // (the clients start a grunt's tracers at its gun's muzzle)
	G->vr_tracer_from = src;
	// FireBulletsImpl(shotcount, dir, spread, src, 2048, FALSE);
	qc::FireBulletsImpl (shotcount, dir, spread, src, 2048.0f, G->cVR_OffHand);
	// };
}

// weapons.qc:2546
void W_FireShotgun (float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::W_FireShotgun);
	float t0;
	glm::vec3 dir;
	// if(!delAmmoOrClipAndUpdateCounter(xHand, AID_SHELLS, 1))
	t0 = qc::delAmmoOrClipAndUpdateCounter (game::self (), xHand, G->TRUE_, 1.0f);
	if (!QI (t0))
	{
		// sound(self, VRGetHandChannel(xHand), "gunclick.wav", 1, ATTN_NORM);
		qc::sound (G->self,
		           (G->FL_CLIENT_ * (xHand != G->cVR_OffHand)) +
		               (G->QVR_HS_RIGHT_UPPER_HOLSTER_ * (xHand == G->cVR_OffHand)),
		           qstr::gunclick_wav,
		           1.0f,
		           G->TRUE_);
		// return;
		return;
	}
	// sound(self, VRGetGunChannel(xHand), "weapons/guncock.wav", 1, ATTN_NORM);
	qc::sound (G->self,
	           (xHand != G->cVR_OffHand) + (G->AID_LAVA_NAILS_ * (xHand == G->cVR_OffHand)),
	           qstr::weapons_guncock_wav,
	           1.0f,
	           G->TRUE_);
	// self.punchangle_x = -2;
	QSETF (G->self, fld::punchangle_x, 197919, -2.0f);
	// dir = VRGetWeaponFireRotFwd(xHand);
	dir = qc::VRGetWeaponFireRotFwd (game::self (), xHand);
	// The double barrel with one shell left fires this pattern with its own pellet damage.
	const float wid = xHand == G->cVR_OffHand ? E (G->self)->weapon2 : E (G->self)->weapon;
	const bool singleBarrel = wid == 5.0f; // WID_SUPER_SHOTGUN
	G->vr_pellet_damage = qbi::cvar_hget (singleBarrel ? G->cvarh_vr_dmg_super_shotgun : G->cvarh_vr_dmg_shotgun);
	G->vr_decap_weapon = singleBarrel ? G->AID_LAVA_NAILS_ : G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
	// FireBullets(xHand, 6, dir, '0.01 0.01 0');
	qc::FireBullets (xHand, 6.0f, dir, glm::vec3 (0.00999999978f, 0.00999999978f, 0.0f), !singleBarrel);
	// vr_decap_weapon = 0;
	G->vr_decap_weapon = 0.0f;
	// vr_pellet_damage = 0;
	G->vr_pellet_damage = 0.0f;
	// VR_WeaponFired(xHand); // VR: its drawn kick and muzzle flash (vr_weaponfx.cpp)
	qc::VR_WeaponFired (game::self (), xHand);
	// VRGunHaptic(xHand, 0.25, 70, 0.75);
	qc::VRGunHaptic (game::self (), xHand, 0.25f, 70.0f, 0.75f);
	if (wid == 4.0f) // WID_SHOTGUN
	{
		bi::ejectcasings (xHand, G->cVR_OffHand, 1.0f, 0.22f, 0.0f);
	}
	else if (singleBarrel)
	{
		if (qc::VRIsWeaponReloadingEnabledFor (game::self (), G->self, xHand))
			qc::VR_Reload_SsgFired (game::self (), xHand, 1.0f);
		else
			bi::ejectcasings (xHand, G->cVR_OffHand, 1.0f, 0.45f, 0.0f);
	}
	bi::particle2 ((E (G->self)->muzzlepos * float (xHand != G->cVR_OffHand)) +
	                   (E (G->self)->offmuzzlepos * float (xHand == G->cVR_OffHand)),
	               glm::vec3 (0.0f, 0.0f, 0.0f),
	               G->QVR_HS_RIGHT_HIP_HOLSTER_,
	               1.0f);
	// };
}

// weapons.qc:2595
void W_FireSuperShotgun (float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::W_FireSuperShotgun);
	float t0, t2;
	glm::vec3 dir;
	// if(getCurrentAmmoOrClip(xHand) < 2)
	t0 = qc::getCurrentAmmoOrClip (game::self (), xHand) < 2.0f;
	if (QI (t0))
	{
		// W_FireShotgun(xHand); // (one barrel: one shell, or none and a dry click)
		qc::W_FireShotgun (xHand);
		// return;
		return;
	}
	// if(!delAmmoOrClipAndUpdateCounter(xHand, AID_SHELLS, 2))
	t0 = qc::delAmmoOrClipAndUpdateCounter (game::self (), xHand, G->TRUE_, 2.0f);
	if (!QI (t0))
	{
		// return;
		return;
	}
	// sound(self, VRGetGunChannel(xHand), "weapons/shotgn2.wav", 1, ATTN_NORM);
	qc::sound (G->self,
	           (xHand != G->cVR_OffHand) + (G->AID_LAVA_NAILS_ * (xHand == G->cVR_OffHand)),
	           qstr::weapons_shotgn2_wav,
	           1.0f,
	           G->TRUE_);
	// self.punchangle_x = -4;
	QSETF (G->self, fld::punchangle_x, 198040, -4.0f);
	// dir = VRGetWeaponFireRotFwd(xHand);
	dir = qc::VRGetWeaponFireRotFwd (game::self (), xHand);
	// vr_pellet_damage = cvar_hget(cvarh_vr_dmg_super_shotgun); // (Weapon Damage)
	G->vr_pellet_damage = qbi::cvar_hget (G->cvarh_vr_dmg_super_shotgun);
	// vr_decap_weapon = QVR_DECAP_SSG; // (head pops)
	G->vr_decap_weapon = G->AID_LAVA_NAILS_;
	// if(MG3_BloodyBits() & MG3_BLOODY_SSG)
	F (OFS_RETURN) = qc::MG3_BloodyBits ();
	if ((float)((int)F (OFS_RETURN) & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// FireBullets(xHand, 28, dir, '0.075 0.025 0'); // Dawn of the Machine's bloody one: twice the pellets, wider (vr_mg3_weapons.qc)
		qc::FireBullets (xHand, 28.0f, dir, glm::vec3 (0.075000003f, 0.0250000004f, 0.0f));
		// else
		// FireBullets(xHand, 14, dir, '0.035 0.025 0');
	}
	else
	{
		qc::FireBullets (xHand, 14.0f, dir, glm::vec3 (0.0350000001f, 0.0250000004f, 0.0f));
		// vr_decap_weapon = 0;
	}
	G->vr_decap_weapon = 0.0f;
	// vr_pellet_damage = 0;
	G->vr_pellet_damage = 0.0f;
	// VR_WeaponFired(xHand); // VR: its drawn kick and muzzle flash (vr_weaponfx.cpp)
	qc::VR_WeaponFired (game::self (), xHand);
	// VRGunHaptic(xHand, 0.55, 75, 1.0);
	qc::VRGunHaptic (game::self (), xHand, 0.550000012f, 75.0f, 1.0f);
	// if(!VRIsWeaponReloadingEnabledFor(self, xHand))
	t2 = qc::VRIsWeaponReloadingEnabledFor (game::self (), G->self, xHand);
	if (!QI (t2))
	{
		// ejectcasings(xHand, QVR_CASING_SHOTGUNSHELL, 2, 0.45, 0);
		bi::ejectcasings (xHand, G->cVR_OffHand, 2.0f, 0.449999988f, 0.0f);
		// else
		// VR_Reload_SsgFired(xHand, 2); // (immersive reloading: spent in its barrels until it is broken open)
	}
	else
	{
		qc::VR_Reload_SsgFired (game::self (), xHand, 2.0f);
		// particle2(VRGetMuzzlePos(xHand) - '0 2 0', '0 0 0', QVR_PARTICLE_PRESET_GUNSMOKE, 1);
	}
	bi::particle2 (((E (G->self)->muzzlepos * float (xHand != G->cVR_OffHand)) +
	                (E (G->self)->offmuzzlepos * float (xHand == G->cVR_OffHand))) -
	                   glm::vec3 (0.0f, 2.0f, 0.0f),
	               glm::vec3 (0.0f, 0.0f, 0.0f),
	               G->QVR_HS_RIGHT_HIP_HOLSTER_,
	               1.0f);
	// particle2(VRGetMuzzlePos(xHand) + '0 2 0', '0 0 0', QVR_PARTICLE_PRESET_GUNSMOKE, 1);
	bi::particle2 (((E (G->self)->muzzlepos * float (xHand != G->cVR_OffHand)) +
	                (E (G->self)->offmuzzlepos * float (xHand == G->cVR_OffHand))) +
	                   glm::vec3 (0.0f, 2.0f, 0.0f),
	               glm::vec3 (0.0f, 0.0f, 0.0f),
	               G->QVR_HS_RIGHT_HIP_HOLSTER_,
	               1.0f);
	// };
}

// weapons.qc:2652
void s_explode1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::s_explode1);
	// void() s_explode1 = [0, s_explode2] { }
	game::self ().state (0.0f, G->s_explode2);
}

// weapons.qc:2653
void s_explode2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::s_explode2);
	// void() s_explode2 = [1, s_explode3] { }
	game::self ().state (1.0f, G->s_explode3);
}

// weapons.qc:2654
void s_explode3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::s_explode3);
	// void() s_explode3 = [2, s_explode4] { }
	game::self ().state (2.0f, G->s_explode4);
}

// weapons.qc:2655
void s_explode4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::s_explode4);
	// void() s_explode4 = [3, s_explode5] { }
	game::self ().state (3.0f, G->s_explode5);
}

// weapons.qc:2656
void s_explode5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::s_explode5);
	// void() s_explode5 = [4, s_explode6] { }
	game::self ().state (4.0f, G->s_explode6);
}

// weapons.qc:2657
void s_explode6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::s_explode6);
	// void() s_explode6 = [5, SUB_Remove] { }
	game::self ().state (5.0f, G->SUB_Remove);
}

// weapons.qc:2660
void BecomeExplosion (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::BecomeExplosion);
	// self.movetype = MOVETYPE_NONE;
	self.set (&qfields::movetype, 0.0f);
	// self.velocity = '0 0 0';
	self.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	// self.touch = SUB_Null;
	self.set (&qfields::touch, G->SUB_Null);
	// setmodel(self, "progs/s_explod.spr");
	bi::setmodel (self, qstr::progs_s_explod_spr);
	// self.solid = SOLID_NOT;
	self.set (&qfields::solid, 0.0f);
	// s_explode1();
	qc::s_explode1 ();
	// };
}

// weapons.qc:2670
void T_MissileTouch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::T_MissileTouch);
	float damg, rocketScale, t0;
	glm::vec3 v0, v1;
	// if(VR_OwnerSpared(other))
	t0 = qc::VR_OwnerSpared (game::self (), G->other) != 0.0f;
	if (QI (t0))
	{
		// return;        // don't explode on owner (QVR: unless through a teleporter)
		return;
	}
	// if(pointcontents(self.origin) == CONTENT_SKY)
	if (bi::pointcontents (E (G->self)->origin) == G->CONTENT_SKY_)
	{
		// remove(self);
		bi::remove (G->self);
		// return;
		return;
	}
	// float rocketScale = VR_WpnDmgScale(self.owner, cvarh_vr_dmg_rocket, 100); // (Weapon Damage)
	rocketScale = qc::VR_WpnDmgScale (Ent (QI (E (G->self)->owner.bits ())), G->cvarh_vr_dmg_rocket, 100.0f);
	// damg = (100 + random()*20) * rocketScale;
	t0 = qbi::random () * 20.0f;
	damg = (100.0f + t0) * rocketScale;
	// VR_Proj_Begin(QVR_PROJ_BLAST, damg); // VR: every projectile's hit (where it struck; its blast pops and pushes)
	qc::VR_Proj_Begin (game::self (), G->QVR_HS_LEFT_SHOULDER_HOLSTER_, damg);
	// if(other.health)
	if (E (G->other)->health != 0.0f)
	{
		// if(VR_IsShambler(other))
		t0 = qc::VR_IsShambler (G->other) != 0.0f;
		if (QI (t0))
		{
			// damg = damg * 0.5;    // mostly immune
			damg = damg * 0.5f;
		}
		// T_Damage(other, self, self.owner, damg);
		const gibblast::Scope gibScope (E (G->self)->origin);
		const gibblast::DirectScope directHit (G->other, G->self, Ent (QI (E (G->self)->owner.bits ())));
		qc::T_Damage (G->other, G->self, Ent (QI (E (G->self)->owner.bits ())), damg);
	}
	// VR_Proj_End();
	qc::VR_Proj_End ();
	// T_RadiusDamage(self, self.owner, 120 * rocketScale, other);
	qc::T_RadiusDamage (G->self, Ent (QI (E (G->self)->owner.bits ())), 120.0f * rocketScale, G->other);
	// self.origin = self.origin - 8*normalize(self.velocity);
	v0 = E (G->self)->origin;
	v1 = 8.0f * qbi::normalize (E (G->self)->velocity);
	game::self ().set (&qfields::origin, v0 - v1);
	// WriteByte(MSG_BROADCAST, SVC_TEMPENTITY);
	qc::WriteByte (to::everyoneLossy (), G->SVC_TEMPENTITY_);
	// WriteByte(MSG_BROADCAST, TE_EXPLOSION);
	qc::WriteByte (to::everyoneLossy (), G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// WriteVec3(MSG_BROADCAST, self.origin);
	qc::WriteVec3 (to::everyoneLossy (), E (G->self)->origin);
	// BecomeExplosion();
	qc::BecomeExplosion (game::self ());
	// };
}

// weapons.qc:2716
Ent VR_LaunchRocket (Ent shooter, glm::vec3 org, glm::vec3 dir)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_LaunchRocket);
	int missile;
	glm::vec3 v0;
	// entity missile = spawn();
	missile = bi::spawn ().ofs ();
	// missile.owner = shooter;
	Ent (missile).set (&qfields::owner, shooter);
	// missile.movetype = MOVETYPE_FLYMISSILE;
	Ent (missile).set (&qfields::movetype, G->QVR_HS_RIGHT_UPPER_HOLSTER_);
	// missile.solid = SOLID_BBOX;
	Ent (missile).set (&qfields::solid, G->VR_ATT_DAGGER_);
	// missile.classname = "missile";
	Ent (missile).set (&qfields::classname, qstr::missile);
	// missile.velocity = normalize(dir) * 1000;
	v0 = qbi::normalize (dir) * 1000.0f;
	Ent (missile).set (&qfields::velocity, v0);
	// missile.angles = vectoangles(missile.velocity);
	Ent (missile).set (&qfields::angles, bi::vectoangles (E (missile)->velocity));
	// missile.touch = T_MissileTouch;
	Ent (missile).set (&qfields::touch, G->T_MissileTouch);
	// missile.nextthink = time + 5;
	Ent (missile).set (&qfields::nextthink, G->time + 5.0f);
	// missile.think = SUB_Remove;
	Ent (missile).set (&qfields::think, G->SUB_Remove);
	// setmodel(missile, "progs/missile.mdl");
	bi::setmodel (Ent (missile), qstr::progs_missile_mdl);
	// setsize(missile, '0 0 0', '0 0 0');
	bi::setsize (Ent (missile), glm::vec3 (0.0f, 0.0f, 0.0f), glm::vec3 (0.0f, 0.0f, 0.0f));
	// setorigin(missile, org);
	bi::setorigin (Ent (missile), org);
	// return missile;
	return Ent (missile);
}

// weapons.qc:2737
Ent VR_FireRocketMissile (float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FireRocketMissile);
	const Ent self = game::self ();
	int missile;
	glm::vec3 v0;
	// entity missile = spawn();
	missile = bi::spawn ().ofs ();
	// missile.owner = self;
	Ent (missile).set (&qfields::owner, G->self);
	// missile.movetype = MOVETYPE_FLYMISSILE;
	Ent (missile).set (&qfields::movetype, G->QVR_HS_RIGHT_UPPER_HOLSTER_);
	// missile.solid = SOLID_BBOX;
	Ent (missile).set (&qfields::solid, G->VR_ATT_DAGGER_);
	// missile.classname = "missile";
	Ent (missile).set (&qfields::classname, qstr::missile);
	// missile.velocity = VRGetWeaponFireRotFwd(xHand) * 1000;
	v0 = qc::VRGetWeaponFireRotFwd (self, xHand) * 1000.0f;
	Ent (missile).set (&qfields::velocity, v0);
	// missile.angles = vectoangles(missile.velocity);
	Ent (missile).set (&qfields::angles, bi::vectoangles (E (missile)->velocity));
	// missile.touch = T_MissileTouch;
	Ent (missile).set (&qfields::touch, G->T_MissileTouch);
	// missile.velocity += vrProjectileVelocity(xHand, VR_PROJK_ROCKET);
	QSETV (OFS_RETURN, qc::vrProjectileVelocity (self, xHand, G->QVR_HS_LEFT_SHOULDER_HOLSTER_));
	Ent (missile).set (&qfields::velocity, E (missile)->velocity + QV (OFS_RETURN));
	// missile.nextthink = time + 5;
	Ent (missile).set (&qfields::nextthink, G->time + 5.0f);
	// missile.think = SUB_Remove;
	Ent (missile).set (&qfields::think, G->SUB_Remove);
	// setmodel(missile, "progs/missile.mdl");
	bi::setmodel (Ent (missile), qstr::progs_missile_mdl);
	// setsize(missile, '0 0 0', '0 0 0');
	bi::setsize (Ent (missile), glm::vec3 (0.0f, 0.0f, 0.0f), glm::vec3 (0.0f, 0.0f, 0.0f));
	// setorigin(missile, VRGetMuzzlePos(xHand));
	bi::setorigin (Ent (missile),
	               (self->muzzlepos * float (xHand != G->cVR_OffHand)) +
	                   (self->offmuzzlepos * float (xHand == G->cVR_OffHand)));
	// VR_ShotLaunched(missile, xHand); // behind what the muzzle is inside (VR_ShotPlace)
	qc::VR_ShotLaunched (self, Ent (missile), xHand);
	// VR_Stealth_GrazeMissile(missile); // QVR: its line passing near a monster alerts it (vr_stealth.qc)
	qc::VR_Stealth_GrazeMissile (Ent (missile));
	// return missile;
	return Ent (missile);
}

// weapons.qc:2764
Ent W_FireRocket (float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::W_FireRocket);
	const Ent self = game::self ();
	int missile;
	// delAmmoOrClipAndUpdateCounter(xHand, AID_ROCKETS, 1);
	qc::delAmmoOrClipAndUpdateCounter (self, xHand, G->QVR_HS_LEFT_SHOULDER_HOLSTER_, 1.0f);
	// sound(self, VRGetGunChannel(xHand), "weapons/sgun1.wav", 1, ATTN_NORM);
	qc::sound (G->self,
	           (xHand != G->cVR_OffHand) + (G->AID_LAVA_NAILS_ * (xHand == G->cVR_OffHand)),
	           qstr::weapons_sgun1_wav,
	           1.0f,
	           G->TRUE_);
	// self.punchangle_x = -2;
	QSETF (G->self, fld::punchangle_x, 198307, -2.0f);
	// entity missile = VR_FireRocketMissile(xHand);
	missile = qc::VR_FireRocketMissile (xHand).ofs ();
	// VR_WeaponFired(xHand); // VR: its drawn kick and muzzle flash (vr_weaponfx.cpp)
	qc::VR_WeaponFired (self, xHand);
	// VRGunHaptic(xHand, 0.5, 75, 1.0);
	qc::VRGunHaptic (self, xHand, 0.5f, 75.0f, 1.0f);
	// particle2(VRGetMuzzlePos(xHand), '0 0 0', QVR_PARTICLE_PRESET_GUNSMOKE, 3);
	bi::particle2 ((self->muzzlepos * float (xHand != G->cVR_OffHand)) +
	                   (self->offmuzzlepos * float (xHand == G->cVR_OffHand)),
	               glm::vec3 (0.0f, 0.0f, 0.0f),
	               G->QVR_HS_RIGHT_HIP_HOLSTER_,
	               3.0f);
	// return missile;
	return Ent (missile);
}

// weapons.qc:2796
float VR_LightningHit (Ent t, Ent from, float damage, glm::vec3 xDir)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_LightningHit);
	float shockAlive, pop, r, t0;
	glm::vec3 at;
	// vector at = trace_endpos;
	at = G->trace_endpos;
	// float shockAlive = t.health > 0; // (killed by it, or struck dead: VR_Shock_Hit)
	shockAlive = E (t)->health > 0.0f;
	// if((t.flags & FL_MONSTER) || t.vr_corpse)
	t0 = (float)((int)E (t)->flags & (int)G->FL_MONSTER_);
	if (t0 || E (t)->vr_corpse)
	{
		// bodyshock(t, 0.75);
		bi::bodyshock (t, 0.75f);
	}
	// if((t.flags & FL_CLIENT) && shockAlive)
	t0 = (float)((int)E (t)->flags & (int)G->FL_CLIENT_);
	if (t0 && shockAlive)
	{
		// playershock(t, damage, at); // VR: arcs over the struck player's arms and body (vr_shock_self_time)
		bi::playershock (t, damage, at);
	}
	// float pop = VR_Decap_BoltArm(t, at, xDir, damage);
	pop = qc::VR_Decap_BoltArm (game::self (), t, at, xDir, damage);
	// vr_limb_wear_at = at; // (a corpse's head or limb struck wears down: VR_Limb_CorpseWear)
	G->vr_limb_wear_at = at;
	// vr_limb_wear_ent = t;
	G->vr_limb_wear_ent = t;
	// vr_limb_wear_time = time;
	G->vr_limb_wear_time = G->time;
	// vr_ad_ammo = AD_AMMO_CELLS; // AD support: lightning is cells to AD's ammo resistance (vr_ad_player.qc)
	G->vr_ad_ammo = G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
	// float r = T_Damage(t, from, from, damage);
	r = qc::T_Damage (t, from, from, damage);
	// vr_ad_ammo = 0;
	G->vr_ad_ammo = 0.0f;
	// vr_limb_wear_ent = world;
	G->vr_limb_wear_ent = G->world;
	// VR_Shock_Hit(t, shockAlive, at, xDir); // VR: lightning's lasting shock (vr_shock.qc)
	qc::VR_Shock_Hit (t, shockAlive, at, xDir);
	// if(pop)
	if (pop != 0.0f)
	{
		// VR_Decap_After(t);
		qc::VR_Decap_After (t);
	}
	// trace_ent = t;
	G->trace_ent = t;
	// trace_endpos = at;
	G->trace_endpos = at;
	// return r;
	return r;
}

// weapons.qc:2835
void LightningDamage (glm::vec3 p1, glm::vec3 p2, Ent from, float damage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::LightningDamage);
	float lc, t3, t4;
	int e1, e2;
	glm::vec3 f;
	// VR_Stealth_Graze(p1, p2, from, world); // QVR: the beam passing near a monster alerts it (vr_stealth.qc)
	qc::VR_Stealth_Graze (p1, p2, from, G->world);
	// f = p2 - p1;
	f = p2 - p1;
	// normalize(f);
	qbi::normalize (f);
	// f_x = 0 - f_y;
	f.x = 0.0f - f.y;
	// f_y = f_x;
	f.y = f.x;
	// f_z = 0;
	f.z = 0.0f;
	// f = f*16;
	f = f * 16.0f;
	// e1 = e2 = world;
	e2 = G->world.ofs ();
	e1 = G->world.ofs ();
	// VR_LGWater_Zap(p1, p2); // VR: a bolt into water, whoever's, electrifies its surface
	qc::VR_LGWater_Zap (p1, p2);
	// VR_Lightning_Burn(p1, p2); // VR: and on a surface leaves a lasting burn
	qc::VR_Lightning_Burn (game::self (), p1, p2);
	// float lc = lagcompbegin(self);
	lc = bi::lagcompbegin (G->self);
	// traceline(p1, p2, MOVE_HITGIBS | MOVE_HITMODEL | vr_lightning_hitpass, self); // VR: gibs and heads too (vr_gib_destroy), monsters' models (precise hits),
	bi::traceline (p1, p2, (float)((int)768.0f | (int)G->vr_lightning_hitpass), G->self);
	// QVR: the beam's end on a lamp of a light texture (shootlights, vr_shootlights.cpp)
	if (G->trace_fraction < 1.0f)
		qvr::shootlights::projectile (G->trace_endpos, p2 - p1, damage, G->trace_ent.ed ());
	// VR_ShotPush(trace_ent, p1, trace_endpos, p2 - p1, QVR_SHOTPUSH_LIGHTNING, damage / 30);
	qc::VR_ShotPush (G->trace_ent, p1, G->trace_endpos, p2 - p1, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, damage / 30.0f);
	// VR_Gib_TraceHeld(p1, p2);              // and one held in the other hand
	qc::VR_Gib_TraceHeld (game::self (), p1, p2);
	// VR_AGS_Shot(from, p1, trace_endpos, p2 - p1, damage, QVR_AGS_LIGHTNING); // VR: through a held weapon or its hand (vr_armedgrunt_shot.qc)
	qc::VR_AGS_Shot (from, p1, G->trace_endpos, p2 - p1, damage, G->VR_ATT_DAGGER_);
	// VR_PD_Shot(from, p1, trace_endpos, p2 - p1, damage, QVR_AGS_LIGHTNING); // ... or a player's (vr_playerdisarm.qc)
	qc::VR_PD_Shot (from, p1, G->trace_endpos, p2 - p1, damage, G->VR_ATT_DAGGER_);
	// if(trace_ent.takedamage && !trace_ent.wetsuit_finished)
	t3 = E (G->trace_ent)->takedamage;
	t4 = t3 != 0.0f;
	if (QI (t4))
	{
		t4 = !E (G->trace_ent)->wetsuit_finished;
	}
	if (t3 && t4)
	{
		// if(VR_LightningHit(trace_ent, from, damage, p2 - p1))
		t3 = qc::VR_LightningHit (G->trace_ent, from, damage, p2 - p1) != 0.0f;
		if (QI (t3))
		{
			// VR_HitBloodSplash(trace_ent, trace_endpos, damage * 5);
			qc::VR_HitBloodSplash (G->trace_ent, G->trace_endpos, damage * 5.0f);
		}
		// if(self.classname == "player")
		if (QCPP_SEQ (E (G->self)->classname, qstr::player))
		{
			// if(other.classname == "player")
			if (QCPP_SEQ (E (G->other)->classname, qstr::player))
			{
				// trace_ent.velocity_z = trace_ent.velocity_z + 400;
				QSETF (G->trace_ent, fld::velocity_z, 198467, E (G->trace_ent)->velocity.z + 400.0f);
			}
			// e1 = trace_ent;
		}
	}
	e1 = G->trace_ent.ofs ();
	// traceline(p1 + f, p2 + f, MOVE_HITGIBS | MOVE_HITMODEL | vr_lightning_hitpass, self);
	bi::traceline (p1 + f, p2 + f, (float)((int)768.0f | (int)G->vr_lightning_hitpass), G->self);
	// if(trace_ent != e1 && trace_ent.takedamage &&
	t4 = E (G->trace_ent)->takedamage;
	t3 = (G->trace_ent.ofs () != e1) && t4;
	if (QI (t3))
	{
		// !trace_ent.wetsuit_finished)
		t4 = !E (G->trace_ent)->wetsuit_finished;
	}
	if (t3 && t4)
	{
		// if(VR_LightningHit(trace_ent, from, damage, p2 - p1))
		t3 = qc::VR_LightningHit (G->trace_ent, from, damage, p2 - p1) != 0.0f;
		if (QI (t3))
		{
			// VR_HitBloodSplash(trace_ent, trace_endpos, damage * 5);
			qc::VR_HitBloodSplash (G->trace_ent, G->trace_endpos, damage * 5.0f);
		}
		// e2 = trace_ent;
	}
	e2 = G->trace_ent.ofs ();
	// traceline(p1 - f, p2 - f, MOVE_HITGIBS | MOVE_HITMODEL | vr_lightning_hitpass, self);
	bi::traceline (p1 - f, p2 - f, (float)((int)768.0f | (int)G->vr_lightning_hitpass), G->self);
	// if(trace_ent != e1 && trace_ent != e2 && trace_ent.takedamage &&
	t3 = (G->trace_ent.ofs () != e1) && (G->trace_ent.ofs () != e2);
	t4 = E (G->trace_ent)->takedamage;
	t3 = t3 && t4;
	if (QI (t3))
	{
		// !trace_ent.wetsuit_finished)
		t4 = !E (G->trace_ent)->wetsuit_finished;
	}
	if (t3 && t4)
	{
		// if(VR_LightningHit(trace_ent, from, damage, p2 - p1))
		t3 = qc::VR_LightningHit (G->trace_ent, from, damage, p2 - p1) != 0.0f;
		if (QI (t3))
		{
			// VR_HitBloodSplash(trace_ent, trace_endpos, damage * 5);
			qc::VR_HitBloodSplash (G->trace_ent, G->trace_endpos, damage * 5.0f);
		}
		// if(lc)
	}
	if (lc != 0.0f)
	{
		// lagcompend();
		bi::lagcompend ();
	}
	// };
}

// weapons.qc:2912
glm::vec3 VR_LGWater_Zap (glm::vec3 xFrom, glm::vec3 xEnd)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_LGWater_Zap);
	glm::vec3 at;
	// vector at = liquidentry(xFrom, xEnd);
	at = bi::liquidentry (xFrom, xEnd);
	// if(at != xFrom && cvar_hget(cvarh_vr_lg_water))
	if (qvne (at, xFrom) && qbi::cvar_hget (G->cvarh_vr_lg_water))
	{
		// dprint(sprintf("lgwater: electrified at %v\n", at));
		bi::dprint (bi::sprintf (qstr::lgwater_electrified_at_v_nl, at));
		// watershock(QVR_SHOCK_SURFACE, at, max(1, cvar_hget(cvarh_vr_lg_water_radius)), 0.3);
		F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_lg_water_radius);
		F (OFS_RETURN) = qbi::max_ (1.0f, F (OFS_RETURN));
		bi::watershock (G->TRUE_, at, F (OFS_RETURN), 0.300000012f);
	}
	// return at;
	return at;
}

// weapons.qc:2926
void VR_Lightning_Burn (Ent self, glm::vec3 xFrom, glm::vec3 xEnd)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Lightning_Burn);
	float oldFraction;
	int oldEnt;
	glm::vec3 oldEnd, along;
	// vector oldEnd = trace_endpos;
	oldEnd = G->trace_endpos;
	// entity oldEnt = trace_ent;
	oldEnt = G->trace_ent.ofs ();
	// float oldFraction = trace_fraction;
	oldFraction = G->trace_fraction;
	// vector along = normalize(xEnd - xFrom);
	along = qbi::normalize (xEnd - xFrom);
	// traceline(xFrom, xEnd + along * 8, TRUE, self);
	bi::traceline (xFrom, xEnd + (along * 8.0f), G->TRUE_, self);
	// if(trace_fraction < 1 && !trace_startsolid)
	if ((G->trace_fraction < 1.0f) && (!G->trace_startsolid))
	{
		// particle2(trace_endpos, along * 2, QVR_PARTICLE_PRESET_LIGHTNING, 0);
		bi::particle2 (G->trace_endpos, along * 2.0f, G->QVR_HS_LEFT_SHOULDER_HOLSTER_, 0.0f);
	}
	// trace_endpos = oldEnd;
	G->trace_endpos = oldEnd;
	// trace_ent = oldEnt;
	G->trace_ent = Ent (oldEnt);
	// trace_fraction = oldFraction;
	G->trace_fraction = oldFraction;
	// };
}

// weapons.qc:2942
void VR_LGWater_ZapBelow (glm::vec3 xAt)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_LGWater_ZapBelow);
	float inLiquid;
	glm::vec3 ternary;
	// float inLiquid = VR_Liquid_Is(pointcontents(xAt));
	inLiquid = qc::VR_Liquid_Is (bi::pointcontents (xAt));
	// VR_LGWater_Zap(xAt, xAt + (inLiquid ? '0 0 256' : '0 0 -64'));
	if (inLiquid != 0.0f)
	{
		ternary = glm::vec3 (0.0f, 0.0f, 256.0f);
	}
	else
	{
		ternary = glm::vec3 (0.0f, 0.0f, -64.0f);
	}
	qc::VR_LGWater_Zap (xAt, xAt + ternary);
	// };
}

// weapons.qc:2960
float VR_LGWater_Spread (glm::vec3 xAt, float xDamage, float xRadius, Ent xSkip)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_LGWater_Spread);
	float falloff, hurt, share, damage, t0, t1;
	int head;
	glm::vec3 mid;
	// float falloff = max(0, cvar_hget(cvarh_vr_lg_water_falloff));
	falloff = qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_lg_water_falloff));
	// float hurt = 0;
	hurt = 0.0f;
	// discharged = 1; // a wetsuit keeps it off (T_DamageImpl)
	G->discharged = 1.0f;
	// entity head = findradius(xAt, xRadius);
	// (listed first: a victim that blows up, an explosive box, links .chain anew, as in T_RadiusDamage)
	RadiusList victims (xAt, xRadius);
	head = victims.next ();
	// while(head)
	for (;;)
	{
		frame.loop ();
		if (!head)
			break;
		// if(head != xSkip && head.takedamage && VR_Liquid_Touches(head))
		t0 = (head != xSkip.ofs ()) && E (head)->takedamage;
		if (QI (t0))
		{
			F (OFS_RETURN) = qc::VR_Liquid_Touches (Ent (head));
		}
		if (t0 && F (OFS_RETURN))
		{
			// vector mid = (head.absmin + head.absmax) * 0.5;
			mid = (E (head)->absmin + E (head)->absmax) * 0.5f;
			// float share = 1 - min(1, vlen(mid - xAt) / xRadius);
			t0 = qbi::vlen (mid - xAt) / xRadius;
			share = 1.0f - qbi::min_ (1.0f, t0);
			// float damage = xDamage;
			damage = xDamage;
			// if(falloff > 0)
			if (falloff > 0.0f)
			{
				// damage = xDamage * pow(share, falloff);
				damage = xDamage * bi::pow (share, falloff);
			}
			// traceline(xAt, mid, TRUE, world);
			bi::traceline (xAt, mid, G->TRUE_, G->world);
			// if(damage >= 1 && trace_fraction == 1)
			if ((damage >= 1.0f) && (G->trace_fraction == 1.0f))
			{
				// dprint(sprintf("lgwater: %s takes %g at %g units\n", head.classname, damage, vlen(mid - xAt)));
				F (OFS_RETURN) = qbi::vlen (mid - xAt);
				bi::dprint (bi::sprintf (qstr::lgwater_s_takes_g_at_g, E (head)->classname.bits (), damage, F (OFS_RETURN)));
				// particle2(mid, '0 0 0', QVR_PARTICLE_PRESET_SPARKS, 6);
				bi::particle2 (mid, glm::vec3 (0.0f, 0.0f, 0.0f), G->AID_LAVA_NAILS_, 6.0f);
				// if((head.flags & FL_CLIENT) && head.health > 0 && !head.wetsuit_finished)
				t0 = (float)((int)E (head)->flags & (int)G->FL_CLIENT_);
				t1 = t0 != 0.0f;
				if (QI (t1))
				{
					t1 = E (head)->health > 0.0f;
				}
				t0 = t0 && t1;
				if (QI (t0))
				{
					t1 = !E (head)->wetsuit_finished;
				}
				if (t0 && t1)
				{
					// playershock(head, damage, mid); // (arcs over that player's arms and body)
					bi::playershock (Ent (head), damage, mid);
				}
				// T_Damage(head, self, self, damage);
				qc::T_Damage (Ent (head), G->self, G->self, damage);
				// hurt = hurt + 1;
				hurt = hurt + 1.0f;
			}
			// head = head.chain;
		}
		head = victims.next ();
	}
	// }
	// discharged = 0;
	G->discharged = 0.0f;
	// return hurt;
	return hurt;
}

// weapons.qc:2997
void VR_LGWater_DropAll (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_LGWater_DropAll);
	float hand, t13;
	// VR_Carry_Dead(); // what is carried, in one hand or both, drops with the motion it had
	qc::VR_Carry_Dead (self);
	// for(float hand = 0; hand < 2; ++hand)
	hand = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(hand < 2.0f))
			break;
		// if(!VRIsHandWeaponless(self, hand))
		if (!(((self->weapon * (hand != G->cVR_OffHand)) + (self->weapon2 * (hand == G->cVR_OffHand))) == 0.0f))
		{
			// DropWeaponInHand(self, hand, VRGetEntWeapon(self, hand), VRGetEntWeaponFlags(self, hand));
			t13 = (self->weapon * (hand != G->cVR_OffHand)) + (self->weapon2 * (hand == G->cVR_OffHand));
			qc::DropWeaponInHand (self,
			                      self,
			                      hand,
			                      t13,
			                      (self->weaponflags * (hand != G->cVR_OffHand)) +
			                          (self->weaponflags2 * (hand == G->cVR_OffHand)));
		}
		// player_run(hand); // (the lightning gun's loop stops)
		qc::player_run (self, hand);
		// }
		hand = hand + 1.0f;
	}
	// };
}

// weapons.qc:3012
float VR_LGWater_ShockAt (float xHand, glm::vec3 xAt, float xCells, float xWeapon)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_LGWater_ShockAt);
	float handIn, bodyIn, radius, selfDamage, before, t1;
	glm::vec3 muzzle;
	// vector muzzle = xAt;
	muzzle = xAt;
	// float handIn = VR_Liquid_Is(pointcontents(VRGetHandPos(xHand))) || VR_Liquid_Is(pointcontents(muzzle));
	t1 = qc::VR_Liquid_Is (bi::pointcontents ((E (G->self)->handpos * float (xHand != G->cVR_OffHand)) +
	                                          (E (G->self)->offhandpos * float (xHand == G->cVR_OffHand))));
	if (!(t1 != 0.0f))
	{
		F (OFS_RETURN) = qc::VR_Liquid_Is (bi::pointcontents (muzzle));
	}
	handIn = t1 || F (OFS_RETURN);
	// float bodyIn = self.waterlevel > 1;
	bodyIn = E (G->self)->waterlevel > 1.0f;
	// if(!handIn && !bodyIn)
	if ((!handIn) && (!bodyIn))
	{
		// return FALSE;
		return 0.0f;
	}
	// delAmmoOrClipAndUpdateCounter(xHand, AID_CELLS, xCells); // the bolt that shorts out
	qc::delAmmoOrClipAndUpdateCounter (game::self (), xHand, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, xCells);
	// VR_DamageCredit_FromHand(self, self, xHand); // (the shock's: the player's, its inflictor)
	qc::VR_DamageCredit_FromHand (G->self, G->self, xHand);
	// float radius = max(1, cvar_hget(cvarh_vr_lg_water_radius));
	radius = qbi::max_ (1.0f, qbi::cvar_hget (G->cvarh_vr_lg_water_radius));
	// self.waterlevel, xWeapon));
	bi::dprint (bi::sprintf (qstr::lgwater_shock_hand_g_in_g, xHand, handIn, bodyIn, E (G->self)->waterlevel, xWeapon));
	// sound(self, CHAN_AUTO, "misc/power.wav", 1, ATTN_NORM);
	qc::sound (G->self, G->cVR_OffHand, qstr::misc_power_wav, 1.0f, G->TRUE_);
	// sound(self, CHAN_BODY, "weapons/lhit.wav", 1, ATTN_NORM);
	qc::sound (G->self, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, qstr::weapons_lhit_wav, 1.0f, G->TRUE_);
	// particle2(muzzle, '0 0 0', QVR_PARTICLE_PRESET_LIGHTNING, 60);
	bi::particle2 (muzzle, glm::vec3 (0.0f, 0.0f, 0.0f), G->QVR_HS_LEFT_SHOULDER_HOLSTER_, 60.0f);
	// particle2(muzzle, '0 0 0', QVR_PARTICLE_PRESET_SPARKS, 24);
	bi::particle2 (muzzle, glm::vec3 (0.0f, 0.0f, 0.0f), G->AID_LAVA_NAILS_, 24.0f);
	// watershock(QVR_SHOCK_SELF, muzzle, radius, 1.2);
	bi::watershock (G->cVR_OffHand, muzzle, radius, 1.20000005f);
	// watershock(QVR_SHOCK_BURST, muzzle, radius, 0.6);
	bi::watershock (G->VR_ATT_DAGGER_, muzzle, radius, 0.600000024f);
	// VR_LGWater_ZapBelow(muzzle); // (and the water's surface over it)
	qc::VR_LGWater_ZapBelow (muzzle);
	// haptic(cVR_MainHand, 0, 0.6, 120, 1);
	bi::haptic (G->TRUE_, 0.0f, 0.600000024f, 120.0f, 1.0f);
	// haptic(cVR_OffHand, 0, 0.6, 120, 1);
	bi::haptic (G->cVR_OffHand, 0.0f, 0.600000024f, 120.0f, 1.0f);
	// self.punchangle_x = -6;
	QSETF (G->self, fld::punchangle_x, 198823, -6.0f);
	// VR_LGWater_DropAll();
	qc::VR_LGWater_DropAll (game::self ());
	// VR_LGWater_Spread(muzzle, cvar_hget(cvarh_vr_lg_water_damage), radius, self);
	qc::VR_LGWater_Spread (muzzle, qbi::cvar_hget (G->cvarh_vr_lg_water_damage), radius, G->self);
	// float selfDamage = cvar_hget(cvarh_vr_lg_water_self_damage);
	selfDamage = qbi::cvar_hget (G->cvarh_vr_lg_water_self_damage);
	// float before = self.health;
	before = E (G->self)->health;
	// discharged = 1;
	G->discharged = 1.0f;
	// T_Damage(self, self, self, selfDamage);
	qc::T_Damage (G->self, G->self, G->self, selfDamage);
	// discharged = 0;
	G->discharged = 0.0f;
	// dprint(sprintf("lgwater: you take %g: health %g -> %g\n", selfDamage, before, self.health));
	bi::dprint (bi::sprintf (qstr::lgwater_you_take_g_health_g, selfDamage, before, E (G->self)->health));
	// return TRUE;
	return G->TRUE_;
}

// weapons.qc:3051
float VR_LGWater_Shock (float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_LGWater_Shock);
	// return VR_LGWater_ShockAt(xHand, VRGetMuzzlePos(xHand), 1, IT_LIGHTNING);
	return qc::VR_LGWater_ShockAt (xHand,
	                               (E (G->self)->muzzlepos * float (xHand != G->cVR_OffHand)) +
	                                   (E (G->self)->offmuzzlepos * float (xHand == G->cVR_OffHand)),
	                               1.0f,
	                               G->QVR_VRBITS0_OFFHAND_RELOADING_);
}

// weapons.qc:3058
void VR_LGWater_Beam (glm::vec3 xMuzzle, glm::vec3 xEnd)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_LGWater_Beam);
	float oldFraction, radius;
	int oldEnt;
	glm::vec3 at, oldEnd;
	// vector at = liquidentry(xMuzzle, xEnd);
	at = bi::liquidentry (xMuzzle, xEnd);
	// if(at == xMuzzle)
	if (qveq (at, xMuzzle))
	{
		// return;
		return;
	}
	// vector oldEnd = trace_endpos;
	oldEnd = G->trace_endpos;
	// entity oldEnt = trace_ent;
	oldEnt = G->trace_ent.ofs ();
	// float oldFraction = trace_fraction;
	oldFraction = G->trace_fraction;
	// float radius = max(1, cvar_hget(cvarh_vr_lg_water_radius));
	radius = qbi::max_ (1.0f, qbi::cvar_hget (G->cvarh_vr_lg_water_radius));
	// VR_LGWater_Spread(at, cvar_hget(cvarh_vr_lg_water_tick_damage), radius, world);
	qc::VR_LGWater_Spread (at, qbi::cvar_hget (G->cvarh_vr_lg_water_tick_damage), radius, G->world);
	// trace_endpos = oldEnd;
	G->trace_endpos = oldEnd;
	// trace_ent = oldEnt;
	G->trace_ent = Ent (oldEnt);
	// trace_fraction = oldFraction;
	G->trace_fraction = oldFraction;
	// };
}

// weapons.qc:3082
void VR_LGWater_Splash (Ent self, glm::vec3 xMuzzle, glm::vec3 xEnd)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_LGWater_Splash);
	float snd;
	int ternary;
	glm::vec3 at;
	// vector at = liquidentry(xMuzzle, xEnd);
	at = bi::liquidentry (xMuzzle, xEnd);
	// if(at == xMuzzle)
	if (qveq (at, xMuzzle))
	{
		// return;
		return;
	}
	// float snd = QVR_SPLASH_SILENT;
	snd = 0.0f;
	// if(time >= self.vr_lg_splash_time)
	if (G->time >= self->vr_lg_splash_time)
	{
		// snd = QVR_SPLASH_SHOT;
		snd = G->TRUE_;
		// self.vr_lg_splash_time = time + 0.3;
		self.set (&qfields::vr_lg_splash_time, G->time + 0.300000012f);
	}
	// dprint(sprintf("lgsplash: at %v%s\n", at, snd == QVR_SPLASH_SHOT ? ", plip" : ""));
	if (snd == G->TRUE_)
	{
		ternary = qstr::plip.id ();
	}
	else
	{
		ternary = qstr::empty.id ();
	}
	bi::dprint (bi::sprintf (qstr::lgsplash_at_v_s_nl, at, ternary));
	// watersplash(at, normalize(xEnd - xMuzzle), 8, snd);
	bi::watersplash (at, qbi::normalize (xEnd - xMuzzle), 8.0f, snd);
	// };
}

// weapons.qc:3099
void W_FireLightning (float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::W_FireLightning);
	float cells, through, fromImage, ternary_77530, selfStruck, t0, t3;
	glm::vec3 org, from, boltEnd, gateIn, ternary, boltFrom, ternary_77521, boltDir, ternary_77527, v3;
	// if(getCurrentAmmoOrClip(xHand) < 1)
	t0 = qc::getCurrentAmmoOrClip (game::self (), xHand) < 1.0f;
	if (QI (t0))
	{
		// return;
		return;
	}
	// VR_DamageCredit_FromHand(self, self, xHand); // (the bolt's and the discharge's inflictor: the player; vr_dmgcredit.qc)
	qc::VR_DamageCredit_FromHand (G->self, G->self, xHand);
	// if(cvar_hget(cvarh_vr_lg_water) && VR_LGWater_Shock(xHand))
	t0 = qbi::cvar_hget (G->cvarh_vr_lg_water);
	if (t0 != 0.0f)
	{
		F (OFS_RETURN) = qc::VR_LGWater_Shock (xHand);
	}
	if (t0 && F (OFS_RETURN))
	{
		// return;
		return;
	}
	// if(self.waterlevel > 1)
	if (E (G->self)->waterlevel > 1.0f)
	{
		// float cells = self.ammo_cells;
		cells = E (G->self)->ammo_cells;
		// self.ammo_cells = 0;
		game::self ().set (&qfields::ammo_cells, 0.0f);
		// discharged = 1;
		G->discharged = 1.0f;
		// T_RadiusDamage(self, self, 35 * cells, world);
		qc::T_RadiusDamage (G->self, G->self, 35.0f * cells, G->world);
		// discharged = 0;
		G->discharged = 0.0f;
		// W_SetCurrentAmmo();
		qc::W_SetCurrentAmmo (game::self ());
		// return;
		return;
	}
	// if(self.t_width < time)
	if (E (G->self)->t_width < G->time)
	{
		// sound(self, VRGetGunChannel(xHand), "weapons/lhit.wav", 1, ATTN_NORM);
		qc::sound (G->self,
		           (xHand != G->cVR_OffHand) + (G->AID_LAVA_NAILS_ * (xHand == G->cVR_OffHand)),
		           qstr::weapons_lhit_wav,
		           1.0f,
		           G->TRUE_);
		// self.t_width = time + 0.6;
		game::self ().set (&qfields::t_width, G->time + 0.600000024f);
	}
	// self.punchangle_x = -2;
	QSETF (G->self, fld::punchangle_x, 198977, -2.0f);
	// delAmmoOrClipAndUpdateCounter(xHand, AID_CELLS, 1);
	qc::delAmmoOrClipAndUpdateCounter (game::self (), xHand, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, 1.0f);
	// vector org = VRGetMuzzlePos(xHand);
	org = (E (G->self)->muzzlepos * float (xHand != G->cVR_OffHand)) +
	      (E (G->self)->offmuzzlepos * float (xHand == G->cVR_OffHand));
	// makeforward(VRGetWeaponFireRot(xHand));
	bi::makeforward (qc::VRGetWeaponFireRot (game::self (), xHand));
	// vector from = VR_ShotBackPoint(xHand, org, v_forward);
	from = qc::VR_ShotBackPoint (game::self (), xHand, org, G->v_forward);
	// traceline(from, org + v_forward*600, TRUE | MOVE_PORTALS, self);
	bi::traceline (from, org + (G->v_forward * 600.0f), 4097.0f, G->self);
	// float through = portal_crossings() > 0;
	through = bi::portal_crossings () > 0.0f;
	// float fromImage = portal_from_image(); // (the gun held through a gate: the bolt may strike you from the start)
	fromImage = bi::portal_from_image ();
	// vector boltEnd = trace_endpos;
	boltEnd = G->trace_endpos;
	// vector gateIn = through ? portal_entry(0) : boltEnd;
	if (through != 0.0f)
	{
		v3 = bi::portal_entry (0.0f);
		ternary = v3;
	}
	else
	{
		ternary = boltEnd;
	}
	gateIn = ternary;
	// vector boltFrom = through ? portal_exit(portal_crossings() - 1) : org;
	if (through != 0.0f)
	{
		v3 = bi::portal_exit (bi::portal_crossings () - 1.0f);
		ternary_77521 = v3;
	}
	else
	{
		ternary_77521 = org;
	}
	boltFrom = ternary_77521;
	// vector boltDir = through ? portal_turn(v_forward) : v_forward;
	if (through != 0.0f)
	{
		v3 = bi::portal_turn (G->v_forward);
		ternary_77527 = v3;
	}
	else
	{
		ternary_77527 = G->v_forward;
	}
	boltDir = ternary_77527;
	// if(cvar_hget(cvarh_vr_lg_water))
	t3 = qbi::cvar_hget (G->cvarh_vr_lg_water) != 0.0f;
	if (QI (t3))
	{
		// VR_LGWater_Beam(boltFrom, boltEnd); // into water from the open: electrified
		qc::VR_LGWater_Beam (boltFrom, boltEnd);
	}
	// VR_LGWater_Splash(boltFrom, boltEnd); // and a splash where it goes in
	qc::VR_LGWater_Splash (game::self (), boltFrom, boltEnd);
	// particle2(boltEnd, '0 0 0', QVR_PARTICLE_PRESET_LIGHTNING, 60);
	bi::particle2 (boltEnd, glm::vec3 (0.0f, 0.0f, 0.0f), G->QVR_HS_LEFT_SHOULDER_HOLSTER_, 60.0f);
	// particle2(boltEnd, '0 0 0', QVR_PARTICLE_PRESET_SMOKE, 1);
	bi::particle2 (boltEnd, glm::vec3 (0.0f, 0.0f, 0.0f), G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, 1.0f);
	// particle2(boltEnd, '0 0 0', QVR_PARTICLE_PRESET_SPARKS, 12);
	bi::particle2 (boltEnd, glm::vec3 (0.0f, 0.0f, 0.0f), G->AID_LAVA_NAILS_, 12.0f);
	// VR_Hit_Begin(QVR_HITKIND_SHOT, xHand, '0 0 0', boltDir);
	qc::VR_Hit_Begin (G->AID_LAVA_NAILS_, xHand, glm::vec3 (0.0f, 0.0f, 0.0f), boltDir);
	// vr_decap_weapon = QVR_DECAP_LIGHTNING; // (head pops)
	G->vr_decap_weapon = G->QVR_HS_RIGHT_HIP_HOLSTER_;
	// vr_lightning_hitpass = fromImage ? MOVE_HITPASS : 0;
	if (fromImage != 0.0f)
	{
		ternary_77530 = G->QVR_VRBITS0_MAINHAND_PREVRELOADFLICKING_;
	}
	else
	{
		ternary_77530 = 0.0f;
	}
	G->vr_lightning_hitpass = ternary_77530;
	// float selfStruck = !through && !fromImage && VR_SelfShot_Segment(self, xHand, org, boltEnd);
	selfStruck = ((!through) && (!fromImage)) && qc::VR_SelfShot_Segment (G->self, xHand, org, boltEnd);
	// if(selfStruck)
	if (selfStruck != 0.0f)
	{
		// boltEnd = vr_ss_at - boltDir * 4; // (LightningDamage's bolt reaches 4 on)
		boltEnd = G->vr_ss_at - (boltDir * 4.0f);
	}
	// if(through)
	if (through != 0.0f)
	{
		// LightningDamage(from, gateIn, self, cvar_hget(cvarh_vr_dmg_lightning)); // the piece on this side
		qc::LightningDamage (from, gateIn, G->self, qbi::cvar_hget (G->cvarh_vr_dmg_lightning));
		// from = boltFrom;
		from = boltFrom;
		// vr_lightning_hitpass = MOVE_HITPASS; // (the far piece strikes you too: your own image)
		G->vr_lightning_hitpass = G->QVR_VRBITS0_MAINHAND_PREVRELOADFLICKING_;
	}
	// LightningDamage(from, boltEnd + boltDir*4, self, cvar_hget(cvarh_vr_dmg_lightning));
	v3 = boltEnd + (boltDir * 4.0f);
	qc::LightningDamage (from, v3, G->self, qbi::cvar_hget (G->cvarh_vr_dmg_lightning));
	// if(selfStruck)
	if (selfStruck != 0.0f)
	{
		// trace_endpos = vr_ss_at; // (VR_LightningHit's point)
		G->trace_endpos = G->vr_ss_at;
		// VR_LightningHit(self, self, cvar_hget(cvarh_vr_dmg_lightning), boltDir);
		qc::VR_LightningHit (G->self, G->self, qbi::cvar_hget (G->cvarh_vr_dmg_lightning), boltDir);
	}
	// vr_lightning_hitpass = 0;
	G->vr_lightning_hitpass = 0.0f;
	// vr_decap_weapon = 0;
	G->vr_decap_weapon = 0.0f;
	// VR_Hit_End();
	qc::VR_Hit_End ();
	// VR_WeaponFired(xHand); // VR: its drawn kick and muzzle flash (vr_weaponfx.cpp)
	qc::VR_WeaponFired (game::self (), xHand);
	// VRGunHaptic(xHand, 0.4, 175, 1.0);
	qc::VRGunHaptic (game::self (), xHand, 0.400000006f, 175.0f, 1.0f);
	// particle2(org, '0 0 0', QVR_PARTICLE_PRESET_GUNSMOKE, 1);
	bi::particle2 (org, glm::vec3 (0.0f, 0.0f, 0.0f), G->QVR_HS_RIGHT_HIP_HOLSTER_, 1.0f);
	// };
}

// weapons.qc:3192
void GrenadeExplode ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::GrenadeExplode);
	// T_RadiusDamage(self, self.owner, VR_WpnDmg(self.owner, cvarh_vr_dmg_grenade, 120), world);
	F (OFS_PARM0) = E (G->self)->owner.bits ();
	F (OFS_PARM1) = G->cvarh_vr_dmg_grenade;
	F (OFS_PARM2) = 120.0f;
	QCPP_CALL (199139, 3, qct::VR_WpnDmg);
	F (OFS_PARM1) = E (G->self)->owner.bits ();
	I (OFS_PARM0) = G->self.ofs ();
	F (OFS_PARM2) = F (OFS_RETURN);
	I (OFS_PARM3) = G->world.ofs ();
	QCPP_CALL (199144, 4, qct::T_RadiusDamage);
	// WriteByte(MSG_BROADCAST, SVC_TEMPENTITY);
	qc::WriteByte (to::everyoneLossy (), G->SVC_TEMPENTITY_);
	// WriteByte(MSG_BROADCAST, TE_EXPLOSION);
	qc::WriteByte (to::everyoneLossy (), G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// WriteVec3(MSG_BROADCAST, self.origin);
	qc::WriteVec3 (to::everyoneLossy (), E (G->self)->origin);
	// BecomeExplosion();
	qc::BecomeExplosion (game::self ());
	// };
}

// weapons.qc:3203
void GrenadeTouch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::GrenadeTouch);
	float gd, t0;
	// if(VR_OwnerSpared(other))
	t0 = qc::VR_OwnerSpared (game::self (), G->other) != 0.0f;
	if (QI (t0))
	{
		// return;        // don't explode on owner (QVR: unless through a teleporter)
		return;
	}
	// if(VR_WallTorch_OnWall(other))
	t0 = qc::VR_WallTorch_OnWall (G->other) != 0.0f;
	if (QI (t0))
	{
		// VR_WallTorch_KnockOff(other, self, normalize(self.velocity));
		qc::VR_WallTorch_KnockOff (G->other, G->self, qbi::normalize (E (G->self)->velocity));
		// return; // retain the grenade's bounce and its original fuse
		return;
	}
	// VR_Proj_Begin(QVR_PROJ_BLAST, 0); // VR: every projectile's hit (where it struck: its blast's pops are its own)
	qc::VR_Proj_Begin (game::self (), G->QVR_HS_LEFT_SHOULDER_HOLSTER_, 0.0f);
	// VR_Proj_End();
	qc::VR_Proj_End ();
	// if(other.takedamage == DAMAGE_AIM && other.mg3_chthon)
	if ((E (G->other)->takedamage == G->VR_ATT_DAGGER_) && E (G->other)->mg3_chthon)
	{
		// float gd = VR_WpnDmg(self.owner, cvarh_vr_dmg_grenade, 120);
		gd = qc::VR_WpnDmg (Ent (QI (E (G->self)->owner.bits ())), G->cvarh_vr_dmg_grenade, 120.0f);
		// T_Damage(other, self, self.owner, gd);
		qc::T_Damage (G->other, G->self, Ent (QI (E (G->self)->owner.bits ())), gd);
		// T_RadiusDamage(self, self.owner, gd, other);
		qc::T_RadiusDamage (G->self, Ent (QI (E (G->self)->owner.bits ())), gd, G->other);
		// WriteByte(MSG_BROADCAST, SVC_TEMPENTITY);
		qc::WriteByte (to::everyoneLossy (), G->SVC_TEMPENTITY_);
		// WriteByte(MSG_BROADCAST, TE_EXPLOSION);
		qc::WriteByte (to::everyoneLossy (), G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// WriteVec3(MSG_BROADCAST, self.origin);
		qc::WriteVec3 (to::everyoneLossy (), E (G->self)->origin);
		// BecomeExplosion();
		qc::BecomeExplosion (game::self ());
		// return;
		return;
	}
	// if(other.takedamage == DAMAGE_AIM)
	if (E (G->other)->takedamage == G->VR_ATT_DAGGER_)
	{
		// if(MG3_Shub_Is(other))
		t0 = qc::MG3_Shub_Is (G->other) != 0.0f;
		if (QI (t0))
		{
			// MG3_Shub_GrenadeHit(); // (Dawn of the Machine's Shub: the hit hers, the blast without her: vr_mg3_shub.qc)
			qc::MG3_Shub_GrenadeHit ();
			// return;
			return;
		}
		// else if(VR_DamageCredit_Accepts(other, self)) // HONEY: else it bounces off what its weapon can't hurt
		t0 = qc::VR_DamageCredit_Accepts (G->other, G->self) != 0.0f;
		if (QI (t0))
		{
			// GrenadeExplode();
			const gibblast::DirectScope directHit (G->other, G->self, Ent (QI (E (G->self)->owner.bits ())));
			qc::GrenadeExplode ();
		}
		// return;
		return;
	}
	// if(vlen(self.velocity) > 10)
	t0 = qbi::vlen (E (G->self)->velocity) > 10.0f;
	if (QI (t0))
	{
		// sound(self, CHAN_WEAPON, "weapons/bounce.wav", 1, ATTN_NORM);    // bounce sound
		qc::sound (G->self, G->TRUE_, qstr::weapons_bounce_wav, 1.0f, G->TRUE_);
	}
	// if(self.velocity == '0 0 0')
	if (qveq (E (G->self)->velocity, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		// self.avelocity = '0 0 0';
		game::self ().set (&qfields::avelocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	}
	// };
}

// weapons.qc:3260
Ent VR_FireGrenadeMissile (float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FireGrenadeMissile);
	const Ent self = game::self ();
	int missile;
	glm::vec3 v0, v1;
	// entity missile = spawn();
	missile = bi::spawn ().ofs ();
	// missile.owner = self;
	Ent (missile).set (&qfields::owner, G->self);
	// missile.movetype = MOVETYPE_BOUNCE;
	Ent (missile).set (&qfields::movetype, G->MOVETYPE_BOUNCE_);
	// missile.solid = SOLID_BBOX;
	Ent (missile).set (&qfields::solid, G->VR_ATT_DAGGER_);
	// missile.classname = "grenade";
	Ent (missile).set (&qfields::classname, qstr::grenade);
	// tmpAngles = VRGetWeaponFireRot(xHand);
	v0 = qc::VRGetWeaponFireRot (self, xHand);
	// makevectors(tmpAngles);
	bi::makevectors (v0);
	// if(VRHandsTracked(self))
	if (!((!(float)((int)self->vrbits0 & (int)G->QVR_VRBITS0_HANDSTRACKED_)) != 0.0f))
	{
		// if(tmpAngles_x)
		if (v0.x != 0.0f)
		{
			// missile.velocity = v_forward*600 + crandom()*v_right*10 + crandom()*v_up*10;
			v1 = G->v_forward * 600.0f;
			F (OFS_RETURN) = qc::crandom ();
			v1 = v1 + ((F (OFS_RETURN) * G->v_right) * 10.0f);
			F (OFS_RETURN) = qc::crandom ();
			Ent (missile).set (&qfields::velocity, v1 + ((F (OFS_RETURN) * G->v_up) * 10.0f));
			// else
			// missile.velocity = v_forward * 600;
		}
		else
		{
			Ent (missile).set (&qfields::velocity, G->v_forward * 600.0f);
			// missile.velocity += vrProjectileVelocity(xHand, VR_PROJK_LOBBED);
		}
		QSETV (OFS_RETURN, qc::vrProjectileVelocity (self, xHand, G->TRUE_));
		Ent (missile).set (&qfields::velocity, E (missile)->velocity + QV (OFS_RETURN));
		// else
		// if(tmpAngles_x)
	}
	else if (v0.x != 0.0f)
	{
		// missile.velocity = v_forward*600 + v_up * 200 + crandom()*v_right*10 + crandom()*v_up*10;
		v1 = (G->v_forward * 600.0f) + (G->v_up * 200.0f);
		F (OFS_RETURN) = qc::crandom ();
		v1 = v1 + ((F (OFS_RETURN) * G->v_right) * 10.0f);
		F (OFS_RETURN) = qc::crandom ();
		Ent (missile).set (&qfields::velocity, v1 + ((F (OFS_RETURN) * G->v_up) * 10.0f));
		// else
		// missile.velocity = v_forward * 600;
	}
	else
	{
		Ent (missile).set (&qfields::velocity, G->v_forward * 600.0f);
		// missile.velocity_z = 200;
		QSETF (missile, fld::velocity_z, 199303, 200.0f);
		// missile.avelocity = '300 300 300';
	}
	Ent (missile).set (&qfields::avelocity, glm::vec3 (300.0f, 300.0f, 300.0f));
	// missile.angles = vectoangles(missile.velocity);
	Ent (missile).set (&qfields::angles, bi::vectoangles (E (missile)->velocity));
	// missile.touch = GrenadeTouch;
	Ent (missile).set (&qfields::touch, G->GrenadeTouch);
	// missile.nextthink = time + VR_Grenade_Fuse(); // (every grenade's: the hand grenade's and the ogre's too)
	F (OFS_RETURN) = qc::VR_Grenade_Fuse ();
	Ent (missile).set (&qfields::nextthink, G->time + F (OFS_RETURN));
	// missile.think = GrenadeExplode;
	Ent (missile).set (&qfields::think, G->GrenadeExplode);
	// setmodel(missile, "progs/grenade.mdl");
	bi::setmodel (Ent (missile), qstr::progs_grenade_mdl);
	// setsize(missile, '0 0 0', '0 0 0');
	bi::setsize (Ent (missile), glm::vec3 (0.0f, 0.0f, 0.0f), glm::vec3 (0.0f, 0.0f, 0.0f));
	// setorigin(missile, VRGetMuzzlePos(xHand));
	bi::setorigin (Ent (missile),
	               (self->muzzlepos * float (xHand != G->cVR_OffHand)) +
	                   (self->offmuzzlepos * float (xHand == G->cVR_OffHand)));
	// VR_ShotLaunched(missile, xHand); // behind what the muzzle is inside (VR_ShotPlace)
	qc::VR_ShotLaunched (self, Ent (missile), xHand);
	// VR_Stealth_GrazeMissile(missile); // QVR: its line passing near a monster alerts it (vr_stealth.qc)
	qc::VR_Stealth_GrazeMissile (Ent (missile));
	// VR_Grenade_Make(missile, GrenadeExplode, missile.nextthink - time, TRUE); // QVR: catchable too with vr_grenade_catch 2
	qc::VR_Grenade_Make (Ent (missile), G->GrenadeExplode, E (missile)->nextthink - G->time, G->TRUE_);
	// return missile;
	return Ent (missile);
}

// weapons.qc:3316
void W_FireGrenade (float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::W_FireGrenade);
	const Ent self = game::self ();
	// delAmmoOrClipAndUpdateCounter(xHand, AID_ROCKETS, 1);
	qc::delAmmoOrClipAndUpdateCounter (self, xHand, G->QVR_HS_LEFT_SHOULDER_HOLSTER_, 1.0f);
	// sound(self, VRGetGunChannel(xHand), "weapons/grenade.wav", 1, ATTN_NORM);
	qc::sound (G->self,
	           (xHand != G->cVR_OffHand) + (G->AID_LAVA_NAILS_ * (xHand == G->cVR_OffHand)),
	           qstr::weapons_grenade_wav,
	           1.0f,
	           G->TRUE_);
	// self.punchangle_x = -2;
	QSETF (G->self, fld::punchangle_x, 199363, -2.0f);
	// VR_FireGrenadeMissile(xHand);
	qc::VR_FireGrenadeMissile (xHand);
	// VR_WeaponFired(xHand); // VR: its drawn kick and muzzle flash (vr_weaponfx.cpp)
	qc::VR_WeaponFired (self, xHand);
	// VRGunHaptic(xHand, 0.4, 75, 1.0);
	qc::VRGunHaptic (self, xHand, 0.400000006f, 75.0f, 1.0f);
	// particle2(VRGetMuzzlePos(xHand), '0 0 0', QVR_PARTICLE_PRESET_GUNSMOKE, 2);
	bi::particle2 ((self->muzzlepos * float (xHand != G->cVR_OffHand)) +
	                   (self->offmuzzlepos * float (xHand == G->cVR_OffHand)),
	               glm::vec3 (0.0f, 0.0f, 0.0f),
	               G->QVR_HS_RIGHT_HIP_HOLSTER_,
	               2.0f);
	// };
}

// weapons.qc:3331
void ProximityExplode ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ProximityExplode);
	// T_RadiusDamage(self, self.owner, VR_WpnDmg(self.owner, cvarh_vr_dmg_proximity, 95), world);
	F (OFS_PARM0) = E (G->self)->owner.bits ();
	F (OFS_PARM1) = G->cvarh_vr_dmg_proximity;
	F (OFS_PARM2) = 95.0f;
	QCPP_CALL (199389, 3, qct::VR_WpnDmg);
	F (OFS_PARM1) = E (G->self)->owner.bits ();
	I (OFS_PARM0) = G->self.ofs ();
	F (OFS_PARM2) = F (OFS_RETURN);
	I (OFS_PARM3) = G->world.ofs ();
	QCPP_CALL (199394, 4, qct::T_RadiusDamage);
	// WriteByte(MSG_BROADCAST, SVC_TEMPENTITY);
	qc::WriteByte (to::everyoneLossy (), G->SVC_TEMPENTITY_);
	// WriteByte(MSG_BROADCAST, TE_EXPLOSION);
	qc::WriteByte (to::everyoneLossy (), G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// WriteVec3(MSG_BROADCAST, self.origin);
	qc::WriteVec3 (to::everyoneLossy (), E (G->self)->origin);
	// BecomeExplosion();
	qc::BecomeExplosion (game::self ());
	// };
}

// weapons.qc:3349
void ProximityGrenadeExplode (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ProximityGrenadeExplode);
	// self.takedamage = DAMAGE_NO;
	self.set (&qfields::takedamage, 0.0f);
	// NumProximityGrenades = NumProximityGrenades - 1;
	G->NumProximityGrenades = G->NumProximityGrenades - 1.0f;
	// self.deathtype = "exploding";
	self.set (&qfields::deathtype, qstr::exploding);
	// self.nextthink = time + 0.1;
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	// self.owner = self.lastvictim;
	self.set (&qfields::owner, self->lastvictim);
	// self.think = ProximityExplode;
	self.set (&qfields::think, G->ProximityExplode);
	// };
}

// weapons.qc:3364
void ProximityGrenadeTouch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ProximityGrenadeTouch);
	float t0;
	// if(other == self)
	if (G->other == G->self)
	{
		// return;
		return;
	}
	// if(other.classname == self.classname)
	if (QCPP_SEQ (E (G->other)->classname, E (G->self)->classname))
	{
		// return;
		return;
	}
	// self.movetype = MOVETYPE_TOSS;
	game::self ().set (&qfields::movetype, G->QVR_HS_RIGHT_HIP_HOLSTER_);
	// if(self.state == 1)
	if (E (G->self)->state == 1.0f)
	{
		// return;
		return;
	}
	// if(vlen(other.velocity) > 0)
	t0 = qbi::vlen (E (G->other)->velocity) > 0.0f;
	if (QI (t0))
	{
		// VR_Proj_Begin(QVR_PROJ_BLAST, 0); // VR: every projectile's hit (weapons.qc VR_Proj_Begin)
		qc::VR_Proj_Begin (game::self (), G->QVR_HS_LEFT_SHOULDER_HOLSTER_, 0.0f);
		// ProximityGrenadeExplode();
		const gibblast::DirectScope directHit (G->other, G->self, Ent (QI (E (G->self)->owner.bits ())));
		qc::ProximityGrenadeExplode (game::self ());
		// self.think();
		QCALLD (E (G->self)->think);
		// return;
		return;
	}
	// if(other.takedamage == DAMAGE_AIM)
	if (E (G->other)->takedamage == G->VR_ATT_DAGGER_)
	{
		// ProximityGrenadeExplode();
		const gibblast::DirectScope directHit (G->other, G->self, Ent (QI (E (G->self)->owner.bits ())));
		qc::ProximityGrenadeExplode (game::self ());
		// self.think();
		QCALLD (E (G->self)->think);
		// return;
		return;
	}
	// sound(self, CHAN_WEAPON, "weapons/bounce.wav", 1, ATTN_NORM); // bounce sound
	qc::sound (G->self, G->TRUE_, qstr::weapons_bounce_wav, 1.0f, G->TRUE_);
	// self.movetype = MOVETYPE_NONE;
	game::self ().set (&qfields::movetype, 0.0f);
	// setsize(self, '-8 -8 -8', '8 8 8');
	bi::setsize (G->self, glm::vec3 (-8.0f, -8.0f, -8.0f), glm::vec3 (8.0f, 8.0f, 8.0f));
	// self.state = 1;
	game::self ().set (&qfields::state, 1.0f);
	// self.spawnmaster = other;
	game::self ().set (&qfields::spawnmaster, G->other);
	// };
}

// weapons.qc:3400
void ProximityBomb ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ProximityBomb);
	float blowup, t0, t1;
	int head;
	// if((time > self.delay) || (NumProximityGrenades > 15) || (vlen(self.spawnmaster.velocity)>0))
	t1 = G->NumProximityGrenades > 15.0f;
	t0 = (G->time > E (G->self)->delay) || t1;
	if (!QI (t0))
	{
		t1 = qbi::vlen (E (E (G->self)->spawnmaster)->velocity) > 0.0f;
	}
	if (t0 || t1)
	{
		// ProximityGrenadeExplode();
		qc::ProximityGrenadeExplode (game::self ());
		// self.think();
		QCALLD (E (G->self)->think);
		// return;
		return;
	}
	// self.owner = world;
	game::self ().set (&qfields::owner, G->world);
	// self.takedamage = DAMAGE_YES;
	game::self ().set (&qfields::takedamage, G->TRUE_);
	// head = findradius(self.origin, 140);
	RadiusList inRange (E (G->self)->origin, 140.0f);
	head = inRange.next ();
	// blowup = 0;
	blowup = 0.0f;
	// while(head)
	for (;;)
	{
		frame.loop ();
		if (!head)
			break;
		// if((head != self) && (head.health > 0) && (head.flags & (FL_CLIENT|FL_MONSTER)) && (head.classname!=self.classname))
		t0 = head != G->self.ofs ();
		if (QI (t0))
		{
			t1 = E (head)->health > 0.0f;
		}
		t0 = t0 && t1;
		if (QI (t0))
		{
			t1 = (float)((int)E (head)->flags & (int)40.0f);
		}
		if ((t0 && t1) && QCPP_SNE (E (head)->classname, E (G->self)->classname))
		{
			// blowup = 1;
			blowup = 1.0f;
		}
		// if((head.classname == self.classname) && (head.state==0))
		t1 = E (G->self)->classname.bits ();
		t0 = QCPP_SEQ (E (head)->classname, QI (t1));
		if (QI (t0))
		{
			t1 = E (head)->state == 0.0f;
		}
		if (t0 && t1)
		{
			// blowup = 1;
			blowup = 1.0f;
		}
		// traceline(self.origin,head.origin,TRUE,self);
		bi::traceline (E (G->self)->origin, E (head)->origin, G->TRUE_, G->self);
		// if(trace_fraction != 1.0)
		if (G->trace_fraction != 1.0f)
		{
			// blowup = 0;
			blowup = 0.0f;
		}
		// if(blowup==1)
		if (blowup == 1.0f)
		{
			// sound(self, CHAN_WEAPON, "hipweap/proxwarn.wav", 1, ATTN_NORM);
			qc::sound (G->self, G->TRUE_, qstr::hipweap_proxwarn_wav, 1.0f, G->TRUE_);
			// ProximityGrenadeExplode();
			qc::ProximityGrenadeExplode (game::self ());
			// self.nextthink = time + 0.5;
			game::self ().set (&qfields::nextthink, G->time + 0.5f);
			// return;
			return;
		}
		// head = head.chain;
		head = inRange.next ();
	}
	// }
	// self.nextthink = time + 0.25;
	game::self ().set (&qfields::nextthink, G->time + 0.25f);
	// };
}

// weapons.qc:3442
void W_FireProximityGrenade (float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::W_FireProximityGrenade);
	const Ent self = game::self ();
	float t5;
	int missile, t6;
	glm::vec3 v0, v1;
	// NumProximityGrenades = NumProximityGrenades + 1;
	G->NumProximityGrenades = G->NumProximityGrenades + 1.0f;
	// delAmmoOrClipAndUpdateCounter(xHand, AID_ROCKETS, 1);
	qc::delAmmoOrClipAndUpdateCounter (self, xHand, G->QVR_HS_LEFT_SHOULDER_HOLSTER_, 1.0f);
	// sound(self, VRGetGunChannel(xHand), "hipweap/proxbomb.wav", 1, ATTN_NORM);
	qc::sound (G->self,
	           (xHand != G->cVR_OffHand) + (G->AID_LAVA_NAILS_ * (xHand == G->cVR_OffHand)),
	           qstr::hipweap_proxbomb_wav,
	           1.0f,
	           G->TRUE_);
	// self.punchangle_x = -2;
	QSETF (G->self, fld::punchangle_x, 199561, -2.0f);
	// missile = spawn();
	missile = bi::spawn ().ofs ();
	// missile.owner = self;
	Ent (missile).set (&qfields::owner, G->self);
	// missile.lastvictim = self;
	Ent (missile).set (&qfields::lastvictim, G->self);
	// missile.movetype = MOVETYPE_TOSS;
	Ent (missile).set (&qfields::movetype, G->QVR_HS_RIGHT_HIP_HOLSTER_);
	// missile.solid = SOLID_BBOX;
	Ent (missile).set (&qfields::solid, G->VR_ATT_DAGGER_);
	// missile.classname = "proximity_grenade";
	Ent (missile).set (&qfields::classname, qstr::proximity_grenade);
	// missile.takedamage = DAMAGE_NO;
	Ent (missile).set (&qfields::takedamage, 0.0f);
	// missile.health = 5;
	Ent (missile).set (&qfields::health, 5.0f);
	// missile.state = 0;
	Ent (missile).set (&qfields::state, 0.0f);
	// tmpAngles = VRGetWeaponFireRot(xHand);
	v0 = qc::VRGetWeaponFireRot (self, xHand);
	// makevectors(tmpAngles);
	bi::makevectors (v0);
	// if(VRHandsTracked(self))
	if (!((!(float)((int)self->vrbits0 & (int)G->QVR_VRBITS0_HANDSTRACKED_)) != 0.0f))
	{
		// if(tmpAngles_x)
		if (v0.x != 0.0f)
		{
			// missile.velocity = v_forward*600 + crandom()*v_right*10 + crandom()*v_up*10;
			v1 = G->v_forward * 600.0f;
			F (OFS_RETURN) = qc::crandom ();
			v1 = v1 + ((F (OFS_RETURN) * G->v_right) * 10.0f);
			F (OFS_RETURN) = qc::crandom ();
			Ent (missile).set (&qfields::velocity, v1 + ((F (OFS_RETURN) * G->v_up) * 10.0f));
			// else
			// missile.velocity = v_forward * 600;
		}
		else
		{
			Ent (missile).set (&qfields::velocity, G->v_forward * 600.0f);
			// missile.velocity += vrProjectileVelocity(xHand, VR_PROJK_LOBBED);
		}
		QSETV (OFS_RETURN, qc::vrProjectileVelocity (self, xHand, G->TRUE_));
		Ent (missile).set (&qfields::velocity, E (missile)->velocity + QV (OFS_RETURN));
		// else
		// if(tmpAngles_x)
	}
	else if (v0.x != 0.0f)
	{
		// missile.velocity = v_forward*600 + v_up * 200 + crandom()*v_right*10 + crandom()*v_up*10;
		v1 = (G->v_forward * 600.0f) + (G->v_up * 200.0f);
		F (OFS_RETURN) = qc::crandom ();
		v1 = v1 + ((F (OFS_RETURN) * G->v_right) * 10.0f);
		F (OFS_RETURN) = qc::crandom ();
		Ent (missile).set (&qfields::velocity, v1 + ((F (OFS_RETURN) * G->v_up) * 10.0f));
		// else
		// missile.velocity = v_forward * 600;
	}
	else
	{
		Ent (missile).set (&qfields::velocity, G->v_forward * 600.0f);
		// missile.velocity_z = 200;
		QSETF (missile, fld::velocity_z, 199635, 200.0f);
		// missile.avelocity = '100 600 100';
	}
	Ent (missile).set (&qfields::avelocity, glm::vec3 (100.0f, 600.0f, 100.0f));
	// missile.angles = vectoangles(missile.velocity);
	Ent (missile).set (&qfields::angles, bi::vectoangles (E (missile)->velocity));
	// missile.touch = ProximityGrenadeTouch;
	Ent (missile).set (&qfields::touch, G->ProximityGrenadeTouch);
	// missile.nextthink = time + 2;
	Ent (missile).set (&qfields::nextthink, G->time + 2.0f);
	// missile.delay = time + 15 + (10*random());
	t5 = G->time + 15.0f;
	t6 = QI (10.0f * qbi::random ());
	t5 = t5 + QF (t6);
	Ent (missile).set (&qfields::delay, t5);
	// missile.think = ProximityBomb;
	Ent (missile).set (&qfields::think, G->ProximityBomb);
	// missile.th_die = ProximityGrenadeExplode;
	Ent (missile).set (&qfields::th_die, G->ProximityGrenadeExplode);
	// setmodel(missile, "progs/proxbomb.mdl");
	bi::setmodel (Ent (missile), qstr::progs_proxbomb_mdl);
	// setorigin(missile, VRGetMuzzlePos(xHand));
	bi::setorigin (Ent (missile),
	               (self->muzzlepos * float (xHand != G->cVR_OffHand)) +
	                   (self->offmuzzlepos * float (xHand == G->cVR_OffHand)));
	// VR_ShotLaunched(missile, xHand); // behind what the muzzle is inside (VR_ShotPlace)
	qc::VR_ShotLaunched (self, Ent (missile), xHand);
	// VR_Stealth_GrazeMissile(missile); // QVR: its line passing near a monster alerts it (vr_stealth.qc)
	qc::VR_Stealth_GrazeMissile (Ent (missile));
	// setsize(missile, '-1 -1 -1', '1 1 1');
	bi::setsize (Ent (missile), glm::vec3 (-1.0f, -1.0f, -1.0f), glm::vec3 (1.0f, 1.0f, 1.0f));
	// VR_WeaponFired(xHand); // VR: its drawn kick and muzzle flash (vr_weaponfx.cpp)
	qc::VR_WeaponFired (self, xHand);
	// VRGunHaptic(xHand, 0.4, 75, 1.0);
	qc::VRGunHaptic (self, xHand, 0.400000006f, 75.0f, 1.0f);
	// particle2(VRGetMuzzlePos(xHand), '0 0 0', QVR_PARTICLE_PRESET_GUNSMOKE, 2);
	bi::particle2 ((self->muzzlepos * float (xHand != G->cVR_OffHand)) +
	                   (self->offmuzzlepos * float (xHand == G->cVR_OffHand)),
	               glm::vec3 (0.0f, 0.0f, 0.0f),
	               G->QVR_HS_RIGHT_HIP_HOLSTER_,
	               2.0f);
	// };
}

// weapons.qc:3528
float VR_NailSpeed ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_NailSpeed);
	// return max(100, cvar_hget(cvarh_vr_nail_speed));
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
	int newmis;
	glm::vec3 v0;
	// newmis = spawn();
	newmis = bi::spawn ().ofs ();
	// newmis.owner = self;
	Ent (newmis).set (&qfields::owner, G->self);
	// VR_AI_Tag(newmis);
	qc::VR_AI_Tag (game::self (), Ent (newmis));
	// newmis.movetype = MOVETYPE_FLYMISSILE;
	Ent (newmis).set (&qfields::movetype, G->QVR_HS_RIGHT_UPPER_HOLSTER_);
	// newmis.solid = SOLID_BBOX;
	Ent (newmis).set (&qfields::solid, G->VR_ATT_DAGGER_);
	// newmis.angles = vectoangles(dir);
	Ent (newmis).set (&qfields::angles, bi::vectoangles (dir));
	// newmis.touch = spike_touch;
	Ent (newmis).set (&qfields::touch, G->spike_touch);
	// newmis.vr_ags_kind = QVR_AGS_NAIL + 1; // VR: a nail, whatever touch it gets (vr_armedgrunt_shot.qc VR_AGS_ProjKind)
	Ent (newmis).set (&qfields::vr_ags_kind, 2.0f);
	// newmis.classname = "spike";
	Ent (newmis).set (&qfields::classname, qstr::spike);
	// newmis.think = SUB_Remove;
	Ent (newmis).set (&qfields::think, G->SUB_Remove);
	// newmis.nextthink = time + 6;
	Ent (newmis).set (&qfields::nextthink, G->time + 6.0f);
	// setmodel(newmis, "progs/spike.mdl");
	bi::setmodel (Ent (newmis), qstr::progs_spike_mdl);
	// setsize(newmis, VEC_ORIGIN, VEC_ORIGIN);
	bi::setsize (Ent (newmis), G->VEC_ORIGIN_, G->VEC_ORIGIN_);
	// setorigin(newmis, org);
	bi::setorigin (Ent (newmis), org);
	// newmis.velocity = dir * VR_NailSpeed(); // QVR: 1750 until round 23 (id's 1000)
	v0 = dir * qc::VR_NailSpeed ();
	Ent (newmis).set (&qfields::velocity, v0);
	// VR_ShotPush_Launch(newmis, QVR_SHOTPUSH_NAIL); // VR: pushes the prop it hits or flies through
	qc::VR_ShotPush_Launch (Ent (newmis), G->VR_ATT_DAGGER_);
	// VR_Stealth_GrazeMissile(newmis); // QVR: its line passing near a monster alerts it (vr_stealth.qc)
	qc::VR_Stealth_GrazeMissile (Ent (newmis));
	// return newmis;
	return Ent (newmis);
}

// weapons.qc:3563
void W_FireSuperSpikes (float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::W_FireSuperSpikes);
	const Ent self = game::self ();
	int newmis;
	glm::vec3 dir;
	// sound(self, VRGetGunChannel(xHand), "weapons/spike2.wav", 1, ATTN_NORM);
	qc::sound (G->self,
	           (xHand != G->cVR_OffHand) + (G->AID_LAVA_NAILS_ * (xHand == G->cVR_OffHand)),
	           qstr::weapons_spike2_wav,
	           1.0f,
	           G->TRUE_);
	// VRSetAttackFinished(xHand, time + 0.2);
	qc::VRSetAttackFinished (self, xHand, G->time + 0.200000003f);
	// delAmmoOrClipAndUpdateCounter(xHand, AID_NAILS, 2);
	qc::delAmmoOrClipAndUpdateCounter (self, xHand, G->VR_ATT_DAGGER_, 2.0f);
	// makeforward(VRGetWeaponFireRot(xHand));
	bi::makeforward (qc::VRGetWeaponFireRot (self, xHand));
	// dir = v_forward;
	dir = G->v_forward;
	// newmis = launch_spike(VRGetMuzzlePos(xHand), dir);
	newmis = qc::launch_spike ((self->muzzlepos * float (xHand != G->cVR_OffHand)) +
	                               (self->offmuzzlepos * float (xHand == G->cVR_OffHand)),
	                           dir)
	             .ofs ();
	// VR_ShotLaunched(newmis, xHand); // behind what the muzzle is inside (VR_ShotPlace)
	qc::VR_ShotLaunched (self, Ent (newmis), xHand);
	// newmis.touch = superspike_touch;
	Ent (newmis).set (&qfields::touch, G->superspike_touch);
	// newmis.vr_shot_push_kind = QVR_SHOTPUSH_SUPERNAIL;
	Ent (newmis).set (&qfields::vr_shot_push_kind, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// setmodel(newmis, "progs/s_spike.mdl");
	bi::setmodel (Ent (newmis), qstr::progs_s_spike_mdl);
	// setsize(newmis, VEC_ORIGIN, VEC_ORIGIN);
	bi::setsize (Ent (newmis), G->VEC_ORIGIN_, G->VEC_ORIGIN_);
	// newmis.velocity += vrProjectileVelocity(xHand, VR_PROJK_FAST);
	QSETV (OFS_RETURN, qc::vrProjectileVelocity (self, xHand, G->cVR_OffHand));
	Ent (newmis).set (&qfields::velocity, E (newmis)->velocity + QV (OFS_RETURN));
	// VR_Burn_NailLaunched(newmis); // VR: through a torch's flame, a lava nail (vr_burning.qc)
	qc::VR_Burn_NailLaunched (Ent (newmis));
	// self.punchangle_x = -2;
	QSETF (G->self, fld::punchangle_x, 199806, -2.0f);
	// VR_WeaponFired(xHand); // VR: its drawn kick and muzzle flash (vr_weaponfx.cpp)
	qc::VR_WeaponFired (self, xHand);
	// VRGunHaptic(xHand, 0.05, 150, 1.0);
	qc::VRGunHaptic (self, xHand, 0.0500000007f, 150.0f, 1.0f);
	// particle2(VRGetMuzzlePos(xHand), '0 0 0', QVR_PARTICLE_PRESET_GUNSMOKE, 1);
	bi::particle2 ((self->muzzlepos * float (xHand != G->cVR_OffHand)) +
	                   (self->offmuzzlepos * float (xHand == G->cVR_OffHand)),
	               glm::vec3 (0.0f, 0.0f, 0.0f),
	               G->QVR_HS_RIGHT_HIP_HOLSTER_,
	               1.0f);
	// };
}

// weapons.qc:3592
void W_FireSpikes (float xHand, float ox)
{
	QCPP_VM ();
	const FnFrame frame (fnum::W_FireSpikes);
	const Ent self = game::self ();
	float t0;
	int newmis;
	glm::vec3 dir, v4, v7;
	// makevectors(VRGetWeaponFireRot(xHand));
	bi::makevectors (qc::VRGetWeaponFireRot (self, xHand));
	// if(getCurrentAmmoOrClip(xHand) >= 2 && VRGetWeapon(xHand) == WID_SUPER_NAILGUN)
	if (qc::getCurrentAmmoOrClip (self, xHand) >= 2.0f &&
	    ((self->weapon * (xHand != G->cVR_OffHand)) + (self->weapon2 * (xHand == G->cVR_OffHand))) == 7.0f)
	{
		// W_FireSuperSpikes(xHand);
		qc::W_FireSuperSpikes (xHand);
		// return;
		return;
	}
	// if(getCurrentAmmoOrClip(xHand) < 1)
	t0 = qc::getCurrentAmmoOrClip (self, xHand) < 1.0f;
	if (QI (t0))
	{
		// return;
		return;
	}
	// sound(self, VRGetGunChannel(xHand), "weapons/rocket1i.wav", 1, ATTN_NORM);
	qc::sound (G->self,
	           (xHand != G->cVR_OffHand) + (G->AID_LAVA_NAILS_ * (xHand == G->cVR_OffHand)),
	           qstr::weapons_rocket1i_wav,
	           1.0f,
	           G->TRUE_);
	// VRSetAttackFinished(xHand, time + 0.2);
	qc::VRSetAttackFinished (self, xHand, G->time + 0.200000003f);
	// delAmmoOrClipAndUpdateCounter(xHand, AID_NAILS, 1);
	qc::delAmmoOrClipAndUpdateCounter (self, xHand, G->VR_ATT_DAGGER_, 1.0f);
	// dir = v_forward;
	dir = G->v_forward;
	// newmis = launch_spike(VRGetMuzzlePos(xHand) + v_right*ox, dir);
	v4 = (self->muzzlepos * float (xHand != G->cVR_OffHand)) + (self->offmuzzlepos * float (xHand == G->cVR_OffHand));
	newmis = qc::launch_spike (v4 + (G->v_right * ox), dir).ofs ();
	// VR_ShotLaunched(newmis, xHand); // behind what the muzzle is inside (VR_ShotPlace)
	qc::VR_ShotLaunched (self, Ent (newmis), xHand);
	// newmis.velocity += vrProjectileVelocity(xHand, VR_PROJK_FAST);
	QSETV (OFS_RETURN, qc::vrProjectileVelocity (self, xHand, G->cVR_OffHand));
	Ent (newmis).set (&qfields::velocity, E (newmis)->velocity + QV (OFS_RETURN));
	// VR_Burn_NailLaunched(newmis); // VR: through a torch's flame, a lava nail (vr_burning.qc)
	qc::VR_Burn_NailLaunched (Ent (newmis));
	// self.punchangle_x = -2;
	QSETF (G->self, fld::punchangle_x, 199896, -2.0f);
	// VR_WeaponFired(xHand); // VR: its drawn kick and muzzle flash (vr_weaponfx.cpp)
	qc::VR_WeaponFired (self, xHand);
	// VRGunHaptic(xHand, 0.05, 150, 1.0);
	qc::VRGunHaptic (self, xHand, 0.0500000007f, 150.0f, 1.0f);
	// particle2(VRGetMuzzlePos(xHand) + v_right*ox, '0 0 0', QVR_PARTICLE_PRESET_GUNSMOKE, 1);
	v7 = (self->muzzlepos * float (xHand != G->cVR_OffHand)) + (self->offmuzzlepos * float (xHand == G->cVR_OffHand));
	bi::particle2 (v7 + (G->v_right * ox), glm::vec3 (0.0f, 0.0f, 0.0f), G->QVR_HS_RIGHT_HIP_HOLSTER_, 1.0f);
	// };
}

// weapons.qc:3627
void spike_bullethole (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::spike_bullethole);
	// if(trace_ent == world)
	if (G->trace_ent == G->world)
	{
		// placebullethole(trace_endpos);
		qc::placebullethole (self, G->trace_endpos);
	}
	// }
}

// weapons.qc:3637
void makevectors_mdl (glm::vec3 ang)
{
	QCPP_VM ();
	const FnFrame frame (fnum::makevectors_mdl);
	// ang_x *= -1;
	ang.x = ang.x * -1.0f;
	// makevectors(ang);
	bi::makevectors (ang);
	// }
}

// weapons.qc:3643
void makeforward_mdl (glm::vec3 ang)
{
	QCPP_VM ();
	const FnFrame frame (fnum::makeforward_mdl);
	// ang_x *= -1;
	ang.x = ang.x * -1.0f;
	// makeforward(ang);
	bi::makeforward (ang);
	// }
}

// weapons.qc:3649
void spike_touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::spike_touch);
	float adjDmg, bleed, t0;
	// bleed = FALSE;
	bleed = G->cVR_OffHand;
	// if(VR_OwnerSpared(other)) // (QVR: through a teleporter it hits you)
	t0 = qc::VR_OwnerSpared (game::self (), G->other) != 0.0f;
	if (QI (t0))
	{
		// return;
		return;
	}
	// if(other.solid == SOLID_TRIGGER)
	if (E (G->other)->solid == G->TRUE_)
	{
		// return;    // trigger field, do nothing
		return;
	}
	// if(pointcontents(self.origin) == CONTENT_SKY)
	if (bi::pointcontents (E (G->self)->origin) == G->CONTENT_SKY_)
	{
		// remove(self);
		bi::remove (G->self);
		// return;
		return;
	}
	// VR_Proj_Begin(QVR_PROJ_BOLT, VR_WpnDmg(self.owner, cvarh_vr_dmg_nail, 9));
	F (OFS_RETURN) = qc::VR_WpnDmg (Ent (QI (E (G->self)->owner.bits ())), G->cvarh_vr_dmg_nail, 9.0f);
	qc::VR_Proj_Begin (game::self (), G->TRUE_, F (OFS_RETURN));
	// makeforward_mdl(self.angles);
	qc::makeforward_mdl (E (G->self)->angles);
	// if(other.takedamage)
	if (E (G->other)->takedamage != 0.0f)
	{
		// adjDmg = VR_WpnDmg(self.owner, cvarh_vr_dmg_nail, 9) * vr_proj_factor; // (its part: VR_Proj_Begin)
		F (OFS_RETURN) = qc::VR_WpnDmg (Ent (QI (E (G->self)->owner.bits ())), G->cvarh_vr_dmg_nail, 9.0f);
		adjDmg = F (OFS_RETURN) * G->vr_proj_factor;
		// if(T_Damage(other, self, self.owner, adjDmg) || VR_Rope_Is(other)) // (ropes8c: a chain's or a pole's sparks or splinters)
		t0 = qc::T_Damage (G->other, G->self, Ent (QI (E (G->self)->owner.bits ())), adjDmg);
		if (!(t0 != 0.0f))
		{
			F (OFS_RETURN) = qc::VR_Rope_Is (G->other);
		}
		if (t0 || F (OFS_RETURN))
		{
			// spawn_touchblood (adjDmg);
			qc::spawn_touchblood (game::self (), adjDmg);
			// bleed = TRUE;
			bleed = G->TRUE_;
		}
		// AD_NailPierce(other); // AD support: AD's Nail Piercer: the nail on through the body (vr_ad_items.qc)
		qc::AD_NailPierce (G->other);
	}
	// if(!bleed)
	if (!QI (bleed))
	{
		// WriteByte(MSG_BROADCAST, SVC_TEMPENTITY);
		qc::WriteByte (to::everyoneLossy (), G->SVC_TEMPENTITY_);
		// if(self.classname == "wizspike")
		if (QCPP_SEQ (E (G->self)->classname, qstr::wizspike))
		{
			// WriteByte(MSG_BROADCAST, TE_WIZSPIKE);
			qc::WriteByte (to::everyoneLossy (), G->AID_PLASMA_);
			// else if(self.classname == "knightspike")
		}
		else if (QCPP_SEQ (E (G->self)->classname, qstr::knightspike))
		{
			// WriteByte(MSG_BROADCAST, TE_KNIGHTSPIKE);
			qc::WriteByte (to::everyoneLossy (), G->FL_CLIENT_);
			// else
			// spike_bullethole();
		}
		else
		{
			qc::spike_bullethole (game::self ());
			// WriteByte(MSG_BROADCAST, TE_SPIKE);
			qc::WriteByte (to::everyoneLossy (), G->cVR_OffHand);
			// WriteVec3(MSG_BROADCAST, self.origin);
		}
		qc::WriteVec3 (to::everyoneLossy (), E (G->self)->origin);
	}
	// VR_Proj_End();
	qc::VR_Proj_End ();
	// remove(self);
	bi::remove (G->self);
	// };
}

// weapons.qc:3708
void superspike_touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::superspike_touch);
	float adjDmg, bleed, t0;
	// bleed = FALSE;
	bleed = G->cVR_OffHand;
	// if(VR_OwnerSpared(other)) // (QVR: through a teleporter it hits you)
	t0 = qc::VR_OwnerSpared (game::self (), G->other) != 0.0f;
	if (QI (t0))
	{
		// return;
		return;
	}
	// if(other.solid == SOLID_TRIGGER)
	if (E (G->other)->solid == G->TRUE_)
	{
		// return;    // trigger field, do nothing
		return;
	}
	// if(pointcontents(self.origin) == CONTENT_SKY)
	if (bi::pointcontents (E (G->self)->origin) == G->CONTENT_SKY_)
	{
		// remove(self);
		bi::remove (G->self);
		// return;
		return;
	}
	// VR_Proj_Begin(QVR_PROJ_BOLT, VR_WpnDmg(self.owner, cvarh_vr_dmg_super_nail, 18));
	F (OFS_RETURN) = qc::VR_WpnDmg (Ent (QI (E (G->self)->owner.bits ())), G->cvarh_vr_dmg_super_nail, 18.0f);
	qc::VR_Proj_Begin (game::self (), G->TRUE_, F (OFS_RETURN));
	// makeforward_mdl(self.angles);
	qc::makeforward_mdl (E (G->self)->angles);
	// if(other.takedamage)
	if (E (G->other)->takedamage != 0.0f)
	{
		// adjDmg = VR_WpnDmg(self.owner, cvarh_vr_dmg_super_nail, 18) * vr_proj_factor; // (its part: VR_Proj_Begin)
		F (OFS_RETURN) = qc::VR_WpnDmg (Ent (QI (E (G->self)->owner.bits ())), G->cvarh_vr_dmg_super_nail, 18.0f);
		adjDmg = F (OFS_RETURN) * G->vr_proj_factor;
		// if(T_Damage(other, self, self.owner, adjDmg) || VR_Rope_Is(other)) // (ropes8c: a chain's or a pole's sparks or splinters)
		t0 = qc::T_Damage (G->other, G->self, Ent (QI (E (G->self)->owner.bits ())), adjDmg);
		if (!(t0 != 0.0f))
		{
			F (OFS_RETURN) = qc::VR_Rope_Is (G->other);
		}
		if (t0 || F (OFS_RETURN))
		{
			// spawn_touchblood (adjDmg);
			qc::spawn_touchblood (game::self (), adjDmg);
			// bleed = VR_Rope_Is(other);
			bleed = qc::VR_Rope_Is (G->other);
		}
		// AD_NailPierce(other); // AD support: AD's Nail Piercer (vr_ad_items.qc)
		qc::AD_NailPierce (G->other);
	}
	// if(!bleed)
	if (!QI (bleed))
	{
		// spike_bullethole();
		qc::spike_bullethole (game::self ());
		// WriteByte(MSG_BROADCAST, SVC_TEMPENTITY);
		qc::WriteByte (to::everyoneLossy (), G->SVC_TEMPENTITY_);
		// WriteByte(MSG_BROADCAST, TE_SUPERSPIKE);
		qc::WriteByte (to::everyoneLossy (), G->TRUE_);
		// WriteVec3(MSG_BROADCAST, self.origin);
		qc::WriteVec3 (to::everyoneLossy (), E (G->self)->origin);
	}
	// VR_Proj_End();
	qc::VR_Proj_End ();
	// remove(self);
	bi::remove (G->self);
	// };
}

// weapons.qc:3768
void W_SetCurrentAmmoImpl (float xWeapon, float xWeaponFlags, int xCurrentAmmo, int xModel, int xFrame)
{
	QCPP_VM ();
	const FnFrame frame (fnum::W_SetCurrentAmmoImpl);
	// *xCurrentAmmo = WeaponIdToAmmoId(xWeapon, xWeaponFlags);
	F (OFS_RETURN) = qc::WeaponIdToAmmoId (xWeapon, xWeaponFlags);
	QCPP_STOREP (xCurrentAmmo, I (OFS_RETURN));
	// *xModel = WeaponIdToModel(xWeapon, xWeaponFlags);
	I (OFS_RETURN) = qc::WeaponIdToModel (xWeapon, xWeaponFlags).id ();
	QCPP_STOREP (xModel, I (OFS_RETURN));
	// *xFrame = 0;
	QCPP_STOREP (xFrame, I (616));
	// };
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
	// player_run(xHand); // get out of any weapon firing states
	qc::player_run (self, xHand);
	// VRSetWeaponFrame(xHand, 0);
	qc::VRSetWeaponFrame (self, xHand, 0.0f);
	// xOutCurrentAmmo, xOutWeaponModel, xOutWeaponFrame);
	qc::W_SetCurrentAmmoImpl (xWeapon, xWeaponFlags, xOutCurrentAmmo, xOutWeaponModel, xOutWeaponFrame);
	// }
}

// weapons.qc:3786
void W_SetCurrentAmmoFor (Ent self, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::W_SetCurrentAmmoFor);
	float t0;
	int t1, t2;
	// if(xHand == cVR_MainHand)
	if (xHand == G->TRUE_)
	{
		// &self.currentammo, &self.weaponmodel, &self.weaponframe);
		t0 = QF (QCPP_ADDRESS (self, fld::currentammo, 200104));
		t1 = QCPP_ADDRESS (self, fld::weaponmodel, 200105);
		t2 = QCPP_ADDRESS (self, fld::weaponframe, 200106);
		qc::W_SetCurrentAmmoForImpl (self, xHand, self->weapon, self->weaponflags, QI (t0), t1, t2);
		// else if(xHand == cVR_OffHand)
	}
	else if (xHand == G->cVR_OffHand)
	{
		// &self.currentammo2, &self.weaponmodel2, &self.weaponframe2);
		t0 = QF (QCPP_ADDRESS (self, fld::currentammo2, 200117));
		t1 = QCPP_ADDRESS (self, fld::weaponmodel2, 200118);
		t2 = QCPP_ADDRESS (self, fld::weaponframe2, 200119);
		qc::W_SetCurrentAmmoForImpl (self, xHand, self->weapon2, self->weaponflags2, QI (t0), t1, t2);
	}
	// updateAmmoCounters();
	qc::updateAmmoCounters (self);
	// };
}

// weapons.qc:3802
void W_SetCurrentAmmo (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::W_SetCurrentAmmo);
	// W_SetCurrentAmmoFor(cVR_MainHand);
	qc::W_SetCurrentAmmoFor (self, G->TRUE_);
	// W_SetCurrentAmmoFor(cVR_OffHand);
	qc::W_SetCurrentAmmoFor (self, G->cVR_OffHand);
	// };
}

// weapons.qc:3808
float W_CheckNoAmmo (Ent self, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::W_CheckNoAmmo);
	bool t0;
	// if(VRIsAmmolessWeapon(xHand))
	t0 = qc::VRIsAmmolessWeapon (self, xHand) != 0.0f;
	if (t0)
	{
		// return TRUE;
		return G->TRUE_;
	}
	// if(getCurrentAmmoOrClip(xHand) >= 1)
	t0 = qc::getCurrentAmmoOrClip (self, xHand) >= 1.0f;
	if (t0)
	{
		// return TRUE;
		return G->TRUE_;
	}
	// return FALSE;
	return 0.0f;
}

// weapons.qc:3829
void W_Fire_Melee (Ent self, float xHand, int xOutAttackFinished)
{
	QCPP_VM ();
	const FnFrame frame (fnum::W_Fire_Melee);
	float t6 = F (77508); // (read before written on a path: the VM's slot)
	float r, t1, t5;
	// if(!self.ishuman && xHand == cVR_MainHand && (self.flags & FL_CLIENT))
	t1 = xHand == G->TRUE_;
	if (((!self->ishuman) && t1) && (float)((int)self->flags & (int)G->FL_CLIENT_))
	{
		// if(self.vr_botparry > 0 || (self.vr_botswing > 0 && time - self.vr_botswing < BOT_SWING_LEN + self.vr_botwindup))
		if (self->vr_botparry > 0.0f ||
		    (self->vr_botswing > 0.0f && (G->time - self->vr_botswing) < (G->VR_MELEE_RELOAD_DOWN_ + self->vr_botwindup)))
		{
			// return;
			return;
		}
		// VR_SoundVaried(self, VRGetGunChannel(xHand), "weapons/ax1.wav", 1, ATTN_NORM);
		qc::VR_SoundVaried (self,
		                    (xHand != G->cVR_OffHand) + (G->AID_LAVA_NAILS_ * (xHand == G->cVR_OffHand)),
		                    qstr::weapons_ax1_wav,
		                    1.0f,
		                    G->TRUE_);
		// self.vr_botswing = time;
		self.set (&qfields::vr_botswing, G->time);
		// self.vr_botwindup = bot_windup(self); // (held raised that much longer: its telegraph, by its skill)
		self.set (&qfields::vr_botwindup, qc::bot_windup (self));
		// *xOutAttackFinished = time + BOT_SWING_LEN + self.vr_botwindup;
		QCPP_STOREP (xOutAttackFinished, QI ((G->time + G->VR_MELEE_RELOAD_DOWN_) + self->vr_botwindup));
		// return;
		return;
	}
	// if(!VRHandsTracked(self) ||
	t5 = !(!(!(float)((int)self->vrbits0 & (int)G->QVR_VRBITS0_HANDSTRACKED_)));
	if (!QI (t5))
	{
		// !self.ishuman)
		t6 = !self->ishuman;
	}
	if (t5 || t6)
	{
		// VR_SoundVaried(self, VRGetGunChannel(xHand), "weapons/ax1.wav", 1, ATTN_NORM);
		qc::VR_SoundVaried (self,
		                    (xHand != G->cVR_OffHand) + (G->AID_LAVA_NAILS_ * (xHand == G->cVR_OffHand)),
		                    qstr::weapons_ax1_wav,
		                    1.0f,
		                    G->TRUE_);
		// float r = random();
		r = qbi::random ();
		// if(r < 0.25)
		if (r < 0.25f)
		{
			// player_axe1(xHand);
			qc::player_axe1 (self, xHand);
			// else if(r<0.5)
		}
		else if (r < 0.5f)
		{
			// player_axeb1(xHand);
			qc::player_axeb1 (self, xHand);
			// else if(r<0.75)
		}
		else if (r < 0.75f)
		{
			// player_axec1(xHand);
			qc::player_axec1 (self, xHand);
			// else
			// player_axed1(xHand);
		}
		else
		{
			qc::player_axed1 (self, xHand);
			// *xOutAttackFinished = time + RuneApplyHell(0.5, self);
		}
		F (OFS_RETURN) = qc::RuneApplyHell (0.5f, self);
		QCPP_STOREP (xOutAttackFinished, QI (G->time + F (OFS_RETURN)));
	}
	// };
}

// weapons.qc:3863
void W_Fire_Shotgun (float xHand, int xOutAttackFinished)
{
	QCPP_VM ();
	const FnFrame frame (fnum::W_Fire_Shotgun);
	float t0;
	// if(DW_FireVariant(xHand, xOutAttackFinished)) { return; } // Dwell's Rifle (dw_items.qc)
	t0 = qc::DW_FireVariant (xHand, xOutAttackFinished) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// SuperDamageSound();
	qc::SuperDamageSound (game::self ());
	// player_shot1(xHand);
	qc::player_shot1 (game::self (), xHand);
	// W_FireShotgun(xHand);
	qc::W_FireShotgun (xHand);
	// Six pellets at 5 every 0.625 s keep the old 6 x 4 / 0.5 = 48 DPS. Apply the usual modifiers.
	F (OFS_PARM0) = qc::MG3_BloodyShotgunRefire (0.625f);
	I (OFS_PARM1) = G->self.ofs ();
	QCPP_CALL (200250, 2, qct::RuneApplyHell);
	QCPP_STOREP (xOutAttackFinished, QI (G->time + F (OFS_RETURN)));
	// };
}

// weapons.qc:3872
void W_Fire_SuperShotgun (float xHand, int xOutAttackFinished)
{
	QCPP_VM ();
	const FnFrame frame (fnum::W_Fire_SuperShotgun);
	float widow, t0;
	// if(DW_FireVariant(xHand, xOutAttackFinished)) { return; } // Dwell's Rotary Shotgun (dw_items.qc)
	t0 = qc::DW_FireVariant (xHand, xOutAttackFinished) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// float widow = AD_WidowmakerIn(self, xHand);
	widow = qc::AD_WidowmakerIn (game::self (), G->self, xHand);
	// SuperDamageSound();
	qc::SuperDamageSound (game::self ());
	// player_shot1(xHand);
	qc::player_shot1 (game::self (), xHand);
	// if(widow)
	if (widow != 0.0f)
	{
		// AD_FireWidowmaker(xHand);
		qc::AD_FireWidowmaker (xHand);
		// *xOutAttackFinished = time + RuneApplyHell(max(0.02, cvar_hget(cvarh_vr_ad_widowmaker_refire)), self);
		F (OFS_PARM0) = qbi::max_ (0.0199999996f, qbi::cvar_hget (G->cvarh_vr_ad_widowmaker_refire));
		I (OFS_PARM1) = G->self.ofs ();
		QCPP_CALL (200278, 2, qct::RuneApplyHell);
		QCPP_STOREP (xOutAttackFinished, QI (G->time + F (OFS_RETURN)));
		// return;
		return;
	}
	// W_FireSuperShotgun(xHand);
	qc::W_FireSuperShotgun (xHand);
	// *xOutAttackFinished = time + RuneApplyHell(0.7, self);
	F (OFS_RETURN) = qc::RuneApplyHell (0.699999988f, G->self);
	QCPP_STOREP (xOutAttackFinished, QI (G->time + F (OFS_RETURN)));
	// };
}

// weapons.qc:3890
void W_Fire_Nailgun (float xHand, float xWeaponFlags)
{
	QCPP_VM ();
	const FnFrame frame (fnum::W_Fire_Nailgun);
	// if(xWeaponFlags & QVR_WPNFLAG_USE_SECONDARY_AMMO)
	if ((float)((int)xWeaponFlags & (int)G->TRUE_) != 0.0f)
	{
		// VRSetLavaGunFired(xHand, 1);
		qc::VRSetLavaGunFired (game::self (), xHand, 1.0f);
		// player_lava_nail1(xHand);
		qc::player_lava_nail1 (xHand);
		// };
		return;
	}
	// player_nail1(xHand);
	qc::player_nail1 (xHand);
	// };
}

// weapons.qc:3903
void W_Fire_GrenadeLauncher (float xHand, float xWeaponFlags, int xOutAttackFinished)
{
	QCPP_VM ();
	const FnFrame frame (fnum::W_Fire_GrenadeLauncher);
	// SuperDamageSound();
	qc::SuperDamageSound (game::self ());
	// player_rocket1(xHand);
	qc::player_rocket1 (game::self (), xHand);
	// if(xWeaponFlags & QVR_WPNFLAG_USE_SECONDARY_AMMO) { W_FireMultiGrenade(xHand); }
	if ((float)((int)xWeaponFlags & (int)G->TRUE_) != 0.0f)
	{
		qc::W_FireMultiGrenade (game::self (), xHand);
		// else                                              { W_FireGrenade(xHand); }
	}
	else
	{
		qc::W_FireGrenade (xHand);
		// *xOutAttackFinished = time + RuneApplyHell(0.6, self);
	}
	F (OFS_RETURN) = qc::RuneApplyHell (0.600000024f, G->self);
	QCPP_STOREP (xOutAttackFinished, QI (G->time + F (OFS_RETURN)));
	// };
}

// weapons.qc:3912
void W_Fire_RocketLauncher (float xHand, float xWeaponFlags, int xOutAttackFinished)
{
	QCPP_VM ();
	const FnFrame frame (fnum::W_Fire_RocketLauncher);
	// SuperDamageSound();
	qc::SuperDamageSound (game::self ());
	// player_rocket1(xHand);
	qc::player_rocket1 (game::self (), xHand);
	// if(xWeaponFlags & QVR_WPNFLAG_USE_SECONDARY_AMMO) { W_FireMultiRocket(xHand); }
	if ((float)((int)xWeaponFlags & (int)G->TRUE_) != 0.0f)
	{
		qc::W_FireMultiRocket (game::self (), xHand);
		// else                                              { W_FireRocket(xHand); }
	}
	else
	{
		qc::W_FireRocket (xHand);
		// *xOutAttackFinished = time + RuneApplyHell(0.8, self);
	}
	F (OFS_RETURN) = qc::RuneApplyHell (0.800000012f, G->self);
	QCPP_STOREP (xOutAttackFinished, QI (G->time + F (OFS_RETURN)));
	// };
}

// weapons.qc:3922
void W_Fire_Lightning (float xHand, float xWeaponFlags, int xOutAttackFinished)
{
	QCPP_VM ();
	const FnFrame frame (fnum::W_Fire_Lightning);
	float t0;
	// if(!(xWeaponFlags & QVR_WPNFLAG_USE_SECONDARY_AMMO) && DW_FireVariant(xHand, xOutAttackFinished)) { return; } // Dwell's Crystal Lance (dw_items.qc)
	t0 = !(float)((int)xWeaponFlags & (int)G->TRUE_);
	if (QI (t0))
	{
		F (OFS_RETURN) = qc::DW_FireVariant (xHand, xOutAttackFinished);
	}
	if (t0 && F (OFS_RETURN))
	{
		return;
	}
	// if(AD_PlasmaGun(xHand, xWeaponFlags)) // AD support: the Plasma Gun (vr_ad_bridge.qc)
	t0 = qc::AD_PlasmaGun (game::self (), xHand, xWeaponFlags) != 0.0f;
	if (QI (t0))
	{
		// AD_FirePlasma(xHand);
		qc::AD_FirePlasma (game::self (), xHand);
		// *xOutAttackFinished = time + RuneApplyHell(AD_PLASMAGUN_REFIRE, self);
		F (OFS_RETURN) = qc::RuneApplyHell (G->VR_CARRY_GRIP_WINDOW_, G->self);
		QCPP_STOREP (xOutAttackFinished, QI (G->time + F (OFS_RETURN)));
		// return;
		return;
	}
	// player_light1(xHand);
	qc::player_light1 (xHand);
	// if(xWeaponFlags & QVR_WPNFLAG_USE_SECONDARY_AMMO)
	if ((float)((int)xWeaponFlags & (int)G->TRUE_) != 0.0f)
	{
		// *xOutAttackFinished = time + RuneApplyHell(1.0, self);
		F (OFS_RETURN) = qc::RuneApplyHell (1.0f, G->self);
		QCPP_STOREP (xOutAttackFinished, QI (G->time + F (OFS_RETURN)));
		// else
		// *xOutAttackFinished = time + RuneApplyHell(0.1, self);
	}
	else
	{
		F (OFS_RETURN) = qc::RuneApplyHell (0.100000001f, G->self);
		QCPP_STOREP (xOutAttackFinished, QI (G->time + F (OFS_RETURN)));
		// sound(self, VRGetHandChannel(xHand), "weapons/lstart.wav", 1, ATTN_NORM);
	}
	qc::sound (G->self,
	           (G->FL_CLIENT_ * (xHand != G->cVR_OffHand)) + (G->QVR_HS_RIGHT_UPPER_HOLSTER_ * (xHand == G->cVR_OffHand)),
	           qstr::weapons_lstart_wav,
	           1.0f,
	           G->TRUE_);
	// vr_lg_starts++;
	G->vr_lg_starts = G->vr_lg_starts + 1.0f;
	// };
}

// weapons.qc:3946
void W_Fire_Mjolnir (Ent self, float xHand, int xOutAttackFinished)
{
	QCPP_VM ();
	const FnFrame frame (fnum::W_Fire_Mjolnir);
	float t4 = F (81291); // (read before written on a path: the VM's slot)
	float t3;
	// if(!VRHandsTracked(self) ||
	t3 = !(!(!(float)((int)self->vrbits0 & (int)G->QVR_VRBITS0_HANDSTRACKED_)));
	if (!QI (t3))
	{
		// !self.ishuman)
		t4 = !self->ishuman;
	}
	if (t3 || t4)
	{
		// if(self.ammo_cells < 30)
		if (self->ammo_cells < 30.0f)
		{
			// player_hammer1(xHand);
			qc::player_hammer1 (self, xHand);
			// else
			// player_mjolnir1(xHand);
		}
		else
		{
			qc::player_mjolnir1 (self, xHand);
			// *xOutAttackFinished = time + RuneApplyHell(0.8, self);
		}
		F (OFS_RETURN) = qc::RuneApplyHell (0.800000012f, self);
		QCPP_STOREP (xOutAttackFinished, QI (G->time + F (OFS_RETURN)));
	}
	// };
}

// weapons.qc:3964
void W_Fire_ProximityGun (float xHand, int xOutAttackFinished)
{
	QCPP_VM ();
	const FnFrame frame (fnum::W_Fire_ProximityGun);
	// SuperDamageSound();
	qc::SuperDamageSound (game::self ());
	// player_rocket1(xHand);
	qc::player_rocket1 (game::self (), xHand);
	// W_FireProximityGrenade(xHand);
	qc::W_FireProximityGrenade (xHand);
	// *xOutAttackFinished = time + RuneApplyHell(0.6, self);
	F (OFS_RETURN) = qc::RuneApplyHell (0.600000024f, G->self);
	QCPP_STOREP (xOutAttackFinished, QI (G->time + F (OFS_RETURN)));
	// };
}

// weapons.qc:3972
void W_Fire_Grapple (Ent self, float xHand, int xOutAttackFinished)
{
	QCPP_VM ();
	const FnFrame frame (fnum::W_Fire_Grapple);
	float t0;
	// if(!getHookOut(xHand) && VR_Grapple_MustRelease(xHand))
	if (!qc::getHookOut (self, xHand) && qc::VR_Grapple_MustRelease (self, xHand))
	{
		// return;
		return;
	}
	// if(!getHookOut(xHand))
	t0 = qc::getHookOut (self, xHand);
	if (!QI (t0))
	{
		// player_grapple1(xHand);
		qc::player_grapple1 (self, xHand);
		// else
		// player_grapple3(xHand);
	}
	else
	{
		qc::player_grapple3 (self, xHand);
		// *xOutAttackFinished = time + 0.1;
	}
	QCPP_STOREP (xOutAttackFinished, QI (G->time + 0.100000001f));
	// };
}

// weapons.qc:3986
void W_AttackImpl_Fire (float xHand, float xWeapon, float xWeaponFlags, int xOutAttackFinished)
{
	const FnFrame frame (fnum::W_AttackImpl_Fire);
	bool t0;
	// if(xWeapon == WID_AXE || xWeapon == WID_SWORD || xWeapon == WID_CROWBAR || xWeapon == WID_SUPERAXE)
	t0 = (xWeapon == 2.0f) || (xWeapon == 13.0f);
	t0 = t0 || (xWeapon == 17.0f);
	if (t0 || (xWeapon == 18.0f))
	{
		// { W_Fire_Melee(xHand, xOutAttackFinished); }
		qc::W_Fire_Melee (game::self (), xHand, xOutAttackFinished);
		// };
		return;
	}
	// else if(xWeapon == WID_SHOTGUN)          { W_Fire_Shotgun(xHand, xOutAttackFinished); }
	if (xWeapon == 4.0f)
	{
		qc::W_Fire_Shotgun (xHand, xOutAttackFinished);
		// };
		return;
	}
	// else if(xWeapon == WID_SUPER_SHOTGUN)    { W_Fire_SuperShotgun(xHand, xOutAttackFinished); }
	if (xWeapon == 5.0f)
	{
		qc::W_Fire_SuperShotgun (xHand, xOutAttackFinished);
		// };
		return;
	}
	// else if(xWeapon == WID_NAILGUN || xWeapon == WID_SUPER_NAILGUN) { W_Fire_Nailgun(xHand, xWeaponFlags); }
	if ((xWeapon == 6.0f) || (xWeapon == 7.0f))
	{
		qc::W_Fire_Nailgun (xHand, xWeaponFlags);
		// };
		return;
	}
	// else if(xWeapon == WID_GRENADE_LAUNCHER) { W_Fire_GrenadeLauncher(xHand, xWeaponFlags, xOutAttackFinished); }
	if (xWeapon == 8.0f)
	{
		qc::W_Fire_GrenadeLauncher (xHand, xWeaponFlags, xOutAttackFinished);
		// };
		return;
	}
	// else if(xWeapon == WID_ROCKET_LAUNCHER)  { W_Fire_RocketLauncher(xHand, xWeaponFlags, xOutAttackFinished); }
	if (xWeapon == 10.0f)
	{
		qc::W_Fire_RocketLauncher (xHand, xWeaponFlags, xOutAttackFinished);
		// };
		return;
	}
	// else if(xWeapon == WID_LIGHTNING)        { W_Fire_Lightning(xHand, xWeaponFlags, xOutAttackFinished); }
	if (xWeapon == 11.0f)
	{
		qc::W_Fire_Lightning (xHand, xWeaponFlags, xOutAttackFinished);
		// };
		return;
	}
	// else if(xWeapon == WID_LASER_CANNON)     { player_laser1(xHand); } // HIPNOTIC (MED)
	if (xWeapon == 12.0f)
	{
		qc::player_laser1 (game::self (), xHand);
		// };
		return;
	}
	// else if(xWeapon == WID_MJOLNIR)          { W_Fire_Mjolnir(xHand, xOutAttackFinished); }
	if (xWeapon == 3.0f)
	{
		qc::W_Fire_Mjolnir (game::self (), xHand, xOutAttackFinished);
		// };
		return;
	}
	// else if(xWeapon == WID_PROXIMITY_GUN)    { W_Fire_ProximityGun(xHand, xOutAttackFinished); }
	if (xWeapon == 9.0f)
	{
		qc::W_Fire_ProximityGun (xHand, xOutAttackFinished);
		// };
		return;
	}
	// else if(xWeapon == WID_GRAPPLE)          { W_Fire_Grapple(xHand, xOutAttackFinished); }
	if (xWeapon == 1.0f)
	{
		qc::W_Fire_Grapple (game::self (), xHand, xOutAttackFinished);
	}
	// };
}

// weapons.qc:4010
void W_AttackImpl (float xHand, float xWeapon, float xWeaponFlags, float xAttackFinished, int, int xOutAttackFinished)
{
	QCPP_VM ();
	const FnFrame frame (fnum::W_AttackImpl);
	float t6 = F (77514); // (read before written on a path: the VM's slot)
	float emptyHammer, tracked, justClosing, t0, t4, t7, t9, t12, t13;
	// if(VR_Run_RefusesFire(xWeapon))
	t0 = qc::VR_Run_RefusesFire (xWeapon) != 0.0f;
	if (QI (t0))
	{
		// sound(self, CHAN_WEAPON, "gunclick.wav", 0.6, ATTN_NORM);
		qc::sound (G->self, G->TRUE_, qstr::gunclick_wav, 0.600000024f, G->TRUE_);
		// *xOutAttackFinished = time + 0.5;
		QCPP_STOREP (xOutAttackFinished, QI (G->time + 0.5f));
		// return;
		return;
	}
	// if(xWeapon == WID_CHAINSAW)
	if (xWeapon == 14.0f)
	{
		// return;
		return;
	}
	// if(xWeapon == WID_TOOLGUN)
	if (xWeapon == 19.0f)
	{
		// return;
		return;
	}
	// if(xWeapon == WID_NAILPISTOL)
	if (xWeapon == 29.0f)
	{
		// VR_NailPistol_Attack(xHand, xAttackFinished, xOutAttackFinished);
		qc::VR_NailPistol_Attack (xHand, xAttackFinished, xOutAttackFinished);
		// return;
		return;
	}
	// if(xWeapon == WID_FLAREGUN)
	if (xWeapon == 30.0f)
	{
		// VR_FlareGun_Attack(xHand, xAttackFinished, xOutAttackFinished);
		qc::VR_FlareGun_Attack (game::self (), xHand, xAttackFinished, xOutAttackFinished);
		// return;
		return;
	}
	// if(xWeapon == WID_REVOLVER)
	if (xWeapon == 31.0f)
	{
		// VR_Revolver_Attack(xHand, xAttackFinished, xOutAttackFinished);
		qc::VR_Revolver_Attack (xHand, xAttackFinished, xOutAttackFinished);
		// return;
		return;
	}
	// if(VR_IsEnemyGun(xWeapon))
	t0 = qc::VR_IsEnemyGun (xWeapon) != 0.0f;
	if (QI (t0))
	{
		// VR_EnemyGun_Attack(xHand, xWeapon, xAttackFinished, xOutAttackFinished);
		qc::VR_EnemyGun_Attack (xHand, xWeapon, xAttackFinished, xOutAttackFinished);
		// return;
		return;
	}
	// if(VR_Reload_SsgIsOpen(self, xHand))
	t0 = qc::VR_Reload_SsgIsOpen (G->self, xHand) != 0.0f;
	if (QI (t0))
	{
		// if(time > xAttackFinished)
		if (G->time > xAttackFinished)
		{
			// sound(self, VRGetHandChannel(xHand), "gunclick.wav", 1, ATTN_NORM);
			qc::sound (G->self,
			           (G->FL_CLIENT_ * (xHand != G->cVR_OffHand)) +
			               (G->QVR_HS_RIGHT_UPPER_HOLSTER_ * (xHand == G->cVR_OffHand)),
			           qstr::gunclick_wav,
			           1.0f,
			           G->TRUE_);
			// *xOutAttackFinished = time + 0.5;
			QCPP_STOREP (xOutAttackFinished, QI (G->time + 0.5f));
			// VR_Reload_Log(sprintf("a dry click: the super shotgun (hand %g) is open", xHand));
			qc::VR_Reload_Log (Str (QI (bi::sprintf (qstr::a_dry_click_the_super_shotgun, xHand).bits ())));
		}
		// return;
		return;
	}
	// float emptyHammer = (xWeapon == WID_MJOLNIR || xWeapon == WID_SUPERAXE) && !W_CheckNoAmmo(xHand);
	t4 = xWeapon == 18.0f;
	emptyHammer = ((xWeapon == 3.0f) || t4) && !qc::W_CheckNoAmmo (game::self (), xHand);
	// if(xWeapon == WID_LIGHTNING && !W_CheckNoAmmo(xHand) && DW_LanceInHand(xHand))
	if ((xWeapon == 11.0f && !qc::W_CheckNoAmmo (game::self (), xHand)) && qc::DW_LanceInHand (game::self (), xHand))
	{
		// return;
		return;
	}
	// if(emptyHammer && VRHandsTracked(self) && self.ishuman)
	if (emptyHammer != 0.0f)
	{
		t6 = !(!(float)((int)E (G->self)->vrbits0 & (int)G->QVR_VRBITS0_HANDSTRACKED_));
	}
	t7 = E (G->self)->ishuman;
	if ((emptyHammer && t6) && t7)
	{
		// return;
		return;
	}
	// if(!emptyHammer && !W_CheckNoAmmo(xHand))
	if (!emptyHammer && !qc::W_CheckNoAmmo (game::self (), xHand))
	{
		// if(time > xAttackFinished)
		if (G->time > xAttackFinished)
		{
			// sound(self, VRGetHandChannel(xHand), "gunclick.wav", 1, ATTN_NORM);
			qc::sound (G->self,
			           (G->FL_CLIENT_ * (xHand != G->cVR_OffHand)) +
			               (G->QVR_HS_RIGHT_UPPER_HOLSTER_ * (xHand == G->cVR_OffHand)),
			           qstr::gunclick_wav,
			           1.0f,
			           G->TRUE_);
			// *xOutAttackFinished = time + 0.5;
			QCPP_STOREP (xOutAttackFinished, QI (G->time + 0.5f));
			// if(cvar_hget(cvarh_vr_debug_shots))
			t9 = qbi::cvar_hget (G->cvarh_vr_debug_shots) != 0.0f;
			if (QI (t9))
			{
				// dprint(sprintf("empty click: hand %g, weapon %g\n", xHand, xWeapon));
				bi::dprint (bi::sprintf (qstr::empty_click_hand_g_weapon_g, xHand, xWeapon));
			}
			// return;
		}
		return;
	}
	// if(xWeapon == WID_SUPER_SHOTGUN && AD_WidowmakerIn(self, xHand) && !AD_WidowmakerSpunUp(xHand))
	if ((xWeapon == 5.0f && qc::AD_WidowmakerIn (game::self (), G->self, xHand)) &&
	    !qc::AD_WidowmakerSpunUp (game::self (), xHand))
	{
		// return;
		return;
	}
	// makevectors(VRGetWeaponFireRot(xHand)); // calculate forward angle for velocity
	bi::makevectors (qc::VRGetWeaponFireRot (game::self (), xHand));
	// float tracked = VRHandsTracked(self) && self.ishuman;
	t12 = !(!(float)((int)E (G->self)->vrbits0 & (int)G->QVR_VRBITS0_HANDSTRACKED_));
	t13 = E (G->self)->ishuman;
	tracked = t12 && t13;
	// float justClosing = xWeapon == WID_FIST || (tracked && (xWeapon == WID_AXE || xWeapon == WID_SWORD ||
	t12 = xWeapon == 0.0f;
	if (!QI (t12))
	{
		t13 = tracked != 0.0f;
		if (QI (t13))
		{
			t13 = (xWeapon == 2.0f) || (xWeapon == 13.0f);
			// xWeapon == WID_CROWBAR || xWeapon == WID_SUPERAXE || xWeapon == WID_MJOLNIR));
			t13 = t13 || (xWeapon == 17.0f);
			t13 = t13 || (xWeapon == 18.0f);
			t13 = t13 || (xWeapon == 3.0f);
		}
		t13 = tracked && t13;
	}
	justClosing = t12 || t13;
	// if(!justClosing)
	if (!QI (justClosing))
	{
		// self.show_hostile = time + 1;
		game::self ().set (&qfields::show_hostile, G->time + 1.0f);
		// VR_Stealth_Shot(self, xWeapon); // QVR: heard by its loudness (vr_stealth.qc)
		qc::VR_Stealth_Shot (G->self, xWeapon);
	}
	// RuneApplyBlackNoise(self); // make rune noise
	qc::RuneApplyBlackNoise (G->self);
	// W_AttackImpl_Fire(xHand, xWeapon, xWeaponFlags, xOutAttackFinished);
	qc::W_AttackImpl_Fire (xHand, xWeapon, xWeaponFlags, xOutAttackFinished);
	// };
}

// weapons.qc:4125
void W_Attack ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::W_Attack);
	int t0, t1;
	// &self.weapon, &self.attack_finished);
	t0 = QCPP_ADDRESS (G->self, fld::weapon, 200713);
	t1 = QCPP_ADDRESS (G->self, fld::attack_finished, 200714);
	qc::W_AttackImpl (G->TRUE_, E (G->self)->weapon, E (G->self)->weaponflags, E (G->self)->attack_finished, t0, t1);
	// };
}

// weapons.qc:4131
void W_OffHandAttack ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::W_OffHandAttack);
	int t0, t1;
	// &self.weapon2, &self.offhand_attack_finished);
	t0 = QCPP_ADDRESS (G->self, fld::weapon2, 200723);
	t1 = QCPP_ADDRESS (G->self, fld::offhand_attack_finished, 200724);
	qc::W_AttackImpl (G->cVR_OffHand, E (G->self)->weapon2, E (G->self)->weaponflags2, E (G->self)->offhand_attack_finished, t0, t1);
	// };
}

// weapons.qc:4144
void W_ChangeWeapon (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::W_ChangeWeapon);
	float am, wid, t0, t1;
	// float am = 0;
	am = 0.0f;
	// float wid = WID_FIST;
	wid = 0.0f;
	// if(self.impulse == 1)
	switch (qcpp_case (self->impulse))
	{
		case 1:
			// wid = WID_AXE;
			wid = 2.0f;
			// else if(self.impulse == 2)
			break;
		case 2:
			// wid = WID_SHOTGUN;
			wid = 4.0f;
			// if(VR_ItemUtil_EntHasItem(self, IID_REVOLVER) &&
			t0 = qc::VR_ItemUtil_EntHasItem (self, G->IID_LAST_);
			t1 = t0 != 0.0f;
			if (QI (t1))
			{
				// (self.weapon == WID_SHOTGUN || !VR_ItemUtil_EntHasItem(self, IID_SHOTGUN)))
				t1 = self->weapon == 4.0f || !qc::VR_ItemUtil_EntHasItem (self, G->VR_GRAB_AMMO_POUCH_);
			}
			if (t0 && t1)
			{
				// wid = WID_REVOLVER;
				wid = 31.0f;
			}
			// if(VR_AmmoUtil_GetAmmoCountByAmmoId(self, AID_SHELLS) < 1) { am = 1; }
			t0 = qc::VR_AmmoUtil_GetAmmoCountByAmmoId (self, G->TRUE_) < 1.0f;
			if (QI (t0))
			{
				am = 1.0f;
			}
			// else if(self.impulse == 3)
			break;
		case 3:
			// wid = WID_SUPER_SHOTGUN;
			wid = 5.0f;
			// if(VR_AmmoUtil_GetAmmoCountByAmmoId(self, AID_SHELLS) < 2) { am = 1; }
			t0 = qc::VR_AmmoUtil_GetAmmoCountByAmmoId (self, G->TRUE_) < 2.0f;
			if (QI (t0))
			{
				am = 1.0f;
			}
			// else if(self.impulse == 4)
			break;
		case 4:
			// wid = WID_NAILGUN;
			wid = 6.0f;
			// if(VR_ItemUtil_EntHasItem(self, IID_NAILPISTOL) &&
			t0 = qc::VR_ItemUtil_EntHasItem (self, G->IID_NAILPISTOL_);
			t1 = t0 != 0.0f;
			if (QI (t1))
			{
				// (self.weapon == WID_NAILGUN || !VR_ItemUtil_EntHasItem(self, IID_NAILGUN)))
				t1 = self->weapon == 6.0f || !qc::VR_ItemUtil_EntHasItem (self, G->QVR_PARTICLE_PRESET_CONTACTSPARKS_);
			}
			if (t0 && t1)
			{
				// wid = WID_NAILPISTOL;
				wid = 29.0f;
			}
			// if(VR_AmmoUtil_GetAmmoCountByAmmoId(self, AID_NAILS) < 1) { am = 1; }
			t0 = qc::VR_AmmoUtil_GetAmmoCountByAmmoId (self, G->VR_ATT_DAGGER_) < 1.0f;
			if (QI (t0))
			{
				am = 1.0f;
			}
			// else if(self.impulse == 5)
			break;
		case 5:
			// wid = WID_SUPER_NAILGUN;
			wid = 7.0f;
			// if(VR_AmmoUtil_GetAmmoCountByAmmoId(self, AID_NAILS) < 2) { am = 1; }
			t0 = qc::VR_AmmoUtil_GetAmmoCountByAmmoId (self, G->VR_ATT_DAGGER_) < 2.0f;
			if (QI (t0))
			{
				am = 1.0f;
			}
			// else if(self.impulse == 6)
			break;
		case 6:
			// if(self.weapon == WID_GRENADE_LAUNCHER)
			if (self->weapon == 8.0f)
			{
				// wid = WID_PROXIMITY_GUN;
				wid = 9.0f;
				// else
				// wid = WID_GRENADE_LAUNCHER;
			}
			else
			{
				wid = 8.0f;
				// if(VR_AmmoUtil_GetAmmoCountByAmmoId(self, AID_ROCKETS) < 1) { am = 1; }
			}
			t0 = qc::VR_AmmoUtil_GetAmmoCountByAmmoId (self, G->QVR_HS_LEFT_SHOULDER_HOLSTER_) < 1.0f;
			if (QI (t0))
			{
				am = 1.0f;
			}
			// else if(self.impulse == 7)
			break;
		case 7:
			// wid = WID_ROCKET_LAUNCHER;
			wid = 10.0f;
			// if(VR_AmmoUtil_GetAmmoCountByAmmoId(self, AID_ROCKETS) < 1) { am = 1; }
			t0 = qc::VR_AmmoUtil_GetAmmoCountByAmmoId (self, G->QVR_HS_LEFT_SHOULDER_HOLSTER_) < 1.0f;
			if (QI (t0))
			{
				am = 1.0f;
			}
			// else if(self.impulse == 8)
			break;
		case 8:
			// wid = WID_LIGHTNING;
			wid = 11.0f;
			// if(VR_AmmoUtil_GetAmmoCountByAmmoId(self, AID_CELLS) < 1) { am = 1; }
			t0 = qc::VR_AmmoUtil_GetAmmoCountByAmmoId (self, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) < 1.0f;
			if (QI (t0))
			{
				am = 1.0f;
			}
			// else if(self.impulse == 225)
			break;
		case 225:
			// wid = WID_LASER_CANNON;
			wid = 12.0f;
			// if(VR_AmmoUtil_GetAmmoCountByAmmoId(self, AID_CELLS) < 1) { am = 1; }
			t0 = qc::VR_AmmoUtil_GetAmmoCountByAmmoId (self, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) < 1.0f;
			if (QI (t0))
			{
				am = 1.0f;
			}
			// else if(self.impulse == 226)
			break;
		case 226:
			// wid = WID_MJOLNIR;
			wid = 3.0f;
			break;
	}
	// self.impulse = 0;
	self.set (&qfields::impulse, 0.0f);
	// if(!VR_ItemUtil_EntHasItem(self, WeaponIdToItemId(wid)))
	F (OFS_RETURN) = qc::WeaponIdToItemId (wid);
	t0 = qc::VR_ItemUtil_EntHasItem (self, F (OFS_RETURN));
	if (!QI (t0))
	{
		// if(wid == WID_GRENADE_LAUNCHER)
		if (wid == 8.0f)
		{
			// wid = WID_PROXIMITY_GUN;
			wid = 9.0f;
			// if(!VR_ItemUtil_EntHasItem(self, WeaponIdToItemId(wid)))
			F (OFS_RETURN) = qc::WeaponIdToItemId (wid);
			t0 = qc::VR_ItemUtil_EntHasItem (self, F (OFS_RETURN));
			if (!QI (t0))
			{
				// sprint(self, "no weapon.\n");
				qc::sprint (self, qstr::no_weapon_nl);
				// return;
				return;
			}
			// if(VR_AmmoUtil_GetAmmoCountByAmmoId(self, AID_ROCKETS) < 1)
			t0 = qc::VR_AmmoUtil_GetAmmoCountByAmmoId (self, G->QVR_HS_LEFT_SHOULDER_HOLSTER_) < 1.0f;
			if (QI (t0))
			{
				// am = 1;
				am = 1.0f;
				// else
				// am = 0;
			}
			else
			{
				am = 0.0f;
				// else
				// sprint(self, "no weapon.\n");
			}
		}
		else
		{
			qc::sprint (self, qstr::no_weapon_nl);
			// return;
			return;
			// if(am)
		}
	}
	if (am != 0.0f)
	{
		// sprint(self, "not enough ammo.\n");
		qc::sprint (self, qstr::not_enough_ammo_nl);
		// return;
		return;
	}
	// if(wid != self.weapon)
	if (wid != self->weapon)
	{
		// VRCycleEntWeaponInst(self, cVR_MainHand, wid);
		qc::VRCycleEntWeaponInst (self, G->TRUE_, wid);
	}
	// self.weapon = wid;
	self.set (&qfields::weapon, wid);
	// self.weaponflags = self.weaponflags - (self.weaponflags & QVR_WPNFLAG_FOREGRIP_CARRIED);
	t0 = self->weaponflags - (float)((int)self->weaponflags & (int)G->VR_ATT_DAGGER_);
	self.set (&qfields::weaponflags, t0);
	// W_SetCurrentAmmo();
	qc::W_SetCurrentAmmo (self);
	// };
}

// weapons.qc:4273
void CheatCommand (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::CheatCommand);
	float ternary, ternary_77500, t0;
	// if(deathmatch)
	if (G->deathmatch != 0.0f)
	{
		// return;
		return;
	}
	// self.ammo_rockets = 100;
	self.set (&qfields::ammo_rockets, 100.0f);
	// self.ammo_nails = 200;
	self.set (&qfields::ammo_nails, 200.0f);
	// self.ammo_shells = 100;
	self.set (&qfields::ammo_shells, 100.0f);
	// self.ammo_cells = 200;
	self.set (&qfields::ammo_cells, 200.0f);
	// self.ammo_lava_nails = VR_Pack_AmmoAvailable(AID_LAVA_NAILS) ? 200 : 0;
	t0 = qc::VR_Pack_AmmoAvailable (G->AID_LAVA_NAILS_) != 0.0f;
	if (QI (t0))
	{
		ternary = 200.0f;
	}
	else
	{
		ternary = 0.0f;
	}
	self.set (&qfields::ammo_lava_nails, ternary);
	// self.ammo_multi_rockets = 100;
	self.set (&qfields::ammo_multi_rockets, 100.0f);
	// self.ammo_plasma = VR_Pack_AmmoAvailable(AID_PLASMA) ? 100 : 0;
	t0 = qc::VR_Pack_AmmoAvailable (G->AID_PLASMA_) != 0.0f;
	if (QI (t0))
	{
		ternary_77500 = 100.0f;
	}
	else
	{
		ternary_77500 = 0.0f;
	}
	self.set (&qfields::ammo_plasma, ternary_77500);
	// VR_WeaponUtil_EntAddWeapon(self, WID_GRAPPLE);
	qc::VR_WeaponUtil_EntAddWeapon (self, 1.0f);
	// VR_WeaponUtil_EntAddWeapon(self, WID_AXE);
	qc::VR_WeaponUtil_EntAddWeapon (self, 2.0f);
	// VR_WeaponUtil_EntAddWeapon(self, WID_SHOTGUN);
	qc::VR_WeaponUtil_EntAddWeapon (self, 4.0f);
	// VR_WeaponUtil_EntAddWeapon(self, WID_SUPER_SHOTGUN);
	qc::VR_WeaponUtil_EntAddWeapon (self, 5.0f);
	// VR_WeaponUtil_EntAddWeapon(self, WID_NAILGUN);
	qc::VR_WeaponUtil_EntAddWeapon (self, 6.0f);
	// VR_WeaponUtil_EntAddWeapon(self, WID_SUPER_NAILGUN);
	qc::VR_WeaponUtil_EntAddWeapon (self, 7.0f);
	// VR_WeaponUtil_EntAddWeapon(self, WID_GRENADE_LAUNCHER);
	qc::VR_WeaponUtil_EntAddWeapon (self, 8.0f);
	// VR_WeaponUtil_EntAddWeapon(self, WID_ROCKET_LAUNCHER);
	qc::VR_WeaponUtil_EntAddWeapon (self, 10.0f);
	// VR_WeaponUtil_EntAddWeapon(self, WID_LIGHTNING);
	qc::VR_WeaponUtil_EntAddWeapon (self, 11.0f);
	// VR_WeaponUtil_EntAddWeapon(self, WID_LASER_CANNON);
	qc::VR_WeaponUtil_EntAddWeapon (self, 12.0f);
	// VR_WeaponUtil_EntAddWeapon(self, WID_MJOLNIR);
	qc::VR_WeaponUtil_EntAddWeapon (self, 3.0f);
	// VR_WeaponUtil_EntAddWeapon(self, WID_PROXIMITY_GUN);
	qc::VR_WeaponUtil_EntAddWeapon (self, 9.0f);
	// VR_WeaponUtil_EntAddWeapon(self, WID_NAILPISTOL); // VR: the nail pistol (vr_nailpistol.qc)
	qc::VR_WeaponUtil_EntAddWeapon (self, 29.0f);
	// VR_WeaponUtil_EntAddWeapon(self, WID_REVOLVER); // VR: the heavy revolver (vr_revolver.qc)
	qc::VR_WeaponUtil_EntAddWeapon (self, 31.0f);
	// VR_ItemUtil_EntAddItem(self, IID_KEY1);
	qc::VR_ItemUtil_EntAddItem (self, G->AID_LAVA_NAILS_);
	// VR_ItemUtil_EntAddItem(self, IID_KEY2);
	qc::VR_ItemUtil_EntAddItem (self, G->QVR_HS_RIGHT_HIP_HOLSTER_);
	// self.impulse = 0;
	self.set (&qfields::impulse, 0.0f);
	// W_SetCurrentAmmo();
	qc::W_SetCurrentAmmo (self);
	// };
}

// weapons.qc:4313
float GetCycledWeapon (int xPlayer, float xDir, float xWeapon, float, int xOutWeaponFlags)
{
	QCPP_VM ();
	const FnFrame frame (fnum::GetCycledWeapon);
	float minWeapon, maxWeapon, maxIterations, skipEmptyWeapons, originalWeapon, resultWeapon, iterations;
	bool t0, t1;
	// float minWeapon = WID_GRAPPLE;
	minWeapon = 1.0f;
	// float maxWeapon = WID_LASER_CANNON;
	maxWeapon = 12.0f;
	// if(VR_FlatPlay(xPlayer)) { minWeapon = WID_FIST; }
	t0 = qc::VR_FlatPlay (Ent (xPlayer)) != 0.0f;
	if (t0)
	{
		minWeapon = 0.0f;
	}
	// float maxIterations = maxWeapon + 3; // (the nail pistol and the heavy revolver too)
	maxIterations = maxWeapon + 3.0f;
	// float skipEmptyWeapons = FALSE;
	skipEmptyWeapons = 0.0f;
	// float originalWeapon = xWeapon;
	originalWeapon = xWeapon;
	// float resultWeapon = originalWeapon;
	resultWeapon = originalWeapon;
	// for(float iterations = 0; iterations < maxIterations; ++iterations)
	iterations = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(iterations < maxIterations))
			break;
		// xWeapon = VR_Revolver_CycleStep(xWeapon, xDir);
		xWeapon = qc::VR_Revolver_CycleStep (xWeapon, xDir);
		// if(xWeapon > maxWeapon && xWeapon != WID_NAILPISTOL && xWeapon != WID_REVOLVER) { xWeapon = minWeapon; }
		t0 = (xWeapon > maxWeapon) && (xWeapon != 29.0f);
		t1 = xWeapon != 31.0f;
		if (t0 && t1)
		{
			xWeapon = minWeapon;
			// else if(xWeapon < minWeapon)                                                    { xWeapon = maxWeapon; }
		}
		else if (xWeapon < minWeapon)
		{
			xWeapon = maxWeapon;
		}
		// if(xWeapon == originalWeapon)
		if (xWeapon == originalWeapon)
		{
			// break;
			break;
		}
		// if(xWeapon != WID_FIST && !VR_WeaponUtil_EntHasWeapon(xPlayer, xWeapon))
		t0 = xWeapon != 0.0f;
		if (t0)
		{
			t1 = !qc::VR_WeaponUtil_EntHasWeapon (Ent (xPlayer), xWeapon);
		}
		if (t0 && t1)
		{
			// continue;
			// if(skipEmptyWeapons &&
		}
		else
		{
			t0 = skipEmptyWeapons != 0.0f;
			if (t0)
			{
				// !PlayerHasAmmoForWeapon(xPlayer, xWeapon, 0 /* weaponflags ./))
				t0 = !qc::PlayerHasAmmoForWeapon (Ent (xPlayer), xWeapon, 0.0f);
			}
			if (skipEmptyWeapons && t0)
			{
				// continue;
				// resultWeapon = xWeapon;
			}
			else
			{
				resultWeapon = xWeapon;
				// break;
				break;
				// }
			}
		}
		iterations = iterations + 1.0f;
	}
	// *xOutWeaponFlags = 0;
	QCPP_STOREP (xOutWeaponFlags, I (616));
	// return resultWeapon;
	return resultWeapon;
}

// weapons.qc:4369
float getWeaponCycleMode (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::getWeaponCycleMode);
	bool t3;
	// if(!VRHandsTracked(self) || !self.ishuman)
	if (!(!(!(float)((int)self->vrbits0 & (int)G->QVR_VRBITS0_HANDSTRACKED_))) || !self->ishuman)
	{
		// return QVR_WEAPONCYCLEMODE_ALLOWED;
		return G->TRUE_;
	}
	// if(VR_FlatPlay(self))
	t3 = qc::VR_FlatPlay (self) != 0.0f;
	if (t3)
	{
		// return QVR_WEAPONCYCLEMODE_ALLOWED;
		return G->TRUE_;
	}
	// return cvar_hget(cvarh_vr_weapon_cycle_mode);
	return bi::clientpref (self, G->cvarh_vr_weapon_cycle_mode);
}

// weapons.qc:4389
void CycleWeaponCommandImpl (Ent self, float xHand, float xWeapon, int xOutWeapon, float xWeaponFlags, int xOutWeaponFlags, float xDir)
{
	QCPP_VM ();
	const FnFrame frame (fnum::CycleWeaponCommandImpl);
	float newWeapon;
	// self.impulse = 0;
	self.set (&qfields::impulse, 0.0f);
	// newWeapon = GetCycledWeapon(self, xDir, xWeapon, xWeaponFlags, xOutWeaponFlags);
	newWeapon = qc::GetCycledWeapon (self.ofs (), xDir, xWeapon, xWeaponFlags, xOutWeaponFlags);
	// if(newWeapon != xWeapon)
	if (newWeapon != xWeapon)
	{
		// VR_FlatReload_CycleOut(xHand, xWeapon, xWeaponFlags);
		qc::VR_FlatReload_CycleOut (self, xHand, xWeapon, xWeaponFlags);
		// *xOutWeapon = newWeapon;
		QCPP_STOREP (xOutWeapon, QI (newWeapon));
		// VRCycleEntWeaponInst(self, xHand, newWeapon);
		qc::VRCycleEntWeaponInst (self, xHand, newWeapon);
		// VR_FlatReload_CycleIn(xHand);
		qc::VR_FlatReload_CycleIn (self, xHand);
		// W_SetCurrentAmmoFor(xHand);
		qc::W_SetCurrentAmmoFor (self, xHand);
	}
	// };
}

// weapons.qc:4418
void CycleWeaponCommand (Ent self, float xHand, float xWeapon, int xOutWeapon, float xWeaponFlags, int xOutWeaponFlags)
{
	const FnFrame frame (fnum::CycleWeaponCommand);
	// 1);
	qc::CycleWeaponCommandImpl (self, xHand, xWeapon, xOutWeapon, xWeaponFlags, xOutWeaponFlags, 1.0f);
	// };
}

// weapons.qc:4435
void CycleWeaponReverseCommand (Ent self, float xHand, float xWeapon, int xOutWeapon, float xWeaponFlags, int xOutWeaponFlags)
{
	const FnFrame frame (fnum::CycleWeaponReverseCommand);
	// -1);
	qc::CycleWeaponCommandImpl (self, xHand, xWeapon, xOutWeapon, xWeaponFlags, xOutWeaponFlags, -1.0f);
	// };
}

// weapons.qc:4450
void ServerflagsCommand ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ServerflagsCommand);
	// if(deathmatch)
	if (G->deathmatch != 0.0f)
	{
		// return;
		return;
	}
	// serverflags = serverflags * 2 + 1;
	G->serverflags = (G->serverflags * 2.0f) + 1.0f;
	// };
}

// weapons.qc:4457
void QuadCheat (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::QuadCheat);
	// if(deathmatch)
	if (G->deathmatch != 0.0f)
	{
		// return;
		return;
	}
	// self.super_time = 1;
	self.set (&qfields::super_time, 1.0f);
	// self.super_damage_finished = time + 30;
	self.set (&qfields::super_damage_finished, G->time + 30.0f);
	// VR_ItemUtil_EntAddItem(self, IID_QUAD);
	qc::VR_ItemUtil_EntAddItem (self, G->MOVETYPE_BOUNCE_);
	// };
}

// weapons.qc:4467
void InvisibilityCheat (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::InvisibilityCheat);
	// if(deathmatch)
	if (G->deathmatch != 0.0f)
	{
		// return;
		return;
	}
	// self.invisible_time = 1;
	self.set (&qfields::invisible_time, 1.0f);
	// self.invisible_finished = time + 30;
	self.set (&qfields::invisible_finished, G->time + 30.0f);
	// VR_ItemUtil_EntAddItem(self, IID_INVISIBILITY);
	qc::VR_ItemUtil_EntAddItem (self, G->AID_PLASMA_);
	// };
}

// weapons.qc:4479
void WetsuitCheat (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::WetsuitCheat);
	// if(deathmatch || coop)
	if (G->deathmatch || G->coop)
	{
		// return;
		return;
	}
	// VR_ItemUtil_EntAddItem(self, IID_WETSUIT);
	qc::VR_ItemUtil_EntAddItem (self, G->IID_WETSUIT_);
	// self.wetsuit_time = 1;
	self.set (&qfields::wetsuit_time, 1.0f);
	// self.wetsuit_finished = time + 30;
	self.set (&qfields::wetsuit_finished, G->time + 30.0f);
	// bprint("wetsuit cheat\n");
	bi::bprint (qstr::wetsuit_cheat_nl);
	// };
}

// weapons.qc:4491
void EmpathyShieldsCheat (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::EmpathyShieldsCheat);
	// if(deathmatch || coop)
	if (G->deathmatch || G->coop)
	{
		// return;
		return;
	}
	// VR_ItemUtil_EntAddItem(self, IID_EMPATHY_SHIELDS);
	qc::VR_ItemUtil_EntAddItem (self, G->IID_EMPATHY_SHIELDS_);
	// self.empathy_time = 1;
	self.set (&qfields::empathy_time, 1.0f);
	// self.empathy_finished = time + 30;
	self.set (&qfields::empathy_finished, G->time + 30.0f);
	// bprint("empathy shields cheat\n");
	bi::bprint (qstr::empathy_shields_cheat_nl);
	// };
}

// weapons.qc:4501
void DumpEntities ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::DumpEntities);
	float i;
	int head;
	// i = 1;
	i = 1.0f;
	// head = nextent(world);
	head = bi::nextent (G->world).ofs ();
	// while(head!=world)
	for (;;)
	{
		frame.loop ();
		if (!(head != G->world.ofs ()))
			break;
		// dprint(ftos(i));
		// dprint(" ");
		// dprint(head.classname);
		// dprint("\n");
		game::dprint (i, qstr::space, E (head)->classname, qstr::nl);
		// head = nextent(head);
		head = bi::nextent (Ent (head)).ofs ();
		// i = i + 1;
		i = i + 1.0f;
	}
	// }
	// };
}

// weapons.qc:4519
void DumpLiveEntities ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::DumpLiveEntities);
	float i;
	int head;
	// i = 1;
	i = 1.0f;
	// head = nextent(world);
	head = bi::nextent (G->world).ofs ();
	// while(head!=world)
	for (;;)
	{
		frame.loop ();
		if (!(head != G->world.ofs ()))
			break;
		// if(head.health > 0)
		if (E (head)->health > 0.0f)
		{
			// dprint(ftos(i));
			// dprint(" ");
			// dprint(head.classname);
			// dprint(" ");
			// dprint(vtos(head.origin));
			// dprint("\n");
			// dprint("--------------------\n");
			game::dprint (i, qstr::space, E (head)->classname, qstr::space, E (head)->origin, qstr::nl, qstr::nl_2);
		}
		// head = nextent(head);
		head = bi::nextent (Ent (head)).ofs ();
		// i = i + 1;
		i = i + 1.0f;
	}
	// }
	// };
}

// weapons.qc:4543
void Genocide ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::Genocide);
	int head;
	// if(deathmatch || coop)
	if (G->deathmatch || G->coop)
	{
		// return;
		return;
	}
	// bprint("Genocide!\n");
	bi::bprint (qstr::genocide_nl);
	// head = nextent(world);
	head = bi::nextent (G->world).ofs ();
	// while(head!=world)
	for (;;)
	{
		frame.loop ();
		if (!(head != G->world.ofs ()))
			break;
		// if((head.health > 0) && (head.flags & FL_MONSTER))
		if (E (head)->health > 0.0f && (float)((int)E (head)->flags & (int)G->FL_MONSTER_))
		{
			// T_Damage(head,world,world,head.health+10);
			qc::T_Damage (Ent (head), G->world, G->world, E (head)->health + 10.0f);
		}
		// head = nextent(head);
		head = bi::nextent (Ent (head)).ofs ();
	}
	// }
	// };
}

// weapons.qc:4562
void ToggleDump ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ToggleDump);
	// dump_coord = 1 - dump_coord;
	G->dump_coord = 1.0f - G->dump_coord;
	// if(dump_coord == 1)
	if (G->dump_coord == 1.0f)
	{
		// bprint("Dumping Player Location\n");
		bi::bprint (qstr::dumping_player_location_nl);
	}
	// };
}

// weapons.qc:4568
void DumpCoordinates ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::DumpCoordinates);
	int pl;
	// pl = checkclient();
	pl = bi::checkclient ().ofs ();
	// if(pl)
	if (pl)
	{
		// bprint("Player: ");
		// bprint(vtos(pl.origin));
		// bprint("\n");
		game::bprint (qstr::player_2, E (pl)->origin, qstr::nl);
	}
	// };
}

// weapons.qc:4580
void CheatSpawnAllWeaponDrops ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::CheatSpawnAllWeaponDrops);
	const Ent self = game::self ();
	// CheatCommand();
	qc::CheatCommand (self);
	// CreateWeaponDrop(self, WID_GRAPPLE, self.origin);
	QSETV (OFS_PARM2, self->origin);
	I (OFS_PARM0) = G->self.ofs ();
	F (OFS_PARM1) = 1.0f;
	QCPP_CALL (201297, 3, qct::CreateWeaponDrop);
	// CreateWeaponDrop(self, WID_AXE, self.origin);
	QSETV (OFS_PARM2, self->origin);
	I (OFS_PARM0) = G->self.ofs ();
	F (OFS_PARM1) = 2.0f;
	QCPP_CALL (201301, 3, qct::CreateWeaponDrop);
	// CreateWeaponDrop(self, WID_MJOLNIR, self.origin);
	QSETV (OFS_PARM2, self->origin);
	I (OFS_PARM0) = G->self.ofs ();
	F (OFS_PARM1) = 3.0f;
	QCPP_CALL (201305, 3, qct::CreateWeaponDrop);
	// CreateWeaponDrop(self, WID_SHOTGUN, self.origin);
	QSETV (OFS_PARM2, self->origin);
	I (OFS_PARM0) = G->self.ofs ();
	F (OFS_PARM1) = 4.0f;
	QCPP_CALL (201309, 3, qct::CreateWeaponDrop);
	// CreateWeaponDrop(self, WID_SUPER_SHOTGUN, self.origin);
	QSETV (OFS_PARM2, self->origin);
	I (OFS_PARM0) = G->self.ofs ();
	F (OFS_PARM1) = 5.0f;
	QCPP_CALL (201313, 3, qct::CreateWeaponDrop);
	// CreateWeaponDrop(self, WID_NAILGUN, self.origin);
	QSETV (OFS_PARM2, self->origin);
	I (OFS_PARM0) = G->self.ofs ();
	F (OFS_PARM1) = 6.0f;
	QCPP_CALL (201317, 3, qct::CreateWeaponDrop);
	// CreateWeaponDrop(self, WID_SUPER_NAILGUN, self.origin);
	QSETV (OFS_PARM2, self->origin);
	I (OFS_PARM0) = G->self.ofs ();
	F (OFS_PARM1) = 7.0f;
	QCPP_CALL (201321, 3, qct::CreateWeaponDrop);
	// CreateWeaponDrop(self, WID_GRENADE_LAUNCHER, self.origin);
	QSETV (OFS_PARM2, self->origin);
	I (OFS_PARM0) = G->self.ofs ();
	F (OFS_PARM1) = 8.0f;
	QCPP_CALL (201325, 3, qct::CreateWeaponDrop);
	// CreateWeaponDrop(self, WID_PROXIMITY_GUN, self.origin);
	QSETV (OFS_PARM2, self->origin);
	I (OFS_PARM0) = G->self.ofs ();
	F (OFS_PARM1) = 9.0f;
	QCPP_CALL (201329, 3, qct::CreateWeaponDrop);
	// CreateWeaponDrop(self, WID_ROCKET_LAUNCHER, self.origin);
	QSETV (OFS_PARM2, self->origin);
	I (OFS_PARM0) = G->self.ofs ();
	F (OFS_PARM1) = 10.0f;
	QCPP_CALL (201333, 3, qct::CreateWeaponDrop);
	// CreateWeaponDrop(self, WID_LIGHTNING, self.origin);
	QSETV (OFS_PARM2, self->origin);
	I (OFS_PARM0) = G->self.ofs ();
	F (OFS_PARM1) = 11.0f;
	QCPP_CALL (201337, 3, qct::CreateWeaponDrop);
	// CreateWeaponDrop(self, WID_LASER_CANNON, self.origin);
	QSETV (OFS_PARM2, self->origin);
	I (OFS_PARM0) = G->self.ofs ();
	F (OFS_PARM1) = 12.0f;
	QCPP_CALL (201341, 3, qct::CreateWeaponDrop);
	// }
}

// weapons.qc:4598
void CheatSpawnWeaponDrop (float wid)
{
	QCPP_VM ();
	const FnFrame frame (fnum::CheatSpawnWeaponDrop);
	const Ent self = game::self ();
	// CreateWeaponDrop(self, wid, self.origin);
	qc::CreateWeaponDrop (G->self, wid, self->origin);
	// }
}

// weapons.qc:4610
float VR_HasOtherAmmo (Ent self, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_HasOtherAmmo);
	float weapon, t4, t5;
	// float weapon = VRGetWeapon(xHand);
	t5 = self->weapon2 * (xHand == G->cVR_OffHand);
	weapon = (self->weapon * (xHand != G->cVR_OffHand)) + t5;
	// if(!WeaponSupportsSecondaryAmmoFlag(weapon) ||
	t4 = !qc::WeaponSupportsSecondaryAmmoFlag (weapon);
	if (!QI (t4))
	{
		// (weapon != WID_SWORD && !VR_Pack_WeaponFlags(weapon, QVR_WPNFLAG_USE_SECONDARY_AMMO))) // (its secondary's projectile not here)
		t5 = weapon != 13.0f && !qc::VR_Pack_WeaponFlags (weapon, G->TRUE_);
	}
	if (t4 || t5)
	{
		// return FALSE;
		return 0.0f;
	}
	// if(weapon == WID_LIGHTNING && AD_PlasmaGun(xHand, VRGetWeaponFlags(xHand)))
	if (weapon == 11.0f &&
	    qc::AD_PlasmaGun (self,
	                      xHand,
	                      (self->weaponflags * (xHand != G->cVR_OffHand)) + (self->weaponflags2 * (xHand == G->cVR_OffHand))))
	{
		// return FALSE; // AD support: AD's Plasma Gun fires cells only (AD's W_FirePlasma), no button (vr_weapons.inc slot 35)
		return 0.0f;
	}
	// return !DW_LanceInHand(xHand);
	t4 = !qc::DW_LanceInHand (self, xHand);
	return t4;
}

// weapons.qc:4627
void ToggleSecondaryAmmo (float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ToggleSecondaryAmmo);
	const Ent self = game::self ();
	float t7 = F (77510); // (read before written on a path: the VM's slot)
	float weapon, t4, t13, t18, t19, t31, t34;
	int ternary, ternary_77502;
	// float weapon = VRGetWeapon(xHand);
	weapon = (self->weapon * (xHand != G->cVR_OffHand)) + (self->weapon2 * (xHand == G->cVR_OffHand));
	// if(!VR_HasOtherAmmo(xHand))
	t4 = qc::VR_HasOtherAmmo (self, xHand);
	if (!QI (t4))
	{
		// if(DW_LanceInHand(xHand))
		t4 = qc::DW_LanceInHand (self, xHand) != 0.0f;
		if (QI (t4))
		{
			// dprint("ammo switch: refused, the Crystal Lance has no other ammo\n"); // (flatlance_test.sh)
			bi::dprint (qstr::ammo_switch_refused_the_crystal_lance);
		}
		// return;
		return;
	}
	// if(VR_Reload_AmmoByMag(self, xHand))
	t4 = qc::VR_Reload_AmmoByMag (G->self, xHand) != 0.0f;
	if (QI (t4))
	{
		// dprint("ammo switch: refused, the rounds loaded set the ammo (immersive reloading)\n"); // (vr_ammomags_test.qc)
		bi::dprint (qstr::ammo_switch_refused_the_rounds_loaded);
		// return;
		return;
	}
	// if(cvar_hget(cvarh_vr_ammo_switch_empty_hand) && !VR_FlatPlay(self) && !VRIsHandEmpty(self, VRGetOtherHand(xHand)))
	// (flat-screen play's N key: no other hand to reach for the ammo with, so dual wielding switches too: his words
	// 2026-12-03, flipgrip3)
	t4 = bi::clientpref (self, G->cvarh_vr_ammo_switch_empty_hand) != 0.0f && qc::VR_FlatPlay (G->self) == 0.0f;
	if (t4 != 0.0f)
	{
		t7 = !qc::VRIsHandEmpty (G->self, (G->cVR_OffHand * (xHand != G->cVR_OffHand)) + (xHand == G->cVR_OffHand));
	}
	if (t4 && t7)
	{
		// dprint("ammo switch: refused, the other hand is full\n");
		bi::dprint (qstr::ammo_switch_refused_the_other_hand);
		// VRGunHaptic(VRGetOtherHand(xHand), 0.15, 40, 0.6);
		qc::VRGunHaptic (self,
		                 (G->cVR_OffHand * (xHand != G->cVR_OffHand)) + float (xHand == G->cVR_OffHand),
		                 0.150000006f,
		                 40.0f,
		                 0.600000024f);
		// sound(self, VRGetGunChannel(xHand), "weapons/lock4.wav", 0.4, ATTN_NORM);
		qc::sound (G->self,
		           (xHand != G->cVR_OffHand) + (G->AID_LAVA_NAILS_ * (xHand == G->cVR_OffHand)),
		           qstr::weapons_lock4_wav,
		           0.400000006f,
		           G->TRUE_);
		// return;
		return;
	}
	// dprint(sprintf("ammo switch: toggled (other hand: weapon %d, %s)\n", VRGetWeapon(VRGetOtherHand(xHand)),
	t13 = (G->cVR_OffHand * (xHand != G->cVR_OffHand)) + (xHand == G->cVR_OffHand);
	t19 = (self->weapon * (t13 != G->cVR_OffHand)) + (self->weapon2 * (t13 == G->cVR_OffHand));
	// VRIsHandEmpty(self, VRGetOtherHand(xHand)) ? "empty" : "full"));
	t18 = qc::VRIsHandEmpty (G->self, (G->cVR_OffHand * (xHand != G->cVR_OffHand)) + (xHand == G->cVR_OffHand)) != 0.0f;
	if (QI (t18))
	{
		ternary = qstr::empty_2.id ();
	}
	else
	{
		ternary = qstr::full.id ();
	}
	bi::dprint (bi::sprintf (qstr::ammo_switch_toggled_other_hand_weapon, t19, ternary));
	// if(VR_Reload_MagIn(self, xHand))
	t18 = qc::VR_Reload_MagIn (G->self, xHand) != 0.0f;
	if (QI (t18))
	{
		// VR_Reload_EjectOut(self, xHand, 40, "the ammo changed");
		qc::VR_Reload_EjectOut (G->self, xHand, 40.0f, qstr::the_ammo_changed);
		// else if(VR_FlatPlay(self))
	}
	else
	{
		t18 = qc::VR_FlatPlay (G->self) != 0.0f;
		if (QI (t18))
		{
			// VR_FlatReload_AmmoSwitch(xHand);
			qc::VR_FlatReload_AmmoSwitch (xHand);
			// else
			// VRTryUnloadWeapon(self, xHand, weapon, VRGetWeaponFlags(xHand));
		}
		else
		{
			qc::VRTryUnloadWeapon (self,
			                       G->self,
			                       xHand,
			                       weapon,
			                       (self->weaponflags * (xHand != G->cVR_OffHand)) +
			                           (self->weaponflags2 * (xHand == G->cVR_OffHand)));
			// VRGunHaptic(VRGetOtherHand(xHand), 0.3, 75, 1.0);
		}
	}
	qc::VRGunHaptic (self,
	                 (G->cVR_OffHand * (xHand != G->cVR_OffHand)) + float (xHand == G->cVR_OffHand),
	                 0.300000012f,
	                 75.0f,
	                 1.0f);
	// sound(self, VRGetGunChannel(xHand), "buttons/switch02.wav", 0.5, ATTN_NORM);
	qc::sound (G->self,
	           (xHand != G->cVR_OffHand) + (G->AID_LAVA_NAILS_ * (xHand == G->cVR_OffHand)),
	           qstr::buttons_switch02_wav,
	           0.5f,
	           G->TRUE_);
	// VRSetWeaponFlags(xHand, VRGetWeaponFlags(xHand) ^ QVR_WPNFLAG_USE_SECONDARY_AMMO);
	t31 = (self->weaponflags * (xHand != G->cVR_OffHand)) + (self->weaponflags2 * (xHand == G->cVR_OffHand));
	qc::VRSetWeaponFlags (self,
	                      xHand,
	                      (float)((int)(float)((int)t31 & (int)-2.0f) | (int)(float)((int)G->TRUE_ & (int)(-1.0f - t31))));
	// W_SetCurrentAmmoFor(xHand);
	qc::W_SetCurrentAmmoFor (self, xHand);
	// dprint(sprintf("ammo: hand %g, %s: %s ammo\n", xHand, WeaponIdToWeaponName(weapon),
	// (VRGetWeaponFlags(xHand) & QVR_WPNFLAG_USE_SECONDARY_AMMO) ? "its other" : "its own")); // (flat_ammo_key_test.sh)
	t34 = qc::WeaponIdToWeaponName (weapon).bits ();
	if ((float)((int)((self->weaponflags * (xHand != G->cVR_OffHand)) + (self->weaponflags2 * (xHand == G->cVR_OffHand))) &
	            (int)G->TRUE_) != 0.0f)
	{
		ternary_77502 = qstr::its_other.id ();
	}
	else
	{
		ternary_77502 = qstr::its_own.id ();
	}
	bi::dprint (bi::sprintf (qstr::ammo_hand_g_s_s_ammo, xHand, t34, ternary_77502));
	// }
}

// weapons.qc:4717
float VR_Impulse_HandReady (Ent self, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Impulse_HandReady);
	float ternary;
	// return time >= (xHand == cVR_OffHand ? self.offhand_attack_finished : self.attack_finished);
	if (xHand == G->cVR_OffHand)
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
	// if(getWeaponCycleMode() != QVR_WEAPONCYCLEMODE_ALLOWED)
	F (OFS_RETURN) = qc::getWeaponCycleMode (self);
	if (F (OFS_RETURN) != G->TRUE_)
	{
		// return;
		return;
	}
	// if(xHand == cVR_OffHand)
	if (xHand == G->cVR_OffHand)
	{
		// if(xReverse) { CycleWeaponReverseCommand(cVR_OffHand, self.weapon2, &self.weapon2, self.weaponflags2, &self.weaponflags2); }
		if (xReverse != 0.0f)
		{
			t0 = QF (QCPP_ADDRESS (self, fld::weapon2, 201582));
			t1 = QCPP_ADDRESS (self, fld::weaponflags2, 201583);
			qc::CycleWeaponReverseCommand (self, G->cVR_OffHand, self->weapon2, QI (t0), self->weaponflags2, t1);
			// else         { CycleWeaponCommand(cVR_OffHand, self.weapon2, &self.weapon2, self.weaponflags2, &self.weaponflags2); }
			return;
		}
		t0 = QF (QCPP_ADDRESS (self, fld::weapon2, 201591));
		t1 = QCPP_ADDRESS (self, fld::weaponflags2, 201592);
		qc::CycleWeaponCommand (self, G->cVR_OffHand, self->weapon2, QI (t0), self->weaponflags2, t1);
		// };
		return;
	}
	// if(xReverse) { CycleWeaponReverseCommand(cVR_MainHand, self.weapon, &self.weapon, self.weaponflags, &self.weaponflags); }
	if (xReverse != 0.0f)
	{
		t0 = QF (QCPP_ADDRESS (self, fld::weapon, 201602));
		t1 = QCPP_ADDRESS (self, fld::weaponflags, 201603);
		qc::CycleWeaponReverseCommand (self, G->TRUE_, self->weapon, QI (t0), self->weaponflags, t1);
		// };
		return;
	}
	// else         { CycleWeaponCommand(cVR_MainHand, self.weapon, &self.weapon, self.weaponflags, &self.weaponflags); }
	t0 = QF (QCPP_ADDRESS (self, fld::weapon, 201611));
	t1 = QCPP_ADDRESS (self, fld::weaponflags, 201612);
	qc::CycleWeaponCommand (self, G->TRUE_, self->weapon, QI (t0), self->weaponflags, t1);
	// };
}

// weapons.qc:4746
void VR_Impulse_WeaponButton (float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Impulse_WeaponButton);
	const Ent self = game::self ();
	float t4, t5;
	// if(VRGetWeapon(xHand) == WID_GRAPPLE) { VR_Grapple_Detach(xHand); }
	if (((self->weapon * (xHand != G->cVR_OffHand)) + (self->weapon2 * (xHand == G->cVR_OffHand))) == 1.0f)
	{
		qc::VR_Grapple_Detach (xHand);
		// };
		return;
	}
	// else if(VR_FlatPlay(self) && !VR_HasOtherAmmo(xHand) && !VRIsHandWeaponless(self, xHand))
	t4 = qc::VR_FlatPlay (G->self);
	t5 = t4 != 0.0f;
	if (QI (t5))
	{
		t5 = !qc::VR_HasOtherAmmo (self, xHand);
	}
	if ((t4 && t5) && !(((self->weapon * (xHand != G->cVR_OffHand)) + (self->weapon2 * (xHand == G->cVR_OffHand))) == 0.0f))
	{
		// dprint(sprintf("ammo switch: no other ammo, hand %g's grip flipped (if it may be)\n", xHand)); // (flat_ammo_key_test.sh)
		bi::dprint (bi::sprintf (qstr::ammo_switch_no_other_ammo_hand, xHand));
		// VR_RevGrip_Flip(xHand);
		qc::VR_RevGrip_Flip (self, xHand);
		// };
		return;
	}
	// else { ToggleSecondaryAmmo(xHand); }
	qc::ToggleSecondaryAmmo (xHand);
	// };
}

// weapons.qc:4768
void VR_FlatToolgun_Toggle (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlatToolgun_Toggle);
	// if(!self.ishuman || self.health <= 0)
	if (!self->ishuman || self->health <= 0.0f)
	{
		// return;
		return;
	}
	// if(self.weapon == WID_TOOLGUN && self.vr_flattg_on)
	if ((self->weapon == 19.0f) && self->vr_flattg_on)
	{
		// VRPassEntWeapon(self, cVR_MainHand, self.vr_flattg_wid); // (the weapon kept meanwhile: back as it was)
		qc::VRPassEntWeapon (self, G->TRUE_, self->vr_flattg_wid);
		// VRSetEntWeaponFlags(self, cVR_MainHand, self.vr_flattg_flags);
		qc::VRSetEntWeaponFlags (self, G->TRUE_, self->vr_flattg_flags);
		// VRSetEntWeaponInst(self, cVR_MainHand, WeaponInst_Owned(self, self.vr_flattg_wid, self.vr_flattg_inst));
		I (OFS_RETURN) = qc::WeaponInst_Owned (self, self->vr_flattg_wid, self->vr_flattg_inst).ofs ();
		qc::VRSetEntWeaponInst (self, G->TRUE_, Ent (QI (F (OFS_RETURN))));
		// self.vr_flattg_on = FALSE;
		self.set (&qfields::vr_flattg_on, 0.0f);
		// self.vr_flattg_inst = world;
		self.set (&qfields::vr_flattg_inst, G->world);
		// W_SetCurrentAmmo();
		qc::W_SetCurrentAmmo (self);
		// dprint(sprintf("flat toolgun: put away, back to weapon %g\n", self.weapon));
		bi::dprint (bi::sprintf (qstr::flat_toolgun_put_away_back_to, self->weapon));
		// return;
		return;
	}
	// if(self.weapon == WID_TOOLGUN)
	if (self->weapon == 19.0f)
	{
		// return; // (a toolgun taken by hand: it stays)
		return;
	}
	// ammosync: a weapon still kept from before (the toolgun left the hand some other way and the kept one found no
	// place: VR_FlatToolgun_Guard) is never written over: it goes to a holster first, or this press is refused
	if (self->vr_flattg_on && !qc::VR_FlatToolgun_Stow (self))
	{
		Con_DPrintf ("flat toolgun: refused: weapon %g still kept and every holster taken\n", self->vr_flattg_wid);
		return;
	}
	// self.vr_flattg_on = TRUE;
	self.set (&qfields::vr_flattg_on, G->TRUE_);
	// self.vr_flattg_wid = self.weapon;
	self.set (&qfields::vr_flattg_wid, self->weapon);
	// self.vr_flattg_flags = self.weaponflags;
	self.set (&qfields::vr_flattg_flags, self->weaponflags);
	// self.vr_flattg_inst = VRGetEntWeaponInst(self, cVR_MainHand);
	self.set (&qfields::vr_flattg_inst, qc::VRGetEntWeaponInst (self, G->TRUE_));
	// VRSetEntWeapon(self, cVR_MainHand, WID_TOOLGUN);
	qc::VRSetEntWeapon (self, G->TRUE_, 19.0f);
	// VRSetEntWeaponFlags(self, cVR_MainHand, 0);
	qc::VRSetEntWeaponFlags (self, G->TRUE_, 0.0f);
	// VRSetEntWeaponInst(self, cVR_MainHand, WeaponInst_New(0));
	I (OFS_RETURN) = qc::WeaponInst_New (0.0f).ofs ();
	qc::VRSetEntWeaponInst (self, G->TRUE_, Ent (QI (F (OFS_RETURN))));
	// W_SetCurrentAmmo();
	qc::W_SetCurrentAmmo (self);
	// dprint(sprintf("flat toolgun: in the main hand (weapon %g kept)\n", self.vr_flattg_wid));
	bi::dprint (bi::sprintf (qstr::flat_toolgun_in_the_main_hand, self->vr_flattg_wid));
	// };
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
		return G->TRUE_;
	}
	const float order[6] = {G->QVR_HS_RIGHT_HIP_HOLSTER_,
	                        G->AID_LAVA_NAILS_, // (QVR_HS_LEFT_HIP_HOLSTER)
	                        G->QVR_HS_RIGHT_UPPER_HOLSTER_,
	                        G->FL_CLIENT_, // (QVR_HS_LEFT_UPPER_HOLSTER)
	                        G->QVR_HS_RIGHT_SHOULDER_HOLSTER_,
	                        G->QVR_HS_LEFT_SHOULDER_HOLSTER_};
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
		return G->TRUE_;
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
		qc::VRPassEntWeapon (self, G->TRUE_, self->vr_flattg_wid);
		qc::VRSetEntWeaponFlags (self, G->TRUE_, self->vr_flattg_flags);
		qc::VRSetEntWeaponInst (self, G->TRUE_, qc::WeaponInst_Owned (self, self->vr_flattg_wid, self->vr_flattg_inst));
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
		// return;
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
	// if(VR_FlatHolster_Impulses())
	t0 = qc::VR_FlatHolster_Impulses () != 0.0f;
	if (QI (t0))
	{
		// return;
		return;
	}
	// if(!deathmatch && (self.impulse == 149 || (self.impulse >= 150 && self.impulse < 190)))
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
		// float cheatHand = cVR_MainHand;
		cheatHand = G->TRUE_;
		// float cheatWid = self.impulse == 149 ? rint(cvar_hget(cvarh_vr_test_give_wid)) : self.impulse - 150;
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
		// float cheatFlags = self.impulse == 149 ? rint(cvar_hget(cvarh_vr_test_give_flags)) : 0;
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
		// float cheatVar = self.impulse == 149 ? rint(cvar_hget(cvarh_vr_test_give_variant)) : 0;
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
		// if(self.impulse >= 170)
		if (E (G->self)->impulse >= 170.0f)
		{
			// cheatHand = cVR_OffHand;
			cheatHand = G->cVR_OffHand;
			// cheatWid = self.impulse - 170;
			cheatWid = E (G->self)->impulse - 170.0f;
		}
		// float adAnyway = self.impulse == 149 && cvar_hget(cvarh_vr_test_give_ad) && VR_IsADGun(cheatWid);
		adAnyway = (E (G->self)->impulse == 149.0f && qbi::cvar_hget (G->cvarh_vr_test_give_ad)) &&
		           qc::VR_IsADGun (cheatWid);
		// if(adAnyway)
		if (adAnyway != 0.0f)
		{
			// entity made = spawn(); // (VR_ADGun_Ensure's, defined later: setmodel makes and precaches it)
			made = bi::spawn ().ofs ();
			// setmodel(made, WeaponIdToModel(cheatWid, 0));
			bi::setmodel (Ent (made), Str (QI (qc::WeaponIdToModel (cheatWid, 0.0f).bits ())));
			// remove(made);
			bi::remove (Ent (made));
		}
		// if(cheatWid < 0 || (cheatWid >= WID_ADROCKET && cheatWid <= WID_ADCROSSBOW && !VR_ADGun_Available() && !adAnyway))
		t0 = cheatWid < 0.0f;
		if (!QI (t0))
		{
			t2 = cheatWid <= 28.0f;
			t1 = (cheatWid >= 20.0f) && t2;
			if (QI (t1))
			{
				t2 = !qc::VR_ADGun_Available ();
			}
			t1 = t1 && t2;
			t1 = t1 && (!adAnyway);
		}
		if (t0 || t1)
		{
			// self.impulse = 0;
			game::self ().set (&qfields::impulse, 0.0f);
			// return;
			return;
		}
		// self.impulse = 0;
		game::self ().set (&qfields::impulse, 0.0f);
		// if(cheatWid > WID_LAST)
		if (cheatWid > 31.0f)
		{
			// return; // no such weapon (it broke the hand's weapon state)
			return;
		}
		// VR_WeaponUtil_EntAddWeapon(self, cheatWid);
		qc::VR_WeaponUtil_EntAddWeapon (G->self, cheatWid);
		// VRGiveEntWeapon(self, cheatHand, cheatWid, cheatFlags, WeaponIdToBaseClipSize(cheatWid)); // (a new one: the old is gone)
		F (OFS_RETURN) = qc::WeaponIdToBaseClipSize (cheatWid);
		qc::VRGiveEntWeapon (G->self, cheatHand, cheatWid, cheatFlags, F (OFS_RETURN));
		// if(cheatVar == 1)
		if (cheatVar == 1.0f)
		{
			// VRGetEntWeaponInst(self, cheatHand).wi_adup = AD_UpgradeFor(cheatWid);
			t0 = qc::VRGetEntWeaponInst (G->self, cheatHand).bits ();
			F (OFS_RETURN) = qc::AD_UpgradeFor (cheatWid);
			Ent (QI (t0)).set (&qfields::wi_adup, F (OFS_RETURN));
			// else if(cheatVar == 2 && cheatWid == WID_SUPER_SHOTGUN)
		}
		else if ((cheatVar == 2.0f) && (cheatWid == 5.0f))
		{
			// VRGetEntWeaponInst(self, cheatHand).wi_dwvar = DW_VAR_ROTARY;
			I (OFS_RETURN) = qc::VRGetEntWeaponInst (G->self, cheatHand).ofs ();
			Ent (I (OFS_RETURN)).set (&qfields::wi_dwvar, G->TRUE_);
		}
		// if(cheatVar)
		if (cheatVar != 0.0f)
		{
			// VRSetEntWeaponClip(self, cheatHand, VR_ClipSizeIn(self, cheatHand));
			F (OFS_RETURN) = qc::VR_ClipSizeIn (G->self, cheatHand);
			qc::VRSetEntWeaponClip (G->self, cheatHand, F (OFS_RETURN));
		}
		// W_SetCurrentAmmoFor(cheatHand);
		qc::W_SetCurrentAmmoFor (game::self (), cheatHand);
		// self.impulse = 0;
		game::self ().set (&qfields::impulse, 0.0f);
		// return;
		return;
	}
#ifdef QVR_TESTS
	// if(!deathmatch && self.impulse >= 90 && self.impulse < 96)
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
		// float hs = self.impulse - 90;
		hs = E (G->self)->impulse - 90.0f;
		// self.impulse = 0;
		game::self ().set (&qfields::impulse, 0.0f);
		// VR_WeaponUtil_EntAddWeapon(self, WID_SHOTGUN);
		qc::VR_WeaponUtil_EntAddWeapon (G->self, 4.0f);
		// entity hsInst = WeaponInst_New(WeaponIdToBaseClipSize(WID_SHOTGUN));
		hsInst = qc::WeaponInst_New (qc::WeaponIdToBaseClipSize (4.0f)).ofs ();
		// string hsModel = WeaponIdToModel(WID_SHOTGUN, 0);
		hsModel = qc::WeaponIdToModel (4.0f, 0.0f).id ();
		// if(hs == 0) { self.holsterweapon0 = WID_SHOTGUN; self.holsterweaponflags0 = 0; self.holsterweaponinst0 = hsInst; self.holsterweaponmodel0 = hsModel; }
		if (hs == 0.0f)
		{
			game::self ().set (&qfields::holsterweapon0, 4.0f);
			game::self ().set (&qfields::holsterweaponflags0, 0.0f);
			game::self ().set (&qfields::holsterweaponinst0, Ent (hsInst));
			game::self ().set (&qfields::holsterweaponmodel0, game::Str (hsModel));
		}
		// if(hs == 1) { self.holsterweapon1 = WID_SHOTGUN; self.holsterweaponflags1 = 0; self.holsterweaponinst1 = hsInst; self.holsterweaponmodel1 = hsModel; }
		if (hs == 1.0f)
		{
			game::self ().set (&qfields::holsterweapon1, 4.0f);
			game::self ().set (&qfields::holsterweaponflags1, 0.0f);
			game::self ().set (&qfields::holsterweaponinst1, Ent (hsInst));
			game::self ().set (&qfields::holsterweaponmodel1, game::Str (hsModel));
		}
		// if(hs == 2) { self.holsterweapon2 = WID_SHOTGUN; self.holsterweaponflags2 = 0; self.holsterweaponinst2 = hsInst; self.holsterweaponmodel2 = hsModel; }
		if (hs == 2.0f)
		{
			game::self ().set (&qfields::holsterweapon2, 4.0f);
			game::self ().set (&qfields::holsterweaponflags2, 0.0f);
			game::self ().set (&qfields::holsterweaponinst2, Ent (hsInst));
			game::self ().set (&qfields::holsterweaponmodel2, game::Str (hsModel));
		}
		// if(hs == 3) { self.holsterweapon3 = WID_SHOTGUN; self.holsterweaponflags3 = 0; self.holsterweaponinst3 = hsInst; self.holsterweaponmodel3 = hsModel; }
		if (hs == 3.0f)
		{
			game::self ().set (&qfields::holsterweapon3, 4.0f);
			game::self ().set (&qfields::holsterweaponflags3, 0.0f);
			game::self ().set (&qfields::holsterweaponinst3, Ent (hsInst));
			game::self ().set (&qfields::holsterweaponmodel3, game::Str (hsModel));
		}
		// if(hs == 4) { self.holsterweapon4 = WID_SHOTGUN; self.holsterweaponflags4 = 0; self.holsterweaponinst4 = hsInst; self.holsterweaponmodel4 = hsModel; }
		if (hs == 4.0f)
		{
			game::self ().set (&qfields::holsterweapon4, 4.0f);
			game::self ().set (&qfields::holsterweaponflags4, 0.0f);
			game::self ().set (&qfields::holsterweaponinst4, Ent (hsInst));
			game::self ().set (&qfields::holsterweaponmodel4, game::Str (hsModel));
		}
		// if(hs == 5) { self.holsterweapon5 = WID_SHOTGUN; self.holsterweaponflags5 = 0; self.holsterweaponinst5 = hsInst; self.holsterweaponmodel5 = hsModel; }
		if (hs == 5.0f)
		{
			game::self ().set (&qfields::holsterweapon5, 4.0f);
			game::self ().set (&qfields::holsterweaponflags5, 0.0f);
			game::self ().set (&qfields::holsterweaponinst5, Ent (hsInst));
			game::self ().set (&qfields::holsterweaponmodel5, game::Str (hsModel));
		}
		// dprint(sprintf("holster give: %s holster %g a shotgun\n", self.netname, hs));
		bi::dprint (bi::sprintf (qstr::holster_give_s_holster_g_a, E (G->self)->netname.bits (), hs));
		// return;
		return;
	}
	// if(!deathmatch && self.impulse == 148)
	t0 = !G->deathmatch;
	if (QI (t0))
	{
		t1 = E (G->self)->impulse == 148.0f;
	}
	if (t0 && t1)
	{
		// self.impulse = 0;
		game::self ().set (&qfields::impulse, 0.0f);
		// for(float hsc = 0; hsc < 6; hsc++)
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
			QCPP_CALL (202015, 4, qct::VR_FlatHolster_Set);
			// }
			hsc = hsc + 1.0f;
		}
		// dprint(sprintf("holster give: %s every holster emptied\n", self.netname));
		bi::dprint (bi::sprintf (qstr::holster_give_s_every_holster_emptied, E (G->self)->netname.bits ()));
		// return;
		return;
	}
#endif
	// if(self.impulse == 46 || self.impulse == 50 || self.impulse == 51)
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
		// float fgWant = self.impulse == 50 ? cVR_OffHand : (self.impulse == 51 ? cVR_MainHand : -1);
		if (E (G->self)->impulse == 50.0f)
		{
			ternary_77513 = G->cVR_OffHand;
		}
		else
		{
			if (E (G->self)->impulse == 51.0f)
			{
				ternary_77514 = G->TRUE_;
			}
			else
			{
				ternary_77514 = -1.0f;
			}
			ternary_77513 = ternary_77514;
		}
		fgWant = ternary_77513;
		// self.impulse = 0;
		game::self ().set (&qfields::impulse, 0.0f);
		// if(VR_FlatPlay(self))
		t0 = qc::VR_FlatPlay (G->self) != 0.0f;
		if (QI (t0))
		{
			// VR_Forcegrab_FlatGrab(fgWant);
			qc::VR_Forcegrab_FlatGrab (game::self (), fgWant);
		}
		// return;
		return;
	}
	// if(self.impulse == 49)
	if (E (G->self)->impulse == 49.0f)
	{
		// self.impulse = 0;
		game::self ().set (&qfields::impulse, 0.0f);
		// VR_FlatToolgun_Toggle();
		qc::VR_FlatToolgun_Toggle (game::self ());
		// return;
		return;
	}
	// if(self.impulse == 52)
	if (E (G->self)->impulse == 52.0f)
	{
		// self.impulse = 0;
		game::self ().set (&qfields::impulse, 0.0f);
		// VR_Attach_Key(self);
		qc::VR_Attach_Key (G->self);
		// return;
		return;
	}
	// if(self.impulse == 47 && VR_FlatPlay(self))
	if (E (G->self)->impulse == 47.0f && qc::VR_FlatPlay (G->self))
	{
		// self.impulse = 0;
		game::self ().set (&qfields::impulse, 0.0f);
		// VR_Forcegrab_FlatDrop();
		qc::VR_Forcegrab_FlatDrop ();
		// return;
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
	// if((self.impulse == 53 || self.impulse == 54 || self.impulse == 56) && VR_FlatPlay(self))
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
		// VR_FlatReload_ProcCancelAll("a quick melee (a shove)"); // (flatprocreload: its round back in the pouch)
		qc::VR_FlatReload_ProcCancelAll (qstr::a_quick_melee_a_shove);
		// VR_FlatShove(self.impulse == 53 ? cVR_OffHand : cVR_MainHand, self.impulse == 56);
		if (E (G->self)->impulse == 53.0f)
		{
			ternary_77515 = G->cVR_OffHand;
		}
		else
		{
			ternary_77515 = G->TRUE_;
		}
		qc::VR_FlatShove (ternary_77515, float (E (G->self)->impulse == 56.0f));
		// self.impulse = 0;
		game::self ().set (&qfields::impulse, 0.0f);
		// return;
		return;
	}
	// if((self.impulse == 58 || self.impulse == 59) && VR_FlatPlay(self))
	t0 = E (G->self)->impulse == 58.0f;
	if (!QI (t0))
	{
		t1 = E (G->self)->impulse == 59.0f;
	}
	if ((t0 || t1) && qc::VR_FlatPlay (G->self))
	{
		// VR_FlatReload_ProcCancelAll("a quick melee (a bash)");
		qc::VR_FlatReload_ProcCancelAll (qstr::a_quick_melee_a_bash);
		// VR_FlatBash(self.impulse == 58 ? cVR_OffHand : cVR_MainHand);
		if (E (G->self)->impulse == 58.0f)
		{
			ternary_77516 = G->cVR_OffHand;
		}
		else
		{
			ternary_77516 = G->TRUE_;
		}
		qc::VR_FlatBash (ternary_77516);
		// self.impulse = 0;
		game::self ().set (&qfields::impulse, 0.0f);
		// return;
		return;
	}
	// if(self.impulse == 55 && VR_FlatPlay(self))
	if (E (G->self)->impulse == 55.0f && qc::VR_FlatPlay (G->self))
	{
		// self.impulse = 0;
		game::self ().set (&qfields::impulse, 0.0f);
		// VR_FlatReload_Key();
		qc::VR_FlatReload_Key ();
		// return;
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
		// if(self.impulse == 99)
		switch (qcpp_case (E (G->self)->impulse))
		{
			case 99:
				// VR_FlatReload_ProcTake();
				qc::VR_FlatReload_ProcTake ();
				// else if(self.impulse == 107)
				break;
			case 107:
				// VR_FlatReload_ProcOpen();
				qc::VR_FlatReload_ProcOpen ();
				// else if(self.impulse == 108)
				break;
			case 108:
				// VR_FlatReload_ProcClose();
				qc::VR_FlatReload_ProcClose ();
				// else if(self.impulse == 109)
				break;
			case 109:
				// VR_FlatReload_ProcEject();
				qc::VR_FlatReload_ProcEject ();
				break;
			case 110:
				// reloadcancel (2026-12-10): the client's cancel by a shot, its fire button held back till the gun is back in
				// its pose (vr_flatprocreload.cpp sendFire): the game's own "fired" cancel, as the button would have.
				qc::VR_FlatReload_ProcCancelAll (qstr::fired);
				// else
				// VR_FlatReload_ProcCancelAll("the client's cancel");
				break;
			default:
				qc::VR_FlatReload_ProcCancelAll (qstr::the_client_s_cancel);
				// self.impulse = 0;
				break;
		}
		game::self ().set (&qfields::impulse, 0.0f);
		// return;
		return;
	}
	// if(self.impulse == 57 && VR_FlatPlay(self))
	if (E (G->self)->impulse == 57.0f && qc::VR_FlatPlay (G->self))
	{
		// self.impulse = 0;
		game::self ().set (&qfields::impulse, 0.0f);
		// VR_FlatGrenade_Key();
		qc::VR_FlatGrenade_Key ();
		// return;
		return;
	}
	// if((self.impulse == 39 || self.impulse == 40 || self.impulse == 41) && VR_FlatPlay(self))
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
		// float throwUp = self.impulse == 40;
		throwUp = E (G->self)->impulse == 40.0f;
		// float throwCancel = self.impulse == 41;
		throwCancel = E (G->self)->impulse == 41.0f;
		// self.impulse = 0;
		game::self ().set (&qfields::impulse, 0.0f);
		// if(throwCancel)
		if (throwCancel != 0.0f)
		{
			// VR_FlatThrow_Cancel();
			qc::VR_FlatThrow_Cancel (game::self ());
			// return;
			return;
		}
		// else if(throwUp)
		if (throwUp != 0.0f)
		{
			// VR_FlatThrow_Release();
			qc::VR_FlatThrow_Release ();
			// return;
			return;
		}
		// VR_FlatThrow_Press();
		qc::VR_FlatThrow_Press (game::self ());
		// return;
		return;
	}
	// if((self.impulse == 96 || self.impulse == 97 || self.impulse == 98) && VR_FlatPlay(self))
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
		// float grabImp = self.impulse;
		grabImp = E (G->self)->impulse;
		// self.impulse = 0;
		game::self ().set (&qfields::impulse, 0.0f);
		// if(grabImp == 96)
		if (grabImp == 96.0f)
		{
			// VR_FlatGrab_Toggle();
			qc::VR_FlatGrab_Toggle ();
			// return;
			return;
		}
		// else if(grabImp == 97)
		if (grabImp == 97.0f)
		{
			// VR_FlatGrab_HoldStart();
			qc::VR_FlatGrab_HoldStart ();
			// return;
			return;
		}
		// VR_FlatGrab_HoldEnd();
		qc::VR_FlatGrab_HoldEnd ();
		// return;
		return;
	}
	// if(self.impulse == 48 && VR_FlatPlay(self))
	if (E (G->self)->impulse == 48.0f && qc::VR_FlatPlay (G->self))
	{
		// self.impulse = 0;
		game::self ().set (&qfields::impulse, 0.0f);
		// VR_FlatSwapHands(self);
		qc::VR_FlatSwapHands (G->self);
		// return;
		return;
	}
	// if(self.impulse >= 1 && self.impulse <= 8)
	t0 = E (G->self)->impulse >= 1.0f;
	if (QI (t0))
	{
		t1 = E (G->self)->impulse <= 8.0f;
	}
	if (t0 && t1)
	{
		// if(VR_FlatPlay(self) && (self.impulse == 1 || self.impulse == 2))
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
			// float flatHand = self.impulse == 1 ? cVR_OffHand : cVR_MainHand;
			if (E (G->self)->impulse == 1.0f)
			{
				ternary_77521 = G->cVR_OffHand;
			}
			else
			{
				ternary_77521 = G->TRUE_;
			}
			flatHand = ternary_77521;
			// self.impulse = 0;
			game::self ().set (&qfields::impulse, 0.0f);
			// if(VR_Impulse_HandReady(flatHand) && !VR_Grapple_ButtonsBusy(flatHand))
			t0 = qc::VR_Impulse_HandReady (game::self (), flatHand);
			t1 = t0 != 0.0f;
			if (QI (t1))
			{
				t1 = !qc::VR_Grapple_ButtonsBusy (flatHand);
			}
			if (t0 && t1)
			{
				// VR_Impulse_CycleHand(flatHand, FALSE);
				qc::VR_Impulse_CycleHand (game::self (), flatHand, G->cVR_OffHand);
			}
			// return;
			return;
		}
		// if(getWeaponCycleMode() == QVR_WEAPONCYCLEMODE_ALLOWED)
		F (OFS_RETURN) = qc::getWeaponCycleMode (game::self ());
		if (F (OFS_RETURN) == G->TRUE_)
		{
			// W_ChangeWeapon();
			qc::W_ChangeWeapon (game::self ());
		}
		// if(self.impulse == 42) { VR_Impulse_WeaponButton(cVR_OffHand); }
	}
	if (E (G->self)->impulse == 42.0f)
	{
		qc::VR_Impulse_WeaponButton (G->cVR_OffHand);
	}
	// if(self.impulse == 43) { VR_Impulse_WeaponButton(cVR_MainHand); }
	if (E (G->self)->impulse == 43.0f)
	{
		qc::VR_Impulse_WeaponButton (G->TRUE_);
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
		qc::VR_Grapple_QuickRelease (game::self (), G->cVR_OffHand);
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
		qc::VR_Grapple_QuickRelease (game::self (), G->TRUE_);
	}
	// if(self.impulse >= 225 && self.impulse <= 226)
	t0 = E (G->self)->impulse >= 225.0f;
	if (QI (t0))
	{
		t6 = E (G->self)->impulse <= 226.0f;
	}
	if (t0 && t6)
	{
		// if(getWeaponCycleMode() == QVR_WEAPONCYCLEMODE_ALLOWED)
		F (OFS_RETURN) = qc::getWeaponCycleMode (game::self ());
		if (F (OFS_RETURN) == G->TRUE_)
		{
			// W_ChangeWeapon();
			qc::W_ChangeWeapon (game::self ());
		}
		// if(self.impulse == 9)
	}
	if (E (G->self)->impulse == 9.0f)
	{
		// CheatCommand();
		qc::CheatCommand (game::self ());
	}
	// if(self.impulse == 11)
	if (E (G->self)->impulse == 11.0f)
	{
		// ServerflagsCommand();
		qc::ServerflagsCommand ();
	}
	// if(self.impulse == 14)
	if (E (G->self)->impulse == 14.0f)
	{
		// CheatSpawnAllWeaponDrops();
		qc::CheatSpawnAllWeaponDrops ();
	}
	// if(self.impulse == 17)
	if (E (G->self)->impulse == 17.0f)
	{
		// CheatSpawnWeaponDrop(WID_GRAPPLE);
		qc::CheatSpawnWeaponDrop (1.0f);
	}
	// if(self.impulse == 10 || self.impulse == 12)
	t0 = E (G->self)->impulse == 10.0f;
	if (!QI (t0))
	{
		t6 = E (G->self)->impulse == 12.0f;
	}
	if (t0 || t6)
	{
		// float cycleHand = self.impulse == 12 ? cVR_OffHand : cVR_MainHand;
		if (E (G->self)->impulse == 12.0f)
		{
			ternary_77523 = G->cVR_OffHand;
		}
		else
		{
			ternary_77523 = G->TRUE_;
		}
		cycleHand = ternary_77523;
		// if(VR_Impulse_HandReady(cycleHand) && !VR_Grapple_ButtonsBusy(cycleHand) && !VR_Reload_MagIn(self, cycleHand))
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
			// VR_Impulse_CycleHand(cycleHand, FALSE);
			qc::VR_Impulse_CycleHand (game::self (), cycleHand, G->cVR_OffHand);
		}
		// if(self.impulse == 15 || self.impulse == 16)
	}
	t0 = E (G->self)->impulse == 15.0f;
	if (!QI (t0))
	{
		t6 = E (G->self)->impulse == 16.0f;
	}
	if (t0 || t6)
	{
		// float backHand = self.impulse == 16 ? cVR_OffHand : cVR_MainHand;
		if (E (G->self)->impulse == 16.0f)
		{
			ternary_77525 = G->cVR_OffHand;
		}
		else
		{
			ternary_77525 = G->TRUE_;
		}
		backHand = ternary_77525;
		// if(VR_Impulse_HandReady(backHand))
		t0 = qc::VR_Impulse_HandReady (game::self (), backHand) != 0.0f;
		if (QI (t0))
		{
			// VR_Impulse_CycleHand(backHand, TRUE);
			qc::VR_Impulse_CycleHand (game::self (), backHand, G->TRUE_);
		}
		// if(self.impulse == 200)
	}
	if (E (G->self)->impulse == 200.0f)
	{
		// WetsuitCheat();
		qc::WetsuitCheat (game::self ());
	}
	// if(self.impulse == 201)
	if (E (G->self)->impulse == 201.0f)
	{
		// EmpathyShieldsCheat();
		qc::EmpathyShieldsCheat (game::self ());
	}
	// if(self.impulse == 205)
	if (E (G->self)->impulse == 205.0f)
	{
		// Genocide();
		qc::Genocide ();
	}
	// if(self.impulse == 206)
	if (E (G->self)->impulse == 206.0f)
	{
		// ToggleDump();
		qc::ToggleDump ();
	}
	// if(self.impulse == 202)
	if (E (G->self)->impulse == 202.0f)
	{
		// DumpEntities();
		qc::DumpEntities ();
	}
	// if(self.impulse == 203)
	if (E (G->self)->impulse == 203.0f)
	{
		// DumpLiveEntities();
		qc::DumpLiveEntities ();
	}
	// if(self.impulse == 254)
	if (E (G->self)->impulse == 254.0f)
	{
		// InvisibilityCheat();
		qc::InvisibilityCheat (game::self ());
	}
	// if(self.impulse == 255)
	if (E (G->self)->impulse == 255.0f)
	{
		// QuadCheat();
		qc::QuadCheat (game::self ());
	}
	// if(self.impulse == 190)
	if (E (G->self)->impulse == 190.0f)
	{
		// VR_Cheat_TogglePowerup(super_damage_finished, super_time, IID_QUAD, "Quad Damage");
		qc::VR_Cheat_TogglePowerup (game::self (), fld::super_damage_finished, fld::super_time, G->MOVETYPE_BOUNCE_, qstr::quad_damage);
	}
	// if(self.impulse == 191)
	if (E (G->self)->impulse == 191.0f)
	{
		// VR_Cheat_TogglePowerup(invincible_finished, invincible_time, IID_INVULNERABILITY, "Pentagram of Protection");
		qc::VR_Cheat_TogglePowerup (game::self (),
		                            fld::invincible_finished,
		                            fld::invincible_time,
		                            G->FL_CLIENT_,
		                            qstr::pentagram_of_protection);
	}
	// if(self.impulse == 192)
	if (E (G->self)->impulse == 192.0f)
	{
		// VR_Cheat_TogglePowerup(invisible_finished, invisible_time, IID_INVISIBILITY, "Ring of Shadows");
		qc::VR_Cheat_TogglePowerup (game::self (), fld::invisible_finished, fld::invisible_time, G->AID_PLASMA_, qstr::ring_of_shadows);
	}
	// if(self.impulse == 193)
	if (E (G->self)->impulse == 193.0f)
	{
		// VR_Cheat_TogglePowerup(radsuit_finished, rad_time, IID_SUIT, "Biosuit");
		qc::VR_Cheat_TogglePowerup (game::self (), fld::radsuit_finished, fld::rad_time, G->QVR_HS_RIGHT_UPPER_HOLSTER_, qstr::biosuit);
	}
	// if(self.impulse == 194)
	if (E (G->self)->impulse == 194.0f)
	{
		// VR_Cheat_HealthArmor();
		qc::VR_Cheat_HealthArmor (game::self ());
	}
	// if(self.impulse == 195)
	if (E (G->self)->impulse == 195.0f)
	{
		// VR_Cheat_Die(0);
		qc::VR_Cheat_Die (0.0f);
	}
	// if(self.impulse == 196)
	if (E (G->self)->impulse == 196.0f)
	{
		// VR_Cheat_Die(1);
		qc::VR_Cheat_Die (1.0f);
	}
	// if(self.impulse == 197)
	if (E (G->self)->impulse == 197.0f)
	{
		// VR_Cheat_Die(2);
		qc::VR_Cheat_Die (2.0f);
	}
	// if(self.impulse == 239) // QVR: every grappling hook's state, its gun's place and its rope (vr_grapple.qc)
	if (E (G->self)->impulse == 239.0f)
	{
		// VR_Grapple_Report();
		qc::VR_Grapple_Report ();
	}
	// if(self.impulse == 228) // QVR: the chainsaws in your hands: fuel, engine, cord (vr_chainsaw.qc)
	if (E (G->self)->impulse == 228.0f)
	{
		// VR_Chainsaw_Impulse(FALSE);
		qc::VR_Chainsaw_Impulse (game::self (), G->cVR_OffHand);
	}
	// if(self.impulse == 218) // QVR: each crowbar lying about and in your hands (vr_crowbar.qc)
	if (E (G->self)->impulse == 218.0f)
	{
		// VR_Crowbar_Report();
		qc::VR_Crowbar_Report (game::self ());
	}
	// if(self.impulse == 213) // QVR: the enemy guns in your hands and their ammo (vr_enemyguns.qc)
	if (E (G->self)->impulse == 213.0f)
	{
		// VR_EnemyGuns_Impulse(FALSE);
		qc::VR_EnemyGuns_Impulse (game::self (), G->cVR_OffHand);
	}
	// if(self.impulse == 208) // QVR test: each thrown axe, stuck or not (vr_axestick.qc)
	if (E (G->self)->impulse == 208.0f)
	{
#ifdef QVR_TESTS
		// VR_AxeStick_TestReport();
		qc::VR_AxeStick_TestReport ();
#endif
	}
	// if(self.impulse == 253)
	if (E (G->self)->impulse == 253.0f)
	{
		// float testHand = 0;
		testHand = 0.0f;
		// while(testHand < 2)
		for (;;)
		{
			frame.loop ();
			if (!(testHand < 2.0f))
				break;
			// float testIndex = 0;
			testIndex = 0.0f;
			// while(testIndex < 4)
			for (;;)
			{
				frame.loop ();
				if (!(testIndex < 4.0f))
					break;
				// float testType = weaponhotspotinfo(self, testHand, testIndex, 0);
				testType = bi::weaponhotspotinfo (G->self, testHand, testIndex, 0.0f);
				// if(testType)
				if (testType != 0.0f)
				{
					// dprint("hotspot: hand "); dprint(ftos(testHand)); dprint(" #"); dprint(ftos(testIndex));
					bi::dprint (qstr::hotspot_hand);
					bi::dprint (bi::ftos (testHand));
					bi::dprint (qstr::space_hash);
					bi::dprint (bi::ftos (testIndex));
					// dprint(" type "); dprint(ftos(testType)); dprint(" at "); dprint(vtos(weaponhotspot(self, testHand, testIndex)));
					bi::dprint (qstr::type);
					bi::dprint (bi::ftos (testType));
					bi::dprint (qstr::at);
					bi::dprint (bi::vtos (bi::weaponhotspot (G->self, testHand, testIndex)));
					// dprint(" bias "); dprint(ftos(weaponhotspotinfo(self, testHand, testIndex, 1)));
					bi::dprint (qstr::bias);
					bi::dprint (bi::ftos (bi::weaponhotspotinfo (G->self, testHand, testIndex, 1.0f)));
					// dprint(" share "); dprint(ftos(weaponhotspotinfo(self, testHand, testIndex, 2))); dprint("\n");
					bi::dprint (qstr::share);
					bi::dprint (bi::ftos (bi::weaponhotspotinfo (G->self, testHand, testIndex, 2.0f)));
					bi::dprint (qstr::nl);
				}
				// testIndex = testIndex + 1;
				testIndex = testIndex + 1.0f;
			}
			// }
			// testHand = testHand + 1;
			testHand = testHand + 1.0f;
		}
		// }
	}
	// if(dump_coord == 1)
	if (G->dump_coord == 1.0f)
	{
		// DumpCoordinates();
		qc::DumpCoordinates ();
	}
	// self.impulse = 0;
	game::self ().set (&qfields::impulse, 0.0f);
	// };
}

// weapons.qc:5248
void PlayerLightningGunEffect (Ent self, glm::vec3 xOrigin, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::PlayerLightningGunEffect);
	int ternary;
	glm::vec3 beamEnd, farFrom;
	bool t0;
	// makeforward(VRGetWeaponFireRot(xHand));
	bi::makeforward (qc::VRGetWeaponFireRot (self, xHand));
	// traceline(VR_ShotBackPoint(xHand, xOrigin, v_forward), xOrigin + v_forward*600, TRUE | MOVE_PORTALS, self); // as W_FireLightning
	QSETV (OFS_RETURN, qc::VR_ShotBackPoint (self, xHand, xOrigin, G->v_forward));
	bi::traceline (QV (OFS_RETURN), xOrigin + (G->v_forward * 600.0f), 4097.0f, self);
	// vector beamEnd = trace_endpos;
	beamEnd = G->trace_endpos;
	// if(portal_crossings() > 0)
	t0 = bi::portal_crossings () > 0.0f;
	if (t0)
	{
		// vector farFrom = portal_exit(portal_crossings() - 1);
		farFrom = bi::portal_exit (bi::portal_crossings () - 1.0f);
		// beamEnd = portal_entry(0);
		beamEnd = bi::portal_entry (0.0f);
		// WriteByte(MSG_BROADCAST, SVC_TEMPENTITY);
		qc::WriteByte (to::everyoneLossy (), G->SVC_TEMPENTITY_);
		// WriteByte(MSG_BROADCAST, TE_LIGHTNING2);
		qc::WriteByte (to::everyoneLossy (), G->QVR_HS_RIGHT_HIP_HOLSTER_);
		// WriteEntity(MSG_BROADCAST, world);
		qc::WriteEntity (to::everyoneLossy (), G->world);
		// WriteByte(MSG_BROADCAST, xHand); /* disambiguator ./
		qc::WriteByte (to::everyoneLossy (), xHand);
		// WriteVec3(MSG_BROADCAST, farFrom);
		qc::WriteVec3 (to::everyoneLossy (), farFrom);
		// WriteVec3(MSG_BROADCAST, trace_endpos);
		qc::WriteVec3 (to::everyoneLossy (), G->trace_endpos);
	}
	// WriteByte(MSG_BROADCAST, SVC_TEMPENTITY);
	qc::WriteByte (to::everyoneLossy (), G->SVC_TEMPENTITY_);
	// WriteByte(MSG_BROADCAST, TE_LIGHTNING2);
	qc::WriteByte (to::everyoneLossy (), G->QVR_HS_RIGHT_HIP_HOLSTER_);
	// WriteEntity(MSG_BROADCAST, (vr_fire_prop != world && (self.flags & FL_CLIENT)) ? vr_fire_prop : self);
	if (G->vr_fire_prop != G->world && (float)((int)self->flags & (int)G->FL_CLIENT_))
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
	// WriteVec3(MSG_BROADCAST, xOrigin);
	qc::WriteVec3 (to::everyoneLossy (), xOrigin);
	// WriteVec3(MSG_BROADCAST, beamEnd);
	qc::WriteVec3 (to::everyoneLossy (), beamEnd);
	// }
}

// weapons.qc:5283
void FrameDrawLightningTrail (Ent self, float xHand, float xButton)
{
	QCPP_VM ();
	const FnFrame frame (fnum::FrameDrawLightningTrail);
	float t4 = F (77514); // (read before written on a path: the VM's slot)
	float t9 = F (77519); // (read before written on a path: the VM's slot)
	// if(xButton &&
	if (xButton != 0.0f)
	{
		// VRGetWeapon(xHand) == WID_LIGHTNING &&
		t4 = ((self->weapon * (xHand != G->cVR_OffHand)) + (self->weapon2 * (xHand == G->cVR_OffHand))) == 11.0f;
	}
	t4 = xButton && t4;
	if (QI (t4))
	{
		// (!(VRGetWeaponFlags(xHand) & QVR_WPNFLAG_USE_SECONDARY_AMMO)) &&
		t9 = !(float)((int)((self->weaponflags * (xHand != G->cVR_OffHand)) +
		                    (self->weaponflags2 * (xHand == G->cVR_OffHand))) &
		              (int)G->TRUE_);
	}
	t4 = t4 && t9;
	if (QI (t4))
	{
		// getCurrentAmmoOrClip(xHand) > 0 && !DW_LanceInHand(xHand) && !AD_PlasmaGun(xHand, VRGetWeaponFlags(xHand)))
		t9 = qc::getCurrentAmmoOrClip (self, xHand) > 0.0f;
	}
	if (((t4 && t9) && !qc::DW_LanceInHand (self, xHand)) &&
	    !qc::AD_PlasmaGun (self,
	                       xHand,
	                       (self->weaponflags * (xHand != G->cVR_OffHand)) +
	                           (self->weaponflags2 * (xHand == G->cVR_OffHand))))
	{
		// PlayerLightningGunEffect(VRGetMuzzlePos(xHand), xHand);
		qc::PlayerLightningGunEffect (self,
		                              (self->muzzlepos * float (xHand != G->cVR_OffHand)) +
		                                  (self->offmuzzlepos * float (xHand == G->cVR_OffHand)),
		                              xHand);
		// vr_lg_trail_draws++;
		G->vr_lg_trail_draws = G->vr_lg_trail_draws + 1.0f;
	}
	// }
}

// weapons.qc:5302
void W_TriggerFrame (float xHand, float xPressed)
{
	QCPP_VM ();
	const FnFrame frame (fnum::W_TriggerFrame);
	float ternary, t0;
	// if(DW_LanceCharged(xHand))
	t0 = qc::DW_LanceCharged (game::self (), xHand) != 0.0f;
	if (QI (t0))
	{
		// if(!DW_LanceChargeFrame(xHand, dw_lc_test ? dw_lc_test_press : xPressed))
		if (G->dw_lc_test != 0.0f)
		{
			ternary = G->dw_lc_test_press;
		}
		else
		{
			ternary = xPressed;
		}
		t0 = qc::DW_LanceChargeFrame (game::self (), xHand, ternary);
		if (!QI (t0))
		{
			// return;
			return;
		}
		// xPressed = TRUE;
		xPressed = G->TRUE_;
	}
	// if(xPressed)
	if (xPressed != 0.0f)
	{
		// if(xHand == cVR_OffHand)
		if (xHand == G->cVR_OffHand)
		{
			// W_OffHandAttack();
			qc::W_OffHandAttack ();
			// };
			return;
		}
		// W_Attack();
		qc::W_Attack ();
	}
	// };
}

// weapons.qc:5330
void W_WeaponFrameImpl (float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::W_WeaponFrameImpl);
	float t0, t15;
	// if(VR_PropFire_Frame(xHand))
	t0 = qc::VR_PropFire_Frame (xHand) != 0.0f;
	if (QI (t0))
	{
		// return;
		return;
	}
	// if(VRIsHandCarryingByForegrip(self, xHand))
	if (((((E (G->self)->weapon * (xHand != G->cVR_OffHand)) + (E (G->self)->weapon2 * (xHand == G->cVR_OffHand))) != 0.0f) *
	     (!(!(float)((int)((E (G->self)->weaponflags * (xHand != G->cVR_OffHand)) +
	                       (E (G->self)->weaponflags2 * (xHand == G->cVR_OffHand))) &
	                 (int)G->VR_ATT_DAGGER_)))) != 0.0f)
	{
		// return;
		return;
	}
	// if(VRWeaponLeavingHand(self, xHand))
	t15 = qc::VRWeaponLeavingHand (game::self (), G->self, xHand) != 0.0f;
	if (QI (t15))
	{
		// return;
		return;
	}
	// W_HandFireFrame(xHand, FALSE);
	qc::W_HandFireFrame (xHand, G->cVR_OffHand);
	// }
}

// weapons.qc:5357
void W_HandFireFrame (float xHand, float xProp)
{
	QCPP_VM ();
	const FnFrame frame (fnum::W_HandFireFrame);
	float t25 = F (77536); // (read before written on a path: the VM's slot)
	float pressed, t8, t9, t10, t20, t36;
	// FrameDrawLightningTrail(xHand, VRGetFireButtonPressed(xHand));
	qc::FrameDrawLightningTrail (game::self (),
	                             xHand,
	                             (E (G->self)->button0 * (xHand != G->cVR_OffHand)) +
	                                 (E (G->self)->button3 * (xHand == G->cVR_OffHand)));
	// AD_WidowmakerSpinHook(xHand, VRGetFireButtonPressed(xHand) && (xProp || !VR_Forcegrab_IsHandBusy(self, xHand)));
	t9 = E (G->self)->button3 * (xHand == G->cVR_OffHand);
	t10 = (E (G->self)->button0 * (xHand != G->cVR_OffHand)) + t9;
	t8 = t10 != 0.0f;
	if (QI (t8))
	{
		t8 = xProp != 0.0f;
		if (!QI (t8))
		{
			t8 = !qc::VR_Forcegrab_IsHandBusy (G->self, xHand);
		}
		t8 = xProp || t8;
	}
	qc::AD_WidowmakerSpinHook (game::self (), xHand, float (t10 && t8));
	// if(!deathmatch && time < self.vr_readytime)
	if (!G->deathmatch && G->time < E (G->self)->vr_readytime)
	{
		// return;
		return;
	}
	// if(time < VRGetAttackFinished(xHand))
	if (G->time < ((E (G->self)->attack_finished * (xHand != G->cVR_OffHand)) +
	               (E (G->self)->offhand_attack_finished * (xHand == G->cVR_OffHand))))
	{
		// return;
		return;
	}
	// if(VRGetLavaGunFired(xHand))
	if (((E (G->self)->mainHandLavaGunFired * (xHand != G->cVR_OffHand)) +
	     (E (G->self)->offHandLavaGunFired * (xHand == G->cVR_OffHand))) != 0.0f)
	{
		// if(!VRGetFireButtonPressed(xHand) &&
		t20 = !((E (G->self)->button0 * (xHand != G->cVR_OffHand)) + (E (G->self)->button3 * (xHand == G->cVR_OffHand)));
		if (QI (t20))
		{
			// (VRGetWeapon(xHand) == WID_NAILGUN || VRGetWeapon(xHand) == WID_SUPER_NAILGUN))
			t25 = ((E (G->self)->weapon * (xHand != G->cVR_OffHand)) +
			       (E (G->self)->weapon2 * (xHand == G->cVR_OffHand))) == 6.0f ||
			      ((E (G->self)->weapon * (xHand != G->cVR_OffHand)) +
			       (E (G->self)->weapon2 * (xHand == G->cVR_OffHand))) == 7.0f;
		}
		if (t20 && t25)
		{
			// sound(self, VRGetHandChannel(xHand), "lavagun/snail.wav", 1, ATTN_NORM);
			qc::sound (G->self,
			           (G->FL_CLIENT_ * (xHand != G->cVR_OffHand)) +
			               (G->QVR_HS_RIGHT_UPPER_HOLSTER_ * (xHand == G->cVR_OffHand)),
			           qstr::lavagun_snail_wav,
			           1.0f,
			           G->TRUE_);
			// particle2(VRGetMuzzlePos(xHand), '0 0 0', QVR_PARTICLE_PRESET_SMOKE, 6);
			bi::particle2 ((E (G->self)->muzzlepos * float (xHand != G->cVR_OffHand)) +
			                   (E (G->self)->offmuzzlepos * float (xHand == G->cVR_OffHand)),
			               glm::vec3 (0.0f, 0.0f, 0.0f),
			               G->QVR_HS_RIGHT_SHOULDER_HOLSTER_,
			               6.0f);
			// VRSetLavaGunFired(xHand, 0);
			qc::VRSetLavaGunFired (game::self (), xHand, 0.0f);
		}
		// float pressed = VRGetFireButtonPressed(xHand);
	}
	pressed = (E (G->self)->button0 * (xHand != G->cVR_OffHand)) + (E (G->self)->button3 * (xHand == G->cVR_OffHand));
	// if(xProp)
	if (xProp != 0.0f)
	{
		// W_TriggerFrame(xHand, pressed);
		qc::W_TriggerFrame (xHand, pressed);
		// return;
		return;
	}
	// if(VR_Forcegrab_IsHandBusy(self, xHand) || VR_FlatReload_Busy(self, xHand) || VR_FlatDual_TripWithGun(self, xHand))
	t36 = qc::VR_Forcegrab_IsHandBusy (G->self, xHand);
	if (!(t36 != 0.0f))
	{
		F (OFS_RETURN) = qc::VR_FlatReload_Busy (G->self, xHand);
	}
	if ((t36 || F (OFS_RETURN)) || qc::VR_FlatDual_TripWithGun (G->self, xHand))
	{
		// pressed = FALSE; // (dualreload: a gun on its way to or from a holster doesn't fire; the press ends the dual reload)
		pressed = G->cVR_OffHand;
	}
	// if(pressed && VR_FlatThrow_WindsUpWeapon(self, xHand))
	if (pressed != 0.0f)
	{
		F (OFS_RETURN) = qc::VR_FlatThrow_WindsUpWeapon (G->self, xHand);
	}
	if (pressed && F (OFS_RETURN))
	{
		// pressed = FALSE;
		pressed = G->cVR_OffHand;
		// vr_flatthrow_refused++; // (printed with the throw: the tests)
		G->vr_flatthrow_refused = G->vr_flatthrow_refused + 1.0f;
	}
	// W_TriggerFrame(xHand, pressed);
	qc::W_TriggerFrame (xHand, pressed);
	// }
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void crandom ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::crandom ();
}
void VRGunHaptic ()
{
	float* const qg = qcvm->globals;
	qc::VRGunHaptic (game::self (), F (OFS_PARM0), F (OFS_PARM1), F (OFS_PARM2), F (OFS_PARM3));
	QCPP_DONEG ();
}
void BroadcastGunshotEffect ()
{
	float* const qg = qcvm->globals;
	qc::BroadcastGunshotEffect (QV (OFS_PARM0));
	QCPP_DONEG ();
}
void vrProjectileVelocity ()
{
	float* const qg = qcvm->globals;
	const glm::vec3 r = qc::vrProjectileVelocity (game::self (), F (OFS_PARM0), F (OFS_PARM1));
	QSETV (OFS_RETURN, r);
}
void updateAmmoCounter ()
{
	float* const qg = qcvm->globals;
	qc::updateAmmoCounter (game::self (), F (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void getCurrentAmmoCount ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::getCurrentAmmoCount (game::self (), F (OFS_PARM0));
}
void getCurrentAmmoOrClip ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::getCurrentAmmoOrClip (game::self (), F (OFS_PARM0));
}
void updateAmmoCounters ()
{
	float* const qg = qcvm->globals;
	qc::updateAmmoCounters (game::self ());
	QCPP_DONEG ();
}
void addAmmoAndUpdateCounter ()
{
	float* const qg = qcvm->globals;
	qc::addAmmoAndUpdateCounter (game::self (), F (OFS_PARM0), F (OFS_PARM1), F (OFS_PARM2));
	QCPP_DONEG ();
}
void delAmmoAndUpdateCounter ()
{
	float* const qg = qcvm->globals;
	qc::delAmmoAndUpdateCounter (game::self (), F (OFS_PARM0), F (OFS_PARM1), F (OFS_PARM2));
	QCPP_DONEG ();
}
void delAmmoOrClipAndUpdateCounter ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::delAmmoOrClipAndUpdateCounter (game::self (), F (OFS_PARM0), F (OFS_PARM1), F (OFS_PARM2));
}
void VR_WpnDmg ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_WpnDmg (Ent (I (OFS_PARM0)), F (OFS_PARM1), F (OFS_PARM2));
}
void VR_WpnDmgScale ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_WpnDmgScale (Ent (I (OFS_PARM0)), F (OFS_PARM1), F (OFS_PARM2));
}
void VRMeleeDmgQuadMult ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VRMeleeDmgQuadMult (game::self ());
}
void VR_AG_WeaponBlowDmg ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AG_WeaponBlowDmg (game::self ());
}
void VRMeleeDmg ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VRMeleeDmg (game::self (), F (OFS_PARM0), F (OFS_PARM1));
}
void VR_Corpse_BlowDamage ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Corpse_BlowDamage (game::self (), F (OFS_PARM0), F (OFS_PARM1), F (OFS_PARM2));
}
void VRMeleeRange ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VRMeleeRange (game::self (), F (OFS_PARM0));
}
void VRMeleeHaptic ()
{
	float* const qg = qcvm->globals;
	qc::VRMeleeHaptic (game::self (), F (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void VRMeleeHapticByHand ()
{
	float* const qg = qcvm->globals;
	qc::VRMeleeHapticByHand (game::self (), F (OFS_PARM0));
	QCPP_DONEG ();
}
void PositionalDamageFactor ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::PositionalDamageFactor (F (OFS_PARM0));
}
void VR_HeadSide ()
{
	float* const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_HeadSide (QV (OFS_PARM0));
	QSETV (OFS_RETURN, r);
}
void PositionalHead ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::PositionalHead (Ent (I (OFS_PARM0)));
}
void VR_HeadCentre ()
{
	float* const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_HeadCentre (Ent (I (OFS_PARM0)));
	QSETV (OFS_RETURN, r);
}
void VR_HeadHolds ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_HeadHolds (Ent (I (OFS_PARM0)), QV (OFS_PARM1));
}
void VR_HeadOnRay ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_HeadOnRay (Ent (I (OFS_PARM0)), QV (OFS_PARM1), QV (OFS_PARM2));
}
void VR_RegionPick ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_RegionPick (F (OFS_PARM0), F (OFS_PARM1), F (OFS_PARM2));
}
void PositionalPointRegion ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::PositionalPointRegion (Ent (I (OFS_PARM0)), QV (OFS_PARM1), F (OFS_PARM2));
}
void PositionalRegion ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::PositionalRegion (Ent (I (OFS_PARM0)), QV (OFS_PARM1), QV (OFS_PARM2));
}
void VR_Melee_Positional ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Melee_Positional (Ent (I (OFS_PARM0)), QV (OFS_PARM1), QV (OFS_PARM2));
}
void PositionalDamage ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::PositionalDamage (game::self (), Ent (I (OFS_PARM0)), QV (OFS_PARM1), QV (OFS_PARM2));
}
void PositionalHeadshotFeedback ()
{
	float* const qg = qcvm->globals;
	qc::PositionalHeadshotFeedback (game::self (), Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void HIP_LaserTouch ()
{
	float* const qg = qcvm->globals;
	qc::HIP_LaserTouch ();
	QCPP_DONEG ();
}
void HIP_LaserThink ()
{
	float* const qg = qcvm->globals;
	qc::HIP_LaserThink (game::self ());
	QCPP_DONEG ();
}
void VR_ShotBackPoint ()
{
	float* const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_ShotBackPoint (game::self (), F (OFS_PARM0), QV (OFS_PARM1), QV (OFS_PARM2));
	QSETV (OFS_RETURN, r);
}
void VR_HitModelFlags ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_HitModelFlags (Ent (I (OFS_PARM0)));
}
void VR_ShotPlace ()
{
	float* const qg = qcvm->globals;
	qc::VR_ShotPlace (game::self (), Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void VR_ShotLaunched ()
{
	float* const qg = qcvm->globals;
	qc::VR_ShotLaunched (game::self (), Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void VR_ShotImpacts ()
{
	float* const qg = qcvm->globals;
	qc::VR_ShotImpacts ();
	QCPP_DONEG ();
}
void VR_TouchTrace ()
{
	float* const qg = qcvm->globals;
	qc::VR_TouchTrace (game::self (), QV (OFS_PARM0), QV (OFS_PARM1));
	QCPP_DONEG ();
}
void VR_LaserBoltDamage ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_LaserBoltDamage (game::self (), F (OFS_PARM0));
}
void HIP_LaunchLaser ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::HIP_LaunchLaser (game::self (), QV (OFS_PARM0), QV (OFS_PARM1), QV (OFS_PARM2), F (OFS_PARM3)).ofs ();
}
void HIP_FireLaser ()
{
	float* const qg = qcvm->globals;
	qc::HIP_FireLaser (game::self (), F (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void HIP_HammerDamage ()
{
	float* const qg = qcvm->globals;
	qc::HIP_HammerDamage (QV (OFS_PARM0), QV (OFS_PARM1), Ent (I (OFS_PARM2)), F (OFS_PARM3));
	QCPP_DONEG ();
}
void LightningParticles ()
{
	float* const qg = qcvm->globals;
	qc::LightningParticles (QV (OFS_PARM0), QV (OFS_PARM1));
	QCPP_DONEG ();
}
void HIP_LightningThink ()
{
	float* const qg = qcvm->globals;
	qc::HIP_LightningThink ();
	QCPP_DONEG ();
}
void HIP_SpawnMjolnirLightning ()
{
	float* const qg = qcvm->globals;
	qc::HIP_SpawnMjolnirLightning (game::self (), Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), F (OFS_PARM2));
	QCPP_DONEG ();
}
void HIP_SpawnMjolnirBase ()
{
	float* const qg = qcvm->globals;
	qc::HIP_SpawnMjolnirBase (game::self (), F (OFS_PARM0));
	QCPP_DONEG ();
}
void HIP_FireMjolnirLightning ()
{
	float* const qg = qcvm->globals;
	qc::HIP_FireMjolnirLightning (F (OFS_PARM0), QV (OFS_PARM1));
	QCPP_DONEG ();
}
void VRMeleeHitAt ()
{
	float* const qg = qcvm->globals;
	qc::VRMeleeHitAt (QV (OFS_PARM0));
	QCPP_DONEG ();
}
void VRMeleeTraceHit ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VRMeleeTraceHit (QV (OFS_PARM0), F (OFS_PARM1));
}
void VRDoMeleeAttackTracelineFor ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VRDoMeleeAttackTracelineFor (game::self (), F (OFS_PARM0), F (OFS_PARM1), F (OFS_PARM2));
}
void HIP_FireMjolnir ()
{
	float* const qg = qcvm->globals;
	qc::HIP_FireMjolnir (F (OFS_PARM0));
	QCPP_DONEG ();
}
void W_Precache ()
{
	float* const qg = qcvm->globals;
	qc::W_Precache ();
	QCPP_DONEG ();
}
void W_FireAxe ()
{
	float* const qg = qcvm->globals;
	qc::W_FireAxe (F (OFS_PARM0));
	QCPP_DONEG ();
}
void W_GunMelee ()
{
	float* const qg = qcvm->globals;
	qc::W_GunMelee (F (OFS_PARM0));
	QCPP_DONEG ();
}
void W_SwordMelee ()
{
	float* const qg = qcvm->globals;
	qc::W_SwordMelee (F (OFS_PARM0));
	QCPP_DONEG ();
}
void W_ChainsawMelee ()
{
	float* const qg = qcvm->globals;
	qc::W_ChainsawMelee (F (OFS_PARM0));
	QCPP_DONEG ();
}
void VR_DropKnightSword ()
{
	float* const qg = qcvm->globals;
	qc::VR_DropKnightSword (game::self (), F (OFS_PARM0));
	QCPP_DONEG ();
}
void W_FistMelee ()
{
	float* const qg = qcvm->globals;
	qc::W_FistMelee (F (OFS_PARM0));
	QCPP_DONEG ();
}
void wall_velocity ()
{
	float* const qg = qcvm->globals;
	const glm::vec3 r = qc::wall_velocity (game::self ());
	QSETV (OFS_RETURN, r);
}
void SpawnMeatSpray ()
{
	float* const qg = qcvm->globals;
	qc::SpawnMeatSpray (game::self (), QV (OFS_PARM0), QV (OFS_PARM1));
	QCPP_DONEG ();
}
void SpawnBlood ()
{
	float* const qg = qcvm->globals;
	qc::SpawnBlood (QV (OFS_PARM0), QV (OFS_PARM1), F (OFS_PARM2));
	QCPP_DONEG ();
}
void SpawnBloodSplash ()
{
	float* const qg = qcvm->globals;
	qc::SpawnBloodSplash (QV (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void spawn_touchblood ()
{
	float* const qg = qcvm->globals;
	qc::spawn_touchblood (game::self (), F (OFS_PARM0));
	QCPP_DONEG ();
}
void SpawnChunk ()
{
	float* const qg = qcvm->globals;
	qc::SpawnChunk (QV (OFS_PARM0), QV (OFS_PARM1));
	QCPP_DONEG ();
}
void ClearMultiDamagePellets ()
{
	float* const qg = qcvm->globals;
	qc::ClearMultiDamagePellets ();
	QCPP_DONEG ();
}
void ClearMultiDamage ()
{
	float* const qg = qcvm->globals;
	qc::ClearMultiDamage ();
	QCPP_DONEG ();
}
void ApplyMultiDamage ()
{
	float* const qg = qcvm->globals;
	qc::ApplyMultiDamage ();
	QCPP_DONEG ();
}
void AddMultiDamage ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::AddMultiDamage (Ent (I (OFS_PARM0)), F (OFS_PARM1));
}
void VR_ShotPush_Momentum ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_ShotPush_Momentum (F (OFS_PARM0));
}
void VR_ShotPush ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_ShotPush (Ent (I (OFS_PARM0)), QV (OFS_PARM1), QV (OFS_PARM2), QV (OFS_PARM3), F (OFS_PARM4), F (OFS_PARM5))
	                     .ofs ();
}
void VR_ShotPush_Fly ()
{
	float* const qg = qcvm->globals;
	qc::VR_ShotPush_Fly (game::self ());
	QCPP_DONEG ();
}
void VR_ShotPush_Launch ()
{
	float* const qg = qcvm->globals;
	qc::VR_ShotPush_Launch (Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void VR_ShotPush_Laser ()
{
	float* const qg = qcvm->globals;
	qc::VR_ShotPush_Laser (Ent (I (OFS_PARM0)), QV (OFS_PARM1), QV (OFS_PARM2));
	QCPP_DONEG ();
}
void VR_ShotPush_Touch ()
{
	float* const qg = qcvm->globals;
	qc::VR_ShotPush_Touch (game::self ());
	QCPP_DONEG ();
}
void VR_Proj_Mark ()
{
	float* const qg = qcvm->globals;
	qc::VR_Proj_Mark (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_BodyShield_Take ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_BodyShield_Take (Ent (I (OFS_PARM0)), QV (OFS_PARM1), QV (OFS_PARM2));
}
void VR_Proj_Begin ()
{
	float* const qg = qcvm->globals;
	qc::VR_Proj_Begin (game::self (), F (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void VR_Proj_End ()
{
	float* const qg = qcvm->globals;
	qc::VR_Proj_End ();
	QCPP_DONEG ();
}
void TraceAttack ()
{
	float* const qg = qcvm->globals;
	qc::TraceAttack (F (OFS_PARM0), QV (OFS_PARM1));
	QCPP_DONEG ();
}
void VR_WaterShotSplash ()
{
	float* const qg = qcvm->globals;
	qc::VR_WaterShotSplash (QV (OFS_PARM0), QV (OFS_PARM1));
	QCPP_DONEG ();
}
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
void EnemyFireBullets ()
{
	float* const qg = qcvm->globals;
	qc::EnemyFireBullets (F (OFS_PARM0), QV (OFS_PARM1), QV (OFS_PARM2));
	QCPP_DONEG ();
}
void W_FireShotgun ()
{
	float* const qg = qcvm->globals;
	qc::W_FireShotgun (F (OFS_PARM0));
	QCPP_DONEG ();
}
void W_FireSuperShotgun ()
{
	float* const qg = qcvm->globals;
	qc::W_FireSuperShotgun (F (OFS_PARM0));
	QCPP_DONEG ();
}
void s_explode1 ()
{
	float* const qg = qcvm->globals;
	qc::s_explode1 ();
	QCPP_DONEG ();
}
void s_explode2 ()
{
	float* const qg = qcvm->globals;
	qc::s_explode2 ();
	QCPP_DONEG ();
}
void s_explode3 ()
{
	float* const qg = qcvm->globals;
	qc::s_explode3 ();
	QCPP_DONEG ();
}
void s_explode4 ()
{
	float* const qg = qcvm->globals;
	qc::s_explode4 ();
	QCPP_DONEG ();
}
void s_explode5 ()
{
	float* const qg = qcvm->globals;
	qc::s_explode5 ();
	QCPP_DONEG ();
}
void s_explode6 ()
{
	float* const qg = qcvm->globals;
	qc::s_explode6 ();
	QCPP_DONEG ();
}
void BecomeExplosion ()
{
	float* const qg = qcvm->globals;
	qc::BecomeExplosion (game::self ());
	QCPP_DONEG ();
}
void T_MissileTouch ()
{
	float* const qg = qcvm->globals;
	qc::T_MissileTouch ();
	QCPP_DONEG ();
}
void VR_LaunchRocket ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_LaunchRocket (Ent (I (OFS_PARM0)), QV (OFS_PARM1), QV (OFS_PARM2)).ofs ();
}
void VR_FireRocketMissile ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_FireRocketMissile (F (OFS_PARM0)).ofs ();
}
void W_FireRocket ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::W_FireRocket (F (OFS_PARM0)).ofs ();
}
void VR_LightningHit ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_LightningHit (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), F (OFS_PARM2), QV (OFS_PARM3));
}
void LightningDamage ()
{
	float* const qg = qcvm->globals;
	qc::LightningDamage (QV (OFS_PARM0), QV (OFS_PARM1), Ent (I (OFS_PARM2)), F (OFS_PARM3));
	QCPP_DONEG ();
}
void VR_LGWater_Zap ()
{
	float* const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_LGWater_Zap (QV (OFS_PARM0), QV (OFS_PARM1));
	QSETV (OFS_RETURN, r);
}
void VR_Lightning_Burn ()
{
	float* const qg = qcvm->globals;
	qc::VR_Lightning_Burn (game::self (), QV (OFS_PARM0), QV (OFS_PARM1));
	QCPP_DONEG ();
}
void VR_LGWater_ZapBelow ()
{
	float* const qg = qcvm->globals;
	qc::VR_LGWater_ZapBelow (QV (OFS_PARM0));
	QCPP_DONEG ();
}
void VR_LGWater_Spread ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_LGWater_Spread (QV (OFS_PARM0), F (OFS_PARM1), F (OFS_PARM2), Ent (I (OFS_PARM3)));
}
void VR_LGWater_DropAll ()
{
	float* const qg = qcvm->globals;
	qc::VR_LGWater_DropAll (game::self ());
	QCPP_DONEG ();
}
void VR_LGWater_ShockAt ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_LGWater_ShockAt (F (OFS_PARM0), QV (OFS_PARM1), F (OFS_PARM2), F (OFS_PARM3));
}
void VR_LGWater_Shock ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_LGWater_Shock (F (OFS_PARM0));
}
void VR_LGWater_Beam ()
{
	float* const qg = qcvm->globals;
	qc::VR_LGWater_Beam (QV (OFS_PARM0), QV (OFS_PARM1));
	QCPP_DONEG ();
}
void VR_LGWater_Splash ()
{
	float* const qg = qcvm->globals;
	qc::VR_LGWater_Splash (game::self (), QV (OFS_PARM0), QV (OFS_PARM1));
	QCPP_DONEG ();
}
void W_FireLightning ()
{
	float* const qg = qcvm->globals;
	qc::W_FireLightning (F (OFS_PARM0));
	QCPP_DONEG ();
}
void GrenadeExplode ()
{
	float* const qg = qcvm->globals;
	qc::GrenadeExplode ();
	QCPP_DONEG ();
}
void GrenadeTouch ()
{
	float* const qg = qcvm->globals;
	qc::GrenadeTouch ();
	QCPP_DONEG ();
}
void VR_FireGrenadeMissile ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_FireGrenadeMissile (F (OFS_PARM0)).ofs ();
}
void W_FireGrenade ()
{
	float* const qg = qcvm->globals;
	qc::W_FireGrenade (F (OFS_PARM0));
	QCPP_DONEG ();
}
void ProximityExplode ()
{
	float* const qg = qcvm->globals;
	qc::ProximityExplode ();
	QCPP_DONEG ();
}
void ProximityGrenadeExplode ()
{
	float* const qg = qcvm->globals;
	qc::ProximityGrenadeExplode (game::self ());
	QCPP_DONEG ();
}
void ProximityGrenadeTouch ()
{
	float* const qg = qcvm->globals;
	qc::ProximityGrenadeTouch ();
	QCPP_DONEG ();
}
void ProximityBomb ()
{
	float* const qg = qcvm->globals;
	qc::ProximityBomb ();
	QCPP_DONEG ();
}
void W_FireProximityGrenade ()
{
	float* const qg = qcvm->globals;
	qc::W_FireProximityGrenade (F (OFS_PARM0));
	QCPP_DONEG ();
}
void VR_NailSpeed ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_NailSpeed ();
}
void launch_spike ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::launch_spike (QV (OFS_PARM0), QV (OFS_PARM1)).ofs ();
}
void W_FireSuperSpikes ()
{
	float* const qg = qcvm->globals;
	qc::W_FireSuperSpikes (F (OFS_PARM0));
	QCPP_DONEG ();
}
void W_FireSpikes ()
{
	float* const qg = qcvm->globals;
	qc::W_FireSpikes (F (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void spike_bullethole ()
{
	float* const qg = qcvm->globals;
	qc::spike_bullethole (game::self ());
	QCPP_DONEG ();
}
void makevectors_mdl ()
{
	float* const qg = qcvm->globals;
	qc::makevectors_mdl (QV (OFS_PARM0));
	QCPP_DONEG ();
}
void makeforward_mdl ()
{
	float* const qg = qcvm->globals;
	qc::makeforward_mdl (QV (OFS_PARM0));
	QCPP_DONEG ();
}
void spike_touch ()
{
	float* const qg = qcvm->globals;
	qc::spike_touch ();
	QCPP_DONEG ();
}
void superspike_touch ()
{
	float* const qg = qcvm->globals;
	qc::superspike_touch ();
	QCPP_DONEG ();
}
void W_SetCurrentAmmoImpl ()
{
	float* const qg = qcvm->globals;
	qc::W_SetCurrentAmmoImpl (F (OFS_PARM0), F (OFS_PARM1), I (OFS_PARM2), I (OFS_PARM3), I (OFS_PARM4));
	QCPP_DONEG ();
}
void W_SetCurrentAmmoForImpl ()
{
	float* const qg = qcvm->globals;
	qc::W_SetCurrentAmmoForImpl (game::self (), F (OFS_PARM0), F (OFS_PARM1), F (OFS_PARM2), I (OFS_PARM3), I (OFS_PARM4), I (OFS_PARM5));
	QCPP_DONEG ();
}
void W_SetCurrentAmmoFor ()
{
	float* const qg = qcvm->globals;
	qc::W_SetCurrentAmmoFor (game::self (), F (OFS_PARM0));
	QCPP_DONEG ();
}
void W_SetCurrentAmmo ()
{
	float* const qg = qcvm->globals;
	qc::W_SetCurrentAmmo (game::self ());
	QCPP_DONEG ();
}
void W_CheckNoAmmo ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::W_CheckNoAmmo (game::self (), F (OFS_PARM0));
}
void W_Fire_Melee ()
{
	float* const qg = qcvm->globals;
	qc::W_Fire_Melee (game::self (), F (OFS_PARM0), I (OFS_PARM1));
	QCPP_DONEG ();
}
void W_Fire_Shotgun ()
{
	float* const qg = qcvm->globals;
	qc::W_Fire_Shotgun (F (OFS_PARM0), I (OFS_PARM1));
	QCPP_DONEG ();
}
void W_Fire_SuperShotgun ()
{
	float* const qg = qcvm->globals;
	qc::W_Fire_SuperShotgun (F (OFS_PARM0), I (OFS_PARM1));
	QCPP_DONEG ();
}
void W_Fire_Nailgun ()
{
	float* const qg = qcvm->globals;
	qc::W_Fire_Nailgun (F (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void W_Fire_GrenadeLauncher ()
{
	float* const qg = qcvm->globals;
	qc::W_Fire_GrenadeLauncher (F (OFS_PARM0), F (OFS_PARM1), I (OFS_PARM2));
	QCPP_DONEG ();
}
void W_Fire_RocketLauncher ()
{
	float* const qg = qcvm->globals;
	qc::W_Fire_RocketLauncher (F (OFS_PARM0), F (OFS_PARM1), I (OFS_PARM2));
	QCPP_DONEG ();
}
void W_Fire_Lightning ()
{
	float* const qg = qcvm->globals;
	qc::W_Fire_Lightning (F (OFS_PARM0), F (OFS_PARM1), I (OFS_PARM2));
	QCPP_DONEG ();
}
void W_Fire_Mjolnir ()
{
	float* const qg = qcvm->globals;
	qc::W_Fire_Mjolnir (game::self (), F (OFS_PARM0), I (OFS_PARM1));
	QCPP_DONEG ();
}
void W_Fire_ProximityGun ()
{
	float* const qg = qcvm->globals;
	qc::W_Fire_ProximityGun (F (OFS_PARM0), I (OFS_PARM1));
	QCPP_DONEG ();
}
void W_Fire_Grapple ()
{
	float* const qg = qcvm->globals;
	qc::W_Fire_Grapple (game::self (), F (OFS_PARM0), I (OFS_PARM1));
	QCPP_DONEG ();
}
void W_AttackImpl_Fire ()
{
	float* const qg = qcvm->globals;
	qc::W_AttackImpl_Fire (F (OFS_PARM0), F (OFS_PARM1), F (OFS_PARM2), I (OFS_PARM3));
	QCPP_DONEG ();
}
void W_AttackImpl ()
{
	float* const qg = qcvm->globals;
	qc::W_AttackImpl (F (OFS_PARM0), F (OFS_PARM1), F (OFS_PARM2), F (OFS_PARM3), I (OFS_PARM4), I (OFS_PARM5));
	QCPP_DONEG ();
}
void W_Attack ()
{
	float* const qg = qcvm->globals;
	qc::W_Attack ();
	QCPP_DONEG ();
}
void W_OffHandAttack ()
{
	float* const qg = qcvm->globals;
	qc::W_OffHandAttack ();
	QCPP_DONEG ();
}
void W_ChangeWeapon ()
{
	float* const qg = qcvm->globals;
	qc::W_ChangeWeapon (game::self ());
	QCPP_DONEG ();
}
void CheatCommand ()
{
	float* const qg = qcvm->globals;
	qc::CheatCommand (game::self ());
	QCPP_DONEG ();
}
void GetCycledWeapon ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::GetCycledWeapon (I (OFS_PARM0), F (OFS_PARM1), F (OFS_PARM2), F (OFS_PARM3), I (OFS_PARM4));
}
void getWeaponCycleMode ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::getWeaponCycleMode (game::self ());
}
void CycleWeaponCommandImpl ()
{
	float* const qg = qcvm->globals;
	qc::CycleWeaponCommandImpl (game::self (), F (OFS_PARM0), F (OFS_PARM1), I (OFS_PARM2), F (OFS_PARM3), I (OFS_PARM4), F (OFS_PARM5));
	QCPP_DONEG ();
}
void CycleWeaponCommand ()
{
	float* const qg = qcvm->globals;
	qc::CycleWeaponCommand (game::self (), F (OFS_PARM0), F (OFS_PARM1), I (OFS_PARM2), F (OFS_PARM3), I (OFS_PARM4));
	QCPP_DONEG ();
}
void CycleWeaponReverseCommand ()
{
	float* const qg = qcvm->globals;
	qc::CycleWeaponReverseCommand (game::self (), F (OFS_PARM0), F (OFS_PARM1), I (OFS_PARM2), F (OFS_PARM3), I (OFS_PARM4));
	QCPP_DONEG ();
}
void ServerflagsCommand ()
{
	float* const qg = qcvm->globals;
	qc::ServerflagsCommand ();
	QCPP_DONEG ();
}
void QuadCheat ()
{
	float* const qg = qcvm->globals;
	qc::QuadCheat (game::self ());
	QCPP_DONEG ();
}
void InvisibilityCheat ()
{
	float* const qg = qcvm->globals;
	qc::InvisibilityCheat (game::self ());
	QCPP_DONEG ();
}
void WetsuitCheat ()
{
	float* const qg = qcvm->globals;
	qc::WetsuitCheat (game::self ());
	QCPP_DONEG ();
}
void EmpathyShieldsCheat ()
{
	float* const qg = qcvm->globals;
	qc::EmpathyShieldsCheat (game::self ());
	QCPP_DONEG ();
}
void DumpEntities ()
{
	float* const qg = qcvm->globals;
	qc::DumpEntities ();
	QCPP_DONEG ();
}
void DumpLiveEntities ()
{
	float* const qg = qcvm->globals;
	qc::DumpLiveEntities ();
	QCPP_DONEG ();
}
void Genocide ()
{
	float* const qg = qcvm->globals;
	qc::Genocide ();
	QCPP_DONEG ();
}
void ToggleDump ()
{
	float* const qg = qcvm->globals;
	qc::ToggleDump ();
	QCPP_DONEG ();
}
void DumpCoordinates ()
{
	float* const qg = qcvm->globals;
	qc::DumpCoordinates ();
	QCPP_DONEG ();
}
void CheatSpawnAllWeaponDrops ()
{
	float* const qg = qcvm->globals;
	qc::CheatSpawnAllWeaponDrops ();
	QCPP_DONEG ();
}
void CheatSpawnWeaponDrop ()
{
	float* const qg = qcvm->globals;
	qc::CheatSpawnWeaponDrop (F (OFS_PARM0));
	QCPP_DONEG ();
}
void VR_HasOtherAmmo ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_HasOtherAmmo (game::self (), F (OFS_PARM0));
}
void ToggleSecondaryAmmo ()
{
	float* const qg = qcvm->globals;
	qc::ToggleSecondaryAmmo (F (OFS_PARM0));
	QCPP_DONEG ();
}
void VR_Impulse_HandReady ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Impulse_HandReady (game::self (), F (OFS_PARM0));
}
void VR_Impulse_CycleHand ()
{
	float* const qg = qcvm->globals;
	qc::VR_Impulse_CycleHand (game::self (), F (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void VR_Impulse_WeaponButton ()
{
	float* const qg = qcvm->globals;
	qc::VR_Impulse_WeaponButton (F (OFS_PARM0));
	QCPP_DONEG ();
}
void VR_FlatToolgun_Toggle ()
{
	float* const qg = qcvm->globals;
	qc::VR_FlatToolgun_Toggle (game::self ());
	QCPP_DONEG ();
}
void ImpulseCommands ()
{
	float* const qg = qcvm->globals;
	qc::ImpulseCommands ();
	QCPP_DONEG ();
}
void PlayerLightningGunEffect ()
{
	float* const qg = qcvm->globals;
	qc::PlayerLightningGunEffect (game::self (), QV (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void FrameDrawLightningTrail ()
{
	float* const qg = qcvm->globals;
	qc::FrameDrawLightningTrail (game::self (), F (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void W_TriggerFrame ()
{
	float* const qg = qcvm->globals;
	qc::W_TriggerFrame (F (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void W_WeaponFrameImpl ()
{
	float* const qg = qcvm->globals;
	qc::W_WeaponFrameImpl (F (OFS_PARM0));
	QCPP_DONEG ();
}
void W_HandFireFrame ()
{
	float* const qg = qcvm->globals;
	qc::W_HandFireFrame (F (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
} // namespace qct
