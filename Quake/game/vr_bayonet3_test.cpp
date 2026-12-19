// vr_bayonet3_test.cpp -- vr_systems_test 87 (bayonet3, archive/ROUND26.md "bayonet3"; his flat note vrtesthall_2026-12-03_23-40-45):
// the loose bayonet (vr_bayonet, a prop) in flat-screen play. Run with -flatscreenmode on any open floor (vrtesthall).
//   grab     a loose bayonet floating where he looks, then one lying on the floor ahead (his view turned down onto it),
//            each taken by the force grab (vr_flat_fg_press): once the hand has closed on it (counted frames), the
//            drawn fist's gap to it (vr_carry_check) within 1 cm; the handle in the grip channel (developer 1's "grip:")
//   take     the same bayonet put into the hand as a hand's grip takes one (VR_Carry_Start): the yardstick, within 1 cm
//   stab     the bayonet in the main hand, a grunt 0, 4, 8 and 16 units past his box (ahead 32, 36, 40, 48), given before
//            the grunt is put there (bayonet4): V's thrust (vr_flat_punch v) with it and with the dagger, and the left
//            button's swing (vr_flat_punch main), land (the swing at 16 read out only)
// Runs over frames (VR_Bayonet3Test_Frame, from VR_SysTest_Frame) and ends on its verdict line ("bayonet3: N passed,
// M failed"); a step's give-up after giveUp seconds of game time is a FAIL "timed out". Written on game_ent.h. A test
// file: built only with the tests (QVR_TESTS).
#include "game_rt.h"
#include "decls/vr.h"
#include "decls/vr_carry.h"
#include "decls/vr_embed.h"
#include "decls/vr_melee.h"
#include "decls/vr_util.h"
#include "decls/weapons.h"
#include "game_fields.h"
#include "game_ent.h"
#include "gview/vr_bayonet3_test.h"
#include "common.h"
#include "console.h"
#include "cmd.h"
#include "cvar.h"
#include "../vr/vr_view_probes.hpp"
#include "Zancle/Math/Atan2.hpp"
#include <glm/geometric.hpp>
#include <glm/trigonometric.hpp>
#include "../vr/vr_srvrandom.hpp"

#ifdef QVR_TESTS

namespace
{
namespace bi = game::bi;
using game::Ent;
using game::Str;

constexpr float giveUp = 10.0f; // s of game time a step may take
constexpr float handMain = 1.0f, handOff = 0.0f; // QC cVR_MainHand, cVR_OffHand
constexpr int flGodNotarget = 64 | 128; // FL_GODMODE | FL_NOTARGET
constexpr float gruntHealth = 1000.0f; // stabbed, never killed
constexpr int settleFrames = 72; // frames for the hand to close on what it took (the grab's way back, the carry ease)
constexpr int gruntSettle = 36; // frames a spawned grunt takes to settle on the floor
constexpr int blowFrames = 144; // frames a blow may take to land (V's thrust and the fist's punch are under 1 s)
constexpr float gapTolerance = 1.0f; // cm: the fist on the bayonet (grip_gap_test.py's TOL_GAP)
constexpr float gaps[] {0.0f, 4.0f, 8.0f, 16.0f}; // his box to the target's (bayonet6: placed by its own box, placeAhead)
constexpr za::U64 randomSeed = 87;

enum class Step
{
	Idle,
	Waiting, // asked: until your client is in the game
	GrabPlace, // the bayonet put where he looks; the press next frame
	GrabFly, // until a hand carries it
	GrabSettle, // counted frames, then the check
	GrabRead, // the check's gap read
	TakeSettle, // the plain take: counted frames, then the check
	TakeRead,
	StabSpawn, // a grunt spawned ahead: counted frames to settle
	StabBlow, // the blow asked: until he is hurt or the frames run out
	StabStick, // bayonet7b: the blow landed: until its blade is in him or stickFrames run out
};

struct Bayonet3Test
{
	Step step = Step::Idle;
	float started = 0.0f, stepStart = 0.0f;
	int probeFrame = -1; // thrustpose: frames since scratch2's case's blow was pressed (-1: none probed)
	int player = 0, bayonet = 0, grunt = 0, frames = 0;
	float flags0 = 0.0f, gravity0 = 0.0f, stagger0 = 0.0f, push0 = 0.0f;
	float hand = 1.0f; // the hand that took it
	float grabGap = 999.0f;
	int stabCase = 0; // stabCaseAt's index
	float h0 = 0.0f, blows0 = 0.0f;
	int grabCase = 0; // 0 floating where he looks, 1 lying on the floor ahead
	float yaw0 = 0.0f; // his view's yaw at the start (bayonet7's sweep: each grab laid out from it)
	bool turned = false; // (the sweep: the view turned while this one flies)
	// bayonet7b: the landed blow's thing (VR_Blow's mh_thing), its hurt and frames; the counts over the cases
	float thing = -1.0f, hurt = 0.0f;
	int blowAt = 0;
	int bladeBlows = 0, bladeOk = 0, stabs = 0, stabsStuck = 0;
};
constexpr float lookDown = 35.0f; // degrees: his view down at the lying one
constexpr float floorAhead = 64.0f; // units ahead the lying one is put (under the view's ray at 35 degrees down)
constexpr int floorSettle = 36; // frames for it to land and his view to turn
constexpr int grabCaseH = 2, grabFixed = 3; // bayonet5: the third grab H's (impulse 96), of one lying in the hand's reach
constexpr float lookDownH = 62.0f, floorAheadH = 20.0f; // (within vr_flat_grab_reach, 0.7 m, level from the eye: its ray on it)
// bayonet7 (his flat note vrtesthall_2026-12-04_10-37-35: a force-grabbed bayonet held off the hand): more force grabs of
// one lying on the floor, from other distances and sides, lying turned any way (and upside down), into either hand (the
// main holding the shotgun, as his scenario gives it), the view turned while it flies; each one's drawn handle within
// handleTolerance of the drawn fist's grip channel (vr_carry_check's handle gap)
struct GrabSweep
{
	float ahead, side, yaw, roll;
	bool off; // the main hand holding the shotgun: the off hand catches
	float turn; // degrees the view turns while it flies
};
constexpr GrabSweep grabSweep[] {
    {56.0f, 0.0f, 0.0f, 0.0f, false, 0.0f},
    {64.0f, 20.0f, 90.0f, 0.0f, false, 0.0f},
    {76.0f, -24.0f, 180.0f, 0.0f, false, 25.0f},
    {88.0f, 10.0f, 270.0f, 180.0f, false, -25.0f},
    {60.0f, -16.0f, 45.0f, 180.0f, false, 40.0f},
    {80.0f, 30.0f, 135.0f, 0.0f, false, -40.0f},
    {56.0f, 0.0f, 0.0f, 0.0f, true, 0.0f},
    {64.0f, -20.0f, 90.0f, 0.0f, true, 0.0f},
    {76.0f, 24.0f, 180.0f, 180.0f, true, 25.0f},
    {88.0f, -10.0f, 270.0f, 0.0f, true, -25.0f},
    {60.0f, 16.0f, 225.0f, 180.0f, true, 40.0f},
    {80.0f, -30.0f, 315.0f, 0.0f, true, -40.0f},
};
constexpr int grabCount = grabFixed + (int)(sizeof (grabSweep) / sizeof (grabSweep[0]));
constexpr float handleTolerance = 1.0f; // cm: the drawn handle off the drawn fist's grip channel point
constexpr float widShotgun = 4.0f; // WID_SHOTGUN
Bayonet3Test bt;

// the blows: the loose bayonet by V and by the left button, the dagger by V (the yardstick: a weapon's blow); bayonet6:
// the left button's swing with every flat melee weapon (the dagger, the knight's sword, the axe) and the sword's V
enum Kind
{
	kindV,
	kindLmb,
	kindDagger,
	kindDaggerLmb,
	kindSwordLmb,
	kindSwordV,
	kindAxeLmb,
	kindGunV, // bayonet7b: the shotgun with its bayonet on, V
	kindCount
};
constexpr const char* kindNames[kindCount] {"V's loose bayonet stab",
                                            "the left button's loose bayonet blow",
                                            "V's dagger stab",
                                            "the left button's dagger swing",
                                            "the left button's sword swing",
                                            "V's sword stab",
                                            "the left button's axe swing",
                                            "V's bayonet shotgun stab"};
// bayonet7b: a blow of these is a blade's (the blow's thing VR_MTHING_SWORD: never the fist's punch nor a club's jab);
// V's of these a stab that sticks in him (counted over the cases: at least stabStuckShare of them)
constexpr bool bladeKind (int k)
{
	return k != kindAxeLmb;
}
constexpr bool stabKindSticks (int k)
{
	return k == kindV || k == kindDagger || k == kindSwordV || k == kindGunV;
}
constexpr float mthingSword = 1.0f; // VR_MTHING_SWORD
constexpr int stickFrames = 36; // frames after the blow lands for its blade to go in (VR_Embed_Wait's tries)
constexpr float stabStuckShare = 0.95f;
constexpr float attBayonet = 1.0f; // VR_ATT_BAYONET
constexpr float widSword = 13.0f; // WID_SWORD (the dagger: VR_DG_Flags; the knight's sword: flags 0)
constexpr float widAxe = 2.0f; // WID_AXE

// bayonet6 (his flat test 2026-12-04: "if the player is hugging the training dummy ... it still goes through
// unregistered"): each blow at 0, 4 and 8 units past the box of a grunt and of the training dummy (vr_dummy) facing him
// and with its back to him; bayonet5's three at 16 past a grunt's last
constexpr int targetGrunt = 0, targetDummyAway = 2, targetCount = 3; // (1: the dummy facing him)
constexpr const char* targetNames[targetCount] {"a grunt", "the training dummy", "the training dummy's back"};
struct StabCase
{
	int kind;
	int target;
	float gap;
};
constexpr int pointBlankCount = 3; // gaps[0..2]: 0, 4 and 8 units
constexpr int pointBlankCases = kindCount * targetCount * pointBlankCount;
constexpr int stabCount = pointBlankCases + 3;
constexpr StabCase stabCaseAt (int i)
{
	if (i >= pointBlankCases)
		return StabCase {i - pointBlankCases, targetGrunt, gaps[3]};
	return StabCase {i % kindCount, (i / kindCount) % targetCount, gaps[i / (kindCount * targetCount)]};
}

StabCase stabNow ()
{
	return stabCaseAt (bt.stabCase);
}

int stabKind ()
{
	return stabNow ().kind;
}

// what the target has lost: a grunt's health; the dummy's own count (it cannot be hurt: vr_dummy_hp)
float targetLeft (const Ent& m)
{
	return stabNow ().target != targetGrunt ? m->vr_dummy_hp : m->health;
}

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

// whatever is stuck in the world (a stabbed dagger, a bayonet): let go of by every hand and removed
void removeStuck ()
{
	QCPP_VM ();
	for (int i = 2; i < qcvm->num_edicts; i++)
	{
		edict_t* ed = EDICT_NUM (i);
		if (ed->free)
			continue;
		const Ent e (EDICT_TO_PROG (ed));
		if (qc::VR_AxeStick_IsStuck (e) == 0.0f)
			continue;
		qc::VR_Embed_DropHands (e, Str::engine ("bayonet3 test"));
		bi::remove (e);
	}
}

void finish ()
{
	QCPP_VM ();
	const Ent p (bt.player);
	if (p)
	{
		p.set (&qfields::flags, bt.flags0);
		qc::VRSetHandEmpty (p, handMain);
		qc::VRSetHandEmpty (p, handOff);
	}
	Cvar_SetValue ("sv_gravity", bt.gravity0);
	Cvar_SetValue ("vr_hit_stagger", bt.stagger0);
	Cvar_SetValue ("vr_melee_push", bt.push0);
	G->vr_et_m = G->world;
	removeEnt (bt.grunt);
	removeEnt (bt.bayonet);
	bt = Bayonet3Test {};
	qc::VR_Test_Verdict ();
}

void to (Step s)
{
	bt.step = s;
	bt.frames = 0;
	bt.stepStart = game::glob<QG_VIEW> ().time;
}

Ent newBayonet ()
{
	QCPP_VM ();
	const Ent b = bi::spawn ();
	const Ent was = G->self;
	G->self = b;
	qc::vr_bayonet (b);
	G->self = was;
	bt.bayonet = b.ofs ();
	return b;
}

// bayonet6: his level forward, and how far a box reaches along it from its origin (a box's half along that line)
glm::vec3 levelForward ()
{
	QCPP_VM ();
	const Ent p (bt.player);
	bi::makevectors (glm::vec3 (0.0f, p->angles.y, 0.0f));
	return G->v_forward;
}

float boxAlong (const Ent& e, const glm::vec3& fw)
{
	return za::fabs (fw.x) * e->maxs.x + za::fabs (fw.y) * e->maxs.y;
}

// bayonet6: the gap between his box and target `m`'s along his forward (the test's 0 was origin to origin 32 units,
// a grunt's box; the training dummy's box is narrower, so 32 left it 4 units off him: not hugged)
float boxGap (const Ent& m)
{
	const Ent p (bt.player);
	const glm::vec3 fw = levelForward ();
	return glm::dot (m->origin - p->origin, fw) - boxAlong (p, fw) - boxAlong (m, fw);
}

// target `m` put `gap` units past his box, straight ahead, at its own height
void placeAhead (const Ent& m, float gap)
{
	QCPP_VM ();
	const Ent p (bt.player);
	const glm::vec3 fw = levelForward ();
	glm::vec3 at = p->origin + fw * (boxAlong (p, fw) + boxAlong (m, fw) + gap);
	at.z = m->origin.z;
	bi::setorigin (m, at);
}

// bayonet6: the training dummy (vr_dummy, a grunt by default) ahead of him as the map's stands, facing him or with its
// back to him (`away`: his flat test hugged it from any side; from behind a level swing missed it)
Ent newDummy (bool away)
{
	QCPP_VM ();
	const Ent p (bt.player);
	const glm::vec3 fw = levelForward ();
	const Ent d = bi::spawn ();
	d.set (&qfields::classname, Str::engine ("monster_army"));
	bi::setorigin (d, p->origin + fw * 64.0f);
	d.set (&qfields::angles, glm::vec3 (0.0f, p->angles.y + (away ? 0.0f : 180.0f), 0.0f));
	const game::SelfScope selfScope {d};
	qc::vr_dummy ();
	return d;
}

void begin ()
{
	QCPP_VM ();
	qc::VR_Test_BeginFlags (Str::engine ("bayonet3"), 1.0f);
	bt.started = G->time;
	qvr::srvrandom::seedNow (randomSeed);
	bt.player = Ent (EDICT_TO_PROG (EDICT_NUM (1))).ofs ();
	const Ent p (bt.player);
	bt.flags0 = p->flags;
	bt.yaw0 = p->v_angle.y;
	bt.gravity0 = Cvar_VariableValue ("sv_gravity");
	bt.stagger0 = Cvar_VariableValue ("vr_hit_stagger");
	bt.push0 = Cvar_VariableValue ("vr_melee_push");
	p.set (&qfields::flags, (float)((int)bt.flags0 | flGodNotarget));
	Cvar_Set ("vr_hit_stagger", "0");
	Cvar_Set ("vr_melee_push", "0");
	Cvar_Set ("sv_gravity", "0"); // (the bayonet floats where he looks until the grab pulls it)
	check (p->vr_flatscreen != 0.0f, "flat-screen play (run with -flatscreenmode)");
	qc::VRSetHandEmpty (p, handMain);
	qc::VRSetHandEmpty (p, handOff);
	to (Step::GrabPlace);
}

void grabPlace ()
{
	QCPP_VM ();
	const Ent p (bt.player);
	if (bt.grabCase == 0)
	{
		if (bt.frames == 1)
			qc::VR_FFX_LookAt (p, newBayonet ());
		if (bt.frames == 3)
		{
			Cbuf_AddText ("vr_flat_fg_press\n");
			to (Step::GrabFly);
		}
		return;
	}
	if (bt.grabCase >= grabFixed)
	{
		// (bayonet7: the sweep's: lying ahead and to a side, turned, the crosshair put on it once it has landed)
		const GrabSweep& g = grabSweep[bt.grabCase - grabFixed];
		if (bt.frames == 1)
		{
			Cvar_SetValue ("sv_gravity", bt.gravity0);
			bt.turned = false;
			if (g.off)
				qc::VR_EH_Give (p, widShotgun, 0.0f);
			p.set (&qfields::angles, glm::vec3 (lookDown, bt.yaw0, 0.0f));
			p.set (&qfields::fixangle, 1.0f);
			bi::makevectors (glm::vec3 (0.0f, bt.yaw0, 0.0f));
			const Ent b = newBayonet ();
			bi::setorigin (b, p->origin + G->v_forward * g.ahead + G->v_right * g.side + glm::vec3 (0.0f, 0.0f, -20.0f));
			b.set (&qfields::angles, glm::vec3 (0.0f, bt.yaw0 + g.yaw, g.roll));
		}
		if (bt.frames == floorSettle - 8)
		{
			// (landed: the crosshair on its middle, his view turned onto it)
			const Ent b (bt.bayonet);
			const glm::vec3 d = b->origin + (b->mins + b->maxs) * 0.5f - qc::VRGetHeadPos (p);
			const float yaw = glm::degrees (za::atan2 (d.y, d.x));
			const float pitch = glm::degrees (za::atan2 (-d.z, za::sqrt (d.x * d.x + d.y * d.y)));
			p.set (&qfields::angles, glm::vec3 (pitch, yaw, 0.0f));
			p.set (&qfields::fixangle, 1.0f);
		}
		if (bt.frames == floorSettle)
		{
			Cbuf_AddText ("vr_flat_fg_press\n");
			to (Step::GrabFly);
		}
		return;
	}
	// (the second: lying on the floor ahead, as his were, looked down at: fixangle turns his view onto it; bayonet5, the
	// third: one lying within the hand's reach taken by H's grab, impulse 96: his take, the checklist's "H")
	const bool byH = bt.grabCase == grabCaseH;
	if (bt.frames == 1)
	{
		Cvar_SetValue ("sv_gravity", bt.gravity0);
		p.set (&qfields::angles, glm::vec3 (byH ? lookDownH : lookDown, p->v_angle.y, 0.0f));
		p.set (&qfields::fixangle, 1.0f);
		bi::makevectors (glm::vec3 (0.0f, p->v_angle.y, 0.0f));
		const Ent b = newBayonet ();
		bi::setorigin (b, p->origin + G->v_forward * (byH ? floorAheadH : floorAhead) + glm::vec3 (0.0f, 0.0f, -20.0f));
	}
	if (byH && bt.frames == floorSettle - 8)
		qc::VR_FFX_LookAt (p, Ent (bt.bayonet)); // (landed: the crosshair on it, H's ray)
	if (bt.frames == floorSettle)
	{
		Cbuf_AddText (byH ? "impulse 96\n" : "vr_flat_fg_press\n");
		to (Step::GrabFly);
	}
}

void grabFly ()
{
	QCPP_VM ();
	const Ent p (bt.player);
	const Ent b (bt.bayonet);
	if (bt.grabCase >= grabFixed && !bt.turned && grabSweep[bt.grabCase - grabFixed].turn != 0.0f &&
	    glm::dot (b->velocity, b->velocity) > 50.0f * 50.0f)
	{
		// (bayonet7: his view turned once it flies, as his mouse does; not before: the grab goes where the crosshair is)
		bt.turned = true;
		p.set (&qfields::angles, glm::vec3 (p->v_angle.x, p->v_angle.y + grabSweep[bt.grabCase - grabFixed].turn, 0.0f));
		p.set (&qfields::fixangle, 1.0f);
	}
	if (qc::VR_Carry_Held (p, handMain) == b)
		bt.hand = handMain;
	else if (qc::VR_Carry_Held (p, handOff) == b)
		bt.hand = handOff;
	else
		return;
	Con_Printf ("bayonet3: force grabbed into the %s hand after %d frames\n", bt.hand == handMain ? "main" : "off", bt.frames);
	to (Step::GrabSettle);
}

// counted frames for the hand to close, then the check asked (vr_carry_check runs in the console's buffer: read next frame)
void settle (Step next)
{
	if (bt.frames < settleFrames)
		return;
	Cbuf_AddText (Cvar_VariableValue ("scratch1") != 0.0f ? "vr_carry_check\nscreenshot\n" : "vr_carry_check\n");
	to (next);
}

void grabRead ()
{
	QCPP_VM ();
	if (bt.frames < 2)
		return;
	const Ent p (bt.player);
	const Ent b (bt.bayonet);
	const bool held = qc::VR_Carry_Held (p, bt.hand) == b;
	#ifndef QVR_DEDICATED
	bt.grabGap = qvr::viewprobes::lastCarryCheckGap (bt.hand == handMain ? 1 : 0);
	const float handle = qvr::viewprobes::lastCarryCheckHandle (bt.hand == handMain ? 1 : 0);
	#endif
	const char* what = bt.grabCase == 0           ? "floating"
	                   : bt.grabCase == grabCaseH ? "lying on the floor, H"
	                                              : "lying on the floor";
	if (bt.grabCase >= grabFixed)
	{
		const GrabSweep& g = grabSweep[bt.grabCase - grabFixed];
		what = va ("lying %g ahead %g aside turned %g/%g, %s hand, the view turned %g",
		           g.ahead,
		           g.side,
		           g.yaw,
		           g.roll,
		           g.off ? "off" : "main",
		           g.turn);
	}
	const char* how = bt.grabCase == grabCaseH ? "H-grabbed" : "force-grabbed";
	#ifdef QVR_DEDICATED
	Con_Printf ("bayonet3: %s (%s): held %d, grip measurements skipped (requires local viewer)\n", how, what, held);
	#else
	Con_Printf ("bayonet3: %s (%s): held %d, fist gap %.2f cm, handle %.2f cm off the grip\n", how, what, held, bt.grabGap, handle);
	#endif
	Con_Printf ("bayonet3: angles: bayonet %.1f %.1f %.1f at %.1f %.1f %.1f off him, him %.1f %.1f, view %.1f %.1f\n",
	            b->angles.x,
	            b->angles.y,
	            b->angles.z,
	            b->origin.x - p->origin.x,
	            b->origin.y - p->origin.y,
	            b->origin.z - p->origin.z,
	            p->angles.x,
	            p->angles.y,
	            p->v_angle.x,
	            p->v_angle.y);
	check (held, va ("grab: the %s bayonet (%s) stays in the hand", how, what));
	#ifndef QVR_DEDICATED
	check (bt.grabGap <= gapTolerance, va ("grab: the fist closes on the %s bayonet (%s; within 1 cm)", how, what));
	check (handle <= handleTolerance, va ("grab: the %s bayonet's handle in the fist (%s; within 1 cm)", how, what));
	#endif
	if (bt.grabCase >= grabFixed && grabSweep[bt.grabCase - grabFixed].off)
	{
		qc::VRSetHandEmpty (p, handMain);
		qc::W_SetCurrentAmmoFor (p, handMain);
	}
	if (bt.grabCase == grabCaseH)
	{
		// (bayonet5: H's grab let go of, as H again would)
		const game::SelfScope selfScope {p};
		qc::VR_FlatGrab_ReleaseAll ();
	}
	removeEnt (bt.bayonet);
	qc::VRSetHandEmpty (p, handMain);
	qc::VRSetHandEmpty (p, handOff);
	if (++bt.grabCase < grabCount)
	{
		to (Step::GrabPlace);
		return;
	}
	// the plain take next: the same kind of bayonet put in the main hand as a grip takes one
	p.set (&qfields::angles, glm::vec3 (0.0f, bt.yaw0, 0.0f));
	p.set (&qfields::fixangle, 1.0f);
	const Ent nb = newBayonet ();
	bi::setorigin (nb, p->handpos);
	qc::VR_Carry_Start (p, handMain, nb);
	to (Step::TakeSettle);
}

void takeRead ()
{
	QCPP_VM ();
	if (bt.frames < 2)
		return;
	#ifdef QVR_DEDICATED
	Con_Printf ("bayonet3: taken: fist gap check skipped on dedicated host (requires local viewer)\n");
	#else
	const float gap = qvr::viewprobes::lastCarryCheckGap (1);
	Con_Printf ("bayonet3: taken: fist gap %.2f cm (the force grab's %.2f)\n", gap, bt.grabGap);
	check (gap <= gapTolerance, "take: the fist closes on a bayonet taken by the grip (gap within 1 cm)");
	#endif
	Cvar_SetValue ("sv_gravity", bt.gravity0);
	to (Step::StabSpawn);
}

void stabSpawn ()
{
	QCPP_VM ();
	const Ent p (bt.player);
	if (bt.frames == 1)
	{
		// a fresh bayonet in the main hand each case (the last stab may have left it stuck in its grunt), its grunt gone
		// with whatever is stuck in him (bayonet4: a dagger left stuck in the last one, or given while a grunt already stood
		// in its reach, stuck from the hand's rest: the next case's blow then struck nothing; read as run-to-run variance)
		removeEnt (bt.bayonet);
		removeStuck ();
		removeEnt (bt.grunt);
		qc::VRSetHandEmpty (p, handMain);
		// (its drawn model too, as the game's own emptying does: testdebt5. Without it the last case's weapon stayed the
		// hand's model, STAT_WEAPON, when the game had not emptied the hand itself (the axe's late blow at 8 units, not stuck),
		// and the client read the bayonet's fist as holding it: V's empty-hand overhand blow, no prop in the fist)
		qc::W_SetCurrentAmmoFor (p, handMain);
		const int k = stabKind ();
		if (k == kindDagger || k == kindDaggerLmb)
			qc::VR_EH_Give (p, widSword, qc::VR_DG_Flags ());
		else if (k == kindSwordLmb || k == kindSwordV)
			qc::VR_EH_Give (p, widSword, 0.0f);
		else if (k == kindAxeLmb)
			qc::VR_EH_Give (p, widAxe, 0.0f);
		else if (k == kindGunV)
		{
			// (the shotgun with its bayonet on, as test 45 gives it)
			qc::VRSetEntWeapon (p, handMain, widShotgun);
			qc::VRSetEntWeaponFlags (p, handMain, 0.0f);
			qc::VRSetEntWeaponInst (p, handMain, qc::WeaponInst_New (0.0f));
			const Ent rec (qc::VRGetEntWeaponInst (p, handMain));
			rec.set (&qfields::wi_attach, attBayonet);
			p.set (&qfields::weaponmodel, qc::VR_Attach_HandModel (p, handMain));
			p.set (&qfields::ammo_shells, 50.0f);
			qc::W_SetCurrentAmmoFor (p, handMain);
		}
		else
		{
			const Ent nb = newBayonet ();
			bi::setorigin (nb, p->handpos);
			qc::VR_Carry_Start (p, handMain, nb);
		}
		return;
	}
	if (bt.frames == settleFrames)
	{
		// (the grunt put in front once the hand holds it still: never onto a blade on its way in)
		const StabCase c = stabNow ();
		const Ent m = c.target == targetGrunt ? qc::VR_ET_Grunt (64.0f) : newDummy (c.target == targetDummyAway);
		placeAhead (m, c.gap);
		bt.grunt = m.ofs ();
		if (c.target == targetGrunt)
			G->vr_et_m = m; // (VR_PE_HoldStill keeps him where he stands, his think put off)
		return;
	}
	if (bt.frames < settleFrames + gruntSettle)
		return;
	const Ent m (bt.grunt);
	if (stabNow ().target == targetGrunt)
		m.set (&qfields::health, gruntHealth);
	bt.h0 = targetLeft (m);
	bt.blows0 = G->vr_melee_blows;
	const int k = stabKind ();
	const bool lmb = k == kindLmb || k == kindDaggerLmb || k == kindSwordLmb || k == kindAxeLmb;
	// (thrustpose2: the probed case's blow runs the alias bayonet3_probe first when there is one: tunables set for that
	// blow alone, the cases before it as with none, so what they left in the world is the same)
	const bool probed = static_cast<int> (Cvar_VariableValue ("scratch2")) == bt.stabCase + 1;
	if (probed && Cmd_AliasExists ("bayonet3_probe"))
		Cbuf_AddText ("bayonet3_probe\n");
	Cbuf_AddText (lmb ? "vr_flat_punch main\n" : "vr_flat_punch v\n");
	if (probed)
		bt.probeFrame = 0;
	to (Step::StabBlow);
}

void stabBlow ()
{
	QCPP_VM ();
	const Ent p (bt.player);
	const Ent m (bt.grunt);
	const bool alive = bt.grunt && !m.ed ()->free;
	const float hurt = alive ? bt.h0 - targetLeft (m) : 0.0f;
	const float blows = G->vr_melee_blows - bt.blows0;
	if (Cvar_VariableValue ("developer") >= 2.0f && bt.frames <= 48 && bt.frames % 2 == 0)
	{
		// (developer 2: the hand as the server has it, off his origin, and its speed: the blow's way)
		Con_Printf ("bayonet3: frame %d, the hand %.0f %.0f %.0f off him, %.0f u/s\n",
		            bt.frames,
		            p->handpos.x - p->origin.x,
		            p->handpos.y - p->origin.y,
		            p->handpos.z - p->origin.z,
		            za::sqrt (glm::dot (p->handvel, p->handvel)));
	}
	if (bt.frames == 24 && Cvar_VariableValue ("scratch1") != 0.0f)
		Cbuf_AddText ("screenshot\n"); // (the blow at its strike's end: the review strip)
	if (!(blows > 0.0f && hurt > 0.0f) && bt.frames < blowFrames)
		return;
	// (bayonet7b: the blow's thing as it landed; its blade given stickFrames more to go in: VR_Embed_Wait tries again as
	// it comes on, so the stuck read the moment it hurt missed most that went in a few frames later)
	bt.hurt = hurt;
	bt.blowAt = bt.frames;
	bt.thing = blows > 0.0f ? qc::VR_Blow (p, handMain)->mh_thing : -1.0f;
	to (Step::StabStick);
}

// anything stuck in the world (the loose bayonet, a stabbed weapon: removeStuck's)
bool anyStuck ()
{
	QCPP_VM ();
	for (int i = 2; i < qcvm->num_edicts; i++)
	{
		edict_t* ed = EDICT_NUM (i);
		if (!ed->free && qc::VR_AxeStick_IsStuck (Ent (EDICT_TO_PROG (ed))) != 0.0f)
			return true;
	}
	return false;
}

void stabStick ()
{
	QCPP_VM ();
	const Ent m (bt.grunt);
	const bool alive = bt.grunt && !m.ed ()->free;
	const int k = stabKind ();
	const bool landed = bt.hurt > 0.0f && bt.thing >= 0.0f;
	const bool stuck = anyStuck ();
	if (landed && !stuck && bt.frames < stickFrames)
		return;
	const StabCase c = stabNow ();
	const char* who = targetNames[c.target];
	const float gap = alive ? boxGap (m) : -1.0f;
	const char* how = kindNames[k];
	Con_Printf (
	    "bayonet3: %s, %s %.1f units past his box (placed at %g): hurt %g after %d frames, %g melee blows, stuck %d "
	    "(%d frames on), thing %g\n",
	    how,
	    who,
	    gap,
	    c.gap,
	    bt.hurt,
	    bt.blowAt,
	    G->vr_melee_blows - bt.blows0,
	    stuck ? 1 : 0,
	    bt.frames,
	    bt.thing);
	// (bayonet4: checked 0 to 16 units: V's thrust with the loose bayonet and with the dagger, the left button's swing
	// with the loose bayonet; bayonet5: the swing at 16 too, its whole arc leaning in to him, vr_flat_melee_lunge;
	// bayonet6: every melee weapon's swing, and the training dummy, point-blank)
	check (landed, va ("stab: %s lands a melee blow that hurts %s %g units past his box", how, who, c.gap));
	// bayonet7b (his flat note vrtesthall_2026-12-04_10-38-30): a blade's blow is the blade's, never the fist's punch
	if (bladeKind (k))
	{
		bt.bladeBlows++;
		bt.bladeOk += bt.thing == mthingSword ? 1 : 0;
		check (bt.thing == mthingSword,
		       va ("stab: %s at %s %g units past his box strikes as a blade (thing %g)", how, who, c.gap, bt.thing));
	}
	if (stabKindSticks (k))
	{
		bt.stabs++;
		bt.stabsStuck += stuck ? 1 : 0;
	}
	bt.stabCase++;
	if (bt.stabCase >= stabCount)
	{
		Con_Printf ("bayonet3: blade blows %d of %d struck as blades; V's stabs stuck %d of %d\n",
		            bt.bladeOk,
		            bt.bladeBlows,
		            bt.stabsStuck,
		            bt.stabs);
		check (bt.stabsStuck >= stabStuckShare * bt.stabs,
		       va ("stab: V's stabs (loose bayonet, dagger, sword, bayonet shotgun) stick, %d of %d (at least 95%%)",
		           bt.stabsStuck,
		           bt.stabs));
	}
	if (bt.stabCase >= stabCount)
	{
		finish ();
		return;
	}
	to (Step::StabSpawn);
}
} // namespace

namespace qc
{
void VR_Bayonet3Test_Start ()
{
	bt = Bayonet3Test {};
	bt.started = game::glob<QG_VIEW> ().time;
	bt.step = Step::Waiting;
}

void VR_Bayonet3Test_Frame ()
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
			bt = Bayonet3Test {};
			Con_Printf ("bayonet3: 0 passed, 1 failed (timed out: no player in the game)\n");
		}
		return;
	}
	const Ent was = G->self;
	G->self = Ent (bt.player);
	qc::VR_PE_HoldStill ();
	bt.frames++;
	// (thrustpose: scratch2 N, case N - 1's arms as drawn every 3 frames of its blow, through its way back:
	// vr_flat_pose_probe's "flatpose: fK" lines)
	if (bt.probeFrame >= 0)
	{
		if (bt.probeFrame % 3 == 0)
			Cbuf_AddText (va ("vr_flat_pose_probe f%d\n", bt.probeFrame));
		bt.probeFrame = bt.probeFrame < 51 ? bt.probeFrame + 1 : -1;
	}
	if (G->time > bt.stepStart + giveUp)
	{
		Con_Printf ("bayonet3: timed out at step %d (case %d)\n", (int)bt.step, bt.stabCase);
		check (false, "timed out");
		G->self = was;
		finish ();
		return;
	}
	switch (bt.step)
	{
		case Step::GrabPlace:
			grabPlace ();
			break;
		case Step::GrabFly:
			grabFly ();
			break;
		case Step::GrabSettle:
			settle (Step::GrabRead);
			break;
		case Step::GrabRead:
			grabRead ();
			break;
		case Step::TakeSettle:
			settle (Step::TakeRead);
			break;
		case Step::TakeRead:
			takeRead ();
			break;
		case Step::StabSpawn:
			stabSpawn ();
			break;
		case Step::StabBlow:
			stabBlow ();
			break;
		case Step::StabStick:
			stabStick ();
			break;
		default:
			break;
	}
	G->self = was;
}
} // namespace qc
#endif // QVR_TESTS
