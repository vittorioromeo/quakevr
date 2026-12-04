// vr_momentum_test.cpp -- vr_systems_test 94 (momentummelee: his ask 2026-12-05, a VR player holding a melee weapon
// still, carried fast by a rocket jump, a rope's swing or a fall, strikes as a swing of that speed; archive notes in
// docs/vr-port/ROUND26.md, "momentummelee"). VR, any open floor (vrtesthall), god, notarget:
//   The mock hand takes a sword and holds it still, aimed at a grunt ahead (the embed test's VR_EH_Blow up to its aim).
//   Then each case gives you (or the grunt) a velocity and asks the blow's decision on the blade's outer edge where it
//   meets him (VR_Melee_DecideOn: the real layout, the hand's own speed ~0) and the decap/dismember slash
//   (VR_Decap_Slash, the same as vr_limbs' cut):
//     rocketpast  700 u/s across the blade + 300 up (a rocket jump past him): a slash; beheads/cuts limbs
//     ropeswing   450 u/s across (a rope's swing into him): a slash; beheads/cuts limbs
//     fallpoint   693 u/s along the blade's point (the speed of a 300-unit fall, point first): a stab that sticks
//                 (its speed over vr_embed_stab_speed); no beheading (a stab)
//     walk        200 u/s across: a hit as before (the body's carry), no beheading
//     run         320 u/s across: a hit as before, no beheading
//     fiend       you still, the grunt at 600 u/s onto the blade (a leaping fiend): relative speed: beheads
//     still       nothing moving: no blow
//   teleport: you set 128 units aside between two frames (a teleport; a snap turn is the same jump of the blade): that
//   frame tracks no sweep (the blow's mh_dt 0) and no blow lands.
// Ends on its verdict line "momentum: N passed, M failed"; a give-up after giveUp s of game time is a FAIL "timed out".
// A test file: built only with the tests (QVR_TESTS).
#include "game_rt.h"
#include "decls/vr.h"
#include "decls/vr_embed.h"
#include "decls/vr_melee.h"
#include "gview/vr_momentum_test.h"
#include "game_fields.h"
#include "game_ent.h"
#include "console.h"
#include "cmd.h"
#include "cvar.h"

#ifdef QVR_TESTS

namespace
{
namespace bi = game::bi;
using game::Ent;
using game::Str;

constexpr float giveUp = 8.0f; // s of game time the aim may take
constexpr float handMain = 1.0f; // QC cVR_MainHand
constexpr float widSword = 13.0f; // QC WID_SWORD
constexpr float kindSlash = 0.0f, kindStab = 1.0f; // QC VR_MKIND_SLASH, VR_MKIND_STAB
constexpr float partEdge = 0.0f; // QC VR_MPT_EDGE
constexpr int settleFrames = 24; // frames the still hand is tracked before the cases (its speed down to ~0)
constexpr int flGodNotarget = 64 | 128; // FL_GODMODE | FL_NOTARGET
constexpr float teleportAside = 128.0f; // units the teleport case sets you aside

enum class Step
{
	Idle,
	Waiting, // until your client is in the game
	Aim, // VR_EH_Blow up to its aimed, still hand (state 3)
	Settle, // the still hand tracked a few frames
	Teleport, // set aside: the next frame's track
};

struct MomentumTest
{
	Step step = Step::Idle;
	float started = 0.0f, caseStart = 0.0f;
	int player = 0, frames = 0;
	float flags0 = 0.0f, flat0 = 0.0f, stagger0 = 0.0f, push0 = 0.0f;
	glm::vec3 home {0.0f};
	bool sawJump = false;
};
MomentumTest mt;

void check (bool ok, const char* what)
{
	qc::VR_Test_Check (ok ? 1.0f : 0.0f, Str::engine (what));
}

void finish ()
{
	QCPP_VM ();
	const Ent p (mt.player);
	if (p)
	{
		p.set (&qfields::flags, mt.flags0);
		p.set (&qfields::vr_flatscreen, mt.flat0);
		p.set (&qfields::velocity, glm::vec3 (0.0f));
	}
	Cvar_SetValue ("vr_hit_stagger", mt.stagger0);
	Cvar_SetValue ("vr_melee_push", mt.push0);
	Cbuf_AddText ("-grabmain\nvr_mock_hand_aim main off\nvr_mock_hand_glide 0\nvr_mock_hand_to_absolute 0\n");
	qc::VR_Melee_MomentumLog (0.0f);
	if (G->vr_et_m != G->world)
		bi::remove (G->vr_et_m);
	G->vr_et_m = G->world;
	mt = MomentumTest {};
	qc::VR_Test_Verdict ();
}

struct Outcome
{
	bool did = false;
	float kind = -1.0f, speed = 0.0f, decap = 0.0f;
};

// the blow's decision on the outer edge part where it meets the grunt, and the decap slash's, with these velocities
Outcome decide (const char* name, const glm::vec3 you, const glm::vec3 him)
{
	QCPP_VM ();
	const Ent p (mt.player);
	const Ent m = G->vr_et_m;
	const Ent b = qc::VR_Blow (p, handMain);
	qc::VR_Melee_LayoutOf (b);
	int part = -1;
	for (int i = 0; i < (int)G->vr_mpt_n && i < 9; i++)
	{
		if (G->vr_mpt_kind[i] == partEdge && (part < 0 || G->vr_mpt_f[i] > G->vr_mpt_f[part]))
			part = i;
	}
	Outcome o;
	if (part < 0 || !m)
	{
		Con_Printf ("momentum: %s: no edge part (%d) or no grunt\n", name, part);
		return o;
	}
	// where the blade meets him: on the side it comes from (the sweep's entry), else where its edge is
	const glm::vec3 mid = m->origin + (m->mins + m->maxs) * 0.5f, rel = you - him;
	const glm::vec3 at = qbi::vlen (rel) > 0.0f ? mid - qbi::normalize (rel) * 16.0f : qc::VR_Melee_At (G->vr_mpt_f[part]);
	const glm::vec3 v0 = p->velocity, m0 = m->velocity;
	p.set (&qfields::velocity, you);
	m.set (&qfields::velocity, him);
	o.did = qc::VR_Melee_DecideOn (p, handMain, b, (float)part, partEdge, m, at) != 0.0f;
	o.kind = b->mh_kind;
	o.speed = b->mh_speed;
	if (o.did)
	{
		b.set (&qfields::mh_c_f, G->vr_mpt_f[part]);
		G->vr_decap_quiet = 1.0f;
		o.decap = qc::VR_Decap_Slash (p, handMain, at, 1.0f);
		G->vr_decap_quiet = 0.0f;
	}
	const float relU = qbi::vlen (rel);
	Con_Printf (
	    "momentum: %s: relative %.0f u/s (%.1f m/s), hand %.1f m/s: %s, kind %g, speed %.1f m/s (damage %.1f), "
	    "decap/limb slash %g (%s)\n",
	    name,
	    relU,
	    relU / qc::VRMetersToUnits (),
	    qbi::vlen (b->mh_vgrip),
	    o.did ? "a blow" : "no blow",
	    o.kind,
	    o.speed,
	    b->mh_dmgspeed,
	    o.decap,
	    o.decap != 0.0f ? "cuts" : G->vr_decap_no.c_str ());
	p.set (&qfields::velocity, v0);
	m.set (&qfields::velocity, m0);
	return o;
}

void cases ()
{
	QCPP_VM ();
	const Ent p (mt.player);
	const Ent b = qc::VR_Blow (p, handMain);
	const glm::vec3 fw = qbi::normalize (b->mh_far - b->mh_grip);
	glm::vec3 across = qbi::normalize (glm::vec3 (-fw.y, fw.x, 0.0f)); // (level, square to the blade)
	if (qbi::vlen (across) < 0.5f)
		across = glm::vec3 (0.0f, 1.0f, 0.0f);
	const glm::vec3 up (0.0f, 0.0f, 1.0f);
	const float floorU = Cvar_VariableValue ("vr_melee_momentum_floor");
	const float decapNeed = Cvar_VariableValue ("vr_decap_speed"), stabNeed = Cvar_VariableValue ("vr_embed_stab_speed");
	Con_Printf ("momentum: the blade along %.2f %.2f %.2f; floor %.0f u/s, decap needs %.1f m/s, a stab sticks from %.1f\n",
	            fw.x,
	            fw.y,
	            fw.z,
	            floorU,
	            decapNeed,
	            stabNeed);
	qc::VR_Melee_MomentumLog (1.0f);
	Outcome o = decide ("rocketpast", across * 700.0f + up * 300.0f, glm::vec3 (0.0f));
	check (o.did && o.kind == kindSlash && o.decap != 0.0f,
	       "rocketpast: a still sword carried past at 700 u/s slashes, beheads/cuts");
	o = decide ("ropeswing", across * 450.0f, glm::vec3 (0.0f));
	check (o.did && o.kind == kindSlash && o.decap != 0.0f,
	       "ropeswing: a still sword swung into him at 450 u/s slashes, beheads/cuts");
	o = decide ("fallpoint", fw * 693.0f, glm::vec3 (0.0f));
	check (o.did && o.kind == kindStab && o.speed >= stabNeed && o.decap == 0.0f,
	       "fallpoint: point first at a 300-unit fall's 693 u/s: a stab fast enough to stick, no beheading");
	o = decide ("walk", across * 200.0f, glm::vec3 (0.0f));
	check (o.decap == 0.0f, "walk: walking (200 u/s) into him with the sword out: no beheading or limb cut");
	o = decide ("run", across * 320.0f, glm::vec3 (0.0f));
	check (o.decap == 0.0f, "run: running (320 u/s) into him with the sword out: no beheading or limb cut");
	o = decide ("fiend", glm::vec3 (0.0f), across * -600.0f);
	check (o.did && o.decap != 0.0f, "fiend: a monster leaping onto the still sword at 600 u/s: its relative speed cuts");
	o = decide ("still", glm::vec3 (0.0f), glm::vec3 (0.0f));
	check (!o.did, "still: nothing moving, the hand still: no blow");
	qc::VR_Melee_MomentumLog (0.0f);
}

void begin ()
{
	QCPP_VM ();
	qc::VR_Test_BeginFlags (Str::engine ("momentum"), 1.0f); // (VR_TEST_LOUD: seen with developer 0)
	mt.player = Ent (EDICT_TO_PROG (EDICT_NUM (1))).ofs ();
	const Ent p (mt.player);
	mt.flags0 = p->flags;
	mt.flat0 = p->vr_flatscreen;
	mt.stagger0 = Cvar_VariableValue ("vr_hit_stagger");
	mt.push0 = Cvar_VariableValue ("vr_melee_push");
	p.set (&qfields::vr_flatscreen, 0.0f);
	p.set (&qfields::flags, (float)((int)mt.flags0 | flGodNotarget));
	Cvar_Set ("vr_hit_stagger", "0");
	Cvar_Set ("vr_melee_push", "0");
	Cbuf_AddText ("vr_mock_hand_to_absolute 1\n");
	G->vr_eh_home = p->origin;
	G->vr_eh_givecmd = Str ();
	G->vr_ee_target = G->world;
	G->vr_eh_ahead = 0.0f;
	G->vr_eh_down = 0.0f;
	G->vr_eh_along = 0.0f;
	G->vr_eh_flags = 0.0f;
	G->vr_et_m = G->world;
	mt.caseStart = G->time;
	qc::VR_ET_To (0.0f);
	mt.step = Step::Aim;
}
} // namespace

namespace qc
{
void VR_MomentumTest_Start ()
{
	mt = MomentumTest {};
	mt.started = game::glob<QG_VIEW> ().time;
	mt.step = Step::Waiting;
}

void VR_MomentumTest_Frame ()
{
	if (mt.step == Step::Idle)
		return;
	QCPP_VM ();
	if (mt.step == Step::Waiting)
	{
		if (svs.maxclients >= 1 && svs.clients[0].active && svs.clients[0].spawned)
		{
			const Ent was = G->self;
			G->self = Ent (EDICT_TO_PROG (EDICT_NUM (1)));
			begin ();
			G->self = was;
		}
		else if (G->time > mt.started + giveUp)
		{
			mt = MomentumTest {};
			Con_Printf ("momentum: 0 passed, 1 failed (timed out: no player in the game)\n");
		}
		return;
	}
	const Ent was = G->self;
	G->self = Ent (mt.player);
	if (G->vr_et_m != G->world && G->vr_et_m->health > 0.0f)
		G->vr_et_m.set (&qfields::health, 1000.0f); // (never killed)
	qc::VR_PE_HoldStill ();
	mt.frames++;
	if (G->time > mt.caseStart + giveUp)
	{
		Con_Printf ("momentum: timed out at step %d (VR_EH_Blow state %g)\n", (int)mt.step, G->vr_et_s);
		check (false, "timed out");
		finish ();
	}
	else if (mt.step == Step::Aim)
	{
		qc::VR_EH_Blow (widSword, 3.0f, 0.0f, 1.0f, G->time - G->vr_et_t0);
		if (G->vr_et_s >= 3.0f)
		{
			mt.frames = 0;
			mt.step = Step::Settle;
		}
	}
	else if (mt.step == Step::Settle && mt.frames >= settleFrames)
	{
		cases ();
		const Ent p (mt.player);
		mt.home = p->origin;
		bi::setorigin (p, p->origin + glm::vec3 (0.0f, teleportAside, 0.0f));
		mt.frames = 0;
		mt.step = Step::Teleport;
	}
	else if (mt.step == Step::Teleport)
	{
		const Ent p (mt.player);
		const Ent b = qc::VR_Blow (p, handMain);
		if (b->mh_dt == 0.0f && b->mh_n > 0.0f)
			mt.sawJump = true; // (the jump's frame tracked as no sweep: its points start there afresh)
		if (mt.frames >= 3)
		{
			Con_Printf ("momentum: teleport: set %.0f units aside: %s\n",
			            teleportAside,
			            mt.sawJump ? "that frame swept nothing (dt 0)" : "swept across it");
			check (mt.sawJump, "teleport: set 128 units aside, the blade's sweep is not drawn across the jump");
			bi::setorigin (p, mt.home);
			finish ();
		}
	}
	G->self = was;
}
} // namespace qc

#endif
