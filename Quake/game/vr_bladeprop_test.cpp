// vr_bladeprop_test.cpp -- vr_systems_test 56 (sysauditB, archive/ROUND26.md "Systems audit, part B"): a blade carried in the hand
// as a prop (the loose bayonet, vr_bayonet) stabs, stays in and comes out by the hand weapon's one path (VR_Embed_Blow,
// _Try, _Free), not only when thrown (wpnany). Any open floor; VR (the mock hand's stab, VR_EH_Blow's states).
//   stab    the bayonet carried in the main hand, the mock hand's stab into a grunt's chest: it is stuck in him, the hand
//           holds it stuck (VR_HOLD_EMBED: VR_EH_Blade), no longer carried, he is hurt
//   let go  the grip opened: the hand is off it, it stays in him
//   regrip  the grip closed on it again: the hand holds it stuck (VR_Embed_Grip, a stuck weapon's way), not carried while
//           the engine still pins it in him (VR_Carry_Handtouch took a stuck prop as if lying: 4/1 without the fix)
//   pull    the hand pulled back along the stab: it comes out, carried in the hand again (not stuck, not lying)
//   dagger  (sysweap, B Embed 15) the dagger's same stab into a fresh grunt: the bayonet's stab did about half its damage
// Runs over frames (VR_BladePropTest_Frame, from VR_SysTest_Frame) and ends on its verdict line
// ("bladeprop: N passed, M failed"). Written on game_ent.h. A test file: built only with the tests (QVR_TESTS).
#include "game_rt.h"
#include "decls/vr.h"
#include "decls/vr_carry.h"
#include "decls/vr_embed.h"
#include "decls/vr_util.h"
#include "gview/vr_bladeprop_test.h"
#include "game_fields.h"
#include "game_ent.h"
#include "common.h"
#include "console.h"
#include "cmd.h"
#include "cvar.h"
#include "../vr/vr_srvrandom.hpp"

#ifdef QVR_TESTS

namespace
{
namespace bi = game::bi;
using game::Ent;
using game::Str;

constexpr float giveUp = 16.0f; // s of game time the test may take (the dagger's stab after: sysweap)
constexpr float stabSpeed = 6.0f; // m/s: the mock hand's stab (propbayonet's)
constexpr float handMain = 1.0f; // QC cVR_MainHand
constexpr int flGodNotarget = 64 | 128; // FL_GODMODE | FL_NOTARGET
constexpr float gruntHealth = 1000.0f; // stabbed, never killed
constexpr int pullFrames = 216; // frames the pull may take to free it
constexpr float pullBack = 48.0f; // units the hand pulls back along the stab (holdpoint's)
constexpr int letGoFrames = 72; // frames the hand may take to let go, or to take it again
constexpr int regripAfter = 6; // frames after the let-go the grip closes again
constexpr za::U64 randomSeed = 56; // QC's random() from here at the start (a deterministic run)

enum class Step
{
	Idle,
	Waiting, // asked: until your client is in the game
	Stab, // the mock hand's stab (VR_EH_Blow's states); the bayonet put in the hand as it closes
	LetGo, // the grip let go: until the hand is off it
	Regrip, // gripped again: until the hand holds it
	Pull, // pulled back along the stab: until it is free
	Dagger, // sysweap (B Embed 15): the dagger's same stab into a fresh grunt, its damage the yardstick
};

struct BladePropTest
{
	Step step = Step::Idle;
	float started = 0.0f;
	int player = 0, bayonet = 0, frames = 0;
	float flat0 = 0.0f, flags0 = 0.0f, stagger0 = 0.0f, push0 = 0.0f, embed0 = 0.0f;
	glm::vec3 onHandle {0.0f}; // the tracked hand as the stab ended, on the stuck handle (the regrip's place)
	float bayonetHurt = 0.0f; // the loose bayonet's stab's damage (the dagger's step compares)
	float blows0 = 0.0f; // vr_melee_blows as a stab began (its blow is the next one)
	float before = 0.0f; // the grunt's health the frame before the stab's blow landed
};
// sysweap (B Embed 15): the loose bayonet's held stab about half the dagger's, as its throw is (14.7 vs 31.8: 0.46)
constexpr float stabRatioLow = 0.36f, stabRatioHigh = 0.56f;
constexpr float swordWid = 13.0f; // WID_SWORD (the dagger: VR_DG_Flags)
BladePropTest bp;

// sysbayonet (B Embed 15): the stab's own damage. (Measured against gruntHealth it read about 200 high for both blades:
// the grunt is at 800 by the blow, whatever was set as it spawned. Now the health just before the blow lands.)
void noteBefore (bool starting)
{
	QCPP_VM ();
	if (starting)
		bp.blows0 = G->vr_melee_blows;
	if (G->vr_et_m != G->world && G->vr_melee_blows == bp.blows0)
		bp.before = G->vr_et_m->health;
}

float stabHurt ()
{
	QCPP_VM ();
	return G->vr_et_m != G->world ? bp.before - G->vr_et_m->health : 0.0f;
}

void check (bool ok, const char* what)
{
	qc::VR_Test_Check (ok ? 1.0f : 0.0f, Str::engine (what));
}

void finish ()
{
	QCPP_VM ();
	const Ent p (bp.player);
	if (p)
	{
		p.set (&qfields::vr_flatscreen, bp.flat0);
		p.set (&qfields::flags, bp.flags0);
	}
	Cvar_SetValue ("vr_hit_stagger", bp.stagger0);
	Cvar_SetValue ("vr_melee_push", bp.push0);
	Cvar_SetValue ("vr_embed", bp.embed0);
	Cbuf_AddText ("-grabmain\nvr_test_handcontact 1 0\nvr_mock_hand_to_absolute 0\n");
	if (G->vr_et_m != G->world)
		bi::remove (G->vr_et_m);
	G->vr_et_m = G->world;
	const Ent b (bp.bayonet);
	if (b && !b.ed ()->free)
	{
		qc::VR_Carry_Forget (b);
		bi::remove (b);
	}
	G->vr_eh_givecmd = Str ();
	bp = BladePropTest {};
	qc::VR_Test_Verdict ();
}

// the loose bayonet taken into his main hand as carried (as a hand's grip takes one: VR_Carry_Start)
void giveBayonet ()
{
	QCPP_VM ();
	const Ent p (bp.player);
	const Ent b = bi::spawn ();
	const Ent was = G->self;
	G->self = b;
	qc::vr_bayonet (b);
	G->self = was;
	bi::setorigin (b, p->handpos);
	qc::VR_Carry_Start (p, handMain, b);
	bp.bayonet = b.ofs ();
}

void stabFrame ()
{
	QCPP_VM ();
	const Ent p (bp.player);
	const float was = G->vr_et_s;
	const float done = qc::VR_EH_Blow (0.0f, stabSpeed, 0.0f, 0.0f, G->time - G->vr_et_t0);
	if (was == 0.0f && G->vr_et_m != G->world)
		G->vr_et_m.set (&qfields::health, gruntHealth);
	if (was == 1.0f && G->vr_et_s == 2.0f)
		giveBayonet ();
	if (done == 0.0f)
	{
		noteBefore (was == 0.0f);
		return;
	}
	const Ent b (bp.bayonet);
	const bool alive = b && !b.ed ()->free;
	const Ent held = qc::VR_EH_Blade (game::self ());
	const bool carried = alive && qc::VR_Carry_Held (p, handMain) == b;
	const bool inHim = alive && qc::VR_AxeStick_InMonster (b) != 0.0f;
	const float hurt = stabHurt ();
	Con_Printf ("bladeprop: the carried bayonet stabbed: stuck in him %d, held stuck %d, still carried %d, the grunt hurt %g\n",
	            inHim,
	            held == b,
	            carried,
	            hurt);
	check (alive && inHim, "stab: the carried loose bayonet stabbed into a grunt stays in him");
	check (alive && held == b && !carried, "stab: the hand holds it stuck (an embedded blade), no longer carried");
	check (hurt > 0.0f, "stab: it hurts him");
	bp.bayonetHurt = hurt;
	if (!inHim || held != b)
	{
		finish ();
		return;
	}
	Cbuf_AddText ("-grabmain\n");
	bp.onHandle = p->handpos;
	bp.frames = 0;
	bp.step = Step::LetGo;
}

// the grip let go: until the hand is off it; it stays in him
void letGoFrame ()
{
	QCPP_VM ();
	const Ent p (bp.player);
	const bool off = qc::VR_EH_Blade (game::self ()).ofs () == 0;
	if (!off && bp.frames < letGoFrames)
		return;
	const Ent b (bp.bayonet);
	const bool stuck = b && !b.ed ()->free && qc::VR_AxeStick_IsStuck (b) != 0.0f;
	check (off && stuck && qc::VR_Carry_Held (p, handMain) != b, "let go: the hand is off it, it stays in him");
	if (!off || !stuck)
	{
		finish ();
		return;
	}
	bp.frames = 0;
	bp.step = Step::Regrip;
}

// gripped again where the hand let go of it (its handle): held stuck as a stuck weapon is (VR_Embed_Grip), not carried
// out of him at once with the engine still pinning it there
void regripFrame ()
{
	QCPP_VM ();
	const Ent p (bp.player);
	// (The mock hand still glides a few units on after the stab's end, off the handle onto his torso: back on the handle
	// first. Gripped there, the blade wins over his body under the same fist: vr_foegrab.cpp tryTake, fistOnStuckBlade.)
	if (bp.frames == 1)
		qc::VR_EH_HandTo (bp.onHandle, 0.05f);
	if (bp.frames == regripAfter)
		Cbuf_AddText ("+grabmain\n");
	const Ent b (bp.bayonet);
	const bool alive = b && !b.ed ()->free;
	const bool held = alive && qc::VR_EH_Blade (game::self ()) == b;
	const bool carried = alive && qc::VR_Carry_Held (p, handMain) == b;
	if (!held && !carried && bp.frames < regripAfter + letGoFrames)
		return;
	const bool stuck = alive && qc::VR_AxeStick_IsStuck (b) != 0.0f;
	Con_Printf ("bladeprop: gripped again: held stuck %d, carried %d, stuck %d\n", held, carried, stuck);
	check (held && stuck && !carried, "gripped again: held stuck in him (not carried while still pinned there)");
	if (!held)
	{
		finish ();
		return;
	}
	bp.frames = 0;
	bp.step = Step::Pull;
}

void pullFrame ()
{
	QCPP_VM ();
	const Ent p (bp.player);
	if (bp.frames == 1)
		qc::VR_EH_HandTo (p->handpos - G->vr_eh_fw * pullBack, 0.6f);
	const bool free = qc::VR_EH_Blade (game::self ()).ofs () == 0;
	if (!free && bp.frames < pullFrames)
		return;
	const Ent b (bp.bayonet);
	const bool alive = b && !b.ed ()->free;
	const bool carried = alive && qc::VR_Carry_Held (p, handMain) == b;
	const bool stuck = alive && qc::VR_AxeStick_IsStuck (b) != 0.0f;
	Con_Printf ("bladeprop: pulled back after %d frames: free %d, stuck %d, carried in the hand %d\n",
	            bp.frames,
	            free,
	            stuck,
	            carried);
	check (free && !stuck, "pull: pulled back along the stab, it comes out of him");
	check (carried, "pull: it comes out carried in the hand, as it went in");
	// the dagger's stab next: the bayonet and its grunt gone, the hand empty, the same draws
	Cbuf_AddText ("-grabmain\n");
	if (alive)
	{
		qc::VR_Carry_Forget (b);
		bi::remove (b);
	}
	bp.bayonet = 0;
	if (G->vr_et_m != G->world)
		bi::remove (G->vr_et_m);
	G->vr_et_m = G->world;
	qc::VRSetHandEmpty (p, handMain);
	G->vr_eh_givecmd = Str ();
	G->vr_eh_flags = qc::VR_DG_Flags ();
	qvr::srvrandom::seedNow (randomSeed);
	qc::VR_ET_To (0.0f);
	bp.frames = 0;
	bp.step = Step::Dagger;
}

// the dagger stabbed into a grunt as the bayonet was (the mock hand's same stab): the bayonet's damage about half its
void daggerFrame ()
{
	QCPP_VM ();
	const float was = G->vr_et_s;
	const float done = qc::VR_EH_Blow (swordWid, stabSpeed, 0.0f, 0.0f, G->time - G->vr_et_t0);
	if (was == 0.0f && G->vr_et_m != G->world)
		G->vr_et_m.set (&qfields::health, gruntHealth);
	if (done == 0.0f)
	{
		noteBefore (was == 0.0f);
		return;
	}
	const float hurt = stabHurt ();
	const float ratio = hurt > 0.0f ? bp.bayonetHurt / hurt : 0.0f;
	Con_Printf ("bladeprop: the dagger's same stab hurt %g; the loose bayonet's %g, %.2f of it\n", hurt, bp.bayonetHurt, ratio);
	check (hurt > 0.0f, "dagger: the dagger's same stab hurts (the yardstick the loose bayonet's is measured by)");
	check (ratio >= stabRatioLow && ratio <= stabRatioHigh,
	       "dagger: the loose bayonet's held stab about half the dagger's, as its throw is (0.46)");
	finish ();
}

void begin ()
{
	QCPP_VM ();
	qc::VR_Test_BeginFlags (Str::engine ("bladeprop"), 1.0f); // (VR_TEST_LOUD: seen with developer 0)
	bp.started = G->time; // (the give-up's clock from here)
	// (QC's random() from a fixed seed: the grunt's and the stab's draws the same every run; unseeded, about one run in
	// three the stab did not stick: embedfix)
	qvr::srvrandom::seedNow (randomSeed);
	bp.player = Ent (EDICT_TO_PROG (EDICT_NUM (1))).ofs ();
	const Ent p (bp.player);
	bp.flat0 = p->vr_flatscreen;
	bp.flags0 = p->flags;
	bp.stagger0 = Cvar_VariableValue ("vr_hit_stagger");
	bp.push0 = Cvar_VariableValue ("vr_melee_push");
	bp.embed0 = Cvar_VariableValue ("vr_embed");
	p.set (&qfields::vr_flatscreen, 0.0f);
	p.set (&qfields::flags, (float)((int)bp.flags0 | flGodNotarget));
	Cvar_Set ("vr_embed", "1");
	Cvar_Set ("vr_hit_stagger", "0");
	Cvar_Set ("vr_melee_push", "0");
	Cbuf_AddText ("vr_mock_hand_to_absolute 1\n");
	qc::VRSetHandEmpty (p, handMain);
	G->vr_eh_home = p->origin;
	G->vr_eh_givecmd = Str::engine ("echo bladeprop: the bayonet into the hand\n"); // (VR_EH_Blow gives no weapon)
	G->vr_eh_flags = 0.0f;
	G->vr_ee_target = G->world;
	G->vr_eh_ahead = 0.0f;
	G->vr_eh_down = 0.0f;
	G->vr_eh_along = 0.0f;
	G->vr_et_m = G->world;
	qc::VR_ET_To (0.0f);
	bp.step = Step::Stab;
}
} // namespace

namespace qc
{
void VR_BladePropTest_Start ()
{
	bp = BladePropTest {};
	bp.started = game::glob<QG_VIEW> ().time;
	bp.step = Step::Waiting;
}

void VR_BladePropTest_Frame ()
{
	if (bp.step == Step::Idle)
		return;
	QCPP_VM ();
	if (bp.step == Step::Waiting)
	{
		if (svs.maxclients >= 1 && svs.clients[0].active && svs.clients[0].spawned)
		{
			const Ent was = G->self;
			G->self = Ent (EDICT_TO_PROG (EDICT_NUM (1)));
			begin ();
			G->self = was;
		}
		else if (G->time > bp.started + giveUp)
		{
			bp = BladePropTest {};
			Con_Printf ("bladeprop: 0 passed, 1 failed (timed out: no player in the game)\n");
		}
		return;
	}
	const Ent was = G->self;
	G->self = Ent (bp.player);
	qc::VR_PE_HoldStill ();
	bp.frames++;
	if (G->time > bp.started + giveUp)
	{
		Con_Printf ("bladeprop: timed out at step %d\n", (int)bp.step);
		check (false, "timed out");
		G->self = was;
		finish ();
		return;
	}
	if (bp.step == Step::Stab)
		stabFrame ();
	else if (bp.step == Step::LetGo)
		letGoFrame ();
	else if (bp.step == Step::Regrip)
		regripFrame ();
	else if (bp.step == Step::Pull)
		pullFrame ();
	else if (bp.step == Step::Dagger)
		daggerFrame ();
	G->self = was;
}
} // namespace qc
#endif // QVR_TESTS
