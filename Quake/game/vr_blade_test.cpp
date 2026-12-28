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
namespace g
{
} // namespace g
namespace fld
{
} // namespace fld
namespace qb
{
} // namespace qb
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
	glm::vec3 d, ternary, r;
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
	d = xAt - ternary;
	// r_x = d * v_forward;
	r.x = qdot (d, G->v_forward);
	// r_y = d * v_right;
	r.y = qdot (d, G->v_right);
	// r_z = d * v_up;
	r.z = qdot (d, G->v_up);
	// return r;
	return r;
}

// vr_blade_test.qc:22
void VR_BladeDump (game::Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_BladeDump);
	float thing, i, r, t0, t1;
	int was, b;
	glm::vec3 nearEnd, farEnd, v0;
	// entity was = self;
	was = G->self.ofs ();
	// self = p;
	G->self = p;
	// float thing = VR_Melee_Thing(p, cVR_MainHand);
	thing = qc::VR_Melee_Thing (p, qk::cVR_MainHand);
	// if(!VR_Melee_Line(p, cVR_MainHand, thing))
	t0 = qc::VR_Melee_Line (p, qk::cVR_MainHand, thing);
	if (!QI (t0))
	{
		// bprint(sprintf("bladedump: %s: no line (thing %g)\n", p.weaponmodel, thing));
		bi::bprint (bi::sprintf (qstr::bladedump_s_no_line_thing_g, E (p)->weaponmodel.bits (), thing));
		// self = was;
		G->self = game::Ent (was);
		// return;
		return;
	}
	// vector nearEnd = vr_mline_near, farEnd = vr_mline_far;
	nearEnd = G->vr_mline_near;
	farEnd = G->vr_mline_far;
	// VR_Melee_Layout(thing);
	qc::VR_Melee_Layout (thing);
	// if(!vr_mline_free)
	if (!QI (G->vr_mline_free))
	{
		// VR_Melee_LayoutFrom(vr_mline_from_x); // (a blade start of its own, Blade From; nothing with the defaults)
		qc::VR_Melee_LayoutFrom (G->vr_mline_from.x);
	}
	// bprint(sprintf("bladedump: %s thing %g bend %g len %.4f near %v far %v\n", p.weaponmodel, thing, vr_mline_bend != 0,
	t0 = G->vr_mline_bend != 0.0f;
	// vlen(farEnd - vr_mline_grip), VR_BladeDump_Local(p, nearEnd), VR_BladeDump_Local(p, farEnd)));
	F (OFS_RETURN) = qbi::vlen (farEnd - G->vr_mline_grip);
	t1 = F (OFS_RETURN);
	QSETV (OFS_RETURN, qc::VR_BladeDump_Local (p, nearEnd));
	v0 = QV (OFS_RETURN);
	QSETV (OFS_RETURN, qc::VR_BladeDump_Local (p, farEnd));
	bi::bprint (
	    bi::sprintf (qstr::bladedump_s_thing_g_bend_g, E (p)->weaponmodel.bits (), thing, t0, t1, v0, QV (OFS_RETURN)));
	// for(i = 0; i < vr_mpt_n; ++i)
	i = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(i < G->vr_mpt_n))
			break;
		// bprint(sprintf("bladedump: %s pt %g f %.2f %v\n", p.weaponmodel, i, vr_mpt_f[i],
		// VR_BladeDump_Local(p, VR_Melee_At(vr_mpt_f[i]))));
		t0 = game::at (G->vr_mpt_f, i);
		QSETV (OFS_RETURN, qc::VR_Melee_At (game::at (G->vr_mpt_f, i)));
		QSETV (OFS_RETURN, qc::VR_BladeDump_Local (p, QV (OFS_RETURN)));
		bi::bprint (bi::sprintf (qstr::bladedump_s_pt_g_f_2f, E (p)->weaponmodel.bits (), i, t0, QV (OFS_RETURN)));
		// }
		i = i + 1.0f;
	}
	// entity b = VR_Blow(cVR_MainHand);
	b = qc::VR_Blow (game::self (), qk::cVR_MainHand).ofs ();
	// float r = VR_MELEE_RADIUS * max(0.25, cvar_hget(cvarh_vr_melee_range_multiplier));
	F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_melee_range_multiplier);
	r = G->QVR_HS_LEFT_SHOULDER_HOLSTER_ * qbi::max_ (0.25f, F (OFS_RETURN));
	// bprint(sprintf("bladedump: %s head %v .. %v radius %.3f\n", p.weaponmodel, b.mh_hd_lo, b.mh_hd_hi, r));
	bi::bprint (
	    bi::sprintf (qstr::bladedump_s_head_v_v_radius, E (p)->weaponmodel.bits (), E (b)->mh_hd_lo, E (b)->mh_hd_hi, r));
	// self = was;
	G->self = game::Ent (was);
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_BladeDump_Local ()
{
	float* const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_BladeDump_Local (game::Ent (I (OFS_PARM0)), QV (OFS_PARM1));
	QSETV (OFS_RETURN, r);
}
void VR_BladeDump ()
{
	float* const qg = qcvm->globals;
	qc::VR_BladeDump (game::Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
} // namespace qct

#endif // QVR_TESTS
