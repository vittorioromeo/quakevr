// vr_ogretough_test.cpp -- ogretough (vr_agrunt_test 285), hand-written C++ (his words 2026-12-24: the armed ogres "should be
// harder, not impossible, to stagger, disarm, leg sweep etc. Now punching anywhere near its hand/arm disarms it, and a kick or
// shove topples it too easily"). A table: a grunt, the armed ogre with the stock ogres' settings (as it was before) and as it
// is now, each taken through the same blows many times (their places, speeds and pulls jittered by the test's own seed, the
// game's rolls its own), counting how often it lost its weapon, staggered, went down. Ends on `agtest: test 285 over`.
// The punch is W_FistMelee's: the hand's strike on its weapon first (VR_AG_WeaponStruck, as each frame of a swing), then the
// blow's damage by its speed (VR_Melee_Decide's strength) on the body there.
// cvar scratch1: only these columns (a mask: 8 the saw, 16 the hammer), scratch2: only this blow (its number + 1), 160 tries and
// no checks; scratch3: another seed; scratch4 1: a line for each punch (where it met its weapon and hand, what took it).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "game_bi.h"
#include "decls/vr_armedgrunt.h"
#include "decls/vr_armedgrunt_play.h"
#include "decls/combat.h"
#include "decls/vr.h"
#include "decls/vr_melee.h"
#include "decls/vr_util.h"
#include "decls/vr_wpnholster.h"
#include "decls/weapons.h"
#include "gview/vr_ogretough_test.h"
#include "game_fields.h"
#include "game_ent.h"
#include "vr_armedkinds.h"
#include "console.h"
#include "../vr/vr_mgroups.hpp"
#include "../vr/vr_flatkick.hpp"
#include "../vr/vr_flatlegsweep.hpp"
#include "../vr/vr_foegrab.hpp"
#include "../vr/vr_legsweep.hpp"

#ifdef QVR_TESTS

	#include <stdio.h>
	#include <string.h>
	#include "Zancle/Math/Fabs.hpp"
	#include "Zancle/Math/MinMax.hpp"

namespace
{
namespace bi = game::bi;
namespace mg = qvr::mgroups;
using game::Ent;
using game::SelfScope;
using game::Str;

constexpr int kMsgs = 8;
constexpr int kTries = 40;

enum Column
{
	Grunt = 0,
	OgreBefore, // the armed ogre with the stock ogres' settings
	OgreNow,
	OgreSaw, // as it is, its saw in its hand; these two up to the kicks only
	OgreHammer, // AD's hammer ogre's weapon, two-handed
	Columns
};
constexpr const char* kColumns[Columns] = {"grunt", "ogre before", "ogre now", "ogre, saw", "ogre, hammer"};
constexpr float kWeapons[Columns] = {4.0f, armed::grenadeLauncher, armed::grenadeLauncher, armed::chainsaw, 115.0f};

enum Blow
{
	PunchLight = 0,
	PunchMedium,
	PunchHard,
	PunchRaised,
	Tug,
	TugBehind,
	Kick,
	JumpKick,
	KickHurt,
	KickStaggering,
	ShoveFront,
	ShoveBehind,
	FlatSweep,
	StaffSweep,
	Blows
};

constexpr const char* kBlows[Blows] = {
    "punch 3.5 m/s at its arm",
    "punch 5.5 m/s at its arm",
    "punch 9 m/s at its arm",
    "4 punches on its raised gun",
    "tug (300-1100 N, 0.5 s)",
    "tug, unaware, from behind",
    "kick",
    "jumping kick",
    "kick, at 25% health",
    "kick, already staggering",
    "shove, front",
    "shove, from behind",
    "leg sweep key",
    "staff leg sweep, fast enough",
};

struct Tally
{
	int disarmed, staggered, down;
};

struct OgreTough
{
	int column, blow, tries; // where it is
	int phase; // 0 spawn, 1 wait armed, 2 strike, 3 a tug's pull, 4 watched after its blow, 5 staggering, then kicked
	bool shaken, fell; // the watched blow: it staggered, it went down
	float since;
	unsigned seed;
	Tally tally[Columns][Blows];
	float kept[mg::paramCount]; // the armed ogres' settings
	float flagsWas, yankWas, kindWas, craterWas;
	int unarmed, marked; // tries with no weapon in its hand; punches the game took for the one before
	glm::vec3 you; // where you stand: room before you for it to stagger in
	bool roomy;
	bool partial; // some columns or one blow only: no checks
	bool trace; // a line for each punch
	glm::vec3 spot; // where this one stands: each try from there
	char msgs[kMsgs][300];
	int msg;
};
OgreTough ot; // seat-shared: a test's own (the server's one run)

// Tries of each: more of the kicks and the sweep key, whose shares (7 to 40%) are compared: 40 swung by 15 points; and of what
// takes a saw or a hammer, the two compared to 15 points.
int Tries (int column, int blow)
{
	if (ot.partial || (column > OgreNow && (blow == PunchHard || blow == Tug || blow == TugBehind || blow == JumpKick)))
		return 4 * kTries;
	return blow == Kick || blow == KickHurt || blow == KickStaggering || blow == FlatSweep ? 3 * kTries : kTries;
}

// Whether this run tries `blow` on `column`.
bool Wanted (int column, int blow)
{
	const int columns = (int)Cvar_VariableValue ("scratch1"), only = (int)Cvar_VariableValue ("scratch2");
	return blow < Blows && (columns == 0 || (columns & (1 << column)) != 0) && (only == 0 || blow == only - 1) &&
	       (column <= OgreNow || blow <= JumpKick);
}

char* Msg ()
{
	return ot.msgs[ot.msg++ % kMsgs];
}

void Check (const char* what, bool ok)
{
	qc::VR_AGT_Check (Str (PR_SetEngineString (what)), ok ? 1.0f : 0.0f);
}

void SetCvar (const char* name, float value)
{
	char* const text = Msg ();
	snprintf (text, sizeof ot.msgs[0], "%g", value);
	bi::cvar_set (Str (PR_SetEngineString (name)), Str (PR_SetEngineString (text)));
}

// the test's own draw, 0..1 (the game's random() is left to the game's rolls)
float Draw ()
{
	ot.seed = ot.seed * 1664525u + 1013904223u;
	return (float)(ot.seed >> 8) / 16777216.0f;
}

float Between (float lo, float hi)
{
	return lo + (hi - lo) * Draw ();
}

// the armed ogres' settings: the stock ogres' (before), or their own
void Settings (bool own)
{
	for (int p = 0; p < mg::paramCount; p++)
	{
		const mg::Param param = static_cast<mg::Param> (p);
		mg::setting (mg::armedogreGroup, param).value = own ? ot.kept[p] : mg::setting (mg::ogreGroup, param).value;
	}
}

// the hand's blow `at` going `dir` at `sp` m/s, as the melee's tracking leaves it
void HandBlow (Ent p, glm::vec3 at, glm::vec3 dir, float sp)
{
	QG_VIEW* const G = (QG_VIEW*)qcvm->globals;
	const Ent b = qc::VR_Blow (p, 1.0f);
	const float m2u = qc::VRMetersToUnits ();
	const float need = 3.2f; // (vr_melee_speed's)
	const float core = qc::clamp (0.5f + 0.5f * (sp - need) / need, 0.5f, 2.25f);
	b.set (&qfields::mh_thing, 0.0f); // (VR_MTHING_FIST)
	b.set (&qfields::mh_time, E (p)->vr_ag_knock_at * 0.0f + G->time);
	b.set (&qfields::mh_fast, sp);
	b.set (&qfields::mh_fresh, 1.0f);
	b.set (&qfields::mh_dt, 0.013888889f);
	b.set (&qfields::mh_lenient, 1.0f);
	b.set (&qfields::mh_vfar_last, dir * sp);
	b.set (&qfields::mh_vgrip_last, dir * sp);
	b.set (&qfields::mh_n, 1.0f);
	b.set (&qfields::mh_core, core);
	b.set (&qfields::mh_strength, core * qbi::cvar_hget (G->cvarh_vr_melee_punch_mult));
	b.set (&qfields::mh_pp_0_, at - dir * (sp * m2u / 72.0f));
	b.set (&qfields::mh_cp_0_, at);
	p.set (&qfields::handpos, at);
	p.set (&qfields::handvel, dir * sp);
	p.set (&qfields::velocity, glm::vec3 (0.0f));
	p.set (&qfields::vrbits0, (float)((int)E (p)->vrbits0 | 8)); // (QVR_VRBITS0_MAINHAND_GRABBING: a closed fist)
	p.set (&qfields::vr_ag_knock_at, 0.0f);
	p.set (&qfields::weapon, 0.0f);
}

// one punch at `sp` m/s: at its gun arm (or its gun, `onGun`), a little off as an aimed fist is
void Punch (Ent p, Ent g_, float sp, bool onGun)
{
	QG_VIEW* const G = (QG_VIEW*)qcvm->globals;
	const Ent w = E (g_)->vr_ag_prop;
	qc::VR_AGS_HandLine (g_, w);
	glm::vec3 at = G->vr_ags_hb;
	if (onGun)
	{
		qc::VR_AG_WeaponLine (w);
		at = G->vr_ag_wa + (G->vr_ag_wb - G->vr_ag_wa) * Between (0.4f, 0.8f);
	}
	at += glm::vec3 (Between (-4.0f, 4.0f), Between (-4.0f, 4.0f), Between (-4.0f, 4.0f));
	const glm::vec3 dir = qbi::normalize (at - (E (p)->origin + glm::vec3 (0.0f, 0.0f, 14.0f)));
	HandBlow (p, at, dir, sp * Between (0.9f, 1.1f));
	const float offWeapon = qc::VR_AGS_HullGap (g_, w, 1.0f, at, at, 0.0f);
	const float offHand = qc::VR_AGS_HullGap (g_, w, 2.0f, at, at, 0.0f);
	// (the game takes this hand's next 0.3 s for the last blow's: on a blade, or parried)
	const bool marked = qc::VR_AG_BladeMarked (g_, p, 1.0f) != 0.0f || qc::VR_AGPar_Marked (g_, p, 1.0f) != 0.0f;
	ot.marked += marked ? 1 : 0;
	G->vr_ag_strike_why = G->vr_agbc_why = Str (PR_SetEngineString (""));
	qc::VR_AG_WeaponStruck (g_, w);
	const bool struck = !E (g_)->vr_ag_prop;
	if (ot.trace)
		Con_Printf ("ogretough try: %s, %s: fist %.1f off its weapon, %.1f off its hand; %s%s: %s%s\n",
		            kColumns[ot.column],
		            kBlows[ot.blow],
		            offWeapon,
		            offHand,
		            marked ? "taken for the last blow, " : "",
		            struck ? "TOOK" : "not taken",
		            PR_GetString (G->vr_ag_strike_why.id ()),
		            PR_GetString (G->vr_agbc_why.id ()));
	if (struck || E (g_)->vr_knockdown != 0.0f)
		return;
	const float damage = qc::VRMeleeDmg (p, 1.0f, qbi::cvar_hget (G->cvarh_vr_dmg_fist));
	const SelfScope selfScope (p);
	qc::VR_Hit_Begin (1.0f, 1.0f, at, dir); // (QVR_HITKIND_MELEE, the main hand)
	qc::T_Damage_VRMelee (g_, p, p, damage);
	qc::VR_Hit_End ();
	if (ot.trace)
		Con_Printf ("ogretough try: ... the blow of %.1f on its body: %s\n", damage, E (g_)->vr_ag_prop ? "no" : "TOOK");
}

// your kick (impulse 19's), at what stands before you
void KickIt (Ent p, bool jumping, float now)
{
	p.set (&qfields::vr_bash_time, 0.0f);
	const SelfScope selfScope (p);
	qvr::flatkick::setGameKicking (true, jumping);
	qc::VR_FlatShove (0.0f, 1.0f);
	qvr::flatkick::setGameKicking (false);
	ot.since = now;
	ot.phase = 4;
}

// The free way before `at`, units: level floor, no wall, monster, button or trigger a body as wide as an ogre's would meet.
float RoomBefore (Ent p, const glm::vec3& at, const glm::vec3& fw)
{
	QG_VIEW* const G = (QG_VIEW*)qcvm->globals;
	constexpr float wanted = 352.0f, wide = 56.0f;
	bi::traceline (E (p)->origin, at, 0.0f, p);
	if (G->trace_fraction < 1.0f)
		return 0.0f;
	const glm::vec3 lo (-wide, -wide, -16.0f), hi (wide, wide, 56.0f);
	bi::tracebox (at, lo, hi, at + fw * wanted, 0.0f, p);
	if (G->trace_startsolid != 0.0f)
		return 0.0f;
	const float room = wanted * G->trace_fraction;
	for (float d = 0.0f; d <= room + wide; d += 32.0f)
	{
		const glm::vec3 over = at + fw * d;
		bi::traceline (over, over - glm::vec3 (0.0f, 0.0f, 96.0f), 1.0f, p);
		if (G->trace_fraction >= 1.0f || za::fabs (G->trace_endpos.z - (E (p)->absmin.z + 1.0f)) > 4.0f)
			return 0.0f;
	}
	const glm::vec3 mid = at + fw * (room * 0.5f);
	for (int e = 1; e < qcvm->num_edicts; e++)
	{
		edict_t* const ed = EDICT_NUM (e);
		if (ed->free ||
		    (ed->v.solid != static_cast<float> (SOLID_TRIGGER) && ed->v.solid != static_cast<float> (SOLID_BSP)) ||
		    !ed->v.classname)
			continue;
		const char* const name = PR_GetString (ed->v.classname);
		if (strncmp (name, "trigger_", 8) != 0 && strncmp (name, "func_button", 11) != 0)
			continue;
		const float reach = room * 0.5f + wide;
		if (ed->v.absmin[0] < mid.x + reach && ed->v.absmax[0] > mid.x - reach && ed->v.absmin[1] < mid.y + reach &&
		    ed->v.absmax[1] > mid.y - reach && ed->v.absmin[2] < mid.z + 64.0f && ed->v.absmax[2] > mid.z - 64.0f)
			return 0.0f;
	}
	return room;
}

// you, stood where the most of it is before you (the way you face kept: the headset's)
void FindRoom (Ent p)
{
	QG_VIEW* const G = (QG_VIEW*)qcvm->globals;
	bi::makevectors (glm::vec3 (0.0f, E (p)->angles.y, 0.0f));
	const glm::vec3 fw = G->v_forward, from = E (p)->origin;
	float best = 0.0f;
	ot.you = from;
	for (int ring = 0; ring <= 20; ring++)
		for (int x = -ring; x <= ring; x++)
			for (int y = -ring; y <= ring; y++)
			{
				if (za::max (x < 0 ? -x : x, y < 0 ? -y : y) != ring)
					continue;
				const glm::vec3 at = from + glm::vec3 ((float)x, (float)y, 0.0f) * 48.0f;
				const float room = RoomBefore (p, at, fw);
				if (room > best + 1.0f)
				{
					best = room;
					ot.you = at;
				}
			}
	ot.roomy = best >= 300.0f;
	Con_Printf ("ogretough 285: %.0f units free before you at %.0f %.0f %.0f\n", best, ot.you.x, ot.you.y, ot.you.z);
	bi::setorigin (p, ot.you);
}

// on to the next column and blow of this run, from where it is
void NextWanted ()
{
	while (ot.column < Columns && !Wanted (ot.column, ot.blow))
		if (++ot.blow >= Blows)
		{
			ot.blow = 0;
			ot.column++;
		}
}

// what the try did to it, and what is left of it put away
void Count (Ent g_)
{
	QG_VIEW* const G = (QG_VIEW*)qcvm->globals;
	Tally& t = ot.tally[ot.column][ot.blow];
	const bool disarmed = !E (g_)->vr_ag_prop;
	// (a stagger's balance under half: it goes over, VR_Knockdown_Stagger)
	const bool tugged = ot.blow == Tug || ot.blow == TugBehind; // (its stagger is the tug's own)
	const bool loose = E (g_)->vr_knockdown != 0.0f && !tugged;
	const bool down = ot.fell || (loose && (E (g_)->vr_kd_stagger == 0.0f || E (g_)->vr_kd_balance < 0.5f));
	const bool staggered = (ot.shaken || loose) && !down;
	t.disarmed += disarmed ? 1 : 0;
	t.down += down ? 1 : 0;
	t.staggered += staggered ? 1 : 0;
	if (ot.blow <= PunchRaised) // (the fist back: its blow, still fresh, struck again in the game's own frames between)
	{
		const Ent b = qc::VR_Blow (G->vr_agt_player, 1.0f);
		b.set (&qfields::mh_n, 0.0f);
		b.set (&qfields::mh_fast, 0.0f);
		b.set (&qfields::mh_fresh, 0.0f);
		G->vr_agt_player.set (&qfields::handvel, glm::vec3 (0.0f));
	}
	G->vr_ag_tug_test_force = 0.0f;
	ot.shaken = ot.fell = false;
	ot.tries++;
	ot.phase = 2;
	// (a blow on the body: a new one for each, what the last blow left never the next one's)
	const bool pushed = ot.blow >= Kick && ot.blow <= FlatSweep;
	// (a punch stopped on its blade: its arm knocked aside, and the next 0.3 s of that hand's punches taken for the same one.
	// Most of the saw's tries were such, fewer of the hammer's: it looked twice as easy to take.)
	const bool onBlade = E (g_)->vr_agbc_by.bits () != 0;
	if (disarmed || down || staggered || tugged || pushed || onBlade || E (g_)->vr_knockdown != 0.0f)
	{
		qc::VR_AGT_Remove (g_);
		qc::VR_AGT_ClearWeapons ();
		G->vr_agt_grunt = G->world;
		ot.phase = 0;
	}
	if (ot.tries >= Tries (ot.column, ot.blow))
	{
		ot.tries = 0;
		ot.blow++;
	}
	const int column = ot.column;
	NextWanted ();
	if (ot.column != column)
	{
		if (G->vr_agt_grunt)
			qc::VR_AGT_Remove (G->vr_agt_grunt);
		G->vr_agt_grunt = G->world;
		ot.phase = 0;
	}
}

int Share (int column, int blow, int Tally::* what)
{
	return ot.tally[column][blow].*what * 100 / Tries (column, blow);
}

void Checks ()
{
	constexpr auto lost = &Tally::disarmed;
	Check ("ogretough: room to stagger in", ot.roomy);
	Check ("ogretough: every try stood armed", ot.unarmed == 0);
	Check ("ogretough: every punch a new one to the game", ot.marked == 0);
	Check ("ogretough: a grunt loses its gun to a medium punch at its arm", Share (Grunt, PunchMedium, lost) >= 50);
	Check ("ogretough: a light or medium punch never disarms the ogre",
	       Share (OgreNow, PunchLight, lost) == 0 && Share (OgreNow, PunchMedium, lost) == 0);
	Check ("ogretough: nor do four on its raised weapon", Share (OgreNow, PunchRaised, lost) <= 5);
	Check ("ogretough: a hard one can, but not as often as before",
	       Share (OgreNow, PunchHard, lost) > 0 &&
	           Share (OgreNow, PunchHard, lost) + 10 <= Share (OgreBefore, PunchHard, lost));
	{
		bool saw = true, hammer = true;
		for (int b = PunchLight; b <= JumpKick; b++)
		{
			saw = saw && Share (OgreSaw, b, lost) <= za::max (Share (OgreBefore, b, lost) - 10, 15);
			hammer = hammer && Share (OgreHammer, b, lost) <= Share (OgreSaw, b, lost) + 15;
		}
		Check ("ogretough: the saw is as hard to take from it as a gun", saw);
		Check ("ogretough: nothing takes a hammer more easily than a saw", hammer);
	}
	Check ("ogretough: its weapon can be tugged away, harder",
	       Share (OgreNow, Tug, lost) > 0 && Share (OgreNow, Tug, lost) + 15 <= Share (OgreBefore, Tug, lost));
	Check ("ogretough: grabbed unaware from behind it holds on",
	       Share (OgreNow, TugBehind, lost) > 0 && Share (OgreNow, TugBehind, lost) < Share (OgreBefore, TugBehind, lost));
	constexpr auto downs = &Tally::down;
	Check ("ogretough: a kick puts it down, at most half as often as before",
	       Share (OgreNow, Kick, downs) > 0 && Share (OgreNow, Kick, downs) * 2 <= Share (OgreBefore, Kick, downs));
	Check ("ogretough: hurt or staggering it goes down more often than fresh",
	       Share (OgreNow, KickHurt, downs) > Share (OgreNow, Kick, downs) &&
	           Share (OgreNow, KickStaggering, downs) > Share (OgreNow, Kick, downs));
	Check ("ogretough: a kick or a shove often only pushes it",
	       Share (OgreNow, Kick, downs) + Share (OgreNow, Kick, &Tally::staggered) <= 75 &&
	           Share (OgreNow, ShoveFront, downs) + Share (OgreNow, ShoveFront, &Tally::staggered) <= 75);
	Check ("ogretough: from behind it goes down much more often than from the front, not always",
	       Share (OgreNow, ShoveBehind, downs) >= Share (OgreNow, ShoveFront, downs) + 15 &&
	           Share (OgreNow, ShoveBehind, downs) <= 85);
	Check ("ogretough: a grunt shoved from behind goes down as before", Share (Grunt, ShoveBehind, downs) >= 95);
	Check ("ogretough: a staff's leg sweep can take it down, not always (before: hardly ever)",
	       Share (OgreBefore, StaffSweep, downs) <= 5 && // (2 of 40: 1% on average)
	           Share (OgreNow, StaffSweep, downs) > 0 && Share (OgreNow, StaffSweep, downs) <= 80);
	Check ("ogretough: the leg sweep key's is rarer than before",
	       Share (OgreNow, FlatSweep, downs) < Share (OgreBefore, FlatSweep, downs));
}

void Finish (Ent p)
{
	for (int b = 0; b < Blows; b++)
	{
		Con_Printf ("ogretough 285: %-28s", kBlows[b]);
		for (int c = 0; c < Columns; c++)
			Con_Printf (" | %s: disarmed %3d%% staggered %3d%% down %3d%%",
			            kColumns[c],
			            Share (c, b, &Tally::disarmed),
			            Share (c, b, &Tally::staggered),
			            Share (c, b, &Tally::down));
		Con_Printf ("\n");
	}
	if (!ot.partial)
		Checks ();
	E (p)->flags = ot.flagsWas;
	SetCvar ("vr_agrunt_disarm_yank", ot.yankWas);
	SetCvar ("vr_geomod", ot.craterWas);
	SetCvar ("vr_agrunt_test_kind", ot.kindWas);
	SetCvar ("vr_agrunt_test", 0.0f);
	ot = OgreTough {};
}
} // namespace

namespace qc
{

void VR_AGOT_Frame ()
{
	float* const qg = qcvm->globals;
	QG_VIEW* const G = (QG_VIEW*)qg;
	const Ent p = G->vr_agt_player;
	const float now = G->time;
	if (G->vr_agt_step == 0.0f)
	{
		ot = OgreTough {};
		ot.seed = 285u + (unsigned)Cvar_VariableValue ("scratch3") * 7919u;
		ot.partial = Cvar_VariableValue ("scratch1") != 0.0 || Cvar_VariableValue ("scratch2") != 0.0;
		ot.trace = Cvar_VariableValue ("scratch4") != 0.0;
		NextWanted ();
		for (int i = 0; i < mg::paramCount; i++)
			ot.kept[i] = mg::setting (mg::armedogreGroup, static_cast<mg::Param> (i)).value;
		ot.flagsWas = E (p)->flags;
		ot.yankWas = qbi::cvar_hget (G->cvarh_vr_agrunt_disarm_yank);
		ot.kindWas = qbi::cvar_hget (G->cvarh_vr_agrunt_test_kind);
		ot.craterWas = (float)Cvar_VariableValue ("vr_geomod");
		SetCvar ("vr_agrunt_disarm_yank", 0.0f);
		SetCvar ("vr_geomod", 0.0f); // (an ogre's stray grenade cratered the floor: every later one fell in the hole)
		E (p)->flags = (float)((int)E (p)->flags | 128 | 64); // (FL_GODMODE, FL_NOTARGET)
		FindRoom (p);
		G->vr_agt_step = 1.0f;
	}
	if (ot.column >= Columns)
	{
		Settings (true);
		Finish (p);
		return;
	}
	p.set (&qfields::vr_stamina_used, 0.0f);
	Ent g_ = G->vr_agt_grunt;
	if (ot.phase == 0)
	{
		bi::setorigin (p, ot.you);
		qc::VR_AGT_ClearShots (); // (a grenade of the last one's burst under the next and took its weapon)
		Settings (ot.column != OgreBefore);
		SetCvar ("vr_agrunt_test_kind", ot.column == Grunt ? 0.0f : armed::ogre);
		G->vr_agt_grunt = qc::VR_AGT_Spawn (kWeapons[ot.column], 72.0f);
		ot.since = now;
		ot.phase = 1;
		return;
	}
	if (ot.phase == 1)
	{
		if (E (g_)->vr_ag_prop && now >= ot.since + 0.3f)

		{
			ot.phase = 2; // (its arms posed and sent)
			ot.spot = E (g_)->origin;
		}
		else if (now >= ot.since + 5.0f)
		{
			ot.unarmed++;
			Con_Printf ("ogretough 285: no weapon in 5 s: %s, %s, try %d; edicts %d, health %.0f, weapon %.0f, at %.0f %.0f %.0f\n",
			            kColumns[ot.column],
			            kBlows[ot.blow],
			            ot.tries,
			            qcvm->num_edicts,
			            E (g_)->health,
			            E (g_)->weapon,
			            E (g_)->origin.x,
			            E (g_)->origin.y,
			            E (g_)->origin.z);
			Count (g_);
		}
		return;
	}
	if (ot.phase == 4)
	{
		if (E (g_)->vr_knockdown != 0.0f)
		{
			ot.shaken = true;
			ot.fell = E (g_)->vr_kd_stagger == 0.0f;
		}
		// (a leg sweep takes its time to come round; a stagger ends standing or down)
		const bool standing = E (g_)->vr_knockdown == 0.0f &&
		                      (ot.shaken || now >= ot.since + (ot.blow == FlatSweep ? 0.8f : 0.05f));
		if (ot.fell || standing || now >= ot.since + 4.0f)
			Count (g_);
		return;
	}
	if (ot.phase == 5)
	{
		if (now >= ot.since + 0.2f)
			KickIt (p, false, now);
		return;
	}
	if (ot.phase == 3)
	{
		if (E (g_)->vr_ag_tug_pl == p && now < ot.since + 0.5f)
			return;
		Count (g_);
		return;
	}
	// the try: it stands fresh, its enemy you (or unaware), its weapon down or raised
	bi::setorigin (g_, ot.spot); // (the last blow pushed it)
	g_.set (&qfields::velocity, glm::vec3 (0.0f));
	g_.set (&qfields::vr_agpar_load, 0.0f);
	g_.set (&qfields::vr_agpar_last, now - 2.0f);
	const bool behind = ot.blow == TugBehind || ot.blow == ShoveBehind;
	qc::VR_AGST_Hold (g_, ot.blow == TugBehind ? 0.0f : ot.blow == PunchRaised ? 2.0f : 1.0f);
	const float toYou = bi::vectoyaw (E (p)->origin - E (g_)->origin);
	// (a little off each time: a ragdoll falls alike from alike)
	E (g_)->angles.y = (behind ? toYou + 180.0f : toYou) + Between (-25.0f, 25.0f);
	glm::vec3 away = E (g_)->origin - E (p)->origin;
	away.z = 0.0f;
	away = qbi::normalize (away);
	switch (ot.blow)
	{
		case PunchLight:
			Punch (p, g_, 3.5f, false);
			break;
		case PunchMedium:
			Punch (p, g_, 5.5f, false);
			break;
		case PunchHard:
			Punch (p, g_, 9.0f, false);
			break;
		case PunchRaised:
			g_.set (&qfields::vr_agpar_load, 0.0f);
			for (int i = 0; i < 4 && E (g_)->vr_ag_prop && E (g_)->vr_knockdown == 0.0f; i++)
			{
				g_.set (&qfields::vr_agpar_last, now - 2.0f); // (each its own blow, not the last one's again)
				g_.set (&qfields::vr_agbc_mark, glm::vec3 (0.0f));
				Punch (p, g_, 5.5f, true);
			}
			break;
		case KickStaggering:
		{
			G->vr_kd_stagger_far = 1.0f;
			G->vr_kd_stagger_sure = ot.column >= OgreNow ? 1.0f : 0.0f; // (as its own staggers are: VR_Knockdown_Try)
			const SelfScope selfScope (p);
			qc::VR_Knockdown_Stagger (g_, away, Between (0.3f, 0.6f), 1.0f); // (steady: it would have stood)
			G->vr_kd_stagger_far = G->vr_kd_stagger_sure = 0.0f;
			ot.since = now;
			ot.phase = 5;
			return;
		}
		case KickHurt:
			g_.set (&qfields::max_health, 1000.0f);
			g_.set (&qfields::health, 250.0f);
			KickIt (p, false, now);
			return;
		case Kick:
		case JumpKick:
			KickIt (p, ot.blow == JumpKick, now);
			return;
		case ShoveFront:
		case ShoveBehind:
		{
			G->vr_bash_exhaust_dmg = G->vr_bash_exhaust_push = 1.0f;
			const SelfScope selfScope (p);
			qc::VR_Bash_Hit (g_,
			                 E (g_)->origin + glm::vec3 (0.0f, 0.0f, 16.0f),
			                 away,
			                 G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, // (QVR_HITKIND_SHOVE's value, as VR_Knockdown_Try's)
			                 -1.0f,
			                 1.0f,
			                 qc::VR_Shove_HandsPush (1.0f));
			ot.since = now;
			ot.phase = 4;
			return;
		}
		case FlatSweep:
			qvr::flatlegsweep::gameStart (p.ed ());
			ot.since = now;
			ot.phase = 4;
			return;
		case StaffSweep: // (the headset's: past its speed, whether it takes this one and it falls)
			ot.fell = qvr::foegrab::humanoid (g_.ed ()) && !qvr::legsweep::keepsFeet (g_.ed ());
			break;
		default:
			g_.set (&qfields::vr_ag_tug_cool, 0.0f);
			G->vr_ag_tug_test_force = Between (300.0f, 1100.0f);
			qc::VR_AG_GrabBy (g_, p, 1.0f);
			ot.since = now;
			ot.phase = 3;
			return;
	}
	Count (g_);
}

} // namespace qc

#endif
