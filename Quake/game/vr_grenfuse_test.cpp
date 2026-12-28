// vr_grenfuse_test.cpp -- the game code of QuakeC's vr_grenfuse_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/vr.h"
#include "decls/orig_mon_ogre.h"
#include "decls/weapons.h"
#include "gview/vr_grenfuse_test.h"
#include "game_fields.h"
#include "game_ent.h"
#include "vr/vr_weapon_ids.h"

#ifdef QVR_TESTS

namespace
{
namespace fld
{
constexpr int classname = 28;
constexpr int angles = 19;
constexpr int ammo_rockets = 56;
constexpr int carry_player = 1096;
} // namespace fld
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
constexpr int VR_Grenade_Think = 1335;
} // namespace fnum
using game::Ent;
using game::SelfScope;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// vr_grenfuse_test.qc:40
void VR_GFT_To (float s, float frames)
{
	QCPP_FN (VR_GFT_To);
	G->vr_gft_s = s;
	G->vr_gft_wait = frames;
	G->vr_gft_t0 = G->time;
}

// vr_grenfuse_test.qc:47
void VR_GFT_End ()
{
	QCPP_FN (VR_GFT_End);
	// (cvars set at once: a localcmd waits behind the run's script)
	bi::cvar_set (QS ("vr_grenade_catch"), Str (QI (bi::ftos (G->vr_gft_catch).bits ())));
	bi::cvar_set (QS ("vr_grenade_countdown"), Str (QI (bi::ftos (G->vr_gft_count).bits ())));
	int p = bi::find (G->world, fld::classname, QS ("player")).ofs ();
	if (p != G->world.ofs ())
	{
		Ent (p).set (&qfields::takedamage, G->vr_gft_dmg);
	}
	if (G->vr_gft_shooter != G->world)
	{
		bi::remove (G->vr_gft_shooter);
		G->vr_gft_shooter = G->world;
	}
	if (G->vr_gft_target != G->world)
	{
		bi::remove (G->vr_gft_target);
		G->vr_gft_target = G->world;
	}
	qc::VR_Test_Verdict ();
	G->vr_gft_on = 0.0f;
	bi::cvar_set (QS ("vr_grenfuse_test"), QS ("0"));
}

// vr_grenfuse_test.qc:72
Str VR_GFT_Name (float c)
{
	QCPP_FN (VR_GFT_Name);
	if (c == 0.0f)
	{
		return QS ("hand grenade");
	}
	if (c == 1.0f)
	{
		return QS ("launcher grenade");
	}
	if (c == 2.0f)
	{
		return QS ("ogre grenade");
	}
	if (c == 4.0f)
	{
		return QS ("launcher grenade grabbed mid-air");
	}
	return QS ("launcher grenade, countdown off");
}

// vr_grenfuse_test.qc:82
glm::vec3 VR_GFT_Ahead (Ent p, float xDist)
{
	QCPP_FN (VR_GFT_Ahead);
	bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (p)->v_viewangle.y);
	glm::vec3 from = E (p)->origin + glm::vec3 (0.0f, 0.0f, 8.0f);
	bi::traceline (from, from + (G->v_forward * xDist), 1.0f, p);
	glm::vec3 at = G->trace_endpos - (G->v_forward * 16.0f);
	bi::traceline (at, at - glm::vec3 (0.0f, 0.0f, 256.0f), 1.0f, p);
	return G->trace_endpos + glm::vec3 (0.0f, 0.0f, 4.0f);
}

// vr_grenfuse_test.qc:93
Ent VR_GFT_Launch (Ent p)
{
	QCPP_FN (VR_GFT_Launch);
	int g_ = G->world.ofs ();
	if (G->vr_gft_case == 0.0f)
	{
		QSETV (OFS_RETURN, qc::VR_GFT_Ahead (p, 160.0f));
		g_ = qc::VR_HandGrenade_Make (p, WID_GRENADE_LAUNCHER, qk::AID_ROCKETS, QV (OFS_RETURN), glm::vec3 (0.0f, 0.0f, 0.0f))
		         .ofs ();
		Ent (g_).set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
		qc::VR_HandGrenade_Arm (p, Ent (g_), qk::cVR_MainHand, QS ("the test's pin"));
		return Ent (g_);
	}
	if ((G->vr_gft_case == 1.0f) || (G->vr_gft_case == 3.0f) || (G->vr_gft_case == 4.0f))
	{
		return qc::VR_FireGrenadeMissile (qk::cVR_MainHand);
	}
	glm::vec3 far_ = qc::VR_GFT_Ahead (p, 640.0f);
	glm::vec3 near_ = E (p)->origin + ((far_ - E (p)->origin) * 0.349999994f);
	near_.z = far_.z;
	G->vr_gft_target = Ent (bi::spawn ().ofs ());
	G->vr_gft_target.set (&qfields::classname, QS ("info_test_target"));
	G->vr_gft_target.set (&qfields::health, 100.0f);
	bi::setorigin (G->vr_gft_target, far_);
	G->vr_gft_shooter = Ent (bi::spawn ().ofs ());
	G->vr_gft_shooter.set (&qfields::classname, QS ("monster_test_shooter"));
	G->vr_gft_shooter.set (&qfields::flags, qk::FL_MONSTER);
	G->vr_gft_shooter.set (&qfields::enemy, G->vr_gft_target);
	bi::setorigin (G->vr_gft_shooter, near_ + glm::vec3 (0.0f, 0.0f, 24.0f));
	bi::vectoangles (far_ - near_);
	QSETV3 (G->vr_gft_shooter, fld::angles, 329923, QV (OFS_RETURN));
	{
		const SelfScope selfScope (G->vr_gft_shooter);
		qc::OgreFireGrenade (game::self ());
	}
	int e = bi::nextent (G->world).ofs ();
	while (frame.turn () && e)
	{
		if ((E (e)->owner == G->vr_gft_shooter) && E (e)->vr_grenade)
		{
			g_ = e;
		}
		e = bi::nextent (Ent (e)).ofs ();
	}
	return Ent (g_);
}

// vr_grenfuse_test.qc:137
float VR_GFT_Gone (Ent g_)
{
	QCPP_FN (VR_GFT_Gone);
	return !E (g_)->vr_grenade || (E (g_)->think != game::Fn (fnum::VR_Grenade_Think));
}

// vr_grenfuse_test.qc:142
void VR_GFT_Run (Ent p)
{
	QCPP_ENTERF (4526);
	float t0;
	float fuse = qc::VR_Grenade_Fuse ();
	int n = qc::VR_GFT_Name (G->vr_gft_case).id ();
	if (G->vr_gft_s == 0.0f)
	{
		QSETF (p, fld::ammo_rockets, 329961, qbi::max_ (E (p)->ammo_rockets, 10.0f));
		qc::VR_GFT_To (1.0f, 2.0f);
		QCPP_LEAVE ();
		return;
	}
	if (G->vr_gft_s == 1.0f)
	{
		bi::cvar_set (QS ("vr_grenade_countdown"), Str (G->vr_gft_case == 3.0f ? QS ("0").id () : QS ("1").id ()));
		G->vr_gft_ticks0 = G->vr_gren_ticks;
		G->vr_gft_arm = G->time;
		G->vr_gft_grab = 0.0f;
		G->vr_gft_g = qc::VR_GFT_Launch (p);
		if (G->vr_gft_g == G->world)
		{
			bi::sprintf (QS ("%s: none made"), n);
			qc::VR_Test_Check (0.0f, Str (QI (F (OFS_RETURN))));
			qc::VR_GFT_End ();
			QCPP_LEAVE ();
			return;
		}
		if (G->vr_gft_case == 3.0f)
		{
			t0 = !E (G->vr_gft_g)->vr_gren_lit;
			bi::sprintf (QS ("%s: not lit as it is thrown"), n);
			qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		}
		else
		{
			bi::sprintf (QS ("%s: lit as it is %s (the fizz, the countdown)"),
			             n,
			             G->vr_gft_case == 0.0f ? QS ("armed").id () : QS ("thrown").id ());
			qc::VR_Test_Check (E (G->vr_gft_g)->vr_gren_lit, Str (QI (F (OFS_RETURN))));
			t0 = qbi::fabs (E (G->vr_gft_g)->vr_gren_full - fuse) < 0.00100000005f;
			bi::sprintf (QS ("%s: its ticks timed to its %.2f s fuse (%.2f s)"), n, fuse, E (G->vr_gft_g)->vr_gren_full);
			qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		}
		qc::VR_GFT_To (2.0f, 0.0f);
		QCPP_LEAVE ();
		return;
	}
	if (G->vr_gft_s == 2.0f)
	{
		float t1 = !G->vr_gft_grab;
		if ((G->vr_gft_case == 4.0f) && t1 && ((G->time - G->vr_gft_arm) >= qk::VR_GFT_GRABAT) &&
		    !qc::VR_GFT_Gone (G->vr_gft_g))
		{
			G->vr_gft_grab = 1.0f;
			// (the fuse is timed from the grab now)
			G->vr_gft_arm = G->time;
			G->vr_gft_ticks0 = G->vr_gren_ticks;
			G->vr_gft_rearm0 = G->vr_gren_rearms;
			// (the grenade's tick sees the hand: no grip in the mock, so no real carry)
			QSETI (G->vr_gft_g, fld::carry_player, 330051, p);
			QCPP_LEAVE ();
			return;
		}
		// if(vr_gft_case == 4 && vr_gft_grab && vr_gft_g.carry_player != world && time - vr_gft_arm > 3 * VR_GFT_FRAME)
		if ((G->vr_gft_case == 4.0f) && G->vr_gft_grab && (E (G->vr_gft_g)->carry_player != G->world) &&
		    ((G->time - G->vr_gft_arm) > 0.0416999981f))
		{
			// (the catch seen: it flies on, as if thrown again)
			QSETI (G->vr_gft_g, fld::carry_player, 330065, G->world);
		}
		if (!QI (qc::VR_GFT_Gone (G->vr_gft_g)))
		{
			QCPP_LEAVE ();
			return;
		}
		float dt = G->time - G->vr_gft_arm;
		float ticks = G->vr_gren_ticks - G->vr_gft_ticks0;
		if (G->vr_gft_case == 4.0f)
		{
			bi::sprintf (QS ("%s: grabbed at %.1f s"), n, qk::VR_GFT_GRABAT);
			qc::VR_Test_Check (G->vr_gft_grab, Str (QI (F (OFS_RETURN))));
			t0 = (G->vr_gren_rearms - G->vr_gft_rearm0) == 1.0f;
			bi::sprintf (QS ("%s: the restart cue played once (%g)"), n, G->vr_gren_rearms - G->vr_gft_rearm0);
			qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
			t0 = ticks <= (G->vr_gft_tk1 + 1.0f);
			bi::sprintf (QS ("%s: one tick stream, not two (%g ticks vs %g in a plain fuse)"), n, ticks, G->vr_gft_tk1);
			qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		}
		// VR_Test_Check(dt >= fuse - 0.001 && dt <= fuse + 2 * VR_GFT_FRAME, sprintf("%s: went off %.3f s after it was %s (the fuse %.2f s)",
		t0 = dt >= (fuse - 0.00100000005f) && dt <= (fuse + 0.0277999993f);
		bi::sprintf (QS ("%s: went off %.3f s after it was %s (the fuse %.2f s)"),
		             n,
		             dt,
		             G->vr_gft_case == 0.0f ? QS ("armed").id () : QS ("thrown").id (),
		             fuse);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		if (G->vr_gft_case == 3.0f)
		{
			t0 = ticks == 0.0f;
			bi::sprintf (QS ("%s: no ticks (%g)"), n, ticks);
			qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		}
		else
		{
			t0 = ticks >= qk::VR_GFT_TICKS;
			bi::sprintf (QS ("%s: its countdown ticked %g times"), n, ticks);
			qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		}
		switch (qcpp_case (G->vr_gft_case))
		{
			case 0:
				G->vr_gft_dt0 = dt;
				G->vr_gft_tk0 = ticks;
				break;
			case 1:
				G->vr_gft_dt1 = dt;
				G->vr_gft_tk1 = ticks;
				break;
			case 2:
				G->vr_gft_dt2 = dt;
				G->vr_gft_tk2 = ticks;
				break;
		}
		qc::VR_GFT_To (3.0f, qk::VR_GFT_AFTER);
		QCPP_LEAVE ();
		return;
	}
	if (G->vr_gft_case < 4.0f)
	{
		G->vr_gft_case = G->vr_gft_case + 1.0f;
		qc::VR_GFT_To (1.0f, 0.0f);
		QCPP_LEAVE ();
		return;
	}
	float lo = qbi::min_ (G->vr_gft_dt0, qbi::min_ (G->vr_gft_dt1, G->vr_gft_dt2));
	float hi = qbi::max_ (G->vr_gft_dt0, qbi::max_ (G->vr_gft_dt1, G->vr_gft_dt2));
	t0 = (hi - lo) <= qk::VR_GFT_FRAME;
	bi::sprintf (QS ("hand, launcher and ogre grenades go off within a frame of each other (%.3f, %.3f, %.3f s)"),
	             G->vr_gft_dt0,
	             G->vr_gft_dt1,
	             G->vr_gft_dt2);
	qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
	lo = qbi::min_ (G->vr_gft_tk0, qbi::min_ (G->vr_gft_tk1, G->vr_gft_tk2));
	hi = qbi::max_ (G->vr_gft_tk0, qbi::max_ (G->vr_gft_tk1, G->vr_gft_tk2));
	t0 = (hi - lo) <= 1.0f;
	bi::sprintf (QS ("and tick alike (%g, %g, %g ticks)"), G->vr_gft_tk0, G->vr_gft_tk1, G->vr_gft_tk2);
	qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
	qc::VR_GFT_End ();
	QCPP_LEAVE ();
	return;
}

// vr_grenfuse_test.qc:242
void VR_GrenFuseTest_Frame ()
{
	QCPP_FN (VR_GrenFuseTest_Frame);
	float ask = qbi::cvar_hget (G->cvarh_vr_grenfuse_test);
	if (!QI (ask))
	{
		return;
	}
	int p = bi::find (G->world, fld::classname, QS ("player")).ofs ();
	if (p == G->world.ofs ())
	{
		return;
	}
	if (G->vr_gft_on != ask)
	{
		qc::VR_Test_Begin (QS ("grenfuse"));
		G->vr_gft_on = ask;
		G->vr_gft_case = 0.0f;
		G->vr_gft_catch = qbi::cvar_hget (G->cvarh_vr_grenade_catch);
		G->vr_gft_count = qbi::cvar_hget (G->cvarh_vr_grenade_countdown);
		G->vr_gft_dmg = E (p)->takedamage;
		Ent (p).set (&qfields::takedamage, qk::DAMAGE_NO);
		bi::cvar_set (QS ("vr_grenade_catch"), QS ("2"));
		qc::VR_GFT_To (0.0f, 2.0f);
	}
	if (G->vr_gft_wait > 0.0f)
	{
		G->vr_gft_wait = G->vr_gft_wait - 1.0f;
		return;
	}
	if ((G->time - G->vr_gft_t0) > qk::VR_GFT_GIVEUP)
	{
		bi::sprintf (QS ("timed out: case %g, state %g"), G->vr_gft_case, G->vr_gft_s);
		qc::VR_Test_Check (0.0f, Str (QI (F (OFS_RETURN))));
		qc::VR_GFT_End ();
		return;
	}
	// (the hands' getters and the guns read self)
	const SelfScope selfScope {Ent (p)};
	if (ask == 1.0f)
	{
		qc::VR_GFT_Run (Ent (p));
	}
	else
	{
		qc::VR_GFT_End ();
	}
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).

#endif // QVR_TESTS
