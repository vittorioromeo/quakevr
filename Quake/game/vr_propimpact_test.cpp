// vr_propimpact_test.cpp -- the game code of QuakeC's vr_propimpact_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/vr.h"
#include "decls/ad_ai.h"
#include "decls/base.h"
#include "decls/combat.h"
#include "decls/honey.h"
#include "decls/orig_mon_ogre.h"
#include "decls/orig_mon_soldier.h"
#include "decls/vr_ad.h"
#include "decls/vr_carry.h"
#include "decls/vr_melee.h"
#include "decls/vr_reload.h"
#include "decls/vr_util.h"
#include "decls/vr_wpnholster.h"
#include "decls/weapons.h"
#include "gview/vr_propimpact_test.h"
#include "game_fields.h"
#include "game_ent.h"
#include "vr/vr_weapon_ids.h"
#include <glm/common.hpp>

#ifdef QVR_TESTS

namespace
{
namespace fld
{
constexpr int classname = 28;
constexpr int angles_y = 20;
} // namespace fld
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_PropImp_StandInDie = 19806;
constexpr int VR_PropImp_Broken = 19807;
constexpr int VR_PropImp_Spawn = 19808;
constexpr int VR_PropImp_Name = 19809;
constexpr int VR_PropImp_Done = 19810;
constexpr int VR_PropImp_Blow = 19811;
constexpr int VR_PropImp_Touch = 19812;
constexpr int VR_PropImp_FindWall = 19813;
constexpr int VR_PropImp_Smash = 19814;
constexpr int VR_PropImp_Thrown = 19815;
constexpr int VR_PropImp_ADStandIn = 19816;
constexpr int VR_PropImp_ThrowMult = 19817;
constexpr int VR_PropImp_Run = 19818;
constexpr int VR_PropImp_LightName = 19819;
constexpr int VR_PropImp_LightMake = 19820;
constexpr int VR_PropImp_LightStep = 19821;
constexpr int VR_PropImp_BlastStep = 19822;
constexpr int VR_PropImp_FtSpeed = 19823;
constexpr int VR_PropImp_FtClear = 19824;
constexpr int VR_PropImp_FtStep = 19825;
constexpr int VR_PropImp_FhSpeed = 19826;
constexpr int VR_PropImp_FhFlail = 19827;
constexpr int VR_PropImp_FhRemake = 19828;
constexpr int VR_PropImp_FhClear = 19829;
constexpr int VR_PropImp_FhStep = 19830;
constexpr int VR_PropImp_MtClear = 19831;
constexpr int VR_PropImp_MtStep = 19832;
constexpr int VR_GT_PropName = 19833;
constexpr int VR_GT_PropMass = 19834;
constexpr int VR_GT_WeaponName = 19835;
constexpr int VR_GT_WeaponDamage = 19836;
constexpr int VR_GT_Row = 19837;
constexpr int VR_GT_MakeProp = 19838;
constexpr int VR_GT_Clear = 19839;
constexpr int VR_GT_Deliver = 19840;
constexpr int VR_GT_Step = 19841;
constexpr int VR_PropImp_HpClear = 19842;
constexpr int VR_PropImp_HpXyz = 19843;
constexpr int VR_PropImp_HpStep = 19844;
constexpr int VR_PropImp_TestFrame = 19845;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm a_counter_hardest_at_the_head {71179}; // "a counter, hardest at the head"
constexpr game::StrImm a_fist_s_axe_s_or {71187}; // "a fist's, axe's or crowbar's blow to the body never gibs ..."
constexpr game::StrImm a_grunt {71165}; // "a grunt"
constexpr game::StrImm ad_s {71142}; // "AD's"
constexpr game::StrImm ad_s_plasma_20 {71143}; // "AD's plasma (20)"
constexpr game::StrImm alive {56219}; // "alive"
constexpr game::StrImm an_ordinary_throw_fall_or_fling {71186}; // "an ordinary throw, fall or fling of a barrel or a crate n..."
constexpr game::StrImm axe {59883}; // "axe"
constexpr game::StrImm barrel {61311}; // "barrel"
constexpr game::StrImm blastpush_done_nl {71147}; // "blastpush: done\n"
constexpr game::StrImm blastpush_s_blast_the_crate_s {71141}; // "blastpush: %s blast: the crate %s, its speed %.0f u/s, mo..."
constexpr game::StrImm breakablewallwithrubble {54300}; // "breakablewallwithrubble"
constexpr game::StrImm broken {54309}; // "broken"
constexpr game::StrImm broken_2 {71139}; // ", broken"
constexpr game::StrImm cell {54737}; // "cell"
constexpr game::StrImm control {71203}; // "control"
constexpr game::StrImm crate_piece {61252}; // "crate piece"
constexpr game::StrImm crowbar {57739}; // "crowbar"
constexpr game::StrImm damaged {71120}; // "damaged"
constexpr game::StrImm dead_a_limb_popped {71193}; // "dead, a limb popped"
constexpr game::StrImm dead_head_popped {71192}; // "dead, head popped"
constexpr game::StrImm dead_whole {71194}; // "dead, whole"
constexpr game::StrImm dropped {57357}; // "dropped"
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm explo_box {55113}; // "explo_box"
constexpr game::StrImm explosive_box {71117}; // "explosive box"
constexpr game::StrImm failed {71160}; // "FAILED"
constexpr game::StrImm firm {71176}; // "firm"
constexpr game::StrImm fist {57738}; // "fist"
constexpr game::StrImm flail_head {70820}; // "flail head"
constexpr game::StrImm flailhead_hit {71212}; // "flailhead_hit"
constexpr game::StrImm flailhead_hit_case_g_from_v {71163}; // "flailhead_hit: case %g from %v at %v, the target's middle..."
constexpr game::StrImm flailhead_hit_case_g_no_flail {71161}; // "flailhead_hit: case %g: no flail or head made (AD mounted..."
constexpr game::StrImm flailhead_hit_case_g_no_head {71162}; // "flailhead_hit: case %g: no head made again\n"
constexpr game::StrImm flailhead_hit_case_g_s_nl {71171}; // "flailhead_hit: case %g: %s\n"
constexpr game::StrImm flailhead_hit_flung_at_g_m {71170}; // "flailhead_hit: flung at %g m/s: head %.1f (%g hits), crat..."
constexpr game::StrImm flailhead_hit_s_1f_kg_s {71168}; // "flailhead_hit: %s (%.1f kg) %s at %g m/s into %s"
constexpr game::StrImm flung {71164}; // "flung"
constexpr game::StrImm fuel_tank {70616}; // "fuel tank"
constexpr game::StrImm fueltankhit {71210}; // "fueltankhit"
constexpr game::StrImm fueltankhit_no_tank_made_with_the {71148}; // "fueltankhit: no tank made with the flamethrower\n"
constexpr game::StrImm fueltankhit_s_1f_kg_at_g {71150}; // "fueltankhit: %s (%.1f kg) at %g m/s into the %s: "
constexpr game::StrImm fueltankhit_s_at_g_m_s {71157}; // "fueltankhit: %s at %g m/s: tank %.1f, crate %.1f (x%.2f%s..."
constexpr game::StrImm fueltankhit_thrown_from_v_box_v {71149}; // "fueltankhit: thrown from %v (box %v %v), the monster's mi..."
constexpr game::StrImm g_g_g {71196}; // "%g %g %g"
constexpr game::StrImm gibbed {71191}; // "GIBBED"
constexpr game::StrImm gibtable {71209}; // "gibtable"
constexpr game::StrImm gibtable_hp_g_s_1f_damage {71195}; // "gibtable: hp %g | %s | %.1f damage | health %.0f | %s | %..."
constexpr game::StrImm grunt {55662}; // "grunt"
constexpr game::StrImm hardest {71177}; // "hardest"
constexpr game::StrImm hardest_at_the_head {71178}; // "hardest at the head"
constexpr game::StrImm hugging {71201}; // "hugging"
constexpr game::StrImm hugging_from_in_it {71202}; // "hugging, from in it,"
constexpr game::StrImm hugging_it_each_punch_from_3 {71206}; // "hugging it, each punch from 3 units in: %g of 4 land"
constexpr game::StrImm hugging_the_crate_g_of_4 {71205}; // "hugging the crate: %g of 4 punches land"
constexpr game::StrImm hugpunch {71214}; // "hugpunch"
constexpr game::StrImm hugpunch_case_g_the_crate_at {71198}; // "hugpunch: case %g, the crate at %v (box %v %v), his %v, t..."
constexpr game::StrImm hugpunch_s_punch_g_damage_g {71200}; // "hugpunch: %s punch %g: damage %g\n"
constexpr game::StrImm it_at_v_the_monster_s {71156}; // " (it at %v, the monster's middle %v)\n"
constexpr game::StrImm its_own_dropped_flail_head {71167}; // "its own dropped flail head"
constexpr game::StrImm its_throw_damage_1f_crate_health {71138}; // "its throw damage %.1f; crate health %.1f -> %.1f%s\n"
constexpr game::StrImm knight_s_sword {59826}; // "knight's sword"
constexpr game::StrImm large_crate {71174}; // "large crate"
constexpr game::StrImm light {56715}; // "light"
constexpr game::StrImm lightthrow_done_nl {71140}; // "lightthrow: done\n"
constexpr game::StrImm lightthrow_s_2f_kg_throw_g {71137}; // "lightthrow: %s (%.2f kg) throw %g at %g m/s: "
constexpr game::StrImm magthrow {71215}; // "magthrow"
constexpr game::StrImm magthrow_s_2f_kg_throw_damage {71172}; // "magthrow: %s (%.2f kg, Throw Damage x%.2f) at %g m/s into..."
constexpr game::StrImm mass {54238}; // "mass"
constexpr game::StrImm metal {54306}; // "metal"
constexpr game::StrImm monster_army {53651}; // "monster_army"
constexpr game::StrImm monster_ogre {53624}; // "monster_ogre"
constexpr game::StrImm n0 {53525}; // "0"
constexpr game::StrImm n0_75x_1f_1_2x_1f {71126}; // "0.75x %.1f, 1.2x %.1f\n"
constexpr game::StrImm n1f_damage {71153}; // "%.1f damage"
constexpr game::StrImm n1f_damage_after_g_frames_flinch {71173}; // "%.1f damage after %g frames; flinch %g, pain for %.2f s: ..."
constexpr game::StrImm n1f_damage_g_hits_g_spared {71169}; // ": %.1f damage, %g hits, %g spared\n"
constexpr game::StrImm n2 {54925}; // "2"
constexpr game::StrImm n3 {54890}; // "3"
constexpr game::StrImm nail_magazine {71134}; // "nail magazine"
constexpr game::StrImm no_hit {71152}; // "no hit"
constexpr game::StrImm ogre {55674}; // "ogre"
constexpr game::StrImm passed {71159}; // "passed"
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm progs_hand_mdl {54083}; // "progs/hand.mdl"
constexpr game::StrImm progs_v_axe_mdl {54087}; // "progs/v_axe.mdl"
constexpr game::StrImm progs_v_crowbar_mdl {54135}; // "progs/v_crowbar.mdl"
constexpr game::StrImm progs_v_hammer_mdl {54090}; // "progs/v_hammer.mdl"
constexpr game::StrImm progs_v_ksword_mdl {53589}; // "progs/v_ksword.mdl"
constexpr game::StrImm progs_vr_plank1_mdl {55093}; // "progs/vr_plank1.mdl"
constexpr game::StrImm propimpact_crate_piece_the_hand_s {71121}; // "propimpact: crate piece: the hand's touch at %.2fx (%.2f ..."
constexpr game::StrImm propimpact_done_nl {71133}; // "propimpact: done\n"
constexpr game::StrImm propimpact_no_wall_within_400_units {71129}; // "propimpact: no wall within 400 units, or the off hand is ..."
constexpr game::StrImm propimpact_s_a_blow_at_2fx {71119}; // "propimpact: %s: a blow at %.2fx (%.2f m/s, heft %.2f): he..."
constexpr game::StrImm propimpact_s_ad_style_g_health {71125}; // "propimpact: %s (AD, style %g, health %g): kind %s, break ..."
constexpr game::StrImm propimpact_s_held_d_smashed_into {71123}; // "propimpact: %s: held %d, smashed into the wall at %.2fx (..."
constexpr game::StrImm propimpact_s_kind_s_health_g {71127}; // "propimpact: %s: kind %s, health %g, break speed %.2f m/s\n"
constexpr game::StrImm propimpact_s_s_hit_the_wall {71124}; // "propimpact: %s: %s, hit the wall at %.1f m/s: health %.1f..."
constexpr game::StrImm quad_still_gibs_g_of_g {71188}; // "Quad still gibs (%g of %g)"
constexpr game::StrImm quake_s {71145}; // "Quake's"
constexpr game::StrImm quake_s_20_plasma_s_before {71144}; // "Quake's 20 (plasma's before)"
constexpr game::StrImm rubble_wall {71118}; // "rubble wall"
constexpr game::StrImm s {54571}; // "s"
constexpr game::StrImm s_after_g_frames_s {71151}; // "%s after %g frames%s"
constexpr game::StrImm s_falling_or_flung_g_m {71183}; // "%s falling or flung, %g m/s"
constexpr game::StrImm s_s_x_2f {71180}; // "%s, %s (x%.2f)"
constexpr game::StrImm s_slammed_down_speed_x_g {71185}; // "%s slammed down (speed x%g)"
constexpr game::StrImm s_thrown_g_hand_s_g {71182}; // "%s thrown, %g hand%s, %g m/s"
constexpr game::StrImm s_thrown_onto_a_body_just {71184}; // "%s thrown onto a body just killed, 2 hands, 7 m/s"
constexpr game::StrImm s_under_quad_x_2f {71181}; // "%s under Quad (x%.2f)"
constexpr game::StrImm shell {71136}; // "shell"
constexpr game::StrImm small_crate {71116}; // "small crate"
constexpr game::StrImm super_nail_magazine {71135}; // "super nail magazine"
constexpr game::StrImm test {54850}; // "test"
constexpr game::StrImm the_crate_6_units_off_g {71207}; // "the crate 6 units off: %g of 4 punches land"
constexpr game::StrImm the_crate_missed {71158}; // ", the crate missed"
constexpr game::StrImm the_tank_hurt_or_burst {71155}; // ", the tank hurt or burst"
constexpr game::StrImm the_tank_whole {71154}; // ", the tank whole"
constexpr game::StrImm the_very_strongest_blows_still_gib {71189}; // "the very strongest blows still gib (%g of %g)"
constexpr game::StrImm throw_dmg {54241}; // "throw_dmg"
constexpr game::StrImm thrown {55241}; // "thrown"
constexpr game::StrImm thrown_weapon {53762}; // "thrown_weapon"
constexpr game::StrImm timed_out_waiting_for_a_grunt {71190}; // "timed out waiting for a grunt, row %g"
constexpr game::StrImm unhurt {54299}; // "unhurt"
constexpr game::StrImm unhurt_pushed {71122}; // "unhurt (pushed)"
constexpr game::StrImm vase {71130}; // "vase"
constexpr game::StrImm vr_adgun_tank_rope {51174}; // "vr_adgun_tank_rope"
constexpr game::StrImm vr_crate_broken {55118}; // "vr_crate_broken"
constexpr game::StrImm vr_flail_chain {52163}; // "vr_flail_chain"
constexpr game::StrImm vr_mock_hand_glide_0_1 {71199}; // "vr_mock_hand_glide 0.1\nvr_mock_hand_to main %s\n"
constexpr game::StrImm vr_mock_hand_glide_0_4 {71204}; // "vr_mock_hand_glide 0.4\nvr_mock_hand_to main %s\n"
constexpr game::StrImm vr_mock_hand_glide_0_nl {71197}; // "vr_mock_hand_glide 0\nvr_mock_hand_to main %s\nvr_mock_bu..."
constexpr game::StrImm vr_mock_hand_glide_0_nl_2 {71208}; // "vr_mock_hand_glide 0\nvr_mock_button main grip 0\n"
constexpr game::StrImm vr_prop_impact_test {52832}; // "vr_prop_impact_test"
constexpr game::StrImm vr_propimp_fh_at {71213}; // "vr_propimp_fh_at"
constexpr game::StrImm vr_propimp_ft_at {71211}; // "vr_propimp_ft_at"
constexpr game::StrImm vr_propimp_mt_at {71216}; // "vr_propimp_mt_at"
constexpr game::StrImm w_mass {54222}; // "w_mass"
constexpr game::StrImm w_meleedmg {54356}; // "w_meleedmg"
constexpr game::StrImm war_hammer {71175}; // "war hammer"
constexpr game::StrImm whole {71146}; // "whole"
constexpr game::StrImm window {71131}; // "window"
constexpr game::StrImm wooden {71132}; // "wooden"
constexpr game::StrImm you {55862}; // "you"
constexpr game::StrImm your_hand_s_flail_head {71166}; // "your hand's flail head"
} // namespace qstr
using game::Ent;
using game::FnFrame;
using game::SelfScope;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// vr_propimpact_test.qc:13
void VR_PropImp_StandInDie (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PropImp_StandInDie);
	G->vr_propimp_dead = 1.0f;
	self.set (&qfields::takedamage, qk::DAMAGE_NO);
}

// vr_propimpact_test.qc:19
float VR_PropImp_Broken (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PropImp_Broken);
	float t0 = (G->vr_propimp_dead != 0.0f) || (E (e)->takedamage == qk::DAMAGE_NO);
	return G->vr_propimp_dead || t0 || (E (e)->health <= 0.0f) || QCPP_SEQ (E (e)->classname, qstr::explo_box) ||
	       QCPP_SEQ (E (e)->classname, qstr::vr_crate_broken);
}

// vr_propimpact_test.qc:26
Ent VR_PropImp_Spawn (float xWhat, glm::vec3 xAt)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PropImp_Spawn);
	int e;
	G->vr_propimp_dead = 0.0f;
	if (xWhat == 0.0f)
	{
		e = qc::VR_Crate_TestSpawn (xAt, 1.0f, 0.0f, 0.0f).ofs ();
		Ent (e).set (&qfields::flags, E (e)->flags - (float)((int)E (e)->flags & (int)qk::FL_ONGROUND));
		return Ent (e);
	}
	int os = G->self.ofs ();
	if (xWhat == 1.0f)
	{
		G->self = Ent (bi::spawn ().ofs ());
		// (a box's origin is its corner)
		bi::setorigin (G->self, xAt - glm::vec3 (16.0f, 16.0f, 0.0f));
		qc::misc_explobox (game::self ());
		e = G->self.ofs ();
		G->self = Ent (os);
		return Ent (e);
	}
	e = bi::spawn ().ofs ();
	if (xWhat == 2.0f)
	{
		bi::setmodel (Ent (e), qstr::progs_vr_plank1_mdl);
		bi::setorigin (Ent (e), xAt + glm::vec3 (0.0f, 0.0f, 16.0f));
		qc::VR_CratePiece_Setup (Ent (e));
		// (armed now, not in a moment)
		Ent (e).set (&qfields::takedamage, qk::DAMAGE_YES);
		return Ent (e);
	}
	Ent (e).set (&qfields::classname, qstr::breakablewallwithrubble);
	Ent (e).set (&qfields::solid, qk::SOLID_BBOX);
	bi::setsize (Ent (e), glm::vec3 (-16.0f, -16.0f, 0.0f), glm::vec3 (16.0f, 16.0f, 32.0f));
	bi::setorigin (Ent (e), xAt);
	Ent (e).set (&qfields::health, 10.0f);
	Ent (e).set (&qfields::takedamage, qk::DAMAGE_YES);
	Ent (e).set (&qfields::th_die, game::Fn (fnum::VR_PropImp_StandInDie));
	return Ent (e);
}

// vr_propimpact_test.qc:65
Str VR_PropImp_Name (float xWhat)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PropImp_Name);
	int ternary, ternary_77501, ternary_77502;
	if (xWhat == 0.0f)
	{
		ternary = qstr::small_crate.id ();
		return Str (ternary);
	}
	if (xWhat == 1.0f)
	{
		ternary_77501 = qstr::explosive_box.id ();
	}
	else
	{
		if (xWhat == 2.0f)
		{
			ternary_77502 = qstr::crate_piece.id ();
		}
		else
		{
			ternary_77502 = qstr::rubble_wall.id ();
		}
		ternary_77501 = ternary_77502;
	}
	ternary = ternary_77501;
	return Str (ternary);
}

// vr_propimpact_test.qc:71
void VR_PropImp_Done (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PropImp_Done);
	if (!QI (qc::VR_PropImp_Broken (e)))
	{
		qc::VR_Carry_Forget (e);
		bi::remove (e);
	}
}

// vr_propimpact_test.qc:81
void VR_PropImp_Blow (Ent e, Str xName, float xMult, float xHeft)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PropImp_Blow);
	int b = qc::VR_Blow (game::self (), qk::cVR_OffHand).ofs ();
	float s0 = E (b)->mh_speed;
	float st0 = E (b)->mh_strength;
	float c0 = E (b)->mh_counter;
	float x0 = E (b)->mh_exhaust;
	float bs = qc::VR_Prop_BreakSpeed (e, qc::VR_Prop_Kind (e));
	float h0 = E (e)->health;
	Ent (b).set (&qfields::mh_speed, bs * xMult);
	Ent (b).set (&qfields::mh_strength, 1.0f);
	Ent (b).set (&qfields::mh_counter, 0.0f);
	Ent (b).set (&qfields::mh_exhaust, 0.0f);
	float t0 = qbi::cvar_hget (G->cvarh_vr_dmg_fist);
	t0 = t0 * qbi::cvar_hget (G->cvarh_vr_melee_dmg_multiplier);
	float dmg = ((t0 * qc::VRMeleeDmgQuadMult (game::self ())) * xHeft) * xHeft;
	glm::vec3 mid = (E (e)->absmin + E (e)->absmax) * 0.5f;
	qc::VR_Hit_Begin (qk::QVR_HITKIND_MELEE, qk::cVR_OffHand, mid, qbi::normalize (mid - E (G->self)->origin));
	// vr_melee_blowhand = cVR_OffHand + 1; // (as PlayerVRMeleeImpl's blow)
	G->vr_melee_blowhand = 1.0f;
	qc::T_Damage_VRMelee (e, G->self, G->self, dmg);
	G->vr_melee_blowhand = 0.0f;
	qc::VR_Hit_End ();
	Ent (b).set (&qfields::mh_speed, s0);
	Ent (b).set (&qfields::mh_strength, st0);
	Ent (b).set (&qfields::mh_counter, c0);
	Ent (b).set (&qfields::mh_exhaust, x0);
	t0 = bs * xMult;
	int t1 = QI (qc::VR_PropImp_Broken (e) != 0.0f);
	bi::bprint (bi::sprintf (qstr::propimpact_s_a_blow_at_2fx,
	                         xName,
	                         xMult,
	                         t0,
	                         xHeft,
	                         h0,
	                         E (e)->health,
	                         t1 ? qstr::broken.id () : (E (e)->health < h0 ? qstr::damaged.id () : qstr::unhurt.id ())));
	qc::VR_Test_Check (float ((t1 != 0) == (xMult * xHeft >= 1.0f)), xName); // (broken at its break speed, a heavier blow's counted)
}

// vr_propimpact_test.qc:110
void VR_PropImp_Touch (Ent e, float xMult)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PropImp_Touch);
	glm::vec3 oldVel = E (G->self)->offhandvel;
	float bs = qc::VR_Prop_BreakSpeed (e, qk::VR_PROPK_PIECE);
	float h0 = E (e)->health;
	game::self ().set (&qfields::offhandvel, glm::vec3 (0.0f, 0.0f, 1.0f) * (bs * xMult));
	qc::VR_CratePiece_Struck (G->self, qk::cVR_OffHand, e);
	game::self ().set (&qfields::offhandvel, oldVel);
	float t0 = bs * xMult;
	float t1 = qc::VR_PropImp_Broken (e) != 0.0f;
	bi::bprint (bi::sprintf (qstr::propimpact_crate_piece_the_hand_s,
	                         xMult,
	                         t0,
	                         h0,
	                         E (e)->health,
	                         QI (t1) ? qstr::broken.id ()
	                                 : (E (e)->health < h0 ? qstr::damaged.id () : qstr::unhurt_pushed.id ())));
	qc::VR_Test_Check (float ((t1 != 0.0f) == (xMult >= 1.0f)), Str::engine ("the hand's touch"));
}

// vr_propimpact_test.qc:125
float VR_PropImp_FindWall (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PropImp_FindWall);
	float bestFrac = 2.0f;
	glm::vec3 eye = self->origin + glm::vec3 (0.0f, 0.0f, 16.0f);
	float yaw = 0.0f;
	while (frame.turn () && (yaw < 360.0f))
	{
		bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * yaw);
		bi::traceline (eye, eye + (G->v_forward * 400.0f), 1.0f, self);
		if ((G->trace_fraction < bestFrac) && (!G->trace_startsolid))
		{
			bestFrac = G->trace_fraction;
			G->vr_propimp_walldir = G->v_forward;
		}
		yaw = yaw + 90.0f;
	}
	G->vr_propimp_wall = eye + (G->vr_propimp_walldir * (400.0f * bestFrac));
	return bestFrac < 1.0f;
}

// vr_propimpact_test.qc:145
void VR_PropImp_Smash (Ent e, Str xName, float xMult)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PropImp_Smash);
	float ternary;
	int ternary_77522, ternary_77523;
	float m2u = qc::VRMetersToUnits ();
	float bs = qc::VR_Prop_BreakSpeed (e, qc::VR_Prop_Kind (e));
	float h0 = E (e)->health;
	glm::vec3 dir = G->vr_propimp_walldir;
	qc::VR_Carry_Start (G->self, qk::cVR_OffHand, e);
	float held = E (e)->carry_player == G->self;
	glm::vec3 v0 = (E (e)->absmin + E (e)->absmax) * 0.5f;
	glm::vec3 mid = v0 - E (e)->origin;
	glm::vec3 half = (E (e)->maxs - E (e)->mins) * 0.5f;
	float clear = qbi::max_ (1.0f, qbi::min_ (half.x, qbi::min_ (half.y, half.z)));
	bi::setorigin (e, (G->vr_propimp_wall - (dir * (clear + 4.0f))) - mid);
	float spd = bs * xMult;
	v0 = dir * (spd * m2u);
	e.set (&qfields::velocity, v0);
	glm::vec3 oldVel = E (G->self)->offhandvel;
	game::self ().set (&qfields::offhandvel, dir * spd);
	qc::VR_Carry_Follow (e, E (e)->origin + (dir * 10.0f));
	game::self ().set (&qfields::offhandvel, oldVel);
	float broken = qc::VR_PropImp_Broken (e);
	if (broken != 0.0f)
	{
		ternary = 0.0f;
	}
	else
	{
		ternary = E (e)->health;
	}
	if (broken != 0.0f)
	{
		ternary_77522 = qstr::broken.id ();
	}
	else
	{
		if (E (e)->health < h0)
		{
			ternary_77523 = qstr::damaged.id ();
		}
		else
		{
			ternary_77523 = qstr::unhurt.id ();
		}
		ternary_77522 = ternary_77523;
	}
	bi::bprint (bi::sprintf (qstr::propimpact_s_held_d_smashed_into, xName, held, xMult, spd, h0, ternary, ternary_77522));
	qc::VR_Test_Check (float (held != 0.0f && (broken != 0.0f) == (xMult >= 1.0f)),
	                   Str::engine ("held and smashed into the wall"));
	if (!broken && (E (e)->carry_player == G->self))
	{
		qc::VR_Carry_Forget (e);
	}
}

// vr_propimpact_test.qc:173
void VR_PropImp_Thrown (Ent e, Str xName, float xSpeed, float xThrown)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PropImp_Thrown);
	float ternary_77507;
	int ternary, ternary_77508, ternary_77509;
	float h0 = E (e)->health;
	if (xThrown != 0.0f)
	{
		e.set (&qfields::carry_thrown, G->time);
		e.set (&qfields::carry_letgo, G->self);
	}
	{
		const SelfScope selfScope (e);
		G->other = G->world;
		QCALLD (E (e)->vr_impact, xSpeed);
	}
	float broken = qc::VR_PropImp_Broken (e);
	if (xThrown != 0.0f)
	{
		ternary = qstr::thrown.id ();
	}
	else
	{
		ternary = qstr::dropped.id ();
	}
	if (broken != 0.0f)
	{
		ternary_77507 = 0.0f;
	}
	else
	{
		ternary_77507 = E (e)->health;
	}
	if (broken != 0.0f)
	{
		ternary_77508 = qstr::broken.id ();
	}
	else
	{
		if (E (e)->health < h0)
		{
			ternary_77509 = qstr::damaged.id ();
		}
		else
		{
			ternary_77509 = qstr::unhurt.id ();
		}
		ternary_77508 = ternary_77509;
	}
	bi::bprint (bi::sprintf (qstr::propimpact_s_s_hit_the_wall, xName, ternary, xSpeed, h0, ternary_77507, ternary_77508));
}

// vr_propimpact_test.qc:192
void VR_PropImp_ADStandIn (glm::vec3 xAt, float xStyle, float xHealth, Str xName)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PropImp_ADStandIn);
	int e = bi::spawn ().ofs ();
	bi::setorigin (Ent (e), xAt);
	Ent (e).set (&qfields::ad_classgroup, qk::ad_CG_BREAKABLE);
	Ent (e).set (&qfields::ad_classtype, qk::ad_CT_FUNCBREAKMDL);
	Ent (e).set (&qfields::style, xStyle);
	Ent (e).set (&qfields::health, xHealth);
	Ent (e).set (&qfields::takedamage, qk::DAMAGE_YES);
	float kind = qc::VR_Prop_Kind (Ent (e));
	int t0 = QI (qc::VR_Prop_KindName (kind).bits ());
	float t1 = qc::VR_Prop_BreakSpeed (Ent (e), kind);
	float t90 = qc::VR_Prop_Wear (Ent (e), kind, 0.400000006f, qstr::test);
	bi::bprint (bi::sprintf (qstr::propimpact_s_ad_style_g_health, xName, xStyle, xHealth, t0, t1, t90));
	t0 = QI (qc::VR_Prop_Wear (Ent (e), kind, 0.75f, qstr::test));
	bi::bprint (bi::sprintf (qstr::n0_75x_1f_1_2x_1f, t0, qc::VR_Prop_Wear (Ent (e), kind, 1.20000005f, qstr::test)));
	bi::remove (Ent (e));
}

// vr_propimpact_test.qc:209
float VR_PropImp_ThrowMult (float r)
{
	const FnFrame frame (fnum::VR_PropImp_ThrowMult);
	float ternary;
	if (r == 0.0f)
	{
		return 0.600000024f;
	}
	if (r == 1.0f)
	{
		return 0.850000024f;
	}
	if (r == 3.0f)
	{
		return 0.899999976f;
	}
	if (r == 5.0f)
	{
		return 0.400000006f;
	}
	if (r == 6.0f)
	{
		return 0.75f;
	}
	if (r == 8.0f)
	{
		ternary = 1.5f;
		return ternary;
	}
	ternary = 1.10000002f;
	return ternary;
}

namespace
{
// A flat spot `dist` from the player to put things on (craterfloor): ahead of him, else turned by eighths of a circle to the
// first one with level ground under a crate and nothing in the way `back` towards him, a crate's height (what is thrown at
// it starts there). Test 1's boxes blow a crater ahead of him, and he falls into it: 24 under his middle was then inside
// the rock round it (a thing put there falls out of the world: Box3D's level is its faces, hollow behind them), and a
// crate on its rim is only grazed. Makes v_forward and the others, that way; none flat: ahead, over the ground.
[[nodiscard]] glm::vec3 groundAhead (Ent player, float dist, float back)
{
	QCPP_VM ();
	const float yaw = E (player)->v_viewangle.y;
	glm::vec3 ahead {0.0f};
	for (int turn = 0; turn < 8; ++turn)
	{
		bi::makevectors (glm::vec3 (0.0f, yaw + (45.0f * static_cast<float> (turn)), 0.0f));
		const glm::vec3 at = (E (player)->origin + (G->v_forward * dist)) + glm::vec3 (0.0f, 0.0f, -24.0f);
		glm::vec3 spot = at;
		bool clear = false;
		for (float lift = 0.0f; lift <= 192.0f && !clear; lift += 1.0f)
		{
			spot = at + glm::vec3 (0.0f, 0.0f, lift);
			clear = true;
			for (float up = 1.0f; up <= 33.0f && clear; up += 16.0f)
			{
				const glm::vec3 a = spot + glm::vec3 (0.0f, 0.0f, up);
				clear = bi::pointcontents (a) != -2.0f;
				if (clear && back > 0.0f)
				{
					bi::traceline (a, a - (G->v_forward * back), 1.0f, player);
					clear = G->trace_fraction == 1.0f;
				}
			}
		}
		if (turn == 0)
		{
			ahead = clear ? spot : at;
		}
		bool flat = clear;
		for (int k = 0; k < 5 && flat; ++k)
		{
			const glm::vec3 side ((k & 1) ? 20.0f : -20.0f, (k & 2) ? 20.0f : -20.0f, 8.0f);
			const glm::vec3 from = spot + (k == 4 ? glm::vec3 (0.0f, 0.0f, 8.0f) : side);
			bi::traceline (from, from - glm::vec3 (0.0f, 0.0f, 12.0f), 1.0f, player);
			flat = G->trace_fraction < 1.0f && glm::abs (G->trace_endpos.z - spot.z) < 2.0f;
		}
		if (flat)
		{
			return spot;
		}
	}
	bi::makevectors (glm::vec3 (0.0f, yaw, 0.0f));
	return ahead;
}
} // namespace

// vr_propimpact_test.qc:234
void VR_PropImp_Run ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PropImp_Run);
	float t1;
	float t0;
	qc::VR_Test_BeginFlags (Str::engine ("propimpact"), (float)(1 | 2)); // (loud; a pass prints nothing)
	bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (G->self)->v_viewangle.y);
	glm::vec3 at = groundAhead (G->self, 96.0f, 0.0f);
	float k = 0.0f;
	while (frame.turn () && (k < 4.0f))
	{
		int name = qc::VR_PropImp_Name (k).id ();
		int e = qc::VR_PropImp_Spawn (k, at).ofs ();
		t0 = qc::VR_Prop_KindName (qc::VR_Prop_Kind (Ent (e))).bits ();
		float t91 = qc::VR_Prop_BreakSpeed (Ent (e), qc::VR_Prop_Kind (Ent (e)));
		bi::bprint (bi::sprintf (qstr::propimpact_s_kind_s_health_g, name, t0, E (e)->health, t91));
		qc::VR_PropImp_Done (Ent (e));
		float j = 0.0f;
		while (frame.turn () && (j < 4.0f))
		{
			e = qc::VR_PropImp_Spawn (k, at).ofs ();
			qc::VR_PropImp_Blow (Ent (e),
			                     Str (name),
			                     j == 0.0f ? 0.400000006f : (j == 2.0f ? 1.20000005f : 0.75f),
			                     j == 3.0f ? 1.41421354f : 1.0f);
			qc::VR_PropImp_Done (Ent (e));
			j = j + 1.0f;
		}
		k = k + 1.0f;
	}
	float t = 0.0f;
	while (frame.turn () && (t < 3.0f))
	{
		int p = qc::VR_PropImp_Spawn (2.0f, at).ofs ();
		qc::VR_PropImp_Touch (Ent (p), t == 0.0f ? 0.5f : (t == 1.0f ? 0.899999976f : 1.20000005f));
		qc::VR_PropImp_Done (Ent (p));
		t = t + 1.0f;
	}
	if (!qc::VR_PropImp_FindWall (game::self ()) || !qc::VRIsHandEmpty (G->self, qk::cVR_OffHand))
	{
		bi::bprint (qstr::propimpact_no_wall_within_400_units);
	}
	else
	{
		float s = 0.0f;
		while (frame.turn () && (s < 4.0f))
		{
			float what = s < 2.0f ? 0.0f : (s == 2.0f ? 1.0f : 2.0f);
			int h = qc::VR_PropImp_Spawn (what, G->vr_propimp_wall - (G->vr_propimp_walldir * 48.0f)).ofs ();
			t1 = qc::VR_PropImp_Name (what).bits ();
			qc::VR_PropImp_Smash (Ent (h), Str (QI (t1)), s == 1.0f ? 0.75f : 2.0f);
			qc::VR_PropImp_Done (Ent (h));
			s = s + 1.0f;
		}
	}
	float ci = qbi::cvar_hget (G->cvarh_vr_crate_impact);
	float ei = qbi::cvar_hget (G->cvarh_vr_explobox_impact);
	float pi = qbi::cvar_hget (G->cvarh_vr_crate_piece_impact);
	float r = 0.0f;
	while (frame.turn () && (r < 9.0f))
	{
		float kindT = r < 3.0f ? 0.0f : (r < 5.0f ? 1.0f : 2.0f);
		float base = kindT == 0.0f ? ci : (kindT == 1.0f ? ei : pi);
		int q = qc::VR_PropImp_Spawn (kindT, at).ofs ();
		t0 = qc::VR_PropImp_Name (kindT).bits ();
		t1 = base * qc::VR_PropImp_ThrowMult (r);
		qc::VR_PropImp_Thrown (Ent (q), Str (QI (t0)), t1, float (r != 8.0f));
		qc::VR_PropImp_Done (Ent (q));
		r = r + 1.0f;
	}
	qc::VR_PropImp_ADStandIn (at, qk::ad_BTYPE_CERAMIC, 1.0f, qstr::vase);
	qc::VR_PropImp_ADStandIn (at, qk::ad_BTYPE_GLASS, 20.0f, qstr::window);
	qc::VR_PropImp_ADStandIn (at, qk::ad_BTYPE_WOOD, 75.0f, qstr::wooden);
	qc::VR_PropImp_ADStandIn (at, qk::ad_BTYPE_METAL, 200.0f, qstr::metal);
	bi::bprint (qstr::propimpact_done_nl);
	qc::VR_Test_Verdict ();
}

// vr_propimpact_test.qc:309
Str VR_PropImp_LightName (float k)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PropImp_LightName);
	int ternary, ternary_77501, ternary_77502, ternary_77503;
	if (k == 0.0f)
	{
		ternary = qstr::nail_magazine.id ();
		return Str (ternary);
	}
	if (k == 1.0f)
	{
		ternary_77501 = qstr::super_nail_magazine.id ();
	}
	else
	{
		if (k == 2.0f)
		{
			ternary_77502 = qstr::cell.id ();
		}
		else
		{
			if (k == 3.0f)
			{
				ternary_77503 = qstr::shell.id ();
			}
			else
			{
				ternary_77503 = qstr::small_crate.id ();
			}
			ternary_77502 = ternary_77503;
		}
		ternary_77501 = ternary_77502;
	}
	ternary = ternary_77501;
	return Str (ternary);
}

// vr_propimpact_test.qc:315
Ent VR_PropImp_LightMake (float k, glm::vec3 xAt)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PropImp_LightMake);
	if (k == 4.0f)
	{
		int c = qc::VR_Crate_TestSpawn (xAt, 1.0f, 0.0f, 0.0f).ofs ();
		Ent (c).set (&qfields::flags, E (c)->flags - (float)((int)E (c)->flags & (int)qk::FL_ONGROUND));
		return Ent (c);
	}
	float wid = k == 0.0f ? WID_NAILGUN : (k == 1.0f ? WID_SUPER_NAILGUN : (k == 2.0f ? WID_LIGHTNING : 0.0f));
	float aid = k == 2.0f ? qk::AID_CELLS : (k == 3.0f ? qk::AID_SHELLS : qk::AID_NAILS);
	return qc::VR_Reload_MakeRound (wid, aid, k == 3.0f ? 1.0f : 20.0f, xAt, glm::vec3 (0.0f, 0.0f, 0.0f));
}

// vr_propimpact_test.qc:329
void VR_PropImp_LightStep (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PropImp_LightStep);
	float t0, t1;
	float k = qbi::floor (G->vr_propimp_lt_step / 3.0f);
	bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * self->v_viewangle.y);
	glm::vec3 at = groundAhead (self, 112.0f, 80.0f);
	if (G->vr_propimp_lt_thing != G->world)
	{
		float gone = G->vr_propimp_lt_crate == G->world || qc::VR_PropImp_Broken (G->vr_propimp_lt_crate);
		float h = gone != 0.0f ? 0.0f : E (G->vr_propimp_lt_crate)->health;
		I (OFS_RETURN) = qc::VR_PropImp_LightName (qbi::floor ((G->vr_propimp_lt_step - 1.0f) / 3.0f)).id ();
		t0 = F (OFS_RETURN);
		t1 = qc::mod (G->vr_propimp_lt_step - 1.0f, 3.0f) + 1.0f;
		bi::sprintf (qstr::lightthrow_s_2f_kg_throw_g, t0, G->vr_propimp_lt_mass, t1, 14.0f);
		t1 = F (OFS_RETURN);
		bi::sprintf (qstr::its_throw_damage_1f_crate_health,
		             G->vr_propimp_lt_dmg,
		             G->vr_propimp_lt_h0,
		             h,
		             gone != 0.0f ? qstr::broken_2.id () : qstr::empty.id ());
		bi::bprint (bi::strcat (Str (QI (t1)), Str (QI (F (OFS_RETURN)))));
		// (ammo hardly scratches the crate, a crate as heavy breaks it)
		if (G->vr_propimp_lt_step > 12.0f)
			qc::VR_Test_Check (gone, Str::engine ("a thrown crate breaks the crate"));
		else
			qc::VR_Test_Check (float (!gone && G->vr_propimp_lt_h0 - h < 5.0f),
			                   Str::engine ("thrown ammo hardly scratches the crate"));
		if (G->vr_propimp_lt_step > 12.0f)
		{
			// (a crate: unless it broke too)
			qc::VR_PropImp_Done (G->vr_propimp_lt_thing);
		}
		else if (E (G->vr_propimp_lt_thing)->modelindex != 0.0f)
		{
			qc::VR_Carry_Forget (G->vr_propimp_lt_thing);
			bi::remove (G->vr_propimp_lt_thing);
		}
	}
	G->vr_propimp_lt_thing = G->world;
	if (G->vr_propimp_lt_step >= 15.0f)
	{
		bi::bprint (qstr::lightthrow_done_nl);
		qc::VR_Test_Verdict ();
		G->vr_propimp_lt_next = 0.0f;
		return;
	}
	t0 = qc::mod (G->vr_propimp_lt_step, 3.0f) == 0.0f;
	t1 = G->vr_propimp_lt_crate == G->world;
	if (t0 || t1 || qc::VR_PropImp_Broken (G->vr_propimp_lt_crate))
	{
		if (G->vr_propimp_lt_crate != G->world && !qc::VR_PropImp_Broken (G->vr_propimp_lt_crate))
		{
			qc::VR_PropImp_Done (G->vr_propimp_lt_crate);
		}
		G->vr_propimp_lt_crate = qc::VR_Crate_TestSpawn (at, 1.0f, 0.0f, 0.0f);
	}
	glm::vec3 mid = (E (G->vr_propimp_lt_crate)->absmin + E (G->vr_propimp_lt_crate)->absmax) * 0.5f;
	glm::vec3 from = mid - (G->v_forward * 56.0f);
	int t = qc::VR_PropImp_LightMake (k, from).ofs ();
	G->vr_propimp_lt_h0 = E (G->vr_propimp_lt_crate)->health;
	// (let go of by this player's hand: VR_Carry_Loose)
	Ent (t).set (&qfields::carry_player, self);
	qc::VR_Carry_Loose (Ent (t));
	Ent (t).set (&qfields::vr_spin, glm::vec3 (0.0f, 0.0f, 0.0f));
	glm::vec3 v0 = G->v_forward * 14.0f;
	qc::VR_Carry_Throw (self, Ent (t), v0 * qc::VRMetersToUnits ());
	G->vr_propimp_lt_mass = bi::propvalue (Ent (t), qstr::mass);
	// (what it deals what it hits)
	G->vr_propimp_lt_dmg = qc::VR_Thrown_Damage (Ent (t), 14.0f * qc::VRMetersToUnits ());
	G->vr_propimp_lt_thing = Ent (t);
	G->vr_propimp_lt_step = G->vr_propimp_lt_step + 1.0f;
	G->vr_propimp_lt_next = G->time + 1.0f;
}

// vr_propimpact_test.qc:396
void VR_PropImp_BlastStep ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PropImp_BlastStep);
	float ternary_77507, ternary_77508, ternary_77510;
	int ternary, ternary_77504, ternary_77505, ternary_77506;
	bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (G->self)->v_viewangle.y);
	glm::vec3 at = groundAhead (G->self, 128.0f, 0.0f);
	if (G->vr_propimp_bl_crate != G->world)
	{
		float gone = qc::VR_PropImp_Broken (G->vr_propimp_bl_crate);
		if (G->vr_propimp_bl_step == 1.0f)
		{
			ternary = qstr::ad_s.id ();
		}
		else
		{
			if (G->vr_propimp_bl_step == 3.0f)
			{
				ternary_77504 = qstr::ad_s_plasma_20.id ();
			}
			else
			{
				if (G->vr_propimp_bl_step == 4.0f)
				{
					ternary_77505 = qstr::quake_s_20_plasma_s_before.id ();
				}
				else
				{
					ternary_77505 = qstr::quake_s.id ();
				}
				ternary_77504 = ternary_77505;
			}
			ternary = ternary_77504;
		}
		if (gone != 0.0f)
		{
			ternary_77506 = qstr::broken.id ();
		}
		else
		{
			ternary_77506 = qstr::whole.id ();
		}
		if (gone != 0.0f)
		{
			ternary_77507 = 0.0f;
		}
		else
		{
			ternary_77507 = qbi::vlen (E (G->vr_propimp_bl_crate)->velocity);
		}
		if (gone != 0.0f)
		{
			ternary_77508 = 0.0f;
		}
		else
		{
			ternary_77508 = qbi::vlen (E (G->vr_propimp_bl_crate)->origin - G->vr_propimp_bl_org);
		}
		bi::bprint (bi::sprintf (qstr::blastpush_s_blast_the_crate_s, ternary, ternary_77506, ternary_77507, ternary_77508));
		// (pushed by each; the last, the plasma's push as it was, is there to compare)
		qc::VR_Test_Check (float (!gone && (G->vr_propimp_bl_step >= 4.0f || ternary_77508 > 1.0f)),
		                   Str::engine ("the blast pushes the crate, whole"));
		qc::VR_PropImp_Done (G->vr_propimp_bl_crate);
		G->vr_propimp_bl_crate = G->world;
	}
	if (G->vr_propimp_bl_step >= 4.0f)
	{
		bi::bprint (qstr::blastpush_done_nl);
		qc::VR_Test_Verdict ();
		G->vr_propimp_bl_next = 0.0f;
		return;
	}
	if (!G->vr_propimp_bl_pending)
	{
		G->vr_propimp_bl_pending = qc::VR_Crate_TestSpawn (at, 1.0f, 0.0f, 0.0f);
		// (thrown, not broken)
		G->vr_propimp_bl_pending.set (&qfields::health, 1000.0f);
		G->vr_propimp_bl_next = G->time + 0.5f;
		return;
	}
	G->vr_propimp_bl_crate = G->vr_propimp_bl_pending;
	G->vr_propimp_bl_pending = G->world;
	G->vr_propimp_bl_org = E (G->vr_propimp_bl_crate)->origin;
	int boom = bi::spawn ().ofs ();
	glm::vec3 v0 = (E (G->vr_propimp_bl_crate)->absmin + E (G->vr_propimp_bl_crate)->absmax) * 0.5f;
	bi::setorigin (Ent (boom), v0 - (G->v_forward * 48.0f));
	if (G->vr_propimp_bl_step == 0.0f)
	{
		qc::ad_T_RadiusDamage (Ent (boom), G->self, 60.0f, G->world, qk::ad_DAMAGEALL);
	}
	else if (G->vr_propimp_bl_step == 2.0f)
	{
		Ent (boom).set (&qfields::ad_classtype, qk::ad_CT_PROJ_PLASMA);
		qc::ad_T_RadiusDamage (Ent (boom), G->self, 20.0f, G->world, qk::ad_DAMAGEALL);
	}
	else
	{
		if (G->vr_propimp_bl_step == 3.0f)
		{
			ternary_77510 = 20.0f;
		}
		else
		{
			ternary_77510 = 60.0f;
		}
		qc::T_RadiusDamage (Ent (boom), G->self, ternary_77510, G->world);
	}
	bi::remove (Ent (boom));
	G->vr_propimp_bl_step = G->vr_propimp_bl_step + 1.0f;
	G->vr_propimp_bl_next = G->time + 0.25f;
}

// vr_propimpact_test.qc:470
float VR_PropImp_FtSpeed (float c)
{
	const FnFrame frame (fnum::VR_PropImp_FtSpeed);
	// float(float c) VR_PropImp_FtSpeed = { return 10 + 3 * mod(floor(c / 2), 3); };
	return 10.0f + (3.0f * qc::mod (qbi::floor (c / 2.0f), 3.0f));
}

// vr_propimpact_test.qc:473
void VR_PropImp_FtClear ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PropImp_FtClear);
	if ((G->vr_propimp_ft_mon != G->world) && E (G->vr_propimp_ft_mon)->modelindex)
	{
		bi::remove (G->vr_propimp_ft_mon);
	}
	if ((G->vr_propimp_ft_gun != G->world) && E (G->vr_propimp_ft_gun)->modelindex)
	{
		// (its tank goes with it: VR_FuelTank_Think)
		bi::remove (G->vr_propimp_ft_gun);
	}
	else if ((G->vr_propimp_ft_prop != G->world) && E (G->vr_propimp_ft_prop)->modelindex)
	{
		qc::VR_Carry_Forget (G->vr_propimp_ft_prop);
		bi::remove (G->vr_propimp_ft_prop);
	}
	G->vr_propimp_ft_mon = G->world;
	G->vr_propimp_ft_gun = G->world;
	G->vr_propimp_ft_prop = G->world;
}

// vr_propimpact_test.qc:494
void VR_PropImp_FtStep ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PropImp_FtStep);
	float c = G->vr_propimp_ft_case;
	float tank = qc::mod (c, 2.0f) == 0.0f;
	float ogre = c >= 6.0f;
	float speed = qc::VR_PropImp_FtSpeed (c);
	// (where you stood at the start: you may be pushed about)
	int at = G->vr_propimp_ft_at.ofs ();
	bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (at)->angles.y);
	glm::vec3 fwd = G->v_forward;
	if (G->vr_propimp_ft_phase == 0.0f)
	{
		int oself = G->self.ofs ();
		G->self = Ent (bi::spawn ().ofs ());
		game::self ().set (&qfields::classname,
		                   game::Str (ogre != 0.0f ? qstr::monster_ogre.id () : qstr::monster_army.id ()));
		bi::setorigin (G->self, E (at)->origin + (fwd * 200.0f));
		QSETF (G->self, fld::angles_y, 646474, E (at)->angles.y + 180.0f);
		if (ogre != 0.0f)
		{
			qc::VR_AGR_StockOgre (game::self ());
		}
		else
		{
			qc::monster_army ();
		}
		G->vr_propimp_ft_mon = G->self;
		G->self = Ent (oself);
		if (tank != 0.0f)
		{
			// (a flamethrower lying with its tank)
			G->vr_propimp_ft_gun = qc::VR_ADWeapons_Make (Ent (at), 318.0f, 130.0f);
			G->vr_propimp_ft_prop = qc::VR_FuelTank_Of (G->vr_propimp_ft_gun);
		}
		G->vr_propimp_ft_phase = 1.0f;
		G->vr_propimp_ft_frames = 0.0f;
		return;
	}
	G->vr_propimp_ft_frames = G->vr_propimp_ft_frames + 1.0f;
	int m = G->vr_propimp_ft_mon.ofs ();
	int t = G->vr_propimp_ft_prop.ofs ();
	if (G->vr_propimp_ft_phase == 1.0f)
	{
		if (G->vr_propimp_ft_frames < qk::VR_PROPIMP_FT_SETTLE)
		{
			return;
		}
		glm::vec3 mid = (E (m)->absmin + E (m)->absmax) * 0.5f;
		// (40 units clear of its face)
		glm::vec3 from = mid - (fwd * (E (m)->maxs.x + 40.0f));
		// (both as high: a small crate's middle, a little over the floor)
		from.z = E (m)->absmin.z + 20.0f;
		if (tank != 0.0f)
		{
			if (t == G->world.ofs ())
			{
				bi::bprint (qstr::fueltankhit_no_tank_made_with_the);
				G->vr_propimp_ft_tankdmg = -1.0f;
				G->vr_propimp_ft_tankok = 0.0f;
				G->vr_propimp_ft_phase = 3.0f;
				return;
			}
			qc::VR_Carry_Start (G->self, qk::cVR_MainHand, Ent (t));
			qc::VR_Carry_Forget (Ent (t));
			Ent (t).set (&qfields::carry_player, G->self);
			bi::setorigin (Ent (t), from);
			qc::VR_Carry_Loose (Ent (t));
		}
		else
		{
			t = qc::VR_Crate_TestSpawn (from, 1.0f, 0.0f, 0.0f).ofs ();
			// (off the floor: it would slide on it)
			bi::setorigin (Ent (t), E (t)->origin + glm::vec3 (0.0f, 0.0f, 4.0f));
			Ent (t).set (&qfields::flags, E (t)->flags - (float)((int)E (t)->flags & (int)qk::FL_ONGROUND));
			// (as heavy as the tank)
			Ent (t).set (&qfields::vr_prop_mass, qbi::max_ (0.200000003f, qbi::cvar_hget (G->cvarh_vr_adgun_tank_mass)));
			Ent (t).set (&qfields::carry_player, G->self);
			qc::VR_Carry_Loose (Ent (t));
			G->vr_propimp_ft_prop = Ent (t);
		}
		Ent (t).set (&qfields::vr_spin, glm::vec3 (0.0f, 0.0f, 0.0f));
		Ent (t).set (&qfields::angles, glm::vec3 (0.0f, 0.0f, 0.0f));
		Ent (m).set (&qfields::health, 1000.0f);
		G->vr_propimp_ft_h0 = E (m)->health;
		G->vr_propimp_ft_bursts = G->vr_fueltank_bursts;
		glm::vec3 v0 = fwd * speed;
		v0 = v0 * qc::VRMetersToUnits ();
		qc::VR_Carry_Throw (game::self (), Ent (t), v0);
		bi::dprint (bi::sprintf (qstr::fueltankhit_thrown_from_v_box_v, E (t)->origin, E (t)->mins, E (t)->maxs, mid));
		G->vr_propimp_ft_phase = 2.0f;
		G->vr_propimp_ft_frames = 0.0f;
		return;
	}
	if (G->vr_propimp_ft_phase == 2.0f)
	{
		float hurt = E (m)->health < G->vr_propimp_ft_h0;
		if (!hurt && (E (t)->throwhit == qk::QVR_THROWHIT_NEVER_HIT) && (G->vr_propimp_ft_frames < qk::VR_PROPIMP_FT_GIVEUP))
		{
			return;
		}
		float dmg = hurt != 0.0f ? G->vr_propimp_ft_h0 - E (m)->health
		                         : (G->vr_propimp_ft_frames >= qk::VR_PROPIMP_FT_GIVEUP ? -1.0f : 0.0f);
		float whole = !tank || (E (t)->modelindex && (E (t)->health == E (t)->max_health) &&
		                        (G->vr_fueltank_bursts == G->vr_propimp_ft_bursts));
		int ternary_77522 = tank != 0.0f ? qstr::fuel_tank.id () : qstr::small_crate.id ();
		int t1 = QI (bi::propvalue (Ent (t), qstr::mass));
		bi::sprintf (qstr::fueltankhit_s_1f_kg_at_g,
		             ternary_77522,
		             t1,
		             speed,
		             ogre != 0.0f ? qstr::ogre.id () : qstr::grunt.id ());
		t1 = QI (F (OFS_RETURN));
		int ternary_77524 = dmg < 0.0f ? qstr::no_hit.id () : bi::sprintf (qstr::n1f_damage, dmg).id ();
		bi::sprintf (qstr::s_after_g_frames_s,
		             ternary_77524,
		             G->vr_propimp_ft_frames,
		             tank != 0.0f ? (whole != 0.0f ? qstr::the_tank_whole.id () : qstr::the_tank_hurt_or_burst.id ())
		                          : qstr::empty.id ());
		float t0 = F (OFS_RETURN);
		bi::sprintf (qstr::it_at_v_the_monster_s, E (t)->origin, (E (m)->absmin + E (m)->absmax) * 0.5f);
		bi::bprint (bi::strcat (Str (t1), Str (QI (bi::strcat (Str (QI (t0)), Str (QI (F (OFS_RETURN)))).bits ()))));
		if (tank != 0.0f)
		{
			G->vr_propimp_ft_tankdmg = dmg;
			G->vr_propimp_ft_tankok = whole;
		}
		else
		{
			float ratio = dmg > 0.0f ? G->vr_propimp_ft_tankdmg / dmg : 0.0f;
			float ok = (G->vr_propimp_ft_tankdmg > 0.0f) && G->vr_propimp_ft_tankok &&
			           ((dmg <= 0.0f) || ((ratio >= 0.300000012f) && (ratio <= 3.0f)));
			int ternary_77530 = ogre != 0.0f ? qstr::ogre.id () : qstr::grunt.id ();
			int ternary_77531 = dmg > 0.0f ? qstr::empty.id () : qstr::the_crate_missed.id ();
			bi::bprint (bi::sprintf (qstr::fueltankhit_s_at_g_m_s,
			                         ternary_77530,
			                         speed,
			                         G->vr_propimp_ft_tankdmg,
			                         dmg,
			                         ratio,
			                         ternary_77531,
			                         ok != 0.0f ? qstr::passed.id () : qstr::failed.id ()));
			qc::VR_Test_Count (ok);
		}
		G->vr_propimp_ft_phase = 3.0f;
	}
	qc::VR_PropImp_FtClear ();
	G->vr_propimp_ft_case = G->vr_propimp_ft_case + 1.0f;
	G->vr_propimp_ft_phase = 0.0f;
	if (G->vr_propimp_ft_case >= 12.0f)
	{
		G->vr_propimp_ft_on = 0.0f;
		bi::cvar_set (qstr::vr_adgun_tank_rope, Str (QI (bi::ftos (G->vr_propimp_ft_rope).bits ())));
		qc::VR_Test_Verdict ();
	}
}

// vr_propimpact_test.qc:650
float VR_PropImp_FhSpeed (float c)
{
	const FnFrame frame (fnum::VR_PropImp_FhSpeed);
	// float(float c) VR_PropImp_FhSpeed = { return c < 6 ? 13 + 3 * floor(c / 2) : 13; };
	if (c < 6.0f)
	{
		return 13.0f + (3.0f * qbi::floor (c / 2.0f));
	}
	return 13.0f;
}

// vr_propimpact_test.qc:654
Ent VR_PropImp_FhFlail ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PropImp_FhFlail);
	int w = bi::find (G->world, fld::classname, qstr::thrown_weapon).ofs ();
	while (frame.turn () && w)
	{
		if (qc::VR_FlailHead_IsFlail (Ent (w)) && (E (w)->vr_drop_born == G->time))
		{
			return Ent (w);
		}
		w = bi::find (Ent (w), fld::classname, qstr::thrown_weapon).ofs ();
	}
	return G->world;
}

// vr_propimpact_test.qc:667
Ent VR_PropImp_FhRemake (Ent w, Ent xFrom)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PropImp_FhRemake);
	int h = qc::VR_FlailHead_Of (w).ofs ();
	if (h)
	{
		w.set (&qfields::vr_fuellink, G->world);
		bi::remove (Ent (h));
	}
	qc::VR_FlailHead_Attach (w, xFrom);
	return qc::VR_FlailHead_Of (w);
}

// vr_propimpact_test.qc:679
void VR_PropImp_FhClear ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PropImp_FhClear);
	if ((G->vr_propimp_fh_mon != G->world) && E (G->vr_propimp_fh_mon)->modelindex)
	{
		bi::remove (G->vr_propimp_fh_mon);
	}
	if ((G->vr_propimp_fh_gun != G->world) && E (G->vr_propimp_fh_gun)->modelindex)
	{
		// (its head goes with it: VR_FlailHead_Think)
		bi::remove (G->vr_propimp_fh_gun);
	}
	else if ((G->vr_propimp_fh_prop != G->world) && E (G->vr_propimp_fh_prop)->modelindex)
	{
		qc::VR_Carry_Forget (G->vr_propimp_fh_prop);
		bi::remove (G->vr_propimp_fh_prop);
	}
	G->vr_propimp_fh_mon = G->world;
	G->vr_propimp_fh_gun = G->world;
	G->vr_propimp_fh_prop = G->world;
}

// vr_propimpact_test.qc:700
void VR_PropImp_FhStep ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PropImp_FhStep);
	float c = G->vr_propimp_fh_case;
	float crate = (c < 6.0f) && (qc::mod (c, 2.0f) == 1.0f);
	float onYou = c == 7.0f;
	float speed = qc::VR_PropImp_FhSpeed (c);
	float m2u = qc::VRMetersToUnits ();
	int at = G->vr_propimp_fh_at.ofs ();
	bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (at)->angles.y);
	glm::vec3 fwd = G->v_forward;
	glm::vec3 right = G->v_right;
	if (G->vr_propimp_fh_phase == 0.0f)
	{
		if (!QI (onYou))
		{
			int oself = G->self.ofs ();
			G->self = Ent (bi::spawn ().ofs ());
			game::self ().set (&qfields::classname, qstr::monster_army);
			bi::setorigin (G->self, E (at)->origin + (fwd * 200.0f));
			QSETF (G->self, fld::angles_y, 646860, E (at)->angles.y + 180.0f);
			qc::monster_army ();
			G->vr_propimp_fh_mon = G->self;
			G->self = Ent (oself);
		}
		if (!QI (crate))
		{
			// (the death sergeant's flail lying with its head)
			qc::VR_ADWeapons_Make (Ent (at), 346.0f, onYou != 0.0f ? 60.0f : 130.0f);
			G->vr_propimp_fh_gun = qc::VR_PropImp_FhFlail ();
			G->vr_propimp_fh_prop = qc::VR_FlailHead_Of (G->vr_propimp_fh_gun);
		}
		G->vr_propimp_fh_phase = 1.0f;
		G->vr_propimp_fh_frames = 0.0f;
		return;
	}
	G->vr_propimp_fh_frames = G->vr_propimp_fh_frames + 1.0f;
	int m = G->vr_propimp_fh_mon.ofs ();
	int target = onYou != 0.0f ? G->self.ofs () : m;
	int t = G->vr_propimp_fh_prop.ofs ();
	int w = G->vr_propimp_fh_gun.ofs ();
	if (G->vr_propimp_fh_phase == 1.0f)
	{
		if (G->vr_propimp_fh_frames < qk::VR_PROPIMP_FT_SETTLE)
		{
			return;
		}
		glm::vec3 mid = onYou != 0.0f ? E (G->self)->origin + glm::vec3 (0.0f, 0.0f, 8.0f)
		                              : (E (m)->absmin + E (m)->absmax) * 0.5f;
		glm::vec3 from = onYou != 0.0f
		                     ? (E (G->self)->origin + (fwd * (E (G->self)->maxs.x + 40.0f))) + glm::vec3 (0.0f, 0.0f, 8.0f)
		                     : mid - (fwd * (E (m)->maxs.x + 40.0f));
		if (!QI (onYou))
		{
			from.z = E (m)->absmin.z + 20.0f;
		}
		if (!crate && ((w == G->world.ofs ()) || (t == G->world.ofs ())))
		{
			bi::bprint (bi::sprintf (qstr::flailhead_hit_case_g_no_flail, c));
			G->vr_test_fail = G->vr_test_fail + 1.0f;
			G->vr_propimp_fh_phase = 3.0f;
			return;
		}
		glm::vec3 vel = (fwd * speed) * m2u;
		if (crate != 0.0f)
		{
			t = qc::VR_Crate_TestSpawn (from, 1.0f, 0.0f, 0.0f).ofs ();
			bi::setorigin (Ent (t), E (t)->origin + glm::vec3 (0.0f, 0.0f, 4.0f));
			Ent (t).set (&qfields::flags, E (t)->flags - (float)((int)E (t)->flags & (int)qk::FL_ONGROUND));
			// (as heavy as the head)
			Ent (t).set (&qfields::vr_prop_mass, qbi::max_ (0.200000003f, qbi::cvar_hget (G->cvarh_vr_flail_mass)));
			G->vr_propimp_fh_prop = Ent (t);
		}
		else if (c == 7.0f)
		{
			bi::setorigin (Ent (w), (E (G->self)->origin + (right * 48.0f)) + (fwd * 24.0f));
			vel = glm::vec3 (0.0f, 0.0f, 0.0f) - vel;
			// (where the engine left your hand's head, flying back at you)
			game::self ().set (&qfields::vr_flail_head, from);
			game::self ().set (&qfields::vr_flail_headvel, vel);
			t = qc::VR_PropImp_FhRemake (Ent (w), G->self).ofs ();
			G->vr_propimp_fh_prop = Ent (t);
		}
		else if (c >= 8.0f)
		{
			// (the handle at its feet: dropped)
			bi::setorigin (Ent (w), (E (m)->origin + (right * 4.0f)) + glm::vec3 (0.0f, 0.0f, 8.0f));
			// (9 its drop: its grace; 8 none: the control)
			t = qc::VR_PropImp_FhRemake (Ent (w), Ent (c == 9.0f ? m : G->world.ofs ())).ofs ();
			G->vr_propimp_fh_prop = Ent (t);
			vel = (qbi::normalize (mid - E (t)->origin) * speed) * m2u;
		}
		else
		{
			bi::setorigin (Ent (t), from);
		}
		if (t == G->world.ofs ())
		{
			bi::bprint (bi::sprintf (qstr::flailhead_hit_case_g_no_head, c));
			G->vr_test_fail = G->vr_test_fail + 1.0f;
			G->vr_propimp_fh_phase = 3.0f;
			return;
		}
		Ent (t).set (&qfields::vr_spin, glm::vec3 (0.0f, 0.0f, 0.0f));
		if (c == 6.0f)
		{
			qc::VR_Carry_Start (G->self, qk::cVR_MainHand, Ent (t));
			qc::VR_Carry_Forget (Ent (t));
			Ent (t).set (&qfields::carry_player, G->self);
			qc::VR_Carry_Loose (Ent (t));
			qc::VR_Carry_Throw (game::self (), Ent (t), vel);
			// (flung: no hand's throw)
		}
		else
		{
			Ent (t).set (&qfields::velocity, vel);
		}
		Ent (target).set (&qfields::health, 1000.0f);
		G->vr_propimp_fh_h0 = E (target)->health;
		float ternary_77534 = E (t)->vr_prop_mass > 0.0f ? E (t)->vr_prop_mass : bi::propvalue (Ent (t), qstr::mass);
		G->vr_propimp_fh_mass = ternary_77534;
		G->vr_propimp_fh_last = E (target)->health;
		G->vr_propimp_fh_hits = 0.0f;
		G->vr_propimp_fh_first = -1.0f;
		G->vr_propimp_fh_spared0 = G->vr_flailhead_spared;
		bi::dprint (bi::sprintf (qstr::flailhead_hit_case_g_from_v, c, E (t)->origin, vel, mid));
		G->vr_propimp_fh_phase = 2.0f;
		G->vr_propimp_fh_frames = 0.0f;
		return;
	}
	if (G->vr_propimp_fh_phase == 2.0f)
	{
		if (E (target)->health < G->vr_propimp_fh_last)
		{
			G->vr_propimp_fh_hits = G->vr_propimp_fh_hits + 1.0f;
			if (G->vr_propimp_fh_first < 0.0f)
			{
				G->vr_propimp_fh_first = G->vr_propimp_fh_frames;
			}
		}
		G->vr_propimp_fh_last = E (target)->health;
		if (G->vr_propimp_fh_first >= 0.0f
		        ? QI (G->vr_propimp_fh_frames < (G->vr_propimp_fh_first + qk::VR_PROPIMP_FH_AFTER))
		        : QI (G->vr_propimp_fh_frames < qk::VR_PROPIMP_FH_GIVEUP))
		{
			return;
		}
		float dmg = G->vr_propimp_fh_h0 - E (target)->health;
		float spared = G->vr_flailhead_spared - G->vr_propimp_fh_spared0;
		int what = crate != 0.0f ? qstr::small_crate.id () : qstr::flail_head.id ();
		int how = c == 6.0f ? qstr::thrown.id () : qstr::flung.id ();
		int into = onYou != 0.0f ? qstr::you.id () : qstr::a_grunt.id ();
		if (c == 7.0f)
		{
			what = qstr::your_hand_s_flail_head.id ();
		}
		if (c == 9.0f)
		{
			what = qstr::its_own_dropped_flail_head.id ();
		}
		bi::bprint (bi::sprintf (qstr::flailhead_hit_s_1f_kg_s, what, G->vr_propimp_fh_mass, how, speed, into));
		bi::bprint (bi::sprintf (qstr::n1f_damage_g_hits_g_spared, dmg, G->vr_propimp_fh_hits, spared));
		float ok = -1.0f;
		if ((c < 6.0f) && (!crate))
		{
			G->vr_propimp_fh_headdmg = dmg;
			G->vr_propimp_fh_headhits = G->vr_propimp_fh_hits;
		}
		else if (crate != 0.0f)
		{
			float ratio = dmg > 0.0f ? G->vr_propimp_fh_headdmg / dmg : 0.0f;
			ok = ((G->vr_propimp_fh_headdmg > 0.0f) && (G->vr_propimp_fh_headhits == 1.0f)) &&
			     (dmg <= 0.0f || ((ratio >= 0.300000012f) && (ratio <= 3.0f)));
			int ternary_77547 = dmg > 0.0f ? qstr::empty.id () : qstr::the_crate_missed.id ();
			bi::bprint (bi::sprintf (qstr::flailhead_hit_flung_at_g_m,
			                         speed,
			                         G->vr_propimp_fh_headdmg,
			                         G->vr_propimp_fh_headhits,
			                         dmg,
			                         ratio,
			                         ternary_77547,
			                         ok != 0.0f ? qstr::passed.id () : qstr::failed.id ()));
		}
		else if ((c == 6.0f) || (c == 8.0f))
		{
			ok = (dmg > 0.0f) && (G->vr_propimp_fh_hits == 1.0f);
		}
		else
		{
			ok = dmg <= 0.0f;
		}
		if (ok >= 0.0f)
		{
			if (!QI (crate))
			{
				bi::bprint (
				    bi::sprintf (qstr::flailhead_hit_case_g_s_nl, c, ok != 0.0f ? qstr::passed.id () : qstr::failed.id ()));
			}
			qc::VR_Test_Count (ok);
		}
		G->vr_propimp_fh_phase = 3.0f;
	}
	if (onYou != 0.0f)
	{
		game::self ().set (&qfields::health, G->vr_propimp_fh_health);
	}
	qc::VR_PropImp_FhClear ();
	G->vr_propimp_fh_case = G->vr_propimp_fh_case + 1.0f;
	G->vr_propimp_fh_phase = 0.0f;
	if (G->vr_propimp_fh_case >= 10.0f)
	{
		G->vr_propimp_fh_on = 0.0f;
		bi::cvar_set (qstr::vr_flail_chain, Str (QI (bi::ftos (G->vr_propimp_fh_chain).bits ())));
		qc::VR_Test_Verdict ();
	}
}

// vr_propimpact_test.qc:912
void VR_PropImp_MtClear ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PropImp_MtClear);
	if ((G->vr_propimp_mt_mon != G->world) && E (G->vr_propimp_mt_mon)->modelindex)
	{
		bi::remove (G->vr_propimp_mt_mon);
	}
	if ((G->vr_propimp_mt_mag != G->world) && E (G->vr_propimp_mt_mag)->modelindex)
	{
		qc::VR_Carry_Forget (G->vr_propimp_mt_mag);
		bi::remove (G->vr_propimp_mt_mag);
	}
	G->vr_propimp_mt_mon = G->world;
	G->vr_propimp_mt_mag = G->world;
}

// vr_propimpact_test.qc:928
void VR_PropImp_MtStep ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PropImp_MtStep);
	float c = G->vr_propimp_mt_case;
	bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (G->vr_propimp_mt_at)->angles.y);
	glm::vec3 fwd = G->v_forward;
	if (G->vr_propimp_mt_phase == 0.0f)
	{
		int oself = G->self.ofs ();
		G->self = Ent (bi::spawn ().ofs ());
		game::self ().set (&qfields::classname, qstr::monster_army);
		bi::setorigin (G->self, E (G->vr_propimp_mt_at)->origin + (fwd * 200.0f));
		QSETF (G->self, fld::angles_y, 647267, E (G->vr_propimp_mt_at)->angles.y + 180.0f);
		qc::monster_army ();
		G->vr_propimp_mt_mon = G->self;
		G->self = Ent (oself);
		G->vr_propimp_mt_phase = 1.0f;
		G->vr_propimp_mt_frames = 0.0f;
		return;
	}
	G->vr_propimp_mt_frames = G->vr_propimp_mt_frames + 1.0f;
	int m = G->vr_propimp_mt_mon.ofs ();
	int t = G->vr_propimp_mt_mag.ofs ();
	if (G->vr_propimp_mt_phase == 1.0f)
	{
		if (G->vr_propimp_mt_frames < qk::VR_PROPIMP_FT_SETTLE)
		{
			return;
		}
		glm::vec3 mid = (E (m)->absmin + E (m)->absmax) * 0.5f;
		glm::vec3 from = mid - (fwd * (E (m)->maxs.x + 40.0f));
		t = qc::VR_Reload_MakeRound (c == 0.0f ? WID_NAILGUN : (c == 1.0f ? WID_SUPER_NAILGUN : WID_LIGHTNING),
		                             c == 2.0f ? qk::AID_CELLS : qk::AID_NAILS,
		                             20.0f,
		                             from,
		                             glm::vec3 (0.0f, 0.0f, 0.0f))
		        .ofs ();
		G->vr_propimp_mt_mag = Ent (t);
		// (let go of by this player's hand: VR_Carry_Loose)
		Ent (t).set (&qfields::carry_player, G->self);
		qc::VR_Carry_Loose (Ent (t));
		Ent (t).set (&qfields::vr_spin, glm::vec3 (0.0f, 0.0f, 0.0f));
		G->vr_propimp_mt_h0 = E (m)->health;
		glm::vec3 v0 = fwd * qk::VR_PROPIMP_MT_SPEED;
		v0 = v0 * qc::VRMetersToUnits ();
		qc::VR_Carry_Throw (game::self (), Ent (t), v0);
		G->vr_propimp_mt_phase = 2.0f;
		G->vr_propimp_mt_frames = 0.0f;
		return;
	}
	float hurt = E (m)->health < G->vr_propimp_mt_h0;
	if (!hurt && (E (t)->throwhit == qk::QVR_THROWHIT_NEVER_HIT) && (G->vr_propimp_mt_frames < qk::VR_PROPIMP_FT_GIVEUP))
	{
		return;
	}
	float dmg = G->vr_propimp_mt_h0 - E (m)->health;
	float flinch = E (m)->vr_hr_until > G->time;
	float pain = qbi::max_ (0.0f, E (m)->pain_finished - G->time);
	float ok = (dmg >= 0.5f) && (dmg <= 2.0f) && (flinch || (pain > 0.0f));
	float t0 = bi::propvalue (Ent (t), qstr::mass);
	bi::propvalue (Ent (t), qstr::throw_dmg);
	bi::sprintf (qstr::magthrow_s_2f_kg_throw_damage, E (t)->model.bits (), t0, F (OFS_RETURN), qk::VR_PROPIMP_MT_SPEED);
	int t1 = QI (F (OFS_RETURN));
	bi::sprintf (qstr::n1f_damage_after_g_frames_flinch,
	             dmg,
	             G->vr_propimp_mt_frames,
	             flinch,
	             pain,
	             ok != 0.0f ? qstr::passed.id () : qstr::failed.id ());
	bi::bprint (bi::strcat (Str (t1), Str (QI (F (OFS_RETURN)))));
	qc::VR_Test_Count (ok);
	qc::VR_PropImp_MtClear ();
	G->vr_propimp_mt_case = G->vr_propimp_mt_case + 1.0f;
	G->vr_propimp_mt_phase = 0.0f;
	if (G->vr_propimp_mt_case >= 3.0f)
	{
		G->vr_propimp_mt_on = 0.0f;
		qc::VR_Test_Verdict ();
	}
}

// vr_propimpact_test.qc:1032
Str VR_GT_PropName (float xPk)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_GT_PropName);
	int ternary, ternary_77501;
	if (xPk == 0.0f)
	{
		ternary = qstr::barrel.id ();
		return Str (ternary);
	}
	if (xPk == 1.0f)
	{
		ternary_77501 = qstr::small_crate.id ();
	}
	else
	{
		ternary_77501 = qstr::large_crate.id ();
	}
	ternary = ternary_77501;
	return Str (ternary);
}

// vr_propimpact_test.qc:1037
float VR_GT_PropMass (float xPk)
{
	const FnFrame frame (fnum::VR_GT_PropMass);
	float ternary, ternary_77501;
	// (props.txt; printed by the row against VR_Thrown_Mass)
	if (xPk == 0.0f)
	{
		ternary = 30.0f;
		return ternary;
	}
	if (xPk == 1.0f)
	{
		ternary_77501 = 40.0f;
	}
	else
	{
		ternary_77501 = 65.0f;
	}
	ternary = ternary_77501;
	return ternary;
}

// vr_propimpact_test.qc:1042
Str VR_GT_WeaponName (float xW)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_GT_WeaponName);
	int ternary, ternary_77501, ternary_77502, ternary_77503;
	if (xW == 0.0f)
	{
		ternary = qstr::fist.id ();
		return Str (ternary);
	}
	if (xW == 1.0f)
	{
		ternary_77501 = qstr::axe.id ();
	}
	else
	{
		if (xW == 2.0f)
		{
			ternary_77502 = qstr::crowbar.id ();
		}
		else
		{
			if (xW == 3.0f)
			{
				ternary_77503 = qstr::knight_s_sword.id ();
			}
			else
			{
				ternary_77503 = qstr::war_hammer.id ();
			}
			ternary_77502 = ternary_77503;
		}
		ternary_77501 = ternary_77502;
	}
	ternary = ternary_77501;
	return Str (ternary);
}

// vr_propimpact_test.qc:1048
float VR_GT_WeaponDamage (float xW)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_GT_WeaponDamage);
	float ternary_77506, ternary_77507, ternary_77508;
	int ternary;
	if (xW == 0.0f)
	{
		ternary = qstr::progs_hand_mdl.id ();
	}
	else
	{
		ternary = xW == 1.0f
		              ? qstr::progs_v_axe_mdl.id ()
		              : (xW == 2.0f ? qstr::progs_v_crowbar_mdl.id ()
		                            : (xW == 3.0f ? qstr::progs_v_ksword_mdl.id () : qstr::progs_v_hammer_mdl.id ()));
	}
	int model = ternary;
	if (xW == 0.0f)
	{
		ternary_77506 = qbi::cvar_hget (G->cvarh_vr_dmg_fist) * qbi::cvar_hget (G->cvarh_vr_melee_punch_mult);
	}
	else
	{
		if (xW == 1.0f)
		{
			ternary_77507 = qbi::cvar_hget (G->cvarh_vr_dmg_axe);
		}
		else
		{
			if (xW == 2.0f)
			{
				ternary_77508 = qbi::cvar_hget (G->cvarh_vr_crowbar_damage);
			}
			else
			{
				ternary_77508 = xW == 3.0f ? 30.0f * qbi::cvar_hget (G->cvarh_vr_sword_damage_mult)
				                           : (30.0f * qbi::cvar_hget (G->cvarh_vr_sword_damage_mult)) *
				                                 qbi::cvar_hget (G->cvarh_vr_admelee_heavy_damage);
			}
			ternary_77507 = ternary_77508;
		}
		ternary_77506 = ternary_77507;
	}
	float base = ternary_77506;
	float t0 = base * bi::weaponvalue (Str (model), qstr::w_meleedmg);
	t0 = t0 * bi::weightdamage (bi::weaponvalue (Str (model), qstr::w_mass));
	return t0 * qbi::cvar_hget (G->cvarh_vr_melee_dmg_multiplier);
}

// vr_propimpact_test.qc:1061
float VR_GT_Row (float n)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_GT_Row);
	float t0;
	G->vr_gt_quad = 0.0f;
	G->vr_gt_dmg = 0.0f;
	G->vr_gt_hands = 1.0f;
	G->vr_gt_speed = 0.0f;
	if (n < qk::VR_GT_MELEE_ROWS)
	{
		float w = qbi::floor (n / 5.0f);
		float s = qc::mod (n, 5.0f);
		float strength = s == 0.0f
		                     ? 0.75f
		                     : (s == 1.0f
		                            ? 1.0f
		                            : (s == 2.0f
		                                   ? 1.75f
		                                   : (s == 3.0f ? 2.25f : 2.25f * qbi::cvar_hget (G->cvarh_vr_counter_damage))));
		int how = s == 0.0f ? qstr::light.id ()
		                    : (s == 1.0f ? qstr::firm.id ()
		                                 : (s == 2.0f ? qstr::hardest.id ()
		                                              : (s == 3.0f ? qstr::hardest_at_the_head.id ()
		                                                           : qstr::a_counter_hardest_at_the_head.id ())));
		G->vr_gt_kind = 0.0f;
		G->vr_gt_dmg = qc::VR_GT_WeaponDamage (w) * strength;
		int t90 = qc::VR_GT_WeaponName (w).id ();
		G->vr_gt_name = game::Str (bi::sprintf (qstr::s_s_x_2f, QF (t90), how, strength).id ());
		return 1.0f;
	}
	n = n - qk::VR_GT_MELEE_ROWS;
	if (n < qk::VR_GT_QUAD_ROWS)
	{
		float qw = qbi::floor (n / 2.0f);
		float qs = qc::mod (n, 2.0f) != 0.0f ? 1.75f : 1.0f;
		G->vr_gt_kind = 0.0f;
		G->vr_gt_quad = 1.0f;
		t0 = qc::VR_GT_WeaponDamage (qw) * qs;
		G->vr_gt_dmg = t0 * qbi::cvar_hget (G->cvarh_vr_quad_melee_damage);
		int t91 = qc::VR_GT_WeaponName (qw).id ();
		G->vr_gt_name = game::Str (bi::sprintf (qstr::s_under_quad_x_2f, QF (t91), qs).id ());
		return 1.0f;
	}
	n = n - qk::VR_GT_QUAD_ROWS;
	if (n < qk::VR_GT_THROW_ROWS)
	{
		G->vr_gt_kind = 1.0f;
		G->vr_gt_pk = qbi::floor (n / 10.0f);
		float t = qc::mod (n, 10.0f);
		G->vr_gt_hands = t >= 5.0f ? 2.0f : 1.0f;
		float i = qc::mod (t, 5.0f);
		G->vr_gt_speed = i == 0.0f ? 3.0f : (i == 1.0f ? 5.0f : (i == 2.0f ? 7.0f : (i == 3.0f ? 9.0f : 12.0f)));
		float t1 = qc::VR_GT_PropName (G->vr_gt_pk).bits ();
		G->vr_gt_name = game::Str (
		    bi::sprintf (qstr::s_thrown_g_hand_s_g,
		                 t1,
		                 G->vr_gt_hands,
		                 G->vr_gt_hands > 1.0f ? qstr::s.id () : qstr::empty.id (),
		                 G->vr_gt_speed)
		        .id ());
		return 1.0f;
	}
	n = n - qk::VR_GT_THROW_ROWS;
	if (n < qk::VR_GT_FLUNG_ROWS)
	{
		G->vr_gt_kind = 2.0f;
		G->vr_gt_pk = qbi::floor (n / 3.0f);
		float f = qc::mod (n, 3.0f);
		G->vr_gt_speed = f == 0.0f ? 8.0f : (f == 1.0f ? 12.0f : 20.0f);
		int t92 = qc::VR_GT_PropName (G->vr_gt_pk).id ();
		G->vr_gt_name = game::Str (bi::sprintf (qstr::s_falling_or_flung_g_m, QF (t92), G->vr_gt_speed).id ());
		return 1.0f;
	}
	n = n - qk::VR_GT_FLUNG_ROWS;
	if (n < qk::VR_GT_BODY_ROWS)
	{
		G->vr_gt_kind = 3.0f;
		G->vr_gt_pk = n;
		G->vr_gt_hands = 2.0f;
		G->vr_gt_speed = 7.0f;
		int t93 = qc::VR_GT_PropName (n).id ();
		G->vr_gt_name = game::Str (bi::sprintf (qstr::s_thrown_onto_a_body_just, QF (t93)).id ());
		return 1.0f;
	}
	n = n - qk::VR_GT_BODY_ROWS;
	if (n < qk::VR_GT_SLAM_ROWS)
	{
		G->vr_gt_kind = 4.0f;
		G->vr_gt_pk = qbi::floor (n / 2.0f);
		float by = qc::mod (n, 2.0f) != 0.0f ? 2.0f : 1.0f;
		t0 = qbi::cvar_hget (G->cvarh_vr_dmg_fist);
		t0 = t0 * qbi::cvar_hget (G->cvarh_vr_carry_melee_mult);
		t0 = t0 * bi::weightdamage (qc::VR_GT_PropMass (G->vr_gt_pk));
		G->vr_gt_dmg = ((t0 * qbi::cvar_hget (G->cvarh_vr_melee_dmg_multiplier)) * by) *
		               qbi::cvar_hget (G->cvarh_vr_carry_slam_damage);
		int t94 = qc::VR_GT_PropName (G->vr_gt_pk).id ();
		G->vr_gt_name = game::Str (bi::sprintf (qstr::s_slammed_down_speed_x_g, QF (t94), by).id ());
		return 1.0f;
	}
	return 0.0f;
}

// vr_propimpact_test.qc:1136
Ent VR_GT_MakeProp (float xPk, glm::vec3 xAt)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_GT_MakeProp);
	if (xPk > 0.0f)
	{
		int c = qc::VR_Crate_TestSpawn (xAt, xPk, 0.0f, 0.0f).ofs ();
		Ent (c).set (&qfields::flags, E (c)->flags - (float)((int)E (c)->flags & (int)qk::FL_ONGROUND));
		return Ent (c);
	}
	int os = G->self.ofs ();
	G->self = Ent (bi::spawn ().ofs ());
	bi::setorigin (G->self, xAt);
	qc::vr_barrel (game::self ());
	int b = G->self.ofs ();
	G->self = Ent (os);
	Ent (b).set (&qfields::flags, E (b)->flags - (float)((int)E (b)->flags & (int)qk::FL_ONGROUND));
	return Ent (b);
}

// vr_propimpact_test.qc:1154
void VR_GT_Clear ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_GT_Clear);
	if ((G->vr_gt_prop != G->world) && E (G->vr_gt_prop)->modelindex)
	{
		qc::VR_Carry_Forget (G->vr_gt_prop);
		bi::remove (G->vr_gt_prop);
	}
	if ((G->vr_gt_mon != G->world) && E (G->vr_gt_mon)->modelindex)
	{
		bi::remove (G->vr_gt_mon);
	}
	G->vr_gt_prop = G->world;
	G->vr_gt_mon = G->world;
}

// vr_propimpact_test.qc:1170
float VR_GT_Deliver (Ent m)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_GT_Deliver);
	float mean = G->vr_gt_dmg;
	glm::vec3 dir = qbi::normalize (E (m)->origin - E (G->self)->origin);
	if (G->vr_gt_kind == 0.0f)
	{
		if (G->vr_gt_quad != 0.0f)
		{
			game::self ().set (&qfields::super_damage_finished, G->time + 1.0f);
			mean = mean * 4.0f;
		}
		qc::VR_Hit_Begin (qk::QVR_HITKIND_MELEE, qk::cVR_MainHand, E (m)->origin, dir);
		qc::T_DamageImpl (m, G->self, G->self, G->vr_gt_dmg, 1.0f);
		qc::VR_Hit_End ();
		game::self ().set (&qfields::super_damage_finished, 0.0f);
		return mean;
	}
	int pr = qc::VR_GT_MakeProp (G->vr_gt_pk,
	                             E (m)->origin + (G->vr_gt_kind == 2.0f ? glm::vec3 (0.0f, 0.0f, 80.0f)
	                                                                    : glm::vec3 (0.0f, 0.0f, 8.0f)))
	             .ofs ();
	if (G->vr_gt_kind != 2.0f)
	{
		glm::vec3 v0 = E (m)->origin;
		v0 = v0 - (dir * (16.0f + (qbi::vlen (E (pr)->maxs - E (pr)->mins) * 0.400000006f)));
		bi::setorigin (Ent (pr),
		               v0 - (glm::vec3 (0.0f, 0.0f, 1.0f) * (((E (pr)->maxs.z + E (pr)->mins.z) * 0.5f) - 12.0f)));
	}
	G->vr_gt_prop = Ent (pr);
	if (G->vr_gt_kind == 4.0f)
	{
		// (still in the hands as it lands: VR_Crate_SlamFrame)
		Ent (pr).set (&qfields::carry_player, G->self);
		qc::T_Damage (m, Ent (pr), G->self, G->vr_gt_dmg);
		Ent (pr).set (&qfields::carry_player, G->world);
		return mean;
	}
	float m2u = qc::VRMetersToUnits ();
	if (G->vr_gt_kind == 2.0f)
	{
		Ent (pr).set (&qfields::throwhit, qk::QVR_THROWHIT_HIT);
		Ent (pr).set (&qfields::owner, G->world);
		Ent (pr).set (&qfields::velocity, (glm::vec3 (0.0f, 0.0f, -1.0f) * G->vr_gt_speed) * m2u);
		Ent (pr).set (&qfields::carry_letgo, G->self);
		Ent (pr).set (&qfields::carry_letgo_time, G->time);
		float least = qbi::max_ (1.0f, qbi::cvar_hget (G->cvarh_vr_prop_impact_min_speed) * m2u);
		float t0 = qbi::cvar_hget (G->cvarh_vr_carry_throw_damage);
		t0 = t0 * bi::propvalue (Ent (pr), qstr::throw_dmg);
		t0 = t0 * qbi::cvar_hget (G->cvarh_vr_prop_impact_mult);
		t0 = t0 * qbi::min_ ((G->vr_gt_speed * m2u) / least, qbi::cvar_hget (G->cvarh_vr_prop_impact_speed_max));
		mean = t0 * qc::VR_Prop_ImpactWeight (qc::VR_Thrown_Mass (Ent (pr)));
	}
	else
	{
		Ent (pr).set (&qfields::throwhit, qk::QVR_THROWHIT_NEVER_HIT);
		Ent (pr).set (&qfields::owner, G->self);
		Ent (pr).set (&qfields::carry_thrown, G->time);
		Ent (pr).set (&qfields::throwdmgspeed, qc::VR_Throw_DmgSpeed ());
		Ent (pr).set (&qfields::vr_throw_2h, G->vr_gt_hands > 1.0f);
		qc::SetThrownWeaponBaseDamage (Ent (pr), qbi::cvar_hget (G->cvarh_vr_carry_throw_damage));
		Ent (pr).set (&qfields::velocity, (dir * G->vr_gt_speed) * m2u);
		mean = qc::VR_Thrown_Damage (Ent (pr), G->vr_gt_speed * m2u);
	}
	int os = G->self.ofs ();
	int oo = G->other.ofs ();
	G->self = Ent (pr);
	G->other = m;
	qc::VR_SolidProp_Impact (G->vr_gt_speed);
	G->self = Ent (os);
	G->other = Ent (oo);
	return mean;
}

// vr_propimpact_test.qc:1240
void VR_GT_Step ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_GT_Step);
	int ternary_77506, t1;
	int m = G->vr_gt_mon.ofs ();
	G->vr_gt_frames = G->vr_gt_frames + 1.0f;
	if (G->vr_gt_phase == 0.0f)
	{
		qc::VR_GT_Clear ();
		if (!QI (qc::VR_GT_Row (G->vr_gt_row)))
		{
			G->vr_gt_on = 0.0f;
			// VR_Test_Check(vr_gt_gibbed_throw == 0, sprintf("an ordinary throw, fall or fling of a barrel or a crate never gibs (%g of %g did)", vr_gt_gibbed_throw, vr_gt_ro
			float t0 = G->vr_gt_gibbed_throw == 0.0f;
			bi::sprintf (qstr::an_ordinary_throw_fall_or_fling, G->vr_gt_gibbed_throw, G->vr_gt_rows_throw);
			qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
			// VR_Test_Check(vr_gt_gibbed_light == 0, sprintf("a fist's, axe's or crowbar's blow to the body never gibs at full health or wounded (%g of %g did)", vr_gt_gibbed
			t0 = G->vr_gt_gibbed_light == 0.0f;
			bi::sprintf (qstr::a_fist_s_axe_s_or, G->vr_gt_gibbed_light, G->vr_gt_rows_light);
			qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
			t0 = G->vr_gt_gibbed_quad > 0.0f;
			bi::sprintf (qstr::quad_still_gibs_g_of_g, G->vr_gt_gibbed_quad, G->vr_gt_rows_quad);
			qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
			t0 = G->vr_gt_gibbed_top > 0.0f;
			bi::sprintf (qstr::the_very_strongest_blows_still_gib, G->vr_gt_gibbed_top, G->vr_gt_rows_top);
			qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
			qc::VR_Test_Verdict ();
			return;
		}
		int oself = G->self.ofs ();
		G->self = Ent (bi::spawn ().ofs ());
		game::self ().set (&qfields::classname, qstr::monster_army);
		bi::setorigin (G->self, G->vr_gt_at);
		QSETF (G->self, fld::angles_y, 648021, E (oself)->angles.y + 180.0f);
		qc::monster_army ();
		G->vr_gt_mon = G->self;
		G->self = Ent (oself);
		G->vr_gt_phase = 1.0f;
		G->vr_gt_frames = 0.0f;
		return;
	}
	// (armed by its start: walkmonster_start's think)
	if (G->vr_gt_phase == 1.0f)
	{
		if (E (m)->takedamage == qk::DAMAGE_NO)
		{
			if (G->vr_gt_frames > 120.0f)
			{
				bi::sprintf (qstr::timed_out_waiting_for_a_grunt, G->vr_gt_row);
				qc::VR_Test_Check (0.0f, Str (QI (F (OFS_RETURN))));
				G->vr_gt_phase = 0.0f;
				G->vr_gt_row = G->vr_gt_row + 1.0f;
			}
			return;
		}
		// (its armour's own rules apart: vr_agarmor.qc)
		Ent (m).set (&qfields::vr_ar_type, 0.0f);
		Ent (m).set (&qfields::armorvalue, 0.0f);
		Ent (m).set (&qfields::health, G->vr_gt_hurt != 0.0f ? 15.0f : 30.0f);
		G->vr_gt_was = E (m)->health;
		if (G->vr_gt_kind == 3.0f)
		{
			// (killed whole; the body's hit next)
			qc::T_Damage (Ent (m), G->self, G->self, E (m)->health + 2.0f);
			G->vr_gt_phase = 2.0f;
			G->vr_gt_frames = 0.0f;
			return;
		}
		G->vr_gt_mean = qc::VR_GT_Deliver (Ent (m));
		G->vr_gt_phase = 3.0f;
		G->vr_gt_frames = 0.0f;
		return;
	}
	// (a body just killed: hittable again)
	if (G->vr_gt_phase == 2.0f)
	{
		if (E (m)->vr_gib ||
		    ((E (m)->takedamage != qk::DAMAGE_NO) && ((E (m)->vr_corpse == 2.0f) || E (m)->vr_corpse_dying)) ||
		    (G->vr_gt_frames > 240.0f))
		{
			G->vr_gt_mean = qc::VR_GT_Deliver (Ent (m));
			G->vr_gt_phase = 3.0f;
			G->vr_gt_frames = 0.0f;
		}
		return;
	}
	if (G->vr_gt_frames < 3.0f)
	{
		return;
	}
	float gibbed = E (m)->vr_gib || (E (m)->modelindex == 0.0f);
	float limbs = E (m)->modelindex && !E (m)->vr_gib ? (float)((int)bi::ragdolllimbs (Ent (m), 2.0f) & (int)2047.0f) : 0.0f;
	if (gibbed != 0.0f)
	{
		ternary_77506 = qstr::gibbed.id ();
	}
	else
	{
		ternary_77506 = E (m)->vr_headless != 0.0f
		                    ? qstr::dead_head_popped.id ()
		                    : (limbs != 0.0f ? qstr::dead_a_limb_popped.id ()
		                                     : (E (m)->health <= 0.0f ? qstr::dead_whole.id () : qstr::alive.id ()));
	}
	int fate = ternary_77506;
	qc::VR_Test_Print (Str (QI (
	    bi::sprintf (qstr::gibtable_hp_g_s_1f_damage,
	                 G->vr_gt_was,
	                 G->vr_gt_name,
	                 G->vr_gt_mean,
	                 E (m)->health,
	                 fate,
	                 E (m)->model.bits (),
	                 E (m)->vr_gib)
	        .bits ())));
	if (gibbed != 0.0f)
	{
		if ((G->vr_gt_kind == 1.0f) || (G->vr_gt_kind == 2.0f) || (G->vr_gt_kind == 3.0f))
		{
			G->vr_gt_gibbed_throw = G->vr_gt_gibbed_throw + 1.0f;
		}
		else if (G->vr_gt_quad != 0.0f)
		{
			G->vr_gt_gibbed_quad = G->vr_gt_gibbed_quad + 1.0f;
		}
		else
		{
			t1 = QI (G->vr_gt_row < 15.0f);
			if ((G->vr_gt_kind == 0.0f) && QF (t1) && (qc::mod (G->vr_gt_row, 5.0f) <= 2.0f))
			{
				G->vr_gt_gibbed_light = G->vr_gt_gibbed_light + 1.0f;
			}
			else
			{
				t1 = QI (G->vr_gt_row >= 15.0f);
				if ((G->vr_gt_kind == 0.0f) && QF (t1) && (qc::mod (G->vr_gt_row, 5.0f) >= 3.0f))
				{
					G->vr_gt_gibbed_top = G->vr_gt_gibbed_top + 1.0f;
				}
			}
		}
	}
	if ((G->vr_gt_kind == 1.0f) || (G->vr_gt_kind == 2.0f) || (G->vr_gt_kind == 3.0f))
	{
		G->vr_gt_rows_throw = G->vr_gt_rows_throw + 1.0f;
	}
	else if (G->vr_gt_quad != 0.0f)
	{
		G->vr_gt_rows_quad = G->vr_gt_rows_quad + 1.0f;
	}
	else
	{
		t1 = QI (G->vr_gt_row < 15.0f);
		if ((G->vr_gt_kind == 0.0f) && QF (t1) && (qc::mod (G->vr_gt_row, 5.0f) <= 2.0f))
		{
			G->vr_gt_rows_light = G->vr_gt_rows_light + 1.0f;
		}
		else
		{
			t1 = QI (G->vr_gt_row >= 15.0f);
			if ((G->vr_gt_kind == 0.0f) && QF (t1) && (qc::mod (G->vr_gt_row, 5.0f) >= 3.0f))
			{
				G->vr_gt_rows_top = G->vr_gt_rows_top + 1.0f;
			}
		}
	}
	G->vr_gt_phase = 0.0f;
	G->vr_gt_hurt = !G->vr_gt_hurt;
	if (!QI (G->vr_gt_hurt))
	{
		G->vr_gt_row = G->vr_gt_row + 1.0f;
	}
}

// vr_propimpact_test.qc:1356
void VR_PropImp_HpClear ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PropImp_HpClear);
	if ((G->vr_propimp_hp_crate != G->world) && E (G->vr_propimp_hp_crate)->modelindex)
	{
		bi::remove (G->vr_propimp_hp_crate);
	}
	G->vr_propimp_hp_crate = G->world;
}

// vr_propimpact_test.qc:1364
Str VR_PropImp_HpXyz (glm::vec3 v)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PropImp_HpXyz);
	// string(vector v) VR_PropImp_HpXyz = { return sprintf("%g %g %g", v_x, v_y, v_z); };
	return bi::sprintf (qstr::g_g_g, v.x, v.y, v.z);
}

// vr_propimpact_test.qc:1368
void VR_PropImp_HpStep (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PropImp_HpStep);
	glm::vec3 v0;
	float c = G->vr_propimp_hp_case;
	// 0 hugging, the fist off it; 1 hugging, the fist in it; 2 the control
	float group = qbi::floor (c / 4.0f);
	float hug = group < 2.0f;
	int t = G->vr_propimp_hp_crate.ofs ();
	glm::vec3 fwd = G->vr_propimp_hp_fwd;
	if (G->vr_propimp_hp_phase == 0.0f)
	{
		if (((qc::mod (c, 4.0f) == 0.0f) || (t == G->world.ofs ())) || !E (t)->modelindex)
		{
			qc::VR_PropImp_HpClear ();
			t = qc::VR_Crate_TestSpawn (self->origin + (fwd * 64.0f), 2.0f, 0.0f, 0.0f).ofs ();
			G->vr_propimp_hp_crate = Ent (t);
		}
		float near_ = qbi::fabs (qdot (fwd, (fwd.x + fwd.y) < 0.0f ? E (t)->maxs : E (t)->mins));
		float gap = 0.25f + (hug != 0.0f ? 0.0f : 6.0f);
		glm::vec3 at = self->origin + (fwd * ((self->maxs.x + near_) + gap));
		bi::traceline (at + glm::vec3 (0.0f, 0.0f, 8.0f), at - glm::vec3 (0.0f, 0.0f, 256.0f), 1.0f, Ent (t));
		v0.x = at.x;
		v0.y = at.y;
		v0.z = (G->trace_endpos.z - E (t)->mins.z) + 0.0500000007f;
		bi::setorigin (Ent (t), v0);
		Ent (t).set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
		bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * bi::vectoyaw (fwd));
		float z = qbi::min_ (self->origin.z + 12.0f, (E (t)->origin.z + E (t)->maxs.z) - 10.0f);
		v0.x = self->origin.x;
		v0.y = self->origin.y;
		v0.z = z;
		G->vr_propimp_hp_from = (v0 + (fwd * ((self->maxs.x + gap) - (group == 1.0f ? -1.0f : 5.0f)))) + (G->v_right * 6.0f);
		G->vr_propimp_hp_to = G->vr_propimp_hp_from + (fwd * 26.0f);
		int t90 = qc::VR_PropImp_HpXyz (G->vr_propimp_hp_from).id ();
		bi::localcmd (bi::sprintf (qstr::vr_mock_hand_glide_0_nl, QF (t90)));
		bi::dprint (bi::sprintf (qstr::hugpunch_case_g_the_crate_at,
		                         c,
		                         E (t)->origin,
		                         E (t)->mins,
		                         E (t)->maxs,
		                         self->origin,
		                         G->vr_propimp_hp_from,
		                         G->vr_propimp_hp_to));
		G->vr_propimp_hp_phase = 1.0f;
		G->vr_propimp_hp_frames = 0.0f;
		return;
	}
	G->vr_propimp_hp_frames = G->vr_propimp_hp_frames + 1.0f;
	if (G->vr_propimp_hp_phase == 1.0f)
	{
		if (G->vr_propimp_hp_frames < qk::VR_PROPIMP_HP_SETTLE)
		{
			return;
		}
		G->vr_propimp_hp_h0 = E (t)->health;
		int t91 = qc::VR_PropImp_HpXyz (G->vr_propimp_hp_to).id ();
		bi::localcmd (bi::sprintf (qstr::vr_mock_hand_glide_0_1, QF (t91)));
		G->vr_propimp_hp_phase = 2.0f;
		G->vr_propimp_hp_frames = 0.0f;
		return;
	}
	if (G->vr_propimp_hp_phase == 2.0f)
	{
		if (G->vr_propimp_hp_frames < qk::VR_PROPIMP_HP_PUNCH)
		{
			return;
		}
		float dmg = G->vr_propimp_hp_h0 - (E (t)->modelindex != 0.0f ? E (t)->health : 0.0f);
		int ternary_77519 = group == 0.0f ? qstr::hugging.id ()
		                                  : (group == 1.0f ? qstr::hugging_from_in_it.id () : qstr::control.id ());
		bi::bprint (bi::sprintf (qstr::hugpunch_s_punch_g_damage_g, ternary_77519, qc::mod (c, 4.0f) + 1.0f, dmg));
		if (dmg > 0.0f)
		{
			G->vr_propimp_hp_hits = G->vr_propimp_hp_hits + bi::pow (16.0f, group);
		}
		int t92 = qc::VR_PropImp_HpXyz (G->vr_propimp_hp_from).id ();
		bi::localcmd (bi::sprintf (qstr::vr_mock_hand_glide_0_4, QF (t92)));
		G->vr_propimp_hp_phase = 3.0f;
		G->vr_propimp_hp_frames = 0.0f;
		return;
	}
	if (G->vr_propimp_hp_frames < qk::VR_PROPIMP_HP_BACK)
	{
		return;
	}
	G->vr_propimp_hp_case = G->vr_propimp_hp_case + 1.0f;
	G->vr_propimp_hp_phase = 0.0f;
	if (G->vr_propimp_hp_case < 12.0f)
	{
		return;
	}
	float hugged = qc::mod (G->vr_propimp_hp_hits, 16.0f);
	float inside = qc::mod (qbi::floor (G->vr_propimp_hp_hits / 16.0f), 16.0f);
	float control = qbi::floor (G->vr_propimp_hp_hits / 256.0f);
	float t0 = hugged == 4.0f;
	bi::sprintf (qstr::hugging_the_crate_g_of_4, hugged);
	qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
	t0 = inside == 4.0f;
	bi::sprintf (qstr::hugging_it_each_punch_from_3, inside);
	qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
	t0 = control == 4.0f;
	bi::sprintf (qstr::the_crate_6_units_off_g, control);
	qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
	qc::VR_PropImp_HpClear ();
	bi::localcmd (qstr::vr_mock_hand_glide_0_nl_2);
	G->vr_propimp_hp_on = 0.0f;
	qc::VR_Test_Verdict ();
}

// vr_propimpact_test.qc:1459
void VR_PropImp_TestFrame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PropImp_TestFrame);
	float t90;
	float yaw, t0;
	int p, oself;
	glm::vec3 v0, v1;
	if (G->vr_gt_on != 0.0f)
	{
		p = bi::find (G->world, fld::classname, qstr::player).ofs ();
		if (p != G->world.ofs ())
		{
			oself = G->self.ofs ();
			G->self = Ent (p);
			qc::VR_GT_Step ();
			G->self = Ent (oself);
		}
	}
	if (G->vr_propimp_ft_on != 0.0f)
	{
		p = bi::find (G->world, fld::classname, qstr::player).ofs ();
		if (p != G->world.ofs ())
		{
			oself = G->self.ofs ();
			G->self = Ent (p);
			qc::VR_PropImp_FtStep ();
			G->self = Ent (oself);
		}
	}
	if (G->vr_propimp_fh_on != 0.0f)
	{
		p = bi::find (G->world, fld::classname, qstr::player).ofs ();
		if (p != G->world.ofs ())
		{
			oself = G->self.ofs ();
			G->self = Ent (p);
			qc::VR_PropImp_FhStep ();
			G->self = Ent (oself);
		}
	}
	if (G->vr_propimp_mt_on != 0.0f)
	{
		p = bi::find (G->world, fld::classname, qstr::player).ofs ();
		if (p != G->world.ofs ())
		{
			oself = G->self.ofs ();
			G->self = Ent (p);
			qc::VR_PropImp_MtStep ();
			G->self = Ent (oself);
		}
	}
	if (G->vr_propimp_hp_on != 0.0f)
	{
		p = bi::find (G->world, fld::classname, qstr::player).ofs ();
		if (p != G->world.ofs ())
		{
			oself = G->self.ofs ();
			G->self = Ent (p);
			qc::VR_PropImp_HpStep (game::self ());
			G->self = Ent (oself);
		}
	}
	if (G->vr_propimp_bl_next && (G->time >= G->vr_propimp_bl_next))
	{
		p = bi::find (G->world, fld::classname, qstr::player).ofs ();
		if (p != G->world.ofs ())
		{
			oself = G->self.ofs ();
			G->self = Ent (p);
			qc::VR_PropImp_BlastStep ();
			G->self = Ent (oself);
		}
	}
	if (G->vr_propimp_lt_next && (G->time >= G->vr_propimp_lt_next))
	{
		p = bi::find (G->world, fld::classname, qstr::player).ofs ();
		if (p != G->world.ofs ())
		{
			oself = G->self.ofs ();
			G->self = Ent (p);
			qc::VR_PropImp_LightStep (game::self ());
			G->self = Ent (oself);
		}
	}
	float ask = qbi::cvar_hget (G->cvarh_vr_prop_impact_test);
	if (!QI (ask))
	{
		return;
	}
	bi::cvar_set (qstr::vr_prop_impact_test, qstr::n0);
	p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	if (p == G->world.ofs ())
	{
		return;
	}
	oself = G->self.ofs ();
	G->self = Ent (p);
	switch (qcpp_case (ask))
	{
		case 2:
			qc::VR_Test_BeginFlags (Str::engine ("lightthrow"), (float)(1 | 2)); // (loud; a pass prints nothing)
			G->vr_propimp_lt_step = 0.0f;
			G->vr_propimp_lt_thing = G->world;
			G->vr_propimp_lt_crate = G->world;
			qc::VR_PropImp_LightStep (game::self ());
			break;
		case 7:
			qc::VR_Test_BeginFlags (qstr::gibtable, qk::VR_TEST_LOUD);
			G->vr_gt_on = 1.0f;
			G->vr_gt_row = 0.0f;
			G->vr_gt_hurt = 0.0f;
			G->vr_gt_phase = 0.0f;
			v0 = E (G->self)->origin;
			v1 = glm::vec3 (1.0f, 0.0f, 0.0f) * qbi::cos (E (G->self)->angles.y * 0.0174532998f);
			G->vr_gt_at = v0 + (qbi::normalize (v1 + (glm::vec3 (0.0f, 1.0f, 0.0f) *
			                                          qbi::sin (E (G->self)->angles.y * 0.0174532998f))) *
			                    200.0f);
			G->vr_gt_rows_light = 0.0f;
			G->vr_gt_gibbed_light = 0.0f;
			G->vr_gt_rows_throw = 0.0f;
			G->vr_gt_gibbed_throw = 0.0f;
			G->vr_gt_rows_top = 0.0f;
			G->vr_gt_gibbed_top = 0.0f;
			G->vr_gt_rows_quad = 0.0f;
			G->vr_gt_gibbed_quad = 0.0f;
			break;
		case 4:
			qc::VR_PropImp_FtClear ();
			G->vr_propimp_ft_on = 1.0f;
			G->vr_propimp_ft_case = 0.0f;
			G->vr_propimp_ft_phase = 0.0f;
			qc::VR_Test_BeginFlags (qstr::fueltankhit, qk::VR_TEST_LOUD);
			if (!G->vr_propimp_ft_at)
			{
				G->vr_propimp_ft_at = Ent (bi::spawn ().ofs ());
				G->vr_propimp_ft_at.set (&qfields::classname, qstr::vr_propimp_ft_at);
			}
			bi::setorigin (G->vr_propimp_ft_at, E (G->self)->origin);
			G->vr_propimp_ft_at.set (&qfields::angles, glm::vec3 (0.0f, 1.0f, 0.0f) * E (G->self)->angles.y);
			G->vr_propimp_ft_rope = qbi::cvar_hget (G->cvarh_vr_adgun_tank_rope);
			bi::cvar_set (qstr::vr_adgun_tank_rope, qstr::n3);
			break;
		case 5:
			qc::VR_PropImp_FhClear ();
			G->vr_propimp_fh_on = 1.0f;
			G->vr_propimp_fh_case = 0.0f;
			G->vr_propimp_fh_phase = 0.0f;
			qc::VR_Test_BeginFlags (qstr::flailhead_hit, qk::VR_TEST_LOUD);
			if (!G->vr_propimp_fh_at)
			{
				G->vr_propimp_fh_at = Ent (bi::spawn ().ofs ());
				G->vr_propimp_fh_at.set (&qfields::classname, qstr::vr_propimp_fh_at);
			}
			bi::setorigin (G->vr_propimp_fh_at, E (G->self)->origin);
			G->vr_propimp_fh_at.set (&qfields::angles, glm::vec3 (0.0f, 1.0f, 0.0f) * E (G->self)->angles.y);
			G->vr_propimp_fh_chain = qbi::cvar_hget (G->cvarh_vr_flail_chain);
			G->vr_propimp_fh_health = E (G->self)->health;
			bi::cvar_set (qstr::vr_flail_chain, qstr::n2);
			break;
		case 8:
			qc::VR_PropImp_HpClear ();
			G->vr_propimp_hp_on = 1.0f;
			G->vr_propimp_hp_case = 0.0f;
			G->vr_propimp_hp_phase = 0.0f;
			G->vr_propimp_hp_hits = 0.0f;
			// The fist closes first, out of reach of the crate (the wait after a case, as if before the first): a grip
			// pressed near its top edge takes hold and climbs it (vr_climb_props), the hand open after: no blow is a punch.
			G->vr_propimp_hp_case = -1.0f;
			G->vr_propimp_hp_phase = 3.0f;
			G->vr_propimp_hp_frames = 0.0f;
			bi::localcmd (Str::engine ("vr_mock_button main grip 1\n"));
			yaw = qbi::rint (E (G->self)->angles.y / 90.0f) * 90.0f;
			bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * yaw);
			t0 = qbi::rint (G->v_forward.x);
			t90 = qbi::rint (G->v_forward.y);
			v0.x = t0;
			v0.y = t90;
			v0.z = 0.0f;
			G->vr_propimp_hp_fwd = v0;
			qc::VR_Test_BeginFlags (qstr::hugpunch, qk::VR_TEST_LOUD);
			break;
		case 6:
			qc::VR_PropImp_MtClear ();
			G->vr_propimp_mt_on = 1.0f;
			G->vr_propimp_mt_case = 0.0f;
			G->vr_propimp_mt_phase = 0.0f;
			qc::VR_Test_BeginFlags (qstr::magthrow, qk::VR_TEST_LOUD);
			if (!G->vr_propimp_mt_at)
			{
				G->vr_propimp_mt_at = Ent (bi::spawn ().ofs ());
				G->vr_propimp_mt_at.set (&qfields::classname, qstr::vr_propimp_mt_at);
			}
			bi::setorigin (G->vr_propimp_mt_at, E (G->self)->origin);
			G->vr_propimp_mt_at.set (&qfields::angles, glm::vec3 (0.0f, 1.0f, 0.0f) * E (G->self)->angles.y);
			break;
		case 3:
			qc::VR_Test_BeginFlags (Str::engine ("blastpush"), (float)(1 | 2)); // (loud; a pass prints nothing)
			G->vr_propimp_bl_step = 0.0f;
			G->vr_propimp_bl_crate = G->world;
			G->vr_propimp_bl_pending = G->world;
			qc::VR_PropImp_BlastStep ();
			break;
		default:
			qc::VR_PropImp_Run ();
			break;
	}
	G->self = Ent (oself);
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).

#endif // QVR_TESTS
