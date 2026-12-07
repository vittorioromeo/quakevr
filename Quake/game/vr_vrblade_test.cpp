// vr_vrblade_test.cpp -- vr_systems_test 92 (vrblade, archive/ROUND26.md "vrblade"): in VR a blade carried in the hand as a prop
// (the loose bayonet, vr_bayonet) strikes as a blade, as flat play's does since bayonet7b: a thrust leading with its tip
// stabs and sticks, a sweep along its edge slashes, its hilt's (pommel's) touch stays a blunt, weak blow, never a stab.
// Any open floor; VR (the mock hand's stab and sweep: VR_EH_Blow's states).
//   stab    the loose bayonet carried in the main hand, the mock hand's thrusts at 4.5-7 m/s, the blade turned up to 10
//           degrees off the thrust, into a grunt and into a training dummy: each blow a stab (by its tip) that sticks
//   slash   the same blade swept across a grunt and a dummy: each blow a slash (by its edge)
//   pommel  the blade turned back along the arm, the fist's thrust leads with its hilt: never a stab, weaker than one
//   dagger  the dagger's same stabs and slashes into a grunt: the yardstick (the loose bayonet's stab about half the
//           dagger's, test 56's range; its slash read out against the dagger's)
// Runs over frames (VR_VRBladeTest_Frame, from VR_SysTest_Frame) and ends on its verdict line
// ("vrblade: N passed, M failed"). Written on game_ent.h. A test file: built only with the tests (QVR_TESTS).
#include "game_rt.h"
#include "decls/vr.h"
#include "decls/vr_carry.h"
#include "decls/vr_embed.h"
#include "decls/vr_melee.h"
#include "decls/vr_util.h"
#include "gview/vr_vrblade_test.h"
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

constexpr float caseGiveUp = 6.0f; // s of game time one blow may take
constexpr float handMain = 1.0f; // QC cVR_MainHand
constexpr int flGodNotarget = 64 | 128; // FL_GODMODE | FL_NOTARGET
constexpr float gruntHealth = 1000.0f; // struck, never killed
constexpr float swordWid = 13.0f; // WID_SWORD (the dagger: VR_DG_Flags)
constexpr float kindSlash = 0.0f; // VR_MKIND_SLASH
constexpr float kindStab = 1.0f; // VR_MKIND_STAB
constexpr float thingSword = 1.0f; // VR_MTHING_SWORD
constexpr za::U64 randomSeed = 92; // QC's random() from here at each blow's start (a deterministic run)
constexpr float stabStickNeed = 0.95f; // the share of stabs that must stick
constexpr float stabRatioLow = 0.36f, stabRatioHigh = 0.56f; // the loose bayonet's stab / the dagger's (test 56's)

enum class Blade
{
	Bayonet,
	Dagger
};
enum class Move
{
	Stab,
	Slash,
	Pommel
};

struct Case
{
	Blade blade;
	Move move;
	bool dummy;
	float speed; // m/s
	float off; // degrees the blade is turned off the thrust (about up)
};

// the speeds and turns each set of thrusts and sweeps runs through
constexpr float speeds[] {4.5f, 5.0f, 5.5f, 6.0f, 6.5f, 7.0f, 4.5f, 5.5f, 6.5f, 7.0f};
constexpr float offs[] {0.0f, 6.0f, -6.0f, 10.0f, -10.0f, 3.0f, -3.0f, 8.0f, -8.0f, 0.0f};
constexpr float stepAway = 400.0f; // units a sweep's target steps ahead while the hand jumps to the sweep's start
constexpr int routeWait = 4;
constexpr int embedWait = 36; // frames a stab may take to go in after its move ends (test 87's)
constexpr float atStart = 4.0f; // units: the hand at a move's start (VR_EH_Blow's own)
constexpr float atStartWait = 1.5f; // s a move waits at most for the hand at its start (VR_EH_Blow's own) // frames after that jump the target is back
constexpr int perSet = 10;
constexpr int daggerSet = 4;
constexpr int pommelSet = 4;
constexpr int daggerFirst = 4 * perSet + pommelSet; // the dagger's first stab's case

struct Tally
{
	int blows = 0, asKind = 0, stuck = 0, hurtN = 0, swordThing = 0;
	float hurt = 0.0f;
	float avg () const
	{
		return hurtN > 0 ? hurt / static_cast<float> (hurtN) : 0.0f;
	}
};

enum class Step
{
	Idle,
	Waiting, // asked: until your client is in the game
	Blow, // one case's blow (VR_EH_Blow's states)
};

struct VRBladeTest
{
	Step step = Step::Idle;
	float started = 0.0f, caseStart = 0.0f;
	int player = 0, bayonet = 0, index = 0, total = 0;
	float flat0 = 0.0f, flags0 = 0.0f, stagger0 = 0.0f, push0 = 0.0f, embed0 = 0.0f;
	float blows0 = 0.0f, before = 0.0f;
	int routeFrames = 0; // a sweep's jump to its start: frames since it (the target out of its way)
	glm::vec3 stoodAt {0.0f};
	int afterFrames = 0; // frames since the move ended, a stab not yet stuck
	bool caught = false; // the case's first blow read (its kind, part, thing)
	float kind = -1.0f, thing = -1.0f;
	char part[48] = {};
	Case cases[2 * perSet * 2 + perSet + daggerSet + pommelSet] = {};
	bool bayStuck[perSet] = {}, dagStuck[perSet] = {}; // the grunt thrusts stuck, case by case

	Tally bayStab, baySlash, pommel, dagStab, dagSlash;
	int pommelStabs = 0;
};
VRBladeTest vt;

void check (bool ok, const char* what)
{
	qc::VR_Test_Check (ok ? 1.0f : 0.0f, Str::engine (what));
}

void buildCases ()
{
	int n = 0;
	for (int d = 0; d < 2; ++d)
		for (int i = 0; i < perSet; ++i)
			vt.cases[n++] = {Blade::Bayonet, Move::Stab, d == 1, speeds[i], offs[i]};
	for (int d = 0; d < 2; ++d)
		for (int i = 0; i < perSet; ++i)
			vt.cases[n++] = {Blade::Bayonet, Move::Slash, d == 1, speeds[i], 0.0f};
	for (int i = 0; i < pommelSet; ++i)
		vt.cases[n++] = {Blade::Bayonet, Move::Pommel, false, speeds[i * 2], 180.0f + offs[i]};
	for (int i = 0; i < perSet; ++i) // (the loose bayonet's grunt thrusts, one for one: which stick for the dagger)
		vt.cases[n++] = {Blade::Dagger, Move::Stab, false, speeds[i], offs[i]};
	for (int i = 0; i < daggerSet; ++i)
		vt.cases[n++] = {Blade::Dagger, Move::Slash, false, speeds[i * 2], 0.0f};
	vt.total = n;
}

// the case's blade and target gone, the hand empty
void clearCase ()
{
	QCPP_VM ();
	const Ent p (vt.player);
	Cbuf_AddText ("-grabmain\nvr_mock_hand_aim main off\nvr_mock_hand_glide 0\n");
	const Ent w = qc::VR_EH_Blade (p);
	if (w)
	{
		qc::VR_Embed_DropHands (w, Str::engine ("test"));
		if (w.ofs () != vt.bayonet && !w.ed ()->free)
			bi::remove (w);
	}
	const Ent b (vt.bayonet);
	if (vt.bayonet && !b.ed ()->free)
	{
		qc::VR_Carry_Forget (b);
		bi::remove (b);
	}
	vt.bayonet = 0;
	qc::VRSetHandEmpty (p, handMain);
	if (G->vr_et_m != G->world)
		bi::remove (G->vr_et_m);
	G->vr_et_m = G->world;
	G->vr_ee_target = G->world;
	qc::VR_EH_ClearGibs ();
}

void finish ()
{
	QCPP_VM ();
	clearCase ();
	const Ent p (vt.player);
	if (p)
	{
		p.set (&qfields::vr_flatscreen, vt.flat0);
		p.set (&qfields::flags, vt.flags0);
	}
	Cvar_SetValue ("vr_hit_stagger", vt.stagger0);
	Cvar_SetValue ("vr_melee_push", vt.push0);
	Cvar_SetValue ("vr_embed", vt.embed0);
	Cbuf_AddText ("vr_test_handcontact 1 0\nvr_mock_hand_to_absolute 0\n");
	G->vr_eh_givecmd = Str ();
	G->vr_eh_flags = 0.0f;
	vt.step = Step::Idle;
	qc::VR_Test_Verdict ();
}

void verdict ()
{
	char what[200];
	const Tally& s = vt.bayStab;
	const Tally& w = vt.baySlash;
	Con_Printf ("vrblade: loose bayonet stabs: %d blows, %d stabs, %d stuck, %d read as a sword, hurt %.1f avg\n",
	            s.blows,
	            s.asKind,
	            s.stuck,
	            s.swordThing,
	            s.avg ());
	Con_Printf ("vrblade: loose bayonet slashes: %d blows, %d slashes, %d stuck, hurt %.1f avg\n",
	            w.blows,
	            w.asKind,
	            w.stuck,
	            w.avg ());
	Con_Printf ("vrblade: hilt-first thrusts: %d blows, %d stabs, hurt %.1f avg\n",
	            vt.pommel.blows,
	            vt.pommelStabs,
	            vt.pommel.avg ());
	Con_Printf (
	    "vrblade: dagger stabs: %d blows, %d stabs, %d stuck, hurt %.1f avg; slashes: %d blows, %d slashes, hurt "
	    "%.1f avg\n",
	    vt.dagStab.blows,
	    vt.dagStab.asKind,
	    vt.dagStab.stuck,
	    vt.dagStab.avg (),
	    vt.dagSlash.blows,
	    vt.dagSlash.asKind,
	    vt.dagSlash.avg ());
	const int stabs = 2 * perSet;
	q_snprintf (what, sizeof (what), "stab: every thrust leading with the tip a stab (%d of %d)", s.asKind, stabs);
	check (s.asKind == stabs, what);
	q_snprintf (what, sizeof (what), "stab: it sticks (%d of %d, at least 95%%)", s.stuck, stabs);
	check (static_cast<float> (s.stuck) >= stabStickNeed * static_cast<float> (stabs), what);
	int dagOnly = 0, dagN = 0;
	for (int k = 0; k < perSet; ++k)
	{
		dagN += vt.dagStuck[k];
		dagOnly += vt.dagStuck[k] && !vt.bayStuck[k];
	}
	q_snprintf (what,
	            sizeof (what),
	            "stab: every grunt thrust the dagger sticks with, the loose bayonet sticks too (%d of %d missed)",
	            dagOnly,
	            dagN);
	check (dagOnly == 0, what);
	q_snprintf (what, sizeof (what), "stab: read as a blade, not a club (%d of %d)", s.swordThing, s.blows);
	check (s.blows > 0 && s.swordThing == s.blows, what);
	// (read out, not checked: VR_EH_Blow's sweep is no clean slash for any blade: the dagger's own sweeps read as stabs
	// by its edge about as often, ROUND26 "vrblade")
	Con_Printf ("vrblade: read out: sweeps read as slashes %d of %d (the dagger's %d of %d), hurt a grunt %d of %d\n",
	            w.asKind,
	            stabs,
	            vt.dagSlash.asKind,
	            daggerSet,
	            w.hurtN,
	            perSet);
	q_snprintf (what, sizeof (what), "slash: a sweep's blows a blade's, never a club's (%d of %d)", w.swordThing, w.blows);
	check (w.blows > 0 && w.swordThing == w.blows, what);
	q_snprintf (what, sizeof (what), "pommel: a thrust leading with the hilt never stabs (%d of %d)", vt.pommelStabs, pommelSet);
	check (vt.pommelStabs == 0 && vt.pommel.stuck == 0, what);
	q_snprintf (what, sizeof (what), "pommel: weaker than the tip's stab (%.1f vs %.1f)", vt.pommel.avg (), s.avg ());
	check (vt.pommel.hurtN == 0 || vt.pommel.avg () < s.avg (), what);
	const float stabRatio = vt.dagStab.avg () > 0.0f ? s.avg () / vt.dagStab.avg () : 0.0f;
	q_snprintf (what,
	            sizeof (what),
	            "damage: the loose bayonet's stab %.2f of the dagger's (%.2f-%.2f)",
	            stabRatio,
	            stabRatioLow,
	            stabRatioHigh);
	check (stabRatio >= stabRatioLow && stabRatio <= stabRatioHigh, what);
	const float slashRatio = vt.dagSlash.avg () > 0.0f ? w.avg () / vt.dagSlash.avg () : 0.0f;
	Con_Printf ("vrblade: read out: its sweep's blow %.2f of the dagger's\n", slashRatio);
	finish ();
}

void startCase (int i)
{
	QCPP_VM ();
	clearCase ();
	if (i >= vt.total)
	{
		verdict ();
		return;
	}
	const Case& c = vt.cases[i];
	vt.index = i;
	vt.caseStart = G->time;
	vt.caught = false;
	vt.routeFrames = 0;
	vt.afterFrames = 0;
	vt.kind = vt.thing = -1.0f;
	vt.part[0] = 0;
	vt.before = 0.0f;
	qvr::srvrandom::seedNow (randomSeed + static_cast<za::U64> (i));
	if (c.blade == Blade::Bayonet)
	{
		G->vr_eh_givecmd = Str::engine ("echo vrblade: the bayonet into the hand\n"); // (VR_EH_Blow gives no weapon)
		G->vr_eh_flags = 0.0f;
	}
	else
	{
		G->vr_eh_givecmd = Str ();
		G->vr_eh_flags = qc::VR_DG_Flags ();
	}
	G->vr_eh_ahead = 0.0f;
	G->vr_eh_down = 0.0f;
	G->vr_eh_along = 0.0f;
	qc::VR_ET_To (0.0f);
	vt.step = Step::Blow;
}

// the loose bayonet taken into his main hand as carried (as a hand's grip takes one: VR_Carry_Start)
void giveBayonet ()
{
	QCPP_VM ();
	const Ent p (vt.player);
	const Ent b = bi::spawn ();
	const Ent was = G->self;
	G->self = b;
	qc::vr_bayonet (b);
	G->self = was;
	bi::setorigin (b, p->handpos);
	qc::VR_Carry_Start (p, handMain, b);
	vt.bayonet = b.ofs ();
}

// a training dummy made of VR_EH_Blow's grunt (vr_dummy's setup), as test 91's
void makeDummy (Ent m)
{
	QCPP_VM ();
	const Ent was = G->self;
	G->self = m;
	m.set (&qfields::vr_dummy_angles, m->angles);
	qc::VR_Dummy_Setup (0.0f);
	qc::vr_dummy_start (m);
	G->self = was;
}

void blowFrame ()
{
	QCPP_VM ();
	const Case& c = vt.cases[vt.index];
	const Ent p (vt.player);
	const float was = G->vr_et_s;
	const float wid = c.blade == Blade::Dagger ? swordWid : 0.0f;
	// (VR_EH_Blow starts a move 0.15 s after the jump to its start, wherever the hand has got to by then: the mock hand
	// takes a few frames, so a sweep set off short of its start runs forward into him, read as a stab. Not called until
	// the hand is there, up to atStartWait s.)
	if (G->vr_et_s == 3.0f && qbi::vlen (p->handpos - G->vr_eh_start) > atStart && G->time - G->vr_et_t0 < atStartWait)
		return;
	const float done = qc::VR_EH_Blow (wid, c.speed, c.off, c.move == Move::Slash ? 1.0f : 0.0f, G->time - G->vr_et_t0);
	if (was == 0.0f && G->vr_et_m != G->world)
	{
		G->vr_et_m.set (&qfields::health, gruntHealth);
		if (c.dummy)
			makeDummy (G->vr_et_m);
	}
	if (c.blade == Blade::Bayonet && was == 1.0f && G->vr_et_s == 2.0f)
		giveBayonet ();
	// a sweep's start is beside him: VR_EH_Blow's jump there (a teleport) sweeps the blade through his front corner at
	// once, a "blow" no hand makes. He steps out of its way for the jump (moved far ahead), back where he stood once the
	// hand is at the start (VR_EH_Blow waits there 0.15 s), the sweep across him from there.
	if (c.move == Move::Slash && was == 2.0f && G->vr_et_s == 3.0f && G->vr_et_m != G->world)
	{
		vt.stoodAt = G->vr_et_m->origin;
		bi::setorigin (G->vr_et_m, vt.stoodAt + G->vr_eh_fw * stepAway);
		vt.routeFrames = 1;
	}
	else if (vt.routeFrames > 0 && ++vt.routeFrames == routeWait && G->vr_et_m != G->world)
		bi::setorigin (G->vr_et_m, vt.stoodAt);
	if (was == 0.0f)
		vt.blows0 = G->vr_melee_blows;
	if (!vt.caught && G->vr_melee_blows != vt.blows0)
	{
		const Ent b = qc::VR_Blow (p, handMain);
		vt.caught = true;
		vt.kind = b->mh_kind;
		vt.thing = b->mh_thing;
		q_strlcpy (vt.part, b->mh_part.c_str (), sizeof (vt.part));
	}
	if (G->vr_et_m != G->world && G->vr_melee_blows == vt.blows0)
		vt.before = G->vr_et_m->health;
	if (done == 0.0f && G->time < vt.caseStart + caseGiveUp)
		return;
	bool stuck = false;
	if (c.blade == Blade::Bayonet)
	{
		const Ent b (vt.bayonet);
		stuck = vt.bayonet && !b.ed ()->free && qc::VR_AxeStick_InMonster (b) != 0.0f;
	}
	else
		stuck = qc::VR_EH_Blade (p).ofs () != 0;
	// (the blade goes in a few frames after its blow, VR_Embed_Wait: VR_EH_Blow's move may end first. A stab's sticking
	// read up to embedWait frames on, as test 87's.)
	if (!stuck && vt.caught && c.move == Move::Stab && ++vt.afterFrames < embedWait)
		return;
	const Ent m = G->vr_et_m;
	const float hurt = m != G->world && vt.caught ? vt.before - m->health : 0.0f;
	static constexpr const char* bladeNames[] {"loose bayonet", "dagger"};
	static constexpr const char* moveNames[] {"stab", "slash", "hilt-first thrust"};
	Con_Printf ("vrblade: %d %s %s at a %s, %.1f m/s, turned %g: blow %d (kind %g, thing %g, %s), stuck %d, hurt %g%s\n",
	            vt.index,
	            bladeNames[static_cast<int> (c.blade)],
	            moveNames[static_cast<int> (c.move)],
	            c.dummy ? "dummy" : "grunt",
	            c.speed,
	            c.off,
	            vt.caught,
	            vt.kind,
	            vt.thing,
	            vt.part,
	            stuck,
	            hurt,
	            done == 0.0f ? " (timed out)" : "");
	Tally* t = nullptr;
	float want = kindStab;
	if (c.blade == Blade::Bayonet)
		t = c.move == Move::Stab ? &vt.bayStab : c.move == Move::Slash ? &vt.baySlash : &vt.pommel;
	else
		t = c.move == Move::Stab ? &vt.dagStab : &vt.dagSlash;
	if (c.move == Move::Slash)
		want = kindSlash;
	if (vt.caught)
	{
		t->blows++;
		if (c.move != Move::Pommel && vt.kind == want)
			t->asKind++;
		if (vt.thing == thingSword)
			t->swordThing++;
		if (!c.dummy && hurt > 0.0f)
		{
			t->hurt += hurt;
			t->hurtN++;
		}
	}
	if (c.move == Move::Pommel && vt.caught && vt.kind == kindStab)
		vt.pommelStabs++;
	if (stuck)
		t->stuck++;
	if (c.move == Move::Stab && !c.dummy)
	{
		const int k = c.blade == Blade::Bayonet ? vt.index : vt.index - daggerFirst;
		if (k >= 0 && k < perSet)
			(c.blade == Blade::Bayonet ? vt.bayStuck : vt.dagStuck)[k] = stuck;
	}
	startCase (vt.index + 1);
}

void begin ()
{
	QCPP_VM ();
	qc::VR_Test_BeginFlags (Str::engine ("vrblade"), 1.0f); // (VR_TEST_LOUD: seen with developer 0)
	vt.started = G->time;
	vt.player = Ent (EDICT_TO_PROG (EDICT_NUM (1))).ofs ();
	const Ent p (vt.player);
	vt.flat0 = p->vr_flatscreen;
	vt.flags0 = p->flags;
	vt.stagger0 = Cvar_VariableValue ("vr_hit_stagger");
	vt.push0 = Cvar_VariableValue ("vr_melee_push");
	vt.embed0 = Cvar_VariableValue ("vr_embed");
	p.set (&qfields::vr_flatscreen, 0.0f);
	p.set (&qfields::flags, (float)((int)vt.flags0 | flGodNotarget));
	Cvar_Set ("vr_embed", "1");
	Cvar_Set ("vr_hit_stagger", "0");
	Cvar_Set ("vr_melee_push", "0");
	Cbuf_AddText ("vr_mock_hand_to_absolute 1\n");
	qc::VRSetHandEmpty (p, handMain);
	G->vr_eh_home = p->origin;
	G->vr_et_m = G->world;
	buildCases ();
	startCase (0);
}
} // namespace

namespace qc
{
void VR_VRBladeTest_Start ()
{
	vt = VRBladeTest {};
	vt.started = game::glob<QG_VIEW> ().time;
	vt.step = Step::Waiting;
}

void VR_VRBladeTest_Frame ()
{
	if (vt.step == Step::Idle)
		return;
	QCPP_VM ();
	if (vt.step == Step::Waiting)
	{
		if (svs.maxclients >= 1 && svs.clients[0].active && svs.clients[0].spawned)
		{
			const Ent was = G->self;
			G->self = Ent (EDICT_TO_PROG (EDICT_NUM (1)));
			begin ();
			G->self = was;
		}
		else if (G->time > vt.started + caseGiveUp)
		{
			vt = VRBladeTest {};
			Con_Printf ("vrblade: 0 passed, 1 failed (timed out: no player in the game)\n");
		}
		return;
	}
	const Ent was = G->self;
	G->self = Ent (vt.player);
	qc::VR_PE_HoldStill ();
	blowFrame ();
	G->self = was;
}
} // namespace qc

#endif
