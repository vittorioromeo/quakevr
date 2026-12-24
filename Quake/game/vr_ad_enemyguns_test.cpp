// vr_ad_enemyguns_test.cpp -- the game code of QuakeC's vr_ad_enemyguns_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "decls/vr_ad.h"
#include "decls/ad_ai.h"
#include "decls/ad_mon_dcrossbow.h"
#include "decls/ad_mon_pyro.h"
#include "decls/combat.h"
#include "decls/orig_mon_soldier.h"
#include "decls/vr.h"
#include "decls/vr_carry.h"
#include "decls/vr_melee.h"
#include "decls/vr_util.h"
#include "decls/vr_wpnholster.h"
#include "decls/weapons.h"
#include "gview/vr_ad_enemyguns_test.h"
#include "game_fields.h"
#include "game_ent.h"

#ifdef QVR_TESTS

namespace
{
namespace g
{
constexpr int parm0 = 4;
constexpr int parm1 = 7;
constexpr int parm2 = 10;
constexpr int world = 30;
constexpr int parm3 = 13;
constexpr int self = 28;
constexpr int cVR_MainHand = 617;
constexpr int classname = 188;
constexpr int time = 31;
constexpr int parm4 = 16;
constexpr int return_ = 1;
constexpr int parm5 = 19;
constexpr int cvarh_vr_ad_mounted = 1466;
constexpr int vr_adfred_step = 36159;
constexpr int vr_adfred_ok = 36160;
constexpr int vr_adfred_gib = 36161;
constexpr int VR_ADFred_Think = 36164;
constexpr int cVR_OffHand = 616;
constexpr int vr_adxb_step = 36151;
constexpr int vr_adxb_ok = 36152;
constexpr int cvarh_vr_weapon_grip_mode = 3725;
constexpr int vr_adxb_grip = 36153;
constexpr int VR_ADXbow_Think = 36158;
constexpr int cvarh_vr_ad_upgrades = 1479;
constexpr int cvarh_vr_ad_everywhere = 1463;
constexpr int cvarh_vr_ad_rules = 1476;
constexpr int vr_test_fail = 4010;
constexpr int cvarh_vr_test_spawn_dist = 3668;
constexpr int v_forward = 59;
constexpr int FL_MONSTER_ = 622;
constexpr int cvarh_vr_test_spawn = 3666;
constexpr int parm6 = 22;
constexpr int parm7 = 25;
constexpr int flags = 236;
constexpr int ad_CT_MONPYRO = 25194;
constexpr int ad_CT_MONFUMIGATOR = 25195;
constexpr int ad_CT_MONARMYPLASMA = 25144;
constexpr int ad_CT_MONELIMATOR = 25146;
constexpr int ad_CT_MONCENTURION = 25196;
constexpr int FL_ONGROUND_ = 626;
constexpr int ad_SPEED_PLASMA = 19751;
constexpr int ad_newmis = 23894;
constexpr int vr_adgun_t90_phase = 36118;
constexpr int vr_adgun_test_step = 36115;
constexpr int vr_adgun_test_grip = 36117;
constexpr int VR_ADGun_ShotsTestThink = 36150;
constexpr int vr_adgun_test_index = 36114;
constexpr int VR_ADGun_TestThink = 36140;
constexpr int ad_CT_MONARMYROCKET = 25142;
constexpr int ad_CT_MONARMYGRENADE = 25143;
constexpr int ad_CT_MONDEFENDER = 25145;
constexpr int cvarh_vr_adgun_drops = 1491;
constexpr int mapname = 34;
constexpr int vr_adgun_t73_fly = 36147;
constexpr int vr_adgun_t73_mon = 36141;
constexpr int vr_adgun_t73_phase = 36142;
constexpr int VR_ADGun_FxTestThink = 36149;
constexpr int activator = 682;
} // namespace g
namespace fld
{
constexpr int health = 48;
constexpr int classname = 28;
constexpr int solid = 9;
constexpr int takedamage = 59;
constexpr int flags = 76;
constexpr int attack_finished = 475;
constexpr int nextthink = 46;
constexpr int velocity = 16;
constexpr int owner = 95;
constexpr int angles = 19;
constexpr int think = 44;
constexpr int vr_adgun_wid = 3951;
constexpr int weapon = 50;
constexpr int holsterweapon0 = 141;
constexpr int holsterweaponflags0 = 153;
constexpr int holsterweaponinst0 = 131;
constexpr int holsterweaponmodel0 = 147;
constexpr int holsterweapon2 = 143;
constexpr int holsterweaponflags2 = 155;
constexpr int holsterweaponinst2 = 133;
constexpr int holsterweaponmodel2 = 149;
constexpr int wi_clip = 138;
constexpr int angles_y = 20;
constexpr int netname = 74;
constexpr int model = 29;
constexpr int weapon2 = 125;
constexpr int weaponflags = 124;
constexpr int weaponflags2 = 128;
constexpr int vr_drop_born = 687;
constexpr int wi_adup = 716;
constexpr int weaponinst = 129;
constexpr int weaponmodel = 51;
constexpr int holsterweapon3 = 144;
constexpr int holsterweaponflags3 = 156;
constexpr int holsterweaponinst3 = 134;
constexpr int holsterweaponmodel3 = 150;
constexpr int ammo_shells = 54;
constexpr int ammo_cells = 57;
constexpr int v_viewangle_y = 108;
constexpr int origin = 10;
constexpr int modelindex = 0;
constexpr int absmin = 1;
constexpr int absmax = 4;
constexpr int ad_classtype = 3226;
constexpr int velocity_z = 18;
constexpr int vr_adpoison = 3958;
constexpr int size = 39;
constexpr int use = 43;
constexpr int targetname = 91;
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_ADGun_TestTargetPain = 19665;
constexpr int VR_ADGun_TestTargetDie = 19666;
constexpr int VR_ADGun_TestPlace = 19667;
constexpr int VR_ADGun_TestThink = 19668;
constexpr int VR_ADGun_FxTestPlace = 19669;
constexpr int VR_ADGun_FxTestThink = 19670;
constexpr int VR_ADGun_ShotsTestThink = 19671;
constexpr int VR_ADXbow_Target = 19672;
constexpr int VR_ADXbow_Report = 19673;
constexpr int VR_ADXbow_Hold = 19674;
constexpr int VR_ADXbow_Think = 19675;
constexpr int VR_ADFred_Report = 19676;
constexpr int VR_ADFred_Think = 19677;
constexpr int AD_FuelTank_Nearest = 19678;
constexpr int AD_FuelTankTest = 19679;
constexpr int AD_TankField_Nearest = 19680;
constexpr int AD_TankField_PrintMon = 19681;
constexpr int AD_TankFieldTest = 19682;
constexpr int AD_HoseCut_Print = 19683;
constexpr int AD_HoseCutTest = 19684;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm a_living_crossbow_knight_near_you {70686}; // "a living crossbow knight near you"
constexpr game::StrImm a_living_freddie_near_you {70698}; // "a living Freddie near you"
constexpr game::StrImm a_shot_control {70673}; // "a shot (control)"
constexpr game::StrImm a_super_nailgun_dropped_g {70700}; // "a super nailgun dropped (%g)"
constexpr game::StrImm ad_s_bolt_our_hit {70681}; // "AD's bolt, our hit"
constexpr game::StrImm adfred_freddie_s_super_nailgun_test {70709}; // "adfred: Freddie's super nailgun test %s\n"
constexpr game::StrImm adfred_s_s_nl {70697}; // "adfred: %s: %s\n"
constexpr game::StrImm adgun_fly_s_on_s_dealt {70671}; // "adgun fly: %s on %s: dealt %g, burning %g, poisoned %g: %s\n"
constexpr game::StrImm adgun_fx_s_on_s_dealt {70672}; // "adgun fx: %s on %s: dealt %g, gore %g, wounds %g, blood %g, "
constexpr game::StrImm adgun_fx_the_monster_is_gone {70670}; // "adgun fx: the monster is gone: FAIL\n"
constexpr game::StrImm adgun_shots_g_0_3_s {70682}; // "adgun shots: %g: 0.3 s on: %s, %.0f from the muzzle, touc..."
constexpr game::StrImm adgun_shots_g_its_projectile_s {70679}; // "adgun shots: %g: its projectile %s: %s\n"
constexpr game::StrImm adgun_shots_g_nothing_fired_fail {70675}; // "adgun shots: %g: nothing fired: FAIL\n"
constexpr game::StrImm adgun_shots_g_s_box_v {70676}; // "adgun shots: %g: %s, box %v, move %g, solid %g, "
constexpr game::StrImm adgun_shots_the_grenade_soldier_s {70678}; // "adgun shots: the grenade soldier's grenade is the grenade..."
constexpr game::StrImm adgun_test_s_s_rounds_g {70669}; // "adgun test: %s (%s): rounds %g -> %g, dealt %g (hits %g):..."
constexpr game::StrImm adxb_crossbow_test_s_nl {70696}; // "adxb: crossbow test %s\n"
constexpr game::StrImm adxb_hold_hand_g_weapon_g {70685}; // "adxb: hold (hand %g, weapon %g): muzzle %.1f ahead of the..."
constexpr game::StrImm adxb_s_s_nl {70684}; // "adxb: %s: %s\n"
constexpr game::StrImm angles_v_health_g_a_shot {70743}; // "angles %v, health %g; a shot from your eyes meets %s\n"
constexpr game::StrImm before_not_counted {70683}; // "(before, not counted)"
constexpr game::StrImm bounds_check_failed_0_g_g {76598}; // "bounds check failed (0 <= %g < %g is false)\n"
constexpr game::StrImm burning_g_poisoned_g_s_nl {70674}; // "burning %g, poisoned %g: %s\n"
constexpr game::StrImm burst_g_reached_g_fields_made {70764}; // "burst %g, reached %g, fields made %g\n"
constexpr game::StrImm bursts_g_worn_tanks_made_g {70734}; // "bursts %g, worn tanks made %g, 3D flames made %g (%g now), "
constexpr game::StrImm cut {54499}; // "cut"
constexpr game::StrImm damage {61478}; // "damage"
constexpr game::StrImm drawn_into_the_off_hand_weapon {70694}; // "drawn into the off hand (weapon %g, %g bolts)"
constexpr game::StrImm fail {53507}; // "FAIL"
constexpr game::StrImm fields_effects_sent_fire_g_smoke {70736}; // "fields' effects sent: fire %g, smoke %g, cloud %g\n"
constexpr game::StrImm fire {55238}; // "fire"
constexpr game::StrImm flying {55791}; // "flying"
constexpr game::StrImm fuel {53583}; // "fuel"
constexpr game::StrImm fuel_kept_2f_health_g_cut {70752}; // "fuel kept %.2f, health %g, cut %g, free think %g\n"
constexpr game::StrImm fueltank_a_burst_flamethrower_in_the {70724}; // "fueltank: a burst flamethrower in the main hand (flags %g)\n"
constexpr game::StrImm fueltank_dropped_s_from_the_s {70714}; // "fueltank: dropped %s from the %s hand\n"
constexpr game::StrImm fueltank_g_tanks_g_fuelled_guns {70711}; // "fueltank: %g tanks, %g fuelled guns lying about, %g paire..."
constexpr game::StrImm fueltank_gun_s_at_v_tank {70710}; // "fueltank: gun %s at %v, tank %s at %v, %.2f m apart\n"
constexpr game::StrImm fueltank_hands_g_flags_g_clip {70728}; // "fueltank: hands %g (flags %g, clip %g) %g (flags %g, clip..."
constexpr game::StrImm fueltank_hands_g_g_holsters_g {70712}; // "fueltank: hands %g %g, holsters %g %g\n"
constexpr game::StrImm fueltank_made_s_its_tank_s {70721}; // "fueltank: made %s, its tank %s\n"
constexpr game::StrImm fueltank_no_fuelled_gun_lying_about {70715}; // "fueltank: no fuelled gun lying about\n"
constexpr game::StrImm fueltank_no_fuelled_gun_lying_about_2 {70725}; // "fueltank: no fuelled gun lying about; hands %g (flags %g,..."
constexpr game::StrImm fueltank_no_tank_to_shoot_nl {70722}; // "fueltank: no tank to shoot\n"
constexpr game::StrImm fueltank_s_at_v_burst_g {70726}; // "fueltank: %s at %v: burst %g, depleted %g, fuel %g, "
constexpr game::StrImm fueltank_s_at_v_its_tank {70716}; // "fueltank: %s at %v (its tank %s) %s\n"
constexpr game::StrImm fueltank_s_in_the_s_hand {70713}; // "fueltank: %s in the %s hand\n"
constexpr game::StrImm fueltank_s_kicked_from_v_nl {70720}; // "fueltank: %s kicked from %v\n"
constexpr game::StrImm fueltank_shot_s_s_tank_health {70723}; // "fueltank: shot %s's tank: health %g, burst %g, reached %g..."
constexpr game::StrImm fueltank_tank_s_carried_by_s {70719}; // "fueltank: tank %s, carried by %s\n"
constexpr game::StrImm fueltank_the_sprayer_in_holster_0 {70718}; // "fueltank: the sprayer in holster 0, the flamethrower in h..."
constexpr game::StrImm fuse_2f_speed_0f_ours_g {70677}; // "fuse %.2f, speed %.0f, ours %g\n"
constexpr game::StrImm gibbed_whole_health_g_gibbed_g {70699}; // "gibbed whole (health %g, gibbed %g)"
constexpr game::StrImm gone {57367}; // "gone"
constexpr game::StrImm grenade {53559}; // "grenade"
constexpr game::StrImm held {54759}; // "held"
constexpr game::StrImm his_body_gibbed_after_the_cut {70708}; // "his body gibbed after the cut: no second super nailgun (%g)"
constexpr game::StrImm his_gun_arm_bone_g_cut {70704}; // "his gun arm (bone %g) cut off: %s"
constexpr game::StrImm holstered_at_the_left_hip_holster {70693}; // "holstered at the left hip (holster %g, model %s, %g bolts..."
constexpr game::StrImm hosecut_cuts_g_refused_g_gun {70749}; // "hosecut: cuts %g, refused %g; gun %s: burst %g, depleted ..."
constexpr game::StrImm hosecut_field_s_at_v_1f {70765}; // "hosecut: field %s at %v: %.1f s, reach %.0f, strength %.2f\n"
constexpr game::StrImm hosecut_hands_emptied_g_g_nl {70754}; // "hosecut: hands emptied (%g %g)\n"
constexpr game::StrImm hosecut_made_s_its_tank_s {70753}; // "hosecut: made %s, its tank %s\n"
constexpr game::StrImm hosecut_no_cut_tank_nl {70761}; // "hosecut: no cut tank\n"
constexpr game::StrImm hosecut_no_gun_lying_with_its {70755}; // "hosecut: no gun lying with its tank\n"
constexpr game::StrImm hosecut_no_hose_found_across_v {70756}; // "hosecut: no hose found across %v (%g)\n"
constexpr game::StrImm hosecut_s_still_has_its_tank {70760}; // "hosecut: %s still has its tank: %s\n"
constexpr game::StrImm hosecut_swept_thing_g_weapon_g {70757}; // "hosecut: swept thing %g (weapon %g, %.0f long, %g lines) ..."
constexpr game::StrImm hosecut_tank_carried_by_the_main {70762}; // "hosecut: tank carried by the main hand %g, thrown from %v\n"
constexpr game::StrImm hosecut_the_tank_at_v_0f {70763}; // "hosecut: the tank at %v, %.0f units from where it was thr..."
constexpr game::StrImm it_lies_s_g_in_it {70706}; // "it lies (%s, %g in it, %.0f from his body)"
constexpr game::StrImm its_bolt_at_0f_u_s {70689}; // "its bolt at %.0f u/s (setting %g; the knights' %g on this..."
constexpr game::StrImm its_bolt_leaves_from_the_drawn {70691}; // "its bolt leaves from the drawn bolt's place (%.2f off; la..."
constexpr game::StrImm its_crossbow_lying_s_g_bolts {70687}; // "its crossbow lying (%s, %g bolts)"
constexpr game::StrImm its_tank_s_cut_g {70750}; // "its tank %s, cut %g; "
constexpr game::StrImm killed_health_g {60468}; // "killed (health %g)"
constexpr game::StrImm main {53500}; // "main"
constexpr game::StrImm main_hand_fired_bolts_g_g {70692}; // "main hand fired: bolts %g -> %g, the target took %g"
constexpr game::StrImm missile {55215}; // "missile"
constexpr game::StrImm monster_army {53651}; // "monster_army"
constexpr game::StrImm monsters_firing_now_g_streams_ended {70748}; // "monsters firing now %g, streams ended %g (on death or a d..."
constexpr game::StrImm monsters_streams_ended_g_on_death {70735}; // "monsters' streams ended %g (on death or a drop %g); "
constexpr game::StrImm n0 {45497}; // "0"
constexpr game::StrImm n1 {45459}; // "1"
constexpr game::StrImm no {58129}; // "no"
constexpr game::StrImm no_piece {70705}; // "no piece"
constexpr game::StrImm none {53498}; // "none"
constexpr game::StrImm not_cut {70759}; // "not cut"
constexpr game::StrImm nothing {54842}; // "nothing"
constexpr game::StrImm off {53501}; // "off"
constexpr game::StrImm off_hand_fired_bolts_g_g {70695}; // "off hand fired: bolts %g -> %g, the target took %g"
constexpr game::StrImm on {58909}; // "on"
constexpr game::StrImm our_rocket {70680}; // "our rocket"
constexpr game::StrImm pass {53506}; // "PASS"
constexpr game::StrImm poison {70641}; // "poison"
constexpr game::StrImm poisoned_g_1f_s_1f_s {70730}; // "poisoned %g (%.1f/s, %.1f s more)\n"
constexpr game::StrImm progs_grenade_mdl {54214}; // "progs/grenade.mdl"
constexpr game::StrImm progs_missile_mdl {56739}; // "progs/missile.mdl"
constexpr game::StrImm progs_player_mdl {55482}; // "progs/player.mdl"
constexpr game::StrImm progs_soldier_mdl {10584}; // "progs/soldier.mdl"
constexpr game::StrImm rate {70660}; // "rate"
constexpr game::StrImm removed {70717}; // "removed"
constexpr game::StrImm rocket {53558}; // "rocket"
constexpr game::StrImm s_nl {70758}; // "%s\n"
constexpr game::StrImm speed {70626}; // "speed"
constexpr game::StrImm splash {70627}; // "splash"
constexpr game::StrImm strength_2f_loop_step_g_whoosh {70732}; // "strength %.2f, loop step %g, whoosh %s\n"
constexpr game::StrImm taken {57365}; // "taken"
constexpr game::StrImm taken_into_the_main_hand_weapon {70688}; // "taken into the main hand (weapon %g, model %s)"
constexpr game::StrImm taken_into_the_main_hand_weapon_2 {70707}; // "taken into the main hand (weapon %g)"
constexpr game::StrImm tank_s_at_v_linked_g {70751}; // "tank %s at %v: linked %g, owner %s, force grab %g, "
constexpr game::StrImm tank_s_force_grab_skips_g {70727}; // "tank %s, force grab skips %g, bursts %g\n"
constexpr game::StrImm tankfield_hits_on_s_metal_g {70739}; // "tankfield: hits on %s: metal %g, blood particles sent %g\n"
constexpr game::StrImm tankfield_its_wearer_after_s_wearers {70746}; // "tankfield: its wearer after %s, wearers alerted by their ..."
constexpr game::StrImm tankfield_killed_s_health_g_firing {70747}; // "tankfield: killed %s (health %g), firing %g: its stream e..."
constexpr game::StrImm tankfield_no_field_nl {70737}; // "tankfield: no field\n"
constexpr game::StrImm tankfield_no_tank_to_hit_nl {70738}; // "tankfield: no tank to hit\n"
constexpr game::StrImm tankfield_no_worn_tank_nl {70741}; // "tankfield: no worn tank\n"
constexpr game::StrImm tankfield_s_armed_with_s_at {70740}; // "tankfield: %s armed with %s at %v\n"
constexpr game::StrImm tankfield_s_at_v_1f_s {70731}; // "tankfield: %s at %v: %.1f s left of %.1f, reach %.0f, "
constexpr game::StrImm tankfield_s_at_v_health_g {70729}; // "tankfield: %s at %v: health %g, burning %g (%.1f s more), "
constexpr game::StrImm tankfield_shot_s_s_worn_tank {70745}; // "tankfield: shot %s's worn tank: health %g, burst %g, reac..."
constexpr game::StrImm tankfield_time_2f_g_fields_g {70733}; // "tankfield: time %.2f: %g fields (%g made), %g reached, lo..."
constexpr game::StrImm tankfield_worn_tank_s_on_s {70742}; // "tankfield: worn tank %s on %s: %.1f forward, %.1f right, ..."
constexpr game::StrImm the_tank {70744}; // "the tank"
constexpr game::StrImm there {61806}; // "there"
constexpr game::StrImm thrown_weapon {53762}; // "thrown_weapon"
constexpr game::StrImm vr_adflame {70654}; // "vr_adflame"
constexpr game::StrImm vr_adgun_target {70668}; // "vr_adgun_target"
constexpr game::StrImm vr_fueltank {55116}; // "vr_fueltank"
constexpr game::StrImm vr_tankfield {70642}; // "vr_tankfield"
constexpr game::StrImm vr_tankflame {70639}; // "vr_tankflame"
constexpr game::StrImm vr_weapon_grip_mode {53387}; // "vr_weapon_grip_mode"
constexpr game::StrImm world {58106}; // "world"
constexpr game::StrImm yes {58128}; // "yes"
} // namespace qstr
using game::Ent;
using game::FnFrame;
using game::SelfScope;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// vr_ad_enemyguns_test.qc:1245
void ArrayGet_wids_24999 (float __indexg)
{
	QCPP_ENTERF (24999);
	constexpr int l_wids = 77508;
	// float wids[3];
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 1.0f)
		{
			QCPP_RETURNG (l_wids);
			return;
		}
		if (__indexg < 2.0f)
		{
			QCPP_RETURNG (l_wids + 1);
			return;
		}
		if (__indexg < 3.0f)
		{
			QCPP_RETURNG (l_wids + 2);
			return;
		}
	}
	bi::error (bi::sprintf (qstr::bounds_check_failed_0_g_g, __indexg, 3.0f));
	QCPP_RETURNG (l_wids + 2);
	return;
}


// vr_ad_enemyguns_test.qc:5
void VR_ADGun_TestTargetPain (Ent, float)
{
	const FnFrame frame (fnum::VR_ADGun_TestTargetPain);
	// void(entity attacker, float damage) VR_ADGun_TestTargetPain = {};
}

// vr_ad_enemyguns_test.qc:7
void VR_ADGun_TestTargetDie (Ent self)
{
	const FnFrame frame (fnum::VR_ADGun_TestTargetDie);
	// void() VR_ADGun_TestTargetDie = { self.health = 100000; };
	self.set (&qfields::health, 100000.0f);
}

// vr_ad_enemyguns_test.qc:11
void VR_ADGun_TestPlace (Ent p, float xDist)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ADGun_TestPlace);
	int t;
	glm::vec3 at, v3, v4;
	// entity t = vr_adgun_test_target;
	t = G->vr_adgun_test_target.ofs ();
	// if(t == world)
	if (t == G->world.ofs ())
	{
		// t = spawn();
		t = bi::spawn ().ofs ();
		// t.classname = "vr_adgun_target";
		Ent (t).set (&qfields::classname, qstr::vr_adgun_target);
		// t.solid = SOLID_SLIDEBOX;
		Ent (t).set (&qfields::solid, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// t.movetype = MOVETYPE_NONE;
		Ent (t).set (&qfields::movetype, 0.0f);
		// t.takedamage = DAMAGE_AIM;
		Ent (t).set (&qfields::takedamage, G->VR_ATT_DAGGER_);
		// t.th_pain = VR_ADGun_TestTargetPain;
		Ent (t).set (&qfields::th_pain, G->VR_ADGun_TestTargetPain);
		// t.th_die = VR_ADGun_TestTargetDie;
		Ent (t).set (&qfields::th_die, G->VR_ADGun_TestTargetDie);
		// t.flags = 0; // (not a monster: the monsters' hooks would want its AI)
		Ent (t).set (&qfields::flags, 0.0f);
		// setmodel(t, "progs/player.mdl");
		bi::setmodel (Ent (t), qstr::progs_player_mdl);
		// setsize(t, '-16 -16 -24', '16 16 32');
		bi::setsize (Ent (t), glm::vec3 (-16.0f, -16.0f, -24.0f), glm::vec3 (16.0f, 16.0f, 32.0f));
		// vr_adgun_test_target = t;
		G->vr_adgun_test_target = Ent (t);
	}
	// t.health = 100000;
	Ent (t).set (&qfields::health, 100000.0f);
	// entity oldSelf = self;
	// self = p;
	{
		const SelfScope selfScope (p);
		// vector at = VRGetMuzzlePos(cVR_MainHand) + VRGetWeaponFireRotFwd(cVR_MainHand) * xDist;
		v3 = (E (G->self)->muzzlepos * 1.0f) + (E (G->self)->offmuzzlepos * 0.0f);
		v4 = qc::VRGetWeaponFireRotFwd (game::self (), G->TRUE_) * xDist;
		at = v3 + v4;
		// self = oldSelf;
	}
	// setorigin(t, at - '0 0 4');
	bi::setorigin (Ent (t), at - glm::vec3 (0.0f, 0.0f, 4.0f));
	// };
}

// vr_ad_enemyguns_test.qc:36
void VR_ADGun_TestThink ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ADGun_TestThink);
	float t0 = F (77508); // (read before written on a path: the VM's slot)
	float t3 = F (86729); // (read before written on a path: the VM's slot)
	float wid, ternary, clip, dealt, ok, t2;
	int p, oldSelf, model, ternary_77507;
	// entity p = self.owner;
	p = E (G->self)->owner.ofs ();
	// float wid = WID_ADROCKET + vr_adgun_test_index;
	wid = 20.0f + G->vr_adgun_test_index;
	// entity oldSelf = self;
	oldSelf = G->self.ofs ();
	// if(vr_adgun_test_step == 0)
	if (G->vr_adgun_test_step == 0.0f)
	{
		// self = p;
		G->self = Ent (p);
		// VR_ADGun_Ensure(wid);
		qc::VR_ADGun_Ensure (wid);
		// VR_WeaponUtil_EntAddWeapon(self, wid);
		qc::VR_WeaponUtil_EntAddWeapon (G->self, wid);
		// VRGiveEntWeapon(self, cVR_MainHand, wid, 0, WeaponIdToBaseClipSize(wid));
		F (OFS_RETURN) = qc::WeaponIdToBaseClipSize (wid);
		qc::VRGiveEntWeapon (G->self, G->TRUE_, wid, 0.0f, F (OFS_RETURN));
		// W_SetCurrentAmmoFor(cVR_MainHand);
		qc::W_SetCurrentAmmoFor (game::self (), G->TRUE_);
		// self = oldSelf;
		G->self = Ent (oldSelf);
		// vr_adgun_test_clip = VRGetEntWeaponClip(p, cVR_MainHand);
		G->vr_adgun_test_clip = qc::VRGetEntWeaponClip (Ent (p), G->TRUE_);
		// VR_ADGun_TestPlace(p, (wid == WID_ADPYRO || wid == WID_ADFUMIGATOR) ? 90 : 160);
		t0 = wid == 27.0f;
		if ((wid == 26.0f) || t0)
		{
			ternary = 90.0f;
		}
		else
		{
			ternary = 160.0f;
		}
		qc::VR_ADGun_TestPlace (Ent (p), ternary);
		// vr_adgun_hits = 0;
		G->vr_adgun_hits = 0.0f;
	}
	// if(vr_adgun_test_step <= 5 && (vr_adgun_test_step == 0 || wid == WID_ADPYRO || wid == WID_ADFUMIGATOR))
	t2 = G->vr_adgun_test_step <= 5.0f;
	if (QI (t2))
	{
		t0 = (G->vr_adgun_test_step == 0.0f) || (wid == 26.0f);
		t0 = t0 || (wid == 27.0f);
	}
	if (t2 && t0)
	{
		// self = p;
		G->self = Ent (p);
		// VR_EnemyGun_Attack(cVR_MainHand, wid, 0, &self.attack_finished);
		t2 = QF (QCPP_ADDRESS (G->self, fld::attack_finished, 630943));
		qc::VR_EnemyGun_Attack (G->TRUE_, wid, 0.0f, QI (t2));
		// self = oldSelf;
		G->self = Ent (oldSelf);
	}
	// vr_adgun_test_step = vr_adgun_test_step + 1;
	G->vr_adgun_test_step = G->vr_adgun_test_step + 1.0f;
	// if(vr_adgun_test_step < 6)
	if (G->vr_adgun_test_step < 6.0f)
	{
		// self.nextthink = time + 0.1;
		game::self ().set (&qfields::nextthink, G->time + 0.100000001f);
		// return;
		return;
	}
	// if(vr_adgun_test_step < 20)
	if (G->vr_adgun_test_step < 20.0f)
	{
		// self.nextthink = time + 0.1; // (time for it to strike: 1.4 s)
		game::self ().set (&qfields::nextthink, G->time + 0.100000001f);
		// return;
		return;
	}
	// float clip = VRGetEntWeaponClip(p, cVR_MainHand);
	clip = qc::VRGetEntWeaponClip (Ent (p), G->TRUE_);
	// float dealt = 100000 - vr_adgun_test_target.health;
	dealt = 100000.0f - E (G->vr_adgun_test_target)->health;
	// float ok = (clip < vr_adgun_test_clip && dealt > 0 && VRGetEntWeapon(p, cVR_MainHand) == wid);
	t2 = (clip < G->vr_adgun_test_clip) && (dealt > 0.0f);
	if (QI (t2))
	{
		t0 = E (p)->weapon;
		t3 = (t0 + (E (p)->weapon2 * 0.0f)) == wid;
	}
	ok = t2 && t3;
	// string model = WeaponIdToModel(wid, 0);
	model = qc::WeaponIdToModel (wid, 0.0f).id ();
	// bprint(sprintf("adgun test: %s (%s): rounds %g -> %g, dealt %g (hits %g): %s\n", VR_ADGun_Name(wid), model,
	// vr_adgun_test_clip, clip, dealt, vr_adgun_hits, ok ? "PASS" : "FAIL"));
	t3 = qc::VR_ADGun_Name (wid).bits ();
	if (ok != 0.0f)
	{
		ternary_77507 = qstr::pass.id ();
	}
	else
	{
		ternary_77507 = qstr::fail.id ();
	}
	bi::bprint (
	    bi::sprintf (qstr::adgun_test_s_s_rounds_g, t3, model, G->vr_adgun_test_clip, clip, dealt, G->vr_adgun_hits, ternary_77507));
	// VR_Test_Count(ok);
	qc::VR_Test_Count (ok);
	// vr_adgun_test_index = vr_adgun_test_index + 1;
	G->vr_adgun_test_index = G->vr_adgun_test_index + 1.0f;
	// if(WID_ADROCKET + vr_adgun_test_index == WID_ADELIMINATOR)
	if ((20.0f + G->vr_adgun_test_index) == 24.0f)
	{
		// vr_adgun_test_index = vr_adgun_test_index + 1; // (gone: the centurion's)
		G->vr_adgun_test_index = G->vr_adgun_test_index + 1.0f;
	}
	// vr_adgun_test_step = 0;
	G->vr_adgun_test_step = 0.0f;
	// if(vr_adgun_test_index > WID_ADCROSSBOW - WID_ADROCKET)
	if (G->vr_adgun_test_index > 8.0f)
	{
		// VR_Test_Verdict();
		qc::VR_Test_Verdict ();
		// cvar_set("vr_weapon_grip_mode", ftos(vr_adgun_test_grip));
		bi::cvar_set (qstr::vr_weapon_grip_mode, Str (QI (bi::ftos (G->vr_adgun_test_grip).bits ())));
		// remove(vr_adgun_test_target);
		bi::remove (G->vr_adgun_test_target);
		// vr_adgun_test_target = world;
		G->vr_adgun_test_target = G->world;
		// remove(self);
		bi::remove (G->self);
		// return;
		return;
	}
	// self.nextthink = time + 0.3;
	game::self ().set (&qfields::nextthink, G->time + 0.300000012f);
	// };
}

// vr_ad_enemyguns_test.qc:109
void VR_ADGun_FxTestPlace (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ADGun_FxTestPlace);
	float gap, ternary, t0;
	int m;
	glm::vec3 fwd, at;
	// entity m = vr_adgun_t73_mon;
	m = G->vr_adgun_t73_mon.ofs ();
	// entity oldSelf = self;
	// self = p;
	{
		const SelfScope selfScope (p);
		// vector fwd = VRGetWeaponFireRotFwd(cVR_MainHand);
		fwd = qc::VRGetWeaponFireRotFwd (game::self (), G->TRUE_);
		// vector at = VRGetMuzzlePos(cVR_MainHand);
		at = (E (G->self)->muzzlepos * 1.0f) + (E (G->self)->offmuzzlepos * 0.0f);
		// self = oldSelf;
	}
	// if(vr_adgun_t73_fly)
	if (G->vr_adgun_t73_fly != 0.0f)
	{
		// float gap = cvar_hget(cvarh_vr_test_spawn_dist) > 0 ? cvar_hget(cvarh_vr_test_spawn_dist) : 50;
		t0 = qbi::cvar_hget (G->cvarh_vr_test_spawn_dist) > 0.0f;
		if (QI (t0))
		{
			t0 = qbi::cvar_hget (G->cvarh_vr_test_spawn_dist);
			ternary = t0;
		}
		else
		{
			ternary = 50.0f;
		}
		gap = ternary;
		// at = at + fwd * (gap + max(m.maxs_x, m.maxs_y));
		t0 = gap + qbi::max_ (E (m)->maxs.x, E (m)->maxs.y);
		at = at + (fwd * t0);
		// setorigin(m, at - (m.mins + m.maxs) * 0.5);
		bi::setorigin (Ent (m), at - ((E (m)->mins + E (m)->maxs) * 0.5f));
		// m.velocity = '0 0 0';
		Ent (m).set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
		// return;
		return;
	}
	// at = at + fwd * 70;
	at = at + (fwd * 70.0f);
	// setorigin(m, at - '0 0 8');
	bi::setorigin (Ent (m), at - glm::vec3 (0.0f, 0.0f, 8.0f));
	// m.velocity = '0 0 0';
	Ent (m).set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	// };
}

// vr_ad_enemyguns_test.qc:131
void VR_ADGun_FxTestThink ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ADGun_FxTestThink);
	float ternary_77517 = F (77517); // (read before written on a path: the VM's slot)
	float ternary_77519 = F (77519); // (read before written on a path: the VM's slot)
	float t1 = F (86729); // (read before written on a path: the VM's slot)
	float ph, wid, ternary, gore, wound, blood, dealt, burning, poisoned, ok, t0;
	int p, m, oldSelf, fl, f2, ternary_77518, ternary_77520, ternary_77521;
	glm::vec3 mid;
	// entity p = self.owner;
	p = E (G->self)->owner.ofs ();
	// entity m = vr_adgun_t73_mon;
	m = G->vr_adgun_t73_mon.ofs ();
	// entity oldSelf = self;
	oldSelf = G->self.ofs ();
	// float ph = vr_adgun_t73_phase;
	ph = G->vr_adgun_t73_phase;
	// float wid = ph == 0 ? WID_ADPYRO : WID_ADFUMIGATOR;
	if (ph == 0.0f)
	{
		ternary = 26.0f;
	}
	else
	{
		ternary = 27.0f;
	}
	wid = ternary;
	// if(m == world || m.health <= 0)
	t0 = m == G->world.ofs ();
	if (!QI (t0))
	{
		t1 = E (m)->health <= 0.0f;
	}
	if (t0 || t1)
	{
		// bprint("adgun fx: the monster is gone: FAIL\n");
		bi::bprint (qstr::adgun_fx_the_monster_is_gone);
		// vr_test_fail++;
		G->vr_test_fail = G->vr_test_fail + 1.0f;
		// remove(self);
		bi::remove (G->self);
		// return;
		return;
	}
	// if(vr_adgun_test_step == 0)
	if (G->vr_adgun_test_step == 0.0f)
	{
		// m.health = 2000;
		Ent (m).set (&qfields::health, 2000.0f);
		// vr_adgun_t73_health = m.health;
		G->vr_adgun_t73_health = E (m)->health;
		// vr_adgun_t73_gore = vr_gore_sent;
		G->vr_adgun_t73_gore = G->vr_gore_sent;
		// vr_adgun_t73_wound = vr_wound_sent;
		G->vr_adgun_t73_wound = G->vr_wound_sent;
		// vr_adgun_t73_blood = vr_blood_sent;
		G->vr_adgun_t73_blood = G->vr_blood_sent;
		// if(ph < 2)
		if (ph < 2.0f)
		{
			// self = p;
			G->self = Ent (p);
			// VR_ADGun_Ensure(wid);
			qc::VR_ADGun_Ensure (wid);
			// VR_WeaponUtil_EntAddWeapon(self, wid);
			qc::VR_WeaponUtil_EntAddWeapon (G->self, wid);
			// VRGiveEntWeapon(self, cVR_MainHand, wid, 0, WeaponIdToBaseClipSize(wid));
			F (OFS_RETURN) = qc::WeaponIdToBaseClipSize (wid);
			qc::VRGiveEntWeapon (G->self, G->TRUE_, wid, 0.0f, F (OFS_RETURN));
			// W_SetCurrentAmmoFor(cVR_MainHand);
			qc::W_SetCurrentAmmoFor (game::self (), G->TRUE_);
			// self = oldSelf;
			G->self = Ent (oldSelf);
		}
		// VR_ADGun_FxTestPlace(p);
	}
	qc::VR_ADGun_FxTestPlace (Ent (p));
	// if(vr_adgun_test_step <= 5)
	if (G->vr_adgun_test_step <= 5.0f)
	{
		// if(ph < 2)
		if (ph < 2.0f)
		{
			// self = p;
			G->self = Ent (p);
			// VR_EnemyGun_Attack(cVR_MainHand, wid, 0, &self.attack_finished);
			t0 = QF (QCPP_ADDRESS (G->self, fld::attack_finished, 631136));
			qc::VR_EnemyGun_Attack (G->TRUE_, wid, 0.0f, QI (t0));
			// entity fl = world;
			fl = G->world.ofs ();
			// for(entity f2 = find(world, classname, "vr_adflame"); f2; f2 = find(f2, classname, "vr_adflame"))
			f2 = bi::find (G->world, fld::classname, qstr::vr_adflame).ofs ();
			for (;;)
			{
				frame.loop ();
				if (!f2)
					break;
				// if(f2.owner == p && f2.cnt == 0 && f2.vr_adgun_wid == wid)
				t0 = E (f2)->owner.ofs () == p;
				if (QI (t0))
				{
					t1 = E (f2)->cnt == 0.0f;
				}
				t0 = t0 && t1;
				if (QI (t0))
				{
					t1 = E (f2)->vr_adgun_wid == wid;
				}
				if (t0 && t1)
				{
					// fl = f2;
					fl = f2;
				}
				// }
				f2 = bi::find (Ent (f2), fld::classname, qstr::vr_adflame).ofs ();
			}
			// if(fl != world && !vr_adgun_t73_fly)
			if ((fl != G->world.ofs ()) && (!G->vr_adgun_t73_fly))
			{
				// setorigin(fl, (m.absmin + m.absmax) * 0.5);
				bi::setorigin (Ent (fl), (E (m)->absmin + E (m)->absmax) * 0.5f);
				// self = fl;
				G->self = Ent (fl);
				// other = m;
				G->other = Ent (m);
				// VR_ADGun_FlameTouch();
				qc::VR_ADGun_FlameTouch ();
			}
			// self = oldSelf;
			G->self = Ent (oldSelf);
			// else if(vr_adgun_test_step == 0)
		}
		else if (G->vr_adgun_test_step == 0.0f)
		{
			// vector mid = (m.absmin + m.absmax) * 0.5;
			mid = (E (m)->absmin + E (m)->absmax) * 0.5f;
			// VR_Hit_Begin(QVR_HITKIND_SHOT, cVR_MainHand, mid, '1 0 0');
			qc::VR_Hit_Begin (G->AID_LAVA_NAILS_, G->TRUE_, mid, glm::vec3 (1.0f, 0.0f, 0.0f));
			// T_Damage(m, p, p, 10);
			qc::T_Damage (Ent (m), Ent (p), Ent (p), 10.0f);
			// VR_Hit_End();
			qc::VR_Hit_End ();
		}
		// vr_adgun_test_step = vr_adgun_test_step + 1;
	}
	G->vr_adgun_test_step = G->vr_adgun_test_step + 1.0f;
	// if(vr_adgun_test_step < 20)
	if (G->vr_adgun_test_step < 20.0f)
	{
		// self.nextthink = time + 0.1;
		game::self ().set (&qfields::nextthink, G->time + 0.100000001f);
		// return;
		return;
	}
	// float gore = vr_gore_sent - vr_adgun_t73_gore, wound = vr_wound_sent - vr_adgun_t73_wound;
	gore = G->vr_gore_sent - G->vr_adgun_t73_gore;
	wound = G->vr_wound_sent - G->vr_adgun_t73_wound;
	// float blood = vr_blood_sent - vr_adgun_t73_blood, dealt = vr_adgun_t73_health - m.health;
	blood = G->vr_blood_sent - G->vr_adgun_t73_blood;
	dealt = G->vr_adgun_t73_health - E (m)->health;
	// float burning = (m.burn_fire != world), poisoned = (m.vr_adpoison != world);
	burning = E (m)->burn_fire != G->world;
	poisoned = E (m)->vr_adpoison != G->world;
	// float ok = (dealt > 0);
	ok = dealt > 0.0f;
	// if(vr_adgun_t73_fly)
	if (G->vr_adgun_t73_fly != 0.0f)
	{
		// ok = (ok && (ph == 0 ? burning : poisoned));
		if (ok != 0.0f)
		{
			if (ph == 0.0f)
			{
				ternary_77517 = burning;
			}
			else
			{
				ternary_77517 = poisoned;
			}
		}
		ok = ok && ternary_77517;
		// bprint(sprintf("adgun fly: %s on %s: dealt %g, burning %g, poisoned %g: %s\n", VR_ADGun_Name(wid), m.classname, dealt,
		// burning, poisoned, ok ? "PASS" : "FAIL"));
		t1 = qc::VR_ADGun_Name (wid).bits ();
		if (ok != 0.0f)
		{
			ternary_77518 = qstr::pass.id ();
		}
		else
		{
			ternary_77518 = qstr::fail.id ();
		}
		bi::bprint (
		    bi::sprintf (qstr::adgun_fly_s_on_s_dealt, t1, E (m)->classname.bits (), dealt, burning, poisoned, ternary_77518));
		// VR_Test_Count(ok);
		qc::VR_Test_Count (ok);
		// vr_adgun_test_step = 0;
		G->vr_adgun_test_step = 0.0f;
		// vr_adgun_t73_phase = ph + 1;
		G->vr_adgun_t73_phase = ph + 1.0f;
		// if(vr_adgun_t73_phase > 1)
		if (G->vr_adgun_t73_phase > 1.0f)
		{
			// VR_Test_Verdict();
			qc::VR_Test_Verdict ();
			// cvar_set("vr_weapon_grip_mode", ftos(vr_adgun_test_grip));
			bi::cvar_set (qstr::vr_weapon_grip_mode, Str (QI (bi::ftos (G->vr_adgun_test_grip).bits ())));
			// remove(self);
			bi::remove (G->self);
			// return;
			return;
		}
		// self.nextthink = time + 0.3;
		game::self ().set (&qfields::nextthink, G->time + 0.300000012f);
		// return;
		return;
	}
	// if(ph < 2)
	if (ph < 2.0f)
	{
		// ok = (ok && gore == 0 && wound == 0 && blood == 0 && (ph == 0 ? burning : poisoned));
		t0 = (ok && (gore == 0.0f)) && (wound == 0.0f);
		t0 = t0 && (blood == 0.0f);
		if (QI (t0))
		{
			if (ph == 0.0f)
			{
				ternary_77519 = burning;
			}
			else
			{
				ternary_77519 = poisoned;
			}
		}
		ok = t0 && ternary_77519;
		// else
		// ok = (ok && gore > 0 && wound > 0);
	}
	else
	{
		ok = (ok && (gore > 0.0f)) && (wound > 0.0f);
		// bprint(sprintf("adgun fx: %s on %s: dealt %g, gore %g, wounds %g, blood %g, ", ph < 2 ? VR_ADGun_Name(wid) : "a shot (control)",
	}
	if (ph < 2.0f)
	{
		t0 = qc::VR_ADGun_Name (wid).bits ();
		ternary_77520 = QI (t0);
	}
	else
	{
		ternary_77520 = qstr::a_shot_control.id ();
		// m.classname, dealt, gore, wound, blood));
	}
	bi::bprint (
	    bi::sprintf (qstr::adgun_fx_s_on_s_dealt, ternary_77520, E (m)->classname.bits (), dealt, gore, wound, blood));
	// bprint(sprintf("burning %g, poisoned %g: %s\n", burning, poisoned, ok ? "PASS" : "FAIL"));
	if (ok != 0.0f)
	{
		ternary_77521 = qstr::pass.id ();
	}
	else
	{
		ternary_77521 = qstr::fail.id ();
	}
	bi::bprint (bi::sprintf (qstr::burning_g_poisoned_g_s_nl, burning, poisoned, ternary_77521));
	// VR_Test_Count(ok);
	qc::VR_Test_Count (ok);
	// vr_adgun_test_step = 0;
	G->vr_adgun_test_step = 0.0f;
	// vr_adgun_t73_phase = ph + 1;
	G->vr_adgun_t73_phase = ph + 1.0f;
	// if(vr_adgun_t73_phase > 2)
	if (G->vr_adgun_t73_phase > 2.0f)
	{
		// VR_Test_Verdict();
		qc::VR_Test_Verdict ();
		// cvar_set("vr_weapon_grip_mode", ftos(vr_adgun_test_grip));
		bi::cvar_set (qstr::vr_weapon_grip_mode, Str (QI (bi::ftos (G->vr_adgun_test_grip).bits ())));
		// remove(self);
		bi::remove (G->self);
		// return;
		return;
	}
	// self.nextthink = time + 0.3;
	game::self ().set (&qfields::nextthink, G->time + 0.300000012f);
	// };
}

// vr_ad_enemyguns_test.qc:248
void VR_ADGun_ShotsTestThink ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ADGun_ShotsTestThink);
	float ph, wid, ternary, ternary_77504, ternary_77505, fuse, ternary_77512, spd, funcs, same, own, alive, d,
	    ternary_77525, ok, t0, t1;
	int p, oldSelf, og, s, cn, ternary_77509, g_, ternary_77515, ternary_77516, ternary_77518, ternary_77520,
	    ternary_77521, t, ternary_77527, ternary_77528, ternary_77529, ternary_77530;
	glm::vec3 v3;
	// entity p = self.owner;
	p = E (G->self)->owner.ofs ();
	// entity oldSelf = self;
	oldSelf = G->self.ofs ();
	// float ph = vr_adgun_t90_phase;
	ph = G->vr_adgun_t90_phase;
	// if(vr_adgun_test_step == 0)
	if (G->vr_adgun_test_step == 0.0f)
	{
		// self = p;
		G->self = Ent (p);
		// float wid = (ph == 0 || ph == 4) ? WID_ADGRENADE : (ph == 1 ? WID_GRENADE_LAUNCHER : (ph == 2 ? WID_ADROCKET : WID_ADPLASMA));
		if ((ph == 0.0f) || (ph == 4.0f))
		{
			ternary = 21.0f;
		}
		else
		{
			if (ph == 1.0f)
			{
				ternary_77504 = 8.0f;
			}
			else
			{
				if (ph == 2.0f)
				{
					ternary_77505 = 20.0f;
				}
				else
				{
					ternary_77505 = 22.0f;
				}
				ternary_77504 = ternary_77505;
			}
			ternary = ternary_77504;
		}
		wid = ternary;
		// if(VR_IsADGun(wid)) { VR_ADGun_Ensure(wid); }
		t0 = qc::VR_IsADGun (wid) != 0.0f;
		if (QI (t0))
		{
			qc::VR_ADGun_Ensure (wid);
		}
		// VR_WeaponUtil_EntAddWeapon(self, wid);
		qc::VR_WeaponUtil_EntAddWeapon (G->self, wid);
		// VRGiveEntWeapon(self, cVR_MainHand, wid, 0, WeaponIdToBaseClipSize(wid));
		F (OFS_RETURN) = qc::WeaponIdToBaseClipSize (wid);
		qc::VRGiveEntWeapon (G->self, G->TRUE_, wid, 0.0f, F (OFS_RETURN));
		// self.ammo_rockets = max(self.ammo_rockets, 10);
		game::self ().set (&qfields::ammo_rockets, qbi::max_ (E (G->self)->ammo_rockets, 10.0f));
		// W_SetCurrentAmmoFor(cVR_MainHand);
		qc::W_SetCurrentAmmoFor (game::self (), G->TRUE_);
		// vr_adgun_t90_from = VRGetMuzzlePos(cVR_MainHand);
		G->vr_adgun_t90_from = (E (G->self)->muzzlepos * 1.0f) + (E (G->self)->offmuzzlepos * 0.0f);
		// vr_owner_touches = 0;
		G->vr_owner_touches = 0.0f;
		// ad_newmis = world;
		G->ad_newmis = G->world;
		// if(ph == 1) { W_FireGrenade(cVR_MainHand); }
		if (ph == 1.0f)
		{
			qc::W_FireGrenade (G->TRUE_);
			// else if(ph == 4)
		}
		else if (ph == 4.0f)
		{
			// entity og = spawn();
			og = bi::spawn ().ofs ();
			// og.owner = self;
			Ent (og).set (&qfields::owner, G->self);
			// og.movetype = MOVETYPE_BOUNCE;
			Ent (og).set (&qfields::movetype, G->MOVETYPE_BOUNCE_);
			// og.solid = SOLID_BBOX;
			Ent (og).set (&qfields::solid, G->VR_ATT_DAGGER_);
			// og.classname = "grenade";
			Ent (og).set (&qfields::classname, qstr::grenade);
			// og.velocity = VRGetWeaponFireRotFwd(cVR_MainHand) * 600 + vrProjectileVelocity(cVR_MainHand, VR_PROJK_LOBBED);
			v3 = qc::VRGetWeaponFireRotFwd (game::self (), G->TRUE_) * 600.0f;
			v3 = v3 + qc::vrProjectileVelocity (game::self (), G->TRUE_, G->TRUE_);
			Ent (og).set (&qfields::velocity, v3);
			// og.avelocity = '300 300 300';
			Ent (og).set (&qfields::avelocity, glm::vec3 (300.0f, 300.0f, 300.0f));
			// og.angles = vectoangles(og.velocity);
			Ent (og).set (&qfields::angles, bi::vectoangles (E (og)->velocity));
			// og.touch = GrenadeTouch;
			Ent (og).set (&qfields::touch, G->GrenadeTouch);
			// og.nextthink = time + 2.5;
			Ent (og).set (&qfields::nextthink, G->time + 2.5f);
			// og.think = GrenadeExplode;
			Ent (og).set (&qfields::think, G->GrenadeExplode);
			// setmodel(og, ad_MODEL_PROJ_GRENADE);
			bi::setmodel (Ent (og), Str (G->ad_MODEL_PROJ_GRENADE));
			// setsize(og, '0 0 0', '0 0 0');
			bi::setsize (Ent (og), glm::vec3 (0.0f, 0.0f, 0.0f), glm::vec3 (0.0f, 0.0f, 0.0f));
			// setorigin(og, VRGetMuzzlePos(cVR_MainHand));
			bi::setorigin (Ent (og), (E (G->self)->muzzlepos * 1.0f) + (E (G->self)->offmuzzlepos * 0.0f));
			// VR_ShotLaunched(og, cVR_MainHand);
			qc::VR_ShotLaunched (game::self (), Ent (og), G->TRUE_);
			// VR_Grenade_Make(og, GrenadeExplode, 2.5, TRUE);
			qc::VR_Grenade_Make (Ent (og), G->GrenadeExplode, 2.5f, G->TRUE_);
			// else { VR_EnemyGun_Attack(cVR_MainHand, wid, 0, &self.attack_finished); }
		}
		else
		{
			t0 = QF (QCPP_ADDRESS (G->self, fld::attack_finished, 631453));
			qc::VR_EnemyGun_Attack (G->TRUE_, wid, 0.0f, QI (t0));
			// self = oldSelf;
		}
		G->self = Ent (oldSelf);
		// entity s = world;
		s = G->world.ofs ();
		// if(ph == 3)
		if (ph == 3.0f)
		{
			// s = ad_newmis;
			s = G->ad_newmis.ofs ();
			// else
			// string cn = (ph <= 1 || ph == 4) ? "grenade" : "missile";
		}
		else
		{
			t1 = ph == 4.0f;
			if ((ph <= 1.0f) || t1)
			{
				ternary_77509 = qstr::grenade.id ();
			}
			else
			{
				ternary_77509 = qstr::missile.id ();
			}
			cn = ternary_77509;
			// for(entity g = find(world, classname, cn); g != world; g = find(g, classname, cn))
			g_ = bi::find (G->world, fld::classname, Str (cn)).ofs ();
			for (;;)
			{
				frame.loop ();
				if (!(g_ != G->world.ofs ()))
					break;
				// if(g.owner == p && g.vr_adgun_wid == 0) { s = g; }
				t0 = E (g_)->owner.ofs () == p;
				if (QI (t0))
				{
					t1 = E (g_)->vr_adgun_wid == 0.0f;
				}
				if (t0 && t1)
				{
					s = g_;
				}
				// }
				g_ = bi::find (Ent (g_), fld::classname, Str (cn)).ofs ();
			}
			// vr_adgun_t90_shot = s;
		}
		G->vr_adgun_t90_shot = Ent (s);
		// if(s == world)
		if (s == G->world.ofs ())
		{
			// bprint(sprintf("adgun shots: %g: nothing fired: FAIL\n", ph));
			bi::bprint (bi::sprintf (qstr::adgun_shots_g_nothing_fired_fail, ph));
			// vr_test_fail++;
			G->vr_test_fail = G->vr_test_fail + 1.0f;
			// vr_adgun_test_step = 20;
			G->vr_adgun_test_step = 20.0f;
			// else
			// s.vr_adgun_wid = -1 - ph; // (marked: this test's)
		}
		else
		{
			t1 = QF (QCPP_ADDRESS (s, fld::vr_adgun_wid, 631506));
			QCPP_STOREP (QI (t1), QI (-1.0f - ph));
			// vr_adgun_t90_model = s.model;
			G->vr_adgun_t90_model = E (s)->model;
			// float fuse = (s.vr_gren_fuse ? s.vr_gren_fuse : s.nextthink) - time;
			if (E (s)->vr_gren_fuse != 0.0f)
			{
				ternary_77512 = E (s)->vr_gren_fuse;
			}
			else
			{
				ternary_77512 = E (s)->nextthink;
			}
			fuse = ternary_77512 - G->time;
			// float spd = vlen(s.velocity);
			spd = qbi::vlen (E (s)->velocity);
			// float funcs = 0;
			funcs = 0.0f;
			// if(ph <= 1)
			if (ph <= 1.0f)
			{
				// funcs = ((s.touch == VR_Grenade_Touch ? s.vr_gren_touch : s.touch) == GrenadeTouch &&
				if (E (s)->touch == G->VR_Grenade_Touch)
				{
					ternary_77515 = E (s)->vr_gren_touch.num ();
				}
				else
				{
					ternary_77515 = E (s)->touch.num ();
				}
				t0 = ternary_77515 == G->GrenadeTouch.num ();
				if (QI (t0))
				{
					// (s.vr_gren_boom ? s.vr_gren_boom : s.think) == GrenadeExplode);
					if (E (s)->vr_gren_boom)
					{
						ternary_77516 = E (s)->vr_gren_boom.num ();
					}
					else
					{
						ternary_77516 = E (s)->think.num ();
					}
					t1 = ternary_77516 == G->GrenadeExplode.num ();
				}
				funcs = t0 && t1;
				// else if(ph == 2) { funcs = s.touch == T_MissileTouch; }
			}
			else if (ph == 2.0f)
			{
				funcs = E (s)->touch == G->T_MissileTouch;
				// else { funcs = s.touch == VR_ADGun_PlasmaTouch; }
			}
			else
			{
				funcs = E (s)->touch == G->VR_ADGun_PlasmaTouch;
				// bprint(sprintf("adgun shots: %g: %s, box %v, move %g, solid %g, ", ph, s.model, s.size, s.movetype, s.solid));
			}
			bi::bprint (
			    bi::sprintf (qstr::adgun_shots_g_s_box_v, ph, E (s)->model.bits (), E (s)->size, E (s)->movetype, E (s)->solid));
			// bprint(sprintf("fuse %.2f, speed %.0f, ours %g\n", fuse, spd, funcs));
			bi::bprint (bi::sprintf (qstr::fuse_2f_speed_0f_ours_g, fuse, spd, funcs));
			// if(ph == 0)
			if (ph == 0.0f)
			{
				// vr_adgun_t90_gsize = s.size; vr_adgun_t90_gmove = s.movetype; vr_adgun_t90_gsolid = s.solid;
				G->vr_adgun_t90_gsize = E (s)->size;
				G->vr_adgun_t90_gmove = E (s)->movetype;
				G->vr_adgun_t90_gsolid = E (s)->solid;
				// vr_adgun_t90_gfuse = fuse; vr_adgun_t90_gspeed = spd; vr_adgun_t90_gfuncs = funcs;
				G->vr_adgun_t90_gfuse = fuse;
				G->vr_adgun_t90_gspeed = spd;
				G->vr_adgun_t90_gfuncs = funcs;
				// else if(ph == 1)
			}
			else if (ph == 1.0f)
			{
				// float same = vr_adgun_t90_gfuncs && funcs && s.model == "progs/grenade.mdl" && s.size == vr_adgun_t90_gsize &&
				t0 = G->vr_adgun_t90_gfuncs && funcs;
				if (QI (t0))
				{
					t1 = QCPP_SEQ (E (s)->model, qstr::progs_grenade_mdl);
				}
				t0 = t0 && t1;
				if (QI (t0))
				{
					t1 = qveq (E (s)->size, G->vr_adgun_t90_gsize);
				}
				t0 = t0 && t1;
				if (QI (t0))
				{
					// s.movetype == vr_adgun_t90_gmove && s.solid == vr_adgun_t90_gsolid &&
					t1 = E (s)->movetype == G->vr_adgun_t90_gmove;
				}
				t0 = t0 && t1;
				if (QI (t0))
				{
					t1 = E (s)->solid == G->vr_adgun_t90_gsolid;
				}
				t0 = t0 && t1;
				if (QI (t0))
				{
					// fabs(fuse - vr_adgun_t90_gfuse) < 0.06 && fabs(spd - vr_adgun_t90_gspeed) < 0.05 * spd;
					t1 = qbi::fabs (fuse - G->vr_adgun_t90_gfuse) < 0.0599999987f;
				}
				t0 = t0 && t1;
				if (QI (t0))
				{
					t1 = qbi::fabs (spd - G->vr_adgun_t90_gspeed) < (0.0500000007f * spd);
				}
				same = t0 && t1;
				// same ? "PASS" : "FAIL"));
				if (same != 0.0f)
				{
					ternary_77518 = qstr::pass.id ();
				}
				else
				{
					ternary_77518 = qstr::fail.id ();
				}
				bi::bprint (bi::sprintf (qstr::adgun_shots_the_grenade_soldier_s, ternary_77518));
				// VR_Test_Count(same);
				qc::VR_Test_Count (same);
				// else if(ph != 4)
			}
			else if (ph != 4.0f)
			{
				// float own = funcs && (ph == 3 || s.model == "progs/missile.mdl");
				t0 = funcs != 0.0f;
				if (QI (t0))
				{
					t0 = ph == 3.0f;
					if (!QI (t0))
					{
						t1 = QCPP_SEQ (E (s)->model, qstr::progs_missile_mdl);
					}
					t0 = t0 || t1;
				}
				own = funcs && t0;
				// bprint(sprintf("adgun shots: %g: its projectile %s: %s\n", ph, ph == 2 ? "our rocket" : "AD's bolt, our hit",
				if (ph == 2.0f)
				{
					ternary_77520 = qstr::our_rocket.id ();
				}
				else
				{
					ternary_77520 = qstr::ad_s_bolt_our_hit.id ();
					// own ? "PASS" : "FAIL"));
				}
				if (own != 0.0f)
				{
					ternary_77521 = qstr::pass.id ();
				}
				else
				{
					ternary_77521 = qstr::fail.id ();
				}
				bi::bprint (bi::sprintf (qstr::adgun_shots_g_its_projectile_s, ph, ternary_77520, ternary_77521));
				// VR_Test_Count(own);
				qc::VR_Test_Count (own);
			}
			// vr_adgun_test_step = vr_adgun_test_step + 1;
		}
	}
	G->vr_adgun_test_step = G->vr_adgun_test_step + 1.0f;
	// if(vr_adgun_test_step == 7)
	if (G->vr_adgun_test_step == 7.0f)
	{
		// entity t = vr_adgun_t90_shot;
		t = G->vr_adgun_t90_shot.ofs ();
		// float alive = t.vr_adgun_wid == -1 - ph && t.model == vr_adgun_t90_model;
		t1 = -1.0f - ph;
		t0 = E (t)->vr_adgun_wid == t1;
		if (QI (t0))
		{
			t1 = QCPP_SEQ (E (t)->model, G->vr_adgun_t90_model);
		}
		alive = t0 && t1;
		// float d = alive ? vlen(t.origin - vr_adgun_t90_from) : 0;
		if (alive != 0.0f)
		{
			t0 = qbi::vlen (E (t)->origin - G->vr_adgun_t90_from);
			ternary_77525 = t0;
		}
		else
		{
			ternary_77525 = 0.0f;
		}
		d = ternary_77525;
		// float ok = alive && t.carry_player == world && d >= 90;
		t0 = alive != 0.0f;
		if (QI (t0))
		{
			t0 = E (t)->carry_player == G->world;
		}
		ok = (alive && t0) && (d >= 90.0f);
		// alive ? (t.carry_player != world ? "held" : "flying") : "gone", d, vr_owner_touches,
		if (alive != 0.0f)
		{
			if (E (t)->carry_player != G->world)
			{
				ternary_77527 = qstr::held.id ();
			}
			else
			{
				ternary_77527 = qstr::flying.id ();
			}
			ternary_77528 = ternary_77527;
		}
		else
		{
			ternary_77528 = qstr::gone.id ();
			// ph == 4 ? "(before, not counted)" : (ok ? "PASS" : "FAIL")));
		}
		if (ph == 4.0f)
		{
			ternary_77529 = qstr::before_not_counted.id ();
		}
		else
		{
			if (ok != 0.0f)
			{
				ternary_77530 = qstr::pass.id ();
			}
			else
			{
				ternary_77530 = qstr::fail.id ();
			}
			ternary_77529 = ternary_77530;
		}
		bi::bprint (bi::sprintf (qstr::adgun_shots_g_0_3_s, ph, ternary_77528, d, G->vr_owner_touches, ternary_77529));
		// if(ph != 4)
		if (ph != 4.0f)
		{
			// VR_Test_Count(ok);
			qc::VR_Test_Count (ok);
		}
		// if(vr_adgun_test_step < 20)
	}
	if (G->vr_adgun_test_step < 20.0f)
	{
		// self.nextthink = time + 0.05;
		game::self ().set (&qfields::nextthink, G->time + 0.0500000007f);
		// return;
		return;
	}
	// vr_adgun_test_step = 0;
	G->vr_adgun_test_step = 0.0f;
	// vr_adgun_t90_phase = ph + 1;
	G->vr_adgun_t90_phase = ph + 1.0f;
	// if(vr_adgun_t90_phase > 4)
	if (G->vr_adgun_t90_phase > 4.0f)
	{
		// VR_Test_Verdict();
		qc::VR_Test_Verdict ();
		// cvar_set("vr_weapon_grip_mode", ftos(vr_adgun_test_grip));
		bi::cvar_set (qstr::vr_weapon_grip_mode, Str (QI (bi::ftos (G->vr_adgun_test_grip).bits ())));
		// remove(self);
		bi::remove (G->self);
		// return;
		return;
	}
	// self.nextthink = time + 0.5;
	game::self ().set (&qfields::nextthink, G->time + 0.5f);
	// };
}

// vr_ad_enemyguns_test.qc:389
void VR_ADXbow_Target (Ent p, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ADXbow_Target);
	glm::vec3 at, v3, v4;
	// VR_ADGun_TestPlace(p, 64);
	qc::VR_ADGun_TestPlace (p, 64.0f);
	// entity was = self;
	// self = p;
	{
		const SelfScope selfScope (p);
		// vector at = VRGetMuzzlePos(xHand) + VRGetWeaponFireRotFwd(xHand) * 40;
		v3 = (E (G->self)->muzzlepos * float (xHand != G->cVR_OffHand)) +
		     (E (G->self)->offmuzzlepos * float (xHand == G->cVR_OffHand));
		v4 = qc::VRGetWeaponFireRotFwd (game::self (), xHand) * 40.0f;
		at = v3 + v4;
		// self = was;
	}
	// setorigin(vr_adgun_test_target, at - '0 0 4');
	bi::setorigin (G->vr_adgun_test_target, at - glm::vec3 (0.0f, 0.0f, 4.0f));
	// vr_adgun_test_target.health = 100000;
	G->vr_adgun_test_target.set (&qfields::health, 100000.0f);
	// vr_adgun_hits = 0;
	G->vr_adgun_hits = 0.0f;
	// };
}

// vr_ad_enemyguns_test.qc:403
void VR_ADXbow_Report (Str xWhat, float xOk)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ADXbow_Report);
	int ternary;
	// bprint(sprintf("adxb: %s: %s\n", xWhat, xOk ? "PASS" : "FAIL"));
	if (xOk != 0.0f)
	{
		ternary = qstr::pass.id ();
	}
	else
	{
		ternary = qstr::fail.id ();
	}
	bi::bprint (bi::sprintf (qstr::adxb_s_s_nl, xWhat, ternary));
	// vr_adxb_ok = (vr_adxb_ok && xOk);
	G->vr_adxb_ok = G->vr_adxb_ok && xOk;
	// };
}

// vr_ad_enemyguns_test.qc:411
void VR_ADXbow_Hold (Ent p, float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ADXbow_Hold);
	float t8;
	glm::vec3 toMuzzle, v6;
	// entity was = self;
	// self = p;
	{
		const SelfScope selfScope (p);
		// vector toMuzzle = VRGetMuzzlePos(xHand) - VRGetHandPos(xHand);
		v6 = (E (G->self)->muzzlepos * float (xHand != G->cVR_OffHand)) +
		     (E (G->self)->offmuzzlepos * float (xHand == G->cVR_OffHand));
		toMuzzle = v6 - ((E (G->self)->handpos * float (xHand != G->cVR_OffHand)) +
		                 (E (G->self)->offhandpos * float (xHand == G->cVR_OffHand)));
		// makevectors(VRGetWeaponFireRot(xHand));
		bi::makevectors (qc::VRGetWeaponFireRot (game::self (), xHand));
		// self = was;
	}
	// xHand, VRGetEntWeapon(p, xHand), toMuzzle * v_forward, toMuzzle * v_right, toMuzzle * v_up));
	t8 = (E (p)->weapon * (xHand != G->cVR_OffHand)) + (E (p)->weapon2 * (xHand == G->cVR_OffHand));
	bi::bprint (bi::sprintf (qstr::adxb_hold_hand_g_weapon_g,
	                         xHand,
	                         t8,
	                         qdot (toMuzzle, G->v_forward),
	                         qdot (toMuzzle, G->v_right),
	                         qdot (toMuzzle, G->v_up)));
	// };
}

// vr_ad_enemyguns_test.qc:422
void VR_ADXbow_Think ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ADXbow_Think);
	float t1 = F (77536); // (read before written on a path: the VM's slot)
	float t2 = F (77537); // (read before written on a path: the VM's slot)
	float t6 = F (77541); // (read before written on a path: the VM's slot)
	float t7 = F (77542); // (read before written on a path: the VM's slot)
	float t10 = F (77545); // (read before written on a path: the VM's slot)
	float t16 = F (86814); // (read before written on a path: the VM's slot)
	float hit, ternary_77507, bspeed, ternary_77517, bwant, ternary_77519, ternary_77520, freeHip, inHolster,
	    ternary_77524, t0, t3, t5, t11, t14;
	int t8 = I (77543); // (read before written on a path: the VM's slot)
	int p, was, k, m, w, t, ternary, before, bolt, hinst, ternary_77525, t15;
	glm::vec3 fwd, groove, v3;
	// entity p = self.owner;
	p = E (G->self)->owner.ofs ();
	// entity was = self;
	was = G->self.ofs ();
	// if(vr_adxb_step == 0)
	if (G->vr_adxb_step == 0.0f)
	{
		// entity k = world;
		k = G->world.ofs ();
		// for(entity m = nextent(world); m; m = nextent(m))
		m = bi::nextent (G->world).ofs ();
		for (;;)
		{
			frame.loop ();
			if (!m)
				break;
			// if(m.ad_classtype == ad_CT_MONDCROSS && m.health > 0 && (!k || vlen(m.origin - p.origin) < vlen(k.origin - p.origin)))
			t0 = E (m)->ad_classtype == G->ad_CT_MONDCROSS;
			if (QI (t0))
			{
				t1 = E (m)->health > 0.0f;
			}
			t0 = t0 && t1;
			if (QI (t0))
			{
				t1 = QCPP_ENOT (k);
				if (!QI (t1))
				{
					t2 = qbi::vlen (E (m)->origin - E (p)->origin);
					t2 = t2 < qbi::vlen (E (k)->origin - E (p)->origin);
				}
				t1 = t1 || t2;
			}
			if (t0 && t1)
			{
				// k = m;
				k = m;
			}
			// }
			m = bi::nextent (Ent (m)).ofs ();
		}
		// VR_ADXbow_Report("a living crossbow knight near you", k != world);
		qc::VR_ADXbow_Report (qstr::a_living_crossbow_knight_near_you, float (k != G->world.ofs ()));
		// if(!k)
		if (!k)
		{
			// remove(self);
			bi::remove (G->self);
			// return;
			return;
		}
		// T_Damage(k, p, p, k.health + 5);
		qc::T_Damage (Ent (k), Ent (p), Ent (p), E (k)->health + 5.0f);
		// VR_ADXbow_Report(sprintf("killed (health %g)", k.health), k.health <= 0);
		bi::sprintf (qstr::killed_health_g, E (k)->health);
		qc::VR_ADXbow_Report (Str (QI (F (OFS_RETURN))), float (E (k)->health <= 0.0f));
		// vr_adxb_step = 1;
		G->vr_adxb_step = 1.0f;
		// self.nextthink = time + 1.5; // (the drop lands)
		game::self ().set (&qfields::nextthink, G->time + 1.5f);
		// return;
		return;
	}
	// if(vr_adxb_step == 1)
	if (G->vr_adxb_step == 1.0f)
	{
		// entity w = world;
		w = G->world.ofs ();
		// for(entity t = find(world, classname, "thrown_weapon"); t; t = find(t, classname, "thrown_weapon"))
		t = bi::find (G->world, fld::classname, qstr::thrown_weapon).ofs ();
		for (;;)
		{
			frame.loop ();
			if (!t)
				break;
			// if(t.weapon == WID_ADCROSSBOW)
			if (E (t)->weapon == 28.0f)
			{
				// w = t;
				w = t;
			}
			// }
			t = bi::find (Ent (t), fld::classname, qstr::thrown_weapon).ofs ();
		}
		// VR_ADXbow_Report(sprintf("its crossbow lying (%s, %g bolts)", w ? w.model : "none", w ? w.weaponinst.wi_clip : 0),
		if (w)
		{
			ternary = E (w)->model.id ();
		}
		else
		{
			ternary = qstr::none.id ();
		}
		if (w)
		{
			ternary_77507 = E (E (w)->weaponinst)->wi_clip;
		}
		else
		{
			ternary_77507 = 0.0f;
		}
		bi::sprintf (qstr::its_crossbow_lying_s_g_bolts, ternary, ternary_77507);
		// w != world && w.modelindex > 0 && w.weaponinst.wi_clip == VR_ADGun_ClipSize(WID_ADCROSSBOW));
		t0 = w != G->world.ofs ();
		t1 = F (OFS_RETURN);
		if (QI (t0))
		{
			t2 = E (w)->modelindex > 0.0f;
		}
		t0 = t0 && t2;
		if (QI (t0))
		{
			t2 = E (E (w)->weaponinst)->wi_clip;
			t2 = t2 == qc::VR_ADGun_ClipSize (28.0f);
		}
		qc::VR_ADXbow_Report (Str (QI (t1)), float (t0 && t2));
		// if(!w)
		if (!w)
		{
			// remove(self);
			bi::remove (G->self);
			// return;
			return;
		}
		// VR_ADWeapons_Take(p, w);
		qc::VR_ADWeapons_Take (Ent (p), Ent (w));
		// VR_ADXbow_Report(sprintf("taken into the main hand (weapon %g, model %s)", VRGetEntWeapon(p, cVR_MainHand),
		t0 = E (p)->weapon;
		// p.weaponmodel), VRGetEntWeapon(p, cVR_MainHand) == WID_ADCROSSBOW);
		t2 = bi::sprintf (qstr::taken_into_the_main_hand_weapon, t0 + (E (p)->weapon2 * 0.0f), E (p)->weaponmodel.bits ())
		         .bits ();
		t3 = E (p)->weapon;
		qc::VR_ADXbow_Report (Str (QI (t2)), float ((t3 + (E (p)->weapon2 * 0.0f)) == 28.0f));
		// vr_adxb_step = 5; // (fired in a second: the client draws its bolt in the groove first, .launchofs)
		G->vr_adxb_step = 5.0f;
		// self.nextthink = time + 1;
		game::self ().set (&qfields::nextthink, G->time + 1.0f);
		// return;
		return;
	}
	// if(vr_adxb_step == 5)
	if (G->vr_adxb_step == 5.0f)
	{
		// VR_ADXbow_Target(p, cVR_MainHand);
		qc::VR_ADXbow_Target (Ent (p), G->TRUE_);
		// vr_adxb_clip = VRGetEntWeaponClip(p, cVR_MainHand);
		G->vr_adxb_clip = qc::VRGetEntWeaponClip (Ent (p), G->TRUE_);
		// self = p;
		G->self = Ent (p);
		// self.attack_finished = 0;
		game::self ().set (&qfields::attack_finished, 0.0f);
		// entity before = ad_newmis;
		before = G->ad_newmis.ofs ();
		// W_AttackImpl(cVR_MainHand, WID_ADCROSSBOW, self.weaponflags, 0, &self.weapon, &self.attack_finished); // (the trigger)
		t2 = QF (QCPP_ADDRESS (G->self, fld::weapon, 631965));
		t5 = QF (QCPP_ADDRESS (G->self, fld::attack_finished, 631966));
		qc::W_AttackImpl (G->TRUE_, 28.0f, E (G->self)->weaponflags, 0.0f, QI (t2), QI (t5));
		// entity bolt = ad_newmis;
		bolt = G->ad_newmis.ofs ();
		// vector fwd = VRGetWeaponFireRotFwd(cVR_MainHand);
		fwd = qc::VRGetWeaponFireRotFwd (game::self (), G->TRUE_);
		// vector groove = VRGetMuzzlePos(cVR_MainHand);
		groove = (E (G->self)->muzzlepos * 1.0f) + (E (G->self)->offmuzzlepos * 0.0f);
		// if(cvar_hget(cvarh_vr_adgun_crossbow_anim) && self.launchofs != '0 0 0')
		t2 = qbi::cvar_hget (G->cvarh_vr_adgun_crossbow_anim);
		t5 = t2 != 0.0f;
		if (QI (t5))
		{
			t5 = qvne (E (G->self)->launchofs, glm::vec3 (0.0f, 0.0f, 0.0f));
		}
		if (t2 && t5)
		{
			// makevectors(VRGetWeaponFireRot(cVR_MainHand));
			bi::makevectors (qc::VRGetWeaponFireRot (game::self (), G->TRUE_));
			// groove = groove + v_forward * self.launchofs_x + v_right * self.launchofs_y + v_up * self.launchofs_z;
			v3 = groove + (G->v_forward * E (G->self)->launchofs.x);
			v3 = v3 + (G->v_right * E (G->self)->launchofs.y);
			groove = v3 + (G->v_up * E (G->self)->launchofs.z);
		}
		// self = was;
		G->self = Ent (was);
		// float bspeed = (bolt != before && bolt.vr_adgun_wid == WID_ADCROSSBOW) ? vlen(bolt.velocity) : 0;
		t2 = bolt != before;
		if (QI (t2))
		{
			t5 = E (bolt)->vr_adgun_wid == 28.0f;
		}
		if (t2 && t5)
		{
			t2 = qbi::vlen (E (bolt)->velocity);
			ternary_77517 = t2;
		}
		else
		{
			ternary_77517 = 0.0f;
		}
		bspeed = ternary_77517;
		// float bwant = cvar_hget(cvarh_vr_adgun_crossbow_speed);
		bwant = qbi::cvar_hget (G->cvarh_vr_adgun_crossbow_speed);
		// "shot %.4f", bspeed, bwant, VR_ADKnightBoltSpeed(), (bspeed > 0) ? (normalize(bolt.velocity) * fwd) : 0),
		F (OFS_RETURN) = qc::VR_ADKnightBoltSpeed ();
		t5 = F (OFS_RETURN);
		if (bspeed > 0.0f)
		{
			ternary_77519 = qdot (qbi::normalize (E (bolt)->velocity), fwd);
		}
		else
		{
			ternary_77519 = 0.0f;
		}
		bi::sprintf (qstr::its_bolt_at_0f_u_s, bspeed, bwant, t5, ternary_77519);
		// bspeed > 0 && fabs(bspeed - bwant) < bwant * 0.05 + 10 && bwant >= 1.5 * 700 - 1 &&
		t2 = bspeed > 0.0f;
		t5 = F (OFS_RETURN);
		if (QI (t2))
		{
			t6 = qbi::fabs (bspeed - bwant) < ((bwant * 0.0500000007f) + 10.0f);
		}
		t2 = t2 && t6;
		t6 = bwant >= 1049.0f;
		t2 = t2 && t6;
		if (QI (t2))
		{
			// normalize(bolt.velocity) * fwd > 0.999);
			t6 = qdot (qbi::normalize (E (bolt)->velocity), fwd);
			t6 = t6 > 0.999000013f;
		}
		qc::VR_ADXbow_Report (Str (QI (t5)), float (t2 && t6));
		// (bspeed > 0) ? vlen(bolt.origin - groove) : -1, p.launchofs), bspeed > 0 && vlen(bolt.origin - groove) < 0.5 &&
		if (bspeed > 0.0f)
		{
			t2 = qbi::vlen (E (bolt)->origin - groove);
			ternary_77520 = t2;
		}
		else
		{
			ternary_77520 = -1.0f;
		}
		bi::sprintf (qstr::its_bolt_leaves_from_the_drawn, ternary_77520, E (p)->launchofs);
		t2 = bspeed > 0.0f;
		t5 = F (OFS_RETURN);
		if (QI (t2))
		{
			t6 = qbi::vlen (E (bolt)->origin - groove) < 0.5f;
		}
		t2 = t2 && t6;
		if (QI (t2))
		{
			// (!cvar_hget(cvarh_vr_adgun_crossbow_anim) || p.launchofs != '0 0 0'));
			t6 = !qbi::cvar_hget (G->cvarh_vr_adgun_crossbow_anim);
			if (!QI (t6))
			{
				t7 = qvne (E (p)->launchofs, glm::vec3 (0.0f, 0.0f, 0.0f));
			}
			t6 = t6 || t7;
		}
		qc::VR_ADXbow_Report (Str (QI (t5)), float (t2 && t6));
		// vr_adxb_step = 2;
		G->vr_adxb_step = 2.0f;
		// self.nextthink = time + 1;
		game::self ().set (&qfields::nextthink, G->time + 1.0f);
		// return;
		return;
	}
	// if(vr_adxb_step == 2)
	if (G->vr_adxb_step == 2.0f)
	{
		// hit = 100000 - vr_adgun_test_target.health;
		hit = 100000.0f - E (G->vr_adgun_test_target)->health;
		// VRGetEntWeaponClip(p, cVR_MainHand), hit), hit > 0 && VRGetEntWeaponClip(p, cVR_MainHand) == vr_adxb_clip - 1);
		F (OFS_RETURN) = qc::VRGetEntWeaponClip (Ent (p), G->TRUE_);
		bi::sprintf (qstr::main_hand_fired_bolts_g_g, G->vr_adxb_clip, F (OFS_RETURN), hit);
		t2 = hit > 0.0f;
		t5 = F (OFS_RETURN);
		if (QI (t2))
		{
			F (OFS_RETURN) = qc::VRGetEntWeaponClip (Ent (p), G->TRUE_);
			t6 = F (OFS_RETURN) == (G->vr_adxb_clip - 1.0f);
		}
		qc::VR_ADXbow_Report (Str (QI (t5)), float (t2 && t6));
		// vr_adxb_clip = VRGetEntWeaponClip(p, cVR_MainHand);
		G->vr_adxb_clip = qc::VRGetEntWeaponClip (Ent (p), G->TRUE_);
		// self = p;
		G->self = Ent (p);
		// setHolsterWeapon(QVR_HS_LEFT_HIP_HOLSTER, WID_FIST);
		qc::setHolsterWeapon (game::self (), G->AID_LAVA_NAILS_, 0.0f);
		// setHolsterWeaponModel(QVR_HS_LEFT_HIP_HOLSTER, WeaponIdToModel(WID_FIST, 0));
		I (OFS_RETURN) = qc::WeaponIdToModel (0.0f, 0.0f).id ();
		qc::setHolsterWeaponModel (game::self (), G->AID_LAVA_NAILS_, Str (QI (F (OFS_RETURN))));
		// setHolsterWeaponFlags(QVR_HS_LEFT_HIP_HOLSTER, 0);
		qc::setHolsterWeaponFlags (game::self (), G->AID_LAVA_NAILS_, 0.0f);
		// VRSetEntHolsterWeaponInst(p, QVR_HS_LEFT_HIP_HOLSTER, world);
		qc::VRSetEntHolsterWeaponInst (Ent (p), G->AID_LAVA_NAILS_, G->world);
		// float freeHip = (getHolsterWeapon(QVR_HS_LEFT_HIP_HOLSTER) == WID_FIST);
		freeHip = qc::getHolsterWeapon (game::self (), G->AID_LAVA_NAILS_) == 0.0f;
		// if(freeHip)
		if (freeHip != 0.0f)
		{
			// VRHolsterHandWeapon(p, cVR_MainHand, QVR_HS_LEFT_HIP_HOLSTER);
			qc::VRHolsterHandWeapon (game::self (), Ent (p), G->TRUE_, G->AID_LAVA_NAILS_);
		}
		// float inHolster = getHolsterWeapon(QVR_HS_LEFT_HIP_HOLSTER);
		inHolster = qc::getHolsterWeapon (game::self (), G->AID_LAVA_NAILS_);
		// entity hinst = VRGetEntHolsterWeaponInst(p, QVR_HS_LEFT_HIP_HOLSTER);
		hinst = qc::VRGetEntHolsterWeaponInst (Ent (p), G->AID_LAVA_NAILS_).ofs ();
		// self = was;
		G->self = Ent (was);
		// p.holsterweaponmodel2, hinst ? hinst.wi_clip : -1, VRGetEntWeapon(p, cVR_MainHand)),
		if (hinst)
		{
			ternary_77524 = E (hinst)->wi_clip;
		}
		else
		{
			ternary_77524 = -1.0f;
		}
		t2 = E (p)->weapon;
		// freeHip && inHolster == WID_ADCROSSBOW && p.holsterweaponmodel2 == WeaponIdToModel(WID_ADCROSSBOW, 0) &&
		t6 = bi::sprintf (qstr::holstered_at_the_left_hip_holster,
		                  inHolster,
		                  E (p)->holsterweaponmodel2.bits (),
		                  ternary_77524,
		                  t2 + (E (p)->weapon2 * 0.0f))
		         .bits ();
		t7 = freeHip && (inHolster == 28.0f);
		if (QI (t7))
		{
			t8 = E (p)->holsterweaponmodel2.id ();
			t8 = QI (QCPP_SEQ (t8, qc::WeaponIdToModel (28.0f, 0.0f)));
		}
		t7 = t7 && QF (t8);
		if (QI (t7))
		{
			// hinst.wi_clip == vr_adxb_clip && VRGetEntWeapon(p, cVR_MainHand) == WID_FIST);
			t8 = QI (E (hinst)->wi_clip == G->vr_adxb_clip);
		}
		t7 = t7 && QF (t8);
		if (QI (t7))
		{
			t8 = QI (E (p)->weapon);
			t10 = (QF (t8) + (E (p)->weapon2 * 0.0f)) == 0.0f;
		}
		qc::VR_ADXbow_Report (Str (QI (t6)), float (t7 && t10));
		// self = p;
		G->self = Ent (p);
		// VRSetHandEmpty(p, cVR_OffHand);
		qc::VRSetHandEmpty (Ent (p), G->cVR_OffHand);
		// VRDrawHolsterWeapon(p, cVR_OffHand, QVR_HS_LEFT_HIP_HOLSTER);
		qc::VRDrawHolsterWeapon (game::self (), Ent (p), G->cVR_OffHand, G->AID_LAVA_NAILS_);
		// self = was;
		G->self = Ent (was);
		// VR_ADXbow_Report(sprintf("drawn into the off hand (weapon %g, %g bolts)", VRGetEntWeapon(p, cVR_OffHand),
		t10 = E (p)->weapon2;
		t11 = (E (p)->weapon * 0.0f) + t10;
		// VRGetEntWeaponClip(p, cVR_OffHand)), VRGetEntWeapon(p, cVR_OffHand) == WID_ADCROSSBOW &&
		F (OFS_RETURN) = qc::VRGetEntWeaponClip (Ent (p), G->cVR_OffHand);
		t11 = bi::sprintf (qstr::drawn_into_the_off_hand_weapon, t11, F (OFS_RETURN)).bits ();
		t14 = E (p)->weapon2;
		t15 = QI (((E (p)->weapon * 0.0f) + t14) == 28.0f);
		if (t15)
		{
			// VRGetEntWeaponClip(p, cVR_OffHand) == vr_adxb_clip);
			F (OFS_RETURN) = qc::VRGetEntWeaponClip (Ent (p), G->cVR_OffHand);
			t16 = F (OFS_RETURN) == G->vr_adxb_clip;
		}
		qc::VR_ADXbow_Report (Str (QI (t11)), float (QF (t15) && t16));
		// VR_ADXbow_Target(p, cVR_OffHand);
		qc::VR_ADXbow_Target (Ent (p), G->cVR_OffHand);
		// self = p;
		G->self = Ent (p);
		// VR_EnemyGun_Attack(cVR_OffHand, WID_ADCROSSBOW, 0, &self.attack_finished);
		t11 = QF (QCPP_ADDRESS (G->self, fld::attack_finished, 632239));
		qc::VR_EnemyGun_Attack (G->cVR_OffHand, 28.0f, 0.0f, QI (t11));
		// self = was;
		G->self = Ent (was);
		// vr_adxb_step = 3;
		G->vr_adxb_step = 3.0f;
		// self.nextthink = time + 1;
		game::self ().set (&qfields::nextthink, G->time + 1.0f);
		// return;
		return;
	}
	// hit = 100000 - vr_adgun_test_target.health;
	hit = 100000.0f - E (G->vr_adgun_test_target)->health;
	// VRGetEntWeaponClip(p, cVR_OffHand), hit), hit > 0 && VRGetEntWeaponClip(p, cVR_OffHand) == vr_adxb_clip - 1);
	F (OFS_RETURN) = qc::VRGetEntWeaponClip (Ent (p), G->cVR_OffHand);
	bi::sprintf (qstr::off_hand_fired_bolts_g_g, G->vr_adxb_clip, F (OFS_RETURN), hit);
	t11 = hit > 0.0f;
	t15 = QI (F (OFS_RETURN));
	if (QI (t11))
	{
		F (OFS_RETURN) = qc::VRGetEntWeaponClip (Ent (p), G->cVR_OffHand);
		t16 = F (OFS_RETURN) == (G->vr_adxb_clip - 1.0f);
	}
	qc::VR_ADXbow_Report (Str (t15), float (t11 && t16));
	// VR_ADXbow_Hold(p, cVR_OffHand);
	qc::VR_ADXbow_Hold (Ent (p), G->cVR_OffHand);
	// bprint(sprintf("adxb: crossbow test %s\n", vr_adxb_ok ? "PASS" : "FAIL"));
	if (G->vr_adxb_ok != 0.0f)
	{
		ternary_77525 = qstr::pass.id ();
	}
	else
	{
		ternary_77525 = qstr::fail.id ();
	}
	bi::bprint (bi::sprintf (qstr::adxb_crossbow_test_s_nl, ternary_77525));
	// cvar_set("vr_weapon_grip_mode", ftos(vr_adxb_grip));
	bi::cvar_set (qstr::vr_weapon_grip_mode, Str (QI (bi::ftos (G->vr_adxb_grip).bits ())));
	// remove(vr_adgun_test_target);
	bi::remove (G->vr_adgun_test_target);
	// vr_adgun_test_target = world;
	G->vr_adgun_test_target = G->world;
	// remove(self);
	bi::remove (G->self);
	// };
}

// vr_ad_enemyguns_test.qc:565
void VR_ADFred_Report (Str xWhat, float xOk)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ADFred_Report);
	int ternary;
	// bprint(sprintf("adfred: %s: %s\n", xWhat, xOk ? "PASS" : "FAIL"));
	if (xOk != 0.0f)
	{
		ternary = qstr::pass.id ();
	}
	else
	{
		ternary = qstr::fail.id ();
	}
	bi::bprint (bi::sprintf (qstr::adfred_s_s_nl, xWhat, ternary));
	// vr_adfred_ok = (vr_adfred_ok && xOk);
	G->vr_adfred_ok = G->vr_adfred_ok && xOk;
	// };
}

// vr_ad_enemyguns_test.qc:571
void VR_ADFred_Think ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ADFred_Think);
	float t1 = F (77512); // (read before written on a path: the VM's slot)
	float t2 = F (77513); // (read before written on a path: the VM's slot)
	float t5 = F (86817); // (read before written on a path: the VM's slot)
	float cut, ternary_77507, ternary_77508, t0, t3;
	int p, k, m, ternary, w, t, ternary_77506, ternary_77510;
	// entity p = self.owner;
	p = E (G->self)->owner.ofs ();
	// if(vr_adfred_step == 0)
	if (G->vr_adfred_step == 0.0f)
	{
		// entity k = world;
		k = G->world.ofs ();
		// for(entity m = nextent(world); m; m = nextent(m))
		m = bi::nextent (G->world).ofs ();
		for (;;)
		{
			frame.loop ();
			if (!m)
				break;
			// if(m.ad_classtype == ad_CT_MONFREDDIE && m.health > 0 && (!k || vlen(m.origin - p.origin) < vlen(k.origin - p.origin)))
			t0 = E (m)->ad_classtype == G->ad_CT_MONFREDDIE;
			if (QI (t0))
			{
				t1 = E (m)->health > 0.0f;
			}
			t0 = t0 && t1;
			if (QI (t0))
			{
				t1 = QCPP_ENOT (k);
				if (!QI (t1))
				{
					t2 = qbi::vlen (E (m)->origin - E (p)->origin);
					t2 = t2 < qbi::vlen (E (k)->origin - E (p)->origin);
				}
				t1 = t1 || t2;
			}
			if (t0 && t1)
			{
				// k = m;
				k = m;
			}
			// }
			m = bi::nextent (Ent (m)).ofs ();
		}
		// VR_ADFred_Report("a living Freddie near you", k != world);
		qc::VR_ADFred_Report (qstr::a_living_freddie_near_you, float (k != G->world.ofs ()));
		// if(!k)
		if (!k)
		{
			// remove(self);
			bi::remove (G->self);
			// return;
			return;
		}
		// self.enemy = k;
		game::self ().set (&qfields::enemy, Ent (k));
		// if(vr_adfred_gib)
		if (G->vr_adfred_gib != 0.0f)
		{
			// vr_adfred_drops = vr_adgun_freddie_drops;
			G->vr_adfred_drops = G->vr_adgun_freddie_drops;
			// k.health = 1; // (gibbed whole: far past his gib health)
			Ent (k).set (&qfields::health, 1.0f);
			// T_Damage(k, p, p, 1000);
			qc::T_Damage (Ent (k), Ent (p), Ent (p), 1000.0f);
			// VR_ADFred_Report(sprintf("gibbed whole (health %g, gibbed %g)", k.health, k.ad_gibbed), k.ad_gibbed);
			bi::sprintf (qstr::gibbed_whole_health_g_gibbed_g, E (k)->health, E (k)->ad_gibbed);
			qc::VR_ADFred_Report (Str (QI (F (OFS_RETURN))), E (k)->ad_gibbed);
			// VR_ADFred_Report(sprintf("a super nailgun dropped (%g)", vr_adgun_freddie_drops - vr_adfred_drops),
			bi::sprintf (qstr::a_super_nailgun_dropped_g, G->vr_adgun_freddie_drops - G->vr_adfred_drops);
			// vr_adgun_freddie_drops == vr_adfred_drops + 1);
			qc::VR_ADFred_Report (Str (QI (F (OFS_RETURN))),
			                      float (G->vr_adgun_freddie_drops == (G->vr_adfred_drops + 1.0f)));
			// vr_adfred_step = 2;
			G->vr_adfred_step = 2.0f;
			// self.nextthink = time + 1.5; // (the drop lands)
			game::self ().set (&qfields::nextthink, G->time + 1.5f);
			// return;
			return;
		}
		// k.health = 1; // (killed, not gibbed: a body to cut)
		Ent (k).set (&qfields::health, 1.0f);
		// T_Damage(k, p, p, 5);
		qc::T_Damage (Ent (k), Ent (p), Ent (p), 5.0f);
		// VR_ADFred_Report(sprintf("killed (health %g)", k.health), k.health <= 0);
		bi::sprintf (qstr::killed_health_g, E (k)->health);
		qc::VR_ADFred_Report (Str (QI (F (OFS_RETURN))), float (E (k)->health <= 0.0f));
		// vr_adfred_step = 1;
		G->vr_adfred_step = 1.0f;
		// self.nextthink = time + 0.3;
		game::self ().set (&qfields::nextthink, G->time + 0.300000012f);
		// return;
		return;
	}
	// if(vr_adfred_step == 1)
	if (G->vr_adfred_step == 1.0f)
	{
		// vr_adfred_drops = vr_adgun_freddie_drops;
		G->vr_adfred_drops = G->vr_adgun_freddie_drops;
		// vr_limb_last = world;
		G->vr_limb_last = G->world;
		// float cut = VR_Limb_Cut(self.enemy, p, '0 -200 100', QVR_DECAP_SWING, VR_AD_FREDDIE_GUNBONE, FALSE);
		cut = qc::VR_Limb_Cut (Ent (QI (E (G->self)->enemy.bits ())),
		                       Ent (p),
		                       glm::vec3 (0.0f, -200.0f, 100.0f),
		                       G->TRUE_,
		                       G->QVR_HS_RIGHT_SHOULDER_HOLSTER_,
		                       G->cVR_OffHand);
		// vr_limb_last ? vr_limb_last.model : "no piece"), cut);
		if (G->vr_limb_last)
		{
			ternary = E (G->vr_limb_last)->model.id ();
		}
		else
		{
			ternary = qstr::no_piece.id ();
		}
		qc::VR_ADFred_Report (Str (QI (bi::sprintf (qstr::his_gun_arm_bone_g_cut, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, ternary)
		                                   .bits ())),
		                      cut);
		// VR_ADFred_Report(sprintf("a super nailgun dropped (%g)", vr_adgun_freddie_drops - vr_adfred_drops),
		bi::sprintf (qstr::a_super_nailgun_dropped_g, G->vr_adgun_freddie_drops - G->vr_adfred_drops);
		// vr_adgun_freddie_drops == vr_adfred_drops + 1);
		qc::VR_ADFred_Report (Str (QI (F (OFS_RETURN))), float (G->vr_adgun_freddie_drops == (G->vr_adfred_drops + 1.0f)));
		// vr_adfred_step = 2;
		G->vr_adfred_step = 2.0f;
		// self.nextthink = time + 1.5; // (the drop lands)
		game::self ().set (&qfields::nextthink, G->time + 1.5f);
		// return;
		return;
	}
	// entity w = world;
	w = G->world.ofs ();
	// for(entity t = find(world, classname, "thrown_weapon"); t; t = find(t, classname, "thrown_weapon"))
	t = bi::find (G->world, fld::classname, qstr::thrown_weapon).ofs ();
	for (;;)
	{
		frame.loop ();
		if (!t)
			break;
		// if(t.weapon == WID_SUPER_NAILGUN)
		if (E (t)->weapon == 7.0f)
		{
			// w = t;
			w = t;
		}
		// }
		t = bi::find (Ent (t), fld::classname, qstr::thrown_weapon).ofs ();
	}
	// VR_ADFred_Report(sprintf("it lies (%s, %g in it, %.0f from his body)", w ? w.model : "none", w ? w.weaponinst.wi_clip : 0,
	if (w)
	{
		ternary_77506 = E (w)->model.id ();
	}
	else
	{
		ternary_77506 = qstr::none.id ();
	}
	if (w)
	{
		ternary_77507 = E (E (w)->weaponinst)->wi_clip;
	}
	else
	{
		ternary_77507 = 0.0f;
		// w ? vlen(w.origin - self.enemy.origin) : -1),
	}
	if (w)
	{
		t0 = qbi::vlen (E (w)->origin - E (E (G->self)->enemy)->origin);
		ternary_77508 = t0;
	}
	else
	{
		ternary_77508 = -1.0f;
	}
	bi::sprintf (qstr::it_lies_s_g_in_it, ternary_77506, ternary_77507, ternary_77508);
	// w != world && w.modelindex > 0 && w.weaponinst.wi_clip == WeaponIdToBaseClipSize(WID_SUPER_NAILGUN));
	t0 = w != G->world.ofs ();
	t1 = F (OFS_RETURN);
	if (QI (t0))
	{
		t2 = E (w)->modelindex > 0.0f;
	}
	t0 = t0 && t2;
	if (QI (t0))
	{
		t2 = E (E (w)->weaponinst)->wi_clip;
		t2 = t2 == qc::WeaponIdToBaseClipSize (7.0f);
	}
	qc::VR_ADFred_Report (Str (QI (t1)), float (t0 && t2));
	// if(w)
	if (w)
	{
		// VR_ADWeapons_Take(p, w);
		qc::VR_ADWeapons_Take (Ent (p), Ent (w));
		// VR_ADFred_Report(sprintf("taken into the main hand (weapon %g)", VRGetEntWeapon(p, cVR_MainHand)),
		t0 = E (p)->weapon;
		// VRGetEntWeapon(p, cVR_MainHand) == WID_SUPER_NAILGUN);
		t2 = bi::sprintf (qstr::taken_into_the_main_hand_weapon_2, t0 + (E (p)->weapon2 * 0.0f)).bits ();
		t3 = E (p)->weapon;
		t5 = (t3 + (E (p)->weapon2 * 0.0f)) == 7.0f;
		qc::VR_ADFred_Report (Str (QI (t2)), t5);
	}
	// if(!vr_adfred_gib && self.enemy.ad_classtype == ad_CT_MONFREDDIE && !self.enemy.ad_gibbed)
	t2 = !G->vr_adfred_gib;
	if (QI (t2))
	{
		t5 = E (E (G->self)->enemy)->ad_classtype == G->ad_CT_MONFREDDIE;
	}
	t2 = t2 && t5;
	if (QI (t2))
	{
		t5 = !E (E (G->self)->enemy)->ad_gibbed;
	}
	if (t2 && t5)
	{
		// vr_adfred_drops = vr_adgun_freddie_drops;
		G->vr_adfred_drops = G->vr_adgun_freddie_drops;
		// entity os = self;
		// self = self.enemy;
		{
			const SelfScope selfScope (E (G->self)->enemy);
			// ad_monster_ThrowGib();
			qc::ad_monster_ThrowGib ();
			// self = os;
		}
		// vr_adgun_freddie_drops - vr_adfred_drops), self.enemy.ad_gibbed && vr_adgun_freddie_drops == vr_adfred_drops);
		bi::sprintf (qstr::his_body_gibbed_after_the_cut, G->vr_adgun_freddie_drops - G->vr_adfred_drops);
		t2 = E (E (G->self)->enemy)->ad_gibbed;
		qc::VR_ADFred_Report (Str (QI (F (OFS_RETURN))), float (t2 && (G->vr_adgun_freddie_drops == G->vr_adfred_drops)));
	}
	// bprint(sprintf("adfred: Freddie's super nailgun test %s\n", vr_adfred_ok ? "PASS" : "FAIL"));
	if (G->vr_adfred_ok != 0.0f)
	{
		ternary_77510 = qstr::pass.id ();
	}
	else
	{
		ternary_77510 = qstr::fail.id ();
	}
	bi::bprint (bi::sprintf (qstr::adfred_freddie_s_super_nailgun_test, ternary_77510));
	// remove(self);
	bi::remove (G->self);
	// };
}

// vr_ad_enemyguns_test.qc:663
Ent AD_FuelTank_Nearest (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_FuelTank_Nearest);
	float t2 = F (77504); // (read before written on a path: the VM's slot)
	float t0;
	int best, t;
	bool t1;
	// entity best = world;
	best = G->world.ofs ();
	// for(entity t = find(world, classname, "thrown_weapon"); t; t = find(t, classname, "thrown_weapon"))
	t = bi::find (G->world, fld::classname, qstr::thrown_weapon).ofs ();
	for (;;)
	{
		frame.loop ();
		if (!t)
			break;
		// if(VR_FuelTank_Fuelled(t.weapon) && (!best || vlen(t.origin - p.origin) < vlen(best.origin - p.origin)))
		t0 = qc::VR_FuelTank_Fuelled (E (t)->weapon);
		t1 = t0 != 0.0f;
		if (t1)
		{
			t1 = QCPP_ENOT (best);
			if (!t1)
			{
				t2 = qbi::vlen (E (t)->origin - E (p)->origin);
				t2 = t2 < qbi::vlen (E (best)->origin - E (p)->origin);
			}
			t1 = t1 || t2;
		}
		if (t0 && t1)
		{
			// best = t;
			best = t;
		}
		// }
		t = bi::find (Ent (t), fld::classname, qstr::thrown_weapon).ofs ();
	}
	// return best;
	return Ent (best);
}

// vr_ad_enemyguns_test.qc:676
void AD_FuelTankTest (float request, Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_FuelTankTest);
	float tanks, guns, paired, orphans, bare, gw, ternary, hand, ternary_77512, dh, ternary_77515, dw, bursts,
	    ternary_77530, ternary_77532, t0, t1, t8, t9;
	int was, e, g_, ternary_77513, ternary_77517, n, ternary_77519, ternary_77520, ct, ternary_77522, k, m,
	    ternary_77525, ternary_77526, bg, bt, sg, ternary_77533;
	// entity was = self;
	was = G->self.ofs ();
	// if(request == 150)
	if (request == 150.0f)
	{
		// float tanks = 0, guns = 0, paired = 0, orphans = 0, bare = 0;
		tanks = 0.0f;
		guns = 0.0f;
		paired = 0.0f;
		orphans = 0.0f;
		bare = 0.0f;
		// for(entity e = nextent(world); e; e = nextent(e))
		e = bi::nextent (G->world).ofs ();
		for (;;)
		{
			frame.loop ();
			if (!e)
				break;
			// if(e.classname == "vr_fueltank")
			if (QCPP_SEQ (E (e)->classname, qstr::vr_fueltank))
			{
				// tanks++;
				tanks = tanks + 1.0f;
				// entity g = VR_FuelTank_Gun(e);
				g_ = qc::VR_FuelTank_Gun (Ent (e)).ofs ();
				// if(g)
				if (g_)
				{
					// paired++;
					paired = paired + 1.0f;
					// e.origin, vlen(e.origin - g.origin) / VRMetersToUnits()));
					t0 = qbi::vlen (E (e)->origin - E (g_)->origin);
					t0 = t0 / qc::VRMetersToUnits ();
					bi::bprint (bi::sprintf (qstr::fueltank_gun_s_at_v_tank,
					                         E (g_)->netname.bits (),
					                         E (g_)->origin,
					                         E (e)->model.bits (),
					                         E (e)->origin,
					                         t0));
					// else
					// orphans++;
				}
				else
				{
					orphans = orphans + 1.0f;
					// else if(e.classname == "thrown_weapon" && VR_FuelTank_Fuelled(e.weapon))
				}
			}
			else
			{
				t0 = QCPP_SEQ (E (e)->classname, qstr::thrown_weapon);
				if (QI (t0))
				{
					F (OFS_RETURN) = qc::VR_FuelTank_Fuelled (E (e)->weapon);
				}
				if (t0 && F (OFS_RETURN))
				{
					// guns++;
					guns = guns + 1.0f;
					// bare += !VR_FuelTank_Of(e);
					t0 = QCPP_ENOT (qc::VR_FuelTank_Of (Ent (e)));
					bare = bare + t0;
				}
				// }
			}
			e = bi::nextent (Ent (e)).ofs ();
		}
		// "%g made\n", tanks, guns, paired, orphans, bare, vr_fueltank_made));
		bi::bprint (
		    bi::sprintf (qstr::fueltank_g_tanks_g_fuelled_guns, tanks, guns, paired, orphans, bare, G->vr_fueltank_made));
		// bprint(sprintf("fueltank: hands %g %g, holsters %g %g\n", p.weapon, p.weapon2, p.holsterweapon0, p.holsterweapon2));
		bi::bprint (bi::sprintf (qstr::fueltank_hands_g_g_holsters_g,
		                         E (p)->weapon,
		                         E (p)->weapon2,
		                         E (p)->holsterweapon0,
		                         E (p)->holsterweapon2));
		// return;
		return;
	}
	// if(request == 151 || request == 152)
	if ((request == 151.0f) || (request == 152.0f))
	{
		// float gw = request == 151 ? WID_ADPYRO : WID_ADFUMIGATOR;
		if (request == 151.0f)
		{
			ternary = 26.0f;
		}
		else
		{
			ternary = 27.0f;
		}
		gw = ternary;
		// float hand = request == 151 ? cVR_MainHand : cVR_OffHand;
		if (request == 151.0f)
		{
			ternary_77512 = G->TRUE_;
		}
		else
		{
			ternary_77512 = G->cVR_OffHand;
		}
		hand = ternary_77512;
		// self = p;
		G->self = p;
		// VR_ADGun_Ensure(gw);
		qc::VR_ADGun_Ensure (gw);
		// VR_WeaponUtil_EntAddWeapon(self, gw);
		qc::VR_WeaponUtil_EntAddWeapon (G->self, gw);
		// VRGiveEntWeapon(self, hand, gw, 0, WeaponIdToBaseClipSize(gw));
		F (OFS_RETURN) = qc::WeaponIdToBaseClipSize (gw);
		qc::VRGiveEntWeapon (G->self, hand, gw, 0.0f, F (OFS_RETURN));
		// W_SetCurrentAmmoFor(hand);
		qc::W_SetCurrentAmmoFor (game::self (), hand);
		// self = was;
		G->self = Ent (was);
		// bprint(sprintf("fueltank: %s in the %s hand\n", VR_ADGun_Name(gw), request == 151 ? "main" : "off"));
		I (OFS_RETURN) = qc::VR_ADGun_Name (gw).id ();
		t1 = F (OFS_RETURN);
		if (request == 151.0f)
		{
			ternary_77513 = qstr::main.id ();
		}
		else
		{
			ternary_77513 = qstr::off.id ();
		}
		bi::bprint (bi::sprintf (qstr::fueltank_s_in_the_s_hand, t1, ternary_77513));
		// return;
		return;
	}
	// if(request == 153 || request == 154)
	if ((request == 153.0f) || (request == 154.0f))
	{
		// float dh = request == 153 ? cVR_MainHand : cVR_OffHand;
		if (request == 153.0f)
		{
			ternary_77515 = G->TRUE_;
		}
		else
		{
			ternary_77515 = G->cVR_OffHand;
		}
		dh = ternary_77515;
		// float dw = VRGetEntWeapon(p, dh);
		dw = (E (p)->weapon * (dh != G->cVR_OffHand)) + (E (p)->weapon2 * (dh == G->cVR_OffHand));
		// self = p;
		G->self = p;
		// DropWeaponInHand(p, dh, dw, VRGetEntWeaponFlags(p, dh));
		qc::DropWeaponInHand (game::self (),
		                      p,
		                      dh,
		                      dw,
		                      (E (p)->weaponflags * (dh != G->cVR_OffHand)) +
		                          (E (p)->weaponflags2 * (dh == G->cVR_OffHand)));
		// self = was;
		G->self = Ent (was);
		// bprint(sprintf("fueltank: dropped %s from the %s hand\n", WeaponIdToWeaponName(dw), request == 153 ? "main" : "off"));
		I (OFS_RETURN) = qc::WeaponIdToWeaponName (dw).id ();
		t9 = F (OFS_RETURN);
		if (request == 153.0f)
		{
			ternary_77517 = qstr::main.id ();
		}
		else
		{
			ternary_77517 = qstr::off.id ();
		}
		bi::bprint (bi::sprintf (qstr::fueltank_dropped_s_from_the_s, t9, ternary_77517));
		// return;
		return;
	}
	// if(request == 155 || request == 157)
	if ((request == 155.0f) || (request == 157.0f))
	{
		// entity n = AD_FuelTank_Nearest(p);
		n = qc::AD_FuelTank_Nearest (p).ofs ();
		// if(!n)
		if (!n)
		{
			// bprint("fueltank: no fuelled gun lying about\n");
			bi::bprint (qstr::fueltank_no_fuelled_gun_lying_about);
			// return;
			return;
		}
		// bprint(sprintf("fueltank: %s at %v (its tank %s) %s\n", n.netname, n.origin, VR_FuelTank_Of(n) ? "there" : "none",
		t8 = qc::VR_FuelTank_Of (Ent (n)).bits ();
		if (QI (t8))
		{
			ternary_77519 = qstr::there.id ();
		}
		else
		{
			ternary_77519 = qstr::none.id ();
			// request == 155 ? "taken" : "removed"));
		}
		if (request == 155.0f)
		{
			ternary_77520 = qstr::taken.id ();
		}
		else
		{
			ternary_77520 = qstr::removed.id ();
		}
		bi::bprint (
		    bi::sprintf (qstr::fueltank_s_at_v_its_tank, E (n)->netname.bits (), E (n)->origin, ternary_77519, ternary_77520));
		// if(request == 155)
		if (request == 155.0f)
		{
			// VR_ADWeapons_Take(p, n);
			qc::VR_ADWeapons_Take (p, Ent (n));
			// return;
			return;
		}
		// remove(n);
		bi::remove (Ent (n));
		// return;
		return;
	}
	// if(request == 156)
	if (request == 156.0f)
	{
		// VR_ADGun_Ensure(WID_ADFUMIGATOR);
		qc::VR_ADGun_Ensure (27.0f);
		// VR_ADGun_Ensure(WID_ADPYRO);
		qc::VR_ADGun_Ensure (26.0f);
		// p.holsterweapon0 = WID_ADFUMIGATOR;
		p.set (&qfields::holsterweapon0, 27.0f);
		// p.holsterweaponflags0 = 0;
		p.set (&qfields::holsterweaponflags0, 0.0f);
		// p.holsterweaponinst0 = WeaponInst_Carried(WID_ADFUMIGATOR, WeaponIdToBaseClipSize(WID_ADFUMIGATOR), 0);
		F (OFS_RETURN) = qc::WeaponIdToBaseClipSize (27.0f);
		I (OFS_RETURN) = qc::WeaponInst_Carried (27.0f, F (OFS_RETURN), 0.0f).ofs ();
		p.set (&qfields::holsterweaponinst0, Ent (I (OFS_RETURN)));
		// p.holsterweaponmodel0 = WeaponIdToModel(WID_ADFUMIGATOR, 0);
		I (OFS_RETURN) = qc::WeaponIdToModel (27.0f, 0.0f).id ();
		p.set (&qfields::holsterweaponmodel0, game::Str (I (OFS_RETURN)));
		// p.holsterweapon2 = WID_ADPYRO;
		p.set (&qfields::holsterweapon2, 26.0f);
		// p.holsterweaponflags2 = 0;
		p.set (&qfields::holsterweaponflags2, 0.0f);
		// p.holsterweaponinst2 = WeaponInst_Carried(WID_ADPYRO, WeaponIdToBaseClipSize(WID_ADPYRO), 0);
		F (OFS_RETURN) = qc::WeaponIdToBaseClipSize (26.0f);
		I (OFS_RETURN) = qc::WeaponInst_Carried (26.0f, F (OFS_RETURN), 0.0f).ofs ();
		p.set (&qfields::holsterweaponinst2, Ent (I (OFS_RETURN)));
		// p.holsterweaponmodel2 = WeaponIdToModel(WID_ADPYRO, 0);
		I (OFS_RETURN) = qc::WeaponIdToModel (26.0f, 0.0f).id ();
		p.set (&qfields::holsterweaponmodel2, game::Str (I (OFS_RETURN)));
		// bprint("fueltank: the sprayer in holster 0, the flamethrower in holster 2\n");
		bi::bprint (qstr::fueltank_the_sprayer_in_holster_0);
		// return;
		return;
	}
	// if(request == 160)
	if (request == 160.0f)
	{
		// entity ct = VR_FuelTank_Of(AD_FuelTank_Nearest(p));
		ct = qc::VR_FuelTank_Of (Ent (QI (qc::AD_FuelTank_Nearest (p).bits ()))).ofs ();
		// if(ct)
		if (ct)
		{
			// VR_Carry_Start(p, cVR_MainHand, ct);
			qc::VR_Carry_Start (p, G->TRUE_, Ent (ct));
		}
		// bprint(sprintf("fueltank: tank %s, carried by %s\n", ct ? "there" : "none", ct.carry_player.classname));
		if (ct)
		{
			ternary_77522 = qstr::there.id ();
		}
		else
		{
			ternary_77522 = qstr::none.id ();
		}
		bi::bprint (
		    bi::sprintf (qstr::fueltank_tank_s_carried_by_s, ternary_77522, E (E (ct)->carry_player)->classname.bits ()));
		// return;
		return;
	}
	// if(request == 159)
	if (request == 159.0f)
	{
		// entity k = AD_FuelTank_Nearest(p);
		k = qc::AD_FuelTank_Nearest (p).ofs ();
		// if(k)
		if (k)
		{
			// makevectors(p.angles_y * '0 1 0');
			bi::makevectors (E (p)->angles.y * glm::vec3 (0.0f, 1.0f, 0.0f));
			// k.velocity = v_right * 700 + '0 0 250';
			Ent (k).set (&qfields::velocity, (G->v_right * 700.0f) + glm::vec3 (0.0f, 0.0f, 250.0f));
			// bprint(sprintf("fueltank: %s kicked from %v\n", k.netname, k.origin));
			bi::bprint (bi::sprintf (qstr::fueltank_s_kicked_from_v_nl, E (k)->netname.bits (), E (k)->origin));
		}
		// return;
		return;
	}
	// if(request == 158)
	if (request == 158.0f)
	{
		// entity m = VR_ADWeapons_Make(p, 319, 64);
		m = qc::VR_ADWeapons_Make (p, 319.0f, 64.0f).ofs ();
		// bprint(sprintf("fueltank: made %s, its tank %s\n", m ? m.netname : "nothing", VR_FuelTank_Of(m) ? "there" : "none"));
		if (m)
		{
			ternary_77525 = E (m)->netname.id ();
		}
		else
		{
			ternary_77525 = qstr::nothing.id ();
		}
		t8 = qc::VR_FuelTank_Of (Ent (m)).bits ();
		if (QI (t8))
		{
			ternary_77526 = qstr::there.id ();
		}
		else
		{
			ternary_77526 = qstr::none.id ();
		}
		bi::bprint (bi::sprintf (qstr::fueltank_made_s_its_tank_s, ternary_77525, ternary_77526));
		// return;
		return;
	}
	// if(request == 161 || request == 162)
	if ((request == 161.0f) || (request == 162.0f))
	{
		// entity bg = AD_FuelTank_Nearest(p);
		bg = qc::AD_FuelTank_Nearest (p).ofs ();
		// entity bt = VR_FuelTank_Of(bg);
		bt = qc::VR_FuelTank_Of (Ent (bg)).ofs ();
		// if(!bt)
		if (!bt)
		{
			// bprint("fueltank: no tank to shoot\n");
			bi::bprint (qstr::fueltank_no_tank_to_shoot_nl);
			// return;
			return;
		}
		// if(request == 162 && bg.weaponinst)
		if ((request == 162.0f) && E (bg)->weaponinst.bits ())
		{
			// bg.weaponinst.wi_clip = floor(WeaponIdToBaseClipSize(bg.weapon) * clamp(cvar_hget(cvarh_temp1), 0, 1));
			t8 = E (bg)->weaponinst.bits ();
			F (OFS_RETURN) = qc::WeaponIdToBaseClipSize (E (bg)->weapon);
			t9 = F (OFS_RETURN);
			F (OFS_RETURN) = qbi::floor (t9 * qc::clamp (qbi::cvar_hget (G->cvarh_temp1), 0.0f, 1.0f));
			Ent (QI (t8)).set (&qfields::wi_clip, F (OFS_RETURN));
		}
		// float bursts = vr_fueltank_bursts;
		bursts = G->vr_fueltank_bursts;
		// T_Damage(bt, p, p, request == 161 ? 10 : 1000);
		if (request == 161.0f)
		{
			ternary_77530 = 10.0f;
		}
		else
		{
			ternary_77530 = 1000.0f;
		}
		qc::T_Damage (Ent (bt), p, p, ternary_77530);
		// vr_fueltank_bursts - bursts, vr_fueltank_burst_hit, bg.weaponinst.wi_clip));
		bi::bprint (bi::sprintf (qstr::fueltank_shot_s_s_tank_health,
		                         E (bg)->netname.bits (),
		                         E (bt)->health,
		                         G->vr_fueltank_bursts - bursts,
		                         G->vr_fueltank_burst_hit,
		                         E (E (bg)->weaponinst)->wi_clip));
		// return;
		return;
	}
	// if(request == 164)
	if (request == 164.0f)
	{
		// self = p;
		G->self = p;
		// VR_ADGun_Ensure(WID_ADPYRO);
		qc::VR_ADGun_Ensure (26.0f);
		// VR_WeaponUtil_EntAddWeapon(self, WID_ADPYRO);
		qc::VR_WeaponUtil_EntAddWeapon (G->self, 26.0f);
		// VRGiveEntWeapon(self, cVR_MainHand, WID_ADPYRO, QVR_WPNFLAG_TANK_BURST, 0);
		qc::VRGiveEntWeapon (G->self, G->TRUE_, 26.0f, G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_, 0.0f);
		// W_SetCurrentAmmoFor(cVR_MainHand);
		qc::W_SetCurrentAmmoFor (game::self (), G->TRUE_);
		// self = was;
		G->self = Ent (was);
		// bprint(sprintf("fueltank: a burst flamethrower in the main hand (flags %g)\n", p.weaponflags));
		bi::bprint (bi::sprintf (qstr::fueltank_a_burst_flamethrower_in_the, E (p)->weaponflags));
		// return;
		return;
	}
	// if(request == 163)
	if (request == 163.0f)
	{
		// entity sg = AD_FuelTank_Nearest(p);
		sg = qc::AD_FuelTank_Nearest (p).ofs ();
		// if(!sg)
		if (!sg)
		{
			// p.weapon, p.weaponflags, VRGetEntWeaponClip(p, cVR_MainHand), p.weapon2, p.weaponflags2,
			F (OFS_RETURN) = qc::VRGetEntWeaponClip (p, G->TRUE_);
			// VRGetEntWeaponClip(p, cVR_OffHand)));
			t8 = F (OFS_RETURN);
			F (OFS_RETURN) = qc::VRGetEntWeaponClip (p, G->cVR_OffHand);
			bi::bprint (bi::sprintf (qstr::fueltank_no_fuelled_gun_lying_about_2,
			                         E (p)->weapon,
			                         E (p)->weaponflags,
			                         t8,
			                         E (p)->weapon2,
			                         E (p)->weaponflags2,
			                         F (OFS_RETURN)));
			// return;
			return;
		}
		// (sg.weaponflags & QVR_WPNFLAG_TANK_BURST) ? 1 : 0, sg.vr_depleted, sg.weaponinst.wi_clip));
		if ((float)((int)E (sg)->weaponflags & (int)G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_) != 0.0f)
		{
			ternary_77532 = 1.0f;
		}
		else
		{
			ternary_77532 = 0.0f;
		}
		bi::bprint (bi::sprintf (qstr::fueltank_s_at_v_burst_g,
		                         E (sg)->netname.bits (),
		                         E (sg)->origin,
		                         ternary_77532,
		                         E (sg)->vr_depleted,
		                         E (E (sg)->weaponinst)->wi_clip));
		// bprint(sprintf("tank %s, force grab skips %g, bursts %g\n", VR_FuelTank_Of(sg) ? "there" : "none",
		t8 = qc::VR_FuelTank_Of (Ent (sg)).bits ();
		if (QI (t8))
		{
			ternary_77533 = qstr::there.id ();
		}
		else
		{
			ternary_77533 = qstr::none.id ();
			// VR_EnemyGun_DepletedSkipped(sg), vr_fueltank_bursts));
		}
		F (OFS_RETURN) = qc::VR_EnemyGun_DepletedSkipped (Ent (sg));
		bi::bprint (bi::sprintf (qstr::tank_s_force_grab_skips_g, ternary_77533, F (OFS_RETURN), G->vr_fueltank_bursts));
		// VRGetEntWeaponClip(p, cVR_MainHand), p.weapon2, p.weaponflags2, VRGetEntWeaponClip(p, cVR_OffHand)));
		F (OFS_RETURN) = qc::VRGetEntWeaponClip (p, G->TRUE_);
		t8 = F (OFS_RETURN);
		F (OFS_RETURN) = qc::VRGetEntWeaponClip (p, G->cVR_OffHand);
		bi::bprint (bi::sprintf (qstr::fueltank_hands_g_flags_g_clip,
		                         E (p)->weapon,
		                         E (p)->weaponflags,
		                         t8,
		                         E (p)->weapon2,
		                         E (p)->weaponflags2,
		                         F (OFS_RETURN)));
		// return;
		return;
	}
	// };
}

// vr_ad_enemyguns_test.qc:865
Ent AD_TankField_Nearest (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_TankField_Nearest);
	float t1 = F (77503); // (read before written on a path: the VM's slot)
	float t2 = F (77504); // (read before written on a path: the VM's slot)
	float t0;
	int best, f;
	// entity best = world;
	best = G->world.ofs ();
	// for(entity f = find(world, classname, "vr_tankfield"); f; f = find(f, classname, "vr_tankfield"))
	f = bi::find (G->world, fld::classname, qstr::vr_tankfield).ofs ();
	for (;;)
	{
		frame.loop ();
		if (!f)
			break;
		// if(f.vr_tf_end > time && (!best || vlen(f.origin - p.origin) < vlen(best.origin - p.origin)))
		t0 = E (f)->vr_tf_end > G->time;
		if (QI (t0))
		{
			t1 = QCPP_ENOT (best);
			if (!QI (t1))
			{
				t2 = qbi::vlen (E (f)->origin - E (p)->origin);
				t2 = t2 < qbi::vlen (E (best)->origin - E (p)->origin);
			}
			t1 = t1 || t2;
		}
		if (t0 && t1)
		{
			// best = f;
			best = f;
		}
		// }
		f = bi::find (Ent (f), fld::classname, qstr::vr_tankfield).ofs ();
	}
	// return best;
	return Ent (best);
}

// vr_ad_enemyguns_test.qc:878
void AD_TankField_PrintMon (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_TankField_PrintMon);
	float burning, poisoned, ternary, ternary_77503, ternary_77504;
	int t1 = I (86825); // (read before written on a path: the VM's slot)
	int t0;
	// if(!e)
	if (!e)
	{
		// return;
		return;
	}
	// float burning = (e.burn_fire != world && e.burn_fire.enemy == e);
	t0 = QI (E (e)->burn_fire != G->world);
	if (t0)
	{
		t1 = QI (E (E (e)->burn_fire)->enemy == e);
	}
	burning = QF (t0) && QF (t1);
	// float poisoned = (e.vr_adpoison != world && e.vr_adpoison.enemy == e);
	t0 = QI (E (e)->vr_adpoison != G->world);
	if (t0)
	{
		t1 = QI (E (E (e)->vr_adpoison)->enemy == e);
	}
	poisoned = QF (t0) && QF (t1);
	// burning ? e.burn_fire.burn_end - time : 0));
	if (burning != 0.0f)
	{
		ternary = E (E (e)->burn_fire)->burn_end - G->time;
	}
	else
	{
		ternary = 0.0f;
	}
	bi::bprint (
	    bi::sprintf (qstr::tankfield_s_at_v_health_g, E (e)->classname.bits (), E (e)->origin, E (e)->health, burning, ternary));
	// bprint(sprintf("poisoned %g (%.1f/s, %.1f s more)\n", poisoned, poisoned ? e.vr_adpoison.dmg : 0,
	if (poisoned != 0.0f)
	{
		ternary_77503 = E (E (e)->vr_adpoison)->dmg;
	}
	else
	{
		ternary_77503 = 0.0f;
		// poisoned ? e.vr_adpoison.attack_finished - time : 0));
	}
	if (poisoned != 0.0f)
	{
		ternary_77504 = E (E (e)->vr_adpoison)->attack_finished - G->time;
	}
	else
	{
		ternary_77504 = 0.0f;
	}
	bi::bprint (bi::sprintf (qstr::poisoned_g_1f_s_1f_s, poisoned, ternary_77503, ternary_77504));
	// };
}

// vr_ad_enemyguns_test.qc:892
void AD_TankFieldTest (float request, Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_TankFieldTest);
	float t2 = F (77534); // (read before written on a path: the VM's slot)
	float n, flames, blood, ternary_77513, bursts, hp, firing, ends, on, t0, t1;
	int f, ternary, ternary_77504, fm, nf, was, ht, e, w, t, m, ternary_77522, ternary_77525, ternary_77526, fg, g_;
	glm::vec3 d, eye;
	// if(request == 175)
	if (request == 175.0f)
	{
		// float n = 0;
		n = 0.0f;
		// for(entity f = find(world, classname, "vr_tankfield"); f; f = find(f, classname, "vr_tankfield"))
		f = bi::find (G->world, fld::classname, qstr::vr_tankfield).ofs ();
		for (;;)
		{
			frame.loop ();
			if (!f)
				break;
			// n++;
			n = n + 1.0f;
			// bprint(sprintf("tankfield: %s at %v: %.1f s left of %.1f, reach %.0f, ", f.vr_tf_kind == 1 ? "fire" : "poison",
			if (E (f)->vr_tf_kind == 1.0f)
			{
				ternary = qstr::fire.id ();
			}
			else
			{
				ternary = qstr::poison.id ();
				// f.origin, f.vr_tf_end - time, f.vr_tf_end - f.vr_tf_start, f.vr_tf_radius));
			}
			bi::bprint (bi::sprintf (qstr::tankfield_s_at_v_1f_s,
			                         ternary,
			                         E (f)->origin,
			                         E (f)->vr_tf_end - G->time,
			                         E (f)->vr_tf_end - E (f)->vr_tf_start,
			                         E (f)->vr_tf_radius));
			// bprint(sprintf("strength %.2f, loop step %g, whoosh %s\n", VR_TankField_Strength(f), f.vr_tf_level,
			// f.vr_tf_hush ? "on" : "off"));
			t1 = qc::VR_TankField_Strength (Ent (f));
			if (E (f)->vr_tf_hush != 0.0f)
			{
				ternary_77504 = qstr::on.id ();
			}
			else
			{
				ternary_77504 = qstr::off.id ();
			}
			bi::bprint (bi::sprintf (qstr::strength_2f_loop_step_g_whoosh, t1, E (f)->vr_tf_level, ternary_77504));
			// }
			f = bi::find (Ent (f), fld::classname, qstr::vr_tankfield).ofs ();
		}
		// n, vr_tankfield_made, vr_tankfield_hits, vr_tankfield_loops, vr_tankfield_whoosh));
		bi::bprint (bi::sprintf (qstr::tankfield_time_2f_g_fields_g,
		                         G->time,
		                         n,
		                         G->vr_tankfield_made,
		                         G->vr_tankfield_hits,
		                         G->vr_tankfield_loops,
		                         G->vr_tankfield_whoosh));
		// float flames = 0;
		flames = 0.0f;
		// for(entity fm = find(world, classname, "vr_tankflame"); fm; fm = find(fm, classname, "vr_tankflame"))
		fm = bi::find (G->world, fld::classname, qstr::vr_tankflame).ofs ();
		for (;;)
		{
			frame.loop ();
			if (!fm)
				break;
			// flames++;
			flames = flames + 1.0f;
			// }
			fm = bi::find (Ent (fm), fld::classname, qstr::vr_tankflame).ofs ();
		}
		// vr_tankflame_made, flames));
		bi::bprint (bi::sprintf (qstr::bursts_g_worn_tanks_made_g,
		                         G->vr_fueltank_bursts,
		                         G->vr_fueltank_worn_made,
		                         G->vr_tankflame_made,
		                         flames));
		// bprint(sprintf("monsters' streams ended %g (on death or a drop %g); ", vr_ag_stream_ends, vr_ag_stream_ends_gone));
		bi::bprint (bi::sprintf (qstr::monsters_streams_ended_g_on_death, G->vr_ag_stream_ends, G->vr_ag_stream_ends_gone));
		// vr_tankfield_fx_cloud));
		bi::bprint (bi::sprintf (qstr::fields_effects_sent_fire_g_smoke,
		                         G->vr_tankfield_fx_fire,
		                         G->vr_tankfield_fx_smoke,
		                         G->vr_tankfield_fx_cloud));
		// AD_TankField_PrintMon(vr_tankfield_testmon);
		qc::AD_TankField_PrintMon (G->vr_tankfield_testmon);
		// return;
		return;
	}
	// if(request == 176 || request == 177)
	t1 = request == 177.0f;
	if ((request == 176.0f) || t1)
	{
		// entity nf = AD_TankField_Nearest(p);
		nf = qc::AD_TankField_Nearest (p).ofs ();
		// if(!nf)
		if (!nf)
		{
			// bprint("tankfield: no field\n");
			bi::bprint (qstr::tankfield_no_field_nl);
			// return;
			return;
		}
		// makevectors('0 1 0' * p.angles_y);
		bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (p)->angles.y);
		// if(request == 176)
		if (request == 176.0f)
		{
			// entity was = self;
			was = G->self.ofs ();
			// self = spawn();
			G->self = Ent (bi::spawn ().ofs ());
			// setorigin(self, nf.origin + v_right * (nf.vr_tf_radius + 48) + '0 0 25');
			bi::setorigin (G->self,
			               (E (nf)->origin + (G->v_right * (E (nf)->vr_tf_radius + 48.0f))) + glm::vec3 (0.0f, 0.0f, 25.0f));
			// self.angles_y = p.angles_y + 90;
			QSETF (G->self, fld::angles_y, 633292, E (p)->angles.y + 90.0f);
			// self.classname = "monster_army";
			game::self ().set (&qfields::classname, qstr::monster_army);
			// monster_army();
			qc::monster_army ();
			// vr_tankfield_testmon = self;
			G->vr_tankfield_testmon = G->self;
			// self = was;
			G->self = Ent (was);
			// else if(vr_tankfield_testmon)
		}
		else if (G->vr_tankfield_testmon)
		{
			// setorigin(vr_tankfield_testmon, nf.origin + '0 0 25');
			bi::setorigin (G->vr_tankfield_testmon, E (nf)->origin + glm::vec3 (0.0f, 0.0f, 25.0f));
		}
		// AD_TankField_PrintMon(vr_tankfield_testmon);
		qc::AD_TankField_PrintMon (G->vr_tankfield_testmon);
		// return;
		return;
	}
	// if(request == 181)
	if (request == 181.0f)
	{
		// entity ht = world;
		ht = G->world.ofs ();
		// for(entity e = nextent(world); e; e = nextent(e))
		e = bi::nextent (G->world).ofs ();
		for (;;)
		{
			frame.loop ();
			if (!e)
				break;
			// if(VR_FuelTank_Is(e) && e.modelindex && (!ht || vlen(e.origin - p.origin) < vlen(ht.origin - p.origin)))
			t0 = qc::VR_FuelTank_Is (Ent (e));
			t1 = E (e)->modelindex;
			t0 = t0 && t1;
			if (QI (t0))
			{
				t1 = QCPP_ENOT (ht);
				if (!QI (t1))
				{
					t2 = qbi::vlen (E (e)->origin - E (p)->origin);
					t2 = t2 < qbi::vlen (E (ht)->origin - E (p)->origin);
				}
				t1 = t1 || t2;
			}
			if (t0 && t1)
			{
				// ht = e;
				ht = e;
			}
			// }
			e = bi::nextent (Ent (e)).ofs ();
		}
		// if(!ht)
		if (!ht)
		{
			// bprint("tankfield: no tank to hit\n");
			bi::bprint (qstr::tankfield_no_tank_to_hit_nl);
			// return;
			return;
		}
		// float blood = vr_blood_sent;
		blood = G->vr_blood_sent;
		// VR_HitBlood(ht, ht.origin, '0 0 -100', 10);
		qc::VR_HitBlood (Ent (ht), E (ht)->origin, glm::vec3 (0.0f, 0.0f, -100.0f), 10.0f);
		// VR_HitBloodSplash(ht, ht.origin, 10);
		qc::VR_HitBloodSplash (Ent (ht), E (ht)->origin, 10.0f);
		// bprint(sprintf("tankfield: hits on %s: metal %g, blood particles sent %g\n", ht.classname, VR_Hit_Metal(ht),
		F (OFS_RETURN) = qc::VR_Hit_Metal (Ent (ht));
		// vr_blood_sent - blood));
		bi::bprint (
		    bi::sprintf (qstr::tankfield_hits_on_s_metal_g, E (ht)->classname.bits (), F (OFS_RETURN), G->vr_blood_sent - blood));
		// return;
		return;
	}
	// if(request == 178)
	if (request == 178.0f)
	{
		// entity w = VR_FuelTank_TestWearer(p, cvar_hget(cvarh_temp1) == 1 ? WID_ADFUMIGATOR : WID_ADPYRO, 160);
		t0 = qbi::cvar_hget (G->cvarh_temp1) == 1.0f;
		if (QI (t0))
		{
			ternary_77513 = 27.0f;
		}
		else
		{
			ternary_77513 = 26.0f;
		}
		w = qc::VR_FuelTank_TestWearer (p, ternary_77513, 160.0f).ofs ();
		// bprint(sprintf("tankfield: %s armed with %s at %v\n", w.classname, w.vr_ag_prop.netname, w.origin));
		bi::bprint (bi::sprintf (qstr::tankfield_s_armed_with_s_at,
		                         E (w)->classname.bits (),
		                         E (E (w)->vr_ag_prop)->netname.bits (),
		                         E (w)->origin));
		// return;
		return;
	}
	// entity t = VR_FuelTank_TestWorn(p);
	t = qc::VR_FuelTank_TestWorn (p).ofs ();
	// if(!t)
	if (!t)
	{
		// bprint("tankfield: no worn tank\n");
		bi::bprint (qstr::tankfield_no_worn_tank_nl);
		// return;
		return;
	}
	// entity m = t.owner;
	m = E (t)->owner.ofs ();
	// if(request == 179)
	if (request == 179.0f)
	{
		// makevectors('0 1 0' * m.angles_y);
		bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (m)->angles.y);
		// vector d = t.origin - m.origin;
		d = E (t)->origin - E (m)->origin;
		// vector eye = p.origin + p.view_ofs;
		eye = E (p)->origin + E (p)->view_ofs;
		// traceline(eye, t.origin, MOVE_HITGIBS | MOVE_HITMODEL, p); // (as a bullet: weapons.qc FireBullets)
		bi::traceline (eye, E (t)->origin, 768.0f, p);
		// m.classname, d * v_forward, d * v_right, d * v_up));
		bi::bprint (bi::sprintf (qstr::tankfield_worn_tank_s_on_s,
		                         E (t)->model.bits (),
		                         E (m)->classname.bits (),
		                         qdot (d, G->v_forward),
		                         qdot (d, G->v_right),
		                         qdot (d, G->v_up)));
		// trace_ent == t ? "the tank" : trace_ent.classname));
		if (G->trace_ent.ofs () == t)
		{
			ternary_77522 = qstr::the_tank.id ();
		}
		else
		{
			ternary_77522 = E (G->trace_ent)->classname.id ();
		}
		bi::bprint (bi::sprintf (qstr::angles_v_health_g_a_shot, E (t)->angles, E (t)->health, ternary_77522));
		// return;
		return;
	}
	// if(request == 180)
	if (request == 180.0f)
	{
		// float bursts = vr_fueltank_bursts;
		bursts = G->vr_fueltank_bursts;
		// float hp = m.health;
		hp = E (m)->health;
		// T_Damage(t, p, p, 10);
		qc::T_Damage (Ent (t), p, p, 10.0f);
		// "holds %s\n", m.classname, t.health, vr_fueltank_bursts - bursts, vr_fueltank_burst_hit, hp, m.health,
		t0 = G->vr_fueltank_bursts - bursts;
		// m.vr_ag_prop ? m.vr_ag_prop.netname : "nothing"));
		if (E (m)->vr_ag_prop)
		{
			ternary_77525 = E (E (m)->vr_ag_prop)->netname.id ();
		}
		else
		{
			ternary_77525 = qstr::nothing.id ();
		}
		bi::bprint (bi::sprintf (qstr::tankfield_shot_s_s_worn_tank,
		                         E (m)->classname.bits (),
		                         E (t)->health,
		                         t0,
		                         G->vr_fueltank_burst_hit,
		                         hp,
		                         E (m)->health,
		                         ternary_77525));
		// bprint(sprintf("tankfield: its wearer after %s, wearers alerted by their tank %g\n", m.enemy ? m.enemy.classname : "nothing",
		if (E (m)->enemy)
		{
			ternary_77526 = E (E (m)->enemy)->classname.id ();
		}
		else
		{
			ternary_77526 = qstr::nothing.id ();
			// vr_fueltank_worn_alerts));
		}
		bi::bprint (bi::sprintf (qstr::tankfield_its_wearer_after_s_wearers, ternary_77526, G->vr_fueltank_worn_alerts));
		// AD_TankField_PrintMon(m);
		qc::AD_TankField_PrintMon (Ent (m));
		// return;
		return;
	}
	// if(request == 182)
	if (request == 182.0f)
	{
		// for(entity fg = nextent(world); fg; fg = nextent(fg))
		fg = bi::nextent (G->world).ofs ();
		for (;;)
		{
			frame.loop ();
			if (!fg)
				break;
			// if(fg.vr_adgun_stream > 0 && (fg.flags & FL_MONSTER) && fg.health > 0)
			t0 = E (fg)->vr_adgun_stream > 0.0f;
			if (QI (t0))
			{
				t1 = (float)((int)E (fg)->flags & (int)G->FL_MONSTER_);
			}
			t0 = t0 && t1;
			if (QI (t0))
			{
				t1 = E (fg)->health > 0.0f;
			}
			if (t0 && t1)
			{
				// m = fg;
				m = fg;
			}
			// }
			fg = bi::nextent (Ent (fg)).ofs ();
		}
		// float firing = m.vr_adgun_stream > 0;
		firing = E (m)->vr_adgun_stream > 0.0f;
		// float ends = vr_ag_stream_ends;
		ends = G->vr_ag_stream_ends;
		// T_Damage(m, p, p, 1000);
		qc::T_Damage (Ent (m), p, p, 1000.0f);
		// m.health, firing, vr_ag_stream_ends - ends, m.vr_adgun_stream > 0));
		t1 = E (m)->vr_adgun_stream > 0.0f;
		bi::bprint (bi::sprintf (qstr::tankfield_killed_s_health_g_firing,
		                         E (m)->classname.bits (),
		                         E (m)->health,
		                         firing,
		                         G->vr_ag_stream_ends - ends,
		                         t1));
		// float on = 0;
		on = 0.0f;
		// for(entity g = nextent(world); g; g = nextent(g))
		g_ = bi::nextent (G->world).ofs ();
		for (;;)
		{
			frame.loop ();
			if (!g_)
				break;
			// on += (g.vr_adgun_stream > 0 && (g.flags & FL_MONSTER));
			t0 = E (g_)->vr_adgun_stream > 0.0f;
			if (QI (t0))
			{
				t1 = (float)((int)E (g_)->flags & (int)G->FL_MONSTER_);
			}
			on = on + (t0 && t1);
			// }
			g_ = bi::nextent (Ent (g_)).ofs ();
		}
		// vr_ag_stream_ends_gone));
		bi::bprint (
		    bi::sprintf (qstr::monsters_firing_now_g_streams_ended, on, G->vr_ag_stream_ends, G->vr_ag_stream_ends_gone));
		// return;
		return;
	}
	// };
}

// vr_ad_enemyguns_test.qc:1042
void AD_HoseCut_Print (Ent)
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_HoseCut_Print);
	float ternary_77503, ternary_77507, t0;
	int g_, t, ternary, ternary_77504, ternary_77505, ternary_77506;
	// entity g = vr_hosecut_gun;
	g_ = G->vr_hosecut_gun.ofs ();
	// entity t = vr_hosecut_tank;
	t = G->vr_hosecut_tank.ofs ();
	// g ? g.netname : "none", (g.weaponflags & QVR_WPNFLAG_TANK_BURST) ? 1 : 0, g.vr_depleted, g.weaponinst.wi_clip));
	if (g_)
	{
		ternary = E (g_)->netname.id ();
	}
	else
	{
		ternary = qstr::none.id ();
	}
	if ((float)((int)E (g_)->weaponflags & (int)G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_) != 0.0f)
	{
		ternary_77503 = 1.0f;
	}
	else
	{
		ternary_77503 = 0.0f;
	}
	bi::bprint (bi::sprintf (qstr::hosecut_cuts_g_refused_g_gun,
	                         G->vr_hosecut_count,
	                         G->vr_hosecut_refused,
	                         ternary,
	                         ternary_77503,
	                         E (g_)->vr_depleted,
	                         E (E (g_)->weaponinst)->wi_clip));
	// bprint(sprintf("its tank %s, cut %g; ", VR_FuelTank_Of(g) ? "there" : "none", g.vr_hosecut > 0));
	t0 = qc::VR_FuelTank_Of (Ent (g_)).bits ();
	if (QI (t0))
	{
		ternary_77504 = qstr::there.id ();
	}
	else
	{
		ternary_77504 = qstr::none.id ();
	}
	bi::bprint (bi::sprintf (qstr::its_tank_s_cut_g, ternary_77504, float (E (g_)->vr_hosecut > 0.0f)));
	// bprint(sprintf("tank %s at %v: linked %g, owner %s, force grab %g, ", t ? t.classname : "none", t.origin, t.vr_fuellink != world,
	if (t)
	{
		ternary_77505 = E (t)->classname.id ();
	}
	else
	{
		ternary_77505 = qstr::none.id ();
	}
	t0 = E (t)->vr_fuellink != G->world;
	// t.owner ? t.owner.classname : "world", (t.flags & FL_FORCEGRABBABLE) ? 1 : 0));
	if (E (t)->owner)
	{
		ternary_77506 = E (E (t)->owner)->classname.id ();
	}
	else
	{
		ternary_77506 = qstr::world.id ();
	}
	if ((float)((int)E (t)->flags & (int)G->FL_FORCEGRABBABLE_) != 0.0f)
	{
		ternary_77507 = 1.0f;
	}
	else
	{
		ternary_77507 = 0.0f;
	}
	bi::bprint (bi::sprintf (qstr::tank_s_at_v_linked_g, ternary_77505, E (t)->origin, t0, ternary_77506, ternary_77507));
	// bprint(sprintf("fuel kept %.2f, health %g, cut %g, free think %g\n", t.vr_fueltank_fuel, t.health, t.vr_hosecut > 0,
	// t.think == VR_FuelTank_FreeThink));
	bi::bprint (bi::sprintf (qstr::fuel_kept_2f_health_g_cut,
	                         E (t)->vr_fueltank_fuel,
	                         E (t)->health,
	                         float (E (t)->vr_hosecut > 0.0f),
	                         float (E (t)->think == G->VR_FuelTank_FreeThink)));
	// };
}

// vr_ad_enemyguns_test.qc:1055
void AD_HoseCutTest (float request, Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_HoseCutTest);
	float t11 = F (86827); // (read before written on a path: the VM's slot)
	float ternary, along, thing, len, i, ternary_77533, cuts, ternary_77536, held, bursts, fields, t0, t2;
	int m, ternary_77503, ternary_77504, g_, t, b, ternary_77537, ternary_77538, ct, f, ternary_77548;
	glm::vec3 mid, dir, perp, floorAt, hoseAt, g1, g0, from, v0;
	// if(request == 191)
	if (request == 191.0f)
	{
		// entity m = VR_ADWeapons_Make(p, cvar_hget(cvarh_temp1) ? 319 : 318, 64);
		t0 = qbi::cvar_hget (G->cvarh_temp1) != 0.0f;
		if (QI (t0))
		{
			ternary = 319.0f;
		}
		else
		{
			ternary = 318.0f;
		}
		m = qc::VR_ADWeapons_Make (p, ternary, 64.0f).ofs ();
		// bprint(sprintf("hosecut: made %s, its tank %s\n", m ? m.netname : "nothing", VR_FuelTank_Of(m) ? "there" : "none"));
		if (m)
		{
			ternary_77503 = E (m)->netname.id ();
		}
		else
		{
			ternary_77503 = qstr::nothing.id ();
		}
		t0 = qc::VR_FuelTank_Of (Ent (m)).bits ();
		if (QI (t0))
		{
			ternary_77504 = qstr::there.id ();
		}
		else
		{
			ternary_77504 = qstr::none.id ();
		}
		bi::bprint (bi::sprintf (qstr::hosecut_made_s_its_tank_s, ternary_77503, ternary_77504));
		// return;
		return;
	}
	// if(request == 192)
	if (request == 192.0f)
	{
		// VRSetHandEmpty(p, cVR_MainHand);
		qc::VRSetHandEmpty (p, G->TRUE_);
		// VRSetHandEmpty(p, cVR_OffHand);
		qc::VRSetHandEmpty (p, G->cVR_OffHand);
		// bprint(sprintf("hosecut: hands emptied (%g %g)\n", p.weapon, p.weapon2));
		bi::bprint (bi::sprintf (qstr::hosecut_hands_emptied_g_g_nl, E (p)->weapon, E (p)->weapon2));
		// return;
		return;
	}
	// if(request == 193)
	if (request == 193.0f)
	{
		// entity g = AD_FuelTank_Nearest(p);
		g_ = qc::AD_FuelTank_Nearest (p).ofs ();
		// entity t = VR_FuelTank_Of(g);
		t = qc::VR_FuelTank_Of (Ent (g_)).ofs ();
		// if(!t)
		if (!t)
		{
			// bprint("hosecut: no gun lying with its tank\n");
			bi::bprint (qstr::hosecut_no_gun_lying_with_its);
			// return;
			return;
		}
		// vector mid = (g.origin + t.origin) * 0.5;
		mid = (E (g_)->origin + E (t)->origin) * 0.5f;
		// vector dir = g.origin - t.origin;
		dir = E (g_)->origin - E (t)->origin;
		// dir_z = 0;
		dir.z = 0.0f;
		// dir = normalize(dir);
		dir = qbi::normalize (dir);
		// vector perp = '0 0 0';
		perp = glm::vec3 (0.0f, 0.0f, 0.0f);
		// perp_x = -dir_y;
		perp.x = 0.0f - dir.y;
		// perp_y = dir_x;
		perp.y = dir.x;
		// traceline(mid + '0 0 16', mid - '0 0 64', TRUE, g);
		bi::traceline (mid + glm::vec3 (0.0f, 0.0f, 16.0f), mid - glm::vec3 (0.0f, 0.0f, 64.0f), G->TRUE_, Ent (g_));
		// vector floorAt = trace_endpos;
		floorAt = G->trace_endpos;
		// float along = hitmodel_segment(t, floorAt - perp * 40 + '0 0 1', floorAt + perp * 40 + '0 0 1', 4, -1);
		along = bi::hitmodel_segment (Ent (t),
		                              (floorAt - (perp * 40.0f)) + glm::vec3 (0.0f, 0.0f, 1.0f),
		                              (floorAt + (perp * 40.0f)) + glm::vec3 (0.0f, 0.0f, 1.0f),
		                              4.0f,
		                              -1.0f);
		// if(along < 0)
		if (along < 0.0f)
		{
			// bprint(sprintf("hosecut: no hose found across %v (%g)\n", floorAt, along));
			bi::bprint (bi::sprintf (qstr::hosecut_no_hose_found_across_v, floorAt, along));
			// return;
			return;
		}
		// vector hoseAt = trace_endpos;
		hoseAt = G->trace_endpos;
		// float thing = VR_Melee_Thing(p, cVR_MainHand);
		thing = qc::VR_Melee_Thing (p, G->TRUE_);
		// float len = 30;
		len = 30.0f;
		// if(VR_Melee_Line(p, cVR_MainHand, thing))
		t0 = qc::VR_Melee_Line (p, G->TRUE_, thing) != 0.0f;
		if (QI (t0))
		{
			// len = max(8, vlen(vr_mline_far - vr_mline_grip));
			len = qbi::max_ (8.0f, qbi::vlen (G->vr_mline_far - G->vr_mline_grip));
		}
		// entity b = VR_Blow(cVR_MainHand);
		b = qc::VR_Blow (game::self (), G->TRUE_).ofs ();
		// vector g1 = hoseAt + '0 0 1' - perp * (len * 0.7);
		g1 = (hoseAt + glm::vec3 (0.0f, 0.0f, 1.0f)) - (perp * (len * 0.699999988f));
		// vector g0 = g1 + '0 0 13';
		g0 = g1 + glm::vec3 (0.0f, 0.0f, 13.0f);
		// VR_Melee_Layout(thing);
		qc::VR_Melee_Layout (thing);
		// b.mh_thing = thing;
		Ent (b).set (&qfields::mh_thing, thing);
		// b.mh_wid = VRGetEntWeapon(p, cVR_MainHand);
		t0 = E (p)->weapon;
		t11 = t0 + (E (p)->weapon2 * 0.0f);
		Ent (b).set (&qfields::mh_wid, t11);
		// b.mh_free = FALSE;
		Ent (b).set (&qfields::mh_free, 0.0f);
		// b.mh_n = vr_mpt_n;
		Ent (b).set (&qfields::mh_n, G->vr_mpt_n);
		// vr_mline_bend = 0;
		G->vr_mline_bend = 0.0f;
		// vr_mline_free = FALSE;
		G->vr_mline_free = G->cVR_OffHand;
		// for(float i = 0; i < vr_mpt_n; ++i)
		i = 0.0f;
		for (;;)
		{
			frame.loop ();
			if (!(i < G->vr_mpt_n))
				break;
			// vr_mline_grip = g0;
			G->vr_mline_grip = g0;
			// vr_mline_far = g0 + perp * len;
			G->vr_mline_far = g0 + (perp * len);
			// vr_mline_near = g0 - perp * len * 0.2;
			G->vr_mline_near = g0 - ((perp * len) * 0.200000003f);
			// b.mh_pp[i] = VR_Melee_At(vr_mpt_f[i]);
			t2 = i * 3.0f;
			v0.x = (qc::ArrayGet_mh_pp (t2), F (OFS_RETURN));
			v0.y = (qc::ArrayGet_mh_pp (t2 + 1.0f), F (OFS_RETURN));
			v0.z = (qc::ArrayGet_mh_pp (t2 + 2.0f), F (OFS_RETURN));
			QSETV (OFS_RETURN, qc::VR_Melee_At ((qc::ArrayGet_vr_mpt_f (i), F (OFS_RETURN))));
			QSETV3 (b, QI (v0.x), 633798, QV (OFS_RETURN));
			// vr_mline_grip = g1;
			G->vr_mline_grip = g1;
			// vr_mline_far = g1 + perp * len;
			G->vr_mline_far = g1 + (perp * len);
			// vr_mline_near = g1 - perp * len * 0.2;
			G->vr_mline_near = g1 - ((perp * len) * 0.200000003f);
			// b.mh_cp[i] = VR_Melee_At(vr_mpt_f[i]);
			t2 = i * 3.0f;
			v0.x = (qc::ArrayGet_mh_cp (t2), F (OFS_RETURN));
			v0.y = (qc::ArrayGet_mh_cp (t2 + 1.0f), F (OFS_RETURN));
			v0.z = (qc::ArrayGet_mh_cp (t2 + 2.0f), F (OFS_RETURN));
			QSETV (OFS_RETURN, qc::VR_Melee_At ((qc::ArrayGet_vr_mpt_f (i), F (OFS_RETURN))));
			QSETV3 (b, QI (v0.x), 633820, QV (OFS_RETURN));
			// }
			i = i + 1.0f;
		}
		// b.mh_pgrip = g0;
		Ent (b).set (&qfields::mh_pgrip, g0);
		// b.mh_grip = g1;
		Ent (b).set (&qfields::mh_grip, g1);
		// b.mh_far = g1 + perp * len;
		Ent (b).set (&qfields::mh_far, g1 + (perp * len));
		// b.mh_hd_hi = '0 0 0';
		Ent (b).set (&qfields::mh_hd_hi, glm::vec3 (0.0f, 0.0f, 0.0f));
		// VR_Melee_Ribs(b, VR_MELEE_RADIUS * max(0.25, cvar_hget(cvarh_vr_melee_range_multiplier)));
		F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_melee_range_multiplier);
		F (OFS_RETURN) = qbi::max_ (0.25f, F (OFS_RETURN));
		qc::VR_Melee_Ribs (Ent (b), G->QVR_HS_LEFT_SHOULDER_HOLSTER_ * F (OFS_RETURN));
		// vr_hosecut_speed_test = cvar_hget(cvarh_temp1) > 0 ? cvar_hget(cvarh_temp1) : 5;
		t2 = qbi::cvar_hget (G->cvarh_temp1) > 0.0f;
		if (QI (t2))
		{
			t2 = qbi::cvar_hget (G->cvarh_temp1);
			ternary_77533 = t2;
		}
		else
		{
			ternary_77533 = 5.0f;
		}
		G->vr_hosecut_speed_test = ternary_77533;
		// float cuts = vr_hosecut_count;
		cuts = G->vr_hosecut_count;
		// entity sweeper = self;
		// self = p; // (VR_Melee_Strike's: the player's blow)
		{
			const SelfScope selfScope (p);
			// VR_HoseCut_Melee(cVR_MainHand, b);
			qc::VR_HoseCut_Melee (game::self (), G->TRUE_, Ent (b));
			// self = sweeper;
		}
		// vr_hosecut_speed_test = 0;
		G->vr_hosecut_speed_test = 0.0f;
		// thing, b.mh_wid, len, vr_rib_n, cvar_hget(cvarh_temp1) > 0 ? cvar_hget(cvarh_temp1) : 5, hoseAt, along));
		t2 = qbi::cvar_hget (G->cvarh_temp1) > 0.0f;
		if (QI (t2))
		{
			t2 = qbi::cvar_hget (G->cvarh_temp1);
			ternary_77536 = t2;
		}
		else
		{
			ternary_77536 = 5.0f;
		}
		bi::bprint (
		    bi::sprintf (qstr::hosecut_swept_thing_g_weapon_g, thing, E (b)->mh_wid, len, G->vr_rib_n, ternary_77536, hoseAt, along));
		// bprint(sprintf("%s\n", vr_hosecut_count > cuts ? "cut" : "not cut"));
		if (G->vr_hosecut_count > cuts)
		{
			ternary_77537 = qstr::cut.id ();
		}
		else
		{
			ternary_77537 = qstr::not_cut.id ();
		}
		bi::bprint (bi::sprintf (qstr::s_nl, ternary_77537));
		// if(vr_hosecut_count == cuts)
		if (G->vr_hosecut_count == cuts)
		{
			// bprint(sprintf("hosecut: %s still has its tank: %s\n", g.netname, VR_FuelTank_Of(g) ? "yes" : "no"));
			t2 = qc::VR_FuelTank_Of (Ent (g_)).bits ();
			if (QI (t2))
			{
				ternary_77538 = qstr::yes.id ();
			}
			else
			{
				ternary_77538 = qstr::no.id ();
			}
			bi::bprint (bi::sprintf (qstr::hosecut_s_still_has_its_tank, E (g_)->netname.bits (), ternary_77538));
			// return;
			return;
		}
		// AD_HoseCut_Print(p);
		qc::AD_HoseCut_Print (p);
		// return;
		return;
	}
	// if(request == 194)
	if (request == 194.0f)
	{
		// AD_HoseCut_Print(p);
		qc::AD_HoseCut_Print (p);
		// return;
		return;
	}
	// entity ct = vr_hosecut_tank;
	ct = G->vr_hosecut_tank.ofs ();
	// if(!ct || !ct.modelindex)
	t2 = QCPP_ENOT (ct);
	if (!QI (t2))
	{
		t11 = !E (ct)->modelindex;
	}
	if (t2 || t11)
	{
		// bprint("hosecut: no cut tank\n");
		bi::bprint (qstr::hosecut_no_cut_tank_nl);
		// return;
		return;
	}
	// if(request == 195)
	if (request == 195.0f)
	{
		// VR_Carry_Start(p, cVR_MainHand, ct);
		qc::VR_Carry_Start (p, G->TRUE_, Ent (ct));
		// float held = ct.carry_player == p;
		held = E (ct)->carry_player == p;
		// VR_Carry_Forget(ct);
		qc::VR_Carry_Forget (Ent (ct));
		// ct.carry_player = p;
		Ent (ct).set (&qfields::carry_player, p);
		// VR_Carry_Loose(ct); // (a physics object again, let go of by you)
		qc::VR_Carry_Loose (Ent (ct));
		// makevectors(p.angles_y * '0 1 0');
		bi::makevectors (E (p)->angles.y * glm::vec3 (0.0f, 1.0f, 0.0f));
		// entity thrower = self;
		// self = p;
		{
			const SelfScope selfScope2 (p);
			// VR_Carry_Throw(ct, v_forward * 450 + '0 0 200');
			qc::VR_Carry_Throw (game::self (), Ent (ct), (G->v_forward * 450.0f) + glm::vec3 (0.0f, 0.0f, 200.0f));
			// self = thrower;
		}
		// vr_ad_test_z = ct.origin_x; // (where it was thrown from: 196's distance)
		G->vr_ad_test_z = E (ct)->origin.x;
		// vr_ad_test_clip = ct.origin_y;
		G->vr_ad_test_clip = E (ct)->origin.y;
		// bprint(sprintf("hosecut: tank carried by the main hand %g, thrown from %v\n", held, ct.origin));
		bi::bprint (bi::sprintf (qstr::hosecut_tank_carried_by_the_main, held, E (ct)->origin));
		// return;
		return;
	}
	// if(request == 196)
	if (request == 196.0f)
	{
		// float bursts = vr_fueltank_bursts;
		bursts = G->vr_fueltank_bursts;
		// float fields = vr_tankfield_made;
		fields = G->vr_tankfield_made;
		// vector from = '0 0 0';
		from = glm::vec3 (0.0f, 0.0f, 0.0f);
		// from_x = vr_ad_test_z;
		from.x = G->vr_ad_test_z;
		// from_y = vr_ad_test_clip;
		from.y = G->vr_ad_test_clip;
		// from_z = ct.origin_z;
		from.z = E (ct)->origin.z;
		// vlen(ct.origin - from)));
		F (OFS_RETURN) = qbi::vlen (E (ct)->origin - from);
		bi::bprint (bi::sprintf (qstr::hosecut_the_tank_at_v_0f, E (ct)->origin, F (OFS_RETURN)));
		// T_Damage(ct, p, p, 1000);
		qc::T_Damage (Ent (ct), p, p, 1000.0f);
		// bprint(sprintf("burst %g, reached %g, fields made %g\n", vr_fueltank_bursts - bursts, vr_fueltank_burst_hit,
		// vr_tankfield_made - fields));
		bi::bprint (bi::sprintf (qstr::burst_g_reached_g_fields_made,
		                         G->vr_fueltank_bursts - bursts,
		                         G->vr_fueltank_burst_hit,
		                         G->vr_tankfield_made - fields));
		// for(entity f = find(world, classname, "vr_tankfield"); f; f = find(f, classname, "vr_tankfield"))
		f = bi::find (G->world, fld::classname, qstr::vr_tankfield).ofs ();
		for (;;)
		{
			frame.loop ();
			if (!f)
				break;
			// bprint(sprintf("hosecut: field %s at %v: %.1f s, reach %.0f, strength %.2f\n", f.vr_tf_kind == 1 ? "fire" : "poison",
			if (E (f)->vr_tf_kind == 1.0f)
			{
				ternary_77548 = qstr::fire.id ();
			}
			else
			{
				ternary_77548 = qstr::poison.id ();
				// f.origin, f.vr_tf_end - f.vr_tf_start, f.vr_tf_radius, f.vr_tf_s));
			}
			bi::bprint (bi::sprintf (qstr::hosecut_field_s_at_v_1f,
			                         ternary_77548,
			                         E (f)->origin,
			                         E (f)->vr_tf_end - E (f)->vr_tf_start,
			                         E (f)->vr_tf_radius,
			                         E (f)->vr_tf_s));
			// }
			f = bi::find (Ent (f), fld::classname, qstr::vr_tankfield).ofs ();
		}
		// return;
		return;
	}
	// };
}

// vr_ad_enemyguns_test.qc:1197
void AD_GunTest (float p0, Ent p1)
{
	qcvm_t* const vm = qcvm;
	float* const qg = vm->globals;
	qcpp_parm (qg, OFS_PARM0, p0);
	qcpp_parm (qg, OFS_PARM1, p1);
	QCCpp_EnterFn (vm, 19685);
	constexpr int l_locked_8962 = 77615;
	constexpr int l_request = 77499;
	constexpr int l_locked_8963 = 77616;
	constexpr int l_p = 77500;
	constexpr int l_u = 77501;
	constexpr int l_pk = 77502;
	constexpr int l_return = 1;
	constexpr int l_ternary = 77503;
	constexpr int l_ternary_77504 = 77504;
	constexpr int l_locked_8964 = 77617;
	constexpr int l_dw = 77505;
	constexpr int l_os99 = 77506;
	constexpr int l_locked_8965 = 77618;
	constexpr int l_locked_8966 = 77619;
	constexpr int l_locked_8967 = 77620;
	constexpr int l_t = 77507;
	constexpr int l_wids = 77508;
	constexpr int l_held = 77511;
	constexpr int l_slot = 77512;
	constexpr int l_k = 77513;
	constexpr int l_wk = 77514;
	constexpr int l_inst = 77515;
	constexpr int l_fr = 77516;
	constexpr int l_xb = 77517;
	constexpr int l_grip = 77518;
	constexpr int l_c = 77519;
	constexpr int l_ternary_77521 = 77521;
	constexpr int l_w = 77520;
	constexpr int l_what = 77522;
	constexpr int l_wm = 77523;
	constexpr int l_locked_8923 = 77612;
	constexpr int l_at = 77524;
	constexpr int l_n = 77527;
	constexpr int l_best = 77528;
	constexpr int l_e3 = 77529;
	constexpr int l_k_77530 = 77530;
	constexpr int l_locked_8968 = 77621;
	constexpr int l_locked_8969 = 77622;
	constexpr int l_mid = 77531;
	constexpr int l_flat = 77534;
	constexpr int l_dz = 77537;
	constexpr int l_flat_z = 77536;
	constexpr int l_dist = 77538;
	constexpr int l_ternary_77540 = 77540;
	constexpr int l_ahead = 77539;
	constexpr int l_near = 77541;
	constexpr int l_ternary_77542 = 77542;
	constexpr int l_grip2 = 77543;
	constexpr int l_ternary_77544 = 77544;
	constexpr int l_sh = 77545;
	constexpr int l_shd = 77546;
	constexpr int l_e92 = 77547;
	constexpr int l_k92 = 77548;
	constexpr int l_tg = 77549;
	constexpr int l_tgd = 77550;
	constexpr int l_t92 = 77551;
	constexpr int l_from92 = 77552;
	constexpr int l_ternary_77558 = 77558;
	constexpr int l_to92 = 77555;
	constexpr int l_dir92 = 77561;
	constexpr int l_os92 = 77564;
	constexpr int l_e90 = 77565;
	constexpr int l_e = 77566;
	constexpr int l_s = 77567;
	constexpr int l_oldSelf = 77568;
	constexpr int l_ci = 77569;
	constexpr int l_ternary_77571 = 77571;
	constexpr int l_ternary_77572 = 77572;
	constexpr int l_ternary_77573 = 77573;
	constexpr int l_ternary_77574 = 77574;
	constexpr int l_ternary_77575 = 77575;
	constexpr int l_ternary_77576 = 77576;
	constexpr int l_ternary_77577 = 77577;
	constexpr int l_wid = 77570;
	constexpr int l_w_77578 = 77578;
	constexpr int l_e2 = 77579;
	constexpr int l_ok = 77580;
	constexpr int l_ternary_77581 = 77581;
	constexpr int l_ternary_77582 = 77582;
	constexpr int l_ternary_77583 = 77583;
	constexpr int l_ternary_77584 = 77584;
	constexpr int l_old = 77585;
	constexpr int l_changed = 77586;
	constexpr int l_okOld = 77587;
	constexpr int l_ternary_77588 = 77588;
	constexpr int l_gw = 77589;
	constexpr int l_was = 77590;
	constexpr int l_was2 = 77591;
	constexpr int l_okHand = 77592;
	constexpr int l_okHolster = 77593;
	constexpr int l_ternary_77594 = 77594;
	constexpr int l_g = 77595;
	constexpr int l_ternary_77596 = 77596;
	constexpr int l_m73 = 77597;
	constexpr int l_ternary_77599 = 77599;
	constexpr int l_d73 = 77598;
	constexpr int l_e73 = 77600;
	constexpr int l_ternary_77602 = 77602;
	constexpr int l_w73 = 77601;
	constexpr int l_t73 = 77603;
	constexpr int l_ternary_77604 = 77604;
	constexpr int l_os101 = 77605;
	constexpr int l_w2 = 77606;
	constexpr int l_st = 77607;
	constexpr int l_ternary_77608 = 77608;
	constexpr int l_ternary_77609 = 77609;
	constexpr int l_ternary_77610 = 77610;
	constexpr int l_ternary_77611 = 77611;
	// if(request >= 150 && request <= 164)
	F (l_locked_8962) = F (l_request) >= 150.0f;
	F (l_locked_8963) = F (l_request) <= 164.0f;
	F (l_locked_8962) = F (l_locked_8962) && F (l_locked_8963);
	if (I (l_locked_8962))
	{
		// AD_FuelTankTest(request, p);
		I (g::parm0) = I (l_request);
		I (g::parm1) = I (l_p);
		QCPP_CALL (634030, 2, qct::AD_FuelTankTest);
		// return;
		QCPP_RETURN (0, 634031);
		return;
	}
	// if(request >= 175 && request <= 182)
	F (l_locked_8962) = F (l_request) >= 175.0f;
	F (l_locked_8963) = F (l_request) <= 182.0f;
	F (l_locked_8962) = F (l_locked_8962) && F (l_locked_8963);
	if (I (l_locked_8962))
	{
		// AD_TankFieldTest(request, p);
		I (g::parm0) = I (l_request);
		I (g::parm1) = I (l_p);
		QCPP_CALL (634038, 2, qct::AD_TankFieldTest);
		// return;
		QCPP_RETURN (0, 634039);
		return;
	}
	// if(request >= 191 && request <= 197)
	F (l_locked_8962) = F (l_request) >= 191.0f;
	F (l_locked_8963) = F (l_request) <= 197.0f;
	F (l_locked_8962) = F (l_locked_8962) && F (l_locked_8963);
	if (I (l_locked_8962))
	{
		// AD_HoseCutTest(request, p);
		I (g::parm0) = I (l_request);
		I (g::parm1) = I (l_p);
		QCPP_CALL (634046, 2, qct::AD_HoseCutTest);
		// return;
		QCPP_RETURN (0, 634047);
		return;
	}
	// if(request >= 96 && request <= 100)
	F (l_locked_8962) = F (l_request) >= 96.0f;
	F (l_locked_8963) = F (l_request) <= 100.0f;
	F (l_locked_8962) = F (l_locked_8962) && F (l_locked_8963);
	if (I (l_locked_8962))
	{
		// if(request == 96)
		F (l_locked_8962) = F (l_request) == 96.0f;
		if (I (l_locked_8962))
		{
			// for(float u = 309; u <= 311; u++)
			F (l_u) = 309.0f;
			for (;;)
			{
				F (l_locked_8962) = F (l_u) <= 311.0f;
				if (!I (l_locked_8962))
					break;
				// entity pk = VR_ADWeapons_Make(p, u, 64 + (u - 309) * 28);
				F (l_locked_8962) = F (l_u) - 309.0f;
				F (l_locked_8962) = F (l_locked_8962) * 28.0f;
				F (l_locked_8962) = 64.0f + F (l_locked_8962);
				I (g::parm0) = I (l_p);
				I (g::parm1) = I (l_u);
				I (g::parm2) = I (l_locked_8962);
				QCPP_CALL (634063, 3, qct::VR_ADWeapons_Make);
				I (l_pk) = I (l_return);
				// bprint(sprintf("adweapons-vr: %g %s model %s\n", u, pk != world ? pk.netname : "(not made)", pk != world ? pk.model : ""));
				F (l_locked_8962) = I (l_pk) != I (g::world);
				if (I (l_locked_8962))
				{
					I (l_ternary) = QCPP_LOAD (I (l_pk), fld::netname);
				}
				else
				{
					I (l_ternary) = I (70767); // "(not made)"
				}
				F (l_locked_8962) = I (l_pk) != I (g::world);
				if (I (l_locked_8962))
				{
					I (l_ternary_77504) = QCPP_LOAD (I (l_pk), fld::model);
				}
				else
				{
					I (l_ternary_77504) = I (53425); // ""
				}
				I (g::parm0) = PR_SetEngineString ("adweapons-vr: %g %s model %s\n");
				I (g::parm1) = I (l_u);
				I (g::parm2) = I (l_ternary);
				I (g::parm3) = I (l_ternary_77504);
				QCPP_BUILTIN (634079, 4, 65); // sprintf
				I (g::parm0) = I (l_return);
				QCPP_BUILTIN (634081, 1, 21); // bprint
				// }
				F (l_u) = F (l_u) + 1.0f;
			}
			// return;
			QCPP_RETURN (0, 634084);
			return;
		}
		// if(request == 100)
		F (l_locked_8962) = F (l_request) == 100.0f;
		if (I (l_locked_8962))
		{
			// float dw = VRGetEntWeapon(p, cVR_MainHand);
			I (l_locked_8962) = QCPP_LOAD (I (l_p), fld::weapon);
			I (l_locked_8963) = I (l_locked_8962);
			I (l_locked_8963) = QCPP_LOAD (I (l_p), fld::weapon2);
			F (l_locked_8964) = F (l_locked_8963) * 0.0f;
			F (l_dw) = F (l_locked_8962) + F (l_locked_8964);
			// entity os99 = self;
			I (l_os99) = I (g::self);
			// self = p;
			I (g::self) = I (l_p);
			// DropWeaponInHand(p, cVR_MainHand, dw, VRGetEntWeaponFlags(p, cVR_MainHand));
			I (l_locked_8964) = QCPP_LOAD (I (l_p), fld::weaponflags);
			I (l_locked_8965) = I (l_locked_8964);
			I (l_locked_8965) = QCPP_LOAD (I (l_p), fld::weaponflags2);
			F (l_locked_8966) = F (l_locked_8965) * 0.0f;
			F (l_locked_8967) = F (l_locked_8964) + F (l_locked_8966);
			I (g::parm0) = I (l_p);
			I (g::parm1) = I (g::cVR_MainHand);
			I (g::parm2) = I (l_dw);
			I (g::parm3) = I (l_locked_8967);
			QCPP_CALL (634103, 4, qct::DropWeaponInHand);
			// self = os99;
			I (g::self) = I (l_os99);
			// for(entity t = find(world, classname, "thrown_weapon"); t; t = find(t, classname, "thrown_weapon"))
			I (g::parm0) = I (g::world);
			I (g::parm1) = I (g::classname);
			I (g::parm2) = qstr::thrown_weapon.id ();
			QCPP_BUILTIN (634108, 3, 17); // find
			I (l_t) = I (l_return);
			for (;;)
			{
				if (!I (l_t))
					break;
				// if(t.weapon == dw && t.vr_drop_born == time)
				I (l_locked_8966) = QCPP_LOAD (I (l_t), fld::weapon);
				F (l_locked_8966) = F (l_locked_8966) == F (l_dw);
				if (I (l_locked_8966))
				{
					I (l_locked_8967) = QCPP_LOAD (I (l_t), fld::vr_drop_born);
					F (l_locked_8967) = F (l_locked_8967) == F (g::time);
				}
				F (l_locked_8966) = F (l_locked_8966) && F (l_locked_8967);
				if (I (l_locked_8966))
				{
					// bprint(sprintf("adweapons-vr: dropped %s model %s\n", WeaponIdToWeaponName(t.weapon), t.model));
					I (g::parm0) = QCPP_LOAD (I (l_t), fld::weapon);
					QCPP_CALL (634119, 1, qct::WeaponIdToWeaponName);
					I (g::parm2) = QCPP_LOAD (I (l_t), fld::model);
					I (g::parm0) = PR_SetEngineString ("adweapons-vr: dropped %s model %s\n");
					I (g::parm1) = I (l_return);
					QCPP_BUILTIN (634123, 3, 65); // sprintf
					I (g::parm0) = I (l_return);
					QCPP_BUILTIN (634125, 1, 21); // bprint
				}
				// }
				I (g::parm0) = I (l_t);
				I (g::parm1) = I (g::classname);
				I (g::parm2) = qstr::thrown_weapon.id ();
				QCPP_BUILTIN (634129, 3, 17); // find
				I (l_t) = I (l_return);
			}
			// return;
			QCPP_RETURN (0, 634132);
			return;
		}
		// wids[0] = WID_AXE; wids[1] = WID_SUPER_SHOTGUN; wids[2] = WID_LIGHTNING;
		F (l_wids) = 2.0f;
		F (l_wids + 1) = 5.0f;
		F (l_wids + 2) = 11.0f;
		// float held = request - 97;
		F (l_held) = F (l_request) - 97.0f;
		// float slot = 2;
		F (l_slot) = 2.0f;
		// for(float k = 0; k < 3; k++)
		F (l_k) = 0.0f;
		for (;;)
		{
			F (l_locked_8966) = F (l_k) < 3.0f;
			if (!I (l_locked_8966))
				break;
			// float wk = wids[k];
			I (g::parm0) = I (l_k);
			QCPP_CALL (634142, 1, qct::ArrayGet_wids_24999);
			I (l_wk) = I (l_return);
			// entity inst = WeaponInst_New(WeaponIdToBaseClipSize(wk));
			I (g::parm0) = I (l_wk);
			QCPP_CALL (634145, 1, qct::WeaponIdToBaseClipSize);
			I (g::parm0) = I (l_return);
			QCPP_CALL (634147, 1, qct::WeaponInst_New);
			I (l_inst) = I (l_return);
			// inst.wi_adup = AD_UpgradeFor(wk);
			I (g::parm0) = I (l_wk);
			QCPP_CALL (634150, 1, qct::AD_UpgradeFor);
			I (l_locked_8966) = QCPP_ADDRESS (I (l_inst), fld::wi_adup, 634151);
			QCPP_STOREP (I (l_locked_8966), I (l_return));
			// if(k == held)
			F (l_locked_8966) = F (l_k) == F (l_held);
			if (I (l_locked_8966))
			{
				// VRGiveEntWeapon(p, cVR_MainHand, wk, 0, WeaponIdToBaseClipSize(wk));
				I (g::parm0) = I (l_wk);
				QCPP_CALL (634156, 1, qct::WeaponIdToBaseClipSize);
				I (g::parm0) = I (l_p);
				I (g::parm1) = I (g::cVR_MainHand);
				I (g::parm2) = I (l_wk);
				F (g::parm3) = 0.0f;
				I (g::parm4) = I (l_return);
				QCPP_CALL (634162, 5, qct::VRGiveEntWeapon);
				// p.weaponinst.wi_adup = AD_UpgradeFor(wk);
				I (l_locked_8966) = QCPP_LOAD (I (l_p), fld::weaponinst);
				I (g::parm0) = I (l_wk);
				QCPP_CALL (634165, 1, qct::AD_UpgradeFor);
				I (l_locked_8967) = QCPP_ADDRESS (I (l_locked_8966), fld::wi_adup, 634166);
				QCPP_STOREP (I (l_locked_8967), I (l_return));
				// p.weaponmodel = WeaponIdToModel(wk, 0);
				I (g::parm0) = I (l_wk);
				F (g::parm1) = 0.0f;
				QCPP_CALL (634170, 2, qct::WeaponIdToModel);
				I (l_locked_8966) = QCPP_ADDRESS (I (l_p), fld::weaponmodel, 634171);
				QCPP_STOREP (I (l_locked_8966), I (l_return));
				// continue;
				// if(slot == 2) { p.holsterweapon2 = wk; p.holsterweaponflags2 = 0; p.holsterweaponinst2 = inst; p.holsterweaponmodel2 = WeaponIdToModel(wk, 0); }
			}
			else
			{
				F (l_locked_8966) = F (l_slot) == 2.0f;
				if (I (l_locked_8966))
				{
					I (l_locked_8966) = QCPP_ADDRESS (I (l_p), fld::holsterweapon2, 634176);
					QCPP_STOREP (I (l_locked_8966), I (l_wk));
					I (l_locked_8966) = QCPP_ADDRESS (I (l_p), fld::holsterweaponflags2, 634178);
					QCPP_STOREP (I (l_locked_8966), I (616));
					I (l_locked_8966) = QCPP_ADDRESS (I (l_p), fld::holsterweaponinst2, 634180);
					QCPP_STOREP (I (l_locked_8966), I (l_inst));
					I (g::parm0) = I (l_wk);
					F (g::parm1) = 0.0f;
					QCPP_CALL (634184, 2, qct::WeaponIdToModel);
					I (l_locked_8966) = QCPP_ADDRESS (I (l_p), fld::holsterweaponmodel2, 634185);
					QCPP_STOREP (I (l_locked_8966), I (l_return));
					// else          { p.holsterweapon3 = wk; p.holsterweaponflags3 = 0; p.holsterweaponinst3 = inst; p.holsterweaponmodel3 = WeaponIdToModel(wk, 0); }
				}
				else
				{
					I (l_locked_8966) = QCPP_ADDRESS (I (l_p), fld::holsterweapon3, 634188);
					QCPP_STOREP (I (l_locked_8966), I (l_wk));
					I (l_locked_8966) = QCPP_ADDRESS (I (l_p), fld::holsterweaponflags3, 634190);
					QCPP_STOREP (I (l_locked_8966), I (616));
					I (l_locked_8966) = QCPP_ADDRESS (I (l_p), fld::holsterweaponinst3, 634192);
					QCPP_STOREP (I (l_locked_8966), I (l_inst));
					I (g::parm0) = I (l_wk);
					F (g::parm1) = 0.0f;
					QCPP_CALL (634196, 2, qct::WeaponIdToModel);
					I (l_locked_8966) = QCPP_ADDRESS (I (l_p), fld::holsterweaponmodel3, 634197);
					QCPP_STOREP (I (l_locked_8966), I (l_return));
					// slot = 3;
				}
				F (l_slot) = 3.0f;
				// }
			}
			F (l_k) = F (l_k) + 1.0f;
		}
		// AD_SyncWeaponModels(p);
		I (g::parm0) = I (l_p);
		QCPP_CALL (634203, 1, qct::AD_SyncWeaponModels);
		// bprint(sprintf("adweapons-vr: main %s (%g) %s; hips %s %s\n", WeaponIdToWeaponName(p.weapon), AD_UpgradeCode(p.weaponinst),
		I (g::parm0) = QCPP_LOAD (I (l_p), fld::weapon);
		QCPP_CALL (634205, 1, qct::WeaponIdToWeaponName);
		I (g::parm0) = QCPP_LOAD (I (l_p), fld::weaponinst);
		I (l_locked_8966) = I (g::return_);
		QCPP_CALL (634208, 1, qct::AD_UpgradeCode);
		// p.weaponmodel, p.holsterweaponmodel2, p.holsterweaponmodel3));
		I (g::parm3) = QCPP_LOAD (I (l_p), fld::weaponmodel);
		I (g::parm4) = QCPP_LOAD (I (l_p), fld::holsterweaponmodel2);
		I (g::parm5) = QCPP_LOAD (I (l_p), fld::holsterweaponmodel3);
		I (g::parm0) = PR_SetEngineString ("adweapons-vr: main %s (%g) %s; hips %s %s\n");
		I (g::parm1) = I (l_locked_8966);
		I (g::parm2) = I (l_return);
		QCPP_BUILTIN (634215, 6, 65); // sprintf
		I (g::parm0) = I (l_return);
		QCPP_BUILTIN (634217, 1, 21); // bprint
		// return;
		QCPP_RETURN (0, 634218);
		return;
	}
	// if(request == 95 || request == 102)
	F (l_locked_8966) = F (l_request) == 95.0f;
	F (l_locked_8967) = F (l_request) == 102.0f;
	F (l_locked_8966) = F (l_locked_8966) || F (l_locked_8967);
	if (I (l_locked_8966))
	{
		// if(!cvar_hget(cvarh_vr_ad_mounted))
		I (g::parm0) = I (g::cvarh_vr_ad_mounted);
		QCPP_BUILTIN (634224, 1, 241); // cvar_hget
		I (l_locked_8966) = I (g::return_);
		if (!I (l_locked_8966))
		{
			// bprint("adfred: Arcane Dimensions' data is not loaded\n");
			I (g::parm0) = PR_SetEngineString ("adfred: Arcane Dimensions' data is not loaded\n");
			QCPP_BUILTIN (634228, 1, 21); // bprint
			// return;
			QCPP_RETURN (0, 634229);
			return;
		}
		// entity fr = spawn();
		QCPP_BUILTIN (634230, 0, 13); // spawn
		I (l_fr) = I (l_return);
		// fr.classname = "vr_adfred_test";
		I (l_locked_8966) = QCPP_ADDRESS (I (l_fr), fld::classname, 634232);
		QCPP_STOREP (I (l_locked_8966), I (70772)); // "vr_adfred_test"
		// fr.owner = p;
		I (l_locked_8966) = QCPP_ADDRESS (I (l_fr), fld::owner, 634234);
		QCPP_STOREP (I (l_locked_8966), I (l_p));
		// vr_adfred_step = 0;
		F (g::vr_adfred_step) = 0.0f;
		// vr_adfred_ok = TRUE;
		I (g::vr_adfred_ok) = I (g::cVR_MainHand);
		// vr_adfred_gib = request == 102;
		F (g::vr_adfred_gib) = F (l_request) == 102.0f;
		// fr.think = VR_ADFred_Think;
		I (l_locked_8966) = QCPP_ADDRESS (I (l_fr), fld::think, 634239);
		QCPP_STOREP (I (l_locked_8966), I (g::VR_ADFred_Think));
		// fr.nextthink = time + 0.1;
		F (l_locked_8966) = F (g::time) + 0.100000001f;
		I (l_locked_8967) = QCPP_ADDRESS (I (l_fr), fld::nextthink, 634242);
		QCPP_STOREP (I (l_locked_8967), I (l_locked_8966));
		// return;
		QCPP_RETURN (0, 634244);
		return;
	}
	// if(request == 94)
	F (l_locked_8966) = F (l_request) == 94.0f;
	if (I (l_locked_8966))
	{
		// VR_ADXbow_Hold(p, cVR_MainHand);
		I (g::parm0) = I (l_p);
		I (g::parm1) = I (g::cVR_MainHand);
		QCPP_CALL (634249, 2, qct::VR_ADXbow_Hold);
		// VR_ADXbow_Hold(p, cVR_OffHand);
		I (g::parm0) = I (l_p);
		I (g::parm1) = I (g::cVR_OffHand);
		QCPP_CALL (634252, 2, qct::VR_ADXbow_Hold);
		// return;
		QCPP_RETURN (0, 634253);
		return;
	}
	// if(request == 93)
	F (l_locked_8966) = F (l_request) == 93.0f;
	if (I (l_locked_8966))
	{
		// if(!cvar_hget(cvarh_vr_ad_mounted))
		I (g::parm0) = I (g::cvarh_vr_ad_mounted);
		QCPP_BUILTIN (634257, 1, 241); // cvar_hget
		I (l_locked_8966) = I (g::return_);
		if (!I (l_locked_8966))
		{
			// bprint("adxb: Arcane Dimensions' data is not loaded\n");
			I (g::parm0) = PR_SetEngineString ("adxb: Arcane Dimensions' data is not loaded\n");
			QCPP_BUILTIN (634261, 1, 21); // bprint
			// return;
			QCPP_RETURN (0, 634262);
			return;
		}
		// AD_WeaponsOnDemand();
		QCPP_CALL (634263, 0, qct::AD_WeaponsOnDemand);
		// entity xb = spawn();
		QCPP_BUILTIN (634264, 0, 13); // spawn
		I (l_xb) = I (l_return);
		// xb.classname = "vr_adxb_test";
		I (l_locked_8966) = QCPP_ADDRESS (I (l_xb), fld::classname, 634266);
		QCPP_STOREP (I (l_locked_8966), I (70774)); // "vr_adxb_test"
		// xb.owner = p;
		I (l_locked_8966) = QCPP_ADDRESS (I (l_xb), fld::owner, 634268);
		QCPP_STOREP (I (l_locked_8966), I (l_p));
		// vr_adxb_step = 0;
		F (g::vr_adxb_step) = 0.0f;
		// vr_adxb_ok = TRUE;
		I (g::vr_adxb_ok) = I (g::cVR_MainHand);
		// vr_adxb_grip = cvar_hget(cvarh_vr_weapon_grip_mode);
		I (g::parm0) = I (g::cvarh_vr_weapon_grip_mode);
		QCPP_BUILTIN (634273, 1, 241); // cvar_hget
		I (g::vr_adxb_grip) = I (l_return);
		// cvar_set("vr_weapon_grip_mode", "1"); // (the gun stays in a hand not gripping; as it was again at the end)
		I (g::parm0) = qstr::vr_weapon_grip_mode.id ();
		I (g::parm1) = qstr::n1.id ();
		QCPP_BUILTIN (634277, 2, 49); // cvar_set
		// xb.think = VR_ADXbow_Think;
		I (l_locked_8966) = QCPP_ADDRESS (I (l_xb), fld::think, 634278);
		QCPP_STOREP (I (l_locked_8966), I (g::VR_ADXbow_Think));
		// xb.nextthink = time + 0.1;
		F (l_locked_8966) = F (g::time) + 0.100000001f;
		I (l_locked_8967) = QCPP_ADDRESS (I (l_xb), fld::nextthink, 634281);
		QCPP_STOREP (I (l_locked_8967), I (l_locked_8966));
		// return;
		QCPP_RETURN (0, 634283);
		return;
	}
	// if(request == 81 || request == 82)
	F (l_locked_8966) = F (l_request) == 81.0f;
	F (l_locked_8967) = F (l_request) == 82.0f;
	F (l_locked_8966) = F (l_locked_8966) || F (l_locked_8967);
	if (I (l_locked_8966))
	{
		// float grip = cvar_hget(cvarh_vr_weapon_grip_mode);
		I (g::parm0) = I (g::cvarh_vr_weapon_grip_mode);
		QCPP_BUILTIN (634289, 1, 241); // cvar_hget
		I (l_grip) = I (l_return);
		// cvar_set("vr_weapon_grip_mode", "1"); // (a weapon stays in a hand not gripping)
		I (g::parm0) = qstr::vr_weapon_grip_mode.id ();
		I (g::parm1) = qstr::n1.id ();
		QCPP_BUILTIN (634293, 2, 49); // cvar_set
		// p.ammo_shells = max(p.ammo_shells, 50);
		I (g::parm0) = QCPP_LOAD (I (l_p), fld::ammo_shells);
		F (g::parm1) = 50.0f;
		QCPP_BUILTIN (634296, 2, 58); // max
		I (l_locked_8966) = QCPP_ADDRESS (I (l_p), fld::ammo_shells, 634297);
		QCPP_STOREP (I (l_locked_8966), I (l_return));
		// p.ammo_cells = max(p.ammo_cells, 50);
		I (g::parm0) = QCPP_LOAD (I (l_p), fld::ammo_cells);
		F (g::parm1) = 50.0f;
		QCPP_BUILTIN (634301, 2, 58); // max
		I (l_locked_8966) = QCPP_ADDRESS (I (l_p), fld::ammo_cells, 634302);
		QCPP_STOREP (I (l_locked_8966), I (l_return));
		// VR_Test_BeginFlags("adweapons", VR_TEST_LOUD);
		I (g::parm0) = PR_SetEngineString ("adweapons");
		I (g::parm1) = I (g::cVR_MainHand);
		QCPP_CALL (634306, 2, qct::VR_Test_BeginFlags);
		// for(float c = 309; c <= 319; c++)
		F (l_c) = 309.0f;
		for (;;)
		{
			F (l_locked_8966) = F (l_c) <= 319.0f;
			if (!I (l_locked_8966))
				break;
			// entity w = VR_ADWeapons_Make(p, c, request == 81 ? 64 : 112 + (c - 309) * 24);
			F (l_locked_8966) = F (l_request) == 81.0f;
			if (I (l_locked_8966))
			{
				F (l_ternary_77521) = 64.0f;
			}
			else
			{
				F (l_locked_8966) = F (l_c) - 309.0f;
				F (l_locked_8966) = F (l_locked_8966) * 24.0f;
				F (l_ternary_77521) = 112.0f + F (l_locked_8966);
			}
			I (g::parm0) = I (l_p);
			I (g::parm1) = I (l_c);
			I (g::parm2) = I (l_ternary_77521);
			QCPP_CALL (634320, 3, qct::VR_ADWeapons_Make);
			I (l_w) = I (l_return);
			// if(w == world)
			F (l_locked_8966) = I (l_w) == I (g::world);
			if (I (l_locked_8966))
			{
				// c, cvar_hget(cvarh_vr_ad_upgrades), cvar_hget(cvarh_vr_ad_everywhere), cvar_hget(cvarh_vr_ad_rules)));
				I (g::parm0) = I (g::cvarh_vr_ad_upgrades);
				QCPP_BUILTIN (634325, 1, 241); // cvar_hget
				I (g::parm0) = I (g::cvarh_vr_ad_everywhere);
				I (l_locked_8966) = I (g::return_);
				QCPP_BUILTIN (634328, 1, 241); // cvar_hget
				I (g::parm0) = I (g::cvarh_vr_ad_rules);
				I (l_locked_8967) = I (g::return_);
				QCPP_BUILTIN (634331, 1, 241); // cvar_hget
				// clang-format off
				I(g::parm0) = PR_SetEngineString ("adweapons: %g not made (its scope: vr_ad_upgrades %g, vr_ad_everywhere %g, vr_ad_rules %g): FAIL\n");
				I(g::parm1) = I(l_c);
				I(g::parm2) = I(l_locked_8966);
				I(g::parm3) = I(l_locked_8967);
				I(g::parm4) = I(l_return);
				// clang-format on
				QCPP_BUILTIN (634337, 5, 65); // sprintf
				I (g::parm0) = I (l_return);
				QCPP_BUILTIN (634339, 1, 21); // bprint
				// vr_test_fail++;
				F (g::vr_test_fail) = F (g::vr_test_fail) + 1.0f;
				// continue;
				// if(request == 82)
			}
			else
			{
				F (l_locked_8966) = F (l_request) == 82.0f;
				if (I (l_locked_8966))
				{
					// continue;
					// string what = sprintf("%g %s", c, w.netname);
				}
				else
				{
					I (g::parm2) = QCPP_LOAD (I (l_w), fld::netname);
					I (g::parm0) = PR_SetEngineString ("%g %s");
					I (g::parm1) = I (l_c);
					QCPP_BUILTIN (634348, 3, 65); // sprintf
					I (l_what) = I (l_return);
					// VR_ADWeapons_Take(p, w);
					I (g::parm0) = I (l_p);
					I (g::parm1) = I (l_w);
					QCPP_CALL (634352, 2, qct::VR_ADWeapons_Take);
					// VR_Test_Count(VR_ADWeapons_Fire(p, what));
					I (g::parm0) = I (l_p);
					I (g::parm1) = I (l_what);
					QCPP_CALL (634355, 2, qct::VR_ADWeapons_Fire);
					I (g::parm0) = I (l_return);
					QCPP_CALL (634357, 1, qct::VR_Test_Count);
					// VRGiveEntWeapon(p, cVR_MainHand, WID_FIST, 0, 0);
					I (g::parm0) = I (l_p);
					I (g::parm1) = I (g::cVR_MainHand);
					F (g::parm2) = 0.0f;
					F (g::parm3) = 0.0f;
					F (g::parm4) = 0.0f;
					QCPP_CALL (634363, 5, qct::VRGiveEntWeapon);
					// }
				}
			}
			F (l_c) = F (l_c) + 1.0f;
		}
		// if(request == 82)
		F (l_locked_8966) = F (l_request) == 82.0f;
		if (I (l_locked_8966))
		{
			// entity wm = VR_ADWeapons_Make(p, 310, 400);
			I (g::parm0) = I (l_p);
			F (g::parm1) = 310.0f;
			F (g::parm2) = 400.0f;
			QCPP_CALL (634371, 3, qct::VR_ADWeapons_Make);
			I (l_wm) = I (l_return);
			// if(wm != world)
			F (l_locked_8966) = I (l_wm) != I (g::world);
			if (I (l_locked_8966))
			{
				// VR_ADWeapons_Take(p, wm);
				I (g::parm0) = I (l_p);
				I (g::parm1) = I (l_wm);
				QCPP_CALL (634377, 2, qct::VR_ADWeapons_Take);
			}
			// VR_ADWeapons_Report(p);
			I (g::parm0) = I (l_p);
			QCPP_CALL (634379, 1, qct::VR_ADWeapons_Report);
			// else
			// VR_Test_Verdict();
		}
		else
		{
			QCPP_CALL (634381, 0, qct::VR_Test_Verdict);
			// cvar_set("vr_weapon_grip_mode", ftos(grip));
		}
		I (g::parm0) = I (l_grip);
		QCPP_BUILTIN (634383, 1, 23); // ftos
		I (g::parm0) = qstr::vr_weapon_grip_mode.id ();
		I (g::parm1) = I (l_return);
		QCPP_BUILTIN (634386, 2, 49); // cvar_set
		// return;
		QCPP_RETURN (0, 634387);
		return;
	}
	// if(request == 83)
	F (l_locked_8966) = F (l_request) == 83.0f;
	if (I (l_locked_8966))
	{
		// VR_ADWeapons_Report(p);
		I (g::parm0) = I (l_p);
		QCPP_CALL (634391, 1, qct::VR_ADWeapons_Report);
		// return;
		QCPP_RETURN (0, 634392);
		return;
	}
	// if(request == 85)
	F (l_locked_8966) = F (l_request) == 85.0f;
	if (I (l_locked_8966))
	{
		// VRGiveEntWeapon(p, cVR_MainHand, WID_SUPER_SHOTGUN, 0, 2);
		I (g::parm0) = I (l_p);
		I (g::parm1) = I (g::cVR_MainHand);
		F (g::parm2) = 5.0f;
		F (g::parm3) = 0.0f;
		F (g::parm4) = 2.0f;
		QCPP_CALL (634400, 5, qct::VRGiveEntWeapon);
		// p.ammo_shells = 53;
		I (l_locked_8966) = QCPP_ADDRESS (I (l_p), fld::ammo_shells, 634401);
		QCPP_STOREP (I (l_locked_8966), I (717));
		// VR_ADWeapons_Report(p);
		I (g::parm0) = I (l_p);
		QCPP_CALL (634404, 1, qct::VR_ADWeapons_Report);
		// return;
		QCPP_RETURN (0, 634405);
		return;
	}
	// if(request == 86)
	F (l_locked_8966) = F (l_request) == 86.0f;
	if (I (l_locked_8966))
	{
		// makevectors('0 1 0' * p.v_viewangle_y);
		I (l_locked_8966) = QCPP_LOAD (I (l_p), fld::v_viewangle_y);
		QCPP_MULVF (g::parm0, 53614, l_locked_8966);
		QCPP_BUILTIN (634410, 1, 2); // makevectors
		// vector at = p.origin + v_forward * cvar_hget(cvarh_vr_test_spawn_dist);
		QCPP_LOADV (l_locked_8923, I (l_p), fld::origin);
		I (g::parm0) = I (g::cvarh_vr_test_spawn_dist);
		QCPP_BUILTIN (634413, 1, 241); // cvar_hget
		QCPP_MULVF (86800, g::v_forward, l_return);
		QCPP_VADD (l_at, l_locked_8923, 86800);
		// entity n = world;
		I (l_n) = I (g::world);
		// float best = 4096;
		F (l_best) = 4096.0f;
		// for(entity e3 = nextent(world); e3; e3 = nextent(e3))
		I (g::parm0) = I (g::world);
		QCPP_BUILTIN (634419, 1, 41); // nextent
		I (l_e3) = I (l_return);
		for (;;)
		{
			if (!I (l_e3))
				break;
			// string k = substring(e3.classname, 0, 5);
			I (g::parm0) = QCPP_LOAD (I (l_e3), fld::classname);
			F (g::parm1) = 0.0f;
			F (g::parm2) = 5.0f;
			QCPP_BUILTIN (634425, 3, 62); // substring
			I (l_k_77530) = I (l_return);
			// if(e3.modelindex > 0 && (k == "item_" || k == "weapo" || e3.classname == "thrown_weapon" ||
			I (l_locked_8966) = QCPP_LOAD (I (l_e3), fld::modelindex);
			F (l_locked_8966) = F (l_locked_8966) > 0.0f;
			if (I (l_locked_8966))
			{
				F (l_locked_8967) = QCPP_SEQ (I (l_k_77530), I (70778)); // "item_"
				F (l_locked_8968) = QCPP_SEQ (I (l_k_77530), I (70779)); // "weapo"
				F (l_locked_8967) = F (l_locked_8967) || F (l_locked_8968);
				if (!I (l_locked_8967))
				{
					I (l_locked_8968) = QCPP_LOAD (I (l_e3), fld::classname);
					F (l_locked_8968) = QCPP_SEQ (I (l_locked_8968), I (53762)); // "thrown_weapon"
				}
				F (l_locked_8967) = F (l_locked_8967) || F (l_locked_8968);
				if (!I (l_locked_8967))
				{
					// ((e3.flags & FL_MONSTER) && e3.health > 0)) &&
					I (l_locked_8968) = QCPP_LOAD (I (l_e3), fld::flags);
					F (l_locked_8968) = (float)((int)F (l_locked_8968) & (int)F (g::FL_MONSTER_));
					F (l_locked_8969) = F (l_locked_8968) != 0.0f;
					if (I (l_locked_8969))
					{
						I (l_locked_8969) = QCPP_LOAD (I (l_e3), fld::health);
						F (l_locked_8969) = F (l_locked_8969) > 0.0f;
					}
					F (l_locked_8968) = F (l_locked_8968) && F (l_locked_8969);
				}
				F (l_locked_8967) = F (l_locked_8967) || F (l_locked_8968);
			}
			F (l_locked_8966) = F (l_locked_8966) && F (l_locked_8967);
			if (I (l_locked_8966))
			{
				// vlen(e3.origin - at) < best)
				QCPP_LOADV (l_locked_8923, I (l_e3), fld::origin);
				QCPP_VSUB (g::parm0, l_locked_8923, l_at);
				QCPP_BUILTIN (634450, 1, 11); // vlen
				F (l_locked_8967) = F (l_return) < F (l_best);
			}
			F (l_locked_8966) = F (l_locked_8966) && F (l_locked_8967);
			if (I (l_locked_8966))
			{
				// n = e3;
				I (l_n) = I (l_e3);
				// best = vlen(e3.origin - at);
				QCPP_LOADV (l_locked_8923, I (l_e3), fld::origin);
				QCPP_VSUB (g::parm0, l_locked_8923, l_at);
				QCPP_BUILTIN (634457, 1, 11); // vlen
				I (l_best) = I (l_return);
			}
			// }
			I (g::parm0) = I (l_e3);
			QCPP_BUILTIN (634460, 1, 41); // nextent
			I (l_e3) = I (l_return);
		}
		// if(n == world)
		F (l_locked_8966) = I (l_n) == I (g::world);
		if (I (l_locked_8966))
		{
			// bprint(sprintf("adspawn: %g: nothing made: FAIL\n", cvar_hget(cvarh_vr_test_spawn)));
			I (g::parm0) = I (g::cvarh_vr_test_spawn);
			QCPP_BUILTIN (634466, 1, 241); // cvar_hget
			I (g::parm0) = PR_SetEngineString ("adspawn: %g: nothing made: FAIL\n");
			I (g::parm1) = I (l_return);
			QCPP_BUILTIN (634469, 2, 65); // sprintf
			I (g::parm0) = I (l_return);
			QCPP_BUILTIN (634471, 1, 21); // bprint
			// return;
			QCPP_RETURN (0, 634472);
			return;
		}
		// vector mid = (n.absmin + n.absmax) * 0.5;
		QCPP_LOADV (l_locked_8923, I (l_n), fld::absmin);
		QCPP_LOADV (86800, I (l_n), fld::absmax);
		QCPP_VADD (l_locked_8923, l_locked_8923, 86800);
		QCPP_MULVF (l_mid, l_locked_8923, 908);
		// vector flat = mid - p.origin;
		QCPP_LOADV (l_locked_8923, I (l_p), fld::origin);
		QCPP_VSUB (l_flat, l_mid, l_locked_8923);
		// float dz = flat_z;
		I (l_dz) = I (l_flat_z);
		// flat_z = 0;
		F (l_flat_z) = 0.0f;
		// float dist = vlen(flat);
		QCPP_VSTORE (g::parm0, l_flat);
		QCPP_BUILTIN (634482, 1, 11); // vlen
		I (l_dist) = I (l_return);
		// float ahead = dist > 0 ? (flat * v_forward) / dist : 0;
		F (l_locked_8966) = F (l_dist) > 0.0f;
		if (I (l_locked_8966))
		{
			F (l_locked_8966) = QCPP_DOT (l_flat, g::v_forward);
			F (l_ternary_77540) = F (l_locked_8966) / F (l_dist);
		}
		else
		{
			F (l_ternary_77540) = 0.0f;
		}
		I (l_ahead) = I (l_ternary_77540);
		// float near = (dist < max(128, cvar_hget(cvarh_vr_test_spawn_dist) + 64) && ahead > 0.7 && fabs(dz) < 64);
		I (g::parm0) = I (g::cvarh_vr_test_spawn_dist);
		QCPP_BUILTIN (634492, 1, 241); // cvar_hget
		F (l_locked_8966) = F (l_return) + 64.0f;
		F (g::parm0) = 128.0f;
		I (g::parm1) = I (l_locked_8966);
		QCPP_BUILTIN (634496, 2, 58); // max
		F (l_locked_8966) = F (l_dist) < F (l_return);
		F (l_locked_8967) = F (l_ahead) > 0.699999988f;
		F (l_locked_8966) = F (l_locked_8966) && F (l_locked_8967);
		if (I (l_locked_8966))
		{
			I (g::parm0) = I (l_dz);
			QCPP_BUILTIN (634502, 1, 37); // fabs
			F (l_locked_8967) = F (l_return) < 64.0f;
		}
		F (l_near) = F (l_locked_8966) && F (l_locked_8967);
		// bprint(sprintf("adspawn: %g: %s (%s) at %g ahead x%g, height %g: %s\n", cvar_hget(cvarh_vr_test_spawn), n.classname, n.model,
		I (g::parm0) = I (g::cvarh_vr_test_spawn);
		QCPP_BUILTIN (634506, 1, 241); // cvar_hget
		// rint(dist), rint(ahead * 100) / 100, rint(dz), near ? "PASS" : "FAIL"));
		I (g::parm0) = I (l_dist);
		I (l_locked_8966) = I (g::return_);
		QCPP_BUILTIN (634509, 1, 32); // rint
		F (g::parm0) = F (l_ahead) * 100.0f;
		I (l_locked_8967) = I (g::return_);
		QCPP_BUILTIN (634512, 1, 32); // rint
		F (l_locked_8968) = F (l_return) / 100.0f;
		I (g::parm0) = I (l_dz);
		QCPP_BUILTIN (634515, 1, 32); // rint
		F (l_locked_8969) = F (l_near) != 0.0f;
		I (86834) = I (g::return_);
		if (I (l_locked_8969))
		{
			I (l_ternary_77542) = qstr::pass.id ();
		}
		else
		{
			I (l_ternary_77542) = I (53507); // "FAIL"
		}
		I (g::parm2) = QCPP_LOAD (I (l_n), fld::classname);
		I (g::parm3) = QCPP_LOAD (I (l_n), fld::model);
		I (g::parm0) = PR_SetEngineString ("adspawn: %g: %s (%s) at %g ahead x%g, height %g: %s\n");
		I (g::parm1) = I (l_locked_8966);
		I (g::parm4) = I (l_locked_8967);
		I (g::parm5) = I (l_locked_8968);
		I (g::parm6) = I (86834);
		I (g::parm7) = I (l_ternary_77542);
		QCPP_BUILTIN (634530, 8, 65); // sprintf
		I (g::parm0) = I (l_return);
		QCPP_BUILTIN (634532, 1, 21); // bprint
		// if(near)
		F (l_locked_8966) = F (l_near) != 0.0f;
		if (I (l_locked_8966))
		{
			// remove(n);
			I (g::parm0) = I (l_n);
			QCPP_BUILTIN (634536, 1, 14); // remove
		}
		// return;
		QCPP_RETURN (0, 634537);
		return;
	}
	// if(request == 84)
	F (l_locked_8966) = F (l_request) == 84.0f;
	if (I (l_locked_8966))
	{
		// float grip2 = cvar_hget(cvarh_vr_weapon_grip_mode);
		I (g::parm0) = I (g::cvarh_vr_weapon_grip_mode);
		QCPP_BUILTIN (634541, 1, 241); // cvar_hget
		I (l_grip2) = I (l_return);
		// cvar_set("vr_weapon_grip_mode", "1");
		I (g::parm0) = qstr::vr_weapon_grip_mode.id ();
		I (g::parm1) = qstr::n1.id ();
		QCPP_BUILTIN (634545, 2, 49); // cvar_set
		// bprint(sprintf("adweapons: the main hand fires: %s\n", VR_ADWeapons_Fire(p, "held") ? "PASS" : "FAIL"));
		I (g::parm0) = I (l_p);
		I (g::parm1) = qstr::held.id ();
		QCPP_CALL (634548, 2, qct::VR_ADWeapons_Fire);
		F (l_locked_8966) = F (l_return) != 0.0f;
		if (I (l_locked_8966))
		{
			I (l_ternary_77544) = qstr::pass.id ();
		}
		else
		{
			I (l_ternary_77544) = I (53507); // "FAIL"
		}
		I (g::parm0) = PR_SetEngineString ("adweapons: the main hand fires: %s\n");
		I (g::parm1) = I (l_ternary_77544);
		QCPP_BUILTIN (634556, 2, 65); // sprintf
		I (g::parm0) = I (l_return);
		QCPP_BUILTIN (634558, 1, 21); // bprint
		// cvar_set("vr_weapon_grip_mode", ftos(grip2));
		I (g::parm0) = I (l_grip2);
		QCPP_BUILTIN (634560, 1, 23); // ftos
		I (g::parm0) = qstr::vr_weapon_grip_mode.id ();
		I (g::parm1) = I (l_return);
		QCPP_BUILTIN (634563, 2, 49); // cvar_set
		// return;
		QCPP_RETURN (0, 634564);
		return;
	}
	// if(request == 92)
	F (l_locked_8966) = F (l_request) == 92.0f;
	if (I (l_locked_8966))
	{
		// entity sh = world;
		I (l_sh) = I (g::world);
		// float shd = 2048;
		F (l_shd) = 2048.0f;
		// for(entity e92 = findflags(world, flags, FL_MONSTER); e92; e92 = findflags(e92, flags, FL_MONSTER))
		I (g::parm0) = I (g::world);
		I (g::parm1) = I (g::flags);
		I (g::parm2) = I (g::FL_MONSTER_);
		QCPP_BUILTIN (634572, 3, 304); // findflags
		I (l_e92) = I (l_return);
		for (;;)
		{
			if (!I (l_e92))
				break;
			// float k92 = e92.ad_classtype;
			I (l_k92) = QCPP_LOAD (I (l_e92), fld::ad_classtype);
			// if(e92.health > 0 && vlen(e92.origin - p.origin) < shd && (k92 == ad_CT_MONPYRO || k92 == ad_CT_MONFUMIGATOR ||
			I (l_locked_8966) = QCPP_LOAD (I (l_e92), fld::health);
			F (l_locked_8966) = F (l_locked_8966) > 0.0f;
			if (I (l_locked_8966))
			{
				QCPP_LOADV (l_locked_8923, I (l_e92), fld::origin);
				QCPP_LOADV (86800, I (l_p), fld::origin);
				QCPP_VSUB (g::parm0, l_locked_8923, 86800);
				QCPP_BUILTIN (634582, 1, 11); // vlen
				F (l_locked_8967) = F (l_return) < F (l_shd);
			}
			F (l_locked_8966) = F (l_locked_8966) && F (l_locked_8967);
			if (I (l_locked_8966))
			{
				F (l_locked_8967) = F (l_k92) == F (g::ad_CT_MONPYRO);
				F (l_locked_8968) = F (l_k92) == F (g::ad_CT_MONFUMIGATOR);
				F (l_locked_8967) = F (l_locked_8967) || F (l_locked_8968);
				// k92 == ad_CT_MONARMYPLASMA || k92 == ad_CT_MONELIMATOR || k92 == ad_CT_MONCENTURION))
				F (l_locked_8968) = F (l_k92) == F (g::ad_CT_MONARMYPLASMA);
				F (l_locked_8967) = F (l_locked_8967) || F (l_locked_8968);
				F (l_locked_8968) = F (l_k92) == F (g::ad_CT_MONELIMATOR);
				F (l_locked_8967) = F (l_locked_8967) || F (l_locked_8968);
				F (l_locked_8968) = F (l_k92) == F (g::ad_CT_MONCENTURION);
				F (l_locked_8967) = F (l_locked_8967) || F (l_locked_8968);
			}
			F (l_locked_8966) = F (l_locked_8966) && F (l_locked_8967);
			if (I (l_locked_8966))
			{
				// sh = e92;
				I (l_sh) = I (l_e92);
				// shd = vlen(e92.origin - p.origin);
				QCPP_LOADV (l_locked_8923, I (l_e92), fld::origin);
				QCPP_LOADV (86800, I (l_p), fld::origin);
				QCPP_VSUB (g::parm0, l_locked_8923, 86800);
				QCPP_BUILTIN (634601, 1, 11); // vlen
				I (l_shd) = I (l_return);
			}
			// }
			I (g::parm0) = I (l_e92);
			I (g::parm1) = I (g::flags);
			I (g::parm2) = I (g::FL_MONSTER_);
			QCPP_BUILTIN (634606, 3, 304); // findflags
			I (l_e92) = I (l_return);
		}
		// if(sh == world)
		F (l_locked_8966) = I (l_sh) == I (g::world);
		if (I (l_locked_8966))
		{
			// bprint("adfx: no AD pyro, fumigator or plasma soldier near\n");
			I (g::parm0) = PR_SetEngineString ("adfx: no AD pyro, fumigator or plasma soldier near\n");
			QCPP_BUILTIN (634612, 1, 21); // bprint
			// return;
			QCPP_RETURN (0, 634613);
			return;
		}
		// entity tg = world;
		I (l_tg) = I (g::world);
		// float tgd = 1024;
		F (l_tgd) = 1024.0f;
		// for(entity t92 = findflags(world, flags, FL_MONSTER); t92; t92 = findflags(t92, flags, FL_MONSTER))
		I (g::parm0) = I (g::world);
		I (g::parm1) = I (g::flags);
		I (g::parm2) = I (g::FL_MONSTER_);
		QCPP_BUILTIN (634619, 3, 304); // findflags
		I (l_t92) = I (l_return);
		for (;;)
		{
			if (!I (l_t92))
				break;
			// if(t92 != sh && t92.takedamage && vlen(t92.origin - sh.origin) < tgd)
			F (l_locked_8966) = I (l_t92) != I (l_sh);
			I (l_locked_8967) = QCPP_LOAD (I (l_t92), fld::takedamage);
			F (l_locked_8966) = F (l_locked_8966) && F (l_locked_8967);
			if (I (l_locked_8966))
			{
				QCPP_LOADV (l_locked_8923, I (l_t92), fld::origin);
				QCPP_LOADV (86800, I (l_sh), fld::origin);
				QCPP_VSUB (g::parm0, l_locked_8923, 86800);
				QCPP_BUILTIN (634629, 1, 11); // vlen
				F (l_locked_8967) = F (l_return) < F (l_tgd);
			}
			F (l_locked_8966) = F (l_locked_8966) && F (l_locked_8967);
			if (I (l_locked_8966))
			{
				// tg = t92;
				I (l_tg) = I (l_t92);
				// tgd = vlen(t92.origin - sh.origin);
				QCPP_LOADV (l_locked_8923, I (l_t92), fld::origin);
				QCPP_LOADV (86800, I (l_sh), fld::origin);
				QCPP_VSUB (g::parm0, l_locked_8923, 86800);
				QCPP_BUILTIN (634637, 1, 11); // vlen
				I (l_tgd) = I (l_return);
			}
			// }
			I (g::parm0) = I (l_t92);
			I (g::parm1) = I (g::flags);
			I (g::parm2) = I (g::FL_MONSTER_);
			QCPP_BUILTIN (634642, 3, 304); // findflags
			I (l_t92) = I (l_return);
		}
		// makevectors(sh.angles);
		QCPP_LOADV (g::parm0, I (l_sh), fld::angles);
		QCPP_BUILTIN (634646, 1, 2); // makevectors
		// vector from92 = sh.origin + '0 0 12' + v_forward * 16;
		QCPP_LOADV (l_locked_8923, I (l_sh), fld::origin);
		QCPP_VADD (l_locked_8923, l_locked_8923, 24752);
		QCPP_MULVF (86800, g::v_forward, 621);
		QCPP_VADD (l_from92, l_locked_8923, 86800);
		// vector to92 = tg != world ? (tg.absmin + tg.absmax) * 0.5 : from92 + v_forward * 200;
		F (l_locked_8966) = I (l_tg) != I (g::world);
		if (I (l_locked_8966))
		{
			QCPP_LOADV (l_locked_8923, I (l_tg), fld::absmin);
			QCPP_LOADV (86800, I (l_tg), fld::absmax);
			QCPP_VADD (l_locked_8923, l_locked_8923, 86800);
			QCPP_MULVF (l_ternary_77558, l_locked_8923, 908);
		}
		else
		{
			QCPP_MULVF (l_locked_8923, g::v_forward, 9364);
			QCPP_VADD (l_ternary_77558, l_from92, l_locked_8923);
		}
		QCPP_VSTORE (l_to92, l_ternary_77558);
		// vector dir92 = normalize(to92 - from92);
		QCPP_VSUB (g::parm0, l_to92, l_from92);
		QCPP_BUILTIN (634662, 1, 8); // normalize
		QCPP_VSTORE (l_dir92, l_return);
		// sh.angles_y = vectoyaw(dir92);
		QCPP_VSTORE (g::parm0, l_dir92);
		QCPP_BUILTIN (634665, 1, 12); // vectoyaw
		I (l_locked_8966) = QCPP_ADDRESS (I (l_sh), fld::angles_y, 634666);
		QCPP_STOREP (I (l_locked_8966), I (l_return));
		// entity os92 = self;
		I (l_os92) = I (g::self);
		// self = sh;
		I (g::self) = I (l_sh);
		// if(sh.ad_classtype == ad_CT_MONPYRO || sh.ad_classtype == ad_CT_MONFUMIGATOR)
		I (l_locked_8966) = QCPP_LOAD (I (l_sh), fld::ad_classtype);
		F (l_locked_8966) = F (l_locked_8966) == F (g::ad_CT_MONPYRO);
		if (!I (l_locked_8966))
		{
			I (l_locked_8967) = QCPP_LOAD (I (l_sh), fld::ad_classtype);
			F (l_locked_8967) = F (l_locked_8967) == F (g::ad_CT_MONFUMIGATOR);
		}
		F (l_locked_8966) = F (l_locked_8966) || F (l_locked_8967);
		if (I (l_locked_8966))
		{
			// ad_pyroflame_spawn(from92, dir92);
			QCPP_VSTORE (g::parm0, l_from92);
			QCPP_VSTORE (g::parm1, l_dir92);
			QCPP_CALL (634679, 2, qct::ad_pyroflame_spawn);
			// if(tg != world && tg.health > 0 && (tg.flags & FL_ONGROUND))
			F (l_locked_8966) = I (l_tg) != I (g::world);
			if (I (l_locked_8966))
			{
				I (l_locked_8967) = QCPP_LOAD (I (l_tg), fld::health);
				F (l_locked_8967) = F (l_locked_8967) > 0.0f;
			}
			F (l_locked_8966) = F (l_locked_8966) && F (l_locked_8967);
			if (I (l_locked_8966))
			{
				I (l_locked_8967) = QCPP_LOAD (I (l_tg), fld::flags);
				F (l_locked_8967) = (float)((int)F (l_locked_8967) & (int)F (g::FL_ONGROUND_));
			}
			F (l_locked_8966) = F (l_locked_8966) && F (l_locked_8967);
			if (I (l_locked_8966))
			{
				// tg.flags = tg.flags - FL_ONGROUND;
				I (l_locked_8966) = QCPP_LOAD (I (l_tg), fld::flags);
				F (l_locked_8966) = F (l_locked_8966) - F (g::FL_ONGROUND_);
				I (l_locked_8967) = QCPP_ADDRESS (I (l_tg), fld::flags, 634692);
				QCPP_STOREP (I (l_locked_8967), I (l_locked_8966));
				// tg.velocity_z = 80;
				I (l_locked_8966) = QCPP_ADDRESS (I (l_tg), fld::velocity_z, 634694);
				QCPP_STOREP (I (l_locked_8966), I (17595));
			}
			// else
			// ad_launch_plasma(from92, dir92, sh.ad_classtype, ad_SPEED_PLASMA);
		}
		else
		{
			I (g::parm2) = QCPP_LOAD (I (l_sh), fld::ad_classtype);
			QCPP_VSTORE (g::parm0, l_from92);
			QCPP_VSTORE (g::parm1, l_dir92);
			I (g::parm3) = I (g::ad_SPEED_PLASMA);
			QCPP_CALL (634701, 4, qct::ad_launch_plasma);
			// ad_newmis.velocity = dir92 * ad_SPEED_PLASMA;
			QCPP_MULVF (l_locked_8923, l_dir92, g::ad_SPEED_PLASMA);
			I (l_locked_8966) = QCPP_ADDRESS (I (g::ad_newmis), fld::velocity, 634703);
			QCPP_STOREPV (I (l_locked_8966), l_locked_8923);
			// ad_newmis.angles = vectoangles(ad_newmis.velocity);
			QCPP_LOADV (g::parm0, I (g::ad_newmis), fld::velocity);
			QCPP_BUILTIN (634706, 1, 44); // vectoangles
			I (l_locked_8966) = QCPP_ADDRESS (I (g::ad_newmis), fld::angles, 634707);
			QCPP_STOREPV (I (l_locked_8966), l_return);
			// self = os92;
		}
		I (g::self) = I (l_os92);
		// tg.health, tg.takedamage, tg.vr_adpoison != world));
		I (l_locked_8966) = QCPP_LOAD (I (l_tg), fld::vr_adpoison);
		F (l_locked_8966) = I (l_locked_8966) != I (g::world);
		I (g::parm1) = QCPP_LOAD (I (l_sh), fld::classname);
		I (g::parm2) = QCPP_LOAD (I (l_tg), fld::classname);
		I (g::parm3) = QCPP_LOAD (I (l_tg), fld::health);
		I (g::parm4) = QCPP_LOAD (I (l_tg), fld::takedamage);
		I (g::parm0) = PR_SetEngineString ("adfx: %s fires at %s (health %g, takedamage %g, poisoned %g)\n");
		I (g::parm5) = I (l_locked_8966);
		QCPP_BUILTIN (634718, 6, 65); // sprintf
		I (g::parm0) = I (l_return);
		QCPP_BUILTIN (634720, 1, 22); // dprint
		// return;
		QCPP_RETURN (0, 634721);
		return;
	}
	// if(request == 90)
	F (l_locked_8966) = F (l_request) == 90.0f;
	if (I (l_locked_8966))
	{
		// if(!cvar_hget(cvarh_vr_ad_mounted))
		I (g::parm0) = I (g::cvarh_vr_ad_mounted);
		QCPP_BUILTIN (634725, 1, 241); // cvar_hget
		I (l_locked_8966) = I (g::return_);
		if (!I (l_locked_8966))
		{
			// bprint("adgun shots: Arcane Dimensions' data is not loaded\n");
			I (g::parm0) = PR_SetEngineString ("adgun shots: Arcane Dimensions' data is not loaded\n");
			QCPP_BUILTIN (634729, 1, 21); // bprint
			// return;
			QCPP_RETURN (0, 634730);
			return;
		}
		// AD_WeaponsOnDemand();
		QCPP_CALL (634731, 0, qct::AD_WeaponsOnDemand);
		// entity e90 = spawn();
		QCPP_BUILTIN (634732, 0, 13); // spawn
		I (l_e90) = I (l_return);
		// e90.classname = "vr_adgun_test";
		I (l_locked_8966) = QCPP_ADDRESS (I (l_e90), fld::classname, 634734);
		QCPP_STOREP (I (l_locked_8966), I (70786)); // "vr_adgun_test"
		// e90.owner = p;
		I (l_locked_8966) = QCPP_ADDRESS (I (l_e90), fld::owner, 634736);
		QCPP_STOREP (I (l_locked_8966), I (l_p));
		// vr_adgun_t90_phase = 0;
		F (g::vr_adgun_t90_phase) = 0.0f;
		// vr_adgun_test_step = 0;
		F (g::vr_adgun_test_step) = 0.0f;
		// VR_Test_BeginFlags("adgun shots", VR_TEST_LOUD);
		I (g::parm0) = PR_SetEngineString ("adgun shots");
		I (g::parm1) = I (g::cVR_MainHand);
		QCPP_CALL (634742, 2, qct::VR_Test_BeginFlags);
		// vr_adgun_test_grip = cvar_hget(cvarh_vr_weapon_grip_mode);
		I (g::parm0) = I (g::cvarh_vr_weapon_grip_mode);
		QCPP_BUILTIN (634744, 1, 241); // cvar_hget
		I (g::vr_adgun_test_grip) = I (l_return);
		// cvar_set("vr_weapon_grip_mode", "1");
		I (g::parm0) = qstr::vr_weapon_grip_mode.id ();
		I (g::parm1) = qstr::n1.id ();
		QCPP_BUILTIN (634748, 2, 49); // cvar_set
		// e90.think = VR_ADGun_ShotsTestThink;
		I (l_locked_8966) = QCPP_ADDRESS (I (l_e90), fld::think, 634749);
		QCPP_STOREP (I (l_locked_8966), I (g::VR_ADGun_ShotsTestThink));
		// e90.nextthink = time + 0.1;
		F (l_locked_8966) = F (g::time) + 0.100000001f;
		I (l_locked_8967) = QCPP_ADDRESS (I (l_e90), fld::nextthink, 634752);
		QCPP_STOREP (I (l_locked_8967), I (l_locked_8966));
		// bprint("adgun shots: the launchers' and plasma guns' shots from your main hand\n");
		I (g::parm0) = PR_SetEngineString ("adgun shots: the launchers' and plasma guns' shots from your main hand\n");
		QCPP_BUILTIN (634755, 1, 21); // bprint
		// return;
		QCPP_RETURN (0, 634756);
		return;
	}
	// if(request == 70)
	F (l_locked_8966) = F (l_request) == 70.0f;
	if (I (l_locked_8966))
	{
		// if(!cvar_hget(cvarh_vr_ad_mounted))
		I (g::parm0) = I (g::cvarh_vr_ad_mounted);
		QCPP_BUILTIN (634760, 1, 241); // cvar_hget
		I (l_locked_8966) = I (g::return_);
		if (!I (l_locked_8966))
		{
			// bprint("adgun test: Arcane Dimensions' data is not loaded (its guns' models are its monsters')\n");
			I (g::parm0) = PR_SetEngineString (
			    "adgun test: Arcane Dimensions' data is not loaded (its guns' models are its monsters')\n");
			QCPP_BUILTIN (634764, 1, 21); // bprint
			// return;
			QCPP_RETURN (0, 634765);
			return;
		}
		// AD_WeaponsOnDemand(); // (the sounds AD's soldiers precache where they are: none here)
		QCPP_CALL (634766, 0, qct::AD_WeaponsOnDemand);
		// entity e = spawn();
		QCPP_BUILTIN (634767, 0, 13); // spawn
		I (l_e) = I (l_return);
		// e.classname = "vr_adgun_test";
		I (l_locked_8966) = QCPP_ADDRESS (I (l_e), fld::classname, 634769);
		QCPP_STOREP (I (l_locked_8966), I (70786)); // "vr_adgun_test"
		// e.owner = p;
		I (l_locked_8966) = QCPP_ADDRESS (I (l_e), fld::owner, 634771);
		QCPP_STOREP (I (l_locked_8966), I (l_p));
		// vr_adgun_test_index = 0;
		F (g::vr_adgun_test_index) = 0.0f;
		// vr_adgun_test_step = 0;
		F (g::vr_adgun_test_step) = 0.0f;
		// VR_Test_BeginFlags("adgun test", VR_TEST_LOUD);
		I (g::parm0) = PR_SetEngineString ("adgun test");
		I (g::parm1) = I (g::cVR_MainHand);
		QCPP_CALL (634777, 2, qct::VR_Test_BeginFlags);
		// vr_adgun_test_grip = cvar_hget(cvarh_vr_weapon_grip_mode);
		I (g::parm0) = I (g::cvarh_vr_weapon_grip_mode);
		QCPP_BUILTIN (634779, 1, 241); // cvar_hget
		I (g::vr_adgun_test_grip) = I (l_return);
		// cvar_set("vr_weapon_grip_mode", "1"); // (as it was again at the end)
		I (g::parm0) = qstr::vr_weapon_grip_mode.id ();
		I (g::parm1) = qstr::n1.id ();
		QCPP_BUILTIN (634783, 2, 49); // cvar_set
		// e.think = VR_ADGun_TestThink;
		I (l_locked_8966) = QCPP_ADDRESS (I (l_e), fld::think, 634784);
		QCPP_STOREP (I (l_locked_8966), I (g::VR_ADGun_TestThink));
		// e.nextthink = time + 0.1;
		F (l_locked_8966) = F (g::time) + 0.100000001f;
		I (l_locked_8967) = QCPP_ADDRESS (I (l_e), fld::nextthink, 634787);
		QCPP_STOREP (I (l_locked_8967), I (l_locked_8966));
		// bprint("adgun test: each gun fired from your main hand at a target ahead\n");
		I (g::parm0) = PR_SetEngineString ("adgun test: each gun fired from your main hand at a target ahead\n");
		QCPP_BUILTIN (634790, 1, 21); // bprint
		// return;
		QCPP_RETURN (0, 634791);
		return;
	}
	// if(request == 71)
	F (l_locked_8966) = F (l_request) == 71.0f;
	if (I (l_locked_8966))
	{
		// VR_Test_BeginFlags("adgun drop", VR_TEST_LOUD);
		I (g::parm0) = PR_SetEngineString ("adgun drop");
		I (g::parm1) = I (g::cVR_MainHand);
		QCPP_CALL (634796, 2, qct::VR_Test_BeginFlags);
		// makevectors(p.angles);
		QCPP_LOADV (g::parm0, I (l_p), fld::angles);
		QCPP_BUILTIN (634798, 1, 2); // makevectors
		// entity s = spawn();
		QCPP_BUILTIN (634799, 0, 13); // spawn
		I (l_s) = I (l_return);
		// setorigin(s, p.origin + v_forward * 96);
		QCPP_LOADV (l_locked_8923, I (l_p), fld::origin);
		QCPP_MULVF (86800, g::v_forward, 1263);
		QCPP_VADD (l_locked_8923, l_locked_8923, 86800);
		I (g::parm0) = I (l_s);
		QCPP_VSTORE (g::parm1, l_locked_8923);
		QCPP_BUILTIN (634806, 2, 3); // setorigin
		// s.angles = p.angles;
		QCPP_LOADV (l_locked_8923, I (l_p), fld::angles);
		I (l_locked_8966) = QCPP_ADDRESS (I (l_s), fld::angles, 634808);
		QCPP_STOREPV (I (l_locked_8966), l_locked_8923);
		// entity oldSelf = self;
		I (l_oldSelf) = I (g::self);
		// for(float ci = 0; ci < 8; ci++)
		F (l_ci) = 0.0f;
		for (;;)
		{
			F (l_locked_8966) = F (l_ci) < 8.0f;
			if (!I (l_locked_8966))
				break;
			// float wid = VR_ADGun_ForClass(ci == 0 ? ad_CT_MONARMYROCKET : (ci == 1 ? ad_CT_MONARMYGRENADE :
			F (l_locked_8966) = F (l_ci) == 0.0f;
			if (I (l_locked_8966))
			{
				I (l_ternary_77571) = I (g::ad_CT_MONARMYROCKET);
			}
			else
			{
				F (l_locked_8966) = F (l_ci) == 1.0f;
				if (I (l_locked_8966))
				{
					I (l_ternary_77572) = I (g::ad_CT_MONARMYGRENADE);
					// (ci == 2 ? ad_CT_MONARMYPLASMA : (ci == 3 ? ad_CT_MONDEFENDER : (ci == 4 ? ad_CT_MONELIMATOR :
				}
				else
				{
					F (l_locked_8966) = F (l_ci) == 2.0f;
					if (I (l_locked_8966))
					{
						I (l_ternary_77573) = I (g::ad_CT_MONARMYPLASMA);
					}
					else
					{
						F (l_locked_8966) = F (l_ci) == 3.0f;
						if (I (l_locked_8966))
						{
							I (l_ternary_77574) = I (g::ad_CT_MONDEFENDER);
						}
						else
						{
							F (l_locked_8966) = F (l_ci) == 4.0f;
							if (I (l_locked_8966))
							{
								I (l_ternary_77575) = I (g::ad_CT_MONELIMATOR);
								// (ci == 5 ? ad_CT_MONCENTURION : (ci == 6 ? ad_CT_MONPYRO : ad_CT_MONFUMIGATOR)))))));
							}
							else
							{
								F (l_locked_8966) = F (l_ci) == 5.0f;
								if (I (l_locked_8966))
								{
									I (l_ternary_77576) = I (g::ad_CT_MONCENTURION);
								}
								else
								{
									F (l_locked_8966) = F (l_ci) == 6.0f;
									if (I (l_locked_8966))
									{
										I (l_ternary_77577) = I (g::ad_CT_MONPYRO);
									}
									else
									{
										I (l_ternary_77577) = I (g::ad_CT_MONFUMIGATOR);
									}
									I (l_ternary_77576) = I (l_ternary_77577);
								}
								I (l_ternary_77575) = I (l_ternary_77576);
							}
							I (l_ternary_77574) = I (l_ternary_77575);
						}
						I (l_ternary_77573) = I (l_ternary_77574);
					}
					I (l_ternary_77572) = I (l_ternary_77573);
				}
				I (l_ternary_77571) = I (l_ternary_77572);
			}
			I (g::parm0) = I (l_ternary_77571);
			QCPP_CALL (634850, 1, qct::VR_ADGun_ForClass);
			I (l_wid) = I (l_return);
			// self = s;
			I (g::self) = I (l_s);
			// VR_DropEnemyGun(wid);
			I (g::parm0) = I (l_wid);
			QCPP_CALL (634854, 1, qct::VR_DropEnemyGun);
			// self = oldSelf;
			I (g::self) = I (l_oldSelf);
			// entity w = world;
			I (l_w_77578) = I (g::world);
			// for(entity e2 = find(world, classname, "thrown_weapon"); e2; e2 = find(e2, classname, "thrown_weapon"))
			I (g::parm0) = I (g::world);
			I (g::parm1) = I (g::classname);
			I (g::parm2) = qstr::thrown_weapon.id ();
			QCPP_BUILTIN (634860, 3, 17); // find
			I (l_e2) = I (l_return);
			for (;;)
			{
				if (!I (l_e2))
					break;
				// if(e2.weapon == wid && e2.vr_drop_born == time)
				I (l_locked_8966) = QCPP_LOAD (I (l_e2), fld::weapon);
				F (l_locked_8966) = F (l_locked_8966) == F (l_wid);
				if (I (l_locked_8966))
				{
					I (l_locked_8967) = QCPP_LOAD (I (l_e2), fld::vr_drop_born);
					F (l_locked_8967) = F (l_locked_8967) == F (g::time);
				}
				F (l_locked_8966) = F (l_locked_8966) && F (l_locked_8967);
				if (I (l_locked_8966))
				{
					// w = e2;
					I (l_w_77578) = I (l_e2);
				}
				// }
				I (g::parm0) = I (l_e2);
				I (g::parm1) = I (g::classname);
				I (g::parm2) = qstr::thrown_weapon.id ();
				QCPP_BUILTIN (634874, 3, 17); // find
				I (l_e2) = I (l_return);
			}
			// float ok = (w != world && w.model == WeaponIdToModel(wid, 0) && w.weaponinst.wi_clip == WeaponIdToBaseClipSize(wid) &&
			F (l_locked_8966) = I (l_w_77578) != I (g::world);
			if (I (l_locked_8966))
			{
				I (l_locked_8967) = QCPP_LOAD (I (l_w_77578), fld::model);
				I (g::parm0) = I (l_wid);
				F (g::parm1) = 0.0f;
				QCPP_CALL (634882, 2, qct::WeaponIdToModel);
				F (l_locked_8967) = QCPP_SEQ (I (l_locked_8967), I (l_return));
			}
			F (l_locked_8966) = F (l_locked_8966) && F (l_locked_8967);
			if (I (l_locked_8966))
			{
				I (l_locked_8967) = QCPP_LOAD (I (l_w_77578), fld::weaponinst);
				I (l_locked_8967) = QCPP_LOAD (I (l_locked_8967), fld::wi_clip);
				I (g::parm0) = I (l_wid);
				QCPP_CALL (634889, 1, qct::WeaponIdToBaseClipSize);
				F (l_locked_8967) = F (l_locked_8967) == F (l_return);
			}
			F (l_locked_8966) = F (l_locked_8966) && F (l_locked_8967);
			if (I (l_locked_8966))
			{
				// w.modelindex > 0);
				I (l_locked_8967) = QCPP_LOAD (I (l_w_77578), fld::modelindex);
				F (l_locked_8967) = F (l_locked_8967) > 0.0f;
			}
			F (l_ok) = F (l_locked_8966) && F (l_locked_8967);
			// bprint(sprintf("adgun drop: %s (%g): %s, %g rounds: %s\n", VR_IsADGun(wid) ? VR_ADGun_Name(wid) :
			I (g::parm0) = I (l_wid);
			QCPP_CALL (634897, 1, qct::VR_IsADGun);
			F (l_locked_8966) = F (l_return) != 0.0f;
			if (I (l_locked_8966))
			{
				I (g::parm0) = I (l_wid);
				QCPP_CALL (634901, 1, qct::VR_ADGun_Name);
				I (l_locked_8966) = I (g::return_);
				I (l_ternary_77581) = I (l_locked_8966);
				// WeaponIdToWeaponName(wid), wid, w != world ? w.model : "none",
			}
			else
			{
				I (g::parm0) = I (l_wid);
				QCPP_CALL (634906, 1, qct::WeaponIdToWeaponName);
				I (l_ternary_77581) = I (l_return);
			}
			F (l_locked_8966) = I (l_w_77578) != I (g::world);
			if (I (l_locked_8966))
			{
				I (l_ternary_77582) = QCPP_LOAD (I (l_w_77578), fld::model);
			}
			else
			{
				I (l_ternary_77582) = I (53498); // "none"
				// w != world ? w.weaponinst.wi_clip : 0, ok ? "PASS" : "FAIL"));
			}
			F (l_locked_8966) = I (l_w_77578) != I (g::world);
			if (I (l_locked_8966))
			{
				I (l_locked_8966) = QCPP_LOAD (I (l_w_77578), fld::weaponinst);
				I (l_ternary_77583) = QCPP_LOAD (I (l_locked_8966), fld::wi_clip);
			}
			else
			{
				F (l_ternary_77583) = 0.0f;
			}
			F (l_locked_8966) = F (l_ok) != 0.0f;
			if (I (l_locked_8966))
			{
				I (l_ternary_77584) = qstr::pass.id ();
			}
			else
			{
				I (l_ternary_77584) = I (53507); // "FAIL"
			}
			I (g::parm0) = PR_SetEngineString ("adgun drop: %s (%g): %s, %g rounds: %s\n");
			I (g::parm1) = I (l_ternary_77581);
			I (g::parm2) = I (l_wid);
			I (g::parm3) = I (l_ternary_77582);
			I (g::parm4) = I (l_ternary_77583);
			I (g::parm5) = I (l_ternary_77584);
			QCPP_BUILTIN (634930, 6, 65); // sprintf
			I (g::parm0) = I (l_return);
			QCPP_BUILTIN (634932, 1, 21); // bprint
			// VR_Test_Count(ok);
			I (g::parm0) = I (l_ok);
			QCPP_CALL (634934, 1, qct::VR_Test_Count);
			// }
			F (l_ci) = F (l_ci) + 1.0f;
		}
		// remove(s);
		I (g::parm0) = I (l_s);
		QCPP_BUILTIN (634938, 1, 14); // remove
		// entity old = spawn();
		QCPP_BUILTIN (634939, 0, 13); // spawn
		I (l_old) = I (l_return);
		// old.classname = "thrown_weapon";
		I (l_locked_8966) = QCPP_ADDRESS (I (l_old), fld::classname, 634941);
		QCPP_STOREP (I (l_locked_8966), I (53762)); // "thrown_weapon"
		// old.weapon = WID_ADELIMINATOR;
		I (l_locked_8966) = QCPP_ADDRESS (I (l_old), fld::weapon, 634943);
		QCPP_STOREP (I (l_locked_8966), I (695));
		// setorigin(old, p.origin + v_forward * 64);
		QCPP_LOADV (l_locked_8923, I (l_p), fld::origin);
		QCPP_MULVF (86800, g::v_forward, 623);
		QCPP_VADD (l_locked_8923, l_locked_8923, 86800);
		I (g::parm0) = I (l_old);
		QCPP_VSTORE (g::parm1, l_locked_8923);
		QCPP_BUILTIN (634950, 2, 3); // setorigin
		// precache_model("progs/v_gruntgun.mdl#adv4"); // (the old name: the engine makes the centurion's)
		I (g::parm0) = PR_SetEngineString ("progs/v_gruntgun.mdl#adv4");
		QCPP_BUILTIN (634952, 1, 19); // precache_model
		// setmodel(old, "progs/v_gruntgun.mdl#adv4");
		I (g::parm0) = I (l_old);
		I (g::parm1) = PR_SetEngineString ("progs/v_gruntgun.mdl#adv4");
		QCPP_BUILTIN (634955, 2, 4); // setmodel
		// setsize(old, '-4 -4 -4', '4 4 4');
		I (g::parm0) = I (l_old);
		QCPP_VSTORE (g::parm1, 56371); // '-4 -4 -4'
		QCPP_VSTORE (g::parm2, 56374); // '4 4 4'
		QCPP_BUILTIN (634959, 3, 5); // setsize
		// float changed = VR_ADGun_LegacyWorld();
		QCPP_CALL (634960, 0, qct::VR_ADGun_LegacyWorld);
		I (l_changed) = I (l_return);
		// float okOld = old.weapon == WID_ADCENTURION && old.model == WeaponIdToModel(WID_ADCENTURION, 0) && old.size == '8 8 8' &&
		I (l_locked_8966) = QCPP_LOAD (I (l_old), fld::weapon);
		F (l_locked_8966) = F (l_locked_8966) == 25.0f;
		if (I (l_locked_8966))
		{
			I (l_locked_8967) = QCPP_LOAD (I (l_old), fld::model);
			F (g::parm0) = 25.0f;
			F (g::parm1) = 0.0f;
			QCPP_CALL (634968, 2, qct::WeaponIdToModel);
			F (l_locked_8967) = QCPP_SEQ (I (l_locked_8967), I (l_return));
		}
		F (l_locked_8966) = F (l_locked_8966) && F (l_locked_8967);
		if (I (l_locked_8966))
		{
			QCPP_LOADV (l_locked_8923, I (l_old), fld::size);
			F (l_locked_8967) = QCPP_VEQ (l_locked_8923, 53621); // '8 8 8'
		}
		F (l_locked_8966) = F (l_locked_8966) && F (l_locked_8967);
		if (I (l_locked_8966))
		{
			// VR_ADGun_ForClass(ad_CT_MONELIMATOR) == WID_ADCENTURION;
			I (g::parm0) = I (g::ad_CT_MONELIMATOR);
			QCPP_CALL (634977, 1, qct::VR_ADGun_ForClass);
			F (l_locked_8967) = F (l_return) == 25.0f;
		}
		F (l_okOld) = F (l_locked_8966) && F (l_locked_8967);
		// changed, okOld ? "PASS" : "FAIL"));
		F (l_locked_8966) = F (l_okOld) != 0.0f;
		if (I (l_locked_8966))
		{
			I (l_ternary_77588) = qstr::pass.id ();
		}
		else
		{
			I (l_ternary_77588) = I (53507); // "FAIL"
		}
		I (g::parm1) = QCPP_LOAD (I (l_old), fld::weapon);
		I (g::parm2) = QCPP_LOAD (I (l_old), fld::model);
		I (g::parm0) = PR_SetEngineString ("adgun drop: an older save's eliminator's gun: weapon %g, %s, %g changed: %s\n");
		I (g::parm3) = I (l_changed);
		I (g::parm4) = I (l_ternary_77588);
		QCPP_BUILTIN (634990, 5, 65); // sprintf
		I (g::parm0) = I (l_return);
		QCPP_BUILTIN (634992, 1, 21); // bprint
		// VR_Test_Count(okOld);
		I (g::parm0) = I (l_okOld);
		QCPP_CALL (634994, 1, qct::VR_Test_Count);
		// remove(old);
		I (g::parm0) = I (l_old);
		QCPP_BUILTIN (634996, 1, 14); // remove
		// VR_Test_Verdict();
		QCPP_CALL (634997, 0, qct::VR_Test_Verdict);
		// return;
		QCPP_RETURN (0, 634998);
		return;
	}
	// if((request >= 73 && request <= 80) || request == 184)
	F (l_locked_8966) = F (l_request) >= 73.0f;
	F (l_locked_8967) = F (l_request) <= 80.0f;
	F (l_locked_8966) = F (l_locked_8966) && F (l_locked_8967);
	F (l_locked_8967) = F (l_request) == 184.0f;
	F (l_locked_8966) = F (l_locked_8966) || F (l_locked_8967);
	if (I (l_locked_8966))
	{
		// if(request == 184)
		F (l_locked_8966) = F (l_request) == 184.0f;
		if (I (l_locked_8966))
		{
			// request = 73 + WID_ADCROSSBOW - WID_ADROCKET;
			F (l_request) = 81.0f;
		}
		// float gw = WID_ADROCKET + request - 73;
		F (l_locked_8966) = 20.0f + F (l_request);
		F (l_gw) = F (l_locked_8966) - 73.0f;
		// entity was = self;
		I (l_was) = I (g::self);
		// self = p;
		I (g::self) = I (l_p);
		// VR_ADGun_Ensure(gw);
		I (g::parm0) = I (l_gw);
		QCPP_CALL (635014, 1, qct::VR_ADGun_Ensure);
		// VR_WeaponUtil_EntAddWeapon(self, gw);
		I (g::parm0) = I (g::self);
		I (g::parm1) = I (l_gw);
		QCPP_CALL (635017, 2, qct::VR_WeaponUtil_EntAddWeapon);
		// VRGiveEntWeapon(self, cVR_MainHand, gw, 0, WeaponIdToBaseClipSize(gw));
		I (g::parm0) = I (l_gw);
		QCPP_CALL (635019, 1, qct::WeaponIdToBaseClipSize);
		I (g::parm0) = I (g::self);
		I (g::parm1) = I (g::cVR_MainHand);
		I (g::parm2) = I (l_gw);
		F (g::parm3) = 0.0f;
		I (g::parm4) = I (l_return);
		QCPP_CALL (635025, 5, qct::VRGiveEntWeapon);
		// Protect this instance until its first grip, like a scenario give. A global
		// sticky override also cancelled the other hand's protection in coop.
		qc::VR_Scene_HoldGiven (p1, 1.0f);
		// W_SetCurrentAmmoFor(cVR_MainHand);
		I (g::parm0) = I (g::cVR_MainHand);
		QCPP_CALL (635027, 1, qct::W_SetCurrentAmmoFor);
		// self = was;
		I (g::self) = I (l_was);
		// bprint(sprintf("adgun: %s in your main hand\n", VR_ADGun_Name(gw)));
		I (g::parm0) = I (l_gw);
		QCPP_CALL (635030, 1, qct::VR_ADGun_Name);
		I (g::parm0) = PR_SetEngineString ("adgun: %s in your main hand\n");
		I (g::parm1) = I (l_return);
		QCPP_BUILTIN (635033, 2, 65); // sprintf
		I (g::parm0) = I (l_return);
		QCPP_BUILTIN (635035, 1, 21); // bprint
		// return;
		QCPP_RETURN (0, 635036);
		return;
	}
	// if(request == 87)
	F (l_locked_8966) = F (l_request) == 87.0f;
	if (I (l_locked_8966))
	{
		// cvar_set("vr_weapon_grip_mode", "1");
		I (g::parm0) = qstr::vr_weapon_grip_mode.id ();
		I (g::parm1) = qstr::n1.id ();
		QCPP_BUILTIN (635041, 2, 49); // cvar_set
		// entity was2 = self;
		I (l_was2) = I (g::self);
		// self = p;
		I (g::self) = I (l_p);
		// VR_ADGun_Ensure(WID_ADROCKET);
		F (g::parm0) = 20.0f;
		QCPP_CALL (635045, 1, qct::VR_ADGun_Ensure);
		// VR_WeaponUtil_EntAddWeapon(self, WID_ADROCKET);
		I (g::parm0) = I (g::self);
		F (g::parm1) = 20.0f;
		QCPP_CALL (635048, 2, qct::VR_WeaponUtil_EntAddWeapon);
		// VRGiveEntWeapon(self, cVR_MainHand, WID_ADROCKET, 0, WeaponIdToBaseClipSize(WID_ADROCKET));
		F (g::parm0) = 20.0f;
		QCPP_CALL (635050, 1, qct::WeaponIdToBaseClipSize);
		I (g::parm0) = I (g::self);
		I (g::parm1) = I (g::cVR_MainHand);
		F (g::parm2) = 20.0f;
		F (g::parm3) = 0.0f;
		I (g::parm4) = I (l_return);
		QCPP_CALL (635056, 5, qct::VRGiveEntWeapon);
		// W_SetCurrentAmmoFor(cVR_MainHand);
		I (g::parm0) = I (g::cVR_MainHand);
		QCPP_CALL (635058, 1, qct::W_SetCurrentAmmoFor);
		// self = was2;
		I (g::self) = I (l_was2);
		// VR_ADGun_Ensure(WID_ADPLASMA);
		F (g::parm0) = 22.0f;
		QCPP_CALL (635061, 1, qct::VR_ADGun_Ensure);
		// p.holsterweapon0 = WID_ADPLASMA;
		I (l_locked_8966) = QCPP_ADDRESS (I (l_p), fld::holsterweapon0, 635062);
		QCPP_STOREP (I (l_locked_8966), I (694));
		// p.holsterweaponflags0 = 0;
		I (l_locked_8966) = QCPP_ADDRESS (I (l_p), fld::holsterweaponflags0, 635064);
		QCPP_STOREP (I (l_locked_8966), I (616));
		// p.holsterweaponinst0 = WeaponInst_Carried(WID_ADPLASMA, WeaponIdToBaseClipSize(WID_ADPLASMA), 0);
		F (g::parm0) = 22.0f;
		QCPP_CALL (635067, 1, qct::WeaponIdToBaseClipSize);
		F (g::parm0) = 22.0f;
		I (g::parm1) = I (l_return);
		F (g::parm2) = 0.0f;
		QCPP_CALL (635071, 3, qct::WeaponInst_Carried);
		I (l_locked_8966) = QCPP_ADDRESS (I (l_p), fld::holsterweaponinst0, 635072);
		QCPP_STOREP (I (l_locked_8966), I (l_return));
		// p.holsterweaponmodel0 = WeaponIdToModel(WID_ADPLASMA, 0);
		F (g::parm0) = 22.0f;
		F (g::parm1) = 0.0f;
		QCPP_CALL (635076, 2, qct::WeaponIdToModel);
		I (l_locked_8966) = QCPP_ADDRESS (I (l_p), fld::holsterweaponmodel0, 635077);
		QCPP_STOREP (I (l_locked_8966), I (l_return));
		// bprint(sprintf("adgun carry: armed %s (%s), holster %s (%s)\n", VR_ADGun_Name(p.weapon), p.weaponmodel,
		I (g::parm0) = QCPP_LOAD (I (l_p), fld::weapon);
		QCPP_CALL (635080, 1, qct::VR_ADGun_Name);
		// VR_ADGun_Name(p.holsterweapon0), p.holsterweaponmodel0));
		I (g::parm0) = QCPP_LOAD (I (l_p), fld::holsterweapon0);
		I (l_locked_8966) = I (g::return_);
		QCPP_CALL (635083, 1, qct::VR_ADGun_Name);
		I (g::parm2) = QCPP_LOAD (I (l_p), fld::weaponmodel);
		I (g::parm4) = QCPP_LOAD (I (l_p), fld::holsterweaponmodel0);
		I (g::parm0) = PR_SetEngineString ("adgun carry: armed %s (%s), holster %s (%s)\n");
		I (g::parm1) = I (l_locked_8966);
		I (g::parm3) = I (l_return);
		QCPP_BUILTIN (635089, 5, 65); // sprintf
		I (g::parm0) = I (l_return);
		QCPP_BUILTIN (635091, 1, 21); // bprint
		// return;
		QCPP_RETURN (0, 635092);
		return;
	}
	// if(request == 88)
	F (l_locked_8966) = F (l_request) == 88.0f;
	if (I (l_locked_8966))
	{
		// cvar_set("vr_weapon_grip_mode", "0");
		I (g::parm0) = qstr::vr_weapon_grip_mode.id ();
		I (g::parm1) = qstr::n0.id ();
		QCPP_BUILTIN (635097, 2, 49); // cvar_set
		// float okHand = p.weapon == WID_ADROCKET && p.weaponmodel == WeaponIdToModel(WID_ADROCKET, 0);
		I (l_locked_8966) = QCPP_LOAD (I (l_p), fld::weapon);
		F (l_locked_8966) = F (l_locked_8966) == 20.0f;
		if (I (l_locked_8966))
		{
			I (l_locked_8967) = QCPP_LOAD (I (l_p), fld::weaponmodel);
			F (g::parm0) = 20.0f;
			F (g::parm1) = 0.0f;
			QCPP_CALL (635104, 2, qct::WeaponIdToModel);
			F (l_locked_8967) = QCPP_SEQ (I (l_locked_8967), I (l_return));
		}
		F (l_okHand) = F (l_locked_8966) && F (l_locked_8967);
		// float okHolster = p.holsterweapon0 == WID_ADPLASMA && p.holsterweaponmodel0 == WeaponIdToModel(WID_ADPLASMA, 0);
		I (l_locked_8966) = QCPP_LOAD (I (l_p), fld::holsterweapon0);
		F (l_locked_8966) = F (l_locked_8966) == 22.0f;
		if (I (l_locked_8966))
		{
			I (l_locked_8967) = QCPP_LOAD (I (l_p), fld::holsterweaponmodel0);
			F (g::parm0) = 22.0f;
			F (g::parm1) = 0.0f;
			QCPP_CALL (635113, 2, qct::WeaponIdToModel);
			F (l_locked_8967) = QCPP_SEQ (I (l_locked_8967), I (l_return));
		}
		F (l_okHolster) = F (l_locked_8966) && F (l_locked_8967);
		// p.weaponmodel, p.holsterweapon0, p.holsterweaponmodel0, cvar_hget(cvarh_vr_adgun_drops),
		I (g::parm0) = I (g::cvarh_vr_adgun_drops);
		QCPP_BUILTIN (635117, 1, 241); // cvar_hget
		// (okHand && okHolster) ? "PASS" : "FAIL"));
		I (l_locked_8966) = I (g::return_);
		F (l_locked_8967) = F (l_okHand) != 0.0f;
		F (l_locked_8967) = F (l_okHand) && F (l_okHolster);
		if (I (l_locked_8967))
		{
			I (l_ternary_77594) = qstr::pass.id ();
		}
		else
		{
			I (l_ternary_77594) = I (53507); // "FAIL"
		}
		I (g::parm2) = QCPP_LOAD (I (l_p), fld::weapon);
		I (g::parm3) = QCPP_LOAD (I (l_p), fld::weaponmodel);
		I (g::parm4) = QCPP_LOAD (I (l_p), fld::holsterweapon0);
		I (g::parm5) = QCPP_LOAD (I (l_p), fld::holsterweaponmodel0);
		I (g::parm0) = PR_SetEngineString ("adgun carry: %s: hand %g (%s), holster %g (%s), drops %g: %s\n");
		I (g::parm1) = I (g::mapname);
		I (g::parm6) = I (l_locked_8966);
		I (g::parm7) = I (l_ternary_77594);
		QCPP_BUILTIN (635133, 8, 65); // sprintf
		I (g::parm0) = I (l_return);
		QCPP_BUILTIN (635135, 1, 21); // bprint
		// return;
		QCPP_RETURN (0, 635136);
		return;
	}
	// if(request == 89)
	F (l_locked_8966) = F (l_request) == 89.0f;
	if (I (l_locked_8966))
	{
		// entity g = spawn();
		QCPP_BUILTIN (635139, 0, 13); // spawn
		I (l_g) = I (l_return);
		// setmodel(g, sprintf("%s#gun0", "progs/soldier.mdl")); // (made: setmodel precaches it late)
		I (g::parm0) = PR_SetEngineString ("%s#gun0");
		I (g::parm1) = qstr::progs_soldier_mdl.id ();
		QCPP_BUILTIN (635143, 2, 65); // sprintf
		I (g::parm0) = I (l_g);
		I (g::parm1) = I (l_return);
		QCPP_BUILTIN (635146, 2, 4); // setmodel
		// (g.modelindex > 0 && vlen(g.size) > 0) ? "PASS" : "FAIL"));
		I (l_locked_8966) = QCPP_LOAD (I (l_g), fld::modelindex);
		F (l_locked_8966) = F (l_locked_8966) > 0.0f;
		if (I (l_locked_8966))
		{
			QCPP_LOADV (g::parm0, I (l_g), fld::size);
			QCPP_BUILTIN (635151, 1, 11); // vlen
			F (l_locked_8967) = F (l_return) > 0.0f;
		}
		F (l_locked_8966) = F (l_locked_8966) && F (l_locked_8967);
		if (I (l_locked_8966))
		{
			I (l_ternary_77596) = qstr::pass.id ();
		}
		else
		{
			I (l_ternary_77596) = I (53507); // "FAIL"
		}
		I (g::parm1) = QCPP_LOAD (I (l_g), fld::model);
		I (g::parm2) = QCPP_LOAD (I (l_g), fld::modelindex);
		QCPP_LOADV (g::parm3, I (l_g), fld::size);
		I (g::parm0) = PR_SetEngineString ("adgun standin: %s index %g size %v: %s\n");
		I (g::parm4) = I (l_ternary_77596);
		QCPP_BUILTIN (635163, 5, 65); // sprintf
		I (g::parm0) = I (l_return);
		QCPP_BUILTIN (635165, 1, 21); // bprint
		// remove(g);
		I (g::parm0) = I (l_g);
		QCPP_BUILTIN (635167, 1, 14); // remove
		// return;
		QCPP_RETURN (0, 635168);
		return;
	}
	// if(request == 91 || request == 101)
	F (l_locked_8966) = F (l_request) == 91.0f;
	F (l_locked_8967) = F (l_request) == 101.0f;
	F (l_locked_8966) = F (l_locked_8966) || F (l_locked_8967);
	if (I (l_locked_8966))
	{
		// vr_adgun_t73_fly = (request == 101); // (101: the flames and puffs fly into it: a big monster's too)
		F (g::vr_adgun_t73_fly) = F (l_request) == 101.0f;
		// if(!cvar_hget(cvarh_vr_ad_mounted))
		I (g::parm0) = I (g::cvarh_vr_ad_mounted);
		QCPP_BUILTIN (635175, 1, 241); // cvar_hget
		I (l_locked_8966) = I (g::return_);
		if (!I (l_locked_8966))
		{
			// bprint("adgun fx: Arcane Dimensions' data is not loaded\n");
			I (g::parm0) = PR_SetEngineString ("adgun fx: Arcane Dimensions' data is not loaded\n");
			QCPP_BUILTIN (635179, 1, 21); // bprint
			// return;
			QCPP_RETURN (0, 635180);
			return;
		}
		// AD_WeaponsOnDemand();
		QCPP_CALL (635181, 0, qct::AD_WeaponsOnDemand);
		// entity m73 = world;
		I (l_m73) = I (g::world);
		// float d73 = vr_adgun_t73_fly ? 3072 : 1024;
		F (l_locked_8966) = F (g::vr_adgun_t73_fly) != 0.0f;
		if (I (l_locked_8966))
		{
			F (l_ternary_77599) = 3072.0f;
		}
		else
		{
			F (l_ternary_77599) = 1024.0f;
		}
		I (l_d73) = I (l_ternary_77599);
		// for(entity e73 = findflags(world, flags, FL_MONSTER); e73; e73 = findflags(e73, flags, FL_MONSTER))
		I (g::parm0) = I (g::world);
		I (g::parm1) = I (g::flags);
		I (g::parm2) = I (g::FL_MONSTER_);
		QCPP_BUILTIN (635192, 3, 304); // findflags
		I (l_e73) = I (l_return);
		for (;;)
		{
			if (!I (l_e73))
				break;
			// float w73 = (vr_adgun_t73_fly && (e73.solid == SOLID_NOT || !e73.takedamage)) ? 2048 : 0;
			F (l_locked_8966) = F (g::vr_adgun_t73_fly) != 0.0f;
			if (I (l_locked_8966))
			{
				I (l_locked_8966) = QCPP_LOAD (I (l_e73), fld::solid);
				F (l_locked_8966) = F (l_locked_8966) == F (g::cVR_OffHand);
				if (!I (l_locked_8966))
				{
					I (l_locked_8967) = QCPP_LOAD (I (l_e73), fld::takedamage);
					F (l_locked_8967) = !F (l_locked_8967);
				}
				F (l_locked_8966) = F (l_locked_8966) || F (l_locked_8967);
			}
			F (l_locked_8966) = F (g::vr_adgun_t73_fly) && F (l_locked_8966);
			if (I (l_locked_8966))
			{
				F (l_ternary_77602) = 2048.0f;
			}
			else
			{
				F (l_ternary_77602) = 0.0f;
			}
			I (l_w73) = I (l_ternary_77602);
			// if(e73.health > 0 && !VR_IsDummy(e73) && vlen(e73.origin - p.origin) + w73 < d73)
			I (l_locked_8966) = QCPP_LOAD (I (l_e73), fld::health);
			F (l_locked_8966) = F (l_locked_8966) > 0.0f;
			if (I (l_locked_8966))
			{
				I (g::parm0) = I (l_e73);
				QCPP_CALL (635213, 1, qct::VR_IsDummy);
				F (l_locked_8967) = !F (l_return);
			}
			F (l_locked_8966) = F (l_locked_8966) && F (l_locked_8967);
			if (I (l_locked_8966))
			{
				QCPP_LOADV (l_locked_8923, I (l_e73), fld::origin);
				QCPP_LOADV (86800, I (l_p), fld::origin);
				QCPP_VSUB (g::parm0, l_locked_8923, 86800);
				QCPP_BUILTIN (635220, 1, 11); // vlen
				F (l_locked_8967) = F (l_return) + F (l_w73);
				F (l_locked_8967) = F (l_locked_8967) < F (l_d73);
			}
			F (l_locked_8966) = F (l_locked_8966) && F (l_locked_8967);
			if (I (l_locked_8966))
			{
				// m73 = e73;
				I (l_m73) = I (l_e73);
				// d73 = vlen(e73.origin - p.origin) + w73;
				QCPP_LOADV (l_locked_8923, I (l_e73), fld::origin);
				QCPP_LOADV (86800, I (l_p), fld::origin);
				QCPP_VSUB (g::parm0, l_locked_8923, 86800);
				QCPP_BUILTIN (635229, 1, 11); // vlen
				F (l_d73) = F (l_return) + F (l_w73);
			}
			// }
			I (g::parm0) = I (l_e73);
			I (g::parm1) = I (g::flags);
			I (g::parm2) = I (g::FL_MONSTER_);
			QCPP_BUILTIN (635234, 3, 304); // findflags
			I (l_e73) = I (l_return);
		}
		// if(m73 == world)
		F (l_locked_8966) = I (l_m73) == I (g::world);
		if (I (l_locked_8966))
		{
			// bprint("adgun fx: no monster near (vr_test_spawn 0; impulse 241)\n");
			I (g::parm0) = PR_SetEngineString ("adgun fx: no monster near (vr_test_spawn 0; impulse 241)\n");
			QCPP_BUILTIN (635240, 1, 21); // bprint
			// return;
			QCPP_RETURN (0, 635241);
			return;
		}
		// entity t73 = spawn();
		QCPP_BUILTIN (635242, 0, 13); // spawn
		I (l_t73) = I (l_return);
		// t73.classname = "vr_adgun_test";
		I (l_locked_8966) = QCPP_ADDRESS (I (l_t73), fld::classname, 635244);
		QCPP_STOREP (I (l_locked_8966), I (70786)); // "vr_adgun_test"
		// t73.owner = p;
		I (l_locked_8966) = QCPP_ADDRESS (I (l_t73), fld::owner, 635246);
		QCPP_STOREP (I (l_locked_8966), I (l_p));
		// vr_adgun_t73_mon = m73;
		I (g::vr_adgun_t73_mon) = I (l_m73);
		// vr_adgun_t73_phase = 0;
		F (g::vr_adgun_t73_phase) = 0.0f;
		// vr_adgun_test_step = 0;
		F (g::vr_adgun_test_step) = 0.0f;
		// VR_Test_BeginFlags(vr_adgun_t73_fly ? "adgun fly" : "adgun fx", VR_TEST_LOUD);
		F (l_locked_8966) = F (g::vr_adgun_t73_fly) != 0.0f;
		if (I (l_locked_8966))
		{
			I (l_ternary_77604) = PR_SetEngineString ("adgun fly");
		}
		else
		{
			I (l_ternary_77604) = I (70804); // "adgun fx"
		}
		I (g::parm0) = I (l_ternary_77604);
		I (g::parm1) = I (g::cVR_MainHand);
		QCPP_CALL (635258, 2, qct::VR_Test_BeginFlags);
		// vr_adgun_test_grip = cvar_hget(cvarh_vr_weapon_grip_mode);
		I (g::parm0) = I (g::cvarh_vr_weapon_grip_mode);
		QCPP_BUILTIN (635260, 1, 241); // cvar_hget
		I (g::vr_adgun_test_grip) = I (l_return);
		// cvar_set("vr_weapon_grip_mode", "1");
		I (g::parm0) = qstr::vr_weapon_grip_mode.id ();
		I (g::parm1) = qstr::n1.id ();
		QCPP_BUILTIN (635264, 2, 49); // cvar_set
		// t73.think = VR_ADGun_FxTestThink;
		I (l_locked_8966) = QCPP_ADDRESS (I (l_t73), fld::think, 635265);
		QCPP_STOREP (I (l_locked_8966), I (g::VR_ADGun_FxTestThink));
		// t73.nextthink = time + 0.1;
		F (l_locked_8966) = F (g::time) + 0.100000001f;
		I (l_locked_8967) = QCPP_ADDRESS (I (l_t73), fld::nextthink, 635268);
		QCPP_STOREP (I (l_locked_8967), I (l_locked_8966));
		// if(vr_adgun_t73_fly && (m73.solid == SOLID_NOT || !m73.takedamage) && m73.use)
		F (l_locked_8966) = F (g::vr_adgun_t73_fly) != 0.0f;
		if (I (l_locked_8966))
		{
			I (l_locked_8966) = QCPP_LOAD (I (l_m73), fld::solid);
			F (l_locked_8966) = F (l_locked_8966) == F (g::cVR_OffHand);
			if (!I (l_locked_8966))
			{
				I (l_locked_8967) = QCPP_LOAD (I (l_m73), fld::takedamage);
				F (l_locked_8967) = !F (l_locked_8967);
			}
			F (l_locked_8966) = F (l_locked_8966) || F (l_locked_8967);
		}
		F (l_locked_8966) = F (g::vr_adgun_t73_fly) && F (l_locked_8966);
		I (l_locked_8967) = QCPP_LOAD (I (l_m73), fld::use);
		F (l_locked_8966) = F (l_locked_8966) && F (l_locked_8967);
		if (I (l_locked_8966))
		{
			// entity os101 = self;
			I (l_os101) = I (g::self);
			// activator = p;
			I (g::activator) = I (l_p);
			// self = m73;
			I (g::self) = I (l_m73);
			// m73.use();
			I (l_locked_8966) = QCPP_LOAD (I (l_m73), fld::use);
			QCPP_CALLD (635286, 0, I (l_locked_8966));
			// self = os101;
			I (g::self) = I (l_os101);
			// t73.nextthink = time + 3;
			F (l_locked_8966) = F (g::time) + 3.0f;
			I (l_locked_8967) = QCPP_ADDRESS (I (l_t73), fld::nextthink, 635289);
			QCPP_STOREP (I (l_locked_8967), I (l_locked_8966));
			// bprint(sprintf("adgun fly: %s woken by its trigger (%s)\n", m73.classname, m73.targetname));
			I (g::parm1) = QCPP_LOAD (I (l_m73), fld::classname);
			I (g::parm2) = QCPP_LOAD (I (l_m73), fld::targetname);
			I (g::parm0) = PR_SetEngineString ("adgun fly: %s woken by its trigger (%s)\n");
			QCPP_BUILTIN (635294, 3, 65); // sprintf
			I (g::parm0) = I (l_return);
			QCPP_BUILTIN (635296, 1, 21); // bprint
		}
		// bprint(sprintf("adgun fx: the flamethrower and the poison sprayer at %s\n", m73.classname));
		I (g::parm1) = QCPP_LOAD (I (l_m73), fld::classname);
		I (g::parm0) = PR_SetEngineString ("adgun fx: the flamethrower and the poison sprayer at %s\n");
		QCPP_BUILTIN (635299, 2, 65); // sprintf
		I (g::parm0) = I (l_return);
		QCPP_BUILTIN (635301, 1, 21); // bprint
		// return;
		QCPP_RETURN (0, 635302);
		return;
	}
	// if(request == 72)
	F (l_locked_8966) = F (l_request) == 72.0f;
	if (I (l_locked_8966))
	{
		// for(float w2 = WID_ADROCKET; w2 <= WID_ADFUMIGATOR; w2++)
		F (l_w2) = 20.0f;
		for (;;)
		{
			F (l_locked_8966) = F (l_w2) <= 27.0f;
			if (!I (l_locked_8966))
				break;
			// float st = (w2 == WID_ADPYRO || w2 == WID_ADFUMIGATOR);
			F (l_locked_8966) = F (l_w2) == 26.0f;
			F (l_locked_8967) = F (l_w2) == 27.0f;
			F (l_st) = F (l_locked_8966) || F (l_locked_8967);
			// if(w2 == WID_ADROCKET || w2 == WID_ADGRENADE)
			F (l_locked_8966) = F (l_w2) == 20.0f;
			F (l_locked_8967) = F (l_w2) == 21.0f;
			F (l_locked_8966) = F (l_locked_8966) || F (l_locked_8967);
			if (I (l_locked_8966))
			{
				// bprint(sprintf("%s (%s): Quake VR's %s, ", VR_ADGun_Name(w2), WeaponIdToModel(w2, 0),
				I (g::parm0) = I (l_w2);
				QCPP_CALL (635316, 1, qct::VR_ADGun_Name);
				I (g::parm0) = I (l_w2);
				F (g::parm1) = 0.0f;
				I (l_locked_8966) = I (g::return_);
				QCPP_CALL (635320, 2, qct::WeaponIdToModel);
				// w2 == WID_ADROCKET ? "rocket" : "grenade"));
				F (l_locked_8967) = F (l_w2) == 20.0f;
				I (l_locked_8968) = I (g::return_);
				if (I (l_locked_8967))
				{
					I (l_ternary_77608) = qstr::rocket.id ();
				}
				else
				{
					I (l_ternary_77608) = I (53559); // "grenade"
				}
				I (g::parm0) = PR_SetEngineString ("%s (%s): Quake VR's %s, ");
				I (g::parm1) = I (l_locked_8966);
				I (g::parm2) = I (l_locked_8968);
				I (g::parm3) = I (l_ternary_77608);
				QCPP_BUILTIN (635331, 4, 65); // sprintf
				I (g::parm0) = I (l_return);
				QCPP_BUILTIN (635333, 1, 21); // bprint
				// else
				// bprint(sprintf("%s (%s): damage %g, splash %g, speed %g, ", VR_ADGun_Name(w2), WeaponIdToModel(w2, 0),
			}
			else
			{
				I (g::parm0) = I (l_w2);
				QCPP_CALL (635336, 1, qct::VR_ADGun_Name);
				I (g::parm0) = I (l_w2);
				F (g::parm1) = 0.0f;
				I (l_locked_8966) = I (g::return_);
				QCPP_CALL (635340, 2, qct::WeaponIdToModel);
				// VR_ADGun_Value(w2, "damage"), VR_ADGun_Value(w2, "splash"), VR_ADGun_Value(w2, "speed")));
				I (g::parm0) = I (l_w2);
				I (g::parm1) = qstr::damage.id ();
				I (l_locked_8967) = I (g::return_);
				QCPP_CALL (635344, 2, qct::VR_ADGun_Value);
				I (g::parm0) = I (l_w2);
				I (g::parm1) = qstr::splash.id ();
				I (l_locked_8968) = I (g::return_);
				QCPP_CALL (635348, 2, qct::VR_ADGun_Value);
				I (g::parm0) = I (l_w2);
				I (g::parm1) = qstr::speed.id ();
				I (l_locked_8969) = I (g::return_);
				QCPP_CALL (635352, 2, qct::VR_ADGun_Value);
				I (g::parm0) = PR_SetEngineString ("%s (%s): damage %g, splash %g, speed %g, ");
				I (g::parm1) = I (l_locked_8966);
				I (g::parm2) = I (l_locked_8967);
				I (g::parm3) = I (l_locked_8968);
				I (g::parm4) = I (l_locked_8969);
				I (g::parm5) = I (l_return);
				QCPP_BUILTIN (635359, 6, 65); // sprintf
				I (g::parm0) = I (l_return);
				QCPP_BUILTIN (635361, 1, 21); // bprint
				// bprint(sprintf("%s %g, %s %g\n", st ? "fuel" : "ammo", VR_ADGun_ClipSize(w2), st ? "rate" : "refire",
			}
			F (l_locked_8966) = F (l_st) != 0.0f;
			if (I (l_locked_8966))
			{
				I (l_ternary_77609) = qstr::fuel.id ();
			}
			else
			{
				I (l_ternary_77609) = I (53584); // "ammo"
			}
			I (g::parm0) = I (l_w2);
			QCPP_CALL (635368, 1, qct::VR_ADGun_ClipSize);
			F (l_locked_8966) = F (l_st) != 0.0f;
			I (l_locked_8967) = I (g::return_);
			if (I (l_locked_8966))
			{
				I (l_ternary_77610) = qstr::rate.id ();
			}
			else
			{
				I (l_ternary_77610) = I (70661); // "refire"
				// VR_ADGun_Value(w2, st ? "rate" : "refire")));
			}
			F (l_locked_8966) = F (l_st) != 0.0f;
			if (I (l_locked_8966))
			{
				I (l_ternary_77611) = qstr::rate.id ();
			}
			else
			{
				I (l_ternary_77611) = I (70661); // "refire"
			}
			I (g::parm0) = I (l_w2);
			I (g::parm1) = I (l_ternary_77611);
			QCPP_CALL (635382, 2, qct::VR_ADGun_Value);
			I (g::parm0) = PR_SetEngineString ("%s %g, %s %g\n");
			I (g::parm1) = I (l_ternary_77609);
			I (g::parm2) = I (l_locked_8967);
			I (g::parm3) = I (l_ternary_77610);
			I (g::parm4) = I (l_return);
			QCPP_BUILTIN (635388, 5, 65); // sprintf
			I (g::parm0) = I (l_return);
			QCPP_BUILTIN (635390, 1, 21); // bprint
			// }
			F (l_w2) = F (l_w2) + 1.0f;
		}
		// return;
		QCPP_RETURN (0, 635393);
		return;
	}
	// };
	QCPP_RETURN (0, 635394);
	return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ArrayGet_wids_24999 ()
{
	float* const qg = qcvm->globals;
	qc::ArrayGet_wids_24999 (F (OFS_PARM0));
}
void VR_ADGun_TestTargetPain ()
{
	float* const qg = qcvm->globals;
	qc::VR_ADGun_TestTargetPain (Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void VR_ADGun_TestTargetDie ()
{
	float* const qg = qcvm->globals;
	qc::VR_ADGun_TestTargetDie (game::self ());
	QCPP_DONEG ();
}
void VR_ADGun_TestPlace ()
{
	float* const qg = qcvm->globals;
	qc::VR_ADGun_TestPlace (Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void VR_ADGun_TestThink ()
{
	float* const qg = qcvm->globals;
	qc::VR_ADGun_TestThink ();
	QCPP_DONEG ();
}
void VR_ADGun_FxTestPlace ()
{
	float* const qg = qcvm->globals;
	qc::VR_ADGun_FxTestPlace (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_ADGun_FxTestThink ()
{
	float* const qg = qcvm->globals;
	qc::VR_ADGun_FxTestThink ();
	QCPP_DONEG ();
}
void VR_ADGun_ShotsTestThink ()
{
	float* const qg = qcvm->globals;
	qc::VR_ADGun_ShotsTestThink ();
	QCPP_DONEG ();
}
void VR_ADXbow_Target ()
{
	float* const qg = qcvm->globals;
	qc::VR_ADXbow_Target (Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void VR_ADXbow_Report ()
{
	float* const qg = qcvm->globals;
	qc::VR_ADXbow_Report (Str (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void VR_ADXbow_Hold ()
{
	float* const qg = qcvm->globals;
	qc::VR_ADXbow_Hold (Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void VR_ADXbow_Think ()
{
	float* const qg = qcvm->globals;
	qc::VR_ADXbow_Think ();
	QCPP_DONEG ();
}
void VR_ADFred_Report ()
{
	float* const qg = qcvm->globals;
	qc::VR_ADFred_Report (Str (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void VR_ADFred_Think ()
{
	float* const qg = qcvm->globals;
	qc::VR_ADFred_Think ();
	QCPP_DONEG ();
}
void AD_FuelTank_Nearest ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::AD_FuelTank_Nearest (Ent (I (OFS_PARM0))).ofs ();
}
void AD_FuelTankTest ()
{
	float* const qg = qcvm->globals;
	qc::AD_FuelTankTest (F (OFS_PARM0), Ent (I (OFS_PARM1)));
	QCPP_DONEG ();
}
void AD_TankField_Nearest ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::AD_TankField_Nearest (Ent (I (OFS_PARM0))).ofs ();
}
void AD_TankField_PrintMon ()
{
	float* const qg = qcvm->globals;
	qc::AD_TankField_PrintMon (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void AD_TankFieldTest ()
{
	float* const qg = qcvm->globals;
	qc::AD_TankFieldTest (F (OFS_PARM0), Ent (I (OFS_PARM1)));
	QCPP_DONEG ();
}
void AD_HoseCut_Print ()
{
	float* const qg = qcvm->globals;
	qc::AD_HoseCut_Print (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void AD_HoseCutTest ()
{
	float* const qg = qcvm->globals;
	qc::AD_HoseCutTest (F (OFS_PARM0), Ent (I (OFS_PARM1)));
	QCPP_DONEG ();
}
void AD_GunTest ()
{
	float* const qg = qcvm->globals;
	qc::AD_GunTest (F (OFS_PARM0), Ent (I (OFS_PARM1)));
	QCPP_DONEG ();
}
} // namespace qct

#endif // QVR_TESTS
