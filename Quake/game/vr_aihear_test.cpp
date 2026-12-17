// vr_aihear_test.cpp -- vr_systems_test 31-34 (aihear: his VR notes e1m1_2026-11-30_17-16-45 and 17-17-15: "some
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
//   33 (aihear_fight, where you stand: e1m1's bridge, scenario aihear_bridge; his words 2026-12-03, words_1203flat item
//   4: "most of the enemies in the map get alerted when I fight at the bridge"): every monster idle then is classed by
//   where it is from you (as 31 does; a line first meeting a door, lift or other moving brush: behind a shut door), then
//   12 shotgun shots 0.6 s apart, each hurting the nearest monster you see (god mode), and 4 s more for the cries, the
//   shares and the ones that came to look. Each monster's first reaction (Hostile, Alert or killed) is printed, the
//   totals by class. Checks: the ones in the room or near round a corner react; of the far or separated ones (far, behind
//   a shut door, through solid walls; not in ambush) at most fightFarMax do. Verdict "aihear_fight: N passed, M failed".
//   34 (aihear_noisebench, any map with monsters: e1m1, profiler3.sav; stealthnoise, ROUND28): a fixed set of noises
//   (gun and step from you put there, prop and blast from the world; three rounds) beside the map's first benchMonsters
//   monsters, each noise's think (VR_Stealth_NoiseThink) run at once and timed. Per noise a digest of every edict's
//   heard marks, stealth state, alert point and power and enemy, how many changed and its ms; at the end the digest of
//   them all and the times (mean, median, p99, max). The digests are the behaviour: the same between two builds (the
//   same game state) means the same monsters heard the same noises the same way. Verdict "aihear_noisebench: N passed,
//   M failed" (1 passed when some monster heard something).
// All run over frames (VR_AiHearTest_Frame, from VR_SysTest_Frame); every wait is a counted number of frames the AI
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
#include "Zancle/Base/BitCast.hpp"
#include "Zancle/Chrono/Clock.hpp"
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

// where a monster is from the shot (in line: the same room; round a corner: in its PVS; behind a door: the line first
// meets a door, lift or other moving brush, shut; solid: out of the PVS) and near or far (lineNear / cornerNear)
enum Where
{
	LineNear,
	LineFar,
	CornerNear,
	CornerFar,
	Door,
	Solid,
	WhereCount
};
constexpr const char* whereNames[WhereCount] =
    {"in line (same room), near",
     "in line (same room), far",
     "round a corner, near",
     "round a corner, far",
     "behind a shut door",
     "through solid walls"};

constexpr int maxEdicts = 8192;
constexpr float doorSide = 24.0f; // units: the lines beside the shot's line that look for a shut door

Where whereFrom (glm::vec3 org, glm::vec3 ear, float hear, Ent p)
{
	QCPP_VM ();
	const float d = qbi::vlen (ear - org);
	bi::traceline (org, ear, 1.0f, p);
	const bool inLine = G->trace_fraction >= 1.0f;
	bool door = !inLine && G->trace_ent != G->world;
	// (the line beside it too, a door's width off each side, above and below: a line clipping a shut door's frame)
	const glm::vec3 fwd = d > 1.0f ? (ear - org) / d : glm::vec3 (1.0f, 0.0f, 0.0f);
	const glm::vec3 side = glm::vec3 (-fwd.y, fwd.x, 0.0f) * doorSide;
	const glm::vec3 offs[4] = {side, -side, glm::vec3 (0.0f, 0.0f, doorSide), glm::vec3 (0.0f, 0.0f, -doorSide)};
	for (int k = 0; k < 4 && !inLine && !door; k++)
	{
		bi::traceline (org + offs[k], ear + offs[k], 1.0f, p);
		door = G->trace_fraction < 1.0f && G->trace_ent != G->world;
	}
	const bool corner = !inLine && !door && bi::pvsvisible (ear, org) != 0.0f;
	if (inLine)
		return d <= lineNear * hear && d <= surveyFar ? LineNear : LineFar;
	if (door)
		return Door;
	if (corner)
		return d <= cornerNear * hear && d <= surveyFar ? CornerNear : CornerFar;
	return Solid;
}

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
		const bool applies = qc::VR_Stealth_Applies (e) != 0.0f;
		const bool amb = ((int)e->spawnflags & 1) != 0;
		const float hear = applies ? qc::VR_Stealth_Hearing (e) : 1.0f;
		const bool hostile = e->enemy == p;
		const bool alert = e->stl_state == stlAlert;
		const bool reacted = hostile || alert;
		const Where w = whereFrom (org, ear, hear, Ent (p.ofs ()));
		const bool inLine = w == LineNear || w == LineFar;
		const bool corner = w == CornerNear || w == CornerFar;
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
		            inLine      ? "in line"
		            : corner    ? "round a corner"
		            : w == Door ? "behind a shut door"
		                        : "solid",
		            applies ? "" : " (Quake's AI)",
		            how,
		            e->stl_heard > 0.0f ? ", heard it" : "",
		            bad ? " -- FAIL: should react" : "");
		if (bad)
		{
			bi::traceline (org, ear, 1.0f, Ent (p.ofs ()));
			Con_Printf ("aihear_survey:   (it stands at %.0f %.0f %.0f; the line meets %s at %.0f %.0f %.0f)\n",
			            e->origin.x,
			            e->origin.y,
			            e->origin.z,
			            G->trace_ent->classname.c_str (),
			            G->trace_endpos.x,
			            G->trace_endpos.y,
			            G->trace_endpos.z);
		}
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

// ---- 33: a fight where you stand ------------------------------------------------------------------------------------

constexpr int fightShots = 12; // shots fired
constexpr int fightShotFrames = 43; // frames between them (0.6 s: a shotgun's pace)
constexpr int fightAfterFrames = 72 * 4; // frames after the last shot: the cries, the shares, the ones that came to look
constexpr float fightHit = 700.0f; // units: each shot hurts the nearest monster you see within this
constexpr float fightDamage = 20.0f; // a shot's hurt
constexpr float fightFarMax = 0.35f; // of the far/separated monsters, at most this share may react

enum class FightStep
{
	Idle,
	Firing,
	After,
};

struct Fight
{
	FightStep step = FightStep::Idle;
	int frames = 0, shots = 0, pass = 0, fail = 0;
	float flags0 = 0.0f, start = 0.0f;
	glm::vec3 at {};
	bool idle[maxEdicts] = {};
	float reactedAt[maxEdicts] = {}; // seconds into the fight it first reacted (Hostile, Alert or killed); <0: not
	Where where[maxEdicts] = {};
	float dist[maxEdicts] = {};
	bool applies[maxEdicts] = {}, amb[maxEdicts] = {};
	char cls[maxEdicts][24] = {};
};
Fight fi_;

void fightHurtNearest ()
{
	QCPP_VM ();
	const Ent p = edict (1);
	int best = 0;
	float bestD = fightHit;
	for (int i = 2; i < qcvm->num_edicts && i < maxEdicts; i++)
	{
		if (!liveMonster (i))
			continue;
		const Ent e = edict (i);
		const float d = qbi::vlen (e->origin - fi_.at);
		if (d >= bestD)
			continue;
		bi::traceline (fi_.at + p->view_ofs, e->origin + e->view_ofs, 1.0f, Ent (p.ofs ()));
		if (G->trace_fraction >= 1.0f)
		{
			best = i;
			bestD = d;
		}
	}
	if (best)
		qc::T_Damage (edict (best), p, p, fightDamage);
}

void fightShoot ()
{
	QCPP_VM ();
	const Ent p = edict (1);
	bi::setorigin (Ent (p.ofs ()), fi_.at);
	p.set (&qfields::velocity, glm::vec3 (0.0f));
	p.set (&qfields::show_hostile, G->time + 1.0f);
	p.set (&qfields::stl_shot_time, -10.0f);
	qc::VR_Stealth_Shot (p, widShotgun);
	fightHurtNearest ();
	fi_.shots++;
	fi_.frames = 0;
}

void fightWatch ()
{
	QCPP_VM ();
	const Ent p = edict (1);
	for (int i = 2; i < qcvm->num_edicts && i < maxEdicts; i++)
	{
		if (!fi_.idle[i] || fi_.reactedAt[i] >= 0.0f)
			continue;
		const Ent e = edict (i);
		const bool gone = EDICT_NUM (i)->free || e->health <= 0.0f;
		if (gone || e->enemy == p || e->stl_state == stlAlert)
			fi_.reactedAt[i] = G->time - fi_.start;
	}
}

void fightFinish ()
{
	QCPP_VM ();
	const Ent p = edict (1);
	p.set (&qfields::flags, fi_.flags0);
	Tally t[WhereCount];
	int idleN = 0, reactedN = 0, farN = 0, farReacted = 0;
	for (int i = 2; i < qcvm->num_edicts && i < maxEdicts; i++)
	{
		if (!fi_.idle[i])
			continue;
		const Where w = fi_.where[i];
		const bool reacted = fi_.reactedAt[i] >= 0.0f;
		const bool far = w == Solid || w == Door || w == CornerFar || w == LineFar;
		idleN++;
		reactedN += reacted;
		t[w].n++;
		t[w].reacted += reacted;
		if (far && fi_.applies[i] && !fi_.amb[i])
		{
			farN++;
			farReacted += reacted;
		}
		bool should = false;
		if (fi_.applies[i] && !fi_.amb[i])
			should = w == LineNear || w == CornerNear;
		const bool bad = should && !reacted;
		if (reacted)
			Con_Printf ("aihear_fight: %s%s #%d %.0f units %s: reacted at %.1f s%s\n",
			            fi_.cls[i],
			            fi_.amb[i] ? " (ambush)" : "",
			            i,
			            fi_.dist[i],
			            whereNames[w],
			            fi_.reactedAt[i],
			            fi_.applies[i] ? "" : " (Quake's AI)");
		else
			Con_Printf ("aihear_fight: %s%s #%d %.0f units %s: idle%s%s\n",
			            fi_.cls[i],
			            fi_.amb[i] ? " (ambush)" : "",
			            i,
			            fi_.dist[i],
			            whereNames[w],
			            fi_.applies[i] ? "" : " (Quake's AI)",
			            bad ? " -- FAIL: should react" : "");
		if (should)
			(reacted ? fi_.pass : fi_.fail)++;
	}
	for (int w = 0; w < WhereCount; w++)
		if (t[w].n)
			Con_Printf ("aihear_fight:   %s: %d / %d\n", whereNames[w], t[w].reacted, t[w].n);
	Con_Printf ("aihear_fight: %d of %d idle monsters reacted (far or separated, stealth AI not in ambush: %d of %d)\n",
	            reactedN,
	            idleN,
	            farReacted,
	            farN);
	const bool farOk = farN == 0 || farReacted <= fightFarMax * farN;
	if (!farOk)
		Con_Printf ("aihear_fight: FAIL: more than %.0f%% of the far or separated ones reacted\n", 100.0f * fightFarMax);
	(farOk ? fi_.pass : fi_.fail)++;
	Con_Printf ("aihear_fight: %d passed, %d failed\n", fi_.pass, fi_.fail);
	fi_.step = FightStep::Idle;
}

// the fight at your place: every monster idle now is noted with where it is from you (as the survey classes them)
void fightBegin ()
{
	QCPP_VM ();
	fi_ = Fight {};
	const Ent p = edict (1);
	fi_.flags0 = p->flags;
	p.set (&qfields::flags, (float)((int)p->flags | flGod));
	fi_.at = p->origin;
	fi_.start = G->time;
	const glm::vec3 org = fi_.at;
	bi::traceline (org, org + glm::vec3 (0.0f, 0.0f, 1024.0f), 1.0f, Ent (p.ofs ()));
	const float above = G->trace_endpos.z;
	bi::traceline (org, org - glm::vec3 (0.0f, 0.0f, 1024.0f), 1.0f, Ent (p.ofs ()));
	const float below = G->trace_endpos.z;
	int n = 0;
	for (int i = 2; i < qcvm->num_edicts && i < maxEdicts; i++)
	{
		fi_.reactedAt[i] = -1.0f;
		if (!liveMonster (i))
			continue;
		const Ent e = edict (i);
		if (e->enemy != G->world || e->stl_state != 0.0f)
			continue;
		const glm::vec3 ear = e->origin + e->view_ofs;
		const float d = qbi::vlen (ear - org);
		fi_.applies[i] = qc::VR_Stealth_Applies (e) != 0.0f;
		fi_.amb[i] = ((int)e->spawnflags & 1) != 0;
		const float hear = fi_.applies[i] ? qc::VR_Stealth_Hearing (e) : 1.0f;
		const Where w = whereFrom (org, ear, hear, Ent (p.ofs ()));
		fi_.where[i] = w;
		fi_.dist[i] = d;
		const char* const cn = e->classname.c_str ();
		for (int k = 0; k + 1 < (int)sizeof (fi_.cls[i]) && cn[k]; k++)
			fi_.cls[i][k] = cn[k];
		fi_.idle[i] = true;
		n++;
	}
	Con_Printf (
	    "aihear_fight: at %.0f %.0f %.0f (ceiling %.0f, floor %.0f), %d idle monsters; %d shotgun shots %.1f s "
	    "apart, each hurting the nearest one in sight (vr_stealth_noise_guns %g)\n",
	    org.x,
	    org.y,
	    org.z,
	    above,
	    below,
	    n,
	    fightShots,
	    fightShotFrames / 72.0f,
	    Cvar_VariableValue ("vr_stealth_noise_guns"));
	fi_.step = FightStep::Firing;
	fightShoot ();
}

void fightFrame ()
{
	fi_.frames++;
	fightWatch ();
	if (fi_.step == FightStep::Firing && fi_.frames >= fightShotFrames)
	{
		if (fi_.shots < fightShots)
			fightShoot ();
		else
		{
			fi_.step = FightStep::After;
			fi_.frames = 0;
		}
	}
	else if (fi_.step == FightStep::After && fi_.frames >= fightAfterFrames)
		fightFinish ();
}

// ---- 34: a fixed set of noises, timed, with who heard what ----------------------------------------------------------

} // namespace
namespace qc
{
void VR_Stealth_SnprofPrint ();
} // namespace qc
namespace
{
constexpr int benchMonsters = 96; // monsters a round's noises are made beside (the first ones in edict order)
constexpr int benchRounds = 3; // rounds over them (each noise's kind and side turned by the round)
constexpr float benchAside = 160.0f; // units: a noise this far beside its monster (short of a wall)

struct NoiseBench
{
	int monsters[benchMonsters] = {};
	int monsterCount = 0;
	za::U32 stateOf[maxEdicts] = {};
	double ms[benchMonsters * benchRounds] = {};
};
NoiseBench nb_;

za::U32 fnvAdd (za::U32 h, float f)
{
	const za::U32 bits = ZA_BIT_CAST (za::U32, f);
	for (int k = 0; k < 4; k++)
	{
		h ^= (bits >> (k * 8)) & 0xffu;
		h *= 16777619u;
	}
	return h;
}

// what a monster heard and how it took it: the noise's marks, its stealth state, its enemy
za::U32 heardState (int i)
{
	QCPP_VM ();
	const Ent e = edict (i);
	za::U32 h = 2166136261u;
	if (EDICT_NUM (i)->free)
		return h;
	h = fnvAdd (h, e->stl_heard);
	h = fnvAdd (h, e->stl_heard_kind);
	h = fnvAdd (h, (float)e->stl_heard_src.ofs ());
	h = fnvAdd (h, e->stl_state);
	h = fnvAdd (h, e->stl_phase);
	h = fnvAdd (h, e->stl_point.x);
	h = fnvAdd (h, e->stl_point.y);
	h = fnvAdd (h, e->stl_point.z);
	h = fnvAdd (h, e->stl_via);
	h = fnvAdd (h, e->stl_alert_power);
	h = fnvAdd (h, e->stl_alert_kind);
	h = fnvAdd (h, e->stl_lost_at.x);
	h = fnvAdd (h, e->stl_lost_at.y);
	h = fnvAdd (h, e->stl_lost_at.z);
	h = fnvAdd (h, (float)e->enemy.ofs ());
	return h;
}

void noiseBench ()
{
	QCPP_VM ();
	nb_ = NoiseBench {};
	const Ent p = edict (1);
	const float flags0 = p->flags;
	const glm::vec3 home = p->origin;
	p.set (&qfields::flags, (float)(((int)flags0 | flGod) & ~flNotarget));
	for (int i = 2; i < qcvm->num_edicts && i < maxEdicts && nb_.monsterCount < benchMonsters; i++)
		if (liveMonster (i))
			nb_.monsters[nb_.monsterCount++] = i;
	for (int i = 1; i < qcvm->num_edicts && i < maxEdicts; i++)
		nb_.stateOf[i] = heardState (i);
	const float kinds[4] = {G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, G->TRUE_, G->VR_ATT_DAGGER_, G->AID_LAVA_NAILS_};
	const char* const kindNames[4] = {"gun", "step", "prop", "blast"};
	const float ranges[4] = {1100.0f * Cvar_VariableValue ("vr_stealth_noise_guns"),
	                         Cvar_VariableValue ("vr_stealth_noise_run"),
	                         Cvar_VariableValue ("vr_stealth_noise_props"),
	                         960.0f * Cvar_VariableValue ("vr_stealth_noise_blasts")};
	Con_Printf ("aihear_noisebench: %d monsters, %d rounds; ranges gun %.0f step %.0f prop %.0f blast %.0f\n",
	            nb_.monsterCount,
	            benchRounds,
	            ranges[0],
	            ranges[1],
	            ranges[2],
	            ranges[3]);
	za::U32 all = 2166136261u;
	int n = 0, heardAll = 0;
	for (int r = 0; r < benchRounds; r++)
		for (int k = 0; k < nb_.monsterCount; k++)
		{
			const int mi = nb_.monsters[k];
			const Ent m = edict (mi);
			if (EDICT_NUM (mi)->free)
				continue;
			const int kind = (k + r) % 4;
			const float yaw = (float)(k * 37 + r * 90) * (3.14159265f / 180.0f);
			const glm::vec3 dir (ZA_MATH_COSF (yaw), ZA_MATH_SINF (yaw), 0.0f);
			const glm::vec3 from = m->origin + glm::vec3 (0.0f, 0.0f, 8.0f);
			bi::traceline (from, from + dir * benchAside, 1.0f, m);
			const glm::vec3 at = G->trace_endpos - dir * (16.0f * G->trace_fraction);
			const bool own = kind < 2;
			if (own)
			{
				bi::setorigin (Ent (p.ofs ()), at);
				p.set (&qfields::velocity, glm::vec3 (0.0f));
			}
			const Ent src = own ? Ent (p.ofs ()) : G->world;
			// (as VR_Stealth_Noise: the noise's entity, its think run now)
			const Ent ev = bi::spawn ();
			ev.set (&qfields::classname, Str::engine ("stl_noise"));
			bi::setorigin (ev, at);
			ev.set (&qfields::owner, src);
			ev.set (&qfields::dmg, ranges[kind]);
			ev.set (&qfields::cnt, kinds[kind]);
			const Ent was = G->self;
			G->self = ev;
			const za::I64 t0 = za::Clock::nowNanoseconds ();
			qc::VR_Stealth_NoiseThink ();
			const double ms = (double)(za::Clock::nowNanoseconds () - t0) / 1e6;
			G->self = was;
			nb_.ms[n] = ms;
			int heard = 0;
			za::U32 h = 2166136261u;
			for (int i = 2; i < qcvm->num_edicts && i < maxEdicts; i++)
			{
				const za::U32 s = heardState (i);
				heard += s != nb_.stateOf[i];
				nb_.stateOf[i] = s;
				h = (h ^ s) * 16777619u;
			}
			all = (all ^ h) * 16777619u;
			heardAll += heard;
			Con_Printf ("aihear_noisebench: noise %d %s at %.0f %.0f %.0f range %.0f: %d changed, digest %08x, %.3f ms\n",
			            n,
			            kindNames[kind],
			            at.x,
			            at.y,
			            at.z,
			            ranges[kind],
			            heard,
			            h,
			            ms);
			n++;
		}
	bi::setorigin (Ent (p.ofs ()), home);
	p.set (&qfields::flags, flags0);
	// the times: mean, median, p99, max
	double sorted[benchMonsters * benchRounds];
	double sum = 0.0;
	for (int i = 0; i < n; i++)
	{
		sorted[i] = nb_.ms[i];
		sum += nb_.ms[i];
		for (int j = i; j > 0 && sorted[j] < sorted[j - 1]; j--)
		{
			const double t = sorted[j];
			sorted[j] = sorted[j - 1];
			sorted[j - 1] = t;
		}
	}
	if (n > 0)
		Con_Printf (
		    "aihear_noisebench: %d noises, %d changes, digest %08x; ms a noise: mean %.3f median %.3f p99 %.3f max "
		    "%.3f, total %.1f\n",
		    n,
		    heardAll,
		    all,
		    sum / n,
		    sorted[n / 2],
		    sorted[(n * 99) / 100],
		    sorted[n - 1],
		    sum);
	const bool ok = n > 0 && heardAll > 0;
	Con_Printf ("aihear_noisebench: %d passed, %d failed\n", ok ? 1 : 0, ok ? 0 : 1);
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
	else if (which == 33.0f)
		fightBegin ();
	else if (which == 34.0f)
		noiseBench ();
	else
		allyBegin ();
	G->self = was;
}

void VR_AiHearTest_Frame ()
{
	if (sv_.step == SurveyStep::Idle && al_.step == AllyStep::Idle && fi_.step == FightStep::Idle)
		return;
	QCPP_VM ();
	const Ent was = G->self;
	if (inGame ())
		G->self = edict (1);
	if (sv_.step != SurveyStep::Idle)
		surveyFrame ();
	if (fi_.step != FightStep::Idle && inGame ())
		fightFrame ();
	if (al_.step != AllyStep::Idle && inGame ())
		allyFrame ();
	G->self = was;
}
} // namespace qc
#endif // QVR_TESTS
