// vr_wpnany_test.cpp -- vr_systems_test 43 (any open floor ahead: wpnany, his VR notes vrtesthall_2026-12-03_01-10-30
// and 01-20-29; docs/vr-port/WEAPON_STATE.md).
//   - a nailgun lying on the floor (a thrown weapon, its own record, its magazine in): the main hand at its magazine's
//     box (its model's as it lies: weapondrawnpose 65) still: nothing; striking it faster than vr_reload_bump_speed: its
//     magazine is knocked out (the gun's flags lose it, its record's clip goes with the magazine, which lies about);
//   - that gun, its magazine out: a nailgun magazine at its well (his main hand's, the gun lying) is seated in it (its
//     flags, its record's clip; reloadFreeSeat: the in-hand code with the gun on his other hand for the call);
//   - a loose bayonet's material is metal (its impacts' sounds, vr_physsound.cpp);
//   - a live round thrown at the pouch (rising, not falling: thrown at it), ejected by him: it goes back into the pouch;
//   - a bloody dagger (his main hand's, blood spattered on it): its blood drawn on it in the hand (vr_test_handblood),
//     mounted as a bayonet on the nailgun in his other hand (vr_test_attachblood) and taken off again (the hand's);
//   - a loose bayonet thrown point first: at the floor (45 degrees down) it sticks, level; at a grunt's chest it embeds
//     in him and hurts him less than the dagger thrown the same way (its props.txt throw_dmg; the dagger's vr_dagger_damage), and is
//     pulled out; at a wall ahead it sticks.
// Runs over frames (VR_WpnAnyTest_Frame, from VR_SysTest_Frame) and ends on its verdict line "wpnany: N passed,
// M failed"; a step's give-up after giveUp seconds of game time is a FAIL "timed out".
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "game_consts.h"
#include "game_texts.h"
#include "decls/vr.h"
#include "decls/vr_carry.h"
#include "decls/vr_embed.h"
#include "decls/vr_reload.h"
#include "decls/vr_util.h"
#include "decls/vr_wpnholster.h"
#include "gview/vr_wpnany_test.h"
#include "game_fields.h"
#include "game_ent.h"
#include "common.h"
#include "console.h"
#include "cvar.h"
#include "cmd.h"
#include "../vr/vr_physsound.hpp"


#ifdef QVR_TESTS

namespace qc
{
void reloadFreeHitFrame (float xHand); // (vr_reload.cpp: a gun not in his hands knocked by a hit)
float reloadFreeSeat (float xHand, game::Ent r); // (vr_reload.cpp: a magazine at the well of a gun not in his hands)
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
constexpr float widSword = 13.0f; // QC WID_SWORD (the dagger: with its flags, VR_DG_Flags)
constexpr int viewFrames = 144; // frames the view may take to draw the blood
constexpr int giveFrames = 18; // frames a weapon given takes to reach his client's hand
constexpr int stickFrames = 144; // frames a throw may take to stick
constexpr int settleFrames = 36; // frames a spawned grunt takes to settle (his start's think: on the floor)
constexpr float gruntHealth = 1000.0f; // (not killed by the throws: their damage read off his health)

enum class Step
{
	Idle,
	Waiting, // asked: until your client is in the game
	Land, // the nailgun dropped: until it lies still
	Pouch, // the round thrown at the pouch: until it is in
	BloodGive, // the dagger given: counted frames for his client to draw it in his hand
	BloodHand, // blood spattered on the dagger in his main hand: until the view draws it there
	BloodMount, // the dagger mounted on the gun in his other hand: until the view draws its blood on the bayonet
	BloodBack, // taken off again: until the view draws it in the hand
	BayFloor, // the bayonet thrown at the floor: until it sticks
	GruntSettle, // a grunt spawned ahead: counted frames for him to settle
	BayGrunt, // the bayonet thrown at a grunt: until it sticks
	BayPull, // tugged by his hand: until it comes out
	DagGrunt, // the dagger thrown at the grunt: until it sticks
	BayWall, // the bayonet thrown at a wall: until it sticks
	BayStay, // stuck in the wall: counted frames, it stays
};

// the run (not saved: a test's own)
struct WpnAnyTest
{
	Step step = Step::Idle;
	float started = 0.0f, stepStart = 0.0f;
	int player = 0, gun = 0, round = 0, frames = 0, still = 0;
	float flags0 = 0.0f, shells0 = 0.0f;
	float dagger = 0.0f; // the dagger's record id (wi_uid)
	int thrown = 0, grunt = 0; // the bayonet (or dagger) in the air; the grunt
	float h0 = 0.0f, bayLoss = 0.0f; // the grunt's health before a throw; what the bayonet's took
	float bayDmg = 0.0f, dagDmg = 0.0f; // the bayonet's and the dagger's throws' damage (VR_Thrown_Damage)
	glm::vec3 chest {0.0f}, go {0.0f};
};
WpnAnyTest wa;

void check (bool ok, const char* what)
{
	qc::VR_Test_Check (ok ? 1.0f : 0.0f, Str::engine (what));
}

void finish ()
{
	QCPP_VM ();
	const int left[] {wa.gun, wa.thrown, wa.grunt};
	for (const int e : left)
		if (e && !Ent (e).ed ()->free)
			bi::remove (Ent (e));
	G->vr_et_flags = 0.0f;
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
	const Str cls (QS (qk::VR_RELOAD_MAGCLASS).id ());
	for (Ent m = bi::find (G->world, fldClassname, cls); m != G->world; m = bi::find (m, fldClassname, cls))
		n += qbi::vlen (E (m)->origin - at) <= r;
	return n;
}

// a gun not in his hands, its magazine out (wa.gun, lying): a nailgun magazine at its well is seated in it by the one
// path (reloadFreeSeat: the in-hand code, the gun on his other hand for the call)
void seatCheck ()
{
	QCPP_VM ();
	const Ent w (wa.gun);
	const Ent rec (E (w)->weaponinst);
	glm::vec3 box[4];
	for (int i = 0; i < 4; i++)
		box[i] = bi::weapondrawnpose (w, (float)i, 65.0f);
	const glm::vec3 well = box[0] + box[1];
	const Ent m = qc::VR_Reload_MakeRound (widNailgun, qc::WeaponIdToAmmoId (widNailgun, 0.0f), 20.0f, well, glm::vec3 (0.0f));
	bi::setorigin (m, E (m)->origin + (well - qc::VR_Reload_MagRef (m)));
	m.set (&qfields::vr_ammo_fresh, 0.0f);
	const float seated = qc::reloadFreeSeat (handMain, m);
	Con_Printf ("wpnany: a magazine at the lying gun's well: seated %g, flags %d, clip %g\n",
	            seated,
	            (int)E (w)->weaponflags,
	            E (rec)->wi_clip);
	check (seated != 0.0f && !((int)E (w)->weaponflags & noMag) && E (rec)->wi_clip == 20.0f,
	       "a magazine brought to a lying gun's well (its own out): seated in it (its flags, its record's clip)");
	if (seated == 0.0f && !m.ed ()->free)
		bi::remove (m);
}

// a loose bayonet thrown by him from `xFrom` along `xGo` (its up `xUp`), point first: its tip (+x in its model) along it
Ent throwBayonet (const glm::vec3& xFrom, const glm::vec3& xGo, const glm::vec3& xUp)
{
	QCPP_VM ();
	const Ent p (wa.player);
	const Ent b = bi::spawn ();
	const Ent was = G->self;
	G->self = b;
	qc::vr_bayonet (b);
	G->self = was;
	bi::setorigin (b, xFrom);
	glm::vec3 a = qc::VR_AxeStick_Angles (xGo, xUp);
	a.x = -a.x; // (a prop's angles as drawn: an alias model's pitch is Quake's other way round)
	b.set (&qfields::angles, a);
	b.set (&qfields::carry_player, p);
	qc::VR_Carry_Loose (b);
	b.set (&qfields::vr_spin, glm::vec3 (0.0f));
	b.set (&qfields::throwdmgspeed, 700.0f * qc::VRMetersToUnits () / 120.0f); // (as VR_ET_ThrowSword's dagger)
	// (its speed: VR_ET_SPEED, the embed tests' throw, as the dagger's below)
	qc::VR_Carry_Throw (p, b, xGo * (qk::VR_ET_SPEED * qc::VRMetersToUnits ()));
	wa.thrown = b.ofs ();
	wa.frames = 0;
	wa.stepStart = G->time;
	return b;
}

void startFloor ()
{
	QCPP_VM ();
	const Ent p (wa.player);
	if (wa.gun && !Ent (wa.gun).ed ()->free) // (the lying nailgun: out of the throws' way)
		bi::remove (Ent (wa.gun));
	wa.gun = 0;
	bi::makevectors (glm::vec3 (0.0f, p->v_angle.y, 0.0f));
	const glm::vec3 f = G->v_forward, up (0.0f, 0.0f, 1.0f);
	// (from past his hands: their spheres push props)
	throwBayonet (p->origin + up * 16.0f + f * 64.0f, qbi::normalize (f - up), qbi::normalize (f + up));
	wa.step = Step::BayFloor;
}

void startGrunt ()
{
	QCPP_VM ();
	const Ent m = qc::VR_ET_Grunt (128.0f);
	wa.grunt = m.ofs ();
	m.set (&qfields::health, gruntHealth);
	wa.frames = 0;
	wa.stepStart = G->time;
	wa.step = Step::GruntSettle;
}

// the grunt settled (his start's think: on the floor): the bayonet thrown at his chest
void gruntSettleFrame ()
{
	QCPP_VM ();
	if (++wa.frames < settleFrames)
		return;
	const Ent p (wa.player);
	const Ent m (wa.grunt);
	m.set (&qfields::health, gruntHealth);
	wa.h0 = gruntHealth;
	wa.chest = qc::VR_ET_Chest (m);
	glm::vec3 go = wa.chest - (p->origin + glm::vec3 (0.0f, 0.0f, 22.0f));
	go.z = 0.0f;
	wa.go = qbi::normalize (go);
	const Ent b = throwBayonet (wa.chest - wa.go * 48.0f, wa.go, glm::vec3 (0.0f, 0.0f, 1.0f));
	wa.bayDmg = qc::VR_Thrown_Damage (b, qbi::vlen (E (b)->velocity));
	wa.step = Step::BayGrunt;
}

void startWall ()
{
	QCPP_VM ();
	const Ent p (wa.player);
	const glm::vec3 eye = p->origin + glm::vec3 (0.0f, 0.0f, 22.0f);
	// the nearest upright wall of the level round him (not a door or a gate: a brush entity's own faces) on the four
	// sides, 80 to 1000 units off
	glm::vec3 at (0.0f), n (0.0f);
	float best = 1001.0f;
	for (int k = 0; k < 4; k++)
	{
		bi::makevectors (glm::vec3 (0.0f, p->v_angle.y + 90.0f * (float)k, 0.0f));
		bi::traceline (eye, eye + G->v_forward * 1000.0f, 1.0f, p);
		const float d = 1000.0f * G->trace_fraction;
		if (G->trace_fraction < 1.0f && G->trace_ent == G->world && qbi::fabs (G->trace_plane_normal.z) < 0.1f &&
		    d > 80.0f && d < best)
		{
			best = d;
			at = G->trace_endpos;
			n = G->trace_plane_normal;
		}
	}
	Con_Printf ("wpnany: a wall %.0f units off\n", best);
	if (best > 1000.0f)
	{
		check (false, "a wall of the level round him (to throw the bayonet at)");
		finish ();
		return;
	}
	throwBayonet (at + n * 40.0f, -n, glm::vec3 (0.0f, 0.0f, 1.0f));
	wa.step = Step::BayWall;
}

// the dagger thrown at the grunt as the bayonet was (the bayonet, out of him, gone)
void throwDagger ()
{
	QCPP_VM ();
	const Ent b (wa.thrown);
	if (!b.ed ()->free)
		bi::remove (b);
	const Ent m (wa.grunt);
	m.set (&qfields::health, gruntHealth);
	wa.h0 = gruntHealth;
	G->vr_et_flags = qc::VR_DG_Flags ();
	const Ent d = qc::VR_ET_ThrowSword (Ent (wa.player), widSword, wa.chest - wa.go * 48.0f, wa.go, wa.go, 1.0f);
	G->vr_et_flags = 0.0f;
	wa.dagDmg = qc::VR_Thrown_Damage (d, qbi::vlen (E (d)->velocity));
	wa.thrown = d.ofs ();
	wa.frames = 0;
	wa.stepStart = G->time;
	wa.step = Step::DagGrunt;
}

// a throw in the air (wa.thrown): until it sticks (stickFrames: not stuck)
void stickFrame ()
{
	QCPP_VM ();
	const Ent b (wa.thrown);
	const bool gone = b.ed ()->free;
	const float kind = gone ? 0.0f : E (b)->vr_stick_kind; // (-1: it came out, never to stick; vr_axestick.cpp)
	const bool stuck = !gone && qc::VR_AxeStick_IsStuck (b) != 0.0f;
	if (wa.step == Step::BayStay) // (stuck in the wall: counted frames of its stuck think, vr_axestick.cpp serverFrame)
	{
		if (stuck && ++wa.frames < settleFrames)
			return;
		check (stuck, "it stays in the wall (its stuck think, a prop's as a thrown weapon's, lets it be)");
		finish ();
		return;
	}
	if (wa.step == Step::BayPull) // (tugged: until it comes out)
	{
		if (stuck && ++wa.frames < stickFrames)
			return;
		Con_Printf ("wpnany: the bayonet tugged by his hand: out after %d frames\n", wa.frames);
		check (!gone && !stuck, "tugged by his hand: pulled out of him (the dagger's way out)");
		throwDagger ();
		return;
	}
	if (kind == 0.0f && !gone && ++wa.frames < stickFrames)
		return;
	const Ent m (wa.grunt);
	if (wa.step == Step::BayFloor)
	{
		Con_Printf ("wpnany: the bayonet thrown at the floor: stuck %d (kind %g)\n", stuck, kind);
		check (stuck, "a loose bayonet thrown point first at the floor sticks in it");
		startGrunt ();
	}
	else if (wa.step == Step::BayGrunt)
	{
		const bool in = stuck && qc::VR_AxeStick_InMonster (b) != 0.0f;
		wa.bayLoss = wa.h0 - E (m)->health;
		Con_Printf ("wpnany: the bayonet thrown at a grunt: stuck %d, in him %d, his health -%g\n", stuck, in, wa.bayLoss);
		check (in, "a loose bayonet thrown point first at a grunt embeds in him");
		check (wa.bayLoss > 0.0f, "it hurts him");
		if (in)
		{
			qc::VR_AxeStick_Tug (b, Ent (wa.player), handMain); // (his hand's pull: the dagger's way out)
			wa.frames = 0;
			wa.stepStart = G->time;
			wa.step = Step::BayPull;
			return;
		}
		throwDagger ();
		return;
	}
	else if (wa.step == Step::DagGrunt)
	{
		const float dagLoss = wa.h0 - E (m)->health;
		Con_Printf (
		    "wpnany: the dagger thrown the same way: his health -%g (the bayonet's -%g); their throws' damage %.1f, the "
		    "bayonet's %.1f\n",
		    dagLoss,
		    wa.bayLoss,
		    wa.dagDmg,
		    wa.bayDmg);
		check (wa.bayDmg > 0.0f && wa.bayDmg < wa.dagDmg,
		       "the loose bayonet's throw hurts less than the dagger's thrown the same way (VR_Thrown_Damage)");
		bi::remove (m);
		wa.grunt = 0;
		startWall ();
	}
	else
	{
		Con_Printf ("wpnany: the bayonet thrown at the wall: stuck %d (kind %g)\n", stuck, kind);
		check (stuck, "a loose bayonet thrown point first at a wall sticks in it");
		if (!stuck)
		{
			finish ();
			return;
		}
		wa.frames = 0;
		wa.stepStart = G->time;
		wa.step = Step::BayStay;
		return;
	}
	if (!gone && !b.ed ()->free)
		bi::remove (b);
}

// blood on the dagger in his main hand, mounted as a bayonet, taken off again: the view's (vr_wounds.cpp gearFrame)
void bloodFrame ()
{
	QCPP_VM ();
	const Ent p (wa.player);
	const float inHand = Cvar_VariableValue ("vr_test_handblood");
	const float onGun = Cvar_VariableValue ("vr_test_attachblood");
	if (wa.step == Step::BloodGive)
	{
		if (++wa.frames < giveFrames)
			return;
		if (Cvar_VariableValue ("vr_test_handblood") < 0.0f)
		{
			// (the mock's view draws no weapon in his hand: nothing to see the blood on; the next case)
			Con_Printf ("wpnany: SKIP the dagger's blood: the view draws no weapon in his main hand\n");
			startFloor ();
			return;
		}
		Cbuf_AddText ("vr_gore_spatter_test prop\n"); // (a blow's blood on what his main hand holds)
		wa.frames = 0;
		wa.stepStart = G->time;
		wa.step = Step::BloodHand;
		return;
	}
	const bool seen = wa.step == Step::BloodMount ? onGun == wa.dagger : inHand == wa.dagger;
	if (!seen && ++wa.frames < viewFrames)
		return;
	wa.frames = 0;
	wa.stepStart = G->time;
	if (wa.step == Step::BloodHand)
	{
		Con_Printf ("wpnany: the dagger #%g spattered: blood drawn on #%g in the hand\n", wa.dagger, inHand);
		check (seen, "a dagger spattered with blood in the hand: its blood drawn on it");
		qc::VR_Attach_PutDagger (p, 0.0f, handMain); // (on the nailgun in his other hand)
		wa.step = Step::BloodMount;
	}
	else if (wa.step == Step::BloodMount)
	{
		Con_Printf ("wpnany: mounted as a bayonet: blood drawn on the attachment #%g\n", onGun);
		check (seen, "the bloody dagger mounted as a bayonet: its blood drawn on the bayonet (vr_test_attachblood)");
		qc::VR_Attach_TakeOff (p, handMain, 0.0f);
		wa.step = Step::BloodBack;
	}
	else
	{
		Con_Printf ("wpnany: taken off again: blood drawn on #%g in the hand\n", inHand);
		check (seen, "taken off again: its blood drawn on it in the hand");
		startFloor ();
	}
}

void startBlood ()
{
	QCPP_VM ();
	const Ent p (wa.player);
	qc::VRSetEntWeapon (p, 0.0f, widNailgun); // (the off hand's gun: the dagger mounted on it)
	qc::VRSetEntWeaponFlags (p, 0.0f, 0.0f);
	qc::VRSetEntWeaponInst (p, 0.0f, qc::WeaponInst_New (0.0f));
	qc::VR_EH_Give (p, widSword, qc::VR_DG_Flags ());
	wa.dagger = E (qc::VRGetEntWeaponInst (p, handMain))->wi_uid;
	wa.frames = 0;
	wa.stepStart = G->time;
	wa.step = Step::BloodGive;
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
	const bool gone = Ent (wa.round).ed ()->free || E (wa.round)->classname.id () != QS (qk::VR_RELOAD_CLASS).id ();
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
	startBlood ();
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
	if ((int)E (w)->weaponflags & noMag)
		seatCheck ();
	const Ent b = bi::spawn ();
	const Ent was = G->self;
	G->self = b;
	qc::vr_bayonet (b);
	G->self = was;
	const auto metal = qvr::physsound::materialOf (b.ed (), sv.models[(int)b.ed ()->v.modelindex]);
	check (metal == qvr::physsound::Material::Metal, "a loose bayonet's impacts sound as metal (its material)");
	bi::remove (b);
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
	else if (wa.step == Step::BloodGive || wa.step == Step::BloodHand || wa.step == Step::BloodMount ||
	         wa.step == Step::BloodBack)
		bloodFrame ();
	else if (wa.step == Step::GruntSettle)
		gruntSettleFrame ();
	else
		stickFrame ();
	G->self = was;
}
} // namespace qc
#endif // QVR_TESTS
