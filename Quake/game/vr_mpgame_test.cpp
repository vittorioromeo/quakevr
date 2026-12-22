// vr_mpgame_test.cpp -- vr_systems_test 99-101 (mpgame; his MP feedback 2026-12-07, items 6-8; archive/ROUND27.md "mpgame").
//   99 lancebot (a listen game: coop 1, a bot added with impulse 100, the Crystal Lance in the main hand: vr_ad_test 207,
//      flat-screen): the bot held 44 units in front of you, your thrust (the V key) hurts it, as it hurts another human.
//   100 infectdog (any open floor; -game ad: AD's crossbow knight, monster_dcrossbow, as a map spawns it; else the knight):
//      it is infected with a dog (the toolgun's row), killed by a plain blow: the dog rises a live monster (solid, damage
//      taken, stepping, no ragdoll, not a corpse), a blow of 5 hurts it and a big one kills it.
//   101 kickaim (any floor, nothing just in front): the front kick's aimed height (torsoAim, the server's) rises as the
//      camera looks up and stops at vr_flat_kick_aim_max over his feet; looking down it is the tilt's as before; a client
//      of another server draws its kick at the same height (ownAim) for each pitch.
// Each runs over frames (VR_MpGameTest_Frame, from VR_SysTest_Frame) and ends on its verdict line "<name>: N passed, M
// failed"; a step's give-up after giveUp seconds of game time is a FAIL.
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "decls/vr.h"
#include "decls/vr_ad.h"
#include "decls/vr_mg3.h"
#include "decls/combat.h"
#include "gview/vr_mpgame_test.h"
#include "game_fields.h"
#include "game_ent.h"
#include "../vr/vr_flatkick.hpp"
#include "../vr/vr_box3d.hpp"
#include "../vr/tunables/vr_tunables_flat.hpp"
#include "common.h"
#include "console.h"
#include "cvar.h"
#include "Zancle/Math/Abs.hpp"
#include "Zancle/Math/Cos.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Sin.hpp"

#ifdef QVR_TESTS

namespace mpgame_test
{
namespace bi = game::bi;

using game::Ent;
using game::Str;

constexpr float giveUp = 10.0f; // s of game time a step may wait
constexpr int flClient = 8, flMonster = 32;
constexpr float solidSlidebox = 3.0f, movetypeStep = 4.0f;
constexpr float botAhead = 44.0f; // units ahead of you the bot is held (the Lance's thrust reaches it)
constexpr float knightAhead = 160.0f;

enum class Kind
{
	None,
	LanceBot,
	InfectDog,
	KickAim
};

struct Run
{
	Kind kind = Kind::None;
	int step = 0;
	float started = 0.0f, at = 0.0f;
	int player = 0, other = 0, variant = 0;
	float h0 = 0.0f, lowest = 0.0f;
};
Run run;

const char* variantName ()
{
	return run.variant == 0 ? "plain kill" : run.variant == 1 ? "knocked down, then killed" : "a melee kill";
}

void check (bool ok, const char* what)
{
	qc::VR_Test_Check (ok ? 1.0f : 0.0f, Str::engine (what));
}

void finish ()
{
	run = Run {};
	qc::VR_Test_Verdict ();
}

Ent human ()
{
	return Ent (EDICT_TO_PROG (EDICT_NUM (1)));
}

glm::vec3 levelFwd (const Ent p)
{
	const float yaw = glm::radians (p->v_angle.y);
	return glm::vec3 (za::cos (yaw), za::sin (yaw), 0.0f);
}

// ---- 99 lancebot

int findBot ()
{
	for (int i = 1; i <= svs.maxclients; i++)
	{
		const Ent e (EDICT_TO_PROG (EDICT_NUM (i)));
		if (!e.ed ()->free && ((int)e->flags & flClient) && e->ishuman == 0.0f && e->health > 0.0f)
			return e.ofs ();
	}
	return 0;
}

void holdBot (const Ent p, const Ent bot)
{
	QCPP_VM ();
	const glm::vec3 spot = p->origin + levelFwd (p) * botAhead;
	bi::setorigin (bot, spot);
	bot.set (&qfields::velocity, glm::vec3 (0.0f));
	bot.set (&qfields::angles, glm::vec3 (0.0f, p->v_angle.y + 180.0f, 0.0f));
	bot.set (&qfields::v_angle, glm::vec3 (0.0f, p->v_angle.y + 180.0f, 0.0f));
	bot.set (&qfields::attack_finished, G->time + 1.0f); // (its own attacks held off)
	bot.set (&qfields::button0, 0.0f);
}

void lanceBotFrame ()
{
	QCPP_VM ();
	const Ent p = human ();
	if (run.step == 0)
	{
		run.other = findBot ();
		if (!run.other)
		{
			if (G->time > run.started + giveUp)
			{
				check (false, "a bot in the game (coop 1, impulse 100 first)");
				finish ();
			}
			return;
		}
		run.step = 1;
		run.at = G->time + 0.5f;
	}
	const Ent bot (run.other);
	if (bot.ed ()->free || !((int)bot->flags & flClient))
	{
		check (false, "the bot stayed in the game");
		finish ();
		return;
	}
	if (bot->health > 0.0f)
		holdBot (p, bot);
	if (run.step == 1 && G->time >= run.at)
	{
		run.h0 = bot->health;
		run.lowest = bot->health;
		Con_Printf ("lancebot: coop %g, deathmatch %g, teamplay %g; the bot %d (health %g, armour %g) held %g ahead\n",
		            G->coop,
		            G->deathmatch,
		            G->teamplay,
		            NUM_FOR_EDICT (bot.ed ()),
		            bot->health,
		            bot->armorvalue,
		            botAhead);
		bi::localcmd (Str (PR_SetEngineString ("vr_flat_punch main v\n")));
		run.step = 2;
		run.at = G->time + 2.0f;
		return;
	}
	if (run.step == 2)
	{
		run.lowest = za::min (run.lowest, bot->health);
		if (G->time < run.at)
			return;
		char line[200];
		q_snprintf (line, sizeof (line), "coop: your Lance thrust hurts the bot (its health %g -> %g)", run.h0, run.lowest);
		Con_Printf ("lancebot: %s\n", line);
		check (run.lowest < run.h0, line);
		finish ();
	}
}

// ---- 100 infectdog

void infectDogFrame ()
{
	QCPP_VM ();
	const Ent p = human ();
	if (run.step == 0)
	{
		const bool ad = qc::AD_Rules () != 0.0f;
		const char* cls = ad ? "monster_dcrossbow" : "monster_knight";
		const Ent was = G->self;
		const Ent m = bi::spawn ();
		G->self = m;
		bi::setorigin (m, p->origin + levelFwd (p) * knightAhead + glm::vec3 (0.0f, 0.0f, 8.0f));
		m.set (&qfields::angles, glm::vec3 (0.0f, p->v_angle.y + 180.0f, 0.0f));
		m.set (&qfields::classname, Str (PR_SetEngineString (cls)));
		// (AD's spawn functions are its ad_ ones: the map's classname read so, vr_ad_bridge.cpp)
		// (AD's own crossbow knight, not Quake VR's armed knight in its place: vr_agrunt_repl_crossbow 0 for its spawn;
		// his case: AD's death never turned it)
		const float repl = Cvar_VariableValue ("vr_agrunt_repl_crossbow");
		Cvar_SetValue ("vr_agrunt_repl_crossbow", 0.0f);
		float spawned = bi::callspawn (Str (PR_SetEngineString (cls)));
		if (spawned == 0.0f && ad)
			spawned = bi::callspawn (Str (PR_SetEngineString ("ad_monster_dcrossbow")));
		Cvar_SetValue ("vr_agrunt_repl_crossbow", repl);
		G->self = was;
		if (spawned == 0.0f || m.ed ()->free)
		{
			Con_Printf ("infectdog: %s: spawn function run %g, freed %d\n", cls, spawned, m.ed ()->free ? 1 : 0);
			check (false, "the knight spawned");
			finish ();
			return;
		}
		const float row = qc::VR_Infect_ByName (Str::engine ("dog"));
		qc::VR_Infect_Toolgun (m, row);
		Con_Printf ("infectdog: %s spawned as %s (ad %d), infected with row %g\n",
		            cls,
		            m.str (&qfields::classname).c_str (),
		            ad,
		            row);
		check (row > 0.0f && m->vr_mg3_infected == row, "the knight infected with a dog (the toolgun's row)");
		run.other = m.ofs ();
		run.step = 1;
		run.at = G->time + giveUp;
		return;
	}
	const Ent m (run.other);
	if (m.ed ()->free)
	{
		check (false, "the knight (then its dog) still there");
		finish ();
		return;
	}
	if (run.step == 1)
	{
		if (m->takedamage == 0.0f || m->health <= 0.0f)
		{
			if (G->time > run.at)
			{
				check (false, "the knight up (its own start)");
				finish ();
			}
			return;
		}
		// (variant 1: knocked down first, killed lying, its ragdoll's)
		if (run.variant == 1 && m->vr_knockdown != 1.0f)
		{
			qc::VR_Knockdown_Start (m);
			run.at = G->time + 0.5f;
			run.step = 3;
			return;
		}
		run.at = G->time;
		run.step = 3;
	}
	if (run.step == 3)
	{
		if (G->time < run.at)
			return;
		const float down = m->vr_knockdown;
		// a kill just over its health, a blow at a time (its plates take some): plain, or a melee blow (variant 2)
		for (int tries = 0; tries < 8 && m->vr_mg3_infected != 0.0f && m->health > 0.0f && !m.ed ()->free; tries++)
		{
			if (run.variant == 2)
				qc::T_Damage_VRMelee (m, p, p, m->health + 5.0f);
			else
				qc::T_Damage (m, p, p, m->health + 5.0f);
		}
		Con_Printf ("infectdog: %s: killed (knocked down %g): now %s, health %g, infected %g\n",
		            variantName (),
		            down,
		            m.str (&qfields::classname).c_str (),
		            m->health,
		            m->vr_mg3_infected);
		check (m.str (&qfields::classname) == Str::engine ("monster_dog") && m->health > 0.0f, "killed, it rose as a dog");
		run.step = 2;
		run.at = G->time + 1.0f;
		return;
	}
	if (run.step == 2)
	{
		if (G->time < run.at)
			return;
		const int num = NUM_FOR_EDICT (m.ed ());
		Con_Printf (
		    "infectdog: the dog: solid %g, movetype %g, takedamage %g, health %g, flags %g, deadflag %g, knockdown %g, "
		    "corpse %g, ragdoll %d, ad_classtype %g\n",
		    m->solid,
		    m->movetype,
		    m->takedamage,
		    m->health,
		    m->flags,
		    m->deadflag,
		    m->vr_knockdown,
		    m->vr_corpse,
		    qvr::box3d::isRagdoll (num) ? 1 : 0,
		    m->ad_classtype);
		check (m->solid == solidSlidebox, "the dog is solid (a slide box)");
		check (m->movetype == movetypeStep, "the dog steps (MOVETYPE_STEP)");
		check (m->takedamage != 0.0f && ((int)m->flags & flMonster), "the dog takes damage, a monster");
		check (m->deadflag == 0.0f && m->vr_corpse == 0.0f && m->vr_knockdown == 0.0f,
		       "the dog is neither dead, a corpse nor knocked down");
		check (!qvr::box3d::isRagdoll (num), "the dog is no ragdoll");
		const float h1 = m->health;
		qc::T_Damage (m, p, p, 5.0f);
		char line[160];
		q_snprintf (line, sizeof (line), "a blow of 5 hurts the dog (health %g -> %g)", h1, m->health);
		check (m->health < h1, line);
		qc::T_Damage (m, p, p, 200.0f);
		check (m.ed ()->free || m->health <= 0.0f, "a blow of 200 kills the dog");
		if (++run.variant < 3)
		{
			run.step = 0;
			return;
		}
		finish ();
	}
}

// ---- 101 kickaim

void kickAimRun ()
{
	const Ent p = human ();
	const edict_t* ed = p.ed ();
	const float yaw = p->v_angle.y;
	const float bottom = ed->v.absmin[2];
	const float most = qvr::flatkick::aimMax ();
	constexpr float pitches[] = {20.0f, 0.0f, -10.0f, -20.0f, -30.0f, -45.0f, -80.0f}; // (down +)
	float z[7] = {};
	bool found = false, alike = true;
	for (int i = 0; i < 7; i++)
	{
		const qvr::flatkick::Aim a = qvr::flatkick::torsoAim (ed, yaw, pitches[i]);
		z[i] = a.z - bottom;
		found = found || a.found;
		const float own = qvr::flatkick::ownAim (ed->v.origin[2], pitches[i]) - bottom;
		Con_Printf ("kickaim: pitch %g: the kick aimed %.1f over his feet (target %d); a client of another server %.1f\n",
		            pitches[i],
		            z[i],
		            a.target,
		            own);
		alike = alike && za::abs (own - z[i]) < 0.5f;
	}
	char line[200];
	q_snprintf (line, sizeof (line), "looking up 20 the kick goes higher than level (%.1f -> %.1f)", z[1], z[3]);
	check (z[3] > z[1] + 4.0f, line);
	bool rising = true;
	for (int i = 2; i < 7; i++)
		rising = rising && z[i] >= z[i - 1] - 0.01f;
	check (rising, "the higher the look, the higher the kick (never lower)");
	q_snprintf (line, sizeof (line), "looking 80 up it stops at vr_flat_kick_aim_max (%.1f, max %.1f)", z[6], most);
	check (za::abs (z[6] - most) < 0.05f, line);
	q_snprintf (line, sizeof (line), "looking down 20 the kick goes lower than level (%.1f -> %.1f)", z[1], z[0]);
	check (z[0] < z[1], line);
	if (!found)
		check (alike, "nothing in front: a client of another server draws its kick at the server's height at each pitch");
	else
		Con_Printf ("kickaim: something in front: the client's own-box height not compared\n");
	finish ();
}
} // namespace mpgame_test

namespace qc
{
void VR_MpGameTest_Start (float ask)
{
	using namespace mpgame_test;
	run = Run {};
	run.started = game::glob<QG_VIEW> ().time;
	run.kind = ask == 99.0f ? Kind::LanceBot : ask == 100.0f ? Kind::InfectDog : Kind::KickAim;
	qc::VR_Test_BeginFlags (Str::engine (ask == 99.0f ? "lancebot" : ask == 100.0f ? "infectdog" : "kickaim"), 1.0f);
	if (run.kind == Kind::KickAim)
	{
		QCPP_VM ();
		kickAimRun ();
	}
}

void VR_MpGameTest_Frame ()
{
	using namespace mpgame_test;
	if (run.kind == Kind::None)
		return;
	QCPP_VM ();
	if (!(svs.maxclients >= 1 && svs.clients[0].active && svs.clients[0].spawned))
	{
		if (G->time > run.started + giveUp)
		{
			check (false, "a player in the game");
			finish ();
		}
		return;
	}
	if (run.kind == Kind::LanceBot)
		lanceBotFrame ();
	else if (run.kind == Kind::InfectDog)
		infectDogFrame ();
}
} // namespace qc
#endif // QVR_TESTS
