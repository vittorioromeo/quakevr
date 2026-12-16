// vr_mpwpnhands_test.cpp -- vr_systems_test 47 (mpwpnhands, his words 2026-12-03: "weapons held by one player in their
// hands could also be interacted from another player"; vr_mpwpnhands.h). A local multiplayer game with a bot (run it as
// `vr_scenario slots 4; coop 1; map vrtesthall`, then this: it adds the bot, impulse 100). A is you (the gun in your
// main hand, your client's look of it checked), B the bot whose main hand is put where each case needs it and run
// through the real per-hand frames (VR_Reload_MagFrame, VR_Reload_HeldFrame, VR_Attach_Frame) with self = B. Each
// case with vr_mp_weapon_hands 0 first (blocked: nothing changes), then 1 (works):
//   - pull: B's empty hand grips A's nailgun's magazine and pulls it out: A's gun loses it (flags, clip), B holds it;
//   - reload: that magazine brought to A's well: seated (A's clip back);
//   - punch: B's empty hand strikes A's magazine fast: knocked out;
//   - swap: B's hand holding another magazine (15 rounds) strikes A's: knocked out, then B's seated (A's clip 15);
//   - shells: a shell in B's hand at A's empty shotgun's port: loaded (A's clip 1);
//   - bayonet: a loose bayonet in B's hand at A's shotgun's muzzle: on A's gun (its record); B's empty hand with B/Y and
//     the grip there: taken off into his hand;
//   - holster (vr_mp_holster_steal): B's hand striking A's holster: nothing; B's empty hand closing at it: A's gun
//     (its record, 17 rounds) taken into B's hand, A's holster empty.
// After each case that changes A's gun, A's client's own look of it (view::ownGunLook: his stats) is awaited.
// Ends on its verdict line "mpwpnhands: N passed, M failed"; a step's give-up after giveUp seconds is a FAIL "timed out".
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "decls/vr.h"
#include "decls/vr_carry.h"
#include "decls/vr_embed.h"
#include "decls/vr_reload.h"
#include "decls/vr_util.h"
#include "decls/vr_wpnholster.h"
#include "decls/weapons.h"
#include "gview/vr_mpwpnhands_test.h"
#include "game_fields.h"
#include <cmath>
#include "game_ent.h"
#include "vr_mpwpnhands.h"
#include "common.h"
#include "console.h"
#include "cvar.h"
#include "cmd.h"
#ifdef QVR_TESTS
	#include "../vr/vr_move.hpp"
	#include "../vr/vr_view_probes.hpp"

namespace
{
using game::Ent;
using game::Str;
namespace bi = game::bi;

constexpr float giveUp = 10.0f; // s of game time a step may take
constexpr float handMain = 1.0f; // QC cVR_MainHand
constexpr float handOff = 0.0f;
constexpr float widShotgun = 4.0f;
constexpr float widNailgun = 6.0f;
constexpr int noMag = 16; // QC QVR_WPNFLAG_NOMAG
constexpr float widSsg = 5.0f;
constexpr int ssgOpen = 32; // QC QVR_WPNFLAG: the super shotgun broken open
constexpr int lookFrames = 72; // frames A's client may take to show his gun's new state
constexpr int botFrames = 36; // frames the bot takes to come in

enum class Step
{
	Idle,
	Waiting, // until your client is in the game
	Bot, // the bot asked for: until it is in
	Case, // a case's server part, frame by frame
	Look, // until A's client shows his gun as the server has it
};

// the run (not saved: a test's own)
struct MpwpnTest
{
	Step step = Step::Idle;
	float started = 0.0f, stepStart = 0.0f;
	int a = 0, b = 0, kase = 0, phase = 0, frames = 0;
	int mag = 0; // the magazine B pulled (reloaded with)
	float ishuman0 = 0.0f, flagsA0 = 0.0f;
	int lookFlags = 0, lookClip = 0; // what A's client should show (flags & noMag; clip)
};
MpwpnTest mt;

void check (bool ok, const char* what)
{
	qc::VR_Test_Check (ok ? 1.0f : 0.0f, Str::engine (what));
}

void setOn (float v)
{
	Cvar_SetValue ("vr_mp_weapon_hands", v);
}

Ent recOf (Ent p, float hand)
{
	return qc::VRGetEntWeaponInst (p, hand);
}

float flagsOf (Ent p)
{
	QCPP_VM ();
	return E (p)->weaponflags;
}

// A's main hand with weapon `wid` (its magazine in, `clip` rounds), still before him; its magazine box, well, muzzle
// as his client would send them (the headless mock draws no hand weapon: none sent).
void armA (float wid, float clip)
{
	QCPP_VM ();
	const Ent a (mt.a);
	qc::VRGiveEntWeapon (a, handMain, wid, 0.0f, clip);
	qc::VR_Scene_HoldGiven (a, handMain);
	a.set (&qfields::weaponflags, (float)((int)E (a)->weaponflags & ~noMag));
	Ent (recOf (a, handMain)).set (&qfields::wi_clip, clip);
	qc::VR_Reload_AmmoChanged (a);
}

void placeA ()
{
	QCPP_VM ();
	const Ent a (mt.a);
	bi::makevectors (glm::vec3 (0.0f, E (a)->v_angle.y, 0.0f));
	const glm::vec3 hand = E (a)->origin + G->v_forward * 24.0f + glm::vec3 (0.0f, 0.0f, 8.0f);
	a.set (&qfields::handpos, hand);
	a.set (&qfields::handrot, glm::vec3 (0.0f, E (a)->v_angle.y, 0.0f));
	a.set (&qfields::handvel, glm::vec3 (0.0f));
	a.set (&qfields::muzzlepos, hand + G->v_forward * 20.0f);
	a.set (&qfields::magboxpos, hand + G->v_forward * 6.0f - glm::vec3 (0.0f, 0.0f, 5.0f));
	a.set (&qfields::magboxx, glm::vec3 (0.0f, 0.0f, 3.0f)); // (its well above it, in the gun)
	a.set (&qfields::magboxy, G->v_forward * 1.5f);
	a.set (&qfields::magboxz, G->v_right * 0.75f);
	a.set (&qfields::loadportpos, hand + G->v_forward * 6.0f - glm::vec3 (0.0f, 0.0f, 2.0f));
}

glm::vec3 boxMid ()
{
	QCPP_VM ();
	return E (Ent (mt.a))->magboxpos;
}

// B's main hand at `at` moving `vel` (m/s); `grab` a grip begun now (else held a while, or `grip` 0 open)
void handB (const glm::vec3& at, const glm::vec3& vel, bool grip, bool grabNow, bool secondary = false)
{
	QCPP_VM ();
	const Ent b (mt.b);
	b.set (&qfields::handpos, at);
	b.set (&qfields::handvel, vel);
	b.set (&qfields::handrot, E (Ent (mt.a))->handrot);
	int bits = (int)E (b)->vrbits0 & ~((int)G->FL_CLIENT_ | (int)G->QVR_VRBITS0_MAINHAND_SECONDARY_);
	if (grip)
		bits |= (int)G->FL_CLIENT_;
	if (secondary)
		bits |= (int)G->QVR_VRBITS0_MAINHAND_SECONDARY_;
	b.set (&qfields::vrbits0, (float)bits);
	if (grabNow)
	{
		b.set (&qfields::mainhand_lastgrabtime, G->time);
		b.set (&qfields::mainhand_lastreleasetime, G->time - 1.0f);
	}
	else if (!grip)
	{
		b.set (&qfields::mainhand_lastgrabtime, G->time - 2.0f); // (open a while: no grip begun lately)
		b.set (&qfields::mainhand_lastreleasetime, G->time - 1.0f);
	}
}

// B's per-hand frames with self = B (as a player's frame runs them), as a human player
void asB (void (*xFn) ())
{
	QCPP_VM ();
	const Ent b (mt.b);
	const Ent was = G->self;
	G->self = b;
	b.set (&qfields::ishuman, G->TRUE_);
	placeA ();
	xFn ();
	b.set (&qfields::ishuman, mt.ishuman0);
	G->self = was;
}

void magFrameB ()
{
	qc::VR_Reload_MagFrame (handMain);
}

Ent heldB ()
{
	return qc::VR_Carry_Held (Ent (mt.b), handMain);
}

void emptyB ()
{
	QCPP_VM ();
	const Ent b (mt.b);
	const Ent h = heldB ();
	if (h != G->world)
	{
		qc::VR_Carry_Forget (h);
		bi::remove (h);
	}
	qc::VRGiveEntWeapon (b, handMain, 0.0f, 0.0f, 0.0f);
	qc::VRGiveEntWeapon (b, handOff, 0.0f, 0.0f, 0.0f);
	b.set (&qfields::vr_mag_pull, 0.0f);
}

// a nailgun magazine of `n` rounds in B's main hand
Ent magInB (float n)
{
	QCPP_VM ();
	const Ent m = qc::VR_Reload_MakeRound (widNailgun,
	                                       qc::WeaponIdToAmmoId (widNailgun, 0.0f),
	                                       n,
	                                       E (Ent (mt.b))->origin,
	                                       glm::vec3 (0.0f));
	qc::VR_Carry_Start (Ent (mt.b), handMain, m);
	return m;
}

// `r` (B's) brought to A's well and tried there by B's held frame
float seatB (Ent r)
{
	QCPP_VM ();
	placeA ();
	const glm::vec3 well = E (Ent (mt.a))->loadportpos;
	const glm::vec3 ref = E (r)->vr_ammo_wid ? qc::VR_Reload_MagRef (r) : E (r)->origin;
	bi::setorigin (r, E (r)->origin + (well - ref));
	r.set (&qfields::vr_ammo_fresh, 0.0f);
	const Ent b (mt.b);
	const Ent was = G->self;
	G->self = b;
	b.set (&qfields::ishuman, G->TRUE_);
	const float gone = qc::VR_Reload_HeldFrame (handMain, r);
	b.set (&qfields::ishuman, mt.ishuman0);
	G->self = was;
	return gone;
}

void awaitLook (int flags, int clip)
{
	mt.lookFlags = flags;
	mt.lookClip = clip;
	mt.frames = 0;
	mt.step = Step::Look;
	mt.stepStart = 0.0f;
}

void nextCase ()
{
	mt.kase++;
	mt.phase = 0;
	mt.step = Step::Case;
}

void finish ()
{
	QCPP_VM ();
	setOn (1.0f);
	Cvar_SetValue ("vr_mp_holster_steal", 1.0f);
	if (mt.b)
	{
		emptyB ();
		Ent (mt.b).set (&qfields::ishuman, mt.ishuman0);
	}
	if (mt.a)
		Ent (mt.a).set (&qfields::flags, mt.flagsA0);
	mt = MpwpnTest {};
	qc::VR_Test_Verdict ();
}

void casePull ()
{
	QCPP_VM ();
	const Ent a (mt.a);
	const Ent b (mt.b);
	// (grip and pull in one frame: between frames the bot's own frame would see its hand as the bot code puts it)
	emptyB ();
	armA (widNailgun, 20.0f);
	setOn (0.0f);
	placeA ();
	handB (boxMid (), glm::vec3 (0.0f), true, true);
	asB (magFrameB);
	check (!((int)E (b)->vr_mag_pull & 2), "off: B's hand closing on A's magazine does not grip it");
	setOn (1.0f);
	handB (boxMid (), glm::vec3 (0.0f), true, true);
	asB (magFrameB);
	check ((int)E (b)->vr_mag_pull & 2, "on: B's hand closing on A's magazine grips it");
	handB (boxMid () - glm::vec3 (0.0f, 0.0f, 14.0f), glm::vec3 (0.0f, 0.0f, -3.0f), true, false);
	asB (magFrameB);
	const Ent m = heldB ();
	Con_Printf ("mpwpnhands: pulled: A's flags %d, clip %g; B holds %d (a round %g)\n",
	            (int)flagsOf (a),
	            E (recOf (a, handMain))->wi_clip,
	            m.ofs (),
	            m != G->world ? qc::VR_Reload_IsRound (m) : 0.0f);
	check (((int)flagsOf (a) & noMag) && E (recOf (a, handMain))->wi_clip == 0.0f,
	       "on: B pulls A's magazine out (A's gun without it, its record's clip 0)");
	check (m != G->world && qc::VR_Reload_IsRound (m) != 0.0f, "on: the magazine pulled is in B's hand");
	mt.mag = m.ofs ();
	awaitLook (noMag, 0);
}

void caseReload ()
{
	QCPP_VM ();
	const Ent a (mt.a);
	const Ent m (mt.mag);
	if (!mt.mag || m.ed ()->free)
	{
		check (false, "reload: B has the pulled magazine");
		nextCase ();
		return;
	}
	setOn (0.0f);
	const float off = seatB (m);
	check (off == 0.0f && ((int)flagsOf (a) & noMag), "off: B's magazine at A's well is not seated");
	setOn (1.0f);
	const float gone = seatB (m);
	Con_Printf ("mpwpnhands: reload: seated %g, A's flags %d, clip %g\n",
	            gone,
	            (int)flagsOf (a),
	            E (recOf (a, handMain))->wi_clip);
	check (gone != 0.0f && !((int)flagsOf (a) & noMag) && E (recOf (a, handMain))->wi_clip == 20.0f,
	       "on: B's magazine at A's well seats in A's gun (A's clip 20 again)");
	mt.mag = 0;
	awaitLook (0, 20);
}

void casePunch ()
{
	QCPP_VM ();
	const Ent a (mt.a);
	emptyB ();
	armA (widNailgun, 20.0f);
	const float bump = Cvar_VariableValue ("vr_reload_bump_speed");
	setOn (0.0f);
	placeA ();
	handB (boxMid (), glm::vec3 (0.0f, 0.0f, -(bump + 1.0f)), false, false);
	asB (magFrameB);
	check (!((int)flagsOf (a) & noMag), "off: B's punch on A's magazine leaves it in");
	setOn (1.0f);
	asB (magFrameB);
	check (((int)flagsOf (a) & noMag) && E (recOf (a, handMain))->wi_clip == 0.0f,
	       "on: B's punch on A's magazine knocks it out");
	awaitLook (noMag, 0);
}

void caseSwap ()
{
	QCPP_VM ();
	const Ent a (mt.a);
	emptyB ();
	armA (widNailgun, 20.0f);
	const Ent m = magInB (15.0f);
	const float bump = Cvar_VariableValue ("vr_reload_bump_speed");
	setOn (0.0f);
	placeA ();
	handB (boxMid (), glm::vec3 (0.0f, 0.0f, -(bump + 1.0f)), true, false);
	bi::setorigin (m, boxMid ());
	asB (magFrameB);
	check (!((int)flagsOf (a) & noMag), "off: B's magazine struck on A's leaves A's in");
	setOn (1.0f);
	bi::setorigin (m, boxMid ());
	asB (magFrameB);
	check (((int)flagsOf (a) & noMag) != 0, "on: B's magazine struck on A's knocks A's out");
	const float gone = seatB (m);
	Con_Printf ("mpwpnhands: swap: seated %g, A's flags %d, clip %g\n", gone, (int)flagsOf (a), E (recOf (a, handMain))->wi_clip);
	check (gone != 0.0f && !((int)flagsOf (a) & noMag) && E (recOf (a, handMain))->wi_clip == 15.0f,
	       "on: then B's magazine seats in A's gun (A's clip 15: B's)");
	awaitLook (0, 15);
}

void caseShells ()
{
	QCPP_VM ();
	const Ent a (mt.a);
	emptyB ();
	armA (widShotgun, 0.0f);
	const Ent s = qc::VR_Reload_MakeRound (widShotgun,
	                                       qc::WeaponIdToAmmoId (widShotgun, 0.0f),
	                                       1.0f,
	                                       E (Ent (mt.b))->origin,
	                                       glm::vec3 (0.0f));
	qc::VR_Carry_Start (Ent (mt.b), handMain, s);
	setOn (0.0f);
	const float off = seatB (s);
	check (off == 0.0f && E (recOf (a, handMain))->wi_clip == 0.0f,
	       "off: a shell in B's hand at A's shotgun's port stays out");
	setOn (1.0f);
	const float gone = seatB (s);
	Con_Printf ("mpwpnhands: shells: loaded %g, A's clip %g\n", gone, E (recOf (a, handMain))->wi_clip);
	check (E (recOf (a, handMain))->wi_clip == 1.0f, "on: a shell in B's hand at A's shotgun's port loads it (A's clip 1)");
	awaitLook (0, 1);
}

void attachB ()
{
	qc::VR_Attach_Frame (Ent (mt.b));
}

void caseBayonet ()
{
	QCPP_VM ();
	const Ent a (mt.a);
	const Ent b (mt.b);
	emptyB ();
	armA (widShotgun, 5.0f);
	placeA ();
	const Ent bay = bi::spawn ();
	{
		const Ent was = G->self;
		G->self = bay;
		qc::vr_bayonet (bay);
		G->self = was;
	}
	qc::VR_Carry_Start (b, handMain, bay);
	const glm::vec3 at = qc::VR_Attach_HandPoint (a, handMain, 1.0f, 1.0f);
	const glm::vec3 way = qc::VR_Attach_Way (a, handMain, 1.0f);
	glm::vec3 ang = bi::vectoangles (way);
	ang.x = -ang.x;
	handB (at, glm::vec3 (0.0f), true, false);
	bi::setorigin (bay, at);
	bay.set (&qfields::angles, ang);
	bay.set (&qfields::vr_att_fresh, 0.0f);
	setOn (0.0f);
	asB (attachB);
	check (E (recOf (a, handMain))->wi_attach == 0.0f, "off: a bayonet in B's hand at A's muzzle is not put on");
	setOn (1.0f);
	bi::setorigin (bay, at);
	bay.set (&qfields::angles, ang);
	asB (attachB);
	Con_Printf ("mpwpnhands: bayonet: A's attachment %g\n", E (recOf (a, handMain))->wi_attach);
	check (E (recOf (a, handMain))->wi_attach == 1.0f,
	       "on: a bayonet in B's hand at A's muzzle goes on A's gun (its record)");
	// taken off: B's empty hand there, the grip held and B/Y pressed
	if (!bay.ed ()->free)
	{
		qc::VR_Carry_Forget (bay);
		bi::remove (bay);
	}
	b.set (&qfields::vr_att_sec, 0.0f);
	b.set (&qfields::vr_att_grip, 0.0f);
	setOn (0.0f);
	handB (at, glm::vec3 (0.0f), true, false, true);
	asB (attachB);
	check (E (recOf (a, handMain))->wi_attach == 1.0f, "off: B's hand pulling at A's bayonet leaves it on");
	b.set (&qfields::vr_att_sec, 0.0f);
	b.set (&qfields::vr_att_grip, 0.0f);
	setOn (1.0f);
	asB (attachB);
	check (E (recOf (a, handMain))->wi_attach == 0.0f && qc::VR_Attach_PropKind (heldB ()) == 1.0f,
	       "on: B's hand pulling at A's bayonet takes it off into his hand");
	nextCase ();
}

void caseHolster ()
{
	QCPP_VM ();
	const Ent a (mt.a);
	const Ent b (mt.b);
	emptyB ();
	const float slot = 2.0f; // (a hip)
	const float hs = qc::VR_MagHolster_Hotspot (slot);
	const Ent rec = qc::WeaponInst_Ensure (a, G->world, widNailgun, 0.0f);
	Ent (rec).set (&qfields::wi_clip, 17.0f);
	qc::setHolsterWeapon (a, hs, widNailgun);
	qc::setHolsterWeaponFlags (a, hs, 0.0f);
	qc::setHolsterWeaponModel (a, hs, qc::WeaponIdToModel (widNailgun, 0.0f));
	qc::VRSetEntHolsterWeaponInst (a, hs, rec);
	const glm::vec3 at = qc::VR_MagHolster_Home (a, slot);
	const float bump = Cvar_VariableValue ("vr_reload_bump_speed");
	handB (at, glm::vec3 (0.0f, 0.0f, -(bump + 2.0f)), false, false);
	asB (magFrameB);
	check (qc::getHolsterWeapon (a, hs) == widNailgun && E (rec)->wi_clip == 17.0f,
	       "a punch through A's holster: nothing (holstered guns are not physical)");
	Cvar_SetValue ("vr_mp_holster_steal", 0.0f);
	handB (at, glm::vec3 (0.0f), true, true);
	qc::mpwpnHolsterFrame (b, handMain);
	check (qc::getHolsterWeapon (a, hs) == widNailgun && E (b)->weapon == 0.0f,
	       "off: B's hand closing at A's holster takes nothing");
	Cvar_SetValue ("vr_mp_holster_steal", 1.0f);
	handB (at, glm::vec3 (0.0f), true, true);
	qc::mpwpnHolsterFrame (b, handMain);
	Con_Printf ("mpwpnhands: holster: B's weapon %g (record clip %g), A's holster %g\n",
	            E (b)->weapon,
	            E (recOf (b, handMain))->wi_clip,
	            qc::getHolsterWeapon (a, hs));
	check (E (b)->weapon == widNailgun && recOf (b, handMain) == rec && E (rec)->wi_clip == 17.0f,
	       "on: B's hand closing at A's holster takes his nailgun (its record: 17 rounds)");
	check (qc::getHolsterWeapon (a, hs) == 0.0f && qc::VRGetEntHolsterWeaponInst (a, hs) == G->world,
	       "on: A's holster is empty");
	nextCase ();
}

// A's super shotgun broken open: B's hand striking its barrels from below shuts it (VR_Reload_SsgHit's rules)
void caseSsg ()
{
	QCPP_VM ();
	const Ent a (mt.a);
	emptyB ();
	armA (widSsg, 2.0f);
	a.set (&qfields::weaponflags, (float)((int)E (a)->weaponflags | ssgOpen));
	placeA ();
	const float ang = Cvar_VariableValue ("vr_reload_ssg_open_angle") / 57.2958f;
	bi::makevectors (E (a)->handrot);
	const glm::vec3 b0 = E (a)->loadportpos, m0 = E (a)->muzzlepos;
	const glm::vec3 dir = qbi::normalize (G->v_forward * std::cos (ang) - G->v_up * std::sin (ang));
	const glm::vec3 at = b0 + dir * (qbi::vlen (m0 - b0) * 0.8f);
	const float speed = Cvar_VariableValue ("vr_reload_ssg_hit_close_speed") + 1.0f;
	setOn (0.0f);
	handB (at, G->v_up * speed, false, false);
	asB (magFrameB);
	check (((int)flagsOf (a) & ssgOpen) != 0, "off: B's hit under A's open super shotgun's barrels leaves it open");
	setOn (1.0f);
	asB (magFrameB);
	Con_Printf ("mpwpnhands: super shotgun: A's flags %d\n", (int)flagsOf (a));
	check (!((int)flagsOf (a) & ssgOpen), "on: B's hit under A's open super shotgun's barrels shuts it");
	nextCase ();
}

// wpnany's leftover: a shell in A's own hand at the load port of a shotgun lying ahead loads it (reloadFreeRound:
// its port from its model as it lies, weapondrawnpose 66)
void caseLyingRound ()
{
	QCPP_VM ();
	const Ent a (mt.a);
	qc::VRGiveEntWeapon (a, handMain, 0.0f, 0.0f, 0.0f);
	bi::makevectors (glm::vec3 (0.0f, E (a)->v_angle.y, 0.0f));
	const Ent w = qc::VR_ET_ThrowSword (a, widShotgun, E (a)->origin + G->v_forward * 40.0f, glm::vec3 (0.0f), G->v_forward, 0.0f);
	if (w == G->world)
	{
		check (false, "a shotgun dropped ahead");
		nextCase ();
		return;
	}
	Ent (E (w)->weaponinst).set (&qfields::wi_clip, 0.0f);
	const glm::vec3 port = bi::weapondrawnpose (w, 0.0f, 66.0f);
	check (port != glm::vec3 (0.0f) && qbi::vlen (port - E (w)->origin) < 32.0f,
	       "a lying shotgun's load port from its model");
	const Ent s = qc::VR_Reload_MakeRound (0.0f, qc::WeaponIdToAmmoId (widShotgun, 0.0f), 1.0f, port, glm::vec3 (0.0f));
	qc::VR_Carry_Start (a, handOff, s);
	bi::setorigin (s, E (s)->origin + (port - qc::VR_Reload_RoundRef (s)));
	s.set (&qfields::vr_ammo_fresh, 0.0f);
	const Ent was = G->self;
	G->self = a;
	const float gone = qc::VR_Reload_HeldFrame (handOff, s);
	G->self = was;
	Con_Printf ("mpwpnhands: lying shotgun: loaded %g, its clip %g\n", gone, E (E (w)->weaponinst)->wi_clip);
	check (E (E (w)->weaponinst)->wi_clip == 1.0f,
	       "a shell brought to a lying shotgun's port loads it (its record's clip 1)");
	if (!s.ed ()->free && gone == 0.0f)
	{
		qc::VR_Carry_Forget (s);
		bi::remove (s);
	}
	bi::remove (w);
	nextCase ();
}

void caseFrame ()
{
	switch (mt.kase)
	{
		case 0:
			casePull ();
			break;
		case 1:
			caseReload ();
			break;
		case 2:
			casePunch ();
			break;
		case 3:
			caseSwap ();
			break;
		case 4:
			caseShells ();
			break;
		case 5:
			caseBayonet ();
			break;
		case 6:
			caseHolster ();
			break;
		case 7:
			caseSsg ();
			break;
		case 8:
			caseLyingRound ();
			break;
		default:
			finish ();
			break;
	}
}

void lookFrame ()
{
	#ifdef QVR_DEDICATED
	Con_Printf ("mpwpnhands: ownGunLook skipped on dedicated host (requires local viewer)\n");
	nextCase ();
	#else
	const qvr::VrGunLook l = qvr::viewprobes::ownGunLook (1);
	const bool ok = (l.flags & noMag) == mt.lookFlags && l.clip == mt.lookClip;
	if (!ok && ++mt.frames < lookFrames)
		return;
	Con_Printf ("mpwpnhands: A's client shows his gun: flags %d, clip %d (after %d frames)\n", l.flags, l.clip, mt.frames);
	check (ok, "A's client shows his gun as B left it (his stats: magazine, clip)");
	nextCase ();
	#endif
}

int findBot ()
{
	for (int i = 2; i <= svs.maxclients; i++)
	{
		const edict_t* e = EDICT_NUM (i);
		// (a bot: a player's entity on a client slot of its own, BotConnect's; not an active client)
		if (!e->free && ((int)e->v.flags & 8) && !ZA_STRCMP (PR_GetString (e->v.classname), "player")) // FL_CLIENT
			return EDICT_TO_PROG (EDICT_NUM (i));
	}
	return 0;
}
} // namespace

namespace qc
{
void VR_MpWpnHandsTest_Start ()
{
	mt = MpwpnTest {};
	mt.started = game::glob<QG_VIEW> ().time;
	mt.step = Step::Waiting;
}

void VR_MpWpnHandsTest_Frame ()
{
	if (mt.step == Step::Idle)
		return;
	QCPP_VM ();
	if (mt.step == Step::Waiting)
	{
		if (svs.maxclients < 2)
		{
			mt = MpwpnTest {};
			Con_Printf ("mpwpnhands: 0 passed, 1 failed (no multiplayer game: vr_scenario slots 4; coop 1; map ...)\n");
		}
		else if (svs.clients[0].active && svs.clients[0].spawned)
		{
			qc::VR_Test_BeginFlags (Str::engine ("mpwpnhands"), 1.0f);
			mt.a = EDICT_TO_PROG (EDICT_NUM (1));
			mt.flagsA0 = E (Ent (mt.a))->flags;
			Ent (mt.a).set (&qfields::flags, (float)((int)mt.flagsA0 | 64 | 128)); // FL_GODMODE | FL_NOTARGET
			mt.b = findBot ();
			if (!mt.b)
				Cbuf_AddText ("impulse 100\n");
			mt.step = Step::Bot;
			mt.stepStart = G->time;
			mt.frames = 0;
		}
		else if (G->time > mt.started + giveUp)
		{
			mt = MpwpnTest {};
			Con_Printf ("mpwpnhands: 0 passed, 1 failed (timed out: no player in the game)\n");
		}
		return;
	}
	if (mt.step == Step::Bot)
	{
		mt.b = mt.b ? mt.b : findBot ();
		if (mt.b && ++mt.frames >= botFrames)
		{
			mt.ishuman0 = E (Ent (mt.b))->ishuman;
			Con_Printf ("mpwpnhands: A is entity %d, B (a bot) %d\n",
			            NUM_FOR_EDICT (Ent (mt.a).ed ()),
			            NUM_FOR_EDICT (Ent (mt.b).ed ()));
			mt.kase = 0;
			mt.phase = 0;
			mt.step = Step::Case;
			mt.stepStart = G->time;
		}
		else if (G->time > mt.stepStart + giveUp)
		{
			check (false, "timed out: no bot came in");
			finish ();
		}
		return;
	}
	if (mt.step == Step::Case)
		caseFrame ();
	else if (mt.step == Step::Look)
		lookFrame ();
}
} // namespace qc
#endif // QVR_TESTS
