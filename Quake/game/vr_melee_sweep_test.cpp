// vr_melee_sweep_test.cpp -- the game code of QuakeC's vr_melee_sweep_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/vr_melee.h"
#include "decls/base.h"
#include "decls/vr.h"
#include "decls/vr_ad.h"
#include "decls/vr_util.h"
#include "decls/weapons.h"
#include "gview/vr_melee_sweep_test.h"
#include "game_fields.h"
#include "game_ent.h"
#include "vr/vr_weapon_ids.h"

#ifdef QVR_TESTS

namespace
{
namespace g
{
constexpr int mh_pp = 6507;
constexpr int mh_cp = 6534;
} // namespace g
namespace fld
{
constexpr int mh_n = 1183;
constexpr int mh_pgrip = 1268;
constexpr int mh_grip = 1265;
constexpr int mh_far = 1271;
constexpr int mh_hd_pg = 1244;
constexpr int mh_hd_pf = 1247;
constexpr int mh_hd_py = 1250;
constexpr int mh_hd_cg = 1253;
constexpr int mh_hd_cf = 1256;
constexpr int mh_hd_cy = 1259;
constexpr int classname = 28;
constexpr int mh_pp = 1184;
constexpr int mh_cp = 1211;
constexpr int mh_near = 1262;
constexpr int mh_vgrip = 1289;
constexpr int mh_vfar = 1292;
constexpr int mh_vnear = 1286;
constexpr int mh_vgrip_last = 1298;
constexpr int mh_vfar_last = 1301;
constexpr int mh_vnear_last = 1295;
constexpr int mh_dt = 1180;
constexpr int mh_c_ent = 1365;
constexpr int mh_c_pos = 1366;
} // namespace fld
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_MSWT_Probe = 4607;
constexpr int VR_MSWT_Case = 4608;
constexpr int VR_Melee_SweepTest = 4609;
constexpr int VR_MSWT_LineProbe = 4610;
constexpr int VR_Melee_BladeShapeTest = 4611;
constexpr int VR_MSWT_FistProbe = 4612;
constexpr int VR_Melee_FistLineTest = 4613;
constexpr int VR_MMT_Start = 4615;
constexpr int VR_MMT_Report = 4616;
constexpr int VR_MMT_Two = 4618;
constexpr int VR_Melee_MultiTest = 4620;
constexpr int VR_MSWT_EndsProbe = 4621;
constexpr int VR_Melee_LineEndsTest = 4622;
constexpr int VR_B1_Pick = 4623;
constexpr int VR_B1_Give = 4624;
constexpr int VR_B1_DecapShapeNo = 4625;
constexpr int VR_B1_Check = 4626;
constexpr int VR_B1_Frame = 4627;
constexpr int VR_Melee_SweepTestFrame = 4628;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm a_the_blade_s_middle_across {61031}; // "A (the blade's middle across a box)"
constexpr game::StrImm b_a_thin_pole_between_two {61042}; // "B (a thin pole between two points)"
constexpr game::StrImm bladeline_no_striking_point_moved_the {61099}; // "bladeline: no striking point moved (the default ends; poi..."
constexpr game::StrImm bladeline_points_on_the_new_line {61100}; // "bladeline: points on the new line %g (worst %.3f); a box ..."
constexpr game::StrImm bladeline_pt_g_f_2f_off {61098}; // "bladeline: pt %g f %.2f off the new line %.3f, moved %.2f..."
constexpr game::StrImm bladeline_s_slot_g_line_start {61097}; // "bladeline: %s slot %g: line start %v off the hand, tip %v..."
constexpr game::StrImm bladeline_the_box_2f_units_off {61101}; // "bladeline: the box %.2f units off the default line: struc..."
constexpr game::StrImm bladeline_the_main_hand_holds_no {61096}; // "bladeline: the main hand holds no weapon by its handle (t..."
constexpr game::StrImm bladeone {61119}; // "bladeone"
constexpr game::StrImm bladeone_s_blade_start_3f_of {61112}; // "bladeone: %s: Blade Start %.3f of a %.1f-unit line\n"
constexpr game::StrImm bladeshape_at_0_5_world_2f {61061}; // "bladeshape: at 0.5 world %.2f %.2f %.2f (Edit Blade Shape..."
constexpr game::StrImm bladeshape_curve_2f_units_off_the {61062}; // "bladeshape: curve %.2f units off the line at most (%.2f a..."
constexpr game::StrImm bladeshape_curve_straight_nl {61063}; // "bladeshape: curve: straight\n"
constexpr game::StrImm bladeshape_fail_nl {61065}; // "bladeshape: FAIL\n"
constexpr game::StrImm bladeshape_pass_nl {61066}; // "bladeshape: PASS\n"
constexpr game::StrImm bladeshape_s_slot_g_shape_v {61060}; // "bladeshape: %s slot %g shape %v bend %g, line %.1f units,..."
constexpr game::StrImm bladeshape_the_main_hand_holds_no {61059}; // "bladeshape: the main hand holds no weapon (thing %g, %s):..."
constexpr game::StrImm bladeshape_width_2f_a_box_1f {61064}; // "bladeshape: width %.2f: a box %.1f units off the blade st..."
constexpr game::StrImm by_point_g_s_1f_along {61023}; // " by point %g (%s), %.1f along the blade, %.1f off the tar..."
constexpr game::StrImm c_a_box_beside_the_head {61045}; // "C (a box beside the head)"
constexpr game::StrImm d_the_blade_flat_onto_the {61053}; // "D (the blade flat onto the floor)"
constexpr game::StrImm e_only_the_outer_third_across {61033}; // "E (only the outer third across a box)"
constexpr game::StrImm f_a_box_clear_of_the {61047}; // "F (a box clear of the head)"
constexpr game::StrImm f_a_box_clear_past_the {61049}; // "F (a box clear past the tip)"
constexpr game::StrImm fail {53507}; // "FAIL"
constexpr game::StrImm fistline_a_box_at_its_knuckles {61069}; // "fistline: a box at its knuckles end (%.2f units off the d..."
constexpr game::StrImm fistline_from_v_to_v_near {61068}; // "fistline: from %v to %v near %v width %.3f\n"
constexpr game::StrImm fistline_the_main_hand_is_not {61067}; // "fistline: the main hand is not empty (thing %g, %s): FAIL\n"
constexpr game::StrImm floor {61084}; // "floor"
constexpr game::StrImm hit {53771}; // "hit"
constexpr game::StrImm meleemulti_a_frame_g_lines_the {61070}; // "meleemulti:   a frame (%g lines): the edge in %s (point %..."
constexpr game::StrImm meleemulti_dealt_landed_g_g_things {61072}; // "meleemulti:   dealt: landed %g, %g things, world %g; its ..."
constexpr game::StrImm meleemulti_floor_frame_1_world_g {61083}; // "meleemulti: floor: frame 1: world %g, corpse %g; then lim..."
constexpr game::StrImm meleemulti_floor_no_way_round_the {61080}; // "meleemulti: floor: no way round the limb whose tip meets ..."
constexpr game::StrImm meleemulti_floor_s_at_v_has {61076}; // "meleemulti: floor: %s at %v has no limb to cut (ragdoll %..."
constexpr game::StrImm meleemulti_floor_s_at_v_ragdoll {61081}; // "meleemulti: floor: %s at %v (ragdoll %g) limb %g at %v, t..."
constexpr game::StrImm meleemulti_floor_s_nl {61091}; // "meleemulti: floor %s\n"
constexpr game::StrImm meleemulti_floor_the_corpse_line_as {61082}; // "meleemulti: floor: the corpse line (as before) at frame 2..."
constexpr game::StrImm meleemulti_s_g_things_struck_world {61073}; // "meleemulti: %s: %g things struck, world %g;"
constexpr game::StrImm meleemulti_s_nl {61095}; // "meleemulti: %s\n"
constexpr game::StrImm meleemulti_s_thing_g_its_line {61089}; // "meleemulti: %s (thing %g), its line %.1f units; corpse at..."
constexpr game::StrImm meleemulti_the_main_hand_holds_no {61088}; // "meleemulti: the main hand holds no weapon (thing %g, %s):..."
constexpr game::StrImm meleemulti_the_scene_lacks_a_corpse {61094}; // "meleemulti: the scene lacks a corpse, two live monsters o..."
constexpr game::StrImm meleemulti_two_s_nl {61092}; // "meleemulti: two %s\n"
constexpr game::StrImm meleemulti_wall_s_nl {61093}; // "meleemulti: wall %s\n"
constexpr game::StrImm meleemulti_wall_the_wall_1f_from {61086}; // "meleemulti: wall: the wall %.1f from its middle; frame 1 ..."
constexpr game::StrImm meleesweep_a_fail_nl {61032}; // "meleesweep: A FAIL\n"
constexpr game::StrImm meleesweep_b_fail_nl {61043}; // "meleesweep: B FAIL\n"
constexpr game::StrImm meleesweep_b_s_gap_1f_units {61041}; // "meleesweep: B's gap %.1f units (the points' lines %.1f th..."
constexpr game::StrImm meleesweep_c_fail_nl {61046}; // "meleesweep: C FAIL\n"
constexpr game::StrImm meleesweep_c_s_head_1f_long {61044}; // "meleesweep: C's head %.1f long, %.1f across, %.1f deep; t..."
constexpr game::StrImm meleesweep_d_fail_nl {61055}; // "meleesweep: D FAIL\n"
constexpr game::StrImm meleesweep_d_no_floor_under_the {61056}; // "meleesweep: D: no floor under the test\n"
constexpr game::StrImm meleesweep_d_s_striking_part_s {61054}; // "meleesweep: D's striking part's middle %.1f along the bla..."
constexpr game::StrImm meleesweep_e_fail_nl {61034}; // "meleesweep: E FAIL\n"
constexpr game::StrImm meleesweep_f_fail_nl {61048}; // "meleesweep: F FAIL\n"
constexpr game::StrImm meleesweep_fail_nl {61057}; // "meleesweep: FAIL\n"
constexpr game::StrImm meleesweep_no_room_ahead_fail_nl {61026}; // "meleesweep: no room ahead: FAIL\n"
constexpr game::StrImm meleesweep_pass_nl {61058}; // "meleesweep: PASS\n"
constexpr game::StrImm meleesweep_s_g_lines_s {61021}; // "meleesweep: %s (%g lines): %s"
constexpr game::StrImm meleesweep_s_thing_g_its_line {61025}; // "meleesweep: %s (thing %g), its line %.1f units, %g points..."
constexpr game::StrImm meleesweep_the_main_hand_holds_no {61024}; // "meleesweep: the main hand holds no weapon to sweep (thing..."
constexpr game::StrImm miss {61022}; // "miss"
constexpr game::StrImm n0 {53525}; // "0"
constexpr game::StrImm nl {53510}; // "\n"
constexpr game::StrImm nothing {54842}; // "nothing"
constexpr game::StrImm pass {53506}; // "PASS"
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm s_2f_along_is_off_it {61116}; // "%s: %.2f along is off it: blunt, no cut (decap: %s)"
constexpr game::StrImm s_2f_along_is_the_edge {61115}; // "%s: %.2f along is the edge: sharp, cuts (decap: %s)"
constexpr game::StrImm s_a_limb_skewers_where_it {61117}; // "%s: a limb skewers where it was cut on the edge (%.3f), a..."
constexpr game::StrImm s_at_v_g {61074}; // " %s at %v %g"
constexpr game::StrImm s_at_v_g_nl {61075}; // ", %s at %v %g\n"
constexpr game::StrImm s_its_own_blade_from_is {61113}; // "%s: its own Blade From is the start (%.3f)"
constexpr game::StrImm s_not_drawn_after_g_frames {61118}; // "%s: not drawn after %g frames (thing %g)"
constexpr game::StrImm s_slot_g_own_blade_from {61111}; // "%s (slot %g, own Blade From %g)"
constexpr game::StrImm s_the_melee_s_first_striking {61114}; // "%s: the melee's first striking point at the start (%.3f)"
constexpr game::StrImm struck_s_weapon_g_tracked_g {61071}; // " struck: %s (weapon %g, tracked %g)\n"
constexpr game::StrImm the_axe {61102}; // "the axe"
constexpr game::StrImm the_chainsaw {57718}; // "the chainsaw"
constexpr game::StrImm the_chainsaw_s_body_or_handle {57731}; // "the chainsaw's body or handle"
constexpr game::StrImm the_dagger {60243}; // "the dagger"
constexpr game::StrImm the_dark_prince_s_sword {61108}; // "the dark prince's sword"
constexpr game::StrImm the_death_fury_s_sword {61103}; // "the death fury's sword"
constexpr game::StrImm the_death_guard_s_sword {61106}; // "the death guard's sword"
constexpr game::StrImm the_death_knight_s_sword {61104}; // "the death knight's sword"
constexpr game::StrImm the_hilt_or_handle {57734}; // "the hilt or handle"
constexpr game::StrImm the_judicator_s_sword {61110}; // "the judicator's sword"
constexpr game::StrImm the_justice_knight_s_sword {61109}; // "the justice knight's sword"
constexpr game::StrImm the_knight_s_sword {60242}; // "the knight's sword"
constexpr game::StrImm the_phantom_swordsman_s_sword {61107}; // "the phantom swordsman's sword"
constexpr game::StrImm the_pommel {54370}; // "the pommel"
constexpr game::StrImm the_super_axe {59132}; // "the Super Axe"
constexpr game::StrImm the_zombie_knight_s_sword {61105}; // "the zombie knight's sword"
constexpr game::StrImm two {61085}; // "two"
constexpr game::StrImm two_at_v_and_v_0f {61090}; // " two at %v and %v (%.0f apart), by the wall at %v\n"
constexpr game::StrImm vr_melee_sweep_test {52659}; // "vr_melee_sweep_test"
constexpr game::StrImm vr_meleesweep_target {61027}; // "vr_meleesweep_target"
constexpr game::StrImm wall {61087}; // "wall"
} // namespace qstr
using game::Ent;
using game::FnFrame;
using game::SelfScope;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// vr_melee_sweep_test.qc:19
void VR_MSWT_Probe (Ent self, Ent b, float xThing, glm::vec3 xG0, glm::vec3 xA0, glm::vec3 xG1, glm::vec3 xA1, glm::vec3 xY, float xLen)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_MSWT_Probe);
	glm::vec3 v0;
	qc::VR_Melee_Layout (xThing);
	b.set (&qfields::mh_thing, xThing);
	b.set (&qfields::mh_free, 0.0f);
	b.set (&qfields::mh_struck, G->world);
	b.set (&qfields::mh_hit_ent, G->world);
	b.set (&qfields::mh_n, G->vr_mpt_n);
	G->vr_mline_bend = 0.0f;
	G->vr_mline_free = 0.0f;
	float i = 0.0f;
	while (frame.turn () && (i < G->vr_mpt_n))
	{
		G->vr_mline_grip = xG0;
		G->vr_mline_far = xG0 + (xA0 * xLen);
		G->vr_mline_near = xG0 - ((xA0 * xLen) * 0.200000003f);
		int t0 = QI (i * 3.0f);
		v0.x = F (g::mh_pp + game::arrayIndex (QF (t0), 27));
		v0.y = F (g::mh_pp + game::arrayIndex (QF (t0) + 1.0f, 27));
		v0.z = F (g::mh_pp + game::arrayIndex (QF (t0) + 2.0f, 27));
		QSETV (OFS_RETURN, qc::VR_Melee_At (game::at (G->vr_mpt_f, i)));
		QSETV3 (b, QI (v0.x), 336398, QV (OFS_RETURN));
		G->vr_mline_grip = xG1;
		G->vr_mline_far = xG1 + (xA1 * xLen);
		G->vr_mline_near = xG1 - ((xA1 * xLen) * 0.200000003f);
		t0 = QI (i * 3.0f);
		v0.x = F (g::mh_cp + game::arrayIndex (QF (t0), 27));
		v0.y = F (g::mh_cp + game::arrayIndex (QF (t0) + 1.0f, 27));
		v0.z = F (g::mh_cp + game::arrayIndex (QF (t0) + 2.0f, 27));
		QSETV (OFS_RETURN, qc::VR_Melee_At (game::at (G->vr_mpt_f, i)));
		QSETV3 (b, QI (v0.x), 336420, QV (OFS_RETURN));
		i = i + 1.0f;
	}
	b.set (&qfields::mh_pgrip, xG0);
	b.set (&qfields::mh_grip, xG1);
	b.set (&qfields::mh_far, xG1 + (xA1 * xLen));
	b.set (&qfields::mh_hd_pg, xG0);
	b.set (&qfields::mh_hd_pf, xG0 + (xA0 * xLen));
	b.set (&qfields::mh_hd_py, xY);
	b.set (&qfields::mh_hd_cg, xG1);
	b.set (&qfields::mh_hd_cf, xG1 + (xA1 * xLen));
	b.set (&qfields::mh_hd_cy, xY);
	G->vr_msw_probe = 1.0f;
	qc::VR_Melee_Sweep (self, qk::cVR_MainHand, b);
	G->vr_msw_probe = 0.0f;
}

// vr_melee_sweep_test.qc:62
void VR_MSWT_Case ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_MSWT_Case);
	float xThing = F (OFS_PARM3);
	int xName = I (OFS_PARM0);
	int b = I (OFS_PARM1);
	int xT = I (OFS_PARM2);
	glm::vec3 xG0 = QV (OFS_PARM4);
	glm::vec3 xA0 = QV (OFS_PARM5);
	glm::vec3 xG1 = QV (OFS_PARM6);
	glm::vec3 xA1 = QV (OFS_PARM7);
	// vector xC) VR_MSWT_Case =
	glm::vec3 xY = QV (54559);
	float xLen = F (54562);
	glm::vec3 xC = QV (54605);
	qc::VR_MSWT_Probe (game::self (), Ent (b), xThing, xG0, xA0, xG1, xA1, xY, xLen);
	float hit = G->vr_msw_edge.ofs () == xT;
	glm::vec3 at = G->vr_msw_edge_at;
	float pt = G->vr_msw_edge_i;
	if (xT == G->world.ofs ())
	{
		hit = G->vr_msw_wall_i >= 0.0f;
		at = G->vr_msw_wall_at;
		pt = G->vr_msw_wall_i;
	}
	G->vr_mswt_hit = hit;
	G->vr_mswt_at = at;
	bi::bprint (
	    bi::sprintf (qstr::meleesweep_s_g_lines_s, xName, G->vr_rib_n, hit != 0.0f ? qstr::hit.id () : qstr::miss.id ()));
	if (hit != 0.0f)
	{
		int t90 = game::at (G->vr_mpt_name, pt);
		float t0 = qdot (at - xG1, xA1);
		bi::bprint (bi::sprintf (qstr::by_point_g_s_1f_along, pt, QF (t90), t0, qbi::vlen (at - xC)));
	}
	bi::bprint (qstr::nl);
	QCPP_DONE ();
	return;
}

// vr_melee_sweep_test.qc:85
void VR_Melee_SweepTest (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Melee_SweepTest);
	float thing = qc::VR_Melee_Thing (p, qk::cVR_MainHand);
	if (!qc::VR_Melee_Line (p, qk::cVR_MainHand, thing) || (thing == qk::VR_MTHING_FIST) || (thing == qk::VR_MTHING_NONE))
	{
		bi::bprint (bi::sprintf (qstr::meleesweep_the_main_hand_holds_no, thing, E (p)->weaponmodel.bits ()));
		return;
	}
	float len = qbi::vlen (G->vr_mline_far - G->vr_mline_grip);
	qc::VR_Melee_HeadOf (p, qk::cVR_MainHand, thing);
	glm::vec3 hlo = G->vr_mhead_lo;
	glm::vec3 hhi = G->vr_mhead_hi;
	float width = G->vr_mline_shape.y;
	qc::VR_Melee_Layout (thing);
	F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_melee_range_multiplier);
	float r = (qk::VR_MELEE_RADIUS * qbi::max_ (0.25f, F (OFS_RETURN))) * width;
	bi::bprint (
	    bi::sprintf (qstr::meleesweep_s_thing_g_its_line, E (p)->weaponmodel.bits (), thing, len, G->vr_mpt_n, hlo, hhi));
	G->vr_mswt_fail = 0.0f;
	bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (p)->v_angle.y);
	glm::vec3 fwd = G->v_forward;
	glm::vec3 side = G->v_right;
	glm::vec3 O_ = (E (p)->origin + (fwd * (len + 40.0f))) + glm::vec3 (0.0f, 0.0f, 24.0f);
	bi::traceline (E (p)->origin + glm::vec3 (0.0f, 0.0f, 24.0f), O_ + (fwd * (len + 40.0f)), 1.0f, p);
	if (G->trace_fraction < 1.0f)
	{
		bi::bprint (qstr::meleesweep_no_room_ahead_fail_nl);
		return;
	}
	int b = bi::spawn ().ofs ();
	Ent (b).set (&qfields::mh_hd_lo, hlo);
	Ent (b).set (&qfields::mh_hd_hi, hhi);
	Ent (b).set (&qfields::mh_bwidth, width);
	int t = bi::spawn ().ofs ();
	Ent (t).set (&qfields::classname, qstr::vr_meleesweep_target);
	Ent (t).set (&qfields::solid, qk::SOLID_BBOX);
	Ent (t).set (&qfields::movetype, qk::MOVETYPE_NONE);
	Ent (t).set (&qfields::takedamage, qk::DAMAGE_AIM);
	Ent (t).set (&qfields::health, 1000.0f);
	int was = G->self.ofs ();
	G->self = p;
	glm::vec3 g0 = (O_ - (side * (len * 0.5f))) - (fwd * 12.0f);
	glm::vec3 g1 = g0 + (fwd * 24.0f);
	glm::vec3 up = glm::vec3 (0.0f, 0.0f, 1.0f);
	float fA = 0.550000012f;
	glm::vec3 cA = (O_ - (side * (len * 0.5f))) + (side * (len * fA));
	bi::setorigin (Ent (t), cA);
	bi::setsize (Ent (t), glm::vec3 (-10.0f, -10.0f, -10.0f), glm::vec3 (10.0f, 10.0f, 10.0f));
	QSETV (54559, up);
	F (54562) = len;
	QSETV (54605, cA);
	QCALL (qc::VR_MSWT_Case, qstr::a_the_blade_s_middle_across.id (), b, t, thing, g0, side, g1, side);
	if (!G->vr_mswt_hit || (qbi::fabs (qdot (G->vr_mswt_at - g1, side) - (len * fA)) > 10.0f))
	{
		bi::bprint (qstr::meleesweep_a_fail_nl);
		G->vr_mswt_fail = 1.0f;
	}
	float fE = 0.850000024f;
	glm::vec3 cE = (O_ - (side * (len * 0.5f))) + (side * (len * fE));
	bi::setorigin (Ent (t), cE);
	bi::setsize (Ent (t), glm::vec3 (-3.0f, -3.0f, -3.0f), glm::vec3 (3.0f, 3.0f, 3.0f));
	QSETV (54559, up);
	F (54562) = len;
	QSETV (54605, cE);
	QCALL (qc::VR_MSWT_Case, qstr::e_only_the_outer_third_across.id (), b, t, thing, g0, side, g1, side);
	if (!QI (G->vr_mswt_hit))
	{
		bi::bprint (qstr::meleesweep_e_fail_nl);
		G->vr_mswt_fail = 1.0f;
	}
	bi::setsize (Ent (t), glm::vec3 (-10.0f, -10.0f, -10.0f), glm::vec3 (10.0f, 10.0f, 10.0f));
	float gapAt = -1.0f;
	float gap = 0.0f;
	float i = 0.0f;
	while (frame.turn () && ((i + 1.0f) < G->vr_mpt_n))
	{
		float t0 = qc::VR_Melee_Strikes ((F (OFS_RETURN) = game::at (G->vr_mpt_kind, i)));
		float t1 = t0 != 0.0f;
		if (QI (t1))
		{
			F (OFS_RETURN) = qc::VR_Melee_Strikes ((F (OFS_RETURN) = game::at (G->vr_mpt_kind, i + 1.0f)));
		}
		t0 = t0 && F (OFS_RETURN);
		if (QI (t0))
		{
			t1 = game::at (G->vr_mpt_f, i + 1.0f);
			t1 = t1 - game::at (G->vr_mpt_f, i);
			t1 = t1 > gap;
		}
		if (t0 && t1)
		{
			t0 = game::at (G->vr_mpt_f, i + 1.0f);
			gap = t0 - game::at (G->vr_mpt_f, i);
			t0 = game::at (G->vr_mpt_f, i);
			t0 = t0 + game::at (G->vr_mpt_f, i + 1.0f);
			gapAt = t0 * 0.5f;
		}
		i = i + 1.0f;
	}
	if (gapAt > 0.0f)
	{
		glm::vec3 cB = (O_ - (side * (len * 0.5f))) + (side * (len * gapAt));
		bi::setorigin (Ent (t), cB);
		bi::setsize (Ent (t), glm::vec3 (-0.5f, -0.5f, -20.0f), glm::vec3 (0.5f, 0.5f, 20.0f));
		bi::bprint (bi::sprintf (qstr::meleesweep_b_s_gap_1f_units, gap * len, r));
		QSETV (54559, up);
		F (54562) = len;
		QSETV (54605, cB);
		QCALL (qc::VR_MSWT_Case, qstr::b_a_thin_pole_between_two.id (), b, t, thing, g0, side, g1, side);
		if (!QI (G->vr_mswt_hit))
		{
			bi::bprint (qstr::meleesweep_b_fail_nl);
			G->vr_mswt_fail = 1.0f;
		}
	}
	if (qvne (hhi, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		glm::vec3 hg0 = (O_ - (up * ((len * (hlo.x + hhi.x)) * 0.5f))) - (fwd * 12.0f);
		glm::vec3 hg1 = hg0 + (fwd * 24.0f);
		glm::vec3 pn = qbi::normalize (qc::VR_Cross (side, up));
		glm::vec3 hc = O_ + (pn * ((len * (hlo.y + hhi.y)) * 0.5f));
		glm::vec3 cC = hc + (side * (((len * hhi.z) * 0.699999988f) + 2.0f));
		bi::setorigin (Ent (t), cC);
		bi::setsize (Ent (t), glm::vec3 (-2.0f, -2.0f, -2.0f), glm::vec3 (2.0f, 2.0f, 2.0f));
		bi::bprint (bi::sprintf (qstr::meleesweep_c_s_head_1f_long,
		                         len * (hhi.x - hlo.x),
		                         len * (hhi.y - hlo.y),
		                         (len * hhi.z) * 2.0f,
		                         ((len * hhi.z) * 0.699999988f) + 2.0f));
		QSETV (54559, side);
		F (54562) = len;
		QSETV (54605, cC);
		QCALL (qc::VR_MSWT_Case, qstr::c_a_box_beside_the_head.id (), b, t, thing, hg0, up, hg1, up);
		if (!QI (G->vr_mswt_hit))
		{
			bi::bprint (qstr::meleesweep_c_fail_nl);
			G->vr_mswt_fail = 1.0f;
		}
		glm::vec3 cF = hc + (side * ((((len * hhi.z) + r) + 3.0f) + 2.0f));
		bi::setorigin (Ent (t), cF);
		QSETV (54559, side);
		F (54562) = len;
		QSETV (54605, cF);
		QCALL (qc::VR_MSWT_Case, qstr::f_a_box_clear_of_the.id (), b, t, thing, hg0, up, hg1, up);
		if (G->vr_mswt_hit != 0.0f)
		{
			bi::bprint (qstr::meleesweep_f_fail_nl);
			G->vr_mswt_fail = 1.0f;
		}
	}
	else
	{
		glm::vec3 cT = (O_ - (side * (len * 0.5f))) + (side * (((len + r) + 3.0f) + 2.0f));
		bi::setorigin (Ent (t), cT);
		bi::setsize (Ent (t), glm::vec3 (-2.0f, -2.0f, -2.0f), glm::vec3 (2.0f, 2.0f, 2.0f));
		QSETV (54559, up);
		F (54562) = len;
		QSETV (54605, cT);
		QCALL (qc::VR_MSWT_Case, qstr::f_a_box_clear_past_the.id (), b, t, thing, g0, side, g1, side);
		if (G->vr_mswt_hit != 0.0f)
		{
			bi::bprint (qstr::meleesweep_f_fail_nl);
			G->vr_mswt_fail = 1.0f;
		}
	}
	bi::setorigin (Ent (t), E (p)->origin + glm::vec3 (0.0f, 0.0f, -4000.0f));
	bi::setsize (Ent (t), glm::vec3 (0.0f, 0.0f, 0.0f), glm::vec3 (0.0f, 0.0f, 0.0f));
	bi::traceline (O_, O_ - glm::vec3 (0.0f, 0.0f, 400.0f), 1.0f, p);
	if ((G->trace_fraction < 1.0f) && (G->trace_plane_normal.z > 0.899999976f))
	{
		float fz = G->trace_endpos.z;
		glm::vec3 d0 = O_ - (side * (len * 0.5f));
		d0.z = fz + 4.0f;
		glm::vec3 d1 = d0;
		d1.z = fz - 3.0f;
		glm::vec3 cD = d1 + (side * (len * 0.600000024f));
		cD.z = fz;
		QSETV (54559, up);
		F (54562) = len;
		QSETV (54605, cD);
		QCALL (qc::VR_MSWT_Case, qstr::d_the_blade_flat_onto_the.id (), b, G->world, thing, d0, side, d1, side);
		float s0 = 1.0f;
		i = 0.0f;
		while (frame.turn () && (i < G->vr_mpt_n))
		{
			if (qc::VR_Melee_Strikes (game::at (G->vr_mpt_kind, i)) != 0.0f)
			{
				float t90 = game::at (G->vr_mpt_f, i);
				s0 = qbi::min_ (s0, t90);
			}
			i = i + 1.0f;
		}
		float midD = (len * (s0 + 1.0f)) * 0.5f;
		float alongD = qdot (G->vr_mswt_at - d1, side);
		bi::bprint (bi::sprintf (qstr::meleesweep_d_s_striking_part_s, midD, alongD));
		if ((!G->vr_mswt_hit || (qbi::fabs (alongD - midD) > (len * 0.150000006f))) ||
		    qbi::fabs (G->vr_mswt_at.z - fz) > 1.0f)
		{
			bi::bprint (qstr::meleesweep_d_fail_nl);
			G->vr_mswt_fail = 1.0f;
		}
	}
	else
	{
		bi::bprint (qstr::meleesweep_d_no_floor_under_the);
	}
	G->self = Ent (was);
	bi::remove (Ent (t));
	bi::remove (Ent (b));
	bi::bprint (Str (G->vr_mswt_fail != 0.0f ? qstr::meleesweep_fail_nl.id () : qstr::meleesweep_pass_nl.id ()));
}

// vr_melee_sweep_test.qc:281
float VR_MSWT_LineProbe (Ent self, Ent b, Ent xT, float xThing, glm::vec3 xD, float xBent, float xWidth)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_MSWT_LineProbe);
	glm::vec3 v0, v1;
	// (afresh: the sweep's own may have laid out another)
	qc::VR_Melee_Line (self, qk::cVR_MainHand, xThing);
	float bend = G->vr_mline_bend;
	if (!QI (xBent))
	{
		G->vr_mline_bend = 0.0f;
	}
	qc::VR_Melee_Layout (xThing);
	// (a blade start of its own: its striking points from it)
	qc::VR_Melee_LayoutFrom (G->vr_mline_from.x);
	b.set (&qfields::mh_thing, xThing);
	b.set (&qfields::mh_free, 0.0f);
	b.set (&qfields::mh_struck, G->world);
	b.set (&qfields::mh_hit_ent, G->world);
	b.set (&qfields::mh_n, G->vr_mpt_n);
	b.set (&qfields::mh_bwidth, xWidth);
	float i = 0.0f;
	while (frame.turn () && (i < G->vr_mpt_n))
	{
		int t0 = QI (i * 3.0f);
		v0.x = F (g::mh_pp + game::arrayIndex (QF (t0), 27));
		v0.y = F (g::mh_pp + game::arrayIndex (QF (t0) + 1.0f, 27));
		v0.z = F (g::mh_pp + game::arrayIndex (QF (t0) + 2.0f, 27));
		QSETV (OFS_RETURN, qc::VR_Melee_At (game::at (G->vr_mpt_f, i)));
		QSETV3 (b, QI (v0.x), 337037, QV (OFS_RETURN));
		t0 = QI (i * 3.0f);
		v0.x = F (g::mh_cp + game::arrayIndex (QF (t0), 27));
		v0.y = F (g::mh_cp + game::arrayIndex (QF (t0) + 1.0f, 27));
		v0.z = F (g::mh_cp + game::arrayIndex (QF (t0) + 2.0f, 27));
		t0 = QI (i * 3.0f);
		v1.x = F (g::mh_pp + game::arrayIndex (QF (t0), 27));
		v1.y = F (g::mh_pp + game::arrayIndex (QF (t0) + 1.0f, 27));
		v1.z = F (g::mh_pp + game::arrayIndex (QF (t0) + 2.0f, 27));
		QSETV3 (b, QI (v0.x), 337061, QCPP_LOADV3 (b, QI (v1.x)) + xD);
		i = i + 1.0f;
	}
	G->vr_mline_bend = bend;
	b.set (&qfields::mh_pgrip, G->vr_mline_grip);
	b.set (&qfields::mh_grip, G->vr_mline_grip + xD);
	b.set (&qfields::mh_far, G->vr_mline_far + xD);
	b.set (&qfields::mh_hd_hi, glm::vec3 (0.0f, 0.0f, 0.0f));
	b.set (&qfields::mh_hd_lo, glm::vec3 (0.0f, 0.0f, 0.0f));
	G->vr_msw_probe = 1.0f;
	qc::VR_Melee_Sweep (self, qk::cVR_MainHand, b);
	G->vr_msw_probe = 0.0f;
	return G->vr_msw_edge == xT;
}

// vr_melee_sweep_test.qc:314
void VR_Melee_BladeShapeTest (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Melee_BladeShapeTest);
	int was = G->self.ofs ();
	G->self = p;
	float thing = qc::VR_Melee_Thing (p, qk::cVR_MainHand);
	float t0 = !qc::VR_Melee_Line (p, qk::cVR_MainHand, thing) || (thing == qk::VR_MTHING_FIST);
	bool t4 = thing == qk::VR_MTHING_NONE;
	if (t0 || t4)
	{
		bi::bprint (bi::sprintf (qstr::bladeshape_the_main_hand_holds_no, thing, E (p)->weaponmodel.bits ()));
		G->self = Ent (was);
		return;
	}
	glm::vec3 grip = G->vr_mline_grip;
	glm::vec3 far_ = G->vr_mline_far;
	float len = qbi::vlen (far_ - grip);
	float rBase = qk::VR_MELEE_RADIUS * qbi::max_ (0.25f, qbi::cvar_hget (G->cvarh_vr_melee_range_multiplier));
	bi::bprint (bi::sprintf (qstr::bladeshape_s_slot_g_shape_v,
	                         E (p)->weaponmodel.bits (),
	                         G->vr_mline_slot,
	                         G->vr_mline_shape,
	                         G->vr_mline_bend,
	                         len,
	                         qbi::vlen (G->vr_mline_near - grip) / qbi::max_ (1.0f, len)));
	glm::vec3 half = qc::VR_Melee_At (0.5f);
	bi::bprint (bi::sprintf (qstr::bladeshape_at_0_5_world_2f, half.x, half.y, half.z));
	float fail = 0.0f;
	int b = bi::spawn ().ofs ();
	int t = bi::spawn ().ofs ();
	Ent (t).set (&qfields::classname, qstr::vr_meleesweep_target);
	Ent (t).set (&qfields::solid, qk::SOLID_BBOX);
	Ent (t).set (&qfields::movetype, qk::MOVETYPE_NONE);
	Ent (t).set (&qfields::takedamage, qk::DAMAGE_AIM);
	Ent (t).set (&qfields::health, 1000.0f);
	bi::setsize (Ent (t), glm::vec3 (-1.0f, -1.0f, -1.0f), glm::vec3 (1.0f, 1.0f, 1.0f));
	glm::vec3 across = qc::VR_Melee_ModelY (p, qk::cVR_MainHand, far_ - grip);
	glm::vec3 a = qbi::normalize (far_ - grip);
	glm::vec3 d = across * 24.0f;
	if (G->vr_mline_bend != 0.0f)
	{
		float most = 0.0f;
		glm::vec3 mostAt = grip;
		glm::vec3 mostLine = grip;
		qc::VR_Melee_Layout (thing);
		qc::VR_Melee_LayoutFrom (G->vr_mline_from.x);
		float i = 0.0f;
		while (frame.turn () && (i < G->vr_mpt_n))
		{
			float f = game::at (G->vr_mpt_f, i);
			if (f <= 0.0f)
			{
			}
			else
			{
				glm::vec3 at = qc::VR_Melee_At (f);
				glm::vec3 line = grip + ((far_ - grip) * f);
				if (qbi::vlen (at - line) > most)
				{
					most = qbi::vlen (at - line);
					mostAt = at;
					mostLine = line;
				}
			}
			i = i + 1.0f;
		}
		glm::vec3 out = qbi::normalize (mostAt - mostLine);
		glm::vec3 outer = (mostAt + (out * (1.0f + (rBase * 0.5f)))) + (d * 0.5f);
		glm::vec3 inner = (mostLine - (out * (1.0f + (rBase * 0.5f)))) + (d * 0.5f);
		bi::setorigin (Ent (t), outer);
		float co = qc::VR_MSWT_LineProbe (game::self (), Ent (b), Ent (t), thing, d, 1.0f, 1.0f);
		float so = qc::VR_MSWT_LineProbe (game::self (), Ent (b), Ent (t), thing, d, 0.0f, 1.0f);
		bi::setorigin (Ent (t), inner);
		float ci = qc::VR_MSWT_LineProbe (game::self (), Ent (b), Ent (t), thing, d, 1.0f, 1.0f);
		float si = qc::VR_MSWT_LineProbe (game::self (), Ent (b), Ent (t), thing, d, 0.0f, 1.0f);
		float ok = (((most > 2.0f) && co) && (!so) && (!ci)) && si;
		t0 = qdot (mostLine - grip, a);
		bi::bprint (bi::sprintf (qstr::bladeshape_curve_2f_units_off_the,
		                         most,
		                         t0 / qbi::max_ (1.0f, len),
		                         co,
		                         so,
		                         ci,
		                         si,
		                         ok != 0.0f ? qstr::pass.id () : qstr::fail.id ()));
		fail = fail || (!ok);
	}
	else
	{
		bi::bprint (qstr::bladeshape_curve_straight_nl);
	}
	bi::setorigin (Ent (t), (far_ + (d * 0.5f)) + (a * ((rBase * 1.5f) + 1.0f)));
	float w1 = qc::VR_MSWT_LineProbe (game::self (), Ent (b), Ent (t), thing, d, 1.0f, 1.0f);
	float ww = qc::VR_MSWT_LineProbe (game::self (), Ent (b), Ent (t), thing, d, 1.0f, G->vr_mline_shape.y);
	float wok = !w1 && ((G->vr_mline_shape.y < 2.0f) || ww);
	bi::bprint (bi::sprintf (qstr::bladeshape_width_2f_a_box_1f,
	                         G->vr_mline_shape.y,
	                         rBase * 1.5f,
	                         w1,
	                         ww,
	                         wok != 0.0f ? qstr::pass.id () : qstr::fail.id ()));
	fail = fail || (!wok);
	G->self = Ent (was);
	bi::remove (Ent (t));
	bi::remove (Ent (b));
	bi::bprint (Str (fail != 0.0f ? qstr::bladeshape_fail_nl.id () : qstr::bladeshape_pass_nl.id ()));
}

// vr_melee_sweep_test.qc:414
float VR_MSWT_FistProbe (Ent self, Ent b, Ent xT, glm::vec3 xGrip, glm::vec3 xFar, glm::vec3 xD, float xWidth)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_MSWT_FistProbe);
	qc::VR_Melee_Layout (qk::VR_MTHING_FIST);
	b.set (&qfields::mh_thing, qk::VR_MTHING_FIST);
	b.set (&qfields::mh_free, 0.0f);
	b.set (&qfields::mh_struck, G->world);
	b.set (&qfields::mh_hit_ent, G->world);
	b.set (&qfields::mh_n, G->vr_mpt_n);
	b.set (&qfields::mh_bwidth, xWidth);
	QSETV3 (b, fld::mh_pp, 337374, xGrip);
	QSETV3 (b, fld::mh_cp, 337377, xGrip + xD);
	QSETV3 (b, I (g::mh_pp + 3), 337379, xFar);
	QSETV3 (b, I (g::mh_cp + 3), 337382, xFar + xD);
	b.set (&qfields::mh_pgrip, xGrip);
	b.set (&qfields::mh_grip, xGrip + xD);
	b.set (&qfields::mh_far, xFar + xD);
	b.set (&qfields::mh_hd_hi, glm::vec3 (0.0f, 0.0f, 0.0f));
	b.set (&qfields::mh_hd_lo, glm::vec3 (0.0f, 0.0f, 0.0f));
	G->vr_msw_probe = 1.0f;
	qc::VR_Melee_Sweep (self, qk::cVR_MainHand, b);
	G->vr_msw_probe = 0.0f;
	return G->vr_msw_edge == xT;
}

// vr_melee_sweep_test.qc:437
void VR_Melee_FistLineTest (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Melee_FistLineTest);
	int ternary;
	glm::vec3 lg, lf, ln;
	int was = G->self.ofs ();
	G->self = p;
	float thing = qc::VR_Melee_Thing (p, qk::cVR_MainHand);
	if (thing != qk::VR_MTHING_FIST || !qc::VR_Melee_Line (p, qk::cVR_MainHand, thing))
	{
		bi::bprint (bi::sprintf (qstr::fistline_the_main_hand_is_not, thing, E (p)->weaponmodel.bits ()));
		G->self = Ent (was);
		return;
	}
	// vector h = VRGetEntHandPos(p, cVR_MainHand);
	glm::vec3 h = (E (p)->handpos * 1.0f) + (E (p)->offhandpos * 0.0f);
	glm::vec3 grip = G->vr_mline_grip;
	glm::vec3 far_ = G->vr_mline_far;
	glm::vec3 nearEnd = G->vr_mline_near;
	float width = G->vr_mline_shape.y;
	// makevectors(VRGetEntHandRot(p, cVR_MainHand));
	bi::makevectors ((E (p)->handrot * 1.0f) + (E (p)->offhandrot * 0.0f));
	glm::vec3 fwd = G->v_forward;
	glm::vec3 up = G->v_up;
	lg.x = qdot (grip - h, G->v_forward);
	lg.y = qdot (grip - h, G->v_right);
	lg.z = qdot (grip - h, G->v_up);
	lf.x = qdot (far_ - h, G->v_forward);
	lf.y = qdot (far_ - h, G->v_right);
	lf.z = qdot (far_ - h, G->v_up);
	ln.x = qdot (nearEnd - h, G->v_forward);
	ln.y = qdot (nearEnd - h, G->v_right);
	ln.z = qdot (nearEnd - h, G->v_up);
	bi::bprint (bi::sprintf (qstr::fistline_from_v_to_v_near, lg, lf, ln, width));
	glm::vec3 dGrip = h;
	// vector dFar = h + VRForwardOf(VRGetEntHandRot(p, cVR_MainHand)) * 4;
	glm::vec3 v9 = qc::VRForwardOf ((E (p)->handrot * 1.0f) + (E (p)->offhandrot * 0.0f)) * 4.0f;
	glm::vec3 dFar = h + v9;
	glm::vec3 moved = far_ - dFar;
	glm::vec3 across = qc::VR_Cross (fwd, moved);
	if (qbi::vlen (across) < 0.00999999978f)
	{
		across = up;
	}
	glm::vec3 d = qbi::normalize (across) * 24.0f;
	int b = bi::spawn ().ofs ();
	int t = bi::spawn ().ofs ();
	Ent (t).set (&qfields::classname, qstr::vr_meleesweep_target);
	Ent (t).set (&qfields::solid, qk::SOLID_BBOX);
	Ent (t).set (&qfields::movetype, qk::MOVETYPE_NONE);
	Ent (t).set (&qfields::takedamage, qk::DAMAGE_AIM);
	Ent (t).set (&qfields::health, 1000.0f);
	bi::setsize (Ent (t), glm::vec3 (-1.0f, -1.0f, -1.0f), glm::vec3 (1.0f, 1.0f, 1.0f));
	bi::setorigin (Ent (t), far_ + (d * 0.5f));
	float now = qc::VR_MSWT_FistProbe (game::self (), Ent (b), Ent (t), grip, far_, d, width);
	float def = qc::VR_MSWT_FistProbe (game::self (), Ent (b), Ent (t), dGrip, dFar, d, 1.0f);
	float rBase = qk::VR_MELEE_RADIUS * qbi::max_ (0.25f, qbi::cvar_hget (G->cvarh_vr_melee_range_multiplier));
	float apart = qc::VR_SegmentDistanceEps (far_, far_, dGrip, dFar, 9.99999975e-05f, 9.99999975e-05f);
	float reaches = apart < (rBase + 1.0f);
	float ok = now && (def == reaches || qbi::fabs ((apart - rBase) - 1.0f) < 0.5f);
	if (ok != 0.0f)
	{
		ternary = qstr::pass.id ();
	}
	else
	{
		ternary = qstr::fail.id ();
	}
	bi::bprint (bi::sprintf (qstr::fistline_a_box_at_its_knuckles, apart, now, def, ternary));
	G->self = Ent (was);
	bi::remove (Ent (t));
	bi::remove (Ent (b));
}

// vr_melee_sweep_test.qc:508
void VR_MMT_Frame (Ent b, glm::vec3 xG, glm::vec3 xA, float xLen, glm::vec3 xVel)
{
	QCPP_ENTERF (4614);
	glm::vec3 v0;
	float h = qk::cVR_MainHand;
	qc::VR_Melee_LayoutOf (b);
	QSETF (b, fld::mh_n, 337578, G->vr_mpt_n);
	G->vr_mline_bend = 0.0f;
	G->vr_mline_free = 0.0f;
	float i = 0.0f;
	for (;;)
	{
		QCPP_LOOP ();
		if (!(i < G->vr_mpt_n))
			break;
		G->vr_mline_grip = G->vr_mmt_g;
		G->vr_mline_far = G->vr_mmt_g + (G->vr_mmt_a * xLen);
		G->vr_mline_near = G->vr_mmt_g - ((G->vr_mmt_a * xLen) * 0.200000003f);
		int t0 = QI (i * 3.0f);
		v0.x = F (g::mh_pp + game::arrayIndex (QF (t0), 27));
		v0.y = F (g::mh_pp + game::arrayIndex (QF (t0) + 1.0f, 27));
		v0.z = F (g::mh_pp + game::arrayIndex (QF (t0) + 2.0f, 27));
		QSETV (OFS_RETURN, qc::VR_Melee_At (game::at (G->vr_mpt_f, i)));
		QSETV3 (b, QI (v0.x), 337605, QV (OFS_RETURN));
		G->vr_mline_grip = xG;
		G->vr_mline_far = xG + (xA * xLen);
		G->vr_mline_near = xG - ((xA * xLen) * 0.200000003f);
		t0 = QI (i * 3.0f);
		v0.x = F (g::mh_cp + game::arrayIndex (QF (t0), 27));
		v0.y = F (g::mh_cp + game::arrayIndex (QF (t0) + 1.0f, 27));
		v0.z = F (g::mh_cp + game::arrayIndex (QF (t0) + 2.0f, 27));
		QSETV (OFS_RETURN, qc::VR_Melee_At (game::at (G->vr_mpt_f, i)));
		QSETV3 (b, QI (v0.x), 337627, QV (OFS_RETURN));
		i = i + 1.0f;
	}
	QSETV3 (b, fld::mh_pgrip, 337631, G->vr_mmt_g);
	QSETV3 (b, fld::mh_grip, 337633, xG);
	QSETV3 (b, fld::mh_far, 337637, xG + (xA * xLen));
	QSETV3 (b, fld::mh_near, 337642, xG - ((xA * xLen) * 0.200000003f));
	QSETV3 (b, fld::mh_hd_pg, 337644, G->vr_mmt_g);
	QSETV3 (b, fld::mh_hd_pf, 337648, G->vr_mmt_g + (G->vr_mmt_a * xLen));
	QSETV3 (b, fld::mh_hd_py, 337650, glm::vec3 (0.0f, 0.0f, 1.0f));
	QSETV3 (b, fld::mh_hd_cg, 337652, xG);
	QSETV3 (b, fld::mh_hd_cf, 337656, xG + (xA * xLen));
	QSETV3 (b, fld::mh_hd_cy, 337658, glm::vec3 (0.0f, 0.0f, 1.0f));
	glm::vec3 v = qc::VR_Blow_ToPlaySpace (game::self (), xVel);
	QSETV3 (b, fld::mh_vgrip, 337663, v);
	QSETV3 (b, fld::mh_vfar, 337665, v);
	QSETV3 (b, fld::mh_vnear, 337667, v);
	QSETV3 (b, fld::mh_vgrip_last, 337669, v);
	QSETV3 (b, fld::mh_vfar_last, 337671, v);
	QSETV3 (b, fld::mh_vnear_last, 337673, v);
	QSETF (b, fld::mh_dt, 337675, 0.013888889f);
	G->vr_mmt_g = xG;
	G->vr_mmt_a = xA;
	if (G->vr_mmt_probeonly != 0.0f)
	{
		// (only what the sweep finds: vr_msw_*)
		G->vr_msw_probe = 1.0f;
		qc::VR_Melee_Sweep (game::self (), h, b);
		G->vr_msw_probe = 0.0f;
		QCPP_LEAVE ();
		return;
	}
	if (!QI ((E (G->self)->melee_hit_sound_played * (h != qk::cVR_OffHand)) +
	         (E (G->self)->offhand_melee_hit_sound_played * (h == qk::cVR_OffHand))))
	{
		qc::VR_Melee_HitClear (b);
	}
	QSETI (b, fld::mh_c_ent, 337697, G->world);
	QSETV3 (b, fld::mh_c_pos, 337699, glm::vec3 (0.0f, 0.0f, 0.0f));
	if (qbi::cvar_hget (G->cvarh_developer) != 0.0f)
	{
		// (what the sweep finds, armed or not)
		G->vr_msw_probe = 1.0f;
		qc::VR_Melee_Sweep (game::self (), h, b);
		G->vr_msw_probe = 0.0f;
		bi::bprint (bi::sprintf (qstr::meleemulti_a_frame_g_lines_the,
		                         G->vr_rib_n,
		                         E (G->vr_msw_edge)->classname.bits (),
		                         G->vr_msw_edge_i,
		                         G->vr_msw_wall_i));
	}
	float t90 = qc::VR_Melee_Sweep (game::self (), h, b);
	float struck = qc::VR_Melee_StrikeAfter (game::self (), h, b, t90);
	if (qbi::cvar_hget (G->cvarh_developer) != 0.0f)
	{
		int ternary = struck != 0.0f ? E (E (b)->mh_c_ent)->classname.id () : qstr::nothing.id ();
		bi::bprint (bi::sprintf (qstr::struck_s_weapon_g_tracked_g,
		                         ternary,
		                         E (G->self)->weapon,
		                         float (!(!(float)((int)E (G->self)->vrbits0 & (int)qk::QVR_VRBITS0_HANDSTRACKED)))));
	}
	if (struck != 0.0f)
	{
		int c = E (b)->mh_c_ent.ofs ();
		float hp = E (c)->health;
		qc::VR_Melee_DealAll (h);
		if (qbi::cvar_hget (G->cvarh_developer) != 0.0f)
		{
			bi::bprint (bi::sprintf (qstr::meleemulti_dealt_landed_g_g_things,
			                         (E (G->self)->melee_hit_sound_played * (h != qk::cVR_OffHand)) +
			                             (E (G->self)->offhand_melee_hit_sound_played * (h == qk::cVR_OffHand)),
			                         E (b)->mh_hit_n,
			                         E (b)->mh_hit_world,
			                         hp,
			                         E (c)->health));
		}
	}
	QCPP_LEAVE ();
	return;
}

// vr_melee_sweep_test.qc:588
void VR_MMT_Start (Ent self, Ent b, glm::vec3 xG, glm::vec3 xA)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_MMT_Start);
	qc::VRSetMeleeHitSoundPlayed (self, qk::cVR_MainHand, 0.0f);
	b.set (&qfields::mh_hit_ent, G->world);
	b.set (&qfields::mh_struck, G->world);
	qc::VR_Melee_HitClear (b);
	b.set (&qfields::mh_wall_time, -1.0f);
	b.set (&qfields::mh_wall_blow, -10.0f);
	b.set (&qfields::mh_wall_on, 0.0f);
	b.set (&qfields::mh_pend_ent, G->world);
	G->vr_mmt_g = xG;
	G->vr_mmt_a = xA;
}

// vr_melee_sweep_test.qc:603
float VR_MMT_Report (Str xName, Ent b, Ent xA, Ent xB, float xWall)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_MMT_Report);
	float ha = xA == G->world || qc::VR_Melee_HitHas (b, xA);
	float hb = xB == G->world || qc::VR_Melee_HitHas (b, xB);
	bi::bprint (bi::sprintf (qstr::meleemulti_s_g_things_struck_world, xName, E (b)->mh_hit_n, E (b)->mh_hit_world));
	float t90 = qc::VR_Melee_HitHas (b, xA);
	bi::bprint (bi::sprintf (qstr::s_at_v_g, E (xA)->classname.bits (), E (xA)->origin, t90));
	float t91 = qc::VR_Melee_HitHas (b, xB);
	bi::bprint (bi::sprintf (qstr::s_at_v_g_nl, E (xB)->classname.bits (), E (xB)->origin, t91));
	return ha && hb && ((!xWall) || E (b)->mh_hit_world);
}

// vr_melee_sweep_test.qc:614
float VR_MMT_Floor (Ent p, Ent b, Ent m, float xLen)
{
	QCPP_ENTERF (4617);
	float bone = qc::VR_Limb_TestBone (m);
	if (bone < 0.0f)
	{
		bi::isragdoll (m);
		bi::bprint (
		    bi::sprintf (qstr::meleemulti_floor_s_at_v_has, E (m)->classname.bits (), E (m)->origin, F (OFS_RETURN)));
		return QRET (0.0f);
	}
	glm::vec3 L_ = bi::limbplace (m, bone, 3.0f);
	bi::traceline (L_ + glm::vec3 (0.0f, 0.0f, 4.0f), L_ - glm::vec3 (0.0f, 0.0f, 64.0f), 1.0f, m);
	float zf = G->trace_endpos.z;
	float half = xLen * 0.5f;
	float dz2 = (L_.z - 4.0f) - (zf - 2.0f);
	float d = qbi::sqrt (qbi::max_ (1.0f, (half * half) - (dz2 * dz2)));
	bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (p)->v_angle.y);
	glm::vec3 fwd = G->v_forward;
	glm::vec3 away = glm::vec3 (0.0f, 0.0f, 0.0f);
	glm::vec3 T_ = glm::vec3 (0.0f, 0.0f, 0.0f);
	glm::vec3 m1 = glm::vec3 (0.0f, 0.0f, 0.0f);
	glm::vec3 a1 = glm::vec3 (0.0f, 0.0f, 0.0f);
	G->vr_mmt_probeonly = 1.0f;
	float k = 0.0f;
	for (;;)
	{
		QCPP_LOOP ();
		if (!(k < 16.0f))
			break;
		bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * (E (p)->v_angle.y + (k * 22.5f)));
		away = G->v_forward;
		T_ = L_ + (away * d);
		T_.z = zf - 2.0f;
		// (frame 1: the blade at 60 degrees)
		m1 = T_ + (((away * -0.5f) + glm::vec3 (0.0f, 0.0f, 0.865999997f)) * half);
		a1 = qbi::normalize (T_ - m1);
		if (qdot (T_ - E (p)->origin, fwd) < 24.0f)
		{
		}
		else
		{
			qc::VR_MMT_Start (game::self (), b, (T_ - (a1 * xLen)) + glm::vec3 (0.0f, 0.0f, 12.0f), a1);
			qc::VR_MMT_Frame (b, T_ - (a1 * xLen), a1, xLen, glm::vec3 (0.0f, 0.0f, -6.0f));
			if ((G->vr_msw_wall_i >= 0.0f) && (G->vr_msw_edge == G->world))
			{
				break;
			}
		}
		k = k + 1.0f;
	}
	G->vr_mmt_probeonly = 0.0f;
	if (k >= 16.0f)
	{
		bi::bprint (qstr::meleemulti_floor_no_way_round_the);
		return QRET (0.0f);
	}
	glm::vec3 m2 = L_ - glm::vec3 (0.0f, 0.0f, 4.0f);
	glm::vec3 a2 = qbi::normalize (T_ - m2);
	float cut0 = bi::ragdolllimbs (m, 2.0f);
	bi::isragdoll (m);
	bi::bprint (bi::sprintf (qstr::meleemulti_floor_s_at_v_ragdoll,
	                         E (m)->classname.bits (),
	                         E (m)->origin,
	                         F (OFS_RETURN),
	                         bone,
	                         L_,
	                         L_.z - zf,
	                         d));
	qc::VR_MMT_Start (game::self (), b, (T_ - (a1 * xLen)) + glm::vec3 (0.0f, 0.0f, 12.0f), a1);
	qc::VR_MMT_Frame (b, T_ - (a1 * xLen), a1, xLen, glm::vec3 (0.0f, 0.0f, -6.0f));
	float world1 = E (b)->mh_hit_world;
	float hit1 = qc::VR_Melee_HitHas (b, m);
	G->vr_mline_grip = T_ - (a2 * xLen);
	G->vr_mline_far = T_;
	G->vr_mline_near = G->vr_mline_grip - ((a2 * xLen) * 0.200000003f);
	G->vr_mline_free = 0.0f;
	int old = qc::VR_Corpse_StrikeAlong (p, E (b)->mh_thing, qbi::normalize (m2 - m1)).ofs ();
	bi::bprint (bi::sprintf (qstr::meleemulti_floor_the_corpse_line_as,
	                         old == G->world.ofs () ? qstr::nothing.id () : E (old)->classname.id ()));
	qc::VR_MMT_Frame (b, T_ - (a2 * xLen), a2, xLen, qbi::normalize (m2 - m1) * 6.0f);
	float cut = bi::ragdolllimbs (m, 2.0f) != cut0;
	bi::bprint (bi::sprintf (qstr::meleemulti_floor_frame_1_world_g, world1, hit1, cut));
	float t2 = qc::VR_MMT_Report (qstr::floor, b, m, G->world, 1.0f);
	return QRET (((t2 && world1) && (!hit1)) && cut);
}

// vr_melee_sweep_test.qc:688
float VR_MMT_Two (Ent, Ent b, Ent xA, Ent xB, float xLen)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_MMT_Two);
	glm::vec3 ca = E (xA)->origin + glm::vec3 (0.0f, 0.0f, 10.0f);
	glm::vec3 cb = E (xB)->origin + glm::vec3 (0.0f, 0.0f, 10.0f);
	// (the swing's)
	glm::vec3 way = qbi::normalize (cb - ca);
	way.z = 0.0f;
	way = qbi::normalize (way);
	// the blade level, across the swing
	glm::vec3 ax = qbi::normalize (qc::VR_Cross (way, glm::vec3 (0.0f, 0.0f, 1.0f)));
	glm::vec3 g_ = (ca - (way * 40.0f)) - (ax * (xLen * 0.600000024f));
	qc::VR_MMT_Start (game::self (), b, g_, ax);
	float k = 1.0f;
	while (frame.turn () && (k <= 12.0f))
	{
		qc::VR_MMT_Frame (b, g_ + (way * (12.0f * k)), ax, xLen, way * 6.0f);
		k = k + 1.0f;
	}
	return qc::VR_MMT_Report (qstr::two, b, xA, xB, 0.0f);
}

// vr_melee_sweep_test.qc:707
float VR_MMT_Wall (Ent, Ent b, Ent xW, glm::vec3 xN, float xD, float xLen)
{
	QCPP_ENTERF (4619);
	glm::vec3 c = E (xW)->origin + glm::vec3 (0.0f, 0.0f, 10.0f);
	glm::vec3 ax = xN * -1.0f;
	// (along the wall)
	glm::vec3 way = qbi::normalize (qc::VR_Cross (xN, glm::vec3 (0.0f, 0.0f, 1.0f)));
	glm::vec3 g0 = (c + (ax * ((xD - 4.0f) - xLen))) - (way * 46.0f);
	qc::VR_MMT_Start (game::self (), b, g0, ax);
	glm::vec3 g_ = (g0 + (ax * 6.0f)) + (way * 6.0f);
	qc::VR_MMT_Frame (b, g_, ax, xLen, (ax + way) * 4.0f);
	float world1 = E (b)->mh_hit_world;
	float k = 1.0f;
	for (;;)
	{
		QCPP_LOOP ();
		if (!(k <= 11.0f))
			break;
		qc::VR_MMT_Frame (b, g_ + (way * (8.0f * k)), ax, xLen, way * 6.0f);
		k = k + 1.0f;
	}
	bi::bprint (bi::sprintf (qstr::meleemulti_wall_the_wall_1f_from, xD, world1));
	float t0 = qc::VR_MMT_Report (qstr::wall, b, xW, G->world, 1.0f);
	return QRET (t0 && world1);
}

// vr_melee_sweep_test.qc:727
void VR_Melee_MultiTest (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Melee_MultiTest);
	float ok;
	float thing = qc::VR_Melee_Thing (p, qk::cVR_MainHand);
	float t0 = !qc::VR_Melee_Line (p, qk::cVR_MainHand, thing) || (thing == qk::VR_MTHING_FIST);
	float t1 = thing == qk::VR_MTHING_NONE;
	if (t0 || t1)
	{
		bi::bprint (bi::sprintf (qstr::meleemulti_the_main_hand_holds_no, thing, E (p)->weaponmodel.bits ()));
		return;
	}
	float len = qbi::vlen (G->vr_mline_far - G->vr_mline_grip);
	int was = G->self.ofs ();
	// (VR_Blow: self's)
	G->self = p;
	int b = qc::VR_Blow (game::self (), qk::cVR_MainHand).ofs ();
	// (the mock's hands may be untracked: VR_Melee_Track left none)
	Ent (b).set (&qfields::mh_thing, thing);
	Ent (b).set (&qfields::mh_free, 0.0f);
	int corpse = G->world.ofs ();
	float best = 100000.0f;
	int e = bi::nextent (G->world).ofs ();
	while (frame.turn () && e)
	{
		t0 = (float)((int)E (e)->flags & (int)qk::FL_MONSTER);
		t1 = (t0 != 0.0f) && (E (e)->health <= 0.0f);
		t0 = t0 && t1;
		if (QI (t0))
		{
			t1 = !E (e)->vr_gib;
		}
		t0 = t0 && t1;
		if (QI (t0))
		{
			t1 = qbi::vlen (E (e)->origin - E (p)->origin) < best;
		}
		if (t0 && t1)
		{
			best = qbi::vlen (E (e)->origin - E (p)->origin);
			corpse = e;
		}
		e = bi::nextent (Ent (e)).ofs ();
	}
	int ta = G->world.ofs ();
	int tb = G->world.ofs ();
	best = 100000.0f;
	e = bi::nextent (G->world).ofs ();
	while (frame.turn () && e)
	{
		t0 = !(float)((int)E (e)->flags & (int)qk::FL_MONSTER);
		if (!QI (t0))
		{
			t1 = E (e)->health <= 0.0f;
		}
		if (t0 || t1)
		{
		}
		else
		{
			int f = bi::nextent (Ent (e)).ofs ();
			while (frame.turn () && f)
			{
				t0 = (float)((int)E (f)->flags & (int)qk::FL_MONSTER);
				t1 = (t0 != 0.0f) && (E (f)->health > 0.0f);
				t0 = t0 && t1;
				if (QI (t0))
				{
					t1 = qbi::vlen (E (f)->origin - E (e)->origin) < best;
				}
				if (t0 && t1)
				{
					best = qbi::vlen (E (f)->origin - E (e)->origin);
					ta = e;
					tb = f;
				}
				f = bi::nextent (Ent (f)).ofs ();
			}
		}
		e = bi::nextent (Ent (e)).ofs ();
	}
	int tw = G->world.ofs ();
	glm::vec3 wn = glm::vec3 (0.0f, 0.0f, 0.0f);
	float wd = 100000.0f;
	e = bi::nextent (G->world).ofs ();
	while (frame.turn () && e)
	{
		t0 = !(float)((int)E (e)->flags & (int)qk::FL_MONSTER) || (E (e)->health <= 0.0f) || (e == ta);
		t1 = e == tb;
		if (t0 || t1)
		{
		}
		else
		{
			float k = 0.0f;
			while (frame.turn () && (k < 4.0f))
			{
				glm::vec3 d = glm::vec3 (1.0f, 0.0f, 0.0f);
				if (k == 1.0f)
				{
					d = glm::vec3 (-1.0f, 0.0f, 0.0f);
				}
				if (k == 2.0f)
				{
					d = glm::vec3 (0.0f, 1.0f, 0.0f);
				}
				if (k == 3.0f)
				{
					d = glm::vec3 (0.0f, -1.0f, 0.0f);
				}
				bi::traceline (E (e)->origin + glm::vec3 (0.0f, 0.0f, 10.0f),
				               (E (e)->origin + glm::vec3 (0.0f, 0.0f, 10.0f)) + (d * 48.0f),
				               1.0f,
				               Ent (e));
				t0 = G->trace_fraction < 1.0f;
				if (QI (t0))
				{
					t1 = (48.0f * G->trace_fraction) < wd;
				}
				if (t0 && t1)
				{
					wd = 48.0f * G->trace_fraction;
					wn = G->trace_plane_normal;
					tw = e;
				}
				k = k + 1.0f;
			}
		}
		e = bi::nextent (Ent (e)).ofs ();
	}
	bi::bprint (
	    bi::sprintf (qstr::meleemulti_s_thing_g_its_line, E (p)->weaponmodel.bits (), thing, len, E (corpse)->origin));
	bi::bprint (bi::sprintf (qstr::two_at_v_and_v_0f, E (ta)->origin, E (tb)->origin, best, E (tw)->origin));
	if (ta != G->world.ofs ())
	{
		Ent (ta).set (&qfields::health, 5000.0f);
	}
	if (tb != G->world.ofs ())
	{
		Ent (tb).set (&qfields::health, 5000.0f);
	}
	if (tw != G->world.ofs ())
	{
		Ent (tw).set (&qfields::health, 5000.0f);
	}
	float pass = 1.0f;
	G->vr_msw_decide = 1.5f;
	if (corpse != G->world.ofs ())
	{
		ok = qc::VR_MMT_Floor (p, Ent (b), Ent (corpse), len);
		bi::bprint (bi::sprintf (qstr::meleemulti_floor_s_nl, ok != 0.0f ? qstr::pass.id () : qstr::fail.id ()));
		pass = pass && ok;
	}
	if ((ta != G->world.ofs ()) && (tb != G->world.ofs ()))
	{
		ok = qc::VR_MMT_Two (p, Ent (b), Ent (ta), Ent (tb), len);
		bi::bprint (bi::sprintf (qstr::meleemulti_two_s_nl, ok != 0.0f ? qstr::pass.id () : qstr::fail.id ()));
		pass = pass && ok;
	}
	if (tw != G->world.ofs ())
	{
		ok = qc::VR_MMT_Wall (p, Ent (b), Ent (tw), wn, wd, len);
		bi::bprint (bi::sprintf (qstr::meleemulti_wall_s_nl, ok != 0.0f ? qstr::pass.id () : qstr::fail.id ()));
		pass = pass && ok;
	}
	G->vr_msw_decide = 0.0f;
	if ((corpse == G->world.ofs ()) || (ta == G->world.ofs ()) || (tw == G->world.ofs ()))
	{
		pass = 0.0f;
		bi::bprint (qstr::meleemulti_the_scene_lacks_a_corpse);
	}
	qc::VRSetMeleeHitSoundPlayed (game::self (), qk::cVR_MainHand, 0.0f);
	qc::VR_Melee_HitClear (Ent (b));
	Ent (b).set (&qfields::mh_hit_ent, G->world);
	G->self = Ent (was);
	bi::bprint (bi::sprintf (qstr::meleemulti_s_nl, pass != 0.0f ? qstr::pass.id () : qstr::fail.id ()));
}

// vr_melee_sweep_test.qc:843
float VR_MSWT_EndsProbe (Ent self, Ent b, Ent xT, float xThing, glm::vec3 xGrip, glm::vec3 xFar, glm::vec3 xD)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_MSWT_EndsProbe);
	glm::vec3 v0, v1;
	glm::vec3 g_ = G->vr_mline_grip;
	glm::vec3 f = G->vr_mline_far;
	float bend = G->vr_mline_bend;
	G->vr_mline_grip = xGrip;
	G->vr_mline_far = xFar;
	G->vr_mline_bend = 0.0f;
	qc::VR_Melee_Layout (xThing);
	qc::VR_Melee_LayoutFrom (G->vr_mline_from.x);
	b.set (&qfields::mh_thing, xThing);
	b.set (&qfields::mh_free, 0.0f);
	b.set (&qfields::mh_struck, G->world);
	b.set (&qfields::mh_hit_ent, G->world);
	b.set (&qfields::mh_n, G->vr_mpt_n);
	b.set (&qfields::mh_bwidth, G->vr_mline_shape.y);
	float i = 0.0f;
	while (frame.turn () && (i < G->vr_mpt_n))
	{
		int t0 = QI (i * 3.0f);
		v0.x = F (g::mh_pp + game::arrayIndex (QF (t0), 27));
		v0.y = F (g::mh_pp + game::arrayIndex (QF (t0) + 1.0f, 27));
		v0.z = F (g::mh_pp + game::arrayIndex (QF (t0) + 2.0f, 27));
		QSETV (OFS_RETURN, qc::VR_Melee_At (game::at (G->vr_mpt_f, i)));
		QSETV3 (b, QI (v0.x), 338496, QV (OFS_RETURN));
		t0 = QI (i * 3.0f);
		v0.x = F (g::mh_cp + game::arrayIndex (QF (t0), 27));
		v0.y = F (g::mh_cp + game::arrayIndex (QF (t0) + 1.0f, 27));
		v0.z = F (g::mh_cp + game::arrayIndex (QF (t0) + 2.0f, 27));
		t0 = QI (i * 3.0f);
		v1.x = F (g::mh_pp + game::arrayIndex (QF (t0), 27));
		v1.y = F (g::mh_pp + game::arrayIndex (QF (t0) + 1.0f, 27));
		v1.z = F (g::mh_pp + game::arrayIndex (QF (t0) + 2.0f, 27));
		QSETV3 (b, QI (v0.x), 338520, QCPP_LOADV3 (b, QI (v1.x)) + xD);
		i = i + 1.0f;
	}
	b.set (&qfields::mh_pgrip, xGrip);
	b.set (&qfields::mh_grip, xGrip + xD);
	b.set (&qfields::mh_far, xFar + xD);
	b.set (&qfields::mh_hd_hi, glm::vec3 (0.0f, 0.0f, 0.0f));
	b.set (&qfields::mh_hd_lo, glm::vec3 (0.0f, 0.0f, 0.0f));
	G->vr_mline_grip = g_;
	G->vr_mline_far = f;
	G->vr_mline_bend = bend;
	G->vr_msw_probe = 1.0f;
	qc::VR_Melee_Sweep (self, qk::cVR_MainHand, b);
	G->vr_msw_probe = 0.0f;
	return G->vr_msw_edge == xT;
}

// vr_melee_sweep_test.qc:877
void VR_Melee_LineEndsTest (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Melee_LineEndsTest);
	glm::vec3 lg, lt;
	int was = G->self.ofs ();
	G->self = p;
	float thing = qc::VR_Melee_Thing (p, qk::cVR_MainHand);
	float t0 = !qc::VR_Melee_Line (p, qk::cVR_MainHand, thing) || (thing == qk::VR_MTHING_FIST);
	bool t1 = thing == qk::VR_MTHING_NONE;
	if ((t0 || t1) || G->vr_mline_free)
	{
		bi::bprint (bi::sprintf (qstr::bladeline_the_main_hand_holds_no, thing, E (p)->weaponmodel.bits ()));
		G->self = Ent (was);
		return;
	}
	// vector h = VRGetEntHandPos(p, cVR_MainHand);
	glm::vec3 h = (E (p)->handpos * 1.0f) + (E (p)->offhandpos * 0.0f);
	glm::vec3 m = E (p)->muzzlepos;
	glm::vec3 grip = G->vr_mline_grip;
	glm::vec3 far_ = G->vr_mline_far;
	// makevectors(VRGetEntHandRot(p, cVR_MainHand));
	bi::makevectors ((E (p)->handrot * 1.0f) + (E (p)->offhandrot * 0.0f));
	glm::vec3 fwd = G->v_forward;
	glm::vec3 rt = G->v_right;
	glm::vec3 up = G->v_up;
	lg.x = qdot (grip - h, fwd);
	lg.y = qdot (grip - h, rt);
	lg.z = qdot (grip - h, up);
	lt.x = qdot (far_ - m, fwd);
	lt.y = qdot (far_ - m, rt);
	lt.z = qdot (far_ - m, up);
	bi::bprint (bi::sprintf (qstr::bladeline_s_slot_g_line_start,
	                         E (p)->weaponmodel.bits (),
	                         G->vr_mline_slot,
	                         lg,
	                         lt,
	                         qbi::vlen (far_ - grip),
	                         qbi::vlen (m - h)));
	qc::VR_Melee_Layout (thing);
	qc::VR_Melee_LayoutFrom (G->vr_mline_from.x);
	float worst = 0.0f;
	float best = -1.0f;
	float bestF = 0.0f;
	float bestMove = 0.0f;
	float i = 0.0f;
	while (frame.turn () && (i < G->vr_mpt_n))
	{
		glm::vec3 at = qc::VR_Melee_At (game::at (G->vr_mpt_f, i));
		float off = qc::VR_SegmentDistanceEps (at,
		                                       at,
		                                       game::at (G->vr_mpt_f, i) < 0.0f ? G->vr_mline_near : grip,
		                                       far_,
		                                       9.99999975e-05f,
		                                       9.99999975e-05f);
		worst = qbi::max_ (worst, off);
		glm::vec3 v6 = m - h;
		v6 = v6 * game::at (G->vr_mpt_f, i);
		glm::vec3 was0 = h + v6;
		t0 = game::at (G->vr_mpt_f, i);
		bi::bprint (bi::sprintf (qstr::bladeline_pt_g_f_2f_off, i, t0, off, qbi::vlen (at - was0)));
		t0 = qc::VR_Melee_Strikes (game::at (G->vr_mpt_kind, i));
		t1 = (t0 != 0.0f) && (game::at (G->vr_mpt_f, i) > 0.0f);
		if (t0 && t1 && (qbi::vlen (at - was0) > bestMove))
		{
			bestMove = qbi::vlen (at - was0);
			best = i;
			bestF = game::at (G->vr_mpt_f, i);
		}
		i = i + 1.0f;
	}
	float onLine = (worst < 0.0500000007f) || G->vr_mline_bend;
	if (best < 0.0f)
	{
		bi::bprint (bi::sprintf (qstr::bladeline_no_striking_point_moved_the,
		                         onLine,
		                         onLine != 0.0f ? qstr::pass.id () : qstr::fail.id ()));
		G->self = Ent (was);
		return;
	}
	float rBase = (qk::VR_MELEE_RADIUS * qbi::max_ (0.25f, qbi::cvar_hget (G->cvarh_vr_melee_range_multiplier))) *
	              G->vr_mline_shape.y;
	glm::vec3 pt = qc::VR_Melee_At (bestF);
	glm::vec3 moved = pt - (h + ((m - h) * bestF));
	glm::vec3 ax = qbi::normalize (far_ - grip);
	glm::vec3 out = moved - (ax * qdot (moved, ax));
	if (qbi::vlen (out) > 0.00999999978f)
	{
		pt = pt + (qbi::normalize (out) * rBase);
	}
	glm::vec3 across = qc::VR_Cross (ax, moved);
	if (qbi::vlen (across) < 0.00999999978f)
	{
		across = up;
	}
	glm::vec3 d = qbi::normalize (across) * 24.0f;
	int b = bi::spawn ().ofs ();
	int t = bi::spawn ().ofs ();
	Ent (t).set (&qfields::classname, qstr::vr_meleesweep_target);
	Ent (t).set (&qfields::solid, qk::SOLID_BBOX);
	Ent (t).set (&qfields::movetype, qk::MOVETYPE_NONE);
	Ent (t).set (&qfields::takedamage, qk::DAMAGE_AIM);
	Ent (t).set (&qfields::health, 1000.0f);
	bi::setsize (Ent (t), glm::vec3 (-1.0f, -1.0f, -1.0f), glm::vec3 (1.0f, 1.0f, 1.0f));
	bi::setorigin (Ent (t), pt + (d * 0.5f));
	float now = qc::VR_MSWT_EndsProbe (game::self (), Ent (b), Ent (t), thing, grip, far_, d);
	float def = qc::VR_MSWT_EndsProbe (game::self (), Ent (b), Ent (t), thing, h, m, d);
	float apart = qc::VR_SegmentDistanceEps (pt, pt, h, m, 9.99999975e-05f, 9.99999975e-05f);
	float reaches = apart < (rBase + 1.0f);
	float ok = (onLine && now) && (def == reaches || qbi::fabs ((apart - rBase) - 1.0f) < 0.5f);
	bi::bprint (bi::sprintf (qstr::bladeline_points_on_the_new_line, onLine, worst, best, bestF));
	bi::bprint (
	    bi::sprintf (qstr::bladeline_the_box_2f_units_off, apart, now, def, ok != 0.0f ? qstr::pass.id () : qstr::fail.id ()));
	G->self = Ent (was);
	bi::remove (Ent (t));
	bi::remove (Ent (b));
}

// vr_melee_sweep_test.qc:988
void VR_B1_Pick (float xI)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_B1_Pick);
	G->vr_b1_wid = WID_SWORD;
	G->vr_b1_flags = 0.0f;
	G->vr_b1_name = qstr::the_knight_s_sword;
	if (xI == 1.0f)
	{
		G->vr_b1_flags = qc::VR_ADMelee_Flags (qk::VR_SWORDKIND_DAGGER);
		G->vr_b1_name = qstr::the_dagger;
		return;
	}
	if (xI == 2.0f)
	{
		G->vr_b1_wid = WID_AXE;
		G->vr_b1_name = qstr::the_axe;
		return;
	}
	// else if(xI == 3) { vr_b1_wid = WID_SUPERAXE; vr_b1_name = "the Super Axe"; }
	if (xI == 3.0f)
	{
		G->vr_b1_wid = 18.0f;
		G->vr_b1_name = qstr::the_super_axe;
		return;
	}
	if (xI == 4.0f)
	{
		G->vr_b1_wid = WID_CHAINSAW;
		G->vr_b1_name = qstr::the_chainsaw;
		return;
	}
	if (xI == 5.0f)
	{
		G->vr_b1_flags = qc::VR_ADMelee_Flags (qk::VR_ADMELEE_FURY);
		G->vr_b1_name = qstr::the_death_fury_s_sword;
		return;
	}
	if (xI == 6.0f)
	{
		G->vr_b1_flags = qc::VR_ADMelee_Flags (qk::VR_ADMELEE_DKNIGHT);
		G->vr_b1_name = qstr::the_death_knight_s_sword;
		return;
	}
	if (xI == 7.0f)
	{
		G->vr_b1_flags = qc::VR_ADMelee_Flags (qk::VR_ADMELEE_ZKNIGHT);
		G->vr_b1_name = qstr::the_zombie_knight_s_sword;
		return;
	}
	if (xI == 8.0f)
	{
		G->vr_b1_flags = qc::VR_ADMelee_Flags (qk::VR_ADMELEE_DGUARD);
		G->vr_b1_name = qstr::the_death_guard_s_sword;
		return;
	}
	if (xI == 9.0f)
	{
		G->vr_b1_flags = qc::VR_ADMelee_Flags (qk::VR_ADMELEE_PHANTOM);
		G->vr_b1_name = qstr::the_phantom_swordsman_s_sword;
		return;
	}
	if (xI == 10.0f)
	{
		G->vr_b1_flags = qc::VR_ADMelee_Flags (qk::VR_ADMELEE_DPRINCE);
		G->vr_b1_name = qstr::the_dark_prince_s_sword;
		return;
	}
	if (xI == 11.0f)
	{
		G->vr_b1_flags = qc::VR_ADMelee_Flags (qk::VR_ADMELEE_JUSTICE);
		G->vr_b1_name = qstr::the_justice_knight_s_sword;
		return;
	}
	if (xI == 12.0f)
	{
		G->vr_b1_flags = qc::VR_ADMelee_Flags (qk::VR_ADMELEE_JUDGE);
		G->vr_b1_name = qstr::the_judicator_s_sword;
	}
}

// vr_melee_sweep_test.qc:1007
void VR_B1_Give (Ent self, float xI)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_B1_Give);
	G->vr_b1_i = xI;
	G->vr_b1_frames = 0.0f;
	G->vr_b1_slot = -2.0f;
	G->vr_b1_same = 0.0f;
	qc::VR_B1_Pick (xI);
	qc::VRSetEntWeapon (self, qk::cVR_MainHand, G->vr_b1_wid);
	qc::VRSetEntWeaponFlags (self, qk::cVR_MainHand, G->vr_b1_flags);
	qc::VRSetEntWeaponInst (self, qk::cVR_MainHand, qc::WeaponInst_New (0.0f));
	qc::W_SetCurrentAmmoFor (self, qk::cVR_MainHand);
}

// vr_melee_sweep_test.qc:1021
float VR_B1_DecapShapeNo (Ent self, float xThing, float xOwn, float xF)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_B1_DecapShapeNo);
	int b = qc::VR_Blow (self, qk::cVR_MainHand).ofs ();
	Ent (b).set (&qfields::mh_thing, xThing);
	Ent (b).set (&qfields::mh_grip, G->vr_mline_grip);
	Ent (b).set (&qfields::mh_far, G->vr_mline_far);
	Ent (b).set (&qfields::mh_rgrip, G->vr_mline_grip);
	Ent (b).set (&qfields::mh_rfar, G->vr_mline_far);
	Ent (b).set (&qfields::mh_bfrom, xOwn);
	Ent (b).set (&qfields::mh_free, 0.0f);
	Ent (b).set (&qfields::mh_kind, qk::VR_MKIND_SLASH);
	Ent (b).set (&qfields::mh_wid, G->vr_b1_wid);
	// (the point that struck: there)
	Ent (b).set (&qfields::mh_c_f, xF);
	G->vr_decap_quiet = 1.0f;
	qc::VR_Decap_Slash (self, qk::cVR_MainHand, G->vr_mline_grip + ((G->vr_mline_far - G->vr_mline_grip) * xF), 1.0f);
	G->vr_decap_quiet = 0.0f;
	return QCPP_SEQ (G->vr_decap_no, qstr::the_hilt_or_handle) ||
	       QCPP_SEQ (G->vr_decap_no, qstr::the_chainsaw_s_body_or_handle) || QCPP_SEQ (G->vr_decap_no, qstr::the_pommel);
}

// vr_melee_sweep_test.qc:1040
void VR_B1_Check (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_B1_Check);
	float t0;
	float thing = qc::VR_Melee_Thing (p, qk::cVR_MainHand);
	float own = G->vr_mline_from.x;
	float from = qc::VR_Blade_From (thing, own);
	int n = bi::sprintf (qstr::s_slot_g_own_blade_from, G->vr_b1_name, G->vr_mline_slot, own).id ();
	F (OFS_RETURN) = qbi::vlen (G->vr_mline_far - G->vr_mline_grip);
	qc::VR_Test_Print (Str (QI (bi::sprintf (qstr::bladeone_s_blade_start_3f_of, n, from, F (OFS_RETURN)).bits ())));
	if ((own > 0.0f) && (own < 1.0f))
	{
		t0 = from == own;
		bi::sprintf (qstr::s_its_own_blade_from_is, n, from);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
	}
	qc::VR_Melee_Layout (thing);
	qc::VR_Melee_LayoutFrom (own);
	float f0 = -1.0f;
	float i = 0.0f;
	while (frame.turn () && (i < G->vr_mpt_n) && (f0 < 0.0f))
	{
		t0 = qc::VR_Melee_Strikes (game::at (G->vr_mpt_kind, i));
		bool t1 = (t0 != 0.0f) && (game::at (G->vr_mpt_f, i) > 0.0f);
		if (t0 && t1 && (game::at (G->vr_mpt_f, i) < 1.0f))
		{
			f0 = game::at (G->vr_mpt_f, i);
		}
		i = i + 1.0f;
	}
	t0 = qbi::fabs (f0 - from) < 9.99999975e-05f;
	bi::sprintf (qstr::s_the_melee_s_first_striking, n, f0);
	qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
	float on = from + ((1.0f - from) * 0.5f);
	float off = from * 0.5f;
	qc::VR_Melee_PartAt (thing, on, own);
	float sharpOn = !G->vr_mpart_blunt;
	qc::VR_Melee_PartAt (thing, off, own);
	float bluntOff = G->vr_mpart_blunt;
	t0 = (qc::VR_Blade_OnEdge (thing, own, on, 0.0f) && sharpOn) && !qc::VR_B1_DecapShapeNo (game::self (), thing, own, on);
	bi::sprintf (qstr::s_2f_along_is_the_edge, n, on, G->vr_decap_no);
	qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
	t0 = (!qc::VR_Blade_OnEdge (thing, own, off, 0.0f) && bluntOff) &&
	     qc::VR_B1_DecapShapeNo (game::self (), thing, own, off);
	bi::sprintf (qstr::s_2f_along_is_off_it, n, off, G->vr_decap_no);
	qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
	glm::vec3 line = G->vr_mline_far - G->vr_mline_grip;
	qc::VR_Blade_EdgePoint (thing, G->vr_mline_grip + (line * on));
	float skOn = G->vr_blade_f;
	qc::VR_Blade_EdgePoint (thing, G->vr_mline_grip + (line * off));
	t0 = qbi::fabs (skOn - on) < 9.99999975e-05f && qbi::fabs (G->vr_blade_f - from) < 9.99999975e-05f;
	bi::sprintf (qstr::s_a_limb_skewers_where_it, n, skOn, G->vr_blade_f);
	qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
}

// vr_melee_sweep_test.qc:1080
void VR_B1_Frame (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_B1_Frame);
	float ternary, ternary_77505;
	int was = G->self.ofs ();
	G->self = p;
	G->vr_b1_frames = G->vr_b1_frames + 1.0f;
	float thing = qc::VR_Melee_Thing (p, qk::cVR_MainHand);
	float ok = qc::VR_Melee_Line (p, qk::cVR_MainHand, thing) && (!G->vr_mline_free) && (G->vr_mline_slot >= 0.0f);
	if (ok != 0.0f)
	{
		ternary = G->vr_mline_slot;
	}
	else
	{
		ternary = -1.0f;
	}
	float slot = ternary;
	if (slot == G->vr_b1_slot)
	{
		ternary_77505 = G->vr_b1_same + 1.0f;
	}
	else
	{
		ternary_77505 = 0.0f;
	}
	G->vr_b1_same = ternary_77505;
	G->vr_b1_slot = slot;
	if (ok && (G->vr_b1_same >= 2.0f))
	{
		qc::VR_B1_Check (p);
	}
	else
	{
		if (G->vr_b1_frames < qk::VR_B1_GIVEUP)
		{
			G->self = Ent (was);
			return;
		}
		bi::sprintf (qstr::s_not_drawn_after_g_frames, G->vr_b1_name, G->vr_b1_frames, thing);
		qc::VR_Test_Check (0.0f, Str (QI (F (OFS_RETURN))));
	}
	if ((G->vr_b1_i + 1.0f) >= qk::VR_B1_N)
	{
		G->vr_b1_on = 0.0f;
		qc::VR_Test_Verdict ();
	}
	else
	{
		qc::VR_B1_Give (game::self (), G->vr_b1_i + 1.0f);
	}
	G->self = Ent (was);
}

// vr_melee_sweep_test.qc:1117
void VR_Melee_SweepTestFrame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Melee_SweepTestFrame);
	bool t0 = (G->vr_b1_on != 0.0f) && (bi::find (G->world, fld::classname, qstr::player).ofs () != G->world.ofs ());
	if (G->vr_b1_on && t0)
	{
		qc::VR_B1_Frame (Ent (QI (bi::find (G->world, fld::classname, qstr::player).bits ())));
	}
	float mode = qbi::cvar_hget (G->cvarh_vr_melee_sweep_test);
	if (!QI (mode))
	{
		return;
	}
	bi::cvar_set (qstr::vr_melee_sweep_test, qstr::n0);
	int p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	if (p == G->world.ofs ())
	{
		return;
	}
	if (mode == 2.0f)
	{
		qc::VR_BladeDump (Ent (p));
		return;
	}
	if (mode == 3.0f)
	{
		qc::VR_Melee_BladeShapeTest (Ent (p));
		return;
	}
	if (mode == 4.0f)
	{
		qc::VR_Melee_FistLineTest (Ent (p));
		return;
	}
	if (mode == 5.0f)
	{
		qc::VR_Melee_LineEndsTest (Ent (p));
		return;
	}
	if (mode == 6.0f)
	{
		qc::VR_Melee_MultiTest (Ent (p));
		return;
	}
	if (mode == 7.0f)
	{
		qc::VR_Test_BeginFlags (qstr::bladeone, qk::VR_TEST_LOUD);
		G->vr_b1_on = 1.0f;
		const SelfScope selfScope {Ent (p)};
		qc::VR_B1_Give (game::self (), 0.0f);
		return;
	}
	qc::VR_Melee_SweepTest (Ent (p));
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).

#endif // QVR_TESTS
