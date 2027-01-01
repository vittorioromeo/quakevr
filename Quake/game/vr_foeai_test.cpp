// vr_foeai_test.cpp -- the foe tactics' crouch in the open (vr_foeai.cpp; docs/vr-port/FOE_TACTICS.md), vr_agrunt_test
// 319. Ends on `agtest: test 319 over`.
//   319 foecrouch: a grunt with a shotgun and an enforcer with a nailgun go down on one knee before you in the open, fire
//       from there, their eyes lower, and get up again; the grunt gets up as soon as you come near; an ogre with a
//       shotgun, a knight with a sword and a grunt with the tactics off never go down.
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "vr/vr_weapon_ids.h"
#include "game_bi.h"
#include "decls/vr_armedgrunt.h"
#include "decls/vr.h"
#include "decls/vr_foeai.h"
#include "gview/vr_foeai_test.h"
#include "game_fields.h"
#include "game_ent.h"
#include "console.h"
#include "vr_armedkinds.h"

#ifdef QVR_TESTS

	#include <stdio.h>

namespace
{
namespace bi = game::bi;
using game::Ent;
using game::Str;

struct Case
{
	const char* name;
	float kind;
	float wid;
	bool tactics; // vr_foeai on
	bool crouches; // ... and it is to go down
	bool near; // you step up to it once it is down
};
constexpr Case cases[] = {
    {"a grunt with a shotgun", 0.0f, WID_SHOTGUN, true, true, false},
    {"an enforcer with a nailgun", 1.0f, WID_NAILGUN, true, true, false},
    {"a grunt with a shotgun, you coming near", 0.0f, WID_SHOTGUN, true, true, true},
    {"an ogre with a shotgun", armed::ogre, WID_SHOTGUN, true, false, false},
    {"a knight with a sword", 2.0f, WID_SWORD, true, false, false},
    {"a grunt with a shotgun, the tactics off", 0.0f, WID_SHOTGUN, false, false, false},
};
constexpr int kCases = sizeof cases / sizeof cases[0];
constexpr float kFar = 420.0f; // units it begins from you
constexpr float kFor = 11.0f; // s a case may take
constexpr float kUp = 1.0f; // s it may take to be up again once you are near

struct Run
{
	int cs;
	glm::vec3 home;
	float yaw;
	float t0;
	float clip; // its gun's, the frame before
	float eyes; // its eyes' height on its feet
	float lowest; // ... the lowest they came
	float deepest; // the deepest it went down (.vr_fa_crouch_n)
	float nearAt; // when you stepped up to it
	float upAt; // ... and it was up
	int downs; // times it went down
	int shots; // shots fired on its knee
	bool down, up; // on its knee now; up again once
	int bad;
	float chance, cover, evade, foeai; // the settings as they were
	char say[240]; // (a check's words: the engine's string keeps the pointer)
};
Run fc;

void Verdict (bool ok)
{
	qc::VR_AGT_Check (Str (PR_SetEngineString (fc.say)), ok ? 1.0f : 0.0f);
	fc.bad += ok ? 0 : 1;
}

Ent Spawn (QG_VIEW* G, const Ent you, const Case& c)
{
	const Ent was = G->self;
	const Ent g = bi::spawn ();
	G->self = g;
	const float a = fc.yaw * 0.0174532925f;
	const glm::vec3 at = fc.home + glm::vec3 (qbi::cos (a), qbi::sin (a), 0.0f) * kFar;
	bi::setorigin (g, at);
	E (g)->angles = glm::vec3 (0.0f, bi::vectoyaw (E (you)->origin - at), 0.0f);
	E (g)->weapon = c.wid;
	E (g)->weaponflags = 0.0f;
	qc::VR_AM_Spawn (c.kind);
	G->self = was;
	return g;
}

float Clip (const Ent g)
{
	const Ent p = E (g)->vr_ag_prop;
	return p && E (p)->weaponinst ? E (E (p)->weaponinst)->wi_clip : 0.0f;
}
} // namespace

namespace qc
{

void VR_FAT_Frame ()
{
	float* const qg = qcvm->globals;
	QG_VIEW* const G = (QG_VIEW*)qg;
	const Ent p = G->vr_agt_player;
	E (p)->health = 100.0f;
	E (p)->velocity = glm::vec3 (0.0f);
	if (G->vr_agt_step == 0.0f)
	{
		if (fc.cs == 0)
		{
			fc.home = E (p)->origin;
			fc.yaw = E (p)->angles.y;
			fc.bad = 0;
			fc.foeai = qvr::vr_foeai.value;
			fc.chance = qvr::vr_foeai_crouch_chance.value;
			fc.cover = qvr::vr_foeai_cover.value;
			fc.evade = qvr::vr_foeai_evade.value;
			bi::tune_set (QS ("vr_foeai_crouch_chance"), QS ("1"));
			Cvar_SetValueQuick (&qvr::vr_foeai_cover, 0.0f);
			Cvar_SetValueQuick (&qvr::vr_foeai_evade, 0.0f);
		}
		if (fc.cs >= kCases)
		{
			snprintf (fc.say, sizeof fc.say, "foecrouch: %d of %d cases failed", fc.bad, kCases);
			Verdict (fc.bad == 0);
			Cvar_SetValueQuick (&qvr::vr_foeai, fc.foeai);
			bi::tune_set (QS ("vr_foeai_crouch_chance"), bi::ftos (fc.chance));
			Cvar_SetValueQuick (&qvr::vr_foeai_cover, fc.cover);
			Cvar_SetValueQuick (&qvr::vr_foeai_evade, fc.evade);
			fc.cs = 0;
			Cvar_SetValueQuick (&qvr::vr_agrunt_test, 0.0f);
			return;
		}
		const Case& c = cases[fc.cs];
		Cvar_SetValueQuick (&qvr::vr_foeai, c.tactics ? 1.5f : 0.0f);
		qc::VR_AGT_ClearShots ();
		qc::VR_AGT_ClearWeapons ();
		bi::setorigin (p, fc.home);
		G->vr_agt_grunt = Spawn (G, p, c);
		qc::VR_AGT_Hunt (G->vr_agt_grunt);
		fc.t0 = G->time;
		fc.clip = Clip (G->vr_agt_grunt);
		fc.eyes = fc.lowest = E (G->vr_agt_grunt)->view_ofs.z;
		fc.deepest = fc.nearAt = fc.upAt = 0.0f;
		fc.downs = fc.shots = 0;
		fc.down = fc.up = false;
		G->vr_agt_step = 1.0f;
		return;
	}
	const Case& c = cases[fc.cs];
	const Ent g = G->vr_agt_grunt;
	const bool alive = !g.ed ()->free && E (g)->health > 0.0f;
	if (alive)
	{
		const float low = E (g)->vr_fa_crouch_n, clip = Clip (g);
		fc.deepest = qbi::max_ (fc.deepest, low);
		fc.lowest = qbi::min_ (fc.lowest, E (g)->view_ofs.z);
		fc.shots += low > 0.9f && clip < fc.clip ? 1 : 0;
		fc.clip = clip;
		if (!fc.down && low > 0.9f)
		{
			fc.down = true;
			fc.downs++;
			if (c.near && fc.nearAt == 0.0f)
			{
				glm::vec3 to = E (p)->origin - E (g)->origin;
				to.z = 0.0f;
				bi::setorigin (p, E (g)->origin + qbi::normalize (to) * 100.0f);
				fc.nearAt = G->time;
			}
		}
		else if (fc.down && low <= 0.0f)
		{
			fc.down = false;
			fc.up = true;
			fc.upAt = fc.upAt == 0.0f ? G->time : fc.upAt;
		}
	}
	const bool seen = c.crouches && fc.up && (c.near || fc.shots > 0);
	if (alive && !seen && G->time < fc.t0 + kFor)
	{
		return;
	}
	bool ok = alive;
	if (c.crouches)
	{
		ok = ok && fc.up && fc.lowest < fc.eyes - 4.0f && E (g)->view_ofs.z > fc.eyes - 0.5f;
		ok = ok && (c.near ? fc.upAt > 0.0f && fc.upAt - fc.nearAt <= kUp : fc.shots > 0);
	}
	else
	{
		ok = ok && fc.deepest == 0.0f;
	}
	snprintf (fc.say,
	          sizeof fc.say,
	          "foecrouch: %s: down %d times (%.2f deep), %d shots from its knee, its eyes %.0f to %.0f, %s%.1f s",
	          c.name,
	          fc.downs,
	          fc.deepest,
	          fc.shots,
	          fc.eyes,
	          fc.lowest,
	          c.near ? "up after " : "in ",
	          c.near ? fc.upAt - fc.nearAt : G->time - fc.t0);
	Verdict (ok);
	if (!g.ed ()->free)
	{
		qc::VR_AGT_Remove (g);
	}
	G->vr_agt_grunt = G->world;
	fc.cs++;
	G->vr_agt_step = 0.0f;
}

} // namespace qc

#endif // QVR_TESTS
