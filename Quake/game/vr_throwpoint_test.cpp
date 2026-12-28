// vr_throwpoint_test.cpp -- the game code of QuakeC's vr_throwpoint_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/vr.h"
#include "decls/vr_ad.h"
#include "decls/vr_armedgrunt.h"
#include "decls/vr_embed.h"
#include "decls/vr_wpnholster.h"
#include "gview/vr_throwpoint_test.h"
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
constexpr int VR_TP_OpenYaw = 4378;
constexpr int VR_TP_Tune = 4379;
constexpr int VR_TP_Begin = 4380;
constexpr int VR_TP_Set = 4381;
constexpr int VR_TP_Count = 4382;
constexpr int VR_TP_Angle = 4383;
constexpr int VR_TP_Line = 4384;
constexpr int VR_TP_Frac = 4385;
constexpr int VR_TP_Throw = 4386;
constexpr int VR_TP_Frame = 4387;
} // namespace fnum
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{


// vr_throwpoint_test.qc:52
float VR_TP_OpenYaw (Ent p)
{
	QCPP_FN (VR_TP_OpenYaw);
	float best = E (p)->v_angle.y;
	float bestFrac = -1.0f;
	float y = 0.0f;
	while (frame.turn () && (y < 360.0f))
	{
		bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * y);
		bi::traceline (E (p)->origin + glm::vec3 (0.0f, 0.0f, 64.0f),
		               (E (p)->origin + glm::vec3 (0.0f, 0.0f, 64.0f)) + (G->v_forward * 1000.0f),
		               1.0f,
		               p);
		if (G->trace_fraction > (bestFrac + 0.00999999978f))
		{
			bestFrac = G->trace_fraction;
			best = y;
		}
		y = y + 45.0f;
	}
	return best;
}

// vr_throwpoint_test.qc:70
void VR_TP_Tune (float xPass)
{
	QCPP_FN (VR_TP_Tune);
	float ternary, ternary_77502, ternary_77503, ternary_77504;
	if (xPass == 0.0f)
	{
		ternary = 0.0f;
	}
	else
	{
		if (xPass == 2.0f)
		{
			ternary_77502 = 5.0f;
		}
		else
		{
			ternary_77502 = G->vr_tp_keep;
		}
		ternary = ternary_77502;
	}
	float align = ternary;
	if (xPass == 2.0f)
	{
		ternary_77503 = 20.0f;
	}
	else
	{
		ternary_77503 = G->vr_tp_keeps;
	}
	if (xPass == 2.0f)
	{
		ternary_77504 = 1.0f;
	}
	else
	{
		ternary_77504 = G->vr_tp_keept;
	}
	bi::localcmd (
	    bi::sprintf (QS ("tune vr_throw_point_align %g\ntune vr_throw_point_spin %g\ntune vr_throw_point_time %g\n"),
	                 align,
	                 ternary_77503,
	                 ternary_77504));
}

// vr_throwpoint_test.qc:77
void VR_TP_Begin ()
{
	QCPP_FN (VR_TP_Begin);
	qc::VR_Test_BeginFlags (QS ("gibthrow"), qk::VR_TEST_LOUD);
	G->vr_eh_home = E (bi::find (G->world, fld::classname, QS ("player")).ofs ())->origin;
	G->vr_tp_keep = qbi::cvar_hget (G->cvarh_vr_throw_point_align);
	G->vr_tp_keeps = qbi::cvar_hget (G->cvarh_vr_throw_point_spin);
	G->vr_tp_keept = qbi::cvar_hget (G->cvarh_vr_throw_point_time);
	if (G->vr_tp_keep <= 0.0f)
	{
		G->vr_tp_keep = 1.0f;
	}
	G->vr_tp_i = 0.0f;
	G->vr_tp_on = 0.0f;
	G->vr_tp_early = 0.0f;
	float k = 0.0f;
	while (frame.turn () && (k < 15.0f))
	{
		game::ref (G->vr_tp_hit, k) = 0.0f;
		game::ref (G->vr_tp_angsum, k) = 0.0f;
		k = k + 1.0f;
	}
	float k2 = 0.0f;
	while (frame.turn () && (k2 < 6.0f))
	{
		game::ref (G->vr_tp_tumble, k2) = 0.0f;
		game::ref (G->vr_tp_anyb, k2) = 0.0f;
		k2 = k2 + 1.0f;
	}
	float k3 = 0.0f;
	while (frame.turn () && (k3 < 3.0f))
	{
		game::ref (G->vr_tp_spunsw, k3) = 0.0f;
		game::ref (G->vr_tp_tumblesw, k3) = 0.0f;
		k3 = k3 + 1.0f;
	}
	qc::VR_TP_Tune (0.0f);
	G->vr_tp_yaw = qc::VR_TP_OpenYaw (Ent (QI (bi::find (G->world, fld::classname, QS ("player")).bits ())));
	G->vr_et_on = 47.0f;
	G->vr_et_case = 0.0f;
	qc::VR_ET_To (0.0f);
}

// vr_throwpoint_test.qc:114
float VR_TP_Set (float i)
{
	QCPP_FN (VR_TP_Set);
	float ternary;
	if (i < qk::VR_TP_GOOD)
	{
		return 0.0f;
	}
	// if(i < VR_TP_GOOD + VR_TP_VR)
	if (i < 24.0f)
	{
		return 1.0f;
	}
	// if(i >= VR_TP_GOOD + VR_TP_VR + VR_TP_SPUN + VR_TP_AXES)
	if (i >= 34.0f)
	{
		return 4.0f;
	}
	// return (i < VR_TP_GOOD + VR_TP_VR + VR_TP_SPUN) ? 2 : 3;
	if (i < 30.0f)
	{
		ternary = 2.0f;
		return ternary;
	}
	ternary = 3.0f;
	return ternary;
}

// vr_throwpoint_test.qc:132
float VR_TP_Count (float xSet)
{
	QCPP_FN (VR_TP_Count);
	float ternary, ternary_77501, ternary_77502;
	if (xSet == 4.0f)
	{
		return qk::VR_TP_ANY;
	}
	if (xSet == 0.0f)
	{
		ternary = qk::VR_TP_GOOD;
		return ternary;
	}
	if (xSet == 1.0f)
	{
		ternary_77501 = qk::VR_TP_VR;
	}
	else
	{
		if (xSet == 2.0f)
		{
			ternary_77502 = qk::VR_TP_SPUN;
		}
		else
		{
			ternary_77502 = qk::VR_TP_AXES;
		}
		ternary_77501 = ternary_77502;
	}
	ternary = ternary_77501;
	return ternary;
}

// vr_throwpoint_test.qc:142
float VR_TP_Angle (glm::vec3 a, glm::vec3 b)
{
	QCPP_FN (VR_TP_Angle);
	glm::vec3 c;
	c.x = (a.y * b.z) - (a.z * b.y);
	c.y = (a.z * b.x) - (a.x * b.z);
	c.z = (a.x * b.y) - (a.y * b.x);
	return bi::atan2 (qbi::vlen (c), qdot (a, b)) * 57.2957764f;
}

// vr_throwpoint_test.qc:152
glm::vec3 VR_TP_Line (Ent w)
{
	QCPP_FN (VR_TP_Line);
	QSETV (OFS_RETURN, qc::weaponmuzzle (w));
	return qbi::normalize (QV (OFS_RETURN) - E (w)->origin);
}

// vr_throwpoint_test.qc:158
float VR_TP_Frac (float x)
{
	const FnFrame frame (fnum::VR_TP_Frac);
	return x - qbi::floor (x);
}

// vr_throwpoint_test.qc:163
void VR_TP_Throw (Ent self)
{
	QCPP_FN (VR_TP_Throw);
	float j, j2, j4;
	glm::vec3 v0;
	int p = self.ofs ();
	float i = G->vr_tp_i;
	float set = qc::VR_TP_Set (i);
	bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * G->vr_tp_yaw);
	glm::vec3 go = qbi::normalize (G->v_forward + glm::vec3 (0.0f, 0.0f, 0.150000006f));
	glm::vec3 side = G->v_right;
	float t0 = (side.y * go.z) - (side.z * go.y);
	float t1 = (side.z * go.x) - (side.x * go.z);
	float t8 = (side.x * go.y) - (side.y * go.x);
	v0.x = t0;
	v0.y = t1;
	v0.z = t8;
	glm::vec3 up = qbi::normalize (v0);
	float u = qc::VR_TP_Frac (i * 0.618030012f);
	float turnAbout = u * 360.0f;
	glm::vec3 k = (side * qbi::cos (turnAbout * 0.0174532905f)) + (up * qbi::sin (turnAbout * 0.0174532905f));
	float offDeg = 0.0f;
	float rate = 0.0f;
	float speed = qk::VR_TP_SPEED;
	switch (qcpp_case (set))
	{
		case 0:
			offDeg = 10.0f + (30.0f * qc::VR_TP_Frac (i * 0.381965995f));
			rate = 1.0f + (4.0f * qc::VR_TP_Frac (i * 0.754800022f));
			break;
		case 1:
			j = i - qk::VR_TP_GOOD;
			k = qbi::normalize (side + (up * (0.300000012f * (qc::VR_TP_Frac (j * 0.618030012f) - 0.5f))));
			offDeg = 100.0f + (50.0f * qc::VR_TP_Frac (j * 0.381965995f));
			rate = 8.0f + (8.0f * qc::VR_TP_Frac (j * 0.754800022f));
			speed = 10.0f + (5.0f * qc::VR_TP_Frac (j * 0.569800019f));
			break;
		case 2:
			j2 = (i - qk::VR_TP_GOOD) - qk::VR_TP_VR;
			offDeg = 360.0f * qc::VR_TP_Frac (j2 * 0.381965995f);
			rate = 19.0f + j2;
			break;
		case 4:
			j4 = (((i - qk::VR_TP_GOOD) - qk::VR_TP_VR) - qk::VR_TP_SPUN) - qk::VR_TP_AXES;
			k = qbi::normalize (side + (up * (0.600000024f * (qc::VR_TP_Frac (j4 * 0.618030012f) - 0.5f))));
			offDeg = 60.0f + (110.0f * qc::VR_TP_Frac (qbi::floor (j4 / 2.0f) * 0.381965995f));
			rate = 14.0f + (6.0f * qc::VR_TP_Frac (qbi::floor (j4 / 2.0f) * 0.754800022f));
			speed = 12.0f + (8.0f * qc::VR_TP_Frac (qbi::floor (j4 / 2.0f) * 0.569800019f));
			if (!QI ((float)((int)i & (int)1.0f)))
			{
				rate = qbi::min_ (rate, 12.5f);
				speed = 10.0f + (2.0f * qc::VR_TP_Frac (qbi::floor (j4 / 2.0f) * 0.569800019f));
			}
			break;
		default:
			rate = 10.0f + (2.0f * (((i - qk::VR_TP_GOOD) - qk::VR_TP_VR) - qk::VR_TP_SPUN));
			break;
	}
	G->vr_tp_from = (E (p)->origin + glm::vec3 (0.0f, 0.0f, 64.0f)) + (go * 40.0f);
	G->vr_tp_ang1 = -1.0f;
	if (set != 3.0f)
	{
		G->vr_et_flags = (float)((int)i & (int)1.0f) != 0.0f ? qc::VR_ADMelee_Flags (qk::VR_SWORDKIND_DAGGER) : 0.0f;
		QSETV (OFS_RETURN, qc::VR_AxeStick_Turn (go, k, offDeg));
		G->vr_et_w = qc::VR_ET_ThrowSword (self, WID_SWORD, G->vr_tp_from, go, QV (OFS_RETURN), 0.0f);
		G->vr_et_flags = 0.0f;
		glm::vec3 line = qc::VR_TP_Line (G->vr_et_w);
		glm::vec3 across = qbi::normalize (k - (line * qdot (k, line)));
		float towards = (set == 1.0f) ||
		                (set == 4.0f &&
		                 qc::VR_TP_Frac (
		                     qbi::floor (((((i - qk::VR_TP_GOOD) - qk::VR_TP_VR) - qk::VR_TP_SPUN) - qk::VR_TP_AXES) / 2.0f) *
		                     0.289999992f) < 0.75f);
		G->vr_et_w.set (&qfields::vr_spin, across * (towards != 0.0f ? 0.0f - rate : rate));
		if ((set == 1.0f) || (set == 4.0f))
		{
			// (a little roll)
			v0 = E (G->vr_et_w)->vr_spin;
			t0 = qc::VR_TP_Frac (i * 0.289999992f) * 2.0f;
			G->vr_et_w.set (&qfields::vr_spin, v0 + (line * (t0 - 1.0f)));
		}
	}
	else
	{
		G->vr_et_w = qc::VR_ET_ThrowAxe (self, G->vr_tp_from, go, 0.0f);
		G->vr_et_w.set (&qfields::vr_spin, side * rate);
	}
	t0 = speed * qc::VRMetersToUnits ();
	G->vr_et_w.set (&qfields::velocity, go * t0);
}

// vr_throwpoint_test.qc:244
void VR_TP_Frame ()
{
	QCPP_FN (VR_TP_Frame);
	float t0, t5;
	int p = G->self.ofs ();
	float t = G->time - G->vr_et_t0;
	// float total = VR_TP_GOOD + VR_TP_VR + VR_TP_SPUN + VR_TP_AXES + VR_TP_ANY;
	float total = 50.0f;
	if (G->vr_et_s >= 10.0f)
	{
		// (then the thrown blades' blows: vr_throwdmg_test.qc)
		qc::VR_TD_Frame ();
		return;
	}
	if (G->vr_et_s == 0.0f)
	{
		bi::setorigin (Ent (p), G->vr_eh_home);
		Ent (p).set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
		qc::VR_ET_To (1.0f);
		return;
	}
	// (its tune taken)
	float t1 = t > 0.0500000007f;
	if ((G->vr_et_s == 1.0f) && t1)
	{
		qc::VR_TP_Throw (game::self ());
		qc::VR_ET_To (2.0f);
		return;
	}
	if (G->vr_et_s == 2.0f)
	{
		int w = G->vr_et_w.ofs ();
		float far_ = qbi::vlen (E (w)->origin - G->vr_tp_from);
		float t90 = qc::VRMetersToUnits ();
		float out = far_ >= (qk::VR_TP_DIST2 * t90);
		// float touched = ((w.throwhit == QVR_THROWHIT_HIT) || (vlen(w.velocity) < 0.5 * VR_TP_SPEED * VRMetersToUnits()));
		t0 = E (w)->throwhit == qk::QVR_THROWHIT_HIT;
		if (!QI (t0))
		{
			t1 = qbi::vlen (E (w)->velocity);
			t5 = 5.0f * qc::VRMetersToUnits ();
			t1 = t1 < t5;
		}
		float touched = t0 || t1;
		t0 = G->vr_tp_ang1 < 0.0f;
		if (QI (t0))
		{
			float t91 = qc::VRMetersToUnits ();
			t1 = far_ >= (qk::VR_TP_DIST * t91);
		}
		if (t0 && t1)
		{
			QSETV (OFS_RETURN, qc::VR_TP_Line (Ent (w)));
			glm::vec3 v0 = QV (OFS_RETURN);
			QSETV (OFS_RETURN, qbi::normalize (E (w)->velocity));
			G->vr_tp_ang1 = qc::VR_TP_Angle (v0, QV (OFS_RETURN));
		}
		if (!((out || touched) || (t > 2.0f)))
		{
			return;
		}
		float set = qc::VR_TP_Set (G->vr_tp_i);
		glm::vec3 line = qc::VR_TP_Line (Ent (w));
		QSETV (OFS_RETURN, qbi::normalize (E (w)->velocity));
		float ang = qc::VR_TP_Angle (line, QV (OFS_RETURN));
		if ((!out) || (G->vr_tp_ang1 < 0.0f))
		{
			G->vr_tp_early = G->vr_tp_early + 1.0f;
		}
		float slot = (set * 3.0f) + G->vr_tp_on;
		if (qbi::cvar_hget (G->cvarh_developer) != 0.0f)
		{
			bi::dprint (
			    bi::sprintf (QS ("gibthrow: throw %g (set %g, pass %g): %.1f degrees off its flight at 3 m, %.1f at 5 m"),
			                 G->vr_tp_i,
			                 set,
			                 G->vr_tp_on,
			                 G->vr_tp_ang1,
			                 ang));
			bi::dprint (bi::sprintf (QS (" %s (%.0f u out, %.0f u up, %.2f s)\n"),
			                         out != 0.0f ? QS ("in the air").id () : QS ("(touched first)").id (),
			                         far_,
			                         E (w)->origin.z - G->vr_tp_from.z,
			                         t));
		}
		// (point first at both)
		ang = qbi::max_ (ang, G->vr_tp_ang1);
		if (ang <= qbi::cvar_hget (G->cvarh_vr_embed_sword_angle))
		{
			t0 = game::at (G->vr_tp_hit, slot) + 1.0f;
			game::ref (G->vr_tp_hit, slot) = t0;
			if (set == 4.0f)
			{
				t0 = ((float)((int)G->vr_tp_i & (int)1.0f) * 3.0f) + G->vr_tp_on;
				t1 = game::at (G->vr_tp_anyb, ((float)((int)G->vr_tp_i & (int)1.0f) * 3.0f) + G->vr_tp_on) + 1.0f;
				game::ref (G->vr_tp_anyb, t0) = t1;
			}
			if ((set == 2.0f) && !(float)((int)G->vr_tp_i & (int)1.0f))
			{
				t0 = game::at (G->vr_tp_spunsw, G->vr_tp_on) + 1.0f;
				game::ref (G->vr_tp_spunsw, G->vr_tp_on) = t0;
			}
		}
		t0 = game::at (G->vr_tp_angsum, slot) + ang;
		game::ref (G->vr_tp_angsum, slot) = t0;
		glm::vec3 sp = E (w)->vr_spin;
		if (set == 2.0f)
		{
			F (OFS_RETURN) = game::at (G->vr_tp_tumble, G->vr_tp_on);
			QSETV (OFS_PARM0, sp - (line * qdot (sp, line)));
			t0 = F (OFS_RETURN);
			QCPP_BUILTIN (319097, 1, 11); // vlen
			game::ref (G->vr_tp_tumble, G->vr_tp_on) = t0 + F (OFS_RETURN);
			if (!QI ((float)((int)G->vr_tp_i & (int)1.0f)))
			{
				F (OFS_RETURN) = game::at (G->vr_tp_tumblesw, G->vr_tp_on);
				QSETV (OFS_PARM0, sp - (line * qdot (sp, line)));
				t0 = F (OFS_RETURN);
				QCPP_BUILTIN (319110, 1, 11); // vlen
				game::ref (G->vr_tp_tumblesw, G->vr_tp_on) = t0 + F (OFS_RETURN);
			}
		}
		else if (set == 3.0f)
		{
			t0 = 3.0f + G->vr_tp_on;
			t1 = game::at (G->vr_tp_tumble, 3.0f + G->vr_tp_on);
			t1 = t1 + qbi::vlen (sp);
			game::ref (G->vr_tp_tumble, t0) = t1;
			game::ref (G->vr_tp_axeang,
			           ((((G->vr_tp_i - qk::VR_TP_GOOD) - qk::VR_TP_VR) - qk::VR_TP_SPUN) * 3.0f) +
			               G->vr_tp_on) = (line.x + (line.y * 10.0f)) + (line.z * 100.0f);
		}
		bi::remove (Ent (w));
		G->vr_et_w = G->world;
		G->vr_tp_i = G->vr_tp_i + 1.0f;
		if (G->vr_tp_i >= total)
		{
			G->vr_tp_i = 0.0f;
			G->vr_tp_on = G->vr_tp_on + 1.0f;
			if (G->vr_tp_on < qk::VR_TP_PASSES)
			{
				qc::VR_TP_Tune (G->vr_tp_on);
			}
		}
		qc::VR_ET_To (G->vr_tp_on >= qk::VR_TP_PASSES ? 3.0f : 0.0f);
		return;
	}
	if (G->vr_et_s == 3.0f)
	{
		qc::VR_TP_Tune (1.0f);
		float a = qbi::cvar_hget (G->cvarh_vr_embed_sword_angle);
		float s = 0.0f;
		while (frame.turn () && (s < 3.0f))
		{
			float n = qc::VR_TP_Count (s);
			int ternary_77520 = s == 0.0f ? QS ("good").id () : (s == 1.0f ? QS ("vr").id () : QS ("spun").id ());
			float t92 = game::at (G->vr_tp_hit, s * 3.0f);
			F (OFS_PARM0) = (s * 3.0f) + 1.0f;
			t0 = t92;
			float t93 = game::at (G->vr_tp_hit, F (OFS_PARM0));
			F (OFS_PARM0) = (s * 3.0f) + 2.0f;
			t1 = t93;
			F (OFS_RETURN) = game::at (G->vr_tp_hit, F (OFS_PARM0));
			qc::VR_Test_Print (game::Str (QI (
			    bi::sprintf (QS ("%s: %s throws point first (within %g degrees at 3 and 5 m): off %g, on %g, extreme %g of %g"),
			                 G->vr_test_tag,
			                 ternary_77520,
			                 a,
			                 t0,
			                 t1,
			                 F (OFS_RETURN),
			                 n)
			        .bits ())));
			t0 = game::at (G->vr_tp_angsum, s * 3.0f) / n;
			t1 = game::at (G->vr_tp_angsum, (s * 3.0f) + 1.0f) / n;
			t5 = game::at (G->vr_tp_angsum, (s * 3.0f) + 2.0f) / n;
			qc::VR_Test_Print (
			    game::Str (QI (bi::sprintf (QS (" (mean %.0f, %.0f, %.0f degrees off)\n"), t0, t1, t5).bits ())));
			s = s + 1.0f;
		}
		qc::VR_Test_Print (game::Str (
		    QI (bi::sprintf (QS ("%s: spun throws' tumble across the blade %.1f, %.1f, %.1f rad/s"),
		                     G->vr_test_tag,
		                     G->vr_tp_tumble[0] / qk::VR_TP_SPUN,
		                     G->vr_tp_tumble[1] / qk::VR_TP_SPUN,
		                     G->vr_tp_tumble[2] / qk::VR_TP_SPUN)
		            .bits ())));
		qc::VR_Test_Print (game::Str (
		    QI (bi::sprintf (QS ("; axes' spin %.2f, %.2f, %.2f rad/s; %g touched first\n"),
		                     G->vr_tp_tumble[3] / qk::VR_TP_AXES,
		                     G->vr_tp_tumble[4] / 4.0f,
		                     G->vr_tp_tumble[5] / qk::VR_TP_AXES,
		                     G->vr_tp_early)
		            .bits ())));
		t0 = G->vr_tp_early == 0.0f;
		bi::sprintf (QS ("every throw read in the air at %g m (%g touched something first)"), qk::VR_TP_DIST2, G->vr_tp_early);
		qc::VR_Test_Check (t0, game::Str (QI (F (OFS_RETURN))));
		// VR_Test_Check(vr_tp_hit[1] >= vr_tp_hit[0] + 3, sprintf("good throws settle point first more often (%g of %g, %g without)", vr_tp_hit[1], VR_TP_GOOD, vr_tp_hit[
		t0 = G->vr_tp_hit[1] >= (G->vr_tp_hit[0] + 3.0f);
		bi::sprintf (QS ("good throws settle point first more often (%g of %g, %g without)"),
		             G->vr_tp_hit[1],
		             qk::VR_TP_GOOD,
		             G->vr_tp_hit[0]);
		qc::VR_Test_Check (t0, game::Str (QI (F (OFS_RETURN))));
		// VR_Test_Check(vr_tp_hit[4] >= 9 && vr_tp_hit[4] >= vr_tp_hit[3] + 4, sprintf("VR-style overhand throws: most point first (%g of %g, %g without)", vr_tp_hit[4],
		t0 = G->vr_tp_hit[4] >= 9.0f && G->vr_tp_hit[4] >= (G->vr_tp_hit[3] + 4.0f);
		bi::sprintf (QS ("VR-style overhand throws: most point first (%g of %g, %g without)"),
		             G->vr_tp_hit[4],
		             12.0f,
		             G->vr_tp_hit[3]);
		qc::VR_Test_Check (t0, game::Str (QI (F (OFS_RETURN))));
		// float spunSw = VR_TP_SPUN / 2;
		float spunSw = 3.0f;
		t0 = G->vr_tp_spunsw[1] <= (G->vr_tp_spunsw[0] + 1.0f) &&
		     G->vr_tp_tumblesw[1] >= (G->vr_tp_tumblesw[0] * 0.850000024f);
		bi::sprintf (QS ("spun sword throws stay a tumble (%g point first, %g without; tumble %.1f of %.1f rad/s)"),
		             G->vr_tp_spunsw[1],
		             G->vr_tp_spunsw[0],
		             G->vr_tp_tumblesw[1] / spunSw,
		             G->vr_tp_tumblesw[0] / spunSw);
		qc::VR_Test_Check (t0, game::Str (QI (F (OFS_RETURN))));
		// VR_Test_Check((vr_tp_hit[8] >= 4) && (vr_tp_hit[5] >= 11), sprintf("the extreme settings steady even spun throws (%g of %g) and the VR ones (%g of %g)", vr_tp_h
		t1 = G->vr_tp_hit[5] >= 11.0f;
		t0 = (G->vr_tp_hit[8] >= 4.0f) && t1;
		bi::sprintf (QS ("the extreme settings steady even spun throws (%g of %g) and the VR ones (%g of %g)"),
		             G->vr_tp_hit[8],
		             6.0f,
		             G->vr_tp_hit[5],
		             12.0f);
		qc::VR_Test_Check (t0, game::Str (QI (F (OFS_RETURN))));
		float same = 1.0f;
		float m = 0.0f;
		while (frame.turn () && (m < qk::VR_TP_AXES))
		{
			t0 = same != 0.0f;
			if (QI (t0))
			{
				float t94 = game::at (G->vr_tp_axeang, m * 3.0f);
				F (OFS_PARM0) = (m * 3.0f) + 1.0f;
				t0 = t94;
				F (OFS_RETURN) = game::at (G->vr_tp_axeang, F (OFS_PARM0));
				t0 = qbi::fabs (t0 - F (OFS_RETURN)) < 0.00100000005f;
			}
			t0 = same && t0;
			if (QI (t0))
			{
				float t95 = game::at (G->vr_tp_axeang, m * 3.0f);
				F (OFS_PARM0) = (m * 3.0f) + 2.0f;
				t1 = t95;
				F (OFS_RETURN) = game::at (G->vr_tp_axeang, F (OFS_PARM0));
				t1 = qbi::fabs (t1 - F (OFS_RETURN)) < 0.00100000005f;
			}
			same = t0 && t1;
			m = m + 1.0f;
		}
		t0 = same && (qbi::fabs (G->vr_tp_tumble[3] - G->vr_tp_tumble[4]) < 0.00100000005f) &&
		     (qbi::fabs (G->vr_tp_tumble[3] - G->vr_tp_tumble[5]) < 0.00100000005f);
		// sprintf("axes fly the same in every pass (spin %.3f, %.3f, %.3f rad/s)", vr_tp_tumble[3] / VR_TP_AXES, vr_tp_tumble[4] / VR_TP_AXES, vr_tp_tumble[5] / VR_TP_AXE
		bi::sprintf (QS ("axes fly the same in every pass (spin %.3f, %.3f, %.3f rad/s)"),
		             G->vr_tp_tumble[3] / 4.0f,
		             G->vr_tp_tumble[4] / 4.0f,
		             G->vr_tp_tumble[5] / 4.0f);
		qc::VR_Test_Check (t0, game::Str (QI (F (OFS_RETURN))));
		// float half = VR_TP_ANY / 2;
		float half = 8.0f;
		qc::VR_Test_Print (game::Str (QI (
		    bi::sprintf (QS ("%s: any way throws point first: swords off %g, on %g, extreme %g of %g;"),
		                 G->vr_test_tag,
		                 G->vr_tp_anyb[0],
		                 G->vr_tp_anyb[1],
		                 G->vr_tp_anyb[2],
		                 half)
		        .bits ())));
		qc::VR_Test_Print (game::Str (QI (
		    bi::sprintf (QS (" daggers off %g, on %g, extreme %g of %g (mean %.0f degrees off, on)\n"),
		                 G->vr_tp_anyb[3],
		                 G->vr_tp_anyb[4],
		                 G->vr_tp_anyb[5],
		                 half,
		                 G->vr_tp_angsum[13] / qk::VR_TP_ANY)
		        .bits ())));
		t0 = (G->vr_tp_anyb[4] >= (half - 2.0f)) && (G->vr_tp_anyb[4] > G->vr_tp_anyb[3]);
		bi::sprintf (QS ("daggers let go any way settle point first in most throws (%g of %g; off %g; swords %g)"),
		             G->vr_tp_anyb[4],
		             half,
		             G->vr_tp_anyb[3],
		             G->vr_tp_anyb[1]);
		qc::VR_Test_Check (t0, game::Str (QI (F (OFS_RETURN))));
		// (the thrown blades' blows: vr_throwdmg_test.qc; it ends the test)
		qc::VR_TD_Start ();
	}
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).

#endif // QVR_TESTS
