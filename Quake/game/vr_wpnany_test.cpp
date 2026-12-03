// vr_wpnany_test.cpp -- vr_systems_test 43 (any open floor ahead: wpnany, his VR notes vrtesthall_2026-12-03_01-10-30
// and 01-20-29; docs/vr-port/WEAPON_STATE.md).
//   - a nailgun lying on the floor (a thrown weapon, its own record, its magazine in): the main hand at its magazine's
//     box (its model's as it lies: weapondrawnpose 65) still: nothing; striking it faster than vr_reload_bump_speed: its
//     magazine is knocked out (the gun's flags lose it, its record's clip goes with the magazine, which lies about);
//   - a live round thrown at the pouch (rising, not falling: thrown at it), ejected by him: it goes back into the pouch.
// Runs over frames (VR_WpnAnyTest_Frame, from VR_SysTest_Frame) and ends on its verdict line "wpnany: N passed,
// M failed"; a step's give-up after giveUp seconds of game time is a FAIL "timed out".
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "decls/vr.h"
#include "decls/vr_embed.h"
#include "decls/vr_reload.h"
#include "decls/vr_wpnholster.h"
#include "gview/vr_wpnany_test.h"
#include "game_fields.h"
#include "game_ent.h"
#include "common.h"
#include "console.h"
#include "cvar.h"

#ifdef QVR_TESTS

namespace qc
{
void reloadFreeHitFrame (float xHand); // (vr_reload.cpp: a gun not in his hands knocked by a hit)
} // namespace qc

namespace
{
using game::Ent;
using game::Str;
namespace bi = game::bi;

constexpr float giveUp = 10.0f; // s of game time a step may take
constexpr int fldClassname = 28; // .classname (game_fields.h)
constexpr float handMain = 1.0f; // QC cVR_MainHand
constexpr float widNailgun = 6.0f;
constexpr int noMag = 16; // QC QVR_WPNFLAG_NOMAG
constexpr float aidShells = 1.0f; // QC AID_SHELLS
constexpr int stillFrames = 8; // frames at rest that end the gun's fall
constexpr int catchFrames = 36; // frames the round may take to go in

enum class Step
{
	Idle,
	Waiting, // asked: until your client is in the game
	Land, // the nailgun dropped: until it lies still
	Pouch, // the round thrown at the pouch: until it is in
};

// the run (not saved: a test's own)
struct WpnAnyTest
{
	Step step = Step::Idle;
	float started = 0.0f, stepStart = 0.0f;
	int player = 0, gun = 0, round = 0, frames = 0, still = 0;
	float flags0 = 0.0f, shells0 = 0.0f;
};
WpnAnyTest wa;

void check (bool ok, const char* what)
{
	qc::VR_Test_Check (ok ? 1.0f : 0.0f, Str::engine (what));
}

void finish ()
{
	QCPP_VM ();
	if (wa.gun && !Ent (wa.gun).ed ()->free)
		bi::remove (Ent (wa.gun));
	const Ent p (wa.player);
	if (p)
		p.set (&qfields::flags, wa.flags0);
	wa = WpnAnyTest {};
	qc::VR_Test_Verdict ();
}

// the magazines lying within `r` units of `at`
int magsNear (const glm::vec3& at, float r)
{
	QCPP_VM ();
	int n = 0;
	const Str cls (G->VR_RELOAD_MAGCLASS_);
	for (Ent m = bi::find (G->world, fldClassname, cls); m != G->world; m = bi::find (m, fldClassname, cls))
		n += qbi::vlen (E (m)->origin - at) <= r;
	return n;
}

void startPouch ()
{
	QCPP_VM ();
	const Ent p (wa.player);
	if (p->ammopouchz == glm::vec3 (0.0f))
	{
		check (false, "the pouch: his pouch is reported (ammopouchz)");
		finish ();
		return;
	}
	p.set (&qfields::ammo_shells, 10.0f);
	wa.shells0 = p->ammo_shells;
	const Ent r = qc::VR_Reload_MakeRound (0.0f, aidShells, 1.0f, p->ammopouchpos, glm::vec3 (0.0f));
	r.set (&qfields::vr_ammo_ejected_by, p);
	r.set (&qfields::vr_ammo_ejected_hand, handMain);
	r.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 60.0f)); // (rising: thrown at it, not falling in)
	wa.round = r.ofs ();
	wa.frames = 0;
	wa.stepStart = G->time;
	wa.step = Step::Pouch;
}

void pouchFrame ()
{
	QCPP_VM ();
	const Ent p (wa.player);
	const bool gone = Ent (wa.round).ed ()->free || E (wa.round)->classname.id () != G->VR_RELOAD_CLASS_;
	if (!gone && ++wa.frames < catchFrames)
		return;
	Con_Printf ("wpnany: a live round thrown at the pouch: %s, shells %g -> %g\n",
	            gone ? "gone" : "still out",
	            wa.shells0,
	            p->ammo_shells);
	check (gone && p->ammo_shells == wa.shells0 + 1.0f,
	       "a live round thrown at his pouch (rising) goes back in: one more shell, the round gone");
	if (!gone)
		bi::remove (Ent (wa.round));
	finish ();
}

void knockChecks ()
{
	QCPP_VM ();
	const Ent p (wa.player);
	const Ent w (wa.gun);
	const Ent rec (E (w)->weaponinst);
	glm::vec3 box[4];
	for (int i = 0; i < 4; i++)
		box[i] = bi::weapondrawnpose (w, (float)i, 65.0f);
	const bool hasBox = box[1] != glm::vec3 (0.0f);
	Con_Printf ("wpnany: the lying nailgun's magazine box: at %.1f units from its origin, half axes %.1f %.1f %.1f\n",
	            qbi::vlen (box[0] - E (w)->origin),
	            qbi::vlen (box[1]),
	            qbi::vlen (box[2]),
	            qbi::vlen (box[3]));
	check (hasBox && qbi::vlen (box[0] - E (w)->origin) < 24.0f,
	       "a lying nailgun: its magazine's box is known from its model as it lies, near it");
	if (!hasBox)
	{
		finish ();
		return;
	}
	const float clip0 = E (rec)->wi_clip;
	const int mags0 = magsNear (box[0], 64.0f);
	// still, at its magazine: nothing
	p.set (&qfields::handpos, box[0]);
	p.set (&qfields::handvel, glm::vec3 (0.0f));
	qc::reloadFreeHitFrame (handMain);
	check (!((int)E (w)->weaponflags & noMag) && E (rec)->wi_clip == clip0,
	       "a still hand at the lying gun's magazine: it stays in");
	// struck down into it faster than the bump speed: knocked out
	const float bump = Cvar_VariableValue ("vr_reload_bump_speed");
	p.set (&qfields::handpos, box[0]);
	p.set (&qfields::handvel, glm::vec3 (0.0f, 0.0f, -(bump + 1.0f)));
	qc::reloadFreeHitFrame (handMain);
	const int mags1 = magsNear (box[0], 64.0f);
	Con_Printf ("wpnany: struck at %.1f m/s: flags %d, clip %g (was %g), magazines near %d (were %d)\n",
	            bump + 1.0f,
	            (int)E (w)->weaponflags,
	            E (rec)->wi_clip,
	            clip0,
	            mags1,
	            mags0);
	check (((int)E (w)->weaponflags & noMag) && E (rec)->wi_clip == 0.0f && mags1 == mags0 + 1,
	       "a hand striking a lying gun's magazine: knocked out (its flags, its record's clip, the magazine out)");
	check (qc::VRGetEntWeaponInst (p, handMain) != rec,
	       "the hit leaves the hand as it was (the gun's record not left on it)");
	startPouch ();
}

void landFrame ()
{
	QCPP_VM ();
	const Ent w (wa.gun);
	wa.still = qbi::vlen (E (w)->velocity) < 1.0f ? wa.still + 1 : 0;
	if (wa.still < stillFrames)
		return;
	knockChecks ();
}

void begin ()
{
	QCPP_VM ();
	qc::VR_Test_BeginFlags (Str::engine ("wpnany"), 1.0f); // (VR_TEST_LOUD: seen with developer 0)
	wa.player = Ent (EDICT_TO_PROG (EDICT_NUM (1))).ofs ();
	const Ent p (wa.player);
	wa.flags0 = p->flags;
	p.set (&qfields::flags, (float)((int)wa.flags0 | 64 | 128)); // FL_GODMODE | FL_NOTARGET
	bi::makevectors (glm::vec3 (0.0f, p->v_angle.y, 0.0f));
	const glm::vec3 from = p->origin + G->v_forward * 40.0f;
	const Ent w = qc::VR_ET_ThrowSword (p, widNailgun, from, glm::vec3 (0.0f), G->v_forward, 0.0f);
	if (w == G->world)
	{
		check (false, "a nailgun dropped ahead");
		finish ();
		return;
	}
	Ent (E (w)->weaponinst).set (&qfields::wi_clip, 20.0f);
	w.set (&qfields::weaponflags, (float)((int)E (w)->weaponflags & ~noMag));
	wa.gun = w.ofs ();
	wa.still = 0;
	wa.stepStart = G->time;
	wa.step = Step::Land;
}
} // namespace

namespace qc
{
void VR_WpnAnyTest_Start ()
{
	wa = WpnAnyTest {};
	wa.started = game::glob<QG_VIEW> ().time;
	wa.step = Step::Waiting;
}

void VR_WpnAnyTest_Frame ()
{
	if (wa.step == Step::Idle)
		return;
	QCPP_VM ();
	if (wa.step == Step::Waiting)
	{
		if (svs.maxclients >= 1 && svs.clients[0].active && svs.clients[0].spawned)
		{
			const Ent was = G->self;
			G->self = Ent (EDICT_TO_PROG (EDICT_NUM (1)));
			begin ();
			G->self = was;
		}
		else if (G->time > wa.started + giveUp)
		{
			wa = WpnAnyTest {};
			Con_Printf ("wpnany: 0 passed, 1 failed (timed out: no player in the game)\n");
		}
		return;
	}
	const Ent was = G->self;
	G->self = Ent (wa.player);
	qc::VR_PE_HoldStill ();
	if (G->time > wa.stepStart + giveUp)
	{
		Con_Printf ("wpnany: a step timed out\n");
		check (false, "timed out");
		finish ();
	}
	else if (wa.step == Step::Land)
		landFrame ();
	else if (wa.step == Step::Pouch)
		pouchFrame ();
	G->self = was;
}
} // namespace qc
#endif // QVR_TESTS
