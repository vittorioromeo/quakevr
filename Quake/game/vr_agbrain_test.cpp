// vr_agbrain_test.cpp -- agbrain's tests, hand-written C++. Each ends on `agtest: test N over`.
//   304 giveup (his words 2026-12-25: "if I quickly backpedal and create distance again, he still tries to melee me for a bit
//       longer [...] he should almost immediately give up the melee chase if the player creates distance again, and quickly go
//       back to shooting"): you stand three metres from it until it loses its patience and comes at you, then back off at your
//       run's speed to 320 units and stay there: the time from your passing the distance its gun is safe from to its first
//       shot. A grunt, a knight and an ogre with a launcher, alone and with a blade, and a nail gun with a blade. Then you
//       go to and fro over that distance: how often it changes its mind. scratch1: rounds of each (6); scratch2 / scratch3: only
//       this kind / weapon (its number + 1); vr_agrunt_debug 1 traces it.
//   305 shotsmeet (his words: "if I shoot the ogre hammer or ogre mace while being held by the ogres, my bullets go right
//       through"): an armed ogre's saw, axe, hammer, mace and shotgun, each shot at its head and its haft with id's hitscan
//       shotgun and super shotgun, nails, and AD's flying pellets (a shotgun's and a super shotgun's), lava nails,
//       AD's plasma gun, the laser cannon; and a saw in its left hand beside a shotgun as well: how often it is disarmed. scratch1: tries of each (16, axe 64); scratch2: only this weapon (its number + 1). AD's pellets need `vr_campaign_native ad`.
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "vr/vr_weapon_ids.h"
#include "game_bi.h"
#include "decls/vr_armedgrunt.h"
#include "decls/vr_armedgrunt_play.h"
#include "decls/base.h"
#include "decls/combat.h"
#include "decls/vr.h"
#include "decls/vr_ad.h"
#include "decls/vr_util.h"
#include "decls/weapons.h"
#include "decls/ad_ai.h"
#include "decls/rogue.h"
#include "gview/vr_agbrain_test.h"
#include "game_fields.h"
#include "game_consts.h"
#include "game_ent.h"
#include "../cmd.h"
#include "console.h"
#include "vr_armedkinds.h"

#ifdef QVR_TESTS

	#include <stdio.h>
	#include <string.h>

namespace
{
namespace bi = game::bi;
using game::Ent;
using game::SelfScope;
using game::Str;

constexpr int kMsgs = 8;

// Checks' words (the engine's strings keep the pointer).
struct Words
{
	char text[kMsgs][300];
	int next;
};
Words words;

template <typename... Args>
void Check (bool ok, const char* format, Args... args)
{
	char* const text = words.text[words.next++ % kMsgs];
	snprintf (text, sizeof words.text[0], format, args...);
	qc::VR_AGT_Check (Str (PR_SetEngineString (text)), ok ? 1.0f : 0.0f);
}

int Rounds (int by)
{
	const int n = (int)Cvar_VariableValue ("scratch1");
	return n > 0 ? n : by;
}

// ---- 304 giveup

struct GiveLoad
{
	const char* name;
	float wid, wid2;
};
constexpr GiveLoad kLoads[] = {
    {"rocket launcher", 10.0f, 0.0f},
    {"grenade launcher", 8.0f, 0.0f},
    {"rocket launcher and blade", 10.0f, 2.0f}, // (the ogre's a saw, in its right hand)
    {"nailgun and blade", 6.0f, 2.0f},
};
constexpr int kLoadCount = 4;
constexpr float kKinds[] = {0.0f, 2.0f, armed::ogre};
constexpr int kKindCount = 3;
constexpr float kNear = 118.0f; // units: three metres
constexpr float kFar = 320.0f; // ... where you stop
constexpr float kRun = 320.0f; // units/s, yours
constexpr float kPast = 20.0f; // units past the nearest its gun is safe from: "you made distance"
constexpr float kWaitRush = 12.0f; // s it may take to lose its patience
constexpr float kPatient = 2.0f; // ... after this many it is made to (a nailgunner backs off across the room, you after it, into its brushes)
constexpr float kWaitShot = 6.0f; // ... to fire
constexpr float kEdgeFor = 10.0f; // s of going to and fro
constexpr float kSoon = 1.2f; // s its first shot may take, on average

struct GiveUp
{
	int kind, load, round, phase; // phase: 0 spawn, 1 it waits, 2 you back off, 3 to and fro
	bool loading;
	float geomodWas; // (its rockets' craters and rubble held you beside it for good: off while it runs)
	glm::vec3 home;
	float yaw, t0, last;
	float passed; // when you passed the distance
	float from; // the distance
	float shots, sum, worst, chase; // its shots; the first shots' times; how long it still came at you
	float quit, quits; // when its charge ended, their sum
	int n, never, late; // rounds measured, no charge at all, no shot
	int rushes, changes; // over the edge
	bool rushing;
	int slow, dither, cells;
	float traceAt;
	float switches;
};
GiveUp gu;

bool GiveMap ()
{
	constexpr const char* map = "vrmelee-recording"; // (an empty room 1,280 units wide)
	if (strcmp (sv.name, map) != 0)
	{
		if (!gu.loading)
			Cbuf_AddText ("map vrmelee-recording\n");
		gu.loading = true;
		return false;
	}
	for (int e = 1; e < qcvm->num_edicts; e++)
		if (!EDICT_NUM (e)->free && ((int)EDICT_NUM (e)->v.flags & FL_MONSTER) != 0)
			bi::remove (Ent (EDICT_TO_PROG (EDICT_NUM (e))));
	return true;
}

void GiveSpawn (QG_VIEW* G, Ent p)
{
	const GiveLoad& load = kLoads[gu.load];
	bi::setorigin (p, gu.home);
	bi::makevectors (glm::vec3 (0.0f, gu.yaw, 0.0f));
	const glm::vec3 at = gu.home + G->v_forward * kNear;
	const Ent was = G->self;
	const Ent m = bi::spawn ();
	G->self = m;
	bi::setorigin (m, at);
	E (m)->angles = glm::vec3 (0.0f, bi::vectoyaw (gu.home - at), 0.0f);
	const bool saw = load.wid2 != 0.0f && kKinds[gu.kind] == armed::ogre;
	E (m)->weapon = saw ? armed::chainsaw : load.wid;
	E (m)->weapon2 = saw ? load.wid : load.wid2;
	E (m)->vr_ag_gunaxe = load.wid2 != 0.0f && !saw ? 1.0f : 0.0f;
	qc::VR_AM_Spawn (kKinds[gu.kind]);
	G->self = was;
	G->vr_agt_grunt = m;
	qc::VR_AGT_Hunt (m);
}

// You towards `d` units from it, straight back or on, no faster than you run.
void Hold (Ent p, Ent g, float d, float dt)
{
	glm::vec3 to = E (p)->origin - E (g)->origin;
	to.z = 0.0f;
	const float now = qbi::vlen (to);
	if (now < 1.0f)
		return;
	const float step = qc::clamp (d - now, -kRun * dt, kRun * dt);
	QG_VIEW* const G = (QG_VIEW*)qcvm->globals;
	// (round the pieces of brush that stand in the room: straight, else ever more to a side)
	const glm::vec3 on = to * (step / now), side (-on.y, on.x, 0.0f);
	const glm::vec3 ways[] = {on, on + side, on - side, side, -side};
	for (const glm::vec3& way : ways)
	{
		bi::tracebox (E (p)->origin, E (p)->mins, E (p)->maxs, E (p)->origin + way, 1.0f, p);
		if (G->trace_startsolid != 0.0f || G->trace_fraction < 1.0f)
			continue;
		bi::setorigin (p, G->trace_endpos);
		return;
	}
}

// The nearest its gun is safe from, whichever hand it is in now; with a blade in the other, where it changes to the gun
// (nearer, it rightly fights with the blade).
float GunFrom (Ent g, bool change = true)
{
	const float safe = qbi::max_ (qbi::max_ (qc::VR_AG_FireMin (g, kLoads[gu.load].wid), 0.0f), 84.0f);
	return (change && kLoads[gu.load].wid2 != 0.0f ? qbi::max_ (safe, qc::VR_AGR_GunFrom (g)) : safe) + kPast;
}

void GiveNext (QG_VIEW* G, Ent g)
{
	if (!g.ed ()->free)
		qc::VR_AGT_Remove (g);
	G->vr_agt_grunt = G->world;
	gu.phase = 0;
	if (++gu.round < Rounds (6))
		return;
	const float n = qbi::max_ (1.0f, (float)gu.n);
	const float mean = gu.sum / n;
	qc::VR_AM_Row (kKinds[gu.kind]);
	Con_Printf ("giveup: %s;%s;charged %d of %d;first shot %.2f s after you passed %.0f units, %.2f at worst, none %d;charge over after %.2f s;%d changes of mind in %.0f s\n",
	            G->vr_am_name.c_str (),
	            kLoads[gu.load].name,
	            gu.n,
	            gu.round,
	            mean,
	            gu.from,
	            gu.worst,
	            gu.late,
	            gu.quits / n,
	            gu.changes,
	            kEdgeFor);
	gu.slow += gu.n > 0 && (mean > kSoon || gu.late > 0) ? 1 : 0;
	gu.never += gu.n == 0 ? 1 : 0;
	gu.dither += gu.changes > 6 ? 1 : 0;
	gu.cells++;
	gu.round = gu.n = gu.late = gu.changes = 0;
	gu.sum = gu.worst = gu.quits = 0.0f;
	const int kind = (int)Cvar_VariableValue ("scratch2"), only = (int)Cvar_VariableValue ("scratch3");
	if (only == 0 && ++gu.load < kLoadCount)
		return;
	gu.load = only > 0 ? only - 1 : 0;
	gu.kind = kind > 0 ? kKindCount : gu.kind + 1;
}

// ---- 305 shotsmeet

constexpr float kWids[] = {armed::chainsaw, WID_AXE, 115.0f, 116.0f, 4.0f, 4.0f};
constexpr const char* kWidNames[] = {"saw", "axe", "hammer", "mace", "saw, second hand", "shotgun"};
constexpr int kWidCount = 6;
constexpr int kSwung = 5; // the first ones, the blades and clubs
constexpr int kLeft = 4; // ... a shotgun in its right hand, the saw in its left: the saw shot at

enum Gun
{
	Pellets = 0,
	SuperPellets,
	Nails,
	AdPellets,
	AdSuperPellets,
	LavaNails,
	AdPlasma,
	Laser,
	Guns
};
constexpr const char* kGunNames[Guns] =
    {"id's shotgun", "id's super shotgun", "nails", "AD's shotgun", "AD's super shotgun", "lava nails", "AD's plasma gun", "laser cannon"};
constexpr float kShots[Guns] = {6.0f, 14.0f, 4.0f, 6.0f, 14.0f, 4.0f, 4.0f, 4.0f};
constexpr const char* kAims[] = {"head", "haft"};
constexpr int kAimCount = 2;
constexpr float kFrom = 96.0f; // units the shots start from it
constexpr float kFromLaser = 64.0f; // ... a laser bolt (further, it met you first)

constexpr bool OneByOne (int gun) // a shot at a time, each aimed
{
	return gun == Nails || gun >= LavaNails;
}

struct Meet
{
	int wid, gun, aim, tries, phase;
	int left; // nails to go
	float since, absorbed, hp;
	float stopped, disarmed, hurt, on; // sums; `on`: shots whose line met the weapon's drawn volume
	float fired, blasts; // pellets or nails; shots
	int through; // cells whose shots passed far more often than id's shotgun's there
	float ids[2]; // id's shotgun's share stopped, by aim
	int never; // cells that never disarmed
	bool hull;
	float kindWas, flagsWas;
	glm::vec3 spot;
	bool begun;
};
Meet sm;

glm::vec3 MeetAim (QG_VIEW* G, Ent w)
{
	qc::VR_AG_WeaponLine (w);
	return G->vr_ag_wa + (G->vr_ag_wb - G->vr_ag_wa) * (sm.aim == 0 ? 0.9f : 0.5f);
}

void MeetFire (QG_VIEW* G, Ent p, Ent g, Ent w)
{
	const glm::vec3 at = MeetAim (G, w);
	const glm::vec3 eye = E (p)->origin + E (p)->view_ofs;
	const glm::vec3 dir = qbi::normalize (at - eye);
	const glm::vec3 from = at - dir * (sm.gun == Laser ? kFromLaser : kFrom);
	const glm::vec3 gap = bi::disarmhull (w, 0.0f, from, at + dir * 16.0f, 0.0f);
	sm.hull = gap.z != 0.0f;
	sm.on += gap.z != 0.0f && gap.x <= 0.0f ? 1.0f : 0.0f;
	sm.blasts += 1.0f;
	sm.fired += OneByOne (sm.gun) ? 1.0f : kShots[sm.gun];
	const SelfScope selfScope (p);
	const bool super = sm.gun == SuperPellets || sm.gun == AdSuperPellets;
	const glm::vec3 spread (0.01f, 0.01f, 0.0f);
	if (sm.gun == Nails)
	{
		qc::launch_spike (from, dir);
		return;
	}
	if (sm.gun == LavaNails)
	{
		qc::launch_lava_spike (p, from, dir);
		return;
	}
	if (sm.gun == AdPlasma)
	{
		G->ad_map_plasmagundmg = glm::vec3 (qvr::vr_dmg_ad_plasmagun.value, 0.0f, 0.0f);
		qc::ad_launch_plasma (p, from, dir, 7.0f, qvr::vr_ad_plasmagun_speed.value); // (AD_FirePlasma)
		return;
	}
	if (sm.gun == Laser)
	{
		qc::HIP_LaunchLaser (p, from, dir, glm::vec3 (0.0f), 0.0f);
		return;
	}
	G->vr_pellet_damage = super ? qvr::vr_dmg_super_shotgun.value : qvr::vr_dmg_shotgun.value;
	if (sm.gun == AdPellets || sm.gun == AdSuperPellets)
	{
		// (its own pattern is by the gun in the hand: none there, so this spread)
		p.set (&qfields::weapon, 0.0f);
		qc::AD_FirePellets (p, 1.0f, kShots[sm.gun], dir, spread, from);
	}
	else
	{
		qc::VR_Hit_Begin (qk::QVR_HITKIND_SHOT, 1.0f, glm::vec3 (0.0f), dir);
		G->vr_tracer_hand = 1.0f;
		G->vr_tracer_from = from;
		qc::FireBulletsImpl (kShots[sm.gun], dir, spread, from, 2048.0f, 0.0f, sm.gun == Pellets);
		qc::VR_Hit_End ();
	}
	G->vr_pellet_damage = 0.0f;
}

void MeetNext (QG_VIEW* G)
{
	const float n = (float)sm.tries;
	const float stopped = 100.0f * sm.stopped / sm.fired;
	Con_Printf ("shotsmeet: %s;%s;%s;aimed on it %.0f%%%s;stopped %.0f%%;disarmed %.0f%%;health lost %.0f\n",
	            kWidNames[sm.wid],
	            kGunNames[sm.gun],
	            kAims[sm.aim],
	            100.0f * sm.on / sm.blasts,
	            sm.hull ? "" : " (no drawn volume)",
	            stopped,
	            100.0f * sm.disarmed / n,
	            sm.hurt / n);
	if (sm.wid < kSwung) // (a gun's: shown beside them)
	{
		// (a thin blade lets about half of any gun's by: by id's hitscan pellets at the same spot)
		if (sm.gun == Pellets)
			sm.ids[sm.aim] = stopped;
		// (the plasma ball is as wide as a rocket and may meet its body before a thin blade: the axe's lets it all by)
		const bool wide = sm.gun == AdPlasma;
		sm.through += (!wide && stopped < 0.5f * sm.ids[sm.aim]) || (stopped == 0.0f && !(wide && kWids[sm.wid] == WID_AXE))
		                  ? 1
		                  : 0;
		sm.never += sm.disarmed == 0.0f ? 1 : 0;
	}
	sm.tries = 0;
	sm.stopped = sm.disarmed = sm.hurt = sm.on = sm.fired = sm.blasts = 0.0f;
	if (++sm.aim < kAimCount)
		return;
	sm.aim = 0;
	if (++sm.gun < Guns)
		return;
	sm.gun = 0;
	sm.wid = (int)Cvar_VariableValue ("scratch2") > 0 ? kWidCount : sm.wid + 1;
}
} // namespace

namespace qc
{

void VR_AGGive_Frame ()
{
	float* const qg = qcvm->globals;
	QG_VIEW* const G = (QG_VIEW*)qg;
	const Ent p = G->vr_agt_player;
	const Ent g = G->vr_agt_grunt;
	E (p)->health = 100.0f;
	E (p)->velocity = glm::vec3 (0.0f);
	if (G->vr_agt_step == 0.0f)
	{
		if (!GiveMap ())
			return;
		gu = GiveUp {};
		gu.geomodWas = (float)Cvar_VariableValue ("vr_geomod");
		Cvar_SetValue ("vr_geomod", 0.0f);
		p.set (&qfields::flags, (float)((int)E (p)->flags | 64)); // (FL_GODMODE)
		gu.home = E (p)->origin;
		gu.yaw = E (p)->angles.y;
		gu.kind = qbi::max_ (0.0f, (float)Cvar_VariableValue ("scratch2") - 1.0f);
		gu.load = qbi::max_ (0.0f, (float)Cvar_VariableValue ("scratch3") - 1.0f);
		G->vr_agt_step = 1.0f;
	}
	if (gu.kind >= kKindCount)
	{
		Check (gu.never == 0, "giveup: %d of %d weapons with which it never came at you", gu.never, kKindCount * kLoadCount);
		Check (gu.slow == 0, "giveup: %d of %d slower than %.1f s to their first shot", gu.slow, kKindCount * kLoadCount, kSoon);
		Check (gu.dither == 0, "giveup: %d of %d changing their minds to and fro at the edge", gu.dither, kKindCount * kLoadCount);
		Cvar_SetValue ("vr_geomod", gu.geomodWas);
		gu = GiveUp {};
		Cvar_SetValueQuick (&qvr::vr_agrunt_test, 0.0f);
		return;
	}
	const float now = G->time;
	const float dt = now - gu.last;
	gu.last = now;
	if (gu.phase == 0)
	{
		qc::VR_AGT_ClearShots ();
		qc::VR_AGT_ClearWeapons ();
		GiveSpawn (G, p);
		gu.t0 = now;
		gu.phase = 1;
		return;
	}
	if (g.ed ()->free || E (g)->health <= 0.0f || now < gu.t0 + 0.1f)
	{
		if (now > gu.t0 + 1.0f)
			GiveNext (G, g);
		return;
	}
	E (g)->health = qbi::max_ (E (g)->health, E (g)->max_health);
	glm::vec3 to = E (p)->origin - E (g)->origin;
	to.z = 0.0f;
	const float dist = qbi::vlen (to);
	const bool rushing = qc::VR_AG_Rushing (g);
	if (qvr::vr_agrunt_debug.value != 0.0f && now >= gu.traceAt)
	{
		gu.traceAt = now + 0.25f;
		Con_Printf ("giveup trace: phase %d, %.2f s: %.0f away, weapon %.0f, act %.0f, rush %.1f from %.0f, ready in %.1f, dodge %.1f, back %.0f, sees you %.0f, you at %.0f %.0f, spare rounds %.0f %.0f\n",
		            gu.phase,
		            now - gu.t0,
		            dist,
		            E (g)->vr_ag_wid,
		            E (g)->vr_ag_act,
		            E (g)->vr_ag_rush_till - now,
		            E (g)->vr_ag_rush_from,
		            E (g)->attack_finished - now,
		            E (g)->vr_ag_dodge_until - now,
		            E (g)->vr_ag_rback,
		            qc::visible (g, p),
		            E (p)->origin.x,
		            E (p)->origin.y,
		            E (g)->vr_ag_reserve,
		            E (g)->vr_ag_reserve2);
	}
	if (gu.phase == 1)
	{
		const bool blade = kLoads[gu.load].wid2 != 0.0f && qc::VR_AG_Class (E (g)->vr_ag_wid) == armed::classMelee;
		if (!rushing && !blade)
			Hold (p, g, kNear, dt);
		if (!rushing && now > gu.t0 + kPatient)
		{
			// (a nailgun goes on firing from there: its patience at its end, as a missing shot makes it)
			g.set (&qfields::vr_ag_idle_at, now - kPatient);
			g.set (&qfields::attack_finished, now - kPatient);
			g.set (&qfields::vr_ag_act_at, qbi::min_ (E (g)->vr_ag_act_at, now - kPatient));
		}
		// (it came at you, out of patience or its blade drawn: a little nearer than it began)
		if ((rushing || blade) && dist < kNear - 30.0f)
		{
			gu.phase = 2;
			gu.t0 = now;
			gu.passed = gu.quit = 0.0f;
		}
		else if (now > gu.t0 + kWaitRush)
			GiveNext (G, g);
		return;
	}
	if (gu.phase == 2)
	{
		gu.from = GunFrom (g);
		Hold (p, g, kFar, dt);
		if (gu.passed == 0.0f)
		{
			gu.shots = G->vr_ag_shots_fired; // (its own vr_ag_shots starts anew with each burst)
			if (dist >= gu.from)
				gu.passed = now;
			else if (now > gu.t0 + 5.0f)
				GiveNext (G, g);
			return;
		}
		if (gu.quit == 0.0f && !rushing && qc::VR_AG_Class (E (g)->vr_ag_wid) != armed::classMelee)
			gu.quit = now;
		const bool fired = G->vr_ag_shots_fired > gu.shots;
		if (!fired && now < gu.passed + kWaitShot)
			return;
		const float took = now - gu.passed;
		gu.n++;
		gu.late += fired ? 0 : 1;
		gu.sum += took;
		gu.worst = qbi::max_ (gu.worst, took);
		gu.quits += (gu.quit > 0.0f ? gu.quit : now) - gu.passed;
		if (gu.round + 1 < Rounds (6))
		{
			GiveNext (G, g);
			return;
		}
		gu.phase = 3;
		gu.t0 = now;
		gu.rushing = rushing;
		gu.switches = E (g)->vr_agr_switches;
		return;
	}
	// (the last one: you to and fro over that distance, 40 units to each side, a second there and back)
	Hold (p, g, GunFrom (g, false) + 40.0f * qbi::cos ((now - gu.t0) * 6.2831853f), dt);
	if (rushing && !gu.rushing)
		gu.changes++;
	gu.rushing = rushing;
	if (now < gu.t0 + kEdgeFor)
		return;
	gu.changes += (int)(E (g)->vr_agr_switches - gu.switches);
	GiveNext (G, g);
}

void VR_AGShots_Frame ()
{
	float* const qg = qcvm->globals;
	QG_VIEW* const G = (QG_VIEW*)qg;
	const Ent p = G->vr_agt_player;
	const Ent g = G->vr_agt_grunt;
	const float now = G->time;
	E (p)->health = 100.0f;
	if (G->vr_agt_step == 0.0f)
	{
		sm = Meet {};
		sm.wid = (int)qbi::max_ (0.0f, (float)Cvar_VariableValue ("scratch2") - 1.0f);
		sm.kindWas = qvr::vr_agrunt_test_kind.value;
		sm.flagsWas = E (p)->flags;
		p.set (&qfields::flags, (float)((int)E (p)->flags | 128 | 64)); // (FL_NOTARGET, FL_GODMODE)
		Cvar_SetValue ("vr_agrunt_test_kind", armed::ogre);
		G->vr_agt_step = 1.0f;
	}
	if (sm.wid >= kWidCount)
	{
		const int cells = (Cvar_VariableValue ("scratch2") > 0 ? 1 : kSwung) * Guns * kAimCount;
		Check (sm.through == 0,
		       "shotsmeet: %d of %d stopped less than half as often as id's shotgun's pellets there",
		       sm.through,
		       cells);
		Check (sm.never == 0, "shotsmeet: %d of %d never disarmed it", sm.never, cells);
		Cvar_SetValue ("vr_agrunt_test_kind", sm.kindWas);
		p.set (&qfields::flags, sm.flagsWas);
		sm = Meet {};
		Cvar_SetValueQuick (&qvr::vr_agrunt_test, 0.0f);
		return;
	}
	if (sm.phase == 0)
	{
		qc::VR_AGT_ClearShots ();
		qc::VR_AGT_ClearWeapons ();
		G->vr_agt_weapon2 = sm.wid == kLeft ? 4.0f : 0.0f; // (an ogre begins with its saw at the ready: changed over below)
		G->vr_agt_grunt = qc::VR_AGT_Spawn (sm.wid == kLeft ? armed::chainsaw : kWids[sm.wid], 160.0f);
		G->vr_agt_weapon2 = 0.0f;
		sm.since = now;
		sm.phase = 1;
		return;
	}
	const bool second = sm.wid == kLeft && E (g)->vr_ag_prop2 && E (E (g)->vr_ag_prop2)->weapon == armed::chainsaw;
	const bool gone = sm.wid == kLeft && !second &&
	                  (!E (g)->vr_ag_prop || E (E (g)->vr_ag_prop)->weapon != armed::chainsaw);
	const Ent w = gone ? G->world : second ? E (g)->vr_ag_prop2 : E (g)->vr_ag_prop;
	if (sm.phase == 1)
	{
		if ((!w || now < sm.since + 0.4f) && now < sm.since + 5.0f)
			return;
		if (!w)
		{
			Check (false, "shotsmeet: no %s in its hand", kWidNames[sm.wid]);
			sm.wid = kWidCount;
			return;
		}
		qc::VR_AGST_Hold (g, 1.0f); // (it stands: no think, you its enemy)
		if (sm.wid == kLeft && w == E (g)->vr_ag_prop)
		{
			if (!E (g)->vr_ag_prop2)
			{
				Check (false, "shotsmeet: no %s in its other hand", "shotgun");
				sm.wid = kWidCount;
				return;
			}
			qc::VR_AG_Swap (g); // (`w` is its second hand's now)
		}
		sm.absorbed = G->vr_ags_absorbed;
		sm.hp = E (g)->health;
		sm.left = OneByOne (sm.gun) ? (int)kShots[sm.gun] : 1;
		sm.since = now;
		sm.phase = 2;
	}
	if (sm.phase == 2)
	{
		if (now < sm.since)
			return;
		if (sm.left > 0 && w)
		{
			MeetFire (G, p, g, w);
			sm.left--;
			sm.since = now + 0.1f;
			return;
		}
		sm.since = now + 0.4f;
		sm.phase = 3;
		return;
	}
	if (now < sm.since)
		return;
	sm.stopped += G->vr_ags_absorbed - sm.absorbed;
	sm.disarmed += w ? 0.0f : 1.0f;
	sm.hurt += sm.hp - E (g)->health;
	sm.tries++;
	qc::VR_AGT_Remove (g);
	G->vr_agt_grunt = G->world;
	sm.phase = 0;
	// (none disarmed yet: up to three times the tries before it counts as "never", 16 miss a rare one in 1 of 80 cells)
	// The axe's narrow haft stops about 40% of nails and bolts. At 16
	// trials, one shot can put it either side of half the reference rate.
	const int rounds = Rounds (kWids[sm.wid] == WID_AXE ? 64 : 16);
	if (sm.tries >= rounds && (sm.disarmed > 0.0f || sm.wid >= kSwung || sm.tries >= 3 * rounds))
		MeetNext (G);
}
} // namespace qc

#endif // QVR_TESTS
