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

// The other tactics, off meanwhile: some crouch too (a lunge's wind-up).
constexpr const char* kOthers[] =
    {"vr_foeai_evade", "vr_foeai_cover", "vr_foeai_cover_reload", "vr_foeai_lunge", "vr_foeai_runby", "vr_foeai_leap", "vr_foeai_charge"};
constexpr int kOther = (int)Q_COUNTOF (kOthers);

void Verdict (QG_VIEW* G, Str say, bool ok)
{
	qc::VR_AGT_Check (say, ok ? 1.0f : 0.0f);
	G->vr_fat_bad += ok ? 0.0f : 1.0f;
}

Ent Spawn (QG_VIEW* G, const Ent you, const Case& c)
{
	const Ent was = G->self;
	const Ent g = bi::spawn ();
	G->self = g;
	const float a = G->vr_fat_yaw * 0.0174532925f;
	const glm::vec3 at = G->vr_fat_home + glm::vec3 (qbi::cos (a), qbi::sin (a), 0.0f) * kFar;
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
		if (G->vr_fat_cs == 0.0f)
		{
			G->vr_fat_home = E (p)->origin;
			G->vr_fat_yaw = E (p)->angles.y;
			G->vr_fat_bad = 0.0f;
			G->vr_fat_foeai = qvr::vr_foeai.value;
			G->vr_fat_chance = qvr::vr_foeai_crouch_chance.value;
			bi::tune_set (QS ("vr_foeai_crouch_chance"), QS ("1"));
			static_assert (kOther <= (int)Q_COUNTOF (G->vr_fat_others));
			for (int i = 0; i < kOther; i++)
			{
				G->vr_fat_others[i] = Cvar_VariableValue (kOthers[i]);
				Cvar_SetValue (kOthers[i], 0.0f);
			}
		}
		if (G->vr_fat_cs >= (float)kCases)
		{
			Verdict (G,
			         bi::sprintf (QS ("foecrouch: %.0f of %.0f cases failed"), G->vr_fat_bad, (float)kCases),
			         G->vr_fat_bad == 0.0f);
			Cvar_SetValueQuick (&qvr::vr_foeai, G->vr_fat_foeai);
			bi::tune_set (QS ("vr_foeai_crouch_chance"), bi::ftos (G->vr_fat_chance));
			for (int i = 0; i < kOther; i++)
			{
				Cvar_SetValue (kOthers[i], G->vr_fat_others[i]);
			}
			G->vr_fat_cs = 0.0f;
			Cvar_SetValueQuick (&qvr::vr_agrunt_test, 0.0f);
			return;
		}
		const Case& c = cases[(int)G->vr_fat_cs];
		Cvar_SetValueQuick (&qvr::vr_foeai, c.tactics ? 1.5f : 0.0f);
		qc::VR_AGT_ClearShots ();
		qc::VR_AGT_ClearWeapons ();
		bi::setorigin (p, G->vr_fat_home);
		G->vr_agt_grunt = Spawn (G, p, c);
		qc::VR_AGT_Hunt (G->vr_agt_grunt);
		G->vr_fat_t0 = G->time;
		G->vr_fat_clip = Clip (G->vr_agt_grunt);
		G->vr_fat_eyes = G->vr_fat_lowest = E (G->vr_agt_grunt)->view_ofs.z;
		G->vr_fat_deepest = G->vr_fat_near_at = G->vr_fat_up_at = 0.0f;
		G->vr_fat_downs = G->vr_fat_shots = 0.0f;
		G->vr_fat_down = G->vr_fat_up = false;
		G->vr_agt_step = 1.0f;
		return;
	}
	const Case& c = cases[(int)G->vr_fat_cs];
	const Ent g = G->vr_agt_grunt;
	const bool alive = !g.ed ()->free && E (g)->health > 0.0f;
	if (alive)
	{
		const float low = E (g)->vr_fa_crouch_n, clip = Clip (g);
		G->vr_fat_deepest = qbi::max_ (G->vr_fat_deepest, low);
		G->vr_fat_lowest = qbi::min_ (G->vr_fat_lowest, E (g)->view_ofs.z);
		G->vr_fat_shots += low > 0.9f && clip < G->vr_fat_clip ? 1.0f : 0.0f;
		G->vr_fat_clip = clip;
		if (!G->vr_fat_down && low > 0.9f)
		{
			G->vr_fat_down = true;
			G->vr_fat_downs += 1.0f;
			if (c.near && G->vr_fat_near_at == 0.0f)
			{
				glm::vec3 to = E (p)->origin - E (g)->origin;
				to.z = 0.0f;
				bi::setorigin (p, E (g)->origin + qbi::normalize (to) * 100.0f);
				G->vr_fat_near_at = G->time;
			}
		}
		else if (G->vr_fat_down && low <= 0.0f)
		{
			G->vr_fat_down = false;
			G->vr_fat_up = true;
			G->vr_fat_up_at = G->vr_fat_up_at == 0.0f ? G->time : G->vr_fat_up_at;
		}
	}
	const bool seen = c.crouches && G->vr_fat_up && (c.near || G->vr_fat_shots > 0);
	if (alive && !seen && G->time < G->vr_fat_t0 + kFor)
	{
		return;
	}
	bool ok = alive;
	if (c.crouches)
	{
		ok = ok && G->vr_fat_up && G->vr_fat_lowest < G->vr_fat_eyes - 4.0f && E (g)->view_ofs.z > G->vr_fat_eyes - 0.5f;
		ok = ok && (c.near ? G->vr_fat_up_at > 0.0f && G->vr_fat_up_at - G->vr_fat_near_at <= kUp : G->vr_fat_shots > 0);
	}
	else
	{
		ok = ok && G->vr_fat_deepest == 0.0f;
	}
	Verdict (G,
	         bi::sprintf (QS ("foecrouch: %s: down %.0f times (%.2f deep), %.0f shots from its knee, its eyes down to %.0f, %s %.1f s"),
	                      Str (PR_SetEngineString (c.name)),
	                      G->vr_fat_downs,
	                      G->vr_fat_deepest,
	                      G->vr_fat_shots,
	                      G->vr_fat_lowest,
	                      c.near ? QS ("up after") : QS ("in"),
	                      c.near ? G->vr_fat_up_at - G->vr_fat_near_at : G->time - G->vr_fat_t0),
	         ok);
	if (!g.ed ()->free)
	{
		qc::VR_AGT_Remove (g);
	}
	G->vr_agt_grunt = G->world;
	G->vr_fat_cs += 1.0f;
	G->vr_agt_step = 0.0f;
}

} // namespace qc

#endif // QVR_TESTS
