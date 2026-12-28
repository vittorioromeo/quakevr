// vr_revthrow_test.cpp -- the game code of QuakeC's vr_revthrow_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/vr.h"
#include "decls/vr_ad.h"
#include "decls/vr_armedgrunt.h"
#include "decls/vr_embed.h"
#include "decls/vr_wpnholster.h"
#include "gview/vr_revthrow_test.h"
#include "game_fields.h"
#include "game_ent.h"
#include "vr/vr_weapon_ids.h"

#ifdef QVR_TESTS

namespace
{
namespace fld
{
constexpr int classname = 28;
} // namespace fld
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_RT_PoleFor = 4388;
constexpr int VR_RT_Tune = 4389;
constexpr int VR_RT_Begin = 4390;
constexpr int VR_RT_Angle = 4391;
constexpr int VR_RT_Line = 4392;
constexpr int VR_RT_Kind = 4393;
constexpr int VR_RT_Throw = 4394;
constexpr int VR_RT_Sum = 4395;
constexpr int VR_RT_Report = 4396;
constexpr int VR_RT_Frame = 4397;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm bounced {60374}; // "bounced"
constexpr game::StrImm every_one_stuck_in_the_wall {60363}; // "... every one stuck in the wall by its point (%g of %g)"
constexpr game::StrImm nearer_point_first_than_with_reverse {60364}; // "... nearer point first than with Reverse Grip Settling: S..."
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm reversed_every_spear_point_first_within {
    60362}; // "reversed, every spear point first within %.0f ms and stay..."
constexpr game::StrImm reversed_s_steadier_with_reverse_grip {60365}; // "reversed, %s steadier with Reverse Grip Settling: Blades ..."
constexpr game::StrImm revthrow {60354}; // "revthrow"
constexpr game::StrImm revthrow_pass_g_throw_g_kind {60375}; // "revthrow: pass %g throw %g (kind %g): %.1f deg at 150 ms,..."
constexpr game::StrImm revthrow_spears_reversed_g_point_first {
    60361}; // "revthrow: spears reversed: %g point first (mean %.1f deg ..."
constexpr game::StrImm stuck {57548}; // "stuck"
constexpr game::StrImm stuck_by_its_point {60372}; // "stuck by its point"
constexpr game::StrImm the_dagger {60243}; // "the dagger"
constexpr game::StrImm the_knight_s_sword {60242}; // "the knight's sword"
constexpr game::StrImm the_throw_made_no_weapon_the {60368}; // "the throw made no weapon (the pack not running?)"
constexpr game::StrImm timed_out {60373}; // "timed out"
constexpr game::StrImm timed_out_the_pass_s_tune {60367}; // "timed out: the pass's tune never took"
constexpr game::StrImm tune_vr_throw_point_rev_pole {60353}; // "tune vr_throw_point_rev_pole %g\ntune vr_throw_point_rev_..."
constexpr game::StrImm upright_every_throw_as_a_reversed {60366}; // "upright, every throw as a reversed one with both lenienci..."
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{


// vr_revthrow_test.qc:33
float VR_RT_PoleFor (float xPass)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RT_PoleFor);
	float ternary;
	if (xPass == 1.0f)
	{
		ternary = 0.0f;
		return ternary;
	}
	ternary = G->vr_rt_keepp;
	return ternary;
}

// vr_revthrow_test.qc:40
void VR_RT_Tune (float xPass)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RT_Tune);
	float t1 = qc::VR_RT_PoleFor (xPass);
	bi::localcmd (bi::sprintf (qstr::tune_vr_throw_point_rev_pole, t1, xPass == 1.0f ? 0.0f : G->vr_rt_keepb));
}

// vr_revthrow_test.qc:46
void VR_RT_Begin ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RT_Begin);
	qc::VR_Test_BeginFlags (qstr::revthrow, qk::VR_TEST_LOUD);
	G->vr_eh_home = E (bi::find (G->world, fld::classname, qstr::player).ofs ())->origin;
	F (OFS_PARM0) = G->cvarh_vr_throw_point_rev_pole;
	QCPP_BUILTIN (319423, 1, 241); // cvar_hget
	G->vr_rt_keepp = F (OFS_RETURN);
	F (OFS_PARM0) = G->cvarh_vr_throw_point_rev_blade;
	QCPP_BUILTIN (319426, 1, 241); // cvar_hget
	G->vr_rt_keepb = F (OFS_RETURN);
	G->vr_rt_i = 0.0f;
	G->vr_rt_on = 0.0f;
	qc::VR_RT_Tune (0.0f);
	G->vr_et_on = 73.0f;
	G->vr_et_case = 0.0f;
	qc::VR_ET_To (0.0f);
}

// vr_revthrow_test.qc:61
float VR_RT_Angle (glm::vec3 a, glm::vec3 b)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RT_Angle);
	glm::vec3 c;
	c.x = (a.y * b.z) - (a.z * b.y);
	c.y = (a.z * b.x) - (a.x * b.z);
	c.z = (a.x * b.y) - (a.y * b.x);
	return bi::atan2 (qbi::vlen (c), qdot (a, b)) * 57.2957764f;
}

// vr_revthrow_test.qc:71
glm::vec3 VR_RT_Line (Ent w)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RT_Line);
	QSETV (OFS_RETURN, qc::weaponmuzzle (w));
	return qbi::normalize (QV (OFS_RETURN) - E (w)->origin);
}

// vr_revthrow_test.qc:77
float VR_RT_Kind (float i)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RT_Kind);
	float ternary;
	if (i < qk::VR_RT_SPEARS)
	{
		return 0.0f;
	}
	// return (i < VR_RT_SPEARS + 3) ? 1 : 2;
	if (i < 7.0f)
	{
		ternary = 1.0f;
		return ternary;
	}
	ternary = 2.0f;
	return ternary;
}

// vr_revthrow_test.qc:86
void VR_RT_Throw (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RT_Throw);
	float rate, speed, ternary_77516, ternary_77517;
	int t0;
	int p = self.ofs ();
	float i = G->vr_rt_i;
	float kind = qc::VR_RT_Kind (i);
	bi::setorigin (Ent (p), G->vr_eh_home);
	Ent (p).set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	qc::VR_ET_FaceWall (self, qk::VR_RT_WALL);
	bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (p)->v_viewangle.y);
	glm::vec3 go = qbi::normalize (G->v_forward + glm::vec3 (0.0f, 0.0f, 0.0500000007f));
	glm::vec3 side = G->v_right;
	// (its point up: about the left)
	glm::vec3 line = qc::VR_AxeStick_Turn (go, side * -1.0f, qk::VR_RT_UP);
	if (kind == 0.0f)
	{
		// 8, 12, 16, 20 rad/s
		rate = 8.0f + (4.0f * i);
		// 10 .. 16 m/s (his: 9.5, 12)
		speed = 10.0f + (2.0f * i);
	}
	else
	{
		float j = (i - qk::VR_RT_SPEARS) - (kind == 2.0f ? 3.0f : 0.0f);
		// 14, 18, 22 rad/s
		rate = 14.0f + (4.0f * j);
		speed = 12.0f;
	}
	if (kind == 0.0f)
	{
		t0 = QI (qc::VR_ADMelee_Flags (qk::VR_SWORDKIND_SPEAR));
		ternary_77516 = QF (t0);
	}
	else
	{
		if (kind == 2.0f)
		{
			t0 = QI (qc::VR_ADMelee_Flags (qk::VR_SWORDKIND_DAGGER));
			ternary_77517 = QF (t0);
		}
		else
		{
			ternary_77517 = 0.0f;
		}
		ternary_77516 = ternary_77517;
	}
	float flags = ternary_77516;
	G->vr_et_flags = (float)((int)flags | (int)(G->vr_rt_on == 2.0f ? 0.0f : qk::QVR_WPNFLAG_REVGRIP));
	G->vr_et_w = qc::VR_ET_ThrowSword (self, WID_SWORD, (E (p)->origin + glm::vec3 (0.0f, 0.0f, 22.0f)) + (go * 96.0f), go, line, 0.0f);
	G->vr_et_flags = 0.0f;
	if (G->vr_et_w != G->world)
	{
		t0 = QI (speed * qc::VRMetersToUnits ());
		G->vr_et_w.set (&qfields::velocity, go * QF (t0));
		// (about the right: its point turning down, a wrist snap's)
		G->vr_et_w.set (&qfields::vr_spin, side * rate);
	}
	G->vr_rt_soon = -1.0f;
	G->vr_rt_most = 0.0f;
}

// vr_revthrow_test.qc:128
void VR_RT_Sum (float xPass, float xKind)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RT_Sum);
	float t1 = F (85777); // (read before written on a path: the VM's slot)
	float ternary;
	G->vr_rt_sumstuck = 0.0f;
	G->vr_rt_sumang = 0.0f;
	G->vr_rt_sumok = 0.0f;
	float most = qbi::cvar_hget (G->cvarh_vr_embed_sword_angle);
	float i = 0.0f;
	while (frame.turn () && (i < qk::VR_RT_THROWS))
	{
		float k = qc::VR_RT_Kind (i);
		float t0 = k == xKind;
		if (!QI (t0))
		{
			t1 = (xKind < 0.0f) && (k > 0.0f);
		}
		if (t0 || t1)
		{
			float slot = (xPass * 10.0f) + i;
			t0 = game::at (G->vr_rt_ang, slot) >= 0.0f;
			if (QI (t0))
			{
				t1 = game::at (G->vr_rt_max, slot) <= most;
			}
			G->vr_rt_sumok = G->vr_rt_sumok + (t0 && t1);
			if (game::at (G->vr_rt_ang, slot) >= 0.0f)
			{
				t0 = game::at (G->vr_rt_ang, slot);
				ternary = t0;
			}
			else
			{
				ternary = 180.0f;
			}
			G->vr_rt_sumang = G->vr_rt_sumang + ternary;
			G->vr_rt_sumstuck = G->vr_rt_sumstuck + game::at (G->vr_rt_stuck, slot);
		}
		i = i + 1.0f;
	}
}

// vr_revthrow_test.qc:145
void VR_RT_Report ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RT_Report);
	qc::VR_RT_Sum (0.0f, 0.0f);
	float spOk = G->vr_rt_sumok;
	float spAng = G->vr_rt_sumang;
	float spStuck = G->vr_rt_sumstuck;
	qc::VR_RT_Sum (1.0f, 0.0f);
	float spOk1 = G->vr_rt_sumok;
	float spAng1 = G->vr_rt_sumang;
	// spAng / VR_RT_SPEARS, VR_RT_SOON * 1000, spOk1, spAng1 / VR_RT_SPEARS));
	qc::VR_Test_Print (game::Str (QI (
	    bi::sprintf (qstr::revthrow_spears_reversed_g_point_first, spOk, spAng / qk::VR_RT_SPEARS, 150.0f, spOk1, spAng1 / qk::VR_RT_SPEARS)
	        .bits ())));
	float t0 = spOk == qk::VR_RT_SPEARS;
	// VR_RT_SOON * 1000, spOk, VR_RT_SPEARS, spAng / VR_RT_SPEARS, VR_RT_SOON * 1000));
	bi::sprintf (qstr::reversed_every_spear_point_first_within, 150.0f, spOk, qk::VR_RT_SPEARS, spAng / qk::VR_RT_SPEARS, 150.0f);
	qc::VR_Test_Check (t0, game::Str (QI (F (OFS_RETURN))));
	t0 = spStuck == qk::VR_RT_SPEARS;
	bi::sprintf (qstr::every_one_stuck_in_the_wall, spStuck, qk::VR_RT_SPEARS);
	qc::VR_Test_Check (t0, game::Str (QI (F (OFS_RETURN))));
	t0 = spAng < spAng1;
	bi::sprintf (qstr::nearer_point_first_than_with_reverse, spAng / qk::VR_RT_SPEARS, spAng1 / qk::VR_RT_SPEARS, spOk1);
	qc::VR_Test_Check (t0, game::Str (QI (F (OFS_RETURN))));
	float b = 1.0f;
	while (frame.turn () && (b <= 2.0f))
	{
		qc::VR_RT_Sum (0.0f, b);
		float ok = G->vr_rt_sumok;
		float ang = G->vr_rt_sumang;
		qc::VR_RT_Sum (1.0f, b);
		int what = b == 1.0f ? qstr::the_knight_s_sword.id () : qstr::the_dagger.id ();
		// VR_Test_Check(ok >= vr_rt_sumok && ang < vr_rt_sumang, sprintf("reversed, %s steadier with Reverse Grip Settling: Blades (%g of 3 point first, mean %.1f deg; at
		t0 = (ok >= G->vr_rt_sumok) && (ang < G->vr_rt_sumang);
		bi::sprintf (qstr::reversed_s_steadier_with_reverse_grip, what, ok, ang / 3.0f, G->vr_rt_sumok, G->vr_rt_sumang / 3.0f);
		qc::VR_Test_Check (t0, game::Str (QI (F (OFS_RETURN))));
		b = b + 1.0f;
	}
	float same = 0.0f;
	float worst = 0.0f;
	float i = 0.0f;
	while (frame.turn () && (i < qk::VR_RT_THROWS))
	{
		t0 = game::at (G->vr_rt_ang, 20.0f + i);
		float d = qbi::fabs (t0 - game::at (G->vr_rt_ang, 10.0f + i));
		worst = qbi::max_ (worst, d);
		same = same + (d <= 0.5f);
		i = i + 1.0f;
	}
	// VR_Test_Check(same == VR_RT_THROWS, sprintf("upright, every throw as a reversed one with both leniencies 0 (%g of %g within 0.5 deg; worst %.2f): upright throws
	t0 = same == qk::VR_RT_THROWS;
	bi::sprintf (qstr::upright_every_throw_as_a_reversed, same, qk::VR_RT_THROWS, worst);
	qc::VR_Test_Check (t0, game::Str (QI (F (OFS_RETURN))));
}

// vr_revthrow_test.qc:179
void VR_RT_Frame (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_RT_Frame);
	float t1 = F (77511); // (read before written on a path: the VM's slot)
	float t0;
	float t = G->time - G->vr_et_t0;
	if (G->vr_et_s == 0.0f)
	{
		if (t > 2.0f)
		{
			qc::VR_Test_Check (0.0f, qstr::timed_out_the_pass_s_tune);
			qc::VR_Test_Verdict ();
			G->vr_et_on = 0.0f;
			return;
		}
		t0 = qbi::cvar_hget (G->cvarh_vr_throw_point_rev_pole);
		if (qbi::fabs (t0 - qc::VR_RT_PoleFor (G->vr_rt_on)) > 0.00100000005f)
		{
			// (the pass's tune not taken yet)
			return;
		}
		qc::VR_RT_Throw (self);
		if (G->vr_et_w == G->world)
		{
			qc::VR_Test_Check (0.0f, qstr::the_throw_made_no_weapon_the);
			qc::VR_Test_Verdict ();
			G->vr_et_on = 0.0f;
			return;
		}
		qc::VR_ET_To (1.0f);
		return;
	}
	if (G->vr_et_s != 1.0f)
	{
		return;
	}
	int w = G->vr_et_w.ofs ();
	float stuck = E (w)->vr_stick_kind != 0.0f;
	t0 = stuck || (E (w)->throwhit == qk::QVR_THROWHIT_HIT);
	if (!QI (t0))
	{
		t1 = qbi::vlen (E (w)->velocity);
		float t2 = 3.0f * qc::VRMetersToUnits ();
		t1 = t1 < t2;
	}
	float touched = t0 || t1;
	if ((!touched) && (t >= qk::VR_RT_SOON))
	{
		glm::vec3 v0 = qc::VR_RT_Line (Ent (w));
		float ang = qc::VR_RT_Angle (v0, qbi::normalize (E (w)->velocity));
		if (G->vr_rt_soon < 0.0f)
		{
			G->vr_rt_soon = ang;
		}
		G->vr_rt_most = qbi::max_ (G->vr_rt_most, ang);
	}
	if (touched || (t > 1.5f))
	{
		float slot = (G->vr_rt_on * 10.0f) + G->vr_rt_i;
		game::ref (G->vr_rt_ang, slot) = G->vr_rt_soon;
		float ternary = G->vr_rt_soon < 0.0f ? 180.0f : G->vr_rt_most;
		game::ref (G->vr_rt_max, slot) = ternary;
		game::ref (G->vr_rt_stuck, slot) = 0.0f;
		if (stuck && (E (w)->vr_stick_embed == qk::AXESTICK_POINT))
		{
			game::ref (G->vr_rt_stuck, slot) = 1.0f;
		}
		if (qbi::cvar_hget (G->cvarh_developer) != 0.0f)
		{
			int how = stuck != 0.0f
			              ? (E (w)->vr_stick_embed == qk::AXESTICK_POINT ? qstr::stuck_by_its_point.id () : qstr::stuck.id ())
			              : (t > 1.5f ? qstr::timed_out.id () : qstr::bounced.id ());
			float t90 = qc::VR_RT_Kind (G->vr_rt_i);
			bi::dprint (
			    bi::sprintf (qstr::revthrow_pass_g_throw_g_kind, G->vr_rt_on, G->vr_rt_i, t90, G->vr_rt_soon, G->vr_rt_most, how, t));
		}
		qc::VR_ET_Clean ();
		G->vr_rt_i = G->vr_rt_i + 1.0f;
		if (G->vr_rt_i >= qk::VR_RT_THROWS)
		{
			G->vr_rt_i = 0.0f;
			G->vr_rt_on = G->vr_rt_on + 1.0f;
			qc::VR_RT_Tune (G->vr_rt_on);
		}
		if (G->vr_rt_on >= qk::VR_RT_PASSES)
		{
			qc::VR_RT_Tune (0.0f);
			bi::setorigin (self, G->vr_eh_home);
			qc::VR_RT_Report ();
			qc::VR_Test_Verdict ();
			G->vr_et_on = 0.0f;
			return;
		}
		qc::VR_ET_To (0.0f);
	}
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).

#endif // QVR_TESTS
