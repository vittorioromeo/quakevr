// vr_flatgate_test.cpp -- the game code of QuakeC's vr_flatgate_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "decls/vr.h"
#include "decls/vr_util.h"
#include "gview/vr_flatgate_test.h"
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
} // namespace fld
namespace qb
{
constexpr int anglemod = 283;
constexpr int sprintf = 65;
constexpr int localcmd = 39;
constexpr int vectoyaw = 12;
constexpr int makevectors = 2;
constexpr int find = 17;
constexpr int bprint = 21;
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_FGT_To = 4486;
constexpr int VR_FGT_From = 4487;
constexpr int VR_FGT_Look = 4488;
constexpr int VR_FGT_AngleOff = 4489;
constexpr int VR_FGT_End = 4490;
constexpr int VR_FGT_Walk = 4491;
constexpr int VR_FlatGateTest_Frame = 4492;
} // namespace fnum
using game::FnFrame;
} // namespace

namespace qc
{

// vr_flatgate_test.qc:22
void VR_FGT_To (float s, float frames)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FGT_To, 4);
	// vr_fgt_s = s;
	G->vr_fgt_s = s;
	// vr_fgt_wait = frames;
	G->vr_fgt_wait = frames;
	// vr_fgt_t0 = time;
	G->vr_fgt_t0 = G->time;
	// };
}

// vr_flatgate_test.qc:30
glm::vec3 VR_FGT_From (float xCase)
{
	const FnFrame frame (fnum::VR_FGT_From, 2);
	// if(xCase == 0) { return '-256 576 24'; }  // flush_player
	if (xCase == 0.0f)
	{
		return glm::vec3(-256.0f, 576.0f, 24.0f);
	}
	// if(xCase == 1) { return '-1280 704 24'; } // turn90
	if (xCase == 1.0f)
	{
		return glm::vec3(-1280.0f, 704.0f, 24.0f);
	}
	// if(xCase == 2) { return '-1459 397 24'; } // turn45
	if (xCase == 2.0f)
	{
		return glm::vec3(-1459.0f, 397.0f, 24.0f);
	}
	// return '-256 576 24';                     // flush_player, looking up
	return glm::vec3(-256.0f, 576.0f, 24.0f);
}

// vr_flatgate_test.qc:39
glm::vec3 VR_FGT_Look (float xCase)
{
	const FnFrame frame (fnum::VR_FGT_Look, 2);
	// if(xCase == 0) { return '25 90 0'; }
	if (xCase == 0.0f)
	{
		return glm::vec3(25.0f, 90.0f, 0.0f);
	}
	// if(xCase == 1) { return '-20 90 90'; }
	if (xCase == 1.0f)
	{
		return glm::vec3(-20.0f, 90.0f, 90.0f);
	}
	// if(xCase == 2) { return '30 225 135'; }
	if (xCase == 2.0f)
	{
		return glm::vec3(30.0f, 225.0f, 135.0f);
	}
	// return '-40 90 0';
	return glm::vec3(-40.0f, 90.0f, 0.0f);
}

// vr_flatgate_test.qc:47
float VR_FGT_AngleOff (float a, float b)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FGT_AngleOff, 3);
	// return fabs(anglemod(a - b + 180) - 180);
	return qbi::fabs(QBUILTINF(qb::anglemod, (a - b) + 180.0f) - 180.0f);
}

// vr_flatgate_test.qc:52
void VR_FGT_End ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FGT_End, 2);
	// localcmd("-forward\n");
	I(OFS_PARM0) = QSTR(60536, "-forward\n");
	QCPP_BUILTIN(328056, 1, 39); // localcmd
	// VR_Test_Verdict();
	QCPP_CALL(328057, 0, qct::VR_Test_Verdict);
	// vr_fgt_on = 0;
	G->vr_fgt_on = 0.0f;
	// cvar_set("vr_flatgate_test", "0");
	I(OFS_PARM0) = QSTR(52279, "vr_flatgate_test");
	I(OFS_PARM1) = QSTR(53525, "0");
	QCPP_BUILTIN(328061, 2, 49); // cvar_set
	// };
}

// vr_flatgate_test.qc:60
void VR_FGT_Walk (int p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FGT_Walk, 2);
	float t9 = F(85921); // (read before written on a path: the VM's slot)
	float ternary, yawOff, headingOff, aimOff, t0;
	glm::vec3 at, look, lk, want, flat;
	// if(vr_fgt_s == 0)
	if (G->vr_fgt_s == 0.0f)
	{
		// if(vr_fgt_case >= (vr_fgt_on == 2 ? 1 : VR_FGT_CASES))
		if (G->vr_fgt_on == 2.0f)
		{
			ternary = 1.0f;
		}
		else
		{
			ternary = G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
		}
		if (G->vr_fgt_case >= ternary)
		{
			// VR_FGT_End();
			qc::VR_FGT_End();
			// return;
			return;
		}
		// vector at = VR_FGT_From(vr_fgt_case);
		at = qc::VR_FGT_From(G->vr_fgt_case);
		// vector look = VR_FGT_Look(vr_fgt_case);
		look = qc::VR_FGT_Look(G->vr_fgt_case);
		// localcmd(sprintf("setpos %g %g %g %g %g 0; noclip\n", at_x, at_y, at_z, look_x, look_y));
		QBUILTIN(qb::localcmd, QBUILTINF(qb::sprintf, QSTR(60667, "setpos %g %g %g %g %g 0; noclip\n"), at.x, at.y, at.z, look.x, look.y));
		// VR_FGT_To(1, 70); // (the hands settled, the lag gone: counted)
		qc::VR_FGT_To(1.0f, 70.0f);
		// return;
		return;
	}
	// if(vr_fgt_s == 1)
	if (G->vr_fgt_s == 1.0f)
	{
		// vector lk = VR_FGT_Look(vr_fgt_case);
		lk = qc::VR_FGT_Look(G->vr_fgt_case);
		// if(p.movetype != MOVETYPE_WALK || !(p.flags & FL_ONGROUND) || fabs(p.v_angle_x - lk_x) > 0.5)
		t0 = E(p)->movetype != G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
		if (!QI(t0))
		{
			t9 = !(float)((int)E(p)->flags & (int)G->FL_ONGROUND_);
		}
		t0 = t0 || t9;
		if (!QI(t0))
		{
			t9 = qbi::fabs(E(p)->v_angle.x - lk.x) > 0.5f;
		}
		if (t0 || t9)
		{
			// return;
			return;
		}
		// vr_fgt_last = p.origin;
		G->vr_fgt_last = E(p)->origin;
		// vr_fgt_look = p.v_angle;
		G->vr_fgt_look = E(p)->v_angle;
		// localcmd("+forward\n");
		QBUILTIN(qb::localcmd, QSTR(59728, "+forward\n"));
		// VR_FGT_To(2, 0);
		qc::VR_FGT_To(2.0f, 0.0f);
		// return;
		return;
	}
	// if(vr_fgt_s == 2) // on until the jump
	if (G->vr_fgt_s == 2.0f)
	{
		// if(vlen(p.origin - vr_fgt_last) > 64)
		t0 = qbi::vlen(E(p)->origin - G->vr_fgt_last) > 64.0f;
		if (QI(t0))
		{
			// VR_FGT_To(3, 6); // (the word to the client and its move back)
			qc::VR_FGT_To(3.0f, 6.0f);
			// return;
			return;
		}
		// vr_fgt_last = p.origin;
		G->vr_fgt_last = E(p)->origin;
		// vr_fgt_look = p.v_angle;
		G->vr_fgt_look = E(p)->v_angle;
		// return;
		return;
	}
	// if(vr_fgt_s == 3)
	if (G->vr_fgt_s == 3.0f)
	{
		// localcmd("-forward\n");
		QBUILTIN(qb::localcmd, QSTR(60536, "-forward\n"));
		// vector want = VR_FGT_Look(vr_fgt_case);
		want = qc::VR_FGT_Look(G->vr_fgt_case);
		// if(vr_fgt_on == 2)
		if (G->vr_fgt_on == 2.0f)
		{
			// VR_Test_Check(fabs(p.v_angle_x) < 1, sprintf("plain teleporter (vr_portals_walk 0): the view is set, level (pitch %.2f, was %.2f)", p.v_angle_x, vr_fgt_look_x))
			t0 = qbi::fabs(E(p)->v_angle.x) < 1.0f;
			QBUILTIN(qb::sprintf, QSTR(60668, "plain teleporter (vr_portals_walk 0): the view is set, level..."), E(p)->v_angle.x, G->vr_fgt_look.x);
			qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
			// else
			// float yawOff = VR_FGT_AngleOff(p.v_angle_y, vr_fgt_look_y);
		}
		else
		{
			yawOff = qc::VR_FGT_AngleOff(E(p)->v_angle.y, G->vr_fgt_look.y);
			// VR_Test_Check(fabs(p.v_angle_x - vr_fgt_look_x) < 0.5, sprintf("case %g: the pitch stays through the gate (%.2f, was %.2f)", vr_fgt_case, p.v_angle_x, vr_fgt_lo
			t0 = qbi::fabs(E(p)->v_angle.x - G->vr_fgt_look.x) < 0.5f;
			QBUILTIN(qb::sprintf, QSTR(60669, "case %g: the pitch stays through the gate (%.2f, was %.2f)"), G->vr_fgt_case, E(p)->v_angle.x, G->vr_fgt_look.x);
			qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
			// VR_Test_Check(fabs(yawOff - want_z) < 0.5, sprintf("case %g: the yaw turns by the gate's %g alone (by %.2f)", vr_fgt_case, want_z, yawOff));
			t0 = qbi::fabs(yawOff - want.z) < 0.5f;
			QBUILTIN(qb::sprintf, QSTR(60670, "case %g: the yaw turns by the gate's %g alone (by %.2f)"), G->vr_fgt_case, want.z, yawOff);
			qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
			// vector flat = p.velocity;
			flat = E(p)->velocity;
			// flat_z = 0;
			flat.z = 0.0f;
			// float headingOff = VR_FGT_AngleOff(vectoyaw(flat), p.v_angle_y);
			QBUILTIN(qb::vectoyaw, flat);
			headingOff = qc::VR_FGT_AngleOff(F(OFS_RETURN), E(p)->v_angle.y);
			// VR_Test_Check(vlen(flat) > 100 && headingOff < 5, sprintf("case %g: he walks on the way he looks (speed %.0f, off by %.1f)", vr_fgt_case, vlen(flat), headingOff
			t0 = qbi::vlen(flat) > 100.0f;
			t0 = t0 && (headingOff < 5.0f);
			F(OFS_RETURN) = qbi::vlen(flat);
			QBUILTIN(qb::sprintf, QSTR(60671, "case %g: he walks on the way he looks (speed %.0f, off by %...."), G->vr_fgt_case, F(OFS_RETURN), headingOff);
			qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
			// VR_Test_Check(VR_FGT_AngleOff(p.angles_y, p.v_angle_y) < 25, sprintf("case %g: the body follows (body %.1f, view %.1f)", vr_fgt_case, p.angles_y, p.v_angle_y));
			t0 = qc::VR_FGT_AngleOff(E(p)->angles.y, E(p)->v_angle.y) < 25.0f;
			QBUILTIN(qb::sprintf, QSTR(60672, "case %g: the body follows (body %.1f, view %.1f)"), G->vr_fgt_case, E(p)->angles.y, E(p)->v_angle.y);
			qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
			// makevectors(VRGetEntHandRot(p, cVR_MainHand));
			QBUILTIN(qb::makevectors, (E(p)->handrot * 1.0f) + (E(p)->offhandrot * 0.0f));
			// float aimOff = VR_FGT_AngleOff(vectoyaw(v_forward), p.v_angle_y);
			QBUILTIN(qb::vectoyaw, G->v_forward);
			aimOff = qc::VR_FGT_AngleOff(F(OFS_RETURN), E(p)->v_angle.y);
			// VR_Test_Check(aimOff < 12, sprintf("case %g: the hand's aim follows (off by %.1f)", vr_fgt_case, aimOff));
			t0 = aimOff < 12.0f;
			QBUILTIN(qb::sprintf, QSTR(60673, "case %g: the hand's aim follows (off by %.1f)"), G->vr_fgt_case, aimOff);
			qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
			// vr_fgt_case = vr_fgt_case + 1;
		}
		G->vr_fgt_case = G->vr_fgt_case + 1.0f;
		// VR_FGT_To(0, 4);
		qc::VR_FGT_To(0.0f, 4.0f);
		// return;
		return;
	}
	// };
}

// vr_flatgate_test.qc:130
void VR_FlatGateTest_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlatGateTest_Frame, 2);
	float ask, t0;
	int p;
	// float ask = cvar_hget(cvarh_vr_flatgate_test);
	ask = qbi::cvar_hget(G->cvarh_vr_flatgate_test);
	// if(!ask)
	if (!QI(ask))
	{
		// return;
		return;
	}
	// entity p = VR_Player();
	p = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53483, "player"));
	// if(p == world)
	if (p == G->world.ofs ())
	{
		// return;
		return;
	}
	// if(vr_fgt_on != ask)
	if (G->vr_fgt_on != ask)
	{
		// VR_Test_Begin("flatgate");
		qc::VR_Test_Begin(QSTR(60674, "flatgate"));
		// vr_fgt_on = ask;
		G->vr_fgt_on = ask;
		// vr_fgt_case = 0;
		G->vr_fgt_case = 0.0f;
		// VR_FGT_To(0, 0);
		qc::VR_FGT_To(0.0f, 0.0f);
		// if(!VR_FlatPlay(p))
		t0 = qc::VR_FlatPlay(p);
		if (!QI(t0))
		{
			// bprint("flatgate: flat play off: run with -flatscreenmode\n");
			QBUILTIN(qb::bprint, QSTR(60675, "flatgate: flat play off: run with -flatscreenmode\n"));
		}
		// if(vr_fgt_wait > 0)
	}
	if (G->vr_fgt_wait > 0.0f)
	{
		// vr_fgt_wait = vr_fgt_wait - 1;
		G->vr_fgt_wait = G->vr_fgt_wait - 1.0f;
		// return;
		return;
	}
	// if(ask == 3)
	if (ask == 3.0f)
	{
		// VR_Test_Check(fabs(p.v_angle_x) < 1, sprintf("a level change: the view is the level's start (pitch %.2f)", p.v_angle_x));
		t0 = qbi::fabs(E(p)->v_angle.x) < 1.0f;
		QBUILTIN(qb::sprintf, QSTR(60676, "a level change: the view is the level's start (pitch %.2f)"), E(p)->v_angle.x);
		qc::VR_Test_Check(t0, QI(F(OFS_RETURN)));
		// VR_FGT_End();
		qc::VR_FGT_End();
		// return;
		return;
	}
	// if(time - vr_fgt_t0 > VR_FGT_GIVEUP)
	if ((G->time - G->vr_fgt_t0) > G->FL_CLIENT_)
	{
		// VR_Test_Check(FALSE, sprintf("timed out: test %g, case %g, state %g", ask, vr_fgt_case, vr_fgt_s));
		QBUILTIN(qb::sprintf, QSTR(60644, "timed out: test %g, case %g, state %g"), ask, G->vr_fgt_case, G->vr_fgt_s);
		qc::VR_Test_Check(G->cVR_OffHand, QI(F(OFS_RETURN)));
		// VR_FGT_End();
		qc::VR_FGT_End();
		// return;
		return;
	}
	// if(ask == 1) { VR_FGT_Walk(p); }
	if (ask == 1.0f)
	{
		qc::VR_FGT_Walk(p);
	}
	// if(ask == 2) { VR_FGT_Walk(p); }
	if (ask == 2.0f)
	{
		qc::VR_FGT_Walk(p);
	}
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_FGT_To ()
{
	float *const qg = qcvm->globals;
	qc::VR_FGT_To (F(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void VR_FGT_From ()
{
	float *const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_FGT_From (F(OFS_PARM0));
	QSETV(OFS_RETURN, r);
}
void VR_FGT_Look ()
{
	float *const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_FGT_Look (F(OFS_PARM0));
	QSETV(OFS_RETURN, r);
}
void VR_FGT_AngleOff ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_FGT_AngleOff (F(OFS_PARM0), F(OFS_PARM1));
}
void VR_FGT_End ()
{
	float *const qg = qcvm->globals;
	qc::VR_FGT_End ();
	QCPP_DONEG();
}
void VR_FGT_Walk ()
{
	float *const qg = qcvm->globals;
	qc::VR_FGT_Walk (I(OFS_PARM0));
	QCPP_DONEG();
}
void VR_FlatGateTest_Frame ()
{
	float *const qg = qcvm->globals;
	qc::VR_FlatGateTest_Frame ();
	QCPP_DONEG();
}
} // namespace qct

#endif // QVR_TESTS
