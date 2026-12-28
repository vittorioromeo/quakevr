// vr_blades_test.cpp -- vr_systems_test 91 (blades, archive/ROUND26.md "blades"; his VR notes 2026-12-04): every bladed weapon the
// same in every form, one blade model. Any open floor ahead (vrtesthall); VR (the mock hand's stab).
//   throw   a loose bayonet thrown point first at a training dummy's chest from 48 and 96 units, and at a grunt's from 96:
//           it sticks in him ("I tried throwing it on the training dummy. It just bounces off")
//   stab    the loose bayonet carried in the main hand, the mock hand's stab into a training dummy: it sticks in it, the hand
//           holds it stuck ("it's detected as a punch")
//   heat    a flame (a map fire spot) put at the blade's tip until the blade is incandescent (its record's wi_hot_end), each
//           of: the loose bayonet carried in the hand (the hand not set on fire meanwhile), a shotgun in the hand with the
//           bayonet on, with the dagger on (each the hand's heat read out on the gun: vr_hot_hud), a loose bayonet lying on
//           the floor (its glow sent: vr_hot_glow)
//   glow    a shotgun lying with its bayonet on, the bayonet's record hot: the client draws the glow on the bayonet drawn
//           on it, not on the gun (vr/vr_hotblade.cpp glowOf)
//   flat    (-flatscreenmode, blades3: these cases only) V's thrust with the loose bayonet carried in the main hand into a
//           training dummy and a grunt: it sticks, the hand holds it (a crate: read out only, V lands no blow on it)
// Runs over frames (VR_BladesTest_Frame, from VR_SysTest_Frame) and ends on its verdict line ("blades: N passed, M
// failed"); a step's give-up after giveUp seconds of game time is a FAIL "timed out". Written on game_ent.h. A test file:
// built only with the tests (QVR_TESTS).
#include "game_rt.h"
#include "decls/vr.h"
#include "decls/vr_carry.h"
#include "decls/vr_embed.h"
#include "decls/vr_util.h"
#include "decls/vr_wpnholster.h" // (VRMetersToUnits)
#include "decls/weapons.h" // (W_SetCurrentAmmoFor)
#include "gview/vr_blades_test.h"
#include "game_fields.h"
#include "game_ent.h"
#include "common.h"
#include "console.h"
#include "cmd.h"
#include "cvar.h"
#include "../vr/vr_axestick.hpp"
#include "../vr/vr_view_probes.hpp"
#include "../vr/vr_srvrandom.hpp"

#ifdef QVR_TESTS

namespace
{
namespace bi = game::bi;
using game::Ent;
using game::Str;

constexpr float giveUp = 12.0f; // s of game time a step may take
constexpr float handMain = 1.0f; // QC cVR_MainHand
constexpr int flGodNotarget = 64 | 128; // FL_GODMODE | FL_NOTARGET
constexpr float stabSpeed = 6.0f; // m/s: the mock hand's stab (bladeprop's)
constexpr int settleFrames = 36; // frames a spawned grunt takes to settle on the floor
constexpr int carrySettle = 72; // frames the hand takes to close on what it was given (the carry's ease)
constexpr int giveAt = 3; // frame of a heat case the held blade is given at (its grip's +grabmain run first)
constexpr int stickFrames = 144; // frames a throw may take to stick
constexpr int glowFrames = 36; // frames the client takes to draw a lying gun's new heat
constexpr float widShotgun = 4.0f; // QC WID_SHOTGUN
constexpr float attBayonet = 1.0f, attDagger = 2.0f; // QC VR_ATT_BAYONET, VR_ATT_DAGGER
constexpr float hotFor = 5.0f; // s a record is made hot for (the glow case)
constexpr za::U64 randomSeed = 91;

struct Throw
{
	const char* name;
	bool dummy;
	float from; // units before his chest it is thrown from
};
constexpr Throw throws[] {{"the dummy from 48 units", true, 48.0f},
                          {"the dummy from 96 units", true, 96.0f},
                          {"a grunt from 96 units", false, 96.0f}};
constexpr int throwCount = 3;

enum class Heat
{
	Carried, // the loose bayonet carried in the main hand
	OnGun, // the shotgun in the main hand, the bayonet on
	DaggerOnGun, // the shotgun in the main hand, the dagger on
	Lying, // a loose bayonet lying on the floor ahead
	Count
};
constexpr const char* heatNames[] {"the carried loose bayonet",
                                   "the bayonet on a held shotgun",
                                   "the dagger on a held shotgun",
                                   "a loose bayonet lying on the floor"};

enum class Step
{
	Idle,
	Waiting, // asked: until your client is in the game
	ThrowSettle, // a target spawned ahead: counted frames, then the throw
	ThrowFly, // until it sticks or the frames run out
	Stab, // the mock hand's stab (VR_EH_Blow's states); the bayonet put in the hand as it closes
	HeatSettle, // the blade given or put down: counted frames, then the flame at its tip
	Heating, // until it is incandescent
	GlowSettle, // the shotgun thrown down, its bayonet's record hot: counted frames, then the client's glow
	FlatSpawn, // flat: the bayonet carried, the target spawned: counted frames, then V
	FlatBlow, // flat: until the blade sticks or the frames run out
};

// flat (-flatscreenmode): V's thrust with the carried loose bayonet (his flat note 2026-12-04: "the bayonet doesn't embed
// in the target (enemy or prop)")
enum class FlatTarget
{
	Dummy,
	Grunt,
	Crate,
	Count
};
constexpr const char* flatNames[] {"a training dummy", "a grunt", "a wooden crate"};
constexpr float flatAhead[] {36.0f, 40.0f, 44.0f}; // origin to origin: a body 8 units past his box; the crate's face as near
constexpr int flatBlowFrames = 144; // frames V's thrust may take to stick (it lands in under 1 s)

struct BladesTest
{
	Step step = Step::Idle;
	float started = 0.0f, stepStart = 0.0f;
	int player = 0, target = 0, blade = 0, frames = 0, index = 0;
	float flags0 = 0.0f, flat0 = 0.0f, stagger0 = 0.0f, push0 = 0.0f, embed0 = 0.0f, hot0 = 0.0f;
	int spots0 = -1; // the fire spots before one was put (-1: none put)
	int record = 0; // the heat case's record
	float blows0 = 0.0f, health0 = 0.0f; // flat: the melee blows and the target's health as V is pressed
	bool handBurned = false;
};
BladesTest bt;

void check (bool ok, const char* what)
{
	qc::VR_Test_Check (ok ? 1.0f : 0.0f, Str::engine (what));
}

void removeEnt (int& e)
{
	QCPP_VM ();
	const Ent x (e);
	if (e && !x.ed ()->free)
	{
		qc::VR_Carry_Forget (x);
		bi::remove (x);
	}
	e = 0;
}

// a flame (a small map flame's fire spot: QC vr_fire_spot, kind 0) at `at`; its capsule from 6 below to 12 above
void putFlame (const glm::vec3& at)
{
	QCPP_VM ();
	if (bt.spots0 < 0)
		bt.spots0 = static_cast<int> (G->vr_fire_spots);
	const float n = static_cast<float> (bt.spots0);
	game::ref (G->vr_fire_spot, n) = at;
	game::ref (G->vr_fire_spot_large, n) = 0.0f;
	G->vr_fire_spots = n + 1.0f;
}

void takeFlame ()
{
	QCPP_VM ();
	if (bt.spots0 >= 0)
		G->vr_fire_spots = static_cast<float> (bt.spots0);
	bt.spots0 = -1;
}

void emptyHands ()
{
	QCPP_VM ();
	const Ent p (bt.player);
	Cbuf_AddText ("-grabmain\nvr_mock_button main grip 0\n");
	removeEnt (bt.blade);
	qc::VRSetHandEmpty (p, handMain);
}

void finish ()
{
	QCPP_VM ();
	takeFlame ();
	const Ent p (bt.player);
	if (p)
	{
		p.set (&qfields::flags, bt.flags0);
		p.set (&qfields::vr_flatscreen, bt.flat0);
		emptyHands ();
	}
	Cvar_SetValue ("vr_hit_stagger", bt.stagger0);
	Cvar_SetValue ("vr_melee_push", bt.push0);
	Cvar_SetValue ("vr_embed", bt.embed0);
	Cvar_SetValue ("vr_hotblade", bt.hot0);
	Cbuf_AddText ("vr_mock_hand_to_absolute 0\n");
	removeEnt (bt.target);
	G->vr_et_m = G->world;
	G->vr_ee_target = G->world;
	G->vr_eh_givecmd = Str ();
	bt = BladesTest {};
	qc::VR_Test_Verdict ();
}

// a loose bayonet (vr_bayonet) at `at`
Ent newBayonet (const glm::vec3& at)
{
	QCPP_VM ();
	const Ent b = bi::spawn ();
	bi::setorigin (b, at);
	const Ent was = G->self;
	G->self = b;
	qc::vr_bayonet (b);
	G->self = was;
	return b;
}

// a grunt `ahead` units before him; a training dummy made of him (vr_dummy's setup: VR_Dummy_Setup, vr_dummy_start) once
// he has settled (dummyNow)
void spawnTarget (float ahead)
{
	QCPP_VM ();
	removeEnt (bt.target);
	const Ent m = qc::VR_ET_Grunt (ahead);
	m.set (&qfields::health, 1000.0f);
	bt.target = m.ofs ();
}

void dummyNow ()
{
	QCPP_VM ();
	const Ent m (bt.target);
	const Ent was = G->self;
	G->self = m;
	m.set (&qfields::vr_dummy_angles, m->angles); // (as vr_dummy's spawn keeps its facing: him, not yaw 0 side on)
	qc::VR_Dummy_Setup (0.0f);
	qc::vr_dummy_start (m);
	G->self = was;
}

// ---- throw ----

void startThrow (int i)
{
	QCPP_VM ();
	emptyHands ();
	if (i >= throwCount)
	{
		// the stab: VR_EH_Blow's own grunt (54 units ahead, as test 56's), made a training dummy as soon as it stands there
		removeEnt (bt.target);
		G->vr_ee_target = G->world;
		G->vr_et_m = G->world;
		qc::VR_ET_To (0.0f);
		bt.frames = 0;
		bt.stepStart = G->time;
		bt.step = Step::Stab;
		return;
	}
	bt.index = i;
	spawnTarget (128.0f);
	bt.frames = 0;
	bt.stepStart = G->time;
	bt.step = Step::ThrowSettle;
}

void throwSettleFrame ()
{
	QCPP_VM ();
	if (++bt.frames < settleFrames)
		return;
	if (throws[bt.index].dummy && bt.frames == settleFrames)
	{
		dummyNow ();
		return;
	}
	if (bt.frames < settleFrames + 6)
		return;
	const Ent p (bt.player);
	const Ent m (bt.target);
	const glm::vec3 chest = qc::VR_ET_Chest (m);
	glm::vec3 go = chest - (p->origin + glm::vec3 (0.0f, 0.0f, 22.0f));
	go.z = 0.0f;
	go = qbi::normalize (go);
	// thrown by him, point first: its tip (+x in its model) along the throw (wpnany's)
	const Ent b = newBayonet (chest - go * throws[bt.index].from);
	bi::setorigin (b, chest - go * throws[bt.index].from); // (vr_bayonet lays it on the floor below: in the air again)
	glm::vec3 a = qc::VR_AxeStick_Angles (go, glm::vec3 (0.0f, 0.0f, 1.0f));
	a.x = -a.x; // (a prop's angles as drawn: an alias model's pitch is Quake's other way round)
	b.set (&qfields::angles, a);
	b.set (&qfields::carry_player, p);
	qc::VR_Carry_Loose (b);
	b.set (&qfields::vr_spin, glm::vec3 (0.0f));
	b.set (&qfields::throwdmgspeed, 700.0f * qc::VRMetersToUnits () / 120.0f);
	qc::VR_Carry_Throw (p, b, go * (G->VR_GRAB_GRENADE_POUCH_ * qc::VRMetersToUnits ()));
	bt.blade = b.ofs ();
	bt.frames = 0;
	bt.stepStart = G->time;
	bt.step = Step::ThrowFly;
}

void throwFlyFrame ()
{
	QCPP_VM ();
	const Ent b (bt.blade);
	const bool alive = b && !b.ed ()->free;
	const bool stuck = alive && qc::VR_AxeStick_IsStuck (b) != 0.0f;
	if (!stuck && alive && ++bt.frames < stickFrames)
		return;
	const bool inHim = stuck && qc::VR_AxeStick_InMonster (b) != 0.0f;
	const Ent m (bt.target);
	Con_Printf ("blades: throw at %s: stuck %d, in him %d (stuck in #%d, the target #%d), its health %g\n",
	            throws[bt.index].name,
	            stuck,
	            inHim,
	            alive ? b->vr_stick_ent.ofs () : 0,
	            m.ofs (),
	            m ? m->health : 0.0f);
	char what[160];
	q_snprintf (what, sizeof (what), "throw: a loose bayonet thrown point first at %s sticks in him", throws[bt.index].name);
	check (inHim, what);
	startThrow (bt.index + 1);
}

// ---- stab ----

void giveBayonet ()
{
	QCPP_VM ();
	const Ent p (bt.player);
	removeEnt (bt.blade);
	const Ent b = newBayonet (p->handpos);
	qc::VR_Carry_Start (p, handMain, b);
	bt.blade = b.ofs ();
}

void startHeat (int i);

void stabFrame ()
{
	QCPP_VM ();
	const Ent p (bt.player);
	const float was = G->vr_et_s;
	const float done = qc::VR_EH_Blow (0.0f, stabSpeed, 0.0f, 0.0f, G->time - G->vr_et_t0);
	if (!bt.target && G->vr_et_m != G->world)
	{
		bt.target = G->vr_et_m.ofs (); // (VR_EH_Blow made its grunt: a training dummy of him)
		dummyNow ();
	}
	if (was == 1.0f && G->vr_et_s == 2.0f)
		giveBayonet ();
	if (done == 0.0f)
		return;
	const Ent b (bt.blade);
	const Ent m (bt.target);
	const bool alive = b && !b.ed ()->free;
	const bool inIt = alive && qc::VR_AxeStick_InMonster (b) != 0.0f;
	const bool held = alive && qc::VR_EH_Blade (game::self ()) == b;
	Con_Printf ("blades: the carried bayonet stabbed into the dummy (a dummy %d): stuck in it %d, held stuck %d, carried %d\n",
	            m && qc::VR_IsDummy (m) != 0.0f,
	            inIt,
	            held,
	            alive && qc::VR_Carry_Held (p, handMain) == b);
	check (m && qc::VR_IsDummy (m) != 0.0f && inIt,
	       "stab: the carried loose bayonet stabbed into a training dummy sticks in it");
	check (held, "stab: the hand holds it stuck (a blade's stab, not a punch)");
	G->vr_ee_target = G->world;
	G->vr_eh_ahead = 0.0f;
	removeEnt (bt.target);
	G->vr_et_m = G->world;
	startHeat (0);
}

// ---- flat V ----

void startFlat (int i)
{
	QCPP_VM ();
	emptyHands ();
	removeEnt (bt.target);
	G->vr_et_m = G->world;
	if (i >= static_cast<int> (FlatTarget::Count))
	{
		finish ();
		return;
	}
	bt.index = i;
	bt.frames = 0;
	bt.stepStart = G->time;
	bt.step = Step::FlatSpawn;
}

// the case's target distance; scratch3 (when set) moves every target that many units nearer (a probe of point-blank V)
float flatAt ()
{
	return flatAhead[bt.index] - Cvar_VariableValue ("scratch3");
}

void flatSpawnFrame ()
{
	QCPP_VM ();
	const Ent p (bt.player);
	const auto t = static_cast<FlatTarget> (bt.index);
	if (bt.frames == 1)
	{
		// the bayonet put in the main hand as a grip takes one (VR_Carry_Start), the target before him
		const Ent b = newBayonet (p->handpos);
		qc::VR_Carry_Start (p, handMain, b);
		bt.blade = b.ofs ();
		if (t == FlatTarget::Crate)
			bt.target = qc::VR_EP_Crate (1.0f, flatAt ()).ofs ();
		else
		{
			spawnTarget (flatAt ());
			G->vr_et_m = Ent (bt.target); // (VR_PE_HoldStill keeps him where he stands, his think put off)
		}
		return;
	}
	if (bt.frames == settleFrames && t == FlatTarget::Dummy)
		dummyNow ();
	if (bt.frames < carrySettle)
		return;
	Cbuf_AddText ("vr_flat_punch v\n");
	bt.blows0 = G->vr_melee_blows;
	bt.health0 = Ent (bt.target)->health;
	bt.frames = 0;
	bt.step = Step::FlatBlow;
}

void flatBlowFrame ()
{
	QCPP_VM ();
	const Ent b (bt.blade);
	const Ent m (bt.target);
	const bool alive = b && !b.ed ()->free;
	const bool stuck = alive && qc::VR_AxeStick_IsStuck (b) != 0.0f;
	if (!stuck && ++bt.frames < flatBlowFrames)
		return;
	const bool inIt = stuck && b->vr_stick_ent == m;
	const bool held = alive && qc::VR_EH_Blade (game::self ()) == b;
	Con_Printf ("blades: flat V into %s: %g melee blows, its health %g -> %g\n",
	            flatNames[bt.index],
	            G->vr_melee_blows - bt.blows0,
	            bt.health0,
	            m ? m->health : 0.0f);
	Con_Printf ("blades: flat V into %s: stuck %d (in #%d, the target #%d), held stuck %d, carried %d, after %d frames\n",
	            flatNames[bt.index],
	            stuck,
	            alive ? b->vr_stick_ent.ofs () : 0,
	            m.ofs (),
	            held,
	            alive && qc::VR_Carry_Held (Ent (bt.player), handMain) == b,
	            bt.frames);
	if (static_cast<FlatTarget> (bt.index) == FlatTarget::Crate && G->vr_melee_blows == bt.blows0)
	{
		// (Read out only: flat V's thrust lands no blow on a crate at 32 to 44 units, so nothing can stick; the flat
		// swing's reach is bayonet6's (vr_flatplay.cpp), not this test's. ROUND26 "blades3".)
		Con_Printf ("blades: INFO (not checked) flat V landed no blow on the crate\n");
		startFlat (bt.index + 1);
		return;
	}
	check (inIt, va ("flat: V's thrust with the carried loose bayonet sticks in %s", flatNames[bt.index]));
	check (held, va ("flat: the hand holds it stuck in %s", flatNames[bt.index]));
	startFlat (bt.index + 1);
}

// ---- heat ----

// the shotgun in the main hand with `kind` on (a bayonet's or the dagger's record of its own)
void giveGunWith (float kind)
{
	QCPP_VM ();
	const Ent p (bt.player);
	qc::VRSetEntWeapon (p, handMain, widShotgun);
	qc::VRSetEntWeaponFlags (p, handMain, 0.0f);
	qc::VRSetEntWeaponInst (p, handMain, qc::WeaponInst_New (0.0f));
	const Ent rec (qc::VRGetEntWeaponInst (p, handMain));
	rec.set (&qfields::wi_attach, kind);
	rec.set (&qfields::wi_attach_inst, qc::WeaponInst_New (0.0f));
	p.set (&qfields::weaponmodel, qc::VR_Attach_HandModel (p, handMain));
	qc::W_SetCurrentAmmoFor (p, handMain);
	bt.record = rec->wi_attach_inst.ofs ();
}

void startHeat (int i)
{
	QCPP_VM ();
	takeFlame ();
	emptyHands ();
	bt.index = i;
	bt.handBurned = false;
	bt.frames = 0;
	bt.stepStart = G->time;
	const Ent p (bt.player);
	if (i >= static_cast<int> (Heat::Count))
	{
		// the glow: a shotgun thrown down ahead, its bayonet on, its bayonet's record hot
		bi::makevectors (glm::vec3 (0.0f, p->v_angle.y, 0.0f));
		const glm::vec3 f = G->v_forward;
		const Ent w = qc::VR_ET_ThrowSword (p,
		                                    widShotgun,
		                                    p->origin + f * 48.0f + glm::vec3 (0.0f, 0.0f, 8.0f),
		                                    qbi::normalize (f * 0.2f - glm::vec3 (0.0f, 0.0f, 1.0f)),
		                                    f,
		                                    0.0f);
		if (!w)
		{
			check (false, "glow: a shotgun thrown down ahead");
			finish ();
			return;
		}
		const Ent rec = w->weaponinst;
		rec.set (&qfields::wi_attach, attBayonet);
		rec.set (&qfields::wi_attach_inst, qc::WeaponInst_New (0.0f));
		rec->wi_attach_inst.set (&qfields::wi_hot_end, G->time + hotFor);
		bt.blade = w.ofs ();
		bt.step = Step::GlowSettle;
		return;
	}
	const Heat h = static_cast<Heat> (i);
	bt.record = 0;
	if (h == Heat::Lying)
	{
		bi::makevectors (glm::vec3 (0.0f, p->v_angle.y, 0.0f));
		const Ent b = newBayonet (p->origin + G->v_forward * 48.0f);
		bt.blade = b.ofs ();
		bt.record = b->weaponinst.ofs ();
		Ent (bt.record).set (&qfields::wi_hot_end, 0.0f);
		Ent (bt.record).set (&qfields::wi_heat, 0.0f);
	}
	else
		Cbuf_AddText ("+grabmain\n"); // (the grip held first: an open hand drops a gun, lets a carried thing fall; given at giveAt)
	bt.step = Step::HeatSettle;
}

// the held blade (the carried bayonet, the gun with its bayonet or dagger) put in the gripping hand
void giveHeld ()
{
	QCPP_VM ();
	const Heat h = static_cast<Heat> (bt.index);
	if (h == Heat::Carried)
	{
		giveBayonet ();
		bt.record = Ent (bt.blade)->weaponinst.ofs ();
	}
	else
		giveGunWith (h == Heat::OnGun ? attBayonet : attDagger);
	Ent (bt.record).set (&qfields::wi_hot_end, 0.0f);
	Ent (bt.record).set (&qfields::wi_heat, 0.0f);
}

// the blade's tip as it is now, and the way out along it (its base to its tip)
bool tipOf (glm::vec3& tip, glm::vec3& along)
{
	QCPP_VM ();
	const Ent p (bt.player);
	const Heat h = static_cast<Heat> (bt.index);
	if (h == Heat::OnGun || h == Heat::DaggerOnGun)
	{
		const float kind = h == Heat::OnGun ? attBayonet : attDagger;
		tip = qc::VR_Attach_HandPoint (p, handMain, kind, 2.0f);
		along = tip - qc::VR_Attach_HandPoint (p, handMain, kind, 3.0f);
	}
	else
	{
		glm::vec3 pts[6];
		const Ent b (bt.blade);
		if (!b || qvr::axestick::metalPoints (b.ed (), pts, 6) < 3)
			return false;
		tip = pts[0];
		along = pts[0] - pts[2];
	}
	along.z = 0.0f;
	along = qbi::vlen (along) > 0.01f ? qbi::normalize (along) : glm::vec3 (1.0f, 0.0f, 0.0f);
	return true;
}

void heatSettleFrame ()
{
	QCPP_VM ();
	if (++bt.frames >= giveAt && !bt.record) // (the lying bayonet's record is set as it is put down)
		giveHeld ();
	if (bt.frames < carrySettle)
		return;
	glm::vec3 tip, along;
	if (!tipOf (tip, along))
	{
		check (false, "heat: the blade's metal found");
		startHeat (bt.index + 1);
		return;
	}
	// the flame's middle 6 units past the tip, below it: the tip in it (a small flame reaches 9 from its middle), the hand
	// (behind the blade: the loose bayonet's tip is under 4 units from the palm) at its edge, as a blade held into a fire
	putFlame (tip + along * 6.0f - glm::vec3 (0.0f, 0.0f, 3.0f));
	const Ent p (bt.player);
	Con_Printf ("blades: heat %s: the tip at %.1f %.1f %.1f (%.1f from the hand), in a fire %d, the hand in one %d\n",
	            heatNames[bt.index],
	            tip.x,
	            tip.y,
	            tip.z,
	            qbi::vlen (tip - p->handpos),
	            !QCPP_SEQ (qc::VR_HotBlade_FireAt (tip), Str ()),
	            !QCPP_SEQ (qc::VR_HotBlade_FireAt (p->handpos), Str ()));
	bt.frames = 0;
	bt.stepStart = G->time;
	bt.step = Step::Heating;
}

void heatingFrame ()
{
	QCPP_VM ();
	const Ent p (bt.player);
	const Ent r (bt.record);
	if (p->burn_fire != G->world)
		bt.handBurned = true;
	const bool hot = r && qc::VR_HotBlade_IsHot (r) != 0.0f;
	if (!hot && G->time < bt.stepStart + giveUp - 1.0f)
		return;
	const Heat h = static_cast<Heat> (bt.index);
	const float hud = qbi::floor (p->vr_hot_hud / 256.0f); // (the main hand's level, 0..255)
	const Ent b (bt.blade);
	const float glow = b && !b.ed ()->free ? b->vr_hot_glow : 0.0f;
	Con_Printf ("blades: heat %s: incandescent %d after %.2f s (heat %.2f), the hand's hud %g, its glow %.2f, the hand burned %d\n",
	            heatNames[bt.index],
	            hot,
	            G->time - bt.stepStart,
	            r ? r->wi_heat : 0.0f,
	            hud,
	            glow,
	            bt.handBurned);
	char what[160];
	q_snprintf (what, sizeof (what), "heat: %s held in a flame heats until incandescent", heatNames[bt.index]);
	check (hot, what);
	if (h == Heat::Carried)
		check (!bt.handBurned, "heat: the hand holding the carried bayonet in the flame is not set on fire");
	if (h == Heat::OnGun || h == Heat::DaggerOnGun)
		check (hot && hud > 0.0f, "heat: the hot blade on the held gun is the hand's heat (drawn on it: vr_hot_hud)");
	if (h == Heat::Lying)
		check (hot && glow > 0.0f, "heat: the lying bayonet heated glows (vr_hot_glow sent)");
	if (p->burn_fire != G->world)
		qc::VR_Burn_Out (p->burn_fire, Str ()); // (its fire put out: VR_Burn_Out takes the fire, not him; given him it removed him)
	startHeat (bt.index + 1);
}

// ---- glow ----

void glowSettleFrame ()
{
	QCPP_VM ();
	if (++bt.frames < glowFrames)
		return;
	#ifdef QVR_DEDICATED
	Con_Printf ("blades: glow: skipped on dedicated host (requires local viewer)\n");
	#else
	const Ent w (bt.blade);
	float gun = 0.0f;
	const float on = w && !w.ed ()->free ? qvr::viewprobes::attachedGlow (NUM_FOR_EDICT (w.ed ()), gun) : -1.0f;
	Con_Printf ("blades: glow: the lying shotgun's bayonet drawn glowing %.2f (-1 not drawn), the gun %.2f\n", on, gun);
	check (on > 0.0f && gun == 0.0f, "glow: a hot bayonet on a lying gun glows on the bayonet, not the gun");
	#endif
	finish ();
}

void begin ()
{
	QCPP_VM ();
	qc::VR_Test_BeginFlags (Str::engine ("blades"), 1.0f); // (VR_TEST_LOUD: seen with developer 0)
	bt.started = G->time;
	qvr::srvrandom::seedNow (randomSeed);
	bt.player = Ent (EDICT_TO_PROG (EDICT_NUM (1))).ofs ();
	const Ent p (bt.player);
	bt.flags0 = p->flags;
	bt.flat0 = p->vr_flatscreen;
	bt.stagger0 = Cvar_VariableValue ("vr_hit_stagger");
	bt.push0 = Cvar_VariableValue ("vr_melee_push");
	bt.embed0 = Cvar_VariableValue ("vr_embed");
	bt.hot0 = Cvar_VariableValue ("vr_hotblade");
	p.set (&qfields::flags, (float)((int)bt.flags0 | flGodNotarget));
	Cvar_Set ("vr_embed", "1");
	Cvar_Set ("vr_hotblade", "1");
	Cvar_Set ("vr_hit_stagger", "0");
	Cvar_Set ("vr_melee_push", "0");
	if (bt.flat0 != 0.0f)
	{
		// flat (-flatscreenmode): V's thrust cases only (the VR cases need the mock hand)
		// (the blow's stagger and push as in play: a body the blow shoves back is where a late stick missed)
		Con_Printf ("blades: flat: V's thrust with a carried loose bayonet\n");
		Cvar_SetValue ("vr_hit_stagger", bt.stagger0);
		Cvar_SetValue ("vr_melee_push", bt.push0);
		qc::VRSetHandEmpty (p, handMain);
		startFlat (0);
		return;
	}
	p.set (&qfields::vr_flatscreen, 0.0f);
	Cbuf_AddText ("vr_mock_hand_to_absolute 1\n");
	qc::VRSetHandEmpty (p, handMain);
	G->vr_eh_home = p->origin;
	G->vr_eh_givecmd = Str::engine ("echo blades: the bayonet into the hand\n"); // (VR_EH_Blow gives no weapon)
	G->vr_eh_flags = 0.0f;
	G->vr_ee_target = G->world;
	G->vr_eh_ahead = 0.0f;
	G->vr_eh_down = 0.0f;
	G->vr_eh_along = 0.0f;
	G->vr_et_m = G->world;
	startThrow (0);
}
} // namespace

namespace qc
{
void VR_BladesTest_Start ()
{
	bt = BladesTest {};
	bt.started = game::glob<QG_VIEW> ().time;
	bt.step = Step::Waiting;
}

void VR_BladesTest_Frame ()
{
	if (bt.step == Step::Idle)
		return;
	QCPP_VM ();
	if (bt.step == Step::Waiting)
	{
		if (svs.maxclients >= 1 && svs.clients[0].active && svs.clients[0].spawned)
		{
			const Ent was = G->self;
			G->self = Ent (EDICT_TO_PROG (EDICT_NUM (1)));
			begin ();
			G->self = was;
		}
		else if (G->time > bt.started + giveUp)
		{
			bt = BladesTest {};
			Con_Printf ("blades: 0 passed, 1 failed (timed out: no player in the game)\n");
		}
		return;
	}
	const Ent was = G->self;
	G->self = Ent (bt.player);
	qc::VR_PE_HoldStill ();
	bt.frames++;
	if (G->time > bt.stepStart + giveUp)
	{
		Con_Printf ("blades: timed out at step %d (blow state %g, %.2f s in it, grab bits %d, weapon %g)\n",
		            (int)bt.step,
		            G->vr_et_s,
		            G->time - G->vr_et_t0,
		            (int)Ent (bt.player)->vrbits0,
		            Ent (bt.player)->weapon);
		check (false, "timed out");
		G->self = was;
		finish ();
		return;
	}
	if (bt.step == Step::ThrowSettle)
		throwSettleFrame ();
	else if (bt.step == Step::ThrowFly)
		throwFlyFrame ();
	else if (bt.step == Step::Stab)
		stabFrame ();
	else if (bt.step == Step::HeatSettle)
		heatSettleFrame ();
	else if (bt.step == Step::Heating)
		heatingFrame ();
	else if (bt.step == Step::GlowSettle)
		glowSettleFrame ();
	else if (bt.step == Step::FlatSpawn)
		flatSpawnFrame ();
	else if (bt.step == Step::FlatBlow)
		flatBlowFrame ();
	G->self = was;
}
} // namespace qc

#endif
