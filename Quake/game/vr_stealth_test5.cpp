// vr_stealth_test5.cpp -- the game code of QuakeC's vr_stealth_test5.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/vr_stealth.h"
#include "decls/combat.h"
#include "gview/vr_stealth_test5.h"
#include "game_fields.h"
#include "game_ent.h"

#ifdef QVR_TESTS

namespace
{
namespace fld
{
constexpr int flags = 76;
} // namespace fld
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_STT5_Home = 2198;
constexpr int VR_STT5_Yaw = 2199;
constexpr int VR_STT5_Get = 2200;
constexpr int VR_STT5_Find = 2201;
constexpr int VR_STT5_Reset = 2202;
constexpr int VR_STT5_State = 2203;
constexpr int VR_STT5_Check = 2204;
constexpr int VR_STT5_Frame = 2205;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm a {56272}; // "A"
constexpr game::StrImm alarm {56263}; // "alarm"
constexpr game::StrImm alarm_s_s {56262}; // "alarm_%s_%s"
constexpr game::StrImm alerted {56267}; // "alerted"
constexpr game::StrImm f {56274}; // "F"
constexpr game::StrImm hurt {56266}; // "hurt"
constexpr game::StrImm killed {56268}; // "killed"
constexpr game::StrImm n {56270}; // "N"
constexpr game::StrImm n0 {53525}; // "0"
constexpr game::StrImm not_on_vralert_a_grunt_missing {56264}; // "not on vralert (a grunt missing from its mark)"
constexpr game::StrImm s {56271}; // "S"
constexpr game::StrImm s_0f_units_off_its_post {56261}; // "%s, %.0f units off its post"
constexpr game::StrImm state_g_0_idle_1_alert {56259}; // "state %g (0 idle, 1 alert, 2 hostile), heard %g kind %g, ..."
constexpr game::StrImm stealthtest_alarm_done_1_failed_nl {56265}; // "stealthtest: alarm done, 1 failed\n"
constexpr game::StrImm stealthtest_alarm_done_g_failed_nl {56275}; // "stealthtest: alarm done, %g failed\n"
constexpr game::StrImm stealthtest_alarm_s_s_info_s {56260}; // "stealthtest:   alarm_%s_%s (info) %s\n"
constexpr game::StrImm v {56269}; // "V"
constexpr game::StrImm vr_stealth_light_force {53221}; // "vr_stealth_light_force"
constexpr game::StrImm w {56273}; // "W"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// vr_stealth_test5.qc:22
glm::vec3 VR_STT5_Home (float i)
{
	const FnFrame frame (fnum::VR_STT5_Home);
	if (i == 0.0f)
	{
		return glm::vec3 (0.0f, 128.0f, 24.0f);
	}
	if (i == 1.0f)
	{
		return glm::vec3 (-176.0f, 128.0f, 24.0f);
	}
	if (i == 2.0f)
	{
		return glm::vec3 (-640.0f, 128.0f, 24.0f);
	}
	if (i == 3.0f)
	{
		return glm::vec3 (0.0f, 320.0f, 24.0f);
	}
	if (i == 4.0f)
	{
		return glm::vec3 (256.0f, -96.0f, 24.0f);
	}
	return glm::vec3 (1152.0f, 232.0f, 24.0f);
}

// vr_stealth_test5.qc:32
float VR_STT5_Yaw (float i)
{
	const FnFrame frame (fnum::VR_STT5_Yaw);
	if (i == 1.0f)
	{
		return 180.0f;
	}
	if (i == 3.0f)
	{
		return 270.0f;
	}
	if (i == 4.0f)
	{
		return 90.0f;
	}
	if (i == 5.0f)
	{
		return 180.0f;
	}
	return 0.0f;
}

// vr_stealth_test5.qc:41
Ent VR_STT5_Get (float i)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_STT5_Get);
	if (i == 0.0f)
	{
		return G->stt5_v;
	}
	if (i == 1.0f)
	{
		return G->stt5_n;
	}
	if (i == 2.0f)
	{
		return G->stt5_s;
	}
	if (i == 3.0f)
	{
		return G->stt5_a;
	}
	if (i == 4.0f)
	{
		return G->stt5_w;
	}
	return G->stt5_f;
}

// vr_stealth_test5.qc:52
Ent VR_STT5_Find (glm::vec3 at)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_STT5_Find);
	int best = G->world.ofs ();
	float bd = 64.0f;
	int e = bi::findflags (G->world, fld::flags, qk::FL_MONSTER).ofs ();
	while (frame.turn () && e)
	{
		float d = qbi::vlen (E (e)->origin - at);
		if ((E (e)->health > 0.0f) && (d < bd))
		{
			bd = d;
			best = e;
		}
		e = bi::findflags (Ent (e), fld::flags, qk::FL_MONSTER).ofs ();
	}
	return Ent (best);
}

// vr_stealth_test5.qc:69
void VR_STT5_Reset ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_STT5_Reset);
	// (aihear: every grunt's foe cleared first: a Calm runs its stand, whose look about would see a grunt not yet
	// calmed still fighting him and join it: vr_stealth_share_fight)
	for (float j = 0.0f; j < 6.0f; j++)
	{
		const game::Ent g = qc::VR_STT5_Get (j);
		if (g)
		{
			Ent (g).set (&qfields::enemy, G->world);
		}
	}
	float i = 0.0f;
	while (frame.turn () && (i < 6.0f))
	{
		int m = qc::VR_STT5_Get (i).ofs ();
		bi::setorigin (Ent (m), qc::VR_STT5_Home (i));
		qc::VR_STT2_Calm (Ent (m), qc::VR_STT5_Yaw (i));
		Ent (m).set (&qfields::stl_heard, 0.0f);
		Ent (m).set (&qfields::stl_alert_time, -100.0f);
		i = i + 1.0f;
	}
	G->stt2_p.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	bi::setorigin (G->stt2_p, qk::stt5_booth);
	G->sight_entity = G->world;
	G->sight_entity_time = -100.0f;
}

// vr_stealth_test5.qc:86
float VR_STT5_State (Ent m)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_STT5_State);
	if (E (m)->enemy == G->stt2_p)
	{
		return 2.0f;
	}
	if ((E (m)->enemy == G->world) && (E (m)->stl_state == qk::STL_ALERT))
	{
		return 1.0f;
	}
	if (E (m)->enemy == G->world)
	{
		return 0.0f;
	}
	// (after something else)
	return 3.0f;
}

// vr_stealth_test5.qc:95
void VR_STT5_Check (game::Str xScene, game::Str xName, Ent m, float xWant)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_STT5_Check);
	float s = qc::VR_STT5_State (m);
	glm::vec3 cry = qc::VR_STT5_Home (0.0f) + glm::vec3 (0.0f, 0.0f, 25.0f);
	float t0 = E (m)->stl_heard > 0.0f;
	glm::vec3 v0 = E (m)->origin;
	float t1 = qbi::vlen (v0 - qc::VR_STT5_Home (0.0f));
	float t90 = qc::VR_Stealth_NoisePath (cry, m, G->stt5_v);
	int info = bi::sprintf (qstr::state_g_0_idle_1_alert, s, t0, E (m)->stl_heard_kind, t1, t90).id ();
	if (xWant < 0.0f)
	{
		bi::bprint (bi::sprintf (qstr::stealthtest_alarm_s_s_info_s, xScene, xName, info));
		return;
	}
	int ternary = xWant == 4.0f ? QI ((s == 1.0f) || (s == 2.0f)) : QI (s == xWant);
	float pass = QF (ternary);
	if (xWant == 5.0f)
	{
		v0 = E (m)->origin;
		float off = qbi::vlen (v0 - qc::VR_STT5_Home (3.0f));
		pass = ((s == 0.0f) || (s == 1.0f)) && (off < 24.0f);
		info = bi::sprintf (qstr::s_0f_units_off_its_post, info, off).id ();
	}
	qc::VR_STT2_Report (game::Str (QI (bi::sprintf (qstr::alarm_s_s, xScene, xName).bits ())), pass, game::Str (info));
}

// vr_stealth_test5.qc:117
void VR_STT5_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_STT5_Frame);
	int ternary, ternary_77503;
	int p = G->stt2_p.ofs ();
	float t = G->time - G->stt2_t0;
	if (G->stt2_stage == 0.0f)
	{
		G->stt5_v = qc::VR_STT5_Find (qc::VR_STT5_Home (0.0f));
		G->stt5_n = qc::VR_STT5_Find (qc::VR_STT5_Home (1.0f));
		G->stt5_s = qc::VR_STT5_Find (qc::VR_STT5_Home (2.0f));
		G->stt5_a = qc::VR_STT5_Find (qc::VR_STT5_Home (3.0f));
		G->stt5_w = qc::VR_STT5_Find (qc::VR_STT5_Home (4.0f));
		G->stt5_f = qc::VR_STT5_Find (qc::VR_STT5_Home (5.0f));
		if (QCPP_ENOT (G->stt5_v) || QCPP_ENOT (G->stt5_n) || QCPP_ENOT (G->stt5_s) || QCPP_ENOT (G->stt5_a) ||
		    QCPP_ENOT (G->stt5_w) || QCPP_ENOT (G->stt5_f))
		{
			qc::VR_STT2_Report (qstr::alarm, 0.0f, qstr::not_on_vralert_a_grunt_missing);
			bi::bprint (qstr::stealthtest_alarm_done_1_failed_nl);
			qc::VR_STT2_End ();
			return;
		}
		bi::cvar_set (qstr::vr_stealth_light_force, qstr::n0);
		G->stt5_scene = 0.0f;
		qc::VR_STT5_Reset ();
		qc::VR_STT2_Stage (1.0f);
		return;
	}
	if ((G->stt2_stage == 1.0f) && (t >= 0.5f))
	{
		if (G->stt5_scene == 0.0f)
		{
			qc::T_Damage (G->stt5_v, Ent (p), Ent (p), 10.0f);
		}
		else if (G->stt5_scene == 1.0f)
		{
			qc::VR_Stealth_Alert (G->stt5_v, E (p)->origin, qk::STL_A_GLIMPSE, 0.5f, 1.0f);
		}
		else
		{
			qc::T_Damage (G->stt5_v, Ent (p), Ent (p), E (G->stt5_v)->health + 100.0f);
		}
		qc::VR_STT2_Stage (2.0f);
		return;
	}
	if ((G->stt2_stage == 2.0f) && (t >= 1.5f))
	{
		if (G->stt5_scene == 0.0f)
		{
			ternary = qstr::hurt.id ();
		}
		else
		{
			if (G->stt5_scene == 1.0f)
			{
				ternary_77503 = qstr::alerted.id ();
			}
			else
			{
				ternary_77503 = qstr::killed.id ();
			}
			ternary = ternary_77503;
		}
		int sc = ternary;
		if (G->stt5_scene == 1.0f)
		{
			qc::VR_STT5_Check (game::Str (sc), qstr::v, G->stt5_v, 1.0f);
			qc::VR_STT5_Check (game::Str (sc), qstr::n, G->stt5_n, 1.0f);
			qc::VR_STT5_Check (game::Str (sc), qstr::s, G->stt5_s, -1.0f);
			qc::VR_STT5_Check (game::Str (sc), qstr::a, G->stt5_a, 5.0f);
			qc::VR_STT5_Check (game::Str (sc), qstr::w, G->stt5_w, -1.0f);
			qc::VR_STT5_Check (game::Str (sc), qstr::f, G->stt5_f, 0.0f);
		}
		else
		{
			qc::VR_STT5_Check (game::Str (sc), qstr::n, G->stt5_n, 2.0f);
			qc::VR_STT5_Check (game::Str (sc), qstr::s, G->stt5_s, 2.0f);
			qc::VR_STT5_Check (game::Str (sc), qstr::a, G->stt5_a, 5.0f);
			qc::VR_STT5_Check (game::Str (sc), qstr::w, G->stt5_w, 4.0f);
			qc::VR_STT5_Check (game::Str (sc), qstr::f, G->stt5_f, 0.0f);
		}
		G->stt5_scene = G->stt5_scene + 1.0f;
		if (G->stt5_scene > 2.0f)
		{
			bi::bprint (bi::sprintf (qstr::stealthtest_alarm_done_g_failed_nl, G->stt2_fails));
			qc::VR_STT2_End ();
			return;
		}
		qc::VR_STT5_Reset ();
		qc::VR_STT2_Stage (1.0f);
	}
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).

#endif // QVR_TESTS
