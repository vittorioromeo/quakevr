// vr_mg3_weapons_test.cpp -- the game code of QuakeC's vr_mg3_weapons_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/vr_mg3.h"
#include "decls/combat.h"
#include "decls/orig_mon_soldier.h"
#include "decls/vr.h"
#include "decls/weapons.h"
#include "gview/vr_mg3_weapons_test.h"
#include "game_fields.h"
#include "game_ent.h"
#include "vr/vr_weapon_ids.h"

#ifdef QVR_TESTS

namespace
{
namespace fld
{
constexpr int classname = 28;
constexpr int flags = 76;
} // namespace fld
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int MG3_WT_Spawn = 4796;
constexpr int MG3_WT_Strike = 4797;
constexpr int MG3_WT_Report = 4798;
constexpr int MG3_WT_GiveMain = 4799;
constexpr int MG3_WT_BurstStep = 4800;
constexpr int MG3_WT_Pickup = 4801;
constexpr int MG3_WT_Map2 = 4802;
constexpr int MG3_WT_Holster = 4803;
constexpr int MG3_WT_HitButton = 4804;
constexpr int MG3_WT_AxeButtons = 4805;
constexpr int MG3_WT_NearestAxeButton = 4806;
constexpr int MG3_WT_FaceAxeButton = 4807;
constexpr int MG3_WT_AxeButtonState = 4808;
constexpr int MG3_WT_Laser = 4809;
constexpr int MG3_WT_LaserStep = 4810;
constexpr int MG3_WT_LaserPickup = 4811;
constexpr int MG3_WT_BloodyReport = 4812;
constexpr int MG3_WT_NextBloody = 4813;
constexpr int MG3_WT_BloodyTake = 4814;
constexpr int MG3_WT_TestBolts = 4815;
constexpr int MG3_WT_TestBolt = 4816;
constexpr int MG3_WT_LaserBlood = 4817;
constexpr int MG3_WT_LaserBloodStep = 4818;
constexpr int MG3_WeaponsTestFrame = 4819;
constexpr int SUB_Null = 879;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm a_blow_after_the_window_a {61859}; // "a blow after the window: a first blow again"
constexpr game::StrImm a_blow_on_another_monster_its {61860}; // "a blow on another monster: its damage, the chain ended"
constexpr game::StrImm a_bolt_g_a_lit_one {61897}; // "a bolt %g, a lit one %g"
constexpr game::StrImm a_bolt_on_a_soldier_bleeds {61918}; // "a bolt on a soldier bleeds it (%g blood, health 1000 -> %g)"
constexpr game::StrImm a_first_blow_its_damage_the {61848}; // "a first blow: its damage, the ogre marked"
constexpr game::StrImm a_killing_blow_does_twice_it {61868}; // "a killing blow does twice (it gibs)"
constexpr game::StrImm a_second_blow_on_it_within {61852}; // "a second blow on it within the window fires the burst"
constexpr game::StrImm a_weapon_laser_gun_in_s {61902}; // "a weapon_laser_gun in %s"
constexpr game::StrImm a_weapon_superaxe_spawned {61870}; // "a weapon_superaxe spawned"
constexpr game::StrImm a_zombie_takes_three_times_the {61866}; // "a zombie takes three times the blow"
constexpr game::StrImm axe_buttons {61892}; // "axe buttons"
constexpr game::StrImm axe_secret {61878}; // "axe_secret"
constexpr game::StrImm bloody {61913}; // "bloody"
constexpr game::StrImm bloody_shotguns_taken_g {61911}; // "bloody shotguns taken: %g"
constexpr game::StrImm bolts_bounce_off_the_floor_keeping {61900}; // "bolts bounce off the floor, keeping 0.9 of their damage"
constexpr game::StrImm bolts_on_the_floor_and_walls {61916}; // "bolts on the floor and walls bleed nothing (%g blood)"
constexpr game::StrImm bolts_stop_the_one_in_seven {61901}; // "bolts stop (the one in seven, the third touch, or what th..."
constexpr game::StrImm dropped_2047_units_mg3_s_silent {61882}; // "dropped 2047 units (MG3's silent teleport)"
constexpr game::StrImm every_one_opens_to_a_blow {61891}; // "every one opens to a blow"
constexpr game::StrImm func_axe_button {53772}; // "func_axe_button"
constexpr game::StrImm hiplaser {55221}; // "hiplaser"
constexpr game::StrImm its_secret_counted_trigger_secret_axe {61883}; // "its secret counted (trigger_secret axe_secret)"
constexpr game::StrImm its_target_fired_by_the_taker {61876}; // "its target fired by the taker"
constexpr game::StrImm laser {55220}; // "laser"
constexpr game::StrImm laser_pickup {61906}; // "laser pickup"
constexpr game::StrImm laserblood {61919}; // "laserblood"
constexpr game::StrImm map2 {55737}; // "map2"
constexpr game::StrImm map2_s_weapon_mjolnir_is_a {61879}; // "map2's weapon_mjolnir is a Super Axe: spawnflag 128, heig..."
constexpr game::StrImm mg3wtest {61844}; // "mg3wtest"
constexpr game::StrImm mg3wtest_a_super_axe_in_the {61884}; // "mg3wtest: a Super Axe in the main hand and holster 0, 40 ..."
constexpr game::StrImm mg3wtest_bloody_bits_g_parm56_g {61907}; // "mg3wtest: bloody bits %g (parm56 %g) serverflags %g; shot..."
constexpr game::StrImm mg3wtest_bolts_at_the_floor_ahead {61898}; // "mg3wtest: bolts at the floor ahead (yaw %g)\n"
constexpr game::StrImm mg3wtest_button_at_s_target_s {61889}; // "mg3wtest: button at %s (target %s) stayed shut to blow ki..."
constexpr game::StrImm mg3wtest_chain_mark_s_until_g {61843}; // "mg3wtest: chain mark %s until %g (now %g) hand %g bursts ..."
constexpr game::StrImm mg3wtest_facing_axe_button_at_s {61894}; // "mg3wtest: facing axe button at %s (target %s) at %v from ..."
constexpr game::StrImm mg3wtest_first_blow_g_damage_burst {61847}; // "mg3wtest: first blow: %g damage, burst %g, mark %s, model..."
constexpr game::StrImm mg3wtest_g_of_g_opened_by {61890}; // "mg3wtest: %g of %g opened by blows (fist, Super Axe, thro..."
constexpr game::StrImm mg3wtest_hand_g_model_s_cells {61904}; // "mg3wtest: hand %g model %s cells %g\n"
constexpr game::StrImm mg3wtest_hands_g_g_models_s {61841}; // "mg3wtest: hands %g/%g models %s / %s cells %g has %g\n"
constexpr game::StrImm mg3wtest_holsters_g_g_g_g {61842}; // "mg3wtest: holsters %g %g %g %g %g %g (model0 %s)\n"
constexpr game::StrImm mg3wtest_killing_blow_from_g_g {61867}; // "mg3wtest: killing blow from %g: %g (health %g)\n"
constexpr game::StrImm mg3wtest_laser_bolt_g_lit_g {61896}; // "mg3wtest: laser bolt %g, lit %g (campaign %g, Weapon Dama..."
constexpr game::StrImm mg3wtest_laser_pickup_s_hipnotic_g {61903}; // "mg3wtest: laser pickup %s (Hipnotic %g), its model %s; v_..."
constexpr game::StrImm mg3wtest_map2_pickup_hand_g_dz {61880}; // "mg3wtest: map2 pickup: hand %g, dz %g, secrets %g -> %g\n"
constexpr game::StrImm mg3wtest_nearest_axe_button_at_s {61895}; // "mg3wtest: nearest axe button at %s state %g (1 shut) heal..."
constexpr game::StrImm mg3wtest_no_closed_axe_button_nl {61893}; // "mg3wtest: no closed axe button\n"
constexpr game::StrImm mg3wtest_of_12_bolts_g_bounces {61899}; // "mg3wtest: of 12 bolts: %g bounces (each keeping %g of the..."
constexpr game::StrImm mg3wtest_pickup_hand_g_item_solid {61872}; // "mg3wtest: pickup: hand %g, item solid %g, dz %g, activato..."
constexpr game::StrImm mg3wtest_prop {61885}; // "mg3wtest_prop"
constexpr game::StrImm mg3wtest_report_map_s_campaign_g {61840}; // "mg3wtest: report map %s campaign %g superaxe data %g mode..."
constexpr game::StrImm mg3wtest_s_g_axe_buttons_g {61886}; // "mg3wtest: %s: %g axe buttons, %g shut after a shot and a ..."
constexpr game::StrImm mg3wtest_second_blow_burst_g_cells {61851}; // "mg3wtest: second blow: burst %g, cells %g -> %g, damage a..."
constexpr game::StrImm mg3wtest_target {61871}; // "mg3wtest_target"
constexpr game::StrImm mg3wtest_the_dawn_of_the_machine {61920}; // "mg3wtest: the Dawn of the Machine data is not there (no S..."
constexpr game::StrImm mg3wtest_the_lightning_the_ogre_g {61856}; // "mg3wtest: the lightning: the ogre %g -> %g\n"
constexpr game::StrImm mg3wtest_took_s_hand_g_bits {61908}; // "mg3wtest: took %s: hand %g, bits %g -> %g, shells %g -> %..."
constexpr game::StrImm mg3wtest_two_bloody_shotguns_spawned {61921}; // "mg3wtest: two bloody shotguns spawned ahead\n"
constexpr game::StrImm mg3wtest_zombie_blow_g_nl {61865}; // "mg3wtest: zombie blow %g\n"
constexpr game::StrImm monster_army {53651}; // "monster_army"
constexpr game::StrImm monster_ogre {53624}; // "monster_ogre"
constexpr game::StrImm monster_zombie {53635}; // "monster_zombie"
constexpr game::StrImm n0 {53525}; // "0"
constexpr game::StrImm n1 {54853}; // "1"
constexpr game::StrImm n30_shells_to_the_cap {61910}; // "30 shells (to the cap)"
constexpr game::StrImm no_weapon_mjolnir_left_remapped {61877}; // "no weapon_mjolnir left (remapped)"
constexpr game::StrImm owned_mg3_progs_v_hammer_glow {53465}; // "owned/mg3/progs/v_hammer_glow.mdl"
constexpr game::StrImm owned_mg3_progs_v_hammer_mdl {53464}; // "owned/mg3/progs/v_hammer.mdl"
constexpr game::StrImm pickup {53914}; // "pickup"
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm progs_lasrspik_mdl {56963}; // "progs/lasrspik.mdl"
constexpr game::StrImm progs_v_laserg_mdl {54123}; // "progs/v_laserg.mdl"
constexpr game::StrImm s_taken_its_bit_set {61909}; // "%s taken: its bit set"
constexpr game::StrImm shots_and_blasts_open_none {61888}; // "shots and blasts open none"
constexpr game::StrImm spawnflag_128_dropped_by_its_height {61875}; // "spawnflag 128: dropped by its height (16, less MG3's 1)"
constexpr game::StrImm superaxe {61869}; // "superaxe"
constexpr game::StrImm taken_into_the_main_hand {61873}; // "taken into the main hand"
constexpr game::StrImm taken_the_laser_cannon_in_the {61905}; // "taken: the laser cannon in the main hand"
constexpr game::StrImm the_bloody_shotgun_refires_in_0 {61912}; // "the bloody shotgun refires in 0.28 s"
constexpr game::StrImm the_burst_s_blow_does_no {61854}; // "the burst's blow does no damage itself (MG3: the lightnin..."
constexpr game::StrImm the_burst_spends_15_cells {61853}; // "the burst spends 15 cells"
constexpr game::StrImm the_chain_ends_the_glow_out {61855}; // "the chain ends, the glow out"
constexpr game::StrImm the_floor_s_bolts_done_stopped {61915}; // "the floor's bolts done (stopped or gone)"
constexpr game::StrImm the_head_glows_the_burst_ready {61849}; // "the head glows (the burst ready, 50 cells)"
constexpr game::StrImm the_lightning_struck_the_ogre {61857}; // "the lightning struck the ogre"
constexpr game::StrImm the_map_has_axe_buttons {61887}; // "the map has axe buttons"
constexpr game::StrImm the_pickup_gone {61874}; // "the pickup gone"
constexpr game::StrImm the_soldier_s_bolt_done {61917}; // "the soldier's bolt done"
constexpr game::StrImm the_super_axe_in_the_main {61845}; // "the Super Axe in the main hand, its model MG3's"
constexpr game::StrImm the_window_closed_the_glow_out {61858}; // "the window closed: the glow out, no chain"
constexpr game::StrImm the_window_g_s {61850}; // "the window %g s"
constexpr game::StrImm the_world_has_no_health_g {61914}; // "the world has no health (%g; the map's worldspawn key ign..."
constexpr game::StrImm then_the_first_again_a_first {61861}; // "then the first again: a first blow"
constexpr game::StrImm thrown_weapon {53762}; // "thrown_weapon"
constexpr game::StrImm two_ogres_and_a_zombie_ahead {61846}; // "two ogres and a zombie ahead"
constexpr game::StrImm under_15_cells_no_burst {61864}; // "under 15 cells: no burst"
constexpr game::StrImm under_15_cells_no_glow {61863}; // "under 15 cells: no glow"
constexpr game::StrImm under_water_the_second_blow_s {61862}; // "under water: the second blow's damage, no burst"
constexpr game::StrImm vr_mg3_wtest {52678}; // "vr_mg3_wtest"
constexpr game::StrImm vr_weapon_grip_mode {53387}; // "vr_weapon_grip_mode"
constexpr game::StrImm weapon_laser_gun {54122}; // "weapon_laser_gun"
constexpr game::StrImm weapon_mjolnir {54089}; // "weapon_mjolnir"
constexpr game::StrImm weapon_shotgun {54093}; // "weapon_shotgun"
constexpr game::StrImm weapon_superaxe {54136}; // "weapon_superaxe"
constexpr game::StrImm weapon_supershotgun {54096}; // "weapon_supershotgun"
} // namespace qstr
using game::Ent;
using game::FnFrame;
using game::SelfScope;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// vr_mg3_weapons_test.qc:31
Ent MG3_WT_Spawn (Ent p, float xChoice, float xDist, float xSide)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_WT_Spawn);
	bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (p)->v_angle.y);
	glm::vec3 v0 = E (p)->origin + (G->v_forward * xDist);
	return qc::VR_Test_Spawn (p, xChoice, v0 + (G->v_right * xSide), -1.0f);
}

// vr_mg3_weapons_test.qc:38
float MG3_WT_Strike (Ent p, Ent v)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_WT_Strike);
	const SelfScope selfScope (p);
	float before = E (v)->health;
	bi::makevectors (E (p)->v_angle);
	float burst = qc::MG3_SuperAxe_Strike (qk::cVR_MainHand, v, (E (v)->absmin + E (v)->absmax) * 0.5f, 40.0f);
	G->mg3wt_lastdmg = before - E (v)->health;
	return burst;
}

// vr_mg3_weapons_test.qc:50
void MG3_WT_Report ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_WT_Report);
	int p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	// VR_Pack_WeaponAvailable(WID_SUPERAXE), WeaponIdToModel(WID_SUPERAXE, 0)));
	float t0 = qbi::cvar_hget (G->cvarh_vr_campaign);
	float t1 = qc::VR_Pack_WeaponAvailable (18.0f);
	int t90 = qc::WeaponIdToModel (18.0f, 0.0f).id ();
	bi::dprint (bi::sprintf (qstr::mg3wtest_report_map_s_campaign_g, G->mapname, t0, t1, QF (t90)));
	if (!p)
	{
		return;
	}
	// p.ammo_cells, VR_WeaponUtil_EntHasWeapon(p, WID_SUPERAXE)));
	float t91 = qc::VR_WeaponUtil_EntHasWeapon (Ent (p), 18.0f);
	bi::dprint (bi::sprintf (qstr::mg3wtest_hands_g_g_models_s,
	                         E (p)->weapon,
	                         E (p)->weapon2,
	                         E (p)->weaponmodel.bits (),
	                         E (p)->weaponmodel2.bits (),
	                         E (p)->ammo_cells,
	                         t91));
	bi::dprint (bi::sprintf (qstr::mg3wtest_holsters_g_g_g_g,
	                         E (p)->holsterweapon0,
	                         E (p)->holsterweapon1,
	                         E (p)->holsterweapon2,
	                         E (p)->holsterweapon3,
	                         E (p)->holsterweapon4,
	                         E (p)->holsterweapon5,
	                         E (p)->holsterweaponmodel0.bits ()));
	bi::dprint (bi::sprintf (qstr::mg3wtest_chain_mark_s_until_g,
	                         E (E (p)->vr_superaxe_mark)->classname.bits (),
	                         E (p)->vr_superaxe_until,
	                         G->time,
	                         E (p)->vr_superaxe_hand,
	                         G->vr_superaxe_bursts));
}

// vr_mg3_weapons_test.qc:64
void MG3_WT_GiveMain (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_WT_GiveMain);
	const SelfScope selfScope (p);
	// VR_WeaponUtil_EntAddWeapon(p, WID_SUPERAXE);
	qc::VR_WeaponUtil_EntAddWeapon (p, 18.0f);
	// VRGiveEntWeapon(p, cVR_MainHand, WID_SUPERAXE, 0, 0);
	qc::VRGiveEntWeapon (p, qk::cVR_MainHand, 18.0f, 0.0f, 0.0f);
	qc::W_SetCurrentAmmoFor (game::self (), qk::cVR_MainHand);
}

// vr_mg3_weapons_test.qc:75
void MG3_WT_BurstStep ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_WT_BurstStep);
	int p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	float window = qbi::cvar_hget (G->cvarh_vr_superaxe_burst_window);
	if (G->mg3wt_step == 1.0f)
	{
		qc::VR_Test_Begin (qstr::mg3wtest);
		QSETF (p, fld::flags, 352478, (float)((int)E (p)->flags | (int)qk::FL_GODMODE));
		G->mg3wt_gripmode = bi::hostpref (G->cvarh_vr_weapon_grip_mode);
		bi::cvar_set (qstr::vr_weapon_grip_mode, qstr::n1);
		qc::MG3_WT_GiveMain (Ent (p));
		Ent (p).set (&qfields::ammo_cells, 50.0f);
		// two ogres (200 health) and a zombie
		G->mg3wt_a = qc::MG3_WT_Spawn (Ent (p), 1.0f, 120.0f, -40.0f);
		G->mg3wt_b = qc::MG3_WT_Spawn (Ent (p), 1.0f, 120.0f, 40.0f);
		G->mg3wt_z = qc::MG3_WT_Spawn (Ent (p), 2.0f, 90.0f, 0.0f);
		// VR_Test_Check(p.weapon == WID_SUPERAXE && p.weaponmodel == "owned/mg3/progs/v_hammer.mdl", "the Super Axe in the main hand, its model MG3's");
		qc::VR_Test_Check (float ((E (p)->weapon == 18.0f) &&
		                          QCPP_SEQ (E (p)->weaponmodel, qstr::owned_mg3_progs_v_hammer_mdl)),
		                   qstr::the_super_axe_in_the_main);
		qc::VR_Test_Check (float (QCPP_SEQ (E (G->mg3wt_a)->classname, qstr::monster_ogre) &&
		                          QCPP_SEQ (E (G->mg3wt_z)->classname, qstr::monster_zombie)),
		                   qstr::two_ogres_and_a_zombie_ahead);
		G->mg3wt_step = 2.0f;
		G->mg3wt_next = G->time + 0.5f;
		return;
	}
	if (G->mg3wt_step == 2.0f)
	{
		float burst = qc::MG3_WT_Strike (Ent (p), G->mg3wt_a);
		bi::dprint (bi::sprintf (qstr::mg3wtest_first_blow_g_damage_burst,
		                         G->mg3wt_lastdmg,
		                         burst,
		                         E (E (p)->vr_superaxe_mark)->classname.bits (),
		                         E (p)->weaponmodel.bits ()));
		qc::VR_Test_Check (float ((!burst) && (G->mg3wt_lastdmg >= 40.0f) && (E (p)->vr_superaxe_mark == G->mg3wt_a)),
		                   qstr::a_first_blow_its_damage_the);
		qc::VR_Test_Check (float (QCPP_SEQ (E (p)->weaponmodel, qstr::owned_mg3_progs_v_hammer_glow)),
		                   qstr::the_head_glows_the_burst_ready);
		float t0 = qbi::fabs (E (p)->vr_superaxe_until - (G->time + window)) < 0.00999999978f;
		bi::sprintf (qstr::the_window_g_s, window);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		G->mg3wt_h = E (G->mg3wt_a)->health;
		G->mg3wt_step = 3.0f;
		G->mg3wt_next = G->time + qbi::min_ (0.800000012f, window * 0.5f);
		return;
	}
	if (G->mg3wt_step == 3.0f)
	{
		float cells = E (p)->ammo_cells;
		float bursts = G->vr_superaxe_bursts;
		float burst3 = qc::MG3_WT_Strike (Ent (p), G->mg3wt_a);
		bi::dprint (
		    bi::sprintf (qstr::mg3wtest_second_blow_burst_g_cells, burst3, cells, E (p)->ammo_cells, G->mg3wt_lastdmg));
		qc::VR_Test_Check (float (burst3 && (G->vr_superaxe_bursts == (bursts + 1.0f))), qstr::a_second_blow_on_it_within);
		qc::VR_Test_Check (float (E (p)->ammo_cells == (cells - 15.0f)), qstr::the_burst_spends_15_cells);
		qc::VR_Test_Check (float (G->mg3wt_lastdmg == 0.0f), qstr::the_burst_s_blow_does_no);
		qc::VR_Test_Check (float (QCPP_SEQ (E (p)->weaponmodel, qstr::owned_mg3_progs_v_hammer_mdl) &&
		                          !E (p)->vr_superaxe_until),
		                   qstr::the_chain_ends_the_glow_out);
		G->mg3wt_step = 4.0f;
		G->mg3wt_next = G->time + 0.600000024f;
		return;
	}
	if (G->mg3wt_step == 4.0f)
	{
		bi::dprint (bi::sprintf (qstr::mg3wtest_the_lightning_the_ogre_g, G->mg3wt_h, E (G->mg3wt_a)->health));
		qc::VR_Test_Check (float (E (G->mg3wt_a)->health < G->mg3wt_h), qstr::the_lightning_struck_the_ogre);
		G->mg3wt_a.set (&qfields::health, 200.0f);
		qc::MG3_WT_Strike (Ent (p), G->mg3wt_a);
		G->mg3wt_step = 5.0f;
		G->mg3wt_next = (G->time + window) + 0.200000003f;
		return;
	}
	if (G->mg3wt_step == 5.0f)
	{
		qc::VR_Test_Check (float (QCPP_SEQ (E (p)->weaponmodel, qstr::owned_mg3_progs_v_hammer_mdl) &&
		                          !E (p)->vr_superaxe_until),
		                   qstr::the_window_closed_the_glow_out);
		float late = qc::MG3_WT_Strike (Ent (p), G->mg3wt_a);
		qc::VR_Test_Check (float ((!late) && (G->mg3wt_lastdmg >= 40.0f) && (E (p)->vr_superaxe_mark == G->mg3wt_a)),
		                   qstr::a_blow_after_the_window_a);
		float other1 = qc::MG3_WT_Strike (Ent (p), G->mg3wt_b);
		qc::VR_Test_Check (float ((!other1) && (G->mg3wt_lastdmg >= 40.0f) && !E (p)->vr_superaxe_until),
		                   qstr::a_blow_on_another_monster_its);
		float again = qc::MG3_WT_Strike (Ent (p), G->mg3wt_a);
		qc::VR_Test_Check (float (!again && (E (p)->vr_superaxe_mark == G->mg3wt_a)), qstr::then_the_first_again_a_first);
		Ent (p).set (&qfields::waterlevel, 2.0f);
		float wet = qc::MG3_WT_Strike (Ent (p), G->mg3wt_a);
		Ent (p).set (&qfields::waterlevel, 0.0f);
		qc::VR_Test_Check (float (!wet && (G->mg3wt_lastdmg >= 40.0f)), qstr::under_water_the_second_blow_s);
		Ent (p).set (&qfields::ammo_cells, 10.0f);
		qc::MG3_WT_Strike (Ent (p), G->mg3wt_a);
		qc::VR_Test_Check (float (QCPP_SEQ (E (p)->weaponmodel, qstr::owned_mg3_progs_v_hammer_mdl)),
		                   qstr::under_15_cells_no_glow);
		float poor = qc::MG3_WT_Strike (Ent (p), G->mg3wt_a);
		qc::VR_Test_Check (float (!poor && (E (p)->ammo_cells == 10.0f)), qstr::under_15_cells_no_burst);
		G->mg3wt_z.set (&qfields::health, 1000.0f);
		qc::MG3_WT_Strike (Ent (p), G->mg3wt_z);
		bi::dprint (bi::sprintf (qstr::mg3wtest_zombie_blow_g_nl, G->mg3wt_lastdmg));
		qc::VR_Test_Check (float (G->mg3wt_lastdmg >= 120.0f), qstr::a_zombie_takes_three_times_the);
		G->mg3wt_b.set (&qfields::health, 30.0f);
		float hb = E (G->mg3wt_b)->health;
		qc::MG3_WT_Strike (Ent (p), G->mg3wt_b);
		bi::dprint (bi::sprintf (qstr::mg3wtest_killing_blow_from_g_g, hb, G->mg3wt_lastdmg, E (G->mg3wt_b)->health));
		qc::VR_Test_Check (float ((E (G->mg3wt_b)->health <= -50.0f) || (G->mg3wt_lastdmg >= 80.0f)),
		                   qstr::a_killing_blow_does_twice_it);
		Ent (p).set (&qfields::flags, E (p)->flags - (float)((int)E (p)->flags & (int)qk::FL_GODMODE));
		bi::cvar_set (qstr::vr_weapon_grip_mode, Str (QI (bi::ftos (G->mg3wt_gripmode).bits ())));
		qc::VR_Test_VerdictPart (qstr::superaxe);
		G->mg3wt_step = 0.0f;
		return;
	}
}

// vr_mg3_weapons_test.qc:169
void MG3_WT_Pickup ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_WT_Pickup);
	float t0 = F (77506); // (read before written on a path: the VM's slot)
	int p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	qc::VR_Test_Begin (qstr::mg3wtest);
	int oldself = G->self.ofs ();
	int oldother = G->other.ofs ();
	G->self = Ent (p);
	// VRGiveEntWeapon(p, cVR_MainHand, WID_FIST, 0, 0);
	qc::VRGiveEntWeapon (Ent (p), qk::cVR_MainHand, 0.0f, 0.0f, 0.0f);
	qc::W_SetCurrentAmmoFor (game::self (), qk::cVR_MainHand);
	G->self = Ent (oldself);
	int it = bi::find (G->world, fld::classname, qstr::weapon_superaxe).ofs ();
	while (frame.turn ())
	{
		if (it)
		{
			t0 = E (it)->solid == qk::SOLID_NOT;
		}
		t0 = QF (it) && t0;
		if (!QI (t0))
			break;
		it = bi::find (Ent (it), fld::classname, qstr::weapon_superaxe).ofs ();
	}
	// VR_Test_Check(it != world && it.weapon == WID_SUPERAXE, "a weapon_superaxe spawned");
	qc::VR_Test_Check (float ((it != G->world.ofs ()) && (E (it)->weapon == 18.0f)), qstr::a_weapon_superaxe_spawned);
	if (!it)
	{
		return;
	}
	int t = bi::spawn ().ofs ();
	Ent (t).set (&qfields::targetname, qstr::mg3wtest_target);
	Ent (t).set (&qfields::use, game::Fn (fnum::SUB_Null));
	Ent (t).set (&qfields::classname, qstr::mg3wtest_target);
	Ent (it).set (&qfields::target, qstr::mg3wtest_target);
	Ent (it).set (&qfields::spawnflags, (float)((int)E (it)->spawnflags | (int)128.0f));
	Ent (it).set (&qfields::height, -16.0f);
	float z0 = E (p)->origin.z;
	Ent (p).set (&qfields::touchinghand, qk::cVR_MainHand);
	Ent (it).set (&qfields::handtouch_hand, qk::cVR_MainHand);
	Ent (it).set (&qfields::handtouch_ent, Ent (p));
	G->other = Ent (p);
	G->self = Ent (it);
	float oldCatching = G->forcegrabCatching;
	G->forcegrabCatching = 1.0f;
	G->activator = G->world;
	QCALLD (E (it)->handtouch);
	G->forcegrabCatching = oldCatching;
	G->self = Ent (oldself);
	G->other = Ent (oldother);
	bi::dprint (bi::sprintf (qstr::mg3wtest_pickup_hand_g_item_solid,
	                         E (p)->weapon,
	                         E (it)->solid,
	                         E (p)->origin.z - z0,
	                         E (G->activator)->classname.bits ()));
	// VR_Test_Check(p.weapon == WID_SUPERAXE && VR_WeaponUtil_EntHasWeapon(p, WID_SUPERAXE), "taken into the main hand");
	qc::VR_Test_Check (float ((E (p)->weapon == 18.0f) && qc::VR_WeaponUtil_EntHasWeapon (Ent (p), 18.0f)),
	                   qstr::taken_into_the_main_hand);
	qc::VR_Test_Check (float (E (it)->solid == qk::SOLID_NOT), qstr::the_pickup_gone);
	qc::VR_Test_Check (float (qbi::fabs ((E (p)->origin.z - z0) + 15.0f) < 0.5f), qstr::spawnflag_128_dropped_by_its_height);
	qc::VR_Test_Check (float (G->activator.ofs () == p), qstr::its_target_fired_by_the_taker);
	qc::VR_Test_VerdictPart (qstr::pickup);
}

// vr_mg3_weapons_test.qc:212
void MG3_WT_Map2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_WT_Map2);
	int p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	qc::VR_Test_Begin (qstr::mg3wtest);
	int it = bi::find (G->world, fld::classname, qstr::weapon_superaxe).ofs ();
	bi::find (G->world, fld::classname, qstr::weapon_mjolnir);
	qc::VR_Test_Check (float (I (OFS_RETURN) == G->world.ofs ()), qstr::no_weapon_mjolnir_left_remapped);
	// VR_Test_Check(it != world && it.weapon == WID_SUPERAXE && (it.spawnflags & 128) && it.height == -2048 && it.target == "axe_secret",
	qc::VR_Test_Check (float ((it != G->world.ofs ()) && (E (it)->weapon == 18.0f) &&
	                          (float)((int)E (it)->spawnflags & (int)128.0f) && (E (it)->height == -2048.0f) &&
	                          QCPP_SEQ (E (it)->target, qstr::axe_secret)),
	                   qstr::map2_s_weapon_mjolnir_is_a);
	if (!it)
	{
		return;
	}
	int oldself = G->self.ofs ();
	int oldother = G->other.ofs ();
	G->self = Ent (p);
	// VRGiveEntWeapon(p, cVR_MainHand, WID_FIST, 0, 0);
	qc::VRGiveEntWeapon (Ent (p), qk::cVR_MainHand, 0.0f, 0.0f, 0.0f);
	qc::W_SetCurrentAmmoFor (game::self (), qk::cVR_MainHand);
	G->self = Ent (oldself);
	bi::setorigin (Ent (p), E (it)->origin + glm::vec3 (0.0f, 0.0f, 24.0f));
	float z0 = E (p)->origin.z;
	float secrets = G->found_secrets;
	Ent (p).set (&qfields::touchinghand, qk::cVR_MainHand);
	Ent (it).set (&qfields::handtouch_hand, qk::cVR_MainHand);
	Ent (it).set (&qfields::handtouch_ent, Ent (p));
	G->other = Ent (p);
	G->self = Ent (it);
	float oldCatching = G->forcegrabCatching;
	G->forcegrabCatching = 1.0f;
	G->activator = G->world;
	QCALLD (E (it)->handtouch);
	G->forcegrabCatching = oldCatching;
	G->self = Ent (oldself);
	G->other = Ent (oldother);
	bi::dprint (
	    bi::sprintf (qstr::mg3wtest_map2_pickup_hand_g_dz, E (p)->weapon, E (p)->origin.z - z0, secrets, G->found_secrets));
	// VR_Test_Check(p.weapon == WID_SUPERAXE, "taken into the main hand");
	qc::VR_Test_Check (float (E (p)->weapon == 18.0f), qstr::taken_into_the_main_hand);
	qc::VR_Test_Check (float (qbi::fabs ((E (p)->origin.z - z0) + 2047.0f) < 0.5f), qstr::dropped_2047_units_mg3_s_silent);
	qc::VR_Test_Check (float (G->found_secrets == (secrets + 1.0f)), qstr::its_secret_counted_trigger_secret_axe);
	qc::VR_Test_VerdictPart (qstr::map2);
}

// vr_mg3_weapons_test.qc:249
void MG3_WT_Holster ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_WT_Holster);
	int p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	qc::MG3_WT_GiveMain (Ent (p));
	// p.holsterweapon0 = WID_SUPERAXE;
	Ent (p).set (&qfields::holsterweapon0, 18.0f);
	// p.holsterweaponmodel0 = WeaponIdToModel(WID_SUPERAXE, 0);
	Ent (p).set (&qfields::holsterweaponmodel0, qc::WeaponIdToModel (18.0f, 0.0f));
	Ent (p).set (&qfields::ammo_cells, 40.0f);
	bi::dprint (qstr::mg3wtest_a_super_axe_in_the);
	qc::MG3_WT_Report ();
}

// vr_mg3_weapons_test.qc:263
void MG3_WT_HitButton (Ent p, Ent b, float k)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_WT_HitButton);
	int ternary, ternary_77505;
	const SelfScope selfScope (p);
	int thing = G->world.ofs ();
	if ((k == 2.0f) || (k == 3.0f))
	{
		thing = bi::spawn ().ofs ();
		if (k == 2.0f)
		{
			ternary = qstr::thrown_weapon.id ();
		}
		else
		{
			ternary = qstr::mg3wtest_prop.id ();
		}
		Ent (thing).set (&qfields::classname, game::Str (ternary));
		Ent (thing).set (&qfields::vr_rigid, k == 3.0f);
		Ent (thing).set (&qfields::movetype, qk::MOVETYPE_BOUNCE);
		Ent (thing).set (&qfields::owner, p);
	}
	// if(k == 0 || k == 1) VR_Hit_Begin(QVR_HITKIND_MELEE, cVR_MainHand, '0 0 0', '0 0 0');
	if ((k == 0.0f) || (k == 1.0f))
	{
		qc::VR_Hit_Begin (1.0f, 1.0f, glm::vec3 (0.0f, 0.0f, 0.0f), glm::vec3 (0.0f, 0.0f, 0.0f));
	}
	else
	{
		switch (qcpp_case (k))
		{
			case 4:
				qc::VR_Hit_Begin (qk::QVR_HITKIND_HEADBUTT, -1.0f, glm::vec3 (0.0f, 0.0f, 0.0f), glm::vec3 (0.0f, 0.0f, 0.0f));
				break;
			case 5:
				qc::VR_Hit_Begin (qk::QVR_HITKIND_SHOT,
				                  qk::cVR_MainHand,
				                  glm::vec3 (0.0f, 0.0f, 0.0f),
				                  glm::vec3 (0.0f, 0.0f, 0.0f));
				break;
			case 6:
				qc::VR_Hit_Begin (qk::QVR_HITKIND_SPLASH, -1.0f, glm::vec3 (0.0f, 0.0f, 0.0f), glm::vec3 (0.0f, 0.0f, 0.0f));
				break;
			default:
				qc::VR_Hit_End ();
				break;
		}
	}
	if ((k == 0.0f) || (k == 1.0f))
	{
		qc::T_Damage_VRMelee (b, p, p, 20.0f);
	}
	else
	{
		if (thing != G->world.ofs ())
		{
			ternary_77505 = thing;
		}
		else
		{
			ternary_77505 = p.ofs ();
		}
		qc::T_Damage (b, Ent (ternary_77505), p, 20.0f);
	}
	qc::VR_Hit_End ();
	if (thing)
	{
		bi::remove (Ent (thing));
	}
}

// vr_mg3_weapons_test.qc:289
void MG3_WT_AxeButtons ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_WT_AxeButtons);
	float ternary;
	int p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	qc::VR_Test_Begin (qstr::mg3wtest);
	float n = 0.0f;
	float shut = 0.0f;
	float opened = 0.0f;
	int b = bi::find (G->world, fld::classname, qstr::func_axe_button).ofs ();
	while (frame.turn () && b)
	{
		n = n + 1.0f;
		qc::MG3_WT_HitButton (Ent (p), Ent (b), 5.0f);
		qc::MG3_WT_HitButton (Ent (p), Ent (b), 6.0f);
		if (E (b)->state == qk::STATE_BOTTOM && E (b)->health > 0.0f)
		{
			shut = shut + 1.0f;
		}
		b = bi::find (Ent (b), fld::classname, qstr::func_axe_button).ofs ();
	}
	bi::dprint (bi::sprintf (qstr::mg3wtest_s_g_axe_buttons_g, G->mapname, n, shut));
	qc::VR_Test_Check (float (n > 0.0f), qstr::the_map_has_axe_buttons);
	qc::VR_Test_Check (float (shut == n), qstr::shots_and_blasts_open_none);
	float k = 0.0f;
	b = bi::find (G->world, fld::classname, qstr::func_axe_button).ofs ();
	while (frame.turn () && b)
	{
		qc::MG3_WT_HitButton (Ent (p), Ent (b), k);
		if (E (b)->state != qk::STATE_BOTTOM)
		{
			opened = opened + 1.0f;
		}
		else
		{
			bi::vtos ((E (b)->absmin + E (b)->absmax) * 0.5f);
			bi::dprint (bi::sprintf (qstr::mg3wtest_button_at_s_target_s, F (OFS_RETURN), E (b)->target.bits (), k));
		}
		if (k == 4.0f)
		{
			ternary = 0.0f;
		}
		else
		{
			ternary = k + 1.0f;
		}
		k = ternary;
		b = bi::find (Ent (b), fld::classname, qstr::func_axe_button).ofs ();
	}
	bi::dprint (bi::sprintf (qstr::mg3wtest_g_of_g_opened_by, opened, n));
	qc::VR_Test_Check (float (opened == n), qstr::every_one_opens_to_a_blow);
	qc::VR_Test_VerdictPart (qstr::axe_buttons);
}

// vr_mg3_weapons_test.qc:321
Ent MG3_WT_NearestAxeButton (Ent p, float xClosed)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_WT_NearestAxeButton);
	float t1 = F (86274); // (read before written on a path: the VM's slot)
	int best = G->world.ofs ();
	float bestDist = 999999.0f;
	int b = bi::find (G->world, fld::classname, qstr::func_axe_button).ofs ();
	while (frame.turn () && b)
	{
		glm::vec3 mid = (E (b)->absmin + E (b)->absmax) * 0.5f;
		bool t0 = !xClosed;
		if (!t0)
		{
			t1 = E (b)->state == qk::STATE_BOTTOM;
		}
		t0 = t0 || t1;
		if (t0)
		{
			t1 = qbi::vlen (mid - E (p)->origin) < bestDist;
		}
		if (t0 && t1)
		{
			best = b;
			bestDist = qbi::vlen (mid - E (p)->origin);
		}
		b = bi::find (Ent (b), fld::classname, qstr::func_axe_button).ofs ();
	}
	return Ent (best);
}

// vr_mg3_weapons_test.qc:341
void MG3_WT_FaceAxeButton ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_WT_FaceAxeButton);
	int p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	int b = qc::MG3_WT_NearestAxeButton (Ent (p), 1.0f).ofs ();
	if (!b)
	{
		bi::dprint (qstr::mg3wtest_no_closed_axe_button_nl);
		return;
	}
	glm::vec3 mid = (E (b)->absmin + E (b)->absmax) * 0.5f;
	glm::vec3 out = qbi::normalize (E (b)->movedir) * -1.0f;
	out.z = 0.0f;
	out = qbi::normalize (out);
	glm::vec3 at = (mid + (out * 28.0f)) - glm::vec3 (0.0f, 0.0f, 22.0f);
	bi::setorigin (Ent (p), at);
	Ent (p).set (&qfields::angles, bi::vectoangles (out * -1.0f));
	Ent (p).set (&qfields::v_angle, E (p)->angles);
	Ent (p).set (&qfields::fixangle, 1.0f);
	Ent (p).set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	bi::vtos ((E (b)->absmin + E (b)->absmax) * 0.5f);
	bi::dprint (bi::sprintf (qstr::mg3wtest_facing_axe_button_at_s,
	                         F (OFS_RETURN),
	                         E (b)->target.bits (),
	                         mid,
	                         at,
	                         E (p)->angles.y));
}

// vr_mg3_weapons_test.qc:359
void MG3_WT_AxeButtonState ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_WT_AxeButtonState);
	int p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	int b = qc::MG3_WT_NearestAxeButton (Ent (p), 0.0f).ofs ();
	if (!b)
	{
		return;
	}
	bi::vtos ((E (b)->absmin + E (b)->absmax) * 0.5f);
	bi::dprint (bi::sprintf (qstr::mg3wtest_nearest_axe_button_at_s, F (OFS_RETURN), E (b)->state, E (b)->health));
}

// vr_mg3_weapons_test.qc:371
void MG3_WT_Laser ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_WT_Laser);
	int p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	qc::VR_Test_Begin (qstr::mg3wtest);
	int oldself = G->self.ofs ();
	G->self = Ent (p);
	float plain = qc::VR_LaserBoltDamage (game::self (), 0.0f);
	float lit = qc::VR_LaserBoltDamage (game::self (), 1.0f);
	float want = qc::MG3_Campaign () != 0.0f ? 15.0f : 18.0f;
	float wantLit = qc::MG3_Campaign () != 0.0f ? 20.0f : 25.0f;
	float scale = qbi::cvar_hget (G->cvarh_vr_dmg_laser) / 18.0f;
	F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_campaign);
	bi::dprint (bi::sprintf (qstr::mg3wtest_laser_bolt_g_lit_g, plain, lit, F (OFS_RETURN), scale));
	float t0 = qbi::fabs (plain - (want * scale)) < 0.00999999978f && qbi::fabs (lit - (wantLit * scale)) < 0.00999999978f;
	bi::sprintf (qstr::a_bolt_g_a_lit_one, want * scale, wantLit * scale);
	qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
	bi::makevectors (E (p)->v_angle.y * glm::vec3 (0.0f, 1.0f, 0.0f));
	// (out of your box: a bolt starting in it strikes you)
	glm::vec3 from = (E (p)->origin + (G->v_forward * 28.0f)) + glm::vec3 (0.0f, 0.0f, 16.0f);
	bi::makevectors ((E (p)->v_angle.y * glm::vec3 (0.0f, 1.0f, 0.0f)) + glm::vec3 (40.0f, 0.0f, 0.0f));
	bi::dprint (bi::sprintf (qstr::mg3wtest_bolts_at_the_floor_ahead, E (p)->v_angle.y));
	// (the counts before: weapons.qc HIP_LaserTouch)
	G->mg3wt_bolts_bounced = G->vr_laser_bounces;
	G->mg3wt_bolts_seen = G->vr_laser_stops;
	G->vr_laser_bounce_ratio = 0.0f;
	float i = 0.0f;
	while (frame.turn () && (i < 12.0f))
	{
		glm::vec3 dir = qbi::normalize (G->v_forward + ((G->v_right * (i - 5.5f)) * 0.0500000007f));
		int bolt = qc::HIP_LaunchLaser (game::self (), from, dir, glm::vec3 (0.0f, 0.0f, 0.0f), 0.0f).ofs ();
		Ent (bolt).set (&qfields::mg3wt_bolt, 1.0f);
		i = i + 1.0f;
	}
	G->self = Ent (oldself);
	G->mg3wt_step = 20.0f;
	// (their bounces and stops counted by then)
	G->mg3wt_next = G->time + 1.0f;
}

// vr_mg3_weapons_test.qc:402
void MG3_WT_LaserStep ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_WT_LaserStep);
	float alive = 0.0f;
	int e = bi::find (G->world, fld::classname, qstr::hiplaser).ofs ();
	while (frame.turn () && e)
	{
		if (E (e)->mg3wt_bolt != 0.0f)
		{
			alive = alive + 1.0f;
			bi::remove (Ent (e));
		}
		e = bi::find (Ent (e), fld::classname, qstr::hiplaser).ofs ();
	}
	float bounces = G->vr_laser_bounces - G->mg3wt_bolts_bounced;
	float stops = G->vr_laser_stops - G->mg3wt_bolts_seen;
	bi::dprint (bi::sprintf (qstr::mg3wtest_of_12_bolts_g_bounces, bounces, G->vr_laser_bounce_ratio, stops, alive));
	qc::VR_Test_Check (float ((bounces >= 1.0f) && (G->vr_laser_bounce_ratio == 0.899999976f)),
	                   qstr::bolts_bounce_off_the_floor_keeping);
	qc::VR_Test_Check (float (stops >= 1.0f), qstr::bolts_stop_the_one_in_seven);
	qc::VR_Test_VerdictPart (qstr::laser);
	G->mg3wt_step = 0.0f;
}

// vr_mg3_weapons_test.qc:425
void MG3_WT_LaserPickup ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_WT_LaserPickup);
	float t1 = F (77507); // (read before written on a path: the VM's slot)
	int t0;
	int p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	qc::VR_Test_Begin (qstr::mg3wtest);
	int best = G->world.ofs ();
	float bestDist = 999999.0f;
	int e = bi::find (G->world, fld::classname, qstr::weapon_laser_gun).ofs ();
	while (frame.turn () && e)
	{
		t0 = QI (QCPP_SNE (E (e)->model, G->string_null));
		if (t0)
		{
			t1 = qbi::vlen (E (e)->origin - E (p)->origin) < bestDist;
		}
		if (QF (t0) && t1)
		{
			best = e;
			bestDist = qbi::vlen (E (e)->origin - E (p)->origin);
		}
		e = bi::find (Ent (e), fld::classname, qstr::weapon_laser_gun).ofs ();
	}
	t0 = QI (best != G->world.ofs ());
	bi::sprintf (qstr::a_weapon_laser_gun_in_s, G->mapname);
	qc::VR_Test_Check (QF (t0), Str (QI (F (OFS_RETURN))));
	if (!best)
	{
		return;
	}
	t0 = QI (bi::vtos (E (best)->origin).bits ());
	t1 = qc::VR_Pack_Hipnotic ();
	float t2 = bi::fileexists (qstr::progs_v_laserg_mdl);
	bi::fileexists (qstr::progs_lasrspik_mdl);
	bi::dprint (bi::sprintf (qstr::mg3wtest_laser_pickup_s_hipnotic_g, t0, t1, E (best)->model.bits (), t2, F (OFS_RETURN)));
	int oldself = G->self.ofs ();
	int oldother = G->other.ofs ();
	G->self = Ent (p);
	// VRGiveEntWeapon(p, cVR_MainHand, WID_FIST, 0, 0);
	qc::VRGiveEntWeapon (Ent (p), qk::cVR_MainHand, 0.0f, 0.0f, 0.0f);
	qc::W_SetCurrentAmmoFor (game::self (), qk::cVR_MainHand);
	G->self = Ent (oldself);
	bi::setorigin (Ent (p), E (best)->origin + glm::vec3 (0.0f, 0.0f, 24.0f));
	Ent (p).set (&qfields::touchinghand, qk::cVR_MainHand);
	Ent (best).set (&qfields::handtouch_hand, qk::cVR_MainHand);
	Ent (best).set (&qfields::handtouch_ent, Ent (p));
	G->other = Ent (p);
	G->self = Ent (best);
	float oldCatching = G->forcegrabCatching;
	G->forcegrabCatching = 1.0f;
	QCALLD (E (best)->handtouch);
	G->forcegrabCatching = oldCatching;
	G->self = Ent (oldself);
	G->other = Ent (oldother);
	bi::dprint (
	    bi::sprintf (qstr::mg3wtest_hand_g_model_s_cells, E (p)->weapon, E (p)->weaponmodel.bits (), E (p)->ammo_cells));
	qc::VR_Test_Check (float ((E (p)->weapon == WID_LASER_CANNON) && QCPP_SEQ (E (p)->weaponmodel, qstr::progs_v_laserg_mdl)),
	                   qstr::taken_the_laser_cannon_in_the);
	qc::VR_Test_VerdictPart (qstr::laser_pickup);
}

// vr_mg3_weapons_test.qc:464
void MG3_WT_BloodyReport ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_WT_BloodyReport);
	int p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	float t0 = qc::MG3_BloodyBits ();
	float t90 = qc::MG3_BloodyShotgunRefire (0.5f);
	bi::dprint (bi::sprintf (qstr::mg3wtest_bloody_bits_g_parm56_g,
	                         t0,
	                         G->parm56,
	                         G->serverflags,
	                         t90,
	                         E (p)->ammo_shells,
	                         E (p)->weapon,
	                         E (p)->weapon2));
}

// vr_mg3_weapons_test.qc:471
Ent MG3_WT_NextBloody ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_WT_NextBloody);
	int e = bi::nextent (G->world).ofs ();
	while (frame.turn () && e)
	{
		float t0 = E (e)->vr_bloody_bit;
		float t1 = t0 != 0.0f;
		if (QI (t1))
		{
			t1 = QCPP_SNE (E (e)->model, G->string_null);
		}
		if (t0 && t1 &&
		    (QCPP_SEQ (E (e)->classname, qstr::weapon_shotgun) || QCPP_SEQ (E (e)->classname, qstr::weapon_supershotgun)))
		{
			return Ent (e);
		}
		e = bi::nextent (Ent (e)).ofs ();
	}
	return G->world;
}

// vr_mg3_weapons_test.qc:485
void MG3_WT_BloodyTake ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_WT_BloodyTake);
	float t0;
	int p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	qc::VR_Test_Begin (qstr::mg3wtest);
	float taken = 0.0f;
	int it = qc::MG3_WT_NextBloody ().ofs ();
	while (frame.turn () && QF (it) && (taken < 4.0f))
	{
		float bit = E (it)->vr_bloody_bit;
		float wid = E (it)->weapon;
		float shells = E (p)->ammo_shells;
		float bits = qc::MG3_BloodyBits ();
		int oldself = G->self.ofs ();
		int oldother = G->other.ofs ();
		G->self = Ent (p);
		// VRGiveEntWeapon(p, cVR_MainHand, WID_FIST, 0, 0);
		qc::VRGiveEntWeapon (Ent (p), qk::cVR_MainHand, 0.0f, 0.0f, 0.0f);
		qc::W_SetCurrentAmmoFor (game::self (), qk::cVR_MainHand);
		G->self = Ent (oldself);
		Ent (p).set (&qfields::touchinghand, qk::cVR_MainHand);
		Ent (it).set (&qfields::handtouch_hand, qk::cVR_MainHand);
		Ent (it).set (&qfields::handtouch_ent, Ent (p));
		G->other = Ent (p);
		G->self = Ent (it);
		float oldCatching = G->forcegrabCatching;
		G->forcegrabCatching = 1.0f;
		QCALLD (E (it)->handtouch);
		G->forcegrabCatching = oldCatching;
		G->self = Ent (oldself);
		G->other = Ent (oldother);
		float clip = E (p)->weaponclipsize;
		F (OFS_RETURN) = qc::MG3_BloodyBits ();
		bi::dprint (bi::sprintf (qstr::mg3wtest_took_s_hand_g_bits,
		                         E (it)->netname.bits (),
		                         E (p)->weapon,
		                         bits,
		                         F (OFS_RETURN),
		                         shells,
		                         E (p)->ammo_shells,
		                         clip));
		t0 = ((E (p)->weapon == wid) && (float)((int)qc::MG3_BloodyBits () & (int)bit)) &&
		     QCPP_SEQ (E (it)->model, G->string_null);
		bi::sprintf (qstr::s_taken_its_bit_set, E (it)->netname.bits ());
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		t0 = E (p)->ammo_shells + clip;
		float t1 = shells + 30.0f;
		F (OFS_RETURN) = qc::VR_MaxAmmo (Ent (p), qk::AID_SHELLS);
		qc::VR_Test_Check (float (t0 >= (qbi::min_ (t1, F (OFS_RETURN)) - 0.5f)), qstr::n30_shells_to_the_cap);
		taken = taken + 1.0f;
		it = qc::MG3_WT_NextBloody ().ofs ();
	}
	t0 = taken > 0.0f;
	bi::sprintf (qstr::bloody_shotguns_taken_g, taken);
	qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
	qc::MG3_WT_BloodyReport ();
	F (OFS_RETURN) = qc::MG3_BloodyBits ();
	qc::VR_Test_Check (float (!(float)((int)F (OFS_RETURN) & (int)qk::MG3_BLOODY_SG) ||
	                          (qc::MG3_BloodyShotgunRefire (0.5f) == 0.280000001f)),
	                   qstr::the_bloody_shotgun_refires_in_0);
	qc::VR_Test_VerdictPart (qstr::bloody);
}

// vr_mg3_weapons_test.qc:530
float MG3_WT_TestBolts ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_WT_TestBolts);
	float n = 0.0f;
	int e = bi::find (G->world, fld::classname, qstr::hiplaser).ofs ();
	while (frame.turn () && e)
	{
		if (E (e)->mg3wt_bolt == 2.0f)
		{
			n = n + 1.0f;
		}
		e = bi::find (Ent (e), fld::classname, qstr::hiplaser).ofs ();
	}
	return n;
}

// vr_mg3_weapons_test.qc:542
void MG3_WT_TestBolt (glm::vec3 xFrom, glm::vec3 xDir)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_WT_TestBolt);
	int p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	const SelfScope selfScope {Ent (p)};
	int bolt = qc::HIP_LaunchLaser (game::self (), xFrom, xDir, glm::vec3 (0.0f, 0.0f, 0.0f), 0.0f).ofs ();
	Ent (bolt).set (&qfields::mg3wt_bolt, 2.0f);
}

// vr_mg3_weapons_test.qc:552
void MG3_WT_LaserBlood ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_WT_LaserBlood);
	int p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	qc::VR_Test_Begin (qstr::mg3wtest);
	float t0 = E (G->world)->health == 0.0f;
	bi::sprintf (qstr::the_world_has_no_health_g, E (G->world)->health);
	qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
	bi::makevectors (E (p)->v_angle.y * glm::vec3 (0.0f, 1.0f, 0.0f));
	glm::vec3 from = (E (p)->origin + (G->v_forward * 28.0f)) + glm::vec3 (0.0f, 0.0f, 16.0f);
	bi::makevectors ((E (p)->v_angle.y * glm::vec3 (0.0f, 1.0f, 0.0f)) + glm::vec3 (40.0f, 0.0f, 0.0f));
	G->mg3wt_blood0 = G->vr_blood_sent;
	float i = 0.0f;
	while (frame.turn () && (i < 12.0f))
	{
		qc::MG3_WT_TestBolt (from, qbi::normalize (G->v_forward + ((G->v_right * (i - 5.5f)) * 0.0500000007f)));
		i = i + 1.0f;
	}
	G->mg3wt_step = 40.0f;
	G->mg3wt_next = G->time + 6.0f;
}

// vr_mg3_weapons_test.qc:569
void MG3_WT_LaserBloodStep ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_WT_LaserBloodStep);
	float t0;
	if ((qc::MG3_WT_TestBolts () > 0.0f) && (G->time < G->mg3wt_next))
	{
		return;
	}
	int p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	if (G->mg3wt_step == 40.0f)
	{
		qc::VR_Test_Check (float (G->time < G->mg3wt_next), qstr::the_floor_s_bolts_done_stopped);
		float floorBlood = G->vr_blood_sent - G->mg3wt_blood0;
		t0 = floorBlood == 0.0f;
		bi::sprintf (qstr::bolts_on_the_floor_and_walls, floorBlood);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		bi::makevectors (E (p)->v_angle.y * glm::vec3 (0.0f, 1.0f, 0.0f));
		int os = G->self.ofs ();
		G->mg3wt_target = Ent (bi::spawn ().ofs ());
		G->self = G->mg3wt_target;
		G->mg3wt_target.set (&qfields::classname, qstr::monster_army);
		bi::setorigin (G->mg3wt_target, (E (p)->origin + (G->v_forward * 128.0f)) + glm::vec3 (0.0f, 0.0f, 8.0f));
		qc::monster_army ();
		G->self = Ent (os);
		G->mg3wt_target.set (&qfields::health, 1000.0f);
		glm::vec3 from = (E (p)->origin + (G->v_forward * 28.0f)) + glm::vec3 (0.0f, 0.0f, 16.0f);
		G->mg3wt_blood0 = G->vr_blood_sent;
		QSETV (OFS_RETURN, qbi::normalize (E (G->mg3wt_target)->origin - from));
		qc::MG3_WT_TestBolt (from, QV (OFS_RETURN));
		G->mg3wt_step = 41.0f;
		G->mg3wt_next = G->time + 6.0f;
		return;
	}
	qc::VR_Test_Check (float (G->time < G->mg3wt_next), qstr::the_soldier_s_bolt_done);
	float bodyBlood = G->vr_blood_sent - G->mg3wt_blood0;
	t0 = bodyBlood > 0.0f && E (G->mg3wt_target)->health < 1000.0f;
	bi::sprintf (qstr::a_bolt_on_a_soldier_bleeds, bodyBlood, E (G->mg3wt_target)->health);
	qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
	bi::remove (G->mg3wt_target);
	G->mg3wt_step = 0.0f;
	qc::VR_Test_VerdictPart (qstr::laserblood);
}

// vr_mg3_weapons_test.qc:603
void MG3_WeaponsTestFrame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_WeaponsTestFrame);
	int p13, os13;
	if ((G->mg3wt_step == 40.0f) || (G->mg3wt_step == 41.0f))
	{
		qc::MG3_WT_LaserBloodStep ();
		return;
	}
	if ((G->mg3wt_step == 10.0f) && (G->time >= G->mg3wt_next))
	{
		int os1 = G->self.ofs ();
		int oo1 = G->other.ofs ();
		int oa1 = G->activator.ofs ();
		G->mg3wt_step = 0.0f;
		// (request 3: its pickup settled first)
		qc::MG3_WT_Pickup ();
		G->self = Ent (os1);
		G->other = Ent (oo1);
		G->activator = Ent (oa1);
	}
	if ((G->mg3wt_step == 20.0f) && (G->time >= G->mg3wt_next))
	{
		qc::MG3_WT_LaserStep ();
	}
	if ((G->mg3wt_step == 30.0f) && (G->time >= G->mg3wt_next))
	{
		int os3 = G->self.ofs ();
		int oo3 = G->other.ofs ();
		int oa3 = G->activator.ofs ();
		G->mg3wt_step = 0.0f;
		// (request 13: the pickups settled first)
		qc::MG3_WT_BloodyTake ();
		G->self = Ent (os3);
		G->other = Ent (oo3);
		G->activator = Ent (oa3);
	}
	if (G->mg3wt_step && (G->time >= G->mg3wt_next))
	{
		int os = G->self.ofs ();
		int oo = G->other.ofs ();
		qc::MG3_WT_BurstStep ();
		G->self = Ent (os);
		G->other = Ent (oo);
	}
	float request = qbi::cvar_hget (G->cvarh_vr_mg3_wtest);
	if (!QI (request))
	{
		return;
	}
	bi::cvar_set (qstr::vr_mg3_wtest, qstr::n0);
	if (!QI (bi::find (G->world, fld::classname, qstr::player).bits ()))
	{
		return;
	}
	// if(request != 1 && request < 6 && !VR_Pack_WeaponAvailable(WID_SUPERAXE))
	bool t1 = request < 6.0f;
	if ((request != 1.0f) && t1 && !qc::VR_Pack_WeaponAvailable (18.0f))
	{
		bi::dprint (qstr::mg3wtest_the_dawn_of_the_machine);
		return;
	}
	int oldself = G->self.ofs ();
	int oldother = G->other.ofs ();
	int oldact = G->activator.ofs ();
	switch (qcpp_case (request))
	{
		case 1:
			qc::MG3_WT_Report ();
			break;
		case 2:
			G->mg3wt_step = 1.0f;
			G->mg3wt_next = G->time;
			break;
		case 3:
			qc::MG3_SuperAxe_SpawnAhead (Ent (QI (bi::find (G->world, fld::classname, qstr::player).bits ())), 48.0f);
			G->mg3wt_step = 10.0f;
			G->mg3wt_next = G->time + 0.5f;
			break;
		case 4:
			qc::MG3_WT_Map2 ();
			break;
		case 5:
			qc::MG3_WT_Holster ();
			break;
		case 6:
			qc::MG3_WT_AxeButtons ();
			break;
		case 7:
			qc::MG3_WT_FaceAxeButton ();
			break;
		case 8:
			qc::MG3_WT_AxeButtonState ();
			break;
		case 9:
			qc::MG3_WT_Laser ();
			break;
		case 10:
			qc::MG3_WT_LaserPickup ();
			// else if(request == 11) { MG3_SetBloodyBits(MG3_BLOODY_SG | MG3_BLOODY_SSG); MG3_WT_BloodyReport(); }
			break;
		case 11:
			qc::MG3_SetBloodyBits (3.0f);
			qc::MG3_WT_BloodyReport ();
			break;
		case 12:
			qc::MG3_WT_BloodyReport ();
			break;
		case 13:
			if (!QI (qc::MG3_WT_NextBloody ().bits ()))
			{
				p13 = bi::find (G->world, fld::classname, qstr::player).ofs ();
				bi::makevectors (E (p13)->v_angle.y * glm::vec3 (0.0f, 1.0f, 0.0f));
				os13 = G->self.ofs ();
				G->self = Ent (bi::spawn ().ofs ());
				bi::setorigin (G->self, (E (p13)->origin + (G->v_forward * 48.0f)) + (G->v_right * 24.0f));
				qc::weapon_bloody_sg (game::self ());
				G->self = Ent (bi::spawn ().ofs ());
				bi::setorigin (G->self, (E (p13)->origin + (G->v_forward * 48.0f)) - (G->v_right * 24.0f));
				qc::weapon_bloody_ssg (game::self ());
				G->self = Ent (os13);
				bi::dprint (qstr::mg3wtest_two_bloody_shotguns_spawned);
			}
			G->mg3wt_step = 30.0f;
			G->mg3wt_next = G->time + 0.699999988f;
			break;
		case 14:
			G->serverflags = (float)((int)G->serverflags | (int)qk::MG3_SF_BN_NEWGAME);
			qc::MG3_WT_BloodyReport ();
			break;
		case 15:
			qc::MG3_SetBloodyBits (0.0f);
			qc::MG3_WT_BloodyReport ();
			break;
		case 16:
			qc::MG3_WT_LaserBlood ();
			break;
	}
	G->self = Ent (oldself);
	G->other = Ent (oldother);
	G->activator = Ent (oldact);
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).

#endif // QVR_TESTS
