// vr_stealth_test6.cpp -- the game code of QuakeC's vr_stealth_test6.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/vr_stealth.h"
#include "decls/vr.h"
#include "gview/vr_stealth_test6.h"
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
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_STT6_Mid = 2206;
constexpr int VR_STT6_PlayerX = 2207;
constexpr int VR_STT6_GruntX = 2208;
constexpr int VR_STT6_Beside = 2209;
constexpr int VR_STT6_Name = 2210;
constexpr int VR_STT6_Stage = 2211;
constexpr int VR_STT6_FindPlat = 2212;
constexpr int VR_STT6_Put = 2214;
constexpr int VR_STT6_Read = 2215;
constexpr int VR_STT6_Fail = 2216;
constexpr int VR_STT6_NextLift = 2217;
constexpr int VR_STT6_Frame = 2218;
constexpr int VR_STT6_Start = 2219;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm down {54440}; // "down"
constexpr game::StrImm lifttest {56306}; // "lifttest"
constexpr game::StrImm n0 {53525}; // "0"
constexpr game::StrImm n1 {54853}; // "1"
constexpr game::StrImm n2f {56295}; // "%.2f"
constexpr game::StrImm n999 {56299}; // "-999"
constexpr game::StrImm no_grunt {56303}; // "no grunt"
constexpr game::StrImm no_plat {56301}; // "no plat"
constexpr game::StrImm not_measured {56296}; // "not measured"
constexpr game::StrImm plat {56292}; // "plat"
constexpr game::StrImm plat22 {56291}; // "plat22"
constexpr game::StrImm plat7 {56290}; // "plat7"
constexpr game::StrImm s_s {56300}; // "%s %s"
constexpr game::StrImm s_s_eye_s_at_most {56297}; // "%s_%s_eye %s (at most %.2f)"
constexpr game::StrImm s_s_monster_s {56298}; // "%s_%s_monster %s"
constexpr game::StrImm s_s_player_s {56294}; // "%s_%s_player %s"
constexpr game::StrImm timed_out_never_at_its_bottom {56302}; // "timed out: never at its bottom"
constexpr game::StrImm timed_out_never_at_its_top {56304}; // "timed out: never at its top"
constexpr game::StrImm timed_out_never_came_down {56305}; // "timed out: never came down"
constexpr game::StrImm up {54791}; // "up"
constexpr game::StrImm vr_debug_lift {51816}; // "vr_debug_lift"
constexpr game::StrImm vr_debug_lift_eye {51817}; // "vr_debug_lift_eye"
constexpr game::StrImm vr_debug_lift_monster {51818}; // "vr_debug_lift_monster"
constexpr game::StrImm vr_debug_lift_player {51819}; // "vr_debug_lift_player"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// vr_stealth_test6.qc:19
glm::vec3 VR_STT6_Mid (float i)
{
	const FnFrame frame (fnum::VR_STT6_Mid);
	glm::vec3 ternary;
	// vector(float i) VR_STT6_Mid = { return i == 0 ? '-544 2656 0' : '792 512 0'; };
	if (i == 0.0f)
	{
		ternary = glm::vec3 (-544.0f, 2656.0f, 0.0f);
		return ternary;
	}
	ternary = glm::vec3 (792.0f, 512.0f, 0.0f);
	return ternary;
}

// vr_stealth_test6.qc:20
float VR_STT6_PlayerX (float i)
{
	const FnFrame frame (fnum::VR_STT6_PlayerX);
	float ternary;
	// float(float i) VR_STT6_PlayerX = { return i == 0 ? -28 : -20; };
	if (i == 0.0f)
	{
		ternary = -28.0f;
		return ternary;
	}
	ternary = -20.0f;
	return ternary;
}

// vr_stealth_test6.qc:21
float VR_STT6_GruntX (float i)
{
	const FnFrame frame (fnum::VR_STT6_GruntX);
	float ternary;
	// float(float i) VR_STT6_GruntX = { return i == 0 ? 24 : 20; };
	if (i == 0.0f)
	{
		ternary = 24.0f;
		return ternary;
	}
	ternary = 20.0f;
	return ternary;
}

// vr_stealth_test6.qc:22
glm::vec3 VR_STT6_Beside (float i)
{
	const FnFrame frame (fnum::VR_STT6_Beside);
	glm::vec3 ternary;
	// vector(float i) VR_STT6_Beside = { return i == 0 ? '-460 2656 -104' : '860 512 -312'; };
	if (i == 0.0f)
	{
		ternary = glm::vec3 (-460.0f, 2656.0f, -104.0f);
		return ternary;
	}
	ternary = glm::vec3 (860.0f, 512.0f, -312.0f);
	return ternary;
}

// vr_stealth_test6.qc:23
game::Str VR_STT6_Name (float i)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_STT6_Name);
	int ternary;
	// string(float i) VR_STT6_Name = { return i == 0 ? "plat7" : "plat22"; };
	if (i == 0.0f)
	{
		ternary = qstr::plat7.id ();
		return game::Str (ternary);
	}
	ternary = qstr::plat22.id ();
	return game::Str (ternary);
}

// vr_stealth_test6.qc:26
void VR_STT6_Stage (float xStage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_STT6_Stage);
	// stt6_stage = xStage;
	G->stt6_stage = xStage;
	// stt6_t0 = time;
	G->stt6_t0 = G->time;
	// stt6_wait = 0;
	G->stt6_wait = 0.0f;
	// };
}

// vr_stealth_test6.qc:34
Ent VR_STT6_FindPlat (float i)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_STT6_FindPlat);
	int e;
	glm::vec3 mid, c;
	// vector mid = VR_STT6_Mid(i);
	mid = qc::VR_STT6_Mid (i);
	// for(entity e = find(world, classname, "plat"); e; e = find(e, classname, "plat"))
	e = bi::find (G->world, fld::classname, qstr::plat).ofs ();
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		// vector c = (e.absmin + e.absmax) * 0.5;
		c = (E (e)->absmin + E (e)->absmax) * 0.5f;
		// if(fabs(c_x - mid_x) < 96 && fabs(c_y - mid_y) < 96)
		if (qbi::fabs (c.x - mid.x) < 96.0f && qbi::fabs (c.y - mid.y) < 96.0f)
		{
			// return e;
			return Ent (e);
		}
		// }
		e = bi::find (Ent (e), fld::classname, qstr::plat).ofs ();
	}
	// return world;
	return G->world;
}

// vr_stealth_test6.qc:49
glm::vec3 VR_STT6_On (float xOff, float xFeet)
{
	QCPP_ENTERF (2213);
	float t4, t5, t6;
	glm::vec3 mid;
	// vector mid = VR_STT6_Mid(stt6_lift);
	mid = qc::VR_STT6_Mid (G->stt6_lift);
	// return [mid_x + xOff, mid_y, stt6_plat.absmax_z - 1 + xFeet + 1];
	t4 = mid.x + xOff;
	t5 = mid.y;
	t6 = ((E (G->stt6_plat)->absmax.z - 1.0f) + xFeet) + 1.0f;
	I (OFS_RETURN + 0) = QI (t4);
	I (OFS_RETURN + 1) = QI (t5);
	I (OFS_RETURN + 2) = QI (t6);
	QCPP_LEAVE ();
	return QV (OFS_RETURN);
}

// vr_stealth_test6.qc:55
void VR_STT6_Put (Ent p, glm::vec3 at)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_STT6_Put);
	int t0;
	// p.velocity = '0 0 0';
	p.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	// p.flags = p.flags - (p.flags & FL_ONGROUND);
	t0 = QI (E (p)->flags - (float)((int)E (p)->flags & (int)qk::FL_ONGROUND));
	p.set (&qfields::flags, QF (t0));
	// setorigin(p, at);
	bi::setorigin (p, at);
	// };
}

// vr_stealth_test6.qc:62
void VR_STT6_Read (game::Str xWay)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_STT6_Read);
	float ps, ms, es, eyemax, ternary, t0, t1;
	int lift, ternary_77506, ternary_77507, ternary_77508;
	// float ps = cvar_hget(cvarh_vr_debug_lift_player);
	ps = qbi::cvar_hget (G->cvarh_vr_debug_lift_player);
	// float ms = cvar_hget(cvarh_vr_debug_lift_monster);
	ms = qbi::cvar_hget (G->cvarh_vr_debug_lift_monster);
	// float es = cvar_hget(cvarh_vr_debug_lift_eye);
	es = qbi::cvar_hget (G->cvarh_vr_debug_lift_eye);
	// float eyemax = 0.5 + (cvar_hget(cvarh_vr_enabled) ? stt6_speed * frametime : 0);
	t0 = qbi::cvar_hget (G->cvarh_vr_enabled) != 0.0f;
	if (QI (t0))
	{
		ternary = G->stt6_speed * G->frametime;
	}
	else
	{
		ternary = 0.0f;
	}
	eyemax = 0.5f + ternary;
	// string lift = VR_STT6_Name(stt6_lift);
	lift = qc::VR_STT6_Name (G->stt6_lift).id ();
	// VR_Test_Check(ps > -900 && ps <= 0.5, sprintf("%s_%s_player %s", lift, xWay, ps > -900 ? sprintf("%.2f", ps) : "not measured"));
	t0 = (ps > -900.0f) && (ps <= 0.5f);
	if (ps > -900.0f)
	{
		t1 = bi::sprintf (qstr::n2f, ps).bits ();
		ternary_77506 = QI (t1);
	}
	else
	{
		ternary_77506 = qstr::not_measured.id ();
	}
	bi::sprintf (qstr::s_s_player_s, lift, xWay, ternary_77506);
	qc::VR_Test_Check (t0, game::Str (QI (F (OFS_RETURN))));
	// VR_Test_Check(es > -900 && es <= eyemax, sprintf("%s_%s_eye %s (at most %.2f)", lift, xWay, es > -900 ? sprintf("%.2f", es) : "not measured", eyemax));
	t0 = (es > -900.0f) && (es <= eyemax);
	if (es > -900.0f)
	{
		t1 = bi::sprintf (qstr::n2f, es).bits ();
		ternary_77507 = QI (t1);
	}
	else
	{
		ternary_77507 = qstr::not_measured.id ();
	}
	bi::sprintf (qstr::s_s_eye_s_at_most, lift, xWay, ternary_77507, eyemax);
	qc::VR_Test_Check (t0, game::Str (QI (F (OFS_RETURN))));
	// VR_Test_Check(ms > -900 && ms <= 0.5, sprintf("%s_%s_monster %s", lift, xWay, ms > -900 ? sprintf("%.2f", ms) : "not measured"));
	t0 = (ms > -900.0f) && (ms <= 0.5f);
	if (ms > -900.0f)
	{
		t1 = bi::sprintf (qstr::n2f, ms).bits ();
		ternary_77508 = QI (t1);
	}
	else
	{
		ternary_77508 = qstr::not_measured.id ();
	}
	bi::sprintf (qstr::s_s_monster_s, lift, xWay, ternary_77508);
	qc::VR_Test_Check (t0, game::Str (QI (F (OFS_RETURN))));
	// cvar_set("vr_debug_lift_player", "-999");
	bi::cvar_set (qstr::vr_debug_lift_player, qstr::n999);
	// cvar_set("vr_debug_lift_monster", "-999");
	bi::cvar_set (qstr::vr_debug_lift_monster, qstr::n999);
	// cvar_set("vr_debug_lift_eye", "-999");
	bi::cvar_set (qstr::vr_debug_lift_eye, qstr::n999);
	// };
}

// vr_stealth_test6.qc:78
void VR_STT6_Fail (game::Str xWhy)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_STT6_Fail);
	// VR_Test_Check(FALSE, sprintf("%s %s", VR_STT6_Name(stt6_lift), xWhy));
	I (OFS_RETURN) = qc::VR_STT6_Name (G->stt6_lift).id ();
	bi::sprintf (qstr::s_s, F (OFS_RETURN), xWhy);
	qc::VR_Test_Check (0.0f, game::Str (QI (F (OFS_RETURN))));
	// };
}

// vr_stealth_test6.qc:84
void VR_STT6_NextLift ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_STT6_NextLift);
	// VR_STT2_Remove(stt6_m);
	qc::VR_STT2_Remove (G->stt6_m);
	// stt6_m = world;
	G->stt6_m = G->world;
	// VR_STT6_Put(stt2_p, VR_STT6_Beside(stt6_lift));
	QSETV (OFS_RETURN, qc::VR_STT6_Beside (G->stt6_lift));
	qc::VR_STT6_Put (G->stt2_p, QV (OFS_RETURN));
	// stt6_lift = stt6_lift + 1;
	G->stt6_lift = G->stt6_lift + 1.0f;
	// if(stt6_lift > 1)
	if (G->stt6_lift > 1.0f)
	{
		// cvar_set("vr_debug_lift", "0");
		bi::cvar_set (qstr::vr_debug_lift, qstr::n0);
		// VR_Test_Verdict();
		qc::VR_Test_Verdict ();
		// VR_STT2_End();
		qc::VR_STT2_End ();
		// return;
		return;
	}
	// VR_STT6_Stage(0);
	qc::VR_STT6_Stage (0.0f);
	// };
}

// vr_stealth_test6.qc:100
void VR_STT6_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_STT6_Frame);
	float t1 = F (80712); // (read before written on a path: the VM's slot)
	float t, t0;
	int p;
	// entity p = stt2_p;
	p = G->stt2_p.ofs ();
	// float t = time - stt6_t0;
	t = G->time - G->stt6_t0;
	// if(stt6_stage == 0)
	if (G->stt6_stage == 0.0f)
	{
		// stt6_plat = VR_STT6_FindPlat(stt6_lift);
		G->stt6_plat = qc::VR_STT6_FindPlat (G->stt6_lift);
		// if(stt6_plat == world)
		if (G->stt6_plat == G->world)
		{
			// VR_STT6_Fail("no plat");
			qc::VR_STT6_Fail (qstr::no_plat);
			// VR_STT6_NextLift();
			qc::VR_STT6_NextLift ();
			// return;
			return;
		}
		// VR_STT6_Put(p, VR_STT6_Beside(stt6_lift));
		qc::VR_STT6_Put (Ent (p), qc::VR_STT6_Beside (G->stt6_lift));
		// stt6_speed = stt6_plat.speed;
		G->stt6_speed = E (G->stt6_plat)->speed;
		// cvar_set("vr_debug_lift_player", "-999");
		bi::cvar_set (qstr::vr_debug_lift_player, qstr::n999);
		// cvar_set("vr_debug_lift_eye", "-999");
		bi::cvar_set (qstr::vr_debug_lift_eye, qstr::n999);
		// cvar_set("vr_debug_lift_monster", "-999");
		bi::cvar_set (qstr::vr_debug_lift_monster, qstr::n999);
		// VR_STT6_Stage(1);
		qc::VR_STT6_Stage (1.0f);
		// return;
		return;
	}
	// if(stt6_stage == 1)
	if (G->stt6_stage == 1.0f)
	{
		// if((p.flags & FL_ONGROUND) && p.velocity_z == 0)
		t0 = (float)((int)E (p)->flags & (int)qk::FL_ONGROUND);
		t1 = t0 != 0.0f;
		if (QI (t1))
		{
			t1 = E (p)->velocity.z == 0.0f;
		}
		if (t0 && t1)
		{
			// stt6_wait = stt6_wait + 1;
			G->stt6_wait = G->stt6_wait + 1.0f;
			// else
			// stt6_wait = 0;
		}
		else
		{
			G->stt6_wait = 0.0f;
			// if(stt6_plat.state != STATE_BOTTOM || stt6_plat.velocity != '0 0 0' || stt6_wait < 10)
		}
		t0 = E (G->stt6_plat)->state != qk::STATE_BOTTOM ||
		     qvne (E (G->stt6_plat)->velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
		if (t0 || (G->stt6_wait < 10.0f))
		{
			// if(t > 15) { VR_STT6_Fail("timed out: never at its bottom"); VR_STT6_NextLift(); }
			if (t > 15.0f)
			{
				qc::VR_STT6_Fail (qstr::timed_out_never_at_its_bottom);
				qc::VR_STT6_NextLift ();
			}
			// return;
			return;
		}
		// stt6_m = VR_STT2_Spawn(VR_STT6_On(VR_STT6_GruntX(stt6_lift), 24), 180, 0);
		G->stt6_m = qc::VR_STT2_Spawn (qc::VR_STT6_On (qc::VR_STT6_GruntX (G->stt6_lift), 24.0f), 180.0f, 0.0f);
		// if(stt6_m == world)
		if (G->stt6_m == G->world)
		{
			// VR_STT6_Fail("no grunt");
			qc::VR_STT6_Fail (qstr::no_grunt);
			// VR_STT6_NextLift();
			qc::VR_STT6_NextLift ();
			// return;
			return;
		}
		// VR_STT2_Calm(stt6_m, 180);
		qc::VR_STT2_Calm (G->stt6_m, 180.0f);
		// stt6_m.flags = stt6_m.flags - (stt6_m.flags & FL_ONGROUND);
		t0 = E (G->stt6_m)->flags - (float)((int)E (G->stt6_m)->flags & (int)qk::FL_ONGROUND);
		G->stt6_m.set (&qfields::flags, t0);
		// VR_STT6_Put(p, VR_STT6_On(VR_STT6_PlayerX(stt6_lift), -p.mins_z));
		F (OFS_RETURN) = qc::VR_STT6_PlayerX (G->stt6_lift);
		QSETV (OFS_RETURN, qc::VR_STT6_On (F (OFS_RETURN), 0.0f - E (p)->mins.z));
		qc::VR_STT6_Put (Ent (p), QV (OFS_RETURN));
		// VR_STT6_Stage(2);
		qc::VR_STT6_Stage (2.0f);
		// return;
		return;
	}
	// if(stt6_stage == 2)
	if (G->stt6_stage == 2.0f)
	{
		// if(stt6_plat.state != STATE_TOP)
		if (E (G->stt6_plat)->state != qk::STATE_TOP)
		{
			// if(t > 15) { VR_STT6_Fail("timed out: never at its top"); VR_STT6_NextLift(); }
			if (t > 15.0f)
			{
				qc::VR_STT6_Fail (qstr::timed_out_never_at_its_top);
				qc::VR_STT6_NextLift ();
			}
			// return;
			return;
		}
		// stt6_wait = stt6_wait + 1;
		G->stt6_wait = G->stt6_wait + 1.0f;
		// if(stt6_wait < 3)
		if (G->stt6_wait < 3.0f)
		{
			// return;
			return;
		}
		// VR_STT6_Read("up");
		qc::VR_STT6_Read (qstr::up);
		// VR_STT6_Put(p, VR_STT6_Beside(stt6_lift));
		qc::VR_STT6_Put (Ent (p), qc::VR_STT6_Beside (G->stt6_lift));
		// VR_STT6_Stage(3);
		qc::VR_STT6_Stage (3.0f);
		// return;
		return;
	}
	// if(stt6_stage == 3)
	if (G->stt6_stage == 3.0f)
	{
		// if(stt6_plat.state != STATE_DOWN || stt6_plat.origin_z > stt6_plat.pos1_z - 24)
		if (E (G->stt6_plat)->state != G->QVR_HS_LEFT_SHOULDER_HOLSTER_ ||
		    E (G->stt6_plat)->origin.z > (E (G->stt6_plat)->pos1.z - 24.0f))
		{
			// if(t > 15) { VR_STT6_Fail("timed out: never came down"); VR_STT6_NextLift(); }
			if (t > 15.0f)
			{
				qc::VR_STT6_Fail (qstr::timed_out_never_came_down);
				qc::VR_STT6_NextLift ();
			}
			// return;
			return;
		}
		// VR_STT6_Put(p, VR_STT6_On(VR_STT6_PlayerX(stt6_lift), -p.mins_z));
		F (OFS_RETURN) = qc::VR_STT6_PlayerX (G->stt6_lift);
		QSETV (OFS_RETURN, qc::VR_STT6_On (F (OFS_RETURN), 0.0f - E (p)->mins.z));
		qc::VR_STT6_Put (Ent (p), QV (OFS_RETURN));
		// VR_STT6_Stage(4);
		qc::VR_STT6_Stage (4.0f);
		// return;
		return;
	}
	// if(stt6_stage == 4)
	if (G->stt6_stage == 4.0f)
	{
		// if(stt6_plat.state == STATE_DOWN)
		if (E (G->stt6_plat)->state == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
		{
			// if(t > 15) { VR_STT6_Fail("timed out: never at its bottom"); VR_STT6_NextLift(); }
			if (t > 15.0f)
			{
				qc::VR_STT6_Fail (qstr::timed_out_never_at_its_bottom);
				qc::VR_STT6_NextLift ();
			}
			// return;
			return;
		}
		// stt6_wait = stt6_wait + 1;
		G->stt6_wait = G->stt6_wait + 1.0f;
		// if(stt6_wait < 3)
		if (G->stt6_wait < 3.0f)
		{
			// return;
			return;
		}
		// VR_STT6_Read("down");
		qc::VR_STT6_Read (qstr::down);
		// VR_STT6_NextLift();
		qc::VR_STT6_NextLift ();
		// return;
		return;
	}
	// };
}

// vr_stealth_test6.qc:201
void VR_STT6_Start ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_STT6_Start);
	float t0;
	// stt6_lift = 0;
	G->stt6_lift = 0.0f;
	// VR_Test_BeginFlags("lifttest", VR_TEST_LOUD);
	qc::VR_Test_BeginFlags (qstr::lifttest, qk::VR_TEST_LOUD);
	// stt6_plat = world;
	G->stt6_plat = G->world;
	// stt6_m = world;
	G->stt6_m = G->world;
	// if(!cvar_hget(cvarh_vr_debug_lift))
	t0 = qbi::cvar_hget (G->cvarh_vr_debug_lift);
	if (!QI (t0))
	{
		// cvar_set("vr_debug_lift", "1"); // (2 kept: every frame logged)
		bi::cvar_set (qstr::vr_debug_lift, qstr::n1);
	}
	// VR_STT6_Stage(0);
	qc::VR_STT6_Stage (0.0f);
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_STT6_Mid ()
{
	float* const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_STT6_Mid (F (OFS_PARM0));
	QSETV (OFS_RETURN, r);
}
void VR_STT6_PlayerX ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_STT6_PlayerX (F (OFS_PARM0));
}
void VR_STT6_GruntX ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_STT6_GruntX (F (OFS_PARM0));
}
void VR_STT6_Beside ()
{
	float* const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_STT6_Beside (F (OFS_PARM0));
	QSETV (OFS_RETURN, r);
}
void VR_STT6_Name ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_STT6_Name (F (OFS_PARM0)).id ();
}
void VR_STT6_Stage ()
{
	float* const qg = qcvm->globals;
	qc::VR_STT6_Stage (F (OFS_PARM0));
	QCPP_DONEG ();
}
void VR_STT6_FindPlat ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_STT6_FindPlat (F (OFS_PARM0)).ofs ();
}
void VR_STT6_On ()
{
	float* const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_STT6_On (F (OFS_PARM0), F (OFS_PARM1));
	QSETV (OFS_RETURN, r);
}
void VR_STT6_Put ()
{
	float* const qg = qcvm->globals;
	qc::VR_STT6_Put (Ent (I (OFS_PARM0)), QV (OFS_PARM1));
	QCPP_DONEG ();
}
void VR_STT6_Read ()
{
	float* const qg = qcvm->globals;
	qc::VR_STT6_Read (game::Str (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_STT6_Fail ()
{
	float* const qg = qcvm->globals;
	qc::VR_STT6_Fail (game::Str (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_STT6_NextLift ()
{
	float* const qg = qcvm->globals;
	qc::VR_STT6_NextLift ();
	QCPP_DONEG ();
}
void VR_STT6_Frame ()
{
	float* const qg = qcvm->globals;
	qc::VR_STT6_Frame ();
	QCPP_DONEG ();
}
void VR_STT6_Start ()
{
	float* const qg = qcvm->globals;
	qc::VR_STT6_Start ();
	QCPP_DONEG ();
}
} // namespace qct

#endif // QVR_TESTS
