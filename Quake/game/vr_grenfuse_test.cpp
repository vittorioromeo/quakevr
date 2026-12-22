// vr_grenfuse_test.cpp -- the game code of QuakeC's vr_grenfuse_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "decls/vr.h"
#include "decls/orig_mon_ogre.h"
#include "decls/weapons.h"
#include "gview/vr_grenfuse_test.h"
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
constexpr int angles = 19;
constexpr int ammo_rockets = 56;
constexpr int carry_player = 1096;
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_GFT_To = 4520;
constexpr int VR_GFT_End = 4521;
constexpr int VR_GFT_Name = 4522;
constexpr int VR_GFT_Ahead = 4523;
constexpr int VR_GFT_Launch = 4524;
constexpr int VR_GFT_Gone = 4525;
constexpr int VR_GrenFuseTest_Frame = 4527;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm and_tick_alike_g_g_g {60754}; // "and tick alike (%g, %g, %g ticks)"
constexpr game::StrImm armed {57471}; // "armed"
constexpr game::StrImm grenfuse {60755}; // "grenfuse"
constexpr game::StrImm hand_grenade {60734}; // "hand grenade"
constexpr game::StrImm hand_launcher_and_ogre_grenades_go {60753}; // "hand, launcher and ogre grenades go off within a frame of..."
constexpr game::StrImm info_test_target {60740}; // "info_test_target"
constexpr game::StrImm launcher_grenade {60735}; // "launcher grenade"
constexpr game::StrImm launcher_grenade_countdown_off {60738}; // "launcher grenade, countdown off"
constexpr game::StrImm launcher_grenade_grabbed_mid_air {60737}; // "launcher grenade grabbed mid-air"
constexpr game::StrImm monster_test_shooter {57606}; // "monster_test_shooter"
constexpr game::StrImm n0 {53525}; // "0"
constexpr game::StrImm n1 {54853}; // "1"
constexpr game::StrImm n2 {54925}; // "2"
constexpr game::StrImm ogre_grenade {60736}; // "ogre grenade"
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm s_grabbed_at_1f_s {60746}; // "%s: grabbed at %.1f s"
constexpr game::StrImm s_its_countdown_ticked_g_times {60752}; // "%s: its countdown ticked %g times"
constexpr game::StrImm s_its_ticks_timed_to_its {60744}; // "%s: its ticks timed to its %.2f s fuse (%.2f s)"
constexpr game::StrImm s_lit_as_it_is_s {60743}; // "%s: lit as it is %s (the fizz, the countdown)"
constexpr game::StrImm s_no_ticks_g {60751}; // "%s: no ticks (%g)"
constexpr game::StrImm s_none_made {60741}; // "%s: none made"
constexpr game::StrImm s_not_lit_as_it_is {60742}; // "%s: not lit as it is thrown"
constexpr game::StrImm s_one_tick_stream_not_two {60748}; // "%s: one tick stream, not two (%g ticks vs %g in a plain f..."
constexpr game::StrImm s_the_restart_cue_played_once {60747}; // "%s: the restart cue played once (%g)"
constexpr game::StrImm s_went_off_3f_s_after {60750}; // "%s: went off %.3f s after it was %s (the fuse %.2f s)"
constexpr game::StrImm the_test_s_pin {60739}; // "the test's pin"
constexpr game::StrImm thrown {55241}; // "thrown"
constexpr game::StrImm timed_out_case_g_state_g {60756}; // "timed out: case %g, state %g"
constexpr game::StrImm vr_grenade_catch {52393}; // "vr_grenade_catch"
constexpr game::StrImm vr_grenade_countdown {52396}; // "vr_grenade_countdown"
constexpr game::StrImm vr_grenfuse_test {52407}; // "vr_grenfuse_test"
} // namespace qstr
using game::Ent;
using game::FnFrame;
using game::SelfScope;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// vr_grenfuse_test.qc:40
void VR_GFT_To (float s, float frames)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_GFT_To);
	// vr_gft_s = s;
	G->vr_gft_s = s;
	// vr_gft_wait = frames;
	G->vr_gft_wait = frames;
	// vr_gft_t0 = time;
	G->vr_gft_t0 = G->time;
	// };
}

// vr_grenfuse_test.qc:47
void VR_GFT_End ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_GFT_End);
	int p;
	// cvar_set("vr_grenade_catch", ftos(vr_gft_catch)); // (cvars set at once: a localcmd waits behind the run's script)
	bi::cvar_set (qstr::vr_grenade_catch, Str (QI (bi::ftos (G->vr_gft_catch).bits ())));
	// cvar_set("vr_grenade_countdown", ftos(vr_gft_count));
	bi::cvar_set (qstr::vr_grenade_countdown, Str (QI (bi::ftos (G->vr_gft_count).bits ())));
	// entity p = VR_Player();
	p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	// if(p != world)
	if (p != G->world.ofs ())
	{
		// p.takedamage = vr_gft_dmg;
		Ent (p).set (&qfields::takedamage, G->vr_gft_dmg);
	}
	// if(vr_gft_shooter != world)
	if (G->vr_gft_shooter != G->world)
	{
		// remove(vr_gft_shooter);
		bi::remove (G->vr_gft_shooter);
		// vr_gft_shooter = world;
		G->vr_gft_shooter = G->world;
	}
	// if(vr_gft_target != world)
	if (G->vr_gft_target != G->world)
	{
		// remove(vr_gft_target);
		bi::remove (G->vr_gft_target);
		// vr_gft_target = world;
		G->vr_gft_target = G->world;
	}
	// VR_Test_Verdict();
	qc::VR_Test_Verdict ();
	// vr_gft_on = 0;
	G->vr_gft_on = 0.0f;
	// cvar_set("vr_grenfuse_test", "0");
	bi::cvar_set (qstr::vr_grenfuse_test, qstr::n0);
	// };
}

// vr_grenfuse_test.qc:72
Str VR_GFT_Name (float c)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_GFT_Name);
	// if(c == 0) { return "hand grenade"; }
	if (c == 0.0f)
	{
		return qstr::hand_grenade;
	}
	// if(c == 1) { return "launcher grenade"; }
	if (c == 1.0f)
	{
		return qstr::launcher_grenade;
	}
	// if(c == 2) { return "ogre grenade"; }
	if (c == 2.0f)
	{
		return qstr::ogre_grenade;
	}
	// if(c == 4) { return "launcher grenade grabbed mid-air"; }
	if (c == 4.0f)
	{
		return qstr::launcher_grenade_grabbed_mid_air;
	}
	// return "launcher grenade, countdown off";
	return qstr::launcher_grenade_countdown_off;
}

// vr_grenfuse_test.qc:82
glm::vec3 VR_GFT_Ahead (Ent p, float xDist)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_GFT_Ahead);
	glm::vec3 from, at;
	// makevectors('0 1 0' * p.v_viewangle_y);
	bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (p)->v_viewangle.y);
	// vector from = p.origin + '0 0 8';
	from = E (p)->origin + glm::vec3 (0.0f, 0.0f, 8.0f);
	// traceline(from, from + v_forward * xDist, TRUE, p);
	bi::traceline (from, from + (G->v_forward * xDist), G->TRUE_, p);
	// vector at = trace_endpos - v_forward * 16;
	at = G->trace_endpos - (G->v_forward * 16.0f);
	// traceline(at, at - '0 0 256', TRUE, p);
	bi::traceline (at, at - glm::vec3 (0.0f, 0.0f, 256.0f), G->TRUE_, p);
	// return trace_endpos + '0 0 4';
	return G->trace_endpos + glm::vec3 (0.0f, 0.0f, 4.0f);
}

// vr_grenfuse_test.qc:93
Ent VR_GFT_Launch (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_GFT_Launch);
	float t2;
	int g_, e;
	glm::vec3 far_, near_;
	// entity g = world;
	g_ = G->world.ofs ();
	// if(vr_gft_case == 0)
	if (G->vr_gft_case == 0.0f)
	{
		// g = VR_HandGrenade_Make(p, WID_GRENADE_LAUNCHER, AID_ROCKETS, VR_GFT_Ahead(p, 160), '0 0 0');
		QSETV (OFS_RETURN, qc::VR_GFT_Ahead (p, 160.0f));
		g_ = qc::VR_HandGrenade_Make (p, 8.0f, G->QVR_HS_LEFT_SHOULDER_HOLSTER_, QV (OFS_RETURN), glm::vec3 (0.0f, 0.0f, 0.0f))
		         .ofs ();
		// g.velocity = '0 0 0';
		Ent (g_).set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
		// VR_HandGrenade_Arm(g, cVR_MainHand, "the test's pin");
		qc::VR_HandGrenade_Arm (p, Ent (g_), G->TRUE_, qstr::the_test_s_pin);
		// return g;
		return Ent (g_);
	}
	// if(vr_gft_case == 1 || vr_gft_case == 3 || vr_gft_case == 4)
	t2 = (G->vr_gft_case == 1.0f) || (G->vr_gft_case == 3.0f);
	if (t2 || (G->vr_gft_case == 4.0f))
	{
		// return VR_FireGrenadeMissile(cVR_MainHand);
		return qc::VR_FireGrenadeMissile (G->TRUE_);
	}
	// vector far = VR_GFT_Ahead(p, 640);
	far_ = qc::VR_GFT_Ahead (p, 640.0f);
	// vector near = p.origin + (far - p.origin) * 0.35;
	near_ = E (p)->origin + ((far_ - E (p)->origin) * 0.349999994f);
	// near_z = far_z;
	near_.z = far_.z;
	// vr_gft_target = spawn();
	G->vr_gft_target = Ent (bi::spawn ().ofs ());
	// vr_gft_target.classname = "info_test_target";
	G->vr_gft_target.set (&qfields::classname, qstr::info_test_target);
	// vr_gft_target.health = 100;
	G->vr_gft_target.set (&qfields::health, 100.0f);
	// setorigin(vr_gft_target, far);
	bi::setorigin (G->vr_gft_target, far_);
	// vr_gft_shooter = spawn();
	G->vr_gft_shooter = Ent (bi::spawn ().ofs ());
	// vr_gft_shooter.classname = "monster_test_shooter";
	G->vr_gft_shooter.set (&qfields::classname, qstr::monster_test_shooter);
	// vr_gft_shooter.flags = FL_MONSTER;
	G->vr_gft_shooter.set (&qfields::flags, G->FL_MONSTER_);
	// vr_gft_shooter.enemy = vr_gft_target;
	G->vr_gft_shooter.set (&qfields::enemy, G->vr_gft_target);
	// setorigin(vr_gft_shooter, near + '0 0 24');
	bi::setorigin (G->vr_gft_shooter, near_ + glm::vec3 (0.0f, 0.0f, 24.0f));
	// vr_gft_shooter.angles = vectoangles(far - near);
	bi::vectoangles (far_ - near_);
	QSETV3 (G->vr_gft_shooter, fld::angles, 329923, QV (OFS_RETURN));
	// entity oldSelf = self;
	// self = vr_gft_shooter;
	{
		const SelfScope selfScope (G->vr_gft_shooter);
		// OgreFireGrenade();
		qc::OgreFireGrenade (game::self ());
		// self = oldSelf;
	}
	// for(entity e = nextent(world); e; e = nextent(e))
	e = bi::nextent (G->world).ofs ();
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		// if(e.owner == vr_gft_shooter && e.vr_grenade)
		if ((E (e)->owner == G->vr_gft_shooter) && E (e)->vr_grenade)
		{
			// g = e;
			g_ = e;
		}
		// }
		e = bi::nextent (Ent (e)).ofs ();
	}
	// return g;
	return Ent (g_);
}

// vr_grenfuse_test.qc:137
float VR_GFT_Gone (Ent g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_GFT_Gone);
	float t0;
	int t1 = I (85996); // (read before written on a path: the VM's slot)
	// return !g.vr_grenade || g.think != VR_Grenade_Think;
	t0 = !E (g_)->vr_grenade;
	if (!QI (t0))
	{
		t1 = QI (E (g_)->think != G->VR_Grenade_Think);
	}
	return t0 || QF (t1);
}

// vr_grenfuse_test.qc:142
void VR_GFT_Run (Ent p)
{
	QCPP_ENTERF (4526);
	float fuse, dt, ticks, lo, hi, t0, t1;
	int n, ternary, ternary_77503, ternary_77506;
	// float fuse = VR_Grenade_Fuse();
	fuse = qc::VR_Grenade_Fuse ();
	// string n = VR_GFT_Name(vr_gft_case);
	n = qc::VR_GFT_Name (G->vr_gft_case).id ();
	// if(vr_gft_s == 0)
	if (G->vr_gft_s == 0.0f)
	{
		// p.ammo_rockets = max(p.ammo_rockets, 10);
		F (OFS_RETURN) = qbi::max_ (E (p)->ammo_rockets, 10.0f);
		QSETF (p, fld::ammo_rockets, 329961, F (OFS_RETURN));
		// VR_GFT_To(1, 2);
		qc::VR_GFT_To (1.0f, 2.0f);
		// return;
		QCPP_LEAVE ();
		return;
	}
	// if(vr_gft_s == 1)
	if (G->vr_gft_s == 1.0f)
	{
		// cvar_set("vr_grenade_countdown", vr_gft_case == 3 ? "0" : "1");
		if (G->vr_gft_case == 3.0f)
		{
			ternary = qstr::n0.id ();
		}
		else
		{
			ternary = qstr::n1.id ();
		}
		bi::cvar_set (qstr::vr_grenade_countdown, Str (ternary));
		// vr_gft_ticks0 = vr_gren_ticks;
		G->vr_gft_ticks0 = G->vr_gren_ticks;
		// vr_gft_arm = time;
		G->vr_gft_arm = G->time;
		// vr_gft_grab = FALSE;
		G->vr_gft_grab = G->cVR_OffHand;
		// vr_gft_g = VR_GFT_Launch(p);
		G->vr_gft_g = qc::VR_GFT_Launch (p);
		// if(vr_gft_g == world)
		if (G->vr_gft_g == G->world)
		{
			// VR_Test_Check(FALSE, sprintf("%s: none made", n));
			bi::sprintf (qstr::s_none_made, n);
			qc::VR_Test_Check (G->cVR_OffHand, Str (QI (F (OFS_RETURN))));
			// VR_GFT_End();
			qc::VR_GFT_End ();
			// return;
			QCPP_LEAVE ();
			return;
		}
		// if(vr_gft_case == 3)
		if (G->vr_gft_case == 3.0f)
		{
			// VR_Test_Check(!vr_gft_g.vr_gren_lit, sprintf("%s: not lit as it is thrown", n));
			t0 = !E (G->vr_gft_g)->vr_gren_lit;
			bi::sprintf (qstr::s_not_lit_as_it_is, n);
			qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
			// else
			// vr_gft_case == 0 ? "armed" : "thrown"));
		}
		else
		{
			if (G->vr_gft_case == 0.0f)
			{
				ternary_77503 = qstr::armed.id ();
			}
			else
			{
				ternary_77503 = qstr::thrown.id ();
			}
			bi::sprintf (qstr::s_lit_as_it_is_s, n, ternary_77503);
			qc::VR_Test_Check (E (G->vr_gft_g)->vr_gren_lit, Str (QI (F (OFS_RETURN))));
			// VR_Test_Check(fabs(vr_gft_g.vr_gren_full - fuse) < 0.001, sprintf("%s: its ticks timed to its %.2f s fuse (%.2f s)",
			t0 = qbi::fabs (E (G->vr_gft_g)->vr_gren_full - fuse) < 0.00100000005f;
			// n, fuse, vr_gft_g.vr_gren_full));
			bi::sprintf (qstr::s_its_ticks_timed_to_its, n, fuse, E (G->vr_gft_g)->vr_gren_full);
			qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
			// VR_GFT_To(2, 0);
		}
		qc::VR_GFT_To (2.0f, 0.0f);
		// return;
		QCPP_LEAVE ();
		return;
	}
	// if(vr_gft_s == 2)
	if (G->vr_gft_s == 2.0f)
	{
		// if(vr_gft_case == 4 && !vr_gft_grab && time - vr_gft_arm >= VR_GFT_GRABAT && !VR_GFT_Gone(vr_gft_g))
		t1 = !G->vr_gft_grab;
		t0 = (G->vr_gft_case == 4.0f) && t1;
		if (QI (t0))
		{
			t1 = (G->time - G->vr_gft_arm) >= G->VR_MELEE_GUN_LAND_;
		}
		t0 = t0 && t1;
		if (QI (t0))
		{
			t1 = !qc::VR_GFT_Gone (G->vr_gft_g);
		}
		if (t0 && t1)
		{
			// vr_gft_grab = TRUE;
			G->vr_gft_grab = G->TRUE_;
			// vr_gft_arm = time; // (the fuse is timed from the grab now)
			G->vr_gft_arm = G->time;
			// vr_gft_ticks0 = vr_gren_ticks;
			G->vr_gft_ticks0 = G->vr_gren_ticks;
			// vr_gft_rearm0 = vr_gren_rearms;
			G->vr_gft_rearm0 = G->vr_gren_rearms;
			// vr_gft_g.carry_player = p; // (the grenade's tick sees the hand: no grip in the mock, so no real carry)
			QSETI (G->vr_gft_g, fld::carry_player, 330051, p);
			// return;
			QCPP_LEAVE ();
			return;
		}
		// if(vr_gft_case == 4 && vr_gft_grab && vr_gft_g.carry_player != world && time - vr_gft_arm > 3 * VR_GFT_FRAME)
		t0 = (G->vr_gft_case == 4.0f) && G->vr_gft_grab;
		if (QI (t0))
		{
			t1 = E (G->vr_gft_g)->carry_player != G->world;
		}
		t0 = t0 && t1;
		if (QI (t0))
		{
			t1 = (G->time - G->vr_gft_arm) > 0.0416999981f;
		}
		if (t0 && t1)
		{
			// vr_gft_g.carry_player = world; // (the catch seen: it flies on, as if thrown again)
			QSETI (G->vr_gft_g, fld::carry_player, 330065, G->world);
		}
		// if(!VR_GFT_Gone(vr_gft_g))
		t0 = qc::VR_GFT_Gone (G->vr_gft_g);
		if (!QI (t0))
		{
			// return;
			QCPP_LEAVE ();
			return;
		}
		// float dt = time - vr_gft_arm;
		dt = G->time - G->vr_gft_arm;
		// float ticks = vr_gren_ticks - vr_gft_ticks0;
		ticks = G->vr_gren_ticks - G->vr_gft_ticks0;
		// if(vr_gft_case == 4)
		if (G->vr_gft_case == 4.0f)
		{
			// VR_Test_Check(vr_gft_grab, sprintf("%s: grabbed at %.1f s", n, VR_GFT_GRABAT));
			bi::sprintf (qstr::s_grabbed_at_1f_s, n, G->VR_MELEE_GUN_LAND_);
			qc::VR_Test_Check (G->vr_gft_grab, Str (QI (F (OFS_RETURN))));
			// VR_Test_Check(vr_gren_rearms - vr_gft_rearm0 == 1, sprintf("%s: the restart cue played once (%g)", n,
			t0 = (G->vr_gren_rearms - G->vr_gft_rearm0) == 1.0f;
			// vr_gren_rearms - vr_gft_rearm0));
			t1 = G->vr_gren_rearms - G->vr_gft_rearm0;
			bi::sprintf (qstr::s_the_restart_cue_played_once, n, t1);
			qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
			// VR_Test_Check(ticks <= vr_gft_tk1 + 1, sprintf("%s: one tick stream, not two (%g ticks vs %g in a plain fuse)", n,
			t0 = ticks <= (G->vr_gft_tk1 + 1.0f);
			// ticks, vr_gft_tk1));
			bi::sprintf (qstr::s_one_tick_stream_not_two, n, ticks, G->vr_gft_tk1);
			qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		}
		// VR_Test_Check(dt >= fuse - 0.001 && dt <= fuse + 2 * VR_GFT_FRAME, sprintf("%s: went off %.3f s after it was %s (the fuse %.2f s)",
		t0 = dt >= (fuse - 0.00100000005f) && dt <= (fuse + 0.0277999993f);
		// n, dt, vr_gft_case == 0 ? "armed" : "thrown", fuse));
		if (G->vr_gft_case == 0.0f)
		{
			ternary_77506 = qstr::armed.id ();
		}
		else
		{
			ternary_77506 = qstr::thrown.id ();
		}
		bi::sprintf (qstr::s_went_off_3f_s_after, n, dt, ternary_77506, fuse);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// if(vr_gft_case == 3)
		if (G->vr_gft_case == 3.0f)
		{
			// VR_Test_Check(ticks == 0, sprintf("%s: no ticks (%g)", n, ticks));
			t0 = ticks == 0.0f;
			bi::sprintf (qstr::s_no_ticks_g, n, ticks);
			qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
			// else
			// VR_Test_Check(ticks >= VR_GFT_TICKS, sprintf("%s: its countdown ticked %g times", n, ticks));
		}
		else
		{
			t0 = ticks >= G->AID_LAVA_NAILS_;
			bi::sprintf (qstr::s_its_countdown_ticked_g_times, n, ticks);
			qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
			// if(vr_gft_case == 0) { vr_gft_dt0 = dt; vr_gft_tk0 = ticks; }
		}
		switch (qcpp_case (G->vr_gft_case))
		{
			case 0:
				G->vr_gft_dt0 = dt;
				G->vr_gft_tk0 = ticks;
				// else if(vr_gft_case == 1) { vr_gft_dt1 = dt; vr_gft_tk1 = ticks; }
				break;
			case 1:
				G->vr_gft_dt1 = dt;
				G->vr_gft_tk1 = ticks;
				// else if(vr_gft_case == 2) { vr_gft_dt2 = dt; vr_gft_tk2 = ticks; }
				break;
			case 2:
				G->vr_gft_dt2 = dt;
				G->vr_gft_tk2 = ticks;
				break;
		}
		// VR_GFT_To(3, VR_GFT_AFTER);
		qc::VR_GFT_To (3.0f, G->IID_LAVA_NAILS_);
		// return;
		QCPP_LEAVE ();
		return;
	}
	// if(vr_gft_case < 4)
	if (G->vr_gft_case < 4.0f)
	{
		// vr_gft_case++;
		G->vr_gft_case = G->vr_gft_case + 1.0f;
		// VR_GFT_To(1, 0);
		qc::VR_GFT_To (1.0f, 0.0f);
		// return;
		QCPP_LEAVE ();
		return;
	}
	// float lo = min(vr_gft_dt0, min(vr_gft_dt1, vr_gft_dt2));
	lo = qbi::min_ (G->vr_gft_dt0, qbi::min_ (G->vr_gft_dt1, G->vr_gft_dt2));
	// float hi = max(vr_gft_dt0, max(vr_gft_dt1, vr_gft_dt2));
	hi = qbi::max_ (G->vr_gft_dt0, qbi::max_ (G->vr_gft_dt1, G->vr_gft_dt2));
	// VR_Test_Check(hi - lo <= VR_GFT_FRAME, sprintf("hand, launcher and ogre grenades go off within a frame of each other (%.3f, %.3f, %.3f s)",
	t0 = (hi - lo) <= G->VR_GFT_FRAME_;
	// vr_gft_dt0, vr_gft_dt1, vr_gft_dt2));
	bi::sprintf (qstr::hand_launcher_and_ogre_grenades_go, G->vr_gft_dt0, G->vr_gft_dt1, G->vr_gft_dt2);
	qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
	// lo = min(vr_gft_tk0, min(vr_gft_tk1, vr_gft_tk2));
	lo = qbi::min_ (G->vr_gft_tk0, qbi::min_ (G->vr_gft_tk1, G->vr_gft_tk2));
	// hi = max(vr_gft_tk0, max(vr_gft_tk1, vr_gft_tk2));
	hi = qbi::max_ (G->vr_gft_tk0, qbi::max_ (G->vr_gft_tk1, G->vr_gft_tk2));
	// VR_Test_Check(hi - lo <= 1, sprintf("and tick alike (%g, %g, %g ticks)", vr_gft_tk0, vr_gft_tk1, vr_gft_tk2));
	t0 = (hi - lo) <= 1.0f;
	bi::sprintf (qstr::and_tick_alike_g_g_g, G->vr_gft_tk0, G->vr_gft_tk1, G->vr_gft_tk2);
	qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
	// VR_GFT_End();
	qc::VR_GFT_End ();
	// };
	QCPP_LEAVE ();
	return;
}

// vr_grenfuse_test.qc:242
void VR_GrenFuseTest_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_GrenFuseTest_Frame);
	float ask;
	int p;
	// float ask = cvar_hget(cvarh_vr_grenfuse_test);
	ask = qbi::cvar_hget (G->cvarh_vr_grenfuse_test);
	// if(!ask)
	if (!QI (ask))
	{
		// return;
		return;
	}
	// entity p = VR_Player();
	p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	// if(p == world)
	if (p == G->world.ofs ())
	{
		// return;
		return;
	}
	// if(vr_gft_on != ask)
	if (G->vr_gft_on != ask)
	{
		// VR_Test_Begin("grenfuse");
		qc::VR_Test_Begin (qstr::grenfuse);
		// vr_gft_on = ask;
		G->vr_gft_on = ask;
		// vr_gft_case = 0;
		G->vr_gft_case = 0.0f;
		// vr_gft_catch = cvar_hget(cvarh_vr_grenade_catch);
		G->vr_gft_catch = qbi::cvar_hget (G->cvarh_vr_grenade_catch);
		// vr_gft_count = cvar_hget(cvarh_vr_grenade_countdown);
		G->vr_gft_count = qbi::cvar_hget (G->cvarh_vr_grenade_countdown);
		// vr_gft_dmg = p.takedamage;
		G->vr_gft_dmg = E (p)->takedamage;
		// p.takedamage = DAMAGE_NO;
		Ent (p).set (&qfields::takedamage, 0.0f);
		// cvar_set("vr_grenade_catch", "2");
		bi::cvar_set (qstr::vr_grenade_catch, qstr::n2);
		// VR_GFT_To(0, 2);
		qc::VR_GFT_To (0.0f, 2.0f);
	}
	// if(vr_gft_wait > 0)
	if (G->vr_gft_wait > 0.0f)
	{
		// vr_gft_wait = vr_gft_wait - 1;
		G->vr_gft_wait = G->vr_gft_wait - 1.0f;
		// return;
		return;
	}
	// if(time - vr_gft_t0 > VR_GFT_GIVEUP)
	if ((G->time - G->vr_gft_t0) > G->FL_CLIENT_)
	{
		// VR_Test_Check(FALSE, sprintf("timed out: case %g, state %g", vr_gft_case, vr_gft_s));
		bi::sprintf (qstr::timed_out_case_g_state_g, G->vr_gft_case, G->vr_gft_s);
		qc::VR_Test_Check (G->cVR_OffHand, Str (QI (F (OFS_RETURN))));
		// VR_GFT_End();
		qc::VR_GFT_End ();
		// return;
		return;
	}
	// entity oldSelf = self;
	// self = p; // (the hands' getters and the guns read self)
	const SelfScope selfScope {Ent (p)};
	// if(ask == 1) { VR_GFT_Run(p); }
	if (ask == 1.0f)
	{
		qc::VR_GFT_Run (Ent (p));
		// else { VR_GFT_End(); }
	}
	else
	{
		qc::VR_GFT_End ();
		// self = oldSelf;
	}
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_GFT_To ()
{
	float* const qg = qcvm->globals;
	qc::VR_GFT_To (F (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void VR_GFT_End ()
{
	float* const qg = qcvm->globals;
	qc::VR_GFT_End ();
	QCPP_DONEG ();
}
void VR_GFT_Name ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_GFT_Name (F (OFS_PARM0)).id ();
}
void VR_GFT_Ahead ()
{
	float* const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_GFT_Ahead (Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QSETV (OFS_RETURN, r);
}
void VR_GFT_Launch ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_GFT_Launch (Ent (I (OFS_PARM0))).ofs ();
}
void VR_GFT_Gone ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_GFT_Gone (Ent (I (OFS_PARM0)));
}
void VR_GFT_Run ()
{
	float* const qg = qcvm->globals;
	qc::VR_GFT_Run (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_GrenFuseTest_Frame ()
{
	float* const qg = qcvm->globals;
	qc::VR_GrenFuseTest_Frame ();
	QCPP_DONEG ();
}
} // namespace qct

#endif // QVR_TESTS
