// vr_propguns_test.cpp -- vr_systems_test 88 (propguns, his VR notes 2026-12-04: an open super shotgun prop's bayonet stayed
// where the shut gun has it; an open revolver prop went through walls by its cylinder, and a hand could not close it,
// spin it or press its ejector rod: "figure out why those interactions only work when the revolver is held in the
// player's hand, and make them work generically in every situation"). Any open floor ahead (e1m1's start).
//   collide   guns lying ahead, their parts open (view::gunParts): the open revolver's Box3D body has its swung-out
//             cylinder (its middle on the body's shapes), the shut one's not there (control); the open super shotgun's
//             bayonet (its Box3D piece's tip) on its barrels: as far from their load port as on the shut gun, and moved
//   close     a hand pushing up from below the open lying revolver's cylinder swings it home (reloadFreeRevolverFrame:
//             VR_Revolver_OtherHand with that gun on the other hand); a still hand there doesn't (control)
//   spin      a swipe across the open cylinder spins it (its record's wi_rv_spin), and it runs down where it lies, turned
//   eject     the ejector rod pressed back: its shells out (a live one a loose round, the spent one gone), the chambers
//             empty
//   carried   the same push on the open revolver carried as a prop by the other hand (VR_Carry) swings it home
// Runs over frames (VR_PropGunsTest_Frame, from VR_SysTest_Frame): the guns made, then until their bodies lie still (a
// counted most), then the hand checks in one frame, then until the spin has run down; ends on its verdict line
// "propguns: N passed, M failed" (a give-up after giveUp seconds of game time: FAIL "timed out"). A test file: built only
// with the tests (QVR_TESTS).
#include "game_rt.h"
#include "decls/vr.h"
#include "decls/vr_carry.h"
#include "decls/vr_embed.h"
#include "decls/vr_reload.h"
#include "decls/vr_util.h"
#include "gview/vr_propguns_test.h"
#include "game_fields.h"
#include "game_ent.h"
#include "common.h"
#include "console.h"
#include "vr_mpwpnhands.h"
#include "../vr/vr_box3d.hpp"

#ifdef QVR_TESTS

namespace
{
namespace bi = game::bi;
using game::Ent;
using game::Str;

constexpr float handOff = 0.0f; // QC cVR_OffHand
constexpr float handMain = 1.0f; // QC cVR_MainHand
constexpr float widSsg = 5.0f, widRevolver = 31.0f; // QC WID_*
constexpr int flagSsgOpen = 32; // QVR_WPNFLAG_SSG_OPEN
constexpr float attBayonet = 1.0f; // QC VR_ATT_BAYONET
constexpr float rvOpen = 95.0f; // degrees the revolver's crane swings out (vr_reload.cpp revolverOpenAngle)
constexpr float rvHalf = 0.99f; // the cylinder's half length (RV_CYL_LEN * 0.5 * RV_SCALE)
constexpr float rvRadius = 1.0125f; // its radius (RV_CYL_RADIUS * RV_SCALE)
constexpr float rvRodTip = 2.439f; // the ejector rod's tip ahead of the back face (RV_ROD_TIP * RV_SCALE)
constexpr float giveUp = 12.0f; // s of game time the test may take
constexpr int settleFrames = 216; // the most frames the guns may take to lie still (3 s)
constexpr int spinFrames = 720; // the most frames a spin may take to run down (10 s)

enum class Step
{
	Idle,
	Waiting, // asked: until your client is in the game
	Settle, // the guns made: until their bodies lie still
	Spin, // the spin given: until it has run down
};

// the test's state (not saved: a test's own)
struct PropGunsTest
{
	Step step = Step::Idle;
	float started = 0.0f;
	int player = 0, frames = 0, ssg = 0, open = 0, shut = 0;
	float at0 = 0.0f;
};
PropGunsTest pg;

void check (bool ok, const char* what)
{
	qc::VR_Test_Check (ok ? 1.0f : 0.0f, Str::engine (what));
}

void drop (int e)
{
	if (e && !Ent (e).ed ()->free)
		bi::remove (Ent (e));
}

// The player's main hand's fields the checks set, put back after.
struct MainHand
{
	glm::vec3 pos, vel;
	explicit MainHand (const Ent p) : pos (p->handpos), vel (p->handvel)
	{
	}
	void restore (const Ent p) const
	{
		p.set (&qfields::handpos, pos);
		p.set (&qfields::handvel, vel);
	}
};

// A gun of weapon id `wid` lying ahead of `p`, `side` units to his right, its record fresh.
int lyingGun (const Ent p, float wid, float side)
{
	QCPP_VM ();
	bi::makevectors (glm::vec3 (0.0f, p->v_angle.y, 0.0f));
	const glm::vec3 from = p->origin + G->v_forward * 44.0f + G->v_right * side;
	const Ent w = qc::VR_ET_ThrowSword (p, wid, from, glm::vec3 (0.0f), G->v_forward, 0.0f);
	if (w == G->world)
		return 0;
	w.set (&qfields::velocity, glm::vec3 (0.0f));
	w.set (&qfields::avelocity, glm::vec3 (0.0f));
	w.set (&qfields::angles, glm::vec3 (0.0f, p->v_angle.y, 0.0f));
	return w.ofs ();
}

// How far `at` lies off edict `e`'s Box3D shapes (units); -1: no body.
float offShapes (int e, const glm::vec3& at)
{
	glm::vec3 near (0.0f);
	if (!qvr::box3d::shapeNearest (NUM_FOR_EDICT (Ent (e).ed ()), at, at, near))
		return -1.0f;
	return qbi::vlen (near - at);
}

// The open revolver `w`'s cylinder as it lies swung out (weapondrawnpose 66): its back face's middle, its axis, its
// middle, and the gun's up and left (VR_Revolver_Frame's).
struct Cylinder
{
	glm::vec3 port, axis, mid, up, left;
};
Cylinder cylinderOf (const Ent w)
{
	QCPP_VM ();
	Cylinder c;
	c.port = bi::weapondrawnpose (w, rvOpen * 4.0f, 66.0f);
	c.axis = qbi::normalize (bi::weapondrawnpose (w, rvOpen * 4.0f + 1.0f, 66.0f));
	c.mid = c.port + c.axis * rvHalf;
	const glm::vec3 a = E (w)->angles;
	bi::makevectors (glm::vec3 (-a.x, a.y, a.z));
	c.up = qbi::normalize (G->v_up - c.axis * qdot (G->v_up, c.axis));
	c.left = qc::VR_Cross (c.up, c.axis);
	return c;
}

void collide ()
{
	QCPP_VM ();
	const Ent rvOpenGun (pg.open), rvShutGun (pg.shut), ssg (pg.ssg);
	// the revolver: its swung-out cylinder's middle, on the open one's body and not on the shut one's
	const float onOpen = offShapes (pg.open, cylinderOf (rvOpenGun).mid);
	const float onShut = offShapes (pg.shut, cylinderOf (rvShutGun).mid);
	Con_Printf (
	    "propguns: collide: the swung-out cylinder's middle %.2f units off the open revolver's body, %.2f off the "
	    "shut one's\n",
	    onOpen,
	    onShut);
	check (onOpen >= 0.0f && onOpen < 0.25f, "collide: the open revolver prop's body has its swung-out cylinder");
	check (onShut > 0.5f, "collide: the shut revolver's body has no cylinder there (control)");
	// the super shotgun: its bayonet on its barrels as they are posed (weapondrawnpose 67: its Box3D piece's), the
	// barrels' load port (66) as the other point on them
	const float ang = qbi::cvar_hget (G->cvarh_vr_reload_ssg_open_angle);
	const glm::vec3 tipOpen = bi::weapondrawnpose (ssg, 0.0f, 67.0f);
	const glm::vec3 mountOpen = bi::weapondrawnpose (ssg, 1.0f, 67.0f);
	const glm::vec3 portOpen = bi::weapondrawnpose (ssg, (float)(int)ang * 4.0f, 66.0f);
	const float flags = E (ssg)->weaponflags;
	ssg.set (&qfields::weaponflags, (float)((int)flags & ~flagSsgOpen));
	const glm::vec3 mountShut = bi::weapondrawnpose (ssg, 1.0f, 67.0f);
	const glm::vec3 portShut = bi::weapondrawnpose (ssg, 0.0f, 66.0f);
	ssg.set (&qfields::weaponflags, flags);
	const float dOpen = qbi::vlen (mountOpen - portOpen), dShut = qbi::vlen (mountShut - portShut);
	const float moved = qbi::vlen (mountOpen - mountShut);
	const float tipOff = offShapes (pg.ssg, tipOpen);
	Con_Printf (
	    "propguns: collide: the open super shotgun's bayonet mount %.2f units from its barrels' port (shut %.2f), "
	    "moved %.2f; its tip %.2f off its body\n",
	    dOpen,
	    dShut,
	    moved,
	    tipOff);
	check (tipOpen != glm::vec3 (0.0f) && qbi::fabs (dOpen - dShut) < 0.1f && moved > 1.0f,
	       "bayonet: the open super shotgun prop's bayonet turned down with its barrels");
	check (tipOff >= 0.0f && tipOff < 0.25f, "bayonet: its Box3D piece where the bayonet is drawn (its tip on the body)");
}

// Hand `main` put at `at` moving `vel` (m/s) for one call of reloadFreeRevolverFrame.
void handAt (const Ent p, const glm::vec3& at, const glm::vec3& vel)
{
	p.set (&qfields::handpos, at);
	p.set (&qfields::handvel, vel);
	qc::reloadFreeRevolverFrame (handMain);
}

// A push from below the open revolver `w`'s cylinder at `speed` m/s (0: a still hand). True: swung home.
bool pushHome (const Ent p, const Ent w, float speed)
{
	QCPP_VM ();
	const Ent rec (E (w)->weaponinst);
	rec.set (&qfields::wi_rv_open, 1.0f);
	const Cylinder c = cylinderOf (w);
	const glm::vec3 home = qbi::normalize (c.left * -0.137f + c.up * 0.99f);
	handAt (p, c.mid - home * 0.5f, home * speed);
	return E (rec)->wi_rv_open == 0.0f;
}

void hands (const Ent p)
{
	QCPP_VM ();
	const MainHand hand (p);
	const Ent w (pg.open);
	const Ent rec (E (w)->weaponinst);
	const float pushSpeed = qbi::cvar_hget (G->cvarh_vr_revolver_close_push_speed) + 0.5f;
	// close
	const bool still = pushHome (p, w, 0.0f);
	const bool closed = pushHome (p, w, pushSpeed);
	Con_Printf ("propguns: close: a still hand under the cylinder closes it %d; a push up from below %d\n", still, closed);
	check (!still, "close: a still hand under the open lying revolver's cylinder leaves it out (control)");
	check (closed, "close: a push up from below swings the open lying revolver's cylinder home");
	// eject: a live and a spent shell in, the rod's tip pressed back
	rec.set (&qfields::wi_rv_open, 1.0f);
	rec.set (&qfields::wi_rv, 0.0f);
	qc::VR_Revolver_SetChamber (rec, 0.0f, 1.0f);
	qc::VR_Revolver_SetChamber (rec, 1.0f, 2.0f);
	const Ent h = qc::VR_Revolver_Hand (p, handOff);
	h.set (&qfields::rvh_rod, 0.0f);
	const float live0 = G->vr_rv_ej_live, spent0 = G->vr_rv_ej_spent;
	const Cylinder c = cylinderOf (w);
	const float rodSpeed = qbi::cvar_hget (G->cvarh_vr_revolver_eject_rod_speed) + 0.5f;
	handAt (p, c.port + c.axis * rvRodTip, c.axis * -rodSpeed);
	// (vr_revolver_spent_first: the first press throws out the spent one only, the second the live one: as in the hand)
	const bool spentFirst = qbi::cvar_hget (G->cvarh_vr_revolver_spent_first) != 0.0f;
	const float chambers1 = E (rec)->wi_rv;
	h.set (&qfields::rvh_rod, 0.0f);
	handAt (p, c.port + c.axis * rvRodTip, c.axis * -rodSpeed);
	const float live = G->vr_rv_ej_live - live0, spent = G->vr_rv_ej_spent - spent0;
	Con_Printf ("propguns: eject: the rod pressed twice: chambers %g then %g, %g live and %g spent out, open %g\n",
	            chambers1,
	            E (rec)->wi_rv,
	            live,
	            spent,
	            E (rec)->wi_rv_open);
	check ((chambers1 != 0.0f) == spentFirst && E (rec)->wi_rv == 0.0f && live == 1.0f && spent == 1.0f &&
	           E (rec)->wi_rv_open != 0.0f,
	       "eject: the ejector rod pressed on the open lying revolver throws out its shells (the spent first)");
	// carried: the open revolver carried as a prop by the off hand, pushed home by the main hand
	qc::VR_Carry_Start (p, handOff, w);
	const bool carried = qc::VR_Carry_Held (p, handOff) == w;
	const bool carriedClosed = carried && pushHome (p, w, pushSpeed);
	if (carried)
		qc::VR_Hand_Release (p, handOff, Str::engine ("test"));
	Con_Printf ("propguns: carried: held as a prop by the off hand %d, pushed home %d\n", carried, carriedClosed);
	check (carriedClosed, "carried: a push up from below swings home the cylinder of a revolver carried as a prop");
	// spin: a swipe across the open cylinder (not right after loading)
	rec.set (&qfields::wi_rv_open, 1.0f);
	rec.set (&qfields::wi_rv_spin, 0.0f);
	rec.set (&qfields::wi_rv_ofs, 0.0f);
	h.set (&qfields::rvh_spun, -10.0f);
	h.set (&qfields::rvh_held_at, -10.0f);
	const Cylinder s = cylinderOf (w);
	const float spinSpeed = qbi::cvar_hget (G->cvarh_vr_revolver_spin_speed) + 0.7f;
	handAt (p, s.mid + s.up * rvRadius, qc::VR_Cross (s.axis, s.up) * spinSpeed);
	const float spin = E (rec)->wi_rv_spin;
	hand.restore (p);
	Con_Printf ("propguns: spin: a swipe across the open cylinder: %.0f deg/s\n", spin);
	check (spin != 0.0f, "spin: a swipe across the open lying revolver's cylinder spins it");
	pg.at0 = E (rec)->wi_rv_at;
}

void finish ()
{
	drop (pg.ssg);
	drop (pg.open);
	drop (pg.shut);
	pg = PropGunsTest {};
	qc::VR_Test_Verdict ();
}

void begin ()
{
	QCPP_VM ();
	qc::VR_Test_BeginFlags (Str::engine ("propguns"), 1.0f); // (VR_TEST_LOUD: seen with developer 0)
	pg.player = Ent (EDICT_TO_PROG (EDICT_NUM (1))).ofs ();
	const Ent p (pg.player);
	pg.ssg = lyingGun (p, widSsg, -24.0f);
	pg.open = lyingGun (p, widRevolver, 0.0f);
	pg.shut = lyingGun (p, widRevolver, 24.0f);
	if (!pg.ssg || !pg.open || !pg.shut)
	{
		check (false, "three guns lying ahead");
		finish ();
		return;
	}
	const Ent ssg (pg.ssg);
	const Ent ssgRec (E (ssg)->weaponinst), openRec (E (Ent (pg.open))->weaponinst),
	    shutRec (E (Ent (pg.shut))->weaponinst);
	ssgRec.set (&qfields::wi_attach, attBayonet);
	ssg.set (&qfields::weaponflags, (float)((int)E (ssg)->weaponflags | flagSsgOpen));
	openRec.set (&qfields::wi_rv_open, 1.0f);
	shutRec.set (&qfields::wi_rv_open, 0.0f);
	pg.frames = 0;
	pg.step = Step::Settle;
}

void settleFrame ()
{
	QCPP_VM ();
	bool still = true;
	for (const int e : {pg.ssg, pg.open, pg.shut})
		still = still && offShapes (e, E (Ent (e))->origin) >= 0.0f && qbi::vlen (E (Ent (e))->velocity) < 1.0f;
	if (!still && pg.frames < settleFrames)
		return;
	check (still, "the guns' bodies made, lying still");
	collide ();
	hands (Ent (pg.player));
	pg.frames = 0;
	pg.step = Step::Spin;
}

void spinFrame ()
{
	QCPP_VM ();
	const Ent rec (E (Ent (pg.open))->weaponinst);
	const bool done = E (rec)->wi_rv_spin == 0.0f && E (rec)->wi_rv_ofs == 0.0f;
	if (!done && pg.frames < spinFrames)
		return;
	Con_Printf ("propguns: spin: run down after %d frames: spin %.0f, turn %.1f, its chambers turned %g -> %g\n",
	            pg.frames,
	            E (rec)->wi_rv_spin,
	            E (rec)->wi_rv_ofs,
	            pg.at0,
	            E (rec)->wi_rv_at);
	check (done && E (rec)->wi_rv_at != pg.at0, "spin: the lying revolver's cylinder turns and runs down where it lies");
	finish ();
}
} // namespace

namespace qc
{
void VR_PropGunsTest_Start ()
{
	pg = PropGunsTest {};
	pg.started = game::glob<QG_VIEW> ().time;
	pg.step = Step::Waiting;
}

void VR_PropGunsTest_Frame ()
{
	if (pg.step == Step::Idle)
		return;
	QCPP_VM ();
	if (pg.step == Step::Waiting)
	{
		if (svs.maxclients >= 1 && svs.clients[0].active && svs.clients[0].spawned)
		{
			const game::SelfScope scope (Ent (EDICT_TO_PROG (EDICT_NUM (1))));
			begin ();
		}
		else if (G->time > pg.started + giveUp)
		{
			pg = PropGunsTest {};
			Con_Printf ("propguns: 0 passed, 1 failed (timed out: no player in the game)\n");
		}
		return;
	}
	const game::SelfScope scope (Ent (pg.player));
	pg.frames++;
	if (G->time > pg.started + giveUp)
	{
		check (false, "timed out");
		finish ();
	}
	else if (pg.step == Step::Settle)
		settleFrame ();
	else if (pg.step == Step::Spin)
		spinFrame ();
}
} // namespace qc

#endif // QVR_TESTS
