// vr_closeswing_test.cpp -- vr_systems_test 102 (closeswing, docs/vr-port/archive/ROUND28.md "closeswing"): does the fire button's
// melee swing at a grunt close ahead land? Flat screen (-flatscreenmode), vrtesthall, god, notarget. The sword and the
// axe, `perSet` swings each at a grunt standing still and at one walking (towards you, away, across, in turn; through
// the swing's strike), his middle `nearest` to `farthest` units from yours. Every swing is a fresh one: the last one's
// motion over, the weapon given, its equip over, the grunt put there, `vr_flat_punch main`. Each miss is printed, then each
// set's hits, misses and damage, then its verdict ("closeswing: N passed, M failed"): every swing lands.
// Runs over frames (VR_CloseSwingTest_Frame, from VR_SysTest_Frame). A test file: built only with the tests (QVR_TESTS).
#include "game_rt.h"
#include "decls/vr.h"
#include "decls/vr_embed.h"
#include "decls/vr_melee.h"
#include "decls/vr_util.h"
#include "gview/vr_closeswing_test.h"
#include "game_fields.h"
#include "game_ent.h"
#include "common.h"
#include "console.h"
#include "cmd.h"
#include "cvar.h"

#ifdef QVR_TESTS

namespace
{
namespace bi = game::bi;
using game::Ent;
using game::Str;

constexpr float giveUp = 12.0f; // s of game time a step may take (a FAIL "timed out")
constexpr float handMain = 1.0f; // QC cVR_MainHand
constexpr float swordWid = 13.0f, axeWid = 2.0f; // WID_SWORD, WID_AXE
constexpr int perSet = 50; // swings of a weapon at a grunt of a kind
constexpr float nearest = 16.0f, farthest = 40.0f; // units between the two middles at the strike
constexpr float gruntHealth = 1000.0f; // struck, never killed
constexpr float spawnAhead = 160.0f; // where the grunt settles, out of the equip's way
constexpr int giveAt = 2, spawnAt = 4; // frames of a swing's setup
constexpr int equipFrames = 60; // frames the weapon's equip and the grunt's drop to the floor take
constexpr int placedFrames = 20; // frames he is there (a walker walking) before the press: his drawn model caught up
constexpr int stepFrames = 7; // a walker's step, as a monster's: one each 0.1 s think (moved every frame with a far
// think, the model drawn and struck eased after him by up to 30 units, and the axe went through his box untouched)
constexpr int swingFrames = 65; // frames a swing has to land (flatmelee5's 0.9 s)
constexpr float strikeAfter = 0.31f; // s from the press to the walker's being at his distance: the blow comes 0.40 to
// 0.43 s after it (measured, standing), and he is drawn and struck a step's ease, 0.1 s, behind his origin
constexpr float walkSpeed = 60.0f; // units/s

enum class Step
{
	Idle,
	Clear, // the last swing's motion runs out
	Setup, // the weapon given, the grunt spawned
	Placed, // the grunt there
	Swing, // pressed, until it lands or its time is up
};

struct Tally
{
	int hits = 0, misses = 0, early = 0;
	float damage = 0.0f;
};

struct CloseSwingTest
{
	Step step = Step::Idle;
	int player = 0, frames = 0, index = 0, walked = 0;
	float stepStart = 0.0f, pressed = 0.0f, health0 = 0.0f;
	float stagger0 = 0.0f, knock0 = 0.0f;
	glm::vec3 home {0.0f};
	Tally tally[4];
};
CloseSwingTest cs;

constexpr const char* setNames[4] {"sword, standing", "sword, walking", "axe, standing", "axe, walking"};
constexpr const char* wayNames[3] {"towards you", "away", "across"};

int setOf (int i)
{
	return i / perSet;
}

float aheadOf (int i)
{
	return nearest + (farthest - nearest) * static_cast<float> (i % perSet) / static_cast<float> (perSet - 1);
}

void to (Step s)
{
	QCPP_VM ();
	cs.step = s;
	cs.frames = 0;
	cs.stepStart = G->time;
}

// the grunt held at his place for this swing, `t` s from its strike
void place (float t)
{
	QCPP_VM ();
	const Ent p (cs.player), m (G->vr_et_m);
	const bool walks = setOf (cs.index) & 1;
	if (walks && cs.walked++ % stepFrames != 0)
		return;
	bi::makevectors (glm::vec3 (0.0f, p->v_viewangle.y, 0.0f));
	const glm::vec3 fw = G->v_forward, side = G->v_right;
	glm::vec3 walk (0.0f);
	if (walks)
	{
		const int way = cs.index % 3;
		walk = (way == 0 ? fw * -1.0f : way == 1 ? fw : side) * walkSpeed;
	}
	glm::vec3 at = cs.home + fw * aheadOf (cs.index) + walk * t;
	at.z = m->origin.z; // (on the floor, where he settled)
	bi::setorigin (m, at);
	m.set (&qfields::velocity, glm::vec3 (0.0f));
	m.set (&qfields::nextthink, G->time + (walks ? 0.1f : 0.5f)); // (what the drawn step's ease goes by)
}

void finish ()
{
	QCPP_VM ();
	char what[200];
	for (int s = 0; s < 4; ++s)
	{
		const Tally& t = cs.tally[s];
		q_snprintf (what,
		            sizeof (what),
		            "%s: every close swing lands (%d hit, %d missed, %d touched before the press, %.1f damage a hit)",
		            setNames[s],
		            t.hits,
		            t.misses,
		            t.early,
		            t.hits ? t.damage / static_cast<float> (t.hits) : 0.0f);
		qc::VR_Test_Check (t.misses == 0 && t.hits == perSet ? 1.0f : 0.0f, Str::engine (what));
	}
	qc::VR_EH_NextCase (Ent (cs.player));
	Cvar_SetValue ("vr_hit_stagger", cs.stagger0);
	Cvar_SetValue ("vr_knockdown", cs.knock0);
	cs.step = Step::Idle;
	qc::VR_Test_Verdict ();
}

void next ()
{
	cs.index++;
	if (cs.index >= perSet * 4)
		finish ();
	else
		to (Step::Clear);
}

void swingFrame ()
{
	QCPP_VM ();
	place (G->time - cs.pressed - strikeAfter);
	const Ent p (cs.player), m (G->vr_et_m);
	const float damage = cs.health0 - m->health;
	if (damage <= 0.0f && cs.frames < swingFrames)
		return;
	Tally& t = cs.tally[setOf (cs.index)];
	const Ent b = qc::VR_Blow (p, handMain);
	if (damage > 0.0f)
	{
		t.hits++;
		t.damage += damage;
	}
	else
		t.misses++;
	Con_Printf ("closeswing: %d %s, %.1f units%s%s: %s (%.0f damage, kind %g, %.2f along it, %.2f s)\n",
	            cs.index,
	            setNames[setOf (cs.index)],
	            aheadOf (cs.index),
	            setOf (cs.index) & 1 ? ", " : "",
	            setOf (cs.index) & 1 ? wayNames[cs.index % 3] : "",
	            damage > 0.0f ? "hit" : "MISS",
	            damage,
	            b->mh_kind,
	            b->mh_c_f,
	            G->time - cs.pressed);
	next ();
}

void begin ()
{
	QCPP_VM ();
	qc::VR_Test_BeginFlags (Str::engine ("closeswing"), 1.0f); // (VR_TEST_LOUD: seen with developer 0)
	cs = CloseSwingTest {};
	cs.player = Ent (EDICT_TO_PROG (EDICT_NUM (1))).ofs ();
	const Ent p (cs.player);
	cs.home = p->origin;
	cs.stagger0 = Cvar_VariableValue ("vr_hit_stagger");
	cs.knock0 = Cvar_VariableValue ("vr_knockdown");
	Cvar_Set ("vr_hit_stagger", "0");
	Cvar_Set ("vr_knockdown", "0");
	if (qc::VR_FlatPlay (p) == 0.0f)
	{
		qc::VR_Test_Check (0.0f, Str::engine ("flat-screen play only (-flatscreenmode)"));
		qc::VR_Test_Verdict ();
		return;
	}
	to (Step::Clear);
}

void frame ()
{
	QCPP_VM ();
	const Ent p (cs.player);
	cs.frames++;
	if (G->time > cs.stepStart + giveUp)
	{
		Con_Printf ("closeswing: timed out at step %d, swing %d\n", static_cast<int> (cs.step), cs.index);
		qc::VR_Test_Check (0.0f, Str::engine ("timed out"));
		finish ();
		return;
	}
	switch (cs.step)
	{
		case Step::Clear:
			if (cs.frames == 1)
				qc::VR_EH_NextCase (p);
			else if (qc::VR_HandMotionAction (p, handMain) == 0.0f)
				to (Step::Setup);
			break;
		case Step::Setup:
			if (cs.frames == giveAt)
			{
				bi::setorigin (p, cs.home);
				p.set (&qfields::velocity, glm::vec3 (0.0f));
				qc::VR_EH_Give (p, setOf (cs.index) < 2 ? swordWid : axeWid, 0.0f);
			}
			if (cs.frames == spawnAt)
			{
				const Ent m = qc::VR_ET_Grunt (spawnAhead);
				m.set (&qfields::health, gruntHealth);
				G->vr_et_m = m;
			}
			if (cs.frames >= equipFrames)
				to (Step::Placed);
			break;
		case Step::Placed:
			if (cs.frames == 1)
			{
				cs.health0 = Ent (G->vr_et_m)->health;
				cs.walked = 0;
				p.set (&qfields::vr_stamina_used, 0.0f); // (rested: a tired blow deals half)
				p.set (&qfields::vr_stamina_used, 0.0f); // (rested: a tired blow deals half)
			}
			place (static_cast<float> (cs.frames - placedFrames) / 72.0f - strikeAfter);
			if (cs.frames < placedFrames)
				break;
			if (Ent (G->vr_et_m)->health < cs.health0)
				cs.tally[setOf (cs.index)].early++;
			cs.health0 = Ent (G->vr_et_m)->health;
			Cbuf_AddText ("vr_flat_punch main\n");
			to (Step::Swing);
			cs.pressed = G->time;
			break;
		case Step::Swing:
			swingFrame ();
			break;
		default:
			break;
	}
}
} // namespace

namespace qc
{
void VR_CloseSwingTest_Start ()
{
	QCPP_VM ();
	const Ent was = G->self;
	G->self = Ent (EDICT_TO_PROG (EDICT_NUM (1)));
	begin ();
	G->self = was;
}

void VR_CloseSwingTest_Frame ()
{
	if (cs.step == Step::Idle)
		return;
	QCPP_VM ();
	const Ent was = G->self;
	G->self = Ent (cs.player);
	frame ();
	G->self = was;
}
} // namespace qc

#endif
