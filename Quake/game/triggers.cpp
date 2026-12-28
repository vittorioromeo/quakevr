// triggers.cpp -- the game code of QuakeC's triggers.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/base.h"
#include "decls/combat.h"
#include "decls/frikbot.h"
#include "decls/honey.h"
#include "decls/vr.h"
#include "decls/vr_carry.h"
#include "decls/vr_mg.h"
#include "decls/vr_mg3.h"
#include "decls/vr_stealth.h"
#include "gview/triggers.h"
#include "game_fields.h"
#include "game_ent.h"
#include "vr_achieve.h"
#include "vr_to.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int max_health = 79;
constexpr int count = 527;
constexpr int targetname = 91;
constexpr int velocity = 16;
constexpr int velocity_y = 17;
constexpr int velocity_z = 18;
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int trigger_reactivate = 2638;
constexpr int multi_wait = 2639;
constexpr int multi_trigger = 2640;
constexpr int multi_killed = 2641;
constexpr int multi_use = 2642;
constexpr int multi_touch = 2643;
constexpr int trigger_multiple = 2644;
constexpr int trigger_once = 2645;
constexpr int trigger_relay = 2646;
constexpr int trigger_secret = 2647;
constexpr int counter_use = 2648;
constexpr int trigger_counter = 2649;
constexpr int play_teleport = 2650;
constexpr int spawn_tfog = 2651;
constexpr int tdeath_touch = 2652;
constexpr int spawn_tdeath = 2653;
constexpr int VR_TeleportTakes = 2654;
constexpr int teleport_touch = 2655;
constexpr int VR_Portal_Crossed = 2656;
constexpr int info_teleport_destination = 2657;
constexpr int teleport_use = 2658;
constexpr int MG3_teleport_activate = 2659;
constexpr int trigger_teleport = 2660;
constexpr int trigger_skill_touch = 2661;
constexpr int trigger_setskill = 2662;
constexpr int trigger_onlyregistered_touch = 2663;
constexpr int trigger_onlyregistered = 2664;
constexpr int hurt_setdamage = 2665;
constexpr int hurt_on = 2666;
constexpr int hurt_touch = 2667;
constexpr int trigger_hurt = 2668;
constexpr int trigger_push_touch = 2669;
constexpr int trigger_push_use = 2670;
constexpr int trigger_push = 2671;
constexpr int trigger_monsterjump_touch = 2672;
constexpr int trigger_monsterjump = 2673;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm ambience_hum1_wav {56864}; // "ambience/hum1.wav"
constexpr game::StrImm ambience_windfly_wav {56865}; // "ambience/windfly.wav"
constexpr game::StrImm couldn_t_find_target {56858}; // "couldn't find target"
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm grenade {53559}; // "grenade"
constexpr game::StrImm health_and_notouch_don_t_make {56847}; // "health and notouch don't make sense\n"
constexpr game::StrImm minigrenade {55217}; // "MiniGrenade"
constexpr game::StrImm misc_r_tele1_wav {56854}; // "misc/r_tele1.wav"
constexpr game::StrImm misc_r_tele2_wav {56855}; // "misc/r_tele2.wav"
constexpr game::StrImm misc_r_tele3_wav {56856}; // "misc/r_tele3.wav"
constexpr game::StrImm misc_r_tele4_wav {53948}; // "misc/r_tele4.wav"
constexpr game::StrImm misc_r_tele5_wav {56857}; // "misc/r_tele5.wav"
constexpr game::StrImm misc_secret_wav {56845}; // "misc/secret.wav"
constexpr game::StrImm misc_talk_wav {54050}; // "misc/talk.wav"
constexpr game::StrImm misc_trigger1_wav {56846}; // "misc/trigger1.wav"
constexpr game::StrImm multigrenade {54666}; // "MultiGrenade"
constexpr game::StrImm no_target {56863}; // "no target"
constexpr game::StrImm no_targetname {56862}; // "no targetname"
constexpr game::StrImm only_1_more_to_go {56852}; // "Only 1 more to go..."
constexpr game::StrImm only_2_more_to_go {56851}; // "Only 2 more to go..."
constexpr game::StrImm only_3_more_to_go {56850}; // "Only 3 more to go..."
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm sequence_completed {56853}; // "Sequence completed!"
constexpr game::StrImm skill {51107}; // "skill"
constexpr game::StrImm teledeath {56628}; // "teledeath"
constexpr game::StrImm teledeath2 {56630}; // "teledeath2"
constexpr game::StrImm there_are_more_to_go {56849}; // "There are more to go..."
constexpr game::StrImm trigger_secret {55125}; // "trigger_secret"
constexpr game::StrImm you_found_a_secret_area {56848}; // "You found a secret area!"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// triggers.qc:2
void trigger_reactivate (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::trigger_reactivate);
	// self.solid = SOLID_TRIGGER;
	self.set (&qfields::solid, qk::SOLID_TRIGGER);
	// };
}

// triggers.qc:14
void multi_wait (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::multi_wait);
	// if(self.max_health)
	if (self->max_health != 0.0f)
	{
		// self.health = self.max_health;
		self.set (&qfields::health, self->max_health);
		// self.takedamage = DAMAGE_YES;
		self.set (&qfields::takedamage, qk::DAMAGE_YES);
		// self.solid = SOLID_BBOX;
		self.set (&qfields::solid, qk::SOLID_BBOX);
	}
	// };
}

// triggers.qc:28
void multi_trigger ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::multi_trigger);
	const Ent self = game::self ();
	// if(self.nextthink > time)
	if (self->nextthink > G->time)
	{
		// return;        // allready been triggered
		return;
	}
	// if(self.classname == "trigger_secret")
	if (QCPP_SEQ (self->classname, qstr::trigger_secret))
	{
		// if(self.enemy.classname != "player")
		if (QI (QCPP_SNE (E (self->enemy)->classname, qstr::player)))
		{
			// return;
			return;
		}
		// found_secrets = found_secrets + 1;
		G->found_secrets = G->found_secrets + 1.0f;
		// WriteByte(MSG_ALL, SVC_FOUNDSECRET);
		qc::WriteByte (to::everyone (), qk::SVC_FOUNDSECRET);
		achieve::secret (self->enemy);
		// self.think = SUB_Null;
		self.set (&qfields::think, G->SUB_Null);
		// if(skill == 0){
		if (G->skill == 0.0f)
		{
			// remove(self.oldenemy);
			bi::remove (self->oldenemy);
		}
		// if(self.noise != NULLSTR)
	}
	if (QI (QCPP_SNE (self->noise, I (616))))
	{
		// sound(self, CHAN_VOICE, self.noise, 1, ATTN_NORM);
		qc::sound (G->self, qk::CHAN_VOICE, self->noise, 1.0f, qk::ATTN_NORM);
	}
	// self.takedamage = DAMAGE_NO;
	self.set (&qfields::takedamage, 0.0f);
	// activator = self.enemy;
	G->activator = self->enemy;
	achieve::message (self->enemy, self->message);
	// SUB_UseTargets();
	qc::SUB_UseTargets ();
	// if(self.wait > 0)
	if (self->wait > 0.0f)
	{
		// self.think = multi_wait;
		self.set (&qfields::think, G->multi_wait);
		// self.nextthink = time + self.wait;
		self.set (&qfields::nextthink, G->time + self->wait);
		// else
		// self.touch = SUB_Null;
	}
	else
	{
		self.set (&qfields::touch, G->SUB_Null);
		// self.nextthink = time + 0.1;
		self.set (&qfields::nextthink, G->time + 0.100000001f);
		// self.think = SUB_Remove;
		self.set (&qfields::think, G->SUB_Remove);
		// if(self.cnt > 0)
	}
	if (self->cnt > 0.0f)
	{
		// self.cnt = self.cnt - 1;
		self.set (&qfields::cnt, self->cnt - 1.0f);
		// if(self.cnt == 0)
		if (self->cnt == 0.0f)
		{
			// self.touch = SUB_Null;
			self.set (&qfields::touch, G->SUB_Null);
			// self.nextthink = time + 0.1;
			self.set (&qfields::nextthink, G->time + 0.100000001f);
			// self.think = SUB_Remove;
			self.set (&qfields::think, G->SUB_Remove);
		}
		// };
	}
}

// triggers.qc:87
void multi_killed ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::multi_killed);
	const Ent self = game::self ();
	// self.enemy = damage_attacker;
	self.set (&qfields::enemy, G->damage_attacker);
	// multi_trigger();
	qc::multi_trigger ();
	// };
}

// triggers.qc:93
void multi_use ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::multi_use);
	const Ent self = game::self ();
	// self.enemy = activator;
	self.set (&qfields::enemy, G->activator);
	// multi_trigger();
	qc::multi_trigger ();
	// };
}

// triggers.qc:99
void multi_touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::multi_touch);
	const Ent self = game::self ();
	// if(other.classname != "player")
	if (QI (QCPP_SNE (E (G->other)->classname, qstr::player)))
	{
		// return;
		return;
	}
	// if(self.movedir != '0 0 0')
	if (qvne (self->movedir, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		// makevectors(other.angles);
		bi::makevectors (E (G->other)->angles);
		// if(v_forward * self.movedir < 0)
		if (qdot (G->v_forward, self->movedir) < 0.0f)
		{
			// return;        // not facing the right way
			return;
		}
		// self.enemy = other;
	}
	self.set (&qfields::enemy, G->other);
	// multi_trigger();
	qc::multi_trigger ();
	// };
}

/*QUAKED trigger_multiple (.5 .5 .5) ? notouch
Variable sized repeatable trigger.  Must be targeted at one or more entities.  If "health" is set, the trigger must be killed to activate each time.
If "delay" is set, the trigger waits some time after activating before firing.
"wait" : Seconds between triggerings. (.2 default)
"cnt" how many times it can be triggered (infinite default)
If notouch is set, the trigger is only fired by other entities, not by touching.
NOTOUCH has been obsoleted by trigger_relay!
sounds
1)    secret
2)    beep beep
3)    large switch
4)
set "message" to text string
*/
// triggers.qc:131
void trigger_multiple (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::trigger_multiple);
	float t0, t1;
	// if(VR_SF_SpawnInhibited()) return;
	t0 = qc::VR_SF_SpawnInhibited (self) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// if(self.sounds == 1)
	switch (qcpp_case (self->sounds))
	{
		case 1:
        // precache_sound("misc/secret.wav");
			bi::precache_sound (qstr::misc_secret_wav);
        // self.noise = "misc/secret.wav";
			self.set (&qfields::noise, qstr::misc_secret_wav);
        // else if(self.sounds == 2)
			break;
		case 2:
        // precache_sound("misc/talk.wav");
			bi::precache_sound (qstr::misc_talk_wav);
        // self.noise = "misc/talk.wav";
			self.set (&qfields::noise, qstr::misc_talk_wav);
        // else if(self.sounds == 3)
			break;
		case 3:
        // precache_sound("misc/trigger1.wav");
			bi::precache_sound (qstr::misc_trigger1_wav);
        // self.noise = "misc/trigger1.wav";
			self.set (&qfields::noise, qstr::misc_trigger1_wav);
			break;
	}
	// if((MG1_Campaign() || MG3_Campaign()) && (self.spawnflags & SPAWNFLAG_TRIGGER_FIRST))
	t0 = qc::MG1_Campaign ();
	t1 = t0 != 0.0f;
	if (!QI (t1))
	{
		F (OFS_RETURN) = qc::MG3_Campaign ();
	}
	t0 = t0 || F (OFS_RETURN);
	if (QI (t0))
	{
		t1 = (float)((int)self->spawnflags & (int)qk::SPAWNFLAG_TRIGGER_FIRST);
	}
	if (t0 && t1)
	{
		// self.spawnflags = self.spawnflags - SPAWNFLAG_TRIGGER_FIRST;
		self.set (&qfields::spawnflags, self->spawnflags - qk::SPAWNFLAG_TRIGGER_FIRST);
		// self.sounds = 0; // (its noise is precached: not again outside the spawn functions)
		self.set (&qfields::sounds, 0.0f);
		// self.use = trigger_multiple;
		self.set (&qfields::use, G->trigger_multiple);
		// return;
		return;
	}
	// if(!self.wait)
	if (!QI (self->wait))
	{
		// self.wait = 0.2;
		self.set (&qfields::wait, 0.200000003f);
	}
	// self.use = multi_use;
	self.set (&qfields::use, G->multi_use);
	// InitTrigger();
	qc::InitTrigger (self);
	// if(self.health)
	if (self->health != 0.0f)
	{
		// if(self.spawnflags & SPAWNFLAG_NOTOUCH)
		if ((float)((int)self->spawnflags & (int)qk::SPAWNFLAG_NOTOUCH) != 0.0f)
		{
			// objerror ("health and notouch don't make sense\n");
			bi::objerror (qstr::health_and_notouch_don_t_make);
		}
		// self.max_health = self.health;
		t1 = QF (QCPP_ADDRESS (self, fld::max_health, 189869));
		QCPP_STOREP (QI (t1), QI (self->health));
		// self.th_die = multi_killed;
		self.set (&qfields::th_die, G->multi_killed);
		// self.takedamage = DAMAGE_YES;
		self.set (&qfields::takedamage, qk::DAMAGE_YES);
		// self.solid = SOLID_BBOX;
		self.set (&qfields::solid, qk::SOLID_BBOX);
		// setorigin(self, self.origin);    // make sure it links into the world
		bi::setorigin (self, self->origin);
		// else
		// if(!(self.spawnflags & SPAWNFLAG_NOTOUCH))
	}
	else if (!QI ((float)((int)self->spawnflags & (int)qk::SPAWNFLAG_NOTOUCH)))
	{
		// self.touch = multi_touch;
		self.set (&qfields::touch, G->multi_touch);
	}
	// if(self.cnt == 0)
	if (self->cnt == 0.0f)
	{
		// self.cnt = -1;
		self.set (&qfields::cnt, -1.0f);
	}
	// if(VR_GameUtil_EnableHoneyExtensions())
	t0 = qc::VR_GameUtil_EnableHoneyExtensions () != 0.0f;
	if (QI (t0))
	{
		// if(self.target == "" && self.message != "" && self.wait != 2)
		t0 = QCPP_SEQ (self->target, qstr::empty);
		if (QI (t0))
		{
			t1 = QCPP_SNE (self->message, qstr::empty);
		}
		if ((t0 && t1) && self->wait != 2.0f)
		{
			// self.wait = 2;
			self.set (&qfields::wait, 2.0f);
		}
		// };
	}
}

/*QUAKED trigger_once (.5 .5 .5) ? notouch
Variable sized trigger. Triggers once, then removes itself.  You must set the key "target" to the name of another object in the level that has a matching
"targetname".  If "health" is set, the trigger must be killed to activate.
If notouch is set, the trigger is only fired by other entities, not by touching.
if "killtarget" is set, any objects that have a matching "target" will be removed when the trigger is fired.
if "angle" is set, the trigger will only fire when someone is facing the direction of the angle.  Use "360" for an angle of 0.
sounds
1)    secret
2)    beep beep
3)    large switch
4)
set "message" to text string
*/
// triggers.qc:217
void trigger_once (Ent self)
{
	const FnFrame frame (fnum::trigger_once);
	// self.wait = -1;
	self.set (&qfields::wait, -1.0f);
	// trigger_multiple();
	qc::trigger_multiple (self);
	// };
}

/*QUAKED trigger_relay (.5 .5 .5) (-8 -8 -8) (8 8 8)
This fixed size trigger cannot be touched, it can only be fired by other events.  It can contain killtargets, targets, delays, and messages.
*/
// triggers.qc:228
void trigger_relay (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::trigger_relay);
	float t0;
	// if(VR_SF_SpawnInhibited()) return;
	t0 = qc::VR_SF_SpawnInhibited (self) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// self.use = SUB_UseTargets;
	self.set (&qfields::use, G->SUB_UseTargets);
	// };
}

/*QUAKED trigger_secret (.5 .5 .5) ?
secret counter trigger
sounds
1)    secret
2)    beep beep
3)
4)
set "message" to text string
*/
// triggers.qc:246
void trigger_secret ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::trigger_secret);
	const Ent self = game::self ();
	float sk, t0;
	int secamb;
	glm::vec3 o;
	// if(VR_SF_SpawnInhibited()) return;
	t0 = qc::VR_SF_SpawnInhibited (self) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// total_secrets += 1;
	G->total_secrets = G->total_secrets + 1.0f;
	// self.wait = -1;
	self.set (&qfields::wait, -1.0f);
	// if(!self.message)
	if (QCPP_SNOT (self->message))
	{
		// self.message = "You found a secret area!";
		self.set (&qfields::message, qstr::you_found_a_secret_area);
	}
	// if(!self.sounds)
	if (!QI (self->sounds))
	{
		// self.sounds = 1;
		self.set (&qfields::sounds, 1.0f);
	}
	// if(self.sounds == 1)
	if (self->sounds == 1.0f)
	{
		// precache_sound("misc/secret.wav");
		bi::precache_sound (qstr::misc_secret_wav);
		// self.noise = "misc/secret.wav";
		self.set (&qfields::noise, qstr::misc_secret_wav);
		// else if(self.sounds == 2)
	}
	else if (self->sounds == 2.0f)
	{
		// precache_sound("misc/talk.wav");
		bi::precache_sound (qstr::misc_talk_wav);
		// self.noise = "misc/talk.wav";
		self.set (&qfields::noise, qstr::misc_talk_wav);
	}
	// trigger_multiple();
	qc::trigger_multiple (self);
	// sk = cvar_hget(cvarh_skill); // Stupid hack because the skill global isn't set
	sk = qbi::cvar_hget (G->cvarh_skill);
	// if(sk == 0)
	if (sk == 0.0f)
	{
		// o = (self.mins + self.maxs) * 0.5;
		o = (self->mins + self->maxs) * 0.5f;
		// secamb = ambient_secret_spawn(o);
		secamb = qc::ambient_secret_spawn (o).ofs ();
		// self.oldenemy = secamb;
		self.set (&qfields::oldenemy, Ent (secamb));
	}
	// };
}

// triggers.qc:290
void counter_use ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::counter_use);
	const Ent self = game::self ();
	float t0;
	int t1;
	// self.count = self.count - 1;
	t1 = QCPP_ADDRESS (G->self, fld::count, 189968);
	QCPP_STOREP (t1, QI (self->count - 1.0f));
	// if(self.count < 0)
	if (self->count < 0.0f)
	{
		// return;
		return;
	}
	// if(self.count != 0)
	if (self->count != 0.0f)
	{
		// if(activator.classname == "player"
		t0 = QCPP_SEQ (E (G->activator)->classname, qstr::player);
		// && (self.spawnflags & SPAWNFLAG_NOMESSAGE) == 0)
		if (QI (t0))
		{
			t1 = QI ((float)((int)self->spawnflags & (int)qk::SPAWNFLAG_NOMESSAGE) == 0.0f);
		}
		if (t0 && QF (t1))
		{
			// if(self.count >= 4)
			if (self->count >= 4.0f)
			{
				// centerprint(activator, "There are more to go...");
				qc::centerprint (G->activator, qstr::there_are_more_to_go);
				// return;
				return;
			}
			// else if(self.count == 3)
			if (self->count == 3.0f)
			{
				// centerprint(activator, "Only 3 more to go...");
				qc::centerprint (G->activator, qstr::only_3_more_to_go);
				// return;
				return;
			}
			// else if(self.count == 2)
			if (self->count == 2.0f)
			{
				// centerprint(activator, "Only 2 more to go...");
				qc::centerprint (G->activator, qstr::only_2_more_to_go);
				// return;
				return;
			}
			// centerprint(activator, "Only 1 more to go...");
			qc::centerprint (G->activator, qstr::only_1_more_to_go);
		}
		// return;
		return;
	}
	// if(activator.classname == "player"
	t0 = QCPP_SEQ (E (G->activator)->classname, qstr::player);
	// && (self.spawnflags & SPAWNFLAG_NOMESSAGE) == 0)
	if (QI (t0))
	{
		t1 = QI ((float)((int)self->spawnflags & (int)qk::SPAWNFLAG_NOMESSAGE) == 0.0f);
	}
	if (t0 && QF (t1))
	{
		// centerprint(activator, "Sequence completed!");
		qc::centerprint (G->activator, qstr::sequence_completed);
	}
	// self.enemy = activator;
	self.set (&qfields::enemy, G->activator);
	// multi_trigger();
	qc::multi_trigger ();
	// };
}

/*QUAKED trigger_counter (.5 .5 .5) ? nomessage
Acts as an intermediary for an action that takes multiple inputs.

If nomessage is not set, t will print "1 more.. " etc when triggered and "sequence complete" when finished.

After the counter has been triggered "count" times (default 2), it will fire all of it's targets and remove itself.
*/
// triggers.qc:327
void trigger_counter (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::trigger_counter);
	float t0;
	// if(MG_WorldCampaign()) {
	t0 = qc::MG_WorldCampaign () != 0.0f;
	if (QI (t0))
	{
		// if(VR_SF_SpawnInhibited()) return;
		t0 = qc::VR_SF_SpawnInhibited (self) != 0.0f;
		if (QI (t0))
		{
			return;
		}
		// if(!self.count) self.count = 2;
		if (!QI (self->count))
		{
			self.set (&qfields::count, 2.0f);
		}
		// if(!self.wait) self.wait = self.count;
		if (!QI (self->wait))
		{
			self.set (&qfields::wait, self->count);
		}
		// self.use = MG_counter_use;
		self.set (&qfields::use, G->MG_counter_use);
		// return;
		return;
	}
	// self.wait = -1;
	self.set (&qfields::wait, -1.0f);
	// if(!self.count)
	if (!QI (self->count))
	{
		// self.count = 2;
		self.set (&qfields::count, 2.0f);
	}
	// self.use = counter_use;
	self.set (&qfields::use, G->counter_use);
	// };
}

// triggers.qc:357
void play_teleport (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::play_teleport);
	float v;
	int t0;
	// v = random() * 5;
	v = qbi::random () * 5.0f;
	// if(v < 1)
	if (v < 1.0f)
	{
		// tmpstr = "misc/r_tele1.wav";
		t0 = qstr::misc_r_tele1_wav.id ();
		// else if(v < 2)
	}
	else if (v < 2.0f)
	{
		// tmpstr = "misc/r_tele2.wav";
		t0 = qstr::misc_r_tele2_wav.id ();
		// else if(v < 3)
	}
	else if (v < 3.0f)
	{
		// tmpstr = "misc/r_tele3.wav";
		t0 = qstr::misc_r_tele3_wav.id ();
		// else if(v < 4)
	}
	else if (v < 4.0f)
	{
		// tmpstr = "misc/r_tele4.wav";
		t0 = qstr::misc_r_tele4_wav.id ();
		// else
		// tmpstr = "misc/r_tele5.wav";
	}
	else
	{
		t0 = qstr::misc_r_tele5_wav.id ();
		// sound(self, CHAN_VOICE, tmpstr, 1, ATTN_NORM);
	}
	qc::sound (self, qk::CHAN_VOICE, game::Str (t0), 1.0f, qk::ATTN_NORM);
	// remove(self);
	bi::remove (self);
	// };
}

// triggers.qc:378
void spawn_tfog (glm::vec3 org)
{
	QCPP_VM ();
	const FnFrame frame (fnum::spawn_tfog);
	int s;
	// s = spawn();
	s = bi::spawn ().ofs ();
	// s.origin = org;
	Ent (s).set (&qfields::origin, org);
	// s.nextthink = time + 0.2;
	Ent (s).set (&qfields::nextthink, G->time + 0.200000003f);
	// s.think = play_teleport;
	Ent (s).set (&qfields::think, G->play_teleport);
	// WriteByte(MSG_BROADCAST, SVC_TEMPENTITY);
	qc::WriteByte (to::everyoneLossy (), qk::SVC_TEMPENTITY);
	// WriteByte(MSG_BROADCAST, TE_TELEPORT);
	qc::WriteByte (to::everyoneLossy (), TE_TELEPORT);
	// WriteVec3(MSG_BROADCAST, org);
	qc::WriteVec3 (to::everyoneLossy (), org);
	// };
}

// triggers.qc:392
void tdeath_touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::tdeath_touch);
	// if(other == self.owner)
	if (G->other == E (G->self)->owner)
	{
		// return;
		return;
	}
	// (spawnspread: an arrival's, not in deathmatch: never another player -- vr_spawnplace.cpp)
	if (qc::VR_SpawnPlace_Spares (game::self (), G->other) != 0.0f)
	{
		return;
	}
	// if(other.classname == "player")
	if (QCPP_SEQ (E (G->other)->classname, qstr::player))
	{
		// if(other.invincible_finished > time)
		if (E (G->other)->invincible_finished > G->time)
		{
			// self.classname = "teledeath2";
			game::self ().set (&qfields::classname, qstr::teledeath2);
		}
		// if(self.owner.classname != "player")
		if (QI (QCPP_SNE (E (E (G->self)->owner)->classname, qstr::player)))
		{
			// T_Damage(self.owner, self, self, 50000);
			qc::T_Damage (Ent (QI (E (G->self)->owner.bits ())), G->self, G->self, 50000.0f);
			// return;
			return;
		}
		// if(other.health > 0)
	}
	if (E (G->other)->health > 0.0f)
	{
		// T_Damage(other, self, self, 50000);
		qc::T_Damage (G->other, G->self, G->self, 50000.0f);
	}
	// };
}

// triggers.qc:421
Ent spawn_tdeath (glm::vec3 org, Ent death_owner) // (spawnspread: returns it, for VR_SpawnPlace_Tdeath)
{
	QCPP_VM ();
	const FnFrame frame (fnum::spawn_tdeath);
	int death;
	// death = spawn();
	death = bi::spawn ().ofs ();
	// death.classname = "teledeath";
	Ent (death).set (&qfields::classname, qstr::teledeath);
	// death.movetype = MOVETYPE_NONE;
	Ent (death).set (&qfields::movetype, 0.0f);
	// death.solid = SOLID_TRIGGER;
	Ent (death).set (&qfields::solid, qk::SOLID_TRIGGER);
	// death.angles = '0 0 0';
	Ent (death).set (&qfields::angles, glm::vec3 (0.0f, 0.0f, 0.0f));
	// setsize(death, death_owner.mins - '1 1 1', death_owner.maxs + '1 1 1');
	bi::setsize (Ent (death),
	             E (death_owner)->mins - glm::vec3 (1.0f, 1.0f, 1.0f),
	             E (death_owner)->maxs + glm::vec3 (1.0f, 1.0f, 1.0f));
	// setorigin(death, org);
	bi::setorigin (Ent (death), org);
	// death.touch = tdeath_touch;
	Ent (death).set (&qfields::touch, G->tdeath_touch);
	// death.nextthink = time + 0.2;
	Ent (death).set (&qfields::nextthink, G->time + 0.200000003f);
	// death.think = SUB_Remove;
	Ent (death).set (&qfields::think, G->SUB_Remove);
	// death.owner = death_owner;
	Ent (death).set (&qfields::owner, death_owner);
	// force_retouch = 2;        // make sure even still objects get hit
	G->force_retouch = 2.0f;
	// };
	return Ent (death);
}

// triggers.qc:442
float VR_TeleportTakes (Ent t, Ent who)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_TeleportTakes);
	float t1 = F (80793); // (read before written on a path: the VM's slot)
	float ignoreName, ternary;
	int t0;
	// if(t.targetname != NULLSTR)
	if (QI (QCPP_SNE (E (t)->targetname, I (616))))
	{
		// float ignoreName = MG_WorldCampaign() ? (t.spawnflags & 4) : (t.spawnflags & IGNORE_TARGETNAME);
		t0 = QI (qc::MG_WorldCampaign () != 0.0f);
		if (t0)
		{
			ternary = (float)((int)E (t)->spawnflags & (int)4.0f);
		}
		else
		{
			ternary = (float)((int)E (t)->spawnflags & (int)qk::IGNORE_TARGETNAME);
		}
		ignoreName = ternary;
		// if(!ignoreName && t.nextthink < time)
		t0 = QI (!ignoreName);
		if (t0)
		{
			t1 = E (t)->nextthink < G->time;
		}
		if (QF (t0) && t1)
		{
			// return FALSE;        // not fired yet
			return 0.0f;
		}
		// return !(t.spawnflags & PLAYER_ONLY) || who.classname == "player";
	}
	t0 = QI (!(float)((int)E (t)->spawnflags & (int)qk::PLAYER_ONLY));
	if (!t0)
	{
		t1 = QCPP_SEQ (E (who)->classname, qstr::player);
	}
	return QF (t0) || t1;
}

// triggers.qc:455
void teleport_touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::teleport_touch);
	const Ent self = game::self ();
	float t1 = F (80793); // (read before written on a path: the VM's slot)
	float t0;
	int t;
	glm::vec3 org, teleportedFrom, v0;
	// if(!VR_TeleportTakes(self, other))
	t0 = qc::VR_TeleportTakes (G->self, G->other);
	if (!QI (t0))
	{
		// return;
		return;
	}
	// if(other.health <= 0 || other.solid != SOLID_SLIDEBOX)
	if (E (G->other)->health <= 0.0f || E (G->other)->solid != G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		// return;
		return;
	}
	// if(portal_handles(self, other))
	t0 = bi::portal_handles (G->self, G->other) != 0.0f;
	if (QI (t0))
	{
		// return;
		return;
	}
	// SUB_UseTargets();
	qc::SUB_UseTargets ();
	// spawn_tfog (other.origin);
	qc::spawn_tfog (E (G->other)->origin);
	// t = find(world, targetname, self.target);
	t = bi::find (G->world, fld::targetname, self->target).ofs ();
	// if(!t)
	if (!t)
	{
		// objerror ("couldn't find target");
		bi::objerror (qstr::couldn_t_find_target);
	}
	// makevectors(t.mangle);
	bi::makevectors (E (t)->mangle);
	// org = t.origin + 32 * v_forward;
	org = E (t)->origin + (32.0f * G->v_forward);
	// spawn_tfog (org);
	qc::spawn_tfog (org);
	// spawn_tdeath(t.origin, other);
	qc::spawn_tdeath (E (t)->origin, G->other);
	// if(!other.health)
	if (!QI (E (G->other)->health))
	{
		// other.origin = t.origin;
		G->other.set (&qfields::origin, E (t)->origin);
		// other.velocity = (v_forward * other.velocity_x) + (v_forward * other.velocity_y);
		v0 = G->v_forward * E (G->other)->velocity.x;
		v0 = v0 + (G->v_forward * E (G->other)->velocity.y);
		G->other.set (&qfields::velocity, v0);
		// return;
		return;
	}
	// vector teleportedFrom = other.origin; // QVR
	teleportedFrom = E (G->other)->origin;
	// if(MG_WorldCampaign() && other.classname == "player")
	t0 = qc::MG_WorldCampaign ();
	t1 = t0 != 0.0f;
	if (QI (t1))
	{
		t1 = QCPP_SEQ (E (G->other)->classname, qstr::player);
	}
	if (t0 && t1)
	{
		// other.fog_active_fog_trigger = world;
		G->other.set (&qfields::fog_active_fog_trigger, G->world);
		// VR_Fog_PushFrom(other, t, 0);
		qc::VR_Fog_PushFrom (G->other, Ent (t), 0.0f);
	}
	// setorigin(other, t.origin);
	bi::setorigin (G->other, E (t)->origin);
	// other.angles = t.mangle;
	G->other.set (&qfields::angles, E (t)->mangle);
	// if(other.classname == "player")
	if (QCPP_SEQ (E (G->other)->classname, qstr::player))
	{
		// VR_Carry_Teleported(other, teleportedFrom); // QVR: what the hands carry comes along (vr_carry.qc)
		qc::VR_Carry_Teleported (G->other, teleportedFrom);
		// VR_Stealth_Teleported(other, self); // QVR: his trail goes through it (a hunter follows, vr_stealth.qc)
		qc::VR_Stealth_Teleported (G->other, G->self);
		// other.fixangle = 1;        // turn this way immediately
		G->other.set (&qfields::fixangle, 1.0f);
		// other.teleport_time = time + 0.7;
		G->other.set (&qfields::teleport_time, G->time + 0.699999988f);
		// if(other.flags & FL_ONGROUND)
		if ((float)((int)E (G->other)->flags & (int)qk::FL_ONGROUND) != 0.0f)
		{
			// other.flags = other.flags - FL_ONGROUND;
			G->other.set (&qfields::flags, E (G->other)->flags - qk::FL_ONGROUND);
		}
		// other.velocity = v_forward * 300;
		G->other.set (&qfields::velocity, G->v_forward * 300.0f);
	}
	// other.flags = other.flags - (other.flags & FL_ONGROUND);
	t0 = E (G->other)->flags - (float)((int)E (G->other)->flags & (int)qk::FL_ONGROUND);
	G->other.set (&qfields::flags, t0);
	// };
}

// triggers.qc:524
void VR_Portal_Crossed (glm::vec3 xFrom, float xReturning, float xYaw, float xFace, float xBack)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Portal_Crossed);
	int who;
	// entity who = other;
	who = G->other.ofs ();
	// activator = other;
	G->activator = G->other;
	// if(!xReturning) { SUB_UseTargets(); }
	if (!QI (xReturning))
	{
		qc::SUB_UseTargets ();
	}
	// VR_Carry_Teleported(who, xFrom);
	qc::VR_Carry_Teleported (Ent (who), xFrom);
	// if(who.classname == "player" && !xReturning)
	if (QCPP_SEQ (E (who)->classname, qstr::player) && (!xReturning))
	{
		// VR_Stealth_Teleported(who, self);
		qc::VR_Stealth_Teleported (Ent (who), G->self);
	}
	// VR_Stealth_Crossed(who, xFrom, xYaw, xFace, xBack);
	qc::VR_Stealth_Crossed (Ent (who), xFrom, xYaw, xFace, xBack);
	// };
}

/*QUAKED info_teleport_destination (.5 .5 .5) (-8 -8 -8) (8 8 32)
This is the destination marker for a teleporter.  It should have a "targetname" field with the same value as a teleporter's "target" field.
*/
// triggers.qc:540
void info_teleport_destination (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::info_teleport_destination);
	// self.mangle = self.angles;
	self.set (&qfields::mangle, self->angles);
	// self.angles = '0 0 0';
	self.set (&qfields::angles, glm::vec3 (0.0f, 0.0f, 0.0f));
	// self.model = "";
	self.set (&qfields::model, qstr::empty);
	// self.origin = self.origin + '0 0 27';
	self.set (&qfields::origin, self->origin + glm::vec3 (0.0f, 0.0f, 27.0f));
	// if(!self.targetname)
	if (QCPP_SNOT (self->targetname))
	{
		// objerror ("no targetname");
		bi::objerror (qstr::no_targetname);
	}
	// };
}

// triggers.qc:551
void teleport_use (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::teleport_use);
	// self.nextthink = time + 0.2;
	self.set (&qfields::nextthink, G->time + 0.200000003f);
	// force_retouch = 2;        // make sure even still objects get hit
	G->force_retouch = 2.0f;
	// self.think = SUB_Null;
	self.set (&qfields::think, G->SUB_Null);
	// };
}

// triggers.qc:559
void MG3_teleport_activate (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_teleport_activate);
	// self.use = teleport_use;
	self.set (&qfields::use, G->teleport_use);
	// self.touch = teleport_touch;
	self.set (&qfields::touch, G->teleport_touch);
	// };
}

/*QUAKED trigger_teleport (.5 .5 .5) ? PLAYER_ONLY SILENT CTF_ONLY
Any object touching this will be transported to the corresponding info_teleport_destination entity. You must set the "target" field, and create an object with a "targetname" field that matches.

If the trigger_teleport has a targetname, it will only teleport entities when it has been fired.
*/
// triggers.qc:570
void trigger_teleport (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::trigger_teleport);
	float t1 = F (80793); // (read before written on a path: the VM's slot)
	float t0;
	glm::vec3 o;
	// if(VR_SF_SpawnInhibited()) return;
	t0 = qc::VR_SF_SpawnInhibited (self) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// if(!VR_OtherFlags() && (self.spawnflags & SPAWNFLAG_TRIGGER_SPAWN)){
	if (!qc::VR_OtherFlags () && (float)((int)self->spawnflags & (int)qk::SPAWNFLAG_TRIGGER_SPAWN))
	{
		// self.use = trigger_teleport;
		self.set (&qfields::use, G->trigger_teleport);
		// self.spawnflags = (self.spawnflags & PLAYER_ONLY) | SILENT | IGNORE_TARGETNAME;
		self.set (&qfields::spawnflags,
		          (float)((int)(float)((int)(float)((int)self->spawnflags & (int)qk::PLAYER_ONLY) | (int)qk::SILENT) |
		                  (int)qk::IGNORE_TARGETNAME));
		// return;
		return;
	}
	// if(!VR_OtherFlags() && (self.spawnflags & CTF_ONLY))
	if (!qc::VR_OtherFlags () && (float)((int)self->spawnflags & (int)qk::CTF_ONLY))
	{
		// if(teamplay < TEAM_CTF || teamplay > TEAM_CTF_ALT)
		if ((G->teamplay < qk::TEAM_CTF) || (G->teamplay > qk::TEAM_CTF_ALT))
		{
			// remove(self);
			bi::remove (self);
			// return;
			return;
		}
		// InitTrigger();
	}
	qc::InitTrigger (self);
	// self.touch = teleport_touch;
	self.set (&qfields::touch, G->teleport_touch);
	// if(!self.target)
	if (QCPP_SNOT (self->target))
	{
		// objerror ("no target");
		bi::objerror (qstr::no_target);
	}
	// self.use = teleport_use;
	self.set (&qfields::use, G->teleport_use);
	// if(MG3_Campaign() && (self.spawnflags & 8) && self.targetname != NULLSTR)
	t0 = qc::MG3_Campaign ();
	t1 = t0 != 0.0f;
	if (QI (t1))
	{
		t1 = (float)((int)self->spawnflags & (int)8.0f);
	}
	if ((t0 && t1) && QCPP_SNE (self->targetname, I (616)))
	{
		// self.use = MG3_teleport_activate;
		self.set (&qfields::use, G->MG3_teleport_activate);
		// self.touch = SUB_Null;
		self.set (&qfields::touch, G->SUB_Null);
	}
	// if(!(self.spawnflags & SILENT))
	if (!QI ((float)((int)self->spawnflags & (int)qk::SILENT)))
	{
		// precache_sound("ambience/hum1.wav");
		bi::precache_sound (qstr::ambience_hum1_wav);
		// o = (self.mins + self.maxs)*0.5;
		o = (self->mins + self->maxs) * 0.5f;
		// ambientsound(o, "ambience/hum1.wav",0.5 , ATTN_STATIC);
		bi::ambientsound (o, qstr::ambience_hum1_wav, 0.5f, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	}
	// };
}

// triggers.qc:622
void trigger_skill_touch (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::trigger_skill_touch);
	// if(other.classname != "player")
	if (QI (QCPP_SNE (E (G->other)->classname, qstr::player)))
	{
		// return;
		return;
	}
	// cvar_set ("skill", self.message);
	bi::cvar_set (qstr::skill, self->message);
	// };
}

/*QUAKED trigger_setskill (.5 .5 .5) ?
sets skill level to the value of "message".
Only used on start map.
*/
// triggers.qc:634
void trigger_setskill (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::trigger_setskill);
	// InitTrigger();
	qc::InitTrigger (self);
	// self.touch = trigger_skill_touch;
	self.set (&qfields::touch, G->trigger_skill_touch);
	// };
}

// triggers.qc:649
void trigger_onlyregistered_touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::trigger_onlyregistered_touch);
	const Ent self = game::self ();
	int t0;
	// if(other.classname != "player")
	if (QI (QCPP_SNE (E (G->other)->classname, qstr::player)))
	{
		// return;
		return;
	}
	// if(self.attack_finished > time)
	if (self->attack_finished > G->time)
	{
		// return;
		return;
	}
	// self.attack_finished = time + 2;
	self.set (&qfields::attack_finished, G->time + 2.0f);
	// if(cvar_hget(cvarh_registered))
	t0 = QI (qbi::cvar_hget (G->cvarh_registered) != 0.0f);
	if (t0)
	{
		// self.message = "";
		self.set (&qfields::message, qstr::empty);
		// SUB_UseTargets();
		qc::SUB_UseTargets ();
		// remove(self);
		bi::remove (G->self);
		// };
		return;
	}
	// if(self.message != "")
	if (QI (QCPP_SNE (self->message, qstr::empty)))
	{
		// centerprint(other, self.message);
		qc::centerprint (G->other, self->message);
		// sound(other, CHAN_BODY, "misc/talk.wav", 1, ATTN_NORM);
		qc::sound (G->other, qk::CHAN_BODY, qstr::misc_talk_wav, 1.0f, qk::ATTN_NORM);
	}
	// };
}

/*QUAKED trigger_onlyregistered (.5 .5 .5) ?
Only fires if playing the registered version, otherwise prints the message
*/
// triggers.qc:676
void trigger_onlyregistered (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::trigger_onlyregistered);
	// precache_sound("misc/talk.wav");
	bi::precache_sound (qstr::misc_talk_wav);
	// InitTrigger();
	qc::InitTrigger (self);
	// self.touch = trigger_onlyregistered_touch;
	self.set (&qfields::touch, G->trigger_onlyregistered_touch);
	// };
}

// triggers.qc:687
void hurt_setdamage (Ent ent, float amount)
{
	QCPP_VM ();
	const FnFrame frame (fnum::hurt_setdamage);
	// ent.dmg = amount;
	ent.set (&qfields::dmg, amount);
	// if(!amount)
	if (!QI (amount))
	{
		// ent.solid = SOLID_NOT;
		ent.set (&qfields::solid, 0.0f);
		// else
		// ent.solid = SOLID_TRIGGER;
	}
	else
	{
		ent.set (&qfields::solid, qk::SOLID_TRIGGER);
		// ent.nextthink = -1;
	}
	ent.set (&qfields::nextthink, -1.0f);
	// };
}

// triggers.qc:701
void hurt_on (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::hurt_on);
	// self.solid = SOLID_TRIGGER;
	self.set (&qfields::solid, qk::SOLID_TRIGGER);
	// self.nextthink = -1;
	self.set (&qfields::nextthink, -1.0f);
	// force_retouch = 2;
	G->force_retouch = 2.0f;
	// };
}

// triggers.qc:710
void hurt_touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::hurt_touch);
	// if(other.takedamage)
	if (E (G->other)->takedamage != 0.0f)
	{
		// A gib, a head, a small gib (vr_gib_destroy): gone quietly, the trigger left armed (fixes1206: a deadly pit's
		// gibs burst one a second with their sound and their small gibs, for a minute)
		if (qc::VR_Gib_TriggerRemove (G->other))
		{
			return;
		}
		// self.solid = SOLID_NOT;
		game::self ().set (&qfields::solid, 0.0f);
		// T_Damage(other, self, self, self.dmg);
		qc::T_Damage (G->other, G->self, G->self, E (G->self)->dmg);
		// self.think = hurt_on;
		game::self ().set (&qfields::think, G->hurt_on);
		// self.nextthink = time + 1;
		game::self ().set (&qfields::nextthink, G->time + 1.0f);
		// if(self.cnt > 0)
		if (E (G->self)->cnt > 0.0f)
		{
			// self.cnt = self.cnt - 1;
			game::self ().set (&qfields::cnt, E (G->self)->cnt - 1.0f);
			// if(self.cnt == 0)
			if (E (G->self)->cnt == 0.0f)
			{
				// self.touch = SUB_Null;
				game::self ().set (&qfields::touch, G->SUB_Null);
				// self.nextthink = time + 0.1;
				game::self ().set (&qfields::nextthink, G->time + 0.100000001f);
				// self.think = SUB_Remove;
				game::self ().set (&qfields::think, G->SUB_Remove);
			}
			// return;
		}
	}
}

/*QUAKED trigger_hurt (.5 .5 .5) ?
Any object touching this will be hurt
set dmg to damage amount
defalt dmg = 5
"cnt" default infinite, how many times to trigger
*/
// triggers.qc:743
void trigger_hurt (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::trigger_hurt);
	// InitTrigger();
	qc::InitTrigger (self);
	// self.touch = hurt_touch;
	self.set (&qfields::touch, G->hurt_touch);
	// if(!self.dmg)
	if (!QI (self->dmg))
	{
		// self.dmg = 5;
		self.set (&qfields::dmg, 5.0f);
	}
	// if(self.cnt == 0)
	if (self->cnt == 0.0f)
	{
		// self.cnt = -1;
		self.set (&qfields::cnt, -1.0f);
	}
	// };
}

// triggers.qc:762
void trigger_push_touch (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::trigger_push_touch);
	glm::vec3 v0;
	// if(!(self.spawnflags & PUSH_ACTIVE))
	if (!QI ((float)((int)self->spawnflags & (int)qk::PUSH_ACTIVE)))
	{
		// return;
		return;
	}
	// if(other.classname == "grenade")
	if (QCPP_SEQ (E (G->other)->classname, qstr::grenade))
	{
		// other.velocity = self.speed * self.movedir * 10;
		v0 = (self->speed * self->movedir) * 10.0f;
		G->other.set (&qfields::velocity, v0);
		// else if(other.classname == "MiniGrenade")
	}
	else if (QCPP_SEQ (E (G->other)->classname, qstr::minigrenade))
	{
		// other.velocity = self.speed * self.movedir * 10;
		v0 = (self->speed * self->movedir) * 10.0f;
		G->other.set (&qfields::velocity, v0);
		// else if(other.classname == "MultiGrenade")
	}
	else if (QCPP_SEQ (E (G->other)->classname, qstr::multigrenade))
	{
		// other.velocity = self.speed * self.movedir * 10;
		v0 = (self->speed * self->movedir) * 10.0f;
		G->other.set (&qfields::velocity, v0);
		// else if(other.health > 0)
	}
	else if (E (G->other)->health > 0.0f)
	{
		// other.velocity = self.speed * self.movedir * 10;
		v0 = (self->speed * self->movedir) * 10.0f;
		G->other.set (&qfields::velocity, v0);
		// if(other.classname == "player")
		if (QCPP_SEQ (E (G->other)->classname, qstr::player))
		{
			// if(other.fly_sound < time)
			if (E (G->other)->fly_sound < G->time)
			{
				// other.fly_sound = time + 1.5;
				G->other.set (&qfields::fly_sound, G->time + 1.5f);
				// sound(other, CHAN_AUTO, "ambience/windfly.wav", 1, ATTN_NORM);
				qc::sound (G->other, qk::CHAN_AUTO, qstr::ambience_windfly_wav, 1.0f, qk::ATTN_NORM);
			}
			// if(self.spawnflags & PUSH_ONCE)
		}
	}
	if ((float)((int)self->spawnflags & (int)qk::PUSH_ONCE) != 0.0f)
	{
		// remove(self);
		bi::remove (self);
	}
	// };
}

// triggers.qc:790
void trigger_push_use (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::trigger_push_use);
	// if(self.spawnflags & PUSH_ACTIVE)
	if ((float)((int)self->spawnflags & (int)qk::PUSH_ACTIVE) != 0.0f)
	{
		// self.spawnflags = self.spawnflags - PUSH_ACTIVE;
		self.set (&qfields::spawnflags, self->spawnflags - qk::PUSH_ACTIVE);
		// };
		return;
	}
	// self.spawnflags = self.spawnflags + PUSH_ACTIVE;
	self.set (&qfields::spawnflags, self->spawnflags + qk::PUSH_ACTIVE);
	// };
}

/*QUAKED trigger_push (.5 .5 .5) ? PUSH_ONCE PUSH_TOGL PUSH_ACTIVE
Pushes the player.

speed: velocity of push. (default 1000)
*/
// triggers.qc:804
void trigger_push (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::trigger_push);
	// if(self.spawnflags & PUSH_TOGL)
	if ((float)((int)self->spawnflags & (int)qk::PUSH_TOGL) != 0.0f)
	{
		// self.use = trigger_push_use;
		self.set (&qfields::use, G->trigger_push_use);
		// else
		// self.spawnflags = self.spawnflags + PUSH_ACTIVE;
	}
	else
	{
		self.set (&qfields::spawnflags, self->spawnflags + qk::PUSH_ACTIVE);
		// InitTrigger();
	}
	qc::InitTrigger (self);
	// precache_sound("ambience/windfly.wav");
	bi::precache_sound (qstr::ambience_windfly_wav);
	// self.touch = trigger_push_touch;
	self.set (&qfields::touch, G->trigger_push_touch);
	// if(!self.speed)
	if (!QI (self->speed))
	{
		// self.speed = 1000;
		self.set (&qfields::speed, 1000.0f);
	}
	// };
}

// triggers.qc:825
void trigger_monsterjump_touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::trigger_monsterjump_touch);
	float t0;
	int t1 = I (80793); // (read before written on a path: the VM's slot)
	// if((other.flags & (FL_MONSTER | FL_FLY | FL_SWIM)) != FL_MONSTER)
	if ((float)((int)E (G->other)->flags & (int)35.0f) != qk::FL_MONSTER)
	{
		// return;
		return;
	}
	// if(self.message != "" && other.classname != self.message)
	t0 = QCPP_SNE (E (G->self)->message, qstr::empty);
	if (QI (t0))
	{
		t1 = QI (QCPP_SNE (E (G->other)->classname, E (G->self)->message));
	}
	if (t0 && QF (t1))
	{
		// return;
		return;
	}
	// other.velocity_x = self.movedir_x * self.speed;
	t0 = E (G->self)->movedir.x * E (G->self)->speed;
	QSETF (G->other, fld::velocity, 190655, t0);
	// other.velocity_y = self.movedir_y * self.speed;
	t0 = E (G->self)->movedir.y * E (G->self)->speed;
	QSETF (G->other, fld::velocity_y, 190660, t0);
	// if(!(other.flags & FL_ONGROUND)){
	if (!QI ((float)((int)E (G->other)->flags & (int)qk::FL_ONGROUND)))
	{
		// return;
		return;
	}
	// other.flags = other.flags - FL_ONGROUND;
	G->other.set (&qfields::flags, E (G->other)->flags - qk::FL_ONGROUND);
	// other.velocity_z = self.height;
	QSETF (G->other, fld::velocity_z, 190671, E (G->self)->height);
	// if(self.spawnflags & PUSH_ONCE){
	if ((float)((int)E (G->self)->spawnflags & (int)qk::PUSH_ONCE) != 0.0f)
	{
		// if(self.delay){
		if (E (G->self)->delay != 0.0f)
		{
			// SUB_DoLater(SUB_Remove, self.delay);
			qc::SUB_DoLater (G->SUB_Remove, E (G->self)->delay);
			// }else{
			// SUB_Remove();
		}
		else
		{
			qc::SUB_Remove (game::self ());
			// if(self.cnt>0)
		}
	}
	if (E (G->self)->cnt > 0.0f)
	{
		// self.cnt = self.cnt - 1;
		game::self ().set (&qfields::cnt, E (G->self)->cnt - 1.0f);
		// if(self.cnt == 0)
		if (E (G->self)->cnt == 0.0f)
		{
			// self.touch = SUB_Null;
			game::self ().set (&qfields::touch, G->SUB_Null);
			// self.nextthink = time + 0.1;
			game::self ().set (&qfields::nextthink, G->time + 0.100000001f);
			// self.think = SUB_Remove;
			game::self ().set (&qfields::think, G->SUB_Remove);
		}
		// };
	}
}

/*QUAKED trigger_monsterjump (.5 .5 .5) ?
Walking monsters that touch this will jump in the direction of the trigger's angle
"speed" default to 200, the speed thrown forward
"height" default to 200, the speed thrown upwards
"cnt" default infinite, how many times to trigger
*/
// triggers.qc:876
void trigger_monsterjump (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::trigger_monsterjump);
	// if(!self.speed)
	if (!QI (self->speed))
	{
		// self.speed = 200;
		self.set (&qfields::speed, 200.0f);
	}
	// if(!self.height)
	if (!QI (self->height))
	{
		// self.height = 200;
		self.set (&qfields::height, 200.0f);
	}
	// if(self.angles == '0 0 0')
	if (qveq (self->angles, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		// self.angles = '0 360 0';
		self.set (&qfields::angles, glm::vec3 (0.0f, 360.0f, 0.0f));
	}
	// if(self.cnt == 0)
	if (self->cnt == 0.0f)
	{
		// self.cnt = -1;
		self.set (&qfields::cnt, -1.0f);
	}
	// InitTrigger();
	qc::InitTrigger (self);
	// self.touch = trigger_monsterjump_touch;
	self.set (&qfields::touch, G->trigger_monsterjump_touch);
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void trigger_reactivate ()
{
	float* const qg = qcvm->globals;
	qc::trigger_reactivate (game::self ());
	QCPP_DONEG ();
}
void multi_wait ()
{
	float* const qg = qcvm->globals;
	qc::multi_wait (game::self ());
	QCPP_DONEG ();
}
void multi_trigger ()
{
	float* const qg = qcvm->globals;
	qc::multi_trigger ();
	QCPP_DONEG ();
}
void multi_killed ()
{
	float* const qg = qcvm->globals;
	qc::multi_killed ();
	QCPP_DONEG ();
}
void multi_use ()
{
	float* const qg = qcvm->globals;
	qc::multi_use ();
	QCPP_DONEG ();
}
void multi_touch ()
{
	float* const qg = qcvm->globals;
	qc::multi_touch ();
	QCPP_DONEG ();
}
void trigger_multiple ()
{
	float* const qg = qcvm->globals;
	qc::trigger_multiple (game::self ());
	QCPP_DONEG ();
}
void trigger_once ()
{
	float* const qg = qcvm->globals;
	qc::trigger_once (game::self ());
	QCPP_DONEG ();
}
void trigger_relay ()
{
	float* const qg = qcvm->globals;
	qc::trigger_relay (game::self ());
	QCPP_DONEG ();
}
void trigger_secret ()
{
	float* const qg = qcvm->globals;
	qc::trigger_secret ();
	QCPP_DONEG ();
}
void counter_use ()
{
	float* const qg = qcvm->globals;
	qc::counter_use ();
	QCPP_DONEG ();
}
void trigger_counter ()
{
	float* const qg = qcvm->globals;
	qc::trigger_counter (game::self ());
	QCPP_DONEG ();
}
void play_teleport ()
{
	float* const qg = qcvm->globals;
	qc::play_teleport (game::self ());
	QCPP_DONEG ();
}
void spawn_tfog ()
{
	float* const qg = qcvm->globals;
	qc::spawn_tfog (QV (OFS_PARM0));
	QCPP_DONEG ();
}
void tdeath_touch ()
{
	float* const qg = qcvm->globals;
	qc::tdeath_touch ();
	QCPP_DONEG ();
}
void spawn_tdeath ()
{
	float* const qg = qcvm->globals;
	qc::spawn_tdeath (QV (OFS_PARM0), Ent (I (OFS_PARM1)));
	QCPP_DONEG ();
}
void VR_TeleportTakes ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_TeleportTakes (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)));
}
void teleport_touch ()
{
	float* const qg = qcvm->globals;
	qc::teleport_touch ();
	QCPP_DONEG ();
}
void VR_Portal_Crossed ()
{
	float* const qg = qcvm->globals;
	qc::VR_Portal_Crossed (QV (OFS_PARM0), F (OFS_PARM1), F (OFS_PARM2), F (OFS_PARM3), F (OFS_PARM4));
	QCPP_DONEG ();
}
void info_teleport_destination ()
{
	float* const qg = qcvm->globals;
	qc::info_teleport_destination (game::self ());
	QCPP_DONEG ();
}
void teleport_use ()
{
	float* const qg = qcvm->globals;
	qc::teleport_use (game::self ());
	QCPP_DONEG ();
}
void MG3_teleport_activate ()
{
	float* const qg = qcvm->globals;
	qc::MG3_teleport_activate (game::self ());
	QCPP_DONEG ();
}
void trigger_teleport ()
{
	float* const qg = qcvm->globals;
	qc::trigger_teleport (game::self ());
	QCPP_DONEG ();
}
void trigger_skill_touch ()
{
	float* const qg = qcvm->globals;
	qc::trigger_skill_touch (game::self ());
	QCPP_DONEG ();
}
void trigger_setskill ()
{
	float* const qg = qcvm->globals;
	qc::trigger_setskill (game::self ());
	QCPP_DONEG ();
}
void trigger_onlyregistered_touch ()
{
	float* const qg = qcvm->globals;
	qc::trigger_onlyregistered_touch ();
	QCPP_DONEG ();
}
void trigger_onlyregistered ()
{
	float* const qg = qcvm->globals;
	qc::trigger_onlyregistered (game::self ());
	QCPP_DONEG ();
}
void hurt_setdamage ()
{
	float* const qg = qcvm->globals;
	qc::hurt_setdamage (Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void hurt_on ()
{
	float* const qg = qcvm->globals;
	qc::hurt_on (game::self ());
	QCPP_DONEG ();
}
void hurt_touch ()
{
	float* const qg = qcvm->globals;
	qc::hurt_touch ();
	QCPP_DONEG ();
}
void trigger_hurt ()
{
	float* const qg = qcvm->globals;
	qc::trigger_hurt (game::self ());
	QCPP_DONEG ();
}
void trigger_push_touch ()
{
	float* const qg = qcvm->globals;
	qc::trigger_push_touch (game::self ());
	QCPP_DONEG ();
}
void trigger_push_use ()
{
	float* const qg = qcvm->globals;
	qc::trigger_push_use (game::self ());
	QCPP_DONEG ();
}
void trigger_push ()
{
	float* const qg = qcvm->globals;
	qc::trigger_push (game::self ());
	QCPP_DONEG ();
}
void trigger_monsterjump_touch ()
{
	float* const qg = qcvm->globals;
	qc::trigger_monsterjump_touch ();
	QCPP_DONEG ();
}
void trigger_monsterjump ()
{
	float* const qg = qcvm->globals;
	qc::trigger_monsterjump (game::self ());
	QCPP_DONEG ();
}
} // namespace qct
