// vr_magmom_test.cpp -- vr_systems_test 21 (any map: magmomentum, his 2026-12-01 note "Magazines ejected during
// flatscreen reload animations do not seem to carry the player's movement as momentum").
//   The nailgun's magazine let out (VR_Reload_EjectOut: flat-screen play's reload eject, and VR's) with him still and
//   running forward at runSpeed, flat-screen then VR: the running one's initial velocity is the still one's plus his
//   (within tol), and it lands further ahead along his facing. Then VR_Reload_CarrierVel's mover: a lift (MOVETYPE_PUSH)
//   he stands on adds its velocity, in the air it does not.
// Runs over frames (VR_MagMomTest_Frame, from VR_SysTest_Frame) and ends on its verdict line
// "magmomtest: N passed, M failed"; a case's give-up after giveUp seconds of game time is a FAIL "timed out".
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "decls/vr.h"
#include "decls/vr_reload.h"
#include "gview/vr_magmom_test.h"
#include "game_fields.h"
#include "game_ent.h"
#include "console.h"

#ifdef QVR_TESTS

namespace
{
namespace qb
{
} // namespace qb
namespace bi = game::bi;

using game::Ent;
using game::Str;

constexpr float giveUp = 4.0f; // s of game time a magazine may take to land
constexpr float runSpeed = 320.0f; // u/s: running (sv_maxspeed)
constexpr float tol = 2.0f; // u/s: the velocity's match
constexpr float aheadMin = 24.0f; // units: how much further ahead the running one must land, at least
constexpr float widNailgun = 6.0f;
constexpr float handMain = 1.0f;
constexpr int flOnGround = 512;

enum class Step
{
	Idle,
	Waiting, // asked: until your client is in the game (its verdict lines are broadcast)
	Flying, // a magazine out: until it lands
};

// the case running (not saved: a test's own). Cases: 0 flat still, 1 flat running, 2 VR still, 3 VR running.
struct MagMomTest
{
	Step step = Step::Idle;
	float started = 0.0f, since = 0.0f;
	int player = 0, mag = 0, which = 0;
	float flat0 = 0.0f;
	glm::vec3 fwd {0.0f}, from {0.0f}, vel[4] {};
	float ahead[4] {};
};
MagMomTest mt;

void check (bool ok, const char* what)
{
	qc::VR_Test_Check (ok ? 1.0f : 0.0f, Str::engine (what));
}

void finish ()
{
	const Ent p (mt.player);
	if (p)
	{
		p.set (&qfields::vr_flatscreen, mt.flat0);
		p.set (&qfields::velocity, glm::vec3 (0.0f));
	}
	mt = MagMomTest {};
	qc::VR_Test_Verdict ();
}

// The newest edict past `after` whose magazine `p` let out (VR_Reload_MagFly marks it), or 0.
int newMag (int p, int after)
{
	for (int i = qcvm->num_edicts - 1; i > after; --i)
	{
		edict_t* ed = EDICT_NUM (i);
		if (ed->free)
			continue;
		const Ent e (EDICT_TO_PROG (ed));
		if (e.ent (&qfields::vr_ammo_ejected_by) == Ent (p))
			return e.ofs ();
	}
	return 0;
}

// Case `which`: the nailgun's full magazine out of his main hand, him still or running along his facing.
void eject (int which)
{
	QCPP_VM ();
	const Ent p (mt.player);
	const bool flat = which < 2, running = which & 1;
	p.set (&qfields::vr_flatscreen, flat ? 1.0f : 0.0f);
	qc::VRGiveEntWeapon (p, handMain, widNailgun, 0.0f, 50.0f);
	bi::makevectors (glm::vec3 (0.0f, p->angles.y, 0.0f));
	mt.fwd = G->v_forward;
	p.set (&qfields::velocity, running ? mt.fwd * runSpeed : glm::vec3 (0.0f));
	check (qbi::vlen (qc::VR_Reload_CarrierVel (p.ofs ()) - p->velocity) < 0.01f,
	       running ? "running: the motion he carries is his velocity" : "still: he carries no motion");
	const int before = qcvm->num_edicts - 1;
	const int lastBefore = newMag (p.ofs (), 0);
	qc::VR_Reload_EjectOut (p,
	                        handMain,
	                        qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_flat_mag_eject_speed)),
	                        Str::engine ("magmomtest"));
	p.set (&qfields::velocity, glm::vec3 (0.0f)); // (his own running stops: only the magazine's flight is watched)
	int r = newMag (p.ofs (), before);
	if (!r)
	{
		r = newMag (p.ofs (), 0);
		r = r == lastBefore ? 0 : r; // (an edict reused below the count)
	}
	check (r != 0, "the magazine is let out, flying");
	if (!r)
	{
		finish ();
		return;
	}
	const Ent m (r);
	mt.mag = r;
	mt.from = m->origin;
	mt.vel[which] = m->velocity;
	Con_Printf ("magmomtest: case %d (%s, %s): out at %.0f %.0f %.0f, velocity %.1f %.1f %.1f\n",
	            which,
	            flat ? "flat" : "VR",
	            running ? "running" : "still",
	            mt.from.x,
	            mt.from.y,
	            mt.from.z,
	            m->velocity.x,
	            m->velocity.y,
	            m->velocity.z);
	if (running)
	{
		const glm::vec3 d = mt.vel[which] - mt.vel[which - 1];
		Con_Printf ("magmomtest: running minus still %.1f %.1f %.1f (his %.1f %.1f %.1f)\n",
		            d.x,
		            d.y,
		            d.z,
		            mt.fwd.x * runSpeed,
		            mt.fwd.y * runSpeed,
		            0.0f);
		check (qbi::vlen (d - mt.fwd * runSpeed) < tol,
		       flat ? "flat: the running magazine's velocity is the still one's plus his"
		            : "VR: the running magazine's velocity is the still one's plus his");
	}
	mt.which = which;
	mt.step = Step::Flying;
	mt.since = game::glob<QG_VIEW> ().time;
}

// VR_Reload_CarrierVel's mover: a lift's velocity added while he stands on it, not in the air.
void moverChecks ()
{
	const Ent p (mt.player);
	const Ent lift = game::bi::spawn ();
	lift.set (&qfields::movetype, 7.0f); // MOVETYPE_PUSH
	lift.set (&qfields::velocity, glm::vec3 (40.0f, -30.0f, 100.0f));
	const Ent ground0 = p.ent (&qfields::groundentity);
	const float flags0 = p->flags;
	const glm::vec3 own (100.0f, 0.0f, 0.0f);
	p.set (&qfields::velocity, own);
	p.set (&qfields::groundentity, lift);
	p.set (&qfields::flags, (float)((int)flags0 | flOnGround));
	check (qbi::vlen (qc::VR_Reload_CarrierVel (p.ofs ()) - (own + lift->velocity)) < 0.01f,
	       "on a lift: the motion he carries is his plus the lift's");
	p.set (&qfields::flags, (float)((int)flags0 & ~flOnGround));
	check (qbi::vlen (qc::VR_Reload_CarrierVel (p.ofs ()) - own) < 0.01f, "in the air: only his own");
	lift.set (&qfields::movetype, 0.0f);
	p.set (&qfields::flags, (float)((int)flags0 | flOnGround));
	check (qbi::vlen (qc::VR_Reload_CarrierVel (p.ofs ()) - own) < 0.01f, "on something not a mover: only his own");
	p.set (&qfields::flags, flags0);
	p.set (&qfields::groundentity, ground0);
	p.set (&qfields::velocity, glm::vec3 (0.0f));
	game::bi::remove (lift);
}

void begin ()
{
	qc::VR_Test_BeginFlags (Str::engine ("magmomtest"), 1.0f); // (VR_TEST_LOUD: seen with developer 0)
	mt.player = Ent (EDICT_TO_PROG (EDICT_NUM (1))).ofs ();
	mt.flat0 = Ent (mt.player)->vr_flatscreen;
	moverChecks ();
	eject (0);
}
} // namespace

namespace qc
{
void VR_MagMomTest_Start ()
{
	mt = MagMomTest {};
	mt.started = game::glob<QG_VIEW> ().time;
	mt.step = Step::Waiting;
}

void VR_MagMomTest_Frame ()
{
	if (mt.step == Step::Idle)
		return;
	QG_VIEW& g = game::glob<QG_VIEW> ();
	if (mt.step == Step::Waiting)
	{
		if (svs.maxclients >= 1 && svs.clients[0].active && svs.clients[0].spawned)
			begin ();
		else if (g.time > mt.started + giveUp)
		{
			mt = MagMomTest {};
			Con_Printf ("magmomtest: 0 passed, 1 failed (timed out: no player in the game)\n");
		}
		return;
	}
	const Ent m (mt.mag);
	const bool gone = m.ed ()->free;
	const bool landed = !gone && ((int)m->flags & flOnGround);
	if (!landed && !gone && g.time < mt.since + giveUp)
		return;
	check (landed, "the magazine lands");
	if (!landed)
	{
		finish ();
		return;
	}
	const int w = mt.which;
	mt.ahead[w] = qdot (m->origin - mt.from, mt.fwd);
	Con_Printf ("magmomtest: case %d landed after %.2f s, %.0f units ahead along his facing\n",
	            w,
	            g.time - mt.since,
	            mt.ahead[w]);
	game::bi::remove (m);
	if (w & 1)
		check (mt.ahead[w] > mt.ahead[w - 1] + aheadMin,
		       w < 2 ? "flat: running, it lands further ahead than still"
		             : "VR: running, it lands further ahead than still");
	if (w == 3)
	{
		finish ();
		return;
	}
	eject (w + 1);
}
} // namespace qc
#endif // QVR_TESTS
