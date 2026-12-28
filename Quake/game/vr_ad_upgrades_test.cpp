// vr_ad_upgrades_test.cpp -- the game code of QuakeC's vr_ad_upgrades_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "game_entry.h"
#include "game_consts.h"
#include "decls/vr_ad.h"
#include "decls/ad.h"
#include "decls/ad_ai.h"
#include "decls/ad_mon_zombie.h"
#include "decls/items.h"
#include "decls/vr.h"
#include "decls/vr_carry.h"
#include "decls/vr_melee.h"
#include "decls/vr_reload.h"
#include "decls/vr_util.h"
#include "decls/vr_wpnholster.h"
#include "decls/weapons.h"
#include "gview/vr_ad_upgrades_test.h"
#include "game_fields.h"
#include "game_ent.h"
#include "vr/vr_weapon_ids.h"

#ifdef QVR_TESTS

namespace
{
namespace g
{
constexpr int self = 28;
constexpr int parm0 = 4;
constexpr int parm1 = 7;
constexpr int VR_TEST_LOUD_ = 617;
constexpr int FALSE_ = 616;
constexpr int parm2 = 10;
constexpr int vr_adsa_z1 = 36370;
constexpr int parm3 = 13;
constexpr int return_ = 1;
constexpr int vr_adsa_z2 = 36371;
constexpr int vr_adsa_k = 36373;
constexpr int time = 31;
constexpr int vr_adsa_z3 = 36372;
constexpr int ad_MONAI_ZOMBIEUPB = 618;
constexpr int ad_MON_ONFLR = 24728;
constexpr int world = 30;
constexpr int ad_IT_UPGRADE_AXE = 629;
} // namespace g
namespace fld
{
constexpr int wi_adup = 716;
constexpr int owner = 95;
constexpr int ad_inpain = 3065;
constexpr int ad_axhitme = 3046;
constexpr int health = 48;
constexpr int deadflag = 61;
constexpr int ad_pain_longanim = 3490;
constexpr int ad_pain_finstate = 3491;
constexpr int ad_pain_check = 3492;
constexpr int ad_bodyonflr = 3569;
constexpr int mh_n = 1183;
constexpr int mh_pp = 1184;
constexpr int mh_cp = 1211;
constexpr int origin = 10;
constexpr int nextthink = 46;
} // namespace fld
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int AD_ShadowAxeCheck = 19769;
constexpr int AD_PlasmaCheck = 19770;
constexpr int AD_ShadowAxeGive = 19771;
constexpr int AD_ShadowAxeBlow = 19772;
constexpr int AD_ShadowAxeGone = 19773;
constexpr int AD_PlasmaBoltTestRun = 19775;
constexpr int AD_PlasmaCellTestRun = 19776;
constexpr int AD_WidowCheck = 19777;
constexpr int AD_WidowFireRun = 19778;
constexpr int AD_WidowTubeTestRun = 19779;
constexpr int AD_PlasmaHitRun = 19780;
constexpr int AD_PlasmaHitStart = 19781;
constexpr int AD_UpgradesTest = 19782;
constexpr int ad_monster_knight = 12050;
constexpr int ad_monster_zombie = 13015;
constexpr int AD_ShadowAxeTestRun = 19774;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm a_cell_brought_to_its_load {71028}; // "a cell brought to its load point goes in"
constexpr game::StrImm a_cell_from_the_pouch_holds {71030}; // "a cell from the pouch holds its size"
constexpr game::StrImm a_handful_at_its_port_goes {71053}; // "a handful at its port goes in at once"
constexpr game::StrImm a_pickup_comes_with_its_tube {71043}; // "a pickup comes with its tube full"
constexpr game::StrImm a_thunderbolt_s_full_cell_gives {71032}; // "a thunderbolt's full cell gives it its size, the rest back"
constexpr game::StrImm adplasma {71020}; // "adplasma"
constexpr game::StrImm adplasma_s_s_s_nl {70988}; // "adplasma: %s: %s (%s)\n"
constexpr game::StrImm adplasma_the_plasma_gun_in_the {71070}; // "adplasma: the Plasma Gun in the off hand; the checks in 0..."
constexpr game::StrImm adplasmabolt {71061}; // "adplasmabolt"
constexpr game::StrImm adplasmabolt_the_plasma_gun_in_the {71062}; // "adplasmabolt: the Plasma Gun in the main hand (model %s);..."
constexpr game::StrImm adplasmahit {71063}; // "adplasmahit"
constexpr game::StrImm adplasmahit_fired_model_s_nl {71057}; // "adplasmahit: fired, model %s\n"
constexpr game::StrImm adplasmahit_the_plasma_gun_in_the {71060}; // "adplasmahit: the Plasma Gun in the main hand, model %s\n"
constexpr game::StrImm adshadowaxe_after_mark_g_inpain_g {70990}; // "adshadowaxe: after: mark %g inpain %g health %g\n"
constexpr game::StrImm adshadowaxe_blow_on_s_tracked_g {70989}; // "adshadowaxe: blow on %s: tracked %g human %g contact %g i..."
constexpr game::StrImm adshadowaxe_s_s_s_nl {70987}; // "adshadowaxe: %s: %s (%s)\n"
constexpr game::StrImm adshadowaxe_three_ad_zombies_and_an {71071}; // "adshadowaxe: three AD zombies and an AD knight ahead; the..."
constexpr game::StrImm adwidow {71045}; // "adwidow"
constexpr game::StrImm adwidow_s_s_s_nl {71034}; // "adwidow: %s: %s (%s)\n"
constexpr game::StrImm adwidow_the_widowmaker_in_the_off {71069}; // "adwidow: the Widowmaker in the off hand, empty; the check..."
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm fail {53507}; // "FAIL"
constexpr game::StrImm first_shot_g_s_after_the {71036}; // "first shot %g s after the press; from rest %g s (spin-up %g)"
constexpr game::StrImm first_shot_waits_for_the_barrels {71037}; // "first shot waits for the barrels: from rest about the spi..."
constexpr game::StrImm full_auto_the_trigger_held_2 {71039}; // "full auto: the trigger held 2 s fires a shell each refire..."
constexpr game::StrImm g {54991}; // "%g"
constexpr game::StrImm g_bolts {71019}; // "%g bolts"
constexpr game::StrImm g_bolts_in_72_frames {71015}; // "%g bolts in 72 frames"
constexpr game::StrImm g_drawn {71013}; // "%g drawn"
constexpr game::StrImm g_drawn_in_72_frames {71017}; // "%g drawn in 72 frames"
constexpr game::StrImm g_in_its_tube_of_g {71044}; // "%g in its tube of %g (-1: no Widowmaker in hand); the res..."
constexpr game::StrImm g_of_g {71068}; // "%g of %g"
constexpr game::StrImm g_of_g_after_g_inserts {71056}; // "%g of %g after %g inserts"
constexpr game::StrImm g_s_after_the_press_spin {71038}; // "%g s after the press, spin-up %g"
constexpr game::StrImm g_shells_a_handful_g {71052}; // "%g shells, a handful %g"
constexpr game::StrImm g_shots_g_expected_at_g {71040}; // "%g shots, %g expected at %g s; %g left in the tube"
constexpr game::StrImm it_fires_its_plasma_bolts {71014}; // "it fires its plasma bolts"
constexpr game::StrImm it_fires_no_plasma_bolts {71018}; // "it fires no plasma bolts"
constexpr game::StrImm it_holds_g_the_reserve_g {71033}; // "it holds %g, the reserve %g (was %g)"
constexpr game::StrImm it_loads_by_hand_never_broken {71048}; // "it loads by hand (never broken open)"
constexpr game::StrImm its_cell_s_well_is_found {71021}; // "its cell's well is found"
constexpr game::StrImm its_shell_port_is_found {71046}; // "its shell port is found"
constexpr game::StrImm its_shots_come_from_the_tube {71041}; // "its shots come from the tube, not the reserve"
constexpr game::StrImm its_tube_fills {71055}; // "its tube fills"
constexpr game::StrImm its_tube_s_size {71050}; // "its tube's size"
constexpr game::StrImm load_point_v_box_g_model {71022}; // "load point %v, box %g, model %s"
constexpr game::StrImm load_point_v_model_s {71047}; // "load point %v, model %s"
constexpr game::StrImm manual_g {71049}; // "manual %g"
constexpr game::StrImm monster_knight {53524}; // "monster_knight"
constexpr game::StrImm monster_zombie {53635}; // "monster_zombie"
constexpr game::StrImm most_in_one_insert_g {71054}; // "most in one insert %g"
constexpr game::StrImm none {71066}; // "(none)"
constexpr game::StrImm pass {53506}; // "PASS"
constexpr game::StrImm pressed_again_while_still_spinning_it {71035}; // "pressed again while still spinning, it fires sooner"
constexpr game::StrImm progs_v_plasma_mdl_vr {70373}; // "progs/v_plasma.mdl#vr"
constexpr game::StrImm progs_v_shot3_mdl_vr {70371}; // "progs/v_shot3.mdl#vr"
constexpr game::StrImm reserve_g_was_g {71042}; // "reserve %g, was %g"
constexpr game::StrImm right_2f_down_2f_ahead_2f {71024}; // "right %.2f, down %.2f, ahead %.2f"
constexpr game::StrImm size_g_it_holds_g_want {71031}; // "size %g, it holds %g, want %g"
constexpr game::StrImm taken_g {71029}; // "taken %g"
constexpr game::StrImm test_141 {71025}; // "test 141"
constexpr game::StrImm the_ball_hit_the_floor_g {71058}; // "the ball hit the floor (%g frames)"
constexpr game::StrImm the_cell_ejected {71026}; // "the cell ejected"
constexpr game::StrImm the_cell_leaves_out_of_its {71023}; // "the cell leaves out of its inner side"
constexpr game::StrImm the_lightning_gun_held_firing_draws {71016}; // "the lightning gun held firing draws its stream"
constexpr game::StrImm the_plasma_gun_held_firing_draws {71012}; // "the Plasma Gun held firing draws no lightning stream"
constexpr game::StrImm the_plasma_gun_still_in_the {71064}; // "the Plasma Gun still in the main hand (weapon %g, model %s)"
constexpr game::StrImm the_pouch_gives_a_handful_for {71051}; // "the pouch gives a handful for it"
constexpr game::StrImm the_toolgun_s_plasma_gun_laid {71065}; // "the toolgun's Plasma Gun laid, model %s"
constexpr game::StrImm the_toolgun_s_widowmaker_comes_loaded {71067}; // "the toolgun's Widowmaker comes loaded"
constexpr game::StrImm the_trigger_held {71010}; // "the trigger held"
constexpr game::StrImm timed_out_never_held {71011}; // "timed out: never held"
constexpr game::StrImm vr_adsa_timer {71059}; // "vr_adsa_timer"
constexpr game::StrImm was_in_g {71027}; // "was in %g"
constexpr game::StrImm weapon_supershotgun {54096}; // "weapon_supershotgun"
constexpr game::StrImm widowmaker {70372}; // "Widowmaker"
} // namespace qstr
using game::Ent;
using game::FnFrame;
using game::SelfScope;
namespace bi = game::bi;
} // namespace

namespace qc
{


// vr_ad_upgrades_test.qc:17
void AD_ShadowAxeCheck (game::Str xWhat, float xOk, game::Str xGot)
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_ShadowAxeCheck);
	int ternary;
	if (xOk != 0.0f)
	{
		ternary = qstr::pass.id ();
	}
	else
	{
		ternary = qstr::fail.id ();
	}
	bi::bprint (bi::sprintf (qstr::adshadowaxe_s_s_s_nl, xWhat, ternary, xGot));
	qc::VR_Test_Count (xOk);
}

// vr_ad_upgrades_test.qc:23
void AD_PlasmaCheck (game::Str xWhat, float xOk, game::Str xGot)
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_PlasmaCheck);
	int ternary;
	if (xOk != 0.0f)
	{
		ternary = qstr::pass.id ();
	}
	else
	{
		ternary = qstr::fail.id ();
	}
	bi::bprint (bi::sprintf (qstr::adplasma_s_s_s_nl, xWhat, ternary, xGot));
	qc::VR_Test_Count (xOk);
}

// vr_ad_upgrades_test.qc:30
void AD_ShadowAxeGive (Ent p, float xShadow)
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_ShadowAxeGive);
	if (E (p)->weapon != WID_AXE)
	{
		qc::VRGiveEntWeapon (p, qk::cVR_MainHand, WID_AXE, 0.0f, qc::WeaponIdToBaseClipSize (WID_AXE));
	}
	float t0 = E (p)->weaponinst.bits ();
	Ent (QI (t0)).set (&qfields::wi_adup, xShadow != 0.0f ? qk::ad_IT_UPGRADE_AXE : 0.0f);
}

// vr_ad_upgrades_test.qc:40
void AD_ShadowAxeBlow (Ent p, Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_ShadowAxeBlow);
	int os = G->self.ofs ();
	G->self = p;
	// (p's)
	int b = qc::VR_Blow (game::self (), qk::cVR_MainHand).ofs ();
	G->self = Ent (os);
	glm::vec3 at = (E (e)->absmin + E (e)->absmax) * 0.5f;
	glm::vec3 dir = qbi::normalize (at - (E (p)->origin + E (p)->view_ofs));
	Ent (b).set (&qfields::mh_c_ent, e);
	Ent (b).set (&qfields::mh_c_pos, at - (dir * 4.0f));
	Ent (b).set (&qfields::mh_c_dir, dir);
	Ent (b).set (&qfields::mh_c_normal, dir * -1.0f);
	Ent (b).set (&qfields::mh_strength, 1.0f);
	G->self = p;
	qc::VRSetMeleeHitSoundPlayed (game::self (), qk::cVR_MainHand, 0.0f);
	if (qbi::cvar_hget (G->cvarh_developer) != 0.0f)
	{
		float t3 = !(!(float)((int)E (p)->vrbits0 & (int)qk::QVR_VRBITS0_HANDSTRACKED));
		float t90 = qc::VR_Blow_Contact (game::self (), qk::cVR_MainHand);
		bi::bprint (
		    bi::sprintf (qstr::adshadowaxe_blow_on_s_tracked_g, E (e)->classname.bits (), t3, E (p)->ishuman, t90, E (e)->ad_inpain));
	}
	qc::W_FireAxe (qk::cVR_MainHand);
	if (qbi::cvar_hget (G->cvarh_developer) != 0.0f)
	{
		bi::bprint (
		    bi::sprintf (qstr::adshadowaxe_after_mark_g_inpain_g, E (e)->ad_axhitme, E (e)->ad_inpain, E (e)->health));
	}
	G->self = Ent (os);
	Ent (b).set (&qfields::mh_c_ent, G->world);
	Ent (b).set (&qfields::mh_c_pos, glm::vec3 (0.0f, 0.0f, 0.0f));
}

// vr_ad_upgrades_test.qc:70
float AD_ShadowAxeGone (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_ShadowAxeGone);
	return (E (e)->health <= 0.0f) || (E (e)->deadflag > 0.0f) || QCPP_SEQ (E (e)->model, qstr::empty) ||
	       (E (e)->modelindex == 0.0f);
}

// vr_ad_upgrades_test.qc:75
void AD_ShadowAxeTestRun ()
{
	qcvm_t* const vm = qcvm;
	float* const qg = vm->globals;
	QCCpp_EnterFn (vm, 19774);
	constexpr int l_holstered = 77516;
	constexpr int l_p = 77499;
	constexpr int l_os = 77500;
	constexpr int l_up = 77501;
	constexpr int l_return = 1;
	constexpr int l_plain = 77502;
	constexpr int l_locked_9074 = 77531;
	constexpr int l_longanim = 77503;
	constexpr int l_withShadow = 77504;
	constexpr int l_withAxe = 77505;
	constexpr int l_down = 77506;
	constexpr int l_b = 77507;
	constexpr int l_n = 77508;
	constexpr int l_pp = 77509;
	constexpr int l_cp = 77512;
	constexpr int l_keptByAxe = 77515;
	constexpr int l_i = 77524;
	constexpr int l_inst = 77525;
	constexpr int l_ternary = 77526;
	constexpr int l_carried = 77527;
	constexpr int l_notCarried = 77528;
	constexpr int l_j = 77529;
	constexpr int l_back = 77530;
	I (l_p) = QCPP_LOAD (I (g::self), fld::owner);
	I (l_os) = I (g::self);
	// VR_Test_BeginFlags("adshadowaxe", VR_TEST_LOUD);
	I (g::parm0) = PR_SetEngineString ("adshadowaxe");
	I (g::parm1) = I (g::VR_TEST_LOUD_);
	QCPP_CALL (641769, 2, game::entry<qc::VR_Test_BeginFlags>);
	I (g::self) = I (l_p);
	I (g::parm0) = I (l_p);
	I (g::parm1) = I (g::VR_TEST_LOUD_);
	QCPP_CALL (641773, 2, game::entry<qc::AD_ShadowAxeGive>);
	// float up = AD_AxeScale(cVR_MainHand);
	I (g::parm0) = I (g::VR_TEST_LOUD_);
	QCPP_CALL (641775, 1, game::entry<qc::AD_AxeScale>);
	I (l_up) = I (l_return);
	I (g::parm0) = I (l_p);
	I (g::parm1) = I (g::FALSE_);
	QCPP_CALL (641779, 2, game::entry<qc::AD_ShadowAxeGive>);
	// float plain = AD_AxeScale(cVR_MainHand);
	I (g::parm0) = I (g::VR_TEST_LOUD_);
	QCPP_CALL (641781, 1, game::entry<qc::AD_AxeScale>);
	I (l_plain) = I (l_return);
	I (g::self) = I (l_os);
	// AD_ShadowAxeCheck("the blow (AD's 35 for 20)", up == ad_DAMAGE_PLAYAXE2 / ad_DAMAGE_PLAYAXE1 && plain == 1,
	F (l_locked_9074) = F (l_up) == 1.75f;
	F (86939) = F (l_plain) == 1.0f;
	F (l_locked_9074) = F (l_locked_9074) && F (86939);
	I (g::parm0) = PR_SetEngineString ("x%g, the axe's x%g");
	I (g::parm1) = I (l_up);
	I (g::parm2) = I (l_plain);
	QCPP_BUILTIN (641790, 3, 65); // sprintf
	I (g::parm0) = PR_SetEngineString ("the blow (AD's 35 for 20)");
	I (g::parm1) = I (l_locked_9074);
	I (g::parm2) = I (l_return);
	QCPP_CALL (641794, 3, game::entry<qc::AD_ShadowAxeCheck>);
	I (g::parm0) = I (l_p);
	I (g::parm1) = I (g::VR_TEST_LOUD_);
	QCPP_CALL (641797, 2, game::entry<qc::AD_ShadowAxeGive>);
	I (l_locked_9074) = QCPP_ADDRESS (I (g::vr_adsa_z1), fld::ad_inpain, 641798);
	QCPP_STOREP (I (l_locked_9074), I (617));
	I (g::parm0) = I (l_p);
	I (g::parm1) = I (g::vr_adsa_z1);
	QCPP_CALL (641802, 2, game::entry<qc::AD_ShadowAxeBlow>);
	I (g::parm0) = I (g::vr_adsa_z1);
	QCPP_CALL (641804, 1, game::entry<qc::AD_ShadowAxeGone>);
	I (g::parm1) = QCPP_LOAD (I (g::vr_adsa_z1), fld::ad_axhitme);
	I (g::parm2) = QCPP_LOAD (I (g::vr_adsa_z1), fld::health);
	I (g::parm3) = QCPP_LOAD (I (g::vr_adsa_z1), fld::deadflag);
	I (g::parm0) = PR_SetEngineString ("mark %g, health %g, deadflag %g");
	I (l_locked_9074) = I (g::return_);
	QCPP_BUILTIN (641810, 4, 65); // sprintf
	I (g::parm0) = PR_SetEngineString ("a zombie in pain, the Shadow Axe's blow: gibbed");
	I (g::parm1) = I (l_locked_9074);
	I (g::parm2) = I (l_return);
	QCPP_CALL (641814, 3, game::entry<qc::AD_ShadowAxeCheck>);
	I (g::parm0) = I (l_p);
	I (g::parm1) = I (g::FALSE_);
	QCPP_CALL (641817, 2, game::entry<qc::AD_ShadowAxeGive>);
	I (l_locked_9074) = QCPP_ADDRESS (I (g::vr_adsa_z2), fld::ad_inpain, 641818);
	QCPP_STOREP (I (l_locked_9074), I (617));
	I (g::parm0) = I (l_p);
	I (g::parm1) = I (g::vr_adsa_z2);
	QCPP_CALL (641822, 2, game::entry<qc::AD_ShadowAxeBlow>);
	I (g::parm0) = I (g::vr_adsa_z2);
	QCPP_CALL (641824, 1, game::entry<qc::AD_ShadowAxeGone>);
	F (l_locked_9074) = !F (l_return);
	I (g::parm1) = QCPP_LOAD (I (g::vr_adsa_z2), fld::health);
	I (g::parm2) = QCPP_LOAD (I (g::vr_adsa_z2), fld::deadflag);
	I (g::parm0) = PR_SetEngineString ("health %g, deadflag %g");
	QCPP_BUILTIN (641829, 3, 65); // sprintf
	I (g::parm0) = PR_SetEngineString ("a zombie in pain, the axe's blow: not gibbed");
	I (g::parm1) = I (l_locked_9074);
	I (g::parm2) = I (l_return);
	QCPP_CALL (641833, 3, game::entry<qc::AD_ShadowAxeCheck>);
	I (l_longanim) = QCPP_LOAD (I (g::vr_adsa_k), fld::ad_pain_longanim);
	I (g::self) = I (l_p);
	I (g::parm0) = I (l_p);
	I (g::parm1) = I (g::VR_TEST_LOUD_);
	QCPP_CALL (641838, 2, game::entry<qc::AD_ShadowAxeGive>);
	// AD_AxeMark(cVR_MainHand, vr_adsa_k);
	I (g::parm0) = I (g::VR_TEST_LOUD_);
	I (g::parm1) = I (g::vr_adsa_k);
	QCPP_CALL (641841, 2, game::entry<qc::AD_AxeMark>);
	I (g::self) = I (g::vr_adsa_k);
	I (l_locked_9074) = QCPP_ADDRESS (I (g::vr_adsa_k), fld::ad_pain_finstate, 641843);
	QCPP_STOREP (I (l_locked_9074), I (g::time));
	I (g::parm0) = I (l_p);
	F (g::parm1) = 10.0f;
	QCPP_CALL (641847, 2, game::entrySelf<qc::ad_monster_pain_check>);
	I (l_withShadow) = QCPP_LOAD (I (g::vr_adsa_k), fld::ad_pain_check);
	I (g::self) = I (l_p);
	I (g::parm0) = I (l_p);
	I (g::parm1) = I (g::FALSE_);
	QCPP_CALL (641852, 2, game::entry<qc::AD_ShadowAxeGive>);
	// AD_AxeMark(cVR_MainHand, vr_adsa_k);
	I (g::parm0) = I (g::VR_TEST_LOUD_);
	I (g::parm1) = I (g::vr_adsa_k);
	QCPP_CALL (641855, 2, game::entry<qc::AD_AxeMark>);
	I (g::self) = I (g::vr_adsa_k);
	I (g::parm0) = I (l_p);
	F (g::parm1) = 10.0f;
	QCPP_CALL (641859, 2, game::entrySelf<qc::ad_monster_pain_check>);
	I (l_withAxe) = QCPP_LOAD (I (g::vr_adsa_k), fld::ad_pain_check);
	I (g::self) = I (l_os);
	F (l_locked_9074) = F (l_longanim) != 0.0f;
	F (l_locked_9074) = F (l_withShadow) == 2.0f;
	F (l_locked_9074) = F (l_longanim) && F (l_locked_9074);
	F (86939) = F (l_withAxe) != 2.0f;
	F (l_locked_9074) = F (l_locked_9074) && F (86939);
	I (g::parm0) = PR_SetEngineString ("long animation %g, Shadow Axe %g, axe %g");
	I (g::parm1) = I (l_longanim);
	I (g::parm2) = I (l_withShadow);
	I (g::parm3) = I (l_withAxe);
	QCPP_BUILTIN (641871, 4, 65); // sprintf
	I (g::parm0) = PR_SetEngineString ("a knight's long pain: the Shadow Axe's only");
	I (g::parm1) = I (l_locked_9074);
	I (g::parm2) = I (l_return);
	QCPP_CALL (641875, 3, game::entry<qc::AD_ShadowAxeCheck>);
	I (g::self) = I (g::vr_adsa_z3);
	I (g::parm0) = I (g::ad_MONAI_ZOMBIEUPB);
	QCPP_CALL (641878, 1, game::entrySelf<qc::ad_zombie_onground>);
	I (g::self) = I (l_os);
	I (l_locked_9074) = QCPP_LOAD (I (g::vr_adsa_z3), fld::ad_bodyonflr);
	F (l_down) = QCPP_SEQ (I (l_locked_9074), I (g::ad_MON_ONFLR));
	I (g::self) = I (l_p);
	// entity b = VR_Blow(cVR_MainHand); // (p's)
	I (g::parm0) = I (g::VR_TEST_LOUD_);
	QCPP_CALL (641884, 1, game::entrySelf<qc::VR_Blow>);
	I (l_b) = I (l_return);
	I (g::self) = I (l_os);
	I (l_n) = QCPP_LOAD (I (l_b), fld::mh_n);
	QCPP_LOADV (l_pp, I (l_b), fld::mh_pp);
	QCPP_LOADV (l_cp, I (l_b), fld::mh_cp);
	I (l_locked_9074) = QCPP_ADDRESS (I (l_b), fld::mh_n, 641890);
	QCPP_STOREP (I (l_locked_9074), I (617));
	QCPP_LOADV (86880, I (g::vr_adsa_z3), fld::origin);
	QCPP_VADD (86880, 86880, 71000);
	I (l_locked_9074) = QCPP_ADDRESS (I (l_b), fld::mh_pp, 641894);
	QCPP_STOREPV (I (l_locked_9074), 86880);
	QCPP_LOADV (86880, I (g::vr_adsa_z3), fld::origin);
	QCPP_VADD (86880, 86880, 68709);
	I (l_locked_9074) = QCPP_ADDRESS (I (l_b), fld::mh_cp, 641898);
	QCPP_STOREPV (I (l_locked_9074), 86880);
	I (g::self) = I (l_p);
	I (g::parm0) = I (l_p);
	I (g::parm1) = I (g::FALSE_);
	QCPP_CALL (641903, 2, game::entry<qc::AD_ShadowAxeGive>);
	// AD_ShadowAxeChop(cVR_MainHand, b); // the plain axe: nothing
	I (g::parm0) = I (g::VR_TEST_LOUD_);
	I (g::parm1) = I (l_b);
	QCPP_CALL (641906, 2, game::entry<qc::AD_ShadowAxeChop>);
	I (l_locked_9074) = QCPP_LOAD (I (g::vr_adsa_z3), fld::ad_bodyonflr);
	F (l_keptByAxe) = QCPP_SEQ (I (l_locked_9074), I (g::ad_MON_ONFLR));
	I (g::parm0) = I (l_p);
	I (g::parm1) = I (g::VR_TEST_LOUD_);
	QCPP_CALL (641911, 2, game::entry<qc::AD_ShadowAxeGive>);
	// AD_ShadowAxeChop(cVR_MainHand, b);
	I (g::parm0) = I (g::VR_TEST_LOUD_);
	I (g::parm1) = I (l_b);
	QCPP_CALL (641914, 2, game::entry<qc::AD_ShadowAxeChop>);
	I (g::self) = I (l_os);
	I (l_locked_9074) = QCPP_ADDRESS (I (l_b), fld::mh_n, 641916);
	QCPP_STOREP (I (l_locked_9074), I (l_n));
	I (l_locked_9074) = QCPP_ADDRESS (I (l_b), fld::mh_pp, 641918);
	QCPP_STOREPV (I (l_locked_9074), l_pp);
	I (l_locked_9074) = QCPP_ADDRESS (I (l_b), fld::mh_cp, 641920);
	QCPP_STOREPV (I (l_locked_9074), l_cp);
	F (l_locked_9074) = F (l_down) != 0.0f;
	F (l_locked_9074) = F (l_down) && F (l_keptByAxe);
	if (I (l_locked_9074))
	{
		I (86939) = QCPP_LOAD (I (g::vr_adsa_z3), fld::ad_bodyonflr);
		F (86939) = QCPP_SNE (I (86939), I (g::ad_MON_ONFLR));
	}
	F (l_locked_9074) = F (l_locked_9074) && F (86939);
	if (I (l_locked_9074))
	{
		I (g::parm0) = I (g::vr_adsa_z3);
		QCPP_CALL (641930, 1, game::entry<qc::AD_ShadowAxeGone>);
	}
	F (l_locked_9074) = F (l_locked_9074) && F (l_return);
	I (g::parm3) = QCPP_LOAD (I (g::vr_adsa_z3), fld::health);
	I (g::parm0) = PR_SetEngineString ("down %g, the axe left it %g, health %g");
	I (g::parm1) = I (l_down);
	I (g::parm2) = I (l_keptByAxe);
	QCPP_BUILTIN (641936, 4, 65); // sprintf
	I (g::parm0) = PR_SetEngineString ("a zombie on the floor, the Shadow Axe's swing through it: chopped");
	I (g::parm1) = I (l_locked_9074);
	I (g::parm2) = I (l_return);
	QCPP_CALL (641940, 3, game::entry<qc::AD_ShadowAxeCheck>);
	F (l_i) = 1.0f;
	for (;;)
	{
		F (l_locked_9074) = F (l_i) < 8.0f;
		if (!I (l_locked_9074))
			break;
		I (g::parm0) = I (l_p);
		I (g::parm1) = I (l_i);
		QCPP_CALL (641946, 2, game::entry<qc::AD_CarriedInst>);
		I (l_inst) = I (l_return);
		F (l_locked_9074) = I (l_inst) != I (g::world);
		if (I (l_locked_9074))
		{
			I (l_locked_9074) = QCPP_LOAD (I (l_inst), fld::wi_adup);
			F (l_ternary) = (float)((int)F (l_locked_9074) & (int)F (g::ad_IT_UPGRADE_AXE));
		}
		else
		{
			F (l_ternary) = 0.0f;
		}
		I (g::parm0) = I (l_i);
		I (g::parm1) = I (l_ternary);
		F (l_holstered + game::arrayIndex (F (OFS_PARM0), 8)) = F (OFS_PARM1);
		F (l_locked_9074) = I (l_inst) != I (g::world);
		if (I (l_locked_9074))
		{
			I (l_locked_9074) = QCPP_LOAD (I (l_inst), fld::wi_adup);
			I (g::parm0) = I (l_i);
			I (OFS_RETURN) = I (l_holstered + game::arrayIndex (F (OFS_PARM0), 8));
			F (l_locked_9074) = F (l_locked_9074) - F (l_return);
			I (86939) = QCPP_ADDRESS (I (l_inst), fld::wi_adup, 641963);
			QCPP_STOREP (I (86939), I (l_locked_9074));
		}
		F (l_i) = F (l_i) + 1.0f;
	}
	I (g::parm0) = I (l_p);
	I (g::parm1) = I (g::VR_TEST_LOUD_);
	QCPP_CALL (641969, 2, game::entry<qc::AD_ShadowAxeGive>);
	I (g::parm0) = I (l_p);
	I (g::parm1) = I (g::ad_IT_UPGRADE_AXE);
	QCPP_CALL (641972, 2, game::entry<qc::VR_AD_HasUpgrade>);
	I (l_carried) = I (l_return);
	I (g::parm0) = I (l_p);
	I (g::parm1) = I (g::FALSE_);
	QCPP_CALL (641976, 2, game::entry<qc::AD_ShadowAxeGive>);
	I (g::parm0) = I (l_p);
	I (g::parm1) = I (g::ad_IT_UPGRADE_AXE);
	QCPP_CALL (641979, 2, game::entry<qc::VR_AD_HasUpgrade>);
	I (l_notCarried) = I (l_return);
	F (l_j) = 1.0f;
	for (;;)
	{
		F (l_locked_9074) = F (l_j) < 8.0f;
		if (!I (l_locked_9074))
			break;
		I (g::parm0) = I (l_p);
		I (g::parm1) = I (l_j);
		QCPP_CALL (641986, 2, game::entry<qc::AD_CarriedInst>);
		I (l_back) = I (l_return);
		F (l_locked_9074) = I (l_back) != I (g::world);
		if (I (l_locked_9074))
		{
			I (l_locked_9074) = QCPP_LOAD (I (l_back), fld::wi_adup);
			I (g::parm0) = I (l_j);
			I (OFS_RETURN) = I (l_holstered + game::arrayIndex (F (OFS_PARM0), 8));
			F (l_locked_9074) = (float)((int)F (l_locked_9074) | (int)F (l_return));
			I (86939) = QCPP_ADDRESS (I (l_back), fld::wi_adup, 641994);
			QCPP_STOREP (I (86939), I (l_locked_9074));
		}
		F (l_j) = F (l_j) + 1.0f;
	}
	F (l_locked_9074) = F (l_carried) != 0.0f;
	F (l_locked_9074) = !F (l_notCarried);
	F (l_locked_9074) = F (l_carried) && F (l_locked_9074);
	I (g::parm0) = PR_SetEngineString ("carried %g, without it %g");
	I (g::parm1) = I (l_carried);
	I (g::parm2) = I (l_notCarried);
	QCPP_BUILTIN (642004, 3, 65); // sprintf
	I (g::parm0) = PR_SetEngineString ("a trigger's upgrade_axe key: the Shadow Axe carried");
	I (g::parm1) = I (l_locked_9074);
	I (g::parm2) = I (l_return);
	QCPP_CALL (642008, 3, game::entry<qc::AD_ShadowAxeCheck>);
	QCPP_CALL (642009, 0, game::entry<qc::VR_Test_Verdict>);
	I (g::parm0) = I (l_p);
	I (g::parm1) = I (g::VR_TEST_LOUD_);
	QCPP_CALL (642012, 2, game::entry<qc::AD_ShadowAxeGive>);
	// (the second zombie stays: to try the Shadow Axe on)
	F (l_locked_9074) = I (g::vr_adsa_k) != I (g::world);
	if (I (l_locked_9074))
	{
		I (g::parm0) = I (g::vr_adsa_k);
		QCPP_BUILTIN (642016, 1, 14); // remove
	}
	I (g::parm0) = I (g::self);
	QCPP_BUILTIN (642018, 1, 14); // remove
	QCPP_RETURN (0, 642019);
	return;
}

// vr_ad_upgrades_test.qc:181
void AD_PlasmaBoltTestRun ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_PlasmaBoltTestRun);
	float held, t2;
	int p = E (G->self)->owner.ofs ();
	{
		const SelfScope selfScope {Ent (p)};
		// float held = VRGetFireButtonPressed(cVR_MainHand);
		held = E (G->self)->button0 + (E (G->self)->button3 * 0.0f);
	}
	// (every frame)
	game::self ().set (&qfields::nextthink, G->time + 0.00100000005f);
	if (!QI (held))
	{
		G->vr_adpb_waited = G->vr_adpb_waited + 1.0f;
		if (G->vr_adpb_waited > 360.0f)
		{
			qc::AD_PlasmaCheck (qstr::the_trigger_held, 0.0f, qstr::timed_out_never_held);
			qc::VR_Test_Verdict ();
			bi::remove (G->self);
		}
		return;
	}
	G->vr_adpb_frames = G->vr_adpb_frames + 1.0f;
	if (G->vr_adpb_frames < 72.0f)
	{
		return;
	}
	float draws = G->vr_lg_trail_draws - G->vr_adpb_draws;
	float shots = G->ad_plasma_shots - G->vr_adpb_shots;
	if (G->vr_adpb_phase == 0.0f)
	{
		t2 = draws == 0.0f;
		bi::sprintf (qstr::g_drawn, draws);
		qc::AD_PlasmaCheck (qstr::the_plasma_gun_held_firing_draws, t2, game::Str (QI (F (OFS_RETURN))));
		t2 = shots >= 3.0f;
		bi::sprintf (qstr::g_bolts_in_72_frames, shots);
		qc::AD_PlasmaCheck (qstr::it_fires_its_plasma_bolts, t2, game::Str (QI (F (OFS_RETURN))));
		// (the same record, a plain lightning gun)
		E (p)->weaponinst.set (&qfields::wi_adup, 0.0f);
		Ent (p).set (&qfields::weaponmodel, qc::WeaponIdToModel (WID_LIGHTNING, 0.0f));
		Ent (p).set (&qfields::ammo_cells, 100.0f);
		qc::AD_SyncWeaponModels (Ent (p));
		G->vr_adpb_phase = 1.0f;
		G->vr_adpb_frames = 0.0f;
		G->vr_adpb_draws = G->vr_lg_trail_draws;
		G->vr_adpb_shots = G->ad_plasma_shots;
		return;
	}
	t2 = draws >= 60.0f;
	bi::sprintf (qstr::g_drawn_in_72_frames, draws);
	qc::AD_PlasmaCheck (qstr::the_lightning_gun_held_firing_draws, t2, game::Str (QI (F (OFS_RETURN))));
	t2 = shots == 0.0f;
	bi::sprintf (qstr::g_bolts, shots);
	qc::AD_PlasmaCheck (qstr::it_fires_no_plasma_bolts, t2, game::Str (QI (F (OFS_RETURN))));
	qc::VR_Test_Verdict ();
	bi::remove (G->self);
}

// vr_ad_upgrades_test.qc:230
void AD_PlasmaCellTestRun ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_PlasmaCellTestRun);
	int p = E (G->self)->owner.ofs ();
	{
		const SelfScope selfScope {Ent (p)};
		float h = qk::cVR_OffHand;
		qc::VR_Test_BeginFlags (qstr::adplasma, qk::VR_TEST_LOUD);
		float found = qvne (E (p)->offloadportpos, glm::vec3 (0.0f, 0.0f, 0.0f)) && qc::VR_Reload_HasMagBox (Ent (p), h);
		float t0 = found && QCPP_SEQ (E (p)->weaponmodel2, qstr::progs_v_plasma_mdl_vr);
		F (OFS_RETURN) = qc::VR_Reload_HasMagBox (Ent (p), h);
		bi::sprintf (qstr::load_point_v_box_g_model, E (p)->offloadportpos, F (OFS_RETURN), E (p)->weaponmodel2.bits ());
		qc::AD_PlasmaCheck (qstr::its_cell_s_well_is_found, t0, game::Str (QI (F (OFS_RETURN))));
		glm::vec3 out = qc::VR_Reload_MagOutWay (Ent (p), h);
		bi::makevectors (
		    (E (p)->handrot * float (h != qk::cVR_OffHand)) + (E (p)->offhandrot * float (h == qk::cVR_OffHand)));
		float side = qdot (out, G->v_right);
		float down = qdot (out, G->v_up) * -1.0f;
		float ahead = qdot (out, G->v_forward);
		float t1 = side > 0.800000012f;
		bi::sprintf (qstr::right_2f_down_2f_ahead_2f, side, down, ahead);
		qc::AD_PlasmaCheck (qstr::the_cell_leaves_out_of_its, t1, game::Str (QI (F (OFS_RETURN))));
		float was = qc::VR_Reload_MagIn (Ent (p), h);
		int cell = G->world.ofs ();
		if (was != 0.0f)
		{
			cell = qc::VR_Reload_Eject (Ent (p), h, out * 40.0f, -1.0f, qstr::test_141).ofs ();
		}
		t1 = (was && !qc::VR_Reload_MagIn (Ent (p), h)) && (cell != G->world.ofs ());
		bi::sprintf (qstr::was_in_g, was);
		qc::AD_PlasmaCheck (qstr::the_cell_ejected, t1, game::Str (QI (F (OFS_RETURN))));
		qc::VR_Reload_PlayerFrame ();
		qc::VR_Reload_Take (qk::cVR_MainHand);
		int r = qc::VR_Carry_Held (Ent (p), qk::cVR_MainHand).ofs ();
		if (r != G->world.ofs ())
		{
			glm::vec3 v3 = E (r)->origin + E (p)->offloadportpos;
			bi::setorigin (Ent (r), v3 - qc::VR_Reload_RoundRef (Ent (r)));
			Ent (r).set (&qfields::vr_ammo_fresh, 0.0f);
			qc::VR_Reload_HeldFrame (qk::cVR_MainHand, Ent (r));
		}
		t1 = r != G->world.ofs () && qc::VR_Reload_MagIn (Ent (p), h);
		bi::sprintf (qstr::taken_g, float (r != G->world.ofs ()));
		qc::AD_PlasmaCheck (qstr::a_cell_brought_to_its_load, t1, game::Str (QI (F (OFS_RETURN))));
		float size = qbi::rint (qbi::cvar_hget (G->cvarh_vr_ad_plasmagun_cell));
		t1 = qc::VR_ClipSizeIn (Ent (p), h) == size && qc::VRGetEntWeaponClip (Ent (p), h) == size;
		float t2 = qc::VR_ClipSizeIn (Ent (p), h);
		F (OFS_RETURN) = qc::VRGetEntWeaponClip (Ent (p), h);
		bi::sprintf (qstr::size_g_it_holds_g_want, t2, F (OFS_RETURN), size);
		qc::AD_PlasmaCheck (qstr::a_cell_from_the_pouch_holds, t1, game::Str (QI (F (OFS_RETURN))));
		int spent = qc::VR_Reload_Eject (Ent (p), h, out * 40.0f, -1.0f, qstr::test_141).ofs ();
		float before = E (p)->ammo_cells;
		int full = qc::VR_Reload_MakeRound (WID_LIGHTNING,
		                                    qk::AID_CELLS,
		                                    36.0f,
		                                    E (p)->offloadportpos,
		                                    (E (p)->handrot * float (h != qk::cVR_OffHand)) +
		                                        (E (p)->offhandrot * float (h == qk::cVR_OffHand)))
		               .ofs ();
		qc::VR_Reload_SeatMagInto (h, Ent (full), 0.0f);
		t2 = ((spent != G->world.ofs ()) && (qc::VRGetEntWeaponClip (Ent (p), h) == size)) &&
		     E (p)->ammo_cells == ((before + 36.0f) - size);
		F (OFS_RETURN) = qc::VRGetEntWeaponClip (Ent (p), h);
		bi::sprintf (qstr::it_holds_g_the_reserve_g, F (OFS_RETURN), E (p)->ammo_cells, before);
		qc::AD_PlasmaCheck (qstr::a_thunderbolt_s_full_cell_gives, t2, game::Str (QI (F (OFS_RETURN))));
		qc::VR_Test_Verdict ();
	}
	bi::remove (G->self);
}

// vr_ad_upgrades_test.qc:286
void AD_WidowCheck (game::Str xWhat, float xOk, game::Str xGot)
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_WidowCheck);
	int ternary;
	if (xOk != 0.0f)
	{
		ternary = qstr::pass.id ();
	}
	else
	{
		ternary = qstr::fail.id ();
	}
	bi::bprint (bi::sprintf (qstr::adwidow_s_s_s_nl, xWhat, ternary, xGot));
	qc::VR_Test_Count (xOk);
}

// vr_ad_upgrades_test.qc:294
void AD_WidowFireRun ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_WidowFireRun);
	float t1 = F (86955); // (read before written on a path: the VM's slot)
	float spinup, d, shots, rate, expect, touching, tube, got, ternary, t0;
	int p, os, pk;
	p = E (G->self)->owner.ofs ();
	os = G->self.ofs ();
	spinup = qbi::max_ (0.00999999978f, qbi::cvar_hget (G->cvarh_vr_ad_widowmaker_spinup));
	if (G->vr_adwm_phase == 1.0f)
	{
		G->self = Ent (p);
		if (G->time < G->vr_adwm_rest)
		{
			qc::AD_WidowmakerSpinFrame (game::self (), qk::cVR_OffHand, 0.0f);
		}
		else
		{
			if (G->vr_adwm_t0 < 0.0f)
			{
				G->vr_adwm_t0 = G->time;
				G->vr_adwm_clip = qc::VRGetEntWeaponClip (Ent (p), qk::cVR_OffHand);
			}
			qc::AD_WidowmakerSpinFrame (game::self (), qk::cVR_OffHand, 1.0f);
			if (G->time >= E (p)->offhand_attack_finished)
			{
				qc::W_OffHandAttack ();
			}
			F (OFS_RETURN) = qc::VRGetEntWeaponClip (Ent (p), qk::cVR_OffHand);
			if (F (OFS_RETURN) < G->vr_adwm_clip)
			{
				d = G->time - G->vr_adwm_t0;
				t0 = d > 0.0199999996f && d < (spinup * 0.699999988f);
				bi::sprintf (qstr::first_shot_g_s_after_the, d, G->vr_adwm_first, spinup);
				qc::AD_WidowCheck (qstr::pressed_again_while_still_spinning_it, t0, game::Str (QI (F (OFS_RETURN))));
				G->vr_adwm_phase = 2.0f;
			}
		}
		G->self = Ent (os);
		t1 = QF (QCPP_ADDRESS (G->self, fld::nextthink, 642387));
		QCPP_STOREP (QI (t1), QI (G->time + 0.00999999978f));
		if (!(G->vr_adwm_phase != 2.0f))
			goto s642417;
		return;
	}
	if (G->time < G->vr_adwm_end)
	{
		G->self = Ent (p);
		qc::AD_WidowmakerSpinFrame (game::self (), qk::cVR_OffHand, 1.0f);
		if (G->time >= E (p)->offhand_attack_finished)
		{
			qc::W_OffHandAttack ();
		}
		t0 = G->vr_adwm_first < 0.0f;
		if (QI (t0))
		{
			F (OFS_RETURN) = qc::VRGetEntWeaponClip (Ent (p), qk::cVR_OffHand);
			t1 = F (OFS_RETURN) < G->vr_adwm_tube;
		}
		if (t0 && t1)
		{
			G->vr_adwm_first = G->time - G->vr_adwm_t0;
		}
		G->self = Ent (os);
		game::self ().set (&qfields::nextthink, G->time + 0.00999999978f);
		return;
	}
s642417:
	if (G->vr_adwm_phase == 0.0f)
	{
		F (OFS_RETURN) = qc::VRGetEntWeaponClip (Ent (p), qk::cVR_OffHand);
		shots = G->vr_adwm_tube - F (OFS_RETURN);
		rate = qbi::max_ (0.0199999996f, qbi::cvar_hget (G->cvarh_vr_ad_widowmaker_refire));
		expect = qbi::floor ((2.0f - spinup) / rate) + 1.0f;
		t0 = G->vr_adwm_first >= (spinup - 0.0500000007f) && G->vr_adwm_first <= (spinup + 0.100000001f);
		bi::sprintf (qstr::g_s_after_the_press_spin, G->vr_adwm_first, spinup);
		qc::AD_WidowCheck (qstr::first_shot_waits_for_the_barrels, t0, game::Str (QI (F (OFS_RETURN))));
		t0 = shots >= (expect - 1.0f) && shots <= (expect + 1.0f);
		F (OFS_RETURN) = qc::VRGetEntWeaponClip (Ent (p), qk::cVR_OffHand);
		bi::sprintf (qstr::g_shots_g_expected_at_g, shots, expect, rate, F (OFS_RETURN));
		qc::AD_WidowCheck (qstr::full_auto_the_trigger_held_2, t0, game::Str (QI (F (OFS_RETURN))));
		G->vr_adwm_phase = 1.0f;
		G->vr_adwm_t0 = -1.0f;
		G->vr_adwm_rest = G->time + 0.300000012f;
		game::self ().set (&qfields::nextthink, G->time + 0.00999999978f);
		return;
	}
	t0 = E (p)->ammo_shells == G->vr_adwm_reserve;
	bi::sprintf (qstr::reserve_g_was_g, E (p)->ammo_shells, G->vr_adwm_reserve);
	qc::AD_WidowCheck (qstr::its_shots_come_from_the_tube, t0, game::Str (QI (F (OFS_RETURN))));
	G->self = Ent (p);
	// VRGiveEntWeapon(p, cVR_MainHand, WID_FIST, 0, 0);
	qc::VRGiveEntWeapon (Ent (p), qk::cVR_MainHand, 0.0f, 0.0f, 0.0f);
	// VRGiveEntWeapon(p, cVR_OffHand, WID_FIST, 0, 0);
	qc::VRGiveEntWeapon (Ent (p), qk::cVR_OffHand, 0.0f, 0.0f, 0.0f);
	Ent (p).set (&qfields::ammo_shells, 20.0f);
	pk = bi::spawn ().ofs ();
	Ent (pk).set (&qfields::classname, qstr::weapon_supershotgun);
	Ent (pk).set (&qfields::netname, qstr::widowmaker);
	Ent (pk).set (&qfields::vr_ad_upgrade, qk::ad_IT_UPGRADE_SSG);
	touching = E (p)->touchinghand;
	Ent (p).set (&qfields::touchinghand, qk::cVR_FakeHand);
	G->self = Ent (pk);
	G->other = Ent (p);
	qc::weapon_touch ();
	Ent (p).set (&qfields::touchinghand, touching);
	bi::remove (Ent (pk));
	G->self = Ent (os);
	tube = qbi::rint (qbi::cvar_hget (G->cvarh_vr_ad_widowmaker_tube));
	t0 = qc::AD_WidowmakerIn (game::self (), Ent (p), qk::cVR_MainHand) != 0.0f;
	if (QI (t0))
	{
		t0 = qc::VRGetEntWeaponClip (Ent (p), qk::cVR_MainHand);
		ternary = t0;
	}
	else
	{
		ternary = -1.0f;
	}
	got = ternary;
	t0 = got == tube;
	bi::sprintf (qstr::g_in_its_tube_of_g, got, tube, E (p)->ammo_shells);
	qc::AD_WidowCheck (qstr::a_pickup_comes_with_its_tube, t0, game::Str (QI (F (OFS_RETURN))));
	qc::VR_Test_Verdict ();
	G->vr_ad_wspin_test = 0.0f;
	bi::remove (G->self);
}

// vr_ad_upgrades_test.qc:393
void AD_WidowTubeTestRun ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_WidowTubeTestRun);
	int p = E (G->self)->owner.ofs ();
	int os = G->self.ofs ();
	G->self = Ent (p);
	float h = qk::cVR_OffHand;
	qc::VR_Test_BeginFlags (qstr::adwidow, qk::VR_TEST_LOUD);
	float t0 = qvne (E (p)->offloadportpos, glm::vec3 (0.0f, 0.0f, 0.0f)) &&
	           QCPP_SEQ (E (p)->weaponmodel2, qstr::progs_v_shot3_mdl_vr);
	bi::sprintf (qstr::load_point_v_model_s, E (p)->offloadportpos, E (p)->weaponmodel2.bits ());
	qc::AD_WidowCheck (qstr::its_shell_port_is_found, t0, game::Str (QI (F (OFS_RETURN))));
	t0 = qc::VR_Reload_ManualInHand (Ent (p), h);
	int t1 = QI ((t0 != 0.0f) && !qc::VR_Reload_SsgBreaks (Ent (p), h));
	t0 = t0 && QF (t1);
	F (OFS_RETURN) = qc::VR_Reload_ManualInHand (Ent (p), h);
	bi::sprintf (qstr::manual_g, F (OFS_RETURN));
	qc::AD_WidowCheck (qstr::it_loads_by_hand_never_broken, t0, game::Str (QI (F (OFS_RETURN))));
	G->vr_adwm_tube = qc::VR_ClipSizeIn (Ent (p), h);
	t0 = G->vr_adwm_tube == qbi::rint (qbi::cvar_hget (G->cvarh_vr_ad_widowmaker_tube));
	bi::sprintf (qstr::g, G->vr_adwm_tube);
	qc::AD_WidowCheck (qstr::its_tube_s_size, t0, game::Str (QI (F (OFS_RETURN))));
	float handful = qbi::rint (qbi::cvar_hget (G->cvarh_vr_ad_widowmaker_handful));
	float loads = 0.0f;
	float first = -1.0f;
	float lastClip = 0.0f;
	float steps = 0.0f;
	float i = 0.0f;
	while (frame.turn ())
	{
		t0 = i < 12.0f;
		if (QI (t0))
		{
			F (OFS_RETURN) = qc::VRGetEntWeaponClip (Ent (p), h);
			t1 = QI (F (OFS_RETURN) < G->vr_adwm_tube);
		}
		if (!(t0 && QF (t1)))
			break;
		qc::VR_Reload_PlayerFrame ();
		qc::VR_Reload_Take (qk::cVR_MainHand);
		int r = qc::VR_Carry_Held (Ent (p), qk::cVR_MainHand).ofs ();
		if (r == G->world.ofs ())
		{
			break;
		}
		if (first < 0.0f)
		{
			first = E (r)->vr_ammo_count;
		}
		glm::vec3 v0 = E (r)->origin + E (p)->offloadportpos;
		bi::setorigin (Ent (r), v0 - qc::VR_Reload_RoundRef (Ent (r)));
		Ent (r).set (&qfields::vr_ammo_fresh, 0.0f);
		float was = qc::VRGetEntWeaponClip (Ent (p), h);
		qc::VR_Reload_HeldFrame (qk::cVR_MainHand, Ent (r));
		if (qc::VRGetEntWeaponClip (Ent (p), h) > was)
		{
			loads = loads + 1.0f;
			steps = qbi::max_ (steps, qc::VRGetEntWeaponClip (Ent (p), h) - was);
		}
		lastClip = qc::VRGetEntWeaponClip (Ent (p), h);
		i = i + 1.0f;
	}
	t0 = first == handful;
	bi::sprintf (qstr::g_shells_a_handful_g, first, handful);
	qc::AD_WidowCheck (qstr::the_pouch_gives_a_handful_for, t0, game::Str (QI (F (OFS_RETURN))));
	t0 = steps == handful;
	bi::sprintf (qstr::most_in_one_insert_g, steps);
	qc::AD_WidowCheck (qstr::a_handful_at_its_port_goes, t0, game::Str (QI (F (OFS_RETURN))));
	t0 = (lastClip == G->vr_adwm_tube) && (loads == qbi::ceil (G->vr_adwm_tube / handful));
	bi::sprintf (qstr::g_of_g_after_g_inserts, lastClip, G->vr_adwm_tube, loads);
	qc::AD_WidowCheck (qstr::its_tube_fills, t0, game::Str (QI (F (OFS_RETURN))));
	G->vr_adwm_tube = qc::VRGetEntWeaponClip (Ent (p), h);
	G->vr_adwm_reserve = E (p)->ammo_shells;
	G->self = Ent (os);
	G->vr_adwm_end = G->time + 2.0f;
	G->vr_adwm_t0 = G->time;
	G->vr_adwm_first = -1.0f;
	G->vr_adwm_phase = 0.0f;
	G->vr_ad_wspin_test = 1.0f;
	game::self ().set (&qfields::think, game::Fn (fnum::AD_WidowFireRun));
	game::self ().set (&qfields::nextthink, G->time + 0.00999999978f);
}

// vr_ad_upgrades_test.qc:455
void AD_PlasmaHitRun ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_PlasmaHitRun);
	int p = E (G->self)->owner.ofs ();
	if (!QI (G->vr_adph_frames))
	{
		{
			const SelfScope selfScope {Ent (p)};
			bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (p)->angles.y);
			glm::vec3 v0 = (E (p)->origin + (G->v_forward * 72.0f)) + glm::vec3 (0.0f, 0.0f, 24.0f);
			F (OFS_RETURN) = qbi::max_ (100.0f, qbi::cvar_hget (G->cvarh_vr_ad_plasmagun_speed));
			qc::ad_launch_plasma (game::self (), v0, glm::vec3 (0.0f, 0.0f, -1.0f), qk::ad_CT_PLAYER, F (OFS_RETURN));
			G->vr_adph_ball = G->ad_newmis;
		}
		bi::bprint (bi::sprintf (qstr::adplasmahit_fired_model_s_nl, E (G->vr_adph_ball)->model.bits ()));
	}
	G->vr_adph_frames = G->vr_adph_frames + 1.0f;
	// (its hit: ad_entity_remove; or removed)
	float gone = (E (G->vr_adph_ball)->modelindex == 0.0f) || E (G->vr_adph_ball)->ad_touchedvoid;
	if ((!gone) && (G->vr_adph_frames < 216.0f))
	{
		// (the next frame)
		game::self ().set (&qfields::nextthink, G->time);
		return;
	}
	bi::sprintf (qstr::the_ball_hit_the_floor_g, G->vr_adph_frames);
	qc::VR_Test_Check (gone, game::Str (QI (F (OFS_RETURN))));
	qc::VR_Test_Verdict ();
	bi::remove (G->self);
}

// vr_ad_upgrades_test.qc:482
void AD_PlasmaHitStart (Ent p, float xDelay)
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_PlasmaHitStart);
	G->vr_adph_frames = 0.0f;
	int t = bi::spawn ().ofs ();
	Ent (t).set (&qfields::classname, qstr::vr_adsa_timer);
	Ent (t).set (&qfields::owner, p);
	Ent (t).set (&qfields::think, game::Fn (fnum::AD_PlasmaHitRun));
	Ent (t).set (&qfields::nextthink, G->time + xDelay);
}

// vr_ad_upgrades_test.qc:492
void AD_UpgradesTest (float request, Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::AD_UpgradesTest);
	float t5 = F (86965); // (read before written on a path: the VM's slot)
	float t2_77533;
	if (request == 104.0f)
	{
		{
			const SelfScope selfScope (p);
			qc::VR_WeaponUtil_EntAddWeapon (p, WID_LIGHTNING);
			qc::VRGiveEntWeapon (p, qk::cVR_MainHand, WID_LIGHTNING, 0.0f, qc::WeaponIdToBaseClipSize (WID_LIGHTNING));
			E (p)->weaponinst.set (&qfields::wi_adup, qk::ad_IT_UPGRADE_LG);
			// (AD_SyncWeaponModels: the upgraded one)
			p.set (&qfields::weaponmodel, qc::WeaponIdToModel (WID_LIGHTNING, 0.0f));
			p.set (&qfields::ammo_cells, 100.0f);
			qc::AD_SyncWeaponModels (p);
		}
		bi::bprint (bi::sprintf (qstr::adplasmahit_the_plasma_gun_in_the, E (p)->weaponmodel.bits ()));
		return;
	}
	if (request == 106.0f)
	{
		{
			const SelfScope selfScope2 (p);
			qc::VR_WeaponUtil_EntAddWeapon (p, WID_LIGHTNING);
			qc::VRGiveEntWeapon (p, qk::cVR_MainHand, WID_LIGHTNING, 0.0f, qc::WeaponIdToBaseClipSize (WID_LIGHTNING));
			E (p)->weaponinst.set (&qfields::wi_adup, qk::ad_IT_UPGRADE_LG);
			// (AD_SyncWeaponModels: the upgraded one)
			p.set (&qfields::weaponmodel, qc::WeaponIdToModel (WID_LIGHTNING, 0.0f));
			p.set (&qfields::ammo_cells, 100.0f);
			qc::AD_SyncWeaponModels (p);
			qc::VR_Scene_HoldGiven (p, qk::cVR_MainHand);
		}
		qc::VR_Test_BeginFlags (qstr::adplasmabolt, qk::VR_TEST_LOUD);
		G->vr_adpb_phase = 0.0f;
		G->vr_adpb_frames = 0.0f;
		G->vr_adpb_waited = 0.0f;
		G->vr_adpb_draws = G->vr_lg_trail_draws;
		G->vr_adpb_shots = G->ad_plasma_shots;
		int t6 = bi::spawn ().ofs ();
		Ent (t6).set (&qfields::classname, qstr::vr_adsa_timer);
		Ent (t6).set (&qfields::owner, p);
		Ent (t6).set (&qfields::think, game::Fn (fnum::AD_PlasmaBoltTestRun));
		Ent (t6).set (&qfields::nextthink, G->time + 0.00100000005f);
		bi::bprint (bi::sprintf (qstr::adplasmabolt_the_plasma_gun_in_the, E (p)->weaponmodel.bits ()));
		return;
	}
	if (request == 105.0f)
	{
		qc::VR_Test_BeginFlags (qstr::adplasmahit, qk::VR_TEST_LOUD);
		// VR_Test_Check(VRGetEntWeapon(p, cVR_MainHand) == WID_LIGHTNING && (p.weaponinst.wi_adup & ad_IT_UPGRADE_LG) &&
		float t3 = E (p)->weapon + (E (p)->weapon2 * 0.0f);
		t2_77533 = t3 == WID_LIGHTNING;
		if (QI (t2_77533))
		{
			t3 = (float)((int)E (E (p)->weaponinst)->wi_adup & (int)qk::ad_IT_UPGRADE_LG);
		}
		t2_77533 = t2_77533 && t3;
		if (QI (t2_77533))
		{
			t3 = QCPP_SEQ (E (p)->weaponmodel, qstr::progs_v_plasma_mdl_vr);
		}
		t2_77533 = t2_77533 && t3;
		// VRGetEntWeapon(p, cVR_MainHand), p.weaponmodel));
		bi::sprintf (qstr::the_plasma_gun_still_in_the, E (p)->weapon + (E (p)->weapon2 * 0.0f), E (p)->weaponmodel.bits ());
		qc::VR_Test_Check (t2_77533, game::Str (QI (F (OFS_RETURN))));
		qc::AD_PlasmaHitStart (p, 0.0f);
		return;
	}
	if (request == 103.0f)
	{
		qc::VR_Test_BeginFlags (qstr::adplasmahit, qk::VR_TEST_LOUD);
		bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (p)->angles.y);
		int os4 = G->self.ofs ();
		G->self = Ent (bi::spawn ().ofs ());
		bi::setorigin (G->self,
		               ((E (p)->origin + (G->v_forward * 48.0f)) - (G->v_right * 32.0f)) + glm::vec3 (0.0f, 0.0f, 16.0f));
		glm::vec3 at4 = E (G->self)->origin;
		qc::toolgun_upgrade_lg (game::self ());
		G->self = Ent (os4);
		int w4 = G->world.ofs ();
		int e4 = bi::nextent (G->world).ofs ();
		while (frame.turn () && e4)
		{
			t2_77533 = e4 != p.ofs ();
			if (QI (t2_77533))
			{
				t5 = E (e4)->weaponinst != G->world;
			}
			t2_77533 = t2_77533 && t5;
			if (QI (t2_77533))
			{
				t5 = E (E (e4)->weaponinst)->wi_adup;
			}
			t2_77533 = t2_77533 && t5;
			if (QI (t2_77533))
			{
				t5 = qbi::vlen (E (e4)->origin - at4) < 64.0f;
			}
			if (t2_77533 && t5)
			{
				w4 = e4;
			}
			e4 = bi::nextent (Ent (e4)).ofs ();
		}
		t2_77533 = w4 != G->world.ofs ();
		if (QI (t2_77533))
		{
			t5 = QCPP_SEQ (E (w4)->model, qstr::progs_v_plasma_mdl_vr);
		}
		t2_77533 = t2_77533 && t5;
		bi::sprintf (qstr::the_toolgun_s_plasma_gun_laid, w4 != G->world.ofs () ? E (w4)->model.id () : qstr::none.id ());
		qc::VR_Test_Check (t2_77533, game::Str (QI (F (OFS_RETURN))));
		qc::AD_PlasmaHitStart (p, 0.0500000007f);
		return;
	}
	if (request == 148.0f)
	{
		bi::makevectors (E (p)->angles);
		int os3 = G->self.ofs ();
		G->self = Ent (bi::spawn ().ofs ());
		bi::setorigin (G->self, (E (p)->origin + (G->v_forward * 64.0f)) + glm::vec3 (0.0f, 0.0f, 16.0f));
		glm::vec3 at = E (G->self)->origin;
		qc::toolgun_upgrade_ssg (game::self ());
		G->self = Ent (os3);
		// (the weapon laid there: the newest with an upgraded record near it)
		int w = G->world.ofs ();
		int e = bi::nextent (G->world).ofs ();
		while (frame.turn () && e)
		{
			t2_77533 = e != p.ofs ();
			if (QI (t2_77533))
			{
				t5 = E (e)->weaponinst != G->world;
			}
			t2_77533 = t2_77533 && t5;
			if (QI (t2_77533))
			{
				t5 = E (E (e)->weaponinst)->wi_adup;
			}
			t2_77533 = t2_77533 && t5;
			if (QI (t2_77533))
			{
				t5 = qbi::vlen (E (e)->origin - at) < 64.0f;
			}
			if (t2_77533 && t5)
			{
				w = e;
			}
			e = bi::nextent (Ent (e)).ofs ();
		}
		float tube = qbi::rint (qbi::cvar_hget (G->cvarh_vr_ad_widowmaker_tube));
		float got = -1.0f;
		if (w != G->world.ofs ())
		{
			got = E (E (w)->weaponinst)->wi_clip;
		}
		t2_77533 = w != G->world.ofs ();
		if (QI (t2_77533))
		{
			F (OFS_RETURN) = qc::AD_Widowmaker (game::self (), E (w)->weaponinst);
		}
		float ok = (t2_77533 && F (OFS_RETURN)) && (got == tube);
		bi::sprintf (qstr::g_of_g, got, tube);
		qc::AD_WidowCheck (qstr::the_toolgun_s_widowmaker_comes_loaded, ok, game::Str (QI (F (OFS_RETURN))));
		return;
	}
	if (request == 149.0f)
	{
		{
			const SelfScope selfScope3 (p);
			qc::VR_WeaponUtil_EntAddWeapon (p, WID_SUPER_SHOTGUN);
			qc::VRGiveEntWeapon (p, qk::cVR_OffHand, WID_SUPER_SHOTGUN, 0.0f, 0.0f);
			E (p)->weaponinst2.set (&qfields::wi_adup, qk::ad_IT_UPGRADE_SSG);
			p.set (&qfields::weaponmodel2, qc::WeaponIdToModel (WID_SUPER_SHOTGUN, 0.0f));
			// VRGiveEntWeapon(p, cVR_MainHand, WID_FIST, 0, 0);
			qc::VRGiveEntWeapon (p, qk::cVR_MainHand, 0.0f, 0.0f, 0.0f);
			p.set (&qfields::ammo_shells, 100.0f);
			qc::AD_SyncWeaponModels (p);
			// (held, the mock's grip unpressed: else let go its first frame, grip mode 0)
			qc::VR_Scene_HoldGiven (p, qk::cVR_OffHand);
		}
		int t2 = bi::spawn ().ofs ();
		Ent (t2).set (&qfields::classname, qstr::vr_adsa_timer);
		Ent (t2).set (&qfields::owner, p);
		Ent (t2).set (&qfields::think, game::Fn (fnum::AD_WidowTubeTestRun));
		Ent (t2).set (&qfields::nextthink, G->time + 0.5f);
		bi::bprint (qstr::adwidow_the_widowmaker_in_the_off);
		return;
	}
	if (request == 141.0f)
	{
		{
			const SelfScope selfScope4 (p);
			qc::VR_WeaponUtil_EntAddWeapon (p, WID_LIGHTNING);
			qc::VRGiveEntWeapon (p, qk::cVR_OffHand, WID_LIGHTNING, 0.0f, qc::WeaponIdToBaseClipSize (WID_LIGHTNING));
			E (p)->weaponinst2.set (&qfields::wi_adup, qk::ad_IT_UPGRADE_LG);
			// (AD_SyncWeaponModels: the upgraded one)
			p.set (&qfields::weaponmodel2, qc::WeaponIdToModel (WID_LIGHTNING, 0.0f));
			// VRGiveEntWeapon(p, cVR_MainHand, WID_FIST, 0, 0);
			qc::VRGiveEntWeapon (p, qk::cVR_MainHand, 0.0f, 0.0f, 0.0f);
			p.set (&qfields::ammo_cells, 100.0f);
			qc::AD_SyncWeaponModels (p);
			// (held, the mock's grip unpressed: else let go its first frame, grip mode 0)
			qc::VR_Scene_HoldGiven (p, qk::cVR_OffHand);
		}
		int t = bi::spawn ().ofs ();
		Ent (t).set (&qfields::classname, qstr::vr_adsa_timer);
		Ent (t).set (&qfields::owner, p);
		Ent (t).set (&qfields::think, game::Fn (fnum::AD_PlasmaCellTestRun));
		Ent (t).set (&qfields::nextthink, G->time + 0.5f);
		bi::bprint (qstr::adplasma_the_plasma_gun_in_the);
		return;
	}
	if (request != 140.0f)
	{
		return;
	}
	bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (p)->angles.y);
	glm::vec3 flat = G->v_forward;
	glm::vec3 side = G->v_right;
	G->vr_adsa_z1 = qc::AD_TestSpawn (qstr::monster_zombie,
	                                  game::Fn (fnum::ad_monster_zombie),
	                                  (E (p)->origin + (flat * 96.0f)) - (side * 48.0f));
	G->vr_adsa_z2 = qc::AD_TestSpawn (qstr::monster_zombie,
	                                  game::Fn (fnum::ad_monster_zombie),
	                                  (E (p)->origin + (flat * 96.0f)) + (side * 48.0f));
	G->vr_adsa_z3 = qc::AD_TestSpawn (qstr::monster_zombie, game::Fn (fnum::ad_monster_zombie), E (p)->origin + (flat * 160.0f));
	G->vr_adsa_k = qc::AD_TestSpawn (qstr::monster_knight, game::Fn (fnum::ad_monster_knight), E (p)->origin + (flat * 224.0f));
	int t_77530 = bi::spawn ().ofs ();
	Ent (t_77530).set (&qfields::classname, qstr::vr_adsa_timer);
	Ent (t_77530).set (&qfields::owner, p);
	Ent (t_77530).set (&qfields::think, game::Fn (fnum::AD_ShadowAxeTestRun));
	Ent (t_77530).set (&qfields::nextthink, G->time + 2.0f);
	bi::bprint (qstr::adshadowaxe_three_ad_zombies_and_an);
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).

#endif // QVR_TESTS
