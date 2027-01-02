// vr_foeai_charge.cpp -- foe tactics (docs/vr-port/FOE_TACTICS.md): an ogre's charge. A short wind-up, then straight at
// you, its weapon up; what it meets is struck, and thrown back and aside.
//
// Its blow is the blow on the move (vr_foeai_melee.cpp), for the look alone: its body's meeting you deals the one hit, so
// that a chainsaw's bites and an axe's edge come to the same.
#include "game_rt.h"
#include "game_consts.h"
#include "game_bi.h"
#include "decls/vr_foeai.h"
#include "decls/vr_armedgrunt.h"
#include "decls/vr_armedgrunt_play.h"
#include "decls/vr_armedgrunt_pose.h"
#include "decls/vr_grapple.h"
#include "decls/vr_util.h"
#include "decls/vr.h"
#include "decls/base.h"
#include "decls/combat.h"
#include "decls/frikbot.h"
#include "decls/weapons.h"
#include "gview/vr_foeai_charge.h"
#include "game_fields.h"
#include "game_ent.h"
#include "vr_armedkinds.h"
#include "vr_radiuslist.h"
#include "vr/vr_meleetell.hpp"

namespace
{
using game::Ent;
namespace bi = game::bi;

constexpr float kLevel = 30.0f; // you this far above or below it: no charge
constexpr float kGentle = 0.45f; // ... a slope between: units up a unit along
constexpr float kSooner = 0.17f; // s before it is there what it runs aside goes
constexpr float kLighter = 0.95f; // of its own size: it runs aside what is smaller
constexpr float kMeets = 60.0f; // units ahead of its middle yours is as they meet (48: their boxes side by side)
constexpr float kBehind = 20.0f; // ... and behind it: past you
constexpr float kTall = 60.0f;
constexpr float kLooks = 0.1f; // s between two looks at what is in its way
constexpr float kAhead = 48.0f; // units it looks ahead
constexpr float kStuck = 0.2f; // s it pushes at what doesn't give way
constexpr float kAimed = 0.12f; // s before it goes it has made up its mind where

// .vr_fch_phase
constexpr float kWindUp = 0.0f;
constexpr float kGoing = 1.0f;
constexpr float kPast = 2.0f; // you hit, or behind it: running on a little
constexpr float kSpent = 3.0f; // standing, its weapon down: your chance

glm::vec3 Flat (glm::vec3 v)
{
	v.z = 0.0f;
	return v;
}

glm::vec3 LeftOf (glm::vec3 way)
{
	return glm::vec3 (-way.y, way.x, 0.0f);
}

bool Blade (Ent prop)
{
	return prop && qc::VR_AG_Class (prop->weapon) == armed::classMelee;
}

void Phase (Ent g, float phase, float seconds)
{
	QCPP_VM ();
	g.set (&qfields::vr_fch_phase, phase);
	g.set (&qfields::vr_fch_till, G->time + seconds);
}

void Finish (Ent g, game::Str how)
{
	QCPP_VM ();
	qc::VR_FA_End (g);
	g.set (&qfields::vr_fm_ran, 0.0f);
	const float every = qbi::max_ (0.0f, qvr::vr_foeai_charge_every.value) * (0.75f + 0.5f * qbi::random ()) *
	                    (qc::VR_FA_Elite (g) ? qbi::max_ (0.0f, qvr::vr_foeai_charge_elite.value) : 1.0f);
	g.set (&qfields::vr_fch_shots, 0.0f);
	g.set (&qfields::vr_fch_after, 0.0f);
	g.set (&qfields::vr_fch_next, G->time + every / qc::VR_AGAI_Skill (0.75f, 1.15f, 1.3f));
	qc::VR_AGAI_AttackFinished (g, 0.4f);
	qc::VR_AG_Log (how);
}

// Its run over, its weapon still down.
void Spent (Ent g, float share)
{
	g.set (&qfields::vr_fa_speed, 0.0f);
	g.set (&qfields::vr_fm_ran, 0.0f);
	g.set (&qfields::vr_fa_pitch, 8.0f);
	Phase (g, kSpent, qbi::max_ (0.0f, qvr::vr_foeai_charge_recover.value) * share * qvr::meleetell::skillRecover ());
}

// What its weapon's own blow deals.
float BlowDamage (Ent g)
{
	const Ent p = g->vr_ag_prop;
	if (g->vr_ag_act == armed::actSaw || p->weapon == armed::chainsaw)
	{
		return qvr::vr_agrunt_saw_dmg_ogre.value;
	}
	g.set (&qfields::weapon, p->weapon);
	g.set (&qfields::weaponflags, p->weaponflags);
	return qc::VR_AG_WeaponBlowDmg (g);
}

// Stopped for as long as the charge's stagger takes, whatever its poise or the parry's own stagger.
void Reels (Ent g, Ent by)
{
	QCPP_VM ();
	const float till = G->time + qbi::max_ (0.0f, qvr::vr_foeai_charge_stagger.value) * qvr::meleetell::skillRecover ();
	if (g->health <= 0.0f || g->vr_knockdown != 0.0f)
	{
		return;
	}
	if (g->vr_kd_stagger == 0.0f && g->vr_parry_stagger_until < till)
	{
		qc::VR_Parry_InterruptFor (g, by, till - G->time);
	}
	g.set (&qfields::vr_parry_stagger_until, qbi::max_ (g->vr_parry_stagger_until, till));
	g.set (&qfields::attack_finished, qbi::max_ (g->attack_finished, till));
}

// It meets player `p`: its one hit, or a parry that stops it.
void Meet (Ent g, Ent p)
{
	QCPP_VM ();
	const glm::vec3 way = g->vr_fa_way;
	const glm::vec3 left = LeftOf (way);
	const float side = qdot (Flat (qc::VR_AI_Origin (g, p) - g->origin), left) >= 0.0f ? 1.0f : -1.0f;
	g.set (&qfields::vr_fch_hit, 1.0f);
	g.set (&qfields::vr_melee_blow_reach, kMeets + 16.0f);
	g.set (&qfields::vr_melee_blow_time, G->time);
	G->vr_parried = 0.0f;
	g.set (&qfields::vr_eshove_striking, 1.0f); // (its push is this one's own: no other from T_Damage)
	qc::T_Damage (p, g, g, BlowDamage (g) * qbi::max_ (0.0f, qvr::vr_foeai_charge_damage.value));
	g.set (&qfields::vr_eshove_striking, 0.0f);
	const bool parried = G->vr_parried != 0.0f;
	qc::sound (g, 1.0f, QS ("vr/shove.wav"), parried ? 0.6f : 1.0f, 1.0f);

	const float far = qvr::vr_enemy_shove.value != 0.0f ? qbi::max_ (0.0f, qvr::vr_foeai_charge_throw.value) : 0.0f;
	if (parried)
	{
		qc::VR_EnemyShove_Push (p, way, far * 0.25f);
		Finish (g, QS ("foeai: its charge parried"));
		Reels (g, p);
		return;
	}
	if (far > 0.0f)
	{
		qc::VR_EnemyShove_Push (p, way + left * (side * qvr::vr_foeai_charge_aside.value), far);
		p.set (&qfields::velocity, p->velocity + glm::vec3 (0.0f, 0.0f, qbi::max_ (0.0f, qvr::vr_foeai_charge_lift.value)));
		p.set (&qfields::flags, p->flags - (float)((int)p->flags & (int)qk::FL_ONGROUND));
		qc::VR_Climb_KnockOff (p, QS ("an ogre's charge"));
	}
	p.set (&qfields::punchangle, glm::vec3 (-6.0f, 0.0f, side * -7.0f));
	{
		const game::SelfScope scope (p);
		bi::haptic (qk::cVR_MainHand, 0.0f, 0.35f, 50.0f, 1.0f);
		bi::haptic (qk::cVR_OffHand, 0.0f, 0.35f, 50.0f, 1.0f);
	}
	qc::VR_AG_Log (QS ("foeai: its charge hit"));
	qc::VR_FA_Glide (g, way, g->vr_fa_speed, 0.12f); // (a step more, and it stands)
	Phase (g, kPast, 0.12f);
}

// Something solid in its way: it reels back from it.
void Crash (Ent g)
{
	QCPP_VM ();
	const glm::vec3 back = g->vr_fa_way * -1.0f;
	qc::sound (g, 1.0f, QS ("vr/shove.wav"), 1.0f, 1.0f);
	Finish (g, QS ("foeai: its charge into a wall"));
	if (qvr::vr_knockdown.value != 0.0f)
	{
		qc::VR_Knockdown_Stagger (g, back, 0.6f, 1.0f);
	}
	Reels (g, g->enemy);
}

// Smaller than it is: a grunt, an enforcer, a knight, a dog.
bool Lighter (Ent g, Ent it)
{
	return qc::VR_Push_Mass (it) < qc::VR_Push_Mass (g) * kLighter;
}

bool Foe (Ent g, Ent it)
{
	return it != g && ((int)it->flags & (int)qk::FL_MONSTER) != 0 && it->health > 0.0f && it->vr_knockdown == 0.0f;
}

// One as big as it is between it and you, `d` away.
bool BigBetween (Ent g, const glm::vec3& way, float d)
{
	RadiusList near (g->origin + way * (d * 0.5f), d * 0.5f);
	for (int e = near.next (); e; e = near.next ())
	{
		const Ent it (e);
		const glm::vec3 to = it->origin - g->origin;
		if (Foe (g, it) && !Lighter (g, it) && qbi::fabs (qdot (to, LeftOf (way))) < g->maxs.x + it->maxs.x &&
		    qbi::fabs (to.z) < kTall)
		{
			return true;
		}
	}
	return false;
}

// Those smaller than it on its way: run aside, to one side and the other, stumbling, none hurt.
void RunAside (Ent g)
{
	QCPP_VM ();
	const glm::vec3 way = g->vr_fa_way, left = LeftOf (way);
	const float ahead = g->maxs.x + 16.0f + g->vr_fa_speed * kSooner;
	RadiusList near (g->origin + way * (ahead * 0.5f), ahead * 0.5f + 48.0f);
	for (int e = near.next (); e; e = near.next ())
	{
		const Ent it (e);
		if (!Foe (g, it) || G->time < it->vr_fch_aside || !Lighter (g, it))
		{
			continue;
		}
		const glm::vec3 to = it->origin - g->origin;
		const float off = qdot (to, left);
		const float on = qdot (to, way);
		if (on < 0.0f || on > ahead + it->maxs.x || qbi::fabs (off) > g->maxs.x + it->maxs.x + 6.0f ||
		    qbi::fabs (to.z) > kTall)
		{
			continue;
		}
		const auto room = [&] (float side)
		{
			const glm::vec3 up (0.0f, 0.0f, 18.0f);
			bi::tracebox (it->origin + up, it->mins, it->maxs, it->origin + up + left * (side * 48.0f), 1.0f, it);
			return G->trace_fraction >= 1.0f && G->trace_startsolid == 0.0f;
		};
		float side = qbi::fabs (off) > 8.0f ? (off > 0.0f ? 1.0f : -1.0f) : (qbi::random () < 0.5f ? 1.0f : -1.0f);
		side = room (side) || !room (-side) ? side : -side;
		const glm::vec3 dir = qbi::normalize (left * side + way * 0.45f);
		it.set (&qfields::vr_fch_aside, G->time + 1.5f);
		qc::VR_Push (it, dir, qbi::max_ (0.0f, qvr::vr_foeai_charge_shove.value), 90.0f);
		// (the stumble: a body on its feet still, which it runs past; none to be had: its pain's)
		const float sure = G->vr_kd_stagger_sure;
		G->vr_kd_stagger_sure = 1.0f;
		const bool stumbles = qvr::vr_knockdown.value != 0.0f &&
		                      ((int)it->flags & ((int)qk::FL_FLY | (int)qk::FL_SWIM)) == 0 &&
		                      qc::VR_Knockdown_Stagger (it, dir, qbi::max_ (0.0f, qvr::vr_foeai_charge_stumble.value), 1.0f) !=
		                          0.0f;
		G->vr_kd_stagger_sure = sure;
		if (!stumbles)
		{
			G->vr_parry_noragdoll = 1.0f;
			qc::VR_Parry_InterruptFor (it, g, 0.5f);
			G->vr_parry_noragdoll = 0.0f;
		}
		qc::sound (it, qk::CHAN_AUTO, QS ("vr/shove.wav"), 0.8f, 1.0f);
		qc::VR_AG_Log (QS ("foeai: runs one aside"));
	}
}

// What is in its way: a monster shoved aside, a prop sent flying, a player met. False: a wall, or nothing at all.
bool Clears (Ent g, bool& wall)
{
	QCPP_VM ();
	const glm::vec3 way = g->vr_fa_way;
	const glm::vec3 up (0.0f, 0.0f, 18.0f);
	g.set (&qfields::vr_fch_look, G->time + kLooks);
	bi::tracebox (g->origin + up, g->mins, g->maxs, g->origin + up + way * kAhead, 0.0f, g);
	wall = false;
	if (G->trace_fraction >= 1.0f && G->trace_startsolid == 0.0f)
	{
		return false;
	}
	const Ent it = G->trace_ent;
	if (!it || it == G->world)
	{
		wall = qbi::fabs (G->trace_plane_normal.z) < 0.7f && qdot (G->trace_plane_normal, way) < -0.5f;
		return false;
	}
	const int flags = (int)it->flags;
	if ((flags & (int)qk::FL_CLIENT) != 0)
	{
		if (it->health > 0.0f && !(g->charmed != 0.0f && g->charmer == it) && G->trace_fraction * kAhead < 8.0f &&
		    g->vr_fch_hit == 0.0f)
		{
			Meet (g, it);
		}
		return true;
	}
	if ((flags & (int)qk::FL_MONSTER) != 0)
	{
		if (Lighter (g, it))
		{
			return true; // (on its way: RunAside)
		}
		const glm::vec3 left = LeftOf (way);
		const float side = qdot (Flat (it->origin - g->origin), left) >= 0.0f ? 1.0f : -1.0f;
		qc::VR_Push (it, way * 0.6f + left * side, qbi::max_ (0.0f, qvr::vr_foeai_charge_shove.value), 120.0f);
		return true;
	}
	if (qc::VR_AI_IsSolidProp (it) != 0.0f)
	{
		bi::physicspush (it,
		                 (it->absmin + it->absmax) * 0.5f,
		                 way * g->vr_fa_speed + glm::vec3 (0.0f, 0.0f, 90.0f),
		                 qc::VR_Grapple_MonsterMass (g));
		return true;
	}
	wall = it->solid == qk::SOLID_BSP;
	return false;
}

// Off it goes, where you were heading.
void Go (Ent g)
{
	QCPP_VM ();
	const float speed = qbi::max_ (50.0f, qvr::vr_foeai_charge_speed.value);
	qc::VR_FA_Stand (g);
	g.set (&qfields::vr_fa_pitch, 34.0f);
	g.set (&qfields::vr_fm_ran, 0.01f);
	qc::VR_FA_Glide (g, g->vr_fm_at, speed, 3.0f);
	Phase (g, kGoing, 3.0f);
}

void Going (Ent g)
{
	QCPP_VM ();
	const float speed = qbi::max_ (50.0f, g->vr_fa_speed);
	glm::vec3 to = Flat (qc::VR_AI_Origin (g, g->enemy) - g->origin);
	if (g->vr_fch_phase == kGoing && qdot (to, g->vr_fa_way) > qvr::vr_foeai_charge_lock.value)
	{
		// (a little after you, no more: a step aside beats it)
		float turn = bi::anglemod (bi::vectoyaw (to) - bi::vectoyaw (g->vr_fa_way));
		turn = turn > 180.0f ? turn - 360.0f : turn;
		const float most = qbi::max_ (0.0f, qvr::vr_foeai_charge_turn.value) * G->frametime;
		const float by = qbi::max_ (-most, qbi::min_ (most, turn)) * 0.0174532925f;
		const glm::vec3 way = g->vr_fa_way;
		g.set (&qfields::vr_fa_way, qbi::normalize (way * qbi::cos (by) + LeftOf (way) * qbi::sin (by)));
	}
	qc::VR_FA_TurnTo (g, bi::vectoyaw (g->vr_fa_way), 500.0f);
	RunAside (g);
	const foeai::Glide glide = qc::VR_FA_GlideFrame (g);
	const glm::vec3 way = g->vr_fa_way;
	to = qc::VR_AI_Origin (g, g->enemy) - g->origin;
	const float ahead = qdot (to, way);
	const float aside = qbi::fabs (qdot (to, LeftOf (way)));

	// (the saw comes down a moment before: its blow is let go as it arrives)
	const float early = g->vr_ag_act == armed::actSaw ? 0.14f : 0.05f;
	const bool met = g->vr_fch_hit != 0.0f;
	const foeai::Blow blow = qc::VR_FA_BlowOnTheMove (g, met ? 0.0f : (ahead - kMeets) / speed - early);
	if (blow >= foeai::Blow::over)
	{
		Finish (g, blow == foeai::Blow::lost ? QS ("foeai: its charge stopped") : QS ("foeai: its charge over"));
		return;
	}
	if (blow == foeai::Blow::landed)
	{
		qc::VR_FA_BlowStays (g);
	}
	if (!met && ((int)g->enemy->flags & (int)qk::FL_CLIENT) != 0 && !(g->charmed != 0.0f && g->charmer == g->enemy) &&
	    g->enemy->health > 0.0f && ahead < kMeets && ahead > -kBehind && aside < qvr::vr_foeai_charge_wide.value &&
	    qbi::fabs (to.z) < kTall)
	{
		Meet (g, g->enemy);
		return;
	}
	if (glide == foeai::Glide::blocked || (g->vr_fch_phase == kGoing && G->time >= g->vr_fch_look))
	{
		bool wall = false;
		const bool clears = Clears (g, wall);
		if (g->vr_fa_act == 0.0f || g->vr_fch_hit != (met ? 1.0f : 0.0f))
		{
			return; // (a player met)
		}
		if (glide == foeai::Glide::blocked && wall && !met)
		{
			Crash (g);
			return;
		}
		if (glide == foeai::Glide::blocked && !clears)
		{
			Spent (g, 1.0f); // (a ledge, a step: it stops short)
			return;
		}
	}
	if (glide != foeai::Glide::blocked)
	{
		g.set (&qfields::vr_fch_stuck, G->time);
	}
	else if (G->time - g->vr_fch_stuck > kStuck)
	{
		Spent (g, 1.0f);
		return;
	}
	if (g->vr_fch_phase == kGoing && ahead < -kBehind)
	{
		const float on = qbi::max_ (0.0f, qvr::vr_foeai_charge_past.value) / speed;
		g.set (&qfields::vr_fa_glide_till, G->time + on);
		Phase (g, kPast, on);
		qc::VR_AG_Log (QS ("foeai: its charge went past you"));
	}
	else if (glide == foeai::Glide::done || glide == foeai::Glide::off)
	{
		Spent (g, g->vr_fch_hit != 0.0f ? 0.5f : 1.0f);
	}
}

// `due`: it has fired so many shots that it means to, as soon as there is a way.
bool Begins (Ent self, bool due)
{
	QCPP_VM ();
	// (a gun in its left hand, its saw or its blade in the other: it goes with the blade)
	const bool swap = !Blade (self->vr_ag_prop) && Blade (self->vr_ag_prop2);
	if (!swap && !Blade (self->vr_ag_prop))
	{
		return false;
	}
	const Ent foe = self->enemy;
	const glm::vec3 to = qc::VR_AI_Origin (self, foe) - self->origin;
	const float d = qbi::vlen (Flat (to));
	if (d < qvr::vr_foeai_charge_near.value || d > qvr::vr_foeai_charge_far.value || qbi::fabs (to.z) > kLevel + kGentle * d)
	{
		return false;
	}
	if ((G->time - foe->vr_fch_at < qvr::vr_foeai_charge_apart.value && foe->vr_fch_at <= G->time) ||
	    (!due && !qc::VR_FA_Chance (qvr::vr_foeai_charge_chance.value)) || qc::VR_AGG_HoldFire (self) != 0.0f ||
	    qc::visible (self, foe) == 0.0f)
	{
		return false;
	}
	const glm::vec3 dir = Flat (to) * (1.0f / d);
	if (BigBetween (self, dir, d) || !qc::VR_FA_Goes (self, dir, d - 40.0f, d - 40.0f, true))
	{
		return false;
	}
	if (swap)
	{
		qc::VR_AG_Swap (self);
		self.set (&qfields::vr_agr_switches, self->vr_agr_switches + 1.0f);
	}
	qc::VR_FA_Begin (self, foeai::charge, 5.0f);
	Phase (self, kWindUp, qbi::max_ (0.0f, qvr::vr_foeai_charge_windup.value) * qvr::meleetell::skillWindup ());
	qc::VR_FA_BlowBegin (self, 0, false);
	if (self->vr_ag_act == armed::actSaw)
	{
		self.set (&qfields::vr_ag_act_kind, 2.0f); // (over its head: vr_agonesaw.cpp)
	}
	self.set (&qfields::vr_ag_act_hit, 2.0f); // (its body's meeting you hits, its weapon doesn't)
	self.set (&qfields::vr_ag_act_hitl, 1.0f);
	self.set (&qfields::vr_fch_hit, 0.0f);
	self.set (&qfields::vr_fch_look, 0.0f);
	self.set (&qfields::vr_fch_stuck, G->time);
	self.set (&qfields::vr_fm_at, Flat (to));
	self.set (&qfields::vr_fa_pitch, -18.0f);
	foe.set (&qfields::vr_fch_at, G->time);
	foe.set (&qfields::vr_fm_struck, G->time);
	qc::VR_SoundVaried (self, qk::CHAN_VOICE, QS ("ogre/ogwake.wav"), 1.0f, qk::ATTN_NORM);
	qc::VR_AG_Log (bi::sprintf (QS ("foeai: charges from %.0f units%s, %.0f shots after the last"),
	                            d,
	                            due ? QS (", due") : QS (""),
	                            self->vr_fch_shots));
	return true;
}
} // namespace

namespace qc
{

void VR_FA_ChargeShot (Ent g, float wid)
{
	QCPP_VM ();
	const float what = qc::VR_AG_Class (wid);
	if (g->vr_ag_kind != armed::ogre || what == armed::classMelee)
	{
		return;
	}
	// (a nail is no grenade)
	constexpr float kNail = 0.2f;
	g.set (&qfields::vr_fch_shots, g->vr_fch_shots + (what == armed::classAuto ? kNail : 1.0f));
	if (g->vr_fch_after <= 0.0f)
	{
		g.set (&qfields::vr_fch_after, qbi::floor (qbi::max_ (0.0f, qvr::vr_foeai_charge_shots.value) + qbi::random ()));
	}
}

bool VR_FA_Steadfast (Ent g)
{
	return g->vr_fa_act == (float)foeai::charge && g->vr_fch_phase <= kPast && g->vr_eshove_striking == 0.0f &&
	       qvr::vr_foeai_charge_steadfast.value != 0.0f; // (as it meets you: a parry stops it)
}

bool VR_FA_Elite (Ent g)
{
	return ((int)g->vr_attrs & (int)qk::VR_ATTR_ELITE) != 0;
}

bool VR_FA_ChargeStep (Ent self, float)
{
	QCPP_VM ();
	if (self->vr_fa_act == (float)foeai::charge)
	{
		if (self->vr_fm_ran <= 0.0f)
		{
			self.set (&qfields::frame, qc::VR_AM_StandFrame (self, qbi::floor (G->time * 10.0f))); // (every server frame: below)
		}
		return true;
	}
	if (self->vr_ag_kind != armed::ogre || self->vr_fa_act != 0.0f || G->time < self->vr_fch_next)
	{
		return false;
	}
	self.set (&qfields::vr_fch_next, G->time + 0.1f + 0.1f * qbi::random ());
	// (so many shots since the last: its next one waits)
	const bool due = self->vr_fch_after > 0.0f && self->vr_fch_shots >= self->vr_fch_after &&
	                 qvr::vr_foeai_charge_shots.value > 0.0f;
	if (!qc::VR_FA_On (qvr::vr_foeai_charge.value) || !self->enemy || ((int)self->enemy->flags & (int)qk::FL_CLIENT) == 0 ||
	    self->enemy->health <= 0.0f || (!due && G->time < self->attack_finished) || self->vr_ag_seek ||
	    self->vr_ag_tug_pl || self->vr_ag_took_at > 0.0f || self->vr_parry_stagger_until > G->time ||
	    self->vr_kd_stagger != 0.0f || self->vr_ai_gate > 0.0f)
	{
		return false;
	}
	return Begins (self, due);
}

void VR_FA_ChargeFrame (Ent g)
{
	QCPP_VM ();
	if (g->vr_fch_phase == kGoing || g->vr_fch_phase == kPast)
	{
		Going (g);
		return;
	}
	const glm::vec3 to = Flat (qc::VR_AI_Origin (g, g->enemy) - g->origin);
	const bool windup = g->vr_fch_phase == kWindUp;
	if (!windup || G->time < g->vr_fch_till - kAimed)
	{
		qc::VR_FA_TurnTo (g, bi::vectoyaw (to), windup ? 300.0f : 90.0f);
		const glm::vec3 lead = to + Flat (g->enemy->velocity) * 0.3f;
		if (qbi::vlen (lead) >= 1.0f)
		{
			g.set (&qfields::vr_fm_at, lead);
		}
		else if (qbi::vlen (to) >= 1.0f)
		{
			g.set (&qfields::vr_fm_at, to);
		}
	}
	const foeai::Blow blow = qc::VR_FA_BlowOnTheMove (g, windup ? 10.0f : 0.0f);
	if (windup)
	{
		if (blow >= foeai::Blow::landed)
		{
			Finish (g, QS ("foeai: its charge stopped as it wound up"));
		}
		else if (blow == foeai::Blow::held && G->time >= g->vr_fch_till)
		{
			Go (g);
		}
		return;
	}
	if (blow == foeai::Blow::lost || G->time >= g->vr_fch_till)
	{
		Finish (g, blow == foeai::Blow::lost ? QS ("foeai: its charge stopped") : QS ("foeai: its charge over"));
	}
	else if (blow == foeai::Blow::landed)
	{
		qc::VR_FA_BlowStays (g);
	}
}

} // namespace qc
