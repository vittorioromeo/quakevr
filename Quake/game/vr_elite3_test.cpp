// vr_elite3_test.cpp -- the game code of QuakeC's vr_elite3_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "decls/vr.h"
#include "decls/combat.h"
#include "decls/vr_armedgrunt.h"
#include "gview/vr_elite3_test.h"
#include "game_fields.h"
#include "game_ent.h"

#ifdef QVR_TESTS

namespace
{
namespace g
{
constexpr int e3_ents = 40282;
constexpr int e3_done = 40268;
constexpr int e3_rose = 40272;
constexpr int e3_n = 40278;
constexpr int e3_sum = 40274;
constexpr int e3_risesum = 40276;
constexpr int e3_took = 40270;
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
constexpr int VR_E3_Spawn = 21064;
constexpr int VR_E3_Clear = 21065;
constexpr int VR_E3_Thresholds = 21066;
constexpr int VR_E3_Watch = 21067;
constexpr int VR_E3_Begin = 21068;
constexpr int VR_E3_Over = 21069;
constexpr int VR_E3_Frame = 21070;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm bounds_check_failed_0_g_g {76598}; // "bounds check failed (0 <= %g < %g is false)\n"
constexpr game::StrImm bounds_check_failed_nl {76599}; // "bounds check failed\n"
constexpr game::StrImm elite {61605}; // "elite"
constexpr game::StrImm elite3_a_parry_s_1_s {73218}; // "elite3: a parry's 1 s stagger on the elite %.3f s (1 / vr..."
constexpr game::StrImm elite3_a_thrown_body_at_strike {73217}; // "elite3: a thrown body at strike %.2f (%.0f u/s): the ordi..."
constexpr game::StrImm elite3_an_ordinary_and_an_elite {73233}; // "elite3: an ordinary and an elite armed grunt: thresholds,..."
constexpr game::StrImm elite3_body {73216}; // "elite3_body"
constexpr game::StrImm elite3_case_g_trial_g_the {73234}; // "elite3: case %g trial %g: the %s one %s after %.2f s (get..."
constexpr game::StrImm elite3_case_g_trial_g_timed {73238}; // "elite3: case %g trial %g timed out"
constexpr game::StrImm elite3_its_get_up_to_standing {73232}; // "elite3: its get-up to standing: ordinary %.2f s, elite %...."
constexpr game::StrImm elite3_knockdown_chances_x_3f_1 {73214}; // "elite3: knockdown chances x%.3f (1 / vr_elite_steady %g)"
constexpr game::StrImm elite3_knocked_down_its_get_up {73231}; // "elite3: knocked down, its get-up due: ordinary %.2f s, el..."
constexpr game::StrImm elite3_stagger_to_back_on_its {73230}; // "elite3: stagger to back on its feet: ordinary %.2f s, eli..."
constexpr game::StrImm elite3_the_elite_is_one_g {73213}; // "elite3: the elite is one (%g), the other not (%g)"
constexpr game::StrImm elite3_time_down_x_3f_1 {73215}; // "elite3: time down x%.3f (1 / vr_elite_getup %g)"
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm fell {71866}; // "fell"
constexpr game::StrImm n0 {53525}; // "0"
constexpr game::StrImm ordinary {73235}; // "ordinary"
constexpr game::StrImm still_going {73236}; // "still going"
constexpr game::StrImm timed_out {61011}; // " (timed out)"
constexpr game::StrImm up {54791}; // "up"
constexpr game::StrImm vr_agrunt_test {51441}; // "vr_agrunt_test"
constexpr game::StrImm vr_knockdown_time_max {52599}; // "vr_knockdown_time_max"
constexpr game::StrImm vr_knockdown_time_min {52600}; // "vr_knockdown_time_min"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// vr_elite3_test.qc:26
void ArrayGet_e3_ents (float __indexg)
{
	QCPP_ENTERF (25075);
	// entity e3_ents[2];
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 1.0f)
		{
			QCPP_RETURNG (g::e3_ents);
			return;
		}
		if (__indexg < 2.0f)
		{
			QCPP_RETURNG (g::e3_ents + 1);
			return;
		}
	}
	bi::error (bi::sprintf (qstr::bounds_check_failed_0_g_g, __indexg, 2.0f));
	QCPP_RETURNG (g::e3_ents + 1);
	return;
}

// vr_elite3_test.qc:22
void ArrayGet_e3_done (float __indexg)
{
	QCPP_ENTERF (25076);
	// float e3_done[2];             // (ordinary, elite) this trial: 0 going, 1 recovered or standing, 2 fell
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 1.0f)
		{
			QCPP_RETURNG (g::e3_done);
			return;
		}
		if (__indexg < 2.0f)
		{
			QCPP_RETURNG (g::e3_done + 1);
			return;
		}
	}
	bi::error (bi::sprintf (qstr::bounds_check_failed_0_g_g, __indexg, 2.0f));
	QCPP_RETURNG (g::e3_done + 1);
	return;
}

// vr_elite3_test.qc:23
void ArrayGet_e3_rose (float __indexg)
{
	QCPP_ENTERF (25077);
	// float e3_took[2], e3_rose[2]; // this trial: s to its outcome, s to its get-up due
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 1.0f)
		{
			QCPP_RETURNG (g::e3_rose);
			return;
		}
		if (__indexg < 2.0f)
		{
			QCPP_RETURNG (g::e3_rose + 1);
			return;
		}
	}
	bi::error (bi::sprintf (qstr::bounds_check_failed_0_g_g, __indexg, 2.0f));
	QCPP_RETURNG (g::e3_rose + 1);
	return;
}

// vr_elite3_test.qc:23
void ArraySet_e3_rose (float indexs___, float value___)
{
	QCPP_ENTERF (25078);
	// float e3_took[2], e3_rose[2]; // this trial: s to its outcome, s to its get-up due
	if (!(indexs___ < 0.0f))
	{
		if (!(indexs___ >= 2.0f))
		{
			if (indexs___ < 1.0f)
			{
				G->e3_rose[0] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 2.0f)
			{
				G->e3_rose[1] = value___;
				QCPP_LEAVE ();
				return;
			}
		}
	}
	bi::error (qstr::bounds_check_failed_nl);
	QCPP_LEAVE ();
	return;
}

// vr_elite3_test.qc:22
void ArraySet_e3_done (float indexs___, float value___)
{
	QCPP_ENTERF (25079);
	// float e3_done[2];             // (ordinary, elite) this trial: 0 going, 1 recovered or standing, 2 fell
	if (!(indexs___ < 0.0f))
	{
		if (!(indexs___ >= 2.0f))
		{
			if (indexs___ < 1.0f)
			{
				G->e3_done[0] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 2.0f)
			{
				G->e3_done[1] = value___;
				QCPP_LEAVE ();
				return;
			}
		}
	}
	bi::error (qstr::bounds_check_failed_nl);
	QCPP_LEAVE ();
	return;
}

// vr_elite3_test.qc:23
void ArraySet_e3_took (float indexs___, float value___)
{
	QCPP_ENTERF (25080);
	// float e3_took[2], e3_rose[2]; // this trial: s to its outcome, s to its get-up due
	if (!(indexs___ < 0.0f))
	{
		if (!(indexs___ >= 2.0f))
		{
			if (indexs___ < 1.0f)
			{
				G->e3_took[0] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 2.0f)
			{
				G->e3_took[1] = value___;
				QCPP_LEAVE ();
				return;
			}
		}
	}
	bi::error (qstr::bounds_check_failed_nl);
	QCPP_LEAVE ();
	return;
}

// vr_elite3_test.qc:24
void ArrayGet_e3_n (float __indexg)
{
	QCPP_ENTERF (25081);
	// float e3_sum[2], e3_risesum[2], e3_n[2];
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 1.0f)
		{
			QCPP_RETURNG (g::e3_n);
			return;
		}
		if (__indexg < 2.0f)
		{
			QCPP_RETURNG (g::e3_n + 1);
			return;
		}
	}
	bi::error (bi::sprintf (qstr::bounds_check_failed_0_g_g, __indexg, 2.0f));
	QCPP_RETURNG (g::e3_n + 1);
	return;
}

// vr_elite3_test.qc:24
void ArrayGet_e3_sum (float __indexg)
{
	QCPP_ENTERF (25082);
	// float e3_sum[2], e3_risesum[2], e3_n[2];
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 1.0f)
		{
			QCPP_RETURNG (g::e3_sum);
			return;
		}
		if (__indexg < 2.0f)
		{
			QCPP_RETURNG (g::e3_sum + 1);
			return;
		}
	}
	bi::error (bi::sprintf (qstr::bounds_check_failed_0_g_g, __indexg, 2.0f));
	QCPP_RETURNG (g::e3_sum + 1);
	return;
}

// vr_elite3_test.qc:24
void ArraySet_e3_sum (float indexs___, float value___)
{
	QCPP_ENTERF (25083);
	// float e3_sum[2], e3_risesum[2], e3_n[2];
	if (!(indexs___ < 0.0f))
	{
		if (!(indexs___ >= 2.0f))
		{
			if (indexs___ < 1.0f)
			{
				G->e3_sum[0] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 2.0f)
			{
				G->e3_sum[1] = value___;
				QCPP_LEAVE ();
				return;
			}
		}
	}
	bi::error (qstr::bounds_check_failed_nl);
	QCPP_LEAVE ();
	return;
}

// vr_elite3_test.qc:24
void ArrayGet_e3_risesum (float __indexg)
{
	QCPP_ENTERF (25084);
	// float e3_sum[2], e3_risesum[2], e3_n[2];
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 1.0f)
		{
			QCPP_RETURNG (g::e3_risesum);
			return;
		}
		if (__indexg < 2.0f)
		{
			QCPP_RETURNG (g::e3_risesum + 1);
			return;
		}
	}
	bi::error (bi::sprintf (qstr::bounds_check_failed_0_g_g, __indexg, 2.0f));
	QCPP_RETURNG (g::e3_risesum + 1);
	return;
}

// vr_elite3_test.qc:24
void ArraySet_e3_risesum (float indexs___, float value___)
{
	QCPP_ENTERF (25085);
	// float e3_sum[2], e3_risesum[2], e3_n[2];
	if (!(indexs___ < 0.0f))
	{
		if (!(indexs___ >= 2.0f))
		{
			if (indexs___ < 1.0f)
			{
				G->e3_risesum[0] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 2.0f)
			{
				G->e3_risesum[1] = value___;
				QCPP_LEAVE ();
				return;
			}
		}
	}
	bi::error (qstr::bounds_check_failed_nl);
	QCPP_LEAVE ();
	return;
}

// vr_elite3_test.qc:23
void ArrayGet_e3_took (float __indexg)
{
	QCPP_ENTERF (25086);
	// float e3_took[2], e3_rose[2]; // this trial: s to its outcome, s to its get-up due
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 1.0f)
		{
			QCPP_RETURNG (g::e3_took);
			return;
		}
		if (__indexg < 2.0f)
		{
			QCPP_RETURNG (g::e3_took + 1);
			return;
		}
	}
	bi::error (bi::sprintf (qstr::bounds_check_failed_0_g_g, __indexg, 2.0f));
	QCPP_RETURNG (g::e3_took + 1);
	return;
}

// vr_elite3_test.qc:24
void ArraySet_e3_n (float indexs___, float value___)
{
	QCPP_ENTERF (25087);
	// float e3_sum[2], e3_risesum[2], e3_n[2];
	if (!(indexs___ < 0.0f))
	{
		if (!(indexs___ >= 2.0f))
		{
			if (indexs___ < 1.0f)
			{
				G->e3_n[0] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 2.0f)
			{
				G->e3_n[1] = value___;
				QCPP_LEAVE ();
				return;
			}
		}
	}
	bi::error (qstr::bounds_check_failed_nl);
	QCPP_LEAVE ();
	return;
}


// vr_elite3_test.qc:29
void VR_E3_Spawn ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_E3_Spawn);
	// vr_att_dist = 200;
	G->vr_att_dist = 200.0f;
	// e3_ents[0] = VR_ATT_Spawn(0, WID_SHOTGUN, -70, 0);
	G->e3_ents[0] = qc::VR_ATT_Spawn (0.0f, 4.0f, -70.0f, 0.0f).ofs ();
	// e3_ents[1] = VR_ATT_Spawn(0, WID_SHOTGUN, 70, VR_ATTR_ELITE);
	G->e3_ents[1] = qc::VR_ATT_Spawn (0.0f, 4.0f, 70.0f, G->VR_ATT_DAGGER_).ofs ();
	// vr_att_dist = 0;
	G->vr_att_dist = 0.0f;
	// e3_done[0] = e3_done[1] = 0;
	G->e3_done[1] = 0.0f;
	G->e3_done[0] = 0.0f;
	// e3_took[0] = e3_took[1] = e3_rose[0] = e3_rose[1] = 0;
	G->e3_rose[1] = 0.0f;
	G->e3_rose[0] = 0.0f;
	G->e3_took[1] = 0.0f;
	G->e3_took[0] = 0.0f;
	// };
}

// vr_elite3_test.qc:39
void VR_E3_Clear ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_E3_Clear);
	// VR_AGT_Remove(e3_ents[0]);
	qc::VR_AGT_Remove (Ent (G->e3_ents[0]));
	// VR_AGT_Remove(e3_ents[1]);
	qc::VR_AGT_Remove (Ent (G->e3_ents[1]));
	// e3_ents[0] = e3_ents[1] = world;
	G->e3_ents[1] = G->world.ofs ();
	G->e3_ents[0] = G->world.ofs ();
	// };
}

// vr_elite3_test.qc:47
void VR_E3_Thresholds ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_E3_Thresholds);
	float steady, getup, recover, tier, speed, elite, t0, t1, t2;
	int n, e, body;
	// entity n = e3_ents[0];
	n = G->e3_ents[0];
	// entity e = e3_ents[1];
	e = G->e3_ents[1];
	// float steady = cvar_hget(cvarh_vr_elite_steady);
	steady = qbi::cvar_hget (G->cvarh_vr_elite_steady);
	// float getup = cvar_hget(cvarh_vr_elite_getup);
	getup = qbi::cvar_hget (G->cvarh_vr_elite_getup);
	// float recover = cvar_hget(cvarh_vr_elite_recover);
	recover = qbi::cvar_hget (G->cvarh_vr_elite_recover);
	// VR_AGT_Check(sprintf("elite3: the elite is one (%g), the other not (%g)", VR_Attrs(e), VR_Attrs(n)),
	t0 = qc::VR_Attrs (Ent (e));
	F (OFS_RETURN) = qc::VR_Attrs (Ent (n));
	bi::sprintf (qstr::elite3_the_elite_is_one_g, t0, F (OFS_RETURN));
	// (VR_Attrs(e) & VR_ATTR_ELITE) && !VR_Attrs(n));
	t0 = F (OFS_RETURN);
	F (OFS_RETURN) = qc::VR_Attrs (Ent (e));
	t1 = (float)((int)F (OFS_RETURN) & (int)G->VR_ATT_DAGGER_);
	t2 = t1 != 0.0f;
	if (QI (t2))
	{
		t2 = !qc::VR_Attrs (Ent (n));
	}
	qc::VR_AGT_Check (Str (QI (t0)), float (t1 && t2));
	// VR_AGT_Check(sprintf("elite3: knockdown chances x%.3f (1 / vr_elite_steady %g)", VR_KD_Scale(e) / max(0.001, VR_KD_Scale(n)),
	t0 = qc::VR_KD_Scale (Ent (e));
	F (OFS_RETURN) = qc::VR_KD_Scale (Ent (n));
	t0 = t0 / qbi::max_ (0.00100000005f, F (OFS_RETURN));
	// steady), VR_ATT_Near(VR_KD_Scale(e) * steady, VR_KD_Scale(n)));
	bi::sprintf (qstr::elite3_knockdown_chances_x_3f_1, t0, steady);
	t0 = F (OFS_RETURN);
	t1 = qc::VR_KD_Scale (Ent (e)) * steady;
	F (OFS_RETURN) = qc::VR_KD_Scale (Ent (n));
	F (OFS_RETURN) = qc::VR_ATT_Near (t1, F (OFS_RETURN));
	qc::VR_AGT_Check (Str (QI (t0)), F (OFS_RETURN));
	// VR_AGT_Check(sprintf("elite3: time down x%.3f (1 / vr_elite_getup %g)", VR_KD_DownScale(e) / VR_KD_DownScale(n), getup),
	F (OFS_RETURN) = qc::VR_KD_DownScale (Ent (e));
	t0 = F (OFS_RETURN);
	t0 = t0 / qc::VR_KD_DownScale (Ent (n));
	bi::sprintf (qstr::elite3_time_down_x_3f_1, t0, getup);
	// VR_ATT_Near(VR_KD_DownScale(e) * getup, VR_KD_DownScale(n)));
	t0 = F (OFS_RETURN);
	t1 = qc::VR_KD_DownScale (Ent (e)) * getup;
	F (OFS_RETURN) = qc::VR_KD_DownScale (Ent (n));
	F (OFS_RETURN) = qc::VR_ATT_Near (t1, F (OFS_RETURN));
	qc::VR_AGT_Check (Str (QI (t0)), F (OFS_RETURN));
	// entity body = spawn();
	body = bi::spawn ().ofs ();
	// body.classname = "elite3_body";
	Ent (body).set (&qfields::classname, qstr::elite3_body);
	// setorigin(body, n.origin + '0 0 40');
	bi::setorigin (Ent (body), E (n)->origin + glm::vec3 (0.0f, 0.0f, 40.0f));
	// VR_KdTrig_Class(n, 80);
	qc::VR_KdTrig_Class (Ent (n), 80.0f);
	// float tier = cvar_hget(cvarh_vr_ragknock_stagger) * 1.15;
	tier = qbi::cvar_hget (G->cvarh_vr_ragknock_stagger) * 1.14999998f;
	// float speed = tier * vr_kdt_tweight * max(1, cvar_hget(cvarh_vr_kdtrig_thrown_speed)) / 80;
	t0 = tier * G->vr_kdt_tweight;
	t0 = t0 * qbi::max_ (1.0f, qbi::cvar_hget (G->cvarh_vr_kdtrig_thrown_speed));
	speed = t0 / 80.0f;
	// makevectors('0 1 0' * vr_agt_player.angles_y);
	bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (G->vr_agt_player)->angles.y);
	// n.vr_kdt_bump = e.vr_kdt_bump = 0;
	Ent (e).set (&qfields::vr_kdt_bump, 0.0f);
	Ent (n).set (&qfields::vr_kdt_bump, 0.0f);
	// VR_KdTrig_BodyHit(n, body, 80, v_forward * speed);
	qc::VR_KdTrig_BodyHit (Ent (n), Ent (body), 80.0f, G->v_forward * speed);
	// setorigin(body, e.origin + '0 0 40');
	bi::setorigin (Ent (body), E (e)->origin + glm::vec3 (0.0f, 0.0f, 40.0f));
	// VR_KdTrig_BodyHit(e, body, 80, v_forward * speed);
	qc::VR_KdTrig_BodyHit (Ent (e), Ent (body), 80.0f, G->v_forward * speed);
	// remove(body);
	bi::remove (Ent (body));
	// tier, speed, n.vr_kdt_bump, e.vr_kdt_bump), n.vr_kdt_bump >= 1 && e.vr_kdt_bump == 0);
	bi::sprintf (qstr::elite3_a_thrown_body_at_strike, tier, speed, E (n)->vr_kdt_bump, E (e)->vr_kdt_bump);
	t0 = E (n)->vr_kdt_bump >= 1.0f;
	t1 = F (OFS_RETURN);
	if (QI (t0))
	{
		t2 = E (e)->vr_kdt_bump == 0.0f;
	}
	qc::VR_AGT_Check (Str (QI (t1)), float (t0 && t2));
	// vr_parry_noragdoll = 1;
	G->vr_parry_noragdoll = 1.0f;
	// VR_Parry_InterruptFor(e, vr_agt_player, 1);
	qc::VR_Parry_InterruptFor (Ent (e), G->vr_agt_player, 1.0f);
	// float elite = vr_parry_last_stagger;
	elite = G->vr_parry_last_stagger;
	// vr_parry_noragdoll = 0;
	G->vr_parry_noragdoll = 0.0f;
	// VR_AGT_Check(sprintf("elite3: a parry's 1 s stagger on the elite %.3f s (1 / vr_elite_recover %g)", elite, recover),
	bi::sprintf (qstr::elite3_a_parry_s_1_s, elite, recover);
	// VR_ATT_Near(elite * recover, 1));
	t0 = F (OFS_RETURN);
	qc::VR_AGT_Check (Str (QI (t0)), qc::VR_ATT_Near (elite * recover, 1.0f));
	// };
}

// vr_elite3_test.qc:85
void VR_E3_Watch (float i)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_E3_Watch);
	float t0, t1;
	int g_;
	// entity g = e3_ents[i];
	g_ = (qc::ArrayGet_e3_ents (i), I (OFS_RETURN));
	// if(e3_done[i] || g == world)
	t0 = (qc::ArrayGet_e3_done (i), F (OFS_RETURN));
	if (t0 || (g_ == G->world.ofs ()))
	{
		// return;
		return;
	}
	// if(e3_case == 2 && g.vr_kd_rise && !e3_rose[i])
	t1 = E (g_)->vr_kd_rise;
	if (((G->e3_case == 2.0f) && t1) && !(qc::ArrayGet_e3_rose (i), F (OFS_RETURN)))
	{
		// e3_rose[i] = time - e3_t0;
		qc::ArraySet_e3_rose (i, G->time - G->e3_t0);
	}
	// if(g.health <= 0)
	if (E (g_)->health <= 0.0f)
	{
		// e3_done[i] = 2;
		qc::ArraySet_e3_done (i, 2.0f);
		// else if(!g.vr_knockdown)
	}
	else if (!QI (E (g_)->vr_knockdown))
	{
		// e3_done[i] = 1; // (back on its feet: VR_Knockdown_Afoot)
		qc::ArraySet_e3_done (i, 1.0f);
		// else if(e3_case == 1 && !g.vr_kd_stagger)
	}
	else
	{
		if (G->e3_case == 1.0f && !E (g_)->vr_kd_stagger)
		{
			// e3_done[i] = 2; // (its stagger over, still down: it fell instead)
			qc::ArraySet_e3_done (i, 2.0f);
		}
		// e3_took[i] = time - e3_t0;
	}
	qc::ArraySet_e3_took (i, G->time - G->e3_t0);
	// };
}

// vr_elite3_test.qc:111
void VR_E3_Begin ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_E3_Begin);
	float t1 = F (87717); // (read before written on a path: the VM's slot)
	float i, t0;
	int g_;
	// makevectors('0 1 0' * vr_agt_player.angles_y);
	bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (G->vr_agt_player)->angles.y);
	// e3_t0 = time;
	G->e3_t0 = G->time;
	// for(i = 0; i < 2; i++)
	i = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(i < 2.0f))
			break;
		// entity g = e3_ents[i];
		g_ = (qc::ArrayGet_e3_ents (i), I (OFS_RETURN));
		// if(e3_case == 1)
		if (G->e3_case == 1.0f)
		{
			// Compare stagger recovery on both subjects below the threshold for a full fall.
			Ent (g_).set (&qfields::velocity, (G->v_forward * 160.0f) + glm::vec3 (0.0f, 0.0f, 32.0f));
			// if(!VR_Knockdown_Stagger(g, v_forward, 1, 1) || !g.vr_kd_stagger)
			t0 = !qc::VR_Knockdown_Stagger (Ent (g_), G->v_forward, 1.0f, 1.0f);
			if (!QI (t0))
			{
				t1 = !E (g_)->vr_kd_stagger;
			}
			if (t0 || t1)
			{
				// e3_done[i] = 2;
				qc::ArraySet_e3_done (i, 2.0f);
			}
			// else if(!VR_Knockdown_Start(g))
		}
		else
		{
			t0 = qc::VR_Knockdown_Start (Ent (g_));
			if (!QI (t0))
			{
				// e3_done[i] = 2;
				qc::ArraySet_e3_done (i, 2.0f);
			}
			// }
		}
		i = i + 1.0f;
	}
	// };
}

// vr_elite3_test.qc:134
void VR_E3_Over ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_E3_Over);
	float i, want, ternary, rise0, rise1, ternary_77504, ternary_77505, t0, t1, t2;
	// for(i = 0; i < 2; i++)
	i = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(i < 2.0f))
			break;
		// if(e3_n[i] > 0)
		t0 = (qc::ArrayGet_e3_n (i), F (OFS_RETURN)) > 0.0f;
		if (QI (t0))
		{
			// e3_sum[i] = e3_sum[i] / e3_n[i];
			qc::ArrayGet_e3_sum (i);
			t0 = F (OFS_RETURN);
			t0 = t0 / (qc::ArrayGet_e3_n (i), F (OFS_RETURN));
			qc::ArraySet_e3_sum (i, t0);
			// e3_risesum[i] = e3_risesum[i] / e3_n[i];
			qc::ArrayGet_e3_risesum (i);
			t0 = F (OFS_RETURN);
			t0 = t0 / (qc::ArrayGet_e3_n (i), F (OFS_RETURN));
			qc::ArraySet_e3_risesum (i, t0);
		}
		// }
		i = i + 1.0f;
	}
	// float want = 1 / cvar_hget(cvarh_vr_elite_recover);
	want = 1.0f / qbi::cvar_hget (G->cvarh_vr_elite_recover);
	// if(e3_case == 1)
	if (G->e3_case == 1.0f)
	{
		// "%g and %g of %g recovered", e3_sum[0], e3_sum[1], e3_sum[0] > 0 ? e3_sum[1] / e3_sum[0] : 0, want, e3_n[0], e3_n[1],
		if (G->e3_sum[0] > 0.0f)
		{
			ternary = G->e3_sum[1] / G->e3_sum[0];
		}
		else
		{
			ternary = 0.0f;
			// E3_TRIALS), e3_n[0] == E3_TRIALS && e3_n[1] == E3_TRIALS && e3_sum[1] < e3_sum[0] * E3_STAGGER_MOST);
		}
		bi::sprintf (qstr::elite3_stagger_to_back_on_its,
		             G->e3_sum[0],
		             G->e3_sum[1],
		             ternary,
		             want,
		             G->e3_n[0],
		             G->e3_n[1],
		             G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		t1 = F (OFS_RETURN);
		t2 = G->e3_n[1] == G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
		t0 = (G->e3_n[0] == G->QVR_HS_LEFT_SHOULDER_HOLSTER_) && t2;
		if (QI (t0))
		{
			t2 = G->e3_sum[1] < (G->e3_sum[0] * G->VR_AGP_SAW_REACH_R_);
		}
		qc::VR_AGT_Check (Str (QI (t1)), float (t0 && t2));
		// return;
		return;
	}
	// want = 1 / cvar_hget(cvarh_vr_elite_getup);
	want = 1.0f / qbi::cvar_hget (G->cvarh_vr_elite_getup);
	// float rise0 = e3_sum[0] - e3_risesum[0];
	rise0 = G->e3_sum[0] - G->e3_risesum[0];
	// float rise1 = e3_sum[1] - e3_risesum[1];
	rise1 = G->e3_sum[1] - G->e3_risesum[1];
	// e3_risesum[0], e3_risesum[1], e3_risesum[0] > 0 ? e3_risesum[1] / e3_risesum[0] : 0, want),
	if (G->e3_risesum[0] > 0.0f)
	{
		ternary_77504 = G->e3_risesum[1] / G->e3_risesum[0];
	}
	else
	{
		ternary_77504 = 0.0f;
	}
	bi::sprintf (qstr::elite3_knocked_down_its_get_up, G->e3_risesum[0], G->e3_risesum[1], ternary_77504, want);
	// e3_n[0] == E3_TRIALS && e3_n[1] == E3_TRIALS && fabs(e3_risesum[1] - e3_risesum[0] * want) < 0.12);
	t1 = F (OFS_RETURN);
	t2 = G->e3_n[1] == G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
	t0 = (G->e3_n[0] == G->QVR_HS_LEFT_SHOULDER_HOLSTER_) && t2;
	if (QI (t0))
	{
		t2 = qbi::fabs (G->e3_risesum[1] - (G->e3_risesum[0] * want)) < 0.119999997f;
	}
	qc::VR_AGT_Check (Str (QI (t1)), float (t0 && t2));
	// rise0, rise1, rise0 > 0 ? rise1 / rise0 : 0, e3_sum[1], e3_sum[0]), rise1 > 0 && rise1 < rise0 * 0.92 && e3_sum[1] < e3_sum[0]);
	if (rise0 > 0.0f)
	{
		ternary_77505 = rise1 / rise0;
	}
	else
	{
		ternary_77505 = 0.0f;
	}
	bi::sprintf (qstr::elite3_its_get_up_to_standing, rise0, rise1, ternary_77505, G->e3_sum[1], G->e3_sum[0]);
	t0 = rise1 > 0.0f;
	t1 = F (OFS_RETURN);
	if (QI (t0))
	{
		t2 = rise1 < (rise0 * 0.920000017f);
	}
	t0 = t0 && t2;
	qc::VR_AGT_Check (Str (QI (t1)), float (t0 && (G->e3_sum[1] < G->e3_sum[0])));
	// };
}

// vr_elite3_test.qc:163
void VR_E3_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_E3_Frame);
	float i, timedOut, t0, t2;
	int ternary, ternary_77502, ternary_77503, ternary_77504;
	// if(e3_frames == 0 && e3_case == 0)
	if ((G->e3_frames == 0.0f) && (G->e3_case == 0.0f))
	{
		// VR_AGT_Print("elite3: an ordinary and an elite armed grunt: thresholds, staggers, get-ups");
		qc::VR_AGT_Print (qstr::elite3_an_ordinary_and_an_elite);
		// e3_keep_min = cvar_hget(cvarh_vr_knockdown_time_min);
		G->e3_keep_min = qbi::cvar_hget (G->cvarh_vr_knockdown_time_min);
		// e3_keep_max = cvar_hget(cvarh_vr_knockdown_time_max);
		G->e3_keep_max = qbi::cvar_hget (G->cvarh_vr_knockdown_time_max);
		// e3_trial = 0;
		G->e3_trial = 0.0f;
		// e3_sum[0] = e3_sum[1] = e3_risesum[0] = e3_risesum[1] = e3_n[0] = e3_n[1] = 0;
		G->e3_n[1] = 0.0f;
		G->e3_n[0] = 0.0f;
		G->e3_risesum[1] = 0.0f;
		G->e3_risesum[0] = 0.0f;
		G->e3_sum[1] = 0.0f;
		G->e3_sum[0] = 0.0f;
	}
	// e3_frames = e3_frames + 1;
	G->e3_frames = G->e3_frames + 1.0f;
	// if(e3_frames == 1)
	if (G->e3_frames == 1.0f)
	{
		// VR_E3_Spawn();
		qc::VR_E3_Spawn ();
		// return;
		return;
	}
	// if(e3_case == 0)
	if (G->e3_case == 0.0f)
	{
		// if(e3_frames == 3)
		if (G->e3_frames == 3.0f)
		{
			// VR_E3_Thresholds();
			qc::VR_E3_Thresholds ();
			// VR_E3_Clear();
			qc::VR_E3_Clear ();
			// e3_case = 1;
			G->e3_case = 1.0f;
			// e3_frames = 0;
			G->e3_frames = 0.0f;
		}
		// return;
		return;
	}
	// if(e3_frames == 3)
	if (G->e3_frames == 3.0f)
	{
		// if(e3_case == 2)
		if (G->e3_case == 2.0f)
		{
			// cvar_set("vr_knockdown_time_min", ftos(E3_DOWN));
			bi::cvar_set (qstr::vr_knockdown_time_min, Str (QI (bi::ftos (G->VR_MELEE_GUN_LAND_).bits ())));
			// cvar_set("vr_knockdown_time_max", ftos(E3_DOWN));
			bi::cvar_set (qstr::vr_knockdown_time_max, Str (QI (bi::ftos (G->VR_MELEE_GUN_LAND_).bits ())));
		}
		// VR_E3_Begin();
		qc::VR_E3_Begin ();
		// return;
		return;
	}
	// if(e3_frames < 3)
	if (G->e3_frames < 3.0f)
	{
		// return;
		return;
	}
	// VR_E3_Watch(0);
	qc::VR_E3_Watch (0.0f);
	// VR_E3_Watch(1);
	qc::VR_E3_Watch (1.0f);
	// float timedOut = time - e3_t0 > E3_GIVEUP;
	timedOut = (G->time - G->e3_t0) > G->IID_EMPATHY_SHIELDS_;
	// if(!(e3_done[0] && e3_done[1]) && !timedOut)
	if ((!(G->e3_done[0] && G->e3_done[1])) && (!timedOut))
	{
		// return;
		return;
	}
	// for(i = 0; i < 2; i++)
	i = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(i < 2.0f))
			break;
		// i ? "elite" : "ordinary", e3_done[i] == 1 ? "up" : e3_done[i] == 2 ? "fell" : "still going", e3_took[i], e3_rose[i],
		if (i != 0.0f)
		{
			ternary = qstr::elite.id ();
		}
		else
		{
			ternary = qstr::ordinary.id ();
		}
		t0 = (qc::ArrayGet_e3_done (i), F (OFS_RETURN)) == 1.0f;
		if (QI (t0))
		{
			ternary_77502 = qstr::up.id ();
		}
		else
		{
			t0 = (qc::ArrayGet_e3_done (i), F (OFS_RETURN)) == 2.0f;
			if (QI (t0))
			{
				ternary_77503 = qstr::fell.id ();
			}
			else
			{
				ternary_77503 = qstr::still_going.id ();
			}
			ternary_77502 = ternary_77503;
		}
		qc::ArrayGet_e3_took (i);
		t0 = F (OFS_RETURN);
		qc::ArrayGet_e3_rose (i);
		// timedOut ? " (timed out)" : ""));
		t2 = F (OFS_RETURN);
		if (timedOut != 0.0f)
		{
			ternary_77504 = qstr::timed_out.id ();
		}
		else
		{
			ternary_77504 = qstr::empty.id ();
		}
		qc::VR_AGT_Print (Str (QI (
		    bi::sprintf (qstr::elite3_case_g_trial_g_the, G->e3_case, G->e3_trial, ternary, ternary_77502, t0, t2, ternary_77504)
		        .bits ())));
		// }
		i = i + 1.0f;
	}
	// if(timedOut)
	if (timedOut != 0.0f)
	{
		// VR_AGT_Check(sprintf("elite3: case %g trial %g timed out", e3_case, e3_trial), FALSE);
		F (OFS_PARM0) = bi::sprintf (qstr::elite3_case_g_trial_g_timed, G->e3_case, G->e3_trial).bits ();
		F (OFS_PARM1) = G->cVR_OffHand;
		QCPP_CALL (724910, 2, qct::VR_AGT_Check);
	}
	// for(i = 0; i < 2; i++)
	i = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(i < 2.0f))
			break;
		// if(e3_done[i] == 1)
		t0 = (qc::ArrayGet_e3_done (i), F (OFS_RETURN)) == 1.0f;
		if (QI (t0))
		{
			// e3_sum[i] = e3_sum[i] + e3_took[i];
			qc::ArrayGet_e3_sum (i);
			t0 = F (OFS_RETURN);
			t0 = t0 + (qc::ArrayGet_e3_took (i), F (OFS_RETURN));
			qc::ArraySet_e3_sum (i, t0);
			// e3_risesum[i] = e3_risesum[i] + e3_rose[i];
			qc::ArrayGet_e3_risesum (i);
			t0 = F (OFS_RETURN);
			t0 = t0 + (qc::ArrayGet_e3_rose (i), F (OFS_RETURN));
			qc::ArraySet_e3_risesum (i, t0);
			// e3_n[i] = e3_n[i] + 1;
			t0 = (qc::ArrayGet_e3_n (i), F (OFS_RETURN)) + 1.0f;
			qc::ArraySet_e3_n (i, t0);
		}
		// }
		i = i + 1.0f;
	}
	// VR_E3_Clear();
	qc::VR_E3_Clear ();
	// e3_frames = 0;
	G->e3_frames = 0.0f;
	// e3_trial = e3_trial + 1;
	G->e3_trial = G->e3_trial + 1.0f;
	// if(e3_trial < E3_TRIALS)
	if (G->e3_trial < G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		// return;
		return;
	}
	// VR_E3_Over();
	qc::VR_E3_Over ();
	// e3_trial = 0;
	G->e3_trial = 0.0f;
	// e3_sum[0] = e3_sum[1] = e3_risesum[0] = e3_risesum[1] = e3_n[0] = e3_n[1] = 0;
	G->e3_n[1] = 0.0f;
	G->e3_n[0] = 0.0f;
	G->e3_risesum[1] = 0.0f;
	G->e3_risesum[0] = 0.0f;
	G->e3_sum[1] = 0.0f;
	G->e3_sum[0] = 0.0f;
	// if(e3_case == 1)
	if (G->e3_case == 1.0f)
	{
		// e3_case = 2;
		G->e3_case = 2.0f;
		// return;
		return;
	}
	// cvar_set("vr_knockdown_time_min", ftos(e3_keep_min));
	bi::cvar_set (qstr::vr_knockdown_time_min, Str (QI (bi::ftos (G->e3_keep_min).bits ())));
	// cvar_set("vr_knockdown_time_max", ftos(e3_keep_max));
	bi::cvar_set (qstr::vr_knockdown_time_max, Str (QI (bi::ftos (G->e3_keep_max).bits ())));
	// e3_case = 0;
	G->e3_case = 0.0f;
	// cvar_set("vr_agrunt_test", "0");
	bi::cvar_set (qstr::vr_agrunt_test, qstr::n0);
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ArrayGet_e3_ents ()
{
	float* const qg = qcvm->globals;
	qc::ArrayGet_e3_ents (F (OFS_PARM0));
}
void ArrayGet_e3_done ()
{
	float* const qg = qcvm->globals;
	qc::ArrayGet_e3_done (F (OFS_PARM0));
}
void ArrayGet_e3_rose ()
{
	float* const qg = qcvm->globals;
	qc::ArrayGet_e3_rose (F (OFS_PARM0));
}
void ArraySet_e3_rose ()
{
	float* const qg = qcvm->globals;
	qc::ArraySet_e3_rose (F (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void ArraySet_e3_done ()
{
	float* const qg = qcvm->globals;
	qc::ArraySet_e3_done (F (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void ArraySet_e3_took ()
{
	float* const qg = qcvm->globals;
	qc::ArraySet_e3_took (F (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void ArrayGet_e3_n ()
{
	float* const qg = qcvm->globals;
	qc::ArrayGet_e3_n (F (OFS_PARM0));
}
void ArrayGet_e3_sum ()
{
	float* const qg = qcvm->globals;
	qc::ArrayGet_e3_sum (F (OFS_PARM0));
}
void ArraySet_e3_sum ()
{
	float* const qg = qcvm->globals;
	qc::ArraySet_e3_sum (F (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void ArrayGet_e3_risesum ()
{
	float* const qg = qcvm->globals;
	qc::ArrayGet_e3_risesum (F (OFS_PARM0));
}
void ArraySet_e3_risesum ()
{
	float* const qg = qcvm->globals;
	qc::ArraySet_e3_risesum (F (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void ArrayGet_e3_took ()
{
	float* const qg = qcvm->globals;
	qc::ArrayGet_e3_took (F (OFS_PARM0));
}
void ArraySet_e3_n ()
{
	float* const qg = qcvm->globals;
	qc::ArraySet_e3_n (F (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void VR_E3_Spawn ()
{
	float* const qg = qcvm->globals;
	qc::VR_E3_Spawn ();
	QCPP_DONEG ();
}
void VR_E3_Clear ()
{
	float* const qg = qcvm->globals;
	qc::VR_E3_Clear ();
	QCPP_DONEG ();
}
void VR_E3_Thresholds ()
{
	float* const qg = qcvm->globals;
	qc::VR_E3_Thresholds ();
	QCPP_DONEG ();
}
void VR_E3_Watch ()
{
	float* const qg = qcvm->globals;
	qc::VR_E3_Watch (F (OFS_PARM0));
	QCPP_DONEG ();
}
void VR_E3_Begin ()
{
	float* const qg = qcvm->globals;
	qc::VR_E3_Begin ();
	QCPP_DONEG ();
}
void VR_E3_Over ()
{
	float* const qg = qcvm->globals;
	qc::VR_E3_Over ();
	QCPP_DONEG ();
}
void VR_E3_Frame ()
{
	float* const qg = qcvm->globals;
	qc::VR_E3_Frame ();
	QCPP_DONEG ();
}
} // namespace qct

#endif // QVR_TESTS
