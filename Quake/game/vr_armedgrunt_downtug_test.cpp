// vr_armedgrunt_downtug_test.cpp -- the game code of QuakeC's vr_armedgrunt_downtug_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "decls/vr_armedgrunt.h"
#include "decls/combat.h"
#include "decls/vr.h"
#include "decls/vr_armedgrunt_play.h"
#include "decls/vr_wpnholster.h"
#include "decls/weapons.h"
#include "gview/vr_armedgrunt_downtug_test.h"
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
constexpr int localcmd = 39;
constexpr int cvar_set = 49;
constexpr int setorigin = 3;
constexpr int sprintf = 65;
constexpr int strcat = 9630;
constexpr int ftos = 23;
constexpr int makevectors = 2;
constexpr int ragdollshovetopple = 161;
constexpr int ragdollfling = 173;
constexpr int isragdoll = 149;
constexpr int ragdollreach = 175;
constexpr int traceline = 15;
constexpr int hitmodel_segment = 210;
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_AGDT_MName = 21190;
constexpr int VR_AGDT_Point = 21191;
constexpr int VR_AGDT_PullName = 21192;
constexpr int VR_AGDT_Next = 21193;
constexpr int VR_AGDT_TryEnd = 21194;
constexpr int VR_AGDT_Down = 21195;
constexpr int VR_AGWS_Wid = 21196;
constexpr int VR_AGWS_SName = 21197;
constexpr int VR_AGWS_Fire = 21198;
constexpr int VR_AGWS_Frame = 21199;
constexpr int VR_AGDT_Frame = 21200;
} // namespace fnum
using game::FnFrame;
using game::Ent;
} // namespace

namespace qc
{

// vr_armedgrunt_downtug_test.qc:44
int VR_AGDT_MName (float m)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGDT_MName, 2);
	int ternary, ternary_77501, ternary_77502;
	// string(float m) VR_AGDT_MName = { return m == 0 ? "shove" : m == 1 ? "charge" : m == 2 ? "lift" : "judo"; };
	if (m == 0.0f)
	{
		ternary = QSTR(54550, "shove");
		return ternary;
	}
	if (m == 1.0f)
	{
		ternary_77501 = QSTR(63861, "charge");
	}
	else
	{
		if (m == 2.0f)
		{
			ternary_77502 = QSTR(72677, "lift");
		}
		else
		{
			ternary_77502 = QSTR(73727, "judo");
		}
		ternary_77501 = ternary_77502;
	}
	ternary = ternary_77501;
	return ternary;
}

// vr_armedgrunt_downtug_test.qc:45
float VR_AGDT_Point (float t)
{
	const FnFrame frame (fnum::VR_AGDT_Point, 2);
	float ternary, ternary_77501;
	// float(float t) VR_AGDT_Point = { return t == 0 ? 0.05 : t == 1 ? 0.25 : 0.85; };
	if (t == 0.0f)
	{
		ternary = 0.0500000007f;
		return ternary;
	}
	if (t == 1.0f)
	{
		ternary_77501 = 0.25f;
	}
	else
	{
		ternary_77501 = 0.850000024f;
	}
	ternary = ternary_77501;
	return ternary;
}

// vr_armedgrunt_downtug_test.qc:46
int VR_AGDT_PullName (float t)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGDT_PullName, 2);
	int ternary, ternary_77501;
	// string(float t) VR_AGDT_PullName = { return t == 0 ? "slow 0.6 m/s" : t == 1 ? "fast 3 m/s" : "step back 0.5 m/s"; };
	if (t == 0.0f)
	{
		ternary = QSTR(73728, "slow 0.6 m/s");
		return ternary;
	}
	if (t == 1.0f)
	{
		ternary_77501 = QSTR(73729, "fast 3 m/s");
	}
	else
	{
		ternary_77501 = QSTR(73730, "step back 0.5 m/s");
	}
	ternary = ternary_77501;
	return ternary;
}

// vr_armedgrunt_downtug_test.qc:50
float VR_AGDT_Next ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGDT_Next, 3);
	float t1 = F(87717); // (read before written on a path: the VM's slot)
	float a, b;
	bool t0;
	// vr_agdt_try = vr_agdt_try + 1;
s737734:
	frame.loop (3);
	G->vr_agdt_try = G->vr_agdt_try + 1.0f;
	// if(vr_agdt_try > 2)
	if (G->vr_agdt_try > 2.0f)
	{
		// vr_agdt_try = 0;
		G->vr_agdt_try = 0.0f;
		// vr_agdt_ph = vr_agdt_ph + 1;
		G->vr_agdt_ph = G->vr_agdt_ph + 1.0f;
	}
	// if(vr_agdt_ph > 1)
	if (G->vr_agdt_ph > 1.0f)
	{
		// vr_agdt_ph = 0;
		G->vr_agdt_ph = 0.0f;
		// vr_agdt_m = vr_agdt_m + 1;
		G->vr_agdt_m = G->vr_agdt_m + 1.0f;
	}
	// if(vr_agdt_m > 3)
	if (G->vr_agdt_m > 3.0f)
	{
		// return FALSE;
		return 0.0f;
	}
	// float a = cvar_hget(cvarh_scratch1), b = cvar_hget(cvarh_scratch2);
	a = qbi::cvar_hget(G->cvarh_scratch1);
	b = qbi::cvar_hget(G->cvarh_scratch2);
	// if((a <= 0 || vr_agdt_m == a - 1) && (b <= 0 || vr_agdt_ph == b - 1))
	t0 = a <= 0.0f;
	if (!t0)
	{
		t1 = G->vr_agdt_m == (a - 1.0f);
	}
	t0 = t0 || t1;
	if (t0)
	{
		t1 = b <= 0.0f || G->vr_agdt_ph == (b - 1.0f);
	}
	if (!(t0 && t1)) goto s737734;
	// return TRUE;
	return G->TRUE_;
}

// vr_armedgrunt_downtug_test.qc:78
void VR_AGDT_TryEnd (int p, int g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGDT_TryEnd, 2);
	float ternary;
	int t0;
	// if(g.vr_ag_tug_pl)
	if (E(g_)->vr_ag_tug_pl)
	{
		// VR_AG_TugEnd(g, FALSE, "test");
		qc::VR_AG_TugEnd(g_, G->cVR_OffHand, QSTR(54850, "test"));
	}
	// localcmd("-grabmain\n");
	QBUILTIN(qb::localcmd, QSTR(59186, "-grabmain\n"));
	// cvar_set("vr_mock_hand_pull", "0");
	QBUILTIN(qb::cvar_set, QSTR(52687, "vr_mock_hand_pull"), QSTR(53525, "0"));
	// cvar_set("vr_mock_hand_to_absolute", "0");
	QBUILTIN(qb::cvar_set, QSTR(72504, "vr_mock_hand_to_absolute"), QSTR(53525, "0"));
	// VR_AGPT_EmptyHand(p);
	qc::VR_AGPT_EmptyHand(p);
	// vr_agt_step = VR_AGDT_Next() ? 0 : 9;
	t0 = QI(qc::VR_AGDT_Next() != 0.0f);
	if (t0)
	{
		ternary = 0.0f;
	}
	else
	{
		ternary = 9.0f;
	}
	G->vr_agt_step = ternary;
	// };
}

// vr_armedgrunt_downtug_test.qc:93
void VR_AGDT_Down ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGDT_Down, 3);
	[[maybe_unused]] float r;
	float u, a, b, avg, ternary, t, there, ternary_77520, near_, tp, tug, hold, yours, speed, ternary_77538, ternary_77539, t0, t1, t5;
	int p, g_, s1, s2, name, ternary_77509, ternary_77510, ternary_77511, oldself, ternary_77518, ternary_77535, ternary_77536, outcome, ternary_77544, s1_77545, s2_77546, ternary_77547, ternary_77548;
	glm::vec3 back, pt, out, at, away, v0, v1;
	// entity p = vr_agt_player;
	p = G->vr_agt_player.ofs ();
	// entity g = vr_agt_grunt;
	g_ = G->vr_agt_grunt.ofs ();
	// float u = VRMetersToUnits();
	u = qc::VRMetersToUnits();
	// if(vr_agt_step == 0)
	if (G->vr_agt_step == 0.0f)
	{
		// if(vr_agdt_m == 0 && vr_agdt_ph == 0 && vr_agdt_try == 0 && vr_agdt_n + vr_agdt_nost == 0)
		t0 = (G->vr_agdt_m == 0.0f) && (G->vr_agdt_ph == 0.0f);
		t1 = G->vr_agdt_try == 0.0f;
		t0 = t0 && t1;
		if (QI(t0))
		{
			t1 = (G->vr_agdt_n + G->vr_agdt_nost) == 0.0f;
		}
		if (t0 && t1)
		{
			// vr_agdt_keep_scale = cvar_hget(cvarh_vr_agrunt_tug_downed_scale);
			G->vr_agdt_keep_scale = qbi::cvar_hget(G->cvarh_vr_agrunt_tug_downed_scale);
			// cvar_set("vr_agrunt_tug_downed_scale", "0");
			QBUILTIN(qb::cvar_set, QSTR(51457, "vr_agrunt_tug_downed_scale"), QSTR(53525, "0"));
			// vr_agdt_home = p.origin;
			G->vr_agdt_home = E(p)->origin;
			// float a = cvar_hget(cvarh_scratch1), b = cvar_hget(cvarh_scratch2);
			a = qbi::cvar_hget(G->cvarh_scratch1);
			b = qbi::cvar_hget(G->cvarh_scratch2);
			// if(!((a <= 0 || a == 1) && (b <= 0 || b == 1)))
			t1 = a == 1.0f;
			t0 = (a <= 0.0f) || t1;
			if (QI(t0))
			{
				t1 = (b <= 0.0f) || (b == 1.0f);
			}
			if (!(t0 && t1))
			{
				// vr_agdt_try = -1; // (the first wanted)
				G->vr_agdt_try = -1.0f;
				// if(!VR_AGDT_Next())
				t0 = qc::VR_AGDT_Next();
				if (!QI(t0))
				{
					// vr_agt_step = 9;
					G->vr_agt_step = 9.0f;
					// return;
					return;
				}
				// if(!cvar_hget(cvarh_vr_agrunt_debug))
			}
			t0 = qbi::cvar_hget(G->cvarh_vr_agrunt_debug);
			if (!QI(t0))
			{
				// cvar_set("vr_agrunt_debug", "0.5"); // (the engine's reading of the fist's gap: vr_agrunt_grab_gap)
				QBUILTIN(qb::cvar_set, QSTR(51260, "vr_agrunt_debug"), QSTR(58905, "0.5"));
			}
			// vr_agdt_keep_impact = cvar_hget(cvarh_vr_agrunt_fall_keep_impact);
			G->vr_agdt_keep_impact = qbi::cvar_hget(G->cvarh_vr_agrunt_fall_keep_impact);
			// cvar_set("vr_agrunt_fall_keep_impact", "100");
			QBUILTIN(qb::cvar_set, QSTR(51279, "vr_agrunt_fall_keep_impact"), QSTR(61166, "100"));
		}
		// p.flags = p.flags | FL_NOTARGET;
		Ent (p).set (&qfields::flags, (float)((int)E(p)->flags | (int)G->VR_HANDGUARD_MAIN_));
		// VR_AGPT_EmptyHand(p);
		qc::VR_AGPT_EmptyHand(p);
		// localcmd("-grabmain\n");
		QBUILTIN(qb::localcmd, QSTR(59186, "-grabmain\n"));
		// cvar_set("vr_mock_hand_pull", "0");
		QBUILTIN(qb::cvar_set, QSTR(52687, "vr_mock_hand_pull"), QSTR(53525, "0"));
		// cvar_set("vr_mock_hand_lift", "0");
		QBUILTIN(qb::cvar_set, QSTR(52686, "vr_mock_hand_lift"), QSTR(53525, "0"));
		// cvar_set("vr_mock_hand_to_absolute", "0");
		QBUILTIN(qb::cvar_set, QSTR(72504, "vr_mock_hand_to_absolute"), QSTR(53525, "0"));
		// cvar_set("vr_agrunt_disarm_yank", "0"); // (no grab before its press)
		QBUILTIN(qb::cvar_set, QSTR(51267, "vr_agrunt_disarm_yank"), QSTR(53525, "0"));
		// p.mainhand_lastgrabtime = time - 2;
		Ent (p).set (&qfields::mainhand_lastgrabtime, G->time - 2.0f);
		// p.mainhand_lastreleasetime = time - 1;
		Ent (p).set (&qfields::mainhand_lastreleasetime, G->time - 1.0f);
		// VR_AGPT_Clear();
		qc::VR_AGPT_Clear();
		// setorigin(p, vr_agdt_home);
		QBUILTIN(qb::setorigin, p, G->vr_agdt_home);
		// p.velocity = '0 0 0';
		Ent (p).set (&qfields::velocity, glm::vec3(0.0f, 0.0f, 0.0f));
		// vr_agt_grunt = g = VR_AGT_Spawn(WID_SHOTGUN, 80);
		I(OFS_RETURN) = qc::VR_AGT_Spawn(4.0f, 80.0f);
		g_ = I(OFS_RETURN);
		G->vr_agt_grunt = Ent (I(OFS_RETURN));
		// g.health = 400; // (a landing's impact damage never kills it)
		Ent (g_).set (&qfields::health, 400.0f);
		// vr_agdt_t0 = time;
		G->vr_agdt_t0 = G->time;
		// vr_agdt_still = 0;
		G->vr_agdt_still = 0.0f;
		// vr_agdt_wasdown = 0;
		G->vr_agdt_wasdown = 0.0f;
		// vr_agdt_tugged = 0;
		G->vr_agdt_tugged = 0.0f;
		// vr_agt_step = 1;
		G->vr_agt_step = 1.0f;
		// return;
		return;
	}
	// if(vr_agt_step == 9)
	if (G->vr_agt_step == 9.0f)
	{
		// float avg = vr_agdt_won > 0 ? vr_agdt_wonsum / vr_agdt_won : 0;
		if (G->vr_agdt_won > 0.0f)
		{
			ternary = G->vr_agdt_wonsum / G->vr_agdt_won;
		}
		else
		{
			ternary = 0.0f;
		}
		avg = ternary;
		// vr_agdt_yank, vr_agdt_won, avg);
		s1 = QBUILTINI(qb::sprintf, QSTR(73731, "downtug: %g/%g taken or let go (at once %g, won %g in %.2f s..."), G->vr_agdt_ok, G->vr_agdt_n, G->vr_agdt_yank, G->vr_agdt_won, avg);
		// string s2 = sprintf("let go %g; stuck %g, nothing %g):", vr_agdt_lost, vr_agdt_stuck, vr_agdt_none);
		s2 = QBUILTINI(qb::sprintf, QSTR(73732, "let go %g; stuck %g, nothing %g):"), G->vr_agdt_lost, G->vr_agdt_stuck, G->vr_agdt_none);
		// VR_AGT_Check(strcat(s1, s2), vr_agdt_stuck == 0 && vr_agdt_n > 0 && vr_agdt_ok >= vr_agdt_n * 0.8);
		QBUILTIN(qb::strcat, s1, s2);
		t1 = F(OFS_RETURN);
		t5 = G->vr_agdt_n > 0.0f;
		t0 = (G->vr_agdt_stuck == 0.0f) && t5;
		if (QI(t0))
		{
			t5 = G->vr_agdt_ok >= (G->vr_agdt_n * 0.800000012f);
		}
		qc::VR_AGT_Check(QI(t1), float(t0 && t5));
		// if(vr_agdt_nost > 0)
		if (G->vr_agdt_nost > 0.0f)
		{
			// VR_AGT_Print(sprintf("downtug: %g tries had no state (dropped its weapon, never got there)", vr_agdt_nost));
			qc::VR_AGT_Print(QI(QBUILTINF(qb::sprintf, QSTR(73733, "downtug: %g tries had no state (dropped its weapon, never go..."), G->vr_agdt_nost)));
		}
		// VR_AGPT_Clear();
		qc::VR_AGPT_Clear();
		// VR_AGPT_EmptyHand(p);
		qc::VR_AGPT_EmptyHand(p);
		// localcmd("-grabmain\n");
		QBUILTIN(qb::localcmd, QSTR(59186, "-grabmain\n"));
		// cvar_set("vr_mock_hand_to_absolute", "0");
		QBUILTIN(qb::cvar_set, QSTR(72504, "vr_mock_hand_to_absolute"), QSTR(53525, "0"));
		// cvar_set("vr_mock_hand_pull", "0");
		QBUILTIN(qb::cvar_set, QSTR(52687, "vr_mock_hand_pull"), QSTR(53525, "0"));
		// if(cvar_hget(cvarh_vr_agrunt_debug) == 0.5)
		t0 = qbi::cvar_hget(G->cvarh_vr_agrunt_debug) == 0.5f;
		if (QI(t0))
		{
			// cvar_set("vr_agrunt_debug", "0");
			QBUILTIN(qb::cvar_set, QSTR(51260, "vr_agrunt_debug"), QSTR(53525, "0"));
		}
		// cvar_set("vr_agrunt_disarm_yank", "1");
		QBUILTIN(qb::cvar_set, QSTR(51267, "vr_agrunt_disarm_yank"), QSTR(54853, "1"));
		// cvar_set("vr_agrunt_fall_keep_impact", ftos(vr_agdt_keep_impact));
		QBUILTIN(qb::ftos, G->vr_agdt_keep_impact);
		QBUILTIN(qb::cvar_set, QSTR(51279, "vr_agrunt_fall_keep_impact"), F(OFS_RETURN));
		// setorigin(p, vr_agdt_home);
		QBUILTIN(qb::setorigin, p, G->vr_agdt_home);
		// p.flags = p.flags - (p.flags & FL_NOTARGET);
		t0 = E(p)->flags - (float)((int)E(p)->flags & (int)G->VR_HANDGUARD_MAIN_);
		Ent (p).set (&qfields::flags, t0);
		// vr_agdt_m = 0;
		G->vr_agdt_m = 0.0f;
		// vr_agdt_ph = 0;
		G->vr_agdt_ph = 0.0f;
		// vr_agdt_try = 0;
		G->vr_agdt_try = 0.0f;
		// vr_agdt_ok = 0;
		G->vr_agdt_ok = 0.0f;
		// vr_agdt_n = 0;
		G->vr_agdt_n = 0.0f;
		// vr_agdt_stuck = 0;
		G->vr_agdt_stuck = 0.0f;
		// vr_agdt_none = 0;
		G->vr_agdt_none = 0.0f;
		// vr_agdt_nost = 0;
		G->vr_agdt_nost = 0.0f;
		// vr_agdt_won = 0;
		G->vr_agdt_won = 0.0f;
		// vr_agdt_yank = 0;
		G->vr_agdt_yank = 0.0f;
		// vr_agdt_lost = 0;
		G->vr_agdt_lost = 0.0f;
		// vr_agdt_wonsum = 0;
		G->vr_agdt_wonsum = 0.0f;
		// cvar_set("vr_agrunt_tug_downed_scale", ftos(vr_agdt_keep_scale));
		QBUILTIN(qb::ftos, G->vr_agdt_keep_scale);
		QBUILTIN(qb::cvar_set, QSTR(51457, "vr_agrunt_tug_downed_scale"), F(OFS_RETURN));
		// cvar_set("vr_agrunt_test", "0");
		QBUILTIN(qb::cvar_set, QSTR(51441, "vr_agrunt_test"), QSTR(53525, "0"));
		// return;
		return;
	}
	// string name = sprintf("downtug %s %s %s %s", VR_AGDT_MName(vr_agdt_m), vr_agdt_ph ? "getting-up" : "down",
	I(OFS_RETURN) = qc::VR_AGDT_MName(G->vr_agdt_m);
	t1 = F(OFS_RETURN);
	if (G->vr_agdt_ph != 0.0f)
	{
		ternary_77509 = QSTR(73735, "getting-up");
	}
	else
	{
		ternary_77509 = QSTR(54440, "down");
		// vr_agdt_try == 0 ? "stock" : vr_agdt_try == 1 ? "grip" : "barrel", VR_AGDT_PullName(vr_agdt_try));
	}
	if (G->vr_agdt_try == 0.0f)
	{
		ternary_77510 = QSTR(73736, "stock");
	}
	else
	{
		if (G->vr_agdt_try == 1.0f)
		{
			ternary_77511 = QSTR(72989, "grip");
		}
		else
		{
			ternary_77511 = QSTR(61311, "barrel");
		}
		ternary_77510 = ternary_77511;
	}
	I(OFS_RETURN) = qc::VR_AGDT_PullName(G->vr_agdt_try);
	name = QBUILTINI(qb::sprintf, QSTR(73734, "downtug %s %s %s %s"), t1, ternary_77509, ternary_77510, F(OFS_RETURN));
	// if(vr_agt_step == 1)
	if (G->vr_agt_step == 1.0f)
	{
		// if(!g.takedamage || time < vr_agdt_t0 + 0.3)
		t0 = !E(g_)->takedamage;
		if (!QI(t0))
		{
			t1 = G->time < (G->vr_agdt_t0 + 0.300000012f);
		}
		if (t0 || t1)
		{
			// return; // (started)
			return;
		}
		// makevectors('0 1 0' * g.angles_y);
		QBUILTIN(qb::makevectors, glm::vec3(0.0f, 1.0f, 0.0f) * E(g_)->angles.y);
		// vector back = v_forward * -1;
		back = G->v_forward * -1.0f;
		// float r = 0;
		r = 0.0f;
		// entity oldself = self;
		oldself = G->self.ofs ();
		// if(vr_agdt_m == 0)
		switch (qcpp_case(G->vr_agdt_m))
		{
		case 0:
			// VR_Knockdown_Start(g);
			qc::VR_Knockdown_Start(g_);
			// r = ragdollshovetopple(g, back, 1, FALSE, 40);
			r = QBUILTINF(qb::ragdollshovetopple, g_, back, 1.0f, G->cVR_OffHand, 40.0f);
			// else if(vr_agdt_m == 1)
			break;
		case 1:
			// r = VR_KdTrig_Bump(VR_KDT_TACKLE, g, p, cvar_hget(cvarh_vr_kdtrig_tackle_weight), back, 1, "the test's charge");
			F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_kdtrig_tackle_weight);
			r = qc::VR_KdTrig_Bump(G->FL_CLIENT_, g_, p, F(OFS_RETURN), back, 1.0f, QSTR(73467, "the test's charge"));
			// else if(vr_agdt_m == 2)
			break;
		case 2:
			// self = p;
			G->self = Ent (p);
			// r = VR_FoeGrab_Lift(g, cvar_hget(cvarh_vr_foegrab_lift_up), 1);
			F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_foegrab_lift_up);
			r = qc::VR_FoeGrab_Lift(g_, F(OFS_RETURN), 1.0f);
			// self = oldself;
			G->self = Ent (oldself);
			// else
			// self = p;
			break;
		default:
			G->self = Ent (p);
			// r = VR_FoeGrab_Throw(g, g.angles_y + 90, -1);
			r = qc::VR_FoeGrab_Throw(g_, E(g_)->angles.y + 90.0f, -1.0f);
			// self = oldself;
			G->self = Ent (oldself);
			// vr_agdt_t0 = time;
			break;
		}
		G->vr_agdt_t0 = G->time;
		// vr_agt_step = 2;
		G->vr_agt_step = 2.0f;
		// return;
		return;
	}
	// float t = time - vr_agdt_t0;
	t = G->time - G->vr_agdt_t0;
	// if(vr_agt_step == 2)
	if (G->vr_agt_step == 2.0f)
	{
		// if(vr_agdt_m == 2 && t >= 0.35 && t - frametime < 0.35)
		t1 = t >= 0.349999994f;
		if (((G->vr_agdt_m == 2.0f) && t1) && (t - G->frametime) < 0.349999994f)
		{
			// ragdollfling(g, '0 0 -1' * u); // (let go: down onto the floor)
			QBUILTIN(qb::ragdollfling, g_, glm::vec3(0.0f, 0.0f, -1.0f) * u);
		}
		// if(g.vr_knockdown)
		if (E(g_)->vr_knockdown != 0.0f)
		{
			// vr_agdt_wasdown = 1;
			G->vr_agdt_wasdown = 1.0f;
		}
		// if(!g.vr_ag_prop || t > 10 || (t > 2 && !vr_agdt_wasdown))
		t1 = t > 10.0f;
		t0 = QCPP_ENOT(E(g_)->vr_ag_prop) || t1;
		if (!QI(t0))
		{
			t1 = (t > 2.0f) && (!G->vr_agdt_wasdown);
		}
		if (t0 || t1)
		{
			// VR_AGT_Print(sprintf("%s: no state (%s; down %g, knockdown %g, %.1f s)", name, g.vr_ag_prop ? "never got there" :
			if (E(g_)->vr_ag_prop)
			{
				ternary_77518 = QSTR(72997, "never got there");
				// "it dropped its weapon", vr_agdt_wasdown, g.vr_knockdown, t));
			}
			else
			{
				ternary_77518 = QSTR(72998, "it dropped its weapon");
			}
			qc::VR_AGT_Print(QI(QBUILTINF(qb::sprintf, QSTR(73737, "%s: no state (%s; down %g, knockdown %g, %.1f s)"), name, ternary_77518, G->vr_agdt_wasdown, E(g_)->vr_knockdown, t)));
			// vr_agdt_nost = vr_agdt_nost + 1;
			G->vr_agdt_nost = G->vr_agdt_nost + 1.0f;
			// VR_AGDT_TryEnd(p, g);
			qc::VR_AGDT_TryEnd(p, g_);
			// return;
			return;
		}
		// float there = FALSE;
		there = 0.0f;
		// if(vr_agdt_ph == 0)
		if (G->vr_agdt_ph == 0.0f)
		{
			// vr_agdt_still = (g.vr_knockdown == 1 && vlen(g.vr_ag_fall_v) < VR_AGDT_STILL && t > 0.5) ? vr_agdt_still + 1 : 0;
			t0 = E(g_)->vr_knockdown == 1.0f;
			if (QI(t0))
			{
				t1 = qbi::vlen(E(g_)->vr_ag_fall_v) < G->IID_LAVA_NAILGUN_;
			}
			t0 = t0 && t1;
			if (t0 && (t > 0.5f))
			{
				ternary_77520 = G->vr_agdt_still + 1.0f;
			}
			else
			{
				ternary_77520 = 0.0f;
			}
			G->vr_agdt_still = ternary_77520;
			// there = vr_agdt_still >= 15;
			there = G->vr_agdt_still >= 15.0f;
			// else
			// there = (vr_agdt_wasdown && (g.vr_knockdown == 2 || !g.vr_knockdown)); // (its get-up begun, or just up)
		}
		else
		{
			t0 = G->vr_agdt_wasdown != 0.0f;
			if (QI(t0))
			{
				t0 = E(g_)->vr_knockdown == 2.0f;
				if (!QI(t0))
				{
					t1 = !E(g_)->vr_knockdown;
				}
				t0 = t0 || t1;
			}
			there = G->vr_agdt_wasdown && t0;
			// if(!there)
		}
		if (!QI(there))
		{
			// return;
			return;
		}
		// vr_agdt_kd0 = g.vr_knockdown;
		G->vr_agdt_kd0 = E(g_)->vr_knockdown;
		// VR_AG_WeaponLine(g.vr_ag_prop);
		qc::VR_AG_WeaponLine(QI(E(g_)->vr_ag_prop.bits ()));
		// vector pt = vr_ag_wa + (vr_ag_wb - vr_ag_wa) * VR_AGDT_Point(vr_agdt_try);
		v0 = G->vr_ag_wb - G->vr_ag_wa;
		v0 = v0 * qc::VR_AGDT_Point(G->vr_agdt_try);
		pt = G->vr_ag_wa + v0;
		// vector out = pt - g.origin;
		out = pt - E(g_)->origin;
		// out_z = 0;
		out.z = 0.0f;
		// if(vlen(out) < 1)
		t0 = qbi::vlen(out) < 1.0f;
		if (QI(t0))
		{
			// out = vr_agdt_home - g.origin;
			out = G->vr_agdt_home - E(g_)->origin;
			// out_z = 0;
			out.z = 0.0f;
		}
		// vector at = pt + normalize(out) * 28;
		v0 = qbi::normalize(out) * 28.0f;
		at = pt + v0;
		// at_z = p.origin_z;
		at.z = E(p)->origin.z;
		// setorigin(p, at);
		QBUILTIN(qb::setorigin, p, at);
		// p.velocity = '0 0 0';
		Ent (p).set (&qfields::velocity, glm::vec3(0.0f, 0.0f, 0.0f));
		// cvar_set("vr_mock_hand_to_absolute", "1");
		QBUILTIN(qb::cvar_set, QSTR(72504, "vr_mock_hand_to_absolute"), QSTR(54853, "1"));
		// vr_agdt_track = 0;
		G->vr_agdt_track = 0.0f;
		// vr_agt_step = 3;
		G->vr_agt_step = 3.0f;
		// return;
		return;
	}
	// if(vr_agt_step == 3)
	if (G->vr_agt_step == 3.0f)
	{
		// if(!g.vr_ag_prop)
		if (!E(g_)->vr_ag_prop)
		{
			// VR_AGT_Print(sprintf("%s: no state (its weapon gone before the press)", name));
			qc::VR_AGT_Print(QI(QBUILTINF(qb::sprintf, QSTR(73738, "%s: no state (its weapon gone before the press)"), name)));
			// vr_agdt_nost = vr_agdt_nost + 1;
			G->vr_agdt_nost = G->vr_agdt_nost + 1.0f;
			// VR_AGDT_TryEnd(p, g);
			qc::VR_AGDT_TryEnd(p, g_);
			// return;
			return;
		}
		// localcmd(sprintf("vr_mock_hand_to main agweaponpalm %g 0 either\n", VR_AGDT_Point(vr_agdt_try)));
		F(OFS_RETURN) = qc::VR_AGDT_Point(G->vr_agdt_try);
		QBUILTIN(qb::localcmd, QBUILTINF(qb::sprintf, QSTR(73004, "vr_mock_hand_to main agweaponpalm %g 0 either\n"), F(OFS_RETURN)));
		// vr_agdt_track = vr_agdt_track + 1;
		G->vr_agdt_track = G->vr_agdt_track + 1.0f;
		// VR_AG_WeaponLine(g.vr_ag_prop);
		qc::VR_AG_WeaponLine(QI(E(g_)->vr_ag_prop.bits ()));
		// float near = VR_AG_SegDist(p.handpos, p.handpos, vr_ag_wa, vr_ag_wb) <= 5;
		near_ = qc::VR_AG_SegDist(E(p)->handpos, E(p)->handpos, G->vr_ag_wa, G->vr_ag_wb) <= 5.0f;
		// if(vr_agdt_track < 12 || (!near && vr_agdt_track < 90))
		t0 = G->vr_agdt_track < 12.0f;
		if (!QI(t0))
		{
			t1 = (!near_) && (G->vr_agdt_track < 90.0f);
		}
		if (t0 || t1)
		{
			// return;
			return;
		}
		// if(!near)
		if (!QI(near_))
		{
			// VR_AG_SegDist(p.handpos, p.handpos, vr_ag_wa, vr_ag_wb)));
			F(OFS_RETURN) = qc::VR_AG_SegDist(E(p)->handpos, E(p)->handpos, G->vr_ag_wa, G->vr_ag_wb);
			qc::VR_AGT_Print(QI(QBUILTINF(qb::sprintf, QSTR(73739, "%s: no state (the hand never got onto it: %.1f units off)"), name, F(OFS_RETURN))));
			// vr_agdt_nost = vr_agdt_nost + 1;
			G->vr_agdt_nost = G->vr_agdt_nost + 1.0f;
			// VR_AGDT_TryEnd(p, g);
			qc::VR_AGDT_TryEnd(p, g_);
			// return;
			return;
		}
		// vr_agdt_kd1 = g.vr_knockdown;
		G->vr_agdt_kd1 = E(g_)->vr_knockdown;
		// vr_agdt_rag1 = isragdoll(g);
		G->vr_agdt_rag1 = QBUILTINF(qb::isragdoll, g_);
		// cvar_set("vr_agrunt_disarm_yank", "1");
		QBUILTIN(qb::cvar_set, QSTR(51267, "vr_agrunt_disarm_yank"), QSTR(54853, "1"));
		// localcmd("+grabmain\n");
		QBUILTIN(qb::localcmd, QSTR(59145, "+grabmain\n"));
		// vr_agdt_press = time;
		G->vr_agdt_press = G->time;
		// vr_ag_tug_why = "";
		G->vr_ag_tug_why = game::Str (QSTR(53425, ""));
		// vr_agt_step = 4;
		G->vr_agt_step = 4.0f;
		// return;
		return;
	}
	// float tp = time - vr_agdt_press;
	tp = G->time - G->vr_agdt_press;
	// float tug = g.vr_ag_tug_pl == p;
	tug = E(g_)->vr_ag_tug_pl.ofs () == p;
	// float hold = ragdollreach(p, cVR_MainHand) >= 0;
	hold = QBUILTINF(qb::ragdollreach, p, G->TRUE_) >= 0.0f;
	// float yours = p.weapon == WID_SHOTGUN;
	yours = E(p)->weapon == 4.0f;
	// if(tug)
	if (tug != 0.0f)
	{
		// vr_agdt_tugged = 1;
		G->vr_agdt_tugged = 1.0f;
	}
	// if(cvar_hget(cvarh_vr_agrunt_debug) >= 1 && tp < 0.06)
	t0 = qbi::cvar_hget(G->cvarh_vr_agrunt_debug) >= 1.0f;
	if (t0 && (tp < 0.0599999987f))
	{
		// p.mainhand_held ? p.mainhand_held.classname : "nothing", g.vr_ag_prop ? "held" : "gone", tug, vr_ag_tug_why));
		if (E(p)->mainhand_held)
		{
			ternary_77535 = E(E(p)->mainhand_held)->classname.id ();
		}
		else
		{
			ternary_77535 = QSTR(54842, "nothing");
		}
		if (E(g_)->vr_ag_prop)
		{
			ternary_77536 = QSTR(54759, "held");
		}
		else
		{
			ternary_77536 = QSTR(57367, "gone");
		}
		qc::VR_AGT_Print(QI(QBUILTINF(qb::sprintf, QSTR(73740, "downtug %.3f s: your weapon %g, your hand holds %s, its weap..."), tp, E(p)->weapon, ternary_77535, ternary_77536, tug, G->vr_ag_tug_why)));
	}
	// if(tp > 0.05)
	if (tp > 0.0500000007f)
	{
		// float speed = vr_agdt_try == 0 ? 0.6 : vr_agdt_try == 1 ? 3 : 0;
		if (G->vr_agdt_try == 0.0f)
		{
			ternary_77538 = 0.600000024f;
		}
		else
		{
			if (G->vr_agdt_try == 1.0f)
			{
				ternary_77539 = 3.0f;
			}
			else
			{
				ternary_77539 = 0.0f;
			}
			ternary_77538 = ternary_77539;
		}
		speed = ternary_77538;
		// cvar_set("vr_mock_hand_pull", ftos(min(1, (tp - 0.05) * speed)));
		QBUILTIN(qb::ftos, qbi::min_(1.0f, (tp - 0.0500000007f) * speed));
		QBUILTIN(qb::cvar_set, QSTR(52687, "vr_mock_hand_pull"), F(OFS_RETURN));
		// if(vr_agdt_try == 2 && tp < 2.05)
		if ((G->vr_agdt_try == 2.0f) && (tp < 2.04999995f))
		{
			// vector away = p.origin - g.origin;
			away = E(p)->origin - E(g_)->origin;
			// away_z = 0;
			away.z = 0.0f;
			// setorigin(p, p.origin + normalize(away) * 0.5 * frametime * u);
			v0 = E(p)->origin;
			v1 = qbi::normalize(away) * 0.5f;
			QBUILTIN(qb::setorigin, p, v0 + ((v1 * G->frametime) * u));
		}
		// string outcome = "";
	}
	outcome = QSTR(53425, "");
	// if(yours)
	if (yours != 0.0f)
	{
		// outcome = vr_agdt_tugged ? "won" : "yours at once";
		if (G->vr_agdt_tugged != 0.0f)
		{
			ternary_77544 = QSTR(71804, "won");
		}
		else
		{
			ternary_77544 = QSTR(73007, "yours at once");
		}
		outcome = ternary_77544;
		// else if(!tug && !hold && tp > 0.15 && vr_agdt_tugged)
	}
	else
	{
		t0 = (!tug) && (!hold);
		if ((t0 && (tp > 0.150000006f)) && G->vr_agdt_tugged)
		{
			// outcome = "let go";
			outcome = QSTR(53514, "let go");
			// else if(!tug && !hold && tp > 0.3 && !vr_agdt_tugged)
		}
		else
		{
			t0 = (!tug) && (!hold);
			t0 = t0 && (tp > 0.300000012f);
			if (t0 && (!G->vr_agdt_tugged))
			{
				// outcome = "nothing";
				outcome = QSTR(54842, "nothing");
				// else if(tp > 7 && !tug && !g.vr_ag_prop)
			}
			else
			{
				t1 = !tug;
				if (((tp > 7.0f) && t1) && QCPP_ENOT(E(g_)->vr_ag_prop))
				{
					// outcome = "took its body";
					outcome = QSTR(73741, "took its body");
					// else if(tp > 7)
				}
				else if (tp > 7.0f)
				{
					// outcome = "STUCK";
					outcome = QSTR(73009, "STUCK");
				}
				// if(outcome == "")
			}
		}
	}
	if (QCPP_SEQ(outcome, QSTR(53425, "")))
	{
		// return;
		return;
	}
	// string s1 = sprintf("%s: %s after %.2f s (%s; tug %g, hold %g; ", name, outcome, tp, vr_ag_tug_why, tug, hold);
	s1_77545 = QBUILTINI(qb::sprintf, QSTR(73742, "%s: %s after %.2f s (%s; tug %g, hold %g; "), name, outcome, tp, G->vr_ag_tug_why, tug, hold);
	// g.vr_ag_prop ? "held" : "gone");
	if (E(g_)->vr_ag_prop)
	{
		ternary_77547 = QSTR(54759, "held");
	}
	else
	{
		ternary_77547 = QSTR(57367, "gone");
	}
	s2_77546 = QBUILTINI(qb::sprintf, QSTR(73743, "knockdown %g, at the press %g, ragdoll %g; its weapon %s, "), G->vr_agdt_kd0, G->vr_agdt_kd1, G->vr_agdt_rag1, ternary_77547);
	// VR_AGT_Print(strcat(strcat(s1, s2), sprintf("your hand holds %s)", p.mainhand_held ? p.mainhand_held.classname :
	QBUILTIN(qb::strcat, s1_77545, s2_77546);
	t1 = F(OFS_RETURN);
	if (E(p)->mainhand_held)
	{
		ternary_77548 = E(E(p)->mainhand_held)->classname.id ();
		// "nothing")));
	}
	else
	{
		ternary_77548 = QSTR(54842, "nothing");
	}
	QBUILTIN(qb::sprintf, QSTR(73744, "your hand holds %s)"), ternary_77548);
	qc::VR_AGT_Print(QI(QBUILTINF(qb::strcat, t1, F(OFS_RETURN))));
	// vr_agdt_n = vr_agdt_n + 1;
	G->vr_agdt_n = G->vr_agdt_n + 1.0f;
	// if(outcome == "won") { vr_agdt_won = vr_agdt_won + 1; vr_agdt_wonsum = vr_agdt_wonsum + tp; vr_agdt_ok = vr_agdt_ok + 1; }
	if (QCPP_SEQ(outcome, QSTR(71804, "won")))
	{
		G->vr_agdt_won = G->vr_agdt_won + 1.0f;
		G->vr_agdt_wonsum = G->vr_agdt_wonsum + tp;
		G->vr_agdt_ok = G->vr_agdt_ok + 1.0f;
		// else if(outcome == "yours at once") { vr_agdt_yank = vr_agdt_yank + 1; vr_agdt_ok = vr_agdt_ok + 1; }
	}
	else if (QCPP_SEQ(outcome, QSTR(73007, "yours at once")))
	{
		G->vr_agdt_yank = G->vr_agdt_yank + 1.0f;
		G->vr_agdt_ok = G->vr_agdt_ok + 1.0f;
		// else if(outcome == "let go") { vr_agdt_lost = vr_agdt_lost + 1; vr_agdt_ok = vr_agdt_ok + 1; }
	}
	else if (QCPP_SEQ(outcome, QSTR(53514, "let go")))
	{
		G->vr_agdt_lost = G->vr_agdt_lost + 1.0f;
		G->vr_agdt_ok = G->vr_agdt_ok + 1.0f;
		// else if(outcome == "STUCK") { vr_agdt_stuck = vr_agdt_stuck + 1; }
	}
	else if (QCPP_SEQ(outcome, QSTR(73009, "STUCK")))
	{
		G->vr_agdt_stuck = G->vr_agdt_stuck + 1.0f;
		// else { vr_agdt_none = vr_agdt_none + 1; }
	}
	else
	{
		G->vr_agdt_none = G->vr_agdt_none + 1.0f;
		// VR_AGDT_TryEnd(p, g);
	}
	qc::VR_AGDT_TryEnd(p, g_);
	// };
}

// vr_armedgrunt_downtug_test.qc:392
float VR_AGWS_Wid (float c)
{
	const FnFrame frame (fnum::VR_AGWS_Wid, 2);
	float ternary, ternary_77501, ternary_77502, ternary_77503, ternary_77504;
	// return c == 0 ? WID_SHOTGUN : c == 1 ? WID_NAILGUN : c == 2 ? WID_AXE : c == 3 ? WID_SWORD : c == 4 ? WID_CHAINSAW :
	if (c == 0.0f)
	{
		ternary = 4.0f;
		// WID_SUPER_SHOTGUN;
		return ternary;
	}
	// return c == 0 ? WID_SHOTGUN : c == 1 ? WID_NAILGUN : c == 2 ? WID_AXE : c == 3 ? WID_SWORD : c == 4 ? WID_CHAINSAW :
	if (c == 1.0f)
	{
		ternary_77501 = 6.0f;
	}
	else
	{
		if (c == 2.0f)
		{
			ternary_77502 = 2.0f;
		}
		else
		{
			if (c == 3.0f)
			{
				ternary_77503 = 13.0f;
			}
			else
			{
				if (c == 4.0f)
				{
					ternary_77504 = 14.0f;
					// WID_SUPER_SHOTGUN;
				}
				else
				{
					ternary_77504 = 5.0f;
				}
				ternary_77503 = ternary_77504;
			}
			ternary_77502 = ternary_77503;
		}
		ternary_77501 = ternary_77502;
	}
	ternary = ternary_77501;
	return ternary;
}

// vr_armedgrunt_downtug_test.qc:397
int VR_AGWS_SName (float s)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGWS_SName, 2);
	int ternary, ternary_77501, ternary_77502, ternary_77503, ternary_77504;
	// return s == 0 ? "pellet" : s == 1 ? "revolver slug" : s == 2 ? "nail" : s == 3 ? "super shotgun (14 pellets)" :
	if (s == 0.0f)
	{
		ternary = QSTR(60452, "pellet");
		// s == 4 ? "pellet at its head" : "nail at its head";
		return ternary;
	}
	// return s == 0 ? "pellet" : s == 1 ? "revolver slug" : s == 2 ? "nail" : s == 3 ? "super shotgun (14 pellets)" :
	if (s == 1.0f)
	{
		ternary_77501 = QSTR(73745, "revolver slug");
	}
	else
	{
		if (s == 2.0f)
		{
			ternary_77502 = QSTR(57641, "nail");
		}
		else
		{
			if (s == 3.0f)
			{
				ternary_77503 = QSTR(73746, "super shotgun (14 pellets)");
				// s == 4 ? "pellet at its head" : "nail at its head";
			}
			else
			{
				if (s == 4.0f)
				{
					ternary_77504 = QSTR(73747, "pellet at its head");
				}
				else
				{
					ternary_77504 = QSTR(73748, "nail at its head");
				}
				ternary_77503 = ternary_77504;
			}
			ternary_77502 = ternary_77503;
		}
		ternary_77501 = ternary_77502;
	}
	ternary = ternary_77501;
	return ternary;
}

// vr_armedgrunt_downtug_test.qc:404
void VR_AGWS_Fire (glm::vec3 from, glm::vec3 dir)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGWS_Fire, 5);
	float n, ternary, ternary_77515;
	int pl, oldself;
	glm::vec3 spread, ternary_77512;
	bool t0;
	// entity pl = vr_agt_player;
	pl = G->vr_agt_player.ofs ();
	// entity oldself = self;
	oldself = G->self.ofs ();
	// self = pl;
	G->self = Ent (pl);
	// if(vr_agws_s == 1)
	if (G->vr_agws_s == 1.0f)
	{
		// VR_Revolver_SlugFrom(from, dir, 400);
		qc::VR_Revolver_SlugFrom(from, dir, 400.0f);
		// else if(vr_agws_s == 2 || vr_agws_s == 5)
	}
	else if ((G->vr_agws_s == 2.0f) || (G->vr_agws_s == 5.0f))
	{
		// vr_agws_nail = launch_spike(from, dir);
		G->vr_agws_nail = Ent (qc::launch_spike(from, dir));
		// if(cvar_hget(cvarh_scratch3) > 0)
		t0 = qbi::cvar_hget(G->cvarh_scratch3) > 0.0f;
		if (t0)
		{
			// traceline(from, from + dir * 30, FALSE, pl);
			QBUILTIN(qb::traceline, from, from + (dir * 30.0f), G->cVR_OffHand, pl);
			// vr_agws_nail.origin, trace_fraction, trace_ent.classname, trace_startsolid));
			qc::VR_AGT_Print(QI(QBUILTINF(qb::sprintf, QSTR(73749, "weaponshot nail from %v dir %v: at %v, a line ahead stops at..."), from, dir, E(G->vr_agws_nail)->origin, G->trace_fraction, E(G->trace_ent)->classname.bits (), G->trace_startsolid)));
		}
		// else
		// float n = vr_agws_s == 3 ? 14 : 1;
	}
	else
	{
		if (G->vr_agws_s == 3.0f)
		{
			ternary = 14.0f;
		}
		else
		{
			ternary = 1.0f;
		}
		n = ternary;
		// vector spread = vr_agws_s == 3 ? '0.035 0.025 0' : '0 0 0';
		if (G->vr_agws_s == 3.0f)
		{
			ternary_77512 = glm::vec3(0.0350000001f, 0.0250000004f, 0.0f);
		}
		else
		{
			ternary_77512 = glm::vec3(0.0f, 0.0f, 0.0f);
		}
		spread = ternary_77512;
		// vr_pellet_damage = cvar_hget(vr_agws_s == 3 ? cvarh_vr_dmg_super_shotgun : cvarh_vr_dmg_shotgun);
		if (G->vr_agws_s == 3.0f)
		{
			ternary_77515 = G->cvarh_vr_dmg_super_shotgun;
		}
		else
		{
			ternary_77515 = G->cvarh_vr_dmg_shotgun;
		}
		G->vr_pellet_damage = qbi::cvar_hget(ternary_77515);
		// VR_DamageCredit_FromHand(pl, pl, cVR_MainHand);
		qc::VR_DamageCredit_FromHand(pl, pl, G->TRUE_);
		// VR_Hit_Begin(QVR_HITKIND_SHOT, cVR_MainHand, '0 0 0', dir);
		qc::VR_Hit_Begin(G->AID_LAVA_NAILS_, G->TRUE_, glm::vec3(0.0f, 0.0f, 0.0f), dir);
		// vr_tracer_hand = cVR_MainHand;
		G->vr_tracer_hand = G->TRUE_;
		// vr_tracer_from = from;
		G->vr_tracer_from = from;
		// FireBulletsImpl(n, dir, spread, from, 400, FALSE);
		qc::FireBulletsImpl(n, dir, spread, from, 400.0f, G->cVR_OffHand);
		// VR_Hit_End();
		qc::VR_Hit_End();
		// vr_pellet_damage = 0;
		G->vr_pellet_damage = 0.0f;
		// self = oldself;
	}
	G->self = Ent (oldself);
	// };
}

// vr_armedgrunt_downtug_test.qc:439
void VR_AGWS_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGWS_Frame, 4);
	float t1 = F(77533); // (read before written on a path: the VM's slot)
	float t2 = F(77534); // (read before written on a path: the VM's slot)
	float bt, ternary, ternary_77519, dmg, stopped, first, ternary_77524, ternary_77525, ok, judged, t0;
	int p, g_, w, a, b, ternary_77527, ternary_77528, ternary_77531;
	glm::vec3 mid, chest, dir, from, head;
	// entity p = vr_agt_player;
	p = G->vr_agt_player.ofs ();
	// entity g = vr_agt_grunt;
	g_ = G->vr_agt_grunt.ofs ();
	// if(vr_agt_step == 0)
	if (G->vr_agt_step == 0.0f)
	{
		// if(vr_agws_w == 0 && vr_agws_s == 0 && vr_agws_block == 0)
		t0 = (G->vr_agws_w == 0.0f) && (G->vr_agws_s == 0.0f);
		if (t0 && (G->vr_agws_block == 0.0f))
		{
			// vr_agws_keep_block = cvar_hget(cvarh_vr_agrunt_shotdisarm_block);
			G->vr_agws_keep_block = qbi::cvar_hget(G->cvarh_vr_agrunt_shotdisarm_block);
			// vr_agws_keep_chance = cvar_hget(cvarh_vr_agrunt_shotdisarm_chance);
			G->vr_agws_keep_chance = qbi::cvar_hget(G->cvarh_vr_agrunt_shotdisarm_chance);
			// vr_agws_keep_scale = cvar_hget(cvarh_vr_agrunt_shotdisarm_chance_scale);
			G->vr_agws_keep_scale = qbi::cvar_hget(G->cvarh_vr_agrunt_shotdisarm_chance_scale);
			// cvar_set("vr_agrunt_shotdisarm_chance", "0"); // (its weapon stays in its hand: every shot on it)
			QBUILTIN(qb::cvar_set, QSTR(51403, "vr_agrunt_shotdisarm_chance"), QSTR(53525, "0"));
			// cvar_set("vr_agrunt_shotdisarm_chance_scale", "0");
			QBUILTIN(qb::cvar_set, QSTR(51404, "vr_agrunt_shotdisarm_chance_scale"), QSTR(53525, "0"));
			// VR_Test_Nest("agtest", VR_TEST_LOUD); // (its own tally)
			qc::VR_Test_Nest(QSTR(72488, "agtest"), G->TRUE_);
		}
		// if(vr_agws_w > 5)
		if (G->vr_agws_w > 5.0f)
		{
			// cvar_set("vr_agrunt_shotdisarm_block", ftos(vr_agws_keep_block));
			QBUILTIN(qb::ftos, G->vr_agws_keep_block);
			QBUILTIN(qb::cvar_set, QSTR(51402, "vr_agrunt_shotdisarm_block"), F(OFS_RETURN));
			// cvar_set("vr_agrunt_shotdisarm_chance", ftos(vr_agws_keep_chance));
			QBUILTIN(qb::ftos, G->vr_agws_keep_chance);
			QBUILTIN(qb::cvar_set, QSTR(51403, "vr_agrunt_shotdisarm_chance"), F(OFS_RETURN));
			// cvar_set("vr_agrunt_shotdisarm_chance_scale", ftos(vr_agws_keep_scale));
			QBUILTIN(qb::ftos, G->vr_agws_keep_scale);
			QBUILTIN(qb::cvar_set, QSTR(51404, "vr_agrunt_shotdisarm_chance_scale"), F(OFS_RETURN));
			// VR_Test_VerdictPart("weaponshot:");
			qc::VR_Test_VerdictPart(QSTR(73750, "weaponshot:"));
			// VR_Test_Unnest();
			qc::VR_Test_Unnest();
			// VR_AGPT_Clear();
			qc::VR_AGPT_Clear();
			// p.flags = p.flags - (p.flags & FL_NOTARGET);
			t0 = E(p)->flags - (float)((int)E(p)->flags & (int)G->VR_HANDGUARD_MAIN_);
			Ent (p).set (&qfields::flags, t0);
			// vr_agws_w = 0;
			G->vr_agws_w = 0.0f;
			// vr_agws_s = 0;
			G->vr_agws_s = 0.0f;
			// vr_agws_block = 0;
			G->vr_agws_block = 0.0f;
			// cvar_set("vr_agrunt_test", "0");
			QBUILTIN(qb::cvar_set, QSTR(51441, "vr_agrunt_test"), QSTR(53525, "0"));
			// return;
			return;
		}
		// p.flags = p.flags | FL_NOTARGET;
		Ent (p).set (&qfields::flags, (float)((int)E(p)->flags | (int)G->VR_HANDGUARD_MAIN_));
		// cvar_set("vr_agrunt_shotdisarm_block", ftos(vr_agws_block));
		QBUILTIN(qb::ftos, G->vr_agws_block);
		QBUILTIN(qb::cvar_set, QSTR(51402, "vr_agrunt_shotdisarm_block"), F(OFS_RETURN));
		// VR_AGPT_Clear();
		qc::VR_AGPT_Clear();
		// vr_agt_grunt = g = VR_AGT_Spawn(VR_AGWS_Wid(vr_agws_w), 200);
		I(OFS_RETURN) = qc::VR_AGT_Spawn(qc::VR_AGWS_Wid(G->vr_agws_w), 200.0f);
		g_ = I(OFS_RETURN);
		G->vr_agt_grunt = Ent (I(OFS_RETURN));
		// g.health = 5000;
		Ent (g_).set (&qfields::health, 5000.0f);
		// vr_agws_until = time + 0.4;
		G->vr_agws_until = G->time + 0.400000006f;
		// vr_agt_step = 1;
		G->vr_agt_step = 1.0f;
		// return;
		return;
	}
	// if(cvar_hget(cvarh_scratch3) > 0 && vr_agws_nail && vr_agws_nail.classname == "spike" && vr_agt_step == 2)
	t0 = qbi::cvar_hget(G->cvarh_scratch3) > 0.0f;
	t0 = (t0 && G->vr_agws_nail.bits ()) && QCPP_SEQ(E(G->vr_agws_nail)->classname, QSTR(55218, "spike"));
	t1 = G->vr_agt_step == 2.0f;
	if (t0 && t1)
	{
		// vlen(vr_agws_nail.origin - g.vr_ag_prop.origin), vlen(vr_agws_nail.origin - g.origin), vr_agws_nail.enemy.classname));
		t0 = qbi::vlen(E(G->vr_agws_nail)->origin - E(E(g_)->vr_ag_prop)->origin);
		F(OFS_RETURN) = qbi::vlen(E(G->vr_agws_nail)->origin - E(g_)->origin);
		t1 = E(G->vr_agws_nail)->enemy.bits ();
		qc::VR_AGT_Print(QI(QBUILTINF(qb::sprintf, QSTR(73751, "weaponshot nail at %v (%.1f from its weapon, %.1f from it), ..."), E(G->vr_agws_nail)->origin, t0, F(OFS_RETURN), E(QI(t1))->classname.bits ())));
	}
	// if(time < vr_agws_until)
	if (G->time < G->vr_agws_until)
	{
		// return;
		return;
	}
	// entity w = g.vr_ag_prop;
	w = E(g_)->vr_ag_prop.ofs ();
	// if(vr_agt_step == 1)
	if (G->vr_agt_step == 1.0f)
	{
		// if(!w || !g.takedamage)
		t0 = QCPP_ENOT(w);
		if (!QI(t0))
		{
			t1 = !E(g_)->takedamage;
		}
		if (t0 || t1)
		{
			// VR_AGT_Print(sprintf("weaponshot %s: no weapon", VR_AGT_Name(VR_AGWS_Wid(vr_agws_w))));
			I(OFS_RETURN) = qc::VR_AGT_Name(qc::VR_AGWS_Wid(G->vr_agws_w));
			qc::VR_AGT_Print(QI(QBUILTINF(qb::sprintf, QSTR(73752, "weaponshot %s: no weapon"), F(OFS_RETURN))));
			// VR_Test_Count(FALSE);
			qc::VR_Test_Count(G->cVR_OffHand);
			// vr_agws_w = vr_agws_w + 1;
			G->vr_agws_w = G->vr_agws_w + 1.0f;
			// vr_agt_step = 0;
			G->vr_agt_step = 0.0f;
			// return;
			return;
		}
		// VR_AG_WeaponLine(w);
		qc::VR_AG_WeaponLine(w);
		// vector mid = vr_ag_wa + (vr_ag_wb - vr_ag_wa) * 0.7; // (past its grip hand, short of its muzzle)
		mid = G->vr_ag_wa + ((G->vr_ag_wb - G->vr_ag_wa) * 0.699999988f);
		// vector chest = g.origin + '0 0 1' * (g.maxs_z * 0.35);
		chest = E(g_)->origin + (glm::vec3(0.0f, 0.0f, 1.0f) * (E(g_)->maxs.z * 0.349999994f));
		// vector dir = chest - mid;
		dir = chest - mid;
		// if(vlen(dir) < 4)
		t0 = qbi::vlen(dir) < 4.0f;
		if (QI(t0))
		{
			// dir = g.origin - p.origin;
			dir = E(g_)->origin - E(p)->origin;
			// dir_z = 0;
			dir.z = 0.0f;
		}
		// dir = normalize(dir);
		dir = qbi::normalize(dir);
		// vector from = mid - dir * 96;
		from = mid - (dir * 96.0f);
		// traceline(from, mid, TRUE, p);
		QBUILTIN(qb::traceline, from, mid, G->TRUE_, p);
		// if(trace_startsolid || trace_fraction < 1)
		if (G->trace_startsolid || (G->trace_fraction < 1.0f))
		{
			// dir = normalize(mid - (p.origin + p.view_ofs));
			dir = qbi::normalize(mid - (E(p)->origin + E(p)->view_ofs));
			// from = mid - dir * 96;
			from = mid - (dir * 96.0f);
		}
		// if(vr_agws_s >= 4)
		if (G->vr_agws_s >= 4.0f)
		{
			// vector head = g.origin + '0 0 1' * (g.maxs_z - 5);
			head = E(g_)->origin + (glm::vec3(0.0f, 0.0f, 1.0f) * (E(g_)->maxs.z - 5.0f));
			// from = p.origin + p.view_ofs;
			from = E(p)->origin + E(p)->view_ofs;
			// dir = normalize(head - from);
			dir = qbi::normalize(head - from);
			// from = head - dir * 96;
			from = head - (dir * 96.0f);
		}
		// float bt = hitmodel_segment(g, from, from + dir * 300, 0, HITCLASS_GUNS);
		bt = QBUILTINF(qb::hitmodel_segment, g_, from, from + (dir * 300.0f), 0.0f, G->cVR_OffHand);
		// vr_agws_body = bt < 0 ? 999 : bt * 300 - 96; // (its body met this far beyond the weapon's line: negative before it)
		if (bt < 0.0f)
		{
			ternary = 999.0f;
		}
		else
		{
			ternary = (bt * 300.0f) - 96.0f;
		}
		G->vr_agws_body = ternary;
		// vr_agws_h0 = g.health;
		G->vr_agws_h0 = E(g_)->health;
		// vr_agws_ab0 = vr_ags_absorbed;
		G->vr_agws_ab0 = G->vr_ags_absorbed;
		// VR_AGWS_Fire(from, dir);
		qc::VR_AGWS_Fire(from, dir);
		// vr_agws_until = time + ((vr_agws_s == 2 || vr_agws_s == 5) ? 0.3 : 0.1);
		if ((G->vr_agws_s == 2.0f) || (G->vr_agws_s == 5.0f))
		{
			ternary_77519 = 0.300000012f;
		}
		else
		{
			ternary_77519 = 0.100000001f;
		}
		G->vr_agws_until = G->time + ternary_77519;
		// vr_agt_step = 2;
		G->vr_agt_step = 2.0f;
		// return;
		return;
	}
	// float dmg = vr_agws_h0 - g.health;
	dmg = G->vr_agws_h0 - E(g_)->health;
	// float stopped = vr_ags_absorbed - vr_agws_ab0;
	stopped = G->vr_ags_absorbed - G->vr_agws_ab0;
	// string a = sprintf("weaponshot %s, %s, block %g: damage %g, stopped %g", VR_AGT_Name(VR_AGWS_Wid(vr_agws_w)),
	I(OFS_RETURN) = qc::VR_AGT_Name(qc::VR_AGWS_Wid(G->vr_agws_w));
	// VR_AGWS_SName(vr_agws_s), vr_agws_block, dmg, stopped);
	t0 = F(OFS_RETURN);
	I(OFS_RETURN) = qc::VR_AGWS_SName(G->vr_agws_s);
	a = QBUILTINI(qb::sprintf, QSTR(73753, "weaponshot %s, %s, block %g: damage %g, stopped %g"), t0, F(OFS_RETURN), G->vr_agws_block, dmg, stopped);
	// float first = (vr_agws_body < -1 && vr_agws_body > -90) ? 2 : ((vr_agws_body > 1 || vr_agws_body <= -90) ? 1 : 0);
	if ((G->vr_agws_body < -1.0f) && (G->vr_agws_body > -90.0f))
	{
		ternary_77524 = 2.0f;
	}
	else
	{
		if ((G->vr_agws_body > 1.0f) || (G->vr_agws_body <= -90.0f))
		{
			ternary_77525 = 1.0f;
		}
		else
		{
			ternary_77525 = 0.0f;
		}
		ternary_77524 = ternary_77525;
	}
	first = ternary_77524;
	// string b = sprintf(" (its body %s: %.1f units past the weapon's line)", first == 1 ? "behind it" : first == 2 ?
	if (first == 1.0f)
	{
		ternary_77527 = QSTR(73755, "behind it");
	}
	else
	{
		if (first == 2.0f)
		{
			// "in front (a hand or arm)" : "at it", vr_agws_body);
			ternary_77528 = QSTR(73756, "in front (a hand or arm)");
		}
		else
		{
			ternary_77528 = QSTR(73757, "at it");
		}
		ternary_77527 = ternary_77528;
	}
	b = QBUILTINI(qb::sprintf, QSTR(73754, " (its body %s: %.1f units past the weapon's line)"), ternary_77527, G->vr_agws_body);
	// float ok = TRUE;
	ok = G->TRUE_;
	// float judged = vr_agws_block == 1 || vr_agws_s >= 4;
	judged = (G->vr_agws_block == 1.0f) || (G->vr_agws_s >= 4.0f);
	// if(vr_agws_s >= 4)
	if (G->vr_agws_s >= 4.0f)
	{
		// ok = (dmg > 0 && stopped == 0); // (clear of the weapon: the body as ever)
		ok = (dmg > 0.0f) && (stopped == 0.0f);
		// else if(vr_agws_block == 1 && vr_agws_s == 3)
	}
	else
	{
		t1 = G->vr_agws_s == 3.0f;
		if ((G->vr_agws_block == 1.0f) && t1)
		{
			// ok = (stopped >= 1 && (stopped == 14 || dmg < (14 - stopped + 1) * cvar_hget(cvarh_vr_dmg_super_shotgun) * 3));
			t0 = stopped >= 1.0f;
			if (QI(t0))
			{
				t1 = stopped == 14.0f;
				if (!QI(t1))
				{
					t2 = (14.0f - stopped) + 1.0f;
					t2 = t2 * qbi::cvar_hget(G->cvarh_vr_dmg_super_shotgun);
					t2 = dmg < (t2 * 3.0f);
				}
				t1 = t1 || t2;
			}
			ok = t0 && t1;
			// else if(vr_agws_block == 1 && first == 1)
		}
		else if ((G->vr_agws_block == 1.0f) && (first == 1.0f))
		{
			// ok = (dmg == 0 && stopped == 1);
			ok = (dmg == 0.0f) && (stopped == 1.0f);
			// else if(vr_agws_block == 1 && first == 2)
		}
		else if ((G->vr_agws_block == 1.0f) && (first == 2.0f))
		{
			// ok = (stopped == 0 && dmg > 0); // (its hand first: the body's, hurt)
			ok = (stopped == 0.0f) && (dmg > 0.0f);
			// else if(vr_agws_block == 1)
		}
		else if (G->vr_agws_block == 1.0f)
		{
			// judged = FALSE;
			judged = G->cVR_OffHand;
		}
		// if(judged)
	}
	if (judged != 0.0f)
	{
		// VR_AGT_Print(strcat(strcat(a, b), ok ? ": PASS" : ": FAIL"));
		QBUILTIN(qb::strcat, a, b);
		t1 = F(OFS_RETURN);
		if (ok != 0.0f)
		{
			ternary_77531 = QSTR(73758, ": PASS");
		}
		else
		{
			ternary_77531 = QSTR(73759, ": FAIL");
		}
		qc::VR_AGT_Print(QI(QBUILTINF(qb::strcat, t1, ternary_77531)));
		// VR_Test_Count(ok);
		qc::VR_Test_Count(ok);
		// else
		// VR_AGT_Print(strcat(strcat(a, b), " (before)"));
	}
	else
	{
		qc::VR_AGT_Print(QI(QBUILTINF(qb::strcat, QBUILTINF(qb::strcat, a, b), QSTR(73760, " (before)"))));
		// if(vr_agws_s < 4 && vr_agws_block == 0)
	}
	if ((G->vr_agws_s < 4.0f) && (G->vr_agws_block == 0.0f))
	{
		// vr_agws_block = 1;
		G->vr_agws_block = 1.0f;
		// else
		// vr_agws_block = 0;
	}
	else
	{
		G->vr_agws_block = 0.0f;
		// vr_agws_s = vr_agws_s + 1;
		G->vr_agws_s = G->vr_agws_s + 1.0f;
		// if(vr_agws_s > 5)
		if (G->vr_agws_s > 5.0f)
		{
			// vr_agws_s = 0;
			G->vr_agws_s = 0.0f;
			// vr_agws_w = vr_agws_w + 1;
			G->vr_agws_w = G->vr_agws_w + 1.0f;
		}
		// if(vr_agws_s >= 4)
	}
	if (G->vr_agws_s >= 4.0f)
	{
		// vr_agws_block = 1;
		G->vr_agws_block = 1.0f;
	}
	// vr_agt_step = 0;
	G->vr_agt_step = 0.0f;
	// };
}

// vr_armedgrunt_downtug_test.qc:596
void VR_AGDT_Frame (float t)
{
	const FnFrame frame (fnum::VR_AGDT_Frame, 2);
	// if(t == 74) { VR_AGDT_Down(); }
	if (t == 74.0f)
	{
		qc::VR_AGDT_Down();
		// };
		return;
	}
	// else if(t == 75) { VR_AGWS_Frame(); }
	if (t == 75.0f)
	{
		qc::VR_AGWS_Frame();
	}
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_AGDT_MName ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::VR_AGDT_MName (F(OFS_PARM0));
}
void VR_AGDT_Point ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_AGDT_Point (F(OFS_PARM0));
}
void VR_AGDT_PullName ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::VR_AGDT_PullName (F(OFS_PARM0));
}
void VR_AGDT_Next ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_AGDT_Next ();
}
void VR_AGDT_TryEnd ()
{
	float *const qg = qcvm->globals;
	qc::VR_AGDT_TryEnd (I(OFS_PARM0), I(OFS_PARM1));
	QCPP_DONEG();
}
void VR_AGDT_Down ()
{
	float *const qg = qcvm->globals;
	qc::VR_AGDT_Down ();
	QCPP_DONEG();
}
void VR_AGWS_Wid ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_AGWS_Wid (F(OFS_PARM0));
}
void VR_AGWS_SName ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::VR_AGWS_SName (F(OFS_PARM0));
}
void VR_AGWS_Fire ()
{
	float *const qg = qcvm->globals;
	qc::VR_AGWS_Fire (QV(OFS_PARM0), QV(OFS_PARM1));
	QCPP_DONEG();
}
void VR_AGWS_Frame ()
{
	float *const qg = qcvm->globals;
	qc::VR_AGWS_Frame ();
	QCPP_DONEG();
}
void VR_AGDT_Frame ()
{
	float *const qg = qcvm->globals;
	qc::VR_AGDT_Frame (F(OFS_PARM0));
	QCPP_DONEG();
}
} // namespace qct

#endif // QVR_TESTS
