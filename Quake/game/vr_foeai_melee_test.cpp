// vr_foeai_melee_test.cpp -- the blades' tactics (vr_foeai_melee.cpp): vr_agrunt_test 322, ends on `agtest: test 322 over`.
//   foemelee: a grunt with a sword, one with an axe and a knight, each told to lunge, to strike in passing and to leap: it
//   does, its blow reaches you standing still while it is at it, it ends on the floor (past you, for the strike in passing;
//   in the air between, for the leap). A lunge reaches you walking backwards, misses you out of its line, stops at a parry.
//   One that weaves goes to both sides and arrives. An ogre does none of it.
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "game_consts.h"
#include "vr/vr_weapon_ids.h"
#include "game_bi.h"
#include "decls/vr_foeai.h"
#include "decls/vr_armedgrunt.h"
#include "decls/vr_armedgrunt_play.h"
#include "decls/combat.h"
#include "decls/vr.h"
#include "gview/vr_foeai_melee_test.h"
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

enum class You : unsigned char
{
	stand,
	back, // walking backwards
	aside, // out of its line as it goes
	parry,
	watch, // it weaves
	ogre,
};

struct Case
{
	const char* name;
	foeai::Act act; // the one it is to begin (none: whatever it does)
	float kind;
	float wid;
	float from; // units away it begins
	You you;
};

constexpr Case kCases[] = {
    {"lunge, a grunt's sword", foeai::lunge, 0.0f, WID_SWORD, 280.0f, You::stand},
    {"lunge, a grunt's axe", foeai::lunge, 0.0f, WID_AXE, 280.0f, You::stand},
    {"lunge, a knight", foeai::lunge, 2.0f, WID_SWORD, 280.0f, You::stand},
    {"in passing, a grunt's sword", foeai::runBy, 0.0f, WID_SWORD, 380.0f, You::stand},
    {"in passing, a grunt's axe", foeai::runBy, 0.0f, WID_AXE, 380.0f, You::stand},
    {"in passing, a knight", foeai::runBy, 2.0f, WID_SWORD, 380.0f, You::stand},
    {"leap, a grunt's sword", foeai::leap, 0.0f, WID_SWORD, 300.0f, You::stand},
    {"leap, a grunt's axe", foeai::leap, 0.0f, WID_AXE, 300.0f, You::stand},
    {"leap, a knight", foeai::leap, 2.0f, WID_SWORD, 300.0f, You::stand},
    {"lunge, you walking backwards", foeai::lunge, 0.0f, WID_SWORD, 150.0f, You::back},
    {"lunge, you out of its line", foeai::lunge, 0.0f, WID_SWORD, 200.0f, You::aside},
    {"lunge, parried", foeai::lunge, 0.0f, WID_SWORD, 200.0f, You::parry},
    {"weave", foeai::none, 0.0f, WID_SWORD, 560.0f, You::watch},
    {"an ogre with a sword", foeai::none, armed::ogre, WID_SWORD, 380.0f, You::ogre},
};
constexpr int kCount = (int)Q_COUNTOF (kCases);
constexpr float kCaseTime = 8.0f; // s a case may take
constexpr float kBackSpeed = 200.0f;
constexpr float kBackFrom = 250.0f; // units ahead of where you stand you begin to walk back

// The settings it needs, with their values for it.
struct Setting
{
	const char* name;
	const char* set;
};

constexpr Setting kSettings[] = {
    {"vr_foeai", "2"}, // (never left to chance)
    {"vr_foeai_lunge", "1"},
    {"vr_foeai_weave", "1"},
    {"vr_foeai_runby", "1"},
    {"vr_foeai_leap", "1"},
    {"vr_enemy_shove", "0"},
    {"vr_agrunt_preparry", "0"},
};
constexpr int kKept = (int)Q_COUNTOF (kSettings);

void Set (const char* name, const char* value)
{
	Cvar_Set (name, value);
}

void Chances (float lunge, float pass, float leap)
{
	bi::tune_set (QS ("vr_foeai_lunge_chance"), bi::sprintf (QS ("%g"), lunge));
	bi::tune_set (QS ("vr_foeai_runby_chance"), bi::sprintf (QS ("%g"), pass));
	bi::tune_set (QS ("vr_foeai_leap_chance"), bi::sprintf (QS ("%g"), leap));
}

void KeepSettings ()
{
	QCPP_VM ();
	static_assert (kKept <= (int)Q_COUNTOF (G->vr_fmt_keep));
	G->vr_fmt_chances = glm::vec3 (qvr::vr_foeai_lunge_chance.value,
	                               qvr::vr_foeai_runby_chance.value,
	                               qvr::vr_foeai_leap_chance.value);
	Chances (1.0f, 1.0f, 1.0f);
	for (int i = 0; i < kKept; i++)
	{
		G->vr_fmt_keep[i] = Cvar_VariableValue (kSettings[i].name);
		Set (kSettings[i].name, kSettings[i].set);
	}
}

void PutBackSettings ()
{
	QCPP_VM ();
	Chances (G->vr_fmt_chances.x, G->vr_fmt_chances.y, G->vr_fmt_chances.z);
	for (int i = 0; i < kKept; i++)
	{
		Cvar_SetValue (kSettings[i].name, G->vr_fmt_keep[i]);
	}
}

glm::vec3 Ahead ()
{
	QCPP_VM ();
	const float a = G->vr_fmt_yaw * 0.0174532925f;
	return glm::vec3 (qbi::cos (a), qbi::sin (a), 0.0f);
}

void Say (Str what, bool ok)
{
	QCPP_VM ();
	qc::VR_AGT_Check (what, ok ? 1.0f : 0.0f);
	G->vr_fmt_bad += ok ? 0.0f : 1.0f;
}

void Begin (const Case& c)
{
	QCPP_VM ();
	const Ent p = G->vr_agt_player;
	qc::VR_AGT_ClearWeapons ();
	qc::VR_AGPT_EmptyHand (p);
	const bool any = c.you == You::ogre;
	Set ("vr_foeai_lunge", any || c.act == foeai::lunge ? "1" : "0");
	Set ("vr_foeai_runby", any || c.act == foeai::runBy ? "1" : "0");
	Set ("vr_foeai_leap", any || c.act == foeai::leap ? "1" : "0");
	Set ("vr_foeai_weave", any || c.you == You::watch ? "1" : "0");
	const glm::vec3 you = G->vr_fmt_home + Ahead () * (c.you == You::back ? kBackFrom : 0.0f);
	bi::setorigin (p, you);
	p.set (&qfields::vr_fm_struck, 0.0f);
	const Ent g = bi::spawn ();
	{
		const game::SelfScope scope (g);
		bi::setorigin (g, you + Ahead () * c.from);
		g.set (&qfields::angles, glm::vec3 (0.0f, bi::vectoyaw (-Ahead ()), 0.0f));
		g.set (&qfields::weapon, c.wid);
		qc::VR_AM_Spawn (c.kind);
	}
	G->vr_agt_grunt = g;
	qc::VR_AGT_Hunt (g);
	G->vr_fmt_t0 = G->time;
	G->vr_fmt_begun = G->vr_fmt_put = false;
	G->vr_fmt_top = G->vr_fmt_left = G->vr_fmt_right = G->vr_fmt_d0 = 0.0f;
	G->vr_fmt_hits = 0;
}

// Where you are this frame.
void Move (const Case& c, Ent p)
{
	QCPP_VM ();
	glm::vec3 at = G->vr_fmt_home;
	glm::vec3 goes (0.0f, 0.0f, 0.0f);
	if (c.you == You::back)
	{
		const float gone = qbi::min_ (kBackFrom + 60.0f, (G->time - G->vr_fmt_t0) * kBackSpeed);
		at = at + Ahead () * (kBackFrom - gone);
		goes = Ahead () * (gone < kBackFrom + 60.0f ? -kBackSpeed : 0.0f);
	}
	else if (c.you == You::aside && G->vr_fmt_put)
	{
		at = at + glm::vec3 (-Ahead ().y, Ahead ().x, 0.0f) * 90.0f;
	}
	at.z = p->origin.z;
	bi::setorigin (p, at);
	p.set (&qfields::velocity, goes);
	p.set (&qfields::health, 100.0f);
}
} // namespace

namespace qc
{

void VR_AGFoeMelee_Frame ()
{
	QCPP_VM ();
	const Ent p = G->vr_agt_player;
	Str say {};
	if (G->vr_agt_step == 0.0f)
	{
		if (G->vr_fmt_cs == 0)
		{
			G->vr_fmt_home = p->origin;
			G->vr_fmt_yaw = 90.0f * qbi::rint (p->angles.y / 90.0f);
			G->vr_fmt_bad = 0;
			KeepSettings ();
		}
		if (G->vr_fmt_cs >= kCount)
		{
			say = bi::sprintf (QS ("foemelee: %.0f of %.0f cases failed"), G->vr_fmt_bad, (float)kCount);
			Say (say, G->vr_fmt_bad == 0.0f);
			PutBackSettings ();
			bi::setorigin (p, G->vr_fmt_home);
			Cvar_SetValueQuick (&qvr::vr_agrunt_test, 0.0f);
			G->vr_fmt_cs = 0;
			return;
		}
		Begin (kCases[(int)G->vr_fmt_cs]);
		G->vr_agt_step = 1.0f;
		return;
	}
	const Case& c = kCases[(int)G->vr_fmt_cs];
	const Ent g = G->vr_agt_grunt;
	Move (c, p);
	const float after = G->time - G->vr_fmt_t0;
	const bool alive = !g.ed ()->free && g->health > 0.0f;
	const glm::vec3 to = alive ? g->origin - p->origin : glm::vec3 (0.0f, 0.0f, 0.0f);
	const float ahead = qdot (to, Ahead ());
	const float side = to.x * -Ahead ().y + to.y * Ahead ().x;
	const int act = alive ? (int)g->vr_fa_act : 0;
	bool over = !alive || after > kCaseTime;
	bool ok = false;

	if (c.you == You::watch)
	{
		G->vr_fmt_left = qbi::max_ (G->vr_fmt_left, side);
		G->vr_fmt_right = qbi::max_ (G->vr_fmt_right, -side);
		const bool there = alive && ahead < 130.0f;
		over = over || there;
		ok = there && G->vr_fmt_left + G->vr_fmt_right > 40.0f;
		say = bi::sprintf (QS ("foemelee: %s: by you after %.1f s, %.0f units to its one side, %.0f to the other"),
		                   Str (PR_SetEngineString (c.name)),
		                   after,
		                   G->vr_fmt_left,
		                   G->vr_fmt_right);
	}
	else if (c.you == You::ogre)
	{
		G->vr_fmt_begun = G->vr_fmt_begun || act == foeai::lunge || act == foeai::runBy || act == foeai::leap;
		over = over || G->vr_fmt_begun || after > 4.0f;
		ok = alive && !G->vr_fmt_begun;
		say = bi::sprintf (QS ("foemelee: %s: %s"),
		                   Str (PR_SetEngineString (c.name)),
		                   G->vr_fmt_begun ? QS ("began one of them") : QS ("none of them"));
	}
	else
	{
		if (!G->vr_fmt_begun && alive && act == c.act)
		{
			G->vr_fmt_begun = true;
			G->vr_fmt_d0 = ahead;
			G->vr_fmt_dmg0 = G->vr_ag_player_dmg;
			G->vr_fmt_z0 = g->origin.z;
		}
		if (G->vr_fmt_begun)
		{
			G->vr_fmt_top = alive ? qbi::max_ (G->vr_fmt_top, g->origin.z - G->vr_fmt_z0) : G->vr_fmt_top;
			G->vr_fmt_hits = G->vr_ag_player_dmg > G->vr_fmt_dmg0 ? 1 : G->vr_fmt_hits;
			if (!G->vr_fmt_put && act == c.act && g->vr_fm_phase == 1.0f)
			{
				G->vr_fmt_put = true; // (it has just gone off)
				G->vr_fmt_put_at = G->time;
				if (c.you == You::parry)
				{
					qc::VR_Parry_InterruptFor (g, p, 1.0f);
				}
			}
			over = over || act != c.act;
		}
		const bool floor = alive && ((int)g->flags & (int)qk::FL_ONGROUND) != 0;
		const bool hit = G->vr_fmt_hits != 0;
		const bool quick = G->vr_fmt_put && G->time - G->vr_fmt_put_at < 0.2f;
		ok = G->vr_fmt_begun && act != c.act && floor && hit == (c.you == You::stand || c.you == You::back) &&
		     (c.act != foeai::runBy || ahead < -40.0f) && (c.act != foeai::leap || G->vr_fmt_top > 20.0f) &&
		     (c.you != You::parry || quick);
		say = bi::sprintf (QS ("foemelee: %s: %s from %.0f units, %s, ends %.0f ahead of you%s, %.0f the highest"),
		                   Str (PR_SetEngineString (c.name)),
		                   G->vr_fmt_begun ? QS ("begun") : QS ("NOT begun"),
		                   G->vr_fmt_d0,
		                   hit ? QS ("hits") : QS ("no hit"),
		                   ahead,
		                   floor ? QS ("") : QS (" IN THE AIR"),
		                   G->vr_fmt_top);
	}
	if (!over)
	{
		return;
	}
	Say (say, ok);
	if (!g.ed ()->free)
	{
		qc::VR_AGT_Remove (g);
	}
	G->vr_agt_grunt = G->world;
	G->vr_fmt_cs += 1.0f;
	G->vr_agt_step = 0.0f;
}

} // namespace qc

#endif
