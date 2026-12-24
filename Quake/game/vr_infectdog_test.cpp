// vr_infectdog_test.cpp -- infectdog's test (vr_agrunt_test 283), hand-written C++ (his words 2026-12-07: "If I have an
// armed humanoid that is infected with a dog ..., sometimes after it gets killed the dog that appears out of the corpse
// is in ragdoll form, but still chases the player and bites. It is untangible and invincible."). Ends on
// `agtest: test 283 over`.
// Armed humanoids (vr_agrunt_test_kind: a grunt, an enforcer), each infected with a dog (the toolgun's row,
// VR_Infect_Toolgun), killed kKinds ways, each kRounds times (the first right after the map's load; the game's random
// differs each time: the deathgun's hold and last shots):
//   0 shot (an ordinary death: deathgun holds its gun on the dying hand)
//   1 shot with last shots (vr_agrunt_deathgun_shots_chance 1)
//   2 a shotgun's pellets (small hits in one frame, the rest of the blast on what rose)
//   3 knocked down, then shot lying
//   4 a melee blow (T_Damage_VRMelee)
//   5 beheaded (.vr_headless), then shot
//   6 an explosion (T_RadiusDamage)
//   7 gibbed (far past its gib health)
//   8 staggered (VR_Knockdown_Stagger), then shot
//   9 knocked down, shot as it gets up (vr_knockdown 2)
//   10 your shotgun's blast at its chest (FireBulletsImpl: hit places, multi-damage, gore), a blast a frame
//   11 your round at its head
//   12 knocked down, a direct rocket (its hit, then its splash ignoring the struck one)
// Each kill hits once a frame till it turns. Each frame for kWatch s after it the dog is watched: solid (a slide box),
// taking damage, alive, not knocked down, not a corpse, never a ragdoll; its armed humanoid's gun fell (a thrown
// weapon more); then a blow of 5 hurts the dog and one of 200 kills it. Counters over all kills.
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "game_bi.h"
#include "decls/vr_armedgrunt.h"
#include "decls/vr_mg3.h"
#include "decls/combat.h"
#include "decls/weapons.h"
#include "decls/vr.h"
#include "gview/vr_infectdog_test.h"
#include "game_fields.h"
#include "game_ent.h"
#include "console.h"
#include "../vr/vr_box3d.hpp"

#ifdef QVR_TESTS

	#include <stdio.h>

namespace
{
namespace bi = game::bi;
using game::Ent;
using game::Str;

constexpr int kMsgs = 8;
constexpr int kKinds = 13;
constexpr int kBodies = 2; // vr_agrunt_test_kind 0 (a grunt), 1 (an enforcer)
constexpr int kRounds = 3;
constexpr int kCases = kKinds * kBodies * kRounds;
constexpr float kWatch = 2.5f; // s: the dog watched after the kill
constexpr float kSolidSlidebox = 3.0f;
constexpr int kClassname = 28; // (fld::classname)
constexpr const char* kKindNames[kKinds] =
    {"shot",
     "shot, last shots",
     "pellets",
     "knocked down, shot",
     "melee",
     "beheaded",
     "explosion",
     "gibbed",
     "staggered, shot",
     "getting up, shot",
     "your shotgun",
     "your round at its head",
     "knocked down, direct rocket"};

struct InfectDog
{
	int cs; // the case
	float t0; // when the step began
	int bad; // frames of this case's watch the dog was wrong
	int badKills; // kills whose dog was wrong some frame
	int kills; // kills that rose a dog
	int noDog; // kills that rose none
	int frame; // the kill's frames so far
	bool retried; // this case's armed humanoid spawned again (it never stood armed)
	int thrown0; // thrown weapons before the kill
	int noGun; // kills whose armed humanoid's gun never fell (gone with it)
	const char* was; // its classname before the kill
	float keep[9]; // the cvars as they were
	char first[300]; // this case's first wrong frame
	char msgs[kMsgs][400];
	int msg;
};
InfectDog idg;

const char* const kCvars[9] =
    {"vr_agrunt_deathgun",
     "vr_agrunt_deathgun_shots_chance",
     "vr_agrunt_test_kind",
     "vr_agrunt_shotdisarm",
     "vr_geomod",
     "vr_agarmor_skill0",
     "vr_agarmor_skill1",
     "vr_agarmor_skill2",
     "vr_agarmor_skill3"};

char* Msg ()
{
	return idg.msgs[idg.msg++ % kMsgs];
}

void SetCvar (const char* name, float v)
{
	char* val = Msg (); // (PR_SetEngineString keeps the pointer: a ring of buffers)
	snprintf (val, sizeof idg.msgs[0], "%g", v);
	bi::cvar_set (Str (PR_SetEngineString (name)), Str (PR_SetEngineString (val)));
}

void Check (const char* what, bool ok)
{
	qc::VR_AGT_Check (Str (PR_SetEngineString (what)), ok ? 1.0f : 0.0f);
}

const char* FnName (const game::Fn f)
{
	const int n = f.num ();
	if (n <= 0 || n >= qcvm->progs->numfunctions)
		return "none";
	return PR_GetString (qcvm->functions[n].s_name);
}

// What is wrong with the dog this frame ("" when nothing).
const char* DogWrong (const Ent d)
{
	const int num = NUM_FOR_EDICT (d.ed ());
	if (qvr::box3d::isRagdoll (num))
		return "a ragdoll";
	if (E (d)->solid != kSolidSlidebox)
		return "not solid";
	if (E (d)->takedamage == 0.0f)
		return "takes no damage";
	if (E (d)->health <= 0.0f || E (d)->deadflag != 0.0f)
		return "dead";
	if (E (d)->vr_knockdown != 0.0f)
		return "knocked down";
	if (E (d)->vr_corpse != 0.0f)
		return "a corpse";
	return "";
}

int CountThrown (Ent world)
{
	int n = 0;
	const Str cls (PR_SetEngineString ("thrown_weapon"));
	for (Ent e = bi::find (world, kClassname, cls); e; e = bi::find (e, kClassname, cls))
		n++;
	return n;
}

bool Alive (const Ent g)
{
	return !g.ed ()->free && E (g)->vr_mg3_infected != 0.0f && E (g)->health > 0.0f;
}

// This frame's blows of a kill of kind `kind` begun at `t0` (a hit a frame, as a player's shots land; the setup first).
void KillFrame (QG_VIEW* G, const Ent g, const Ent p, int kind, float t0, int frame)
{
	if (frame == 0)
	{
		E (g)->armorvalue = 0.0f; // (no armour taking its share)
		E (g)->armortype = 0.0f;
		if (kind == 3 || kind == 9 || kind == 12)
			qc::VR_Knockdown_Start (g);
		if (kind == 5)
			E (g)->vr_headless = 1.0f;
		if (kind == 8)
		{
			glm::vec3 fw = E (g)->origin - E (p)->origin;
			fw.z = 0.0f;
			qc::VR_Knockdown_Stagger (g, glm::normalize (fw), 1.0f, 0.5f);
		}
		if (kind != 7)
			return;
	}
	if ((kind == 3 || kind == 12) && G->time < t0 + 1.0f)
		return; // (lying a second)
	if (kind == 9 && E (g)->vr_knockdown != 2.0f && G->time < t0 + 8.0f)
		return; // (till it gets up)
	if (kind == 10 || kind == 11)
	{
		// your own gun's shot (FireBulletsImpl: hit places, multi-damage, gore): a shotgun's blast at its chest, one
		// round at its head
		const glm::vec3 from = E (p)->origin + E (p)->view_ofs;
		const glm::vec3 at = E (g)->origin + glm::vec3 (0.0f, 0.0f, kind == 11 ? 22.0f : 8.0f);
		const glm::vec3 dir = glm::normalize (at - from);
		const float pellet = G->vr_pellet_damage;
		G->vr_pellet_damage = kind == 11 ? 35.0f : 4.0f;
		const Ent was = G->self;
		G->self = p;
		qc::FireBulletsImpl (kind == 11 ? 1.0f : 6.0f, dir, glm::vec3 (0.02f, 0.02f, 0.0f), from, 2048.0f, 0.0f);
		G->self = was;
		G->vr_pellet_damage = pellet;
		return;
	}
	if (kind == 2)
	{
		for (int i = 0; i < 6 && !g.ed ()->free && E (g)->health > 0.0f; i++)
			qc::T_Damage (g, p, p, 4.0f); // (a blast's pellets, the last ones on what rose)
	}
	else if (kind == 4)
		qc::T_Damage_VRMelee (g, p, p, 15.0f);
	else if (kind == 6)
	{
		const Ent b = bi::spawn ();
		bi::setorigin (b, E (g)->origin);
		qc::T_RadiusDamage (b, p, 40.0f, G->world);
		bi::remove (b);
	}
	else if (kind == 7)
		qc::T_Damage (g, p, p, 300.0f);
	else if (kind == 12)
	{
		// A direct rocket: its hit, then its splash ignoring the one it struck (as T_MissileTouch does).
		const Ent b = bi::spawn ();
		bi::setorigin (b, E (g)->origin);
		qc::T_Damage (g, b, p, 110.0f); // (the rocket's hit)
		qc::T_RadiusDamage (b, p, 120.0f, g); // (its splash, the struck one ignored)
		bi::remove (b);
	}
	else
		qc::T_Damage (g, p, p, 12.0f);
}
} // namespace

namespace qc
{

void VR_AGID_Frame ()
{
	float* const qg = qcvm->globals;
	QG_VIEW* const G = (QG_VIEW*)qg;
	const Ent p = G->vr_agt_player;
	Ent g_ = G->vr_agt_grunt;

	E (p)->flags = (float)((int)E (p)->flags | 128); // (FL_GODMODE: the dog bites)
	const int kind = idg.cs % kKinds;
	const int body = (idg.cs / kKinds) % kBodies;
	if (G->vr_agt_step == 0.0f)
	{
		if (idg.cs == 0)
		{
			for (int i = 0; i < 9; i++)
				idg.keep[i] = bi::cvar (Str (PR_SetEngineString (kCvars[i])));
			// A detached armour plate can kill a freshly turned dog during
			// the watch. Test infection independently of random armour rolls.
			for (int i = 5; i < 9; i++)
				SetCvar (kCvars[i], 0.0f);
			idg.kills = idg.noDog = idg.badKills = idg.noGun = 0;
			SetCvar (kCvars[0], 1.0f); // (deathgun: on, as played; the vr_agrunt tests run with it off)
			SetCvar (kCvars[3], 0.0f); // (its killing shots never knock its gun out of its hand)
			SetCvar (kCvars[4], 0.0f); // (its rockets and blasts, all at one place, dug a crater there: the later dogs fell in it and died of the fall, or of the rubble)
		}
		// Each trial uses the same firing lane. Clear the preceding trial's
		// debris only after its whole watch and weapon-drop checks have run.
		qc::VR_AGT_ClearShots ();
		qc::VR_AGT_ClearWeapons ();
		qc::VR_AGT_ClearGibs ();
		if (idg.cs >= kCases)
		{
			char* const what = Msg ();
			snprintf (what,
			          sizeof idg.msgs[0],
			          "infectdog: %d kills rose a dog, %d none; %d dogs wrong (a ragdoll, not solid, no damage, dead or down); "
			          "%d guns gone with the body",
			          idg.kills,
			          idg.noDog,
			          idg.badKills,
			          idg.noGun);
			Check (what, idg.kills == kCases && idg.noDog == 0 && idg.badKills == 0 && idg.noGun == 0);
			for (int i = 0; i < 9; i++)
				SetCvar (kCvars[i], idg.keep[i]);
			SetCvar ("vr_agrunt_test", 0.0f);
			E (p)->flags = (float)((int)E (p)->flags & ~128);
			idg.cs = 0;
			return;
		}
		SetCvar (kCvars[1], kind == 1 ? 1.0f : 0.0f); // (last shots only in kind 1; elsewhere the deathgun's wild ones can kill the dog that just rose)
		SetCvar (kCvars[2], (float)body);
		G->vr_agt_grunt = g_ = qc::VR_AGT_Spawn (4.0f, 160.0f); // (a shotgun)
		qc::VR_Infect_Toolgun (g_, qc::VR_Infect_ByName (Str::engine ("dog")));
		idg.t0 = G->time;
		idg.bad = 0;
		idg.first[0] = 0;
		G->vr_agt_step = 1.0f;
		return;
	}
	if (G->vr_agt_step == 1.0f)
	{
		if (!E (g_)->takedamage || G->time < idg.t0 + 0.3f || !E (g_)->vr_ag_prop)
		{
			if (G->time > idg.t0 + 5.0f)
			{
				// (once more from a fresh spawn: a batch's earlier case may leave it disarmed; twice is a failure)
				if (idg.retried)
					Check ("infectdog: its armed humanoid never stood armed", false);
				Con_Printf ("infectdog: case %d: its armed humanoid never stood armed%s\n",
				            idg.cs,
				            idg.retried ? "" : ": spawned again");
				qc::VR_AGT_Remove (g_);
				G->vr_agt_grunt = G->world;
				if (idg.retried)
					idg.cs++;
				idg.retried = !idg.retried;
				G->vr_agt_step = 0.0f;
			}
			return; // (its arms posed and sent first)
		}
		idg.retried = false;
		idg.was = g_.str (&qfields::classname).c_str ();
		idg.t0 = G->time;
		idg.frame = 0;
		idg.thrown0 = CountThrown (G->world);
		G->vr_agt_step = 3.0f;
	}
	if (G->vr_agt_step == 3.0f)
	{
		if (Alive (g_) && G->time < idg.t0 + 12.0f)
		{
			KillFrame (G, g_, p, kind, idg.t0, idg.frame++);
			if (Alive (g_))
				return;
		}
		const char* const was = idg.was;
		const bool dog = !g_.ed ()->free && g_.str (&qfields::classname) == Str::engine ("monster_dog") &&
		                 E (g_)->health > 0.0f;
		Con_Printf ("infectdog: case %d (%s, %s): killed: now %s, health %g, infected %g\n",
		            idg.cs,
		            was,
		            kKindNames[kind],
		            g_.ed ()->free ? "freed" : g_.str (&qfields::classname).c_str (),
		            E (g_)->health,
		            E (g_)->vr_mg3_infected);
		if (!dog)
		{
			idg.noDog++;
			char* const what = Msg ();
			snprintf (what, sizeof idg.msgs[0], "infectdog: case %d (%s): no dog rose", idg.cs, kKindNames[kind]);
			Check (what, false);
			if (!g_.ed ()->free)
				qc::VR_AGT_Remove (g_);
			G->vr_agt_grunt = G->world;
			idg.cs++;
			G->vr_agt_step = 0.0f;
			return;
		}
		idg.kills++;
		idg.t0 = G->time;
		G->vr_agt_step = 2.0f;
		return;
	}
	// step 2: the dog each frame
	if (g_.ed ()->free)
	{
		snprintf (idg.first, sizeof idg.first, "freed at %.2f s", G->time - idg.t0);
		idg.bad++;
	}
	else if (const char* wrong = DogWrong (g_); *wrong)
	{
		if (!idg.bad)
		{
			snprintf (idg.first,
			          sizeof idg.first,
			          "%s at %.2f s: solid %g, takedamage %g, health %g, deadflag %g, knockdown %g, corpse %g, ragdoll %d, "
			          "think %s, model %s",
			          wrong,
			          G->time - idg.t0,
			          E (g_)->solid,
			          E (g_)->takedamage,
			          E (g_)->health,
			          E (g_)->deadflag,
			          E (g_)->vr_knockdown,
			          E (g_)->vr_corpse,
			          qvr::box3d::isRagdoll (NUM_FOR_EDICT (g_.ed ())) ? 1 : 0,
			          FnName (E (g_)->think),
			          g_.str (&qfields::model).c_str ());
		}
		idg.bad++;
	}
	if (G->time < idg.t0 + kWatch && !g_.ed ()->free)
		return;
	if (idg.bad)
		idg.badKills++;
	char* const what = Msg ();
	snprintf (what,
	          sizeof idg.msgs[0],
	          "infectdog: case %d (body %d, %s): the dog right every frame (%d wrong%s%s)",
	          idg.cs,
	          body,
	          kKindNames[kind],
	          idg.bad,
	          idg.bad ? ": first " : "",
	          idg.first);
	Check (what, idg.bad == 0);
	const int thrown = CountThrown (G->world);
	char* const gun = Msg ();
	snprintf (gun,
	          sizeof idg.msgs[0],
	          "infectdog: case %d: its gun fell as it turned (thrown weapons %d -> %d)",
	          idg.cs,
	          idg.thrown0,
	          thrown);
	Check (gun, thrown > idg.thrown0);
	idg.noGun += thrown > idg.thrown0 ? 0 : 1;
	if (!g_.ed ()->free)
	{
		const float h1 = E (g_)->health;
		qc::T_Damage (g_, p, p, 5.0f);
		char* const hurt = Msg ();
		snprintf (hurt,
		          sizeof idg.msgs[0],
		          "infectdog: case %d: a blow of 5 hurts the dog (%g -> %g)",
		          idg.cs,
		          h1,
		          E (g_)->health);
		Check (hurt, E (g_)->health < h1);
		qc::T_Damage (g_, p, p, 200.0f);
		Check ("infectdog: a blow of 200 kills the dog", g_.ed ()->free || E (g_)->health <= 0.0f);
		if (!g_.ed ()->free)
			qc::VR_AGT_Remove (g_);
	}
	G->vr_agt_grunt = G->world;
	idg.cs++;
	G->vr_agt_step = 0.0f;
}

} // namespace qc

#endif
