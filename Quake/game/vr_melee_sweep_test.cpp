// vr_melee_sweep_test.cpp -- the game code of QuakeC's vr_melee_sweep_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "decls/vr_melee.h"
#include "decls/base.h"
#include "decls/vr.h"
#include "decls/vr_ad.h"
#include "decls/vr_util.h"
#include "decls/weapons.h"
#include "gview/vr_melee_sweep_test.h"
#include "game_fields.h"
#include "game_ent.h"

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
namespace qb
{
} // namespace qb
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
	float i;
	int t0;
	glm::vec3 v0;
	// VR_Melee_Layout(xThing);
	qc::VR_Melee_Layout (xThing);
	// b.mh_thing = xThing;
	b.set (&qfields::mh_thing, xThing);
	// b.mh_free = FALSE;
	b.set (&qfields::mh_free, 0.0f);
	// b.mh_struck = world;
	b.set (&qfields::mh_struck, G->world);
	// b.mh_hit_ent = world;
	b.set (&qfields::mh_hit_ent, G->world);
	// b.mh_n = vr_mpt_n;
	b.set (&qfields::mh_n, G->vr_mpt_n);
	// vr_mline_bend = 0;
	G->vr_mline_bend = 0.0f;
	// vr_mline_free = FALSE;
	G->vr_mline_free = G->cVR_OffHand;
	// for(i = 0; i < vr_mpt_n; ++i)
	i = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(i < G->vr_mpt_n))
			break;
		// vr_mline_grip = xG0;
		G->vr_mline_grip = xG0;
		// vr_mline_far = xG0 + xA0 * xLen;
		G->vr_mline_far = xG0 + (xA0 * xLen);
		// vr_mline_near = xG0 - xA0 * xLen * 0.2;
		G->vr_mline_near = xG0 - ((xA0 * xLen) * 0.200000003f);
		// b.mh_pp[i] = VR_Melee_At(vr_mpt_f[i]);
		t0 = QI (i * 3.0f);
		v0.x = (qc::ArrayGet_mh_pp (QF (t0)), F (OFS_RETURN));
		v0.y = (qc::ArrayGet_mh_pp (QF (t0) + 1.0f), F (OFS_RETURN));
		v0.z = (qc::ArrayGet_mh_pp (QF (t0) + 2.0f), F (OFS_RETURN));
		QSETV (OFS_RETURN, qc::VR_Melee_At ((qc::ArrayGet_vr_mpt_f (i), F (OFS_RETURN))));
		QSETV3 (b, QI (v0.x), 336398, QV (OFS_RETURN));
		// vr_mline_grip = xG1;
		G->vr_mline_grip = xG1;
		// vr_mline_far = xG1 + xA1 * xLen;
		G->vr_mline_far = xG1 + (xA1 * xLen);
		// vr_mline_near = xG1 - xA1 * xLen * 0.2;
		G->vr_mline_near = xG1 - ((xA1 * xLen) * 0.200000003f);
		// b.mh_cp[i] = VR_Melee_At(vr_mpt_f[i]);
		t0 = QI (i * 3.0f);
		v0.x = (qc::ArrayGet_mh_cp (QF (t0)), F (OFS_RETURN));
		v0.y = (qc::ArrayGet_mh_cp (QF (t0) + 1.0f), F (OFS_RETURN));
		v0.z = (qc::ArrayGet_mh_cp (QF (t0) + 2.0f), F (OFS_RETURN));
		QSETV (OFS_RETURN, qc::VR_Melee_At ((qc::ArrayGet_vr_mpt_f (i), F (OFS_RETURN))));
		QSETV3 (b, QI (v0.x), 336420, QV (OFS_RETURN));
		// }
		i = i + 1.0f;
	}
	// b.mh_pgrip = xG0;
	b.set (&qfields::mh_pgrip, xG0);
	// b.mh_grip = xG1;
	b.set (&qfields::mh_grip, xG1);
	// b.mh_far = xG1 + xA1 * xLen;
	b.set (&qfields::mh_far, xG1 + (xA1 * xLen));
	// b.mh_hd_pg = xG0;
	b.set (&qfields::mh_hd_pg, xG0);
	// b.mh_hd_pf = xG0 + xA0 * xLen;
	b.set (&qfields::mh_hd_pf, xG0 + (xA0 * xLen));
	// b.mh_hd_py = xY;
	b.set (&qfields::mh_hd_py, xY);
	// b.mh_hd_cg = xG1;
	b.set (&qfields::mh_hd_cg, xG1);
	// b.mh_hd_cf = xG1 + xA1 * xLen;
	b.set (&qfields::mh_hd_cf, xG1 + (xA1 * xLen));
	// b.mh_hd_cy = xY;
	b.set (&qfields::mh_hd_cy, xY);
	// vr_msw_probe = TRUE;
	G->vr_msw_probe = G->TRUE_;
	// VR_Melee_Sweep(cVR_MainHand, b);
	qc::VR_Melee_Sweep (self, G->TRUE_, b);
	// vr_msw_probe = FALSE;
	G->vr_msw_probe = G->cVR_OffHand;
	// };
}

// vr_melee_sweep_test.qc:62
void VR_MSWT_Case ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_MSWT_Case);
	float xThing = F (OFS_PARM3);
	float xLen, hit, pt, t0, t1;
	int xName = I (OFS_PARM0);
	int b = I (OFS_PARM1);
	int xT = I (OFS_PARM2);
	int ternary;
	glm::vec3 xG0 = QV (OFS_PARM4);
	glm::vec3 xA0 = QV (OFS_PARM5);
	glm::vec3 xG1 = QV (OFS_PARM6);
	glm::vec3 xA1 = QV (OFS_PARM7);
	glm::vec3 xY, xC, at;
	// vector xC) VR_MSWT_Case =
	xY = QV (54559);
	xLen = F (54562);
	xC = QV (54605);
	// VR_MSWT_Probe(b, xThing, xG0, xA0, xG1, xA1, xY, xLen);
	qc::VR_MSWT_Probe (game::self (), Ent (b), xThing, xG0, xA0, xG1, xA1, xY, xLen);
	// float hit = (vr_msw_edge == xT);
	hit = G->vr_msw_edge.ofs () == xT;
	// vector at = vr_msw_edge_at;
	at = G->vr_msw_edge_at;
	// float pt = vr_msw_edge_i;
	pt = G->vr_msw_edge_i;
	// if(xT == world)
	if (xT == G->world.ofs ())
	{
		// hit = (vr_msw_wall_i >= 0);
		hit = G->vr_msw_wall_i >= 0.0f;
		// at = vr_msw_wall_at;
		at = G->vr_msw_wall_at;
		// pt = vr_msw_wall_i;
		pt = G->vr_msw_wall_i;
	}
	// vr_mswt_hit = hit;
	G->vr_mswt_hit = hit;
	// vr_mswt_at = at;
	G->vr_mswt_at = at;
	// bprint(sprintf("meleesweep: %s (%g lines): %s", xName, vr_rib_n, hit ? "hit" : "miss"));
	if (hit != 0.0f)
	{
		ternary = qstr::hit.id ();
	}
	else
	{
		ternary = qstr::miss.id ();
	}
	bi::bprint (bi::sprintf (qstr::meleesweep_s_g_lines_s, xName, G->vr_rib_n, ternary));
	// if(hit)
	if (hit != 0.0f)
	{
		// bprint(sprintf(" by point %g (%s), %.1f along the blade, %.1f off the target's middle", pt, vr_mpt_name[pt],
		qc::ArrayGet_vr_mpt_name (pt);
		// (at - xG1) * xA1, vlen(at - xC)));
		t0 = qdot (at - xG1, xA1);
		t1 = F (OFS_RETURN);
		F (OFS_RETURN) = qbi::vlen (at - xC);
		bi::bprint (bi::sprintf (qstr::by_point_g_s_1f_along, pt, t1, t0, F (OFS_RETURN)));
	}
	// bprint("\n");
	bi::bprint (qstr::nl);
	// };
	QCPP_DONE ();
	return;
}

// vr_melee_sweep_test.qc:85
void VR_Melee_SweepTest (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Melee_SweepTest);
	float thing, len, width, r, fA, fE, i, gapAt, gap, fz, s0, midD, alongD, t0, t1;
	int b, t, was, ternary;
	glm::vec3 hlo, hhi, fwd, side, O_, g0, g1, up, cA, cE, cB, hg0, hg1, pn, hc, cC, cF, cT, d0, d1, cD, v0;
	// float thing = VR_Melee_Thing(p, cVR_MainHand);
	thing = qc::VR_Melee_Thing (p, G->TRUE_);
	// if(!VR_Melee_Line(p, cVR_MainHand, thing) || thing == VR_MTHING_FIST || thing == VR_MTHING_NONE)
	t0 = !qc::VR_Melee_Line (p, G->TRUE_, thing);
	t0 = t0 || (thing == G->cVR_OffHand);
	t1 = thing == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
	if (t0 || t1)
	{
		// bprint(sprintf("meleesweep: the main hand holds no weapon to sweep (thing %g, %s): FAIL\n", thing, p.weaponmodel));
		bi::bprint (bi::sprintf (qstr::meleesweep_the_main_hand_holds_no, thing, E (p)->weaponmodel.bits ()));
		// return;
		return;
	}
	// float len = vlen(vr_mline_far - vr_mline_grip);
	len = qbi::vlen (G->vr_mline_far - G->vr_mline_grip);
	// VR_Melee_HeadOf(p, cVR_MainHand, thing);
	qc::VR_Melee_HeadOf (p, G->TRUE_, thing);
	// vector hlo = vr_mhead_lo;
	hlo = G->vr_mhead_lo;
	// vector hhi = vr_mhead_hi;
	hhi = G->vr_mhead_hi;
	// float width = vr_mline_shape_y;
	width = G->vr_mline_shape.y;
	// VR_Melee_Layout(thing);
	qc::VR_Melee_Layout (thing);
	// float r = VR_MELEE_RADIUS * max(0.25, cvar_hget(cvarh_vr_melee_range_multiplier)) * width;
	F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_melee_range_multiplier);
	r = (G->QVR_HS_LEFT_SHOULDER_HOLSTER_ * qbi::max_ (0.25f, F (OFS_RETURN))) * width;
	// vr_mpt_n, hlo, hhi));
	bi::bprint (
	    bi::sprintf (qstr::meleesweep_s_thing_g_its_line, E (p)->weaponmodel.bits (), thing, len, G->vr_mpt_n, hlo, hhi));
	// vr_mswt_fail = FALSE;
	G->vr_mswt_fail = G->cVR_OffHand;
	// makevectors('0 1 0' * p.v_angle_y);
	bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (p)->v_angle.y);
	// vector fwd = v_forward;
	fwd = G->v_forward;
	// vector side = v_right;
	side = G->v_right;
	// vector O = p.origin + fwd * (len + 40) + '0 0 24';
	O_ = (E (p)->origin + (fwd * (len + 40.0f))) + glm::vec3 (0.0f, 0.0f, 24.0f);
	// traceline(p.origin + '0 0 24', O + fwd * (len + 40), TRUE, p);
	bi::traceline (E (p)->origin + glm::vec3 (0.0f, 0.0f, 24.0f), O_ + (fwd * (len + 40.0f)), G->TRUE_, p);
	// if(trace_fraction < 1)
	if (G->trace_fraction < 1.0f)
	{
		// bprint("meleesweep: no room ahead: FAIL\n");
		bi::bprint (qstr::meleesweep_no_room_ahead_fail_nl);
		// return;
		return;
	}
	// entity b = spawn();
	b = bi::spawn ().ofs ();
	// b.mh_hd_lo = hlo;
	Ent (b).set (&qfields::mh_hd_lo, hlo);
	// b.mh_hd_hi = hhi;
	Ent (b).set (&qfields::mh_hd_hi, hhi);
	// b.mh_bwidth = width;
	Ent (b).set (&qfields::mh_bwidth, width);
	// entity t = spawn();
	t = bi::spawn ().ofs ();
	// t.classname = "vr_meleesweep_target";
	Ent (t).set (&qfields::classname, qstr::vr_meleesweep_target);
	// t.solid = SOLID_BBOX;
	Ent (t).set (&qfields::solid, G->VR_ATT_DAGGER_);
	// t.movetype = MOVETYPE_NONE;
	Ent (t).set (&qfields::movetype, 0.0f);
	// t.takedamage = DAMAGE_AIM;
	Ent (t).set (&qfields::takedamage, G->VR_ATT_DAGGER_);
	// t.health = 1000;
	Ent (t).set (&qfields::health, 1000.0f);
	// entity was = self;
	was = G->self.ofs ();
	// self = p;
	G->self = p;
	// vector g0 = O - side * (len * 0.5) - fwd * 12;
	g0 = (O_ - (side * (len * 0.5f))) - (fwd * 12.0f);
	// vector g1 = g0 + fwd * 24;
	g1 = g0 + (fwd * 24.0f);
	// vector up = '0 0 1';
	up = glm::vec3 (0.0f, 0.0f, 1.0f);
	// float fA = 0.55;
	fA = 0.550000012f;
	// vector cA = O - side * (len * 0.5) + side * (len * fA);
	v0 = O_ - (side * (len * 0.5f));
	cA = v0 + (side * (len * fA));
	// setorigin(t, cA);
	bi::setorigin (Ent (t), cA);
	// setsize(t, '-10 -10 -10', '10 10 10');
	bi::setsize (Ent (t), glm::vec3 (-10.0f, -10.0f, -10.0f), glm::vec3 (10.0f, 10.0f, 10.0f));
	// VR_MSWT_Case("A (the blade's middle across a box)", b, t, thing, g0, side, g1, side, up, len, cA);
	QSETV (54559, up);
	F (54562) = len;
	QSETV (54605, cA);
	QCALL (qc::VR_MSWT_Case, qstr::a_the_blade_s_middle_across.id (), b, t, thing, g0, side, g1, side);
	// if(!vr_mswt_hit || fabs((vr_mswt_at - g1) * side - len * fA) > 10)
	t0 = !G->vr_mswt_hit;
	if (!QI (t0))
	{
		t1 = qbi::fabs (qdot (G->vr_mswt_at - g1, side) - (len * fA)) > 10.0f;
	}
	if (t0 || t1)
	{
		// bprint("meleesweep: A FAIL\n");
		bi::bprint (qstr::meleesweep_a_fail_nl);
		// vr_mswt_fail = TRUE;
		G->vr_mswt_fail = G->TRUE_;
	}
	// float fE = 0.85;
	fE = 0.850000024f;
	// vector cE = O - side * (len * 0.5) + side * (len * fE);
	v0 = O_ - (side * (len * 0.5f));
	cE = v0 + (side * (len * fE));
	// setorigin(t, cE);
	bi::setorigin (Ent (t), cE);
	// setsize(t, '-3 -3 -3', '3 3 3');
	bi::setsize (Ent (t), glm::vec3 (-3.0f, -3.0f, -3.0f), glm::vec3 (3.0f, 3.0f, 3.0f));
	// VR_MSWT_Case("E (only the outer third across a box)", b, t, thing, g0, side, g1, side, up, len, cE);
	QSETV (54559, up);
	F (54562) = len;
	QSETV (54605, cE);
	QCALL (qc::VR_MSWT_Case, qstr::e_only_the_outer_third_across.id (), b, t, thing, g0, side, g1, side);
	// if(!vr_mswt_hit)
	if (!QI (G->vr_mswt_hit))
	{
		// bprint("meleesweep: E FAIL\n");
		bi::bprint (qstr::meleesweep_e_fail_nl);
		// vr_mswt_fail = TRUE;
		G->vr_mswt_fail = G->TRUE_;
	}
	// setsize(t, '-10 -10 -10', '10 10 10');
	bi::setsize (Ent (t), glm::vec3 (-10.0f, -10.0f, -10.0f), glm::vec3 (10.0f, 10.0f, 10.0f));
	// float gapAt = -1;
	gapAt = -1.0f;
	// float gap = 0;
	gap = 0.0f;
	// for(i = 0; i + 1 < vr_mpt_n; ++i)
	i = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!((i + 1.0f) < G->vr_mpt_n))
			break;
		// if(VR_Melee_Strikes(vr_mpt_kind[i]) && VR_Melee_Strikes(vr_mpt_kind[i + 1]) && vr_mpt_f[i + 1] - vr_mpt_f[i] > gap)
		t0 = qc::VR_Melee_Strikes ((qc::ArrayGet_vr_mpt_kind (i), F (OFS_RETURN)));
		t1 = t0 != 0.0f;
		if (QI (t1))
		{
			F (OFS_RETURN) = qc::VR_Melee_Strikes ((qc::ArrayGet_vr_mpt_kind (i + 1.0f), F (OFS_RETURN)));
		}
		t0 = t0 && F (OFS_RETURN);
		if (QI (t0))
		{
			qc::ArrayGet_vr_mpt_f (i + 1.0f);
			t1 = F (OFS_RETURN);
			t1 = t1 - (qc::ArrayGet_vr_mpt_f (i), F (OFS_RETURN));
			t1 = t1 > gap;
		}
		if (t0 && t1)
		{
			// gap = vr_mpt_f[i + 1] - vr_mpt_f[i];
			qc::ArrayGet_vr_mpt_f (i + 1.0f);
			t0 = F (OFS_RETURN);
			gap = t0 - (qc::ArrayGet_vr_mpt_f (i), F (OFS_RETURN));
			// gapAt = (vr_mpt_f[i] + vr_mpt_f[i + 1]) * 0.5;
			qc::ArrayGet_vr_mpt_f (i);
			t0 = F (OFS_RETURN);
			t0 = t0 + (qc::ArrayGet_vr_mpt_f (i + 1.0f), F (OFS_RETURN));
			gapAt = t0 * 0.5f;
		}
		// }
		i = i + 1.0f;
	}
	// if(gapAt > 0)
	if (gapAt > 0.0f)
	{
		// vector cB = O - side * (len * 0.5) + side * (len * gapAt);
		v0 = O_ - (side * (len * 0.5f));
		cB = v0 + (side * (len * gapAt));
		// setorigin(t, cB);
		bi::setorigin (Ent (t), cB);
		// setsize(t, '-0.5 -0.5 -20', '0.5 0.5 20');
		bi::setsize (Ent (t), glm::vec3 (-0.5f, -0.5f, -20.0f), glm::vec3 (0.5f, 0.5f, 20.0f));
		// bprint(sprintf("meleesweep: B's gap %.1f units (the points' lines %.1f thick)\n", gap * len, r));
		bi::bprint (bi::sprintf (qstr::meleesweep_b_s_gap_1f_units, gap * len, r));
		// VR_MSWT_Case("B (a thin pole between two points)", b, t, thing, g0, side, g1, side, up, len, cB);
		QSETV (54559, up);
		F (54562) = len;
		QSETV (54605, cB);
		QCALL (qc::VR_MSWT_Case, qstr::b_a_thin_pole_between_two.id (), b, t, thing, g0, side, g1, side);
		// if(!vr_mswt_hit)
		if (!QI (G->vr_mswt_hit))
		{
			// bprint("meleesweep: B FAIL\n");
			bi::bprint (qstr::meleesweep_b_fail_nl);
			// vr_mswt_fail = TRUE;
			G->vr_mswt_fail = G->TRUE_;
		}
		// if(hhi != '0 0 0')
	}
	if (qvne (hhi, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		// vector hg0 = O - up * (len * (hlo_x + hhi_x) * 0.5) - fwd * 12;
		hg0 = (O_ - (up * ((len * (hlo.x + hhi.x)) * 0.5f))) - (fwd * 12.0f);
		// vector hg1 = hg0 + fwd * 24;
		hg1 = hg0 + (fwd * 24.0f);
		// vector pn = normalize(VR_Cross(side, up));
		pn = qbi::normalize (qc::VR_Cross (side, up));
		// vector hc = O + pn * (len * (hlo_y + hhi_y) * 0.5);
		hc = O_ + (pn * ((len * (hlo.y + hhi.y)) * 0.5f));
		// vector cC = hc + side * (len * hhi_z * 0.7 + 2);
		cC = hc + (side * (((len * hhi.z) * 0.699999988f) + 2.0f));
		// setorigin(t, cC);
		bi::setorigin (Ent (t), cC);
		// setsize(t, '-2 -2 -2', '2 2 2');
		bi::setsize (Ent (t), glm::vec3 (-2.0f, -2.0f, -2.0f), glm::vec3 (2.0f, 2.0f, 2.0f));
		// len * (hhi_x - hlo_x), len * (hhi_y - hlo_y), len * hhi_z * 2, len * hhi_z * 0.7 + 2));
		bi::bprint (bi::sprintf (qstr::meleesweep_c_s_head_1f_long,
		                         len * (hhi.x - hlo.x),
		                         len * (hhi.y - hlo.y),
		                         (len * hhi.z) * 2.0f,
		                         ((len * hhi.z) * 0.699999988f) + 2.0f));
		// VR_MSWT_Case("C (a box beside the head)", b, t, thing, hg0, up, hg1, up, side, len, cC);
		QSETV (54559, side);
		F (54562) = len;
		QSETV (54605, cC);
		QCALL (qc::VR_MSWT_Case, qstr::c_a_box_beside_the_head.id (), b, t, thing, hg0, up, hg1, up);
		// if(!vr_mswt_hit)
		if (!QI (G->vr_mswt_hit))
		{
			// bprint("meleesweep: C FAIL\n");
			bi::bprint (qstr::meleesweep_c_fail_nl);
			// vr_mswt_fail = TRUE;
			G->vr_mswt_fail = G->TRUE_;
		}
		// vector cF = hc + side * (len * hhi_z + r + 3 + 2);
		cF = hc + (side * ((((len * hhi.z) + r) + 3.0f) + 2.0f));
		// setorigin(t, cF);
		bi::setorigin (Ent (t), cF);
		// VR_MSWT_Case("F (a box clear of the head)", b, t, thing, hg0, up, hg1, up, side, len, cF);
		QSETV (54559, side);
		F (54562) = len;
		QSETV (54605, cF);
		QCALL (qc::VR_MSWT_Case, qstr::f_a_box_clear_of_the.id (), b, t, thing, hg0, up, hg1, up);
		// if(vr_mswt_hit)
		if (G->vr_mswt_hit != 0.0f)
		{
			// bprint("meleesweep: F FAIL\n");
			bi::bprint (qstr::meleesweep_f_fail_nl);
			// vr_mswt_fail = TRUE;
			G->vr_mswt_fail = G->TRUE_;
		}
		// else
		// vector cT = O - side * (len * 0.5) + side * (len + r + 3 + 2);
	}
	else
	{
		v0 = O_ - (side * (len * 0.5f));
		cT = v0 + (side * (((len + r) + 3.0f) + 2.0f));
		// setorigin(t, cT);
		bi::setorigin (Ent (t), cT);
		// setsize(t, '-2 -2 -2', '2 2 2');
		bi::setsize (Ent (t), glm::vec3 (-2.0f, -2.0f, -2.0f), glm::vec3 (2.0f, 2.0f, 2.0f));
		// VR_MSWT_Case("F (a box clear past the tip)", b, t, thing, g0, side, g1, side, up, len, cT);
		QSETV (54559, up);
		F (54562) = len;
		QSETV (54605, cT);
		QCALL (qc::VR_MSWT_Case, qstr::f_a_box_clear_past_the.id (), b, t, thing, g0, side, g1, side);
		// if(vr_mswt_hit)
		if (G->vr_mswt_hit != 0.0f)
		{
			// bprint("meleesweep: F FAIL\n");
			bi::bprint (qstr::meleesweep_f_fail_nl);
			// vr_mswt_fail = TRUE;
			G->vr_mswt_fail = G->TRUE_;
		}
		// setorigin(t, p.origin + '0 0 -4000');
	}
	bi::setorigin (Ent (t), E (p)->origin + glm::vec3 (0.0f, 0.0f, -4000.0f));
	// setsize(t, '0 0 0', '0 0 0');
	bi::setsize (Ent (t), glm::vec3 (0.0f, 0.0f, 0.0f), glm::vec3 (0.0f, 0.0f, 0.0f));
	// traceline(O, O - '0 0 400', TRUE, p);
	bi::traceline (O_, O_ - glm::vec3 (0.0f, 0.0f, 400.0f), G->TRUE_, p);
	// if(trace_fraction < 1 && trace_plane_normal_z > 0.9)
	t1 = G->trace_plane_normal.z > 0.899999976f;
	if ((G->trace_fraction < 1.0f) && t1)
	{
		// float fz = trace_endpos_z;
		fz = G->trace_endpos.z;
		// vector d0 = O - side * (len * 0.5);
		d0 = O_ - (side * (len * 0.5f));
		// d0_z = fz + 4;
		d0.z = fz + 4.0f;
		// vector d1 = d0;
		d1 = d0;
		// d1_z = fz - 3;
		d1.z = fz - 3.0f;
		// vector cD = d1 + side * (len * 0.6);
		cD = d1 + (side * (len * 0.600000024f));
		// cD_z = fz;
		cD.z = fz;
		// VR_MSWT_Case("D (the blade flat onto the floor)", b, world, thing, d0, side, d1, side, up, len, cD);
		QSETV (54559, up);
		F (54562) = len;
		QSETV (54605, cD);
		QCALL (qc::VR_MSWT_Case, qstr::d_the_blade_flat_onto_the.id (), b, G->world, thing, d0, side, d1, side);
		// float s0 = 1;
		s0 = 1.0f;
		// for(i = 0; i < vr_mpt_n; ++i)
		i = 0.0f;
		for (;;)
		{
			frame.loop ();
			if (!(i < G->vr_mpt_n))
				break;
			// if(VR_Melee_Strikes(vr_mpt_kind[i]))
			t0 = qc::VR_Melee_Strikes ((qc::ArrayGet_vr_mpt_kind (i), F (OFS_RETURN))) != 0.0f;
			if (QI (t0))
			{
				// s0 = min(s0, vr_mpt_f[i]);
				qc::ArrayGet_vr_mpt_f (i);
				s0 = qbi::min_ (s0, F (OFS_RETURN));
			}
			// }
			i = i + 1.0f;
		}
		// float midD = len * (s0 + 1) * 0.5;
		midD = (len * (s0 + 1.0f)) * 0.5f;
		// float alongD = (vr_mswt_at - d1) * side;
		alongD = qdot (G->vr_mswt_at - d1, side);
		// bprint(sprintf("meleesweep: D's striking part's middle %.1f along the blade; it landed %.1f\n", midD, alongD));
		bi::bprint (bi::sprintf (qstr::meleesweep_d_s_striking_part_s, midD, alongD));
		// if(!vr_mswt_hit || fabs(alongD - midD) > len * 0.15 || fabs(vr_mswt_at_z - fz) > 1)
		t0 = !G->vr_mswt_hit;
		if (!QI (t0))
		{
			t1 = qbi::fabs (alongD - midD) > (len * 0.150000006f);
		}
		if ((t0 || t1) || qbi::fabs (G->vr_mswt_at.z - fz) > 1.0f)
		{
			// bprint("meleesweep: D FAIL\n");
			bi::bprint (qstr::meleesweep_d_fail_nl);
			// vr_mswt_fail = TRUE;
			G->vr_mswt_fail = G->TRUE_;
		}
		// else
		// bprint("meleesweep: D: no floor under the test\n");
	}
	else
	{
		bi::bprint (qstr::meleesweep_d_no_floor_under_the);
		// self = was;
	}
	G->self = Ent (was);
	// remove(t);
	bi::remove (Ent (t));
	// remove(b);
	bi::remove (Ent (b));
	// bprint(vr_mswt_fail ? "meleesweep: FAIL\n" : "meleesweep: PASS\n");
	if (G->vr_mswt_fail != 0.0f)
	{
		ternary = qstr::meleesweep_fail_nl.id ();
	}
	else
	{
		ternary = qstr::meleesweep_pass_nl.id ();
	}
	bi::bprint (Str (ternary));
	// };
}

// vr_melee_sweep_test.qc:281
float VR_MSWT_LineProbe (Ent self, Ent b, Ent xT, float xThing, glm::vec3 xD, float xBent, float xWidth)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_MSWT_LineProbe);
	float i, bend;
	int t0;
	glm::vec3 v0, v1;
	// VR_Melee_Line(self, cVR_MainHand, xThing); // (afresh: the sweep's own may have laid out another)
	qc::VR_Melee_Line (self, G->TRUE_, xThing);
	// float bend = vr_mline_bend;
	bend = G->vr_mline_bend;
	// if(!xBent)
	if (!QI (xBent))
	{
		// vr_mline_bend = 0;
		G->vr_mline_bend = 0.0f;
	}
	// VR_Melee_Layout(xThing);
	qc::VR_Melee_Layout (xThing);
	// VR_Melee_LayoutFrom(vr_mline_from_x); // (a blade start of its own: its striking points from it)
	qc::VR_Melee_LayoutFrom (G->vr_mline_from.x);
	// b.mh_thing = xThing;
	b.set (&qfields::mh_thing, xThing);
	// b.mh_free = FALSE;
	b.set (&qfields::mh_free, 0.0f);
	// b.mh_struck = world;
	b.set (&qfields::mh_struck, G->world);
	// b.mh_hit_ent = world;
	b.set (&qfields::mh_hit_ent, G->world);
	// b.mh_n = vr_mpt_n;
	b.set (&qfields::mh_n, G->vr_mpt_n);
	// b.mh_bwidth = xWidth;
	b.set (&qfields::mh_bwidth, xWidth);
	// for(i = 0; i < vr_mpt_n; ++i)
	i = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(i < G->vr_mpt_n))
			break;
		// b.mh_pp[i] = VR_Melee_At(vr_mpt_f[i]);
		t0 = QI (i * 3.0f);
		v0.x = (qc::ArrayGet_mh_pp (QF (t0)), F (OFS_RETURN));
		v0.y = (qc::ArrayGet_mh_pp (QF (t0) + 1.0f), F (OFS_RETURN));
		v0.z = (qc::ArrayGet_mh_pp (QF (t0) + 2.0f), F (OFS_RETURN));
		QSETV (OFS_RETURN, qc::VR_Melee_At ((qc::ArrayGet_vr_mpt_f (i), F (OFS_RETURN))));
		QSETV3 (b, QI (v0.x), 337037, QV (OFS_RETURN));
		// b.mh_cp[i] = b.mh_pp[i] + xD;
		t0 = QI (i * 3.0f);
		v0.x = (qc::ArrayGet_mh_cp (QF (t0)), F (OFS_RETURN));
		v0.y = (qc::ArrayGet_mh_cp (QF (t0) + 1.0f), F (OFS_RETURN));
		v0.z = (qc::ArrayGet_mh_cp (QF (t0) + 2.0f), F (OFS_RETURN));
		t0 = QI (i * 3.0f);
		v1.x = (qc::ArrayGet_mh_pp (QF (t0)), F (OFS_RETURN));
		v1.y = (qc::ArrayGet_mh_pp (QF (t0) + 1.0f), F (OFS_RETURN));
		v1.z = (qc::ArrayGet_mh_pp (QF (t0) + 2.0f), F (OFS_RETURN));
		QSETV3 (b, QI (v0.x), 337061, QCPP_LOADV3 (b, QI (v1.x)) + xD);
		// }
		i = i + 1.0f;
	}
	// vr_mline_bend = bend;
	G->vr_mline_bend = bend;
	// b.mh_pgrip = vr_mline_grip;
	b.set (&qfields::mh_pgrip, G->vr_mline_grip);
	// b.mh_grip = vr_mline_grip + xD;
	b.set (&qfields::mh_grip, G->vr_mline_grip + xD);
	// b.mh_far = vr_mline_far + xD;
	b.set (&qfields::mh_far, G->vr_mline_far + xD);
	// b.mh_hd_lo = b.mh_hd_hi = '0 0 0';
	b.set (&qfields::mh_hd_hi, glm::vec3 (0.0f, 0.0f, 0.0f));
	b.set (&qfields::mh_hd_lo, glm::vec3 (0.0f, 0.0f, 0.0f));
	// vr_msw_probe = TRUE;
	G->vr_msw_probe = G->TRUE_;
	// VR_Melee_Sweep(cVR_MainHand, b);
	qc::VR_Melee_Sweep (self, G->TRUE_, b);
	// vr_msw_probe = FALSE;
	G->vr_msw_probe = G->cVR_OffHand;
	// return vr_msw_edge == xT;
	return G->vr_msw_edge == xT;
}

// vr_melee_sweep_test.qc:314
void VR_Melee_BladeShapeTest (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Melee_BladeShapeTest);
	float thing, len, rBase, fail, most, f, i, co, so, ci, si, ok, w1, ww, wok, t0;
	int was, b, t, ternary, ternary_77558, ternary_77559;
	glm::vec3 grip, far_, half, across, a, d, mostAt, mostLine, at, line, out, outer, inner;
	bool t4;
	// entity was = self;
	was = G->self.ofs ();
	// self = p;
	G->self = p;
	// float thing = VR_Melee_Thing(p, cVR_MainHand);
	thing = qc::VR_Melee_Thing (p, G->TRUE_);
	// if(!VR_Melee_Line(p, cVR_MainHand, thing) || thing == VR_MTHING_FIST || thing == VR_MTHING_NONE)
	t0 = !qc::VR_Melee_Line (p, G->TRUE_, thing);
	t0 = t0 || (thing == G->cVR_OffHand);
	t4 = thing == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
	if (t0 || t4)
	{
		// bprint(sprintf("bladeshape: the main hand holds no weapon (thing %g, %s): FAIL\n", thing, p.weaponmodel));
		bi::bprint (bi::sprintf (qstr::bladeshape_the_main_hand_holds_no, thing, E (p)->weaponmodel.bits ()));
		// self = was;
		G->self = Ent (was);
		// return;
		return;
	}
	// vector grip = vr_mline_grip, far = vr_mline_far;
	grip = G->vr_mline_grip;
	far_ = G->vr_mline_far;
	// float len = vlen(far - grip);
	len = qbi::vlen (far_ - grip);
	// float rBase = VR_MELEE_RADIUS * max(0.25, cvar_hget(cvarh_vr_melee_range_multiplier));
	F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_melee_range_multiplier);
	rBase = G->QVR_HS_LEFT_SHOULDER_HOLSTER_ * qbi::max_ (0.25f, F (OFS_RETURN));
	// vr_mline_slot, vr_mline_shape, vr_mline_bend, len, vlen(vr_mline_near - grip) / max(1, len)));
	t0 = qbi::vlen (G->vr_mline_near - grip);
	t0 = t0 / qbi::max_ (1.0f, len);
	bi::bprint (bi::sprintf (qstr::bladeshape_s_slot_g_shape_v,
	                         E (p)->weaponmodel.bits (),
	                         G->vr_mline_slot,
	                         G->vr_mline_shape,
	                         G->vr_mline_bend,
	                         len,
	                         t0));
	// vector half = VR_Melee_At(0.5);
	half = qc::VR_Melee_At (0.5f);
	// half_z));
	bi::bprint (bi::sprintf (qstr::bladeshape_at_0_5_world_2f, half.x, half.y, half.z));
	// float fail = FALSE;
	fail = 0.0f;
	// entity b = spawn();
	b = bi::spawn ().ofs ();
	// entity t = spawn();
	t = bi::spawn ().ofs ();
	// t.classname = "vr_meleesweep_target";
	Ent (t).set (&qfields::classname, qstr::vr_meleesweep_target);
	// t.solid = SOLID_BBOX;
	Ent (t).set (&qfields::solid, G->VR_ATT_DAGGER_);
	// t.movetype = MOVETYPE_NONE;
	Ent (t).set (&qfields::movetype, 0.0f);
	// t.takedamage = DAMAGE_AIM;
	Ent (t).set (&qfields::takedamage, G->VR_ATT_DAGGER_);
	// t.health = 1000;
	Ent (t).set (&qfields::health, 1000.0f);
	// setsize(t, '-1 -1 -1', '1 1 1');
	bi::setsize (Ent (t), glm::vec3 (-1.0f, -1.0f, -1.0f), glm::vec3 (1.0f, 1.0f, 1.0f));
	// vector across = VR_Melee_ModelY(p, cVR_MainHand, far - grip);
	across = qc::VR_Melee_ModelY (p, G->TRUE_, far_ - grip);
	// vector a = normalize(far - grip);
	a = qbi::normalize (far_ - grip);
	// vector d = across * 24;
	d = across * 24.0f;
	// if(vr_mline_bend)
	if (G->vr_mline_bend != 0.0f)
	{
		// float most = 0;
		most = 0.0f;
		// vector mostAt = grip;
		mostAt = grip;
		// vector mostLine = grip;
		mostLine = grip;
		// VR_Melee_Layout(thing);
		qc::VR_Melee_Layout (thing);
		// VR_Melee_LayoutFrom(vr_mline_from_x);
		qc::VR_Melee_LayoutFrom (G->vr_mline_from.x);
		// for(i = 0; i < vr_mpt_n; ++i)
		i = 0.0f;
		for (;;)
		{
			frame.loop ();
			if (!(i < G->vr_mpt_n))
				break;
			// f = vr_mpt_f[i];
			f = (qc::ArrayGet_vr_mpt_f (i), F (OFS_RETURN));
			// if(f <= 0)
			if (f <= 0.0f)
			{
				// continue;
				// vector at = VR_Melee_At(f);
			}
			else
			{
				at = qc::VR_Melee_At (f);
				// vector line = grip + (far - grip) * f;
				line = grip + ((far_ - grip) * f);
				// if(vlen(at - line) > most)
				t0 = qbi::vlen (at - line) > most;
				if (QI (t0))
				{
					// most = vlen(at - line);
					most = qbi::vlen (at - line);
					// mostAt = at;
					mostAt = at;
					// mostLine = line;
					mostLine = line;
				}
				// }
			}
			i = i + 1.0f;
		}
		// vector out = normalize(mostAt - mostLine);
		out = qbi::normalize (mostAt - mostLine);
		// vector outer = mostAt + out * (1 + rBase * 0.5) + d * 0.5;
		outer = (mostAt + (out * (1.0f + (rBase * 0.5f)))) + (d * 0.5f);
		// vector inner = mostLine - out * (1 + rBase * 0.5) + d * 0.5;
		inner = (mostLine - (out * (1.0f + (rBase * 0.5f)))) + (d * 0.5f);
		// setorigin(t, outer);
		bi::setorigin (Ent (t), outer);
		// float co = VR_MSWT_LineProbe(b, t, thing, d, TRUE, 1);
		co = qc::VR_MSWT_LineProbe (game::self (), Ent (b), Ent (t), thing, d, G->TRUE_, 1.0f);
		// float so = VR_MSWT_LineProbe(b, t, thing, d, FALSE, 1);
		so = qc::VR_MSWT_LineProbe (game::self (), Ent (b), Ent (t), thing, d, G->cVR_OffHand, 1.0f);
		// setorigin(t, inner);
		bi::setorigin (Ent (t), inner);
		// float ci = VR_MSWT_LineProbe(b, t, thing, d, TRUE, 1);
		ci = qc::VR_MSWT_LineProbe (game::self (), Ent (b), Ent (t), thing, d, G->TRUE_, 1.0f);
		// float si = VR_MSWT_LineProbe(b, t, thing, d, FALSE, 1);
		si = qc::VR_MSWT_LineProbe (game::self (), Ent (b), Ent (t), thing, d, G->cVR_OffHand, 1.0f);
		// float ok = ((most > 2) && co && !so && !ci && si);
		t0 = ((most > 2.0f) && co) && (!so);
		ok = (t0 && (!ci)) && si;
		// "the line %g; inside %g, %g: %s\n", most, ((mostLine - grip) * a) / max(1, len), co, so, ci, si,
		t0 = qdot (mostLine - grip, a);
		t0 = t0 / qbi::max_ (1.0f, len);
		// ok ? "PASS" : "FAIL"));
		t4 = ok != 0.0f;
		if (t4)
		{
			ternary = qstr::pass.id ();
		}
		else
		{
			ternary = qstr::fail.id ();
		}
		bi::bprint (bi::sprintf (qstr::bladeshape_curve_2f_units_off_the, most, t0, co, so, ci, si, ternary));
		// fail = (fail || !ok);
		fail = fail || (!ok);
		// else
		// bprint("bladeshape: curve: straight\n");
	}
	else
	{
		bi::bprint (qstr::bladeshape_curve_straight_nl);
		// setorigin(t, far + d * 0.5 + a * (rBase * 1.5 + 1));
	}
	bi::setorigin (Ent (t), (far_ + (d * 0.5f)) + (a * ((rBase * 1.5f) + 1.0f)));
	// float w1 = VR_MSWT_LineProbe(b, t, thing, d, TRUE, 1);
	w1 = qc::VR_MSWT_LineProbe (game::self (), Ent (b), Ent (t), thing, d, G->TRUE_, 1.0f);
	// float ww = VR_MSWT_LineProbe(b, t, thing, d, TRUE, vr_mline_shape_y);
	ww = qc::VR_MSWT_LineProbe (game::self (), Ent (b), Ent (t), thing, d, G->TRUE_, G->vr_mline_shape.y);
	// float wok = (!w1 && (vr_mline_shape_y < 2 || ww));
	wok = !w1 && ((G->vr_mline_shape.y < 2.0f) || ww);
	// vr_mline_shape_y, rBase * 1.5, w1, ww, wok ? "PASS" : "FAIL"));
	t0 = rBase * 1.5f;
	if (wok != 0.0f)
	{
		ternary_77558 = qstr::pass.id ();
	}
	else
	{
		ternary_77558 = qstr::fail.id ();
	}
	bi::bprint (bi::sprintf (qstr::bladeshape_width_2f_a_box_1f, G->vr_mline_shape.y, t0, w1, ww, ternary_77558));
	// fail = (fail || !wok);
	fail = fail || (!wok);
	// self = was;
	G->self = Ent (was);
	// remove(t);
	bi::remove (Ent (t));
	// remove(b);
	bi::remove (Ent (b));
	// bprint(fail ? "bladeshape: FAIL\n" : "bladeshape: PASS\n");
	if (fail != 0.0f)
	{
		ternary_77559 = qstr::bladeshape_fail_nl.id ();
	}
	else
	{
		ternary_77559 = qstr::bladeshape_pass_nl.id ();
	}
	bi::bprint (Str (ternary_77559));
	// };
}

// vr_melee_sweep_test.qc:414
float VR_MSWT_FistProbe (Ent self, Ent b, Ent xT, glm::vec3 xGrip, glm::vec3 xFar, glm::vec3 xD, float xWidth)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_MSWT_FistProbe);
	// VR_Melee_Layout(VR_MTHING_FIST);
	qc::VR_Melee_Layout (G->cVR_OffHand);
	// b.mh_thing = VR_MTHING_FIST;
	b.set (&qfields::mh_thing, 0.0f);
	// b.mh_free = FALSE;
	b.set (&qfields::mh_free, 0.0f);
	// b.mh_struck = world;
	b.set (&qfields::mh_struck, G->world);
	// b.mh_hit_ent = world;
	b.set (&qfields::mh_hit_ent, G->world);
	// b.mh_n = vr_mpt_n;
	b.set (&qfields::mh_n, G->vr_mpt_n);
	// b.mh_bwidth = xWidth;
	b.set (&qfields::mh_bwidth, xWidth);
	// b.mh_pp[0] = xGrip;
	QSETV3 (b, fld::mh_pp, 337374, xGrip);
	// b.mh_cp[0] = xGrip + xD;
	QSETV3 (b, fld::mh_cp, 337377, xGrip + xD);
	// b.mh_pp[1] = xFar;
	QSETV3 (b, I (g::mh_pp + 3), 337379, xFar);
	// b.mh_cp[1] = xFar + xD;
	QSETV3 (b, I (g::mh_cp + 3), 337382, xFar + xD);
	// b.mh_pgrip = xGrip;
	b.set (&qfields::mh_pgrip, xGrip);
	// b.mh_grip = xGrip + xD;
	b.set (&qfields::mh_grip, xGrip + xD);
	// b.mh_far = xFar + xD;
	b.set (&qfields::mh_far, xFar + xD);
	// b.mh_hd_lo = b.mh_hd_hi = '0 0 0';
	b.set (&qfields::mh_hd_hi, glm::vec3 (0.0f, 0.0f, 0.0f));
	b.set (&qfields::mh_hd_lo, glm::vec3 (0.0f, 0.0f, 0.0f));
	// vr_msw_probe = TRUE;
	G->vr_msw_probe = G->TRUE_;
	// VR_Melee_Sweep(cVR_MainHand, b);
	qc::VR_Melee_Sweep (self, G->TRUE_, b);
	// vr_msw_probe = FALSE;
	G->vr_msw_probe = G->cVR_OffHand;
	// return vr_msw_edge == xT;
	return G->vr_msw_edge == xT;
}

// vr_melee_sweep_test.qc:437
void VR_Melee_FistLineTest (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Melee_FistLineTest);
	float thing, width, now, def, rBase, apart, reaches, ok, t0;
	int was, b, t, ternary;
	glm::vec3 h, grip, far_, nearEnd, fwd, up, lg, lf, ln, dGrip, dFar, moved, across, d, v9;
	// entity was = self;
	was = G->self.ofs ();
	// self = p;
	G->self = p;
	// float thing = VR_Melee_Thing(p, cVR_MainHand);
	thing = qc::VR_Melee_Thing (p, G->TRUE_);
	// if(thing != VR_MTHING_FIST || !VR_Melee_Line(p, cVR_MainHand, thing))
	if (thing != G->cVR_OffHand || !qc::VR_Melee_Line (p, G->TRUE_, thing))
	{
		// bprint(sprintf("fistline: the main hand is not empty (thing %g, %s): FAIL\n", thing, p.weaponmodel));
		bi::bprint (bi::sprintf (qstr::fistline_the_main_hand_is_not, thing, E (p)->weaponmodel.bits ()));
		// self = was;
		G->self = Ent (was);
		// return;
		return;
	}
	// vector h = VRGetEntHandPos(p, cVR_MainHand);
	h = (E (p)->handpos * 1.0f) + (E (p)->offhandpos * 0.0f);
	// vector grip = vr_mline_grip, far = vr_mline_far, nearEnd = vr_mline_near;
	grip = G->vr_mline_grip;
	far_ = G->vr_mline_far;
	nearEnd = G->vr_mline_near;
	// float width = vr_mline_shape_y;
	width = G->vr_mline_shape.y;
	// makevectors(VRGetEntHandRot(p, cVR_MainHand));
	bi::makevectors ((E (p)->handrot * 1.0f) + (E (p)->offhandrot * 0.0f));
	// vector fwd = v_forward, up = v_up;
	fwd = G->v_forward;
	up = G->v_up;
	// lg_x = (grip - h) * v_forward; lg_y = (grip - h) * v_right; lg_z = (grip - h) * v_up;
	lg.x = qdot (grip - h, G->v_forward);
	lg.y = qdot (grip - h, G->v_right);
	lg.z = qdot (grip - h, G->v_up);
	// lf_x = (far - h) * v_forward; lf_y = (far - h) * v_right; lf_z = (far - h) * v_up;
	lf.x = qdot (far_ - h, G->v_forward);
	lf.y = qdot (far_ - h, G->v_right);
	lf.z = qdot (far_ - h, G->v_up);
	// ln_x = (nearEnd - h) * v_forward; ln_y = (nearEnd - h) * v_right; ln_z = (nearEnd - h) * v_up;
	ln.x = qdot (nearEnd - h, G->v_forward);
	ln.y = qdot (nearEnd - h, G->v_right);
	ln.z = qdot (nearEnd - h, G->v_up);
	// bprint(sprintf("fistline: from %v to %v near %v width %.3f\n", lg, lf, ln, width));
	bi::bprint (bi::sprintf (qstr::fistline_from_v_to_v_near, lg, lf, ln, width));
	// vector dGrip = h;
	dGrip = h;
	// vector dFar = h + VRForwardOf(VRGetEntHandRot(p, cVR_MainHand)) * 4;
	v9 = qc::VRForwardOf ((E (p)->handrot * 1.0f) + (E (p)->offhandrot * 0.0f)) * 4.0f;
	dFar = h + v9;
	// vector moved = far - dFar;
	moved = far_ - dFar;
	// vector across = VR_Cross(fwd, moved);
	across = qc::VR_Cross (fwd, moved);
	// if(vlen(across) < 0.01)
	t0 = qbi::vlen (across) < 0.00999999978f;
	if (QI (t0))
	{
		// across = up;
		across = up;
	}
	// vector d = normalize(across) * 24;
	d = qbi::normalize (across) * 24.0f;
	// entity b = spawn();
	b = bi::spawn ().ofs ();
	// entity t = spawn();
	t = bi::spawn ().ofs ();
	// t.classname = "vr_meleesweep_target";
	Ent (t).set (&qfields::classname, qstr::vr_meleesweep_target);
	// t.solid = SOLID_BBOX;
	Ent (t).set (&qfields::solid, G->VR_ATT_DAGGER_);
	// t.movetype = MOVETYPE_NONE;
	Ent (t).set (&qfields::movetype, 0.0f);
	// t.takedamage = DAMAGE_AIM;
	Ent (t).set (&qfields::takedamage, G->VR_ATT_DAGGER_);
	// t.health = 1000;
	Ent (t).set (&qfields::health, 1000.0f);
	// setsize(t, '-1 -1 -1', '1 1 1');
	bi::setsize (Ent (t), glm::vec3 (-1.0f, -1.0f, -1.0f), glm::vec3 (1.0f, 1.0f, 1.0f));
	// setorigin(t, far + d * 0.5);
	bi::setorigin (Ent (t), far_ + (d * 0.5f));
	// float now = VR_MSWT_FistProbe(b, t, grip, far, d, width);
	now = qc::VR_MSWT_FistProbe (game::self (), Ent (b), Ent (t), grip, far_, d, width);
	// float def = VR_MSWT_FistProbe(b, t, dGrip, dFar, d, 1);
	def = qc::VR_MSWT_FistProbe (game::self (), Ent (b), Ent (t), dGrip, dFar, d, 1.0f);
	// float rBase = VR_MELEE_RADIUS * max(0.25, cvar_hget(cvarh_vr_melee_range_multiplier));
	rBase = G->QVR_HS_LEFT_SHOULDER_HOLSTER_ * qbi::max_ (0.25f, qbi::cvar_hget (G->cvarh_vr_melee_range_multiplier));
	// float apart = VR_SegmentDistance(far, far, dGrip, dFar);
	apart = qc::VR_SegmentDistanceEps (far_, far_, dGrip, dFar, 9.99999975e-05f, 9.99999975e-05f);
	// float reaches = apart < rBase + 1;
	reaches = apart < (rBase + 1.0f);
	// float ok = now && (def == reaches || fabs(apart - rBase - 1) < 0.5);
	t0 = now != 0.0f;
	if (QI (t0))
	{
		t0 = def == reaches || qbi::fabs ((apart - rBase) - 1.0f) < 0.5f;
	}
	ok = now && t0;
	// "default line %g: %s\n", apart, now, def, ok ? "PASS" : "FAIL"));
	if (ok != 0.0f)
	{
		ternary = qstr::pass.id ();
	}
	else
	{
		ternary = qstr::fail.id ();
	}
	bi::bprint (bi::sprintf (qstr::fistline_a_box_at_its_knuckles, apart, now, def, ternary));
	// self = was;
	G->self = Ent (was);
	// remove(t);
	bi::remove (Ent (t));
	// remove(b);
	bi::remove (Ent (b));
	// };
}

// vr_melee_sweep_test.qc:508
void VR_MMT_Frame (Ent b, glm::vec3 xG, glm::vec3 xA, float xLen, glm::vec3 xVel)
{
	QCPP_ENTERF (4614);
	float h, i, struck, hp, t4, t7;
	int ternary, c, t0;
	glm::vec3 v, v0;
	// float h = cVR_MainHand;
	h = G->TRUE_;
	// VR_Melee_LayoutOf(b);
	qc::VR_Melee_LayoutOf (b);
	// b.mh_n = vr_mpt_n;
	QSETF (b, fld::mh_n, 337578, G->vr_mpt_n);
	// vr_mline_bend = 0;
	G->vr_mline_bend = 0.0f;
	// vr_mline_free = FALSE;
	G->vr_mline_free = G->cVR_OffHand;
	// for(i = 0; i < vr_mpt_n; ++i)
	i = 0.0f;
	for (;;)
	{
		QCPP_LOOP ();
		if (!(i < G->vr_mpt_n))
			break;
		// vr_mline_grip = vr_mmt_g;
		G->vr_mline_grip = G->vr_mmt_g;
		// vr_mline_far = vr_mmt_g + vr_mmt_a * xLen;
		G->vr_mline_far = G->vr_mmt_g + (G->vr_mmt_a * xLen);
		// vr_mline_near = vr_mmt_g - vr_mmt_a * xLen * 0.2;
		G->vr_mline_near = G->vr_mmt_g - ((G->vr_mmt_a * xLen) * 0.200000003f);
		// b.mh_pp[i] = VR_Melee_At(vr_mpt_f[i]);
		t0 = QI (i * 3.0f);
		v0.x = (qc::ArrayGet_mh_pp (QF (t0)), F (OFS_RETURN));
		v0.y = (qc::ArrayGet_mh_pp (QF (t0) + 1.0f), F (OFS_RETURN));
		v0.z = (qc::ArrayGet_mh_pp (QF (t0) + 2.0f), F (OFS_RETURN));
		QSETV (OFS_RETURN, qc::VR_Melee_At ((qc::ArrayGet_vr_mpt_f (i), F (OFS_RETURN))));
		QSETV3 (b, QI (v0.x), 337605, QV (OFS_RETURN));
		// vr_mline_grip = xG;
		G->vr_mline_grip = xG;
		// vr_mline_far = xG + xA * xLen;
		G->vr_mline_far = xG + (xA * xLen);
		// vr_mline_near = xG - xA * xLen * 0.2;
		G->vr_mline_near = xG - ((xA * xLen) * 0.200000003f);
		// b.mh_cp[i] = VR_Melee_At(vr_mpt_f[i]);
		t0 = QI (i * 3.0f);
		v0.x = (qc::ArrayGet_mh_cp (QF (t0)), F (OFS_RETURN));
		v0.y = (qc::ArrayGet_mh_cp (QF (t0) + 1.0f), F (OFS_RETURN));
		v0.z = (qc::ArrayGet_mh_cp (QF (t0) + 2.0f), F (OFS_RETURN));
		QSETV (OFS_RETURN, qc::VR_Melee_At ((qc::ArrayGet_vr_mpt_f (i), F (OFS_RETURN))));
		QSETV3 (b, QI (v0.x), 337627, QV (OFS_RETURN));
		// }
		i = i + 1.0f;
	}
	// b.mh_pgrip = vr_mmt_g;
	QSETV3 (b, fld::mh_pgrip, 337631, G->vr_mmt_g);
	// b.mh_grip = xG;
	QSETV3 (b, fld::mh_grip, 337633, xG);
	// b.mh_far = xG + xA * xLen;
	QSETV3 (b, fld::mh_far, 337637, xG + (xA * xLen));
	// b.mh_near = xG - xA * xLen * 0.2;
	QSETV3 (b, fld::mh_near, 337642, xG - ((xA * xLen) * 0.200000003f));
	// b.mh_hd_pg = vr_mmt_g;
	QSETV3 (b, fld::mh_hd_pg, 337644, G->vr_mmt_g);
	// b.mh_hd_pf = vr_mmt_g + vr_mmt_a * xLen;
	QSETV3 (b, fld::mh_hd_pf, 337648, G->vr_mmt_g + (G->vr_mmt_a * xLen));
	// b.mh_hd_py = '0 0 1';
	QSETV3 (b, fld::mh_hd_py, 337650, glm::vec3 (0.0f, 0.0f, 1.0f));
	// b.mh_hd_cg = xG;
	QSETV3 (b, fld::mh_hd_cg, 337652, xG);
	// b.mh_hd_cf = xG + xA * xLen;
	QSETV3 (b, fld::mh_hd_cf, 337656, xG + (xA * xLen));
	// b.mh_hd_cy = '0 0 1';
	QSETV3 (b, fld::mh_hd_cy, 337658, glm::vec3 (0.0f, 0.0f, 1.0f));
	// vector v = VR_Blow_ToPlaySpace(xVel);
	v = qc::VR_Blow_ToPlaySpace (game::self (), xVel);
	// b.mh_vgrip = v;
	QSETV3 (b, fld::mh_vgrip, 337663, v);
	// b.mh_vfar = v;
	QSETV3 (b, fld::mh_vfar, 337665, v);
	// b.mh_vnear = v;
	QSETV3 (b, fld::mh_vnear, 337667, v);
	// b.mh_vgrip_last = v;
	QSETV3 (b, fld::mh_vgrip_last, 337669, v);
	// b.mh_vfar_last = v;
	QSETV3 (b, fld::mh_vfar_last, 337671, v);
	// b.mh_vnear_last = v;
	QSETV3 (b, fld::mh_vnear_last, 337673, v);
	// b.mh_dt = 1 / 72;
	QSETF (b, fld::mh_dt, 337675, 0.013888889f);
	// vr_mmt_g = xG;
	G->vr_mmt_g = xG;
	// vr_mmt_a = xA;
	G->vr_mmt_a = xA;
	// if(vr_mmt_probeonly)
	if (G->vr_mmt_probeonly != 0.0f)
	{
		// vr_msw_probe = TRUE; // (only what the sweep finds: vr_msw_*)
		G->vr_msw_probe = G->TRUE_;
		// VR_Melee_Sweep(h, b);
		qc::VR_Melee_Sweep (game::self (), h, b);
		// vr_msw_probe = FALSE;
		G->vr_msw_probe = G->cVR_OffHand;
		// return;
		QCPP_LEAVE ();
		return;
	}
	// if(!VRGetMeleeHitSoundPlayed(h))
	if (!QI ((E (G->self)->melee_hit_sound_played * (h != G->cVR_OffHand)) +
	         (E (G->self)->offhand_melee_hit_sound_played * (h == G->cVR_OffHand))))
	{
		// VR_Melee_HitClear(b);
		qc::VR_Melee_HitClear (b);
	}
	// b.mh_c_ent = world;
	QSETI (b, fld::mh_c_ent, 337697, G->world);
	// b.mh_c_pos = '0 0 0';
	QSETV3 (b, fld::mh_c_pos, 337699, glm::vec3 (0.0f, 0.0f, 0.0f));
	// if(cvar_hget(cvarh_developer))
	t4 = qbi::cvar_hget (G->cvarh_developer) != 0.0f;
	if (QI (t4))
	{
		// vr_msw_probe = TRUE; // (what the sweep finds, armed or not)
		G->vr_msw_probe = G->TRUE_;
		// VR_Melee_Sweep(h, b);
		qc::VR_Melee_Sweep (game::self (), h, b);
		// vr_msw_probe = FALSE;
		G->vr_msw_probe = G->cVR_OffHand;
		// vr_rib_n, vr_msw_edge.classname, vr_msw_edge_i, vr_msw_wall_i));
		bi::bprint (bi::sprintf (qstr::meleemulti_a_frame_g_lines_the,
		                         G->vr_rib_n,
		                         E (G->vr_msw_edge)->classname.bits (),
		                         G->vr_msw_edge_i,
		                         G->vr_msw_wall_i));
	}
	// float struck = VR_Melee_StrikeAfter(h, b, VR_Melee_Sweep(h, b));
	F (OFS_RETURN) = qc::VR_Melee_Sweep (game::self (), h, b);
	struck = qc::VR_Melee_StrikeAfter (game::self (), h, b, F (OFS_RETURN));
	// if(cvar_hget(cvarh_developer))
	t4 = qbi::cvar_hget (G->cvarh_developer) != 0.0f;
	if (QI (t4))
	{
		// bprint(sprintf(" struck: %s (weapon %g, tracked %g)\n", struck ? b.mh_c_ent.classname : "nothing", self.weapon,
		if (struck != 0.0f)
		{
			ternary = E (E (b)->mh_c_ent)->classname.id ();
		}
		else
		{
			ternary = qstr::nothing.id ();
			// VRHandsTracked(self)));
		}
		bi::bprint (bi::sprintf (qstr::struck_s_weapon_g_tracked_g,
		                         ternary,
		                         E (G->self)->weapon,
		                         float (!(!(float)((int)E (G->self)->vrbits0 & (int)G->QVR_VRBITS0_HANDSTRACKED_)))));
	}
	// if(struck)
	if (struck != 0.0f)
	{
		// entity c = b.mh_c_ent;
		c = E (b)->mh_c_ent.ofs ();
		// float hp = c.health;
		hp = E (c)->health;
		// VR_Melee_DealAll(h);
		qc::VR_Melee_DealAll (h);
		// if(cvar_hget(cvarh_developer))
		t7 = qbi::cvar_hget (G->cvarh_developer) != 0.0f;
		if (QI (t7))
		{
			// VRGetMeleeHitSoundPlayed(h), b.mh_hit_n, b.mh_hit_world, hp, c.health));
			bi::bprint (bi::sprintf (qstr::meleemulti_dealt_landed_g_g_things,
			                         (E (G->self)->melee_hit_sound_played * (h != G->cVR_OffHand)) +
			                             (E (G->self)->offhand_melee_hit_sound_played * (h == G->cVR_OffHand)),
			                         E (b)->mh_hit_n,
			                         E (b)->mh_hit_world,
			                         hp,
			                         E (c)->health));
		}
		// };
	}
	QCPP_LEAVE ();
	return;
}

// vr_melee_sweep_test.qc:588
void VR_MMT_Start (Ent self, Ent b, glm::vec3 xG, glm::vec3 xA)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_MMT_Start);
	// VRSetMeleeHitSoundPlayed(cVR_MainHand, FALSE);
	qc::VRSetMeleeHitSoundPlayed (self, G->TRUE_, G->cVR_OffHand);
	// b.mh_hit_ent = world;
	b.set (&qfields::mh_hit_ent, G->world);
	// b.mh_struck = world;
	b.set (&qfields::mh_struck, G->world);
	// VR_Melee_HitClear(b);
	qc::VR_Melee_HitClear (b);
	// b.mh_wall_time = -1;
	b.set (&qfields::mh_wall_time, -1.0f);
	// b.mh_wall_blow = -10;
	b.set (&qfields::mh_wall_blow, -10.0f);
	// b.mh_wall_on = FALSE;
	b.set (&qfields::mh_wall_on, 0.0f);
	// b.mh_pend_ent = world;
	b.set (&qfields::mh_pend_ent, G->world);
	// vr_mmt_g = xG;
	G->vr_mmt_g = xG;
	// vr_mmt_a = xA;
	G->vr_mmt_a = xA;
	// };
}

// vr_melee_sweep_test.qc:603
float VR_MMT_Report (Str xName, Ent b, Ent xA, Ent xB, float xWall)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_MMT_Report);
	float t1 = F (86194); // (read before written on a path: the VM's slot)
	float ha, hb, t0;
	// float ha = (xA == world) || VR_Melee_HitHas(b, xA);
	ha = xA == G->world || qc::VR_Melee_HitHas (b, xA);
	// float hb = (xB == world) || VR_Melee_HitHas(b, xB);
	hb = xB == G->world || qc::VR_Melee_HitHas (b, xB);
	// bprint(sprintf("meleemulti: %s: %g things struck, world %g;", xName, b.mh_hit_n, b.mh_hit_world));
	bi::bprint (bi::sprintf (qstr::meleemulti_s_g_things_struck_world, xName, E (b)->mh_hit_n, E (b)->mh_hit_world));
	// bprint(sprintf(" %s at %v %g", xA.classname, xA.origin, VR_Melee_HitHas(b, xA)));
	F (OFS_RETURN) = qc::VR_Melee_HitHas (b, xA);
	bi::bprint (bi::sprintf (qstr::s_at_v_g, E (xA)->classname.bits (), E (xA)->origin, F (OFS_RETURN)));
	// bprint(sprintf(", %s at %v %g\n", xB.classname, xB.origin, VR_Melee_HitHas(b, xB)));
	F (OFS_RETURN) = qc::VR_Melee_HitHas (b, xB);
	bi::bprint (bi::sprintf (qstr::s_at_v_g_nl, E (xB)->classname.bits (), E (xB)->origin, F (OFS_RETURN)));
	// return ha && hb && (!xWall || b.mh_hit_world);
	t0 = ha && hb;
	if (QI (t0))
	{
		t1 = (!xWall) || E (b)->mh_hit_world;
	}
	return t0 && t1;
}

// vr_melee_sweep_test.qc:614
float VR_MMT_Floor (Ent p, Ent b, Ent m, float xLen)
{
	QCPP_ENTERF (4617);
	float bone, zf, half, dz2, d, k, cut0, world1, hit1, cut, t2;
	int old, ternary;
	glm::vec3 L_, fwd, away, T_, m1, a1, m2, a2, v0, v1;
	// float bone = VR_Limb_TestBone(m);
	bone = qc::VR_Limb_TestBone (m);
	// if(bone < 0)
	if (bone < 0.0f)
	{
		// bprint(sprintf("meleemulti: floor: %s at %v has no limb to cut (ragdoll %g)\n", m.classname, m.origin, isragdoll(m)));
		bi::isragdoll (m);
		bi::bprint (
		    bi::sprintf (qstr::meleemulti_floor_s_at_v_has, E (m)->classname.bits (), E (m)->origin, F (OFS_RETURN)));
		// return FALSE;
		return QRET (0.0f);
	}
	// vector L = limbplace(m, bone, 3);
	L_ = bi::limbplace (m, bone, 3.0f);
	// traceline(L + '0 0 4', L - '0 0 64', TRUE, m);
	bi::traceline (L_ + glm::vec3 (0.0f, 0.0f, 4.0f), L_ - glm::vec3 (0.0f, 0.0f, 64.0f), G->TRUE_, m);
	// float zf = trace_endpos_z;
	zf = G->trace_endpos.z;
	// float half = xLen * 0.5;
	half = xLen * 0.5f;
	// float dz2 = L_z - 4 - (zf - 2);
	dz2 = (L_.z - 4.0f) - (zf - 2.0f);
	// float d = sqrt(max(1, half * half - dz2 * dz2));
	d = qbi::sqrt (qbi::max_ (1.0f, (half * half) - (dz2 * dz2)));
	// makevectors('0 1 0' * p.v_angle_y);
	bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (p)->v_angle.y);
	// vector fwd = v_forward;
	fwd = G->v_forward;
	// vector away = '0 0 0';
	away = glm::vec3 (0.0f, 0.0f, 0.0f);
	// vector T = '0 0 0';
	T_ = glm::vec3 (0.0f, 0.0f, 0.0f);
	// vector m1 = '0 0 0';
	m1 = glm::vec3 (0.0f, 0.0f, 0.0f);
	// vector a1 = '0 0 0';
	a1 = glm::vec3 (0.0f, 0.0f, 0.0f);
	// vr_mmt_probeonly = TRUE;
	G->vr_mmt_probeonly = G->TRUE_;
	// for(k = 0; k < 16; ++k)
	k = 0.0f;
	for (;;)
	{
		QCPP_LOOP ();
		if (!(k < 16.0f))
			break;
		// makevectors('0 1 0' * (p.v_angle_y + k * 22.5));
		bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * (E (p)->v_angle.y + (k * 22.5f)));
		// away = v_forward;
		away = G->v_forward;
		// T = L + away * d;
		T_ = L_ + (away * d);
		// T_z = zf - 2;
		T_.z = zf - 2.0f;
		// m1 = T + (away * -0.5 + '0 0 0.866') * half; // (frame 1: the blade at 60 degrees)
		m1 = T_ + (((away * -0.5f) + glm::vec3 (0.0f, 0.0f, 0.865999997f)) * half);
		// a1 = normalize(T - m1);
		a1 = qbi::normalize (T_ - m1);
		// if((T - p.origin) * fwd < 24)
		if (qdot (T_ - E (p)->origin, fwd) < 24.0f)
		{
			// continue;
			// VR_MMT_Start(b, T - a1 * xLen + '0 0 12', a1);
		}
		else
		{
			qc::VR_MMT_Start (game::self (), b, (T_ - (a1 * xLen)) + glm::vec3 (0.0f, 0.0f, 12.0f), a1);
			// VR_MMT_Frame(b, T - a1 * xLen, a1, xLen, '0 0 -6');
			qc::VR_MMT_Frame (b, T_ - (a1 * xLen), a1, xLen, glm::vec3 (0.0f, 0.0f, -6.0f));
			// if(vr_msw_wall_i >= 0 && vr_msw_edge == world)
			if ((G->vr_msw_wall_i >= 0.0f) && (G->vr_msw_edge == G->world))
			{
				// break;
				break;
			}
			// }
		}
		k = k + 1.0f;
	}
	// vr_mmt_probeonly = FALSE;
	G->vr_mmt_probeonly = G->cVR_OffHand;
	// if(k >= 16)
	if (k >= 16.0f)
	{
		// bprint("meleemulti: floor: no way round the limb whose tip meets only the floor\n");
		bi::bprint (qstr::meleemulti_floor_no_way_round_the);
		// return FALSE;
		return QRET (0.0f);
	}
	// vector m2 = L - '0 0 4';
	m2 = L_ - glm::vec3 (0.0f, 0.0f, 4.0f);
	// vector a2 = normalize(T - m2);
	a2 = qbi::normalize (T_ - m2);
	// float cut0 = ragdolllimbs(m, 2);
	cut0 = bi::ragdolllimbs (m, 2.0f);
	// "floor %.1f from it\n", m.classname, m.origin, isragdoll(m), bone, L, L_z - zf, d));
	bi::isragdoll (m);
	bi::bprint (bi::sprintf (qstr::meleemulti_floor_s_at_v_ragdoll,
	                         E (m)->classname.bits (),
	                         E (m)->origin,
	                         F (OFS_RETURN),
	                         bone,
	                         L_,
	                         L_.z - zf,
	                         d));
	// VR_MMT_Start(b, T - a1 * xLen + '0 0 12', a1);
	qc::VR_MMT_Start (game::self (), b, (T_ - (a1 * xLen)) + glm::vec3 (0.0f, 0.0f, 12.0f), a1);
	// VR_MMT_Frame(b, T - a1 * xLen, a1, xLen, '0 0 -6');
	qc::VR_MMT_Frame (b, T_ - (a1 * xLen), a1, xLen, glm::vec3 (0.0f, 0.0f, -6.0f));
	// float world1 = b.mh_hit_world;
	world1 = E (b)->mh_hit_world;
	// float hit1 = VR_Melee_HitHas(b, m);
	hit1 = qc::VR_Melee_HitHas (b, m);
	// vr_mline_grip = T - a2 * xLen;
	G->vr_mline_grip = T_ - (a2 * xLen);
	// vr_mline_far = T;
	G->vr_mline_far = T_;
	// vr_mline_near = vr_mline_grip - a2 * xLen * 0.2;
	G->vr_mline_near = G->vr_mline_grip - ((a2 * xLen) * 0.200000003f);
	// vr_mline_free = FALSE;
	G->vr_mline_free = G->cVR_OffHand;
	// entity old = VR_Corpse_StrikeAlong(p, b.mh_thing, normalize(m2 - m1));
	old = qc::VR_Corpse_StrikeAlong (p, E (b)->mh_thing, qbi::normalize (m2 - m1)).ofs ();
	// bprint(sprintf("meleemulti: floor: the corpse line (as before) at frame 2 finds %s\n", old == world ? "nothing" : old.classname));
	if (old == G->world.ofs ())
	{
		ternary = qstr::nothing.id ();
	}
	else
	{
		ternary = E (old)->classname.id ();
	}
	bi::bprint (bi::sprintf (qstr::meleemulti_floor_the_corpse_line_as, ternary));
	// VR_MMT_Frame(b, T - a2 * xLen, a2, xLen, normalize(m2 - m1) * 6);
	v0 = T_ - (a2 * xLen);
	v1 = qbi::normalize (m2 - m1) * 6.0f;
	qc::VR_MMT_Frame (b, v0, a2, xLen, v1);
	// float cut = ragdolllimbs(m, 2) != cut0;
	cut = bi::ragdolllimbs (m, 2.0f) != cut0;
	// bprint(sprintf("meleemulti: floor: frame 1: world %g, corpse %g; then limbs cut %g\n", world1, hit1, cut));
	bi::bprint (bi::sprintf (qstr::meleemulti_floor_frame_1_world_g, world1, hit1, cut));
	// return VR_MMT_Report("floor", b, m, world, TRUE) && world1 && !hit1 && cut;
	t2 = qc::VR_MMT_Report (qstr::floor, b, m, G->world, G->TRUE_);
	return QRET (((t2 && world1) && (!hit1)) && cut);
}

// vr_melee_sweep_test.qc:688
float VR_MMT_Two (Ent, Ent b, Ent xA, Ent xB, float xLen)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_MMT_Two);
	float k;
	glm::vec3 ca, cb, way, ax, g_;
	// vector ca = xA.origin + '0 0 10';
	ca = E (xA)->origin + glm::vec3 (0.0f, 0.0f, 10.0f);
	// vector cb = xB.origin + '0 0 10';
	cb = E (xB)->origin + glm::vec3 (0.0f, 0.0f, 10.0f);
	// vector way = normalize(cb - ca); // (the swing's)
	way = qbi::normalize (cb - ca);
	// way_z = 0;
	way.z = 0.0f;
	// way = normalize(way);
	way = qbi::normalize (way);
	// vector ax = normalize(VR_Cross(way, '0 0 1')); // the blade level, across the swing
	ax = qbi::normalize (qc::VR_Cross (way, glm::vec3 (0.0f, 0.0f, 1.0f)));
	// vector g = ca - way * 40 - ax * (xLen * 0.6);
	g_ = (ca - (way * 40.0f)) - (ax * (xLen * 0.600000024f));
	// VR_MMT_Start(b, g, ax);
	qc::VR_MMT_Start (game::self (), b, g_, ax);
	// for(k = 1; k <= 12; ++k)
	k = 1.0f;
	for (;;)
	{
		frame.loop ();
		if (!(k <= 12.0f))
			break;
		// VR_MMT_Frame(b, g + way * (12 * k), ax, xLen, way * 6);
		qc::VR_MMT_Frame (b, g_ + (way * (12.0f * k)), ax, xLen, way * 6.0f);
		// }
		k = k + 1.0f;
	}
	// return VR_MMT_Report("two", b, xA, xB, FALSE);
	return qc::VR_MMT_Report (qstr::two, b, xA, xB, G->cVR_OffHand);
}

// vr_melee_sweep_test.qc:707
float VR_MMT_Wall (Ent, Ent b, Ent xW, glm::vec3 xN, float xD, float xLen)
{
	QCPP_ENTERF (4619);
	float world1, k, t0;
	glm::vec3 c, ax, way, g0, g_;
	// vector c = xW.origin + '0 0 10';
	c = E (xW)->origin + glm::vec3 (0.0f, 0.0f, 10.0f);
	// vector ax = xN * -1;
	ax = xN * -1.0f;
	// vector way = normalize(VR_Cross(xN, '0 0 1')); // (along the wall)
	way = qbi::normalize (qc::VR_Cross (xN, glm::vec3 (0.0f, 0.0f, 1.0f)));
	// vector g0 = c + ax * (xD - 4 - xLen) - way * 46;
	g0 = (c + (ax * ((xD - 4.0f) - xLen))) - (way * 46.0f);
	// VR_MMT_Start(b, g0, ax);
	qc::VR_MMT_Start (game::self (), b, g0, ax);
	// vector g = g0 + ax * 6 + way * 6;
	g_ = (g0 + (ax * 6.0f)) + (way * 6.0f);
	// VR_MMT_Frame(b, g, ax, xLen, (ax + way) * 4);
	qc::VR_MMT_Frame (b, g_, ax, xLen, (ax + way) * 4.0f);
	// float world1 = b.mh_hit_world;
	world1 = E (b)->mh_hit_world;
	// for(k = 1; k <= 11; ++k)
	k = 1.0f;
	for (;;)
	{
		QCPP_LOOP ();
		if (!(k <= 11.0f))
			break;
		// VR_MMT_Frame(b, g + way * (8 * k), ax, xLen, way * 6);
		qc::VR_MMT_Frame (b, g_ + (way * (8.0f * k)), ax, xLen, way * 6.0f);
		// }
		k = k + 1.0f;
	}
	// bprint(sprintf("meleemulti: wall: the wall %.1f from its middle; frame 1 world %g\n", xD, world1));
	bi::bprint (bi::sprintf (qstr::meleemulti_wall_the_wall_1f_from, xD, world1));
	// return VR_MMT_Report("wall", b, xW, world, TRUE) && world1;
	t0 = qc::VR_MMT_Report (qstr::wall, b, xW, G->world, G->TRUE_);
	return QRET (t0 && world1);
}

// vr_melee_sweep_test.qc:727
void VR_Melee_MultiTest (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Melee_MultiTest);
	float thing, len, best, wd, k, pass, ok, t0, t1;
	int was, b, corpse, e, ta, tb, f, tw, ternary, ternary_77522, ternary_77523, ternary_77524;
	glm::vec3 wn, d;
	// float thing = VR_Melee_Thing(p, cVR_MainHand);
	thing = qc::VR_Melee_Thing (p, G->TRUE_);
	// if(!VR_Melee_Line(p, cVR_MainHand, thing) || thing == VR_MTHING_FIST || thing == VR_MTHING_NONE)
	t0 = !qc::VR_Melee_Line (p, G->TRUE_, thing);
	t0 = t0 || (thing == G->cVR_OffHand);
	t1 = thing == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
	if (t0 || t1)
	{
		// bprint(sprintf("meleemulti: the main hand holds no weapon (thing %g, %s): FAIL\n", thing, p.weaponmodel));
		bi::bprint (bi::sprintf (qstr::meleemulti_the_main_hand_holds_no, thing, E (p)->weaponmodel.bits ()));
		// return;
		return;
	}
	// float len = vlen(vr_mline_far - vr_mline_grip);
	len = qbi::vlen (G->vr_mline_far - G->vr_mline_grip);
	// entity was = self;
	was = G->self.ofs ();
	// self = p; // (VR_Blow: self's)
	G->self = p;
	// entity b = VR_Blow(cVR_MainHand);
	b = qc::VR_Blow (game::self (), G->TRUE_).ofs ();
	// b.mh_thing = thing; // (the mock's hands may be untracked: VR_Melee_Track left none)
	Ent (b).set (&qfields::mh_thing, thing);
	// b.mh_free = FALSE;
	Ent (b).set (&qfields::mh_free, 0.0f);
	// entity corpse = world;
	corpse = G->world.ofs ();
	// float best = 100000;
	best = 100000.0f;
	// for(e = nextent(world); e; e = nextent(e))
	e = bi::nextent (G->world).ofs ();
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		// if((e.flags & FL_MONSTER) && e.health <= 0 && !e.vr_gib && vlen(e.origin - p.origin) < best)
		t0 = (float)((int)E (e)->flags & (int)G->FL_MONSTER_);
		t1 = t0 != 0.0f;
		if (QI (t1))
		{
			t1 = E (e)->health <= 0.0f;
		}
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
			// best = vlen(e.origin - p.origin);
			best = qbi::vlen (E (e)->origin - E (p)->origin);
			// corpse = e;
			corpse = e;
		}
		// }
		e = bi::nextent (Ent (e)).ofs ();
	}
	// entity ta = world;
	ta = G->world.ofs ();
	// entity tb = world;
	tb = G->world.ofs ();
	// best = 100000;
	best = 100000.0f;
	// for(e = nextent(world); e; e = nextent(e))
	e = bi::nextent (G->world).ofs ();
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		// if(!(e.flags & FL_MONSTER) || e.health <= 0)
		t0 = !(float)((int)E (e)->flags & (int)G->FL_MONSTER_);
		if (!QI (t0))
		{
			t1 = E (e)->health <= 0.0f;
		}
		if (t0 || t1)
		{
			// continue;
			// for(f = nextent(e); f; f = nextent(f))
		}
		else
		{
			f = bi::nextent (Ent (e)).ofs ();
			for (;;)
			{
				frame.loop ();
				if (!f)
					break;
				// if((f.flags & FL_MONSTER) && f.health > 0 && vlen(f.origin - e.origin) < best)
				t0 = (float)((int)E (f)->flags & (int)G->FL_MONSTER_);
				t1 = t0 != 0.0f;
				if (QI (t1))
				{
					t1 = E (f)->health > 0.0f;
				}
				t0 = t0 && t1;
				if (QI (t0))
				{
					t1 = qbi::vlen (E (f)->origin - E (e)->origin) < best;
				}
				if (t0 && t1)
				{
					// best = vlen(f.origin - e.origin);
					best = qbi::vlen (E (f)->origin - E (e)->origin);
					// ta = e;
					ta = e;
					// tb = f;
					tb = f;
				}
				// }
				f = bi::nextent (Ent (f)).ofs ();
			}
			// }
		}
		e = bi::nextent (Ent (e)).ofs ();
	}
	// entity tw = world;
	tw = G->world.ofs ();
	// vector wn = '0 0 0';
	wn = glm::vec3 (0.0f, 0.0f, 0.0f);
	// float wd = 100000;
	wd = 100000.0f;
	// for(e = nextent(world); e; e = nextent(e))
	e = bi::nextent (G->world).ofs ();
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		// if(!(e.flags & FL_MONSTER) || e.health <= 0 || e == ta || e == tb)
		t0 = !(float)((int)E (e)->flags & (int)G->FL_MONSTER_);
		if (!QI (t0))
		{
			t1 = E (e)->health <= 0.0f;
		}
		t0 = t0 || t1;
		t0 = t0 || (e == ta);
		t1 = e == tb;
		if (t0 || t1)
		{
			// continue;
			// for(k = 0; k < 4; ++k)
		}
		else
		{
			k = 0.0f;
			for (;;)
			{
				frame.loop ();
				if (!(k < 4.0f))
					break;
				// vector d = '1 0 0';
				d = glm::vec3 (1.0f, 0.0f, 0.0f);
				// if(k == 1) d = '-1 0 0';
				if (k == 1.0f)
				{
					d = glm::vec3 (-1.0f, 0.0f, 0.0f);
				}
				// if(k == 2) d = '0 1 0';
				if (k == 2.0f)
				{
					d = glm::vec3 (0.0f, 1.0f, 0.0f);
				}
				// if(k == 3) d = '0 -1 0';
				if (k == 3.0f)
				{
					d = glm::vec3 (0.0f, -1.0f, 0.0f);
				}
				// traceline(e.origin + '0 0 10', e.origin + '0 0 10' + d * 48, TRUE, e);
				bi::traceline (E (e)->origin + glm::vec3 (0.0f, 0.0f, 10.0f),
				               (E (e)->origin + glm::vec3 (0.0f, 0.0f, 10.0f)) + (d * 48.0f),
				               G->TRUE_,
				               Ent (e));
				// if(trace_fraction < 1 && 48 * trace_fraction < wd)
				t0 = G->trace_fraction < 1.0f;
				if (QI (t0))
				{
					t1 = (48.0f * G->trace_fraction) < wd;
				}
				if (t0 && t1)
				{
					// wd = 48 * trace_fraction;
					wd = 48.0f * G->trace_fraction;
					// wn = trace_plane_normal;
					wn = G->trace_plane_normal;
					// tw = e;
					tw = e;
				}
				// }
				k = k + 1.0f;
			}
			// }
		}
		e = bi::nextent (Ent (e)).ofs ();
	}
	// bprint(sprintf("meleemulti: %s (thing %g), its line %.1f units; corpse at %v,", p.weaponmodel, thing, len, corpse.origin));
	bi::bprint (
	    bi::sprintf (qstr::meleemulti_s_thing_g_its_line, E (p)->weaponmodel.bits (), thing, len, E (corpse)->origin));
	// bprint(sprintf(" two at %v and %v (%.0f apart), by the wall at %v\n", ta.origin, tb.origin, best, tw.origin));
	bi::bprint (bi::sprintf (qstr::two_at_v_and_v_0f, E (ta)->origin, E (tb)->origin, best, E (tw)->origin));
	// if(ta != world) { ta.health = 5000; }
	if (ta != G->world.ofs ())
	{
		Ent (ta).set (&qfields::health, 5000.0f);
	}
	// if(tb != world) { tb.health = 5000; }
	if (tb != G->world.ofs ())
	{
		Ent (tb).set (&qfields::health, 5000.0f);
	}
	// if(tw != world) { tw.health = 5000; }
	if (tw != G->world.ofs ())
	{
		Ent (tw).set (&qfields::health, 5000.0f);
	}
	// float pass = TRUE;
	pass = G->TRUE_;
	// vr_msw_decide = 1.5;
	G->vr_msw_decide = 1.5f;
	// if(corpse != world)
	if (corpse != G->world.ofs ())
	{
		// ok = VR_MMT_Floor(p, b, corpse, len);
		ok = qc::VR_MMT_Floor (p, Ent (b), Ent (corpse), len);
		// bprint(sprintf("meleemulti: floor %s\n", ok ? "PASS" : "FAIL"));
		if (ok != 0.0f)
		{
			ternary = qstr::pass.id ();
		}
		else
		{
			ternary = qstr::fail.id ();
		}
		bi::bprint (bi::sprintf (qstr::meleemulti_floor_s_nl, ternary));
		// pass = (pass && ok);
		pass = pass && ok;
	}
	// if((ta != world) && (tb != world))
	if ((ta != G->world.ofs ()) && (tb != G->world.ofs ()))
	{
		// ok = VR_MMT_Two(p, b, ta, tb, len);
		ok = qc::VR_MMT_Two (p, Ent (b), Ent (ta), Ent (tb), len);
		// bprint(sprintf("meleemulti: two %s\n", ok ? "PASS" : "FAIL"));
		if (ok != 0.0f)
		{
			ternary_77522 = qstr::pass.id ();
		}
		else
		{
			ternary_77522 = qstr::fail.id ();
		}
		bi::bprint (bi::sprintf (qstr::meleemulti_two_s_nl, ternary_77522));
		// pass = (pass && ok);
		pass = pass && ok;
	}
	// if(tw != world)
	if (tw != G->world.ofs ())
	{
		// ok = VR_MMT_Wall(p, b, tw, wn, wd, len);
		ok = qc::VR_MMT_Wall (p, Ent (b), Ent (tw), wn, wd, len);
		// bprint(sprintf("meleemulti: wall %s\n", ok ? "PASS" : "FAIL"));
		if (ok != 0.0f)
		{
			ternary_77523 = qstr::pass.id ();
		}
		else
		{
			ternary_77523 = qstr::fail.id ();
		}
		bi::bprint (bi::sprintf (qstr::meleemulti_wall_s_nl, ternary_77523));
		// pass = (pass && ok);
		pass = pass && ok;
	}
	// vr_msw_decide = 0;
	G->vr_msw_decide = 0.0f;
	// if((corpse == world) || (ta == world) || (tw == world))
	t0 = (corpse == G->world.ofs ()) || (ta == G->world.ofs ());
	if (t0 || (tw == G->world.ofs ()))
	{
		// pass = FALSE;
		pass = G->cVR_OffHand;
		// bprint("meleemulti: the scene lacks a corpse, two live monsters or one by a wall (vr_scenario sword_multi)\n");
		bi::bprint (qstr::meleemulti_the_scene_lacks_a_corpse);
	}
	// VRSetMeleeHitSoundPlayed(cVR_MainHand, FALSE);
	qc::VRSetMeleeHitSoundPlayed (game::self (), G->TRUE_, G->cVR_OffHand);
	// VR_Melee_HitClear(b);
	qc::VR_Melee_HitClear (Ent (b));
	// b.mh_hit_ent = world;
	Ent (b).set (&qfields::mh_hit_ent, G->world);
	// self = was;
	G->self = Ent (was);
	// bprint(sprintf("meleemulti: %s\n", pass ? "PASS" : "FAIL"));
	if (pass != 0.0f)
	{
		ternary_77524 = qstr::pass.id ();
	}
	else
	{
		ternary_77524 = qstr::fail.id ();
	}
	bi::bprint (bi::sprintf (qstr::meleemulti_s_nl, ternary_77524));
	// };
}

// vr_melee_sweep_test.qc:843
float VR_MSWT_EndsProbe (Ent self, Ent b, Ent xT, float xThing, glm::vec3 xGrip, glm::vec3 xFar, glm::vec3 xD)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_MSWT_EndsProbe);
	float bend, i;
	int t0;
	glm::vec3 g_, f, v0, v1;
	// vector g = vr_mline_grip, f = vr_mline_far;
	g_ = G->vr_mline_grip;
	f = G->vr_mline_far;
	// float bend = vr_mline_bend;
	bend = G->vr_mline_bend;
	// vr_mline_grip = xGrip;
	G->vr_mline_grip = xGrip;
	// vr_mline_far = xFar;
	G->vr_mline_far = xFar;
	// vr_mline_bend = 0;
	G->vr_mline_bend = 0.0f;
	// VR_Melee_Layout(xThing);
	qc::VR_Melee_Layout (xThing);
	// VR_Melee_LayoutFrom(vr_mline_from_x);
	qc::VR_Melee_LayoutFrom (G->vr_mline_from.x);
	// b.mh_thing = xThing;
	b.set (&qfields::mh_thing, xThing);
	// b.mh_free = FALSE;
	b.set (&qfields::mh_free, 0.0f);
	// b.mh_struck = world;
	b.set (&qfields::mh_struck, G->world);
	// b.mh_hit_ent = world;
	b.set (&qfields::mh_hit_ent, G->world);
	// b.mh_n = vr_mpt_n;
	b.set (&qfields::mh_n, G->vr_mpt_n);
	// b.mh_bwidth = vr_mline_shape_y;
	b.set (&qfields::mh_bwidth, G->vr_mline_shape.y);
	// for(i = 0; i < vr_mpt_n; ++i)
	i = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(i < G->vr_mpt_n))
			break;
		// b.mh_pp[i] = VR_Melee_At(vr_mpt_f[i]);
		t0 = QI (i * 3.0f);
		v0.x = (qc::ArrayGet_mh_pp (QF (t0)), F (OFS_RETURN));
		v0.y = (qc::ArrayGet_mh_pp (QF (t0) + 1.0f), F (OFS_RETURN));
		v0.z = (qc::ArrayGet_mh_pp (QF (t0) + 2.0f), F (OFS_RETURN));
		QSETV (OFS_RETURN, qc::VR_Melee_At ((qc::ArrayGet_vr_mpt_f (i), F (OFS_RETURN))));
		QSETV3 (b, QI (v0.x), 338496, QV (OFS_RETURN));
		// b.mh_cp[i] = b.mh_pp[i] + xD;
		t0 = QI (i * 3.0f);
		v0.x = (qc::ArrayGet_mh_cp (QF (t0)), F (OFS_RETURN));
		v0.y = (qc::ArrayGet_mh_cp (QF (t0) + 1.0f), F (OFS_RETURN));
		v0.z = (qc::ArrayGet_mh_cp (QF (t0) + 2.0f), F (OFS_RETURN));
		t0 = QI (i * 3.0f);
		v1.x = (qc::ArrayGet_mh_pp (QF (t0)), F (OFS_RETURN));
		v1.y = (qc::ArrayGet_mh_pp (QF (t0) + 1.0f), F (OFS_RETURN));
		v1.z = (qc::ArrayGet_mh_pp (QF (t0) + 2.0f), F (OFS_RETURN));
		QSETV3 (b, QI (v0.x), 338520, QCPP_LOADV3 (b, QI (v1.x)) + xD);
		// }
		i = i + 1.0f;
	}
	// b.mh_pgrip = xGrip;
	b.set (&qfields::mh_pgrip, xGrip);
	// b.mh_grip = xGrip + xD;
	b.set (&qfields::mh_grip, xGrip + xD);
	// b.mh_far = xFar + xD;
	b.set (&qfields::mh_far, xFar + xD);
	// b.mh_hd_lo = b.mh_hd_hi = '0 0 0';
	b.set (&qfields::mh_hd_hi, glm::vec3 (0.0f, 0.0f, 0.0f));
	b.set (&qfields::mh_hd_lo, glm::vec3 (0.0f, 0.0f, 0.0f));
	// vr_mline_grip = g;
	G->vr_mline_grip = g_;
	// vr_mline_far = f;
	G->vr_mline_far = f;
	// vr_mline_bend = bend;
	G->vr_mline_bend = bend;
	// vr_msw_probe = TRUE;
	G->vr_msw_probe = G->TRUE_;
	// VR_Melee_Sweep(cVR_MainHand, b);
	qc::VR_Melee_Sweep (self, G->TRUE_, b);
	// vr_msw_probe = FALSE;
	G->vr_msw_probe = G->cVR_OffHand;
	// return vr_msw_edge == xT;
	return G->vr_msw_edge == xT;
}

// vr_melee_sweep_test.qc:877
void VR_Melee_LineEndsTest (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Melee_LineEndsTest);
	float thing, i, worst, best, bestF, bestMove, off, onLine, rBase, now, def, apart, reaches, ok, t0;
	int was, ternary_77545, b, t, ternary_77572;
	glm::vec3 h, m, grip, far_, fwd, rt, up, lg, lt, at, ternary, was0, pt, moved, ax, out, across, d, v6;
	bool t1;
	// entity was = self;
	was = G->self.ofs ();
	// self = p;
	G->self = p;
	// float thing = VR_Melee_Thing(p, cVR_MainHand);
	thing = qc::VR_Melee_Thing (p, G->TRUE_);
	// if(!VR_Melee_Line(p, cVR_MainHand, thing) || thing == VR_MTHING_FIST || thing == VR_MTHING_NONE || vr_mline_free)
	t0 = !qc::VR_Melee_Line (p, G->TRUE_, thing);
	t0 = t0 || (thing == G->cVR_OffHand);
	t1 = thing == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
	if ((t0 || t1) || G->vr_mline_free)
	{
		// p.weaponmodel));
		bi::bprint (bi::sprintf (qstr::bladeline_the_main_hand_holds_no, thing, E (p)->weaponmodel.bits ()));
		// self = was;
		G->self = Ent (was);
		// return;
		return;
	}
	// vector h = VRGetEntHandPos(p, cVR_MainHand);
	h = (E (p)->handpos * 1.0f) + (E (p)->offhandpos * 0.0f);
	// vector m = p.muzzlepos;
	m = E (p)->muzzlepos;
	// vector grip = vr_mline_grip, far = vr_mline_far;
	grip = G->vr_mline_grip;
	far_ = G->vr_mline_far;
	// makevectors(VRGetEntHandRot(p, cVR_MainHand));
	bi::makevectors ((E (p)->handrot * 1.0f) + (E (p)->offhandrot * 0.0f));
	// vector fwd = v_forward, rt = v_right, up = v_up;
	fwd = G->v_forward;
	rt = G->v_right;
	up = G->v_up;
	// lg_x = (grip - h) * fwd; lg_y = (grip - h) * rt; lg_z = (grip - h) * up;
	lg.x = qdot (grip - h, fwd);
	lg.y = qdot (grip - h, rt);
	lg.z = qdot (grip - h, up);
	// lt_x = (far - m) * fwd; lt_y = (far - m) * rt; lt_z = (far - m) * up;
	lt.x = qdot (far_ - m, fwd);
	lt.y = qdot (far_ - m, rt);
	lt.z = qdot (far_ - m, up);
	// "%.2f)\n", p.weaponmodel, vr_mline_slot, lg, lt, vlen(far - grip), vlen(m - h)));
	t0 = qbi::vlen (far_ - grip);
	F (OFS_RETURN) = qbi::vlen (m - h);
	bi::bprint (
	    bi::sprintf (qstr::bladeline_s_slot_g_line_start, E (p)->weaponmodel.bits (), G->vr_mline_slot, lg, lt, t0, F (OFS_RETURN)));
	// VR_Melee_Layout(thing);
	qc::VR_Melee_Layout (thing);
	// VR_Melee_LayoutFrom(vr_mline_from_x);
	qc::VR_Melee_LayoutFrom (G->vr_mline_from.x);
	// float worst = 0;
	worst = 0.0f;
	// float best = -1;
	best = -1.0f;
	// float bestF = 0;
	bestF = 0.0f;
	// float bestMove = 0;
	bestMove = 0.0f;
	// for(i = 0; i < vr_mpt_n; ++i)
	i = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(i < G->vr_mpt_n))
			break;
		// vector at = VR_Melee_At(vr_mpt_f[i]);
		at = qc::VR_Melee_At ((qc::ArrayGet_vr_mpt_f (i), F (OFS_RETURN)));
		// float off = VR_SegmentDistance(at, at, vr_mpt_f[i] < 0 ? vr_mline_near : grip, far);
		t0 = (qc::ArrayGet_vr_mpt_f (i), F (OFS_RETURN)) < 0.0f;
		if (QI (t0))
		{
			ternary = G->vr_mline_near;
		}
		else
		{
			ternary = grip;
		}
		off = qc::VR_SegmentDistanceEps (at, at, ternary, far_, 9.99999975e-05f, 9.99999975e-05f);
		// worst = max(worst, off);
		worst = qbi::max_ (worst, off);
		// vector was0 = h + (m - h) * vr_mpt_f[i];
		v6 = m - h;
		v6 = v6 * (qc::ArrayGet_vr_mpt_f (i), F (OFS_RETURN));
		was0 = h + v6;
		// vr_mpt_f[i], off, vlen(at - was0)));
		qc::ArrayGet_vr_mpt_f (i);
		t0 = F (OFS_RETURN);
		F (OFS_RETURN) = qbi::vlen (at - was0);
		bi::bprint (bi::sprintf (qstr::bladeline_pt_g_f_2f_off, i, t0, off, F (OFS_RETURN)));
		// if(VR_Melee_Strikes(vr_mpt_kind[i]) && vr_mpt_f[i] > 0 && vlen(at - was0) > bestMove)
		t0 = qc::VR_Melee_Strikes ((qc::ArrayGet_vr_mpt_kind (i), F (OFS_RETURN)));
		t1 = t0 != 0.0f;
		if (t1)
		{
			t1 = (qc::ArrayGet_vr_mpt_f (i), F (OFS_RETURN)) > 0.0f;
		}
		t0 = t0 && t1;
		if (QI (t0))
		{
			t1 = qbi::vlen (at - was0) > bestMove;
		}
		if (t0 && t1)
		{
			// bestMove = vlen(at - was0);
			bestMove = qbi::vlen (at - was0);
			// best = i;
			best = i;
			// bestF = vr_mpt_f[i];
			bestF = (qc::ArrayGet_vr_mpt_f (i), F (OFS_RETURN));
		}
		// }
		i = i + 1.0f;
	}
	// float onLine = worst < 0.05 || vr_mline_bend;
	onLine = (worst < 0.0500000007f) || G->vr_mline_bend;
	// if(best < 0)
	if (best < 0.0f)
	{
		// onLine ? "PASS" : "FAIL"));
		if (onLine != 0.0f)
		{
			ternary_77545 = qstr::pass.id ();
		}
		else
		{
			ternary_77545 = qstr::fail.id ();
		}
		bi::bprint (bi::sprintf (qstr::bladeline_no_striking_point_moved_the, onLine, ternary_77545));
		// self = was;
		G->self = Ent (was);
		// return;
		return;
	}
	// float rBase = VR_MELEE_RADIUS * max(0.25, cvar_hget(cvarh_vr_melee_range_multiplier)) * vr_mline_shape_y;
	F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_melee_range_multiplier);
	rBase = (G->QVR_HS_LEFT_SHOULDER_HOLSTER_ * qbi::max_ (0.25f, F (OFS_RETURN))) * G->vr_mline_shape.y;
	// vector pt = VR_Melee_At(bestF);
	pt = qc::VR_Melee_At (bestF);
	// vector moved = pt - (h + (m - h) * bestF);
	moved = pt - (h + ((m - h) * bestF));
	// vector ax = normalize(far - grip);
	ax = qbi::normalize (far_ - grip);
	// vector out = moved - ax * (moved * ax);
	out = moved - (ax * qdot (moved, ax));
	// if(vlen(out) > 0.01)
	t0 = qbi::vlen (out) > 0.00999999978f;
	if (QI (t0))
	{
		// pt = pt + normalize(out) * rBase;
		v6 = qbi::normalize (out) * rBase;
		pt = pt + v6;
	}
	// vector across = VR_Cross(ax, moved);
	across = qc::VR_Cross (ax, moved);
	// if(vlen(across) < 0.01)
	t0 = qbi::vlen (across) < 0.00999999978f;
	if (QI (t0))
	{
		// across = up;
		across = up;
	}
	// vector d = normalize(across) * 24;
	d = qbi::normalize (across) * 24.0f;
	// entity b = spawn();
	b = bi::spawn ().ofs ();
	// entity t = spawn();
	t = bi::spawn ().ofs ();
	// t.classname = "vr_meleesweep_target";
	Ent (t).set (&qfields::classname, qstr::vr_meleesweep_target);
	// t.solid = SOLID_BBOX;
	Ent (t).set (&qfields::solid, G->VR_ATT_DAGGER_);
	// t.movetype = MOVETYPE_NONE;
	Ent (t).set (&qfields::movetype, 0.0f);
	// t.takedamage = DAMAGE_AIM;
	Ent (t).set (&qfields::takedamage, G->VR_ATT_DAGGER_);
	// t.health = 1000;
	Ent (t).set (&qfields::health, 1000.0f);
	// setsize(t, '-1 -1 -1', '1 1 1');
	bi::setsize (Ent (t), glm::vec3 (-1.0f, -1.0f, -1.0f), glm::vec3 (1.0f, 1.0f, 1.0f));
	// setorigin(t, pt + d * 0.5);
	bi::setorigin (Ent (t), pt + (d * 0.5f));
	// float now = VR_MSWT_EndsProbe(b, t, thing, grip, far, d);
	now = qc::VR_MSWT_EndsProbe (game::self (), Ent (b), Ent (t), thing, grip, far_, d);
	// float def = VR_MSWT_EndsProbe(b, t, thing, h, m, d);
	def = qc::VR_MSWT_EndsProbe (game::self (), Ent (b), Ent (t), thing, h, m, d);
	// float apart = VR_SegmentDistance(pt, pt, h, m);
	apart = qc::VR_SegmentDistanceEps (pt, pt, h, m, 9.99999975e-05f, 9.99999975e-05f);
	// float reaches = apart < rBase + 1;
	reaches = apart < (rBase + 1.0f);
	// float ok = onLine && now && (def == reaches || fabs(apart - rBase - 1) < 0.5);
	ok = (onLine && now) && (def == reaches || qbi::fabs ((apart - rBase) - 1.0f) < 0.5f);
	// best, bestF));
	bi::bprint (bi::sprintf (qstr::bladeline_points_on_the_new_line, onLine, worst, best, bestF));
	// apart, now, def, ok ? "PASS" : "FAIL"));
	if (ok != 0.0f)
	{
		ternary_77572 = qstr::pass.id ();
	}
	else
	{
		ternary_77572 = qstr::fail.id ();
	}
	bi::bprint (bi::sprintf (qstr::bladeline_the_box_2f_units_off, apart, now, def, ternary_77572));
	// self = was;
	G->self = Ent (was);
	// remove(t);
	bi::remove (Ent (t));
	// remove(b);
	bi::remove (Ent (b));
	// };
}

// vr_melee_sweep_test.qc:988
void VR_B1_Pick (float xI)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_B1_Pick);
	// vr_b1_wid = WID_SWORD;
	G->vr_b1_wid = 13.0f;
	// vr_b1_flags = 0;
	G->vr_b1_flags = 0.0f;
	// vr_b1_name = "the knight's sword";
	G->vr_b1_name = qstr::the_knight_s_sword;
	// if(xI == 1) { vr_b1_flags = VR_ADMelee_Flags(VR_SWORDKIND_DAGGER); vr_b1_name = "the dagger"; }
	if (xI == 1.0f)
	{
		G->vr_b1_flags = qc::VR_ADMelee_Flags (G->IID_EMPATHY_SHIELDS_);
		G->vr_b1_name = qstr::the_dagger;
		// };
		return;
	}
	// else if(xI == 2) { vr_b1_wid = WID_AXE; vr_b1_name = "the axe"; }
	if (xI == 2.0f)
	{
		G->vr_b1_wid = 2.0f;
		G->vr_b1_name = qstr::the_axe;
		// };
		return;
	}
	// else if(xI == 3) { vr_b1_wid = WID_SUPERAXE; vr_b1_name = "the Super Axe"; }
	if (xI == 3.0f)
	{
		G->vr_b1_wid = 18.0f;
		G->vr_b1_name = qstr::the_super_axe;
		// };
		return;
	}
	// else if(xI == 4) { vr_b1_wid = WID_CHAINSAW; vr_b1_name = "the chainsaw"; }
	if (xI == 4.0f)
	{
		G->vr_b1_wid = 14.0f;
		G->vr_b1_name = qstr::the_chainsaw;
		// };
		return;
	}
	// else if(xI == 5) { vr_b1_flags = VR_ADMelee_Flags(VR_ADMELEE_FURY); vr_b1_name = "the death fury's sword"; }
	if (xI == 5.0f)
	{
		G->vr_b1_flags = qc::VR_ADMelee_Flags (G->TRUE_);
		G->vr_b1_name = qstr::the_death_fury_s_sword;
		// };
		return;
	}
	// else if(xI == 6) { vr_b1_flags = VR_ADMelee_Flags(VR_ADMELEE_DKNIGHT); vr_b1_name = "the death knight's sword"; }
	if (xI == 6.0f)
	{
		G->vr_b1_flags = qc::VR_ADMelee_Flags (G->VR_ATT_DAGGER_);
		G->vr_b1_name = qstr::the_death_knight_s_sword;
		// };
		return;
	}
	// else if(xI == 7) { vr_b1_flags = VR_ADMelee_Flags(VR_ADMELEE_ZKNIGHT); vr_b1_name = "the zombie knight's sword"; }
	if (xI == 7.0f)
	{
		G->vr_b1_flags = qc::VR_ADMelee_Flags (G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		G->vr_b1_name = qstr::the_zombie_knight_s_sword;
		// };
		return;
	}
	// else if(xI == 8) { vr_b1_flags = VR_ADMelee_Flags(VR_ADMELEE_DGUARD); vr_b1_name = "the death guard's sword"; }
	if (xI == 8.0f)
	{
		G->vr_b1_flags = qc::VR_ADMelee_Flags (G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		G->vr_b1_name = qstr::the_death_guard_s_sword;
		// };
		return;
	}
	// else if(xI == 9) { vr_b1_flags = VR_ADMelee_Flags(VR_ADMELEE_PHANTOM); vr_b1_name = "the phantom swordsman's sword"; }
	if (xI == 9.0f)
	{
		G->vr_b1_flags = qc::VR_ADMelee_Flags (G->AID_PLASMA_);
		G->vr_b1_name = qstr::the_phantom_swordsman_s_sword;
		// };
		return;
	}
	// else if(xI == 10) { vr_b1_flags = VR_ADMelee_Flags(VR_ADMELEE_DPRINCE); vr_b1_name = "the dark prince's sword"; }
	if (xI == 10.0f)
	{
		G->vr_b1_flags = qc::VR_ADMelee_Flags (G->FL_CLIENT_);
		G->vr_b1_name = qstr::the_dark_prince_s_sword;
		// };
		return;
	}
	// else if(xI == 11) { vr_b1_flags = VR_ADMelee_Flags(VR_ADMELEE_JUSTICE); vr_b1_name = "the justice knight's sword"; }
	if (xI == 11.0f)
	{
		G->vr_b1_flags = qc::VR_ADMelee_Flags (G->QVR_HS_RIGHT_UPPER_HOLSTER_);
		G->vr_b1_name = qstr::the_justice_knight_s_sword;
		// };
		return;
	}
	// else if(xI == 12) { vr_b1_flags = VR_ADMelee_Flags(VR_ADMELEE_JUDGE); vr_b1_name = "the judicator's sword"; }
	if (xI == 12.0f)
	{
		G->vr_b1_flags = qc::VR_ADMelee_Flags (G->MOVETYPE_BOUNCE_);
		G->vr_b1_name = qstr::the_judicator_s_sword;
	}
	// };
}

// vr_melee_sweep_test.qc:1007
void VR_B1_Give (Ent self, float xI)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_B1_Give);
	// vr_b1_i = xI;
	G->vr_b1_i = xI;
	// vr_b1_frames = 0;
	G->vr_b1_frames = 0.0f;
	// vr_b1_slot = -2;
	G->vr_b1_slot = -2.0f;
	// vr_b1_same = 0;
	G->vr_b1_same = 0.0f;
	// VR_B1_Pick(xI);
	qc::VR_B1_Pick (xI);
	// VRSetEntWeapon(self, cVR_MainHand, vr_b1_wid);
	qc::VRSetEntWeapon (self, G->TRUE_, G->vr_b1_wid);
	// VRSetEntWeaponFlags(self, cVR_MainHand, vr_b1_flags);
	qc::VRSetEntWeaponFlags (self, G->TRUE_, G->vr_b1_flags);
	// VRSetEntWeaponInst(self, cVR_MainHand, WeaponInst_New(0));
	I (OFS_RETURN) = qc::WeaponInst_New (0.0f).ofs ();
	qc::VRSetEntWeaponInst (self, G->TRUE_, Ent (QI (F (OFS_RETURN))));
	// W_SetCurrentAmmoFor(cVR_MainHand);
	qc::W_SetCurrentAmmoFor (self, G->TRUE_);
	// };
}

// vr_melee_sweep_test.qc:1021
float VR_B1_DecapShapeNo (Ent self, float xThing, float xOwn, float xF)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_B1_DecapShapeNo);
	int b, t0;
	// entity b = VR_Blow(cVR_MainHand);
	b = qc::VR_Blow (self, G->TRUE_).ofs ();
	// b.mh_thing = xThing;
	Ent (b).set (&qfields::mh_thing, xThing);
	// b.mh_grip = vr_mline_grip;
	Ent (b).set (&qfields::mh_grip, G->vr_mline_grip);
	// b.mh_far = vr_mline_far;
	Ent (b).set (&qfields::mh_far, G->vr_mline_far);
	// b.mh_rgrip = vr_mline_grip;
	Ent (b).set (&qfields::mh_rgrip, G->vr_mline_grip);
	// b.mh_rfar = vr_mline_far;
	Ent (b).set (&qfields::mh_rfar, G->vr_mline_far);
	// b.mh_bfrom = xOwn;
	Ent (b).set (&qfields::mh_bfrom, xOwn);
	// b.mh_free = FALSE;
	Ent (b).set (&qfields::mh_free, 0.0f);
	// b.mh_kind = VR_MKIND_SLASH;
	Ent (b).set (&qfields::mh_kind, 0.0f);
	// b.mh_wid = vr_b1_wid;
	Ent (b).set (&qfields::mh_wid, G->vr_b1_wid);
	// b.mh_c_f = xF; // (the point that struck: there)
	Ent (b).set (&qfields::mh_c_f, xF);
	// vr_decap_quiet = TRUE;
	G->vr_decap_quiet = G->TRUE_;
	// VR_Decap_Slash(cVR_MainHand, vr_mline_grip + (vr_mline_far - vr_mline_grip) * xF, TRUE);
	qc::VR_Decap_Slash (self, G->TRUE_, G->vr_mline_grip + ((G->vr_mline_far - G->vr_mline_grip) * xF), G->TRUE_);
	// vr_decap_quiet = FALSE;
	G->vr_decap_quiet = G->cVR_OffHand;
	// return vr_decap_no == "the hilt or handle" || vr_decap_no == "the chainsaw's body or handle" || vr_decap_no == "the pommel";
	t0 = QI (QCPP_SEQ (G->vr_decap_no, qstr::the_hilt_or_handle) ||
	         QCPP_SEQ (G->vr_decap_no, qstr::the_chainsaw_s_body_or_handle));
	return QF (t0) || QCPP_SEQ (G->vr_decap_no, qstr::the_pommel);
}

// vr_melee_sweep_test.qc:1040
void VR_B1_Check (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_B1_Check);
	float thing, own, from, f0, i, on, off, sharpOn, bluntOff, skOn, t0;
	int n;
	glm::vec3 line;
	bool t1;
	// float thing = VR_Melee_Thing(p, cVR_MainHand);
	thing = qc::VR_Melee_Thing (p, G->TRUE_);
	// float own = vr_mline_from_x;
	own = G->vr_mline_from.x;
	// float from = VR_Blade_From(thing, own);
	from = qc::VR_Blade_From (thing, own);
	// string n = sprintf("%s (slot %g, own Blade From %g)", vr_b1_name, vr_mline_slot, own);
	n = bi::sprintf (qstr::s_slot_g_own_blade_from, G->vr_b1_name, G->vr_mline_slot, own).id ();
	// VR_Test_Print(sprintf("bladeone: %s: Blade Start %.3f of a %.1f-unit line\n", n, from, vlen(vr_mline_far - vr_mline_grip)));
	F (OFS_RETURN) = qbi::vlen (G->vr_mline_far - G->vr_mline_grip);
	qc::VR_Test_Print (Str (QI (bi::sprintf (qstr::bladeone_s_blade_start_3f_of, n, from, F (OFS_RETURN)).bits ())));
	// if(own > 0 && own < 1)
	if ((own > 0.0f) && (own < 1.0f))
	{
		// VR_Test_Check(from == own, sprintf("%s: its own Blade From is the start (%.3f)", n, from));
		t0 = from == own;
		bi::sprintf (qstr::s_its_own_blade_from_is, n, from);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
	}
	// VR_Melee_Layout(thing);
	qc::VR_Melee_Layout (thing);
	// VR_Melee_LayoutFrom(own);
	qc::VR_Melee_LayoutFrom (own);
	// float f0 = -1;
	f0 = -1.0f;
	// for(float i = 0; i < vr_mpt_n && f0 < 0; ++i)
	i = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!((i < G->vr_mpt_n) && (f0 < 0.0f)))
			break;
		// if(VR_Melee_Strikes(vr_mpt_kind[i]) && vr_mpt_f[i] > 0 && vr_mpt_f[i] < 1)
		t0 = qc::VR_Melee_Strikes ((qc::ArrayGet_vr_mpt_kind (i), F (OFS_RETURN)));
		t1 = t0 != 0.0f;
		if (t1)
		{
			t1 = (qc::ArrayGet_vr_mpt_f (i), F (OFS_RETURN)) > 0.0f;
		}
		t0 = t0 && t1;
		if (QI (t0))
		{
			t1 = (qc::ArrayGet_vr_mpt_f (i), F (OFS_RETURN)) < 1.0f;
		}
		if (t0 && t1)
		{
			// f0 = vr_mpt_f[i];
			f0 = (qc::ArrayGet_vr_mpt_f (i), F (OFS_RETURN));
		}
		// }
		i = i + 1.0f;
	}
	// VR_Test_Check(fabs(f0 - from) < 0.0001, sprintf("%s: the melee's first striking point at the start (%.3f)", n, f0));
	t0 = qbi::fabs (f0 - from) < 9.99999975e-05f;
	bi::sprintf (qstr::s_the_melee_s_first_striking, n, f0);
	qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
	// float on = from + (1 - from) * 0.5;
	on = from + ((1.0f - from) * 0.5f);
	// float off = from * 0.5;
	off = from * 0.5f;
	// VR_Melee_PartAt(thing, on, own);
	qc::VR_Melee_PartAt (thing, on, own);
	// float sharpOn = !vr_mpart_blunt;
	sharpOn = !G->vr_mpart_blunt;
	// VR_Melee_PartAt(thing, off, own);
	qc::VR_Melee_PartAt (thing, off, own);
	// float bluntOff = vr_mpart_blunt;
	bluntOff = G->vr_mpart_blunt;
	// VR_Test_Check(VR_Blade_OnEdge(thing, own, on, 0) && sharpOn && !VR_B1_DecapShapeNo(thing, own, on),
	t0 = qc::VR_Blade_OnEdge (thing, own, on, 0.0f);
	t1 = t0 != 0.0f;
	t0 = (t0 && sharpOn) && !qc::VR_B1_DecapShapeNo (game::self (), thing, own, on);
	// sprintf("%s: %.2f along is the edge: sharp, cuts (decap: %s)", n, on, vr_decap_no));
	bi::sprintf (qstr::s_2f_along_is_the_edge, n, on, G->vr_decap_no);
	qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
	// VR_Test_Check(!VR_Blade_OnEdge(thing, own, off, 0) && bluntOff && VR_B1_DecapShapeNo(thing, own, off),
	t0 = !qc::VR_Blade_OnEdge (thing, own, off, 0.0f);
	t0 = (t0 && bluntOff) && qc::VR_B1_DecapShapeNo (game::self (), thing, own, off);
	// sprintf("%s: %.2f along is off it: blunt, no cut (decap: %s)", n, off, vr_decap_no));
	bi::sprintf (qstr::s_2f_along_is_off_it, n, off, G->vr_decap_no);
	qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
	// vector line = vr_mline_far - vr_mline_grip;
	line = G->vr_mline_far - G->vr_mline_grip;
	// VR_Blade_EdgePoint(thing, vr_mline_grip + line * on);
	qc::VR_Blade_EdgePoint (thing, G->vr_mline_grip + (line * on));
	// float skOn = vr_blade_f;
	skOn = G->vr_blade_f;
	// VR_Blade_EdgePoint(thing, vr_mline_grip + line * off);
	qc::VR_Blade_EdgePoint (thing, G->vr_mline_grip + (line * off));
	// VR_Test_Check(fabs(skOn - on) < 0.0001 && fabs(vr_blade_f - from) < 0.0001,
	t0 = qbi::fabs (skOn - on) < 9.99999975e-05f && qbi::fabs (G->vr_blade_f - from) < 9.99999975e-05f;
	// sprintf("%s: a limb skewers where it was cut on the edge (%.3f), at the start off it (%.3f)", n, skOn, vr_blade_f));
	bi::sprintf (qstr::s_a_limb_skewers_where_it, n, skOn, G->vr_blade_f);
	qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
	// };
}

// vr_melee_sweep_test.qc:1080
void VR_B1_Frame (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_B1_Frame);
	float thing, ok, slot, ternary, ternary_77505, t0;
	int was;
	// entity was = self;
	was = G->self.ofs ();
	// self = p;
	G->self = p;
	// vr_b1_frames++;
	G->vr_b1_frames = G->vr_b1_frames + 1.0f;
	// float thing = VR_Melee_Thing(p, cVR_MainHand);
	thing = qc::VR_Melee_Thing (p, G->TRUE_);
	// float ok = VR_Melee_Line(p, cVR_MainHand, thing) && !vr_mline_free && vr_mline_slot >= 0;
	t0 = qc::VR_Melee_Line (p, G->TRUE_, thing);
	t0 = t0 && (!G->vr_mline_free);
	ok = t0 && (G->vr_mline_slot >= 0.0f);
	// float slot = ok ? vr_mline_slot : -1;
	if (ok != 0.0f)
	{
		ternary = G->vr_mline_slot;
	}
	else
	{
		ternary = -1.0f;
	}
	slot = ternary;
	// vr_b1_same = (slot == vr_b1_slot) ? vr_b1_same + 1 : 0;
	if (slot == G->vr_b1_slot)
	{
		ternary_77505 = G->vr_b1_same + 1.0f;
	}
	else
	{
		ternary_77505 = 0.0f;
	}
	G->vr_b1_same = ternary_77505;
	// vr_b1_slot = slot;
	G->vr_b1_slot = slot;
	// if(ok && vr_b1_same >= 2)
	if (ok && (G->vr_b1_same >= 2.0f))
	{
		// VR_B1_Check(p);
		qc::VR_B1_Check (p);
		// else if(vr_b1_frames < VR_B1_GIVEUP)
	}
	else
	{
		if (G->vr_b1_frames < G->VR_GREN_BOUNCE_)
		{
			// self = was;
			G->self = Ent (was);
			// return;
			return;
		}
		// VR_Test_Check(FALSE, sprintf("%s: not drawn after %g frames (thing %g)", vr_b1_name, vr_b1_frames, thing));
		bi::sprintf (qstr::s_not_drawn_after_g_frames, G->vr_b1_name, G->vr_b1_frames, thing);
		qc::VR_Test_Check (G->cVR_OffHand, Str (QI (F (OFS_RETURN))));
		// if(vr_b1_i + 1 >= VR_B1_N)
	}
	if ((G->vr_b1_i + 1.0f) >= G->IID_WETSUIT_)
	{
		// vr_b1_on = FALSE;
		G->vr_b1_on = G->cVR_OffHand;
		// VR_Test_Verdict();
		qc::VR_Test_Verdict ();
		// else
		// VR_B1_Give(vr_b1_i + 1);
	}
	else
	{
		qc::VR_B1_Give (game::self (), G->vr_b1_i + 1.0f);
		// self = was;
	}
	G->self = Ent (was);
	// };
}

// vr_melee_sweep_test.qc:1117
void VR_Melee_SweepTestFrame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Melee_SweepTestFrame);
	float mode;
	int p;
	bool t0;
	// if(vr_b1_on && VR_Player() != world)
	t0 = G->vr_b1_on != 0.0f;
	if (t0)
	{
		t0 = bi::find (G->world, fld::classname, qstr::player).ofs () != G->world.ofs ();
	}
	if (G->vr_b1_on && t0)
	{
		// VR_B1_Frame(VR_Player());
		qc::VR_B1_Frame (Ent (QI (bi::find (G->world, fld::classname, qstr::player).bits ())));
	}
	// float mode = cvar_hget(cvarh_vr_melee_sweep_test);
	mode = qbi::cvar_hget (G->cvarh_vr_melee_sweep_test);
	// if(!mode)
	if (!QI (mode))
	{
		// return;
		return;
	}
	// cvar_set("vr_melee_sweep_test", "0");
	bi::cvar_set (qstr::vr_melee_sweep_test, qstr::n0);
	// entity p = VR_Player();
	p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	// if(p == world)
	if (p == G->world.ofs ())
	{
		// return;
		return;
	}
	// if(mode == 2)
	if (mode == 2.0f)
	{
		// VR_BladeDump(p);
		qc::VR_BladeDump (Ent (p));
		// };
		return;
	}
	// else if(mode == 3)
	if (mode == 3.0f)
	{
		// VR_Melee_BladeShapeTest(p);
		qc::VR_Melee_BladeShapeTest (Ent (p));
		// };
		return;
	}
	// else if(mode == 4)
	if (mode == 4.0f)
	{
		// VR_Melee_FistLineTest(p);
		qc::VR_Melee_FistLineTest (Ent (p));
		// };
		return;
	}
	// else if(mode == 5)
	if (mode == 5.0f)
	{
		// VR_Melee_LineEndsTest(p);
		qc::VR_Melee_LineEndsTest (Ent (p));
		// };
		return;
	}
	// else if(mode == 6)
	if (mode == 6.0f)
	{
		// VR_Melee_MultiTest(p);
		qc::VR_Melee_MultiTest (Ent (p));
		// };
		return;
	}
	// else if(mode == 7)
	if (mode == 7.0f)
	{
		// VR_Test_BeginFlags("bladeone", VR_TEST_LOUD);
		qc::VR_Test_BeginFlags (qstr::bladeone, G->TRUE_);
		// vr_b1_on = TRUE;
		G->vr_b1_on = G->TRUE_;
		// entity was = self;
		// self = p;
		const SelfScope selfScope {Ent (p)};
		// VR_B1_Give(0);
		qc::VR_B1_Give (game::self (), 0.0f);
		// self = was;
		// };
		return;
	}
	// VR_Melee_SweepTest(p);
	qc::VR_Melee_SweepTest (Ent (p));
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_MSWT_Probe ()
{
	float* const qg = qcvm->globals;
	qc::VR_MSWT_Probe (game::self (),
	                   Ent (I (OFS_PARM0)),
	                   F (OFS_PARM1),
	                   QV (OFS_PARM2),
	                   QV (OFS_PARM3),
	                   QV (OFS_PARM4),
	                   QV (OFS_PARM5),
	                   QV (OFS_PARM6),
	                   F (OFS_PARM7));
	QCPP_DONEG ();
}
void VR_Melee_SweepTest ()
{
	float* const qg = qcvm->globals;
	qc::VR_Melee_SweepTest (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_MSWT_LineProbe ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_MSWT_LineProbe (game::self (),
	                                        Ent (I (OFS_PARM0)),
	                                        Ent (I (OFS_PARM1)),
	                                        F (OFS_PARM2),
	                                        QV (OFS_PARM3),
	                                        F (OFS_PARM4),
	                                        F (OFS_PARM5));
}
void VR_Melee_BladeShapeTest ()
{
	float* const qg = qcvm->globals;
	qc::VR_Melee_BladeShapeTest (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_MSWT_FistProbe ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_MSWT_FistProbe (game::self (),
	                                        Ent (I (OFS_PARM0)),
	                                        Ent (I (OFS_PARM1)),
	                                        QV (OFS_PARM2),
	                                        QV (OFS_PARM3),
	                                        QV (OFS_PARM4),
	                                        F (OFS_PARM5));
}
void VR_Melee_FistLineTest ()
{
	float* const qg = qcvm->globals;
	qc::VR_Melee_FistLineTest (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_MMT_Frame ()
{
	float* const qg = qcvm->globals;
	qc::VR_MMT_Frame (Ent (I (OFS_PARM0)), QV (OFS_PARM1), QV (OFS_PARM2), F (OFS_PARM3), QV (OFS_PARM4));
	QCPP_DONEG ();
}
void VR_MMT_Start ()
{
	float* const qg = qcvm->globals;
	qc::VR_MMT_Start (game::self (), Ent (I (OFS_PARM0)), QV (OFS_PARM1), QV (OFS_PARM2));
	QCPP_DONEG ();
}
void VR_MMT_Report ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_MMT_Report (Str (I (OFS_PARM0)),
	                                    Ent (I (OFS_PARM1)),
	                                    Ent (I (OFS_PARM2)),
	                                    Ent (I (OFS_PARM3)),
	                                    F (OFS_PARM4));
}
void VR_MMT_Floor ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_MMT_Floor (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), Ent (I (OFS_PARM2)), F (OFS_PARM3));
}
void VR_MMT_Two ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_MMT_Two (Ent (I (OFS_PARM0)),
	                                 Ent (I (OFS_PARM1)),
	                                 Ent (I (OFS_PARM2)),
	                                 Ent (I (OFS_PARM3)),
	                                 F (OFS_PARM4));
}
void VR_MMT_Wall ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_MMT_Wall (Ent (I (OFS_PARM0)),
	                                  Ent (I (OFS_PARM1)),
	                                  Ent (I (OFS_PARM2)),
	                                  QV (OFS_PARM3),
	                                  F (OFS_PARM4),
	                                  F (OFS_PARM5));
}
void VR_Melee_MultiTest ()
{
	float* const qg = qcvm->globals;
	qc::VR_Melee_MultiTest (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_MSWT_EndsProbe ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_MSWT_EndsProbe (game::self (),
	                                        Ent (I (OFS_PARM0)),
	                                        Ent (I (OFS_PARM1)),
	                                        F (OFS_PARM2),
	                                        QV (OFS_PARM3),
	                                        QV (OFS_PARM4),
	                                        QV (OFS_PARM5));
}
void VR_Melee_LineEndsTest ()
{
	float* const qg = qcvm->globals;
	qc::VR_Melee_LineEndsTest (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_B1_Pick ()
{
	float* const qg = qcvm->globals;
	qc::VR_B1_Pick (F (OFS_PARM0));
	QCPP_DONEG ();
}
void VR_B1_Give ()
{
	float* const qg = qcvm->globals;
	qc::VR_B1_Give (game::self (), F (OFS_PARM0));
	QCPP_DONEG ();
}
void VR_B1_DecapShapeNo ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_B1_DecapShapeNo (game::self (), F (OFS_PARM0), F (OFS_PARM1), F (OFS_PARM2));
}
void VR_B1_Check ()
{
	float* const qg = qcvm->globals;
	qc::VR_B1_Check (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_B1_Frame ()
{
	float* const qg = qcvm->globals;
	qc::VR_B1_Frame (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_Melee_SweepTestFrame ()
{
	float* const qg = qcvm->globals;
	qc::VR_Melee_SweepTestFrame ();
	QCPP_DONEG ();
}
} // namespace qct

#endif // QVR_TESTS
