// vr_v1116_test.cpp -- the game code of QuakeC's vr_v1116_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "decls/vr.h"
#include "decls/combat.h"
#include "decls/vr_armedgrunt.h"
#include "decls/vr_melee.h"
#include "gview/vr_v1116_test.h"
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
constexpr int angles_y = 20;
constexpr int classname = 28;
} // namespace fld
namespace qb
{
constexpr int makevectors = 2;
constexpr int traceline = 15;
constexpr int spawn = 13;
constexpr int setorigin = 3;
constexpr int vectoyaw = 12;
constexpr int sprintf = 65;
constexpr int localcmd = 39;
constexpr int remove = 14;
constexpr int cvar_set = 49;
constexpr int findradius = 20;
constexpr int dprint = 22;
constexpr int find = 17;
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_V16_To = 21698;
constexpr int VR_V16_Case = 21699;
constexpr int VR_V16_Knight = 21700;
constexpr int VR_V16_Saw = 21701;
constexpr int VR_V16_Wet = 21702;
constexpr int VR_V1116Test_Frame = 21703;
} // namespace fnum
using game::FnFrame;
} // namespace

namespace qc
{

// vr_v1116_test.qc:20
void VR_V16_To (float s)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_V16_To, 4);
	// vr_v16_s = s;
	G->vr_v16_s = s;
	// vr_v16_t0 = time;
	G->vr_v16_t0 = G->time;
	// vr_v16_frames = 0;
	G->vr_v16_frames = 0.0f;
	// };
}

// vr_v1116_test.qc:27
int VR_V16_Case (float k)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_V16_Case, 2);
	// if(k == 0) { return "disarmed"; }
	if (k == 0.0f)
	{
		return QSTR(72801, "disarmed");
	}
	// if(k == 1) { return "killed"; }
	if (k == 1.0f)
	{
		return QSTR(56268, "killed");
	}
	// if(k == 2) { return "gibbed"; }
	if (k == 2.0f)
	{
		return QSTR(57819, "gibbed");
	}
	// if(k == 3) { return "shoved_then_killed"; }
	if (k == 3.0f)
	{
		return QSTR(75513, "shoved_then_killed");
	}
	// return "removed";
	return QSTR(70717, "removed");
}

// vr_v1116_test.qc:37
int VR_V16_Knight (int p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_V16_Knight, 2);
	int oldself, g_;
	glm::vec3 fw, at;
	// makevectors(p.angles);
	QBUILTIN(qb::makevectors, E(p)->angles);
	// vector fw = v_forward;
	fw = G->v_forward;
	// fw_z = 0;
	fw.z = 0.0f;
	// fw = normalize(fw);
	fw = qbi::normalize(fw);
	// traceline(p.origin, p.origin + fw * 140, TRUE, p);
	QBUILTIN(qb::traceline, E(p)->origin, E(p)->origin + (fw * 140.0f), G->TRUE_, p);
	// vector at = trace_endpos - fw * 24;
	at = G->trace_endpos - (fw * 24.0f);
	// entity oldself = self;
	oldself = G->self.ofs ();
	// self = spawn();
	G->self = game::Ent (QBUILTINI(qb::spawn));
	// setorigin(self, at);
	QBUILTIN(qb::setorigin, G->self, at);
	// self.angles_y = vectoyaw(p.origin - at);
	QBUILTIN(qb::vectoyaw, E(p)->origin - at);
	QSETF(G->self, fld::angles_y, 777191, F(OFS_RETURN));
	// self.weapon = WID_CHAINSAW;
	game::self ().set (&qfields::weapon, 14.0f);
	// VR_AM_Spawn(VR_AM_KNIGHT);
	qc::VR_AM_Spawn(G->VR_ATT_DAGGER_);
	// entity g = self;
	g_ = G->self.ofs ();
	// self = oldself;
	G->self = game::Ent (oldself);
	// vr_agt_player = p;
	G->vr_agt_player = game::Ent (p);
	// VR_AGT_Hunt(g);
	qc::VR_AGT_Hunt(g_);
	// return g;
	return g_;
}

// vr_v1116_test.qc:58
void VR_V16_Saw (int p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_V16_Saw, 2);
	float t2 = F(87828); // (read before written on a path: the VM's slot)
	float ternary, t1;
	int n, g_;
	glm::vec3 dir;
	// string n = VR_V16_Case(vr_v16_case);
	n = qc::VR_V16_Case(G->vr_v16_case);
	// if(vr_v16_s == 0)
	if (G->vr_v16_s == 0.0f)
	{
		// vr_v16_g = VR_V16_Knight(p);
		G->vr_v16_g = game::Ent (qc::VR_V16_Knight(p));
		// VR_V16_To(1);
		qc::VR_V16_To(1.0f);
		// return;
		return;
	}
	// if(vr_v16_s == 1)
	if (G->vr_v16_s == 1.0f)
	{
		// if(time < vr_v16_t0 + 1)
		if (G->time < (G->vr_v16_t0 + 1.0f))
		{
			// return; // (its engine's idle started: its pose's first frames)
			return;
		}
		// localcmd(sprintf("vr_snd_loops check %s_running 9 1\n", n)); // (read next frame: before the transition)
		QBUILTIN(qb::localcmd, QBUILTINF(qb::sprintf, QSTR(75514, "vr_snd_loops check %s_running 9 1\n"), n));
		// VR_V16_To(4);
		qc::VR_V16_To(4.0f);
		// return;
		return;
	}
	// if(vr_v16_s == 4)
	if (G->vr_v16_s == 4.0f)
	{
		// if(vr_v16_frames++ < 3)
		t1 = G->vr_v16_frames;
		G->vr_v16_frames = t1 + 1.0f;
		if (t1 < 3.0f)
		{
			// return;
			return;
		}
		// entity g = vr_v16_g;
		g_ = G->vr_v16_g.ofs ();
		// if(vr_v16_case == 0)
		switch (qcpp_case(G->vr_v16_case))
		{
		case 0:
			// VR_AG_DropHeld(g, '0 0 120');
			qc::VR_AG_DropHeld(g_, glm::vec3(0.0f, 0.0f, 120.0f));
			// else if(vr_v16_case == 1)
			break;
		case 1:
			// T_Damage(g, p, p, g.health + 5);
			qc::T_Damage(g_, p, p, E(g_)->health + 5.0f);
			// else if(vr_v16_case == 2)
			break;
		case 2:
			// T_Damage(g, p, p, g.health + 200);
			qc::T_Damage(g_, p, p, E(g_)->health + 200.0f);
			// else if(vr_v16_case == 3)
			break;
		case 3:
			// vector dir = g.origin - p.origin;
			dir = E(g_)->origin - E(p)->origin;
			// dir_z = 0;
			dir.z = 0.0f;
			// VR_Bash_Hit(g, g.origin, normalize(dir), QVR_HITKIND_SHOVE, -1, 1, 1);
			QSETV(OFS_RETURN, qbi::normalize(dir));
			qc::VR_Bash_Hit(g_, E(g_)->origin, QV(OFS_RETURN), G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, -1.0f, 1.0f, 1.0f);
			// else
			// remove(g);
			break;
		default:
			QBUILTIN(qb::remove, g_);
			// vr_v16_g = world;
			G->vr_v16_g = G->world;
			// VR_V16_To(2);
			break;
		}
		qc::VR_V16_To(2.0f);
		// return;
		return;
	}
	// if(vr_v16_s == 2)
	if (G->vr_v16_s == 2.0f)
	{
		// if(vr_v16_case == 3 && vr_v16_g && vr_v16_g.health > 0 && time >= vr_v16_t0 + 0.5)
		t1 = (G->vr_v16_case == 3.0f) && G->vr_v16_g.bits ();
		if (QI(t1))
		{
			t2 = E(G->vr_v16_g)->health > 0.0f;
		}
		if ((t1 && t2) && G->time >= (G->vr_v16_t0 + 0.5f))
		{
			// T_Damage(vr_v16_g, p, p, vr_v16_g.health + 5); // (down: killed as it lies)
			qc::T_Damage(G->vr_v16_g.ofs (), p, p, E(G->vr_v16_g)->health + 5.0f);
		}
		// if(time < vr_v16_t0 + cvar_hget(cvarh_vr_chainsaw_drop_run) + 1.5)
		t1 = G->time < ((G->vr_v16_t0 + qbi::cvar_hget(G->cvarh_vr_chainsaw_drop_run)) + 1.5f);
		if (QI(t1))
		{
			// return; // (a chainsaw dropped running runs on, then stalls)
			return;
		}
		// localcmd(sprintf("vr_snd_loops check %s_after 0\n", n));
		QBUILTIN(qb::localcmd, QBUILTINF(qb::sprintf, QSTR(75515, "vr_snd_loops check %s_after 0\n"), n));
		// if(vr_v16_g && !VR_AG_Freed(vr_v16_g))
		if (G->vr_v16_g)
		{
			t1 = !qc::VR_AG_Freed(G->vr_v16_g.ofs ());
		}
		if (G->vr_v16_g.bits () && t1)
		{
			// remove(vr_v16_g); // (its body out of the next one's way)
			QBUILTIN(qb::remove, G->vr_v16_g);
		}
		// vr_v16_g = world;
		G->vr_v16_g = G->world;
		// vr_v16_case++;
		G->vr_v16_case = G->vr_v16_case + 1.0f;
		// VR_V16_To(vr_v16_case <= 4 ? 0 : 3);
		if (G->vr_v16_case <= 4.0f)
		{
			ternary = 0.0f;
		}
		else
		{
			ternary = 3.0f;
		}
		qc::VR_V16_To(ternary);
		// return;
		return;
	}
	// localcmd("vr_snd_loops end sawloops\n");
	QBUILTIN(qb::localcmd, QSTR(75516, "vr_snd_loops end sawloops\n"));
	// vr_v16_on = 0;
	G->vr_v16_on = 0.0f;
	// cvar_set("vr_v1116_test", "0");
	QBUILTIN(qb::cvar_set, QSTR(53372, "vr_v1116_test"), QSTR(53525, "0"));
	// };
}

// vr_v1116_test.qc:135
void VR_V16_Wet (int p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_V16_Wet, 3);
	float n, t0, t1;
	int e;
	// vr_v16_frames++;
	G->vr_v16_frames = G->vr_v16_frames + 1.0f;
	// if(vr_v16_s == 0)
	if (G->vr_v16_s == 0.0f)
	{
		// float n = 0;
		n = 0.0f;
		// entity e = findradius(p.origin, 700);
		e = QBUILTINI(qb::findradius, E(p)->origin, 700.0f);
		// while(e)
		for (;;)
		{
			frame.loop (1);
			if (!e) break;
			// if((e.flags & FL_MONSTER) && e.health > 0)
			t0 = (float)((int)E(e)->flags & (int)G->FL_MONSTER_);
			t1 = t0 != 0.0f;
			if (QI(t1))
			{
				t1 = E(e)->health > 0.0f;
			}
			if (t0 && t1)
			{
				// T_Damage(e, e, e, e.health + 5); // (its own blow: no push, killed where it stands)
				qc::T_Damage(e, e, e, E(e)->health + 5.0f);
				// n++;
				n = n + 1.0f;
			}
			// e = e.chain;
			e = E(e)->chain.ofs ();
		}
		// }
		// dprint(sprintf("v16wet: %g monsters killed\n", n));
		QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(75517, "v16wet: %g monsters killed\n"), n));
		// VR_V16_To(1);
		qc::VR_V16_To(1.0f);
		// return;
		return;
	}
	// if(vr_v16_s == 1)
	if (G->vr_v16_s == 1.0f)
	{
		// if(vr_v16_frames < 144)
		if (G->vr_v16_frames < 144.0f)
		{
			// return; // (2 s: the drips' scans, ten a second, have looked at the bodies)
			return;
		}
		// vr_v16_s = 2; // (saved so: the load goes on in state 2)
		G->vr_v16_s = 2.0f;
		// vr_v16_frames = 0;
		G->vr_v16_frames = 0.0f;
		// localcmd("vr_drips_check v16wet_before 0 grunt\nsave v1116w\nload v1116w\n"); // (grunts: a dropped pack may roll into the slime)
		QBUILTIN(qb::localcmd, QSTR(75518, "vr_drips_check v16wet_before 0 grunt\nsave v1116w\nload v1116w..."));
		// return;
		return;
	}
	// if(vr_v16_frames < 144)
	if (G->vr_v16_frames < 144.0f)
	{
		// return; // (after the load: its first scans)
		return;
	}
	// localcmd("vr_drips_check v16wet 0 grunt\n");
	QBUILTIN(qb::localcmd, QSTR(75519, "vr_drips_check v16wet 0 grunt\n"));
	// vr_v16_on = 0;
	G->vr_v16_on = 0.0f;
	// cvar_set("vr_v1116_test", "0");
	QBUILTIN(qb::cvar_set, QSTR(53372, "vr_v1116_test"), QSTR(53525, "0"));
	// };
}

// vr_v1116_test.qc:175
void VR_V1116Test_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_V1116Test_Frame, 2);
	float ask;
	int p, ternary;
	// float ask = cvar_hget(cvarh_vr_v1116_test);
	ask = qbi::cvar_hget(G->cvarh_vr_v1116_test);
	// if(ask && !vr_v16_on)
	if (ask && (!G->vr_v16_on))
	{
		// vr_v16_on = ask;
		G->vr_v16_on = ask;
		// vr_v16_case = 0;
		G->vr_v16_case = 0.0f;
		// VR_V16_To(0);
		qc::VR_V16_To(0.0f);
	}
	// entity p = VR_Player();
	p = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53483, "player"));
	// if(!vr_v16_on || !p)
	if ((!G->vr_v16_on) || QCPP_ENOT(p))
	{
		// return;
		return;
	}
	// if(time > vr_v16_t0 + 12)
	if (G->time > (G->vr_v16_t0 + 12.0f))
	{
		// localcmd(vr_v16_on == 1 ? "echo \"sawloops: FAIL timed out\"\nvr_snd_loops end sawloops\n" : "echo \"v16wet: 0 passed, 1 failed (timed out)\"\n");
		if (G->vr_v16_on == 1.0f)
		{
			ternary = QSTR(75520, "echo \"sawloops: FAIL timed out\"\nvr_snd_loops end sawloops\n");
		}
		else
		{
			ternary = QSTR(75521, "echo \"v16wet: 0 passed, 1 failed (timed out)\"\n");
		}
		QBUILTIN(qb::localcmd, ternary);
		// vr_v16_on = 0;
		G->vr_v16_on = 0.0f;
		// cvar_set("vr_v1116_test", "0");
		QBUILTIN(qb::cvar_set, QSTR(53372, "vr_v1116_test"), QSTR(53525, "0"));
		// return;
		return;
	}
	// if(vr_v16_on == 1)
	if (G->vr_v16_on == 1.0f)
	{
		// VR_V16_Saw(p);
		qc::VR_V16_Saw(p);
		// };
		return;
	}
	// else if(vr_v16_on == 2)
	if (G->vr_v16_on == 2.0f)
	{
		// VR_V16_Wet(p);
		qc::VR_V16_Wet(p);
	}
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_V16_To ()
{
	float *const qg = qcvm->globals;
	qc::VR_V16_To (F(OFS_PARM0));
	QCPP_DONEG();
}
void VR_V16_Case ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::VR_V16_Case (F(OFS_PARM0));
}
void VR_V16_Knight ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::VR_V16_Knight (I(OFS_PARM0));
}
void VR_V16_Saw ()
{
	float *const qg = qcvm->globals;
	qc::VR_V16_Saw (I(OFS_PARM0));
	QCPP_DONEG();
}
void VR_V16_Wet ()
{
	float *const qg = qcvm->globals;
	qc::VR_V16_Wet (I(OFS_PARM0));
	QCPP_DONEG();
}
void VR_V1116Test_Frame ()
{
	float *const qg = qcvm->globals;
	qc::VR_V1116Test_Frame ();
	QCPP_DONEG();
}
} // namespace qct

#endif // QVR_TESTS
