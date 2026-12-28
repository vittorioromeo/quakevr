// vr_blade_test.cpp -- the game code of QuakeC's vr_blade_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/vr.h"
#include "decls/vr_melee.h"
#include "gview/vr_blade_test.h"
#include "game_fields.h"
#include "game_ent.h"

#ifdef QVR_TESTS

namespace
{
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_BladeDump_Local = 4629;
constexpr int VR_BladeDump = 4630;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm bladedump_s_head_v_v_radius {61123}; // "bladedump: %s head %v .. %v radius %.3f\n"
constexpr game::StrImm bladedump_s_no_line_thing_g {61120}; // "bladedump: %s: no line (thing %g)\n"
constexpr game::StrImm bladedump_s_pt_g_f_2f {61122}; // "bladedump: %s pt %g f %.2f %v\n"
constexpr game::StrImm bladedump_s_thing_g_bend_g {61121}; // "bladedump: %s thing %g bend %g len %.4f near %v far %v\n"
} // namespace qstr
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// vr_blade_test.qc:10
glm::vec3 VR_BladeDump_Local (game::Ent p, glm::vec3 xAt)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_BladeDump_Local);
	glm::vec3 ternary, r;
	// makevectors(VRGetEntHandRot(p, cVR_MainHand));
	bi::makevectors ((E (p)->handrot * 1.0f) + (E (p)->offhandrot * 0.0f));
	// vector d = xAt - (vr_mline_free ? vr_mline_grip : VRGetEntHandPos(p, cVR_MainHand));
	if (G->vr_mline_free != 0.0f)
	{
		ternary = G->vr_mline_grip;
	}
	else
	{
		ternary = (E (p)->handpos * 1.0f) + (E (p)->offhandpos * 0.0f);
	}
	glm::vec3 d = xAt - ternary;
	r.x = qdot (d, G->v_forward);
	r.y = qdot (d, G->v_right);
	r.z = qdot (d, G->v_up);
	return r;
}

// vr_blade_test.qc:22
void VR_BladeDump (game::Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_BladeDump);
	int was = G->self.ofs ();
	G->self = p;
	float thing = qc::VR_Melee_Thing (p, qk::cVR_MainHand);
	if (!QI (qc::VR_Melee_Line (p, qk::cVR_MainHand, thing)))
	{
		bi::bprint (bi::sprintf (qstr::bladedump_s_no_line_thing_g, E (p)->weaponmodel.bits (), thing));
		G->self = game::Ent (was);
		return;
	}
	glm::vec3 nearEnd = G->vr_mline_near;
	glm::vec3 farEnd = G->vr_mline_far;
	qc::VR_Melee_Layout (thing);
	if (!QI (G->vr_mline_free))
	{
		// (a blade start of its own, Blade From; nothing with the defaults)
		qc::VR_Melee_LayoutFrom (G->vr_mline_from.x);
	}
	float t0 = G->vr_mline_bend != 0.0f;
	float t1 = qbi::vlen (farEnd - G->vr_mline_grip);
	QSETV (OFS_RETURN, qc::VR_BladeDump_Local (p, nearEnd));
	glm::vec3 v0 = QV (OFS_RETURN);
	QSETV (OFS_RETURN, qc::VR_BladeDump_Local (p, farEnd));
	bi::bprint (
	    bi::sprintf (qstr::bladedump_s_thing_g_bend_g, E (p)->weaponmodel.bits (), thing, t0, t1, v0, QV (OFS_RETURN)));
	float i = 0.0f;
	while (frame.turn () && (i < G->vr_mpt_n))
	{
		t0 = game::at (G->vr_mpt_f, i);
		QSETV (OFS_RETURN, qc::VR_Melee_At (game::at (G->vr_mpt_f, i)));
		QSETV (OFS_RETURN, qc::VR_BladeDump_Local (p, QV (OFS_RETURN)));
		bi::bprint (bi::sprintf (qstr::bladedump_s_pt_g_f_2f, E (p)->weaponmodel.bits (), i, t0, QV (OFS_RETURN)));
		i = i + 1.0f;
	}
	int b = qc::VR_Blow (game::self (), qk::cVR_MainHand).ofs ();
	float r = qk::VR_MELEE_RADIUS * qbi::max_ (0.25f, qbi::cvar_hget (G->cvarh_vr_melee_range_multiplier));
	bi::bprint (
	    bi::sprintf (qstr::bladedump_s_head_v_v_radius, E (p)->weaponmodel.bits (), E (b)->mh_hd_lo, E (b)->mh_hd_hi, r));
	G->self = game::Ent (was);
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).

#endif // QVR_TESTS
