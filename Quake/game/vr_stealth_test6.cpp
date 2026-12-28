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
namespace fld
{
constexpr int classname = 28;
} // namespace fld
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
	QCPP_FN (VR_STT6_Name);
	int ternary;
	// string(float i) VR_STT6_Name = { return i == 0 ? "plat7" : "plat22"; };
	if (i == 0.0f)
	{
		ternary = QS ("plat7").id ();
		return game::Str (ternary);
	}
	ternary = QS ("plat22").id ();
	return game::Str (ternary);
}

// vr_stealth_test6.qc:26
void VR_STT6_Stage (float xStage)
{
	QCPP_FN (VR_STT6_Stage);
	G->stt6_stage = xStage;
	G->stt6_t0 = G->time;
	G->stt6_wait = 0.0f;
}

// vr_stealth_test6.qc:34
Ent VR_STT6_FindPlat (float i)
{
	QCPP_FN (VR_STT6_FindPlat);
	glm::vec3 mid = qc::VR_STT6_Mid (i);
	int e = bi::find (G->world, fld::classname, QS ("plat")).ofs ();
	while (frame.turn () && e)
	{
		glm::vec3 c = (E (e)->absmin + E (e)->absmax) * 0.5f;
		if (qbi::fabs (c.x - mid.x) < 96.0f && qbi::fabs (c.y - mid.y) < 96.0f)
		{
			return Ent (e);
		}
		e = bi::find (Ent (e), fld::classname, QS ("plat")).ofs ();
	}
	return G->world;
}

// vr_stealth_test6.qc:49
glm::vec3 VR_STT6_On (float xOff, float xFeet)
{
	QCPP_ENTERF (2213);
	glm::vec3 mid = qc::VR_STT6_Mid (G->stt6_lift);
	float t4 = mid.x + xOff;
	float t5 = mid.y;
	float t6 = ((E (G->stt6_plat)->absmax.z - 1.0f) + xFeet) + 1.0f;
	I (OFS_RETURN + 0) = QI (t4);
	I (OFS_RETURN + 1) = QI (t5);
	I (OFS_RETURN + 2) = QI (t6);
	QCPP_LEAVE ();
	return QV (OFS_RETURN);
}

// vr_stealth_test6.qc:55
void VR_STT6_Put (Ent p, glm::vec3 at)
{
	QCPP_FN (VR_STT6_Put);
	p.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	p.set (&qfields::flags, E (p)->flags - (float)((int)E (p)->flags & (int)qk::FL_ONGROUND));
	bi::setorigin (p, at);
}

// vr_stealth_test6.qc:62
void VR_STT6_Read (game::Str xWay)
{
	QCPP_FN (VR_STT6_Read);
	float t1;
	int ternary_77506, ternary_77507, ternary_77508;
	float ps = qbi::cvar_hget (G->cvarh_vr_debug_lift_player);
	float ms = qbi::cvar_hget (G->cvarh_vr_debug_lift_monster);
	float es = qbi::cvar_hget (G->cvarh_vr_debug_lift_eye);
	float eyemax = 0.5f + (qbi::cvar_hget (G->cvarh_vr_enabled) != 0.0f ? G->stt6_speed * G->frametime : 0.0f);
	int lift = qc::VR_STT6_Name (G->stt6_lift).id ();
	float t0 = (ps > -900.0f) && (ps <= 0.5f);
	if (ps > -900.0f)
	{
		t1 = bi::sprintf (QS ("%.2f"), ps).bits ();
		ternary_77506 = QI (t1);
	}
	else
	{
		ternary_77506 = QS ("not measured").id ();
	}
	bi::sprintf (QS ("%s_%s_player %s"), lift, xWay, ternary_77506);
	qc::VR_Test_Check (t0, game::Str (QI (F (OFS_RETURN))));
	t0 = (es > -900.0f) && (es <= eyemax);
	if (es > -900.0f)
	{
		t1 = bi::sprintf (QS ("%.2f"), es).bits ();
		ternary_77507 = QI (t1);
	}
	else
	{
		ternary_77507 = QS ("not measured").id ();
	}
	bi::sprintf (QS ("%s_%s_eye %s (at most %.2f)"), lift, xWay, ternary_77507, eyemax);
	qc::VR_Test_Check (t0, game::Str (QI (F (OFS_RETURN))));
	t0 = (ms > -900.0f) && (ms <= 0.5f);
	if (ms > -900.0f)
	{
		t1 = bi::sprintf (QS ("%.2f"), ms).bits ();
		ternary_77508 = QI (t1);
	}
	else
	{
		ternary_77508 = QS ("not measured").id ();
	}
	bi::sprintf (QS ("%s_%s_monster %s"), lift, xWay, ternary_77508);
	qc::VR_Test_Check (t0, game::Str (QI (F (OFS_RETURN))));
	bi::cvar_set (QS ("vr_debug_lift_player"), QS ("-999"));
	bi::cvar_set (QS ("vr_debug_lift_monster"), QS ("-999"));
	bi::cvar_set (QS ("vr_debug_lift_eye"), QS ("-999"));
}

// vr_stealth_test6.qc:78
void VR_STT6_Fail (game::Str xWhy)
{
	QCPP_FN (VR_STT6_Fail);
	I (OFS_RETURN) = qc::VR_STT6_Name (G->stt6_lift).id ();
	bi::sprintf (QS ("%s %s"), F (OFS_RETURN), xWhy);
	qc::VR_Test_Check (0.0f, game::Str (QI (F (OFS_RETURN))));
}

// vr_stealth_test6.qc:84
void VR_STT6_NextLift ()
{
	QCPP_FN (VR_STT6_NextLift);
	qc::VR_STT2_Remove (G->stt6_m);
	G->stt6_m = G->world;
	QSETV (OFS_RETURN, qc::VR_STT6_Beside (G->stt6_lift));
	qc::VR_STT6_Put (G->stt2_p, QV (OFS_RETURN));
	G->stt6_lift = G->stt6_lift + 1.0f;
	if (G->stt6_lift > 1.0f)
	{
		bi::cvar_set (QS ("vr_debug_lift"), QS ("0"));
		qc::VR_Test_Verdict ();
		qc::VR_STT2_End ();
		return;
	}
	qc::VR_STT6_Stage (0.0f);
}

// vr_stealth_test6.qc:100
void VR_STT6_Frame ()
{
	QCPP_FN (VR_STT6_Frame);
	int p = G->stt2_p.ofs ();
	float t = G->time - G->stt6_t0;
	if (G->stt6_stage == 0.0f)
	{
		G->stt6_plat = qc::VR_STT6_FindPlat (G->stt6_lift);
		if (G->stt6_plat == G->world)
		{
			qc::VR_STT6_Fail (QS ("no plat"));
			qc::VR_STT6_NextLift ();
			return;
		}
		qc::VR_STT6_Put (Ent (p), qc::VR_STT6_Beside (G->stt6_lift));
		G->stt6_speed = E (G->stt6_plat)->speed;
		bi::cvar_set (QS ("vr_debug_lift_player"), QS ("-999"));
		bi::cvar_set (QS ("vr_debug_lift_eye"), QS ("-999"));
		bi::cvar_set (QS ("vr_debug_lift_monster"), QS ("-999"));
		qc::VR_STT6_Stage (1.0f);
		return;
	}
	if (G->stt6_stage == 1.0f)
	{
		if ((float)((int)E (p)->flags & (int)qk::FL_ONGROUND) && (E (p)->velocity.z == 0.0f))
		{
			G->stt6_wait = G->stt6_wait + 1.0f;
		}
		else
		{
			G->stt6_wait = 0.0f;
		}
		if (E (G->stt6_plat)->state != qk::STATE_BOTTOM ||
		    qvne (E (G->stt6_plat)->velocity, glm::vec3 (0.0f, 0.0f, 0.0f)) || (G->stt6_wait < 10.0f))
		{
			if (t > 15.0f)
			{
				qc::VR_STT6_Fail (QS ("timed out: never at its bottom"));
				qc::VR_STT6_NextLift ();
			}
			return;
		}
		G->stt6_m = qc::VR_STT2_Spawn (qc::VR_STT6_On (qc::VR_STT6_GruntX (G->stt6_lift), 24.0f), 180.0f, 0.0f);
		if (G->stt6_m == G->world)
		{
			qc::VR_STT6_Fail (QS ("no grunt"));
			qc::VR_STT6_NextLift ();
			return;
		}
		qc::VR_STT2_Calm (G->stt6_m, 180.0f);
		G->stt6_m.set (&qfields::flags, E (G->stt6_m)->flags - (float)((int)E (G->stt6_m)->flags & (int)qk::FL_ONGROUND));
		float t90 = qc::VR_STT6_PlayerX (G->stt6_lift);
		QSETV (OFS_RETURN, qc::VR_STT6_On (t90, 0.0f - E (p)->mins.z));
		qc::VR_STT6_Put (Ent (p), QV (OFS_RETURN));
		qc::VR_STT6_Stage (2.0f);
		return;
	}
	if (G->stt6_stage == 2.0f)
	{
		if (E (G->stt6_plat)->state != qk::STATE_TOP)
		{
			if (t > 15.0f)
			{
				qc::VR_STT6_Fail (QS ("timed out: never at its top"));
				qc::VR_STT6_NextLift ();
			}
			return;
		}
		G->stt6_wait = G->stt6_wait + 1.0f;
		if (G->stt6_wait < 3.0f)
		{
			return;
		}
		qc::VR_STT6_Read (QS ("up"));
		qc::VR_STT6_Put (Ent (p), qc::VR_STT6_Beside (G->stt6_lift));
		qc::VR_STT6_Stage (3.0f);
		return;
	}
	if (G->stt6_stage == 3.0f)
	{
		if (E (G->stt6_plat)->state != qk::STATE_DOWN || E (G->stt6_plat)->origin.z > (E (G->stt6_plat)->pos1.z - 24.0f))
		{
			if (t > 15.0f)
			{
				qc::VR_STT6_Fail (QS ("timed out: never came down"));
				qc::VR_STT6_NextLift ();
			}
			return;
		}
		float t91 = qc::VR_STT6_PlayerX (G->stt6_lift);
		QSETV (OFS_RETURN, qc::VR_STT6_On (t91, 0.0f - E (p)->mins.z));
		qc::VR_STT6_Put (Ent (p), QV (OFS_RETURN));
		qc::VR_STT6_Stage (4.0f);
		return;
	}
	if (G->stt6_stage == 4.0f)
	{
		if (E (G->stt6_plat)->state == qk::STATE_DOWN)
		{
			if (t > 15.0f)
			{
				qc::VR_STT6_Fail (QS ("timed out: never at its bottom"));
				qc::VR_STT6_NextLift ();
			}
			return;
		}
		G->stt6_wait = G->stt6_wait + 1.0f;
		if (G->stt6_wait < 3.0f)
		{
			return;
		}
		qc::VR_STT6_Read (QS ("down"));
		qc::VR_STT6_NextLift ();
		return;
	}
}

// vr_stealth_test6.qc:201
void VR_STT6_Start ()
{
	QCPP_FN (VR_STT6_Start);
	G->stt6_lift = 0.0f;
	qc::VR_Test_BeginFlags (QS ("lifttest"), qk::VR_TEST_LOUD);
	G->stt6_plat = G->world;
	G->stt6_m = G->world;
	if (!QI (qbi::cvar_hget (G->cvarh_vr_debug_lift)))
	{
		// (2 kept: every frame logged)
		bi::cvar_set (QS ("vr_debug_lift"), QS ("1"));
	}
	qc::VR_STT6_Stage (0.0f);
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).

#endif // QVR_TESTS
