// vr_aihear_test.cpp -- vr_systems_test 31 and 32 (aihear: his VR notes e1m1_2026-11-30_17-16-45 and 17-17-15: "some
// enemies ... do not react to gunfire when there is gunfire in the same room they are in"; enemies should "see one of
// their allies getting hit or being alerted" and be alerted by those cues). docs/vr-port/STEALTH.md, "Noise" and
// "Hostile and Alert propagation".
//   31 (aihear_survey, any map with monsters: e1m1): who hears a shot, measured on the map's own monsters. For each
//   grounded monster in turn (its "spot", up to spotCap spread over the map), the map is restarted, that monster taken
//   out and you put where it stood (a place in a room, among its neighbours), dark (vr_stealth_light_force 0: nobody
//   sees you, so what wakes them is the shot), and a shotgun's shot made there (VR_Stealth_Shot, show_hostile: what
//   W_Attack does). Half a second on, every monster that was idle is classed by where it is from the shot (in line: the
//   same room; round a corner: blocked but in its PVS, a doorway or the next room; solid: out of it), its distance,
//   whether the map placed it in ambush (spawnflags 1) and whether the stealth AI applies to it (flyers, swimmers and
//   bosses keep Quake's sight), and counted as reacted (Hostile at you, or Alert: turned to look) or not. Each one
//   printed ("aihear_survey: spot ..."), the totals per class at the end. A check for each monster that reasonably
//   should react: not in ambush, in line within lineNear units (times its kind's hearing) or round a corner within
//   cornerNear; in ambush, in line within vr_stealth_ambush_hear (0: none asked). Verdict "aihear_survey: N passed, M
//   failed".
//   32 (aihear_allies, any open floor ahead: vrtesthall): two grunts ahead, V and B (B 350 units to V's side, facing
//   it), dark you out of their sight: V hit by you: B Hostile; V seeing you: B Hostile; V turned Alert: B Alert; V
//   already fighting you while B looked away (B not Hostile), then B facing it as V is hit again: B Hostile (an ally
//   seen hit); B in ambush facing V as V is hit: B stays Idle (Quake's ambush: never woken by other monsters).
//   Verdict "aihear_allies: N passed, M failed".
// Both run over frames (VR_AiHearTest_Frame, from VR_SysTest_Frame); every wait is a counted number of frames the AI
// needs (its noise and share thinks, FoundTarget's 0.1-0.3 s); a case's give-up is a FAIL "timed out".
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "decls/vr.h"
#include "decls/vr_stealth.h"
#include "decls/combat.h"
#include "gview/vr_aihear_test.h"
#include "game_fields.h"
#include "game_ent.h"
#include "console.h"
#include "cmd.h"
#include "cvar.h"
#include "Zancle/Math/Atan2.hpp"
#include "Zancle/Math/Cos.hpp"
#include "Zancle/Math/Sin.hpp"

#ifdef QVR_TESTS

namespace
{
namespace qb
{
} // namespace qb
namespace bi = game::bi;

using game::Ent;
using game::Str;

constexpr int flMonster = 32; // QC FL_MONSTER
constexpr int flFlySwim = 1 | 2; // FL_FLY | FL_SWIM
constexpr int flGod = 64; // FL_GODMODE
constexpr int flNotarget = 128; // FL_NOTARGET
constexpr int flOnGround = 512; // FL_ONGROUND
constexpr float widShotgun = 4.0f; // QC WID_SHOTGUN
constexpr float stlAlert = 1.0f; // QC STL_ALERT
constexpr int spotCap = 24; // spots measured on a map (spread over its monsters)
constexpr int settleFrames = 6; // frames after you are put at a spot before the shot (notarget meanwhile)
constexpr int heardFrames = 36; // frames after the shot or a cue: the noise's think, the shares, FoundTarget's
constexpr int spawnFrames = 20; // frames for a spawned grunt to start (walkmonster_start's delay)
constexpr int loadFrames = 72 * 20; // frames a restart may take before the survey gives up
constexpr float lineNear = 800.0f; // units: in line (the same room) within this (times its hearing): must react
constexpr float cornerNear = 500.0f; // round a corner within this (times its hearing): must react
constexpr float surveyFar = 1200.0f; // units: monsters farther than this from the shot are not counted
constexpr float allyAhead = 500.0f; // the allies scene: V this far ahead of you
constexpr float allySide = 350.0f; // B this far to V's side (beyond vr_stealth_share_near 256, within view / 2)

// ---- 31: the survey -------------------------------------------------------------------------------------------------

enum class SurveyStep
{
	Idle,
	Load, // restarted: until your client is in the game
	Settle, // put at the spot (notarget)
	Heard, // shot: until heardFrames
};

// a class of monsters' tally: how many were there, how many reacted
struct Tally
{
	int n = 0, reacted = 0;
};

// where a monster is from the shot (in line: the same room; round a corner: in its PVS; solid: out of it) and near or
// far (lineNear / cornerNear), in ambush or not
enum Where
{
	LineNear,
	LineFar,
	CornerNear,
	CornerFar,
	Solid,
	WhereCount
};
constexpr const char* whereNames[WhereCount] =
    {"in line (same room), near", "in line (same room), far", "round a corner, near", "round a corner, far", "through solid walls"};

constexpr int maxEdicts = 8192;

// the survey (not saved: a test's own; it lives across the map's restarts)
struct Survey
{
	SurveyStep step = SurveyStep::Idle;
	int spots[spotCap] = {};
	int spotCount = 0, spot = 0, frames = 0, pass = 0, fail = 0;
	float light0 = -1.0f;
	glm::vec3 at {};
	bool idle[maxEdicts] = {};
	Tally plain[WhereCount], ambush[WhereCount], quakes[WhereCount]; // stealth not in ambush / in ambush / Quake's AI
};
Survey sv_;

Ent edict (int i)
{
	return Ent (EDICT_TO_PROG (EDICT_NUM (i)));
}

bool liveMonster (int i)
{
	if (i < 1 || i >= qcvm->num_edicts || EDICT_NUM (i)->free)
		return false;
	const Ent e = edict (i);
	return ((int)e->flags & flMonster) && e->health > 0.0f;
}

void surveyFinish ()
{
	Cvar_SetValue ("vr_stealth_light_force", sv_.light0);
	Con_Printf ("aihear_survey: totals over %d spots (reacted / idle monsters there; Hostile at you or Alert):\n",
	            sv_.spotCount);
	const char* const groups[3] = {"stealth AI", "stealth AI, placed in ambush", "Quake's AI (flyers, swimmers, bosses)"};
	const Tally* const tallies[3] = {sv_.plain, sv_.ambush, sv_.quakes};
	for (int g = 0; g < 3; g++)
		for (int w = 0; w < WhereCount; w++)
			if (tallies[g][w].n)
				Con_Printf ("aihear_survey:   %s, %s: %d / %d (%.0f%%)\n",
				            groups[g],
				            whereNames[w],
				            tallies[g][w].reacted,
				            tallies[g][w].n,
				            100.0f * tallies[g][w].reacted / tallies[g][w].n);
	Con_Printf ("aihear_survey: %d passed, %d failed\n", sv_.pass, sv_.fail);
	sv_.step = SurveyStep::Idle;
}

void surveyRestart ()
{
	sv_.step = SurveyStep::Load;
	sv_.frames = 0;
	Cbuf_AddText ("restart\n");
}

// you at the spot's monster's place, that monster gone, notarget while the map settles
void surveyPlace ()
{
	QCPP_VM ();
	const Ent p = edict (1);
	const int s = sv_.spots[sv_.spot];
	if (!liveMonster (s))
	{
		Con_Printf ("aihear_survey: spot %d (edict %d): no monster there now, skipped\n", sv_.spot, s);
		if (++sv_.spot >= sv_.spotCount)
			surveyFinish ();
		else
			surveyRestart ();
		return;
	}
	const Ent m = edict (s);
	sv_.at = m->origin;
	qc::VR_Stealth_Died (m); // (its Alert marker, if any)
	game::bi::remove (m);
	p.set (&qfields::flags, (float)((int)p->flags | flGod | flNotarget));
	bi::setorigin (Ent (p.ofs ()), sv_.at);
	p.set (&qfields::velocity, glm::vec3 (0.0f));
	sv_.frames = 0;
	sv_.step = SurveyStep::Settle;
}

void surveyShoot ()
{
	QCPP_VM ();
	const Ent p = edict (1);
	for (int i = 0; i < qcvm->num_edicts && i < maxEdicts; i++)
	{
		sv_.idle[i] = false;
		if (!liveMonster (i))
			continue;
		const Ent e = edict (i);
		sv_.idle[i] = e->enemy == G->world && e->stl_state == 0.0f;
		e.set (&qfields::stl_heard, 0.0f);
	}
	p.set (&qfields::flags, (float)((int)p->flags & ~flNotarget));
	bi::setorigin (Ent (p.ofs ()), sv_.at);
	p.set (&qfields::show_hostile, G->time + 1.0f);
	p.set (&qfields::stl_shot_time, -10.0f);
	qc::VR_Stealth_Shot (p, widShotgun);
	sv_.frames = 0;
	sv_.step = SurveyStep::Heard;
}

void surveyCount ()
{
	QCPP_VM ();
	const Ent p = edict (1);
	const glm::vec3 org = sv_.at;
	int here = 0, woke = 0;
	for (int i = 2; i < qcvm->num_edicts && i < maxEdicts; i++)
	{
		if (!sv_.idle[i] || !liveMonster (i))
			continue;
		const Ent e = edict (i);
		const glm::vec3 ear = e->origin + e->view_ofs;
		const float d = qbi::vlen (ear - org);
		if (d > surveyFar)
			continue;
		bi::traceline (org, ear, 1.0f, Ent (p.ofs ()));
		const bool inLine = G->trace_fraction >= 1.0f;
		const bool corner = !inLine && bi::pvsvisible (ear, org) != 0.0f;
		const bool applies = qc::VR_Stealth_Applies (e) != 0.0f;
		const bool amb = ((int)e->spawnflags & 1) != 0;
		const float hear = applies ? qc::VR_Stealth_Hearing (e) : 1.0f;
		const bool hostile = e->enemy == p;
		const bool alert = e->stl_state == stlAlert;
		const bool reacted = hostile || alert;
		Where w = Solid;
		if (inLine)
			w = d <= lineNear * hear ? LineNear : LineFar;
		else if (corner)
			w = d <= cornerNear * hear ? CornerNear : CornerFar;
		Tally& t = !applies ? sv_.quakes[w] : amb ? sv_.ambush[w] : sv_.plain[w];
		t.n++;
		t.reacted += reacted;
		here++;
		woke += reacted;
		const float ambushHear = Cvar_VariableValue ("vr_stealth_ambush_hear");
		bool should = false;
		if (applies && !amb)
			should = w == LineNear || w == CornerNear;
		else if (applies && amb)
			should = inLine && d <= ambushHear;
		const char* const how = hostile ? "Hostile" : alert ? "Alert" : "Idle";
		const bool bad = should && !reacted;
		Con_Printf ("aihear_survey: spot %d: %s%s #%d %.0f units %s%s: %s%s%s\n",
		            sv_.spot,
		            e->classname.c_str (),
		            amb ? " (ambush)" : "",
		            i,
		            d,
		            inLine   ? "in line"
		            : corner ? "round a corner"
		                     : "solid",
		            applies ? "" : " (Quake's AI)",
		            how,
		            e->stl_heard > 0.0f ? ", heard it" : "",
		            bad ? " -- FAIL: should react" : "");
		if (should)
			(reacted ? sv_.pass : sv_.fail)++;
	}
	Con_Printf ("aihear_survey: spot %d at %.0f %.0f %.0f: %d of %d idle monsters within %.0f reacted\n",
	            sv_.spot,
	            org.x,
	            org.y,
	            org.z,
	            woke,
	            here,
	            surveyFar);
	if (++sv_.spot >= sv_.spotCount)
		surveyFinish ();
	else
		surveyRestart ();
}

void surveyBegin ()
{
	QCPP_VM ();
	sv_ = Survey {};
	sv_.light0 = Cvar_VariableValue ("vr_stealth_light_force");
	Cvar_Set ("vr_stealth_light_force", "0");
	int cands[maxEdicts];
	int n = 0;
	for (int i = 2; i < qcvm->num_edicts && i < maxEdicts; i++)
		if (liveMonster (i))
		{
			const Ent e = edict (i);
			if (((int)e->flags & flOnGround) && !((int)e->flags & flFlySwim))
				cands[n++] = i;
		}
	for (int k = 0; k < n && sv_.spotCount < spotCap; k++)
	{
		const int pick = n <= spotCap ? k : (int)((long long)k * n / spotCap);
		if (pick < n)
			sv_.spots[sv_.spotCount++] = cands[pick];
		if (n > spotCap && sv_.spotCount >= spotCap)
			break;
	}
	Con_Printf (
	    "aihear_survey: %d grounded monsters, %d spots; a shotgun's shot (vr_stealth_noise_guns %g, "
	    "vr_stealth_ambush_deaf %g, vr_stealth_ambush_hear %g)\n",
	    n,
	    sv_.spotCount,
	    Cvar_VariableValue ("vr_stealth_noise_guns"),
	    Cvar_VariableValue ("vr_stealth_ambush_deaf"),
	    Cvar_VariableValue ("vr_stealth_ambush_hear"));
	if (!sv_.spotCount)
	{
		Con_Printf ("aihear_survey: 0 passed, 1 failed (no grounded monster on the map)\n");
		sv_.step = SurveyStep::Idle;
		return;
	}
	surveyPlace ();
}

void surveyFrame ()
{
	sv_.frames++;
	if (sv_.step == SurveyStep::Load)
	{
		if (svs.maxclients >= 1 && svs.clients[0].active && svs.clients[0].spawned && sv_.frames > 2)
			surveyPlace ();
		else if (sv_.frames > loadFrames)
		{
			Con_Printf ("aihear_survey: spot %d: timed out (the map's restart)\n", sv_.spot);
			sv_.fail++;
			surveyFinish ();
		}
	}
	else if (sv_.step == SurveyStep::Settle && sv_.frames >= settleFrames)
		surveyShoot ();
	else if (sv_.step == SurveyStep::Heard && sv_.frames >= heardFrames)
		surveyCount ();
}

// ---- 32: the allies -------------------------------------------------------------------------------------------------

enum class AllyStep
{
	Idle,
	Spawned, // V and B placed: until they stand
	Before, // case 3's first half: V fighting you, B looking away
	Cue, // the cue given: until heardFrames
};

enum AllyCase
{
	AllyHit,
	AllySpotted,
	AllyAlerted,
	AllyHitFighting,
	AllyAmbush,
	AllyCaseCount
};
constexpr const char* allyNames[AllyCaseCount] = {"V hit by you",
                                                  "V seeing you",
                                                  "V turned Alert",
                                                  "V hit again while fighting you (B turned to it after)",
                                                  "V hit, B in ambush"};

struct Allies
{
	AllyStep step = AllyStep::Idle;
	int which = 0, frames = 0, v = 0, b = 0, player = 0;
	float light0 = -1.0f, flags0 = 0.0f;
	glm::vec3 home {}, fwd {}, side {};
};
Allies al_;

void check (bool ok, const char* what)
{
	qc::VR_Test_Check (ok ? 1.0f : 0.0f, Str::engine (what));
}

float yawTo (glm::vec3 from, glm::vec3 to)
{
	const glm::vec3 d = to - from;
	return ZA_MATH_ATAN2F (d.y, d.x) * (180.0f / 3.14159265f);
}

void face (Ent m, float yaw)
{
	glm::vec3 a = m->angles;
	a.y = yaw;
	m.set (&qfields::angles, a);
	m.set (&qfields::ideal_yaw, yaw);
}

void allyRemove (int& m)
{
	if (m && !Ent (m).ed ()->free)
	{
		qc::VR_Stealth_Died (Ent (m));
		game::bi::remove (Ent (m));
	}
	m = 0;
}

void allyClear ()
{
	allyRemove (al_.v);
	allyRemove (al_.b);
}

void allyFinish ()
{
	QCPP_VM ();
	allyClear ();
	Cvar_SetValue ("vr_stealth_light_force", al_.light0);
	const Ent p (al_.player);
	if (p)
		p.set (&qfields::flags, al_.flags0);
	al_ = Allies {};
	qc::VR_Test_Verdict ();
}

void allyStart (int which)
{
	QCPP_VM ();
	allyClear ();
	G->sight_entity_time = -10.0f; // (the last case's grunts' sight relay: not handed to the next case's)
	if (which >= AllyCaseCount)
	{
		allyFinish ();
		return;
	}
	al_.which = which;
	const glm::vec3 vAt = al_.home + al_.fwd * allyAhead + glm::vec3 (0.0f, 0.0f, 8.0f);
	const glm::vec3 bAt = vAt + al_.side * allySide;
	al_.v = qc::VR_Test_Spawn (G->world, 0.0f, vAt, -1.0f).ofs ();
	al_.b = qc::VR_Test_Spawn (G->world, 0.0f, bAt, -1.0f).ofs ();
	if (!al_.v || !al_.b)
	{
		Con_Printf ("aihear_allies: %s: the grunts could not be placed\n", allyNames[which]);
		check (false, "the grunts placed");
		allyStart (which + 1);
		return;
	}
	const Ent v (al_.v), b (al_.b);
	face (v, yawTo (vAt, bAt) + 180.0f); // (V looks away from B and from you: what it does is its own)
	face (b, which == AllyHitFighting ? yawTo (vAt, bAt) : yawTo (bAt, vAt)); // B faces V (case 3: away, at first)
	if (which == AllyAmbush)
		b.set (&qfields::spawnflags, (float)((int)b->spawnflags | 1));
	al_.frames = 0;
	al_.step = AllyStep::Spawned;
}

const char* stateOf (Ent m)
{
	if (m->enemy != game::glob<QG_VIEW> ().world)
		return "Hostile";
	return m->stl_state == stlAlert ? "Alert" : "Idle";
}

void allyCue ()
{
	QCPP_VM ();
	const Ent v (al_.v), b (al_.b), p (al_.player);
	if (al_.which == AllyHit || al_.which == AllyHitFighting || al_.which == AllyAmbush)
		qc::T_Damage (v, p, p, 1.0f);
	else if (al_.which == AllySpotted)
		qc::VR_Stealth_Spot (v, p);
	else if (al_.which == AllyAlerted)
		qc::VR_Stealth_Alert (v, p->origin, 4.0f, 1.0f, 1.0f);
	(void)b;
	al_.frames = 0;
	al_.step = AllyStep::Cue;
}

void allyJudge ()
{
	QCPP_VM ();
	const Ent v (al_.v), b (al_.b), p (al_.player);
	const char* const name = allyNames[al_.which];
	Con_Printf ("aihear_allies: %s: V %s, B %s\n", name, stateOf (v), stateOf (b));
	if (al_.which == AllyAlerted)
	{
		check (v->stl_state == stlAlert, "V turned Alert");
		check (b->stl_state == stlAlert || b->enemy == p, "B, facing V, turned Alert with it");
	}
	else if (al_.which == AllyAmbush)
	{
		check (v->enemy == p, "V hit: Hostile at you");
		check (b->enemy == G->world && b->stl_state != stlAlert, "B in ambush stays Idle (Quake's ambush: no relay)");
	}
	else
	{
		check (v->enemy == p, "V Hostile at you");
		check (b->enemy == p,
		       al_.which == AllyHitFighting ? "B, turned to V as it is hit again, Hostile at you"
		                                    : "B, facing V, Hostile at you with it");
	}
	allyStart (al_.which + 1);
}

void allyFrame ()
{
	QCPP_VM ();
	al_.frames++;
	if (al_.v && Ent (al_.v).ed ()->free)
		al_.v = 0;
	if (al_.b && Ent (al_.b).ed ()->free)
		al_.b = 0;
	if (!al_.v || !al_.b)
	{
		Con_Printf ("aihear_allies: %s: a grunt gone\n", allyNames[al_.which]);
		check (false, "the grunts stay");
		allyStart (al_.which + 1);
		return;
	}
	const Ent v (al_.v), b (al_.b), p (al_.player);
	if (al_.step == AllyStep::Spawned && al_.frames >= spawnFrames)
	{
		check (v->enemy == G->world && b->enemy == G->world && v->stl_state == 0.0f && b->stl_state == 0.0f,
		       "V and B stand Idle (you dark: unseen)");
		if (al_.which == AllyHitFighting)
		{
			qc::VR_Stealth_Spot (v, p);
			// (Quake's sight relay, sight_entity, wakes a monster whose think falls within 0.1 s of V's waking, by
			// chance of its think's phase: cleared, so B is left to what it sees)
			G->sight_entity_time = -10.0f;
			al_.frames = 0;
			al_.step = AllyStep::Before;
			return;
		}
		allyCue ();
	}
	else if (al_.step == AllyStep::Before && al_.frames >= heardFrames)
	{
		Con_Printf ("aihear_allies: %s: before: V %s, B %s (looking away)\n", allyNames[al_.which], stateOf (v), stateOf (b));
		check (v->enemy == p && b->enemy != p, "V fighting you, B looking away not Hostile");
		face (b, yawTo (b->origin, v->origin));
		allyCue ();
	}
	else if (al_.step == AllyStep::Cue && al_.frames >= heardFrames)
		allyJudge ();
}

void allyBegin ()
{
	QCPP_VM ();
	qc::VR_Test_BeginFlags (Str::engine ("aihear_allies"), 1.0f); // (VR_TEST_LOUD: seen with developer 0)
	al_.player = edict (1).ofs ();
	const Ent p (al_.player);
	al_.flags0 = p->flags;
	al_.light0 = Cvar_VariableValue ("vr_stealth_light_force");
	Cvar_Set ("vr_stealth_light_force", "0");
	p.set (&qfields::flags, (float)((int)al_.flags0 | flGod));
	al_.home = p->origin;
	const float yaw = p->v_angle.y * (3.14159265f / 180.0f);
	al_.fwd = glm::vec3 (ZA_MATH_COSF (yaw), ZA_MATH_SINF (yaw), 0.0f);
	al_.side = glm::vec3 (-al_.fwd.y, al_.fwd.x, 0.0f);
	allyStart (0);
}

bool inGame ()
{
	return svs.maxclients >= 1 && svs.clients[0].active && svs.clients[0].spawned;
}
} // namespace

namespace qc
{
void VR_AiHearTest_Start (float which)
{
	if (!inGame ())
	{
		Con_Printf ("aihear: 0 passed, 1 failed (no player in the game)\n");
		return;
	}
	const Ent was = game::self ();
	QCPP_VM ();
	G->self = edict (1);
	if (which == 31.0f)
		surveyBegin ();
	else
		allyBegin ();
	G->self = was;
}

void VR_AiHearTest_Frame ()
{
	if (sv_.step == SurveyStep::Idle && al_.step == AllyStep::Idle)
		return;
	QCPP_VM ();
	const Ent was = G->self;
	if (inGame ())
		G->self = edict (1);
	if (sv_.step != SurveyStep::Idle)
		surveyFrame ();
	if (al_.step != AllyStep::Idle && inGame ())
		allyFrame ();
	G->self = was;
}
} // namespace qc
#endif // QVR_TESTS
