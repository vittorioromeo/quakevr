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
constexpr int sprintf = 65;
constexpr int error = 9;
constexpr int spawn = 13;
constexpr int setorigin = 3;
constexpr int makevectors = 2;
constexpr int remove = 14;
constexpr int ftos = 23;
constexpr int cvar_set = 49;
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
using game::FnFrame;
using game::Ent;
} // namespace

namespace qc
{

// vr_elite3_test.qc:26
void ArrayGet_e3_ents (float __indexg)
{
	QCPP_ENTERF(25075, 2);
	// entity e3_ents[2];
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 1.0f)
		{
			QCPP_RETURNG(g::e3_ents); return;
		}
		if (__indexg < 2.0f)
		{
			QCPP_RETURNG(g::e3_ents + 1); return;
		}
	}
	QBUILTIN(qb::error, QBUILTINF(qb::sprintf, QSTR(76598, "bounds check failed (0 <= %g < %g is false)\n"), __indexg, 2.0f));
	QCPP_RETURNG(g::e3_ents + 1); return;
}

// vr_elite3_test.qc:22
void ArrayGet_e3_done (float __indexg)
{
	QCPP_ENTERF(25076, 2);
	// float e3_done[2];             // (ordinary, elite) this trial: 0 going, 1 recovered or standing, 2 fell
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 1.0f)
		{
			QCPP_RETURNG(g::e3_done); return;
		}
		if (__indexg < 2.0f)
		{
			QCPP_RETURNG(g::e3_done + 1); return;
		}
	}
	QBUILTIN(qb::error, QBUILTINF(qb::sprintf, QSTR(76598, "bounds check failed (0 <= %g < %g is false)\n"), __indexg, 2.0f));
	QCPP_RETURNG(g::e3_done + 1); return;
}

// vr_elite3_test.qc:23
void ArrayGet_e3_rose (float __indexg)
{
	QCPP_ENTERF(25077, 2);
	// float e3_took[2], e3_rose[2]; // this trial: s to its outcome, s to its get-up due
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 1.0f)
		{
			QCPP_RETURNG(g::e3_rose); return;
		}
		if (__indexg < 2.0f)
		{
			QCPP_RETURNG(g::e3_rose + 1); return;
		}
	}
	QBUILTIN(qb::error, QBUILTINF(qb::sprintf, QSTR(76598, "bounds check failed (0 <= %g < %g is false)\n"), __indexg, 2.0f));
	QCPP_RETURNG(g::e3_rose + 1); return;
}

// vr_elite3_test.qc:23
void ArraySet_e3_rose (float indexs___, float value___)
{
	QCPP_ENTERF(25078, 2);
	// float e3_took[2], e3_rose[2]; // this trial: s to its outcome, s to its get-up due
	if (!(indexs___ < 0.0f))
	{
		if (!(indexs___ >= 2.0f))
		{
			if (indexs___ < 1.0f)
			{
				G->e3_rose[0] = value___;
				QCPP_LEAVE(); return;
			}
			if (indexs___ < 2.0f)
			{
				G->e3_rose[1] = value___;
				QCPP_LEAVE(); return;
			}
		}
	}
	QBUILTIN(qb::error, QSTR(76599, "bounds check failed\n"));
	QCPP_LEAVE(); return;
}

// vr_elite3_test.qc:22
void ArraySet_e3_done (float indexs___, float value___)
{
	QCPP_ENTERF(25079, 2);
	// float e3_done[2];             // (ordinary, elite) this trial: 0 going, 1 recovered or standing, 2 fell
	if (!(indexs___ < 0.0f))
	{
		if (!(indexs___ >= 2.0f))
		{
			if (indexs___ < 1.0f)
			{
				G->e3_done[0] = value___;
				QCPP_LEAVE(); return;
			}
			if (indexs___ < 2.0f)
			{
				G->e3_done[1] = value___;
				QCPP_LEAVE(); return;
			}
		}
	}
	QBUILTIN(qb::error, QSTR(76599, "bounds check failed\n"));
	QCPP_LEAVE(); return;
}

// vr_elite3_test.qc:23
void ArraySet_e3_took (float indexs___, float value___)
{
	QCPP_ENTERF(25080, 2);
	// float e3_took[2], e3_rose[2]; // this trial: s to its outcome, s to its get-up due
	if (!(indexs___ < 0.0f))
	{
		if (!(indexs___ >= 2.0f))
		{
			if (indexs___ < 1.0f)
			{
				G->e3_took[0] = value___;
				QCPP_LEAVE(); return;
			}
			if (indexs___ < 2.0f)
			{
				G->e3_took[1] = value___;
				QCPP_LEAVE(); return;
			}
		}
	}
	QBUILTIN(qb::error, QSTR(76599, "bounds check failed\n"));
	QCPP_LEAVE(); return;
}

// vr_elite3_test.qc:24
void ArrayGet_e3_n (float __indexg)
{
	QCPP_ENTERF(25081, 2);
	// float e3_sum[2], e3_risesum[2], e3_n[2];
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 1.0f)
		{
			QCPP_RETURNG(g::e3_n); return;
		}
		if (__indexg < 2.0f)
		{
			QCPP_RETURNG(g::e3_n + 1); return;
		}
	}
	QBUILTIN(qb::error, QBUILTINF(qb::sprintf, QSTR(76598, "bounds check failed (0 <= %g < %g is false)\n"), __indexg, 2.0f));
	QCPP_RETURNG(g::e3_n + 1); return;
}

// vr_elite3_test.qc:24
void ArrayGet_e3_sum (float __indexg)
{
	QCPP_ENTERF(25082, 2);
	// float e3_sum[2], e3_risesum[2], e3_n[2];
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 1.0f)
		{
			QCPP_RETURNG(g::e3_sum); return;
		}
		if (__indexg < 2.0f)
		{
			QCPP_RETURNG(g::e3_sum + 1); return;
		}
	}
	QBUILTIN(qb::error, QBUILTINF(qb::sprintf, QSTR(76598, "bounds check failed (0 <= %g < %g is false)\n"), __indexg, 2.0f));
	QCPP_RETURNG(g::e3_sum + 1); return;
}

// vr_elite3_test.qc:24
void ArraySet_e3_sum (float indexs___, float value___)
{
	QCPP_ENTERF(25083, 2);
	// float e3_sum[2], e3_risesum[2], e3_n[2];
	if (!(indexs___ < 0.0f))
	{
		if (!(indexs___ >= 2.0f))
		{
			if (indexs___ < 1.0f)
			{
				G->e3_sum[0] = value___;
				QCPP_LEAVE(); return;
			}
			if (indexs___ < 2.0f)
			{
				G->e3_sum[1] = value___;
				QCPP_LEAVE(); return;
			}
		}
	}
	QBUILTIN(qb::error, QSTR(76599, "bounds check failed\n"));
	QCPP_LEAVE(); return;
}

// vr_elite3_test.qc:24
void ArrayGet_e3_risesum (float __indexg)
{
	QCPP_ENTERF(25084, 2);
	// float e3_sum[2], e3_risesum[2], e3_n[2];
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 1.0f)
		{
			QCPP_RETURNG(g::e3_risesum); return;
		}
		if (__indexg < 2.0f)
		{
			QCPP_RETURNG(g::e3_risesum + 1); return;
		}
	}
	QBUILTIN(qb::error, QBUILTINF(qb::sprintf, QSTR(76598, "bounds check failed (0 <= %g < %g is false)\n"), __indexg, 2.0f));
	QCPP_RETURNG(g::e3_risesum + 1); return;
}

// vr_elite3_test.qc:24
void ArraySet_e3_risesum (float indexs___, float value___)
{
	QCPP_ENTERF(25085, 2);
	// float e3_sum[2], e3_risesum[2], e3_n[2];
	if (!(indexs___ < 0.0f))
	{
		if (!(indexs___ >= 2.0f))
		{
			if (indexs___ < 1.0f)
			{
				G->e3_risesum[0] = value___;
				QCPP_LEAVE(); return;
			}
			if (indexs___ < 2.0f)
			{
				G->e3_risesum[1] = value___;
				QCPP_LEAVE(); return;
			}
		}
	}
	QBUILTIN(qb::error, QSTR(76599, "bounds check failed\n"));
	QCPP_LEAVE(); return;
}

// vr_elite3_test.qc:23
void ArrayGet_e3_took (float __indexg)
{
	QCPP_ENTERF(25086, 2);
	// float e3_took[2], e3_rose[2]; // this trial: s to its outcome, s to its get-up due
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 1.0f)
		{
			QCPP_RETURNG(g::e3_took); return;
		}
		if (__indexg < 2.0f)
		{
			QCPP_RETURNG(g::e3_took + 1); return;
		}
	}
	QBUILTIN(qb::error, QBUILTINF(qb::sprintf, QSTR(76598, "bounds check failed (0 <= %g < %g is false)\n"), __indexg, 2.0f));
	QCPP_RETURNG(g::e3_took + 1); return;
}

// vr_elite3_test.qc:24
void ArraySet_e3_n (float indexs___, float value___)
{
	QCPP_ENTERF(25087, 2);
	// float e3_sum[2], e3_risesum[2], e3_n[2];
	if (!(indexs___ < 0.0f))
	{
		if (!(indexs___ >= 2.0f))
		{
			if (indexs___ < 1.0f)
			{
				G->e3_n[0] = value___;
				QCPP_LEAVE(); return;
			}
			if (indexs___ < 2.0f)
			{
				G->e3_n[1] = value___;
				QCPP_LEAVE(); return;
			}
		}
	}
	QBUILTIN(qb::error, QSTR(76599, "bounds check failed\n"));
	QCPP_LEAVE(); return;
}


// vr_elite3_test.qc:29
void VR_E3_Spawn ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_E3_Spawn, 6);
	// vr_att_dist = 200;
	G->vr_att_dist = 200.0f;
	// e3_ents[0] = VR_ATT_Spawn(0, WID_SHOTGUN, -70, 0);
	F(OFS_PARM0) = 0.0f;
	F(OFS_PARM1) = 4.0f;
	F(OFS_PARM2) = -70.0f;
	F(OFS_PARM3) = 0.0f;
	QCPP_CALL(724401, 4, qct::VR_ATT_Spawn);
	G->e3_ents[0] = I(OFS_RETURN);
	// e3_ents[1] = VR_ATT_Spawn(0, WID_SHOTGUN, 70, VR_ATTR_ELITE);
	F(OFS_PARM0) = 0.0f;
	F(OFS_PARM1) = 4.0f;
	F(OFS_PARM2) = 70.0f;
	F(OFS_PARM3) = G->VR_ATT_DAGGER_;
	QCPP_CALL(724407, 4, qct::VR_ATT_Spawn);
	G->e3_ents[1] = I(OFS_RETURN);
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
	const FnFrame frame (fnum::VR_E3_Clear, 2);
	// VR_AGT_Remove(e3_ents[0]);
	I(OFS_PARM0) = G->e3_ents[0];
	QCPP_CALL(724418, 1, qct::VR_AGT_Remove);
	// VR_AGT_Remove(e3_ents[1]);
	I(OFS_PARM0) = G->e3_ents[1];
	QCPP_CALL(724420, 1, qct::VR_AGT_Remove);
	// e3_ents[0] = e3_ents[1] = world;
	G->e3_ents[1] = G->world.ofs ();
	G->e3_ents[0] = G->world.ofs ();
	// };
}

// vr_elite3_test.qc:47
void VR_E3_Thresholds ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_E3_Thresholds, 4);
	float steady, getup, recover, tier, speed, elite, t0, t1, t2;
	int n, e, body;
	// entity n = e3_ents[0];
	n = G->e3_ents[0];
	// entity e = e3_ents[1];
	e = G->e3_ents[1];
	// float steady = cvar_hget(cvarh_vr_elite_steady);
	steady = qbi::cvar_hget(G->cvarh_vr_elite_steady);
	// float getup = cvar_hget(cvarh_vr_elite_getup);
	getup = qbi::cvar_hget(G->cvarh_vr_elite_getup);
	// float recover = cvar_hget(cvarh_vr_elite_recover);
	recover = qbi::cvar_hget(G->cvarh_vr_elite_recover);
	// VR_AGT_Check(sprintf("elite3: the elite is one (%g), the other not (%g)", VR_Attrs(e), VR_Attrs(n)),
	F(OFS_RETURN) = qc::VR_Attrs(e);
	t0 = F(OFS_RETURN);
	F(OFS_RETURN) = qc::VR_Attrs(n);
	QBUILTIN(qb::sprintf, QSTR(73213, "elite3: the elite is one (%g), the other not (%g)"), t0, F(OFS_RETURN));
	// (VR_Attrs(e) & VR_ATTR_ELITE) && !VR_Attrs(n));
	t0 = F(OFS_RETURN);
	F(OFS_RETURN) = qc::VR_Attrs(e);
	t1 = (float)((int)F(OFS_RETURN) & (int)G->VR_ATT_DAGGER_);
	t2 = t1 != 0.0f;
	if (QI(t2))
	{
		t2 = !qc::VR_Attrs(n);
	}
	qc::VR_AGT_Check(QI(t0), float(t1 && t2));
	// VR_AGT_Check(sprintf("elite3: knockdown chances x%.3f (1 / vr_elite_steady %g)", VR_KD_Scale(e) / max(0.001, VR_KD_Scale(n)),
	F(OFS_RETURN) = qc::VR_KD_Scale(e);
	t0 = F(OFS_RETURN);
	F(OFS_RETURN) = qc::VR_KD_Scale(n);
	t0 = t0 / qbi::max_(0.00100000005f, F(OFS_RETURN));
	// steady), VR_ATT_Near(VR_KD_Scale(e) * steady, VR_KD_Scale(n)));
	QBUILTIN(qb::sprintf, QSTR(73214, "elite3: knockdown chances x%.3f (1 / vr_elite_steady %g)"), t0, steady);
	t0 = F(OFS_RETURN);
	t1 = qc::VR_KD_Scale(e) * steady;
	F(OFS_RETURN) = qc::VR_KD_Scale(n);
	F(OFS_RETURN) = qc::VR_ATT_Near(t1, F(OFS_RETURN));
	qc::VR_AGT_Check(QI(t0), F(OFS_RETURN));
	// VR_AGT_Check(sprintf("elite3: time down x%.3f (1 / vr_elite_getup %g)", VR_KD_DownScale(e) / VR_KD_DownScale(n), getup),
	F(OFS_RETURN) = qc::VR_KD_DownScale(e);
	t0 = F(OFS_RETURN);
	t0 = t0 / qc::VR_KD_DownScale(n);
	QBUILTIN(qb::sprintf, QSTR(73215, "elite3: time down x%.3f (1 / vr_elite_getup %g)"), t0, getup);
	// VR_ATT_Near(VR_KD_DownScale(e) * getup, VR_KD_DownScale(n)));
	t0 = F(OFS_RETURN);
	t1 = qc::VR_KD_DownScale(e) * getup;
	F(OFS_RETURN) = qc::VR_KD_DownScale(n);
	F(OFS_RETURN) = qc::VR_ATT_Near(t1, F(OFS_RETURN));
	qc::VR_AGT_Check(QI(t0), F(OFS_RETURN));
	// entity body = spawn();
	body = QBUILTINI(qb::spawn);
	// body.classname = "elite3_body";
	Ent (body).set (&qfields::classname, game::Str (QSTR(73216, "elite3_body")));
	// setorigin(body, n.origin + '0 0 40');
	QBUILTIN(qb::setorigin, body, E(n)->origin + glm::vec3(0.0f, 0.0f, 40.0f));
	// VR_KdTrig_Class(n, 80);
	qc::VR_KdTrig_Class(n, 80.0f);
	// float tier = cvar_hget(cvarh_vr_ragknock_stagger) * 1.15;
	tier = qbi::cvar_hget(G->cvarh_vr_ragknock_stagger) * 1.14999998f;
	// float speed = tier * vr_kdt_tweight * max(1, cvar_hget(cvarh_vr_kdtrig_thrown_speed)) / 80;
	t0 = tier * G->vr_kdt_tweight;
	t0 = t0 * qbi::max_(1.0f, qbi::cvar_hget(G->cvarh_vr_kdtrig_thrown_speed));
	speed = t0 / 80.0f;
	// makevectors('0 1 0' * vr_agt_player.angles_y);
	QBUILTIN(qb::makevectors, glm::vec3(0.0f, 1.0f, 0.0f) * E(G->vr_agt_player)->angles.y);
	// n.vr_kdt_bump = e.vr_kdt_bump = 0;
	Ent (e).set (&qfields::vr_kdt_bump, 0.0f);
	Ent (n).set (&qfields::vr_kdt_bump, 0.0f);
	// VR_KdTrig_BodyHit(n, body, 80, v_forward * speed);
	qc::VR_KdTrig_BodyHit(n, body, 80.0f, G->v_forward * speed);
	// setorigin(body, e.origin + '0 0 40');
	QBUILTIN(qb::setorigin, body, E(e)->origin + glm::vec3(0.0f, 0.0f, 40.0f));
	// VR_KdTrig_BodyHit(e, body, 80, v_forward * speed);
	qc::VR_KdTrig_BodyHit(e, body, 80.0f, G->v_forward * speed);
	// remove(body);
	QBUILTIN(qb::remove, body);
	// tier, speed, n.vr_kdt_bump, e.vr_kdt_bump), n.vr_kdt_bump >= 1 && e.vr_kdt_bump == 0);
	QBUILTIN(qb::sprintf, QSTR(73217, "elite3: a thrown body at strike %.2f (%.0f u/s): the ordinar..."), tier, speed, E(n)->vr_kdt_bump, E(e)->vr_kdt_bump);
	t0 = E(n)->vr_kdt_bump >= 1.0f;
	t1 = F(OFS_RETURN);
	if (QI(t0))
	{
		t2 = E(e)->vr_kdt_bump == 0.0f;
	}
	qc::VR_AGT_Check(QI(t1), float(t0 && t2));
	// vr_parry_noragdoll = 1;
	G->vr_parry_noragdoll = 1.0f;
	// VR_Parry_InterruptFor(e, vr_agt_player, 1);
	qc::VR_Parry_InterruptFor(e, G->vr_agt_player.ofs (), 1.0f);
	// float elite = vr_parry_last_stagger;
	elite = G->vr_parry_last_stagger;
	// vr_parry_noragdoll = 0;
	G->vr_parry_noragdoll = 0.0f;
	// VR_AGT_Check(sprintf("elite3: a parry's 1 s stagger on the elite %.3f s (1 / vr_elite_recover %g)", elite, recover),
	QBUILTIN(qb::sprintf, QSTR(73218, "elite3: a parry's 1 s stagger on the elite %.3f s (1 / vr_el..."), elite, recover);
	// VR_ATT_Near(elite * recover, 1));
	t0 = F(OFS_RETURN);
	F(OFS_RETURN) = qc::VR_ATT_Near(elite * recover, 1.0f);
	qc::VR_AGT_Check(QI(t0), F(OFS_RETURN));
	// };
}

// vr_elite3_test.qc:85
void VR_E3_Watch (float i)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_E3_Watch, 2);
	float t0, t1;
	int g_;
	// entity g = e3_ents[i];
	g_ = (qc::ArrayGet_e3_ents(i), I(OFS_RETURN));
	// if(e3_done[i] || g == world)
	t0 = (qc::ArrayGet_e3_done(i), F(OFS_RETURN));
	if (t0 || (g_ == G->world.ofs ()))
	{
		// return;
		return;
	}
	// if(e3_case == 2 && g.vr_kd_rise && !e3_rose[i])
	t1 = E(g_)->vr_kd_rise;
	if (((G->e3_case == 2.0f) && t1) && !(qc::ArrayGet_e3_rose(i), F(OFS_RETURN)))
	{
		// e3_rose[i] = time - e3_t0;
		qc::ArraySet_e3_rose(i, G->time - G->e3_t0);
	}
	// if(g.health <= 0)
	if (E(g_)->health <= 0.0f)
	{
		// e3_done[i] = 2;
		qc::ArraySet_e3_done(i, 2.0f);
		// else if(!g.vr_knockdown)
	}
	else if (!QI(E(g_)->vr_knockdown))
	{
		// e3_done[i] = 1; // (back on its feet: VR_Knockdown_Afoot)
		qc::ArraySet_e3_done(i, 1.0f);
		// else if(e3_case == 1 && !g.vr_kd_stagger)
	}
	else
	{
		if (G->e3_case == 1.0f && !E(g_)->vr_kd_stagger)
		{
			// e3_done[i] = 2; // (its stagger over, still down: it fell instead)
			qc::ArraySet_e3_done(i, 2.0f);
		}
		// e3_took[i] = time - e3_t0;
	}
	qc::ArraySet_e3_took(i, G->time - G->e3_t0);
	// };
}

// vr_elite3_test.qc:111
void VR_E3_Begin ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_E3_Begin, 3);
	float t1 = F(87717); // (read before written on a path: the VM's slot)
	float i, t0;
	int g_;
	// makevectors('0 1 0' * vr_agt_player.angles_y);
	QBUILTIN(qb::makevectors, glm::vec3(0.0f, 1.0f, 0.0f) * E(G->vr_agt_player)->angles.y);
	// e3_t0 = time;
	G->e3_t0 = G->time;
	// for(i = 0; i < 2; i++)
	i = 0.0f;
	for (;;)
	{
		frame.loop (2);
		if (!(i < 2.0f)) break;
		// entity g = e3_ents[i];
		g_ = (qc::ArrayGet_e3_ents(i), I(OFS_RETURN));
		// if(e3_case == 1)
		if (G->e3_case == 1.0f)
		{
			// g.velocity = v_forward * 300 + '0 0 60'; // (a two-hand shove's: VR_Push)
			Ent (g_).set (&qfields::velocity, (G->v_forward * 300.0f) + glm::vec3(0.0f, 0.0f, 60.0f));
			// if(!VR_Knockdown_Stagger(g, v_forward, 1, 1) || !g.vr_kd_stagger)
			t0 = !qc::VR_Knockdown_Stagger(g_, G->v_forward, 1.0f, 1.0f);
			if (!QI(t0))
			{
				t1 = !E(g_)->vr_kd_stagger;
			}
			if (t0 || t1)
			{
				// e3_done[i] = 2;
				qc::ArraySet_e3_done(i, 2.0f);
			}
			// else if(!VR_Knockdown_Start(g))
		}
		else
		{
			t0 = qc::VR_Knockdown_Start(g_);
			if (!QI(t0))
			{
				// e3_done[i] = 2;
				qc::ArraySet_e3_done(i, 2.0f);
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
	const FnFrame frame (fnum::VR_E3_Over, 1);
	float i, want, ternary, rise0, rise1, ternary_77504, ternary_77505, t0, t1, t2;
	// for(i = 0; i < 2; i++)
	i = 0.0f;
	for (;;)
	{
		frame.loop (2);
		if (!(i < 2.0f)) break;
		// if(e3_n[i] > 0)
		t0 = (qc::ArrayGet_e3_n(i), F(OFS_RETURN)) > 0.0f;
		if (QI(t0))
		{
			// e3_sum[i] = e3_sum[i] / e3_n[i];
			qc::ArrayGet_e3_sum(i);
			t0 = F(OFS_RETURN);
			t0 = t0 / (qc::ArrayGet_e3_n(i), F(OFS_RETURN));
			qc::ArraySet_e3_sum(i, t0);
			// e3_risesum[i] = e3_risesum[i] / e3_n[i];
			qc::ArrayGet_e3_risesum(i);
			t0 = F(OFS_RETURN);
			t0 = t0 / (qc::ArrayGet_e3_n(i), F(OFS_RETURN));
			qc::ArraySet_e3_risesum(i, t0);
		}
		// }
		i = i + 1.0f;
	}
	// float want = 1 / cvar_hget(cvarh_vr_elite_recover);
	want = 1.0f / qbi::cvar_hget(G->cvarh_vr_elite_recover);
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
		QBUILTIN(qb::sprintf, QSTR(73230, "elite3: stagger to back on its feet: ordinary %.2f s, elite ..."), G->e3_sum[0], G->e3_sum[1], ternary, want, G->e3_n[0], G->e3_n[1], G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		t1 = F(OFS_RETURN);
		t2 = G->e3_n[1] == G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
		t0 = (G->e3_n[0] == G->QVR_HS_LEFT_SHOULDER_HOLSTER_) && t2;
		if (QI(t0))
		{
			t2 = G->e3_sum[1] < (G->e3_sum[0] * G->VR_AGP_SAW_REACH_R_);
		}
		qc::VR_AGT_Check(QI(t1), float(t0 && t2));
		// return;
		return;
	}
	// want = 1 / cvar_hget(cvarh_vr_elite_getup);
	want = 1.0f / qbi::cvar_hget(G->cvarh_vr_elite_getup);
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
	QBUILTIN(qb::sprintf, QSTR(73231, "elite3: knocked down, its get-up due: ordinary %.2f s, elite..."), G->e3_risesum[0], G->e3_risesum[1], ternary_77504, want);
	// e3_n[0] == E3_TRIALS && e3_n[1] == E3_TRIALS && fabs(e3_risesum[1] - e3_risesum[0] * want) < 0.12);
	t1 = F(OFS_RETURN);
	t2 = G->e3_n[1] == G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
	t0 = (G->e3_n[0] == G->QVR_HS_LEFT_SHOULDER_HOLSTER_) && t2;
	if (QI(t0))
	{
		t2 = qbi::fabs(G->e3_risesum[1] - (G->e3_risesum[0] * want)) < 0.119999997f;
	}
	qc::VR_AGT_Check(QI(t1), float(t0 && t2));
	// rise0, rise1, rise0 > 0 ? rise1 / rise0 : 0, e3_sum[1], e3_sum[0]), rise1 > 0 && rise1 < rise0 * 0.92 && e3_sum[1] < e3_sum[0]);
	if (rise0 > 0.0f)
	{
		ternary_77505 = rise1 / rise0;
	}
	else
	{
		ternary_77505 = 0.0f;
	}
	QBUILTIN(qb::sprintf, QSTR(73232, "elite3: its get-up to standing: ordinary %.2f s, elite %.2f ..."), rise0, rise1, ternary_77505, G->e3_sum[1], G->e3_sum[0]);
	t0 = rise1 > 0.0f;
	t1 = F(OFS_RETURN);
	if (QI(t0))
	{
		t2 = rise1 < (rise0 * 0.920000017f);
	}
	t0 = t0 && t2;
	qc::VR_AGT_Check(QI(t1), float(t0 && (G->e3_sum[1] < G->e3_sum[0])));
	// };
}

// vr_elite3_test.qc:163
void VR_E3_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_E3_Frame, 4);
	float i, timedOut, t0, t2;
	int ternary, ternary_77502, ternary_77503, ternary_77504;
	// if(e3_frames == 0 && e3_case == 0)
	if ((G->e3_frames == 0.0f) && (G->e3_case == 0.0f))
	{
		// VR_AGT_Print("elite3: an ordinary and an elite armed grunt: thresholds, staggers, get-ups");
		qc::VR_AGT_Print(QSTR(73233, "elite3: an ordinary and an elite armed grunt: thresholds, st..."));
		// e3_keep_min = cvar_hget(cvarh_vr_knockdown_time_min);
		G->e3_keep_min = qbi::cvar_hget(G->cvarh_vr_knockdown_time_min);
		// e3_keep_max = cvar_hget(cvarh_vr_knockdown_time_max);
		G->e3_keep_max = qbi::cvar_hget(G->cvarh_vr_knockdown_time_max);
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
		qc::VR_E3_Spawn();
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
			qc::VR_E3_Thresholds();
			// VR_E3_Clear();
			qc::VR_E3_Clear();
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
			QBUILTIN(qb::ftos, G->VR_MELEE_GUN_LAND_);
			QBUILTIN(qb::cvar_set, QSTR(52600, "vr_knockdown_time_min"), F(OFS_RETURN));
			// cvar_set("vr_knockdown_time_max", ftos(E3_DOWN));
			QBUILTIN(qb::ftos, G->VR_MELEE_GUN_LAND_);
			QBUILTIN(qb::cvar_set, QSTR(52599, "vr_knockdown_time_max"), F(OFS_RETURN));
		}
		// VR_E3_Begin();
		qc::VR_E3_Begin();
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
	qc::VR_E3_Watch(0.0f);
	// VR_E3_Watch(1);
	qc::VR_E3_Watch(1.0f);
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
		frame.loop (2);
		if (!(i < 2.0f)) break;
		// i ? "elite" : "ordinary", e3_done[i] == 1 ? "up" : e3_done[i] == 2 ? "fell" : "still going", e3_took[i], e3_rose[i],
		if (i != 0.0f)
		{
			ternary = QSTR(61605, "elite");
		}
		else
		{
			ternary = QSTR(73235, "ordinary");
		}
		t0 = (qc::ArrayGet_e3_done(i), F(OFS_RETURN)) == 1.0f;
		if (QI(t0))
		{
			ternary_77502 = QSTR(54791, "up");
		}
		else
		{
			t0 = (qc::ArrayGet_e3_done(i), F(OFS_RETURN)) == 2.0f;
			if (QI(t0))
			{
				ternary_77503 = QSTR(71866, "fell");
			}
			else
			{
				ternary_77503 = QSTR(73236, "still going");
			}
			ternary_77502 = ternary_77503;
		}
		qc::ArrayGet_e3_took(i);
		t0 = F(OFS_RETURN);
		qc::ArrayGet_e3_rose(i);
		// timedOut ? " (timed out)" : ""));
		t2 = F(OFS_RETURN);
		if (timedOut != 0.0f)
		{
			ternary_77504 = QSTR(61011, " (timed out)");
		}
		else
		{
			ternary_77504 = QSTR(53425, "");
		}
		qc::VR_AGT_Print(QI(QBUILTINF(qb::sprintf, QSTR(73234, "elite3: case %g trial %g: the %s one %s after %.2f s (get-up..."), G->e3_case, G->e3_trial, ternary, ternary_77502, t0, t2, ternary_77504)));
		// }
		i = i + 1.0f;
	}
	// if(timedOut)
	if (timedOut != 0.0f)
	{
		// VR_AGT_Check(sprintf("elite3: case %g trial %g timed out", e3_case, e3_trial), FALSE);
		F(OFS_PARM0) = QBUILTINF(qb::sprintf, QSTR(73238, "elite3: case %g trial %g timed out"), G->e3_case, G->e3_trial);
		F(OFS_PARM1) = G->cVR_OffHand;
		QCPP_CALL(724910, 2, qct::VR_AGT_Check);
	}
	// for(i = 0; i < 2; i++)
	i = 0.0f;
	for (;;)
	{
		frame.loop (2);
		if (!(i < 2.0f)) break;
		// if(e3_done[i] == 1)
		t0 = (qc::ArrayGet_e3_done(i), F(OFS_RETURN)) == 1.0f;
		if (QI(t0))
		{
			// e3_sum[i] = e3_sum[i] + e3_took[i];
			qc::ArrayGet_e3_sum(i);
			t0 = F(OFS_RETURN);
			t0 = t0 + (qc::ArrayGet_e3_took(i), F(OFS_RETURN));
			qc::ArraySet_e3_sum(i, t0);
			// e3_risesum[i] = e3_risesum[i] + e3_rose[i];
			qc::ArrayGet_e3_risesum(i);
			t0 = F(OFS_RETURN);
			t0 = t0 + (qc::ArrayGet_e3_rose(i), F(OFS_RETURN));
			qc::ArraySet_e3_risesum(i, t0);
			// e3_n[i] = e3_n[i] + 1;
			t0 = (qc::ArrayGet_e3_n(i), F(OFS_RETURN)) + 1.0f;
			qc::ArraySet_e3_n(i, t0);
		}
		// }
		i = i + 1.0f;
	}
	// VR_E3_Clear();
	qc::VR_E3_Clear();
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
	qc::VR_E3_Over();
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
	QBUILTIN(qb::ftos, G->e3_keep_min);
	QBUILTIN(qb::cvar_set, QSTR(52600, "vr_knockdown_time_min"), F(OFS_RETURN));
	// cvar_set("vr_knockdown_time_max", ftos(e3_keep_max));
	QBUILTIN(qb::ftos, G->e3_keep_max);
	QBUILTIN(qb::cvar_set, QSTR(52599, "vr_knockdown_time_max"), F(OFS_RETURN));
	// e3_case = 0;
	G->e3_case = 0.0f;
	// cvar_set("vr_agrunt_test", "0");
	QBUILTIN(qb::cvar_set, QSTR(51441, "vr_agrunt_test"), QSTR(53525, "0"));
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ArrayGet_e3_ents ()
{
	float *const qg = qcvm->globals;
	qc::ArrayGet_e3_ents (F(OFS_PARM0));
}
void ArrayGet_e3_done ()
{
	float *const qg = qcvm->globals;
	qc::ArrayGet_e3_done (F(OFS_PARM0));
}
void ArrayGet_e3_rose ()
{
	float *const qg = qcvm->globals;
	qc::ArrayGet_e3_rose (F(OFS_PARM0));
}
void ArraySet_e3_rose ()
{
	float *const qg = qcvm->globals;
	qc::ArraySet_e3_rose (F(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void ArraySet_e3_done ()
{
	float *const qg = qcvm->globals;
	qc::ArraySet_e3_done (F(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void ArraySet_e3_took ()
{
	float *const qg = qcvm->globals;
	qc::ArraySet_e3_took (F(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void ArrayGet_e3_n ()
{
	float *const qg = qcvm->globals;
	qc::ArrayGet_e3_n (F(OFS_PARM0));
}
void ArrayGet_e3_sum ()
{
	float *const qg = qcvm->globals;
	qc::ArrayGet_e3_sum (F(OFS_PARM0));
}
void ArraySet_e3_sum ()
{
	float *const qg = qcvm->globals;
	qc::ArraySet_e3_sum (F(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void ArrayGet_e3_risesum ()
{
	float *const qg = qcvm->globals;
	qc::ArrayGet_e3_risesum (F(OFS_PARM0));
}
void ArraySet_e3_risesum ()
{
	float *const qg = qcvm->globals;
	qc::ArraySet_e3_risesum (F(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void ArrayGet_e3_took ()
{
	float *const qg = qcvm->globals;
	qc::ArrayGet_e3_took (F(OFS_PARM0));
}
void ArraySet_e3_n ()
{
	float *const qg = qcvm->globals;
	qc::ArraySet_e3_n (F(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void VR_E3_Spawn ()
{
	float *const qg = qcvm->globals;
	qc::VR_E3_Spawn ();
	QCPP_DONEG();
}
void VR_E3_Clear ()
{
	float *const qg = qcvm->globals;
	qc::VR_E3_Clear ();
	QCPP_DONEG();
}
void VR_E3_Thresholds ()
{
	float *const qg = qcvm->globals;
	qc::VR_E3_Thresholds ();
	QCPP_DONEG();
}
void VR_E3_Watch ()
{
	float *const qg = qcvm->globals;
	qc::VR_E3_Watch (F(OFS_PARM0));
	QCPP_DONEG();
}
void VR_E3_Begin ()
{
	float *const qg = qcvm->globals;
	qc::VR_E3_Begin ();
	QCPP_DONEG();
}
void VR_E3_Over ()
{
	float *const qg = qcvm->globals;
	qc::VR_E3_Over ();
	QCPP_DONEG();
}
void VR_E3_Frame ()
{
	float *const qg = qcvm->globals;
	qc::VR_E3_Frame ();
	QCPP_DONEG();
}
} // namespace qct

#endif // QVR_TESTS
