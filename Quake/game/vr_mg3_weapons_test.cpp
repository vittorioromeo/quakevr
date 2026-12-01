// vr_mg3_weapons_test.cpp -- the game code of QuakeC's vr_mg3_weapons_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "decls/vr_mg3.h"
#include "decls/combat.h"
#include "decls/orig_mon_soldier.h"
#include "decls/vr.h"
#include "decls/weapons.h"
#include "gview/vr_mg3_weapons_test.h"
#include "game_fields.h"
#include "game_ent.h"

#ifdef QVR_TESTS

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int classname = 28;
constexpr int flags = 76;
} // namespace fld
namespace qb
{
} // namespace qb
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
	glm::vec3 v0;
	// makevectors('0 1 0' * p.v_angle_y);
	bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (p)->v_angle.y);
	// return VR_Test_Spawn(p, xChoice, p.origin + v_forward * xDist + v_right * xSide, -1);
	v0 = E (p)->origin + (G->v_forward * xDist);
	return qc::VR_Test_Spawn (p, xChoice, v0 + (G->v_right * xSide), -1.0f);
}

// vr_mg3_weapons_test.qc:38
float MG3_WT_Strike (Ent p, Ent v)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_WT_Strike);
	float before, burst;
	// entity oldself = self;
	// self = p;
	const SelfScope selfScope (p);
	// float before = v.health;
	before = E (v)->health;
	// makevectors(p.v_angle);
	bi::makevectors (E (p)->v_angle);
	// float burst = MG3_SuperAxe_Strike(cVR_MainHand, v, (v.absmin + v.absmax) * 0.5, 40);
	burst = qc::MG3_SuperAxe_Strike (G->TRUE_, v, (E (v)->absmin + E (v)->absmax) * 0.5f, 40.0f);
	// mg3wt_lastdmg = before - v.health;
	G->mg3wt_lastdmg = before - E (v)->health;
	// self = oldself;
	// return burst;
	return burst;
}

// vr_mg3_weapons_test.qc:50
void MG3_WT_Report ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_WT_Report);
	float t0, t1;
	int p;
	// entity p = VR_Player();
	p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	// dprint(sprintf("mg3wtest: report map %s campaign %g superaxe data %g model %s\n", mapname, cvar_hget(cvarh_vr_campaign),
	// VR_Pack_WeaponAvailable(WID_SUPERAXE), WeaponIdToModel(WID_SUPERAXE, 0)));
	t0 = qbi::cvar_hget (G->cvarh_vr_campaign);
	t1 = qc::VR_Pack_WeaponAvailable (18.0f);
	I (OFS_RETURN) = qc::WeaponIdToModel (18.0f, 0.0f).id ();
	bi::dprint (bi::sprintf (qstr::mg3wtest_report_map_s_campaign_g, G->mapname, t0, t1, F (OFS_RETURN)));
	// if(!p) return;
	if (!p)
	{
		return;
	}
	// p.ammo_cells, VR_WeaponUtil_EntHasWeapon(p, WID_SUPERAXE)));
	F (OFS_RETURN) = qc::VR_WeaponUtil_EntHasWeapon (Ent (p), 18.0f);
	bi::dprint (bi::sprintf (qstr::mg3wtest_hands_g_g_models_s,
	                         E (p)->weapon,
	                         E (p)->weapon2,
	                         E (p)->weaponmodel.bits (),
	                         E (p)->weaponmodel2.bits (),
	                         E (p)->ammo_cells,
	                         F (OFS_RETURN)));
	// p.holsterweapon3, p.holsterweapon4, p.holsterweapon5, p.holsterweaponmodel0));
	bi::dprint (bi::sprintf (qstr::mg3wtest_holsters_g_g_g_g,
	                         E (p)->holsterweapon0,
	                         E (p)->holsterweapon1,
	                         E (p)->holsterweapon2,
	                         E (p)->holsterweapon3,
	                         E (p)->holsterweapon4,
	                         E (p)->holsterweapon5,
	                         E (p)->holsterweaponmodel0.bits ()));
	// dprint(sprintf("mg3wtest: chain mark %s until %g (now %g) hand %g bursts %g\n", p.vr_superaxe_mark.classname,
	// p.vr_superaxe_until, time, p.vr_superaxe_hand, vr_superaxe_bursts));
	bi::dprint (bi::sprintf (qstr::mg3wtest_chain_mark_s_until_g,
	                         E (E (p)->vr_superaxe_mark)->classname.bits (),
	                         E (p)->vr_superaxe_until,
	                         G->time,
	                         E (p)->vr_superaxe_hand,
	                         G->vr_superaxe_bursts));
	// };
}

// vr_mg3_weapons_test.qc:64
void MG3_WT_GiveMain (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_WT_GiveMain);
	// entity oldself = self;
	// self = p;
	const SelfScope selfScope (p);
	// VR_WeaponUtil_EntAddWeapon(p, WID_SUPERAXE);
	qc::VR_WeaponUtil_EntAddWeapon (p, 18.0f);
	// VRGiveEntWeapon(p, cVR_MainHand, WID_SUPERAXE, 0, 0);
	qc::VRGiveEntWeapon (p, G->TRUE_, 18.0f, 0.0f, 0.0f);
	// W_SetCurrentAmmoFor(cVR_MainHand);
	qc::W_SetCurrentAmmoFor (game::self (), G->TRUE_);
	// self = oldself;
	// };
}

// vr_mg3_weapons_test.qc:75
void MG3_WT_BurstStep ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_WT_BurstStep);
	float window, burst, cells, bursts, burst3, late, other1, again, wet, poor, hb, t0;
	int t1 = I (86274); // (read before written on a path: the VM's slot)
	int p;
	// entity p = VR_Player();
	p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	// float window = cvar_hget(cvarh_vr_superaxe_burst_window);
	window = qbi::cvar_hget (G->cvarh_vr_superaxe_burst_window);
	// if(mg3wt_step == 1)
	if (G->mg3wt_step == 1.0f)
	{
		// VR_Test_Begin("mg3wtest");
		qc::VR_Test_Begin (qstr::mg3wtest);
		// p.flags = p.flags | FL_GODMODE;
		t1 = QCPP_ADDRESS (p, fld::flags, 352478);
		QCPP_STOREP (t1, QI ((float)((int)E (p)->flags | (int)G->QVR_VRBITS0_OFFHAND_RELOADING_)));
		// mg3wt_gripmode = cvar_hget(cvarh_vr_weapon_grip_mode);
		G->mg3wt_gripmode = qbi::cvar_hget (G->cvarh_vr_weapon_grip_mode);
		// cvar_set("vr_weapon_grip_mode", "1");
		bi::cvar_set (qstr::vr_weapon_grip_mode, qstr::n1);
		// MG3_WT_GiveMain(p);
		qc::MG3_WT_GiveMain (Ent (p));
		// p.ammo_cells = 50;
		Ent (p).set (&qfields::ammo_cells, 50.0f);
		// mg3wt_a = MG3_WT_Spawn(p, 1, 120, -40); // two ogres (200 health) and a zombie
		G->mg3wt_a = qc::MG3_WT_Spawn (Ent (p), 1.0f, 120.0f, -40.0f);
		// mg3wt_b = MG3_WT_Spawn(p, 1, 120, 40);
		G->mg3wt_b = qc::MG3_WT_Spawn (Ent (p), 1.0f, 120.0f, 40.0f);
		// mg3wt_z = MG3_WT_Spawn(p, 2, 90, 0);
		G->mg3wt_z = qc::MG3_WT_Spawn (Ent (p), 2.0f, 90.0f, 0.0f);
		// VR_Test_Check(p.weapon == WID_SUPERAXE && p.weaponmodel == "owned/mg3/progs/v_hammer.mdl", "the Super Axe in the main hand, its model MG3's");
		t0 = E (p)->weapon == 18.0f;
		if (QI (t0))
		{
			t1 = QI (QCPP_SEQ (E (p)->weaponmodel, qstr::owned_mg3_progs_v_hammer_mdl));
		}
		qc::VR_Test_Check (float (t0 && QF (t1)), qstr::the_super_axe_in_the_main);
		// VR_Test_Check(mg3wt_a.classname == "monster_ogre" && mg3wt_z.classname == "monster_zombie", "two ogres and a zombie ahead");
		t0 = QCPP_SEQ (E (G->mg3wt_a)->classname, qstr::monster_ogre);
		if (QI (t0))
		{
			t1 = QI (QCPP_SEQ (E (G->mg3wt_z)->classname, qstr::monster_zombie));
		}
		qc::VR_Test_Check (float (t0 && QF (t1)), qstr::two_ogres_and_a_zombie_ahead);
		// mg3wt_step = 2; mg3wt_next = time + 0.5;
		G->mg3wt_step = 2.0f;
		G->mg3wt_next = G->time + 0.5f;
		// return;
		return;
	}
	// if(mg3wt_step == 2)
	if (G->mg3wt_step == 2.0f)
	{
		// float burst = MG3_WT_Strike(p, mg3wt_a);
		burst = qc::MG3_WT_Strike (Ent (p), G->mg3wt_a);
		// dprint(sprintf("mg3wtest: first blow: %g damage, burst %g, mark %s, model %s\n", mg3wt_lastdmg, burst, p.vr_superaxe_mark.classname, p.weaponmodel));
		bi::dprint (bi::sprintf (qstr::mg3wtest_first_blow_g_damage_burst,
		                         G->mg3wt_lastdmg,
		                         burst,
		                         E (E (p)->vr_superaxe_mark)->classname.bits (),
		                         E (p)->weaponmodel.bits ()));
		// VR_Test_Check(!burst && mg3wt_lastdmg >= 40 && p.vr_superaxe_mark == mg3wt_a, "a first blow: its damage, the ogre marked");
		t1 = QI (G->mg3wt_lastdmg >= 40.0f);
		t0 = (!burst) && QF (t1);
		if (QI (t0))
		{
			t1 = QI (E (p)->vr_superaxe_mark == G->mg3wt_a);
		}
		qc::VR_Test_Check (float (t0 && QF (t1)), qstr::a_first_blow_its_damage_the);
		// VR_Test_Check(p.weaponmodel == "owned/mg3/progs/v_hammer_glow.mdl", "the head glows (the burst ready, 50 cells)");
		qc::VR_Test_Check (float (QCPP_SEQ (E (p)->weaponmodel, qstr::owned_mg3_progs_v_hammer_glow)),
		                   qstr::the_head_glows_the_burst_ready);
		// VR_Test_Check(fabs(p.vr_superaxe_until - (time + window)) < 0.01, sprintf("the window %g s", window));
		t0 = qbi::fabs (E (p)->vr_superaxe_until - (G->time + window)) < 0.00999999978f;
		bi::sprintf (qstr::the_window_g_s, window);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// mg3wt_h = mg3wt_a.health;
		G->mg3wt_h = E (G->mg3wt_a)->health;
		// mg3wt_step = 3; mg3wt_next = time + min(0.8, window * 0.5);
		G->mg3wt_step = 3.0f;
		G->mg3wt_next = G->time + qbi::min_ (0.800000012f, window * 0.5f);
		// return;
		return;
	}
	// if(mg3wt_step == 3)
	if (G->mg3wt_step == 3.0f)
	{
		// float cells = p.ammo_cells;
		cells = E (p)->ammo_cells;
		// float bursts = vr_superaxe_bursts;
		bursts = G->vr_superaxe_bursts;
		// float burst3 = MG3_WT_Strike(p, mg3wt_a);
		burst3 = qc::MG3_WT_Strike (Ent (p), G->mg3wt_a);
		// dprint(sprintf("mg3wtest: second blow: burst %g, cells %g -> %g, damage at once %g\n", burst3, cells, p.ammo_cells, mg3wt_lastdmg));
		bi::dprint (
		    bi::sprintf (qstr::mg3wtest_second_blow_burst_g_cells, burst3, cells, E (p)->ammo_cells, G->mg3wt_lastdmg));
		// VR_Test_Check(burst3 && vr_superaxe_bursts == bursts + 1, "a second blow on it within the window fires the burst");
		t0 = burst3 != 0.0f;
		if (QI (t0))
		{
			t0 = G->vr_superaxe_bursts == (bursts + 1.0f);
		}
		qc::VR_Test_Check (float (burst3 && t0), qstr::a_second_blow_on_it_within);
		// VR_Test_Check(p.ammo_cells == cells - 15, "the burst spends 15 cells");
		t1 = QI (cells - 15.0f);
		qc::VR_Test_Check (float (E (p)->ammo_cells == QF (t1)), qstr::the_burst_spends_15_cells);
		// VR_Test_Check(mg3wt_lastdmg == 0, "the burst's blow does no damage itself (MG3: the lightning's instead)");
		qc::VR_Test_Check (float (G->mg3wt_lastdmg == 0.0f), qstr::the_burst_s_blow_does_no);
		// VR_Test_Check(p.weaponmodel == "owned/mg3/progs/v_hammer.mdl" && !p.vr_superaxe_until, "the chain ends, the glow out");
		t0 = QCPP_SEQ (E (p)->weaponmodel, qstr::owned_mg3_progs_v_hammer_mdl);
		if (QI (t0))
		{
			t1 = QI (!E (p)->vr_superaxe_until);
		}
		qc::VR_Test_Check (float (t0 && QF (t1)), qstr::the_chain_ends_the_glow_out);
		// mg3wt_step = 4; mg3wt_next = time + 0.6;
		G->mg3wt_step = 4.0f;
		G->mg3wt_next = G->time + 0.600000024f;
		// return;
		return;
	}
	// if(mg3wt_step == 4)
	if (G->mg3wt_step == 4.0f)
	{
		// dprint(sprintf("mg3wtest: the lightning: the ogre %g -> %g\n", mg3wt_h, mg3wt_a.health));
		bi::dprint (bi::sprintf (qstr::mg3wtest_the_lightning_the_ogre_g, G->mg3wt_h, E (G->mg3wt_a)->health));
		// VR_Test_Check(mg3wt_a.health < mg3wt_h, "the lightning struck the ogre");
		qc::VR_Test_Check (float (E (G->mg3wt_a)->health < G->mg3wt_h), qstr::the_lightning_struck_the_ogre);
		// mg3wt_a.health = 200;
		G->mg3wt_a.set (&qfields::health, 200.0f);
		// MG3_WT_Strike(p, mg3wt_a);
		qc::MG3_WT_Strike (Ent (p), G->mg3wt_a);
		// mg3wt_step = 5; mg3wt_next = time + window + 0.2;
		G->mg3wt_step = 5.0f;
		G->mg3wt_next = (G->time + window) + 0.200000003f;
		// return;
		return;
	}
	// if(mg3wt_step == 5)
	if (G->mg3wt_step == 5.0f)
	{
		// VR_Test_Check(p.weaponmodel == "owned/mg3/progs/v_hammer.mdl" && !p.vr_superaxe_until, "the window closed: the glow out, no chain");
		t0 = QCPP_SEQ (E (p)->weaponmodel, qstr::owned_mg3_progs_v_hammer_mdl);
		if (QI (t0))
		{
			t1 = QI (!E (p)->vr_superaxe_until);
		}
		qc::VR_Test_Check (float (t0 && QF (t1)), qstr::the_window_closed_the_glow_out);
		// float late = MG3_WT_Strike(p, mg3wt_a);
		late = qc::MG3_WT_Strike (Ent (p), G->mg3wt_a);
		// VR_Test_Check(!late && mg3wt_lastdmg >= 40 && p.vr_superaxe_mark == mg3wt_a, "a blow after the window: a first blow again");
		t1 = QI (G->mg3wt_lastdmg >= 40.0f);
		t0 = (!late) && QF (t1);
		if (QI (t0))
		{
			t1 = QI (E (p)->vr_superaxe_mark == G->mg3wt_a);
		}
		qc::VR_Test_Check (float (t0 && QF (t1)), qstr::a_blow_after_the_window_a);
		// float other1 = MG3_WT_Strike(p, mg3wt_b);
		other1 = qc::MG3_WT_Strike (Ent (p), G->mg3wt_b);
		// VR_Test_Check(!other1 && mg3wt_lastdmg >= 40 && !p.vr_superaxe_until, "a blow on another monster: its damage, the chain ended");
		t1 = QI (G->mg3wt_lastdmg >= 40.0f);
		t0 = (!other1) && QF (t1);
		if (QI (t0))
		{
			t1 = QI (!E (p)->vr_superaxe_until);
		}
		qc::VR_Test_Check (float (t0 && QF (t1)), qstr::a_blow_on_another_monster_its);
		// float again = MG3_WT_Strike(p, mg3wt_a);
		again = qc::MG3_WT_Strike (Ent (p), G->mg3wt_a);
		// VR_Test_Check(!again && p.vr_superaxe_mark == mg3wt_a, "then the first again: a first blow");
		t0 = !again;
		if (QI (t0))
		{
			t1 = QI (E (p)->vr_superaxe_mark == G->mg3wt_a);
		}
		qc::VR_Test_Check (float (t0 && QF (t1)), qstr::then_the_first_again_a_first);
		// p.waterlevel = 2;
		Ent (p).set (&qfields::waterlevel, 2.0f);
		// float wet = MG3_WT_Strike(p, mg3wt_a);
		wet = qc::MG3_WT_Strike (Ent (p), G->mg3wt_a);
		// p.waterlevel = 0;
		Ent (p).set (&qfields::waterlevel, 0.0f);
		// VR_Test_Check(!wet && mg3wt_lastdmg >= 40, "under water: the second blow's damage, no burst");
		t1 = QI (G->mg3wt_lastdmg >= 40.0f);
		qc::VR_Test_Check (float (float (!wet) && QF (t1)), qstr::under_water_the_second_blow_s);
		// p.ammo_cells = 10;
		Ent (p).set (&qfields::ammo_cells, 10.0f);
		// MG3_WT_Strike(p, mg3wt_a);
		qc::MG3_WT_Strike (Ent (p), G->mg3wt_a);
		// VR_Test_Check(p.weaponmodel == "owned/mg3/progs/v_hammer.mdl", "under 15 cells: no glow");
		qc::VR_Test_Check (float (QCPP_SEQ (E (p)->weaponmodel, qstr::owned_mg3_progs_v_hammer_mdl)),
		                   qstr::under_15_cells_no_glow);
		// float poor = MG3_WT_Strike(p, mg3wt_a);
		poor = qc::MG3_WT_Strike (Ent (p), G->mg3wt_a);
		// VR_Test_Check(!poor && p.ammo_cells == 10, "under 15 cells: no burst");
		t0 = !poor;
		if (QI (t0))
		{
			t1 = QI (E (p)->ammo_cells == 10.0f);
		}
		qc::VR_Test_Check (float (t0 && QF (t1)), qstr::under_15_cells_no_burst);
		// mg3wt_z.health = 1000;
		G->mg3wt_z.set (&qfields::health, 1000.0f);
		// MG3_WT_Strike(p, mg3wt_z);
		qc::MG3_WT_Strike (Ent (p), G->mg3wt_z);
		// dprint(sprintf("mg3wtest: zombie blow %g\n", mg3wt_lastdmg));
		bi::dprint (bi::sprintf (qstr::mg3wtest_zombie_blow_g_nl, G->mg3wt_lastdmg));
		// VR_Test_Check(mg3wt_lastdmg >= 120, "a zombie takes three times the blow");
		qc::VR_Test_Check (float (G->mg3wt_lastdmg >= 120.0f), qstr::a_zombie_takes_three_times_the);
		// mg3wt_b.health = 30;
		G->mg3wt_b.set (&qfields::health, 30.0f);
		// float hb = mg3wt_b.health;
		hb = E (G->mg3wt_b)->health;
		// MG3_WT_Strike(p, mg3wt_b);
		qc::MG3_WT_Strike (Ent (p), G->mg3wt_b);
		// dprint(sprintf("mg3wtest: killing blow from %g: %g (health %g)\n", hb, mg3wt_lastdmg, mg3wt_b.health));
		bi::dprint (bi::sprintf (qstr::mg3wtest_killing_blow_from_g_g, hb, G->mg3wt_lastdmg, E (G->mg3wt_b)->health));
		// VR_Test_Check(mg3wt_b.health <= -50 || mg3wt_lastdmg >= 80, "a killing blow does twice (it gibs)");
		qc::VR_Test_Check (float (float (E (G->mg3wt_b)->health <= -50.0f) || float (G->mg3wt_lastdmg >= 80.0f)),
		                   qstr::a_killing_blow_does_twice_it);
		// p.flags = p.flags - (p.flags & FL_GODMODE);
		t0 = E (p)->flags - (float)((int)E (p)->flags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_);
		Ent (p).set (&qfields::flags, t0);
		// cvar_set("vr_weapon_grip_mode", ftos(mg3wt_gripmode));
		bi::cvar_set (qstr::vr_weapon_grip_mode, Str (QI (bi::ftos (G->mg3wt_gripmode).bits ())));
		// VR_Test_VerdictPart("superaxe");
		qc::VR_Test_VerdictPart (qstr::superaxe);
		// mg3wt_step = 0;
		G->mg3wt_step = 0.0f;
		// return;
		return;
	}
	// };
}

// vr_mg3_weapons_test.qc:169
void MG3_WT_Pickup ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_WT_Pickup);
	float t0 = F (77506); // (read before written on a path: the VM's slot)
	float t1 = F (86274); // (read before written on a path: the VM's slot)
	float z0, oldCatching;
	int p, oldself, oldother, it, t;
	// entity p = VR_Player();
	p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	// VR_Test_Begin("mg3wtest");
	qc::VR_Test_Begin (qstr::mg3wtest);
	// entity oldself = self, oldother = other;
	oldself = G->self.ofs ();
	oldother = G->other.ofs ();
	// self = p;
	G->self = Ent (p);
	// VRGiveEntWeapon(p, cVR_MainHand, WID_FIST, 0, 0);
	qc::VRGiveEntWeapon (Ent (p), G->TRUE_, 0.0f, 0.0f, 0.0f);
	// W_SetCurrentAmmoFor(cVR_MainHand);
	qc::W_SetCurrentAmmoFor (game::self (), G->TRUE_);
	// self = oldself;
	G->self = Ent (oldself);
	// entity it = find(world, classname, "weapon_superaxe");
	it = bi::find (G->world, fld::classname, qstr::weapon_superaxe).ofs ();
	// while(it && it.solid == SOLID_NOT) { it = find(it, classname, "weapon_superaxe"); }
	for (;;)
	{
		frame.loop ();
		if (it)
		{
			t0 = E (it)->solid == G->cVR_OffHand;
		}
		t0 = QF (it) && t0;
		if (!QI (t0))
			break;
		it = bi::find (Ent (it), fld::classname, qstr::weapon_superaxe).ofs ();
	}
	// VR_Test_Check(it != world && it.weapon == WID_SUPERAXE, "a weapon_superaxe spawned");
	t0 = it != G->world.ofs ();
	if (QI (t0))
	{
		t1 = E (it)->weapon == 18.0f;
	}
	qc::VR_Test_Check (float (t0 && t1), qstr::a_weapon_superaxe_spawned);
	// if(!it) { return; }
	if (!it)
	{
		return;
	}
	// entity t = spawn();
	t = bi::spawn ().ofs ();
	// t.targetname = "mg3wtest_target";
	Ent (t).set (&qfields::targetname, qstr::mg3wtest_target);
	// t.use = SUB_Null;
	Ent (t).set (&qfields::use, G->SUB_Null);
	// t.classname = "mg3wtest_target";
	Ent (t).set (&qfields::classname, qstr::mg3wtest_target);
	// it.target = "mg3wtest_target";
	Ent (it).set (&qfields::target, qstr::mg3wtest_target);
	// it.spawnflags = it.spawnflags | 128;
	Ent (it).set (&qfields::spawnflags, (float)((int)E (it)->spawnflags | (int)128.0f));
	// it.height = -16;
	Ent (it).set (&qfields::height, -16.0f);
	// float z0 = p.origin_z;
	z0 = E (p)->origin.z;
	// p.touchinghand = cVR_MainHand;
	Ent (p).set (&qfields::touchinghand, G->TRUE_);
	// it.handtouch_hand = cVR_MainHand;
	Ent (it).set (&qfields::handtouch_hand, G->TRUE_);
	// it.handtouch_ent = p;
	Ent (it).set (&qfields::handtouch_ent, Ent (p));
	// other = p;
	G->other = Ent (p);
	// self = it;
	G->self = Ent (it);
	// float oldCatching = forcegrabCatching;
	oldCatching = G->forcegrabCatching;
	// forcegrabCatching = TRUE;
	G->forcegrabCatching = G->TRUE_;
	// activator = world;
	G->activator = G->world;
	// it.handtouch();
	QCALLD (E (it)->handtouch);
	// forcegrabCatching = oldCatching;
	G->forcegrabCatching = oldCatching;
	// self = oldself;
	G->self = Ent (oldself);
	// other = oldother;
	G->other = Ent (oldother);
	// dprint(sprintf("mg3wtest: pickup: hand %g, item solid %g, dz %g, activator %s\n", p.weapon, it.solid, p.origin_z - z0, activator.classname));
	bi::dprint (bi::sprintf (qstr::mg3wtest_pickup_hand_g_item_solid,
	                         E (p)->weapon,
	                         E (it)->solid,
	                         E (p)->origin.z - z0,
	                         E (G->activator)->classname.bits ()));
	// VR_Test_Check(p.weapon == WID_SUPERAXE && VR_WeaponUtil_EntHasWeapon(p, WID_SUPERAXE), "taken into the main hand");
	t0 = E (p)->weapon == 18.0f;
	if (QI (t0))
	{
		F (OFS_RETURN) = qc::VR_WeaponUtil_EntHasWeapon (Ent (p), 18.0f);
	}
	qc::VR_Test_Check (float (t0 && F (OFS_RETURN)), qstr::taken_into_the_main_hand);
	// VR_Test_Check(it.solid == SOLID_NOT, "the pickup gone");
	qc::VR_Test_Check (float (E (it)->solid == G->cVR_OffHand), qstr::the_pickup_gone);
	// VR_Test_Check(fabs(p.origin_z - z0 + 15) < 0.5, "spawnflag 128: dropped by its height (16, less MG3's 1)");
	qc::VR_Test_Check (float (qbi::fabs ((E (p)->origin.z - z0) + 15.0f) < 0.5f), qstr::spawnflag_128_dropped_by_its_height);
	// VR_Test_Check(activator == p, "its target fired by the taker");
	qc::VR_Test_Check (float (G->activator.ofs () == p), qstr::its_target_fired_by_the_taker);
	// VR_Test_VerdictPart("pickup");
	qc::VR_Test_VerdictPart (qstr::pickup);
	// };
}

// vr_mg3_weapons_test.qc:212
void MG3_WT_Map2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_WT_Map2);
	float t1 = F (86274); // (read before written on a path: the VM's slot)
	float z0, secrets, oldCatching, t0;
	int p, it, oldself, oldother;
	// entity p = VR_Player();
	p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	// VR_Test_Begin("mg3wtest");
	qc::VR_Test_Begin (qstr::mg3wtest);
	// entity it = find(world, classname, "weapon_superaxe");
	it = bi::find (G->world, fld::classname, qstr::weapon_superaxe).ofs ();
	// VR_Test_Check(find(world, classname, "weapon_mjolnir") == world, "no weapon_mjolnir left (remapped)");
	bi::find (G->world, fld::classname, qstr::weapon_mjolnir);
	qc::VR_Test_Check (float (I (OFS_RETURN) == G->world.ofs ()), qstr::no_weapon_mjolnir_left_remapped);
	// VR_Test_Check(it != world && it.weapon == WID_SUPERAXE && (it.spawnflags & 128) && it.height == -2048 && it.target == "axe_secret",
	t0 = it != G->world.ofs ();
	if (QI (t0))
	{
		t1 = E (it)->weapon == 18.0f;
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		t1 = (float)((int)E (it)->spawnflags & (int)128.0f);
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		t1 = E (it)->height == -2048.0f;
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		t1 = QCPP_SEQ (E (it)->target, qstr::axe_secret);
	}
	// "map2's weapon_mjolnir is a Super Axe: spawnflag 128, height -2048, target axe_secret");
	qc::VR_Test_Check (float (t0 && t1), qstr::map2_s_weapon_mjolnir_is_a);
	// if(!it) { return; }
	if (!it)
	{
		return;
	}
	// entity oldself = self, oldother = other;
	oldself = G->self.ofs ();
	oldother = G->other.ofs ();
	// self = p;
	G->self = Ent (p);
	// VRGiveEntWeapon(p, cVR_MainHand, WID_FIST, 0, 0);
	qc::VRGiveEntWeapon (Ent (p), G->TRUE_, 0.0f, 0.0f, 0.0f);
	// W_SetCurrentAmmoFor(cVR_MainHand);
	qc::W_SetCurrentAmmoFor (game::self (), G->TRUE_);
	// self = oldself;
	G->self = Ent (oldself);
	// setorigin(p, it.origin + '0 0 24');
	bi::setorigin (Ent (p), E (it)->origin + glm::vec3 (0.0f, 0.0f, 24.0f));
	// float z0 = p.origin_z;
	z0 = E (p)->origin.z;
	// float secrets = found_secrets;
	secrets = G->found_secrets;
	// p.touchinghand = cVR_MainHand;
	Ent (p).set (&qfields::touchinghand, G->TRUE_);
	// it.handtouch_hand = cVR_MainHand;
	Ent (it).set (&qfields::handtouch_hand, G->TRUE_);
	// it.handtouch_ent = p;
	Ent (it).set (&qfields::handtouch_ent, Ent (p));
	// other = p;
	G->other = Ent (p);
	// self = it;
	G->self = Ent (it);
	// float oldCatching = forcegrabCatching;
	oldCatching = G->forcegrabCatching;
	// forcegrabCatching = TRUE;
	G->forcegrabCatching = G->TRUE_;
	// activator = world;
	G->activator = G->world;
	// it.handtouch();
	QCALLD (E (it)->handtouch);
	// forcegrabCatching = oldCatching;
	G->forcegrabCatching = oldCatching;
	// self = oldself;
	G->self = Ent (oldself);
	// other = oldother;
	G->other = Ent (oldother);
	// dprint(sprintf("mg3wtest: map2 pickup: hand %g, dz %g, secrets %g -> %g\n", p.weapon, p.origin_z - z0, secrets, found_secrets));
	bi::dprint (
	    bi::sprintf (qstr::mg3wtest_map2_pickup_hand_g_dz, E (p)->weapon, E (p)->origin.z - z0, secrets, G->found_secrets));
	// VR_Test_Check(p.weapon == WID_SUPERAXE, "taken into the main hand");
	qc::VR_Test_Check (float (E (p)->weapon == 18.0f), qstr::taken_into_the_main_hand);
	// VR_Test_Check(fabs(p.origin_z - z0 + 2047) < 0.5, "dropped 2047 units (MG3's silent teleport)");
	qc::VR_Test_Check (float (qbi::fabs ((E (p)->origin.z - z0) + 2047.0f) < 0.5f), qstr::dropped_2047_units_mg3_s_silent);
	// VR_Test_Check(found_secrets == secrets + 1, "its secret counted (trigger_secret axe_secret)");
	qc::VR_Test_Check (float (G->found_secrets == (secrets + 1.0f)), qstr::its_secret_counted_trigger_secret_axe);
	// VR_Test_VerdictPart("map2");
	qc::VR_Test_VerdictPart (qstr::map2);
	// };
}

// vr_mg3_weapons_test.qc:249
void MG3_WT_Holster ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_WT_Holster);
	int p;
	// entity p = VR_Player();
	p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	// MG3_WT_GiveMain(p);
	qc::MG3_WT_GiveMain (Ent (p));
	// p.holsterweapon0 = WID_SUPERAXE;
	Ent (p).set (&qfields::holsterweapon0, 18.0f);
	// p.holsterweaponmodel0 = WeaponIdToModel(WID_SUPERAXE, 0);
	Ent (p).set (&qfields::holsterweaponmodel0, qc::WeaponIdToModel (18.0f, 0.0f));
	// p.ammo_cells = 40;
	Ent (p).set (&qfields::ammo_cells, 40.0f);
	// dprint("mg3wtest: a Super Axe in the main hand and holster 0, 40 cells\n");
	bi::dprint (qstr::mg3wtest_a_super_axe_in_the);
	// MG3_WT_Report();
	qc::MG3_WT_Report ();
	// };
}

// vr_mg3_weapons_test.qc:263
void MG3_WT_HitButton (Ent p, Ent b, float k)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_WT_HitButton);
	int thing, ternary, ternary_77505;
	// entity oldself = self;
	// self = p;
	const SelfScope selfScope (p);
	// entity thing = world;
	thing = G->world.ofs ();
	// if(k == 2 || k == 3)
	if ((k == 2.0f) || (k == 3.0f))
	{
		// thing = spawn();
		thing = bi::spawn ().ofs ();
		// thing.classname = k == 2 ? "thrown_weapon" : "mg3wtest_prop";
		if (k == 2.0f)
		{
			ternary = qstr::thrown_weapon.id ();
		}
		else
		{
			ternary = qstr::mg3wtest_prop.id ();
		}
		Ent (thing).set (&qfields::classname, game::Str (ternary));
		// thing.vr_rigid = k == 3;
		Ent (thing).set (&qfields::vr_rigid, k == 3.0f);
		// thing.movetype = MOVETYPE_BOUNCE;
		Ent (thing).set (&qfields::movetype, G->MOVETYPE_BOUNCE_);
		// thing.owner = p;
		Ent (thing).set (&qfields::owner, p);
	}
	// if(k == 0 || k == 1) VR_Hit_Begin(QVR_HITKIND_MELEE, cVR_MainHand, '0 0 0', '0 0 0');
	if ((k == 0.0f) || (k == 1.0f))
	{
		qc::VR_Hit_Begin (G->TRUE_, G->TRUE_, glm::vec3 (0.0f, 0.0f, 0.0f), glm::vec3 (0.0f, 0.0f, 0.0f));
		// else if(k == 4) VR_Hit_Begin(QVR_HITKIND_HEADBUTT, -1, '0 0 0', '0 0 0');
	}
	else
	{
		switch (qcpp_case (k))
		{
			case 4:
				qc::VR_Hit_Begin (G->VR_ATT_DAGGER_, -1.0f, glm::vec3 (0.0f, 0.0f, 0.0f), glm::vec3 (0.0f, 0.0f, 0.0f));
				// else if(k == 5) VR_Hit_Begin(QVR_HITKIND_SHOT, cVR_MainHand, '0 0 0', '0 0 0');
				break;
			case 5:
				qc::VR_Hit_Begin (G->AID_LAVA_NAILS_, G->TRUE_, glm::vec3 (0.0f, 0.0f, 0.0f), glm::vec3 (0.0f, 0.0f, 0.0f));
				// else if(k == 6) VR_Hit_Begin(QVR_HITKIND_SPLASH, -1, '0 0 0', '0 0 0');
				break;
			case 6:
				qc::VR_Hit_Begin (G->QVR_HS_RIGHT_HIP_HOLSTER_,
				                  -1.0f,
				                  glm::vec3 (0.0f, 0.0f, 0.0f),
				                  glm::vec3 (0.0f, 0.0f, 0.0f));
				// else VR_Hit_End();
				break;
			default:
				qc::VR_Hit_End ();
				// if(k == 0 || k == 1) T_Damage_VRMelee(b, p, p, 20);
				break;
		}
	}
	if ((k == 0.0f) || (k == 1.0f))
	{
		qc::T_Damage_VRMelee (b, p, p, 20.0f);
		// else T_Damage(b, thing != world ? thing : p, p, 20);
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
		// VR_Hit_End();
	}
	qc::VR_Hit_End ();
	// if(thing) remove(thing);
	if (thing)
	{
		bi::remove (Ent (thing));
	}
	// self = oldself;
	// };
}

// vr_mg3_weapons_test.qc:289
void MG3_WT_AxeButtons ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_WT_AxeButtons);
	float n, shut, opened, k, ternary;
	int p, b;
	// entity p = VR_Player();
	p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	// VR_Test_Begin("mg3wtest");
	qc::VR_Test_Begin (qstr::mg3wtest);
	// float n = 0, shut = 0, opened = 0;
	n = 0.0f;
	shut = 0.0f;
	opened = 0.0f;
	// entity b = find(world, classname, "func_axe_button");
	b = bi::find (G->world, fld::classname, qstr::func_axe_button).ofs ();
	// while(b)
	for (;;)
	{
		frame.loop ();
		if (!b)
			break;
		// n++;
		n = n + 1.0f;
		// MG3_WT_HitButton(p, b, 5);
		qc::MG3_WT_HitButton (Ent (p), Ent (b), 5.0f);
		// MG3_WT_HitButton(p, b, 6);
		qc::MG3_WT_HitButton (Ent (p), Ent (b), 6.0f);
		// if(b.state == STATE_BOTTOM && b.health > 0) shut++;
		if (E (b)->state == G->TRUE_ && E (b)->health > 0.0f)
		{
			shut = shut + 1.0f;
		}
		// b = find(b, classname, "func_axe_button");
		b = bi::find (Ent (b), fld::classname, qstr::func_axe_button).ofs ();
	}
	// }
	// dprint(sprintf("mg3wtest: %s: %g axe buttons, %g shut after a shot and a blast each\n", mapname, n, shut));
	bi::dprint (bi::sprintf (qstr::mg3wtest_s_g_axe_buttons_g, G->mapname, n, shut));
	// VR_Test_Check(n > 0, "the map has axe buttons");
	qc::VR_Test_Check (float (n > 0.0f), qstr::the_map_has_axe_buttons);
	// VR_Test_Check(shut == n, "shots and blasts open none");
	qc::VR_Test_Check (float (shut == n), qstr::shots_and_blasts_open_none);
	// float k = 0;
	k = 0.0f;
	// b = find(world, classname, "func_axe_button");
	b = bi::find (G->world, fld::classname, qstr::func_axe_button).ofs ();
	// while(b)
	for (;;)
	{
		frame.loop ();
		if (!b)
			break;
		// MG3_WT_HitButton(p, b, k);
		qc::MG3_WT_HitButton (Ent (p), Ent (b), k);
		// if(b.state != STATE_BOTTOM) opened++;
		if (E (b)->state != G->TRUE_)
		{
			opened = opened + 1.0f;
			// else dprint(sprintf("mg3wtest: button at %s (target %s) stayed shut to blow kind %g\n", vtos((b.absmin + b.absmax) * 0.5), b.target, k));
		}
		else
		{
			bi::vtos ((E (b)->absmin + E (b)->absmax) * 0.5f);
			bi::dprint (bi::sprintf (qstr::mg3wtest_button_at_s_target_s, F (OFS_RETURN), E (b)->target.bits (), k));
			// k = k == 4 ? 0 : k + 1;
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
		// b = find(b, classname, "func_axe_button");
		b = bi::find (Ent (b), fld::classname, qstr::func_axe_button).ofs ();
	}
	// }
	// dprint(sprintf("mg3wtest: %g of %g opened by blows (fist, Super Axe, thrown weapon, thrown prop, headbutt in turn)\n", opened, n));
	bi::dprint (bi::sprintf (qstr::mg3wtest_g_of_g_opened_by, opened, n));
	// VR_Test_Check(opened == n, "every one opens to a blow");
	qc::VR_Test_Check (float (opened == n), qstr::every_one_opens_to_a_blow);
	// VR_Test_VerdictPart("axe buttons");
	qc::VR_Test_VerdictPart (qstr::axe_buttons);
	// };
}

// vr_mg3_weapons_test.qc:321
Ent MG3_WT_NearestAxeButton (Ent p, float xClosed)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_WT_NearestAxeButton);
	float t1 = F (86274); // (read before written on a path: the VM's slot)
	float bestDist;
	int best, b;
	glm::vec3 mid;
	bool t0;
	// entity best = world;
	best = G->world.ofs ();
	// float bestDist = 999999;
	bestDist = 999999.0f;
	// entity b = find(world, classname, "func_axe_button");
	b = bi::find (G->world, fld::classname, qstr::func_axe_button).ofs ();
	// while(b)
	for (;;)
	{
		frame.loop ();
		if (!b)
			break;
		// vector mid = (b.absmin + b.absmax) * 0.5;
		mid = (E (b)->absmin + E (b)->absmax) * 0.5f;
		// if((!xClosed || b.state == STATE_BOTTOM) && vlen(mid - p.origin) < bestDist)
		t0 = !xClosed;
		if (!t0)
		{
			t1 = E (b)->state == G->TRUE_;
		}
		t0 = t0 || t1;
		if (t0)
		{
			t1 = qbi::vlen (mid - E (p)->origin) < bestDist;
		}
		if (t0 && t1)
		{
			// best = b;
			best = b;
			// bestDist = vlen(mid - p.origin);
			bestDist = qbi::vlen (mid - E (p)->origin);
		}
		// b = find(b, classname, "func_axe_button");
		b = bi::find (Ent (b), fld::classname, qstr::func_axe_button).ofs ();
	}
	// }
	// return best;
	return Ent (best);
}

// vr_mg3_weapons_test.qc:341
void MG3_WT_FaceAxeButton ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_WT_FaceAxeButton);
	int p, b;
	glm::vec3 mid, out, at;
	// entity p = VR_Player();
	p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	// entity b = MG3_WT_NearestAxeButton(p, TRUE);
	b = qc::MG3_WT_NearestAxeButton (Ent (p), G->TRUE_).ofs ();
	// if(!b) { dprint("mg3wtest: no closed axe button\n"); return; }
	if (!b)
	{
		bi::dprint (qstr::mg3wtest_no_closed_axe_button_nl);
		return;
	}
	// vector mid = (b.absmin + b.absmax) * 0.5;
	mid = (E (b)->absmin + E (b)->absmax) * 0.5f;
	// vector out = normalize(b.movedir) * -1;
	out = qbi::normalize (E (b)->movedir) * -1.0f;
	// out_z = 0;
	out.z = 0.0f;
	// out = normalize(out);
	out = qbi::normalize (out);
	// vector at = mid + out * 28 - '0 0 22';
	at = (mid + (out * 28.0f)) - glm::vec3 (0.0f, 0.0f, 22.0f);
	// setorigin(p, at);
	bi::setorigin (Ent (p), at);
	// p.angles = vectoangles(out * -1);
	Ent (p).set (&qfields::angles, bi::vectoangles (out * -1.0f));
	// p.v_angle = p.angles;
	Ent (p).set (&qfields::v_angle, E (p)->angles);
	// p.fixangle = TRUE;
	Ent (p).set (&qfields::fixangle, G->TRUE_);
	// p.velocity = '0 0 0';
	Ent (p).set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	// dprint(sprintf("mg3wtest: facing axe button at %s (target %s) at %v from %v, yaw %g\n", vtos((b.absmin + b.absmax) * 0.5), b.target, mid, at, p.angles_y));
	bi::vtos ((E (b)->absmin + E (b)->absmax) * 0.5f);
	bi::dprint (bi::sprintf (qstr::mg3wtest_facing_axe_button_at_s,
	                         F (OFS_RETURN),
	                         E (b)->target.bits (),
	                         mid,
	                         at,
	                         E (p)->angles.y));
	// };
}

// vr_mg3_weapons_test.qc:359
void MG3_WT_AxeButtonState ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_WT_AxeButtonState);
	int p, b;
	// entity p = VR_Player();
	p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	// entity b = MG3_WT_NearestAxeButton(p, FALSE);
	b = qc::MG3_WT_NearestAxeButton (Ent (p), G->cVR_OffHand).ofs ();
	// if(!b) return;
	if (!b)
	{
		return;
	}
	// dprint(sprintf("mg3wtest: nearest axe button at %s state %g (1 shut) health %g\n", vtos((b.absmin + b.absmax) * 0.5), b.state, b.health));
	bi::vtos ((E (b)->absmin + E (b)->absmax) * 0.5f);
	bi::dprint (bi::sprintf (qstr::mg3wtest_nearest_axe_button_at_s, F (OFS_RETURN), E (b)->state, E (b)->health));
	// };
}

// vr_mg3_weapons_test.qc:371
void MG3_WT_Laser ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_WT_Laser);
	float plain, lit, want, ternary, wantLit, ternary_77506, scale, i, t0;
	int p, oldself, bolt;
	glm::vec3 from, dir;
	// entity p = VR_Player();
	p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	// VR_Test_Begin("mg3wtest");
	qc::VR_Test_Begin (qstr::mg3wtest);
	// entity oldself = self;
	oldself = G->self.ofs ();
	// self = p;
	G->self = Ent (p);
	// float plain = VR_LaserBoltDamage(FALSE), lit = VR_LaserBoltDamage(TRUE);
	plain = qc::VR_LaserBoltDamage (game::self (), G->cVR_OffHand);
	lit = qc::VR_LaserBoltDamage (game::self (), G->TRUE_);
	// float want = MG3_Campaign() ? 15 : 18, wantLit = MG3_Campaign() ? 20 : 25;
	t0 = qc::MG3_Campaign () != 0.0f;
	if (QI (t0))
	{
		ternary = 15.0f;
	}
	else
	{
		ternary = 18.0f;
	}
	want = ternary;
	t0 = qc::MG3_Campaign () != 0.0f;
	if (QI (t0))
	{
		ternary_77506 = 20.0f;
	}
	else
	{
		ternary_77506 = 25.0f;
	}
	wantLit = ternary_77506;
	// float scale = cvar_hget(cvarh_vr_dmg_laser) / 18;
	scale = qbi::cvar_hget (G->cvarh_vr_dmg_laser) / 18.0f;
	// dprint(sprintf("mg3wtest: laser bolt %g, lit %g (campaign %g, Weapon Damage x%g)\n", plain, lit, cvar_hget(cvarh_vr_campaign), scale));
	F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_campaign);
	bi::dprint (bi::sprintf (qstr::mg3wtest_laser_bolt_g_lit_g, plain, lit, F (OFS_RETURN), scale));
	// VR_Test_Check(fabs(plain - want * scale) < 0.01 && fabs(lit - wantLit * scale) < 0.01,
	t0 = qbi::fabs (plain - (want * scale)) < 0.00999999978f && qbi::fabs (lit - (wantLit * scale)) < 0.00999999978f;
	// sprintf("a bolt %g, a lit one %g", want * scale, wantLit * scale));
	bi::sprintf (qstr::a_bolt_g_a_lit_one, want * scale, wantLit * scale);
	qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
	// makevectors(p.v_angle_y * '0 1 0');
	bi::makevectors (E (p)->v_angle.y * glm::vec3 (0.0f, 1.0f, 0.0f));
	// vector from = p.origin + v_forward * 28 + '0 0 16'; // (out of your box: a bolt starting in it strikes you)
	from = (E (p)->origin + (G->v_forward * 28.0f)) + glm::vec3 (0.0f, 0.0f, 16.0f);
	// makevectors(p.v_angle_y * '0 1 0' + '40 0 0');
	bi::makevectors ((E (p)->v_angle.y * glm::vec3 (0.0f, 1.0f, 0.0f)) + glm::vec3 (40.0f, 0.0f, 0.0f));
	// dprint(sprintf("mg3wtest: bolts at the floor ahead (yaw %g)\n", p.v_angle_y));
	bi::dprint (bi::sprintf (qstr::mg3wtest_bolts_at_the_floor_ahead, E (p)->v_angle.y));
	// mg3wt_bolts_bounced = vr_laser_bounces; // (the counts before: weapons.qc HIP_LaserTouch)
	G->mg3wt_bolts_bounced = G->vr_laser_bounces;
	// mg3wt_bolts_seen = vr_laser_stops;
	G->mg3wt_bolts_seen = G->vr_laser_stops;
	// vr_laser_bounce_ratio = 0;
	G->vr_laser_bounce_ratio = 0.0f;
	// for(float i = 0; i < 12; i++)
	i = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(i < 12.0f))
			break;
		// vector dir = normalize(v_forward + v_right * (i - 5.5) * 0.05);
		dir = qbi::normalize (G->v_forward + ((G->v_right * (i - 5.5f)) * 0.0500000007f));
		// entity bolt = HIP_LaunchLaser(from, dir, '0 0 0', 0);
		bolt = qc::HIP_LaunchLaser (game::self (), from, dir, glm::vec3 (0.0f, 0.0f, 0.0f), 0.0f).ofs ();
		// bolt.mg3wt_bolt = 1;
		Ent (bolt).set (&qfields::mg3wt_bolt, 1.0f);
		// }
		i = i + 1.0f;
	}
	// self = oldself;
	G->self = Ent (oldself);
	// mg3wt_step = 20;
	G->mg3wt_step = 20.0f;
	// mg3wt_next = time + 1; // (their bounces and stops counted by then)
	G->mg3wt_next = G->time + 1.0f;
	// };
}

// vr_mg3_weapons_test.qc:402
void MG3_WT_LaserStep ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_WT_LaserStep);
	float alive, bounces, stops;
	int e;
	// float alive = 0;
	alive = 0.0f;
	// entity e = find(world, classname, "hiplaser");
	e = bi::find (G->world, fld::classname, qstr::hiplaser).ofs ();
	// while(e)
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		// if(e.mg3wt_bolt)
		if (E (e)->mg3wt_bolt != 0.0f)
		{
			// alive++;
			alive = alive + 1.0f;
			// remove(e);
			bi::remove (Ent (e));
		}
		// e = find(e, classname, "hiplaser");
		e = bi::find (Ent (e), fld::classname, qstr::hiplaser).ofs ();
	}
	// }
	// float bounces = vr_laser_bounces - mg3wt_bolts_bounced, stops = vr_laser_stops - mg3wt_bolts_seen;
	bounces = G->vr_laser_bounces - G->mg3wt_bolts_bounced;
	stops = G->vr_laser_stops - G->mg3wt_bolts_seen;
	// bounces, vr_laser_bounce_ratio, stops, alive));
	bi::dprint (bi::sprintf (qstr::mg3wtest_of_12_bolts_g_bounces, bounces, G->vr_laser_bounce_ratio, stops, alive));
	// VR_Test_Check(bounces >= 1 && vr_laser_bounce_ratio == 0.9, "bolts bounce off the floor, keeping 0.9 of their damage");
	qc::VR_Test_Check (float (float (bounces >= 1.0f) && float (G->vr_laser_bounce_ratio == 0.899999976f)),
	                   qstr::bolts_bounce_off_the_floor_keeping);
	// VR_Test_Check(stops >= 1, "bolts stop (the one in seven, the third touch, or what they hit)");
	qc::VR_Test_Check (float (stops >= 1.0f), qstr::bolts_stop_the_one_in_seven);
	// VR_Test_VerdictPart("laser");
	qc::VR_Test_VerdictPart (qstr::laser);
	// mg3wt_step = 0;
	G->mg3wt_step = 0.0f;
	// };
}

// vr_mg3_weapons_test.qc:425
void MG3_WT_LaserPickup ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_WT_LaserPickup);
	float t1 = F (77507); // (read before written on a path: the VM's slot)
	float bestDist, oldCatching, t2;
	int p, best, e, oldself, oldother, t0;
	// entity p = VR_Player();
	p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	// VR_Test_Begin("mg3wtest");
	qc::VR_Test_Begin (qstr::mg3wtest);
	// entity best = world;
	best = G->world.ofs ();
	// float bestDist = 999999;
	bestDist = 999999.0f;
	// entity e = find(world, classname, "weapon_laser_gun");
	e = bi::find (G->world, fld::classname, qstr::weapon_laser_gun).ofs ();
	// while(e)
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		// if(e.model != string_null && vlen(e.origin - p.origin) < bestDist) { best = e; bestDist = vlen(e.origin - p.origin); }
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
		// e = find(e, classname, "weapon_laser_gun");
		e = bi::find (Ent (e), fld::classname, qstr::weapon_laser_gun).ofs ();
	}
	// }
	// VR_Test_Check(best != world, sprintf("a weapon_laser_gun in %s", mapname));
	t0 = QI (best != G->world.ofs ());
	bi::sprintf (qstr::a_weapon_laser_gun_in_s, G->mapname);
	qc::VR_Test_Check (QF (t0), Str (QI (F (OFS_RETURN))));
	// if(!best) return;
	if (!best)
	{
		return;
	}
	// dprint(sprintf("mg3wtest: laser pickup %s (Hipnotic %g), its model %s; v_laserg %g lasrspik %g\n", vtos(best.origin),
	// VR_Pack_Hipnotic(), best.model, fileexists("progs/v_laserg.mdl"), fileexists("progs/lasrspik.mdl")));
	t0 = QI (bi::vtos (E (best)->origin).bits ());
	t1 = qc::VR_Pack_Hipnotic ();
	t2 = bi::fileexists (qstr::progs_v_laserg_mdl);
	bi::fileexists (qstr::progs_lasrspik_mdl);
	bi::dprint (bi::sprintf (qstr::mg3wtest_laser_pickup_s_hipnotic_g, t0, t1, E (best)->model.bits (), t2, F (OFS_RETURN)));
	// entity oldself = self, oldother = other;
	oldself = G->self.ofs ();
	oldother = G->other.ofs ();
	// self = p;
	G->self = Ent (p);
	// VRGiveEntWeapon(p, cVR_MainHand, WID_FIST, 0, 0);
	qc::VRGiveEntWeapon (Ent (p), G->TRUE_, 0.0f, 0.0f, 0.0f);
	// W_SetCurrentAmmoFor(cVR_MainHand);
	qc::W_SetCurrentAmmoFor (game::self (), G->TRUE_);
	// self = oldself;
	G->self = Ent (oldself);
	// setorigin(p, best.origin + '0 0 24');
	bi::setorigin (Ent (p), E (best)->origin + glm::vec3 (0.0f, 0.0f, 24.0f));
	// p.touchinghand = cVR_MainHand;
	Ent (p).set (&qfields::touchinghand, G->TRUE_);
	// best.handtouch_hand = cVR_MainHand;
	Ent (best).set (&qfields::handtouch_hand, G->TRUE_);
	// best.handtouch_ent = p;
	Ent (best).set (&qfields::handtouch_ent, Ent (p));
	// other = p;
	G->other = Ent (p);
	// self = best;
	G->self = Ent (best);
	// float oldCatching = forcegrabCatching;
	oldCatching = G->forcegrabCatching;
	// forcegrabCatching = TRUE;
	G->forcegrabCatching = G->TRUE_;
	// best.handtouch();
	QCALLD (E (best)->handtouch);
	// forcegrabCatching = oldCatching;
	G->forcegrabCatching = oldCatching;
	// self = oldself;
	G->self = Ent (oldself);
	// other = oldother;
	G->other = Ent (oldother);
	// dprint(sprintf("mg3wtest: hand %g model %s cells %g\n", p.weapon, p.weaponmodel, p.ammo_cells));
	bi::dprint (
	    bi::sprintf (qstr::mg3wtest_hand_g_model_s_cells, E (p)->weapon, E (p)->weaponmodel.bits (), E (p)->ammo_cells));
	// VR_Test_Check(p.weapon == WID_LASER_CANNON && p.weaponmodel == "progs/v_laserg.mdl", "taken: the laser cannon in the main hand");
	t0 = QI (E (p)->weapon == 12.0f);
	if (t0)
	{
		t1 = QCPP_SEQ (E (p)->weaponmodel, qstr::progs_v_laserg_mdl);
	}
	qc::VR_Test_Check (float (QF (t0) && t1), qstr::taken_the_laser_cannon_in_the);
	// VR_Test_VerdictPart("laser pickup");
	qc::VR_Test_VerdictPart (qstr::laser_pickup);
	// };
}

// vr_mg3_weapons_test.qc:464
void MG3_WT_BloodyReport ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_WT_BloodyReport);
	float t0;
	int p;
	// entity p = VR_Player();
	p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	// MG3_BloodyBits(), parm56, serverflags, MG3_BloodyShotgunRefire(0.5), p.ammo_shells, p.weapon, p.weapon2));
	t0 = qc::MG3_BloodyBits ();
	F (OFS_RETURN) = qc::MG3_BloodyShotgunRefire (0.5f);
	bi::dprint (bi::sprintf (qstr::mg3wtest_bloody_bits_g_parm56_g,
	                         t0,
	                         G->parm56,
	                         G->serverflags,
	                         F (OFS_RETURN),
	                         E (p)->ammo_shells,
	                         E (p)->weapon,
	                         E (p)->weapon2));
	// };
}

// vr_mg3_weapons_test.qc:471
Ent MG3_WT_NextBloody ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_WT_NextBloody);
	float t0, t1;
	int t2 = I (86275); // (read before written on a path: the VM's slot)
	int e;
	// entity e = nextent(world);
	e = bi::nextent (G->world).ofs ();
	// while(e)
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		// if(e.vr_bloody_bit && e.model != string_null && (e.classname == "weapon_shotgun" || e.classname == "weapon_supershotgun"))
		t0 = E (e)->vr_bloody_bit;
		t1 = t0 != 0.0f;
		if (QI (t1))
		{
			t1 = QCPP_SNE (E (e)->model, G->string_null);
		}
		t0 = t0 && t1;
		if (QI (t0))
		{
			t1 = QCPP_SEQ (E (e)->classname, qstr::weapon_shotgun);
			if (!QI (t1))
			{
				t2 = QI (QCPP_SEQ (E (e)->classname, qstr::weapon_supershotgun));
			}
			t1 = t1 || QF (t2);
		}
		if (t0 && t1)
		{
			// return e;
			return Ent (e);
		}
		// e = nextent(e);
		e = bi::nextent (Ent (e)).ofs ();
	}
	// }
	// return world;
	return G->world;
}

// vr_mg3_weapons_test.qc:485
void MG3_WT_BloodyTake ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_WT_BloodyTake);
	float t1 = F (77511); // (read before written on a path: the VM's slot)
	float taken, bit, wid, shells, bits, oldCatching, clip, t0;
	int p, it, oldself, oldother;
	// entity p = VR_Player();
	p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	// VR_Test_Begin("mg3wtest");
	qc::VR_Test_Begin (qstr::mg3wtest);
	// float taken = 0;
	taken = 0.0f;
	// entity it = MG3_WT_NextBloody();
	it = qc::MG3_WT_NextBloody ().ofs ();
	// while(it && taken < 4)
	for (;;)
	{
		frame.loop ();
		if (!(QF (it) && (taken < 4.0f)))
			break;
		// float bit = it.vr_bloody_bit, wid = it.weapon, shells = p.ammo_shells, bits = MG3_BloodyBits();
		bit = E (it)->vr_bloody_bit;
		wid = E (it)->weapon;
		shells = E (p)->ammo_shells;
		bits = qc::MG3_BloodyBits ();
		// entity oldself = self, oldother = other;
		oldself = G->self.ofs ();
		oldother = G->other.ofs ();
		// self = p;
		G->self = Ent (p);
		// VRGiveEntWeapon(p, cVR_MainHand, WID_FIST, 0, 0);
		qc::VRGiveEntWeapon (Ent (p), G->TRUE_, 0.0f, 0.0f, 0.0f);
		// W_SetCurrentAmmoFor(cVR_MainHand);
		qc::W_SetCurrentAmmoFor (game::self (), G->TRUE_);
		// self = oldself;
		G->self = Ent (oldself);
		// p.touchinghand = cVR_MainHand;
		Ent (p).set (&qfields::touchinghand, G->TRUE_);
		// it.handtouch_hand = cVR_MainHand;
		Ent (it).set (&qfields::handtouch_hand, G->TRUE_);
		// it.handtouch_ent = p;
		Ent (it).set (&qfields::handtouch_ent, Ent (p));
		// other = p;
		G->other = Ent (p);
		// self = it;
		G->self = Ent (it);
		// float oldCatching = forcegrabCatching;
		oldCatching = G->forcegrabCatching;
		// forcegrabCatching = TRUE;
		G->forcegrabCatching = G->TRUE_;
		// it.handtouch();
		QCALLD (E (it)->handtouch);
		// forcegrabCatching = oldCatching;
		G->forcegrabCatching = oldCatching;
		// self = oldself;
		G->self = Ent (oldself);
		// other = oldother;
		G->other = Ent (oldother);
		// float clip = p.weaponclipsize;
		clip = E (p)->weaponclipsize;
		// MG3_BloodyBits(), shells, p.ammo_shells, clip));
		F (OFS_RETURN) = qc::MG3_BloodyBits ();
		bi::dprint (bi::sprintf (qstr::mg3wtest_took_s_hand_g_bits,
		                         E (it)->netname.bits (),
		                         E (p)->weapon,
		                         bits,
		                         F (OFS_RETURN),
		                         shells,
		                         E (p)->ammo_shells,
		                         clip));
		// VR_Test_Check(p.weapon == wid && (MG3_BloodyBits() & bit) && it.model == string_null, sprintf("%s taken: its bit set", it.netname));
		t0 = E (p)->weapon == wid;
		if (QI (t0))
		{
			t1 = (float)((int)qc::MG3_BloodyBits () & (int)bit);
		}
		t0 = (t0 && t1) && QCPP_SEQ (E (it)->model, G->string_null);
		bi::sprintf (qstr::s_taken_its_bit_set, E (it)->netname.bits ());
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// VR_Test_Check(p.ammo_shells + clip >= min(shells + 30, VR_MaxAmmo(p, AID_SHELLS)) - 0.5, "30 shells (to the cap)");
		t0 = E (p)->ammo_shells + clip;
		t1 = shells + 30.0f;
		F (OFS_RETURN) = qc::VR_MaxAmmo (Ent (p), G->TRUE_);
		t1 = qbi::min_ (t1, F (OFS_RETURN)) - 0.5f;
		qc::VR_Test_Check (float (t0 >= t1), qstr::n30_shells_to_the_cap);
		// taken++;
		taken = taken + 1.0f;
		// it = MG3_WT_NextBloody();
		it = qc::MG3_WT_NextBloody ().ofs ();
	}
	// }
	// VR_Test_Check(taken > 0, sprintf("bloody shotguns taken: %g", taken));
	t0 = taken > 0.0f;
	bi::sprintf (qstr::bloody_shotguns_taken_g, taken);
	qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
	// MG3_WT_BloodyReport();
	qc::MG3_WT_BloodyReport ();
	// VR_Test_Check(!(MG3_BloodyBits() & MG3_BLOODY_SG) || MG3_BloodyShotgunRefire(0.5) == 0.28, "the bloody shotgun refires in 0.28 s");
	F (OFS_RETURN) = qc::MG3_BloodyBits ();
	t0 = !(float)((int)F (OFS_RETURN) & (int)G->TRUE_);
	if (!QI (t0))
	{
		t1 = qc::MG3_BloodyShotgunRefire (0.5f) == 0.280000001f;
	}
	qc::VR_Test_Check (float (t0 || t1), qstr::the_bloody_shotgun_refires_in_0);
	// VR_Test_VerdictPart("bloody");
	qc::VR_Test_VerdictPart (qstr::bloody);
	// };
}

// vr_mg3_weapons_test.qc:530
float MG3_WT_TestBolts ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_WT_TestBolts);
	float n;
	int e;
	// float n = 0;
	n = 0.0f;
	// entity e = find(world, classname, "hiplaser");
	e = bi::find (G->world, fld::classname, qstr::hiplaser).ofs ();
	// while(e)
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		// if(e.mg3wt_bolt == 2) n++;
		if (E (e)->mg3wt_bolt == 2.0f)
		{
			n = n + 1.0f;
		}
		// e = find(e, classname, "hiplaser");
		e = bi::find (Ent (e), fld::classname, qstr::hiplaser).ofs ();
	}
	// }
	// return n;
	return n;
}

// vr_mg3_weapons_test.qc:542
void MG3_WT_TestBolt (glm::vec3 xFrom, glm::vec3 xDir)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_WT_TestBolt);
	int p, bolt;
	// entity p = VR_Player();
	p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	// entity oldself = self;
	// self = p;
	const SelfScope selfScope {Ent (p)};
	// entity bolt = HIP_LaunchLaser(xFrom, xDir, '0 0 0', 0);
	bolt = qc::HIP_LaunchLaser (game::self (), xFrom, xDir, glm::vec3 (0.0f, 0.0f, 0.0f), 0.0f).ofs ();
	// bolt.mg3wt_bolt = 2;
	Ent (bolt).set (&qfields::mg3wt_bolt, 2.0f);
	// self = oldself;
	// };
}

// vr_mg3_weapons_test.qc:552
void MG3_WT_LaserBlood ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_WT_LaserBlood);
	float i, t0;
	int p;
	glm::vec3 from;
	// entity p = VR_Player();
	p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	// VR_Test_Begin("mg3wtest");
	qc::VR_Test_Begin (qstr::mg3wtest);
	// VR_Test_Check(world.health == 0, sprintf("the world has no health (%g; the map's worldspawn key ignored)", world.health));
	t0 = E (G->world)->health == 0.0f;
	bi::sprintf (qstr::the_world_has_no_health_g, E (G->world)->health);
	qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
	// makevectors(p.v_angle_y * '0 1 0');
	bi::makevectors (E (p)->v_angle.y * glm::vec3 (0.0f, 1.0f, 0.0f));
	// vector from = p.origin + v_forward * 28 + '0 0 16';
	from = (E (p)->origin + (G->v_forward * 28.0f)) + glm::vec3 (0.0f, 0.0f, 16.0f);
	// makevectors(p.v_angle_y * '0 1 0' + '40 0 0');
	bi::makevectors ((E (p)->v_angle.y * glm::vec3 (0.0f, 1.0f, 0.0f)) + glm::vec3 (40.0f, 0.0f, 0.0f));
	// mg3wt_blood0 = vr_blood_sent;
	G->mg3wt_blood0 = G->vr_blood_sent;
	// for(float i = 0; i < 12; i++)
	i = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(i < 12.0f))
			break;
		// MG3_WT_TestBolt(from, normalize(v_forward + v_right * (i - 5.5) * 0.05));
		qc::MG3_WT_TestBolt (from, qbi::normalize (G->v_forward + ((G->v_right * (i - 5.5f)) * 0.0500000007f)));
		// }
		i = i + 1.0f;
	}
	// mg3wt_step = 40;
	G->mg3wt_step = 40.0f;
	// mg3wt_next = time + 6;
	G->mg3wt_next = G->time + 6.0f;
	// };
}

// vr_mg3_weapons_test.qc:569
void MG3_WT_LaserBloodStep ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_WT_LaserBloodStep);
	float floorBlood, bodyBlood, t0, t1;
	int p, os;
	glm::vec3 from;
	// if(MG3_WT_TestBolts() > 0 && time < mg3wt_next) return;
	t0 = qc::MG3_WT_TestBolts () > 0.0f;
	t1 = G->time < G->mg3wt_next;
	if (t0 && t1)
	{
		return;
	}
	// entity p = VR_Player();
	p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	// if(mg3wt_step == 40)
	if (G->mg3wt_step == 40.0f)
	{
		// VR_Test_Check(time < mg3wt_next, "the floor's bolts done (stopped or gone)");
		qc::VR_Test_Check (float (G->time < G->mg3wt_next), qstr::the_floor_s_bolts_done_stopped);
		// float floorBlood = vr_blood_sent - mg3wt_blood0;
		floorBlood = G->vr_blood_sent - G->mg3wt_blood0;
		// VR_Test_Check(floorBlood == 0, sprintf("bolts on the floor and walls bleed nothing (%g blood)", floorBlood));
		t0 = floorBlood == 0.0f;
		bi::sprintf (qstr::bolts_on_the_floor_and_walls, floorBlood);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// makevectors(p.v_angle_y * '0 1 0');
		bi::makevectors (E (p)->v_angle.y * glm::vec3 (0.0f, 1.0f, 0.0f));
		// entity os = self;
		os = G->self.ofs ();
		// mg3wt_target = spawn();
		G->mg3wt_target = Ent (bi::spawn ().ofs ());
		// self = mg3wt_target;
		G->self = G->mg3wt_target;
		// mg3wt_target.classname = "monster_army";
		G->mg3wt_target.set (&qfields::classname, qstr::monster_army);
		// setorigin(mg3wt_target, p.origin + v_forward * 128 + '0 0 8');
		bi::setorigin (G->mg3wt_target, (E (p)->origin + (G->v_forward * 128.0f)) + glm::vec3 (0.0f, 0.0f, 8.0f));
		// monster_army();
		qc::monster_army ();
		// self = os;
		G->self = Ent (os);
		// mg3wt_target.health = 1000;
		G->mg3wt_target.set (&qfields::health, 1000.0f);
		// vector from = p.origin + v_forward * 28 + '0 0 16';
		from = (E (p)->origin + (G->v_forward * 28.0f)) + glm::vec3 (0.0f, 0.0f, 16.0f);
		// mg3wt_blood0 = vr_blood_sent;
		G->mg3wt_blood0 = G->vr_blood_sent;
		// MG3_WT_TestBolt(from, normalize(mg3wt_target.origin - from));
		QSETV (OFS_RETURN, qbi::normalize (E (G->mg3wt_target)->origin - from));
		qc::MG3_WT_TestBolt (from, QV (OFS_RETURN));
		// mg3wt_step = 41;
		G->mg3wt_step = 41.0f;
		// mg3wt_next = time + 6;
		G->mg3wt_next = G->time + 6.0f;
		// return;
		return;
	}
	// VR_Test_Check(time < mg3wt_next, "the soldier's bolt done");
	qc::VR_Test_Check (float (G->time < G->mg3wt_next), qstr::the_soldier_s_bolt_done);
	// float bodyBlood = vr_blood_sent - mg3wt_blood0;
	bodyBlood = G->vr_blood_sent - G->mg3wt_blood0;
	// VR_Test_Check(bodyBlood > 0 && mg3wt_target.health < 1000,
	t0 = bodyBlood > 0.0f && E (G->mg3wt_target)->health < 1000.0f;
	// sprintf("a bolt on a soldier bleeds it (%g blood, health 1000 -> %g)", bodyBlood, mg3wt_target.health));
	bi::sprintf (qstr::a_bolt_on_a_soldier_bleeds, bodyBlood, E (G->mg3wt_target)->health);
	qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
	// remove(mg3wt_target);
	bi::remove (G->mg3wt_target);
	// mg3wt_step = 0;
	G->mg3wt_step = 0.0f;
	// VR_Test_VerdictPart("laserblood");
	qc::VR_Test_VerdictPart (qstr::laserblood);
	// };
}

// vr_mg3_weapons_test.qc:603
void MG3_WeaponsTestFrame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_WeaponsTestFrame);
	float request, t0;
	int os1, oo1, oa1, os3, oo3, oa3, os, oo, oldself, oldother, oldact, p13, os13;
	glm::vec3 v0;
	bool t1;
	// if(mg3wt_step == 40 || mg3wt_step == 41)
	if ((G->mg3wt_step == 40.0f) || (G->mg3wt_step == 41.0f))
	{
		// MG3_WT_LaserBloodStep();
		qc::MG3_WT_LaserBloodStep ();
		// return;
		return;
	}
	// if(mg3wt_step == 10 && time >= mg3wt_next)
	if ((G->mg3wt_step == 10.0f) && (G->time >= G->mg3wt_next))
	{
		// entity os1 = self, oo1 = other, oa1 = activator;
		os1 = G->self.ofs ();
		oo1 = G->other.ofs ();
		oa1 = G->activator.ofs ();
		// mg3wt_step = 0;
		G->mg3wt_step = 0.0f;
		// MG3_WT_Pickup(); // (request 3: its pickup settled first)
		qc::MG3_WT_Pickup ();
		// self = os1; other = oo1; activator = oa1;
		G->self = Ent (os1);
		G->other = Ent (oo1);
		G->activator = Ent (oa1);
	}
	// if(mg3wt_step == 20 && time >= mg3wt_next)
	if ((G->mg3wt_step == 20.0f) && (G->time >= G->mg3wt_next))
	{
		// MG3_WT_LaserStep();
		qc::MG3_WT_LaserStep ();
	}
	// if(mg3wt_step == 30 && time >= mg3wt_next)
	if ((G->mg3wt_step == 30.0f) && (G->time >= G->mg3wt_next))
	{
		// entity os3 = self, oo3 = other, oa3 = activator;
		os3 = G->self.ofs ();
		oo3 = G->other.ofs ();
		oa3 = G->activator.ofs ();
		// mg3wt_step = 0;
		G->mg3wt_step = 0.0f;
		// MG3_WT_BloodyTake(); // (request 13: the pickups settled first)
		qc::MG3_WT_BloodyTake ();
		// self = os3; other = oo3; activator = oa3;
		G->self = Ent (os3);
		G->other = Ent (oo3);
		G->activator = Ent (oa3);
	}
	// if(mg3wt_step && time >= mg3wt_next)
	if (G->mg3wt_step && (G->time >= G->mg3wt_next))
	{
		// entity os = self, oo = other;
		os = G->self.ofs ();
		oo = G->other.ofs ();
		// MG3_WT_BurstStep();
		qc::MG3_WT_BurstStep ();
		// self = os; other = oo;
		G->self = Ent (os);
		G->other = Ent (oo);
	}
	// float request = cvar_hget(cvarh_vr_mg3_wtest);
	request = qbi::cvar_hget (G->cvarh_vr_mg3_wtest);
	// if(!request) return;
	if (!QI (request))
	{
		return;
	}
	// cvar_set("vr_mg3_wtest", "0");
	bi::cvar_set (qstr::vr_mg3_wtest, qstr::n0);
	// if(!VR_Player()) return;
	t0 = bi::find (G->world, fld::classname, qstr::player).bits ();
	if (!QI (t0))
	{
		return;
	}
	// if(request != 1 && request < 6 && !VR_Pack_WeaponAvailable(WID_SUPERAXE))
	t1 = request < 6.0f;
	t0 = (request != 1.0f) && t1;
	if (QI (t0))
	{
		t1 = !qc::VR_Pack_WeaponAvailable (18.0f);
	}
	if (t0 && t1)
	{
		// dprint("mg3wtest: the Dawn of the Machine data is not there (no Super Axe)\n");
		bi::dprint (qstr::mg3wtest_the_dawn_of_the_machine);
		// return;
		return;
	}
	// entity oldself = self, oldother = other, oldact = activator;
	oldself = G->self.ofs ();
	oldother = G->other.ofs ();
	oldact = G->activator.ofs ();
	// if(request == 1) MG3_WT_Report();
	switch (qcpp_case (request))
	{
		case 1:
			qc::MG3_WT_Report ();
			// else if(request == 2) { mg3wt_step = 1; mg3wt_next = time; }
			break;
		case 2:
			G->mg3wt_step = 1.0f;
			G->mg3wt_next = G->time;
			// else if(request == 3) { MG3_SuperAxe_SpawnAhead(VR_Player(), 48); mg3wt_step = 10; mg3wt_next = time + 0.5; }
			break;
		case 3:
			qc::MG3_SuperAxe_SpawnAhead (Ent (QI (bi::find (G->world, fld::classname, qstr::player).bits ())), 48.0f);
			G->mg3wt_step = 10.0f;
			G->mg3wt_next = G->time + 0.5f;
			// else if(request == 4) MG3_WT_Map2();
			break;
		case 4:
			qc::MG3_WT_Map2 ();
			// else if(request == 5) MG3_WT_Holster();
			break;
		case 5:
			qc::MG3_WT_Holster ();
			// else if(request == 6) MG3_WT_AxeButtons();
			break;
		case 6:
			qc::MG3_WT_AxeButtons ();
			// else if(request == 7) MG3_WT_FaceAxeButton();
			break;
		case 7:
			qc::MG3_WT_FaceAxeButton ();
			// else if(request == 8) MG3_WT_AxeButtonState();
			break;
		case 8:
			qc::MG3_WT_AxeButtonState ();
			// else if(request == 9) MG3_WT_Laser();
			break;
		case 9:
			qc::MG3_WT_Laser ();
			// else if(request == 10) MG3_WT_LaserPickup();
			break;
		case 10:
			qc::MG3_WT_LaserPickup ();
			// else if(request == 11) { MG3_SetBloodyBits(MG3_BLOODY_SG | MG3_BLOODY_SSG); MG3_WT_BloodyReport(); }
			break;
		case 11:
			qc::MG3_SetBloodyBits (3.0f);
			qc::MG3_WT_BloodyReport ();
			// else if(request == 12) MG3_WT_BloodyReport();
			break;
		case 12:
			qc::MG3_WT_BloodyReport ();
			// else if(request == 13)
			break;
		case 13:
			// if(!MG3_WT_NextBloody())
			t0 = qc::MG3_WT_NextBloody ().bits ();
			if (!QI (t0))
			{
				// entity p13 = VR_Player();
				p13 = bi::find (G->world, fld::classname, qstr::player).ofs ();
				// makevectors(p13.v_angle_y * '0 1 0');
				bi::makevectors (E (p13)->v_angle.y * glm::vec3 (0.0f, 1.0f, 0.0f));
				// entity os13 = self;
				os13 = G->self.ofs ();
				// self = spawn(); setorigin(self, p13.origin + v_forward * 48 + v_right * 24); weapon_bloody_sg();
				G->self = Ent (bi::spawn ().ofs ());
				v0 = E (p13)->origin + (G->v_forward * 48.0f);
				bi::setorigin (G->self, v0 + (G->v_right * 24.0f));
				qc::weapon_bloody_sg (game::self ());
				// self = spawn(); setorigin(self, p13.origin + v_forward * 48 - v_right * 24); weapon_bloody_ssg();
				G->self = Ent (bi::spawn ().ofs ());
				v0 = E (p13)->origin + (G->v_forward * 48.0f);
				bi::setorigin (G->self, v0 - (G->v_right * 24.0f));
				qc::weapon_bloody_ssg (game::self ());
				// self = os13;
				G->self = Ent (os13);
				// dprint("mg3wtest: two bloody shotguns spawned ahead\n");
				bi::dprint (qstr::mg3wtest_two_bloody_shotguns_spawned);
			}
			// mg3wt_step = 30; mg3wt_next = time + 0.7;
			G->mg3wt_step = 30.0f;
			G->mg3wt_next = G->time + 0.699999988f;
			// else if(request == 14) { serverflags = serverflags | MG3_SF_BN_NEWGAME; MG3_WT_BloodyReport(); }
			break;
		case 14:
			G->serverflags = (float)((int)G->serverflags | (int)G->QVR_VRBITS0_MAINHAND_RELOADING_);
			qc::MG3_WT_BloodyReport ();
			// else if(request == 15) { MG3_SetBloodyBits(0); MG3_WT_BloodyReport(); }
			break;
		case 15:
			qc::MG3_SetBloodyBits (0.0f);
			qc::MG3_WT_BloodyReport ();
			// else if(request == 16) MG3_WT_LaserBlood();
			break;
		case 16:
			qc::MG3_WT_LaserBlood ();
			break;
	}
	// self = oldself; other = oldother; activator = oldact;
	G->self = Ent (oldself);
	G->other = Ent (oldother);
	G->activator = Ent (oldact);
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void MG3_WT_Spawn ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::MG3_WT_Spawn (Ent (I (OFS_PARM0)), F (OFS_PARM1), F (OFS_PARM2), F (OFS_PARM3)).ofs ();
}
void MG3_WT_Strike ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::MG3_WT_Strike (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)));
}
void MG3_WT_Report ()
{
	float* const qg = qcvm->globals;
	qc::MG3_WT_Report ();
	QCPP_DONEG ();
}
void MG3_WT_GiveMain ()
{
	float* const qg = qcvm->globals;
	qc::MG3_WT_GiveMain (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void MG3_WT_BurstStep ()
{
	float* const qg = qcvm->globals;
	qc::MG3_WT_BurstStep ();
	QCPP_DONEG ();
}
void MG3_WT_Pickup ()
{
	float* const qg = qcvm->globals;
	qc::MG3_WT_Pickup ();
	QCPP_DONEG ();
}
void MG3_WT_Map2 ()
{
	float* const qg = qcvm->globals;
	qc::MG3_WT_Map2 ();
	QCPP_DONEG ();
}
void MG3_WT_Holster ()
{
	float* const qg = qcvm->globals;
	qc::MG3_WT_Holster ();
	QCPP_DONEG ();
}
void MG3_WT_HitButton ()
{
	float* const qg = qcvm->globals;
	qc::MG3_WT_HitButton (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), F (OFS_PARM2));
	QCPP_DONEG ();
}
void MG3_WT_AxeButtons ()
{
	float* const qg = qcvm->globals;
	qc::MG3_WT_AxeButtons ();
	QCPP_DONEG ();
}
void MG3_WT_NearestAxeButton ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::MG3_WT_NearestAxeButton (Ent (I (OFS_PARM0)), F (OFS_PARM1)).ofs ();
}
void MG3_WT_FaceAxeButton ()
{
	float* const qg = qcvm->globals;
	qc::MG3_WT_FaceAxeButton ();
	QCPP_DONEG ();
}
void MG3_WT_AxeButtonState ()
{
	float* const qg = qcvm->globals;
	qc::MG3_WT_AxeButtonState ();
	QCPP_DONEG ();
}
void MG3_WT_Laser ()
{
	float* const qg = qcvm->globals;
	qc::MG3_WT_Laser ();
	QCPP_DONEG ();
}
void MG3_WT_LaserStep ()
{
	float* const qg = qcvm->globals;
	qc::MG3_WT_LaserStep ();
	QCPP_DONEG ();
}
void MG3_WT_LaserPickup ()
{
	float* const qg = qcvm->globals;
	qc::MG3_WT_LaserPickup ();
	QCPP_DONEG ();
}
void MG3_WT_BloodyReport ()
{
	float* const qg = qcvm->globals;
	qc::MG3_WT_BloodyReport ();
	QCPP_DONEG ();
}
void MG3_WT_NextBloody ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::MG3_WT_NextBloody ().ofs ();
}
void MG3_WT_BloodyTake ()
{
	float* const qg = qcvm->globals;
	qc::MG3_WT_BloodyTake ();
	QCPP_DONEG ();
}
void MG3_WT_TestBolts ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::MG3_WT_TestBolts ();
}
void MG3_WT_TestBolt ()
{
	float* const qg = qcvm->globals;
	qc::MG3_WT_TestBolt (QV (OFS_PARM0), QV (OFS_PARM1));
	QCPP_DONEG ();
}
void MG3_WT_LaserBlood ()
{
	float* const qg = qcvm->globals;
	qc::MG3_WT_LaserBlood ();
	QCPP_DONEG ();
}
void MG3_WT_LaserBloodStep ()
{
	float* const qg = qcvm->globals;
	qc::MG3_WT_LaserBloodStep ();
	QCPP_DONEG ();
}
void MG3_WeaponsTestFrame ()
{
	float* const qg = qcvm->globals;
	qc::MG3_WeaponsTestFrame ();
	QCPP_DONEG ();
}
} // namespace qct

#endif // QVR_TESTS
