// vr_bayonet3_test.cpp -- vr_systems_test 87 (bayonet3, ROUND26.md "bayonet3"; his flat note vrtesthall_2026-12-03_23-40-45):
// the loose bayonet (vr_bayonet, a prop) in flat-screen play. Run with -flatscreenmode on any open floor (vrtesthall).
//   grab     a loose bayonet floating where he looks, then one lying on the floor ahead (his view turned down onto it),
//            each taken by the force grab (vr_flat_fg_press): once the hand has closed on it (counted frames), the
//            drawn fist's gap to it (vr_carry_check) within 1 cm; the handle in the grip channel (developer 1's "grip:")
//   take     the same bayonet put into the hand as a hand's grip takes one (VR_Carry_Start): the yardstick, within 1 cm
//   stab     the bayonet in the main hand, a grunt 0, 4 and 8 units past his box (ahead 32, 36, 40): the left button's
//            blow (vr_flat_punch main) lands at 0 and 4; V's (vr_flat_punch v) and the dagger's V read out only (open)
// Runs over frames (VR_Bayonet3Test_Frame, from VR_SysTest_Frame) and ends on its verdict line ("bayonet3: N passed,
// M failed"); a step's give-up after giveUp seconds of game time is a FAIL "timed out". Written on game_ent.h. A test
// file: built only with the tests (QVR_TESTS).
#include "game_rt.h"
#include "decls/vr.h"
#include "decls/vr_carry.h"
#include "decls/vr_embed.h"
#include "decls/vr_util.h"
#include "game_fields.h"
#include "game_ent.h"
#include "gview/vr_bayonet3_test.h"
#include "common.h"
#include "console.h"
#include "cmd.h"
#include "cvar.h"
#include "../vr/vr_held.hpp"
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
constexpr float aheads[] {32.0f, 36.0f, 40.0f}; // origin to origin: his box and the grunt's 0, 4 and 8 units apart
constexpr int aheadCount = 3;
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
};

struct Bayonet3Test
{
	Step step = Step::Idle;
	float started = 0.0f, stepStart = 0.0f;
	int player = 0, bayonet = 0, grunt = 0, frames = 0;
	float flags0 = 0.0f, gravity0 = 0.0f, stagger0 = 0.0f, push0 = 0.0f;
	float hand = 1.0f; // the hand that took it
	float grabGap = 999.0f;
	int stabCase = 0; // aheads[stabCase / 2], V when even, the left button when odd
	float h0 = 0.0f, blows0 = 0.0f;
	int grabCase = 0; // 0 floating where he looks, 1 lying on the floor ahead
};
constexpr float lookDown = 35.0f; // degrees: his view down at the lying one
constexpr float floorAhead = 64.0f; // units ahead the lying one is put (under the view's ray at 35 degrees down)
constexpr int floorSettle = 36; // frames for it to land and his view to turn
Bayonet3Test bt;

// each distance's blows: the loose bayonet by V and by the left button, the dagger by V (the yardstick: a weapon's blow)
constexpr int kindV = 0, kindLmb = 1, kindDagger = 2, kindCount = 3;
constexpr const char* kindNames[kindCount] {"V's loose bayonet stab", "the left button's loose bayonet blow", "V's dagger stab"};
constexpr float widSword = 13.0f; // WID_SWORD (the dagger: VR_DG_Flags)

int stabKind ()
{
	return bt.stabCase % kindCount;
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

void begin ()
{
	QCPP_VM ();
	qc::VR_Test_BeginFlags (Str::engine ("bayonet3"), 1.0f);
	bt.started = G->time;
	qvr::srvrandom::seedNow (randomSeed);
	bt.player = Ent (EDICT_TO_PROG (EDICT_NUM (1))).ofs ();
	const Ent p (bt.player);
	bt.flags0 = p->flags;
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
	// (the second: lying on the floor ahead, as his were, looked down at: fixangle turns his view onto it)
	if (bt.frames == 1)
	{
		Cvar_SetValue ("sv_gravity", bt.gravity0);
		p.set (&qfields::angles, glm::vec3 (lookDown, p->v_angle.y, 0.0f));
		p.set (&qfields::fixangle, 1.0f);
		bi::makevectors (glm::vec3 (0.0f, p->v_angle.y, 0.0f));
		const Ent b = newBayonet ();
		bi::setorigin (b, p->origin + G->v_forward * floorAhead + glm::vec3 (0.0f, 0.0f, -20.0f));
	}
	if (bt.frames == floorSettle)
	{
		Cbuf_AddText ("vr_flat_fg_press\n");
		to (Step::GrabFly);
	}
}

void grabFly ()
{
	QCPP_VM ();
	const Ent p (bt.player);
	const Ent b (bt.bayonet);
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
	bt.grabGap = qvr::held::lastCarryCheckGap (bt.hand == handMain ? 1 : 0);
	const char* what = bt.grabCase == 0 ? "floating" : "lying on the floor";
	Con_Printf ("bayonet3: force grabbed (%s): held %d, fist gap %.2f cm\n", what, held, bt.grabGap);
	check (held, va ("grab: the force-grabbed bayonet (%s) stays in the hand", what));
	check (bt.grabGap <= gapTolerance, va ("grab: the fist closes on the force-grabbed bayonet (%s; within 1 cm)", what));
	removeEnt (bt.bayonet);
	qc::VRSetHandEmpty (p, handMain);
	qc::VRSetHandEmpty (p, handOff);
	if (++bt.grabCase < 2)
	{
		to (Step::GrabPlace);
		return;
	}
	// the plain take next: the same kind of bayonet put in the main hand as a grip takes one
	p.set (&qfields::angles, glm::vec3 (0.0f, p->v_angle.y, 0.0f));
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
	const float gap = qvr::held::lastCarryCheckGap (1);
	Con_Printf ("bayonet3: taken: fist gap %.2f cm (the force grab's %.2f)\n", gap, bt.grabGap);
	check (gap <= gapTolerance, "take: the fist closes on a bayonet taken by the grip (gap within 1 cm)");
	Cvar_SetValue ("sv_gravity", bt.gravity0);
	to (Step::StabSpawn);
}

void stabSpawn ()
{
	QCPP_VM ();
	if (bt.frames == 1)
	{
		// a fresh bayonet in the main hand each case (the last stab may have left it stuck in its grunt)
		const Ent p (bt.player);
		removeEnt (bt.bayonet);
		removeEnt (bt.grunt);
		qc::VRSetHandEmpty (p, handMain);
		if (stabKind () == kindDagger)
			qc::VR_EH_Give (p, widSword, qc::VR_DG_Flags ());
		else
		{
			const Ent nb = newBayonet ();
			bi::setorigin (nb, p->handpos);
			qc::VR_Carry_Start (p, handMain, nb);
		}
		const Ent m = qc::VR_ET_Grunt (aheads[bt.stabCase / kindCount]);
		bt.grunt = m.ofs ();
		G->vr_et_m = m; // (VR_PE_HoldStill keeps him where he stands, his think put off)
		return;
	}
	if (bt.frames < gruntSettle)
		return;
	const Ent m (bt.grunt);
	m.set (&qfields::health, gruntHealth);
	bt.h0 = gruntHealth;
	bt.blows0 = G->vr_melee_blows;
	Cbuf_AddText (stabKind () == kindLmb ? "vr_flat_punch main\n" : "vr_flat_punch v\n");
	to (Step::StabBlow);
}

void stabBlow ()
{
	QCPP_VM ();
	const Ent p (bt.player);
	const Ent m (bt.grunt);
	const bool alive = bt.grunt && !m.ed ()->free;
	const float hurt = alive ? bt.h0 - m->health : 0.0f;
	const float blows = G->vr_melee_blows - bt.blows0;
	if (bt.frames == 24 && Cvar_VariableValue ("scratch1") != 0.0f)
		Cbuf_AddText ("screenshot\n"); // (the blow at its strike's end: the review strip)
	if (!(blows > 0.0f && hurt > 0.0f) && bt.frames < blowFrames)
		return;
	const float ahead = aheads[bt.stabCase / kindCount];
	const glm::vec3 d = alive ? m->origin - p->origin : glm::vec3 (0.0f);
	const float gap = za::sqrt (d.x * d.x + d.y * d.y) - 32.0f;
	const char* how = kindNames[stabKind ()];
	Con_Printf ("bayonet3: %s, the grunt %.1f units past his box (ahead %g): hurt %g after %d frames, %g melee blows\n",
	            how,
	            gap,
	            ahead,
	            hurt,
	            bt.frames,
	            G->vr_melee_blows - bt.blows0);
	// (Checked: the left button's swing within 4 units, which lands today. Read out only, the open item (ROUND26
	// "bayonet3"): V with the loose bayonet swings as the left button does and misses past 0 units; the dagger given at
	// point-blank sticks in him from the hand's rest before V; 8 units out the swing lands or not run to run.)
	if (stabKind () == kindLmb && ahead <= 36.0f)
		check (hurt > 0.0f && blows > 0.0f,
		       va ("stab: %s lands a melee blow that hurts a grunt %g units past his box", how, ahead - 32.0f));
	else
		Con_Printf ("bayonet3: INFO (not checked) %s at %g units: %s\n",
		            how,
		            ahead - 32.0f,
		            hurt > 0.0f && blows > 0.0f ? "lands" : "misses");
	bt.stabCase++;
	if (bt.stabCase >= aheadCount * kindCount)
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
		default:
			break;
	}
	G->self = was;
}
} // namespace qc
#endif // QVR_TESTS
