// vr_v1116_test.cpp -- the game code of QuakeC's vr_v1116_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/vr.h"
#include "decls/combat.h"
#include "decls/vr_armedgrunt.h"
#include "decls/vr_melee.h"
#include "gview/vr_v1116_test.h"
#include "game_fields.h"
#include "game_ent.h"
#include "vr_radiuslist.h"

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
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm disarmed {72801}; // "disarmed"
constexpr game::StrImm echo_sawloops_fail_timed_out_nl {75520}; // "echo \"sawloops: FAIL timed out\"\nvr_snd_loops end sawlo..."
constexpr game::StrImm echo_v16wet_0_passed_1_failed {75521}; // "echo \"v16wet: 0 passed, 1 failed (timed out)\"\n"
constexpr game::StrImm gibbed {57819}; // "gibbed"
constexpr game::StrImm killed {56268}; // "killed"
constexpr game::StrImm n0 {53525}; // "0"
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm removed {70717}; // "removed"
constexpr game::StrImm shoved_then_killed {75513}; // "shoved_then_killed"
constexpr game::StrImm v16wet_g_monsters_killed_nl {75517}; // "v16wet: %g monsters killed\n"
constexpr game::StrImm vr_drips_check_v16wet_0_grunt {75519}; // "vr_drips_check v16wet 0 grunt\n"
constexpr game::StrImm vr_drips_check_v16wet_before_0 {75518}; // "vr_drips_check v16wet_before 0 grunt\nsave v1116w\nload v..."
constexpr game::StrImm vr_snd_loops_check_s_after {75515}; // "vr_snd_loops check %s_after 0\n"
constexpr game::StrImm vr_snd_loops_check_s_running {75514}; // "vr_snd_loops check %s_running 9 1\n"
constexpr game::StrImm vr_snd_loops_end_sawloops_nl {75516}; // "vr_snd_loops end sawloops\n"
constexpr game::StrImm vr_v1116_test {53372}; // "vr_v1116_test"
} // namespace qstr
using game::FnFrame;
namespace bi = game::bi;
using game::Ent;
using game::Str;
} // namespace

namespace qc
{

// vr_v1116_test.qc:20
void VR_V16_To (float s)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_V16_To);
	// vr_v16_s = s;
	G->vr_v16_s = s;
	// vr_v16_t0 = time;
	G->vr_v16_t0 = G->time;
	// vr_v16_frames = 0;
	G->vr_v16_frames = 0.0f;
	// };
}

// vr_v1116_test.qc:27
Str VR_V16_Case (float k)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_V16_Case);
	// if(k == 0) { return "disarmed"; }
	if (k == 0.0f)
	{
		return qstr::disarmed;
	}
	// if(k == 1) { return "killed"; }
	if (k == 1.0f)
	{
		return qstr::killed;
	}
	// if(k == 2) { return "gibbed"; }
	if (k == 2.0f)
	{
		return qstr::gibbed;
	}
	// if(k == 3) { return "shoved_then_killed"; }
	if (k == 3.0f)
	{
		return qstr::shoved_then_killed;
	}
	// return "removed";
	return qstr::removed;
}

// vr_v1116_test.qc:37
Ent VR_V16_Knight (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_V16_Knight);
	int oldself, g_;
	glm::vec3 fw, at;
	// makevectors(p.angles);
	bi::makevectors (E (p)->angles);
	// vector fw = v_forward;
	fw = G->v_forward;
	// fw_z = 0;
	fw.z = 0.0f;
	// fw = normalize(fw);
	fw = qbi::normalize (fw);
	// traceline(p.origin, p.origin + fw * 140, TRUE, p);
	bi::traceline (E (p)->origin, E (p)->origin + (fw * 140.0f), 1.0f, p);
	// vector at = trace_endpos - fw * 24;
	at = G->trace_endpos - (fw * 24.0f);
	// entity oldself = self;
	oldself = G->self.ofs ();
	// self = spawn();
	G->self = game::Ent (bi::spawn ().ofs ());
	// setorigin(self, at);
	bi::setorigin (G->self, at);
	// self.angles_y = vectoyaw(p.origin - at);
	bi::vectoyaw (E (p)->origin - at);
	QSETF (G->self, fld::angles_y, 777191, F (OFS_RETURN));
	// self.weapon = WID_CHAINSAW;
	game::self ().set (&qfields::weapon, 14.0f);
	// VR_AM_Spawn(VR_AM_KNIGHT);
	qc::VR_AM_Spawn (qk::VR_AM_KNIGHT);
	// entity g = self;
	g_ = G->self.ofs ();
	// self = oldself;
	G->self = game::Ent (oldself);
	// vr_agt_player = p;
	G->vr_agt_player = p;
	// VR_AGT_Hunt(g);
	qc::VR_AGT_Hunt (Ent (g_));
	// return g;
	return Ent (g_);
}

// (watercrash) Whether a chainsaw's engine still runs: the test's grunt has its chainsaw in hand (alive, or dying with
// its grip kept: vr_armedgrunt_deathgun), or one let go running has not run down yet (VR_Saw_PropThink).
[[nodiscard]] bool VR_V16_SawRuns ()
{
	QCPP_VM ();
	const Ent g_ = G->vr_v16_g;
	if (g_.bits () && !qc::VR_AG_Freed (g_) && E (g_)->vr_ag_prop.ofs () && E (E (g_)->vr_ag_prop)->weapon == 14.0f)
	{
		return true;
	}
	for (int e = bi::nextent (G->world).ofs (); e; e = bi::nextent (Ent (e)).ofs ())
	{
		if (E (e)->vr_saw_prop_on != 0.0f)
		{
			return true;
		}
	}
	return false;
}

// (seatfails) The chainsaw test's player is in god mode while it runs (below); whether he was before it began, and
// the flag put back as it was at the test's end (it was left on: every later test in the same game, and the author
// trying it from the Debug menu, played on unhurt).
// game state: a running test's (vr_v1116_test 1), not saved
bool v16SawGodBefore = false;

void VR_V16_SawGodBack (Ent p)
{
	QCPP_VM ();
	if (!v16SawGodBefore)
	{
		E (p)->flags = (float)((int)E (p)->flags & ~64); // (FL_GODMODE)
	}
}

// vr_v1116_test.qc:58
void VR_V16_Saw (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_V16_Saw);
	float t2 = F (87828); // (read before written on a path: the VM's slot)
	float ternary, t1;
	int n, g_;
	glm::vec3 dir;
	// string n = VR_V16_Case(vr_v16_case);
	n = qc::VR_V16_Case (G->vr_v16_case).id ();
	// if(vr_v16_s == 0)
	if (G->vr_v16_s == 0.0f)
	{
		// (watercrash) the player can't die: the grunt hunts him with its chainsaw, and killed him in about half the
		// runs (the death menu then stops the clock: the test stalled after its gib case, no verdict)
		if (G->vr_v16_case == 0.0f)
		{
			v16SawGodBefore = ((int)E (p)->flags & 64) != 0; // (seatfails: put back at the test's end)
		}
		E (p)->flags = (float)((int)E (p)->flags | 64); // (FL_GODMODE)
		// vr_v16_g = VR_V16_Knight(p);
		G->vr_v16_g = qc::VR_V16_Knight (p);
		// VR_V16_To(1);
		qc::VR_V16_To (1.0f);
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
		bi::localcmd (bi::sprintf (qstr::vr_snd_loops_check_s_running, n));
		// VR_V16_To(4);
		qc::VR_V16_To (4.0f);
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
		switch (qcpp_case (G->vr_v16_case))
		{
			case 0:
				// VR_AG_DropHeld(g, '0 0 120');
				qc::VR_AG_DropHeld (Ent (g_), glm::vec3 (0.0f, 0.0f, 120.0f));
				// else if(vr_v16_case == 1)
				break;
			case 1:
				// T_Damage(g, p, p, g.health + 5);
				qc::T_Damage (Ent (g_), p, p, E (g_)->health + 5.0f);
				// else if(vr_v16_case == 2)
				break;
			case 2:
				// T_Damage(g, p, p, g.health + 200);
				qc::T_Damage (Ent (g_), p, p, E (g_)->health + 200.0f);
				// else if(vr_v16_case == 3)
				break;
			case 3:
				// vector dir = g.origin - p.origin;
				dir = E (g_)->origin - E (p)->origin;
				// dir_z = 0;
				dir.z = 0.0f;
				// VR_Bash_Hit(g, g.origin, normalize(dir), QVR_HITKIND_SHOVE, -1, 1, 1);
				qc::VR_Bash_Hit (Ent (g_), E (g_)->origin, qbi::normalize (dir), qk::QVR_HITKIND_SHOVE, -1.0f, 1.0f, 1.0f);
				// else
				// remove(g);
				break;
			default:
				bi::remove (Ent (g_));
				// vr_v16_g = world;
				G->vr_v16_g = G->world;
				// VR_V16_To(2);
				break;
		}
		qc::VR_V16_To (2.0f);
		// return;
		return;
	}
	// if(vr_v16_s == 2)
	if (G->vr_v16_s == 2.0f)
	{
		// if(vr_v16_case == 3 && vr_v16_g && vr_v16_g.health > 0 && time >= vr_v16_t0 + 0.5)
		t1 = (G->vr_v16_case == 3.0f) && G->vr_v16_g.bits ();
		if (QI (t1))
		{
			t2 = E (G->vr_v16_g)->health > 0.0f;
		}
		if ((t1 && t2) && G->time >= (G->vr_v16_t0 + 0.5f))
		{
			// T_Damage(vr_v16_g, p, p, vr_v16_g.health + 5); // (down: killed as it lies)
			qc::T_Damage (G->vr_v16_g, p, p, E (G->vr_v16_g)->health + 5.0f);
		}
		// (watercrash) was: if(time < vr_v16_t0 + cvar_hget(cvarh_vr_chainsaw_drop_run) + 1.5) return;
		// A chainsaw dropped running runs on, then stalls (vr_chainsaw_drop_run after it was let go): the check once no
		// engine runs any more, not at a time counted from the hit. A grunt killed standing keeps its grip for a while
		// as it dies (deathgun: 1.2 s), so its chainsaw was let go 1.7 s into shoved_then_killed and stalled a quarter
		// of a second after the old check, which failed on it. Given up 10 s on (a loop left then fails the check).
		if (G->time < G->vr_v16_t0 + 10.0f && (G->time < G->vr_v16_t0 + 0.6f || VR_V16_SawRuns ()))
		{
			return;
		}
		// localcmd(sprintf("vr_snd_loops check %s_after 0\n", n));
		bi::localcmd (bi::sprintf (qstr::vr_snd_loops_check_s_after, n));
		// if(vr_v16_g && !VR_AG_Freed(vr_v16_g))
		if (G->vr_v16_g)
		{
			t1 = !qc::VR_AG_Freed (G->vr_v16_g);
		}
		if (G->vr_v16_g.bits () && t1)
		{
			// remove(vr_v16_g); // (its body out of the next one's way)
			bi::remove (G->vr_v16_g);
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
		qc::VR_V16_To (ternary);
		// return;
		return;
	}
	// localcmd("vr_snd_loops end sawloops\n");
	bi::localcmd (qstr::vr_snd_loops_end_sawloops_nl);
	VR_V16_SawGodBack (p); // (seatfails)
	// vr_v16_on = 0;
	G->vr_v16_on = 0.0f;
	// cvar_set("vr_v1116_test", "0");
	bi::cvar_set (qstr::vr_v1116_test, qstr::n0);
	// };
}

// vr_v1116_test.qc:135
void VR_V16_Wet (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_V16_Wet);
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
		RadiusList inRange (E (p)->origin, 700.0f);
		e = inRange.next ();
		// while(e)
		for (;;)
		{
			frame.loop ();
			if (!e)
				break;
			// if((e.flags & FL_MONSTER) && e.health > 0)
			t0 = (float)((int)E (e)->flags & (int)qk::FL_MONSTER);
			t1 = t0 != 0.0f;
			if (QI (t1))
			{
				t1 = E (e)->health > 0.0f;
			}
			if (t0 && t1)
			{
				// T_Damage(e, e, e, e.health + 5); // (its own blow: no push, killed where it stands)
				qc::T_Damage (Ent (e), Ent (e), Ent (e), E (e)->health + 5.0f);
				// n++;
				n = n + 1.0f;
			}
			// e = e.chain;
			e = inRange.next ();
		}
		// }
		// dprint(sprintf("v16wet: %g monsters killed\n", n));
		bi::dprint (bi::sprintf (qstr::v16wet_g_monsters_killed_nl, n));
		// VR_V16_To(1);
		qc::VR_V16_To (1.0f);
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
		bi::localcmd (qstr::vr_drips_check_v16wet_before_0);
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
	bi::localcmd (qstr::vr_drips_check_v16wet_0_grunt);
	// vr_v16_on = 0;
	G->vr_v16_on = 0.0f;
	// cvar_set("vr_v1116_test", "0");
	bi::cvar_set (qstr::vr_v1116_test, qstr::n0);
	// };
}

// vr_v1116_test.qc:175
void VR_V1116Test_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_V1116Test_Frame);
	float ask;
	int p, ternary;
	// float ask = cvar_hget(cvarh_vr_v1116_test);
	ask = qbi::cvar_hget (G->cvarh_vr_v1116_test);
	// if(ask && !vr_v16_on)
	if (ask && (!G->vr_v16_on))
	{
		// vr_v16_on = ask;
		G->vr_v16_on = ask;
		// vr_v16_case = 0;
		G->vr_v16_case = 0.0f;
		// VR_V16_To(0);
		qc::VR_V16_To (0.0f);
	}
	// entity p = VR_Player();
	p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	// if(!vr_v16_on || !p)
	if ((!G->vr_v16_on) || QCPP_ENOT (p))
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
			ternary = qstr::echo_sawloops_fail_timed_out_nl.id ();
			VR_V16_SawGodBack (Ent (p)); // (seatfails)
		}
		else
		{
			ternary = qstr::echo_v16wet_0_passed_1_failed.id ();
		}
		bi::localcmd (Str (ternary));
		// vr_v16_on = 0;
		G->vr_v16_on = 0.0f;
		// cvar_set("vr_v1116_test", "0");
		bi::cvar_set (qstr::vr_v1116_test, qstr::n0);
		// return;
		return;
	}
	// if(vr_v16_on == 1)
	if (G->vr_v16_on == 1.0f)
	{
		// VR_V16_Saw(p);
		qc::VR_V16_Saw (Ent (p));
		// };
		return;
	}
	// else if(vr_v16_on == 2)
	if (G->vr_v16_on == 2.0f)
	{
		// VR_V16_Wet(p);
		qc::VR_V16_Wet (Ent (p));
	}
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_V16_To ()
{
	float* const qg = qcvm->globals;
	qc::VR_V16_To (F (OFS_PARM0));
	QCPP_DONEG ();
}
void VR_V16_Case ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_V16_Case (F (OFS_PARM0)).id ();
}
void VR_V16_Knight ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_V16_Knight (Ent (I (OFS_PARM0))).ofs ();
}
void VR_V16_Saw ()
{
	float* const qg = qcvm->globals;
	qc::VR_V16_Saw (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_V16_Wet ()
{
	float* const qg = qcvm->globals;
	qc::VR_V16_Wet (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_V1116Test_Frame ()
{
	float* const qg = qcvm->globals;
	qc::VR_V1116Test_Frame ();
	QCPP_DONEG ();
}
} // namespace qct

#endif // QVR_TESTS
