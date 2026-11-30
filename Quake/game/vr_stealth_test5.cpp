// vr_stealth_test5.cpp -- the game code of QuakeC's vr_stealth_test5.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "decls/vr_stealth.h"
#include "decls/combat.h"
#include "gview/vr_stealth_test5.h"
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
constexpr int flags = 76;
} // namespace fld
namespace qb
{
constexpr int findflags = 304;
constexpr int setorigin = 3;
constexpr int sprintf = 65;
constexpr int bprint = 21;
constexpr int cvar_set = 49;
} // namespace qb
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
using game::FnFrame;
using game::Ent;
} // namespace

namespace qc
{

// vr_stealth_test5.qc:22
glm::vec3 VR_STT5_Home (float i)
{
	const FnFrame frame (fnum::VR_STT5_Home, 2);
	// if(i == 0) { return '0 128 24'; }
	if (i == 0.0f)
	{
		return glm::vec3(0.0f, 128.0f, 24.0f);
	}
	// if(i == 1) { return '-176 128 24'; }
	if (i == 1.0f)
	{
		return glm::vec3(-176.0f, 128.0f, 24.0f);
	}
	// if(i == 2) { return '-640 128 24'; }
	if (i == 2.0f)
	{
		return glm::vec3(-640.0f, 128.0f, 24.0f);
	}
	// if(i == 3) { return '0 320 24'; }
	if (i == 3.0f)
	{
		return glm::vec3(0.0f, 320.0f, 24.0f);
	}
	// if(i == 4) { return '256 -96 24'; }
	if (i == 4.0f)
	{
		return glm::vec3(256.0f, -96.0f, 24.0f);
	}
	// return '1152 232 24';
	return glm::vec3(1152.0f, 232.0f, 24.0f);
}

// vr_stealth_test5.qc:32
float VR_STT5_Yaw (float i)
{
	const FnFrame frame (fnum::VR_STT5_Yaw, 2);
	// if(i == 1) { return 180; }
	if (i == 1.0f)
	{
		return 180.0f;
	}
	// if(i == 3) { return 270; }
	if (i == 3.0f)
	{
		return 270.0f;
	}
	// if(i == 4) { return 90; }
	if (i == 4.0f)
	{
		return 90.0f;
	}
	// if(i == 5) { return 180; }
	if (i == 5.0f)
	{
		return 180.0f;
	}
	// return 0;
	return 0.0f;
}

// vr_stealth_test5.qc:41
int VR_STT5_Get (float i)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_STT5_Get, 2);
	// if(i == 0) { return stt5_v; }
	if (i == 0.0f)
	{
		return G->stt5_v.ofs ();
	}
	// if(i == 1) { return stt5_n; }
	if (i == 1.0f)
	{
		return G->stt5_n.ofs ();
	}
	// if(i == 2) { return stt5_s; }
	if (i == 2.0f)
	{
		return G->stt5_s.ofs ();
	}
	// if(i == 3) { return stt5_a; }
	if (i == 3.0f)
	{
		return G->stt5_a.ofs ();
	}
	// if(i == 4) { return stt5_w; }
	if (i == 4.0f)
	{
		return G->stt5_w.ofs ();
	}
	// return stt5_f;
	return G->stt5_f.ofs ();
}

// vr_stealth_test5.qc:52
int VR_STT5_Find (glm::vec3 at)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_STT5_Find, 6);
	float bd, d;
	int best, e;
	// entity best = world;
	best = G->world.ofs ();
	// float bd = 64;
	bd = 64.0f;
	// for(entity e = findflags(world, flags, FL_MONSTER); e; e = findflags(e, flags, FL_MONSTER))
	e = QBUILTINI(qb::findflags, G->world, fld::flags, G->FL_MONSTER_);
	for (;;)
	{
		frame.loop (1);
		if (!e) break;
		// float d = vlen(e.origin - at);
		d = qbi::vlen(E(e)->origin - at);
		// if(e.health > 0 && d < bd)
		if ((E(e)->health > 0.0f) && (d < bd))
		{
			// bd = d;
			bd = d;
			// best = e;
			best = e;
		}
		// }
		e = QBUILTINI(qb::findflags, e, fld::flags, G->FL_MONSTER_);
	}
	// return best;
	return best;
}

// vr_stealth_test5.qc:69
void VR_STT5_Reset ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_STT5_Reset, 1);
	float i;
	int m;
	// (aihear: every grunt's foe cleared first: a Calm runs its stand, whose look about would see a grunt not yet
	// calmed still fighting him and join it: vr_stealth_share_fight)
	for (float j = 0.0f; j < 6.0f; j++)
	{
		const int g = qc::VR_STT5_Get(j);
		if (g)
		{
			Ent (g).set (&qfields::enemy, G->world);
		}
	}
	// for(float i = 0; i < 6; i++)
	i = 0.0f;
	for (;;)
	{
		frame.loop (2);
		if (!(i < 6.0f)) break;
		// entity m = VR_STT5_Get(i);
		m = qc::VR_STT5_Get(i);
		// setorigin(m, VR_STT5_Home(i));
		QSETV(OFS_RETURN, qc::VR_STT5_Home(i));
		QBUILTIN(qb::setorigin, m, QV(OFS_RETURN));
		// VR_STT2_Calm(m, VR_STT5_Yaw(i));
		F(OFS_RETURN) = qc::VR_STT5_Yaw(i);
		qc::VR_STT2_Calm(m, F(OFS_RETURN));
		// m.stl_heard = 0;
		Ent (m).set (&qfields::stl_heard, 0.0f);
		// m.stl_alert_time = -100;
		Ent (m).set (&qfields::stl_alert_time, -100.0f);
		// }
		i = i + 1.0f;
	}
	// stt2_p.velocity = '0 0 0';
	Ent (G->stt2_p).set (&qfields::velocity, glm::vec3(0.0f, 0.0f, 0.0f));
	// setorigin(stt2_p, stt5_booth);
	QBUILTIN(qb::setorigin, G->stt2_p, G->stt5_booth);
	// sight_entity = world;
	G->sight_entity = G->world;
	// sight_entity_time = -100;
	G->sight_entity_time = -100.0f;
	// };
}

// vr_stealth_test5.qc:86
float VR_STT5_State (int m)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_STT5_State, 3);
	float t1 = F(80712); // (read before written on a path: the VM's slot)
	int t0;
	// if(m.enemy == stt2_p) { return 2; }
	if (E(m)->enemy == G->stt2_p)
	{
		return 2.0f;
	}
	// if(m.enemy == world && m.stl_state == STL_ALERT) { return 1; }
	t0 = QI(E(m)->enemy == G->world);
	if (t0)
	{
		t1 = E(m)->stl_state == G->TRUE_;
	}
	if (QF(t0) && t1)
	{
		return 1.0f;
	}
	// if(m.enemy == world) { return 0; }
	if (E(m)->enemy == G->world)
	{
		return 0.0f;
	}
	// return 3; // (after something else)
	return 3.0f;
}

// vr_stealth_test5.qc:95
void VR_STT5_Check (int xScene, int xName, int m, float xWant)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_STT5_Check, 2);
	float s, pass, off, t0, t1;
	int info, ternary;
	glm::vec3 cry, v0;
	// float s = VR_STT5_State(m);
	s = qc::VR_STT5_State(m);
	// vector cry = VR_STT5_Home(0) + '0 0 25';
	cry = qc::VR_STT5_Home(0.0f) + glm::vec3(0.0f, 0.0f, 25.0f);
	// m.stl_heard > 0, m.stl_heard_kind, vlen(m.origin - VR_STT5_Home(0)), VR_Stealth_NoisePath(cry, m, stt5_v));
	t0 = E(m)->stl_heard > 0.0f;
	v0 = E(m)->origin;
	F(OFS_RETURN) = qbi::vlen(v0 - qc::VR_STT5_Home(0.0f));
	t1 = F(OFS_RETURN);
	F(OFS_RETURN) = qc::VR_Stealth_NoisePath(cry, m, G->stt5_v.ofs ());
	info = QBUILTINI(qb::sprintf, QSTR(56259, "state %g (0 idle, 1 alert, 2 hostile), heard %g kind %g, %.0..."), s, t0, E(m)->stl_heard_kind, t1, F(OFS_RETURN));
	// if(xWant < 0)
	if (xWant < 0.0f)
	{
		// bprint(sprintf("stealthtest:   alarm_%s_%s (info) %s\n", xScene, xName, info));
		QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(56260, "stealthtest:   alarm_%s_%s (info) %s\n"), xScene, xName, info));
		// return;
		return;
	}
	// float pass = (xWant == 4) ? (s == 1 || s == 2) : (s == xWant);
	if (xWant == 4.0f)
	{
		ternary = QI((s == 1.0f) || (s == 2.0f));
	}
	else
	{
		ternary = QI(s == xWant);
	}
	pass = QF(ternary);
	// if(xWant == 5)
	if (xWant == 5.0f)
	{
		// float off = vlen(m.origin - VR_STT5_Home(3));
		v0 = E(m)->origin;
		off = qbi::vlen(v0 - qc::VR_STT5_Home(3.0f));
		// pass = ((s == 0 || s == 1) && (off < 24));
		t0 = (s == 0.0f) || (s == 1.0f);
		pass = t0 && (off < 24.0f);
		// info = sprintf("%s, %.0f units off its post", info, off);
		info = QBUILTINI(qb::sprintf, QSTR(56261, "%s, %.0f units off its post"), info, off);
	}
	// VR_STT2_Report(sprintf("alarm_%s_%s", xScene, xName), pass, info);
	qc::VR_STT2_Report(QI(QBUILTINF(qb::sprintf, QSTR(56262, "alarm_%s_%s"), xScene, xName)), pass, info);
	// };
}

// vr_stealth_test5.qc:117
void VR_STT5_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_STT5_Frame, 4);
	float t, t0;
	int p, sc, ternary, ternary_77503;
	// entity p = stt2_p;
	p = G->stt2_p.ofs ();
	// float t = time - stt2_t0;
	t = G->time - G->stt2_t0;
	// if(stt2_stage == 0)
	if (G->stt2_stage == 0.0f)
	{
		// stt5_v = VR_STT5_Find(VR_STT5_Home(0));
		G->stt5_v = Ent (qc::VR_STT5_Find(qc::VR_STT5_Home(0.0f)));
		// stt5_n = VR_STT5_Find(VR_STT5_Home(1));
		G->stt5_n = Ent (qc::VR_STT5_Find(qc::VR_STT5_Home(1.0f)));
		// stt5_s = VR_STT5_Find(VR_STT5_Home(2));
		G->stt5_s = Ent (qc::VR_STT5_Find(qc::VR_STT5_Home(2.0f)));
		// stt5_a = VR_STT5_Find(VR_STT5_Home(3));
		G->stt5_a = Ent (qc::VR_STT5_Find(qc::VR_STT5_Home(3.0f)));
		// stt5_w = VR_STT5_Find(VR_STT5_Home(4));
		G->stt5_w = Ent (qc::VR_STT5_Find(qc::VR_STT5_Home(4.0f)));
		// stt5_f = VR_STT5_Find(VR_STT5_Home(5));
		G->stt5_f = Ent (qc::VR_STT5_Find(qc::VR_STT5_Home(5.0f)));
		// if(!stt5_v || !stt5_n || !stt5_s || !stt5_a || !stt5_w || !stt5_f)
		t0 = QCPP_ENOT(G->stt5_v) || QCPP_ENOT(G->stt5_n);
		t0 = t0 || QCPP_ENOT(G->stt5_s);
		t0 = t0 || QCPP_ENOT(G->stt5_a);
		t0 = t0 || QCPP_ENOT(G->stt5_w);
		if (t0 || QCPP_ENOT(G->stt5_f))
		{
			// VR_STT2_Report("alarm", FALSE, "not on vralert (a grunt missing from its mark)");
			qc::VR_STT2_Report(QSTR(56263, "alarm"), G->cVR_OffHand, QSTR(56264, "not on vralert (a grunt missing from its mark)"));
			// bprint("stealthtest: alarm done, 1 failed\n");
			QBUILTIN(qb::bprint, QSTR(56265, "stealthtest: alarm done, 1 failed\n"));
			// VR_STT2_End();
			qc::VR_STT2_End();
			// return;
			return;
		}
		// cvar_set("vr_stealth_light_force", "0");
		QBUILTIN(qb::cvar_set, QSTR(53221, "vr_stealth_light_force"), QSTR(53525, "0"));
		// stt5_scene = 0;
		G->stt5_scene = 0.0f;
		// VR_STT5_Reset();
		qc::VR_STT5_Reset();
		// VR_STT2_Stage(1);
		qc::VR_STT2_Stage(1.0f);
		// return;
		return;
	}
	// if(stt2_stage == 1 && t >= 0.5)
	if ((G->stt2_stage == 1.0f) && (t >= 0.5f))
	{
		// if(stt5_scene == 0)
		if (G->stt5_scene == 0.0f)
		{
			// T_Damage(stt5_v, p, p, 10);
			qc::T_Damage(G->stt5_v.ofs (), p, p, 10.0f);
			// else if(stt5_scene == 1)
		}
		else if (G->stt5_scene == 1.0f)
		{
			// VR_Stealth_Alert(stt5_v, p.origin, STL_A_GLIMPSE, 0.5, TRUE);
			qc::VR_Stealth_Alert(G->stt5_v.ofs (), E(p)->origin, G->MOVETYPE_BOUNCE_, 0.5f, G->TRUE_);
			// else
			// T_Damage(stt5_v, p, p, stt5_v.health + 100);
		}
		else
		{
			qc::T_Damage(G->stt5_v.ofs (), p, p, E(G->stt5_v)->health + 100.0f);
			// VR_STT2_Stage(2);
		}
		qc::VR_STT2_Stage(2.0f);
		// return;
		return;
	}
	// if(stt2_stage == 2 && t >= 1.5)
	if ((G->stt2_stage == 2.0f) && (t >= 1.5f))
	{
		// string sc = stt5_scene == 0 ? "hurt" : (stt5_scene == 1 ? "alerted" : "killed");
		if (G->stt5_scene == 0.0f)
		{
			ternary = QSTR(56266, "hurt");
		}
		else
		{
			if (G->stt5_scene == 1.0f)
			{
				ternary_77503 = QSTR(56267, "alerted");
			}
			else
			{
				ternary_77503 = QSTR(56268, "killed");
			}
			ternary = ternary_77503;
		}
		sc = ternary;
		// if(stt5_scene == 1)
		if (G->stt5_scene == 1.0f)
		{
			// VR_STT5_Check(sc, "V", stt5_v, 1);
			qc::VR_STT5_Check(sc, QSTR(56269, "V"), G->stt5_v.ofs (), 1.0f);
			// VR_STT5_Check(sc, "N", stt5_n, 1);
			qc::VR_STT5_Check(sc, QSTR(56270, "N"), G->stt5_n.ofs (), 1.0f);
			// VR_STT5_Check(sc, "S", stt5_s, -1);
			qc::VR_STT5_Check(sc, QSTR(56271, "S"), G->stt5_s.ofs (), -1.0f);
			// VR_STT5_Check(sc, "A", stt5_a, 5);
			qc::VR_STT5_Check(sc, QSTR(56272, "A"), G->stt5_a.ofs (), 5.0f);
			// VR_STT5_Check(sc, "W", stt5_w, -1);
			qc::VR_STT5_Check(sc, QSTR(56273, "W"), G->stt5_w.ofs (), -1.0f);
			// VR_STT5_Check(sc, "F", stt5_f, 0);
			qc::VR_STT5_Check(sc, QSTR(56274, "F"), G->stt5_f.ofs (), 0.0f);
			// else
			// VR_STT5_Check(sc, "N", stt5_n, 2);
		}
		else
		{
			qc::VR_STT5_Check(sc, QSTR(56270, "N"), G->stt5_n.ofs (), 2.0f);
			// VR_STT5_Check(sc, "S", stt5_s, 2);
			qc::VR_STT5_Check(sc, QSTR(56271, "S"), G->stt5_s.ofs (), 2.0f);
			// VR_STT5_Check(sc, "A", stt5_a, 5);
			qc::VR_STT5_Check(sc, QSTR(56272, "A"), G->stt5_a.ofs (), 5.0f);
			// VR_STT5_Check(sc, "W", stt5_w, 4);
			qc::VR_STT5_Check(sc, QSTR(56273, "W"), G->stt5_w.ofs (), 4.0f);
			// VR_STT5_Check(sc, "F", stt5_f, 0);
			qc::VR_STT5_Check(sc, QSTR(56274, "F"), G->stt5_f.ofs (), 0.0f);
			// stt5_scene = stt5_scene + 1;
		}
		G->stt5_scene = G->stt5_scene + 1.0f;
		// if(stt5_scene > 2)
		if (G->stt5_scene > 2.0f)
		{
			// bprint(sprintf("stealthtest: alarm done, %g failed\n", stt2_fails));
			QBUILTIN(qb::bprint, QBUILTINF(qb::sprintf, QSTR(56275, "stealthtest: alarm done, %g failed\n"), G->stt2_fails));
			// VR_STT2_End();
			qc::VR_STT2_End();
			// return;
			return;
		}
		// VR_STT5_Reset();
		qc::VR_STT5_Reset();
		// VR_STT2_Stage(1);
		qc::VR_STT2_Stage(1.0f);
	}
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_STT5_Home ()
{
	float *const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_STT5_Home (F(OFS_PARM0));
	QSETV(OFS_RETURN, r);
}
void VR_STT5_Yaw ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_STT5_Yaw (F(OFS_PARM0));
}
void VR_STT5_Get ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::VR_STT5_Get (F(OFS_PARM0));
}
void VR_STT5_Find ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::VR_STT5_Find (QV(OFS_PARM0));
}
void VR_STT5_Reset ()
{
	float *const qg = qcvm->globals;
	qc::VR_STT5_Reset ();
	QCPP_DONEG();
}
void VR_STT5_State ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_STT5_State (I(OFS_PARM0));
}
void VR_STT5_Check ()
{
	float *const qg = qcvm->globals;
	qc::VR_STT5_Check (I(OFS_PARM0), I(OFS_PARM1), I(OFS_PARM2), F(OFS_PARM3));
	QCPP_DONEG();
}
void VR_STT5_Frame ()
{
	float *const qg = qcvm->globals;
	qc::VR_STT5_Frame ();
	QCPP_DONEG();
}
} // namespace qct

#endif // QVR_TESTS
